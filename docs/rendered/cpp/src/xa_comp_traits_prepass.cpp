// [Alien pure view (cpp) | 163 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_is_map(const T& x) {
  if constexpr (requires { typename std::decay_t<T>::mapped_type; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_map(*x);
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

[[nodiscard]] AlVal xa_scan_pre_add_syms(auto ps, auto lex);
[[nodiscard]] AlVal xa_scan_pre_push_case(auto cls, auto lex, auto stk);
[[nodiscard]] AlVal xa_scan_pre_push_cond(auto cls, auto lex, auto stk);
[[nodiscard]] AlVal xa_scan_pre_ho_let(auto bnds, auto isstar, auto olex, auto clex, auto body, auto stk, auto best, auto refp);
[[nodiscard]] AlVal xa_cflags_drop_strict(auto cf);
[[nodiscard]] AlVal xa_scan_top_raw(auto forms, auto mod);
[[nodiscard]] AlVal xa_scan_has_ffi_cb_p(auto stk);
[[nodiscard]] AlVal xa_scan_cb_rewrite_top(auto f);
[[nodiscard]] AlVal xa_scan_cb_note(auto afns, auto mod);
[[nodiscard]] AlVal xa_scan_extern_c(auto f, auto rem, auto mod);
[[nodiscard]] AlVal xa_scan_export_c(auto f, auto rem, auto mod);
[[nodiscard]] AlVal xa_scan_data_put_tags(auto vmeta, auto tkey, auto st);
[[nodiscard]] AlVal xa_scan_export(auto syms, auto rem, auto mod);
[[nodiscard]] AlVal xa_scan_record_fntype(auto fname, auto ptypes, auto rtype, auto hastyp, auto mod);
[[nodiscard]] AlVal xa_rest_any_p(auto st);
[[nodiscard]] AlVal xa_validate_tdecl_effs(auto rawts, auto effparams);
[[nodiscard]] AlVal xa_scan_finish_pending_contracts(auto mod);
[[nodiscard]] AlVal xa_scan_defun(auto f, auto isloc, auto rem, auto mod);
[[nodiscard]] AlVal xa_scan_defun_locflag(auto fname, auto isloc, auto locs);
[[nodiscard]] AlVal xa_scan_defun_update(auto fname, auto oldrec, auto arity, auto params, auto body, auto rem, auto mod);
[[nodiscard]] AlVal xa_scan_defvar(auto f, auto rem, auto mod);
[[nodiscard]] AlVal xa_free_var_sym(auto nm, auto bnd, auto rem, auto outer, auto fset, auto forder);
[[nodiscard]] AlVal xa_free_var_form(auto hname, auto args, auto bnd, auto rem, auto outer, auto fset, auto forder);
[[nodiscard]] AlVal xa_free_var_mvlet(auto args, auto bnd, auto rem, auto outer, auto fset, auto forder);
[[nodiscard]] AlVal xa_free_var_case(auto args, auto bnd, auto rem, auto outer, auto fset, auto forder);
[[nodiscard]] AlVal xa_free_var_let(auto args, auto bnd, auto rem, auto outer, auto fset, auto forder);
[[nodiscard]] AlVal xa_free_var_letstar(auto args, auto bnd, auto rem, auto outer, auto fset, auto forder);
[[nodiscard]] AlVal xa_free_var_lambda(auto args, auto bnd, auto rem, auto outer, auto fset, auto forder);
[[nodiscard]] AlVal xa_free_var_setq(auto args, auto bnd, auto rem, auto outer, auto fset, auto forder);
[[nodiscard]] AlVal xa_scan_mc_case(auto args, auto outer, auto rem, auto mset, auto cset);
[[nodiscard]] AlVal xa_scan_mc_case_cls(auto cls, auto outer, auto rem, auto mset, auto cset);
[[nodiscard]] AlVal xa_scan_mc_setq(auto args, auto outer, auto rem, auto mset, auto cset);
[[nodiscard]] AlVal xa_scan_mc_lam(auto args, auto outer, auto rem, auto mset, auto cset);
[[nodiscard]] AlVal xa_scan_mc_let(auto args, auto outer, auto rem, auto mset, auto cset);
[[nodiscard]] AlVal xa_scan_mc_letstar(auto args, auto outer, auto rem, auto mset, auto cset);
[[nodiscard]] AlVal xa_scan_mc_cond(auto cls, auto outer, auto rem, auto mset, auto cset);
[[nodiscard]] AlVal xa_macro_scratch_caps_p(auto caps);
[[nodiscard]] AlVal xa_cap_check_loop(auto stk, auto allowed, auto exts, auto funs, auto fnname);
[[nodiscard]] AlVal xa_ref_scan_let(auto args, auto rem, auto funs, auto vis, auto work);
[[nodiscard]] AlVal xa_ref_scan_sym(auto nm, auto rem, auto funs, auto vis, auto work);
[[nodiscard]] AlVal xa_shake_mod_pub(auto mod, auto r0);
[[nodiscard]] AlVal xa_shake_mod_finish(auto mod, auto roots, auto r0);
[[nodiscard]] AlVal xa_fp_init_flags(auto params, auto mset, auto acc);
[[nodiscard]] AlVal xa_fp_scan_let(auto args, auto pfix, auto rem, auto curfn, auto mset, auto mod, auto tbl);
[[nodiscard]] AlVal xa_fp_scan_letstar(auto args, auto pfix, auto rem, auto curfn, auto mset, auto mod, auto tbl);
[[nodiscard]] AlVal xa_fp_scan_mvlet(auto args, auto pfix, auto rem, auto curfn, auto mset, auto mod, auto tbl);
[[nodiscard]] AlVal xa_fp_scan_lam(auto args, auto pfix, auto rem, auto curfn, auto mset, auto mod, auto tbl);

/// Recognizes an applied packed vector head (`(f64-vec N)`, `(!u8-vec N)`), the only shape in which a packed
/// vector carries a compile-time length index and therefore needs its raw signature kept.
[[nodiscard]] AlVal xa_vecn_packed_head_p(auto hs) {
  if ((al_len(hs) > int64_t{1}) && al_equal(al_at_c<0>(hs), int64_t{33})) {
    return xa_vecn_packed_kind_p(al_sub(hs, int64_t{1}, al_len(hs)));
  } else {
    return xa_vecn_packed_kind_p(hs);
  }
}

/// Explicit-stack scan testing whether a raw type expression tree contains any parameterized container
/// constructor (`vec`, `list`, `pvec`, `map`, `pair`, `!vec`, `!map`) that requires `xa-gtyp-check-mod-lim`.
[[nodiscard]] AlVal xa_raw_type_has_param_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(x) && al_is_sym(al_head(x))) {
      const auto hs = al_string_downcase(al_str(al_head(x)));
      if (al_equal(hs, "vec") ||
        al_equal(hs, "list") ||
        al_equal(hs, "pvec") ||
        al_equal(hs, "map") ||
        al_equal(hs, "pair") ||
        al_equal(hs, "!vec") ||
        al_equal(hs, "!map") ||
        al_equal(hs, "fn") ||
        al_equal(hs, "values") ||
        al_equal(hs, "?") ||
        al_equal(hs, "tuple") ||
        al_equal(hs, "pid") ||
        al_equal(hs, "or") ||
        al_equal(hs, "record") ||
        al_equal(hs, "!record") ||
        al_truthy(xa_vecn_packed_head_p(hs)) ||
        al_equal(hs, "future")) {
        return true;
      } else {
        return xa_raw_type_has_param_loop(xa_ffi_push_any(al_tail(x), rem));
      }
    } else if (al_is_pair(x)) {
      return xa_raw_type_has_param_loop(al_cons(al_head(x), al_cons(al_tail(x), rem)));
    } else {
      return xa_raw_type_has_param_loop(rem);
    }
  }
}

/// Predicate checking whether a single raw type expression mentions a parameterized container type.
[[nodiscard]] AlVal xa_raw_type_has_param_p(auto rawt) {
  return xa_raw_type_has_param_loop(al_list(rawt));
}

/// Checks whether any ADT variant's raw field type list uses a parameterized container type.
[[nodiscard]] AlVal xa_raw_data_vars_has_param_p(auto rawvars) {
  if (al_is_null(rawvars)) {
    return nullptr;
  } else if (al_is_pair(al_head(rawvars)) &&
    al_truthy(xa_raw_type_has_param_loop(al_tail(al_head(rawvars))))) {
    return true;
  } else {
    return xa_raw_data_vars_has_param_p(al_tail(rawvars));
  }
}

/// Checks whether any parameter in a `defun` parameter list carries a parameterized container annotation.
[[nodiscard]] AlVal xa_scan_pre_params_has_param_p(auto ps) {
  if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) &&
      al_is_pair(al_tail(p)) &&
      al_truthy(xa_raw_type_has_param_p(al_nth(int64_t{1}, p)))) {
      return true;
    } else {
      return xa_scan_pre_params_has_param_p(al_tail(ps));
    }
  }
}

/// Checks whether a `defun`/`defun-local` signature uses function-level type parameters or any parameterized
/// container/function type so `" ?has_gen"` can be set before `xa-scan-top-raw` scans any function.
[[nodiscard]] AlVal xa_scan_pre_defun_has_param_p(auto f, auto stypes) {
  if (!(al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f))))) {
    return nullptr;
  } else if (al_is_pair(al_nth(int64_t{1}, f))) {
    return true;
  } else if (al_truthy(xa_scan_pre_params_has_param_p(al_nth(int64_t{2}, f)))) {
    return true;
  } else {
    const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
    if (al_truthy(al_head(sig)) && al_is_pair(al_nth(int64_t{1}, sig))) {
      const auto retsp = xa_split_ret_refinement_in(al_nth(int64_t{1}, sig), stypes, true);
      return xa_raw_type_has_param_p(al_head(retsp));
    } else {
      return nullptr;
    }
  }
}

/// Idempotently sets the `" ?has_gen"` flag in `mod`'s `stypes` table to enable `xa-gtyp-check-mod-lim`.
[[nodiscard]] AlVal xa_scan_pre_mark_gen(auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  if ((!al_is_null(st)) && al_truthy(xa_sb_has_p(" ?has_gen", st))) {
    return mod;
  } else {
    return xa_cmod_set_typtbl(mod, al_list(ft, xa_sb_put(" ?has_gen", true, st)));
  }
}

/// Registers a `__xa_struct_meta` form into `xa-cmod`'s `stypes` table, interning its tag symbol and generic metadata.
[[nodiscard]] AlVal xa_scan_pre_struct_meta(auto f, auto mod) {
  const auto nstr = al_nth(int64_t{1}, f);
  const auto nf = al_nth(int64_t{2}, f);
  const auto ftypes = al_nth(int64_t{3}, f);
  const auto ntparams = al_if((al_is_pair(al_tail(al_tail(al_tail(al_tail(f))))) && al_is_int(al_nth(int64_t{4}, f))), [&]() { return al_nth(int64_t{4}, f); }, [&]() { return int64_t{0}; });
  const auto rawftypes = al_if(al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(f)))))), [&]() { return al_nth(int64_t{5}, f); }, [&]() { return nullptr; });
  const auto tparams = al_if(al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(f))))))), [&]() { return al_nth(int64_t{6}, f); }, [&]() { return nullptr; });
  const auto sname = al_cat("struct:", nstr);
  const auto sp = xa_cmod_intern_sym(al_cat("__struct_", nstr), mod);
  const auto mod1 = al_tail(sp);
  const auto tt = xa_cmod_typtbl(mod1);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  const auto st1 = xa_sb_put(sname, al_cons(nf, ftypes), st);
  [[maybe_unused]] const auto _effok = xa_validate_tdecl_effs(rawftypes, xa_hdr_effparams_only(tparams, nullptr));
  const auto hasgen = al_or(
    (ntparams > int64_t{0}),
    [&]() -> AlVal {
      return xa_raw_type_has_param_loop(rawftypes);
    }
  );
  const auto st2a = xa_sb_put(
    al_cat(" ?typmeta:", nstr),
    al_list(ntparams, tparams, rawftypes, nullptr),
    st1
  );
  const auto st2 = al_if(al_truthy(hasgen), [&]() { return xa_sb_put(" ?has_gen", true, st2a); }, [&]() { return st2a; });
  const auto oldall = [&]() -> AlVal {
    const auto ah = xa_sb_get(" ?all_tparams", st2);
    if (al_is_null(ah)) {
      return nullptr;
    } else {
      return al_tail(ah);
    }
  }();
  const auto newall = xa_str_list_to_avl(tparams, oldall);
  const auto st3 = xa_sb_put(" ?all_tparams", newall, st2);
  return xa_cmod_set_typtbl(mod1, al_list(ft, st3));
}

/// Flattens an ADT's `(VariantName FieldType ...)` list into one list of raw field type expressions.
[[nodiscard]] AlVal xa_data_vars_raw_types(auto rawvars, auto acc) {
  if (al_is_null(rawvars)) {
    return acc;
  } else {
    return xa_data_vars_raw_types(
      al_tail(rawvars),
      al_if(al_is_pair(al_head(rawvars)), [&]() { return xa_rev_prepend(al_tail(al_head(rawvars)), acc); }, [&]() { return acc; })
    );
  }
}

/// Registers a `__xa_data_meta` ADT into `stypes` (data record, negative-arity struct entry, variant tags,
/// and generic metadata).
[[nodiscard]] AlVal xa_scan_pre_data_meta(auto f, auto mod) {
  const auto tname = al_nth(int64_t{1}, f);
  const auto base = al_nth(int64_t{2}, f);
  const auto vmeta = al_nth(int64_t{3}, f);
  const auto ntparams = al_if((al_is_pair(al_tail(al_tail(al_tail(al_tail(f))))) && al_is_int(al_nth(int64_t{4}, f))), [&]() { return al_nth(int64_t{4}, f); }, [&]() { return int64_t{0}; });
  const auto tparams = al_if(al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(f)))))), [&]() { return al_nth(int64_t{5}, f); }, [&]() { return nullptr; });
  const auto rawvars = al_if(al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(f))))))), [&]() { return al_nth(int64_t{6}, f); }, [&]() { return nullptr; });
  const auto dkey = al_cat("data:", tname);
  const auto skey = al_cat("struct:", tname);
  const auto tt = xa_cmod_typtbl(mod);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  const auto rec = al_list(base, vmeta);
  const auto st1 = xa_sb_put(dkey, rec, st);
  const auto st2 = xa_sb_put(skey, al_cons(int64_t{-1}, rec), st1);
  const auto st3 = xa_scan_data_put_tags(vmeta, skey, st2);
  [[maybe_unused]] const auto _effok = xa_validate_tdecl_effs(
    xa_data_vars_raw_types(rawvars, nullptr),
    xa_hdr_effparams_only(tparams, nullptr)
  );
  const auto hasgen = al_or(
    (ntparams > int64_t{0}),
    [&]() -> AlVal {
      return xa_raw_data_vars_has_param_p(rawvars);
    }
  );
  const auto st4a = xa_sb_put(al_cat(" ?typmeta:", tname), al_list(ntparams, tparams, rawvars, true), st3);
  const auto st4 = al_if(al_truthy(hasgen), [&]() { return xa_sb_put(" ?has_gen", true, st4a); }, [&]() { return st4a; });
  const auto oldall = [&]() -> AlVal {
    const auto ah = xa_sb_get(" ?all_tparams", st4);
    if (al_is_null(ah)) {
      return nullptr;
    } else {
      return al_tail(ah);
    }
  }();
  const auto newall = xa_str_list_to_avl(tparams, oldall);
  const auto st5 = xa_sb_put(" ?all_tparams", newall, st4);
  return xa_cmod_set_typtbl(mod, al_list(ft, st5));
}

/// Records that user code defined a function shadowing a public stdlib name so polymorphic stdlib typing
/// does not override the user's definition.
[[nodiscard]] AlVal xa_scan_pre_mark_user_std(auto fname, auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  return xa_cmod_set_typtbl(mod, al_list(ft, xa_sb_put(al_cat(" ?user_std:", fname), true, st)));
}

/// Explicit-stack scan testing whether any nested expression (e.g. inside `xa-try`) contains a typed
/// `lambda` or typed `mv-let` binder without triggering `has_ho` / `has_ho_strong` on untyped `xa-try` thunks.
[[nodiscard]] AlVal xa_scan_pre_has_typed_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(e))) {
      return xa_scan_pre_has_typed_p(rem);
    } else {
      const auto hd = al_head(e);
      const auto args = al_tail(e);
      if (al_is_null(al_is_sym(hd))) {
        return xa_scan_pre_has_typed_p(xa_rev_prepend(e, rem));
      } else {
        const auto hn = xa_bi_name(al_str(hd));
        if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
          return xa_scan_pre_has_typed_p(rem);
        } else if (al_truthy(xa_rec_kw_put_p(hn, args))) {
          return true;
        } else if (al_equal(hn, "lambda") && al_is_pair(args)) {
          const auto lh = xa_parse_lambda_hdr(args);
          if (al_truthy(xa_pure_typed_binder_p(al_nth(int64_t{0}, lh))) ||
            al_truthy(al_nth(int64_t{2}, lh))) {
            return true;
          } else {
            return xa_scan_pre_has_typed_p(xa_rev_prepend(al_nth(int64_t{4}, lh), rem));
          }
        } else if (al_equal(hn, "mv-let") && al_is_pair(args) && al_is_pair(al_tail(args))) {
          if (al_truthy(xa_pure_typed_binder_p(al_head(args)))) {
            return true;
          } else {
            return xa_scan_pre_has_typed_p(al_cons(al_nth(int64_t{1}, args), xa_rev_prepend(al_tail(al_tail(args)), rem)));
          }
        } else {
          return xa_scan_pre_has_typed_p(xa_rev_prepend(args, rem));
        }
      }
    }
  }
}

/// Pushes reachable short-circuit operands of `and` (`stop-t` = `nil`) or `or` (`stop-t` = `t`) inside a refinement
/// predicate onto `rem`, returning `(t . nil)` if any pruned dead tail holds a typed binder or `(nil . new-stk)` else.
[[nodiscard]] AlVal xa_scan_pre_ho_sc(auto args, auto lex, auto stop_t, auto rem) {
  if (al_is_null(al_is_pair(args))) {
    return al_cons(nullptr, rem);
  } else {
    const auto a = al_head(args);
    const auto tl = al_tail(args);
    if (al_truthy((al_truthy(stop_t) ? (al_equal(a, true) && al_is_null(xa_sb_has_p("t", lex))) : al_is_null(a)))) {
      if (al_is_pair(tl) &&
        al_truthy(xa_asm_proper_list_p(tl)) &&
        al_truthy(xa_scan_pre_has_typed_p(tl))) {
        return al_cons(true, nullptr);
      } else {
        return al_cons(nullptr, rem);
      }
    } else {
      return xa_scan_pre_ho_sc(tl, lex, stop_t, al_cons(al_cons(a, lex), rem));
    }
  }
}

/// Explicit-stack scan classifying user higher-order constructs: `3` for typed lambda/mv-let, `2` for strong HO,
/// `1` for soft HO, `0` for none; keeps scanning past `2` so nested typed binders still trigger `" ?has_gen"`.
/// When `refp` is true (scanning refinement predicates), dead constant branches of `and`/`or`/`if` do not promote HO
/// while still scanning for nested typed binders that require annotation stripping.
[[nodiscard]] AlVal xa_scan_pre_ho_loop(auto stk, auto best, auto refp) {
  if (al_is_null(stk)) {
    return best;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto e = al_head(it);
    const auto lex = al_tail(it);
    if (al_is_null(al_is_pair(e))) {
      return xa_scan_pre_ho_loop(rem, best, refp);
    } else {
      const auto hd = al_head(e);
      const auto args = al_tail(e);
      if (al_is_null(al_is_sym(hd))) {
        const auto nb = [&]() -> AlVal {
          if (al_is_pair(hd) && al_is_sym(al_head(hd)) && al_equal(al_str(al_head(hd)), "lambda")) {
            if (best < int64_t{2}) {
              return int64_t{2};
            } else {
              return best;
            }
          } else if (best < int64_t{1}) {
            return int64_t{1};
          } else {
            return best;
          }
        }();
        return xa_scan_pre_ho_loop(
          al_cons(al_cons(hd, lex), xa_nt_gref_push_pol(args, lex, rem)),
          nb,
          refp
        );
      } else {
        const auto hn = xa_bi_name(al_str(hd));
        if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
          return xa_scan_pre_ho_loop(rem, best, refp);
        } else if (al_truthy(xa_rec_kw_put_p(hn, args))) {
          return int64_t{3};
        } else if (al_equal(hn, "xa-try")) {
          if (al_truthy(xa_scan_pre_has_typed_p(args))) {
            return int64_t{3};
          } else {
            return xa_scan_pre_ho_loop(rem, best, refp);
          }
        } else if (al_equal(hn, "funcall") ||
          al_equal(hn, "pfold") ||
          al_equal(hn, "pmap") ||
          al_equal(hn, "pmap-vec") ||
          al_equal(hn, "map-fold")) {
          return xa_scan_pre_ho_loop(
            xa_nt_gref_push_pol(args, lex, rem),
            al_if((best < int64_t{2}), [&]() { return int64_t{2}; }, [&]() { return best; }),
            refp
          );
        } else if (!(al_is_null(xa_sb_has_p(al_str(hd), lex)))) {
          return xa_scan_pre_ho_loop(
            xa_nt_gref_push_pol(args, lex, rem),
            al_if((best < int64_t{2}), [&]() { return int64_t{2}; }, [&]() { return best; }),
            refp
          );
        } else if (al_truthy(refp) && (al_equal(hn, "and") || al_equal(hn, "or"))) {
          const auto sr = xa_scan_pre_ho_sc(args, lex, al_equal(hn, "or"), rem);
          if (al_truthy(al_head(sr))) {
            return int64_t{3};
          } else {
            return xa_scan_pre_ho_loop(al_tail(sr), best, refp);
          }
        } else if (al_truthy(refp) &&
          al_equal(hn, "if") &&
          al_is_pair(args) &&
          al_is_pair(al_tail(args)) &&
          (al_is_null(al_head(args)) ||
            (al_equal(al_head(args), true) && al_is_null(xa_sb_has_p("t", lex))))) {
          const auto has_els = al_is_pair(al_tail(al_tail(args)));
          const auto live = [&]() -> AlVal {
            if (al_is_null(al_head(args))) {
              if (al_truthy(has_els)) {
                return al_nth(int64_t{2}, args);
              } else {
                return nullptr;
              }
            } else {
              return al_nth(int64_t{1}, args);
            }
          }();
          const auto dead = [&]() -> AlVal {
            if (al_is_null(al_head(args))) {
              return al_nth(int64_t{1}, args);
            } else if (al_truthy(has_els)) {
              return al_nth(int64_t{2}, args);
            } else {
              return nullptr;
            }
          }();
          const auto has_dead = al_if(al_is_null(al_head(args)), [&]() { return true; }, [&]() { return has_els; });
          const auto nb = al_if((al_is_null(has_els) && (best < int64_t{1})), [&]() { return int64_t{1}; }, [&]() { return best; });
          if (al_truthy(has_dead) && al_truthy(xa_scan_pre_has_typed_p(al_list(dead)))) {
            return int64_t{3};
          } else {
            return xa_scan_pre_ho_loop(
              al_if(((!al_is_null(al_head(args))) || al_truthy(has_els)), [&]() { return al_cons(al_cons(live, lex), rem); }, [&]() { return rem; }),
              nb,
              refp
            );
          }
        } else if (al_equal(hn, "lambda")) {
          if (al_is_pair(args)) {
            const auto lh = xa_parse_lambda_hdr(args);
            if (al_truthy(xa_pure_typed_binder_p(al_nth(int64_t{0}, lh))) ||
              al_truthy(al_nth(int64_t{2}, lh))) {
              return int64_t{3};
            } else {
              const auto nlex = xa_scan_pre_add_syms(al_nth(int64_t{1}, lh), lex);
              return xa_scan_pre_ho_loop(
                xa_nt_gref_push_pol(al_nth(int64_t{4}, lh), nlex, rem),
                al_if((best < int64_t{1}), [&]() { return int64_t{1}; }, [&]() { return best; }),
                refp
              );
            }
          } else {
            return xa_scan_pre_ho_loop(
              rem,
              al_if((best < int64_t{1}), [&]() { return int64_t{1}; }, [&]() { return best; }),
              refp
            );
          }
        } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
          if (al_is_null(al_is_pair(args))) {
            return xa_scan_pre_ho_loop(rem, best, refp);
          } else {
            return xa_scan_pre_ho_let(
              al_head(args),
              al_equal(hn, "let*"),
              lex,
              lex,
              al_tail(args),
              rem,
              best,
              refp
            );
          }
        } else if (al_equal(hn, "mv-let")) {
          if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
            return xa_scan_pre_ho_loop(rem, best, refp);
          } else if (al_truthy(xa_pure_typed_binder_p(al_head(args)))) {
            return int64_t{3};
          } else {
            const auto nlex = xa_scan_pre_add_syms(al_head(args), lex);
            return xa_scan_pre_ho_loop(
              al_cons(al_cons(al_nth(int64_t{1}, args), lex), xa_nt_gref_push_pol(al_tail(al_tail(args)), nlex, rem)),
              best,
              refp
            );
          }
        } else if (al_equal(hn, "case")) {
          if (al_is_null(al_is_pair(args))) {
            return xa_scan_pre_ho_loop(rem, best, refp);
          } else {
            return xa_scan_pre_ho_loop(
              al_cons(al_cons(al_head(args), lex), xa_scan_pre_push_case(al_tail(args), lex, rem)),
              best,
              refp
            );
          }
        } else if (al_equal(hn, "cond")) {
          return xa_scan_pre_ho_loop(xa_scan_pre_push_cond(args, lex, rem), best, refp);
        } else if (al_equal(hn, "if") &&
          al_is_pair(args) &&
          al_is_pair(al_tail(args)) &&
          al_is_null(al_tail(al_tail(args)))) {
          return xa_scan_pre_ho_loop(
            xa_nt_gref_push_pol(args, lex, rem),
            al_if((best < int64_t{1}), [&]() { return int64_t{1}; }, [&]() { return best; }),
            refp
          );
        } else if (al_equal(hn, "__xa_uniq")) {
          if (al_is_pair(al_tail(args))) {
            return xa_scan_pre_ho_loop(al_cons(al_cons(al_nth(int64_t{1}, args), lex), rem), best, refp);
          } else {
            return xa_scan_pre_ho_loop(rem, best, refp);
          }
        } else if (al_equal(hn, "__xa_setq")) {
          if (al_is_pair(al_tail(args))) {
            return xa_scan_pre_ho_loop(al_cons(al_cons(al_nth(int64_t{1}, args), lex), rem), best, refp);
          } else {
            return xa_scan_pre_ho_loop(rem, best, refp);
          }
        } else {
          return xa_scan_pre_ho_loop(xa_nt_gref_push_pol(args, lex, rem), best, refp);
        }
      }
    }
  }
}

/// Adds bare or typed parameter names into an AVL lexical set for `xa-scan-pre-ho-loop`.
[[nodiscard]] AlVal xa_scan_pre_add_syms(auto ps, auto lex) {
  if (al_is_null(al_is_pair(ps))) {
    return lex;
  } else {
    const auto p = al_head(ps);
    const auto s = al_if(al_is_pair(p), [&]() { return al_head(p); }, [&]() { return p; });
    return xa_scan_pre_add_syms(
      al_tail(ps),
      al_if(al_is_sym(s), [&]() { return xa_avl_put(al_str(s), true, lex); }, [&]() { return lex; })
    );
  }
}

/// Pushes `case` clause bodies (skipping key datums) onto the higher-order pre-scan stack.
[[nodiscard]] AlVal xa_scan_pre_push_case(auto cls, auto lex, auto stk) {
  if (al_is_null(al_is_pair(cls))) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    return xa_scan_pre_push_case(
      al_tail(cls),
      lex,
      al_if(al_is_pair(cl), [&]() { return xa_nt_gref_push_pol(al_tail(cl), lex, stk); }, [&]() { return stk; })
    );
  }
}

/// Pushes `cond` clause tests and bodies onto the higher-order pre-scan stack.
[[nodiscard]] AlVal xa_scan_pre_push_cond(auto cls, auto lex, auto stk) {
  if (al_is_null(al_is_pair(cls))) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    return xa_scan_pre_push_cond(
      al_tail(cls),
      lex,
      al_if(al_is_pair(cl), [&]() { return xa_nt_gref_push_pol(cl, lex, stk); }, [&]() { return stk; })
    );
  }
}

/// Pushes `let`/`let*` initializers and body onto the higher-order pre-scan stack with accurate local scoping.
[[nodiscard]] AlVal xa_scan_pre_ho_let(auto bnds, auto isstar, auto olex, auto clex, auto body, auto stk, auto best, auto refp) {
  if (al_is_null(al_is_pair(bnds))) {
    return xa_scan_pre_ho_loop(xa_nt_gref_push_pol(body, clex, stk), best, refp);
  } else {
    const auto b = al_head(bnds);
    const auto vn = al_if(al_is_pair(b), [&]() { return xa_mac_bnd_var(b); }, [&]() { return nullptr; });
    const auto nlex = al_if(al_is_sym(vn), [&]() { return xa_avl_put(al_str(vn), true, clex); }, [&]() { return clex; });
    const auto evallex = al_if(al_truthy(isstar), [&]() { return clex; }, [&]() { return olex; });
    const auto nstk = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, b), evallex), stk); }, [&]() { return stk; });
    return xa_scan_pre_ho_let(al_tail(bnds), isstar, olex, nlex, body, nstk, best, refp);
  }
}

/// Pushes 3-element inline parameter refinement predicates `(name T pred)` under `lex` onto `stk`.
[[nodiscard]] AlVal xa_scan_pre_push_param_preds(auto ps, auto lex, auto stk) {
  if (al_is_null(al_is_pair(ps))) {
    return stk;
  } else {
    const auto p = al_head(ps);
    return xa_scan_pre_push_param_preds(
      al_tail(ps),
      lex,
      al_if((al_is_pair(p) && al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))), [&]() { return al_cons(al_cons(al_nth(int64_t{2}, p), lex), stk); }, [&]() { return stk; })
    );
  }
}

/// Pushes an inline return refinement predicate `(T pred)` under `lex` + `result` onto `stk`.
[[nodiscard]] AlVal xa_scan_pre_push_ret_pred(auto hdr, auto sig, auto st, auto lex, auto stk) {
  if (al_is_null(al_head(sig))) {
    return stk;
  } else {
    const auto tps = al_if(al_is_pair(hdr), [&]() { return al_nth(int64_t{2}, xa_parse_fn_hdr(hdr, "Function error")); }, [&]() { return nullptr; });
    const auto tpset = al_if(al_is_null(tps), [&]() { return nullptr; }, [&]() { return xa_str_list_to_avl(tps, nullptr); });
    const auto sp = xa_split_ret_refinement_tp(al_nth(int64_t{1}, sig), st, true, tpset);
    if (al_is_null(al_tail(sp))) {
      return stk;
    } else {
      return al_cons(al_cons(al_tail(sp), xa_avl_put("result", true, lex)), stk);
    }
  }
}

/// Classifies higher-order constructs inside a `defun`/`defun-local` body and (when `ccp` holds) its inline refinements.
[[nodiscard]] AlVal xa_scan_pre_defun_ho_in(auto f, auto st, auto ccp) {
  if (!(al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f))) &&
    al_is_pair(al_tail(al_tail(al_tail(f)))))) {
    return int64_t{0};
  } else {
    const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
    const auto lex0 = xa_scan_pre_add_syms(al_nth(int64_t{2}, f), nullptr);
    const auto b0 = xa_scan_pre_ho_loop(
      xa_nt_gref_push_pol(al_nth(int64_t{4}, sig), lex0, nullptr),
      int64_t{0},
      nullptr
    );
    if (al_is_null(ccp) || al_equal(b0, int64_t{3})) {
      return b0;
    } else {
      const auto rstk = xa_scan_pre_push_ret_pred(
        al_nth(int64_t{1}, f),
        sig,
        st,
        lex0,
        xa_scan_pre_push_param_preds(al_nth(int64_t{2}, f), lex0, nullptr)
      );
      if (al_is_null(rstk)) {
        return b0;
      } else {
        return xa_scan_pre_ho_loop(rstk, b0, true);
      }
    }
  }
}

/// Classifies higher-order constructs inside a `defun`/`defun-local` body (`2` strong, `1` soft, `0` none).
[[nodiscard]] AlVal xa_scan_pre_defun_ho(auto f) {
  return xa_scan_pre_defun_ho_in(f, nullptr, nullptr);
}

/// Records `" ?has_ho"` in the module's struct table so typed modules with lambdas/non-sym calls run `xa-gtyp-check-mod-lim`.
[[nodiscard]] AlVal xa_scan_pre_mark_ho(auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  if ((!al_is_null(st)) &&
    (al_truthy(xa_sb_has_p(" ?has_gen", st)) || al_truthy(xa_sb_has_p(" ?has_ho", st)))) {
    return mod;
  } else {
    return xa_cmod_set_typtbl(mod, al_list(ft, xa_sb_put(" ?has_ho", true, st)));
  }
}

/// Records `" ?has_ho_strong"` (without setting `" ?has_gen"`) for modules using `funcall`, `pmap`, `pfold`, or local-var calls.
[[nodiscard]] AlVal xa_scan_pre_mark_ho_strong(auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  if ((!al_is_null(st)) &&
    (al_truthy(xa_sb_has_p(" ?has_gen", st)) || al_truthy(xa_sb_has_p(" ?has_ho_strong", st)))) {
    return mod;
  } else {
    return xa_cmod_set_typtbl(mod, al_list(ft, xa_sb_put(" ?has_ho_strong", true, st)));
  }
}

/// Records `" ?has_gen"` and `" ?has_let_ann"` in `stypes` so typed `lambda`/`bind`/`mv-let` always run generic checking and stripping.
[[nodiscard]] AlVal xa_scan_pre_mark_let_ann(auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  return xa_cmod_set_typtbl(
    mod,
    al_list(ft, xa_sb_put(" ?has_let_ann", true, xa_sb_put(" ?has_gen", true, st)))
  );
}

/// Records one key->val metadata flag in `mod`'s `stypes` table during pre-scanning.
[[nodiscard]] AlVal xa_scan_pre_st_put(auto k, auto v, auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  return xa_cmod_set_typtbl(mod, al_list(ft, xa_sb_put(k, v, st)));
}

/// Appends one entry onto a list-valued metadata key in `mod`'s `stypes` table.
[[nodiscard]] AlVal xa_scan_pre_st_cons(auto k, auto item, auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  const auto old = al_if(al_is_null(st), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(k, st); });
  return xa_cmod_set_typtbl(mod, al_list(ft, xa_sb_put(k, al_cons(item, old), st)));
}

/// Counts the total compiler-generated `defun`s emitted after a `__xa_data_meta` (type predicate plus per-variant ctors/preds/accessors).
[[nodiscard]] AlVal xa_data_genfn_count(auto vmeta, auto acc) {
  if (al_is_null(vmeta)) {
    return acc;
  } else {
    return xa_data_genfn_count(
      al_tail(vmeta),
      (acc + (int64_t{2} + xa_list_len(al_nth(int64_t{2}, al_head(vmeta)))))
    );
  }
}

/// Tail-recursive pre-pass registering `__xa_struct_meta`/`__xa_data_meta`/`__xa_type_meta`, tracking stdlib/generated defs
/// under `--strict-types`, and setting `" ?has_gen"` / `" ?has_let_ann"` / `" ?has_ho"` / `" ?has_ho_strong"`.
[[nodiscard]] AlVal xa_scan_pre_metas_loop(auto forms, auto mod, auto instd, auto genleft, auto strict_p) {
  if (al_is_null(forms)) {
    return mod;
  } else {
    const auto f0 = al_head(forms);
    const auto f = [&]() -> AlVal {
      if (al_is_pair(f0) &&
        al_equal(al_head(f0), al_sym("__xa_mod_top")) &&
        al_is_pair(al_tail(al_tail(f0)))) {
        return al_nth(int64_t{2}, f0);
      } else {
        return f0;
      }
    }();
    if (al_is_pair(f) && al_equal(al_head(f), al_sym("__xa_std_begin"))) {
      return xa_scan_pre_metas_loop(al_tail(forms), mod, true, int64_t{0}, strict_p);
    } else if (al_is_pair(f) && al_equal(al_head(f), al_sym("__xa_std_end"))) {
      return xa_scan_pre_metas_loop(al_tail(forms), mod, nullptr, int64_t{0}, strict_p);
    } else if (al_is_pair(f) && al_equal(al_head(f), al_sym("__xa_type_meta"))) {
      const auto m1 = [&]() -> AlVal {
        if (al_truthy(strict_p) &&
          al_is_null(instd) &&
          al_is_pair(al_tail(al_tail(al_tail(al_tail(f)))))) {
          return xa_scan_pre_st_cons(
            " ?user_taliases",
            al_cons(al_nth(int64_t{1}, f), al_nth(int64_t{4}, f)),
            mod
          );
        } else {
          return mod;
        }
      }();
      return xa_scan_pre_metas_loop(al_tail(forms), m1, instd, int64_t{0}, strict_p);
    } else if (al_is_pair(f) && al_equal(al_head(f), al_sym("__xa_struct_meta"))) {
      const auto m1 = xa_scan_pre_struct_meta(f, mod);
      const auto m2 = al_if((al_truthy(strict_p) && al_is_null(instd)), [&]() { return xa_scan_pre_st_cons(" ?user_types", al_nth(int64_t{1}, f), m1); }, [&]() { return m1; });
      const auto nf = al_if((al_is_pair(al_tail(al_tail(f))) && al_is_int(al_nth(int64_t{2}, f))), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return int64_t{0}; });
      return xa_scan_pre_metas_loop(
        al_tail(forms),
        m2,
        instd,
        al_if(al_truthy(strict_p), [&]() { return (int64_t{2} + (int64_t{2} * nf)); }, [&]() { return int64_t{0}; }),
        strict_p
      );
    } else if (al_is_pair(f) && al_equal(al_head(f), al_sym("__xa_newtype_meta"))) {
      const auto m2 = al_if((al_truthy(strict_p) && al_is_null(instd)), [&]() { return xa_scan_pre_st_cons(" ?user_types", al_nth(int64_t{1}, f), mod); }, [&]() { return mod; });
      return xa_scan_pre_metas_loop(
        al_tail(forms),
        m2,
        instd,
        al_if(al_truthy(strict_p), [&]() { return xa_nt_genfn_count(f, mod); }, [&]() { return int64_t{0}; }),
        strict_p
      );
    } else if (al_is_pair(f) && al_equal(al_head(f), al_sym("__xa_data_meta"))) {
      const auto m1 = xa_scan_pre_data_meta(f, mod);
      const auto m2 = al_if((al_truthy(strict_p) && al_is_null(instd)), [&]() { return xa_scan_pre_st_cons(" ?user_types", al_nth(int64_t{1}, f), m1); }, [&]() { return m1; });
      const auto vm = al_if(al_is_pair(al_tail(al_tail(al_tail(f)))), [&]() { return al_nth(int64_t{3}, f); }, [&]() { return nullptr; });
      return xa_scan_pre_metas_loop(
        al_tail(forms),
        m2,
        instd,
        al_if(al_truthy(strict_p), [&]() { return (int64_t{1} + xa_data_genfn_count(vm, int64_t{0})); }, [&]() { return int64_t{0}; }),
        strict_p
      );
    } else if (al_is_pair(f) &&
      (al_equal(al_head(f), al_sym("defun")) || al_equal(al_head(f), al_sym("defun-local")))) {
      const auto fn0 = al_if(al_is_pair(al_tail(f)), [&]() { return xa_def_hdr_name(al_nth(int64_t{1}, f)); }, [&]() { return nullptr; });
      const auto mod0a = [&]() -> AlVal {
        if (al_truthy(strict_p) && al_truthy(instd) && (!al_is_null(fn0))) {
          return xa_scan_pre_st_put(al_cat(" ?std_fn:", al_str(fn0)), true, mod);
        } else if (al_truthy(strict_p) &&
          al_is_null(instd) &&
          al_equal(genleft, int64_t{0}) &&
          (!al_is_null(fn0))) {
          return xa_scan_pre_st_put(al_cat(" ?std_fn:", al_str(fn0)), nullptr, mod);
        } else {
          return mod;
        }
      }();
      const auto mod0b = [&]() -> AlVal {
        if (al_truthy(strict_p) && (genleft > int64_t{0}) && (!al_is_null(fn0))) {
          return xa_scan_pre_st_put(al_cat(" ?genfn:", al_str(fn0)), true, mod0a);
        } else if (al_truthy(strict_p) &&
          al_is_null(instd) &&
          al_equal(genleft, int64_t{0}) &&
          (!al_is_null(fn0))) {
          return xa_scan_pre_st_put(al_cat(" ?genfn:", al_str(fn0)), nullptr, mod0a);
        } else {
          return mod0a;
        }
      }();
      const auto ngl = al_if((genleft > int64_t{0}), [&]() { return (genleft - int64_t{1}); }, [&]() { return int64_t{0}; });
      const auto mod1 = al_if((al_is_null(instd) && (!al_is_null(fn0)) && al_truthy(xa_pub_std_name_p(al_str(fn0)))), [&]() { return xa_scan_pre_mark_user_std(al_str(fn0), mod0b); }, [&]() { return mod0b; });
      const auto tt = xa_cmod_typtbl(mod1);
      const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
      const auto hasg = al_and((!al_is_null(st)), [&]() -> AlVal { return xa_sb_has_p(" ?has_gen", st); });
      const auto hasla = al_and((!al_is_null(st)), [&]() -> AlVal { return xa_sb_has_p(" ?has_let_ann", st); });
      if (al_truthy(hasg) && al_truthy(hasla)) {
        return xa_scan_pre_metas_loop(al_tail(forms), mod1, instd, ngl, strict_p);
      } else if (al_is_null(hasg) && al_truthy(xa_scan_pre_defun_has_param_p(f, st))) {
        const auto mod2 = xa_scan_pre_mark_gen(mod1);
        const auto mod3 = [&]() -> AlVal {
          if (al_is_null(instd) &&
            al_is_null(hasla) &&
            al_equal(xa_scan_pre_defun_ho_in(f, st, xa_cmod_contracts_p(mod1)), int64_t{3})) {
            return xa_scan_pre_mark_let_ann(mod2);
          } else {
            return mod2;
          }
        }();
        return xa_scan_pre_metas_loop(al_tail(forms), mod3, instd, ngl, strict_p);
      } else if (al_is_null(instd)) {
        const auto hk = xa_scan_pre_defun_ho_in(f, st, xa_cmod_contracts_p(mod1));
        if (al_equal(hk, int64_t{3})) {
          return xa_scan_pre_metas_loop(
            al_tail(forms),
            xa_scan_pre_mark_let_ann(mod1),
            instd,
            ngl,
            strict_p
          );
        } else if (al_truthy(hasg)) {
          return xa_scan_pre_metas_loop(al_tail(forms), mod1, instd, ngl, strict_p);
        } else if (al_equal(hk, int64_t{2})) {
          return xa_scan_pre_metas_loop(
            al_tail(forms),
            xa_scan_pre_mark_ho_strong(mod1),
            instd,
            ngl,
            strict_p
          );
        } else if (al_equal(hk, int64_t{1})) {
          return xa_scan_pre_metas_loop(al_tail(forms), xa_scan_pre_mark_ho(mod1), instd, ngl, strict_p);
        } else {
          return xa_scan_pre_metas_loop(al_tail(forms), mod1, instd, ngl, strict_p);
        }
      } else {
        return xa_scan_pre_metas_loop(al_tail(forms), mod1, instd, ngl, strict_p);
      }
    } else {
      const auto tt = xa_cmod_typtbl(mod);
      const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
      const auto hasg = al_and((!al_is_null(st)), [&]() -> AlVal { return xa_sb_has_p(" ?has_gen", st); });
      const auto hasla = al_and((!al_is_null(st)), [&]() -> AlVal { return xa_sb_has_p(" ?has_let_ann", st); });
      if (al_is_null(instd) && (al_is_null(hasg) || al_is_null(hasla))) {
        const auto hk = xa_scan_pre_ho_loop(al_list(al_cons(f, nullptr)), int64_t{0}, nullptr);
        if (al_equal(hk, int64_t{3})) {
          return xa_scan_pre_metas_loop(
            al_tail(forms),
            xa_scan_pre_mark_let_ann(mod),
            instd,
            int64_t{0},
            strict_p
          );
        } else if (al_truthy(hasg)) {
          return xa_scan_pre_metas_loop(al_tail(forms), mod, instd, int64_t{0}, strict_p);
        } else if (al_equal(hk, int64_t{2})) {
          return xa_scan_pre_metas_loop(
            al_tail(forms),
            xa_scan_pre_mark_ho_strong(mod),
            instd,
            int64_t{0},
            strict_p
          );
        } else if (al_equal(hk, int64_t{1})) {
          return xa_scan_pre_metas_loop(
            al_tail(forms),
            xa_scan_pre_mark_ho(mod),
            instd,
            int64_t{0},
            strict_p
          );
        } else {
          return xa_scan_pre_metas_loop(al_tail(forms), mod, instd, int64_t{0}, strict_p);
        }
      } else {
        return xa_scan_pre_metas_loop(al_tail(forms), mod, instd, int64_t{0}, strict_p);
      }
    }
  }
}

/// Pre-pass populating struct/data metas, user-shadowed stdlib names, and `" ?has_gen"` before scanning signatures; the
/// defmacro expander's scratch sandbox compile (`xa-macro-scratch-caps`) drops the host's `--strict-types`.
[[nodiscard]] AlVal xa_scan_pre_metas(auto forms, auto mod00) {
  [[maybe_unused]] const auto _chk = xa_check_strict_notc_conflict(mod00);
  const auto cspec = xa_cmod_caps(mod00);
  const auto mod = [&]() -> AlVal {
    if (al_truthy(xa_cmod_strict_types_p(mod00)) &&
      al_truthy(xa_cmod_sandbox_p(mod00)) &&
      al_is_pair(cspec) &&
      al_eq(al_head(cspec), al_sym("xa-macro-scratch"))) {
      return xa_cmod_set_cflags(mod00, xa_cflags_drop_strict(xa_cmod_cflags(mod00)));
    } else {
      return mod00;
    }
  }();
  const auto strict_p = xa_cmod_strict_types_p(mod);
  const auto mod0 = al_if(al_truthy(strict_p), [&]() { return xa_scan_pre_mark_gen(mod); }, [&]() { return mod; });
  return xa_scan_pre_metas_loop(
    forms,
    xa_nt_scan_seed(forms, mod0),
    nullptr,
    int64_t{0},
    strict_p
  );
}

/// Returns `cflags` with slot 8 (`strict-tc`) cleared, preserving slots 0..7 and slots 9..11 (`mt-opts`, `acr-preempt`, fp-contract key).
[[nodiscard]] AlVal xa_cflags_drop_strict(auto cf) {
  const auto mt = xa_nth_safe(int64_t{9}, cf);
  const auto acr = xa_nth_safe(int64_t{10}, cf);
  return xa_cflags_keep11(
    [&]() -> AlVal {
      if (!al_is_null(acr)) {
        return al_list(
          xa_nth_safe(int64_t{0}, cf),
          xa_nth_safe(int64_t{1}, cf),
          xa_nth_safe(int64_t{2}, cf),
          xa_nth_safe(int64_t{3}, cf),
          xa_nth_safe(int64_t{4}, cf),
          xa_nth_safe(int64_t{5}, cf),
          xa_nth_safe(int64_t{6}, cf),
          xa_nth_safe(int64_t{7}, cf),
          nullptr,
          mt,
          acr
        );
      } else if (!al_is_null(mt)) {
        return al_list(
          xa_nth_safe(int64_t{0}, cf),
          xa_nth_safe(int64_t{1}, cf),
          xa_nth_safe(int64_t{2}, cf),
          xa_nth_safe(int64_t{3}, cf),
          xa_nth_safe(int64_t{4}, cf),
          xa_nth_safe(int64_t{5}, cf),
          xa_nth_safe(int64_t{6}, cf),
          xa_nth_safe(int64_t{7}, cf),
          nullptr,
          mt
        );
      } else {
        return al_list(
          xa_nth_safe(int64_t{0}, cf),
          xa_nth_safe(int64_t{1}, cf),
          xa_nth_safe(int64_t{2}, cf),
          xa_nth_safe(int64_t{3}, cf),
          xa_nth_safe(int64_t{4}, cf),
          xa_nth_safe(int64_t{5}, cf),
          xa_nth_safe(int64_t{6}, cf),
          xa_nth_safe(int64_t{7}, cf)
        );
      }
    }(),
    cf
  );
}

/// Full compiler scan entry point running pure/module/seeded-macro expansion before collecting functions and metadata.
[[nodiscard]] AlVal xa_scan_top_loop_if(auto forms, auto mod, auto ifm) {
  [[maybe_unused]] const auto _pchk = xa_check_pure_syntax(forms);
  [[maybe_unused]] const auto _nchk = xa_mod_chk_nested_modimp(forms);
  const auto mforms = al_if(al_truthy(xa_mod_has_forms_p(forms)), [&]() { return xa_expand_modules_if(forms, ifm); }, [&]() { return forms; });
  const auto xforms = xa_expand_macros_seeded(mforms, ifm);
  return xa_scan_top_raw(xforms, xa_scan_pre_metas(xforms, mod));
}

/// Whole-program compiler scan entry point expanding modules/macros and building the `xa-cmod` symbol/function tables.
[[nodiscard]] AlVal xa_scan_top_loop(auto forms, auto mod) {
  return xa_scan_top_loop_if(forms, mod, nullptr);
}

/// Fast entry when FORMS is already the exact output of xa-prep-forms-opts /
/// xa-prep-forms-with (pure-syntax, nested-modimp,
/// module expansion, and macro expansion have already run).
[[nodiscard]] AlVal xa_scan_top_loop_pre(auto forms, auto mod) {
  return xa_scan_top_raw(forms, xa_scan_pre_metas(forms, mod));
}

/// Walks already-expanded top-level forms to register functions, exports, FFI declarations, and top-level expressions in `xa-cmod`.
[[nodiscard]] AlVal xa_scan_top_raw(auto forms, auto mod) {
  if (al_is_null(forms)) {
    const auto v = al_tail(al_tail(al_tail(mod)));
    const auto ffi0 = xa_cmod_ffi(mod);
    const auto mod0 = xa_cmod_with_v(
      mod,
      al_put(al_put(al_put(v, int64_t{1}, al_reverse(al_at_c<1>(v))), int64_t{4}, al_reverse(al_at_c<4>(v))), int64_t{16}, al_reverse(al_at_c<16>(v)))
    );
    const auto mod1 = al_if(al_is_pair(ffi0), [&]() { return xa_cmod_set_ffi(mod0, al_cons(al_reverse(al_head(ffi0)), al_reverse(al_tail(ffi0)))); }, [&]() { return mod0; });
    return xa_scan_finish_pending_contracts(mod1);
  } else {
    const auto rw = xa_scan_cb_rewrite_top(al_head(forms));
    if (!al_is_null(al_tail(rw))) {
      return xa_scan_top_raw(al_cons(al_head(rw), al_tail(forms)), xa_scan_cb_note(al_tail(rw), mod));
    } else {
      const auto f = al_head(forms);
      const auto rem = al_tail(forms);
      if (al_is_pair(f) &&
        (al_equal(al_head(f), al_sym("__xa_struct_meta")) ||
          al_equal(al_head(f), al_sym("__xa_type_meta")) ||
          al_equal(al_head(f), al_sym("__xa_mod_priv_meta")) ||
          al_equal(al_head(f), al_sym("__xa_std_begin")) ||
          al_equal(al_head(f), al_sym("__xa_std_end")) ||
          al_equal(al_head(f), al_sym("__xa_newtype_meta")))) {
        return xa_scan_top_raw(rem, mod);
      } else if (al_is_pair(f) && al_equal(al_head(f), al_sym("__xa_data_meta"))) {
        return xa_scan_top_raw(rem, mod);
      } else if (al_is_pair(f) && al_equal(al_head(f), al_sym("__xa_mod_top"))) {
        return xa_scan_top_raw(al_cons(al_nth(int64_t{2}, f), rem), mod);
      } else if (al_is_pair(f) && al_equal(al_head(f), al_sym("defun"))) {
        return xa_scan_defun(f, nullptr, rem, mod);
      } else if (al_is_pair(f) && al_equal(al_head(f), al_sym("defun-local"))) {
        return xa_scan_defun(f, true, rem, mod);
      } else if (al_is_pair(f) && al_equal(al_head(f), al_sym("export"))) {
        return xa_scan_export(al_tail(f), rem, mod);
      } else if (al_is_pair(f) && al_equal(al_head(f), al_sym("extern-c"))) {
        return xa_scan_extern_c(f, rem, mod);
      } else if (al_is_pair(f) && al_equal(al_head(f), al_sym("export-c"))) {
        return xa_scan_export_c(f, rem, mod);
      } else if (al_is_pair(f) && al_equal(al_head(f), al_sym("defvar"))) {
        return xa_scan_defvar(f, rem, mod);
      } else {
        const auto f1 = xa_ref_lower_asserts(f, xa_cmod_contracts_p(mod));
        const auto v = al_tail(al_tail(al_tail(mod)));
        const auto mod2 = xa_cmod_with_v(mod, al_put(v, int64_t{4}, al_cons(f1, al_at_c<4>(v))));
        return xa_scan_top_raw(rem, mod2);
      }
    }
  }
}

/// Zero-allocation spine-walking step for `xa-scan-has-ffi-cb-p`, pushing only nested compound subforms.
[[nodiscard]] AlVal xa_scan_ffi_cb_spine(auto e, auto stk) {
  if (al_is_pair(e)) {
    const auto a = al_head(e);
    return xa_scan_ffi_cb_spine(
      al_tail(e),
      al_if(al_is_pair(a), [&]() { return al_cons(a, stk); }, [&]() { return stk; })
    );
  } else {
    return xa_scan_has_ffi_cb_p(stk);
  }
}

/// Fast explicit-stack predicate testing whether any raw `(ffi-callback ...)` form occurs outside quoted data.
[[nodiscard]] AlVal xa_scan_has_ffi_cb_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(e))) {
      return xa_scan_has_ffi_cb_p(rem);
    } else {
      const auto hd = al_head(e);
      if (al_is_sym(hd)) {
        if (al_eq(hd, al_sym("quote")) || al_eq(hd, al_sym("__xa_vec_lit"))) {
          return xa_scan_has_ffi_cb_p(rem);
        } else if (al_eq(hd, al_sym("ffi-callback"))) {
          return true;
        } else {
          const auto s = al_str(hd);
          const auto n = al_len(s);
          if ((n > int64_t{0}) && al_truthy(xa_str_has_upper_p(s, int64_t{0}, n))) {
            const auto low = al_string_downcase(s);
            if (al_equal(low, "quote") || al_equal(low, "__xa_vec_lit")) {
              return xa_scan_has_ffi_cb_p(rem);
            } else if (al_equal(low, "ffi-callback")) {
              return true;
            } else {
              return xa_scan_ffi_cb_spine(al_tail(e), rem);
            }
          } else {
            return xa_scan_ffi_cb_spine(al_tail(e), rem);
          }
        }
      } else if (al_is_pair(hd)) {
        return xa_scan_ffi_cb_spine(al_tail(e), al_cons(hd, rem));
      } else {
        return xa_scan_ffi_cb_spine(al_tail(e), rem);
      }
    }
  }
}

/// Rewrites raw `(ffi-callback ...)` forms in the code of top-level form `f` into opaque `__xa_ffi_cb` forms,
/// returning `(new-form . callback-target-names)` (names nil when nothing was rewritten).
[[nodiscard]] AlVal xa_scan_cb_rewrite_top(auto f) {
  if (al_is_null(al_is_pair(f))) {
    return al_cons(f, nullptr);
  } else if ((al_eq(al_head(f), al_sym("defun")) || al_eq(al_head(f), al_sym("defun-local"))) &&
    al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f)))) {
    const auto bd = al_tail(al_tail(al_tail(f)));
    if (al_is_null(xa_scan_has_ffi_cb_p(bd))) {
      return al_cons(f, nullptr);
    } else {
      const auto r = xa_ffi_cb_rewrite_body(bd);
      if (al_is_null(al_tail(r))) {
        return al_cons(f, nullptr);
      } else {
        return al_cons(al_cons(al_head(f), al_cons(al_nth(int64_t{1}, f), al_cons(al_nth(int64_t{2}, f), al_head(r)))), al_tail(r));
      }
    }
  } else if (al_eq(al_head(f), al_sym("extern-c")) ||
    al_eq(al_head(f), al_sym("export-c")) ||
    al_eq(al_head(f), al_sym("export")) ||
    al_eq(al_head(f), al_sym("__xa_struct_meta")) ||
    al_eq(al_head(f), al_sym("__xa_type_meta")) ||
    al_eq(al_head(f), al_sym("__xa_data_meta")) ||
    al_eq(al_head(f), al_sym("__xa_newtype_meta")) ||
    al_eq(al_head(f), al_sym("__xa_mod_priv_meta")) ||
    al_eq(al_head(f), al_sym("__xa_std_begin")) ||
    al_eq(al_head(f), al_sym("__xa_std_end"))) {
    return al_cons(f, nullptr);
  } else if (al_eq(al_head(f), al_sym("__xa_mod_top"))) {
    return al_cons(f, nullptr);
  } else {
    if (al_is_null(xa_scan_has_ffi_cb_p(al_list(f)))) {
      return al_cons(f, nullptr);
    } else {
      const auto r = xa_ffi_cb_rewrite_body(al_list(f));
      if (al_is_null(al_tail(r))) {
        return al_cons(f, nullptr);
      } else {
        return al_cons(al_head(al_head(r)), al_tail(r));
      }
    }
  }
}

/// Records callback target functions as export roots (kept by tree shaking, excluded from closed-world rewrites)
/// and sets the `" ?ffi_cb_used"` marker in `stypes` so callback collection can skip callback-free modules.
[[nodiscard]] AlVal xa_scan_cb_note(auto afns, auto mod) {
  const auto v = al_tail(al_tail(al_tail(mod)));
  const auto mod1 = xa_cmod_with_v(mod, al_put(v, int64_t{16}, xa_rev_prepend(afns, al_at_c<16>(v))));
  const auto tt = xa_cmod_typtbl(mod1);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  return xa_cmod_set_typtbl(mod1, al_list(ft, xa_sb_put(" ?ffi_cb_used", true, st)));
}

/// Maps FFI parameter descriptors `((name . ffi-ty) ...)` into normalized gradual parameter types for `ftypes`.
[[nodiscard]] AlVal xa_scan_ffi_param_norms(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_scan_ffi_param_norms(
      al_tail(ps),
      al_cons(xa_ffi_type_to_alien_norm(al_tail(al_head(ps))), acc)
    );
  }
}

/// Parses and registers a top-level `(extern-c ...)` declaration in `xa-cmod`'s FFI list, `ftypes`, and `stypes`.
[[nodiscard]] AlVal xa_scan_extern_c(auto f, auto rem, auto mod) {
  const auto decl = xa_ffi_parse_extern(f);
  const auto anm = xa_ffi_ext_alien_name(decl);
  const auto ps = xa_ffi_ext_params(decl);
  const auto rty = xa_ffi_ext_ret(decl);
  const auto ffi0 = xa_cmod_ffi(mod);
  const auto exts0 = al_if(al_is_pair(ffi0), [&]() { return al_head(ffi0); }, [&]() { return nullptr; });
  const auto exps0 = al_if(al_is_pair(ffi0), [&]() { return al_tail(ffi0); }, [&]() { return nullptr; });
  const auto mod1 = xa_cmod_set_ffi(mod, al_cons(al_cons(decl, exts0), exps0));
  const auto pnorms = xa_scan_ffi_param_norms(ps, nullptr);
  const auto rnorm = xa_ffi_type_to_alien_norm(rty);
  const auto mod2 = xa_scan_record_fntype(anm, pnorms, rnorm, true, mod1);
  const auto tt = xa_cmod_typtbl(mod2);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  [[maybe_unused]] const auto _x_th_1 = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  [[maybe_unused]] const auto _x_th_2 = xa_sb_put(" ?has_extern_c", true, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_sb_put(al_cat(" ?extern_c:", anm), true, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_list(ft, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_cmod_set_typtbl(mod2, _x_th_4);
  return xa_scan_top_raw(rem, _x_th_5);
}

/// Parses and registers a top-level `(export-c ...)` declaration in `xa-cmod`'s FFI list and export roots.
[[nodiscard]] AlVal xa_scan_export_c(auto f, auto rem, auto mod) {
  const auto decl = xa_ffi_parse_export(f);
  const auto afn = xa_ffi_exp_alien_fn(decl);
  const auto ffi0 = xa_cmod_ffi(mod);
  const auto exts0 = al_if(al_is_pair(ffi0), [&]() { return al_head(ffi0); }, [&]() { return nullptr; });
  const auto exps0 = al_if(al_is_pair(ffi0), [&]() { return al_tail(ffi0); }, [&]() { return nullptr; });
  const auto mod1 = xa_cmod_set_ffi(mod, al_cons(exts0, al_cons(decl, exps0)));
  const auto v = al_tail(al_tail(al_tail(mod1)));
  const auto mod2 = xa_cmod_with_v(mod1, al_put(v, int64_t{16}, al_cons(afn, al_at_c<16>(v))));
  return xa_scan_top_raw(rem, mod2);
}

/// Maps each ADT variant's integer discriminant tag under `"datatag:<tag>"` in `stypes` for type inference.
[[nodiscard]] AlVal xa_scan_data_put_tags(auto vmeta, auto tkey, auto st) {
  if (al_is_null(vmeta)) {
    return st;
  } else {
    const auto tagk = al_nth(int64_t{1}, al_head(vmeta));
    return xa_scan_data_put_tags(
      al_tail(vmeta),
      tkey,
      xa_sb_put(al_cat("datatag:", al_str(tagk)), tkey, st)
    );
  }
}

/// Appends symbols from an `(export ...)` form into `xa-cmod`'s export list (slot 16).
[[nodiscard]] AlVal xa_scan_export(auto syms, auto rem, auto mod) {
  if (al_is_null(syms)) {
    return xa_scan_top_raw(rem, mod);
  } else {
    const auto sname = al_str(al_head(syms));
    const auto v = al_tail(al_tail(al_tail(mod)));
    const auto mod2 = xa_cmod_with_v(mod, al_put(v, int64_t{16}, al_cons(sname, al_at_c<16>(v))));
    return xa_scan_export(al_tail(syms), rem, mod2);
  }
}

/// Parses bare, typed `(x T)`, and refined `(x T pred)` `defun` parameters under an optional function `tpset`
/// into names, normalized types, preds, and raw types.
[[nodiscard]] AlVal xa_parse_typed_params_tp(auto ps, auto stypes, auto tpset, auto nacc, auto tacc, auto reqacc, auto rawacc, auto hastyp) {
  if (al_is_null(ps)) {
    return al_list(
      al_reverse(nacc),
      al_reverse(tacc),
      hastyp,
      al_reverse(reqacc),
      al_reverse(rawacc)
    );
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p)) {
      if (al_is_null(xa_asm_proper_list_p(p)) ||
        al_is_null(al_is_sym(al_head(p))) ||
        al_is_null(al_is_pair(al_tail(p)))) {
        throw std::runtime_error(al_str("Invalid parameter specification"));
      } else {
        const auto nm = al_head(p);
        const auto rawt = al_nth(int64_t{1}, p);
        [[maybe_unused]] const auto _vchk = xa_chk_not_values_type(rawt);
        const auto tp = xa_norm_type_val_in(rawt, stypes, true, tpset, true);
        const auto tl2 = al_tail(al_tail(p));
        if (al_is_null(tl2)) {
          return xa_parse_typed_params_tp(
            al_tail(ps),
            stypes,
            tpset,
            al_cons(nm, nacc),
            al_cons(tp, tacc),
            reqacc,
            al_cons(rawt, rawacc),
            al_or(hastyp, [&]() -> AlVal { return (!(al_equal(tp, int64_t{0}))); })
          );
        } else if (al_is_pair(tl2) && al_is_null(al_tail(tl2))) {
          return xa_parse_typed_params_tp(
            al_tail(ps),
            stypes,
            tpset,
            al_cons(nm, nacc),
            al_cons(tp, tacc),
            al_cons(al_head(tl2), reqacc),
            al_cons(rawt, rawacc),
            al_or(hastyp, [&]() -> AlVal { return (!(al_equal(tp, int64_t{0}))); })
          );
        } else {
          throw std::runtime_error(al_str("Invalid parameter specification"));
        }
      }
    } else if (al_truthy(xa_rest_marker_p(p))) {
      [[maybe_unused]] const auto _rok = xa_chk_rest_tail_type(al_tail(ps));
      return xa_parse_typed_params_tp(al_tail(ps), stypes, tpset, nacc, tacc, reqacc, rawacc, hastyp);
    } else {
      return xa_parse_typed_params_tp(
        al_tail(ps),
        stypes,
        tpset,
        al_cons(p, nacc),
        al_cons(int64_t{0}, tacc),
        reqacc,
        al_cons(nullptr, rawacc),
        hastyp
      );
    }
  }
}

/// Stores or clears a function's normalized `(param-types . ret-type)` signature in `xa-cmod`'s gradual type table.
[[nodiscard]] AlVal xa_scan_record_fntype(auto fname, auto ptypes, auto rtype, auto hastyp, auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  if (al_truthy(hastyp) || (!(al_equal(rtype, int64_t{0})))) {
    return xa_cmod_set_typtbl(mod, al_list(xa_sb_put(fname, al_cons(ptypes, rtype), ft), st));
  } else if ((!al_is_null(ft)) && (!(al_is_null(xa_sb_get(fname, ft))))) {
    return xa_cmod_set_typtbl(mod, al_list(xa_sb_put(fname, al_cons(ptypes, int64_t{0}), ft), st));
  } else {
    return mod;
  }
}

/// Records the 0-based `&rest` marker position of a variadic function under `" ?rest:<name>"` and marks
/// `" ?has_gen"` so its raw signature is kept and the precise checker drives its call sites, plus
/// `" ?has_rest"` so `xa-rest-any-p` lets every later `&rest` lookup run. A later non-variadic
/// redefinition of the same name clears the entry instead of leaving the stale one behind, so the
/// redefinition's call sites stop packing a rest list the new parameter list has no slot for.
[[nodiscard]] AlVal xa_scan_record_rest(auto fname, auto rawps, auto mod) {
  const auto ridx = xa_rest_marker_idx(rawps, int64_t{0});
  const auto tt = xa_cmod_typtbl(mod);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  if (ridx >= int64_t{0}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_sb_put(al_cat(" ?rest:", fname), ridx, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_sb_put(" ?has_gen", true, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_sb_put(" ?has_rest", true, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_list(ft, _x_th_4);
    return xa_cmod_set_typtbl(mod, _x_th_5);
  } else if (al_truthy(xa_rest_any_p(st)) && al_truthy(xa_sb_has_p(al_cat(" ?rest:", fname), st))) {
    return xa_cmod_set_typtbl(mod, al_list(ft, al_del(st, al_cat(" ?rest:", fname))));
  } else {
    return mod;
  }
}

/// True when a module's struct table may hold a `" ?rest:<name>"` entry: the scanner recorded a variadic
/// definition (`" ?has_rest"`) or an imported variadic sibling was registered (`" ?rest_ext"`). Without either,
/// the `&rest` lookups are skipped, so a module without `&rest` builds no `" ?rest:"` key strings at all.
[[nodiscard]] AlVal xa_rest_any_p(auto st) {
  return al_or(
    xa_sb_has_p(" ?has_rest", st),
    [&]() -> AlVal {
      return xa_sb_has_p(" ?rest_ext", st);
    }
  );
}

/// Records un-erased raw parameter/return types under `" ?gfn:<name>"` when the module defines generic structs, ADTs, or functions.
[[nodiscard]] AlVal xa_scan_record_raw_fntype(auto fname, auto rawptypes, auto rawrtype, auto hasret, auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  if (al_is_null(st) || al_is_null(xa_sb_get(" ?has_gen", st))) {
    return mod;
  } else {
    const auto nst = xa_sb_put(
      al_cat(" ?gfn:", fname),
      al_cons(rawptypes, al_if(al_truthy(hasret), [&]() { return rawrtype; }, [&]() { return nullptr; })),
      st
    );
    return xa_cmod_set_typtbl(mod, al_list(ft, nst));
  }
}

/// Records explicit function-level type parameters under `" ?gfntp:<name>"` and marks `" ?has_gen"` in `stypes`.
[[nodiscard]] AlVal xa_scan_record_fntparams(auto fname, auto fntparams, auto mod) {
  if (al_is_null(fntparams)) {
    return mod;
  } else {
    const auto tt = xa_cmod_typtbl(mod);
    const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
    [[maybe_unused]] const auto _x_th_1 = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
    [[maybe_unused]] const auto _x_th_2 = xa_sb_put(al_cat(" ?gfntp:", fname), fntparams, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_sb_put(" ?has_gen", true, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_list(ft, _x_th_3);
    return xa_cmod_set_typtbl(mod, _x_th_4);
  }
}

/// Extracts per-parameter uniqueness slots from a `defun` parameter list for affine ownership checking: a base string
/// for `!T`, `(bor . base)` for a `&T` borrow (Wave-T18), else nil.
[[nodiscard]] AlVal xa_parse_param_uniques(auto ps, auto uacc, auto hasu) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(uacc), hasu);
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) && al_is_pair(al_tail(p))) {
      const auto rawt = al_nth(int64_t{1}, p);
      const auto slot = xa_bor_param_slot(rawt);
      return xa_parse_param_uniques(
        al_tail(ps),
        al_cons(slot, uacc),
        al_or(hasu, [&]() -> AlVal { return (!al_is_null(slot)); })
      );
    } else {
      return xa_parse_param_uniques(al_tail(ps), al_cons(nullptr, uacc), hasu);
    }
  }
}

/// Records a function's uniqueness signature in `utbl` (marking `?has_uniq` when used) and its capability
/// spec in `fncaps`.
[[nodiscard]] AlVal xa_scan_record_fnmeta(auto fname, auto paramu, auto runiq, auto cspec, auto mod) {
  const auto haspu = al_head(paramu);
  const auto hasu = al_or(haspu, [&]() -> AlVal { return (!al_is_null(runiq)); });
  const auto uval = al_if(al_truthy(hasu), [&]() { return al_cons(al_tail(paramu), runiq); }, [&]() { return nullptr; });
  const auto ut0 = xa_sb_put(fname, uval, xa_cmod_utbl(mod));
  const auto low = al_string_downcase(fname);
  const auto ut1 = al_if(al_equal(low, fname), [&]() { return ut0; }, [&]() { return xa_sb_put(low, uval, ut0); });
  const auto ut2 = al_if(al_truthy(xa_sb_has_p(" ?saw_fnmeta", ut1)), [&]() { return ut1; }, [&]() { return xa_sb_put(" ?saw_fnmeta", true, ut1); });
  const auto ut3 = al_if((al_truthy(hasu) && al_is_null(xa_sb_has_p(" ?has_uniq", ut2))), [&]() { return xa_sb_put(" ?has_uniq", true, ut2); }, [&]() { return ut2; });
  const auto ut4 = al_if(al_truthy(haspu), [&]() { return xa_sb_put(" ?uq_pfns", al_cons(fname, xa_sb_get_val(" ?uq_pfns", ut3)), ut3); }, [&]() { return ut3; });
  const auto mod1 = xa_cmod_set_utbl(mod, ut4);
  return xa_cmod_set_fncaps(mod1, xa_sb_put(fname, cspec, xa_cmod_fncaps(mod1)));
}

/// The inferred type describes the primary value independently of its arity.
/// Returns the declared multi-value return count for a function from `cflags` slot 5, or nil if single/undeclared.
[[nodiscard]] AlVal xa_cmod_declared_retcnt(auto fname, auto mod) {
  return xa_sb_get_val(fname, xa_nth_safe(int64_t{5}, xa_cmod_cflags(mod)));
}

/// Explicit-stack validator checking that every `(fn (A ...) R eff)` and effect-list type argument inside `stk`
/// only references effect variables declared in `effset`.
[[nodiscard]] AlVal xa_validate_fn_type_effs(auto stk, auto effset) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(x) && al_truthy(xa_asm_proper_list_p(x)) && al_is_sym(al_head(x))) {
      const auto hs = al_string_downcase(al_str(al_head(x)));
      const auto args = al_tail(x);
      if (al_equal(hs, "fn") &&
        al_equal(xa_list_len(args), int64_t{3}) &&
        al_truthy(xa_asm_proper_list_p(al_head(args)))) {
        [[maybe_unused]] const auto _eok = xa_parse_fn_type_eff(al_nth(int64_t{2}, args), effset, true);
        return xa_validate_fn_type_effs(
          xa_rev_prepend(al_head(args), al_cons(al_nth(int64_t{1}, args), rem)),
          effset
        );
      } else if (al_equal(hs, "fn") &&
        al_equal(xa_list_len(args), int64_t{2}) &&
        al_truthy(xa_asm_proper_list_p(al_head(args)))) {
        return xa_validate_fn_type_effs(
          xa_rev_prepend(al_head(args), al_cons(al_nth(int64_t{1}, args), rem)),
          effset
        );
      } else if (al_truthy(xa_eff_list_targ_p(x))) {
        [[maybe_unused]] const auto _eok = xa_parse_fn_type_eff(x, effset, true);
        return xa_validate_fn_type_effs(rem, effset);
      } else {
        return xa_validate_fn_type_effs(xa_rev_prepend(args, rem), effset);
      }
    } else {
      const auto ev = xa_eff_token_name(x);
      if (al_is_str(ev) && (al_is_null(effset) || al_is_null(xa_sb_has_p(ev, effset)))) {
        throw std::runtime_error(al_str(al_cat("Capability error: undeclared effect variable !", ev)));
      } else {
        return xa_validate_fn_type_effs(rem, effset);
      }
    }
  }
}

/// Validates that a `struct`/`data`/`type` body only mentions effect variables its header declares,
/// rejecting a stray `!e` in a field, variant, or alias type with the same error a `def` signature raises.
[[nodiscard]] AlVal xa_validate_tdecl_effs(auto rawts, auto effparams) {
  return xa_validate_fn_type_effs(
    rawts,
    al_if(al_is_null(effparams), [&]() { return nullptr; }, [&]() { return xa_str_list_to_avl(effparams, nullptr); })
  );
}

/// Records function-level effect parameters (` ?gfneff:`) and declared effect-var caps (` ?fneffdecl:`) in `stypes`.
[[nodiscard]] AlVal xa_scan_record_fneff(auto fname, auto fneffparams, auto fneffdecl, auto mod) {
  if (al_is_null(fneffparams) && al_is_null(fneffdecl)) {
    return mod;
  } else {
    const auto tt = xa_cmod_typtbl(mod);
    const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
    const auto st0 = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
    const auto st1 = al_if(al_is_null(fneffparams), [&]() { return st0; }, [&]() { return xa_sb_put(" ?has_gen", true, xa_sb_put(al_cat(" ?gfneff:", fname), fneffparams, st0)); });
    const auto st2 = [&]() -> AlVal {
      if (al_is_null(fneffdecl)) {
        return st1;
      } else {
        return xa_sb_put(
          " ?has_fneffdecl",
          true,
          xa_sb_put(al_cat(" ?fneffdecl:", fname), fneffdecl, st1)
        );
      }
    }();
    return xa_cmod_set_typtbl(mod, al_list(ft, st2));
  }
}

/// Records raw parameter and return type annotations under `" ?ffi_raw:<name>"` in `stypes` for exact `export-c` checking.
[[nodiscard]] AlVal xa_scan_record_ffi_raw_fntype(auto fname, auto rawptypes, auto rawrtype, auto hasret, auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  [[maybe_unused]] const auto _x_th_1 = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  [[maybe_unused]] const auto _x_th_2 = xa_sb_put(
    al_cat(" ?ffi_raw:", fname),
    al_cons(rawptypes, al_if(al_truthy(hasret), [&]() { return rawrtype; }, [&]() { return nullptr; })),
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = al_list(ft, _x_th_2);
  return xa_cmod_set_typtbl(mod, _x_th_3);
}

/// Records a function's declared `values` return arity in `cflags` slot 5 while preserving slots 6..9 (`no-tc`, `pend`, `strict-tc`, `mt-opts`) and slot 11.
[[nodiscard]] AlVal xa_scan_record_declared_retcnt(auto fname, auto hasret, auto rawret, auto mod) {
  const auto cf = xa_cmod_cflags(mod);
  const auto declared = xa_nth_safe(int64_t{5}, cf);
  const auto pend = xa_nth_safe(int64_t{7}, cf);
  const auto strict = xa_nth_safe(int64_t{8}, cf);
  const auto mt = xa_nth_safe(int64_t{9}, cf);
  if (al_is_null(hasret) && (!(al_truthy(xa_sb_has_p(fname, declared))))) {
    return mod;
  } else {
    const auto arity = al_if(al_truthy(hasret), [&]() { return xa_air_l_ret_count_from_type(rawret); }, [&]() { return nullptr; });
    const auto updated = xa_sb_put(fname, arity, declared);
    const auto ncf = [&]() -> AlVal {
      if (!al_is_null(mt)) {
        return al_list(
          xa_nth_safe(int64_t{0}, cf),
          xa_nth_safe(int64_t{1}, cf),
          xa_nth_safe(int64_t{2}, cf),
          xa_nth_safe(int64_t{3}, cf),
          nullptr,
          updated,
          xa_nth_safe(int64_t{6}, cf),
          pend,
          strict,
          mt
        );
      } else if (!al_is_null(strict)) {
        return al_list(
          xa_nth_safe(int64_t{0}, cf),
          xa_nth_safe(int64_t{1}, cf),
          xa_nth_safe(int64_t{2}, cf),
          xa_nth_safe(int64_t{3}, cf),
          nullptr,
          updated,
          xa_nth_safe(int64_t{6}, cf),
          pend,
          strict
        );
      } else if (!al_is_null(pend)) {
        return al_list(
          xa_nth_safe(int64_t{0}, cf),
          xa_nth_safe(int64_t{1}, cf),
          xa_nth_safe(int64_t{2}, cf),
          xa_nth_safe(int64_t{3}, cf),
          nullptr,
          updated,
          xa_nth_safe(int64_t{6}, cf),
          pend
        );
      } else {
        return al_list(
          xa_nth_safe(int64_t{0}, cf),
          xa_nth_safe(int64_t{1}, cf),
          xa_nth_safe(int64_t{2}, cf),
          xa_nth_safe(int64_t{3}, cf),
          nullptr,
          updated,
          xa_nth_safe(int64_t{6}, cf)
        );
      }
    }();
    return xa_cmod_set_cflags(mod, xa_cflags_keep11(ncf, cf));
  }
}

/// Records or clears a deferred multi-value `ensures` contract spec in `cflags` slot 7 while preserving slots 8..9 (`strict-tc`, `mt-opts`) and slot 11.
[[nodiscard]] AlVal xa_scan_record_pending_contract(auto fname, auto spec, auto mod) {
  const auto cf = xa_cmod_cflags(mod);
  const auto pend = xa_nth_safe(int64_t{7}, cf);
  const auto strict = xa_nth_safe(int64_t{8}, cf);
  const auto mt = xa_nth_safe(int64_t{9}, cf);
  if (al_is_null(spec) && (al_is_null(pend) || (!(al_truthy(xa_sb_has_p(fname, pend)))))) {
    return mod;
  } else {
    const auto updated = xa_sb_put(fname, spec, pend);
    return xa_cmod_set_cflags(
      mod,
      xa_cflags_keep11(
        [&]() -> AlVal {
          if (!al_is_null(mt)) {
            return al_list(
              xa_nth_safe(int64_t{0}, cf),
              xa_nth_safe(int64_t{1}, cf),
              xa_nth_safe(int64_t{2}, cf),
              xa_nth_safe(int64_t{3}, cf),
              xa_nth_safe(int64_t{4}, cf),
              xa_nth_safe(int64_t{5}, cf),
              xa_nth_safe(int64_t{6}, cf),
              updated,
              strict,
              mt
            );
          } else if (!al_is_null(strict)) {
            return al_list(
              xa_nth_safe(int64_t{0}, cf),
              xa_nth_safe(int64_t{1}, cf),
              xa_nth_safe(int64_t{2}, cf),
              xa_nth_safe(int64_t{3}, cf),
              xa_nth_safe(int64_t{4}, cf),
              xa_nth_safe(int64_t{5}, cf),
              xa_nth_safe(int64_t{6}, cf),
              updated,
              strict
            );
          } else {
            return al_list(
              xa_nth_safe(int64_t{0}, cf),
              xa_nth_safe(int64_t{1}, cf),
              xa_nth_safe(int64_t{2}, cf),
              xa_nth_safe(int64_t{3}, cf),
              xa_nth_safe(int64_t{4}, cf),
              xa_nth_safe(int64_t{5}, cf),
              xa_nth_safe(int64_t{6}, cf),
              updated
            );
          }
        }(),
        cf
      )
    );
  }
}

/// Builds AIR return-arity definition records from scanned module functions for deferred multi-value contract wrapping.
[[nodiscard]] AlVal xa_contract_retcnt_defs(auto names, auto funs, auto declarations, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto name = al_head(names);
    const auto fn = xa_sb_get_val(name, funs);
    const auto body = al_nth(int64_t{3}, fn);
    const auto extern_p = al_is_null(body);
    const auto params = xa_be_leaf_sp_ty_list(al_nth(int64_t{2}, fn), nullptr);
    const auto scalar_p = al_equal(xa_sb_get_val(name, declarations), int64_t{1});
    const auto arity = ((al_truthy(extern_p) && (!al_truthy(scalar_p))) ? int64_t{-1} : int64_t{1});
    const auto item = al_list(
      name,
      nullptr,
      arity,
      int64_t{0},
      body,
      nullptr,
      nullptr,
      nullptr,
      al_or(extern_p, [&]() -> AlVal { return scalar_p; }),
      params
    );
    return xa_contract_retcnt_defs(al_tail(names), funs, declarations, al_cons(item, acc));
  }
}

/// Wrap deferred `ensures` after all ownership signatures and return counts are known.
[[nodiscard]] AlVal xa_wrap_pending_contracts_loop(auto names, auto pend, auto counts, auto declarations, auto state, auto funs) {
  if (al_is_null(names)) {
    return funs;
  } else {
    const auto fname = al_head(names);
    const auto spec = xa_sb_get_val(fname, pend);
    if (al_is_null(spec)) {
      return xa_wrap_pending_contracts_loop(al_tail(names), pend, counts, declarations, state, funs);
    } else {
      const auto frec = xa_sb_get_val(fname, funs);
      const auto params = al_nth(int64_t{2}, frec);
      const auto real_body = al_nth(int64_t{3}, frec);
      const auto decl = xa_sb_get_val(fname, declarations);
      const auto inf_rc = xa_air_l_retcnt_capacity(xa_air_l_infer_fn_retcnt(real_body, xa_be_leaf_sp_ty_list(params, nullptr), counts));
      const auto retcnt = [&]() -> AlVal {
        if (al_equal(decl, int64_t{1})) {
          return int64_t{1};
        } else if ((!al_is_null(decl)) && (decl > inf_rc)) {
          return decl;
        } else {
          return inf_rc;
        }
      }();
      const auto enss = al_nth(int64_t{1}, spec);
      const auto results = xa_contract_result_names(
        al_if((retcnt > int64_t{8}), [&]() { return int64_t{8}; }, [&]() { return retcnt; }),
        int64_t{0},
        nullptr
      );
      const auto copies = xa_cc_copy_binds(
        fname,
        params,
        al_nth(int64_t{3}, spec),
        enss,
        real_body,
        results,
        state
      );
      const auto wbody = xa_wrap_contracts_mv_uq(
        fname,
        al_nth(int64_t{0}, spec),
        enss,
        al_nth(int64_t{2}, spec),
        real_body,
        retcnt,
        copies,
        al_nth(int64_t{4}, spec)
      );
      const auto nfrec = al_list(al_nth(int64_t{0}, frec), al_nth(int64_t{1}, frec), params, wbody);
      return xa_wrap_pending_contracts_loop(
        al_tail(names),
        pend,
        counts,
        declarations,
        state,
        xa_sb_put(fname, nfrec, funs)
      );
    }
  }
}

/// Wraps deferred `ensures` contracts once all module functions and return declarations are scanned, clearing slot 7 and preserving slot 8 (`strict-tc`) and slot 11.
[[nodiscard]] AlVal xa_scan_finish_pending_contracts(auto mod) {
  const auto cf = xa_cmod_cflags(mod);
  const auto pend = xa_nth_safe(int64_t{7}, cf);
  const auto strict = xa_nth_safe(int64_t{8}, cf);
  if (al_is_null(pend)) {
    return mod;
  } else {
    const auto funs = xa_cmod_xcmfuns(mod);
    const auto names = xa_cmod_xcmfunord(mod);
    const auto declarations = xa_nth_safe(int64_t{5}, cf);
    const auto defs = xa_contract_retcnt_defs(names, funs, declarations, nullptr);
    const auto seed = xa_air_l_fnsigs_to_retmap_defs(defs, AlMap{});
    const auto counts = xa_air_l_retcnt_fp_loop(defs, seed, al_fx_add(xa_list_len(defs), int64_t{2}));
    const auto globs = xa_cmod_xcmglobs(mod);
    const auto utbl = xa_uq_build_tbl(funs, xa_cmod_utbl(mod), globs);
    const auto stypes = al_nth(int64_t{1}, xa_cmod_typtbl(mod));
    const auto nfuns = xa_wrap_pending_contracts_loop(
      names,
      pend,
      counts,
      declarations,
      al_list(funs, utbl, globs, stypes),
      funs
    );
    const auto v = al_tail(al_tail(al_tail(mod)));
    const auto mod1 = xa_cmod_with_v(mod, al_put(v, int64_t{0}, nfuns));
    return xa_cmod_set_cflags(
      mod1,
      xa_cflags_keep11(
        [&]() -> AlVal {
          if (!al_is_null(strict)) {
            return al_list(
              xa_nth_safe(int64_t{0}, cf),
              xa_nth_safe(int64_t{1}, cf),
              xa_nth_safe(int64_t{2}, cf),
              xa_nth_safe(int64_t{3}, cf),
              xa_nth_safe(int64_t{4}, cf),
              declarations,
              xa_nth_safe(int64_t{6}, cf),
              nullptr,
              strict
            );
          } else {
            return al_list(
              xa_nth_safe(int64_t{0}, cf),
              xa_nth_safe(int64_t{1}, cf),
              xa_nth_safe(int64_t{2}, cf),
              xa_nth_safe(int64_t{3}, cf),
              xa_nth_safe(int64_t{4}, cf),
              declarations,
              xa_nth_safe(int64_t{6}, cf)
            );
          }
        }(),
        cf
      )
    );
  }
}

/// Records pre-`-O2` compiler-generated raw-i64 struct accessors and constructors/updaters in `stypes` so
/// downstream `-O2` body rewrites on user wrapper functions never drop 61-bit `i64` runtime guards.
[[nodiscard]] AlVal xa_scan_record_raw_i64_fn(auto fname, auto body, auto rtype, auto mod) {
  const auto isref = xa_typ_body_is_raw_i64_ref_p(body);
  const auto isctor = al_and(
    (!al_truthy(isref)),
    [&]() -> AlVal {
      return al_and(
        xa_typ_struct_all_i64_p(rtype, mod),
        [&]() -> AlVal {
          return xa_typ_body_is_raw_i64_ctor_p(body);
        }
      );
    }
  );
  const auto tt = xa_cmod_typtbl(mod);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto st0 = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  const auto rk = al_cat(" ?ri64ref:", fname);
  const auto ck = al_cat(" ?ri64ctor:", fname);
  if (al_truthy(isref) || al_truthy(isctor)) {
    [[maybe_unused]] const auto _x_th_1 = st0;
    [[maybe_unused]] const auto _x_th_2 = xa_sb_put(" ?ri64_tracked", true, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_sb_put(
      rk,
      al_if(al_truthy(isref), [&]() { return true; }, [&]() { return nullptr; }),
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_sb_put(
      ck,
      al_if(al_truthy(isctor), [&]() { return true; }, [&]() { return nullptr; }),
      _x_th_3
    );
    [[maybe_unused]] const auto _x_th_5 = al_list(ft, _x_th_4);
    return xa_cmod_set_typtbl(mod, _x_th_5);
  } else if ((!al_is_null(st0)) && (al_truthy(xa_sb_has_p(rk, st0)) || al_truthy(xa_sb_has_p(ck, st0)))) {
    const auto st1 = al_if(al_truthy(xa_sb_has_p(rk, st0)), [&]() { return xa_sb_put(rk, nullptr, st0); }, [&]() { return st0; });
    const auto st2 = al_if(al_truthy(xa_sb_has_p(ck, st1)), [&]() { return xa_sb_put(ck, nullptr, st1); }, [&]() { return st1; });
    return xa_cmod_set_typtbl(mod, al_list(ft, st2));
  } else {
    return mod;
  }
}

/// Register a function after validating its name, parameters, contracts, and capabilities.
[[nodiscard]] AlVal xa_scan_defun(auto f, auto isloc, auto rem, auto mod) {
  const auto hdr = al_nth(int64_t{1}, f);
  const auto isgenfn = al_is_pair(hdr);
  const auto hinfo = al_if(al_truthy(isgenfn), [&]() { return xa_parse_fn_hdr(hdr, "Function error"); }, [&]() { return nullptr; });
  const auto fname = al_if(al_truthy(isgenfn), [&]() { return al_str(al_head(hdr)); }, [&]() { return al_str(hdr); });
  [[maybe_unused]] const auto _fok = [&]() -> AlVal {
    if ((al_len(fname) == int64_t{12}) && al_equal(al_string_downcase(fname), "ffi-callback")) {
      throw std::runtime_error(al_str("Cannot define ffi-callback: it is a reserved form"));
    } else {
      return true;
    }
  }();
  const auto fntparams = al_if(al_truthy(isgenfn), [&]() { return al_nth(int64_t{2}, hinfo); }, [&]() { return nullptr; });
  const auto fneffparams = al_if(al_truthy(isgenfn), [&]() { return al_nth(int64_t{3}, hinfo); }, [&]() { return nullptr; });
  const auto fntpset = al_if(al_is_null(fntparams), [&]() { return nullptr; }, [&]() { return xa_str_list_to_avl(fntparams, nullptr); });
  const auto fneffset = al_if(al_is_null(fneffparams), [&]() { return nullptr; }, [&]() { return xa_str_list_to_avl(fneffparams, nullptr); });
  [[maybe_unused]] const auto _sbok = [&]() -> AlVal {
    if (al_truthy(xa_cmod_sandbox_p(mod))) {
      const auto low = al_string_downcase(fname);
      if ((al_len(low) >= int64_t{5}) && al_equal(al_sub(low, int64_t{0}, int64_t{5}), "__xa_")) {
        throw std::runtime_error(al_str("Sandbox forbids redefining stdlib/internal functions"));
      } else if ((al_len(low) >= int64_t{7}) &&
        (al_equal(al_sub(low, int64_t{0}, int64_t{7}), "xa-std-") ||
          ((al_len(low) >= int64_t{8}) && al_equal(al_sub(low, int64_t{0}, int64_t{8}), "xa-pvec-"))) &&
        (!(al_is_null(xa_sb_get(fname, xa_cmod_xcmfuns(mod)))))) {
        throw std::runtime_error(al_str("Sandbox forbids redefining stdlib/internal functions"));
      } else {
        return true;
      }
    } else {
      return true;
    }
  }();
  const auto tt0 = xa_cmod_typtbl(mod);
  const auto stypes = al_if(al_is_null(tt0), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt0)); });
  const auto pr = xa_parse_typed_params_tp(
    al_nth(int64_t{2}, f),
    stypes,
    fntpset,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto pu = xa_parse_param_uniques(al_nth(int64_t{2}, f), nullptr, nullptr);
  const auto params = al_head(pr);
  const auto ptypes = al_nth(int64_t{1}, pr);
  const auto hastyp = al_nth(int64_t{2}, pr);
  const auto preqs = al_nth(int64_t{3}, pr);
  const auto rawptypes = al_nth(int64_t{4}, pr);
  const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
  const auto retsp = al_if(al_truthy(al_head(sig)), [&]() { return xa_split_ret_refinement_tp(al_nth(int64_t{1}, sig), stypes, true, fntpset); }, [&]() { return al_cons(nullptr, nullptr); });
  const auto rawret = al_head(retsp);
  const auto retpred = al_tail(retsp);
  const auto rtype = al_if(al_truthy(al_head(sig)), [&]() { return xa_norm_type_val_in(rawret, stypes, true, fntpset, true); }, [&]() { return int64_t{0}; });
  [[maybe_unused]] const auto _lin = xa_vlin_check_signature(params, ptypes, rtype, rawptypes, rawret);
  [[maybe_unused]] const auto _effok = [&]() -> AlVal {
    if (al_truthy(hastyp) ||
      al_truthy(al_head(sig)) ||
      al_truthy(xa_air_l_has_nonnil_p(rawptypes))) {
      return xa_validate_fn_type_effs(
        al_if(al_truthy(al_head(sig)), [&]() { return al_cons(rawret, rawptypes); }, [&]() { return rawptypes; }),
        fneffset
      );
    } else {
      return true;
    }
  }();
  const auto runiq = al_if((al_truthy(al_head(sig)) && al_truthy(xa_type_is_unique_p(rawret))), [&]() { return xa_type_unique_base(rawret); }, [&]() { return nullptr; });
  [[maybe_unused]] const auto _bret = al_if(al_truthy(al_head(sig)), [&]() { return xa_bor_chk_not_here(rawret); }, [&]() { return true; });
  const auto cres = al_if(al_truthy(al_nth(int64_t{2}, sig)), [&]() { return xa_parse_fn_cap_spec_in(al_nth(int64_t{3}, sig), fneffset); }, [&]() { return nullptr; });
  const auto cspec = al_if(al_is_null(cres), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, cres); });
  const auto fneffdecl = al_if(al_is_null(cres), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, cres); });
  const auto cr = xa_split_defun_contracts(al_nth(int64_t{4}, sig), nullptr, nullptr, nullptr);
  const auto ccp = xa_cmod_contracts_p(mod);
  const auto reqs = xa_ref_lower_assert_list(xa_append_fast(preqs, al_head(cr)), ccp, nullptr);
  const auto enss = xa_ref_lower_assert_list(
    al_if(al_is_null(retpred), [&]() { return al_nth(int64_t{1}, cr); }, [&]() { return al_cons(retpred, al_nth(int64_t{1}, cr)); }),
    ccp,
    nullptr
  );
  const auto decs = xa_ref_lower_assert_list(al_nth(int64_t{2}, cr), ccp, nullptr);
  const auto real_body = xa_ref_lower_asserts(al_nth(int64_t{3}, cr), ccp);
  const auto hascon = ((!al_is_null(reqs)) || (!al_is_null(enss)) || (!al_is_null(decs)));
  const auto decl_rc = al_if(al_truthy(al_head(sig)), [&]() { return xa_air_l_ret_count_from_type(rawret); }, [&]() { return nullptr; });
  const auto puniq = al_if(al_truthy(al_tail(pu)), [&]() { return al_head(pu); }, [&]() { return nullptr; });
  const auto defer_ens = al_and(
    xa_cmod_contracts_p(mod),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(enss)),
        [&]() -> AlVal {
          return al_or(puniq, [&]() -> AlVal { return (!(al_equal(decl_rc, int64_t{1}))); });
        }
      );
    }
  );
  const auto body = al_if((al_truthy(xa_cmod_contracts_p(mod)) && al_truthy(hascon) && al_is_null(defer_ens)), [&]() { return xa_wrap_contracts_mv_uq(fname, reqs, enss, decs, real_body, int64_t{1}, nullptr, runiq); }, [&]() { return real_body; });
  const auto arity = al_if((xa_rest_marker_idx(params, int64_t{0}) < int64_t{0}), [&]() { return xa_list_len(params); }, [&]() { return int64_t{-1}; });
  const auto v0 = al_tail(al_tail(al_tail(mod)));
  const auto isnew = al_is_null(xa_sb_get(fname, al_at_c<0>(v0)));
  const auto nlocs = xa_scan_defun_locflag(fname, isloc, al_at_c<15>(v0));
  const auto mod0a0 = xa_cmod_with_v(mod, al_put(v0, int64_t{15}, nlocs));
  const auto mod0a = al_if((al_is_null(isnew) || al_truthy(hastyp) || (!(al_equal(rtype, int64_t{0})))), [&]() { return xa_scan_record_fntype(fname, ptypes, rtype, hastyp, mod0a0); }, [&]() { return mod0a0; });
  const auto mod0r = al_if((al_truthy(isnew) && al_equal(rtype, int64_t{0})), [&]() { return mod0a; }, [&]() { return xa_scan_record_raw_i64_fn(fname, real_body, rtype, mod0a); });
  const auto mod0gt = al_if((al_truthy(isnew) && al_is_null(fntparams)), [&]() { return mod0r; }, [&]() { return xa_scan_record_fntparams(fname, fntparams, mod0r); });
  const auto mod0g = al_if((al_truthy(isnew) && al_is_null(fneffparams) && al_is_null(fneffdecl)), [&]() { return mod0gt; }, [&]() { return xa_scan_record_fneff(fname, fneffparams, fneffdecl, mod0gt); });
  const auto mod0gr = xa_scan_record_rest(fname, al_nth(int64_t{2}, f), mod0g);
  const auto mod0b = xa_scan_record_raw_fntype(fname, rawptypes, rawret, al_head(sig), mod0gr);
  const auto mod0f = al_if((al_truthy(hastyp) || al_truthy(al_head(sig))), [&]() { return xa_scan_record_ffi_raw_fntype(fname, rawptypes, rawret, al_head(sig), mod0b); }, [&]() { return mod0b; });
  const auto mod0t = al_if((al_truthy(isnew) && al_is_null(al_head(sig))), [&]() { return mod0f; }, [&]() { return xa_scan_record_declared_retcnt(fname, al_head(sig), rawret, mod0f); });
  const auto mod0p = [&]() -> AlVal {
    if (al_truthy(isnew) && al_is_null(defer_ens)) {
      return mod0t;
    } else {
      return xa_scan_record_pending_contract(
        fname,
        al_if(al_truthy(defer_ens), [&]() { return al_list(reqs, enss, decs, puniq, runiq); }, [&]() { return nullptr; }),
        mod0t
      );
    }
  }();
  const auto mod0 = xa_scan_record_fnmeta(fname, al_cons(al_tail(pu), al_head(pu)), runiq, cspec, mod0p);
  const auto hit = xa_sb_get(fname, xa_cmod_xcmfuns(mod0));
  if (al_is_null(al_is_null(hit))) {
    return xa_scan_defun_update(fname, al_tail(hit), arity, params, body, rem, mod0);
  } else {
    const auto pair = xa_cmod_next_id(mod0);
    const auto fid = al_head(pair);
    const auto mod2 = al_tail(pair);
    const auto rec = al_list(fid, arity, params, body);
    const auto v2 = al_tail(al_tail(al_tail(mod2)));
    const auto nfuns = xa_sb_put(fname, rec, al_at_c<0>(v2));
    [[maybe_unused]] const auto _x_th_1 = int64_t{1};
    [[maybe_unused]] const auto _x_th_2 = al_at(v2, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(fname, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_put(al_put(v2, int64_t{0}, nfuns), int64_t{1}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_cmod_with_v(mod2, _x_th_4);
    return xa_scan_top_raw(rem, _x_th_5);
  }
}

/// Updates the module's local-function visibility table (`xcmlocals`) for `defun` vs `defun-local`.
[[nodiscard]] AlVal xa_scan_defun_locflag(auto fname, auto isloc, auto locs) {
  if (al_truthy(isloc)) {
    return xa_sb_put(fname, true, locs);
  } else {
    return xa_sb_put(fname, nullptr, locs);
  }
}

/// Updates an already-registered function's arity, params, and body in place while preserving its assigned function id.
[[nodiscard]] AlVal xa_scan_defun_update(auto fname, auto oldrec, auto arity, auto params, auto body, auto rem, auto mod) {
  const auto fid = al_head(oldrec);
  const auto rec = al_list(fid, arity, params, body);
  const auto v = al_tail(al_tail(al_tail(mod)));
  [[maybe_unused]] const auto _x_th_1 = int64_t{0};
  [[maybe_unused]] const auto _x_th_2 = al_at(v, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_sb_put(fname, rec, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_put(v, int64_t{0}, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_cmod_with_v(mod, _x_th_4);
  return xa_scan_top_raw(rem, _x_th_5);
}

/// Rejects `defvar` during top-level scanning because Alien enforces strict purity.
[[nodiscard]] AlVal xa_scan_defvar([[maybe_unused]] auto f, [[maybe_unused]] auto rem, [[maybe_unused]] auto mod) {
  throw std::runtime_error(al_str("Pure error: Alien is strictly pure; defvar is not supported"));
}

/// Inserts a list of symbols (by string name) into a lexical-binding AVL set.
[[nodiscard]] AlVal xa_sym_set_add_list(auto syms, auto set) {
  if (al_is_null(syms)) {
    return set;
  } else {
    const auto nm = al_str(al_head(syms));
    return xa_sym_set_add_list(al_tail(syms), xa_avl_put(nm, true, set));
  }
}

/// Extracts the ordered list of variable symbols from a `let`/`let*` binding list.
[[nodiscard]] AlVal xa_let_bind_names(auto bnds, auto acc) {
  if (al_is_null(bnds)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(bnds);
    return xa_let_bind_names(al_tail(bnds), al_cons(al_head(b), acc));
  }
}

/// Pushes expressions paired with their active lexical bound-var set onto an explicit analysis stack.
[[nodiscard]] AlVal xa_push_exprs_with(auto bnd, auto stk, auto xs) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    const auto item = al_cons(al_head(xs), bnd);
    return xa_push_exprs_with(bnd, al_cons(item, stk), al_tail(xs));
  }
}

/// Pushes `let` initializer RHS expressions paired with the outer lexical scope onto an analysis stack.
[[nodiscard]] AlVal xa_push_let_rhss(auto bnds, auto bnd, auto stk) {
  if (al_is_null(bnds)) {
    return stk;
  } else {
    const auto b = al_head(bnds);
    const auto item = al_cons(al_nth(int64_t{1}, b), bnd);
    return xa_push_let_rhss(al_tail(bnds), bnd, al_cons(item, stk));
  }
}

/// Pushes `let*` initializer RHSs with incrementally extended lexical scope and returns `(final-bnd . stack)`.
[[nodiscard]] AlVal xa_push_letstar(auto bnds, auto bnd, auto stk) {
  if (al_is_null(bnds)) {
    return al_cons(bnd, stk);
  } else {
    const auto b = al_head(bnds);
    const auto item = al_cons(al_nth(int64_t{1}, b), bnd);
    const auto nbnd = xa_avl_put(al_str(al_head(b)), true, bnd);
    return xa_push_letstar(al_tail(bnds), nbnd, al_cons(item, stk));
  }
}

/// Pushes all test and body expressions of `cond` clauses onto an analysis stack under `bnd`.
[[nodiscard]] AlVal xa_push_cond_clauses(auto cls, auto bnd, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    [[maybe_unused]] const auto _x_th_1 = cls;
    [[maybe_unused]] const auto _x_th_2 = al_head(_x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_push_exprs_with(bnd, stk, _x_th_2);
    return xa_push_cond_clauses(al_tail(cls), bnd, _x_th_3);
  }
}

/// Explicit-stack free-variable collector returning `(free-set . ordered-free-names)` for closure capture analysis.
[[nodiscard]] AlVal xa_free_vars_loop(auto stk, auto outer, auto fset, auto forder) {
  if (al_is_null(stk)) {
    return al_cons(fset, al_reverse(forder));
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_head(top);
    const auto bnd = al_tail(top);
    if (al_is_sym(expr)) {
      return xa_free_var_sym(al_str(expr), bnd, rem, outer, fset, forder);
    } else if (al_is_null(al_is_pair(expr))) {
      return xa_free_vars_loop(rem, outer, fset, forder);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_sym(hd)) {
        return xa_free_var_form(al_str(hd), args, bnd, rem, outer, fset, forder);
      } else {
        const auto s1 = xa_push_exprs_with(bnd, rem, expr);
        return xa_free_vars_loop(s1, outer, fset, forder);
      }
    }
  }
}

/// Records a symbol as free if unbound locally (ignoring unshadowed `t`/`nil` constants) and not yet collected.
[[nodiscard]] AlVal xa_free_var_sym(auto nm, auto bnd, auto rem, auto outer, auto fset, auto forder) {
  if (al_is_null(al_is_null(xa_sb_has_p(nm, bnd)))) {
    return xa_free_vars_loop(rem, outer, fset, forder);
  } else if ((al_equal(nm, "t") || al_equal(nm, "nil")) && al_is_null(xa_sb_has_p(nm, outer))) {
    return xa_free_vars_loop(rem, outer, fset, forder);
  } else if (al_is_null(al_is_null(xa_sb_has_p(nm, fset)))) {
    return xa_free_vars_loop(rem, outer, fset, forder);
  } else {
    const auto nfset = xa_avl_put(nm, true, fset);
    return xa_free_vars_loop(rem, outer, nfset, al_cons(nm, forder));
  }
}

/// Pushes `case` clause bodies onto the free-variable analysis stack while skipping literal keys.
[[nodiscard]] AlVal xa_push_case_clauses(auto cls, auto bnd, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    [[maybe_unused]] const auto _x_th_1 = cls;
    [[maybe_unused]] const auto _x_th_2 = al_head(_x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_tail(_x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_push_exprs_with(bnd, stk, _x_th_3);
    return xa_push_case_clauses(al_tail(cls), bnd, _x_th_4);
  }
}

/// Special-form dispatcher for explicit-stack free-variable analysis across `let*`, `mv-let`, `lambda`,
/// `case`, and calls.
[[nodiscard]] AlVal xa_free_var_form(auto hname, auto args, auto bnd, auto rem, auto outer, auto fset, auto forder) {
  if (al_equal(hname, "quote") || al_equal(hname, "__xa_vec_lit")) {
    return xa_free_vars_loop(rem, outer, fset, forder);
  } else if (al_equal(hname, "let")) {
    return xa_free_var_let(args, bnd, rem, outer, fset, forder);
  } else if (al_equal(hname, "let*")) {
    return xa_free_var_letstar(args, bnd, rem, outer, fset, forder);
  } else if (al_equal(hname, "mv-let")) {
    return xa_free_var_mvlet(args, bnd, rem, outer, fset, forder);
  } else if (al_equal(hname, "lambda")) {
    return xa_free_var_lambda(args, bnd, rem, outer, fset, forder);
  } else if (al_equal(hname, "cond")) {
    return xa_free_vars_loop(xa_push_cond_clauses(args, bnd, rem), outer, fset, forder);
  } else if (al_equal(hname, "case")) {
    return xa_free_var_case(args, bnd, rem, outer, fset, forder);
  } else if (al_equal(hname, "__xa_setq")) {
    return xa_free_var_setq(args, bnd, rem, outer, fset, forder);
  } else if (al_equal(hname, "__xa_uniq")) {
    return xa_free_vars_loop(
      xa_push_exprs_with(
        bnd,
        rem,
        al_if(al_is_pair(al_tail(args)), [&]() { return al_list(al_nth(int64_t{1}, args)); }, [&]() { return nullptr; })
      ),
      outer,
      fset,
      forder
    );
  } else if (al_equal(hname, "if") ||
    al_equal(hname, "and") ||
    al_equal(hname, "or") ||
    al_equal(hname, "progn") ||
    al_equal(hname, "__xa_while") ||
    al_equal(hname, "catch-return") ||
    al_equal(hname, "return-val") ||
    al_equal(hname, "values") ||
    al_equal(hname, "with-arena")) {
    return xa_free_vars_loop(xa_push_exprs_with(bnd, rem, args), outer, fset, forder);
  } else {
    const auto s1 = xa_push_exprs_with(bnd, rem, args);
    const auto hsym = al_sym(hname);
    const auto hpair = al_cons(hsym, bnd);
    const auto s2 = al_cons(hpair, s1);
    return xa_free_vars_loop(s2, outer, fset, forder);
  }
}

/// Free-variable step for `mv-let`: analyzes producer in outer scope and body with bound multi-value vars added.
[[nodiscard]] AlVal xa_free_var_mvlet(auto args, auto bnd, auto rem, auto outer, auto fset, auto forder) {
  const auto vars = xa_pure_param_names(al_head(args), nullptr);
  const auto prod = al_nth(int64_t{1}, args);
  const auto body = al_tail(al_tail(args));
  const auto s1 = al_cons(al_cons(prod, bnd), rem);
  const auto nbnd = xa_sym_set_add_list(vars, bnd);
  const auto s2 = xa_push_exprs_with(nbnd, s1, body);
  return xa_free_vars_loop(s2, outer, fset, forder);
}

/// Free-variable step for `case`: queues scrutinee and all clause bodies under `bnd`.
[[nodiscard]] AlVal xa_free_var_case(auto args, auto bnd, auto rem, auto outer, auto fset, auto forder) {
  const auto keye = al_head(args);
  const auto cls = al_tail(args);
  const auto s1 = al_cons(al_cons(keye, bnd), rem);
  const auto s2 = xa_push_case_clauses(cls, bnd, s1);
  return xa_free_vars_loop(s2, outer, fset, forder);
}

/// Free-variable step for `let`: analyzes initializers in outer scope and body with all bound names added.
[[nodiscard]] AlVal xa_free_var_let(auto args, auto bnd, auto rem, auto outer, auto fset, auto forder) {
  const auto bnds = al_head(args);
  const auto body = al_tail(args);
  const auto s1 = xa_push_let_rhss(bnds, bnd, rem);
  const auto bnames = xa_let_bind_names(bnds, nullptr);
  const auto nbnd = xa_sym_set_add_list(bnames, bnd);
  const auto s2 = xa_push_exprs_with(nbnd, s1, body);
  return xa_free_vars_loop(s2, outer, fset, forder);
}

/// Free-variable step for `let*`: analyzes initializers sequentially and body in the final extended scope.
[[nodiscard]] AlVal xa_free_var_letstar(auto args, auto bnd, auto rem, auto outer, auto fset, auto forder) {
  const auto bnds = al_head(args);
  const auto body = al_tail(args);
  const auto res = xa_push_letstar(bnds, bnd, rem);
  const auto nbnd = al_head(res);
  const auto s1 = al_tail(res);
  const auto s2 = xa_push_exprs_with(nbnd, s1, body);
  return xa_free_vars_loop(s2, outer, fset, forder);
}

/// Free-variable step for nested `lambda`: extends `bnd` with its parameters before queueing its body.
[[nodiscard]] AlVal xa_free_var_lambda(auto args, auto bnd, auto rem, auto outer, auto fset, auto forder) {
  const auto lh = xa_parse_lambda_hdr(args);
  const auto ps = al_nth(int64_t{1}, lh);
  const auto body = al_nth(int64_t{4}, lh);
  const auto nbnd = xa_sym_set_add_list(ps, bnd);
  const auto s1 = xa_push_exprs_with(nbnd, rem, body);
  return xa_free_vars_loop(s1, outer, fset, forder);
}

/// Free-variable step for `__xa_setq`: treats both target variable and RHS expression as variable references.
[[nodiscard]] AlVal xa_free_var_setq(auto args, auto bnd, auto rem, auto outer, auto fset, auto forder) {
  const auto v = al_head(args);
  const auto rhs = al_nth(int64_t{1}, args);
  const auto s1 = al_cons(al_cons(rhs, bnd), rem);
  const auto s2 = al_cons(al_cons(v, bnd), s1);
  return xa_free_vars_loop(s2, outer, fset, forder);
}

/// Explicit-stack scan collecting mutated (`__xa_setq`) and closure-captured variable sets within a function body.
[[nodiscard]] AlVal xa_scan_mutcap_loop(auto stk, auto mset, auto cset) {
  if (al_is_null(stk)) {
    return al_cons(mset, cset);
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_head(top);
    const auto outer = al_tail(top);
    if (al_is_null(al_is_pair(expr))) {
      return xa_scan_mutcap_loop(rem, mset, cset);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xa_scan_mutcap_loop(xa_push_exprs_with(outer, rem, expr), mset, cset);
      } else {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("quote"))) {
          return xa_scan_mutcap_loop(rem, mset, cset);
        } else if (al_equal(xar_case_k, al_sym("lambda"))) {
          return xa_scan_mc_lam(args, outer, rem, mset, cset);
        } else if (al_equal(xar_case_k, al_sym("let"))) {
          return xa_scan_mc_let(args, outer, rem, mset, cset);
        } else if (al_equal(xar_case_k, al_sym("let*"))) {
          return xa_scan_mc_letstar(args, outer, rem, mset, cset);
        } else if (al_equal(xar_case_k, al_sym("mv-let"))) {
          const auto nouter = xa_sym_set_add_list(xa_pure_param_names(al_head(args), nullptr), outer);
          const auto s1 = xa_push_exprs_with(nouter, rem, al_tail(al_tail(args)));
          return xa_scan_mutcap_loop(al_cons(al_cons(al_nth(int64_t{1}, args), outer), s1), mset, cset);
        } else if (al_equal(xar_case_k, al_sym("cond"))) {
          return xa_scan_mc_cond(args, outer, rem, mset, cset);
        } else if (al_equal(xar_case_k, al_sym("case"))) {
          return xa_scan_mc_case(args, outer, rem, mset, cset);
        } else {
          const auto hname = al_str(hd);
          if ((al_len(hname) > int64_t{0}) && (al_at_c<0>(hname) == int64_t{95})) {
            if (al_equal(hname, "__xa_vec_lit")) {
              return xa_scan_mutcap_loop(rem, mset, cset);
            } else if (al_equal(hname, "__xa_setq")) {
              return xa_scan_mc_setq(args, outer, rem, mset, cset);
            } else {
              return xa_scan_mutcap_loop(xa_push_exprs_with(outer, rem, args), mset, cset);
            }
          } else {
            return xa_scan_mutcap_loop(xa_push_exprs_with(outer, rem, args), mset, cset);
          }
        }
      }
    }
  }
}

/// Mutated/captured scan step for `case`, queueing scrutinee and clause bodies.
[[nodiscard]] AlVal xa_scan_mc_case(auto args, auto outer, auto rem, auto mset, auto cset) {
  const auto s1 = al_cons(al_cons(al_head(args), outer), rem);
  return xa_scan_mc_case_cls(al_tail(args), outer, s1, mset, cset);
}

/// Queues every `case` clause body onto the mutated/captured scan worklist.
[[nodiscard]] AlVal xa_scan_mc_case_cls(auto cls, auto outer, auto rem, auto mset, auto cset) {
  if (al_is_null(cls)) {
    return xa_scan_mutcap_loop(rem, mset, cset);
  } else {
    const auto cl = al_head(cls);
    const auto s1 = xa_push_exprs_with(outer, rem, al_tail(cl));
    return xa_scan_mc_case_cls(al_tail(cls), outer, s1, mset, cset);
  }
}

/// Records an `__xa_setq` target variable in the mutated-variables set and queues its RHS.
[[nodiscard]] AlVal xa_scan_mc_setq(auto args, auto outer, auto rem, auto mset, auto cset) {
  const auto vname = al_str(al_head(args));
  const auto nmset = xa_avl_put(vname, true, mset);
  return xa_scan_mutcap_loop(al_cons(al_cons(al_nth(int64_t{1}, args), outer), rem), nmset, cset);
}

/// Records a nested `lambda`'s outer free variables in the captured set and continues scanning its body.
[[nodiscard]] AlVal xa_scan_mc_lam(auto args, auto outer, auto rem, auto mset, auto cset) {
  const auto lh = xa_parse_lambda_hdr(args);
  const auto ps = al_nth(int64_t{1}, lh);
  const auto body = al_nth(int64_t{4}, lh);
  const auto bnd = xa_sym_set_add_list(ps, nullptr);
  const auto fstk = xa_push_exprs_with(bnd, nullptr, body);
  const auto fres = xa_free_vars_loop(fstk, outer, nullptr, nullptr);
  const auto ncset = xa_str_list_to_avl(al_tail(fres), cset);
  const auto nouter = xa_sym_set_add_list(ps, outer);
  return xa_scan_mutcap_loop(xa_push_exprs_with(nouter, rem, body), mset, ncset);
}

/// Mutated/captured scan step for `let` tracking outer lexical scope across RHSs and body.
[[nodiscard]] AlVal xa_scan_mc_let(auto args, auto outer, auto rem, auto mset, auto cset) {
  const auto bnds = al_head(args);
  const auto body = al_tail(args);
  const auto s1 = xa_push_let_rhss(bnds, outer, rem);
  const auto nouter = xa_sym_set_add_list(xa_let_bind_names(bnds, nullptr), outer);
  return xa_scan_mutcap_loop(xa_push_exprs_with(nouter, s1, body), mset, cset);
}

/// Mutated/captured scan step for `let*` extending outer scope sequentially across bindings.
[[nodiscard]] AlVal xa_scan_mc_letstar(auto args, auto outer, auto rem, auto mset, auto cset) {
  const auto bnds = al_head(args);
  const auto body = al_tail(args);
  const auto res = xa_push_letstar(bnds, outer, rem);
  return xa_scan_mutcap_loop(xa_push_exprs_with(al_head(res), al_tail(res), body), mset, cset);
}

/// Pushes all binding RHS expressions of a well-formed `let` onto a flat analysis stack.
[[nodiscard]] AlVal xa_push_mc_rhss(auto bnds, auto stk) {
  if (al_is_null(bnds)) {
    return stk;
  } else {
    const auto b = al_head(bnds);
    return xa_push_mc_rhss(al_tail(bnds), al_cons(al_nth(int64_t{1}, b), stk));
  }
}

/// Malformed-tolerant helper pushing binding RHSs of `(var init)` pairs onto a flat analysis stack.
[[nodiscard]] AlVal xa_push_mc_rhss_safe(auto bnds, auto stk) {
  if (al_is_null(al_is_pair(bnds))) {
    return stk;
  } else {
    const auto b = al_head(bnds);
    const auto ns = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_nth(int64_t{1}, b), stk); }, [&]() { return stk; });
    return xa_push_mc_rhss_safe(al_tail(bnds), ns);
  }
}

/// Queues all expressions in `cond` clauses onto the mutated/captured scan stack.
[[nodiscard]] AlVal xa_scan_mc_cond(auto cls, auto outer, auto rem, auto mset, auto cset) {
  if (al_is_null(cls)) {
    return xa_scan_mutcap_loop(rem, mset, cset);
  } else {
    const auto cl = al_head(cls);
    const auto s1 = xa_push_exprs_with(outer, rem, cl);
    return xa_scan_mc_cond(al_tail(cls), outer, s1, mset, cset);
  }
}

/// Computes the AVL intersection of a key list against a second AVL set (used to detect mutated captures).
[[nodiscard]] AlVal xa_intersect_sets(auto names, auto s2, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto nm = al_head(names);
    if (al_is_null(al_is_null(xa_sb_has_p(nm, s2)))) {
      return xa_intersect_sets(al_tail(names), s2, xa_avl_put(nm, true, acc));
    } else {
      return xa_intersect_sets(al_tail(names), s2, acc);
    }
  }
}

/// Explicit-stack traversal collecting all keys from an AVL tree without recursion depth risk.
[[nodiscard]] AlVal xa_avl_keys_stk(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto tr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(tr)) {
      return xa_avl_keys_stk(rem, acc);
    } else {
      return xa_avl_keys_stk(rem, xa_rev_prepend(al_map_keys(tr), acc));
    }
  }
}

/// Analyzes a function body for mutations and captures, rejecting any mutated-and-captured variable
/// (`TAG_CELL` forbidden).
[[nodiscard]] AlVal xa_analyze_fn_body_with(auto params, auto body) {
  const auto outer0 = xa_sym_set_add_list(params, nullptr);
  const auto res = xa_scan_mutcap_loop(xa_push_exprs_with(outer0, nullptr, body), nullptr, nullptr);
  const auto mset = al_head(res);
  const auto cset = al_tail(res);
  if (al_is_null(mset) || al_is_null(cset)) {
    return al_list(nullptr, cset, mset);
  } else {
    const auto ckeys = al_map_keys(cset);
    const auto boxed = xa_intersect_sets(ckeys, mset, nullptr);
    if (al_is_null(boxed)) {
      return al_list(nullptr, cset, mset);
    } else {
      throw std::runtime_error(al_str("Pure error: TAG_CELL mutable closure box is not supported"));
    }
  }
}

/// Linear string membership test used by capability allowlists and stdlib shadow detection.
[[nodiscard]] bool xa_str_in_list_p(std::string s, XaCompAnaStrList xs) {
  if (al_is_null(xs)) {
    return false;
  } else if (al_equal(s, al_head(xs))) {
    return true;
  } else {
    return xa_str_in_list_p(s, al_tail(xs));
  }
}

/// Maps a builtin (or `__xa_b_` alias) to its required static capability (`io`, `fs-ro`, `fs-rw`, `net`,
/// `exec`, `actors`, `jit`, `try`).
[[nodiscard]] AlVal xa_op_required_cap(auto hname0) {
  const auto nm = xa_bi_name(hname0);
  const auto n = al_len(nm);
  if (n < int64_t{4}) {
    return nullptr;
  } else {
    const auto xar_case_k = al_at_c<0>(nm);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{95}:
        {
          if (al_equal(nm, "__xa_recv_stash_take") ||
            al_equal(nm, "__xa_recv_stash_put") ||
            al_equal(nm, "__xa_recv_deadline") ||
            al_equal(nm, "__xa_recv_mbox_raw")) {
            return "actors";
          } else if (al_equal(nm, "__xa_ffi_cb")) {
            return "ffi";
          } else {
            return nullptr;
          }
        }
        case int64_t{97}:
        {
          if (al_equal(nm, "append-file")) {
            return "fs-rw";
          } else {
            return nullptr;
          }
        }
        case int64_t{98}:
        {
          if (al_equal(nm, "bytes-write-file")) {
            return "fs-rw";
          } else {
            return nullptr;
          }
        }
        case int64_t{99}:
        {
          if (al_equal(nm, "cli-args")) {
            return "io";
          } else {
            return nullptr;
          }
        }
        case int64_t{102}:
        {
          if (al_equal(nm, "ffi-ptr-add") ||
            al_equal(nm, "ffi-read-bytes") ||
            al_equal(nm, "ffi-write-bytes") ||
            al_equal(nm, "ffi-read-str") ||
            al_equal(nm, "ffi-read-cstr") ||
            al_equal(nm, "ffi-read-i64") ||
            al_equal(nm, "ffi-read-i64-fx") ||
            al_equal(nm, "ffi-write-i64") ||
            al_equal(nm, "ffi-read-i32") ||
            al_equal(nm, "ffi-read-u32") ||
            al_equal(nm, "ffi-write-i32") ||
            al_equal(nm, "ffi-read-f64") ||
            al_equal(nm, "ffi-write-f64") ||
            al_equal(nm, "ffi-read-f32") ||
            al_equal(nm, "ffi-write-f32") ||
            al_equal(nm, "ffi-read-u32-be") ||
            al_equal(nm, "ffi-write-u32-be") ||
            al_equal(nm, "ffi-read-u64-be") ||
            al_equal(nm, "ffi-write-u64-be") ||
            al_equal(nm, "ffi-alloc-buf") ||
            al_equal(nm, "ffi-free-buf") ||
            al_equal(nm, "ffi-read-u8") ||
            al_equal(nm, "ffi-state-get") ||
            al_equal(nm, "ffi-state-set") ||
            al_equal(nm, "ffi-handle-new") ||
            al_equal(nm, "ffi-handle-get") ||
            al_equal(nm, "ffi-handle-set") ||
            al_equal(nm, "ffi-handle-take") ||
            al_equal(nm, "ffi-handle-put") ||
            al_equal(nm, "ffi-handle-poison") ||
            al_equal(nm, "ffi-handle-free") ||
            al_equal(nm, "ffi-handle-valid-p") ||
            al_equal(nm, "ffi-ext-bytes-wrap") ||
            al_equal(nm, "ffi-secret-alloc") ||
            al_equal(nm, "ffi-zeroize!") ||
            al_equal(nm, "ffi-write-u8") ||
            al_equal(nm, "ffi-memcpy") ||
            al_equal(nm, "ffi-copy-at") ||
            al_equal(nm, "ffi-memset") ||
            al_equal(nm, "ffi-find-json-special") ||
            al_equal(nm, "ffi-skip-json-ws") ||
            al_equal(nm, "ffi-span-eq") ||
            al_equal(nm, "ffi-memeq") ||
            al_equal(nm, "ffi-scan-copy-json-str") ||
            al_equal(nm, "ffi-parse-i64-to") ||
            al_equal(nm, "ffi-parse-f64-to") ||
            al_equal(nm, "ffi-read-leb128-to") ||
            al_equal(nm, "ffi-read-zigzag-to") ||
            al_equal(nm, "ffi-read-zigzag-array") ||
            al_equal(nm, "ffi-write-leb128") ||
            al_equal(nm, "ffi-write-zigzag") ||
            al_equal(nm, "ffi-write-zigzag-from") ||
            al_equal(nm, "ffi-write-zigzag-array") ||
            al_equal(nm, "ffi-write-i64-dec") ||
            al_equal(nm, "ffi-read-f64-vec") ||
            al_equal(nm, "ffi-read-f64-vec-into!") ||
            al_equal(nm, "ffi-write-f64-vec") ||
            al_equal(nm, "ffi-read-i64-vec") ||
            al_equal(nm, "ffi-write-i64-vec") ||
            al_equal(nm, "ffi-f64-dot-ptr") ||
            al_equal(nm, "ffi-f64-dot-norm-ptr")) {
            return "ffi";
          } else if (al_equal(nm, "fd-pread") ||
            al_equal(nm, "fd-pread-u8") ||
            al_equal(nm, "fd-size") ||
            al_equal(nm, "fd-mmap-ro") ||
            al_equal(nm, "fd-munmap") ||
            al_equal(nm, "fd-mmap-len") ||
            al_equal(nm, "fd-mmap-read-u8") ||
            al_equal(nm, "fd-mmap-read-i64") ||
            al_equal(nm, "fd-mmap-read-i64-vec") ||
            al_equal(nm, "fd-mmap-read-f64-vec") ||
            al_equal(nm, "fd-mmap-read-i32-vec") ||
            al_equal(nm, "fd-mmap-read-f32-vec")) {
            return "fs-ro";
          } else if (al_equal(nm, "fd-open") ||
            al_equal(nm, "fd-close") ||
            al_equal(nm, "fd-pwrite") ||
            al_equal(nm, "fd-write-append") ||
            al_equal(nm, "fd-pwrite-u8") ||
            al_equal(nm, "fd-pwrite-u8-slice") ||
            al_equal(nm, "fd-fdatasync") ||
            al_equal(nm, "fd-ftruncate") ||
            al_equal(nm, "fd-fallocate") ||
            al_equal(nm, "fd-fallocate-keep-size") ||
            al_equal(nm, "fd-fsync-dir") ||
            al_equal(nm, "fd-flock")) {
            return "fs-rw";
          } else {
            return nullptr;
          }
        }
        case int64_t{109}:
        {
          if (al_equal(nm, "mmap-file")) {
            return "fs-ro";
          } else if (al_equal(nm, "make-pid")) {
            return "net";
          } else if (al_equal(nm, "monitor")) {
            return "actors";
          } else {
            return nullptr;
          }
        }
        case int64_t{110}:
        {
          if (al_equal(nm, "node-listen") || al_equal(nm, "node-connect")) {
            return "net";
          } else {
            return nullptr;
          }
        }
        case int64_t{112}:
        {
          if (al_equal(nm, "print") || al_equal(nm, "print-err")) {
            return "io";
          } else if (al_equal(nm, "pmap")) {
            return "actors";
          } else if (al_equal(nm, "proc-spawn") ||
            al_equal(nm, "proc-write") ||
            al_equal(nm, "proc-read-line") ||
            al_equal(nm, "proc-wait")) {
            return "exec";
          } else {
            return nullptr;
          }
        }
        case int64_t{114}:
        {
          if (al_equal(nm, "read-line")) {
            return "io";
          } else if (al_equal(nm, "read-file")) {
            return "fs-ro";
          } else if (al_equal(nm, "recv") || al_equal(nm, "recv-timeout")) {
            return "actors";
          } else {
            return nullptr;
          }
        }
        case int64_t{115}:
        {
          if (al_equal(nm, "sys-argv") ||
            al_equal(nm, "sys-time-ns") ||
            al_equal(nm, "sys-wall-seconds")) {
            return "io";
          } else if (al_equal(nm, "sys-fd-read-bytes")) {
            return "io+fs-ro";
          } else if (al_equal(nm, "sys-fd-write-bytes")) {
            return "io+fs-rw";
          } else if (al_equal(nm, "sys-fd-read-ptr") ||
            al_equal(nm, "sys-fd-read-exact-ptr") ||
            al_equal(nm, "sys-fd-write-ptr")) {
            return "io+ffi";
          } else if (al_equal(nm, "sys-stat") ||
            al_equal(nm, "sys-readdir") ||
            al_equal(nm, "sys-lstat") ||
            al_equal(nm, "sys-readlink") ||
            al_equal(nm, "sys-getcwd") ||
            al_equal(nm, "sys-random-bytes") ||
            al_equal(nm, "secret-slot-random")) {
            return "fs-ro";
          } else if (al_equal(nm, "secret-slot-from-ffi")) {
            return "ffi";
          } else if (al_equal(nm, "sys-mkdir") || al_equal(nm, "sys-rename") || al_equal(nm, "sys-unlink")) {
            return "fs-rw";
          } else if (al_equal(nm, "sys-exec")) {
            return "exec";
          } else if (al_equal(nm, "spawn") || al_equal(nm, "self") || al_equal(nm, "send")) {
            return "actors";
          } else if (al_equal(nm, "shm-ring-attach") ||
            al_equal(nm, "shm-ring-call") ||
            al_equal(nm, "shm-ring-close")) {
            return "net";
          } else {
            return nullptr;
          }
        }
        case int64_t{117}:
        {
          if (al_equal(nm, "unix-listen") ||
            al_equal(nm, "unix-accept") ||
            al_equal(nm, "unix-connect") ||
            al_equal(nm, "unix-read-line") ||
            al_equal(nm, "unix-read-line-bounded") ||
            al_equal(nm, "unix-write") ||
            al_equal(nm, "unix-write-bounded") ||
            al_equal(nm, "unix-close")) {
            return "net";
          } else if (al_equal(nm, "uring-probe") ||
            al_equal(nm, "uring-batch-pread-u8") ||
            al_equal(nm, "uring-open") ||
            al_equal(nm, "uring-close") ||
            al_equal(nm, "uring-ring-pread-u8")) {
            return "fs-ro";
          } else if (al_equal(nm, "uring-batch-pwrite-sync") || al_equal(nm, "uring-ring-pwrite-sync")) {
            return "fs-rw";
          } else {
            return nullptr;
          }
        }
        case int64_t{119}:
        {
          if (al_equal(nm, "write-file")) {
            return "fs-rw";
          } else if (al_equal(nm, "write-stdout")) {
            return "io";
          } else {
            return nullptr;
          }
        }
        case int64_t{120}:
        {
          if (al_equal(nm, "xa-try")) {
            return "try";
          } else if (al_equal(nm, "xa-write-elf-raw")) {
            return "fs-rw";
          } else if (al_equal(nm, "xa-jit-call") ||
            al_equal(nm, "xa-jit-sandbox") ||
            al_equal(nm, "xa-jit-sandbox-stats") ||
            al_equal(nm, "xa-jit-sandbox-isolated")) {
            return "jit";
          } else {
            return nullptr;
          }
        }
        default: break;
      }
    }
    return nullptr;
  }
}

/// Literal stdio fd test for a raw-fd byte builtin call: the first argument is the fixnum 0, 1 or 2.
[[nodiscard]] AlVal xa_op_stdio_fd_lit_p(auto args) {
  return al_and(
    al_is_pair(args),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto a = al_head(args);
        return (al_is_int(a) &&
          (!al_is_f64(a)) &&
          (al_equal(a, int64_t{0}) || al_equal(a, int64_t{1}) || al_equal(a, int64_t{2})));
      }();
    }
  );
}

/// Whether `(nm . args)` is a `sys-fd-read-bytes` / `sys-fd-write-bytes` call on a literal stdin, stdout or stderr fd.
[[nodiscard]] AlVal xa_op_stdio_fd_call_p(auto nm, auto args) {
  return al_and(
    (al_equal(nm, "sys-fd-read-bytes") || al_equal(nm, "sys-fd-write-bytes")),
    [&]() -> AlVal {
      return xa_op_stdio_fd_lit_p(args);
    }
  );
}

/// Call-site capability of builtin `hname0` on `args`: a raw-fd byte call on a literal stdio fd needs only `io`; any other
/// call or first-class reference keeps `xa-op-required-cap` (`io+fs-ro` / `io+fs-rw` contain `io`, so -O2 only weakens it).
[[nodiscard]] AlVal xa_op_call_required_cap(auto hname0, auto args) {
  if (al_truthy(xa_op_stdio_fd_call_p(xa_bi_name(hname0), args))) {
    return "io";
  } else {
    return xa_op_required_cap(hname0);
  }
}

/// A sandbox can never be granted "jit" or "ffi" (both escape sandbox containment), nor an unknown or internal composite
/// token (`io+ffi`): only the single capability names the Tier-1 runtime parser (rt_sb_parse_cap_tok) grants survive.
[[nodiscard]] XaCompAnaStrList xa_caps_drop_jit(XaCompAnaStrList xs, XaCompAnaStrList acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(xs), "jit") ||
    al_equal(al_head(xs), "ffi") ||
    (!al_truthy(xa_cap_name_valid_p(al_head(xs))))) {
    return xa_caps_drop_jit(al_tail(xs), acc);
  } else {
    return xa_caps_drop_jit(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Checks whether a required capability is granted by an allowlist, including hierarchy rules (`fs` implies
/// `fs-ro`/`fs-rw`). A composite requirement (`io+ffi`, `io+fs-ro`, `io+fs-rw`) is always split into its parts first, so a
/// literal composite token in a caller-supplied allowlist (an `xa-jit-sandbox` caps string) never grants it.
[[nodiscard]] bool xa_cap_allowed_p(std::string reqcap, XaCompAnaStrList allowed_list) {
  if (al_equal(reqcap, "io+ffi")) {
    return (xa_str_in_list_p("io", allowed_list) && xa_str_in_list_p("ffi", allowed_list));
  } else if (al_equal(reqcap, "io+fs-ro")) {
    return (xa_str_in_list_p("io", allowed_list) &&
      (xa_str_in_list_p("fs-ro", allowed_list) ||
        xa_str_in_list_p("fs", allowed_list) ||
        xa_str_in_list_p("fs-rw", allowed_list)));
  } else if (al_equal(reqcap, "io+fs-rw")) {
    return (xa_str_in_list_p("io", allowed_list) &&
      (xa_str_in_list_p("fs-rw", allowed_list) || xa_str_in_list_p("fs", allowed_list)));
  } else if (xa_str_in_list_p(reqcap, allowed_list)) {
    return true;
  } else if (al_equal(reqcap, "fs-ro")) {
    return (xa_str_in_list_p("fs", allowed_list) || xa_str_in_list_p("fs-rw", allowed_list));
  } else if (al_equal(reqcap, "fs-rw")) {
    return xa_str_in_list_p("fs", allowed_list);
  } else {
    return (al_equal(reqcap, "fs") &&
      xa_str_in_list_p("fs-ro", allowed_list) &&
      xa_str_in_list_p("fs-rw", allowed_list));
  }
}

/// Tail-recursive splitter breaking a comma-delimited `--caps` string into non-empty capability tokens.
[[nodiscard]] XaCompAnaStrList xa_split_comma_loop(std::string s, int64_t n, int64_t start, int64_t i, XaCompAnaStrList acc) {
  if (i >= n) {
    const auto part = al_sub(s, start, n);
    if (al_len(part) > int64_t{0}) {
      return al_reverse(al_cons(part, acc));
    } else {
      return al_reverse(acc);
    }
  } else if (al_at(s, i) == int64_t{44}) {
    const auto part = al_sub(s, start, i);
    const auto nacc = al_if((al_len(part) > int64_t{0}), [&]() { return al_cons(part, acc); }, [&]() { return acc; });
    return xa_split_comma_loop(s, n, (i + int64_t{1}), (i + int64_t{1}), nacc);
  } else {
    return xa_split_comma_loop(s, n, start, (i + int64_t{1}), acc);
  }
}

/// Splits a comma-separated capability specification string into a list of capability names.
[[nodiscard]] XaCompAnaStrList xa_split_comma(std::string s) {
  return xa_split_comma_loop(s, al_len(s), int64_t{0}, int64_t{0}, nullptr);
}

/// Converts a list of capability symbols or strings into plain strings.
[[nodiscard]] XaCompAnaStrList xa_caps_to_strs(auto xs, XaCompAnaStrList acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(xs);
    const auto s = al_if(al_is_str(x), [&]() { return x; }, [&]() { return al_str(x); });
    return xa_caps_to_strs(al_tail(xs), al_cons(s, acc));
  }
}

/// Parses a `--caps` flag (`all`/`*` -> nil unchecked, `none`/`""` -> `(t)`, or allowlist `(t . caps)`).
[[nodiscard]] AlVal xa_parse_caps_spec(auto caps) {
  if (al_is_null(caps)) {
    return al_cons(true, nullptr);
  } else if (al_is_str(caps) || al_is_sym(caps)) {
    const auto s = al_if(al_is_str(caps), [&]() { return caps; }, [&]() { return al_str(caps); });
    if (al_equal(s, "all") || al_equal(s, "*")) {
      return nullptr;
    } else if (al_equal(s, "") || al_equal(s, "none")) {
      return al_cons(true, nullptr);
    } else {
      return al_cons(true, xa_split_comma(s));
    }
  } else if (al_is_pair(caps)) {
    const auto lst = xa_caps_to_strs(caps, nullptr);
    if (al_is_pair(lst) && al_is_null(al_tail(lst))) {
      const auto s0 = al_head(lst);
      if (al_equal(s0, "all") || al_equal(s0, "*")) {
        return nullptr;
      } else if (al_equal(s0, "") || al_equal(s0, "none")) {
        return al_cons(true, nullptr);
      } else {
        return al_cons(true, lst);
      }
    } else {
      return al_cons(true, lst);
    }
  } else {
    return al_cons(true, nullptr);
  }
}

/// "all" / "*" parse to nil (= no static checks); for a sandbox they become an explicit allow-list that
/// still omits "jit", so the static check rejects xa-jit-call / xa-jit-sandbox(-stats) under every caps value.
/// The defmacro expander's `xa-macro-scratch-caps` also grants nothing but tags the spec (car `'xa-macro-scratch`).
[[nodiscard]] AlVal xa_sandbox_caps_spec(auto caps) {
  if (al_truthy(xa_macro_scratch_caps_p(caps))) {
    return al_list(al_sym("xa-macro-scratch"));
  } else {
    const auto cspec = xa_parse_caps_spec(caps);
    if (al_is_null(cspec)) {
      return al_cons(true, al_list("io", "fs-ro", "fs", "net", "exec", "actors", "try"));
    } else {
      return al_cons(true, xa_caps_drop_jit(al_tail(cspec), nullptr));
    }
  }
}

/// Unforgeable compiler-private sentinel closure for defmacro scratch sandbox compiles (never exported).
// local
[[nodiscard]] AlVal xa_macro_scratch_sentinel() {
  return nullptr;
}

/// Returns the unforgeable compiler-private sentinel closure for defmacro scratch sandboxes: the runtime treats
/// non-string/non-list caps as "none" (zero capabilities), and untrusted callers cannot forge `eq` identity with it.
[[nodiscard]] AlVal xa_macro_scratch_caps() {
  return xa_macro_scratch_sentinel;
}

/// Recognizes `xa-macro-scratch-caps` by exact static closure pointer identity (`eq`).
[[nodiscard]] AlVal xa_macro_scratch_caps_p(auto caps) {
  return al_eq(caps, xa_macro_scratch_sentinel);
}

/// Extracts bound variable symbols from `let` bindings for lexical shadowing during static capability checking.
[[nodiscard]] AlVal xa_cap_let_names(auto bnds, auto acc) {
  if (al_is_null(bnds)) {
    return al_reverse(acc);
  } else {
    return xa_cap_let_names(al_tail(bnds), al_cons(xa_mac_bnd_var(al_head(bnds)), acc));
  }
}

/// Queues `let*` initializer RHSs with incrementally shadowed lexical scope for static capability checking.
[[nodiscard]] AlVal xa_cap_push_letstar(auto bnds, auto bnd, auto stk) {
  if (al_is_null(bnds)) {
    return al_cons(bnd, stk);
  } else {
    const auto b = al_head(bnds);
    const auto item = al_cons(al_nth(int64_t{1}, b), bnd);
    const auto nbnd = xa_avl_put(al_str(xa_mac_bnd_var(b)), true, bnd);
    return xa_cap_push_letstar(al_tail(bnds), nbnd, al_cons(item, stk));
  }
}

/// True when symbol `nm` is shadowed by a lexical binding, module function, or `extern-c` declaration.
/// Internal builtin aliases (`__xa_b_*`) are never shadowed and always check their underlying builtin capability.
// local
[[nodiscard]] AlVal xa_cap_shadowed_p(auto nm, auto bnd, auto exts, auto funs) {
  return ((!al_truthy(xa_bi_alias_p(nm))) &&
    ((!(al_is_null(xa_sb_has_p(nm, bnd)))) ||
      (!(al_is_null(xa_sb_has_p(nm, funs)))) ||
      (!(al_is_null(xa_extern_c_p(nm, exts))))));
}

/// Static `--caps` checker step for `let`: checks RHSs in outer scope and body with bound names shadowing builtins.
[[nodiscard]] AlVal xa_cap_check_let(auto args, auto bnd, auto rem, auto allowed, auto exts, auto funs, auto fnname) {
  if (al_is_null(al_is_pair(args))) {
    return xa_cap_check_loop(rem, allowed, exts, funs, fnname);
  } else {
    const auto bnds = al_head(args);
    const auto body = al_tail(args);
    const auto s1 = xa_push_let_rhss(bnds, bnd, rem);
    const auto bnames = xa_cap_let_names(bnds, nullptr);
    const auto nbnd = xa_sym_set_add_list(bnames, bnd);
    const auto s2 = xa_push_exprs_with(nbnd, s1, body);
    return xa_cap_check_loop(s2, allowed, exts, funs, fnname);
  }
}

/// Static `--caps` checker step for `let*` propagating lexical shadowing across sequential bindings.
[[nodiscard]] AlVal xa_cap_check_letstar(auto args, auto bnd, auto rem, auto allowed, auto exts, auto funs, auto fnname) {
  if (al_is_null(al_is_pair(args))) {
    return xa_cap_check_loop(rem, allowed, exts, funs, fnname);
  } else {
    const auto bnds = al_head(args);
    const auto body = al_tail(args);
    const auto res = xa_cap_push_letstar(bnds, bnd, rem);
    const auto nbnd = al_head(res);
    const auto s1 = al_tail(res);
    const auto s2 = xa_push_exprs_with(nbnd, s1, body);
    return xa_cap_check_loop(s2, allowed, exts, funs, fnname);
  }
}

/// Static `--caps` checker step for `mv-let`, shadowing bound variables inside the body.
[[nodiscard]] AlVal xa_cap_check_mvlet(auto args, auto bnd, auto rem, auto allowed, auto exts, auto funs, auto fnname) {
  if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
    return xa_cap_check_loop(rem, allowed, exts, funs, fnname);
  } else {
    const auto vars = xa_pure_param_names(al_head(args), nullptr);
    const auto prod = al_nth(int64_t{1}, args);
    const auto body = al_tail(al_tail(args));
    const auto s1 = al_cons(al_cons(prod, bnd), rem);
    const auto nbnd = xa_sym_set_add_list(vars, bnd);
    const auto s2 = xa_push_exprs_with(nbnd, s1, body);
    return xa_cap_check_loop(s2, allowed, exts, funs, fnname);
  }
}

/// Static `--caps` checker step for `lambda`, shadowing parameter names inside the body.
[[nodiscard]] AlVal xa_cap_check_lambda(auto args, auto bnd, auto rem, auto allowed, auto exts, auto funs, auto fnname) {
  if (al_is_null(al_is_pair(args))) {
    return xa_cap_check_loop(rem, allowed, exts, funs, fnname);
  } else {
    const auto lh = xa_parse_lambda_hdr(args);
    const auto ps = al_nth(int64_t{1}, lh);
    const auto body = al_nth(int64_t{4}, lh);
    const auto nbnd = xa_sym_set_add_list(ps, bnd);
    const auto s1 = xa_push_exprs_with(nbnd, rem, body);
    return xa_cap_check_loop(s1, allowed, exts, funs, fnname);
  }
}

/// Per-special-form dispatcher for static `--caps` verification; checks call heads as value/op references.
[[nodiscard]] AlVal xa_cap_check_form(auto hd, auto hname, auto args, auto bnd, auto rem, auto allowed, auto exts, auto funs, auto fnname) {
  if (al_equal(hname, "quote") || al_equal(hname, "__xa_vec_lit")) {
    return xa_cap_check_loop(rem, allowed, exts, funs, fnname);
  } else if (al_equal(hname, "let")) {
    return xa_cap_check_let(args, bnd, rem, allowed, exts, funs, fnname);
  } else if (al_equal(hname, "let*")) {
    return xa_cap_check_letstar(args, bnd, rem, allowed, exts, funs, fnname);
  } else if (al_equal(hname, "mv-let")) {
    return xa_cap_check_mvlet(args, bnd, rem, allowed, exts, funs, fnname);
  } else if (al_equal(hname, "lambda")) {
    return xa_cap_check_lambda(args, bnd, rem, allowed, exts, funs, fnname);
  } else if (al_equal(hname, "cond")) {
    return xa_cap_check_loop(xa_push_cond_clauses(args, bnd, rem), allowed, exts, funs, fnname);
  } else if (al_equal(hname, "case")) {
    if (al_is_null(al_is_pair(args))) {
      return xa_cap_check_loop(rem, allowed, exts, funs, fnname);
    } else {
      const auto s1 = al_cons(al_cons(al_head(args), bnd), rem);
      return xa_cap_check_loop(
        xa_push_case_clauses(al_tail(args), bnd, s1),
        allowed,
        exts,
        funs,
        fnname
      );
    }
  } else if (al_equal(hname, "__xa_setq")) {
    if (al_is_pair(al_tail(args))) {
      return xa_cap_check_loop(
        al_cons(al_cons(al_nth(int64_t{1}, args), bnd), rem),
        allowed,
        exts,
        funs,
        fnname
      );
    } else {
      return xa_cap_check_loop(rem, allowed, exts, funs, fnname);
    }
  } else if (al_equal(hname, "__xa_uniq")) {
    return xa_cap_check_loop(
      xa_push_exprs_with(
        bnd,
        rem,
        al_if(al_is_pair(al_tail(args)), [&]() { return al_list(al_nth(int64_t{1}, args)); }, [&]() { return nullptr; })
      ),
      allowed,
      exts,
      funs,
      fnname
    );
  } else if (al_equal(hname, "if") ||
    al_equal(hname, "and") ||
    al_equal(hname, "or") ||
    al_equal(hname, "progn") ||
    al_equal(hname, "__xa_while") ||
    al_equal(hname, "catch-return") ||
    al_equal(hname, "return-val") ||
    al_equal(hname, "values") ||
    al_equal(hname, "with-arena")) {
    return xa_cap_check_loop(xa_push_exprs_with(bnd, rem, args), allowed, exts, funs, fnname);
  } else if (al_truthy(xa_op_stdio_fd_call_p(xa_bi_name(hname), args)) &&
    (!(al_truthy(xa_cap_shadowed_p(hname, bnd, exts, funs))))) {
    if (xa_cap_allowed_p("io", al_narrow<XaCompAnaStrList>(allowed))) {
      return xa_cap_check_loop(xa_push_exprs_with(bnd, rem, args), allowed, exts, funs, fnname);
    } else {
      throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(fnname, al_cat(": ", al_cat(hname, " requires capability io"))))));
    }
  } else {
    const auto s1 = xa_push_exprs_with(bnd, rem, args);
    return xa_cap_check_loop(al_cons(al_cons(hd, bnd), s1), allowed, exts, funs, fnname);
  }
}

/// Explicit-stack static `--caps` verifier rejecting any unshadowed reference to a builtin lacking its capability.
/// A name bound by a lexical binding (`bnd`), a module function (`funs`), or an `(extern-c ...)` of this module (`exts`)
/// shadows the builtin of the same name (except `__xa_b_*` aliases): `xa-check-caps-mod` already gates `extern-c` on `ffi`.
[[nodiscard]] AlVal xa_cap_check_loop(auto stk, auto allowed, auto exts, auto funs, auto fnname) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_head(top);
    const auto bnd = al_tail(top);
    if (al_is_sym(expr)) {
      const auto nm = al_str(expr);
      if (!(al_truthy(xa_cap_shadowed_p(nm, bnd, exts, funs)))) {
        const auto rc = xa_op_required_cap(nm);
        if ((!al_is_null(rc)) &&
          al_is_null(xa_cap_allowed_p(rc, al_narrow<XaCompAnaStrList>(allowed)))) {
          throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(fnname, al_cat(": ", al_cat(nm, al_cat(" requires capability ", rc)))))));
        } else {
          return xa_cap_check_loop(rem, allowed, exts, funs, fnname);
        }
      } else {
        return xa_cap_check_loop(rem, allowed, exts, funs, fnname);
      }
    } else if (al_is_null(al_is_pair(expr))) {
      return xa_cap_check_loop(rem, allowed, exts, funs, fnname);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_sym(hd)) {
        return xa_cap_check_form(hd, al_str(hd), args, bnd, rem, allowed, exts, funs, fnname);
      } else {
        return xa_cap_check_loop(xa_push_exprs_with(bnd, rem, expr), allowed, exts, funs, fnname);
      }
    }
  }
}

/// Runs static `--caps` verification across every compiled function body in the module.
[[nodiscard]] AlVal xa_cap_check_funs(auto names, auto funs, auto allowed, auto exts) {
  if (al_is_null(names)) {
    return true;
  } else {
    const auto fname = al_head(names);
    const auto hit = xa_sb_get(fname, funs);
    if (al_is_null(hit)) {
      return xa_cap_check_funs(al_tail(names), funs, allowed, exts);
    } else {
      const auto frec = al_tail(hit);
      const auto params = al_nth(int64_t{2}, frec);
      const auto body = al_nth(int64_t{3}, frec);
      const auto bnd0 = xa_sym_set_add_list(params, nullptr);
      const auto stk0 = xa_push_exprs_with(bnd0, nullptr, body);
      const auto ok = xa_cap_check_loop(stk0, allowed, exts, funs, fname);
      if (al_truthy(ok)) {
        return xa_cap_check_funs(al_tail(names), funs, allowed, exts);
      } else {
        return nullptr;
      }
    }
  }
}

/// Compute an allowlist of all non-denied capabilities from a target `deny-mask` (10-bit mask 0..1023).
[[nodiscard]] AlVal xa_caps_from_deny_mask(auto deny_mask) {
  return xa_mask_to_caps((int64_t{1023} & (int64_t{1023} ^ deny_mask)));
}

/// Return the target-level capability deny mask enforced on mod. Static zero-libc ELF builds allow PAL-backed
/// `!ffi` raw-buffer/FD builtins (while `extern-c` / `export-c` remain strictly gated on `--out-obj` / `--lib`).
[[nodiscard]] AlVal xa_caps_eff_deny_mask(auto mod) {
  return xa_tgt_caps_deny(xa_cmod_target_desc(mod));
}

/// Module-level static `--caps`, target-denied capability, and FFI validation gate. Target denial walks every function
/// body and the top-level forms for builtin references the target denies: declared capabilities alone are not enough,
/// since a denied builtin passed as a value to a callee that never invokes it (an effect-polymorphic `!e` or typed
/// `!ffi` callback parameter) adds no capability to the caller yet still links its runtime closure.
[[nodiscard]] AlVal xa_check_caps_mod(auto mod) {
  [[maybe_unused]] const auto _fok = xa_ffi_validate_mod(mod);
  const auto eff_deny = xa_caps_eff_deny_mask(mod);
  const auto tt0 = xa_cmod_typtbl(mod);
  const auto exts = al_if(al_is_null(tt0), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt0)); });
  [[maybe_unused]] const auto _tok = [&]() -> AlVal {
    if (eff_deny == int64_t{0}) {
      return true;
    } else {
      const auto tallow = xa_caps_from_deny_mask(eff_deny);
      [[maybe_unused]] const auto _t1 = xa_cap_check_funs(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod), tallow, exts);
      [[maybe_unused]] const auto _t2 = xa_cap_check_loop(
        xa_push_exprs_with(nullptr, nullptr, xa_cmod_xcmtops(mod)),
        tallow,
        exts,
        xa_cmod_xcmfuns(mod),
        "<top-level>"
      );
      return true;
    }
  }();
  const auto cspec = xa_cmod_caps(mod);
  if (al_is_null(cspec)) {
    return mod;
  } else {
    const auto allowed = al_tail(cspec);
    const auto tfn = xa_cmod_trace_fn(mod);
    const auto ffi = xa_cmod_ffi(mod);
    const auto has_exts = (al_is_pair(ffi) && (!al_is_null(al_head(ffi))));
    if ((!al_is_null(tfn)) && al_is_null(xa_cap_allowed_p("io", allowed))) {
      throw std::runtime_error(al_str("Capability error: --trace requires capability io"));
    } else if (al_truthy(has_exts) && al_is_null(xa_cap_allowed_p("ffi", allowed))) {
      throw std::runtime_error(al_str("Capability error: extern-c requires capability ffi"));
    } else {
      const auto ok1 = xa_cap_check_funs(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod), allowed, exts);
      const auto ok2 = xa_cap_check_loop(
        xa_push_exprs_with(nullptr, nullptr, xa_cmod_xcmtops(mod)),
        allowed,
        exts,
        xa_cmod_xcmfuns(mod),
        "<top-level>"
      );
      if (al_truthy(ok1) && al_truthy(ok2)) {
        return mod;
      } else {
        return mod;
      }
    }
  }
}

/// Pushes all test and body forms of `cond` clauses onto a flat analysis stack.
[[nodiscard]] AlVal xa_leaf_cond_push(auto cls, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    return xa_leaf_cond_push(al_tail(cls), xa_rev_prepend(cl, stk));
  }
}

/// Detects quoted pairs/vectors/maps whose static construction disqualifies a function from simple AST inlining.
[[nodiscard]] AlVal xa_inline_compound_quote_p(auto args) {
  return (al_is_pair(args) &&
    (al_is_pair(al_head(args)) || al_is_vec(al_head(args)) || al_is_map(al_head(args))));
}

/// Pushes `case` clause bodies onto the reachability/reference scan stack while skipping datum keys.
[[nodiscard]] AlVal xa_ref_scan_push_case(auto cls, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    return xa_ref_scan_push_case(al_tail(cls), xa_rev_prepend(al_tail(cl), stk));
  }
}

/// Explicit-stack reachability scanner finding all defined functions referenced by an expression or function body.
[[nodiscard]] AlVal xa_ref_scan_loop(auto stk, auto funs, auto vis, auto work) {
  if (al_is_null(stk)) {
    return al_cons(vis, work);
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(expr)) {
      return xa_ref_scan_sym(al_str(expr), rem, funs, vis, work);
    } else if (al_is_null(al_is_pair(expr))) {
      return xa_ref_scan_loop(rem, funs, vis, work);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xa_ref_scan_loop(xa_rev_prepend(expr, rem), funs, vis, work);
      } else {
        const auto hname = al_str(hd);
        if (al_equal(hname, "quote") || al_equal(hname, "__xa_vec_lit")) {
          return xa_ref_scan_loop(rem, funs, vis, work);
        } else if (al_equal(hname, "__xa_ffi_cb") && al_is_pair(args) && al_is_str(al_head(args))) {
          return xa_ref_scan_sym(al_head(args), rem, funs, vis, work);
        } else if (al_equal(hname, "__xa_uniq")) {
          return xa_ref_scan_loop(
            al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_nth(int64_t{1}, args), rem); }, [&]() { return rem; }),
            funs,
            vis,
            work
          );
        } else if (al_equal(hname, "case")) {
          return xa_ref_scan_loop(
            al_cons(al_head(args), xa_ref_scan_push_case(al_tail(args), rem)),
            funs,
            vis,
            work
          );
        } else if (al_equal(hname, "let") || al_equal(hname, "let*")) {
          return xa_ref_scan_let(args, rem, funs, vis, work);
        } else if (al_equal(hname, "mv-let")) {
          return xa_ref_scan_loop(xa_rev_prepend(al_tail(args), rem), funs, vis, work);
        } else if (al_equal(hname, "lambda")) {
          return xa_ref_scan_loop(
            xa_rev_prepend(al_nth(int64_t{4}, xa_parse_lambda_hdr(args)), rem),
            funs,
            vis,
            work
          );
        } else if (al_equal(hname, "cond")) {
          return xa_ref_scan_loop(xa_leaf_cond_push(args, rem), funs, vis, work);
        } else {
          const auto s1 = xa_rev_prepend(args, rem);
          return xa_ref_scan_sym(hname, s1, funs, vis, work);
        }
      }
    }
  }
}

/// Queues `let`/`let*` RHSs and body forms during tree-shaking reference scanning.
[[nodiscard]] AlVal xa_ref_scan_let(auto args, auto rem, auto funs, auto vis, auto work) {
  const auto bnds = al_head(args);
  const auto body = al_tail(args);
  const auto s1 = xa_push_mc_rhss(bnds, rem);
  return xa_ref_scan_loop(xa_rev_prepend(body, s1), funs, vis, work);
}

/// Marks a referenced defined function visited and enqueues it onto the tree-shaking BFS worklist.
[[nodiscard]] AlVal xa_ref_scan_sym(auto nm, auto rem, auto funs, auto vis, auto work) {
  if (al_is_null(xa_sb_has_p(nm, funs))) {
    return xa_ref_scan_loop(rem, funs, vis, work);
  } else if (al_truthy(xa_sb_has_p(nm, vis))) {
    return xa_ref_scan_loop(rem, funs, vis, work);
  } else {
    const auto nvis = xa_sb_put(nm, true, vis);
    return xa_ref_scan_loop(rem, funs, nvis, al_cons(nm, work));
  }
}

/// BFS reachability closure over the module call graph for dead-function elimination (tree shaking).
[[nodiscard]] AlVal xa_shake_bfs_loop(auto work, auto funs, auto vis) {
  if (al_is_null(work)) {
    return vis;
  } else {
    const auto fname = al_head(work);
    const auto rem = al_tail(work);
    const auto frec = xa_sb_get_val(fname, funs);
    if (al_is_null(frec)) {
      return xa_shake_bfs_loop(rem, funs, vis);
    } else {
      const auto body = al_nth(int64_t{3}, frec);
      const auto res = xa_ref_scan_loop(body, funs, vis, rem);
      return xa_shake_bfs_loop(al_tail(res), funs, al_head(res));
    }
  }
}

/// Seeds the tree-shaking visited set and BFS queue with root function names present in `funs`.
[[nodiscard]] AlVal xa_shake_seed_names(auto names, auto funs, auto vis, auto work) {
  if (al_is_null(names)) {
    return al_cons(vis, work);
  } else {
    const auto nm = al_head(names);
    if (al_is_null(xa_sb_has_p(nm, funs))) {
      return xa_shake_seed_names(al_tail(names), funs, vis, work);
    } else if (al_truthy(xa_sb_has_p(nm, vis))) {
      return xa_shake_seed_names(al_tail(names), funs, vis, work);
    } else {
      const auto nvis = xa_sb_put(nm, true, vis);
      return xa_shake_seed_names(al_tail(names), funs, nvis, al_cons(nm, work));
    }
  }
}

/// Collects all non-`defun-local` functions as default roots when no explicit `(export ...)` list is given.
[[nodiscard]] AlVal xa_shake_collect_pub(auto names, auto locs, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto nm = al_head(names);
    const auto hit = xa_sb_get(nm, locs);
    if (al_is_null(al_is_null(hit)) && al_truthy(al_tail(hit))) {
      return xa_shake_collect_pub(al_tail(names), locs, acc);
    } else {
      return xa_shake_collect_pub(al_tail(names), locs, al_cons(nm, acc));
    }
  }
}

/// Filters `xcmfunord` down to reachable functions while preserving original deterministic emission order.
[[nodiscard]] AlVal xa_shake_filter_ord(auto names, auto vis, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto nm = al_head(names);
    if (al_truthy(xa_sb_has_p(nm, vis))) {
      return xa_shake_filter_ord(al_tail(names), vis, al_cons(nm, acc));
    } else {
      return xa_shake_filter_ord(al_tail(names), vis, acc);
    }
  }
}

/// Tree-shaking pass pruning unreachable functions from `xcmfunord` while keeping exports, top-levels, and
/// runtime/trace stdlib hooks.
[[nodiscard]] AlVal xa_shake_mod_opts(auto mod, auto force, auto include_std_roots) {
  const auto exps = xa_cmod_xcmexports(mod);
  if (al_is_null(exps) && al_is_null(force)) {
    return mod;
  } else {
    const auto funs = xa_cmod_xcmfuns(mod);
    const auto stds0 = [&]() -> AlVal {
      if (al_truthy(include_std_roots)) {
        return al_list(
          "xa-std-parse-lisp",
          "xa-std-format-sexp",
          "xa-std-format-program",
          "xa-std-sort-keys",
          "xa-std-f64-parse"
        );
      } else {
        return nullptr;
      }
    }();
    const auto tfn = xa_cmod_trace_fn(mod);
    const auto stds1 = al_if(((!al_is_null(tfn)) && (al_len(tfn) > int64_t{0})), [&]() { return al_cons("xa-std-json-str", stds0); }, [&]() { return stds0; });
    const auto stds = xa_append_fast(xa_tgx_keep(mod), stds1);
    const auto r0 = xa_shake_seed_names(stds, funs, nullptr, nullptr);
    const auto roots = exps;
    if (al_is_null(roots)) {
      return xa_shake_mod_pub(mod, r0);
    } else {
      return xa_shake_mod_finish(mod, roots, r0);
    }
  }
}

/// Default tree-shaking entry point including mandatory stdlib runtime hooks (`parse-lisp`, `format-*`,
/// `sort-keys`, `f64-parse`).
[[nodiscard]] AlVal xa_shake_mod(auto mod, auto force) {
  return xa_shake_mod_opts(mod, force, true);
}

/// Finishes tree shaking using all public (non-local) functions as roots when no explicit exports exist.
[[nodiscard]] AlVal xa_shake_mod_pub(auto mod, auto r0) {
  const auto pubs = xa_shake_collect_pub(xa_cmod_xcmfunord(mod), xa_cmod_xcmlocals(mod), nullptr);
  return xa_shake_mod_finish(mod, pubs, r0);
}

/// Runs BFS reachability from root names plus top-level forms and installs the pruned `xcmfunord` in `xa-cmod`.
[[nodiscard]] AlVal xa_shake_mod_finish(auto mod, auto roots, auto r0) {
  const auto funs = xa_cmod_xcmfuns(mod);
  const auto r1 = xa_shake_seed_names(roots, funs, al_head(r0), al_tail(r0));
  const auto r2 = xa_ref_scan_loop(xa_cmod_xcmtops(mod), funs, al_head(r1), al_tail(r1));
  const auto vis = xa_shake_bfs_loop(al_tail(r2), funs, al_head(r2));
  const auto kept = xa_shake_filter_ord(xa_cmod_xcmfunord(mod), vis, nullptr);
  const auto v = al_tail(al_tail(al_tail(mod)));
  return xa_cmod_with_v(mod, al_put(v, int64_t{1}, kept));
}

/// Identifies expressions statically guaranteed to evaluate to a 61-bit tagged fixnum (literals and
/// unshadowed fixnum builtins).
[[nodiscard]] AlVal xa_static_fix_expr_p(auto expr, auto pfix, auto funs) {
  if (al_is_int(expr)) {
    return xa_fixnum_fits(expr);
  } else if (al_is_null(al_is_pair(expr))) {
    return nullptr;
  } else {
    const auto hd = al_head(expr);
    if (al_is_null(al_is_sym(hd))) {
      return nullptr;
    } else {
      const auto hn = al_str(hd);
      if ((!(al_is_null(xa_sb_has_p(hn, pfix)))) || al_truthy(xa_sb_has_p(hn, funs))) {
        return nullptr;
      } else {
        return al_or(
          xa_word_pure2_p(hn),
          [&]() -> AlVal {
            return xa_str_in(
              hn,
              "fx+",
              "fx-",
              "fx*",
              "fx/",
              "fxmod",
              "fxand",
              "fxor",
              "fxxor",
              "fxshl",
              "fxshr",
              "string-length",
              "char-code",
              "char-code-at",
              "byte",
              "length",
              "len",
              "vec-len",
              "map-len",
              "string-find",
              "bytes-skip-ws",
              "bytes-scan-atom",
              "bytes-find-byte",
              "bytes-crc32c",
              "bytes-find-html-special",
              "crc32c-str",
              "crc32c-u8-vec",
              "crc32-ieee-str",
              "crc32-ieee-u8-vec",
              "adler32-update",
              "adler32-combine",
              "slice-len",
              "slice-ref",
              "f64-vec-len",
              "i64-vec-len",
              "f32-vec-len",
              "i64-popcnt",
              "i64-ctz",
              "i64-clz",
              "i32-vec-len",
              "i32-vec-ref",
              "u8-vec-len",
              "u8-vec-ref",
              "u8-vec-sum"
            );
          }
        );
      }
    }
  }
}

/// Identifies runtime-invoked stdlib hook functions excluded from internal fixnum-parameter specialization.
[[nodiscard]] AlVal xa_fp_std_hook_p(auto fn) {
  return (al_equal(fn, "xa-std-parse-lisp") ||
    al_equal(fn, "xa-std-format-sexp") ||
    al_equal(fn, "xa-std-sort-keys") ||
    al_equal(fn, "xa-std-format-program") ||
    al_equal(fn, "xa-std-f64-parse"));
}

/// Decides whether a function has closed call sites (local or unexported in whole-program build) eligible
/// for fixparam inference.
[[nodiscard]] AlVal xa_fp_can_seed_p(auto fn, auto mod, auto hasexps, auto expset) {
  if (al_truthy(hasexps) && al_is_null(al_is_null(xa_sb_has_p(fn, expset)))) {
    return nullptr;
  } else {
    const auto lhit = xa_sb_get(fn, xa_cmod_xcmlocals(mod));
    if (al_is_null(al_is_null(lhit)) && al_truthy(al_tail(lhit))) {
      return true;
    } else if (al_truthy(hasexps) && al_equal(al_len(xa_cmod_xcmobjpfx(mod)), int64_t{0})) {
      if (al_truthy(xa_fp_std_hook_p(fn))) {
        return nullptr;
      } else {
        return true;
      }
    } else {
      return nullptr;
    }
  }
}

/// Seeds candidate internal functions into the fixparam table with initial per-parameter flags (1 if
/// unmutated, 0 if mutated).
[[nodiscard]] AlVal xa_fp_seed_locals(auto names, auto mod, auto hasexps, auto expset, auto tbl) {
  if (al_is_null(names)) {
    return tbl;
  } else {
    const auto fn = al_head(names);
    if (al_is_null(xa_fp_can_seed_p(fn, mod, hasexps, expset))) {
      return xa_fp_seed_locals(al_tail(names), mod, hasexps, expset, tbl);
    } else {
      const auto frec = xa_sb_get_val(fn, xa_cmod_xcmfuns(mod));
      const auto arity = al_nth(int64_t{1}, frec);
      if (al_equal(arity, int64_t{0})) {
        return xa_fp_seed_locals(al_tail(names), mod, hasexps, expset, tbl);
      } else {
        const auto body = al_nth(int64_t{3}, frec);
        const auto mres = xa_analyze_fn_body_with(al_nth(int64_t{2}, frec), body);
        const auto mset = al_nth(int64_t{2}, mres);
        const auto flags = xa_fp_init_flags(al_nth(int64_t{2}, frec), mset, nullptr);
        const auto ent = al_list(int64_t{0}, int64_t{0}, flags);
        return xa_fp_seed_locals(al_tail(names), mod, hasexps, expset, xa_sb_put(fn, ent, tbl));
      }
    }
  }
}

/// Initializes per-parameter fixnum candidate flags to `1` for unmutated parameters and `0` for mutated ones.
[[nodiscard]] AlVal xa_fp_init_flags(auto params, auto mset, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    const auto pn = al_str(al_head(params));
    if (al_is_null(xa_sb_has_p(pn, mset))) {
      return xa_fp_init_flags(al_tail(params), mset, al_cons(int64_t{1}, acc));
    } else {
      return xa_fp_init_flags(al_tail(params), mset, al_cons(int64_t{0}, acc));
    }
  }
}

/// Checks whether a variable name is currently proven fixnum in the local `pfix` AVL map.
[[nodiscard]] AlVal xa_fp_pfix_has_p(auto nm, auto pfix) {
  const auto hit = xa_avl_get(nm, pfix);
  return al_and(al_is_null(al_is_null(hit)), [&]() -> AlVal { return al_tail(hit); });
}

/// Tests whether a call argument is statically a fixnum expression or a known fixnum local variable.
[[nodiscard]] AlVal xa_fp_arg_fix_p(auto expr, auto pfix, auto funs) {
  if (al_truthy(xa_static_fix_expr_p(expr, pfix, funs))) {
    return true;
  } else if (al_is_sym(expr)) {
    return xa_fp_pfix_has_p(al_str(expr), pfix);
  } else {
    return nullptr;
  }
}

/// Intersects a call site's argument fixnum-ness with the callee's parameter flags (preserving self-passing
/// params in self-recursion).
[[nodiscard]] AlVal xa_fp_merge_args(auto args, auto pnames, auto flags, auto isself, auto pfix, auto funs, auto acc) {
  if (al_is_null(flags)) {
    return al_reverse(acc);
  } else {
    const auto flg = al_head(flags);
    if (al_equal(flg, int64_t{0})) {
      return xa_fp_merge_args(
        al_tail(args),
        al_tail(pnames),
        al_tail(flags),
        isself,
        pfix,
        funs,
        al_cons(int64_t{0}, acc)
      );
    } else {
      const auto a0 = al_head(args);
      const auto pn = al_head(pnames);
      if (al_truthy(isself) && al_is_sym(a0) && al_equal(al_str(a0), pn)) {
        return xa_fp_merge_args(
          al_tail(args),
          al_tail(pnames),
          al_tail(flags),
          isself,
          pfix,
          funs,
          al_cons(int64_t{1}, acc)
        );
      } else if (al_truthy(xa_fp_arg_fix_p(a0, pfix, funs))) {
        return xa_fp_merge_args(
          al_tail(args),
          al_tail(pnames),
          al_tail(flags),
          isself,
          pfix,
          funs,
          al_cons(int64_t{1}, acc)
        );
      } else {
        return xa_fp_merge_args(
          al_tail(args),
          al_tail(pnames),
          al_tail(flags),
          isself,
          pfix,
          funs,
          al_cons(int64_t{0}, acc)
        );
      }
    }
  }
}

/// Marks a function as escaped (first-class value or arity mismatch) so none of its parameters are assumed fixnum.
[[nodiscard]] AlVal xa_fp_mark_escape(auto nm, auto tbl) {
  const auto ent = xa_sb_get_val(nm, tbl);
  if (al_is_null(ent)) {
    return tbl;
  } else {
    const auto nent = al_list(al_head(ent), int64_t{1}, al_nth(int64_t{2}, ent));
    return xa_sb_put(nm, nent, tbl);
  }
}

/// Records a direct call site against the fixparam table, intersecting argument fixnum proofs or marking
/// escape on arity mismatch.
[[nodiscard]] AlVal xa_fp_record_call(auto hname, auto args, auto curfn, auto pfix, auto mod, auto tbl) {
  const auto ent = xa_sb_get_val(hname, tbl);
  if (al_is_null(ent)) {
    return tbl;
  } else if (al_equal(al_nth(int64_t{1}, ent), int64_t{1})) {
    return tbl;
  } else {
    const auto funs = xa_cmod_xcmfuns(mod);
    const auto frec = xa_sb_get_val(hname, funs);
    if (!(al_equal(xa_list_len(args), al_nth(int64_t{1}, frec)))) {
      return xa_fp_mark_escape(hname, tbl);
    } else {
      const auto pnames = xa_be_leaf_sp_ty_list(al_nth(int64_t{2}, frec), nullptr);
      const auto isself = al_equal(hname, curfn);
      const auto nflags = xa_fp_merge_args(args, pnames, al_nth(int64_t{2}, ent), isself, pfix, funs, nullptr);
      if (al_equal(al_head(ent), int64_t{1}) && al_equal(nflags, al_nth(int64_t{2}, ent))) {
        return tbl;
      } else {
        return xa_sb_put(hname, al_list(int64_t{1}, int64_t{0}, nflags), tbl);
      }
    }
  }
}

/// Seeds a function's local `pfix` map from the previous pass's proven fixnum-parameter flags.
[[nodiscard]] AlVal xa_fp_seed_pfix(auto params, auto flags, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto pn = al_str(al_head(params));
    const auto is1 = (al_is_pair(flags) && al_equal(al_head(flags), int64_t{1}));
    const auto rflags = al_if(al_is_pair(flags), [&]() { return al_tail(flags); }, [&]() { return nullptr; });
    return xa_fp_seed_pfix(al_tail(params), rflags, xa_avl_put(pn, is1, acc));
  }
}

/// Extends `pfix` for a `let` body with unmutated bindings whose RHS expressions are proven fixnums.
[[nodiscard]] AlVal xa_fp_let_body_pfix(auto bnds, auto outerpfix, auto mset, auto funs, auto npfix) {
  if (al_is_null(bnds)) {
    return npfix;
  } else {
    const auto b = al_head(bnds);
    const auto vn = al_str(al_head(b));
    const auto rhs = al_nth(int64_t{1}, b);
    if (al_is_null(xa_sb_has_p(vn, mset)) && al_truthy(xa_fp_arg_fix_p(rhs, outerpfix, funs))) {
      return xa_fp_let_body_pfix(al_tail(bnds), outerpfix, mset, funs, xa_avl_put(vn, true, npfix));
    } else {
      return xa_fp_let_body_pfix(
        al_tail(bnds),
        outerpfix,
        mset,
        funs,
        xa_avl_put(vn, nullptr, npfix)
      );
    }
  }
}

/// Queues `let*` RHSs and incrementally propagates proven fixnum bindings into `pfix`.
[[nodiscard]] AlVal xa_fp_push_letstar(auto bnds, auto curpfix, auto mset, auto funs, auto stk) {
  if (al_is_null(bnds)) {
    return al_cons(curpfix, stk);
  } else {
    const auto b = al_head(bnds);
    const auto vn = al_str(al_head(b));
    const auto rhs = al_nth(int64_t{1}, b);
    const auto s1 = al_cons(al_cons(rhs, curpfix), stk);
    const auto npfix = al_if((al_is_null(xa_sb_has_p(vn, mset)) && al_truthy(xa_fp_arg_fix_p(rhs, curpfix, funs))), [&]() { return xa_avl_put(vn, true, curpfix); }, [&]() { return xa_avl_put(vn, nullptr, curpfix); });
    return xa_fp_push_letstar(al_tail(bnds), npfix, mset, funs, s1);
  }
}

/// Pushes only compound forms and symbols present in `tbl` paired with `pfix` onto the fixparam scan stack.
[[nodiscard]] AlVal xa_fp_push_exprs_tbl(auto pfix, auto tbl, auto acc, auto xs) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto x = al_head(xs);
    return xa_fp_push_exprs_tbl(
      pfix,
      tbl,
      al_if((al_is_pair(x) || (al_is_sym(x) && al_truthy(xa_sb_has_p(al_str(x), tbl)))), [&]() { return al_cons(al_cons(x, pfix), acc); }, [&]() { return acc; }),
      al_tail(xs)
    );
  }
}

/// Explicit-stack call-site and escape scanner driving inter-procedural fixnum-parameter inference.
[[nodiscard]] AlVal xa_fp_scan_loop(auto stk, auto curfn, auto mset, auto mod, auto tbl) {
  if (al_is_null(stk)) {
    return tbl;
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_head(top);
    const auto pfix = al_tail(top);
    if (al_is_sym(expr)) {
      const auto nm = al_str(expr);
      return xa_fp_scan_loop(
        rem,
        curfn,
        mset,
        mod,
        al_if(al_truthy(xa_sb_has_p(nm, tbl)), [&]() { return xa_fp_mark_escape(nm, tbl); }, [&]() { return tbl; })
      );
    } else if (al_is_null(al_is_pair(expr))) {
      return xa_fp_scan_loop(rem, curfn, mset, mod, tbl);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xa_fp_scan_loop(xa_fp_push_exprs_tbl(pfix, tbl, rem, expr), curfn, mset, mod, tbl);
      } else {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("quote"))) {
          return xa_fp_scan_loop(rem, curfn, mset, mod, tbl);
        } else if (al_equal(xar_case_k, al_sym("case"))) {
          return xa_fp_scan_loop(
            al_cons(al_cons(al_head(args), pfix), xa_push_case_clauses(al_tail(args), pfix, rem)),
            curfn,
            mset,
            mod,
            tbl
          );
        } else if (al_equal(xar_case_k, al_sym("let"))) {
          return xa_fp_scan_let(args, pfix, rem, curfn, mset, mod, tbl);
        } else if (al_equal(xar_case_k, al_sym("let*"))) {
          return xa_fp_scan_letstar(args, pfix, rem, curfn, mset, mod, tbl);
        } else if (al_equal(xar_case_k, al_sym("mv-let"))) {
          return xa_fp_scan_mvlet(args, pfix, rem, curfn, mset, mod, tbl);
        } else if (al_equal(xar_case_k, al_sym("lambda"))) {
          return xa_fp_scan_lam(args, pfix, rem, curfn, mset, mod, tbl);
        } else if (al_equal(xar_case_k, al_sym("cond"))) {
          return xa_fp_scan_loop(xa_push_cond_clauses(args, pfix, rem), curfn, mset, mod, tbl);
        } else {
          const auto hname = al_str(hd);
          if ((al_len(hname) > int64_t{0}) && (al_at_c<0>(hname) == int64_t{95})) {
            if (al_equal(hname, "__xa_vec_lit")) {
              return xa_fp_scan_loop(rem, curfn, mset, mod, tbl);
            } else if (al_equal(hname, "__xa_uniq")) {
              return xa_fp_scan_loop(
                al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, args), pfix), rem); }, [&]() { return rem; }),
                curfn,
                mset,
                mod,
                tbl
              );
            } else {
              const auto tbl2 = al_if((al_truthy(xa_sb_has_p(hname, tbl)) && al_is_null(xa_sb_has_p(hname, pfix))), [&]() { return xa_fp_record_call(hname, args, curfn, pfix, mod, tbl); }, [&]() { return tbl; });
              return xa_fp_scan_loop(xa_fp_push_exprs_tbl(pfix, tbl2, rem, args), curfn, mset, mod, tbl2);
            }
          } else {
            const auto tbl2 = al_if((al_truthy(xa_sb_has_p(hname, tbl)) && al_is_null(xa_sb_has_p(hname, pfix))), [&]() { return xa_fp_record_call(hname, args, curfn, pfix, mod, tbl); }, [&]() { return tbl; });
            return xa_fp_scan_loop(xa_fp_push_exprs_tbl(pfix, tbl2, rem, args), curfn, mset, mod, tbl2);
          }
        }
      }
    }
  }
}

/// Fixparam scan step for `let`: scans RHSs in outer `pfix` and body with inferred fixnum bindings.
[[nodiscard]] AlVal xa_fp_scan_let(auto args, auto pfix, auto rem, auto curfn, auto mset, auto mod, auto tbl) {
  const auto bnds = al_head(args);
  const auto body = al_tail(args);
  const auto s1 = xa_push_let_rhss(bnds, pfix, rem);
  const auto bpfix = xa_fp_let_body_pfix(bnds, pfix, mset, xa_cmod_xcmfuns(mod), pfix);
  return xa_fp_scan_loop(xa_push_exprs_with(bpfix, s1, body), curfn, mset, mod, tbl);
}

/// Fixparam scan step for `let*` threading sequential fixnum binding facts through RHSs and body.
[[nodiscard]] AlVal xa_fp_scan_letstar(auto args, auto pfix, auto rem, auto curfn, auto mset, auto mod, auto tbl) {
  const auto bnds = al_head(args);
  const auto body = al_tail(args);
  const auto res = xa_fp_push_letstar(bnds, pfix, mset, xa_cmod_xcmfuns(mod), rem);
  return xa_fp_scan_loop(
    xa_push_exprs_with(al_head(res), al_tail(res), body),
    curfn,
    mset,
    mod,
    tbl
  );
}

/// Fixparam scan step for `mv-let`, shadowing multi-value bound names to unknown in the body.
[[nodiscard]] AlVal xa_fp_scan_mvlet(auto args, auto pfix, auto rem, auto curfn, auto mset, auto mod, auto tbl) {
  const auto vars = xa_pure_param_names(al_head(args), nullptr);
  const auto prod = al_nth(int64_t{1}, args);
  const auto body = al_tail(al_tail(args));
  const auto s1 = al_cons(al_cons(prod, pfix), rem);
  const auto npfix = xa_cc_mut_shadow_syms(vars, pfix);
  return xa_fp_scan_loop(xa_push_exprs_with(npfix, s1, body), curfn, mset, mod, tbl);
}

/// Fixparam scan step for `lambda`, shadowing parameter names to unknown in the body.
[[nodiscard]] AlVal xa_fp_scan_lam(auto args, auto pfix, auto rem, auto curfn, auto mset, auto mod, auto tbl) {
  const auto lh = xa_parse_lambda_hdr(args);
  const auto ps = al_nth(int64_t{1}, lh);
  const auto body = al_nth(int64_t{4}, lh);
  const auto npfix = xa_cc_mut_shadow_syms(ps, pfix);
  return xa_fp_scan_loop(xa_push_exprs_with(npfix, rem, body), curfn, mset, mod, tbl);
}

/// Precomputes `(fn params body mset)` records for functions mentioning any candidate in `raw0`, reusing `mres-tbl`.
[[nodiscard]] AlVal xa_fp_prepare_defuns_with(auto names, auto funs, auto raw0, auto mres_tbl, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(names);
    const auto frec = xa_sb_get_val(fn, funs);
    const auto body = al_nth(int64_t{3}, frec);
    if (al_is_null(body) || al_is_null(xa_o2_body_mentions_tbl_loop(body, raw0))) {
      return xa_fp_prepare_defuns_with(al_tail(names), funs, raw0, mres_tbl, acc);
    } else {
      const auto params = al_nth(int64_t{2}, frec);
      const auto mhit = xa_sb_get_val(fn, mres_tbl);
      const auto mset = al_if((!al_is_null(mhit)), [&]() { return al_nth(int64_t{2}, mhit); }, [&]() { return al_nth(int64_t{2}, xa_analyze_fn_body_with(params, body)); });
      return xa_fp_prepare_defuns_with(
        al_tail(names),
        funs,
        raw0,
        mres_tbl,
        al_cons(al_list(fn, params, body, mset), acc)
      );
    }
  }
}

/// Scans all prepared function bodies using the current known fixparam table to refine callee parameter flags.
[[nodiscard]] AlVal xa_fp_scan_defuns(auto defs, auto known, auto mod, auto tbl) {
  if (al_is_null(defs)) {
    return tbl;
  } else {
    const auto rec = al_head(defs);
    const auto fn = al_head(rec);
    const auto params = al_nth(int64_t{1}, rec);
    const auto body = al_nth(int64_t{2}, rec);
    const auto mset = al_nth(int64_t{3}, rec);
    const auto pfix0 = xa_fp_seed_pfix(params, xa_sb_get_val(fn, known), nullptr);
    const auto stk0 = xa_push_exprs_with(pfix0, nullptr, body);
    return xa_fp_scan_defuns(al_tail(defs), known, mod, xa_fp_scan_loop(stk0, fn, mset, mod, tbl));
  }
}

/// Extracts proven fixparam flag lists for non-escaped functions that were called at least once.
[[nodiscard]] AlVal xa_fp_finalize(auto names, auto rawtbl, auto out) {
  if (al_is_null(names)) {
    return out;
  } else {
    const auto fn = al_head(names);
    const auto ent = xa_sb_get_val(fn, rawtbl);
    if (al_is_null(ent)) {
      return xa_fp_finalize(al_tail(names), rawtbl, out);
    } else if (al_equal(al_head(ent), int64_t{1}) && al_equal(al_nth(int64_t{1}, ent), int64_t{0})) {
      return xa_fp_finalize(al_tail(names), rawtbl, xa_sb_put(fn, al_nth(int64_t{2}, ent), out));
    } else {
      return xa_fp_finalize(al_tail(names), rawtbl, out);
    }
  }
}

/// Executes one full fixparam analysis sweep over all functions and top-level forms and finalizes proven flags.
[[nodiscard]] AlVal xa_fp_run_pass(auto names, auto defs, auto tops, auto known, auto mod, auto raw0) {
  const auto r1 = xa_fp_scan_defuns(defs, known, mod, raw0);
  const auto r2 = al_if((al_is_null(tops) || al_is_null(xa_o2_body_mentions_tbl_loop(tops, r1))), [&]() { return r1; }, [&]() { return xa_fp_scan_loop(xa_push_exprs_with(nullptr, nullptr, tops), "", nullptr, mod, r1); });
  return xa_fp_finalize(names, r2, nullptr);
}

/// Up-to-3-pass inter-procedural fixnum-parameter inference reusing precomputed `mres-tbl` entries.
[[nodiscard]] AlVal xa_infer_fixparams_with(auto mod, auto mres_tbl) {
  const auto exps = xa_cmod_xcmexports(mod);
  const auto hasexps = al_is_null(al_is_null(exps));
  const auto expset = xa_str_list_to_avl(exps, nullptr);
  const auto names = xa_cmod_xcmfunord(mod);
  const auto raw0 = xa_fp_seed_locals(names, mod, hasexps, expset, nullptr);
  if (al_is_null(raw0)) {
    return mod;
  } else {
    const auto tops = xa_cmod_xcmtops(mod);
    const auto defs = xa_fp_prepare_defuns_with(names, xa_cmod_xcmfuns(mod), raw0, mres_tbl, nullptr);
    const auto fix1 = xa_fp_run_pass(names, defs, tops, nullptr, mod, raw0);
    const auto fix2 = al_if(al_is_null(fix1), [&]() { return nullptr; }, [&]() { return xa_fp_run_pass(names, defs, tops, fix1, mod, raw0); });
    const auto fix3 = al_if(al_equal(fix1, fix2), [&]() { return fix2; }, [&]() { return xa_fp_run_pass(names, defs, tops, fix2, mod, raw0); });
    const auto v = al_tail(al_tail(al_tail(mod)));
    return xa_cmod_with_v(mod, al_put(v, int64_t{17}, fix3));
  }
}

/// Up-to-3-pass inter-procedural fixnum-parameter inference populating `xcmfixparams` (slot 17) to skip
/// fixnum tag checks.
[[nodiscard]] AlVal xa_infer_fixparams(auto mod) {
  return xa_infer_fixparams_with(mod, nullptr);
}

