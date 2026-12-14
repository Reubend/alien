// [Alien pure view (cpp) | 150 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] AlVal xal_fix61_expr_p(auto expr, auto vt);
[[nodiscard]] AlVal xal_vt_add_nz_from_pred(auto pred, auto vt);
[[nodiscard]] AlVal xal_f32_val_safe_p(auto vexpr, auto vt);
[[nodiscard]] AlVal xal_t12_lt_vlen_peer_p(auto pairs, auto vt, auto isym, auto vexpr);
[[nodiscard]] AlVal xal_vec_safe_p(auto op, auto args, auto vt);
[[nodiscard]] AlVal xal_unify_type_term(auto ft, auto arg_k, auto tps, auto tp_env, auto smap, auto dmap);
[[nodiscard]] AlVal xal_strip_utd(auto k);
[[nodiscard]] AlVal xal_kind_boundary_ok_p(auto actual, auto expected, auto allow_tbool);
[[nodiscard]] AlVal xal_expr_exact_vec_len(auto expr, auto vt, auto tsigs);
[[nodiscard]] AlVal xal_progn_exact_vec_len(auto exprs, auto vt, auto tsigs);
[[nodiscard]] AlVal xal_call_vlens_ok_p(auto args, auto pvlens, auto vt, auto tsigs);
[[nodiscard]] AlVal xal_pat_irrefutable_p(auto pat, auto tenv);
[[nodiscard]] AlVal xal_typed_match_pat_core(auto pat, auto expected_k, auto bind_k, auto vt, auto tenv, auto top_p, auto is_last);
[[nodiscard]] AlVal xal_pats_any_wild_or_p(auto ps, auto tenv);
[[nodiscard]] AlVal xal_pats_any_ctor_refut_p(auto ps, auto tenv);
[[nodiscard]] AlVal xal_prescan_arg_or(auto k, auto alts, auto tenv, auto marks);
[[nodiscard]] AlVal xal_prescan_ctor_args(auto cname, auto args, auto idx, auto tenv, auto marks);
[[nodiscard]] AlVal xal_prescan_top_or(auto alts, auto tenv, auto marks);
[[nodiscard]] AlVal xal_subpat_rows_exhaustive_p(auto rows, auto tenv, auto depth);
[[nodiscard]] AlVal xal_typed_match_clauses_with(auto clauses, auto scrut_str, auto orig_scrut, auto sk, auto vt, auto tsigs, auto tenv, auto ret_k, auto acc, auto seen_ctors, auto seen_ung, auto cov_wild, auto syn_ctors, auto syn_wild, auto ung_pats);
[[nodiscard]] AlVal xal_typed_expr(auto expr, auto vt, auto tsigs, auto tenv, auto prop_ctx, auto expected_k);
[[nodiscard]] AlVal xal_typed_expr_f32_vectors(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto prop_ctx, auto expected_k, auto vmap, auto sop, auto smap, auto dmap);
[[nodiscard]] AlVal xal_typed_expr_i32_vectors(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto prop_ctx, auto expected_k, auto vmap, auto sop, auto smap, auto dmap);
[[nodiscard]] AlVal xal_typed_expr_u8_vectors(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto prop_ctx, auto expected_k, auto vmap, auto sop, auto smap, auto dmap);
[[nodiscard]] AlVal xal_typed_expr_control(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto prop_ctx, auto expected_k, auto vmap, auto sop, auto smap, auto dmap);
[[nodiscard]] AlVal xal_typed_expr_call(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto prop_ctx, auto expected_k, auto vmap, auto sop, auto smap, auto dmap);
[[nodiscard]] AlVal xal_typed_expr_core(auto expr, auto vt, auto tsigs, auto tenv, auto prop_ctx, auto expected_k);

/// Refines integer intervals, vector minimum/exact lengths, and `<`/`<=`/`=` vector relations from a comparison branch.
[[nodiscard]] AlVal xal_vt_add_cmp_bounds(auto hd, auto a, auto b, auto is_fx, auto vt) {
  const auto al = xal_vec_len_expr_sym(a, vt);
  const auto bl = xal_vec_len_expr_sym(b, vt);
  const auto ba = xal_expr_ibound(a, vt);
  const auto bb = xal_expr_ibound(b, vt);
  const auto blo = al_if(al_truthy(xal_safe_bound_for_cmp(al_head(bb), is_fx)), [&]() { return al_head(bb); }, [&]() { return nullptr; });
  const auto bhi = al_if(al_truthy(xal_safe_bound_for_cmp(al_tail(bb), is_fx)), [&]() { return al_tail(bb); }, [&]() { return nullptr; });
  const auto alo = al_if(al_truthy(xal_safe_bound_for_cmp(al_head(ba), is_fx)), [&]() { return al_head(ba); }, [&]() { return nullptr; });
  const auto ahi = al_if(al_truthy(xal_safe_bound_for_cmp(al_tail(ba), is_fx)), [&]() { return al_tail(ba); }, [&]() { return nullptr; });
  if (al_eq(hd, al_sym(">=")) || al_eq(hd, al_sym("fx>="))) {
    const auto vt1 = al_if((al_is_sym(a) && (!al_is_null(blo))), [&]() { return xal_vt_refine_ibound(vt, a, blo, nullptr); }, [&]() { return vt; });
    const auto vt2 = al_if((al_is_sym(b) && (!al_is_null(ahi))), [&]() { return xal_vt_refine_ibound(vt1, b, nullptr, ahi); }, [&]() { return vt1; });
    const auto vt3 = al_if(((!al_is_null(al)) && (!al_is_null(blo)) && (blo >= int64_t{1})), [&]() { return xal_vt_mark_vlen_min(vt2, al, blo); }, [&]() { return vt2; });
    const auto vt4 = al_if(((!al_is_null(al)) && al_is_sym(b)), [&]() { return xal_vt_mark_le_vlen(vt3, b, al); }, [&]() { return vt3; });
    if (al_is_sym(a) && al_is_sym(b)) {
      return xal_vt_mark_le_vlen(vt4, b, a);
    } else {
      return vt4;
    }
  } else if (al_eq(hd, al_sym(">")) || al_eq(hd, al_sym("fx>"))) {
    const auto vt1 = al_if((al_is_sym(a) && (!al_is_null(blo))), [&]() { return xal_vt_refine_ibound(vt, a, (blo + int64_t{1}), nullptr); }, [&]() { return vt; });
    const auto vt2 = al_if((al_is_sym(b) && (!al_is_null(ahi))), [&]() { return xal_vt_refine_ibound(vt1, b, nullptr, (ahi - int64_t{1})); }, [&]() { return vt1; });
    const auto vt3 = al_if(((!al_is_null(al)) && al_is_sym(b)), [&]() { return xal_vt_mark_le_vlen(xal_vt_mark_lt_vlen(vt2, b, al), b, al); }, [&]() { return vt2; });
    const auto vt4 = al_if((al_is_sym(a) && al_is_sym(b)), [&]() { return xal_vt_mark_le_vlen(xal_vt_mark_lt_vlen(vt3, b, a), b, a); }, [&]() { return vt3; });
    if ((!al_is_null(al)) && (!al_is_null(blo)) && (blo >= int64_t{0})) {
      return xal_vt_mark_vlen_min(vt4, al, (blo + int64_t{1}));
    } else {
      return vt4;
    }
  } else if (al_eq(hd, al_sym("<=")) || al_eq(hd, al_sym("fx<="))) {
    return xal_vt_add_cmp_bounds(
      (al_truthy(is_fx) ? al_sym("fx>=") : al_sym(">=")),
      b,
      a,
      is_fx,
      vt
    );
  } else if (al_eq(hd, al_sym("<")) || al_eq(hd, al_sym("fx<"))) {
    return xal_vt_add_cmp_bounds((al_truthy(is_fx) ? al_sym("fx>") : al_sym(">")), b, a, is_fx, vt);
  } else if (al_eq(hd, al_sym("=")) || al_eq(hd, al_sym("fx="))) {
    const auto vt1 = xal_vt_add_cmp_bounds(
      (al_truthy(is_fx) ? al_sym("fx>=") : al_sym(">=")),
      a,
      b,
      is_fx,
      vt
    );
    const auto vt2 = xal_vt_add_cmp_bounds(
      (al_truthy(is_fx) ? al_sym("fx>=") : al_sym(">=")),
      b,
      a,
      is_fx,
      vt1
    );
    const auto vt3 = al_if(((!al_is_null(al)) && (!al_is_null(bl))), [&]() { return xal_vt_mark_eq_vlen(vt2, al, bl); }, [&]() { return vt2; });
    const auto vt4 = al_if(((!al_is_null(al)) && al_is_sym(b)), [&]() { return xal_vt_mark_vlen_sym(vt3, al, b); }, [&]() { return vt3; });
    const auto vt5 = al_if(((!al_is_null(bl)) && al_is_sym(a)), [&]() { return xal_vt_mark_vlen_sym(vt4, bl, a); }, [&]() { return vt4; });
    const auto vt6 = [&]() -> AlVal {
      if ((!al_is_null(al)) &&
        (!al_is_null(blo)) &&
        (!al_is_null(bhi)) &&
        (blo == bhi) &&
        (blo >= int64_t{0})) {
        return xal_vt_mark_vlen_exact(vt5, al, blo);
      } else {
        return vt5;
      }
    }();
    if ((!al_is_null(bl)) &&
      (!al_is_null(alo)) &&
      (!al_is_null(ahi)) &&
      (alo == ahi) &&
      (alo >= int64_t{0})) {
      return xal_vt_mark_vlen_exact(vt6, bl, alo);
    } else {
      return vt6;
    }
  } else {
    return vt;
  }
}

/// Retrieves the set of typed functions whose declared return type is `i64`, from `vt`.
[[nodiscard]] std::unordered_map<AlVal, AlVal> xal_vt_get_fix61_fns(std::unordered_map<AlVal, AlVal> vt) {
  return al_narrow<std::unordered_map<AlVal, AlVal>>(al_map_get_or(vt, int64_t{15}, AlMap{}));
}

/// A call to such a function is a valid `fx*` operand for exactly the reason a declared `i64` parameter is: the
/// runtime guards a typed `i64` return into the 61-bit fixnum range (an out-of-range result raises
/// "i64 overflow" instead of returning), so the call either fails or yields a fixnum.
[[nodiscard]] bool xal_vt_is_fix61_call_p(std::unordered_map<AlVal, AlVal> vt, AlVal hd) {
  return (al_is_sym(hd) && al_has(xal_vt_get_fix61_fns(vt), hd));
}

/// Checks that every operand in an argument list is statically proven to stay within the 61-bit fixnum range.
[[nodiscard]] AlVal xal_fix61_expr_list_p(auto args, auto vt) {
  if (al_is_null(args)) {
    return true;
  } else if (al_truthy(xal_fix61_expr_p(al_head(args), vt))) {
    return xal_fix61_expr_list_p(al_tail(args), vt);
  } else {
    return nullptr;
  }
}

/// Checks whether an expression is guaranteed to produce a 61-bit signed fixnum (preventing runtime trap mismatch).
[[nodiscard]] AlVal xal_fix61_expr_p(auto expr, auto vt) {
  if (al_is_int(expr)) {
    return xal_safe_const_for_cmp(expr, true);
  } else if (al_is_sym(expr)) {
    return xal_vt_is_fix_p(vt, expr);
  } else if (al_is_pair(expr) && al_truthy(xal_proper_list_p(expr)) && al_is_sym(al_head(expr))) {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (!al_is_null(xal_fx_bin_int_fn(hd))) {
      return xal_fix61_expr_list_p(args, vt);
    } else if (al_eq(hd, al_sym("if")) && (xal_proper_list_len(args) == int64_t{3})) {
      return al_and(
        xal_fix61_expr_p(al_nth(int64_t{1}, args), vt),
        [&]() -> AlVal {
          return xal_fix61_expr_p(al_nth(int64_t{2}, args), vt);
        }
      );
    } else if (xal_vt_is_fix61_call_p(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), hd)) {
      return true;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Applies De Morgan's law on `(not (or a b ...))` to record negated refinement facts for every disjunct.
[[nodiscard]] AlVal xal_vt_add_nz_from_not_or(auto args, auto vt) {
  if (al_is_null(args)) {
    return vt;
  } else {
    return xal_vt_add_nz_from_not_or(
      al_tail(args),
      xal_vt_add_nz_from_pred(al_list(al_sym("not"), al_head(args)), vt)
    );
  }
}

/// Folds a conjunction of predicate expressions into `vt` to refine nonzero, interval, and vector-length facts.
[[nodiscard]] AlVal xal_vt_add_nz_from_preds(auto preds, auto vt) {
  if (al_is_null(preds)) {
    return vt;
  } else {
    return xal_vt_add_nz_from_preds(al_tail(preds), xal_vt_add_nz_from_pred(al_head(preds), vt));
  }
}

/// Extracts nonzero-divisor and comparison-bound refinements from a branch condition or `requires` predicate.
[[nodiscard]] AlVal xal_vt_add_nz_from_pred(auto pred, auto vt) {
  if (!(al_is_pair(pred) && al_truthy(xal_proper_list_p(pred)) && al_is_sym(al_head(pred)))) {
    return vt;
  } else {
    const auto hd = al_head(pred);
    const auto args = al_tail(pred);
    const auto len = xal_proper_list_len(args);
    if (al_eq(hd, al_sym("and"))) {
      return xal_vt_add_nz_from_preds(args, vt);
    } else if (al_eq(hd, al_sym("not")) && (len == int64_t{1})) {
      const auto inner = al_head(args);
      if (!(al_is_pair(inner) && al_truthy(xal_proper_list_p(inner)) && al_is_sym(al_head(inner)))) {
        return vt;
      } else {
        const auto ihd = al_head(inner);
        const auto iargs = al_tail(inner);
        const auto ilen = xal_proper_list_len(al_tail(inner));
        if (al_eq(ihd, al_sym("not")) && (ilen == int64_t{1})) {
          return xal_vt_add_nz_from_pred(al_head(iargs), vt);
        } else if (al_eq(ihd, al_sym("null")) && (ilen == int64_t{1}) && al_is_sym(al_head(iargs))) {
          return xal_t18_vt_mark_nonnull(vt, al_head(iargs));
        } else if (al_eq(ihd, al_sym("or"))) {
          return xal_vt_add_nz_from_not_or(iargs, vt);
        } else if ((al_eq(ihd, al_sym("eq")) || al_eq(ihd, al_sym("equal"))) && (ilen == int64_t{2})) {
          return xal_t12_vt_narrow_sym_eq(
            al_nth(int64_t{0}, iargs),
            al_nth(int64_t{1}, iargs),
            nullptr,
            vt
          );
        } else if ((al_eq(ihd, al_sym("=")) || al_eq(ihd, al_sym("fx="))) && (ilen == int64_t{2})) {
          const auto a = al_nth(int64_t{0}, iargs);
          const auto b = al_nth(int64_t{1}, iargs);
          const auto is_fx = al_eq(ihd, al_sym("fx="));
          if (al_is_sym(a) && al_truthy(xal_zero_lit_p(b, is_fx))) {
            return xal_vt_mark_nz(vt, a, is_fx);
          } else if (al_is_sym(b) && al_truthy(xal_zero_lit_p(a, is_fx))) {
            return xal_vt_mark_nz(vt, b, is_fx);
          } else {
            return vt;
          }
        } else if (al_eq(ihd, al_sym("<=")) && (ilen == int64_t{2})) {
          return xal_vt_add_nz_from_pred(
            al_list(al_sym(">"), al_nth(int64_t{0}, iargs), al_nth(int64_t{1}, iargs)),
            vt
          );
        } else if (al_eq(ihd, al_sym("fx<=")) && (ilen == int64_t{2})) {
          return xal_vt_add_nz_from_pred(
            al_list(al_sym("fx>"), al_nth(int64_t{0}, iargs), al_nth(int64_t{1}, iargs)),
            vt
          );
        } else if (al_eq(ihd, al_sym(">=")) && (ilen == int64_t{2})) {
          return xal_vt_add_nz_from_pred(
            al_list(al_sym("<"), al_nth(int64_t{0}, iargs), al_nth(int64_t{1}, iargs)),
            vt
          );
        } else if (al_eq(ihd, al_sym("fx>=")) && (ilen == int64_t{2})) {
          return xal_vt_add_nz_from_pred(
            al_list(al_sym("fx<"), al_nth(int64_t{0}, iargs), al_nth(int64_t{1}, iargs)),
            vt
          );
        } else if (al_eq(ihd, al_sym("<")) && (ilen == int64_t{2})) {
          return xal_vt_add_nz_from_pred(
            al_list(al_sym(">="), al_nth(int64_t{0}, iargs), al_nth(int64_t{1}, iargs)),
            vt
          );
        } else if (al_eq(ihd, al_sym("fx<")) && (ilen == int64_t{2})) {
          return xal_vt_add_nz_from_pred(
            al_list(al_sym("fx>="), al_nth(int64_t{0}, iargs), al_nth(int64_t{1}, iargs)),
            vt
          );
        } else if (al_eq(ihd, al_sym(">")) && (ilen == int64_t{2})) {
          return xal_vt_add_nz_from_pred(
            al_list(al_sym("<="), al_nth(int64_t{0}, iargs), al_nth(int64_t{1}, iargs)),
            vt
          );
        } else if (al_eq(ihd, al_sym("fx>")) && (ilen == int64_t{2})) {
          return xal_vt_add_nz_from_pred(
            al_list(al_sym("fx<="), al_nth(int64_t{0}, iargs), al_nth(int64_t{1}, iargs)),
            vt
          );
        } else {
          return vt;
        }
      }
    } else if (len == int64_t{2}) {
      const auto a = al_nth(int64_t{0}, args);
      const auto b = al_nth(int64_t{1}, args);
      const auto is_fx = xal_fx_cmp_op_p(hd);
      const auto vt1 = [&]() -> AlVal {
        if (al_eq(hd, al_sym(">")) || al_eq(hd, al_sym("fx>"))) {
          if (al_is_sym(a) && al_truthy(xal_safe_const_for_cmp(b, is_fx)) && (b >= int64_t{0})) {
            return xal_vt_mark_nz(vt, a, is_fx);
          } else if (al_is_sym(b) && al_truthy(xal_safe_const_for_cmp(a, is_fx)) && (a <= int64_t{0})) {
            return xal_vt_mark_nz(vt, b, is_fx);
          } else {
            return vt;
          }
        } else if (al_eq(hd, al_sym("<")) || al_eq(hd, al_sym("fx<"))) {
          if (al_is_sym(a) && al_truthy(xal_safe_const_for_cmp(b, is_fx)) && (b <= int64_t{0})) {
            return xal_vt_mark_nz(vt, a, is_fx);
          } else if (al_is_sym(b) && al_truthy(xal_safe_const_for_cmp(a, is_fx)) && (a >= int64_t{0})) {
            return xal_vt_mark_nz(vt, b, is_fx);
          } else {
            return vt;
          }
        } else if (al_eq(hd, al_sym(">=")) || al_eq(hd, al_sym("fx>="))) {
          if (al_is_sym(a) && al_truthy(xal_safe_const_for_cmp(b, is_fx)) && (b >= int64_t{1})) {
            return xal_vt_mark_nz(vt, a, is_fx);
          } else if (al_is_sym(b) && al_truthy(xal_safe_const_for_cmp(a, is_fx)) && (a <= int64_t{-1})) {
            return xal_vt_mark_nz(vt, b, is_fx);
          } else {
            return vt;
          }
        } else if (al_eq(hd, al_sym("<=")) || al_eq(hd, al_sym("fx<="))) {
          if (al_is_sym(a) && al_truthy(xal_safe_const_for_cmp(b, is_fx)) && (b <= int64_t{-1})) {
            return xal_vt_mark_nz(vt, a, is_fx);
          } else if (al_is_sym(b) && al_truthy(xal_safe_const_for_cmp(a, is_fx)) && (a >= int64_t{1})) {
            return xal_vt_mark_nz(vt, b, is_fx);
          } else {
            return vt;
          }
        } else if (al_eq(hd, al_sym("=")) || al_eq(hd, al_sym("fx="))) {
          if (al_is_sym(a) && al_truthy(xal_nonzero_lit_p(b, is_fx))) {
            return xal_vt_mark_nz(vt, a, is_fx);
          } else if (al_is_sym(b) && al_truthy(xal_nonzero_lit_p(a, is_fx))) {
            return xal_vt_mark_nz(vt, b, is_fx);
          } else {
            return vt;
          }
        } else if (al_eq(hd, al_sym("eq")) || al_eq(hd, al_sym("equal"))) {
          return xal_t12_vt_narrow_sym_eq(a, b, true, vt);
        } else if (al_eq(hd, al_sym("has")) || al_eq(hd, al_sym("map-has"))) {
          return xal_t18_vt_mark_has(vt, a, b);
        } else {
          return vt;
        }
      }();
      return xal_vt_add_cmp_bounds(hd, a, b, is_fx, vt1);
    } else {
      return vt;
    }
  }
}

/// Verifies that a division/modulo divisor is statically known nonzero (unbounded or mod-2^61 for fixnum ops).
[[nodiscard]] AlVal xal_div_divisor_safe_p(auto dexpr, auto vt, auto is_fx) {
  if (al_is_int(dexpr)) {
    return xal_nonzero_lit_p(dexpr, is_fx);
  } else if (al_is_sym(dexpr)) {
    return xal_vt_is_nz_p(vt, dexpr, is_fx);
  } else {
    return nullptr;
  }
}

/// Checks that a `*-vec-make` length argument is statically proven to lie in `[0, maxcap]`.
[[nodiscard]] AlVal xal_vec_len_arg_safe_p(auto nexpr, auto maxcap, auto vt) {
  const auto b = xal_expr_ibound(nexpr, vt);
  return ((!al_is_null(al_head(b))) &&
    (al_head(b) >= int64_t{0}) &&
    (!al_is_null(al_tail(b))) &&
    (al_tail(b) <= maxcap));
}

/// Proves a packed lane is either a fixnum or an integer within the full signed 64-bit range.
[[nodiscard]] AlVal xal_i64_val_safe_p(auto vexpr, auto vt) {
  return al_or(
    xal_fix61_expr_p(vexpr, vt),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto b = xal_expr_ibound(vexpr, vt);
        return ((!al_is_null(al_head(b))) &&
          (al_head(b) >= xal_i64_min_val()) &&
          (!al_is_null(al_tail(b))) &&
          (al_tail(b) <= xal_i64_max_val()));
      }();
    }
  );
}

/// Verifies that an integer expression's interval fits inside signed 32-bit `[-2^31, 2^31-1]` without wrapping mismatch.
[[nodiscard]] AlVal xal_i32_val_safe_p(auto vexpr, auto vt) {
  const auto b = xal_expr_ibound(vexpr, vt);
  return ((!al_is_null(al_head(b))) &&
    (al_head(b) >= xal_i32_min_val()) &&
    (!al_is_null(al_tail(b))) &&
    (al_tail(b) <= xal_i32_max_val()));
}

/// Verifies that an integer expression's interval fits inside unsigned byte range `[0, 255]`.
[[nodiscard]] AlVal xal_u8_val_safe_p(auto vexpr, auto vt) {
  const auto b = xal_expr_ibound(vexpr, vt);
  return ((!al_is_null(al_head(b))) &&
    (al_head(b) >= int64_t{0}) &&
    (!al_is_null(al_tail(b))) &&
    (al_tail(b) <= int64_t{255}));
}

/// Verifies that every operand of an arithmetic expression can safely convert to a runtime float value.
[[nodiscard]] AlVal xal_f32_args_safe_p(auto args, auto vt) {
  if (al_is_null(args)) {
    return true;
  } else if (al_truthy(xal_f32_val_safe_p(al_head(args), vt))) {
    return xal_f32_args_safe_p(al_tail(args), vt);
  } else {
    return nullptr;
  }
}

/// Checks that an expression is statically known numeric and trap-free so f32 conversion matches the Lean model.
[[nodiscard]] AlVal xal_f32_val_safe_p(auto vexpr, auto vt) {
  if (al_is_int(vexpr)) {
    return true;
  } else if (al_is_sym(vexpr)) {
    const auto k = al_get(vt, vexpr);
    return al_or(
      al_eq(k, al_sym("float")),
      [&]() -> AlVal {
        return al_or(
          (al_eq(k, al_sym("int")) && (!(al_truthy(xal_vt_is_exact_int_p(vt, vexpr))))),
          [&]() -> AlVal {
            return al_or(
              xal_vt_is_fix_p(vt, vexpr),
              [&]() -> AlVal {
                return ((!(al_is_null(al_head(xal_vt_get_ibound(vt, vexpr))))) ||
                  (!(al_is_null(al_tail(xal_vt_get_ibound(vt, vexpr))))));
              }
            );
          }
        );
      }
    );
  } else if (al_is_pair(vexpr) && al_truthy(xal_proper_list_p(vexpr)) && al_is_sym(al_head(vexpr))) {
    const auto hd = al_head(vexpr);
    const auto args = al_tail(vexpr);
    const auto alen = xal_proper_list_len(args);
    if (al_eq(hd, al_sym("+")) || al_eq(hd, al_sym("*"))) {
      return xal_f32_args_safe_p(args, vt);
    } else if (al_eq(hd, al_sym("-"))) {
      return al_and((alen >= int64_t{1}), [&]() -> AlVal { return xal_f32_args_safe_p(args, vt); });
    } else if (al_eq(hd, al_sym("/")) || al_eq(hd, al_sym("mod"))) {
      return al_and(
        (alen == int64_t{2}),
        [&]() -> AlVal {
          return al_and(
            xal_f32_val_safe_p(al_nth(int64_t{0}, args), vt),
            [&]() -> AlVal {
              return al_and(
                xal_f32_val_safe_p(al_nth(int64_t{1}, args), vt),
                [&]() -> AlVal {
                  return xal_div_divisor_safe_p(al_nth(int64_t{1}, args), vt, nullptr);
                }
              );
            }
          );
        }
      );
    } else if (al_eq(hd, al_sym("f32-vec-ref")) ||
      al_eq(hd, al_sym("i32-vec-ref")) ||
      al_eq(hd, al_sym("u8-vec-ref")) ||
      al_eq(hd, al_sym("i64-vec-ref")) ||
      al_eq(hd, al_sym("i32-vec-dot"))) {
      return xal_vec_safe_p(hd, args, vt);
    } else if ((al_eq(hd, al_sym("i32-vec-sum")) || al_eq(hd, al_sym("i32-vec-len"))) &&
      (alen == int64_t{1})) {
      return (al_is_sym(al_head(args)) && al_eq(al_get(vt, al_head(args)), al_sym("i32vec")));
    } else if ((al_eq(hd, al_sym("u8-vec-sum")) || al_eq(hd, al_sym("u8-vec-len"))) &&
      (alen == int64_t{1})) {
      return (al_is_sym(al_head(args)) && al_eq(al_get(vt, al_head(args)), al_sym("u8vec")));
    } else if ((al_eq(hd, al_sym("i64-vec-sum")) || al_eq(hd, al_sym("i64-vec-len"))) &&
      (alen == int64_t{1})) {
      return (al_is_sym(al_head(args)) && al_eq(al_get(vt, al_head(args)), al_sym("i64vec")));
    } else if (al_eq(hd, al_sym("f32-vec-len")) && (alen == int64_t{1})) {
      return (al_is_sym(al_head(args)) && al_eq(al_get(vt, al_head(args)), al_sym("f32vec")));
    } else if ((al_eq(hd, al_sym("len")) || al_eq(hd, al_sym("length"))) && (alen == int64_t{1})) {
      return true;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Validates that every element in a literal list fits the target typed vector's element domain.
/// A quoted list is data, never code: its elements must be numeric literals (`(+ 1 2)` there traps at runtime).
[[nodiscard]] AlVal xal_vec_elems_safe_p(auto kind, auto xs, auto vt, auto quoted) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto x = al_head(xs);
    const auto lit_ok = (al_is_null(quoted) || al_is_int(x) || (al_eq(kind, al_sym("f32")) && al_is_f64(x)));
    const auto ok = al_and(
      lit_ok,
      [&]() -> AlVal {
        return [&]() -> AlVal {
          if (al_eq(kind, al_sym("i64"))) {
            return xal_i64_val_safe_p(x, vt);
          } else if (al_eq(kind, al_sym("i32"))) {
            return xal_i32_val_safe_p(x, vt);
          } else if (al_eq(kind, al_sym("u8"))) {
            return xal_u8_val_safe_p(x, vt);
          } else {
            return xal_f32_val_safe_p(x, vt);
          }
        }();
      }
    );
    if (al_truthy(ok)) {
      return xal_vec_elems_safe_p(kind, al_tail(xs), vt, quoted);
    } else {
      return nullptr;
    }
  }
}

/// Proves a `*-vec-from-list` call uses a compile-time list within capacity whose elements cannot trap.
[[nodiscard]] AlVal xal_vec_from_list_safe_p(auto kind, auto lexpr, auto maxcap, auto vt) {
  return xal_let_ok_nil(
    elems(xal_literal_list_elems(lexpr))(),
    [&]() -> AlVal {
      const auto k = xal_proper_list_len(elems);
      return al_and(
        (k >= int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            (k <= maxcap),
            [&]() -> AlVal {
              return xal_vec_elems_safe_p(kind, elems, vt, xaln_tag_p(lexpr, al_sym("quote")));
            }
          );
        }
      );
    }()
  );
}

/// Is `isym < len(w)` known for some vector `w` proven to have the same length as `vexpr`?  This is
/// what discharges a symbolic length index: the entry precondition `(= (len b) (len a))` puts `a`
/// and `b` in the equal-length graph, so a bound proved against `a` also bounds `b`.
// local
[[nodiscard]] AlVal xal_vt_lt_vlen_via_eq_p(auto vt, auto isym, auto vexpr) {
  return xal_t12_lt_vlen_peer_p(xal_vt_get_list_k(vt, int64_t{5}), vt, isym, vexpr);
}

/// Scans the recorded `< length` facts for one whose vector shares a proven length with `vexpr`.
[[nodiscard]] AlVal xal_t12_lt_vlen_peer_p(auto pairs, auto vt, auto isym, auto vexpr) {
  if (al_is_null(pairs)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(pairs)), isym) &&
    al_truthy(xal_vec_same_len_p(al_tail(al_head(pairs)), vexpr, vt))) {
    return true;
  } else {
    return xal_t12_lt_vlen_peer_p(al_tail(pairs), vt, isym, vexpr);
  }
}

/// Proves a vector index satisfies `0 <= idx < len(v)` via interval bounds or symbolic `< vlen` facts.
[[nodiscard]] AlVal xal_vec_idx_safe_p(auto vexpr, auto iexpr, auto vt) {
  const auto ib = xal_expr_ibound(iexpr, vt);
  const auto rg = xal_vec_known_len_range(vexpr, vt);
  const auto ml = al_head(rg);
  if ((!al_is_null(al_head(ib))) &&
    (al_head(ib) >= int64_t{0}) &&
    (!al_is_null(al_tail(ib))) &&
    (al_tail(ib) < ml)) {
    return true;
  } else if (al_is_sym(iexpr)) {
    const auto vsym = xal_vec_base_sym(vexpr, vt);
    const auto lsym = xal_vec_expr_len_sym(vexpr, vt);
    return al_and(
      (!al_is_null(al_head(ib))),
      [&]() -> AlVal {
        return al_and(
          (al_head(ib) >= int64_t{0}),
          [&]() -> AlVal {
            return al_or(
              al_and((!al_is_null(vsym)), [&]() -> AlVal { return xal_vt_is_lt_vlen_p(vt, iexpr, vsym); }),
              [&]() -> AlVal {
                return al_or(
                  al_and((!al_is_null(lsym)), [&]() -> AlVal { return xal_vt_is_lt_vlen_p(vt, iexpr, lsym); }),
                  [&]() -> AlVal {
                    return al_and(
                      (!al_is_null(vsym)),
                      [&]() -> AlVal {
                        return xal_vt_lt_vlen_via_eq_p(vt, iexpr, vsym);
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
  } else {
    return nullptr;
  }
}

/// Proves a `u8-vec-find` start offset satisfies `0 <= start <= len(v)` so it cannot trigger an OOB trap.
[[nodiscard]] AlVal xal_vec_start_safe_p(auto vexpr, auto sexpr, auto vt) {
  const auto sb = xal_expr_ibound(sexpr, vt);
  const auto rg = xal_vec_known_len_range(vexpr, vt);
  const auto ml = al_head(rg);
  if ((!al_is_null(al_head(sb))) &&
    (al_head(sb) >= int64_t{0}) &&
    (!al_is_null(al_tail(sb))) &&
    (al_tail(sb) <= ml)) {
    return true;
  } else if (al_is_sym(sexpr)) {
    const auto vsym = xal_vec_base_sym(vexpr, vt);
    const auto lsym = xal_vec_expr_len_sym(vexpr, vt);
    return al_and(
      (!al_is_null(al_head(sb))),
      [&]() -> AlVal {
        return al_and(
          (al_head(sb) >= int64_t{0}),
          [&]() -> AlVal {
            return al_or(
              al_and((!al_is_null(vsym)), [&]() -> AlVal { return xal_vt_is_le_vlen_p(vt, sexpr, vsym); }),
              [&]() -> AlVal {
                return al_and((!al_is_null(lsym)), [&]() -> AlVal { return xal_vt_is_le_vlen_p(vt, sexpr, lsym); });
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

/// Lists typed-vector primitives that require static bounds, domain, or equal-length proofs before typed lowering.
[[nodiscard]] AlVal xal_vec_safe_op_p(auto hd) {
  return (al_eq(hd, al_sym("i64-vec-make")) ||
    al_eq(hd, al_sym("i64-vec-from-list")) ||
    al_eq(hd, al_sym("i64-vec-ref")) ||
    al_eq(hd, al_sym("i64-vec-set")) ||
    al_eq(hd, al_sym("i32-vec-make")) ||
    al_eq(hd, al_sym("i32-vec-from-list")) ||
    al_eq(hd, al_sym("i32-vec-ref")) ||
    al_eq(hd, al_sym("i32-vec-set")) ||
    al_eq(hd, al_sym("i32-vec-add")) ||
    al_eq(hd, al_sym("i32-vec-dot")) ||
    al_eq(hd, al_sym("u8-vec-make")) ||
    al_eq(hd, al_sym("u8-vec-from-list")) ||
    al_eq(hd, al_sym("u8-vec-ref")) ||
    al_eq(hd, al_sym("u8-vec-set")) ||
    al_eq(hd, al_sym("u8-vec-find")) ||
    al_eq(hd, al_sym("f32-vec-make")) ||
    al_eq(hd, al_sym("f32-vec-from-list")) ||
    al_eq(hd, al_sym("f32-vec-ref")) ||
    al_eq(hd, al_sym("f32-vec-set")) ||
    al_eq(hd, al_sym("f32-vec-add")) ||
    al_eq(hd, al_sym("f32-vec-dot")) ||
    al_eq(hd, al_sym("f32-vec-scale")));
}

/// Dispatches static trap-freedom proofs (capacity, bounds, element domain, equal length) for typed-vector ops.
[[nodiscard]] AlVal xal_vec_safe_p(auto op, auto args, auto vt) {
  const auto alen = xal_proper_list_len(args);
  if (al_eq(op, al_sym("i64-vec-make")) && (alen == int64_t{2})) {
    return al_and(
      xal_vec_len_arg_safe_p(al_nth(int64_t{0}, args), xal_i64vec_max_len(), vt),
      [&]() -> AlVal {
        return xal_i64_val_safe_p(al_nth(int64_t{1}, args), vt);
      }
    );
  } else if (al_eq(op, al_sym("i64-vec-from-list")) && (alen == int64_t{1})) {
    return xal_vec_from_list_safe_p(
      al_sym("i64"),
      al_nth(int64_t{0}, args),
      xal_i64vec_max_len(),
      vt
    );
  } else if (al_eq(op, al_sym("i64-vec-ref")) && (alen == int64_t{2})) {
    return xal_vec_idx_safe_p(al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), vt);
  } else if (al_eq(op, al_sym("i64-vec-set")) && (alen == int64_t{3})) {
    return al_and(
      xal_vec_idx_safe_p(al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), vt),
      [&]() -> AlVal {
        return xal_i64_val_safe_p(al_nth(int64_t{2}, args), vt);
      }
    );
  } else if (al_eq(op, al_sym("i32-vec-make")) && (alen == int64_t{2})) {
    return al_and(
      xal_vec_len_arg_safe_p(al_nth(int64_t{0}, args), xal_i32vec_max_len(), vt),
      [&]() -> AlVal {
        return xal_i32_val_safe_p(al_nth(int64_t{1}, args), vt);
      }
    );
  } else if (al_eq(op, al_sym("i32-vec-from-list")) && (alen == int64_t{1})) {
    return xal_vec_from_list_safe_p(
      al_sym("i32"),
      al_nth(int64_t{0}, args),
      xal_i32vec_max_len(),
      vt
    );
  } else if (al_eq(op, al_sym("i32-vec-ref")) && (alen == int64_t{2})) {
    return xal_vec_idx_safe_p(al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), vt);
  } else if (al_eq(op, al_sym("i32-vec-set")) && (alen == int64_t{3})) {
    return al_and(
      xal_vec_idx_safe_p(al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), vt),
      [&]() -> AlVal {
        return xal_i32_val_safe_p(al_nth(int64_t{2}, args), vt);
      }
    );
  } else if ((al_eq(op, al_sym("i32-vec-add")) || al_eq(op, al_sym("i32-vec-dot"))) &&
    (alen == int64_t{2})) {
    return xal_vec_same_len_p(al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), vt);
  } else if (al_eq(op, al_sym("u8-vec-make")) && (alen == int64_t{2})) {
    return al_and(
      xal_vec_len_arg_safe_p(al_nth(int64_t{0}, args), xal_u8vec_max_len(), vt),
      [&]() -> AlVal {
        return xal_u8_val_safe_p(al_nth(int64_t{1}, args), vt);
      }
    );
  } else if (al_eq(op, al_sym("u8-vec-from-list")) && (alen == int64_t{1})) {
    return xal_vec_from_list_safe_p(
      al_sym("u8"),
      al_nth(int64_t{0}, args),
      xal_u8vec_max_len(),
      vt
    );
  } else if (al_eq(op, al_sym("u8-vec-ref")) && (alen == int64_t{2})) {
    return xal_vec_idx_safe_p(al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), vt);
  } else if (al_eq(op, al_sym("u8-vec-set")) && (alen == int64_t{3})) {
    return al_and(
      xal_vec_idx_safe_p(al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), vt),
      [&]() -> AlVal {
        return xal_u8_val_safe_p(al_nth(int64_t{2}, args), vt);
      }
    );
  } else if (al_eq(op, al_sym("u8-vec-find")) && (alen == int64_t{3})) {
    return al_and(
      xal_u8_val_safe_p(al_nth(int64_t{1}, args), vt),
      [&]() -> AlVal {
        return xal_vec_start_safe_p(al_nth(int64_t{0}, args), al_nth(int64_t{2}, args), vt);
      }
    );
  } else if (al_eq(op, al_sym("f32-vec-make")) && (alen == int64_t{2})) {
    return al_and(
      xal_vec_len_arg_safe_p(al_nth(int64_t{0}, args), xal_f32vec_max_len(), vt),
      [&]() -> AlVal {
        return xal_f32_val_safe_p(al_nth(int64_t{1}, args), vt);
      }
    );
  } else if (al_eq(op, al_sym("f32-vec-from-list")) && (alen == int64_t{1})) {
    return xal_vec_from_list_safe_p(
      al_sym("f32"),
      al_nth(int64_t{0}, args),
      xal_f32vec_max_len(),
      vt
    );
  } else if (al_eq(op, al_sym("f32-vec-ref")) && (alen == int64_t{2})) {
    return xal_vec_idx_safe_p(al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), vt);
  } else if (al_eq(op, al_sym("f32-vec-set")) && (alen == int64_t{3})) {
    return al_and(
      xal_vec_idx_safe_p(al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), vt),
      [&]() -> AlVal {
        return xal_f32_val_safe_p(al_nth(int64_t{2}, args), vt);
      }
    );
  } else if ((al_eq(op, al_sym("f32-vec-add")) || al_eq(op, al_sym("f32-vec-dot"))) &&
    (alen == int64_t{2})) {
    return xal_vec_same_len_p(al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), vt);
  } else if (al_eq(op, al_sym("f32-vec-scale")) && (alen == int64_t{2})) {
    return xal_f32_val_safe_p(al_nth(int64_t{1}, args), vt);
  } else {
    return nullptr;
  }
}

/// Alias delegating typed-vector safety checks to `xal-vec-safe-p`.
[[nodiscard]] AlVal xal_i64vec_safe_p(auto op, auto args, auto vt) {
  return xal_vec_safe_p(op, args, vt);
}

/// Typed Native Emitter (<name>_typed for pure scalar, struct & ADT functions)
/// Converts all declared parameter types of a function into internal kinds, failing if any parameter is untyped/opaque.
[[nodiscard]] AlVal xal_typed_param_kinds(auto ptypes, auto smap, auto dmap, auto acc) {
  if (al_is_null(ptypes)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto k = xal_type_kind(al_head(ptypes), smap, dmap);
    if (al_is_null(k)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_typed_param_kinds(al_tail(ptypes), smap, dmap, al_cons(k, acc));
    }
  }
}

/// Zips generic type parameter names with instantiated kind arguments into a substitution map.
[[nodiscard]] AlVal xal_make_tp_env(auto tps, auto ks, auto acc) {
  if (al_is_null(tps) || al_is_null(ks)) {
    return acc;
  } else {
    return xal_make_tp_env(al_tail(tps), al_tail(ks), al_put(acc, al_head(tps), al_head(ks)));
  }
}

/// Resolves a list of field types under a generic type-parameter map into concrete internal kinds.
[[nodiscard]] AlVal xal_field_kinds_list_in(auto ftypes, auto tp_env, auto smap, auto dmap, auto acc) {
  if (al_is_null(ftypes)) {
    return al_reverse(acc);
  } else {
    return xal_field_kinds_list_in(
      al_tail(ftypes),
      tp_env,
      smap,
      dmap,
      al_cons(xal_field_type_kind_in(al_head(ftypes), tp_env, smap, dmap), acc)
    );
  }
}

/// Monomorphic wrapper resolving a struct or variant's field types into internal kinds.
[[nodiscard]] AlVal xal_field_kinds_list(auto ftypes, auto smap, auto dmap, auto acc) {
  return xal_field_kinds_list_in(ftypes, nullptr, smap, dmap, acc);
}

/// Unifies parallel lists of generic field type templates and actual argument kinds to infer type parameters.
[[nodiscard]] AlVal xal_unify_typelist(auto fts, auto aks, auto tps, auto tp_env, auto smap, auto dmap) {
  if (al_is_null(fts) && al_is_null(aks)) {
    return al_cons(true, tp_env);
  } else if (al_is_null(fts) || al_is_null(aks)) {
    return al_cons(nullptr, nullptr);
  } else {
    return xal_let_ok(
      (r(xal_unify_type_term(al_head(fts), al_head(aks), tps, tp_env, smap, dmap)))(),
      xal_unify_typelist(al_tail(fts), al_tail(aks), tps, r, smap, dmap)
    );
  }
}

/// Unifies one generic type expression against an inferred argument kind, extending or checking `tp-env`.
[[nodiscard]] AlVal xal_unify_type_term(auto ft, auto arg_k, auto tps, auto tp_env, auto smap, auto dmap) {
  if (al_truthy(xal_t14_ref_type_p(ft))) {
    const auto rk = xal_t14_ref_kind(ft, tp_env, smap, dmap);
    if (al_is_null(rk)) {
      return xal_unify_type_term(al_head(al_tail(ft)), arg_k, tps, tp_env, smap, dmap);
    } else if (al_truthy(xal_kind_boundary_ok_p(arg_k, xal_t14_value_kind(rk), true))) {
      return al_cons(true, tp_env);
    } else {
      return al_cons(nullptr, nullptr);
    }
  } else if (al_is_sym(ft) && (!(al_is_null(al_member(ft, tps))))) {
    if (al_has(tp_env, ft)) {
      if (al_equal(al_get(tp_env, ft), arg_k)) {
        return al_cons(true, tp_env);
      } else {
        return al_cons(nullptr, nullptr);
      }
    } else {
      return al_cons(true, al_put(tp_env, ft, arg_k));
    }
  } else if (al_is_pair(ft) && al_truthy(xal_proper_list_p(ft)) && al_is_sym(al_head(ft))) {
    const auto hs = al_string_downcase(al_str(al_head(ft)));
    const auto fargs = al_tail(ft);
    if (al_equal(hs, "list") &&
      (xal_proper_list_len(fargs) == int64_t{1}) &&
      al_truthy(xal_list_kind_p(arg_k))) {
      return xal_unify_type_term(al_head(fargs), al_head(al_tail(arg_k)), tps, tp_env, smap, dmap);
    } else if (al_is_pair(arg_k) &&
      (al_truthy(xaln_tag_p(arg_k, al_sym("data"))) ||
        al_truthy(xaln_tag_p(arg_k, al_sym("struct")))) &&
      al_truthy(xaln_tag_p(ft, al_head(al_tail(arg_k))))) {
      const auto nm = al_head(al_tail(arg_k));
      const auto all_ps = [&]() -> AlVal {
        if (al_truthy(xaln_tag_p(arg_k, al_sym("data"))) && (!al_is_null(dmap)) && al_has(dmap, nm)) {
          return xal_darec_all_params(al_get(dmap, nm));
        } else if (al_truthy(xaln_tag_p(arg_k, al_sym("struct"))) && (!al_is_null(smap)) && al_has(smap, nm)) {
          return xal_srec_all_params(al_get(smap, nm));
        } else {
          return nullptr;
        }
      }();
      const auto vfargs = al_if(((!al_is_null(all_ps)) && (xal_proper_list_len(fargs) == xal_proper_list_len(all_ps))), [&]() { return xal_filter_type_args(fargs, all_ps, nullptr); }, [&]() { return fargs; });
      if (xal_proper_list_len(vfargs) == xal_proper_list_len(xal_kind_targs(arg_k))) {
        return xal_unify_typelist(vfargs, xal_kind_targs(arg_k), tps, tp_env, smap, dmap);
      } else {
        return al_cons(nullptr, nullptr);
      }
    } else {
      return al_cons(nullptr, nullptr);
    }
  } else {
    const auto fk = xal_field_type_kind_in(ft, nullptr, smap, dmap);
    if (al_equal(fk, arg_k)) {
      return al_cons(true, tp_env);
    } else {
      return al_cons(nullptr, nullptr);
    }
  }
}

/// Materializes the ordered list of inferred type arguments once unification has bound every type parameter.
[[nodiscard]] AlVal xal_resolve_targs_from_map(auto tps, auto tp_env, auto acc) {
  if (al_is_null(tps)) {
    return al_cons(true, al_reverse(acc));
  } else if (!(al_has(tp_env, al_head(tps)))) {
    return al_cons(nullptr, nullptr);
  } else {
    return xal_resolve_targs_from_map(
      al_tail(tps),
      tp_env,
      al_cons(al_get(tp_env, al_head(tps)), acc)
    );
  }
}

/// Type-checks constructor arguments while unifying polymorphic type parameters left-to-right for typed emission
/// (an unvalidated argument unifies by its shape; generic payloads are read back as unvalidated).
[[nodiscard]] AlVal xal_typed_infer_ctor_args(auto args, auto ftypes, auto tps, auto tp_env, auto vt, auto tsigs, auto tenv, auto astrs) {
  if (al_is_null(args) && al_is_null(ftypes)) {
    return al_cons(true, al_cons(tp_env, al_reverse(astrs)));
  } else if (al_is_null(args) || al_is_null(ftypes)) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto ft = al_head(ftypes);
    const auto ref = al_if(al_truthy(xal_t14_ref_type_p(ft)), [&]() { return xal_t14_ref_kind(ft, tp_env, xal_tenv_smap(tenv), xal_tenv_dmap(tenv)); }, [&]() { return nullptr; });
    const auto ek = al_if((al_is_sym(ft) && al_truthy(al_member(ft, tps)) && al_has(tp_env, ft)), [&]() { return al_get(tp_env, ft); }, [&]() { return nullptr; });
    const auto ar = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, ek);
    if (al_is_null(ar)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_let_ok_or(
        xal_fail_cons,
        (ur(
          xal_unify_type_term(
            ft,
            xal_strip_utd(al_head(ar)),
            tps,
            tp_env,
            xal_tenv_smap(tenv),
            xal_tenv_dmap(tenv)
          )
        ))(),
        xal_typed_infer_ctor_args(
          al_tail(args),
          al_tail(ftypes),
          tps,
          ur,
          vt,
          tsigs,
          tenv,
          al_cons(xal_t14_pack(ref, al_tail(ar)), astrs)
        )
      );
    }
  }
}

/// Type-checks constructor arguments inside contract terms while unifying generic type parameters (by shape).
[[nodiscard]] AlVal xal_contract_infer_ctor_args(auto args, auto ftypes, auto tps, auto tp_env, auto vt, auto tsigs, auto tenv, auto astrs) {
  if (al_is_null(args) && al_is_null(ftypes)) {
    return al_cons(true, al_cons(tp_env, al_reverse(astrs)));
  } else if (al_is_null(args) || al_is_null(ftypes)) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto ft = al_head(ftypes);
    const auto ref = al_if(al_truthy(xal_t14_ref_type_p(ft)), [&]() { return xal_t14_ref_kind(ft, tp_env, xal_tenv_smap(tenv), xal_tenv_dmap(tenv)); }, [&]() { return nullptr; });
    const auto ek = al_if((al_is_sym(ft) && al_truthy(al_member(ft, tps)) && al_has(tp_env, ft)), [&]() { return al_get(tp_env, ft); }, [&]() { return nullptr; });
    const auto ar = xal_contract_term(al_head(args), vt, tsigs, tenv, ek);
    if (al_is_null(ar)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_let_ok_or(
        xal_fail_cons,
        (ur(
          xal_unify_type_term(
            ft,
            xal_strip_utd(al_head(ar)),
            tps,
            tp_env,
            xal_tenv_smap(tenv),
            xal_tenv_dmap(tenv)
          )
        ))(),
        xal_contract_infer_ctor_args(
          al_tail(args),
          al_tail(ftypes),
          tps,
          ur,
          vt,
          tsigs,
          tenv,
          al_cons(xal_t14_pack(ref, al_tail(ar)), astrs)
        )
      );
    }
  }
}

/// PROOF-1: the runtime never checks `bool` guards, so a bool-typed input (param, struct field,
/// data payload, list element) can hold ANY value; only its truthiness is meaningful.  Such values
/// get kind 'tbool (modelled as the Lean Bool "is truthy").  'tbool is accepted ONLY where a truth
/// test happens (if/cond/guard tests, and/or/not operands, contract props).  Every other use
/// (eq/equal, return, t/nil match patterns, stored results) fails the kind checks, i.e. fails closed.
/// Taints untrusted stored/input `bool` kinds into `'tbool` because the runtime does not enforce boolean tags.
[[nodiscard]] AlVal xal_taint_kind(auto k) {
  if (al_eq(k, al_sym("bool"))) {
    return al_sym("tbool");
  } else {
    return k;
  }
}

/// True for an unvalidated (utd . K) kind.
[[nodiscard]] AlVal xal_utd_p(auto k) {
  return al_and(al_is_pair(k), [&]() -> AlVal { return xaln_tag_p(k, al_sym("utd")); });
}

/// Strip a top-level unvalidated wrapper.
[[nodiscard]] AlVal xal_strip_utd(auto k) {
  if (al_truthy(xal_utd_p(k))) {
    return al_tail(k);
  } else {
    return k;
  }
}

/// Kind of a value read from an unchecked position (`bool` keeps the truthiness-only 'tbool taint).
[[nodiscard]] AlVal xal_utd_kind(auto k) {
  if (al_eq(k, al_sym("bool")) || al_eq(k, al_sym("tbool"))) {
    return al_sym("tbool");
  } else if (al_is_null(k) || al_eq(k, al_sym("aval")) || al_truthy(xal_utd_p(k))) {
    return k;
  } else {
    return al_cons(al_sym("utd"), k);
  }
}

/// True for an unvalidated int.
[[nodiscard]] AlVal xal_utd_int_p(auto k) {
  return al_and(xal_utd_p(k), [&]() -> AlVal { return al_eq(al_tail(k), al_sym("int")); });
}

/// May a value of kind `actual` flow where `expected` is required at a re-validating boundary? Exact kinds, an
/// unvalidated value of the expected (non-bool) kind, a truthiness-only bool where the receiver re-taints it, or a
/// closed symbol union into a closed symbol union, whose membership the receiver proves (xal-t12-symset-flow-ok-p).
[[nodiscard]] AlVal xal_kind_boundary_ok_p(auto actual, auto expected, auto allow_tbool) {
  return al_or(
    al_equal(actual, expected),
    [&]() -> AlVal {
      return al_or(
        al_and(
          xal_utd_p(actual),
          [&]() -> AlVal {
            return (al_equal(al_tail(actual), expected) && (!(al_eq(expected, al_sym("bool")))));
          }
        ),
        [&]() -> AlVal {
          return al_or(
            al_and(
              allow_tbool,
              [&]() -> AlVal {
                return (al_eq(actual, al_sym("tbool")) && al_eq(expected, al_sym("bool")));
              }
            ),
            [&]() -> AlVal {
              return al_or(
                xal_t12_symset_flow_ok_p(xal_strip_utd(actual), expected),
                [&]() -> AlVal {
                  return xal_t18_kind_flow_ok_p(xal_strip_utd(actual), expected);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Join of two branch kinds at a control-flow merge: equal kinds, K with (utd . K) -> (utd . K), the union of two
/// closed symbol unions; nil otherwise.
[[nodiscard]] AlVal xal_kind_join(auto a, auto b) {
  if (al_equal(a, b)) {
    return a;
  } else if (al_truthy(xal_utd_p(a)) && al_equal(al_tail(a), b)) {
    return a;
  } else if (al_truthy(xal_utd_p(b)) && al_equal(al_tail(b), a)) {
    return b;
  } else if (al_truthy(xal_t12_symset_kind_p(a)) && al_truthy(xal_t12_symset_kind_p(b))) {
    return xal_t12_symset_join(a, b);
  } else if (al_truthy(xal_t18_kind_flow_ok_p(a, b))) {
    return a;
  } else {
    return nullptr;
  }
}

/// Are two operand kinds admissible for an int arithmetic op or comparison? Both validated ints, or exactly one
/// unvalidated (non-fx only): the runtime raises "Expected integer" on a mixed int/float or non-number operand.
[[nodiscard]] AlVal xal_int_operand_pair_ok_p(auto ka, auto kb, auto is_fx) {
  return al_or(
    (al_eq(ka, al_sym("int")) && al_eq(kb, al_sym("int"))),
    [&]() -> AlVal {
      return al_and(
        (!al_truthy(is_fx)),
        [&]() -> AlVal {
          return al_or(
            al_and(al_eq(ka, al_sym("int")), [&]() -> AlVal { return xal_utd_int_p(kb); }),
            [&]() -> AlVal {
              return al_and(xal_utd_int_p(ka), [&]() -> AlVal { return al_eq(kb, al_sym("int")); });
            }
          );
        }
      );
    }
  );
}

/// Result kind of a non-fx int arithmetic op over operand kinds: a validated int when any operand is validated
/// (mixed int/float operands trap), else an unvalidated int (float + float does not trap).
[[nodiscard]] AlVal xal_int_arith_kind(auto ks) {
  if (al_is_null(al_member(al_sym("int"), ks))) {
    return al_cons(al_sym("utd"), al_sym("int"));
  } else {
    return al_sym("int");
  }
}

/// Left fold of the model-dependent aUtdInt over translated operands (runtime evaluation order).
[[nodiscard]] AlVal xal_utd_arith_fold(auto aop, auto items, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    return xal_utd_arith_fold(
      aop,
      al_tail(items),
      al_cat("(aUtdInt ", xal_lean_str(aop), " ", acc, " ", al_head(items), ")")
    );
  }
}

/// Lean term of an int arithmetic op over translated operands `rs` of kinds `ks`: exact Int arithmetic when any
/// operand is a validated int (a non-int operand traps there), else (F1) the model-dependent aUtdInt fold, since float op float
/// does not trap and an exact identity such as v - v = 0 would let a literal pattern or a proof see a wrong value.
[[nodiscard]] AlVal xal_int_arith_term(auto aop, auto ks, auto rs) {
  if (al_truthy(xal_utd_p(xal_int_arith_kind(ks)))) {
    return xal_utd_arith_fold(aop, al_tail(rs), al_head(rs));
  } else if (al_equal(aop, "Int.fdiv") || al_equal(aop, "Int.fmod")) {
    return al_cat("(", aop, " ", al_nth(int64_t{0}, rs), " ", al_nth(int64_t{1}, rs), ")");
  } else {
    return xal_fold_infix(aop, al_tail(rs), al_head(rs));
  }
}

/// Checks whether a typed expression result carries either a trusted `'bool` or truthiness-only `'tbool` kind.
[[nodiscard]] AlVal xal_boolish_p(auto r) {
  return al_and(
    (!al_is_null(r)),
    [&]() -> AlVal {
      return al_or(
        xaln_tag_p(r, al_sym("bool")),
        [&]() -> AlVal {
          return xaln_tag_p(r, al_sym("tbool"));
        }
      );
    }
  );
}

/// Lists operators and typed user functions guaranteed to return canonical runtime booleans (`t`/`nil`).
[[nodiscard]] AlVal xal_real_bool_head_p(auto hd, auto tsigs) {
  return (((!al_is_null(tsigs)) && al_has(tsigs, hd)) ||
    (!(al_is_null(al_member(hd, al_list(
      al_sym("eq"),
      al_sym("equal"),
      al_sym("not"),
      al_sym("null"),
      al_sym("pairp"),
      al_sym("has"),
      al_sym("map-has"),
      al_sym("and"),
      al_sym("or"),
      al_sym("if"),
      al_sym("cond"),
      al_sym("case"),
      al_sym("match"),
      al_sym("progn"),
      al_sym("with-arena"),
      al_sym("let"),
      al_sym("par-let"),
      al_sym("let*"),
      al_sym("->>"),
      al_sym("<"),
      al_sym("<="),
      al_sym(">"),
      al_sym(">="),
      al_sym("="),
      al_sym("fx<"),
      al_sym("fx<="),
      al_sym("fx>"),
      al_sym("fx>="),
      al_sym("fx=")
    ))))));
}

/// A bool-kind result of a call is only trusted (t/nil) for comparison/predicate/control forms and
/// calls to typed user functions; any other producer (accessor, list/vec getter, ...) is arbitrary.
[[nodiscard]] AlVal xal_taint_result(auto expr, auto tsigs, auto r) {
  if ((!al_is_null(r)) &&
    al_eq(al_head(r), al_sym("bool")) &&
    al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    (!(al_truthy(xal_real_bool_head_p(al_head(expr), tsigs))))) {
    return al_cons(al_sym("tbool"), al_tail(r));
  } else {
    return r;
  }
}

/// Tests whether every operand kind in a list is a trusted canonical `'bool` rather than `'tbool`.
[[nodiscard]] AlVal xal_kinds_all_real_p(auto ks) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_eq(al_head(ks), al_sym("bool"))) {
    return xal_kinds_all_real_p(al_tail(ks));
  } else {
    return nullptr;
  }
}

/// Returns the last element of a non-empty list of operand kinds (used for `and` result typing).
[[nodiscard]] AlVal xal_last_kind(auto ks) {
  if (al_is_null(al_tail(ks))) {
    return al_head(ks);
  } else {
    return xal_last_kind(al_tail(ks));
  }
}

/// and/or VALUE kind: (and ..) yields nil or its LAST operand; (or ..) yields its first truthy operand.
[[nodiscard]] AlVal xal_andor_kind(auto hd, auto ks) {
  if (al_is_null(ks)) {
    return al_sym("bool");
  } else if (al_eq(hd, al_sym("and"))) {
    return xal_last_kind(ks);
  } else if (al_truthy(xal_kinds_all_real_p(ks))) {
    return al_sym("bool");
  } else {
    return al_sym("tbool");
  }
}

/// Translates operands of `and`/`or` in typed mode, requiring every operand to be `'bool` or `'tbool`.
[[nodiscard]] AlVal xal_typed_bool_operands(auto args, auto vt, auto tsigs, auto tenv, auto ks, auto ss) {
  if (al_is_null(args)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(ks), al_reverse(ss)});
  } else {
    const auto r = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, al_sym("bool"));
    if (al_truthy(xal_boolish_p(r))) {
      return xal_typed_bool_operands(
        al_tail(args),
        vt,
        tsigs,
        tenv,
        al_cons(al_head(r), ks),
        al_cons(al_tail(r), ss)
      );
    } else {
      return al_cons(nullptr, nullptr);
    }
  }
}

/// Validates that every operand of a contract-level `and`/`or` is `'bool` or `'tbool`.
[[nodiscard]] AlVal xal_contract_bool_operands(auto args, auto vt, auto tsigs, auto tenv, auto ks) {
  if (al_is_null(args)) {
    return al_cons(true, al_reverse(ks));
  } else {
    const auto r = xal_contract_term(al_head(args), vt, tsigs, tenv, al_sym("bool"));
    if (al_truthy(xal_boolish_p(r))) {
      return xal_contract_bool_operands(al_tail(args), vt, tsigs, tenv, al_cons(al_head(r), ks));
    } else {
      return al_cons(nullptr, nullptr);
    }
  }
}

/// Seeds the typed companion's value tracker with parameter kinds (tainting `bool` -> `tbool`), marking a
/// 61-bit fixnum fact only for `i64`/`fixnum` parameters: an exact `int` parameter may hold a bigint, so it
/// is marked exact-int instead and never gains a wrap/trap assumption.
[[nodiscard]] AlVal xal_typed_bind_vars(auto params, auto kinds, auto ptypes, auto vt, auto allow_big) {
  if (al_is_null(params) || al_is_null(kinds)) {
    return vt;
  } else {
    const auto p = al_head(params);
    const auto pt = al_list_head_or(ptypes, nullptr);
    const auto k = xal_taint_kind(al_head(kinds));
    const auto vt1 = al_put(vt, p, k);
    const auto vt2 = [&]() -> AlVal {
      if (al_eq(k, al_sym("int")) && al_truthy(xal_int_exact_type_p(pt))) {
        return xal_vt_mark_exact_int(vt1, p);
      } else if (al_eq(k, al_sym("int")) && al_is_null(allow_big) && (!al_truthy(xal_int_exact_type_p(pt)))) {
        return xal_vt_mark_fix(vt1, p);
      } else {
        return vt1;
      }
    }();
    return xal_typed_bind_vars(
      al_tail(params),
      al_tail(kinds),
      al_if(al_is_pair(ptypes), [&]() { return al_tail(ptypes); }, [&]() { return nullptr; }),
      vt2,
      allow_big
    );
  }
}

/// Formats typed companion parameters as Lean `(__xal_var_x : LeanType)` binders.
[[nodiscard]] AlVal xal_fmt_typed_params_loop(auto params, auto kinds, auto acc) {
  if (al_is_null(params)) {
    return xal_join(al_reverse(acc), " ");
  } else {
    const auto tstr = xal_kind_lean_type(al_head(kinds));
    return xal_fmt_typed_params_loop(
      al_tail(params),
      al_tail(kinds),
      al_cons(al_cat("(", xal_lean_var(al_head(params)), " : ", tstr, ")"), acc)
    );
  }
}

/// Maps integer arithmetic operators to Lean infix symbols or `Int.fdiv`/`Int.fmod` helpers.
[[nodiscard]] AlVal xal_typed_arith_op(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("+"))) {
    return "+";
  } else if (al_equal(xar_case_k, al_sym("-"))) {
    return "-";
  } else if (al_equal(xar_case_k, al_sym("*"))) {
    return "*";
  } else if (al_equal(xar_case_k, al_sym("/"))) {
    return "Int.fdiv";
  } else if (al_equal(xar_case_k, al_sym("mod"))) {
    return "Int.fmod";
  } else {
    return nullptr;
  }
}

/// Maps numeric and fixnum comparison operators to Lean comparison operators.
[[nodiscard]] AlVal xal_typed_cmp_op(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("<"))) {
    return "<";
  } else if (al_equal(xar_case_k, al_sym("fx<"))) {
    return "<";
  } else if (al_equal(xar_case_k, al_sym("<="))) {
    return "<=";
  } else if (al_equal(xar_case_k, al_sym("fx<="))) {
    return "<=";
  } else if (al_equal(xar_case_k, al_sym(">"))) {
    return ">";
  } else if (al_equal(xar_case_k, al_sym("fx>"))) {
    return ">";
  } else if (al_equal(xar_case_k, al_sym(">="))) {
    return ">=";
  } else if (al_equal(xar_case_k, al_sym("fx>="))) {
    return ">=";
  } else if (al_equal(xar_case_k, al_sym("="))) {
    return "=";
  } else if (al_equal(xar_case_k, al_sym("fx="))) {
    return "=";
  } else {
    return nullptr;
  }
}

/// Translates a list of expressions in typed mode, optionally enforcing a uniform expected kind.
[[nodiscard]] AlVal xal_typed_expr_list(auto args, auto vt, auto tsigs, auto tenv, auto expected_k, auto acc) {
  if (al_is_null(args)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto r = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, expected_k);
    if (al_is_null(r) || ((!al_is_null(expected_k)) && (!(al_equal(al_head(r), expected_k))))) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_typed_expr_list(
        al_tail(args),
        vt,
        tsigs,
        tenv,
        expected_k,
        al_cons(al_tail(r), acc)
      );
    }
  }
}

/// Translates int-operator operands in typed mode: each must be an int or an unvalidated int (the result kind is
/// xal-int-arith-kind of the returned kinds) -> (cons t (cons kinds lean-strs)) | (cons nil nil).
[[nodiscard]] AlVal xal_int_args_typed(auto args, auto vt, auto tsigs, auto tenv, auto ks, auto ss) {
  if (al_is_null(args)) {
    return al_cons(true, al_cons(al_reverse(ks), al_reverse(ss)));
  } else {
    const auto r = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, al_sym("int"));
    if (al_is_null(r) ||
      (!(al_eq(al_head(r), al_sym("int")) || al_truthy(xal_utd_int_p(al_head(r)))))) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_int_args_typed(
        al_tail(args),
        vt,
        tsigs,
        tenv,
        al_cons(al_head(r), ks),
        al_cons(al_tail(r), ss)
      );
    }
  }
}

/// Translates call arguments against a typed callee's parameter kinds: exact kinds, or an unvalidated value the
/// callee's entry guard (or a constructor's field check) re-validates (xal-kind-boundary-ok-p).
[[nodiscard]] AlVal xal_typed_call_args(auto args, auto param_kinds, auto vt, auto tsigs, auto tenv, auto acc) {
  if (al_is_null(args) && al_is_null(param_kinds)) {
    return al_cons(true, al_reverse(acc));
  } else if (al_is_null(args) || al_is_null(param_kinds)) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto storage = al_head(param_kinds);
    const auto base = xal_t14_value_kind(storage);
    const auto r = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, base);
    if (al_is_null(r) || (!(al_truthy(xal_kind_boundary_ok_p(al_head(r), base, true))))) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_typed_call_args(
        al_tail(args),
        al_tail(param_kinds),
        vt,
        tsigs,
        tenv,
        al_cons(xal_t14_pack(storage, al_tail(r)), acc)
      );
    }
  }
}

/// Collects the set of symbols bound by a parallel `let` header so aliases do not capture shadowed names.
[[nodiscard]] AlVal xal_collect_let_bound_set(auto binds, auto acc) {
  if (al_is_null(binds)) {
    return acc;
  } else {
    const auto b = al_head(binds);
    if (al_is_pair(b) && (xal_proper_list_len(b) == int64_t{2})) {
      const auto vs = [&]() -> AlVal {
        if (al_is_sym(al_head(b))) {
          return al_head(b);
        } else if (al_is_pair(al_head(b)) && al_is_sym(al_head(al_head(b)))) {
          return al_head(al_head(b));
        } else {
          return nullptr;
        }
      }();
      return xal_collect_let_bound_set(
        al_tail(binds),
        al_if(al_is_null(vs), [&]() { return acc; }, [&]() { return al_put(acc, vs, true); })
      );
    } else {
      return xal_collect_let_bound_set(al_tail(binds), acc);
    }
  }
}

/// Extracts a parallel list of packed-vector exact lengths (`nil` or `N`) from a parameter type list.
// local
[[nodiscard]] AlVal xal_param_vlens_list(auto ptypes, auto acc) {
  if (al_is_null(ptypes)) {
    return al_reverse(acc);
  } else {
    return xal_param_vlens_list(
      al_tail(ptypes),
      al_cons(xal_packed_vec_type_len(al_head(ptypes)), acc)
    );
  }
}

/// Collects `(param . N)` pairs for parameters annotated with length-indexed packed numeric vectors.
// local
[[nodiscard]] AlVal xal_vlen_param_facts(auto params, auto ptypes, auto acc) {
  if (al_is_null(params) || al_is_null(ptypes)) {
    return al_reverse(acc);
  } else {
    const auto vl = xal_packed_vec_type_len(al_head(ptypes));
    return xal_vlen_param_facts(
      al_tail(params),
      al_tail(ptypes),
      al_if(al_is_null(vl), [&]() { return acc; }, [&]() { return al_cons(al_cons(al_head(params), vl), acc); })
    );
  }
}

/// Seeds exact vector lengths for length-indexed packed-vector parameters into `vt`.
// local
[[nodiscard]] AlVal xal_vt_mark_vlen_params(auto vfacts, auto vt) {
  if (al_is_null(vfacts)) {
    return vt;
  } else {
    return xal_vt_mark_vlen_params(
      al_tail(vfacts),
      xal_vt_mark_vlen_exact(vt, al_head(al_head(vfacts)), al_tail(al_head(vfacts)))
    );
  }
}

/// Emits auto-discharged `(_h_vlenN : x.length = K := by ...)` binders on `_typed` definitions.
// local
[[nodiscard]] AlVal xal_vlen_typed_binders(auto vfacts, auto idx, auto acc) {
  if (al_is_null(vfacts)) {
    return al_reverse(acc);
  } else {
    const auto vf = al_head(vfacts);
    const auto lv = xal_lean_var(al_head(vf));
    const auto nstr = al_str(al_tail(vf));
    return xal_vlen_typed_binders(
      al_tail(vfacts),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cat("(_h_vlen", al_str(idx), " : ", lv, ".length = ", nstr, " := by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega) | (simp_all [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega))"), acc)
    );
  }
}

/// Emits `(_h_vlenN : x.length = K)` hypothesis binders on `_spec` theorems.
// local
[[nodiscard]] AlVal xal_vlen_spec_binders(auto vfacts, auto idx, auto acc) {
  if (al_is_null(vfacts)) {
    return al_reverse(acc);
  } else {
    const auto vf = al_head(vfacts);
    const auto lv = xal_lean_var(al_head(vf));
    const auto nstr = al_str(al_tail(vf));
    return xal_vlen_spec_binders(
      al_tail(vfacts),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cat("(_h_vlen", al_str(idx), " : ", lv, ".length = ", nstr, ")"), acc)
    );
  }
}

/// Generates ordered `_h_vlen0`, `_h_vlen1`, ... hypothesis names passed from `_spec` to `_typed`.
// local
[[nodiscard]] AlVal xal_vlen_arg_names(auto vfacts, auto idx, auto acc) {
  if (al_is_null(vfacts)) {
    return al_reverse(acc);
  } else {
    return xal_vlen_arg_names(
      al_tail(vfacts),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cat("_h_vlen", al_str(idx)), acc)
    );
  }
}

/// Threads `let`/`let*` exact vector-length facts across bindings for return-length verification.
// local
[[nodiscard]] AlVal xal_exact_vlen_let_binds(auto binds, auto vt, auto vt_cur, auto tsigs, auto seq_p, auto bound_set) {
  if (al_is_null(binds)) {
    return vt_cur;
  } else {
    const auto b = al_head(binds);
    const auto lp = al_if((al_is_pair(b) && (xal_proper_list_len(b) == int64_t{2})), [&]() { return xal_let_lhs_parts(al_head(b)); }, [&]() { return nullptr; });
    if (al_is_null(lp)) {
      return vt_cur;
    } else {
      const auto vsym = al_at_c<0>(lp);
      const auto rhs = al_head(al_tail(b));
      const auto ev_vt = al_if(al_truthy(seq_p), [&]() { return vt_cur; }, [&]() { return vt; });
      const auto vt1 = xal_vt_clear_nz(vt_cur, vsym);
      const auto vt2 = xal_vt_bind_i64vec_info_in(vt1, vsym, rhs, ev_vt, bound_set);
      const auto ex = xal_expr_exact_vec_len(rhs, ev_vt, tsigs);
      const auto vt3 = al_if(al_is_null(ex), [&]() { return vt2; }, [&]() { return xal_vt_mark_vlen_exact(vt2, vsym, ex); });
      return xal_exact_vlen_let_binds(al_tail(binds), vt, vt3, tsigs, seq_p, bound_set);
    }
  }
}

/// Returns the statically verified exact length of a packed-vector expression, or nil if unknown.
// local
[[nodiscard]] AlVal xal_expr_exact_vec_len(auto expr, auto vt, auto tsigs) {
  if (al_is_sym(expr)) {
    return al_tail(xal_vec_known_len_range(expr, vt));
  } else if (al_is_pair(expr) && al_truthy(xal_proper_list_p(expr)) && al_is_sym(al_head(expr))) {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    const auto alen = xal_proper_list_len(args);
    if (((alen == int64_t{2}) && (!al_is_null(xal_vec_make_max(hd)))) ||
      ((alen == int64_t{1}) && (!al_is_null(xal_vec_from_list_max(hd))))) {
      return al_tail(xal_vec_known_len_range(expr, vt));
    } else if (((al_eq(hd, al_sym("i64-vec-set")) ||
          al_eq(hd, al_sym("i32-vec-set")) ||
          al_eq(hd, al_sym("u8-vec-set")) ||
          al_eq(hd, al_sym("f32-vec-set"))) &&
        (alen == int64_t{3})) ||
      (al_eq(hd, al_sym("f32-vec-scale")) && (alen == int64_t{2}))) {
      return xal_expr_exact_vec_len(al_head(args), vt, tsigs);
    } else if ((al_eq(hd, al_sym("i32-vec-add")) || al_eq(hd, al_sym("f32-vec-add"))) &&
      (alen == int64_t{2})) {
      const auto la = xal_expr_exact_vec_len(al_nth(int64_t{0}, args), vt, tsigs);
      const auto lb = xal_expr_exact_vec_len(al_nth(int64_t{1}, args), vt, tsigs);
      if ((!al_is_null(la)) && (!al_is_null(lb)) && (la == lb)) {
        return la;
      } else {
        return nullptr;
      }
    } else if (al_truthy(xal_t21c_vecx_op_p(hd))) {
      return xal_t21c_exact_vec_len(hd, args, vt, tsigs);
    } else if (al_eq(hd, al_sym("progn")) || al_eq(hd, al_sym("with-arena"))) {
      return xal_progn_exact_vec_len(args, vt, tsigs);
    } else if (al_eq(hd, al_sym("if")) && (alen == int64_t{3})) {
      const auto cond_e = al_nth(int64_t{0}, args);
      const auto lt = xal_expr_exact_vec_len(
        al_nth(int64_t{1}, args),
        xal_vt_add_nz_from_pred(cond_e, vt),
        tsigs
      );
      const auto lf = xal_expr_exact_vec_len(
        al_nth(int64_t{2}, args),
        xal_vt_add_nz_from_pred(al_list(al_sym("not"), cond_e), vt),
        tsigs
      );
      if ((!al_is_null(lt)) && (!al_is_null(lf)) && (lt == lf)) {
        return lt;
      } else {
        return nullptr;
      }
    } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let")) || al_eq(hd, al_sym("let*"))) &&
      (alen >= int64_t{2}) &&
      al_truthy(xal_proper_list_p(al_head(args)))) {
      const auto seq_p = al_eq(hd, al_sym("let*"));
      const auto bset = al_if(al_truthy(seq_p), [&]() { return nullptr; }, [&]() { return xal_collect_let_bound_set(al_head(args), AlMap{}); });
      const auto vt2 = xal_exact_vlen_let_binds(al_head(args), vt, vt, tsigs, seq_p, bset);
      return xal_progn_exact_vec_len(al_tail(args), vt2, tsigs);
    } else if ((!al_is_null(tsigs)) && al_has(tsigs, hd)) {
      const auto sig = al_get(tsigs, hd);
      const auto rvl = al_at_c<3>(sig);
      const auto pvlens = al_at_c<2>(sig);
      if ((!al_is_null(rvl)) && al_truthy(xal_call_vlens_ok_p(args, pvlens, vt, tsigs))) {
        return rvl;
      } else {
        return nullptr;
      }
    } else if (al_has(xal_vt_get_map_k(vt, int64_t{14}), hd)) {
      const auto ent = al_get(xal_vt_get_map_k(vt, int64_t{14}), hd);
      const auto rvl = al_head(ent);
      const auto pvlens = al_tail(ent);
      if ((!al_is_null(rvl)) && al_truthy(xal_call_vlens_ok_p(args, pvlens, vt, tsigs))) {
        return rvl;
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Returns the statically verified exact length of the final expression in a `progn` body, or nil.
// local
[[nodiscard]] AlVal xal_progn_exact_vec_len(auto exprs, auto vt, auto tsigs) {
  if (al_is_null(exprs)) {
    return nullptr;
  } else if (al_is_null(al_tail(exprs))) {
    return xal_expr_exact_vec_len(al_head(exprs), vt, tsigs);
  } else {
    return xal_progn_exact_vec_len(al_tail(exprs), vt, tsigs);
  }
}

/// Verifies that every call argument for a length-indexed callee parameter has the exact required length.
// local
[[nodiscard]] AlVal xal_call_vlens_ok_p(auto args, auto pvlens, auto vt, auto tsigs) {
  if (al_is_null(args) && al_is_null(pvlens)) {
    return true;
  } else if (al_is_null(args) || al_is_null(pvlens)) {
    return nullptr;
  } else if (al_is_null(al_head(pvlens))) {
    return xal_call_vlens_ok_p(al_tail(args), al_tail(pvlens), vt, tsigs);
  } else if (al_equal(xal_expr_exact_vec_len(al_head(args), vt, tsigs), al_head(pvlens))) {
    return xal_call_vlens_ok_p(al_tail(args), al_tail(pvlens), vt, tsigs);
  } else {
    return nullptr;
  }
}

/// Type-checks and translates `let`/`let*` bindings while propagating fix61, vector-length, and interval facts.
[[nodiscard]] AlVal xal_typed_let_binds_in(auto binds, auto vt, auto tsigs, auto tenv, auto seq_p, auto bound_set, auto pnames, auto vstrs, auto vt_cur) {
  if (al_is_null(binds)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(pnames), al_reverse(vstrs), vt_cur});
  } else {
    const auto b = al_head(binds);
    const auto lp = al_if((al_is_pair(b) && (xal_proper_list_len(b) == int64_t{2})), [&]() { return xal_let_lhs_parts(al_head(b)); }, [&]() { return nullptr; });
    if (!al_is_null(lp)) {
      const auto vsym = al_at_c<0>(lp);
      const auto has_ty = al_at_c<1>(lp);
      const auto vty = al_at_c<2>(lp);
      const auto req_vl = al_if(al_truthy(has_ty), [&]() { return xal_packed_vec_type_len(vty); }, [&]() { return nullptr; });
      const auto ek = al_if(al_is_null(has_ty), [&]() { return nullptr; }, [&]() { return xal_type_kind(vty, xal_tenv_smap(tenv), xal_tenv_dmap(tenv)); });
      if (al_truthy(has_ty) && al_is_null(ek)) {
        return al_cons(nullptr, nullptr);
      } else {
        const auto ev_vt = al_if(al_truthy(seq_p), [&]() { return vt_cur; }, [&]() { return vt; });
        const auto r = xal_typed_expr(al_head(al_tail(b)), ev_vt, tsigs, tenv, nullptr, ek);
        const auto rhs_vl = xal_expr_exact_vec_len(al_head(al_tail(b)), ev_vt, tsigs);
        if (al_is_null(r) ||
          ((!al_is_null(ek)) && (!(al_equal(al_head(r), ek)))) ||
          ((!al_is_null(req_vl)) && (!(al_equal(rhs_vl, req_vl))))) {
          return al_cons(nullptr, nullptr);
        } else {
          const auto vt1 = xal_vt_put_var(vt_cur, vsym, al_head(r));
          const auto vt1x = al_if((al_truthy(has_ty) && al_truthy(xal_int_exact_type_p(vty))), [&]() { return xal_vt_mark_exact_int(vt1, vsym); }, [&]() { return vt1; });
          const auto vt2a = [&]() -> AlVal {
            if (al_truthy(xaln_tag_p(r, al_sym("int"))) &&
              al_truthy(xal_fix61_expr_p(al_head(al_tail(b)), ev_vt))) {
              return xal_vt_mark_fix(vt1x, vsym);
            } else {
              return vt1x;
            }
          }();
          const auto vt2b = xal_vt_bind_i64vec_info_in(vt2a, vsym, al_head(al_tail(b)), ev_vt, bound_set);
          const auto vt2 = al_if(al_is_null(rhs_vl), [&]() { return vt2b; }, [&]() { return xal_vt_mark_vlen_exact(vt2b, vsym, rhs_vl); });
          return xal_typed_let_binds_in(
            al_tail(binds),
            vt,
            tsigs,
            tenv,
            seq_p,
            bound_set,
            al_cons(xal_lean_var(vsym), pnames),
            al_cons(al_tail(r), vstrs),
            vt2
          );
        }
      }
    } else {
      return al_cons(nullptr, nullptr);
    }
  }
}

/// Wrapper around `xal-typed-let-binds-in` computing the parallel bound-name set when not sequential.
[[nodiscard]] AlVal xal_typed_let_binds(auto binds, auto vt, auto tsigs, auto tenv, auto seq_p, auto pnames, auto vstrs, auto vt_cur) {
  const auto bound_set = al_if(al_truthy(seq_p), [&]() { return nullptr; }, [&]() { return xal_collect_let_bound_set(binds, AlMap{}); });
  return xal_typed_let_binds_in(binds, vt, tsigs, tenv, seq_p, bound_set, pnames, vstrs, vt_cur);
}

/// Emits sequential typed `let*` bindings as nested Lean `let` expressions.
[[nodiscard]] AlVal xal_typed_let_star_emit(auto pnames, auto vstrs, auto bstr) {
  if (al_is_null(pnames)) {
    return bstr;
  } else {
    return al_cat("(let ", al_head(pnames), " := ", al_head(vstrs), "; ", xal_typed_let_star_emit(al_tail(pnames), al_tail(vstrs), bstr), ")");
  }
}

/// Emits sequential typed `progn` expressions, discarding intermediate values with `let _ := ...;`.
[[nodiscard]] AlVal xal_typed_progn(auto exprs, auto vt, auto tsigs, auto tenv, auto expected_k) {
  if (al_is_null(exprs)) {
    return nullptr;
  } else if (al_is_null(al_tail(exprs))) {
    return xal_typed_expr(al_head(exprs), vt, tsigs, tenv, nullptr, expected_k);
  } else {
    const auto r1 = xal_typed_expr(al_head(exprs), vt, tsigs, tenv, nullptr, nullptr);
    const auto r2 = xal_typed_progn(al_tail(exprs), vt, tsigs, tenv, expected_k);
    if (al_is_null(r1) || al_is_null(r2)) {
      return nullptr;
    } else {
      return al_cons(al_head(r2), al_cat("(let _ := ", al_tail(r1), "; ", al_tail(r2), ")"));
    }
  }
}

/// Recognizes an unshadowed `t` branch in typed `cond` as the unconditional fallback.
[[nodiscard]] AlVal xal_typed_cond_default_p(auto test, auto vt, [[maybe_unused]] auto tenv) {
  return (al_eq(test, true) && (!(al_has(vt, test))));
}

/// Translates typed `cond` into Lean dependent `if _h : ...` chains while propagating branch refinements.
[[nodiscard]] AlVal xal_typed_cond(auto clauses, auto vt, auto tsigs, auto tenv, auto expected_k) {
  if (al_is_null(clauses)) {
    if ((!al_is_null(expected_k)) && al_truthy(xal_list_kind_p(expected_k))) {
      return al_cons(expected_k, al_cat("([] : ", xal_kind_lean_type(expected_k), ")"));
    } else if (al_eq(expected_k, al_sym("bool"))) {
      return al_cons(al_sym("bool"), "false");
    } else {
      return nullptr;
    }
  } else {
    const auto cl = al_head(clauses);
    if (!(al_is_pair(cl) && al_truthy(xal_proper_list_p(cl)))) {
      return nullptr;
    } else {
      const auto test = al_head(cl);
      const auto body = al_tail(cl);
      const auto is_default = xal_typed_cond_default_p(test, vt, tenv);
      const auto vt_then = al_if(al_truthy(is_default), [&]() { return vt; }, [&]() { return xal_vt_add_nz_from_pred(test, vt); });
      const auto rb0 = [&]() -> AlVal {
        if (al_is_null(body) && al_truthy(is_default)) {
          if (al_is_null(expected_k) || al_eq(expected_k, al_sym("bool"))) {
            return al_cons(al_sym("bool"), "true");
          } else {
            return nullptr;
          }
        } else if (al_is_null(body)) {
          return xal_typed_expr(test, vt, tsigs, tenv, nullptr, expected_k);
        } else {
          return xal_typed_progn(body, vt_then, tsigs, tenv, expected_k);
        }
      }();
      if (al_truthy(is_default)) {
        return rb0;
      } else {
        const auto rc = xal_typed_expr(test, vt, tsigs, tenv, true, al_sym("bool"));
        const auto vt_else = xal_vt_add_nz_from_pred(al_list(al_sym("not"), test), vt);
        const auto exp_rest = [&]() -> AlVal {
          if (!al_is_null(expected_k)) {
            return expected_k;
          } else if (al_is_null(rb0)) {
            return nullptr;
          } else {
            return al_head(rb0);
          }
        }();
        const auto rr = xal_typed_cond(al_tail(clauses), vt_else, tsigs, tenv, exp_rest);
        const auto rb = [&]() -> AlVal {
          if (al_is_null(rb0) && (!al_is_null(rr)) && al_is_null(expected_k)) {
            if (al_is_null(body)) {
              return xal_typed_expr(test, vt, tsigs, tenv, nullptr, al_head(rr));
            } else {
              return xal_typed_progn(body, vt_then, tsigs, tenv, al_head(rr));
            }
          } else {
            return rb0;
          }
        }();
        if ((!al_is_null(rc)) &&
          al_truthy(xal_boolish_p(rc)) &&
          (!al_is_null(rb)) &&
          (!al_is_null(rr)) &&
          (!(al_is_null(xal_kind_join(al_head(rb), al_head(rr)))))) {
          return al_cons(xal_kind_join(al_head(rb), al_head(rr)), al_cat("(if _h : ", al_tail(rc), " then ", al_tail(rb), " else ", al_tail(rr), ")"));
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Translates one typed `case` datum literal against validated scalar scrutinee kind `sk` (`'int`, `'str`, or `'bool`).
[[nodiscard]] AlVal xal_typed_case_one_key(auto k, auto svar, auto sk) {
  if (al_truthy(xal_t12_symish_p(sk)) && al_truthy(xal_t12_sym_ok_p(k))) {
    return al_cat("(", svar, " = (AVal.sym ", xal_lean_str(al_str(k)), "))");
  } else if (al_eq(sk, al_sym("int")) && al_is_int(k) && al_truthy(xal_safe_const_for_cmp(k, nullptr))) {
    return al_cat("(", svar, " = ", al_if((k < int64_t{0}), [&]() { return al_cat("(", al_str(k), " : Int)"); }, [&]() { return al_cat("(", al_str(k), " : Int)"); }), ")");
  } else if (al_eq(sk, al_sym("str")) && al_is_str(k)) {
    return al_cat("(", svar, " = ", xal_lean_bytes(k), ")");
  } else if (al_eq(sk, al_sym("bool")) && (al_is_null(k) || al_eq(k, true))) {
    return al_cat("(", svar, " = ", (al_is_null(k) ? "false" : "true"), ")");
  } else {
    return nullptr;
  }
}

/// Builds a Lean `∨`-disjunction matching `svar` against every datum in `ks` (or nil on type mismatch).
[[nodiscard]] AlVal xal_typed_case_keys_cond(auto ks, auto svar, auto sk, auto acc) {
  if (al_is_null(ks)) {
    const auto xs = al_reverse(acc);
    if (al_is_null(xs)) {
      return nullptr;
    } else {
      return xal_fold_infix("∨", al_tail(xs), al_head(xs));
    }
  } else {
    const auto c = xal_typed_case_one_key(al_head(ks), svar, sk);
    if (al_is_null(c)) {
      return nullptr;
    } else {
      return xal_typed_case_keys_cond(al_tail(ks), svar, sk, al_cons(c, acc));
    }
  }
}

/// Translates typed `case` clauses sequentially into Lean dependent `if _h : ...` chains with int refinements.
[[nodiscard]] AlVal xal_typed_case_clauses(auto clauses, auto svar, auto sref, auto sk, auto vt, auto tsigs, auto tenv, auto expected_k) {
  if (al_is_null(clauses)) {
    if ((!al_is_null(expected_k)) && al_truthy(xal_list_kind_p(expected_k))) {
      return al_cons(expected_k, al_cat("([] : ", xal_kind_lean_type(expected_k), ")"));
    } else if (al_eq(expected_k, al_sym("bool"))) {
      return al_cons(al_sym("bool"), "false");
    } else {
      return nullptr;
    }
  } else {
    const auto cl = al_head(clauses);
    const auto keys = al_head(cl);
    const auto body = al_tail(cl);
    if (al_eq(keys, al_sym("else")) || al_eq(keys, true)) {
      return xal_typed_progn(body, vt, tsigs, tenv, expected_k);
    } else if (al_is_null(keys)) {
      return xal_typed_case_clauses(al_tail(clauses), svar, sref, sk, vt, tsigs, tenv, expected_k);
    } else {
      const auto klist = al_if((al_is_pair(keys) && al_truthy(xal_proper_list_p(keys))), [&]() { return keys; }, [&]() { return al_list(keys); });
      const auto cstr = xal_typed_case_keys_cond(klist, svar, sk, nullptr);
      if (al_is_null(cstr)) {
        return nullptr;
      } else {
        const auto single_int = (al_eq(sk, al_sym("int")) &&
          al_is_sym(sref) &&
          al_is_null(al_tail(klist)) &&
          al_is_int(al_head(klist)));
        const auto vt_then = al_if(al_truthy(single_int), [&]() { return xal_vt_add_nz_from_pred(al_list(al_sym("="), sref, al_head(klist)), vt); }, [&]() { return vt; });
        const auto vt_else = [&]() -> AlVal {
          if (al_truthy(single_int)) {
            return xal_vt_add_nz_from_pred(
              al_list(al_sym("not"), al_list(al_sym("="), sref, al_head(klist))),
              vt
            );
          } else {
            return vt;
          }
        }();
        const auto rb0 = xal_typed_progn(body, vt_then, tsigs, tenv, expected_k);
        const auto exp_rest = [&]() -> AlVal {
          if (!al_is_null(expected_k)) {
            return expected_k;
          } else if (al_is_null(rb0)) {
            return nullptr;
          } else {
            return al_head(rb0);
          }
        }();
        const auto rr = xal_typed_case_clauses(al_tail(clauses), svar, sref, sk, vt_else, tsigs, tenv, exp_rest);
        const auto rb = al_if((al_is_null(rb0) && (!al_is_null(rr)) && al_is_null(expected_k)), [&]() { return xal_typed_progn(body, vt_then, tsigs, tenv, al_head(rr)); }, [&]() { return rb0; });
        if ((!al_is_null(rb)) &&
          (!al_is_null(rr)) &&
          (!(al_is_null(xal_kind_join(al_head(rb), al_head(rr)))))) {
          return al_cons(xal_kind_join(al_head(rb), al_head(rr)), al_cat("(if _h : ", cstr, " then ", al_tail(rb), " else ", al_tail(rr), ")"));
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Translates a typed `case` expression over a validated scalar scrutinee (`int`, `str`, or `bool`) into Lean.
[[nodiscard]] AlVal xal_typed_case(auto scrut, auto clauses, auto vt, auto tsigs, auto tenv, auto expected_k) {
  if (al_is_null(clauses) || (!(al_truthy(xal_valid_case_clauses_p(clauses, nullptr))))) {
    return nullptr;
  } else {
    const auto rs = xal_typed_expr(scrut, vt, tsigs, tenv, nullptr, nullptr);
    if (al_is_null(rs)) {
      return nullptr;
    } else {
      const auto sk = al_head(rs);
      if (!(al_eq(sk, al_sym("int")) ||
        al_eq(sk, al_sym("str")) ||
        al_eq(sk, al_sym("bool")) ||
        al_truthy(xal_t12_symish_p(sk)))) {
        return nullptr;
      } else {
        const auto use_let = (!(al_is_sym(scrut) && al_has(vt, scrut)));
        const auto svar = al_if(al_truthy(use_let), [&]() { return "__xal_tc"; }, [&]() { return al_tail(rs); });
        const auto sref = al_if(al_truthy(use_let), [&]() { return nullptr; }, [&]() { return scrut; });
        const auto cls2 = al_if(al_is_sym(scrut), [&]() { return xal_t12_case_exhaustive_else(clauses, sk); }, [&]() { return clauses; });
        const auto res = xal_typed_case_clauses(cls2, svar, sref, sk, vt, tsigs, tenv, expected_k);
        if (al_is_null(res)) {
          return nullptr;
        } else if (al_truthy(use_let)) {
          return al_cons(al_head(res), al_cat("(let __xal_tc := ", al_tail(rs), "; ", al_tail(res), ")"));
        } else {
          return res;
        }
      }
    }
  }
}

/// Checks whether every sub-pattern in a struct/constructor argument list is irrefutable.
[[nodiscard]] AlVal xal_pat_list_irrefutable_p(auto pats, auto tenv) {
  if (al_is_null(pats)) {
    return true;
  } else if (al_truthy(xal_pat_irrefutable_p(al_head(pats), tenv))) {
    return xal_pat_list_irrefutable_p(al_tail(pats), tenv);
  } else {
    return nullptr;
  }
}

/// Is a top-level match pattern a catch-all (`_`, `else`, `t`, or a variable binder rather than a nullary
/// constructor)? Used to fail closed on unvalidated ADT/struct scrutinees.
[[nodiscard]] AlVal xal_pat_catch_all_like_p(auto pat, auto tenv) {
  if (al_eq(pat, al_sym("_")) || al_eq(pat, al_sym("else")) || al_eq(pat, true)) {
    return true;
  } else if (al_is_sym(pat) && (!al_is_null(pat))) {
    const auto vmap = xal_tenv_vmap(tenv);
    return (!((!al_is_null(vmap)) && al_has(vmap, pat) && al_is_null(al_at_c<2>(al_get(vmap, pat)))));
  } else {
    return nullptr;
  }
}

/// Determines whether a pattern always matches (wildcard, variable binder, or irrefutable single-ctor struct).
[[nodiscard]] AlVal xal_pat_irrefutable_p(auto pat, auto tenv) {
  if (al_is_null(pat) || al_eq(pat, true)) {
    return nullptr;
  } else if (al_eq(pat, al_sym("_"))) {
    return true;
  } else if (al_is_sym(pat)) {
    const auto vmap = xal_tenv_vmap(tenv);
    if ((!al_is_null(vmap)) && al_has(vmap, pat) && al_is_null(al_at_c<2>(al_get(vmap, pat)))) {
      return nullptr;
    } else {
      return true;
    }
  } else if (al_is_pair(pat) && al_truthy(xal_proper_list_p(pat)) && al_is_sym(al_head(pat))) {
    const auto smap = xal_tenv_smap(tenv);
    if ((!al_is_null(smap)) &&
      al_has(smap, al_head(pat)) &&
      al_truthy(al_at_c<3>(al_get(smap, al_head(pat))))) {
      return xal_pat_list_irrefutable_p(al_tail(pat), tenv);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Returns the ADT variant name exhaustively covered by a pattern whose sub-patterns are all irrefutable.
[[nodiscard]] AlVal xal_pat_top_ctor_covered(auto pat, auto tenv) {
  const auto vmap = xal_tenv_vmap(tenv);
  if (al_is_sym(pat) &&
    (!al_is_null(vmap)) &&
    al_has(vmap, pat) &&
    al_is_null(al_at_c<2>(al_get(vmap, pat)))) {
    return al_at_c<1>(al_get(vmap, pat));
  } else if (al_is_pair(pat) &&
    al_truthy(xal_proper_list_p(pat)) &&
    al_is_sym(al_head(pat)) &&
    (!al_is_null(vmap)) &&
    al_has(vmap, al_head(pat)) &&
    al_truthy(xal_pat_list_irrefutable_p(al_tail(pat), tenv))) {
    return al_at_c<1>(al_get(vmap, al_head(pat)));
  } else {
    return nullptr;
  }
}

/// Checks whether a set of covered variant names includes every constructor of an ADT.
[[nodiscard]] AlVal xal_all_variants_covered_p(auto vs, auto seen_ctors) {
  if (al_is_null(vs)) {
    return true;
  } else if (al_has(seen_ctors, al_at_c<0>(al_head(vs)))) {
    return xal_all_variants_covered_p(al_tail(vs), seen_ctors);
  } else {
    return nullptr;
  }
}

/// Tests whether remaining match clauses contain an unguarded catch-all arm for exhaustiveness checking.
[[nodiscard]] AlVal xal_clauses_have_fallback_p(auto clauses, auto tenv) {
  if (al_is_null(clauses)) {
    return nullptr;
  } else {
    const auto item = al_head(clauses);
    const auto cl = al_if(al_is_vec(item), [&]() { return al_at_c<0>(item); }, [&]() { return item; });
    const auto from_or = al_if(al_is_vec(item), [&]() { return al_at_c<1>(item); }, [&]() { return nullptr; });
    const auto sr = xal_split_match_clause(cl);
    if ((!al_is_null(al_at_c<0>(sr))) && al_is_null(al_at_c<2>(sr))) {
      const auto p = al_at_c<1>(sr);
      if ((!(al_truthy(from_or) && al_truthy(xal_pat_or_lit_t_p(p)))) &&
        (al_truthy(xal_pat_irrefutable_p(p, tenv)) || (al_eq(p, true) && al_is_pair(clauses)))) {
        return true;
      } else {
        return xal_clauses_have_fallback_p(al_tail(clauses), tenv);
      }
    } else {
      return xal_clauses_have_fallback_p(al_tail(clauses), tenv);
    }
  }
}

/// Collects all ADT constructor names exhaustively matched by unguarded arms in a clause list.
[[nodiscard]] AlVal xal_clauses_collect_top_ctors(auto clauses, auto tenv, auto m) {
  if (al_is_null(clauses)) {
    return m;
  } else {
    const auto item = al_head(clauses);
    const auto cl = al_if(al_is_vec(item), [&]() { return al_at_c<0>(item); }, [&]() { return item; });
    const auto sr = xal_split_match_clause(cl);
    if ((!al_is_null(al_at_c<0>(sr))) && al_is_null(al_at_c<2>(sr))) {
      const auto vn = xal_pat_top_ctor_covered(al_at_c<1>(sr), tenv);
      return xal_clauses_collect_top_ctors(
        al_tail(clauses),
        tenv,
        al_if(al_is_null(vn), [&]() { return m; }, [&]() { return al_put(m, vn, true); })
      );
    } else {
      return xal_clauses_collect_top_ctors(al_tail(clauses), tenv, m);
    }
  }
}

/// Filters previously seen guarded-arm constructors to those not covered by any later unguarded arm.
[[nodiscard]] AlVal xal_filter_missing_unguarded(auto seen, auto rem_ctors, auto acc) {
  if (al_is_null(seen)) {
    return al_reverse(acc);
  } else {
    const auto item = al_head(seen);
    const auto vn = al_head(item);
    const auto cl = al_tail(item);
    return xal_filter_missing_unguarded(
      al_tail(seen),
      rem_ctors,
      al_if(al_has(rem_ctors, vn), [&]() { return acc; }, [&]() { return al_cons(cl, acc); })
    );
  }
}

/// Lowers constructor fields, opening proof-carrying payloads and leaving ordinary fields unvalidated.
[[nodiscard]] AlVal xal_typed_match_subpats(auto pats, auto ftypes, auto tp_env, auto vt, auto tenv, auto acc) {
  if (al_is_null(pats) && al_is_null(ftypes)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(acc), vt});
  } else if (al_is_null(pats) || al_is_null(ftypes)) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto smap = xal_tenv_smap(tenv);
    const auto dmap = xal_tenv_dmap(tenv);
    const auto fk = xal_field_type_kind_in(al_head(ftypes), tp_env, smap, dmap);
    return xal_let_ok_or(
      xal_fail_cons,
      (pinfo(xal_t14_subpat(al_head(pats), fk, vt, tenv)))(),
      [&]() -> AlVal {
        const auto pstr = al_at_c<0>(pinfo);
        const auto vt1 = al_at_c<1>(pinfo);
        const auto seg = al_if(al_truthy(xal_str_contains_p(pstr, " ")), [&]() { return al_cat("(", pstr, ")"); }, [&]() { return pstr; });
        return xal_typed_match_subpats(
          al_tail(pats),
          al_tail(ftypes),
          tp_env,
          vt1,
          tenv,
          al_cons(seg, acc)
        );
      }()
    );
  }
}

/// Compiles a typed Alien `match` pattern into native Lean pattern syntax and extends `vt` with bound vars. An
/// unvalidated (utd) scrutinee is matched on its stripped kind while variable binders keep the utd kind.
[[nodiscard]] AlVal xal_typed_match_pat(auto pat, auto expected_k, auto vt, auto tenv, auto top_p, auto is_last) {
  return xal_typed_match_pat_core(
    pat,
    xal_strip_utd(expected_k),
    expected_k,
    vt,
    tenv,
    top_p,
    is_last
  );
}

/// Is `pat` a literal match pattern (number, string, t/nil or a quoted datum)?
[[nodiscard]] AlVal xal_literal_pat_p(auto pat) {
  return al_or(
    al_is_null(pat),
    [&]() -> AlVal {
      return al_or(
        al_eq(pat, true),
        [&]() -> AlVal {
          return al_or(
            al_is_int(pat),
            [&]() -> AlVal {
              return al_or(
                al_is_str(pat),
                [&]() -> AlVal {
                  return al_and(al_is_pair(pat), [&]() -> AlVal { return xaln_tag_p(pat, al_sym("quote")); });
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Pattern compiler behind xal-typed-match-pat: `expected-k` drives the structural checks, `bind-k` is the kind a
/// variable pattern binds (the possibly-unvalidated scrutinee kind).
[[nodiscard]] AlVal xal_typed_match_pat_core(auto pat, auto expected_k, auto bind_k, auto vt, auto tenv, auto top_p, [[maybe_unused]] auto is_last) {
  if (al_truthy(top_p) &&
    (al_eq(pat, al_sym("_")) ||
      (al_eq(pat, true) &&
        al_is_pair(expected_k) &&
        al_truthy(xaln_tag_p(expected_k, al_sym("data")))))) {
    return al_cons(true, std::vector<AlVal>{"_", vt});
  } else if (al_truthy(xal_utd_p(bind_k)) && al_truthy(xal_literal_pat_p(pat))) {
    return al_cons(nullptr, nullptr);
  } else if (al_is_null(pat)) {
    if (al_equal(expected_k, al_sym("bool"))) {
      return al_cons(true, std::vector<AlVal>{"false", vt});
    } else {
      return al_cons(nullptr, nullptr);
    }
  } else if (al_eq(pat, true)) {
    if (al_equal(expected_k, al_sym("bool"))) {
      return al_cons(true, std::vector<AlVal>{"true", vt});
    } else {
      return al_cons(nullptr, nullptr);
    }
  } else if (al_is_int(pat)) {
    if (al_equal(expected_k, al_sym("int"))) {
      return al_cons(true, std::vector<AlVal>{xal_lean_int(pat), vt});
    } else {
      return al_cons(nullptr, nullptr);
    }
  } else if (al_is_str(pat)) {
    if (al_equal(expected_k, al_sym("str"))) {
      return al_cons(true, std::vector<AlVal>{xal_lean_bytes_pat(pat), vt});
    } else {
      return al_cons(nullptr, nullptr);
    }
  } else if (al_is_sym(pat)) {
    const auto vmap = xal_tenv_vmap(tenv);
    if (al_eq(pat, al_sym("_"))) {
      return al_cons(true, std::vector<AlVal>{"_", vt});
    } else if ((!al_is_null(vmap)) &&
      al_has(vmap, pat) &&
      al_is_null(al_at_c<2>(al_get(vmap, pat))) &&
      al_is_pair(expected_k) &&
      al_truthy(xaln_tag_p(expected_k, al_sym("data"))) &&
      al_eq(al_head(al_tail(expected_k)), al_at_c<0>(al_get(vmap, pat)))) {
      const auto vi = al_get(vmap, pat);
      return al_cons(true, std::vector<AlVal>{al_cat(".", xal_lean_variant_ident(al_at_c<1>(vi))), vt});
    } else {
      return al_cons(true, std::vector<AlVal>{xal_lean_var(pat), xal_vt_put_var(vt, pat, bind_k)});
    }
  } else if (al_is_pair(pat) && al_truthy(xal_proper_list_p(pat)) && al_is_sym(al_head(pat))) {
    const auto hd = al_head(pat);
    const auto args = al_tail(pat);
    const auto vmap = xal_tenv_vmap(tenv);
    const auto smap = xal_tenv_smap(tenv);
    if (al_eq(hd, al_sym("quote")) && (xal_proper_list_len(args) == int64_t{1})) {
      const auto q = al_head(args);
      if (al_is_null(q) && al_equal(expected_k, al_sym("bool"))) {
        return al_cons(true, std::vector<AlVal>{"false", vt});
      } else if (al_eq(q, true) && al_equal(expected_k, al_sym("bool"))) {
        return al_cons(true, std::vector<AlVal>{"true", vt});
      } else if (al_is_int(q) && al_equal(expected_k, al_sym("int"))) {
        return al_cons(true, std::vector<AlVal>{xal_lean_int(q), vt});
      } else if (al_is_str(q) && al_equal(expected_k, al_sym("str"))) {
        return al_cons(true, std::vector<AlVal>{xal_lean_bytes_pat(q), vt});
      } else {
        return al_cons(nullptr, nullptr);
      }
    } else if ((!al_is_null(vmap)) && al_has(vmap, hd)) {
      const auto vi = al_get(vmap, hd);
      const auto tname = al_at_c<0>(vi);
      const auto vname = al_at_c<1>(vi);
      const auto fields = al_at_c<2>(vi);
      const auto ftypes = al_at_c<3>(vi);
      const auto tps = al_at_c<4>(vi);
      if (!(al_is_pair(expected_k) &&
        al_truthy(xaln_tag_p(expected_k, al_sym("data"))) &&
        al_eq(al_head(al_tail(expected_k)), tname) &&
        (xal_proper_list_len(args) == xal_proper_list_len(fields)))) {
        return al_cons(nullptr, nullptr);
      } else {
        const auto tp_env = xal_make_tp_env(tps, xal_kind_targs(expected_k), AlMap{});
        return xal_let_ok_or(
          xal_fail_cons,
          (sinfo(xal_typed_match_subpats(args, ftypes, tp_env, vt, tenv, nullptr)))(),
          [&]() -> AlVal {
            const auto pstrs = al_at_c<0>(sinfo);
            const auto vt1 = al_at_c<1>(sinfo);
            const auto vn = xal_lean_variant_ident(vname);
            const auto pstr = al_if(al_is_null(pstrs), [&]() { return al_cat(".", vn); }, [&]() { return al_cat(".", vn, " ", xal_join(pstrs, " ")); });
            return al_cons(true, std::vector<AlVal>{pstr, vt1});
          }()
        );
      }
    } else if (al_truthy(xal_utd_p(bind_k)) && (!al_is_null(smap)) && al_has(smap, hd)) {
      return al_cons(nullptr, nullptr);
    } else if ((!al_is_null(smap)) && al_has(smap, hd) && al_truthy(al_at_c<3>(al_get(smap, hd)))) {
      const auto srec = al_get(smap, hd);
      const auto fields = al_at_c<1>(srec);
      const auto ftypes = al_at_c<2>(srec);
      const auto tps = al_at_c<4>(srec);
      if (!(al_is_pair(expected_k) &&
        al_truthy(xaln_tag_p(expected_k, al_sym("struct"))) &&
        al_eq(al_head(al_tail(expected_k)), hd) &&
        (xal_proper_list_len(args) == xal_proper_list_len(fields)))) {
        return al_cons(nullptr, nullptr);
      } else {
        const auto tp_env = xal_make_tp_env(tps, xal_kind_targs(expected_k), AlMap{});
        return xal_let_ok_or(
          xal_fail_cons,
          (sinfo(xal_typed_match_subpats(args, ftypes, tp_env, vt, tenv, nullptr)))(),
          [&]() -> AlVal {
            const auto pstrs = al_at_c<0>(sinfo);
            const auto vt1 = al_at_c<1>(sinfo);
            return al_cons(true, std::vector<AlVal>{al_cat("⟨", xal_join(pstrs, ", "), "⟩"), vt1});
          }()
        );
      }
    } else {
      return al_cons(nullptr, nullptr);
    }
  } else {
    return al_cons(nullptr, nullptr);
  }
}

/// Classifies a literal boolean pattern (`t`, `nil`, `'t`, `'nil`) for match exhaustiveness tracking.
[[nodiscard]] AlVal xal_pat_bool_lit(auto pat) {
  if (al_is_null(pat)) {
    return al_sym("bool_false");
  } else if (al_eq(pat, true)) {
    return al_sym("bool_true");
  } else if (al_is_pair(pat) &&
    al_truthy(xal_proper_list_p(pat)) &&
    al_truthy(xaln_tag_p(pat, al_sym("quote"))) &&
    (xal_proper_list_len(pat) == int64_t{2})) {
    const auto q = al_head(al_tail(pat));
    if (al_is_null(q)) {
      return al_sym("bool_false");
    } else if (al_eq(q, true)) {
      return al_sym("bool_true");
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Verifies that a typed `match` exhaustively covers its scrutinee (via wildcard, both bools, or all ADT variants).
[[nodiscard]] AlVal xal_match_cov_complete_p(auto sk, auto seen_ctors, auto cov_wild, auto tenv) {
  if (al_truthy(cov_wild)) {
    return true;
  } else if (al_eq(sk, al_sym("bool"))) {
    return (al_has(seen_ctors, al_sym("bool_true")) && al_has(seen_ctors, al_sym("bool_false")));
  } else if (al_is_pair(sk) && al_truthy(xaln_tag_p(sk, al_sym("data")))) {
    const auto drec = al_get(xal_tenv_dmap(tenv), al_head(al_tail(sk)));
    return al_and(
      (!al_is_null(drec)),
      [&]() -> AlVal {
        return xal_all_variants_covered_p(al_at_c<1>(drec), seen_ctors);
      }
    );
  } else {
    return nullptr;
  }
}

/// True iff pattern `p` is catch-all-like (including inside `(or ...)` alternatives) for V-05 nested-payload checks.
[[nodiscard]] AlVal xal_pat_wild_or_p(auto p, auto tenv) {
  if (al_truthy(xal_pat_catch_all_like_p(p, tenv))) {
    return true;
  } else if (al_is_pair(p) && al_truthy(xal_proper_list_p(p)) && al_truthy(xaln_tag_p(p, al_sym("or")))) {
    return xal_pats_any_wild_or_p(al_tail(p), tenv);
  } else {
    return nullptr;
  }
}

/// True iff any pattern in `ps` satisfies `xal-pat-wild-or-p`.
[[nodiscard]] AlVal xal_pats_any_wild_or_p(auto ps, auto tenv) {
  if (!al_is_pair(ps)) {
    return nullptr;
  } else if (al_truthy(xal_pat_wild_or_p(al_head(ps), tenv))) {
    return true;
  } else {
    return xal_pats_any_wild_or_p(al_tail(ps), tenv);
  }
}

/// True iff pattern `p` is a refutable ADT/struct constructor pattern (directly or inside `(or ...)`).
[[nodiscard]] AlVal xal_pat_ctor_refut_p(auto p, auto tenv) {
  const auto vmap = xal_tenv_vmap(tenv);
  const auto smap = xal_tenv_smap(tenv);
  if (al_is_sym(p) &&
    (!al_is_null(p)) &&
    (!al_is_null(vmap)) &&
    al_has(vmap, p) &&
    al_is_null(al_at_c<2>(al_get(vmap, p)))) {
    return true;
  } else if (al_is_pair(p) && al_truthy(xal_proper_list_p(p)) && al_truthy(xaln_tag_p(p, al_sym("or")))) {
    return xal_pats_any_ctor_refut_p(al_tail(p), tenv);
  } else if (al_is_pair(p) &&
    al_truthy(xal_proper_list_p(p)) &&
    al_is_sym(al_head(p)) &&
    (((!al_is_null(vmap)) && al_has(vmap, al_head(p))) ||
      ((!al_is_null(smap)) && al_has(smap, al_head(p))))) {
    return true;
  } else {
    return nullptr;
  }
}

/// True iff any pattern in `ps` is a refutable ADT/struct constructor pattern.
[[nodiscard]] AlVal xal_pats_any_ctor_refut_p(auto ps, auto tenv) {
  if (!al_is_pair(ps)) {
    return nullptr;
  } else if (al_truthy(xal_pat_ctor_refut_p(al_head(ps), tenv))) {
    return true;
  } else {
    return xal_pats_any_ctor_refut_p(al_tail(ps), tenv);
  }
}

/// Pre-scan nested constructor sub-patterns inside `pat`, threading `marks` left-to-right across `(or ...)` alternatives.
[[nodiscard]] AlVal xal_prescan_nested_pat(auto pat, auto tenv, auto marks) {
  const auto vmap = xal_tenv_vmap(tenv);
  const auto smap = xal_tenv_smap(tenv);
  if (al_is_pair(pat) &&
    al_truthy(xal_proper_list_p(pat)) &&
    al_is_sym(al_head(pat)) &&
    (((!al_is_null(vmap)) && al_has(vmap, al_head(pat))) ||
      ((!al_is_null(smap)) && al_has(smap, al_head(pat))))) {
    return xal_prescan_ctor_args(al_str(al_head(pat)), al_tail(pat), int64_t{0}, tenv, marks);
  } else {
    return al_cons(true, marks);
  }
}

/// Pre-scan one constructor argument at key `k = "ctor:idx"`, walking nested `(or ...)` alternatives sequentially.
[[nodiscard]] AlVal xal_prescan_ctor_arg(auto k, auto a, auto tenv, auto marks) {
  if (al_is_pair(a) && al_truthy(xal_proper_list_p(a)) && al_truthy(xaln_tag_p(a, al_sym("or")))) {
    return xal_prescan_arg_or(k, al_tail(a), tenv, marks);
  } else if (al_has(marks, k) && al_truthy(xal_pat_wild_or_p(a, tenv))) {
    return al_cons(nullptr, true);
  } else {
    const auto r = xal_prescan_nested_pat(a, tenv, marks);
    if (al_is_null(al_head(r))) {
      return r;
    } else {
      return al_cons(true, al_if(al_truthy(xal_pat_ctor_refut_p(a, tenv)), [&]() { return al_put(al_tail(r), k, true); }, [&]() { return al_tail(r); }));
    }
  }
}

/// Walk alternatives of a nested `(or ...)` inside a constructor argument, updating `marks` after each alternative.
[[nodiscard]] AlVal xal_prescan_arg_or(auto k, auto alts, auto tenv, auto marks) {
  if (!al_is_pair(alts)) {
    return al_cons(true, marks);
  } else {
    const auto r = xal_prescan_ctor_arg(k, al_head(alts), tenv, marks);
    if (al_is_null(al_head(r))) {
      return r;
    } else {
      return xal_prescan_arg_or(k, al_tail(alts), tenv, al_tail(r));
    }
  }
}

/// Walk constructor sub-patterns `args` left-to-right, rejecting marked catch-alls and updating `marks`.
[[nodiscard]] AlVal xal_prescan_ctor_args(auto cname, auto args, auto idx, auto tenv, auto marks) {
  if (!al_is_pair(args)) {
    return al_cons(true, marks);
  } else {
    const auto k = al_cat(cname, al_cat(":", al_str(idx)));
    const auto r = xal_prescan_ctor_arg(k, al_head(args), tenv, marks);
    if (al_is_null(al_head(r))) {
      return r;
    } else {
      return xal_prescan_ctor_args(
        cname,
        al_tail(args),
        al_fx_add(idx, int64_t{1}),
        tenv,
        al_tail(r)
      );
    }
  }
}

/// Pre-scan one top-level clause pattern, threading `marks` sequentially across top-level `(or ...)` alternatives.
[[nodiscard]] AlVal xal_prescan_top_pat(auto pat, auto tenv, auto marks) {
  if (al_is_pair(pat) &&
    al_truthy(xal_proper_list_p(pat)) &&
    al_truthy(xaln_tag_p(pat, al_sym("or")))) {
    return xal_prescan_top_or(al_tail(pat), tenv, marks);
  } else if ((al_len(marks) > int64_t{0}) && al_truthy(xal_pat_wild_or_p(pat, tenv))) {
    return al_cons(nullptr, true);
  } else {
    return xal_prescan_nested_pat(pat, tenv, marks);
  }
}

/// Walk top-level `(or ...)` alternatives sequentially so later catch-alls after refutable patterns fail closed.
[[nodiscard]] AlVal xal_prescan_top_or(auto alts, auto tenv, auto marks) {
  if (!al_is_pair(alts)) {
    return al_cons(true, marks);
  } else {
    const auto r = xal_prescan_top_pat(al_head(alts), tenv, marks);
    if (al_is_null(al_head(r))) {
      return r;
    } else {
      return xal_prescan_top_or(al_tail(alts), tenv, al_tail(r));
    }
  }
}

/// Return t iff a match clause list has a catch-all arm (outer, nested, or later inside an `(or ...)`) after a refutable
/// nested ADT/struct pattern over an unvalidated payload, which forged payloads can reach at runtime contrary to Lean.
[[nodiscard]] AlVal xal_match_has_unsafe_nested_catchall_p(auto clauses, auto tenv, auto marks) {
  if (al_is_null(clauses)) {
    return nullptr;
  } else {
    const auto item = al_head(clauses);
    const auto cl = al_if(al_is_vec(item), [&]() { return al_at_c<0>(item); }, [&]() { return item; });
    const auto sr = xal_split_match_clause(cl);
    if (al_is_null(al_at_c<0>(sr)) || al_is_null(al_at_c<4>(sr))) {
      return nullptr;
    } else {
      const auto r = xal_prescan_top_pat(al_at_c<1>(sr), tenv, marks);
      if (al_is_null(al_head(r))) {
        return true;
      } else {
        return xal_match_has_unsafe_nested_catchall_p(al_tail(clauses), tenv, al_tail(r));
      }
    }
  }
}

/// Resolve each constructor field type list under `tp-env` for eta-retyping compatibility checks.
[[nodiscard]] AlVal xal_eta_field_kinds(auto ftypes, auto tp_env, auto tenv, auto acc) {
  if (al_is_null(ftypes)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto fk = xal_field_type_kind_in(
      al_head(ftypes),
      tp_env,
      xal_tenv_smap(tenv),
      xal_tenv_dmap(tenv)
    );
    if (al_is_null(fk)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_eta_field_kinds(al_tail(ftypes), tp_env, tenv, al_cons(fk, acc));
    }
  }
}

/// Check that every constructor sub-pattern is `_` or a variable symbol (no nested constructors/literals), returning
/// Lean binder identifiers (generating `__xal_rc<idx>` for `_`).
[[nodiscard]] AlVal xal_eta_flat_binders(auto args, auto idx, auto vmap, auto acc) {
  if (al_is_null(args)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto a = al_head(args);
    if (al_eq(a, al_sym("_"))) {
      return xal_eta_flat_binders(
        al_tail(args),
        al_fx_add(idx, int64_t{1}),
        vmap,
        al_cons(al_cat("__xal_rc", al_str(idx)), acc)
      );
    } else if (al_is_sym(a) &&
      (!al_is_null(a)) &&
      (!(al_eq(a, true))) &&
      (!((!al_is_null(vmap)) && al_has(vmap, a) && al_is_null(al_at_c<2>(al_get(vmap, a)))))) {
      return xal_eta_flat_binders(
        al_tail(args),
        al_fx_add(idx, int64_t{1}),
        vmap,
        al_cons(xal_lean_var(a), acc)
      );
    } else {
      return al_cons(nullptr, nullptr);
    }
  }
}

/// When a type-changing ADT match arm `((C p1..pk) scrut)` returns the scrutinee directly (e.g. hygienic `let-result`
/// / `let-some`) and `C`'s field types are identical under both `bk` and `ret-k`, emit the eta-equivalent Lean
/// constructor arm `(cons pstr bstr)` (`| .C b0.. => (D.C b0.. : D T1..Tn)`) so Lean 4 typechecks the retyping.
[[nodiscard]] AlVal xal_typed_match_ctor_eta(auto pat, auto body, auto orig_scrut, auto bk, auto ret_k, auto tenv) {
  if (!(al_is_pair(bk) &&
    al_truthy(xaln_tag_p(bk, al_sym("data"))) &&
    al_is_pair(ret_k) &&
    al_truthy(xaln_tag_p(ret_k, al_sym("data"))) &&
    al_eq(al_head(al_tail(bk)), al_head(al_tail(ret_k))) &&
    (!(al_equal(bk, ret_k))) &&
    al_is_pair(body) &&
    al_is_null(al_tail(body)) &&
    al_is_sym(al_head(body)) &&
    al_is_sym(orig_scrut) &&
    al_eq(al_head(body), orig_scrut) &&
    al_is_null(al_member(orig_scrut, xal_collect_pat_vars(pat, xal_tenv_vmap(tenv), nullptr))))) {
    return nullptr;
  } else {
    const auto vmap = xal_tenv_vmap(tenv);
    const auto hd = [&]() -> AlVal {
      if (al_is_pair(pat) && al_truthy(xal_proper_list_p(pat)) && al_is_sym(al_head(pat))) {
        return al_head(pat);
      } else if (al_is_sym(pat) && (!al_is_null(pat))) {
        return pat;
      } else {
        return nullptr;
      }
    }();
    const auto args = al_if(al_is_pair(pat), [&]() { return al_tail(pat); }, [&]() { return nullptr; });
    if (al_is_null(hd) || al_is_null(vmap) || (!(al_has(vmap, hd)))) {
      return nullptr;
    } else {
      const auto vi = al_get(vmap, hd);
      const auto tname = al_at_c<0>(vi);
      const auto vname = al_at_c<1>(vi);
      const auto fields = al_at_c<2>(vi);
      const auto ftypes = al_at_c<3>(vi);
      const auto tps = al_at_c<4>(vi);
      if (!(al_eq(tname, al_head(al_tail(bk))) &&
        (xal_proper_list_len(args) == xal_proper_list_len(fields)))) {
        return nullptr;
      } else {
        const auto tp_b = xal_make_tp_env(tps, xal_kind_targs(bk), AlMap{});
        const auto tp_r = xal_make_tp_env(tps, xal_kind_targs(ret_k), AlMap{});
        const auto fkb = xal_eta_field_kinds(ftypes, tp_b, tenv, nullptr);
        const auto fkr = xal_eta_field_kinds(ftypes, tp_r, tenv, nullptr);
        const auto bnds = xal_eta_flat_binders(args, int64_t{0}, vmap, nullptr);
        if (!(al_truthy(al_head(fkb)) &&
          al_truthy(al_head(fkr)) &&
          al_equal(al_tail(fkb), al_tail(fkr)) &&
          al_truthy(al_head(bnds)))) {
          return nullptr;
        } else {
          const auto vn = xal_lean_variant_ident(vname);
          const auto tn = xal_lean_type_ident(tname);
          const auto cname = al_cat(tn, ".", vn);
          const auto bs = al_tail(bnds);
          const auto pstr = al_if(al_is_null(bs), [&]() { return al_cat(".", vn); }, [&]() { return al_cat(".", vn, " ", xal_join(bs, " ")); });
          const auto app = al_if(al_is_null(bs), [&]() { return cname; }, [&]() { return al_cat(cname, " ", xal_join(bs, " ")); });
          const auto bstr = al_cat("(", app, " : ", xal_kind_lean_type(ret_k), ")");
          return al_cons(pstr, bstr);
        }
      }
    }
  }
}

/// Inserts every symbol in a list into a map for O(1) binder-shadowing checks.
[[nodiscard]] AlVal xal_syms_to_map(auto syms, auto acc) {
  if (al_is_null(syms)) {
    return acc;
  } else {
    return xal_syms_to_map(al_tail(syms), al_put(acc, al_head(syms), true));
  }
}

/// Iteratively tests whether any expression in a worklist mentions a symbol present in `sym-set`.
[[nodiscard]] AlVal xal_expr_mentions_any_sym_work(auto work, auto sym_set) {
  if (al_is_null(work)) {
    return nullptr;
  } else {
    const auto cur = al_head(work);
    const auto rem = al_tail(work);
    if (al_is_sym(cur)) {
      if (al_has(sym_set, cur)) {
        return true;
      } else {
        return xal_expr_mentions_any_sym_work(rem, sym_set);
      }
    } else if (al_is_pair(cur)) {
      return xal_expr_mentions_any_sym_work(
        al_cons(al_head(cur), al_cons(al_tail(cur), rem)),
        sym_set
      );
    } else {
      return xal_expr_mentions_any_sym_work(rem, sym_set);
    }
  }
}

/// Tests whether any clause in a tagged `match` clause list carries a `:when` guard.
[[nodiscard]] AlVal xal_match_clauses_have_guard_p(auto clauses) {
  if (al_is_null(clauses)) {
    return nullptr;
  } else {
    const auto item = al_head(clauses);
    const auto cl = al_if(al_is_vec(item), [&]() { return al_at_c<0>(item); }, [&]() { return item; });
    const auto sr = xal_split_match_clause(cl);
    if ((!al_is_null(al_at_c<0>(sr))) && (!al_is_null(al_at_c<2>(sr)))) {
      return true;
    } else {
      return xal_match_clauses_have_guard_p(al_tail(clauses));
    }
  }
}

/// Tests whether any clause pattern in a tagged `match` clause list binds `sym` (shadowing a symbol scrutinee).
[[nodiscard]] AlVal xal_match_clauses_bind_sym_p(auto clauses, auto sym, auto vmap) {
  if (al_is_null(clauses)) {
    return nullptr;
  } else {
    const auto item = al_head(clauses);
    const auto cl = al_if(al_is_vec(item), [&]() { return al_at_c<0>(item); }, [&]() { return item; });
    const auto sr = xal_split_match_clause(cl);
    if ((!al_is_null(al_at_c<0>(sr))) &&
      (!(al_is_null(al_member(sym, xal_collect_pat_vars(al_at_c<1>(sr), vmap, nullptr)))))) {
      return true;
    } else {
      return xal_match_clauses_bind_sym_p(al_tail(clauses), sym, vmap);
    }
  }
}

/// Repeats pattern `x` `n` times for Maranget wildcard specialization rows.
[[nodiscard]] AlVal xal_repeat_pat(auto n, auto x, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xal_repeat_pat(al_fx_sub(n, int64_t{1}), x, al_cons(x, acc));
  }
}

/// Extracts the first pattern of every matrix row.
[[nodiscard]] AlVal xal_map_car_pats(auto rows, auto acc) {
  if (al_is_null(rows)) {
    return al_reverse(acc);
  } else {
    return xal_map_car_pats(al_tail(rows), al_cons(al_head(al_head(rows)), acc));
  }
}

/// Finds the first ADT type referenced in a column of patterns.
[[nodiscard]] AlVal xal_first_adt_in_pats(auto pats, auto vmap) {
  if (al_is_null(pats)) {
    return nullptr;
  } else {
    const auto a = xal_pat_adt_type(al_head(pats), vmap);
    if (!al_is_null(a)) {
      return a;
    } else {
      return xal_first_adt_in_pats(al_tail(pats), vmap);
    }
  }
}

/// Checks whether any row in a pattern matrix has exclusively irrefutable field patterns.
[[nodiscard]] AlVal xal_any_all_irref_row_p(auto rows, auto tenv) {
  if (al_is_null(rows)) {
    return nullptr;
  } else if (al_truthy(xal_pat_list_irrefutable_p(al_head(rows), tenv))) {
    return true;
  } else {
    return xal_any_all_irref_row_p(al_tail(rows), tenv);
  }
}

/// Specializes a pattern matrix on column-0 ADT constructor `vn` of arity `nf`.
[[nodiscard]] AlVal xal_spec_rows_ctor(auto vn, auto nf, auto rows, auto tenv, auto acc) {
  if (al_is_null(rows)) {
    return al_reverse(acc);
  } else {
    const auto row = al_head(rows);
    const auto p0 = al_head(row);
    const auto rest = al_tail(row);
    if ((nf == int64_t{0}) && al_eq(p0, vn)) {
      return xal_spec_rows_ctor(vn, nf, al_tail(rows), tenv, al_cons(rest, acc));
    } else if (al_is_pair(p0) && al_eq(al_head(p0), vn) && (xal_proper_list_len(al_tail(p0)) == nf)) {
      return xal_spec_rows_ctor(
        vn,
        nf,
        al_tail(rows),
        tenv,
        al_cons(xal_append_fast(al_tail(p0), rest), acc)
      );
    } else if (al_truthy(xal_pat_irrefutable_p(p0, tenv))) {
      return xal_spec_rows_ctor(
        vn,
        nf,
        al_tail(rows),
        tenv,
        al_cons(xal_append_fast(xal_repeat_pat(nf, al_sym("_"), nullptr), rest), acc)
      );
    } else {
      return xal_spec_rows_ctor(vn, nf, al_tail(rows), tenv, acc);
    }
  }
}

/// Filters matrix rows to those with an irrefutable column-0 pattern, dropping column 0.
[[nodiscard]] AlVal xal_filter_irref_col0(auto rows, auto tenv, auto acc) {
  if (al_is_null(rows)) {
    return al_reverse(acc);
  } else {
    const auto row = al_head(rows);
    if (al_truthy(xal_pat_irrefutable_p(al_head(row), tenv))) {
      return xal_filter_irref_col0(al_tail(rows), tenv, al_cons(al_tail(row), acc));
    } else {
      return xal_filter_irref_col0(al_tail(rows), tenv, acc);
    }
  }
}

/// Verifies that every variant of an ADT has an exhaustive specialized pattern matrix.
[[nodiscard]] AlVal xal_all_variants_rows_cov_p(auto vlist, auto rows, auto tenv, auto depth) {
  if (al_is_null(vlist)) {
    return true;
  } else {
    const auto v = al_head(vlist);
    const auto vn = al_at_c<0>(v);
    const auto nf = xal_proper_list_len(al_at_c<1>(v));
    const auto srows = xal_spec_rows_ctor(vn, nf, rows, tenv, nullptr);
    if (al_truthy(xal_subpat_rows_exhaustive_p(srows, tenv, al_fx_add(depth, int64_t{1})))) {
      return xal_all_variants_rows_cov_p(al_tail(vlist), rows, tenv, depth);
    } else {
      return nullptr;
    }
  }
}

/// Recursively checks whether a multi-column pattern matrix is exhaustive over nested ADTs (depth capped at 12).
[[nodiscard]] AlVal xal_subpat_rows_exhaustive_p(auto rows, auto tenv, auto depth) {
  if ((depth > int64_t{12}) || al_is_null(rows)) {
    return nullptr;
  } else if (al_is_null(al_head(rows))) {
    return true;
  } else if (al_truthy(xal_any_all_irref_row_p(rows, tenv))) {
    return true;
  } else {
    const auto col0 = xal_map_car_pats(rows, nullptr);
    const auto dname = xal_first_adt_in_pats(col0, xal_tenv_vmap(tenv));
    const auto dmap = xal_tenv_dmap(tenv);
    if ((!al_is_null(dname)) && (!al_is_null(dmap)) && al_has(dmap, dname)) {
      return xal_all_variants_rows_cov_p(al_at_c<1>(al_get(dmap, dname)), rows, tenv, depth);
    } else {
      return xal_subpat_rows_exhaustive_p(
        xal_filter_irref_col0(rows, tenv, nullptr),
        tenv,
        al_fx_add(depth, int64_t{1})
      );
    }
  }
}

/// Wraps a list of single-column patterns into 1-column matrix rows for `xal-subpat-rows-exhaustive-p`.
[[nodiscard]] AlVal xal_pats_to_rows(auto pats, auto acc) {
  if (al_is_null(pats)) {
    return al_reverse(acc);
  } else {
    return xal_pats_to_rows(al_tail(pats), al_cons(al_list(al_head(pats)), acc));
  }
}

/// Returns t iff a list of unguarded patterns exhausts ADT `dname` via nested constructor specialization.
[[nodiscard]] AlVal xal_adt_pats_exhaustive_p(auto dname, auto pats, auto tenv) {
  const auto dmap = xal_tenv_dmap(tenv);
  return al_and(
    (!al_is_null(dname)),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(dmap)),
        [&]() -> AlVal {
          return al_and(
            al_has(dmap, dname),
            [&]() -> AlVal {
              return xal_all_variants_rows_cov_p(
                al_at_c<1>(al_get(dmap, dname)),
                xal_pats_to_rows(pats, nullptr),
                tenv,
                int64_t{0}
              );
            }
          );
        }
      );
    }
  );
}

/// Wraps any preceding unguarded arms `acc` around a guarded tail expression `gexpr`, omitting `| _ =>` when `acc`
/// already covers every value of `bk`.
[[nodiscard]] AlVal xal_typed_match_wrap_acc(auto acc, auto scrut_str, auto bk, auto syn_ctors, auto syn_wild, auto tenv, auto gexpr) {
  if (al_is_null(acc)) {
    return gexpr;
  } else if (al_truthy(xal_match_cov_complete_p(bk, syn_ctors, syn_wild, tenv))) {
    return al_cat("(match ", scrut_str, " with ", xal_join(al_reverse(acc), " "), ")");
  } else {
    return al_cat("(match ", scrut_str, " with ", xal_join(al_reverse(al_cons(al_cat("| _ => ", gexpr), acc)), " "), ")");
  }
}

/// Lowers the pattern alternatives of a guarded `(or ...)` clause into nested Lean `match` arms whose guard-failure
/// and pattern-exhaustion paths both invoke hoisted `__xal_fall ()`.
[[nodiscard]] AlVal xal_typed_match_guard_alts(auto alts, auto from_or, auto guard, auto body, auto scrut_str, auto sk, auto bk, auto vt, auto tsigs, auto tenv, auto ret_k) {
  if (al_is_null(alts)) {
    if (al_is_null(ret_k)) {
      return al_cons(nullptr, nullptr);
    } else {
      return al_cons(ret_k, "__xal_fall ()");
    }
  } else {
    const auto pat = al_head(alts);
    const auto is_or_t_else = al_and(from_or, [&]() -> AlVal { return xal_pat_or_lit_t_p(pat); });
    if ((al_truthy(is_or_t_else) && al_is_pair(bk) && al_truthy(xaln_tag_p(bk, al_sym("data")))) ||
      (al_truthy(xal_utd_p(sk)) &&
        al_is_pair(bk) &&
        (al_truthy(xaln_tag_p(bk, al_sym("data"))) || al_truthy(xaln_tag_p(bk, al_sym("struct")))) &&
        al_truthy(xal_pat_catch_all_like_p(pat, tenv)))) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_let_ok_or(
        xal_fail_cons,
        (pinfo(xal_typed_match_pat(pat, sk, vt, tenv, (!al_truthy(from_or)), nullptr)))(),
        [&]() -> AlVal {
          const auto pstr = al_at_c<0>(pinfo);
          const auto vt1 = al_at_c<1>(pinfo);
          const auto irref = al_if(al_truthy(is_or_t_else), [&]() { return nullptr; }, [&]() { return xal_pat_irrefutable_p(pat, tenv); });
          const auto gr = xal_typed_expr(guard, vt1, tsigs, tenv, true, al_sym("bool"));
          const auto vt_body = xal_vt_add_nz_from_pred(guard, vt1);
          const auto br = xal_typed_progn(body, vt_body, tsigs, tenv, ret_k);
          const auto jk = [&]() -> AlVal {
            if (al_is_null(br)) {
              return nullptr;
            } else if (al_is_null(ret_k)) {
              return al_head(br);
            } else {
              return xal_kind_join(ret_k, al_head(br));
            }
          }();
          if ((!al_truthy(xal_boolish_p(gr))) || al_is_null(jk)) {
            return al_cons(nullptr, nullptr);
          } else {
            const auto cv = [&]() -> AlVal {
              if (al_eq(bk, al_sym("bool"))) {
                return xal_pat_bool_lit(pat);
              } else if (al_eq(pat, true) && al_is_pair(bk) && al_eq(al_head(bk), al_sym("data"))) {
                return nullptr;
              } else {
                return xal_pat_top_ctor_covered(pat, tenv);
              }
            }();
            const auto is_wild_syn = al_or(
              irref,
              [&]() -> AlVal {
                return ((!al_truthy(from_or)) &&
                  al_eq(pat, true) &&
                  al_is_pair(bk) &&
                  al_eq(al_head(bk), al_sym("data")));
              }
            );
            const auto single_cov = xal_match_cov_complete_p(
              bk,
              al_if(al_is_null(cv), [&]() { return AlMap{}; }, [&]() { return al_put(AlMap{}, cv, true); }),
              is_wild_syn,
              tenv
            );
            const auto garm = al_cat("| ", pstr, " => (if _h_wg : ", al_tail(gr), " then ", al_tail(br), " else __xal_fall ())");
            const auto rest_r = xal_typed_match_guard_alts(
              al_tail(alts),
              from_or,
              guard,
              body,
              scrut_str,
              sk,
              bk,
              vt,
              tsigs,
              tenv,
              jk
            );
            if (al_is_null(al_head(rest_r))) {
              return al_cons(nullptr, nullptr);
            } else if (al_truthy(single_cov)) {
              return al_cons(al_head(rest_r), al_cat("(match ", scrut_str, " with ", garm, ")"));
            } else {
              return al_cons(al_head(rest_r), al_cat("(match ", scrut_str, " with ", garm, " | _ => ", al_tail(rest_r), ")"));
            }
          }
        }()
      );
    }
  }
}

/// Lowers the clauses a failed guarded arm continues with into an exhaustive Lean expression; for an ADT scrutinee
/// without a fallback, earlier unguarded constructor arms they miss are re-added so the nested match stays exhaustive.
[[nodiscard]] AlVal xal_typed_match_rem_expr(auto rem0, auto bk, auto seen_ung, auto scrut_str, auto orig_scrut, auto sk, auto vt, auto tsigs, auto tenv, auto rk) {
  const auto rem_cls = [&]() -> AlVal {
    if (al_is_pair(bk) &&
      al_eq(al_head(bk), al_sym("data")) &&
      (!(al_truthy(xal_clauses_have_fallback_p(rem0, tenv))))) {
      const auto rct = xal_clauses_collect_top_ctors(rem0, tenv, AlMap{});
      return xal_append_fast(xal_filter_missing_unguarded(al_reverse(seen_ung), rct, nullptr), rem0);
    } else {
      return rem0;
    }
  }();
  return xal_typed_match_clauses_with(
    rem_cls,
    scrut_str,
    orig_scrut,
    sk,
    vt,
    tsigs,
    tenv,
    rk,
    nullptr,
    AlMap{},
    nullptr,
    nullptr,
    AlMap{},
    nullptr,
    nullptr
  );
}

/// Track exhaustiveness and avoid emitting redundant constructors while lowering unguarded arms.
// local
[[nodiscard]] AlVal xal_typed_match_unguarded_arm(auto clauses, auto scrut_str, auto orig_scrut, auto sk, auto vt, auto tsigs, auto tenv, auto ret_k, auto acc, auto seen_ctors, auto seen_ung, auto cov_wild, auto syn_ctors, auto syn_wild, auto ung_pats, auto bk, auto pat, auto body, auto from_or, auto is_last, auto item) {
  const auto is_or_t_else = al_and(from_or, [&]() -> AlVal { return xal_pat_or_lit_t_p(pat); });
  if ((al_truthy(is_or_t_else) && al_is_pair(bk) && al_truthy(xaln_tag_p(bk, al_sym("data")))) ||
    (al_truthy(xal_utd_p(sk)) &&
      al_is_pair(bk) &&
      (al_truthy(xaln_tag_p(bk, al_sym("data"))) || al_truthy(xaln_tag_p(bk, al_sym("struct")))) &&
      al_truthy(xal_pat_catch_all_like_p(pat, tenv)))) {
    return al_cons(nullptr, nullptr);
  } else {
    return xal_let_ok_or(
      xal_fail_cons,
      (pinfo(xal_typed_match_pat(pat, sk, vt, tenv, (!al_truthy(from_or)), is_last)))(),
      [&]() -> AlVal {
        const auto pstr = al_at_c<0>(pinfo);
        const auto vt1 = al_at_c<1>(pinfo);
        const auto irref = al_if(al_truthy(is_or_t_else), [&]() { return nullptr; }, [&]() { return xal_pat_irrefutable_p(pat, tenv); });
        const auto eta = xal_typed_match_ctor_eta(pat, body, orig_scrut, bk, ret_k, tenv);
        const auto pstr_use = al_if(al_is_null(eta), [&]() { return pstr; }, [&]() { return al_head(eta); });
        const auto br = al_if(al_is_null(eta), [&]() { return xal_typed_progn(body, vt1, tsigs, tenv, ret_k); }, [&]() { return al_cons(ret_k, al_tail(eta)); });
        const auto jk = [&]() -> AlVal {
          if (al_is_null(br)) {
            return nullptr;
          } else if (al_is_null(ret_k)) {
            return al_head(br);
          } else {
            return xal_kind_join(ret_k, al_head(br));
          }
        }();
        if (al_is_null(jk)) {
          return al_cons(nullptr, nullptr);
        } else {
          const auto rk = jk;
          const auto arm = al_cat("| ", pstr_use, " => ", al_tail(br));
          const auto is_wild_cov = al_or(
            irref,
            [&]() -> AlVal {
              return ((!al_truthy(from_or)) &&
                al_eq(pat, true) &&
                al_is_pair(bk) &&
                al_eq(al_head(bk), al_sym("data")));
            }
          );
          const auto cv = [&]() -> AlVal {
            if (al_eq(bk, al_sym("bool"))) {
              return xal_pat_bool_lit(pat);
            } else if (al_eq(pat, true) && al_is_pair(bk) && al_eq(al_head(bk), al_sym("data"))) {
              return nullptr;
            } else {
              return xal_pat_top_ctor_covered(pat, tenv);
            }
          }();
          const auto sc2 = al_if(al_is_null(cv), [&]() { return seen_ctors; }, [&]() { return al_put(seen_ctors, cv, true); });
          const auto syc2 = al_if(al_is_null(cv), [&]() { return syn_ctors; }, [&]() { return al_put(syn_ctors, cv, true); });
          const auto su2 = al_if(al_is_null(cv), [&]() { return seen_ung; }, [&]() { return al_cons(al_cons(cv, item), seen_ung); });
          const auto prev_all_syn = al_and(
            (!al_is_null(acc)),
            [&]() -> AlVal {
              return al_or(
                xal_match_cov_complete_p(bk, syn_ctors, syn_wild, tenv),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(bk),
                    [&]() -> AlVal {
                      return al_and(
                        xaln_tag_p(bk, al_sym("data")),
                        [&]() -> AlVal {
                          return xal_adt_pats_exhaustive_p(al_head(al_tail(bk)), al_reverse(ung_pats), tenv);
                        }
                      );
                    }
                  );
                }
              );
            }
          );
          const auto dup_ctor = ((!al_is_null(cv)) && al_has(syn_ctors, cv));
          const auto acc2 = al_if((al_truthy(prev_all_syn) || al_truthy(dup_ctor)), [&]() { return acc; }, [&]() { return al_cons(arm, acc); });
          return xal_typed_match_clauses_with(
            al_tail(clauses),
            scrut_str,
            orig_scrut,
            sk,
            vt,
            tsigs,
            tenv,
            rk,
            acc2,
            sc2,
            su2,
            al_or(cov_wild, [&]() -> AlVal { return is_wild_cov; }),
            syc2,
            al_or(syn_wild, [&]() -> AlVal { return is_wild_cov; }),
            al_cons(pat, ung_pats)
          );
        }
      }()
    );
  }
}

/// Lower a guarded arm, refining fallthrough only when the guard has no bound variables.
// local
[[nodiscard]] AlVal xal_typed_match_guarded_arm(auto clauses, auto scrut_str, auto orig_scrut, auto sk, auto vt, auto tsigs, auto tenv, auto ret_k, auto acc, auto seen_ung, auto syn_ctors, auto syn_wild, auto ung_pats, auto bk, auto pat, auto guard, auto body, auto from_or) {
  const auto is_or_t_else = al_and(from_or, [&]() -> AlVal { return xal_pat_or_lit_t_p(pat); });
  const auto rem0 = al_tail(clauses);
  if (al_is_null(rem0) ||
    (al_truthy(is_or_t_else) && al_is_pair(bk) && al_truthy(xaln_tag_p(bk, al_sym("data")))) ||
    (al_truthy(xal_utd_p(sk)) &&
      al_is_pair(bk) &&
      (al_truthy(xaln_tag_p(bk, al_sym("data"))) || al_truthy(xaln_tag_p(bk, al_sym("struct")))) &&
      al_truthy(xal_pat_catch_all_like_p(pat, tenv)))) {
    return al_cons(nullptr, nullptr);
  } else {
    return xal_let_ok_or(
      xal_fail_cons,
      (pinfo(xal_typed_match_pat(pat, sk, vt, tenv, (!al_truthy(from_or)), nullptr)))(),
      [&]() -> AlVal {
        const auto pstr = al_at_c<0>(pinfo);
        const auto vt1 = al_at_c<1>(pinfo);
        const auto irref = al_if(al_truthy(is_or_t_else), [&]() { return nullptr; }, [&]() { return xal_pat_irrefutable_p(pat, tenv); });
        const auto gr = xal_typed_expr(guard, vt1, tsigs, tenv, true, al_sym("bool"));
        const auto vt_body = xal_vt_add_nz_from_pred(guard, vt1);
        const auto br = xal_typed_progn(body, vt_body, tsigs, tenv, ret_k);
        const auto jk = [&]() -> AlVal {
          if (al_is_null(br)) {
            return nullptr;
          } else if (al_is_null(ret_k)) {
            return al_head(br);
          } else {
            return xal_kind_join(ret_k, al_head(br));
          }
        }();
        if ((!al_truthy(xal_boolish_p(gr))) || al_is_null(jk)) {
          return al_cons(nullptr, nullptr);
        } else {
          const auto pvars = al_if(al_truthy(irref), [&]() { return xal_collect_pat_vars(pat, xal_tenv_vmap(tenv), nullptr); }, [&]() { return nullptr; });
          const auto safe_vt_rem = al_and(
            irref,
            [&]() -> AlVal {
              return (al_is_null(pvars) ||
                (!(al_truthy(xal_expr_mentions_any_sym_work(al_list(guard), xal_syms_to_map(pvars, AlMap{}))))));
            }
          );
          const auto vt_rem = al_if(al_truthy(safe_vt_rem), [&]() { return xal_vt_add_nz_from_pred(al_list(al_sym("not"), guard), vt); }, [&]() { return vt; });
          const auto rr = xal_typed_match_rem_expr(
            rem0,
            bk,
            seen_ung,
            scrut_str,
            orig_scrut,
            sk,
            vt_rem,
            tsigs,
            tenv,
            jk
          );
          if (al_is_null(al_head(rr))) {
            return al_cons(nullptr, nullptr);
          } else {
            const auto kres = xal_kind_join(jk, al_head(rr));
            if (al_is_null(kres)) {
              return al_cons(nullptr, nullptr);
            } else {
              const auto fall_ty = xal_kind_lean_type(xal_strip_utd(kres));
              const auto garm = al_cat("| ", pstr, " => (if _h_wg : ", al_tail(gr), " then ", al_tail(br), " else __xal_fall ())");
              const auto cv = [&]() -> AlVal {
                if (al_eq(bk, al_sym("bool"))) {
                  return xal_pat_bool_lit(pat);
                } else if (al_eq(pat, true) && al_is_pair(bk) && al_eq(al_head(bk), al_sym("data"))) {
                  return nullptr;
                } else {
                  return xal_pat_top_ctor_covered(pat, tenv);
                }
              }();
              const auto is_wild_syn = al_or(
                irref,
                [&]() -> AlVal {
                  return ((!al_truthy(from_or)) &&
                    al_eq(pat, true) &&
                    al_is_pair(bk) &&
                    al_eq(al_head(bk), al_sym("data")));
                }
              );
              const auto prev_all_syn = al_and(
                (!al_is_null(acc)),
                [&]() -> AlVal {
                  return al_or(
                    xal_match_cov_complete_p(bk, syn_ctors, syn_wild, tenv),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(bk),
                        [&]() -> AlVal {
                          return al_and(
                            xaln_tag_p(bk, al_sym("data")),
                            [&]() -> AlVal {
                              return xal_adt_pats_exhaustive_p(al_head(al_tail(bk)), al_reverse(ung_pats), tenv);
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
              if (al_truthy(prev_all_syn)) {
                return al_cons(kres, al_cat("(match ", scrut_str, " with ", xal_join(al_reverse(acc), " "), ")"));
              } else if ((!al_is_null(cv)) && al_has(syn_ctors, cv)) {
                const auto inner = al_cat("(let __xal_fall : Unit → ", fall_ty, " := fun (_ : Unit) => ", al_tail(rr), "; (match ", scrut_str, " with ", garm, " | _ => __xal_fall ()))");
                return al_cons(kres, xal_typed_match_wrap_acc(acc, scrut_str, bk, syn_ctors, syn_wild, tenv, inner));
              } else {
                const auto syc2 = al_if(al_is_null(cv), [&]() { return syn_ctors; }, [&]() { return al_put(syn_ctors, cv, true); });
                const auto all_syn = xal_match_cov_complete_p(
                  bk,
                  syc2,
                  al_or(syn_wild, [&]() -> AlVal { return is_wild_syn; }),
                  tenv
                );
                const auto arms = al_if(al_truthy(all_syn), [&]() { return al_reverse(al_cons(garm, acc)); }, [&]() { return al_reverse(al_cons("| _ => __xal_fall ()", al_cons(garm, acc))); });
                return al_cons(kres, al_cat("(let __xal_fall : Unit → ", fall_ty, " := fun (_ : Unit) => ", al_tail(rr), "; (match ", scrut_str, " with ", xal_join(arms, " "), "))"));
              }
            }
          }
        }
      }()
    );
  }
}

/// Lower a guarded or-pattern and hoist its shared fallthrough outside all alternatives.
// local
[[nodiscard]] AlVal xal_typed_match_guarded_or(auto clauses, auto scrut_str, auto orig_scrut, auto sk, auto vt, auto tsigs, auto tenv, auto ret_k, auto acc, auto seen_ung, auto syn_ctors, auto syn_wild, auto bk, auto pat, auto guard, auto body, auto top_or) {
  const auto alts = al_if(al_truthy(top_or), [&]() { return xal_or_pat_flat_alts(al_tail(pat), nullptr); }, [&]() { return xal_dist_pat_or(pat, int64_t{64}); });
  const auto rem0 = al_tail(clauses);
  if (al_is_null(alts) || al_is_null(rem0)) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto gr_res = xal_typed_match_guard_alts(
      alts,
      true,
      guard,
      body,
      scrut_str,
      sk,
      bk,
      vt,
      tsigs,
      tenv,
      ret_k
    );
    if (al_is_null(al_head(gr_res))) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto gk = al_head(gr_res);
      const auto rr = xal_typed_match_rem_expr(
        rem0,
        bk,
        seen_ung,
        scrut_str,
        orig_scrut,
        sk,
        vt,
        tsigs,
        tenv,
        gk
      );
      if (al_is_null(al_head(rr))) {
        return al_cons(nullptr, nullptr);
      } else {
        const auto kres = xal_kind_join(gk, al_head(rr));
        if (al_is_null(kres)) {
          return al_cons(nullptr, nullptr);
        } else {
          const auto fall_ty = xal_kind_lean_type(xal_strip_utd(kres));
          const auto gexpr = al_cat("(let __xal_fall : Unit → ", fall_ty, " := fun (_ : Unit) => ", al_tail(rr), "; ", al_tail(gr_res), ")");
          return al_cons(kres, xal_typed_match_wrap_acc(acc, scrut_str, bk, syn_ctors, syn_wild, tenv, gexpr));
        }
      }
    }
  }
}

/// Lowers typed `match` clauses (including `:when` guards and `or` patterns) into an exhaustive Lean expression,
/// hoisting guarded-arm continuations outside pattern binders so failed guards never read shadowed variables.
[[nodiscard]] AlVal xal_typed_match_clauses_with(auto clauses, auto scrut_str, auto orig_scrut, auto sk, auto vt, auto tsigs, auto tenv, auto ret_k, auto acc, auto seen_ctors, auto seen_ung, auto cov_wild, auto syn_ctors, auto syn_wild, auto ung_pats) {
  const auto bk = xal_strip_utd(sk);
  if (al_is_null(clauses)) {
    const auto cov_ok = al_or(
      xal_match_cov_complete_p(bk, seen_ctors, cov_wild, tenv),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(bk),
          [&]() -> AlVal {
            return al_and(
              xaln_tag_p(bk, al_sym("data")),
              [&]() -> AlVal {
                return xal_adt_pats_exhaustive_p(al_head(al_tail(bk)), al_reverse(ung_pats), tenv);
              }
            );
          }
        );
      }
    );
    if (al_is_null(ret_k) || (!al_truthy(cov_ok))) {
      return al_cons(nullptr, nullptr);
    } else {
      return al_cons(ret_k, al_cat("(match ", scrut_str, " with ", xal_join(al_reverse(acc), " "), ")"));
    }
  } else {
    const auto item = al_head(clauses);
    const auto cl = al_if(al_is_vec(item), [&]() { return al_at_c<0>(item); }, [&]() { return item; });
    const auto from_or = al_if(al_is_vec(item), [&]() { return al_at_c<1>(item); }, [&]() { return nullptr; });
    const auto is_last = al_is_null(al_tail(clauses));
    const auto sr = xal_split_match_clause(cl);
    if (al_is_null(al_at_c<0>(sr)) || al_is_null(al_at_c<4>(sr))) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto pat = al_at_c<1>(sr);
      const auto hasg = al_at_c<2>(sr);
      const auto guard = al_at_c<3>(sr);
      const auto body = al_at_c<4>(sr);
      const auto top_or = al_and(
        al_is_pair(pat),
        [&]() -> AlVal {
          return al_and(xal_proper_list_p(pat), [&]() -> AlVal { return xaln_tag_p(pat, al_sym("or")); });
        }
      );
      const auto nested_or = al_and((!al_truthy(top_or)), [&]() -> AlVal { return xal_pat_has_or_p(pat); });
      const auto is_or_pat = al_or(top_or, [&]() -> AlVal { return nested_or; });
      if (al_truthy(is_or_pat) && al_is_null(hasg)) {
        const auto alts = al_if(al_truthy(top_or), [&]() { return al_tail(pat); }, [&]() { return xal_dist_pat_or(pat, int64_t{64}); });
        if (al_is_null(alts)) {
          return al_cons(nullptr, nullptr);
        } else {
          return xal_typed_match_clauses_with(
            xal_match_expand_or_tagged_rev(al_reverse(alts), al_tail(cl), al_tail(clauses)),
            scrut_str,
            orig_scrut,
            sk,
            vt,
            tsigs,
            tenv,
            ret_k,
            acc,
            seen_ctors,
            seen_ung,
            cov_wild,
            syn_ctors,
            syn_wild,
            ung_pats
          );
        }
      } else if (al_truthy(is_or_pat) && (!al_is_null(hasg))) {
        return xal_typed_match_guarded_or(
          clauses,
          scrut_str,
          orig_scrut,
          sk,
          vt,
          tsigs,
          tenv,
          ret_k,
          acc,
          seen_ung,
          syn_ctors,
          syn_wild,
          bk,
          pat,
          guard,
          body,
          top_or
        );
      } else if (!al_is_null(hasg)) {
        return xal_typed_match_guarded_arm(
          clauses,
          scrut_str,
          orig_scrut,
          sk,
          vt,
          tsigs,
          tenv,
          ret_k,
          acc,
          seen_ung,
          syn_ctors,
          syn_wild,
          ung_pats,
          bk,
          pat,
          guard,
          body,
          from_or
        );
      } else {
        return xal_typed_match_unguarded_arm(
          clauses,
          scrut_str,
          orig_scrut,
          sk,
          vt,
          tsigs,
          tenv,
          ret_k,
          acc,
          seen_ctors,
          seen_ung,
          cov_wild,
          syn_ctors,
          syn_wild,
          ung_pats,
          bk,
          pat,
          body,
          from_or,
          is_last,
          item
        );
      }
    }
  }
}

/// Translates a typed `match` expression into Lean `match`, binding non-symbol or shadowed guarded scrutinees in `__xal_tm`.
[[nodiscard]] AlVal xal_typed_match(auto scrut, auto clauses, auto vt, auto tsigs, auto tenv, auto expected_k) {
  if (al_is_null(clauses)) {
    return nullptr;
  } else {
    const auto rs = xal_typed_expr(scrut, vt, tsigs, tenv, nullptr, nullptr);
    if (al_is_null(rs)) {
      return nullptr;
    } else {
      const auto sstr = al_tail(rs);
      const auto tcls = xal_tag_match_clauses(clauses, nullptr, nullptr);
      const auto use_let = al_or(
        (!al_is_sym(scrut)),
        [&]() -> AlVal {
          return al_and(
            xal_match_clauses_have_guard_p(tcls),
            [&]() -> AlVal {
              return xal_match_clauses_bind_sym_p(tcls, scrut, xal_tenv_vmap(tenv));
            }
          );
        }
      );
      const auto sc_id = al_if(al_truthy(use_let), [&]() { return "__xal_tm"; }, [&]() { return sstr; });
      const auto cr = [&]() -> AlVal {
        if (al_truthy(xal_match_has_unsafe_nested_catchall_p(tcls, tenv, AlMap{}))) {
          return al_cons(nullptr, nullptr);
        } else {
          return xal_typed_match_clauses_with(
            tcls,
            sc_id,
            scrut,
            al_head(rs),
            vt,
            tsigs,
            tenv,
            expected_k,
            nullptr,
            AlMap{},
            nullptr,
            nullptr,
            AlMap{},
            nullptr,
            nullptr
          );
        }
      }();
      if (al_is_null(al_head(cr))) {
        return nullptr;
      } else if (al_truthy(use_let)) {
        return al_cons(al_head(cr), al_cat("(let __xal_tm : ", xal_kind_lean_type(al_head(rs)), " := ", sstr, "; ", al_tail(cr), ")"));
      } else {
        return cr;
      }
    }
  }
}

/// Identifies typed packed-vector and length-indexed boxed-vector kinds whose `(len v)` lowers to `Int.ofNat v.length`.
[[nodiscard]] AlVal xal_typed_vec_len_kind_p(auto k) {
  return (al_eq(k, al_sym("i64vec")) ||
    al_eq(k, al_sym("f64vec")) ||
    al_eq(k, al_sym("f32vec")) ||
    al_eq(k, al_sym("i32vec")) ||
    al_eq(k, al_sym("u8vec")) ||
    al_eq(k, al_sym("bvec")));
}

/// Wraps a translated non-optional value of kind `ik` into `(some ...)` when expected kind is `(opt ik)`.
[[nodiscard]] AlVal xal_opt_coerce_res(auto r, auto exp_k) {
  if (al_is_null(r)) {
    return nullptr;
  } else if (al_truthy(xal_opt_kind_p(exp_k)) &&
    (!al_truthy(xal_opt_kind_p(xal_strip_utd(al_head(r))))) &&
    al_truthy(xal_kind_boundary_ok_p(al_head(r), al_head(al_tail(exp_k)), nullptr))) {
    return al_cons(exp_k, al_cat("(some ", al_tail(r), ")"));
  } else {
    return r;
  }
}

/// Recognizes an `if` condition testing nullness of an `(opt ik)` variable in `vt`, returning `(vec var ik null-is-then)` or nil.
[[nodiscard]] AlVal xal_opt_if_var(auto cond_e, auto vt) {
  if (al_is_sym(cond_e) &&
    (!al_is_null(cond_e)) &&
    al_has(vt, cond_e) &&
    al_truthy(xal_opt_kind_p(al_get(vt, cond_e)))) {
    return std::vector<AlVal>{cond_e, al_head(al_tail(al_get(vt, cond_e))), nullptr};
  } else if (al_is_pair(cond_e) &&
    al_truthy(xal_proper_list_p(cond_e)) &&
    (xal_proper_list_len(cond_e) == int64_t{2}) &&
    al_eq(al_head(cond_e), al_sym("null")) &&
    al_is_sym(al_head(al_tail(cond_e))) &&
    al_has(vt, al_head(al_tail(cond_e))) &&
    al_truthy(xal_opt_kind_p(al_get(vt, al_head(al_tail(cond_e)))))) {
    return std::vector<AlVal>{
      al_head(al_tail(cond_e)),
      al_head(al_tail(al_get(vt, al_head(al_tail(cond_e))))),
      true,
    };
  } else if (al_is_pair(cond_e) &&
    al_truthy(xal_proper_list_p(cond_e)) &&
    (xal_proper_list_len(cond_e) == int64_t{2}) &&
    al_eq(al_head(cond_e), al_sym("not"))) {
    const auto in = xal_opt_if_var(al_head(al_tail(cond_e)), vt);
    if (al_is_null(in)) {
      return nullptr;
    } else {
      return std::vector<AlVal>{al_at_c<0>(in), al_at_c<1>(in), (!al_truthy(al_at_c<2>(in)))};
    }
  } else {
    return nullptr;
  }
}

/// Translates an f32 operation's input, rounding integers to f32 before widening for the typed model.
[[nodiscard]] AlVal xal_typed_as_float(auto expr, auto vt, auto tsigs, auto tenv) {
  const auto r = xal_typed_expr(expr, vt, tsigs, tenv, nullptr, al_sym("float"));
  if (al_is_null(r)) {
    return nullptr;
  } else if (al_truthy(xaln_tag_p(r, al_sym("float")))) {
    return al_tail(r);
  } else if (al_truthy(xaln_tag_p(r, al_sym("int")))) {
    return al_cat("(aIntToF32Float ", al_tail(r), ")");
  } else {
    return nullptr;
  }
}

/// Translates literal `f32-vec-from-list` elements into Lean `Float` expressions rounded via `aF32Cast`.
[[nodiscard]] AlVal xal_typed_float_list(auto xs, auto vt, auto tsigs, auto tenv, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto s = xal_typed_as_float(al_head(xs), vt, tsigs, tenv);
    if (al_is_null(s)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_typed_float_list(
        al_tail(xs),
        vt,
        tsigs,
        tenv,
        al_cons(al_cat("(aF32Cast ", s, ")"), acc)
      );
    }
  }
}

/// Translates literal `i32`/`u8`-vec-from-list elements into Lean `Int` terms optionally wrapped with a range helper.
[[nodiscard]] AlVal xal_typed_int_list(auto xs, auto vt, auto tsigs, auto tenv, auto wrap_fn, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto r = xal_typed_expr(al_head(xs), vt, tsigs, tenv, nullptr, al_sym("int"));
    if (al_is_null(r) || (!(al_truthy(xaln_tag_p(r, al_sym("int")))))) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_typed_int_list(
        al_tail(xs),
        vt,
        tsigs,
        tenv,
        wrap_fn,
        al_cons(al_if(al_is_null(wrap_fn), [&]() { return al_tail(r); }, [&]() { return al_cat("(", wrap_fn, " ", al_tail(r), ")"); }), acc)
      );
    }
  }
}

/// Detects calls to typed user functions inside `and`/`or` tails so short-circuiting uses dependent `if _h :`.
[[nodiscard]] AlVal xal_expr_has_tsigs_call_p(auto work, auto tsigs) {
  if (al_is_null(work)) {
    return nullptr;
  } else {
    const auto e = al_head(work);
    const auto rem = al_tail(work);
    if (al_is_vec(e)) {
      return xal_expr_has_tsigs_call_p(rem, tsigs);
    } else if (!al_is_pair(e)) {
      return xal_expr_has_tsigs_call_p(rem, tsigs);
    } else {
      const auto hd = al_head(e);
      if (al_is_sym(hd) && al_eq(hd, al_sym("quote"))) {
        return xal_expr_has_tsigs_call_p(rem, tsigs);
      } else if (al_is_sym(hd) && al_has(tsigs, hd)) {
        return true;
      } else {
        const auto next = al_if(al_truthy(xal_proper_list_p(e)), [&]() { return xal_rev_append(e, rem); }, [&]() { return rem; });
        return xal_expr_has_tsigs_call_p(next, tsigs);
      }
    }
  }
}

/// Emits short-circuiting `and` via nested dependent `if _h :` expressions so later clauses receive earlier refinements.
[[nodiscard]] AlVal xal_typed_and_dep(auto args, auto vt, auto tsigs, auto tenv) {
  if (al_is_null(args)) {
    return al_cons(al_sym("bool"), "true");
  } else if (al_is_null(al_tail(args))) {
    const auto r = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, al_sym("bool"));
    if (al_truthy(xal_boolish_p(r))) {
      return r;
    } else {
      return nullptr;
    }
  } else {
    const auto r1 = xal_typed_expr(al_head(args), vt, tsigs, tenv, true, al_sym("bool"));
    if (!al_truthy(xal_boolish_p(r1))) {
      return nullptr;
    } else {
      const auto vt1 = xal_vt_add_nz_from_pred(al_head(args), vt);
      const auto r2 = xal_typed_and_dep(al_tail(args), vt1, tsigs, tenv);
      if (al_is_null(r2)) {
        return nullptr;
      } else {
        return al_cons(al_head(r2), al_cat("(if _h : ", al_tail(r1), " then ", al_tail(r2), " else false)"));
      }
    }
  }
}

/// Emits short-circuiting `or` via nested dependent `if _h :` expressions, refining later clauses with negated tests.
[[nodiscard]] AlVal xal_typed_or_dep(auto args, auto vt, auto tsigs, auto tenv) {
  if (al_is_null(args)) {
    return al_cons(al_sym("bool"), "false");
  } else if (al_is_null(al_tail(args))) {
    const auto r = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, al_sym("bool"));
    if (al_truthy(xal_boolish_p(r))) {
      return r;
    } else {
      return nullptr;
    }
  } else {
    const auto r1 = xal_typed_expr(al_head(args), vt, tsigs, tenv, true, al_sym("bool"));
    if (!al_truthy(xal_boolish_p(r1))) {
      return nullptr;
    } else {
      const auto vt1 = xal_vt_add_nz_from_pred(al_list(al_sym("not"), al_head(args)), vt);
      const auto r2 = xal_typed_or_dep(al_tail(args), vt1, tsigs, tenv);
      if (al_is_null(r2)) {
        return nullptr;
      } else {
        return al_cons(xal_andor_kind(al_sym("or"), al_list(al_head(r1), al_head(r2))), al_cat("(if _h : ", al_tail(r1), " then true else ", al_tail(r2), ")"));
      }
    }
  }
}

/// Evaluates parallel `let` initializers into sequential `__xal_pb_N` temps to preserve non-recursive scoping in Lean.
[[nodiscard]] AlVal xal_emit_par_let_temps(auto pnames, auto vstrs, auto bstr, auto idx, auto tnames) {
  if (al_is_null(vstrs)) {
    return xal_typed_let_star_emit(pnames, al_reverse(tnames), bstr);
  } else {
    const auto tn = al_cat("__xal_pb_", al_str(idx));
    return al_cat("(let ", tn, " := ", al_head(vstrs), "; ", xal_emit_par_let_temps(
      pnames,
      al_tail(vstrs),
      bstr,
      al_fx_add(idx, int64_t{1}),
      al_cons(tn, tnames)
    ), ")");
  }
}

/// Translates an expression into native Lean typed syntax and taints untrusted `bool` results into `'tbool` (a newtype
/// `<n>-p` predicate is canonical t/nil and stays `'bool`).
[[nodiscard]] AlVal xal_typed_expr(auto expr, auto vt, auto tsigs, auto tenv, auto prop_ctx, auto expected_k) {
  const auto ek = xal_strip_utd(expected_k);
  const auto r = xal_typed_expr_core(expr, vt, tsigs, tenv, prop_ctx, ek);
  return xal_opt_coerce_res(
    [&]() -> AlVal {
      if (al_is_pair(expr) &&
        al_is_sym(al_head(expr)) &&
        (!(al_has(vt, al_head(expr)))) &&
        (!(al_is_null(xal_t21a_pred_nt(al_head(expr), xal_tenv_smap(tenv)))))) {
        return r;
      } else {
        return xal_taint_result(expr, tsigs, r);
      }
    }(),
    ek
  );
}

/// Verify argument kinds and emit the selected ADT constructor.
// local
[[nodiscard]] AlVal xal_typed_expr_adt(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto expected_k, auto vmap, auto smap, auto dmap) {
  const auto vi = al_get(vmap, hd);
  const auto tname = al_at_c<0>(vi);
  const auto vname = al_at_c<1>(vi);
  const auto ftypes = al_at_c<3>(vi);
  const auto tps = al_at_c<4>(vi);
  const auto cname = al_cat(xal_lean_type_ident(tname), ".", xal_lean_variant_ident(vname));
  if (!(len == xal_proper_list_len(ftypes))) {
    return nullptr;
  } else if (al_is_null(tps)) {
    if (al_truthy(xal_any_aval_field_guarded_p(ftypes, nullptr, nullptr, smap, dmap))) {
      return nullptr;
    } else {
      const auto fkinds = xal_field_kinds_list(ftypes, smap, dmap, nullptr);
      return xal_let_ok_nil(
        (astrs(xal_typed_call_args(args, fkinds, vt, tsigs, tenv, nullptr)))(),
        al_cons(al_list(al_sym("data"), tname, nullptr), al_if(al_is_null(astrs), [&]() { return cname; }, [&]() { return al_cat("(", cname, " ", xal_join(astrs, " "), ")"); }))
      );
    }
  } else {
    const auto exp_targs = [&]() -> AlVal {
      if (al_is_pair(expected_k) &&
        al_truthy(xaln_tag_p(expected_k, al_sym("data"))) &&
        al_eq(al_head(al_tail(expected_k)), tname)) {
        return xal_kind_targs(expected_k);
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(exp_targs)) {
      const auto tp_env = xal_make_tp_env(tps, exp_targs, AlMap{});
      if (al_truthy(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap))) {
        return nullptr;
      } else {
        const auto fkinds = xal_field_kinds_list_in(ftypes, tp_env, smap, dmap, nullptr);
        return xal_let_ok_nil(
          (astrs(xal_typed_call_args(args, fkinds, vt, tsigs, tenv, nullptr)))(),
          [&]() -> AlVal {
            const auto app = al_if(al_is_null(astrs), [&]() { return cname; }, [&]() { return al_cat(cname, " ", xal_join(astrs, " ")); });
            return al_cons(expected_k, al_cat("(", app, " : ", xal_kind_lean_type(expected_k), ")"));
          }()
        );
      }
    } else {
      const auto ir = xal_typed_infer_ctor_args(args, ftypes, tps, AlMap{}, vt, tsigs, tenv, nullptr);
      if (al_is_null(al_head(ir))) {
        return nullptr;
      } else {
        const auto tp_env = al_head(al_tail(ir));
        const auto astrs = al_tail(al_tail(ir));
        if (al_truthy(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap))) {
          return nullptr;
        } else {
          return xal_let_ok_nil(
            (tr(xal_resolve_targs_from_map(tps, tp_env, nullptr)))(),
            [&]() -> AlVal {
              const auto rk = al_list(al_sym("data"), tname, tr);
              const auto app = al_if(al_is_null(astrs), [&]() { return cname; }, [&]() { return al_cat(cname, " ", xal_join(astrs, " ")); });
              return al_cons(rk, al_cat("(", app, " : ", xal_kind_lean_type(rk), ")"));
            }()
          );
        }
      }
    }
  }
}

/// Check and emit structure construction, field reads, and functional updates.
// local
[[nodiscard]] AlVal xal_typed_expr_struct(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto expected_k, auto sop, auto smap, auto dmap) {
  const auto opinfo = al_get(sop, hd);
  const auto okind = al_at_c<0>(opinfo);
  const auto sn = al_at_c<1>(opinfo);
  const auto tps = al_at_c<4>(opinfo);
  if (al_eq(okind, al_sym("make"))) {
    const auto ftypes = al_at_c<3>(opinfo);
    const auto mkname = al_cat(xal_lean_type_ident(sn), ".mk");
    if (!(len == xal_proper_list_len(ftypes))) {
      return nullptr;
    } else if (al_is_null(tps)) {
      if (al_truthy(xal_any_aval_field_guarded_p(ftypes, nullptr, nullptr, smap, dmap))) {
        return nullptr;
      } else {
        const auto fkinds = xal_field_kinds_list(ftypes, smap, dmap, nullptr);
        return xal_let_ok_nil(
          (astrs(xal_typed_call_args(args, fkinds, vt, tsigs, tenv, nullptr)))(),
          al_cons(al_list(al_sym("struct"), sn, nullptr), al_if(al_is_null(astrs), [&]() { return mkname; }, [&]() { return al_cat("(", mkname, " ", xal_join(astrs, " "), ")"); }))
        );
      }
    } else {
      const auto exp_targs = [&]() -> AlVal {
        if (al_is_pair(expected_k) &&
          al_truthy(xaln_tag_p(expected_k, al_sym("struct"))) &&
          al_eq(al_head(al_tail(expected_k)), sn)) {
          return xal_kind_targs(expected_k);
        } else {
          return nullptr;
        }
      }();
      if (!al_is_null(exp_targs)) {
        const auto tp_env = xal_make_tp_env(tps, exp_targs, AlMap{});
        if (al_truthy(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap))) {
          return nullptr;
        } else {
          const auto fkinds = xal_field_kinds_list_in(ftypes, tp_env, smap, dmap, nullptr);
          return xal_let_ok_nil(
            (astrs(xal_typed_call_args(args, fkinds, vt, tsigs, tenv, nullptr)))(),
            [&]() -> AlVal {
              const auto app = al_if(al_is_null(astrs), [&]() { return mkname; }, [&]() { return al_cat(mkname, " ", xal_join(astrs, " ")); });
              return al_cons(expected_k, al_cat("(", app, " : ", xal_kind_lean_type(expected_k), ")"));
            }()
          );
        }
      } else {
        const auto ir = xal_typed_infer_ctor_args(args, ftypes, tps, AlMap{}, vt, tsigs, tenv, nullptr);
        if (al_is_null(al_head(ir))) {
          return nullptr;
        } else {
          const auto tp_env = al_head(al_tail(ir));
          const auto astrs = al_tail(al_tail(ir));
          if (al_truthy(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap))) {
            return nullptr;
          } else {
            return xal_let_ok_nil(
              (tr(xal_resolve_targs_from_map(tps, tp_env, nullptr)))(),
              [&]() -> AlVal {
                const auto rk = al_list(al_sym("struct"), sn, tr);
                const auto app = al_if(al_is_null(astrs), [&]() { return mkname; }, [&]() { return al_cat(mkname, " ", xal_join(astrs, " ")); });
                return al_cons(rk, al_cat("(", app, " : ", xal_kind_lean_type(rk), ")"));
              }()
            );
          }
        }
      }
    }
  } else if (al_eq(okind, al_sym("get")) && (len == int64_t{1})) {
    const auto r0 = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, nullptr);
    if (al_is_null(r0) ||
      (!al_is_pair(xal_strip_utd(al_head(r0)))) ||
      (!(al_truthy(xaln_tag_p(xal_strip_utd(al_head(r0)), al_sym("struct"))))) ||
      (!(al_eq(al_head(al_tail(xal_strip_utd(al_head(r0)))), sn)))) {
      return nullptr;
    } else {
      const auto tp_env = xal_make_tp_env(tps, xal_kind_targs(xal_strip_utd(al_head(r0))), AlMap{});
      if (al_truthy(xal_aval_field_guarded_p(al_at_c<3>(opinfo), tps, tp_env, smap, dmap))) {
        return nullptr;
      } else {
        const auto fk0 = xal_field_type_kind_in(al_at_c<3>(opinfo), tp_env, smap, dmap);
        const auto fk = al_if(al_is_null(tps), [&]() { return fk0; }, [&]() { return xal_utd_kind(fk0); });
        return al_cons(fk, al_cat(al_tail(r0), ".", xal_lean_ident(al_at_c<2>(opinfo))));
      }
    }
  } else if (al_eq(okind, al_sym("set")) && (len == int64_t{2})) {
    const auto r0 = xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, nullptr);
    if (al_is_null(r0) ||
      (!al_is_pair(xal_strip_utd(al_head(r0)))) ||
      (!(al_truthy(xaln_tag_p(xal_strip_utd(al_head(r0)), al_sym("struct"))))) ||
      (!(al_eq(al_head(al_tail(xal_strip_utd(al_head(r0)))), sn)))) {
      return nullptr;
    } else {
      const auto tp_env = xal_make_tp_env(tps, xal_kind_targs(xal_strip_utd(al_head(r0))), AlMap{});
      if (al_truthy(xal_aval_field_guarded_p(al_at_c<3>(opinfo), tps, tp_env, smap, dmap))) {
        return nullptr;
      } else {
        const auto fk = xal_field_type_kind_in(al_at_c<3>(opinfo), tp_env, smap, dmap);
        const auto r1 = xal_typed_expr(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, fk);
        if ((!al_is_null(r1)) && al_truthy(xal_kind_boundary_ok_p(al_head(r1), fk, true))) {
          return al_cons(xal_strip_utd(al_head(r0)), al_cat("{ ", al_tail(r0), " with ", xal_lean_ident(al_at_c<2>(opinfo)), " := ", al_tail(r1), " }"));
        } else {
          return nullptr;
        }
      }
    }
  } else {
    return nullptr;
  }
}

/// Check i64-vector operations against index, length, and element facts.
// local
[[nodiscard]] AlVal xal_typed_expr_i64_vectors(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto prop_ctx, auto expected_k, auto vmap, auto sop, auto smap, auto dmap) {
  if (al_truthy(xal_t21c_vecx_op_p(hd))) {
    return xal_t21c_typed_expr(hd, args, len, vt, tsigs, tenv, nullptr);
  } else if (al_eq(hd, al_sym("i64-vec-len")) && (len == int64_t{1})) {
    const auto r = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, al_sym("i64vec"));
    if ((!al_is_null(r)) && al_truthy(xaln_tag_p(r, al_sym("i64vec")))) {
      return al_cons(al_sym("int"), al_cat("(aI64VecLenTyped ", al_tail(r), ")"));
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("i64-vec-make")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_i64vec_safe_p(al_sym("i64-vec-make"), args, vt)))) {
      return nullptr;
    } else {
      const auto r0 = xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, al_sym("int"));
      const auto r1 = xal_typed_expr(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, al_sym("int"));
      if ((!al_is_null(r0)) &&
        (!al_is_null(r1)) &&
        al_truthy(xaln_tag_p(r0, al_sym("int"))) &&
        al_truthy(xaln_tag_p(r1, al_sym("int")))) {
        return al_cons(al_sym("i64vec"), al_cat("(aI64VecMakeTyped ", al_tail(r0), " ", al_tail(r1), ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("i64-vec-ref")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_i64vec_safe_p(al_sym("i64-vec-ref"), args, vt)))) {
      return nullptr;
    } else {
      const auto r0 = xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, al_sym("i64vec"));
      const auto r1 = xal_typed_expr(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, al_sym("int"));
      if ((!al_is_null(r0)) &&
        (!al_is_null(r1)) &&
        al_truthy(xaln_tag_p(r0, al_sym("i64vec"))) &&
        al_truthy(xaln_tag_p(r1, al_sym("int")))) {
        return al_cons(al_sym("int"), al_cat("(aI64VecRefTyped ", al_tail(r0), " ", al_tail(r1), ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("i64-vec-set")) && (len == int64_t{3})) {
    if (!(al_truthy(xal_i64vec_safe_p(al_sym("i64-vec-set"), args, vt)))) {
      return nullptr;
    } else {
      const auto r0 = xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, al_sym("i64vec"));
      const auto r1 = xal_typed_expr(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, al_sym("int"));
      const auto r2 = xal_typed_expr(al_nth(int64_t{2}, args), vt, tsigs, tenv, nullptr, al_sym("int"));
      if ((!al_is_null(r0)) &&
        (!al_is_null(r1)) &&
        (!al_is_null(r2)) &&
        al_truthy(xaln_tag_p(r0, al_sym("i64vec"))) &&
        al_truthy(xaln_tag_p(r1, al_sym("int"))) &&
        al_truthy(xaln_tag_p(r2, al_sym("int")))) {
        return al_cons(al_sym("i64vec"), al_cat("(aI64VecSetTyped ", al_tail(r0), " ", al_tail(r1), " ", al_tail(r2), ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("i64-vec-sum")) && (len == int64_t{1})) {
    const auto r = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, al_sym("i64vec"));
    if ((!al_is_null(r)) && al_truthy(xaln_tag_p(r, al_sym("i64vec")))) {
      return al_cons(al_sym("int"), al_cat("(aSumInts ", al_tail(r), ")"));
    } else {
      return nullptr;
    }
  } else {
    return xal_typed_expr_f32_vectors(
      hd,
      args,
      len,
      vt,
      tsigs,
      tenv,
      prop_ctx,
      expected_k,
      vmap,
      sop,
      smap,
      dmap
    );
  }
}

/// Lower f32-vector construction and lane operations after typed bounds checks.
// local
[[nodiscard]] AlVal xal_typed_expr_f32_vectors(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto prop_ctx, auto expected_k, auto vmap, auto sop, auto smap, auto dmap) {
  if (al_eq(hd, al_sym("f32-vec-len")) && (len == int64_t{1})) {
    const auto r = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, al_sym("f32vec"));
    if ((!al_is_null(r)) && al_truthy(xaln_tag_p(r, al_sym("f32vec")))) {
      return al_cons(al_sym("int"), al_cat("(aF32VecLenTyped ", al_tail(r), ")"));
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("f32-vec-make")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("f32-vec-make"), args, vt)))) {
      return nullptr;
    } else {
      const auto r0 = xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, al_sym("int"));
      const auto s1 = xal_typed_as_float(al_nth(int64_t{1}, args), vt, tsigs, tenv);
      if ((!al_is_null(r0)) && al_truthy(xaln_tag_p(r0, al_sym("int"))) && (!al_is_null(s1))) {
        return al_cons(al_sym("f32vec"), al_cat("(aF32VecMakeTyped ", al_tail(r0), " ", s1, ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("f32-vec-from-list")) && (len == int64_t{1})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("f32-vec-from-list"), args, vt)))) {
      return nullptr;
    } else {
      return xal_let_ok_nil(
        lr(xal_literal_list_elems(al_head(args)))(fr(xal_typed_float_list(lr, vt, tsigs, tenv, nullptr))),
        al_cons(al_sym("f32vec"), al_cat("[", xal_join(fr, ", "), "]"))
      );
    }
  } else if (al_eq(hd, al_sym("f32-vec-ref")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("f32-vec-ref"), args, vt)))) {
      return nullptr;
    } else {
      return xaln_emit_binop(
        xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, al_sym("f32vec")),
        xal_typed_expr(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, al_sym("int")),
        al_sym("f32vec"),
        al_sym("int"),
        al_sym("float"),
        "(aF32VecRefTyped "
      );
    }
  } else if (al_eq(hd, al_sym("f32-vec-set")) && (len == int64_t{3})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("f32-vec-set"), args, vt)))) {
      return nullptr;
    } else {
      const auto r0 = xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, al_sym("f32vec"));
      const auto r1 = xal_typed_expr(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, al_sym("int"));
      const auto s2 = xal_typed_as_float(al_nth(int64_t{2}, args), vt, tsigs, tenv);
      if ((!al_is_null(r0)) &&
        (!al_is_null(r1)) &&
        (!al_is_null(s2)) &&
        al_truthy(xaln_tag_p(r0, al_sym("f32vec"))) &&
        al_truthy(xaln_tag_p(r1, al_sym("int")))) {
        return al_cons(al_sym("f32vec"), al_cat("(aF32VecSetTyped ", al_tail(r0), " ", al_tail(r1), " ", s2, ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("f32-vec-add")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("f32-vec-add"), args, vt)))) {
      return nullptr;
    } else {
      return xaln_emit_binop(
        xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, al_sym("f32vec")),
        xal_typed_expr(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, al_sym("f32vec")),
        al_sym("f32vec"),
        al_sym("f32vec"),
        al_sym("f32vec"),
        "(aF32VecAddTyped "
      );
    }
  } else if (al_eq(hd, al_sym("f32-vec-scale")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("f32-vec-scale"), args, vt)))) {
      return nullptr;
    } else {
      const auto r0 = xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, al_sym("f32vec"));
      const auto s1 = xal_typed_as_float(al_nth(int64_t{1}, args), vt, tsigs, tenv);
      if ((!al_is_null(r0)) && al_truthy(xaln_tag_p(r0, al_sym("f32vec"))) && (!al_is_null(s1))) {
        return al_cons(al_sym("f32vec"), al_cat("(aF32VecScaleTyped ", al_tail(r0), " ", s1, ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("f32-vec-dot")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("f32-vec-dot"), args, vt)))) {
      return nullptr;
    } else {
      return xaln_emit_binop(
        xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, al_sym("f32vec")),
        xal_typed_expr(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, al_sym("f32vec")),
        al_sym("f32vec"),
        al_sym("f32vec"),
        al_sym("float"),
        "(aF32VecDotTyped "
      );
    }
  } else if (al_eq(hd, al_sym("f32-vec-sum")) && (len == int64_t{1})) {
    const auto r = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, al_sym("f32vec"));
    if ((!al_is_null(r)) && al_truthy(xaln_tag_p(r, al_sym("f32vec")))) {
      return al_cons(al_sym("float"), al_cat("(aF32VecSumTyped ", al_tail(r), ")"));
    } else {
      return nullptr;
    }
  } else {
    return xal_typed_expr_i32_vectors(
      hd,
      args,
      len,
      vt,
      tsigs,
      tenv,
      prop_ctx,
      expected_k,
      vmap,
      sop,
      smap,
      dmap
    );
  }
}

/// Lower signed narrow-vector operations in the unboxed model.
// local
[[nodiscard]] AlVal xal_typed_expr_i32_vectors(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto prop_ctx, auto expected_k, auto vmap, auto sop, auto smap, auto dmap) {
  if (al_eq(hd, al_sym("i32-vec-len")) && (len == int64_t{1})) {
    const auto r = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, al_sym("i32vec"));
    if ((!al_is_null(r)) && al_truthy(xaln_tag_p(r, al_sym("i32vec")))) {
      return al_cons(al_sym("int"), al_cat("(aI32VecLenTyped ", al_tail(r), ")"));
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("i32-vec-make")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("i32-vec-make"), args, vt)))) {
      return nullptr;
    } else {
      return xaln_emit_binop(
        xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, al_sym("int")),
        xal_typed_expr(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, al_sym("int")),
        al_sym("int"),
        al_sym("int"),
        al_sym("i32vec"),
        "(aI32VecMakeTyped "
      );
    }
  } else if (al_eq(hd, al_sym("i32-vec-from-list")) && (len == int64_t{1})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("i32-vec-from-list"), args, vt)))) {
      return nullptr;
    } else {
      return xal_let_ok_nil(
        lr(xal_literal_list_elems(al_head(args)))(ir(xal_typed_int_list(lr, vt, tsigs, tenv, "aI32Wrap", nullptr))),
        al_cons(al_sym("i32vec"), al_cat("[", xal_join(ir, ", "), "]"))
      );
    }
  } else if (al_eq(hd, al_sym("i32-vec-ref")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("i32-vec-ref"), args, vt)))) {
      return nullptr;
    } else {
      return xaln_emit_binop(
        xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, al_sym("i32vec")),
        xal_typed_expr(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, al_sym("int")),
        al_sym("i32vec"),
        al_sym("int"),
        al_sym("int"),
        "(aI32VecRefTyped "
      );
    }
  } else if (al_eq(hd, al_sym("i32-vec-set")) && (len == int64_t{3})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("i32-vec-set"), args, vt)))) {
      return nullptr;
    } else {
      const auto r0 = xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, al_sym("i32vec"));
      const auto r1 = xal_typed_expr(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, al_sym("int"));
      const auto r2 = xal_typed_expr(al_nth(int64_t{2}, args), vt, tsigs, tenv, nullptr, al_sym("int"));
      if ((!al_is_null(r0)) &&
        (!al_is_null(r1)) &&
        (!al_is_null(r2)) &&
        al_truthy(xaln_tag_p(r0, al_sym("i32vec"))) &&
        al_truthy(xaln_tag_p(r1, al_sym("int"))) &&
        al_truthy(xaln_tag_p(r2, al_sym("int")))) {
        return al_cons(al_sym("i32vec"), al_cat("(aI32VecSetTyped ", al_tail(r0), " ", al_tail(r1), " ", al_tail(r2), ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("i32-vec-add")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("i32-vec-add"), args, vt)))) {
      return nullptr;
    } else {
      return xaln_emit_binop(
        xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, al_sym("i32vec")),
        xal_typed_expr(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, al_sym("i32vec")),
        al_sym("i32vec"),
        al_sym("i32vec"),
        al_sym("i32vec"),
        "(aI32VecAddTyped "
      );
    }
  } else if (al_eq(hd, al_sym("i32-vec-dot")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("i32-vec-dot"), args, vt)))) {
      return nullptr;
    } else {
      return xaln_emit_binop(
        xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, al_sym("i32vec")),
        xal_typed_expr(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, al_sym("i32vec")),
        al_sym("i32vec"),
        al_sym("i32vec"),
        al_sym("int"),
        "(aI32VecDotTyped "
      );
    }
  } else if (al_eq(hd, al_sym("i32-vec-sum")) && (len == int64_t{1})) {
    const auto r = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, al_sym("i32vec"));
    if ((!al_is_null(r)) && al_truthy(xaln_tag_p(r, al_sym("i32vec")))) {
      return al_cons(al_sym("int"), al_cat("(aSumInts ((", al_tail(r), ").map aI32Wrap))"));
    } else {
      return nullptr;
    }
  } else {
    return xal_typed_expr_u8_vectors(
      hd,
      args,
      len,
      vt,
      tsigs,
      tenv,
      prop_ctx,
      expected_k,
      vmap,
      sop,
      smap,
      dmap
    );
  }
}

/// Check byte-vector operations and the bounded start index of a search.
// local
[[nodiscard]] AlVal xal_typed_expr_u8_vectors(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto prop_ctx, auto expected_k, auto vmap, auto sop, auto smap, auto dmap) {
  if (al_eq(hd, al_sym("u8-vec-len")) && (len == int64_t{1})) {
    const auto r = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, al_sym("u8vec"));
    if ((!al_is_null(r)) && al_truthy(xaln_tag_p(r, al_sym("u8vec")))) {
      return al_cons(al_sym("int"), al_cat("(aU8VecLenTyped ", al_tail(r), ")"));
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("u8-vec-make")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("u8-vec-make"), args, vt)))) {
      return nullptr;
    } else {
      return xaln_emit_binop(
        xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, al_sym("int")),
        xal_typed_expr(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, al_sym("int")),
        al_sym("int"),
        al_sym("int"),
        al_sym("u8vec"),
        "(aU8VecMakeTyped "
      );
    }
  } else if (al_eq(hd, al_sym("u8-vec-from-list")) && (len == int64_t{1})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("u8-vec-from-list"), args, vt)))) {
      return nullptr;
    } else {
      return xal_let_ok_nil(
        lr(xal_literal_list_elems(al_head(args)))(ir(xal_typed_int_list(lr, vt, tsigs, tenv, "aU8Wrap", nullptr))),
        al_cons(al_sym("u8vec"), al_cat("[", xal_join(ir, ", "), "]"))
      );
    }
  } else if (al_eq(hd, al_sym("u8-vec-ref")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("u8-vec-ref"), args, vt)))) {
      return nullptr;
    } else {
      return xaln_emit_binop(
        xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, al_sym("u8vec")),
        xal_typed_expr(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, al_sym("int")),
        al_sym("u8vec"),
        al_sym("int"),
        al_sym("int"),
        "(aU8VecRefTyped "
      );
    }
  } else if (al_eq(hd, al_sym("u8-vec-set")) && (len == int64_t{3})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("u8-vec-set"), args, vt)))) {
      return nullptr;
    } else {
      const auto r0 = xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, al_sym("u8vec"));
      const auto r1 = xal_typed_expr(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, al_sym("int"));
      const auto r2 = xal_typed_expr(al_nth(int64_t{2}, args), vt, tsigs, tenv, nullptr, al_sym("int"));
      if ((!al_is_null(r0)) &&
        (!al_is_null(r1)) &&
        (!al_is_null(r2)) &&
        al_truthy(xaln_tag_p(r0, al_sym("u8vec"))) &&
        al_truthy(xaln_tag_p(r1, al_sym("int"))) &&
        al_truthy(xaln_tag_p(r2, al_sym("int")))) {
        return al_cons(al_sym("u8vec"), al_cat("(aU8VecSetTyped ", al_tail(r0), " ", al_tail(r1), " ", al_tail(r2), ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("u8-vec-find")) && (len == int64_t{3})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("u8-vec-find"), args, vt)))) {
      return nullptr;
    } else {
      const auto r0 = xal_typed_expr(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, al_sym("u8vec"));
      const auto r1 = xal_typed_expr(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, al_sym("int"));
      const auto r2 = xal_typed_expr(al_nth(int64_t{2}, args), vt, tsigs, tenv, nullptr, al_sym("int"));
      if ((!al_is_null(r0)) &&
        (!al_is_null(r1)) &&
        (!al_is_null(r2)) &&
        al_truthy(xaln_tag_p(r0, al_sym("u8vec"))) &&
        al_truthy(xaln_tag_p(r1, al_sym("int"))) &&
        al_truthy(xaln_tag_p(r2, al_sym("int")))) {
        return al_cons(al_sym("int"), al_cat("(aU8VecFindTyped ", al_tail(r0), " ", al_tail(r1), " ", al_tail(r2), ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("u8-vec-sum")) && (len == int64_t{1})) {
    const auto r = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, al_sym("u8vec"));
    if ((!al_is_null(r)) && al_truthy(xaln_tag_p(r, al_sym("u8vec")))) {
      return al_cons(al_sym("int"), al_cat("(aSumInts ((", al_tail(r), ").map aU8Wrap))"));
    } else {
      return nullptr;
    }
  } else {
    return xal_typed_expr_control(
      hd,
      args,
      len,
      vt,
      tsigs,
      tenv,
      prop_ctx,
      expected_k,
      vmap,
      sop,
      smap,
      dmap
    );
  }
}

/// Translate length tests and control flow with typed facts and proposition context.
// local
[[nodiscard]] AlVal xal_typed_expr_control(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto prop_ctx, auto expected_k, auto vmap, auto sop, auto smap, auto dmap) {
  if (al_eq(hd, al_sym("null")) && (len == int64_t{1})) {
    const auto r = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, nullptr);
    if (al_is_null(r)) {
      return nullptr;
    } else if (al_truthy(xal_list_kind_p(al_head(r)))) {
      const auto em = al_cat("(", al_tail(r), ").isEmpty");
      return al_cons(al_sym("bool"), al_if(al_truthy(prop_ctx), [&]() { return al_cat(em, " = true"); }, [&]() { return em; }));
    } else if (al_truthy(xal_opt_kind_p(al_head(r)))) {
      const auto em = al_cat("(", al_tail(r), ").isNone");
      return al_cons(al_sym("bool"), al_if(al_truthy(prop_ctx), [&]() { return al_cat(em, " = true"); }, [&]() { return em; }));
    } else if (al_is_pair(al_head(r)) && al_eq(al_head(al_head(r)), al_sym("rlist"))) {
      const auto em = al_cat("(", al_tail(r), " = AVal.nil)");
      return al_cons(al_sym("bool"), al_if(al_truthy(prop_ctx), [&]() { return em; }, [&]() { return al_cat("(decide ", em, ")"); }));
    } else {
      return nullptr;
    }
  } else if ((al_eq(hd, al_sym("length")) ||
      al_eq(hd, al_sym("len")) ||
      al_eq(hd, al_sym("string-length")) ||
      al_eq(hd, al_sym("vec-len"))) &&
    (len == int64_t{1})) {
    const auto r = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, nullptr);
    if (al_is_null(r)) {
      return nullptr;
    } else if (al_truthy(xaln_tag_p(r, al_sym("str"))) &&
      (al_eq(hd, al_sym("len")) || al_eq(hd, al_sym("string-length")))) {
      return al_cons(al_sym("int"), al_cat("(Int.ofNat (", al_tail(r), ").length)"));
    } else if (al_eq(hd, al_sym("vec-len")) && al_eq(al_head(r), al_sym("bvec"))) {
      return al_cons(al_sym("int"), al_cat("(Int.ofNat (", al_tail(r), ").length)"));
    } else if (((al_eq(hd, al_sym("length")) || al_eq(hd, al_sym("len"))) &&
        al_truthy(xal_list_kind_p(al_head(r)))) ||
      (al_eq(hd, al_sym("len")) && al_truthy(xal_typed_vec_len_kind_p(al_head(r))))) {
      return al_cons(al_sym("int"), al_cat("(Int.ofNat (", al_tail(r), ").length)"));
    } else if (al_truthy(xal_t18_aval_kind_p(al_head(r)))) {
      return xal_t18_expr_dispatch(hd, args, len, vt, tsigs, tenv, prop_ctx, expected_k, nullptr);
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("and"))) {
    if (len == int64_t{0}) {
      return al_cons(al_sym("bool"), "true");
    } else if (len == int64_t{1}) {
      const auto r = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, al_sym("bool"));
      if (al_truthy(xal_boolish_p(r))) {
        return r;
      } else {
        return nullptr;
      }
    } else if (al_truthy(xal_expr_has_tsigs_call_p(al_tail(args), tsigs))) {
      return xal_typed_and_dep(args, vt, tsigs, tenv);
    } else {
      const auto ro = xal_typed_bool_operands(args, vt, tsigs, tenv, nullptr, nullptr);
      if (al_is_null(al_head(ro))) {
        return nullptr;
      } else {
        return al_cons(xal_andor_kind(al_sym("and"), al_at_c<0>(al_tail(ro))), xal_fold_infix("&&", al_tail(al_at_c<1>(al_tail(ro))), al_head(al_at_c<1>(al_tail(ro)))));
      }
    }
  } else if (al_eq(hd, al_sym("or"))) {
    if (len == int64_t{0}) {
      return al_cons(al_sym("bool"), "false");
    } else if (len == int64_t{1}) {
      const auto r = xal_typed_expr(al_head(args), vt, tsigs, tenv, nullptr, al_sym("bool"));
      if (al_truthy(xal_boolish_p(r))) {
        return r;
      } else {
        return nullptr;
      }
    } else if (al_truthy(xal_expr_has_tsigs_call_p(al_tail(args), tsigs))) {
      return xal_typed_or_dep(args, vt, tsigs, tenv);
    } else {
      const auto ro = xal_typed_bool_operands(args, vt, tsigs, tenv, nullptr, nullptr);
      if (al_is_null(al_head(ro))) {
        return nullptr;
      } else {
        return al_cons(xal_andor_kind(al_sym("or"), al_at_c<0>(al_tail(ro))), xal_fold_infix("||", al_tail(al_at_c<1>(al_tail(ro))), al_head(al_at_c<1>(al_tail(ro)))));
      }
    }
  } else if (al_eq(hd, al_sym("if")) && (len == int64_t{3})) {
    const auto cond_e = al_nth(int64_t{0}, args);
    const auto ov = xal_opt_if_var(cond_e, vt);
    if (!al_is_null(ov)) {
      const auto v = al_at_c<0>(ov);
      const auto ik = al_at_c<1>(ov);
      const auto null_then = al_at_c<2>(ov);
      const auto lv = xal_lean_var(v);
      const auto e_none = al_if(al_truthy(null_then), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_nth(int64_t{2}, args); });
      const auto e_some = al_if(al_truthy(null_then), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return al_nth(int64_t{1}, args); });
      const auto vt_some = al_put(vt, v, ik);
      const auto rn0 = xal_typed_expr(e_none, vt, tsigs, tenv, nullptr, expected_k);
      const auto exp_s = [&]() -> AlVal {
        if (!al_is_null(expected_k)) {
          return expected_k;
        } else if (al_is_null(rn0)) {
          return nullptr;
        } else {
          return al_head(rn0);
        }
      }();
      const auto rs = xal_typed_expr(e_some, vt_some, tsigs, tenv, nullptr, exp_s);
      const auto rn = al_if((al_is_null(rn0) && (!al_is_null(rs)) && al_is_null(expected_k)), [&]() { return xal_typed_expr(e_none, vt, tsigs, tenv, nullptr, al_head(rs)); }, [&]() { return rn0; });
      if ((!al_is_null(rn)) &&
        (!al_is_null(rs)) &&
        (!(al_is_null(xal_kind_join(al_head(rn), al_head(rs)))))) {
        return al_cons(xal_kind_join(al_head(rn), al_head(rs)), al_cat("(match ", lv, " with | none => ", al_tail(rn), " | some ", lv, " => ", al_tail(rs), ")"));
      } else {
        return nullptr;
      }
    } else {
      const auto rc = xal_typed_expr(cond_e, vt, tsigs, tenv, true, al_sym("bool"));
      const auto vt_t = xal_vt_add_nz_from_pred(cond_e, vt);
      const auto vt_f = xal_vt_add_nz_from_pred(al_list(al_sym("not"), cond_e), vt);
      const auto rt0 = xal_typed_expr(al_nth(int64_t{1}, args), vt_t, tsigs, tenv, nullptr, expected_k);
      const auto exp_b = [&]() -> AlVal {
        if (!al_is_null(expected_k)) {
          return expected_k;
        } else if (al_is_null(rt0)) {
          return nullptr;
        } else {
          return al_head(rt0);
        }
      }();
      const auto rf = xal_typed_expr(al_nth(int64_t{2}, args), vt_f, tsigs, tenv, nullptr, exp_b);
      const auto rt = al_if((al_is_null(rt0) && (!al_is_null(rf)) && al_is_null(expected_k)), [&]() { return xal_typed_expr(al_nth(int64_t{1}, args), vt_t, tsigs, tenv, nullptr, al_head(rf)); }, [&]() { return rt0; });
      if ((!al_is_null(rc)) &&
        (!al_is_null(rt)) &&
        (!al_is_null(rf)) &&
        al_truthy(xal_boolish_p(rc)) &&
        (!(al_is_null(xal_kind_join(al_head(rt), al_head(rf)))))) {
        return al_cons(xal_kind_join(al_head(rt), al_head(rf)), al_cat("(if _h : ", al_tail(rc), " then ", al_tail(rt), " else ", al_tail(rf), ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("progn")) || al_eq(hd, al_sym("with-arena"))) {
    return xal_typed_progn(args, vt, tsigs, tenv, expected_k);
  } else if (al_eq(hd, al_sym("cond"))) {
    return xal_typed_cond(args, vt, tsigs, tenv, expected_k);
  } else if (al_eq(hd, al_sym("case")) && (len >= int64_t{2})) {
    return xal_typed_case(al_head(args), al_tail(args), vt, tsigs, tenv, expected_k);
  } else if (al_eq(hd, al_sym("match")) && (len >= int64_t{2})) {
    return xal_typed_match(al_head(args), al_tail(args), vt, tsigs, tenv, expected_k);
  } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let")) || al_eq(hd, al_sym("let*"))) &&
    (len >= int64_t{2}) &&
    al_truthy(xal_proper_list_p(al_head(args)))) {
    const auto seq_p = al_eq(hd, al_sym("let*"));
    return xal_let_ok_nil(
      (info(xal_typed_let_binds(al_head(args), vt, tsigs, tenv, seq_p, nullptr, nullptr, vt)))(),
      [&]() -> AlVal {
        const auto pnames = al_at_c<0>(info);
        const auto vstrs = al_at_c<1>(info);
        const auto vt2 = al_at_c<2>(info);
        const auto rbody = xal_typed_progn(al_tail(args), vt2, tsigs, tenv, expected_k);
        if (al_is_null(rbody)) {
          return nullptr;
        } else if (al_truthy(seq_p) || al_is_null(pnames) || al_is_null(al_tail(pnames))) {
          return al_cons(al_head(rbody), xal_typed_let_star_emit(pnames, vstrs, al_tail(rbody)));
        } else {
          return al_cons(al_head(rbody), xal_emit_par_let_temps(pnames, vstrs, al_tail(rbody), int64_t{0}, nullptr));
        }
      }()
    );
  } else {
    return xal_typed_expr_call(
      hd,
      args,
      len,
      vt,
      tsigs,
      tenv,
      prop_ctx,
      expected_k,
      vmap,
      sop,
      smap,
      dmap
    );
  }
}

/// Resolve a constructor, structure operation, declared function signature, or Wave-T18 container/record op.
// local
[[nodiscard]] AlVal xal_typed_expr_call(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto prop_ctx, auto expected_k, auto vmap, auto sop, auto smap, auto dmap) {
  if ((!al_is_null(vmap)) && al_has(vmap, hd)) {
    return xal_typed_expr_adt(hd, args, len, vt, tsigs, tenv, expected_k, vmap, smap, dmap);
  } else if ((!al_is_null(sop)) && al_has(sop, hd)) {
    return xal_typed_expr_struct(hd, args, len, vt, tsigs, tenv, expected_k, sop, smap, dmap);
  } else if ((!(al_has(vt, hd))) && (!(al_is_null(xal_t21a_pred_nt(hd, smap))))) {
    return xal_t21a_typed_pred(xal_t21a_pred_nt(hd, smap), args, vt, tsigs, tenv);
  } else if (al_has(tsigs, hd)) {
    const auto sig = al_get(tsigs, hd);
    const auto rk = al_at_c<0>(sig);
    const auto pks = al_at_c<1>(sig);
    const auto pvlens = al_at_c<2>(sig);
    if (!(al_truthy(xal_call_vlens_ok_p(args, pvlens, vt, tsigs)))) {
      return nullptr;
    } else {
      return xal_let_ok_nil(
        (ra(xal_typed_call_args(args, pks, vt, tsigs, tenv, nullptr)))(),
        [&]() -> AlVal {
          const auto cname = al_cat(xal_lean_ident(hd), "_typed");
          const auto astrs = ra;
          return al_cons(rk, al_if(al_is_null(astrs), [&]() { return cname; }, [&]() { return al_cat("(", cname, " ", xal_join(astrs, " "), ")"); }));
        }()
      );
    }
  } else {
    return xal_t18_expr_dispatch(hd, args, len, vt, tsigs, tenv, prop_ctx, expected_k, nullptr);
  }
}

/// Core native typed translator lowering scalars, structs, ADTs, typed vectors, and control flow to Lean terms.
[[nodiscard]] AlVal xal_typed_expr_core(auto expr, auto vt, auto tsigs, auto tenv, auto prop_ctx, auto expected_k) {
  if (al_is_int(expr)) {
    return al_cons(al_sym("int"), xal_lean_int(expr));
  } else if (al_eq(expr, true)) {
    return al_cons(al_sym("bool"), "true");
  } else if (al_is_null(expr)) {
    if (al_truthy(xal_opt_kind_p(expected_k))) {
      return al_cons(expected_k, al_cat("(none : ", xal_kind_lean_type(expected_k), ")"));
    } else if (al_is_pair(expected_k) && al_eq(al_head(expected_k), al_sym("rlist"))) {
      return al_cons(expected_k, "AVal.nil");
    } else {
      return al_cons(al_sym("bool"), "false");
    }
  } else if (al_is_str(expr)) {
    return al_cons(al_sym("str"), xal_lean_bytes(expr));
  } else if (!al_is_null(xal_t12_symlit_name(expr))) {
    return al_cons(xal_t12_symset_kind(expr), al_cat("(AVal.sym ", xal_lean_str(xal_t12_symlit_name(expr)), ")"));
  } else if (al_is_sym(expr)) {
    const auto k = al_get(vt, expr);
    if (!al_is_null(k)) {
      return al_cons(k, xal_lean_var(expr));
    } else {
      const auto vmap = xal_tenv_vmap(tenv);
      if ((!al_is_null(vmap)) && al_has(vmap, expr) && al_is_null(al_at_c<2>(al_get(vmap, expr)))) {
        const auto vi = al_get(vmap, expr);
        const auto tname = al_at_c<0>(vi);
        const auto vname = al_at_c<1>(vi);
        const auto tps = al_at_c<4>(vi);
        const auto cname = al_cat(xal_lean_type_ident(tname), ".", xal_lean_variant_ident(vname));
        if (al_is_null(tps)) {
          return al_cons(al_list(al_sym("data"), tname, nullptr), cname);
        } else if (al_is_pair(expected_k) &&
          al_truthy(xaln_tag_p(expected_k, al_sym("data"))) &&
          al_eq(al_head(al_tail(expected_k)), tname)) {
          return al_cons(expected_k, al_cat("(", cname, " : ", xal_kind_lean_type(expected_k), ")"));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  } else if (!al_is_pair(expr)) {
    return nullptr;
  } else if (!al_is_sym(al_head(expr))) {
    return nullptr;
  } else if (!al_truthy(xal_proper_list_p(expr))) {
    return nullptr;
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    const auto len = xal_proper_list_len(args);
    const auto aop = xal_typed_arith_op(hd);
    const auto fxop = xal_fx_bin_int_fn(hd);
    const auto cop = xal_typed_cmp_op(hd);
    const auto fx_ok = (!(al_is_null(al_get(vt, int64_t{19}))));
    const auto vt_2 = al_if(al_truthy(fx_ok), [&]() { return al_del(vt, int64_t{19}); }, [&]() { return vt; });
    const auto vmap = xal_tenv_vmap(tenv);
    const auto sop = xal_tenv_sop(tenv);
    const auto smap = xal_tenv_smap(tenv);
    const auto dmap = xal_tenv_dmap(tenv);
    if (!al_is_null(aop)) {
      if (al_equal(aop, "Int.fdiv") || al_equal(aop, "Int.fmod")) {
        if ((!(len == int64_t{2})) ||
          (!(al_truthy(xal_div_divisor_safe_p(al_nth(int64_t{1}, args), vt_2, nullptr))))) {
          return nullptr;
        } else {
          return xal_let_ok_nil(
            (ir(xal_int_args_typed(args, vt_2, tsigs, tenv, nullptr, nullptr)))(),
            al_cons(xal_int_arith_kind(al_head(ir)), xal_int_arith_term(aop, al_head(ir), al_tail(ir)))
          );
        }
      } else if (len == int64_t{0}) {
        if (al_equal(aop, "+")) {
          return al_cons(al_sym("int"), "0");
        } else if (al_equal(aop, "*")) {
          return al_cons(al_sym("int"), "1");
        } else {
          return nullptr;
        }
      } else if (len == int64_t{1}) {
        const auto r = xal_typed_expr(al_head(args), vt_2, tsigs, tenv, nullptr, al_sym("int"));
        if (al_is_null(r) ||
          (!(al_truthy(xaln_tag_p(r, al_sym("int"))) || al_truthy(xal_utd_int_p(al_head(r)))))) {
          return nullptr;
        } else if (al_equal(aop, "-")) {
          return al_cons(al_sym("int"), al_cat("(0 - ", al_tail(r), ")"));
        } else {
          return r;
        }
      } else {
        return xal_let_ok_nil(
          (ir(xal_int_args_typed(args, vt_2, tsigs, tenv, nullptr, nullptr)))(),
          al_cons(xal_int_arith_kind(al_head(ir)), xal_int_arith_term(aop, al_head(ir), al_tail(ir)))
        );
      }
    } else if (!al_is_null(fxop)) {
      if ((!al_truthy(fx_ok)) && (!(al_truthy(xal_fix61_expr_list_p(args, vt_2))))) {
        return nullptr;
      } else {
        const auto vt_fx = al_put(vt_2, int64_t{19}, true);
        if (al_eq(hd, al_sym("fx-")) && (len == int64_t{1})) {
          const auto r = xal_typed_expr(al_head(args), vt_fx, tsigs, tenv, nullptr, al_sym("int"));
          if (al_is_null(r) || (!(al_truthy(xaln_tag_p(r, al_sym("int")))))) {
            return nullptr;
          } else {
            return al_cons(al_sym("int"), al_cat("(aFxSubInt 0 ", al_tail(r), ")"));
          }
        } else if ((al_eq(hd, al_sym("fx+")) || al_eq(hd, al_sym("fx*"))) && (len == int64_t{1})) {
          const auto r = xal_typed_expr(al_head(args), vt_fx, tsigs, tenv, nullptr, al_sym("int"));
          if (al_is_null(r) || (!(al_truthy(xaln_tag_p(r, al_sym("int")))))) {
            return nullptr;
          } else {
            return al_cons(al_sym("int"), al_cat("(aFxWrap ", al_tail(r), ")"));
          }
        } else if (al_truthy(xal_fx_div_op_p(hd))) {
          if ((!(len == int64_t{2})) ||
            (!(al_truthy(xal_div_divisor_safe_p(al_nth(int64_t{1}, args), vt_2, true))))) {
            return nullptr;
          } else {
            return xal_let_ok_nil(
              (rs(xal_typed_expr_list(args, vt_fx, tsigs, tenv, al_sym("int"), nullptr)))(),
              al_cons(al_sym("int"), xal_fold_left(fxop, al_tail(rs), al_head(rs)))
            );
          }
        } else if (al_truthy((al_truthy(xal_int_bin_only_op_p(hd)) ? (len == int64_t{2}) : (len >= int64_t{2})))) {
          return xal_let_ok_nil(
            (rs(xal_typed_expr_list(args, vt_fx, tsigs, tenv, al_sym("int"), nullptr)))(),
            al_cons(al_sym("int"), xal_fold_left(fxop, al_tail(rs), al_head(rs)))
          );
        } else {
          return nullptr;
        }
      }
    } else if (!al_is_null(cop)) {
      if ((!(len == int64_t{2})) ||
        (al_truthy(xal_fx_cmp_op_p(hd)) && (!(al_truthy(xal_fix61_expr_list_p(args, vt_2)))))) {
        return nullptr;
      } else {
        const auto r0 = xal_typed_expr(al_nth(int64_t{0}, args), vt_2, tsigs, tenv, nullptr, nullptr);
        const auto r1 = xal_typed_expr(al_nth(int64_t{1}, args), vt_2, tsigs, tenv, nullptr, nullptr);
        if ((!al_is_null(r0)) &&
          (!al_is_null(r1)) &&
          (al_truthy(xal_int_operand_pair_ok_p(al_head(r0), al_head(r1), xal_fx_cmp_op_p(hd))) ||
            (al_equal(al_head(r0), al_head(r1)) &&
              al_truthy(xal_t21a_nt_cmp_kind_p(hd, al_head(r0), tenv))))) {
          const auto is_fx = xal_fx_cmp_op_p(hd);
          const auto s0 = al_if(al_truthy(is_fx), [&]() { return al_cat("(aFxWrap ", al_tail(r0), ")"); }, [&]() { return xal_t21a_nt_cmp_term(al_head(r0), al_tail(r0), tenv); });
          const auto s1 = al_if(al_truthy(is_fx), [&]() { return al_cat("(aFxWrap ", al_tail(r1), ")"); }, [&]() { return xal_t21a_nt_cmp_term(al_head(r1), al_tail(r1), tenv); });
          const auto cmp = al_cat(s0, " ", cop, " ", s1);
          return al_cons(al_sym("bool"), al_if(al_truthy(prop_ctx), [&]() { return cmp; }, [&]() { return al_cat("(decide (", cmp, "))"); }));
        } else {
          return nullptr;
        }
      }
    } else if (al_eq(hd, al_sym("eq")) || al_eq(hd, al_sym("equal"))) {
      if (!(len == int64_t{2})) {
        return nullptr;
      } else {
        const auto r0a = xal_typed_expr(al_nth(int64_t{0}, args), vt_2, tsigs, tenv, nullptr, nullptr);
        const auto r1 = al_if((!al_is_null(r0a)), [&]() { return xal_typed_expr(al_nth(int64_t{1}, args), vt_2, tsigs, tenv, nullptr, al_head(r0a)); }, [&]() { return xal_typed_expr(al_nth(int64_t{1}, args), vt_2, tsigs, tenv, nullptr, nullptr); });
        const auto r0 = al_if((al_is_null(r0a) && (!al_is_null(r1))), [&]() { return xal_typed_expr(al_nth(int64_t{0}, args), vt_2, tsigs, tenv, nullptr, al_head(r1)); }, [&]() { return r0a; });
        if ((!al_is_null(r0)) &&
          (!al_is_null(r1)) &&
          (al_truthy(xal_t12_sym_cmp_ok_p(al_head(r0), al_head(r1))) ||
            (al_equal(al_head(r0), al_head(r1)) &&
              al_truthy(xal_comparison_kind_p(hd, al_head(r0), tenv))))) {
          const auto cmp = al_cat(xal_t21a_nt_cmp_term(al_head(r0), al_tail(r0), tenv), " = ", xal_t21a_nt_cmp_term(al_head(r1), al_tail(r1), tenv));
          return al_cons(al_sym("bool"), al_if(al_truthy(prop_ctx), [&]() { return cmp; }, [&]() { return al_cat("(decide (", cmp, "))"); }));
        } else {
          return nullptr;
        }
      }
    } else if (al_eq(hd, al_sym("not"))) {
      if (!(len == int64_t{1})) {
        return nullptr;
      } else {
        const auto r = xal_typed_expr(al_head(args), vt_2, tsigs, tenv, nullptr, al_sym("bool"));
        if (al_truthy(xal_boolish_p(r))) {
          return al_cons(al_sym("bool"), al_cat("(!", al_tail(r), ")"));
        } else {
          return nullptr;
        }
      }
    } else {
      return xal_typed_expr_i64_vectors(
        hd,
        args,
        len,
        vt_2,
        tsigs,
        tenv,
        prop_ctx,
        expected_k,
        vmap,
        sop,
        smap,
        dmap
      );
    }
  }
}

