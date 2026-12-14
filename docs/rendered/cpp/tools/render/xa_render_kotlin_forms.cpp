// [Alien pure view (cpp) | 99 fns, 0 structs | 0 effectful]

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

[[nodiscard]] std::tuple<AlVal, AlVal> xar_kt_collect_pat_adt_list(auto pats, auto env, auto stbl, auto owner_key, auto seen);
[[nodiscard]] AlVal xar_kt_pat_binds(auto pat, std::string access, auto env, auto stbl, auto acc);
[[nodiscard]] std::string xar_kt_pat_cond(auto pat, std::string scrut, auto env, auto stbl);
[[nodiscard]] bool xar_kt_pat_has_bind_p(auto pat, auto env, auto stbl);
[[nodiscard]] AlVal xar_kt_expand_binding_or_pat(auto pat, auto env, auto stbl);
[[nodiscard]] std::string xar_kt_render_stmts(auto stmts, std::string mode, int64_t lvl, auto env, auto stbl, auto acc);
[[nodiscard]] bool xar_kt_mentions_any_tp_p(auto ty, auto tpset);
[[nodiscard]] std::string xar_kt_render_impl_bodies(auto ds, auto tps, int64_t lvl, auto env, auto stbl, auto acc);
[[nodiscard]] std::string xar_kt_render_bare_top(auto f, int64_t lvl, int64_t idx, auto env, auto stbl);
[[nodiscard]] std::string xar_kt_indent_block(std::string s, std::string pad);
[[nodiscard]] std::string xar_kt_render_top_loop(auto forms, auto stbl, auto annotate, auto env, auto docmap, auto doc_pfx, int64_t lvl, int64_t idx, auto acc);
[[nodiscard]] AlVal xar_kt_put_in(auto stbl, std::string tbl, std::string key, auto val);
[[nodiscard]] AlVal xar_kt_collect_field_names(auto fields, auto kw, auto acc);

/// Remove one layer of wrapping parentheses around a Kotlin condition string when safe (string-aware balanced check).
// local
[[nodiscard]] std::string xar_kt_strip_outer_parens(std::string s) {
  if (al_truthy(xar_balanced_wrap_p(s, int64_t{40}, int64_t{41}))) {
    return al_sub(s, int64_t{1}, al_fx_sub(al_len(s), int64_t{1}));
  } else {
    return s;
  }
}

/// Emit a rendered Kotlin expression as a `return` statement, a tail expression (in `run`/lambda), or a bare statement.
// local
[[nodiscard]] std::string xar_kt_emit_ret_str(std::string s, std::string mode, int64_t lvl) {
  const auto pad = xar_kt_indent(lvl);
  const auto s2 = xar_indent_cont(s, pad);
  if (al_equal(mode, "void") || al_equal(mode, "expr") || al_equal(mode, "expr-typed")) {
    return al_cat(pad, s2, "\n");
  } else {
    return al_cat(pad, "return ", s2, "\n");
  }
}

/// Emit a fallback statement for empty return/expression blocks, or empty text in void mode.
// local
[[nodiscard]] std::string xar_kt_emit_pass(std::string mode, int64_t lvl) {
  if (al_equal(mode, "void")) {
    return "";
  } else if (al_equal(mode, "expr")) {
    return al_cat(xar_kt_indent(lvl), "null\n");
  } else if (al_equal(mode, "ret-typed") || al_equal(mode, "expr-typed")) {
    return al_cat(xar_kt_indent(lvl), "error(\"non-exhaustive\")\n");
  } else {
    return al_cat(xar_kt_indent(lvl), "return null\n");
  }
}

/// Format a single Kotlin local `val` or mutable `var` binding line, emitting a bare expression for `_` discards.
// local
[[nodiscard]] std::string xar_kt_emit_let_line(std::string nm, std::string rstr, auto ty_s, bool is_mut, bool is_u, std::string pad) {
  const auto r2 = xar_indent_cont(rstr, pad);
  const auto kw = (is_mut ? "var " : "val ");
  const auto ucmt = (is_u ? " // !unique" : "");
  if (al_equal(nm, "_")) {
    return al_cat(pad, r2, ucmt, "\n");
  } else if (!al_is_null(ty_s)) {
    return al_cat(pad, kw, nm, ": ", ty_s, " = ", r2, ucmt, "\n");
  } else {
    return al_cat(pad, kw, nm, " = ", r2, ucmt, "\n");
  }
}

/// Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh Kotlin names.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_kt_let_prep_loop(auto bnds, auto body, auto outer_env, auto env, auto stbl, auto acc) {
  if (al_is_null(bnds)) {
    return std::make_tuple(al_reverse(acc), env, stbl);
  } else {
    const auto b = al_head(bnds);
    const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
    const auto rhs = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto rstr = xar_kt_render_expr(rhs, outer_env, stbl);
    const auto [sym, has_ty, ty] = xar_split_let_lhs(lhs);
    const auto [nm, env2] = xar_kt_env_alloc_wild(sym, env);
    const auto ty_s = al_if(al_truthy(has_ty), [&]() { return xar_kt_render_type(ty, xar_env_kw(env), outer_env, stbl); }, [&]() { return nullptr; });
    const auto is_mut = xar_sk_sym_mut_p(sym, body, "__kt_muts", stbl);
    const auto is_u = al_and(has_ty, [&]() -> AlVal { return xar_ty_is_unique_p(ty); });
    const auto is_str = al_and(
      (!(al_equal(nm, "_"))),
      [&]() -> AlVal {
        return al_if(al_is_str(ty_s), [&]() { return xar_kt_is_string_ty_p(ty_s); }, [&]() { return xar_kt_str_expr_p(rhs, outer_env, stbl); });
      }
    );
    const auto stbl2 = xar_t15_sk_bind_var_ty(
      al_if(al_truthy(is_str), [&]() { return xar_kt_put_in(stbl, "__kt_lstrs", nm, true); }, [&]() { return stbl; }),
      sym,
      has_ty,
      ty,
      rhs
    );
    return xar_kt_let_prep_loop(
      al_tail(bnds),
      body,
      outer_env,
      env2,
      stbl2,
      al_cons(std::vector<AlVal>{nm, rstr, ty_s, is_mut, is_u}, acc)
    );
  }
}

/// Emit prepared Kotlin `val`/`var` declarations at the requested indentation level.
// local
[[nodiscard]] std::string xar_kt_emit_let_bnds(auto pbnds, int64_t lvl, auto acc) {
  if (al_is_null(pbnds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto b = al_head(pbnds);
    const auto line = xar_kt_emit_let_line(
      al_at_c<0>(b),
      al_at_c<1>(b),
      al_at_c<2>(b),
      al_truthy(al_at_c<3>(b)),
      al_truthy(al_at_c<4>(b)),
      xar_kt_indent(lvl)
    );
    return xar_kt_emit_let_bnds(al_tail(pbnds), lvl, al_cons(line, acc));
  }
}

/// Emit sequential `let*` bindings in Kotlin, extending lexical scope and string-type tracking after each binding.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_kt_letstar_emit_loop(auto bnds, auto body, int64_t lvl, auto env, auto stbl, auto acc) {
  if (al_is_null(bnds)) {
    return std::make_tuple(env, stbl, al_bytes_concat(al_reverse(acc)));
  } else {
    const auto b = al_head(bnds);
    const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
    const auto rhs = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto rstr = xar_kt_render_expr(rhs, env, stbl);
    const auto [sym, has_ty, ty] = xar_split_let_lhs(lhs);
    const auto ty_s = al_if(al_truthy(has_ty), [&]() { return xar_kt_render_type(ty, xar_env_kw(env), env, stbl); }, [&]() { return nullptr; });
    const auto is_mut = xar_sk_sym_mut_p(sym, al_cons(al_tail(bnds), body), "__kt_muts", stbl);
    const auto is_u = al_and(has_ty, [&]() -> AlVal { return xar_ty_is_unique_p(ty); });
    const auto [nm, env2] = xar_kt_env_alloc_wild(sym, env);
    const auto is_str = al_and(
      (!(al_equal(nm, "_"))),
      [&]() -> AlVal {
        return al_if(al_is_str(ty_s), [&]() { return xar_kt_is_string_ty_p(ty_s); }, [&]() { return xar_kt_str_expr_p(rhs, env, stbl); });
      }
    );
    const auto stbl2 = xar_t15_sk_bind_var_ty(
      al_if(al_truthy(is_str), [&]() { return xar_kt_put_in(stbl, "__kt_lstrs", nm, true); }, [&]() { return stbl; }),
      sym,
      has_ty,
      ty,
      rhs
    );
    const auto line = xar_kt_emit_let_line(
      nm,
      rstr,
      ty_s,
      al_truthy(is_mut),
      al_truthy(is_u),
      xar_kt_indent(lvl)
    );
    return xar_kt_letstar_emit_loop(al_tail(bnds), body, lvl, env2, stbl2, al_cons(line, acc));
  }
}

/// Check whether any `mv-let`/`bind` target symbol is mutated by `setq` inside `body`.
// local
[[nodiscard]] bool xar_kt_mvlet_any_mut_p(auto vars, auto body, auto stbl) {
  if (al_is_null(vars)) {
    return false;
  } else {
    const auto [sym, _ht, _ty] = xar_split_let_lhs(al_head(vars));
    if (al_truthy(xar_sk_sym_mut_p(sym, body, "__kt_muts", stbl))) {
      return true;
    } else {
      return xar_kt_mvlet_any_mut_p(al_tail(vars), body, stbl);
    }
  }
}

/// Allocate Kotlin destructuring target variable names for `mv-let`/`bind`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_kt_mvlet_bind_loop(auto vars, auto env, auto acc) {
  if (al_is_null(vars)) {
    return std::make_tuple(al_reverse(acc), env);
  } else {
    const auto [sym, _ht, _ty] = xar_split_let_lhs(al_head(vars));
    const auto [nm, env2] = xar_kt_env_alloc_wild(sym, env);
    return xar_kt_mvlet_bind_loop(al_tail(vars), env2, al_cons(nm, acc));
  }
}

/// Emit a Kotlin destructuring `val (a, b) = ...` (or `var` when mutated) declaration for `mv-let`/`bind`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_kt_emit_mvlet(auto vars, auto prod, auto body, int64_t lvl, auto env, auto stbl) {
  const auto pad = xar_kt_indent(lvl);
  if (al_is_null(vars) || (!al_truthy(xar_proper_list_p(vars)))) {
    return std::make_tuple(env, xar_kt_emit_ret_str(xar_kt_render_expr(prod, env, stbl), "void", lvl));
  } else {
    const auto [nms, env2] = xar_kt_mvlet_bind_loop(vars, env, nullptr);
    const auto rhs = xar_indent_cont(xar_kt_render_expr(prod, env, stbl), pad);
    const auto kw = (xar_kt_mvlet_any_mut_p(vars, body, stbl) ? "var " : "val ");
    const auto lhs = al_if(al_is_null(al_tail(nms)), [&]() { return al_head(nms); }, [&]() { return al_cat("(", al_string_join(nms, ", "), ")"); });
    return std::make_tuple(env2, al_cat(pad, kw, lhs, " = ", rhs, "\n"));
  }
}

/// Tail-recursively render arbitrarily deep nested Kotlin `if`/`when` statements in O(1) stack and O(N) time.
// local
[[nodiscard]] std::string xar_kt_ifcond_loop(auto work, std::string mode, auto env, auto stbl, auto acc) {
  if (al_is_null(work)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto fr = al_head(work);
    const auto rem = al_tail(work);
    const auto tag = al_at_c<0>(fr);
    if (al_eq(tag, al_sym("raw"))) {
      return xar_kt_ifcond_loop(rem, mode, env, stbl, al_cons(al_at_c<1>(fr), acc));
    } else if (al_eq(tag, al_sym("stmts"))) {
      return xar_kt_ifcond_loop(
        rem,
        mode,
        env,
        stbl,
        al_cons(xar_kt_render_stmts(al_at_c<1>(fr), mode, al_at_c<2>(fr), env, stbl, nullptr), acc)
      );
    } else if (al_eq(tag, al_sym("stmt"))) {
      const auto e = al_at_c<1>(fr);
      const auto lvl = al_at_c<2>(fr);
      const auto ip = xar_if_parts(e);
      if (!al_is_null(ip)) {
        return xar_kt_ifcond_loop(
          al_cons(std::vector<AlVal>{
            al_sym("if-chain"),
            al_at_c<0>(ip),
            al_at_c<1>(ip),
            al_at_c<2>(ip),
            lvl,
            true,
          }, rem),
          mode,
          env,
          stbl,
          acc
        );
      } else if (al_is_pair(e) && al_is_sym(al_head(e)) && al_eq(al_head(e), al_sym("cond"))) {
        const auto pad = xar_kt_indent(lvl);
        return xar_kt_ifcond_loop(
          al_cons(std::vector<AlVal>{al_sym("cond-br"), al_tail(e), al_fx_add(lvl, int64_t{1}), nullptr}, al_cons(std::vector<AlVal>{al_sym("raw"), al_cat(pad, "}\n")}, rem)),
          mode,
          env,
          stbl,
          al_cons(al_cat(pad, "when {\n"), acc)
        );
      } else {
        return xar_kt_ifcond_loop(
          rem,
          mode,
          env,
          stbl,
          al_cons(xar_kt_render_stmts(al_list(e), mode, lvl, env, stbl, nullptr), acc)
        );
      }
    } else if (al_eq(tag, al_sym("if-chain"))) {
      const auto tst = al_at_c<1>(fr);
      const auto thn = al_at_c<2>(fr);
      const auto els = al_at_c<3>(fr);
      const auto lvl = al_at_c<4>(fr);
      const auto is_first = al_at_c<5>(fr);
      const auto pad = xar_kt_indent(lvl);
      const auto cstr = xar_indent_cont(xar_kt_strip_outer_parens(xar_kt_render_cond(tst, env, stbl)), pad);
      const auto hdr = al_cat(pad, (al_truthy(is_first) ? "if (" : "} else if ("), cstr, ") {\n");
      const auto eip = xar_if_parts(els);
      const auto after = [&]() -> AlVal {
        if (!al_is_null(eip)) {
          return al_cons(std::vector<AlVal>{
            al_sym("if-chain"),
            al_at_c<0>(eip),
            al_at_c<1>(eip),
            al_at_c<2>(eip),
            lvl,
            nullptr,
          }, rem);
        } else if (al_is_null(els) && al_equal(mode, "void")) {
          return al_cons(std::vector<AlVal>{al_sym("raw"), al_cat(pad, "}\n")}, rem);
        } else {
          return al_cons(std::vector<AlVal>{al_sym("raw"), al_cat(pad, "} else {\n")}, al_cons(std::vector<AlVal>{al_sym("stmt"), els, al_fx_add(lvl, int64_t{1})}, al_cons(std::vector<AlVal>{al_sym("raw"), al_cat(pad, "}\n")}, rem)));
        }
      }();
      return xar_kt_ifcond_loop(
        al_cons(std::vector<AlVal>{al_sym("stmt"), thn, al_fx_add(lvl, int64_t{1})}, after),
        mode,
        env,
        stbl,
        al_cons(hdr, acc)
      );
    } else {
      const auto clauses = al_at_c<1>(fr);
      const auto lvl = al_at_c<2>(fr);
      const auto has_def = al_at_c<3>(fr);
      if (!al_is_pair(clauses)) {
        const auto acc2 = [&]() -> AlVal {
          if (al_truthy(has_def) || al_equal(mode, "void")) {
            return acc;
          } else {
            const auto pad = xar_kt_indent(lvl);
            return al_cons(al_cat(pad, "else -> {\n", xar_kt_emit_pass(mode, al_fx_add(lvl, int64_t{1})), pad, "}\n"), acc);
          }
        }();
        return xar_kt_ifcond_loop(rem, mode, env, stbl, acc2);
      } else {
        const auto cl = al_head(clauses);
        const auto crem = al_tail(clauses);
        if (!al_is_pair(cl)) {
          return xar_kt_ifcond_loop(
            al_cons(std::vector<AlVal>{al_sym("cond-br"), crem, lvl, has_def}, rem),
            mode,
            env,
            stbl,
            acc
          );
        } else {
          const auto tst = al_head(cl);
          const auto body = al_if(al_is_null(al_tail(cl)), [&]() { return al_list(tst); }, [&]() { return al_tail(cl); });
          const auto is_else = ((al_eq(tst, true) && al_is_null(al_get(xar_env_rmap(env), "t"))) ||
            (al_is_pair(tst) &&
              al_eq(al_head(tst), al_sym("quote")) &&
              al_eq(al_head(al_tail(tst)), true)));
          const auto pad = xar_kt_indent(lvl);
          const auto lhs = al_if(al_truthy(is_else), [&]() { return "else"; }, [&]() { return xar_indent_cont(xar_kt_render_cond(tst, env, stbl), pad); });
          const auto next_br = std::vector<AlVal>{
            al_sym("cond-br"),
            al_if(al_truthy(is_else), [&]() { return nullptr; }, [&]() { return crem; }),
            lvl,
            al_or(has_def, [&]() -> AlVal { return is_else; }),
          };
          return xar_kt_ifcond_loop(
            xar_ifcond_push_body(
              body,
              al_fx_add(lvl, int64_t{1}),
              al_cons(std::vector<AlVal>{al_sym("raw"), al_cat(pad, "}\n")}, al_cons(next_br, rem))
            ),
            mode,
            env,
            stbl,
            al_cons(al_cat(pad, lhs, " -> {\n"), acc)
          );
        }
      }
    }
  }
}

/// Render nested `(if ...)` trees as flat Kotlin `if (...) { ... } else if (...) { ... } else { ... }` chains.
// local
[[nodiscard]] std::string xar_kt_render_if_chain(auto tst, auto thn, auto els, std::string mode, int64_t lvl, auto env, auto stbl, bool is_first, auto acc) {
  return xar_kt_ifcond_loop(
    al_list(std::vector<AlVal>{al_sym("if-chain"), tst, thn, els, lvl, is_first}),
    mode,
    env,
    stbl,
    acc
  );
}

/// Render `(cond ...)` as an idiomatic Kotlin `when { ... }` block in O(1) stack and O(N) time.
// local
[[nodiscard]] std::string xar_kt_render_cond_stmt(auto clauses, std::string mode, int64_t lvl, auto env, auto stbl) {
  const auto pad = xar_kt_indent(lvl);
  return xar_kt_ifcond_loop(
    al_list(
      std::vector<AlVal>{al_sym("cond-br"), clauses, al_fx_add(lvl, int64_t{1}), nullptr},
      std::vector<AlVal>{al_sym("raw"), al_cat(pad, "}\n")}
    ),
    mode,
    env,
    stbl,
    al_list(al_cat(pad, "when {\n"))
  );
}

/// Render a list of `(case ...)` datum keys as comma-separated Kotlin `when` branch keys.
// local
[[nodiscard]] std::string xar_kt_case_keys_list(auto ks, auto acc) {
  if (!al_is_pair(ks)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    return xar_kt_case_keys_list(al_tail(ks), al_cons(xar_kt_render_quote(al_head(ks)), acc));
  }
}

/// Emit Kotlin `when (key)` arms for `(case ...)`, adding `else ->` when needed in value-returning modes.
// local
[[nodiscard]] std::string xar_kt_render_case_clauses(auto clauses, std::string mode, int64_t lvl, auto env, auto stbl, bool has_def, auto acc) {
  if (!al_is_pair(clauses)) {
    const auto pad = xar_kt_indent(lvl);
    const auto acc2 = al_if((has_def || al_equal(mode, "void")), [&]() { return acc; }, [&]() { return al_cons(al_cat(pad, "else -> {\n", xar_kt_emit_pass(mode, al_fx_add(lvl, int64_t{1})), pad, "}\n"), acc); });
    return al_bytes_concat(al_reverse(acc2));
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_kt_render_case_clauses(rem, mode, lvl, env, stbl, has_def, acc);
    } else {
      const auto kpat = al_head(cl);
      const auto body = al_if(al_is_null(al_tail(cl)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(cl); });
      const auto is_else = xar_case_default_p(kpat);
      const auto pad = xar_kt_indent(lvl);
      const auto keys = al_if(al_truthy(is_else), [&]() { return nullptr; }, [&]() { return xar_case_keys(kpat); });
      if ((!al_truthy(is_else)) && al_is_null(keys)) {
        return xar_kt_render_case_clauses(rem, mode, lvl, env, stbl, has_def, acc);
      } else if (al_truthy(is_else) && has_def) {
        return xar_kt_render_case_clauses(nullptr, mode, lvl, env, stbl, has_def, acc);
      } else {
        const auto lhs = al_if(al_truthy(is_else), [&]() { return "else"; }, [&]() { return xar_kt_case_keys_list(keys, nullptr); });
        const auto bstr = xar_kt_render_stmts(body, mode, al_fx_add(lvl, int64_t{1}), env, stbl, nullptr);
        return xar_kt_render_case_clauses(
          al_if(al_truthy(is_else), [&]() { return nullptr; }, [&]() { return rem; }),
          mode,
          lvl,
          env,
          stbl,
          (has_def || al_truthy(is_else)),
          al_cons(al_cat(pad, lhs, " -> {\n", bstr, pad, "}\n"), acc)
        );
      }
    }
  }
}

/// Render `(case key ...)` as a native Kotlin `when (key) { ... }` statement.
// local
[[nodiscard]] std::string xar_kt_render_case_stmt(auto key, auto clauses, std::string mode, int64_t lvl, auto env, auto stbl) {
  const auto pad = xar_kt_indent(lvl);
  const auto kstr = xar_indent_cont(xar_kt_render_expr(key, env, stbl), pad);
  return al_cat(pad, "when (", kstr, ") {\n", xar_kt_render_case_clauses(
    clauses,
    mode,
    al_fx_add(lvl, int64_t{1}),
    env,
    stbl,
    false,
    nullptr
  ), pad, "}\n");
}

/// Test whether a pattern symbol is a plain variable/wildcard binder (not `nil`, `t`, or an ADT constructor).
// local
[[nodiscard]] bool xar_kt_plain_var_pat_p(auto p, auto env, auto stbl) {
  return (al_is_sym(p) &&
    al_truthy([&]() -> AlVal {
      const auto nm = al_str(p);
      return ((!(al_equal(nm, "nil"))) &&
        (!(al_equal(nm, "t"))) &&
        al_is_null(xar_sw_prescan_lookup("__kt_adts", nm, env, stbl)));
    }()));
}

/// Check whether a single pattern can be used directly as a Kotlin `when (expr)` subject branch (no nested conditions).
// local
[[nodiscard]] bool xar_kt_when_subj_pat_p(auto pat, auto env, auto stbl) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_f64(pat) || al_is_str(pat)) {
    return true;
  } else if (al_is_sym(pat)) {
    return true;
  } else if (!al_is_pair(pat)) {
    return false;
  } else if (al_is_sym(al_head(pat)) && al_eq(al_head(pat), al_sym("quote"))) {
    return true;
  } else if (al_is_sym(al_head(pat)) &&
    al_truthy(xar_proper_list_p(al_tail(pat))) &&
    (!(al_is_null(xar_sw_prescan_lookup("__kt_adts", al_str(al_head(pat)), env, stbl))))) {
    return al_truthy(xar_all_p(
      al_tail(pat),
      [=](auto p) -> AlVal {
        return xar_kt_plain_var_pat_p(p, env, stbl);
      }
    ));
  } else {
    return false;
  }
}

/// Record unguarded ADT variants covered by one pattern (including `or` alternatives) using bare lowercase names.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_kt_collect_pat_adt(auto pat, auto env, auto stbl, auto owner_key, auto seen) {
  if (al_is_pair(pat) && al_is_sym(al_head(pat)) && al_eq(al_head(pat), al_sym("or"))) {
    return xar_kt_collect_pat_adt_list(al_tail(pat), env, stbl, owner_key, seen);
  } else {
    const auto vraw = [&]() -> AlVal {
      if (al_is_sym(pat)) {
        return al_str(pat);
      } else if (al_is_pair(pat) &&
        al_is_sym(al_head(pat)) &&
        al_truthy(xar_proper_list_p(al_tail(pat))) &&
        al_truthy(xar_all_p(
          al_tail(pat),
          [=](auto a) -> AlVal {
            return xar_kt_plain_var_pat_p(a, env, stbl);
          }
        ))) {
        return al_str(al_head(pat));
      } else {
        return nullptr;
      }
    }();
    const auto vinfo = al_if(al_is_null(vraw), [&]() { return nullptr; }, [&]() { return xar_sw_prescan_lookup("__kt_adts", vraw, env, stbl); });
    if (al_is_null(vinfo)) {
      return std::make_tuple(owner_key, seen);
    } else {
      const auto ok2 = al_if(al_is_null(owner_key), [&]() { return al_at_c<6>(vinfo); }, [&]() { return owner_key; });
      if (!(al_equal(ok2, al_at_c<6>(vinfo)))) {
        return std::make_tuple(owner_key, seen);
      } else {
        const auto [_tm, mem] = xar_resolve_mod_sym(vraw, nullptr, env, stbl);
        const auto bare = al_if(al_is_null(mem), [&]() { return vraw; }, [&]() { return mem; });
        return std::make_tuple(ok2, al_put(seen, al_string_downcase(bare), true));
      }
    }
  }
}

/// Fold `xar-kt-collect-pat-adt` across the alternatives of an unguarded `(or ...)` pattern.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_kt_collect_pat_adt_list(auto pats, auto env, auto stbl, auto owner_key, auto seen) {
  if (!al_is_pair(pats)) {
    return std::make_tuple(owner_key, seen);
  } else {
    const auto [ok2, seen2] = xar_kt_collect_pat_adt(al_head(pats), env, stbl, owner_key, seen);
    return xar_kt_collect_pat_adt_list(al_tail(pats), env, stbl, ok2, seen2);
  }
}

/// Collect unguarded ADT variant names covered by a `(match ...)` clause list to detect exhaustiveness.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_kt_collect_adt_covered(auto clauses, auto env, auto stbl, auto owner_key, auto seen) {
  if (!al_is_pair(clauses)) {
    return std::make_tuple(owner_key, seen);
  } else {
    const auto cl = al_head(clauses);
    if (!al_is_pair(cl)) {
      return xar_kt_collect_adt_covered(al_tail(clauses), env, stbl, owner_key, seen);
    } else {
      const auto [pat, has_g, _g, _b] = xar_split_match_clause(cl);
      if (al_truthy(has_g)) {
        return xar_kt_collect_adt_covered(al_tail(clauses), env, stbl, owner_key, seen);
      } else {
        const auto [ok2, seen2] = xar_kt_collect_pat_adt(pat, env, stbl, owner_key, seen);
        return xar_kt_collect_adt_covered(al_tail(clauses), env, stbl, ok2, seen2);
      }
    }
  }
}

/// Check whether all variants of the matched ADT are unconditionally covered (so no `else ->` is needed).
// local
[[nodiscard]] bool xar_kt_adt_exhaustive_p(auto clauses, auto env, auto stbl) {
  const auto [okey, seen] = xar_kt_collect_adt_covered(clauses, env, stbl, nullptr, AlMap{});
  if (al_is_null(okey) || al_is_null(stbl)) {
    return false;
  } else {
    const auto vraws = al_get(stbl, al_cat("__adt_vraws_", okey));
    return (al_is_pair(vraws) &&
      al_truthy(xar_all_p(
        vraws,
        [=](auto vr) -> AlVal {
          return al_has(seen, al_string_downcase(al_str(vr)));
        }
      )));
  }
}

/// Extract a canonical deduplication key for a Kotlin `when (expr)` branch head (or nil if wildcard/default).
// local
[[nodiscard]] AlVal xar_kt_pat_head_key(auto pat, auto env, auto stbl) {
  const auto vraw = [&]() -> AlVal {
    if (al_is_sym(pat)) {
      return al_str(pat);
    } else if (al_is_pair(pat) && al_is_sym(al_head(pat))) {
      return al_str(al_head(pat));
    } else {
      return nullptr;
    }
  }();
  const auto vinfo = al_if(al_is_null(vraw), [&]() { return nullptr; }, [&]() { return xar_sw_prescan_lookup("__kt_adts", vraw, env, stbl); });
  if (al_is_null(vinfo)) {
    return nullptr;
  } else {
    return al_cat("adt:", al_at_c<6>(vinfo), ":", al_at_c<2>(vinfo));
  }
}

/// Verify that all `match` clauses are unguarded, subject-compatible, and have distinct ADT branch heads.
// local
[[nodiscard]] bool xar_kt_when_subj_ok_p(auto clauses, auto env, auto stbl, auto seen) {
  if (al_is_null(clauses)) {
    return true;
  } else if (!al_is_pair(clauses)) {
    return false;
  } else {
    const auto cl = al_head(clauses);
    if (!al_is_pair(cl)) {
      return xar_kt_when_subj_ok_p(al_tail(clauses), env, stbl, seen);
    } else {
      const auto [pat, has_g, _g, _b] = xar_split_match_clause(cl);
      if (al_truthy(has_g) || (!(xar_kt_when_subj_pat_p(pat, env, stbl)))) {
        return false;
      } else {
        const auto hk = xar_kt_pat_head_key(pat, env, stbl);
        if (al_is_null(hk)) {
          return xar_kt_when_subj_ok_p(al_tail(clauses), env, stbl, seen);
        } else if (al_has(seen, hk)) {
          return false;
        } else {
          return xar_kt_when_subj_ok_p(al_tail(clauses), env, stbl, al_put(seen, hk, true));
        }
      }
    }
  }
}

/// Collect Kotlin `val x = scrut.field` bindings for an ADT or struct pattern's positional arguments.
// local
[[nodiscard]] AlVal xar_kt_pat_field_binds(auto fnames, auto pats, std::string access, auto env, auto stbl, auto acc) {
  if ((!al_is_pair(fnames)) || (!al_is_pair(pats))) {
    return acc;
  } else {
    return xar_kt_pat_field_binds(
      al_tail(fnames),
      al_tail(pats),
      access,
      env,
      stbl,
      xar_kt_pat_binds(al_head(pats), al_cat(access, ".", al_head(fnames)), env, stbl, acc)
    );
  }
}

/// Collect indexed element bindings for `(list ...)` / `(vec ...)` patterns in Kotlin.
// local
[[nodiscard]] AlVal xar_kt_pat_idx_binds(auto pats, int64_t idx, std::string access, auto env, auto stbl, auto acc) {
  if (!al_is_pair(pats)) {
    return acc;
  } else {
    return xar_kt_pat_idx_binds(
      al_tail(pats),
      al_fx_add(idx, int64_t{1}),
      access,
      env,
      stbl,
      xar_kt_pat_binds(al_head(pats), al_cat(access, "[", al_str(idx), "]"), env, stbl, acc)
    );
  }
}

/// Collect `(sym . access-expr)` bindings from any Alien `match` pattern for Kotlin.
// local
[[nodiscard]] AlVal xar_kt_pat_binds(auto pat, std::string access, auto env, auto stbl, auto acc) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_f64(pat) || al_is_str(pat)) {
    return acc;
  } else if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    if (al_equal(nm, "_") ||
      al_equal(nm, "nil") ||
      al_equal(nm, "t") ||
      (!(al_is_null(xar_sw_prescan_lookup("__kt_adts", nm, env, stbl))))) {
      return acc;
    } else {
      return al_cons(al_cons(pat, access), acc);
    }
  } else if (!al_is_pair(pat)) {
    return acc;
  } else if (al_is_sym(al_head(pat)) &&
    (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("or")))) {
    return acc;
  } else if (al_is_sym(al_head(pat)) &&
    al_eq(al_head(pat), al_sym("cons")) &&
    (xar_proper_list_len(al_tail(pat)) == int64_t{2})) {
    return xar_kt_pat_binds(
      al_head(al_tail(al_tail(pat))),
      al_cat(access, ".second"),
      env,
      stbl,
      xar_kt_pat_binds(al_head(al_tail(pat)), al_cat(access, ".first"), env, stbl, acc)
    );
  } else if (al_is_sym(al_head(pat)) &&
    (al_eq(al_head(pat), al_sym("list")) || al_eq(al_head(pat), al_sym("vec")))) {
    return xar_kt_pat_idx_binds(al_tail(pat), int64_t{0}, access, env, stbl, acc);
  } else if (al_is_sym(al_head(pat))) {
    const auto vinfo = xar_sw_prescan_lookup("__kt_adts", al_str(al_head(pat)), env, stbl);
    if (!al_is_null(vinfo)) {
      return xar_kt_pat_field_binds(al_at_c<5>(vinfo), al_tail(pat), access, env, stbl, acc);
    } else if (al_truthy(xar_stbl_has_in_p(al_str(al_head(pat)), env, stbl))) {
      const auto fnms = xar_kt_collect_field_names(
        xar_stbl_get_fields_in(al_str(al_head(pat)), env, stbl),
        xar_env_kw(env),
        nullptr
      );
      return xar_kt_pat_field_binds(fnms, al_tail(pat), access, env, stbl, acc);
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/// Emit Kotlin `val x = expr` statements for collected pattern bindings.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_kt_emit_pat_binds(auto bnds, int64_t lvl, auto env, auto acc) {
  if (al_is_null(bnds)) {
    return std::make_tuple(env, al_bytes_concat(al_reverse(acc)));
  } else {
    const auto [nm, env2] = xar_kt_env_alloc_wild(al_head(al_head(bnds)), env);
    const auto line = al_if(al_equal(nm, "_"), [&]() { return ""; }, [&]() { return al_cat(xar_kt_indent(lvl), "val ", nm, " = ", al_tail(al_head(bnds)), "\n"); });
    return xar_kt_emit_pat_binds(al_tail(bnds), lvl, env2, al_cons(line, acc));
  }
}

/// Render the Kotlin `when (scrut)` branch header (`is Foo.Bar`, literal, or `else`) for a subject-compatible pattern.
// local
[[nodiscard]] std::string xar_kt_when_subj_lhs(auto pat, auto env, auto stbl, bool is_adt) {
  const auto kw = xar_env_kw(env);
  if (al_is_null(pat)) {
    return "null";
  } else if (al_eq(pat, true)) {
    if (is_adt) {
      return "else";
    } else {
      return "true";
    }
  } else if (al_is_int(pat) || al_is_f64(pat) || al_is_str(pat)) {
    return xar_kt_render_expr(pat, env, stbl);
  } else if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    const auto vinfo = xar_sw_prescan_lookup("__kt_adts", nm, env, stbl);
    if (!al_is_null(vinfo)) {
      return al_cat("is ", xar_kt_qual_type(al_at_c<0>(vinfo), al_at_c<1>(vinfo), env, kw), ".", al_at_c<2>(vinfo));
    } else if (al_equal(nm, "nil")) {
      return "null";
    } else if (al_equal(nm, "t")) {
      if (is_adt) {
        return "else";
      } else {
        return "true";
      }
    } else {
      return "else";
    }
  } else if (al_is_pair(pat) && al_is_sym(al_head(pat)) && al_eq(al_head(pat), al_sym("quote"))) {
    return xar_kt_render_quote(al_head(al_tail(pat)));
  } else if (al_is_pair(pat) && al_is_sym(al_head(pat))) {
    const auto vinfo = xar_sw_prescan_lookup("__kt_adts", al_str(al_head(pat)), env, stbl);
    if (!al_is_null(vinfo)) {
      return al_cat("is ", xar_kt_qual_type(al_at_c<0>(vinfo), al_at_c<1>(vinfo), env, kw), ".", al_at_c<2>(vinfo));
    } else {
      return "else";
    }
  } else {
    return "else";
  }
}

/// Emit Kotlin `when (scrut)` branches for unguarded distinct ADT/literal `(match ...)` clauses.
// local
[[nodiscard]] std::string xar_kt_render_match_subj_clauses(std::string scrut, auto clauses, std::string mode, int64_t lvl, auto env, auto stbl, bool is_adt, bool is_exh, bool has_def, auto acc) {
  if (!al_is_pair(clauses)) {
    const auto pad = xar_kt_indent(lvl);
    const auto acc2 = al_if((has_def || is_exh || al_equal(mode, "void")), [&]() { return acc; }, [&]() { return al_cons(al_cat(pad, "else -> {\n", xar_kt_emit_pass(mode, al_fx_add(lvl, int64_t{1})), pad, "}\n"), acc); });
    return al_bytes_concat(al_reverse(acc2));
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_kt_render_match_subj_clauses(
        scrut,
        rem,
        mode,
        lvl,
        env,
        stbl,
        is_adt,
        is_exh,
        has_def,
        acc
      );
    } else {
      const auto [pat, _hg, _g, raw_body] = xar_split_match_clause(cl);
      const auto body = al_if(al_is_null(raw_body), [&]() { return al_list(nullptr); }, [&]() { return raw_body; });
      const auto pad = xar_kt_indent(lvl);
      const auto lhs = xar_kt_when_subj_lhs(pat, env, stbl, is_adt);
      const auto is_else = al_equal(lhs, "else");
      const auto bnds = al_reverse(xar_kt_pat_binds(pat, scrut, env, stbl, nullptr));
      const auto [env2, bs] = xar_kt_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env, nullptr);
      const auto bstr = xar_kt_render_stmts(body, mode, al_fx_add(lvl, int64_t{1}), env2, stbl, nullptr);
      return xar_kt_render_match_subj_clauses(
        scrut,
        al_if(al_truthy(is_else), [&]() { return nullptr; }, [&]() { return rem; }),
        mode,
        lvl,
        env,
        stbl,
        is_adt,
        is_exh,
        (has_def || al_truthy(is_else)),
        al_cons(al_cat(pad, lhs, " -> {\n", bs, bstr, pad, "}\n"), acc)
      );
    }
  }
}

/// Conjoin non-trivial Kotlin boolean predicates with ` && `, collapsing to `"true"` when empty.
// local
[[nodiscard]] std::string xar_kt_join_conds(auto cs) {
  const auto kept = xar_filter(
    cs,
    [=](auto c) -> AlVal {
      return (!(al_equal(c, "true")));
    }
  );
  if (al_is_null(kept)) {
    return "true";
  } else if (al_is_null(al_tail(kept))) {
    return al_head(kept);
  } else {
    return al_string_join(kept, " && ");
  }
}

/// Build element sub-pattern predicates for `(list ...)` / `(vec ...)` patterns in Kotlin.
// local
[[nodiscard]] AlVal xar_kt_pat_idx_conds(auto pats, int64_t idx, std::string scrut, auto env, auto stbl, auto acc) {
  if (!al_is_pair(pats)) {
    return al_reverse(acc);
  } else {
    const auto c = xar_kt_pat_cond(al_head(pats), al_cat(scrut, "[", al_str(idx), "]"), env, stbl);
    return xar_kt_pat_idx_conds(
      al_tail(pats),
      al_fx_add(idx, int64_t{1}),
      scrut,
      env,
      stbl,
      al_if(al_equal(c, "true"), [&]() { return acc; }, [&]() { return al_cons(c, acc); })
    );
  }
}

/// Build field sub-pattern predicates for ADT or struct patterns in Kotlin.
// local
[[nodiscard]] AlVal xar_kt_pat_field_conds(auto fnames, auto pats, std::string scrut, auto env, auto stbl, auto acc) {
  if ((!al_is_pair(fnames)) || (!al_is_pair(pats))) {
    return al_reverse(acc);
  } else {
    const auto c = xar_kt_pat_cond(al_head(pats), al_cat(scrut, ".", al_head(fnames)), env, stbl);
    return xar_kt_pat_field_conds(
      al_tail(fnames),
      al_tail(pats),
      scrut,
      env,
      stbl,
      al_if(al_equal(c, "true"), [&]() { return acc; }, [&]() { return al_cons(c, acc); })
    );
  }
}

/// Compile any Alien `match` pattern (including nested sub-patterns) to a Kotlin boolean predicate over `scrut`.
// local
[[nodiscard]] std::string xar_kt_pat_cond(auto pat, std::string scrut, auto env, auto stbl) {
  const auto kw = xar_env_kw(env);
  if (al_is_null(pat)) {
    return al_cat(scrut, " == null");
  } else if (al_eq(pat, true)) {
    return al_cat(scrut, " == true");
  } else if (al_is_int(pat) || al_is_f64(pat) || al_is_str(pat)) {
    return al_cat(scrut, " == ", xar_kt_render_expr(pat, env, stbl));
  } else if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    const auto vinfo = xar_sw_prescan_lookup("__kt_adts", nm, env, stbl);
    if (!al_is_null(vinfo)) {
      return al_cat(scrut, " is ", xar_kt_qual_type(al_at_c<0>(vinfo), al_at_c<1>(vinfo), env, kw), ".", al_at_c<2>(vinfo));
    } else if (al_equal(nm, "nil")) {
      return al_cat(scrut, " == null");
    } else if (al_equal(nm, "t")) {
      return al_cat(scrut, " == true");
    } else {
      return "true";
    }
  } else if (!al_is_pair(pat)) {
    return "true";
  } else if (al_is_sym(al_head(pat)) && al_eq(al_head(pat), al_sym("quote"))) {
    return al_cat(scrut, " == ", xar_kt_render_quote(al_head(al_tail(pat))));
  } else if (al_is_sym(al_head(pat)) && al_eq(al_head(pat), al_sym("or"))) {
    return al_cat("(", al_string_join(xar_map_list(
      xar_proper_prefix(al_tail(pat)),
      [=](auto p) -> AlVal {
        return xar_kt_pat_cond(p, scrut, env, stbl);
      }
    ), " || "), ")");
  } else if (al_is_sym(al_head(pat)) &&
    al_eq(al_head(pat), al_sym("cons")) &&
    (xar_proper_list_len(al_tail(pat)) == int64_t{2})) {
    return xar_kt_join_conds(
      al_list(
        al_cat(scrut, " is Pair<*, *>"),
        xar_kt_pat_cond(al_head(al_tail(pat)), al_cat(scrut, ".first"), env, stbl),
        xar_kt_pat_cond(al_head(al_tail(al_tail(pat))), al_cat(scrut, ".second"), env, stbl)
      )
    );
  } else if (al_is_sym(al_head(pat)) &&
    (al_eq(al_head(pat), al_sym("list")) || al_eq(al_head(pat), al_sym("vec")))) {
    return xar_kt_join_conds(al_cons(al_cat(scrut, " is List<*> && ", scrut, ".size == ", al_str(xar_proper_list_len(al_tail(pat)))), xar_kt_pat_idx_conds(al_tail(pat), int64_t{0}, scrut, env, stbl, nullptr)));
  } else if (al_is_sym(al_head(pat))) {
    const auto vinfo = xar_sw_prescan_lookup("__kt_adts", al_str(al_head(pat)), env, stbl);
    if (!al_is_null(vinfo)) {
      return xar_kt_join_conds(al_cons(al_cat(scrut, " is ", xar_kt_qual_type(al_at_c<0>(vinfo), al_at_c<1>(vinfo), env, kw), ".", al_at_c<2>(vinfo)), xar_kt_pat_field_conds(al_at_c<5>(vinfo), al_tail(pat), scrut, env, stbl, nullptr)));
    } else if (al_truthy(xar_stbl_has_in_p(al_str(al_head(pat)), env, stbl))) {
      const auto fnms = xar_kt_collect_field_names(
        xar_stbl_get_fields_in(al_str(al_head(pat)), env, stbl),
        kw,
        nullptr
      );
      return xar_kt_join_conds(al_cons(al_cat(scrut, " is ", xar_kt_lookup_pascal(al_str(al_head(pat)), env, stbl, kw)), xar_kt_pat_field_conds(fnms, al_tail(pat), scrut, env, stbl, nullptr)));
    } else {
      return "true";
    }
  } else {
    return "true";
  }
}

/// Emit Kotlin subjectless `when { ... }` branches for guarded or complex `(match ...)` clauses.
// local
[[nodiscard]] std::string xar_kt_render_match_when_clauses(std::string scrut, auto clauses, std::string mode, int64_t lvl, auto env, auto stbl, bool is_adt, bool has_def, auto acc) {
  if (!al_is_pair(clauses)) {
    const auto pad = xar_kt_indent(lvl);
    const auto acc2 = al_if((has_def || al_equal(mode, "void")), [&]() { return acc; }, [&]() { return al_cons(al_cat(pad, "else -> {\n", xar_kt_emit_pass(mode, al_fx_add(lvl, int64_t{1})), pad, "}\n"), acc); });
    return al_bytes_concat(al_reverse(acc2));
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_kt_render_match_when_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, has_def, acc);
    } else {
      const auto [pat, has_g, guard, raw_body] = xar_split_match_clause(cl);
      const auto body = al_if(al_is_null(raw_body), [&]() { return al_list(nullptr); }, [&]() { return raw_body; });
      const auto pad = xar_kt_indent(lvl);
      const auto is_wild = al_or(
        al_eq(pat, al_sym("_")),
        [&]() -> AlVal {
          return al_and(is_adt, [&]() -> AlVal { return al_eq(pat, true); });
        }
      );
      const auto cbase = al_if(al_truthy(is_wild), [&]() { return "true"; }, [&]() { return xar_kt_pat_cond(pat, scrut, env, stbl); });
      const auto bnds = al_if(al_truthy(is_wild), [&]() { return nullptr; }, [&]() { return al_reverse(xar_kt_pat_binds(pat, scrut, env, stbl, nullptr)); });
      const auto is_else = ((!al_truthy(has_g)) && al_equal(cbase, "true"));
      const auto genv = al_if(al_truthy(has_g), [&]() { return xar_sw_guard_env(bnds, env); }, [&]() { return env; });
      const auto gstr = al_if(al_truthy(has_g), [&]() { return xar_kt_render_cond(guard, genv, stbl); }, [&]() { return nullptr; });
      const auto lhs = [&]() -> AlVal {
        if (al_truthy(is_else)) {
          return "else";
        } else if (!al_truthy(has_g)) {
          return cbase;
        } else if (al_equal(cbase, "true")) {
          return gstr;
        } else {
          return al_cat(cbase, " && ", gstr);
        }
      }();
      const auto [env2, bs] = xar_kt_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env, nullptr);
      const auto bstr = xar_kt_render_stmts(body, mode, al_fx_add(lvl, int64_t{1}), env2, stbl, nullptr);
      return xar_kt_render_match_when_clauses(
        scrut,
        al_if(al_truthy(is_else), [&]() { return nullptr; }, [&]() { return rem; }),
        mode,
        lvl,
        env,
        stbl,
        is_adt,
        (has_def || al_truthy(is_else)),
        al_cons(al_cat(pad, lhs, " -> {\n", bs, bstr, pad, "}\n"), acc)
      );
    }
  }
}

/// Check whether any pattern in `pats` binds a variable in Kotlin matching.
// local
[[nodiscard]] bool xar_kt_pats_any_bind_p(auto pats, auto env, auto stbl) {
  if (!al_is_pair(pats)) {
    return false;
  } else if (xar_kt_pat_has_bind_p(al_head(pats), env, stbl)) {
    return true;
  } else {
    return xar_kt_pats_any_bind_p(al_tail(pats), env, stbl);
  }
}

/// Return true when a Kotlin match pattern binds at least one variable (excluding wildcards, literals, and ADT constructors).
// local
[[nodiscard]] bool xar_kt_pat_has_bind_p(auto pat, auto env, auto stbl) {
  if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    return ((!(al_equal(nm, "_"))) &&
      (!(al_equal(nm, "nil"))) &&
      (!(al_equal(nm, "t"))) &&
      al_is_null(xar_sw_prescan_lookup("__kt_adts", nm, env, stbl)));
  } else if (!al_is_pair(pat)) {
    return false;
  } else if (al_is_sym(al_head(pat)) && al_eq(al_head(pat), al_sym("quote"))) {
    return false;
  } else {
    return xar_kt_pats_any_bind_p(al_tail(pat), env, stbl);
  }
}

/// Prepend reversed elements of `xs` onto `acc` for tail-safe list concatenation.
// local
[[nodiscard]] AlVal xar_kt_rev_prepend(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xar_kt_rev_prepend(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Flatten expanded alternatives of a binding `(or ...)` pattern for Kotlin matching.
// local
[[nodiscard]] AlVal xar_kt_expand_or_alts(auto alts, auto env, auto stbl, auto acc) {
  if (!al_is_pair(alts)) {
    return al_reverse(acc);
  } else {
    return xar_kt_expand_or_alts(
      al_tail(alts),
      env,
      stbl,
      xar_kt_rev_prepend(xar_kt_expand_binding_or_pat(al_head(alts), env, stbl), acc)
    );
  }
}

/// Form `(cons h tc)` combinations across `tail-combos` for one head pattern `h`.
// local
[[nodiscard]] AlVal xar_kt_pat_prod_one(auto h, auto tail_combos, auto acc) {
  if (al_is_null(tail_combos)) {
    return acc;
  } else {
    return xar_kt_pat_prod_one(
      h,
      al_tail(tail_combos),
      al_cons(al_cons(h, al_head(tail_combos)), acc)
    );
  }
}

/// Compute the Cartesian product of head pattern choices and tail argument combinations.
// local
[[nodiscard]] AlVal xar_kt_pat_product(auto heads, auto tail_combos, auto acc) {
  if (al_is_null(heads)) {
    return al_reverse(acc);
  } else {
    return xar_kt_pat_product(
      al_tail(heads),
      tail_combos,
      xar_kt_pat_prod_one(al_head(heads), tail_combos, acc)
    );
  }
}

/// Expand each sub-pattern of a compound pattern into argument-list combinations.
// local
[[nodiscard]] AlVal xar_kt_expand_pat_args(auto args, auto env, auto stbl) {
  if (!al_is_pair(args)) {
    return al_list(nullptr);
  } else {
    const auto hs = xar_kt_expand_binding_or_pat(al_head(args), env, stbl);
    const auto tcs = xar_kt_expand_pat_args(al_tail(args), env, stbl);
    if (al_is_pair(hs) && al_is_null(al_tail(hs)) && al_is_pair(tcs) && al_is_null(al_tail(tcs))) {
      return al_list(al_cons(al_head(hs), al_head(tcs)));
    } else {
      return xar_kt_pat_product(hs, tcs, nullptr);
    }
  }
}

/// Expand binding `(or ...)` patterns into per-alternative patterns while keeping non-binding `or` compact.
// local
[[nodiscard]] AlVal xar_kt_expand_binding_or_pat(auto pat, auto env, auto stbl) {
  if ((!al_is_pair(pat)) || (!al_is_sym(al_head(pat))) || al_eq(al_head(pat), al_sym("quote"))) {
    return al_list(pat);
  } else if (al_eq(al_head(pat), al_sym("or"))) {
    if (xar_kt_pats_any_bind_p(al_tail(pat), env, stbl)) {
      return xar_kt_expand_or_alts(al_tail(pat), env, stbl, nullptr);
    } else {
      return al_list(pat);
    }
  } else if (!(xar_kt_pats_any_bind_p(al_tail(pat), env, stbl))) {
    return al_list(pat);
  } else {
    const auto combos = xar_kt_expand_pat_args(al_tail(pat), env, stbl);
    if (al_is_pair(combos) && al_is_null(al_tail(combos))) {
      return al_list(pat);
    } else {
      return xar_map_list(
        combos,
        [=](auto as) -> AlVal {
          return al_cons(al_head(pat), as);
        }
      );
    }
  }
}

/// Prepend `(cons p tail)` for each expanded pattern `p` onto reversed clause accumulator `acc`.
// local
[[nodiscard]] AlVal xar_kt_prepend_expanded(auto pats, auto tail, auto acc) {
  if (al_is_null(pats)) {
    return acc;
  } else {
    return xar_kt_prepend_expanded(al_tail(pats), tail, al_cons(al_cons(al_head(pats), tail), acc));
  }
}

/// Expand Kotlin match clauses containing binding `(or ...)` patterns into separate per-alternative clauses.
// local
[[nodiscard]] AlVal xar_kt_expand_match_clauses(auto clauses, auto env, auto stbl, auto acc) {
  if (!al_is_pair(clauses)) {
    return al_reverse(acc);
  } else {
    const auto cl = al_head(clauses);
    if (!al_is_pair(cl)) {
      return xar_kt_expand_match_clauses(al_tail(clauses), env, stbl, al_cons(cl, acc));
    } else {
      const auto pats = xar_kt_expand_binding_or_pat(al_head(cl), env, stbl);
      return xar_kt_expand_match_clauses(
        al_tail(clauses),
        env,
        stbl,
        xar_kt_prepend_expanded(pats, al_tail(cl), acc)
      );
    }
  }
}

/// Render `(match scrut ...)` as Kotlin `when (scrut)` when unguarded/distinct or `when { ... }` otherwise.
// local
[[nodiscard]] std::string xar_kt_render_match_stmt(auto scrut, auto raw_clauses, std::string mode, int64_t lvl, auto env, auto stbl) {
  const auto clauses = xar_kt_expand_match_clauses(raw_clauses, env, stbl, nullptr);
  const auto pad = xar_kt_indent(lvl);
  const auto sstr = xar_indent_cont(xar_kt_render_expr(scrut, env, stbl), pad);
  const auto is_adt = xar_match_adt_in_p(clauses, env, stbl);
  const auto is_simple_var = al_is_sym(scrut);
  const auto use_subj = xar_kt_when_subj_ok_p(clauses, env, stbl, AlMap{});
  const auto is_exh = al_and(is_adt, [&]() -> AlVal { return xar_kt_adt_exhaustive_p(clauses, env, stbl); });
  if (al_truthy(is_simple_var)) {
    if (al_truthy(use_subj)) {
      return al_cat(pad, "when (", sstr, ") {\n", xar_kt_render_match_subj_clauses(
        sstr,
        clauses,
        mode,
        al_fx_add(lvl, int64_t{1}),
        env,
        stbl,
        al_truthy(is_adt),
        al_truthy(is_exh),
        false,
        nullptr
      ), pad, "}\n");
    } else {
      return al_cat(pad, "when {\n", xar_kt_render_match_when_clauses(
        sstr,
        clauses,
        mode,
        al_fx_add(lvl, int64_t{1}),
        env,
        stbl,
        al_truthy(is_adt),
        false,
        nullptr
      ), pad, "}\n");
    }
  } else {
    const auto [mv, env2] = xar_kt_env_alloc(al_sym("__match"), env);
    if (al_truthy(use_subj)) {
      return al_cat(pad, "val ", mv, " = ", sstr, "\n", pad, "when (", mv, ") {\n", xar_kt_render_match_subj_clauses(
        mv,
        clauses,
        mode,
        al_fx_add(lvl, int64_t{1}),
        env2,
        stbl,
        al_truthy(is_adt),
        al_truthy(is_exh),
        false,
        nullptr
      ), pad, "}\n");
    } else {
      return al_cat(pad, "val ", mv, " = ", sstr, "\n", pad, "when {\n", xar_kt_render_match_when_clauses(
        mv,
        clauses,
        mode,
        al_fx_add(lvl, int64_t{1}),
        env2,
        stbl,
        al_truthy(is_adt),
        false,
        nullptr
      ), pad, "}\n");
    }
  }
}

/// Render `(recv-match ...)` in Kotlin via `alRecv()` / `alRecvTimeout(...)` followed by pattern matching.
// local
[[nodiscard]] std::string xar_kt_render_recv_match_stmt(auto clauses, std::string mode, int64_t lvl, auto env, auto stbl) {
  const auto [pcls, has_after, to_e, abody] = xar_split_recv_clauses(clauses, nullptr);
  const auto pad = xar_kt_indent(lvl);
  if (!al_truthy(has_after)) {
    const auto [mv, env2] = xar_kt_env_alloc(al_sym("__msg"), env);
    return al_cat(pad, "val ", mv, " = alRecv() // recv-match\n", al_if(al_is_null(pcls), [&]() { return xar_kt_emit_pass(mode, lvl); }, [&]() { return xar_kt_render_match_stmt(al_sym(mv), pcls, mode, lvl, env2, stbl); }));
  } else {
    const auto [mv, env2] = xar_kt_env_alloc(al_sym("__msg"), env);
    const auto tstr = xar_kt_render_expr(to_e, env, stbl);
    const auto astr = xar_kt_render_stmts(abody, mode, al_fx_add(lvl, int64_t{1}), env2, stbl, nullptr);
    const auto mstr = al_if(al_is_null(pcls), [&]() { return xar_kt_emit_pass(mode, al_fx_add(lvl, int64_t{1})); }, [&]() { return xar_kt_render_match_stmt(al_sym(mv), pcls, mode, al_fx_add(lvl, int64_t{1}), env2, stbl); });
    return al_cat(pad, "val ", mv, " = alRecvTimeout(", tstr, ") // recv-match\n", pad, "if (", mv, " == null) {\n", astr, pad, "} else {\n", mstr, pad, "}\n");
  }
}

/// Render a single tail, expression, or void Kotlin statement form.
// local
[[nodiscard]] std::string xar_kt_render_one_stmt(auto cur, std::string mode, int64_t lvl, auto env, auto stbl, auto acc) {
  if (!(al_is_pair(cur) && al_is_sym(al_head(cur)))) {
    return al_bytes_concat(al_reverse(al_cons(xar_kt_emit_ret_str(xar_kt_render_expr(cur, env, stbl), mode, lvl), acc)));
  } else {
    const auto hn = al_str(al_head(cur));
    const auto args = al_tail(cur);
    if (al_equal(hn, "progn")) {
      if (al_is_null(args)) {
        return al_bytes_concat(al_reverse(al_cons(xar_kt_emit_pass(mode, lvl), acc)));
      } else {
        return xar_kt_render_stmts(args, mode, lvl, env, stbl, acc);
      }
    } else if (al_equal(hn, "with-arena")) {
      const auto pad = xar_kt_indent(lvl);
      return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "// with-arena\n", xar_kt_render_stmts(
        al_if(al_is_null(args), [&]() { return al_list(nullptr); }, [&]() { return args; }),
        mode,
        lvl,
        env,
        stbl,
        nullptr
      )), acc)));
    } else if (al_truthy(xar_str_eq2(hn, "let", "par-let"))) {
      if (!al_is_pair(args)) {
        return al_bytes_concat(al_reverse(al_cons(xar_kt_emit_pass(mode, lvl), acc)));
      } else {
        const auto bnds = al_head(args);
        const auto body = al_if(al_is_null(al_tail(args)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(args); });
        if (!al_truthy(xar_proper_list_p(bnds))) {
          return xar_kt_render_stmts(body, mode, lvl, env, stbl, acc);
        } else {
          const auto [pbnds, env2, stbl2] = xar_kt_let_prep_loop(bnds, body, env, env, stbl, nullptr);
          const auto cmt = al_if(al_equal(hn, "par-let"), [&]() { return al_cat(xar_kt_indent(lvl), "// par-let\n"); }, [&]() { return ""; });
          const auto bstr = al_cat(cmt, xar_kt_emit_let_bnds(pbnds, lvl, nullptr));
          return xar_kt_render_stmts(body, mode, lvl, env2, stbl2, al_cons(bstr, acc));
        }
      }
    } else if (al_equal(hn, "let*")) {
      if (!al_is_pair(args)) {
        return al_bytes_concat(al_reverse(al_cons(xar_kt_emit_pass(mode, lvl), acc)));
      } else {
        const auto bnds = al_head(args);
        const auto body = al_if(al_is_null(al_tail(args)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(args); });
        if (!al_truthy(xar_proper_list_p(bnds))) {
          return xar_kt_render_stmts(body, mode, lvl, env, stbl, acc);
        } else {
          const auto [env2, stbl2, bstr] = xar_kt_letstar_emit_loop(bnds, body, lvl, env, stbl, nullptr);
          return xar_kt_render_stmts(body, mode, lvl, env2, stbl2, al_cons(bstr, acc));
        }
      }
    } else if (al_truthy(xar_str_eq2(hn, "mv-let", "bind"))) {
      if (!(al_is_pair(args) && al_is_pair(al_tail(args)))) {
        return al_bytes_concat(al_reverse(al_cons(xar_kt_emit_pass(mode, lvl), acc)));
      } else {
        const auto body = al_if(al_is_null(al_tail(al_tail(args))), [&]() { return al_list(nullptr); }, [&]() { return al_tail(al_tail(args)); });
        const auto [env2, bstr] = xar_kt_emit_mvlet(al_head(args), al_head(al_tail(args)), body, lvl, env, stbl);
        return xar_kt_render_stmts(body, mode, lvl, env2, stbl, al_cons(bstr, acc));
      }
    } else if (al_equal(hn, "if") && (xar_proper_list_len(args) >= int64_t{2})) {
      const auto els = al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return al_head(al_tail(al_tail(args))); }, [&]() { return nullptr; });
      return al_bytes_concat(al_reverse(al_cons(xar_kt_render_if_chain(
        al_head(args),
        al_head(al_tail(args)),
        els,
        mode,
        lvl,
        env,
        stbl,
        true,
        nullptr
      ), acc)));
    } else if (al_equal(hn, "cond")) {
      return al_bytes_concat(al_reverse(al_cons(xar_kt_render_cond_stmt(args, mode, lvl, env, stbl), acc)));
    } else if (al_equal(hn, "->>")) {
      return xar_kt_render_stmts(al_list(xar_desugar_thread(args, env)), mode, lvl, env, stbl, acc);
    } else if (al_equal(hn, "case")) {
      if (!al_is_pair(args)) {
        return al_bytes_concat(al_reverse(al_cons(xar_kt_emit_pass(mode, lvl), acc)));
      } else {
        return al_bytes_concat(al_reverse(al_cons(xar_kt_render_case_stmt(al_head(args), al_tail(args), mode, lvl, env, stbl), acc)));
      }
    } else if (al_equal(hn, "match")) {
      if (!al_is_pair(args)) {
        return al_bytes_concat(al_reverse(al_cons(xar_kt_emit_pass(mode, lvl), acc)));
      } else {
        return al_bytes_concat(al_reverse(al_cons(xar_kt_render_match_stmt(al_head(args), al_tail(args), mode, lvl, env, stbl), acc)));
      }
    } else if (al_equal(hn, "recv-match")) {
      return al_bytes_concat(al_reverse(al_cons(xar_kt_render_recv_match_stmt(args, mode, lvl, env, stbl), acc)));
    } else if (al_equal(hn, "error")) {
      const auto vals = xar_kt_render_expr_list(args, env, stbl, nullptr);
      return al_bytes_concat(al_reverse(al_cons(al_cat(xar_kt_indent(lvl), "error(", al_list_head_or(vals, "\"error\""), ")\n"), acc)));
    } else if (al_equal(hn, "setq")) {
      if (!((xar_proper_list_len(args) == int64_t{2}) && al_is_sym(al_head(args)))) {
        return al_bytes_concat(al_reverse(al_cons(xar_kt_emit_pass(mode, lvl), acc)));
      } else {
        const auto pad = xar_kt_indent(lvl);
        const auto vnm = xar_kt_env_lookup(al_str(al_head(args)), env, stbl);
        const auto val = xar_indent_cont(xar_kt_render_expr(al_head(al_tail(args)), env, stbl), pad);
        const auto tail = al_if(al_equal(mode, "void"), [&]() { return ""; }, [&]() { return xar_kt_emit_ret_str(vnm, mode, lvl); });
        return al_bytes_concat(al_reverse(al_cons(al_cat(pad, vnm, " = ", val, "\n", tail), acc)));
      }
    } else if (al_equal(hn, "while")) {
      if (!al_is_pair(args)) {
        return al_bytes_concat(al_reverse(al_cons(xar_kt_emit_pass(mode, lvl), acc)));
      } else {
        const auto pad = xar_kt_indent(lvl);
        const auto cstr = xar_indent_cont(xar_kt_render_cond(al_head(args), env, stbl), pad);
        const auto bstr = xar_kt_render_stmts(
          al_tail(args),
          "void",
          al_fx_add(lvl, int64_t{1}),
          env,
          stbl,
          nullptr
        );
        const auto tail = al_if(al_equal(mode, "void"), [&]() { return ""; }, [&]() { return xar_kt_emit_ret_str("null", mode, lvl); });
        return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "while (", cstr, ") {\n", bstr, pad, "}\n", tail), acc)));
      }
    } else {
      const auto es0 = xar_kt_render_expr(cur, env, stbl);
      const auto es = [&]() -> AlVal {
        if ((al_equal(mode, "ret-typed") || al_equal(mode, "expr-typed")) &&
          (!al_is_null(stbl)) &&
          al_truthy(al_get(stbl, "__kt_ret_long")) &&
          al_truthy(xar_t15_kt_len_call_p(cur))) {
          return al_cat(es0, ".toLong()");
        } else {
          return es0;
        }
      }();
      return al_bytes_concat(al_reverse(al_cons(xar_kt_emit_ret_str(es, mode, lvl), acc)));
    }
  }
}

/// Render a sequence of Alien body forms into Kotlin statements in return, expression, or void mode.
[[nodiscard]] std::string xar_kt_render_stmts(auto stmts, std::string mode, int64_t lvl, auto env, auto stbl, auto acc) {
  if (!al_is_pair(stmts)) {
    return al_bytes_concat(al_reverse(al_cons(xar_kt_emit_pass(mode, lvl), acc)));
  } else {
    const auto cur = al_head(stmts);
    const auto rem = al_tail(stmts);
    if (al_is_pair(rem)) {
      const auto s1 = xar_kt_render_one_stmt(cur, "void", lvl, env, stbl, nullptr);
      return xar_kt_render_stmts(rem, mode, lvl, env, stbl, al_cons(s1, acc));
    } else {
      return xar_kt_render_one_stmt(cur, mode, lvl, env, stbl, acc);
    }
  }
}

/// Allocate a Kotlin function parameter name, renaming bare `_` to a valid identifier (`_unused`) since Kotlin forbids `fun f(_: T)`.
// local
[[nodiscard]] AlVal xar_kt_alloc_fn_param(auto sym, auto env) {
  if (al_is_sym(sym) && (!(al_equal(al_str(sym), "_")))) {
    return xar_kt_env_alloc(sym, env);
  } else {
    return xar_kt_env_alloc(al_sym("_unused"), env);
  }
}

/// Bind function/lambda parameters into Kotlin scope, collecting names, types, `&rest` flag, refinements, and `!unique`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xar_kt_bind_params_loop(auto ps, auto is_macro, auto env, auto stbl, auto acc_n, auto acc_t, auto acc_p, auto acc_u) {
  const auto kw = xar_env_kw(env);
  if (al_is_null(ps)) {
    return std::make_tuple(al_reverse(acc_n), al_reverse(acc_t), nullptr, al_reverse(acc_p), al_reverse(acc_u), env);
  } else if (al_is_pair(ps) &&
    al_is_sym(al_head(ps)) &&
    al_equal(al_string_downcase(al_str(al_head(ps))), "&rest")) {
    if (al_is_pair(al_tail(ps))) {
      const auto [sym, has_ty, ty, has_pred, pred] = xar_split_typed_param(al_head(al_tail(ps)));
      const auto [nm, env2] = xar_kt_alloc_fn_param(sym, env);
      const auto tys = al_if(al_truthy(has_ty), [&]() { return xar_kt_render_type(xar_rest_elem_ty(ty, env, stbl), kw, env, stbl); }, [&]() { return "Any?"; });
      const auto np = al_if(al_truthy(has_pred), [&]() { return al_cons(pred, acc_p); }, [&]() { return acc_p; });
      return std::make_tuple(al_reverse(al_cons(nm, acc_n)), al_reverse(al_cons(tys, acc_t)), true, al_reverse(np), al_reverse(acc_u), env2);
    } else {
      return std::make_tuple(al_reverse(acc_n), al_reverse(acc_t), nullptr, al_reverse(acc_p), al_reverse(acc_u), env);
    }
  } else if (al_is_pair(ps)) {
    const auto [sym, has_ty, ty, has_pred, pred] = xar_split_typed_param(al_head(ps));
    const auto [nm, env2] = xar_kt_alloc_fn_param(sym, env);
    const auto tys = al_if(al_truthy(has_ty), [&]() { return xar_kt_render_type(xar_t21_bor_erase(ty), kw, env, stbl); }, [&]() { return "Any?"; });
    const auto np = al_if(al_truthy(has_pred), [&]() { return al_cons(pred, acc_p); }, [&]() { return acc_p; });
    const auto nu = al_if((al_truthy(has_ty) && al_truthy(xar_ty_is_unique_p(ty))), [&]() { return al_cons(al_cat(nm, ": ", al_str(ty)), acc_u); }, [&]() { return acc_u; });
    return xar_kt_bind_params_loop(
      al_tail(ps),
      is_macro,
      env2,
      stbl,
      al_cons(nm, acc_n),
      al_cons(tys, acc_t),
      np,
      nu
    );
  } else if (al_is_sym(ps)) {
    const auto [nm, env2] = xar_kt_alloc_fn_param(ps, env);
    return std::make_tuple(al_reverse(al_cons(nm, acc_n)), al_reverse(al_cons("Any?", acc_t)), is_macro, al_reverse(acc_p), al_reverse(acc_u), env2);
  } else {
    return std::make_tuple(al_reverse(acc_n), al_reverse(acc_t), nullptr, al_reverse(acc_p), al_reverse(acc_u), env);
  }
}

/// Bind a parameter list in a fresh local used-set and merge bound names into the outer scope.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xar_kt_bind_params(auto params, auto is_macro, auto env0, auto stbl) {
  const auto top_used = xar_env_used(env0);
  const auto param_env0 = xar_env_with_used(env0, AlMap{});
  const auto [pnames, ptypes, has_rest, preqs, uniq_ps, env1_raw] = xar_kt_bind_params_loop(
    params,
    is_macro,
    param_env0,
    stbl,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto env1 = xar_env_with_used(
    env1_raw,
    xar_merge_used_loop(al_map_keys(xar_env_used(env1_raw)), top_used)
  );
  return std::make_tuple(pnames, ptypes, has_rest, preqs, uniq_ps, env1);
}

/// Format Kotlin function parameter declarations (`a: Long`, or `vararg rest: T` for `&rest`).
// local
[[nodiscard]] std::string xar_kt_fmt_fn_params(auto pnames, auto ptypes, auto has_rest, auto acc) {
  if (al_is_null(pnames)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto nm = al_head(pnames);
    const auto ty = al_head(ptypes);
    const auto is_last = al_is_null(al_tail(pnames));
    const auto entry = al_if((al_truthy(has_rest) && al_truthy(is_last)), [&]() { return al_cat("vararg ", nm, ": ", ty); }, [&]() { return al_cat(nm, ": ", ty); });
    return xar_kt_fmt_fn_params(al_tail(pnames), al_tail(ptypes), has_rest, al_cons(entry, acc));
  }
}

/// Emit Kotlin `require(...)` or `check(...)` contract assertions at indentation `lvl`.
// local
[[nodiscard]] std::string xar_kt_render_contracts(auto exprs, std::string fn_nm, std::string kind, int64_t lvl, auto env, auto stbl, auto acc) {
  if (al_is_null(exprs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto es = xar_kt_render_cond(al_head(exprs), env, stbl);
    const auto line = al_cat(xar_kt_indent(lvl), fn_nm, "(", es, ") { \"", kind, " contract failed\" }\n");
    return xar_kt_render_contracts(al_tail(exprs), fn_nm, kind, lvl, env, stbl, al_cons(line, acc));
  }
}

/// Emit Kotlin `// decreases: ...` contract notes at indentation `lvl`.
// local
[[nodiscard]] std::string xar_kt_render_contract_cmts(auto exprs, std::string kind, int64_t lvl, auto env, auto stbl, auto acc) {
  if (al_is_null(exprs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto es = xar_sanitize_comment(xar_kt_render_expr(al_head(exprs), env, stbl), nullptr);
    const auto line = al_cat(xar_kt_indent(lvl), "// ", kind, ": ", es, "\n");
    return xar_kt_render_contract_cmts(al_tail(exprs), kind, lvl, env, stbl, al_cons(line, acc));
  }
}

/// Render a Kotlin function body, wrapping in a `val result = ...` check block when `ensures` contracts exist.
// local
[[nodiscard]] std::string xar_kt_render_fn_body(auto body, std::string ret_mode, std::string ret_ann, int64_t lvl, auto ens, auto env1, auto stbl) {
  if (al_is_null(ens)) {
    return xar_kt_render_stmts(body, ret_mode, lvl, env1, stbl, nullptr);
  } else {
    const auto [res_nm, env_ens] = xar_kt_env_alloc(al_sym("result"), env1);
    const auto pad = xar_kt_indent(lvl);
    const auto res_bind = [&]() -> AlVal {
      if (al_is_null(al_tail(body)) && (!al_truthy(xar_go_compound_form_p(al_head(body))))) {
        return al_cat(pad, "val ", res_nm, " = ", xar_kt_render_expr(al_head(body), env1, stbl), "\n");
      } else {
        return al_cat(pad, "val ", res_nm, ": ", ret_ann, " = run {\n", xar_kt_render_stmts(
          body,
          (al_equal(ret_mode, "ret-typed") ? al_str("expr-typed") : al_str("expr")),
          al_fx_add(lvl, int64_t{1}),
          env1,
          stbl,
          nullptr
        ), pad, "}\n");
      }
    }();
    return al_cat(res_bind, xar_kt_render_contracts(ens, "check", "ensures", lvl, env_ens, stbl, nullptr), pad, "return ", res_nm, "\n");
  }
}

/// Record `Boolean` and `String`-typed Kotlin parameters in `stbl` so conditions and `len` lower natively.
[[nodiscard]] AlVal xar_kt_record_param_types(auto pnames, auto ptypes, auto stbl) {
  if (al_is_null(pnames) || al_is_null(ptypes)) {
    return stbl;
  } else {
    const auto nm = al_head(pnames);
    const auto ty = al_head(ptypes);
    const auto s1 = al_if(al_equal(ty, "Boolean"), [&]() { return xar_kt_put_in(stbl, "__kt_lbools", nm, true); }, [&]() { return stbl; });
    const auto s2 = al_if(al_truthy(xar_kt_is_string_ty_p(ty)), [&]() { return xar_kt_put_in(s1, "__kt_lstrs", nm, true); }, [&]() { return s1; });
    return xar_kt_record_param_types(al_tail(pnames), al_tail(ptypes), s2);
  }
}

/// Render a `def`/`def-`/`defun`/`defmacro` form as an idiomatic Kotlin `fun` or `private fun`.
// local
[[nodiscard]] std::string xar_kt_render_defun_env(auto form, std::string kind_tag, int64_t lvl, auto env0, auto stbl) {
  const auto [_fn_sym, fn_raw, tparams0] = xar_split_fn_hdr(al_head(al_tail(form)));
  const auto [tparams_all, evars] = xar_partition_tparams(tparams0);
  const auto lenvs = xar_t12_len_tparams(form, tparams_all);
  const auto tparams = xar_t12_strip_len_tps(tparams_all, lenvs, nullptr);
  const auto params = al_head(al_tail(al_tail(form)));
  const auto rest = al_tail(al_tail(al_tail(form)));
  const auto kw = xar_env_kw(env0);
  const auto pad = xar_kt_indent(lvl);
  const auto fn_name = xar_kt_sanitize_ident(fn_raw, kw);
  const auto mod_ctx = xar_env_to_mod_ctx(env0);
  const auto [tvars, tpset0] = xar_disambig_tparams(tparams, kw, true);
  const auto tpset_own = xar_t12_tpset_with_lens(tpset0, lenvs);
  const auto tpset = xar_t15_sk_merge_tpset(
    al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__cur_tpset"); }),
    tpset_own
  );
  const auto evset = al_if(al_is_null(evars), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(evars, AlMap{}); });
  const auto stbl_tp = xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset);
  const auto vis = [&]() -> AlVal {
    if (al_equal(kind_tag, "local")) {
      return "private ";
    } else if (al_equal(kind_tag, "override")) {
      return "override ";
    } else {
      return "";
    }
  }();
  if (!(al_is_null(params) || al_is_pair(params) || al_is_sym(params))) {
    return al_cat(pad, vis, "val ", fn_name, " = ", xar_kt_render_expr(params, env0, stbl), "\n\n");
  } else {
    const auto [tvars_all, wparams, stbl_w] = xar_t15_kt_prep_where(
      xar_t15_where(al_head(al_tail(form))),
      tvars,
      params,
      tpset,
      env0,
      stbl_tp
    );
    const auto [has_ret, raw_ret, has_cap, cap_spec, reqs0, ens0, decs, body] = xar_split_defun_parts_ev(rest, evset);
    const auto [ret_ty_expr, has_rpred, rpred] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
      if (al_truthy(has_ret)) {
        return xar_split_ret_refinement_tp(raw_ret, stbl_w, tpset, mod_ctx);
      } else {
        return std::make_tuple(nullptr, nullptr, nullptr);
      }
    }();
    const auto [pnames, ptypes, has_rest, param_reqs, uniq_ps, env1] = xar_kt_bind_params(params, al_equal(kind_tag, "macro"), env0, stbl_w);
    const auto tdecl = al_if(al_is_null(tvars_all), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(tvars_all, ", "), "> "); });
    const auto stbl_m = al_put(al_put(al_put(stbl_w, "__kt_lbools", AlMap{}), "__kt_lstrs", AlMap{}), "__kt_muts", xar_sk_collect_muts(body, AlMap{}));
    const auto stbl_fn0 = xar_stbl_with_param_tys(xar_kt_record_param_types(pnames, ptypes, stbl_m), params);
    const auto reqs = xar_append_fast(param_reqs, reqs0);
    const auto ens = al_if(al_truthy(has_rpred), [&]() { return al_cons(rpred, ens0); }, [&]() { return ens0; });
    const auto ret_ann = al_if(al_truthy(has_ret), [&]() { return xar_kt_render_type_tp(ret_ty_expr, kw, env1, stbl_fn0, tpset); }, [&]() { return "Any?"; });
    const auto stbl_fn = al_if(al_equal(ret_ann, "Long"), [&]() { return al_put(stbl_fn0, "__kt_ret_long", true); }, [&]() { return stbl_fn0; });
    const auto ret_mode = (al_equal(ret_ann, "Any?") ? "ret" : "ret-typed");
    const auto cap_s = [&]() -> AlVal {
      if (al_truthy(has_cap)) {
        return xar_fmt_cap_spec(cap_spec);
      } else if (!al_is_null(evars)) {
        return al_string_join(evars, " ");
      } else {
        return nullptr;
      }
    }();
    const auto m_cmt = al_if(al_equal(kind_tag, "macro"), [&]() { return al_cat(pad, "// macro\n"); }, [&]() { return ""; });
    const auto c_cmt = al_if(al_is_null(cap_s), [&]() { return ""; }, [&]() { return al_cat(pad, "// !caps: ", xar_sanitize_comment(cap_s, nullptr), "\n"); });
    const auto u_all = al_if((al_truthy(has_ret) && al_truthy(xar_ty_is_unique_p(ret_ty_expr))), [&]() { return xar_append_fast(uniq_ps, al_list(al_cat("-> ", al_str(ret_ty_expr)))); }, [&]() { return uniq_ps; });
    const auto u_cmt = al_if(al_is_null(u_all), [&]() { return ""; }, [&]() { return al_cat(pad, "// !unique: ", xar_sanitize_comment(al_string_join(u_all, ", "), nullptr), "\n"); });
    const auto pstr = xar_t15_sk_join_params(wparams, xar_kt_fmt_fn_params(pnames, ptypes, has_rest, nullptr));
    const auto blvl = al_fx_add(lvl, int64_t{1});
    return al_cat(m_cmt, c_cmt, u_cmt, pad, vis, "fun ", tdecl, fn_name, "(", pstr, "): ", ret_ann, " {\n", xar_kt_render_contract_cmts(decs, "decreases", blvl, env1, stbl_fn, nullptr), xar_kt_render_contracts(reqs, "require", "requires", blvl, env1, stbl_fn, nullptr), xar_kt_render_fn_body(body, ret_mode, ret_ann, blvl, ens, env1, stbl_fn), pad, "}\n\n");
  }
}

/// Format Kotlin `data class` constructor properties (`val field: Type`).
// local
[[nodiscard]] AlVal xar_kt_struct_prop_list(auto fields, auto env, auto stbl, auto kw, auto tpset, int64_t idx, auto acc) {
  if (!al_is_pair(fields)) {
    return al_reverse(acc);
  } else {
    const auto [fsym, has_ty, ty] = xar_split_typed_item(al_head(fields));
    const auto fnm = al_if(al_is_sym(fsym), [&]() { return xar_kt_field_ident(al_str(fsym), kw); }, [&]() { return al_cat("v", al_str(idx)); });
    const auto fty = al_if(al_truthy(has_ty), [&]() { return xar_kt_render_type_tp(ty, kw, env, stbl, tpset); }, [&]() { return "Any?"; });
    return xar_kt_struct_prop_list(
      al_tail(fields),
      env,
      stbl,
      kw,
      tpset,
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cat("val ", fnm, ": ", fty), acc)
    );
  }
}

/// Render `(struct ...)` / `(defstruct ...)` as a Kotlin `data class` (or `class` when empty).
// local
[[nodiscard]] std::string xar_kt_render_struct_env(auto form, int64_t lvl, auto env, auto stbl) {
  const auto [_ssym, sname_raw, tparams] = xar_split_type_hdr(al_head(al_tail(form)));
  const auto kw = xar_env_kw(env);
  const auto pad = xar_kt_indent(lvl);
  const auto cname = xar_kt_lookup_pascal(sname_raw, env, stbl, kw);
  const auto [tvars, tpset] = xar_disambig_tparams(tparams, kw, true);
  const auto tdecl = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(tvars, ", "), ">"); });
  const auto stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
  const auto fields = xar_struct_fields_ctx(
    form,
    stbl_tp,
    al_if(al_is_null(tpset), [&]() { return AlMap{}; }, [&]() { return tpset; }),
    xar_env_to_mod_ctx(env)
  );
  const auto props = xar_kt_struct_prop_list(fields, env, stbl_tp, kw, tpset, int64_t{0}, nullptr);
  if (al_is_null(props)) {
    return al_cat(pad, "class ", cname, tdecl, "\n\n");
  } else if ((xar_proper_list_len(props) <= int64_t{2}) &&
    (al_len(al_string_join(props, ", ")) <= int64_t{72})) {
    return al_cat(pad, "data class ", cname, tdecl, "(", al_string_join(props, ", "), ")\n\n");
  } else {
    const auto pad1 = xar_kt_indent(al_fx_add(lvl, int64_t{1}));
    return al_cat(pad, "data class ", cname, tdecl, "(\n", pad1, al_string_join(props, al_cat(",\n", pad1)), "\n", pad, ")\n\n");
  }
}

/// Check whether a type expression places any declared type variable in a contravariant `(fn (args...) ...)` parameter position.
// local
[[nodiscard]] bool xar_kt_contra_ty_p(auto ty, auto tpset) {
  if (!al_is_pair(ty)) {
    return false;
  } else if (al_is_sym(al_head(ty)) &&
    al_truthy(xar_str_eq2(al_string_downcase(al_str(al_head(ty))), "fn", "function")) &&
    al_is_pair(al_tail(ty))) {
    return (xar_kt_mentions_any_tp_p(al_head(al_tail(ty)), tpset) ||
      (al_is_pair(al_tail(al_tail(ty))) &&
        xar_kt_contra_ty_p(al_head(al_tail(al_tail(ty))), tpset)));
  } else {
    return (xar_kt_contra_ty_p(al_head(ty), tpset) || xar_kt_contra_ty_p(al_tail(ty), tpset));
  }
}

/// Check whether a type expression mentions any type parameter key in `tpset`.
// local
[[nodiscard]] bool xar_kt_mentions_any_tp_p(auto ty, auto tpset) {
  if (al_is_null(tpset)) {
    return false;
  } else if (al_is_sym(ty)) {
    return al_has(tpset, al_string_downcase(al_str(ty)));
  } else if (al_is_pair(ty)) {
    return (xar_kt_mentions_any_tp_p(al_head(ty), tpset) ||
      xar_kt_mentions_any_tp_p(al_tail(ty), tpset));
  } else {
    return false;
  }
}

/// Build `<out A, out B>` or `<A, B>` type parameter header for a Kotlin `sealed interface`.
// local
[[nodiscard]] std::string xar_kt_fmt_sealed_tparams(auto tvars, bool covar) {
  if (al_is_null(tvars)) {
    return "";
  } else {
    return al_cat("<", al_string_join(xar_map_list(
      tvars,
      [=](auto v) -> AlVal {
        if (covar) {
          return al_cat("out ", v);
        } else {
          return v;
        }
      }
    ), ", "), ">");
  }
}

/// Build `<Nothing, ...>` supertype arguments for a covariant Kotlin `data object` ADT variant.
// local
[[nodiscard]] std::string xar_kt_nothing_args(auto tvars) {
  if (al_is_null(tvars)) {
    return "";
  } else {
    return al_cat("<", al_string_join(xar_map_list(
      tvars,
      [=]([[maybe_unused]] auto _v) -> AlVal {
        return "Nothing";
      }
    ), ", "), ">");
  }
}

/// Render each variant of a `(data ...)` declaration inside a Kotlin `sealed interface`.
// local
[[nodiscard]] std::string xar_kt_render_data_variants(auto vs, int64_t lvl, std::string tname, auto tvars, bool covar, auto env, auto stbl, auto kw, auto tpset, auto acc) {
  if (!al_is_pair(vs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto v = al_head(vs);
    const auto vraw = al_if(al_is_pair(v), [&]() { return al_str(al_head(v)); }, [&]() { return al_str(v); });
    const auto vcls = xar_kt_pascal_ident(vraw, kw);
    const auto fields = al_if(al_is_pair(v), [&]() { return al_tail(v); }, [&]() { return nullptr; });
    const auto pad = xar_kt_indent(lvl);
    const auto tuse = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(tvars, ", "), ">"); });
    const auto tdecl = xar_kt_fmt_sealed_tparams(tvars, covar);
    const auto line = [&]() -> AlVal {
      if (al_is_null(fields)) {
        if (al_is_null(tvars) || covar) {
          return al_cat(pad, "data object ", vcls, " : ", tname, xar_kt_nothing_args(tvars), "\n");
        } else {
          return al_cat(pad, "class ", vcls, tdecl, " : ", tname, tuse, "\n");
        }
      } else {
        const auto props = xar_kt_struct_prop_list(fields, env, stbl, kw, tpset, int64_t{0}, nullptr);
        return al_cat(pad, "data class ", vcls, tdecl, "(", al_string_join(props, ", "), ") : ", tname, tuse, "\n");
      }
    }();
    return xar_kt_render_data_variants(
      al_tail(vs),
      lvl,
      tname,
      tvars,
      covar,
      env,
      stbl,
      kw,
      tpset,
      al_cons(line, acc)
    );
  }
}

/// Render `(data ...)` as an idiomatic Kotlin `sealed interface` with nested `data class` / `data object` variants.
// local
[[nodiscard]] std::string xar_kt_render_data_env(auto form, int64_t lvl, auto env, auto stbl) {
  const auto [_tsym, tname_raw, tparams] = xar_split_type_hdr(al_head(al_tail(form)));
  const auto kw = xar_env_kw(env);
  const auto pad = xar_kt_indent(lvl);
  const auto tname = xar_kt_lookup_pascal(tname_raw, env, stbl, kw);
  const auto vs = al_tail(al_tail(form));
  const auto [tvars, tpset] = xar_disambig_tparams(tparams, kw, true);
  const auto stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
  const auto covar = ((!al_is_null(tvars)) && (!(xar_kt_contra_ty_p(vs, tpset))));
  const auto tdecl = xar_kt_fmt_sealed_tparams(tvars, al_truthy(covar));
  return al_cat(pad, "sealed interface ", tname, tdecl, " {\n", xar_kt_render_data_variants(
    vs,
    al_fx_add(lvl, int64_t{1}),
    tname,
    tvars,
    al_truthy(covar),
    env,
    stbl_tp,
    kw,
    tpset,
    nullptr
  ), pad, "}\n\n");
}

/// Render `(type Alias Target)` as a Kotlin `typealias`.
// local
[[nodiscard]] std::string xar_kt_render_type_alias_env(auto form, int64_t lvl, auto env, auto stbl) {
  const auto [_tsym, tname_raw, tparams] = xar_split_type_hdr(al_head(al_tail(form)));
  const auto kw = xar_env_kw(env);
  const auto pad = xar_kt_indent(lvl);
  const auto cname = xar_kt_lookup_pascal(tname_raw, env, stbl, kw);
  const auto [tvars, tpset] = xar_disambig_tparams(tparams, kw, true);
  const auto tdecl = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(tvars, ", "), ">"); });
  const auto stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
  const auto rhs = xar_kt_render_type_tp(al_head(al_tail(al_tail(form))), kw, env, stbl_tp, tpset);
  return al_cat(pad, "typealias ", cname, tdecl, " = ", rhs, "\n\n");
}

/// Render trait method signatures inside a Kotlin `interface`.
// local
[[nodiscard]] std::string xar_kt_trait_methods(auto ms, int64_t lvl, auto env, auto stbl, auto kw, auto tpset, auto acc) {
  if (al_is_null(ms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto [mraw, params, has_ret, ret] = xar_trait_method_parts(al_head(ms));
    const auto [pn, pt, _hr, _pr, _uq, _e2] = xar_kt_bind_params(params, nullptr, env, stbl);
    const auto rty = al_if(al_truthy(has_ret), [&]() { return xar_kt_render_type_tp(ret, kw, env, stbl, tpset); }, [&]() { return "Any?"; });
    return xar_kt_trait_methods(
      al_tail(ms),
      lvl,
      env,
      stbl,
      kw,
      tpset,
      al_cons(al_cat(xar_kt_indent(lvl), "fun ", xar_kt_sanitize_ident(mraw, kw), "(", xar_kt_fmt_fn_params(pn, pt, nullptr, nullptr), "): ", rty, "\n"), acc)
    );
  }
}

/// Render a `(trait ...)` declaration as a Kotlin `interface` (dispatching Wave-T15 traits to multi-param/assoc interfaces).
// local
[[nodiscard]] std::string xar_kt_render_trait_env(auto f, int64_t lvl, auto env, auto stbl) {
  if (al_truthy(xar_t18b_trait_is_dyn_p(f))) {
    return xar_t18b_kt_dyn_trait(f, lvl, env, stbl);
  } else if (al_truthy(xar_t15_trait_p(f))) {
    return al_cat(xar_t18b_trait_eff_comment(f, al_cat(xar_kt_indent(lvl), "// ")), xar_t15_kt_render_trait(f, lvl, env, stbl));
  } else {
    const auto [traw, tyvar] = xar_trait_hdr(f);
    const auto kw = xar_env_kw(env);
    const auto pad = xar_kt_indent(lvl);
    const auto tname = xar_kt_lookup_pascal(traw, env, stbl, kw);
    const auto tv = al_if(al_equal(tyvar, ""), [&]() { return ""; }, [&]() { return xar_kt_pascal_ident(tyvar, kw); });
    const auto tpset = al_if(al_equal(tyvar, ""), [&]() { return nullptr; }, [&]() { return al_put(AlMap{}, tyvar, tv); });
    const auto stbl_tp = xar_stbl_with_tpset(stbl, tpset);
    return al_cat(xar_t18b_trait_eff_comment(f, al_cat(pad, "// ")), pad, "interface ", tname, al_if(al_equal(tv, ""), [&]() { return ""; }, [&]() { return al_cat("<", tv, ">"); }), " {\n", xar_kt_trait_methods(
      xar_trait_methods(f),
      al_fx_add(lvl, int64_t{1}),
      env,
      stbl_tp,
      kw,
      tpset,
      nullptr
    ), pad, "}\n\n");
  }
}

/// Extract bare type-parameter symbols from a parameterized impl's constraint list (`((s Store))` -> `(s)`).
// local
[[nodiscard]] AlVal xar_kt_impl_tp_syms(auto cs, auto acc) {
  if (!al_is_pair(cs)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cs);
    const auto s = al_if(al_is_pair(c), [&]() { return al_head(c); }, [&]() { return c; });
    return xar_kt_impl_tp_syms(
      al_tail(cs),
      al_if(al_is_sym(s), [&]() { return al_cons(s, acc); }, [&]() { return acc; })
    );
  }
}

/// Attach enclosing impl type-parameter symbols onto an impl member's `def` header when non-empty.
// local
[[nodiscard]] AlVal xar_kt_impl_add_tparams(auto d, auto tps) {
  if (al_is_null(tps)) {
    return d;
  } else {
    const auto hdr = al_head(al_tail(d));
    if (al_is_sym(hdr)) {
      return al_cons(al_head(d), al_cons(al_cons(hdr, tps), al_tail(al_tail(d))));
    } else if (al_is_pair(hdr)) {
      return al_cons(al_head(d), al_cons(al_cons(al_head(hdr), xar_append_fast(tps, al_tail(hdr))), al_tail(al_tail(d))));
    } else {
      return d;
    }
  }
}

/// Check whether raw Alien type expression `ty` mentions lowercased trait type variable `tyvar`.
// local
[[nodiscard]] bool xar_kt_mentions_tyvar_p(auto ty, std::string tyvar) {
  if (al_is_sym(ty)) {
    return al_equal(al_string_downcase(al_str(ty)), tyvar);
  } else if (al_is_pair(ty)) {
    return (xar_kt_mentions_tyvar_p(al_head(ty), tyvar) || xar_kt_mentions_tyvar_p(al_tail(ty), tyvar));
  } else {
    return false;
  }
}

/// Return the 0-based index of the first parameter whose raw type equals `tyvar`, or -1 if absent.
// local
[[nodiscard]] int64_t xar_kt_find_tyvar_param(auto ps, std::string tyvar, int64_t idx) {
  if (!al_is_pair(ps)) {
    return int64_t{-1};
  } else {
    const auto [_psym, has_ty, ty] = xar_split_typed_item(al_head(ps));
    if (al_truthy(has_ty) && al_is_sym(ty) && al_equal(al_string_downcase(al_str(ty)), tyvar)) {
      return idx;
    } else {
      return xar_kt_find_tyvar_param(al_tail(ps), tyvar, al_fx_add(idx, int64_t{1}));
    }
  }
}

/// Count top-level commas at nesting depth 1 inside `<...>` of a Kotlin type string, or -1 if unbalanced.
// local
[[nodiscard]] int64_t xar_kt_count_targs_loop(std::string s, int64_t i, int64_t end, int64_t depth, int64_t commas) {
  if (i >= end) {
    if (depth == int64_t{1}) {
      return commas;
    } else {
      return int64_t{-1};
    }
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{60}) {
      return xar_kt_count_targs_loop(
        s,
        al_fx_add(i, int64_t{1}),
        end,
        al_fx_add(depth, int64_t{1}),
        commas
      );
    } else if (c == int64_t{62}) {
      if (depth <= int64_t{1}) {
        return int64_t{-1};
      } else {
        return xar_kt_count_targs_loop(
          s,
          al_fx_add(i, int64_t{1}),
          end,
          al_fx_sub(depth, int64_t{1}),
          commas
        );
      }
    } else if ((c == int64_t{44}) && (depth == int64_t{1})) {
      return xar_kt_count_targs_loop(
        s,
        al_fx_add(i, int64_t{1}),
        end,
        depth,
        al_fx_add(commas, int64_t{1})
      );
    } else {
      return xar_kt_count_targs_loop(s, al_fx_add(i, int64_t{1}), end, depth, commas);
    }
  }
}

/// Build `n` star-projection tokens joined by `", "` (`1` -> `"*"`, `2` -> `"*, *"`).
// local
[[nodiscard]] std::string xar_kt_stars(int64_t n, auto acc) {
  if (n <= int64_t{0}) {
    return al_string_join(acc, ", ");
  } else {
    return xar_kt_stars(al_fx_sub(n, int64_t{1}), al_cons("*", acc));
  }
}

/// Erase top-level Kotlin generic type arguments to star projections (`Wrap<S>` -> `Wrap<*>`); nil if invalid in `is`.
// local
[[nodiscard]] AlVal xar_kt_erased_ty(std::string raw) {
  const auto s = xar_trim(xar_strip_blk_cmts(raw));
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return nullptr;
  } else if (al_equal(s, "Any") || al_equal(s, "Any?")) {
    return "Any?";
  } else if ((al_at_c<0>(s) == int64_t{40}) || (al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{63})) {
    return nullptr;
  } else {
    const auto lt = al_bytes_find_byte(s, int64_t{0}, int64_t{60});
    if (lt < int64_t{0}) {
      return s;
    } else if (!(al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{62})) {
      return nullptr;
    } else {
      const auto commas = xar_kt_count_targs_loop(
        s,
        al_fx_add(lt, int64_t{1}),
        al_fx_sub(n, int64_t{1}),
        int64_t{1},
        int64_t{0}
      );
      if (commas < int64_t{0}) {
        return nullptr;
      } else {
        return al_cat(al_sub(s, int64_t{0}, al_fx_add(lt, int64_t{1})), xar_kt_stars(al_fx_add(commas, int64_t{1}), nullptr), ">");
      }
    }
  }
}

/// Check whether an impl form defines a member whose lowercased name equals `mlow`.
// local
[[nodiscard]] bool xar_kt_impl_has_method_p(auto ifrm, std::string mlow) {
  return (!(al_is_null(al_head(xar_filter(
    xar_impl_members(ifrm),
    [=](auto d) -> AlVal {
      return al_equal(al_string_downcase(xar_impl_member_name(d)), mlow);
    }
  )))));
}

/// Build argument expressions for one `when` branch of a Kotlin unary-trait fallback dispatcher.
// local
[[nodiscard]] AlVal xar_kt_fwd_call_args(auto pnames, auto raw_ps, int64_t ridx, std::string tyvar, std::string full_ty, std::string erased, bool is_param, int64_t idx, auto acc) {
  if ((!al_is_pair(pnames)) || (!al_is_pair(raw_ps))) {
    return al_reverse(acc);
  } else {
    const auto pnm = al_head(pnames);
    const auto [_ps, has_ty, pty] = xar_split_typed_item(al_head(raw_ps));
    const auto arg = [&]() -> AlVal {
      if (idx == ridx) {
        if ((!is_param) && (!(al_equal(erased, full_ty)))) {
          return al_cat("(", pnm, " as ", full_ty, ")");
        } else {
          return pnm;
        }
      } else if (al_truthy(has_ty) && al_is_sym(pty) && al_equal(al_string_downcase(al_str(pty)), tyvar)) {
        return al_cat("(", pnm, " as ", (is_param ? erased : full_ty), ")");
      } else {
        return pnm;
      }
    }();
    return xar_kt_fwd_call_args(
      al_tail(pnames),
      al_tail(raw_ps),
      ridx,
      tyvar,
      full_ty,
      erased,
      is_param,
      al_fx_add(idx, int64_t{1}),
      al_cons(arg, acc)
    );
  }
}

/// Build `is T -> method(...)` branches across all impl records for one unary trait method, or `'skip`.
// local
[[nodiscard]] AlVal xar_kt_fwd_branches(auto recs, std::string mlow, std::string mname, int64_t ridx, std::string tyvar, auto pnames, auto raw_ps, auto cm, std::string pad1, auto env, auto stbl, auto kw, auto seen, auto acc) {
  if (!al_is_pair(recs)) {
    return al_reverse(acc);
  } else {
    const auto r = al_head(recs);
    const auto ifrm = xar_impl_rec_form(r);
    const auto imod = xar_impl_rec_mod(r);
    if (!(xar_kt_impl_has_method_p(ifrm, mlow))) {
      return xar_kt_fwd_branches(
        al_tail(recs),
        mlow,
        mname,
        ridx,
        tyvar,
        pnames,
        raw_ps,
        cm,
        pad1,
        env,
        stbl,
        kw,
        seen,
        acc
      );
    } else {
      const auto [_tr, ity] = xar_impl_hdr(ifrm);
      const auto cs = xar_impl_cons(ifrm);
      const auto is_param = al_is_pair(cs);
      const auto raw_tps = al_if(al_truthy(is_param), [&]() { return xar_tparam_strs(xar_kt_impl_tp_syms(cs, nullptr), nullptr); }, [&]() { return nullptr; });
      const auto [_tvs, tpset] = xar_disambig_tparams(raw_tps, kw, true);
      const auto stbl_i = al_if(al_is_null(tpset), [&]() { return stbl; }, [&]() { return xar_stbl_with_tpset(stbl, tpset); });
      const auto full_ty = xar_trim(xar_strip_blk_cmts(xar_kt_render_type_tp(ity, kw, env, stbl_i, tpset)));
      const auto erased = xar_kt_erased_ty(full_ty);
      if (al_is_null(erased) || al_equal(erased, "Any?")) {
        return al_sym("skip");
      } else if (al_has(seen, erased)) {
        return xar_kt_fwd_branches(
          al_tail(recs),
          mlow,
          mname,
          ridx,
          tyvar,
          pnames,
          raw_ps,
          cm,
          pad1,
          env,
          stbl,
          kw,
          seen,
          acc
        );
      } else {
        const auto cpfx = al_if((al_is_null(imod) || al_equal(imod, cm)), [&]() { return ""; }, [&]() { return al_cat(xar_kt_mod_ns(imod, kw), "."); });
        const auto cargs = xar_kt_fwd_call_args(
          pnames,
          raw_ps,
          ridx,
          tyvar,
          full_ty,
          erased,
          al_truthy(is_param),
          int64_t{0},
          nullptr
        );
        const auto line = al_cat(pad1, "is ", erased, " -> ", cpfx, mname, "(", al_string_join(cargs, ", "), ")\n");
        return xar_kt_fwd_branches(
          al_tail(recs),
          mlow,
          mname,
          ridx,
          tyvar,
          pnames,
          raw_ps,
          cm,
          pad1,
          env,
          stbl,
          kw,
          al_put(seen, erased, true),
          al_cons(line, acc)
        );
      }
    }
  }
}

/// Build parameter type strings for a Kotlin unary-trait fallback dispatcher (`Any?` wherever `tyvar` appears).
// local
[[nodiscard]] AlVal xar_kt_fwd_param_tys(auto raw_ps, std::string tyvar, auto kw, auto env, auto stbl, auto acc) {
  if (!al_is_pair(raw_ps)) {
    return al_reverse(acc);
  } else {
    const auto [_ps, has_ty, pty] = xar_split_typed_item(al_head(raw_ps));
    const auto tstr = [&]() -> AlVal {
      if (!al_truthy(has_ty)) {
        return "Any?";
      } else if (xar_kt_mentions_tyvar_p(pty, tyvar)) {
        return "Any?";
      } else {
        return xar_kt_render_type_tp(pty, kw, env, stbl, nullptr);
      }
    }();
    return xar_kt_fwd_param_tys(al_tail(raw_ps), tyvar, kw, env, stbl, al_cons(tstr, acc));
  }
}

/// Find the trait method declaration matching lowercased name `mlow` inside `ms`, or `nil`.
// local
[[nodiscard]] AlVal xar_kt_find_trait_method(auto ms, std::string mlow) {
  if (!al_is_pair(ms)) {
    return nullptr;
  } else if (al_equal(al_string_downcase(al_str(al_head(al_head(ms)))), mlow)) {
    return al_head(ms);
  } else {
    return xar_kt_find_trait_method(al_tail(ms), mlow);
  }
}

/// Emit `when`-based `Any?` fallback dispatchers for a unary trait's methods so generic callers resolve in Kotlin.
// local
[[nodiscard]] std::string xar_kt_trait_forwarders(auto mlows, auto tf, auto recs, int64_t lvl, auto env, auto stbl, auto kw, auto acc) {
  if ((!al_is_pair(mlows)) || al_is_null(tf)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto mlow = al_head(mlows);
    const auto md = xar_kt_find_trait_method(xar_trait_methods(tf), mlow);
    if (al_is_null(md)) {
      return xar_kt_trait_forwarders(al_tail(mlows), tf, recs, lvl, env, stbl, kw, acc);
    } else {
      const auto [_tr, tyvar] = xar_trait_hdr(tf);
      const auto [mraw, params, has_ret, ret] = xar_trait_method_parts(md);
      const auto ridx = al_if(al_equal(tyvar, ""), [&]() { return int64_t{-1}; }, [&]() { return xar_kt_find_tyvar_param(params, tyvar, int64_t{0}); });
      if (ridx < int64_t{0}) {
        return xar_kt_trait_forwarders(al_tail(mlows), tf, recs, lvl, env, stbl, kw, acc);
      } else {
        const auto [pn, _pt, _hr, _pr, _uq, _e2] = xar_kt_bind_params(params, nullptr, env, stbl);
        const auto mname = xar_kt_sanitize_ident(mraw, kw);
        const auto ptys = xar_kt_fwd_param_tys(params, tyvar, kw, env, stbl, nullptr);
        const auto rty = [&]() -> AlVal {
          if (!al_truthy(has_ret)) {
            return "Any?";
          } else if (xar_kt_mentions_tyvar_p(ret, tyvar)) {
            return "Any?";
          } else {
            return xar_kt_render_type_tp(ret, kw, env, stbl, nullptr);
          }
        }();
        const auto pad = xar_kt_indent(lvl);
        const auto pad1 = xar_kt_indent(al_fx_add(lvl, int64_t{1}));
        const auto cm = xar_env_curmod(env);
        const auto rnm = al_nth(ridx, pn);
        const auto brs = xar_kt_fwd_branches(
          recs,
          mlow,
          mname,
          ridx,
          tyvar,
          pn,
          params,
          cm,
          pad1,
          env,
          stbl,
          kw,
          AlMap{},
          nullptr
        );
        if (al_eq(brs, al_sym("skip")) || al_is_null(brs)) {
          return xar_kt_trait_forwarders(al_tail(mlows), tf, recs, lvl, env, stbl, kw, acc);
        } else {
          const auto fn_s = al_cat(pad, "fun ", mname, "(", xar_kt_fmt_fn_params(pn, ptys, nullptr, nullptr), "): ", rty, " = when (", rnm, ") {\n", al_bytes_concat(brs), pad1, "else -> error(\"no impl for ", mname, "\")\n", pad, "}\n\n");
          return xar_kt_trait_forwarders(
            al_tail(mlows),
            tf,
            recs,
            lvl,
            env,
            stbl,
            kw,
            al_cons(fn_s, acc)
          );
        }
      }
    }
  }
}

/// Render an `(impl ...)` block in Kotlin (dispatching Wave-T15 impls to witness `object` or generic `class` declarations).
// local
[[nodiscard]] std::string xar_kt_render_impl_env(auto f, int64_t lvl, auto env, auto stbl) {
  if (al_truthy(xar_t15_impl_p(f, env, stbl))) {
    const auto tkey = xar_resolve_trait_key_env(al_str(xar_t15_impl_trait(f)), env, stbl);
    const auto tf = xar_trait_form_of(tkey, stbl);
    if ((!al_is_null(tf)) && al_truthy(xar_t18b_trait_is_dyn_p(tf))) {
      return xar_t18b_kt_dyn_t15_impl(f, lvl, env, stbl);
    } else {
      return xar_t15_kt_render_impl(f, lvl, env, stbl);
    }
  } else {
    const auto [traw, ty] = xar_impl_hdr(f);
    const auto kw = xar_env_kw(env);
    const auto cm = xar_env_curmod(env);
    const auto pad = xar_kt_indent(lvl);
    const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
    const auto tf = xar_trait_form_of(tkey, stbl);
    const auto recs = xar_trait_impl_recs(tkey, stbl);
    const auto tps = xar_kt_impl_tp_syms(xar_impl_cons(f), nullptr);
    const auto hdr = al_cat(pad, "// impl (", xar_sanitize_comment(al_cat(traw, " ", xar_ty_expr_label(ty)), nullptr), ")\n");
    const auto bodies = xar_kt_render_impl_bodies(xar_impl_members(f), tps, lvl, env, stbl, nullptr);
    const auto fwd = [&]() -> AlVal {
      if ((!al_is_null(tf)) && al_truthy(xar_impl_is_last_rec_p(f, cm, recs))) {
        return xar_kt_trait_forwarders(
          xar_trait_method_lows(tf, xar_trait_impls(tkey, stbl)),
          tf,
          recs,
          lvl,
          env,
          stbl,
          kw,
          nullptr
        );
      } else {
        return "";
      }
    }();
    return al_cat(hdr, bodies, fwd);
  }
}

/// Render each method of an `(impl ...)` block as a Kotlin `fun`, carrying enclosing impl type parameters.
// local
[[nodiscard]] std::string xar_kt_render_impl_bodies(auto ds, auto tps, int64_t lvl, auto env, auto stbl, auto acc) {
  if (al_is_null(ds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_kt_render_impl_bodies(
      al_tail(ds),
      tps,
      lvl,
      env,
      stbl,
      al_cons(xar_kt_render_defun_env(
        xar_kt_impl_add_tparams(al_head(ds), tps),
        "pub",
        lvl,
        env,
        stbl
      ), acc)
    );
  }
}

/// Render an external `(import ...)` form as a Kotlin comment while eliding inline module imports.
// local
[[nodiscard]] std::string xar_kt_render_import(auto args, int64_t lvl, auto stbl) {
  if (al_is_null(args) || (!al_is_sym(al_head(args)))) {
    return "";
  } else {
    const auto mraw = al_str(al_head(args));
    const auto mlow = al_string_downcase(mraw);
    if (al_truthy(xar_inline_mod_p(mlow, stbl))) {
      return "";
    } else {
      const auto [has_al, alias, has_on, onlys] = xar_parse_import_opts(al_tail(args), nullptr, nullptr, nullptr, nullptr);
      const auto ap = al_if(al_truthy(has_al), [&]() { return al_cat(" as ", al_str(alias)); }, [&]() { return ""; });
      const auto op = al_if((al_truthy(has_on) && al_truthy(xar_proper_list_p(onlys))), [&]() { return al_cat(" (", al_string_join(xar_export_names(onlys, nullptr), ", "), ")"); }, [&]() { return ""; });
      return al_cat(xar_kt_indent(lvl), "// import ", xar_sanitize_comment(al_cat(mraw, ap, op), nullptr), "\n\n");
    }
  }
}

/// Render an inline `(module M ...)` block as a Kotlin `object ModName { ... }` namespace.
// local
[[nodiscard]] std::string xar_kt_render_module_env(auto form, int64_t lvl, auto env, auto stbl, auto annotate, auto docmap, auto doc_pfx) {
  const auto mname = al_str(al_head(al_tail(form)));
  const auto mlow = al_string_downcase(mname);
  const auto kw = xar_env_kw(env);
  const auto pad = xar_kt_indent(lvl);
  const auto ns = xar_kt_mod_ns(mlow, kw);
  const auto body = al_tail(al_tail(form));
  const auto menv0 = xar_env_with_mod(
    xar_env_with_used(xar_kt_env_empty(stbl), xar_env_used(env)),
    mlow,
    AlMap{},
    AlMap{}
  );
  const auto menv = xar_kt_env_seed_top_defs(body, menv0, stbl);
  const auto bstr = xar_kt_render_top_loop(
    body,
    stbl,
    annotate,
    menv,
    docmap,
    doc_pfx,
    al_fx_add(lvl, int64_t{1}),
    int64_t{0},
    nullptr
  );
  return al_cat(pad, "object ", ns, " {\n", bstr, pad, "}\n\n");
}

/// Dispatch a top-level or module form to its Kotlin declaration renderer.
// local
[[nodiscard]] std::string xar_kt_render_top_form(auto f, int64_t lvl, auto env, auto stbl, auto annotate, auto docmap, auto doc_pfx, auto idx) {
  if (al_is_pair(f) && al_is_sym(al_head(f))) {
    const auto hn = al_str(al_head(f));
    const auto flen = xar_proper_list_len(f);
    const auto pad = xar_kt_indent(lvl);
    if ((flen >= int64_t{3}) &&
      (((al_equal(hn, "defun") ||
            al_equal(hn, "defun-local") ||
            al_equal(hn, "def") ||
            al_equal(hn, "def-")) &&
          al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) ||
        (al_equal(hn, "defmacro") && al_is_sym(al_head(al_tail(f)))))) {
      const auto ktag = [&]() -> AlVal {
        if (al_truthy(xar_str_eq2(hn, "defun-local", "def-"))) {
          return "local";
        } else if (al_equal(hn, "defmacro")) {
          return "macro";
        } else {
          return "pub";
        }
      }();
      return xar_kt_render_defun_env(f, ktag, lvl, env, stbl);
    } else if (al_truthy(xar_str_eq2(hn, "defstruct", "struct")) &&
      (flen >= int64_t{2}) &&
      (al_is_sym(al_head(al_tail(f))) ||
        (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
      return xar_kt_render_struct_env(f, lvl, env, stbl);
    } else if (al_equal(hn, "data") &&
      (flen >= int64_t{2}) &&
      (al_is_sym(al_head(al_tail(f))) ||
        (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
      return xar_kt_render_data_env(f, lvl, env, stbl);
    } else if (al_equal(hn, "type") &&
      (flen >= int64_t{3}) &&
      (al_is_sym(al_head(al_tail(f))) ||
        (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
      return xar_kt_render_type_alias_env(f, lvl, env, stbl);
    } else if (al_truthy(xar_t21a_newtype_form_p(f))) {
      return xar_t21a_render_kt_decl(f, lvl, env, stbl);
    } else if (al_equal(hn, "defvar") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
      const auto vnm = xar_kt_sanitize_ident(al_str(al_head(al_tail(f))), xar_env_kw(env));
      const auto vval = al_if((flen >= int64_t{3}), [&]() { return xar_kt_render_expr(al_head(al_tail(al_tail(f))), env, stbl); }, [&]() { return "null"; });
      return al_cat(pad, "var ", vnm, " = ", vval, "\n\n");
    } else if (al_equal(hn, "export")) {
      return al_cat(pad, "// export: ", xar_sanitize_comment(
        al_string_join(xar_export_names(al_tail(f), nullptr), ", "),
        nullptr
      ), "\n\n");
    } else if (al_equal(hn, "extern-c")) {
      return xar_kt_indent_block(xar_render_extern_c(f, env, "kotlin"), pad);
    } else if (al_equal(hn, "export-c")) {
      return xar_kt_indent_block(xar_render_export_c(f, env, "kotlin"), pad);
    } else if (al_equal(hn, "import")) {
      return xar_kt_render_import(al_tail(f), lvl, stbl);
    } else if (al_equal(hn, "module") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
      const auto cpfx = al_if(al_equal(doc_pfx, "t:"), [&]() { return al_cat("m:", al_str(idx), ":"); }, [&]() { return ""; });
      return xar_kt_render_module_env(f, lvl, env, stbl, annotate, docmap, cpfx);
    } else if (al_truthy(xar_trait_form_p(f))) {
      return xar_kt_render_trait_env(f, lvl, env, stbl);
    } else if (al_truthy(xar_impl_form_p(f))) {
      return xar_kt_render_impl_env(f, lvl, env, stbl);
    } else {
      return xar_kt_render_bare_top(f, lvl, al_narrow<int64_t>(idx), env, stbl);
    }
  } else {
    return xar_kt_render_bare_top(f, lvl, al_narrow<int64_t>(idx), env, stbl);
  }
}

/// Wrap a bare top-level or module-level expression in Kotlin (`init { ... }` inside an `object`, `private fun alInit<idx>()` at file top level).
// local
[[nodiscard]] std::string xar_kt_render_bare_top(auto f, int64_t lvl, int64_t idx, auto env, auto stbl) {
  const auto pad = xar_kt_indent(lvl);
  const auto hdr = al_if((lvl > int64_t{0}), [&]() { return "init {\n"; }, [&]() { return al_cat("private fun alInit", al_str(idx), "() {\n"); });
  return al_cat(pad, hdr, xar_kt_render_stmts(al_list(f), "void", al_fx_add(lvl, int64_t{1}), env, stbl, nullptr), pad, "}\n\n");
}

/// Indent each line of a docblock or annotation comment block by `pad` when rendering inside a Kotlin module object.
// local
[[nodiscard]] std::string xar_kt_indent_block(std::string s, std::string pad) {
  if ((al_len(s) == int64_t{0}) || (al_len(pad) == int64_t{0})) {
    return s;
  } else {
    return al_cat(pad, xar_indent_cont(
      al_if((al_at(s, al_fx_sub(al_len(s), int64_t{1})) == int64_t{10}), [&]() { return al_sub(s, int64_t{0}, al_fx_sub(al_len(s), int64_t{1})); }, [&]() { return s; }),
      pad
    ), "\n");
  }
}

/// Walk top-level or module forms in order, applying imports and prepending docblocks and optional `--annotate` lines.
// local
[[nodiscard]] std::string xar_kt_render_top_loop(auto forms, auto stbl, auto annotate, auto env, auto docmap, auto doc_pfx, int64_t lvl, int64_t idx, auto acc) {
  if (al_is_null(forms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto f = al_head(forms);
    const auto is_imp = (al_is_pair(f) && al_is_sym(al_head(f)) && al_equal(al_str(al_head(f)), "import"));
    const auto env2 = al_if(al_truthy(is_imp), [&]() { return xar_kt_env_apply_import(env, f, stbl); }, [&]() { return env; });
    const auto code = xar_kt_render_top_form(f, lvl, env, stbl, annotate, docmap, doc_pfx, idx);
    if (al_truthy(is_imp) && (al_len(code) == int64_t{0})) {
      return xar_kt_render_top_loop(
        al_tail(forms),
        stbl,
        annotate,
        env2,
        docmap,
        doc_pfx,
        lvl,
        al_fx_add(idx, int64_t{1}),
        acc
      );
    } else {
      const auto pad = xar_kt_indent(lvl);
      const auto ann = al_if(al_truthy(annotate), [&]() { return xar_kt_indent_block(xar_annotate_line(f, "kotlin"), pad); }, [&]() { return ""; });
      const auto doc = xar_kt_indent_block(xar_render_docblock_for(f, docmap, doc_pfx, idx, "kotlin"), pad);
      return xar_kt_render_top_loop(
        al_tail(forms),
        stbl,
        annotate,
        env2,
        docmap,
        doc_pfx,
        lvl,
        al_fx_add(idx, int64_t{1}),
        al_cons(code, al_cons(doc, al_cons(ann, acc)))
      );
    }
  }
}

/// Insert `key -> val` into nested prescan table `stbl[tbl]`.
// local
[[nodiscard]] AlVal xar_kt_put_in(auto stbl, std::string tbl, std::string key, auto val) {
  const auto m0 = al_get(stbl, tbl);
  return al_put(stbl, tbl, al_put(al_if(al_is_null(m0), [&]() { return AlMap{}; }, [&]() { return m0; }), key, val));
}

/// Collect rendered Kotlin property names from a struct or ADT variant field list.
[[nodiscard]] AlVal xar_kt_collect_field_names(auto fields, auto kw, auto acc) {
  if (!al_is_pair(fields)) {
    return al_reverse(acc);
  } else {
    const auto [fsym, _ht, _ty] = xar_split_typed_item(al_head(fields));
    const auto fnm = al_if(al_is_sym(fsym), [&]() { return xar_kt_field_ident(al_str(fsym), kw); }, [&]() { return al_cat("v", al_str(xar_proper_list_len(acc))); });
    return xar_kt_collect_field_names(al_tail(fields), kw, al_cons(fnm, acc));
  }
}

/// Check whether a raw Alien type expression denotes a `String` type (including refined `(str ...)` and `'sym`).
// local
[[nodiscard]] bool xar_kt_alien_str_ty_p(auto ty) {
  if (al_is_sym(ty)) {
    const auto [_b, nm] = xar_strip_bang(al_string_downcase(al_str(ty)));
    return (al_equal(nm, "str") ||
      al_equal(nm, "string") ||
      al_equal(nm, "slice") ||
      al_equal(nm, "sym") ||
      al_equal(nm, "symbol"));
  } else if (al_truthy(xar_t12_sym_lit_p(ty))) {
    return true;
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    const auto hn = al_string_downcase(al_str(al_head(ty)));
    if (al_equal(hn, "str") ||
      al_equal(hn, "string") ||
      al_equal(hn, "slice") ||
      al_equal(hn, "sym") ||
      al_equal(hn, "symbol")) {
      return true;
    } else if (al_equal(hn, "?") && al_is_pair(al_tail(ty))) {
      return xar_kt_alien_str_ty_p(al_head(al_tail(ty)));
    } else if (al_equal(hn, "or")) {
      return (!al_is_null(xar_t12_sym_union_names(xar_flatten_or_args(al_tail(ty)))));
    } else {
      return false;
    }
  } else {
    return false;
  }
}

/// Register Kotlin `<struct>-<field>` accessors, string-field markers, and `<struct>-with-<field>` `.copy(...)` updaters in `stbl`.
// local
[[nodiscard]] AlVal xar_kt_prescan_struct_fields(auto mod_pfx, std::string slow, auto fields, auto kw, auto stbl) {
  if (!al_is_pair(fields)) {
    return stbl;
  } else {
    const auto [fsym, has_ty, ty] = xar_split_typed_item(al_head(fields));
    const auto flow = al_string_downcase(al_str(fsym));
    const auto fnm = xar_kt_field_ident(al_str(fsym), kw);
    const auto akey = al_if(al_is_null(mod_pfx), [&]() { return al_cat(slow, "-", flow); }, [&]() { return al_cat(mod_pfx, "/", slow, "-", flow); });
    const auto ukey = al_if(al_is_null(mod_pfx), [&]() { return al_cat(slow, "-with-", flow); }, [&]() { return al_cat(mod_pfx, "/", slow, "-with-", flow); });
    const auto s1 = xar_kt_put_in(stbl, "__kt_accs", akey, fnm);
    const auto s2 = xar_kt_put_in(s1, "__kt_upds", ukey, fnm);
    const auto s3 = al_if((al_truthy(has_ty) && xar_kt_alien_str_ty_p(ty)), [&]() { return xar_kt_put_in(s2, "__kt_saccs", akey, true); }, [&]() { return s2; });
    return xar_kt_prescan_struct_fields(mod_pfx, slow, al_tail(fields), kw, s3);
  }
}

/// Register Kotlin ADT variant constructors `(vec mod owner variant-class is-zero is-data-object field-names owner-key)` in `stbl`.
// local
[[nodiscard]] AlVal xar_kt_prescan_data_variants(auto vs, auto mod_pfx, std::string tname, std::string okey, bool is_obj_ok, auto kw, auto stbl) {
  if (!al_is_pair(vs)) {
    return stbl;
  } else {
    const auto v = al_head(vs);
    const auto vraw = al_if(al_is_pair(v), [&]() { return al_str(al_head(v)); }, [&]() { return al_str(v); });
    const auto vlow = al_string_downcase(vraw);
    const auto vkey = al_if(al_is_null(mod_pfx), [&]() { return vlow; }, [&]() { return al_cat(mod_pfx, "/", vlow); });
    const auto vcls = xar_kt_pascal_ident(vraw, kw);
    const auto fields = al_if(al_is_pair(v), [&]() { return al_tail(v); }, [&]() { return nullptr; });
    const auto is_zero = al_is_null(fields);
    const auto fnms = xar_kt_collect_field_names(fields, kw, nullptr);
    const auto s1 = xar_kt_put_in(
      stbl,
      "__kt_adts",
      vkey,
      std::vector<AlVal>{
        mod_pfx,
        tname,
        vcls,
        is_zero,
        al_and(is_zero, [&]() -> AlVal { return is_obj_ok; }),
        fnms,
        okey,
      }
    );
    return xar_kt_prescan_data_variants(al_tail(vs), mod_pfx, tname, okey, is_obj_ok, kw, s1);
  }
}

/// Register `-> bool` and `-> str` trait method signatures in `stbl` for Kotlin expression type tracking.
// local
[[nodiscard]] AlVal xar_kt_prescan_trait_methods(auto ms, auto mod_pfx, auto stbl) {
  if (al_is_null(ms)) {
    return stbl;
  } else {
    const auto [mraw, _ps, has_ret, ret] = xar_trait_method_parts(al_head(ms));
    const auto mkey = al_if(al_is_null(mod_pfx), [&]() { return al_string_downcase(mraw); }, [&]() { return al_cat(mod_pfx, "/", al_string_downcase(mraw)); });
    const auto is_b = al_and(
      has_ret,
      [&]() -> AlVal {
        return al_and(
          al_is_sym(ret),
          [&]() -> AlVal {
            return xar_str_eq2(al_string_downcase(al_str(ret)), "bool", "boolean");
          }
        );
      }
    );
    const auto is_s = al_and(has_ret, [&]() -> AlVal { return xar_kt_alien_str_ty_p(ret); });
    const auto s1 = al_if(al_truthy(is_b), [&]() { return xar_kt_put_in(stbl, "__kt_bfns", mkey, true); }, [&]() { return stbl; });
    const auto s2 = al_if(al_truthy(is_s), [&]() { return xar_kt_put_in(s1, "__kt_sfns", mkey, true); }, [&]() { return s1; });
    return xar_kt_prescan_trait_methods(al_tail(ms), mod_pfx, s2);
  }
}

/// Prescan structs, ADTs, traits/impls, and `-> bool`/`-> str` functions across top-level and inline module forms.
// local
[[nodiscard]] AlVal xar_kt_prescan_extras(auto forms, auto mod_pfx, auto kw, auto stbl) {
  if (al_is_null(forms)) {
    return stbl;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xar_kt_prescan_extras(rem, mod_pfx, kw, stbl);
    } else {
      const auto hn = al_str(al_head(f));
      const auto flen = xar_proper_list_len(f);
      if (al_equal(hn, "module") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
        const auto s1 = xar_kt_prescan_extras(
          al_tail(al_tail(f)),
          al_string_downcase(al_str(al_head(al_tail(f)))),
          kw,
          stbl
        );
        return xar_kt_prescan_extras(rem, mod_pfx, kw, s1);
      } else if (al_truthy(xar_impl_form_p(f))) {
        const auto s1 = xar_kt_prescan_extras(xar_impl_members(f), mod_pfx, kw, stbl);
        return xar_kt_prescan_extras(rem, mod_pfx, kw, s1);
      } else if (al_truthy(xar_trait_form_p(f))) {
        const auto s1 = xar_kt_prescan_trait_methods(xar_trait_methods(f), mod_pfx, stbl);
        return xar_kt_prescan_extras(rem, mod_pfx, kw, s1);
      } else if ((flen >= int64_t{3}) &&
        (al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
        const auto [_fsym, fraw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
        const auto [has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, _bd] = xar_split_defun_parts_ev(al_tail(al_tail(al_tail(f))), nullptr);
        const auto is_b = al_and(
          has_ret,
          [&]() -> AlVal {
            return al_and(
              al_is_sym(raw_ret),
              [&]() -> AlVal {
                return xar_str_eq2(al_string_downcase(al_str(raw_ret)), "bool", "boolean");
              }
            );
          }
        );
        const auto is_s = al_and(has_ret, [&]() -> AlVal { return xar_kt_alien_str_ty_p(raw_ret); });
        const auto fkey = al_if(al_is_null(mod_pfx), [&]() { return al_string_downcase(fraw); }, [&]() { return al_cat(mod_pfx, "/", al_string_downcase(fraw)); });
        const auto s1 = al_if(al_truthy(is_b), [&]() { return xar_kt_put_in(stbl, "__kt_bfns", fkey, true); }, [&]() { return stbl; });
        const auto s2 = al_if(al_truthy(is_s), [&]() { return xar_kt_put_in(s1, "__kt_sfns", fkey, true); }, [&]() { return s1; });
        const auto s3 = al_if(al_truthy(has_ret), [&]() { return al_put(s2, al_cat("__t15_ret_", fkey), raw_ret); }, [&]() { return s2; });
        return xar_kt_prescan_extras(rem, mod_pfx, kw, s3);
      } else if (al_truthy(xar_str_eq2(hn, "struct", "defstruct")) &&
        (flen >= int64_t{2}) &&
        (al_is_sym(al_head(al_tail(f))) ||
          (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
        const auto [_ssym, sraw, _tps] = xar_split_type_hdr(al_head(al_tail(f)));
        const auto slow = al_string_downcase(sraw);
        const auto menv = xar_env_with_mod(xar_kt_env_empty(stbl), mod_pfx, AlMap{}, AlMap{});
        const auto sname = xar_kt_lookup_pascal(sraw, menv, stbl, kw);
        const auto fields = xar_struct_fields_ctx(f, stbl, AlMap{}, xar_env_to_mod_ctx(menv));
        const auto mkey = al_if(al_is_null(mod_pfx), [&]() { return al_cat("make-", slow); }, [&]() { return al_cat(mod_pfx, "/make-", slow); });
        const auto pkey = al_if(al_is_null(mod_pfx), [&]() { return al_cat(slow, "-p"); }, [&]() { return al_cat(mod_pfx, "/", slow, "-p"); });
        const auto s1 = xar_kt_put_in(stbl, "__kt_ctors", mkey, std::vector<AlVal>{mod_pfx, sname});
        [[maybe_unused]] const auto _x_th_1 = sname;
        [[maybe_unused]] const auto _x_th_2 = std::vector<AlVal>{mod_pfx, _x_th_1};
        [[maybe_unused]] const auto _x_th_3 = xar_kt_put_in(s1, "__kt_preds", pkey, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xar_kt_prescan_struct_fields(mod_pfx, slow, fields, kw, _x_th_3);
        return xar_kt_prescan_extras(rem, mod_pfx, kw, _x_th_4);
      } else if (al_equal(hn, "data") &&
        (flen >= int64_t{3}) &&
        (al_is_sym(al_head(al_tail(f))) ||
          (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
        const auto [_tsym, traw, tparams] = xar_split_type_hdr(al_head(al_tail(f)));
        const auto [tvars, tpset] = xar_disambig_tparams(tparams, kw, true);
        const auto menv = xar_env_with_mod(xar_kt_env_empty(stbl), mod_pfx, AlMap{}, AlMap{});
        const auto tname = xar_kt_lookup_pascal(traw, menv, stbl, kw);
        const auto tlow = al_string_downcase(traw);
        const auto okey = al_if(al_is_null(mod_pfx), [&]() { return tlow; }, [&]() { return al_cat(mod_pfx, "/", tlow); });
        const auto vs = al_tail(al_tail(f));
        const auto is_obj_ok = (al_is_null(tvars) || (!(xar_kt_contra_ty_p(vs, tpset))));
        const auto s1 = xar_kt_prescan_data_variants(vs, mod_pfx, tname, okey, al_truthy(is_obj_ok), kw, stbl);
        return xar_kt_prescan_extras(rem, mod_pfx, kw, s1);
      } else {
        return xar_kt_prescan_extras(rem, mod_pfx, kw, stbl);
      }
    }
  }
}

/// Emit the Kotlin header banner comment with function/struct/effect counts.
// local
[[nodiscard]] std::string xar_kt_render_banner(auto stats) {
  const auto df = al_at_c<0>(stats);
  const auto st = al_at_c<1>(stats);
  const auto ef = al_at_c<2>(stats);
  const auto eff = xar_format_effects(stats);
  const auto eff_line = al_if(al_is_null(eff), [&]() { return ""; }, [&]() { return al_cat("// effects: ", eff, "\n"); });
  return al_cat("// Generated by alien-render --lang kotlin\n", "// [Alien pure view (kotlin) | ", al_str(df), " fns, ", al_str(st), " structs | ", al_str(ef), " effectful]\n", eff_line, "\n");
}

/// Full Kotlin rendering pipeline combining prescan, injective mangling, native struct/ADT lowering, and UTF-8 hygiene.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xar_render_kotlin_program_full(auto forms0, auto annotate, auto cases, auto docs) {
  const auto r = [&]() -> AlVal {
    // with-arena
    const auto [forms, info] = xar_t11_prepare(forms0, "kotlin");
    const auto stats = xar_prescan_with_cases(forms, cases);
    const auto kw = xar_kt_build_mangle(forms, al_at_c<7>(stats));
    const auto stbl0 = xar_t11_stbl(
      xar_fix_pascal_collisions(al_put(al_at_c<7>(stats), "__kw_kotlin", kw)),
      info,
      "kotlin"
    );
    const auto stbl = xar_kt_prescan_extras(forms, nullptr, kw, stbl0);
    const auto env0 = xar_kt_env_seed_top_defs(forms, xar_kt_env_empty(stbl), stbl);
    const auto banner = xar_kt_render_banner(stats);
    const auto body = xar_kt_render_top_loop(
      forms,
      stbl,
      annotate,
      env0,
      docs,
      "t:",
      int64_t{0},
      int64_t{0},
      nullptr
    );
    const auto out = xar_go_fix_utf8(al_cat(banner, xar_t21_kotlin_prelude(body), body));
    return std::vector<AlVal>{
      out,
      al_at_c<0>(stats),
      al_at_c<1>(stats),
      al_at_c<2>(stats),
      xar_count_lines(out),
    };
  }();
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r), al_at_c<3>(r), al_at_c<4>(r));
}

