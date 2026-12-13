// [Alien pure view (cpp) | 162 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xar_stbl_pat_tys_loop(auto pat, auto hint, auto env, auto stbl, auto vt);
[[nodiscard]] AlVal xar_eff_tpset(auto tpset, auto stbl);
[[nodiscard]] AlVal xar_partition_tparams(auto tps);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_trait_hdr(auto f);
[[nodiscard]] AlVal xar_trait_methods(auto f);
[[nodiscard]] AlVal xar_super_closure_loop(auto todo, auto lookup, auto seen, auto acc);
[[nodiscard]] bool xar_impl_cons_shape_p(auto x);
[[nodiscard]] std::string xar_slash_to_dash(std::string s);
[[nodiscard]] std::string xar_name_norm_loop(std::string s, int64_t i, XarStrlist acc);
[[nodiscard]] AlVal xar_user_norms_variants(auto vs, auto acc);
[[nodiscard]] std::string xar_fresh_name_loop(std::string base, int64_t k, auto taken);
[[nodiscard]] AlVal xar_strip_nonlist(auto xs);
[[nodiscard]] AlVal xar_zip_pairs(auto xs, auto ys, auto acc);
[[nodiscard]] std::string xar_trait_default_home(auto tf);

/// Return true when a type symbol or parameterized unique container carries Alien's leading `!` linear/unique ownership sigil.
[[nodiscard]] AlVal xar_ty_is_unique_p(auto ty) {
  if (al_is_sym(ty)) {
    const auto s = al_str(ty);
    return ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33}));
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    const auto [isb, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
    return al_and(
      isb,
      [&]() -> AlVal {
        return al_or(xar_str_eq2(hn, "vec", "map"), [&]() -> AlVal { return al_equal(hn, "record"); });
      }
    );
  } else {
    return nullptr;
  }
}

/// Lowercased parameter name of one generic header element: a bare type parameter, or the head of a
/// Wave-T9C constrained group `(a Ord Show)`.
[[nodiscard]] std::string xar_tparam_elt_name(auto x) {
  if (al_is_pair(x) && al_is_sym(al_head(x))) {
    return al_string_downcase(al_str(al_head(x)));
  } else {
    return al_string_downcase(al_str(x));
  }
}

/// Collect the raw (case-preserving) names of a proper symbol list, used for Wave-T9C constraint
/// names so targets can render `A: Ord` with the declaration's own spelling.
[[nodiscard]] XarStrlist xar_sym_raw_strs(auto xs, XarStrlist acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(xs)) {
    return xar_sym_raw_strs(al_tail(xs), al_cons(al_str(al_head(xs)), acc));
  } else {
    return al_reverse(acc);
  }
}

/// Constraint names declared on one generic header element, in source order, empty for an
/// unconstrained parameter.
[[nodiscard]] XarStrlist xar_tparam_elt_constraints(auto x) {
  if (al_is_pair(x) && al_truthy(xar_proper_list_p(x)) && al_is_sym(al_head(x))) {
    return xar_sym_raw_strs(al_tail(x), nullptr);
  } else {
    return {};
  }
}

/// Extract lowercased generic type parameter names from a parameterized type header, accepting the
/// Wave-T9C constrained form `(a Ord)` beside a bare `a`.
[[nodiscard]] AlVal xar_tparam_strs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(xs)) {
    return xar_tparam_strs(al_tail(xs), al_cons(xar_tparam_elt_name(al_head(xs)), acc));
  } else {
    return al_reverse(acc);
  }
}

/// Split a `struct`/`data`/`type` header (plain symbol or `(Name T1 T2)`) into `(values sym raw-name
/// tparams)`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_split_type_hdr(auto hdr) {
  if (al_is_pair(hdr) && al_is_sym(al_head(hdr))) {
    return std::make_tuple(al_head(hdr), al_str(al_head(hdr)), xar_tparam_strs(al_tail(hdr), nullptr));
  } else {
    return std::make_tuple(hdr, al_if(al_is_sym(hdr), [&]() { return al_str(hdr); }, [&]() { return ""; }), nullptr);
  }
}

/// Return true when every element of a proper list is a symbol (validating generic type parameter lists).
[[nodiscard]] bool xar_all_syms_p(auto xs) {
  return (al_truthy(xar_proper_list_p(xs)) &&
    al_truthy(xar_all_p(
      xs,
      [=](auto x) -> AlVal {
        return al_is_sym(x);
      }
    )));
}

/// Recognize a Wave-T9C constrained generic header element `(a Ord Show)`: a type-parameter symbol
/// followed by at least one trait-constraint name.
[[nodiscard]] bool xar_tparam_constrained_p(auto x) {
  return (al_is_pair(x) &&
    al_truthy(xar_proper_list_p(x)) &&
    al_is_sym(al_head(x)) &&
    (!al_is_null(al_head(x))) &&
    (!(al_eq(al_head(x), true))) &&
    al_is_pair(al_tail(x)) &&
    xar_all_syms_p(al_tail(x)));
}

/// Check whether a `def`/`def-`/`defun`/`defun-local` header is a symbol or a proper `(name tp1 ...)`
/// list whose parameters are bare symbols or Wave-T9C constrained groups.
[[nodiscard]] AlVal xar_fn_hdr_p(auto hdr) {
  return al_or(
    al_is_sym(hdr),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(hdr),
        [&]() -> AlVal {
          return al_and(
            xar_proper_list_p(hdr),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_head(hdr)),
                [&]() -> AlVal {
                  return al_and(
                    (!al_is_null(al_head(hdr))),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_eq(al_head(hdr), true))),
                        [&]() -> AlVal {
                          return xar_t15_fn_hdr_tail_p(al_tail(hdr));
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

/// Build the `lowercased parameter -> constraint names` map of a generic header tail, the single
/// source every target renderer reads Wave-T9C bounds from.
[[nodiscard]] AlVal xar_hdr_constraints_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_is_pair(xs)) {
    const auto cs = xar_tparam_elt_constraints(al_head(xs));
    return xar_hdr_constraints_loop(
      al_tail(xs),
      al_if(al_is_null(cs), [&]() { return acc; }, [&]() { return al_put(acc, xar_tparam_elt_name(al_head(xs)), cs); })
    );
  } else {
    return acc;
  }
}

/// Constraint map of a `def` header (empty when the declaration constrains nothing).
[[nodiscard]] AlVal xar_hdr_constraints(auto hdr) {
  if (al_is_pair(hdr) && al_is_sym(al_head(hdr))) {
    return xar_hdr_constraints_loop(xar_t15_header_params(hdr), AlMap{});
  } else {
    return AlMap{};
  }
}

/// Constraint-name lists aligned with a declaration's value type parameters, so bound rendering
/// walks parameters and bounds in lockstep.
[[nodiscard]] AlVal xar_tparam_bounds(auto tps, auto cmap, auto acc) {
  if (al_is_null(tps)) {
    return al_reverse(acc);
  } else {
    return xar_tparam_bounds(
      al_tail(tps),
      cmap,
      al_cons(al_map_get_or(cmap, al_head(tps), nullptr), acc)
    );
  }
}

/// True when at least one of a declaration's type parameters carries a Wave-T9C constraint.
[[nodiscard]] bool xar_any_bounds_p(auto bounds) {
  if (al_is_null(bounds)) {
    return false;
  } else if (!al_is_null(al_head(bounds))) {
    return true;
  } else {
    return xar_any_bounds_p(al_tail(bounds));
  }
}

/// Split a function header (symbol or `(name tp1 ...)`) into `(values fn-sym raw-name tparams)`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_split_fn_hdr(auto hdr) {
  if (al_is_pair(hdr) && al_is_sym(al_head(hdr))) {
    return std::make_tuple(al_head(hdr), al_str(al_head(hdr)), xar_tparam_strs(xar_t15_header_params(hdr), nullptr));
  } else {
    return std::make_tuple(hdr, al_if(al_is_sym(hdr), [&]() { return al_str(hdr); }, [&]() { return ""; }), nullptr);
  }
}

/// Attach the active generic type-parameter set to an immutable symbol table copy for scoped type rendering.
[[nodiscard]] AlVal xar_stbl_with_tpset(auto stbl, auto tpset) {
  if (al_is_null(tpset)) {
    return stbl;
  } else {
    return al_put(al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return stbl; }), "__cur_tpset", tpset);
  }
}

/// Check whether a string already appears in a string list.
[[nodiscard]] bool xar_str_in_list_p(std::string s, XarStrlist xs) {
  if (al_is_null(xs)) {
    return false;
  } else if (al_equal(al_head(xs), s)) {
    return true;
  } else {
    return xar_str_in_list_p(s, al_tail(xs));
  }
}

/// Index one parameter's constraints by canonical trait key, preserving every parameter that carries
/// the same trait in declaration order so multi-parameter Rust call sites can pick the matching bound.
[[nodiscard]] AlVal xar_bounds_add_traits(auto cs, std::string tvname, auto env, auto stbl, auto acc) {
  if (al_is_null(cs)) {
    return acc;
  } else {
    return xar_bounds_add_traits(
      al_tail(cs),
      tvname,
      env,
      stbl,
      [&]() -> AlVal {
        const auto k = xar_resolve_trait_key_env(al_head(cs), env, stbl);
        const auto prev = al_map_get_or(acc, k, nullptr);
        if (xar_str_in_list_p(tvname, prev)) {
          return acc;
        } else {
          return al_put(acc, k, xar_append_fast(prev, al_list(tvname)));
        }
      }()
    );
  }
}

/// Walk a declaration's parameters and constraint lists in lockstep, building `trait-key -> rendered
/// parameter list`.
[[nodiscard]] AlVal xar_stbl_bounds_map(auto tps, auto bounds, auto tpset, auto env, auto stbl, auto acc) {
  if (al_is_null(tps)) {
    return acc;
  } else {
    const auto tv = al_map_get_or(tpset, al_head(tps), al_head(tps));
    const auto cs = al_if(al_is_null(bounds), [&]() { return nullptr; }, [&]() { return al_head(bounds); });
    return xar_stbl_bounds_map(
      al_tail(tps),
      al_if(al_is_null(bounds), [&]() { return nullptr; }, [&]() { return al_tail(bounds); }),
      tpset,
      env,
      stbl,
      al_if(al_is_null(cs), [&]() { return acc; }, [&]() { return xar_bounds_add_traits(cs, tv, env, stbl, acc); })
    );
  }
}

/// Attach the enclosing declaration's Wave-T9C bounds to a symbol-table copy, resolving each trait
/// name in `env` so Rust call sites qualify module-scoped trait methods as `A::m(..)` too.
[[nodiscard]] AlVal xar_stbl_with_bounds_in(auto stbl, auto env, auto tps, auto bounds, auto tpset) {
  const auto m = xar_stbl_bounds_map(tps, bounds, tpset, env, stbl, AlMap{});
  if (al_len(al_map_keys(m)) == int64_t{0}) {
    return stbl;
  } else {
    return al_put(al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return stbl; }), "__cur_bounds", m);
  }
}

/// Attach top-level Wave-T9C bounds to a symbol-table copy when no module scope is active.
[[nodiscard]] AlVal xar_stbl_with_bounds(auto stbl, auto tps, auto bounds, auto tpset) {
  return xar_stbl_with_bounds_in(stbl, nullptr, tps, bounds, tpset);
}

/// All rendered type parameters in scope whose bound declares a trait method resolved in `env`, in declaration order.
[[nodiscard]] AlVal xar_cur_bound_tvs_in(std::string raw, auto env, auto stbl) {
  if (al_is_null(stbl)) {
    return nullptr;
  } else {
    const auto bm = al_get(stbl, "__cur_bounds");
    if (al_is_null(bm)) {
      return nullptr;
    } else {
      const auto [tl, _mlow] = xar_method_trait_in(raw, env, stbl);
      if (al_is_null(tl)) {
        return nullptr;
      } else {
        return al_get(bm, tl);
      }
    }
  }
}

/// All rendered type parameters in scope whose bound declares a bare trait method, in declaration order.
[[nodiscard]] AlVal xar_cur_bound_tvs(std::string mlow, auto stbl) {
  return xar_cur_bound_tvs_in(mlow, nullptr, stbl);
}

/// Unambiguous rendered type parameter whose bound declares a trait method resolved in `env`, or `nil`.
[[nodiscard]] AlVal xar_cur_bound_tv_in(std::string raw, auto env, auto stbl) {
  const auto tvs = xar_cur_bound_tvs_in(raw, env, stbl);
  if (al_is_pair(tvs) && al_is_null(al_tail(tvs))) {
    return al_head(tvs);
  } else {
    return nullptr;
  }
}

/// Unambiguous rendered type parameter whose bound declares a bare trait method, or `nil`.
[[nodiscard]] AlVal xar_cur_bound_tv(std::string mlow, auto stbl) {
  return xar_cur_bound_tv_in(mlow, nullptr, stbl);
}

/// Record typed parameter raw type expressions into `acc`, clearing untyped names so shadowing stays
/// accurate when Rust resolves trait dispatch arguments.
[[nodiscard]] AlVal xar_stbl_put_param_tys_loop(auto params, auto acc) {
  if (!al_is_pair(params)) {
    return acc;
  } else if (al_is_sym(al_head(params)) &&
    al_equal(al_string_downcase(al_str(al_head(params))), "&rest")) {
    return xar_stbl_put_param_tys_loop(al_tail(params), acc);
  } else {
    const auto [psym, has_ty, ty, _hp, _pr] = xar_split_typed_param(al_head(params));
    const auto k = al_string_downcase(al_str(psym));
    return xar_stbl_put_param_tys_loop(
      al_tail(params),
      al_if(al_truthy(has_ty), [&]() { return al_put(acc, k, ty); }, [&]() { return al_put(acc, k, nullptr); })
    );
  }
}

/// Attach the enclosing function's parameter type expressions to `stbl` for Rust trait-call dispatch
/// and non-Clone function-argument handling.
[[nodiscard]] AlVal xar_stbl_with_param_tys(auto stbl, auto params) {
  const auto prev = al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return al_map_get_or(stbl, "__cur_var_tys", AlMap{}); });
  return al_put(al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return stbl; }), "__cur_var_tys", xar_stbl_put_param_tys_loop(params, prev));
}

/// Check whether a raw Alien type expression is a `(fn ...)` / `(function ...)` type (ignoring `!`).
[[nodiscard]] bool xar_ty_is_fn_p(auto ty) {
  return (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    al_truthy([&]() -> AlVal {
      const auto [_isb, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
      return xar_str_eq2(hn, "fn", "function");
    }()));
}

/// Extract the compile-time length of a sized vector type (`(f64-vec N)`, `(vec T N)`, `(pvec T N)`),
/// or `-1` when the type is not length-indexed.
[[nodiscard]] int64_t xar_ty_sized_len(auto ty) {
  if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    const auto [_isb, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
    if (al_truthy(xar_prim_vec_head_p(hn))) {
      return xar_prim_vec_len(al_tail(ty));
    } else if (al_equal(hn, "vec") || al_equal(hn, "pvec")) {
      return xar_vec_tail_len(al_tail(ty));
    } else {
      return int64_t{-1};
    }
  } else {
    return int64_t{-1};
  }
}

/// Last element of a non-empty proper list, used to inspect the tail value of a `progn` expression.
[[nodiscard]] AlVal xar_list_last(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (!al_is_pair(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xar_list_last(al_tail(xs));
  }
}

/// Best-effort inference of a call argument's raw Alien type expression from literals, tracked
/// parameter/local types, container indexing, primitive ops, and simple conditionals.
[[nodiscard]] AlVal xar_infer_arg_ty(auto arg, auto stbl) {
  if (al_is_null(stbl)) {
    return nullptr;
  } else if (al_is_f64(arg)) {
    return al_sym("f64");
  } else if (al_is_int(arg)) {
    return al_sym("i64");
  } else if (al_is_str(arg)) {
    return al_sym("str");
  } else if (al_eq(arg, true)) {
    return al_sym("bool");
  } else if (al_is_sym(arg) && (!al_is_null(arg))) {
    const auto vt = al_get(stbl, "__cur_var_tys");
    if (al_is_null(vt)) {
      return nullptr;
    } else {
      return al_get(vt, al_string_downcase(al_str(arg)));
    }
  } else if (al_is_pair(arg) && al_is_sym(al_head(arg))) {
    const auto hn = al_string_downcase(al_str(al_head(arg)));
    const auto args = al_tail(arg);
    if (al_equal(hn, "__xar_t15_call")) {
      return al_nth(int64_t{5}, al_head(al_tail(arg)));
    } else if (al_truthy(xar_t18b_dyn_form_p(hn))) {
      return xar_t18b_marker_ty(arg);
    } else if (al_equal(hn, "cdr") && al_is_pair(args)) {
      return xar_t15_pair_item_type(al_head(args), int64_t{1}, stbl);
    } else if ((al_equal(hn, "at") ||
        al_equal(hn, "vec-ref") ||
        al_equal(hn, "pvec-ref") ||
        al_equal(hn, "vec-get-or") ||
        al_equal(hn, "pvec-get-or") ||
        al_equal(hn, "car") ||
        al_equal(hn, "list-head-or")) &&
      al_is_pair(args)) {
      const auto cty = xar_infer_arg_ty(al_head(args), stbl);
      if (al_is_pair(cty) && al_is_sym(al_head(cty)) && al_is_pair(al_tail(cty))) {
        const auto [_isb, chn] = xar_strip_bang(al_string_downcase(al_str(al_head(cty))));
        if ((al_equal(hn, "car") && al_equal(chn, "pair")) ||
          al_equal(chn, "vec") ||
          al_equal(chn, "pvec") ||
          al_equal(chn, "list")) {
          return al_head(al_tail(cty));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "if") && al_is_pair(args) && al_is_pair(al_tail(args))) {
      const auto t1 = xar_infer_arg_ty(al_head(al_tail(args)), stbl);
      if (!al_is_null(t1)) {
        return t1;
      } else if (al_is_pair(al_tail(al_tail(args)))) {
        return xar_infer_arg_ty(al_head(al_tail(al_tail(args))), stbl);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "progn") && al_is_pair(args)) {
      return xar_infer_arg_ty(xar_list_last(args), stbl);
    } else if (al_equal(hn, "fx+") ||
      al_equal(hn, "fx-") ||
      al_equal(hn, "fx*") ||
      al_equal(hn, "fx/") ||
      al_equal(hn, "fxmod") ||
      al_equal(hn, "fxand") ||
      al_equal(hn, "fxor") ||
      al_equal(hn, "fxxor") ||
      al_equal(hn, "fxshl") ||
      al_equal(hn, "fxshr") ||
      al_equal(hn, "+") ||
      al_equal(hn, "-") ||
      al_equal(hn, "*") ||
      al_equal(hn, "/") ||
      al_equal(hn, "mod") ||
      al_equal(hn, "len") ||
      al_equal(hn, "str-len") ||
      al_equal(hn, "vec-len") ||
      al_equal(hn, "pvec-len") ||
      al_equal(hn, "int")) {
      return al_sym("i64");
    } else if (al_equal(hn, "f64+") ||
      al_equal(hn, "f64-") ||
      al_equal(hn, "f64*") ||
      al_equal(hn, "f64/") ||
      al_equal(hn, "f64-sqrt") ||
      al_equal(hn, "f64") ||
      al_equal(hn, "f64-fma") ||
      al_equal(hn, "f64-floor") ||
      al_equal(hn, "f64-ceil") ||
      al_equal(hn, "f64-trunc") ||
      al_equal(hn, "f32-fma") ||
      al_equal(hn, "f16-bits->f32")) {
      return al_sym("f64");
    } else if (al_equal(hn, "f32->f16-bits")) {
      return al_sym("i64");
    } else if (al_equal(hn, "cat") ||
      al_equal(hn, "str") ||
      al_equal(hn, "sub") ||
      al_equal(hn, "string-append") ||
      al_equal(hn, "substring")) {
      return al_sym("str");
    } else if (al_equal(hn, "not") ||
      al_equal(hn, "=") ||
      al_equal(hn, "<") ||
      al_equal(hn, ">") ||
      al_equal(hn, "<=") ||
      al_equal(hn, ">=") ||
      al_equal(hn, "fx=") ||
      al_equal(hn, "fx<") ||
      al_equal(hn, "fx>") ||
      al_equal(hn, "fx<=") ||
      al_equal(hn, "fx>=") ||
      al_equal(hn, "f64=") ||
      al_equal(hn, "f64<") ||
      al_equal(hn, "f64>") ||
      al_equal(hn, "equal") ||
      al_equal(hn, "eq") ||
      al_equal(hn, "null")) {
      return al_sym("bool");
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Select the exact scalar float helper in the target's naming convention, rejecting invalid arity.
[[nodiscard]] std::string xar_fpx_helper(std::string hn, int64_t n, std::string lang) {
  const auto fma = xar_str_eq2(hn, "f64-fma", "f32-fma");
  if (!(n == (al_truthy(fma) ? int64_t{3} : int64_t{1}))) {
    throw std::runtime_error(al_str(al_cat(hn, ": expected ", (al_truthy(fma) ? "three operands" : "one operand"))));
  } else if (al_equal(lang, "go")) {
    const auto xar_case_k = hn;
    if (al_equal(xar_case_k, "f64-fma")) {
      return "alF64Fma";
    } else if (al_equal(xar_case_k, "f32-fma")) {
      return "alF32Fma";
    } else if (al_equal(xar_case_k, "f64-floor")) {
      return "alF64Floor";
    } else if (al_equal(xar_case_k, "f64-ceil")) {
      return "alF64Ceil";
    } else if (al_equal(xar_case_k, "f64-trunc")) {
      return "alF64Trunc";
    } else if (al_equal(xar_case_k, "f16-bits->f32")) {
      return "alF16Widen";
    } else {
      return "alF16Narrow";
    }
  } else {
    const auto xar_case_k = hn;
    if (al_equal(xar_case_k, "f64-fma")) {
      return "al_f64_fma";
    } else if (al_equal(xar_case_k, "f32-fma")) {
      return "al_f32_fma";
    } else if (al_equal(xar_case_k, "f64-floor")) {
      return "al_f64_floor";
    } else if (al_equal(xar_case_k, "f64-ceil")) {
      return "al_f64_ceil";
    } else if (al_equal(xar_case_k, "f64-trunc")) {
      return "al_f64_trunc";
    } else if (al_equal(xar_case_k, "f16-bits->f32")) {
      return "al_f16_widen";
    } else {
      return "al_f16_narrow";
    }
  }
}

/// Keep the exact builtin dispatch separate from ordinary target name mangling.
[[nodiscard]] bool xar_fpx_builtin_p(std::string hn) {
  return (al_truthy(xar_str_eq2(hn, "f64-fma", "f32-fma")) ||
    al_truthy(xar_str_eq2(hn, "f16-bits->f32", "f32->f16-bits")) ||
    al_truthy(xar_str_eq2(hn, "f64-floor", "f64-ceil")) ||
    al_equal(hn, "f64-trunc"));
}

/// Update `__cur_var_tys` for parallel `let`/`par-let` bindings so local aliases propagate type
/// parameters and shadowed names never leak outer types.
[[nodiscard]] AlVal xar_stbl_let_tys_loop(auto bnds, auto outer_stbl, auto acc) {
  if (!al_is_pair(bnds)) {
    return acc;
  } else {
    const auto b = al_head(bnds);
    const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
    const auto rhs = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto [sym, has_ty, ty] = xar_split_let_lhs(lhs);
    const auto ity = al_if(al_truthy(has_ty), [&]() { return ty; }, [&]() { return xar_infer_arg_ty(rhs, outer_stbl); });
    return xar_stbl_let_tys_loop(
      al_tail(bnds),
      outer_stbl,
      al_put(acc, al_string_downcase(al_str(sym)), ity)
    );
  }
}

/// Update `__cur_var_tys` sequentially for `let*` bindings.
[[nodiscard]] AlVal xar_stbl_letstar_tys_loop(auto bnds, auto stbl) {
  if (!al_is_pair(bnds)) {
    return stbl;
  } else {
    const auto b = al_head(bnds);
    const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
    const auto rhs = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto [sym, has_ty, ty] = xar_split_let_lhs(lhs);
    const auto ity = al_if(al_truthy(has_ty), [&]() { return ty; }, [&]() { return xar_infer_arg_ty(rhs, stbl); });
    const auto vt = al_map_get_or(stbl, "__cur_var_tys", AlMap{});
    const auto st2 = al_put(stbl, "__cur_var_tys", al_put(vt, al_string_downcase(al_str(sym)), ity));
    return xar_stbl_letstar_tys_loop(al_tail(bnds), st2);
  }
}

/// Return an updated `stbl` carrying `let`/`par-let`/`let*` binding types when Rust trait bounds or
/// trait declarations are active, leaving `stbl` untouched otherwise.
[[nodiscard]] AlVal xar_stbl_let_tys(auto stbl, auto bnds, bool is_star, std::string lang) {
  const auto st1 = [&]() -> AlVal {
    if (al_equal(lang, "rust") &&
      (!al_is_null(stbl)) &&
      (al_has(stbl, "__cur_bounds") ||
        al_has(stbl, "__has_traits") ||
        al_has(stbl, "__xar_t18_rust_scope"))) {
      if (is_star) {
        return xar_stbl_letstar_tys_loop(bnds, stbl);
      } else {
        const auto vt = al_map_get_or(stbl, "__cur_var_tys", AlMap{});
        return al_put(stbl, "__cur_var_tys", xar_stbl_let_tys_loop(bnds, stbl, vt));
      }
    } else {
      return stbl;
    }
  }();
  if (al_equal(lang, "rust")) {
    return xar_t21_rust_bor_let_vars(st1, bnds, is_star);
  } else {
    return st1;
  }
}

/// Return an updated `stbl` recording lambda parameter types when Rust trait bounds or traits are active.
[[nodiscard]] AlVal xar_stbl_lambda_tys(auto stbl, auto params, std::string lang) {
  const auto st1 = [&]() -> AlVal {
    if (al_equal(lang, "rust") &&
      (!al_is_null(stbl)) &&
      (al_has(stbl, "__cur_bounds") || al_has(stbl, "__has_traits"))) {
      return xar_stbl_with_param_tys(stbl, params);
    } else {
      return stbl;
    }
  }();
  if (al_equal(lang, "rust")) {
    return xar_t21_rust_bor_shadow(st1, params);
  } else {
    return st1;
  }
}

/// Update `__cur_var_tys` for `mv-let`/`bind` binders: declared binder types win, then element types
/// inferred from a direct `(values ...)` (or single-value) producer, else `nil` to clear shadowed outer types.
[[nodiscard]] AlVal xar_stbl_mvlet_tys_loop(auto vars, auto vals, auto outer_stbl, auto acc) {
  if (!al_is_pair(vars)) {
    return acc;
  } else {
    const auto [sym, has_ty, ty] = xar_split_let_lhs(al_head(vars));
    const auto has_v = al_is_pair(vals);
    const auto ity = [&]() -> AlVal {
      if (al_truthy(has_ty)) {
        return ty;
      } else if (al_truthy(has_v)) {
        return xar_infer_arg_ty(al_head(vals), outer_stbl);
      } else {
        return nullptr;
      }
    }();
    const auto acc2 = al_if((al_is_sym(sym) && (!(al_equal(al_str(sym), "_")))), [&]() { return al_put(acc, al_string_downcase(al_str(sym)), ity); }, [&]() { return acc; });
    return xar_stbl_mvlet_tys_loop(
      al_tail(vars),
      al_if(al_truthy(has_v), [&]() { return al_tail(vals); }, [&]() { return nullptr; }),
      outer_stbl,
      acc2
    );
  }
}

/// Return an updated `stbl` recording `mv-let`/`bind` binder types when Rust trait bounds or traits are active.
[[nodiscard]] AlVal xar_stbl_mvlet_tys(auto stbl, auto vars, auto prod, std::string lang) {
  const auto st1 = [&]() -> AlVal {
    if (al_equal(lang, "rust") &&
      (!al_is_null(stbl)) &&
      (al_has(stbl, "__cur_bounds") || al_has(stbl, "__has_traits")) &&
      al_truthy(xar_proper_list_p(vars))) {
      const auto vals = [&]() -> AlVal {
        if (al_is_pair(prod) &&
          al_is_sym(al_head(prod)) &&
          al_equal(al_string_downcase(al_str(al_head(prod))), "values")) {
          return al_tail(prod);
        } else if (al_is_pair(vars) && al_is_null(al_tail(vars))) {
          return al_list(prod);
        } else {
          return nullptr;
        }
      }();
      const auto vt = al_map_get_or(stbl, "__cur_var_tys", AlMap{});
      return al_put(stbl, "__cur_var_tys", xar_stbl_mvlet_tys_loop(vars, vals, stbl, vt));
    } else {
      return stbl;
    }
  }();
  if (al_equal(lang, "rust") && al_truthy(xar_proper_list_p(vars))) {
    return xar_t21_rust_bor_shadow(st1, vars);
  } else {
    return st1;
  }
}

/// Propagate struct/ADT field types into constructor sub-patterns and clear/retype shadowed match binders.
[[nodiscard]] AlVal xar_stbl_pat_tys_fields(auto args, auto ftys, auto env, auto stbl, auto vt) {
  if (!al_is_pair(args)) {
    return vt;
  } else {
    const auto ft = al_if(al_is_pair(ftys), [&]() { return al_head(ftys); }, [&]() { return nullptr; });
    const auto frem = al_if(al_is_pair(ftys), [&]() { return al_tail(ftys); }, [&]() { return nullptr; });
    return xar_stbl_pat_tys_fields(
      al_tail(args),
      frem,
      env,
      stbl,
      xar_stbl_pat_tys_loop(al_head(args), ft, env, stbl, vt)
    );
  }
}

/// Apply `xar-stbl-pat-tys-loop` across every branch of an `(or ...)` pattern.
[[nodiscard]] AlVal xar_stbl_pat_tys_or(auto alts, auto hint, auto env, auto stbl, auto vt) {
  if (!al_is_pair(alts)) {
    return vt;
  } else {
    return xar_stbl_pat_tys_or(
      al_tail(alts),
      hint,
      env,
      stbl,
      xar_stbl_pat_tys_loop(al_head(alts), hint, env, stbl, vt)
    );
  }
}

/// Record every symbol bound by `pat` in `vt`, using `hint` or resolved struct/ADT field types so shadowed
/// names never retain an outer type-parameter binding inside match guards or bodies.
[[nodiscard]] AlVal xar_stbl_pat_tys_loop(auto pat, auto hint, auto env, auto stbl, auto vt) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_f64(pat) || al_is_str(pat)) {
    return vt;
  } else if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    if (al_equal(nm, "_") ||
      al_equal(nm, "nil") ||
      al_equal(nm, "t") ||
      al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))) {
      return vt;
    } else {
      return al_put(vt, al_string_downcase(nm), hint);
    }
  } else if (!al_is_pair(pat)) {
    return vt;
  } else if (al_is_sym(al_head(pat)) &&
    (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit")))) {
    return vt;
  } else if (al_is_sym(al_head(pat))) {
    const auto hn = al_str(al_head(pat));
    const auto args = al_tail(pat);
    if (al_equal(hn, "or")) {
      return xar_stbl_pat_tys_or(args, hint, env, stbl, vt);
    } else {
      const auto ftys = xar_stbl_get_field_tys_in(hn, env, stbl);
      return xar_stbl_pat_tys_fields(args, ftys, env, stbl, vt);
    }
  } else {
    return vt;
  }
}

/// Clear the transient match-scrutinee type hint on `stbl` before descending into an inner arm or `recv-match`.
[[nodiscard]] AlVal xar_stbl_clear_match_scrut(auto stbl) {
  if ((!al_is_null(stbl)) && al_has(stbl, "__cur_match_scrut_ty")) {
    return al_put(stbl, "__cur_match_scrut_ty", nullptr);
  } else {
    return stbl;
  }
}

/// Return an updated `stbl` carrying pattern binder types for a `match`/`recv-match` arm and clearing
/// shadowed Rust borrow-variable markers from `__cur_bor_vars`.
[[nodiscard]] AlVal xar_stbl_pat_tys(auto stbl, auto pat, auto env, std::string lang) {
  const auto st1 = [&]() -> AlVal {
    if (al_equal(lang, "rust") &&
      (!al_is_null(stbl)) &&
      (al_has(stbl, "__cur_bounds") || al_has(stbl, "__has_traits"))) {
      const auto hint = al_get(stbl, "__cur_match_scrut_ty");
      [[maybe_unused]] const auto _x_th_1 = al_map_get_or(stbl, "__cur_var_tys", AlMap{});
      [[maybe_unused]] const auto _x_th_2 = xar_stbl_pat_tys_loop(pat, hint, env, stbl, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_put(stbl, "__cur_var_tys", _x_th_2);
      return xar_stbl_clear_match_scrut(_x_th_3);
    } else {
      return stbl;
    }
  }();
  if (al_equal(lang, "rust")) {
    return xar_t21_rust_bor_shadow(st1, xar_t21_pat_binders(pat, nullptr));
  } else {
    return st1;
  }
}

/// Collect all parameter indices of a trait method whose declared type is the trait's type variable.
[[nodiscard]] AlVal xar_trait_dispatch_idxs_loop(auto params, std::string tyvar, int64_t i, auto acc) {
  if (!al_is_pair(params)) {
    return al_reverse(acc);
  } else {
    const auto [_ps, has_ty, ty] = xar_split_typed_item(al_head(params));
    return xar_trait_dispatch_idxs_loop(
      al_tail(params),
      tyvar,
      al_fx_add(i, int64_t{1}),
      al_if((al_truthy(has_ty) && al_is_sym(ty) && al_equal(al_string_downcase(al_str(ty)), tyvar)), [&]() { return al_cons(i, acc); }, [&]() { return acc; })
    );
  }
}

/// All parameter indices of trait method `mlow` declared with the trait's implementing type variable.
[[nodiscard]] AlVal xar_trait_dispatch_idxs(std::string mlow, auto tf) {
  if (al_is_null(tf)) {
    return al_list(int64_t{0});
  } else {
    const auto [_tr, tyvar] = xar_trait_hdr(tf);
    const auto decls = xar_filter(
      xar_trait_methods(tf),
      [=](auto d) -> AlVal {
        return al_equal(al_string_downcase(al_str(al_head(d))), mlow);
      }
    );
    if (al_is_null(decls) || al_equal(tyvar, "")) {
      return nullptr;
    } else {
      return xar_trait_dispatch_idxs_loop(
        al_head(al_tail(al_head(decls))),
        tyvar,
        int64_t{0},
        nullptr
      );
    }
  }
}

/// Resolve an inferred raw type expression to a matching rendered type parameter in `tvs`, or `nil`.
[[nodiscard]] AlVal xar_ty_match_bound_tv(auto aty, auto tpset, XarStrlist tvs) {
  if (al_is_sym(aty) && (!al_is_null(tpset))) {
    const auto [_isb, nm] = xar_strip_bang(al_string_downcase(al_str(aty)));
    const auto tv = al_get(tpset, nm);
    if (al_is_str(tv) && xar_str_in_list_p(tv, tvs)) {
      return tv;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Pick the qualifying Rust type parameter by checking the trait method's dispatch argument indices.
[[nodiscard]] AlVal xar_rust_pick_tv_from_idxs(auto idxs, auto args, int64_t nargs, auto tpset, XarStrlist tvs, auto stbl) {
  if (al_is_null(idxs)) {
    return nullptr;
  } else {
    const auto idx = al_head(idxs);
    if ((idx >= int64_t{0}) && (idx < nargs)) {
      const auto hit = xar_ty_match_bound_tv(xar_infer_arg_ty(al_nth(idx, args), stbl), tpset, tvs);
      if (!al_is_null(hit)) {
        return hit;
      } else {
        return xar_rust_pick_tv_from_idxs(al_tail(idxs), args, nargs, tpset, tvs, stbl);
      }
    } else {
      return xar_rust_pick_tv_from_idxs(al_tail(idxs), args, nargs, tpset, tvs, stbl);
    }
  }
}

/// Fallback scan across all call arguments when no trait dispatch index matched.
[[nodiscard]] AlVal xar_rust_pick_tv_from_args(auto args, auto tpset, XarStrlist tvs, auto stbl) {
  if (!al_is_pair(args)) {
    return nullptr;
  } else {
    const auto hit = xar_ty_match_bound_tv(xar_infer_arg_ty(al_head(args), stbl), tpset, tvs);
    if (!al_is_null(hit)) {
      return hit;
    } else {
      return xar_rust_pick_tv_from_args(al_tail(args), tpset, tvs, stbl);
    }
  }
}

/// True when a call argument is a concrete literal or carries a known non-type-parameter type.
[[nodiscard]] bool xar_rust_arg_is_concrete_p(auto arg, auto tpset, auto stbl) {
  if (al_is_int(arg) || al_is_f64(arg) || al_is_str(arg) || al_is_null(arg) || al_eq(arg, true)) {
    return true;
  } else {
    const auto aty = xar_infer_arg_ty(arg, stbl);
    if (al_is_null(aty)) {
      return false;
    } else if (al_is_sym(aty)) {
      const auto [_isb, nm] = xar_strip_bang(al_string_downcase(al_str(aty)));
      return (al_is_null(tpset) || (!(al_has(tpset, nm))));
    } else {
      return true;
    }
  }
}

/// True when any trait-dispatch argument at indices `idxs` is concrete rather than a type parameter.
[[nodiscard]] bool xar_rust_any_idx_concrete_p(auto idxs, auto args, int64_t nargs, auto tpset, auto stbl) {
  if (al_is_null(idxs)) {
    return false;
  } else {
    const auto idx = al_head(idxs);
    if ((idx >= int64_t{0}) &&
      (idx < nargs) &&
      xar_rust_arg_is_concrete_p(al_nth(idx, args), tpset, stbl)) {
      return true;
    } else {
      return xar_rust_any_idx_concrete_p(al_tail(idxs), args, nargs, tpset, stbl);
    }
  }
}

/// Pick the Rust type parameter (`A`, `B`, ...) that qualifies a trait-method call site resolved in `env`
/// from its actual dispatch arguments, or `nil` when the call should stay unqualified.
[[nodiscard]] AlVal xar_rust_call_bound_tv_in(std::string raw, auto args, auto env, auto stbl) {
  const auto tvs = xar_cur_bound_tvs_in(raw, env, stbl);
  if (al_is_null(tvs)) {
    return nullptr;
  } else {
    const auto [tl, mlow] = xar_method_trait_in(raw, env, stbl);
    const auto tpset = xar_eff_tpset(nullptr, stbl);
    const auto tf = al_if(al_is_null(tl), [&]() { return nullptr; }, [&]() { return xar_trait_form_of(tl, stbl); });
    const auto idxs = xar_trait_dispatch_idxs(mlow, tf);
    const auto nargs = xar_proper_list_len(args);
    const auto hit = xar_rust_pick_tv_from_idxs(idxs, args, nargs, tpset, tvs, stbl);
    if (!al_is_null(hit)) {
      return hit;
    } else if (al_is_null(al_tail(tvs))) {
      if (xar_rust_any_idx_concrete_p(idxs, args, nargs, tpset, stbl)) {
        return nullptr;
      } else {
        return al_head(tvs);
      }
    } else {
      return xar_rust_pick_tv_from_args(args, tpset, tvs, stbl);
    }
  }
}

/// Pick the Rust type parameter qualifying a bare trait-method call site without module context.
[[nodiscard]] AlVal xar_rust_call_bound_tv(std::string raw, auto args, auto stbl) {
  return xar_rust_call_bound_tv_in(raw, args, nullptr, stbl);
}

/// Prepare arguments for a Rust bound-qualified trait call: borrow `(fn ...)`-typed identifiers with
/// `&` (since `impl Fn` is not `Clone` and `&F` implements `Fn`), and `.clone()` other identifiers.
[[nodiscard]] XarStrlist xar_rust_clone_bound_args_typed(auto raw_args, auto vals, auto stbl, XarStrlist acc) {
  if (al_is_null(vals)) {
    return al_reverse(acc);
  } else {
    const auto v = al_head(vals);
    const auto has_raw = al_is_pair(raw_args);
    const auto r = al_if(al_truthy(has_raw), [&]() { return al_head(raw_args); }, [&]() { return nullptr; });
    const auto rrem = al_if(al_truthy(has_raw), [&]() { return al_tail(raw_args); }, [&]() { return nullptr; });
    const auto out = [&]() -> AlVal {
      if (al_truthy(xar_ident_like_p(v))) {
        if (al_truthy(has_raw) && xar_ty_is_fn_p(xar_infer_arg_ty(r, stbl))) {
          return al_cat("&", v);
        } else {
          return al_cat(v, ".clone()");
        }
      } else {
        return v;
      }
    }();
    return xar_rust_clone_bound_args_typed(rrem, al_tail(vals), stbl, al_cons(out, acc));
  }
}

/// Convert concrete `str` arguments to owned `String` (`.to_string()`) on unqualified Rust trait-method
/// forwarder calls, matching `impl Trait for String` when Alien string literals or locals render as `&str`.
[[nodiscard]] XarStrlist xar_rust_coerce_trait_str_args(auto raw_args, auto vals, auto stbl, XarStrlist acc) {
  if (al_is_null(vals)) {
    return al_reverse(acc);
  } else {
    const auto v = al_head(vals);
    const auto has_raw = al_is_pair(raw_args);
    const auto r = al_if(al_truthy(has_raw), [&]() { return al_head(raw_args); }, [&]() { return nullptr; });
    const auto rrem = al_if(al_truthy(has_raw), [&]() { return al_tail(raw_args); }, [&]() { return nullptr; });
    const auto out = al_if((al_truthy(has_raw) && al_eq(xar_infer_arg_ty(r, stbl), al_sym("str"))), [&]() { return al_cat(xar_wrap_recv(v), ".to_string()"); }, [&]() { return v; });
    return xar_rust_coerce_trait_str_args(rrem, al_tail(vals), stbl, al_cons(out, acc));
  }
}

/// Attach the enclosing function's declared `!e` effect-variable set to an immutable symbol table copy, so a type
/// application on an imported or otherwise unresolved constructor (`(ExtRouter !e)`) still erases its effect
/// argument instead of leaking an undeclared target type parameter.
[[nodiscard]] AlVal xar_stbl_with_evset(auto stbl, auto evset) {
  if (al_is_null(evset)) {
    return stbl;
  } else {
    return al_put(al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return stbl; }), "__cur_evset", evset);
  }
}

/// Attach the enclosing declaration's value type-parameter set and `!e` effect-variable set to `stbl`.
[[nodiscard]] AlVal xar_stbl_with_hdr_params(auto stbl, auto tpset, auto tparams) {
  const auto [_vtps, evars] = xar_partition_tparams(tparams);
  const auto evset = al_if(al_is_null(evars), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(evars, AlMap{}); });
  return xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset);
}

/// Resolve the enclosing function's effect-variable set from the symbol table's scoped slot.
[[nodiscard]] AlVal xar_cur_evset(auto stbl) {
  if (al_is_null(stbl)) {
    return nullptr;
  } else {
    return al_get(stbl, "__cur_evset");
  }
}

/// Resolve the active generic type-parameter set from an explicit argument or the symbol table's scoped slot.
[[nodiscard]] AlVal xar_eff_tpset(auto tpset, auto stbl) {
  if (!al_is_null(tpset)) {
    return tpset;
  } else if (al_is_null(stbl)) {
    return nullptr;
  } else {
    return al_get(stbl, "__cur_tpset");
  }
}

/// Mark a symbol-table copy so Rust `(fn ...)` types inside aliases, structs, ADTs, containers, or nested fn types emit `Box<dyn Fn(...) -> R>`.
[[nodiscard]] AlVal xar_stbl_rust_dyn(auto stbl, auto lang) {
  if (al_equal(lang, "rust")) {
    return al_put(al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return stbl; }), "__rust_dyn_fn", true);
  } else {
    return stbl;
  }
}

/// Find the first unused numeric suffix (`Base2`, `Base3`, ...) for disambiguating colliding generic type parameters.
[[nodiscard]] std::string xar_tparam_fresh(std::string base, int64_t k, XarStrset taken) {
  const auto cand = al_cat(base, al_str(k));
  if (al_has(taken, cand)) {
    return xar_tparam_fresh(base, al_fx_add(k, int64_t{1}), taken);
  } else {
    return cand;
  }
}

/// Disambiguate generic type parameters per declaration into distinct PascalCase identifiers and a `raw-low -> rendered` lookup map.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_disambig_tparams_loop(auto tps, auto kw, auto is_go, auto taken, auto acc_vs, auto tpmap) {
  if (al_is_null(tps)) {
    return std::make_tuple(al_reverse(acc_vs), tpmap);
  } else {
    const auto tp = al_head(tps);
    const auto base = al_if(al_truthy(is_go), [&]() { return xar_go_pascal_ident(tp, kw); }, [&]() { return xar_pascal_ident(tp, kw); });
    const auto chosen = al_if(al_has(taken, base), [&]() { return xar_tparam_fresh(base, int64_t{2}, al_narrow<XarStrset>(taken)); }, [&]() { return base; });
    const auto ntaken = al_put(taken, chosen, true);
    const auto ntpmap = al_if(al_has(tpmap, tp), [&]() { return tpmap; }, [&]() { return al_put(tpmap, tp, chosen); });
    return xar_disambig_tparams_loop(
      al_tail(tps),
      kw,
      is_go,
      ntaken,
      al_cons(chosen, acc_vs),
      ntpmap
    );
  }
}

/// Return true if a lowercased generic header parameter is a `!`-prefixed effect variable (e.g. `!e`).
[[nodiscard]] bool xar_eff_var_str_p(std::string s) {
  return ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33}));
}

/// Tail-recursively partition generic header parameters into value type parameters and `!`-prefixed effect variables.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_partition_tparams_loop(auto tps, auto acc_t, auto acc_e) {
  if (al_is_null(tps)) {
    return std::make_tuple(al_reverse(acc_t), al_reverse(acc_e));
  } else {
    const auto tp = al_head(tps);
    if (xar_eff_var_str_p(tp)) {
      return xar_partition_tparams_loop(al_tail(tps), acc_t, al_cons(tp, acc_e));
    } else {
      return xar_partition_tparams_loop(al_tail(tps), al_cons(tp, acc_t), acc_e);
    }
  }
}

/// Split a generic header parameter list into `(values value-tparams effect-vars)` preserving declaration order.
[[nodiscard]] AlVal xar_partition_tparams(auto tps) {
  return xar_partition_tparams_loop(tps, nullptr, nullptr);
}

/// Value (non-effect) parameters of a declared type header, the arity a target type application carries.
[[nodiscard]] AlVal xar_value_tparams(auto tps) {
  const auto [vtps, _evs] = xar_partition_tparams(tps);
  return vtps;
}

/// Recognize a `(trait (Ord a) (m (params) -> R) ...)` declaration, the Wave-T9C trait form whose
/// header names the trait and its single implementing type variable.
[[nodiscard]] bool xar_trait_form_p(auto f) {
  return (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_equal(al_str(al_head(f)), "trait") &&
    (xar_proper_list_len(f) >= int64_t{2}) &&
    (al_is_sym(al_head(al_tail(f))) ||
      (al_is_pair(al_head(al_tail(f))) &&
        al_truthy(xar_proper_list_p(al_head(al_tail(f)))) &&
        al_is_sym(al_head(al_head(al_tail(f)))))));
}

/// Split a trait header into `(values raw-name tyvar-low)`, where the type variable is `""` for the
/// bare `(trait Name ...)` spelling.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_trait_hdr(auto f) {
  const auto h = al_head(al_tail(f));
  if (al_is_sym(h)) {
    return std::make_tuple(al_str(h), "");
  } else {
    return std::make_tuple(al_str(al_head(h)), al_if(al_is_pair(al_tail(h)), [&]() { return al_string_downcase(al_str(al_head(al_tail(h)))); }, [&]() { return ""; }));
  }
}

/// Recognize a Wave-T11 default method `(def m (params) [-> R] body...)` inside a trait body (also
/// spelled `def-`, `defun` or `defun-local`), the shape whose body every impl omitting `m` reaches;
/// a header with no body after its `-> R` marker is a declaration, not a default.
[[nodiscard]] bool xar_trait_default_def_p(auto d) {
  return (al_is_pair(d) &&
    al_is_sym(al_head(d)) &&
    (al_truthy(xar_str_eq2(al_str(al_head(d)), "def", "def-")) ||
      al_truthy(xar_str_eq2(al_str(al_head(d)), "defun", "defun-local"))) &&
    al_truthy(xar_proper_list_p(d)) &&
    (xar_proper_list_len(d) >= int64_t{4}) &&
    al_is_sym(al_head(al_tail(d))) &&
    al_truthy(xar_proper_list_p(al_head(al_tail(al_tail(d))))) &&
    al_truthy([&]() -> AlVal {
      const auto rest = al_tail(al_tail(al_tail(d)));
      if (al_is_sym(al_head(rest)) && al_truthy(xar_str_eq2(al_str(al_head(rest)), "->", "|->|"))) {
        return (xar_proper_list_len(rest) >= int64_t{3});
      } else {
        return true;
      }
    }()));
}

/// Recognize a bodyless `(def m (params) -> R)` inside a trait: a required method declaration spelled
/// with a definition head, never a default.
[[nodiscard]] bool xar_trait_bodyless_def_p(auto d) {
  return (al_is_pair(d) &&
    al_is_sym(al_head(d)) &&
    (al_truthy(xar_str_eq2(al_str(al_head(d)), "def", "def-")) ||
      al_truthy(xar_str_eq2(al_str(al_head(d)), "defun", "defun-local"))) &&
    al_truthy(xar_proper_list_p(d)) &&
    (xar_proper_list_len(d) >= int64_t{3}) &&
    al_is_sym(al_head(al_tail(d))) &&
    al_truthy(xar_proper_list_p(al_head(al_tail(al_tail(d))))) &&
    (!xar_trait_default_def_p(d)));
}

/// Recognize the `:super` keyword that introduces a trait's supertrait header or header list.
// local
[[nodiscard]] bool xar_super_kw_p(auto x) {
  return (al_is_sym(x) && al_equal(al_string_downcase(al_str(x)), ":super"));
}

/// Recognize a renderer-internal `(:alien-... ...)` marker entry, which is never a trait method.
[[nodiscard]] bool xar_t11_marker_p(auto d) {
  return (al_is_pair(d) &&
    al_is_sym(al_head(d)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_str(al_head(d));
      return ((al_len(s) > int64_t{7}) && al_equal(al_sub(s, int64_t{0}, int64_t{7}), ":alien-"));
    }()));
}

/// Declaration-shaped view `(m (params) -> R)` of a default method, so signature consumers treat
/// defaulted and required methods alike.
[[nodiscard]] AlVal xar_default_as_decl(auto d) {
  const auto rest = al_tail(al_tail(al_tail(d)));
  if (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    al_truthy(xar_str_eq2(al_str(al_head(rest)), "->", "|->|")) &&
    al_is_pair(al_tail(rest))) {
    return al_list(
      al_head(al_tail(d)),
      al_head(al_tail(al_tail(d))),
      al_head(rest),
      al_head(al_tail(rest))
    );
  } else {
    return al_list(al_head(al_tail(d)), al_head(al_tail(al_tail(d))));
  }
}

/// Walk a trait body collecting method headers: skip `:super` and its operand and internal markers,
/// turn default definitions into declaration headers, and drop malformed entries.
// local
[[nodiscard]] AlVal xar_trait_items_loop(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else if (xar_super_kw_p(al_head(xs))) {
    return xar_trait_items_loop(
      al_if(al_is_pair(al_tail(xs)), [&]() { return al_tail(al_tail(xs)); }, [&]() { return nullptr; }),
      acc
    );
  } else if (xar_trait_default_def_p(al_head(xs))) {
    return xar_trait_items_loop(al_tail(xs), al_cons(xar_default_as_decl(al_head(xs)), acc));
  } else if (xar_t11_marker_p(al_head(xs)) || al_truthy(xar_t15_assoc_p(al_head(xs)))) {
    return xar_trait_items_loop(al_tail(xs), acc);
  } else if (xar_trait_bodyless_def_p(al_head(xs))) {
    return xar_trait_items_loop(al_tail(xs), al_cons(xar_default_as_decl(al_head(xs)), acc));
  } else {
    const auto d = al_head(xs);
    return xar_trait_items_loop(
      al_tail(xs),
      [&]() -> AlVal {
        if (al_is_pair(d) &&
          al_is_sym(al_head(d)) &&
          al_truthy(xar_proper_list_p(d)) &&
          (xar_proper_list_len(d) >= int64_t{2}) &&
          (!(al_truthy(xar_str_eq2(al_str(al_head(d)), "def", "def-")))) &&
          (!(al_truthy(xar_str_eq2(al_str(al_head(d)), "defun", "defun-local"))))) {
          return al_cons(d, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Method declaration headers of a trait (required and defaulted alike), in source order.
[[nodiscard]] AlVal xar_trait_methods(auto f) {
  return xar_trait_items_loop(al_tail(al_tail(f)), nullptr);
}

/// Default method definitions of a trait (`(def m ...)` entries with real bodies), in source order.
[[nodiscard]] AlVal xar_trait_defaults(auto f) {
  return xar_filter(
    al_tail(al_tail(f)),
    [=](auto d) -> AlVal {
      return xar_trait_default_def_p(d);
    }
  );
}

/// Lowercased names of a trait's default methods.
[[nodiscard]] AlVal xar_trait_default_lows(auto f) {
  return xar_map_list(
    xar_trait_defaults(f),
    [=](auto d) -> AlVal {
      return al_string_downcase(al_str(al_head(al_tail(d))));
    }
  );
}

/// Find the operand following `:super` in a trait body, or `nil` when the trait has no supertraits.
// local
[[nodiscard]] AlVal xar_trait_super_arg(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (xar_super_kw_p(al_head(xs)) && al_is_pair(al_tail(xs))) {
    return al_head(al_tail(xs));
  } else {
    return xar_trait_super_arg(al_tail(xs));
  }
}

/// Supertrait headers of a trait: `:super (Eq a)` yields one header and `:super ((Eq a) (Show a))`
/// a list of them; anything else yields none.
[[nodiscard]] AlVal xar_trait_supers(auto f) {
  const auto x = xar_trait_super_arg(al_tail(al_tail(f)));
  if (al_is_pair(x) && al_is_sym(al_head(x))) {
    return al_list(x);
  } else if (al_is_pair(x) &&
    al_truthy(xar_proper_list_p(x)) &&
    al_truthy(xar_all_p(
      x,
      [=](auto h) -> AlVal {
        return (al_is_pair(h) && al_is_sym(al_head(h)));
      }
    ))) {
    return x;
  } else {
    return nullptr;
  }
}

/// Raw supertrait names of a trait (`Eq`, `Show`), the spellings bounds and extends clauses use.
[[nodiscard]] AlVal xar_trait_super_raws(auto f) {
  return xar_map_list(
    xar_trait_supers(f),
    [=](auto h) -> AlVal {
      return al_str(al_head(h));
    }
  );
}

/// Transitive supertrait closure of a trait, breadth first and deduplicated, resolving each
/// supertrait through `lookup` (a `tlow -> trait-form` function); a cycle cannot loop.
[[nodiscard]] AlVal xar_trait_super_closure(auto f, auto lookup) {
  return xar_super_closure_loop(xar_trait_super_raws(f), lookup, AlMap{}, nullptr);
}

/// Worklist step of `xar-trait-super-closure`.
// local
[[nodiscard]] AlVal xar_super_closure_loop(auto todo, auto lookup, auto seen, auto acc) {
  if (al_is_null(todo)) {
    return al_reverse(acc);
  } else if (al_has(seen, al_string_downcase(al_head(todo)))) {
    return xar_super_closure_loop(al_tail(todo), lookup, seen, acc);
  } else {
    const auto r = al_head(todo);
    const auto tf = lookup(al_string_downcase(r));
    const auto more = al_if(al_is_null(tf), [&]() { return nullptr; }, [&]() { return xar_trait_super_raws(tf); });
    return xar_super_closure_loop(
      xar_append_fast(al_tail(todo), more),
      lookup,
      al_put(seen, al_string_downcase(r), true),
      al_cons(r, acc)
    );
  }
}

/// Drop the `&rest` marker from a parameter list, keeping the typed tail parameter itself, so trait
/// signatures and generated forwarders never declare a phantom parameter for the marker.
[[nodiscard]] AlVal xar_strip_rest_marker(auto params, auto acc) {
  if (!al_is_pair(params)) {
    return al_reverse(acc);
  } else if (al_is_sym(al_head(params)) &&
    al_equal(al_string_downcase(al_str(al_head(params))), "&rest")) {
    return xar_strip_rest_marker(al_tail(params), acc);
  } else {
    return xar_strip_rest_marker(al_tail(params), al_cons(al_head(params), acc));
  }
}

/// Split a trait method header into `(values raw-name params has-ret ret-expr)`, reading the `-> R`
/// marker the declaration shares with `def`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xar_trait_method_parts(auto d) {
  const auto raw = al_str(al_head(d));
  const auto params = xar_strip_rest_marker(al_head(al_tail(d)), nullptr);
  const auto rest = al_tail(al_tail(d));
  const auto has_ret = al_and(
    al_is_pair(rest),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(rest)),
        [&]() -> AlVal {
          return al_and(
            xar_str_eq2(al_str(al_head(rest)), "->", "|->|"),
            [&]() -> AlVal {
              return al_is_pair(al_tail(rest));
            }
          );
        }
      );
    }
  );
  return std::make_tuple(raw, params, has_ret, al_if(al_truthy(has_ret), [&]() { return al_head(al_tail(rest)); }, [&]() { return nullptr; }));
}

/// Recognize an `(impl (Ord i64) (def m ...) ...)` declaration (Wave-T9C) or its parameterized
/// Wave-T11 form `(impl ((a Ord)) (Ord (list a)) ...)` binding one trait to a generic type.
[[nodiscard]] bool xar_impl_form_p(auto f) {
  return (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_equal(al_str(al_head(f)), "impl") &&
    (xar_proper_list_len(f) >= int64_t{2}) &&
    al_is_pair(al_head(al_tail(f))) &&
    al_truthy(xar_proper_list_p(al_head(al_tail(f)))) &&
    al_truthy(al_if(al_truthy(xar_t15_param_impl_p(f)), [&]() { return (xar_impl_cons_shape_p(al_head(al_tail(f))) && al_is_pair(al_tail(al_nth(int64_t{2}, f)))); }, [&]() { return (al_is_sym(al_head(al_head(al_tail(f)))) && al_is_pair(al_tail(al_head(al_tail(f))))); })));
}

/// Recognize the Wave-T11 constraint list `((a Ord) (b))` or Wave-T18B `(s !e :where ...)` that opens a parameterized impl.
[[nodiscard]] bool xar_impl_cons_shape_p(auto x) {
  return al_truthy(xar_t18b_impl_cons_shape_p(x));
}

/// True for a parameterized impl `(impl ((a Ord)) (Ord (list a)) ...)`.
[[nodiscard]] bool xar_impl_param_p(auto f) {
  return al_truthy(xar_t15_param_impl_p(f));
}

/// Header `(Trait Type)` of an impl, skipping the constraint list of a parameterized impl.
// local
[[nodiscard]] AlVal xar_impl_hdr_form(auto f) {
  if (xar_impl_param_p(f)) {
    return al_head(al_tail(al_tail(f)));
  } else {
    return al_head(al_tail(f));
  }
}

/// Constraint list `((a Ord) ...)` of a parameterized impl, or `nil` for a concrete one.
[[nodiscard]] AlVal xar_impl_cons(auto f) {
  return xar_t18b_impl_params(f);
}

/// Split an impl header into `(values trait-raw type-expr)`.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_impl_hdr(auto f) {
  const auto h = xar_impl_hdr_form(f);
  return std::make_tuple(al_str(al_head(h)), al_head(al_tail(h)));
}

/// Member `def` forms of an impl, ignoring anything that is not a well-formed definition.
[[nodiscard]] AlVal xar_impl_members(auto f) {
  return xar_filter(
    al_if(xar_impl_param_p(f), [&]() { return al_tail(al_tail(al_tail(f))); }, [&]() { return al_tail(al_tail(f)); }),
    [=](auto d) -> AlVal {
      return al_and(
        al_is_pair(d),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(al_head(d)),
            [&]() -> AlVal {
              return al_and(
                al_or(
                  xar_str_eq2(al_str(al_head(d)), "def", "def-"),
                  [&]() -> AlVal {
                    return xar_str_eq2(al_str(al_head(d)), "defun", "defun-local");
                  }
                ),
                [&]() -> AlVal {
                  return al_and(
                    (xar_proper_list_len(d) >= int64_t{3}),
                    [&]() -> AlVal {
                      return xar_fn_hdr_p(al_head(al_tail(d)));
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

/// Flatten a type expression into a lowercase dashed label resolved in `env`/`stbl`, qualifying
/// any inline-module type with its owning module (`Pt` inside `module m` -> `"m-pt"`, `geo/Color`
/// -> `"geo-color"`) so impl-record labels never collide across modules defining same-named types.
[[nodiscard]] std::string xar_ty_expr_label_in(auto ty, auto env, auto stbl) {
  if (al_is_sym(ty)) {
    const auto raw = al_str(ty);
    if (al_is_null(env) || al_is_null(stbl)) {
      return al_string_downcase(raw);
    } else {
      const auto [tmod, mem] = xar_resolve_mod_sym(raw, true, env, stbl);
      if (al_is_null(tmod)) {
        return al_string_downcase(raw);
      } else {
        return al_cat(xar_slash_to_dash(tmod), "-", al_string_downcase(mem));
      }
    }
  } else if (al_is_null(ty)) {
    return "nil";
  } else if (al_is_pair(ty)) {
    return al_string_join(xar_map_list(
      ty,
      [=](auto x) -> AlVal {
        return xar_ty_expr_label_in(x, env, stbl);
      }
    ), "-");
  } else {
    return al_string_downcase(al_str(ty));
  }
}

/// Flatten a type expression into a lowercase dashed label (`i64`, `point`, `list-i64`) used to build
/// per-impl function and type names that stay injective across impls of one trait.
[[nodiscard]] std::string xar_ty_expr_label(auto ty) {
  if (al_is_sym(ty)) {
    return al_string_downcase(al_str(ty));
  } else if (al_is_null(ty)) {
    return "nil";
  } else if (al_is_pair(ty)) {
    return al_string_join(xar_map_list(
      ty,
      [=](auto x) -> AlVal {
        return xar_ty_expr_label(x);
      }
    ), "-");
  } else {
    return al_string_downcase(al_str(ty));
  }
}

/// Map a label's bytes to identifier-safe characters, turning separators into `_` so impl labels are
/// legal names in every target.
[[nodiscard]] std::string xar_label_ident_loop(std::string s, int64_t i, int64_t n, XarStrlist acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto c = al_at(s, i);
    return xar_label_ident_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons([&]() -> AlVal {
        if (((c >= int64_t{48}) && (c <= int64_t{57})) ||
          ((c >= int64_t{65}) && (c <= int64_t{90})) ||
          ((c >= int64_t{97}) && (c <= int64_t{122}))) {
          return al_sub(s, i, al_fx_add(i, int64_t{1}));
        } else {
          return "_";
        }
      }(), acc)
    );
  }
}

/// Identifier-safe spelling of a label built from a type expression.
[[nodiscard]] std::string xar_label_ident(std::string s) {
  return xar_label_ident_loop(s, int64_t{0}, al_len(s), nullptr);
}

/// Module prefix of a canonical slash-qualified key (`"m/ord"` -> `"m"`), or `nil` for a bare key.
[[nodiscard]] AlVal xar_key_mod(std::string k) {
  const auto n = al_len(k);
  const auto sl = xar_last_slash_loop(k, int64_t{0}, n, int64_t{-1});
  if ((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < n)) {
    return al_sub(k, int64_t{0}, sl);
  } else {
    return nullptr;
  }
}

/// Unqualified base segment of a canonical key (`"m/ord"` -> `"ord"`, `"ord"` -> `"ord"`).
[[nodiscard]] std::string xar_key_base(std::string k) {
  const auto n = al_len(k);
  const auto sl = xar_last_slash_loop(k, int64_t{0}, n, int64_t{-1});
  if ((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < n)) {
    return al_sub(k, al_fx_add(sl, int64_t{1}), n);
  } else {
    return k;
  }
}

/// Replace `/` bytes with `-` in a canonical trait key so cross-module impl helper names stay bare identifiers.
[[nodiscard]] std::string xar_slash_to_dash_loop(std::string s, int64_t i, int64_t n, XarStrlist acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_slash_to_dash_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_if((al_at(s, i) == int64_t{47}), [&]() { return "-"; }, [&]() { return al_sub(s, i, al_fx_add(i, int64_t{1})); }), acc)
    );
  }
}

/// Dash-separated spelling of a canonical trait key (`"m/ord"` -> `"m-ord"`).
[[nodiscard]] std::string xar_slash_to_dash(std::string s) {
  return xar_slash_to_dash_loop(s, int64_t{0}, al_len(s), nullptr);
}

/// Dashed base name of one impl (`ord-i64` in its declaring module, `m-ord-box` for cross-module impls),
/// the stem every target derives its impl function names from.
[[nodiscard]] std::string xar_impl_base_raw_in(std::string tkey, auto impl_mod, auto ty) {
  const auto tmod = xar_key_mod(tkey);
  const auto tbase = xar_key_base(tkey);
  const auto tstem = al_if((al_is_null(tmod) || al_equal(tmod, impl_mod)), [&]() { return tbase; }, [&]() { return xar_slash_to_dash(tkey); });
  return al_cat(tstem, "-", xar_ty_expr_label(ty));
}

/// Dashed base name of one impl without module context (`ord-i64`).
[[nodiscard]] std::string xar_impl_base_raw(auto trait_raw, auto ty) {
  return al_cat(al_string_downcase(trait_raw), "-", xar_ty_expr_label(ty));
}

/// Rewrite one impl member into a uniquely named top-level `def` (`cmp` -> `ord-i64-cmp`) so the
/// ordinary function renderers emit its body and targets without overloading keep distinct names.
/// A parameterized impl's constraints become the member's constrained generic header.
[[nodiscard]] AlVal xar_impl_member_rename(auto base, auto d, auto cs) {
  const auto hdr = al_head(al_tail(d));
  const auto mraw = al_if(al_is_sym(hdr), [&]() { return al_str(hdr); }, [&]() { return al_str(al_head(hdr)); });
  const auto nsym = al_sym(al_cat(base, "-", al_string_downcase(mraw)));
  const auto own = al_if(al_is_sym(hdr), [&]() { return nullptr; }, [&]() { return al_tail(hdr); });
  const auto tps = xar_append_fast(cs, own);
  const auto nhdr = al_if(al_is_null(tps), [&]() { return nsym; }, [&]() { return al_cons(nsym, tps); });
  return al_cons(al_head(d), al_cons(nhdr, al_tail(al_tail(d))));
}

/// Give an impl member the impl's constrained generic header while keeping its source name, the shape
/// overloading targets (C++20) and Rust impl items render a parameterized impl member from.
[[nodiscard]] AlVal xar_impl_member_generic(auto d, auto cs) {
  if (al_is_null(cs)) {
    return d;
  } else {
    const auto hdr = al_head(al_tail(d));
    const auto own = al_if(al_is_sym(hdr), [&]() { return nullptr; }, [&]() { return al_tail(hdr); });
    const auto nm = al_if(al_is_sym(hdr), [&]() { return hdr; }, [&]() { return al_head(hdr); });
    return al_cons(al_head(d), al_cons(al_cons(nm, xar_append_fast(cs, own)), al_tail(al_tail(d))));
  }
}

/// Method name of an impl member as written in the source.
[[nodiscard]] std::string xar_impl_member_name(auto d) {
  const auto hdr = al_head(al_tail(d));
  if (al_is_sym(hdr)) {
    return al_str(hdr);
  } else {
    return al_str(al_head(hdr));
  }
}

/// All renamed member definitions of an impl using canonical trait key `tkey` and enclosing module `impl-mod`.
[[nodiscard]] AlVal xar_impl_renamed_members_in(auto f, std::string tkey, auto impl_mod) {
  const auto [_traw, ty] = xar_impl_hdr(f);
  const auto base = xar_impl_base_raw_in(tkey, impl_mod, ty);
  const auto cs = xar_impl_cons(f);
  return xar_map_list(
    xar_impl_members(f),
    [=](auto d) -> AlVal {
      return xar_impl_member_rename(base, d, cs);
    }
  );
}

/// All renamed member definitions of an impl without module context.
[[nodiscard]] AlVal xar_impl_renamed_members(auto f) {
  const auto [traw, ty] = xar_impl_hdr(f);
  const auto base = xar_impl_base_raw(traw, ty);
  return xar_map_list(
    xar_impl_members(f),
    [=](auto d) -> AlVal {
      return xar_impl_member_rename(base, d, xar_impl_cons(f));
    }
  );
}

/// Parameter symbols of a definition's parameter list, the argument names a synthesized forwarder
/// passes straight through.
[[nodiscard]] AlVal xar_param_syms(auto params, auto acc) {
  if (!al_is_pair(params)) {
    return al_reverse(acc);
  } else {
    const auto [psym, _ht, _ty] = xar_split_typed_item(al_head(params));
    return xar_param_syms(al_tail(params), al_cons(psym, acc));
  }
}

/// Build the synthesized `(def cmp (params) -> R (ord-i64-cmp x y))` forwarder for one trait method
/// with a single impl record, qualifying the callee with the impl's module when it differs from the trait's module.
[[nodiscard]] AlVal xar_make_forwarder_def_in(std::string mlow, std::string tkey, auto rec) {
  const auto impl = xar_impl_rec_form(rec);
  const auto imod = xar_impl_rec_mod(rec);
  const auto tmod = xar_key_mod(tkey);
  const auto [_traw, ty] = xar_impl_hdr(impl);
  const auto d = al_head(xar_filter(
    xar_impl_members(impl),
    [=](auto m) -> AlVal {
      return al_equal(al_string_downcase(xar_impl_member_name(m)), mlow);
    }
  ));
  const auto fn_base = al_cat(xar_impl_base_raw_in(tkey, imod, ty), "-", mlow);
  const auto fn = al_sym(al_if(((!al_is_null(imod)) && (!(al_equal(imod, tmod)))), [&]() { return al_cat(imod, "/", fn_base); }, [&]() { return fn_base; }));
  const auto [params, has_ret, ret] = xar_def_sig_parts(d);
  const auto call = al_cons(fn, xar_param_syms(params, nullptr));
  if (al_truthy(has_ret)) {
    return al_list(al_sym("def"), al_sym(mlow), params, al_sym("->"), ret, call);
  } else {
    return al_list(al_sym("def"), al_sym(mlow), params, call);
  }
}

/// Build a synthesized forwarder definition for a bare impl form without module context.
[[nodiscard]] AlVal xar_make_forwarder_def(std::string mlow, auto impl) {
  return xar_make_forwarder_def_in(
    mlow,
    [&]() -> AlVal {
      const auto [traw, _ty] = xar_impl_hdr(impl);
      return al_string_downcase(traw);
    }(),
    std::vector<AlVal>{impl, nullptr, AlMap{}, AlMap{}}
  );
}

/// Collect one synthesized forwarder per trait method that exactly one impl provides and that the
/// trait owns in its module.
[[nodiscard]] AlVal xar_trait_fwd_defs_loop(auto mlows, auto tkey, auto recs, auto stbl, auto acc) {
  if (al_is_null(mlows)) {
    return al_reverse(acc);
  } else {
    const auto mlow = al_head(mlows);
    const auto defs = xar_filter(
      recs,
      [=](auto r) -> AlVal {
        return xar_impl_has_member_p(xar_impl_rec_form(r), mlow);
      }
    );
    return xar_trait_fwd_defs_loop(
      al_tail(mlows),
      tkey,
      recs,
      stbl,
      [&]() -> AlVal {
        if (al_is_null(defs) ||
          (!al_is_null(al_tail(defs))) ||
          (!(al_truthy(xar_trait_owns_method_p(tkey, mlow, stbl))))) {
          return acc;
        } else {
          return al_cons(xar_make_forwarder_def_in(mlow, al_narrow<std::string>(tkey), al_head(defs)), acc);
        }
      }()
    );
  }
}

/// Synthesized monomorphic forwarder definitions of a trait.
[[nodiscard]] AlVal xar_trait_forwarder_defs(std::string tkey, auto stbl) {
  const auto tf = xar_trait_form_of(tkey, stbl);
  const auto recs = xar_trait_impl_recs(tkey, stbl);
  return xar_trait_fwd_defs_loop(
    xar_trait_method_lows(tf, xar_trait_impls(tkey, stbl)),
    tkey,
    recs,
    stbl,
    nullptr
  );
}

/// Collect one synthesized definition per trait method that several impls provide, so the name and
/// arity of a dispatching forwarder are registered even where its clauses are emitted by hand.
[[nodiscard]] AlVal xar_trait_disp_defs_loop(auto mlows, auto tkey, auto recs, auto stbl, auto acc) {
  if (al_is_null(mlows)) {
    return al_reverse(acc);
  } else {
    const auto mlow = al_head(mlows);
    const auto defs = xar_filter(
      recs,
      [=](auto r) -> AlVal {
        return xar_impl_has_member_p(xar_impl_rec_form(r), mlow);
      }
    );
    return xar_trait_disp_defs_loop(
      al_tail(mlows),
      tkey,
      recs,
      stbl,
      [&]() -> AlVal {
        if (al_is_null(defs) ||
          al_is_null(al_tail(defs)) ||
          (!(al_truthy(xar_trait_owns_method_p(tkey, mlow, stbl))))) {
          return acc;
        } else {
          return al_cons(xar_make_forwarder_def_in(mlow, al_narrow<std::string>(tkey), al_head(defs)), acc);
        }
      }()
    );
  }
}

/// Synthesized definitions standing in for a trait's multi-impl dispatchers.
[[nodiscard]] AlVal xar_trait_dispatch_defs(std::string tkey, auto stbl) {
  const auto tf = xar_trait_form_of(tkey, stbl);
  const auto recs = xar_trait_impl_recs(tkey, stbl);
  return xar_trait_disp_defs_loop(
    xar_trait_method_lows(tf, xar_trait_impls(tkey, stbl)),
    tkey,
    recs,
    stbl,
    nullptr
  );
}

/// Return `(values impl-member-defs forwarder-defs)` for an impl resolved under canonical trait key `tkey`
/// and enclosing module `impl-mod`, so callers register impl helpers in `impl-mod` and forwarders in `tmod`.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_impl_expansion_parts_in(auto f, std::string tkey, auto impl_mod, auto stbl) {
  const auto mems = xar_impl_renamed_members_in(f, tkey, impl_mod);
  const auto recs = xar_trait_impl_recs(tkey, stbl);
  const auto fwds = [&]() -> AlVal {
    if ((!(al_truthy(xar_t15_impl_p(f, nullptr, stbl)))) &&
      al_truthy(xar_impl_is_last_rec_p(f, impl_mod, recs))) {
      return xar_append_fast(
        xar_trait_forwarder_defs(tkey, stbl),
        xar_trait_dispatch_defs(tkey, stbl)
      );
    } else {
      return nullptr;
    }
  }();
  return std::make_tuple(mems, fwds);
}

/// Definitions one impl contributes to a target without module context.
[[nodiscard]] AlVal xar_impl_expansion_defs(auto f, auto stbl) {
  const auto [traw, _ty] = xar_impl_hdr(f);
  const auto [mems, fwds] = xar_impl_expansion_parts_in(f, al_string_downcase(traw), nullptr, stbl);
  return xar_append_fast(mems, fwds);
}

/// Replace every `impl` block by its canonical per-impl member definitions in `mod-ctx`/`stbl`,
/// tracking `(import ...)` forms in source order so aliased or unqualified trait impls resolve cleanly.
[[nodiscard]] AlVal xar_expand_impl_forms_ctx(auto forms, auto mod_ctx, auto stbl, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_str(al_head(f)), "import") &&
      (!al_is_null(stbl))) {
      return xar_expand_impl_forms_ctx(
        al_tail(forms),
        xar_mod_ctx_apply_import(mod_ctx, f, stbl),
        stbl,
        al_cons(f, acc)
      );
    } else if (xar_impl_form_p(f)) {
      const auto [traw, _ty] = xar_impl_hdr(f);
      const auto cm = al_if(al_is_null(mod_ctx), [&]() { return nullptr; }, [&]() { return al_get(mod_ctx, "__curmod"); });
      const auto tkey = al_if(al_is_null(stbl), [&]() { return al_string_downcase(traw); }, [&]() { return xar_resolve_trait_key_ctx(traw, mod_ctx, stbl); });
      return xar_expand_impl_forms_ctx(
        al_tail(forms),
        mod_ctx,
        stbl,
        xar_rev_append(xar_impl_renamed_members_in(f, tkey, cm), acc)
      );
    } else {
      return xar_expand_impl_forms_ctx(al_tail(forms), mod_ctx, stbl, al_cons(f, acc));
    }
  }
}

/// Replace every `impl` block by its canonical per-impl member definitions in scope `env`/`stbl` for name collection.
[[nodiscard]] AlVal xar_expand_impl_forms_in(auto forms, auto env, auto stbl, auto acc) {
  const auto mctx = al_if(al_is_null(env), [&]() { return xar_mod_ctx_empty(nullptr); }, [&]() { return xar_env_to_mod_ctx(env); });
  return xar_expand_impl_forms_ctx(forms, mctx, stbl, acc);
}

/// Replace every `impl` block by the per-impl definitions it expands to without module context.
[[nodiscard]] AlVal xar_expand_impl_forms(auto forms, auto acc) {
  return xar_expand_impl_forms_in(forms, nullptr, nullptr, acc);
}

/// Replace the trait's type variable by `ty` throughout a type expression, so a default method's
/// signature can be restated for one impl's concrete (or parameterized) type.
[[nodiscard]] AlVal xar_subst_tyvar(auto x, std::string tv, auto ty) {
  if (al_is_sym(x) && al_equal(al_string_downcase(al_str(x)), tv)) {
    return ty;
  } else if (al_is_pair(x)) {
    return al_cons(xar_subst_tyvar(al_head(x), tv, ty), xar_subst_tyvar(al_tail(x), tv, ty));
  } else {
    return x;
  }
}

/// Restate a parameter list with the trait's type variable replaced by `ty` in every annotation.
// local
[[nodiscard]] AlVal xar_subst_params(auto params, std::string tv, auto ty, auto acc) {
  if (!al_is_pair(params)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(params);
    return xar_subst_params(
      al_tail(params),
      tv,
      ty,
      al_cons(al_if((al_is_pair(p) && al_is_sym(al_head(p)) && al_is_pair(al_tail(p))), [&]() { return al_cons(al_head(p), xar_subst_tyvar(al_tail(p), tv, ty)); }, [&]() { return p; }), acc)
    );
  }
}

/// Normalized spelling of a name for cross-target collision checks: lowercase with `-` and `_`
/// removed, so `Ord_list_a`, `ord-list-a` and `OrdListA` all compare equal.
[[nodiscard]] std::string xar_name_norm(std::string s) {
  return xar_name_norm_loop(al_string_downcase(s), int64_t{0}, nullptr);
}

/// Byte loop of `xar-name-norm`.
// local
[[nodiscard]] std::string xar_name_norm_loop(std::string s, int64_t i, XarStrlist acc) {
  if (i >= al_len(s)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto c = al_at(s, i);
    return xar_name_norm_loop(
      s,
      al_fx_add(i, int64_t{1}),
      al_if(((c == int64_t{45}) || (c == int64_t{95})), [&]() { return acc; }, [&]() { return al_cons(al_sub(s, i, al_fx_add(i, int64_t{1})), acc); })
    );
  }
}

/// Add the normalized names a declaration introduces (definition, struct, type, ADT and variant,
/// trait, module members) to `acc`, the set synthesized names must never collide with.
// local
[[nodiscard]] AlVal xar_user_norms_loop(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    return xar_user_norms_loop(
      al_tail(forms),
      [&]() -> AlVal {
        if (!(al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f)))) {
          return acc;
        } else {
          const auto hn = al_str(al_head(f));
          const auto h = al_head(al_tail(f));
          if (al_equal(hn, "module")) {
            return xar_user_norms_loop(al_tail(al_tail(f)), acc);
          } else if (al_equal(hn, "data")) {
            return xar_user_norms_variants(
              al_tail(al_tail(f)),
              al_put(acc, xar_name_norm(al_str(al_if(al_is_pair(h), [&]() { return al_head(h); }, [&]() { return h; }))), true)
            );
          } else if (al_is_sym(h) || (al_is_pair(h) && al_is_sym(al_head(h)))) {
            return al_put(acc, xar_name_norm(al_str(al_if(al_is_pair(h), [&]() { return al_head(h); }, [&]() { return h; }))), true);
          } else if (al_is_sym(al_head(f)) && al_is_null(al_tail(f))) {
            return acc;
          } else {
            return acc;
          }
        }
      }()
    );
  }
}

/// Add the normalized name of every ADT variant (bare symbol or `(Variant fields...)`).
// local
[[nodiscard]] AlVal xar_user_norms_variants(auto vs, auto acc) {
  if (!al_is_pair(vs)) {
    return acc;
  } else if (al_is_sym(al_head(vs))) {
    return xar_user_norms_variants(
      al_tail(vs),
      al_put(acc, xar_name_norm(al_str(al_head(vs))), true)
    );
  } else if (al_is_pair(al_head(vs)) && al_is_sym(al_head(al_head(vs)))) {
    return xar_user_norms_variants(
      al_tail(vs),
      al_put(acc, xar_name_norm(al_str(al_head(al_head(vs)))), true)
    );
  } else {
    return xar_user_norms_variants(al_tail(vs), acc);
  }
}

/// Normalized names a program declares, including bare ADT variant symbols.
[[nodiscard]] AlVal xar_user_norms(auto forms) {
  return xar_user_norms_loop(forms, AlMap{});
}

/// First of `base`, `base2`, `base3`, ... whose normalized spelling is not in `taken`.
[[nodiscard]] std::string xar_fresh_name(std::string base, auto taken) {
  if (al_is_null(taken) || (!(al_has(taken, xar_name_norm(base))))) {
    return base;
  } else {
    return xar_fresh_name_loop(base, int64_t{2}, taken);
  }
}

/// Suffix search of `xar-fresh-name`.
// local
[[nodiscard]] std::string xar_fresh_name_loop(std::string base, int64_t k, auto taken) {
  const auto cand = al_cat(base, al_str(k));
  if (al_has(taken, xar_name_norm(cand))) {
    return xar_fresh_name_loop(base, al_fx_add(k, int64_t{1}), taken);
  } else {
    return cand;
  }
}

/// Name of the shared function holding a trait default's real body: the `(:alien-default-fn m name)`
/// marker the desugaring left in the trait, else the canonical `ord-default-le` spelling.
[[nodiscard]] AlVal xar_trait_default_fn_sym(auto tf, std::string mlow) {
  const auto hit = al_head(xar_filter(
    al_tail(al_tail(tf)),
    [=](auto x) -> AlVal {
      return (xar_t11_marker_p(x) &&
        al_equal(al_str(al_head(x)), ":alien-default-fn") &&
        al_is_pair(al_tail(x)) &&
        al_equal(al_string_downcase(al_str(al_head(al_tail(x)))), mlow));
    }
  ));
  if (al_is_pair(hit) && al_is_pair(al_tail(al_tail(hit)))) {
    return al_head(al_tail(al_tail(hit)));
  } else {
    const auto [traw, _tv] = xar_trait_hdr(tf);
    return al_sym(al_cat(al_string_downcase(traw), "-default-", mlow));
  }
}

/// Symbol the trait's own scope names a default's shared function by: the `(:alien-default-ref m sym)`
/// marker (module-qualified when the function lives beside impls in another module), else its name.
[[nodiscard]] AlVal xar_trait_default_ref(auto tf, std::string mlow) {
  const auto hit = al_head(xar_filter(
    al_tail(al_tail(tf)),
    [=](auto x) -> AlVal {
      return (xar_t11_marker_p(x) &&
        al_equal(al_str(al_head(x)), ":alien-default-ref") &&
        al_is_pair(al_tail(x)) &&
        al_equal(al_string_downcase(al_str(al_head(al_tail(x)))), mlow));
    }
  ));
  if (al_is_pair(hit) && al_is_pair(al_tail(al_tail(hit)))) {
    return al_head(al_tail(al_tail(hit)));
  } else {
    return xar_trait_default_fn_sym(tf, mlow);
  }
}

/// Reference to a shared default function homed in scope `home` from code in scope `from`: the bare
/// name within the same scope or towards the top level, else `module/name`.
// local
[[nodiscard]] AlVal xar_t11_scoped_ref(auto nm, std::string home, std::string from) {
  if (al_equal(home, from) || al_equal(home, "")) {
    return nm;
  } else {
    return al_sym(al_cat(al_sub(home, int64_t{1}, al_len(home)), "/", al_str(nm)));
  }
}

/// Pieces of a default method `(def m params [-> R] body...)` as `(values params has-ret ret body)`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xar_default_parts(auto d) {
  const auto params = al_head(al_tail(al_tail(d)));
  const auto rest = al_tail(al_tail(al_tail(d)));
  const auto has_ret = al_and(
    al_is_pair(rest),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(rest)),
        [&]() -> AlVal {
          return al_and(
            xar_str_eq2(al_str(al_head(rest)), "->", "|->|"),
            [&]() -> AlVal {
              return al_is_pair(al_tail(rest));
            }
          );
        }
      );
    }
  );
  return std::make_tuple(params, has_ret, al_if(al_truthy(has_ret), [&]() { return al_head(al_tail(rest)); }, [&]() { return nullptr; }), al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; }));
}

/// Constraint entry `(a Ord Eq Base ...)` naming the trait and its transitive supertraits, the bound a
/// Rust default body needs so every inherited method resolves through `Self::`.
[[nodiscard]] AlVal xar_trait_self_bound(auto f, auto tvsym, auto lookup) {
  return al_cons(tvsym, al_cons(al_head(al_head(al_tail(f))), xar_map_list(
    xar_trait_super_closure(f, lookup),
    [=](auto r) -> AlVal {
      return al_sym(r);
    }
  )));
}

/// True when a default method's signature mentions the trait's type variable (a parameter or the
/// return type), the case its shared function must be generic over.
// local
[[nodiscard]] bool xar_default_mentions_tyvar_p(auto params, auto has_ret, auto ret, std::string tyvar) {
  return ((!(al_equal(tyvar, ""))) &&
    ((!(al_equal(xar_subst_params(params, tyvar, al_sym("xar-no-tyvar"), nullptr), xar_strip_nonlist(params)))) ||
      (al_truthy(has_ret) &&
        (!(al_equal(xar_subst_tyvar(ret, tyvar, al_sym("xar-no-tyvar")), ret))))));
}

/// Normalize a parameter list to a proper list for comparisons (a dotted or atom tail is dropped).
// local
[[nodiscard]] AlVal xar_strip_nonlist(auto xs) {
  if (al_is_pair(xs)) {
    return al_cons(al_head(xs), xar_strip_nonlist(al_tail(xs)));
  } else {
    return nullptr;
  }
}

/// Shared module-private function carrying one default's real body: `(def- (ord-default-le (a Ord)) ...)`
/// (the trait bound implies its supertraits). Go leaves the parameter unconstrained because its trait
/// dictionaries live on impl structs, never on the type itself; a default whose signature never
/// mentions the type variable stays a plain function, since no call could infer it.
[[nodiscard]] AlVal xar_trait_default_fn_def(auto f, auto d, std::string lang) {
  const auto [_traw, tyvar] = xar_trait_hdr(f);
  const auto [params, has_ret, ret, body] = xar_default_parts(d);
  const auto nm = xar_trait_default_fn_sym(f, al_string_downcase(al_str(al_head(al_tail(d)))));
  const auto generic = xar_default_mentions_tyvar_p(params, has_ret, ret, tyvar);
  const auto tp = al_if(al_equal(lang, "go"), [&]() { return al_head(al_tail(al_head(al_tail(f)))); }, [&]() { return al_list(al_head(al_tail(al_head(al_tail(f)))), al_head(al_head(al_tail(f)))); });
  const auto hdr = al_if(al_truthy(generic), [&]() { return al_list(nm, tp); }, [&]() { return nm; });
  if (al_truthy(has_ret)) {
    return al_cons(al_sym("def-"), al_cons(hdr, al_cons(params, al_cons(al_sym("->"), al_cons(ret, body)))));
  } else {
    return al_cons(al_sym("def-"), al_cons(hdr, al_cons(params, body)));
  }
}

/// True for a default whose type variable appears in its return type but in no parameter: no call can
/// infer a shared generic function's type parameter, so each impl gets the body monomorphized instead.
[[nodiscard]] bool xar_default_mono_p(auto f, auto d) {
  const auto [_traw, tyvar] = xar_trait_hdr(f);
  const auto [params, has_ret, ret, _body] = xar_default_parts(d);
  return ((!(al_equal(tyvar, ""))) &&
    al_equal(xar_subst_params(params, tyvar, al_sym("xar-no-tyvar"), nullptr), xar_strip_nonlist(params)) &&
    al_truthy(has_ret) &&
    (!(al_equal(xar_subst_tyvar(ret, tyvar, al_sym("xar-no-tyvar")), ret))));
}

/// Per-impl stub for an omitted default method: the default's signature restated for the impl type,
/// forwarding to the shared default function (or, for a return-only type variable, carrying the
/// monomorphized body itself), so every target's impl machinery sees a full method set.
[[nodiscard]] AlVal xar_trait_default_stub(auto f, auto d, auto ty, std::string scope) {
  const auto [_traw, tyvar] = xar_trait_hdr(f);
  const auto [params, has_ret, ret, body] = xar_default_parts(d);
  const auto fn = xar_t11_scoped_ref(
    xar_trait_default_fn_sym(f, al_string_downcase(al_str(al_head(al_tail(d))))),
    xar_trait_default_home(f),
    scope
  );
  const auto ps = al_if(al_equal(tyvar, ""), [&]() { return params; }, [&]() { return xar_subst_params(params, tyvar, ty, nullptr); });
  const auto tail = al_if(xar_default_mono_p(f, d), [&]() { return body; }, [&]() { return al_list(al_cons(fn, xar_param_syms(xar_strip_rest_marker(params, nullptr), nullptr))); });
  if (al_truthy(has_ret)) {
    return al_cons(al_sym("def"), al_cons(al_head(al_tail(d)), al_cons(ps, al_cons(al_sym("->"), al_cons(al_if(al_equal(tyvar, ""), [&]() { return ret; }, [&]() { return xar_subst_tyvar(ret, tyvar, ty); }), tail)))));
  } else {
    return al_cons(al_sym("def"), al_cons(al_head(al_tail(d)), al_cons(ps, tail)));
  }
}

/// Lowercased names of the monomorphized (return-only type variable) defaults an impl inherits.
[[nodiscard]] AlVal xar_impl_mono_stub_lows(auto f) {
  const auto hit = al_head(xar_filter(
    al_tail(al_tail(f)),
    [=](auto x) -> AlVal {
      return (al_is_pair(x) &&
        al_is_sym(al_head(x)) &&
        al_equal(al_str(al_head(x)), ":alien-default-mono"));
    }
  ));
  if (al_is_null(hit)) {
    return nullptr;
  } else {
    return al_tail(hit);
  }
}

/// Marker an impl carries naming the default methods it inherits, so targets with native defaults
/// (Rust trait defaults, Go embedding) skip the stub and reach the trait's own default instead.
[[nodiscard]] AlVal xar_impl_default_stub_lows(auto f) {
  const auto hit = al_head(xar_filter(
    al_tail(al_tail(f)),
    [=](auto x) -> AlVal {
      return (al_is_pair(x) &&
        al_is_sym(al_head(x)) &&
        al_equal(al_str(al_head(x)), ":alien-default-stubs"));
    }
  ));
  if (al_is_null(hit)) {
    return nullptr;
  } else {
    return al_tail(hit);
  }
}

/// True when an impl member is a synthesized default stub rather than a user override.
[[nodiscard]] bool xar_impl_member_stub_p(auto f, auto d) {
  return xar_str_in_list_p(
    al_string_downcase(xar_impl_member_name(d)),
    xar_impl_default_stub_lows(f)
  );
}

/// True when a top-level form is a shared default function the desugaring synthesized (its name is
/// registered under `__synth_defs`), which annotations must never present as user source.
[[nodiscard]] bool xar_synth_def_p(auto f, auto stbl) {
  return (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_is_pair(al_tail(f)) &&
    (!al_is_null(stbl)) &&
    al_has(stbl, "__synth_defs") &&
    al_truthy([&]() -> AlVal {
      const auto h = al_head(al_tail(f));
      return al_has(al_get(stbl, "__synth_defs"), al_string_downcase(al_str(al_if(al_is_pair(h), [&]() { return al_head(h); }, [&]() { return h; }))));
    }()));
}

/// Lowercased shared default-function names a marked trait records.
[[nodiscard]] AlVal xar_trait_synth_names(auto tf) {
  return xar_map_list(
    xar_filter(
      al_tail(al_tail(tf)),
      [=](auto x) -> AlVal {
        return (xar_t11_marker_p(x) &&
          al_equal(al_str(al_head(x)), ":alien-default-fn") &&
          al_is_pair(al_tail(al_tail(x))));
      }
    ),
    [=](auto x) -> AlVal {
      return al_string_downcase(al_str(al_head(al_tail(al_tail(x)))));
    }
  );
}

/// Canonical Wave-T11 key of a trait declared in `scope`: the scope path and the lowercased trait
/// name (`Ord` at the top level is `"/ord"`, `Ord` inside `ma` is `"/ma/ord"`), so two modules
/// declaring same-name traits never share one table entry, home scope or default-function name.
// local
[[nodiscard]] std::string xar_t11_decl_key(std::string raw, std::string scope) {
  return al_cat(scope, "/", al_string_downcase(raw));
}

/// Enclosing scope of a Wave-T11 scope path (`"/ma/mb"` -> `"/ma"`, `"/ma"` and `""` -> `""`).
// local
[[nodiscard]] std::string xar_t11_scope_up(std::string scope) {
  const auto sl = xar_last_slash_loop(scope, int64_t{0}, al_len(scope), int64_t{-1});
  if (sl > int64_t{0}) {
    return al_sub(scope, int64_t{0}, sl);
  } else {
    return "";
  }
}

/// Nearest key of `keys` naming `low` as seen from `scope`: that scope first, then each enclosing
/// scope out to the top level, `nil` when no enclosing scope declares it.
// local
[[nodiscard]] AlVal xar_t11_key_up(std::string low, std::string scope, auto keys) {
  const auto k = al_cat(scope, "/", low);
  if (al_has(keys, k)) {
    return k;
  } else if (al_equal(scope, "")) {
    return nullptr;
  } else {
    return xar_t11_key_up(low, xar_t11_scope_up(scope), keys);
  }
}

/// The one key of `ks` whose base segment is `base`, or `nil` when none or several match: the
/// last-resort fallback that keeps an aliased or re-exported trait spelling resolving while a
/// genuinely ambiguous same-name pair stays scope-resolved.
// local
[[nodiscard]] AlVal xar_t11_key_by_base(auto ks, std::string base, auto hit) {
  if (al_is_null(ks)) {
    return hit;
  } else if (!(al_equal(xar_key_base(al_head(ks)), base))) {
    return xar_t11_key_by_base(al_tail(ks), base, hit);
  } else if (al_is_null(hit)) {
    return xar_t11_key_by_base(al_tail(ks), base, al_head(ks));
  } else {
    return nullptr;
  }
}

/// Canonical key the trait reference `traw` names from `scope`: a module-qualified spelling as an
/// absolute path first, then the nearest enclosing scope, then the sole trait of that base name.
// local
[[nodiscard]] AlVal xar_t11_resolve_key(std::string traw, std::string scope, auto keys) {
  const auto low = al_string_downcase(traw);
  const auto abs = al_if((al_bytes_find_byte(low, int64_t{0}, int64_t{47}) >= int64_t{0}), [&]() { return al_cat("/", low); }, [&]() { return ""; });
  const auto hit = al_if(((al_len(abs) > int64_t{0}) && al_has(keys, abs)), [&]() { return abs; }, [&]() { return xar_t11_key_up(low, scope, keys); });
  if (al_is_null(hit)) {
    return xar_t11_key_by_base(al_map_keys(keys), xar_key_base(low), nullptr);
  } else {
    return hit;
  }
}

/// True when a shared default-function name is already claimed: by user source anywhere, or by
/// another defaulting trait whose shared functions are homed in the same scope.
// local
[[nodiscard]] bool xar_t11_name_claimed_p(std::string nm, std::string home, auto taken, auto claims) {
  const auto norm = xar_name_norm(nm);
  return (al_has(taken, norm) || al_has(claims, al_cat(home, "|", norm)));
}

/// Suffix search of `xar-t11-fresh-in-home`.
// local
[[nodiscard]] std::string xar_t11_fresh_in_home_loop(std::string base, int64_t k, std::string home, auto taken, auto claims) {
  const auto cand = al_cat(base, al_str(k));
  if (xar_t11_name_claimed_p(cand, home, taken, claims)) {
    return xar_t11_fresh_in_home_loop(base, al_fx_add(k, int64_t{1}), home, taken, claims);
  } else {
    return cand;
  }
}

/// `base`, or the first numbered variant of it that no user definition and no trait homed in `home`
/// has claimed.
// local
[[nodiscard]] std::string xar_t11_fresh_in_home(std::string base, std::string home, auto taken, auto claims) {
  if (xar_t11_name_claimed_p(base, home, taken, claims)) {
    return xar_t11_fresh_in_home_loop(base, int64_t{2}, home, taken, claims);
  } else {
    return base;
  }
}

/// Fresh shared-function names for a trait's defaults, threading the per-home claim set so two
/// same-name traits whose functions land in one scope never claim the same name.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t11_fresh_names(std::string base, std::string home, auto ms, auto taken, auto claims, auto acc) {
  if (al_is_null(ms)) {
    return std::make_tuple(al_reverse(acc), claims);
  } else {
    const auto nm = xar_t11_fresh_in_home(al_cat(base, "-default-", al_head(ms)), home, taken, claims);
    return xar_t11_fresh_names(
      base,
      home,
      al_tail(ms),
      taken,
      al_put(claims, al_cat(home, "|", xar_name_norm(nm)), true),
      al_cons(al_sym(nm), acc)
    );
  }
}

/// Give each default of a trait a collision-free shared function name, recorded as
/// `(:alien-default-fn m name)` markers appended to the trait form; returns the marked trait and the
/// per-home claim set extended with the names it minted.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t11_name_defaults(auto f, auto taken, auto claims, std::string scope, std::string tkey, auto homes) {
  const auto [traw, _tv] = xar_trait_hdr(f);
  const auto ms = xar_trait_default_lows(f);
  const auto home = al_map_get_or(homes, tkey, scope);
  const auto [names, claims2] = xar_t11_fresh_names(al_string_downcase(traw), home, ms, taken, claims, nullptr);
  return std::make_tuple(xar_append_fast(
    f,
    xar_append_fast(
      xar_map_list(
        xar_zip_pairs(ms, names, nullptr),
        [=](auto p) -> AlVal {
          return al_list(al_sym(":alien-default-fn"), al_sym(al_head(p)), al_tail(p));
        }
      ),
      al_cons(al_list(al_sym(":alien-default-home"), home), xar_map_list(
        xar_zip_pairs(ms, names, nullptr),
        [=](auto p) -> AlVal {
          return al_list(
            al_sym(":alien-default-ref"),
            al_sym(al_head(p)),
            xar_t11_scoped_ref(al_tail(p), home, scope)
          );
        }
      ))
    )
  ), claims2);
}

/// Pair two lists element-wise into `(a . b)` conses.
// local
[[nodiscard]] AlVal xar_zip_pairs(auto xs, auto ys, auto acc) {
  if ((!al_is_pair(xs)) || (!al_is_pair(ys))) {
    return al_reverse(acc);
  } else {
    return xar_zip_pairs(al_tail(xs), al_tail(ys), al_cons(al_cons(al_head(xs), al_head(ys)), acc));
  }
}

/// Home scope a marked trait recorded for its shared default functions.
// local
[[nodiscard]] std::string xar_trait_default_home(auto tf) {
  const auto hit = al_head(xar_filter(
    al_tail(al_tail(tf)),
    [=](auto x) -> AlVal {
      return (xar_t11_marker_p(x) && al_equal(al_str(al_head(x)), ":alien-default-home"));
    }
  ));
  if (al_is_pair(hit) && al_is_pair(al_tail(hit))) {
    return al_head(al_tail(hit));
  } else {
    return "";
  }
}

/// Rewrite every defaulting trait (top level and inside inline modules) with its default-name
/// markers, and collect the rewritten traits into a `canonical-key -> trait-form` table; the claimed
/// name set is threaded so names minted in one scope stay distinct from those minted in another.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_t11_mark_traits(auto forms, auto taken, std::string scope, auto homes, auto tbl, auto claims, auto acc) {
  if (!al_is_pair(forms)) {
    return std::make_tuple(al_reverse(acc), tbl, claims);
  } else {
    const auto f = al_head(forms);
    if (xar_trait_form_p(f) &&
      (!al_truthy(xar_t15_trait_p(f))) &&
      (!al_is_null(xar_trait_defaults(f)))) {
      const auto [traw, _tv] = xar_trait_hdr(f);
      const auto tkey = xar_t11_decl_key(traw, scope);
      const auto [nf, claims2] = xar_t11_name_defaults(f, taken, claims, scope, tkey, homes);
      return xar_t11_mark_traits(
        al_tail(forms),
        taken,
        scope,
        homes,
        al_put(tbl, tkey, nf),
        claims2,
        al_cons(nf, acc)
      );
    } else if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_str(al_head(f)), "module") &&
      al_is_pair(al_tail(f))) {
      const auto [body, tbl2, claims2] = xar_t11_mark_traits(
        al_tail(al_tail(f)),
        taken,
        al_cat(scope, "/", al_string_downcase(al_str(al_head(al_tail(f))))),
        homes,
        tbl,
        claims,
        nullptr
      );
      return xar_t11_mark_traits(
        al_tail(forms),
        taken,
        scope,
        homes,
        tbl2,
        claims2,
        al_cons(al_cons(al_head(f), al_cons(al_head(al_tail(f)), body)), acc)
      );
    } else {
      return xar_t11_mark_traits(al_tail(forms), taken, scope, homes, tbl, claims, al_cons(f, acc));
    }
  }
}

/// Set of the canonical keys of every defaulting trait (top level and in modules).
// local
[[nodiscard]] AlVal xar_t11_dflt_keys(auto forms, std::string scope, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else if (xar_trait_form_p(al_head(forms)) &&
    (!al_truthy(xar_t15_trait_p(al_head(forms)))) &&
    (!al_is_null(xar_trait_defaults(al_head(forms))))) {
    return xar_t11_dflt_keys(
      al_tail(forms),
      scope,
      [&]() -> AlVal {
        const auto [traw, _tv] = xar_trait_hdr(al_head(forms));
        return al_put(acc, xar_t11_decl_key(traw, scope), true);
      }()
    );
  } else if (al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    al_equal(al_str(al_head(al_head(forms))), "module") &&
    al_is_pair(al_tail(al_head(forms)))) {
    return xar_t11_dflt_keys(
      al_tail(forms),
      scope,
      xar_t11_dflt_keys(
        al_tail(al_tail(al_head(forms))),
        al_cat(scope, "/", al_string_downcase(al_str(al_head(al_tail(al_head(forms)))))),
        acc
      )
    );
  } else {
    return xar_t11_dflt_keys(al_tail(forms), scope, acc);
  }
}

/// Complete one impl with stubs for the defaults it omits plus the marker naming them.
// local
[[nodiscard]] AlVal xar_t11_fill_impl(auto f, auto tbl, std::string scope) {
  const auto [traw, ty] = xar_impl_hdr(f);
  const auto tkey = xar_t11_resolve_key(traw, scope, tbl);
  const auto tf = al_if(al_is_null(tkey), [&]() { return nullptr; }, [&]() { return al_get(tbl, tkey); });
  if (al_is_null(tf)) {
    return f;
  } else {
    const auto have = xar_map_list(
      xar_impl_members(f),
      [=](auto d) -> AlVal {
        return al_string_downcase(xar_impl_member_name(d));
      }
    );
    const auto miss = xar_filter(
      xar_trait_defaults(tf),
      [=](auto d) -> AlVal {
        return (!(xar_str_in_list_p(al_string_downcase(al_str(al_head(al_tail(d)))), have)));
      }
    );
    if (al_is_null(miss)) {
      return f;
    } else {
      return xar_append_fast(
        f,
        al_cons(al_cons(al_sym(":alien-default-stubs"), xar_map_list(
          miss,
          [=](auto d) -> AlVal {
            return al_string_downcase(al_str(al_head(al_tail(d))));
          }
        )), al_cons(al_cons(al_sym(":alien-default-mono"), xar_map_list(
          xar_filter(
            miss,
            [=](auto d) -> AlVal {
              return xar_default_mono_p(tf, d);
            }
          ),
          [=](auto d) -> AlVal {
            return al_string_downcase(al_str(al_head(al_tail(d))));
          }
        )), xar_map_list(
          miss,
          [=](auto d) -> AlVal {
            return xar_trait_default_stub(tf, d, ty, scope);
          }
        )))
      );
    }
  }
}

/// Shared default functions of the defaulting traits homed in one scope (a return-only type variable
/// default has no callable shared generic in C++20 or Go, whose impls carry its body instead).
// local
[[nodiscard]] AlVal xar_t11_scope_default_fns(auto tlows, auto tbl, std::string lang, auto acc) {
  if (al_is_null(tlows)) {
    return al_reverse(acc);
  } else {
    const auto tf = al_get(tbl, al_head(tlows));
    return xar_t11_scope_default_fns(
      al_tail(tlows),
      tbl,
      lang,
      xar_rev_append(
        xar_map_list(
          xar_filter(
            xar_trait_defaults(tf),
            [=](auto d) -> AlVal {
              return (!(al_truthy(xar_str_eq2(lang, "cpp", "go")) && xar_default_mono_p(tf, d)));
            }
          ),
          [=](auto d) -> AlVal {
            return xar_trait_default_fn_def(tf, d, lang);
          }
        ),
        acc
      )
    );
  }
}

/// Scope (`""` for the top level, else the module path) where each defaulting trait's shared functions
/// live: beside its last impl, where its forwarders are emitted, else beside the trait itself.
// local
[[nodiscard]] AlVal xar_t11_home_scopes(auto forms, std::string scope, auto tbl, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    return xar_t11_home_scopes(
      al_tail(forms),
      scope,
      tbl,
      [&]() -> AlVal {
        if (xar_trait_form_p(f) && (!al_is_null(xar_trait_defaults(f)))) {
          const auto [traw, _tv] = xar_trait_hdr(f);
          const auto k = xar_t11_decl_key(traw, scope);
          if (al_has(acc, al_cat("i:", k))) {
            return acc;
          } else {
            return al_put(acc, k, scope);
          }
        } else if (xar_impl_form_p(f)) {
          const auto [traw, _ty] = xar_impl_hdr(f);
          const auto k = xar_t11_resolve_key(traw, scope, tbl);
          if (al_is_null(k)) {
            return acc;
          } else {
            return al_put(al_put(acc, k, scope), al_cat("i:", k), true);
          }
        } else if (al_is_pair(f) &&
          al_is_sym(al_head(f)) &&
          al_equal(al_str(al_head(f)), "module") &&
          al_is_pair(al_tail(f))) {
          return xar_t11_home_scopes(
            al_tail(al_tail(f)),
            al_cat(scope, "/", al_string_downcase(al_str(al_head(al_tail(f))))),
            tbl,
            acc
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Traits whose shared default functions are homed in `scope`.
// local
[[nodiscard]] AlVal xar_t11_scope_traits(auto homes, std::string scope, auto tbl) {
  return xar_filter(
    al_map_keys(tbl),
    [=](auto k) -> AlVal {
      return al_equal(al_map_get_or(homes, k, ""), scope);
    }
  );
}

/// Fill impls and append each scope's shared default functions at the end of that scope (the top
/// level or an inline module body), keeping positional docblock indices aligned. Rust renders
/// defaults inside the trait and gets stubs only.
// local
[[nodiscard]] AlVal xar_t11_fill_scope(auto forms, auto tbl, std::string lang, std::string scope, auto homes) {
  const auto filled = xar_map_list(
    forms,
    [=](auto f) -> AlVal {
      if (xar_impl_form_p(f)) {
        return xar_t11_fill_impl(f, tbl, scope);
      } else if (al_is_pair(f) &&
        al_is_sym(al_head(f)) &&
        al_equal(al_str(al_head(f)), "module") &&
        al_is_pair(al_tail(f))) {
        return al_cons(al_head(f), al_cons(al_head(al_tail(f)), xar_t11_fill_scope(
          al_tail(al_tail(f)),
          tbl,
          lang,
          al_cat(scope, "/", al_string_downcase(al_str(al_head(al_tail(f))))),
          homes
        )));
      } else {
        return f;
      }
    }
  );
  if (al_equal(lang, "rust")) {
    return filled;
  } else {
    return xar_append_fast(
      filled,
      xar_t11_scope_default_fns(xar_t11_scope_traits(homes, scope, tbl), tbl, lang, nullptr)
    );
  }
}

/// Wave-T11 pre-pass: name each default's shared function collision-free, stub omitted default
/// methods into every impl (descending into inline modules) and home the shared functions.
[[nodiscard]] AlVal xar_t11_desugar(auto forms, std::string lang) {
  const auto taken = xar_user_norms(forms);
  const auto homes = xar_t11_home_scopes(forms, "", xar_t11_dflt_keys(forms, "", AlMap{}), AlMap{});
  const auto [marked, tbl, _claims] = xar_t11_mark_traits(forms, taken, "", homes, AlMap{}, AlMap{}, nullptr);
  if (al_len(al_map_keys(tbl)) == int64_t{0}) {
    return forms;
  } else {
    return xar_t11_fill_scope(marked, tbl, lang, "", homes);
  }
}

/// Numeric kind of a type annotation: `int` for the exact integer, `num` for any number (`number` is
/// its alias), else `nil`.
[[nodiscard]] AlVal xar_num_kind_of_type(auto ty) {
  if (al_is_sym(ty)) {
    const auto s = al_string_downcase(al_str(ty));
    if (al_equal(s, "int")) {
      return al_sym("int");
    } else if (al_truthy(xar_str_eq2(s, "num", "number"))) {
      return al_sym("num");
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

