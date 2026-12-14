// [Alien pure view (cpp) | 218 fns, 0 structs | 0 effectful]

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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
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

[[nodiscard]] std::tuple<AlVal, AlVal> xar_num_uses_loop(auto todo, auto ui, auto un);
[[nodiscard]] AlVal xar_strip_nonlist0(auto xs);
[[nodiscard]] AlVal xar_np_param_kinds(auto params, auto acc);
[[nodiscard]] std::string xar_np_op_name(std::string op);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_np_expr(auto e, auto env, auto ftbl, std::string lang);
[[nodiscard]] AlVal xar_np_def(auto f, auto env, auto ftbl, std::string lang);
[[nodiscard]] AlVal xar_np_butlast(auto xs, auto acc);
[[nodiscard]] AlVal xar_t11_helper_uses(auto todo, auto acc);
[[nodiscard]] std::string xar_t11_helper_stem(std::string nm);
[[nodiscard]] std::string xar_t11_rust_prelude(auto stbl, auto ui, auto un, auto any_int, auto any_num);
[[nodiscard]] std::string xar_t11_rust_int_fn(std::string op, std::string chk, std::string iname);
[[nodiscard]] std::string xar_t11_rust_from(std::string nname, std::string src, std::string a);
[[nodiscard]] std::string xar_t11_rust_num_fn(std::string op, std::string sym_op, std::string tr, std::string nname);
[[nodiscard]] std::string xar_t11_cpp_prelude(auto stbl, auto ui, auto any_int, auto any_num);
[[nodiscard]] std::string xar_t11_cpp_int_fn(std::string op, std::string iname);
[[nodiscard]] std::string xar_t11_go_prelude(auto stbl, auto ui, auto any_int, auto any_num, auto used);
[[nodiscard]] std::string xar_t11_py_num_helpers();
[[nodiscard]] bool xar_prim_vec_head_p(std::string nm);
[[nodiscard]] AlVal xar_resolve_type_tparams(auto hn, auto stbl, auto mod_ctx);
[[nodiscard]] AlVal xar_is_type_expr_ctx_p(auto ty, auto stbl, auto tpset, auto mod_ctx);
[[nodiscard]] AlVal xar_flatten_or_args(auto xs);
[[nodiscard]] AlVal xar_render_type_in(auto ty0, auto lang, auto kw, auto env, auto stbl);
[[nodiscard]] bool xar_any_eff_arg_for_evset_p(auto args, auto evset);
[[nodiscard]] AlVal xar_cap_name_valid_p(auto low);
[[nodiscard]] AlVal xar_eff_sym_valid_p(auto x);
[[nodiscard]] AlVal xar_eff_spec_valid_p(auto c0);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xar_split_defun_parts_ev(auto rest, auto evset);
[[nodiscard]] AlVal xar_mod_add_variant_field_defs(auto mdefs, auto vlow, auto fnames);
[[nodiscard]] AlVal xar_rev_set_add(auto xs, auto m);
[[nodiscard]] AlVal xar_mark_stub_defs(auto lows, std::string base, auto stbl);
[[nodiscard]] AlVal xar_mod_ctx_add_only_keys(auto ctx, auto tm, auto ks);
[[nodiscard]] AlVal xar_core_m_prescan_resume(auto rem, auto mres, auto cases, auto mod_ctx, auto mod_pfx);

/// Walk every form for an `int`, `num` or `number` symbol outside call-head and quoted positions,
/// returning `(values uses-int uses-num)` straight from the AST (comments and strings never count).
[[nodiscard]] AlVal xar_num_type_uses(auto forms) {
  return xar_num_uses_loop(forms, nullptr, nullptr);
}

/// Worklist walk of `xar-num-type-uses`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_num_uses_loop(auto todo, auto ui, auto un) {
  if (al_is_null(todo)) {
    return std::make_tuple(ui, un);
  } else if (!al_is_pair(todo)) {
    return std::make_tuple(ui, un);
  } else {
    const auto x = al_head(todo);
    if (al_is_sym(x)) {
      const auto k = xar_num_kind_of_type(x);
      return xar_num_uses_loop(
        al_tail(todo),
        al_or(ui, [&]() -> AlVal { return al_eq(k, al_sym("int")); }),
        al_or(un, [&]() -> AlVal { return al_eq(k, al_sym("num")); })
      );
    } else if (al_is_pair(x) &&
      al_is_sym(al_head(x)) &&
      al_truthy(xar_str_eq2(al_str(al_head(x)), "quote", "quasiquote"))) {
      return xar_num_uses_loop(al_tail(todo), ui, un);
    } else if (al_is_pair(x) && al_is_sym(al_head(x))) {
      return xar_num_uses_loop(
        xar_append_fast(xar_strip_nonlist0(al_tail(x)), al_tail(todo)),
        ui,
        un
      );
    } else if (al_is_pair(x)) {
      return xar_num_uses_loop(xar_append_fast(xar_strip_nonlist0(x), al_tail(todo)), ui, un);
    } else {
      return xar_num_uses_loop(al_tail(todo), ui, un);
    }
  }
}

/// Proper-list prefix of a possibly dotted list.
// local
[[nodiscard]] AlVal xar_strip_nonlist0(auto xs) {
  if (al_is_pair(xs)) {
    return al_cons(al_head(xs), xar_strip_nonlist0(al_tail(xs)));
  } else {
    return nullptr;
  }
}

/// Header name of a definition form, lowercased, or `""`.
// local
[[nodiscard]] std::string xar_np_def_name(auto f) {
  const auto h = al_head(al_tail(f));
  if (al_is_sym(h)) {
    return al_string_downcase(al_str(h));
  } else if (al_is_pair(h) && al_is_sym(al_head(h))) {
    return al_string_downcase(al_str(al_head(h)));
  } else {
    return "";
  }
}

/// True for a `def`/`def-`/`defun`/`defun-local` form with a parameter list.
// local
[[nodiscard]] bool xar_np_def_p(auto f) {
  return (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    (al_truthy(xar_str_eq2(al_str(al_head(f)), "def", "def-")) ||
      al_truthy(xar_str_eq2(al_str(al_head(f)), "defun", "defun-local"))) &&
    al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f))));
}

/// Return kind and per-parameter kinds of a definition, the call-site facts the pass needs.
// local
[[nodiscard]] AlVal xar_np_sig(auto f) {
  const auto params = al_head(al_tail(al_tail(f)));
  const auto rest = al_tail(al_tail(al_tail(f)));
  const auto rk = [&]() -> AlVal {
    if (al_is_pair(rest) &&
      al_is_sym(al_head(rest)) &&
      al_truthy(xar_str_eq2(al_str(al_head(rest)), "->", "|->|")) &&
      al_is_pair(al_tail(rest))) {
      return xar_num_kind_of_type(al_head(al_tail(rest)));
    } else {
      return nullptr;
    }
  }();
  return std::vector<AlVal>{rk, xar_np_param_kinds(params, nullptr)};
}

/// Kinds of a parameter list (stopping at `&rest`, whose collected list is never numeric).
// local
[[nodiscard]] AlVal xar_np_param_kinds(auto params, auto acc) {
  if (!al_is_pair(params)) {
    return al_reverse(acc);
  } else if (al_is_sym(al_head(params)) &&
    al_equal(al_string_downcase(al_str(al_head(params))), "&rest")) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(params)) && al_is_pair(al_tail(al_head(params)))) {
    return xar_np_param_kinds(
      al_tail(params),
      al_cons(xar_num_kind_of_type(al_head(al_tail(al_head(params)))), acc)
    );
  } else {
    return xar_np_param_kinds(al_tail(params), al_cons(nullptr, acc));
  }
}

/// Collect `fn-low -> #(ret-kind param-kinds)` for every definition (top level and in modules).
// local
[[nodiscard]] AlVal xar_np_ftbl(auto forms, auto tbl) {
  if (!al_is_pair(forms)) {
    return tbl;
  } else if (xar_np_def_p(al_head(forms))) {
    return xar_np_ftbl(
      al_tail(forms),
      al_put(tbl, xar_np_def_name(al_head(forms)), xar_np_sig(al_head(forms)))
    );
  } else if (al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    al_equal(al_str(al_head(al_head(forms))), "module")) {
    return xar_np_ftbl(al_tail(forms), xar_np_ftbl(al_tail(al_tail(al_head(forms))), tbl));
  } else {
    return xar_np_ftbl(al_tail(forms), tbl);
  }
}

/// Bind typed parameters to their numeric kinds and shadow untyped ones.
// local
[[nodiscard]] AlVal xar_np_bind_params(auto params, auto env) {
  if (!al_is_pair(params)) {
    return env;
  } else if (al_is_sym(al_head(params))) {
    return xar_np_bind_params(
      al_tail(params),
      al_del(env, al_string_downcase(al_str(al_head(params))))
    );
  } else if (al_is_pair(al_head(params)) &&
    al_is_sym(al_head(al_head(params))) &&
    al_is_pair(al_tail(al_head(params)))) {
    const auto k = xar_num_kind_of_type(al_head(al_tail(al_head(params))));
    const auto nm = al_string_downcase(al_str(al_head(al_head(params))));
    return xar_np_bind_params(
      al_tail(params),
      al_if(al_is_null(k), [&]() { return al_del(env, nm); }, [&]() { return al_put(env, nm, k); })
    );
  } else {
    return xar_np_bind_params(al_tail(params), env);
  }
}

/// Helper symbol for one checked operation (`al-int-add`, `al-num-mul`, ...).
// local
[[nodiscard]] AlVal xar_np_op_sym(std::string kind, std::string op) {
  return al_sym(al_cat("al-", kind, "-", xar_np_op_name(op)));
}

/// Name of an arithmetic operator inside a helper symbol.
// local
[[nodiscard]] std::string xar_np_op_name(std::string op) {
  if (al_equal(op, "+")) {
    return "add";
  } else if (al_equal(op, "-")) {
    return "sub";
  } else {
    return "mul";
  }
}

/// Fold operands left-associatively into nested binary helper calls.
// local
[[nodiscard]] AlVal xar_np_fold(auto hs, auto args) {
  if (al_is_null(al_tail(args))) {
    return al_head(args);
  } else {
    return xar_np_fold(
      hs,
      al_cons(al_list(hs, al_head(args), al_head(al_tail(args))), al_tail(al_tail(args)))
    );
  }
}

/// Wrap a Rust value bound for a `num` slot in `al-num-from` unless it is already a `num`.
// local
[[nodiscard]] AlVal xar_np_num_arg(auto e, auto k, std::string lang) {
  if (al_equal(lang, "rust") && (!(al_eq(k, al_sym("num"))))) {
    return al_list(al_sym("al-num-from"), e);
  } else {
    return e;
  }
}

/// Rewrite a list of expressions, returning `(values exprs kinds)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_np_list(auto xs, auto env, auto ftbl, std::string lang, auto acc_e, auto acc_k) {
  if (!al_is_pair(xs)) {
    return std::make_tuple(al_reverse(acc_e), al_reverse(acc_k));
  } else {
    const auto [e, k] = xar_np_expr(al_head(xs), env, ftbl, lang);
    return xar_np_list(al_tail(xs), env, ftbl, lang, al_cons(e, acc_e), al_cons(k, acc_k));
  }
}

/// Rewrite call arguments for a callee whose parameters have numeric kinds (Rust `num` slots).
// local
[[nodiscard]] AlVal xar_np_call_args(auto es, auto ks, auto pks, std::string lang, auto acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else {
    return xar_np_call_args(
      al_tail(es),
      al_tail(ks),
      al_if(al_is_pair(pks), [&]() { return al_tail(pks); }, [&]() { return nullptr; }),
      lang,
      al_cons(al_if((al_is_pair(pks) && al_eq(al_head(pks), al_sym("num"))), [&]() { return xar_np_num_arg(al_head(es), al_head(ks), lang); }, [&]() { return al_head(es); }), acc)
    );
  }
}

/// Rewrite `let`/`let*`/`par-let` bindings, threading numeric kinds into the body environment.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_np_bindings(auto bs, auto env0, auto env, auto ftbl, std::string lang, bool seq, auto acc) {
  if (!al_is_pair(bs)) {
    return std::make_tuple(al_reverse(acc), env);
  } else {
    const auto b = al_head(bs);
    if (!(al_is_pair(b) && al_is_pair(al_tail(b)))) {
      return xar_np_bindings(al_tail(bs), env0, env, ftbl, lang, seq, al_cons(b, acc));
    } else {
      const auto lhs = al_head(b);
      const auto typed = (al_is_pair(lhs) && al_is_sym(al_head(lhs)) && al_is_pair(al_tail(lhs)));
      const auto nm = [&]() -> AlVal {
        if (al_truthy(typed)) {
          return al_string_downcase(al_str(al_head(lhs)));
        } else if (al_is_sym(lhs)) {
          return al_string_downcase(al_str(lhs));
        } else {
          return "";
        }
      }();
      const auto dk = al_if(al_truthy(typed), [&]() { return xar_num_kind_of_type(al_head(al_tail(lhs))); }, [&]() { return nullptr; });
      const auto [ie, ik] = xar_np_expr(
        al_head(al_tail(b)),
        al_if(seq, [&]() { return env; }, [&]() { return env0; }),
        ftbl,
        lang
      );
      const auto k = al_if(al_truthy(typed), [&]() { return dk; }, [&]() { return ik; });
      const auto ie2 = al_if(al_eq(dk, al_sym("num")), [&]() { return xar_np_num_arg(ie, ik, lang); }, [&]() { return ie; });
      const auto env2 = [&]() -> AlVal {
        if (al_equal(nm, "")) {
          return env;
        } else if (al_is_null(k)) {
          return al_del(env, nm);
        } else {
          return al_put(env, nm, k);
        }
      }();
      return xar_np_bindings(
        al_tail(bs),
        env0,
        env2,
        ftbl,
        lang,
        seq,
        al_cons(al_cons(lhs, al_cons(ie2, al_tail(al_tail(b)))), acc)
      );
    }
  }
}

/// Rewrite one expression, returning `(values expr kind)`: arithmetic touching a `num` operand calls
/// the checked `al-num-*` helpers in every non-JS target, arithmetic touching an `int` operand calls the
/// checked `al-int-*` helpers in the fixed-width targets (Rust, Go, C++20), and Rust `num` slots get
/// explicit conversions. JavaScript and TypeScript need none: BigInt and Number already behave so.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_np_expr(auto e, auto env, auto ftbl, std::string lang) {
  if (al_is_sym(e) && (!al_is_null(e)) && (!(al_eq(e, true)))) {
    return std::make_tuple(e, al_map_get_or(env, al_string_downcase(al_str(e)), nullptr));
  } else if (!al_is_pair(e)) {
    return std::make_tuple(e, nullptr);
  } else if (!al_is_sym(al_head(e))) {
    const auto [es, _ks] = xar_np_list(e, env, ftbl, lang, nullptr, nullptr);
    return std::make_tuple(es, nullptr);
  } else {
    const auto hn = al_string_downcase(al_str(al_head(e)));
    if (al_truthy(xar_str_eq2(hn, "quote", "quasiquote"))) {
      return std::make_tuple(e, nullptr);
    } else if ((al_equal(hn, "+") || al_equal(hn, "-") || al_equal(hn, "*")) &&
      al_is_pair(al_tail(e)) &&
      al_truthy(xar_proper_list_p(e))) {
      const auto [es, ks] = xar_np_list(al_tail(e), env, ftbl, lang, nullptr, nullptr);
      const auto has_num = xar_str_in_list_p(
        "num",
        xar_map_list(
          ks,
          [=](auto k) -> AlVal {
            if (al_is_null(k)) {
              return "";
            } else {
              return al_str(k);
            }
          }
        )
      );
      const auto has_int = xar_str_in_list_p(
        "int",
        xar_map_list(
          ks,
          [=](auto k) -> AlVal {
            if (al_is_null(k)) {
              return "";
            } else {
              return al_str(k);
            }
          }
        )
      );
      const auto fixed = xar_str_eq2(lang, "rust", "go");
      const auto int_ok = al_or(fixed, [&]() -> AlVal { return al_equal(lang, "cpp"); });
      const auto args = al_if((al_equal(hn, "-") && al_is_null(al_tail(es))), [&]() { return al_cons(int64_t{0}, es); }, [&]() { return es; });
      if (al_truthy(has_num)) {
        return std::make_tuple(xar_np_fold(xar_np_op_sym("num", hn), args), al_sym("num"));
      } else if (al_truthy(has_int) && al_truthy(int_ok)) {
        return std::make_tuple(xar_np_fold(xar_np_op_sym("int", hn), args), al_sym("int"));
      } else if (al_truthy(has_int)) {
        return std::make_tuple(al_cons(al_head(e), es), al_sym("int"));
      } else {
        return std::make_tuple(al_cons(al_head(e), es), nullptr);
      }
    } else if (al_equal(lang, "go") &&
      (al_truthy(xar_str_eq2(hn, "<", ">")) || al_truthy(xar_str_eq2(hn, "<=", ">="))) &&
      al_is_pair(al_tail(e)) &&
      al_is_pair(al_tail(al_tail(e))) &&
      al_is_null(al_tail(al_tail(al_tail(e))))) {
      const auto [es, ks] = xar_np_list(al_tail(e), env, ftbl, lang, nullptr, nullptr);
      if (al_eq(al_head(ks), al_sym("num")) || al_eq(al_head(al_tail(ks)), al_sym("num"))) {
        return std::make_tuple(al_cons(al_sym(al_cat("al-num-", [&]() -> AlVal {
          if (al_equal(hn, "<")) {
            return "lt";
          } else if (al_equal(hn, ">")) {
            return "gt";
          } else if (al_equal(hn, "<=")) {
            return "le";
          } else {
            return "ge";
          }
        }())), es), nullptr);
      } else {
        return std::make_tuple(al_cons(al_head(e), es), nullptr);
      }
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
      al_is_pair(al_tail(e)) &&
      al_truthy(xar_proper_list_p(al_head(al_tail(e))))) {
      const auto [bs, env2] = xar_np_bindings(
        al_head(al_tail(e)),
        env,
        env,
        ftbl,
        lang,
        al_equal(hn, "let*"),
        nullptr
      );
      const auto [body, ks] = xar_np_list(al_tail(al_tail(e)), env2, ftbl, lang, nullptr, nullptr);
      return std::make_tuple(al_cons(al_head(e), al_cons(bs, body)), al_if(al_is_null(ks), [&]() { return nullptr; }, [&]() { return xar_list_last(ks); }));
    } else if (al_equal(hn, "lambda") && al_is_pair(al_tail(e))) {
      const auto [body, _ks] = xar_np_list(
        al_tail(al_tail(e)),
        xar_np_bind_params(al_head(al_tail(e)), env),
        ftbl,
        lang,
        nullptr,
        nullptr
      );
      return std::make_tuple(al_cons(al_head(e), al_cons(al_head(al_tail(e)), body)), nullptr);
    } else if (xar_np_def_p(e)) {
      return std::make_tuple(xar_np_def(e, env, ftbl, lang), nullptr);
    } else if (al_equal(hn, "if") && al_is_pair(al_tail(e))) {
      const auto [es, ks] = xar_np_list(al_tail(e), env, ftbl, lang, nullptr, nullptr);
      return std::make_tuple(al_cons(al_head(e), es), [&]() -> AlVal {
        if (al_is_pair(al_tail(ks))) {
          return al_or(
            al_head(al_tail(ks)),
            [&]() -> AlVal {
              return al_if(al_is_pair(al_tail(al_tail(ks))), [&]() { return al_head(al_tail(al_tail(ks))); }, [&]() { return nullptr; });
            }
          );
        } else {
          return nullptr;
        }
      }());
    } else if (al_equal(hn, "progn")) {
      const auto [es, ks] = xar_np_list(al_tail(e), env, ftbl, lang, nullptr, nullptr);
      return std::make_tuple(al_cons(al_head(e), es), al_if(al_is_null(ks), [&]() { return nullptr; }, [&]() { return xar_list_last(ks); }));
    } else if (al_has(ftbl, hn)) {
      const auto [es, ks] = xar_np_list(al_tail(e), env, ftbl, lang, nullptr, nullptr);
      const auto sig = al_get(ftbl, hn);
      return std::make_tuple(al_cons(al_head(e), xar_np_call_args(es, ks, al_at_c<1>(sig), lang, nullptr)), al_at_c<0>(sig));
    } else if (al_truthy(xar_proper_list_p(e))) {
      const auto [es, _ks] = xar_np_list(al_tail(e), env, ftbl, lang, nullptr, nullptr);
      return std::make_tuple(al_cons(al_head(e), es), nullptr);
    } else {
      return std::make_tuple(e, nullptr);
    }
  }
}

/// Rewrite one definition's body under its typed parameters, converting a Rust `num` function's
/// non-`num` tail value with `al-num-from`.
[[nodiscard]] AlVal xar_np_def(auto f, auto env, auto ftbl, std::string lang) {
  const auto params = al_head(al_tail(al_tail(f)));
  const auto rest = al_tail(al_tail(al_tail(f)));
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
  const auto rk = al_if(al_truthy(has_ret), [&]() { return xar_num_kind_of_type(al_head(al_tail(rest))); }, [&]() { return nullptr; });
  const auto pre = al_if(al_truthy(has_ret), [&]() { return al_list(al_head(rest), al_head(al_tail(rest))); }, [&]() { return nullptr; });
  const auto tail = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; });
  const auto env2 = xar_np_bind_params(params, env);
  const auto [es, ks] = xar_np_list(tail, env2, ftbl, lang, nullptr, nullptr);
  const auto es2 = [&]() -> AlVal {
    if (al_eq(rk, al_sym("num")) &&
      al_equal(lang, "rust") &&
      al_is_pair(es) &&
      (!(al_eq(xar_list_last(ks), al_sym("num"))))) {
      return xar_append_fast(
        xar_np_butlast(es, nullptr),
        al_list(al_list(al_sym("al-num-from"), xar_list_last(es)))
      );
    } else {
      return es;
    }
  }();
  return al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(params, xar_append_fast(pre, es2))));
}

/// All elements of a proper list except its last.
// local
[[nodiscard]] AlVal xar_np_butlast(auto xs, auto acc) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return al_reverse(acc);
  } else {
    return xar_np_butlast(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Rewrite the definitions of one scope: top-level and module definitions, impl members and trait
/// default bodies.
// local
[[nodiscard]] AlVal xar_np_forms(auto forms, auto ftbl, std::string lang) {
  return xar_map_list(
    forms,
    [=](auto f) -> AlVal {
      if (xar_np_def_p(f)) {
        return xar_np_def(f, AlMap{}, ftbl, lang);
      } else if (al_is_pair(f) &&
        al_is_sym(al_head(f)) &&
        al_truthy(xar_str_eq2(al_str(al_head(f)), "impl", "trait")) &&
        al_is_pair(al_tail(f)) &&
        al_truthy(xar_proper_list_p(al_tail(al_tail(f))))) {
        return al_cons(al_head(f), al_cons(al_head(al_tail(f)), xar_map_list(
          al_tail(al_tail(f)),
          [=](auto d) -> AlVal {
            if (xar_np_def_p(d)) {
              return xar_np_def(d, AlMap{}, ftbl, lang);
            } else {
              return d;
            }
          }
        )));
      } else if (al_is_pair(f) &&
        al_is_sym(al_head(f)) &&
        al_equal(al_str(al_head(f)), "module") &&
        al_is_pair(al_tail(f)) &&
        al_truthy(xar_proper_list_p(al_tail(al_tail(f))))) {
        return al_cons(al_head(f), al_cons(al_head(al_tail(f)), xar_np_forms(al_tail(al_tail(f)), ftbl, lang)));
      } else {
        return f;
      }
    }
  );
}

/// Wave-T11 numeric pass: route arithmetic on `int` / `num` values through checked helpers so no
/// target silently wraps or mixes an exact integer with an f64 (only when the program uses them).
[[nodiscard]] AlVal xar_t11_num_pass(auto forms, std::string lang) {
  if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
    return forms;
  } else {
    const auto [ui, un] = xar_num_type_uses(forms);
    if (!(al_truthy(ui) || al_truthy(un))) {
      return forms;
    } else {
      return xar_np_forms(forms, xar_np_ftbl(forms, AlMap{}), lang);
    }
  }
}

/// Stable reorder moving dispatch entries whose head label (read by `label-of`) is `num`/`number`
/// after all others, so the any-number impl never shadows an `int`, `i64` or `f64` impl.
[[nodiscard]] AlVal xar_num_impls_last(auto xs, auto label_of) {
  return xar_append_fast(
    xar_filter(
      xs,
      [=](auto x) -> AlVal {
        return (!(al_truthy(xar_str_eq2(label_of(x), "num", "number"))));
      }
    ),
    xar_filter(
      xs,
      [=](auto x) -> AlVal {
        return xar_str_eq2(label_of(x), "num", "number");
      }
    )
  );
}

/// Prepare a program for one target: desugar default methods, route `int`/`num` arithmetic through
/// checked helpers, and return `(values forms info)`, where `info` maps `norms` (user names), `ui` /
/// `un` (whether `int` / `num` types appear) and `helpers` (checked helpers called) read off the AST.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t11_prepare(auto forms, std::string lang) {
  const auto norms = xar_user_norms(forms);
  const auto pre = xar_t18b_prepare_pre(forms, lang);
  const auto [ui, un] = xar_num_type_uses(pre);
  const auto out = xar_t21_prepare_vecops(
    xar_t15_prepare(
      xar_t18b_prepare_dyn(xar_t11_num_pass(xar_t11_desugar(pre, lang), lang), lang),
      lang
    ),
    lang
  );
  return std::make_tuple(out, al_put(al_put(al_put(al_put(AlMap{}, "norms", norms), "ui", ui), "un", un), "helpers", xar_t11_helper_uses(out, AlMap{})));
}

/// Set of checked-helper stems (`int_add`, `num_from`, ...) called anywhere in the prepared forms,
/// read from call heads only, so a string or comment naming a helper never emits it.
// local
[[nodiscard]] AlVal xar_t11_helper_uses(auto todo, auto acc) {
  if (!al_is_pair(todo)) {
    return acc;
  } else if (!al_is_pair(al_head(todo))) {
    return xar_t11_helper_uses(al_tail(todo), acc);
  } else {
    const auto x = al_head(todo);
    const auto hd = al_head(x);
    const auto acc2 = al_if((al_is_sym(hd) && (!al_is_null(xar_t11_helper_op(al_str(hd))))), [&]() { return al_put(acc, xar_t11_helper_stem(al_str(hd)), true); }, [&]() { return acc; });
    if (al_is_sym(hd) && al_truthy(xar_str_eq2(al_str(hd), "quote", "quasiquote"))) {
      return xar_t11_helper_uses(al_tail(todo), acc2);
    } else {
      return xar_t11_helper_uses(xar_append_fast(xar_strip_nonlist0(x), al_tail(todo)), acc2);
    }
  }
}

/// Helper stem of a checked helper symbol (`al-int-add` -> `int_add`).
// local
[[nodiscard]] std::string xar_t11_helper_stem(std::string nm) {
  const auto rest = al_sub(nm, int64_t{3}, al_len(nm));
  const auto d = al_string_find(rest, "-", int64_t{0});
  return al_cat(al_sub(rest, int64_t{0}, d), "_", al_sub(rest, al_fx_add(d, int64_t{1}), al_len(rest)));
}

/// Record the user-name set, the AST facts and the collision-free numeric type names of one target.
[[nodiscard]] AlVal xar_t11_stbl(auto stbl, auto info, std::string lang) {
  const auto norms = al_get(info, "norms");
  const auto s0 = al_put(al_put(al_put(al_put(al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return stbl; }), "__user_norms", norms), "__t11_uses_int", al_get(info, "ui")), "__t11_uses_num", al_get(info, "un")), "__t11_helpers", al_get(info, "helpers"));
  const auto int_base = (al_equal(lang, "rust") ? "AlienInt" : "AlInt");
  return al_put(al_put(s0, "__t11_int_name", xar_fresh_name(int_base, norms)), "__t11_num_name", xar_fresh_name("AlienNum", norms));
}

/// Collision-free spelling of a synthesized top-level name in the target (`OrdDefaults`, `Ord_i64`).
[[nodiscard]] std::string xar_t11_fresh(std::string base, auto stbl) {
  return xar_fresh_name(
    base,
    al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__user_norms"); })
  );
}

/// Rendered name of the exact-integer type alias in Rust, Go and C++20.
[[nodiscard]] std::string xar_t11_int_name(auto stbl, std::string lang) {
  return al_narrow<std::string>(al_map_get_or(al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return stbl; }), "__t11_int_name", (al_equal(lang, "rust") ? "AlienInt" : "AlInt")));
}

/// Rendered name of the Rust any-number type.
[[nodiscard]] std::string xar_t11_num_name(auto stbl) {
  return al_narrow<std::string>(al_map_get_or(al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return stbl; }), "__t11_num_name", "AlienNum"));
}

/// Exact-numeric preamble of one target: the `int`/`num` type aliases the program's types use and the
/// checked helpers the prepared AST calls, each stating the target's limit so no answer is silently wrong.
[[nodiscard]] std::string xar_t11_num_prelude(std::string lang, auto stbl) {
  const auto used = al_map_get_or(al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return stbl; }), "__t11_helpers", AlMap{});
  const auto any_num = (al_has(used, "num_add") ||
    al_has(used, "num_sub") ||
    al_has(used, "num_mul") ||
    al_has(used, "num_from") ||
    al_has(used, "num_lt") ||
    al_has(used, "num_gt") ||
    al_has(used, "num_le") ||
    al_has(used, "num_ge"));
  const auto any_int = (al_has(used, "int_add") || al_has(used, "int_sub") || al_has(used, "int_mul"));
  const auto ui = al_or(
    any_int,
    [&]() -> AlVal {
      return al_or(
        any_num,
        [&]() -> AlVal {
          return al_and((!al_is_null(stbl)), [&]() -> AlVal { return al_get(stbl, "__t11_uses_int"); });
        }
      );
    }
  );
  const auto un = al_or(
    any_num,
    [&]() -> AlVal {
      return al_and((!al_is_null(stbl)), [&]() -> AlVal { return al_get(stbl, "__t11_uses_num"); });
    }
  );
  if (al_equal(lang, "rust")) {
    return xar_t11_rust_prelude(stbl, ui, un, any_int, any_num);
  } else if (al_equal(lang, "cpp")) {
    return xar_t11_cpp_prelude(stbl, ui, any_int, any_num);
  } else if (al_equal(lang, "go")) {
    return xar_t11_go_prelude(stbl, ui, any_int, any_num, used);
  } else if (al_equal(lang, "py")) {
    if (al_truthy(any_num)) {
      return xar_t11_py_num_helpers();
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/// Rust `int`/`num` aliases and checked helpers: `int` is `i128`, `num` an enum of exact integer or f64.
// local
[[nodiscard]] std::string xar_t11_rust_prelude(auto stbl, auto ui, auto un, auto any_int, auto any_num) {
  const auto iname = xar_t11_int_name(stbl, "rust");
  const auto nname = xar_t11_num_name(stbl);
  return al_cat(al_if((al_truthy(ui) || al_truthy(un)), [&]() { return al_cat("// Alien `int` is an exact integer; this Rust view spells it i128 (", iname, "): int arithmetic is checked and\n", "// panics past the i128 range, and an integer literal outside it is a compile error.\n", "pub type ", iname, " = i128;\n"); }, [&]() { return ""; }), al_if((al_truthy(any_int) || al_truthy(any_num) || al_truthy(un)), [&]() { return al_cat(xar_t11_rust_int_fn("add", "checked_add", iname), xar_t11_rust_int_fn("sub", "checked_sub", iname), xar_t11_rust_int_fn("mul", "checked_mul", iname)); }, [&]() { return ""; }), al_if(al_truthy(un), [&]() { return al_cat("// Alien `num` is any number: an exact integer or an f64; mixing the two in arithmetic or a comparison panics,\n", "// as Alien raises a type error.\n", "#[derive(Debug, Clone, Copy, PartialEq)]\n", "pub enum ", nname, " {\n    Int(", iname, "),\n    F64(f64),\n}\n", xar_t11_rust_from(nname, "i32", al_cat("Int(x as ", iname, ")")), xar_t11_rust_from(nname, "i64", al_cat("Int(x as ", iname, ")")), xar_t11_rust_from(nname, "i128", "Int(x)"), xar_t11_rust_from(nname, "f64", "F64(x)"), "impl PartialOrd for ", nname, " {\n", "    fn partial_cmp(&self, o: &Self) -> Option<std::cmp::Ordering> {\n", "        match (self, o) {\n", "            (", nname, "::Int(a), ", nname, "::Int(b)) => a.partial_cmp(b),\n", "            (", nname, "::F64(a), ", nname, "::F64(b)) => a.partial_cmp(b),\n", "            _ => panic!(\"Alien num comparison: cannot mix int and f64\"),\n", "        }\n    }\n}\n", "impl std::fmt::Display for ", nname, " {\n", "    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {\n", "        match self {\n            ", nname, "::Int(v) => write!(f, \"{}\", v),\n            ", nname, "::F64(v) => write!(f, \"{:?}\", v),\n        }\n    }\n}\n", "pub fn al_num_from<T: Into<", nname, ">>(x: T) -> ", nname, " {\n    x.into()\n}\n", "pub fn al_num_arith(a: ", nname, ", b: ", nname, ", op: char) -> ", nname, " {\n", "    match (a, b) {\n", "        (", nname, "::Int(x), ", nname, "::Int(y)) => ", nname, "::Int(match op { '+' => al_int_add(x, y), '-' => al_int_sub(x, y), _ => al_int_mul(x, y) }),\n", "        (", nname, "::F64(x), ", nname, "::F64(y)) => ", nname, "::F64(match op { '+' => x + y, '-' => x - y, _ => x * y }),\n", "        _ => panic!(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\"),\n", "    }\n}\n", xar_t11_rust_num_fn("add", "+", "Add", nname), xar_t11_rust_num_fn("sub", "-", "Sub", nname), xar_t11_rust_num_fn("mul", "*", "Mul", nname)); }, [&]() { return ""; }), ((al_truthy(ui) || al_truthy(un)) ? "\n" : ""));
}

/// One checked Rust `int` helper.
// local
[[nodiscard]] std::string xar_t11_rust_int_fn(std::string op, std::string chk, std::string iname) {
  return al_cat("pub fn al_int_", op, "(a: impl Into<", iname, ">, b: impl Into<", iname, ">) -> ", iname, " {\n", "    a.into().", chk, "(b.into()).expect(\"Alien int overflow: exceeds the Rust view's i128 range\")\n}\n");
}

/// One `From` conversion into the Rust `num` enum.
// local
[[nodiscard]] std::string xar_t11_rust_from(std::string nname, std::string src, std::string a) {
  return al_cat("impl From<", src, "> for ", nname, " {\n    fn from(x: ", src, ") -> Self {\n        ", nname, "::", a, "\n    }\n}\n");
}

/// One Rust `num` helper plus its operator impl.
// local
[[nodiscard]] std::string xar_t11_rust_num_fn(std::string op, std::string sym_op, std::string tr, std::string nname) {
  return al_cat("pub fn al_num_", op, "(a: impl Into<", nname, ">, b: impl Into<", nname, ">) -> ", nname, " {\n", "    al_num_arith(a.into(), b.into(), '", sym_op, "')\n}\n", "impl std::ops::", tr, " for ", nname, " {\n    type Output = ", nname, ";\n", "    fn ", op, "(self, o: ", nname, ") -> ", nname, " {\n        al_num_arith(self, o, '", sym_op, "')\n    }\n}\n");
}

/// C++20 `int` alias and checked helpers: `int` is a 64-bit `AlInt`, `num` an `AlVal`.
// local
[[nodiscard]] std::string xar_t11_cpp_prelude(auto stbl, auto ui, auto any_int, auto any_num) {
  const auto iname = xar_t11_int_name(stbl, "cpp");
  return al_cat(al_if(al_truthy(ui), [&]() { return al_cat("// Alien `int` is an exact integer; this C++20 view spells it as 64-bit ", iname, ": int arithmetic is checked and\n", "// throws std::overflow_error past the int64_t range, as does evaluating an integer literal beyond it.\n", "using ", iname, " = int64_t;\n"); }, [&]() { return ""; }), al_if((al_truthy(any_int) || al_truthy(any_num)), [&]() { return al_cat(xar_t11_cpp_int_fn("add", iname), xar_t11_cpp_int_fn("sub", iname), xar_t11_cpp_int_fn("mul", iname)); }, [&]() { return ""; }), al_if(al_truthy(any_num), [&]() { return al_cat("// Alien `num` (any number) is an AlVal holding an int64_t or a double; mixing the two in arithmetic\n", "// throws std::domain_error, as Alien raises a type error.\n", "[[nodiscard]] inline AlVal al_num_arith(const AlVal& a, const AlVal& b, char op) {\n", "  if (a.is_int() && b.is_int()) return AlVal(op == '+' ? al_int_add(a.iv, b.iv) : op == '-' ? al_int_sub(a.iv, b.iv) : al_int_mul(a.iv, b.iv));\n", "  if (a.is_f64() && b.is_f64()) return AlVal(op == '+' ? a.fv + b.fv : op == '-' ? a.fv - b.fv : a.fv * b.fv);\n", "  throw std::domain_error(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\");\n", "}\n", "[[nodiscard]] inline AlVal al_num_add(const AlVal& a, const AlVal& b) { return al_num_arith(a, b, '+'); }\n", "[[nodiscard]] inline AlVal al_num_sub(const AlVal& a, const AlVal& b) { return al_num_arith(a, b, '-'); }\n", "[[nodiscard]] inline AlVal al_num_mul(const AlVal& a, const AlVal& b) { return al_num_arith(a, b, '*'); }\n"); }, [&]() { return ""; }), (al_truthy(ui) ? "\n" : ""));
}

/// One checked C++20 `int` helper.
// local
[[nodiscard]] std::string xar_t11_cpp_int_fn(std::string op, std::string iname) {
  return al_cat("[[nodiscard]] inline ", iname, " al_int_", op, "(", iname, " a, ", iname, " b) {\n", "  ", iname, " r;\n", "  if (__builtin_", op, "_overflow(a, b, &r)) throw std::overflow_error(\"Alien int overflow: exceeds the C++20 view's 64-bit range\");\n", "  return r;\n}\n");
}

/// Go `int` alias and checked helpers: `int` is a 64-bit `AlInt`, `num` an `any`.
// local
[[nodiscard]] std::string xar_t11_go_prelude(auto stbl, auto ui, auto any_int, auto any_num, auto used) {
  const auto iname = xar_t11_int_name(stbl, "go");
  return al_cat(al_if(al_truthy(ui), [&]() { return al_cat("// Alien `int` is an exact integer; this Go view spells it as 64-bit ", iname, ": int arithmetic is checked and\n", "// panics past the int64 range, and an integer literal beyond it is a compile error.\n", "type ", iname, " = int64\n\n"); }, [&]() { return ""; }), al_if((al_truthy(any_int) || al_truthy(any_num)), [&]() { return al_cat("func alIntAdd(a, b ", iname, ") ", iname, " {\n\tr := a + b\n\tif (b > 0 && r < a) || (b < 0 && r > a) {\n\t\tpanic(\"Alien int overflow: exceeds the Go view's 64-bit range\")\n\t}\n\treturn r\n}\n\n", "func alIntSub(a, b ", iname, ") ", iname, " {\n\tr := a - b\n\tif (b < 0 && r < a) || (b > 0 && r > a) {\n\t\tpanic(\"Alien int overflow: exceeds the Go view's 64-bit range\")\n\t}\n\treturn r\n}\n\n", "func alIntMul(a, b ", iname, ") ", iname, " {\n\tif a == 0 || b == 0 {\n\t\treturn 0\n\t}\n\tr := a * b\n", "\tif r/b != a || (a == -1 && b == -1<<63) || (b == -1 && a == -1<<63) {\n\t\tpanic(\"Alien int overflow: exceeds the Go view's 64-bit range\")\n\t}\n\treturn r\n}\n\n"); }, [&]() { return ""; }), al_if(al_truthy(any_num), [&]() { return al_cat("// Alien `num` (any number) is an any holding an int64 or a float64; mixing the two panics, as Alien raises a type error.\n", "func alNumInt(x any) (", iname, ", bool) {\n\tswitch v := x.(type) {\n\tcase int64:\n\t\treturn v, true\n\tcase int:\n\t\treturn ", iname, "(v), true\n\t}\n\treturn 0, false\n}\n\n", "func alNumArith(a, b any, op byte) any {\n\tai, aok := alNumInt(a)\n\tbi, bok := alNumInt(b)\n\tif aok && bok {\n\t\tswitch op {\n\t\tcase '+':\n\t\t\treturn alIntAdd(ai, bi)\n\t\tcase '-':\n\t\t\treturn alIntSub(ai, bi)\n\t\t}\n\t\treturn alIntMul(ai, bi)\n\t}\n", "\taf, afok := a.(float64)\n\tbf, bfok := b.(float64)\n\tif afok && bfok {\n\t\tswitch op {\n\t\tcase '+':\n\t\t\treturn af + bf\n\t\tcase '-':\n\t\t\treturn af - bf\n\t\t}\n\t\treturn af * bf\n\t}\n", "\tpanic(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\")\n}\n\n", "func alNumAdd(a, b any) any { return alNumArith(a, b, '+') }\n\n", "func alNumSub(a, b any) any { return alNumArith(a, b, '-') }\n\n", "func alNumMul(a, b any) any { return alNumArith(a, b, '*') }\n\n"); }, [&]() { return ""; }), [&]() -> AlVal {
    if (al_has(used, "num_lt") ||
      al_has(used, "num_gt") ||
      al_has(used, "num_le") ||
      al_has(used, "num_ge")) {
      return al_cat("func alNumCmp(a, b any) int {\n\tai, aok := alNumInt(a)\n\tbi, bok := alNumInt(b)\n\tif aok && bok {\n\t\tif ai < bi {\n\t\t\treturn -1\n\t\t} else if ai > bi {\n\t\t\treturn 1\n\t\t}\n\t\treturn 0\n\t}\n", "\taf, afok := a.(float64)\n\tbf, bfok := b.(float64)\n\tif afok && bfok {\n\t\tif af < bf {\n\t\t\treturn -1\n\t\t} else if af > bf {\n\t\t\treturn 1\n\t\t}\n\t\treturn 0\n\t}\n", "\tpanic(\"Alien num comparison: cannot mix int and f64\")\n}\n\n", "func alNumLt(a, b any) bool { return alNumCmp(a, b) < 0 }\n\n", "func alNumGt(a, b any) bool { return alNumCmp(a, b) > 0 }\n\n", "func alNumLe(a, b any) bool { return alNumCmp(a, b) <= 0 }\n\n", "func alNumGe(a, b any) bool { return alNumCmp(a, b) >= 0 }\n\n");
    } else {
      return "";
    }
  }());
}

/// Python checked `num` helpers: mixing an int with a float raises TypeError, as Alien does.
// local
[[nodiscard]] std::string xar_t11_py_num_helpers() {
  return al_cat("def _al_num_chk(a, b):  # Alien `num`: an exact int or a float; mixing the two is a type error as in Alien\n", "    if isinstance(a, bool) or isinstance(b, bool) or (type(a) is float) != (type(b) is float):\n", "        raise TypeError(\"Alien num arithmetic: cannot mix int and f64\")\n", "def al_num_add(a, b): _al_num_chk(a, b); return a + b\n", "def al_num_sub(a, b): _al_num_chk(a, b); return a - b\n", "def al_num_mul(a, b): _al_num_chk(a, b); return a * b\n");
}

/// Erlang checked `num` helpers appended after the module's functions when the prepared AST calls them.
[[nodiscard]] std::string xar_t11_erl_num_helpers(auto info) {
  if (!(al_truthy([&]() -> AlVal {
    const auto h = al_get(info, "helpers");
    return (al_has(h, "num_add") || al_has(h, "num_sub") || al_has(h, "num_mul"));
  }()))) {
    return "";
  } else {
    return al_cat("%% Alien `num`: an exact integer or a float; mixing the two is a type error as in Alien\n", "al_num_add(A, B) when is_integer(A), is_integer(B); is_float(A), is_float(B) -> A + B;\n", "al_num_add(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}}).\n\n", "al_num_sub(A, B) when is_integer(A), is_integer(B); is_float(A), is_float(B) -> A - B;\n", "al_num_sub(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}}).\n\n", "al_num_mul(A, B) when is_integer(A), is_integer(B); is_float(A), is_float(B) -> A * B;\n", "al_num_mul(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}}).\n\n");
  }
}

/// Parameter list, return marker and return type of a definition, the pieces a generated forwarder or
/// interface method reuses verbatim.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_def_sig_parts(auto d) {
  const auto params = xar_strip_rest_marker(al_head(al_tail(al_tail(d))), nullptr);
  const auto rest = al_tail(al_tail(al_tail(d)));
  const auto [has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, _body] = xar_split_defun_parts_ev(rest, nullptr);
  return std::make_tuple(params, has_ret, raw_ret);
}

/// Recognize a `!`-prefixed symbol in a type-argument position (a static capability `!io`, a declared
/// `!e` effect variable, or a `!Type` uniqueness sigil), which is the only shape an effect argument takes.
[[nodiscard]] bool xar_bang_sym_p(auto x) {
  return (al_is_sym(x) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_str(x);
      return ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33}));
    }()));
}

/// Lowercased name of a `!`-prefixed symbol with the sigil removed (`!fs-ro` -> `fs-ro`).
[[nodiscard]] std::string xar_bang_sym_name(auto x) {
  const auto s = al_str(x);
  return al_string_downcase(al_sub(s, int64_t{1}, al_len(s)));
}

/// Recognize a static capability argument (`!io`, `!fs-ro`, ...) applied to an effect-parameterized type.
[[nodiscard]] bool xar_cap_type_arg_p(auto x) {
  return (xar_bang_sym_p(x) && al_truthy(xar_cap_name_valid_p(xar_bang_sym_name(x))));
}

/// Recognize an effect argument filling a slot the applied header does not resolve: when the type constructor is
/// imported or otherwise unknown, a `!`-symbol naming one of the enclosing function's declared effect variables is
/// an effect argument, never a value type (a `!Node` uniqueness sigil names no effect variable and stays a value).
[[nodiscard]] bool xar_evset_eff_arg_p(auto a, auto tp, auto evset) {
  return (al_equal(tp, "") &&
    (!al_is_null(evset)) &&
    xar_bang_sym_p(a) &&
    al_has(evset, al_string_downcase(al_str(a))));
}

/// Recognize built-in Alien type constructors whose arguments must never be stripped as user effect arguments.
[[nodiscard]] bool xar_builtin_type_ctor_p(std::string hn) {
  return (al_equal(hn, "?") ||
    al_equal(hn, "or") ||
    al_equal(hn, "tuple") ||
    al_equal(hn, "values") ||
    al_equal(hn, "future") ||
    al_equal(hn, "pid") ||
    al_equal(hn, "list") ||
    al_equal(hn, "vec") ||
    al_equal(hn, "pvec") ||
    al_equal(hn, "map") ||
    al_equal(hn, "pair") ||
    al_equal(hn, "fn") ||
    al_equal(hn, "function") ||
    al_equal(hn, "struct") ||
    xar_prim_vec_head_p(hn));
}

/// Recognize one erased effect argument of a type application: a capability (`!io`), a capability set
/// (`(!io !fs)`), the pure spec `()` (on declared effect slots or unresolved constructors), any `!`-symbol
/// filling a declared `!e` slot of the applied header, or a declared effect variable applied to an unresolved constructor.
[[nodiscard]] bool xar_eff_type_arg_p(auto a, auto tp, auto evset) {
  const auto tp_eff = al_and(al_is_str(tp), [&]() -> AlVal { return xar_eff_var_str_p(tp); });
  if (xar_bang_sym_p(a)) {
    return (xar_cap_type_arg_p(a) || al_truthy(tp_eff) || xar_evset_eff_arg_p(a, tp, evset));
  } else if (al_is_null(a)) {
    return (al_truthy(tp_eff) || al_equal(tp, ""));
  } else if (al_is_pair(a) &&
    al_truthy(xar_proper_list_p(a)) &&
    al_truthy(xar_all_p(a, xar_eff_sym_valid_p))) {
    return true;
  } else {
    return false;
  }
}

/// Walk a type application's arguments against the applied declaration's header parameters in
/// lockstep, dropping every argument that fills an `!e` effect slot (or names a capability directly).
[[nodiscard]] AlVal xar_strip_eff_args_loop(auto args, auto tps, auto evset, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    const auto tp = al_if(al_is_pair(tps), [&]() { return al_head(tps); }, [&]() { return ""; });
    const auto rem_tps = al_if(al_is_pair(tps), [&]() { return al_tail(tps); }, [&]() { return nullptr; });
    if (xar_eff_type_arg_p(a, tp, evset)) {
      return xar_strip_eff_args_loop(al_tail(args), rem_tps, evset, acc);
    } else {
      return xar_strip_eff_args_loop(al_tail(args), rem_tps, evset, al_cons(a, acc));
    }
  }
}

/// Cheap guard: could any argument be an effect spec at all (so the applied header is resolved only
/// for the rare effect-parameterized application)?
[[nodiscard]] bool xar_any_eff_shaped_arg_p(auto args) {
  if (!al_is_pair(args)) {
    return false;
  } else if (al_is_null(al_head(args)) ||
    xar_bang_sym_p(al_head(args)) ||
    (al_is_pair(al_head(args)) &&
      al_truthy(xar_proper_list_p(al_head(args))) &&
      al_truthy(xar_all_p(al_head(args), xar_eff_sym_valid_p)))) {
    return true;
  } else {
    return xar_any_eff_shaped_arg_p(al_tail(args));
  }
}

/// Erase effect arguments from `(Router !io)` / `(Route str i64 !io)` / `(Router ())` so every target's
/// type parameter list carries value types only; built-in constructors, uniqueness sigils (`!vec`, `!Node`),
/// and the `compact` view are untouched.
[[nodiscard]] AlVal xar_strip_eff_type_args(auto args, auto hn, auto stbl, auto mod_ctx) {
  if (xar_builtin_type_ctor_p(al_narrow<std::string>(hn)) || (!xar_any_eff_shaped_arg_p(args))) {
    return args;
  } else {
    return xar_strip_eff_args_loop(
      args,
      xar_resolve_type_tparams(hn, stbl, mod_ctx),
      xar_cur_evset(stbl),
      nullptr
    );
  }
}

/// Literal natural-number length of a length-indexed vector annotation, or -1 when the argument is
/// missing, is not an integer literal, is negative, or exceeds i64 (`(vec T n)` with a symbolic `n`
/// stays unindexed).
[[nodiscard]] int64_t xar_vec_len_lit(auto x) {
  if (al_is_int(x) &&
    (!al_is_f64(x)) &&
    (x >= int64_t{0}) &&
    (x <= int64_t{9223372036854775807LL})) {
    return al_narrow<int64_t>(x);
  } else {
    return int64_t{-1};
  }
}

/// Declared length of `(vec T N)` / `(pvec T N)`, or -1 for a plain one-argument vector annotation.
[[nodiscard]] int64_t xar_vec_tail_len(auto args) {
  if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args)))) {
    return xar_vec_len_lit(al_head(al_tail(args)));
  } else {
    return int64_t{-1};
  }
}

/// Declared length of a primitive `(f64-vec N)`-style annotation, or -1 when it carries no literal length.
[[nodiscard]] int64_t xar_prim_vec_len(auto args) {
  if (al_is_pair(args) && al_is_null(al_tail(args))) {
    return xar_vec_len_lit(al_head(args));
  } else {
    return int64_t{-1};
  }
}

/// Recognize the five length-indexable primitive vector heads (`f64-vec`, `i64-vec`, `f32-vec`, `i32-vec`, `u8-vec`).
[[nodiscard]] bool xar_prim_vec_head_p(std::string nm) {
  return (al_equal(nm, "f64-vec") ||
    al_equal(nm, "i64-vec") ||
    al_equal(nm, "f32-vec") ||
    al_equal(nm, "i32-vec") ||
    al_equal(nm, "u8-vec"));
}

/// `/* len=N */` provenance comment appended to targets whose type system cannot carry the length itself.
[[nodiscard]] std::string xar_len_cmt(int64_t n) {
  return al_cat(" /* len=", al_str(n), " */");
}

/// Element type of a primitive length-indexed vector in Python, JS/TS, or Rust (Rust uses it to build `[T; N]`).
[[nodiscard]] std::string xar_prim_vec_elem(std::string nm, std::string lang) {
  if (al_equal(nm, "f64-vec")) {
    return xar_lang_case(lang, "float", "number", "f64");
  } else if (al_equal(nm, "f32-vec")) {
    return xar_lang_case(lang, "float", "number", "f32");
  } else if (al_equal(nm, "i64-vec")) {
    return xar_lang_case(lang, "int", "bigint", "i64");
  } else if (al_equal(nm, "i32-vec")) {
    return xar_lang_case(lang, "int", "number", "i32");
  } else {
    return xar_lang_case(lang, "int", "number", "u8");
  }
}

/// Go element type of a primitive length-indexed vector, used to build `[]T /* len=N */`.
[[nodiscard]] std::string xar_go_prim_vec_elem(std::string nm) {
  if (al_equal(nm, "f64-vec")) {
    return "float64";
  } else if (al_equal(nm, "f32-vec")) {
    return "float32";
  } else if (al_equal(nm, "i64-vec")) {
    return "int64";
  } else if (al_equal(nm, "i32-vec")) {
    return "int32";
  } else {
    return "uint8";
  }
}

/// C++20 element type of a primitive length-indexed vector, used to build `std::vector<T> /* len=N */`.
[[nodiscard]] std::string xar_cpp_prim_vec_elem(std::string nm) {
  if (al_equal(nm, "f64-vec")) {
    return "double";
  } else if (al_equal(nm, "f32-vec")) {
    return "float";
  } else if (al_equal(nm, "i64-vec")) {
    return "int64_t";
  } else if (al_equal(nm, "i32-vec")) {
    return "int32_t";
  } else {
    return "uint8_t";
  }
}

/// Erlang element type of a primitive length-indexed vector: Erlang lists carry no length, so
/// `(f64-vec N)` is the same `list(float())` its unindexed spelling renders as.
[[nodiscard]] std::string xar_erl_prim_vec_elem(std::string nm) {
  if (al_equal(nm, "f64-vec") || al_equal(nm, "f32-vec")) {
    return "float()";
  } else {
    return "integer()";
  }
}

/// Convert a declaration's generic type parameters (excluding `!`-prefixed effect variables) into collision-free target identifiers and a scoped lookup map.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_disambig_tparams(auto tps, auto kw, auto is_go) {
  const auto [vtps, _evs] = xar_partition_tparams(tps);
  if (al_is_null(vtps)) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    return xar_disambig_tparams_loop(vtps, kw, is_go, AlMap{}, nullptr, AlMap{});
  }
}

/// Recognize Alien's built-in primitive and container type names (ignoring any leading `!` uniqueness
/// sigil).
[[nodiscard]] AlVal xar_known_prim_type_p(auto nm0) {
  const auto [_ub, nm] = xar_strip_bang(nm0);
  return (al_equal(nm, "i64") ||
    al_equal(nm, "int") ||
    al_equal(nm, "fixnum") ||
    al_equal(nm, "num") ||
    al_equal(nm, "number") ||
    al_equal(nm, "f64") ||
    al_equal(nm, "float") ||
    al_equal(nm, "bool") ||
    al_equal(nm, "boolean") ||
    al_equal(nm, "str") ||
    al_equal(nm, "string") ||
    al_equal(nm, "sym") ||
    al_equal(nm, "symbol") ||
    al_equal(nm, "slice") ||
    al_equal(nm, "f64-vec") ||
    al_equal(nm, "i64-vec") ||
    al_equal(nm, "f32-vec") ||
    al_equal(nm, "i32-vec") ||
    al_equal(nm, "u8-vec") ||
    al_equal(nm, "vec") ||
    al_equal(nm, "vector") ||
    al_equal(nm, "pvec") ||
    al_equal(nm, "map") ||
    al_equal(nm, "pid") ||
    al_equal(nm, "any") ||
    al_equal(nm, "val") ||
    al_equal(nm, "list") ||
    al_equal(nm, "pair") ||
    al_equal(nm, "tuple") ||
    al_equal(nm, "future") ||
    al_equal(nm, "fn") ||
    al_equal(nm, "function") ||
    al_equal(nm, "values") ||
    al_equal(nm, "struct"));
}

/// Check whether a lowercased symbol was declared as a generic type parameter anywhere in the file.
[[nodiscard]] AlVal xar_all_tparams_has_p(auto nm, auto stbl) {
  return al_and(
    (!al_is_null(stbl)),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto atp = al_get(stbl, "__all_tparams");
        return ((!al_is_null(atp)) && al_has(atp, nm));
      }();
    }
  );
}

/// Look up the declared type-parameter list for a generic type across qualified, module-local,
/// imported, and top-level scopes.
[[nodiscard]] AlVal xar_resolve_type_tparams(auto hn, auto stbl, auto mod_ctx) {
  if (al_is_null(stbl)) {
    return nullptr;
  } else {
    const auto sl = xar_last_slash_loop(hn, int64_t{0}, al_len(hn), int64_t{-1});
    if ((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < al_len(hn))) {
      const auto pfx = al_sub(hn, int64_t{0}, sl);
      const auto mem = al_sub(hn, al_fx_add(sl, int64_t{1}), al_len(hn));
      const auto al = al_if(al_is_null(mod_ctx), [&]() { return nullptr; }, [&]() { return al_get(mod_ctx, al_cat("__al_", pfx)); });
      const auto tm = al_if(al_is_null(al), [&]() { return pfx; }, [&]() { return al; });
      return al_get(stbl, al_cat("__type_tparams_", tm, "/", mem));
    } else {
      const auto hit_cm = [&]() -> AlVal {
        if (al_is_null(mod_ctx)) {
          return nullptr;
        } else {
          const auto cm = al_get(mod_ctx, "__curmod");
          if (al_is_null(cm)) {
            return nullptr;
          } else {
            return al_get(stbl, al_cat("__type_tparams_", cm, "/", hn));
          }
        }
      }();
      if (!al_is_null(hit_cm)) {
        return hit_cm;
      } else {
        const auto uq = al_if(al_is_null(mod_ctx), [&]() { return nullptr; }, [&]() { return al_get(mod_ctx, al_cat("__uq_", hn)); });
        const auto hit_uq = al_if(al_is_null(uq), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__type_tparams_", uq, "/", hn)); });
        if (!al_is_null(hit_uq)) {
          return hit_uq;
        } else {
          return al_get(stbl, al_cat("__type_tparams_", hn));
        }
      }
    }
  }
}

/// Check whether a type name resolves to a known non-generic (0-arity) struct or ADT in the current
/// module context.
[[nodiscard]] AlVal xar_has_zero_type_in_ctx_p(auto nm, auto stbl, auto mod_ctx) {
  if (al_is_null(stbl)) {
    return nullptr;
  } else {
    const auto sl = xar_last_slash_loop(nm, int64_t{0}, al_len(nm), int64_t{-1});
    if ((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < al_len(nm))) {
      const auto pfx = al_sub(nm, int64_t{0}, sl);
      const auto mem = al_sub(nm, al_fx_add(sl, int64_t{1}), al_len(nm));
      const auto al = al_if(al_is_null(mod_ctx), [&]() { return nullptr; }, [&]() { return al_get(mod_ctx, al_cat("__al_", pfx)); });
      const auto tm = al_if(al_is_null(al), [&]() { return pfx; }, [&]() { return al; });
      return (al_has(stbl, al_cat("__type_", tm, "/", mem)) &&
        al_is_null(al_get(stbl, al_cat("__type_tparams_", tm, "/", mem))));
    } else {
      const auto hit_cm = [&]() -> AlVal {
        if (al_is_null(mod_ctx)) {
          return nullptr;
        } else {
          const auto cm = al_get(mod_ctx, "__curmod");
          return ((!al_is_null(cm)) &&
            al_has(stbl, al_cat("__type_", cm, "/", nm)) &&
            al_is_null(al_get(stbl, al_cat("__type_tparams_", cm, "/", nm))));
        }
      }();
      if (al_truthy(hit_cm)) {
        return true;
      } else {
        const auto uq = al_if(al_is_null(mod_ctx), [&]() { return nullptr; }, [&]() { return al_get(mod_ctx, al_cat("__uq_", nm)); });
        if ((!al_is_null(uq)) &&
          al_has(stbl, al_cat("__type_", uq, "/", nm)) &&
          al_is_null(al_get(stbl, al_cat("__type_tparams_", uq, "/", nm)))) {
          return true;
        } else {
          return ((al_has(stbl, nm) || al_has(stbl, al_cat("__type_", nm))) &&
            al_is_null(al_get(stbl, al_cat("__type_tparams_", nm))));
        }
      }
    }
  }
}

/// Return true when every element of a list is a valid Alien type expression in the current module
/// context.
[[nodiscard]] AlVal xar_is_type_expr_list_ctx_p(auto xs, auto stbl, auto tpset, auto mod_ctx) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && al_truthy(xar_is_type_expr_ctx_p(al_head(xs), stbl, tpset, mod_ctx))) {
    return xar_is_type_expr_list_ctx_p(al_tail(xs), stbl, tpset, mod_ctx);
  } else {
    return nullptr;
  }
}

/// Validate whether an S-expression is a well-formed Alien type annotation (primitive, generic param,
/// compound, or user type).
[[nodiscard]] AlVal xar_is_type_expr_ctx_p(auto ty, auto stbl, auto tpset, auto mod_ctx) {
  if (al_truthy(xar_t15_record_p(ty)) ||
    al_truthy(xar_t15_projection_trait(ty, stbl)) ||
    al_truthy(xar_t18b_dyn_type_p(ty))) {
    return true;
  } else if (al_truthy(xar_t12_sym_lit_p(ty))) {
    return true;
  } else if (al_truthy(xar_t12_refine_p(ty, stbl, mod_ctx))) {
    return true;
  } else if (al_is_sym(ty)) {
    const auto [isb, nm] = xar_strip_bang(al_string_downcase(al_str(ty)));
    if (al_truthy(isb)) {
      return al_or(
        xar_known_prim_type_p(nm),
        [&]() -> AlVal {
          return al_or(
            ((!al_is_null(tpset)) && al_has(tpset, nm)),
            [&]() -> AlVal {
              return xar_all_tparams_has_p(nm, stbl);
            }
          );
        }
      );
    } else {
      return al_or(
        xar_known_prim_type_p(nm),
        [&]() -> AlVal {
          return al_or(
            ((!al_is_null(tpset)) && al_has(tpset, nm)),
            [&]() -> AlVal {
              return al_or(
                xar_all_tparams_has_p(nm, stbl),
                [&]() -> AlVal {
                  return xar_has_zero_type_in_ctx_p(nm, stbl, mod_ctx);
                }
              );
            }
          );
        }
      );
    }
  } else if (al_is_pair(ty) &&
    al_truthy(xar_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    (!(al_eq(al_head(ty), true)))) {
    const auto [isb, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
    const auto args = al_tail(ty);
    const auto n = xar_proper_list_len(args);
    if (al_truthy(isb) && al_equal(hn, "vec")) {
      return al_and(
        al_or(
          (n == int64_t{1}),
          [&]() -> AlVal {
            return al_and(
              (n == int64_t{2}),
              [&]() -> AlVal {
                return al_or(
                  (xar_vec_tail_len(args) >= int64_t{0}),
                  [&]() -> AlVal {
                    return al_or(
                      xar_t12_len_var_p(al_head(al_tail(args)), stbl, tpset),
                      [&]() -> AlVal {
                        return xar_t21_compound_len_p(al_head(al_tail(args)), stbl, tpset);
                      }
                    );
                  }
                );
              }
            );
          }
        ),
        [&]() -> AlVal {
          return xar_is_type_expr_ctx_p(al_head(args), stbl, tpset, mod_ctx);
        }
      );
    } else if (al_truthy(isb) && al_equal(hn, "map")) {
      return al_and(
        (n == int64_t{2}),
        [&]() -> AlVal {
          return xar_is_type_expr_list_ctx_p(args, stbl, tpset, mod_ctx);
        }
      );
    } else if (xar_prim_vec_head_p(hn)) {
      return al_and(
        (n == int64_t{1}),
        [&]() -> AlVal {
          return al_or(
            (xar_prim_vec_len(args) >= int64_t{0}),
            [&]() -> AlVal {
              return al_or(
                xar_t12_len_var_p(al_head(args), stbl, tpset),
                [&]() -> AlVal {
                  return xar_t21_compound_len_p(al_head(args), stbl, tpset);
                }
              );
            }
          );
        }
      );
    } else if (al_truthy(isb)) {
      return nullptr;
    } else if (al_equal(hn, "vec") || al_equal(hn, "pvec")) {
      return al_and(
        al_or(
          (n == int64_t{1}),
          [&]() -> AlVal {
            return al_and(
              (n == int64_t{2}),
              [&]() -> AlVal {
                return al_or(
                  (xar_vec_tail_len(args) >= int64_t{0}),
                  [&]() -> AlVal {
                    return al_or(
                      xar_t12_len_var_p(al_head(al_tail(args)), stbl, tpset),
                      [&]() -> AlVal {
                        return xar_t21_compound_len_p(al_head(al_tail(args)), stbl, tpset);
                      }
                    );
                  }
                );
              }
            );
          }
        ),
        [&]() -> AlVal {
          return xar_is_type_expr_ctx_p(al_head(args), stbl, tpset, mod_ctx);
        }
      );
    } else if (al_equal(hn, "list") || al_equal(hn, "?") || al_equal(hn, "future")) {
      return al_and(
        (n == int64_t{1}),
        [&]() -> AlVal {
          return xar_is_type_expr_ctx_p(al_head(args), stbl, tpset, mod_ctx);
        }
      );
    } else if (al_truthy(xar_str_eq2(hn, "map", "pair"))) {
      return al_and(
        (n == int64_t{2}),
        [&]() -> AlVal {
          return xar_is_type_expr_list_ctx_p(args, stbl, tpset, mod_ctx);
        }
      );
    } else if (al_truthy(xar_str_eq2(hn, "values", "tuple"))) {
      return xar_is_type_expr_list_ctx_p(args, stbl, tpset, mod_ctx);
    } else if (al_equal(hn, "struct")) {
      return al_and(
        (n == int64_t{1}),
        [&]() -> AlVal {
          return xar_is_type_expr_ctx_p(al_head(args), stbl, tpset, mod_ctx);
        }
      );
    } else if (al_equal(hn, "or")) {
      return al_and(
        (n >= int64_t{2}),
        [&]() -> AlVal {
          return xar_is_type_expr_list_ctx_p(args, stbl, tpset, mod_ctx);
        }
      );
    } else if (al_equal(hn, "pid")) {
      return al_and(
        (n == int64_t{1}),
        [&]() -> AlVal {
          return xar_is_type_expr_ctx_p(al_head(args), stbl, tpset, mod_ctx);
        }
      );
    } else if (al_truthy(xar_str_eq2(hn, "fn", "function"))) {
      return al_and(
        al_or(
          (n == int64_t{2}),
          [&]() -> AlVal {
            return al_and(
              (n == int64_t{3}),
              [&]() -> AlVal {
                return xar_eff_spec_valid_p(al_head(al_tail(al_tail(args))));
              }
            );
          }
        ),
        [&]() -> AlVal {
          return al_and(
            xar_proper_list_p(al_head(args)),
            [&]() -> AlVal {
              return al_and(
                xar_is_type_expr_list_ctx_p(al_head(args), stbl, tpset, mod_ctx),
                [&]() -> AlVal {
                  return xar_is_type_expr_ctx_p(al_head(al_tail(args)), stbl, tpset, mod_ctx);
                }
              );
            }
          );
        }
      );
    } else {
      const auto lowhd = al_string_downcase(al_str(al_head(ty)));
      const auto tps = xar_resolve_type_tparams(lowhd, stbl, mod_ctx);
      const auto vargs = xar_strip_eff_type_args(args, lowhd, stbl, mod_ctx);
      return al_and(
        (!al_is_null(tps)),
        [&]() -> AlVal {
          return al_and(
            (xar_proper_list_len(vargs) == xar_proper_list_len(xar_value_tparams(tps))),
            [&]() -> AlVal {
              return xar_is_type_expr_list_ctx_p(vargs, stbl, tpset, mod_ctx);
            }
          );
        }
      );
    }
  } else {
    return nullptr;
  }
}

/// Convenience wrapper validating a type expression with local type parameters and no module context.
[[nodiscard]] AlVal xar_is_type_expr_in_p(auto ty, auto stbl, auto tpset) {
  return xar_is_type_expr_ctx_p(ty, stbl, tpset, nullptr);
}

/// Convenience wrapper validating a type expression against the top-level symbol table.
[[nodiscard]] AlVal xar_is_type_expr_p(auto ty, auto stbl) {
  return xar_is_type_expr_ctx_p(ty, stbl, nullptr, nullptr);
}

/// Destructure a parameter or field item into `(values sym has-ty ty has-pred pred)` supporting `(x
/// T)` and `(x T pred)` refinements.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xar_split_typed_param(auto item) {
  if (al_is_pair(item) && al_is_sym(al_head(item)) && al_is_pair(al_tail(item))) {
    if (al_is_null(al_tail(al_tail(item)))) {
      return std::make_tuple(al_head(item), true, al_head(al_tail(item)), nullptr, nullptr);
    } else if (al_is_pair(al_tail(al_tail(item))) && al_is_null(al_tail(al_tail(al_tail(item))))) {
      return std::make_tuple(al_head(item), true, al_head(al_tail(item)), true, al_head(al_tail(al_tail(item))));
    } else {
      return std::make_tuple(al_sym("_"), nullptr, nullptr, nullptr, nullptr);
    }
  } else if (al_is_sym(item)) {
    return std::make_tuple(item, nullptr, nullptr, nullptr, nullptr);
  } else {
    return std::make_tuple(al_sym("_"), nullptr, nullptr, nullptr, nullptr);
  }
}

/// Destructure a possibly typed field/parameter `(name Type)` into `(values sym has-ty ty)`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_split_typed_item(auto item) {
  const auto [sym, has_ty, ty, _hp, _p] = xar_split_typed_param(item);
  return std::make_tuple(sym, has_ty, ty);
}

/// Split a `let` binder into `(values lhs has-ty ty)` when written with a gradual type annotation `(x
/// Type)`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_split_let_lhs(auto lhs) {
  if (al_is_pair(lhs) &&
    al_is_sym(al_head(lhs)) &&
    al_is_pair(al_tail(lhs)) &&
    al_is_null(al_tail(al_tail(lhs)))) {
    return std::make_tuple(al_head(lhs), true, al_head(al_tail(lhs)));
  } else {
    return std::make_tuple(lhs, nullptr, nullptr);
  }
}

/// Find the index closing the parenthesis opened at index 0, or -1 when it is never closed.
[[nodiscard]] AlVal xar_paren_close_idx(auto s, auto i, auto n, auto depth) {
  if (i >= n) {
    return int64_t{-1};
  } else if (al_at(s, i) == int64_t{40}) {
    return xar_paren_close_idx(s, al_fx_add(i, int64_t{1}), n, al_fx_add(depth, int64_t{1}));
  } else if (al_at(s, i) == int64_t{41}) {
    if (depth <= int64_t{1}) {
      return i;
    } else {
      return xar_paren_close_idx(s, al_fx_add(i, int64_t{1}), n, al_fx_sub(depth, int64_t{1}));
    }
  } else {
    return xar_paren_close_idx(s, al_fx_add(i, int64_t{1}), n, depth);
  }
}

/// True only when a rendered type string is wrapped in ONE outer parenthesis pair, so a union of two
/// parenthesized function types is still parenthesized before `[]` or `| null` is appended.
[[nodiscard]] AlVal xar_paren_wrapped_p(auto s) {
  const auto n = al_len(s);
  return ((n >= int64_t{2}) &&
    (al_at_c<0>(s) == int64_t{40}) &&
    (xar_paren_close_idx(s, int64_t{0}, n, int64_t{0}) == al_fx_sub(n, int64_t{1})));
}

/// Splice a nested closed union's members into its parent so `(or i64 (or str bool))` renders as one
/// flat set of alternatives on every target (unions are associative, and Go block comments cannot
/// nest).
[[nodiscard]] AlVal xar_flatten_or_args_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(xs)) &&
    al_is_sym(al_head(al_head(xs))) &&
    al_truthy(xar_proper_list_p(al_head(xs))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(xs)))), "or")) {
    return xar_flatten_or_args_loop(
      al_tail(xs),
      xar_rev_append(xar_flatten_or_args(al_tail(al_head(xs))), acc)
    );
  } else {
    return xar_flatten_or_args_loop(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Flatten the member list of a closed union, recursively splicing nested `(or ...)` members.
[[nodiscard]] AlVal xar_flatten_or_args(auto xs) {
  if (al_truthy(xar_proper_list_p(xs))) {
    return xar_flatten_or_args_loop(xs, nullptr);
  } else {
    return xs;
  }
}

/// Recognize the `nil` member of a closed union, written either as the empty list or as the bare
/// symbol `nil`, so `(or T nil)` can be hoisted into the nullable wrapper every target spells itself.
[[nodiscard]] AlVal xar_ty_nil_member_p(auto x) {
  return (al_is_null(x) || (al_is_sym(x) && al_equal(al_string_downcase(al_str(x)), "nil")));
}

/// Partition a flattened union member list into "saw a nil member" plus the surviving members.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_or_split_nil_loop(auto xs, auto has, auto acc) {
  if (!al_is_pair(xs)) {
    return std::make_tuple(has, al_reverse(acc));
  } else if (al_truthy(xar_ty_nil_member_p(al_head(xs)))) {
    return xar_or_split_nil_loop(al_tail(xs), true, acc);
  } else {
    return xar_or_split_nil_loop(al_tail(xs), has, al_cons(al_head(xs), acc));
  }
}

/// Recognize the nullable wrapper `(? T)` so a canonicalized union never nests two of them.
[[nodiscard]] AlVal xar_ty_opt_p(auto ty) {
  return (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    al_equal(al_str(al_head(ty)), "?") &&
    al_is_pair(al_tail(ty)));
}

/// Canonicalize a closed union that lists `nil` among its members into the nullable wrapper `(? T)`,
/// so every target emits its own idiomatic nullable spelling instead of falling back to the dynamic
/// `Any`/`unknown`/`AlienVal`/`any` type that a literal `nil` alternative would otherwise force.
[[nodiscard]] AlVal xar_canon_or_nil_ty(auto ty) {
  if (!(al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    al_truthy(xar_proper_list_p(ty)))) {
    return ty;
  } else {
    const auto hn = al_string_downcase(al_str(al_head(ty)));
    if (al_equal(hn, "or")) {
      const auto [has_nil, mems] = xar_or_split_nil_loop(xar_flatten_or_args(al_tail(ty)), nullptr, nullptr);
      if (!al_truthy(has_nil)) {
        return ty;
      } else {
        const auto base = [&]() -> AlVal {
          if (al_is_null(mems)) {
            return nullptr;
          } else if (al_is_null(al_tail(mems))) {
            return al_head(mems);
          } else {
            return al_cons(al_sym("or"), mems);
          }
        }();
        if (al_is_null(base)) {
          return nullptr;
        } else {
          return al_list(al_sym("?"), xar_canon_or_nil_ty(base));
        }
      }
    } else if (al_equal(hn, "?") && al_is_pair(al_tail(ty))) {
      const auto inner = xar_canon_or_nil_ty(al_head(al_tail(ty)));
      if (al_truthy(xar_ty_opt_p(inner))) {
        return inner;
      } else if (al_eq(inner, al_head(al_tail(ty)))) {
        return ty;
      } else {
        return al_list(al_sym("?"), inner);
      }
    } else {
      return ty;
    }
  }
}

/// Resolve a bare, non-generic type-alias name to the type expression it was declared with, honoring
/// module-qualified names, the enclosing module, and unqualified imports; nil when it names no alias.
[[nodiscard]] AlVal xar_type_alias_target(auto ty, auto env, auto stbl) {
  if (al_is_null(stbl) || al_is_null(ty) || (!al_is_sym(ty))) {
    return nullptr;
  } else {
    const auto raw = al_str(ty);
    const auto n = al_len(raw);
    const auto sl = xar_last_slash_loop(raw, int64_t{0}, n, int64_t{-1});
    if ((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < n)) {
      const auto pfx = al_string_downcase(al_sub(raw, int64_t{0}, sl));
      const auto meml = al_string_downcase(al_sub(raw, al_fx_add(sl, int64_t{1}), n));
      const auto al = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_aliases(env); });
      const auto tm = al_if(al_is_null(al), [&]() { return pfx; }, [&]() { return al_map_get_or(al, pfx, pfx); });
      return al_get(stbl, al_cat("__type_target_", tm, "/", meml));
    } else {
      const auto low = al_string_downcase(raw);
      const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
      const auto hit_cm = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__type_target_", cm, "/", low)); });
      if (!al_is_null(hit_cm)) {
        return hit_cm;
      } else {
        const auto uq = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_unqual(env); });
        const auto tm = al_if(al_is_null(uq), [&]() { return nullptr; }, [&]() { return al_get(uq, low); });
        const auto hit_uq = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__type_target_", tm, "/", low)); });
        if (!al_is_null(hit_uq)) {
          return hit_uq;
        } else {
          return al_get(stbl, al_cat("__type_target_", low));
        }
      }
    }
  }
}

/// Follow a chain of bare type aliases to the underlying type expression, bounded so a cyclic
/// declaration can never spin, and returning the original expression when nothing resolves.
[[nodiscard]] AlVal xar_expand_ty_alias(auto ty, auto env, auto stbl, auto depth) {
  if (depth <= int64_t{0}) {
    return ty;
  } else {
    const auto tgt = xar_type_alias_target(ty, env, stbl);
    if (al_is_null(tgt)) {
      return ty;
    } else {
      return xar_expand_ty_alias(tgt, env, stbl, al_fx_sub(depth, int64_t{1}));
    }
  }
}

/// Drop duplicate rendered union alternatives, preserving first-occurrence order, so targets that
/// collapse several Alien types onto one spelling (`sym` and `str` both become `str` in Python) do
/// not print that spelling twice.
[[nodiscard]] AlVal xar_dedup_strs_loop(auto xs, auto seen, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_has(seen, al_head(xs))) {
    return xar_dedup_strs_loop(al_tail(xs), seen, acc);
  } else {
    return xar_dedup_strs_loop(
      al_tail(xs),
      al_put(seen, al_head(xs), true),
      al_cons(al_head(xs), acc)
    );
  }
}

/// Deduplicate a list of rendered type strings in declaration order.
[[nodiscard]] AlVal xar_dedup_strs(auto xs) {
  return xar_dedup_strs_loop(xs, AlMap{}, nullptr);
}

/// Skip ASCII spaces and tabs forward from `i` inside `s[0..end)` for O(N) block-comment stripping.
// local
[[nodiscard]] int64_t xar_strip_ws_fwd(std::string s, int64_t i, int64_t end) {
  if ((i < end) &&
    al_truthy([&]() -> AlVal {
      const auto c = al_at(s, i);
      return ((c == int64_t{32}) || (c == int64_t{9}) || (c == int64_t{10}) || (c == int64_t{13}));
    }())) {
    return xar_strip_ws_fwd(s, al_fx_add(i, int64_t{1}), end);
  } else {
    return i;
  }
}

/// Skip ASCII spaces and tabs backward from `end` inside `s[lo..end)` for O(N) block-comment stripping.
// local
[[nodiscard]] int64_t xar_strip_ws_bwd(std::string s, int64_t lo, int64_t end) {
  if ((end > lo) &&
    al_truthy([&]() -> AlVal {
      const auto c = al_at(s, al_fx_sub(end, int64_t{1}));
      return ((c == int64_t{32}) || (c == int64_t{9}) || (c == int64_t{10}) || (c == int64_t{13}));
    }())) {
    return xar_strip_ws_bwd(s, lo, al_fx_sub(end, int64_t{1}));
  } else {
    return end;
  }
}

/// Single-pass O(N) scanner stripping every closed `/* ... */` span while matching iterative prefix trimming.
// local
[[nodiscard]] std::string xar_strip_blk_cmts_loop(std::string s, int64_t pos, int64_t n, bool have_text, auto acc) {
  const auto i = al_string_find(s, "/*", pos);
  if (i < int64_t{0}) {
    if (al_is_null(acc) && (pos == int64_t{0})) {
      return s;
    } else {
      return al_bytes_concat(al_reverse(al_if((pos < n), [&]() { return al_cons(al_sub(s, pos, n), acc); }, [&]() { return acc; })));
    }
  } else {
    const auto e = al_string_find(s, "*/", al_fx_add(i, int64_t{2}));
    if (e < int64_t{0}) {
      if (al_is_null(acc) && (pos == int64_t{0})) {
        return s;
      } else {
        return al_bytes_concat(al_reverse(al_if((pos < n), [&]() { return al_cons(al_sub(s, pos, n), acc); }, [&]() { return acc; })));
      }
    } else {
      const auto lo = al_if(have_text, [&]() { return pos; }, [&]() { return xar_strip_ws_fwd(s, pos, i); });
      const auto hi = xar_strip_ws_bwd(s, lo, i);
      const auto acc1 = al_if((lo < hi), [&]() { return al_cons(al_sub(s, lo, hi), acc); }, [&]() { return acc; });
      return xar_strip_blk_cmts_loop(s, al_fx_add(e, int64_t{2}), n, (have_text || (lo < hi)), acc1);
    }
  }
}

/// Remove `/* ... */` spans from a rendered type string so a nested union comment never lands inside
/// an enclosing union comment (block comments nest in neither Go nor C++).
[[nodiscard]] AlVal xar_strip_blk_cmts(auto s) {
  return xar_strip_blk_cmts_loop(
    al_narrow<std::string>(s),
    int64_t{0},
    al_len(s),
    false,
    nullptr
  );
}

/// Strip embedded block comments from every rendered union alternative in order.
[[nodiscard]] AlVal xar_strip_blk_cmts_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xar_strip_blk_cmts_list(al_tail(xs), al_cons(xar_strip_blk_cmts(al_head(xs)), acc));
  }
}

/// Render a list of Alien type expressions into target-language type strings in order.
[[nodiscard]] AlVal xar_render_type_list_in(auto tys, auto lang, auto kw, auto env, auto stbl, auto acc) {
  if (!al_is_pair(tys)) {
    return al_reverse(acc);
  } else {
    return xar_render_type_list_in(
      al_tail(tys),
      lang,
      kw,
      env,
      stbl,
      al_cons(xar_render_type_in(al_head(tys), lang, kw, env, stbl), acc)
    );
  }
}

/// Render a list of Alien type expressions without a lexical/module scope environment.
[[nodiscard]] AlVal xar_render_type_list(auto tys, auto lang, auto kw, auto stbl, auto acc) {
  return xar_render_type_list_in(tys, lang, kw, nullptr, stbl, acc);
}

/// Synthesize positional TypeScript function-type parameter lists (`a0: T0, a1: T1`).
[[nodiscard]] AlVal xar_ts_fn_args_loop(auto tys, auto idx, auto acc) {
  if (al_is_null(tys)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    return xar_ts_fn_args_loop(
      al_tail(tys),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cat("a", al_str(idx), ": ", al_head(tys)), acc)
    );
  }
}

/// Render atomic types, resolving type parameters before primitive and scoped names.
// local
[[nodiscard]] std::string xar_render_type_symbol(auto ty, std::string lang, auto kw, auto env, auto stbl) {
  const auto is_js = xar_str_eq2(lang, "js", "ts");
  const auto [isb, nm0] = xar_strip_bang(al_string_downcase(al_str(ty)));
  const auto nm = nm0;
  const auto raw_sym = al_if(al_truthy(isb), [&]() { return al_sub(al_str(ty), int64_t{1}, al_len(al_str(ty))); }, [&]() { return al_str(ty); });
  const auto eff_tp = xar_eff_tpset(nullptr, stbl);
  if ((!al_is_null(eff_tp)) && al_has(eff_tp, nm)) {
    const auto hit = al_get(eff_tp, nm);
    if (al_is_str(hit)) {
      return hit;
    } else {
      return xar_pascal_ident(nm, kw);
    }
  } else if (al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
    return xar_lang_case(lang, "int", "bigint", "i64");
  } else if (al_equal(nm, "int")) {
    return xar_lang_case(lang, "int", "bigint", xar_t11_int_name(stbl, "rust"));
  } else if (al_truthy(xar_str_eq2(nm, "num", "number"))) {
    return xar_lang_case(lang, "int | float", "(bigint | number)", xar_t11_num_name(stbl));
  } else if (al_truthy(xar_str_eq2(nm, "f64", "float"))) {
    return xar_lang_case(lang, "float", "number", "f64");
  } else if (al_truthy(xar_str_eq2(nm, "bool", "boolean"))) {
    if (al_truthy(is_js)) {
      return "boolean";
    } else {
      return "bool";
    }
  } else if (al_truthy(xar_str_eq2(nm, "str", "string"))) {
    return xar_lang_case(lang, "str", "string", "String");
  } else if (al_truthy(xar_str_eq2(nm, "sym", "symbol"))) {
    return xar_lang_case(lang, "str", "string", "Symbol");
  } else if (al_equal(nm, "slice")) {
    return xar_lang_case(lang, "str", "string", "&str");
  } else if (al_equal(nm, "f64-vec")) {
    return xar_lang_case(lang, "list[float]", "Float64Array", "Vec<f64>");
  } else if (al_equal(nm, "i64-vec")) {
    return xar_lang_case(lang, "list[int]", "bigint[]", "Vec<i64>");
  } else if (al_equal(nm, "f32-vec")) {
    return xar_lang_case(lang, "list[float]", "Float32Array", "Vec<f32>");
  } else if (al_equal(nm, "i32-vec")) {
    return xar_lang_case(lang, "list[int]", "Int32Array", "Vec<i32>");
  } else if (al_equal(nm, "u8-vec")) {
    return xar_lang_case(lang, "list[int]", "Uint8Array", "Vec<u8>");
  } else if (al_equal(nm, "pid")) {
    return "Pid";
  } else if (al_equal(nm, "any") || al_equal(nm, "val") || al_equal(nm, "t")) {
    return xar_lang_case(lang, "Any", "unknown", "Val");
  } else if (al_equal(nm, "list") ||
    al_equal(nm, "vec") ||
    al_equal(nm, "vector") ||
    al_equal(nm, "pvec")) {
    return xar_lang_case(lang, "list[Any]", "readonly unknown[]", "Vec<Val>");
  } else if (al_equal(nm, "map")) {
    return xar_lang_case(
      lang,
      "dict[Any, Any]",
      "ReadonlyMap<unknown, unknown>",
      "HashMap<Val, Val>"
    );
  } else if (al_equal(nm, "pair")) {
    return xar_lang_case(lang, "tuple[Any, Any]", "[unknown, unknown]", "(Val, Val)");
  } else if (al_equal(nm, "future")) {
    return xar_lang_case(lang, "Future[Any]", "Promise<any>", "Future<Value>");
  } else if (al_equal(nm, "tuple")) {
    return xar_lang_case(lang, "tuple[Any, ...]", "readonly unknown[]", "Vec<Val>");
  } else if (al_is_null(env)) {
    return xar_lookup_pascal(raw_sym, stbl, kw);
  } else {
    return xar_lookup_pascal_in(raw_sym, env, stbl, kw, lang);
  }
}

/// Render a normalized type application with effect arguments erased.
// local
[[nodiscard]] std::string xar_render_type_application(auto ty, std::string lang, auto kw, auto env, auto stbl) {
  const auto [_isb, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
  const auto args = xar_strip_eff_type_args(al_tail(ty), hn, stbl, xar_env_to_mod_ctx(env));
  const auto stbl_sub = xar_stbl_rust_dyn(stbl, lang);
  if (al_equal(hn, "?")) {
    const auto inner = al_if(al_is_pair(args), [&]() { return xar_render_type_in(al_head(args), lang, kw, env, stbl_sub); }, [&]() { return xar_render_type_in(al_sym("any"), lang, kw, env, stbl_sub); });
    if (al_equal(lang, "py")) {
      return al_cat(inner, " | None");
    } else if (al_equal(lang, "js")) {
      return al_cat("(", inner, " | null)");
    } else if (al_equal(lang, "ts")) {
      if (al_truthy(xar_str_contains_p(inner, "=>")) && (!al_truthy(xar_paren_wrapped_p(inner)))) {
        return al_cat("(", inner, ") | null");
      } else {
        return al_cat(inner, " | null");
      }
    } else {
      return al_cat("Option<", inner, ">");
    }
  } else if (al_equal(hn, "tuple")) {
    const auto ts = xar_render_type_list_in(args, lang, kw, env, stbl_sub, nullptr);
    return xar_lang_case(
      lang,
      al_if(al_is_null(ts), [&]() { return "tuple[()]"; }, [&]() { return al_cat("tuple[", al_string_join(ts, ", "), "]"); }),
      al_cat("[", al_string_join(ts, ", "), "]"),
      [&]() -> AlVal {
        if (al_is_null(ts)) {
          return "()";
        } else if (al_is_null(al_tail(ts))) {
          return al_cat("(", al_head(ts), ",)");
        } else {
          return al_cat("(", al_string_join(ts, ", "), ")");
        }
      }()
    );
  } else if (al_equal(hn, "future")) {
    const auto elem = al_if(al_is_pair(args), [&]() { return xar_render_type_in(al_head(args), lang, kw, env, stbl_sub); }, [&]() { return xar_lang_case(lang, "Any", "any", "Value"); });
    return xar_lang_case(
      lang,
      al_cat("Future[", elem, "]"),
      al_cat("Promise<", elem, ">"),
      al_cat("Future<", elem, ">")
    );
  } else if (al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "pvec")) {
    const auto elem = al_if(al_is_pair(args), [&]() { return xar_render_type_in(al_head(args), lang, kw, env, stbl_sub); }, [&]() { return xar_render_type_in(al_sym("any"), lang, kw, env, stbl_sub); });
    const auto vlen = al_if(al_equal(hn, "list"), [&]() { return int64_t{-1}; }, [&]() { return xar_vec_tail_len(args); });
    const auto slen = xar_t12_len_ident(
      al_if(al_equal(hn, "list"), [&]() { return ""; }, [&]() { return xar_t12_vec_tail_len_sym(args, stbl, xar_eff_tpset(nullptr, stbl)); }),
      kw
    );
    const auto ts_arr = [&]() -> AlVal {
      if ((al_truthy(xar_str_contains_p(elem, "=>")) ||
          al_truthy(xar_str_contains_p(elem, " | ")) ||
          al_truthy(xar_str_contains_p(elem, "/*")) ||
          ((al_len(elem) >= int64_t{9}) &&
            al_equal(al_sub(elem, int64_t{0}, int64_t{9}), "readonly "))) &&
        (!al_truthy(xar_paren_wrapped_p(elem)))) {
        return al_cat("readonly (", elem, ")[]");
      } else {
        return al_cat("readonly ", elem, "[]");
      }
    }();
    if (al_len(slen) > int64_t{0}) {
      return xar_t12_sym_len_str("", elem, ts_arr, slen, lang, nullptr);
    } else if (vlen < int64_t{0}) {
      return xar_lang_case(lang, al_cat("list[", elem, "]"), ts_arr, al_cat("Vec<", elem, ">"));
    } else if (al_equal(lang, "py")) {
      return al_cat("Annotated[list[", elem, "], ", al_str(vlen), "]");
    } else if (al_equal(lang, "js")) {
      return al_cat("Array<", elem, ">");
    } else if (al_equal(lang, "ts")) {
      return al_cat(ts_arr, xar_len_cmt(vlen));
    } else {
      return al_cat("[", elem, "; ", al_str(vlen), "]");
    }
  } else if (xar_prim_vec_head_p(hn)) {
    const auto vlen = xar_prim_vec_len(args);
    const auto slen = xar_t12_len_ident(
      xar_t12_prim_vec_len_sym(args, stbl, xar_eff_tpset(nullptr, stbl)),
      kw
    );
    const auto base = xar_render_type_in(al_head(ty), lang, kw, env, stbl);
    if (al_len(slen) > int64_t{0}) {
      return xar_t12_sym_len_str(base, "", "", slen, lang, true);
    } else if (vlen < int64_t{0}) {
      return base;
    } else if (al_equal(lang, "py")) {
      return al_cat("Annotated[", base, ", ", al_str(vlen), "]");
    } else if (al_equal(lang, "js")) {
      return base;
    } else if (al_equal(lang, "ts")) {
      return al_cat(base, xar_len_cmt(vlen));
    } else {
      return al_cat("[", xar_prim_vec_elem(hn, lang), "; ", al_str(vlen), "]");
    }
  } else if (al_equal(hn, "map")) {
    const auto kt = al_if(al_is_pair(args), [&]() { return xar_render_type_in(al_head(args), lang, kw, env, stbl_sub); }, [&]() { return xar_render_type_in(al_sym("any"), lang, kw, env, stbl_sub); });
    const auto vt = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xar_render_type_in(al_head(al_tail(args)), lang, kw, env, stbl_sub); }, [&]() { return xar_render_type_in(al_sym("any"), lang, kw, env, stbl_sub); });
    return xar_lang_case(
      lang,
      al_cat("dict[", kt, ", ", vt, "]"),
      al_cat("ReadonlyMap<", kt, ", ", vt, ">"),
      al_cat("HashMap<", kt, ", ", vt, ">")
    );
  } else if (al_equal(hn, "pair")) {
    const auto at = al_if(al_is_pair(args), [&]() { return xar_render_type_in(al_head(args), lang, kw, env, stbl_sub); }, [&]() { return xar_render_type_in(al_sym("any"), lang, kw, env, stbl_sub); });
    const auto bt = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xar_render_type_in(al_head(al_tail(args)), lang, kw, env, stbl_sub); }, [&]() { return xar_render_type_in(al_sym("any"), lang, kw, env, stbl_sub); });
    return xar_lang_case(
      lang,
      al_cat("tuple[", at, ", ", bt, "]"),
      al_cat("[", at, ", ", bt, "]"),
      al_cat("(", at, ", ", bt, ")")
    );
  } else if (al_equal(hn, "values")) {
    const auto ts = xar_render_type_list_in(args, lang, kw, env, stbl_sub, nullptr);
    return xar_lang_case(
      lang,
      [&]() -> AlVal {
        if (al_is_null(ts)) {
          return "tuple[()]";
        } else if (al_is_null(al_tail(ts))) {
          return al_head(ts);
        } else {
          return al_cat("tuple[", al_string_join(ts, ", "), "]");
        }
      }(),
      al_if((al_is_pair(ts) && al_is_null(al_tail(ts))), [&]() { return al_head(ts); }, [&]() { return al_cat("[", al_string_join(ts, ", "), "]"); }),
      [&]() -> AlVal {
        if (al_is_null(ts)) {
          return "()";
        } else if (al_is_null(al_tail(ts))) {
          return al_head(ts);
        } else {
          return al_cat("(", al_string_join(ts, ", "), ")");
        }
      }()
    );
  } else if (al_truthy(xar_str_eq2(hn, "fn", "function"))) {
    const auto ps = al_if((al_is_pair(args) && al_truthy(xar_proper_list_p(al_head(args)))), [&]() { return xar_render_type_list_in(al_head(args), lang, kw, env, stbl_sub, nullptr); }, [&]() { return nullptr; });
    const auto rt = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xar_render_type_in(al_head(al_tail(args)), lang, kw, env, stbl_sub); }, [&]() { return xar_render_type_in(al_sym("any"), lang, kw, env, stbl_sub); });
    const auto rs_dyn = (al_equal(lang, "rust") && (!al_is_null(stbl)) && al_has(stbl, "__rust_dyn_fn"));
    return xar_lang_case(
      lang,
      al_cat("Callable[[", al_string_join(ps, ", "), "], ", rt, "]"),
      al_cat("((", xar_ts_fn_args_loop(ps, int64_t{0}, nullptr), ") => ", rt, ")"),
      al_if(al_truthy(rs_dyn), [&]() { return al_cat("Box<dyn Fn(", al_string_join(ps, ", "), ") -> ", rt, ">"); }, [&]() { return al_cat("impl Fn(", al_string_join(ps, ", "), ") -> ", rt); })
    );
  } else if (al_equal(hn, "struct")) {
    if (al_is_pair(args) && al_is_null(al_tail(args))) {
      return xar_render_type_in(al_head(args), lang, kw, env, stbl);
    } else {
      return xar_render_type_in(al_sym("any"), lang, kw, env, stbl);
    }
  } else if (al_equal(hn, "or")) {
    return xar_t12_or_str(args, lang, kw, env, stbl_sub);
  } else if (al_equal(hn, "pid")) {
    if (al_is_pair(args)) {
      const auto m = xar_render_type_in(al_head(args), lang, kw, env, stbl_sub);
      if (al_equal(lang, "py")) {
        return al_cat("Pid[", m, "]");
      } else {
        return al_cat("Pid<", m, ">");
      }
    } else {
      return "Pid";
    }
  } else {
    const auto cname = al_if(al_is_null(env), [&]() { return xar_lookup_pascal(al_str(al_head(ty)), stbl, kw); }, [&]() { return xar_lookup_pascal_in(al_str(al_head(ty)), env, stbl, kw, lang); });
    const auto ts = xar_render_type_list_in(args, lang, kw, env, stbl_sub, nullptr);
    if (al_is_null(ts)) {
      return cname;
    } else if (al_equal(lang, "py")) {
      return al_cat(cname, "[", al_string_join(ts, ", "), "]");
    } else {
      return al_cat(cname, "<", al_string_join(ts, ", "), ">");
    }
  }
}

/// Normalize Alien type syntax and select the shared target's atomic or applied type renderer.
[[nodiscard]] AlVal xar_render_type_in(auto ty0, auto lang, auto kw, auto env, auto stbl) {
  const auto ty = xar_canon_or_nil_ty(ty0);
  if (al_truthy(xar_t15_record_p(ty))) {
    return xar_t15_render_record(ty, lang, kw, env, stbl, nullptr);
  } else if (al_truthy(xar_t18b_dyn_type_p(ty))) {
    return xar_t18b_render_dyn_type(ty, lang, kw, env, stbl, nullptr);
  } else if (al_truthy(xar_t15_projection_trait(ty, stbl))) {
    return xar_t15_render_projection(ty, lang, kw, env, stbl);
  } else if (al_truthy(xar_t12_sym_lit_p(ty))) {
    return xar_t12_sym_union_str(al_list(xar_t12_sym_lit_name(ty)), lang);
  } else if (al_truthy(xar_t12_refine_p(ty, stbl, xar_env_to_mod_ctx(env)))) {
    return xar_t12_refine_decorate(
      xar_render_type_in(xar_t12_refine_base(ty), lang, kw, env, stbl),
      xar_t12_refine_note(ty),
      lang
    );
  } else if (al_is_sym(ty)) {
    return xar_render_type_symbol(ty, al_narrow<std::string>(lang), kw, env, stbl);
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    return xar_render_type_application(ty, al_narrow<std::string>(lang), kw, env, stbl);
  } else {
    return xar_render_type_in(al_sym("any"), lang, kw, env, stbl);
  }
}

/// Translate an Alien type expression into target syntax without an active module scope.
[[nodiscard]] AlVal xar_render_type(auto ty, auto lang, auto kw, auto stbl) {
  return xar_render_type_in(ty, lang, kw, nullptr, stbl);
}

/// Insert a list of generic type-parameter names into a lookup set.
[[nodiscard]] XarStrset xar_tparam_strs_to_set(XarStrlist tps, XarStrset m) {
  if (al_is_null(tps)) {
    return m;
  } else {
    return xar_tparam_strs_to_set(al_tail(tps), al_put(m, al_head(tps), true));
  }
}

/// Check whether a compound type application carries a module-qualified constructor or an effect-shaped argument
/// (e.g. `(ExtRouter !e)`, `(ExtRouter !io)`, `(ExtRouter ())`, `(m/ExtBox i64)`) so single-field structs using
/// imported/external parameterized types are never split into two untyped fields.
[[nodiscard]] bool xar_ext_type_app_p(auto ty, auto evset) {
  return (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    (!(al_eq(al_head(ty), true))) &&
    al_truthy(xar_proper_list_p(ty)) &&
    al_is_pair(al_tail(ty)) &&
    al_truthy([&]() -> AlVal {
      const auto hs = al_str(al_head(ty));
      return ((al_string_find(hs, "/", int64_t{0}) >= int64_t{0}) ||
        xar_any_eff_arg_for_evset_p(al_tail(ty), evset));
    }()));
}

/// True when any argument of a type application is a concrete capability, `()`, capability list, or active `!e`.
[[nodiscard]] bool xar_any_eff_arg_for_evset_p(auto args, auto evset) {
  if (!al_is_pair(args)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto a = al_head(args);
    return al_or(
      al_is_null(a),
      [&]() -> AlVal {
        return al_or(
          xar_cap_type_arg_p(a),
          [&]() -> AlVal {
            return al_or(
              xar_evset_eff_arg_p(a, "", evset),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(a),
                  [&]() -> AlVal {
                    return al_and(xar_proper_list_p(a), [&]() -> AlVal { return xar_all_p(a, xar_eff_sym_valid_p); });
                  }
                );
              }
            );
          }
        );
      }
    );
  }())) {
    return true;
  } else {
    return xar_any_eff_arg_for_evset_p(al_tail(args), evset);
  }
}

/// Stats vec: (vec defuns structs eff-fns sys-exec jit spawn pmap stbl io)
/// Normalize both `(struct S f1 f2)` and `(struct S (f1 f2))` field syntax, distinguishing a single
/// typed field `(x i64)` (including imported effect-parameterized types) from a field list.
[[nodiscard]] AlVal xar_struct_fields_ctx(auto form, auto stbl, auto tpset, auto mod_ctx) {
  const auto r2 = al_tail(al_tail(form));
  if (al_is_null(r2)) {
    return nullptr;
  } else if (al_is_pair(al_tail(r2))) {
    return r2;
  } else {
    const auto f0 = al_head(r2);
    if (al_is_null(f0)) {
      return nullptr;
    } else if (al_is_sym(f0)) {
      return r2;
    } else if (al_is_pair(f0)) {
      if (al_is_sym(al_head(f0)) &&
        al_is_pair(al_tail(f0)) &&
        al_is_null(al_tail(al_tail(f0))) &&
        (al_truthy(xar_is_type_expr_ctx_p(al_head(al_tail(f0)), stbl, tpset, mod_ctx)) ||
          xar_ext_type_app_p(al_head(al_tail(f0)), xar_cur_evset(stbl)))) {
        return r2;
      } else {
        return f0;
      }
    } else {
      return r2;
    }
  }
}

/// Extract normalized struct field specs using a local type-parameter set and no module context.
[[nodiscard]] AlVal xar_struct_fields_with(auto form, auto stbl, auto tpset) {
  return xar_struct_fields_ctx(form, stbl, tpset, nullptr);
}

/// Extract normalized struct field specs by deriving the type- and effect-parameter sets from the struct header.
[[nodiscard]] AlVal xar_struct_fields(auto form, auto stbl) {
  const auto [_sym, _raw, tps] = xar_split_type_hdr(al_head(al_tail(form)));
  const auto tpset = xar_tparam_strs_to_set(xar_value_tparams(tps), AlMap{});
  const auto stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tps);
  return xar_struct_fields_with(form, stbl_tp, tpset);
}

/// Strip optional type annotations from struct/variant field specs, returning bare field name symbols.
[[nodiscard]] AlVal xar_field_names_loop(auto fields, auto acc) {
  if (!al_is_pair(fields)) {
    return al_reverse(acc);
  } else {
    const auto [fnm, _has, _ty] = xar_split_typed_item(al_head(fields));
    return xar_field_names_loop(al_tail(fields), al_cons(fnm, acc));
  }
}

/// Extract raw field type expressions (`nil` for untyped or type-parameterized fields) from struct/variant specs.
[[nodiscard]] AlVal xar_field_tys_loop(auto fields, auto tpset, auto acc) {
  if (!al_is_pair(fields)) {
    return al_reverse(acc);
  } else {
    const auto [_fnm, has_ty, ty] = xar_split_typed_item(al_head(fields));
    const auto keep = al_and(
      has_ty,
      [&]() -> AlVal {
        return al_or(
          (!al_is_sym(ty)),
          [&]() -> AlVal {
            return al_or(
              al_is_null(tpset),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto [_isb, nm] = xar_strip_bang(al_string_downcase(al_str(ty)));
                  return (!(al_has(tpset, nm)));
                }();
              }
            );
          }
        );
      }
    );
    return xar_field_tys_loop(
      al_tail(fields),
      tpset,
      al_cons(al_if(al_truthy(keep), [&]() { return ty; }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Peel leading `(requires ...)`, `(ensures ...)`, and `(decreases ...)` contract clauses off a
/// function body.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xar_split_contracts_loop(auto forms, auto reqs_rev, auto ens_rev, auto decs_rev) {
  if (al_is_pair(forms) &&
    al_is_pair(al_tail(forms)) &&
    al_is_pair(al_head(forms)) &&
    al_truthy(xar_proper_list_p(al_head(forms))) &&
    al_is_sym(al_head(al_head(forms)))) {
    const auto hn = al_string_downcase(al_str(al_head(al_head(forms))));
    if (al_equal(hn, "requires")) {
      return xar_split_contracts_loop(
        al_tail(forms),
        xar_rev_append(al_tail(al_head(forms)), reqs_rev),
        ens_rev,
        decs_rev
      );
    } else if (al_equal(hn, "ensures")) {
      return xar_split_contracts_loop(
        al_tail(forms),
        reqs_rev,
        xar_rev_append(al_tail(al_head(forms)), ens_rev),
        decs_rev
      );
    } else if (al_equal(hn, "decreases")) {
      return xar_split_contracts_loop(
        al_tail(forms),
        reqs_rev,
        ens_rev,
        xar_rev_append(al_tail(al_head(forms)), decs_rev)
      );
    } else {
      return std::make_tuple(al_reverse(reqs_rev), al_reverse(ens_rev), al_reverse(decs_rev), forms);
    }
  } else {
    return std::make_tuple(al_reverse(reqs_rev), al_reverse(ens_rev), al_reverse(decs_rev), al_if(al_is_null(forms), [&]() { return al_list(nullptr); }, [&]() { return forms; }));
  }
}

/// Recognize the twelve static capability/effect names (`io`, `fs-ro`, `fs-rw`, `fs`, `net`, `exec`,
/// `actors`, `jit`, `try`, `dyn`, `ffi`, `pure`).
[[nodiscard]] AlVal xar_cap_name_valid_p(auto low) {
  return (al_equal(low, "io") ||
    al_equal(low, "fs-ro") ||
    al_equal(low, "fs-rw") ||
    al_equal(low, "fs") ||
    al_equal(low, "net") ||
    al_equal(low, "exec") ||
    al_equal(low, "actors") ||
    al_equal(low, "jit") ||
    al_equal(low, "try") ||
    al_equal(low, "dyn") ||
    al_equal(low, "ffi") ||
    al_equal(low, "pure"));
}

/// Validate a single static `!cap` capability annotation symbol.
[[nodiscard]] AlVal xar_cap_sym_valid_p(auto x) {
  return al_and(
    al_is_sym(x),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto s = al_str(x);
        return al_and(
          (al_len(s) > int64_t{1}),
          [&]() -> AlVal {
            return al_and(
              (al_at_c<0>(s) == int64_t{33}),
              [&]() -> AlVal {
                return xar_cap_name_valid_p(al_string_downcase(al_sub(s, int64_t{1}, al_len(s))));
              }
            );
          }
        );
      }();
    }
  );
}

/// Validate a single `!`-prefixed capability or declared effect-variable symbol in a `def` header.
[[nodiscard]] AlVal xar_cap_sym_valid_ev_p(auto x, auto evset) {
  return al_or(
    xar_cap_sym_valid_p(x),
    [&]() -> AlVal {
      return ((!al_is_null(evset)) && al_is_sym(x) && al_has(evset, al_string_downcase(al_str(x))));
    }
  );
}

/// Validate that every element of a capability list `(!io !fs ...)` is a valid static capability symbol.
[[nodiscard]] bool xar_cap_list_valid_p(auto xs) {
  return (al_truthy(xar_proper_list_p(xs)) && al_truthy(xar_all_p(xs, xar_cap_sym_valid_p)));
}

/// Validate that every element of a capability/effect list is a static capability or declared effect variable.
[[nodiscard]] bool xar_cap_list_valid_ev_p(auto xs, auto evset) {
  return (al_truthy(xar_proper_list_p(xs)) &&
    al_truthy(xar_all_p(
      xs,
      [=](auto x) -> AlVal {
        return xar_cap_sym_valid_ev_p(x, evset);
      }
    )));
}

/// Check whether a form is a valid static capability spec (`!cap` or non-empty proper list `(!cap ...)`).
[[nodiscard]] AlVal xar_cap_spec_valid_p(auto c0) {
  return al_or(
    xar_cap_sym_valid_p(c0),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(c0),
        [&]() -> AlVal {
          return al_and(xar_proper_list_p(c0), [&]() -> AlVal { return xar_cap_list_valid_p(c0); });
        }
      );
    }
  );
}

/// Check whether a form is a valid `def` capability/effect spec under the function's declared effect-variable set.
[[nodiscard]] AlVal xar_cap_spec_valid_ev_p(auto c0, auto evset) {
  return al_or(
    xar_cap_sym_valid_ev_p(c0, evset),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(c0),
        [&]() -> AlVal {
          return al_and(xar_proper_list_p(c0), [&]() -> AlVal { return xar_cap_list_valid_ev_p(c0, evset); });
        }
      );
    }
  );
}

/// Validate a single `!`-prefixed effect/capability symbol in `(fn (A ...) R eff)` type position.
[[nodiscard]] AlVal xar_eff_sym_valid_p(auto x) {
  return al_and(
    al_is_sym(x),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto s = al_str(x);
        return ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33}));
      }();
    }
  );
}

/// Check whether a form is a valid 3rd-argument `(fn ...)` effect spec (`()`, `!pure`, `!cap`, `!e`, or `(!cap !e ...)`).
[[nodiscard]] AlVal xar_eff_spec_valid_p(auto c0) {
  return al_or(
    al_is_null(c0),
    [&]() -> AlVal {
      return al_or(
        xar_eff_sym_valid_p(c0),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(c0),
            [&]() -> AlVal {
              return al_and(xar_proper_list_p(c0), [&]() -> AlVal { return xar_all_p(c0, xar_eff_sym_valid_p); });
            }
          );
        }
      );
    }
  );
}

/// Return true if a capability spec denotes pure-only (`!pure` or `(!pure ...)`).
[[nodiscard]] AlVal xar_cap_spec_pure_p(auto c0) {
  if (al_is_sym(c0)) {
    return al_equal(al_string_downcase(al_str(c0)), "!pure");
  } else if (al_is_pair(c0) && al_truthy(xar_proper_list_p(c0))) {
    return xar_all_p(
      c0,
      [=](auto x) -> AlVal {
        return (al_is_sym(x) && al_equal(al_string_downcase(al_str(x)), "!pure"));
      }
    );
  } else {
    return nullptr;
  }
}

/// Peel an optional static capability or declared effect-variable spec from a function header when followed by a body.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_split_defun_cap_ev(auto rest, auto evset) {
  if (al_is_pair(rest) && al_is_pair(al_tail(rest))) {
    const auto c0 = al_head(rest);
    if (al_truthy(xar_cap_spec_valid_ev_p(c0, evset))) {
      return std::make_tuple(true, c0, al_tail(rest));
    } else {
      return std::make_tuple(nullptr, nullptr, rest);
    }
  } else {
    return std::make_tuple(nullptr, nullptr, rest);
  }
}

/// Peel an optional static capability annotation (`!io` or `(!io !fs)`) from a function's header when
/// followed by a body.
[[nodiscard]] AlVal xar_split_defun_cap(auto rest) {
  return xar_split_defun_cap_ev(rest, nullptr);
}

/// Format a multi-capability spec list back into `(!a !b)` text for rendered doc comments.
[[nodiscard]] AlVal xar_fmt_cap_spec_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_cat("(", al_string_join(al_reverse(acc), " "), ")");
  } else {
    return xar_fmt_cap_spec_list(al_tail(xs), al_cons(al_str(al_head(xs)), acc));
  }
}

/// Render a single or list capability spec as readable Alien text for header comments.
[[nodiscard]] AlVal xar_fmt_cap_spec(auto c0) {
  if (al_is_sym(c0)) {
    return al_str(c0);
  } else if (al_is_pair(c0)) {
    return xar_fmt_cap_spec_list(c0, nullptr);
  } else {
    return "";
  }
}

/// Split a refined return type `(T pred)` from a compound type expression while honoring local type parameters.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_split_ret_refinement_tp(auto rawret, auto stbl, auto tpset, auto mod_ctx) {
  if (al_is_pair(rawret) &&
    al_truthy(xar_proper_list_p(rawret)) &&
    al_is_pair(al_tail(rawret)) &&
    al_is_null(al_tail(al_tail(rawret)))) {
    const auto t0 = al_head(rawret);
    const auto p0 = al_head(al_tail(rawret));
    if (al_eq(p0, al_sym("result"))) {
      return std::make_tuple(t0, true, p0);
    } else if ((!al_is_pair(p0)) || al_truthy(xar_is_type_expr_ctx_p(rawret, stbl, tpset, mod_ctx))) {
      return std::make_tuple(rawret, nullptr, nullptr);
    } else {
      return std::make_tuple(t0, true, p0);
    }
  } else {
    return std::make_tuple(rawret, nullptr, nullptr);
  }
}

/// Split a refined return type `(T pred)` from a compound type expression (such as `(list i64)`) in
/// function signatures.
[[nodiscard]] AlVal xar_split_ret_refinement_ctx(auto rawret, auto stbl, auto mod_ctx) {
  return xar_split_ret_refinement_tp(rawret, stbl, nullptr, mod_ctx);
}

/// Top-level wrapper splitting a refined return type `(T pred)` without a module context.
[[nodiscard]] AlVal xar_split_ret_refinement(auto rawret, auto stbl) {
  return xar_split_ret_refinement_ctx(rawret, stbl, nullptr);
}

/// Peel an optional `-> RetType` annotation off the start of a function's body forms.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_split_defun_body(auto rest) {
  if (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    al_eq(al_head(rest), al_sym("->")) &&
    al_is_pair(al_tail(rest)) &&
    al_is_pair(al_tail(al_tail(rest)))) {
    return std::make_tuple(true, al_head(al_tail(rest)), al_tail(al_tail(rest)));
  } else {
    return std::make_tuple(nullptr, nullptr, al_if(al_is_null(rest), [&]() { return al_list(nullptr); }, [&]() { return rest; }));
  }
}

/// Parse a function header's optional return type, capability/effect spec (honoring declared `evset`), contract clauses, and body.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xar_split_defun_parts_ev(auto rest, auto evset) {
  const auto [has_ret, ret_ty, after_ret] = xar_split_defun_body(rest);
  const auto [has_cap, cap_spec, rem] = xar_split_defun_cap_ev(after_ret, evset);
  const auto [reqs, ens, decs, body] = xar_split_contracts_loop(rem, nullptr, nullptr, nullptr);
  return std::make_tuple(has_ret, ret_ty, has_cap, cap_spec, reqs, ens, decs, body);
}

/// Parse a function header's optional return type, static capability spec, contract clauses
/// (`requires`/`ensures`/`decreases`), and body.
[[nodiscard]] AlVal xar_split_defun_parts_ex(auto rest) {
  return xar_split_defun_parts_ev(rest, nullptr);
}

/// Parse a function's return type, contracts, and body while ignoring its capability annotation.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xar_split_defun_parts(auto rest) {
  const auto [has_ret, ret_ty, _hc, _cs, reqs, ens, decs, body] = xar_split_defun_parts_ex(rest);
  return std::make_tuple(has_ret, ret_ty, reqs, ens, decs, body);
}

/// Push elements of a (possibly dotted) S-expression onto an explicit worklist stack for
/// tail-recursive traversal.
[[nodiscard]] AlVal xar_push_list_rev(auto xs, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (al_is_pair(xs)) {
    return xar_push_list_rev(al_tail(xs), al_cons(al_head(xs), stk));
  } else {
    return al_cons(xs, stk);
  }
}

/// Test whether a callee name is an mmap, Unix-socket, or streaming subprocess pipe I/O primitive
/// counted in the render summary banner.
[[nodiscard]] AlVal xar_is_io_builtin_p(auto hn) {
  return (al_equal(hn, "mmap-file") ||
    al_equal(hn, "unix-listen") ||
    al_equal(hn, "unix-accept") ||
    al_equal(hn, "unix-connect") ||
    al_equal(hn, "unix-read-line") ||
    al_equal(hn, "unix-write") ||
    al_equal(hn, "unix-close") ||
    al_equal(hn, "proc-spawn") ||
    al_equal(hn, "proc-write") ||
    al_equal(hn, "proc-read-line") ||
    al_equal(hn, "proc-wait"));
}

/// Tail-recursive AST walk counting effectful primitives (`sys-exec`, JIT, `spawn`, `pmap`,
/// mmap/socket I/O) outside quotes.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xar_prescan_expr_loop(auto stk, auto sx, auto jt, auto sp, auto pm, auto io) {
  if (al_is_null(stk)) {
    return std::make_tuple(sx, jt, sp, pm, io);
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(e)) {
      return xar_prescan_expr_loop(rem, sx, jt, sp, pm, io);
    } else {
      const auto hd = al_head(e);
      if (!al_is_sym(hd)) {
        return xar_prescan_expr_loop(xar_push_list_rev(e, rem), sx, jt, sp, pm, io);
      } else {
        const auto hn = al_str(hd);
        if (al_truthy(xar_str_eq2(hn, "quote", "__xa_vec_lit"))) {
          return xar_prescan_expr_loop(rem, sx, jt, sp, pm, io);
        } else {
          const auto nsx = al_if(al_equal(hn, "sys-exec"), [&]() { return al_fx_add(sx, int64_t{1}); }, [&]() { return sx; });
          const auto njt = [&]() -> AlVal {
            if (al_equal(hn, "xa-jit-call") ||
              al_equal(hn, "xa-jit-sandbox") ||
              al_equal(hn, "xa-jit-sandbox-stats") ||
              al_equal(hn, "xa-jit-sandbox-isolated")) {
              return al_fx_add(jt, int64_t{1});
            } else {
              return jt;
            }
          }();
          const auto nsp = al_if(al_equal(hn, "spawn"), [&]() { return al_fx_add(sp, int64_t{1}); }, [&]() { return sp; });
          const auto npm = al_if(al_equal(hn, "pmap"), [&]() { return al_fx_add(pm, int64_t{1}); }, [&]() { return pm; });
          const auto nio = al_if(al_truthy(xar_is_io_builtin_p(hn)), [&]() { return al_fx_add(io, int64_t{1}); }, [&]() { return io; });
          return xar_prescan_expr_loop(xar_push_list_rev(al_tail(e), rem), nsx, njt, nsp, npm, nio);
        }
      }
    }
  }
}

/// Check whether any field of a `data` variant sanitizes to a candidate JS/TS discriminant property
/// name.
[[nodiscard]] AlVal xar_data_fields_have_name_p(auto fields, auto target, auto kw) {
  if (!al_is_pair(fields)) {
    return nullptr;
  } else {
    const auto [fsym, _has, _ty] = xar_split_typed_item(al_head(fields));
    const auto fnm = xar_sanitize_ident(al_str(fsym), "js", kw);
    if (al_equal(fnm, target)) {
      return true;
    } else {
      return xar_data_fields_have_name_p(al_tail(fields), target, kw);
    }
  }
}

/// Check whether any variant of an ADT already uses a candidate discriminant property name.
[[nodiscard]] AlVal xar_data_variants_have_field_p(auto variants, auto target, auto kw) {
  if (!al_is_pair(variants)) {
    return nullptr;
  } else {
    const auto v = al_head(variants);
    if (al_is_pair(v) && al_truthy(xar_data_fields_have_name_p(al_tail(v), target, kw))) {
      return true;
    } else {
      return xar_data_variants_have_field_p(al_tail(variants), target, kw);
    }
  }
}

/// Prepend `_` to the JS/TS ADT discriminant tag (`tag`, `_tag`, ...) until it avoids every variant
/// field name.
[[nodiscard]] AlVal xar_data_pick_dtag_loop(auto variants, auto cand, auto kw) {
  if (al_truthy(xar_data_variants_have_field_p(variants, cand, kw))) {
    return xar_data_pick_dtag_loop(variants, al_cat("_", cand), kw);
  } else {
    return cand;
  }
}

/// Choose a collision-free discriminant property name (`tag` by default) for a JS/TS tagged-union ADT.
[[nodiscard]] AlVal xar_data_pick_dtag(auto variants) {
  return xar_data_pick_dtag_loop(variants, "tag", xar_kw_js());
}

/// Mark which variant fields recursively reference the enclosing ADT so Rust rendering wraps them in
/// `Box<T>`.
[[nodiscard]] AlVal xar_data_self_flags(auto fields, auto tlow, auto acc) {
  if (!al_is_pair(fields)) {
    return al_reverse(acc);
  } else {
    const auto [_fsym, has_ty, ty] = xar_split_typed_item(al_head(fields));
    const auto is_self = al_and(
      has_ty,
      [&]() -> AlVal {
        return ((al_is_sym(ty) && al_equal(al_string_downcase(al_str(ty)), tlow)) ||
          (al_is_pair(ty) &&
            al_is_sym(al_head(ty)) &&
            al_equal(al_string_downcase(al_str(al_head(ty))), tlow)));
      }
    );
    return xar_data_self_flags(al_tail(fields), tlow, al_cons(is_self, acc));
  }
}

/// Record the original spelling only for tokens that contribute to the casing map.
// local
[[nodiscard]] AlMap xar_decl_case_put(std::string src, int64_t start, int64_t end, AlMap cases) {
  const auto tok = al_sub(src, start, end);
  return al_put(cases, al_string_downcase(tok), tok);
}

/// Single-pass raw-source scanner capturing original declaration casing of `data`, `struct`, and
/// variant names before reader case-folding.
// local
[[nodiscard]] AlMap xar_scan_decl_cases_loop(std::string src, int64_t idx, int64_t n, int64_t depth, int64_t kind, bool inmod, bool quoted, AlMap cases) {
  const auto p = xar_skip_ws(src, idx, n);
  if (p >= n) {
    return cases;
  } else {
    const auto cc = al_at(src, p);
    const auto d_top = (inmod ? int64_t{2} : int64_t{1});
    const auto d_hdr = (inmod ? int64_t{3} : int64_t{2});
    if (cc == int64_t{39}) {
      return xar_scan_decl_cases_loop(
        src,
        al_fx_add(p, int64_t{1}),
        n,
        depth,
        kind,
        inmod,
        ((depth == int64_t{0}) ? true : quoted),
        cases
      );
    } else if (cc == int64_t{34}) {
      const auto end = xar_cs_skip_str(src, al_fx_add(p, int64_t{1}), n);
      const auto nkind = (((depth == d_top) && ((kind == int64_t{1}) || (kind == int64_t{2}) || (kind == int64_t{3}))) ? int64_t{0} : kind);
      return xar_scan_decl_cases_loop(src, end, n, depth, nkind, inmod, false, cases);
    } else if ((cc == int64_t{35}) &&
      (al_fx_add(p, int64_t{1}) < n) &&
      (al_at(src, al_fx_add(p, int64_t{1})) == int64_t{40})) {
      if (depth == int64_t{0}) {
        return xar_scan_decl_cases_loop(
          src,
          xar_fast_skip_sexpr(src, al_fx_add(p, int64_t{2}), n, int64_t{1}),
          n,
          int64_t{0},
          int64_t{0},
          false,
          false,
          cases
        );
      } else {
        const auto nkind = [&]() -> AlVal {
          if ((depth == d_top) && (kind == int64_t{4})) {
            return int64_t{6};
          } else if ((depth == d_top) && ((kind == int64_t{1}) || (kind == int64_t{2}) || (kind == int64_t{3}))) {
            return int64_t{0};
          } else {
            return kind;
          }
        }();
        return xar_scan_decl_cases_loop(
          src,
          al_fx_add(p, int64_t{2}),
          n,
          al_fx_add(depth, int64_t{1}),
          nkind,
          inmod,
          false,
          cases
        );
      }
    } else if (cc == int64_t{40}) {
      if ((depth == int64_t{0}) && quoted) {
        return xar_scan_decl_cases_loop(
          src,
          xar_fast_skip_sexpr(src, al_fx_add(p, int64_t{1}), n, int64_t{1}),
          n,
          int64_t{0},
          int64_t{0},
          false,
          false,
          cases
        );
      } else {
        const auto nkind = [&]() -> AlVal {
          if (depth == int64_t{0}) {
            return int64_t{1};
          } else if ((depth == int64_t{1}) && (kind == int64_t{11})) {
            return int64_t{1};
          } else if ((depth == d_top) && (kind == int64_t{2})) {
            return int64_t{7};
          } else if ((depth == d_top) && (kind == int64_t{3})) {
            return int64_t{8};
          } else if ((depth == d_top) && (kind == int64_t{4})) {
            return int64_t{5};
          } else if ((depth == d_top) && ((kind == int64_t{1}) || (kind == int64_t{2}) || (kind == int64_t{3}))) {
            return int64_t{0};
          } else if ((depth == d_hdr) && (kind == int64_t{5})) {
            return int64_t{6};
          } else {
            return kind;
          }
        }();
        return xar_scan_decl_cases_loop(
          src,
          al_fx_add(p, int64_t{1}),
          n,
          al_fx_add(depth, int64_t{1}),
          nkind,
          inmod,
          false,
          cases
        );
      }
    } else if (cc == int64_t{41}) {
      if (depth <= int64_t{0}) {
        return xar_scan_decl_cases_loop(
          src,
          al_fx_add(p, int64_t{1}),
          n,
          int64_t{0},
          int64_t{0},
          false,
          false,
          cases
        );
      } else {
        const auto nd = al_fx_sub(depth, int64_t{1});
        const auto ninmod = al_if((nd == int64_t{0}), [&]() { return nullptr; }, [&]() { return inmod; });
        const auto nd_top = (al_truthy(ninmod) ? int64_t{2} : int64_t{1});
        const auto nkind = [&]() -> AlVal {
          if (nd == int64_t{0}) {
            return int64_t{0};
          } else if (al_truthy(ninmod) && (nd == int64_t{1})) {
            return int64_t{11};
          } else if ((nd == nd_top) &&
            ((kind == int64_t{5}) ||
              (kind == int64_t{6}) ||
              (kind == int64_t{7}) ||
              (kind == int64_t{9}))) {
            return int64_t{4};
          } else {
            return kind;
          }
        }();
        return xar_scan_decl_cases_loop(
          src,
          al_fx_add(p, int64_t{1}),
          n,
          nd,
          nkind,
          al_truthy(ninmod),
          false,
          cases
        );
      }
    } else {
      const auto end0 = xar_atom_end(src, p, n, p);
      const auto end = al_if((end0 <= p), [&]() { return al_fx_add(p, int64_t{1}); }, [&]() { return end0; });
      if ((depth == d_top) && (kind == int64_t{1})) {
        const auto low = al_string_downcase(al_sub(src, p, end));
        const auto nk = [&]() -> AlVal {
          if (al_equal(low, "data")) {
            return int64_t{2};
          } else if (al_equal(low, "struct") ||
            al_equal(low, "defstruct") ||
            al_equal(low, "type") ||
            al_equal(low, "newtype") ||
            al_equal(low, "trait")) {
            return int64_t{3};
          } else if ((depth == int64_t{1}) && al_equal(low, "module")) {
            return int64_t{10};
          } else {
            return int64_t{0};
          }
        }();
        if (nk == int64_t{0}) {
          return xar_scan_decl_cases_loop(
            src,
            xar_fast_skip_sexpr(src, end, n, int64_t{1}),
            n,
            (inmod ? int64_t{1} : int64_t{0}),
            (inmod ? int64_t{11} : int64_t{0}),
            inmod,
            false,
            cases
          );
        } else {
          return xar_scan_decl_cases_loop(src, end, n, depth, nk, inmod, false, cases);
        }
      } else if ((depth == int64_t{1}) && (kind == int64_t{10})) {
        return xar_scan_decl_cases_loop(src, end, n, depth, int64_t{11}, true, false, cases);
      } else if ((depth == d_top) && (kind == int64_t{2})) {
        return xar_scan_decl_cases_loop(
          src,
          end,
          n,
          depth,
          int64_t{4},
          inmod,
          false,
          xar_decl_case_put(src, p, end, cases)
        );
      } else if ((depth == d_top) && (kind == int64_t{3})) {
        return xar_scan_decl_cases_loop(
          src,
          xar_fast_skip_sexpr(src, end, n, int64_t{1}),
          n,
          (inmod ? int64_t{1} : int64_t{0}),
          (inmod ? int64_t{11} : int64_t{0}),
          inmod,
          false,
          xar_decl_case_put(src, p, end, cases)
        );
      } else if ((depth == d_hdr) && (kind == int64_t{7})) {
        return xar_scan_decl_cases_loop(
          src,
          end,
          n,
          depth,
          int64_t{9},
          inmod,
          false,
          xar_decl_case_put(src, p, end, cases)
        );
      } else if ((depth == d_hdr) && (kind == int64_t{8})) {
        return xar_scan_decl_cases_loop(
          src,
          xar_fast_skip_sexpr(src, end, n, int64_t{2}),
          n,
          (inmod ? int64_t{1} : int64_t{0}),
          (inmod ? int64_t{11} : int64_t{0}),
          inmod,
          false,
          xar_decl_case_put(src, p, end, cases)
        );
      } else if ((depth == d_top) && (kind == int64_t{4})) {
        return xar_scan_decl_cases_loop(
          src,
          end,
          n,
          depth,
          int64_t{4},
          inmod,
          false,
          xar_decl_case_put(src, p, end, cases)
        );
      } else if ((depth == d_hdr) && (kind == int64_t{5})) {
        return xar_scan_decl_cases_loop(
          src,
          end,
          n,
          depth,
          int64_t{6},
          inmod,
          false,
          xar_decl_case_put(src, p, end, cases)
        );
      } else {
        return xar_scan_decl_cases_loop(src, end, n, depth, kind, inmod, false, cases);
      }
    }
  }
}

/// Build a lowercased-to-original-case map for type and variant declarations from raw Alien source
/// text.
[[nodiscard]] AlVal xar_scan_decl_cases(auto src) {
  if (al_is_null(src) || (!al_is_str(src))) {
    return AlMap{};
  } else {
    const auto n = al_len(src);
    return xar_scan_decl_cases_loop(
      al_narrow<std::string>(src),
      xar_skip_shebang(src, n),
      n,
      int64_t{0},
      int64_t{0},
      false,
      false,
      {}
    );
  }
}

/// Advance past leading `;` comment delimiters so extracted docblock text begins at the comment body.
[[nodiscard]] AlVal xar_doc_strip_semi(auto s, auto i, auto end) {
  if ((i < end) && (al_at(s, i) == int64_t{59})) {
    return xar_doc_strip_semi(s, al_fx_add(i, int64_t{1}), end);
  } else {
    return i;
  }
}

/// Trim trailing CR bytes from CRLF comment lines so scanned docblocks stay LF-normalized.
[[nodiscard]] AlVal xar_doc_strip_cr(auto s, auto i, auto end) {
  if ((end > i) && (al_at(s, al_fx_sub(end, int64_t{1})) == int64_t{13})) {
    return xar_doc_strip_cr(s, i, al_fx_sub(end, int64_t{1}));
  } else {
    return end;
  }
}

/// Detect decorative divider lines (`===`, `---`, `***`, etc.) so section rules never attach as docblocks.
[[nodiscard]] AlVal xar_doc_divider_loop(auto s, auto i, auto n, auto cnt) {
  if (i >= n) {
    return (cnt >= int64_t{3});
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{32}) || (c == int64_t{9})) {
      return xar_doc_divider_loop(s, al_fx_add(i, int64_t{1}), n, cnt);
    } else if ((c == int64_t{61}) ||
      (c == int64_t{45}) ||
      (c == int64_t{95}) ||
      (c == int64_t{42}) ||
      (c == int64_t{126}) ||
      (c == int64_t{35})) {
      return xar_doc_divider_loop(s, al_fx_add(i, int64_t{1}), n, al_fx_add(cnt, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Strip comment delimiters and one optional space from a comment line, resetting pending lines on divider banners.
[[nodiscard]] AlVal xar_doc_add_comment_line(auto src, auto i, auto end, auto pending) {
  const auto e = xar_doc_strip_cr(src, i, end);
  const auto s0 = xar_doc_strip_semi(src, i, e);
  const auto s1 = al_if(((s0 < e) && (al_at(src, s0) == int64_t{32})), [&]() { return al_fx_add(s0, int64_t{1}); }, [&]() { return s0; });
  const auto line = al_sub(src, s1, e);
  if (al_truthy(xar_doc_divider_loop(line, int64_t{0}, al_len(line), int64_t{0}))) {
    return nullptr;
  } else {
    return al_cons(line, pending);
  }
}

/// Tail-recursively check whether a slice contains only spaces, tabs, or CR bytes for docblock trimming.
[[nodiscard]] AlVal xar_doc_blank_loop(auto s, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{32}) || (c == int64_t{9}) || (c == int64_t{13})) {
      return xar_doc_blank_loop(s, al_fx_add(i, int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

/// Check whether a scanned docblock line is whitespace-only so outer blank lines can be stripped.
[[nodiscard]] AlVal xar_doc_blank_line_p(auto s) {
  return xar_doc_blank_loop(s, int64_t{0}, al_len(s));
}

/// Drop leading blank lines from an accumulated docblock line list before finalizing it.
[[nodiscard]] AlVal xar_doc_trim_head(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xar_doc_blank_line_p(al_head(xs)))) {
    return xar_doc_trim_head(al_tail(xs));
  } else {
    return xs;
  }
}

/// Trim outer blank lines and restore top-to-bottom order for a collected docblock, returning nil if empty.
[[nodiscard]] AlVal xar_doc_finalize(auto pending) {
  const auto t1 = xar_doc_trim_head(pending);
  if (al_is_null(t1)) {
    return nullptr;
  } else {
    return xar_doc_trim_head(al_reverse(t1));
  }
}

/// Finalize pending docblock lines and store them under a form's positional key when non-empty.
[[nodiscard]] AlVal xar_doc_put(auto docmap, auto key, auto pending) {
  const auto lines = xar_doc_finalize(pending);
  if (al_is_null(lines)) {
    return docmap;
  } else {
    return al_put(docmap, key, lines);
  }
}

/// Advance past whitespace and comments at docblock-eligible depths, collecting contiguous comment lines and resetting on blank lines.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_doc_skip_ws(auto src, auto i, auto n, auto at_bol, auto pending) {
  if (i >= n) {
    return std::make_tuple(n, pending);
  } else {
    const auto cc = al_at(src, i);
    if ((cc == int64_t{32}) ||
      (cc == int64_t{9}) ||
      (cc == int64_t{13}) ||
      (cc == int64_t{11}) ||
      (cc == int64_t{12})) {
      return xar_doc_skip_ws(src, al_fx_add(i, int64_t{1}), n, at_bol, pending);
    } else if (cc == int64_t{10}) {
      return xar_doc_skip_ws(
        src,
        al_fx_add(i, int64_t{1}),
        n,
        true,
        al_if(al_truthy(at_bol), [&]() { return nullptr; }, [&]() { return pending; })
      );
    } else if (cc == int64_t{59}) {
      const auto nl = al_bytes_find_byte(src, al_fx_add(i, int64_t{1}), int64_t{10});
      const auto end = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return nl; });
      const auto nxt = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return al_fx_add(nl, int64_t{1}); });
      const auto npend = al_if(al_truthy(at_bol), [&]() { return xar_doc_add_comment_line(src, i, end, pending); }, [&]() { return pending; });
      return xar_doc_skip_ws(src, nxt, n, true, npend);
    } else {
      return std::make_tuple(i, pending);
    }
  }
}

/// Walk raw Alien source tracking paren depth and top-level `(module ...)` state to index contiguous docblocks
/// under `t:<idx>` (top-level) and `m:<mod>:<subidx>` (module-level) positional keys.
[[nodiscard]] AlVal xar_scan_docblocks_loop(auto src, auto idx, auto n, auto depth, auto mod_st, auto top_idx, auto sub_idx, auto quoted, auto at_bol, auto pending, auto docmap) {
  const auto collect_p = ((!al_truthy(quoted)) &&
    ((depth == int64_t{0}) || ((depth == int64_t{1}) && (mod_st == int64_t{3}))));
  const auto [p, pend] = [&]() -> std::tuple<AlVal, AlVal> {
    if (al_truthy(collect_p)) {
      return xar_doc_skip_ws(src, idx, n, at_bol, pending);
    } else {
      return std::make_tuple(xar_skip_ws(src, idx, n), nullptr);
    }
  }();
  if (p >= n) {
    return docmap;
  } else {
    const auto cc = al_at(src, p);
    if ((cc == int64_t{39}) || (cc == int64_t{96}) || (cc == int64_t{44})) {
      const auto step = [&]() -> AlVal {
        if ((cc == int64_t{44}) &&
          (al_fx_add(p, int64_t{1}) < n) &&
          (al_at(src, al_fx_add(p, int64_t{1})) == int64_t{64})) {
          return int64_t{2};
        } else {
          return int64_t{1};
        }
      }();
      const auto nmod = al_if(((depth == int64_t{1}) && ((mod_st == int64_t{1}) || (mod_st == int64_t{2}))), [&]() { return int64_t{0}; }, [&]() { return mod_st; });
      const auto nq = al_if(((depth == int64_t{0}) || ((depth == int64_t{1}) && (mod_st == int64_t{3}))), [&]() { return true; }, [&]() { return quoted; });
      return xar_scan_docblocks_loop(
        src,
        al_fx_add(p, step),
        n,
        depth,
        nmod,
        top_idx,
        sub_idx,
        nq,
        nullptr,
        nullptr,
        docmap
      );
    } else if (cc == int64_t{34}) {
      const auto nxt = xar_cs_skip_str(src, al_fx_add(p, int64_t{1}), n);
      const auto nmod = al_if(((depth == int64_t{1}) && ((mod_st == int64_t{1}) || (mod_st == int64_t{2}))), [&]() { return int64_t{0}; }, [&]() { return mod_st; });
      const auto ntop = al_if((depth == int64_t{0}), [&]() { return al_fx_add(top_idx, int64_t{1}); }, [&]() { return top_idx; });
      const auto nsub = al_if(((depth == int64_t{1}) && (mod_st == int64_t{3})), [&]() { return al_fx_add(sub_idx, int64_t{1}); }, [&]() { return sub_idx; });
      return xar_scan_docblocks_loop(
        src,
        nxt,
        n,
        depth,
        nmod,
        ntop,
        nsub,
        nullptr,
        nullptr,
        nullptr,
        docmap
      );
    } else if ((cc == int64_t{35}) &&
      (al_fx_add(p, int64_t{1}) < n) &&
      (al_at(src, al_fx_add(p, int64_t{1})) == int64_t{40})) {
      if (depth == int64_t{0}) {
        return xar_scan_docblocks_loop(
          src,
          xar_fast_skip_sexpr(src, al_fx_add(p, int64_t{2}), n, int64_t{1}),
          n,
          int64_t{0},
          int64_t{0},
          al_fx_add(top_idx, int64_t{1}),
          int64_t{0},
          nullptr,
          nullptr,
          nullptr,
          docmap
        );
      } else if ((depth == int64_t{1}) && (mod_st == int64_t{3})) {
        return xar_scan_docblocks_loop(
          src,
          xar_fast_skip_sexpr(src, al_fx_add(p, int64_t{2}), n, int64_t{1}),
          n,
          int64_t{1},
          int64_t{3},
          top_idx,
          al_fx_add(sub_idx, int64_t{1}),
          nullptr,
          nullptr,
          nullptr,
          docmap
        );
      } else {
        const auto nmod = al_if(((depth == int64_t{1}) && ((mod_st == int64_t{1}) || (mod_st == int64_t{2}))), [&]() { return int64_t{0}; }, [&]() { return mod_st; });
        return xar_scan_docblocks_loop(
          src,
          al_fx_add(p, int64_t{2}),
          n,
          al_fx_add(depth, int64_t{1}),
          nmod,
          top_idx,
          sub_idx,
          nullptr,
          nullptr,
          nullptr,
          docmap
        );
      }
    } else if (cc == int64_t{40}) {
      if (depth == int64_t{0}) {
        if (al_truthy(quoted)) {
          return xar_scan_docblocks_loop(
            src,
            xar_fast_skip_sexpr(src, al_fx_add(p, int64_t{1}), n, int64_t{1}),
            n,
            int64_t{0},
            int64_t{0},
            al_fx_add(top_idx, int64_t{1}),
            int64_t{0},
            nullptr,
            nullptr,
            nullptr,
            docmap
          );
        } else {
          const auto dm2 = xar_doc_put(docmap, al_cat("t:", al_str(top_idx)), pend);
          return xar_scan_docblocks_loop(
            src,
            al_fx_add(p, int64_t{1}),
            n,
            int64_t{1},
            int64_t{1},
            top_idx,
            int64_t{0},
            nullptr,
            nullptr,
            nullptr,
            dm2
          );
        }
      } else if ((depth == int64_t{1}) && (mod_st == int64_t{3})) {
        const auto dm2 = al_if(al_truthy(quoted), [&]() { return docmap; }, [&]() { return xar_doc_put(docmap, al_cat("m:", al_str(top_idx), ":", al_str(sub_idx)), pend); });
        return xar_scan_docblocks_loop(
          src,
          xar_fast_skip_sexpr(src, al_fx_add(p, int64_t{1}), n, int64_t{1}),
          n,
          int64_t{1},
          int64_t{3},
          top_idx,
          al_fx_add(sub_idx, int64_t{1}),
          nullptr,
          nullptr,
          nullptr,
          dm2
        );
      } else {
        const auto nmod = al_if(((depth == int64_t{1}) && ((mod_st == int64_t{1}) || (mod_st == int64_t{2}))), [&]() { return int64_t{0}; }, [&]() { return mod_st; });
        return xar_scan_docblocks_loop(
          src,
          al_fx_add(p, int64_t{1}),
          n,
          al_fx_add(depth, int64_t{1}),
          nmod,
          top_idx,
          sub_idx,
          nullptr,
          nullptr,
          nullptr,
          docmap
        );
      }
    } else if (cc == int64_t{41}) {
      if (depth <= int64_t{0}) {
        return xar_scan_docblocks_loop(
          src,
          al_fx_add(p, int64_t{1}),
          n,
          int64_t{0},
          int64_t{0},
          top_idx,
          int64_t{0},
          nullptr,
          nullptr,
          nullptr,
          docmap
        );
      } else if (depth == int64_t{1}) {
        return xar_scan_docblocks_loop(
          src,
          al_fx_add(p, int64_t{1}),
          n,
          int64_t{0},
          int64_t{0},
          al_fx_add(top_idx, int64_t{1}),
          int64_t{0},
          nullptr,
          nullptr,
          nullptr,
          docmap
        );
      } else if ((depth == int64_t{2}) && (mod_st == int64_t{3})) {
        return xar_scan_docblocks_loop(
          src,
          al_fx_add(p, int64_t{1}),
          n,
          int64_t{1},
          int64_t{3},
          top_idx,
          al_fx_add(sub_idx, int64_t{1}),
          nullptr,
          nullptr,
          nullptr,
          docmap
        );
      } else {
        return xar_scan_docblocks_loop(
          src,
          al_fx_add(p, int64_t{1}),
          n,
          al_fx_sub(depth, int64_t{1}),
          mod_st,
          top_idx,
          sub_idx,
          nullptr,
          nullptr,
          nullptr,
          docmap
        );
      }
    } else {
      const auto end0 = xar_atom_end(src, p, n, p);
      const auto end = al_if((end0 <= p), [&]() { return al_fx_add(p, int64_t{1}); }, [&]() { return end0; });
      if (depth == int64_t{0}) {
        return xar_scan_docblocks_loop(
          src,
          end,
          n,
          int64_t{0},
          int64_t{0},
          al_fx_add(top_idx, int64_t{1}),
          int64_t{0},
          nullptr,
          nullptr,
          nullptr,
          docmap
        );
      } else if ((depth == int64_t{1}) && (mod_st == int64_t{1})) {
        const auto tok = al_sub(src, p, end);
        const auto low = al_string_downcase(tok);
        if (al_equal(low, "module") || al_equal(tok, "|module|")) {
          return xar_scan_docblocks_loop(
            src,
            end,
            n,
            int64_t{1},
            int64_t{2},
            top_idx,
            int64_t{0},
            nullptr,
            nullptr,
            nullptr,
            docmap
          );
        } else {
          return xar_scan_docblocks_loop(
            src,
            xar_fast_skip_sexpr(src, end, n, int64_t{1}),
            n,
            int64_t{0},
            int64_t{0},
            al_fx_add(top_idx, int64_t{1}),
            int64_t{0},
            nullptr,
            nullptr,
            nullptr,
            docmap
          );
        }
      } else if ((depth == int64_t{1}) && (mod_st == int64_t{2})) {
        return xar_scan_docblocks_loop(
          src,
          end,
          n,
          int64_t{1},
          int64_t{3},
          top_idx,
          int64_t{0},
          nullptr,
          nullptr,
          nullptr,
          docmap
        );
      } else if ((depth == int64_t{1}) && (mod_st == int64_t{3})) {
        return xar_scan_docblocks_loop(
          src,
          end,
          n,
          int64_t{1},
          int64_t{3},
          top_idx,
          al_fx_add(sub_idx, int64_t{1}),
          nullptr,
          nullptr,
          nullptr,
          docmap
        );
      } else {
        return xar_scan_docblocks_loop(
          src,
          end,
          n,
          depth,
          mod_st,
          top_idx,
          sub_idx,
          nullptr,
          nullptr,
          nullptr,
          docmap
        );
      }
    }
  }
}

/// Build a positional docblock map from raw Alien source text, returning an empty map for non-string or nil input.
[[nodiscard]] AlVal xar_scan_docblocks(auto src) {
  if (al_is_null(src) || (!al_is_str(src))) {
    return AlMap{};
  } else {
    const auto n = al_len(src);
    return xar_scan_docblocks_loop(
      src,
      xar_skip_shebang(src, n),
      n,
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      nullptr,
      true,
      nullptr,
      AlMap{}
    );
  }
}

/// Compute the base PascalCase identifier for a type or variant, honoring original source casing when
/// scanned.
[[nodiscard]] AlVal xar_pascal_base_for(auto raw, auto cases) {
  const auto low = al_string_downcase(raw);
  const auto orig = [&]() -> AlVal {
    const auto c = al_if(al_is_null(cases), [&]() { return nullptr; }, [&]() { return al_get(cases, low); });
    if (al_is_null(c)) {
      return raw;
    } else {
      return c;
    }
  }();
  return xar_pascal_loop(orig, int64_t{0}, al_len(orig), true, nullptr);
}

/// Record declared generic value type parameters (excluding `!e` effect vars) and their Python TypeVar names in the symbol table.
[[nodiscard]] AlVal xar_add_tparams_map(auto tps, auto stbl) {
  const auto [vtps, _evs] = xar_partition_tparams(tps);
  if (al_is_null(vtps)) {
    return stbl;
  } else {
    const auto [tvars, _tpm] = xar_disambig_tparams(vtps, xar_kw_py(), nullptr);
    const auto old = al_get(stbl, "__all_tparams");
    const auto m0 = al_if(al_is_null(old), [&]() { return AlMap{}; }, [&]() { return old; });
    const auto m1 = xar_tparam_strs_to_set(vtps, m0);
    const auto oldv = al_get(stbl, "__all_tvar_names");
    const auto v0 = al_if(al_is_null(oldv), [&]() { return AlMap{}; }, [&]() { return oldv; });
    const auto v1 = xar_tparam_strs_to_set(tvars, v0);
    return al_put(al_put(al_put(stbl, "__all_tparams", m1), "__all_tvar_names", v1), "__has_generics", true);
  }
}

/// Register generated `<struct>-<field>` getters and `<struct>-with-<field>` updaters in an inline
/// module's definition set.
[[nodiscard]] AlVal xar_mod_add_struct_def_names(auto mdefs, auto slow, auto fnames) {
  if (al_is_null(fnames)) {
    return mdefs;
  } else {
    const auto fn = al_string_downcase(al_str(al_head(fnames)));
    const auto d1 = al_put(al_put(mdefs, al_cat(slow, "-", fn), true), al_cat(slow, "-with-", fn), true);
    return xar_mod_add_struct_def_names(d1, slow, al_tail(fnames));
  }
}

/// Register ADT variant constructors, `-p` predicates, and `<variant>-<field>` accessors in an inline
/// module's definition set.
[[nodiscard]] AlVal xar_mod_add_data_var_defs(auto mdefs, auto variants) {
  if (!al_is_pair(variants)) {
    return mdefs;
  } else {
    const auto v = al_head(variants);
    if (al_is_sym(v)) {
      const auto vlow = al_string_downcase(al_str(v));
      return xar_mod_add_data_var_defs(
        al_put(al_put(mdefs, vlow, true), al_cat(vlow, "-p"), true),
        al_tail(variants)
      );
    } else if (al_is_pair(v) && al_is_sym(al_head(v))) {
      const auto vlow = al_string_downcase(al_str(al_head(v)));
      const auto fnames = xar_field_names_loop(al_tail(v), nullptr);
      const auto d0 = al_put(al_put(mdefs, vlow, true), al_cat(vlow, "-p"), true);
      const auto d1 = xar_mod_add_variant_field_defs(d0, vlow, fnames);
      return xar_mod_add_data_var_defs(d1, al_tail(variants));
    } else {
      return xar_mod_add_data_var_defs(mdefs, al_tail(variants));
    }
  }
}

/// Register `<variant>-<field>` accessor names for one ADT variant in an inline module's definition
/// set.
[[nodiscard]] AlVal xar_mod_add_variant_field_defs(auto mdefs, auto vlow, auto fnames) {
  if (al_is_null(fnames)) {
    return mdefs;
  } else {
    const auto fn = al_string_downcase(al_str(al_head(fnames)));
    return xar_mod_add_variant_field_defs(
      al_put(mdefs, al_cat(vlow, "-", fn), true),
      vlow,
      al_tail(fnames)
    );
  }
}

/// Record an inline module's `(export ...)` symbols (or `*`/`:all` wildcard export) in the symbol
/// table.
[[nodiscard]] AlVal xar_prescan_mod_exps(auto args, auto stbl, auto mlow) {
  if (al_is_null(args)) {
    return stbl;
  } else {
    const auto a = al_head(args);
    if (al_is_sym(a)) {
      const auto low = al_string_downcase(al_str(a));
      if (al_truthy(xar_str_eq2(low, "*", ":all"))) {
        return xar_prescan_mod_exps(
          al_tail(args),
          al_put(stbl, al_cat("__mod_exp_all_", mlow), true),
          mlow
        );
      } else {
        const auto cur = al_get(stbl, al_cat("__mod_exps_", mlow));
        const auto m1 = al_put(al_if(al_is_null(cur), [&]() { return AlMap{}; }, [&]() { return cur; }), low, true);
        return xar_prescan_mod_exps(al_tail(args), al_put(stbl, al_cat("__mod_exps_", mlow), m1), mlow);
      }
    } else {
      return xar_prescan_mod_exps(al_tail(args), stbl, mlow);
    }
  }
}

/// Add a lowercased value/function name to an inline module's `__mod_defs_<mod>` registry when inside
/// a module.
[[nodiscard]] AlVal xar_mod_put_def(auto stbl, auto mod_pfx, auto sym_low) {
  if (al_is_null(mod_pfx)) {
    return stbl;
  } else {
    const auto cur = al_get(stbl, al_cat("__mod_defs_", mod_pfx));
    return al_put(stbl, al_cat("__mod_defs_", mod_pfx), al_put(al_if(al_is_null(cur), [&]() { return AlMap{}; }, [&]() { return cur; }), sym_low, true));
  }
}

/// Collect raw variant names of a `(data ...)` declaration in source order so renderers can emit
/// tag/class runtime dispatch checks across multi-impl trait forwarders.
[[nodiscard]] AlVal xar_data_var_raws(auto vs, auto acc) {
  if (!al_is_pair(vs)) {
    return al_reverse(acc);
  } else {
    const auto v = al_head(vs);
    return xar_data_var_raws(
      al_tail(vs),
      [&]() -> AlVal {
        if (al_is_sym(v)) {
          return al_cons(al_str(v), acc);
        } else if (al_is_pair(v) && al_is_sym(al_head(v))) {
          return al_cons(al_str(al_head(v)), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Register every variant of a `data` ADT in the symbol table with its fields, owning ADT, recursion
/// flags, and PascalCase base.
[[nodiscard]] AlVal xar_prescan_data_variants(auto tlow, auto variants, auto stbl, auto cases, auto mod_pfx) {
  if (!al_is_pair(variants)) {
    return stbl;
  } else {
    const auto v = al_head(variants);
    if (al_is_sym(v)) {
      const auto vraw = al_str(v);
      const auto vlow = al_string_downcase(vraw);
      const auto pbase = xar_pascal_base_for(vraw, cases);
      const auto key = al_if(al_is_null(mod_pfx), [&]() { return vlow; }, [&]() { return al_cat(mod_pfx, "/", vlow); });
      const auto st00 = al_put(al_put(al_put(al_put(stbl, key, nullptr), al_cat("__adt_", key), tlow), al_cat("__adt_self_", key), nullptr), al_cat("__pascal_", key), pbase);
      const auto st0 = al_put(st00, al_cat((al_is_null(mod_pfx) ? "__top_type_" : "__mod_type_"), key), true);
      return xar_prescan_data_variants(tlow, al_tail(variants), st0, cases, mod_pfx);
    } else if (al_is_pair(v) && al_is_sym(al_head(v))) {
      const auto vraw = al_str(al_head(v));
      const auto vlow = al_string_downcase(vraw);
      const auto pbase = xar_pascal_base_for(vraw, cases);
      const auto fnames = xar_field_names_loop(al_tail(v), nullptr);
      const auto tkey = al_if(al_is_null(mod_pfx), [&]() { return tlow; }, [&]() { return al_cat(mod_pfx, "/", tlow); });
      const auto ttps = al_get(stbl, al_cat("__type_tparams_", tkey));
      const auto ttpset = al_if(al_is_null(ttps), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(ttps, AlMap{}); });
      const auto ftys = xar_field_tys_loop(al_tail(v), ttpset, nullptr);
      const auto sflags = xar_data_self_flags(al_tail(v), tlow, nullptr);
      const auto key = al_if(al_is_null(mod_pfx), [&]() { return vlow; }, [&]() { return al_cat(mod_pfx, "/", vlow); });
      const auto st00 = al_put(al_put(al_put(al_put(al_put(stbl, key, fnames), al_cat("__ftys_", key), ftys), al_cat("__adt_", key), tlow), al_cat("__adt_self_", key), sflags), al_cat("__pascal_", key), pbase);
      const auto st0 = al_put(st00, al_cat((al_is_null(mod_pfx) ? "__top_type_" : "__mod_type_"), key), true);
      return xar_prescan_data_variants(tlow, al_tail(variants), st0, cases, mod_pfx);
    } else {
      return xar_prescan_data_variants(tlow, al_tail(variants), stbl, cases, mod_pfx);
    }
  }
}

/// Extract the `(impl ...)` form from a prescanned impl record vector `#(form impl-mod aliases unqual)`.
[[nodiscard]] AlVal xar_impl_rec_form(auto r) {
  if (al_is_vec(r)) {
    return al_at_c<0>(r);
  } else {
    return r;
  }
}

/// Extract the enclosing inline module name (or `nil`) from a prescanned impl record.
[[nodiscard]] AlVal xar_impl_rec_mod(auto r) {
  if (al_is_vec(r)) {
    return al_at_c<1>(r);
  } else {
    return nullptr;
  }
}

/// Extract the import-alias map from a prescanned impl record.
[[nodiscard]] AlVal xar_impl_rec_al(auto r) {
  if (al_is_vec(r)) {
    return al_at_c<2>(r);
  } else {
    return AlMap{};
  }
}

/// Extract the unqualified-import map from a prescanned impl record.
[[nodiscard]] AlVal xar_impl_rec_uq(auto r) {
  if (al_is_vec(r)) {
    return al_at_c<3>(r);
  } else {
    return AlMap{};
  }
}

/// Rebuild a scope env matching the module and import scope where impl record `r` was written.
[[nodiscard]] AlVal xar_impl_rec_env(auto r, auto env) {
  return std::vector<AlVal>{
    AlMap{},
    AlMap{},
    xar_env_kw(env),
    xar_impl_rec_mod(r),
    xar_impl_rec_al(r),
    xar_impl_rec_uq(r),
  };
}

/// Extract alias (`__al_*`) or unqualified-import (`__uq_*`) submaps from a prescan `mod-ctx` map.
[[nodiscard]] AlVal xar_ctx_extract_pfx_loop(auto ks, auto mod_ctx, std::string pfx, int64_t plen, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xar_ctx_extract_pfx_loop(
      al_tail(ks),
      mod_ctx,
      pfx,
      plen,
      al_if(((al_len(k) > plen) && al_equal(al_sub(k, int64_t{0}, plen), pfx)), [&]() { return al_put(acc, al_sub(k, plen, al_len(k)), al_get(mod_ctx, k)); }, [&]() { return acc; })
    );
  }
}

/// Extract the alias map (`alias -> mod`) from a prescan `mod-ctx`.
[[nodiscard]] AlVal xar_ctx_aliases(auto mod_ctx) {
  if (al_is_null(mod_ctx)) {
    return AlMap{};
  } else {
    return xar_ctx_extract_pfx_loop(al_map_keys(mod_ctx), mod_ctx, "__al_", int64_t{5}, AlMap{});
  }
}

/// Extract the unqualified-import map (`sym -> mod`) from a prescan `mod-ctx`.
[[nodiscard]] AlVal xar_ctx_unqual(auto mod_ctx) {
  if (al_is_null(mod_ctx)) {
    return AlMap{};
  } else {
    return xar_ctx_extract_pfx_loop(al_map_keys(mod_ctx), mod_ctx, "__uq_", int64_t{5}, AlMap{});
  }
}

/// Resolve a surface trait name (`Ord`, `m/Ord`, `o/Ord`, or a bare slash-containing trait `|S/a|`) to its canonical key.
[[nodiscard]] std::string xar_resolve_trait_key_raw(std::string traw, auto curmod, auto aliases, auto unqual, auto stbl) {
  const auto low = al_string_downcase(traw);
  const auto uq_m = al_if(al_is_null(unqual), [&]() { return nullptr; }, [&]() { return al_get(unqual, low); });
  if ((!al_is_null(curmod)) &&
    (!al_is_null(stbl)) &&
    al_has(stbl, al_cat("__trait_", curmod, "/", low))) {
    return al_cat(curmod, "/", low);
  } else if ((!al_is_null(uq_m)) &&
    (!al_is_null(stbl)) &&
    al_has(stbl, al_cat("__trait_", uq_m, "/", low))) {
    return al_cat(uq_m, "/", low);
  } else if ((!al_is_null(stbl)) && al_has(stbl, al_cat("__trait_", low))) {
    return low;
  } else {
    const auto n = al_len(traw);
    const auto fsl = al_bytes_find_byte(traw, int64_t{0}, int64_t{47});
    const auto sl = xar_last_slash_loop(traw, int64_t{0}, n, int64_t{-1});
    if ((fsl > int64_t{0}) &&
      (al_fx_add(fsl, int64_t{1}) < n) &&
      (!al_is_null(stbl)) &&
      al_truthy([&]() -> AlVal {
        const auto pfx0 = al_string_downcase(al_sub(traw, int64_t{0}, fsl));
        const auto mem0 = al_string_downcase(al_sub(traw, al_fx_add(fsl, int64_t{1}), n));
        const auto tm0 = al_if(al_is_null(aliases), [&]() { return pfx0; }, [&]() { return al_map_get_or(aliases, pfx0, pfx0); });
        return al_has(stbl, al_cat("__trait_", tm0, "/", mem0));
      }())) {
      const auto pfx0 = al_string_downcase(al_sub(traw, int64_t{0}, fsl));
      const auto mem0 = al_string_downcase(al_sub(traw, al_fx_add(fsl, int64_t{1}), n));
      const auto tm0 = al_if(al_is_null(aliases), [&]() { return pfx0; }, [&]() { return al_map_get_or(aliases, pfx0, pfx0); });
      return al_cat(tm0, "/", mem0);
    } else if ((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < n)) {
      const auto pfx = al_string_downcase(al_sub(traw, int64_t{0}, sl));
      const auto mem = al_string_downcase(al_sub(traw, al_fx_add(sl, int64_t{1}), n));
      const auto tm = al_if(al_is_null(aliases), [&]() { return pfx; }, [&]() { return al_map_get_or(aliases, pfx, pfx); });
      return al_cat(tm, "/", mem);
    } else if ((!al_is_null(uq_m)) && (!al_is_null(stbl)) && al_truthy(xar_inline_mod_p(uq_m, stbl))) {
      return al_cat(uq_m, "/", low);
    } else {
      return low;
    }
  }
}

/// Resolve a surface trait name in a rendering scope `env` to its canonical trait key.
[[nodiscard]] std::string xar_resolve_trait_key_env(std::string traw, auto env, auto stbl) {
  if (al_is_null(env)) {
    return xar_resolve_trait_key_raw(traw, nullptr, nullptr, nullptr, stbl);
  } else {
    return xar_resolve_trait_key_raw(
      traw,
      xar_env_curmod(env),
      xar_env_aliases(env),
      xar_env_unqual(env),
      stbl
    );
  }
}

/// Resolve a surface trait name in a prescan `mod-ctx` to its canonical trait key.
[[nodiscard]] std::string xar_resolve_trait_key_ctx(std::string traw, auto mod_ctx, auto stbl) {
  if (al_is_null(mod_ctx)) {
    return xar_resolve_trait_key_raw(traw, nullptr, nullptr, nullptr, stbl);
  } else {
    const auto low = al_string_downcase(traw);
    const auto cm = al_get(mod_ctx, "__curmod");
    const auto uq_m = al_get(mod_ctx, al_cat("__uq_", low));
    if ((!al_is_null(cm)) && (!al_is_null(stbl)) && al_has(stbl, al_cat("__trait_", cm, "/", low))) {
      return al_cat(cm, "/", low);
    } else if ((!al_is_null(uq_m)) &&
      (!al_is_null(stbl)) &&
      al_has(stbl, al_cat("__trait_", uq_m, "/", low))) {
      return al_cat(uq_m, "/", low);
    } else if ((!al_is_null(stbl)) && al_has(stbl, al_cat("__trait_", low))) {
      return low;
    } else {
      const auto n = al_len(traw);
      const auto fsl = al_bytes_find_byte(traw, int64_t{0}, int64_t{47});
      const auto sl = xar_last_slash_loop(traw, int64_t{0}, n, int64_t{-1});
      if ((fsl > int64_t{0}) &&
        (al_fx_add(fsl, int64_t{1}) < n) &&
        (!al_is_null(stbl)) &&
        al_truthy([&]() -> AlVal {
          const auto pfx0 = al_string_downcase(al_sub(traw, int64_t{0}, fsl));
          const auto mem0 = al_string_downcase(al_sub(traw, al_fx_add(fsl, int64_t{1}), n));
          const auto tm0 = al_map_get_or(mod_ctx, al_cat("__al_", pfx0), pfx0);
          return al_has(stbl, al_cat("__trait_", tm0, "/", mem0));
        }())) {
        const auto pfx0 = al_string_downcase(al_sub(traw, int64_t{0}, fsl));
        const auto mem0 = al_string_downcase(al_sub(traw, al_fx_add(fsl, int64_t{1}), n));
        const auto tm0 = al_map_get_or(mod_ctx, al_cat("__al_", pfx0), pfx0);
        return al_cat(tm0, "/", mem0);
      } else if ((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < n)) {
        const auto pfx = al_string_downcase(al_sub(traw, int64_t{0}, sl));
        const auto mem = al_string_downcase(al_sub(traw, al_fx_add(sl, int64_t{1}), n));
        const auto tm = al_map_get_or(mod_ctx, al_cat("__al_", pfx), pfx);
        return al_cat(tm, "/", mem);
      } else if ((!al_is_null(uq_m)) && (!al_is_null(stbl)) && al_truthy(xar_inline_mod_p(uq_m, stbl))) {
        return al_cat(uq_m, "/", low);
      } else {
        return low;
      }
    }
  }
}

/// Resolve a surface method call head (`cmp`, `m/cmp`, `o/cmp`, or a bare slash method) to `(values canonical-trait-key bare-method-low)`.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_method_trait_in(std::string raw, auto env, auto stbl) {
  if (al_is_null(stbl)) {
    return std::make_tuple(nullptr, al_string_downcase(raw));
  } else {
    const auto low = al_string_downcase(raw);
    const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
    const auto uq = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_unqual(env); });
    const auto tm_uq = al_if(al_is_null(uq), [&]() { return nullptr; }, [&]() { return al_get(uq, low); });
    const auto hit_cm = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__trait_of_", cm, "/", low)); });
    const auto hit_uq = al_if(al_is_null(tm_uq), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__trait_of_", tm_uq, "/", low)); });
    const auto hit_top = al_get(stbl, al_cat("__trait_of_", low));
    if (!al_is_null(hit_cm)) {
      return std::make_tuple(hit_cm, low);
    } else if (!al_is_null(hit_uq)) {
      return std::make_tuple(hit_uq, low);
    } else if (!al_is_null(hit_top)) {
      return std::make_tuple(hit_top, low);
    } else {
      const auto n = al_len(raw);
      const auto fsl = ((al_equal(raw, "/") || al_equal(raw, "fx/") || al_equal(raw, "f64/")) ? int64_t{-1} : al_bytes_find_byte(raw, int64_t{0}, int64_t{47}));
      const auto sl = al_if((al_equal(raw, "/") || al_equal(raw, "fx/") || al_equal(raw, "f64/")), [&]() { return int64_t{-1}; }, [&]() { return xar_last_slash_loop(raw, int64_t{0}, n, int64_t{-1}); });
      const auto al = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_aliases(env); });
      if ((fsl > int64_t{0}) &&
        (al_fx_add(fsl, int64_t{1}) < n) &&
        al_truthy([&]() -> AlVal {
          const auto pfx0 = al_string_downcase(al_sub(raw, int64_t{0}, fsl));
          const auto mem0 = al_string_downcase(al_sub(raw, al_fx_add(fsl, int64_t{1}), n));
          const auto tm0 = al_if(al_is_null(al), [&]() { return pfx0; }, [&]() { return al_map_get_or(al, pfx0, pfx0); });
          return (!(al_is_null(al_get(stbl, al_cat("__trait_of_", tm0, "/", mem0)))));
        }())) {
        const auto pfx0 = al_string_downcase(al_sub(raw, int64_t{0}, fsl));
        const auto mem0 = al_string_downcase(al_sub(raw, al_fx_add(fsl, int64_t{1}), n));
        const auto tm0 = al_if(al_is_null(al), [&]() { return pfx0; }, [&]() { return al_map_get_or(al, pfx0, pfx0); });
        return std::make_tuple(al_get(stbl, al_cat("__trait_of_", tm0, "/", mem0)), mem0);
      } else if ((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < n)) {
        const auto pfx = al_string_downcase(al_sub(raw, int64_t{0}, sl));
        const auto mem = al_string_downcase(al_sub(raw, al_fx_add(sl, int64_t{1}), n));
        const auto tm = al_if(al_is_null(al), [&]() { return pfx; }, [&]() { return al_map_get_or(al, pfx, pfx); });
        return std::make_tuple(al_get(stbl, al_cat("__trait_of_", tm, "/", mem)), mem);
      } else {
        return std::make_tuple(nullptr, low);
      }
    }
  }
}

/// Record each trait method's owning canonical trait key, module def entry, and lowercased name list.
[[nodiscard]] AlVal xar_prescan_trait_methods(std::string tkey, auto mod_pfx, auto ms, auto stbl, auto macc) {
  if (al_is_null(ms)) {
    return al_put(stbl, al_cat("__trait_methods_", tkey), al_reverse(macc));
  } else {
    const auto mlow = al_string_downcase(al_str(al_head(al_head(ms))));
    const auto mkey = al_if(al_is_null(mod_pfx), [&]() { return mlow; }, [&]() { return al_cat(mod_pfx, "/", mlow); });
    const auto k = al_cat("__trait_of_", mkey);
    const auto s1 = al_if(al_has(stbl, k), [&]() { return stbl; }, [&]() { return al_put(stbl, k, tkey); });
    const auto s2 = xar_mod_put_def(s1, mod_pfx, mlow);
    return xar_prescan_trait_methods(tkey, mod_pfx, al_tail(ms), s2, al_cons(mlow, macc));
  }
}

/// Register a Wave-T9C `trait` declaration under its canonical key (`ord` or `m/ord`), its PascalCase
/// base, its method index, and its enclosing module's definition table.
[[nodiscard]] AlVal xar_prescan_trait(auto f, auto stbl, auto cases, auto mod_pfx) {
  const auto [traw, _tv] = xar_trait_hdr(f);
  const auto tlow = al_string_downcase(traw);
  const auto tkey = al_if(al_is_null(mod_pfx), [&]() { return tlow; }, [&]() { return al_cat(mod_pfx, "/", tlow); });
  const auto s0 = al_put(al_put(al_put(al_put(al_put(al_put(xar_mod_put_def(stbl, mod_pfx, tlow), al_cat("__trait_", tkey), f), al_cat("__trait_pascal_", tkey), xar_pascal_base_for(traw, cases)), al_cat("__trait_mod_", tkey), al_if(al_is_null(mod_pfx), [&]() { return ""; }, [&]() { return mod_pfx; })), al_cat("__trait_base_", tkey), tlow), "__has_traits", true), "__has_trait_decl", true);
  const auto syn = xar_trait_synth_names(f);
  const auto s1 = al_if(al_is_null(syn), [&]() { return s0; }, [&]() { return al_put(s0, "__synth_defs", xar_rev_set_add(syn, al_map_get_or(s0, "__synth_defs", AlMap{}))); });
  return xar_prescan_trait_methods(
    tkey,
    mod_pfx,
    xar_trait_methods(f),
    xar_t15_register_projections(f, tkey, s1),
    nullptr
  );
}

/// Add every string of a list to a set map, the shape `__synth_defs` keeps its names in.
// local
[[nodiscard]] AlVal xar_rev_set_add(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    return xar_rev_set_add(al_tail(xs), al_put(m, al_head(xs), true));
  }
}

/// Add a list of lowercased method names into an inline module's export map `exps`.
[[nodiscard]] AlVal xar_put_exp_list(auto ms, auto exps) {
  if (al_is_null(ms)) {
    return exps;
  } else {
    return xar_put_exp_list(al_tail(ms), al_put(exps, al_head(ms), true));
  }
}

/// Extend `__mod_exps_<mpfx>` with the methods of every exported trait declared in `mpfx`, matching
/// the compiler rule that `(export Ord)` exports `Ord`'s methods with it.
[[nodiscard]] AlVal xar_prescan_expand_trait_exps_loop(auto ks, std::string mpfx, auto stbl, auto exps) {
  if (al_is_null(ks)) {
    return exps;
  } else {
    const auto ms = al_get(stbl, al_cat("__trait_methods_", mpfx, "/", al_head(ks)));
    return xar_prescan_expand_trait_exps_loop(
      al_tail(ks),
      mpfx,
      stbl,
      al_if(al_is_null(ms), [&]() { return exps; }, [&]() { return xar_put_exp_list(ms, exps); })
    );
  }
}

/// Apply trait-method export expansion to `__mod_exps_<mpfx>` after a module body finishes Pass 1.
[[nodiscard]] AlVal xar_prescan_expand_trait_exps(auto stbl, std::string mpfx) {
  const auto exps = al_get(stbl, al_cat("__mod_exps_", mpfx));
  if (al_is_null(exps)) {
    return stbl;
  } else {
    return al_put(stbl, al_cat("__mod_exps_", mpfx), xar_prescan_expand_trait_exps_loop(al_map_keys(exps), mpfx, stbl, exps));
  }
}

/// Register the per-impl function names an impl expands into, so module-scope resolution and name
/// mangling treat them exactly like hand-written top-level definitions.
[[nodiscard]] AlVal xar_prescan_impl_names(auto ds, auto stbl, auto mod_pfx) {
  if (al_is_null(ds)) {
    return stbl;
  } else {
    const auto [_fs, fraw, _tps] = xar_split_fn_hdr(al_head(al_tail(al_head(ds))));
    return xar_prescan_impl_names(
      al_tail(ds),
      xar_mod_put_def(stbl, mod_pfx, al_string_downcase(fraw)),
      mod_pfx
    );
  }
}

/// Append one `impl` record (carrying its source module and import context) to its canonical trait's
/// implementation list, mark the synthesized default stubs it inherits, and register its expanded
/// member names in `mod-pfx`.
[[nodiscard]] AlVal xar_prescan_impl_ctx(auto f, auto stbl, auto mod_ctx, auto mod_pfx) {
  const auto [traw, ty] = xar_impl_hdr(f);
  const auto tkey = xar_resolve_trait_key_ctx(traw, mod_ctx, stbl);
  const auto k = al_cat("__impls_", tkey);
  const auto prev = al_map_get_or(stbl, k, nullptr);
  const auto rec = std::vector<AlVal>{f, mod_pfx, xar_ctx_aliases(mod_ctx), xar_ctx_unqual(mod_ctx)};
  const auto s0 = al_put(al_put(stbl, k, xar_append_fast(prev, al_list(rec))), "__has_traits", true);
  const auto s1 = xar_mark_stub_defs(
    xar_impl_default_stub_lows(f),
    xar_impl_base_raw_in(tkey, mod_pfx, ty),
    s0
  );
  return xar_prescan_impl_names(xar_impl_renamed_members_in(f, tkey, mod_pfx), s1, mod_pfx);
}

/// Record the expanded names of an impl's synthesized default stubs (`ord-i64-le`) under
/// `__stub_def_<name>`, so annotations can leave them out.
// local
[[nodiscard]] AlVal xar_mark_stub_defs(auto lows, std::string base, auto stbl) {
  if (al_is_null(lows)) {
    return stbl;
  } else {
    return xar_mark_stub_defs(
      al_tail(lows),
      base,
      al_put(stbl, al_cat("__stub_def_", base, "-", al_head(lows)), true)
    );
  }
}

/// Trait declaration form registered under a canonical trait key (`"ord"` or `"m/ord"`), or `nil`.
[[nodiscard]] AlVal xar_trait_form_of(auto tkey, auto stbl) {
  if (al_is_null(stbl)) {
    return nullptr;
  } else {
    return al_get(stbl, al_cat("__trait_", tkey));
  }
}

/// Impl records `#(form impl-mod aliases unqual)` registered for a canonical trait key, in source order.
[[nodiscard]] AlVal xar_trait_impl_recs(auto tkey, auto stbl) {
  if (al_is_null(stbl)) {
    return nullptr;
  } else {
    return al_map_get_or(stbl, al_cat("__impls_", tkey), nullptr);
  }
}

/// Impl AST forms registered for a canonical trait key, in source order.
[[nodiscard]] AlVal xar_trait_impls(auto tkey, auto stbl) {
  return xar_map_list(
    xar_trait_impl_recs(tkey, stbl),
    [=](auto r) -> AlVal {
      return xar_impl_rec_form(r);
    }
  );
}

/// True when `(f, impl-mod)` is the last registered impl record in `recs`.
[[nodiscard]] bool xar_impl_is_last_rec_p(auto f, auto impl_mod, auto recs) {
  if (al_is_null(recs)) {
    return true;
  } else if (al_is_null(al_tail(recs))) {
    return (al_equal(f, xar_impl_rec_form(al_head(recs))) &&
      al_equal(impl_mod, xar_impl_rec_mod(al_head(recs))));
  } else {
    return xar_impl_is_last_rec_p(f, impl_mod, al_tail(recs));
  }
}

/// Accept a `struct`/`type`/`data` header that is a bare name symbol or a `(Name tparam ...)` list.
// local
[[nodiscard]] bool xar_core_m_type_hdr_p(auto hdr) {
  return (al_is_sym(hdr) || (al_is_pair(hdr) && al_is_sym(al_head(hdr))));
}

/// True when `(f, impl-mod)` is the last impl record in `recs` that belongs to module `want-mod`.
[[nodiscard]] bool xar_impl_is_last_in_mod_p(auto f, auto impl_mod, auto want_mod, auto recs) {
  const auto in_mod = xar_filter(
    recs,
    [=](auto r) -> AlVal {
      return al_equal(xar_impl_rec_mod(r), want_mod);
    }
  );
  return ((!al_is_null(in_mod)) && xar_impl_is_last_rec_p(f, impl_mod, in_mod));
}

/// True when `recs` contains at least one impl record written inside `want-mod`.
[[nodiscard]] bool xar_trait_has_impl_in_mod_p(auto want_mod, auto recs) {
  return (!(al_is_null(xar_filter(
    recs,
    [=](auto r) -> AlVal {
      return al_equal(xar_impl_rec_mod(r), want_mod);
    }
  ))));
}

/// Lowercased canonical trait key declaring a method key (`"cmp"` or `"m/cmp"`), or `nil`.
[[nodiscard]] AlVal xar_method_trait(auto mkey, auto stbl) {
  if (al_is_null(stbl)) {
    return nullptr;
  } else {
    return al_get(stbl, al_cat("__trait_of_", mkey));
  }
}

/// Enclosing inline module of canonical trait key `tkey` (nil for top-level traits, even when the trait name contains `/`).
[[nodiscard]] AlVal xar_trait_key_mod(std::string tkey, auto stbl) {
  if ((!al_is_null(stbl)) && al_has(stbl, al_cat("__trait_mod_", tkey))) {
    const auto m = al_get(stbl, al_cat("__trait_mod_", tkey));
    if (al_equal(m, "")) {
      return nullptr;
    } else {
      return m;
    }
  } else {
    return xar_key_mod(tkey);
  }
}

/// Unqualified base name of canonical trait key `tkey`, preserving literal `/` inside a declared trait name.
[[nodiscard]] std::string xar_trait_key_base(std::string tkey, auto stbl) {
  if ((!al_is_null(stbl)) && al_has(stbl, al_cat("__trait_base_", tkey))) {
    return al_narrow<std::string>(al_get(stbl, al_cat("__trait_base_", tkey)));
  } else {
    return xar_key_base(tkey);
  }
}

/// True when a trait `tkey` may own the monomorphic forwarder of method `mlow` in its declaring module:
/// that module must not define `mlow` as an ordinary function, and no earlier trait in that module
/// may declare the same method.
[[nodiscard]] bool xar_trait_owns_method_p(std::string tkey, std::string mlow, auto stbl) {
  const auto tmod = xar_trait_key_mod(tkey, stbl);
  const auto mkey = al_if(al_is_null(tmod), [&]() { return mlow; }, [&]() { return al_cat(tmod, "/", mlow); });
  return ((!(al_has(stbl, al_cat("__def_name_", mkey)))) &&
    al_truthy([&]() -> AlVal {
      const auto owner = xar_method_trait(mkey, stbl);
      return (al_is_null(owner) || al_equal(owner, tkey));
    }()));
}

/// Rendered trait name for a target identifier namespace, honoring module qualification in Py/JS
/// (`M__Ord`), TS (`Ord` / `m.Ord`), and Rust (`Ord` / `crate::m::Ord` / `crate::Ord`).
[[nodiscard]] std::string xar_trait_pascal_in(std::string traw, auto env, auto stbl, auto kw, std::string lang) {
  const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
  const auto tmod = xar_trait_key_mod(tkey, stbl);
  const auto tbase = xar_trait_key_base(tkey, stbl);
  const auto hit = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__trait_pascal_", tkey)); });
  const auto pbase = xar_fix_ident_head(
    al_if(al_is_null(hit), [&]() { return xar_pascal_loop(tbase, int64_t{0}, al_len(tbase), true, nullptr); }, [&]() { return hit; }),
    kw
  );
  const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
  if (al_is_null(tmod) && al_equal(lang, "rust") && (!al_is_null(cm))) {
    return al_cat("crate::", pbase);
  } else if (al_is_null(tmod)) {
    return pbase;
  } else if (al_truthy(xar_str_eq2(lang, "py", "js"))) {
    return xar_fix_ident_head(al_cat(xar_mod_pascal_pfx(tmod, kw), "__", pbase), kw);
  } else if (al_equal(lang, "ts")) {
    if (al_equal(cm, tmod)) {
      return pbase;
    } else {
      return al_cat(xar_fmt_mod_path(tmod, "ts", kw), ".", pbase);
    }
  } else if (al_equal(lang, "rust")) {
    if (al_equal(cm, tmod)) {
      return pbase;
    } else {
      return al_cat("crate::", xar_fmt_mod_path(tmod, "rust", kw), "::", pbase);
    }
  } else {
    return pbase;
  }
}

/// Rendered trait name without module scope (falls back to raw spelling for external traits).
[[nodiscard]] std::string xar_trait_pascal(auto traw, auto stbl, auto kw) {
  const auto tlow = al_string_downcase(traw);
  const auto hit = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__trait_pascal_", tlow)); });
  return xar_fix_ident_head(
    al_if(al_is_null(hit), [&]() { return xar_pascal_loop(traw, int64_t{0}, al_len(traw), true, nullptr); }, [&]() { return hit; }),
    kw
  );
}

/// First pre-scan pass registering inline modules, exports, defs, `struct`/`data` headers, type
/// parameters, and ADT variants.
[[nodiscard]] AlVal xar_prescan_type_hdrs_loop(auto forms, auto stbl, auto cases, auto mod_pfx) {
  if (!al_is_pair(forms)) {
    return stbl;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xar_prescan_type_hdrs_loop(rem, stbl, cases, mod_pfx);
    } else {
      const auto hn = al_str(al_head(f));
      if (al_equal(hn, "module") && al_is_pair(al_tail(f)) && al_is_sym(al_head(al_tail(f)))) {
        const auto mpfx = al_string_downcase(al_str(al_head(al_tail(f))));
        const auto mroot = al_head(xar_split_dot_loop(mpfx, int64_t{0}, al_len(mpfx), int64_t{0}, nullptr));
        const auto s0 = al_put(al_put(stbl, al_cat("__inline_mod_", mpfx), true), al_cat("__inline_mod_root_", mroot), true);
        const auto s1 = xar_prescan_type_hdrs_loop(al_tail(al_tail(f)), s0, cases, mpfx);
        const auto s2 = xar_prescan_expand_trait_exps(s1, mpfx);
        return xar_prescan_type_hdrs_loop(rem, s2, cases, mod_pfx);
      } else if (al_equal(hn, "export") && (!al_is_null(mod_pfx))) {
        return xar_prescan_type_hdrs_loop(
          rem,
          xar_prescan_mod_exps(al_tail(f), stbl, mod_pfx),
          cases,
          mod_pfx
        );
      } else if (al_truthy(xar_trait_form_p(f))) {
        return xar_prescan_type_hdrs_loop(
          rem,
          xar_prescan_trait(f, stbl, cases, mod_pfx),
          cases,
          mod_pfx
        );
      } else if (al_truthy(xar_impl_form_p(f))) {
        return xar_prescan_type_hdrs_loop(rem, al_put(stbl, "__has_traits", true), cases, mod_pfx);
      } else if ((al_equal(hn, "defun") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "def") ||
          al_equal(hn, "def-")) &&
        al_is_pair(al_tail(f)) &&
        al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
        const auto [_fsym, fraw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
        const auto low = al_string_downcase(fraw);
        const auto dkey = al_if(al_is_null(mod_pfx), [&]() { return low; }, [&]() { return al_cat(mod_pfx, "/", low); });
        return xar_prescan_type_hdrs_loop(
          rem,
          al_put(xar_mod_put_def(stbl, mod_pfx, low), al_cat("__def_name_", dkey), true),
          cases,
          mod_pfx
        );
      } else if (al_equal(hn, "type") &&
        al_is_pair(al_tail(f)) &&
        al_is_pair(al_tail(al_tail(f))) &&
        xar_core_m_type_hdr_p(al_head(al_tail(f)))) {
        const auto [_tsym, traw, tps] = xar_split_type_hdr(al_head(al_tail(f)));
        const auto tlow = al_string_downcase(traw);
        const auto tpbase = xar_pascal_base_for(traw, cases);
        const auto key = al_if(al_is_null(mod_pfx), [&]() { return tlow; }, [&]() { return al_cat(mod_pfx, "/", tlow); });
        const auto st00 = al_put(al_put(al_put(stbl, al_cat("__type_", key), true), al_cat("__pascal_", key), tpbase), "__has_type_alias", true);
        const auto st0a = al_put(st00, al_cat((al_is_null(mod_pfx) ? "__top_type_" : "__mod_type_"), key), true);
        const auto st0 = al_if(al_is_null(tps), [&]() { return al_put(st0a, al_cat("__type_target_", key), al_head(al_tail(al_tail(f)))); }, [&]() { return st0a; });
        const auto st1 = al_if(al_is_null(tps), [&]() { return st0; }, [&]() { return al_put(st0, al_cat("__type_tparams_", key), tps); });
        const auto st2 = xar_mod_put_def(st1, mod_pfx, tlow);
        return xar_prescan_type_hdrs_loop(rem, st2, cases, mod_pfx);
      } else if (al_truthy(xar_t21a_newtype_form_p(f))) {
        return xar_prescan_type_hdrs_loop(
          rem,
          xar_t21a_prescan_newtype(f, stbl, cases, mod_pfx),
          cases,
          mod_pfx
        );
      } else if (al_truthy(xar_str_eq2(hn, "defstruct", "struct")) &&
        al_is_pair(al_tail(f)) &&
        xar_core_m_type_hdr_p(al_head(al_tail(f)))) {
        const auto [_ssym, sname, tps] = xar_split_type_hdr(al_head(al_tail(f)));
        const auto slow = al_string_downcase(sname);
        const auto pbase = xar_pascal_base_for(sname, cases);
        const auto key = al_if(al_is_null(mod_pfx), [&]() { return slow; }, [&]() { return al_cat(mod_pfx, "/", slow); });
        const auto st00 = al_put(al_put(al_put(stbl, al_cat("__type_", key), true), al_cat("__is_struct_", key), true), al_cat("__pascal_", key), pbase);
        const auto st0 = al_put(st00, al_cat((al_is_null(mod_pfx) ? "__top_type_" : "__mod_type_"), key), true);
        const auto st1 = al_if(al_is_null(tps), [&]() { return st0; }, [&]() { return xar_add_tparams_map(tps, al_put(st0, al_cat("__type_tparams_", key), tps)); });
        const auto st2 = xar_mod_put_def(
          xar_mod_put_def(xar_mod_put_def(st1, mod_pfx, slow), mod_pfx, al_cat("make-", slow)),
          mod_pfx,
          al_cat(slow, "-p")
        );
        return xar_prescan_type_hdrs_loop(rem, st2, cases, mod_pfx);
      } else if (al_equal(hn, "data") &&
        al_is_pair(al_tail(f)) &&
        xar_core_m_type_hdr_p(al_head(al_tail(f)))) {
        const auto [_tsym, traw, tps] = xar_split_type_hdr(al_head(al_tail(f)));
        const auto tlow = al_string_downcase(traw);
        const auto tpbase = xar_pascal_base_for(traw, cases);
        const auto dtag = xar_data_pick_dtag(al_tail(al_tail(f)));
        const auto vraws = xar_data_var_raws(al_tail(al_tail(f)), nullptr);
        const auto key = al_if(al_is_null(mod_pfx), [&]() { return tlow; }, [&]() { return al_cat(mod_pfx, "/", tlow); });
        const auto st00 = al_put(al_put(al_put(al_put(stbl, al_cat("__type_", key), true), al_cat("__adt_dtag_", key), dtag), al_cat("__adt_vraws_", key), vraws), al_cat("__pascal_", key), tpbase);
        const auto st0 = al_put(st00, al_cat((al_is_null(mod_pfx) ? "__top_type_" : "__mod_type_"), key), true);
        const auto st1 = al_if(al_is_null(tps), [&]() { return st0; }, [&]() { return xar_add_tparams_map(tps, al_put(st0, al_cat("__type_tparams_", key), tps)); });
        const auto st2 = xar_mod_put_def(xar_mod_put_def(st1, mod_pfx, tlow), mod_pfx, al_cat(tlow, "-p"));
        const auto md0 = al_if(al_is_null(mod_pfx), [&]() { return AlMap{}; }, [&]() { return al_map_get_or(st2, al_cat("__mod_defs_", mod_pfx), AlMap{}); });
        const auto md1 = xar_mod_add_data_var_defs(md0, al_tail(al_tail(f)));
        const auto st3 = al_if(al_is_null(mod_pfx), [&]() { return st2; }, [&]() { return al_put(st2, al_cat("__mod_defs_", mod_pfx), md1); });
        const auto st4 = xar_prescan_data_variants(tlow, al_tail(al_tail(f)), st3, cases, mod_pfx);
        return xar_prescan_type_hdrs_loop(rem, al_put(st4, "__has_adt", true), cases, mod_pfx);
      } else {
        return xar_prescan_type_hdrs_loop(rem, stbl, cases, mod_pfx);
      }
    }
  }
}

/// Create a module-resolution context map seeded with the current inline module name (if any).
[[nodiscard]] AlVal xar_mod_ctx_empty(auto curmod) {
  if (al_is_null(curmod)) {
    return AlMap{};
  } else {
    return al_put(AlMap{}, "__curmod", curmod);
  }
}

/// Bind explicitly listed `:only` imported symbols to their source module in a pre-scan module
/// context.
[[nodiscard]] AlVal xar_mod_ctx_add_only(auto ctx, auto tm, auto xs) {
  if (al_is_null(xs)) {
    return ctx;
  } else if (al_is_pair(xs)) {
    return xar_mod_ctx_add_only(
      al_put(ctx, al_cat("__uq_", al_string_downcase(al_str(al_head(xs)))), tm),
      tm,
      al_tail(xs)
    );
  } else {
    return ctx;
  }
}

/// Bind all exported or defined symbols of an imported inline module into a pre-scan module context.
[[nodiscard]] AlVal xar_mod_ctx_add_all_mod(auto ctx, auto tm, auto mdefs) {
  if (al_is_null(mdefs)) {
    return ctx;
  } else {
    return xar_mod_ctx_add_only_keys(ctx, tm, al_map_keys(mdefs));
  }
}

/// Tail-recursively register a list of lowercased member keys as unqualified imports from a target
/// module.
[[nodiscard]] AlVal xar_mod_ctx_add_only_keys(auto ctx, auto tm, auto ks) {
  if (al_is_null(ks)) {
    return ctx;
  } else {
    return xar_mod_ctx_add_only_keys(
      al_put(ctx, al_cat("__uq_", al_head(ks)), tm),
      tm,
      al_tail(ks)
    );
  }
}

/// Update a pre-scan module context with an `(import ...)` form's alias (`:as`), `:only` filter, or
/// whole-module exports.
[[nodiscard]] AlVal xar_mod_ctx_apply_import(auto ctx, auto f, auto stbl) {
  if (!(al_is_pair(al_tail(f)) && al_is_sym(al_head(al_tail(f))))) {
    return ctx;
  } else {
    const auto tm = al_string_downcase(al_str(al_head(al_tail(f))));
    const auto [has_al, alias, has_on, onlys] = xar_parse_import_opts(al_tail(al_tail(f)), nullptr, nullptr, nullptr, nullptr);
    const auto apfx = al_if(al_truthy(has_al), [&]() { return al_string_downcase(al_str(alias)); }, [&]() { return tm; });
    const auto c1 = al_put(ctx, al_cat("__al_", apfx), tm);
    if (al_truthy(has_al)) {
      return c1;
    } else if (al_truthy(has_on) && al_truthy(xar_proper_list_p(onlys))) {
      return xar_mod_ctx_add_only(c1, tm, onlys);
    } else {
      const auto exps = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__mod_exps_", tm)); });
      if (!al_is_null(exps)) {
        return xar_mod_ctx_add_all_mod(c1, tm, exps);
      } else {
        return xar_mod_ctx_add_all_mod(
          c1,
          tm,
          al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__mod_defs_", tm)); })
        );
      }
    }
  }
}

/// Second pre-scan pass resolving `struct` field lists (now that all type headers are known) and
/// registering struct accessors.
[[nodiscard]] AlVal xar_prescan_type_fields_loop(auto forms, auto stbl, auto mod_ctx, auto mod_pfx) {
  if (!al_is_pair(forms)) {
    return stbl;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xar_prescan_type_fields_loop(rem, stbl, mod_ctx, mod_pfx);
    } else {
      const auto hn = al_str(al_head(f));
      if (al_equal(hn, "module") && al_is_pair(al_tail(f)) && al_is_sym(al_head(al_tail(f)))) {
        const auto mpfx = al_string_downcase(al_str(al_head(al_tail(f))));
        const auto s1 = xar_prescan_type_fields_loop(al_tail(al_tail(f)), stbl, xar_mod_ctx_empty(mpfx), mpfx);
        return xar_prescan_type_fields_loop(rem, s1, mod_ctx, mod_pfx);
      } else if (al_equal(hn, "import")) {
        return xar_prescan_type_fields_loop(
          rem,
          stbl,
          xar_mod_ctx_apply_import(mod_ctx, f, stbl),
          mod_pfx
        );
      } else if (al_truthy(xar_impl_form_p(f))) {
        return xar_prescan_type_fields_loop(
          rem,
          xar_prescan_impl_ctx(f, stbl, mod_ctx, mod_pfx),
          mod_ctx,
          mod_pfx
        );
      } else if (al_truthy(xar_str_eq2(hn, "defstruct", "struct")) &&
        al_is_pair(al_tail(f)) &&
        xar_core_m_type_hdr_p(al_head(al_tail(f)))) {
        const auto [_ssym, sname, tps] = xar_split_type_hdr(al_head(al_tail(f)));
        const auto slow = al_string_downcase(sname);
        const auto tpset = xar_tparam_strs_to_set(xar_value_tparams(tps), AlMap{});
        const auto stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tps);
        const auto fields = xar_struct_fields_ctx(f, stbl_tp, tpset, mod_ctx);
        const auto fnames = xar_field_names_loop(fields, nullptr);
        const auto ftys = xar_field_tys_loop(fields, tpset, nullptr);
        const auto st0 = [&]() -> AlVal {
          if (al_is_null(mod_pfx)) {
            return al_put(al_put(al_put(stbl, sname, fnames), slow, fnames), al_cat("__ftys_", slow), ftys);
          } else {
            const auto qlow = al_cat(mod_pfx, "/", slow);
            const auto md0 = al_map_get_or(stbl, al_cat("__mod_defs_", mod_pfx), AlMap{});
            return al_put(al_put(al_put(al_put(stbl, al_cat(mod_pfx, "/", sname), fnames), qlow, fnames), al_cat("__ftys_", qlow), ftys), al_cat("__mod_defs_", mod_pfx), xar_mod_add_struct_def_names(md0, slow, fnames));
          }
        }();
        return xar_prescan_type_fields_loop(rem, st0, mod_ctx, mod_pfx);
      } else {
        return xar_prescan_type_fields_loop(rem, stbl, mod_ctx, mod_pfx);
      }
    }
  }
}

/// Extract refinement predicate expressions from typed function parameters so effect pre-scanning
/// inspects them too.
[[nodiscard]] AlVal xar_prescan_param_preds(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_is_pair(ps)) {
    const auto [_sym, _ht, _ty, hp, pred] = xar_split_typed_param(al_head(ps));
    return xar_prescan_param_preds(
      al_tail(ps),
      al_if(al_truthy(hp), [&]() { return al_cons(pred, acc); }, [&]() { return acc; })
    );
  } else {
    return al_reverse(acc);
  }
}

/// Third pre-scan pass counting functions, types, effectful definitions, and effectful primitives
/// across top-level and module bodies.
[[nodiscard]] AlVal xar_prescan_top_loop_mod(auto forms, auto df, auto st, auto ef, auto sx, auto jt, auto sp, auto pm, auto io, auto stbl, auto cases, auto mod_ctx, auto mod_pfx) {
  if (!al_is_pair(forms)) {
    return std::vector<AlVal>{df, st, ef, sx, jt, sp, pm, stbl, io};
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (!al_is_pair(f)) {
      return xar_prescan_top_loop_mod(
        rem,
        df,
        st,
        ef,
        sx,
        jt,
        sp,
        pm,
        io,
        stbl,
        cases,
        mod_ctx,
        mod_pfx
      );
    } else {
      const auto hd = al_head(f);
      if (!al_is_sym(hd)) {
        const auto [nsx, njt, nsp, npm, nio] = xar_prescan_expr_loop(al_list(f), sx, jt, sp, pm, io);
        return xar_prescan_top_loop_mod(
          rem,
          df,
          st,
          ef,
          nsx,
          njt,
          nsp,
          npm,
          nio,
          stbl,
          cases,
          mod_ctx,
          mod_pfx
        );
      } else {
        const auto hn = al_str(hd);
        if (al_equal(hn, "module") && al_is_pair(al_tail(f)) && al_is_sym(al_head(al_tail(f)))) {
          const auto mpfx = al_string_downcase(al_str(al_head(al_tail(f))));
          const auto mres = xar_prescan_top_loop_mod(
            al_tail(al_tail(f)),
            df,
            st,
            ef,
            sx,
            jt,
            sp,
            pm,
            io,
            stbl,
            cases,
            xar_mod_ctx_empty(mpfx),
            mpfx
          );
          return xar_core_m_prescan_resume(rem, mres, cases, mod_ctx, mod_pfx);
        } else if (al_equal(hn, "import")) {
          return xar_prescan_top_loop_mod(
            rem,
            df,
            st,
            ef,
            sx,
            jt,
            sp,
            pm,
            io,
            stbl,
            cases,
            xar_mod_ctx_apply_import(mod_ctx, f, stbl),
            mod_pfx
          );
        } else if (al_equal(hn, "export")) {
          return xar_prescan_top_loop_mod(
            rem,
            df,
            st,
            ef,
            sx,
            jt,
            sp,
            pm,
            io,
            stbl,
            cases,
            mod_ctx,
            mod_pfx
          );
        } else if (al_truthy(xar_trait_form_p(f))) {
          return xar_prescan_top_loop_mod(
            rem,
            df,
            st,
            ef,
            sx,
            jt,
            sp,
            pm,
            io,
            stbl,
            cases,
            mod_ctx,
            mod_pfx
          );
        } else if (al_truthy(xar_impl_form_p(f))) {
          const auto [traw, _ty] = xar_impl_hdr(f);
          const auto tkey = xar_resolve_trait_key_ctx(traw, mod_ctx, stbl);
          const auto mres = xar_prescan_top_loop_mod(
            xar_impl_renamed_members_in(f, tkey, mod_pfx),
            df,
            st,
            ef,
            sx,
            jt,
            sp,
            pm,
            io,
            stbl,
            cases,
            mod_ctx,
            mod_pfx
          );
          return xar_core_m_prescan_resume(rem, mres, cases, mod_ctx, mod_pfx);
        } else if (al_equal(hn, "defun") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "def") ||
          al_equal(hn, "def-")) {
          const auto tps0 = [&]() -> AlVal {
            if (al_is_pair(al_tail(f)) && al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
              const auto [_fs, _fr, ts] = xar_split_fn_hdr(al_head(al_tail(f)));
              return ts;
            } else {
              return nullptr;
            }
          }();
          const auto [tps, evars] = xar_partition_tparams(tps0);
          const auto tpset = al_if(al_is_null(tps), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(tps, AlMap{}); });
          const auto evset = al_if(al_is_null(evars), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(evars, AlMap{}); });
          const auto rest = al_if((al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))), [&]() { return al_tail(al_tail(al_tail(f))); }, [&]() { return nullptr; });
          const auto ppreds = al_if((al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))), [&]() { return xar_prescan_param_preds(al_head(al_tail(al_tail(f))), nullptr); }, [&]() { return nullptr; });
          const auto [hr, rty, hc, cs, reqs, ens, decs, body] = xar_split_defun_parts_ev(rest, evset);
          const auto [_rbase, hrp, rpred] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
            if (al_truthy(hr)) {
              return xar_split_ret_refinement_tp(rty, stbl, tpset, mod_ctx);
            } else {
              return std::make_tuple(nullptr, nullptr, nullptr);
            }
          }();
          const auto e0 = xar_push_list_rev(
            ppreds,
            xar_push_list_rev(
              reqs,
              xar_push_list_rev(ens, xar_push_list_rev(decs, xar_push_list_rev(body, nullptr)))
            )
          );
          const auto all_e = al_if(al_truthy(hrp), [&]() { return al_cons(rpred, e0); }, [&]() { return e0; });
          const auto is_eff = al_and(hc, [&]() -> AlVal { return (!al_truthy(xar_cap_spec_pure_p(cs))); });
          const auto [nsx, njt, nsp, npm, nio] = xar_prescan_expr_loop(all_e, sx, jt, sp, pm, io);
          return xar_prescan_top_loop_mod(
            rem,
            al_fx_add(df, int64_t{1}),
            st,
            al_if(al_truthy(is_eff), [&]() { return al_fx_add(ef, int64_t{1}); }, [&]() { return ef; }),
            nsx,
            njt,
            nsp,
            npm,
            nio,
            xar_t15_register_record_return(f, rty, stbl),
            cases,
            mod_ctx,
            mod_pfx
          );
        } else if (al_equal(hn, "type") && al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))) {
          return xar_prescan_top_loop_mod(
            rem,
            df,
            st,
            ef,
            sx,
            jt,
            sp,
            pm,
            io,
            stbl,
            cases,
            mod_ctx,
            mod_pfx
          );
        } else if (al_equal(hn, "defstruct") || al_equal(hn, "struct") || al_equal(hn, "data")) {
          if (al_is_pair(al_tail(f)) && xar_core_m_type_hdr_p(al_head(al_tail(f)))) {
            return xar_prescan_top_loop_mod(
              rem,
              df,
              al_fx_add(st, int64_t{1}),
              ef,
              sx,
              jt,
              sp,
              pm,
              io,
              stbl,
              cases,
              mod_ctx,
              mod_pfx
            );
          } else {
            return xar_prescan_top_loop_mod(
              rem,
              df,
              st,
              ef,
              sx,
              jt,
              sp,
              pm,
              io,
              stbl,
              cases,
              mod_ctx,
              mod_pfx
            );
          }
        } else {
          const auto [nsx, njt, nsp, npm, nio] = xar_prescan_expr_loop(al_list(f), sx, jt, sp, pm, io);
          return xar_prescan_top_loop_mod(
            rem,
            df,
            st,
            ef,
            nsx,
            njt,
            nsp,
            npm,
            nio,
            stbl,
            cases,
            mod_ctx,
            mod_pfx
          );
        }
      }
    }
  }
}

/// Continue the top-level pre-scan over REM from the counters and symbol table a nested module or
/// impl-body pre-scan returned as #(df st ef sx jt sp pm stbl io).
// local
[[nodiscard]] AlVal xar_core_m_prescan_resume(auto rem, auto mres, auto cases, auto mod_ctx, auto mod_pfx) {
  return xar_prescan_top_loop_mod(
    rem,
    al_at_c<0>(mres),
    al_at_c<1>(mres),
    al_at_c<2>(mres),
    al_at_c<3>(mres),
    al_at_c<4>(mres),
    al_at_c<5>(mres),
    al_at_c<6>(mres),
    al_at_c<8>(mres),
    al_at_c<7>(mres),
    cases,
    mod_ctx,
    mod_pfx
  );
}

/// Record every variadic `&rest` function as `__varfn_<key>` -> fixed leading parameter count, so a
/// target without variadics (Rust) can pack a call's trailing arguments into the single tail argument
/// its rendered parameter list declares.
[[nodiscard]] AlVal xar_prescan_varfns_loop(auto forms, auto stbl, auto mod_pfx) {
  if (!al_is_pair(forms)) {
    return stbl;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xar_prescan_varfns_loop(rem, stbl, mod_pfx);
    } else {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      const auto flen = xar_proper_list_len(f);
      if (al_equal(hn, "module") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
        return xar_prescan_varfns_loop(
          rem,
          xar_prescan_varfns_loop(
            al_tail(al_tail(f)),
            stbl,
            al_string_downcase(al_str(al_head(al_tail(f))))
          ),
          mod_pfx
        );
      } else if ((flen >= int64_t{3}) &&
        (al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
        const auto [_fsym, fraw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
        const auto k = xar_fn_fixed_arity(al_head(al_tail(al_tail(f))), nullptr, int64_t{0});
        const auto low = al_string_downcase(fraw);
        const auto key = al_if(al_is_null(mod_pfx), [&]() { return low; }, [&]() { return al_cat(mod_pfx, "/", low); });
        return xar_prescan_varfns_loop(
          rem,
          al_if((k >= int64_t{0}), [&]() { return al_put(stbl, al_cat("__varfn_", key), k); }, [&]() { return stbl; }),
          mod_pfx
        );
      } else {
        return xar_prescan_varfns_loop(rem, stbl, mod_pfx);
      }
    }
  }
}

/// Fixed leading parameter count of a `(lambda (... &rest tail) ...)` form, or -1 when the
/// expression is not a variadic lambda, so a target without variadic closures can pack its tail.
[[nodiscard]] AlVal xar_lambda_rest_k(auto e) {
  if (al_is_pair(e) &&
    al_is_sym(al_head(e)) &&
    (!al_is_null(al_head(e))) &&
    al_equal(al_string_downcase(al_str(al_head(e))), "lambda") &&
    al_is_pair(al_tail(e)) &&
    al_is_pair(al_head(al_tail(e)))) {
    return xar_fn_fixed_arity(al_head(al_tail(e)), nullptr, int64_t{0});
  } else {
    return int64_t{-1};
  }
}

/// Record one local binder in the `__lamvar_` table, poisoning the entry to -1 as soon as the same
/// name is bound twice with different shapes so no call site is ever packed on a guess.
[[nodiscard]] AlVal xar_prescan_lamvars_put(auto stbl, auto nm, auto k) {
  const auto key = al_cat("__lamvar_", al_string_downcase(nm));
  const auto prev = al_get(stbl, key);
  if (al_is_null(prev)) {
    return al_put(stbl, key, k);
  } else if (prev == k) {
    return stbl;
  } else {
    return al_put(stbl, key, int64_t{-1});
  }
}

/// Record every `let`/`let*`/`bind` binder, mapping a name bound to a variadic `&rest` lambda to its
/// fixed arity and poisoning every other binder of that name.
[[nodiscard]] AlVal xar_prescan_lamvars_binds(auto bs, auto stbl) {
  if (!al_is_pair(bs)) {
    return stbl;
  } else {
    const auto b = al_head(bs);
    const auto s1 = [&]() -> AlVal {
      if (al_is_pair(b) &&
        al_is_sym(al_head(b)) &&
        (!al_is_null(al_head(b))) &&
        al_is_pair(al_tail(b))) {
        return xar_prescan_lamvars_put(
          stbl,
          al_str(al_head(b)),
          xar_lambda_rest_k(al_head(al_tail(b)))
        );
      } else if (al_is_sym(b) && (!al_is_null(b))) {
        return xar_prescan_lamvars_put(stbl, al_str(b), int64_t{-1});
      } else {
        return stbl;
      }
    }();
    return xar_prescan_lamvars_binds(al_tail(bs), s1);
  }
}

/// Poison every function or lambda parameter name, since a parameter holding a closure carries no
/// statically known rest arity.
[[nodiscard]] AlVal xar_prescan_lamvars_params(auto ps, auto stbl) {
  if (!al_is_pair(ps)) {
    if (al_is_sym(ps) && (!al_is_null(ps))) {
      return xar_prescan_lamvars_put(stbl, al_str(ps), int64_t{-1});
    } else {
      return stbl;
    }
  } else {
    const auto p = al_head(ps);
    const auto nm = [&]() -> AlVal {
      if (al_is_sym(p) && (!al_is_null(p))) {
        return al_str(p);
      } else if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
        return al_str(al_head(p));
      } else {
        return nullptr;
      }
    }();
    const auto s1 = al_if(al_is_null(nm), [&]() { return stbl; }, [&]() { return xar_prescan_lamvars_put(stbl, nm, int64_t{-1}); });
    return xar_prescan_lamvars_params(al_tail(ps), s1);
  }
}

/// Push a form's children onto the pre-scan work list, skipping the improper lists the typed
/// append rejects (quoted dotted pairs reach this walk as ordinary data).
[[nodiscard]] AlVal xar_prescan_lamvars_push(auto xs, auto rem) {
  if (al_truthy(xar_proper_list_p(xs))) {
    return xar_append_fast(xs, rem);
  } else {
    return rem;
  }
}

/// Walk every form recording which local names always hold a variadic `&rest` lambda, so Rust, C++20
/// and Erlang can pack the trailing arguments of a `funcall` on such a name into the single list or
/// vector parameter their rendered closure signature declares.
[[nodiscard]] AlVal xar_prescan_lamvars_loop(auto stk, auto stbl) {
  if (!al_is_pair(stk)) {
    return stbl;
  } else {
    const auto f = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(f)) {
      return xar_prescan_lamvars_loop(rem, stbl);
    } else if (!(al_is_sym(al_head(f)) && (!al_is_null(al_head(f))))) {
      return xar_prescan_lamvars_loop(xar_prescan_lamvars_push(f, rem), stbl);
    } else {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_is_pair(al_tail(f)) &&
        (al_equal(hn, "let") ||
          al_equal(hn, "let*") ||
          al_equal(hn, "par-let") ||
          al_equal(hn, "bind") ||
          al_equal(hn, "mv-let"))) {
        return xar_prescan_lamvars_loop(
          xar_prescan_lamvars_push(al_tail(al_tail(f)), rem),
          xar_prescan_lamvars_binds(al_head(al_tail(f)), stbl)
        );
      } else if (al_equal(hn, "lambda") && al_is_pair(al_tail(f))) {
        return xar_prescan_lamvars_loop(
          xar_prescan_lamvars_push(al_tail(al_tail(f)), rem),
          xar_prescan_lamvars_params(al_head(al_tail(f)), stbl)
        );
      } else if (al_is_pair(al_tail(f)) &&
        al_is_pair(al_tail(al_tail(f))) &&
        (al_equal(hn, "def") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "defmacro"))) {
        return xar_prescan_lamvars_loop(
          xar_prescan_lamvars_push(al_tail(al_tail(al_tail(f))), rem),
          xar_prescan_lamvars_params(al_head(al_tail(al_tail(f))), stbl)
        );
      } else if (al_truthy(xar_str_eq2(hn, "quote", "quasiquote"))) {
        return xar_prescan_lamvars_loop(rem, stbl);
      } else {
        return xar_prescan_lamvars_loop(xar_prescan_lamvars_push(al_tail(f), rem), stbl);
      }
    }
  }
}

/// Fixed leading parameter count of the variadic `&rest` lambda a `funcall` targets, whether written
/// inline or named by a local binding the pre-scan proved always holds one; -1 when neither applies.
[[nodiscard]] AlVal xar_lamvar_call_k(auto callee, auto stbl) {
  const auto k = xar_lambda_rest_k(callee);
  if (k >= int64_t{0}) {
    return k;
  } else if (al_is_null(stbl) || al_is_null(callee) || (!al_is_sym(callee))) {
    return int64_t{-1};
  } else {
    const auto hit = al_get(stbl, al_cat("__lamvar_", al_string_downcase(al_str(callee))));
    if (al_is_null(hit)) {
      return int64_t{-1};
    } else {
      return hit;
    }
  }
}

/// Push every element of a form onto the length-indexed-vector scan worklist paired with its active type-param set.
[[nodiscard]] AlVal xar_sized_vec_push(auto f, auto tpset, auto stk) {
  if (!al_is_pair(f)) {
    return stk;
  } else {
    return xar_sized_vec_push(al_tail(f), tpset, al_cons(al_cons(al_head(f), tpset), stk));
  }
}

/// Extract the enclosing declaration's value type-parameter set when a form introduces a generic header,
/// so `(vec a 4)` inside `(def (f a) ...)` / `(struct (S a) ...)` / `(data (D a) ...)` / `(type (T a) ...)`
/// is recognized as a length-indexed vector and emits Python's `from typing import Annotated`.
[[nodiscard]] AlVal xar_sized_vec_child_tpset(auto f, auto cur_tpset) {
  if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
    const auto hn = al_string_downcase(al_str(al_head(f)));
    if (al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "defun-local")) {
      if (al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
        const auto [_fs, _fr, tps] = xar_split_fn_hdr(al_head(al_tail(f)));
        const auto vtps = xar_value_tparams(tps);
        if (al_is_null(vtps)) {
          return cur_tpset;
        } else {
          return xar_tparam_strs_to_set(
            vtps,
            al_if(al_is_null(cur_tpset), [&]() { return AlMap{}; }, [&]() { return cur_tpset; })
          );
        }
      } else {
        return cur_tpset;
      }
    } else if (al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type")) {
      if (al_is_pair(al_head(al_tail(f)))) {
        const auto [_ts, _tr, tps] = xar_split_type_hdr(al_head(al_tail(f)));
        const auto vtps = xar_value_tparams(tps);
        if (al_is_null(vtps)) {
          return cur_tpset;
        } else {
          return xar_tparam_strs_to_set(
            vtps,
            al_if(al_is_null(cur_tpset), [&]() { return AlMap{}; }, [&]() { return cur_tpset; })
          );
        }
      } else {
        return cur_tpset;
      }
    } else {
      return cur_tpset;
    }
  } else {
    return cur_tpset;
  }
}

/// Recognize a length-indexed vector annotation (`(vec T N)`, `(pvec T N)`, `(f64-vec N)`, ...), using
/// the element type (under the active generic `tpset`) to reject value forms such as `(vec 1 2)`.
[[nodiscard]] AlVal xar_sized_vec_form_p(auto f, auto stbl, auto tpset) {
  return al_and(
    al_is_pair(f),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(f)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(al_head(f))),
            [&]() -> AlVal {
              return al_and(
                (!(al_eq(al_head(f), true))),
                [&]() -> AlVal {
                  return al_and(
                    xar_proper_list_p(f),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto [_isb, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(f))));
                        const auto args = al_tail(f);
                        if (xar_prim_vec_head_p(hn)) {
                          return ((xar_prim_vec_len(args) >= int64_t{0}) ||
                            (al_len(xar_t12_prim_vec_len_sym(args, stbl, tpset)) > int64_t{0}));
                        } else if (al_equal(hn, "vec") || al_equal(hn, "pvec")) {
                          return al_and(
                            ((xar_vec_tail_len(args) >= int64_t{0}) ||
                              (al_len(xar_t12_vec_tail_len_sym(args, stbl, tpset)) > int64_t{0})),
                            [&]() -> AlVal {
                              return xar_is_type_expr_ctx_p(
                                al_head(args),
                                stbl,
                                al_if(al_is_null(tpset), [&]() { return AlMap{}; }, [&]() { return tpset; }),
                                nullptr
                              );
                            }
                          );
                        } else {
                          return nullptr;
                        }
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
  );
}

/// Flag programs that annotate a length-indexed vector anywhere, so the Python view imports
/// `Annotated` exactly when its `Annotated[list[T], N]` annotations need the name.
[[nodiscard]] AlVal xar_prescan_sized_vec_loop(auto stk, auto stbl) {
  if (!al_is_pair(stk)) {
    return stbl;
  } else {
    const auto it = al_head(stk);
    const auto f = al_head(it);
    const auto tpset = al_tail(it);
    const auto rem = al_tail(stk);
    if (!al_is_pair(f)) {
      return xar_prescan_sized_vec_loop(rem, stbl);
    } else if (al_truthy(xar_sized_vec_form_p(f, stbl, tpset))) {
      return al_put(stbl, "__has_sized_vec", true);
    } else {
      return xar_prescan_sized_vec_loop(
        xar_sized_vec_push(f, xar_sized_vec_child_tpset(f, tpset), rem),
        stbl
      );
    }
  }
}

/// Run the four-phase pre-scan (type headers, struct fields, variadic functions, effect/def counts)
/// and return the summary stats vector.
[[nodiscard]] AlVal xar_prescan_top_loop(auto forms, auto df, auto st, auto ef, auto sx, auto jt, auto sp, auto pm, auto io, auto stbl, auto cases) {
  const auto s1 = xar_prescan_type_hdrs_loop(forms, stbl, cases, nullptr);
  const auto s1b = al_if(al_has(s1, "__has_adt"), [&]() { return s1; }, [&]() { return al_put(s1, "__no_adt", true); });
  const auto s2 = xar_prescan_type_fields_loop(forms, s1b, AlMap{}, nullptr);
  const auto s3 = xar_prescan_varfns_loop(forms, s2, nullptr);
  const auto s4 = xar_prescan_lamvars_loop(forms, s3);
  const auto s5 = xar_prescan_sized_vec_loop(al_list(al_cons(forms, nullptr)), s4);
  const auto s6 = xar_t12_prescan_flags(forms, s5);
  return xar_prescan_top_loop_mod(
    forms,
    df,
    st,
    ef,
    sx,
    jt,
    sp,
    pm,
    io,
    s6,
    cases,
    AlMap{},
    nullptr
  );
}

/// Pre-scan parsed forms using a pre-extracted raw-source declaration casing table.
[[nodiscard]] AlVal xar_prescan_with_cases(auto forms, auto cases) {
  return xar_prescan_top_loop(
    forms,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    AlMap{},
    cases
  );
}

/// Pre-scan parsed forms with an empty casing table when original source text is unavailable.
[[nodiscard]] AlVal xar_prescan(auto forms) {
  return xar_prescan_with_cases(forms, AlMap{});
}

/// Format non-zero effect counts (`sys-exec`, `xa-jit-call`, `spawn`, `pmap`, `io`) into a
/// comma-separated banner summary.
[[nodiscard]] AlVal xar_format_effects(std::vector<AlVal> stats) {
  const auto sx = al_at_c<3>(stats);
  const auto jt = al_at_c<4>(stats);
  const auto sp = al_at_c<5>(stats);
  const auto pm = al_at_c<6>(stats);
  const auto io = al_vec_get_or(stats, int64_t{8}, int64_t{0});
  const auto p5 = al_if((io > int64_t{0}), [&]() { return al_list(al_cat("io=", al_str(io))); }, [&]() { return nullptr; });
  const auto p4 = al_if((pm > int64_t{0}), [&]() { return al_cons(al_cat("pmap=", al_str(pm)), p5); }, [&]() { return p5; });
  const auto p3 = al_if((sp > int64_t{0}), [&]() { return al_cons(al_cat("spawn=", al_str(sp)), p4); }, [&]() { return p4; });
  const auto p2 = al_if((jt > int64_t{0}), [&]() { return al_cons(al_cat("xa-jit-call=", al_str(jt)), p3); }, [&]() { return p3; });
  const auto p1 = al_if((sx > int64_t{0}), [&]() { return al_cons(al_cat("sys-exec=", al_str(sx)), p2); }, [&]() { return p2; });
  if (al_list_empty(p1)) {
    return nullptr;
  } else {
    return al_string_join(p1, ", ");
  }
}

/// Emit deduplicated `T = TypeVar("T")` declarations for all generic TypeVar names used in a Python rendering.
[[nodiscard]] std::string xar_render_py_tvar_names(XarStrlist vs, XarStrlist acc) {
  if (al_is_null(vs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto tv = al_head(vs);
    return xar_render_py_tvar_names(
      al_tail(vs),
      al_cons(al_cat(tv, " = TypeVar(\"", tv, "\")\n"), acc)
    );
  }
}

/// Emit the target-language file header banner (summary stats, effects, JS BigInt note, and Python
/// dataclass/typing imports).
[[nodiscard]] AlVal xar_render_banner(auto stats, auto lang) {
  const auto df = al_at_c<0>(stats);
  const auto st = al_at_c<1>(stats);
  const auto ef = al_at_c<2>(stats);
  const auto stbl = al_at_c<7>(stats);
  const auto has_gen = ((!al_is_null(stbl)) && al_has(stbl, "__has_generics"));
  const auto cmt = (al_equal(lang, "py") ? "# " : "// ");
  const auto lname = al_if(al_equal(lang, "py"), [&]() { return "python"; }, [&]() { return lang; });
  const auto head = al_cat(cmt, "[Alien pure view (", lname, ") | ", al_str(df), " fns, ", al_str(st), " structs | ", al_str(ef), " effectful]\n");
  const auto eff = xar_format_effects(al_narrow<std::vector<AlVal>>(stats));
  const auto eff_line = al_if(al_is_null(eff), [&]() { return ""; }, [&]() { return al_cat(cmt, "effects: ", eff, "\n"); });
  const auto int_line = al_if((al_equal(lang, "js") || al_equal(lang, "ts")), [&]() { return al_cat(cmt, "integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;\n", cmt, "mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.\n"); }, [&]() { return ""; });
  const auto py_dc = ((al_equal(lang, "py") && (st > int64_t{0})) ? "from __future__ import annotations\nfrom dataclasses import dataclass\n" : "");
  const auto py_gen = [&]() -> AlVal {
    if (al_equal(lang, "py") && al_truthy(has_gen)) {
      const auto atv = al_get(stbl, "__all_tvar_names");
      const auto vs = al_if(al_is_null(atv), [&]() { return nullptr; }, [&]() { return al_map_keys(atv); });
      return al_cat(((st > int64_t{0}) ? "" : "from __future__ import annotations\n"), "from typing import Generic, TypeVar\n", xar_render_py_tvar_names(vs, nullptr));
    } else {
      return "";
    }
  }();
  const auto py_ann = [&]() -> AlVal {
    if (al_equal(lang, "py") &&
      (!al_is_null(stbl)) &&
      (al_has(stbl, "__has_sized_vec") || al_has(stbl, "__has_refine"))) {
      return al_cat((((st > int64_t{0}) || al_truthy(has_gen)) ? "" : "from __future__ import annotations\n"), "from typing import Annotated\n");
    } else {
      return "";
    }
  }();
  const auto py_lit = al_if((al_equal(lang, "py") && (!al_is_null(stbl)) && al_has(stbl, "__has_sym_lit")), [&]() { return al_cat((((st > int64_t{0}) || al_truthy(has_gen) || (al_len(py_ann) > int64_t{0})) ? "" : "from __future__ import annotations\n"), "from typing import Literal\n"); }, [&]() { return ""; });
  const auto py_tr = [&]() -> AlVal {
    if (al_equal(lang, "py") && (!al_is_null(stbl)) && al_has(stbl, "__has_trait_decl")) {
      return al_cat([&]() -> AlVal {
        if ((st > int64_t{0}) ||
          al_truthy(has_gen) ||
          (al_len(py_ann) > int64_t{0}) ||
          (al_len(py_lit) > int64_t{0})) {
          return "";
        } else {
          return "from __future__ import annotations\n";
        }
      }(), "from typing import Protocol\n");
    } else {
      return "";
    }
  }();
  const auto py_nt = [&]() -> AlVal {
    if (al_equal(lang, "py") && (!al_is_null(stbl)) && al_has(stbl, "__has_newtype")) {
      return al_cat([&]() -> AlVal {
        if ((st > int64_t{0}) ||
          al_truthy(has_gen) ||
          (al_len(py_ann) > int64_t{0}) ||
          (al_len(py_lit) > int64_t{0}) ||
          (al_len(py_tr) > int64_t{0})) {
          return "";
        } else {
          return "from __future__ import annotations\n";
        }
      }(), "from typing import Any, NewType\n");
    } else {
      return "";
    }
  }();
  return al_cat(head, eff_line, int_line, py_dc, py_gen, py_ann, py_lit, py_tr, py_nt);
}

