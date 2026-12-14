// [Alien pure view (cpp) | 181 fns, 0 structs | 24 effectful]
// effects: sys-exec=9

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }

[[nodiscard]] bool xac_type_expr_p(AlVal expr, XacStrintmap tmap);
[[nodiscard]] bool xac_sym_list_has_result_p(AlVal xs);
[[nodiscard]] bool xac_prune_plain_types_p(AlVal ts, XacStrset pa);
[[nodiscard]] std::string xac_prune_strip_suffix(std::string s, int64_t n);
[[nodiscard]] bool xac_prune_has_quoted_sym_p(AlVal xs);
[[nodiscard]] XacStrset xac_refined_alias_names(AlVal forms);
[[nodiscard]] bool xac_def_alias_refined_p(AlVal f, XacStrset ra, bool params);
[[nodiscard]] std::pair<std::vector<AlVal>, std::vector<AlVal>> xac_prune_split_body(AlVal body, bool lib, XacStrset obl, XacStrset ra, std::vector<AlVal> cands, std::vector<AlVal> roots);
[[nodiscard]] bool xac_prelude_t21c_p(std::string tname);
[[nodiscard]] bool xac_prelude_t18_a_p(std::string tname);
[[nodiscard]] bool xac_prelude_t18_b_p(std::string tname);
[[nodiscard]] bool xac_all_digits_loop(std::string s, int64_t i, int64_t n);
[[nodiscard]] XacResult<AlVal> xac_mat_keys_seen(XacStrlist keys, XacOpts opts, AlVal td, XacStrmap seen, AlVal file_st);
[[nodiscard]] std::string xac_seen_key(std::string p, std::string fdn);
[[nodiscard]] XacOpts xac_mat_note(std::string k, std::string p, XacOpts opts);
[[nodiscard]] AlVal xac_orig_label(XacOpts opts, std::string k);

/// Return the length of a proper list, or -1 if the list is dotted/improper.
[[nodiscard]] int64_t xac_proper_list_len_loop(AlVal xs, int64_t acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_is_pair(xs)) {
    return xac_proper_list_len_loop(al_tail(xs), al_fx_add(acc, int64_t{1}));
  } else {
    return int64_t{-1};
  }
}

/// Test whether an AST node is a symbol beginning with '!' (capability annotation).
[[nodiscard]] bool xac_bang_sym_p(AlVal x) {
  return (al_is_sym(x) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_str(x);
      return ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{33}));
    }()));
}

/// Lowercase a symbol name and strip a leading '!' if present.
[[nodiscard]] std::string xac_unbang_str(AlSym sym) {
  const auto s = al_string_downcase(al_str(sym));
  if ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33})) {
    return al_sub(s, int64_t{1}, al_len(s));
  } else {
    return s;
  }
}

/// Test whether an AST node is the return-type arrow symbol '->'.
[[nodiscard]] bool xac_arrow_sym_p(AlVal x) {
  return (al_is_sym(x) && al_equal(al_string_downcase(al_str(x)), "->"));
}

/// Check whether a lowercased capability name (including 'dyn') is recognized in function signatures.
[[nodiscard]] bool xac_valid_cap_name_p(std::string low) {
  return (al_equal(low, "io") ||
    al_equal(low, "fs-ro") ||
    al_equal(low, "fs-rw") ||
    al_equal(low, "fs") ||
    al_equal(low, "net") ||
    al_equal(low, "exec") ||
    al_equal(low, "actors") ||
    al_equal(low, "jit") ||
    al_equal(low, "try") ||
    al_equal(low, "dyn"));
}

/// Check whether an AST node is a valid '!cap' capability symbol.
[[nodiscard]] bool xac_valid_cap_sym_p(AlVal x) {
  return (xac_bang_sym_p(x) && xac_valid_cap_name_p(xac_unbang_str(x)));
}

/// Check whether an AST node is a non-empty proper list of valid '!cap' capability symbols.
[[nodiscard]] bool xac_valid_cap_list_p(AlVal xs) {
  if (al_is_null(xs) || (!al_is_pair(xs))) {
    return false;
  } else if (al_is_null(al_tail(xs))) {
    return xac_valid_cap_sym_p(al_head(xs));
  } else {
    return (xac_valid_cap_sym_p(al_head(xs)) && xac_valid_cap_list_p(al_tail(xs)));
  }
}

/// Test whether an AST node is a valid capability annotation (single '!cap' or list of them).
[[nodiscard]] bool xac_cap_form_p(AlVal x) {
  return (xac_valid_cap_sym_p(x) || xac_valid_cap_list_p(x));
}

/// Skip an optional leading capability annotation before a function's contract/body forms.
[[nodiscard]] AlVal xac_skip_cap_spec(AlVal forms) {
  if (al_is_pair(forms) && xac_cap_form_p(al_head(forms)) && al_is_pair(al_tail(forms))) {
    return al_tail(forms);
  } else {
    return forms;
  }
}

/// Check whether a symbol names a built-in primitive or container type in contract/refinement scanning.
[[nodiscard]] bool xac_known_prim_type_p(AlVal sym) {
  if (!al_is_sym(sym)) {
    return false;
  } else {
    const auto s = xac_unbang_str(sym);
    return (al_equal(s, "i64") ||
      al_equal(s, "int") ||
      al_equal(s, "integer") ||
      al_equal(s, "fixnum") ||
      al_equal(s, "num") ||
      al_equal(s, "number") ||
      al_equal(s, "f64") ||
      al_equal(s, "float") ||
      al_equal(s, "bool") ||
      al_equal(s, "boolean") ||
      al_equal(s, "str") ||
      al_equal(s, "string") ||
      al_equal(s, "sym") ||
      al_equal(s, "symbol") ||
      al_equal(s, "slice") ||
      al_equal(s, "f64-vec") ||
      al_equal(s, "i64-vec") ||
      al_equal(s, "f32-vec") ||
      al_equal(s, "i32-vec") ||
      al_equal(s, "u8-vec") ||
      al_equal(s, "vec") ||
      al_equal(s, "vector") ||
      al_equal(s, "pvec") ||
      al_equal(s, "map") ||
      al_equal(s, "pid") ||
      al_equal(s, "any") ||
      al_equal(s, "val") ||
      al_equal(s, "list") ||
      al_equal(s, "pair") ||
      al_equal(s, "fn") ||
      al_equal(s, "function") ||
      al_equal(s, "values") ||
      al_equal(s, "struct") ||
      al_equal(s, "future"));
  }
}

/// Count the number of type parameters declared on a struct or ADT header form.
[[nodiscard]] int64_t xac_tparam_cnt(AlVal hdr) {
  if (al_is_sym(hdr)) {
    return int64_t{0};
  } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr)) && al_is_pair(al_tail(hdr))) {
    const auto n = xac_proper_list_len_loop(al_tail(hdr), int64_t{0});
    if (n > int64_t{0}) {
      return n;
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// Extract the lowercased type name from a struct/data header symbol or parameterized list.
[[nodiscard]] AlVal xac_type_hdr_name(AlVal hdr) {
  if (al_is_sym(hdr)) {
    return al_string_downcase(al_str(hdr));
  } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr))) {
    return al_string_downcase(al_str(al_head(hdr)));
  } else {
    return nullptr;
  }
}

/// Find the index of the final '/' byte in a string, scanning forward.
[[nodiscard]] int64_t xac_last_slash_idx(std::string s, int64_t i, int64_t last) {
  if (i >= al_len(s)) {
    return last;
  } else {
    return xac_last_slash_idx(
      s,
      al_fx_add(i, int64_t{1}),
      ((al_at(s, i) == int64_t{47}) ? i : last)
    );
  }
}

/// Parse optional :as alias and :only symbol-list clauses from an (import ...) form.
[[nodiscard]] std::vector<AlVal> xac_parse_imp_alias_only(AlVal opts, AlVal alias, std::vector<AlVal> onlys, bool has_only) {
  if (al_is_null(opts)) {
    return std::vector<AlVal>{alias, onlys, has_only};
  } else if (!al_is_pair(opts)) {
    return std::vector<AlVal>{alias, onlys, has_only};
  } else {
    const auto kw = al_head(opts);
    if (al_is_sym(kw) && al_is_pair(al_tail(opts))) {
      const auto ks = al_string_downcase(al_str(kw));
      if (al_equal(ks, ":as")) {
        const auto al = al_if(al_is_sym(al_head(al_tail(opts))), [&]() { return al_string_downcase(al_str(al_head(al_tail(opts)))); }, [&]() { return alias; });
        return xac_parse_imp_alias_only(al_tail(al_tail(opts)), al, onlys, has_only);
      } else if (al_equal(ks, ":only")) {
        const auto ol = al_if((xac_proper_list_len_loop(al_head(al_tail(opts)), int64_t{0}) >= int64_t{0}), [&]() { return al_head(al_tail(opts)); }, [&]() { return onlys; });
        return xac_parse_imp_alias_only(al_tail(al_tail(opts)), alias, ol, true);
      } else {
        return std::vector<AlVal>{alias, onlys, has_only};
      }
    } else {
      return std::vector<AlVal>{alias, onlys, has_only};
    }
  }
}

/// Bind imported module type arities into the active type map under qualified and/or unqualified names.
[[nodiscard]] XacStrintmap xac_bind_imported_tkeys(XacStrlist keys, std::string tm, AlVal pfx, bool unqual, XacStrintmap tmap) {
  if (al_is_null(keys)) {
    return tmap;
  } else {
    const auto k = al_head(keys);
    const auto ar = al_get(tmap, al_cat(tm, "/", k));
    if (al_is_null(ar)) {
      return xac_bind_imported_tkeys(al_tail(keys), tm, pfx, unqual, tmap);
    } else {
      const auto t1 = al_if((!al_is_null(pfx)), [&]() { return al_put(tmap, al_cat(pfx, "/", k), ar); }, [&]() { return tmap; });
      const auto t2 = al_if(unqual, [&]() { return al_put(t1, k, ar); }, [&]() { return t1; });
      return xac_bind_imported_tkeys(al_tail(keys), tm, pfx, unqual, t2);
    }
  }
}

/// Collect lowercased string names from a list of symbol AST nodes.
[[nodiscard]] XacStrlist xac_sym_names_loop(std::vector<AlVal> xs, XacStrlist acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else if (al_is_sym(al_head(xs))) {
    return xac_sym_names_loop(al_tail(xs), al_cons(al_string_downcase(al_str(al_head(xs))), acc));
  } else {
    return xac_sym_names_loop(al_tail(xs), acc);
  }
}

/// Apply an (import ...) form's exported type declarations into the current scope's type map.
[[nodiscard]] XacStrintmap xac_apply_imp_types(std::pair<AlVal, AlVal> f, [[maybe_unused]] AlVal cur_mod, XacStrintmap tmap, [[maybe_unused]] XacOpts mexps, XacModtypemap mtyps) {
  if (!(al_is_pair(al_tail(f)) && al_is_sym(al_head(al_tail(f))))) {
    return tmap;
  } else {
    const auto tm = al_string_downcase(al_str(al_head(al_tail(f))));
    const auto parsed = xac_parse_imp_alias_only(al_tail(al_tail(f)), nullptr, {}, false);
    const auto al = al_at_c<0>(parsed);
    const auto onlys = al_at_c<1>(parsed);
    const auto hason = al_at_c<2>(parsed);
    const auto allkeys = [&]() -> AlVal {
      const auto mt = al_get(mtyps, tm);
      if (al_is_null(mt)) {
        return nullptr;
      } else {
        return al_map_keys(mt);
      }
    }();
    const auto keys = al_if(al_truthy(hason), [&]() { return xac_sym_names_loop(onlys, nullptr); }, [&]() { return allkeys; });
    const auto pfx = al_if(al_is_null(al), [&]() { return tm; }, [&]() { return al; });
    const auto t1 = xac_bind_imported_tkeys(allkeys, tm, pfx, false, tmap);
    if (al_is_null(al)) {
      return xac_bind_imported_tkeys(keys, tm, nullptr, true, t1);
    } else {
      return t1;
    }
  }
}

/// Apply top-level (import ...) type bindings to build the effective type map for a scope.
[[nodiscard]] XacStrintmap xac_resolve_imp_tmap_loop(std::vector<AlVal> forms, AlVal cur_mod, XacStrintmap tmap, XacOpts mexps, XacModtypemap mtyps) {
  if (al_list_empty(forms)) {
    return tmap;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xac_resolve_imp_tmap_loop(rem, cur_mod, tmap, mexps, mtyps);
    } else {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module") && al_is_pair(al_tail(f)) && al_is_sym(al_head(al_tail(f)))) {
        const auto mname = al_string_downcase(al_str(al_head(al_tail(f))));
        const auto mt = al_get(mtyps, mname);
        const auto mod_t = al_if(al_is_null(mt), [&]() { return tmap; }, [&]() { return xac_bind_imported_tkeys(al_map_keys(mt), mname, nullptr, true, tmap); });
        [[maybe_unused]] const auto _sub = xac_resolve_imp_tmap_loop(al_tail(al_tail(f)), mname, mod_t, mexps, mtyps);
        return xac_resolve_imp_tmap_loop(rem, cur_mod, tmap, mexps, mtyps);
      } else if (al_equal(hn, "import")) {
        return xac_resolve_imp_tmap_loop(
          rem,
          cur_mod,
          xac_apply_imp_types(f, cur_mod, tmap, mexps, mtyps),
          mexps,
          mtyps
        );
      } else {
        return xac_resolve_imp_tmap_loop(rem, cur_mod, tmap, mexps, mtyps);
      }
    }
  }
}

/// Check whether every element of a list is a well-formed Alien type expression under tmap.
[[nodiscard]] bool xac_type_expr_list_p(AlVal xs, XacStrintmap tmap) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && xac_type_expr_p(al_head(xs), tmap)) {
    return xac_type_expr_list_p(al_tail(xs), tmap);
  } else {
    return false;
  }
}

/// Check closed-union members, where the nullable `nil` member is legal beside ordinary type expressions.
[[nodiscard]] bool xac_union_member_list_p(AlVal xs, XacStrintmap tmap) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && (al_is_null(al_head(xs)) || xac_type_expr_p(al_head(xs), tmap))) {
    return xac_union_member_list_p(al_tail(xs), tmap);
  } else {
    return false;
  }
}

/// Recognize a well-formed closed union so `(list (or i64 str))` is read as a type, never as a refinement predicate.
[[nodiscard]] bool xac_or_type_expr_p(AlVal p0, XacStrintmap tmap) {
  return (al_is_pair(p0) &&
    al_is_sym(al_head(p0)) &&
    (!al_is_null(al_head(p0))) &&
    al_equal(al_string_downcase(al_str(al_head(p0))), "or") &&
    xac_type_expr_p(p0, tmap));
}

/// Check whether an AST node is a syntactically valid `!cap` or `!e` effect symbol inside a 3-arg `fn` type.
[[nodiscard]] bool xac_fn_eff_sym_p(AlVal x, bool allow_pure) {
  if (!al_is_sym(x)) {
    return false;
  } else {
    const auto raw = al_str(x);
    return ((al_len(raw) > int64_t{1}) &&
      (al_at_c<0>(raw) == int64_t{33}) &&
      (al_bytes_find_byte(raw, int64_t{0}, int64_t{47}) < int64_t{0}) &&
      al_truthy([&]() -> AlVal {
        const auto low = al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw)));
        return al_and(
          al_or(allow_pure, [&]() -> AlVal { return (!(al_equal(low, "pure"))); }),
          [&]() -> AlVal {
            return (al_equal(low, "pure") ||
              xac_valid_cap_name_p(low) ||
              (!(al_equal(low, "vec") ||
                al_equal(low, "map") ||
                al_equal(low, "i64-vec") ||
                al_equal(low, "f64-vec") ||
                al_equal(low, "f32-vec") ||
                al_equal(low, "i32-vec") ||
                al_equal(low, "u8-vec"))));
          }
        );
      }()));
  }
}

/// Check whether a non-empty proper list contains only valid `!cap`/`!e` effect symbols (excluding `!pure`).
[[nodiscard]] bool xac_fn_eff_list_p(AlVal xs) {
  if (al_is_null(xs) || (!al_is_pair(xs))) {
    return false;
  } else if (al_is_null(al_tail(xs))) {
    return xac_fn_eff_sym_p(al_head(xs), false);
  } else {
    return (xac_fn_eff_sym_p(al_head(xs), false) && xac_fn_eff_list_p(al_tail(xs)));
  }
}

/// Check whether the 3rd argument of `(fn (A ...) R eff)` is a valid effect annotation (`()`, `!pure`, `!cap`/`!e`, or list).
[[nodiscard]] bool xac_fn_eff_syntax_p(AlVal eff) {
  if (al_is_null(eff)) {
    return true;
  } else if (al_is_sym(eff)) {
    return xac_fn_eff_sym_p(eff, true);
  } else if (al_is_pair(eff)) {
    return xac_fn_eff_list_p(eff);
  } else {
    return false;
  }
}

/// Largest element count a length-indexed vector type may declare, matching the compiler's static bound.
[[nodiscard]] int64_t xac_vec_len_max() {
  return int64_t{1048576};
}

/// Check whether an AST node is a usable length index of `(vec T N)` / `(f64-vec N)`: an integer in `0..1048576`.
[[nodiscard]] bool xac_vec_len_ok_p(AlVal x) {
  return (al_is_int(x) && (!al_is_f64(x)) && (x >= int64_t{0}) && (x <= xac_vec_len_max()));
}

/// Recognize the five unboxed typed-array heads that accept a length index, e.g. `(f64-vec 4)`.
[[nodiscard]] bool xac_typed_vec_head_p(std::string s) {
  return (al_equal(s, "f64-vec") ||
    al_equal(s, "i64-vec") ||
    al_equal(s, "f32-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec"));
}

/// Check whether every argument of a user-declared parameterized type parses, allowing effect arguments
/// (`(Router !io)`, `(Router !pure)`, `(Router !e)`, `(Handler ())`, `(Handler (!io !fs))`) where bound.
[[nodiscard]] bool xac_targ_list_p(AlVal xs, XacStrintmap tmap) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && (xac_fn_eff_syntax_p(al_head(xs)) || xac_type_expr_p(al_head(xs), tmap))) {
    return xac_targ_list_p(al_tail(xs), tmap);
  } else {
    return false;
  }
}

/// Validate whether an AST form is a recognized primitive, compound, or declared user type expression.
[[nodiscard]] bool xac_type_expr_p(AlVal expr, XacStrintmap tmap) {
  if (al_is_sym(expr)) {
    const auto ls = al_string_downcase(al_str(expr));
    return (xac_known_prim_type_p(expr) || (al_map_get_or(tmap, ls, int64_t{-1}) == int64_t{0}));
  } else if (al_is_pair(expr) &&
    (xac_proper_list_len_loop(expr, int64_t{0}) >= int64_t{0}) &&
    al_is_sym(al_head(expr)) &&
    (!al_is_null(al_head(expr))) &&
    (!(al_eq(al_head(expr), true)))) {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    const auto hs = al_string_downcase(al_str(hd));
    const auto s = xac_unbang_str(hd);
    const auto n = xac_proper_list_len_loop(args, int64_t{0});
    if (al_equal(s, "vec")) {
      return (((n == int64_t{1}) || ((n == int64_t{2}) && xac_vec_len_ok_p(al_head(al_tail(args))))) &&
        xac_type_expr_p(al_head(args), tmap));
    } else if (xac_typed_vec_head_p(s)) {
      return ((n == int64_t{1}) && xac_vec_len_ok_p(al_head(args)));
    } else if (al_equal(hs, "list") ||
      al_equal(hs, "pvec") ||
      al_equal(hs, "?") ||
      al_equal(hs, "future")) {
      return ((n == int64_t{1}) && xac_type_expr_p(al_head(args), tmap));
    } else if (al_equal(hs, "pair") || al_equal(s, "map")) {
      return ((n == int64_t{2}) && xac_type_expr_list_p(args, tmap));
    } else if (al_equal(hs, "pid")) {
      return ((n == int64_t{1}) && xac_type_expr_p(al_head(args), tmap));
    } else if (al_equal(hs, "or")) {
      return ((n >= int64_t{2}) && xac_union_member_list_p(args, tmap));
    } else if (al_equal(hs, "values")) {
      return xac_type_expr_list_p(args, tmap);
    } else if (al_equal(hs, "tuple")) {
      return ((n >= int64_t{1}) && xac_type_expr_list_p(args, tmap));
    } else if (al_equal(hs, "struct")) {
      return ((n == int64_t{1}) && xac_type_expr_p(al_head(args), tmap));
    } else if (al_equal(hs, "fn") || al_equal(hs, "function")) {
      return (((n == int64_t{2}) || ((n == int64_t{3}) && xac_fn_eff_syntax_p(al_nth(int64_t{2}, args)))) &&
        (xac_proper_list_len_loop(al_head(args), int64_t{0}) >= int64_t{0}) &&
        xac_type_expr_list_p(al_head(args), tmap) &&
        xac_type_expr_p(al_head(al_tail(args)), tmap));
    } else {
      const auto nt = al_map_get_or(tmap, hs, int64_t{0});
      return ((nt > int64_t{0}) && (n == nt) && xac_targ_list_p(args, tmap));
    }
  } else {
    return false;
  }
}

/// Explicit-stack mirror of the compiler's xa-ret-mentions-result-loop: true when an unquoted `result`
/// symbol occurs anywhere in a form, call heads included (skips quote and __xa_vec_lit subforms).
[[nodiscard]] bool xac_ret_mentions_result_loop(std::vector<AlVal> stk) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(e)) {
      if (al_equal(al_string_downcase(al_str(e)), "result")) {
        return true;
      } else {
        return xac_ret_mentions_result_loop(rem);
      }
    } else if (al_is_pair(e)) {
      const auto hd = al_head(e);
      if (al_is_sym(hd) &&
        (al_equal(al_string_downcase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit"))) {
        return xac_ret_mentions_result_loop(rem);
      } else {
        return xac_ret_mentions_result_loop(al_cons(al_head(e), al_cons(al_tail(e), rem)));
      }
    } else {
      return xac_ret_mentions_result_loop(rem);
    }
  }
}

/// Mirror of the compiler's xa-ret-pred-head-p: does a return spec's second item start with a refinement predicate?
[[nodiscard]] bool xac_ret_pred_head_p(AlVal p0) {
  return (al_is_pair(p0) &&
    al_is_sym(al_head(p0)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(al_head(p0)));
      return (al_equal(s, "=") ||
        al_equal(s, "<") ||
        al_equal(s, ">") ||
        al_equal(s, "<=") ||
        al_equal(s, ">=") ||
        al_equal(s, "fx=") ||
        al_equal(s, "fx<") ||
        al_equal(s, "fx>") ||
        al_equal(s, "fx<=") ||
        al_equal(s, "fx>=") ||
        al_equal(s, "f64=") ||
        al_equal(s, "f64<") ||
        al_equal(s, "f64>") ||
        al_equal(s, "and") ||
        al_equal(s, "or") ||
        al_equal(s, "not") ||
        al_equal(s, "eq") ||
        al_equal(s, "equal") ||
        al_equal(s, "null") ||
        al_equal(s, "pairp") ||
        al_equal(s, "vecp") ||
        al_equal(s, "pvecp") ||
        al_equal(s, "mapp") ||
        al_equal(s, "numberp") ||
        al_equal(s, "stringp") ||
        al_equal(s, "symbolp") ||
        al_equal(s, "futurep"));
    }()));
}

/// Mirror the compiler's return splitter (xa-split-ret-refinement-tp): is a 2-element return spec `(T0 P0)` a
/// refinement (runtime ensures P0)? Keeps the anti-skip contract count >= the contracts the compiler emits.
[[nodiscard]] bool xac_ret_has_refinement_p(AlVal rawret, XacStrintmap tmap, bool res_is_tp) {
  if (al_is_pair(rawret) && (xac_proper_list_len_loop(rawret, int64_t{0}) == int64_t{2})) {
    const auto t0 = al_head(rawret);
    const auto p0 = al_head(al_tail(rawret));
    const auto ment = ((!res_is_tp) && xac_ret_mentions_result_loop(std::vector<AlVal>{p0}));
    if (!al_is_pair(p0)) {
      return false;
    } else if (!al_is_sym(t0)) {
      return true;
    } else {
      const auto ts = al_string_downcase(al_str(t0));
      const auto ar = al_map_get_or(tmap, ts, int64_t{-1});
      if (al_equal(ts, "values") ||
        al_equal(ts, "fn") ||
        al_equal(ts, "struct") ||
        al_equal(ts, "?") ||
        al_equal(ts, "tuple")) {
        return false;
      } else if (al_equal(ts, "or") || al_equal(ts, "pid")) {
        return (!(xac_type_expr_p(rawret, tmap)));
      } else if (ar > int64_t{0}) {
        return al_truthy(ment);
      } else if (al_equal(ts, "list") ||
        al_equal(ts, "vec") ||
        al_equal(ts, "pvec") ||
        al_equal(ts, "!vec") ||
        al_equal(ts, "future")) {
        return (al_truthy(ment) || (xac_ret_pred_head_p(p0) && (!(xac_or_type_expr_p(p0, tmap)))));
      } else {
        return true;
      }
    }
  } else {
    return false;
  }
}

/// Return true when a function header's type-parameter list declares a parameter named `result` (case-insensitive).
[[nodiscard]] bool xac_hdr_result_tparam_p(AlVal hdr) {
  return (al_is_pair(hdr) && xac_sym_list_has_result_p(al_tail(hdr)));
}

/// Scan a (possibly improper) list for a symbol spelled `result` in any letter case, looking inside Wave-T9C
/// `(a Trait ...)` constraint entries so a constrained type parameter named `result` is still seen.
[[nodiscard]] bool xac_sym_list_has_result_p(AlVal xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (al_is_sym(al_head(xs)) && al_equal(al_string_downcase(al_str(al_head(xs))), "result")) {
    return true;
  } else if (al_is_pair(al_head(xs)) &&
    al_is_sym(al_head(al_head(xs))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(xs)))), "result")) {
    return true;
  } else {
    return xac_sym_list_has_result_p(al_tail(xs));
  }
}

/// Accept a plain `name` or polymorphic `(name tp ...)` function header (the compiler emits contracts for both).
[[nodiscard]] bool xac_def_header_p(AlVal hdr) {
  return (al_is_sym(hdr) || (al_is_pair(hdr) && al_is_sym(al_head(hdr))));
}

/// Scan leading requires/ensures/decreases contract clauses to check if any non-empty ensures clause is present.
[[nodiscard]] bool xac_split_contracts_has_ens_p(AlVal forms, bool has_ens) {
  if (al_is_pair(forms) &&
    al_is_pair(al_tail(forms)) &&
    al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms)))) {
    const auto hd = al_string_downcase(al_str(al_head(al_head(forms))));
    if (al_equal(hd, "ensures")) {
      return xac_split_contracts_has_ens_p(
        al_tail(forms),
        (has_ens || al_is_pair(al_tail(al_head(forms))))
      );
    } else if (al_equal(hd, "requires") || al_equal(hd, "decreases")) {
      return xac_split_contracts_has_ens_p(al_tail(forms), has_ens);
    } else {
      return has_ens;
    }
  } else {
    return has_ens;
  }
}

/// Determine whether a top-level function definition (plain or polymorphic header) declares a return refinement or ensures postcondition.
[[nodiscard]] bool xac_defun_has_ensures_with(AlVal f, XacStrintmap tmap) {
  if (al_is_pair(f) &&
    (al_eq(al_head(f), al_sym("defun")) ||
      al_eq(al_head(f), al_sym("defun-local")) ||
      al_eq(al_head(f), al_sym("def")) ||
      al_eq(al_head(f), al_sym("def-"))) &&
    (xac_proper_list_len_loop(f, int64_t{0}) >= int64_t{4}) &&
    xac_def_header_p(al_head(al_tail(f)))) {
    const auto after = al_tail(al_tail(al_tail(f)));
    const auto res_tp = xac_hdr_result_tparam_p(al_head(al_tail(f)));
    if (al_is_pair(after) && xac_arrow_sym_p(al_head(after))) {
      if (xac_proper_list_len_loop(after, int64_t{0}) >= int64_t{3}) {
        const auto rawret = al_head(al_tail(after));
        if (xac_ret_has_refinement_p(rawret, tmap, al_truthy(res_tp))) {
          return true;
        } else {
          return xac_split_contracts_has_ens_p(xac_skip_cap_spec(al_tail(al_tail(after))), false);
        }
      } else {
        return false;
      }
    } else {
      return xac_split_contracts_has_ens_p(xac_skip_cap_spec(after), false);
    }
  } else {
    return false;
  }
}

/// Test whether a top-level form is a Wave-T9C `(impl (Trait Type) (def m ...) ...)` declaration whose method
/// clauses hold ordinary def bodies the contract and spec scanners must still see.
[[nodiscard]] bool xac_is_impl_form_p(AlVal f) {
  return (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_equal(al_string_downcase(al_str(al_head(f))), "impl") &&
    al_is_pair(al_tail(f)) &&
    al_is_pair(al_head(al_tail(f))));
}

/// Ignore symbol and grouped effect arguments when counting value type targets in an impl application.
// local
[[nodiscard]] bool xac_impl_has_type_target_p(AlVal args) {
  return (al_is_pair(args) &&
    al_truthy([&]() -> AlVal {
      if (al_is_null(al_head(args)) ||
        xac_fn_eff_sym_p(al_head(args), true) ||
        (al_is_pair(al_head(args)) && xac_fn_eff_list_p(al_head(args)))) {
        return xac_impl_has_type_target_p(al_tail(args));
      } else {
        return true;
      }
    }()));
}

/// Require a value target in a proper trait application, ignoring its trailing effects.
[[nodiscard]] bool xac_impl_constrained_p(AlVal f) {
  return (xac_is_impl_form_p(f) &&
    al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f))) &&
    al_truthy([&]() -> AlVal {
      const auto y = al_head(al_tail(al_tail(f)));
      return al_and(
        al_is_pair(y),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(al_head(y)),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(al_head(y))),
                [&]() -> AlVal {
                  return al_and(
                    (xac_proper_list_len_loop(y, int64_t{0}) >= int64_t{2}),
                    [&]() -> AlVal {
                      return al_and(
                        xac_impl_has_type_target_p(al_tail(y)),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto h = al_string_downcase(al_str(al_head(y)));
                            return (!(al_equal(h, "def") ||
                              al_equal(h, "defun") ||
                              al_equal(h, "def-") ||
                              al_equal(h, "defun-local") ||
                              ((al_len(h) > int64_t{0}) && (al_at_c<0>(h) == int64_t{58}))));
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
    }()));
}

/// Method clauses of an impl declaration (its def forms), skipping a Wave-T11 leading constraint list, or nil
/// for any other form.
[[nodiscard]] AlVal xac_impl_clauses(AlVal f) {
  if (!xac_is_impl_form_p(f)) {
    return nullptr;
  } else if (xac_impl_constrained_p(f)) {
    if (al_is_pair(al_tail(al_tail(f)))) {
      return al_tail(al_tail(al_tail(f)));
    } else {
      return nullptr;
    }
  } else {
    return al_tail(al_tail(f));
  }
}

/// Test whether a form introduces a trait default method: the `def` and `defun` heads a `(trait ...)` body may
/// use. The private `def-` and `defun-local` heads are not among them (`xa-tr-trait-def-head-p` in
/// `src/xa_comp_traits.aln` is the compiler's own answer), so a trait entry written with one is never scanned
/// here as a default method the compiler then rejects.
[[nodiscard]] bool xac_def_clause_p(AlVal m) {
  return (al_is_pair(m) &&
    al_is_sym(al_head(m)) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(m)));
      return (al_equal(h, "def") || al_equal(h, "defun"));
    }()));
}

/// Test whether a trait body entry is the Wave-T11 `:super` keyword introducing a supertrait specification.
[[nodiscard]] bool xac_super_kw_p(AlVal x) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), ":super"));
}

/// Test whether a top-level form is a `(trait (Ord a) ...)` declaration, whose Wave-T11 body may carry default
/// `(def ...)` methods the contract and spec scanners must still see.
[[nodiscard]] bool xac_is_trait_form_p(AlVal f) {
  return (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_equal(al_string_downcase(al_str(al_head(f))), "trait") &&
    al_is_pair(al_tail(f)));
}

/// Collect the default `(def ...)` methods of a trait body, skipping bare method signatures and every
/// `:super <spec>` pair.
[[nodiscard]] AlVal xac_trait_defs_loop(AlVal ms, AlVal acc) {
  if (!al_is_pair(ms)) {
    return al_reverse(acc);
  } else if (xac_super_kw_p(al_head(ms))) {
    return xac_trait_defs_loop(
      al_if(al_is_pair(al_tail(ms)), [&]() { return al_tail(al_tail(ms)); }, [&]() { return nullptr; }),
      acc
    );
  } else if (xac_def_clause_p(al_head(ms))) {
    return xac_trait_defs_loop(al_tail(ms), al_cons(al_head(ms), acc));
  } else {
    return xac_trait_defs_loop(al_tail(ms), acc);
  }
}

/// Default method clauses of a trait declaration, or nil for any other form.
[[nodiscard]] AlVal xac_trait_clauses(AlVal f) {
  if (xac_is_trait_form_p(f)) {
    return xac_trait_defs_loop(al_tail(al_tail(f)), nullptr);
  } else {
    return nullptr;
  }
}

/// Count functions with ensures/refinement contracts across top-level and module forms to guard against silent proof skipping.
[[nodiscard]] int64_t xac_count_contracts_loop(std::vector<AlVal> forms, int64_t acc, AlVal cur_mod, XacStrintmap base_tmap, XacStrintmap tmap, XacOpts mexps, XacModtypemap mtyps, XacStrset ra) {
  if (al_list_empty(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (al_is_pair(f) &&
      al_eq(al_head(f), al_sym("module")) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f))) &&
      al_is_pair(al_tail(al_tail(f)))) {
      const auto mname = al_string_downcase(al_str(al_head(al_tail(f))));
      const auto mt = al_get(mtyps, mname);
      const auto mod_t = al_if(al_is_null(mt), [&]() { return base_tmap; }, [&]() { return xac_bind_imported_tkeys(al_map_keys(mt), mname, nullptr, true, base_tmap); });
      const auto sub_cnt = xac_count_contracts_loop(
        al_tail(al_tail(f)),
        int64_t{0},
        mname,
        mod_t,
        mod_t,
        mexps,
        mtyps,
        ra
      );
      return xac_count_contracts_loop(
        rem,
        (acc + sub_cnt),
        cur_mod,
        base_tmap,
        tmap,
        mexps,
        mtyps,
        ra
      );
    } else if (al_is_pair(f) && al_eq(al_head(f), al_sym("import"))) {
      const auto nt = xac_apply_imp_types(f, cur_mod, tmap, mexps, mtyps);
      return xac_count_contracts_loop(rem, acc, cur_mod, base_tmap, nt, mexps, mtyps, ra);
    } else if (xac_is_impl_form_p(f)) {
      const auto sub_cnt = xac_count_contracts_loop(
        xac_impl_clauses(f),
        int64_t{0},
        cur_mod,
        base_tmap,
        tmap,
        mexps,
        mtyps,
        ra
      );
      return xac_count_contracts_loop(
        rem,
        (acc + sub_cnt),
        cur_mod,
        base_tmap,
        tmap,
        mexps,
        mtyps,
        ra
      );
    } else if (xac_is_trait_form_p(f)) {
      const auto sub_cnt = xac_count_contracts_loop(
        xac_trait_clauses(f),
        int64_t{0},
        cur_mod,
        base_tmap,
        tmap,
        mexps,
        mtyps,
        ra
      );
      return xac_count_contracts_loop(
        rem,
        (acc + sub_cnt),
        cur_mod,
        base_tmap,
        tmap,
        mexps,
        mtyps,
        ra
      );
    } else {
      return xac_count_contracts_loop(
        rem,
        al_if((xac_defun_has_ensures_with(f, tmap) || xac_def_alias_refined_p(f, ra, false)), [&]() { return (acc + int64_t{1}); }, [&]() { return acc; }),
        cur_mod,
        base_tmap,
        tmap,
        mexps,
        mtyps,
        ra
      );
    }
  }
}

/// Collect all declared struct/data/type-alias arities and per-module type sets across a parsed program.
[[nodiscard]] std::pair<XacStrintmap, XacModtypemap> xac_collect_mod_tdecls_state(std::vector<AlVal> forms, AlVal cur_mod, XacStrintmap tmap, XacModtypemap mtyps) {
  if (al_list_empty(forms)) {
    return std::pair<XacStrintmap, XacModtypemap>{tmap, mtyps};
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xac_collect_mod_tdecls_state(rem, cur_mod, tmap, mtyps);
    } else {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module") && al_is_pair(al_tail(f)) && al_is_sym(al_head(al_tail(f)))) {
        const auto mname = al_string_downcase(al_str(al_head(al_tail(f))));
        const auto sub = xac_collect_mod_tdecls_state(al_tail(al_tail(f)), mname, tmap, mtyps);
        return xac_collect_mod_tdecls_state(rem, cur_mod, al_head(sub), al_tail(sub));
      } else if ((al_equal(hn, "struct") ||
          al_equal(hn, "defstruct") ||
          al_equal(hn, "data") ||
          al_equal(hn, "type")) &&
        al_is_pair(al_tail(f))) {
        const auto nm = xac_type_hdr_name(al_head(al_tail(f)));
        if (al_is_null(nm)) {
          return xac_collect_mod_tdecls_state(rem, cur_mod, tmap, mtyps);
        } else {
          const auto ar = xac_tparam_cnt(al_head(al_tail(f)));
          const auto t1 = al_if(al_is_null(cur_mod), [&]() { return al_put(tmap, nm, ar); }, [&]() { return al_put(tmap, al_cat(cur_mod, "/", nm), ar); });
          const auto mt1 = al_if(al_is_null(cur_mod), [&]() { return mtyps; }, [&]() { return al_put(mtyps, cur_mod, al_put(al_map_get_or(mtyps, cur_mod, AlMap{}), nm, true)); });
          return xac_collect_mod_tdecls_state(rem, cur_mod, t1, mt1);
        }
      } else {
        return xac_collect_mod_tdecls_state(rem, cur_mod, tmap, mtyps);
      }
    }
  }
}

/// Parse a source file and count its declared postcondition contracts for --verify completeness checking.
// effects: !fs-ro
[[nodiscard]] XacResult<AlVal> xac_count_contracts_file(std::string path) {
  return xac_let_ok_with(
    e(al_cons(nullptr, al_cat("parse error in ", path, ": ", e))),
    forms(xac_parse_lisp(al_read_file(path)))(),
    [&]() -> AlVal {
      const auto st = xac_collect_mod_tdecls_state(forms, nullptr, AlMap{}, AlMap{});
      const auto base_t = al_head(st);
      const auto mtyps = al_tail(st);
      return al_cons(true, xac_count_contracts_loop(
        forms,
        int64_t{0},
        nullptr,
        base_t,
        base_t,
        AlMap{},
        mtyps,
        xac_refined_alias_names(forms)
      ));
    }()
  );
}

/// Check whether any parameter binding in a function signature carries a refinement predicate.
[[nodiscard]] bool xac_params_have_refinement_p(AlVal params) {
  if (!al_is_pair(params)) {
    return false;
  } else {
    const auto p = al_head(params);
    if (al_is_pair(p) && (xac_proper_list_len_loop(p, int64_t{0}) >= int64_t{3})) {
      return true;
    } else {
      return xac_params_have_refinement_p(al_tail(params));
    }
  }
}

/// Scan leading contract clauses to check if any requires, ensures, or decreases specification is present.
[[nodiscard]] bool xac_split_contracts_has_any_p(AlVal forms, bool has_c) {
  if (al_is_pair(forms) &&
    al_is_pair(al_tail(forms)) &&
    al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms)))) {
    const auto hd = al_string_downcase(al_str(al_head(al_head(forms))));
    if (al_equal(hd, "ensures") || al_equal(hd, "requires") || al_equal(hd, "decreases")) {
      return xac_split_contracts_has_any_p(
        al_tail(forms),
        (has_c || al_is_pair(al_tail(al_head(forms))))
      );
    } else {
      return has_c;
    }
  } else {
    return has_c;
  }
}

/// Determine whether a function definition (plain or polymorphic header) carries any parameter/return refinement or contract clause.
[[nodiscard]] bool xac_defun_has_any_contract_with(AlVal f, XacStrintmap tmap) {
  if (al_is_pair(f) &&
    (al_eq(al_head(f), al_sym("defun")) ||
      al_eq(al_head(f), al_sym("defun-local")) ||
      al_eq(al_head(f), al_sym("def")) ||
      al_eq(al_head(f), al_sym("def-"))) &&
    (xac_proper_list_len_loop(f, int64_t{0}) >= int64_t{4}) &&
    xac_def_header_p(al_head(al_tail(f)))) {
    const auto params = al_nth(int64_t{2}, f);
    const auto after = al_tail(al_tail(al_tail(f)));
    const auto res_tp = xac_hdr_result_tparam_p(al_head(al_tail(f)));
    if (xac_params_have_refinement_p(params)) {
      return true;
    } else if (al_is_pair(after) && xac_arrow_sym_p(al_head(after))) {
      if (xac_proper_list_len_loop(after, int64_t{0}) >= int64_t{3}) {
        const auto rawret = al_head(al_tail(after));
        if (xac_ret_has_refinement_p(rawret, tmap, al_truthy(res_tp))) {
          return true;
        } else {
          return xac_split_contracts_has_any_p(xac_skip_cap_spec(al_tail(al_tail(after))), false);
        }
      } else {
        return false;
      }
    } else {
      return xac_split_contracts_has_any_p(xac_skip_cap_spec(after), false);
    }
  } else {
    return false;
  }
}

/// Test whether an AST form is a proof law declaration (law, bidi-law, or verify-theorem).
[[nodiscard]] bool xac_is_law_form_p(AlVal f) {
  return (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    (al_eq(al_head(f), al_sym("law")) ||
      al_eq(al_head(f), al_sym("bidi-law")) ||
      al_eq(al_head(f), al_sym("verify-theorem"))));
}

/// Validate that a law declaration's bound variable list consists of distinct non-boolean symbols.
[[nodiscard]] bool xac_law_binders_valid_p(AlVal vars, XacSymset seen) {
  if (al_is_null(vars)) {
    return true;
  } else {
    return (al_is_pair(vars) &&
      al_truthy([&]() -> AlVal {
        const auto v = al_head(vars);
        return (al_is_sym(v) &&
          (!al_is_null(v)) &&
          (!(al_eq(v, true))) &&
          (!(al_has(seen, v))) &&
          xac_law_binders_valid_p(al_tail(vars), al_put(seen, v, true)));
      }()));
  }
}

/// Validate the 5-element shape, name, and distinct binder list of a law/bidi-law/verify-theorem form.
[[nodiscard]] bool xac_law_form_valid_p(AlVal f) {
  return ((xac_proper_list_len_loop(f, int64_t{0}) == int64_t{5}) &&
    al_is_sym(al_head(al_tail(f))) &&
    (!al_is_null(al_head(al_tail(f)))) &&
    (!(al_eq(al_head(al_tail(f)), true))) &&
    xac_law_binders_valid_p(al_nth(int64_t{2}, f), AlMap{}));
}

/// Only verification treats top-level laws as proof declarations. Keep the
/// original source for the extractor, optimizer and source fingerprint.
[[nodiscard]] XacResult<AlVal> xac_verify_project_forms(std::vector<AlVal> forms, std::vector<AlVal> acc, int64_t laws, XacSymset seen) {
  if (al_list_empty(forms)) {
    return al_cons(true, al_cons(al_reverse(acc), laws));
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (xac_is_law_form_p(f)) {
      if (!xac_law_form_valid_p(f)) {
        return al_cons(nullptr, al_cat("Malformed ", al_str(al_head(f)), ": expected (name (vars...) lhs rhs) with valid, distinct variables"));
      } else if (al_has(seen, al_head(al_tail(f)))) {
        return al_cons(nullptr, al_cat("Duplicate law name '", al_str(al_head(al_tail(f))), "'"));
      } else {
        return xac_verify_project_forms(
          rem,
          acc,
          al_fx_add(laws, int64_t{1}),
          al_put(seen, al_head(al_tail(f)), true)
        );
      }
    } else if (al_is_pair(f) &&
      al_eq(al_head(f), al_sym("module")) &&
      (xac_proper_list_len_loop(f, int64_t{0}) >= int64_t{2}) &&
      al_is_sym(al_head(al_tail(f)))) {
      return xac_let_ok(
        (projected(xac_verify_project_forms(al_tail(al_tail(f)), {}, int64_t{0}, AlMap{})))(),
        xac_verify_project_forms(
          rem,
          al_cons(al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_head(projected))), acc),
          al_fx_add(laws, al_tail(projected)),
          seen
        )
      );
    } else {
      return xac_verify_project_forms(rem, al_cons(f, acc), laws, seen);
    }
  }
}

/// Lowercased base name of a symbol after its last '/' module qualifier.
[[nodiscard]] std::string xac_sym_base_name(AlVal s) {
  const auto low = al_string_downcase(al_str(s));
  const auto i = xac_last_slash_idx(low, int64_t{0}, int64_t{-1});
  if (i < int64_t{0}) {
    return low;
  } else {
    return al_sub(low, al_fx_add(i, int64_t{1}), al_len(low));
  }
}

/// Push every element of a vector literal onto an explicit scan stack.
[[nodiscard]] std::vector<AlVal> xac_push_vec_elems(AlVal v, int64_t i, std::vector<AlVal> stk) {
  if (i < int64_t{0}) {
    return stk;
  } else {
    return xac_push_vec_elems(v, al_fx_sub(i, int64_t{1}), al_cons(al_at(v, i), stk));
  }
}

/// Add the base name of every symbol occurring in a form (quoted data included, conservatively) to a set.
[[nodiscard]] XacStrset xac_prune_scan_syms(std::vector<AlVal> stk, XacStrset acc) {
  if (al_list_empty(stk)) {
    return acc;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(e)) {
      return xac_prune_scan_syms(rem, al_put(acc, xac_sym_base_name(e), true));
    } else if (al_is_pair(e)) {
      return xac_prune_scan_syms(al_cons(al_head(e), al_cons(al_tail(e), rem)), acc);
    } else if (al_is_vec(e)) {
      return xac_prune_scan_syms(xac_push_vec_elems(e, al_fx_sub(al_len(e), int64_t{1}), rem), acc);
    } else {
      return xac_prune_scan_syms(rem, acc);
    }
  }
}

/// Base name of a def/def-/defun/defun-local form's (plain or polymorphic) header, or nil for other forms.
[[nodiscard]] AlVal xac_prune_def_name(AlVal f) {
  if (al_is_pair(f) &&
    (al_eq(al_head(f), al_sym("def")) ||
      al_eq(al_head(f), al_sym("def-")) ||
      al_eq(al_head(f), al_sym("defun")) ||
      al_eq(al_head(f), al_sym("defun-local"))) &&
    (xac_proper_list_len_loop(f, int64_t{0}) >= int64_t{4})) {
    const auto hdr = al_head(al_tail(f));
    if (al_is_sym(hdr)) {
      return xac_sym_base_name(hdr);
    } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr))) {
      return xac_sym_base_name(al_head(hdr));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Conservative test: could a def carry any contract (parameter refinement, return refinement, or a
/// requires/ensures/decreases clause)? Such defs are never pruned. The return check deliberately consults no user
/// type map: the compiler's splitter treats a `(type ...)` alias head, or a type its scope cannot see, as a
/// refinement head, so only builtin heads like `(? (list i64))` or `(tuple ...)` are ever judged contract-free.
[[nodiscard]] bool xac_prune_maybe_contract_p(AlVal f) {
  const auto after = al_tail(al_tail(al_tail(f)));
  const auto res_tp = xac_hdr_result_tparam_p(al_head(al_tail(f)));
  return (xac_params_have_refinement_p(al_nth(int64_t{2}, f)) ||
    (al_is_pair(after) &&
      xac_arrow_sym_p(al_head(after)) &&
      al_is_pair(al_tail(after)) &&
      xac_ret_has_refinement_p(al_head(al_tail(after)), AlMap{}, al_truthy(res_tp))) ||
    xac_split_contracts_has_any_p(
      xac_skip_cap_spec(al_if((al_is_pair(after) && xac_arrow_sym_p(al_head(after)) && al_is_pair(al_tail(after))), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; })),
      false
    ));
}

/// Is a module-body form a prunable candidate (a contract-free def)?
[[nodiscard]] bool xac_prune_candidate_p(AlVal f) {
  return ((!al_is_null(xac_prune_def_name(f))) && (!xac_prune_maybe_contract_p(f)));
}

/// Gather every def form of a program: top level, module bodies, and impl and trait method clauses.
[[nodiscard]] std::vector<AlVal> xac_prune_all_defs(AlVal forms, std::vector<AlVal> acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (!al_is_null(xac_prune_def_name(f))) {
      return xac_prune_all_defs(rem, al_cons(f, acc));
    } else if (al_is_pair(f) && al_eq(al_head(f), al_sym("module")) && al_is_pair(al_tail(f))) {
      return xac_prune_all_defs(rem, xac_prune_all_defs(al_tail(al_tail(f)), acc));
    } else if (xac_is_impl_form_p(f)) {
      return xac_prune_all_defs(rem, xac_prune_all_defs(xac_impl_clauses(f), acc));
    } else if (xac_is_trait_form_p(f)) {
      return xac_prune_all_defs(rem, xac_prune_all_defs(xac_trait_clauses(f), acc));
    } else {
      return xac_prune_all_defs(rem, acc);
    }
  }
}

/// Is `f` a type declaration (struct, defstruct, data, type, enum or newtype) with a header?
[[nodiscard]] bool xac_prune_tdecl_p(AlVal f) {
  return (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_is_pair(al_tail(f)) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(f)));
      return (al_equal(h, "struct") ||
        al_equal(h, "defstruct") ||
        al_equal(h, "data") ||
        al_equal(h, "type") ||
        al_equal(h, "enum") ||
        al_equal(h, "newtype"));
    }()));
}

/// Add a declared name to `acc` both as written and with trailing '?'/'!' stripped, the two spellings
/// xac-prune-any-tname-p compares mentioned symbols against.
[[nodiscard]] XacStrset xac_prune_put_name(XacStrset acc, std::string nm) {
  return al_put(al_put(acc, nm, true), xac_prune_strip_suffix(nm, al_len(nm)), true);
}

/// Add the variant names of an ADT or enum body (bare symbols and clause heads) to `acc`.
[[nodiscard]] XacStrset xac_prune_variant_names(AlVal vs, XacStrset acc) {
  if (!al_is_pair(vs)) {
    return acc;
  } else if (al_is_sym(al_head(vs))) {
    return xac_prune_variant_names(
      al_tail(vs),
      xac_prune_put_name(acc, xac_sym_base_name(al_head(vs)))
    );
  } else if (al_is_pair(al_head(vs)) && al_is_sym(al_head(al_head(vs)))) {
    return xac_prune_variant_names(
      al_tail(vs),
      xac_prune_put_name(acc, xac_sym_base_name(al_head(al_head(vs))))
    );
  } else {
    return xac_prune_variant_names(al_tail(vs), acc);
  }
}

/// Record one type declaration: an unparameterized `(type NAME body)` alias seen once goes to the alias map;
/// every other declared name (structs, ADTs, enums, newtypes, their variants, parameterized or repeated
/// aliases) goes to `others`. Returns (aliases . others).
[[nodiscard]] std::pair<std::unordered_map<std::string, AlVal>, XacStrset> xac_prune_tdecl_add(AlVal f, std::unordered_map<std::string, AlVal> al, XacStrset others) {
  const auto h = al_string_downcase(al_str(al_head(f)));
  const auto raw = xac_type_hdr_name(al_head(al_tail(f)));
  const auto nm = al_if(al_is_null(raw), [&]() { return nullptr; }, [&]() { return xac_sym_base_name(raw); });
  const auto o1 = al_if((al_equal(h, "data") || al_equal(h, "enum")), [&]() { return xac_prune_variant_names(al_tail(al_tail(f)), others); }, [&]() { return others; });
  if (al_is_null(nm)) {
    return std::pair<std::unordered_map<std::string, AlVal>, XacStrset>{al, o1};
  } else if (al_equal(h, "type") &&
    al_is_sym(al_head(al_tail(f))) &&
    (xac_proper_list_len_loop(f, int64_t{0}) == int64_t{3}) &&
    (!(al_has(al, nm)))) {
    return std::pair<std::unordered_map<std::string, AlVal>, XacStrset>{al_put(al, nm, al_nth(int64_t{2}, f)), o1};
  } else {
    return std::pair<std::unordered_map<std::string, AlVal>, XacStrset>{al, xac_prune_put_name(o1, nm)};
  }
}

/// Collect the type declarations of a program at any nesting as (aliases . others) (xac-prune-tdecl-add).
[[nodiscard]] std::pair<std::unordered_map<std::string, AlVal>, XacStrset> xac_prune_tdecls(AlVal forms, std::pair<std::unordered_map<std::string, AlVal>, XacStrset> acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (al_is_pair(f) && al_eq(al_head(f), al_sym("module")) && al_is_pair(al_tail(f))) {
      return xac_prune_tdecls(rem, xac_prune_tdecls(al_tail(al_tail(f)), acc));
    } else if (xac_prune_tdecl_p(f)) {
      return xac_prune_tdecls(rem, xac_prune_tdecl_add(f, al_head(acc), al_tail(acc)));
    } else {
      return xac_prune_tdecls(rem, acc);
    }
  }
}

/// Arity a compound plain type head takes: 1 for list/pvec/?/future/vec (a second `vec` argument is a
/// length index), 2 for pair/map, -1 (one or more) for tuple, -2 (two or more) for or, and 0 for every other
/// head (scalars, typed vectors, fn, values, user types), which is never plain.
[[nodiscard]] int64_t xac_prune_head_arity(AlVal h) {
  if (!al_is_sym(h)) {
    return int64_t{0};
  } else {
    const auto s = xac_unbang_str(h);
    if (al_equal(s, "list") ||
      al_equal(s, "pvec") ||
      al_equal(s, "?") ||
      al_equal(s, "future") ||
      al_equal(s, "vec") ||
      al_equal(s, "vector")) {
      return int64_t{1};
    } else if (al_equal(s, "pair") || al_equal(s, "map")) {
      return int64_t{2};
    } else if (al_equal(s, "tuple")) {
      return int64_t{-1};
    } else if (al_equal(s, "or")) {
      return int64_t{-2};
    } else {
      return int64_t{0};
    }
  }
}

/// Is a type expression built purely from builtin type names, well-formed unions, lists, pairs, maps, tuples
/// and options of them, and the plain aliases `pa` (no refinement, struct, ADT, singleton symbol, literal,
/// function type or length index)?
[[nodiscard]] bool xac_prune_plain_type_p(AlVal ty, XacStrset pa) {
  if (al_is_sym(ty)) {
    return (xac_known_prim_type_p(ty) || al_has(pa, xac_sym_base_name(ty)));
  } else if (al_is_pair(ty)) {
    const auto ar = xac_prune_head_arity(al_head(ty));
    const auto n = xac_proper_list_len_loop(al_tail(ty), int64_t{0});
    return ((!(ar == int64_t{0})) &&
      al_truthy(((ar > int64_t{0}) ? (n == ar) : (n >= al_fx_sub(int64_t{0}, ar)))) &&
      xac_prune_plain_types_p(al_tail(ty), pa));
  } else {
    return false;
  }
}

/// Is every element of a proper list a plain type (xac-prune-plain-type-p)?
[[nodiscard]] bool xac_prune_plain_types_p(AlVal ts, XacStrset pa) {
  if (al_is_null(ts)) {
    return true;
  } else if (al_is_pair(ts)) {
    return (xac_prune_plain_type_p(al_head(ts), pa) && xac_prune_plain_types_p(al_tail(ts), pa));
  } else {
    return false;
  }
}

/// One pass of the plain-alias fixpoint: add each alias outside `others` whose body is plain under `pa`.
/// Returns (changed . pa).
[[nodiscard]] std::pair<bool, XacStrset> xac_prune_pa_pass(std::vector<std::string> names, std::unordered_map<std::string, AlVal> al, XacStrset others, XacStrset pa, bool changed) {
  if (al_list_empty(names)) {
    return std::pair<bool, XacStrset>{changed, pa};
  } else if ((!(al_has(pa, al_head(names)))) &&
    (!(al_has(others, al_head(names)))) &&
    xac_prune_plain_type_p(al_get(al, al_head(names)), pa)) {
    return xac_prune_pa_pass(al_tail(names), al, others, al_put(pa, al_head(names), true), true);
  } else {
    return xac_prune_pa_pass(al_tail(names), al, others, pa, changed);
  }
}

/// Iterate xac-prune-pa-pass to its fixpoint: the aliases that only rename plain types.
[[nodiscard]] XacStrset xac_prune_pa_fix(std::unordered_map<std::string, AlVal> al, XacStrset others, XacStrset pa) {
  const auto r = xac_prune_pa_pass(al_map_keys(al), al, others, pa, false);
  if (al_truthy(al_head(r))) {
    return xac_prune_pa_fix(al, others, al_tail(r));
  } else {
    return al_tail(r);
  }
}

/// Declared type names that may carry an obligation: every name in `others` plus each alias not in `pa`.
[[nodiscard]] XacStrset xac_prune_obl_tnames(std::vector<std::string> names, XacStrset pa, XacStrset acc) {
  if (al_list_empty(names)) {
    return acc;
  } else if (al_has(pa, al_head(names))) {
    return xac_prune_obl_tnames(al_tail(names), pa, acc);
  } else {
    return xac_prune_obl_tnames(al_tail(names), pa, xac_prune_put_name(acc, al_head(names)));
  }
}

/// Is every parameter of a def either bare or a two-element `(name type)` with a plain type?
[[nodiscard]] bool xac_prune_params_plain_p(AlVal ps, XacStrset pa) {
  if (al_is_null(ps)) {
    return true;
  } else if (!al_is_pair(ps)) {
    return false;
  } else if (al_is_sym(al_head(ps))) {
    return xac_prune_params_plain_p(al_tail(ps), pa);
  } else if (al_is_pair(al_head(ps)) &&
    al_is_pair(al_tail(al_head(ps))) &&
    al_is_null(al_tail(al_tail(al_head(ps))))) {
    return (xac_prune_plain_type_p(al_head(al_tail(al_head(ps))), pa) &&
      xac_prune_params_plain_p(al_tail(ps), pa));
  } else {
    return false;
  }
}

/// Are the parameter annotations and the declared return type (if any) of def `f` all plain?
[[nodiscard]] bool xac_prune_sig_plain_p(AlVal f, XacStrset pa) {
  const auto after = al_tail(al_tail(al_tail(f)));
  return (xac_prune_params_plain_p(al_nth(int64_t{2}, f), pa) &&
    ((!(al_is_pair(after) && xac_arrow_sym_p(al_head(after)) && al_is_pair(al_tail(after)))) ||
      xac_prune_plain_type_p(al_head(al_tail(after)), pa)));
}

/// Drop trailing '?' and '!' bytes from the first `n` bytes of `s`.
[[nodiscard]] std::string xac_prune_strip_suffix(std::string s, int64_t n) {
  if ((n > int64_t{0}) &&
    ((al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{63}) ||
      (al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{33}))) {
    return xac_prune_strip_suffix(s, al_fx_sub(n, int64_t{1}));
  } else {
    return al_sub(s, int64_t{0}, n);
  }
}

/// Is some run of '-'-separated components of `s` starting at byte `i` (ending at or after `j`) in `tn`?
[[nodiscard]] bool xac_prune_tname_ends(std::string s, int64_t i, int64_t j, int64_t n, XacStrset tn) {
  const auto d = al_string_find(s, "-", j);
  if (d < int64_t{0}) {
    return al_has(tn, al_sub(s, i, n));
  } else {
    return (al_has(tn, al_sub(s, i, d)) || xac_prune_tname_ends(s, i, al_fx_add(d, int64_t{1}), n, tn));
  }
}

/// Try every component start of `s` at or after byte `i` for xac-prune-tname-ends.
[[nodiscard]] bool xac_prune_tname_starts(std::string s, int64_t i, int64_t n, XacStrset tn) {
  if (i > n) {
    return false;
  } else if (xac_prune_tname_ends(s, i, i, n, tn)) {
    return true;
  } else {
    const auto d = al_string_find(s, "-", i);
    if (d < int64_t{0}) {
      return false;
    } else {
      return xac_prune_tname_starts(s, al_fx_add(d, int64_t{1}), n, tn);
    }
  }
}

/// Does any mentioned symbol name a declared type or contain one as a run of '-'-separated components (after
/// trailing '?'/'!'), the way struct/ADT constructors, accessors and predicates (make-s, s-a, s?) do?
[[nodiscard]] bool xac_prune_any_tname_p(std::vector<std::string> syms, XacStrset tn) {
  if (al_list_empty(syms)) {
    return false;
  } else if (xac_prune_tname_starts(al_head(syms), int64_t{0}, al_len(al_head(syms)), tn)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto core = xac_prune_strip_suffix(al_head(syms), al_len(al_head(syms)));
    return xac_prune_tname_starts(core, int64_t{0}, al_len(core), tn);
  }())) {
    return true;
  } else {
    return xac_prune_any_tname_p(al_tail(syms), tn);
  }
}

/// Is any string of `xs` in the set `s`?
[[nodiscard]] bool xac_prune_any_in_p(std::vector<std::string> xs, XacStrset s) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_has(s, al_head(xs))) {
    return true;
  } else {
    return xac_prune_any_in_p(al_tail(xs), s);
  }
}

/// Is a `let`-family binding list free of non-plain `((name type) value)` annotations?
[[nodiscard]] bool xac_prune_binds_plain_p(AlVal bs, XacStrset pa) {
  if (!al_is_pair(bs)) {
    return true;
  } else if (al_is_pair(al_head(bs)) && al_is_pair(al_head(al_head(bs)))) {
    return (xac_prune_params_plain_p(al_list(al_head(al_head(bs))), pa) &&
      xac_prune_binds_plain_p(al_tail(bs), pa));
  } else {
    return xac_prune_binds_plain_p(al_tail(bs), pa);
  }
}

/// Does a lambda/fn form carry a non-plain parameter or `-> type` annotation?
[[nodiscard]] bool xac_prune_lambda_obl_p(AlVal e, XacStrset pa) {
  return ((!al_is_pair(al_tail(e))) ||
    (!(xac_prune_params_plain_p(al_head(al_tail(e)), pa))) ||
    (al_is_pair(al_tail(al_tail(e))) &&
      xac_arrow_sym_p(al_head(al_tail(al_tail(e)))) &&
      ((!al_is_pair(al_tail(al_tail(al_tail(e))))) ||
        (!(xac_prune_plain_type_p(al_head(al_tail(al_tail(al_tail(e)))), pa))))));
}

/// Does a def/def-/defun/defun-local form carry an own obligation: a possible contract, a generic header (type
/// or length parameters), or a non-plain signature?
[[nodiscard]] bool xac_prune_def_obl_p(AlVal e, XacStrset pa) {
  return (xac_prune_maybe_contract_p(e) ||
    al_is_pair(al_head(al_tail(e))) ||
    (!(xac_prune_sig_plain_p(e, pa))));
}

/// Does one subform of a def carry a Wave-T12 annotation: a non-plain lambda/let/bind/nested-def annotation,
/// a typed-vector head `(i64-vec ...)`, a `(vec T N)` whose element is a type name, or an `or` with a quoted
/// singleton symbol? Over-approximates on ordinary code (only keeps more defs).
[[nodiscard]] bool xac_prune_node_obl_p(AlVal e, XacStrset pa, XacStrset tn) {
  const auto h = al_if(al_is_sym(al_head(e)), [&]() { return xac_unbang_str(al_head(e)); }, [&]() { return ""; });
  if (!al_is_null(xac_prune_def_name(e))) {
    return xac_prune_def_obl_p(e, pa);
  } else if (al_equal(h, "lambda") || al_equal(h, "fn")) {
    return xac_prune_lambda_obl_p(e, pa);
  } else if (al_equal(h, "let") ||
    al_equal(h, "let*") ||
    al_equal(h, "letrec") ||
    al_equal(h, "letrec*")) {
    return (al_is_pair(al_tail(e)) && (!(xac_prune_binds_plain_p(al_head(al_tail(e)), pa))));
  } else if (al_equal(h, "bind")) {
    return (al_is_pair(al_tail(e)) && (!(xac_prune_params_plain_p(al_head(al_tail(e)), pa))));
  } else if (al_equal(h, "i64-vec") ||
    al_equal(h, "f64-vec") ||
    al_equal(h, "f32-vec") ||
    al_equal(h, "i32-vec") ||
    al_equal(h, "u8-vec")) {
    return true;
  } else if (al_equal(h, "vec") || al_equal(h, "vector")) {
    return (al_is_pair(al_tail(e)) &&
      al_is_pair(al_tail(al_tail(e))) &&
      al_is_sym(al_head(al_tail(e))) &&
      (xac_known_prim_type_p(al_head(al_tail(e))) ||
        al_has(pa, xac_sym_base_name(al_head(al_tail(e)))) ||
        al_has(tn, xac_sym_base_name(al_head(al_tail(e))))));
  } else if (al_equal(h, "or")) {
    return xac_prune_has_quoted_sym_p(al_tail(e));
  } else {
    return false;
  }
}

/// Does a list contain a quoted symbol element `'s`?
[[nodiscard]] bool xac_prune_has_quoted_sym_p(AlVal xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (al_is_pair(al_head(xs)) &&
    al_eq(al_head(al_head(xs)), al_sym("quote")) &&
    al_is_pair(al_tail(al_head(xs))) &&
    al_is_sym(al_head(al_tail(al_head(xs))))) {
    return true;
  } else {
    return xac_prune_has_quoted_sym_p(al_tail(xs));
  }
}

/// Walk every subform (lists, improper tails and vector literals) on an explicit stack, reporting whether any
/// carries a Wave-T12 annotation (xac-prune-node-obl-p).
[[nodiscard]] bool xac_prune_walk_obl_p(std::vector<AlVal> stk, XacStrset pa, XacStrset tn) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(e)) {
      if (xac_prune_node_obl_p(e, pa, tn)) {
        return true;
      } else {
        return xac_prune_walk_obl_p(al_cons(al_head(e), al_cons(al_tail(e), rem)), pa, tn);
      }
    } else if (al_is_vec(e)) {
      return xac_prune_walk_obl_p(
        xac_push_vec_elems(e, al_fx_sub(al_len(e), int64_t{1}), rem),
        pa,
        tn
      );
    } else {
      return xac_prune_walk_obl_p(rem, pa, tn);
    }
  }
}

/// Per-def facts for the obligation fixpoint: (vec base-name mentioned-symbols self-obligated), where a def is
/// self-obligated when it or any subform carries an own obligation or annotation (xac-prune-walk-obl-p) or it
/// mentions an obligation-bearing declared type name `tn`.
[[nodiscard]] std::vector<AlVal> xac_prune_def_infos(std::vector<AlVal> defs, XacStrset pa, XacStrset tn, std::vector<AlVal> acc) {
  if (al_list_empty(defs)) {
    return acc;
  } else {
    const auto f = al_head(defs);
    const auto syms = al_map_keys(xac_prune_scan_syms(std::vector<AlVal>{f}, AlMap{}));
    const auto self = (xac_prune_walk_obl_p(std::vector<AlVal>{f}, pa, tn) || xac_prune_any_tname_p(syms, tn));
    return xac_prune_def_infos(
      al_tail(defs),
      pa,
      tn,
      al_cons(std::vector<AlVal>{xac_prune_def_name(f), syms, self}, acc)
    );
  }
}

/// One propagation pass: add each def that is self-obligated or mentions an obligated name. Returns (changed . set).
[[nodiscard]] std::pair<bool, XacStrset> xac_prune_obl_pass(std::vector<AlVal> infos, XacStrset obl, bool changed) {
  if (al_list_empty(infos)) {
    return std::pair<bool, XacStrset>{changed, obl};
  } else {
    const auto inf = al_head(infos);
    const auto nm = al_at_c<0>(inf);
    if ((!(al_has(obl, nm))) &&
      (al_truthy(al_at_c<2>(inf)) || xac_prune_any_in_p(al_at_c<1>(inf), obl))) {
      return xac_prune_obl_pass(al_tail(infos), al_put(obl, nm, true), true);
    } else {
      return xac_prune_obl_pass(al_tail(infos), obl, changed);
    }
  }
}

/// Iterate xac-prune-obl-pass to its fixpoint.
[[nodiscard]] XacStrset xac_prune_obl_fix(std::vector<AlVal> infos, XacStrset obl) {
  const auto r = xac_prune_obl_pass(infos, obl, false);
  if (al_truthy(al_head(r))) {
    return xac_prune_obl_fix(infos, al_tail(r));
  } else {
    return al_tail(r);
  }
}

/// Base names of every def that carries, or reaches by mention, a contract or a derived Wave-T12 obligation.
[[nodiscard]] XacStrset xac_prune_obligated_names(std::vector<AlVal> forms) {
  const auto td = xac_prune_tdecls(
    forms,
    std::pair<std::unordered_map<std::string, AlVal>, XacStrset>{AlMap{}, AlMap{}}
  );
  const auto pa = xac_prune_pa_fix(al_head(td), al_tail(td), AlMap{});
  const auto tn = xac_prune_obl_tnames(al_map_keys(al_head(td)), pa, al_tail(td));
  return xac_prune_obl_fix(
    xac_prune_def_infos(xac_prune_all_defs(forms, {}), pa, tn, {}),
    AlMap{}
  );
}

/// Is an alias body a refinement `(base binder pred)` over a scalar base or a refined alias in `ra` (with a
/// comparison/logical predicate head), or a plain rename of a refined alias?
[[nodiscard]] bool xac_refined_alias_body_p(AlVal b, XacStrset ra) {
  if (al_is_sym(b)) {
    return al_has(ra, xac_sym_base_name(b));
  } else if (al_is_pair(b) &&
    (xac_proper_list_len_loop(b, int64_t{0}) == int64_t{3}) &&
    al_is_sym(al_head(b)) &&
    al_is_sym(al_head(al_tail(b)))) {
    const auto h = xac_unbang_str(al_head(b));
    return ((al_equal(h, "i64") ||
        al_equal(h, "int") ||
        al_equal(h, "integer") ||
        al_equal(h, "fixnum") ||
        al_equal(h, "num") ||
        al_equal(h, "number") ||
        al_equal(h, "f64") ||
        al_equal(h, "float") ||
        al_has(ra, xac_sym_base_name(al_head(b)))) &&
      xac_ret_pred_head_p(al_nth(int64_t{2}, b)));
  } else {
    return false;
  }
}

/// One pass of the refined-alias fixpoint over the unique aliases outside `others`. Returns (changed . ra).
[[nodiscard]] std::pair<bool, XacStrset> xac_ra_pass(std::vector<std::string> names, std::unordered_map<std::string, AlVal> al, XacStrset others, XacStrset ra, bool changed) {
  if (al_list_empty(names)) {
    return std::pair<bool, XacStrset>{changed, ra};
  } else if ((!(al_has(ra, al_head(names)))) &&
    (!(al_has(others, al_head(names)))) &&
    xac_refined_alias_body_p(al_get(al, al_head(names)), ra)) {
    return xac_ra_pass(al_tail(names), al, others, al_put(ra, al_head(names), true), true);
  } else {
    return xac_ra_pass(al_tail(names), al, others, ra, changed);
  }
}

/// Iterate xac-ra-pass to its fixpoint.
[[nodiscard]] XacStrset xac_ra_fix(std::unordered_map<std::string, AlVal> al, XacStrset others, XacStrset ra) {
  const auto r = xac_ra_pass(al_map_keys(al), al, others, ra, false);
  if (al_truthy(al_head(r))) {
    return xac_ra_fix(al, others, al_tail(r));
  } else {
    return al_tail(r);
  }
}

/// Base names of the uniquely declared refined type aliases of a program (`(type Port (i64 p (>= p 1)))`,
/// chains of them, and renames of them), whose uses synthesize contracts the verifiers report as specs.
[[nodiscard]] XacStrset xac_refined_alias_names(AlVal forms) {
  const auto td = xac_prune_tdecls(
    forms,
    std::pair<std::unordered_map<std::string, AlVal>, XacStrset>{AlMap{}, AlMap{}}
  );
  return xac_ra_fix(al_head(td), al_tail(td), AlMap{});
}

/// Does some `(name type)` parameter of a def use a refined alias in `ra` as its type?
[[nodiscard]] bool xac_params_alias_p(AlVal ps, XacStrset ra) {
  if (!al_is_pair(ps)) {
    return false;
  } else if (al_is_pair(al_head(ps)) &&
    al_is_pair(al_tail(al_head(ps))) &&
    al_is_sym(al_head(al_tail(al_head(ps)))) &&
    al_has(ra, xac_sym_base_name(al_head(al_tail(al_head(ps)))))) {
    return true;
  } else {
    return xac_params_alias_p(al_tail(ps), ra);
  }
}

/// Does def `f` declare a refined alias (`ra`) as its return type or, when `params` is set, as a parameter
/// type? The counters add such defs so a verifier that silently drops their synthesized contract is caught.
[[nodiscard]] bool xac_def_alias_refined_p(AlVal f, XacStrset ra, bool params) {
  return ((!al_is_null(xac_prune_def_name(f))) &&
    al_truthy([&]() -> AlVal {
      const auto after = al_tail(al_tail(al_tail(f)));
      return al_or(
        (al_is_pair(after) &&
          xac_arrow_sym_p(al_head(after)) &&
          al_is_pair(al_tail(after)) &&
          al_is_sym(al_head(al_tail(after))) &&
          al_has(ra, xac_sym_base_name(al_head(al_tail(after))))),
        [&]() -> AlVal {
          return al_and(params, [&]() -> AlVal { return xac_params_alias_p(al_nth(int64_t{2}, f), ra); });
        }
      );
    }()));
}

/// Is a top-level form a `(module NAME ...)` bundled from an imported library (a member of `libs`)?
[[nodiscard]] bool xac_prune_lib_mod_p(AlVal f, XacStrset libs) {
  return (al_is_pair(f) &&
    al_eq(al_head(f), al_sym("module")) &&
    al_is_pair(al_tail(f)) &&
    al_is_sym(al_head(al_tail(f))) &&
    al_has(libs, al_str(al_head(al_tail(f)))));
}

/// Is `f` prunable in its module: a contract-free def that, outside library modules, also carries no derived
/// obligation (its base name is not in the obligated-name set `obl`)?
/// Under both rules a def using a refined alias in its signature stays, like an inline refinement, so the
/// anti-skip counters (which count such defs) never exceed what the verifiers see.
[[nodiscard]] bool xac_prune_cand_in_p(AlVal f, bool lib, XacStrset obl, XacStrset ra) {
  return (xac_prune_candidate_p(f) &&
    (!(xac_def_alias_refined_p(f, ra, true))) &&
    (lib || (!(al_has(obl, xac_prune_def_name(f))))));
}

/// Split top-level forms into (candidates . roots): candidates are the prunable defs directly inside
/// (module ...) forms (xac-prune-cand-in-p); roots are every other form (module export lists excluded).
[[nodiscard]] std::pair<std::vector<AlVal>, std::vector<AlVal>> xac_prune_split_loop(std::vector<AlVal> forms, XacStrset libs, XacStrset obl, XacStrset ra, std::vector<AlVal> cands, std::vector<AlVal> roots) {
  if (al_list_empty(forms)) {
    return std::pair<std::vector<AlVal>, std::vector<AlVal>>{cands, roots};
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_eq(al_head(f), al_sym("module")) && al_is_pair(al_tail(f))) {
      const auto sub = xac_prune_split_body(
        al_tail(al_tail(f)),
        xac_prune_lib_mod_p(f, libs),
        obl,
        ra,
        cands,
        roots
      );
      return xac_prune_split_loop(al_tail(forms), libs, obl, ra, al_head(sub), al_tail(sub));
    } else {
      return xac_prune_split_loop(al_tail(forms), libs, obl, ra, cands, al_cons(f, roots));
    }
  }
}

/// Classify the forms of one module body for xac-prune-split-loop.
[[nodiscard]] std::pair<std::vector<AlVal>, std::vector<AlVal>> xac_prune_split_body(AlVal body, bool lib, XacStrset obl, XacStrset ra, std::vector<AlVal> cands, std::vector<AlVal> roots) {
  if (!al_is_pair(body)) {
    return std::pair<std::vector<AlVal>, std::vector<AlVal>>{cands, roots};
  } else if (xac_prune_cand_in_p(al_head(body), lib, obl, ra)) {
    return xac_prune_split_body(al_tail(body), lib, obl, ra, al_cons(al_head(body), cands), roots);
  } else if (al_is_pair(al_head(body)) && al_eq(al_head(al_head(body)), al_sym("export"))) {
    return xac_prune_split_body(al_tail(body), lib, obl, ra, cands, roots);
  } else {
    return xac_prune_split_body(al_tail(body), lib, obl, ra, cands, al_cons(al_head(body), roots));
  }
}

/// One pass of the reachability fixpoint over indexed candidates: keep (and scan) every candidate whose base
/// name is referenced. Returns (changed kept-ids names).
[[nodiscard]] std::vector<AlVal> xac_prune_pass(std::vector<AlVal> cands, int64_t idx, std::unordered_map<int64_t, bool> kept_ids, XacStrset names, bool changed) {
  if (al_list_empty(cands)) {
    return std::vector<AlVal>{changed, kept_ids, names};
  } else {
    const auto f = al_head(cands);
    const auto nm = xac_prune_def_name(f);
    if (al_has(kept_ids, idx) || (!(al_has(names, nm)))) {
      return xac_prune_pass(al_tail(cands), al_fx_add(idx, int64_t{1}), kept_ids, names, changed);
    } else {
      return xac_prune_pass(
        al_tail(cands),
        al_fx_add(idx, int64_t{1}),
        al_put(kept_ids, idx, true),
        xac_prune_scan_syms(std::vector<AlVal>{f}, names),
        true
      );
    }
  }
}

/// Iterate xac-prune-pass to a fixpoint; returns the final referenced-name set (kept candidates are exactly
/// those whose base name it contains).
[[nodiscard]] XacStrset xac_prune_fix(std::vector<AlVal> cands, std::unordered_map<int64_t, bool> kept_ids, XacStrset names) {
  const auto r = xac_prune_pass(cands, int64_t{0}, kept_ids, names, false);
  if (al_truthy(al_at_c<0>(r))) {
    return xac_prune_fix(cands, al_at_c<1>(r), al_at_c<2>(r));
  } else {
    return al_at_c<2>(r);
  }
}

/// Base names of all candidates (kept or not) for export-list filtering.
[[nodiscard]] XacStrset xac_prune_cand_names(std::vector<AlVal> cands, XacStrset acc) {
  if (al_list_empty(cands)) {
    return acc;
  } else {
    return xac_prune_cand_names(
      al_tail(cands),
      al_put(acc, xac_prune_def_name(al_head(cands)), true)
    );
  }
}

/// Drop exported names that only refer to pruned defs.
[[nodiscard]] std::vector<AlVal> xac_prune_export_syms(AlVal xs, XacStrset dropped, std::vector<AlVal> acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else if (al_is_sym(al_head(xs)) && al_has(dropped, xac_sym_base_name(al_head(xs)))) {
    return xac_prune_export_syms(al_tail(xs), dropped, acc);
  } else {
    return xac_prune_export_syms(al_tail(xs), dropped, al_cons(al_head(xs), acc));
  }
}

/// Rewrite one module body, dropping pruned candidate defs and their export entries.
[[nodiscard]] std::vector<AlVal> xac_prune_body(AlVal body, bool lib, XacStrset obl, XacStrset ra, XacStrset kept, XacStrset dropped, std::vector<AlVal> acc) {
  if (!al_is_pair(body)) {
    return al_reverse(acc);
  } else if (xac_prune_cand_in_p(al_head(body), lib, obl, ra) &&
    (!(al_has(kept, xac_prune_def_name(al_head(body)))))) {
    return xac_prune_body(al_tail(body), lib, obl, ra, kept, dropped, acc);
  } else if (al_is_pair(al_head(body)) && al_eq(al_head(al_head(body)), al_sym("export"))) {
    return xac_prune_body(
      al_tail(body),
      lib,
      obl,
      ra,
      kept,
      dropped,
      al_cons(al_cons(al_sym("export"), xac_prune_export_syms(al_tail(al_head(body)), dropped, {})), acc)
    );
  } else {
    return xac_prune_body(al_tail(body), lib, obl, ra, kept, dropped, al_cons(al_head(body), acc));
  }
}

/// Rewrite top-level forms with every module body pruned.
[[nodiscard]] std::vector<AlVal> xac_prune_forms_loop(std::vector<AlVal> forms, XacStrset libs, XacStrset obl, XacStrset ra, XacStrset kept, XacStrset dropped, std::vector<AlVal> acc) {
  if (al_list_empty(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    return xac_prune_forms_loop(
      al_tail(forms),
      libs,
      obl,
      ra,
      kept,
      dropped,
      al_cons([&]() -> AlVal {
        if (al_is_pair(f) && al_eq(al_head(f), al_sym("module")) && al_is_pair(al_tail(f))) {
          return al_cons(al_sym("module"), al_cons(al_head(al_tail(f)), xac_prune_body(
            al_tail(al_tail(f)),
            xac_prune_lib_mod_p(f, libs),
            obl,
            ra,
            kept,
            dropped,
            {}
          )));
        } else {
          return f;
        }
      }(), acc)
    );
  }
}

/// Names of pruned (unreachable) candidates that no kept candidate shares a base name with.
[[nodiscard]] XacStrset xac_prune_dropped(std::vector<std::string> names, XacStrset kept, XacStrset acc) {
  if (al_list_empty(names)) {
    return acc;
  } else if (al_has(kept, al_head(names))) {
    return xac_prune_dropped(al_tail(names), kept, acc);
  } else {
    return xac_prune_dropped(al_tail(names), kept, al_put(acc, al_head(names), true));
  }
}

/// Prune a parsed program whose library modules are `libs`: returns (cons pruned-forms dropped-count).
[[nodiscard]] std::pair<std::vector<AlVal>, int64_t> xac_prune_verify_forms(std::vector<AlVal> forms, XacStrset libs) {
  const auto obl = xac_prune_obligated_names(forms);
  const auto ra = xac_refined_alias_names(forms);
  const auto sp = xac_prune_split_loop(forms, libs, obl, ra, {}, {});
  const auto cands = al_head(sp);
  const auto names0 = xac_prune_scan_syms(al_tail(sp), AlMap{});
  const auto kept = xac_prune_fix(cands, {}, names0);
  const auto dropped = xac_prune_dropped(al_map_keys(xac_prune_cand_names(cands, AlMap{})), kept, AlMap{});
  if (al_list_empty(al_map_keys(dropped))) {
    return std::pair<std::vector<AlVal>, int64_t>{forms, int64_t{0}};
  } else {
    return std::pair<std::vector<AlVal>, int64_t>{xac_prune_forms_loop(forms, libs, obl, ra, kept, dropped, {}), al_len(al_map_keys(dropped))};
  }
}

/// Library module names: declared in the bundle, imported by some bundled form, and not declared in the entry.
[[nodiscard]] XacStrset xac_prune_lib_filter(std::vector<std::string> mods, XacStrset entry_mods, XacStrset imported, XacStrset acc) {
  if (al_list_empty(mods)) {
    return acc;
  } else if (al_has(imported, al_head(mods)) && (!(al_has(entry_mods, al_head(mods))))) {
    return xac_prune_lib_filter(
      al_tail(mods),
      entry_mods,
      imported,
      al_put(acc, al_head(mods), true)
    );
  } else {
    return xac_prune_lib_filter(al_tail(mods), entry_mods, imported, acc);
  }
}

/// Set of the strings in a list.
[[nodiscard]] XacStrset xac_prune_str_set(std::vector<std::string> xs, XacStrset acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return xac_prune_str_set(al_tail(xs), al_put(acc, al_head(xs), true));
  }
}

/// The exact text the bundler appends for an entry file `raw`: a shebang line blanked to a newline and a
/// final newline added when missing (mirrors xac-concat-pair-contents-loop).
[[nodiscard]] std::string xac_prune_entry_part(std::string raw) {
  const auto n = al_len(raw);
  const auto sb = xac_skip_shebang(raw, n);
  const auto txt = al_if((sb > int64_t{0}), [&]() { return al_cat("\n", al_sub(raw, sb, n)); }, [&]() { return raw; });
  const auto tn = al_len(txt);
  if ((tn > int64_t{0}) && (al_at(txt, al_fx_sub(tn, int64_t{1})) == int64_t{10})) {
    return txt;
  } else {
    return al_cat(txt, "\n");
  }
}

/// Library module names from the bundle text and the entry part it ends with: declared in the bundle,
/// imported by some bundled form, and not declared by the entry part. Empty when either side fails to parse.
[[nodiscard]] XacStrset xac_prune_lib_mods_text(std::string btxt, std::string part) {
  const auto er = xac_parse_lisp(part);
  const auto br = xac_parse_lisp(btxt);
  const auto es = al_if(al_truthy(al_head(er)), [&]() { return xac_scan_ast_mods_imports(al_tail(er)); }, [&]() { return al_cons(nullptr, nullptr); });
  const auto bs = al_if(al_truthy(al_head(br)), [&]() { return xac_scan_ast_mods_imports(al_tail(br)); }, [&]() { return al_cons(nullptr, nullptr); });
  if (al_truthy(al_head(es)) && al_truthy(al_head(bs))) {
    return xac_prune_lib_filter(
      al_map_keys(al_at_c<0>(al_tail(bs))),
      al_at_c<0>(al_tail(es)),
      xac_prune_str_set(al_at_c<1>(al_tail(bs)), AlMap{}),
      AlMap{}
    );
  } else {
    return AlMap{};
  }
}

/// Names of the modules a bundled verification input took from imported library files. `bundle` is the
/// private staged bundle and `entry-raw` the entry source the bundler held in memory when it wrote that
/// bundle (slot 3 of its record), so no re-read of the entry file is involved. A bundle that does not end
/// with the entry part, an unreadable bundle, or a parse failure yields the empty set (no module is treated
/// as a library; every module gets the obligation-aware rule).
// effects: (!fs-ro !try)
[[nodiscard]] XacStrset xac_prune_lib_mods(std::string bundle, AlVal entry_raw) {
  const auto rb = al_try([=]() -> AlVal {
    return al_read_file(bundle);
  });
  if (al_eq(al_at_c<0>(rb), al_sym("ok")) && al_is_str(al_at_c<1>(rb)) && al_is_str(entry_raw)) {
    const auto btxt = al_at_c<1>(rb);
    const auto part = xac_prune_entry_part(entry_raw);
    const auto lb = al_len(btxt);
    const auto lp = al_len(part);
    if ((lb >= lp) && al_equal(al_sub(btxt, al_fx_sub(lb, lp), lb), part)) {
      return xac_prune_lib_mods_text(btxt, part);
    } else {
      return AlMap{};
    }
  } else {
    return AlMap{};
  }
}

/// Library module names for a verify run: empty for a self-contained entry (no bundle record), otherwise
/// xac-prune-lib-mods over the staged bundle and the bundler's in-memory entry text.
// effects: (!fs-ro !try)
[[nodiscard]] XacStrset xac_verify_lib_mods(std::string bundle, AlVal bpair) {
  if (al_is_pair(bpair) && al_is_vec(al_head(bpair)) && (al_len(al_head(bpair)) >= int64_t{4})) {
    return xac_prune_lib_mods(bundle, al_at_c<3>(al_head(bpair)));
  } else {
    return AlMap{};
  }
}

/// Write the pruned extractor input next to `src` (or return `src` unchanged when nothing is pruned), with
/// `libs` the library module names (xac-prune-lib-mods), failing closed unless the pruned program
/// round-trips through the reader.
// effects: !fs
[[nodiscard]] XacResult<AlVal> xac_prune_verify_file(std::string src, XacStrset libs, std::string dir, std::string tag) {
  return xac_let_ok_with(
    e(al_cons(nullptr, al_cat("parse error in ", src, ": ", e))),
    forms(xac_parse_lisp(al_read_file(src)))(),
    [&]() -> AlVal {
      const auto pr = xac_prune_verify_forms(forms, libs);
      if (al_tail(pr) == int64_t{0}) {
        return al_cons(true, src);
      } else {
        const auto text = format_program(al_head(pr));
        const auto dest = xac_path_join(dir, al_cat(tag, "_pruned.aln"));
        return xac_let_ok(
          roundtrip(xac_parse_lisp(text))(),
          [&]() -> AlVal {
            if (al_equal(roundtrip, al_head(pr))) {
              (void)(al_write_file(dest, text));
              return al_cons(true, dest);
            } else {
              return al_cons(nullptr, "pruned verification source changed a kept form");
            }
          }()
        );
      }
    }()
  );
}

/// Strip top-level proof law declarations into a verified round-trippable runtime source file for pure compilation.
// effects: !fs
[[nodiscard]] XacResult<AlVal> xac_verify_runtime_source(std::string source, std::string dir) {
  return xac_let_ok_with(
    e(al_cons(nullptr, al_cat("parse error in ", source, ": ", e))),
    forms(xac_parse_lisp(al_read_file(source)))(),
    xac_let_ok(
      (projected(xac_verify_project_forms(forms, {}, int64_t{0}, AlMap{})))(),
      [&]() -> AlVal {
        const auto laws = al_tail(projected);
        if (laws == int64_t{0}) {
          return al_cons(true, al_cons(source, laws));
        } else {
          const auto runtime_src = xac_path_join(dir, "runtime.aln");
          const auto runtime_forms = al_head(projected);
          const auto runtime_text = format_program(runtime_forms);
          return xac_let_ok(
            roundtrip(xac_parse_lisp(runtime_text))(),
            [&]() -> AlVal {
              if (al_equal(roundtrip, runtime_forms)) {
                (void)(al_write_file(runtime_src, runtime_text));
                return al_cons(true, al_cons(runtime_src, laws));
              } else {
                return al_cons(nullptr, "runtime source projection changed an executable form");
              }
            }()
          );
        }
      }()
    )
  );
}

/// Count functions with any contract/refinement and top-level law declarations across a parsed program.
[[nodiscard]] std::pair<int64_t, int64_t> xac_count_native_loop(std::vector<AlVal> forms, int64_t s_acc, int64_t l_acc, AlVal cur_mod, XacStrintmap base_tmap, XacStrintmap tmap, XacOpts mexps, XacModtypemap mtyps, XacStrset ra) {
  if (al_list_empty(forms)) {
    return std::pair<int64_t, int64_t>{s_acc, l_acc};
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (al_is_pair(f) &&
      al_eq(al_head(f), al_sym("module")) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f))) &&
      al_is_pair(al_tail(al_tail(f)))) {
      const auto mname = al_string_downcase(al_str(al_head(al_tail(f))));
      const auto mt = al_get(mtyps, mname);
      const auto mod_t0 = al_if(al_is_null(mt), [&]() { return base_tmap; }, [&]() { return xac_bind_imported_tkeys(al_map_keys(mt), mname, nullptr, true, base_tmap); });
      const auto mod_t = xac_resolve_imp_tmap_loop(al_tail(al_tail(f)), mname, mod_t0, mexps, mtyps);
      const auto sub = xac_count_native_loop(
        al_tail(al_tail(f)),
        int64_t{0},
        int64_t{0},
        mname,
        mod_t,
        mod_t,
        mexps,
        mtyps,
        ra
      );
      return xac_count_native_loop(
        rem,
        (s_acc + al_head(sub)),
        (l_acc + al_tail(sub)),
        cur_mod,
        base_tmap,
        tmap,
        mexps,
        mtyps,
        ra
      );
    } else if (al_is_pair(f) && al_eq(al_head(f), al_sym("import"))) {
      const auto nt = xac_apply_imp_types(f, cur_mod, tmap, mexps, mtyps);
      return xac_count_native_loop(rem, s_acc, l_acc, cur_mod, base_tmap, nt, mexps, mtyps, ra);
    } else if (xac_is_law_form_p(f)) {
      return xac_count_native_loop(
        rem,
        s_acc,
        (l_acc + int64_t{1}),
        cur_mod,
        base_tmap,
        tmap,
        mexps,
        mtyps,
        ra
      );
    } else if (xac_is_impl_form_p(f)) {
      const auto sub = xac_count_native_loop(
        xac_impl_clauses(f),
        int64_t{0},
        int64_t{0},
        cur_mod,
        base_tmap,
        tmap,
        mexps,
        mtyps,
        ra
      );
      return xac_count_native_loop(
        rem,
        (s_acc + al_head(sub)),
        (l_acc + al_tail(sub)),
        cur_mod,
        base_tmap,
        tmap,
        mexps,
        mtyps,
        ra
      );
    } else if (xac_is_trait_form_p(f)) {
      const auto sub = xac_count_native_loop(
        xac_trait_clauses(f),
        int64_t{0},
        int64_t{0},
        cur_mod,
        base_tmap,
        tmap,
        mexps,
        mtyps,
        ra
      );
      return xac_count_native_loop(
        rem,
        (s_acc + al_head(sub)),
        (l_acc + al_tail(sub)),
        cur_mod,
        base_tmap,
        tmap,
        mexps,
        mtyps,
        ra
      );
    } else {
      return xac_count_native_loop(
        rem,
        al_if((xac_defun_has_any_contract_with(f, tmap) || xac_def_alias_refined_p(f, ra, true)), [&]() { return (s_acc + int64_t{1}); }, [&]() { return s_acc; }),
        l_acc,
        cur_mod,
        base_tmap,
        tmap,
        mexps,
        mtyps,
        ra
      );
    }
  }
}

/// Parse a source file and count declared specs and laws for --verify-native completeness checks.
// effects: !fs-ro
[[nodiscard]] XacResult<AlVal> xac_count_native_specs_and_laws_file(std::string path) {
  return xac_let_ok_with(
    e(al_cons(nullptr, al_cat("parse error in ", path, ": ", e))),
    forms(xac_parse_lisp(al_read_file(path)))(),
    [&]() -> AlVal {
      const auto st = xac_collect_mod_tdecls_state(forms, nullptr, AlMap{}, AlMap{});
      const auto base_t = al_head(st);
      const auto mtyps = al_tail(st);
      const auto top_t = xac_resolve_imp_tmap_loop(forms, nullptr, base_t, AlMap{}, mtyps);
      return al_cons(true, xac_count_native_loop(
        forms,
        int64_t{0},
        int64_t{0},
        nullptr,
        base_t,
        top_t,
        AlMap{},
        mtyps,
        xac_refined_alias_names(forms)
      ));
    }()
  );
}

/// Advance past consecutive ASCII decimal digits starting at index i.
[[nodiscard]] int64_t xac_scan_digits_end(std::string s, int64_t i, int64_t n) {
  if ((i < n) && (al_at(s, i) >= int64_t{48}) && (al_at(s, i) <= int64_t{57})) {
    return xac_scan_digits_end(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Find the first whitespace-delimited key=<uint> metric in tool output.
[[nodiscard]] AlVal xac_extract_stat_uint_loop(std::string text, std::string key, int64_t klen, int64_t start) {
  const auto hit = xac_str_find_from(text, key, start);
  if (hit < int64_t{0}) {
    return nullptr;
  } else {
    const auto ok_bnd = al_or(
      (hit == int64_t{0}),
      [&]() -> AlVal {
        return xac_ws_byte_p(al_at(text, al_fx_sub(hit, int64_t{1})));
      }
    );
    const auto dstart = al_fx_add(hit, klen);
    if (al_truthy(ok_bnd)) {
      const auto dend = xac_scan_digits_end(text, dstart, al_len(text));
      const auto num_s = al_sub(text, dstart, dend);
      if ((dend > dstart) && ((dend == al_len(text)) || al_truthy(xac_ws_byte_p(al_at(text, dend))))) {
        return xac_parse_uint(num_s);
      } else {
        return xac_extract_stat_uint_loop(text, key, klen, dstart);
      }
    } else {
      return xac_extract_stat_uint_loop(text, key, klen, dstart);
    }
  }
}

/// Extract the first unsigned integer metric matching key from verifier or optimizer stats output.
[[nodiscard]] AlVal xac_extract_stat_uint(std::string text, std::string key) {
  return xac_extract_stat_uint_loop(text, key, al_len(key), int64_t{0});
}

/// Scan tool output for the last whitespace-delimited key=<uint> metric to resist forged earlier lines.
[[nodiscard]] AlVal xac_extract_stat_uint_last_loop(std::string text, std::string key, int64_t klen, int64_t start, AlVal last_v) {
  const auto hit = xac_str_find_from(text, key, start);
  if (hit < int64_t{0}) {
    return last_v;
  } else {
    const auto ok_bnd = al_or(
      (hit == int64_t{0}),
      [&]() -> AlVal {
        return xac_ws_byte_p(al_at(text, al_fx_sub(hit, int64_t{1})));
      }
    );
    const auto dstart = al_fx_add(hit, klen);
    if (al_truthy(ok_bnd)) {
      const auto dend = xac_scan_digits_end(text, dstart, al_len(text));
      const auto num_s = al_sub(text, dstart, dend);
      const auto v = al_if(((dend > dstart) && ((dend == al_len(text)) || al_truthy(xac_ws_byte_p(al_at(text, dend))))), [&]() { return xac_parse_uint(num_s); }, [&]() { return nullptr; });
      return xac_extract_stat_uint_last_loop(
        text,
        key,
        klen,
        al_if(al_is_null(v), [&]() { return dstart; }, [&]() { return dend; }),
        al_if(al_is_null(v), [&]() { return last_v; }, [&]() { return v; })
      );
    } else {
      return xac_extract_stat_uint_last_loop(text, key, klen, dstart, last_v);
    }
  }
}

/// Extract the final unsigned integer metric matching key from verifier or optimizer stats output.
[[nodiscard]] AlVal xac_extract_stat_uint_last(std::string text, std::string key) {
  return xac_extract_stat_uint_last_loop(text, key, al_len(key), int64_t{0}, nullptr);
}

/// Return the first existing regular file path from a candidate list.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_probe_regular(XacStrlist paths) {
  if (al_is_null(paths)) {
    return nullptr;
  } else if (al_truthy(xac_regular_file_p(al_head(paths)))) {
    return al_head(paths);
  } else {
    return xac_probe_regular(al_tail(paths));
  }
}

/// Locate bench/verify/alien_opt_rules.lean relative to the running binary for --verify --opt certification.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_resolve_opt_rules_lean(std::string self_dir) {
  const auto d = xac_real_self_dir(self_dir);
  if (al_truthy(xac_abs_path_p(d))) {
    return xac_probe_regular(
      al_list(
        xac_path_join(d, "../bench/verify/alien_opt_rules.lean"),
        xac_path_join(d, "bench/verify/alien_opt_rules.lean")
      )
    );
  } else {
    return nullptr;
  }
}

/// Check whether a list of strings contains an exact match for needle.
[[nodiscard]] bool xac_str_list_contains_p(XacStrlist xs, std::string needle) {
  return al_truthy(xac_list_contains_p(xs, needle));
}

/// Check whether string s ends with suffix suf.
[[nodiscard]] bool xac_str_ends_with_p(std::string s, std::string suf) {
  const auto slen = al_len(s);
  const auto suflen = al_len(suf);
  return ((slen >= suflen) && al_equal(al_sub(s, al_fx_sub(slen, suflen), slen), suf));
}

/// Check whether string s starts with prefix pfx.
[[nodiscard]] bool xac_str_starts_with_p(std::string s, std::string pfx) {
  const auto slen = al_len(s);
  const auto plen = al_len(pfx);
  return ((slen >= plen) && al_equal(al_sub(s, int64_t{0}, plen), pfx));
}

/// Tail-recursively count elements of a list matching a pure predicate.
template <typename A = AlVal>
[[nodiscard]] int64_t xac_list_count_p(std::vector<A> xs, std::type_identity_t<std::function<bool(A)>> pred, int64_t acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return xac_list_count_p(
      al_tail(xs),
      pred,
      al_if(al_truthy(pred(al_head(xs))), [&]() { return (acc + int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Count optimizer soundness theorems matching the opt_*_sound naming convention.
[[nodiscard]] int64_t xac_count_opt_sound_thms(XacStrlist thm_names, int64_t acc) {
  return xac_list_count_p(
    thm_names,
    [=](auto nm) -> AlVal {
      return (xac_str_starts_with_p(al_narrow<std::string>(nm), "opt_") &&
        xac_str_ends_with_p(al_narrow<std::string>(nm), "_sound"));
    },
    acc
  );
}

/// Run alien-opt with --emit-lean-proof for --verify --opt, asserting rewritten == verified and disallowing --opt-laws.
// effects: (!io !fs !exec !try)
[[nodiscard]] XacResult<AlVal> xac_run_opt_for_verify(XacOpts opts, std::string self_dir, std::string src_path) {
  if (!(al_is_null(al_get(opts, "opt-laws")))) {
    return al_cons(nullptr, "--verify --opt does not allow --opt-laws (custom uncertified rewrite laws cannot be kernel-certified)");
  } else {
    return xac_let_ok(
      (opt_bin(xac_resolve_opt_bin(opts, self_dir)))(tmp_dir(xac_mktemp_dir("xa_cli_opt"))),
      [&]() -> AlVal {
        const auto tmp_opt = xac_path_join(tmp_dir, "opt.aln");
        const auto tmp_cert = xac_path_join(tmp_dir, "opt_cert.lean");
        const auto want_stats = al_get(opts, "opt-stats");
        const auto cmd = al_list(
          opt_bin,
          "--file",
          src_path,
          "--out",
          tmp_opt,
          "--emit-lean-proof",
          tmp_cert,
          "--stats"
        );
        const auto ex = al_sys_exec(cmd, "");
        const auto rc = al_nth(int64_t{0}, ex);
        const auto out = al_nth(int64_t{1}, ex);
        const auto err = al_nth(int64_t{2}, ex);
        if ((!(rc == int64_t{0})) ||
          (!al_truthy(xac_regular_file_p(tmp_opt))) ||
          (!al_truthy(xac_regular_file_p(tmp_cert)))) {
          (void)(xac_rm_temp_dir(tmp_dir));
          if (al_is_null(al_get(opts, "json"))) {
            (void)(xac_forward_io(out, err));
          }
          return al_cons(nullptr, al_if(al_truthy(al_get(opts, "json")), [&]() { return xac_pick_err_msg(out, err, "alien-opt proof-carrying optimization failed"); }, [&]() { return "alien-opt proof-carrying optimization failed"; }));
        } else {
          const auto combined = al_cat(out, "\n", err);
          const auto rw = xac_extract_stat_uint(combined, "rewritten=");
          const auto vf = xac_extract_stat_uint(combined, "verified=");
          if (al_is_null(rw) || al_is_null(vf) || (!(rw == vf))) {
            (void)(xac_safe_unlink(tmp_opt));
            (void)(xac_safe_unlink(tmp_cert));
            (void)(xac_rm_temp_dir(tmp_dir));
            return al_cons(nullptr, al_cat("alien-opt rewrite verification failed (rewritten=", al_if(al_is_null(rw), [&]() { return "missing"; }, [&]() { return al_str(rw); }), ", verified=", al_if(al_is_null(vf), [&]() { return "missing"; }, [&]() { return al_str(vf); }), ")"));
          } else {
            if (al_truthy(want_stats) && al_is_null(al_get(opts, "json"))) {
              (void)(xac_write_stdout(out));
              (void)(xac_write_stderr(err));
            }
            return al_cons(true, std::vector<AlVal>{al_cons(tmp_dir, tmp_opt), rw});
          }
        }
      }()
    );
  }
}

/// Lex Lean 4 source (handling comments, raw/interpolated strings, and guillemets) to collect public theorems, namespace, and forbidden tokens.
[[nodiscard]] std::vector<AlVal> xac_lean_scan_loop(std::string s, int64_t i, int64_t n, int64_t thm, XacStrlist thm_names, XacStrlist forb, std::string mod_name, int64_t expect, std::vector<int64_t> istk) {
  if (i >= n) {
    return std::vector<AlVal>{
      thm,
      al_reverse(thm_names),
      al_reverse(forb),
      al_if((al_len(mod_name) == int64_t{0}), [&]() { return "AlienExtracted"; }, [&]() { return mod_name; }),
    };
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{45}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{45})) {
      return xac_lean_scan_loop(
        s,
        xac_lean_skip_line_comment(s, al_fx_add(i, int64_t{2}), n),
        n,
        thm,
        thm_names,
        forb,
        mod_name,
        expect,
        istk
      );
    } else if ((c == int64_t{47}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{45})) {
      return xac_lean_scan_loop(
        s,
        xac_lean_skip_block_comment(s, al_fx_add(i, int64_t{2}), n, int64_t{1}),
        n,
        thm,
        thm_names,
        forb,
        mod_name,
        expect,
        istk
      );
    } else if ((c == int64_t{194}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{171})) {
      return xac_lean_scan_loop(
        s,
        al_fx_add(i, int64_t{2}),
        n,
        thm,
        thm_names,
        forb,
        mod_name,
        expect,
        istk
      );
    } else if ((c == int64_t{194}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{187})) {
      return xac_lean_scan_loop(
        s,
        al_fx_add(i, int64_t{2}),
        n,
        thm,
        thm_names,
        forb,
        mod_name,
        int64_t{0},
        istk
      );
    } else if ((c == int64_t{123}) && (!al_list_empty(istk))) {
      return xac_lean_scan_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        thm,
        thm_names,
        forb,
        mod_name,
        int64_t{0},
        al_cons(al_fx_add(al_head(istk), int64_t{1}), al_tail(istk))
      );
    } else if ((c == int64_t{125}) && (!al_list_empty(istk))) {
      if (al_head(istk) == int64_t{0}) {
        const auto ir = xac_lean_skip_interp_str(s, al_fx_add(i, int64_t{1}), n);
        if (al_truthy(al_head(ir))) {
          return xac_lean_scan_loop(s, al_tail(ir), n, thm, thm_names, forb, mod_name, int64_t{0}, istk);
        } else {
          return xac_lean_scan_loop(
            s,
            al_tail(ir),
            n,
            thm,
            thm_names,
            forb,
            mod_name,
            int64_t{0},
            al_tail(istk)
          );
        }
      } else {
        return xac_lean_scan_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          thm,
          thm_names,
          forb,
          mod_name,
          int64_t{0},
          al_cons(al_fx_sub(al_head(istk), int64_t{1}), al_tail(istk))
        );
      }
    } else if ((c == int64_t{33}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{34}) &&
      (i > int64_t{0}) &&
      al_truthy(xac_lean_ident_char_p(al_at(s, al_fx_sub(i, int64_t{1}))))) {
      const auto ir = xac_lean_skip_interp_str(s, al_fx_add(i, int64_t{2}), n);
      if (al_truthy(al_head(ir))) {
        return xac_lean_scan_loop(
          s,
          al_tail(ir),
          n,
          thm,
          thm_names,
          forb,
          mod_name,
          int64_t{0},
          al_cons(int64_t{0}, istk)
        );
      } else {
        return xac_lean_scan_loop(s, al_tail(ir), n, thm, thm_names, forb, mod_name, int64_t{0}, istk);
      }
    } else if ((c == int64_t{114}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{35})) {
      const auto hr = xac_lean_count_hashes(s, al_fx_add(i, int64_t{1}), n, int64_t{0});
      const auto hashes = al_head(hr);
      const auto qpos = al_tail(hr);
      if ((hashes > int64_t{0}) && (qpos < n) && (al_at(s, qpos) == int64_t{34})) {
        return xac_lean_scan_loop(
          s,
          xac_lean_skip_raw_str(s, al_fx_add(qpos, int64_t{1}), n, hashes),
          n,
          thm,
          thm_names,
          forb,
          mod_name,
          int64_t{0},
          istk
        );
      } else {
        const auto end = xac_lean_scan_ident_end(s, al_fx_add(i, int64_t{1}), n);
        const auto tok = al_sub(s, i, end);
        const auto nforb = al_if(al_truthy(xac_lean_forbidden_tok_p(tok)), [&]() { return al_cons(tok, forb); }, [&]() { return forb; });
        if (expect == int64_t{1}) {
          return xac_lean_scan_loop(
            s,
            end,
            n,
            (thm + int64_t{1}),
            al_cons(tok, thm_names),
            nforb,
            mod_name,
            int64_t{0},
            istk
          );
        } else if (expect == int64_t{2}) {
          const auto mn = al_if((al_len(mod_name) == int64_t{0}), [&]() { return tok; }, [&]() { return mod_name; });
          return xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mn, int64_t{0}, istk);
        } else {
          return xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mod_name, int64_t{0}, istk);
        }
      }
    } else if (c == int64_t{34}) {
      return xac_lean_scan_loop(
        s,
        xac_lean_skip_str(s, al_fx_add(i, int64_t{1}), n),
        n,
        thm,
        thm_names,
        forb,
        mod_name,
        int64_t{0},
        istk
      );
    } else if (c == int64_t{39}) {
      return xac_lean_scan_loop(
        s,
        xac_lean_skip_char(s, al_fx_add(i, int64_t{1}), n),
        n,
        thm,
        thm_names,
        forb,
        mod_name,
        int64_t{0},
        istk
      );
    } else if (al_truthy(xac_lean_ident_start_p(c))) {
      const auto end = xac_lean_scan_ident_end(s, al_fx_add(i, int64_t{1}), n);
      const auto tok = al_sub(s, i, end);
      const auto nforb = al_if(al_truthy(xac_lean_forbidden_tok_p(tok)), [&]() { return al_cons(tok, forb); }, [&]() { return forb; });
      if (expect == int64_t{1}) {
        return xac_lean_scan_loop(
          s,
          end,
          n,
          (thm + int64_t{1}),
          al_cons(tok, thm_names),
          nforb,
          mod_name,
          int64_t{0},
          istk
        );
      } else if (expect == int64_t{2}) {
        const auto mn = al_if((al_len(mod_name) == int64_t{0}), [&]() { return tok; }, [&]() { return mod_name; });
        return xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mn, int64_t{0}, istk);
      } else if (al_equal(tok, "private")) {
        return xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mod_name, int64_t{3}, istk);
      } else if (al_equal(tok, "theorem")) {
        return xac_lean_scan_loop(
          s,
          end,
          n,
          thm,
          thm_names,
          nforb,
          mod_name,
          ((expect == int64_t{3}) ? int64_t{0} : int64_t{1}),
          istk
        );
      } else if (al_equal(tok, "namespace")) {
        return xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mod_name, int64_t{2}, istk);
      } else {
        return xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mod_name, int64_t{0}, istk);
      }
    } else if (al_truthy(xac_ws_byte_p(c))) {
      return xac_lean_scan_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        thm,
        thm_names,
        forb,
        mod_name,
        expect,
        istk
      );
    } else {
      return xac_lean_scan_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        thm,
        thm_names,
        forb,
        mod_name,
        int64_t{0},
        istk
      );
    }
  }
}

/// A `<fn>_spec` theorem name: the extracted proof of a declared user contract. Such a theorem is never a
/// synthetic helper, whatever namespace its function lives in.
[[nodiscard]] bool xac_spec_suffix_p(std::string tname) {
  return ((al_len(tname) >= int64_t{6}) && xac_str_ends_with_p(tname, "_spec"));
}

/// Identify built-in extracted Lean 4 prelude helper theorems, and the synthetic Wave-T9C `__xat_*`
/// monomorphized trait helpers, excluded from user theorem counts. A `*_spec` theorem is excluded from that
/// exclusion: `__xat_impl_<trait>_<ty>_<method>_spec` proves a contract the user declared on a trait impl
/// method, so dropping it would let the proof-count gate pass a program whose contract was never proved.
[[nodiscard]] bool xac_prelude_thm_p(std::string tname) {
  return (al_equal(tname, "aTruth_aBool") ||
    al_equal(tname, "aTruth_if_true_nil") ||
    xac_str_starts_with_p(tname, "__xal_vlen_") ||
    (xac_str_starts_with_p(tname, "__xat_") && (!xac_spec_suffix_p(tname))) ||
    al_equal(tname, "aMapGetList_remove_ne") ||
    al_equal(tname, "aMapGetOrList_remove_ne") ||
    al_equal(tname, "aMapAnyDataTagCmp_sym") ||
    al_equal(tname, "aMapAnyDataTagCmp_str") ||
    al_equal(tname, "aMapAnyDataTagCmp_nil") ||
    al_equal(tname, "aMapHasList_put_eq") ||
    al_equal(tname, "aMapHasList_put_ne") ||
    al_equal(tname, "aMapHasList_remove_eq") ||
    al_equal(tname, "aMapHasList_remove_ne") ||
    al_equal(tname, "aI64VecLenTyped_set") ||
    al_equal(tname, "aI32VecLenTyped_set") ||
    al_equal(tname, "aU8VecLenTyped_set") ||
    al_equal(tname, "aF32VecLenTyped_set") ||
    al_equal(tname, "aF32VecLenTyped_scale") ||
    xac_str_starts_with_p(tname, "__xal_inv_") ||
    xac_prelude_t18_a_p(tname) ||
    xac_prelude_t18_b_p(tname) ||
    xac_prelude_t21c_p(tname));
}

/// Identify the Wave-T21C Lean 4 prelude length lemmas of the vector append/push/sub/take/drop/tail builtins,
/// emitted into every extraction and so excluded from user theorem counts.
// local
[[nodiscard]] bool xac_prelude_t21c_p(std::string tname) {
  return (al_equal(tname, "aVecAppend_vec_len") ||
    al_equal(tname, "aVecAppend_i64_len") ||
    al_equal(tname, "aVecAppend_i32_len") ||
    al_equal(tname, "aVecAppend_u8_len") ||
    al_equal(tname, "aVecPush_vec_len") ||
    al_equal(tname, "aVecPush_i64_len") ||
    al_equal(tname, "aVecPush_i32_len") ||
    al_equal(tname, "aVecPush_u8_len") ||
    al_equal(tname, "aVecSub_vec_len") ||
    al_equal(tname, "aVecSub_i64_len") ||
    al_equal(tname, "aVecAppendChecked_length") ||
    al_equal(tname, "aVecPushChecked_length") ||
    al_equal(tname, "aVecPushIntChecked_length") ||
    al_equal(tname, "aVecSubChecked_length") ||
    al_equal(tname, "aVecTakeChecked_length") ||
    al_equal(tname, "aVecDropChecked_length") ||
    al_equal(tname, "aVecTailChecked_length"));
}

/// Identify Wave-T18D Lean 4 prelude helper theorems (first half) excluded from user theorem counts.
// local
[[nodiscard]] bool xac_prelude_t18_a_p(std::string tname) {
  return (al_equal(tname, "aAllElems_getElemOpt") ||
    al_equal(tname, "aAllElems_mono") ||
    al_equal(tname, "aAllElems_set") ||
    al_equal(tname, "aAllList_append") ||
    al_equal(tname, "aAllList_car") ||
    al_equal(tname, "aAllList_cdr") ||
    al_equal(tname, "aAllList_cons") ||
    al_equal(tname, "aAllList_headOr") ||
    al_equal(tname, "aAllList_mono") ||
    al_equal(tname, "aAllList_nth") ||
    al_equal(tname, "aAllList_nthNat") ||
    al_equal(tname, "aAllList_revAcc") ||
    al_equal(tname, "aAllList_reverse") ||
    al_equal(tname, "aAllMapPairs_getList") ||
    al_equal(tname, "aAllMapPairs_getOrList") ||
    al_equal(tname, "aAllMapPairs_mono") ||
    al_equal(tname, "aAllMapPairs_remove") ||
    al_equal(tname, "aAllMapVals_del_isSym") ||
    al_equal(tname, "aAllMapVals_del_str") ||
    al_equal(tname, "aAllMapVals_del_sym") ||
    al_equal(tname, "aAllMapVals_getOr_isSym") ||
    al_equal(tname, "aAllMapVals_getOr_str") ||
    al_equal(tname, "aAllMapVals_getOr_sym") ||
    al_equal(tname, "aAllMapVals_get_isSym") ||
    al_equal(tname, "aAllMapVals_get_str") ||
    al_equal(tname, "aAllMapVals_get_sym") ||
    al_equal(tname, "aAllMapVals_mono") ||
    al_equal(tname, "aAllMapVals_put_isSym") ||
    al_equal(tname, "aAllMapVals_put_str") ||
    al_equal(tname, "aAllMapVals_put_sym") ||
    al_equal(tname, "aAllVec_getOr") ||
    al_equal(tname, "aAllVec_mono") ||
    al_equal(tname, "aAllVec_ref") ||
    al_equal(tname, "aAllVec_set") ||
    al_equal(tname, "aFix61Pred_in61"));
}

/// Identify Wave-T18D Lean 4 prelude helper theorems (second half) excluded from user theorem counts.
// local
[[nodiscard]] bool xac_prelude_t18_b_p(std::string tname) {
  return (al_equal(tname, "aFix61Pred_noErr") ||
    al_equal(tname, "aFix61Pred_unbox") ||
    al_equal(tname, "aIntPred_noErr") ||
    al_equal(tname, "aIntPred_unbox") ||
    al_equal(tname, "aIsMap_del_sym") ||
    al_equal(tname, "aIsMap_put_sym") ||
    al_equal(tname, "aKeyEq_sym_disjoint") ||
    al_equal(tname, "aKeyEq_sym_iff") ||
    al_equal(tname, "aLenAcc_shift") ||
    al_equal(tname, "aMapGetOrList_of_has") ||
    al_equal(tname, "aMapGetOrList_of_not_has") ||
    al_equal(tname, "aMapGetOr_sym_of_has") ||
    al_equal(tname, "aMapGetOr_sym_of_not_has") ||
    al_equal(tname, "aMapGet_del_sym_ne") ||
    al_equal(tname, "aMapGet_put_sym_ne") ||
    al_equal(tname, "aMapGet_put_sym_same") ||
    al_equal(tname, "aMapHasB_del_sym_ne") ||
    al_equal(tname, "aMapHasB_del_sym_same") ||
    al_equal(tname, "aMapHasB_put_sym_ne") ||
    al_equal(tname, "aMapHasB_put_sym_same") ||
    al_equal(tname, "aMapHasList_remove_imp") ||
    al_equal(tname, "aMapHasList_remove_sym_self") ||
    al_equal(tname, "aMapLenN_del_sym") ||
    al_equal(tname, "aMapLenN_put_sym") ||
    al_equal(tname, "aMapNoDupList_remove") ||
    al_equal(tname, "aMapNoDup_del_sym") ||
    al_equal(tname, "aMapNoDup_put_sym") ||
    al_equal(tname, "aMapPutChecked_eq") ||
    al_equal(tname, "aMapRemoveList_len_not_has") ||
    al_equal(tname, "aMapRemoveList_len_sym_has") ||
    al_equal(tname, "aStrPred_noErr") ||
    al_equal(tname, "aStrPred_unbox") ||
    al_equal(tname, "aSymPred_noErr") ||
    al_equal(tname, "aSymPred_val") ||
    al_equal(tname, "aVecLen_set_vec") ||
    al_equal(tname, "aVecSetChecked_eq"));
}

/// Identify non-prelude extracted Lean 4 contract specification theorems ending in '_spec'.
[[nodiscard]] bool xac_spec_thm_p(std::string tname) {
  return (xac_spec_suffix_p(tname) && (!xac_prelude_thm_p(tname)));
}

/// Count extracted user *_spec contract theorems in a scanned Lean 4 file.
[[nodiscard]] int64_t xac_count_spec_thms(XacStrlist thm_names, int64_t acc) {
  return xac_list_count_p(thm_names, xac_spec_thm_p, acc);
}

/// Count non-prelude theorems in a scanned Lean 4 file.
[[nodiscard]] int64_t xac_count_user_thms(XacStrlist thm_names, int64_t acc) {
  return xac_list_count_p(
    thm_names,
    [=](auto nm) -> AlVal {
      return (!xac_prelude_thm_p(al_narrow<std::string>(nm)));
    },
    acc
  );
}

/// Count extracted law_* theorems in a scanned Lean 4 file.
[[nodiscard]] int64_t xac_count_law_thms(XacStrlist thm_names, int64_t acc) {
  return xac_list_count_p(
    thm_names,
    [=](auto nm) -> AlVal {
      return xac_str_starts_with_p(al_narrow<std::string>(nm), "law_");
    },
    acc
  );
}

/// Count theorems that are contract specs or laws, each ONCE (F4): a law named `foo-spec` (theorem `law_foo_spec`)
/// must not satisfy both counts and so mask a contract whose spec theorem the extractor dropped.
[[nodiscard]] int64_t xac_count_spec_or_law_thms(XacStrlist thm_names, int64_t acc) {
  return xac_list_count_p(
    thm_names,
    [=](auto nm) -> AlVal {
      return (xac_spec_thm_p(al_narrow<std::string>(nm)) ||
        xac_str_starts_with_p(al_narrow<std::string>(nm), "law_"));
    },
    acc
  );
}

/// Scan a Lean 4 source buffer inside a fresh arena and return theorem list, forbidden tokens, and namespace.
[[nodiscard]] std::vector<AlVal> xac_lean_scan_tokens(AlVal s) {
  if (al_is_null(s)) {
    return std::vector<AlVal>{int64_t{0}, nullptr, nullptr, "AlienExtracted"};
  } else {
    // with-arena
    return xac_lean_scan_loop(
      s,
      int64_t{0},
      al_len(s),
      int64_t{0},
      nullptr,
      nullptr,
      "",
      int64_t{0},
      {}
    );
  }
}

/// Generate '#print axioms <mod>.<thm>' lines for every theorem to be checked by the Lean 4 kernel.
[[nodiscard]] std::string xac_build_print_axioms_loop(std::string mod_name, XacStrlist thm_names, XacStrlist acc) {
  if (al_is_null(thm_names)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xac_build_print_axioms_loop(
      mod_name,
      al_tail(thm_names),
      al_cons(al_cat("#print axioms ", mod_name, ".", al_head(thm_names), "\n"), acc)
    );
  }
}

/// Whitelist the three standard Lean 4 kernel axioms (propext, Classical.choice, Quot.sound).
[[nodiscard]] bool xac_allowed_axiom_p(std::string ax) {
  return (al_equal(ax, "propext") || al_equal(ax, "Classical.choice") || al_equal(ax, "Quot.sound"));
}

/// Advance past LF, CR, or CRLF at nl to the start index of the following line.
// local
[[nodiscard]] int64_t xac_next_line_pos(std::string s, int64_t nl, int64_t n) {
  if (nl >= n) {
    return n;
  } else if ((al_at(s, nl) == int64_t{13}) &&
    (al_fx_add(nl, int64_t{1}) < n) &&
    (al_at(s, al_fx_add(nl, int64_t{1})) == int64_t{10})) {
    return al_fx_add(nl, int64_t{2});
  } else {
    return al_fx_add(nl, int64_t{1});
  }
}

/// Verify every byte in a reported Lean theorem name is printable non-whitespace without brackets or double quotes.
// local
[[nodiscard]] bool xac_axiom_thm_name_ok_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto c = al_at(s, i);
    if ((c <= int64_t{32}) ||
      (c == int64_t{127}) ||
      (c == int64_t{91}) ||
      (c == int64_t{93}) ||
      (c == int64_t{34})) {
      return false;
    } else {
      return xac_axiom_thm_name_ok_loop(s, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Check whether a continuation line starts with horizontal whitespace and holds non-whitespace content.
// local
[[nodiscard]] bool xac_axiom_cont_line_p(std::string line) {
  return ((al_len(line) > int64_t{0}) &&
    ((al_at_c<0>(line) == int64_t{32}) || (al_at_c<0>(line) == int64_t{9})) &&
    (al_len(xac_trim(line)) > int64_t{0}));
}

/// Join bounded indented continuation lines from the opening '[' tail through the closing ']', failing closed on malformed wraps.
// local
[[nodiscard]] XacResult<AlVal> xac_collect_axiom_body(std::string text, std::string seg, int64_t pos, int64_t n, int64_t cont_rem, std::string tname, XacStrlist acc) {
  const auto nested_lb = xac_str_find_from(seg, "[", int64_t{0});
  const auto rb = xac_str_find_from(seg, "]", int64_t{0});
  if (nested_lb >= int64_t{0}) {
    return al_cons(nullptr, al_cat("malformed Lean axiom report: nested '[' in ", tname));
  } else if (rb >= int64_t{0}) {
    if (!(al_fx_add(rb, int64_t{1}) == al_len(seg))) {
      return al_cons(nullptr, al_cat("malformed Lean axiom report: trailing text after ']' in ", tname));
    } else {
      const auto body = al_bytes_concat(al_reverse(al_cons(al_sub(seg, int64_t{0}, rb), acc)));
      return al_cons(true, al_cons(body, pos));
    }
  } else if (cont_rem <= int64_t{0}) {
    return al_cons(nullptr, al_cat("malformed Lean axiom report: too many continuation lines in ", tname));
  } else if (pos >= n) {
    return al_cons(nullptr, al_cat("malformed Lean axiom report: unclosed '[' in ", tname));
  } else {
    const auto nl2 = xac_find_nl(text, pos, n);
    const auto cln = al_sub(text, pos, nl2);
    const auto nxt2 = xac_next_line_pos(text, nl2, n);
    if (!xac_axiom_cont_line_p(cln)) {
      return al_cons(nullptr, al_cat("malformed Lean axiom report: unclosed '[' in ", tname));
    } else {
      return xac_collect_axiom_body(
        text,
        cln,
        nxt2,
        n,
        al_fx_sub(cont_rem, int64_t{1}),
        tname,
        al_cons("\n", al_cons(seg, acc))
      );
    }
  }
}

/// Check whether a trimmed axiom token contains embedded ASCII whitespace (e.g. a missing comma).
// local
[[nodiscard]] bool xac_has_ws_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else if (al_truthy(xac_ws_byte_p(al_at(s, i)))) {
    return true;
  } else {
    return xac_has_ws_loop(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Parse and validate a non-empty comma-separated Lean 4 axiom list against the allowed axiom whitelist.
[[nodiscard]] AlVal xac_split_check_axioms_loop(std::string s, int64_t i, int64_t n, bool acc_ok) {
  if (i > n) {
    return acc_ok;
  } else {
    const auto comma = xac_str_find_from(s, ",", i);
    const auto end = al_if((comma < int64_t{0}), [&]() { return n; }, [&]() { return comma; });
    const auto item = xac_trim(al_sub(s, i, end));
    const auto nxt = al_if((comma < int64_t{0}), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return al_fx_add(comma, int64_t{1}); });
    if (al_len(item) == int64_t{0}) {
      return al_cons(nullptr, "");
    } else if (xac_has_ws_loop(item, int64_t{0}, al_len(item))) {
      return al_cons(nullptr, " ");
    } else if (xac_allowed_axiom_p(item)) {
      return xac_split_check_axioms_loop(s, nxt, n, true);
    } else {
      return al_cons(nullptr, item);
    }
  }
}

/// Extract the column-0 single-quoted theorem name ending at pos from a Lean 4 '#print axioms' output line.
[[nodiscard]] AlVal xac_extract_quoted_thm(std::string line, int64_t pos) {
  if ((pos <= int64_t{1}) ||
    (pos >= al_len(line)) ||
    (!(al_at_c<0>(line) == int64_t{39})) ||
    (!(al_at(line, pos) == int64_t{39}))) {
    return nullptr;
  } else {
    const auto tname = al_sub(line, int64_t{1}, pos);
    if (xac_axiom_thm_name_ok_loop(tname, int64_t{0}, al_len(tname))) {
      return tname;
    } else {
      return nullptr;
    }
  }
}

/// Parse all '#print axioms' lines (including bounded multi-line wrapped lists) from Lean 4 output, rejecting malformed reports or forbidden axioms.
[[nodiscard]] XacResult<AlVal> xac_scan_axiom_lines(std::string text, int64_t i, int64_t n, XacStrset reported) {
  if (i >= n) {
    return al_cons(true, reported);
  } else {
    const auto nl = xac_find_nl(text, i, n);
    const auto line = al_sub(text, i, nl);
    const auto nxt = xac_next_line_pos(text, nl, n);
    const auto dep_pos = xac_str_find_from(line, "' depends on axioms: [", int64_t{0});
    const auto noax_pos = xac_str_find_from(line, "' does not depend on any axioms", int64_t{0});
    if (al_len(xac_trim(line)) == int64_t{0}) {
      return xac_scan_axiom_lines(text, nxt, n, reported);
    } else if (dep_pos >= int64_t{0}) {
      const auto tname = xac_extract_quoted_thm(line, dep_pos);
      if (al_is_null(tname)) {
        return al_cons(nullptr, al_cat("malformed Lean axiom report: ", line));
      } else {
        return xac_let_ok(
          (collected(
            xac_collect_axiom_body(
              text,
              al_sub(line, al_fx_add(dep_pos, int64_t{22}), al_len(line)),
              nxt,
              n,
              int64_t{8},
              tname,
              nullptr
            )
          ))(),
          [&]() -> AlVal {
            const auto ax_body = al_head(collected);
            const auto next_i = al_tail(collected);
            const auto chk = xac_split_check_axioms_loop(ax_body, int64_t{0}, al_len(ax_body), false);
            if (!(al_eq(chk, true))) {
              if (al_is_pair(chk) && (al_len(al_tail(chk)) == int64_t{0})) {
                return al_cons(nullptr, al_cat("malformed Lean axiom report: empty axiom entry in ", tname));
              } else if (al_is_pair(chk) && al_equal(al_tail(chk), " ")) {
                return al_cons(nullptr, al_cat("malformed Lean axiom report: missing comma in ", tname));
              } else {
                return al_cons(nullptr, al_cat("forbidden Lean axiom in ", tname, ": ", al_if(al_is_pair(chk), [&]() { return al_tail(chk); }, [&]() { return ax_body; })));
              }
            } else {
              return xac_scan_axiom_lines(text, next_i, n, al_put(reported, tname, true));
            }
          }()
        );
      }
    } else if (noax_pos >= int64_t{0}) {
      const auto tname = xac_extract_quoted_thm(line, noax_pos);
      if (al_is_null(tname) || (!(al_fx_add(noax_pos, int64_t{31}) == al_len(line)))) {
        return al_cons(nullptr, al_cat("malformed Lean axiom report: ", line));
      } else {
        return xac_scan_axiom_lines(text, nxt, n, al_put(reported, tname, true));
      }
    } else {
      return al_cons(nullptr, al_cat("malformed Lean axiom report: ", line));
    }
  }
}

/// Verify that every expected theorem in mod-name appeared in Lean 4's '#print axioms' output.
[[nodiscard]] XacResult<AlVal> xac_check_all_thms_reported(std::string mod_name, XacStrlist thm_names, XacStrset reported) {
  if (al_is_null(thm_names)) {
    return al_cons(true, nullptr);
  } else {
    const auto full = al_cat(mod_name, ".", al_head(thm_names));
    if (al_has(reported, full)) {
      return xac_check_all_thms_reported(mod_name, al_tail(thm_names), reported);
    } else {
      return al_cons(nullptr, al_cat("missing Lean #print axioms verification for ", full));
    }
  }
}

/// Confirm Lean 4 reported axioms for every theorem and depended only on whitelisted kernel axioms.
[[nodiscard]] XacResult<AlVal> xac_verify_axioms_output(std::string full_k, std::string mod_name, XacStrlist thm_names) {
  return xac_let_ok(
    (reported(xac_scan_axiom_lines(full_k, int64_t{0}, al_len(full_k), AlMap{})))(),
    xac_check_all_thms_reported(mod_name, thm_names, reported)
  );
}

/// Kernel-check alien_opt_rules.lean and the emitted AlienOptCert Lean certificate with zero sorry/warnings/forbidden axioms.
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<AlVal> xac_verify_opt_cert(std::string lean_exe, std::string opt_dir, std::string self_dir, int64_t expected_rw) {
  const auto cert_path = xac_path_join(opt_dir, "opt_cert.lean");
  if (!al_truthy(xac_regular_file_p(cert_path))) {
    return al_cons(nullptr, "alien-opt did not emit Lean proof certificate");
  } else {
    const auto cert_txt = al_read_file(cert_path);
    const auto toks = xac_lean_scan_tokens(cert_txt);
    const auto thm_names = al_at_c<1>(toks);
    const auto thm_cnt = xac_proper_list_len_loop(thm_names, int64_t{0});
    const auto sound_cnt = xac_count_opt_sound_thms(thm_names, int64_t{0});
    const auto forb = al_at_c<2>(toks);
    const auto mod_name = al_at_c<3>(toks);
    if (!al_is_null(forb)) {
      return al_cons(nullptr, al_cat("alien-opt Lean certificate contains forbidden token (", al_head(forb), ")"));
    } else if (!(al_equal(mod_name, "AlienOptCert"))) {
      return al_cons(nullptr, al_cat("alien-opt Lean certificate has unexpected namespace: ", mod_name));
    } else if ((!(xac_str_list_contains_p(thm_names, "opt_cert_laws_certified"))) ||
      (!(xac_str_list_contains_p(thm_names, "opt_cert_steps_certified")))) {
      return al_cons(nullptr, "alien-opt Lean certificate missing opt_cert_laws_certified / opt_cert_steps_certified");
    } else if ((thm_cnt < (int64_t{2} + expected_rw)) || (sound_cnt < expected_rw)) {
      return al_cons(nullptr, al_cat("alien-opt Lean certificate incomplete: opt_theorems=", al_str(thm_cnt), " (opt_*_sound=", al_str(sound_cnt), "), required >= ", al_str((int64_t{2} + expected_rw)), " for rewritten=", al_str(expected_rw)));
    } else {
      const auto rules_path = xac_resolve_opt_rules_lean(self_dir);
      if (al_is_null(rules_path)) {
        return al_cons(nullptr, "bench/verify/alien_opt_rules.lean not found (required for --verify --opt)");
      } else {
        const auto rules_toks = xac_lean_scan_tokens(al_read_file(rules_path));
        const auto rules_thms = al_at_c<1>(rules_toks);
        const auto rules_forb = al_at_c<2>(rules_toks);
        const auto rules_mod = al_at_c<3>(rules_toks);
        if (!al_is_null(rules_forb)) {
          return al_cons(nullptr, al_cat("alien_opt_rules.lean contains forbidden token (", al_head(rules_forb), ")"));
        } else if ((!(al_equal(rules_mod, "AlienOptRules"))) || al_is_null(rules_thms)) {
          return al_cons(nullptr, al_cat("alien_opt_rules.lean missing AlienOptRules theorems (mod=", rules_mod, ")"));
        } else {
          const auto rules_dir = xac_dirname(rules_path);
          const auto olean_path = xac_path_join(opt_dir, "alien_opt_rules.olean");
          const auto ex_r = al_sys_exec(al_list(lean_exe, "-R", rules_dir, "-o", olean_path, rules_path), "");
          const auto rc_r = al_nth(int64_t{0}, ex_r);
          const auto out_r = al_nth(int64_t{1}, ex_r);
          const auto err_r = al_nth(int64_t{2}, ex_r);
          const auto full_r = al_cat(out_r, "\n", err_r);
          const auto bt_sorry = al_cat("uses ", al_bytes_byte(int64_t{96}), "sorry", al_bytes_byte(int64_t{96}));
          if ((!(rc_r == int64_t{0})) || (!al_truthy(xac_regular_file_p(olean_path)))) {
            return al_cons(nullptr, xac_pick_lean_err_msg(out_r, err_r, "Lean 4 compilation of alien_opt_rules.lean failed"));
          } else if (al_truthy(xac_str_contains_p(full_r, "sorryAx")) ||
            al_truthy(xac_str_contains_p(full_r, "uses 'sorry'")) ||
            al_truthy(xac_str_contains_p(full_r, bt_sorry))) {
            return al_cons(nullptr, "alien_opt_rules.lean output references sorryAx/sorry");
          } else if (al_truthy(xac_has_lean_warning_p(full_r))) {
            return al_cons(nullptr, xac_pick_lean_err_msg(out_r, err_r, "alien_opt_rules.lean emitted a Lean 4 warning"));
          } else {
            return xac_let_ok_with(
              e(al_cons(nullptr, al_cat("alien_opt_rules.lean axiom check failed: ", e))),
              (_rules(xac_verify_axioms_output(full_r, rules_mod, rules_thms)))(),
              [&]() -> AlVal {
                const auto ex_c = al_sys_exec(al_list("/usr/bin/env", al_cat("LEAN_PATH=", opt_dir), lean_exe, cert_path), "");
                const auto rc_c = al_nth(int64_t{0}, ex_c);
                const auto out_c = al_nth(int64_t{1}, ex_c);
                const auto err_c = al_nth(int64_t{2}, ex_c);
                const auto full_c = al_cat(out_c, "\n", err_c);
                if (!(rc_c == int64_t{0})) {
                  return al_cons(nullptr, xac_pick_lean_err_msg(
                    out_c,
                    err_c,
                    "Lean 4 kernel verification of alien-opt certificate failed"
                  ));
                } else if (al_truthy(xac_str_contains_p(full_c, "sorryAx")) ||
                  al_truthy(xac_str_contains_p(full_c, "uses 'sorry'")) ||
                  al_truthy(xac_str_contains_p(full_c, bt_sorry))) {
                  return al_cons(nullptr, "alien-opt Lean certificate output references sorryAx/sorry");
                } else if (al_truthy(xac_has_lean_warning_p(full_c))) {
                  return al_cons(nullptr, xac_pick_lean_err_msg(
                    out_c,
                    err_c,
                    "alien-opt Lean certificate emitted a Lean 4 warning"
                  ));
                } else {
                  return xac_let_ok_with(
                    e(al_cons(nullptr, al_cat("alien-opt certificate axiom check failed: ", e))),
                    (_ax(xac_verify_axioms_output(full_c, mod_name, thm_names)))(),
                    al_cons(true, thm_cnt)
                  );
                }
              }()
            );
          }
        }
      }
    }
  }
}

/// Fingerprint the verified source with SHA-256 and print the --verify success report in JSON or text format.
// effects: (!io !fs !exec)
[[nodiscard]] int64_t xac_emit_verify_ok(XacOpts opts, std::string path, std::string source, int64_t contracts, int64_t theorems, int64_t opt_thms, int64_t lean_lines, int64_t t0) {
  const auto hash_line = xac_macro_digest(al_read_file(source));
  const auto ms = xac_format_ms((al_sys_time_ns() - t0));
  if (al_len(hash_line) < int64_t{64}) {
    return xac_err_opts(opts, "verify", "could not fingerprint checked source", int64_t{1}, t0);
  } else {
    const auto digest = al_sub(hash_line, int64_t{0}, int64_t{64});
    if (al_truthy(al_get(opts, "json"))) {
      (void)(al_print(al_bytes_concat(al_list(
        "{\"ok\":true,\"stage\":\"verify\",\"file\":",
        xac_json_str(path),
        ",\"source_sha256\":",
        xac_json_str(digest),
        ",\"optimized_contracts_checked\":",
        (al_truthy(al_get(opts, "opt")) ? "true" : "false"),
        ",\"pure\":true,\"caps\":\"none\",\"lean_exit\":0,\"contracts\":",
        al_str(contracts),
        ",\"theorems\":",
        al_str(theorems),
        al_if((opt_thms > int64_t{0}), [&]() { return al_cat(",\"opt_theorems\":", al_str(opt_thms)); }, [&]() { return ""; }),
        ",\"sorry\":0,\"lean_lines\":",
        al_str(lean_lines),
        ",\"ms\":",
        ms,
        "}"
      ))));
    } else {
      (void)(al_print(al_cat("[VERIFIED] ", path, " (SHA-256 ", digest, ")", ": pure --caps none OK, Lean 4 kernel exit=0", ", contracts=", al_str(contracts), ", theorems=", al_str(theorems), al_if((opt_thms > int64_t{0}), [&]() { return al_cat(", opt_theorems=", al_str(opt_thms)); }, [&]() { return ""; }), ", sorry=0 (", al_str(lean_lines), " lines) in ", ms, " ms")));
    }
    return int64_t{0};
  }
}

/// Extract the (module-helper-pruned) source via alien-lean, check forbidden tokens and theorem counts, append #print axioms, and run the Lean 4 kernel.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_verify_lean_kernel(XacOpts opts, std::string file_p, std::string lean_bin, std::string lean_exe, std::string work_src, XacStrset libs, int64_t contracts_cnt, int64_t laws_cnt, int64_t opt_thms, int64_t t0, bool emit_ok) {
  return xac_let_ok_with(
    e(xac_err_opts(opts, "verify", e, int64_t{1}, t0)),
    lean_dir(xac_mktemp_dir("xa_ver_lean"))(),
    [&]() -> AlVal {
      const auto tmp_lean = xac_path_join(lean_dir, "verify.lean");
      const auto pr = xac_prune_verify_file(work_src, libs, lean_dir, "lean_input");
      const auto ex_gen = al_if(al_truthy(al_head(pr)), [&]() { return al_sys_exec(al_list(lean_bin, "--file", al_tail(pr), "--out", tmp_lean, "--stats"), ""); }, [&]() { return al_list(int64_t{1}, "", al_tail(pr)); });
      const auto rc_gen = al_nth(int64_t{0}, ex_gen);
      const auto out_gen = al_nth(int64_t{1}, ex_gen);
      const auto err_gen = al_nth(int64_t{2}, ex_gen);
      if ((!(rc_gen == int64_t{0})) || (!al_truthy(xac_regular_file_p(tmp_lean)))) {
        (void)(xac_rm_temp_dir(lean_dir));
        return xac_err_opts(
          opts,
          "verify",
          xac_pick_err_msg(out_gen, err_gen, "alien-lean failed"),
          al_if((rc_gen == int64_t{0}), [&]() { return int64_t{1}; }, [&]() { return xac_norm_rc(rc_gen); }),
          t0
        );
      } else {
        const auto lean_txt = al_read_file(tmp_lean);
        const auto toks = xac_lean_scan_tokens(lean_txt);
        const auto thm_names = al_at_c<1>(toks);
        const auto theorems = xac_count_user_thms(thm_names, int64_t{0});
        const auto spec_theorems = xac_count_spec_thms(thm_names, int64_t{0});
        const auto law_theorems = xac_count_law_thms(thm_names, int64_t{0});
        const auto spec_law_theorems = xac_count_spec_or_law_thms(thm_names, int64_t{0});
        const auto forb = al_at_c<2>(toks);
        const auto mod_name = al_at_c<3>(toks);
        const auto lean_lines = xac_count_lines(lean_txt);
        if (!al_is_null(forb)) {
          (void)(xac_rm_temp_dir(lean_dir));
          return xac_err_opts(
            opts,
            "verify",
            al_cat("Lean proof contains forbidden construct (", al_head(forb), "): sorry/admit/sorryAx/axiom/opaque/unsafe/implemented_by/extern/partial/native_decide are disallowed"),
            int64_t{1},
            t0
          );
        } else if (spec_theorems < contracts_cnt) {
          (void)(xac_rm_temp_dir(lean_dir));
          return xac_err_opts(
            opts,
            "verify",
            al_cat("Lean proof count (", al_str(spec_theorems), ") < declared contracts (", al_str(contracts_cnt), ")"),
            int64_t{1},
            t0
          );
        } else if (law_theorems < laws_cnt) {
          (void)(xac_rm_temp_dir(lean_dir));
          return xac_err_opts(
            opts,
            "verify",
            al_cat("Lean law proof count (", al_str(law_theorems), ") < declared laws (", al_str(laws_cnt), ")"),
            int64_t{1},
            t0
          );
        } else if (spec_law_theorems < (contracts_cnt + laws_cnt)) {
          (void)(xac_rm_temp_dir(lean_dir));
          return xac_err_opts(
            opts,
            "verify",
            al_cat("Lean spec+law proof count (", al_str(spec_law_theorems), ") < declared contracts + laws (", al_str((contracts_cnt + laws_cnt)), ")"),
            int64_t{1},
            t0
          );
        } else {
          if (!al_is_null(thm_names)) {
            const auto ax_cmds = xac_build_print_axioms_loop(mod_name, thm_names, nullptr);
            (void)(al_write_file(tmp_lean, al_cat(lean_txt, "\n", ax_cmds)));
          }
          const auto ex_k = al_sys_exec(al_list(lean_exe, tmp_lean), "");
          const auto rc_k = al_nth(int64_t{0}, ex_k);
          const auto out_k = al_nth(int64_t{1}, ex_k);
          const auto err_k = al_nth(int64_t{2}, ex_k);
          (void)(xac_rm_temp_dir(lean_dir));
          if (!(rc_k == int64_t{0})) {
            return xac_err_opts(
              opts,
              "verify",
              xac_pick_lean_err_msg(out_k, err_k, "Lean 4 kernel verification failed"),
              xac_norm_rc(rc_k),
              t0
            );
          } else {
            const auto bt_sorry = al_cat("uses ", al_bytes_byte(int64_t{96}), "sorry", al_bytes_byte(int64_t{96}));
            const auto full_k = al_cat(out_k, "\n", err_k);
            if (al_truthy(xac_str_contains_p(full_k, "sorryAx")) ||
              al_truthy(xac_str_contains_p(full_k, "uses 'sorry'")) ||
              al_truthy(xac_str_contains_p(full_k, bt_sorry))) {
              return xac_err_opts(
                opts,
                "verify",
                "Lean 4 verification output references sorryAx/sorry",
                int64_t{1},
                t0
              );
            } else if (al_truthy(xac_has_lean_warning_p(full_k))) {
              return xac_err_opts(
                opts,
                "verify",
                xac_pick_lean_err_msg(out_k, err_k, "Lean 4 verification emitted a warning"),
                int64_t{1},
                t0
              );
            } else {
              return xac_let_ok_with(
                e(xac_err_opts(opts, "verify", e, int64_t{1}, t0)),
                (_ax(xac_verify_axioms_output(full_k, mod_name, thm_names)))(),
                [&]() -> AlVal {
                  if (emit_ok) {
                    return xac_emit_verify_ok(
                      opts,
                      file_p,
                      work_src,
                      contracts_cnt,
                      theorems,
                      opt_thms,
                      lean_lines,
                      t0
                    );
                  } else {
                    return int64_t{0};
                  }
                }()
              );
            }
          }
        }
      }
    }()
  );
}

/// Project out proof laws, pure-compile with --caps none, and run Lean 4 kernel verification on a snapshot.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_verify_file(XacOpts opts, std::string compiler, std::string lean_bin, std::string lean_exe, std::string source, XacStrset libs, std::string label, std::string dir, int64_t contracts_cnt, int64_t opt_thms, int64_t t0, bool emit_ok) {
  return xac_let_ok_with(
    e(xac_err_opts(opts, "verify", e, int64_t{1}, t0)),
    (runtime_source(xac_verify_runtime_source(source, dir)))(),
    [&]() -> AlVal {
      const auto tmp_bin = xac_path_join(dir, "verify_bin");
      const auto opts_pure = al_del(al_put(al_put(opts, "caps", "none"), "file", al_head(runtime_source)), "manifest");
      (void)(xac_safe_unlink(tmp_bin));
      const auto ex = xac_run_elf_compile(opts_pure, compiler, tmp_bin);
      const auto rc = al_head(ex);
      if ((!(rc == int64_t{0})) || (!al_truthy(xac_regular_file_p(tmp_bin)))) {
        return xac_err_opts(
          opts,
          "verify",
          xac_pick_err_msg(
            al_head(al_tail(ex)),
            al_nth(int64_t{2}, ex),
            "pure compilation failed"
          ),
          al_if((rc == int64_t{0}), [&]() { return int64_t{1}; }, [&]() { return xac_norm_rc(rc); }),
          t0
        );
      } else {
        return xac_verify_lean_kernel(
          opts,
          label,
          lean_bin,
          lean_exe,
          source,
          libs,
          contracts_cnt,
          al_tail(runtime_source),
          opt_thms,
          t0,
          emit_ok
        );
      }
    }()
  );
}

/// Snapshot input source, count contracts, and run --verify (certifying alien-opt + both optimized and original snapshots if --opt).
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_verify_snapshot(XacOpts opts, std::string self_dir, std::string compiler, std::string lean_bin, std::string lean_exe, std::string src_file, XacStrset libs, std::string orig_label, std::string dir, int64_t t0) {
  return xac_let_ok_with(
    e(xac_err_opts(opts, "verify", e, int64_t{1}, t0)),
    src_bytes(xac_try_read_file(src_file))(),
    [&]() -> AlVal {
      const auto source = xac_path_join(dir, "source.aln");
      (void)(al_write_file(source, src_bytes));
      return xac_let_ok_with(
        e(xac_err_opts(opts, "verify", e, int64_t{1}, t0)),
        contracts_cnt(xac_count_contracts_file(source))(),
        [&]() -> AlVal {
          if (al_is_null(al_get(opts, "opt"))) {
            return xac_verify_file(
              opts,
              compiler,
              lean_bin,
              lean_exe,
              source,
              libs,
              orig_label,
              dir,
              contracts_cnt,
              int64_t{0},
              t0,
              true
            );
          } else {
            return xac_let_ok_with(
              e(xac_err_opts(opts, "verify", e, int64_t{1}, t0)),
              (opt_info(xac_run_opt_for_verify(opts, self_dir, source)))(),
              [&]() -> AlVal {
                const auto opt_pair = al_at_c<0>(opt_info);
                const auto opt_rw = al_at_c<1>(opt_info);
                return xac_let_ok_with(
                  e(
                    [&]() -> AlVal {
                      (void)(xac_cleanup_opt_pair(opt_pair));
                      return xac_err_opts(opts, "verify", e, int64_t{1}, t0);
                    }()
                  ),
                  (opt_thms(xac_verify_opt_cert(lean_exe, al_head(opt_pair), self_dir, opt_rw)))(),
                  [&]() -> AlVal {
                    const auto rc = xac_verify_file(
                      opts,
                      compiler,
                      lean_bin,
                      lean_exe,
                      al_tail(opt_pair),
                      libs,
                      orig_label,
                      dir,
                      contracts_cnt,
                      opt_thms,
                      t0,
                      false
                    );
                    (void)(xac_cleanup_opt_pair(opt_pair));
                    if (rc == int64_t{0}) {
                      return xac_verify_file(
                        opts,
                        compiler,
                        lean_bin,
                        lean_exe,
                        source,
                        libs,
                        orig_label,
                        dir,
                        contracts_cnt,
                        opt_thms,
                        t0,
                        true
                      );
                    } else {
                      return rc;
                    }
                  }()
                );
              }()
            );
          }
        }()
      );
    }()
  );
}

/// Run alien-opt for --verify-native --opt and independently prove equivalence via alien-verify --equiv-orig.
// effects: (!io !fs !exec !try)
[[nodiscard]] XacResult<AlVal> xac_run_opt_for_verify_native(XacOpts opts, std::string self_dir, std::string verify_bin, std::string src_path) {
  if (!(al_is_null(al_get(opts, "opt-laws")))) {
    return al_cons(nullptr, "--verify-native --opt does not allow --opt-laws (custom uncertified rewrite laws are disallowed)");
  } else {
    return xac_let_ok(
      (opt_bin(xac_resolve_opt_bin(opts, self_dir)))(tmp_dir(xac_mktemp_dir("xa_cli_optn"))),
      [&]() -> AlVal {
        const auto tmp_opt = xac_path_join(tmp_dir, "opt.aln");
        const auto snap_opt = xac_path_join(tmp_dir, "opt_snap.aln");
        const auto want_stats = al_get(opts, "opt-stats");
        const auto cmd = al_list(opt_bin, "--file", src_path, "--out", tmp_opt, "--stats", "--equiv-orig");
        const auto ex = al_sys_exec(cmd, "");
        const auto rc = al_nth(int64_t{0}, ex);
        const auto out = al_nth(int64_t{1}, ex);
        const auto err = al_nth(int64_t{2}, ex);
        if ((!(rc == int64_t{0})) ||
          (!al_truthy(xac_regular_file_p(tmp_opt))) ||
          al_truthy(xac_symlink_p(tmp_opt))) {
          (void)(xac_rm_temp_dir(tmp_dir));
          if (al_is_null(al_get(opts, "json"))) {
            (void)(xac_forward_io(out, err));
          }
          return al_cons(nullptr, al_if(al_truthy(al_get(opts, "json")), [&]() { return xac_pick_err_msg(out, err, "alien-opt proof-carrying optimization failed"); }, [&]() { return "alien-opt proof-carrying optimization failed"; }));
        } else {
          [[maybe_unused]] const auto _snap = al_write_file(snap_opt, al_read_file(tmp_opt));
          [[maybe_unused]] const auto _unlk = xac_safe_unlink(tmp_opt);
          const auto combined = al_cat(out, "\n", err);
          const auto rw = xac_extract_stat_uint_last(combined, "rewritten=");
          const auto vf = xac_extract_stat_uint_last(combined, "verified=");
          if (al_is_null(rw) || al_is_null(vf) || (!(rw == vf))) {
            (void)(xac_rm_temp_dir(tmp_dir));
            return al_cons(nullptr, al_cat("alien-opt rewrite verification failed (rewritten=", al_if(al_is_null(rw), [&]() { return "missing"; }, [&]() { return al_str(rw); }), ", verified=", al_if(al_is_null(vf), [&]() { return "missing"; }, [&]() { return al_str(vf); }), ")"));
          } else {
            const auto ex_eq = al_sys_exec(al_list(verify_bin, "--equiv-orig", src_path, "--file", snap_opt, "--stats"), "");
            const auto rc_eq = al_nth(int64_t{0}, ex_eq);
            const auto out_eq = al_nth(int64_t{1}, ex_eq);
            const auto err_eq = al_nth(int64_t{2}, ex_eq);
            const auto comb_eq = al_cat(out_eq, "\n", err_eq);
            const auto eq_rw = xac_extract_stat_uint_last(comb_eq, "rewritten=");
            const auto eq_certs = xac_extract_stat_uint_last(comb_eq, "kernel_certs=");
            if ((!(rc_eq == int64_t{0})) || al_is_null(eq_rw) || al_is_null(eq_certs)) {
              (void)(xac_rm_temp_dir(tmp_dir));
              return al_cons(nullptr, xac_pick_err_msg(out_eq, err_eq, "alien-verify optimizer equivalence proof failed"));
            } else if (!(rw == eq_rw)) {
              (void)(xac_rm_temp_dir(tmp_dir));
              return al_cons(nullptr, al_cat("alien-opt rewrite count mismatch (opt reported rewritten=", al_str(rw), ", verifier observed rewritten=", al_str(eq_rw), ")"));
            } else if ((eq_rw > int64_t{0}) && (eq_certs == int64_t{0})) {
              (void)(xac_rm_temp_dir(tmp_dir));
              return al_cons(nullptr, "alien-verify optimizer equivalence produced 0 kernel certificates for rewritten defuns");
            } else {
              if (al_truthy(want_stats) && al_is_null(al_get(opts, "json"))) {
                (void)(xac_write_stdout(out));
                (void)(xac_write_stderr(err));
              }
              return al_cons(true, std::vector<AlVal>{al_cons(tmp_dir, snap_opt), eq_rw, eq_certs});
            }
          }
        }
      }()
    );
  }
}

/// Fingerprint the verified source with SHA-256 and print the --verify-native success report in JSON or text format.
// effects: (!io !fs !exec)
[[nodiscard]] int64_t xac_emit_verify_native_ok(XacOpts opts, std::string path, std::string source, int64_t contracts, int64_t specs, int64_t laws, int64_t vcs, int64_t certs, int64_t opt_rw, int64_t opt_certs, int64_t t0) {
  const auto hash_line = xac_macro_digest(al_read_file(source));
  const auto ms = xac_format_ms((al_sys_time_ns() - t0));
  if (al_len(hash_line) < int64_t{64}) {
    return xac_err_opts(
      opts,
      "verify-native",
      "could not fingerprint checked source",
      int64_t{1},
      t0
    );
  } else {
    const auto digest = al_sub(hash_line, int64_t{0}, int64_t{64});
    if (al_truthy(al_get(opts, "json"))) {
      (void)(al_print(al_bytes_concat(al_list(
        "{\"ok\":true,\"stage\":\"verify-native\",\"backend\":\"native\",\"file\":",
        xac_json_str(path),
        ",\"source_sha256\":",
        xac_json_str(digest),
        ",\"optimized_contracts_checked\":",
        (al_truthy(al_get(opts, "opt")) ? "true" : "false"),
        ",\"pure\":true,\"caps\":\"none\",\"contracts\":",
        al_str(contracts),
        ",\"specs\":",
        al_str(specs),
        ",\"laws\":",
        al_str(laws),
        ",\"vcs\":",
        al_str(vcs),
        ",\"kernel_certs\":",
        al_str(certs),
        al_if((opt_rw > int64_t{0}), [&]() { return al_cat(",\"opt_rewrites_verified\":", al_str(opt_rw)); }, [&]() { return ""; }),
        al_if(al_truthy(al_get(opts, "opt")), [&]() { return al_cat(",\"opt_equiv_verified\":true,\"opt_equiv_certs\":", al_str(opt_certs)); }, [&]() { return ""; }),
        ",\"ms\":",
        ms,
        "}"
      ))));
    } else {
      (void)(al_print(al_cat("[VERIFIED-NATIVE] ", path, " (SHA-256 ", digest, ")", ": pure --caps none OK, native kernel exit=0", ", contracts=", al_str(contracts), ", specs=", al_str(specs), ", laws=", al_str(laws), ", vcs=", al_str(vcs), ", kernel_certs=", al_str(certs), al_if((opt_rw > int64_t{0}), [&]() { return al_cat(", opt_verified=", al_str(opt_rw)); }, [&]() { return ""; }), al_if(al_truthy(al_get(opts, "opt")), [&]() { return al_cat(", opt_equiv_certs=", al_str(opt_certs)); }, [&]() { return ""; }), " in ", ms, " ms")));
    }
    return int64_t{0};
  }
}

/// Pure-compile projected runtime source with --caps none and invoke alien-verify on the module-helper-pruned source, checking spec/law/VC/cert counts.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_verify_native_file(XacOpts opts, std::string compiler, std::string verify_bin, std::string source, XacStrset libs, std::string label, std::string dir, int64_t contracts_cnt, int64_t laws_cnt, int64_t opt_rw, int64_t opt_certs, int64_t t0, bool emit_ok) {
  return xac_let_ok_with(
    e(xac_err_opts(opts, "verify-native", e, int64_t{1}, t0)),
    (runtime_source(xac_verify_runtime_source(source, dir)))(),
    [&]() -> AlVal {
      const auto tmp_bin = xac_path_join(dir, "verify_native_bin");
      const auto opts_pure = al_del(al_put(al_put(opts, "caps", "none"), "file", al_head(runtime_source)), "manifest");
      (void)(xac_safe_unlink(tmp_bin));
      const auto ex = xac_run_elf_compile(opts_pure, compiler, tmp_bin);
      const auto rc = al_head(ex);
      if ((!(rc == int64_t{0})) || (!al_truthy(xac_regular_file_p(tmp_bin)))) {
        return xac_err_opts(
          opts,
          "verify-native",
          xac_pick_err_msg(
            al_head(al_tail(ex)),
            al_nth(int64_t{2}, ex),
            "pure compilation failed"
          ),
          al_if((rc == int64_t{0}), [&]() { return int64_t{1}; }, [&]() { return xac_norm_rc(rc); }),
          t0
        );
      } else {
        const auto pr = xac_prune_verify_file(source, libs, dir, "native_input");
        const auto ex_v = al_if(al_truthy(al_head(pr)), [&]() { return al_sys_exec(al_list(verify_bin, "--file", al_tail(pr), "--stats"), ""); }, [&]() { return al_list(int64_t{1}, "", al_tail(pr)); });
        const auto rc_v = al_nth(int64_t{0}, ex_v);
        const auto out_v = al_nth(int64_t{1}, ex_v);
        const auto err_v = al_nth(int64_t{2}, ex_v);
        if (!(rc_v == int64_t{0})) {
          return xac_err_opts(
            opts,
            "verify-native",
            xac_pick_err_msg(out_v, err_v, "alien-verify failed"),
            xac_norm_rc(rc_v),
            t0
          );
        } else {
          const auto combined = al_cat(out_v, "\n", err_v);
          const auto specs = xac_extract_stat_uint(combined, "specs=");
          const auto laws = xac_extract_stat_uint(combined, "laws=");
          const auto vcs = xac_extract_stat_uint(combined, "vcs=");
          const auto certs = xac_extract_stat_uint(combined, "kernel_certs=");
          if (al_is_null(specs) || al_is_null(laws) || al_is_null(vcs) || al_is_null(certs)) {
            return xac_err_opts(
              opts,
              "verify-native",
              "alien-verify did not emit verifiable stats",
              int64_t{1},
              t0
            );
          } else if (specs < contracts_cnt) {
            return xac_err_opts(
              opts,
              "verify-native",
              al_cat("native verifier spec count (", al_str(specs), ") < declared contracts (", al_str(contracts_cnt), ")"),
              int64_t{1},
              t0
            );
          } else if (laws < laws_cnt) {
            return xac_err_opts(
              opts,
              "verify-native",
              al_cat("native verifier law count (", al_str(laws), ") < declared laws (", al_str(laws_cnt), ")"),
              int64_t{1},
              t0
            );
          } else if (emit_ok) {
            return xac_emit_verify_native_ok(
              opts,
              label,
              source,
              contracts_cnt,
              specs,
              laws,
              vcs,
              certs,
              opt_rw,
              opt_certs,
              t0
            );
          } else {
            return int64_t{0};
          }
        }
      }
    }()
  );
}

/// Snapshot input source, count specs/laws, and run native certification (verifying both optimized and original when --opt is set).
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_verify_native_snapshot(XacOpts opts, std::string self_dir, std::string compiler, std::string verify_bin, std::string src_file, XacStrset libs, std::string orig_label, std::string dir, int64_t t0) {
  return xac_let_ok_with(
    e(xac_err_opts(opts, "verify-native", e, int64_t{1}, t0)),
    src_bytes(xac_try_read_file(src_file))(),
    [&]() -> AlVal {
      const auto source = xac_path_join(dir, "source.aln");
      (void)(al_write_file(source, src_bytes));
      return xac_let_ok_with(
        e(xac_err_opts(opts, "verify-native", e, int64_t{1}, t0)),
        counts(xac_count_native_specs_and_laws_file(source))(),
        [&]() -> AlVal {
          const auto contracts_cnt = al_head(counts);
          const auto laws_cnt = al_tail(counts);
          if (al_is_null(al_get(opts, "opt"))) {
            return xac_verify_native_file(
              opts,
              compiler,
              verify_bin,
              source,
              libs,
              orig_label,
              dir,
              contracts_cnt,
              laws_cnt,
              int64_t{0},
              int64_t{0},
              t0,
              true
            );
          } else {
            return xac_let_ok_with(
              e(xac_err_opts(opts, "verify-native", e, int64_t{1}, t0)),
              (opt_info(xac_run_opt_for_verify_native(opts, self_dir, verify_bin, source)))(),
              [&]() -> AlVal {
                const auto opt_pair = al_at_c<0>(opt_info);
                const auto opt_rw = al_at_c<1>(opt_info);
                const auto opt_certs = al_at_c<2>(opt_info);
                const auto rc = xac_verify_native_file(
                  opts,
                  compiler,
                  verify_bin,
                  al_tail(opt_pair),
                  libs,
                  orig_label,
                  dir,
                  contracts_cnt,
                  laws_cnt,
                  opt_rw,
                  opt_certs,
                  t0,
                  false
                );
                (void)(xac_cleanup_opt_pair(opt_pair));
                if (rc == int64_t{0}) {
                  return xac_verify_native_file(
                    opts,
                    compiler,
                    verify_bin,
                    source,
                    libs,
                    orig_label,
                    dir,
                    contracts_cnt,
                    laws_cnt,
                    opt_rw,
                    opt_certs,
                    t0,
                    true
                  );
                } else {
                  return rc;
                }
              }()
            );
          }
        }()
      );
    }()
  );
}

/// Whitelist option keys permitted alongside --verify-native.
[[nodiscard]] bool xac_verify_native_allowed_key_p(std::string k) {
  return (al_equal(k, "lean-out-flag") ||
    al_equal(k, "verify-native") ||
    al_equal(k, "verify") ||
    al_equal(k, "native") ||
    al_equal(k, "file") ||
    al_equal(k, "orig-file") ||
    al_equal(k, "caps") ||
    al_equal(k, "opt") ||
    al_equal(k, "opt-bin") ||
    al_equal(k, "opt-stats") ||
    al_equal(k, "verify-bin") ||
    al_equal(k, "compiler") ||
    al_equal(k, "lib-dir") ||
    al_equal(k, "no-macro-cache") ||
    al_equal(k, "json") ||
    al_equal(k, "o2") ||
    al_equal(k, "o1-set") ||
    al_equal(k, "strict-types"));
}

/// Find the first active CLI option key incompatible with --verify-native.
[[nodiscard]] AlVal xac_verify_native_bad_key(XacStrlist ks, XacOpts opts) {
  return xac_find_bad_opt_key(ks, opts, xac_verify_native_allowed_key_p);
}

/// Validate that --verify-native is not combined with disallowed laws, manifests, capabilities, or flags.
[[nodiscard]] AlVal xac_verify_native_conflict_err(XacOpts opts) {
  if (al_truthy(al_get(opts, "no-typecheck"))) {
    return "--verify-native cannot be combined with --no-typecheck: closed-world and refinement proofs assume a typechecked program";
  } else if (al_truthy(al_get(opts, "opt-laws"))) {
    return "--verify-native requires built-in optimizer laws";
  } else if (!(al_is_null(al_get(opts, "manifest")))) {
    return "--verify-native does not support --aln-manifest (use --file <path>)";
  } else if ((!(al_is_null(al_get(opts, "caps")))) && (!(al_equal(al_get(opts, "caps"), "none")))) {
    return "--verify-native requires --caps none (or omit --caps)";
  } else if (al_is_null(al_get(opts, "opt")) &&
    ((!(al_is_null(al_get(opts, "opt-bin")))) || al_truthy(al_get(opts, "opt-stats")))) {
    return "--verify-native: --opt-bin and --opt-stats require --opt";
  } else {
    const auto badk = xac_verify_native_bad_key(al_map_keys(opts), opts);
    if (al_is_null(badk)) {
      return nullptr;
    } else {
      return al_cat("--verify-native cannot be combined with ", xac_flag_for_key(opts, badk));
    }
  }
}

/// Handle --verify-native / --verify --native: bundle imports, expand macros, resolve tools, and verify in a temp dir.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_do_verify_native(XacOpts opts, std::string self_dir, int64_t t0) {
  const auto file_p = al_get(opts, "file");
  const auto conf_err = xac_verify_native_conflict_err(opts);
  if (!al_is_null(conf_err)) {
    return xac_err_opts(opts, "verify-native", conf_err, int64_t{1}, t0);
  } else if (al_is_null(file_p)) {
    return xac_err_opts(
      opts,
      "verify-native",
      "--verify-native requires --file <path>",
      int64_t{1},
      t0
    );
  } else if (!al_truthy(xac_regular_file_p(file_p))) {
    return xac_err_opts(
      opts,
      "verify-native",
      al_cat("input file not found: ", file_p),
      int64_t{1},
      t0
    );
  } else {
    return xac_let_tagged(
      e(xac_err_opts(opts, "verify-native", e, int64_t{1}, t0)),
      al_sym("bundled"),
      work_src0,
      bpair,
      xac_prepare_bundled_file(opts, file_p, self_dir),
      xac_let_tagged(
        e(
          [&]() -> AlVal {
            (void)(xac_cleanup_bundle(bpair));
            return xac_err_opts(opts, "verify-native", e, int64_t{1}, t0);
          }()
        ),
        al_sym("expanded"),
        work_src,
        mpair,
        xac_maybe_expand_macros(opts, self_dir, work_src0, bpair),
        xac_let_ok_with(
          e(
            [&]() -> AlVal {
              (void)(xac_cleanup_mac(mpair));
              (void)(xac_cleanup_bundle(bpair));
              return xac_err_opts(opts, "verify-native", e, int64_t{1}, t0);
            }()
          ),
          (compiler(xac_resolve_compiler(opts, self_dir)))(verify_bin(xac_resolve_verify_bin(opts, self_dir)), td(xac_mktemp_dir("xa_verify_nat"))),
          [&]() -> AlVal {
            const auto rc = xac_verify_native_snapshot(
              opts,
              self_dir,
              compiler,
              verify_bin,
              work_src,
              xac_verify_lib_mods(work_src0, bpair),
              xac_orig_label(opts, "file"),
              td,
              t0
            );
            (void)(xac_rm_temp_dir(td));
            (void)(xac_cleanup_mac(mpair));
            (void)(xac_cleanup_bundle(bpair));
            return rc;
          }()
        )
      )
    );
  }
}

/// Handle --verify: route --native to alien-verify, otherwise validate flags, locate Lean 4, and run full Lean kernel verification.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_do_verify(XacOpts opts, std::string self_dir, int64_t t0) {
  if (al_truthy(al_get(opts, "native"))) {
    return xac_do_verify_native(opts, self_dir, t0);
  } else {
    const auto file_p = al_get(opts, "file");
    if (al_truthy(al_get(opts, "no-typecheck"))) {
      return xac_err_opts(
        opts,
        "verify",
        "--verify cannot be combined with --no-typecheck: closed-world and refinement proofs assume a typechecked program",
        int64_t{1},
        t0
      );
    } else if (!(al_is_null(al_get(opts, "manifest")))) {
      return xac_err_opts(
        opts,
        "verify",
        "--verify does not support --aln-manifest (use --file <path>)",
        int64_t{1},
        t0
      );
    } else if (al_is_null(file_p)) {
      return xac_err_opts(opts, "verify", "--verify requires --file <path>", int64_t{1}, t0);
    } else if (!al_truthy(xac_regular_file_p(file_p))) {
      return xac_err_opts(opts, "verify", al_cat("input file not found: ", file_p), int64_t{1}, t0);
    } else if (al_truthy(xac_non_x64_target_p(opts))) {
      return xac_err_opts(
        opts,
        "verify",
        al_cat("--verify does not support --target ", al_get(opts, "target")),
        int64_t{1},
        t0
      );
    } else if (!(al_is_null(al_get(opts, "xao-cache")))) {
      return xac_err_opts(opts, "verify", "--verify does not support --xao-cache", int64_t{1}, t0);
    } else if ((!(al_is_null(al_get(opts, "caps")))) && (!(al_equal(al_get(opts, "caps"), "none")))) {
      return xac_err_opts(
        opts,
        "verify",
        "--verify requires --caps none (or omit --caps)",
        int64_t{1},
        t0
      );
    } else if (al_truthy(al_get(opts, "opt-laws"))) {
      return xac_err_opts(
        opts,
        "verify",
        "--verify requires built-in optimizer laws",
        int64_t{1},
        t0
      );
    } else {
      return xac_let_tagged(
        e(xac_err_opts(opts, "verify", e, int64_t{1}, t0)),
        al_sym("bundled"),
        work_src0,
        bpair,
        xac_prepare_bundled_file(opts, file_p, self_dir),
        xac_let_tagged(
          e(
            [&]() -> AlVal {
              (void)(xac_cleanup_bundle(bpair));
              return xac_err_opts(opts, "verify", e, int64_t{1}, t0);
            }()
          ),
          al_sym("expanded"),
          work_src,
          mpair,
          xac_maybe_expand_macros(opts, self_dir, work_src0, bpair),
          xac_let_ok_with(
            e(
              [&]() -> AlVal {
                (void)(xac_cleanup_mac(mpair));
                (void)(xac_cleanup_bundle(bpair));
                return xac_err_opts(opts, "verify", e, int64_t{1}, t0);
              }()
            ),
            (compiler(xac_resolve_compiler(opts, self_dir)))(lean_bin(xac_resolve_lean_bin(opts, self_dir))),
            [&]() -> AlVal {
              const auto lean_exe = xac_probe_lean_exe();
              if (al_is_null(lean_exe)) {
                (void)(xac_cleanup_mac(mpair));
                (void)(xac_cleanup_bundle(bpair));
                return xac_err_opts(
                  opts,
                  "verify",
                  "Lean 4 binary not found on PATH or $HOME/.local/lean4/bin/lean",
                  int64_t{1},
                  t0
                );
              } else {
                return xac_let_ok_with(
                  e(
                    [&]() -> AlVal {
                      (void)(xac_cleanup_mac(mpair));
                      (void)(xac_cleanup_bundle(bpair));
                      return xac_err_opts(opts, "verify", e, int64_t{1}, t0);
                    }()
                  ),
                  td(xac_mktemp_dir("xa_verify"))(),
                  [&]() -> AlVal {
                    const auto rc = xac_verify_snapshot(
                      opts,
                      self_dir,
                      compiler,
                      lean_bin,
                      lean_exe,
                      work_src,
                      xac_verify_lib_mods(work_src0, bpair),
                      xac_orig_label(opts, "file"),
                      td,
                      t0
                    );
                    (void)(xac_rm_temp_dir(td));
                    (void)(xac_cleanup_mac(mpair));
                    (void)(xac_cleanup_bundle(bpair));
                    return rc;
                  }()
                );
              }
            }()
          )
        )
      );
    }
  }
}

/// Return the 16 MiB cap enforced when snapshotting non-regular stream inputs (pipes, FIFOs, /dev/fd).
[[nodiscard]] int64_t xac_input_cap() {
  return int64_t{16777216};
}

/// Check whether a string is a 1..9-digit ASCII decimal file descriptor number.
[[nodiscard]] bool xac_all_digits_p(std::string s) {
  return ((al_len(s) > int64_t{0}) &&
    (al_len(s) <= int64_t{9}) &&
    xac_all_digits_loop(s, int64_t{0}, al_len(s)));
}

/// Tail-recursively verify every byte in a string is an ASCII digit ('0'..'9').
[[nodiscard]] bool xac_all_digits_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if ((al_at(s, i) >= int64_t{48}) && (al_at(s, i) <= int64_t{57})) {
    return xac_all_digits_loop(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return false;
  }
}

/// Test whether string s starts with literal prefix pfx.
[[nodiscard]] bool xac_has_prefix_p(std::string s, std::string pfx) {
  return ((al_len(s) >= al_len(pfx)) && al_equal(al_sub(s, int64_t{0}, al_len(pfx)), pfx));
}

/// Return (fd-or-nil . stat-or-nil) for p so callers can reuse the sys-stat tuple on ordinary regular files.
// local
// effects: (!fs-ro !try)
[[nodiscard]] std::pair<AlVal, AlVal> xac_stream_fd_with_stat(std::string p) {
  if (al_equal(p, "/dev/stdin")) {
    return std::pair<AlVal, AlVal>{"0", nullptr};
  } else if (xac_has_prefix_p(p, "/dev/fd/") && xac_all_digits_p(al_sub(p, int64_t{8}, al_len(p)))) {
    return std::pair<AlVal, AlVal>{al_sub(p, int64_t{8}, al_len(p)), nullptr};
  } else if (xac_has_prefix_p(p, "/proc/self/fd/") &&
    xac_all_digits_p(al_sub(p, int64_t{14}, al_len(p)))) {
    return std::pair<AlVal, AlVal>{al_sub(p, int64_t{14}, al_len(p)), nullptr};
  } else {
    const auto st = xac_try_stat(p);
    if ((!al_is_null(st)) &&
      (!(al_truthy(al_nth(int64_t{3}, st)))) &&
      al_truthy([&]() -> AlVal {
        const auto ty = (al_nth(int64_t{2}, st) & int64_t{61440});
        return ((ty == int64_t{4096}) || (ty == int64_t{8192}) || (ty == int64_t{49152}));
      }())) {
      return std::pair<AlVal, AlVal>{"", st};
    } else {
      return std::pair<AlVal, AlVal>{nullptr, st};
    }
  }
}

/// fd paths are read through /proc/<our pid>/fd/N (the child sees its own fds
/// on /dev/fd), everything is capped with head -c.
// effects: !exec
[[nodiscard]] XacResult<std::string> xac_read_stream(std::string p, std::string fdn) {
  const auto cap = xac_input_cap();
  const auto script = ((al_len(fdn) > int64_t{0}) ? "exec /usr/bin/head -c \"$1\" \"/proc/$PPID/fd/$2\"" : "exec /usr/bin/head -c \"$1\" -- \"$2\"");
  const auto ex = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    script,
    "_",
    al_str(al_fx_add(cap, int64_t{1})),
    ((al_len(fdn) > int64_t{0}) ? fdn : p)
  ), "");
  const auto out = al_nth(int64_t{1}, ex);
  if (!(al_nth(int64_t{0}, ex) == int64_t{0})) {
    return al_cons(nullptr, al_cat("cannot read input ", p, ": ", xac_trim(al_nth(int64_t{2}, ex))));
  } else if (al_len(out) > cap) {
    return al_cons(nullptr, al_cat("input ", p, " exceeds ", al_str(cap), " byte limit"));
  } else {
    return al_cons(true, out);
  }
}

/// -> (ok . #(opts tmpdir file-st)) | (nil . (msg . tmpdir))
/// Snapshot any non-regular stream inputs referenced by the listed CLI option keys into private temp files,
/// returning any cached stat tuple for ordinary --file paths separately so opts stays pure CLI flags.
// effects: (!fs !exec !try)
[[nodiscard]] XacResult<AlVal> xac_mat_keys(XacStrlist keys, XacOpts opts, AlVal td) {
  return xac_mat_keys_seen(keys, opts, td, AlMap{}, nullptr);
}

/// seen: map from normalized stream key to snapshot path so each distinct stream is read once
/// and shared by every option that names it (a pipe cannot be read twice).
// effects: (!fs !exec !try)
[[nodiscard]] XacResult<AlVal> xac_mat_keys_seen(XacStrlist keys, XacOpts opts, AlVal td, XacStrmap seen, AlVal file_st) {
  if (al_is_null(keys)) {
    return al_cons(true, std::vector<AlVal>{opts, td, file_st});
  } else {
    const auto k = al_head(keys);
    const auto p = al_get(opts, k);
    const auto sres = al_if(((!al_is_null(p)) && al_is_str(p) && (al_len(p) > int64_t{0})), [&]() { return xac_stream_fd_with_stat(p); }, [&]() { return al_cons(nullptr, nullptr); });
    const auto fdn = al_head(sres);
    const auto st = al_tail(sres);
    if (al_is_null(fdn)) {
      const auto fst1 = al_if((al_equal(k, "file") && (!al_is_null(st))), [&]() { return st; }, [&]() { return file_st; });
      return xac_mat_keys_seen(al_tail(keys), opts, td, seen, fst1);
    } else if (al_has(seen, xac_seen_key(p, fdn))) {
      return xac_mat_keys_seen(
        al_tail(keys),
        xac_mat_note(k, p, al_put(opts, k, al_get(seen, xac_seen_key(p, fdn)))),
        td,
        seen,
        file_st
      );
    } else {
      return xac_let_ok_with(
        e(al_cons(nullptr, al_cons(e, td))),
        (bytes(xac_read_stream(p, fdn)))(dir(al_if(al_is_null(td), [&]() { return xac_mktemp_dir("xa_cli_in"); }, [&]() { return al_cons(true, td); }))),
        [&]() -> AlVal {
          const auto dest = xac_path_join(dir, al_cat(k, ".in"));
          const auto w = al_try([=]() -> AlVal {
            return bytes_write_file(bytes, dest, int64_t{384});
          });
          if (al_eq(al_at_c<0>(w), al_sym("ok"))) {
            return xac_mat_keys_seen(
              al_tail(keys),
              xac_mat_note(k, p, al_put(opts, k, dest)),
              dir,
              al_put(seen, xac_seen_key(p, fdn), dest),
              file_st
            );
          } else {
            return al_cons(nullptr, al_cons(al_cat("cannot snapshot input ", p), dir));
          }
        }()
      );
    }
  }
}

/// Remember the path the user typed (snapshot paths are temp files).
/// Normalize a stream path or numeric fd into a deduplication key so pipes are never read twice.
[[nodiscard]] std::string xac_seen_key(std::string p, std::string fdn) {
  if (al_len(fdn) > int64_t{0}) {
    return al_cat("fd:", fdn);
  } else {
    return p;
  }
}

/// Record the original user-supplied path under 'orig-<key>' before replacing it with a temp snapshot path.
[[nodiscard]] XacOpts xac_mat_note(std::string k, std::string p, XacOpts opts) {
  return al_put(opts, al_cat("orig-", k), p);
}

/// Return the user's original path label for an option key, falling back to its current value.
[[nodiscard]] AlVal xac_orig_label(XacOpts opts, std::string k) {
  return al_map_get_or(opts, al_cat("orig-", k), al_get(opts, k));
}

