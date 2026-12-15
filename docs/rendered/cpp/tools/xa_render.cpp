// [Alien pure view (cpp) | 14 fns, 0 structs | 6 effectful]
// effects: sys-exec=1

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline std::vector<std::string> al_sys_argv() { return {}; }

[[nodiscard]] XarParseres xar_parse_args_loop(XarStrlist args, AlMap opts);

/// Print CLI usage and flag documentation for `alien-render --help` and return exit code 0.
// effects: !io
[[nodiscard]] AlVal xar_print_help() {
  (void)(al_print("Alien -> Python / JS / TS / Rust / Go / Erlang / C++20 / Swift / Kotlin / Compact Alien Pure Code-Review Renderer"));
  (void)(al_print(""));
  (void)(al_print("Usage: alien-render [options] [<in.aln>]"));
  (void)(al_print("  --file <in.aln>     Input Alien source file (or pass positional <in.aln>)"));
  (void)(al_print("  --lang <L>           Target: py|python|js|javascript|ts|typescript|rust|rs|go|golang|erl|erlang|cpp|c++|cxx|swift|kotlin|kt|compact|alien (default: py)"));
  (void)(al_print("  --out <out-file>     Output file path (default: stdout)"));
  (void)(al_print("  --annotate           Emit # Alien: / // Alien: / % Alien: / ; Alien: comments above top-level defs"));
  (void)(al_print("  --stats              Emit RENDER stats line (stderr if stdout, stdout if --out)"));
  (void)(al_print("  --self-test          Run built-in Python ast.parse, Node --check, gofmt -e, Erlang, C++20 g++, Swift, Kotlin & compact self-test suite"));
  (void)(al_print("  --help, -h           Show this help message"));
  return int64_t{0};
}

/// Normalize CLI `--lang` target aliases (`python`->`py`, `javascript`->`js`, `typescript`->`ts`,
/// `rs`->`rust`, `c++`/`cxx`->`cpp`, `kt`->`kotlin`, `alien`->`compact`).
[[nodiscard]] AlVal xar_norm_lang(auto raw) {
  const auto low = al_string_downcase(raw);
  if (al_truthy(xar_str_eq2(low, "py", "python"))) {
    return "py";
  } else if (al_truthy(xar_str_eq2(low, "js", "javascript"))) {
    return "js";
  } else if (al_truthy(xar_str_eq2(low, "ts", "typescript"))) {
    return "ts";
  } else if (al_truthy(xar_str_eq2(low, "rust", "rs"))) {
    return "rust";
  } else if (al_truthy(xar_str_eq2(low, "go", "golang"))) {
    return "go";
  } else if (al_truthy(xar_str_eq2(low, "erl", "erlang"))) {
    return "erl";
  } else if (al_equal(low, "cpp") || al_equal(low, "c++") || al_equal(low, "cxx")) {
    return "cpp";
  } else if (al_equal(low, "swift")) {
    return "swift";
  } else if (al_truthy(xar_str_eq2(low, "kotlin", "kt"))) {
    return "kotlin";
  } else if (al_truthy(xar_str_eq2(low, "compact", "alien"))) {
    return "compact";
  } else {
    return nullptr;
  }
}

/// Return the default CLI options map (`--lang py`).
[[nodiscard]] AlVal xar_default_opts() {
  return al_put(AlMap{}, "lang", "py");
}

/// Consume a required string argument following a CLI flag or return a missing-value error.
[[nodiscard]] XarParseres xar_take_str(std::string flag, XarStrlist rest, AlMap opts, std::string key) {
  if (al_is_null(rest)) {
    return al_cons(nullptr, al_cat("missing value for ", flag));
  } else {
    return xar_parse_args_loop(al_tail(rest), al_put(opts, key, al_head(rest)));
  }
}

/// Tail-recursive CLI argument parser supporting flags, `--` end-of-options, and a single positional
/// input path.
[[nodiscard]] XarParseres xar_parse_args_loop(XarStrlist args, AlMap opts) {
  if (al_is_null(args)) {
    return al_cons(true, opts);
  } else {
    const auto a = al_head(args);
    const auto rest = al_tail(args);
    if (al_truthy(xar_str_eq2(a, "--help", "-h"))) {
      return xar_parse_args_loop(rest, al_put(opts, "help", true));
    } else if (al_equal(a, "--file")) {
      if (!(al_is_null(al_get(opts, "file")))) {
        return al_cons(nullptr, "duplicate --file / input file argument");
      } else {
        return xar_take_str(a, rest, opts, "file");
      }
    } else if (al_equal(a, "--lang")) {
      if (al_is_null(rest)) {
        return al_cons(nullptr, "missing value for --lang");
      } else {
        const auto nl = xar_norm_lang(al_head(rest));
        if (al_is_null(nl)) {
          return al_cons(nullptr, al_cat("unsupported --lang: ", al_head(rest)));
        } else {
          return xar_parse_args_loop(al_tail(rest), al_put(al_put(opts, "lang", nl), "lang-set", true));
        }
      }
    } else if (al_equal(a, "--out")) {
      if (!(al_is_null(al_get(opts, "out")))) {
        return al_cons(nullptr, "duplicate --out option");
      } else {
        return xar_take_str(a, rest, opts, "out");
      }
    } else if (al_equal(a, "--annotate")) {
      return xar_parse_args_loop(rest, al_put(opts, "annotate", true));
    } else if (al_equal(a, "--stats")) {
      return xar_parse_args_loop(rest, al_put(opts, "stats", true));
    } else if (al_equal(a, "--self-test")) {
      return xar_parse_args_loop(rest, al_put(opts, "self-test", true));
    } else if (al_equal(a, "--")) {
      if (al_is_null(rest)) {
        return al_cons(true, opts);
      } else if (al_is_null(al_tail(rest)) && al_is_null(al_get(opts, "file"))) {
        return al_cons(true, al_put(opts, "file", al_head(rest)));
      } else {
        return al_cons(nullptr, "unexpected extra positional arguments after --");
      }
    } else if ((al_len(a) > int64_t{0}) && (al_at_c<0>(a) == int64_t{45})) {
      return al_cons(nullptr, al_cat("unknown option: ", a));
    } else {
      if (al_is_null(al_get(opts, "file"))) {
        return xar_parse_args_loop(rest, al_put(opts, "file", a));
      } else {
        return al_cons(nullptr, al_cat("unexpected positional argument: ", a));
      }
    }
  }
}

/// Format the single-line `RENDER lang=... defuns=... structs=... effectful=... lines=... ms=...`
/// summary for `--stats`.
[[nodiscard]] std::string xar_format_stats(std::string lang, int64_t df, int64_t st, int64_t ef, int64_t lines, int64_t ms) {
  return al_cat("RENDER lang=", lang, " defuns=", al_str(df), " structs=", al_str(st), " effectful=", al_str(ef), " lines=", al_str(lines), " ms=", al_str(ms));
}

/// Return true when `p` contains ASCII control bytes (NUL, LF, CR, etc.) unsafe in file paths.
// local
[[nodiscard]] bool xar_path_bad_ctrl_p(std::string p, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_at(p, i);
    return ((c < int64_t{32}) || (c == int64_t{127}));
  }())) {
    return true;
  } else {
    return xar_path_bad_ctrl_p(p, al_fx_add(i, int64_t{1}), n);
  }
}

/// Strip trailing slashes from a path while preserving `"/"`.
// local
[[nodiscard]] std::string xar_strip_slashes(std::string p, int64_t n) {
  if ((n > int64_t{1}) && (al_at(p, al_fx_sub(n, int64_t{1})) == int64_t{47})) {
    return xar_strip_slashes(p, al_fx_sub(n, int64_t{1}));
  } else {
    return al_sub(p, int64_t{0}, n);
  }
}

/// Walk every prefix component of `p` via `sys-lstat` and return the first symlinked prefix, or nil.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xar_out_symlink_hit_loop(std::string p, int64_t i, int64_t n) {
  if (i > n) {
    return nullptr;
  } else if ((i < n) && (!(al_at(p, i) == int64_t{47}))) {
    return xar_out_symlink_hit_loop(p, al_fx_add(i, int64_t{1}), n);
  } else {
    const auto pfx = al_sub(p, int64_t{0}, i);
    if ((al_len(pfx) == int64_t{0}) || al_equal(pfx, ".") || al_equal(pfx, "..")) {
      return xar_out_symlink_hit_loop(p, al_fx_add(i, int64_t{1}), n);
    } else {
      const auto lr = al_try([=]() -> AlVal {
        return sys_lstat(pfx);
      });
      const auto st = al_if((al_is_vec(lr) && al_eq(al_at_c<0>(lr), al_sym("ok"))), [&]() { return al_at_c<1>(lr); }, [&]() { return nullptr; });
      if ((!al_is_null(st)) && ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{40960})) {
        return pfx;
      } else {
        return xar_out_symlink_hit_loop(p, al_fx_add(i, int64_t{1}), n);
      }
    }
  }
}

/// Return true when two existing paths refer to the same file (via fast stat pre-filter plus `-ef`).
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool xar_same_file_p(std::string a, std::string b) {
  const auto ra = al_try([=]() -> AlVal {
    return al_sys_stat(a);
  });
  const auto rb = al_try([=]() -> AlVal {
    return al_sys_stat(b);
  });
  const auto sa = al_if((al_is_vec(ra) && al_eq(al_at_c<0>(ra), al_sym("ok"))), [&]() { return al_at_c<1>(ra); }, [&]() { return nullptr; });
  const auto sb = al_if((al_is_vec(rb) && al_eq(al_at_c<0>(rb), al_sym("ok"))), [&]() { return al_at_c<1>(rb); }, [&]() { return nullptr; });
  if (al_is_null(sa) || al_is_null(sb)) {
    return false;
  } else if ((!(al_equal(al_nth(int64_t{0}, sa), al_nth(int64_t{0}, sb)))) ||
    (!(al_equal(al_nth(int64_t{1}, sa), al_nth(int64_t{1}, sb)))) ||
    (!(al_nth(int64_t{2}, sa) == al_nth(int64_t{2}, sb)))) {
    return false;
  } else if (al_equal(a, b)) {
    return true;
  } else {
    return (al_head(al_sys_exec(al_list("/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", a, b), "")) == int64_t{0});
  }
}

/// Validate `--out` against control bytes, symlinks, input aliasing, directories, and non-regular files (e.g. FIFOs); return error string or nil.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xar_validate_out_path(auto out_path, std::string in_path) {
  if (al_is_null(out_path)) {
    return nullptr;
  } else if ((al_len(out_path) == int64_t{0}) ||
    xar_path_bad_ctrl_p(al_narrow<std::string>(out_path), int64_t{0}, al_len(out_path))) {
    return al_cat("invalid --out path: ", out_path);
  } else {
    const auto p = xar_strip_slashes(al_narrow<std::string>(out_path), al_len(out_path));
    const auto shit = xar_out_symlink_hit_loop(
      p,
      (((al_len(p) > int64_t{0}) && (al_at_c<0>(p) == int64_t{47})) ? int64_t{1} : int64_t{0}),
      al_len(p)
    );
    if (!al_is_null(shit)) {
      return al_cat("Security error: refusing symlinked --out path: ", shit);
    } else if (xar_same_file_p(al_narrow<std::string>(out_path), in_path)) {
      return al_cat("refusing to overwrite input file: ", out_path);
    } else {
      const auto sr = al_try([=]() -> AlVal {
        return al_sys_stat(out_path);
      });
      const auto st = al_if((al_is_vec(sr) && al_eq(al_at_c<0>(sr), al_sym("ok"))), [&]() { return al_at_c<1>(sr); }, [&]() { return nullptr; });
      if (al_is_null(st)) {
        return nullptr;
      } else if (al_truthy(al_nth(int64_t{3}, st))) {
        return al_cat("--out path is a directory: ", out_path);
      } else if ((!((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768})) &&
        (!(al_equal(out_path, "/dev/null")))) {
        return al_cat("--out path is not a regular file: ", out_path);
      } else {
        return nullptr;
      }
    }
  }
}

/// Read, parse, and render the input `.aln` file to stdout or `--out`, emitting optional `--stats`,
/// catching render errors cleanly as `alien-render: error:`, and returning CLI exit code 0 or 1.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xar_run_render_file(AlMap opts) {
  const auto in_path = al_get(opts, "file");
  const auto out_path = al_get(opts, "out");
  const auto oerr = al_if(al_is_null(in_path), [&]() { return nullptr; }, [&]() { return xar_validate_out_path(out_path, in_path); });
  if (al_is_null(in_path)) {
    return xar_err("missing --file <in.aln> or <in.aln> (use --help for usage)");
  } else if (!al_truthy(xar_try_regular_file_p(in_path))) {
    return xar_err(al_cat("input file not found: ", in_path));
  } else if (!al_is_null(oerr)) {
    return xar_err(oerr);
  } else {
    const auto t0 = al_sys_time_ns();
    const auto rd = al_try([=]() -> AlVal {
      return al_read_file(in_path);
    });
    if (!(al_is_vec(rd) && al_eq(al_at_c<0>(rd), al_sym("ok")))) {
      return xar_err(al_cat("cannot read input file: ", in_path));
    } else {
      const auto src = al_at_c<1>(rd);
      const auto pres = xar_parse_lisp(src);
      if (al_is_null(al_head(pres))) {
        return xar_err(al_cat("parse error in ", in_path, ": ", al_tail(pres)));
      } else {
        const auto lang = al_map_get_or(opts, "lang", "py");
        const auto out_path_2 = al_get(opts, "out");
        const auto want_ann = al_get(opts, "annotate");
        const auto want_stats = al_get(opts, "stats");
        const auto tr = al_try([=]() -> AlVal {
          const auto [out, df, st, ef, lines] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> {
            if (al_equal(lang, "compact")) {
              return xar_render_compact_src(src, al_tail(pres), opts);
            } else {
              return xar_render_program_src(src, al_tail(pres), lang, want_ann);
            }
          }();
          return std::vector<AlVal>{out, df, st, ef, lines};
        });
        if (!(al_is_vec(tr) && al_eq(al_at_c<0>(tr), al_sym("ok")))) {
          return xar_err(al_cat("render error in ", in_path, ": ", al_str(al_if(al_is_vec(tr), [&]() { return al_at_c<1>(tr); }, [&]() { return tr; }))));
        } else {
          const auto res = al_at_c<1>(tr);
          const auto out = al_at_c<0>(res);
          const auto df = al_at_c<1>(res);
          const auto st = al_at_c<2>(res);
          const auto ef = al_at_c<3>(res);
          const auto lines = al_at_c<4>(res);
          const auto ms = xar_ms_since(t0);
          const auto st_line = xar_format_stats(lang, df, st, ef, lines, ms);
          if (!al_is_null(out_path_2)) {
            const auto wr = al_try([=]() -> AlVal {
              return al_write_file(out_path_2, out);
            });
            if (!(al_is_vec(wr) && al_eq(al_at_c<0>(wr), al_sym("ok")))) {
              return xar_err(al_cat("cannot write output file: ", out_path_2));
            } else {
              if (al_truthy(want_stats)) {
                (void)(al_print(st_line));
              }
              return int64_t{0};
            }
          } else {
            (void)(xar_write_stdout(out));
            if (al_truthy(want_stats)) {
              (void)(xar_write_stderr(al_cat(st_line, "\n")));
            }
            return int64_t{0};
          }
        }
      }
    }
  }
}

/// Check that a non-empty CLI argument contains only ASCII digits before converting it as a `--st-case` index.
[[nodiscard]] bool xar_digits_only_p(std::string s, int64_t i, int64_t n) {
  if (n == int64_t{0}) {
    return false;
  } else if (i >= n) {
    return true;
  } else if ((al_at(s, i) >= int64_t{48}) && (al_at(s, i) <= int64_t{57})) {
    return xar_digits_only_p(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return false;
  }
}

/// Exported CLI entrypoint for `alien-render`: parse `sys-argv` and dispatch to `--help`,
/// `--self-test`, or single-file rendering.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xa_cli_main() {
  const auto argv = al_sys_argv();
  const auto args = al_if(al_is_null(argv), [&]() { return nullptr; }, [&]() { return al_tail(argv); });
  if (al_is_null(args)) {
    return xar_err("no arguments given (use --help for usage)");
  } else if (al_equal(al_head(args), "--st-case") &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args)))) {
    const auto sidx = al_head(al_tail(args));
    if ((al_len(sidx) > int64_t{9}) || (!(xar_digits_only_p(sidx, int64_t{0}, al_len(sidx))))) {
      return xar_err(al_cat("invalid --st-case index: ", sidx));
    } else {
      const auto idx = al_int(sidx);
      if ((idx < int64_t{1}) || (idx > int64_t{52})) {
        return xar_err(al_cat("invalid --st-case index (expected 1..52): ", sidx));
      } else if (al_truthy(xar_st_run_one(idx, al_nth(int64_t{2}, args)))) {
        return int64_t{0};
      } else {
        return int64_t{1};
      }
    }
  } else {
    const auto pres = xar_parse_args_loop(args, xar_default_opts());
    if (al_is_null(al_head(pres))) {
      return xar_err(al_tail(pres));
    } else {
      const auto opts = al_tail(pres);
      if (al_truthy(al_get(opts, "help"))) {
        return xar_print_help();
      } else if (al_truthy(al_get(opts, "self-test"))) {
        if (al_truthy(al_get(opts, "file")) ||
          al_truthy(al_get(opts, "out")) ||
          al_truthy(al_get(opts, "lang-set")) ||
          al_truthy(al_get(opts, "annotate")) ||
          al_truthy(al_get(opts, "stats"))) {
          return xar_err("--self-test cannot be combined with other options or input files");
        } else {
          return xar_run_self_test();
        }
      } else {
        return xar_run_render_file(opts);
      }
    }
  }
}

