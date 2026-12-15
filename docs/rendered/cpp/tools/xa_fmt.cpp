// [Alien pure view (cpp) | 21 fns, 0 structs | 11 effectful]
// effects: sys-exec=22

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
template <typename T> inline bool al_is_vec(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.size(); x.data(); } && !std::is_same_v<D, std::string>) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_vec(*x);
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
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline AlVal al_write_stdout(const std::string&) { return nullptr; }
inline AlVal al_print_err(const AlVal&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline std::vector<std::string> al_sys_argv() { return {}; }
inline int64_t al_sys_mkdir(const std::string&) { return 0; }

[[nodiscard]] std::string xaf_sh_portable_fns();

/// Write formatted source bytes directly to stdout (fd 1) without appending an extraneous trailing newline.
// effects: !io
[[nodiscard]] AlVal xaf_write_stdout(std::string s) {
  if (al_len(s) == int64_t{0}) {
    return nullptr;
  } else {
    return al_write_stdout(s);
  }
}

/// POSIX shell helper checking that no ancestor directory or leaf of `$1` is a symlink (allowing macOS /tmp and /var via os_lnk).
// local
[[nodiscard]] std::string xaf_sh_chk_pfx() {
  return "chk_pfx() { p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; cur=\"/\"; p=\"${p#/}\"; while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; ";
}

/// Check via shell test whether a path is a symlink, traverses a symlinked ancestor, or is a non-regular file so `-i` refuses to clobber it.
// effects: !exec
[[nodiscard]] bool xaf_not_regular_p(std::string path) {
  const auto ex = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    al_cat("PATH=/usr/bin:/bin; ", xaf_sh_portable_fns(), xaf_sh_chk_pfx(), "if ! chk_pfx \"$1\" || [ -L \"$1\" ] || [ ! -f \"$1\" ]; then exit 0; else exit 1; fi"),
    "_",
    path
  ), "");
  return (al_nth(int64_t{0}, ex) == int64_t{0});
}

/// POSIX shell prelude shared with alien/alien-run (GNU coreutils on Linux, BSD userland on macOS): `st FMT ARGS`
/// runs GNU `stat -c FMT` or the BSD `stat -f` translation, `mv_t` replaces a non-directory (`mv -fT` / `mv -fh`),
/// and `cp_mode` copies a mode (`chmod --reference`); the other helpers are unused here.
[[nodiscard]] std::string xaf_sh_portable_fns() {
  return "xp_bsd() { [ ! -e /proc/self ] && [ -f /System/Library/CoreServices/SystemVersion.plist ]; }; st() { _sf=$1; shift; if ! xp_bsd; then stat -c \"$_sf\" \"$@\"; return; fi; _so=; _sa=0; while [ -n \"$_sf\" ]; do case $_sf in %a*) _so=\"$_so@%Mp%Lp\"; _sa=1;; %h*) _so=\"$_so%l\";; %Y*) _so=\"$_so%m\";; %Z*) _so=\"$_so%c\";; %s*) _so=\"$_so%z\";; %f*) _so=\"$_so%Xp\";; %A*) _so=\"$_so%Sp\";; %?*) _so=\"$_so${_sf%\"${_sf#?\?}\"}\";; *) _so=\"$_so${_sf%\"${_sf#?}\"}\"; _sf=${_sf#?}; continue;; esac; _sf=${_sf#?\?}; done; if [ \"$_sa\" = 0 ]; then stat -f \"$_so\" \"$@\"; return; fi; _sr=$(stat -f \"$_so\" \"$@\") || return 1; printf '%s\\n' \"$_sr\" | sed 's/@0*\\([0-7]\\)/\\1/g'; }; cm_d() { chmod -- \"0$1\" \"$2\" 2>/dev/null || chmod -- \"$1\" \"$2\"; }; mv_t() { if xp_bsd; then if [ -d \"$2\" ] && [ ! -L \"$2\" ]; then return 1; fi; mv -fh -- \"$1\" \"$2\"; else mv -fT -- \"$1\" \"$2\"; fi; }; cp_mode() { if xp_bsd; then _cm=$(stat -f %Mp%Lp -- \"$1\") && chmod -- \"$_cm\" \"$2\"; else chmod --reference=\"$1\" -- \"$2\"; fi; }; os_lnk() { case $1 in /tmp|/var) ;; *) return 1;; esac; xp_bsd || return 1; _ot=$(readlink -- \"$1\" 2>/dev/null) || return 1; case $_ot in \"private$1\"|\"/private$1\") ;; *) return 1;; esac; [ ! -L /private ] && [ -d \"/private$1\" ] && [ ! -L \"/private$1\" ]; }; sha256_() { if xp_bsd; then shasum -a 256; else sha256sum; fi; }; ";
}

/// Return the POSIX shell script that safely writes via temp-file + chmod + atomic rename with symlink/ancestor/hardlink/RO guards.
[[nodiscard]] std::string xaf_atomic_script() {
  return al_cat("PATH=/usr/bin:/bin; ", xaf_sh_portable_fns(), xaf_sh_chk_pfx(), "if ! chk_pfx \"$1\" || [ -L \"$1\" ] || [ ! -f \"$1\" ]; then echo \"alien-fmt: refusing to overwrite symlink or non-regular file: $1\" >&2; exit 1; fi; if [ \"$(st %h -- \"$1\")\" != 1 ]; then echo \"alien-fmt: refusing to rewrite a file with multiple hard links (rename would break the link): $1\" >&2; exit 1; fi; case \"$(st %A -- \"$1\")\" in ?\?w*) ;; *) echo \"alien-fmt: refusing to overwrite a read-only file: $1\" >&2; exit 1;; esac; d=$(dirname -- \"$1\"); b=$(basename -- \"$1\"); t=$(mktemp -- \"$d/.${b}.fmt.XXXXXX\") || exit 1; cat > \"$t\" && cp_mode \"$1\" \"$t\" && mv_t \"$t\" \"$1\" || { rm -f -- \"$t\"; exit 1; }");
}

/// Print a runtime diagnostic to stderr without a Lisp backtrace and return exit code 1.
// local
// effects: !io
[[nodiscard]] int64_t xaf_fail(std::string msg) {
  (void)(al_print_err(msg));
  return int64_t{1};
}

/// Atomically replace a regular file in place with formatted output via `xaf-atomic-script`, returning (values ok err).
// effects: (!fs !exec)
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_write_atomic(std::string path, std::string out) {
  const auto ex = al_sys_exec(al_list("/bin/sh", "-c", xaf_atomic_script(), "_", path), out);
  const auto rc = al_nth(int64_t{0}, ex);
  if (rc == int64_t{0}) {
    return std::make_tuple(true, nullptr);
  } else {
    return std::make_tuple(nullptr, al_cat("alien-fmt write error for ", path, ": ", xaf_trim_right(al_nth(int64_t{2}, ex))));
  }
}

/// Safely read a regular file under `xa-try`, rejecting stat errors, directories, FIFOs, and non-regular files.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_read_source_safe(std::string path) {
  const auto st_r = al_try([=]() -> AlVal {
    return al_sys_stat(path);
  });
  if (!(al_is_vec(st_r) && al_eq(al_at_c<0>(st_r), al_sym("ok")))) {
    return std::make_tuple(nullptr, al_cat("cannot stat ", path, ": ", al_str(al_if(al_is_vec(st_r), [&]() { return al_at_c<1>(st_r); }, [&]() { return st_r; }))));
  } else {
    const auto st = al_at_c<1>(st_r);
    if (al_is_null(st)) {
      return std::make_tuple(nullptr, al_cat("cannot read ", path, ": file not found"));
    } else if (al_truthy(al_nth(int64_t{3}, st))) {
      return std::make_tuple(nullptr, al_cat("cannot read ", path, ": is a directory"));
    } else if (!((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768})) {
      return std::make_tuple(nullptr, al_cat("cannot read ", path, ": not a regular file"));
    } else {
      const auto rd = al_try([=]() -> AlVal {
        return al_read_file(path);
      });
      if (al_is_vec(rd) && al_eq(al_at_c<0>(rd), al_sym("ok"))) {
        return std::make_tuple(true, al_at_c<1>(rd));
      } else {
        return std::make_tuple(nullptr, al_cat("cannot read ", path, ": ", al_str(al_if(al_is_vec(rd), [&]() { return al_at_c<1>(rd); }, [&]() { return rd; }))));
      }
    }
  }
}

/// Format, check, or atomically rewrite each CLI input file while enforcing comment preservation.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xaf_process_files(XafStrlist files, auto in_place, auto check_only, std::vector<AlVal> flags, int64_t changed_cnt) {
  if (al_is_null(files)) {
    if (al_truthy(check_only) && (changed_cnt > int64_t{0})) {
      return xaf_fail(al_cat("alien-fmt --check: ", al_str(changed_cnt), " file(s) need formatting"));
    } else {
      return int64_t{0};
    }
  } else {
    const auto path = al_head(files);
    if (al_truthy(in_place) && xaf_not_regular_p(path)) {
      return xaf_fail(al_cat("alien-fmt: refusing to format symlink or non-regular file in place: ", path));
    } else {
      const auto [rok, src] = xaf_read_source_safe(path);
      if (al_is_null(rok)) {
        return xaf_fail(al_cat("alien-fmt: ", src));
      } else {
        const auto [ok, chg, out] = xaf_format_source(src, flags);
        if (al_is_null(ok)) {
          return xaf_fail(al_cat("alien-fmt parse error in ", path, ": ", chg));
        } else if ((!(al_eq(src, out))) && (!(al_truthy(xaf_check_comments_preserved(src, out))))) {
          return xaf_fail(al_cat("alien-fmt internal error: comment drift in ", path));
        } else if (al_truthy(check_only)) {
          if (al_truthy(chg)) {
            (void)(al_print(al_cat("[DIFF] ", path)));
            return xaf_process_files(
              al_tail(files),
              in_place,
              check_only,
              flags,
              al_fx_add(changed_cnt, int64_t{1})
            );
          } else {
            return xaf_process_files(al_tail(files), in_place, check_only, flags, changed_cnt);
          }
        } else if (al_truthy(in_place)) {
          if (al_truthy(chg)) {
            const auto [wok, werr] = xaf_write_atomic(path, out);
            if (al_is_null(wok)) {
              return xaf_fail(werr);
            } else {
              (void)(al_print(al_cat("[FMT] ", path, " (", al_str(al_len(src)), " -> ", al_str(al_len(out)), " B)")));
              return xaf_process_files(
                al_tail(files),
                in_place,
                check_only,
                flags,
                al_fx_add(changed_cnt, int64_t{1})
              );
            }
          } else {
            return xaf_process_files(al_tail(files), in_place, check_only, flags, changed_cnt);
          }
        } else {
          const auto has_more = (!al_is_null(al_tail(files)));
          if (al_truthy(has_more) &&
            (al_len(out) > int64_t{0}) &&
            (!(al_at(out, int64_t{-1}) == int64_t{10}))) {
            (void)(xaf_write_stdout(al_cat(out, "\n")));
          } else {
            (void)(xaf_write_stdout(out));
          }
          return xaf_process_files(al_tail(files), in_place, check_only, flags, changed_cnt);
        }
      }
    }
  }
}

/// Collect all remaining arguments after `--` as literal file paths.
[[nodiscard]] XafStrlist xaf_parse_cli_files(XafStrlist args, XafStrlist files) {
  if (al_is_null(args)) {
    return al_reverse(files);
  } else {
    return xaf_parse_cli_files(al_tail(args), al_cons(al_head(args), files));
  }
}

/// Treat a following option as a missing discovery value, not as a prefix or number.
[[nodiscard]] AlVal xaf_disc_value_missing_p(auto args) {
  if (al_is_null(al_tail(args))) {
    return true;
  } else {
    const auto next = al_head(al_tail(args));
    return (al_equal(next, "-i") ||
      al_equal(next, "-h") ||
      ((al_len(next) >= int64_t{2}) &&
        (al_at_c<0>(next) == int64_t{45}) &&
        (al_at_c<1>(next) == int64_t{45})));
  }
}

/// Parse CLI flags (`-i`, `--check`, `--self-test`, `--no-*`, `--fold-*`, `--discover-*`) and file arguments.
/// Slot 6 of dcfg records explicit tuning (slots 4/5 track higher-order vs standard discovery), independently of the tuning values or the discovery mode.
[[nodiscard]] AlVal xaf_parse_cli(auto args, auto in_place, auto check_only, auto self_test, auto flags, auto dcfg, auto files) {
  if (al_is_null(args)) {
    return std::vector<AlVal>{in_place, check_only, self_test, flags, al_reverse(files), dcfg};
  } else {
    const auto a = al_head(args);
    if (al_equal(a, "--")) {
      return std::vector<AlVal>{
        in_place,
        check_only,
        self_test,
        flags,
        xaf_parse_cli_files(al_tail(args), al_narrow<XafStrlist>(files)),
        dcfg,
      };
    } else if (al_equal(a, "-h") || al_equal(a, "--help")) {
      return std::vector<AlVal>{al_sym("help"), nullptr, nullptr, flags, nullptr, dcfg};
    } else if (al_equal(a, "-i") || al_equal(a, "--in-place")) {
      return xaf_parse_cli(al_tail(args), true, check_only, self_test, flags, dcfg, files);
    } else if (al_equal(a, "--check")) {
      return xaf_parse_cli(al_tail(args), in_place, true, self_test, flags, dcfg, files);
    } else if (al_equal(a, "--self-test")) {
      return xaf_parse_cli(al_tail(args), in_place, check_only, true, flags, dcfg, files);
    } else if (al_equal(a, "--no-letstar")) {
      return xaf_parse_cli(
        al_tail(args),
        in_place,
        check_only,
        self_test,
        al_put(flags, int64_t{0}, nullptr),
        dcfg,
        files
      );
    } else if (al_equal(a, "--no-thread")) {
      return xaf_parse_cli(
        al_tail(args),
        in_place,
        check_only,
        self_test,
        al_put(flags, int64_t{1}, nullptr),
        dcfg,
        files
      );
    } else if (al_equal(a, "--no-cond")) {
      return xaf_parse_cli(
        al_tail(args),
        in_place,
        check_only,
        self_test,
        al_put(flags, int64_t{2}, nullptr),
        dcfg,
        files
      );
    } else if (al_equal(a, "--no-and")) {
      return xaf_parse_cli(
        al_tail(args),
        in_place,
        check_only,
        self_test,
        al_put(flags, int64_t{3}, nullptr),
        dcfg,
        files
      );
    } else if (al_equal(a, "--fold-macros")) {
      return xaf_parse_cli(
        al_tail(args),
        in_place,
        check_only,
        self_test,
        al_put(flags, int64_t{4}, true),
        dcfg,
        files
      );
    } else if (al_equal(a, "--fold-discovered")) {
      return xaf_parse_cli(
        al_tail(args),
        in_place,
        check_only,
        self_test,
        al_put(flags, int64_t{5}, true),
        dcfg,
        files
      );
    } else if (al_equal(a, "--discover-macros")) {
      return xaf_parse_cli(
        al_tail(args),
        in_place,
        check_only,
        self_test,
        flags,
        al_put(al_put(dcfg, int64_t{0}, true), int64_t{5}, true),
        files
      );
    } else if (al_equal(a, "--discover-higher-order")) {
      return xaf_parse_cli(
        al_tail(args),
        in_place,
        check_only,
        self_test,
        flags,
        al_put(al_put(dcfg, int64_t{0}, true), int64_t{4}, true),
        files
      );
    } else if (al_equal(a, "--discover-prefix")) {
      if (al_truthy(xaf_disc_value_missing_p(args))) {
        return std::vector<AlVal>{
          al_sym("usage-error"),
          "--discover-prefix requires an argument",
          nullptr,
          flags,
          nullptr,
          dcfg,
        };
      } else {
        const auto pfx = al_head(al_tail(args));
        if (!al_truthy(xaf_disc_valid_prefix_p(pfx))) {
          return std::vector<AlVal>{
            al_sym("usage-error"),
            al_cat("invalid --discover-prefix: ", pfx),
            nullptr,
            flags,
            nullptr,
            dcfg,
          };
        } else {
          return xaf_parse_cli(
            al_tail(al_tail(args)),
            in_place,
            check_only,
            self_test,
            flags,
            al_put(al_put(dcfg, int64_t{1}, pfx), int64_t{6}, true),
            files
          );
        }
      }
    } else if (al_equal(a, "--discover-min-gain") || al_equal(a, "--discover-max")) {
      if (al_truthy(xaf_disc_value_missing_p(args))) {
        return std::vector<AlVal>{
          al_sym("usage-error"),
          al_cat(a, " requires an argument"),
          nullptr,
          flags,
          nullptr,
          dcfg,
        };
      } else {
        const auto [ok, v] = xaf_disc_parse_nonneg_int(al_head(al_tail(args)));
        if (al_is_null(ok)) {
          return std::vector<AlVal>{
            al_sym("usage-error"),
            al_cat("invalid ", a, ": ", al_head(al_tail(args))),
            nullptr,
            flags,
            nullptr,
            dcfg,
          };
        } else {
          const auto slot = (al_equal(a, "--discover-min-gain") ? int64_t{2} : int64_t{3});
          return xaf_parse_cli(
            al_tail(al_tail(args)),
            in_place,
            check_only,
            self_test,
            flags,
            al_put(al_put(dcfg, slot, v), int64_t{6}, true),
            files
          );
        }
      }
    } else if ((al_len(a) > int64_t{1}) && (al_at_c<0>(a) == int64_t{45})) {
      return std::vector<AlVal>{
        al_sym("usage-error"),
        al_cat("unknown option: ", a),
        nullptr,
        flags,
        nullptr,
        dcfg,
      };
    } else {
      return xaf_parse_cli(
        al_tail(args),
        in_place,
        check_only,
        self_test,
        flags,
        dcfg,
        al_cons(a, files)
      );
    }
  }
}

/// Return the one-line CLI usage summary for `alien-fmt`.
[[nodiscard]] std::string xaf_usage_line() {
  return "Usage: alien-fmt [--self-test | -i | --check | --discover-macros | --discover-higher-order] [--no-letstar] [--no-thread] [--no-cond] [--no-and] [--fold-macros | --fold-discovered] [--discover-prefix <pfx>] [--discover-min-gain <n>] [--discover-max <n>] [--] <file.aln ...>";
}

/// Print full CLI help text describing formatting, folding, and discovery options.
// effects: !io
[[nodiscard]] int64_t xaf_print_help() {
  (void)(al_print(xaf_usage_line()));
  (void)(al_print("  -i, --in-place   Rewrite files in place (atomic rename; refuses symlinks, non-regular files,"));
  (void)(al_print("                   read-only files and files with more than one hard link)"));
  (void)(al_print("  --check          Report files that need formatting; exit 1 if any"));
  (void)(al_print("  --self-test      Run the built-in self-test"));
  (void)(al_print("  --fold-macros    Fold repeated shapes into lib/macros.aln (Tier 1) and in-file macros (Tier 2) calls"));
  (void)(al_print("  --fold-discovered  Fold the macros defined at the top of the input (see --discover-macros) back into the code"));
  (void)(al_print("  --discover-macros / --discover-higher-order  Choose one; cannot combine with -i, --check, or formatting flags"));
  (void)(al_print("  --discover-prefix <pfx>, --discover-min-gain <n>, --discover-max <n>  Tune macro discovery"));
  (void)(al_print("  --help, -h       Show this help message"));
  return int64_t{0};
}

/// Reports CLI usage errors without a Lisp backtrace.
// effects: !io
[[nodiscard]] int64_t xaf_cli_error(std::string msg) {
  (void)(al_print_err(al_cat("alien-fmt: ", msg, " (try --help)")));
  return int64_t{2};
}

/// Parse argv using shared CLI defaults; discovery tracks explicit mode/tuning even when values equal defaults.
[[nodiscard]] AlVal xaf_cli_config(auto args) {
  return xaf_parse_cli(
    args,
    nullptr,
    nullptr,
    nullptr,
    std::vector<AlVal>{true, true, true, true, nullptr, nullptr},
    std::vector<AlVal>{
      nullptr,
      "auto-mac-",
      int64_t{25},
      int64_t{15},
      nullptr,
      nullptr,
      nullptr,
    },
    nullptr
  );
}

/// Reject combinations that would silently ignore a requested CLI action or setting.
[[nodiscard]] AlVal xaf_cli_mode_error(auto in_place, auto check_only, auto self_test, auto flags, auto dcfg, auto files) {
  const auto formatting = al_or(
    (!al_truthy(al_at_c<0>(flags))),
    [&]() -> AlVal {
      return al_or(
        (!al_truthy(al_at_c<1>(flags))),
        [&]() -> AlVal {
          return al_or(
            (!al_truthy(al_at_c<2>(flags))),
            [&]() -> AlVal {
              return al_or(
                (!al_truthy(al_at_c<3>(flags))),
                [&]() -> AlVal {
                  return al_or(al_at_c<4>(flags), [&]() -> AlVal { return al_at_c<5>(flags); });
                }
              );
            }
          );
        }
      );
    }
  );
  const auto no_pass = ((!al_truthy(al_at_c<0>(flags))) ||
    (!al_truthy(al_at_c<1>(flags))) ||
    (!al_truthy(al_at_c<2>(flags))) ||
    (!al_truthy(al_at_c<3>(flags))));
  const auto discovery = al_at_c<0>(dcfg);
  const auto tuning = al_at_c<6>(dcfg);
  if (al_truthy(self_test) &&
    (al_truthy(in_place) ||
      al_truthy(check_only) ||
      al_truthy(discovery) ||
      al_truthy(tuning) ||
      al_truthy(formatting) ||
      (!al_is_null(files)))) {
    return "--self-test cannot be combined with formatting, discovery, or file arguments";
  } else if (al_truthy(in_place) && al_truthy(check_only)) {
    return "-i/--in-place and --check are mutually exclusive";
  } else if (al_truthy(al_at_c<4>(flags)) && al_truthy(al_at_c<5>(flags))) {
    return "--fold-macros and --fold-discovered are mutually exclusive";
  } else if (al_truthy(al_at_c<5>(flags)) && al_truthy(no_pass)) {
    return "--fold-discovered cannot be combined with --no-* formatting flags";
  } else if (al_truthy(al_at_c<4>(dcfg)) && al_truthy(al_at_c<5>(dcfg))) {
    return "--discover-macros and --discover-higher-order are mutually exclusive";
  } else if (al_truthy(tuning) && (!al_truthy(discovery))) {
    return "discovery tuning requires --discover-macros or --discover-higher-order";
  } else if (al_truthy(discovery) &&
    (al_truthy(in_place) || al_truthy(check_only) || al_truthy(formatting))) {
    return "macro discovery cannot be combined with -i/--in-place, --check, or formatting flags";
  } else if (al_is_null(files) &&
    (al_truthy(in_place) ||
      al_truthy(check_only) ||
      al_truthy(discovery) ||
      al_truthy(formatting))) {
    return "at least one input file is required";
  } else {
    return nullptr;
  }
}

/// Check self-test conflicts at the parser boundary to avoid recursively invoking the self-test on failure.
[[nodiscard]] AlVal xaf_st_self_test_conflict_p(auto args) {
  const auto cfg = xaf_cli_config(al_cons("--self-test", args));
  return al_equal(xaf_cli_mode_error(
    al_at_c<0>(cfg),
    al_at_c<1>(cfg),
    al_at_c<2>(cfg),
    al_at_c<3>(cfg),
    al_at_c<5>(cfg),
    al_at_c<4>(cfg)
  ), "--self-test cannot be combined with formatting, discovery, or file arguments");
}

/// Checks that parse errors, --check diffs, and discovery parse errors exit 1 cleanly without a Lisp backtrace.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] bool xaf_st_cli_clean_errors(std::string self) {
  const auto mk = al_sys_exec(al_list("mktemp", "-d", "/tmp/alien_fmt_ce_XXXXXX"), "");
  const auto raw_td = al_if((al_nth(int64_t{0}, mk) == int64_t{0}), [&]() { return al_nth(int64_t{1}, mk); }, [&]() { return ""; });
  const auto td = [&]() -> AlVal {
    const auto n = al_len(raw_td);
    if ((n > int64_t{0}) && (al_at(raw_td, al_fx_sub(n, int64_t{1})) == int64_t{10})) {
      return al_sub(raw_td, int64_t{0}, al_fx_sub(n, int64_t{1}));
    } else {
      return raw_td;
    }
  }();
  if (al_len(td) == int64_t{0}) {
    return false;
  } else {
    const auto bad_f = al_cat(td, "/bad.aln");
    const auto dirty_f = al_cat(td, "/dirty.aln");
    const auto sym_f = al_cat(td, "/sym.aln");
    const auto real_d = al_cat(td, "/reald");
    const auto sym_d = al_cat(td, "/symd");
    const auto anc_f = al_cat(real_d, "/a.aln");
    const auto sym_anc_f = al_cat(sym_d, "/a.aln");
    [[maybe_unused]] const auto _md = al_sys_mkdir(real_d);
    [[maybe_unused]] const auto _w1 = al_write_file(bad_f, "(def f (x)\n");
    [[maybe_unused]] const auto _w2 = al_write_file(dirty_f, "(def f (x) (let ((a 1)) (let ((b 2)) (+ a b))))\n");
    [[maybe_unused]] const auto _w3 = al_write_file(anc_f, "(def f (x) (let ((a 1)) (let ((b 2)) (+ a b))))\n");
    [[maybe_unused]] const auto _ln = al_sys_exec(al_list("/bin/ln", "-s", dirty_f, sym_f), "");
    [[maybe_unused]] const auto _ln2 = al_sys_exec(al_list("/bin/ln", "-s", real_d, sym_d), "");
    const auto r_bad = al_sys_exec(al_list(self, bad_f), "");
    const auto r_chk = al_sys_exec(al_list(self, "--check", dirty_f), "");
    const auto r_sym = al_sys_exec(al_list(self, "-i", sym_f), "");
    const auto r_anc = al_sys_exec(al_list(self, "-i", sym_anc_f), "");
    const auto anc_untouched = al_equal(al_read_file(anc_f), "(def f (x) (let ((a 1)) (let ((b 2)) (+ a b))))\n");
    const auto r_dsc = al_sys_exec(al_list(self, "--discover-macros", bad_f), "");
    [[maybe_unused]] const auto _rm = al_sys_exec(al_list("rm", "-rf", "--", td), "");
    const auto no_bt = [=](AlVal r) -> bool {
      return ((al_nth(int64_t{0}, r) == int64_t{1}) &&
        (al_string_find(al_nth(int64_t{2}, r), "LispError", int64_t{0}) < int64_t{0}) &&
        (al_string_find(al_nth(int64_t{2}, r), "Backtrace:", int64_t{0}) < int64_t{0}));
    };
    const auto ok = al_and(
      no_bt(r_bad),
      [&]() -> AlVal {
        return al_and(
          (al_string_find(al_nth(int64_t{2}, r_bad), "parse error", int64_t{0}) >= int64_t{0}),
          [&]() -> AlVal {
            return al_and(
              no_bt(r_chk),
              [&]() -> AlVal {
                return al_and(
                  (al_string_find(al_nth(int64_t{1}, r_chk), "[DIFF]", int64_t{0}) >= int64_t{0}),
                  [&]() -> AlVal {
                    return al_and(
                      no_bt(r_sym),
                      [&]() -> AlVal {
                        return al_and(
                          (al_string_find(al_nth(int64_t{2}, r_sym), "symlink", int64_t{0}) >= int64_t{0}),
                          [&]() -> AlVal {
                            return al_and(
                              no_bt(r_anc),
                              [&]() -> AlVal {
                                return al_and(
                                  (al_string_find(al_nth(int64_t{2}, r_anc), "symlink", int64_t{0}) >= int64_t{0}),
                                  [&]() -> AlVal {
                                    return al_and(anc_untouched, [&]() -> AlVal { return no_bt(r_dsc); });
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
    (void)(al_print(al_cat((al_truthy(ok) ? "  [PASS] " : "[FAIL] "), "cli-clean-exit-1-no-backtrace")));
    return al_truthy(ok);
  }
}

/// Checks that discovery cannot mask a conflicting check, rewrite, fold, or self-test request.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xaf_st_cli_discovery_modes() {
  const auto self = sys_readlink("/proc/self/exe");
  const auto r_check = al_sys_exec(al_list(self, "--check", "--discover-macros", "unused.aln"), "");
  const auto r_write = al_sys_exec(al_list(self, "-i", "--discover-higher-order", "unused.aln"), "");
  const auto r_fold = al_sys_exec(al_list(self, "--fold-discovered", "--discover-macros", "unused.aln"), "");
  const auto r_both = al_sys_exec(al_list(self, "--discover-macros", "--discover-higher-order", "unused.aln"), "");
  const auto r_reversed = al_sys_exec(al_list(self, "--discover-higher-order", "--discover-macros", "unused.aln"), "");
  const auto r_tuning = al_sys_exec(al_list(self, "--discover-prefix", "foo", "unused.aln"), "");
  const auto r_empty = al_sys_exec(al_list(self, "--check"), "");
  const auto r_fmix1 = al_sys_exec(al_list(self, "--fold-macros", "--fold-discovered", "unused.aln"), "");
  const auto r_fmix2 = al_sys_exec(al_list(self, "--fold-discovered", "--fold-macros", "unused.aln"), "");
  const auto r_fno1 = al_sys_exec(al_list(self, "--fold-discovered", "--no-letstar", "unused.aln"), "");
  const auto r_fno2 = al_sys_exec(al_list(self, "--no-letstar", "--fold-discovered", "unused.aln"), "");
  const auto ok = al_and(
    (al_nth(int64_t{0}, r_check) == int64_t{2}),
    [&]() -> AlVal {
      return al_and(
        (al_string_find(al_nth(int64_t{2}, r_check), "macro discovery cannot be combined", int64_t{0}) >= int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            (al_nth(int64_t{0}, r_write) == int64_t{2}),
            [&]() -> AlVal {
              return al_and(
                (al_string_find(al_nth(int64_t{2}, r_write), "macro discovery cannot be combined", int64_t{0}) >= int64_t{0}),
                [&]() -> AlVal {
                  return al_and(
                    (al_nth(int64_t{0}, r_fold) == int64_t{2}),
                    [&]() -> AlVal {
                      return al_and(
                        (al_string_find(al_nth(int64_t{2}, r_fold), "macro discovery cannot be combined", int64_t{0}) >= int64_t{0}),
                        [&]() -> AlVal {
                          return al_and(
                            (al_nth(int64_t{0}, r_both) == int64_t{2}),
                            [&]() -> AlVal {
                              return al_and(
                                (al_string_find(al_nth(int64_t{2}, r_both), "mutually exclusive", int64_t{0}) >= int64_t{0}),
                                [&]() -> AlVal {
                                  return al_and(
                                    (al_nth(int64_t{0}, r_reversed) == int64_t{2}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_equal(al_nth(int64_t{2}, r_reversed), al_nth(int64_t{2}, r_both)),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (al_nth(int64_t{0}, r_tuning) == int64_t{2}),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (al_string_find(al_nth(int64_t{2}, r_tuning), "discovery tuning requires", int64_t{0}) >= int64_t{0}),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    (al_nth(int64_t{0}, r_fmix1) == int64_t{2}),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        (al_string_find(al_nth(int64_t{2}, r_fmix1), "mutually exclusive", int64_t{0}) >= int64_t{0}),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            (al_nth(int64_t{0}, r_fmix2) == int64_t{2}),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                al_equal(al_nth(int64_t{2}, r_fmix2), al_nth(int64_t{2}, r_fmix1)),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    (al_nth(int64_t{0}, r_fno1) == int64_t{2}),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        (al_string_find(al_nth(int64_t{2}, r_fno1), "cannot be combined", int64_t{0}) >= int64_t{0}),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            (al_nth(int64_t{0}, r_fno2) == int64_t{2}),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                al_equal(al_nth(int64_t{2}, r_fno2), al_nth(int64_t{2}, r_fno1)),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    xaf_st_self_test_conflict_p(al_list("--discover-macros")),
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        xaf_st_self_test_conflict_p(al_list("--no-letstar")),
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            xaf_st_self_test_conflict_p(al_list("--discover-prefix", "foo")),
                                                                                            [&]() -> AlVal {
                                                                                              return al_and(
                                                                                                xaf_st_self_test_conflict_p(al_list("--discover-min-gain", "25")),
                                                                                                [&]() -> AlVal {
                                                                                                  return ((al_nth(int64_t{0}, r_empty) == int64_t{2}) &&
                                                                                                    (al_string_find(al_nth(int64_t{2}, r_empty), "at least one input file is required", int64_t{0}) >= int64_t{0}));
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
  (void)(al_print(al_cat((al_truthy(ok) ? "  [PASS] " : "[FAIL] "), "cli-discovery-modes-and-empty-check")));
  return al_and(ok, [&]() -> AlVal { return xaf_st_cli_clean_errors(self); });
}

/// Top-level `alien-fmt` CLI entrypoint dispatching help, self-test, macro discovery, and file formatting.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xa_cli_main() {
  const auto argv = al_sys_argv();
  const auto args = al_if(al_is_null(argv), [&]() { return nullptr; }, [&]() { return al_tail(argv); });
  const auto cfg = xaf_cli_config(args);
  const auto in_place = al_at_c<0>(cfg);
  const auto check_only = al_at_c<1>(cfg);
  const auto self_test = al_at_c<2>(cfg);
  const auto flags = al_at_c<3>(cfg);
  const auto files = al_at_c<4>(cfg);
  const auto dcfg = al_at_c<5>(cfg);
  if (al_eq(in_place, al_sym("help"))) {
    return xaf_print_help();
  } else if (al_eq(in_place, al_sym("usage-error"))) {
    return xaf_cli_error(check_only);
  } else {
    const auto err = xaf_cli_mode_error(in_place, check_only, self_test, flags, dcfg, files);
    if (al_truthy(err)) {
      return xaf_cli_error(err);
    } else if (al_truthy(self_test)) {
      return xaf_run_self_test();
    } else if (al_is_null(files)) {
      (void)(al_print(xaf_usage_line()));
      return int64_t{0};
    } else if (al_truthy(al_at_c<0>(dcfg))) {
      return xaf_discover_files(files, dcfg);
    } else {
      return xaf_process_files(
        files,
        in_place,
        check_only,
        al_if(al_truthy(al_at_c<5>(flags)), [&]() { return std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr, true, true}; }, [&]() { return flags; }),
        int64_t{0}
      );
    }
  }
}

