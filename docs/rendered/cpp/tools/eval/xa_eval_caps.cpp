// [Alien pure view (cpp) | 54 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] bool xae_caps_unbound_var_p(auto xs, auto params, auto effset);
[[nodiscard]] bool xae_caps_params_mention_p(auto ps, std::string v);
[[nodiscard]] int64_t xae_caps_concrete(auto spec, auto effset);
[[nodiscard]] int64_t xae_caps_concrete_list(auto xs, auto effset, int64_t acc);
[[nodiscard]] AlVal xae_caps_eff_idxs(auto ps, auto effset, int64_t i, auto acc);
[[nodiscard]] bool xae_caps_mentions_p(auto stk, auto effset);
[[nodiscard]] int64_t xae_caps_resolve_idxs(auto idxs, auto args, int64_t i, auto genv, int64_t acc);
[[nodiscard]] int64_t xae_caps_val_ub(auto v, auto genv);
[[nodiscard]] int64_t xae_caps_bi_ub(std::string nm);
[[nodiscard]] int64_t xae_caps_lam_ub(auto desc, auto genv);
[[nodiscard]] AlVal xae_caps_param_names(auto ps, auto acc);
[[nodiscard]] AlVal xae_caps_push_forms(auto fs, auto locals, auto rem);
[[nodiscard]] int64_t xae_caps_scan(auto stk, auto clenv, auto genv, int64_t n, int64_t acc);
[[nodiscard]] int64_t xae_caps_scan_form(auto h, std::string s, auto e, auto locals, auto rem, auto clenv, auto genv, int64_t n, int64_t acc);
[[nodiscard]] int64_t xae_caps_val_ub_flat(auto g);
[[nodiscard]] int64_t xae_caps_callee_ub(auto f, auto locals, auto clenv, auto genv);
[[nodiscard]] AlVal xae_caps_push_clauses(auto cls, auto locals, auto rem);
[[nodiscard]] AlVal xae_caps_push_inits(auto bnds, auto locals, auto rem);
[[nodiscard]] AlVal xae_caps_push_letstar_inits(auto bnds, auto locals, auto rem);
[[nodiscard]] AlVal xae_bi_cap_name(std::string nm);
[[nodiscard]] AlVal xae_bi_cap_name_2(std::string nm);
[[nodiscard]] AlVal xae_t12c_missing_loop(auto ps, int64_t m);
[[nodiscard]] AlVal xae_t12c_step(std::string hn, auto e, auto sh, auto rem, auto cx, std::string fname, int64_t m, auto spec);
[[nodiscard]] AlVal xae_t12c_inits(auto bnds, auto acc);
[[nodiscard]] AlVal xae_t12c_push_letstar_inits(auto bnds, auto sh, auto rem);
[[nodiscard]] AlVal xae_t12c_chk_impl_defs(auto ds, std::string pfx, auto cx);

/// Every capability, outside any `!dyn` region: the context of top-level code, `--call`, actors and jit units.
[[nodiscard]] int64_t xae_caps_all() {
  return int64_t{767};
}

/// Bit marking a `!dyn` trust region, in which calls keep the `!dyn` function's capabilities.
[[nodiscard]] int64_t xae_caps_dyn_bit() {
  return int64_t{256};
}

/// Mask of one capability name without its `!` (`io`=1, `fs-ro`=2, `fs-rw`=4, `fs`=6, `net`=8, `exec`=16, `actors`=32,
/// `jit`=64, `try`=128, `dyn`=256, `ffi`=512 and the composites), or -1 for a name it does not know.
[[nodiscard]] int64_t xae_cap_name_mask(std::string c) {
  if (al_equal(c, "io")) {
    return int64_t{1};
  } else if (al_equal(c, "fs-ro")) {
    return int64_t{2};
  } else if (al_equal(c, "fs-rw")) {
    return int64_t{4};
  } else if (al_equal(c, "fs")) {
    return int64_t{6};
  } else if (al_equal(c, "net")) {
    return int64_t{8};
  } else if (al_equal(c, "exec")) {
    return int64_t{16};
  } else if (al_equal(c, "actors")) {
    return int64_t{32};
  } else if (al_equal(c, "jit")) {
    return int64_t{64};
  } else if (al_equal(c, "try")) {
    return int64_t{128};
  } else if (al_equal(c, "dyn")) {
    return int64_t{256};
  } else if (al_equal(c, "ffi")) {
    return int64_t{512};
  } else if (al_equal(c, "io+ffi")) {
    return int64_t{513};
  } else if (al_equal(c, "io+fs-ro")) {
    return int64_t{3};
  } else if (al_equal(c, "io+fs-rw")) {
    return int64_t{5};
  } else if (al_equal(c, "pure")) {
    return int64_t{0};
  } else {
    return int64_t{-1};
  }
}

/// Mask of one capability-clause symbol: a capability, or -1 for an effect variable, an unknown name or a non-symbol.
[[nodiscard]] int64_t xae_cap_sym_mask(auto x, auto effset) {
  if (!(al_is_sym(x) && (!al_is_null(x)) && al_truthy(xae_sym_bang_p(x)))) {
    return int64_t{-1};
  } else {
    const auto s = al_string_downcase(al_str(x));
    if (al_has(effset, s)) {
      return int64_t{-1};
    } else {
      return xae_cap_name_mask(al_sub(s, int64_t{1}, al_len(s)));
    }
  }
}

/// OR of the masks of a capability list, or -1 when any element is not a known capability.
[[nodiscard]] int64_t xae_cap_list_mask(auto xs, auto effset, int64_t acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (!al_is_pair(xs)) {
    return int64_t{-1};
  } else {
    const auto m = xae_cap_sym_mask(al_head(xs), effset);
    if (m < int64_t{0}) {
      return int64_t{-1};
    } else {
      return xae_cap_list_mask(al_tail(xs), effset, (acc | m));
    }
  }
}

/// True when some parameter of a parameter list carries a type annotation.
[[nodiscard]] bool xae_caps_typed_params_p(auto ps) {
  if (!al_is_pair(ps)) {
    return false;
  } else if (al_is_pair(al_head(ps)) && al_is_pair(al_tail(al_head(ps)))) {
    return true;
  } else {
    return xae_caps_typed_params_p(al_tail(ps));
  }
}

/// Capability mask of a capability clause (a `!cap` symbol or a list of them), or `typed`'s default when there is no
/// clause: 0 (pure) for typed code, -1 (keep the caller's context) for wholly untyped code. A clause naming an effect
/// variable or an unknown capability is -1.
[[nodiscard]] int64_t xae_caps_spec_mask(auto spec, auto effset, bool typed) {
  if (al_is_null(spec)) {
    if (typed) {
      return int64_t{0};
    } else {
      return int64_t{-1};
    }
  } else if (al_is_sym(spec)) {
    return xae_cap_sym_mask(spec, effset);
  } else {
    return xae_cap_list_mask(spec, effset, int64_t{0});
  }
}

/// Capability clause at the head of a definition tail (after any `-> RetType`), or nil.
[[nodiscard]] AlVal xae_caps_clause(auto after1) {
  if (al_is_pair(after1) &&
    al_is_pair(al_tail(after1)) &&
    (al_truthy(xae_sym_bang_p(al_head(after1))) ||
      (al_is_pair(al_head(after1)) && al_truthy(xae_sym_bang_p(al_head(al_head(after1))))))) {
    return al_head(after1);
  } else {
    return nullptr;
  }
}

/// Subset of header effect variables `effset` that actually appear in capability clause list `xs`.
[[nodiscard]] AlVal xae_caps_spec_effset(auto xs, auto effset, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else if (al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs)))) {
    const auto s = al_string_downcase(al_str(al_head(xs)));
    return xae_caps_spec_effset(
      al_tail(xs),
      effset,
      al_if(al_has(effset, s), [&]() { return al_put(acc, s, true); }, [&]() { return acc; })
    );
  } else {
    return xae_caps_spec_effset(al_tail(xs), effset, acc);
  }
}

/// Capability narrowing a `def` carries: its declared clause's mask, 0 (pure) for a typed or effect-polymorphic
/// definition without one, -1 (keep the caller's context) for a wholly untyped definition without one (gradual code,
/// which alien-eval runs without capability checks) or a clause naming an unknown capability. An effect-polymorphic
/// header yields `#(concrete-mask effect-param-indices)` restricted to the effect variables actually named in `spec`.
[[nodiscard]] AlVal xae_caps_of_def(auto after1, auto effset, auto eps, bool typed, auto params, auto wcons) {
  const auto spec = xae_caps_clause(after1);
  if (al_is_null(eps)) {
    return xae_caps_spec_mask(spec, AlMap{}, typed);
  } else if (al_is_null(spec)) {
    return int64_t{0};
  } else {
    const auto conc = xae_caps_concrete(spec, effset);
    const auto slist = al_if(al_is_pair(spec), [&]() { return spec; }, [&]() { return al_list(spec); });
    const auto seff = xae_caps_spec_effset(slist, effset, AlMap{});
    const auto idxs = xae_caps_eff_idxs(params, seff, int64_t{0}, nullptr);
    if (conc < int64_t{0}) {
      return int64_t{-1};
    } else if (xae_caps_unbound_var_p(slist, params, seff)) {
      return std::vector<AlVal>{conc, idxs, xae_t18b_caps_wspec(wcons, params, seff, nullptr)};
    } else if (al_is_null(idxs)) {
      return conc;
    } else {
      return std::vector<AlVal>{conc, idxs};
    }
  }
}

/// True when a clause names an effect variable no parameter annotation mentions: one a Wave-T18 `:where` constraint
/// determines from the instance's effects (`(def (f a !e :where (Store a !e)) ...)`). The call then narrows to the
/// clause's concrete capabilities plus the effects of the instances the constraints select for the arguments
/// (`xae-t18b-caps-wspec-ub`), never to the caller's whole context.
[[nodiscard]] bool xae_caps_unbound_var_p(auto xs, auto params, auto effset) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    al_has(effset, al_string_downcase(al_str(al_head(xs)))) &&
    (!(xae_caps_params_mention_p(params, al_string_downcase(al_str(al_head(xs))))))) {
    return true;
  } else {
    return xae_caps_unbound_var_p(al_tail(xs), params, effset);
  }
}

/// True when some parameter annotation mentions the effect variable named `v`.
[[nodiscard]] bool xae_caps_params_mention_p(auto ps, std::string v) {
  if (!al_is_pair(ps)) {
    return false;
  } else if (al_is_pair(al_head(ps)) &&
    al_is_pair(al_tail(al_head(ps))) &&
    xae_caps_mentions_p(al_list(al_head(al_tail(al_head(ps)))), al_put(AlMap{}, v, true))) {
    return true;
  } else {
    return xae_caps_params_mention_p(al_tail(ps), v);
  }
}

/// OR of the concrete capabilities of a clause, skipping its effect variables, or -1 for an unknown capability.
[[nodiscard]] int64_t xae_caps_concrete(auto spec, auto effset) {
  if (al_is_null(spec)) {
    return int64_t{0};
  } else if (al_is_sym(spec)) {
    if (al_has(effset, al_string_downcase(al_str(spec)))) {
      return int64_t{0};
    } else {
      return xae_cap_sym_mask(spec, effset);
    }
  } else {
    return xae_caps_concrete_list(spec, effset, int64_t{0});
  }
}

/// Worker of `xae-caps-concrete` over a clause list.
[[nodiscard]] int64_t xae_caps_concrete_list(auto xs, auto effset, int64_t acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (!al_is_pair(xs)) {
    return int64_t{-1};
  } else if (al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    al_has(effset, al_string_downcase(al_str(al_head(xs))))) {
    return xae_caps_concrete_list(al_tail(xs), effset, acc);
  } else {
    const auto m = xae_cap_sym_mask(al_head(xs), effset);
    if (m < int64_t{0}) {
      return int64_t{-1};
    } else {
      return xae_caps_concrete_list(al_tail(xs), effset, (acc | m));
    }
  }
}

/// Indices of the parameters whose annotation mentions one of the header's effect variables.
[[nodiscard]] AlVal xae_caps_eff_idxs(auto ps, auto effset, int64_t i, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(ps)) &&
    al_is_pair(al_tail(al_head(ps))) &&
    xae_caps_mentions_p(al_list(al_head(al_tail(al_head(ps)))), effset)) {
    return xae_caps_eff_idxs(al_tail(ps), effset, al_fx_add(i, int64_t{1}), al_cons(i, acc));
  } else {
    return xae_caps_eff_idxs(al_tail(ps), effset, al_fx_add(i, int64_t{1}), acc);
  }
}

/// True when a type expression mentions a name of `effset`.
[[nodiscard]] bool xae_caps_mentions_p(auto stk, auto effset) {
  if (!al_is_pair(stk)) {
    return false;
  } else if (al_is_sym(al_head(stk))) {
    if ((!al_is_null(al_head(stk))) && al_has(effset, al_string_downcase(al_str(al_head(stk))))) {
      return true;
    } else {
      return xae_caps_mentions_p(al_tail(stk), effset);
    }
  } else if (al_is_pair(al_head(stk))) {
    return xae_caps_mentions_p(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      effset
    );
  } else {
    return xae_caps_mentions_p(al_tail(stk), effset);
  }
}

/// Effective capabilities of a context: `!fs-rw` implies `!fs-ro`, as in the compiler's `xa-cap-allowed-p` and
/// `xa-air-cap-allowed-p`.
[[nodiscard]] int64_t xae_caps_eff(int64_t ctx) {
  if ((ctx & int64_t{4}) == int64_t{0}) {
    return ctx;
  } else {
    return (ctx | int64_t{2});
  }
}

/// Context a call runs in: unchanged for a callee that does not narrow (-1) and inside a `!dyn` region (whose dynamic
/// calls run with the `!dyn` function's own capabilities, the documented trust boundary), else the intersection of the
/// caller's effective context with the callee's capabilities, marked as a `!dyn` region when the callee declares
/// `!dyn`. A definition whose own body uses an undeclared capability is refused statically
/// (`xae-t12c-chk-direct`), so a `!dyn` region only runs what reaches it through first-class values.
[[nodiscard]] int64_t xae_caps_narrow(int64_t ctx, int64_t c) {
  if (c < int64_t{0}) {
    return ctx;
  } else if (!((ctx & xae_caps_dyn_bit()) == int64_t{0})) {
    return ctx;
  } else if (!((c & xae_caps_dyn_bit()) == int64_t{0})) {
    return ((xae_caps_eff(ctx) & c) | xae_caps_dyn_bit());
  } else {
    return (xae_caps_eff(ctx) & c);
  }
}

/// True when a callee's capability narrowing `c` (an int, or an effect-polymorphic record) certainly keeps `ctx`.
[[nodiscard]] bool xae_caps_keeps_p(int64_t ctx, auto c) {
  return ((!al_is_vec(c)) && (xae_caps_narrow(ctx, al_narrow<int64_t>(c)) == ctx));
}

/// Narrowing of a call: an int stays itself; an effect-polymorphic record `#(concrete idxs)` becomes its concrete
/// capabilities plus the effect upper bounds of the arguments at `idxs`, or -1 when one of them is unknown.
[[nodiscard]] int64_t xae_caps_resolve(auto c, auto arg_vals, auto genv) {
  if (!al_is_vec(c)) {
    return al_narrow<int64_t>(c);
  } else if (al_len(c) > int64_t{2}) {
    const auto u = xae_caps_resolve_idxs(al_at_c<1>(c), arg_vals, int64_t{0}, genv, al_at_c<0>(c));
    if (u < int64_t{0}) {
      return (al_at_c<0>(c) | xae_t18b_caps_wspec_ub(al_at_c<2>(c), arg_vals, genv));
    } else {
      return (u | xae_t18b_caps_wspec_ub(al_at_c<2>(c), arg_vals, genv));
    }
  } else {
    return xae_caps_resolve_idxs(al_at_c<1>(c), arg_vals, int64_t{0}, genv, al_at_c<0>(c));
  }
}

/// Worker of `xae-caps-resolve` over the effect-parameter indices.
[[nodiscard]] int64_t xae_caps_resolve_idxs(auto idxs, auto args, int64_t i, auto genv, int64_t acc) {
  if (al_is_null(idxs)) {
    return acc;
  } else if (!al_is_pair(args)) {
    return int64_t{-1};
  } else if (i < al_head(idxs)) {
    return xae_caps_resolve_idxs(idxs, al_tail(args), al_fx_add(i, int64_t{1}), genv, acc);
  } else {
    const auto u = xae_caps_val_ub(al_head(args), genv);
    if (u < int64_t{0}) {
      return int64_t{-1};
    } else {
      return xae_caps_resolve_idxs(
        al_tail(idxs),
        al_tail(args),
        al_fx_add(i, int64_t{1}),
        genv,
        (acc | u)
      );
    }
  }
}

/// Upper bound on the capabilities calling a function value can use, or -1 when unknown: a builtin's table entry, 0
/// for a constructor, a typed definition's declared capabilities, a lambda's direct effects (`xae-caps-lam-ub`).
[[nodiscard]] int64_t xae_caps_val_ub(auto v, auto genv) {
  if (!al_truthy(functionp(v))) {
    return int64_t{-1};
  } else {
    const auto desc = v();
    const auto k = al_at_c<0>(desc);
    if (al_eq(k, al_sym("xae-builtin"))) {
      return xae_caps_bi_ub(al_str(al_at_c<1>(desc)));
    } else if (al_eq(k, al_sym("xae-raw-ctor"))) {
      return int64_t{0};
    } else if (!(al_eq(k, al_sym("xae-clo")))) {
      return int64_t{-1};
    } else {
      const auto c = al_vec_get_or(desc, int64_t{13}, int64_t{-1});
      if (al_is_vec(c)) {
        return int64_t{-1};
      } else if (c >= xae_caps_dyn_bit()) {
        if ((c & xae_caps_dyn_bit()) == int64_t{0}) {
          return c;
        } else {
          return int64_t{-1};
        }
      } else if (c >= int64_t{0}) {
        return c;
      } else if (al_equal(al_at_c<5>(desc), "<lambda>")) {
        return xae_caps_lam_ub(desc, genv);
      } else {
        return int64_t{-1};
      }
    }
  }
}

/// Capability mask a builtin's call needs, or -1 for `funcall` / `apply` (which run another function).
[[nodiscard]] int64_t xae_caps_bi_ub(std::string nm) {
  if (al_equal(nm, "funcall") || al_equal(nm, "apply")) {
    return int64_t{-1};
  } else {
    const auto cn = xae_bi_cap_name(nm);
    if (al_is_null(cn)) {
      return int64_t{0};
    } else {
      return xae_cap_name_mask(cn);
    }
  }
}

/// Upper bound on the capabilities a lambda's body uses directly, or -1 when it calls anything this scan cannot bound
/// (a local or captured function, an unmodeled form) or is larger than the scan budget.
[[nodiscard]] int64_t xae_caps_lam_ub(auto desc, auto genv) {
  return xae_caps_scan(
    xae_caps_push_forms(
      al_at_c<2>(desc),
      xae_caps_param_names(al_at_c<1>(desc), nullptr),
      nullptr
    ),
    al_at_c<3>(desc),
    genv,
    int64_t{0},
    int64_t{0}
  );
}

/// Lowercase-insensitive names a parameter or binder list introduces.
[[nodiscard]] AlVal xae_caps_param_names(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else if (al_is_sym(al_head(ps))) {
    return xae_caps_param_names(al_tail(ps), al_cons(al_head(ps), acc));
  } else if (al_is_pair(al_head(ps)) && al_is_sym(al_head(al_head(ps)))) {
    return xae_caps_param_names(al_tail(ps), al_cons(al_head(al_head(ps)), acc));
  } else {
    return xae_caps_param_names(al_tail(ps), acc);
  }
}

/// Pushes each form of a body as a `(form . locals)` scan item.
[[nodiscard]] AlVal xae_caps_push_forms(auto fs, auto locals, auto rem) {
  if (!al_is_pair(fs)) {
    return rem;
  } else {
    return xae_caps_push_forms(al_tail(fs), locals, al_cons(al_cons(al_head(fs), locals), rem));
  }
}

/// True when `h` names a local of the scan or a binding of the closure's captured environment.
[[nodiscard]] bool xae_caps_local_p(auto h, auto locals, auto clenv) {
  return (al_truthy(xae_memq(h, locals)) || (!(al_is_null(xae_lenv_find(h, clenv)))));
}

/// Special forms the lambda scan reads through (their operands are expressions).
[[nodiscard]] bool xae_caps_plain_form_p(std::string s) {
  return (al_equal(s, "if") ||
    al_equal(s, "progn") ||
    al_equal(s, "and") ||
    al_equal(s, "or") ||
    al_equal(s, "values") ||
    al_equal(s, "with-arena") ||
    al_equal(s, "catch-return") ||
    al_equal(s, "return-val") ||
    al_equal(s, "__xa_vec_lit") ||
    al_equal(s, "future"));
}

/// Worklist scan of a lambda body for `xae-caps-lam-ub` (budget 64 compound forms).
[[nodiscard]] int64_t xae_caps_scan(auto stk, auto clenv, auto genv, int64_t n, int64_t acc) {
  if (!al_is_pair(stk)) {
    return acc;
  } else if (n > int64_t{64}) {
    return int64_t{-1};
  } else {
    const auto e = al_head(al_head(stk));
    const auto locals = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    if (!al_is_pair(e)) {
      return xae_caps_scan(rem, clenv, genv, n, acc);
    } else if (!(al_is_sym(al_head(e)) && (!al_is_null(al_head(e))))) {
      return int64_t{-1};
    } else if (xae_caps_local_p(al_head(e), locals, clenv)) {
      return int64_t{-1};
    } else {
      return xae_caps_scan_form(
        al_head(e),
        al_string_downcase(al_str(al_head(e))),
        e,
        locals,
        rem,
        clenv,
        genv,
        n,
        acc
      );
    }
  }
}

/// One compound form of the lambda scan, by head.
[[nodiscard]] int64_t xae_caps_scan_form(auto h, std::string s, auto e, auto locals, auto rem, auto clenv, auto genv, int64_t n, int64_t acc) {
  if (al_equal(s, "quote")) {
    return xae_caps_scan(rem, clenv, genv, al_fx_add(n, int64_t{1}), acc);
  } else if (xae_caps_plain_form_p(s)) {
    return xae_caps_scan(
      xae_caps_push_forms(al_tail(e), locals, rem),
      clenv,
      genv,
      al_fx_add(n, int64_t{1}),
      acc
    );
  } else if (al_equal(s, "cond")) {
    return xae_caps_scan(
      xae_caps_push_clauses(al_tail(e), locals, rem),
      clenv,
      genv,
      al_fx_add(n, int64_t{1}),
      acc
    );
  } else if (al_equal(s, "lambda") && al_is_pair(al_tail(e))) {
    return xae_caps_scan(
      xae_caps_push_forms(
        xae_t12s_body(al_tail(al_tail(e))),
        xae_caps_param_names(al_head(al_tail(e)), locals),
        rem
      ),
      clenv,
      genv,
      al_fx_add(n, int64_t{1}),
      acc
    );
  } else if (al_equal(s, "let") && al_is_pair(al_tail(e))) {
    const auto l2 = xae_caps_param_names(al_head(al_tail(e)), locals);
    return xae_caps_scan(
      xae_caps_push_inits(
        al_head(al_tail(e)),
        locals,
        xae_caps_push_forms(al_tail(al_tail(e)), l2, rem)
      ),
      clenv,
      genv,
      al_fx_add(n, int64_t{1}),
      acc
    );
  } else if (al_equal(s, "let*") && al_is_pair(al_tail(e))) {
    const auto pr = xae_caps_push_letstar_inits(al_head(al_tail(e)), locals, rem);
    return xae_caps_scan(
      xae_caps_push_forms(al_tail(al_tail(e)), al_head(pr), al_tail(pr)),
      clenv,
      genv,
      al_fx_add(n, int64_t{1}),
      acc
    );
  } else {
    const auto g = al_get(xae_genv_bindings(genv), h);
    const auto u = [&]() -> AlVal {
      if (al_is_null(g)) {
        return int64_t{-1};
      } else if ((al_equal(s, "funcall") || al_equal(s, "apply")) && al_is_pair(al_tail(e))) {
        return xae_caps_callee_ub(al_head(al_tail(e)), locals, clenv, genv);
      } else {
        return xae_caps_val_ub_flat(g);
      }
    }();
    if (u < int64_t{0}) {
      return int64_t{-1};
    } else {
      return xae_caps_scan(
        xae_caps_push_forms(
          al_if((al_equal(s, "funcall") || al_equal(s, "apply")), [&]() { return al_tail(al_tail(e)); }, [&]() { return al_tail(e); }),
          locals,
          rem
        ),
        clenv,
        genv,
        al_fx_add(n, int64_t{1}),
        (acc | u)
      );
    }
  }
}

/// Upper bound of a global function value without scanning further lambdas.
[[nodiscard]] int64_t xae_caps_val_ub_flat(auto g) {
  if (al_truthy(functionp(g)) &&
    al_eq(al_at_c<0>(g()), al_sym("xae-clo")) &&
    (al_is_vec(al_vec_get_or(g(), int64_t{13}, int64_t{-1})) ||
      (al_vec_get_or(g(), int64_t{13}, int64_t{-1}) < int64_t{0}))) {
    return int64_t{-1};
  } else {
    return xae_caps_val_ub(g, nullptr);
  }
}

/// Upper bound of the callee operand of `funcall` / `apply` in a lambda scan: a global function name, else unknown.
[[nodiscard]] int64_t xae_caps_callee_ub(auto f, auto locals, auto clenv, auto genv) {
  if (al_is_sym(f) && (!al_is_null(f)) && (!(xae_caps_local_p(f, locals, clenv)))) {
    const auto g = al_get(xae_genv_bindings(genv), f);
    if (al_is_null(g)) {
      return int64_t{-1};
    } else {
      return xae_caps_val_ub_flat(g);
    }
  } else {
    return int64_t{-1};
  }
}

/// Pushes the elements of every `cond` clause.
[[nodiscard]] AlVal xae_caps_push_clauses(auto cls, auto locals, auto rem) {
  if (!al_is_pair(cls)) {
    return rem;
  } else {
    return xae_caps_push_clauses(
      al_tail(cls),
      locals,
      al_if(al_is_pair(al_head(cls)), [&]() { return xae_caps_push_forms(al_head(cls), locals, rem); }, [&]() { return rem; })
    );
  }
}

/// Pushes every binding initializer of a `let` binding list.
[[nodiscard]] AlVal xae_caps_push_inits(auto bnds, auto locals, auto rem) {
  if (!al_is_pair(bnds)) {
    return rem;
  } else {
    return xae_caps_push_inits(
      al_tail(bnds),
      locals,
      al_if((al_is_pair(al_head(bnds)) && al_is_pair(al_tail(al_head(bnds)))), [&]() { return al_cons(al_cons(al_head(al_tail(al_head(bnds))), locals), rem); }, [&]() { return rem; })
    );
  }
}

/// Pushes `let*` binding initializers sequentially, each seeing only earlier bindings, returning `(final-locals . stk)`.
[[nodiscard]] AlVal xae_caps_push_letstar_inits(auto bnds, auto locals, auto rem) {
  if (!al_is_pair(bnds)) {
    return al_cons(locals, rem);
  } else {
    const auto b = al_head(bnds);
    const auto nrem = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_cons(al_head(al_tail(b)), locals), rem); }, [&]() { return rem; });
    const auto nl = xae_caps_param_names(al_list(b), locals);
    return xae_caps_push_letstar_inits(al_tail(bnds), nl, nrem);
  }
}

/// Capability a builtin requires, mirroring `xa-op-required-cap` in src/xa_comp_traits_prepass.aln (keep in sync), or
/// nil for a pure builtin.
[[nodiscard]] AlVal xae_bi_cap_name(std::string nm) {
  if (al_len(nm) < int64_t{4}) {
    return nullptr;
  } else if (al_equal(nm, "print") ||
    al_equal(nm, "print-err") ||
    al_equal(nm, "read-line") ||
    al_equal(nm, "cli-args") ||
    al_equal(nm, "sys-argv") ||
    al_equal(nm, "sys-time-ns") ||
    al_equal(nm, "sys-wall-seconds") ||
    al_equal(nm, "write-stdout")) {
    return "io";
  } else if (al_equal(nm, "read-file") ||
    al_equal(nm, "mmap-file") ||
    al_equal(nm, "sys-stat") ||
    al_equal(nm, "sys-readdir") ||
    al_equal(nm, "sys-lstat") ||
    al_equal(nm, "sys-readlink") ||
    al_equal(nm, "sys-getcwd") ||
    al_equal(nm, "sys-random-bytes")) {
    return "fs-ro";
  } else if (al_equal(nm, "write-file") ||
    al_equal(nm, "append-file") ||
    al_equal(nm, "bytes-write-file") ||
    al_equal(nm, "sys-mkdir") ||
    al_equal(nm, "sys-rename") ||
    al_equal(nm, "sys-unlink") ||
    al_equal(nm, "xa-write-elf-raw")) {
    return "fs-rw";
  } else if (al_equal(nm, "spawn") ||
    al_equal(nm, "self") ||
    al_equal(nm, "send") ||
    al_equal(nm, "recv") ||
    al_equal(nm, "recv-timeout") ||
    al_equal(nm, "monitor") ||
    al_equal(nm, "pmap")) {
    return "actors";
  } else if (al_equal(nm, "make-pid") || al_equal(nm, "node-listen") || al_equal(nm, "node-connect")) {
    return "net";
  } else if (al_equal(nm, "sys-exec") ||
    al_equal(nm, "proc-spawn") ||
    al_equal(nm, "proc-write") ||
    al_equal(nm, "proc-read-line") ||
    al_equal(nm, "proc-wait")) {
    return "exec";
  } else if (al_equal(nm, "xa-try")) {
    return "try";
  } else if (al_equal(nm, "xa-jit-call") ||
    al_equal(nm, "xa-jit-sandbox") ||
    al_equal(nm, "xa-jit-sandbox-stats") ||
    al_equal(nm, "xa-jit-sandbox-isolated")) {
    return "jit";
  } else {
    return xae_bi_cap_name_2(nm);
  }
}

/// Second half of `xae-bi-cap-name`: the prefix families (`ffi-`, `fd-`, `unix-`, `uring-`, `shm-ring-`) and the
/// raw-fd builtins.
[[nodiscard]] AlVal xae_bi_cap_name_2(std::string nm) {
  if (al_equal(nm, "sys-fd-read-bytes")) {
    return "io+fs-ro";
  } else if (al_equal(nm, "sys-fd-write-bytes")) {
    return "io+fs-rw";
  } else if (al_equal(nm, "sys-fd-read-ptr") ||
    al_equal(nm, "sys-fd-read-exact-ptr") ||
    al_equal(nm, "sys-fd-write-ptr")) {
    return "io+ffi";
  } else if (al_truthy(xae_str_pfx_p(nm, "ffi-")) &&
    (!(al_equal(nm, "ffi-null-ptr"))) &&
    (!(al_equal(nm, "ffi-ptr-null?"))) &&
    (!(al_equal(nm, "ffi-callback")))) {
    return "ffi";
  } else if (al_equal(nm, "fd-pread") ||
    al_equal(nm, "fd-pread-u8") ||
    al_equal(nm, "fd-size") ||
    al_truthy(xae_str_pfx_p(nm, "fd-mmap")) ||
    al_equal(nm, "fd-munmap")) {
    return "fs-ro";
  } else if (al_truthy(xae_str_pfx_p(nm, "fd-"))) {
    return "fs-rw";
  } else if (al_truthy(xae_str_pfx_p(nm, "unix-")) || al_truthy(xae_str_pfx_p(nm, "shm-ring-"))) {
    return "net";
  } else if (al_equal(nm, "uring-batch-pwrite-sync") || al_equal(nm, "uring-ring-pwrite-sync")) {
    return "fs-rw";
  } else if (al_truthy(xae_str_pfx_p(nm, "uring-"))) {
    return "fs-ro";
  } else {
    return nullptr;
  }
}

/// True for a raw-fd byte builtin call on a literal stdio fd (0, 1 or 2), which needs only `io`, as the compiler's
/// `xa-op-call-required-cap` reads it.
[[nodiscard]] bool xae_bi_stdio_call_p(std::string nm, auto args) {
  return ((al_equal(nm, "sys-fd-read-bytes") || al_equal(nm, "sys-fd-write-bytes")) &&
    al_is_pair(args) &&
    al_is_int(al_head(args)) &&
    (!al_is_f64(al_head(args))) &&
    (al_head(args) >= int64_t{0}) &&
    (al_head(args) <= int64_t{2}));
}

/// Raises the capability error when the running function's context does not allow builtin `bname`'s capability, so
/// the effect never runs; returns t otherwise. Pure builtins and an unrestricted context pass at once; `!fs-rw`
/// grants `!fs-ro` (`xae-caps-eff`).
[[nodiscard]] AlVal xae_caps_check(auto bname, auto args, auto genv) {
  const auto ctx = xae_caps_eff(xae_genv_caps(genv));
  if (ctx == xae_caps_all()) {
    return true;
  } else {
    const auto nm = al_str(bname);
    const auto cn = al_if(xae_bi_stdio_call_p(nm, args), [&]() { return "io"; }, [&]() { return xae_bi_cap_name(nm); });
    const auto m = al_if(al_is_null(cn), [&]() { return int64_t{0}; }, [&]() { return xae_cap_name_mask(cn); });
    if ((m <= int64_t{0}) || ((ctx & m) == m)) {
      return true;
    } else {
      return xae_raise(al_cat("Capability error: ", nm, " requires !", cn, ", which the running function does not declare (functions are pure by default; an effect", " reached through a first-class value is charged to the function that runs it)"));
    }
  }
}

/// Display of a capability clause as the compiler prints it (`!dyn`, `(!actors !try)`).
[[nodiscard]] std::string xae_t12c_clause_disp(auto spec) {
  return al_string_downcase(xae_format_sexp(spec));
}

/// Raises the compiler's capability diagnostic for a definition whose own body needs capability `cn`.
[[nodiscard]] AlVal xae_t12c_fail(std::string fname, std::string cn, auto spec) {
  return xae_raise(al_if(al_is_null(spec), [&]() { return al_cat("Capability error in ", fname, ": requires !", cn, " (functions are pure by default; annotate !", cn, " if intended)"); }, [&]() { return al_cat("Capability error in ", fname, ": requires !", cn, " not in ", xae_t12c_clause_disp(spec)); }));
}

/// First part of capability name `cn` (`io`, or the parts of a composite such as `io+fs-rw`) that effective mask
/// `m` does not grant, or nil when it grants every part.
[[nodiscard]] AlVal xae_t12c_missing_part(std::string cn, int64_t m) {
  const auto parts = xae_t12e_cap_parts(cn, int64_t{0}, int64_t{0}, nullptr);
  return xae_t12c_missing_loop(parts, m);
}

/// Worker of `xae-t12c-missing-part` over `!`-prefixed part names.
[[nodiscard]] AlVal xae_t12c_missing_loop(auto ps, int64_t m) {
  if (!al_is_pair(ps)) {
    return nullptr;
  } else {
    const auto nm = al_sub(al_head(ps), int64_t{1}, al_len(al_head(ps)));
    const auto pm = xae_cap_name_mask(nm);
    if ((pm >= int64_t{0}) && ((m & pm) == pm)) {
      return xae_t12c_missing_loop(al_tail(ps), m);
    } else {
      return nm;
    }
  }
}

/// Capability an unshadowed call head needs (with the stdio raw-fd rule), or nil.
[[nodiscard]] AlVal xae_t12c_head_cap(std::string hn, auto args, auto shadow, auto cx) {
  if (al_has(shadow, hn) ||
    (al_map_get_or(xae_t12s_cx_counts(cx), hn, int64_t{0}) > int64_t{0}) ||
    al_has(xae_t12s_cx_sigs(cx), hn)) {
    return nullptr;
  } else if (xae_bi_stdio_call_p(hn, args)) {
    return "io";
  } else if ((al_equal(hn, "funcall") || al_equal(hn, "apply")) &&
    al_is_pair(args) &&
    al_is_sym(al_head(args)) &&
    (!al_is_null(al_head(args)))) {
    return xae_t12c_head_cap(al_string_downcase(al_str(al_head(args))), nullptr, shadow, cx);
  } else {
    return xae_bi_cap_name(hn);
  }
}

/// Scope extended with every name a binder list introduces.
[[nodiscard]] AlVal xae_t12c_shadow_binders(auto bs, auto shadow) {
  if (!al_is_pair(bs)) {
    return shadow;
  } else if (al_truthy(xae_t12s_nm(al_head(bs)))) {
    return xae_t12c_shadow_binders(al_tail(bs), al_put(shadow, xae_t12s_nm(al_head(bs)), true));
  } else if (al_is_pair(al_head(bs))) {
    return xae_t12c_shadow_binders(
      al_tail(bs),
      xae_t12s_bind_all_syms(al_list(al_head(al_head(bs))), shadow)
    );
  } else {
    return xae_t12c_shadow_binders(al_tail(bs), shadow);
  }
}

/// Pushes each form with scope `shadow` onto the direct-effect scan worklist.
[[nodiscard]] AlVal xae_t12c_push(auto fs, auto shadow, auto rem) {
  if (!al_is_pair(fs)) {
    return rem;
  } else {
    return xae_t12c_push(al_tail(fs), shadow, al_cons(al_cons(al_head(fs), shadow), rem));
  }
}

/// Pushes the bodies of `case` / `match` clauses (never `case` keys); `pat` binds each clause's pattern symbols.
[[nodiscard]] AlVal xae_t12c_push_arms(auto cls, auto shadow, bool pat, auto rem) {
  if (!al_is_pair(cls)) {
    return rem;
  } else {
    return xae_t12c_push_arms(
      al_tail(cls),
      shadow,
      pat,
      [&]() -> AlVal {
        if (al_is_pair(al_head(cls))) {
          return xae_t12c_push(
            al_tail(al_head(cls)),
            al_if(pat, [&]() { return xae_t12s_bind_all_syms(al_list(al_head(al_head(cls))), shadow); }, [&]() { return shadow; }),
            rem
          );
        } else {
          return rem;
        }
      }()
    );
  }
}

/// Worklist scan of a definition body for the capabilities it needs directly (lambda bodies and `xa-try` thunks
/// included, as the compiler charges them to the enclosing definition); calls the checker `k` on each one.
[[nodiscard]] AlVal xae_t12c_scan(auto stk, auto cx, std::string fname, int64_t m, auto spec) {
  if (!al_is_pair(stk)) {
    return true;
  } else {
    const auto e = al_head(al_head(stk));
    const auto sh = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    const auto hn = xae_t12s_hd(e);
    if (!al_is_pair(e)) {
      return xae_t12c_scan(rem, cx, fname, m, spec);
    } else if (al_is_null(hn)) {
      return xae_t12c_scan(xae_t12c_push(e, sh, rem), cx, fname, m, spec);
    } else if (al_has(sh, hn)) {
      return xae_t12c_scan(xae_t12c_push(al_tail(e), sh, rem), cx, fname, m, spec);
    } else {
      return xae_t12c_scan(xae_t12c_step(hn, e, sh, rem, cx, fname, m, spec), cx, fname, m, spec);
    }
  }
}

/// One form of `xae-t12c-scan`: returns the new worklist, raising on a capability the definition does not declare.
[[nodiscard]] AlVal xae_t12c_step(std::string hn, auto e, auto sh, auto rem, auto cx, std::string fname, int64_t m, auto spec) {
  if (al_truthy(xae_t12s_opaque_p(hn)) ||
    al_truthy(xae_t12s_def_head_p(hn)) ||
    al_equal(hn, "requires") ||
    al_equal(hn, "ensures") ||
    al_equal(hn, "decreases")) {
    return rem;
  } else if (al_equal(hn, "lambda") && al_is_pair(al_tail(e))) {
    return xae_t12c_push(
      xae_t12s_body(al_tail(al_tail(e))),
      xae_t12c_shadow_binders(al_head(al_tail(e)), sh),
      rem
    );
  } else if ((al_equal(hn, "let") || al_equal(hn, "par-let")) && al_is_pair(al_tail(e))) {
    const auto s2 = xae_t12c_shadow_binders(al_head(al_tail(e)), sh);
    return xae_t12c_push(
      al_tail(al_tail(e)),
      s2,
      xae_t12c_push(xae_t12c_inits(al_head(al_tail(e)), nullptr), sh, rem)
    );
  } else if (al_equal(hn, "let*") && al_is_pair(al_tail(e))) {
    const auto pr = xae_t12c_push_letstar_inits(al_head(al_tail(e)), sh, rem);
    return xae_t12c_push(al_tail(al_tail(e)), al_head(pr), al_tail(pr));
  } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let")) &&
    al_is_pair(al_tail(e)) &&
    al_is_pair(al_tail(al_tail(e)))) {
    return al_cons(al_cons(al_nth(int64_t{2}, e), sh), xae_t12c_push(
      al_tail(al_tail(al_tail(e))),
      xae_t12c_shadow_binders(al_head(al_tail(e)), sh),
      rem
    ));
  } else if (al_equal(hn, "case") && al_is_pair(al_tail(e))) {
    return al_cons(al_cons(al_head(al_tail(e)), sh), xae_t12c_push_arms(al_tail(al_tail(e)), sh, false, rem));
  } else if (al_equal(hn, "match") && al_is_pair(al_tail(e))) {
    return al_cons(al_cons(al_head(al_tail(e)), sh), xae_t12c_push_arms(al_tail(al_tail(e)), sh, true, rem));
  } else if (al_equal(hn, "recv-match")) {
    return xae_t12c_push_arms(al_tail(e), sh, true, rem);
  } else {
    const auto cn = xae_t12c_head_cap(hn, al_tail(e), sh, cx);
    const auto miss = al_if(al_is_null(cn), [&]() { return nullptr; }, [&]() { return xae_t12c_missing_part(cn, m); });
    if (al_is_null(miss)) {
      return xae_t12c_push(al_tail(e), sh, rem);
    } else {
      return xae_t12c_fail(fname, miss, spec);
    }
  }
}

/// Initializer expressions of a binding list.
[[nodiscard]] AlVal xae_t12c_inits(auto bnds, auto acc) {
  if (!al_is_pair(bnds)) {
    return acc;
  } else {
    return xae_t12c_inits(
      al_tail(bnds),
      al_if((al_is_pair(al_head(bnds)) && al_is_pair(al_tail(al_head(bnds)))), [&]() { return al_cons(al_head(al_tail(al_head(bnds))), acc); }, [&]() { return acc; })
    );
  }
}

/// Pushes `let*` initializers sequentially so each initializer sees only earlier binders, returning `(final-sh . stk)`.
[[nodiscard]] AlVal xae_t12c_push_letstar_inits(auto bnds, auto sh, auto rem) {
  if (!al_is_pair(bnds)) {
    return al_cons(sh, rem);
  } else {
    const auto b = al_head(bnds);
    const auto nrem = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_cons(al_head(al_tail(b)), sh), rem); }, [&]() { return rem; });
    const auto nsh = xae_t12c_shadow_binders(al_list(b), sh);
    return xae_t12c_push_letstar_inits(al_tail(bnds), nsh, nrem);
  }
}

/// Static check of one definition's own body: a typed or capability-annotated definition that directly uses an
/// effectful builtin its clause does not grant (effect variables grant nothing concrete, `!dyn` grants no
/// capability, `!fs-rw` grants `!fs-ro`) is refused with the compiler's diagnostic. Wholly untyped definitions
/// without a clause (gradual code), names defined more than once and clauses naming unknown capabilities are skipped.
[[nodiscard]] AlVal xae_t12c_chk_def(std::string fname, auto params, auto tail, auto effset, bool typed, auto cx) {
  const auto rest = xae_t12s_body(tail);
  const auto spec = xae_caps_clause(rest);
  const auto conc = xae_caps_concrete(spec, effset);
  if ((al_is_null(spec) && (!typed)) ||
    (conc < int64_t{0}) ||
    (al_map_get_or(xae_t12s_cx_counts(cx), al_string_downcase(fname), int64_t{0}) > int64_t{1})) {
    return true;
  } else {
    return xae_t12c_scan(
      xae_t12c_push(
        al_if(al_is_null(spec), [&]() { return rest; }, [&]() { return al_tail(rest); }),
        xae_t12c_shadow_binders(params, AlMap{}),
        nullptr
      ),
      cx,
      fname,
      xae_caps_eff((conc & (xae_caps_all() ^ xae_caps_dyn_bit()))),
      spec
    );
  }
}

/// Static check of a concrete single-type `(impl (Trait Type) (def m ...) ...)`: each method's own body, named as
/// the compiler names the lowered method (`__xat_impl_<trait>_<type>_<m>`).
[[nodiscard]] AlVal xae_t12c_chk_impl(auto args, auto cx) {
  const auto hdr = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
  if (al_is_pair(hdr) &&
    al_truthy(xae_t12s_nm(al_head(hdr))) &&
    al_is_pair(al_tail(hdr)) &&
    al_truthy(xae_t12s_nm(al_head(al_tail(hdr)))) &&
    al_is_null(al_tail(al_tail(hdr)))) {
    return xae_t12c_chk_impl_defs(
      al_tail(args),
      al_cat("__xat_impl_", xae_t12s_nm(al_head(hdr)), "_", xae_t12s_nm(al_head(al_tail(hdr))), "_"),
      cx
    );
  } else {
    return true;
  }
}

/// Checks every `def` member of an impl body.
[[nodiscard]] AlVal xae_t12c_chk_impl_defs(auto ds, std::string pfx, auto cx) {
  if (!al_is_pair(ds)) {
    return true;
  } else {
    const auto d = al_head(ds);
    if (al_truthy(xae_t12s_def_head_p(xae_t12s_hd(d))) &&
      al_is_pair(al_tail(d)) &&
      al_truthy(xae_t12s_nm(al_head(al_tail(d)))) &&
      al_is_pair(al_tail(al_tail(d)))) {
      (void)(xae_t12c_chk_def(
        al_cat(pfx, xae_t12s_nm(al_head(al_tail(d)))),
        al_nth(int64_t{2}, d),
        al_tail(al_tail(al_tail(d))),
        AlMap{},
        true,
        cx
      ));
    } else {
      (void)(true);
    }
    return xae_t12c_chk_impl_defs(al_tail(ds), pfx, cx);
  }
}

