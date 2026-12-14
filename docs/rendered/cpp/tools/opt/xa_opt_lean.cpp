// [Alien pure view (cpp) | 67 fns, 0 structs | 0 effectful]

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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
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

[[nodiscard]] std::tuple<AlVal, AlVal> xao_pcert_collect_rules(auto pc, auto laws_acc, auto steps_acc);
[[nodiscard]] AlVal xao_cert_expr_ok_p(auto expr, auto vmap, auto shadow);
[[nodiscard]] AlVal xao_cert_pcert_ok_p_ctx(auto orig, auto opt, auto pcert, auto vmap, auto shadow, auto int_vars, auto law_map, auto bmap, auto tctx);
[[nodiscard]] AlVal xao_cert_infer_pred(auto expr, XaoSymAnyMap pmap, XaoShadowSet shadow);
[[nodiscard]] std::tuple<std::string, int64_t> xao_emit_cert_expr(auto expr, XaoSymStrMap vmap, int64_t ctr);
template <typename A = AlVal>
[[nodiscard]] int64_t xao_find_diff_idx_loop(std::vector<A> xs, std::vector<A> ys, int64_t idx);
[[nodiscard]] std::tuple<AlVal, AlVal> xao_emit_cert_proof_ctx(auto orig, auto opt, auto pcert, auto vmap, auto pmap, auto shadow, auto int_vars, auto law_map, auto tctx, auto ctr);

/// Search byte strings with the native scanner rather than walking candidate offsets in Alien.
[[nodiscard]] bool xao_str_contains_p(std::string hay, std::string needle) {
  return ((al_len(needle) == int64_t{0}) || (al_string_find(hay, needle, int64_t{0}) >= int64_t{0}));
}

/// Test a literal prefix without slicing or walking its bytes in Alien.
[[nodiscard]] bool xao_str_starts_with_p(std::string s, std::string pfx) {
  return al_string_eq_at(s, int64_t{0}, pfx);
}

/// Concatenate certificate fragments with the native separator-aware builder.
[[nodiscard]] std::string xao_join(XaoStrList items, std::string sep) {
  return al_string_join(items, sep);
}

/// Identify Lean 4 reserved keywords and forbidden proof tokens (sorry, axiom, native_decide) for identifier escaping.
[[nodiscard]] AlVal xao_lean_keyword_p(auto s) {
  return (al_equal(s, "def") ||
    al_equal(s, "end") ||
    al_equal(s, "if") ||
    al_equal(s, "then") ||
    al_equal(s, "else") ||
    al_equal(s, "match") ||
    al_equal(s, "with") ||
    al_equal(s, "let") ||
    al_equal(s, "in") ||
    al_equal(s, "do") ||
    al_equal(s, "fun") ||
    al_equal(s, "by") ||
    al_equal(s, "where") ||
    al_equal(s, "import") ||
    al_equal(s, "namespace") ||
    al_equal(s, "theorem") ||
    al_equal(s, "lemma") ||
    al_equal(s, "inductive") ||
    al_equal(s, "structure") ||
    al_equal(s, "class") ||
    al_equal(s, "instance") ||
    al_equal(s, "return") ||
    al_equal(s, "for") ||
    al_equal(s, "partial") ||
    al_equal(s, "mutual") ||
    al_equal(s, "open") ||
    al_equal(s, "variable") ||
    al_equal(s, "section") ||
    al_equal(s, "private") ||
    al_equal(s, "protected") ||
    al_equal(s, "abbrev") ||
    al_equal(s, "axiom") ||
    al_equal(s, "opaque") ||
    al_equal(s, "example") ||
    al_equal(s, "have") ||
    al_equal(s, "show") ||
    al_equal(s, "from") ||
    al_equal(s, "calc") ||
    al_equal(s, "try") ||
    al_equal(s, "deriving") ||
    al_equal(s, "extends") ||
    al_equal(s, "true") ||
    al_equal(s, "false") ||
    al_equal(s, "type") ||
    al_equal(s, "prop") ||
    al_equal(s, "at") ||
    al_equal(s, "of") ||
    al_equal(s, "to") ||
    al_equal(s, "is") ||
    al_equal(s, "as") ||
    al_equal(s, "noncomputable") ||
    al_equal(s, "forall") ||
    al_equal(s, "exists") ||
    al_equal(s, "sorry") ||
    al_equal(s, "admit") ||
    al_equal(s, "sorryAx") ||
    al_equal(s, "unsafe") ||
    al_equal(s, "extern") ||
    al_equal(s, "implemented_by") ||
    al_equal(s, "native_decide"));
}

/// Check whether a byte is valid in an ASCII Lean 4 identifier (letter, digit, or underscore).
[[nodiscard]] AlVal xao_lean_ident_char_p(auto c) {
  return (((c >= int64_t{97}) && (c <= int64_t{122})) ||
    ((c >= int64_t{65}) && (c <= int64_t{90})) ||
    ((c >= int64_t{48}) && (c <= int64_t{57})) ||
    (c == int64_t{95}));
}

/// Map non-identifier Alien symbol punctuation to readable, injective Lean 4 identifier suffixes.
[[nodiscard]] AlVal xao_lean_san_char(auto c) {
  if (c == int64_t{45}) {
    return "_";
  } else if (c == int64_t{63}) {
    return "_p";
  } else if (c == int64_t{33}) {
    return "_bang";
  } else if (c == int64_t{43}) {
    return "_plus";
  } else if (c == int64_t{42}) {
    return "_star";
  } else if (c == int64_t{47}) {
    return "_slash";
  } else if (c == int64_t{61}) {
    return "_eq";
  } else if (c == int64_t{60}) {
    return "_lt";
  } else if (c == int64_t{62}) {
    return "_gt";
  } else {
    return al_cat("_c", al_str(c), "_");
  }
}

/// Sanitize every character of an Alien symbol into valid Lean 4 identifier syntax.
[[nodiscard]] AlVal xao_lean_san_loop(auto s, auto i, auto n, auto start, auto acc) {
  if (i >= n) {
    if (al_is_null(acc) && (start == int64_t{0})) {
      return s;
    } else {
      const auto acc1 = al_if((start < n), [&]() { return al_cons(al_sub(s, start, n), acc); }, [&]() { return acc; });
      return al_bytes_concat(al_reverse(acc1));
    }
  } else {
    const auto c = al_at(s, i);
    if (al_truthy(xao_lean_ident_char_p(c))) {
      return xao_lean_san_loop(s, al_fx_add(i, int64_t{1}), n, start, acc);
    } else {
      const auto acc1 = al_if((i > start), [&]() { return al_cons(al_sub(s, start, i), acc); }, [&]() { return acc; });
      return xao_lean_san_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        al_cons(xao_lean_san_char(c), acc1)
      );
    }
  }
}

/// Convert an Alien symbol into a hygienic Lean 4 identifier avoiding keywords and internal _lv_/_xa_ prefixes.
[[nodiscard]] AlVal xao_lean_ident(auto sym) {
  const auto raw = al_if(al_is_sym(sym), [&]() { return al_str(sym); }, [&]() { return sym; });
  const auto san = xao_lean_san_loop(raw, int64_t{0}, al_len(raw), int64_t{0}, nullptr);
  const auto san1 = al_if((al_len(san) == int64_t{0}), [&]() { return "v_empty"; }, [&]() { return san; });
  const auto c0 = al_at_c<0>(san1);
  const auto san2 = al_if(((c0 >= int64_t{48}) && (c0 <= int64_t{57})), [&]() { return al_cat("v_", san1); }, [&]() { return san1; });
  const auto san3 = [&]() -> AlVal {
    if (xao_str_starts_with_p(san2, "_lv_") ||
      xao_str_starts_with_p(san2, "_hlv_") ||
      xao_str_starts_with_p(san2, "_xa_")) {
      return al_cat("u", san2);
    } else {
      return san2;
    }
  }();
  if (al_truthy(xao_lean_keyword_p(san3))) {
    return al_cat(san3, "_v");
  } else {
    return san3;
  }
}

/// Sanitize a built-in law name to match its theorem name (law_<name>_sound) in alien_opt_rules.lean.
[[nodiscard]] AlVal xao_lean_law_ident(auto sym) {
  const auto s = al_str(sym);
  return xao_lean_san_loop(s, int64_t{0}, al_len(s), int64_t{0}, nullptr);
}

/// Format an integer literal for Lean 4, parenthesizing negative values.
[[nodiscard]] AlVal xao_lean_int(auto n) {
  if (n < int64_t{0}) {
    return al_cat("(", al_str(n), ")");
  } else {
    return al_str(n);
  }
}

/// Escape quotes, backslashes, and control characters for Lean 4 string literals.
[[nodiscard]] AlVal xao_lean_esc_loop(auto s, auto i, auto n, auto start, auto acc) {
  if (i >= n) {
    if (al_is_null(acc) && (start == int64_t{0})) {
      return s;
    } else {
      const auto acc1 = al_if((start < n), [&]() { return al_cons(al_sub(s, start, n), acc); }, [&]() { return acc; });
      return al_bytes_concat(al_reverse(acc1));
    }
  } else {
    const auto c = al_at(s, i);
    const auto esc = [&]() -> AlVal {
      const auto xar_case_k = c;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{34}:
          {
            return "\\\"";
          }
          case int64_t{92}:
          {
            return "\\\\";
          }
          case int64_t{10}:
          {
            return "\\n";
          }
          case int64_t{13}:
          {
            return "\\r";
          }
          case int64_t{9}:
          {
            return "\\t";
          }
          default: break;
        }
      }
      return nullptr;
    }();
    if (al_is_null(esc)) {
      return xao_lean_esc_loop(s, al_fx_add(i, int64_t{1}), n, start, acc);
    } else {
      const auto acc1 = al_if((i > start), [&]() { return al_cons(al_sub(s, start, i), acc); }, [&]() { return acc; });
      return xao_lean_esc_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        al_cons(esc, acc1)
      );
    }
  }
}

/// Format a string as a double-quoted Lean 4 literal.
[[nodiscard]] AlVal xao_lean_str(auto s) {
  return al_cat("\"", xao_lean_esc_loop(s, int64_t{0}, al_len(s), int64_t{0}, nullptr), "\"");
}

/// Prepend a string to a list only if not already present (preserving manifest uniqueness).
[[nodiscard]] XaoStrList xao_add_uniq_str(std::string s, XaoStrList xs) {
  return xao_add_uniq_elem(s, xs);
}

/// Collect distinct law names and step rule names referenced in a rewrite step chain.
[[nodiscard]] std::tuple<AlVal, AlVal> xao_collect_steps_rules(auto steps, auto laws_acc, auto steps_acc) {
  if (al_is_null(steps)) {
    return std::make_tuple(laws_acc, steps_acc);
  } else {
    const auto st = al_head(steps);
    const auto rname = al_nth(int64_t{2}, st);
    const auto rs = al_str(rname);
    const auto sacc1 = xao_add_uniq_str(rs, al_narrow<XaoStrList>(steps_acc));
    const auto lacc1 = al_if(al_eq(rname, al_sym("const-fold")), [&]() { return laws_acc; }, [&]() { return xao_add_uniq_str(rs, al_narrow<XaoStrList>(laws_acc)); });
    return xao_collect_steps_rules(al_tail(steps), lacc1, sacc1);
  }
}

/// Collect used law and step names across a list of structured proof certificates.
[[nodiscard]] std::tuple<AlVal, AlVal> xao_pcert_list_collect_rules(auto pcs, auto laws_acc, auto steps_acc) {
  if (al_is_null(pcs)) {
    return std::make_tuple(laws_acc, steps_acc);
  } else {
    const auto [l1, s1] = xao_pcert_collect_rules(al_head(pcs), laws_acc, steps_acc);
    return xao_pcert_list_collect_rules(al_tail(pcs), l1, s1);
  }
}

/// Collect used law and step names from per-binding proof certificates.
[[nodiscard]] std::tuple<AlVal, AlVal> xao_bcerts_collect_rules(auto bcerts, auto laws_acc, auto steps_acc) {
  if (al_is_null(bcerts)) {
    return std::make_tuple(laws_acc, steps_acc);
  } else {
    const auto bc = al_head(bcerts);
    if (al_is_null(bc)) {
      return xao_bcerts_collect_rules(al_tail(bcerts), laws_acc, steps_acc);
    } else {
      const auto [l1, s1] = xao_pcert_collect_rules(al_at_c<3>(bc), laws_acc, steps_acc);
      return xao_bcerts_collect_rules(al_tail(bcerts), l1, s1);
    }
  }
}

/// Recursively traverse a structured proof certificate (steps, let, let*, app, opaque) to list used rules.
[[nodiscard]] std::tuple<AlVal, AlVal> xao_pcert_collect_rules(auto pc, auto laws_acc, auto steps_acc) {
  if (al_is_null(pc)) {
    return std::make_tuple(laws_acc, steps_acc);
  } else {
    const auto tag = al_at_c<0>(pc);
    if (al_eq(tag, al_sym("steps"))) {
      return xao_collect_steps_rules(al_at_c<1>(pc), laws_acc, steps_acc);
    } else if (al_eq(tag, al_sym("let*")) || al_eq(tag, al_sym("let"))) {
      const auto [l1, s1] = xao_bcerts_collect_rules(al_at_c<1>(pc), laws_acc, steps_acc);
      return xao_pcert_collect_rules(al_at_c<2>(pc), l1, s1);
    } else if (al_eq(tag, al_sym("app"))) {
      const auto [l1, s1] = xao_pcert_list_collect_rules(al_at_c<4>(pc), laws_acc, steps_acc);
      return xao_collect_steps_rules(al_at_c<5>(pc), l1, s1);
    } else if (al_eq(tag, al_sym("opaque"))) {
      return xao_pcert_list_collect_rules(al_at_c<1>(pc), laws_acc, steps_acc);
    } else {
      return std::make_tuple(laws_acc, steps_acc);
    }
  }
}

/// Aggregate all law and step names used across every certified defun record for the Lean 4 manifest.
[[nodiscard]] std::tuple<AlVal, AlVal> xao_collect_crecs_rules(auto crecs, auto laws_acc, auto steps_acc) {
  if (al_is_null(crecs)) {
    return std::make_tuple(al_reverse(laws_acc), al_reverse(steps_acc));
  } else {
    const auto rec = al_head(crecs);
    const auto [l1, s1] = xao_pcert_list_collect_rules(al_at_c<5>(rec), laws_acc, steps_acc);
    return xao_collect_crecs_rules(al_tail(crecs), l1, s1);
  }
}

/// Insert the declared built-in law names into a linear lookup map.
[[nodiscard]] XaoUniqSymSet xao_builtin_law_names_map_loop(XaoSymList names, XaoUniqSymSet m) {
  if (al_is_null(names)) {
    return m;
  } else {
    return xao_builtin_law_names_map_loop(al_tail(names), al_put(m, al_head(names), true));
  }
}

/// Build the membership map of kernel-certified built-in law names without recompiling the law suite.
[[nodiscard]] XaoSymSet xao_builtin_law_names_map() {
  return xao_builtin_law_names_map_loop(xao_builtin_law_names(), AlMap{});
}

/// Map each Alien operator supported by AlienOptRules to its arity and Lean 4 evaluator function name.
[[nodiscard]] AlVal xao_cert_op_info(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("+"))) {
    return al_cons(int64_t{2}, "evalAdd");
  } else if (al_equal(xar_case_k, al_sym("-"))) {
    return al_cons(int64_t{2}, "evalSub");
  } else if (al_equal(xar_case_k, al_sym("*"))) {
    return al_cons(int64_t{2}, "evalMul");
  } else if (al_equal(xar_case_k, al_sym("fx+"))) {
    return al_cons(int64_t{2}, "evalFxAdd");
  } else if (al_equal(xar_case_k, al_sym("fx-"))) {
    return al_cons(int64_t{2}, "evalFxSub");
  } else if (al_equal(xar_case_k, al_sym("fx*"))) {
    return al_cons(int64_t{2}, "evalFxMul");
  } else if (al_equal(xar_case_k, al_sym("fxand"))) {
    return al_cons(int64_t{2}, "evalFxAnd");
  } else if (al_equal(xar_case_k, al_sym("fxor"))) {
    return al_cons(int64_t{2}, "evalFxOr");
  } else if (al_equal(xar_case_k, al_sym("fxxor"))) {
    return al_cons(int64_t{2}, "evalFxXor");
  } else if (al_equal(xar_case_k, al_sym("fxshl"))) {
    return al_cons(int64_t{2}, "evalFxShl");
  } else if (al_equal(xar_case_k, al_sym("fxshr"))) {
    return al_cons(int64_t{2}, "evalFxShr");
  } else if (al_equal(xar_case_k, al_sym("fx<"))) {
    return al_cons(int64_t{2}, "evalFxLt");
  } else if (al_equal(xar_case_k, al_sym("fx>"))) {
    return al_cons(int64_t{2}, "evalFxGt");
  } else if (al_equal(xar_case_k, al_sym("fx<="))) {
    return al_cons(int64_t{2}, "evalFxLe");
  } else if (al_equal(xar_case_k, al_sym("fx>="))) {
    return al_cons(int64_t{2}, "evalFxGe");
  } else if (al_equal(xar_case_k, al_sym("fx="))) {
    return al_cons(int64_t{2}, "evalFxEq");
  } else if (al_equal(xar_case_k, al_sym("<"))) {
    return al_cons(int64_t{2}, "evalLt");
  } else if (al_equal(xar_case_k, al_sym(">"))) {
    return al_cons(int64_t{2}, "evalGt");
  } else if (al_equal(xar_case_k, al_sym("<="))) {
    return al_cons(int64_t{2}, "evalLe");
  } else if (al_equal(xar_case_k, al_sym(">="))) {
    return al_cons(int64_t{2}, "evalGe");
  } else if (al_equal(xar_case_k, al_sym("="))) {
    return al_cons(int64_t{2}, "evalNumEq");
  } else if (al_equal(xar_case_k, al_sym("equal"))) {
    return al_cons(int64_t{2}, "evalEqual");
  } else if (al_equal(xar_case_k, al_sym("not"))) {
    return al_cons(int64_t{1}, "evalNot");
  } else if (al_equal(xar_case_k, al_sym("null"))) {
    return al_cons(int64_t{1}, "evalNull");
  } else if (al_equal(xar_case_k, al_sym("pairp"))) {
    return al_cons(int64_t{1}, "evalPairp");
  } else if (al_equal(xar_case_k, al_sym("numberp"))) {
    return al_cons(int64_t{1}, "evalNumberp");
  } else if (al_equal(xar_case_k, al_sym("car"))) {
    return al_cons(int64_t{1}, "evalCar");
  } else if (al_equal(xar_case_k, al_sym("cdr"))) {
    return al_cons(int64_t{1}, "evalCdr");
  } else if (al_equal(xar_case_k, al_sym("reverse"))) {
    return al_cons(int64_t{1}, "evalReverse");
  } else if (al_equal(xar_case_k, al_sym("cons"))) {
    return al_cons(int64_t{2}, "evalCons");
  } else if (al_equal(xar_case_k, al_sym("append"))) {
    return al_cons(int64_t{2}, "evalAppend");
  } else if (al_equal(xar_case_k, al_sym("and"))) {
    return al_cons(int64_t{2}, "evalAnd");
  } else if (al_equal(xar_case_k, al_sym("or"))) {
    return al_cons(int64_t{2}, "evalOr");
  } else if (al_equal(xar_case_k, al_sym("if"))) {
    return al_cons(int64_t{3}, "evalIf");
  } else {
    return nullptr;
  }
}

/// Verify that every argument expression lies within the Lean 4 certificateable fragment.
[[nodiscard]] AlVal xao_cert_expr_list_ok_p(auto args, auto vmap, auto shadow) {
  if (al_is_null(args)) {
    return true;
  } else if (al_truthy(xao_cert_expr_ok_p(al_head(args), vmap, shadow))) {
    return xao_cert_expr_list_ok_p(al_tail(args), vmap, shadow);
  } else {
    return nullptr;
  }
}

/// Validate let/let* bindings for Lean 4 certificate emission while updating bound-variable and shadow maps.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xao_cert_let_binds_ok_p(auto binds, auto vmap, auto shadow, auto seq_p, auto vmap_out, auto shadow_out) {
  if (al_is_null(binds)) {
    return std::make_tuple(true, vmap_out, shadow_out);
  } else {
    const auto b = al_head(binds);
    if (!(al_is_pair(b) && al_truthy(xao_list_len_eq(b, int64_t{2})))) {
      return std::make_tuple(nullptr, vmap_out, shadow_out);
    } else {
      const auto vs = xao_bind_var_sym(b);
      if (al_is_null(vs) ||
        al_eq(vs, al_sym("__xa_nil_sym")) ||
        (!(al_truthy(xao_cert_expr_ok_p(al_head(al_tail(b)), vmap, shadow))))) {
        return std::make_tuple(nullptr, vmap_out, shadow_out);
      } else {
        const auto vm1 = al_put(vmap_out, vs, true);
        const auto sh1 = al_put(shadow_out, vs, true);
        if (al_truthy(seq_p)) {
          return xao_cert_let_binds_ok_p(al_tail(binds), vm1, sh1, true, vm1, sh1);
        } else {
          return xao_cert_let_binds_ok_p(al_tail(binds), vmap, shadow, nullptr, vm1, sh1);
        }
      }
    }
  }
}

/// Check whether an expression can be faithfully translated into AlienOptRules Lean 4 terms.
[[nodiscard]] AlVal xao_cert_expr_ok_p(auto expr, auto vmap, auto shadow) {
  if (al_is_null(expr)) {
    return (!(al_has(shadow, al_sym("__xa_nil_sym"))));
  } else if (al_eq(expr, true)) {
    return (!(al_has(shadow, true)));
  } else if (al_truthy(xao_int_lit_p(expr))) {
    return true;
  } else if (al_is_sym(expr)) {
    return al_has(vmap, expr);
  } else if (!(al_is_pair(expr) && al_truthy(xao_proper_list_p(expr)) && al_is_sym(al_head(expr)))) {
    return nullptr;
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("let*"))) &&
      al_truthy(xao_list_len_eq(expr, int64_t{3})) &&
      al_truthy(xao_proper_list_p(al_head(al_tail(expr))))) {
      const auto [ok, vm2, sh2] = xao_cert_let_binds_ok_p(
        al_head(al_tail(expr)),
        vmap,
        shadow,
        al_eq(hd, al_sym("let*")),
        vmap,
        shadow
      );
      return al_and(
        ok,
        [&]() -> AlVal {
          return xao_cert_expr_ok_p(al_nth(int64_t{2}, expr), vm2, sh2);
        }
      );
    } else if (al_has(shadow, hd)) {
      return nullptr;
    } else if (al_eq(hd, al_sym("list"))) {
      return xao_cert_expr_list_ok_p(args, vmap, shadow);
    } else {
      const auto info = xao_cert_op_info(hd);
      return al_and(
        (!al_is_null(info)),
        [&]() -> AlVal {
          return al_and(
            xao_list_len_eq(args, al_head(info)),
            [&]() -> AlVal {
              return xao_cert_expr_list_ok_p(args, vmap, shadow);
            }
          );
        }
      );
    }
  }
}

/// Check that a single Lean certificate rewrite step replays cleanly at root or via valid single-argument congruence under `tctx`.
// local
[[nodiscard]] bool xao_cert_one_step_replays_p(auto sfrom, auto sto, auto srule, auto sdir, auto vmap, auto shadow, auto int_vars, auto law_map, auto tctx) {
  const auto vshadow = xao_shadow_add_syms(al_map_keys(vmap), shadow);
  if (al_equal(sfrom, sto)) {
    return true;
  } else if ((!al_is_null(law_map)) &&
    al_truthy(xao_verify_root_step_k_ctx(
      sfrom,
      sto,
      srule,
      sdir,
      law_map,
      nullptr,
      vshadow,
      int_vars,
      al_sym("untyped"),
      tctx
    ))) {
    return true;
  } else if (!(al_is_pair(sfrom) &&
    al_is_pair(sto) &&
    al_is_sym(al_head(sfrom)) &&
    al_eq(al_head(sfrom), al_head(sto)) &&
    al_truthy(xao_proper_list_p(al_tail(sfrom))) &&
    al_truthy(xao_proper_list_p(al_tail(sto))) &&
    (xao_proper_list_len(al_tail(sfrom)) == xao_proper_list_len(al_tail(sto))))) {
    return false;
  } else {
    const auto a1 = al_tail(sfrom);
    const auto a2 = al_tail(sto);
    const auto sdiff = xao_find_single_diff_loop(a1, a2, nullptr);
    if (al_is_null(sdiff)) {
      return false;
    } else {
      const auto didx = xao_find_diff_idx_loop(a1, a2, int64_t{0});
      if (didx < int64_t{0}) {
        return false;
      } else {
        return xao_cert_one_step_replays_p(
          al_nth(didx, a1),
          al_nth(didx, a2),
          srule,
          sdir,
          vmap,
          vshadow,
          int_vars,
          law_map,
          tctx
        );
      }
    }
  }
}

/// Verify that every step in a proof chain uses only built-in/const-fold rules, certificateable terms, and replays under `tctx`.
// local
[[nodiscard]] AlVal xao_cert_steps_ok_p_ctx(auto steps, auto vmap, auto shadow, auto int_vars, auto law_map, auto bmap, auto tctx) {
  if (al_is_null(steps)) {
    return true;
  } else {
    const auto st = al_head(steps);
    const auto sfrom = al_nth(int64_t{0}, st);
    const auto sto = al_nth(int64_t{1}, st);
    const auto srule = al_nth(int64_t{2}, st);
    const auto sdir = al_nth(int64_t{3}, st);
    if ((al_eq(srule, al_sym("const-fold")) || al_has(bmap, srule)) &&
      al_truthy(xao_cert_expr_ok_p(sfrom, vmap, shadow)) &&
      al_truthy(xao_cert_expr_ok_p(sto, vmap, shadow)) &&
      (al_is_null(law_map) ||
        xao_cert_one_step_replays_p(
          sfrom,
          sto,
          srule,
          sdir,
          vmap,
          shadow,
          int_vars,
          law_map,
          tctx
        ))) {
      return xao_cert_steps_ok_p_ctx(al_tail(steps), vmap, shadow, int_vars, law_map, bmap, tctx);
    } else {
      return nullptr;
    }
  }
}

/// Verify per-argument proof certificates for a bottom-up optimized operator application under `tctx`.
// local
[[nodiscard]] AlVal xao_cert_arg_pcerts_ok_p_ctx(auto origs, auto opts, auto pcs, auto vmap, auto shadow, auto int_vars, auto law_map, auto bmap, auto tctx) {
  if (al_is_null(origs) && al_is_null(opts) && al_is_null(pcs)) {
    return true;
  } else if (al_is_null(origs) || al_is_null(opts) || al_is_null(pcs)) {
    return nullptr;
  } else {
    if (al_truthy(xao_cert_pcert_ok_p_ctx(
      al_head(origs),
      al_head(opts),
      al_head(pcs),
      vmap,
      shadow,
      int_vars,
      law_map,
      bmap,
      tctx
    ))) {
      return xao_cert_arg_pcerts_ok_p_ctx(
        al_tail(origs),
        al_tail(opts),
        al_tail(pcs),
        vmap,
        shadow,
        int_vars,
        law_map,
        bmap,
        tctx
      );
    } else {
      return nullptr;
    }
  }
}

/// Verify binding RHS proof certificates for a let or let* form under `tctx`, tracking `int-vars` for step replay.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xao_cert_bcerts_ok_p_ctx(auto bcerts, auto vmap, auto shadow, auto eval_iv, auto seq_p, auto vmap_out, auto shadow_out, auto iv_out, auto law_map, auto bmap, auto tctx) {
  if (al_is_null(bcerts)) {
    return std::make_tuple(true, vmap_out, shadow_out, iv_out);
  } else {
    const auto bc = al_head(bcerts);
    if (al_is_null(bc)) {
      return std::make_tuple(nullptr, vmap_out, shadow_out, iv_out);
    } else {
      const auto vs = al_at_c<0>(bc);
      const auto ro = al_at_c<1>(bc);
      const auto rn = al_at_c<2>(bc);
      const auto rp = al_at_c<3>(bc);
      if (al_is_null(vs) ||
        al_eq(vs, al_sym("__xa_nil_sym")) ||
        (!(al_truthy(xao_cert_pcert_ok_p_ctx(ro, rn, rp, vmap, shadow, eval_iv, law_map, bmap, tctx))))) {
        return std::make_tuple(nullptr, vmap_out, shadow_out, iv_out);
      } else {
        const auto vm1 = al_put(vmap_out, vs, true);
        const auto sh1 = al_put(shadow_out, vs, true);
        const auto blhs = al_vec_get_or(bc, int64_t{4}, vs);
        const auto iv1 = [&]() -> AlVal {
          if (al_is_null(eval_iv)) {
            return iv_out;
          } else if (al_truthy(seq_p)) {
            return xao_bind_update_intvars_ctx(al_list(blhs, rn), shadow, eval_iv, tctx);
          } else {
            return xao_bind_update_intvars_into_ctx(al_list(blhs, rn), shadow, eval_iv, iv_out, tctx);
          }
        }();
        if (al_truthy(seq_p)) {
          return xao_cert_bcerts_ok_p_ctx(
            al_tail(bcerts),
            vm1,
            sh1,
            iv1,
            true,
            vm1,
            sh1,
            iv1,
            law_map,
            bmap,
            tctx
          );
        } else {
          return xao_cert_bcerts_ok_p_ctx(
            al_tail(bcerts),
            vmap,
            shadow,
            eval_iv,
            nullptr,
            vm1,
            sh1,
            iv1,
            law_map,
            bmap,
            tctx
          );
        }
      }
    }
  }
}

/// Decide whether a structured proof certificate can be emitted as a complete sorry-free Lean 4 proof under `tctx`.
// local
[[nodiscard]] AlVal xao_cert_pcert_ok_p_ctx(auto orig, auto opt, auto pcert, auto vmap, auto shadow, auto int_vars, auto law_map, auto bmap, auto tctx) {
  if (al_is_null(pcert)) {
    return al_and(
      al_equal(orig, opt),
      [&]() -> AlVal {
        return xao_cert_expr_ok_p(orig, vmap, shadow);
      }
    );
  } else {
    const auto tag = al_at_c<0>(pcert);
    if (al_eq(tag, al_sym("steps"))) {
      return al_and(
        xao_cert_expr_ok_p(orig, vmap, shadow),
        [&]() -> AlVal {
          return al_and(
            xao_cert_expr_ok_p(opt, vmap, shadow),
            [&]() -> AlVal {
              return xao_cert_steps_ok_p_ctx(al_at_c<1>(pcert), vmap, shadow, int_vars, law_map, bmap, tctx);
            }
          );
        }
      );
    } else if (al_eq(tag, al_sym("let*")) || al_eq(tag, al_sym("let"))) {
      return al_and(
        al_is_pair(orig),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(opt),
            [&]() -> AlVal {
              return al_and(
                xao_list_len_eq(orig, int64_t{3}),
                [&]() -> AlVal {
                  return al_and(
                    xao_list_len_eq(opt, int64_t{3}),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto [ok, vm2, sh2, iv2] = xao_cert_bcerts_ok_p_ctx(
                          al_at_c<1>(pcert),
                          vmap,
                          shadow,
                          int_vars,
                          al_eq(tag, al_sym("let*")),
                          vmap,
                          shadow,
                          int_vars,
                          law_map,
                          bmap,
                          tctx
                        );
                        return al_and(
                          ok,
                          [&]() -> AlVal {
                            return xao_cert_pcert_ok_p_ctx(
                              al_nth(int64_t{2}, orig),
                              al_nth(int64_t{2}, opt),
                              al_at_c<2>(pcert),
                              vm2,
                              sh2,
                              iv2,
                              law_map,
                              bmap,
                              tctx
                            );
                          }
                        );
                      }();
                    }
                  );
                }
              );
            }
          );
        }
      );
    } else if (al_eq(tag, al_sym("app"))) {
      return al_and(
        xao_cert_expr_ok_p(orig, vmap, shadow),
        [&]() -> AlVal {
          return al_and(
            xao_cert_expr_ok_p(opt, vmap, shadow),
            [&]() -> AlVal {
              return al_and(
                xao_cert_arg_pcerts_ok_p_ctx(
                  al_at_c<2>(pcert),
                  al_at_c<3>(pcert),
                  al_at_c<4>(pcert),
                  vmap,
                  shadow,
                  int_vars,
                  law_map,
                  bmap,
                  tctx
                ),
                [&]() -> AlVal {
                  return xao_cert_steps_ok_p_ctx(al_at_c<5>(pcert), vmap, shadow, int_vars, law_map, bmap, tctx);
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
}

/// Return true if an inferred Lean 4 semantic predicate guarantees trap-free totality.
[[nodiscard]] AlVal xao_pred_is_total_p(auto pk) {
  return (al_eq(pk, al_sym("tfix")) ||
    al_eq(pk, al_sym("tint")) ||
    al_eq(pk, al_sym("tlist")) ||
    al_eq(pk, al_sym("total")));
}

/// Return true if an inferred Lean 4 semantic predicate guarantees an integer result when ok.
[[nodiscard]] AlVal xao_pred_is_int_p(auto pk) {
  return (al_eq(pk, al_sym("tfix")) ||
    al_eq(pk, al_sym("tint")) ||
    al_eq(pk, al_sym("fix")) ||
    al_eq(pk, al_sym("int")));
}

/// Return true if an inferred Lean 4 semantic predicate guarantees a total integer result.
[[nodiscard]] AlVal xao_pred_is_tint_p(auto pk) {
  return (al_eq(pk, al_sym("tfix")) || al_eq(pk, al_sym("tint")));
}

/// Return true if an inferred Lean 4 semantic predicate guarantees a 61-bit fixnum result when ok.
[[nodiscard]] AlVal xao_pred_is_fix_p(auto pk) {
  return (al_eq(pk, al_sym("tfix")) || al_eq(pk, al_sym("fix")));
}

/// Return true if an inferred Lean 4 semantic predicate guarantees a list result when ok.
[[nodiscard]] AlVal xao_pred_is_list_p(auto pk) {
  return (al_eq(pk, al_sym("tlist")) || al_eq(pk, al_sym("list")));
}

/// Join two branch predicates across an if-expression, preserving totality only when condition and both branches are total.
[[nodiscard]] AlVal xao_pred_join(auto p1, auto p2, auto c_total) {
  if (al_truthy(c_total) && al_eq(p1, al_sym("tfix")) && al_eq(p2, al_sym("tfix"))) {
    return al_sym("tfix");
  } else if (al_truthy(xao_pred_is_fix_p(p1)) && al_truthy(xao_pred_is_fix_p(p2))) {
    return al_sym("fix");
  } else if (al_truthy(c_total) &&
    al_truthy(xao_pred_is_tint_p(p1)) &&
    al_truthy(xao_pred_is_tint_p(p2))) {
    return al_sym("tint");
  } else if (al_truthy(xao_pred_is_int_p(p1)) && al_truthy(xao_pred_is_int_p(p2))) {
    return al_sym("int");
  } else if (al_truthy(c_total) && al_eq(p1, al_sym("tlist")) && al_eq(p2, al_sym("tlist"))) {
    return al_sym("tlist");
  } else if (al_truthy(xao_pred_is_list_p(p1)) && al_truthy(xao_pred_is_list_p(p2))) {
    return al_sym("list");
  } else if (al_truthy(c_total) &&
    al_truthy(xao_pred_is_total_p(p1)) &&
    al_truthy(xao_pred_is_total_p(p2))) {
    return al_sym("total");
  } else {
    return nullptr;
  }
}

/// Check that every argument expression infers a total Lean 4 semantic predicate.
[[nodiscard]] AlVal xao_cert_all_total_p(auto args, auto pmap, auto shadow) {
  if (al_is_null(args)) {
    return true;
  } else if (al_truthy(xao_pred_is_total_p(
    xao_cert_infer_pred(
      al_head(args),
      al_narrow<XaoSymAnyMap>(pmap),
      al_narrow<XaoShadowSet>(shadow)
    )
  ))) {
    return xao_cert_all_total_p(al_tail(args), pmap, shadow);
  } else {
    return nullptr;
  }
}

/// Infer the strongest AlienOptRules result predicate (tfix/fix/tint/int/tlist/list/total) for let-binding proof hygiene.
[[nodiscard]] AlVal xao_cert_infer_pred(auto expr, XaoSymAnyMap pmap, XaoShadowSet shadow) {
  if (al_is_null(expr)) {
    if (al_has(shadow, al_sym("__xa_nil_sym"))) {
      return nullptr;
    } else {
      return al_sym("tlist");
    }
  } else if (al_eq(expr, true)) {
    if (al_has(shadow, true)) {
      return nullptr;
    } else {
      return al_sym("total");
    }
  } else if (al_truthy(xao_int_lit_p(expr))) {
    if (al_truthy(xao_fixnum_fits(expr))) {
      return al_sym("tfix");
    } else {
      return al_sym("tint");
    }
  } else if (al_is_sym(expr)) {
    return al_map_get_or(pmap, expr, nullptr);
  } else if (!(al_is_pair(expr) && al_truthy(xao_proper_list_p(expr)) && al_is_sym(al_head(expr)))) {
    return nullptr;
  } else {
    const auto op = al_head(expr);
    const auto args = al_tail(expr);
    if (al_has(shadow, op)) {
      return nullptr;
    } else if (al_truthy(xao_fix_op_p(op))) {
      if (al_truthy(xao_list_len_eq(args, int64_t{2}))) {
        if (al_eq(xao_cert_infer_pred(al_nth(int64_t{0}, args), pmap, shadow), al_sym("tfix")) &&
          al_eq(xao_cert_infer_pred(al_nth(int64_t{1}, args), pmap, shadow), al_sym("tfix"))) {
          return al_sym("tfix");
        } else {
          return al_sym("fix");
        }
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("+")) || al_eq(op, al_sym("-")) || al_eq(op, al_sym("*"))) {
      if (al_truthy(xao_list_len_eq(args, int64_t{2}))) {
        const auto p0 = xao_cert_infer_pred(al_nth(int64_t{0}, args), pmap, shadow);
        const auto p1 = xao_cert_infer_pred(al_nth(int64_t{1}, args), pmap, shadow);
        if (al_truthy(xao_pred_is_tint_p(p0)) && al_truthy(xao_pred_is_tint_p(p1))) {
          return al_sym("tint");
        } else if (al_truthy(xao_pred_is_int_p(p0)) && al_truthy(xao_pred_is_int_p(p1))) {
          return al_sym("int");
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("list"))) {
      if (al_truthy(xao_cert_all_total_p(args, pmap, shadow))) {
        return al_sym("tlist");
      } else {
        return al_sym("list");
      }
    } else if (al_eq(op, al_sym("cons")) && al_truthy(xao_list_len_eq(args, int64_t{2}))) {
      const auto pa = xao_cert_infer_pred(al_nth(int64_t{0}, args), pmap, shadow);
      const auto pd = xao_cert_infer_pred(al_nth(int64_t{1}, args), pmap, shadow);
      if (al_truthy(xao_pred_is_total_p(pa)) && al_eq(pd, al_sym("tlist"))) {
        return al_sym("tlist");
      } else if (al_truthy(xao_pred_is_list_p(pd))) {
        return al_sym("list");
      } else if (al_truthy(xao_pred_is_total_p(pa)) && al_truthy(xao_pred_is_total_p(pd))) {
        return al_sym("total");
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("reverse")) && al_truthy(xao_list_len_eq(args, int64_t{1}))) {
      if (al_truthy(xao_pred_is_total_p(xao_cert_infer_pred(al_nth(int64_t{0}, args), pmap, shadow)))) {
        return al_sym("tlist");
      } else {
        return al_sym("list");
      }
    } else if (al_eq(op, al_sym("append")) && al_truthy(xao_list_len_eq(args, int64_t{2}))) {
      const auto pa = xao_cert_infer_pred(al_nth(int64_t{0}, args), pmap, shadow);
      const auto pb = xao_cert_infer_pred(al_nth(int64_t{1}, args), pmap, shadow);
      if (al_truthy(xao_pred_is_total_p(pa)) && al_eq(pb, al_sym("tlist"))) {
        return al_sym("tlist");
      } else if (al_truthy(xao_pred_is_list_p(pb))) {
        return al_sym("list");
      } else if (al_truthy(xao_pred_is_total_p(pa)) && al_truthy(xao_pred_is_total_p(pb))) {
        return al_sym("total");
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("if")) && al_truthy(xao_list_len_eq(args, int64_t{3}))) {
      return xao_pred_join(
        xao_cert_infer_pred(al_nth(int64_t{1}, args), pmap, shadow),
        xao_cert_infer_pred(al_nth(int64_t{2}, args), pmap, shadow),
        xao_pred_is_total_p(xao_cert_infer_pred(al_nth(int64_t{0}, args), pmap, shadow))
      );
    } else if ((al_eq(op, al_sym("not")) ||
        al_eq(op, al_sym("null")) ||
        al_eq(op, al_sym("pairp")) ||
        al_eq(op, al_sym("numberp"))) &&
      al_truthy(xao_list_len_eq(args, int64_t{1}))) {
      if (al_truthy(xao_pred_is_total_p(xao_cert_infer_pred(al_nth(int64_t{0}, args), pmap, shadow)))) {
        return al_sym("total");
      } else {
        return nullptr;
      }
    } else if ((al_eq(op, al_sym("and")) || al_eq(op, al_sym("or")) || al_eq(op, al_sym("equal"))) &&
      al_truthy(xao_list_len_eq(args, int64_t{2}))) {
      if (al_truthy(xao_pred_is_total_p(xao_cert_infer_pred(al_nth(int64_t{0}, args), pmap, shadow))) &&
        al_truthy(xao_pred_is_total_p(xao_cert_infer_pred(al_nth(int64_t{1}, args), pmap, shadow)))) {
        return al_sym("total");
      } else {
        return nullptr;
      }
    } else if (al_truthy(xao_total_cmp_fix_op_p(op)) && al_truthy(xao_list_len_eq(args, int64_t{2}))) {
      if (al_eq(xao_cert_infer_pred(al_nth(int64_t{0}, args), pmap, shadow), al_sym("tfix")) &&
        al_eq(xao_cert_infer_pred(al_nth(int64_t{1}, args), pmap, shadow), al_sym("tfix"))) {
        return al_sym("total");
      } else {
        return nullptr;
      }
    } else if (al_truthy(xao_total_cmp_int_op_p(op)) && al_truthy(xao_list_len_eq(args, int64_t{2}))) {
      if (al_truthy(xao_pred_is_tint_p(xao_cert_infer_pred(al_nth(int64_t{0}, args), pmap, shadow))) &&
        al_truthy(xao_pred_is_tint_p(xao_cert_infer_pred(al_nth(int64_t{1}, args), pmap, shadow)))) {
        return al_sym("total");
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Map an internal semantic predicate tag to its Lean 4 predicate name in AlienOptRules.
[[nodiscard]] AlVal xao_cert_pred_lean_name(auto pk) {
  const auto xar_case_k = pk;
  if (al_equal(xar_case_k, al_sym("tfix"))) {
    return "isTotalFixRes";
  } else if (al_equal(xar_case_k, al_sym("fix"))) {
    return "isFixRes";
  } else if (al_equal(xar_case_k, al_sym("tint"))) {
    return "isTotalIntRes";
  } else if (al_equal(xar_case_k, al_sym("int"))) {
    return "isIntRes";
  } else if (al_equal(xar_case_k, al_sym("tlist"))) {
    return "isTotalListRes";
  } else if (al_equal(xar_case_k, al_sym("list"))) {
    return "isListRes";
  } else if (al_equal(xar_case_k, al_sym("total"))) {
    return "isTotalRes";
  } else {
    return nullptr;
  }
}

/// Emit Lean 4 AlienOptRules evaluation terms for a list of call arguments.
[[nodiscard]] std::tuple<XaoStrList, int64_t> xao_emit_cert_args(std::vector<AlVal> args, XaoSymStrMap vmap, int64_t ctr, XaoStrList acc) {
  if (al_list_empty(args)) {
    return std::make_tuple(al_reverse(acc), ctr);
  } else {
    const auto [s, c1] = xao_emit_cert_expr(al_head(args), vmap, ctr);
    return xao_emit_cert_args(al_tail(args), vmap, c1, al_cons(s, acc));
  }
}

/// Emit nested evalCons / (.ok .nil) Lean 4 terms for a (list ...) expression.
[[nodiscard]] std::tuple<std::string, int64_t> xao_emit_cert_list_elems(std::vector<AlVal> elems, XaoSymStrMap vmap, int64_t ctr) {
  if (al_list_empty(elems)) {
    return std::make_tuple("(.ok .nil)", ctr);
  } else {
    const auto [sh, c1] = xao_emit_cert_expr(al_head(elems), vmap, ctr);
    const auto [st, c2] = xao_emit_cert_list_elems(al_tail(elems), vmap, c1);
    return std::make_tuple(al_cat("(evalCons ", sh, " ", st, ")"), c2);
  }
}

/// Emit nested evalLet Lean 4 terms for sequential let* bindings with fresh _lv_ binders.
[[nodiscard]] std::tuple<std::string, int64_t> xao_emit_cert_letstar(std::vector<AlVal> binds, auto body, XaoSymStrMap vmap, int64_t ctr) {
  if (al_list_empty(binds)) {
    return xao_emit_cert_expr(body, vmap, ctr);
  } else {
    const auto b = al_head(binds);
    const auto vs = xao_bind_var_sym(b);
    const auto lid = al_cat("_lv_", al_str(ctr));
    const auto [rs, c1] = xao_emit_cert_expr(al_head(al_tail(b)), vmap, al_fx_add(ctr, int64_t{1}));
    const auto [bs, c2] = xao_emit_cert_letstar(
      al_tail(binds),
      body,
      al_put(vmap, vs, al_cat("(.ok ", lid, ")")),
      c1
    );
    return std::make_tuple(al_cat("(evalLet ", rs, " (fun ", lid, " => ", bs, "))"), c2);
  }
}

/// Emit nested evalLet Lean 4 terms for parallel let bindings evaluating all RHSes in the outer env.
[[nodiscard]] std::tuple<std::string, int64_t> xao_emit_cert_let(std::vector<AlVal> binds, auto body, XaoSymStrMap eval_vmap, XaoSymStrMap body_vmap, int64_t ctr) {
  if (al_list_empty(binds)) {
    return xao_emit_cert_expr(body, body_vmap, ctr);
  } else {
    const auto b = al_head(binds);
    const auto vs = xao_bind_var_sym(b);
    const auto lid = al_cat("_lv_", al_str(ctr));
    const auto [rs, c1] = xao_emit_cert_expr(al_head(al_tail(b)), eval_vmap, al_fx_add(ctr, int64_t{1}));
    const auto [bs, c2] = xao_emit_cert_let(
      al_tail(binds),
      body,
      eval_vmap,
      al_put(body_vmap, vs, al_cat("(.ok ", lid, ")")),
      c1
    );
    return std::make_tuple(al_cat("(evalLet ", rs, " (fun ", lid, " => ", bs, "))"), c2);
  }
}

/// Translate a certificateable Alien expression into its AlienOptRules Lean 4 evaluation term.
[[nodiscard]] std::tuple<std::string, int64_t> xao_emit_cert_expr(auto expr, XaoSymStrMap vmap, int64_t ctr) {
  if (al_is_null(expr)) {
    return std::make_tuple("(.ok .nil)", ctr);
  } else if (al_eq(expr, true)) {
    return std::make_tuple("(.ok .tVal)", ctr);
  } else if (al_truthy(xao_int_lit_p(expr))) {
    if (al_truthy(xao_fixnum_fits(expr))) {
      return std::make_tuple(al_cat("(.ok (ofFix ", xao_lean_int(expr), "))"), ctr);
    } else {
      return std::make_tuple(al_cat("(.ok (ofInt ", xao_lean_int(expr), "))"), ctr);
    }
  } else if (al_is_sym(expr)) {
    return std::make_tuple(al_narrow<std::string>(al_get(vmap, expr)), ctr);
  } else if (al_is_pair(expr)) {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (al_eq(hd, al_sym("let*"))) {
      return xao_emit_cert_letstar(al_head(args), al_head(al_tail(args)), vmap, ctr);
    } else if (al_eq(hd, al_sym("let"))) {
      return xao_emit_cert_let(al_head(args), al_head(al_tail(args)), vmap, vmap, ctr);
    } else if (al_eq(hd, al_sym("list"))) {
      return xao_emit_cert_list_elems(args, vmap, ctr);
    } else {
      const auto info = xao_cert_op_info(hd);
      const auto [astrs, c1] = xao_emit_cert_args(args, vmap, ctr, nullptr);
      return std::make_tuple(al_cat("(", al_tail(info), " ", xao_join(astrs, " "), ")"), c1);
    }
  } else {
    return std::make_tuple("(.ok .nil)", ctr);
  }
}

/// Emit the Lean 4 tactic proving one root rewrite step (decide for const-fold, or apply law_*_sound).
[[nodiscard]] std::string xao_emit_cert_root_step(AlSym srule, AlSym sdir, XaoLawMap law_map) {
  if (al_eq(srule, al_sym("const-fold"))) {
    return "decide";
  } else {
    const auto law = al_get(law_map, srule);
    const auto thm = al_cat("law_", xao_lean_law_ident(srule), "_sound");
    const auto reqs = al_if(al_eq(sdir, al_sym("bwd")), [&]() { return xao_law_bwd_reqs(law); }, [&]() { return xao_law_fwd_reqs(law); });
    const auto pfx = (al_eq(sdir, al_sym("bwd")) ? "symm; apply " : "apply ");
    if (al_is_null(reqs)) {
      return al_cat(pfx, thm);
    } else {
      return al_cat(pfx, thm, " <;> opt_guard");
    }
  }
}

/// Return the 0-based index of the first differing element between two lists, or -1 if identical.
template <typename A>
[[nodiscard]] int64_t xao_find_diff_idx_loop(std::vector<A> xs, std::vector<A> ys, int64_t idx) {
  if (al_list_empty(xs) || al_list_empty(ys)) {
    return int64_t{-1};
  } else if (al_equal(al_head(xs), al_head(ys))) {
    return xao_find_diff_idx_loop(al_tail(xs), al_tail(ys), al_fx_add(idx, int64_t{1}));
  } else {
    return idx;
  }
}

/// Emit Lean 4 call arguments with a single argument slot replaced by a congruence hole variable.
[[nodiscard]] std::tuple<AlVal, AlVal> xao_emit_cert_args_with_hole(auto args, auto idx, auto cur, auto hole_str, auto vmap, auto ctr, auto acc) {
  if (al_is_null(args)) {
    return std::make_tuple(al_reverse(acc), ctr);
  } else if (cur == idx) {
    return xao_emit_cert_args_with_hole(
      al_tail(args),
      idx,
      al_fx_add(cur, int64_t{1}),
      hole_str,
      vmap,
      ctr,
      al_cons(hole_str, acc)
    );
  } else {
    const auto [s, c1] = xao_emit_cert_expr(
      al_head(args),
      al_narrow<XaoSymStrMap>(vmap),
      al_narrow<int64_t>(ctr)
    );
    return xao_emit_cert_args_with_hole(
      al_tail(args),
      idx,
      al_fx_add(cur, int64_t{1}),
      hole_str,
      vmap,
      c1,
      al_cons(s, acc)
    );
  }
}

/// Emit nested evalCons Lean 4 terms with one list element replaced by a congruence hole variable.
[[nodiscard]] std::tuple<AlVal, AlVal> xao_emit_cert_list_with_hole(auto args, auto idx, auto cur, auto hole_str, auto vmap, auto ctr) {
  if (al_is_null(args)) {
    return std::make_tuple("(.ok .nil)", ctr);
  } else if (cur == idx) {
    const auto [st, c1] = xao_emit_cert_list_with_hole(
      al_tail(args),
      idx,
      al_fx_add(cur, int64_t{1}),
      hole_str,
      vmap,
      ctr
    );
    return std::make_tuple(al_cat("(evalCons ", hole_str, " ", st, ")"), c1);
  } else {
    const auto [sh, c1] = xao_emit_cert_expr(
      al_head(args),
      al_narrow<XaoSymStrMap>(vmap),
      al_narrow<int64_t>(ctr)
    );
    const auto [st, c2] = xao_emit_cert_list_with_hole(
      al_tail(args),
      idx,
      al_fx_add(cur, int64_t{1}),
      hole_str,
      vmap,
      c1
    );
    return std::make_tuple(al_cat("(evalCons ", sh, " ", st, ")"), c2);
  }
}

/// Emit the single-hole Lean 4 context lambda body for congrArg congruence lifting.
[[nodiscard]] std::tuple<AlVal, AlVal> xao_emit_cert_ctx_hole(auto op, auto args, auto idx, auto vmap, auto ctr) {
  if (al_eq(op, al_sym("list"))) {
    return xao_emit_cert_list_with_hole(args, idx, int64_t{0}, "_xa_hole", vmap, ctr);
  } else {
    const auto info = xao_cert_op_info(op);
    const auto [astrs, c1] = xao_emit_cert_args_with_hole(args, idx, int64_t{0}, "_xa_hole", vmap, ctr, nullptr);
    return std::make_tuple(al_cat("(", al_tail(info), " ", xao_join(astrs, " "), ")"), c1);
  }
}

/// Emit a Lean 4 tactic proof for one equational rewrite step under `tctx`, wrapping single-arg nested edits in congrArg.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xao_emit_cert_one_step_ctx(auto sfrom, auto sto, auto srule, auto sdir, auto vmap, auto shadow, auto int_vars, auto law_map, auto tctx, auto ctr) {
  const auto vshadow = xao_shadow_add_syms(al_map_keys(vmap), shadow);
  if (al_equal(sfrom, sto)) {
    return std::make_tuple("rfl", ctr);
  } else if (al_truthy(xao_verify_root_step_k_ctx(
    sfrom,
    sto,
    srule,
    sdir,
    law_map,
    nullptr,
    vshadow,
    int_vars,
    al_sym("untyped"),
    tctx
  ))) {
    return std::make_tuple(xao_emit_cert_root_step(
      al_narrow<AlSym>(srule),
      al_narrow<AlSym>(sdir),
      al_narrow<XaoLawMap>(law_map)
    ), ctr);
  } else if (!(al_is_pair(sfrom) &&
    al_is_pair(sto) &&
    al_is_sym(al_head(sfrom)) &&
    al_eq(al_head(sfrom), al_head(sto)))) {
    return std::make_tuple("rfl", ctr);
  } else {
    const auto op = al_head(sfrom);
    const auto a1 = al_tail(sfrom);
    const auto a2 = al_tail(sto);
    const auto didx = xao_find_diff_idx_loop(a1, a2, int64_t{0});
    if (didx < int64_t{0}) {
      return std::make_tuple("rfl", ctr);
    } else {
      const auto [ctx_s, c1] = xao_emit_cert_ctx_hole(op, a1, didx, vmap, ctr);
      const auto [sub_t, c2] = xao_emit_cert_one_step_ctx(
        al_nth(didx, a1),
        al_nth(didx, a2),
        srule,
        sdir,
        vmap,
        vshadow,
        int_vars,
        law_map,
        tctx,
        c1
      );
      return std::make_tuple(al_cat("exact congrArg (fun _xa_hole => ", ctx_s, ") (by ", sub_t, ")"), c2);
    }
  }
}

/// Accumulate Eq.trans prefixes in order under `tctx`, sharing one closing parenthesis per preceding step.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xao_emit_cert_step_chain_loop_ctx(auto steps, auto vmap, auto shadow, auto int_vars, auto law_map, auto tctx, auto ctr, XaoStrList prefix, XaoStrList suffix) {
  const auto st = al_head(steps);
  const auto from = al_head(st);
  const auto to = al_head(al_tail(st));
  const auto rule = al_head(al_tail(al_tail(st)));
  const auto dir = al_head(al_tail(al_tail(al_tail(st))));
  if (al_is_null(al_tail(steps))) {
    const auto [last, c1] = xao_emit_cert_one_step_ctx(
      from,
      to,
      rule,
      dir,
      vmap,
      shadow,
      int_vars,
      law_map,
      tctx,
      ctr
    );
    return std::make_tuple(al_if(al_is_null(prefix), [&]() { return last; }, [&]() { return al_bytes_concat(xao_rev_append(prefix, al_cons(last, suffix))); }), c1);
  } else {
    const auto [mid_s, c1] = xao_emit_cert_expr(to, al_narrow<XaoSymStrMap>(vmap), al_narrow<int64_t>(ctr));
    const auto [proof, c2] = xao_emit_cert_one_step_ctx(
      from,
      to,
      rule,
      dir,
      vmap,
      shadow,
      int_vars,
      law_map,
      tctx,
      c1
    );
    return xao_emit_cert_step_chain_loop_ctx(
      al_tail(steps),
      vmap,
      shadow,
      int_vars,
      law_map,
      tctx,
      c2,
      al_cons(") (by ", al_cons(proof, al_cons(") (by ", al_cons(mid_s, al_cons("exact Eq.trans (b := ", prefix))))),
      al_cons(")", suffix)
    );
  }
}

/// Chain Lean rewrite steps in one pass under `tctx` without repeatedly copying the remaining proof string.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xao_emit_cert_step_chain_ctx(auto steps, auto vmap, auto shadow, auto int_vars, auto law_map, auto tctx, auto ctr) {
  if (al_is_null(steps)) {
    return std::make_tuple("rfl", ctr);
  } else {
    return xao_emit_cert_step_chain_loop_ctx(
      steps,
      vmap,
      shadow,
      int_vars,
      law_map,
      tctx,
      ctr,
      nullptr,
      nullptr
    );
  }
}

/// Replace the nth element of a list (used to step arguments one by one during app congruence proof emission).
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xao_replace_nth_loop(std::vector<A> xs, int64_t idx, A val, int64_t cur, std::vector<A> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    return xao_replace_nth_loop(
      al_tail(xs),
      idx,
      val,
      al_fx_add(cur, int64_t{1}),
      al_cons(al_if((cur == idx), [&]() { return val; }, [&]() { return al_head(xs); }), acc)
    );
  }
}

/// Emit sequential congrArg + Eq.trans proofs under `tctx` for optimized call arguments followed by outer e-graph steps.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xao_emit_cert_app_args_ctx(auto op, auto cur_args, auto arg_opts, auto arg_pcs, auto idx, auto vmap, auto pmap, auto shadow, auto int_vars, auto law_map, auto outer_steps, auto tctx, auto ctr) {
  if (al_is_null(arg_pcs)) {
    if (al_is_null(outer_steps)) {
      return std::make_tuple("rfl", ctr);
    } else {
      return xao_emit_cert_step_chain_ctx(outer_steps, vmap, shadow, int_vars, law_map, tctx, ctr);
    }
  } else {
    const auto a_old = al_nth(idx, cur_args);
    const auto a_new = al_head(arg_opts);
    const auto apc = al_head(arg_pcs);
    if (al_equal(a_old, a_new)) {
      return xao_emit_cert_app_args_ctx(
        op,
        cur_args,
        al_tail(arg_opts),
        al_tail(arg_pcs),
        al_fx_add(idx, int64_t{1}),
        vmap,
        pmap,
        shadow,
        int_vars,
        law_map,
        outer_steps,
        tctx,
        ctr
      );
    } else {
      const auto next_args = xao_replace_nth_loop(cur_args, al_narrow<int64_t>(idx), a_new, int64_t{0}, {});
      const auto [ctx_s, c1] = xao_emit_cert_ctx_hole(op, cur_args, idx, vmap, ctr);
      const auto [sub_t, c2] = xao_emit_cert_proof_ctx(
        a_old,
        a_new,
        apc,
        vmap,
        pmap,
        shadow,
        int_vars,
        law_map,
        tctx,
        c1
      );
      const auto step_t = al_cat("exact congrArg (fun _xa_hole => ", ctx_s, ") (by ", sub_t, ")");
      const auto [rest_t, c3] = xao_emit_cert_app_args_ctx(
        op,
        next_args,
        al_tail(arg_opts),
        al_tail(arg_pcs),
        al_fx_add(idx, int64_t{1}),
        vmap,
        pmap,
        shadow,
        int_vars,
        law_map,
        outer_steps,
        tctx,
        c2
      );
      if (al_equal(rest_t, "rfl")) {
        return std::make_tuple(step_t, c3);
      } else {
        const auto [mid_s, c4] = xao_emit_cert_expr(al_cons(op, next_args), al_narrow<XaoSymStrMap>(vmap), c3);
        return std::make_tuple(al_cat("exact Eq.trans (b := ", mid_s, ") (by ", step_t, ") (by ", rest_t, ")"), c4);
      }
    }
  }
}

/// Unconditional AlienOptRules closure lemma for a partial fix (fx ops) or int (generic + - *) predicate, or nil.
[[nodiscard]] AlVal xao_cert_closure_lemma(auto pk, auto op) {
  if (al_eq(pk, al_sym("fix"))) {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("fx+"))) {
      return "isFixRes_evalFxAdd";
    } else if (al_equal(xar_case_k, al_sym("fx-"))) {
      return "isFixRes_evalFxSub";
    } else if (al_equal(xar_case_k, al_sym("fx*"))) {
      return "isFixRes_evalFxMul";
    } else if (al_equal(xar_case_k, al_sym("fxand"))) {
      return "isFixRes_evalFxAnd";
    } else if (al_equal(xar_case_k, al_sym("fxor"))) {
      return "isFixRes_evalFxOr";
    } else if (al_equal(xar_case_k, al_sym("fxxor"))) {
      return "isFixRes_evalFxXor";
    } else if (al_equal(xar_case_k, al_sym("fxshl"))) {
      return "isFixRes_evalFxShl";
    } else if (al_equal(xar_case_k, al_sym("fxshr"))) {
      return "isFixRes_evalFxShr";
    } else {
      return nullptr;
    }
  } else if (al_eq(pk, al_sym("int"))) {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("+"))) {
      return "isIntRes_evalAdd";
    } else if (al_equal(xar_case_k, al_sym("-"))) {
      return "isIntRes_evalSub";
    } else if (al_equal(xar_case_k, al_sym("*"))) {
      return "isIntRes_evalMul";
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Tactic proving a let binding's predicate on its optimized RHS: a partial fix/int predicate of a binary fx or generic
/// op uses its unconditional closure lemma directly (opt_guard's depth-first search can time out there).
[[nodiscard]] std::string xao_cert_let_guard_tactic(auto pk, auto rn, auto shadow) {
  const auto lem = [&]() -> AlVal {
    if (al_is_pair(rn) &&
      al_is_sym(al_head(rn)) &&
      al_truthy(xao_list_len_eq(rn, int64_t{3})) &&
      (!(al_has(shadow, al_head(rn))))) {
      return xao_cert_closure_lemma(pk, al_head(rn));
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(lem)) {
    return "opt_guard";
  } else {
    return al_cat("exact ", lem, " _ _");
  }
}

/// Promote a binding RHS predicate to its total counterpart inside evalLet_congr_pred once evaluation succeeds.
[[nodiscard]] AlVal xao_cert_promote_let_pred(auto pk) {
  const auto xar_case_k = pk;
  if (al_equal(xar_case_k, al_sym("tfix"))) {
    return al_sym("tfix");
  } else if (al_equal(xar_case_k, al_sym("fix"))) {
    return al_sym("tfix");
  } else if (al_equal(xar_case_k, al_sym("tint"))) {
    return al_sym("tint");
  } else if (al_equal(xar_case_k, al_sym("int"))) {
    return al_sym("tint");
  } else if (al_equal(xar_case_k, al_sym("tlist"))) {
    return al_sym("tlist");
  } else if (al_equal(xar_case_k, al_sym("list"))) {
    return al_sym("tlist");
  } else {
    return al_sym("total");
  }
}

/// Emit nested evalLet_congr / evalLet_congr_pred Lean 4 proofs for a sequential let* expression under `tctx`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xao_emit_cert_letstar_proof_ctx(auto bcerts, auto orig_body, auto opt_body, auto body_pc, auto vmap, auto pmap, auto shadow, auto int_vars, auto law_map, auto tctx, auto ctr) {
  if (al_is_null(bcerts)) {
    return xao_emit_cert_proof_ctx(
      orig_body,
      opt_body,
      body_pc,
      vmap,
      pmap,
      shadow,
      int_vars,
      law_map,
      tctx,
      ctr
    );
  } else {
    const auto bc = al_head(bcerts);
    const auto vs = al_at_c<0>(bc);
    const auto ro = al_at_c<1>(bc);
    const auto rn = al_at_c<2>(bc);
    const auto rp = al_at_c<3>(bc);
    const auto lid = al_cat("_lv_", al_str(ctr));
    const auto hid = al_cat("_hlv_", al_str(ctr));
    const auto [rhs_t, c1] = xao_emit_cert_proof_ctx(
      ro,
      rn,
      rp,
      vmap,
      pmap,
      shadow,
      int_vars,
      law_map,
      tctx,
      al_fx_add(ctr, int64_t{1})
    );
    const auto pk = xao_cert_infer_pred(rn, al_narrow<XaoSymAnyMap>(pmap), al_narrow<XaoShadowSet>(shadow));
    const auto pname = xao_cert_pred_lean_name(pk);
    const auto vm1 = al_put(vmap, vs, al_cat("(.ok ", lid, ")"));
    const auto pm1 = al_put(pmap, vs, xao_cert_promote_let_pred(pk));
    const auto sh1 = al_put(shadow, vs, true);
    const auto blhs = al_vec_get_or(bc, int64_t{4}, vs);
    const auto iv1 = xao_bind_update_intvars_ctx(al_list(blhs, rn), shadow, int_vars, tctx);
    const auto [rest_t, c2] = xao_emit_cert_letstar_proof_ctx(
      al_tail(bcerts),
      orig_body,
      opt_body,
      body_pc,
      vm1,
      pm1,
      sh1,
      iv1,
      law_map,
      tctx,
      c1
    );
    if (!al_is_null(pname)) {
      return std::make_tuple(al_cat("exact evalLet_congr_pred (P := ", pname, ") (by ", rhs_t, ") (by ", xao_cert_let_guard_tactic(pk, rn, shadow), ") (fun ", lid, " ", hid, " => by ", rest_t, ")"), c2);
    } else {
      return std::make_tuple(al_cat("exact evalLet_congr (by ", rhs_t, ") (fun ", lid, " => by ", rest_t, ")"), c2);
    }
  }
}

/// Emit nested evalLet_congr / evalLet_congr_pred Lean 4 proofs for a parallel let expression under `tctx`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xao_emit_cert_let_proof_ctx(auto bcerts, auto orig_body, auto opt_body, auto body_pc, auto eval_vm, auto eval_pm, auto eval_sh, auto eval_iv, auto body_vm, auto body_pm, auto body_sh, auto body_iv, auto law_map, auto tctx, auto ctr) {
  if (al_is_null(bcerts)) {
    return xao_emit_cert_proof_ctx(
      orig_body,
      opt_body,
      body_pc,
      body_vm,
      body_pm,
      body_sh,
      body_iv,
      law_map,
      tctx,
      ctr
    );
  } else {
    const auto bc = al_head(bcerts);
    const auto vs = al_at_c<0>(bc);
    const auto ro = al_at_c<1>(bc);
    const auto rn = al_at_c<2>(bc);
    const auto rp = al_at_c<3>(bc);
    const auto lid = al_cat("_lv_", al_str(ctr));
    const auto hid = al_cat("_hlv_", al_str(ctr));
    const auto [rhs_t, c1] = xao_emit_cert_proof_ctx(
      ro,
      rn,
      rp,
      eval_vm,
      eval_pm,
      eval_sh,
      eval_iv,
      law_map,
      tctx,
      al_fx_add(ctr, int64_t{1})
    );
    const auto pk = xao_cert_infer_pred(
      rn,
      al_narrow<XaoSymAnyMap>(eval_pm),
      al_narrow<XaoShadowSet>(eval_sh)
    );
    const auto pname = xao_cert_pred_lean_name(pk);
    const auto bvm1 = al_put(body_vm, vs, al_cat("(.ok ", lid, ")"));
    const auto bpm1 = al_put(body_pm, vs, xao_cert_promote_let_pred(pk));
    const auto bsh1 = al_put(body_sh, vs, true);
    const auto blhs = al_vec_get_or(bc, int64_t{4}, vs);
    const auto biv1 = xao_bind_update_intvars_into_ctx(al_list(blhs, rn), eval_sh, eval_iv, body_iv, tctx);
    const auto [rest_t, c2] = xao_emit_cert_let_proof_ctx(
      al_tail(bcerts),
      orig_body,
      opt_body,
      body_pc,
      eval_vm,
      eval_pm,
      eval_sh,
      eval_iv,
      bvm1,
      bpm1,
      bsh1,
      biv1,
      law_map,
      tctx,
      c1
    );
    if (!al_is_null(pname)) {
      return std::make_tuple(al_cat("exact evalLet_congr_pred (P := ", pname, ") (by ", rhs_t, ") (by ", xao_cert_let_guard_tactic(pk, rn, eval_sh), ") (fun ", lid, " ", hid, " => by ", rest_t, ")"), c2);
    } else {
      return std::make_tuple(al_cat("exact evalLet_congr (by ", rhs_t, ") (fun ", lid, " => by ", rest_t, ")"), c2);
    }
  }
}

/// Dispatch Lean 4 tactic proof generation over structured proof certificates under `tctx`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xao_emit_cert_proof_ctx(auto orig, auto opt, auto pcert, auto vmap, auto pmap, auto shadow, auto int_vars, auto law_map, auto tctx, auto ctr) {
  if (al_equal(orig, opt) || al_is_null(pcert)) {
    return std::make_tuple("rfl", ctr);
  } else {
    const auto tag = al_at_c<0>(pcert);
    if (al_eq(tag, al_sym("steps"))) {
      return xao_emit_cert_step_chain_ctx(
        al_at_c<1>(pcert),
        vmap,
        shadow,
        int_vars,
        law_map,
        tctx,
        ctr
      );
    } else if (al_eq(tag, al_sym("let*"))) {
      return xao_emit_cert_letstar_proof_ctx(
        al_at_c<1>(pcert),
        al_nth(int64_t{2}, orig),
        al_nth(int64_t{2}, opt),
        al_at_c<2>(pcert),
        vmap,
        pmap,
        shadow,
        int_vars,
        law_map,
        tctx,
        ctr
      );
    } else if (al_eq(tag, al_sym("let"))) {
      return xao_emit_cert_let_proof_ctx(
        al_at_c<1>(pcert),
        al_nth(int64_t{2}, orig),
        al_nth(int64_t{2}, opt),
        al_at_c<2>(pcert),
        vmap,
        pmap,
        shadow,
        int_vars,
        vmap,
        pmap,
        shadow,
        int_vars,
        law_map,
        tctx,
        ctr
      );
    } else if (al_eq(tag, al_sym("app"))) {
      return xao_emit_cert_app_args_ctx(
        al_at_c<1>(pcert),
        al_at_c<2>(pcert),
        al_at_c<3>(pcert),
        al_at_c<4>(pcert),
        int64_t{0},
        vmap,
        pmap,
        shadow,
        int_vars,
        law_map,
        al_at_c<5>(pcert),
        tctx,
        ctr
      );
    } else {
      return std::make_tuple("rfl", ctr);
    }
  }
}

/// Build Lean 4 theorem parameter binders, value mappings, and initial semantic predicates for a defun (skipping valid `&rest`).
/// Only an i64/fixnum parameter outside a BigInt-capable scope gets the `BitVec 61` fix61 binder; an exact `int`
/// parameter is modelled as a mathematical `Int`, and a `num` parameter stays an opaque total `OptVal`.
[[nodiscard]] std::tuple<bool, XaoStrList, XaoSymStrMap, XaoSymAnyMap> xao_build_param_cert_envs(std::vector<AlVal> params, bool allow_big, XaoStrSet seen_lids, XaoStrList binders, XaoSymStrMap vmap, XaoSymAnyMap pmap) {
  if (al_list_empty(params)) {
    return std::make_tuple(true, al_reverse(binders), vmap, pmap);
  } else {
    const auto p = al_head(params);
    if (al_truthy(xao_rest_kw_p(p))) {
      if (al_is_pair(al_tail(params)) &&
        al_list_empty(al_tail(al_tail(params))) &&
        (!al_truthy(xao_rest_kw_p(al_head(al_tail(params)))))) {
        return xao_build_param_cert_envs(al_tail(params), allow_big, seen_lids, binders, vmap, pmap);
      } else {
        return std::make_tuple(false, nullptr, vmap, pmap);
      }
    } else {
      const auto ps = xao_param_sym(p);
      const auto pt = xao_param_type(p);
      if (al_is_null(ps) || al_eq(ps, al_sym("__xa_nil_sym"))) {
        return std::make_tuple(false, nullptr, vmap, pmap);
      } else {
        const auto lid = al_cat("p_", xao_lean_ident(ps));
        if (al_has(seen_lids, lid) || al_has(vmap, ps)) {
          return std::make_tuple(false, nullptr, vmap, pmap);
        } else {
          const auto is_int = xao_int_type_p(pt);
          const auto is_fix = al_and(xao_i64_type_p(pt), [&]() -> AlVal { return al_is_null(allow_big); });
          const auto bstr = [&]() -> AlVal {
            if (al_truthy(is_fix)) {
              return al_cat("(", lid, " : BitVec 61)");
            } else if (al_truthy(is_int)) {
              return al_cat("(", lid, " : Int)");
            } else {
              return al_cat("(", lid, " : OptVal)");
            }
          }();
          const auto vexpr = [&]() -> AlVal {
            if (al_truthy(is_fix)) {
              return al_cat("(.ok (.fix ", lid, "))");
            } else if (al_truthy(is_int)) {
              return al_cat("(.ok (ofInt ", lid, "))");
            } else {
              return al_cat("(.ok ", lid, ")");
            }
          }();
          const auto pk = [&]() -> AlVal {
            if (al_truthy(is_fix)) {
              return al_sym("tfix");
            } else if (al_truthy(is_int)) {
              return al_sym("tint");
            } else {
              return al_sym("total");
            }
          }();
          return xao_build_param_cert_envs(
            al_tail(params),
            allow_big,
            al_put(seen_lids, lid, true),
            al_cons(bstr, binders),
            al_put(vmap, ps, vexpr),
            al_put(pmap, ps, pk)
          );
        }
      }
    }
  }
}

/// Disambiguate colliding Lean 4 theorem names by appending a numeric suffix.
[[nodiscard]] std::string xao_pick_unique_thm_name_loop(std::string base, int64_t idx, XaoStrSet seen) {
  const auto cand = al_if((idx == int64_t{0}), [&]() { return base; }, [&]() { return al_cat(base, "_", al_str(idx)); });
  if (al_has(seen, cand)) {
    return xao_pick_unique_thm_name_loop(base, al_fx_add(idx, int64_t{1}), seen);
  } else {
    return cand;
  }
}

/// Emit one Lean 4 equivalence theorem and `#print axioms` check inside a scratch arena under `tctx`.
// local
[[nodiscard]] std::string xao_emit_defun_cert_body_ctx(std::string tname, std::string bstr, auto e_orig, auto e_opt, auto pc, XaoSymStrMap vmap, XaoSymAnyMap pmap, XaoShadowSet psh, XaoSymAnyMap piv, XaoLawMap law_map, auto tctx) {
  // with-arena
  const auto [s_orig, _c1] = xao_emit_cert_expr(e_orig, vmap, int64_t{0});
  const auto [s_opt, _c2] = xao_emit_cert_expr(e_opt, vmap, int64_t{0});
  const auto [s_proof, _c3] = xao_emit_cert_proof_ctx(
    e_orig,
    e_opt,
    pc,
    vmap,
    pmap,
    psh,
    piv,
    law_map,
    tctx,
    int64_t{0}
  );
  return al_cat("theorem ", tname, bstr, " :\n", "    ", s_orig, " =\n", "    ", s_opt, " := by\n", "  ", s_proof, "\n", "#print axioms ", tname, "\n\n");
}

/// Emit one complete Lean 4 soundness theorem and #print axioms check for a rewritten defun.
[[nodiscard]] std::tuple<std::string, XaoStrSet> xao_emit_defun_cert(std::vector<AlVal> rec, XaoLawMap law_map, XaoSymSet bmap, XaoStrSet seen_thms) {
  const auto fname = al_at_c<0>(rec);
  const auto params = al_at_c<1>(rec);
  const auto allow_big = al_at_c<2>(rec);
  const auto orig_body = al_at_c<3>(rec);
  const auto opt_body = al_at_c<4>(rec);
  const auto body_certs = al_at_c<5>(rec);
  const auto chg = al_at_c<6>(rec);
  const auto ok = al_at_c<7>(rec);
  const auto psh = al_at_c<8>(rec);
  const auto piv = al_at_c<9>(rec);
  const auto tctx = al_if((al_len(rec) > int64_t{10}), [&]() { return al_at_c<10>(rec); }, [&]() { return nullptr; });
  if (al_is_null(chg) ||
    al_is_null(ok) ||
    (!(al_truthy(xao_list_len_eq_fast(orig_body, int64_t{1})))) ||
    (!(al_truthy(xao_list_len_eq_fast(opt_body, int64_t{1})))) ||
    (!(al_truthy(xao_list_len_eq_fast(body_certs, int64_t{1}))))) {
    return std::make_tuple("", seen_thms);
  } else {
    const auto [pok, binders, vmap, pmap] = xao_build_param_cert_envs(
      params,
      al_truthy(allow_big),
      AlMap{},
      nullptr,
      AlMap{},
      AlMap{}
    );
    if (al_is_null(pok)) {
      return std::make_tuple("", seen_thms);
    } else {
      const auto e_orig = al_head(orig_body);
      const auto e_opt = al_head(opt_body);
      const auto pc = al_head(body_certs);
      if (al_equal(e_orig, e_opt) ||
        (!(al_truthy(xao_cert_pcert_ok_p_ctx(e_orig, e_opt, pc, vmap, psh, piv, law_map, bmap, tctx))))) {
        return std::make_tuple("", seen_thms);
      } else {
        const auto base_thm = al_cat("opt_", xao_lean_ident(fname), "_sound");
        const auto tname = xao_pick_unique_thm_name_loop(base_thm, int64_t{0}, seen_thms);
        const auto bstr = al_if(al_is_null(binders), [&]() { return ""; }, [&]() { return al_cat(" ", xao_join(binders, " ")); });
        return std::make_tuple(xao_emit_defun_cert_body_ctx(
          tname,
          bstr,
          e_orig,
          e_opt,
          pc,
          vmap,
          pmap,
          psh,
          piv,
          law_map,
          tctx
        ), al_put(seen_thms, tname, true));
      }
    }
  }
}

/// Emit Lean 4 soundness theorems for all certified defun records in a program.
[[nodiscard]] std::string xao_emit_defun_certs_loop(std::vector<std::vector<AlVal>> crecs, XaoLawMap law_map, XaoSymSet bmap, XaoStrSet seen_thms, XaoStrList acc) {
  if (al_list_empty(crecs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto [txt, seen2] = xao_emit_defun_cert(al_head(crecs), law_map, bmap, seen_thms);
    return xao_emit_defun_certs_loop(
      al_tail(crecs),
      law_map,
      bmap,
      seen2,
      al_if((al_len(txt) == int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(txt, acc); })
    );
  }
}

/// Format a list of strings as a Lean 4 list literal for the usedLaws / usedSteps manifest.
[[nodiscard]] std::string xao_lean_str_list(XaoStrList xs, XaoStrList acc) {
  if (al_is_null(xs)) {
    return al_cat("[", xao_join(al_reverse(acc), ", "), "]");
  } else {
    return xao_lean_str_list(al_tail(xs), al_cons(xao_lean_str(al_head(xs)), acc));
  }
}

/// Assemble the full AlienOptCert Lean 4 certificate file with manifest decide-theorems and per-defun proofs.
[[nodiscard]] AlVal xao_emit_lean_proof_text_core(auto crecs, auto laws) {
  const auto law_map = xao_build_law_map(laws);
  const auto bmap = xao_builtin_law_names_map();
  const auto [used_laws, used_steps] = xao_collect_crecs_rules(crecs, nullptr, nullptr);
  const auto init_seen = al_put(al_put(AlMap{}, "opt_cert_laws_certified", true), "opt_cert_steps_certified", true);
  const auto thms_txt = xao_emit_defun_certs_loop(
    al_narrow<std::vector<std::vector<AlVal>>>(crecs),
    law_map,
    bmap,
    init_seen,
    nullptr
  );
  return al_bytes_concat(al_list(
    "-- Mechanically generated proof-carrying optimization certificate by alien-opt\n",
    "-- Kernel-checked in Lean 4 against AlienOptRules (complete proof, Init only).\n",
    "import alien_opt_rules\n",
    "open AlienOptRules\n\n",
    "set_option linter.unusedVariables false\n\n",
    "namespace AlienOptCert\n\n",
    "def usedLaws : List String :=\n",
    "  ",
    xao_lean_str_list(used_laws, nullptr),
    "\n\n",
    "def usedSteps : List String :=\n",
    "  ",
    xao_lean_str_list(used_steps, nullptr),
    "\n\n",
    "theorem opt_cert_laws_certified : allLawsCertified usedLaws = true := by\n",
    "  decide\n",
    "#print axioms opt_cert_laws_certified\n\n",
    "theorem opt_cert_steps_certified : allStepsCertified usedSteps = true := by\n",
    "  decide\n",
    "#print axioms opt_cert_steps_certified\n\n",
    thms_txt,
    "end AlienOptCert\n"
  ));
}

/// Generate the complete Lean 4 optimization certificate inside a temporary allocation arena.
[[nodiscard]] AlVal xao_emit_lean_proof_text(auto crecs, auto laws) {
  return xao_emit_lean_proof_text_core(crecs, laws);
}

