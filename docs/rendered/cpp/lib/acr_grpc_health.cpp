// [Alien pure view (cpp) | 29 fns, 7 structs | 16 effectful]
// effects: spawn=2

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

template <typename M = void>
struct AlPid {
  int64_t id{};
  AlPid() = default;
  AlPid(int64_t v) : id(v) {}
  template <typename U, std::enable_if_t<!std::is_same_v<U, M> && (std::is_void_v<U> || std::is_void_v<M>), int> = 0>
  AlPid(const AlPid<U>& o) : id(o.id) {}
  operator int64_t() const { return id; }
  bool operator==(const AlPid&) const = default;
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
template <typename A, typename B> inline auto al_fx_sub(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) - static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) - AlVal(b); }
}
template <typename A, typename B> inline auto al_fx_mul(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) * static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) * AlVal(b); }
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
template <typename T> inline bool al_is_int(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) { (void)x; return true; }
  else if constexpr (requires { x.is_int(); }) return x.is_int();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_int(*x);
  else { (void)x; return false; }
}
template <typename T> inline bool al_is_pid(const T& x) { return al_is_int(x); }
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
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
}
inline void al_assert(bool ok, const char* kind) { if (!ok) throw std::runtime_error(kind); }
inline AlVal al_recv() { return nullptr; }
inline AlVal al_recv_timeout(const AlVal&) { return nullptr; }
inline AlPid<> al_self() { return 0; }
template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }
inline AlVal al_monitor(const AlVal&) { return nullptr; }
template <template <typename...> class V, typename T> struct al_is_spec_of : std::false_type {};
template <template <typename...> class V, typename... Args> struct al_is_spec_of<V, V<Args...>> : std::true_type {};
template <template <typename...> class V, typename... Alts> struct al_find_spec { using type = void; };
template <template <typename...> class V, typename Head, typename... Tail>
struct al_find_spec<V, Head, Tail...> {
  using type = std::conditional_t<al_is_spec_of<V, Head>::value, Head, typename al_find_spec<V, Tail...>::type>;
};
template <typename T, typename U> inline const T* al_get_if(const U& x) {
  using D = std::decay_t<U>;
  if constexpr (std::is_same_v<D, T>) return &x;
  else if constexpr (requires { std::get_if<T>(&x); }) return std::get_if<T>(&x);
  else if constexpr (requires { x.ptr; std::get_if<T>(x.ptr.get()); }) return x.ptr ? std::get_if<T>(x.ptr.get()) : nullptr;
  else if constexpr (requires { x.ptr; requires std::is_same_v<decltype(x.ptr), std::shared_ptr<T>>; }) return x.ptr.get();
  else if constexpr (requires { x.template try_as<T>(); }) return x.template try_as<T>();
  else { (void)x; return nullptr; }
}
template <template <typename...> class V, typename... Alts>
inline auto al_get_if(const std::variant<Alts...>& x) {
  using Match = typename al_find_spec<V, Alts...>::type;
  if constexpr (std::is_void_v<Match>) return static_cast<const V<>*>(nullptr);
  else return std::get_if<Match>(&x);
}
template <template <typename...> class V, typename U>
inline auto al_get_if(const U& x) {
  using D = std::decay_t<U>;
  if constexpr (al_is_spec_of<V, D>::value) return &x;
  else if constexpr (requires { x.ptr; al_get_if<V>(*x.ptr); }) {
    return x.ptr ? al_get_if<V>(*x.ptr) : static_cast<decltype(al_get_if<V>(*x.ptr))>(nullptr);
  } else if constexpr (requires { x.template try_as<V<>>(); }) return x.template try_as<V<>>();
  else { (void)x; return static_cast<const V<>*>(nullptr); }
}

namespace acr_grpc_health {

// export: grpc-health-unknown, grpc-health-serving, grpc-health-not-serving, grpc-health-service-unknown, grpc-health-status-name, grpc-health-encode-req, grpc-health-decode-req, grpc-health-encode-resp, grpc-health-decode-resp, grpchealth, grpchealthcheckres, make-grpchealthcheckres, grpchealthcheckres-grpc-status, grpchealthcheckres-serving-status, grpchealthcheckres-message, grpc-health-new, grpc-health-set, grpc-health-del, grpc-health-get, grpc-health-stop, grpc-health-mount, grpc-health-check

// namespace pb = acr_proto  (import acr_proto)
// namespace _cu = common_util  (import common_util)
// namespace grpc = acr_grpc  (import acr_grpc)
// using namespace result  (import result)

/// Monotonic token generator messages for correlating health registry replies.
struct HTokVal {
  int64_t tok;
};

using HTokReply = std::variant<HTokVal>;

struct HTokNext {
  AlPid<HTokReply> reply_to;
};

struct HTokStop {};

using HTokCmd = std::variant<HTokNext, HTokStop>;

/// Replies returned by the health registry actor.
struct HealthVal {
  int64_t tok;
  bool found;
  int64_t status;
};

struct HealthAck {
  int64_t tok;
  bool ok;
};

using HealthReply = std::variant<HealthVal, HealthAck>;

/// Internal tri-state lookup outcome distinguishing not-found from registry timeout/unavailable.
struct HealthFound {
  int64_t status;
};

struct HealthNotFound {};

struct HealthUnavailable {};

using HealthLookupRes = std::variant<HealthFound, HealthNotFound, HealthUnavailable>;

/// Commands accepted by the health registry actor.
struct HealthSet {
  int64_t tok;
  std::string service;
  int64_t status;
  AlPid<HealthReply> reply_to;
};

struct HealthDel {
  int64_t tok;
  std::string service;
  AlPid<HealthReply> reply_to;
};

struct HealthLookup {
  int64_t tok;
  std::string service;
  AlPid<HealthReply> reply_to;
};

struct HealthStop {
  int64_t tok;
  AlPid<HealthReply> reply_to;
};

using HealthCmd = std::variant<HealthSet, HealthDel, HealthLookup, HealthStop>;

/// Handle to a running concurrency-safe gRPC health registry actor.
struct GrpcHealth {
  AlPid<HealthCmd> pid;
  AlPid<HTokCmd> tok_gen;
};

[[nodiscard]] inline GrpcHealth make_grpchealth(AlPid<HealthCmd> pid, AlPid<HTokCmd> tok_gen) {
  return GrpcHealth{std::move(pid), std::move(tok_gen)};
}

/// Client result of a grpc.health.v1.Health/Check call.
struct GrpcHealthCheckRes {
  int64_t grpc_status;
  int64_t serving_status;
  std::string message;
};

[[nodiscard]] inline GrpcHealthCheckRes make_grpchealthcheckres(int64_t grpc_status, int64_t serving_status, std::string message) {
  return GrpcHealthCheckRes{std::move(grpc_status), std::move(serving_status), std::move(message)};
}

/// HealthCheckResponse.ServingStatus UNKNOWN (0).
[[nodiscard]] int64_t grpc_health_unknown() {
  return int64_t{0};
}

/// HealthCheckResponse.ServingStatus SERVING (1).
[[nodiscard]] int64_t grpc_health_serving() {
  return int64_t{1};
}

/// HealthCheckResponse.ServingStatus NOT_SERVING (2).
[[nodiscard]] int64_t grpc_health_not_serving() {
  return int64_t{2};
}

/// HealthCheckResponse.ServingStatus SERVICE_UNKNOWN (3).
[[nodiscard]] int64_t grpc_health_service_unknown() {
  return int64_t{3};
}

/// Canonical enum name of a ServingStatus code.
[[nodiscard]] std::string grpc_health_status_name(int64_t status) {
  if (status == int64_t{0}) {
    return "UNKNOWN";
  } else if (status == int64_t{1}) {
    return "SERVING";
  } else if (status == int64_t{2}) {
    return "NOT_SERVING";
  } else if (status == int64_t{3}) {
    return "SERVICE_UNKNOWN";
  } else {
    return al_cat("STATUS_", al_str(status));
  }
}

/// Validate RFC 3629 UTF-8 encoding of string s over [i, n), rejecting overlongs and surrogates.
// local
[[nodiscard]] bool utf8_valid_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto b0 = al_at(s, i);
    if (b0 <= int64_t{127}) {
      return utf8_valid_loop(s, al_fx_add(i, int64_t{1}), n);
    } else if ((b0 >= int64_t{194}) && (b0 <= int64_t{223})) {
      return ((al_fx_add(i, int64_t{2}) <= n) &&
        al_truthy(_cu::utf8_cont_p(al_at(s, al_fx_add(i, int64_t{1})))) &&
        utf8_valid_loop(s, al_fx_add(i, int64_t{2}), n));
    } else if ((b0 >= int64_t{224}) && (b0 <= int64_t{239})) {
      return ((al_fx_add(i, int64_t{3}) <= n) &&
        al_truthy([&]() -> AlVal {
          const auto b1 = al_at(s, al_fx_add(i, int64_t{1}));
          const auto b2 = al_at(s, al_fx_add(i, int64_t{2}));
          return al_and(
            _cu::utf8_cont_p(b2),
            [&]() -> AlVal {
              return al_and(
                [&]() -> AlVal {
                  if (b0 == int64_t{224}) {
                    return ((b1 >= int64_t{160}) && (b1 <= int64_t{191}));
                  } else if (b0 == int64_t{237}) {
                    return ((b1 >= int64_t{128}) && (b1 <= int64_t{159}));
                  } else {
                    return _cu::utf8_cont_p(b1);
                  }
                }(),
                [&]() -> AlVal {
                  return utf8_valid_loop(s, al_fx_add(i, int64_t{3}), n);
                }
              );
            }
          );
        }()));
    } else if ((b0 >= int64_t{240}) && (b0 <= int64_t{244})) {
      return ((al_fx_add(i, int64_t{4}) <= n) &&
        al_truthy([&]() -> AlVal {
          const auto b1 = al_at(s, al_fx_add(i, int64_t{1}));
          const auto b2 = al_at(s, al_fx_add(i, int64_t{2}));
          const auto b3 = al_at(s, al_fx_add(i, int64_t{3}));
          return al_and(
            _cu::utf8_cont_p(b2),
            [&]() -> AlVal {
              return al_and(
                _cu::utf8_cont_p(b3),
                [&]() -> AlVal {
                  return al_and(
                    [&]() -> AlVal {
                      if (b0 == int64_t{240}) {
                        return ((b1 >= int64_t{144}) && (b1 <= int64_t{191}));
                      } else if (b0 == int64_t{244}) {
                        return ((b1 >= int64_t{128}) && (b1 <= int64_t{143}));
                      } else {
                        return _cu::utf8_cont_p(b1);
                      }
                    }(),
                    [&]() -> AlVal {
                      return utf8_valid_loop(s, al_fx_add(i, int64_t{4}), n);
                    }
                  );
                }
              );
            }
          );
        }()));
    } else {
      return false;
    }
  }
}

/// Find the LAST occurrence of field number num in fields (proto3 scalar last-wins semantics).
// local
[[nodiscard]] std::optional<pb::Protofield> find_last_field(std::vector<pb::Protofield> fields, int64_t num, std::optional<pb::Protofield> best) {
  if (al_list_empty(fields)) {
    return best;
  } else {
    const auto f = al_head(fields);
    return find_last_field(
      al_tail(fields),
      num,
      al_if((pb::protofield_num(f) == num), [&]() { return f; }, [&]() { return best; })
    );
  }
}

/// Step backward from cut while pointing at a UTF-8 continuation byte so truncation stays valid UTF-8.
// local
[[nodiscard]] int64_t utf8_trunc_pos(std::string s, int64_t cut) {
  if ((cut <= int64_t{0}) || (!(al_truthy(_cu::utf8_cont_p(al_at(s, cut)))))) {
    return cut;
  } else {
    return utf8_trunc_pos(s, al_fx_sub(cut, int64_t{1}));
  }
}

/// Bound a service name echoed into grpc-message trailers to at most 128 valid UTF-8 bytes.
// local
[[nodiscard]] std::string safe_echo_service(std::string svc) {
  if (al_len(svc) <= int64_t{128}) {
    return svc;
  } else {
    return al_cat(al_sub(svc, int64_t{0}, utf8_trunc_pos(svc, int64_t{125})), "...");
  }
}

/// Encode HealthCheckRequest { string service = 1; } (proto3 omits default empty string).
[[nodiscard]] std::string grpc_health_encode_req(std::string service) {
  if (al_len(service) == int64_t{0}) {
    return "";
  } else {
    (void)(pb::proto_field_string(int64_t{1}, service));
    if (false) {
      return w;
    }
    if (false) {
      throw std::runtime_error(al_str(al_cat("grpc-health-encode-req: ", e)));
    }
    return {};
  }
}

/// Decode HealthCheckRequest { string service = 1; } with proto3 last-wins and UTF-8 validation.
[[nodiscard]] Result<std::string, std::string> grpc_health_decode_req(std::string wire) {
  if (al_len(wire) == int64_t{0}) {
    return ok("");
  } else {
    (void)(pb::proto_decode_message(wire));
    if (false) {
      return err(al_cat("invalid HealthCheckRequest: ", e));
    }
    if (false) {
      const auto f = find_last_field(fields, int64_t{1}, std::nullopt);
      if (al_is_null(f)) {
        return ok("");
      } else {
        (void)(pb::protofield_val(f));
        if (false) {
          if (utf8_valid_loop(s, int64_t{0}, al_len(s))) {
            return ok(s);
          } else {
            return err("HealthCheckRequest.service is not valid UTF-8");
          }
        }
        return err("HealthCheckRequest.service must be length-delimited string");
      }
    }
    return {};
  }
}

/// Encode HealthCheckResponse { ServingStatus status = 1; } (proto3 omits default 0 = UNKNOWN).
[[nodiscard]] std::string grpc_health_encode_resp(int64_t status) {
  if (status == int64_t{0}) {
    return "";
  } else {
    (void)(pb::proto_field_varint(int64_t{1}, status));
    if (false) {
      return w;
    }
    if (false) {
      throw std::runtime_error(al_str(al_cat("grpc-health-encode-resp: ", e)));
    }
    return {};
  }
}

/// Decode HealthCheckResponse { ServingStatus status = 1; } with proto3 last-wins semantics.
[[nodiscard]] Result<int64_t, std::string> grpc_health_decode_resp(std::string wire) {
  if (al_len(wire) == int64_t{0}) {
    return ok(int64_t{0});
  } else {
    (void)(pb::proto_decode_message(wire));
    if (false) {
      return err(al_cat("invalid HealthCheckResponse: ", e));
    }
    if (false) {
      const auto f = find_last_field(fields, int64_t{1}, std::nullopt);
      if (al_is_null(f)) {
        return ok(int64_t{0});
      } else {
        (void)(pb::protofield_val(f));
        if (false) {
          return pb::proto_u64_to_i64(u);
        }
        return err("HealthCheckResponse.status must be varint");
      }
    }
    return {};
  }
}

/// Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
// local
// effects: !actors
template <typename M = AlVal>
[[nodiscard]] bool _x_acr_rt_pid_alive(AlPid<M> p) {
  [[maybe_unused]] const auto _s = al_self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return al_is_pid(p);
  }
}

/// Monotonic token counter loop; exits when the registry actor stops or HTokStop arrives.
// local
// effects: !actors
[[nodiscard]] AlSym htok_loop(int64_t seq, AlPid<HealthCmd> hp) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<HTokNext>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    (void)(al_send(reply_to, HTokVal{seq}));
    return htok_loop(al_fx_add(seq, int64_t{1}), hp);
  }
  if (const auto* xar_v = al_get_if<HTokStop>(xar_msg)) {
    (void)xar_v;
    return al_sym("stopped");
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    if (al_equal(p, hp)) {
      return al_sym("stopped");
    }
  }
  return {};
}

/// Wait up to rem-ms for an HTokVal reply, checking tok-gen liveness on short slices so a stopped registry never stalls.
// local
// effects: !actors
[[nodiscard]] int64_t await_htok(AlPid<HTokCmd> tg, int64_t slice, int64_t rem) {
  const auto w = ((rem < slice) ? rem : slice);
  const auto got = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(w); // recv-match
    if (al_is_null(xar_msg)) {
      return int64_t{-1};
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<HTokVal>(xar_m)) {
        const auto t0 = xar_v->tok;
        return t0;
      }
      return nullptr;
    }
  }();
  if (got >= int64_t{0}) {
    return got;
  } else if (al_fx_sub(rem, w) <= int64_t{0}) {
    return int64_t{-1};
  } else if (_x_acr_rt_pid_alive(tg)) {
    return await_htok(
      tg,
      al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{500}; }),
      al_fx_sub(rem, w)
    );
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return int64_t{-1};
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<HTokVal>(xar_m)) {
        const auto t0 = xar_v->tok;
        return t0;
      }
      return {};
    }
  }
}

/// Allocate the next monotonic correlation token for health registry h, or -1 immediately if stopped.
// local
// effects: !actors
[[nodiscard]] int64_t next_health_tok(GrpcHealth h) {
  const auto tg = h.tok_gen;
  if (!_x_acr_rt_pid_alive(tg)) {
    return int64_t{-1};
  } else {
    const AlPid<HTokReply> me = al_self();
    (void)(al_send(tg, HTokNext{me}));
    return await_htok(tg, int64_t{25}, int64_t{2000});
  }
}

/// Wait up to rem-ms for HealthAck(tok), fast-failing if hp dies mid-request (zero leaked monitors).
// local
// effects: !actors
[[nodiscard]] bool await_health_ack(AlPid<HealthCmd> hp, int64_t tok, int64_t slice, int64_t rem) {
  const auto w = ((rem < slice) ? rem : slice);
  const auto got = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(w); // recv-match
    if (al_is_null(xar_msg)) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<HealthAck>(xar_m)) {
        const auto t0 = xar_v->tok;
        const auto ok = xar_v->ok;
        if (t0 == tok) {
          return al_cons(true, ok);
        }
      }
      return nullptr;
    }
  }();
  if (al_truthy(al_head(got))) {
    return al_truthy(al_tail(got));
  } else if (al_fx_sub(rem, w) <= int64_t{0}) {
    return false;
  } else if (_x_acr_rt_pid_alive(hp)) {
    return await_health_ack(
      hp,
      tok,
      al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{500}; }),
      al_fx_sub(rem, w)
    );
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<HealthAck>(xar_m)) {
        const auto t0 = xar_v->tok;
        const auto ok = xar_v->ok;
        if (t0 == tok) {
          return al_truthy(ok);
        }
      }
      return false;
    }
  }
}

/// Wait up to rem-ms for HealthVal(tok), fast-failing if hp dies mid-request (zero leaked monitors).
// local
// effects: !actors
[[nodiscard]] HealthLookupRes await_health_val(AlPid<HealthCmd> hp, int64_t tok, int64_t slice, int64_t rem) {
  const auto w = ((rem < slice) ? rem : slice);
  const auto got = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(w); // recv-match
    if (al_is_null(xar_msg)) {
      return al_cons(nullptr, HealthUnavailable{});
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<HealthVal>(xar_m)) {
        const auto t0 = xar_v->tok;
        const auto found = xar_v->found;
        const auto st = xar_v->status;
        if (t0 == tok) {
          return al_cons(true, al_if(al_truthy(found), [&]() { return HealthFound{st}; }, [&]() { return HealthNotFound{}; }));
        }
      }
      return nullptr;
    }
  }();
  if (al_truthy(al_head(got))) {
    return al_tail(got);
  } else if (al_fx_sub(rem, w) <= int64_t{0}) {
    return HealthUnavailable{};
  } else if (_x_acr_rt_pid_alive(hp)) {
    return await_health_val(
      hp,
      tok,
      al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{500}; }),
      al_fx_sub(rem, w)
    );
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return HealthUnavailable{};
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<HealthVal>(xar_m)) {
        const auto t0 = xar_v->tok;
        const auto found = xar_v->found;
        const auto st = xar_v->status;
        if (t0 == tok) {
          if (al_truthy(found)) {
            return HealthFound{st};
          } else {
            return HealthNotFound{};
          }
        }
      }
      return {};
    }
  }
}

/// Registry actor loop owning the service -> ServingStatus map.
// local
// effects: !actors
[[nodiscard]] AlSym health_actor_loop(std::unordered_map<std::string, int64_t> tab) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<HealthSet>(xar_msg)) {
    const auto tok = xar_v->tok;
    const auto svc = xar_v->service;
    const auto st = xar_v->status;
    const auto reply_to = xar_v->reply_to;
    (void)(al_send(reply_to, HealthAck{tok, true}));
    return health_actor_loop(al_put(tab, svc, st));
  }
  if (const auto* xar_v = al_get_if<HealthDel>(xar_msg)) {
    const auto tok = xar_v->tok;
    const auto svc = xar_v->service;
    const auto reply_to = xar_v->reply_to;
    (void)(al_send(reply_to, HealthAck{tok, true}));
    return health_actor_loop(al_del(tab, svc));
  }
  if (const auto* xar_v = al_get_if<HealthLookup>(xar_msg)) {
    const auto tok = xar_v->tok;
    const auto svc = xar_v->service;
    const auto reply_to = xar_v->reply_to;
    if (al_has(tab, svc)) {
      (void)(al_send(reply_to, HealthVal{tok, true, al_narrow<int64_t>(al_get(tab, svc))}));
    } else {
      (void)(al_send(reply_to, HealthVal{tok, false, int64_t{3}}));
    }
    return health_actor_loop(tab);
  }
  if (const auto* xar_v = al_get_if<HealthStop>(xar_msg)) {
    const auto tok = xar_v->tok;
    const auto reply_to = xar_v->reply_to;
    (void)(al_send(reply_to, HealthAck{tok, true}));
    return al_sym("stopped");
  }
  return {};
}

/// Create a new actor-backed health registry with overall server health ("") set to SERVING.
// effects: !actors
[[nodiscard]] GrpcHealth grpc_health_new() {
  const auto p = al_spawn(health_actor_loop, al_list(al_put(AlMap{}, "", int64_t{1})));
  const auto tg = al_spawn([=]() -> AlVal {
    (void)(al_monitor(p));
    return htok_loop(int64_t{1}, p);
  }, nullptr);
  return make_grpchealth(p, tg);
}

/// Set the serving status for service ("" for overall server health); returns t on acknowledgement.
// effects: !actors
[[nodiscard]] bool grpc_health_set(GrpcHealth h, std::string service, int64_t status) {
  const auto hp = h.pid;
  if (!_x_acr_rt_pid_alive(hp)) {
    return false;
  } else {
    const AlPid<HealthReply> me = al_self();
    const auto tok = next_health_tok(h);
    if (tok < int64_t{0}) {
      return false;
    } else {
      (void)(al_send(hp, HealthSet{tok, service, status, me}));
      return await_health_ack(hp, tok, int64_t{25}, int64_t{5000});
    }
  }
}

/// Remove service from the health registry (subsequent checks report unknown service).
// effects: !actors
[[nodiscard]] bool grpc_health_del(GrpcHealth h, std::string service) {
  const auto hp = h.pid;
  if (!_x_acr_rt_pid_alive(hp)) {
    return false;
  } else {
    const AlPid<HealthReply> me = al_self();
    const auto tok = next_health_tok(h);
    if (tok < int64_t{0}) {
      return false;
    } else {
      (void)(al_send(hp, HealthDel{tok, service, me}));
      return await_health_ack(hp, tok, int64_t{25}, int64_t{5000});
    }
  }
}

/// Look up service status with correlation token, distinguishing absent from timeout/unavailable.
// local
// effects: !actors
[[nodiscard]] HealthLookupRes health_lookup(GrpcHealth h, std::string service) {
  const auto hp = h.pid;
  if (!_x_acr_rt_pid_alive(hp)) {
    return HealthUnavailable{};
  } else {
    const AlPid<HealthReply> me = al_self();
    const auto tok = next_health_tok(h);
    if (tok < int64_t{0}) {
      return HealthUnavailable{};
    } else {
      (void)(al_send(hp, HealthLookup{tok, service, me}));
      return await_health_val(hp, tok, int64_t{25}, int64_t{5000});
    }
  }
}

/// Query the current ServingStatus for service (returns SERVICE_UNKNOWN if absent, UNKNOWN if unavailable).
// effects: !actors
[[nodiscard]] int64_t grpc_health_get(GrpcHealth h, std::string service) {
  const auto xar_m = health_lookup(h, service);
  if (const auto* xar_v = al_get_if<HealthFound>(xar_m)) {
    const auto st = xar_v->status;
    return st;
  }
  if (const auto* xar_v = al_get_if<HealthNotFound>(xar_m)) {
    (void)xar_v;
    return int64_t{3};
  }
  if (const auto* xar_v = al_get_if<HealthUnavailable>(xar_m)) {
    (void)xar_v;
    return int64_t{0};
  }
  return {};
}

/// Stop the token generator actor synchronously if still alive, consuming its DOWN notice.
// local
// effects: !actors
[[nodiscard]] bool stop_htok(AlPid<HTokCmd> tg) {
  if (!_x_acr_rt_pid_alive(tg)) {
    return true;
  } else {
    (void)(al_monitor(tg));
    (void)(al_send(tg, HTokStop{}));
    const auto xar_msg = al_recv_timeout(int64_t{2000}); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        if (al_equal(p, tg)) {
          return true;
        }
      }
      return false;
    }
  }
}

/// Stop the health registry actor cleanly and idempotently, consuming all DOWN notices with zero stale mail.
// effects: !actors
[[nodiscard]] bool grpc_health_stop(GrpcHealth h) {
  const AlPid<HealthReply> me = al_self();
  const auto hp = h.pid;
  const auto tg = h.tok_gen;
  if (!_x_acr_rt_pid_alive(hp)) {
    (void)(stop_htok(tg));
    return true;
  } else {
    const auto tok0 = next_health_tok(h);
    const auto tok = al_if((tok0 < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return tok0; });
    (void)(al_monitor(hp));
    (void)(al_send(hp, HealthStop{tok, me}));
    const auto ok = [&]() -> AlVal {
      const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
      if (al_is_null(xar_msg)) {
        return nullptr;
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (const auto* xar_v = al_get_if<HealthAck>(xar_m)) {
          const auto t0 = xar_v->tok;
          const auto ok0 = xar_v->ok;
          if (t0 == tok) {
            {
              const auto xar_msg_2 = al_recv_timeout(int64_t{5000}); // recv-match
              if (al_is_null(xar_msg_2)) {
                (void)(nullptr);
              } else {
                const auto xar_m_2 = al_at_c<1>(xar_msg_2);
                bool xar_mdone = false;
                if (!xar_mdone && ((al_is_pair(xar_m_2) &&
                  al_eq(al_head(xar_m_2), al_sym("down")) &&
                  (al_is_pair(al_tail(xar_m_2)) &&
                    (al_is_pair(al_tail(al_tail(xar_m_2))) && al_is_null(al_tail(al_tail(al_tail(xar_m_2))))))))) {
                  const auto p = al_head(al_tail(xar_m_2));
                  if (al_equal(p, hp)) {
                    xar_mdone = true;
                    (void)(true);
                  }
                }
              }
            }
            return ok0;
          }
        }
        if (al_is_pair(xar_m) &&
          al_eq(al_head(xar_m), al_sym("down")) &&
          (al_is_pair(al_tail(xar_m)) &&
            (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
          const auto p = al_head(al_tail(xar_m));
          if (al_equal(p, hp)) {
            return true;
          }
        }
        return nullptr;
      }
    }();
    (void)(stop_htok(tg));
    return al_truthy(ok);
  }
}

/// Mount /grpc.health.v1.Health/Check onto routes backed by health registry h.
// effects: (!actors !e)
[[nodiscard]] grpc::Grpcroutesof grpc_health_mount(grpc::Grpcroutesof routes, GrpcHealth h) {
  const grpc::Grpcroutesof result_2 = grpc::grpc_route_unary(
  routes,
  "grpc.health.v1.Health",
  "Check",
  [=](std::string req, [[maybe_unused]] std::unordered_map<std::string, std::string> _md) -> grpc::Grpcreply {
    const auto xar_m = grpc_health_decode_req(req);
    if (false) {
      return grpc::grpc_error(grpc::grpc_invalid_argument(), e);
    }
    if (false) {
      const auto xar_m_2 = health_lookup(h, svc);
      if (const auto* xar_v = al_get_if<HealthFound>(xar_m_2)) {
        const auto st = xar_v->status;
        return grpc::grpc_ok(grpc_health_encode_resp(st));
      }
      if (const auto* xar_v = al_get_if<HealthNotFound>(xar_m_2)) {
        (void)xar_v;
        return grpc::grpc_error(
          grpc::grpc_not_found(),
          al_cat("unknown service: ", safe_echo_service(svc))
        );
      }
      if (const auto* xar_v = al_get_if<HealthUnavailable>(xar_m_2)) {
        (void)xar_v;
        return grpc::grpc_error(grpc::grpc_unavailable(), "health registry unavailable");
      }
      return {};
    }
    return {};
  }
);
  al_assert(al_truthy(_bangactors(_bange)), "ensures");
  return result_2;
}

/// Call /grpc.health.v1.Health/Check for service on client c with timeout-ms.
/// Maps GRPC-NOT-FOUND cleanly to GRPC-HEALTH-SERVICE-UNKNOWN in serving-status.
// effects: (!io !actors)
[[nodiscard]] GrpcHealthCheckRes grpc_health_check(grpc::Grpcclient c, std::string service, int64_t timeout_ms) {
  const auto resp = grpc::grpc_call(
    c,
    "grpc.health.v1.Health",
    "Check",
    grpc_health_encode_req(service),
    AlMap{},
    timeout_ms
  );
  const auto gst = grpc::grpcresponse_status(resp);
  const auto gmsg = grpc::grpcresponse_message(resp);
  if (gst == grpc::grpc_not_found()) {
    return make_grpchealthcheckres(gst, int64_t{3}, gmsg);
  } else if (!(gst == int64_t{0})) {
    return make_grpchealthcheckres(gst, int64_t{0}, gmsg);
  } else {
    (void)(grpc_health_decode_resp(grpc::grpcresponse_payload(resp)));
    if (false) {
      return make_grpchealthcheckres(int64_t{0}, st, "");
    }
    if (false) {
      return make_grpchealthcheckres(grpc::grpc_internal(), int64_t{0}, e);
    }
    return {};
  }
}

}  // namespace acr_grpc_health

