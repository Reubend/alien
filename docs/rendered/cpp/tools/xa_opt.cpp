// [Alien pure view (cpp) | 20 fns, 0 structs | 12 effectful]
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
template <typename M, typename K> inline bool al_has(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; m.find(static_cast<typename DM::key_type>(k)); }) {
    return m.find(static_cast<typename DM::key_type>(k)) != m.end();
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_has(*mp, k);
    return false;
  } else { (void)m; (void)k; return false; }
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
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline std::vector<std::string> al_sys_argv() { return {}; }

[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xao_optimize_program_guarded_res_lg(std::vector<AlVal> forms, auto laws, int64_t max_iters, int64_t node_cap, bool require_lean_cert, std::vector<AlVal> res, bool litget);

/// Fail-closed result: every form kept verbatim, defuns counted, rewritten=0 verified=0, no Lean certificate records.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xao_guard_keep_all(std::vector<AlVal> forms) {
  const auto n = xao_prog_ast_size(forms);
  return std::make_tuple(forms, std::vector<AlVal>{
    xao_count_defuns(forms, int64_t{0}),
    int64_t{0},
    int64_t{0},
    n,
    n,
    int64_t{0},
  }, nullptr);
}

/// Guarded optimizer over a precomputed resolution with the literal-get law on outside the certifying modes.
[[nodiscard]] AlVal xao_optimize_program_guarded_res(std::vector<AlVal> forms, auto laws, int64_t max_iters, int64_t node_cap, bool require_lean_cert, std::vector<AlVal> res) {
  return xao_optimize_program_guarded_res_lg(
    forms,
    laws,
    max_iters,
    node_cap,
    require_lean_cert,
    res,
    (!require_lean_cert)
  );
}

/// Guarded optimizer over a precomputed resolution. Fails closed (nothing rewritten) on an unresolved import, on a
/// trait or impl it cannot read or a reserved space-led declaration (Wave-T15), or when a top-level macro call or
/// macro-generating macro (here or in an imported file) may define, or shadow, any built-in; otherwise defs that call
/// known macros are kept verbatim and restored by position. `litget` switches the literal-get law.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xao_optimize_program_guarded_res_lg(std::vector<AlVal> forms, auto laws, int64_t max_iters, int64_t node_cap, bool require_lean_cert, std::vector<AlVal> res, bool litget) {
  if (al_truthy(al_at_c<1>(res)) ||
    al_truthy(al_at_c<4>(res)) ||
    al_truthy(xao_mod_depth_exceeded_p(forms)) ||
    al_truthy(xao_t15_unsafe_forms_p(forms))) {
    return xao_guard_keep_all(forms);
  } else {
    const auto sc = xao_mg_scan_toplevel(forms, nullptr, al_at_c<0>(res));
    const auto macros = al_tail(sc);
    if (al_truthy(al_head(sc))) {
      return xao_guard_keep_all(forms);
    } else {
      const auto mod_exps1 = xao_collect_mod_exports_with_imps(forms, al_at_c<2>(res));
      const auto mod_tdecls = al_if((al_len(res) > int64_t{5}), [&]() { return al_at_c<5>(res); }, [&]() { return AlMap{}; });
      const auto shadow = xao_shadow_merge(al_at_c<3>(res), xao_collect_top_shadow(forms, AlMap{}));
      if (al_len(macros) == int64_t{0}) {
        return xao_optimize_program_cert_with_shadow_ex_tl(
          forms,
          laws,
          max_iters,
          node_cap,
          require_lean_cert,
          shadow,
          mod_exps1,
          mod_tdecls,
          litget
        );
      } else {
        const auto [pforms, n] = xao_mg_protect_loop(forms, macros, nullptr, int64_t{0});
        if (n == int64_t{0}) {
          return xao_optimize_program_cert_with_shadow_ex_tl(
            forms,
            laws,
            max_iters,
            node_cap,
            require_lean_cert,
            shadow,
            mod_exps1,
            mod_tdecls,
            litget
          );
        } else {
          const auto [oforms, sv, crecs] = xao_optimize_program_cert_with_shadow_ex_tl(
            pforms,
            laws,
            max_iters,
            node_cap,
            require_lean_cert,
            shadow,
            mod_exps1,
            mod_tdecls,
            litget
          );
          const auto rr = xao_mg_restore_loop(forms, oforms, macros, nullptr);
          if (al_is_null(al_head(rr))) {
            return xao_guard_keep_all(forms);
          } else {
            const auto rforms = al_tail(rr);
            const auto onodes = xao_prog_ast_size(forms);
            const auto nnodes = al_if((al_at_c<1>(sv) == int64_t{0}), [&]() { return onodes; }, [&]() { return xao_prog_ast_size(rforms); });
            return std::make_tuple(rforms, std::vector<AlVal>{
              al_at_c<0>(sv),
              al_at_c<1>(sv),
              al_at_c<2>(sv),
              onodes,
              nnodes,
              al_at_c<5>(sv),
            }, crecs);
          }
        }
      }
    }
  }
}

/// Guarded optimizer resolving imports across dir and repeatable lib-dirs, failing closed on any unresolved or malformed import.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xao_optimize_program_guarded_ex(std::vector<AlVal> forms, auto laws, int64_t max_iters, int64_t node_cap, bool require_lean_cert, std::string dir, XaoStrList lib_dirs) {
  return xao_optimize_program_guarded_res(
    forms,
    laws,
    max_iters,
    node_cap,
    require_lean_cert,
    xao_mg_resolve(forms, dir, lib_dirs)
  );
}

/// Protect, optimize, and restore using entry directory dir with no additional --lib-dir search roots.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xao_optimize_program_guarded(std::vector<AlVal> forms, auto laws, int64_t max_iters, int64_t node_cap, bool require_lean_cert, std::string dir) {
  return xao_optimize_program_guarded_ex(
    forms,
    laws,
    max_iters,
    node_cap,
    require_lean_cert,
    dir,
    nullptr
  );
}

/// one stderr note per custom law (not a built-in) that the differential check cannot evaluate
// effects: (!io !fs)
[[nodiscard]] AlVal xao_law_notes_loop(std::vector<std::vector<AlVal>> laws, XaoSymSet bmap) {
  if (al_list_empty(laws)) {
    return nullptr;
  } else {
    if (al_has(bmap, xao_law_name(al_head(laws)))) {
      (void)(nullptr);
    } else {
      (void)(xao_law_unchecked_note(al_head(laws)));
    }
    return xao_law_notes_loop(al_tail(laws), bmap);
  }
}

/// Format the single-line OPT summary showing defun, rewrite, verified, custom, AST-node, and timing stats.
[[nodiscard]] std::string xao_format_stats(int64_t dcnt, int64_t rcnt, int64_t vcnt, int64_t ucnt, bool custom, int64_t onodes, int64_t nnodes, int64_t ms) {
  return al_cat("OPT defuns=", al_str(dcnt), " rewritten=", al_str(rcnt), " verified=", al_str(vcnt), al_if(custom, [&]() { return al_cat(" unverified_custom=", al_str(ucnt)); }, [&]() { return ""; }), " orig_nodes=", al_str(onodes), " opt_nodes=", al_str(nnodes), " ms=", al_str(ms));
}

/// CLI reader: parse a file, resolve its imports once, then reject dotted code and malformed ->> outside known
/// macro-call arguments (precise unless the guard keeps the program verbatim); returns (t . #(forms res)) or (nil . msg).
// effects: (!fs-ro !try)
[[nodiscard]] std::pair<bool, AlVal> xao_parse_program_file(std::string in_path, XaoStrList lib_dirs) {
  const auto rd = al_try([=]() -> AlVal {
    return al_read_file(in_path);
  });
  if (!(al_eq(al_at_c<0>(rd), al_sym("ok")))) {
    return std::pair<bool, AlVal>{nullptr, al_cat("cannot read file: ", in_path)};
  } else {
    const auto src = al_at_c<1>(rd);
    const auto r = xao_parse_program_raw(src);
    if (al_is_null(al_head(r))) {
      return std::pair<bool, AlVal>{nullptr, al_cat("parse error in ", in_path, ": ", al_tail(r))};
    } else {
      const auto forms = al_tail(r);
      const auto res = xao_mg_resolve(forms, xao_dirname(in_path), lib_dirs);
      const auto err = xao_check_res(forms, src, res);
      if (al_is_null(err)) {
        return std::pair<bool, AlVal>{true, std::vector<AlVal>{forms, res}};
      } else {
        return std::pair<bool, AlVal>{nullptr, al_cat("parse error in ", in_path, ": ", err)};
      }
    }
  }
}

/// Return true when `p` contains ASCII control bytes unsafe in file paths.
// local
[[nodiscard]] bool xao_path_bad_ctrl_p(std::string p, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_at(p, i);
    return ((c < int64_t{32}) || (c == int64_t{127}));
  }())) {
    return true;
  } else {
    return xao_path_bad_ctrl_p(p, al_fx_add(i, int64_t{1}), n);
  }
}

/// Strip trailing slashes from a path while preserving `"/"`.
// local
[[nodiscard]] std::string xao_strip_slashes(std::string p, int64_t n) {
  if ((n > int64_t{1}) && (al_at(p, al_fx_sub(n, int64_t{1})) == int64_t{47})) {
    return xao_strip_slashes(p, al_fx_sub(n, int64_t{1}));
  } else {
    return al_sub(p, int64_t{0}, n);
  }
}

/// Walk every prefix component of `p` via `sys-lstat` and return the first symlinked prefix, or nil.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xao_out_symlink_hit_loop(std::string p, int64_t i, int64_t n) {
  if (i > n) {
    return nullptr;
  } else if ((i < n) && (!(al_at(p, i) == int64_t{47}))) {
    return xao_out_symlink_hit_loop(p, al_fx_add(i, int64_t{1}), n);
  } else {
    const auto pfx = al_sub(p, int64_t{0}, i);
    if ((al_len(pfx) == int64_t{0}) || al_equal(pfx, ".") || al_equal(pfx, "..")) {
      return xao_out_symlink_hit_loop(p, al_fx_add(i, int64_t{1}), n);
    } else {
      const auto lr = al_try([=]() -> AlVal {
        return sys_lstat(pfx);
      });
      const auto st = al_if((al_is_vec(lr) && al_eq(al_at_c<0>(lr), al_sym("ok"))), [&]() { return al_at_c<1>(lr); }, [&]() { return nullptr; });
      if ((!al_is_null(st)) && ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{40960})) {
        return pfx;
      } else {
        return xao_out_symlink_hit_loop(p, al_fx_add(i, int64_t{1}), n);
      }
    }
  }
}

/// Validate an output path (`--out` or `--emit-lean-proof`) against control bytes, symlinks, directories, and non-regular files (e.g. FIFOs).
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xao_validate_out_path(std::string flag, auto out_path) {
  if (al_is_null(out_path)) {
    return nullptr;
  } else if ((al_len(out_path) == int64_t{0}) ||
    xao_path_bad_ctrl_p(al_narrow<std::string>(out_path), int64_t{0}, al_len(out_path))) {
    return al_cat("invalid ", flag, " path: ", out_path);
  } else {
    const auto p = xao_strip_slashes(al_narrow<std::string>(out_path), al_len(out_path));
    const auto shit = xao_out_symlink_hit_loop(
      p,
      (((al_len(p) > int64_t{0}) && (al_at_c<0>(p) == int64_t{47})) ? int64_t{1} : int64_t{0}),
      al_len(p)
    );
    if (!al_is_null(shit)) {
      return al_cat("Security error: refusing symlinked ", flag, " path: ", shit);
    } else {
      const auto sr = al_try([=]() -> AlVal {
        return al_sys_stat(out_path);
      });
      const auto st = al_if((al_is_vec(sr) && al_eq(al_at_c<0>(sr), al_sym("ok"))), [&]() { return al_at_c<1>(sr); }, [&]() { return nullptr; });
      if (al_is_null(st)) {
        return nullptr;
      } else if (al_truthy(al_nth(int64_t{3}, st))) {
        return al_cat(flag, " path is a directory: ", out_path);
      } else if ((!((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768})) &&
        (!(al_equal(out_path, "/dev/null")))) {
        return al_cat(flag, " path is not a regular file: ", out_path);
      } else {
        return nullptr;
      }
    }
  }
}

/// Lexically normalize path `p`, collapsing repeated `/`, `.`, and `..` segments for non-existent path alias detection.
// local
[[nodiscard]] std::vector<std::string> xao_norm_path_loop(std::string p, int64_t i, int64_t n, int64_t seg_start, bool abs_p, std::vector<std::string> acc) {
  if (i > n) {
    return al_reverse(acc);
  } else if ((i < n) && (!(al_at(p, i) == int64_t{47}))) {
    return xao_norm_path_loop(p, al_fx_add(i, int64_t{1}), n, seg_start, abs_p, acc);
  } else {
    const auto seg = al_sub(p, seg_start, i);
    return xao_norm_path_loop(
      p,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(i, int64_t{1}),
      abs_p,
      [&]() -> AlVal {
        if ((al_len(seg) == int64_t{0}) || al_equal(seg, ".")) {
          return acc;
        } else if (al_equal(seg, "..")) {
          if (al_is_pair(acc) && (!(al_equal(al_head(acc), "..")))) {
            return al_tail(acc);
          } else if (abs_p) {
            return acc;
          } else {
            return al_cons("..", acc);
          }
        } else {
          return al_cons(seg, acc);
        }
      }()
    );
  }
}

/// Return a canonically formatted lexical path (anchored at CWD when relative) for comparing output paths before either exists.
// local
// effects: (!fs-ro !try)
[[nodiscard]] std::string xao_norm_path(std::string p) {
  const auto raw_abs = ((al_len(p) > int64_t{0}) && (al_at_c<0>(p) == int64_t{47}));
  const auto cr = [&]() -> AlVal {
    if (al_truthy(raw_abs)) {
      return nullptr;
    } else {
      return al_try([=]() -> AlVal {
        return sys_getcwd();
      });
    }
  }();
  const auto cwd = [&]() -> AlVal {
    if (al_is_vec(cr) &&
      al_eq(al_at_c<0>(cr), al_sym("ok")) &&
      al_is_str(al_at_c<1>(cr)) &&
      (al_len(al_at_c<1>(cr)) > int64_t{0}) &&
      (al_at_c<0>(al_at_c<1>(cr)) == int64_t{47})) {
      return al_at_c<1>(cr);
    } else {
      return nullptr;
    }
  }();
  const auto full = al_if(((!al_truthy(raw_abs)) && (!al_is_null(cwd))), [&]() { return al_cat(cwd, "/", p); }, [&]() { return p; });
  const auto abs_p = al_or(raw_abs, [&]() -> AlVal { return (!al_is_null(cwd)); });
  const auto segs = xao_norm_path_loop(full, int64_t{0}, al_len(full), int64_t{0}, al_truthy(abs_p), {});
  const auto joined = al_string_join(segs, "/");
  if (al_truthy(abs_p)) {
    return al_cat("/", joined);
  } else if (al_len(joined) == int64_t{0}) {
    return ".";
  } else {
    return joined;
  }
}

/// Return true when two paths alias each other (lexically after normalization, or same existing inode via `-ef`).
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool xao_same_file_p(std::string a, std::string b) {
  if (al_equal(xao_norm_path(a), xao_norm_path(b))) {
    return true;
  } else {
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
    } else {
      return (al_head(al_sys_exec(al_list("/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", a, b), "")) == int64_t{0});
    }
  }
}

/// Refuse output paths that alias the input file, the custom laws file, or each other.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xao_validate_out_aliases(auto out_path, auto lean_proof_path, auto in_path, auto laws_path) {
  if ((!al_is_null(out_path)) &&
    (!al_is_null(in_path)) &&
    xao_same_file_p(al_narrow<std::string>(out_path), al_narrow<std::string>(in_path))) {
    return al_cat("refusing to overwrite input file: ", out_path);
  } else if ((!al_is_null(lean_proof_path)) &&
    (!al_is_null(in_path)) &&
    xao_same_file_p(
      al_narrow<std::string>(lean_proof_path),
      al_narrow<std::string>(in_path)
    )) {
    return al_cat("refusing to overwrite input file: ", lean_proof_path);
  } else if ((!al_is_null(out_path)) &&
    (!al_is_null(laws_path)) &&
    xao_same_file_p(al_narrow<std::string>(out_path), al_narrow<std::string>(laws_path))) {
    return al_cat("refusing to overwrite laws file: ", out_path);
  } else if ((!al_is_null(lean_proof_path)) &&
    (!al_is_null(laws_path)) &&
    xao_same_file_p(
      al_narrow<std::string>(lean_proof_path),
      al_narrow<std::string>(laws_path)
    )) {
    return al_cat("refusing to overwrite laws file: ", lean_proof_path);
  } else if ((!al_is_null(out_path)) &&
    (!al_is_null(lean_proof_path)) &&
    xao_same_file_p(
      al_narrow<std::string>(out_path),
      al_narrow<std::string>(lean_proof_path)
    )) {
    return al_cat("--out and --emit-lean-proof must not refer to the same file: ", out_path);
  } else {
    return nullptr;
  }
}

/// Safely write `text` to `out-path` under `xa-try`, returning nil on success or an error message string.
// local
// effects: (!fs !try)
[[nodiscard]] AlVal xao_safe_write_file(std::string out_path, std::string text) {
  const auto wr = al_try([=]() -> AlVal {
    return al_write_file(out_path, text);
  });
  if (al_is_vec(wr) && al_eq(al_at_c<0>(wr), al_sym("ok"))) {
    return nullptr;
  } else {
    return al_cat("cannot write output file: ", out_path);
  }
}

/// Driver for --file mode: load laws, parse program, run guarded optimization, emit Lean cert, write output and stats.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xao_run_optimize_file(XaoOptsMap opts) {
  const auto in_path = al_get(opts, "file");
  const auto laws_path = al_get(opts, "laws");
  const auto lean_proof_path = al_get(opts, "emit-lean-proof");
  const auto out_path = al_get(opts, "out");
  const auto lib_dirs = al_reverse(al_get(opts, "lib-dirs"));
  const auto lib_err = xao_validate_lib_dirs(lib_dirs);
  const auto out_err = al_or(
    xao_validate_out_path("--out", out_path),
    [&]() -> AlVal {
      return al_or(
        xao_validate_out_path("--emit-lean-proof", lean_proof_path),
        [&]() -> AlVal {
          return xao_validate_out_aliases(out_path, lean_proof_path, in_path, laws_path);
        }
      );
    }
  );
  if (al_is_null(in_path)) {
    return xao_err("missing --file <in.aln> (or pass --self-test / --list-builtin-laws / --help)");
  } else if (!al_is_null(lib_err)) {
    return xao_err(lib_err);
  } else if (!al_is_null(out_err)) {
    return xao_err(out_err);
  } else if ((!al_is_null(laws_path)) && (!al_is_null(lean_proof_path))) {
    return xao_err("--laws cannot be combined with --emit-lean-proof: custom uncertified laws cannot be emitted into a Lean 4 certificate");
  } else if (!al_truthy(xao_mod_file_p(in_path))) {
    return xao_err(al_cat("input file not found: ", in_path));
  } else {
    const auto t0 = al_sys_time_ns();
    const auto base_laws = xao_builtin_laws();
    return xao_let_ok_or(
      xao_err,
      (laws(
        [&]() -> AlVal {
          if (al_is_null(laws_path)) {
            return al_cons(true, base_laws);
          } else {
            return xao_let_ok(
              claws(xao_load_laws_file(laws_path))(),
              al_cons(true, xao_append_fast(base_laws, claws))
            );
          }
        }()
      ))(pf(xao_parse_program_file(in_path, lib_dirs))),
      [&]() -> AlVal {
        const auto iters = al_get(opts, "iters");
        const auto ncap = al_get(opts, "node-cap");
        const auto want_stats = al_get(opts, "stats");
        const auto [oforms, sv, crecs] = xao_optimize_program_guarded_res_lg(
          al_at_c<0>(pf),
          laws,
          iters,
          ncap,
          (!al_is_null(lean_proof_path)),
          al_at_c<1>(pf),
          (al_is_null(lean_proof_path) && (!(al_truthy(al_get(opts, "equiv-orig")))))
        );
        const auto dcnt = al_at_c<0>(sv);
        const auto rcnt = al_at_c<1>(sv);
        const auto vcnt = al_at_c<2>(sv);
        const auto onodes = al_at_c<3>(sv);
        const auto nnodes = al_at_c<4>(sv);
        const auto out_txt = xao_format_out(oforms);
        const auto ms = xao_ms_since(t0);
        const auto st_line = xao_format_stats(
          dcnt,
          rcnt,
          vcnt,
          al_at_c<5>(sv),
          (!al_is_null(laws_path)),
          onodes,
          nnodes,
          ms
        );
        if (!al_is_null(laws_path)) {
          (void)(xao_law_notes_loop(laws, xao_builtin_law_names_map()));
        }
        if (!al_is_null(laws_path)) {
          (void)(xao_write_stderr(al_cat("alien-opt: warning: custom laws from ", laws_path, " are TRUSTED, not proven (only a randomised integer sanity check ran); rewrites that use them are reported as unverified_custom=", al_str(al_at_c<5>(sv)), ", not verified\n")));
        }
        const auto lerr = al_if((!al_is_null(lean_proof_path)), [&]() { return xao_safe_write_file(lean_proof_path, xao_emit_lean_proof_text(crecs, laws)); }, [&]() { return nullptr; });
        if (!al_is_null(lerr)) {
          return xao_err(lerr);
        } else if (!al_is_null(out_path)) {
          const auto werr = xao_safe_write_file(out_path, out_txt);
          if (!al_is_null(werr)) {
            return xao_err(werr);
          } else {
            if (al_truthy(want_stats)) {
              (void)(al_print(st_line));
            }
            return int64_t{0};
          }
        } else {
          (void)(xao_write_stdout(out_txt));
          if (al_truthy(want_stats)) {
            (void)(xao_write_stderr(al_cat(st_line, "\n")));
          }
          return int64_t{0};
        }
      }()
    );
  }
}

/// Return an error message when `--self-test` is combined with optimization or law-listing options.
// local
[[nodiscard]] bool xao_self_test_conflict_p(XaoOptsMap opts) {
  return ((!(al_is_null(al_get(opts, "file")))) ||
    (!(al_is_null(al_get(opts, "out")))) ||
    (!(al_is_null(al_get(opts, "laws")))) ||
    (!(al_is_null(al_get(opts, "emit-lean-proof")))) ||
    (!(al_is_null(al_get(opts, "lib-dirs")))) ||
    al_truthy(al_get(opts, "stats")) ||
    al_truthy(al_get(opts, "equiv-orig")) ||
    (!(al_is_null(al_get(opts, "self-test-in")))) ||
    al_truthy(al_get(opts, "list-builtin-laws")) ||
    al_truthy(al_get(opts, "list-builtin-law-definitions")));
}

/// Exported CLI entrypoint dispatching help, built-in law listing, self-test, and file optimization modes.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xa_cli_main() {
  const auto argv = al_sys_argv();
  const auto args = al_if(al_is_null(argv), [&]() { return nullptr; }, [&]() { return al_tail(argv); });
  if (al_is_null(args)) {
    return xao_err("no arguments given (use --help for usage)");
  } else {
    return xao_let_ok_or(
      xao_err,
      (opts(xao_parse_args_loop(args, xao_default_opts())))(),
      [&]() -> AlVal {
        if (al_truthy(al_get(opts, "help"))) {
          return xao_print_help();
        } else if (al_truthy(al_get(opts, "self-test"))) {
          if (xao_self_test_conflict_p(opts)) {
            return xao_err("--self-test cannot be combined with optimization or law-listing options");
          } else {
            return xao_run_self_test();
          }
        } else if (al_truthy(al_get(opts, "list-builtin-law-definitions"))) {
          return xao_list_builtin_laws(true);
        } else if (al_truthy(al_get(opts, "list-builtin-laws"))) {
          return xao_list_builtin_laws(nullptr);
        } else if (al_truthy(al_get(opts, "self-test-in"))) {
          return xao_run_self_test_in_guarded(al_get(opts, "self-test-in"));
        } else {
          return xao_run_optimize_file(opts);
        }
      }()
    );
  }
}

