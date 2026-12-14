// [Alien pure view (cpp) | 69 fns, 0 structs | 0 effectful]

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
template <typename... Args> inline AlVal sexp(Args&&...) { return {}; }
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
template <typename A, typename B> inline auto al_shr(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a))) >> (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL);
  } else { (void)a; (void)b; return AlVal{}; }
}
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
inline std::string al_format_sexp(const AlVal&) { return {}; }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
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

[[nodiscard]] std::string xar_kt_sanitize_ident(std::string raw, auto kw);
[[nodiscard]] std::string xar_kt_pascal_ident(std::string raw, auto kw);
[[nodiscard]] std::string xar_kt_render_type_tp(auto ty0, auto kw, auto env, auto stbl, auto tpset);
[[nodiscard]] std::string xar_kt_render_quote(auto q);
[[nodiscard]] std::string xar_kt_render_cond(auto expr, auto env, auto stbl);
[[nodiscard]] AlVal xar_kt_prescan_lookup(std::string tbl, std::string hn, auto env, auto stbl);
[[nodiscard]] std::string xar_kt_render_qq(auto q, auto env, auto stbl, int64_t depth);
[[nodiscard]] std::string xar_kt_render_expr(auto expr, auto env, auto stbl);

/// Return 4-space indentation for a Kotlin nesting level, fast-pathing depths 0..6.
[[nodiscard]] std::string xar_kt_indent(int64_t lvl) {
  return xar_indent(lvl);
}

/// Format a byte as a Kotlin `\u00NN` escape for ASCII control bytes or invalid UTF-8 bytes.
// local
[[nodiscard]] std::string xar_kt_u_byte(int64_t cc) {
  return al_cat("\\u00", xar_hex_nibble((al_shr(cc, int64_t{4}) & int64_t{15})), xar_hex_nibble((cc & int64_t{15})));
}

/// Map ASCII control characters, quotes, backslashes, and `$` to canonical Kotlin string escapes.
// local
[[nodiscard]] std::string xar_kt_esc_ascii(int64_t cc) {
  const auto xar_case_k = cc;
  switch (al_int(xar_case_k)) {
    case int64_t{8}:
    {
      return "\\b";
    }
    case int64_t{9}:
    {
      return "\\t";
    }
    case int64_t{10}:
    {
      return "\\n";
    }
    case int64_t{13}:
    {
      return "\\r";
    }
    case int64_t{34}:
    {
      return "\\\"";
    }
    case int64_t{36}:
    {
      return "\\$";
    }
    case int64_t{92}:
    {
      return "\\\\";
    }
    default: {
      return xar_kt_u_byte(cc);
    }
  }
}

/// Tail-recursively build a Kotlin double-quoted string literal escaping `$` interpolation triggers and raw bytes.
// local
[[nodiscard]] std::string xar_kt_escape_str_loop(std::string s, int64_t i, int64_t n, int64_t seg, auto acc) {
  if (i >= n) {
    return al_bytes_concat(al_cons("\"", al_reverse(al_cons("\"", xar_cge_flush(s, seg, i, acc)))));
  } else {
    const auto cc = al_at(s, i);
    if (cc < int64_t{128}) {
      if ((cc == int64_t{34}) ||
        (cc == int64_t{36}) ||
        (cc == int64_t{92}) ||
        (cc < int64_t{32}) ||
        (cc == int64_t{127})) {
        return xar_kt_escape_str_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(i, int64_t{1}),
          al_cons(xar_kt_esc_ascii(cc), xar_cge_flush(s, seg, i, acc))
        );
      } else {
        return xar_kt_escape_str_loop(s, al_fx_add(i, int64_t{1}), n, seg, acc);
      }
    } else {
      const auto k = xar_utf8_seq_len(s, i, n);
      if (k > int64_t{0}) {
        return xar_kt_escape_str_loop(s, al_fx_add(i, k), n, seg, acc);
      } else {
        return xar_kt_escape_str_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(i, int64_t{1}),
          al_cons(xar_kt_u_byte(cc), xar_cge_flush(s, seg, i, acc))
        );
      }
    }
  }
}

/// Wrap a byte string in a Kotlin double-quoted string literal safe against `$` interpolation and raw bytes.
[[nodiscard]] std::string xar_kt_escape_str(std::string s) {
  return xar_kt_escape_str_loop(s, int64_t{0}, al_len(s), int64_t{0}, nullptr);
}

/// Return the set of Kotlin hard reserved keywords escaped with backticks when used as identifiers.
[[nodiscard]] AlMap xar_kt_kw_map() {
  return xar_list_to_set(
    al_list(
      "as",
      "break",
      "class",
      "continue",
      "do",
      "else",
      "false",
      "for",
      "fun",
      "if",
      "in",
      "interface",
      "is",
      "null",
      "object",
      "package",
      "return",
      "super",
      "this",
      "throw",
      "true",
      "try",
      "typealias",
      "typeof",
      "val",
      "var",
      "when",
      "while"
    )
  );
}

/// Ensure a Kotlin identifier is non-empty, not underscore-only, does not start with a digit, and backtick-escapes hard keywords.
// local
[[nodiscard]] std::string xar_kt_fix_head(std::string s, auto kw) {
  const auto s1 = al_if(((al_len(s) == int64_t{0}) || al_truthy(xar_go_all_under_p(s, int64_t{0}, al_len(s)))), [&]() { return "v_"; }, [&]() { return s; });
  const auto c0 = al_at_c<0>(s1);
  const auto s2 = al_if(((c0 >= int64_t{48}) && (c0 <= int64_t{57})), [&]() { return al_cat("_", s1); }, [&]() { return s1; });
  if (al_has(kw, s2)) {
    return al_cat("`", s2, "`");
  } else {
    return s2;
  }
}

/// Sanitize dot-separated module segments into a Kotlin PascalCase `object` namespace identifier.
// local
[[nodiscard]] std::string xar_kt_mod_pascal_segs(auto segs, auto kw, auto acc) {
  if (al_is_null(segs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_kt_mod_pascal_segs(
      al_tail(segs),
      kw,
      al_cons(xar_kt_pascal_ident(al_head(segs), kw), acc)
    );
  }
}

/// Convert a dotted Alien module name into its Kotlin PascalCase `object` namespace name.
[[nodiscard]] std::string xar_kt_mod_ns(std::string mlow, auto kw) {
  return xar_kt_mod_pascal_segs(
    xar_split_dot_loop(mlow, int64_t{0}, al_len(mlow), int64_t{0}, nullptr),
    kw,
    nullptr
  );
}

/// Compute the base lowerCamelCase Kotlin identifier for a raw symbol, preserving qualified `mod/member` paths.
// local
[[nodiscard]] std::string xar_kt_sanitize_ident_base(std::string raw, auto kw) {
  if (al_equal(raw, "_")) {
    return "_";
  } else {
    const auto n = al_len(raw);
    const auto sl = [&]() -> AlVal {
      if (al_equal(raw, "/") ||
        al_equal(raw, "fx/") ||
        al_equal(raw, "f64/") ||
        (al_bytes_find_byte(raw, int64_t{0}, int64_t{47}) < int64_t{0})) {
        return int64_t{-1};
      } else {
        return xar_last_slash_loop(raw, int64_t{0}, n, int64_t{-1});
      }
    }();
    if ((sl > int64_t{0}) &&
      (al_fx_add(sl, int64_t{1}) < n) &&
      al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, int64_t{0}, sl), kw))) {
      const auto pfx = al_sub(raw, int64_t{0}, sl);
      const auto mem = al_sub(raw, al_fx_add(sl, int64_t{1}), n);
      return al_cat(xar_kt_mod_ns(al_string_downcase(pfx), kw), ".", xar_kt_sanitize_ident(mem, kw));
    } else {
      return xar_kt_fix_head(xar_go_san_loop(raw, int64_t{0}, n, nullptr, nullptr), kw);
    }
  }
}

/// Look up the injective mangled Kotlin identifier via `scache`, `mg:` override, or base camelCase sanitization.
[[nodiscard]] std::string xar_kt_sanitize_ident(std::string raw, auto kw) {
  if (al_equal(raw, "_")) {
    return "_";
  } else {
    const auto sc = al_get(kw, al_sym("scache"));
    const auto hit = al_if(al_is_null(sc), [&]() { return nullptr; }, [&]() { return al_get(sc, raw); });
    if (!al_is_null(hit)) {
      return hit;
    } else {
      const auto mg = al_get(kw, al_cat("mg: ", raw));
      if (!al_is_null(mg)) {
        return mg;
      } else {
        return xar_kt_sanitize_ident_base(raw, kw);
      }
    }
  }
}

/// Convert a raw Alien name into a keyword-safe PascalCase Kotlin class, interface, or type-parameter name.
[[nodiscard]] std::string xar_kt_pascal_ident(std::string raw, auto kw) {
  return xar_kt_fix_head(xar_pascal_loop(raw, int64_t{0}, al_len(raw), true, nullptr), kw);
}

/// Convert a raw Alien field name into a keyword-safe lowerCamelCase Kotlin property name.
[[nodiscard]] std::string xar_kt_field_ident(std::string raw, auto kw) {
  return xar_kt_fix_head(
    xar_go_san_loop(al_string_downcase(raw), int64_t{0}, al_len(raw), nullptr, nullptr),
    kw
  );
}

/// Strip surrounding backticks from a Kotlin identifier before appending a numeric disambiguation suffix.
// local
[[nodiscard]] std::string xar_kt_unquote_ident(std::string s) {
  const auto n = al_len(s);
  if ((n >= int64_t{2}) &&
    (al_at_c<0>(s) == int64_t{96}) &&
    (al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{96})) {
    return al_sub(s, int64_t{1}, al_fx_sub(n, int64_t{1}));
  } else {
    return s;
  }
}

/// Precompute base Kotlin identifiers and a raw-to-base map in one pass for collision assignment.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_kt_mangle_bases(auto names, auto kw, auto bases, auto bmap) {
  if (al_is_null(names)) {
    return std::make_tuple(bases, bmap);
  } else {
    const auto raw = al_head(names);
    const auto b = xar_kt_sanitize_ident_base(raw, kw);
    return xar_kt_mangle_bases(al_tail(names), kw, al_put(bases, b, true), al_put(bmap, raw, b));
  }
}

/// Assign unique Kotlin identifiers across all program symbols while populating the `scache` memo table.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_kt_mangle_assign(auto names, auto kw, auto bases, auto bmap, auto taken, auto ov, auto scache) {
  if (al_is_null(names)) {
    return std::make_tuple(taken, ov, scache);
  } else {
    const auto raw = al_head(names);
    const auto b = al_get(bmap, raw);
    const auto cacheable = (al_bytes_find_byte(raw, int64_t{0}, int64_t{47}) < int64_t{0});
    if (al_equal(raw, "_") || (!(al_has(taken, b)))) {
      return xar_kt_mangle_assign(
        al_tail(names),
        kw,
        bases,
        bmap,
        al_put(taken, b, raw),
        ov,
        al_if(al_truthy(cacheable), [&]() { return al_put(scache, raw, b); }, [&]() { return scache; })
      );
    } else {
      const auto stem = xar_kt_unquote_ident(b);
      const auto cand = xar_mangle_fresh(stem, int64_t{2}, taken, bases);
      return xar_kt_mangle_assign(
        al_tail(names),
        kw,
        bases,
        bmap,
        al_put(taken, cand, raw),
        al_put(ov, al_cat("mg: ", raw), cand),
        al_if(al_truthy(cacheable), [&]() { return al_put(scache, raw, cand); }, [&]() { return scache; })
      );
    }
  }
}

/// Build the per-program Kotlin keyword, `scache`, and injective mangling table.
[[nodiscard]] AlMap xar_kt_build_mangle(auto forms, auto stbl) {
  const auto kw00 = al_put(xar_kt_kw_map(), "qm-on", true);
  const auto kw0 = xar_top_slash_marks(stbl, xar_merge_map(kw00, xar_qual_mods_loop(forms, AlMap{})));
  const auto names = xar_collect_syms(forms, nullptr, AlMap{}, nullptr);
  const auto taken0 = al_put(AlMap{}, "_", true);
  const auto [bases, bmap] = xar_kt_mangle_bases(names, kw0, AlMap{}, AlMap{});
  const auto [taken, ov, scache] = xar_kt_mangle_assign(names, kw0, bases, bmap, taken0, AlMap{}, AlMap{});
  return al_put(xar_mangle_marks(al_map_keys(taken), xar_merge_map(kw0, ov)), al_sym("scache"), scache);
}

/// Fetch the prebuilt Kotlin mangling/keyword table from `stbl`, falling back to the base keyword set.
[[nodiscard]] AlMap xar_kt_stbl_kw(auto stbl) {
  const auto k = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__kw_kotlin"); });
  if (al_is_null(k)) {
    return xar_kt_kw_map();
  } else {
    return k;
  }
}

/// Create a fresh Kotlin lexical scope environment backed by the symbol table's mangling map.
[[nodiscard]] AlVal xar_kt_env_empty(auto stbl) {
  return std::vector<AlVal>{AlMap{}, AlMap{}, xar_kt_stbl_kw(stbl), nullptr, AlMap{}, AlMap{}};
}

/// Allocate a collision-free Kotlin local variable name, appending numeric suffixes on shadowing collisions.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_kt_env_alloc(auto raw_sym, auto env) {
  const auto raw = al_if(al_is_sym(raw_sym), [&]() { return al_str(raw_sym); }, [&]() { return "_v"; });
  const auto kw = xar_env_kw(env);
  const auto base = xar_kt_sanitize_ident(raw, kw);
  const auto rmap = xar_env_rmap(env);
  const auto used = xar_env_used(env);
  const auto chosen = al_if(al_has(used, base), [&]() { return xar_env_fresh_loop(xar_kt_unquote_ident(base), int64_t{2}, used, kw); }, [&]() { return base; });
  const auto nrmap = al_put(rmap, raw, chosen);
  const auto nused = al_put(used, chosen, true);
  return std::make_tuple(chosen, std::vector<AlVal>{
    nrmap,
    nused,
    kw,
    xar_env_curmod(env),
    xar_env_aliases(env),
    xar_env_unqual(env),
  });
}

/// Allocate a fresh Kotlin local name while keeping `_` intact for destructuring discards.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_kt_env_alloc_wild(auto raw_sym, auto env) {
  const auto raw = al_if(al_is_sym(raw_sym), [&]() { return al_str(raw_sym); }, [&]() { return "_"; });
  if (al_equal(raw, "_")) {
    return std::make_tuple("_", env);
  } else {
    return xar_kt_env_alloc(raw_sym, env);
  }
}

/// Mark sanitized imported symbol names as used in the Kotlin scope environment.
// local
[[nodiscard]] AlVal xar_kt_add_used_idents(auto ks, auto kw, auto used) {
  if (al_is_null(ks)) {
    return used;
  } else {
    return xar_kt_add_used_idents(
      al_tail(ks),
      kw,
      al_put(used, xar_kt_sanitize_ident(al_head(ks), kw), true)
    );
  }
}

/// Update Kotlin scope aliases and unqualified imports from an `(import ...)` form.
[[nodiscard]] AlVal xar_kt_env_apply_import(auto env, auto f, auto stbl) {
  if (!(al_is_pair(al_tail(f)) && al_is_sym(al_head(al_tail(f))))) {
    return env;
  } else {
    const auto tm = al_string_downcase(al_str(al_head(al_tail(f))));
    const auto [has_al, alias, has_on, onlys] = xar_parse_import_opts(al_tail(al_tail(f)), nullptr, nullptr, nullptr, nullptr);
    const auto apfx = al_if(al_truthy(has_al), [&]() { return al_string_downcase(al_str(alias)); }, [&]() { return tm; });
    const auto al0 = xar_env_aliases(env);
    const auto al1 = al_put(al_if(al_is_null(al0), [&]() { return AlMap{}; }, [&]() { return al0; }), apfx, tm);
    const auto uq0 = [&]() -> AlVal {
      const auto m = xar_env_unqual(env);
      if (al_is_null(m)) {
        return AlMap{};
      } else {
        return m;
      }
    }();
    const auto uq1 = [&]() -> AlVal {
      if (al_truthy(has_on) && al_truthy(xar_proper_list_p(onlys))) {
        return xar_env_add_only(uq0, tm, onlys);
      } else if (al_truthy(has_al)) {
        return uq0;
      } else {
        const auto exp_all = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__mod_exp_all_", tm)); });
        const auto exps = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__mod_exps_", tm)); });
        if ((!al_truthy(exp_all)) && (!al_is_null(exps))) {
          return xar_env_add_keys(uq0, tm, al_map_keys(exps));
        } else {
          const auto defs = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__mod_defs_", tm)); });
          if (al_is_null(defs)) {
            return uq0;
          } else {
            return xar_env_add_keys(uq0, tm, al_map_keys(defs));
          }
        }
      }
    }();
    const auto kw = xar_env_kw(env);
    const auto u1 = xar_kt_add_used_idents(al_map_keys(uq1), kw, xar_env_used(env));
    return xar_env_with_mod(xar_env_with_used(env, u1), xar_env_curmod(env), al1, uq1);
  }
}

/// Seed top-level or module-local function names into the Kotlin rename map.
// local
[[nodiscard]] AlVal xar_kt_seed_def_names(auto forms, auto rmap, auto kw) {
  if (al_is_null(forms)) {
    return rmap;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (xar_proper_list_len(f) >= int64_t{3}) &&
      (((al_eq(al_head(f), al_sym("def")) ||
            al_eq(al_head(f), al_sym("defun")) ||
            al_eq(al_head(f), al_sym("def-")) ||
            al_eq(al_head(f), al_sym("defun-local"))) &&
          al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) ||
        (al_eq(al_head(f), al_sym("defmacro")) && al_is_sym(al_head(al_tail(f)))))) {
      const auto [_fsym, raw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
      return xar_kt_seed_def_names(
        al_tail(forms),
        al_put(rmap, raw, xar_kt_sanitize_ident(raw, kw)),
        kw
      );
    } else {
      return xar_kt_seed_def_names(al_tail(forms), rmap, kw);
    }
  }
}

/// Seed a Kotlin scope environment with definition names in the current top-level or module scope.
[[nodiscard]] AlVal xar_kt_env_seed_top_defs(auto forms, auto env, [[maybe_unused]] auto stbl) {
  const auto kw = xar_env_kw(env);
  const auto rm = xar_kt_seed_def_names(forms, xar_env_rmap(env), kw);
  return std::vector<AlVal>{
    rm,
    xar_env_used(env),
    kw,
    xar_env_curmod(env),
    xar_env_aliases(env),
    xar_env_unqual(env),
  };
}

/// Resolve a type or ADT name to its Kotlin PascalCase identifier, qualifying cross-module references with `ModNs.`.
[[nodiscard]] std::string xar_kt_lookup_pascal(std::string raw, auto env, auto stbl, auto kw) {
  const auto [tmod, mem] = xar_resolve_mod_sym(raw, true, env, stbl);
  if (!al_is_null(tmod)) {
    const auto qlow = al_cat(tmod, "/", al_string_downcase(mem));
    const auto hit = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__pascal_", qlow)); });
    const auto mbase = xar_kt_fix_head(
      (al_is_null(hit) ? al_str(xar_pascal_loop(mem, int64_t{0}, al_len(mem), true, nullptr)) : al_str(hit)),
      kw
    );
    const auto cm = xar_env_curmod(env);
    if ((!al_is_null(cm)) && al_equal(cm, tmod)) {
      return mbase;
    } else {
      return al_cat(xar_kt_mod_ns(tmod, kw), ".", mbase);
    }
  } else {
    const auto n = al_len(raw);
    const auto sl = al_if((al_equal(raw, "/") || al_equal(raw, "fx/") || al_equal(raw, "f64/")), [&]() { return int64_t{-1}; }, [&]() { return xar_last_slash_loop(raw, int64_t{0}, n, int64_t{-1}); });
    if ((sl > int64_t{0}) &&
      (al_fx_add(sl, int64_t{1}) < n) &&
      al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, int64_t{0}, sl), kw)) &&
      (!(al_truthy(xar_top_type_p(raw, stbl))))) {
      const auto pfx = al_sub(raw, int64_t{0}, sl);
      const auto mem_2 = al_sub(raw, al_fx_add(sl, int64_t{1}), n);
      const auto hit = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__pascal_", al_string_downcase(raw))); });
      const auto mbase = xar_kt_fix_head(
        (al_is_null(hit) ? al_str(xar_pascal_loop(mem_2, int64_t{0}, al_len(mem_2), true, nullptr)) : al_str(hit)),
        kw
      );
      return al_cat(xar_kt_mod_ns(al_string_downcase(pfx), kw), ".", mbase);
    } else {
      const auto low = al_string_downcase(raw);
      const auto hit = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__pascal_", low)); });
      const auto base = al_if(al_is_null(hit), [&]() { return xar_pascal_loop(raw, int64_t{0}, al_len(raw), true, nullptr); }, [&]() { return hit; });
      return xar_kt_fix_head(base, kw);
    }
  }
}

/// Resolve a value/function symbol reference in Kotlin, honoring locals, module qualifiers, and mangling.
[[nodiscard]] std::string xar_kt_env_lookup(std::string raw, auto env, auto stbl) {
  const auto hit = al_get(xar_env_rmap(env), raw);
  if (al_truthy(hit)) {
    return hit;
  } else {
    const auto kw = xar_env_kw(env);
    const auto cm = xar_env_curmod(env);
    const auto [tmod, mem] = xar_resolve_mod_sym(raw, nullptr, env, stbl);
    if (!al_is_null(tmod)) {
      if ((!al_is_null(cm)) && al_equal(cm, tmod)) {
        return xar_kt_sanitize_ident(mem, kw);
      } else {
        return al_cat(xar_kt_mod_ns(tmod, kw), ".", xar_kt_sanitize_ident(mem, kw));
      }
    } else {
      return xar_kt_sanitize_ident(raw, kw);
    }
  }
}

/// Map a packed Alien primitive vector head name to its native Kotlin primitive array type.
// local
[[nodiscard]] std::string xar_kt_prim_vec_type(std::string hn) {
  if (al_equal(hn, "f64-vec")) {
    return "DoubleArray";
  } else if (al_equal(hn, "i64-vec")) {
    return "LongArray";
  } else if (al_equal(hn, "f32-vec")) {
    return "FloatArray";
  } else if (al_equal(hn, "i32-vec")) {
    return "IntArray";
  } else if (al_equal(hn, "u8-vec")) {
    return "ByteArray";
  } else {
    return "List<Any?>";
  }
}

/// Translate a list of Alien type expressions into Kotlin type strings.
[[nodiscard]] AlVal xar_kt_render_type_list(auto tys, auto kw, auto env, auto stbl, auto tpset, auto acc) {
  if (!al_is_pair(tys)) {
    return al_reverse(acc);
  } else {
    return xar_kt_render_type_list(
      al_tail(tys),
      kw,
      env,
      stbl,
      tpset,
      al_cons(xar_kt_render_type_tp(al_head(tys), kw, env, stbl, tpset), acc)
    );
  }
}

/// Translate an atomic Alien type symbol into its idiomatic Kotlin type spelling.
// local
[[nodiscard]] std::string xar_kt_render_atom_type(auto ty, auto kw, auto env, auto stbl, auto eff_tp) {
  const auto [isb, nm] = xar_strip_bang(al_string_downcase(al_str(ty)));
  const auto raw_sym = al_if(al_truthy(isb), [&]() { return al_sub(al_str(ty), int64_t{1}, al_len(al_str(ty))); }, [&]() { return al_str(ty); });
  if ((!al_is_null(eff_tp)) && al_has(eff_tp, nm)) {
    const auto hit = al_get(eff_tp, nm);
    if (al_is_str(hit)) {
      return hit;
    } else {
      return xar_kt_pascal_ident(nm, kw);
    }
  } else if (al_equal(nm, "i64") || al_equal(nm, "fixnum") || al_equal(nm, "int")) {
    return "Long";
  } else if (al_truthy(xar_str_eq2(nm, "f64", "float"))) {
    return "Double";
  } else if (al_equal(nm, "f32")) {
    return "Float";
  } else if (al_truthy(xar_str_eq2(nm, "bool", "boolean"))) {
    return "Boolean";
  } else if (al_equal(nm, "str") ||
    al_equal(nm, "string") ||
    al_equal(nm, "slice") ||
    al_equal(nm, "sym") ||
    al_equal(nm, "symbol")) {
    return "String";
  } else if (al_equal(nm, "f64-vec")) {
    return "DoubleArray";
  } else if (al_equal(nm, "i64-vec")) {
    return "LongArray";
  } else if (al_equal(nm, "f32-vec")) {
    return "FloatArray";
  } else if (al_equal(nm, "i32-vec")) {
    return "IntArray";
  } else if (al_equal(nm, "u8-vec")) {
    return "ByteArray";
  } else if (al_equal(nm, "any") ||
    al_equal(nm, "val") ||
    al_equal(nm, "t") ||
    al_equal(nm, "num") ||
    al_equal(nm, "number")) {
    return "Any?";
  } else if (al_equal(nm, "list") ||
    al_equal(nm, "vec") ||
    al_equal(nm, "vector") ||
    al_equal(nm, "pvec") ||
    al_equal(nm, "tuple")) {
    return "List<Any?>";
  } else if (al_equal(nm, "map")) {
    return "Map<Any?, Any?>";
  } else if (al_equal(nm, "pair")) {
    return "Pair<Any?, Any?>";
  } else if (al_equal(nm, "pid")) {
    return "Any? /* pid */";
  } else if (al_equal(nm, "future")) {
    return "Any? /* future */";
  } else {
    return xar_kt_lookup_pascal(raw_sym, env, stbl, kw);
  }
}

/// Render a Kotlin tuple/values type: `Pair<A, B>` for 2, `Triple<A, B, C>` for 3, and `List<Any?>` with comment for 4+.
// local
[[nodiscard]] std::string xar_kt_render_tuple_type(auto ts) {
  const auto n = xar_proper_list_len(ts);
  if (n == int64_t{0}) {
    return "Unit";
  } else if (n == int64_t{1}) {
    return al_head(ts);
  } else if (n == int64_t{2}) {
    return al_cat("Pair<", al_head(ts), ", ", al_head(al_tail(ts)), ">");
  } else if (n == int64_t{3}) {
    return al_cat("Triple<", al_head(ts), ", ", al_head(al_tail(ts)), ", ", al_nth(int64_t{2}, ts), ">");
  } else {
    return al_cat("List<Any?> /* (", xar_sk_sanitize_blk_cmt(al_string_join(xar_strip_blk_cmts_list(ts, nullptr), ", ")), ") */");
  }
}

/// Translate a compound Alien type form (nullable, List, Map, Pair/Triple, function, union, generic) into Kotlin.
// local
[[nodiscard]] std::string xar_kt_render_compound_type(auto ty, auto kw, auto env, auto stbl, auto tpset, auto eff_tp) {
  const auto [_isb, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
  const auto args = xar_strip_eff_type_args(al_tail(ty), hn, stbl, xar_env_to_mod_ctx(env));
  if (al_equal(hn, "?")) {
    const auto inner = al_if(al_is_pair(args), [&]() { return xar_kt_render_type_tp(al_head(args), kw, env, stbl, tpset); }, [&]() { return "Any?"; });
    return xar_sk_make_optional(inner);
  } else if (al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "pvec")) {
    const auto elem = al_if(al_is_pair(args), [&]() { return xar_kt_render_type_tp(al_head(args), kw, env, stbl, tpset); }, [&]() { return "Any?"; });
    const auto vlen = al_if(al_equal(hn, "list"), [&]() { return int64_t{-1}; }, [&]() { return xar_vec_tail_len(args); });
    const auto slen = xar_t12_len_ident(
      al_if(al_equal(hn, "list"), [&]() { return ""; }, [&]() { return xar_t12_vec_tail_len_sym(args, stbl, eff_tp); }),
      kw
    );
    if (al_len(slen) > int64_t{0}) {
      return al_cat("List<", elem, ">", xar_t12_len_cmt_s(slen));
    } else if (vlen < int64_t{0}) {
      return al_cat("List<", elem, ">");
    } else {
      return al_cat("List<", elem, ">", xar_len_cmt(vlen));
    }
  } else if (al_truthy(xar_prim_vec_head_p(hn))) {
    const auto vlen = xar_prim_vec_len(args);
    const auto slen = xar_t12_len_ident(xar_t12_prim_vec_len_sym(args, stbl, eff_tp), kw);
    if (al_len(slen) > int64_t{0}) {
      return al_cat(xar_kt_prim_vec_type(hn), xar_t12_len_cmt_s(slen));
    } else if (vlen < int64_t{0}) {
      return xar_kt_prim_vec_type(hn);
    } else {
      return al_cat(xar_kt_prim_vec_type(hn), xar_len_cmt(vlen));
    }
  } else if (al_equal(hn, "map")) {
    const auto kt = al_if(al_is_pair(args), [&]() { return xar_kt_render_type_tp(al_head(args), kw, env, stbl, tpset); }, [&]() { return "Any?"; });
    const auto vt = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xar_kt_render_type_tp(al_head(al_tail(args)), kw, env, stbl, tpset); }, [&]() { return "Any?"; });
    return al_cat("Map<", kt, ", ", vt, ">");
  } else if (al_equal(hn, "pair")) {
    const auto at = al_if(al_is_pair(args), [&]() { return xar_kt_render_type_tp(al_head(args), kw, env, stbl, tpset); }, [&]() { return "Any?"; });
    const auto bt = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xar_kt_render_type_tp(al_head(al_tail(args)), kw, env, stbl, tpset); }, [&]() { return "Any?"; });
    return al_cat("Pair<", at, ", ", bt, ">");
  } else if (al_equal(hn, "tuple") || al_equal(hn, "values")) {
    return xar_kt_render_tuple_type(xar_kt_render_type_list(args, kw, env, stbl, tpset, nullptr));
  } else if (al_truthy(xar_str_eq2(hn, "fn", "function"))) {
    const auto ps = al_if((al_is_pair(args) && al_truthy(xar_proper_list_p(al_head(args)))), [&]() { return xar_kt_render_type_list(al_head(args), kw, env, stbl, tpset, nullptr); }, [&]() { return nullptr; });
    const auto rt = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xar_kt_render_type_tp(al_head(al_tail(args)), kw, env, stbl, tpset); }, [&]() { return "Any?"; });
    return al_cat("(", al_string_join(ps, ", "), ") -> ", rt);
  } else if (al_equal(hn, "or")) {
    const auto sn = xar_t12_sym_union_names(xar_flatten_or_args(args));
    if (!al_is_null(sn)) {
      return al_cat("String", xar_sk_sym_cmt(sn));
    } else {
      const auto ts = xar_dedup_strs(
        xar_strip_blk_cmts_list(
          xar_kt_render_type_list(xar_flatten_or_args(args), kw, env, stbl, tpset, nullptr),
          nullptr
        )
      );
      if (al_is_null(ts)) {
        return "Any?";
      } else if (al_is_null(al_tail(ts))) {
        return al_head(ts);
      } else {
        return al_cat("Any? /* ", xar_sk_sanitize_blk_cmt(al_string_join(ts, " | ")), " */");
      }
    }
  } else if (al_equal(hn, "struct")) {
    if (al_is_pair(args) && al_is_null(al_tail(args))) {
      return xar_kt_render_type_tp(al_head(args), kw, env, stbl, tpset);
    } else {
      return "Any?";
    }
  } else if (al_truthy(xar_str_eq2(hn, "pid", "future"))) {
    if (al_is_pair(args)) {
      const auto inner = xar_sk_sanitize_blk_cmt(xar_strip_blk_cmts(xar_kt_render_type_tp(al_head(args), kw, env, stbl, tpset)));
      return al_cat("Any? /* ", hn, "<", inner, "> */");
    } else {
      return al_cat("Any? /* ", hn, " */");
    }
  } else {
    const auto cname = xar_kt_lookup_pascal(al_str(al_head(ty)), env, stbl, kw);
    const auto ts = xar_kt_render_type_list(args, kw, env, stbl, eff_tp, nullptr);
    if (al_is_null(ts)) {
      return cname;
    } else {
      return al_cat(cname, "<", al_string_join(ts, ", "), ">");
    }
  }
}

/// Translate any Alien gradual type expression into Kotlin type syntax, preserving Wave-T12/T15 refinements, singletons, records, and projections.
[[nodiscard]] std::string xar_kt_render_type_tp(auto ty0, auto kw, auto env, auto stbl, auto tpset) {
  const auto ty = xar_canon_or_nil_ty(ty0);
  const auto eff_tp = xar_eff_tpset(tpset, stbl);
  if (al_truthy(xar_t15_record_p(ty))) {
    return xar_t15_render_record(ty, "kotlin", kw, env, stbl, eff_tp);
  } else if (al_truthy(xar_t18b_dyn_type_p(ty))) {
    return xar_t18b_render_dyn_type(ty, "kotlin", kw, env, stbl, eff_tp);
  } else if (al_truthy(xar_t15_projection_trait(ty, stbl))) {
    return xar_t15_kt_render_projection(ty, kw, env, stbl, eff_tp);
  } else if (al_truthy(xar_t12_sym_lit_p(ty))) {
    return al_cat("String", xar_sk_sym_cmt(al_list(xar_t12_sym_lit_name(ty))));
  } else if (al_truthy(xar_t12_refine_p(ty, stbl, xar_env_to_mod_ctx(env)))) {
    return al_cat(xar_kt_render_type_tp(xar_t12_refine_base(ty), kw, env, stbl, tpset), " /* ", xar_sk_sanitize_blk_cmt(xar_t12_refine_note(ty)), " */");
  } else if (al_is_sym(ty)) {
    return xar_kt_render_atom_type(ty, kw, env, stbl, eff_tp);
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    return xar_kt_render_compound_type(ty, kw, env, stbl, tpset, eff_tp);
  } else {
    return "Any?";
  }
}

/// Translate an Alien type expression into Kotlin without active generic type parameters.
[[nodiscard]] std::string xar_kt_render_type(auto ty, auto kw, auto env, auto stbl) {
  return xar_kt_render_type_tp(ty, kw, env, stbl, nullptr);
}

/// Render a Kotlin 64-bit `Long` literal (`123L`), using `BigInteger("...")` when outside signed 64-bit range.
[[nodiscard]] std::string xar_kt_int_lit(auto q) {
  if ((q > int64_t{9223372036854775807LL}) || (q < int64_t{-9223372036854775807LL-1})) {
    return al_cat("java.math.BigInteger(\"", al_str(q), "\")");
  } else {
    return al_cat(al_str(q), "L");
  }
}

/// Render a Kotlin floating-point literal, mapping NaN and +/-Inf to standard Kotlin `Double` constants.
[[nodiscard]] std::string xar_kt_f64_lit(auto x) {
  const auto t0 = al_str(x);
  if (!(x == x)) {
    return "Double.NaN";
  } else if (al_equal(t0, "inf")) {
    return "Double.POSITIVE_INFINITY";
  } else if (al_equal(t0, "-inf")) {
    return "Double.NEGATIVE_INFINITY";
  } else {
    return t0;
  }
}

/// Fold reversed element expressions into nested Kotlin `Pair(...)` calls for dotted quoted lists.
// local
[[nodiscard]] std::string xar_kt_fold_cons(auto ritems, auto tail_str) {
  if (al_is_null(ritems)) {
    return al_narrow<std::string>(tail_str);
  } else {
    return xar_kt_fold_cons(al_tail(ritems), al_cat("Pair(", al_head(ritems), ", ", tail_str, ")"));
  }
}

/// Render a quoted list as a Kotlin `listOf(...)` / `emptyList()` call, falling back to nested `Pair` on dotted tails.
// local
[[nodiscard]] std::string xar_kt_render_quote_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    if (al_is_null(acc)) {
      return "emptyList()";
    } else {
      return xar_fmt_delim_packed("listOf(", ")", al_reverse(acc), "    ", nullptr, int64_t{96});
    }
  } else if (al_is_pair(xs) &&
    (!(al_is_sym(al_head(xs)) && al_eq(al_head(xs), al_sym("__xa_vec_lit"))))) {
    return xar_kt_render_quote_list(al_tail(xs), al_cons(xar_kt_render_quote(al_head(xs)), acc));
  } else {
    return xar_kt_fold_cons(acc, xar_kt_render_quote(xs));
  }
}

/// Render quoted Alien data into idiomatic Kotlin literals (`null`, `true`, numbers, strings, `listOf`).
[[nodiscard]] std::string xar_kt_render_quote(auto q) {
  if (al_is_null(q)) {
    return "null";
  } else if (al_eq(q, true)) {
    return "true";
  } else if (al_is_int(q)) {
    return xar_kt_int_lit(q);
  } else if (al_is_f64(q)) {
    return xar_kt_f64_lit(q);
  } else if (al_is_str(q)) {
    return xar_kt_escape_str(al_narrow<std::string>(q));
  } else if (al_is_sym(q)) {
    return xar_kt_escape_str(al_str(q));
  } else if (al_is_vec(q)) {
    return xar_kt_render_quote_list(xar_vec_to_list(q), nullptr);
  } else if (al_is_pair(q)) {
    if (al_is_sym(al_head(q)) && al_eq(al_head(q), al_sym("__xa_vec_lit"))) {
      return xar_kt_render_quote_list(al_tail(q), nullptr);
    } else {
      return xar_kt_render_quote_list(q, nullptr);
    }
  } else {
    return xar_kt_escape_str(al_format_sexp(q));
  }
}

/// Parenthesize a Kotlin receiver expression when spaces or a leading unary minus could change precedence.
[[nodiscard]] std::string xar_kt_wrap_recv(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return "null";
  } else {
    const auto c0 = al_at_c<0>(s);
    if ((c0 == int64_t{45}) ||
      (al_truthy(xar_str_contains_p(s, " ")) &&
        (!(al_truthy(xar_balanced_wrap_p(s, int64_t{40}, int64_t{41})))))) {
      return al_cat("(", s, ")");
    } else {
      return s;
    }
  }
}

/// Render a list of expressions into Kotlin expression strings.
[[nodiscard]] AlVal xar_kt_render_expr_list(auto xs, auto env, auto stbl, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(xs)) {
    return xar_kt_render_expr_list(
      al_tail(xs),
      env,
      stbl,
      al_cons(xar_kt_render_expr(al_head(xs), env, stbl), acc)
    );
  } else {
    return al_reverse(al_cons(xar_kt_render_expr(xs, env, stbl), acc));
  }
}

/// Render each operand of a Kotlin boolean condition chain.
// local
[[nodiscard]] AlVal xar_kt_render_cond_list(auto xs, auto env, auto stbl, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xar_kt_render_cond_list(
      al_tail(xs),
      env,
      stbl,
      al_cons(xar_kt_render_cond(al_head(xs), env, stbl), acc)
    );
  }
}

/// Check whether an expression statically produces a Kotlin `Boolean` (so conditions avoid bogus `!= null`).
[[nodiscard]] bool xar_kt_bool_expr_p(auto expr, auto env, auto stbl) {
  if (al_truthy(xar_static_bool_p(expr, env))) {
    return true;
  } else if (al_is_sym(expr)) {
    return ((!al_is_null(stbl)) &&
      al_truthy([&]() -> AlVal {
        const auto bm = al_get(stbl, "__kt_lbools");
        return ((!al_is_null(bm)) && al_has(bm, xar_kt_env_lookup(al_str(expr), env, stbl)));
      }()));
  } else if (al_is_pair(expr) && al_is_sym(al_head(expr))) {
    const auto hn = al_str(al_head(expr));
    const auto args = al_tail(expr);
    if (al_equal(hn, "__xar_t15_call") && al_is_pair(args)) {
      const auto rt = al_nth(int64_t{5}, al_head(args));
      return (al_is_sym(rt) && al_truthy(xar_str_eq2(al_string_downcase(al_str(rt)), "bool", "boolean")));
    } else if (al_truthy(xar_str_eq2(hn, "has", "map-has")) && (xar_proper_list_len(args) == int64_t{2})) {
      return true;
    } else if (al_equal(hn, "progn") || al_equal(hn, "with-arena")) {
      return (al_is_pair(args) && xar_kt_bool_expr_p(xar_list_last(args), env, stbl));
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      return xar_kt_bool_expr_p(xar_list_last(al_tail(args)), env, stbl);
    } else if (al_truthy(xar_str_eq2(hn, "mv-let", "bind")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_pair(al_tail(al_tail(args)))) {
      return xar_kt_bool_expr_p(xar_list_last(al_tail(al_tail(args))), env, stbl);
    } else if (al_equal(hn, "if") && (xar_proper_list_len(args) >= int64_t{3})) {
      return (xar_kt_bool_expr_p(al_head(al_tail(args)), env, stbl) &&
        xar_kt_bool_expr_p(al_head(al_tail(al_tail(args))), env, stbl));
    } else if ((xar_proper_list_len(args) == int64_t{1}) &&
      (!(al_is_null(xar_kt_prescan_lookup("__kt_preds", hn, env, stbl))))) {
      return true;
    } else if (!(al_is_null(xar_kt_prescan_lookup("__kt_bfns", hn, env, stbl)))) {
      return true;
    } else {
      return false;
    }
  } else {
    return false;
  }
}

/// Check whether a rendered Kotlin type spelling represents a `String` (including refined or nullable strings).
[[nodiscard]] bool xar_kt_is_string_ty_p(std::string ty) {
  return (al_equal(ty, "String") ||
    ((al_len(ty) >= int64_t{7}) &&
      (al_string_eq_at(ty, int64_t{0}, "String ") || al_string_eq_at(ty, int64_t{0}, "String?"))));
}

/// Check whether a built-in Alien operation always returns a `String` in Kotlin.
// local
[[nodiscard]] bool xar_kt_str_builtin_p(std::string hn) {
  return (al_equal(hn, "cat") ||
    al_equal(hn, "string-append") ||
    al_equal(hn, "str-cat") ||
    al_equal(hn, "str") ||
    al_equal(hn, "sub") ||
    al_equal(hn, "substring") ||
    al_equal(hn, "slice") ||
    al_equal(hn, "string-downcase") ||
    al_equal(hn, "string-upcase") ||
    al_equal(hn, "int->str") ||
    al_equal(hn, "f64->str") ||
    al_equal(hn, "sym->str") ||
    al_equal(hn, "number-to-string") ||
    al_equal(hn, "string-join") ||
    al_equal(hn, "bytes-concat") ||
    al_equal(hn, "string-trim") ||
    al_equal(hn, "string-replace") ||
    al_equal(hn, "format-sexp") ||
    al_equal(hn, "char->str") ||
    al_equal(hn, "read-file") ||
    al_equal(hn, "read-line"));
}

/// Check whether an expression statically produces a Kotlin `String` (so `len` emits `.length` instead of `.size`).
[[nodiscard]] bool xar_kt_str_expr_p(auto expr, auto env, auto stbl) {
  if (al_is_str(expr)) {
    return true;
  } else if (al_is_sym(expr)) {
    return ((!al_is_null(stbl)) &&
      al_truthy([&]() -> AlVal {
        const auto sm = al_get(stbl, "__kt_lstrs");
        return ((!al_is_null(sm)) && al_has(sm, xar_kt_env_lookup(al_str(expr), env, stbl)));
      }()));
  } else if (al_is_pair(expr) && al_is_sym(al_head(expr))) {
    const auto hn = al_str(al_head(expr));
    const auto args = al_tail(expr);
    if (al_equal(hn, "__xar_t15_call") && al_is_pair(args)) {
      return al_truthy(xar_kt_alien_str_ty_p(al_nth(int64_t{5}, al_head(args))));
    } else if ((al_equal(hn, "get") ||
        al_equal(hn, "map-get") ||
        al_equal(hn, "get-or") ||
        al_equal(hn, "map-get-or")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      const auto fld = xar_t15_sk_record_field_for(al_head(args), al_head(al_tail(args)), env, stbl);
      return ((!al_is_null(fld)) && al_truthy(xar_kt_alien_str_ty_p(xar_t15_record_field_type(fld))));
    } else if (al_is_null(al_get(xar_env_rmap(env), hn)) && xar_kt_str_builtin_p(hn)) {
      return true;
    } else if (al_equal(hn, "quote") && al_is_pair(args)) {
      return (al_is_str(al_head(args)) || al_is_sym(al_head(args)));
    } else if (al_equal(hn, "progn") || al_equal(hn, "with-arena")) {
      return (al_is_pair(args) && xar_kt_str_expr_p(xar_list_last(args), env, stbl));
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      return xar_kt_str_expr_p(xar_list_last(al_tail(args)), env, stbl);
    } else if (al_truthy(xar_str_eq2(hn, "mv-let", "bind")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_pair(al_tail(al_tail(args)))) {
      return xar_kt_str_expr_p(xar_list_last(al_tail(al_tail(args))), env, stbl);
    } else if (al_equal(hn, "if") && (xar_proper_list_len(args) >= int64_t{3})) {
      return (xar_kt_str_expr_p(al_head(al_tail(args)), env, stbl) &&
        xar_kt_str_expr_p(al_head(al_tail(al_tail(args))), env, stbl));
    } else if ((xar_proper_list_len(args) == int64_t{1}) &&
      (!(al_is_null(xar_kt_prescan_lookup("__kt_saccs", hn, env, stbl))))) {
      return true;
    } else if (!(al_is_null(xar_kt_prescan_lookup("__kt_sfns", hn, env, stbl)))) {
      return true;
    } else {
      return false;
    }
  } else {
    return false;
  }
}

/// Render an expression in Kotlin boolean context using native `!`, `&&`, `||`, and `!= null` only for non-booleans.
[[nodiscard]] std::string xar_kt_render_cond(auto expr, auto env, auto stbl) {
  const auto hn = al_if((al_is_pair(expr) && al_is_sym(al_head(expr))), [&]() { return al_str(al_head(expr)); }, [&]() { return ""; });
  const auto local = (!(al_is_null(al_get(xar_env_rmap(env), hn))));
  const auto args = al_if(al_is_pair(expr), [&]() { return al_tail(expr); }, [&]() { return nullptr; });
  const auto n = xar_proper_list_len(args);
  if (al_truthy(xar_t18_predicate_p(expr))) {
    return xar_t18_expr(expr, env, stbl, "kotlin");
  } else if ((!al_truthy(local)) && al_equal(hn, "not") && (n == int64_t{1})) {
    const auto inner = al_head(args);
    if (al_is_pair(inner) &&
      al_is_sym(al_head(inner)) &&
      al_equal(al_str(al_head(inner)), "null") &&
      (xar_proper_list_len(al_tail(inner)) == int64_t{1}) &&
      al_is_null(al_get(xar_env_rmap(env), "null"))) {
      return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(al_head(al_tail(inner)), env, stbl)), " != null");
    } else {
      return al_cat("!", xar_kt_wrap_recv(xar_kt_render_cond(inner, env, stbl)));
    }
  } else if ((!al_truthy(local)) && al_truthy(xar_str_eq2(hn, "and", "or")) && (n >= int64_t{2})) {
    return xar_fmt_bin_chain(
      xar_kt_render_cond_list(args, env, stbl, nullptr),
      (al_equal(hn, "and") ? "&&" : "||"),
      "    ",
      int64_t{96}
    );
  } else {
    const auto s = xar_kt_render_expr(expr, env, stbl);
    if (xar_kt_bool_expr_p(expr, env, stbl)) {
      return s;
    } else {
      return al_cat(xar_kt_wrap_recv(s), " != null");
    }
  }
}

/// Map Alien arithmetic, bitwise, and comparison primitives to Kotlin infix operator tokens.
// local
[[nodiscard]] AlVal xar_kt_infix_op(std::string hn) {
  if (al_equal(hn, "+") || al_equal(hn, "fx+") || al_equal(hn, "f64+")) {
    return "+";
  } else if (al_equal(hn, "-") || al_equal(hn, "fx-") || al_equal(hn, "f64-")) {
    return "-";
  } else if (al_equal(hn, "*") || al_equal(hn, "fx*") || al_equal(hn, "f64*")) {
    return "*";
  } else if (al_equal(hn, "/") || al_equal(hn, "fx/") || al_equal(hn, "f64/")) {
    return "/";
  } else if (al_equal(hn, "mod") || al_equal(hn, "fxmod")) {
    return "%";
  } else if (al_equal(hn, "fxand")) {
    return "and";
  } else if (al_equal(hn, "fxor")) {
    return "or";
  } else if (al_equal(hn, "fxxor")) {
    return "xor";
  } else if (al_equal(hn, "fxshl")) {
    return "shl";
  } else if (al_equal(hn, "fxshr")) {
    return "shr";
  } else if (al_equal(hn, "<") || al_equal(hn, "fx<") || al_equal(hn, "f64<")) {
    return "<";
  } else if (al_equal(hn, "<=") || al_equal(hn, "fx<=") || al_equal(hn, "f64<=")) {
    return "<=";
  } else if (al_equal(hn, ">") || al_equal(hn, "fx>") || al_equal(hn, "f64>")) {
    return ">";
  } else if (al_equal(hn, ">=") || al_equal(hn, "fx>=") || al_equal(hn, "f64>=")) {
    return ">=";
  } else if (al_equal(hn, "=") ||
    al_equal(hn, "fx=") ||
    al_equal(hn, "f64=") ||
    al_equal(hn, "eq") ||
    al_equal(hn, "equal")) {
    return "==";
  } else {
    return nullptr;
  }
}

/// Check whether a Kotlin infix operator is a comparison requiring chained `&&` for 3+ operands.
// local
[[nodiscard]] bool xar_kt_cmp_op_p(std::string op) {
  return (al_equal(op, "<") ||
    al_equal(op, "<=") ||
    al_equal(op, ">") ||
    al_equal(op, ">=") ||
    al_equal(op, "=="));
}

/// Expand variadic comparisons into pairwise Kotlin `&&` conjunctions.
// local
[[nodiscard]] std::string xar_kt_render_cmp_chain(std::string op, auto vals, auto acc) {
  if (al_is_null(vals) || al_is_null(al_tail(vals))) {
    return al_string_join(al_reverse(acc), " && ");
  } else {
    return xar_kt_render_cmp_chain(
      op,
      al_tail(vals),
      al_cons(al_cat(al_head(vals), " ", op, " ", al_head(al_tail(vals))), acc)
    );
  }
}

/// Render an infix operand in Kotlin, parenthesizing nested binary or inline conditional subexpressions.
// local
[[nodiscard]] std::string xar_kt_render_infix_arg(auto arg, auto env, auto stbl) {
  const auto s = xar_kt_render_expr(arg, env, stbl);
  if (al_is_pair(arg) &&
    al_is_sym(al_head(arg)) &&
    (!((al_len(s) >= int64_t{5}) && al_string_eq_at(s, int64_t{0}, "run {"))) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_str(al_head(arg));
      return al_or(
        (!al_is_null(xar_kt_infix_op(h))),
        [&]() -> AlVal {
          return al_or(
            xar_str_eq2(h, "and", "or"),
            [&]() -> AlVal {
              return (al_equal(h, "if") || al_equal(h, "null"));
            }
          );
        }
      );
    }())) {
    return al_cat("(", s, ")");
  } else {
    return s;
  }
}

/// Render a list of infix operands in Kotlin with precedence-safe parenthesization.
// local
[[nodiscard]] AlVal xar_kt_render_infix_args(auto xs, auto env, auto stbl, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xar_kt_render_infix_args(
      al_tail(xs),
      env,
      stbl,
      al_cons(xar_kt_render_infix_arg(al_head(xs), env, stbl), acc)
    );
  }
}

/// Render an Alien infix call in Kotlin, handling 0-ary identities, unary negation, and comparison chains.
// local
[[nodiscard]] std::string xar_kt_render_infix(std::string hn, auto args, auto env, auto stbl) {
  const auto op = xar_kt_infix_op(hn);
  const auto n = xar_proper_list_len(args);
  if (n == int64_t{0}) {
    if (al_equal(hn, "+") || al_equal(hn, "fx+") || al_equal(hn, "f64+")) {
      return "0L";
    } else if (al_equal(hn, "*") || al_equal(hn, "fx*") || al_equal(hn, "f64*")) {
      return "1L";
    } else {
      return al_cat(xar_kt_sanitize_ident(hn, xar_env_kw(env)), "()");
    }
  } else if (n == int64_t{1}) {
    const auto a0 = xar_kt_render_expr(al_head(args), env, stbl);
    if (al_equal(hn, "-") || al_equal(hn, "fx-") || al_equal(hn, "f64-")) {
      return al_cat("-", xar_kt_wrap_recv(a0));
    } else if (al_equal(hn, "+") ||
      al_equal(hn, "fx+") ||
      al_equal(hn, "f64+") ||
      al_equal(hn, "*") ||
      al_equal(hn, "fx*") ||
      al_equal(hn, "f64*")) {
      return a0;
    } else {
      return al_cat(xar_kt_sanitize_ident(hn, xar_env_kw(env)), "(", a0, ")");
    }
  } else if (xar_kt_cmp_op_p(op) && (n >= int64_t{3})) {
    return xar_kt_render_cmp_chain(op, xar_kt_render_infix_args(args, env, stbl, nullptr), nullptr);
  } else {
    const auto vals = xar_kt_render_infix_args(args, env, stbl, nullptr);
    return al_string_join(vals, al_cat(" ", op, " "));
  }
}

/// Pair alternating key/value expressions into Kotlin `k to v` map entries.
// local
[[nodiscard]] AlVal xar_kt_map_pairs(auto vals, auto acc) {
  if (al_is_null(vals)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(vals);
    const auto v = al_list_head_or(al_tail(vals), "null");
    const auto rem = al_if(al_is_pair(al_tail(vals)), [&]() { return al_tail(al_tail(vals)); }, [&]() { return nullptr; });
    return xar_kt_map_pairs(rem, al_cons(al_cat(k, " to ", v), acc));
  }
}

/// Render `(map k1 v1 ...)` as Kotlin `emptyMap()` or `mapOf(k1 to v1, ...)`.
// local
[[nodiscard]] std::string xar_kt_render_map_expr(auto args, auto env, auto stbl) {
  if (al_is_null(args)) {
    return "emptyMap()";
  } else {
    return xar_fmt_delim(
      "mapOf(",
      ")",
      xar_kt_map_pairs(xar_kt_render_expr_list(args, env, stbl, nullptr), nullptr),
      "    ",
      nullptr,
      int64_t{96}
    );
  }
}

/// Look up a prescanned Kotlin helper table entry using both module-resolved and bare lowercase keys.
[[nodiscard]] AlVal xar_kt_prescan_lookup(std::string tbl, std::string hn, auto env, auto stbl) {
  if (al_is_null(stbl)) {
    return nullptr;
  } else {
    const auto m = al_get(stbl, tbl);
    if (al_is_null(m)) {
      return nullptr;
    } else {
      const auto [tmod, mem] = xar_resolve_mod_sym(hn, nullptr, env, stbl);
      const auto k1 = al_if(al_is_null(tmod), [&]() { return al_string_downcase(hn); }, [&]() { return al_cat(tmod, "/", al_string_downcase(mem)); });
      const auto h1 = al_get(m, k1);
      if (!al_is_null(h1)) {
        return h1;
      } else {
        const auto cm = xar_env_curmod(env);
        const auto h2 = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_get(m, al_cat(cm, "/", al_string_downcase(hn))); });
        if (!al_is_null(h2)) {
          return h2;
        } else {
          return al_get(m, al_string_downcase(hn));
        }
      }
    }
  }
}

/// Qualify a prescanned Kotlin type name with its `object` namespace when referenced from outside that module.
[[nodiscard]] std::string xar_kt_qual_type(AlVal owner_mod, std::string tname, auto env, auto kw) {
  const auto cm = xar_env_curmod(env);
  if (al_is_null(owner_mod) || ((!al_is_null(cm)) && al_equal(cm, owner_mod))) {
    return tname;
  } else {
    return al_cat(xar_kt_mod_ns(owner_mod, kw), ".", tname);
  }
}

/// Try rendering a prescanned struct constructor, property accessor, `.copy(...)` updater, predicate, or ADT constructor in Kotlin.
// local
[[nodiscard]] AlVal xar_kt_try_struct_or_adt_call(std::string hn, auto args, int64_t n, auto env, auto stbl) {
  const auto kw = xar_env_kw(env);
  const auto ctor = xar_kt_prescan_lookup("__kt_ctors", hn, env, stbl);
  const auto acc = al_if((al_is_null(ctor) && (n == int64_t{1})), [&]() { return xar_kt_prescan_lookup("__kt_accs", hn, env, stbl); }, [&]() { return nullptr; });
  const auto upd = al_if((al_is_null(ctor) && al_is_null(acc) && (n == int64_t{2})), [&]() { return xar_kt_prescan_lookup("__kt_upds", hn, env, stbl); }, [&]() { return nullptr; });
  const auto pred = al_if((al_is_null(ctor) && al_is_null(acc) && al_is_null(upd) && (n == int64_t{1})), [&]() { return xar_kt_prescan_lookup("__kt_preds", hn, env, stbl); }, [&]() { return nullptr; });
  const auto vinfo = al_if((al_is_null(ctor) && al_is_null(acc) && al_is_null(upd) && al_is_null(pred)), [&]() { return xar_kt_prescan_lookup("__kt_adts", hn, env, stbl); }, [&]() { return nullptr; });
  if (!al_is_null(ctor)) {
    const auto sname = xar_kt_qual_type(al_at_c<0>(ctor), al_at_c<1>(ctor), env, kw);
    const auto vals = xar_kt_render_expr_list(args, env, stbl, nullptr);
    return al_cat(sname, "(", al_string_join(vals, ", "), ")");
  } else if (!al_is_null(acc)) {
    return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), ".", acc);
  } else if (!al_is_null(upd)) {
    return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), ".copy(", upd, " = ", xar_kt_render_expr(al_head(al_tail(args)), env, stbl), ")");
  } else if (!al_is_null(pred)) {
    return al_cat("(", xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), " is ", xar_kt_qual_type(al_at_c<0>(pred), al_at_c<1>(pred), env, kw), ")");
  } else if (!al_is_null(vinfo)) {
    const auto owner = xar_kt_qual_type(al_at_c<0>(vinfo), al_at_c<1>(vinfo), env, kw);
    const auto vcls = al_at_c<2>(vinfo);
    const auto is_obj = al_at_c<4>(vinfo);
    const auto vals = xar_kt_render_expr_list(args, env, stbl, nullptr);
    if (al_is_null(vals) && al_truthy(is_obj)) {
      return al_cat(owner, ".", vcls);
    } else {
      return al_cat(owner, ".", vcls, "(", al_string_join(vals, ", "), ")");
    }
  } else {
    return nullptr;
  }
}

/// Wrap a statement-oriented Alien form in a Kotlin `run { ... }` expression block.
[[nodiscard]] std::string xar_kt_render_iife(auto expr, auto env, auto stbl) {
  const auto bstr = xar_kt_render_stmts(al_list(expr), "expr", int64_t{1}, env, stbl, nullptr);
  return al_cat("run {\n", bstr, "}");
}

/// Format Kotlin lambda parameters (`x: Long, y: String` or bare `x, y` when untyped).
// local
[[nodiscard]] std::string xar_kt_fmt_lambda_params(auto pnames, auto ptypes, auto acc) {
  if (al_is_null(pnames)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto nm = al_head(pnames);
    const auto ty = al_head(ptypes);
    const auto entry = al_if(al_equal(ty, "Any?"), [&]() { return nm; }, [&]() { return al_cat(nm, ": ", ty); });
    return xar_kt_fmt_lambda_params(al_tail(pnames), al_tail(ptypes), al_cons(entry, acc));
  }
}

/// Render a Kotlin lambda expression `{ x -> ... }`, keeping simple 1-expression lambdas inline.
// local
[[nodiscard]] std::string xar_kt_render_lambda_expr(auto params, auto rest, auto env, auto stbl) {
  const auto [_has_ret, _raw_ret, body] = xar_split_defun_body(rest);
  const auto [pnames, ptypes, _hr, _preqs, _uniqs, env2] = xar_kt_bind_params(params, nullptr, env, stbl);
  const auto stbl2 = xar_kt_record_param_types(pnames, ptypes, stbl);
  const auto pstr = xar_kt_fmt_lambda_params(pnames, ptypes, nullptr);
  const auto hdr = al_if(al_is_null(pnames), [&]() { return ""; }, [&]() { return al_cat(pstr, " ->"); });
  const auto b1 = al_if(al_is_null(body), [&]() { return al_list(nullptr); }, [&]() { return body; });
  if (al_is_null(al_tail(b1)) && (!al_truthy(xar_go_compound_form_p(al_head(b1))))) {
    const auto es = xar_kt_render_expr(al_head(b1), env2, stbl2);
    if ((al_string_find(es, "\n", int64_t{0}) < int64_t{0}) &&
      (al_fx_add(al_len(hdr), al_len(es)) <= int64_t{84})) {
      if (al_len(hdr) == int64_t{0}) {
        return al_cat("{ ", es, " }");
      } else {
        return al_cat("{ ", hdr, " ", es, " }");
      }
    } else {
      return al_cat("{", al_if((al_len(hdr) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(" ", hdr); }), "\n", xar_kt_render_stmts(b1, "expr", int64_t{1}, env2, stbl2, nullptr), "}");
    }
  } else {
    return al_cat("{", al_if((al_len(hdr) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(" ", hdr); }), "\n", xar_kt_render_stmts(b1, "expr", int64_t{1}, env2, stbl2, nullptr), "}");
  }
}

/// Render a Kotlin multi-value constructor (`Pair`, `Triple`, or `listOf`).
[[nodiscard]] std::string xar_kt_render_values_expr(auto vals) {
  const auto n = xar_proper_list_len(vals);
  if (n == int64_t{0}) {
    return "Unit";
  } else if (n == int64_t{1}) {
    return al_head(vals);
  } else if (n == int64_t{2}) {
    return al_cat("Pair(", al_head(vals), ", ", al_head(al_tail(vals)), ")");
  } else if (n == int64_t{3}) {
    return al_cat("Triple(", al_head(vals), ", ", al_head(al_tail(vals)), ", ", al_nth(int64_t{2}, vals), ")");
  } else {
    return xar_fmt_delim_packed("listOf(", ")", vals, "    ", nullptr, int64_t{96});
  }
}

/// Render a Kotlin array/list index expression as `Int` (`0` for literals, `idx.toInt()` for expressions).
// local
[[nodiscard]] std::string xar_kt_render_idx_expr(auto e, auto env, auto stbl) {
  if (al_is_int(e) && (e >= int64_t{-2147483648}) && (e <= int64_t{2147483647})) {
    return al_str(e);
  } else {
    return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(e, env, stbl)), ".toInt()");
  }
}

/// Render a typed-vector or generic `vec-make` call as an idiomatic Kotlin array/list constructor.
// local
[[nodiscard]] std::string xar_kt_render_vec_make(std::string hn, auto cnt, auto fill, auto env, auto stbl) {
  const auto nstr = xar_kt_render_idx_expr(cnt, env, stbl);
  if (al_equal(hn, "i64-vec-make")) {
    return al_cat("LongArray(", nstr, ") { ", xar_kt_render_expr(fill, env, stbl), " }");
  } else if (al_equal(hn, "f64-vec-make")) {
    return al_cat("DoubleArray(", nstr, ") { ", xar_kt_render_expr(fill, env, stbl), " }");
  } else if (al_equal(hn, "i32-vec-make")) {
    return al_cat("IntArray(", nstr, ") { ", xar_kt_render_idx_expr(fill, env, stbl), " }");
  } else if (al_equal(hn, "f32-vec-make")) {
    return al_cat("FloatArray(", nstr, ") { ", xar_kt_wrap_recv(xar_kt_render_expr(fill, env, stbl)), ".toFloat() }");
  } else if (al_equal(hn, "u8-vec-make")) {
    return al_cat("ByteArray(", nstr, ") { ", xar_kt_wrap_recv(xar_kt_render_expr(fill, env, stbl)), ".toByte() }");
  } else {
    return al_cat("List(", nstr, ") { ", xar_kt_render_expr(fill, env, stbl), " }");
  }
}

/// Render a quasiquoted list into a Kotlin `listOf(...)` or `Pair` chain while threading quasiquote depth.
// local
[[nodiscard]] std::string xar_kt_render_qq_list(auto xs, auto env, auto stbl, int64_t depth, auto acc) {
  if (al_is_null(xs)) {
    if (al_is_null(acc)) {
      return "emptyList()";
    } else {
      return xar_fmt_delim_packed("listOf(", ")", al_reverse(acc), "    ", nullptr, int64_t{96});
    }
  } else if (al_is_pair(xs)) {
    return xar_kt_render_qq_list(
      al_tail(xs),
      env,
      stbl,
      depth,
      al_cons(xar_kt_render_qq(al_head(xs), env, stbl, depth), acc)
    );
  } else {
    return xar_kt_fold_cons(acc, xar_kt_render_qq(xs, env, stbl, depth));
  }
}

/// Render a quasiquoted template into Kotlin data expressions, evaluating `,x` / `,@x` only at depth 1.
[[nodiscard]] std::string xar_kt_render_qq(auto q, auto env, auto stbl, int64_t depth) {
  if (al_is_null(q)) {
    return "null";
  } else if (al_eq(q, true)) {
    return "true";
  } else if (al_is_int(q)) {
    return xar_kt_int_lit(q);
  } else if (al_is_f64(q)) {
    return xar_kt_f64_lit(q);
  } else if (al_is_str(q)) {
    return xar_kt_escape_str(al_narrow<std::string>(q));
  } else if (al_is_sym(q)) {
    return xar_kt_escape_str(al_str(q));
  } else if (al_is_vec(q)) {
    return xar_kt_render_qq_list(xar_vec_to_list(q), env, stbl, depth, nullptr);
  } else if (al_is_pair(q)) {
    if (al_is_sym(al_head(q)) && al_eq(al_head(q), al_sym("unquote")) && al_is_pair(al_tail(q))) {
      if (depth == int64_t{1}) {
        return xar_kt_render_expr(al_head(al_tail(q)), env, stbl);
      } else {
        return al_cat("listOf(\"unquote\", ", xar_kt_render_qq(al_head(al_tail(q)), env, stbl, al_fx_sub(depth, int64_t{1})), ")");
      }
    } else if (al_is_sym(al_head(q)) &&
      al_eq(al_head(q), al_sym("unquote-splicing")) &&
      al_is_pair(al_tail(q))) {
      if (depth == int64_t{1}) {
        return al_cat("alUnquoteSplice(", xar_kt_render_expr(al_head(al_tail(q)), env, stbl), ")");
      } else {
        return al_cat("listOf(\"unquote-splicing\", ", xar_kt_render_qq(al_head(al_tail(q)), env, stbl, al_fx_sub(depth, int64_t{1})), ")");
      }
    } else if (al_is_sym(al_head(q)) && al_eq(al_head(q), al_sym("quasiquote")) && al_is_pair(al_tail(q))) {
      return al_cat("listOf(\"quasiquote\", ", xar_kt_render_qq(al_head(al_tail(q)), env, stbl, al_fx_add(depth, int64_t{1})), ")");
    } else if (al_is_sym(al_head(q)) && al_eq(al_head(q), al_sym("__xa_vec_lit"))) {
      return xar_kt_render_qq_list(al_tail(q), env, stbl, depth, nullptr);
    } else {
      return xar_kt_render_qq_list(q, env, stbl, depth, nullptr);
    }
  } else {
    return xar_kt_escape_str(al_format_sexp(q));
  }
}

/// Render Kotlin collection, string, and conversion builtin expressions, returning nil if unhandled.
// local
[[nodiscard]] AlVal xar_kt_render_std_builtin(std::string hn, auto args, int64_t n, auto env, auto stbl) {
  if (al_truthy(xar_str_eq2(hn, "and", "or"))) {
    if (!al_is_pair(args)) {
      if (al_equal(hn, "and")) {
        return "true";
      } else {
        return "false";
      }
    } else if ((n == int64_t{1}) || (!al_is_pair(al_tail(args)))) {
      return xar_kt_render_expr(al_head(args), env, stbl);
    } else {
      return xar_fmt_bin_chain(
        xar_kt_render_cond_list(args, env, stbl, nullptr),
        (al_equal(hn, "and") ? "&&" : "||"),
        "    ",
        int64_t{96}
      );
    }
  } else if (al_equal(hn, "not") && (n == int64_t{1})) {
    return xar_kt_render_cond(al_cons(al_sym("not"), args), env, stbl);
  } else if (al_equal(hn, "null") && (n == int64_t{1})) {
    return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), " == null");
  } else if (al_equal(hn, "string-append") || al_equal(hn, "cat") || al_equal(hn, "str-cat")) {
    if (!al_is_pair(args)) {
      return "\"\"";
    } else if (!al_is_pair(al_tail(args))) {
      return xar_kt_render_expr(al_head(args), env, stbl);
    } else {
      return al_string_join(xar_kt_render_infix_args(args, env, stbl, nullptr), " + ");
    }
  } else if ((al_equal(hn, "str") || al_equal(hn, "int->str") || al_equal(hn, "number-to-string")) &&
    (n == int64_t{1})) {
    return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), ".toString()");
  } else if (al_equal(hn, "string-to-number") && (n == int64_t{1})) {
    return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), ".toLong()");
  } else if (al_equal(hn, "int") && (n == int64_t{1})) {
    return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), ".toLong()");
  } else if (al_equal(hn, "f64") && (n == int64_t{1})) {
    return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), ".toDouble()");
  } else if (al_equal(hn, "f64-floor") && (n == int64_t{1})) {
    return al_cat("kotlin.math.floor(", xar_kt_render_expr(al_head(args), env, stbl), ")");
  } else if (al_equal(hn, "f64-ceil") && (n == int64_t{1})) {
    return al_cat("kotlin.math.ceil(", xar_kt_render_expr(al_head(args), env, stbl), ")");
  } else if (al_equal(hn, "f64-trunc") && (n == int64_t{1})) {
    return al_cat("kotlin.math.truncate(", xar_kt_render_expr(al_head(args), env, stbl), ")");
  } else if (al_equal(hn, "cons") && (n == int64_t{2})) {
    return al_cat("Pair(", xar_kt_render_expr(al_head(args), env, stbl), ", ", xar_kt_render_expr(al_head(al_tail(args)), env, stbl), ")");
  } else if (al_equal(hn, "car") && (n == int64_t{1})) {
    return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), ".first");
  } else if (al_equal(hn, "cdr") && (n == int64_t{1})) {
    return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), ".second");
  } else if ((al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "__xa_vec_lit")) &&
    (n == int64_t{0})) {
    return "emptyList()";
  } else if (al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "__xa_vec_lit")) {
    return xar_fmt_delim_packed(
      "listOf(",
      ")",
      xar_kt_render_expr_list(args, env, stbl, nullptr),
      "    ",
      nullptr,
      int64_t{96}
    );
  } else if (al_equal(hn, "make-map") && (n == int64_t{0})) {
    return "emptyMap()";
  } else if (al_equal(hn, "map")) {
    return xar_kt_render_map_expr(args, env, stbl);
  } else if ((al_equal(hn, "vec-make") ||
      al_equal(hn, "i64-vec-make") ||
      al_equal(hn, "f64-vec-make") ||
      al_equal(hn, "i32-vec-make") ||
      al_equal(hn, "f32-vec-make") ||
      al_equal(hn, "u8-vec-make")) &&
    (n == int64_t{2})) {
    return xar_kt_render_vec_make(hn, al_head(args), al_head(al_tail(args)), env, stbl);
  } else if ((al_equal(hn, "vec-ref") ||
      al_equal(hn, "at") ||
      al_equal(hn, "i64-vec-ref") ||
      al_equal(hn, "f64-vec-ref") ||
      al_equal(hn, "i32-vec-ref") ||
      al_equal(hn, "f32-vec-ref") ||
      al_equal(hn, "u8-vec-ref")) &&
    (n == int64_t{2})) {
    return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), "[", xar_kt_render_idx_expr(al_head(al_tail(args)), env, stbl), "]");
  } else if ((al_equal(hn, "map-get") || al_equal(hn, "get")) && (n == int64_t{2})) {
    return al_or(
      xar_t15_kt_record_get(al_head(args), al_head(al_tail(args)), env, stbl),
      [&]() -> AlVal {
        return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), "[", xar_kt_render_expr(al_head(al_tail(args)), env, stbl), "]");
      }
    );
  } else if ((al_equal(hn, "map-get-or") || al_equal(hn, "get-or")) && (n == int64_t{3})) {
    return al_or(
      xar_t15_kt_record_get_or(
        al_head(args),
        al_head(al_tail(args)),
        al_head(al_tail(al_tail(args))),
        env,
        stbl
      ),
      [&]() -> AlVal {
        return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), ".getOrDefault(", xar_kt_render_expr(al_head(al_tail(args)), env, stbl), ", ", xar_kt_render_expr(al_head(al_tail(al_tail(args))), env, stbl), ")");
      }
    );
  } else if (al_truthy(xar_str_eq2(hn, "has", "map-has")) && (n == int64_t{2})) {
    return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), ".containsKey(", xar_kt_render_expr(al_head(al_tail(args)), env, stbl), ")");
  } else if (al_truthy(xar_str_eq2(hn, "put", "map-put")) && (n == int64_t{3})) {
    return al_cat("(", xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), " + (", xar_kt_render_expr(al_head(al_tail(args)), env, stbl), " to ", xar_kt_render_expr(al_head(al_tail(al_tail(args))), env, stbl), "))");
  } else if (al_truthy(xar_str_eq2(hn, "del", "map-del")) && (n == int64_t{2})) {
    return al_cat("(", xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), " - ", xar_kt_render_expr(al_head(al_tail(args)), env, stbl), ")");
  } else if (al_equal(hn, "map-fold") && (n == int64_t{3})) {
    const auto [fn_nm, e1] = xar_kt_env_alloc(al_sym("mf_fn"), env);
    const auto [init_nm, e2] = xar_kt_env_alloc(al_sym("mf_init"), e1);
    const auto [map_nm, e3] = xar_kt_env_alloc(al_sym("mf_map"), e2);
    const auto [acc_nm, e4] = xar_kt_env_alloc(al_sym("mf_acc"), e3);
    const auto [kv_nm, _e5] = xar_kt_env_alloc(al_sym("mf_kv"), e4);
    return al_cat("run { val ", fn_nm, " = ", xar_kt_render_expr(al_head(args), env, stbl), "; val ", init_nm, " = ", xar_kt_render_expr(al_head(al_tail(args)), env, stbl), "; val ", map_nm, " = ", xar_kt_render_expr(al_head(al_tail(al_tail(args))), env, stbl), "; ", map_nm, ".entries.fold(", init_nm, ") { ", acc_nm, ", ", kv_nm, " -> ", fn_nm, "(", acc_nm, ", ", kv_nm, ".key, ", kv_nm, ".value) } }");
  } else if (al_equal(hn, "string-length") && (n == int64_t{1})) {
    return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), ".length");
  } else if (al_equal(hn, "len") && (n == int64_t{1})) {
    const auto a0 = al_head(args);
    return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(a0, env, stbl)), (xar_kt_str_expr_p(a0, env, stbl) ? ".length" : ".size"));
  } else if ((al_equal(hn, "vec-len") ||
      al_equal(hn, "map-len") ||
      al_equal(hn, "length") ||
      al_equal(hn, "i64-vec-len") ||
      al_equal(hn, "f64-vec-len") ||
      al_equal(hn, "i32-vec-len") ||
      al_equal(hn, "f32-vec-len") ||
      al_equal(hn, "u8-vec-len")) &&
    (n == int64_t{1})) {
    return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), ".size");
  } else if (al_equal(hn, "print") && (n == int64_t{1})) {
    return al_cat("println(", xar_kt_render_expr(al_head(args), env, stbl), ")");
  } else if (al_equal(hn, "print") && (n > int64_t{1})) {
    return al_cat("println(listOf(", al_string_join(xar_kt_render_expr_list(args, env, stbl, nullptr), ", "), ").joinToString(\" \"))");
  } else {
    return nullptr;
  }
}

/// Dispatch symbol-headed call expressions to Kotlin special forms, builtins, struct/ADT ops, or user calls.
// local
[[nodiscard]] std::string xar_kt_render_builtin_expr(auto expr, auto env, auto stbl) {
  const auto hd = al_head(expr);
  const auto args = al_tail(expr);
  const auto hn = al_str(hd);
  const auto n = xar_proper_list_len(args);
  if (al_equal(hn, "__xar_t15_call")) {
    return xar_t15_kt_render_call(args, env, stbl);
  } else if (al_equal(hn, "__xar_t15_generic")) {
    return xar_t15_kt_render_generic_call(args, env, stbl);
  } else if (al_equal(hn, "__xar_t18b_dyn_pack")) {
    return xar_t18b_kt_dyn_pack(args, env, stbl);
  } else if (al_equal(hn, "__xar_t18b_dyn_call")) {
    return xar_t18b_kt_dyn_call(args, env, stbl);
  } else if (al_equal(hn, "__xar_t21_vecop")) {
    return xar_t21_render_kotlin(args, env, stbl);
  } else if ((!al_truthy(xar_go_special_head_p(hn))) && (!(al_is_null(al_get(xar_env_rmap(env), hn))))) {
    return xar_fmt_delim_packed(
      al_cat(xar_kt_env_lookup(hn, env, stbl), "("),
      ")",
      xar_kt_render_expr_list(args, env, stbl, nullptr),
      "    ",
      nullptr,
      int64_t{96}
    );
  } else if (al_equal(hn, "quote")) {
    if (al_is_pair(args)) {
      return xar_kt_render_quote(al_head(args));
    } else {
      return "null";
    }
  } else if (al_equal(hn, "quasiquote")) {
    if (al_is_pair(args)) {
      return xar_kt_render_qq(al_head(args), env, stbl, int64_t{1});
    } else {
      return "null";
    }
  } else if (al_equal(hn, "unquote") && (n == int64_t{1})) {
    return xar_kt_render_expr(al_head(args), env, stbl);
  } else if (al_equal(hn, "unquote-splicing") && (n == int64_t{1})) {
    return al_cat("alUnquoteSplice(", xar_kt_render_expr(al_head(args), env, stbl), ")");
  } else if (al_equal(hn, "catch-return")) {
    return al_cat("alCatchReturn {\n", xar_kt_render_stmts(
      al_if(al_is_null(args), [&]() { return al_list(nullptr); }, [&]() { return args; }),
      "expr",
      int64_t{1},
      env,
      stbl,
      nullptr
    ), "}");
  } else if (al_equal(hn, "return-val")) {
    return al_cat("alReturnVal(", al_if(al_is_null(args), [&]() { return "null"; }, [&]() { return xar_kt_render_expr(al_head(args), env, stbl); }), ")");
  } else if (al_equal(hn, "->>")) {
    return xar_kt_render_expr(xar_desugar_thread(args, env), env, stbl);
  } else if (al_truthy(xar_kt_infix_op(hn))) {
    return xar_kt_render_infix(hn, args, env, stbl);
  } else if (al_equal(hn, "if") && (n >= int64_t{2})) {
    const auto c = xar_kt_strip_outer_parens(xar_kt_render_cond(al_head(args), env, stbl));
    const auto th = xar_kt_render_expr(al_head(al_tail(args)), env, stbl);
    const auto el = al_if((n >= int64_t{3}), [&]() { return xar_kt_render_expr(al_head(al_tail(al_tail(args))), env, stbl); }, [&]() { return "null"; });
    if (al_truthy(xar_str_contains_p(c, "\n")) ||
      al_truthy(xar_str_contains_p(th, "\n")) ||
      al_truthy(xar_str_contains_p(el, "\n"))) {
      return xar_kt_render_iife(expr, env, stbl);
    } else {
      return al_cat("if (", c, ") ", th, " else ", el);
    }
  } else if (al_equal(hn, "funcall") && (n >= int64_t{1})) {
    return al_cat(xar_kt_wrap_recv(xar_kt_render_expr(al_head(args), env, stbl)), "(", al_string_join(xar_kt_render_expr_list(al_tail(args), env, stbl, nullptr), ", "), ")");
  } else if (al_equal(hn, "values")) {
    return xar_kt_render_values_expr(xar_kt_render_expr_list(args, env, stbl, nullptr));
  } else if (al_equal(hn, "lambda")) {
    if (al_is_pair(args)) {
      return xar_kt_render_lambda_expr(al_head(args), al_tail(args), env, stbl);
    } else {
      return xar_kt_render_lambda_expr(nullptr, nullptr, env, stbl);
    }
  } else if (al_equal(hn, "error")) {
    const auto vals = xar_kt_render_expr_list(args, env, stbl, nullptr);
    return al_cat("error(", al_list_head_or(vals, "\"error\""), ")");
  } else if (al_equal(hn, "let") ||
    al_equal(hn, "par-let") ||
    al_equal(hn, "let*") ||
    al_equal(hn, "mv-let") ||
    al_equal(hn, "bind") ||
    al_equal(hn, "progn") ||
    al_equal(hn, "with-arena") ||
    al_equal(hn, "cond") ||
    al_equal(hn, "case") ||
    al_equal(hn, "match") ||
    al_equal(hn, "recv-match") ||
    al_equal(hn, "setq") ||
    al_equal(hn, "while")) {
    return xar_kt_render_iife(expr, env, stbl);
  } else {
    const auto std_ = xar_kt_render_std_builtin(hn, args, n, env, stbl);
    if (!al_is_null(std_)) {
      return std_;
    } else if (al_truthy(xar_t21a_call_p(hn, env, stbl))) {
      return xar_t21a_kt_call(hn, args, env, stbl);
    } else {
      const auto sa = xar_kt_try_struct_or_adt_call(hn, args, n, env, stbl);
      if (!al_is_null(sa)) {
        return sa;
      } else {
        return xar_fmt_delim_packed(
          al_cat(xar_kt_env_lookup(hn, env, stbl), "("),
          ")",
          xar_kt_render_expr_list(args, env, stbl, nullptr),
          "    ",
          nullptr,
          int64_t{96}
        );
      }
    }
  }
}

/// Render any Alien expression in value position to an idiomatic Kotlin expression string.
[[nodiscard]] std::string xar_kt_render_expr(auto expr, auto env, auto stbl) {
  if (al_truthy(xar_t18_marker_p(expr))) {
    return xar_t18_expr(expr, env, stbl, "kotlin");
  } else if (al_is_null(expr)) {
    return "null";
  } else if (al_eq(expr, true) && al_is_null(al_get(xar_env_rmap(env), "t"))) {
    return "true";
  } else if (al_is_int(expr)) {
    return xar_kt_int_lit(expr);
  } else if (al_is_f64(expr)) {
    return xar_kt_f64_lit(expr);
  } else if (al_is_str(expr)) {
    return xar_kt_escape_str(al_narrow<std::string>(expr));
  } else if (al_is_sym(expr)) {
    const auto raw = al_str(expr);
    if (al_is_null(al_get(xar_env_rmap(env), raw))) {
      const auto vinfo = xar_kt_prescan_lookup("__kt_adts", raw, env, stbl);
      if ((!al_is_null(vinfo)) && al_truthy(al_at_c<3>(vinfo))) {
        const auto owner = xar_kt_qual_type(al_at_c<0>(vinfo), al_at_c<1>(vinfo), env, xar_env_kw(env));
        const auto vcls = al_at_c<2>(vinfo);
        if (al_truthy(al_at_c<4>(vinfo))) {
          return al_cat(owner, ".", vcls);
        } else {
          return al_cat(owner, ".", vcls, "()");
        }
      } else {
        return xar_kt_env_lookup(raw, env, stbl);
      }
    } else {
      return xar_kt_env_lookup(raw, env, stbl);
    }
  } else if (al_is_vec(expr)) {
    const auto vals = xar_kt_render_expr_list(xar_vec_to_list(expr), env, stbl, nullptr);
    if (al_is_null(vals)) {
      return "emptyList()";
    } else {
      return xar_fmt_delim_packed("listOf(", ")", vals, "    ", nullptr, int64_t{96});
    }
  } else if (al_is_pair(expr)) {
    if (al_is_sym(al_head(expr))) {
      return xar_kt_render_builtin_expr(expr, env, stbl);
    } else {
      return xar_fmt_delim_packed(
        al_cat(xar_kt_wrap_recv(xar_kt_render_expr(al_head(expr), env, stbl)), "("),
        ")",
        xar_kt_render_expr_list(al_tail(expr), env, stbl, nullptr),
        "    ",
        nullptr,
        int64_t{96}
      );
    }
  } else {
    return "null";
  }
}

