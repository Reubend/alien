// [Alien pure view (cpp) | 66 fns, 0 structs | 38 effectful]
// effects: sys-exec=23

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
template <typename T> inline bool al_list_empty(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_list_empty(*x);
  else if constexpr (!std::is_same_v<D, std::string> &&
                     requires { typename D::value_type; x.empty(); std::declval<D&>().push_back(std::declval<typename D::value_type>()); }) return x.empty();
  else return al_is_null(x);
}
template <typename T> inline bool al_truthy(const T& x) { return !al_is_null(x); }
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
template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));
  } else { (void)a; (void)b; return AlVal{}; }
}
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
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
}
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
inline std::string al_bytes_u64(int64_t) { return std::string(8, '\0'); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline std::vector<std::string> al_sys_argv() { return {}; }
inline int64_t al_sys_mkdir(const std::string&) { return 0; }

[[nodiscard]] std::string xalj_hex_nibble(int64_t v);
[[nodiscard]] std::string xal_st_make_macho_overlap_nlists(int64_t k, int64_t lim, XalStrlist acc);

/// Options vec (16 slots):
/// 0:manifest 1:out-elf 2:compiler 3:cache-dir 4:workers 5:bss-size 6:json 7:self-test 8:target 9:tc-mode 10:verify-ir
/// 11:fp-contract ("", "off" or "fast") 12:o2 (bool) 13:acr-mode ("", "acr" or "acr-coop")
/// 14:a64-lse ("", "on" or "off") 15:a64-dotprod ("", "on" or "off")
/// Encode raw string bytes as lowercase hex for collision-free embedding in build-mode cache keys.
// local
[[nodiscard]] std::string xal_hex_encode_loop(std::string s, int64_t i, int64_t n, XalStrlist acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto b = al_at(s, i);
    return xal_hex_encode_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(xalj_hex_nibble((b & int64_t{15})), al_cons(xalj_hex_nibble((al_shr(b, int64_t{4}) & int64_t{15})), acc))
    );
  }
}

/// True when `s` contains any ASCII control byte (< 32 or DEL) unsafe in `--debug-prefix-map`.
// local
[[nodiscard]] bool xal_dbg_ctrl_p(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else if ((al_at(s, i) < int64_t{32}) || (al_at(s, i) == int64_t{127})) {
    return true;
  } else {
    return xal_dbg_ctrl_p(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Replace or set the leading typecheck prefix (before the first `+`) in slot 9 of `opts`.
// local
[[nodiscard]] std::string xal_tc_set_prefix(std::string cur, std::string pfx) {
  const auto p = al_string_find(cur, "+", int64_t{0});
  if (p < int64_t{0}) {
    return pfx;
  } else {
    return al_cat(pfx, al_sub(cur, p, al_len(cur)));
  }
}

/// Return the leading typecheck prefix (before the first `+`) in slot 9 of `opts`.
// local
[[nodiscard]] std::string xal_tc_get_prefix(std::string cur) {
  const auto p = al_string_find(cur, "+", int64_t{0});
  if (p < int64_t{0}) {
    return cur;
  } else {
    return al_sub(cur, int64_t{0}, p);
  }
}

/// Construct the default CLI options vector expected by xal-parse-cli (slot 4 = 0 selects auto-scaled workers).
// local
[[nodiscard]] std::vector<AlVal> xal_default_cli_opts() {
  return std::vector<AlVal>{
    "",
    "",
    "",
    "",
    int64_t{0},
    int64_t{180224},
    nullptr,
    nullptr,
    "x86_64-linux",
    "",
    nullptr,
    "",
    nullptr,
    "",
    "",
    "",
  };
}

/// Parse alien-link CLI flags, validating target, worker count (0..64), BSS size, optimization, ACR, debug, and typecheck mode.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_parse_cli(XalStrlist args, std::vector<AlVal> opts) {
  if (al_len(opts) < int64_t{11}) {
    return std::make_tuple(nullptr, "Internal error: xal-parse-cli requires an 11-slot options vector");
  } else if (al_is_null(args)) {
    const auto tcm = al_at_c<9>(opts);
    const auto tgt = al_at_c<8>(opts);
    if ((al_string_find(tcm, "+dmap:", int64_t{0}) >= int64_t{0}) &&
      (al_string_find(tcm, "+dbg", int64_t{0}) < int64_t{0})) {
      return std::make_tuple(nullptr, "CLI error: --debug-prefix-map requires -g");
    } else if ((!(al_equal(al_vec_get_or(opts, int64_t{13}, ""), ""))) &&
      (!(al_equal(tgt, "x86_64-linux") || al_equal(tgt, "aarch64-linux")))) {
      return std::make_tuple(nullptr, al_cat("CLI error: --acr / --acr-coop is not supported on --target ", tgt, " in alien-link"));
    } else {
      return std::make_tuple(opts, nullptr);
    }
  } else {
    const auto flag = al_head(args);
    const auto rem = al_tail(args);
    if (al_equal(flag, "--help") || al_equal(flag, "-h")) {
      return std::make_tuple(al_sym("help"), nullptr);
    } else if (al_equal(flag, "--self-test")) {
      return xal_parse_cli(rem, al_put(opts, int64_t{7}, true));
    } else if (al_equal(flag, "--json")) {
      return xal_parse_cli(rem, al_put(opts, int64_t{6}, true));
    } else if (al_equal(flag, "--verify-ir")) {
      return xal_parse_cli(rem, al_put(opts, int64_t{10}, true));
    } else if (al_equal(flag, "-O2") || al_equal(flag, "--O2")) {
      if (al_len(opts) < int64_t{14}) {
        return std::make_tuple(nullptr, "Internal error: -O2 requires a 14-slot options vector");
      } else if (al_equal(al_at_c<13>(opts), "acr-coop")) {
        return std::make_tuple(nullptr, "CLI error: --acr-coop cannot be combined with -O2");
      } else {
        return xal_parse_cli(rem, al_put(opts, int64_t{12}, true));
      }
    } else if (al_equal(flag, "--acr")) {
      if (al_len(opts) < int64_t{14}) {
        return std::make_tuple(nullptr, "Internal error: --acr requires a 14-slot options vector");
      } else if (al_equal(al_at_c<13>(opts), "acr-coop")) {
        return std::make_tuple(nullptr, "CLI error: --acr cannot be combined with --acr-coop");
      } else {
        return xal_parse_cli(rem, al_put(opts, int64_t{13}, "acr"));
      }
    } else if (al_equal(flag, "--acr-coop")) {
      if (al_len(opts) < int64_t{14}) {
        return std::make_tuple(nullptr, "Internal error: --acr-coop requires a 14-slot options vector");
      } else if (al_equal(al_at_c<13>(opts), "acr")) {
        return std::make_tuple(nullptr, "CLI error: --acr-coop cannot be combined with --acr");
      } else if (al_truthy(al_at_c<12>(opts))) {
        return std::make_tuple(nullptr, "CLI error: --acr-coop cannot be combined with -O2");
      } else {
        return xal_parse_cli(rem, al_put(opts, int64_t{13}, "acr-coop"));
      }
    } else if (al_equal(flag, "--fp-contract=fast") || al_equal(flag, "--fp-contract=off")) {
      if (al_len(opts) < int64_t{12}) {
        return std::make_tuple(nullptr, "Internal error: --fp-contract requires a 12-slot options vector");
      } else {
        return xal_parse_cli(rem, al_put(opts, int64_t{11}, al_sub(flag, int64_t{14}, al_len(flag))));
      }
    } else if (al_equal(flag, "--a64-lse") || al_equal(flag, "--no-a64-lse")) {
      if (al_len(opts) < int64_t{15}) {
        return std::make_tuple(nullptr, "Internal error: --a64-lse requires a 15-slot options vector");
      } else {
        return xal_parse_cli(
          rem,
          al_put(opts, int64_t{14}, (al_equal(flag, "--a64-lse") ? "on" : "off"))
        );
      }
    } else if (al_equal(flag, "--a64-dotprod") || al_equal(flag, "--no-a64-dotprod")) {
      if (al_len(opts) < int64_t{16}) {
        return std::make_tuple(nullptr, "Internal error: --a64-dotprod requires a 16-slot options vector");
      } else {
        return xal_parse_cli(
          rem,
          al_put(opts, int64_t{15}, (al_equal(flag, "--a64-dotprod") ? "on" : "off"))
        );
      }
    } else if (al_equal(flag, "--strict-types")) {
      if (al_equal(xal_tc_get_prefix(al_at_c<9>(opts)), "notc")) {
        return std::make_tuple(nullptr, "CLI error: --strict-types cannot be combined with --no-typecheck");
      } else {
        return xal_parse_cli(
          rem,
          al_put(opts, int64_t{9}, xal_tc_set_prefix(al_at_c<9>(opts), "strict"))
        );
      }
    } else if (al_equal(flag, "--no-typecheck")) {
      if (al_equal(xal_tc_get_prefix(al_at_c<9>(opts)), "strict")) {
        return std::make_tuple(nullptr, "CLI error: --strict-types cannot be combined with --no-typecheck");
      } else {
        return xal_parse_cli(
          rem,
          al_put(opts, int64_t{9}, xal_tc_set_prefix(al_at_c<9>(opts), "notc"))
        );
      }
    } else if (al_equal(flag, "-g") || al_equal(flag, "--debug-info")) {
      const auto cur = al_at_c<9>(opts);
      return xal_parse_cli(
        rem,
        al_put(opts, int64_t{9}, al_if((al_string_find(cur, "+dbg", int64_t{0}) >= int64_t{0}), [&]() { return cur; }, [&]() { return al_cat(cur, "+dbg"); }))
      );
    } else if (al_equal(flag, "--debug-prefix-map")) {
      if (al_is_null(rem)) {
        return std::make_tuple(nullptr, "Missing value for --debug-prefix-map");
      } else {
        const auto v = al_head(rem);
        if (al_string_find(v, "=", int64_t{0}) <= int64_t{0}) {
          return std::make_tuple(nullptr, al_cat("Invalid --debug-prefix-map (expected OLD=NEW with non-empty OLD): ", v));
        } else if (xal_dbg_ctrl_p(v, int64_t{0}, al_len(v))) {
          return std::make_tuple(nullptr, "Invalid --debug-prefix-map (control characters are not allowed)");
        } else {
          return xal_parse_cli(
            al_tail(rem),
            al_put(opts, int64_t{9}, al_cat(al_at_c<9>(opts), "+dmap:", xal_hex_encode_loop(v, int64_t{0}, al_len(v), nullptr)))
          );
        }
      }
    } else if (al_equal(flag, "--manifest")) {
      if (al_is_null(rem)) {
        return std::make_tuple(nullptr, "Missing value for --manifest");
      } else {
        return xal_parse_cli(al_tail(rem), al_put(opts, int64_t{0}, al_head(rem)));
      }
    } else if (al_equal(flag, "--out-elf") || al_equal(flag, "--out")) {
      if (al_is_null(rem)) {
        return std::make_tuple(nullptr, al_cat("Missing value for ", flag));
      } else {
        return xal_parse_cli(al_tail(rem), al_put(opts, int64_t{1}, al_head(rem)));
      }
    } else if (al_equal(flag, "--compiler")) {
      if (al_is_null(rem)) {
        return std::make_tuple(nullptr, "Missing value for --compiler");
      } else {
        return xal_parse_cli(al_tail(rem), al_put(opts, int64_t{2}, al_head(rem)));
      }
    } else if (al_equal(flag, "--cache-dir")) {
      if (al_is_null(rem)) {
        return std::make_tuple(nullptr, "Missing value for --cache-dir");
      } else {
        return xal_parse_cli(al_tail(rem), al_put(opts, int64_t{3}, al_head(rem)));
      }
    } else if (al_equal(flag, "--target")) {
      if (al_is_null(rem)) {
        return std::make_tuple(nullptr, "Missing value for --target");
      } else {
        const auto ntgt = xal_norm_target(al_head(rem));
        if (al_truthy(ntgt)) {
          return xal_parse_cli(al_tail(rem), al_put(opts, int64_t{8}, ntgt));
        } else {
          return std::make_tuple(nullptr, al_cat("Invalid --target (expected x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, or x86_64-pc-windows-msvc): ", al_head(rem)));
        }
      }
    } else if (al_equal(flag, "--workers")) {
      if (al_is_null(rem)) {
        return std::make_tuple(nullptr, "Missing value for --workers");
      } else {
        const auto [w, ok] = xal_parse_uint_slice(al_head(rem), int64_t{0}, al_len(al_head(rem)));
        if (al_truthy(ok) && (w >= int64_t{0}) && (w <= int64_t{64})) {
          return xal_parse_cli(al_tail(rem), al_put(opts, int64_t{4}, w));
        } else {
          return std::make_tuple(nullptr, al_cat("Invalid --workers (must be 0..64): ", al_head(rem)));
        }
      }
    } else if (al_equal(flag, "--bss-size")) {
      if (al_is_null(rem)) {
        return std::make_tuple(nullptr, "Missing value for --bss-size");
      } else {
        const auto [b, ok] = xal_parse_uint_slice(al_head(rem), int64_t{0}, al_len(al_head(rem)));
        if (al_truthy(ok) && (b >= int64_t{0}) && (b <= int64_t{268435456})) {
          return xal_parse_cli(al_tail(rem), al_put(opts, int64_t{5}, b));
        } else {
          return std::make_tuple(nullptr, al_cat("Invalid --bss-size (must be 0..268435456): ", al_head(rem)));
        }
      }
    } else {
      return std::make_tuple(nullptr, al_cat("Unknown argument: ", flag));
    }
  }
}

/// Encode a 4-bit nibble (0..15) as a lowercase hexadecimal ASCII byte for JSON escaping.
[[nodiscard]] std::string xalj_hex_nibble(int64_t v) {
  if (v < int64_t{10}) {
    return al_bytes_byte(al_fx_add(int64_t{48}, v));
  } else {
    return al_bytes_byte(al_fx_add(int64_t{87}, v));
  }
}

/// Escape a special or invalid byte into its JSON string escape sequence.
[[nodiscard]] std::string xalj_json_esc_char(int64_t cc) {
  if (cc == int64_t{92}) {
    return "\\\\";
  } else if (cc == int64_t{34}) {
    return "\\\"";
  } else if (cc == int64_t{10}) {
    return "\\n";
  } else if (cc == int64_t{13}) {
    return "\\r";
  } else if (cc == int64_t{9}) {
    return "\\t";
  } else {
    return al_cat("\\u00", xalj_hex_nibble((al_shr(cc, int64_t{4}) & int64_t{15})), xalj_hex_nibble((cc & int64_t{15})));
  }
}

/// Check whether byte i is in bounds and within the UTF-8 continuation range [lo, hi].
[[nodiscard]] bool xalj_cont_at_p(std::string s, int64_t i, int64_t n, int64_t lo, int64_t hi) {
  return ((i < n) && (al_at(s, i) >= lo) && (al_at(s, i) <= hi));
}

/// Length (2..4) of the strictly valid UTF-8 sequence starting at i whose lead
/// byte is >= 128, or 0 when the bytes there are not valid UTF-8 (overlong,
/// surrogate, > U+10FFFF, truncated, lone continuation).
[[nodiscard]] int64_t xalj_utf8_len(std::string s, int64_t i, int64_t n) {
  const auto c = al_at(s, i);
  if ((c >= int64_t{194}) && (c <= int64_t{223})) {
    if (xalj_cont_at_p(s, al_fx_add(i, int64_t{1}), n, int64_t{128}, int64_t{191})) {
      return int64_t{2};
    } else {
      return int64_t{0};
    }
  } else if (c == int64_t{224}) {
    if (xalj_cont_at_p(s, al_fx_add(i, int64_t{1}), n, int64_t{160}, int64_t{191}) &&
      xalj_cont_at_p(s, al_fx_add(i, int64_t{2}), n, int64_t{128}, int64_t{191})) {
      return int64_t{3};
    } else {
      return int64_t{0};
    }
  } else if (c == int64_t{237}) {
    if (xalj_cont_at_p(s, al_fx_add(i, int64_t{1}), n, int64_t{128}, int64_t{159}) &&
      xalj_cont_at_p(s, al_fx_add(i, int64_t{2}), n, int64_t{128}, int64_t{191})) {
      return int64_t{3};
    } else {
      return int64_t{0};
    }
  } else if ((c >= int64_t{225}) && (c <= int64_t{239})) {
    if (xalj_cont_at_p(s, al_fx_add(i, int64_t{1}), n, int64_t{128}, int64_t{191}) &&
      xalj_cont_at_p(s, al_fx_add(i, int64_t{2}), n, int64_t{128}, int64_t{191})) {
      return int64_t{3};
    } else {
      return int64_t{0};
    }
  } else if (c == int64_t{240}) {
    if (xalj_cont_at_p(s, al_fx_add(i, int64_t{1}), n, int64_t{144}, int64_t{191}) &&
      xalj_cont_at_p(s, al_fx_add(i, int64_t{2}), n, int64_t{128}, int64_t{191}) &&
      xalj_cont_at_p(s, al_fx_add(i, int64_t{3}), n, int64_t{128}, int64_t{191})) {
      return int64_t{4};
    } else {
      return int64_t{0};
    }
  } else if (c == int64_t{244}) {
    if (xalj_cont_at_p(s, al_fx_add(i, int64_t{1}), n, int64_t{128}, int64_t{143}) &&
      xalj_cont_at_p(s, al_fx_add(i, int64_t{2}), n, int64_t{128}, int64_t{191}) &&
      xalj_cont_at_p(s, al_fx_add(i, int64_t{3}), n, int64_t{128}, int64_t{191})) {
      return int64_t{4};
    } else {
      return int64_t{0};
    }
  } else if ((c >= int64_t{241}) && (c <= int64_t{243})) {
    if (xalj_cont_at_p(s, al_fx_add(i, int64_t{1}), n, int64_t{128}, int64_t{191}) &&
      xalj_cont_at_p(s, al_fx_add(i, int64_t{2}), n, int64_t{128}, int64_t{191}) &&
      xalj_cont_at_p(s, al_fx_add(i, int64_t{3}), n, int64_t{128}, int64_t{191})) {
      return int64_t{4};
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// Valid UTF-8 passes through unchanged; every byte of an invalid sequence
/// becomes \u00XX; quote, backslash and controls are escaped.
[[nodiscard]] std::string xalj_json_esc_loop(std::string s, int64_t i, int64_t n, int64_t seg, XalStrlist acc) {
  if (i >= n) {
    const auto acc2 = al_if((i > seg), [&]() { return al_cons(al_sub(s, seg, i), acc); }, [&]() { return acc; });
    return al_bytes_concat(al_reverse(acc2));
  } else {
    const auto cc = al_at(s, i);
    if (cc < int64_t{128}) {
      if ((cc == int64_t{34}) || (cc == int64_t{92}) || (cc < int64_t{32})) {
        const auto acc2 = al_if((i > seg), [&]() { return al_cons(al_sub(s, seg, i), acc); }, [&]() { return acc; });
        return xalj_json_esc_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(i, int64_t{1}),
          al_cons(xalj_json_esc_char(cc), acc2)
        );
      } else {
        return xalj_json_esc_loop(s, al_fx_add(i, int64_t{1}), n, seg, acc);
      }
    } else {
      const auto ul = xalj_utf8_len(s, i, n);
      if (ul > int64_t{0}) {
        return xalj_json_esc_loop(s, al_fx_add(i, ul), n, seg, acc);
      } else {
        const auto acc2 = al_if((i > seg), [&]() { return al_cons(al_sub(s, seg, i), acc); }, [&]() { return acc; });
        return xalj_json_esc_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(i, int64_t{1}),
          al_cons(xalj_json_esc_char(cc), acc2)
        );
      }
    }
  }
}

/// Wrapper delegating JSON string escaping to the UTF-8-aware xalj-json-esc-loop.
[[nodiscard]] std::string xal_json_esc_loop(std::string s, int64_t i, int64_t n, XalStrlist acc) {
  return xalj_json_esc_loop(s, i, n, i, acc);
}

/// Format a string as a double-quoted JSON string literal.
[[nodiscard]] std::string xal_json_str(std::string s) {
  return al_bytes_concat(al_list("\"", xal_json_esc_loop(s, int64_t{0}, al_len(s), nullptr), "\""));
}

/// Format a Lisp boolean as JSON 'true' or 'false'.
[[nodiscard]] std::string xal_json_bool(bool b) {
  if (b) {
    return "true";
  } else {
    return "false";
  }
}

/// True when `tgt` uses the archive/object-cache build summary schema (Darwin, iOS, iOS-Sim, Win64).
// local
[[nodiscard]] bool xal_ext_summary_target_p(std::string tgt) {
  return (al_equal(tgt, "aarch64-apple-darwin") ||
    al_equal(tgt, "aarch64-apple-ios") ||
    al_equal(tgt, "aarch64-apple-ios-sim") ||
    al_equal(tgt, "x86_64-pc-windows-msvc"));
}

/// Print pretty-printed JSON build statistics (object/archive for Apple/Win64, whole-program -g ELF, or XAO ELF for Linux).
// effects: !io
[[nodiscard]] AlVal xal_print_build_json(std::vector<AlVal> st) {
  const auto tgt = al_vec_get_or(st, int64_t{25}, "");
  if (al_equal(tgt, "linux-dbg-elf")) {
    return al_print(al_bytes_concat(al_list(
      "{\n",
      "  \"target\": ",
      xal_json_str(al_vec_get_or(st, int64_t{26}, "")),
      ",\n",
      "  \"cache_mode\": \"whole_program_dbg_elf\",\n",
      "  \"out_elf\": ",
      xal_json_str(al_at_c<0>(st)),
      ",\n",
      "  \"manifest\": ",
      xal_json_str(al_at_c<1>(st)),
      ",\n",
      "  \"compiler\": ",
      xal_json_str(al_at_c<2>(st)),
      ",\n",
      "  \"cache_dir\": ",
      xal_json_str(al_at_c<3>(st)),
      ",\n",
      "  \"total_modules\": ",
      al_str(al_at_c<4>(st)),
      ",\n",
      "  \"elf_hit\": ",
      xal_json_bool(al_truthy(al_at_c<11>(st))),
      ",\n",
      "  \"hits\": ",
      al_str(al_at_c<7>(st)),
      ",\n",
      "  \"misses\": ",
      al_str(al_at_c<8>(st)),
      ",\n",
      "  \"scan_ms\": ",
      xal_fmt_ms10(al_at_c<13>(st)),
      ",\n",
      "  \"compile_ms\": ",
      xal_fmt_ms10(al_at_c<14>(st)),
      ",\n",
      "  \"link_ms\": ",
      xal_fmt_ms10(al_at_c<16>(st)),
      ",\n",
      "  \"total_ms\": ",
      xal_fmt_ms10(al_at_c<17>(st)),
      ",\n",
      "  \"elf_bytes\": ",
      al_str(al_at_c<18>(st)),
      "\n",
      "}"
    )));
  } else if (xal_ext_summary_target_p(tgt)) {
    return al_print(al_bytes_concat(al_list(
      "{\n",
      "  \"target\": ",
      xal_json_str(tgt),
      ",\n",
      "  \"out_path\": ",
      xal_json_str(al_at_c<0>(st)),
      ",\n",
      "  \"manifest\": ",
      xal_json_str(al_at_c<1>(st)),
      ",\n",
      "  \"compiler\": ",
      xal_json_str(al_at_c<2>(st)),
      ",\n",
      "  \"cache_dir\": ",
      xal_json_str(al_at_c<3>(st)),
      ",\n",
      "  \"total_modules\": ",
      al_str(al_at_c<4>(st)),
      ",\n",
      "  \"mod_parse_hits\": ",
      al_str(al_at_c<7>(st)),
      ",\n",
      "  \"mod_parse_misses\": ",
      al_str(al_at_c<8>(st)),
      ",\n",
      "  \"obj_hit\": ",
      xal_json_bool(al_truthy(al_at_c<11>(st))),
      ",\n",
      "  \"scan_ms\": ",
      xal_fmt_ms10(al_at_c<13>(st)),
      ",\n",
      "  \"compile_ms\": ",
      xal_fmt_ms10(al_at_c<14>(st)),
      ",\n",
      "  \"link_ms\": ",
      xal_fmt_ms10(al_at_c<16>(st)),
      ",\n",
      "  \"total_ms\": ",
      xal_fmt_ms10(al_at_c<17>(st)),
      ",\n",
      "  \"out_bytes\": ",
      al_str(al_at_c<18>(st)),
      ",\n",
      "  \"obj_bytes\": ",
      al_str(al_at_c<19>(st)),
      ",\n",
      "  \"link_plan\": ",
      xal_json_str(al_vec_get_or(st, int64_t{26}, "")),
      "\n",
      "}"
    )));
  } else {
    return al_print(al_bytes_concat(al_list(
      "{\n",
      "  \"out_elf\": ",
      xal_json_str(al_at_c<0>(st)),
      ",\n",
      "  \"manifest\": ",
      xal_json_str(al_at_c<1>(st)),
      ",\n",
      "  \"compiler\": ",
      xal_json_str(al_at_c<2>(st)),
      ",\n",
      "  \"cache_dir\": ",
      xal_json_str(al_at_c<3>(st)),
      ",\n",
      "  \"total_objects\": ",
      al_str(al_at_c<4>(st)),
      ",\n",
      "  \"user_objects\": ",
      al_str(al_at_c<5>(st)),
      ",\n",
      "  \"include_stdlib\": ",
      xal_json_bool(al_truthy(al_at_c<6>(st))),
      ",\n",
      "  \"hits\": ",
      al_str(al_at_c<7>(st)),
      ",\n",
      "  \"misses\": ",
      al_str(al_at_c<8>(st)),
      ",\n",
      "  \"user_hits\": ",
      al_str(al_at_c<9>(st)),
      ",\n",
      "  \"user_misses\": ",
      al_str(al_at_c<10>(st)),
      ",\n",
      "  \"rt_hit\": ",
      xal_json_bool(al_truthy(al_at_c<11>(st))),
      ",\n",
      "  \"stdlib_hit\": ",
      xal_json_bool(al_truthy(al_at_c<12>(st))),
      ",\n",
      "  \"scan_ms\": ",
      xal_fmt_ms10(al_at_c<13>(st)),
      ",\n",
      "  \"compile_ms\": ",
      xal_fmt_ms10(al_at_c<14>(st)),
      ",\n",
      "  \"load_ms\": ",
      xal_fmt_ms10(al_at_c<15>(st)),
      ",\n",
      "  \"link_ms\": ",
      xal_fmt_ms10(al_at_c<16>(st)),
      ",\n",
      "  \"total_ms\": ",
      xal_fmt_ms10(al_at_c<17>(st)),
      ",\n",
      "  \"elf_bytes\": ",
      al_str(al_at_c<18>(st)),
      ",\n",
      "  \"code_bytes\": ",
      al_str(al_at_c<19>(st)),
      ",\n",
      "  \"data_bytes\": ",
      al_str(al_at_c<20>(st)),
      ",\n",
      "  \"symbols\": ",
      al_str(al_at_c<21>(st)),
      ",\n",
      "  \"exports\": ",
      al_str(al_at_c<22>(st)),
      ",\n",
      "  \"rel32\": ",
      al_str(al_at_c<23>(st)),
      ",\n",
      "  \"rel64\": ",
      al_str(al_at_c<24>(st)),
      "\n",
      "}"
    )));
  }
}

/// Print a concise single-line human-readable build summary with size, cache hits, and stage timings.
// effects: !io
[[nodiscard]] AlVal xal_print_build_text(std::vector<AlVal> st) {
  const auto tgt = al_vec_get_or(st, int64_t{25}, "");
  if (al_equal(tgt, "linux-dbg-elf")) {
    return al_print(al_bytes_concat(al_list(
      "Built ",
      al_at_c<0>(st),
      " (",
      al_str(al_at_c<18>(st)),
      " B, ",
      al_str(al_at_c<4>(st)),
      " modules, whole-program -g ELF cache ",
      (al_truthy(al_at_c<11>(st)) ? "hit" : "miss"),
      ") in ",
      xal_fmt_ms10(al_at_c<17>(st)),
      " ms (scan=",
      xal_fmt_ms10(al_at_c<13>(st)),
      ", compile=",
      xal_fmt_ms10(al_at_c<14>(st)),
      ", link=",
      xal_fmt_ms10(al_at_c<16>(st)),
      ")"
    )));
  } else if (xal_ext_summary_target_p(tgt)) {
    return al_print(al_bytes_concat(al_list(
      "Built ",
      al_at_c<0>(st),
      " (",
      al_str(al_at_c<18>(st)),
      " B, ",
      al_str(al_at_c<4>(st)),
      " modules, parse cache ",
      al_str(al_at_c<7>(st)),
      "/",
      al_str(al_at_c<4>(st)),
      " hits, obj=",
      (al_truthy(al_at_c<11>(st)) ? "hit" : "miss"),
      ") in ",
      xal_fmt_ms10(al_at_c<17>(st)),
      " ms (scan=",
      xal_fmt_ms10(al_at_c<13>(st)),
      ", compile=",
      xal_fmt_ms10(al_at_c<14>(st)),
      ", link=",
      xal_fmt_ms10(al_at_c<16>(st)),
      ")"
    )));
  } else {
    return al_print(al_bytes_concat(al_list(
      "Built ",
      al_at_c<0>(st),
      " (",
      al_str(al_at_c<18>(st)),
      " B, ",
      al_str(al_at_c<5>(st)),
      " engines, cache ",
      al_str(al_at_c<7>(st)),
      "/",
      al_str(al_at_c<4>(st)),
      " hits) in ",
      xal_fmt_ms10(al_at_c<17>(st)),
      " ms (scan=",
      xal_fmt_ms10(al_at_c<13>(st)),
      ", compile=",
      xal_fmt_ms10(al_at_c<14>(st)),
      ", load=",
      xal_fmt_ms10(al_at_c<15>(st)),
      ", link=",
      xal_fmt_ms10(al_at_c<16>(st)),
      ")"
    )));
  }
}

/// Self-test verifying XAO1 symbol escaping/unescaping (including empty \e and special bytes) across XAO7 round-trips.
[[nodiscard]] AlVal xal_st_name_escape() {
  const auto txt = al_cat("XAO1 o_esc_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:a\\sb\\tc\\nd\\r\\\\e;\"|#:,é% 0\n", "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nEXPORT a\\sb xclo:a\\sb @cdata+0 1\nEXPORT \\e xclo: @cdata+0 1\nEND\n");
  const auto [o1, e1] = xal_parse_xao1(txt);
  if (al_truthy(e1)) {
    return al_cat("name-escape parse: ", e1);
  } else {
    const auto defs = al_at_c<7>(o1);
    const auto [q1, d1] = xal_decode_xao2(xal_encode_xao2(o1));
    if (al_truthy(d1)) {
      return al_cat("name-escape XAO7 round trip: ", d1);
    } else {
      const auto s1 = xal_serialize_xao1(q1);
      if (al_string_find(s1, "TEXT_DEF xfn:a\\sb\\tc\\nd\\r\\\\e", int64_t{0}) < int64_t{0}) {
        return "name-escape: serializer did not re-escape names";
      } else if (al_string_find(s1, "EXPORT \\e xclo: ", int64_t{0}) < int64_t{0}) {
        return "name-escape: empty name not re-escaped";
      } else {
        const auto [o2, e2] = xal_parse_xao1(s1);
        if (al_truthy(e2) || (!(al_equal(al_at_c<7>(o2), defs)))) {
          return "name-escape: serialize/parse round trip differs";
        } else {
          const auto [_o3, e3] = xal_parse_xao1("XAO1 o_bad_\nTEXT_DEF xfn:a\\q 0\nEND\n");
          if (al_is_null(e3)) {
            return "name-escape: malformed escape accepted";
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

/// Cache identity self-tests: SHA-256 keys, key sensitivity, old-format caches ignored, stale temp reaping
/// Check that a string is a 64-character lowercase hexadecimal SHA-256 digest.
[[nodiscard]] bool xal_st_hex_ok_p(std::string h) {
  return ((al_len(h) == int64_t{64}) && al_equal(h, al_string_downcase(h)));
}

/// Self-test verifying SHA-256 content keys, manifest key sensitivity, length-prefixed multi-hashing, scanner-version sig invalidation, and bumped cache filenames.
[[nodiscard]] AlVal xal_st_cache_checks_1() {
  const auto src_a = "(def f () 1)";
  const auto ha = xal_hash16(src_a);
  const auto fa = al_list(std::vector<AlVal>{int64_t{0}, "m/a.aln", int64_t{12}, int64_t{7}, ha});
  const auto fb = al_list(
    std::vector<AlVal>{
      int64_t{0},
      "m/a.aln",
      int64_t{12},
      int64_t{7},
      xal_hash16("(def f () 2)"),
    }
  );
  const auto k1 = xal_manifest_key("ck", fa);
  const auto k2 = xal_manifest_key("ck", fb);
  const auto k3 = xal_manifest_key("ck2", fa);
  const auto eh = xal_sig_entry_hash(ha);
  const auto sum_cur = xal_scan_summary(src_a, int64_t{12}, int64_t{7}, ha);
  const auto sum_stale = std::vector<AlVal>{
    int64_t{12},
    int64_t{7},
    ha,
    al_at_c<3>(sum_cur),
    al_at_c<4>(sum_cur),
    al_at_c<5>(sum_cur),
    al_at_c<6>(sum_cur),
    al_at_c<7>(sum_cur),
    al_at_c<8>(sum_cur),
    al_at_c<9>(sum_cur),
    al_at_c<10>(sum_cur),
  };
  const auto b_stale = xal_enc_sig_entries(
    al_list("m/a.aln"),
    al_put(AlMap{}, "m/a.aln", sum_stale),
    al_list(al_bytes_u32(int64_t{1}), "XSG8")
  );
  const auto m_stale = xal_dec_sig_entries(b_stale, int64_t{8}, al_len(b_stale), int64_t{1}, AlMap{});
  const auto b_cur = xal_enc_sig_entries(
    al_list("m/a.aln"),
    al_put(AlMap{}, "m/a.aln", sum_cur),
    al_list(al_bytes_u32(int64_t{1}), "XSG8")
  );
  const auto m_cur = xal_dec_sig_entries(b_cur, int64_t{8}, al_len(b_cur), int64_t{1}, AlMap{});
  const auto p_stale = xal_prep_sources(al_list("m/a.aln"), fa, m_stale, nullptr, nullptr, AlMap{}, nullptr);
  const auto p_cur = xal_prep_sources(al_list("m/a.aln"), fa, m_cur, nullptr, nullptr, AlMap{}, nullptr);
  if (!(al_equal(xal_hash16("abc"), "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad") &&
    al_equal(xal_sha256_hex(""), "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855") &&
    al_equal(xal_hash8("abc"), "ba7816bf"))) {
    return "cache self-test: unexpected SHA-256 hex encoding";
  } else if (!(al_truthy(xal_valid_plan_path_p("/cache/object.xao2", "/cache")) &&
    al_truthy(xal_valid_plan_path_p("/cache/.object", "/cache/")) &&
    al_truthy(xal_valid_plan_path_p("nested/object.xao2", ".")) &&
    (!(al_truthy(xal_valid_plan_path_p("/cache2/object.xao2", "/cache")))) &&
    (!(al_truthy(xal_valid_plan_path_p("/cache/nested/object.xao2", "/cache")))) &&
    (!(al_truthy(xal_valid_plan_path_p("/cache/..", "/cache/")))) &&
    (!(al_truthy(xal_valid_plan_path_p("/cache/", "/cache")))) &&
    (!(al_truthy(xal_valid_plan_path_p("/object.xao2", ".")))) &&
    (!(al_truthy(xal_valid_plan_path_p("nested//object.xao2", ".")))) &&
    (!(al_truthy(xal_valid_plan_path_p("nested/", ".")))) &&
    (!(al_truthy(xal_valid_plan_path_p(al_cat("object", al_bytes_byte(int64_t{0})), ".")))))) {
    return "cache self-test: plan path validation mismatch";
  } else if (!xal_st_hex_ok_p(k1)) {
    return "cache self-test: manifest key is not a 256-bit hex digest";
  } else if (al_equal(k1, k2)) {
    return "cache self-test: manifest key unchanged after a one-byte source change";
  } else if (al_equal(k1, k3)) {
    return "cache self-test: manifest key ignores the compiler key";
  } else if (al_equal(xal_hash16("(def f () 1)"), xal_hash16("(def f () 2)"))) {
    return "cache self-test: source hash ignores a one-byte change";
  } else if (al_equal(xal_hash16_multi(al_list("ab", "c")), xal_hash16_multi(al_list("a", "bc")))) {
    return "cache self-test: multi-key encoding is ambiguous";
  } else if ((!xal_st_hex_ok_p(eh)) || al_equal(eh, ha)) {
    return "cache self-test: sig entry hash did not mix scanner version";
  } else if ((!(al_len(al_at_c<2>(p_stale)) == int64_t{0})) ||
    (!(xal_list_len(al_at_c<3>(p_stale)) == int64_t{1}))) {
    return "cache self-test: stale pre-versioning XSG8 entry was not invalidated";
  } else if ((!(al_len(al_at_c<2>(p_cur)) == int64_t{1})) || (!al_is_null(al_at_c<3>(p_cur)))) {
    return "cache self-test: current-version XSG8 entry did not hit";
  } else if (al_equal(xal_plan_file_name(), "_plan_v1.bin")) {
    return "cache self-test: plan cache format not bumped";
  } else if (al_equal(xal_sig_file_name(), "_sigs_v5.bin")) {
    return "cache self-test: sig cache format not bumped";
  } else {
    return nullptr;
  }
}

/// Self-test verifying private cache dir validation, stale .tmp_ reaping, legacy-format cleanup, and preservation of user files.
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xal_st_cache_dir_checks(std::string td) {
  const auto old_t = xal_path_join(td, ".tmp_mall_123.aln");
  const auto new_t = xal_path_join(td, ".tmp_mall_456.aln");
  const auto keep = xal_path_join(td, "keep_x.xao2");
  const auto oldp = xal_path_join(td, "_plan_v1.bin");
  const auto olds = xal_path_join(td, "_sigs_v5.bin");
  const auto oldo = xal_path_join(td, "mod_0123456789abcdef.xao2");
  const auto newo = xal_path_join(td, al_cat("mod_", xal_hash16("k"), ".xao2"));
  const auto w6 = al_try([=]() -> AlVal {
    return bytes_write_file("x", oldo, int64_t{384});
  });
  const auto look = xal_path_join(td, "notes_0123456789abcdef.xao2");
  const auto look2 = xal_path_join(td, "_sigs_v3.bin");
  const auto orph = xal_path_join(td, "xif_0123456789abcdef.xif.mac");
  const auto wl = al_try([=]() -> AlVal {
    return bytes_write_file("user", look, int64_t{384});
  });
  const auto wl2 = al_try([=]() -> AlVal {
    return bytes_write_file("user", look2, int64_t{384});
  });
  const auto wm = al_try([=]() -> AlVal {
    return bytes_write_file("m", orph, int64_t{384});
  });
  const auto wm1 = al_try([=]() -> AlVal {
    return bytes_write_file("m", al_cat(oldp, ".mac"), int64_t{384});
  });
  const auto wm2 = al_try([=]() -> AlVal {
    return bytes_write_file("m", al_cat(olds, ".mac"), int64_t{384});
  });
  const auto wm3 = al_try([=]() -> AlVal {
    return bytes_write_file("m", al_cat(oldo, ".mac"), int64_t{384});
  });
  const auto w7 = al_try([=]() -> AlVal {
    return bytes_write_file("x", newo, int64_t{384});
  });
  const auto mk = xal_path_join(td, ".alien-cache-marker");
  const auto w8 = al_try([=]() -> AlVal {
    return bytes_write_file("marker", mk, int64_t{384});
  });
  const auto w1 = al_try([=]() -> AlVal {
    return bytes_write_file("x", old_t, int64_t{384});
  });
  const auto w2 = al_try([=]() -> AlVal {
    return bytes_write_file("x", new_t, int64_t{384});
  });
  const auto w3 = al_try([=]() -> AlVal {
    return bytes_write_file("x", keep, int64_t{384});
  });
  const auto w4 = al_try([=]() -> AlVal {
    return bytes_write_file("XPL1garbage-garbage-garbage-garbage", oldp, int64_t{384});
  });
  const auto w5 = al_try([=]() -> AlVal {
    return bytes_write_file("XSG6garbage", olds, int64_t{384});
  });
  [[maybe_unused]] const auto _t = al_sys_exec(al_list("/usr/bin/touch", "-d", "3 hours ago", old_t, keep), "");
  if (!(al_eq(al_at_c<0>(w1), al_sym("ok")) &&
    al_eq(al_at_c<0>(w2), al_sym("ok")) &&
    al_eq(al_at_c<0>(w3), al_sym("ok")) &&
    al_eq(al_at_c<0>(w4), al_sym("ok")) &&
    al_eq(al_at_c<0>(w5), al_sym("ok")) &&
    al_eq(al_at_c<0>(w6), al_sym("ok")) &&
    al_eq(al_at_c<0>(w7), al_sym("ok")) &&
    al_eq(al_at_c<0>(w8), al_sym("ok")) &&
    al_eq(al_at_c<0>(wl), al_sym("ok")) &&
    al_eq(al_at_c<0>(wl2), al_sym("ok")) &&
    al_eq(al_at_c<0>(wm), al_sym("ok")) &&
    al_eq(al_at_c<0>(wm1), al_sym("ok")) &&
    al_eq(al_at_c<0>(wm2), al_sym("ok")) &&
    al_eq(al_at_c<0>(wm3), al_sym("ok")))) {
    return "cache self-test: cannot create fixtures";
  } else if (al_is_null(xal_prepare_cache_dir(td))) {
    return "cache self-test: private cache dir rejected";
  } else if (al_truthy(al_sys_stat(old_t))) {
    return "cache self-test: stale .tmp_ file was not reaped";
  } else if (al_is_null(al_sys_stat(new_t))) {
    return "cache self-test: fresh .tmp_ file was reaped";
  } else if (al_is_null(al_sys_stat(keep))) {
    return "cache self-test: non-temp cache file was reaped";
  } else if (al_truthy(al_sys_stat(oldp))) {
    return "cache self-test: old-format plan file was not removed";
  } else if (al_truthy(al_sys_stat(olds))) {
    return "cache self-test: old-format sig file was not removed";
  } else if (al_truthy(al_sys_stat(oldo))) {
    return "cache self-test: old-format 16-hex object was not removed";
  } else if (al_truthy(al_sys_stat(al_cat(oldp, ".mac")))) {
    return "cache self-test: old-format plan sidecar was left behind";
  } else if (al_truthy(al_sys_stat(al_cat(olds, ".mac")))) {
    return "cache self-test: old-format sig sidecar was left behind";
  } else if (al_truthy(al_sys_stat(al_cat(oldo, ".mac")))) {
    return "cache self-test: old-format object sidecar was left behind";
  } else if (al_truthy(al_sys_stat(orph))) {
    return "cache self-test: orphan old-format sidecar was not removed";
  } else if (al_is_null(al_sys_stat(look))) {
    return "cache self-test: look-alike user .xao2 without sidecar was deleted";
  } else if (al_is_null(al_sys_stat(look2))) {
    return "cache self-test: look-alike user _sigs_v3.bin without sidecar was deleted";
  } else if (al_is_null(al_sys_stat(newo))) {
    return "cache self-test: current-format 64-hex object was removed";
  } else if (al_is_null(al_sys_stat(mk))) {
    return "cache self-test: Makefile .alien-cache-marker was removed";
  } else {
    const auto key = "0123456789abcdef0123456789abcdef0123456789abcdef";
    const auto sg = al_try([=]() -> AlVal {
      return xal_load_sig_cache(key, xal_path_join(td, xal_sig_file_name()));
    });
    const auto pl = al_try([=]() -> AlVal {
      return xal_try_load_plan(key, xal_path_join(td, xal_plan_file_name()), xal_hash16("m"), td);
    });
    if (!(al_eq(al_at_c<0>(sg), al_sym("ok")) &&
      (xal_list_len(al_map_keys(al_at_c<1>(sg))) == int64_t{0}))) {
      return "cache self-test: old-format sig cache was not ignored";
    } else if (!(al_eq(al_at_c<0>(pl), al_sym("ok")))) {
      return "cache self-test: old-format plan cache was not ignored";
    } else {
      return nullptr;
    }
  }
}

/// A refused (group-writable or symlinked/traversal) cache dir must be left untouched: no reaping or subdir creation.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xal_st_refused_dir_check(std::string td) {
  const auto bad = xal_path_join(td, "refused");
  const auto t1 = xal_path_join(bad, ".tmp_old_1.aln");
  const auto o1 = xal_path_join(bad, "_plan_v1.bin");
  const auto victim = xal_path_join(td, "refused_sym_victim");
  const auto exsub = xal_path_join(victim, "existing_sub");
  const auto reald = xal_path_join(td, "refused_real_dir");
  const auto symc = xal_path_join(td, "refused_sym_cache");
  const auto dang = xal_path_join(td, "refused_dang_sym");
  [[maybe_unused]] const auto _m = al_sys_exec(al_list("/bin/mkdir", "-m", "770", bad), "");
  [[maybe_unused]] const auto _mv = al_sys_exec(al_list("/bin/mkdir", "-m", "700", victim), "");
  [[maybe_unused]] const auto _me = al_sys_exec(al_list("/bin/mkdir", "-m", "700", exsub), "");
  [[maybe_unused]] const auto _mr = al_sys_exec(al_list("/bin/mkdir", "-m", "700", reald), "");
  [[maybe_unused]] const auto _ln = al_sys_exec(al_list("/bin/ln", "-s", "--", victim, symc), "");
  [[maybe_unused]] const auto _lnd = al_sys_exec(al_list("/bin/ln", "-s", "--", xal_path_join(victim, "nonexistent"), dang), "");
  const auto w1 = al_try([=]() -> AlVal {
    return bytes_write_file("x", t1, int64_t{384});
  });
  const auto w2 = al_try([=]() -> AlVal {
    return bytes_write_file("x", o1, int64_t{384});
  });
  [[maybe_unused]] const auto _t = al_sys_exec(al_list("/usr/bin/touch", "-d", "3 hours ago", t1), "");
  [[maybe_unused]] const auto _c = al_sys_exec(al_list("/bin/chmod", "770", bad), "");
  const auto exe = al_head(al_sys_argv());
  const auto comp = xal_path_join(td, "refused_sym_fake_comp");
  const auto src = xal_path_join(td, "refused_sym_u.aln");
  const auto man = xal_path_join(td, "refused_sym_m.manifest");
  const auto wc = al_try([=]() -> AlVal {
    return bytes_write_file("fake", comp, int64_t{448});
  });
  const auto ws = al_try([=]() -> AlVal {
    return bytes_write_file("(def main () 0)\n", src, int64_t{384});
  });
  const auto wm = al_try([=]() -> AlVal {
    return bytes_write_file(al_cat(src, "\n"), man, int64_t{384});
  });
  const auto out_ex = xal_path_join(td, "refused_sym_out.elf");
  const auto r_cwd = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "CDPATH=; cd -- \"$1\" && shift && exec -- \"$@\"",
    "_",
    symc,
    exe,
    "--manifest",
    man,
    "--out-elf",
    out_ex,
    "--compiler",
    comp,
    "--cache-dir",
    "rel_sub"
  ), "");
  const auto r_cwd_ex = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "CDPATH=; cd -- \"$1\" && shift && exec -- \"$@\"",
    "_",
    symc,
    exe,
    "--manifest",
    man,
    "--out-elf",
    out_ex,
    "--compiler",
    comp,
    "--cache-dir",
    "existing_sub"
  ), "");
  const auto pf_sym = [&]() -> AlVal {
    const auto [st, _d, _k, _s, _si] = xal_preflight_build(xal_path_join(symc, "existing_sub"), out_ex);
    return st;
  }();
  const auto pf_dot = [&]() -> AlVal {
    const auto [st, _d, _k, _s, _si] = xal_preflight_build(
      xal_path_join(td, "refused_real_dir/../refused_sym_cache/existing_sub"),
      out_ex
    );
    return st;
  }();
  if (!(al_eq(al_at_c<0>(w1), al_sym("ok")) &&
    al_eq(al_at_c<0>(w2), al_sym("ok")) &&
    al_eq(al_at_c<0>(wc), al_sym("ok")) &&
    al_eq(al_at_c<0>(ws), al_sym("ok")) &&
    al_eq(al_at_c<0>(wm), al_sym("ok")))) {
    return "refused-dir self-test: cannot create fixtures";
  } else if (al_truthy(xal_prepare_cache_dir(bad))) {
    return "refused-dir self-test: group-writable cache dir was accepted";
  } else if (al_is_null(al_sys_stat(t1))) {
    return "refused-dir self-test: stale .tmp_ file deleted in a refused dir";
  } else if (al_is_null(al_sys_stat(o1))) {
    return "refused-dir self-test: old-format file deleted in a refused dir";
  } else if (al_truthy(xal_prepare_cache_dir(symc))) {
    return "refused-dir self-test: direct symlink cache dir was accepted";
  } else if (al_truthy(xal_prepare_cache_dir(xal_path_join(symc, "sub")))) {
    return "refused-dir self-test: child of symlink cache dir was accepted";
  } else if (al_truthy(xal_prepare_cache_dir(xal_path_join(td, "refused_ghost/../refused_sym_cache/sub")))) {
    return "refused-dir self-test: ghost/../sym_cache/sub traversal was accepted";
  } else if (al_truthy(xal_prepare_cache_dir(xal_path_join(td, "refused_ghost/../refused_sym_cache/..")))) {
    return "refused-dir self-test: ghost/../sym_cache/.. traversal was accepted";
  } else if (al_truthy(xal_prepare_cache_dir(xal_path_join(td, "refused_ghost/../refused_dang_sym/..")))) {
    return "refused-dir self-test: ghost/../dang_sym/.. dangling symlink traversal was accepted";
  } else if (al_truthy(xal_prepare_cache_dir(xal_path_join(td, "refused_ghost/../refused_dang_sym/../sub")))) {
    return "refused-dir self-test: ghost/../dang_sym/../sub dangling symlink traversal was accepted";
  } else if (!(al_eq(pf_sym, al_sym("bad-cache")))) {
    return "refused-dir self-test: xal-preflight-build accepted existing 0700 dir under symlink parent";
  } else if (!(al_eq(pf_dot, al_sym("bad-cache")))) {
    return "refused-dir self-test: xal-preflight-build accepted real_dir/../sym_cache/existing_sub";
  } else if (al_head(r_cwd) == int64_t{0}) {
    return "refused-dir self-test: relative --cache-dir in symlinked CWD was accepted";
  } else if (al_head(r_cwd_ex) == int64_t{0}) {
    return "refused-dir self-test: relative existing --cache-dir in symlinked CWD was accepted";
  } else if (al_truthy(al_sys_stat(xal_path_join(victim, "sub")))) {
    return "refused-dir self-test: sub dir created inside symlink target";
  } else if (al_truthy(al_sys_stat(xal_path_join(victim, "rel_sub")))) {
    return "refused-dir self-test: rel_sub created inside symlink target via CWD";
  } else {
    return nullptr;
  }
}

/// Self-test assertion requiring xal-output-cache-alias to reject an aliased output path with the expected diagnostic.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xal_st_alias_expect_hit(std::string label, std::string out, auto cdir, auto kfile, auto pfile, auto sdir, std::string want_sub) {
  const auto [hit, err] = xal_output_cache_alias(out, cdir, kfile, pfile, sdir);
  if (al_truthy(err)) {
    return al_cat("cache-alias self-test (", label, "): unexpected check error: ", err);
  } else if (al_is_null(hit)) {
    return al_cat("cache-alias self-test (", label, "): aliased output was accepted: ", out);
  } else if (al_string_find(hit, want_sub, int64_t{0}) < int64_t{0}) {
    return al_cat("cache-alias self-test (", label, "): expected '", want_sub, "' in: ", hit);
  } else {
    return nullptr;
  }
}

/// Self-test assertion requiring xal-output-cache-alias to accept a valid non-aliasing output path.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xal_st_alias_expect_ok(std::string label, std::string out, auto cdir, auto kfile, auto pfile, auto sdir) {
  const auto [hit, err] = xal_output_cache_alias(out, cdir, kfile, pfile, sdir);
  if (al_truthy(err)) {
    return al_cat("cache-alias self-test (", label, "): unexpected check error: ", err);
  } else if (al_truthy(hit)) {
    return al_cat("cache-alias self-test (", label, "): valid output rejected: ", hit);
  } else {
    return nullptr;
  }
}

/// End-to-end CLI self-test asserting that alien-link rejects an aliased --out-elf before writing or staging.
// effects: !exec
[[nodiscard]] AlVal xal_st_cli_alias_reject(std::string label, std::string exe, auto kf, std::string man, std::string comp, std::string cdir, std::string out, std::string want_sub) {
  const auto cmd = [&]() -> AlVal {
    if (al_truthy(kf)) {
      return al_list(
        "/usr/bin/env",
        al_cat("ALIEN_XAO_KEY_FILE=", kf),
        exe,
        "--manifest",
        man,
        "--out-elf",
        out,
        "--compiler",
        comp,
        "--cache-dir",
        cdir
      );
    } else {
      return al_list(
        exe,
        "--manifest",
        man,
        "--out-elf",
        out,
        "--compiler",
        comp,
        "--cache-dir",
        cdir
      );
    }
  }();
  const auto r = al_sys_exec(cmd, "");
  const auto comb = al_cat(al_head(al_tail(r)), al_nth(int64_t{2}, r));
  if (al_head(r) == int64_t{0}) {
    return al_cat("cache-alias CLI (", label, "): accepted aliased --out-elf ", out);
  } else if (al_string_find(comb, want_sub, int64_t{0}) < int64_t{0}) {
    return al_cat("cache-alias CLI (", label, "): expected '", want_sub, "', got: ", xal_tail_str(comb, int64_t{200}));
  } else {
    return nullptr;
  }
}

/// Comprehensive self-test covering cache-dir, key-file, plan-file, staging-dir, symlink, and input aliasing guards.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_cache_alias_checks(std::string td) {
  const auto exe = al_head(al_sys_argv());
  const auto cdir = xal_path_join(td, "acache");
  const auto cdir2 = xal_path_join(td, "acache2");
  const auto cdir_sym = xal_path_join(td, "acache_sym");
  const auto kdir = xal_path_join(td, "akeys");
  const auto kfile = xal_path_join(kdir, "cache.key");
  const auto sdir = xal_path_join(td, ".alien-xao.fake");
  const auto fhome = xal_path_join(td, "fhome");
  const auto defkey = xal_path_join(fhome, ".config/alien/xao-cache.key");
  const auto comp = xal_path_join(td, "fake_comp");
  const auto src = xal_path_join(td, "u.aln");
  const auto man = xal_path_join(td, "m.manifest");
  const auto plan = xal_path_join(cdir, xal_plan_file_name());
  const auto sym_cdir = xal_path_join(td, "sym_cache");
  const auto sym_plan = xal_path_join(td, "sym_plan");
  const auto sym_new = xal_path_join(td, "sym_new");
  const auto sym_key = xal_path_join(td, "sym_key");
  const auto sym_in = xal_path_join(td, "sym_in");
  const auto sym_dang_in = xal_path_join(td, "sym_dang_in");
  const auto sym_dir = xal_path_join(td, "sym_dir");
  const auto out_in_cache = xal_path_join(cdir_sym, "out_link");
  const auto setup = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    al_cat("set -eu; umask 077; ", "mkdir -m 700 -- \"$1\" \"$2\" \"$3\" \"$4\" \"$5\" \"$6\"; ", "printf '0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef' > \"$7\"; chmod 600 -- \"$7\"; ", "ln -s -- \"$1\" \"$8\"; ", "ln -s -- \"$1/_plan_v2.bin\" \"$9\"; ", "ln -s -- \"$1/nonexistent.xao2\" \"${10}\"; ", "ln -s -- \"$7\" \"${11}\"; ", "ln -s -- \"${12}\" \"${13}\"; ", "ln -s -- \"${14}/not_yet.aln\" \"${15}\"; ", "ln -s -- \"${14}\" \"${16}\"; ", "ln -s -- \"${14}/safe_out\" \"${17}\""),
    "_",
    cdir,
    cdir2,
    cdir_sym,
    kdir,
    sdir,
    fhome,
    kfile,
    sym_cdir,
    sym_plan,
    sym_new,
    sym_key,
    src,
    sym_in,
    td,
    sym_dang_in,
    sym_dir,
    out_in_cache
  ), "");
  const auto wc = al_try([=]() -> AlVal {
    return bytes_write_file("fake-compiler-bytes", comp, int64_t{448});
  });
  const auto ws = al_try([=]() -> AlVal {
    return bytes_write_file("(def xa-cli-main () 0)\n", src, int64_t{384});
  });
  const auto wm = al_try([=]() -> AlVal {
    return bytes_write_file(al_cat(src, "\n"), man, int64_t{384});
  });
  if (!((al_head(setup) == int64_t{0}) &&
    al_eq(al_at_c<0>(wc), al_sym("ok")) &&
    al_eq(al_at_c<0>(ws), al_sym("ok")) &&
    al_eq(al_at_c<0>(wm), al_sym("ok")))) {
    return "cache-alias self-test: cannot create fixtures";
  } else {
    return al_or(
      xal_st_alias_expect_hit("cache-dir", cdir, cdir, kfile, plan, sdir, "cache directory"),
      [&]() -> AlVal {
        return al_or(
          xal_st_alias_expect_hit(
            "cache-dir-slash",
            al_cat(cdir, "/"),
            cdir,
            kfile,
            plan,
            sdir,
            "cache directory"
          ),
          [&]() -> AlVal {
            return al_or(
              xal_st_alias_expect_hit(
                "cache-dir-dot",
                xal_path_join(cdir, "."),
                cdir,
                kfile,
                plan,
                sdir,
                "cache directory"
              ),
              [&]() -> AlVal {
                return al_or(
                  xal_st_alias_expect_hit(
                    "cache-dir-dotdot",
                    xal_path_join(cdir, ".."),
                    cdir,
                    kfile,
                    plan,
                    sdir,
                    "cache directory"
                  ),
                  [&]() -> AlVal {
                    return al_or(
                      xal_st_alias_expect_hit(
                        "cache-dir-sub-dotdot2",
                        xal_path_join(cdir, "sub/../.."),
                        cdir,
                        kfile,
                        plan,
                        sdir,
                        "cache directory"
                      ),
                      [&]() -> AlVal {
                        return al_or(
                          xal_st_alias_expect_hit(
                            "cache-dir-sym",
                            sym_cdir,
                            cdir,
                            kfile,
                            plan,
                            sdir,
                            "cache directory"
                          ),
                          [&]() -> AlVal {
                            return al_or(
                              xal_st_alias_expect_hit("key-file", kfile, cdir, kfile, plan, sdir, "cache key file"),
                              [&]() -> AlVal {
                                return al_or(
                                  xal_st_alias_expect_hit("key-sym", sym_key, cdir, kfile, plan, sdir, "cache key file"),
                                  [&]() -> AlVal {
                                    return al_or(
                                      xal_st_alias_expect_hit("plan-missing", plan, cdir, kfile, plan, sdir, "plan file"),
                                      [&]() -> AlVal {
                                        return al_or(
                                          xal_st_alias_expect_hit(
                                            "plan-dangling-sym",
                                            sym_plan,
                                            cdir,
                                            kfile,
                                            plan,
                                            sdir,
                                            "plan file"
                                          ),
                                          [&]() -> AlVal {
                                            return al_or(
                                              xal_st_alias_expect_hit(
                                                "cache-new-file",
                                                xal_path_join(cdir, "new.elf"),
                                                cdir,
                                                kfile,
                                                plan,
                                                sdir,
                                                "cache directory"
                                              ),
                                              [&]() -> AlVal {
                                                return al_or(
                                                  xal_st_alias_expect_hit(
                                                    "cache-new-sub",
                                                    xal_path_join(cdir, "sub/new.elf"),
                                                    cdir,
                                                    kfile,
                                                    plan,
                                                    sdir,
                                                    "cache directory"
                                                  ),
                                                  [&]() -> AlVal {
                                                    return al_or(
                                                      xal_st_alias_expect_hit(
                                                        "cache-sym-new",
                                                        xal_path_join(sym_cdir, "new.elf"),
                                                        cdir,
                                                        kfile,
                                                        plan,
                                                        sdir,
                                                        "cache directory"
                                                      ),
                                                      [&]() -> AlVal {
                                                        return al_or(
                                                          xal_st_alias_expect_hit(
                                                            "cache-dangling-sym",
                                                            sym_new,
                                                            cdir,
                                                            kfile,
                                                            plan,
                                                            sdir,
                                                            "cache directory"
                                                          ),
                                                          [&]() -> AlVal {
                                                            return al_or(
                                                              xal_st_alias_expect_hit(
                                                                "cache-sym-pointing-out",
                                                                out_in_cache,
                                                                cdir_sym,
                                                                kfile,
                                                                "",
                                                                sdir,
                                                                "cache directory"
                                                              ),
                                                              [&]() -> AlVal {
                                                                return al_or(
                                                                  xal_st_alias_expect_hit(
                                                                    "cache-sym-pointing-out-slash",
                                                                    al_cat(out_in_cache, "/"),
                                                                    cdir_sym,
                                                                    kfile,
                                                                    "",
                                                                    sdir,
                                                                    "cache directory"
                                                                  ),
                                                                  [&]() -> AlVal {
                                                                    return al_or(
                                                                      xal_st_alias_expect_hit("stage-dir", sdir, cdir, kfile, plan, sdir, "staging directory"),
                                                                      [&]() -> AlVal {
                                                                        return al_or(
                                                                          xal_st_alias_expect_hit(
                                                                            "stage-file",
                                                                            xal_path_join(sdir, "compiler"),
                                                                            cdir,
                                                                            kfile,
                                                                            plan,
                                                                            sdir,
                                                                            "staging directory"
                                                                          ),
                                                                          [&]() -> AlVal {
                                                                            return al_or(
                                                                              xal_st_alias_expect_hit(
                                                                                "stage-new",
                                                                                xal_path_join(sdir, "new.elf"),
                                                                                cdir,
                                                                                kfile,
                                                                                plan,
                                                                                sdir,
                                                                                "staging directory"
                                                                              ),
                                                                              [&]() -> AlVal {
                                                                                return al_or(
                                                                                  xal_st_alias_expect_ok(
                                                                                    "normal-new",
                                                                                    xal_path_join(td, "normal.elf"),
                                                                                    cdir,
                                                                                    kfile,
                                                                                    plan,
                                                                                    sdir
                                                                                  ),
                                                                                  [&]() -> AlVal {
                                                                                    return al_or(
                                                                                      xal_st_alias_expect_ok(
                                                                                        "sibling-prefix",
                                                                                        xal_path_join(cdir2, "sibling.elf"),
                                                                                        cdir,
                                                                                        kfile,
                                                                                        plan,
                                                                                        sdir
                                                                                      ),
                                                                                      [&]() -> AlVal {
                                                                                        return al_or(
                                                                                          xal_st_alias_expect_ok(
                                                                                            "new-parent-dir",
                                                                                            xal_path_join(td, "fresh_out/normal.elf"),
                                                                                            cdir,
                                                                                            kfile,
                                                                                            plan,
                                                                                            sdir
                                                                                          ),
                                                                                          [&]() -> AlVal {
                                                                                            return al_or(
                                                                                              xal_binds(
                                                                                                (a1(e1)(xal_output_input_alias(sym_in, al_list(comp, man, src))))(a2(e2)(xal_output_input_alias(sym_dang_in, al_list(xal_path_join(td, "not_yet.aln")))), a3(e3)(xal_output_input_alias(xal_path_join(sym_dir, "u.aln"), al_list(comp, man, src))), a4(e4)(xal_output_input_alias(xal_path_join(td, "brand_new.elf"), al_list(comp, man, src)))),
                                                                                                [&]() -> AlVal {
                                                                                                  if (al_truthy(e1) || (!(al_equal(a1, src)))) {
                                                                                                    return "cache-alias self-test: symlink to input was not caught";
                                                                                                  } else if (al_truthy(e2) || al_is_null(a2)) {
                                                                                                    return "cache-alias self-test: dangling symlink to non-existent input was not caught";
                                                                                                  } else if (al_truthy(e3) || (!(al_equal(a3, src)))) {
                                                                                                    return "cache-alias self-test: symlinked-dir path to input was not caught";
                                                                                                  } else if (al_truthy(e4) || al_truthy(a4)) {
                                                                                                    return "cache-alias self-test: non-existent non-aliasing output falsely flagged";
                                                                                                  } else {
                                                                                                    return nullptr;
                                                                                                  }
                                                                                                }()
                                                                                              ),
                                                                                              [&]() -> AlVal {
                                                                                                return al_or(
                                                                                                  [&]() -> AlVal {
                                                                                                    const auto lf_path = xal_path_join(td, "line\nbreak.aln");
                                                                                                    const auto [alias, err] = xal_output_input_alias(lf_path, al_list(comp, lf_path, src));
                                                                                                    if (al_truthy(err) || (!(al_equal(alias, lf_path)))) {
                                                                                                      return "cache-alias self-test: input with a newline was not caught";
                                                                                                    } else {
                                                                                                      return nullptr;
                                                                                                    }
                                                                                                  }(),
                                                                                                  [&]() -> AlVal {
                                                                                                    return al_or(
                                                                                                      [&]() -> AlVal {
                                                                                                        const auto fake_comp = std::vector<AlVal>{
                                                                                                          comp,
                                                                                                          "ck",
                                                                                                          comp,
                                                                                                          "0123456789abcdef0123456789abcdef",
                                                                                                          "x86_64-linux",
                                                                                                          kfile,
                                                                                                          sdir,
                                                                                                        };
                                                                                                        if (al_truthy(xal_st_lacks_p(
                                                                                                          xal_err_of(
                                                                                                            xal_build_manifest_private(
                                                                                                              man,
                                                                                                              plan,
                                                                                                              fake_comp,
                                                                                                              cdir,
                                                                                                              al_cons(int64_t{1}, int64_t{65536})
                                                                                                            )
                                                                                                          ),
                                                                                                          "plan file"
                                                                                                        ))) {
                                                                                                          return "cache-alias private: plan file not rejected";
                                                                                                        } else if (al_truthy(xal_st_lacks_p(
                                                                                                          xal_err_of(
                                                                                                            xal_build_manifest_private(
                                                                                                              man,
                                                                                                              sym_plan,
                                                                                                              fake_comp,
                                                                                                              cdir,
                                                                                                              al_cons(int64_t{1}, int64_t{65536})
                                                                                                            )
                                                                                                          ),
                                                                                                          "plan file"
                                                                                                        ))) {
                                                                                                          return "cache-alias private: dangling plan symlink not rejected";
                                                                                                        } else if (al_truthy(xal_st_lacks_p(
                                                                                                          xal_err_of(
                                                                                                            xal_build_manifest_private(
                                                                                                              man,
                                                                                                              kfile,
                                                                                                              fake_comp,
                                                                                                              cdir,
                                                                                                              al_cons(int64_t{1}, int64_t{65536})
                                                                                                            )
                                                                                                          ),
                                                                                                          "key file"
                                                                                                        ))) {
                                                                                                          return "cache-alias private: key file not rejected";
                                                                                                        } else if (al_truthy(xal_st_lacks_p(
                                                                                                          xal_err_of(
                                                                                                            xal_build_manifest_private(
                                                                                                              man,
                                                                                                              xal_path_join(sdir, "new.elf"),
                                                                                                              fake_comp,
                                                                                                              cdir,
                                                                                                              al_cons(int64_t{1}, int64_t{65536})
                                                                                                            )
                                                                                                          ),
                                                                                                          "staging directory"
                                                                                                        ))) {
                                                                                                          return "cache-alias private: staging path not rejected";
                                                                                                        } else {
                                                                                                          return nullptr;
                                                                                                        }
                                                                                                      }(),
                                                                                                      [&]() -> AlVal {
                                                                                                        return al_or(
                                                                                                          xal_st_cli_alias_reject(
                                                                                                            "cli-cdir",
                                                                                                            exe,
                                                                                                            kfile,
                                                                                                            man,
                                                                                                            comp,
                                                                                                            cdir,
                                                                                                            cdir,
                                                                                                            "XAO output aliases"
                                                                                                          ),
                                                                                                          [&]() -> AlVal {
                                                                                                            return al_or(
                                                                                                              xal_st_cli_alias_reject("cli-key", exe, kfile, man, comp, cdir, kfile, "cache key file"),
                                                                                                              [&]() -> AlVal {
                                                                                                                return al_or(
                                                                                                                  xal_st_cli_alias_reject(
                                                                                                                    "cli-sym-key",
                                                                                                                    exe,
                                                                                                                    kfile,
                                                                                                                    man,
                                                                                                                    comp,
                                                                                                                    cdir,
                                                                                                                    sym_key,
                                                                                                                    "cache key file"
                                                                                                                  ),
                                                                                                                  [&]() -> AlVal {
                                                                                                                    return al_or(
                                                                                                                      xal_st_cli_alias_reject("cli-plan", exe, kfile, man, comp, cdir, plan, "plan file"),
                                                                                                                      [&]() -> AlVal {
                                                                                                                        return al_or(
                                                                                                                          xal_st_cli_alias_reject(
                                                                                                                            "cli-sym-plan",
                                                                                                                            exe,
                                                                                                                            kfile,
                                                                                                                            man,
                                                                                                                            comp,
                                                                                                                            cdir,
                                                                                                                            sym_plan,
                                                                                                                            "plan file"
                                                                                                                          ),
                                                                                                                          [&]() -> AlVal {
                                                                                                                            return al_or(
                                                                                                                              xal_st_cli_alias_reject(
                                                                                                                                "cli-sym-new",
                                                                                                                                exe,
                                                                                                                                kfile,
                                                                                                                                man,
                                                                                                                                comp,
                                                                                                                                cdir,
                                                                                                                                sym_new,
                                                                                                                                "cache directory"
                                                                                                                              ),
                                                                                                                              [&]() -> AlVal {
                                                                                                                                return al_or(
                                                                                                                                  xal_st_cli_alias_reject(
                                                                                                                                    "cli-sub-in-cache",
                                                                                                                                    exe,
                                                                                                                                    kfile,
                                                                                                                                    man,
                                                                                                                                    comp,
                                                                                                                                    cdir,
                                                                                                                                    xal_path_join(cdir, "sub/evil"),
                                                                                                                                    "cache directory"
                                                                                                                                  ),
                                                                                                                                  [&]() -> AlVal {
                                                                                                                                    return al_or(
                                                                                                                                      al_if(al_truthy(al_sys_stat(xal_path_join(cdir, "sub"))), [&]() { return "cache-alias CLI: staging created subdirectory inside cache-dir before rejecting --out-elf"; }, [&]() { return nullptr; }),
                                                                                                                                      [&]() -> AlVal {
                                                                                                                                        return [&]() -> AlVal {
                                                                                                                                          const auto rd = al_sys_exec(al_list(
                                                                                                                                            "/usr/bin/env",
                                                                                                                                            "-u",
                                                                                                                                            "ALIEN_XAO_KEY_FILE",
                                                                                                                                            "-u",
                                                                                                                                            "XDG_CONFIG_HOME",
                                                                                                                                            al_cat("HOME=", fhome),
                                                                                                                                            exe,
                                                                                                                                            "--manifest",
                                                                                                                                            man,
                                                                                                                                            "--out-elf",
                                                                                                                                            defkey,
                                                                                                                                            "--compiler",
                                                                                                                                            comp,
                                                                                                                                            "--cache-dir",
                                                                                                                                            cdir
                                                                                                                                          ), "");
                                                                                                                                          const auto comb = al_cat(al_head(al_tail(rd)), al_nth(int64_t{2}, rd));
                                                                                                                                          if (al_head(rd) == int64_t{0}) {
                                                                                                                                            return "cache-alias CLI (default-key): accepted default key file as --out-elf";
                                                                                                                                          } else if (al_string_find(comb, "cache key file", int64_t{0}) < int64_t{0}) {
                                                                                                                                            return al_cat("cache-alias CLI (default-key): expected 'cache key file', got: ", xal_tail_str(comb, int64_t{200}));
                                                                                                                                          } else if (!(al_equal(al_read_file(kfile), "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"))) {
                                                                                                                                            return "cache-alias CLI: key file content was modified";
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
            );
          }
        );
      }
    );
  }
}

/// Create n regular cache-entry fixtures `e<k>.bin` (mode 0600) in dir.
// effects: (!fs !try)
[[nodiscard]] AlVal xal_st_mk_entries(std::string dir, int64_t k, int64_t n) {
  if (k > n) {
    return true;
  } else {
    const auto w = al_try([=]() -> AlVal {
      return bytes_write_file("x", xal_path_join(dir, al_cat("e", al_str(k), ".bin")), int64_t{384});
    });
    if (al_eq(al_at_c<0>(w), al_sym("ok"))) {
      return xal_st_mk_entries(dir, al_fx_add(k, int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

/// The single-pass cache-entry check (stat lines split once instead of popped one by one) must still vet every entry:
/// a private dir of 150 files passes, and one group-writable or hard-linked entry near the end fails it.
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xal_st_cache_entry_checks(std::string td) {
  const auto dir = xal_path_join(td, "entries");
  [[maybe_unused]] const auto _mk = al_sys_mkdir(dir);
  [[maybe_unused]] const auto _ch = al_sys_exec(al_list("/bin/chmod", "700", dir), "");
  const auto ok = xal_st_mk_entries(dir, int64_t{1}, int64_t{150});
  const auto e149 = xal_path_join(dir, "e149.bin");
  if (!al_truthy(ok)) {
    return "cache entry self-test: cannot create fixtures";
  } else if (al_is_null(xal_prepare_cache_dir(dir))) {
    return "cache entry self-test: 150 private entries rejected";
  } else {
    [[maybe_unused]] const auto _g = al_sys_exec(al_list("/bin/chmod", "660", e149), "");
    const auto r_gw = xal_prepare_cache_dir(dir);
    [[maybe_unused]] const auto _r = al_sys_exec(al_list("/bin/chmod", "600", e149), "");
    [[maybe_unused]] const auto _l = al_sys_exec(al_list("/bin/ln", "--", e149, xal_path_join(dir, "zz-hard.bin")), "");
    const auto r_hl = xal_prepare_cache_dir(dir);
    if (!al_is_null(r_gw)) {
      return "cache entry self-test: group-writable entry accepted";
    } else if (!al_is_null(r_hl)) {
      return "cache entry self-test: hard-linked entry accepted";
    } else {
      return nullptr;
    }
  }
}

/// Verify an authenticated _plan_v2.bin saved under another cache directory (e.g. after moving a cache dir) misses cleanly
/// instead of raising an uncaught LispError, while keeping its foreign path untouched.
// effects: (!io !fs !try)
[[nodiscard]] AlVal xal_st_moved_plan_check(std::string td) {
  const auto d1 = xal_path_join(td, "plan_src");
  const auto d2 = xal_path_join(td, "plan_dst");
  const auto key = "0123456789abcdef0123456789abcdef0123456789abcdef";
  const auto mkey = xal_hash16("moved-plan-manifest");
  const auto obj1 = xal_path_join(d1, al_cat("u_", xal_hash16("u"), ".xao2"));
  const auto pl2 = xal_path_join(d2, xal_plan_file_name());
  (void)(al_sys_mkdir(d1));
  (void)(al_sys_mkdir(d2));
  (void)(xal_atomic_write_auth(key, "stub", obj1, int64_t{384}, "obj"));
  (void)(xal_save_plan(key, pl2, mkey, true, al_list(obj1)));
  const auto r = al_try([=]() -> AlVal {
    return xal_try_load_plan(key, pl2, mkey, d2);
  });
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return al_cat("moved-plan self-test: raised error instead of cache miss: ", al_str(al_at_c<1>(r)));
  } else if (!al_is_null(al_at_c<1>(r))) {
    return "moved-plan self-test: accepted plan referencing a foreign cache directory";
  } else {
    return nullptr;
  }
}

/// Return a fake compiler script that exits 0 after writing malformed XAO7, XIF1, macro-expansion, or prelude output to --out.
[[nodiscard]] std::string xal_st_bad_comp_script() {
  return al_cat("#!/bin/sh\nout=; prev=\nfor a in \"$@\"; do [ \"$prev\" = --out ] && out=$a; prev=$a; done\n", "case \" $* \" in\n", "  *\" xa-xao-iface \"*) printf 'XIF1\\nZ bogus\\n' > \"$out\";;\n", "  *\" xa-xao-expand-unit\"*) printf '(def main () (* 2' > \"$out\";;\n", "  *\" xa-xao-macro-prelude-srcs \"*) printf '(defmacro m (x)' > \"$out\";;\n", "  *) printf XAO7 > \"$out\" && head -c 88 /dev/zero >> \"$out\";;\n", "esac\nexit 0\n");
}

/// Test that path p and its HMAC sidecar are both absent (nothing was signed into the cache).
// effects: !fs-ro
[[nodiscard]] bool xal_st_unsigned_p(std::string p) {
  return (al_is_null(al_sys_stat(p)) && al_is_null(al_sys_stat(xal_mac_path(p))));
}

/// A compiler that exits 0 but emits malformed XAO7, XIF1, macro-expansion, or prelude output must fail the job
/// without HMAC-signing it into the cache, where every later build would load it as a hit and fail.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xal_st_compiler_output_check(std::string td) {
  const auto comp = xal_path_join(td, "bad_out_comp.sh");
  const auto wc = al_try([=]() -> AlVal {
    return bytes_write_file(xal_st_bad_comp_script(), comp, int64_t{448});
  });
  const auto key = "st-key";
  const auto src = xal_path_join(td, "bad_out_u.aln");
  const auto src_txt = "(def main () 0)\n";
  const auto ws = al_try([=]() -> AlVal {
    return bytes_write_file(src_txt, src, int64_t{384});
  });
  const auto obj = xal_path_join(td, al_cat("u_", xal_hash16("bad-xao7"), ".xao2"));
  const auto rx = al_try([=]() -> AlVal {
    return xal_compile_one_xao_nt(
      al_list(comp, "--call", "xa-compile-xao-air-x64"),
      obj,
      "bad (bad.aln)",
      td,
      "u0",
      key,
      "1"
    );
  });
  const auto xif = xal_path_join(td, "xif_bad.xif");
  const auto ri = al_try([=]() -> AlVal {
    return xal_exec_iface_job_nt(
      std::vector<AlVal>{
        al_sym("iface"),
        comp,
        src,
        nullptr,
        std::vector<AlVal>{td, int64_t{0}, xal_hash16(src_txt), src},
        xif,
        int64_t{0},
        key,
      },
      "2"
    );
  });
  const auto pre = xal_path_join(td, "xmp_bad.xmp");
  const auto pre_txt = "(defmacro twice (x) (list (quote *) 2 x))\n";
  const auto wp = xal_atomic_write_auth(key, pre_txt, pre, int64_t{384}, "xmp");
  const auto ck = "st-comp-key";
  const auto xme = xal_path_join(td, "xme_bad.xme");
  const auto rm = al_try([=]() -> AlVal {
    return xal_exec_mexp_job_nt(
      std::vector<AlVal>{
        al_sym("mexp"),
        comp,
        src,
        pre,
        std::vector<AlVal>{
          td,
          int64_t{0},
          xal_hash16(src_txt),
          xal_sha256_hex(src_txt),
          xal_sha256_multi_hex(al_list(ck, "xmac2", pre_txt)),
          ck,
        },
        xme,
        int64_t{0},
        key,
      },
      "3"
    );
  });
  const auto rp = [&]() -> AlVal {
    const auto [ptxt, perr] = xal_extract_macro_prelude(al_list(src_txt), comp, td, "4");
    return std::vector<AlVal>{ptxt, perr};
  }();
  if (!(al_eq(al_at_c<0>(wc), al_sym("ok")) &&
    al_eq(al_at_c<0>(ws), al_sym("ok")) &&
    al_truthy(wp))) {
    return "compiler-output self-test: cannot create fixtures";
  } else if (al_eq(al_at_c<0>(rx), al_sym("ok")) && al_is_null(al_at_c<1>(rx))) {
    return "compiler-output self-test: malformed compiler XAO7 was accepted into the cache";
  } else if (al_eq(al_at_c<0>(rx), al_sym("err")) &&
    (al_string_find(al_str(al_at_c<1>(rx)), "Malformed XAO7", int64_t{0}) < int64_t{0})) {
    return al_cat("compiler-output self-test: unexpected XAO7 error: ", al_str(al_at_c<1>(rx)));
  } else if (!(al_eq(al_at_c<0>(ri), al_sym("ok")) &&
    al_is_str(al_at_c<1>(ri)) &&
    (al_string_find(al_at_c<1>(ri), "malformed interface", int64_t{0}) >= int64_t{0}))) {
    return al_cat("compiler-output self-test: malformed XIF1 interface was not rejected: ", al_str(al_at_c<1>(ri)));
  } else if (!(al_eq(al_at_c<0>(rm), al_sym("ok")) &&
    al_is_str(al_at_c<1>(rm)) &&
    (al_string_find(al_at_c<1>(rm), "malformed macro expansion", int64_t{0}) >= int64_t{0}))) {
    return al_cat("compiler-output self-test: truncated macro expansion was not rejected: ", al_str(al_at_c<1>(rm)));
  } else if (!(al_is_null(al_at_c<0>(rp)) &&
    al_is_str(al_at_c<1>(rp)) &&
    (al_string_find(al_at_c<1>(rp), "malformed manifest macro prelude", int64_t{0}) >= int64_t{0}))) {
    return "compiler-output self-test: truncated macro prelude was not rejected";
  } else if (!(xal_st_unsigned_p(obj) && xal_st_unsigned_p(xif) && xal_st_unsigned_p(xme))) {
    return "compiler-output self-test: malformed compiler output left a signed cache artifact";
  } else {
    return nullptr;
  }
}

/// Orchestrate all cache identity, directory reaping, refused-dir, and output-aliasing self-tests in a temp directory.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_cache_checks() {
  return al_or(
    xal_st_cache_checks_1(),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto [td, td_err] = xal_mktemp_dir("xa_xao_cachetest");
        if (al_truthy(td_err)) {
          return td_err;
        } else {
          const auto e2 = al_or(
            xal_st_cache_dir_checks(td),
            [&]() -> AlVal {
              return al_or(
                xal_st_cache_entry_checks(td),
                [&]() -> AlVal {
                  return al_or(
                    xal_st_moved_plan_check(td),
                    [&]() -> AlVal {
                      return al_or(
                        xal_st_compiler_output_check(td),
                        [&]() -> AlVal {
                          return al_or(
                            xal_st_refused_dir_check(td),
                            [&]() -> AlVal {
                              return xal_st_cache_alias_checks(td);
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
          (void)(xal_rm_temp_dir(td));
          return e2;
        }
      }();
    }
  );
}

/// Self-test verifying AArch64 XAO1/XAO7 round-trips, arch flag bit 4, and rejection of malformed/duplicate ARCH and OOB defs.
[[nodiscard]] AlVal xal_st_a64_xao6_and_parse() {
  const auto rt_txt = al_bytes_concat(al_list(
    "XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
    "TEXT_LEN 24\n",
    "TEXT_HEX 000000940000001401000090210000910000000000000000\n",
    "TEXT_DEF _start 0\n",
    "TEXT_REL_A64_CALL26 0 xa_init_program\n",
    "TEXT_REL_A64_JUMP26 4 obj2_fn\n",
    "TEXT_REL_A64_ADR21 8 rt_cval\n",
    "TEXT_REL_A64_ABS64 16 obj2_cval\n",
    "GDATA_LEN 0\nGDATA_HEX \n",
    "CDATA_LEN 8\nCDATA_HEX 7b00000000000000\n",
    "CDATA_DEF rt_cval 0\nEND\n"
  ));
  const auto [o1, e1] = xal_parse_xao1(rt_txt);
  if (al_truthy(e1)) {
    return al_cat("a64 XAO1 parse failed: ", e1);
  } else {
    const auto enc = xal_encode_xao2(o1);
    const auto [o2, e2] = xal_decode_xao2(enc);
    if (al_truthy(e2)) {
      return al_cat("a64 XAO7 decode failed: ", e2);
    } else if ((xal_read_u32_at(enc, int64_t{4}) & int64_t{16}) == int64_t{0}) {
      return "a64 XAO7 flags bit 4 (16) not set";
    } else if (!((al_len(o2) == int64_t{27}) && al_truthy(al_at_c<22>(o2)))) {
      return "a64 XAO7 decode did not set slot 22 = t";
    } else {
      const auto ser = xal_serialize_xao1(o2);
      if (al_string_find(ser, "ARCH aarch64\n", int64_t{0}) < int64_t{0}) {
        return "a64 XAO1 serializer missing ARCH aarch64";
      } else if ((al_string_find(ser, "TEXT_REL_A64_CALL26 0 ", int64_t{0}) < int64_t{0}) ||
        (al_string_find(ser, "TEXT_REL_A64_JUMP26 4 ", int64_t{0}) < int64_t{0}) ||
        (al_string_find(ser, "TEXT_REL_A64_ADR21 8 ", int64_t{0}) < int64_t{0}) ||
        (al_string_find(ser, "TEXT_REL_A64_ABS64 16 ", int64_t{0}) < int64_t{0})) {
        return "a64 XAO1 serializer missing TEXT_REL_A64_* lines";
      } else if (al_is_null(xal_err_of(xal_parse_xao1("XAO1 o_bad_\nARCH sparc64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nEND\n")))) {
        return "unknown ARCH was not rejected";
      } else if (al_is_null(xal_err_of(xal_parse_xao1("XAO1 o_bad_\nARCH aarch64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nTEXT_REL_A64_CALL26 2 foo\nEND\n")))) {
        return "unaligned TEXT_REL_A64_CALL26 was not rejected";
      } else if (al_is_null(xal_err_of(xal_parse_xao1("XAO1 o_bad_\nARCH aarch64\nTEXT_LEN 3\nTEXT_HEX 010203\nEND\n")))) {
        return "non-4B-aligned AArch64 .text was not rejected";
      } else if (al_truthy(xal_st_lacks_p(
        xal_err_of(xal_parse_xao1("XAO1 o_dup_\nARCH aarch64\nARCH aarch64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nEND\n")),
        "Duplicate ARCH directive in XAO1"
      ))) {
        return "duplicate ARCH directive was not rejected";
      } else if (al_truthy(xal_st_lacks_p(
        xal_err_of(xal_parse_xao1("XAO1 o_dup2_\nARCH aarch64\nARCH x86_64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nEND\n")),
        "Duplicate ARCH directive in XAO1"
      ))) {
        return "conflicting ARCH directive was not rejected";
      } else if (al_is_null(xal_err_of(xal_parse_xao1("XAO1 o_bad_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3909090\nTEXT_DEF o_bad_fn 10000\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n")))) {
        return "out-of-bounds private TEXT_DEF was not rejected";
      } else if (al_is_null(xal_err_of(xal_parse_xao1("XAO1 o_bad_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nGDATA_LEN 0\nGDATA_HEX \nGDATA_DEF o_bad_g 4096\nCDATA_LEN 0\nCDATA_HEX \nEND\n")))) {
        return "out-of-bounds private GDATA_DEF was not rejected";
      } else if (al_is_null(xal_err_of(xal_parse_xao1("XAO1 o_bad_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nGDATA_LEN 0\nGDATA_HEX \nGDATA_DEF o_bad_g 0\nCDATA_LEN 0\nCDATA_HEX \nEND\n")))) {
        return "zero-length section GDATA_DEF was not rejected";
      } else {
        return nullptr;
      }
    }
  }
}

/// Self-test linking synthetic AArch64 objects and asserting EM_AARCH64 headers, 64 KiB alignment, and exact CALL26/JUMP26/ADR21/ABS64 encodings.
// effects: (!fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_a64_link_and_relocs() {
  const auto rt_txt = al_bytes_concat(al_list(
    "XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
    "TEXT_LEN 24\n",
    "TEXT_HEX 000000940000001401000090210000910000000000000000\n",
    "TEXT_DEF _start 0\n",
    "TEXT_REL_A64_CALL26 0 xa_init_program\n",
    "TEXT_REL_A64_JUMP26 4 obj2_fn\n",
    "TEXT_REL_A64_ADR21 8 rt_cval\n",
    "TEXT_REL_A64_ABS64 16 obj2_cval\n",
    "GDATA_LEN 0\nGDATA_HEX \n",
    "CDATA_LEN 8\nCDATA_HEX 7b00000000000000\n",
    "CDATA_DEF rt_cval 0\nEND\n"
  ));
  const auto o2_txt = al_bytes_concat(al_list(
    "XAO1 o_a64_\nARCH aarch64\nINIT init_a64\n",
    "TEXT_LEN 20\n",
    "TEXT_HEX c0035fd60200009042000091c0035fd61f2003d5\n",
    "TEXT_DEF init_a64 0\n",
    "TEXT_DEF obj2_fn 4\n",
    "TEXT_REL_A64_ADR21 4 o_a64_local_c\n",
    "GDATA_LEN 0\nGDATA_HEX \n",
    "CDATA_LEN 16\nCDATA_HEX 4d000000000000000000000000000000\n",
    "CDATA_DEF obj2_cval 0\n",
    "CDATA_DEF o_a64_local_c 8\n",
    "CDATA_REL64 8 obj2_fn\nEND\n"
  ));
  const auto [p1, e1] = xal_parse_xao1(rt_txt);
  const auto [p2, e2] = xal_parse_xao1(o2_txt);
  if (al_truthy(e1) || al_truthy(e2)) {
    return al_cat("a64 link parse failed: ", al_or(e1, [&]() -> AlVal { return e2; }));
  } else {
    const auto [q1, d1] = xal_decode_xao2(xal_encode_xao2(p1));
    const auto [q2, d2] = xal_decode_xao2(xal_encode_xao2(p2));
    if (al_truthy(d1) || al_truthy(d2)) {
      return al_cat("a64 link XAO7 failed: ", al_or(d1, [&]() -> AlVal { return d2; }));
    } else {
      const auto [td, td_err] = xal_mktemp_dir("xa_a64_linktest");
      if (al_truthy(td_err)) {
        return td_err;
      } else {
        const auto elf_path = xal_path_join(td, "a64_test.elf");
        const auto [_stats, lerr] = xal_link_xao_objects(al_list(q1, q2), elf_path, int64_t{65536}, int64_t{2});
        if (al_truthy(lerr)) {
          (void)(xal_rm_temp_dir(td));
          return al_cat("a64 link failed: ", lerr);
        } else {
          const auto elf = al_read_file(elf_path);
          (void)(xal_rm_temp_dir(td));
          const auto emach = (al_shr(xal_read_u32_at(elf, int64_t{16}), int64_t{16}) & int64_t{65535});
          const auto p1_align = xal_read_u64_at(elf, al_fx_add(int64_t{64}, int64_t{48}));
          const auto p2_off = xal_read_u64_at(elf, al_fx_add(int64_t{120}, int64_t{8}));
          const auto p2_va = xal_read_u64_at(elf, al_fx_add(int64_t{120}, int64_t{16}));
          const auto p2_align = xal_read_u64_at(elf, al_fx_add(int64_t{120}, int64_t{48}));
          const auto w_bl = xal_read_u32_at(elf, int64_t{192});
          const auto w_b = xal_read_u32_at(elf, int64_t{196});
          const auto w_adrp = xal_read_u32_at(elf, int64_t{200});
          const auto w_add = xal_read_u32_at(elf, int64_t{204});
          const auto v_abs64 = xal_read_u64_at(elf, int64_t{208});
          const auto w_pad1 = xal_read_u32_at(elf, int64_t{216});
          const auto w_loc_adrp = xal_read_u32_at(elf, int64_t{228});
          const auto w_loc_add = xal_read_u32_at(elf, int64_t{232});
          const auto w_pad2 = xal_read_u32_at(elf, int64_t{244});
          const auto w_init0 = xal_read_u32_at(elf, int64_t{256});
          const auto w_init1 = xal_read_u32_at(elf, int64_t{260});
          const auto w_init2 = xal_read_u32_at(elf, int64_t{264});
          const auto w_init3 = xal_read_u32_at(elf, int64_t{268});
          const auto w_init_bl = xal_read_u32_at(elf, int64_t{272});
          const auto w_init4 = xal_read_u32_at(elf, int64_t{276});
          const auto w_init5 = xal_read_u32_at(elf, int64_t{280});
          const auto w_init6 = xal_read_u32_at(elf, int64_t{284});
          const auto v_crel64 = xal_read_u64_at(elf, int64_t{65552});
          if (!(emach == int64_t{183})) {
            return al_cat("a64 ELF64 e_machine expected 183, got ", al_str(emach));
          } else if (!((p1_align == int64_t{65536}) &&
            (p2_align == int64_t{65536}) &&
            (p2_off == int64_t{65536}) &&
            (p2_va == int64_t{4259840}))) {
            return "a64 ELF64 64KiB p_align/dataoff mismatch";
          } else if (!((w_pad1 == int64_t{3573751839LL}) && (w_pad2 == int64_t{3573751839LL}))) {
            return "a64 inter-object NOP padding mismatch";
          } else if (!(w_bl == int64_t{2483027984LL})) {
            return al_cat("a64 CALL26 mismatch: ", al_str(w_bl));
          } else if (!(w_b == int64_t{335544328})) {
            return al_cat("a64 JUMP26 mismatch: ", al_str(w_b));
          } else if (!((w_adrp == int64_t{2415919233LL}) && (w_add == int64_t{2432696353LL}))) {
            return "a64 external ADR21 mismatch";
          } else if (!(v_abs64 == int64_t{4259848})) {
            return al_cat("a64 ABS64 mismatch: ", al_str(v_abs64));
          } else if (!((w_loc_adrp == int64_t{2415919234LL}) && (w_loc_add == int64_t{2432712770LL}))) {
            return "a64 local ADR21 mismatch";
          } else if (!((w_init0 == int64_t{2847898621LL}) &&
            (w_init1 == int64_t{2432697341LL}) &&
            (w_init2 == int64_t{3506455551LL}) &&
            (w_init3 == int64_t{2835382271LL}) &&
            (w_init_bl == int64_t{2550136820LL}) &&
            (w_init4 == int64_t{2432697279LL}) &&
            (w_init5 == int64_t{2831252477LL}) &&
            (w_init6 == int64_t{3596551104LL}))) {
            return "a64 xa_init_program stub mismatch";
          } else if (!(v_crel64 == int64_t{4194532})) {
            return "a64 CDATA_REL64 mismatch";
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

/// Self-test verifying mixed-arch link rejection, AArch64 x16 veneer deduplication/encoding, and x86-64/aarch64 cache isolation.
// effects: (!fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_a64_veneer_and_guards() {
  const auto rt_b = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{2483027968LL}),
    al_bytes_u32(int64_t{335544320}),
    al_bytes_u32(int64_t{2483027968LL}),
    al_bytes_u32(int64_t{3596551104LL})
  ));
  const auto q_rt = xal_build_obj_arch(
    "_runtime",
    nullptr,
    true,
    rt_b,
    al_list(al_cons("_start", int64_t{0})),
    al_list(
      al_cons(int64_t{0}, "target_far"),
      al_cons((al_shl(int64_t{1}, int64_t{29}) | int64_t{4}), "target_far"),
      al_cons(int64_t{8}, "target_near")
    ),
    "",
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    nullptr,
    nullptr,
    true
  );
  const auto o2_b = xal_repeat_chunk(al_bytes_u32(int64_t{3596551104LL}), int64_t{20}, nullptr);
  const auto q_o2 = xal_build_obj_arch(
    "o_ven_",
    nullptr,
    nullptr,
    o2_b,
    al_list(al_cons("target_near", int64_t{0}), al_cons("target_far", int64_t{64})),
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    nullptr,
    nullptr,
    true
  );
  const auto q_x64 = xal_build_obj(
    "_runtime",
    nullptr,
    true,
    xal_bytes_of(sexp(int64_t{195})),
    al_list(al_cons("_start", int64_t{0})),
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    nullptr,
    nullptr
  );
  const auto [_ms, merr] = xal_link_xao_objects(al_list(q_x64, q_o2), "/dev/null", int64_t{0}, int64_t{1});
  if (!(al_equal(merr, "Cannot link mixed x86-64 and aarch64 objects"))) {
    return al_cat("a64 mixed-arch guard mismatch: ", al_or(merr, [&]() -> AlVal { return "nil"; }));
  } else {
    const auto [td, td_err] = xal_mktemp_dir("xa_a64_veneer");
    if (al_truthy(td_err)) {
      return td_err;
    } else {
      const auto elf_path = xal_path_join(td, "a64_ven.elf");
      const auto [_st, verr] = xal_link_xao_objects_with_thresh(
        al_list(q_rt, q_o2),
        elf_path,
        int64_t{65536},
        int64_t{1},
        int64_t{64}
      );
      if (al_truthy(verr)) {
        (void)(xal_rm_temp_dir(td));
        return al_cat("a64 veneer link failed: ", verr);
      } else {
        const auto elf = al_read_file(elf_path);
        (void)(xal_rm_temp_dir(td));
        const auto tva = int64_t{4194592};
        const auto w_far_bl = xal_read_u32_at(elf, int64_t{192});
        const auto w_far_b = xal_read_u32_at(elf, int64_t{196});
        const auto w_near_bl = xal_read_u32_at(elf, int64_t{200});
        const auto v0 = xal_read_u32_at(elf, int64_t{208});
        const auto v1 = xal_read_u32_at(elf, int64_t{212});
        const auto v2 = xal_read_u32_at(elf, int64_t{216});
        const auto v3 = xal_read_u32_at(elf, int64_t{220});
        const auto exp_v0 = (int64_t{3531603984LL} | al_shl((tva & int64_t{65535}), int64_t{5}));
        const auto exp_v1 = (int64_t{4070572048LL} | al_shl((al_shr(tva, int64_t{16}) & int64_t{65535}), int64_t{5}));
        const auto exp_v2 = (int64_t{4072669200LL} | al_shl((al_shr(tva, int64_t{32}) & int64_t{65535}), int64_t{5}));
        const auto exp_v3 = int64_t{3592356352LL};
        const auto k_x64 = xal_compiler_cache_key("x86_64-linux", "same");
        const auto k_a64 = xal_compiler_cache_key("aarch64-linux", "same");
        const auto fake_fs = al_list(std::vector<AlVal>{int64_t{0}, "a.aln", int64_t{1}, int64_t{0}, xal_hash16("x")});
        const auto [cli_a64, cli_err1] = xal_parse_cli(sexp("--target", "arm64-linux"), xal_default_cli_opts());
        const auto [cli_a64b, cli_err1b] = xal_parse_cli(sexp("--target", "aarch64"), xal_default_cli_opts());
        if (!(w_far_bl == int64_t{2483027972LL})) {
          return al_cat("a64 veneer bl mismatch: ", al_str(w_far_bl));
        } else if (!(w_far_b == int64_t{335544323})) {
          return al_cat("a64 veneer b mismatch: ", al_str(w_far_b));
        } else if (!(w_near_bl == int64_t{2483027974LL})) {
          return al_cat("a64 near direct bl mismatch: ", al_str(w_near_bl));
        } else if (!((v0 == exp_v0) && (v1 == exp_v1) && (v2 == exp_v2) && (v3 == exp_v3))) {
          return "a64 x16 veneer instruction words mismatch";
        } else if (!(xal_read_u64_at(elf, al_fx_add(int64_t{64}, int64_t{32})) == int64_t{348})) {
          return "a64 veneer island codeend / deduplication mismatch";
        } else if (al_equal(k_x64, k_a64)) {
          return "cache key collided between x86_64-linux and aarch64-linux";
        } else if (al_equal(xal_plan_file_name_for("x86_64-linux"), xal_plan_file_name_for("aarch64-linux"))) {
          return "plan file name collided across targets";
        } else if (al_equal(xal_sig_file_name_for("x86_64-linux"), xal_sig_file_name_for("aarch64-linux"))) {
          return "sig file name collided across targets";
        } else if (al_equal(xal_manifest_key(k_x64, fake_fs), xal_manifest_key(k_a64, fake_fs))) {
          return "manifest key collided across targets";
        } else if (al_truthy(cli_err1) || (!(al_equal(al_at_c<8>(cli_a64), "aarch64-linux")))) {
          return "alien-link --target arm64-linux normalization failed";
        } else if (al_truthy(cli_err1b) || (!(al_equal(al_at_c<8>(cli_a64b), "aarch64-linux")))) {
          return "alien-link --target aarch64 normalization failed";
        } else if (al_is_null(xal_err_of(xal_parse_cli(sexp("--target", "riscv64-linux"), xal_default_cli_opts())))) {
          return "alien-link invalid --target was not rejected";
        } else if (al_is_null(xal_err_of(xal_parse_cli(sexp("--backend", "elf"), xal_default_cli_opts())))) {
          return "alien-link --backend was not rejected";
        } else if (al_is_null(xal_err_of(xal_parse_cli(sexp("--target", "x86_64-linux-air"), xal_default_cli_opts())))) {
          return "alien-link --target x86_64-linux-air was not rejected";
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Self-test verifying forward AArch64 veneer island placement and rejection of invalid ADR21 templates or rd=31.
// effects: (!fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_a64_fwd_veneer_and_guards() {
  const auto thresh = int64_t{128};
  const auto f0_b = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{2483027968LL}),
    al_bytes_u32(int64_t{3596551104LL}),
    al_bytes_u32(int64_t{3573751839LL}),
    al_bytes_u32(int64_t{3573751839LL})
  ));
  const auto q_f0 = xal_build_obj_arch(
    "_runtime",
    nullptr,
    true,
    f0_b,
    al_list(al_cons("_start", int64_t{0})),
    al_list(al_cons(int64_t{0}, "target_in_obj2")),
    "",
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    nullptr,
    nullptr,
    true
  );
  const auto f1_b = xal_repeat_chunk(al_bytes_u32(int64_t{3596551104LL}), int64_t{40}, nullptr);
  const auto q_f1 = xal_build_obj_arch(
    "o_mid_",
    nullptr,
    nullptr,
    f1_b,
    nullptr,
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    nullptr,
    nullptr,
    true
  );
  const auto f2_b = xal_repeat_chunk(al_bytes_u32(int64_t{3596551104LL}), int64_t{4}, nullptr);
  const auto q_f2 = xal_build_obj_arch(
    "o_end_",
    nullptr,
    nullptr,
    f2_b,
    al_list(al_cons("target_in_obj2", int64_t{0})),
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    nullptr,
    nullptr,
    true
  );
  const auto [td, td_err] = xal_mktemp_dir("xa_a64_fwdven");
  if (al_truthy(td_err)) {
    return td_err;
  } else {
    const auto elf_path = xal_path_join(td, "a64_fwd.elf");
    const auto [_st, ferr] = xal_link_xao_objects_with_thresh(
      al_list(q_f0, q_f1, q_f2),
      elf_path,
      int64_t{65536},
      int64_t{1},
      thresh
    );
    if (al_truthy(ferr)) {
      (void)(xal_rm_temp_dir(td));
      return al_cat("a64 forward veneer link failed: ", ferr);
    } else {
      const auto elf = al_read_file(elf_path);
      (void)(xal_rm_temp_dir(td));
      const auto pc = int64_t{4194496};
      const auto veneer_va = int64_t{4194512};
      const auto obj1_va = int64_t{4194528};
      const auto tva = int64_t{4194688};
      const auto init_end_va = int64_t{4194748};
      const auto w_bl = xal_read_u32_at(elf, int64_t{192});
      const auto v0 = xal_read_u32_at(elf, int64_t{208});
      const auto v1 = xal_read_u32_at(elf, int64_t{212});
      const auto v2 = xal_read_u32_at(elf, int64_t{216});
      const auto v3 = xal_read_u32_at(elf, int64_t{220});
      const auto exp_v0 = (int64_t{3531603984LL} | al_shl((tva & int64_t{65535}), int64_t{5}));
      const auto exp_v1 = (int64_t{4070572048LL} | al_shl((al_shr(tva, int64_t{16}) & int64_t{65535}), int64_t{5}));
      const auto exp_v2 = (int64_t{4072669200LL} | al_shl((al_shr(tva, int64_t{32}) & int64_t{65535}), int64_t{5}));
      const auto exp_v3 = int64_t{3592356352LL};
      const auto bad_nop_txt = al_bytes_concat(al_list(
        "XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
        "TEXT_LEN 8\nTEXT_HEX 1f2003d51f2003d5\n",
        "TEXT_DEF _start 0\nTEXT_REL_A64_ADR21 0 rt_c\n",
        "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0100000000000000\n",
        "CDATA_DEF rt_c 0\nEND\n"
      ));
      const auto bad_xzr_txt = al_bytes_concat(al_list(
        "XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
        "TEXT_LEN 8\nTEXT_HEX 1f000090ff030091\n",
        "TEXT_DEF _start 0\nTEXT_REL_A64_ADR21 0 rt_c\n",
        "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0100000000000000\n",
        "CDATA_DEF rt_c 0\nEND\n"
      ));
      const auto rtag_bad = al_try([=]() -> AlVal {
        return xal_a64_rel_tag(int64_t{4});
      });
      const auto [onop, _e1] = xal_parse_xao1(bad_nop_txt);
      const auto [oxzr, _e2] = xal_parse_xao1(bad_xzr_txt);
      if ((al_fx_sub(tva, pc) < thresh) || (al_fx_sub(init_end_va, pc) <= thresh)) {
        return "a64 forward veneer test geometry invalid";
      } else if ((veneer_va >= obj1_va) || (al_fx_sub(veneer_va, pc) >= thresh)) {
        return "a64 forward veneer placement invalid";
      } else if (!(w_bl == int64_t{2483027972LL})) {
        return al_cat("a64 forward veneer bl mismatch: ", al_str(w_bl));
      } else if (!((v0 == exp_v0) && (v1 == exp_v1) && (v2 == exp_v2) && (v3 == exp_v3))) {
        return "a64 forward veneer x16 words mismatch";
      } else if (al_truthy(xal_st_lacks_p(
        xal_err_of(xal_link_xao_objects(al_list(onop), "/dev/null", int64_t{65536}, int64_t{1})),
        "invalid AArch64 ADR21 template or rd=31"
      ))) {
        return "a64 ADR21 NOP;NOP template was not rejected";
      } else if (al_truthy(xal_st_lacks_p(
        xal_err_of(xal_link_xao_objects(al_list(oxzr), "/dev/null", int64_t{65536}, int64_t{1})),
        "invalid AArch64 ADR21 template or rd=31"
      ))) {
        return "a64 ADR21 rd=31 (XZR/SP) was not rejected";
      } else if (!(al_equal(xal_norm_target("arm64-linux"), "aarch64-linux") &&
        al_equal(xal_norm_target("aarch64"), "aarch64-linux") &&
        al_equal(xal_norm_target("arm64"), "aarch64-linux") &&
        al_equal(xal_norm_target("x86-64-linux"), "x86_64-linux") &&
        al_equal(xal_norm_target("aarch64-apple-darwin"), "aarch64-apple-darwin") &&
        al_equal(xal_norm_target("arm64-darwin"), "aarch64-apple-darwin") &&
        al_equal(xal_norm_target("macos-arm64"), "aarch64-apple-darwin") &&
        (!(al_equal(xal_compiler_cache_key("aarch64-apple-darwin", "same"), xal_compiler_cache_key("aarch64-linux", "same")))) &&
        (!(al_equal(xal_compiler_cache_key("aarch64-apple-darwin", "same"), xal_compiler_cache_key("x86_64-linux", "same")))) &&
        al_is_null(xal_norm_target("riscv64-linux")))) {
        return "xal-norm-target failed";
      } else if (!(al_eq(al_at_c<0>(rtag_bad), al_sym("err")))) {
        return "xal-a64-rel-tag accepted invalid kind 4";
      } else {
        return nullptr;
      }
    }
  }
}

/// Self-test verifying xa_init_* -> rt_freeze_const_globals -> xa_top_* startup ordering on x86-64 and AArch64.
[[nodiscard]] AlVal xal_st_init_freeze_top_order() {
  const auto x_rt = xal_build_obj(
    "_runtime",
    nullptr,
    true,
    xal_bytes_of(sexp(int64_t{195}, int64_t{195})),
    al_list(al_cons("_start", int64_t{0}), al_cons("rt_freeze_const_globals", int64_t{1})),
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    nullptr,
    nullptr
  );
  const auto x_u1 = xal_build_obj(
    "u1",
    "xa_init_u1",
    nullptr,
    xal_bytes_of(sexp(int64_t{195})),
    al_list(al_cons("xa_init_u1", int64_t{0})),
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    nullptr,
    nullptr
  );
  const auto x_u2 = xal_build_obj(
    "u2",
    "xa_init_u2",
    nullptr,
    xal_bytes_of(sexp(int64_t{195}, int64_t{195})),
    al_list(al_cons("xa_init_u2", int64_t{0}), al_cons("xa_top_u2", int64_t{1})),
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    nullptr,
    nullptr
  );
  const auto x_u3 = xal_build_obj(
    "u3",
    "xa_init_u3",
    nullptr,
    xal_bytes_of(sexp(int64_t{195}, int64_t{195})),
    al_list(al_cons("xa_init_u3", int64_t{0}), al_cons("xa_top_u3", int64_t{1})),
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    nullptr,
    nullptr
  );
  const auto a_ret = al_bytes_u32(int64_t{3596551104LL});
  const auto a_ret2 = al_bytes_concat(al_list(a_ret, a_ret));
  const auto a_rt = xal_build_obj_arch(
    "_runtime",
    nullptr,
    true,
    a_ret2,
    al_list(al_cons("_start", int64_t{0}), al_cons("rt_freeze_const_globals", int64_t{4})),
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    nullptr,
    nullptr,
    true
  );
  const auto a_u1 = xal_build_obj_arch(
    "u1",
    "xa_init_u1",
    nullptr,
    a_ret,
    al_list(al_cons("xa_init_u1", int64_t{0})),
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    nullptr,
    nullptr,
    true
  );
  const auto a_u2 = xal_build_obj_arch(
    "u2",
    "xa_init_u2",
    nullptr,
    a_ret2,
    al_list(al_cons("xa_init_u2", int64_t{0}), al_cons("xa_top_u2", int64_t{4})),
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    nullptr,
    nullptr,
    true
  );
  const auto a_u3 = xal_build_obj_arch(
    "u3",
    "xa_init_u3",
    nullptr,
    a_ret2,
    al_list(al_cons("xa_init_u3", int64_t{0}), al_cons("xa_top_u3", int64_t{4})),
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    nullptr,
    nullptr,
    true
  );
  const auto exp_full = al_list(
    "xa_init_u1",
    "xa_init_u2",
    "xa_init_u3",
    "rt_freeze_const_globals",
    "xa_top_u2",
    "xa_top_u3"
  );
  const auto exp_notop = al_list("xa_init_u1");
  const auto exp_nofreeze = al_list("xa_init_u2", "xa_top_u2");
  const auto tx1 = xal_p1_layout_text(
    xal_idx_list(al_list(x_rt, x_u1, x_u2, x_u3), int64_t{0}, nullptr),
    nullptr,
    int64_t{134217728}
  );
  const auto tx2 = xal_p1_layout_text(
    xal_idx_list(al_list(x_rt, x_u1), int64_t{0}, nullptr),
    nullptr,
    int64_t{134217728}
  );
  const auto tx3 = xal_p1_layout_text(
    xal_idx_list(al_list(x_u2), int64_t{0}, nullptr),
    nullptr,
    int64_t{134217728}
  );
  const auto ta1 = xal_p1_layout_text(
    xal_idx_list(al_list(a_rt, a_u1, a_u2, a_u3), int64_t{0}, nullptr),
    true,
    int64_t{134217728}
  );
  const auto ta2 = xal_p1_layout_text(
    xal_idx_list(al_list(a_rt, a_u1), int64_t{0}, nullptr),
    true,
    int64_t{134217728}
  );
  const auto ta3 = xal_p1_layout_text(
    xal_idx_list(al_list(a_u2), int64_t{0}, nullptr),
    true,
    int64_t{134217728}
  );
  if (al_truthy(al_at_c<12>(tx1)) || (!(al_equal(al_at_c<1>(tx1), exp_full)))) {
    return "x64 init/freeze/top ordering mismatch";
  } else if (al_truthy(al_at_c<12>(tx2)) || (!(al_equal(al_at_c<1>(tx2), exp_notop)))) {
    return "x64 no-top init list mismatch";
  } else if (al_truthy(al_at_c<12>(tx3)) || (!(al_equal(al_at_c<1>(tx3), exp_nofreeze)))) {
    return "x64 no-freeze init/top list mismatch";
  } else if (al_truthy(al_at_c<12>(ta1)) || (!(al_equal(al_at_c<1>(ta1), exp_full)))) {
    return "a64 init/freeze/top ordering mismatch";
  } else if (al_truthy(al_at_c<12>(ta2)) || (!(al_equal(al_at_c<1>(ta2), exp_notop)))) {
    return "a64 no-top init list mismatch";
  } else if (al_truthy(al_at_c<12>(ta3)) || (!(al_equal(al_at_c<1>(ta3), exp_nofreeze)))) {
    return "a64 no-freeze init/top list mismatch";
  } else {
    return nullptr;
  }
}

/// Verify a linked ELF64's xa_exports_table + BTBL + barrier layout at file offset exp-off for one architecture.
[[nodiscard]] AlVal xal_st_check_btbl_elf(std::string elf, int64_t exp_off, int64_t cva, int64_t rt_va, int64_t obj_bar_va, std::string tag) {
  const auto e0_cstr = xal_read_u64_at(elf, exp_off);
  const auto e0_clo = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{8}));
  const auto e0_ar = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{16}));
  const auto t0_q0 = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{24}));
  const auto t0_q1 = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{32}));
  const auto t0_q2 = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{40}));
  const auto b0_q0 = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{48}));
  const auto b0_q1 = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{56}));
  const auto b0_q2 = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{64}));
  const auto b1_cstr = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{72}));
  const auto b1_clo = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{80}));
  const auto b2_cstr = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{96}));
  const auto b2_clo = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{104}));
  const auto b3_cstr = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{120}));
  const auto b3_clo = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{128}));
  const auto b4_q0 = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{144}));
  const auto b4_q1 = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{152}));
  const auto b4_q2 = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{160}));
  const auto end_q0 = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{168}));
  const auto end_q1 = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{176}));
  const auto end_q2 = xal_read_u64_at(elf, al_fx_add(exp_off, int64_t{184}));
  if (!((e0_cstr == al_fx_add(cva, int64_t{72})) && (e0_clo == cva) && (e0_ar == int64_t{1}))) {
    return al_cat(tag, ": public export entry mismatch");
  } else if (!((t0_q0 == int64_t{0}) && (t0_q1 == int64_t{1112817986}) && (t0_q2 == int64_t{0}))) {
    return al_cat(tag, ": BTBL sentinel terminator mismatch");
  } else if (!((b0_q0 == int64_t{1}) && (b0_q1 == int64_t{0}) && (b0_q2 == rt_va))) {
    return al_cat(tag, ": runtime barrier entry mismatch");
  } else if (!((b1_cstr == al_fx_add(cva, int64_t{72})) && (b1_clo == cva))) {
    return al_cat(tag, ": BTBL public entry mismatch");
  } else if (!((b2_cstr == al_fx_add(cva, int64_t{80})) && (b2_clo == al_fx_add(cva, int64_t{24})))) {
    return al_cat(tag, ": BTBL private def- entry mismatch");
  } else if (!((b3_cstr == al_fx_add(cva, int64_t{80})) && (b3_clo == al_fx_add(cva, int64_t{48})))) {
    return al_cat(tag, ": BTBL lifted-lambda entry mismatch");
  } else if (!((b4_q0 == int64_t{1}) && (b4_q1 == int64_t{0}) && (b4_q2 == obj_bar_va))) {
    return al_cat(tag, ": object non-user barrier entry mismatch");
  } else if (!((end_q0 == int64_t{0}) && (end_q1 == int64_t{0}) && (end_q2 == int64_t{0}))) {
    return al_cat(tag, ": BTBL trailing zero terminator mismatch");
  } else {
    return nullptr;
  }
}

/// Verify M1/M2 short-closure (< 16B) guards across XAO1 parse, lazy xclo:* link, binary XAO7 EXPORT, and valid slow BTBL.
// effects: (!fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_btbl_short_clo_guards(std::vector<AlVal> rx1) {
  const auto [_s1, es1] = xal_parse_xao1("XAO1 o_l_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nTEXT_DEF xfn:f 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF xclo:f 0\nCDATA_DEF o_l_xen_1 0\nEXPORT f xclo:f o_l_xen_1 0\nEND\n");
  const auto [_s2, es2] = xal_parse_xao1("XAO1 o_l_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nTEXT_DEF xfn:f 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF xclo:f 0\nCDATA_DEF o_l_xen_1 0\nBTBL xclo:f o_l_xen_1\nEND\n");
  const auto [_s3, es3] = xal_parse_xao1("XAO1 o_g_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nTEXT_DEF xfn:g 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6700000000000000\nCDATA_DEF glob_clo 0\nCDATA_DEF glob_str 0\nBTBL glob_clo glob_str\nEND\n");
  const auto [oa_short, eoa_s] = xal_parse_xao1("XAO1 o_a_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nCDATA_DEF xclo:short_f 0\nEND\n");
  const auto [ob_short, eob_s] = xal_parse_xao1("XAO1 o_b_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF o_b_xen_1 0\nBTBL xclo:short_f o_b_xen_1\nEND\n");
  const auto [oa_ok, eoa_ok] = xal_parse_xao1("XAO1 o_a_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 24\nCDATA_HEX 000000000000000000000000000000000000000000000000\nCDATA_DEF xclo:ext_f 0\nEND\n");
  const auto [ob_ok, eob_ok] = xal_parse_xao1("XAO1 o_b_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF o_b_xen_1 0\nBTBL xclo:ext_f o_b_xen_1\nEND\n");
  if (al_is_null(es1)) {
    return "short local EXPORT closure (< 16B) was not rejected at parse time";
  } else if (al_is_null(es2)) {
    return "short local BTBL xclo closure (< 16B) was not rejected at parse time";
  } else if (al_is_null(es3)) {
    return "short local BTBL global closure (< 16B) was not rejected at parse time";
  } else if (al_truthy(eoa_s) || al_truthy(eob_s) || al_truthy(eoa_ok) || al_truthy(eob_ok)) {
    return al_cat("cross-object BTBL fixture parse failed: ", al_or(
      eoa_s,
      [&]() -> AlVal {
        return al_or(eob_s, [&]() -> AlVal { return al_or(eoa_ok, [&]() -> AlVal { return eob_ok; }); });
      }
    ));
  } else {
    const auto xshort_res = al_try([=]() -> AlVal {
      return xal_link_xao_objects(
        al_list(rx1, oa_short, ob_short),
        "/dev/null",
        int64_t{65536},
        int64_t{1}
      );
    });
    const auto bad_exp_bin = al_bytes_concat(al_list(
      al_bytes_u32(int64_t{1}),
      "f",
      al_bytes_u32(int64_t{16}),
      al_bytes_u32(int64_t{0}),
      al_bytes_u32(int64_t{0})
    ));
    const auto ok_bt_bin = al_bytes_concat(al_list(al_bytes_u32(int64_t{0}), al_bytes_u32(int64_t{0})));
    const auto ob_bin_base = al_put(al_put(al_put(xal_build_obj_full(
      "o_x_",
      nullptr,
      nullptr,
      xal_bytes_of(sexp(int64_t{195})),
      nullptr,
      nullptr,
      "",
      nullptr,
      "",
      nullptr,
      xal_zeros(int64_t{24}),
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr
    ), int64_t{14}, bad_exp_bin), int64_t{23}, ok_bt_bin), int64_t{24}, int64_t{1});
    const auto bin_exp_res = al_try([=]() -> AlVal {
      return xal_link_xao_objects(al_list(rx1, ob_bin_base), "/dev/null", int64_t{65536}, int64_t{1});
    });
    if (!(al_eq(al_at_c<0>(xshort_res), al_sym("err")))) {
      return "cross-object 8B lazy xclo:* BTBL target was not rejected at link time";
    } else if (!(al_eq(al_at_c<0>(bin_exp_res), al_sym("err")))) {
      return "binary XAO7 8B local EXPORT closure alongside BTBL was not rejected at link time";
    } else {
      const auto [td, td_err] = xal_mktemp_dir("xa_btbl_slow");
      if (al_truthy(td_err)) {
        return td_err;
      } else {
        const auto elf_p = xal_path_join(td, "slow_bt.elf");
        const auto [_st, sl_err] = xal_link_xao_objects(al_list(rx1, oa_ok, ob_ok), elf_p, int64_t{65536}, int64_t{1});
        (void)(xal_rm_temp_dir(td));
        if (al_truthy(sl_err)) {
          return al_cat("valid cross-object lazy xclo:* BTBL slow link failed: ", sl_err);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Self-test verifying XAO7 BTBL + USER_TEXT_END round-trips, stale XAO6 rejection, and x86-64/AArch64 ELF64 BTBL layouts.
// effects: (!fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_btbl_and_xao7() {
  const auto cdata_hex = xal_hex_encode(
    al_bytes_concat(al_list(
      xal_zeros(int64_t{72}),
      "pub",
      xal_zeros(int64_t{5}),
      "prv",
      xal_zeros(int64_t{5})
    ))
  );
  const auto rt_x64_txt = "XAO1 _runtime\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF _start 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUSER_TEXT_END 0\nEND\n";
  const auto o_x64_txt = al_bytes_concat(al_list(
    "XAO1 o_bt_\nINIT init_bt\nTEXT_LEN 16\nTEXT_HEX c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3\n",
    "TEXT_DEF xfn:pub 0\nTEXT_DEF o_bt_xfn:prv 4\nTEXT_DEF o_bt_xlam_0 8\nTEXT_DEF init_bt 12\n",
    "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 88\nCDATA_HEX ",
    cdata_hex,
    "\n",
    "CDATA_DEF xclo:pub 0\nCDATA_DEF o_bt_xclo:prv 24\nCDATA_DEF o_bt_xclo_lam_f2_0 48\n",
    "CDATA_DEF o_bt_xen_1 72\nCDATA_DEF o_bt_xen_2 80\n",
    "EXPORT pub xclo:pub o_bt_xen_1 1\n",
    "BTBL xclo:pub o_bt_xen_1\nBTBL o_bt_xclo:prv o_bt_xen_2\nBTBL o_bt_xclo_lam_f2_0 o_bt_xen_2\n",
    "USER_TEXT_END 12\nEND\n"
  ));
  const auto rt_a64_txt = "XAO1 _runtime\nARCH aarch64\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c0035fd6\nTEXT_DEF _start 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUSER_TEXT_END 0\nEND\n";
  const auto o_a64_txt = al_bytes_concat(al_list(
    "XAO1 o_bt_\nARCH aarch64\nINIT init_bt\nTEXT_LEN 16\nTEXT_HEX c0035fd6c0035fd6c0035fd6c0035fd6\n",
    "TEXT_DEF xfn:pub 0\nTEXT_DEF o_bt_xfn:prv 4\nTEXT_DEF o_bt_xfn_lam_0 8\nTEXT_DEF init_bt 12\n",
    "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 88\nCDATA_HEX ",
    cdata_hex,
    "\n",
    "CDATA_DEF xclo:pub 0\nCDATA_DEF o_bt_xclo:prv 24\nCDATA_DEF o_bt_xclo_lam_f2_0 48\n",
    "CDATA_DEF o_bt_xen_1 72\nCDATA_DEF o_bt_xen_2 80\n",
    "EXPORT pub xclo:pub o_bt_xen_1 1\n",
    "BTBL xclo:pub o_bt_xen_1\nBTBL o_bt_xclo:prv o_bt_xen_2\nBTBL o_bt_xclo_lam_f2_0 o_bt_xen_2\n",
    "USER_TEXT_END 12\nEND\n"
  ));
  const auto stale_xao6 = al_bytes_concat(al_list("XAO6", xal_zeros(int64_t{88})));
  const auto dec_stale = al_try([=]() -> AlVal {
    return xal_decode_xao2(stale_xao6);
  });
  const auto trunc_bt = al_bytes_concat(al_list(
    "XAO7",
    xal_zeros(int64_t{80}),
    al_bytes_u32(int64_t{4}),
    al_bytes_u32(int64_t{4294967295LL}),
    al_bytes_u32(int64_t{0})
  ));
  const auto dec_trunc_bt = al_try([=]() -> AlVal {
    return xal_decode_xao2(trunc_bt);
  });
  if (!(al_eq(al_at_c<0>(dec_stale), al_sym("err")))) {
    return "stale XAO6 magic was not rejected by XAO7 decoder";
  } else if (!(al_eq(al_at_c<0>(dec_trunc_bt), al_sym("err")))) {
    return "truncated XAO7 btbl section was not rejected by decoder";
  } else if (al_is_null(xal_err_of(xal_parse_xao1("XAO1 o_b_\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nUSER_TEXT_END 1\nUSER_TEXT_END 2\nEND\n")))) {
    return "duplicate USER_TEXT_END was not rejected";
  } else if (al_is_null(xal_err_of(xal_parse_xao1("XAO1 o_b_\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nUSER_TEXT_END 8\nEND\n")))) {
    return "out-of-bounds USER_TEXT_END was not rejected";
  } else if (al_is_null(xal_err_of(xal_parse_xao1("XAO1 o_b_\nARCH aarch64\nTEXT_LEN 4\nTEXT_HEX c0035fd6\nUSER_TEXT_END 2\nEND\n")))) {
    return "unaligned AArch64 USER_TEXT_END was not rejected";
  } else if (al_is_null(xal_err_of(xal_parse_xao1("XAO1 o_b_\nTEXT_LEN 1\nTEXT_HEX c3\nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nBTBL @cdata+999 @cdata+0\nEND\n")))) {
    return "out-of-bounds BTBL @cdata offset was not rejected";
  } else if (al_truthy(xal_st_lacks_p(
    xal_err_of(xal_parse_xao1("XAO1 o_b_\nTEXT_LEN 1\nTEXT_HEX c3\nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nEXPORT f @cdata+4 @cdata+0 0\nEND\n")),
    "EXPORT @cdata offset out of range"
  ))) {
    return "out-of-bounds EXPORT @cdata offset was not rejected";
  } else {
    return xal_binds(
      rx1(er1)(xal_parse_xao1(rt_x64_txt))(ox1(eo1)(xal_parse_xao1(o_x64_txt)), ra1(era1)(xal_parse_xao1(rt_a64_txt)), oa1(eoa1)(xal_parse_xao1(o_a64_txt))),
      [&]() -> AlVal {
        if (al_truthy(er1) || al_truthy(eo1) || al_truthy(era1) || al_truthy(eoa1)) {
          return al_cat("btbl XAO1 parse failed: ", al_or(
            er1,
            [&]() -> AlVal {
              return al_or(eo1, [&]() -> AlVal { return al_or(era1, [&]() -> AlVal { return eoa1; }); });
            }
          ));
        } else {
          const auto gerr = xal_st_btbl_short_clo_guards(rx1);
          if (al_truthy(gerr)) {
            return gerr;
          } else {
            const auto ex1 = xal_encode_xao2(ox1);
            const auto ea1 = xal_encode_xao2(oa1);
            const auto [dx1, edx1] = xal_decode_xao2(ex1);
            const auto [da1, eda1] = xal_decode_xao2(ea1);
            if (al_truthy(edx1) || al_truthy(eda1)) {
              return al_cat("btbl XAO7 decode failed: ", al_or(edx1, [&]() -> AlVal { return eda1; }));
            } else if ((!(al_string_eq_at(ex1, int64_t{0}, "XAO7"))) ||
              (!(al_string_eq_at(ea1, int64_t{0}, "XAO7")))) {
              return "XAO7 magic missing from encoded object";
            } else if ((!(al_len(dx1) == int64_t{27})) ||
              (!(al_at_c<24>(dx1) == int64_t{12})) ||
              (al_len(al_at_c<23>(dx1)) == int64_t{0})) {
              return "x86-64 XAO7 BTBL/USER_TEXT_END decode mismatch";
            } else if ((!(al_len(da1) == int64_t{27})) ||
              (!(al_at_c<24>(da1) == int64_t{12})) ||
              (al_len(al_at_c<23>(da1)) == int64_t{0})) {
              return "a64 XAO7 BTBL/USER_TEXT_END decode mismatch";
            } else {
              const auto sx1 = xal_serialize_xao1(dx1);
              const auto sa1 = xal_serialize_xao1(da1);
              if ((al_string_find(sx1, "BTBL @cdata+24 @cdata+80\n", int64_t{0}) < int64_t{0}) ||
                (al_string_find(sx1, "USER_TEXT_END 12\n", int64_t{0}) < int64_t{0}) ||
                (al_string_find(sa1, "BTBL @cdata+48 @cdata+80\n", int64_t{0}) < int64_t{0}) ||
                (al_string_find(sa1, "USER_TEXT_END 12\n", int64_t{0}) < int64_t{0})) {
                return "XAO1 serializer missing BTBL or USER_TEXT_END lines";
              } else {
                return xal_binds(
                  rx2(_er2)(xal_parse_xao1(xal_serialize_xao1(rx1)))(ox2(eo2)(xal_parse_xao1(sx1)), ra2(_era2)(xal_parse_xao1(xal_serialize_xao1(ra1))), oa2(eoa2)(xal_parse_xao1(sa1))),
                  [&]() -> AlVal {
                    if (al_truthy(eo2) || al_truthy(eoa2)) {
                      return al_cat("btbl XAO1 round-trip parse failed: ", al_or(eo2, [&]() -> AlVal { return eoa2; }));
                    } else {
                      const auto [td, td_err] = xal_mktemp_dir("xa_btbl_test");
                      if (al_truthy(td_err)) {
                        return td_err;
                      } else {
                        const auto elf_x64 = xal_path_join(td, "bt_x64.elf");
                        const auto elf_a64 = xal_path_join(td, "bt_a64.elf");
                        const auto [_s1, l1] = xal_link_xao_objects(al_list(rx2, ox2), elf_x64, int64_t{65536}, int64_t{1});
                        const auto [_s2, l2] = xal_link_xao_objects(al_list(ra2, oa2), elf_a64, int64_t{65536}, int64_t{1});
                        if (al_truthy(l1) || al_truthy(l2)) {
                          (void)(xal_rm_temp_dir(td));
                          return al_cat("btbl link failed: ", al_or(l1, [&]() -> AlVal { return l2; }));
                        } else {
                          const auto bx = al_read_file(elf_x64);
                          const auto ba = al_read_file(elf_a64);
                          (void)(xal_rm_temp_dir(td));
                          const auto cx = xal_st_check_btbl_elf(
                            bx,
                            int64_t{4184},
                            int64_t{4198400},
                            int64_t{4194496},
                            int64_t{4194572},
                            "x86-64 btbl"
                          );
                          if (al_truthy(cx)) {
                            return cx;
                          } else {
                            return xal_st_check_btbl_elf(
                              ba,
                              int64_t{65624},
                              int64_t{4259840},
                              int64_t{4194496},
                              int64_t{4194540},
                              "a64 btbl"
                            );
                          }
                        }
                      }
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
}

/// A nonzero .text slice bias must not change branch PCs or local target bases on either architecture.
[[nodiscard]] AlVal xal_st_reloc_slice_bias() {
  const auto tb = xal_zeros(int64_t{16});
  const auto base = int64_t{4194304};
  const auto bvas = std::vector<AlVal>{base, int64_t{0}, int64_t{0}, int64_t{0}};
  const auto vas = al_bytes_u64(al_fx_add(base, int64_t{32}));
  const auto tr = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{0}),
    al_bytes_u32(int64_t{0}),
    al_bytes_u32(int64_t{8}),
    al_bytes_u32(int64_t{2147483648LL})
  ));
  const auto x64 = xal_patch_job_text(
    tb,
    tr,
    int64_t{0},
    int64_t{16},
    int64_t{0},
    bvas,
    vas,
    nullptr,
    "bias"
  );
  const auto a64_cfg = std::vector<AlVal>{nullptr, int64_t{134217728}};
  const auto a64 = xal_patch_job_text(
    tb,
    tr,
    int64_t{0},
    int64_t{16},
    int64_t{0},
    bvas,
    vas,
    a64_cfg,
    "bias"
  );
  const auto xb = xal_patch_job_text(
    al_sub(tb, int64_t{8}, int64_t{16}),
    al_sub(tr, int64_t{8}, int64_t{16}),
    int64_t{0},
    int64_t{8},
    int64_t{8},
    bvas,
    vas,
    nullptr,
    "bias"
  );
  const auto ab = xal_patch_job_text(
    al_sub(tb, int64_t{8}, int64_t{16}),
    al_sub(tr, int64_t{8}, int64_t{16}),
    int64_t{0},
    int64_t{8},
    int64_t{8},
    bvas,
    vas,
    a64_cfg,
    "bias"
  );
  const auto xo = xal_patch_job_text(
    al_sub(tb, int64_t{8}, int64_t{16}),
    al_sub(tr, int64_t{0}, int64_t{8}),
    int64_t{0},
    int64_t{8},
    int64_t{8},
    bvas,
    vas,
    nullptr,
    "bias"
  );
  const auto ao = xal_patch_job_text(
    al_sub(tb, int64_t{8}, int64_t{16}),
    al_sub(tr, int64_t{0}, int64_t{8}),
    int64_t{0},
    int64_t{8},
    int64_t{8},
    bvas,
    vas,
    a64_cfg,
    "bias"
  );
  if (al_truthy(al_at_c<1>(x64)) ||
    al_truthy(al_at_c<1>(a64)) ||
    al_truthy(al_at_c<1>(xb)) ||
    al_truthy(al_at_c<1>(ab))) {
    return "Relocation slice patch failed";
  } else if (!(al_equal(al_at_c<0>(xb), al_sub(al_at_c<0>(x64), int64_t{8}, int64_t{16})))) {
    return "x86-64 relocation slice changed PC displacement";
  } else if (!(al_equal(al_at_c<0>(ab), al_sub(al_at_c<0>(a64), int64_t{8}, int64_t{16})))) {
    return "AArch64 relocation slice changed PC displacement";
  } else if (!(al_truthy(al_at_c<1>(xo)) && al_truthy(al_at_c<1>(ao)))) {
    return "Relocation before the slice was not rejected";
  } else {
    return nullptr;
  }
}

/// Check local BTBL boundary offsets and both orders of mixed local/external fields.
[[nodiscard]] AlVal xal_st_btbl_framing() {
  const auto clo = al_bytes_u32(int64_t{0});
  const auto name = al_bytes_u32(int64_t{15});
  const auto ext = al_cat(al_bytes_u32(int64_t{4294967295LL}), al_bytes_u32(int64_t{1}), "n");
  const auto local = al_cat(clo, name);
  const auto ext_first = al_cat(ext, name, local);
  const auto ext_last = al_cat(local, clo, ext);
  if (!(al_truthy(xal_validate_btbl_bin(local, int64_t{0}, int64_t{8}, int64_t{16})))) {
    return "Local BTBL boundary offsets were rejected";
  } else if (al_truthy(xal_validate_btbl_bin(local, int64_t{0}, int64_t{8}, int64_t{15})) ||
    al_truthy(xal_validate_btbl_bin(
      al_cat(clo, al_bytes_u32(int64_t{16})),
      int64_t{0},
      int64_t{8},
      int64_t{16}
    )) ||
    al_truthy(xal_validate_btbl_bin(local, int64_t{0}, int64_t{7}, int64_t{16}))) {
    return "Invalid local BTBL framing or offset was accepted";
  } else if (!(al_truthy(xal_validate_btbl_bin(ext_first, int64_t{0}, al_len(ext_first), int64_t{16})) &&
    al_truthy(xal_validate_btbl_bin(ext_last, int64_t{0}, al_len(ext_last), int64_t{16})))) {
    return "Mixed local/external BTBL framing was rejected";
  } else if (al_truthy(xal_validate_btbl_bin(
    ext_last,
    int64_t{0},
    al_fx_sub(al_len(ext_last), int64_t{1}),
    int64_t{16}
  ))) {
    return "Truncated external BTBL field was accepted";
  } else {
    return nullptr;
  }
}

/// Build a synthetic Mach-O 64-bit object with `n` external symbols in reverse name order plus one trailing duplicate.
// local
[[nodiscard]] std::vector<AlVal> xal_st_make_macho_syms(int64_t k, int64_t n, int64_t st_off, XalStrlist nlist_acc, XalStrlist str_acc) {
  if (k >= n) {
    const auto dup = al_bytes_concat(al_list(
      al_bytes_u32(int64_t{1}),
      al_bytes_byte(int64_t{15}),
      al_bytes_byte(int64_t{1}),
      xal_bytes_of(sexp(int64_t{0}, int64_t{0})),
      xal_zeros(int64_t{8})
    ));
    const auto nlists = al_bytes_concat(al_reverse(al_cons(dup, nlist_acc)));
    const auto strtab = al_bytes_concat(al_cons(al_bytes_byte(int64_t{0}), al_reverse(str_acc)));
    return std::vector<AlVal>{nlists, strtab};
  } else {
    const auto nm = al_cat("_s", al_str(al_fx_sub(n, k)));
    const auto rec = al_bytes_concat(al_list(
      al_bytes_u32(st_off),
      al_bytes_byte(int64_t{15}),
      al_bytes_byte(int64_t{1}),
      xal_bytes_of(sexp(int64_t{0}, int64_t{0})),
      xal_zeros(int64_t{8})
    ));
    return xal_st_make_macho_syms(
      al_fx_add(k, int64_t{1}),
      n,
      al_fx_add(st_off, al_fx_add(al_len(nm), int64_t{1})),
      al_cons(rec, nlist_acc),
      al_cons(al_cat(nm, al_bytes_byte(int64_t{0})), str_acc)
    );
  }
}

/// Verify XAO7 decode rejects hostile exports/relocs, Mach-O symtab sorts O(N log N) within strsize, and COFF rejects offset < 4.
// effects: !try
[[nodiscard]] AlVal xal_st_xao7_hostile_decode() {
  const auto base = xal_build_obj_full(
    "o_h_",
    nullptr,
    nullptr,
    xal_bytes_of(sexp(int64_t{195}, int64_t{195}, int64_t{195}, int64_t{195})),
    nullptr,
    nullptr,
    "",
    nullptr,
    "",
    nullptr,
    xal_zeros(int64_t{16}),
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto bad_exp_trunc = xal_encode_xao2(al_put(base, int64_t{14}, "abc"));
  const auto bad_exp_clo = xal_encode_xao2(
    al_put(base, int64_t{14}, al_bytes_concat(al_list(
      al_bytes_u32(int64_t{1}),
      "f",
      al_bytes_u32(int64_t{8}),
      al_bytes_u32(int64_t{0}),
      al_bytes_u32(int64_t{0})
    )))
  );
  const auto bad_exp_cstr = xal_encode_xao2(
    al_put(base, int64_t{14}, al_bytes_concat(al_list(
      al_bytes_u32(int64_t{1}),
      "f",
      al_bytes_u32(int64_t{0}),
      al_bytes_u32(int64_t{12}),
      al_bytes_u32(int64_t{0})
    )))
  );
  const auto bad_rel_loc = xal_encode_xao2(al_put(base, int64_t{11}, al_cat(al_bytes_u32(int64_t{0}), al_bytes_u32(int64_t{2684354559LL}))));
  const auto bad_rel_ext = xal_encode_xao2(al_put(base, int64_t{11}, al_cat(al_bytes_u32(int64_t{0}), al_bytes_u32(int64_t{9}))));
  const auto bad_crel_off = xal_encode_xao2(al_put(base, int64_t{12}, al_cat(al_bytes_u32(int64_t{12}), al_bytes_u32(int64_t{2147483648LL}))));
  const auto ms = xal_st_make_macho_syms(int64_t{0}, int64_t{512}, int64_t{1}, nullptr, nullptr);
  const auto nlists = al_at_c<0>(ms);
  const auto strtab = al_at_c<1>(ms);
  const auto symoff = int64_t{56};
  const auto stroff = al_fx_add(symoff, al_len(nlists));
  const auto lc = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{2}),
    al_bytes_u32(int64_t{24}),
    al_bytes_u32(symoff),
    al_bytes_u32(int64_t{513}),
    al_bytes_u32(stroff),
    al_bytes_u32(al_len(strtab))
  ));
  const auto mh = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{4277009103LL}),
    al_bytes_u32(int64_t{16777228}),
    al_bytes_u32(int64_t{0}),
    al_bytes_u32(int64_t{1}),
    al_bytes_u32(int64_t{1}),
    al_bytes_u32(int64_t{24}),
    al_bytes_u32(int64_t{0}),
    al_bytes_u32(int64_t{0})
  ));
  const auto mobj = al_bytes_concat(al_list(mh, lc, nlists, strtab, "TRAILING_GARBAGE"));
  const auto msyms = xal_macho_ext_syms(mobj);
  const auto cstr = al_cat(al_bytes_u32(int64_t{16}), "_ok_long_sym");
  const auto csym_bad = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{0}),
    al_bytes_u32(int64_t{2}),
    al_bytes_u32(int64_t{0}),
    xal_bytes_of(sexp(int64_t{1}, int64_t{0}, int64_t{0}, int64_t{0}, int64_t{2}, int64_t{0}))
  ));
  const auto csym_ok = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{0}),
    al_bytes_u32(int64_t{4}),
    al_bytes_u32(int64_t{0}),
    xal_bytes_of(sexp(int64_t{1}, int64_t{0}, int64_t{0}, int64_t{0}, int64_t{2}, int64_t{0}))
  ));
  const auto cobj = al_bytes_concat(al_list(
    xal_bytes_of(sexp(int64_t{100}, int64_t{134}, int64_t{1}, int64_t{0})),
    xal_zeros(int64_t{4}),
    al_bytes_u32(int64_t{20}),
    al_bytes_u32(int64_t{2}),
    xal_zeros(int64_t{4}),
    csym_bad,
    csym_ok,
    cstr,
    "JUNK"
  ));
  const auto csyms = xal_coff_ext_syms_loop(
    cobj,
    int64_t{20},
    int64_t{2},
    int64_t{56},
    int64_t{72},
    int64_t{0},
    nullptr
  );
  const auto bad_xao7_oob = al_bytes_concat(al_list(
    "XAO7",
    xal_zeros(int64_t{4}),
    al_bytes_u32(int64_t{1}),
    xal_zeros(int64_t{44}),
    al_bytes_u32(int64_t{16}),
    xal_zeros(int64_t{28}),
    al_bytes_u32(int64_t{4294967295LL})
  ));
  const auto bad_xao8_oob = al_bytes_concat(al_list(
    "XAO8",
    xal_zeros(int64_t{4}),
    al_bytes_u32(int64_t{1}),
    xal_zeros(int64_t{44}),
    al_bytes_u32(int64_t{16}),
    xal_zeros(int64_t{36}),
    al_bytes_u32(int64_t{4294967295LL})
  ));
  const auto x7_err = [&]() -> AlVal {
    const auto [_o, e] = xal_decode_xao2_safe(bad_xao7_oob);
    return e;
  }();
  const auto x8_err = [&]() -> AlVal {
    const auto [_o, e] = xal_decode_xao2_safe(bad_xao8_oob);
    return e;
  }();
  const auto mb_rec = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{1}),
    al_bytes_byte(int64_t{15}),
    al_bytes_byte(int64_t{1}),
    xal_bytes_of(sexp(int64_t{0}, int64_t{0})),
    xal_zeros(int64_t{8})
  ));
  const auto mb_nlists = xal_repeat_chunk(mb_rec, int64_t{512}, nullptr);
  const auto mb_str = al_cat(al_bytes_byte(int64_t{0}), xal_repeat_chunk("AAAAAAAA", int64_t{256}, nullptr));
  const auto mb_lc = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{2}),
    al_bytes_u32(int64_t{24}),
    al_bytes_u32(int64_t{56}),
    al_bytes_u32(int64_t{512}),
    al_bytes_u32(al_fx_add(int64_t{56}, al_len(mb_nlists))),
    al_bytes_u32(al_len(mb_str))
  ));
  const auto mb_syms = xal_macho_ext_syms(al_bytes_concat(al_list(mh, mb_lc, mb_nlists, mb_str)));
  const auto cb_rec = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{0}),
    al_bytes_u32(int64_t{4}),
    al_bytes_u32(int64_t{0}),
    xal_bytes_of(sexp(int64_t{1}, int64_t{0}, int64_t{0}, int64_t{0}, int64_t{2}, int64_t{0}))
  ));
  const auto cb_syms_bin = xal_repeat_chunk(cb_rec, int64_t{512}, nullptr);
  const auto cb_str = al_cat(al_bytes_u32(int64_t{2052}), xal_repeat_chunk("BBBBBBBB", int64_t{256}, nullptr));
  const auto cb_obj = al_bytes_concat(al_list(
    xal_bytes_of(sexp(int64_t{100}, int64_t{134}, int64_t{1}, int64_t{0})),
    xal_zeros(int64_t{4}),
    al_bytes_u32(int64_t{20}),
    al_bytes_u32(int64_t{512}),
    xal_zeros(int64_t{4}),
    cb_syms_bin,
    cb_str
  ));
  const auto cb_syms = xal_coff_ext_syms_loop(
    cb_obj,
    int64_t{20},
    int64_t{512},
    al_fx_add(int64_t{20}, al_len(cb_syms_bin)),
    al_len(cb_obj),
    int64_t{0},
    nullptr
  );
  const auto mo_nlists = xal_st_make_macho_overlap_nlists(int64_t{1}, int64_t{257}, nullptr);
  const auto mo_lc = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{2}),
    al_bytes_u32(int64_t{24}),
    al_bytes_u32(int64_t{56}),
    al_bytes_u32(int64_t{256}),
    al_bytes_u32(al_fx_add(int64_t{56}, al_len(mo_nlists))),
    al_bytes_u32(al_len(mb_str))
  ));
  const auto mo_syms = xal_macho_ext_syms(al_bytes_concat(al_list(mh, mo_lc, mo_nlists, mb_str)));
  if (al_is_null([&]() -> AlVal {
    const auto [_o, e] = xal_decode_xao2_safe(bad_exp_trunc);
    return e;
  }())) {
    return "Hostile truncated XAO7 exports accepted";
  } else if (al_is_null([&]() -> AlVal {
    const auto [_o, e] = xal_decode_xao2_safe(bad_exp_clo);
    return e;
  }())) {
    return "Hostile OOB XAO7 export closure accepted";
  } else if (al_is_null([&]() -> AlVal {
    const auto [_o, e] = xal_decode_xao2_safe(bad_exp_cstr);
    return e;
  }())) {
    return "Hostile OOB XAO7 export cstring accepted";
  } else if (al_is_null([&]() -> AlVal {
    const auto [_o, e] = xal_decode_xao2_safe(bad_rel_loc);
    return e;
  }())) {
    return "Hostile OOB XAO7 local reloc target accepted";
  } else if (al_is_null([&]() -> AlVal {
    const auto [_o, e] = xal_decode_xao2_safe(bad_rel_ext);
    return e;
  }())) {
    return "Hostile OOB XAO7 ext reloc index accepted";
  } else if (al_is_null([&]() -> AlVal {
    const auto [_o, e] = xal_decode_xao2_safe(bad_crel_off);
    return e;
  }())) {
    return "Hostile OOB XAO7 crel patch site accepted";
  } else if (!(al_is_str(x7_err) &&
    (al_string_find(x7_err, "payload length mismatch", int64_t{0}) >= int64_t{0}))) {
    return al_cat("Hostile XAO7 OOB rel_syms gave wrong error: ", al_str(x7_err));
  } else if (!(al_is_str(x8_err) &&
    (al_string_find(x8_err, "payload length mismatch", int64_t{0}) >= int64_t{0}))) {
    return al_cat("Hostile XAO8 OOB rel_syms gave wrong error: ", al_str(x8_err));
  } else if (!((xal_list_len(mb_syms) == int64_t{1}) && (al_len(al_head(mb_syms)) == int64_t{2048}))) {
    return "Mach-O duplicate strx symtab bomb did not deduplicate to 1 symbol";
  } else if (!((xal_list_len(cb_syms) == int64_t{1}) && (al_len(al_head(cb_syms)) == int64_t{2048}))) {
    return "COFF duplicate strtab-offset symtab bomb did not deduplicate to 1 symbol";
  } else if (xal_list_len(mo_syms) > int64_t{48}) {
    return "Mach-O overlapping-suffix symtab bomb exceeded O(N) byte cap";
  } else if (!(xal_list_len(msyms) == int64_t{512})) {
    return "Mach-O ext sym sort/dedup count mismatch";
  } else if (!(al_equal(al_head(msyms), "_s1"))) {
    return "Mach-O ext sym sort order mismatch";
  } else if (!(al_equal(csyms, al_list("_ok_long_sym")))) {
    return "COFF ext-syms failed strtab boundary/header-offset check";
  } else {
    return nullptr;
  }
}

/// Build Mach-O nlist_64 records with distinct strx offsets k..lim-1 for overlapping-suffix OOM-cap testing.
// local
[[nodiscard]] std::string xal_st_make_macho_overlap_nlists(int64_t k, int64_t lim, XalStrlist acc) {
  if (k >= lim) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto rec = al_bytes_concat(al_list(
      al_bytes_u32(k),
      al_bytes_byte(int64_t{15}),
      al_bytes_byte(int64_t{1}),
      xal_bytes_of(sexp(int64_t{0}, int64_t{0})),
      xal_zeros(int64_t{8})
    ));
    return xal_st_make_macho_overlap_nlists(al_fx_add(k, int64_t{1}), lim, al_cons(rec, acc));
  }
}

/// Run all AArch64, init-freeze-top, and XAO7/BTBL linker self-test suites in sequence.
// effects: (!fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_a64_tests() {
  return al_or(
    xal_st_reloc_slice_bias(),
    [&]() -> AlVal {
      return al_or(
        xal_st_btbl_framing(),
        [&]() -> AlVal {
          return al_or(
            xal_st_xao7_hostile_decode(),
            [&]() -> AlVal {
              return al_or(
                xal_st_init_freeze_top_order(),
                [&]() -> AlVal {
                  return al_or(
                    xal_st_a64_xao6_and_parse(),
                    [&]() -> AlVal {
                      return al_or(
                        xal_st_a64_link_and_relocs(),
                        [&]() -> AlVal {
                          return al_or(
                            xal_st_a64_veneer_and_guards(),
                            [&]() -> AlVal {
                              return al_or(xal_st_a64_fwd_veneer_and_guards(), [&]() -> AlVal { return xal_st_btbl_and_xao7(); });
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
      );
    }
  );
}

/// Write fixture units and return a manifest in source order.
// effects: (!io !fs)
[[nodiscard]] XalStrlist xal_st_xif_write_units(std::string td, XalStrlist sources, int64_t i, XalStrlist paths) {
  if (al_is_null(sources)) {
    return al_reverse(paths);
  } else {
    const auto path = xal_path_join(td, al_cat("unit-", al_str(i), ".aln"));
    [[maybe_unused]] const auto _w = bytes_write_file(al_head(sources), path, int64_t{384});
    return xal_st_xif_write_units(
      td,
      al_tail(sources),
      al_fx_add(i, int64_t{1}),
      al_cons(al_cat(path, "\n"), paths)
    );
  }
}

/// Run one manifest through each target and check the value `main` prints or the specific build error. An
/// aarch64-linux binary runs under `qemu`; with `qemu` "" it is only built (the caller reports the run as [SKIP]).
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_xif_backends(std::string td, std::string comp, std::string man, XalStrlist targets, std::string want, bool bad, std::string qemu) {
  if (al_is_null(targets)) {
    return nullptr;
  } else {
    const auto target = al_head(targets);
    const auto a64 = al_equal(target, "aarch64-linux");
    const auto out = xal_path_join(td, al_cat(target, ".elf"));
    const auto cache = xal_path_join(td, al_cat("cache-", target));
    const auto [_stats, err] = xal_build_manifest_target(
      man,
      out,
      comp,
      cache,
      al_cons(int64_t{0}, int64_t{180224}),
      target
    );
    const auto problem = [&]() -> AlVal {
      if (bad) {
        if (al_truthy(err) && (al_string_find(err, want, int64_t{0}) >= int64_t{0})) {
          return nullptr;
        } else {
          return al_cat("expected ", want, ", got ", al_or(err, [&]() -> AlVal { return "success"; }));
        }
      } else if (al_truthy(err)) {
        return err;
      } else if (al_truthy(a64) && al_equal(qemu, "")) {
        return nullptr;
      } else {
        const auto r = al_sys_exec(al_if(al_truthy(a64), [&]() { return al_list(qemu, out, "--call", "main"); }, [&]() { return al_list(out, "--call", "main"); }), "");
        if ((al_head(r) == int64_t{0}) && al_equal(al_head(al_tail(r)), al_cat(want, "\n"))) {
          return nullptr;
        } else {
          return al_cat("expected ", want, ", got ", al_head(al_tail(r)), al_nth(int64_t{2}, r));
        }
      }
    }();
    if (al_truthy(problem)) {
      return al_cat(target, ": ", problem);
    } else {
      return xal_st_xif_backends(td, comp, man, al_tail(targets), want, bad, qemu);
    }
  }
}

/// Exercise the real XIF1/XAO7 stages in an isolated manifest and cache on `targets` (AArch64 runs under `qemu`).
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_xif_build_on(std::string comp, std::string label, XalStrlist sources, std::string want, bool bad, XalStrlist targets, std::string qemu) {
  const auto [td, temp_err] = xal_mktemp_dir("xa_xif_test");
  if (al_truthy(temp_err)) {
    return temp_err;
  } else {
    const auto man = xal_path_join(td, "test.manifest");
    const auto paths = xal_st_xif_write_units(td, sources, int64_t{0}, nullptr);
    [[maybe_unused]] const auto _w = bytes_write_file(al_bytes_concat(paths), man, int64_t{384});
    const auto problem = xal_st_xif_backends(td, comp, man, targets, want, bad, qemu);
    (void)(xal_rm_temp_dir(td));
    if (al_truthy(problem)) {
      return al_cat(label, ": ", problem);
    } else {
      return nullptr;
    }
  }
}

/// Exercise the real XIF1/XAO7 stages in an isolated manifest and cache on x86-64 AIR.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_xif_build(std::string comp, std::string label, XalStrlist sources, std::string want, bool bad) {
  return xal_st_xif_build_on(comp, label, sources, want, bad, sexp("x86_64-linux"), "");
}

/// First executable regular file `nm` in `dirs` (the system bin dirs `sys-exec` resolves bare names in), or "".
// effects: (!fs-ro !try)
[[nodiscard]] std::string xal_st_which_in(std::string nm, XalStrlist dirs) {
  if (al_is_null(dirs)) {
    return "";
  } else {
    const auto p = al_cat(al_head(dirs), "/", nm);
    const auto st = xal_stat_quiet(p);
    if (al_truthy(xal_reg_stat_p(st)) && (!((al_nth(int64_t{2}, st) & int64_t{73}) == int64_t{0}))) {
      return p;
    } else {
      return xal_st_which_in(nm, al_tail(dirs));
    }
  }
}

/// Probe `$HOME/.local/bin/<nm>` for an optional tool only when it and that directory are owned by the user and not
/// group- (unless the user's own group) or world-writable; "" otherwise.
// effects: !exec
[[nodiscard]] std::string xal_st_which_local(std::string nm) {
  const auto sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ?\?\?\?\?\?\?\?w*) return 1;; ?\?\?\?\?w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac";
  const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd, "_", nm), "");
  if (al_head(ex) == int64_t{0}) {
    return al_head(al_tail(ex));
  } else {
    return "";
  }
}

/// Absolute path of optional tool `nm` in the system bin dirs, else a safe `$HOME/.local/bin` entry; "" when absent.
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::string xal_st_which(std::string nm) {
  const auto p = xal_st_which_in(nm, sexp("/usr/bin", "/bin", "/usr/local/bin"));
  if (al_equal(p, "")) {
    return xal_st_which_local(nm);
  } else {
    return p;
  }
}

/// Locate qemu-aarch64 (else qemu-aarch64-static) to run the AArch64 XIF self-test binaries; "" when absent.
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::string xal_st_find_qemu() {
  const auto q = xal_st_which("qemu-aarch64");
  if (al_equal(q, "")) {
    return xal_st_which("qemu-aarch64-static");
  } else {
    return q;
  }
}

/// Cover provisional fields, late Wave-2 activation, reserved twin defs/structs/ADTs/macros, and module flattening.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_xif_resolution(std::string comp) {
  return al_or(
    xal_st_xif_build(
      comp,
      "cross-unit fields",
      al_list(
        "(type (Id a) a) (struct (Box a) (val a)) (data (Opt a) None (Some (val a)))",
        "(struct Pt (x (Id f64))) (struct Hold (b (Box i64))) (data Wrap (W (x (Opt i64))) Empty)\n         (def mk () (list (pt-x (make-pt 1.5)) (box-val (hold-b (make-hold (make-box 42))))))\n         (def wrap () -> Wrap (W (Some 24)))",
        "(def main () (list (mk) (match (wrap) ((W (Some n)) n) (_ 0))))"
      ),
      "((1.5 42) 24)",
      false
    ),
    [&]() -> AlVal {
      return al_or(
        xal_st_xif_build(
          comp,
          "undefined generic field",
          al_list("(struct Hold (b (Missing i64)))", "(def main () 42)"),
          "unknown parameterized type missing",
          true
        ),
        [&]() -> AlVal {
          return al_or(
            xal_st_xif_build(
              comp,
              "wrong sibling type arity",
              al_list("(struct (Box a) (val a))", "(struct Hold (b (Box i64 str))) (def main () 42)"),
              "Type box expects 1 type argument, got 2",
              true
            ),
            [&]() -> AlVal {
              return al_or(
                xal_st_xif_build(
                  comp,
                  "caller-owned Wave-2 alias",
                  al_list(
                    "(def get-k ((m MyMap)) -> i64 (map-get-or m \"k\" 0))",
                    "(type MyMap (map str i64)) (def dyn-list () -> any (list 42))\n         (def take-str ((s str)) -> i64 (string-length s))\n         (def main () -> i64\n           (let ((xs (dyn-list)) (n (get-k (map \"k\" 7))))\n             (+ n (if (and (pairp xs) (stringp (car xs))) (take-str (car xs)) 0))))"
                  ),
                  "7",
                  false
                ),
                [&]() -> AlVal {
                  return al_or(
                    xal_st_xif_build(
                      comp,
                      "reserved parser twin",
                      al_list("(def xa-std-parse-lisp-try (s) nil)", "(def main () 42)"),
                      "Reserved internal name: xa-std-parse-lisp-try",
                      true
                    ),
                    [&]() -> AlVal {
                      return al_or(
                        xal_st_xif_build(
                          comp,
                          "reserved parser twin via data",
                          al_list(
                            "(data Fake (xa-std-parse-lisp-try (x any)))",
                            "(def main () !try (xa-std-parse-lisp-try \"(+ 1 2)\"))"
                          ),
                          "Reserved internal name: xa-std-parse-lisp-try",
                          true
                        ),
                        [&]() -> AlVal {
                          return al_or(
                            xal_st_xif_build(
                              comp,
                              "reserved pvec len via data",
                              al_list("(data Fake (xa-pvec-len (x any)))", "(def main () (xa-pvec-len (pvec-empty)))"),
                              "Reserved internal name: xa-pvec-len",
                              true
                            ),
                            [&]() -> AlVal {
                              return al_or(
                                xal_st_xif_build(
                                  comp,
                                  "reserved pvec pred via struct",
                                  al_list("(struct xa-pvec-ok (v i64))", "(def main () (xa-pvec-ok-p (pvec-empty)))"),
                                  "Reserved internal name: xa-pvec-ok-p",
                                  true
                                ),
                                [&]() -> AlVal {
                                  return al_or(
                                    xal_st_xif_build(
                                      comp,
                                      "reserved pvec acc via struct",
                                      al_list(
                                        "(struct xa-pvec (len i64) (ref i64))",
                                        "(def main () (xa-pvec-len (pvec-empty)))"
                                      ),
                                      "Reserved internal name: xa-pvec-len",
                                      true
                                    ),
                                    [&]() -> AlVal {
                                      return al_or(
                                        xal_st_xif_build(
                                          comp,
                                          "reserved parser acc via struct",
                                          al_list(
                                            "(struct xa-std-parse-lisp (try i64))",
                                            "(def main () (xa-std-parse-lisp-try \"(+ 1 2)\"))"
                                          ),
                                          "Reserved internal name: xa-std-parse-lisp-try",
                                          true
                                        ),
                                        [&]() -> AlVal {
                                          return al_or(
                                            xal_st_xif_build(
                                              comp,
                                              "reserved pvec len via defmacro",
                                              al_list("(defmacro xa-pvec-len (x) 999)", "(def main () (xa-pvec-len (pvec-empty)))"),
                                              "reserved name",
                                              true
                                            ),
                                            [&]() -> AlVal {
                                              return al_or(
                                                xal_st_xif_build(
                                                  comp,
                                                  "cross-unit macro with mixed-case head",
                                                  al_list("(DeFmAcRo inc1 (x) `(+ ,x 1))", "(def main () (inc1 41))"),
                                                  "42",
                                                  false
                                                ),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    xal_st_xif_build(
                                                      comp,
                                                      "cross-unit macro with escaped head",
                                                      al_list("(|def\\macro| inc1 (x) `(+ ,x 1))", "(def main () (inc1 41))"),
                                                      "42",
                                                      false
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_or(
                                                        xal_st_xif_build(
                                                          comp,
                                                          "module field and macro prelude",
                                                          al_list(
                                                            "(type Real f64)",
                                                            "(module gm (export Wrap make-wrap wrap-x) (struct Wrap (x Real)))",
                                                            "(defmacro real-value () 3.5) (def main () (gm/wrap-x (gm/make-wrap (real-value))))"
                                                          ),
                                                          "3.5",
                                                          false
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_or(
                                                            xal_st_xif_build(
                                                              comp,
                                                              "module field with outer type and sibling import",
                                                              al_list(
                                                                "(type Real f64)",
                                                                "(module a (export wrap-real) (def wrap-real () 99))\n         (module b (export Wrap make-wrap wrap-x call-a) (import a) (struct Wrap (x Real)) (def call-a () (wrap-real)))",
                                                                "(def main () (list (b/wrap-x (b/make-wrap 2.5)) (b/call-a)))"
                                                              ),
                                                              "(2.5 99)",
                                                              false
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_or(
                                                                xal_st_xif_build(
                                                                  comp,
                                                                  "genuine 2-field module import collision still rejected",
                                                                  al_list(
                                                                    "(module a (export wrap-real) (def wrap-real () 99))\n         (module b (export Wrap make-wrap wrap-x call-a) (import a) (struct Wrap (x real)) (def call-a () (wrap-real)))",
                                                                    "(def main () (list (b/wrap-x (b/make-wrap 2.5 1)) (b/call-a)))"
                                                                  ),
                                                                  "conflicts with local definition in b",
                                                                  true
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_or(
                                                                    xal_st_xif_build(
                                                                      comp,
                                                                      "cross-unit effect-poly direct effectful fn arg",
                                                                      al_list(
                                                                        "(module mh (export apply1) (def (apply1 !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (funcall f x)))",
                                                                        "(module mio (export bump-io) (def bump-io ((x i64)) -> i64 !io (if nil (print x) nil) (+ x 1)))",
                                                                        "(def main () -> i64 !io (mh/apply1 mio/bump-io 41))"
                                                                      ),
                                                                      "42",
                                                                      false
                                                                    ),
                                                                    [&]() -> AlVal {
                                                                      return al_or(
                                                                        xal_st_xif_build(
                                                                          comp,
                                                                          "cross-unit effect-poly missing caller cap rejected",
                                                                          al_list(
                                                                            "(module mh (export apply1) (def (apply1 !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (funcall f x)))",
                                                                            "(module mio (export bump-io) (def bump-io ((x i64)) -> i64 !io (if nil (print x) nil) (+ x 1)))",
                                                                            "(def main () -> i64 (mh/apply1 mio/bump-io 41))"
                                                                          ),
                                                                          "requires !io",
                                                                          true
                                                                        ),
                                                                        [&]() -> AlVal {
                                                                          return al_or(
                                                                            xal_st_xif_build(
                                                                              comp,
                                                                              "untyped cross-unit multiple values",
                                                                              al_list(
                                                                                "(def two () (values 1 2)) (def three (x) (if (> x 0) (values x (+ x 1) (+ x 2)) (values 0 0 0)))\n         (def spin-a (n) (if (= n 0) 'done (spin-b (- n 1))))",
                                                                                "(def fwd () (two)) (def spin-b (n) (spin-a n))",
                                                                                "(def main () (list (bind (x y) (two) (list x y)) (bind (x y) (fwd) (list x y)) (bind (a b c) (three 5) (list a b c))\n           (spin-a 1000000)))"
                                                                              ),
                                                                              "((1 2) (1 2) (5 6 7) done)",
                                                                              false
                                                                            ),
                                                                            [&]() -> AlVal {
                                                                              return al_or(
                                                                                xal_st_xif_build(
                                                                                  comp,
                                                                                  "cross-unit &rest packing (bare and typed, direct and apply)",
                                                                                  al_list(
                                                                                    "(def g (a &rest xs) (list a xs))\n         (def u1-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs)))",
                                                                                    "(def fwd (q) (g q 20 30))",
                                                                                    "(def main () (list (g 10 20) (u1-sum 10 1 2 3) (fwd 10) (apply g 10 (list 1 2)) (g 10)))"
                                                                                  ),
                                                                                  "((10 (20)) 13 (10 (20 30)) (10 (1 2)) (10 nil))",
                                                                                  false
                                                                                ),
                                                                                [&]() -> AlVal {
                                                                                  return al_or(
                                                                                    xal_st_xif_build(
                                                                                      comp,
                                                                                      "private defmacro with cross-unit module import",
                                                                                      al_list(
                                                                                        "(module m1 (export f) (def f () -> i64 42))",
                                                                                        "(module m2 (export g) (import m1 :as m1) (defmacro id (x) x) (def g () -> i64 (id (m1/f))))",
                                                                                        "(import m2 :as m2) (def main () -> i64 (m2/g))"
                                                                                      ),
                                                                                      "42",
                                                                                      false
                                                                                    ),
                                                                                    [&]() -> AlVal {
                                                                                      return al_or(
                                                                                        xal_st_xif_build(
                                                                                          comp,
                                                                                          "private defmacro with unqualified cross-unit import",
                                                                                          al_list(
                                                                                            "(module m1 (export f) (def f () -> i64 40))",
                                                                                            "(module m2 (export g) (import m1) (defmacro add2 (x) `(+ ,x 2)) (def g () -> i64 (add2 (f))))",
                                                                                            "(import m2 :as m2) (def main () -> i64 (m2/g))"
                                                                                          ),
                                                                                          "42",
                                                                                          false
                                                                                        ),
                                                                                        [&]() -> AlVal {
                                                                                          return al_or(
                                                                                            xal_st_xif_build(
                                                                                              comp,
                                                                                              "private defmacro calling imported sibling pure helper",
                                                                                              al_list(
                                                                                                "(module mh (export mk) (def- bump ((n i64)) -> i64 (+ n 2)) (def mk ((n i64)) -> i64 (bump n)))",
                                                                                                "(module m2 (export g) (import mh :as h) (def- w ((n i64)) -> i64 (h/mk n)) (defmacro gen () (w 40)) (def g () -> i64 (gen)))",
                                                                                                "(import m2 :as m2) (def main () -> i64 (m2/g))"
                                                                                              ),
                                                                                              "42",
                                                                                              false
                                                                                            ),
                                                                                            [&]() -> AlVal {
                                                                                              return xal_st_xif_build(
                                                                                                comp,
                                                                                                "chained private-macro helper called by needed sibling private macro",
                                                                                                al_list(
                                                                                                  "(module ma (export mk) (defmacro twice (x) `(* 2 ,x)) (def mk ((n i64)) -> i64 (twice n)))",
                                                                                                  "(module mb (export g em) (import ma :as a) (defmacro gen () (a/mk 21)) (defmacro em () 0) (def g () -> i64 (gen)))",
                                                                                                  "(import mb :as b) (def main () -> i64 (+ (b/em) (b/g)))"
                                                                                                ),
                                                                                                "42",
                                                                                                false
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
              );
            }
          );
        }
      );
    }
  );
}

/// Wave-T9C across real units: a unit declaring `(trait ...)` and `(impl ...)` publishes `__xa_trait_meta` and
/// `__xa_impl_meta` in its XIF1 interface, so a sibling that declares neither resolves trait-method calls and
/// constrained generics against it and links and runs; whole-program impl coherence rejects one `(trait, type)` or
/// one `(trait, constructor)` blanket impl provided by two units, while two types stay legal.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_xif_t9c_cross_unit(std::string comp) {
  const auto trait_u = "(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n";
  const auto impl_i64 = "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (- x y)))\n";
  const auto bimpl_l = "(impl ((a Ord)) (Ord (list a)) (def cmp ((x (list a)) (y (list a))) -> i64 (- (len x) (len y))))\n";
  const auto impl_str = "(impl (Ord str) (def cmp ((x str) (y str)) -> i64 (- (len x) (len y))))\n";
  return al_or(
    xal_st_xif_build(
      comp,
      "cross-unit trait call and constrained generic",
      al_list(
        al_cat(trait_u, impl_i64),
        al_cat("(def (mx (a Ord)) ((x a) (y a)) -> a (if (> (cmp x y) 0) x y))\n", "(def main () -> (list i64) (list (cmp 9 2) (mx 3 8)))\n")
      ),
      "(7 8)",
      false
    ),
    [&]() -> AlVal {
      return al_or(
        xal_st_xif_build(
          comp,
          "cross-unit effect-polymorphic constrained generic",
          al_list(
            al_cat(trait_u, impl_i64),
            al_cat("(def (mx (a Ord) !e) ((x a) (y a)) -> a !e (if (> (cmp x y) 0) x y))\n", "(def main () -> i64 (mx 7 3))\n")
          ),
          "7",
          false
        ),
        [&]() -> AlVal {
          return al_or(
            xal_st_xif_build(
              comp,
              "one trait implemented for two types across units",
              al_list(
                trait_u,
                impl_i64,
                impl_str,
                "(def main () -> (list i64) (list (cmp 9 2) (cmp \"abc\" \"d\")))\n"
              ),
              "(7 2)",
              false
            ),
            [&]() -> AlVal {
              return al_or(
                xal_st_xif_build(
                  comp,
                  "duplicate cross-unit impl rejected",
                  al_list(
                    trait_u,
                    "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 111))\n",
                    "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 999))\n",
                    "(def main () -> i64 (cmp 1 2))\n"
                  ),
                  "duplicate impl of trait",
                  true
                ),
                [&]() -> AlVal {
                  return xal_st_xif_build(
                    comp,
                    "duplicate cross-unit blanket impl rejected",
                    al_list(
                      al_cat(trait_u, impl_i64, bimpl_l, "(def h1 () -> i64 (cmp (list 1) (list 2)))\n"),
                      al_cat(bimpl_l, "(def main () -> i64 (+ (h1) (cmp (list 3) (list 4))))\n")
                    ),
                    "duplicate impl of trait",
                    true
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

/// Whole-program ADT tag bases across units on x86-64 AIR and aarch64-linux (run under `qemu`, built only when ""):
/// taa/tguh share hash slot 23117, tab/tgui slot 23118 and tac slot 23119, so later units' isolated bases are pinned to
/// the whole-program ones and sibling metas must carry the pinned bases when a pinned unit is refined or compiled.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_xif_adt_bases(std::string comp, std::string qemu) {
  const auto tgts = sexp("x86_64-linux", "aarch64-linux");
  return al_or(
    xal_st_xif_build_on(
      comp,
      "whole-program ADT tag bases across colliding units",
      al_list(
        "(data Taa (A1) (A2 (x i64)))",
        "(data Tguh (G1) (G2 (y i64))) (def mk-g2 (n) (G2 n)) (def tg (v) (match v ((G1) 'g1) ((G2 y) (list 'g2 y)) (_ 'other)))",
        "(def ta (v) (match v ((A1) 'a1) ((A2 x) (list 'a2 x)) (_ 'other))) (data Tab (B1) (B2 (z i64)))",
        "(def main () (list (A2 1) (mk-g2 2) (B2 3) (ta (mk-g2 4)) (tg (A2 5)) (tg (B2 6)) (taa-p (mk-g2 7)) (tab-p (B2 8))))"
      ),
      "(#(1480489 1) #(1480553 2) #(1480617 3) other other other nil t)",
      false,
      tgts,
      qemu
    ),
    [&]() -> AlVal {
      return al_or(
        xal_st_xif_build_on(
          comp,
          "pinned ADT field naming a sibling isolated at its pinned base",
          al_list(
            "(data Taa (A1) (A2 (x i64)))",
            "(data Tguh (G1) (G2 (b Tab))) (def tg (v) (match v ((G1) 'g1) ((G2 b) (list 'g2 (tab-p b))) (_ 'other)))",
            "(data Tab (B1) (B2 (z i64)))",
            "(def main () (list (A2 1) (G2 (B2 2)) (B2 3) (tg (G2 (B1))) (tg (B2 4)) (taa-p (G1)) (tguh-p (B1)) (tab-p (G2 (B1)))\n             (match (G2 (B2 5)) ((G2 (B2 z)) z) (_ 0))))"
          ),
          "(#(1480489 1) #(1480553 #(1480617 2)) #(1480617 3) (g2 t) other nil nil nil 5)",
          false,
          tgts,
          qemu
        ),
        [&]() -> AlVal {
          return al_or(
            xal_st_xif_build_on(
              comp,
              "pinned ADT field naming a generic sibling",
              al_list(
                "(data Taa (A1) (A2 (x i64)))",
                "(data Tguh (G1) (G2 (b (Tab i64)))) (def tg ((v Tguh)) (match v ((G1) 'g1) ((G2 (B2 z)) (list 'g2 z)) ((G2 b) (list 'g2b (tab-p b)))))",
                "(data (Tab a) (B1) (B2 (z a)))",
                "(def main () (list (G2 (B2 2)) (B2 3) (tg (G2 (B2 4))) (tg (G2 (B1))) (tg (G1)) (tab-p (G1)) (tguh-p (B1)) (taa-p (G1))))"
              ),
              "(#(1480553 #(1480617 2)) #(1480617 3) (g2 4) (g2b t) g1 nil nil nil)",
              false,
              tgts,
              qemu
            ),
            [&]() -> AlVal {
              return al_or(
                xal_st_xif_build_on(
                  comp,
                  "pinned ADT fields naming two siblings isolated at one base",
                  al_list(
                    "(data Taa (A1) (A2 (x i64)))",
                    "(data Tguh (G1) (G2 (y i64)))",
                    "(data Tab (B1 (a Taa) (g Tguh)) (B2)) (def tb (v) (match v ((B1 a g) (list (taa-p a) (tguh-p g) (tguh-p a))) ((B2) 'b2) (_ 'other)))",
                    "(def main () (list (A2 1) (G2 2) (B1 (A1) (G2 3)) (tb (B1 (A2 4) (G1))) (tb (G2 5)) (tb (B2)) (taa-p (G1)) (tguh-p (A1))\n             (match (B1 (A2 6) (G2 7)) ((B1 (A2 x) (G2 y)) (list x y)) (_ 0))))"
                  ),
                  "(#(1480489 1) #(1480553 2) #(1480616 #(1480488) #(1480553 3)) (t t nil) other b2 nil nil (6 7))",
                  false,
                  tgts,
                  qemu
                ),
                [&]() -> AlVal {
                  return xal_st_xif_build_on(
                    comp,
                    "mutual and chained colliding ADTs across units",
                    al_list(
                      "(data Taa (A1) (A2 (i Tgui)))",
                      "(data Tguh (G1) (G2 (b Tab))) (def tg (v) (match v ((G1) 'g1) ((G2 b) (list 'g2 (tab-p b))) (_ 'other)))",
                      "(data Tab (B1) (B2 (g Tguh)) (B3 (c Tac)))\n           (def tb (v) (match v ((B1) 'b1) ((B2 g) (list 'b2 (tguh-p g))) ((B3 c) (list 'b3 (tac-p c))) (_ 'other)))",
                      "(data Tac (C1 (a Taa)) (C2))",
                      "(data Tgui (I1) (I2 (c Tac))) (def ti (v) (match v ((I1) 'i1) ((I2 c) (list 'i2 (tac-p c))) (_ 'other)))",
                      "(def main () (list (A2 (I2 (C2))) (G2 (B2 (G1))) (B3 (C1 (A1))) (I1) (tg (B1)) (tg (G2 (B3 (C2)))) (tb (G2 (B1)))\n             (tb (B2 (G1))) (tb (B3 (C2))) (ti (C2)) (ti (I2 (C1 (A1)))) (taa-p (I1)) (tab-p (G1)) (tac-p (I1)) (tgui-p (B1))\n             (match (A2 (I2 (C1 (A2 (I1))))) ((A2 (I2 (C1 (A2 (I1))))) 'deep) (_ 'flat))))"
                    ),
                    "(#(1480489 #(1480745 #(1480681))) #(1480553 #(1480617 #(1480552))) #(1480618 #(1480680 #(1480488))) #(1480744) other (g2 t) other (b2 t) (b3 t) other (i2 t) nil nil nil nil deep)",
                    false,
                    tgts,
                    qemu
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

/// Reject -0 on unsigned CLI flags (--workers, --bss-size) and fail closed without blocking on FIFO/ELOOP/dir manifests and sources.
// local
// effects: (!fs !exec !try)
[[nodiscard]] std::optional<std::string> xal_st_hostile_cli_io() {
  const auto ew0 = xal_err_of(xal_parse_cli(sexp("--workers", "-0"), xal_default_cli_opts()));
  const auto eb0 = xal_err_of(xal_parse_cli(sexp("--bss-size", "-0"), xal_default_cli_opts()));
  if (al_is_null(ew0) || al_is_null(eb0)) {
    return "CLI accepted -0 for --workers or --bss-size";
  } else {
    const auto [td, terr] = xal_mktemp_dir("xa_hostile_io");
    if (al_truthy(terr)) {
      return terr;
    } else {
      const auto fifo = xal_path_join(td, "p.fifo");
      const auto eloop = xal_path_join(td, "loop");
      const auto subd = xal_path_join(td, "subd");
      const auto man_f = xal_path_join(td, "fifo_entry.manifest");
      const auto man_d = xal_path_join(td, "dir_entry.manifest");
      [[maybe_unused]] const auto _mk = al_sys_exec(al_list("mkfifo", fifo), "");
      [[maybe_unused]] const auto _ln = al_sys_exec(al_list("ln", "-s", eloop, eloop), "");
      [[maybe_unused]] const auto _md = al_sys_mkdir(subd);
      [[maybe_unused]] const auto _wf = bytes_write_file(al_cat(fifo, "\n"), man_f, int64_t{384});
      [[maybe_unused]] const auto _wd = bytes_write_file(al_cat(subd, "\n"), man_d, int64_t{384});
      const auto r_fifo_in = xal_read_input(fifo);
      const auto r_fifo_reg = xal_read_regular(fifo);
      const auto r_eloop_in = xal_read_input(eloop);
      const auto e_mf = xal_err_of(xal_read_manifest(fifo));
      const auto e_me = xal_err_of(xal_read_manifest(eloop));
      const auto e_md = xal_err_of(xal_read_manifest(subd));
      const auto e_ef = xal_err_of(xal_read_manifest(man_f));
      const auto e_ed = xal_err_of(xal_read_manifest(man_d));
      (void)(xal_rm_temp_dir(td));
      if (al_is_null(r_fifo_in) &&
        al_is_null(r_fifo_reg) &&
        al_is_null(r_eloop_in) &&
        al_truthy(e_mf) &&
        al_truthy(e_me) &&
        al_truthy(e_md) &&
        al_truthy(e_ef) &&
        al_truthy(e_ed)) {
        return std::nullopt;
      } else {
        return "FIFO/ELOOP/dir hostile manifest or source read unexpectedly succeeded";
      }
    }
  }
}

/// Reject malformed/wraparound XAO1 directives, invalid XAO7 headers, malformed XIF1 meta/sig/trigger lines, and non-converging refinement.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_r16_malformed() {
  const auto e1 = xal_err_of(xal_parse_xao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 -1 foo\nEND\n"));
  const auto e2 = xal_err_of(xal_parse_xao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 4294967296 foo\nEND\n"));
  const auto e3 = xal_err_of(xal_parse_xao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 -4294967296 foo\nEND\n"));
  const auto e4 = xal_err_of(xal_parse_xao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 2 foo\nEND\n"));
  const auto e5 = xal_err_of(xal_parse_xao1("XAO1 o1_\nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nCDATA_REL64 4294967296 foo\nEND\n"));
  const auto e6 = xal_err_of(xal_parse_xao1("XAO1 o1_\nXAO1 o2_\nEND\n"));
  const auto e7 = xal_err_of(xal_parse_xao1("XAO1 o1_\nARCH aarch64\nTEXT_LEN 8\nTEXT_HEX 1f2003d51f2003d5\nTEXT_REL_A64_ABS64 1 foo\nEND\n"));
  const auto e8 = xal_err_of(xal_parse_xao1("XAO1 o1_\nCDATA_LEN 32\nCDATA_HEX 0000000000000000000000000000000000000000000000000000000000000000\nEXPORT f @cdata+0 @cdata+16 -1\nEND\n"));
  const auto e9 = xal_err_of(xal_parse_xao1("XAO1 o1_\nARCH aarch64\nTEXT_LEN 8\nTEXT_HEX 0100009021000091\nTEXT_REL_A64_ADR21 4 foo\nEND\n"));
  const auto ex1 = xal_err_of(xal_decode_xao2_safe(al_cat("XAO7", xal_zeros(int64_t{88}))));
  const auto ex2 = xal_err_of(
    xal_decode_xao2_safe(
      al_bytes_concat(al_list(
        "XAO7",
        al_bytes_u32(int64_t{32}),
        al_bytes_u32(int64_t{3}),
        xal_zeros(int64_t{80}),
        "o1_"
      ))
    )
  );
  const auto ex3 = xal_err_of(
    xal_decode_xao2_safe(
      al_bytes_concat(al_list(
        "XAO7",
        al_bytes_u32(int64_t{16}),
        al_bytes_u32(int64_t{3}),
        al_bytes_u32(int64_t{0}),
        al_bytes_u32(int64_t{5}),
        xal_zeros(int64_t{72}),
        "o1_12345"
      ))
    )
  );
  const auto ei1 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_struct_meta)\n"));
  const auto ei2 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_data_meta)\n"));
  const auto ei3 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_mod_meta \"m\" (123) () () ())\n"));
  const auto ei4 = xal_err_of(xal_xif_parse("XIF1\nS f 1 (def f (x . y) nil)\n"));
  const auto ei5 = xal_err_of(xal_xif_parse("XIF1\nS f 99 (def f (x) nil)\n"));
  const auto ei6 = xal_err_of(xal_xif_parse("XIF1\nT a\nT b\n"));
  const auto ei7 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_data_base \"m0/s\")\n"));
  const auto ei8 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_data_base \"m0/s\" 1001)\n"));
  const auto ei9 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_data_base \"\" 1000)\n"));
  const auto efp = xal_err_of(
    xal_xif_refine_fp(
      int64_t{4},
      int64_t{4},
      AlMap{},
      AlMap{},
      std::vector<AlVal>{},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      "",
      "",
      "",
      "",
      nullptr,
      AlMap{},
      int64_t{1}
    )
  );
  if (al_truthy(e1) &&
    al_truthy(e2) &&
    al_truthy(e3) &&
    al_truthy(e4) &&
    al_truthy(e5) &&
    al_truthy(e6) &&
    al_truthy(e7) &&
    al_truthy(e8) &&
    al_truthy(e9) &&
    al_truthy(ex1) &&
    al_truthy(ex2) &&
    al_truthy(ex3) &&
    al_truthy(ei1) &&
    al_truthy(ei2) &&
    al_truthy(ei3) &&
    al_truthy(ei4) &&
    al_truthy(ei5) &&
    al_truthy(ei6) &&
    al_truthy(ei7) &&
    al_truthy(ei8) &&
    al_truthy(ei9) &&
    al_truthy(efp) &&
    (al_string_find(efp, "did not converge", int64_t{0}) >= int64_t{0})) {
    return xal_st_hostile_cli_io();
  } else {
    return "malformed XAO1/XAO7/XIF1/refine-cap check unexpectedly succeeded";
  }
}

/// Build the `m0..m<hops-1>` module-alias chain units followed by `mw` (`(struct W (x T<hops-1>))`) and `main-src`.
[[nodiscard]] XalStrlist xal_st_r18_alias_chain_loop(int64_t i, int64_t hops, std::string main_src, XalStrlist acc) {
  if (i >= hops) {
    const auto last_i = al_str(al_fx_sub(hops, int64_t{1}));
    const auto mw = al_bytes_concat(al_list(
      "(module mw (export W make-w w-x w-p) (import m",
      last_i,
      ") (struct W (x T",
      last_i,
      ")))"
    ));
    return al_reverse(al_cons(main_src, al_cons(mw, acc)));
  } else {
    const auto si = al_str(i);
    const auto u = [&]() -> AlVal {
      if (i == int64_t{0}) {
        return "(module m0 (export T0) (type T0 f64))";
      } else {
        const auto sp = al_str(al_fx_sub(i, int64_t{1}));
        return al_bytes_concat(al_list(
          "(module m",
          si,
          " (export T",
          si,
          ") (import m",
          sp,
          ") (type T",
          si,
          " T",
          sp,
          "))"
        ));
      }
    }();
    return xal_st_r18_alias_chain_loop(al_fx_add(i, int64_t{1}), hops, main_src, al_cons(u, acc));
  }
}

/// Construct a multi-unit manifest with a `hops`-long cross-unit module alias chain feeding `(struct W (x T<hops-1>))`.
[[nodiscard]] XalStrlist xal_st_r18_alias_chain(int64_t hops, std::string main_src) {
  return xal_st_r18_alias_chain_loop(int64_t{0}, hops, main_src, nullptr);
}

/// Round-16/18 cross-unit XAO/XIF1 self-tests on x86-64 AIR and aarch64-linux: cross-unit module imports (diamond, cyclic,
/// 3/9/12-hop alias chains, ADT match, defmacro), duplicate module rejection, module privacy + opaque types + colliding
/// private ADT tag-base allocation, and concrete effect-annotated fn params + funcall/apply eta-wrapping.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_r16_xao_checks(std::string comp, std::string qemu) {
  const auto tgts = sexp("x86_64-linux", "aarch64-linux");
  const auto priv_u0 = "(module m0 (export leak leak2) (data Secret S1 S2) (def leak () -> any (S2)) (def leak2 () -> any (S1))) (import m0) (def get-leak () (leak)) (def get-leak2 () (leak2))";
  const auto priv_u0_ar = "(module m0 (export leak leak2) (data Secret (S1 (a i64) (b i64)) (S2 (c i64))) (def leak () -> any (S2 99)) (def leak2 () -> any (S1 1 2))) (import m0) (def get-leak () (leak)) (def get-leak2 () (leak2))";
  const auto nire_u1 = "(data Nire Red Green)";
  const auto cls_u2 = "(def classify (c) (match c (Red 'red) (Green 'green) (_ 'other))) (def main () (list (classify (get-leak)) (classify (get-leak2)) (green-p (get-leak)) (nire-p (get-leak))))";
  return al_or(
    xal_st_r16_malformed(),
    [&]() -> AlVal {
      return al_or(
        xal_st_xif_build_on(
          comp,
          "r16 diamond cross-unit module import + raw-f64 struct",
          al_list(
            "(module base (export Real Pt make-pt pt-x pt-y pt-p) (type Real f64) (struct Pt (x Real) (y Real)))",
            "(module left (export add-x) (import base) (def add-x ((p Pt) (dx Real)) -> Real (f64+ (pt-x p) dx)))",
            "(module right (export add-y) (import base) (def add-y ((p Pt) (dy Real)) -> Real (f64+ (pt-y p) dy)))",
            "(import base) (import left) (import right)\n           (def main () (let ((p (make-pt 1.5 2.5)) (fake (vec '__struct_base/pt 1.5 2.5)))\n             (list (pt-p p) (pt-p fake) (add-x p 10.0) (add-y p 20.0) (match p ((Pt a b) (f64+ a b)) (_ -1.0)))))"
          ),
          "(t nil 11.5 22.5 4.0)",
          false,
          tgts,
          qemu
        ),
        [&]() -> AlVal {
          return al_or(
            xal_st_xif_build_on(
              comp,
              "r16 cyclic cross-unit module imports",
              al_list(
                "(module m0 (export even-p) (import m1) (def even-p ((n i64)) -> bool (if (= n 0) t (odd-p (- n 1)))))",
                "(module m1 (export odd-p) (import m0) (def odd-p ((n i64)) -> bool (if (= n 0) nil (even-p (- n 1)))))",
                "(import m0) (def main () (list (even-p 10) (even-p 11)))"
              ),
              "(t nil)",
              false,
              tgts,
              qemu
            ),
            [&]() -> AlVal {
              return al_or(
                xal_st_xif_build_on(
                  comp,
                  "r16 3-hop module alias chain + 1-field raw-f64 struct",
                  al_list(
                    "(module u0 (export Real) (type Real f64))",
                    "(module m1 (export MyR) (import u0) (type MyR Real))",
                    "(module m2 (export Wrap make-wrap wrap-x wrap-p) (import m1) (struct Wrap (x MyR)))",
                    "(import m2) (def main () (let ((w (make-wrap 3.5)) (fake (vec '__struct_m2/wrap 3.5))) (list (wrap-p w) (wrap-p fake) (wrap-x w))))"
                  ),
                  "(t nil 3.5)",
                  false,
                  tgts,
                  qemu
                ),
                [&]() -> AlVal {
                  return al_or(
                    xal_st_xif_build_on(
                      comp,
                      "r18 9-hop module alias chain + 1-field raw-f64 struct",
                      xal_st_r18_alias_chain(
                        int64_t{9},
                        "(import mw) (def main () (let ((w (make-w 3.5)) (fake (vec '__struct_mw/w 3.5))) (list (w-p w) (w-p fake) (w-x w))))"
                      ),
                      "(t nil 3.5)",
                      false,
                      tgts,
                      qemu
                    ),
                    [&]() -> AlVal {
                      return al_or(
                        xal_st_xif_build_on(
                          comp,
                          "r18 9-hop module alias chain rejects wrong 2-arg ctor call",
                          xal_st_r18_alias_chain(int64_t{9}, "(import mw) (def main () (make-w 3.5 9.25))"),
                          "expects 1",
                          true,
                          tgts,
                          qemu
                        ),
                        [&]() -> AlVal {
                          return al_or(
                            xal_st_xif_build_on(
                              comp,
                              "r18 9-hop module alias chain rejects wrong 2-field struct pattern",
                              xal_st_r18_alias_chain(
                                int64_t{9},
                                "(import mw) (def main () (match (make-w 3.5) ((W a b) (list a b)) (_ nil)))"
                              ),
                              "match: wrong arity for struct",
                              true,
                              tgts,
                              qemu
                            ),
                            [&]() -> AlVal {
                              return al_or(
                                xal_st_xif_build_on(
                                  comp,
                                  "r18 12-hop module alias chain + 1-field raw-f64 struct",
                                  xal_st_r18_alias_chain(
                                    int64_t{12},
                                    "(import mw) (def main () (let ((w (make-w 3.5)) (fake (vec '__struct_mw/w 3.5))) (list (w-p w) (w-p fake) (w-x w))))"
                                  ),
                                  "(t nil 3.5)",
                                  false,
                                  tgts,
                                  qemu
                                ),
                                [&]() -> AlVal {
                                  return al_or(
                                    xal_st_xif_build_on(
                                      comp,
                                      "r16 cross-unit imported ADT + defmacro",
                                      al_list(
                                        "(module m0 (export Color Red Green Blue add2) (data Color Red Green Blue) (defmacro add2 (x) `(+ ,x 2)))",
                                        "(import m0 :as c) (def main () (list (c/add2 40) (match (c/Red) (c/Red 1) (c/Green 2) (c/Blue 3))))"
                                      ),
                                      "(42 1)",
                                      false,
                                      tgts,
                                      qemu
                                    ),
                                    [&]() -> AlVal {
                                      return al_or(
                                        xal_st_xif_build_on(
                                          comp,
                                          "r16 duplicate module across units rejected",
                                          al_list(
                                            "(module m (export f) (def f () 1))",
                                            "(module m (export g) (def g () 2))",
                                            "(def main () (+ (m/f) (m/g)))"
                                          ),
                                          "duplicate module m",
                                          true,
                                          tgts,
                                          qemu
                                        ),
                                        [&]() -> AlVal {
                                          return al_or(
                                            xal_st_xif_build_on(
                                              comp,
                                              "r16 module private struct ctor/accessor blocked",
                                              al_list(
                                                "(module m0 (export pub-fn) (struct Secret (x i64)) (def pub-fn () (secret-x (make-secret 42))))",
                                                "(def main () (m0/secret-x (m0/make-secret 99)))"
                                              ),
                                              "Unbound variable",
                                              true,
                                              tgts,
                                              qemu
                                            ),
                                            [&]() -> AlVal {
                                              return al_or(
                                                xal_st_xif_build_on(
                                                  comp,
                                                  "r16 module private opaque struct pass-through ok",
                                                  al_list(
                                                    "(module m0 (export mk-op read-op) (struct Secret (x i64)) (def mk-op ((n i64)) -> Secret (make-secret n)) (def read-op ((s Secret)) -> i64 (secret-x s)))",
                                                    "(import m0) (def main () (read-op (mk-op 42)))"
                                                  ),
                                                  "42",
                                                  false,
                                                  tgts,
                                                  qemu
                                                ),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    xal_st_xif_build_on(
                                                      comp,
                                                      "r16 module private opaque struct external match blocked",
                                                      al_list(
                                                        "(module m0 (export mk-op read-op) (struct Secret (x i64)) (def mk-op ((n i64)) -> Secret (make-secret n)) (def read-op ((s Secret)) -> i64 (secret-x s)))",
                                                        "(def main () (match (m0/mk-op 42) ((m0/Secret x) x) (_ -1)))"
                                                      ),
                                                      "unknown pattern head",
                                                      true,
                                                      tgts,
                                                      qemu
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_or(
                                                        xal_st_xif_build_on(
                                                          comp,
                                                          "r18 colliding private module ADT vs public ADT (private first, hash 46197)",
                                                          al_list(priv_u0, nire_u1, cls_u2),
                                                          "(other other nil nil)",
                                                          false,
                                                          tgts,
                                                          qemu
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_or(
                                                            xal_st_xif_build_on(
                                                              comp,
                                                              "r18 colliding private module ADT vs public ADT (public first, private pinned)",
                                                              al_list(nire_u1, priv_u0, cls_u2),
                                                              "(other other nil nil)",
                                                              false,
                                                              tgts,
                                                              qemu
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_or(
                                                                xal_st_xif_build_on(
                                                                  comp,
                                                                  "r18 colliding private module ADT vs public ADT (differing variant arities)",
                                                                  al_list(priv_u0_ar, nire_u1, cls_u2),
                                                                  "(other other nil nil)",
                                                                  false,
                                                                  tgts,
                                                                  qemu
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return xal_st_xif_build_on(
                                                                    comp,
                                                                    "r16 concrete effect fn param + alias + funcall/apply",
                                                                    al_list(
                                                                      "(type IoFn (fn (i64) i64 !io))",
                                                                      "(def run-io ((f IoFn) (x i64)) -> i64 !io (funcall f x))\n           (def (apply1 !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (funcall f x))",
                                                                      "(def bump-io ((x i64)) -> i64 !io (if nil (print x) nil) (+ x 1))",
                                                                      "(def main () -> (list i64) !io (list (run-io bump-io 41) (funcall apply1 bump-io 41) (apply apply1 bump-io (list 41)) (funcall run-io bump-io 41)))"
                                                                    ),
                                                                    "(42 42 42 42)",
                                                                    false,
                                                                    tgts,
                                                                    qemu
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
      );
    }
  );
}

/// Exercise real linker argv and require a fresh compile or cache hit in exactly the requested verification mode.
// local
// effects: !exec
[[nodiscard]] std::optional<std::string> xal_st_verify_ir_modes(XalStrlist argv, std::vector<bool> modes, std::vector<int64_t> misses) {
  if (al_list_empty(modes)) {
    return std::nullopt;
  } else {
    const auto verified = al_head(modes);
    const auto r = al_sys_exec(al_if(al_truthy(verified), [&]() { return al_append(argv, al_list("--verify-ir")); }, [&]() { return argv; }), "");
    const auto want = al_cat("\"user_misses\": ", al_str(al_head(misses)), ",");
    if ((al_head(r) == int64_t{0}) &&
      (al_string_find(al_head(al_tail(r)), want, int64_t{0}) >= int64_t{0})) {
      return xal_st_verify_ir_modes(argv, al_tail(modes), al_tail(misses));
    } else {
      return al_cat("XAO --verify-ir cache mode=", al_str(verified), ": expected ", want, "\n", al_head(al_tail(r)), al_nth(int64_t{2}, r));
    }
  }
}

/// Check cold and warm cache isolation, including a first-class function from another unit, on both ISAs.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] std::optional<std::string> xal_st_verify_ir(std::string comp) {
  const auto [td, err] = xal_mktemp_dir("xa_verify_ir");
  if (al_truthy(err)) {
    return err;
  } else {
    const auto man = xal_path_join(td, "test.manifest");
    const auto paths = xal_st_xif_write_units(
      td,
      al_list(
        al_cat("(def bump ((x i64)) -> i64 (+ x 1)) (def through (f) f)", "(def read-len ((v (&vec i64))) -> i64 !io (print (len v)) (len v))"),
        al_cat("(def main () (let ((f (through bump))) (funcall f 41)))", "(def borrow-demo () -> i64 !io (let (((v (!vec i64)) (vec 1 2 3))) (read-len v)))")
      ),
      int64_t{0},
      nullptr
    );
    [[maybe_unused]] const auto _w = bytes_write_file(al_bytes_concat(paths), man, int64_t{384});
    const auto argv = al_list(
      al_head(al_sys_argv()),
      "--manifest",
      man,
      "--compiler",
      comp,
      "--json",
      "--out-elf",
      xal_path_join(td, "out.elf"),
      "--cache-dir",
      xal_path_join(td, "cache")
    );
    const auto modes = al_list(nullptr, true, true, nullptr);
    const auto misses = al_list(int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
    const auto problem = al_or(
      xal_st_verify_ir_modes(argv, modes, misses),
      [&]() -> AlVal {
        return xal_st_verify_ir_modes(
          al_append(argv, al_list("--target", "aarch64-linux")),
          modes,
          misses
        );
      }
    );
    (void)(xal_rm_temp_dir(td));
    return problem;
  }
}

/// Run reader parity, XAO1 escaping, cache/alias security, AArch64, and end-to-end ELF64 linker self-tests.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_run_self_test_all(std::string comp) {
  const auto rerr = al_or(
    xal_st_reader_parity(),
    [&]() -> AlVal {
      return al_or(
        xal_st_name_escape(),
        [&]() -> AlVal {
          return al_or(
            xal_st_cache_checks(),
            [&]() -> AlVal {
              return al_or(
                xal_st_a64_tests(),
                [&]() -> AlVal {
                  return al_or(
                    xal_st_dbg_parity(),
                    [&]() -> AlVal {
                      return al_or(
                        xal_st_cgroup_workers(),
                        [&]() -> AlVal {
                          return al_or(xal_st_comp_err_order(), [&]() -> AlVal { return xal_st_cli_hardening(); });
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
  );
  if (al_is_null(xal_rc_corpus_path())) {
    (void)(al_print("[SKIP] reader-corpus: tests/reader_corpus.aln not found (run from the repo root)"));
  }
  (void)(al_print(al_cat((al_is_null(rerr) ? "[PASS] " : "[FAIL] "), "linker reader parity (|...| strings comments vs compiler reader) + XAO1 name escaping + cache identity/reaping + AArch64 XAO7/BTBL/relocs/veneers", al_if(al_is_null(rerr), [&]() { return ""; }, [&]() { return al_cat(": ", rerr); }))));
  const auto ierr = [&]() -> AlVal {
    if (al_truthy(rerr)) {
      return rerr;
    } else if ((!(al_equal(comp, ""))) && al_is_null(xal_stat_quiet(comp))) {
      return al_cat("Compiler not found: ", comp);
    } else if ((!(al_equal(comp, ""))) || al_truthy(xal_stat_quiet("build/alien-compiler"))) {
      const auto c = al_if(al_equal(comp, ""), [&]() { return "build/alien-compiler"; }, [&]() { return comp; });
      const auto err = al_or(
        xal_st_verify_ir(c),
        [&]() -> AlVal {
          return al_or(xal_st_xif_resolution(c), [&]() -> AlVal { return xal_st_xif_t9c_cross_unit(c); });
        }
      );
      if (al_truthy(err)) {
        return err;
      } else {
        [[maybe_unused]] const auto _p_2 = al_print("[PASS] Verified XAO cache isolation (both targets); XIF field resolution, aliases, names, cross-unit values and traits (x86-64 AIR)");
        const auto qemu = xal_st_find_qemu();
        const auto aerr = xal_st_xif_adt_bases(c, qemu);
        if (al_truthy(aerr)) {
          return aerr;
        } else {
          [[maybe_unused]] const auto _p2 = [&]() -> AlVal {
            if (al_equal(qemu, "")) {
              (void)(al_print("[PASS] XIF whole-program ADT tag bases across colliding, mutual and chained units (x86-64 AIR run, aarch64-linux built)"));
              return al_print("[SKIP] XIF whole-program ADT tag bases (aarch64-linux run): qemu-aarch64 not found");
            } else {
              return al_print("[PASS] XIF whole-program ADT tag bases across colliding, mutual and chained units (x86-64 AIR + aarch64-linux)");
            }
          }();
          const auto r16err = al_or(
            xal_st_r16_xao_checks(c, qemu),
            [&]() -> AlVal {
              return al_or(xal_st_xif_t14_cross_unit(c, qemu), [&]() -> AlVal { return xal_st_t18c_xif(c); });
            }
          );
          if (al_truthy(r16err)) {
            return r16err;
          } else if (al_equal(qemu, "")) {
            (void)(al_print("[PASS] XIF/XAO cross-unit imports, module privacy, concrete effect HOFs, Wave-T14 cross-unit constrained generics and malformed input checks (x86-64 AIR run, aarch64-linux built)"));
            (void)(al_print("[SKIP] XIF/XAO cross-unit imports/privacy/effects/T14 templates (aarch64-linux run): qemu-aarch64 not found"));
            return nullptr;
          } else {
            (void)(al_print("[PASS] XIF/XAO cross-unit imports, module privacy, concrete effect HOFs, Wave-T14 cross-unit constrained generics and malformed input checks (x86-64 AIR + aarch64-linux)"));
            return nullptr;
          }
        }
      }
    } else {
      (void)(al_print("[SKIP] XIF integration: build/alien-compiler not found; pass --compiler"));
      return nullptr;
    }
  }();
  if (al_truthy(ierr)) {
    return std::make_tuple(nullptr, ierr);
  } else {
    return xal_run_self_test();
  }
}

