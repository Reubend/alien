// [Alien pure view (cpp) | 93 fns, 0 structs | 0 effectful]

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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
template <typename X, typename C> inline bool al_member(const X& x, const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    for (const auto& e : xs) { if (al_equal(x, e)) return true; }
    return false;
  } else { (void)x; (void)xs; return false; }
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

[[nodiscard]] AlVal xa_be_leaf_rw_r3_match_load(auto ref, auto jn, auto ln, auto on, auto cn, auto sym, auto call);
[[nodiscard]] AlVal xa_be_leaf_rw_ffok_x(auto ref, auto oi, auto signed_p);
[[nodiscard]] AlVal xa_be_leaf_rw_fits_i64_w(auto ref, auto fi, auto fx);
[[nodiscard]] AlVal xa_be_leaf_rw_zkey_f(auto cfg, auto an, auto lbn, auto nm, auto fuel);
[[nodiscard]] AlVal xa_be_leaf_rw_sum_guard_p(auto ref, auto an, auto lbn, auto wp, auto wo, auto k);
[[nodiscard]] AlVal xa_be_leaf_rw_sum_guard_ns(auto ref, auto an, auto lbn, auto wp, auto wo, auto k, auto ns);
[[nodiscard]] AlVal xa_be_leaf_rw_sum_guard_is(auto ref, auto an, auto lbn, auto wp, auto wo, auto k, auto is);
[[nodiscard]] AlVal xa_be_leaf_rw_r3_closure_t(auto ref, auto pset, auto r, auto ss, auto gs, auto ws, auto ts);
[[nodiscard]] AlVal xa_be_leaf_rw_rp_all(auto m, auto ns, auto v);
[[nodiscard]] AlVal xa_be_leaf_rw_fold_guards(auto ref, auto gs);
[[nodiscard]] AlVal xa_be_leaf_rw_r3_apply(auto ref, auto jn, auto m, auto r, auto w);
[[nodiscard]] AlVal xa_be_leaf_rw_r3_chain(auto ref, auto fits, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r3w_i64(auto ref, auto an, auto jn, auto sbn, auto cn);
[[nodiscard]] AlVal xa_be_leaf_rw_r3w_u64be(auto ref, auto an, auto jn, auto sbn, auto ca, auto cb0);
[[nodiscard]] AlVal xa_be_leaf_rw_r3w_tag_br(auto ref, auto ffo, auto vn);
[[nodiscard]] AlVal xa_be_leaf_rw_r7b_grow_ns(auto ref, auto ns, auto cm);
[[nodiscard]] AlVal xa_be_leaf_rw_r7b_grow_is(auto ref, auto is, auto cm);
[[nodiscard]] AlVal xa_be_leaf_rw_r7b_grow_ps(auto ref, auto ps, auto j, auto rs, auto cm);
[[nodiscard]] AlVal xa_be_leaf_rw_r7b_args_ok_p(auto ref, auto cm, auto rs, auto j);
[[nodiscard]] AlVal xa_be_leaf_rw_r7b_keep(auto ref, auto cm, auto ks, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r7b_prod_ok_p(auto ref, auto cm, auto v);
[[nodiscard]] AlVal xa_be_leaf_rw_r7b_uses_ok_p(auto ref, auto cm, auto v, auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_r7b_words_v(auto v, auto ss, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r7b_eops(auto ref, auto cm, auto os, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r7b_eargs(auto ref, auto cm, auto as, auto ps, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_ty(auto ref, auto n);
[[nodiscard]] AlVal xa_be_leaf_rw_r6_fx(auto n, auto av, auto cret);
[[nodiscard]] AlVal xa_be_leaf_rw_r6_raw(auto rp, auto av, auto cret);
[[nodiscard]] AlVal xa_be_leaf_rw_mk(auto d, auto ty, auto op, auto args);
[[nodiscard]] AlVal xa_be_leaf_rw_r6_apply(auto ref, auto bn, auto b, auto v, auto plan);
[[nodiscard]] AlVal xa_be_leaf_rw_r6_chk(auto ref, auto bn, auto b, auto v, auto plan);
[[nodiscard]] AlVal xa_be_leaf_rw_conv_add(auto ref, auto bn);
[[nodiscard]] AlVal xa_be_leaf_rw_ret_blks_acc(auto ref, auto ns, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_all_conv_p(auto ref, auto rb, auto conv, auto ty);
[[nodiscard]] AlVal xa_be_leaf_rw_attrs_rm_acc(auto as, auto ks, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_w2_ns(auto ref, auto an, auto dbn, auto dv, auto ns);
[[nodiscard]] AlVal xa_be_leaf_rw_w2_at(auto ref, auto an, auto dbn, auto dv, auto tn);
[[nodiscard]] AlVal xa_be_leaf_rw_w2i_ns(auto ref, auto an, auto cfg, auto ns, auto wm);
[[nodiscard]] AlVal xa_be_leaf_rw_w2i_hit(auto an, auto idom, auto dbi, auto es, auto need_z);
[[nodiscard]] AlVal xa_be_leaf_rw_w2i_collect(auto an, auto idom, auto dbi, auto es, auto need_z, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_alias_src(auto ref, auto nm, auto fuel);
[[nodiscard]] AlVal xa_be_leaf_rw_single_src(auto rs, auto j, auto acc);

/// Analysis AV of operand o at the block defining-or-using name bn (via the current ref analysis an).
[[nodiscard]] AlVal xa_be_leaf_rw_av(auto an, auto bn, auto o) {
  const auto bi = xa_be_leaf_iv_bidx(an, bn);
  if (al_is_null(bi)) {
    return xa_be_leaf_iv_top();
  } else {
    return xa_be_leaf_iv_at(an, bi, o);
  }
}

/// Cold reread instruction of an R3 cold block `cb`: either `((call.rt ...))` or `((= c (h.const (i k))) (call.rt ... c))`
/// where the cold-sunk pure fixnum offset constant `c` is used solely as the call's offset operand.
[[nodiscard]] AlVal xa_be_leaf_rw_r3_cold_call(auto ref, auto cb) {
  const auto ci = al_if((al_truthy(cb) && al_truthy(xa_be_leaf_rw_cold_p(cb))), [&]() { return xa_be_leaf_rb_insts(cb); }, [&]() { return nullptr; });
  if (al_is_pair(ci) &&
    al_is_null(al_tail(ci)) &&
    (xa_list_len(xa_air_inst_args(al_head(ci))) == int64_t{3})) {
    return al_head(ci);
  } else if (al_is_pair(ci) && al_is_pair(al_tail(ci)) && al_is_null(al_tail(al_tail(ci)))) {
    const auto c0 = al_head(ci);
    const auto call = al_nth(int64_t{1}, ci);
    const auto ds = xa_air_inst_dsts(c0);
    const auto cn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto a0 = al_if(al_equal(xa_be_leaf_rw_op(c0), "h.const"), [&]() { return xa_be_leaf_rw_arg(c0, int64_t{0}); }, [&]() { return nullptr; });
    if (al_truthy(cn) &&
      (xa_list_len(xa_air_inst_args(c0)) == int64_t{1}) &&
      al_is_pair(a0) &&
      al_eq(al_head(a0), al_sym("imm-i")) &&
      al_is_int(al_nth(int64_t{1}, a0)) &&
      al_truthy(xa_be_leaf_iv_fix_p(al_nth(int64_t{1}, a0))) &&
      (xa_list_len(xa_air_inst_args(call)) == int64_t{3}) &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(call, int64_t{2}), cn)) &&
      (xa_be_leaf_rw_nuses(ref, cn) == int64_t{1})) {
      return call;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Match the R3 transaction at join block jn: `(L O C sym w ld lb fits-names pv offv)` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r3_match(auto ref, auto jn) {
  const auto jb = xa_be_leaf_rw_blk(ref, jn);
  const auto rs = al_if(al_truthy(jb), [&]() { return xa_be_leaf_rw_refs_to(ref, jn); }, [&]() { return nullptr; });
  const auto two = al_and(
    jb,
    [&]() -> AlVal {
      return ((xa_list_len(xa_be_leaf_rb_params(jb)) == int64_t{1}) && (xa_list_len(rs) == int64_t{2}));
    }
  );
  const auto c1 = al_if(al_truthy(two), [&]() { return xa_be_leaf_rw_blk(ref, al_nth(int64_t{0}, al_head(rs))); }, [&]() { return nullptr; });
  const auto cold_first = al_and(c1, [&]() -> AlVal { return xa_be_leaf_rw_cold_p(c1); });
  const auto cn = al_if(al_truthy(two), [&]() { return al_nth(int64_t{0}, al_if(al_truthy(cold_first), [&]() { return al_head(rs); }, [&]() { return al_nth(int64_t{1}, rs); })); }, [&]() { return nullptr; });
  const auto on = al_if(al_truthy(two), [&]() { return al_nth(int64_t{0}, al_if(al_truthy(cold_first), [&]() { return al_nth(int64_t{1}, rs); }, [&]() { return al_head(rs); })); }, [&]() { return nullptr; });
  const auto cb = al_if(al_truthy(cn), [&]() { return xa_be_leaf_rw_blk(ref, cn); }, [&]() { return nullptr; });
  const auto call = xa_be_leaf_rw_r3_cold_call(ref, cb);
  const auto sym = al_if(al_truthy(call), [&]() { return xa_be_leaf_rw_rt_sym(call); }, [&]() { return ""; });
  const auto crs = al_if(al_truthy(cn), [&]() { return xa_be_leaf_rw_refs_to(ref, cn); }, [&]() { return nullptr; });
  const auto ln = [&]() -> AlVal {
    if (al_is_pair(crs) &&
      al_is_null(al_tail(crs)) &&
      (al_nth(int64_t{1}, al_head(crs)) == int64_t{2})) {
      return al_nth(int64_t{0}, al_head(crs));
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(ln) &&
    al_truthy(call) &&
    (al_equal(sym, "rt_ffi_read_i64") || al_equal(sym, "rt_ffi_read_u64_be")) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, on, ln, int64_t{1})) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, cn, ln, int64_t{2})) &&
    al_equal(xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(cb), xa_be_leaf_rw_d0(call)), jn)) {
    return xa_be_leaf_rw_r3_match_load(ref, jn, ln, on, cn, sym, call);
  } else {
    return nullptr;
  }
}

/// Match the load block ln, the exact pure `ffok_` arm on, the fits test and the load/address/endian flow.
[[nodiscard]] AlVal xa_be_leaf_rw_r3_match_load(auto ref, auto jn, auto ln, auto on, auto cn, auto sym, auto call) {
  const auto signed_p = al_equal(sym, "rt_ffi_read_i64");
  const auto lb = xa_be_leaf_rw_blk(ref, ln);
  const auto lta = xa_air_term_args(xa_be_leaf_rb_term(lb));
  const auto fits = al_if(al_equal(xa_be_leaf_rw_top(lb), "br"), [&]() { return xa_be_leaf_rw_vname(al_head(lta)); }, [&]() { return nullptr; });
  const auto fi = al_if(al_truthy(fits), [&]() { return xa_be_leaf_rw_dinst(ref, fits); }, [&]() { return nullptr; });
  const auto ob = xa_be_leaf_rw_blk(ref, on);
  const auto oi = xa_be_leaf_rb_insts(ob);
  const auto x = xa_be_leaf_rw_ffok_x(ref, oi, signed_p);
  const auto w = [&]() -> AlVal {
    if (al_is_null(fi)) {
      return nullptr;
    } else if (al_truthy(signed_p)) {
      return xa_be_leaf_rw_fits_i64_w(ref, fi, al_head(oi));
    } else if (al_equal(xa_be_leaf_rw_op(fi), "l.ult") &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(fi, int64_t{1}), int64_t{1152921504606846976LL}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(fi, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  const auto ld = [&]() -> AlVal {
    if (al_is_null(w)) {
      return nullptr;
    } else if (al_truthy(signed_p)) {
      return w;
    } else {
      const auto bs = xa_be_leaf_rw_dop(ref, w, "l.bswap");
      if (al_truthy(bs)) {
        return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(bs, int64_t{0}));
      } else {
        return nullptr;
      }
    }
  }();
  const auto u64_arm_ok = al_or(
    signed_p,
    [&]() -> AlVal {
      return al_and(
        x,
        [&]() -> AlVal {
          return xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_head(oi), int64_t{0}), w);
        }
      );
    }
  );
  if (al_truthy(x) &&
    al_truthy(w) &&
    al_truthy(ld) &&
    al_truthy(u64_arm_ok) &&
    al_truthy(xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(ob), x)) &&
    al_equal(xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(ob), x), jn) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, lta))) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, lta)))) {
    return al_list(
      ln,
      on,
      cn,
      sym,
      w,
      ld,
      fits,
      xa_be_leaf_rw_arg(call, int64_t{1}),
      xa_be_leaf_rw_arg(call, int64_t{2})
    );
  } else {
    return nullptr;
  }
}

/// The `ffok_` arm body is EXACTLY `(= x (l.fix.word h))` (i64) or `(= h' (l.shl w 3)) (= x (l.fix.word h'))` (u64-be);
/// returns x or nil (the `tag0` attribute is never trusted).
[[nodiscard]] AlVal xa_be_leaf_rw_ffok_x([[maybe_unused]] auto ref, auto oi, auto signed_p) {
  if (al_truthy(signed_p) &&
    al_is_pair(oi) &&
    al_is_null(al_tail(oi)) &&
    al_equal(xa_be_leaf_rw_op(al_head(oi)), "l.fix.word")) {
    return xa_be_leaf_rw_d0(al_head(oi));
  } else if ((!al_truthy(signed_p)) &&
    al_is_pair(oi) &&
    al_is_pair(al_tail(oi)) &&
    al_is_null(al_tail(al_tail(oi))) &&
    al_equal(xa_be_leaf_rw_op(al_head(oi)), "l.shl") &&
    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_head(oi), int64_t{1}), int64_t{3})) &&
    al_equal(xa_be_leaf_rw_op(al_nth(int64_t{1}, oi)), "l.fix.word") &&
    al_truthy(xa_be_leaf_rw_var_p(
      xa_be_leaf_rw_arg(al_nth(int64_t{1}, oi), int64_t{0}),
      xa_be_leaf_rw_d0(al_head(oi))
    ))) {
    return xa_be_leaf_rw_d0(al_nth(int64_t{1}, oi));
  } else {
    return nullptr;
  }
}

/// `rt_ffi_read_i64` fits test `(l.eq (l.sar h 3) w)` with `h = (l.shl w 3)` that the `ffok_` fix.word boxes; returns w.
[[nodiscard]] AlVal xa_be_leaf_rw_fits_i64_w(auto ref, auto fi, auto fx) {
  const auto s = al_if(al_equal(xa_be_leaf_rw_op(fi), "l.eq"), [&]() { return xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(fi, int64_t{0})), "l.sar"); }, [&]() { return nullptr; });
  const auto h = [&]() -> AlVal {
    if (al_truthy(s) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(s, int64_t{1}), int64_t{3}))) {
      return xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(s, int64_t{0})), "l.shl");
    } else {
      return nullptr;
    }
  }();
  const auto w = [&]() -> AlVal {
    if (al_truthy(h) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(h, int64_t{1}), int64_t{3}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(h, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(w) &&
    al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(fi, int64_t{1}), w)) &&
    al_truthy(xa_be_leaf_rw_var_p(
      xa_be_leaf_rw_arg(fx, int64_t{0}),
      xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(s, int64_t{0}))
    ))) {
    return w;
  } else {
    return nullptr;
  }
}

/// Address flow of load ld: `(base-word offset-word-or-nil disp-n)` for `(l.load i64 ptr d)` / `(l.loadx i64 ptr off 1 0)`
/// with `ptr = (l.i64.to.ptr (l.shr wp 3))` carrying `("cap" "ffi")`, or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_load_addr(auto ref, auto ld) {
  const auto li = xa_be_leaf_rw_dinst(ref, ld);
  const auto op = al_if(al_truthy(li), [&]() { return xa_be_leaf_rw_op(li); }, [&]() { return ""; });
  const auto pi = [&]() -> AlVal {
    if (al_truthy(li) &&
      al_truthy(xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(li, int64_t{0}), "i64")) &&
      al_equal(xa_be_leaf_rw_dty(li), "i64")) {
      return xa_be_leaf_rw_dop(
        ref,
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(li, int64_t{1})),
        "l.i64.to.ptr"
      );
    } else {
      return nullptr;
    }
  }();
  const auto cap = al_if(al_truthy(pi), [&]() { return xa_air_v_get_attr(xa_air_inst_attrs(pi), "cap"); }, [&]() { return nullptr; });
  const auto bi = al_if((al_truthy(pi) && al_truthy(cap) && al_equal(al_str(al_tail(cap)), "ffi")), [&]() { return xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(pi, int64_t{0})), "l.shr"); }, [&]() { return nullptr; });
  const auto wp = [&]() -> AlVal {
    if (al_truthy(bi) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(bi, int64_t{1}), int64_t{3}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(bi, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(wp)) {
    return nullptr;
  } else if (al_equal(op, "l.load") &&
    (xa_list_len(xa_air_inst_args(li)) == int64_t{3}) &&
    al_is_pair(xa_be_leaf_rw_arg(li, int64_t{2})) &&
    al_eq(al_head(xa_be_leaf_rw_arg(li, int64_t{2})), al_sym("imm-i"))) {
    return al_list(wp, nullptr, al_nth(int64_t{1}, xa_be_leaf_rw_arg(li, int64_t{2})));
  } else if (al_equal(op, "l.loadx") &&
    (xa_list_len(xa_air_inst_args(li)) == int64_t{5}) &&
    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(li, int64_t{3}), int64_t{1})) &&
    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(li, int64_t{4}), int64_t{0}))) {
    const auto oi = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(li, int64_t{2})), "l.sar");
    if (al_truthy(oi) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(oi, int64_t{1}), int64_t{3}))) {
      return al_list(wp, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, int64_t{0})), nullptr);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Proven-Z congruence key for R3/R3w address matching: unwraps `(l.fix.word w)` strictly when `Z(w)` holds at `lbn`.
[[nodiscard]] AlVal xa_be_leaf_rw_zkey(auto cfg, auto an, auto lbn, auto nm) {
  return xa_be_leaf_rw_zkey_f(cfg, an, lbn, nm, int64_t{16});
}

[[nodiscard]] AlVal xa_be_leaf_rw_zkey_f(auto cfg, auto an, auto lbn, auto nm, auto fuel) {
  const auto k = xa_be_leaf_iv_ckey(cfg, nm);
  const auto ins = al_if((fuel > int64_t{0}), [&]() { return xa_be_leaf_iv_def(cfg, k); }, [&]() { return nullptr; });
  const auto w = al_if((al_truthy(ins) && al_equal(al_str(xa_air_inst_op(ins)), "l.fix.word")), [&]() { return xa_be_leaf_iv_a0var(ins); }, [&]() { return nullptr; });
  if (al_truthy(w) &&
    al_truthy(xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, lbn, al_list(al_sym("var"), w))))) {
    return xa_be_leaf_rw_zkey_f(cfg, an, lbn, w, al_fx_sub(fuel, int64_t{1}));
  } else {
    return k;
  }
}

/// Nontrapping address proof (N1)-(N3) at block lbn for address tuple `(wp wo disp)` against cold call `(pv ov)`:
/// tag-0 base and offset words, base `lo >= 8`, and exact sum in `[8, 2^63 - 8]` or a dominating positive `l.add`.
[[nodiscard]] AlVal xa_be_leaf_rw_addr_safe_p(auto ref, auto an, auto lbn, auto ad, auto pv, auto ov) {
  const auto cfg = al_get(an, "cfg");
  const auto pvn = xa_be_leaf_rw_vname(pv);
  const auto ovn = xa_be_leaf_rw_vname(ov);
  const auto oc = al_if(al_truthy(ovn), [&]() { return xa_be_leaf_rw_dop(ref, ovn, "h.const"); }, [&]() { return nullptr; });
  const auto cn = [&]() -> AlVal {
    if (al_truthy(oc) &&
      al_is_pair(xa_be_leaf_rw_arg(oc, int64_t{0})) &&
      al_eq(al_head(xa_be_leaf_rw_arg(oc, int64_t{0})), al_sym("imm-i"))) {
      return al_nth(int64_t{1}, xa_be_leaf_rw_arg(oc, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  const auto addr_ok = al_and(
    ad,
    [&]() -> AlVal {
      return al_and(
        pvn,
        [&]() -> AlVal {
          return al_and(
            ovn,
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_be_leaf_rw_zkey(cfg, an, lbn, al_nth(int64_t{0}, ad)), xa_be_leaf_rw_zkey(cfg, an, lbn, pvn)),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    if (al_is_null(al_nth(int64_t{1}, ad))) {
                      return al_and(
                        cn,
                        [&]() -> AlVal {
                          return al_and(xa_be_leaf_iv_fix_p(cn), [&]() -> AlVal { return (cn == al_nth(int64_t{2}, ad)); });
                        }
                      );
                    } else {
                      return al_equal(xa_be_leaf_rw_zkey(cfg, an, lbn, al_nth(int64_t{1}, ad)), xa_be_leaf_rw_zkey(cfg, an, lbn, ovn));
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
  const auto awp = al_if(al_truthy(addr_ok), [&]() { return xa_be_leaf_rw_av(an, lbn, al_list(al_sym("var"), al_nth(int64_t{0}, ad))); }, [&]() { return nullptr; });
  const auto awo = [&]() -> AlVal {
    if (!al_truthy(addr_ok)) {
      return nullptr;
    } else if (al_is_null(al_nth(int64_t{1}, ad))) {
      return xa_be_leaf_iv_const((int64_t{8} * cn));
    } else {
      return xa_be_leaf_rw_av(an, lbn, al_list(al_sym("var"), al_nth(int64_t{1}, ad)));
    }
  }();
  return al_and(
    addr_ok,
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_iv_z(awp),
        [&]() -> AlVal {
          return al_and(
            xa_be_leaf_iv_z(awo),
            [&]() -> AlVal {
              return al_and(
                (xa_be_leaf_iv_lo(awp) >= int64_t{8}),
                [&]() -> AlVal {
                  return al_or(
                    (((xa_be_leaf_iv_lo(awp) + xa_be_leaf_iv_lo(awo)) >= int64_t{8}) &&
                      ((xa_be_leaf_iv_hi(awp) + xa_be_leaf_iv_hi(awo)) <= (xa_be_leaf_iv_p63() - int64_t{8}))),
                    [&]() -> AlVal {
                      return xa_be_leaf_rw_sum_guard_p(
                        ref,
                        an,
                        lbn,
                        al_nth(int64_t{0}, ad),
                        al_nth(int64_t{1}, ad),
                        al_if(al_is_null(al_nth(int64_t{1}, ad)), [&]() { return (int64_t{8} * cn); }, [&]() { return nullptr; })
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

/// Nontrapping-read proof (N1)-(N3) at the load block (N0 is Invariant I1).
[[nodiscard]] AlVal xa_be_leaf_rw_r3_safe_p(auto ref, auto an, auto m) {
  const auto ld = al_nth(int64_t{5}, m);
  const auto lbn = al_head(xa_be_leaf_rw_def(ref, ld));
  return xa_be_leaf_rw_addr_safe_p(
    ref,
    an,
    lbn,
    xa_be_leaf_rw_load_addr(ref, ld),
    al_nth(int64_t{7}, m),
    al_nth(int64_t{8}, m)
  );
}

/// True when some `(= s (l.add a b))` with a congruent to the base word and b congruent to the offset word (or the
/// immediate 8n), defined in a block that DOMINATES the load block, has `S(s) lo > 0` at the load block (a surviving
/// dominating `(l.gt sum 0)` true edge). A sum computed in a sibling block carries that block's path refinement (for
/// example `off > 0`), which never holds at a load the sibling does not dominate (Neon R1 CRITICAL-4).
[[nodiscard]] AlVal xa_be_leaf_rw_sum_guard_p(auto ref, auto an, auto lbn, auto wp, auto wo, auto k) {
  return xa_be_leaf_rw_sum_guard_ns(ref, an, lbn, wp, wo, k, al_get(ref, "order"));
}

[[nodiscard]] AlVal xa_be_leaf_rw_sum_guard_ns(auto ref, auto an, auto lbn, auto wp, auto wo, auto k, auto ns) {
  if (al_is_null(ns)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
      const auto bidx = xa_be_leaf_iv_bidx(an, al_head(ns));
      const auto lidx = xa_be_leaf_iv_bidx(an, lbn);
      return al_and(
        bidx,
        [&]() -> AlVal {
          return al_and(lidx, [&]() -> AlVal { return xa_be_leaf_iv_dom_p(al_get(an, "idom"), bidx, lidx); });
        }
      );
    }()) &&
    al_truthy(xa_be_leaf_rw_sum_guard_is(
      ref,
      an,
      lbn,
      wp,
      wo,
      k,
      xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns)))
    ))) {
    return true;
  } else {
    return xa_be_leaf_rw_sum_guard_ns(ref, an, lbn, wp, wo, k, al_tail(ns));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_sum_guard_is(auto ref, auto an, auto lbn, auto wp, auto wo, auto k, auto is) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto i = al_head(is);
    const auto cfg = al_get(an, "cfg");
    const auto a = xa_be_leaf_rw_arg(i, int64_t{0});
    const auto b = xa_be_leaf_rw_arg(i, int64_t{1});
    return al_and(
      al_equal(xa_be_leaf_rw_op(i), "l.add"),
      [&]() -> AlVal {
        return al_and(
          xa_be_leaf_rw_vname(a),
          [&]() -> AlVal {
            return al_and(
              al_equal(xa_be_leaf_rw_zkey(cfg, an, lbn, xa_be_leaf_rw_vname(a)), xa_be_leaf_rw_zkey(cfg, an, lbn, wp)),
              [&]() -> AlVal {
                return al_and(
                  [&]() -> AlVal {
                    if (al_is_null(wo)) {
                      return xa_be_leaf_rw_imm_p(b, k);
                    } else {
                      return al_and(
                        xa_be_leaf_rw_vname(b),
                        [&]() -> AlVal {
                          return al_equal(xa_be_leaf_rw_zkey(cfg, an, lbn, xa_be_leaf_rw_vname(b)), xa_be_leaf_rw_zkey(cfg, an, lbn, wo));
                        }
                      );
                    }
                  }(),
                  [&]() -> AlVal {
                    return (xa_be_leaf_iv_lo(xa_be_leaf_rw_av(an, lbn, al_list(al_sym("var"), xa_be_leaf_rw_d0(i)))) > int64_t{0});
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
    return xa_be_leaf_rw_sum_guard_is(ref, an, lbn, wp, wo, k, al_tail(is));
  }
}

/// Classify the reads of the join parameter r: `ret`, edge arguments into pass-through parameters, the exact
/// `-> int` return-guard exemption, an R4 diamond head, or the cold `rt_w1d_val_to_low_u64` arm of an R4 diamond (each
/// head is then re-matched exactly by the collapse, and the empty-closure check rejects any arm left uncollapsed).
/// Returns `(guards words tags)` (the R4 heads' tags, swept with their compares after the collapse) or 'fail.
[[nodiscard]] AlVal xa_be_leaf_rw_r3_closure(auto ref, auto pset, auto r, auto ss, auto gs, auto ws) {
  return xa_be_leaf_rw_r3_closure_t(ref, pset, r, ss, gs, ws, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_r3_closure_t(auto ref, auto pset, auto r, auto ss, auto gs, auto ws, auto ts) {
  if (al_is_null(ss)) {
    return al_list(gs, ws, ts);
  } else {
    const auto s = al_head(ss);
    const auto i = al_nth(int64_t{2}, s);
    if (al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, r, pset))) {
      return xa_be_leaf_rw_r3_closure_t(ref, pset, r, al_tail(ss), gs, ws, ts);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("term")) && al_equal(al_str(xa_air_term_op(i)), "ret")) {
      return xa_be_leaf_rw_r3_closure_t(ref, pset, r, al_tail(ss), gs, ws, ts);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("inst")) &&
      al_equal(xa_be_leaf_rw_op(i), "call.rt") &&
      al_equal(xa_be_leaf_rw_rt_sym(i), "rt_w1d_val_to_low_u64")) {
      return xa_be_leaf_rw_r3_closure_t(ref, pset, r, al_tail(ss), gs, ws, ts);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("inst")) &&
      al_equal(xa_be_leaf_rw_op(i), "l.val.bits")) {
      const auto w = xa_be_leaf_rw_d0(i);
      const auto g = xa_be_leaf_rw_int_guard(ref, w);
      const auto wt = xa_be_leaf_rw_u64_w(ref, w, xa_be_leaf_rw_sites(ref, w), nullptr);
      if (al_is_null(g) && al_eq(wt, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_rw_r3_closure_t(
          ref,
          pset,
          r,
          al_tail(ss),
          al_if(al_truthy(g), [&]() { return al_cons(g, gs); }, [&]() { return gs; }),
          al_cons(w, ws),
          al_if(al_eq(wt, al_sym("fail")), [&]() { return ts; }, [&]() { return xa_append_fast(wt, ts); })
        );
      }
    } else {
      return al_sym("fail");
    }
  }
}

/// (R3) Wide-read collapse at join jn: replace the join parameter by the raw loaded word (sort `i64-raw`, return
/// provenance signed for `rt_ffi_read_i64`, unsigned for `rt_ffi_read_u64_be`), delete the pure `ffok_` arm and the
/// cold reread (unobservable under the stable-storage precondition and the nontrapping-read proof), and consume every
/// use of the parameter in the same transaction.
[[nodiscard]] AlVal xa_be_leaf_rw_r3(auto ref, auto jn) {
  const auto m = xa_be_leaf_rw_r3_match(ref, jn);
  if (al_is_null(m)) {
    return al_sym("fail");
  } else {
    const auto ra = xa_be_leaf_rw_an(ref);
    const auto ref1 = al_head(ra);
    const auto an = al_tail(ra);
    const auto r = al_if(al_eq(an, al_sym("fail")), [&]() { return nullptr; }, [&]() { return al_head(al_head(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref1, jn)))); });
    const auto pset = al_if(al_truthy(r), [&]() { return xa_be_leaf_rw_pass_closure(ref1, al_list(r)); }, [&]() { return nullptr; });
    const auto cl = al_if((al_truthy(r) && al_truthy(xa_be_leaf_rw_r3_safe_p(ref1, an, m))), [&]() { return xa_be_leaf_rw_r3_closure(ref1, pset, r, xa_be_leaf_rw_sites(ref1, r), nullptr, nullptr); }, [&]() { return al_sym("fail"); });
    if (al_eq(cl, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      const auto w = al_nth(int64_t{4}, m);
      const auto r1 = xa_be_leaf_rw_fold_guards(ref1, al_nth(int64_t{0}, cl));
      const auto r2 = xa_be_leaf_rw_collapse_q(
        r1,
        r,
        xa_be_leaf_rw_diamond_heads(r1, r, al_get(r1, "order"), nullptr, nullptr)
      );
      const auto sw = xa_append_fast(
        xa_be_leaf_rw_tag_eqs(ref1, al_nth(int64_t{2}, cl), nullptr),
        xa_append_fast(al_nth(int64_t{2}, cl), al_nth(int64_t{1}, cl))
      );
      const auto r3 = al_if(al_eq(r2, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return xa_be_leaf_rw_sweep(xa_be_leaf_rw_r3_apply(r2, jn, m, r, w), sw); });
      if (al_eq(r3, al_sym("fail")) ||
        (!(al_truthy(xa_be_leaf_rw_closure_empty_p(r3, al_cons(w, xa_be_leaf_rw_list_rm(pset, r))))))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_rw_dirty(
          xa_be_leaf_rw_log(
            al_put(xa_be_leaf_rw_retype_all(r3, xa_be_leaf_rw_list_rm(pset, r), "i64"), "rp", xa_be_leaf_rw_rp_all(
              al_get(r3, "rp"),
              al_cons(w, xa_be_leaf_rw_list_rm(pset, r)),
              (al_equal(al_nth(int64_t{3}, m), "rt_ffi_read_i64") ? al_sym("signed") : al_sym("unsigned"))
            )),
            al_list(al_sym("r3"), jn, al_nth(int64_t{3}, m))
          )
        );
      }
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_rp_all(auto m, auto ns, auto v) {
  if (al_is_null(ns)) {
    return m;
  } else {
    return xa_be_leaf_rw_rp_all(al_put(m, al_head(ns), v), al_tail(ns), v);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_fold_guards(auto ref, auto gs) {
  if (al_is_null(gs)) {
    return ref;
  } else {
    return xa_be_leaf_rw_fold_guards(xa_be_leaf_rw_guard_fold_keep(ref, al_head(gs)), al_tail(gs));
  }
}

/// Apply the matched R3 footprint: L jumps to J, O and C are deleted, J's parameter becomes the word w, and the dead
/// fits chain and the parameter's dead words are swept.
[[nodiscard]] AlVal xa_be_leaf_rw_r3_apply(auto ref, auto jn, auto m, auto r, auto w) {
  const auto jb = xa_be_leaf_rw_blk(ref, jn);
  const auto r1 = xa_be_leaf_rw_put_blk(
    ref,
    xa_be_leaf_rb_mk(
      jn,
      nullptr,
      xa_be_leaf_rb_insts(jb),
      xa_be_leaf_rb_term(jb),
      xa_be_leaf_rb_attrs(jb)
    )
  );
  const auto r2 = xa_be_leaf_rw_set_term(
    r1,
    al_nth(int64_t{0}, m),
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), jn, nullptr)),
      nullptr,
      nullptr
    )
  );
  const auto r3 = xa_be_leaf_rw_rm_blks(r2, al_list(al_nth(int64_t{1}, m), al_nth(int64_t{2}, m)));
  const auto r4 = xa_be_leaf_rw_subst(r3, r, al_list(al_sym("var"), w));
  return xa_be_leaf_rw_sweep(r4, xa_be_leaf_rw_r3_chain(r4, al_nth(int64_t{6}, m), nullptr));
}

/// The fits compare and its pure operand chain (sar/shl of w), collected by name.
[[nodiscard]] AlVal xa_be_leaf_rw_r3_chain(auto ref, auto fits, auto acc) {
  const auto i = al_if(al_truthy(fits), [&]() { return xa_be_leaf_rw_dinst(ref, fits); }, [&]() { return nullptr; });
  if (al_is_null(i) ||
    (!al_truthy(xa_be_leaf_rw_pure_p(i))) ||
    al_truthy(al_member(fits, acc)) ||
    (xa_list_len(acc) > int64_t{4})) {
    return acc;
  } else {
    return xa_be_leaf_rw_r3_chain(
      ref,
      xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, int64_t{0})),
      al_cons(fits, acc)
    );
  }
}

/// Cold write call of an R3w cold block `cb`: either `((call.rt ...))` (4 args) or `((= c (h.const (i k))) (call.rt ... c ...))`
/// where the cold-sunk pure fixnum offset constant c is used solely as arg 2 (offv).
[[nodiscard]] AlVal xa_be_leaf_rw_r3w_cold_call(auto ref, auto cb) {
  const auto ci = al_if((al_truthy(cb) && al_truthy(xa_be_leaf_rw_cold_p(cb))), [&]() { return xa_be_leaf_rb_insts(cb); }, [&]() { return nullptr; });
  if (al_is_pair(ci) &&
    al_is_null(al_tail(ci)) &&
    (xa_list_len(xa_air_inst_args(al_head(ci))) == int64_t{4})) {
    return al_head(ci);
  } else if (al_is_pair(ci) && al_is_pair(al_tail(ci)) && al_is_null(al_tail(al_tail(ci)))) {
    const auto c0 = al_head(ci);
    const auto call = al_nth(int64_t{1}, ci);
    const auto ds = xa_air_inst_dsts(c0);
    const auto cn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto a0 = al_if(al_equal(xa_be_leaf_rw_op(c0), "h.const"), [&]() { return xa_be_leaf_rw_arg(c0, int64_t{0}); }, [&]() { return nullptr; });
    if (al_truthy(cn) &&
      (xa_list_len(xa_air_inst_args(c0)) == int64_t{1}) &&
      al_is_pair(a0) &&
      al_eq(al_head(a0), al_sym("imm-i")) &&
      al_is_int(al_nth(int64_t{1}, a0)) &&
      al_truthy(xa_be_leaf_iv_fix_p(al_nth(int64_t{1}, a0))) &&
      (xa_list_len(xa_air_inst_args(call)) == int64_t{4}) &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(call, int64_t{2}), cn)) &&
      (xa_be_leaf_rw_nuses(ref, cn) == int64_t{1})) {
      return call;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when terminator tm is `(jump jn)` (0 args) or `(jump jn x)` (1 arg).
[[nodiscard]] AlVal xa_be_leaf_rw_r3w_jmp_p(auto tm, auto jn) {
  const auto ta = xa_air_term_args(tm);
  return (al_equal(al_str(xa_air_term_op(tm)), "jump") &&
    al_is_pair(ta) &&
    al_equal(al_nth(int64_t{1}, al_head(ta)), jn) &&
    (xa_list_len(al_nth(int64_t{2}, al_head(ta))) <= int64_t{1}));
}

/// Address and value operand of an `i64` `l.store`/`l.storex` instruction: `(wp wo-or-nil disp val-op)` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_store_addr(auto ref, auto st) {
  const auto op = xa_be_leaf_rw_op(st);
  const auto as = xa_air_inst_args(st);
  const auto pi = [&]() -> AlVal {
    if ((al_equal(op, "l.store") || al_equal(op, "l.storex")) &&
      al_truthy(xa_be_leaf_op_ty_p(al_nth(int64_t{0}, as), "i64"))) {
      return xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(al_nth(int64_t{1}, as)), "l.i64.to.ptr");
    } else {
      return nullptr;
    }
  }();
  const auto cap = al_if(al_truthy(pi), [&]() { return xa_air_v_get_attr(xa_air_inst_attrs(pi), "cap"); }, [&]() { return nullptr; });
  const auto bi = al_if((al_truthy(pi) && al_truthy(cap) && al_equal(al_str(al_tail(cap)), "ffi")), [&]() { return xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(pi, int64_t{0})), "l.shr"); }, [&]() { return nullptr; });
  const auto wp = [&]() -> AlVal {
    if (al_truthy(bi) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(bi, int64_t{1}), int64_t{3}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(bi, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(wp)) {
    return nullptr;
  } else if (al_equal(op, "l.store") &&
    (xa_list_len(as) == int64_t{4}) &&
    al_is_pair(al_nth(int64_t{2}, as)) &&
    al_eq(al_head(al_nth(int64_t{2}, as)), al_sym("imm-i"))) {
    return al_list(wp, nullptr, al_nth(int64_t{1}, al_nth(int64_t{2}, as)), al_nth(int64_t{3}, as));
  } else if (al_equal(op, "l.storex") &&
    (xa_list_len(as) == int64_t{6}) &&
    al_truthy(xa_be_leaf_rw_imm_p(al_nth(int64_t{3}, as), int64_t{1})) &&
    al_truthy(xa_be_leaf_rw_imm_p(al_nth(int64_t{4}, as), int64_t{0}))) {
    const auto oi = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(al_nth(int64_t{2}, as)), "l.sar");
    if (al_truthy(oi) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(oi, int64_t{1}), int64_t{3}))) {
      return al_list(
        wp,
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, int64_t{0})),
        nullptr,
        al_nth(int64_t{5}, as)
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Single effect instruction of block sb (must be an `l.store`/`l.storex`, all other instructions pure), else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r3w_only_store(auto is, auto found) {
  if (al_is_null(is)) {
    return found;
  } else if (al_equal(xa_be_leaf_rw_op(al_head(is)), "l.store") ||
    al_equal(xa_be_leaf_rw_op(al_head(is)), "l.storex")) {
    if (al_truthy(found)) {
      return nullptr;
    } else {
      return xa_be_leaf_rw_r3w_only_store(al_tail(is), al_head(is));
    }
  } else if (al_truthy(xa_be_leaf_rw_pure_p(al_head(is)))) {
    return xa_be_leaf_rw_r3w_only_store(al_tail(is), found);
  } else {
    return nullptr;
  }
}

/// Unboxed word `(raw-name . rp)` of a boxed value `val-v` (`rt_w1d_u64_to_val` -> 'unsigned, `rt_w1d_i64_to_val` ->
/// 'signed), verified within the value domain of write builtin sym at block ffo; nil when unprovable.
[[nodiscard]] AlVal xa_be_leaf_rw_r3w_raw(auto ref, auto an, auto ffo, auto sym, auto val_v) {
  const auto vn = xa_be_leaf_rw_vname(val_v);
  const auto vi = al_if(al_truthy(vn), [&]() { return xa_be_leaf_rw_dinst(ref, vn); }, [&]() { return nullptr; });
  const auto rs = al_if(al_truthy(vi), [&]() { return xa_be_leaf_rw_rt_sym(vi); }, [&]() { return ""; });
  const auto rw = al_if((al_truthy(vi) && (xa_list_len(xa_air_inst_args(vi)) == int64_t{2})), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(vi, int64_t{1})); }, [&]() { return nullptr; });
  const auto av = al_if((al_truthy(rw) && al_equal(xa_be_leaf_rw_ty(ref, rw), "i64")), [&]() { return xa_be_leaf_rw_av(an, ffo, al_list(al_sym("var"), rw)); }, [&]() { return nullptr; });
  if (al_is_null(av)) {
    return nullptr;
  } else if (al_equal(sym, "rt_ffi_write_i64") && al_equal(rs, "rt_w1d_i64_to_val")) {
    return al_cons(rw, vn);
  } else if (al_equal(sym, "rt_ffi_write_i64") &&
    al_equal(rs, "rt_w1d_u64_to_val") &&
    (xa_be_leaf_iv_uhi(av) <= xa_be_leaf_iv_smax())) {
    return al_cons(rw, vn);
  } else if (al_equal(sym, "rt_ffi_write_u64_be") && al_equal(rs, "rt_w1d_u64_to_val")) {
    return al_cons(rw, vn);
  } else if (al_equal(sym, "rt_ffi_write_u64_be") &&
    al_equal(rs, "rt_w1d_i64_to_val") &&
    (xa_be_leaf_iv_lo(av) >= int64_t{0})) {
    return al_cons(rw, vn);
  } else {
    return nullptr;
  }
}

/// Split predecessors rs of join jn into `(non-cold-list . cold-list)`.
[[nodiscard]] AlVal xa_be_leaf_rw_r3w_split(auto ref, auto rs, auto nc, auto cl) {
  if (al_is_null(rs)) {
    return al_cons(al_reverse(nc), al_reverse(cl));
  } else {
    const auto bn = al_nth(int64_t{0}, al_head(rs));
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    if (al_truthy(xa_be_leaf_rw_cold_p(b))) {
      return xa_be_leaf_rw_r3w_split(ref, al_tail(rs), nc, al_cons(bn, cl));
    } else {
      return xa_be_leaf_rw_r3w_split(ref, al_tail(rs), al_cons(bn, nc), cl);
    }
  }
}

/// Match the `rt_ffi_write_i64` or `rt_ffi_write_u64_be` value-tag diamond at join jn:
/// `(ffo store-blk st-ins shift-name bswap-ins-or-nil raw-name box-name sweep-names)` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r3w_match(auto ref, auto an, auto jn) {
  const auto jb = xa_be_leaf_rw_blk(ref, jn);
  const auto ps = al_if(al_truthy(jb), [&]() { return xa_be_leaf_rb_params(jb); }, [&]() { return nullptr; });
  const auto p_ok = al_and(
    jb,
    [&]() -> AlVal {
      return (al_is_null(ps) ||
        (al_is_null(al_tail(ps)) && (xa_be_leaf_rw_nuses(ref, al_head(al_head(ps))) == int64_t{0})));
    }
  );
  const auto sp = al_if(al_truthy(p_ok), [&]() { return xa_be_leaf_rw_r3w_split(ref, xa_be_leaf_rw_refs_to(ref, jn), nullptr, nullptr); }, [&]() { return nullptr; });
  const auto nc = al_if(al_truthy(sp), [&]() { return al_head(sp); }, [&]() { return nullptr; });
  const auto cl = al_if(al_truthy(sp), [&]() { return al_tail(sp); }, [&]() { return nullptr; });
  const auto sbn = al_if((al_is_pair(nc) && al_is_null(al_tail(nc))), [&]() { return al_head(nc); }, [&]() { return nullptr; });
  const auto ncl = xa_list_len(cl);
  if (al_is_null(sbn) || (!((ncl == int64_t{1}) || (ncl == int64_t{2})))) {
    return nullptr;
  } else if (ncl == int64_t{1}) {
    return xa_be_leaf_rw_r3w_i64(ref, an, jn, sbn, al_head(cl));
  } else {
    return xa_be_leaf_rw_r3w_u64be(
      ref,
      an,
      jn,
      sbn,
      al_nth(int64_t{0}, cl),
      al_nth(int64_t{1}, cl)
    );
  }
}

/// Match `rt_ffi_write_i64` shape: `ffo -(fvf)-> sbn, cn -> jn`.
[[nodiscard]] AlVal xa_be_leaf_rw_r3w_i64(auto ref, auto an, auto jn, auto sbn, auto cn) {
  const auto cb = xa_be_leaf_rw_blk(ref, cn);
  const auto call = xa_be_leaf_rw_r3w_cold_call(ref, cb);
  const auto crs = xa_be_leaf_rw_refs_to(ref, cn);
  const auto ffo = [&]() -> AlVal {
    if (al_truthy(call) &&
      al_equal(xa_be_leaf_rw_rt_sym(call), "rt_ffi_write_i64") &&
      al_is_pair(crs) &&
      al_is_null(al_tail(crs)) &&
      (al_nth(int64_t{1}, al_head(crs)) == int64_t{2})) {
      return al_nth(int64_t{0}, al_head(crs));
    } else {
      return nullptr;
    }
  }();
  const auto sb = xa_be_leaf_rw_blk(ref, sbn);
  const auto st = [&]() -> AlVal {
    if (al_truthy(ffo) &&
      al_truthy(xa_be_leaf_rw_single_entry_p(ref, sbn, ffo, int64_t{1})) &&
      al_truthy(xa_be_leaf_rw_single_entry_p(ref, cn, ffo, int64_t{2})) &&
      al_truthy(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(sb), jn)) &&
      al_truthy(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(cb), jn))) {
      return xa_be_leaf_rw_r3w_only_store(xa_be_leaf_rb_insts(sb), nullptr);
    } else {
      return nullptr;
    }
  }();
  const auto ad = al_if(al_truthy(st), [&]() { return xa_be_leaf_rw_store_addr(ref, st); }, [&]() { return nullptr; });
  const auto val_v = al_if(al_truthy(call), [&]() { return xa_be_leaf_rw_arg(call, int64_t{3}); }, [&]() { return nullptr; });
  const auto fvf = al_if(al_truthy(ffo), [&]() { return xa_be_leaf_rw_r3w_tag_br(ref, ffo, xa_be_leaf_rw_vname(val_v)); }, [&]() { return nullptr; });
  const auto shi = al_if(al_truthy(ad), [&]() { return xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(al_nth(int64_t{3}, ad)), "l.sar"); }, [&]() { return nullptr; });
  const auto sh_ok = al_and(
    shi,
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(shi, int64_t{1}), int64_t{3}),
        [&]() -> AlVal {
          return xa_be_leaf_rw_word_of_p(
            ref,
            xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(shi, int64_t{0})),
            xa_be_leaf_rw_vname(val_v)
          );
        }
      );
    }
  );
  const auto raw = [&]() -> AlVal {
    if (al_truthy(fvf) &&
      al_truthy(sh_ok) &&
      al_truthy(xa_be_leaf_rw_addr_safe_p(
        ref,
        an,
        sbn,
        ad,
        xa_be_leaf_rw_arg(call, int64_t{1}),
        xa_be_leaf_rw_arg(call, int64_t{2})
      ))) {
      return xa_be_leaf_rw_r3w_raw(ref, an, ffo, "rt_ffi_write_i64", val_v);
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(raw)) {
    return al_list(ffo, sbn, st, xa_be_leaf_rw_d0(shi), nullptr, al_head(raw), al_tail(raw), fvf);
  } else {
    return nullptr;
  }
}

/// Match `rt_ffi_write_u64_be` shape: `ffo -(fvf)-> ffv, c0; ffv -(ffq: fvw >= 0)-> sbn, c1 -> jn`.
[[nodiscard]] AlVal xa_be_leaf_rw_r3w_u64be(auto ref, auto an, auto jn, auto sbn, auto ca, auto cb0) {
  const auto sbrs = xa_be_leaf_rw_refs_to(ref, sbn);
  const auto ffv = [&]() -> AlVal {
    if (al_is_pair(sbrs) &&
      al_is_null(al_tail(sbrs)) &&
      (al_nth(int64_t{1}, al_head(sbrs)) == int64_t{1})) {
      return al_nth(int64_t{0}, al_head(sbrs));
    } else {
      return nullptr;
    }
  }();
  const auto c1 = [&]() -> AlVal {
    if (al_truthy(ffv) && al_truthy(xa_be_leaf_rw_single_entry_p(ref, ca, ffv, int64_t{2}))) {
      return ca;
    } else if (al_truthy(ffv) && al_truthy(xa_be_leaf_rw_single_entry_p(ref, cb0, ffv, int64_t{2}))) {
      return cb0;
    } else {
      return nullptr;
    }
  }();
  const auto c0 = [&]() -> AlVal {
    if (al_truthy(c1)) {
      if (al_equal(c1, ca)) {
        return cb0;
      } else {
        return ca;
      }
    } else {
      return nullptr;
    }
  }();
  const auto vrs = al_if(al_truthy(ffv), [&]() { return xa_be_leaf_rw_refs_to(ref, ffv); }, [&]() { return nullptr; });
  const auto ffo = [&]() -> AlVal {
    if (al_truthy(c0) &&
      al_is_pair(vrs) &&
      al_is_null(al_tail(vrs)) &&
      (al_nth(int64_t{1}, al_head(vrs)) == int64_t{1}) &&
      al_truthy(xa_be_leaf_rw_single_entry_p(ref, c0, al_nth(int64_t{0}, al_head(vrs)), int64_t{2}))) {
      return al_nth(int64_t{0}, al_head(vrs));
    } else {
      return nullptr;
    }
  }();
  const auto b0 = al_if(al_truthy(c0), [&]() { return xa_be_leaf_rw_blk(ref, c0); }, [&]() { return nullptr; });
  const auto b1 = al_if(al_truthy(c1), [&]() { return xa_be_leaf_rw_blk(ref, c1); }, [&]() { return nullptr; });
  const auto k0 = xa_be_leaf_rw_r3w_cold_call(ref, b0);
  const auto k1 = xa_be_leaf_rw_r3w_cold_call(ref, b1);
  const auto val_v = [&]() -> AlVal {
    if (al_truthy(k0) &&
      al_truthy(k1) &&
      al_equal(xa_be_leaf_rw_rt_sym(k0), "rt_ffi_write_u64_be") &&
      al_equal(xa_be_leaf_rw_rt_sym(k1), "rt_ffi_write_u64_be") &&
      al_equal(xa_be_leaf_rw_arg(k0, int64_t{1}), xa_be_leaf_rw_arg(k1, int64_t{1})) &&
      al_equal(xa_be_leaf_rw_arg(k0, int64_t{3}), xa_be_leaf_rw_arg(k1, int64_t{3}))) {
      return xa_be_leaf_rw_arg(k0, int64_t{3});
    } else {
      return nullptr;
    }
  }();
  const auto vb = al_if(al_truthy(ffv), [&]() { return xa_be_leaf_rw_blk(ref, ffv); }, [&]() { return nullptr; });
  const auto vi = al_if(al_truthy(vb), [&]() { return xa_be_leaf_rb_insts(vb); }, [&]() { return nullptr; });
  const auto ffq = [&]() -> AlVal {
    if (al_truthy(val_v) &&
      al_is_pair(vi) &&
      al_is_null(al_tail(vi)) &&
      al_equal(xa_be_leaf_rw_op(al_head(vi)), "l.ge") &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_head(vi), int64_t{1}), int64_t{0})) &&
      al_truthy(xa_be_leaf_rw_word_of_p(
        ref,
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_head(vi), int64_t{0})),
        xa_be_leaf_rw_vname(val_v)
      )) &&
      al_equal(xa_be_leaf_rw_top(vb), "br") &&
      al_truthy(xa_be_leaf_rw_var_p(
        al_head(xa_air_term_args(xa_be_leaf_rb_term(vb))),
        xa_be_leaf_rw_d0(al_head(vi))
      ))) {
      return xa_be_leaf_rw_d0(al_head(vi));
    } else {
      return nullptr;
    }
  }();
  const auto sb = xa_be_leaf_rw_blk(ref, sbn);
  const auto st = [&]() -> AlVal {
    if (al_truthy(ffo) &&
      al_truthy(ffq) &&
      al_truthy(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(sb), jn)) &&
      al_truthy(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(b0), jn)) &&
      al_truthy(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(b1), jn))) {
      return xa_be_leaf_rw_r3w_only_store(xa_be_leaf_rb_insts(sb), nullptr);
    } else {
      return nullptr;
    }
  }();
  const auto ad = al_if(al_truthy(st), [&]() { return xa_be_leaf_rw_store_addr(ref, st); }, [&]() { return nullptr; });
  const auto bsi = al_if(al_truthy(ad), [&]() { return xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(al_nth(int64_t{3}, ad)), "l.bswap"); }, [&]() { return nullptr; });
  const auto shi = al_if(al_truthy(bsi), [&]() { return xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(bsi, int64_t{0})), "l.shr"); }, [&]() { return nullptr; });
  const auto sh_ok = al_and(
    shi,
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(shi, int64_t{1}), int64_t{3}),
        [&]() -> AlVal {
          return xa_be_leaf_rw_word_of_p(
            ref,
            xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(shi, int64_t{0})),
            xa_be_leaf_rw_vname(val_v)
          );
        }
      );
    }
  );
  const auto fvf = al_if(al_truthy(ffo), [&]() { return xa_be_leaf_rw_r3w_tag_br(ref, ffo, xa_be_leaf_rw_vname(val_v)); }, [&]() { return nullptr; });
  const auto raw = [&]() -> AlVal {
    if (al_truthy(fvf) &&
      al_truthy(sh_ok) &&
      al_truthy(xa_be_leaf_rw_addr_safe_p(
        ref,
        an,
        sbn,
        ad,
        xa_be_leaf_rw_arg(k0, int64_t{1}),
        xa_be_leaf_rw_arg(k0, int64_t{2})
      )) &&
      al_truthy(xa_be_leaf_rw_addr_safe_p(
        ref,
        an,
        sbn,
        ad,
        xa_be_leaf_rw_arg(k1, int64_t{1}),
        xa_be_leaf_rw_arg(k1, int64_t{2})
      ))) {
      return xa_be_leaf_rw_r3w_raw(ref, an, ffo, "rt_ffi_write_u64_be", val_v);
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(raw)) {
    return al_list(
      ffo,
      sbn,
      st,
      xa_be_leaf_rw_d0(shi),
      bsi,
      al_head(raw),
      al_tail(raw),
      al_cons(ffq, fvf)
    );
  } else {
    return nullptr;
  }
}

/// Match `br (l.eq (l.and (l.val.bits vn) 7) 0)` at block ffo; returns `(fvf fvt fvw)` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r3w_tag_br(auto ref, auto ffo, auto vn) {
  const auto b = xa_be_leaf_rw_blk(ref, ffo);
  const auto ta = al_if((al_truthy(b) && al_equal(xa_be_leaf_rw_top(b), "br")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(b)); }, [&]() { return nullptr; });
  const auto c = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
  const auto ci = xa_be_leaf_rw_dop(ref, c, "l.eq");
  const auto t1 = [&]() -> AlVal {
    if (al_truthy(ci) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, int64_t{1}), int64_t{0}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  const auto ti = xa_be_leaf_rw_dop(ref, t1, "l.and");
  const auto w = [&]() -> AlVal {
    if (al_truthy(ti) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, int64_t{1}), int64_t{7}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(vn) && al_truthy(w) && al_truthy(xa_be_leaf_rw_word_of_p(ref, w, vn))) {
    return al_list(c, t1, w);
  } else {
    return nullptr;
  }
}

/// Fast structural pre-check for R3w candidate join jn (avoids running `iv-analyze` on non-join blocks).
[[nodiscard]] AlVal xa_be_leaf_rw_r3w_pre_p(auto ref, auto jn) {
  const auto jb = xa_be_leaf_rw_blk(ref, jn);
  const auto ps = al_if(al_truthy(jb), [&]() { return xa_be_leaf_rb_params(jb); }, [&]() { return nullptr; });
  const auto p_ok = al_and(
    jb,
    [&]() -> AlVal {
      return (al_is_null(ps) ||
        (al_is_null(al_tail(ps)) && (xa_be_leaf_rw_nuses(ref, al_head(al_head(ps))) == int64_t{0})));
    }
  );
  const auto sp = al_if(al_truthy(p_ok), [&]() { return xa_be_leaf_rw_r3w_split(ref, xa_be_leaf_rw_refs_to(ref, jn), nullptr, nullptr); }, [&]() { return nullptr; });
  return al_and(
    sp,
    [&]() -> AlVal {
      return (al_is_pair(al_head(sp)) &&
        al_is_null(al_tail(al_head(sp))) &&
        ((xa_list_len(al_tail(sp)) == int64_t{1}) || (xa_list_len(al_tail(sp)) == int64_t{2})));
    }
  );
}

/// (R3w) Wide-write collapse at join jn: replace the stored word directly by raw_w, fold `ffo` to `(jump store-blk)`,
/// prune the cold write copy(s) and dead value checks, and delete/log the now-dead `rt_w1d_u64_to_val`/`i64_to_val` box.
[[nodiscard]] AlVal xa_be_leaf_rw_r3w(auto ref, auto jn) {
  if (!(al_truthy(xa_be_leaf_rw_r3w_pre_p(ref, jn)))) {
    return al_sym("fail");
  } else {
    const auto ra = xa_be_leaf_rw_an(ref);
    const auto ref1 = al_head(ra);
    const auto an = al_tail(ra);
    const auto m = al_if(al_eq(an, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_leaf_rw_r3w_match(ref1, an, jn); });
    if (al_is_null(m)) {
      return al_sym("fail");
    } else {
      const auto ffo = al_nth(int64_t{0}, m);
      const auto sbn = al_nth(int64_t{1}, m);
      const auto st = al_nth(int64_t{2}, m);
      const auto shn = al_nth(int64_t{3}, m);
      const auto bsi = al_nth(int64_t{4}, m);
      const auto rw = al_nth(int64_t{5}, m);
      const auto boxn = al_nth(int64_t{6}, m);
      const auto sw = al_nth(int64_t{7}, m);
      const auto r1 = [&]() -> AlVal {
        if (al_truthy(bsi)) {
          return xa_be_leaf_rw_repl_inst(
            ref1,
            sbn,
            bsi,
            xa_air_mk_inst(
              xa_air_inst_dsts(bsi),
              xa_air_inst_op(bsi),
              al_list(al_list(al_sym("var"), rw)),
              nullptr,
              xa_air_inst_src(bsi),
              xa_air_inst_attrs(bsi)
            )
          );
        } else {
          return xa_be_leaf_rw_repl_inst(
            ref1,
            sbn,
            st,
            xa_air_mk_inst(
              xa_air_inst_dsts(st),
              xa_air_inst_op(st),
              xa_be_leaf_rw_subst_ops(xa_air_inst_args(st), shn, al_list(al_sym("var"), rw)),
              nullptr,
              xa_air_inst_src(st),
              xa_air_inst_attrs(st)
            )
          );
        }
      }();
      const auto r2 = xa_be_leaf_rw_prune(
        xa_be_leaf_rw_set_term(
          r1,
          ffo,
          xa_air_mk_term(
            "jump",
            al_list(al_list(al_sym("blk-ref"), sbn, nullptr)),
            nullptr,
            nullptr
          )
        )
      );
      const auto r3 = xa_be_leaf_rw_sweep(r2, al_cons(shn, sw));
      const auto r4 = al_if((xa_be_leaf_rw_nuses(r3, boxn) == int64_t{0}), [&]() { return xa_be_leaf_rw_del_def(r3, boxn, al_sym("r3w")); }, [&]() { return r3; });
      return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r4, al_list(al_sym("r3w"), jn)));
    }
  }
}

/// (R5) `(ret (call.rt (sym rt_w1d_u64_to_val) r))` whose box is read only by that `ret` of a C `-> u64` export:
/// return r (sort `i64-raw`, `rp = unsigned`).
[[nodiscard]] AlVal xa_be_leaf_rw_r5(auto ref, auto bn) {
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  const auto ta = al_if((al_truthy(b) && al_equal(xa_be_leaf_rw_top(b), "ret")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(b)); }, [&]() { return nullptr; });
  const auto v = al_if((al_truthy(ta) && al_is_null(al_tail(ta))), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
  const auto ci = al_if(al_truthy(v), [&]() { return xa_be_leaf_rw_dinst(ref, v); }, [&]() { return nullptr; });
  if (al_is_null(ci) ||
    (!(al_equal(al_get(ref, "cret"), "u64"))) ||
    (!(al_equal(xa_be_leaf_rw_rt_sym(ci), "rt_w1d_u64_to_val"))) ||
    (!(xa_list_len(xa_air_inst_args(ci)) == int64_t{2})) ||
    (!(xa_be_leaf_rw_nuses(ref, v) == int64_t{1})) ||
    al_is_null(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, int64_t{1})))) {
    return al_sym("fail");
  } else {
    const auto x = xa_be_leaf_rw_arg(ci, int64_t{1});
    return xa_be_leaf_rw_dirty(
      xa_be_leaf_rw_log(
        al_put(xa_be_leaf_rw_del_def(
          xa_be_leaf_rw_set_term(ref, bn, xa_air_mk_term("ret", al_list(x), nullptr, nullptr)),
          v,
          al_sym("r5")
        ), "rp", al_put(al_get(ref, "rp"), xa_be_leaf_rw_vname(x), al_sym("unsigned"))),
        al_list(al_sym("r5"), bn)
      )
    );
  }
}

/// (R5u) Interval-proved fixnum lowering of `(= (dn val) (call.rt (sym rt_w1d_u64_to_val) x))`:
/// when `U(x) <= 2^60 - 1`, `rt_w1d_u64_to_val`'s fast path ALWAYS returns `(l.fix.word (l.shl x 3))` without
/// allocating (`rt_w1d_i64_to_val` stays hot per Section 3.4 / Test #5). Replaces the call in place and logs `call.rt`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u(auto ref, auto dn) {
  const auto d = xa_be_leaf_rw_def(ref, dn);
  const auto ci = al_if((al_truthy(d) && (!(al_eq(al_tail(d), al_sym("param"))))), [&]() { return al_tail(d); }, [&]() { return nullptr; });
  const auto xo = [&]() -> AlVal {
    if (al_truthy(ci) &&
      al_equal(xa_be_leaf_rw_rt_sym(ci), "rt_w1d_u64_to_val") &&
      (xa_list_len(xa_air_inst_args(ci)) == int64_t{2})) {
      return xa_be_leaf_rw_arg(ci, int64_t{1});
    } else {
      return nullptr;
    }
  }();
  const auto xn = al_if(al_truthy(xo), [&]() { return xa_be_leaf_rw_vname(xo); }, [&]() { return nullptr; });
  if (!(al_truthy(xn) && al_equal(xa_be_leaf_rw_ty(ref, xn), "i64"))) {
    return al_sym("fail");
  } else {
    const auto ra = xa_be_leaf_rw_an(ref);
    const auto ref1 = al_head(ra);
    const auto an = al_tail(ra);
    const auto av = al_if(al_eq(an, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_leaf_rw_av(an, al_head(d), xo); });
    if (al_is_null(av) || (xa_be_leaf_iv_uhi(av) > int64_t{1152921504606846975LL})) {
      return al_sym("fail");
    } else {
      const auto fr = xa_be_leaf_rw_fresh(ref1, al_cat(dn, "_fx"));
      const auto sh = al_head(fr);
      const auto i1 = xa_be_leaf_rw_mk(sh, "i64", "l.shl", al_list(xo, al_list(al_sym("imm-i"), int64_t{3})));
      const auto i2 = xa_be_leaf_rw_mk(dn, "val", "l.fix.word", al_list(al_list(al_sym("var"), sh)));
      const auto r1 = xa_be_leaf_rw_repl_inst_many(al_tail(fr), al_head(d), ci, al_list(i1, i2));
      return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r1, al_list(al_sym("r5u"), al_head(d), dn, "call.rt")));
    }
  }
}

/// Canonical `val-bool` immediate of a `h.const t` / `h.const nil` value name, or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_bool_const(auto ref, auto n) {
  const auto i = xa_be_leaf_rw_dop(ref, n, "h.const");
  if (al_is_null(i)) {
    return nullptr;
  } else if (al_equal(xa_be_leaf_rw_arg(i, int64_t{0}), sexp(al_sym("imm-t")))) {
    return al_list(al_sym("imm-i"), int64_t{1});
  } else if (al_equal(xa_be_leaf_rw_arg(i, int64_t{0}), sexp(al_sym("imm-nil")))) {
    return al_list(al_sym("imm-i"), int64_t{0});
  } else {
    return nullptr;
  }
}

/// Canonical operand of a `val-bool` producer operand o (constant or member of the `val-bool` set), or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_vb_op(auto ref, auto o) {
  const auto n = xa_be_leaf_rw_vname(o);
  if (al_is_null(n)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_rw_bool_const(ref, n))) {
    return xa_be_leaf_rw_bool_const(ref, n);
  } else if (al_has(al_if(al_is_null(al_get(ref, "vb")), [&]() { return AlMap{}; }, [&]() { return al_get(ref, "vb"); }), n)) {
    return o;
  } else {
    return nullptr;
  }
}

/// (R7) Canonicalize the `val` select sn of two `val-bool` operands to an `i64` select of `{0, 1}` words, rewriting its
/// whole consumer closure (`ret`, truthiness tests) in the same transaction.
[[nodiscard]] AlVal xa_be_leaf_rw_r7(auto ref, auto sn) {
  const auto si = xa_be_leaf_rw_dop(ref, sn, "l.select");
  const auto o1 = al_if(al_truthy(si), [&]() { return xa_be_leaf_rw_vb_op(ref, xa_be_leaf_rw_arg(si, int64_t{1})); }, [&]() { return nullptr; });
  const auto o2 = al_if(al_truthy(si), [&]() { return xa_be_leaf_rw_vb_op(ref, xa_be_leaf_rw_arg(si, int64_t{2})); }, [&]() { return nullptr; });
  const auto ws = al_if((al_truthy(o1) && al_truthy(o2) && al_equal(xa_be_leaf_rw_dty(si), "val")), [&]() { return xa_be_leaf_rw_bool_closure(ref, al_list(sn), al_list(sn), nullptr); }, [&]() { return al_sym("fail"); });
  if (al_eq(ws, al_sym("fail"))) {
    return al_sym("fail");
  } else {
    const auto r1 = xa_be_leaf_rw_retype_dst(
      ref,
      sn,
      "i64",
      al_list(xa_be_leaf_rw_arg(si, int64_t{0}), o1, o2)
    );
    const auto r2 = xa_be_leaf_rw_truthy_rewrite(r1, ws);
    if (!(al_truthy(xa_be_leaf_rw_closure_empty_p(r2, al_list(sn))))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_dirty(
        xa_be_leaf_rw_log(
          al_put(r2, "vb", xa_be_leaf_rw_set_add(al_get(r2, "vb"), al_list(sn))),
          al_list(al_sym("r7"), sn)
        )
      );
    }
  }
}

/// Canonical `val-bool` operand relative to candidate set C (`h.const t`/`nil`, `vb`, or in C), or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r7b_op(auto ref, auto cm, auto o) {
  const auto n = xa_be_leaf_rw_vname(o);
  if (al_is_null(n)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_rw_bool_const(ref, n))) {
    return xa_be_leaf_rw_bool_const(ref, n);
  } else if (al_has(cm, n)) {
    return o;
  } else if (al_has(al_if(al_is_null(al_get(ref, "vb")), [&]() { return AlMap{}; }, [&]() { return al_get(ref, "vb"); }), n)) {
    return o;
  } else {
    return nullptr;
  }
}

/// Grow candidate `val-bool` set C: `val` `l.select` of two `val-bool` operands, and non-entry `val` block parameters
/// with `>= 1` use whose EVERY incoming reference passes a `val-bool` operand.
[[nodiscard]] AlVal xa_be_leaf_rw_r7b_grow(auto ref, auto cm) {
  const auto cm1 = xa_be_leaf_rw_r7b_grow_ns(ref, al_get(ref, "order"), cm);
  if (al_len(cm1) == al_len(cm)) {
    return cm;
  } else {
    return xa_be_leaf_rw_r7b_grow(ref, cm1);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r7b_grow_ns(auto ref, auto ns, auto cm) {
  if (al_is_null(ns)) {
    return cm;
  } else {
    const auto bn = al_head(ns);
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    const auto c1 = xa_be_leaf_rw_r7b_grow_is(ref, xa_be_leaf_rb_insts(b), cm);
    const auto c2 = [&]() -> AlVal {
      if (al_equal(bn, al_head(al_get(ref, "order")))) {
        return c1;
      } else {
        return xa_be_leaf_rw_r7b_grow_ps(
          ref,
          xa_be_leaf_rb_params(b),
          int64_t{0},
          xa_be_leaf_rw_refs_to(ref, bn),
          c1
        );
      }
    }();
    return xa_be_leaf_rw_r7b_grow_ns(ref, al_tail(ns), c2);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r7b_grow_is(auto ref, auto is, auto cm) {
  if (al_is_null(is)) {
    return cm;
  } else if (al_truthy([&]() -> AlVal {
    const auto i = al_head(is);
    return al_and(
      al_equal(xa_be_leaf_rw_op(i), "l.select"),
      [&]() -> AlVal {
        return al_and(
          al_equal(xa_be_leaf_rw_dty(i), "val"),
          [&]() -> AlVal {
            return al_and(
              (!(al_has(cm, xa_be_leaf_rw_d0(i)))),
              [&]() -> AlVal {
                return al_and(
                  xa_be_leaf_rw_r7b_op(ref, cm, xa_be_leaf_rw_arg(i, int64_t{1})),
                  [&]() -> AlVal {
                    return xa_be_leaf_rw_r7b_op(ref, cm, xa_be_leaf_rw_arg(i, int64_t{2}));
                  }
                );
              }
            );
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_rw_r7b_grow_is(
      ref,
      al_tail(is),
      al_put(cm, xa_be_leaf_rw_d0(al_head(is)), al_sym("sel"))
    );
  } else {
    return xa_be_leaf_rw_r7b_grow_is(ref, al_tail(is), cm);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r7b_grow_ps(auto ref, auto ps, auto j, auto rs, auto cm) {
  if (al_is_null(ps)) {
    return cm;
  } else if (al_truthy([&]() -> AlVal {
    const auto pn = al_head(al_head(ps));
    return al_and(
      al_is_pair(rs),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_str(xa_air_v_param_type(al_head(ps))), "val"),
          [&]() -> AlVal {
            return al_and(
              (!(al_has(cm, pn))),
              [&]() -> AlVal {
                return al_and(
                  (xa_be_leaf_rw_nuses(ref, pn) > int64_t{0}),
                  [&]() -> AlVal {
                    return xa_be_leaf_rw_r7b_args_ok_p(ref, cm, rs, j);
                  }
                );
              }
            );
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_rw_r7b_grow_ps(
      ref,
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      rs,
      al_put(cm, al_head(al_head(ps)), al_sym("param"))
    );
  } else {
    return xa_be_leaf_rw_r7b_grow_ps(ref, al_tail(ps), al_fx_add(j, int64_t{1}), rs, cm);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r7b_args_ok_p(auto ref, auto cm, auto rs, auto j) {
  if (al_is_null(rs)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_r7b_op(ref, cm, al_nth(j, al_nth(int64_t{2}, al_head(rs)))))) {
    return xa_be_leaf_rw_r7b_args_ok_p(ref, cm, al_tail(rs), j);
  } else {
    return nullptr;
  }
}

/// Prune C to the greatest closed subset whose every member has ONLY admitted `val-bool` producers and consumers.
[[nodiscard]] AlVal xa_be_leaf_rw_r7b_prune(auto ref, auto cm) {
  const auto cm1 = xa_be_leaf_rw_r7b_keep(ref, cm, al_map_keys(cm), AlMap{});
  if (al_len(cm1) == al_len(cm)) {
    return cm;
  } else {
    return xa_be_leaf_rw_r7b_prune(ref, cm1);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r7b_keep(auto ref, auto cm, auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto v = al_head(ks);
    return xa_be_leaf_rw_r7b_keep(
      ref,
      cm,
      al_tail(ks),
      [&]() -> AlVal {
        if (al_truthy(xa_be_leaf_rw_r7b_prod_ok_p(ref, cm, v)) &&
          al_truthy(xa_be_leaf_rw_r7b_uses_ok_p(ref, cm, v, xa_be_leaf_rw_sites(ref, v)))) {
          return al_put(acc, v, al_get(cm, v));
        } else {
          return acc;
        }
      }()
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r7b_prod_ok_p(auto ref, auto cm, auto v) {
  const auto d = xa_be_leaf_rw_def(ref, v);
  if (al_is_null(d)) {
    return nullptr;
  } else if (al_eq(al_tail(d), al_sym("param"))) {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(d));
    const auto j = xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(b), v, int64_t{0});
    return al_and(
      j,
      [&]() -> AlVal {
        return xa_be_leaf_rw_r7b_args_ok_p(ref, cm, xa_be_leaf_rw_refs_to(ref, al_head(d)), j);
      }
    );
  } else {
    return al_and(
      xa_be_leaf_rw_r7b_op(ref, cm, xa_be_leaf_rw_arg(al_tail(d), int64_t{1})),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r7b_op(ref, cm, xa_be_leaf_rw_arg(al_tail(d), int64_t{2}));
      }
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r7b_uses_ok_p(auto ref, auto cm, auto v, auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else {
    const auto s = al_head(ss);
    const auto i = al_nth(int64_t{2}, s);
    const auto op = al_if(al_eq(al_nth(int64_t{1}, s), al_sym("inst")), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
    const auto ks = al_map_keys(cm);
    return al_and(
      [&]() -> AlVal {
        if (al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, v, ks))) {
          return true;
        } else if (al_equal(op, "l.select") &&
          al_has(cm, xa_be_leaf_rw_d0(i)) &&
          (!(al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), v))))) {
          return true;
        } else if (al_eq(al_nth(int64_t{1}, s), al_sym("term")) &&
          al_equal(al_str(xa_air_term_op(i)), "ret") &&
          (al_equal(al_get(ref, "cret"), "bool") || al_equal(al_get(ref, "cret"), "void"))) {
          return true;
        } else if (al_equal(op, "l.val.bits") &&
          al_truthy(xa_be_leaf_rw_bool_word_ok_p(
            ref,
            ks,
            xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i)),
            xa_be_leaf_rw_d0(i)
          ))) {
          return true;
        } else {
          return nullptr;
        }
      }(),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r7b_uses_ok_p(ref, cm, v, al_tail(ss));
      }
    );
  }
}

/// Collect `(v . w)` for every `l.val.bits` word reading any v in ks.
[[nodiscard]] AlVal xa_be_leaf_rw_r7b_words(auto ref, auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_be_leaf_rw_r7b_words(
      ref,
      al_tail(ks),
      xa_be_leaf_rw_r7b_words_v(al_head(ks), xa_be_leaf_rw_sites(ref, al_head(ks)), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r7b_words_v(auto v, auto ss, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else if (al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")) &&
    al_equal(xa_be_leaf_rw_op(al_nth(int64_t{2}, al_head(ss))), "l.val.bits")) {
    return xa_be_leaf_rw_r7b_words_v(
      v,
      al_tail(ss),
      al_cons(al_cons(v, xa_be_leaf_rw_d0(al_nth(int64_t{2}, al_head(ss)))), acc)
    );
  } else {
    return xa_be_leaf_rw_r7b_words_v(v, al_tail(ss), acc);
  }
}

/// Rewrite `h.const t` / `h.const nil` edge arguments targeting block parameters in cm across all terminators.
[[nodiscard]] AlVal xa_be_leaf_rw_r7b_edges(auto ref, auto cm, auto ns) {
  if (al_is_null(ns)) {
    return ref;
  } else {
    const auto bn = al_head(ns);
    const auto tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, bn));
    const auto ntm = xa_air_mk_term(
      xa_air_term_op(tm),
      xa_be_leaf_rw_r7b_eops(ref, cm, xa_air_term_args(tm), nullptr),
      xa_air_term_src(tm),
      xa_air_term_attrs(tm)
    );
    return xa_be_leaf_rw_r7b_edges(xa_be_leaf_rw_set_term(ref, bn, ntm), cm, al_tail(ns));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r7b_eops(auto ref, auto cm, auto os, auto acc) {
  if (al_is_null(os)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(os)) && al_eq(al_head(al_head(os)), al_sym("blk-ref"))) {
    const auto b = xa_be_leaf_rw_blk(ref, al_nth(int64_t{1}, al_head(os)));
    return xa_be_leaf_rw_r7b_eops(
      ref,
      cm,
      al_tail(os),
      al_cons(al_list(
        al_sym("blk-ref"),
        al_nth(int64_t{1}, al_head(os)),
        xa_be_leaf_rw_r7b_eargs(
          ref,
          cm,
          al_nth(int64_t{2}, al_head(os)),
          xa_be_leaf_rb_params(b),
          nullptr
        )
      ), acc)
    );
  } else if (al_is_pair(al_head(os)) &&
    al_eq(al_head(al_head(os)), al_sym("sw-arm")) &&
    al_is_pair(al_nth(int64_t{2}, al_head(os))) &&
    al_eq(al_head(al_nth(int64_t{2}, al_head(os))), al_sym("blk-ref"))) {
    const auto br = al_nth(int64_t{2}, al_head(os));
    const auto b = xa_be_leaf_rw_blk(ref, al_nth(int64_t{1}, br));
    return xa_be_leaf_rw_r7b_eops(
      ref,
      cm,
      al_tail(os),
      al_cons(al_list(
        al_sym("sw-arm"),
        al_nth(int64_t{1}, al_head(os)),
        al_list(
          al_sym("blk-ref"),
          al_nth(int64_t{1}, br),
          xa_be_leaf_rw_r7b_eargs(
            ref,
            cm,
            al_nth(int64_t{2}, br),
            xa_be_leaf_rb_params(b),
            nullptr
          )
        )
      ), acc)
    );
  } else {
    return xa_be_leaf_rw_r7b_eops(ref, cm, al_tail(os), al_cons(al_head(os), acc));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r7b_eargs(auto ref, auto cm, auto as, auto ps, auto acc) {
  if (al_is_null(as) || al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(as);
    const auto pn = al_head(al_head(ps));
    const auto na = [&]() -> AlVal {
      if (al_has(cm, pn)) {
        const auto c = xa_be_leaf_rw_r7b_op(ref, cm, a);
        if (al_truthy(c)) {
          return c;
        } else {
          return a;
        }
      } else {
        return a;
      }
    }();
    return xa_be_leaf_rw_r7b_eargs(ref, cm, al_tail(as), al_tail(ps), al_cons(na, acc));
  }
}

/// Retype every `l.select` and block parameter in cm to `i64` (rewriting select const operands to 0/1).
[[nodiscard]] AlVal xa_be_leaf_rw_r7b_retype(auto ref, auto cm, auto ks) {
  if (al_is_null(ks)) {
    return ref;
  } else {
    const auto v = al_head(ks);
    const auto k = al_get(cm, al_head(ks));
    return xa_be_leaf_rw_r7b_retype(
      [&]() -> AlVal {
        if (al_eq(k, al_sym("param"))) {
          return xa_be_leaf_rw_retype_param(ref, v, "i64");
        } else {
          const auto si = xa_be_leaf_rw_dinst(ref, v);
          return xa_be_leaf_rw_retype_dst(
            ref,
            v,
            "i64",
            al_list(
              xa_be_leaf_rw_arg(si, int64_t{0}),
              xa_be_leaf_rw_r7b_op(ref, cm, xa_be_leaf_rw_arg(si, int64_t{1})),
              xa_be_leaf_rw_r7b_op(ref, cm, xa_be_leaf_rw_arg(si, int64_t{2}))
            )
          );
        }
      }(),
      cm,
      al_tail(ks)
    );
  }
}

/// (R7b) Promote the maximal closed `val-bool` network of `val` `l.select`s and non-entry `val` block parameters to
/// canonical `{0, 1}` `i64` words (unlocking `-> bool` joins, boolean helpers, and `eq` of booleans without `rt_val_t`).
[[nodiscard]] AlVal xa_be_leaf_rw_r7b(auto ref) {
  const auto cm = xa_be_leaf_rw_r7b_prune(ref, xa_be_leaf_rw_r7b_grow(ref, AlMap{}));
  if (al_len(cm) == int64_t{0}) {
    return al_sym("fail");
  } else {
    const auto ks = al_map_keys(cm);
    const auto ws = xa_be_leaf_rw_r7b_words(ref, ks, nullptr);
    const auto r1 = xa_be_leaf_rw_r7b_edges(ref, cm, al_get(ref, "order"));
    const auto r2 = xa_be_leaf_rw_r7b_retype(r1, cm, ks);
    const auto r3 = xa_be_leaf_rw_bool_words_rw(r2, ks, ws);
    if (!(al_truthy(xa_be_leaf_rw_closure_empty_p(r3, ks)))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_dirty(
        xa_be_leaf_rw_log(
          al_put(r3, "vb", xa_be_leaf_rw_set_add(al_get(r3, "vb"), ks)),
          al_list(al_sym("r7b"), ks)
        )
      );
    }
  }
}

/// Uniform AIR return type of C return type cret: `"f64"` for `f64`, `"i64"` for every other admitted type.
[[nodiscard]] AlVal xa_be_leaf_rw_uniform_ret(auto cret) {
  if (al_equal(cret, "f64")) {
    return "f64";
  } else {
    return "i64";
  }
}

/// AIR type of SSA name n in ref ("" when unknown).
[[nodiscard]] AlVal xa_be_leaf_rw_ty(auto ref, auto n) {
  const auto d = xa_be_leaf_rw_def(ref, n);
  if (al_is_null(d)) {
    return "";
  } else if (al_eq(al_tail(d), al_sym("param"))) {
    return al_str(xa_air_v_param_type(xa_be_leaf_rw_find_param(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, al_head(d))), n)));
  } else {
    return xa_be_leaf_rw_dty(al_tail(d));
  }
}

/// Sort class of the `ret` operand name v at block bn: `('fx n-or-nil av)` (`val-fx`, with the constant n of an
/// in-range `h.const`), `('vb)`, `('bool k)` (a `t`/`nil` constant), `('raw rp av)` (`i64-raw` with provenance),
/// `('f64)`, or nil (no sort: declines).
[[nodiscard]] AlVal xa_be_leaf_rw_ret_class(auto ref, auto an, auto bn, auto v) {
  const auto ty = xa_be_leaf_rw_ty(ref, v);
  const auto hc = xa_be_leaf_rw_dop(ref, v, "h.const");
  const auto av = xa_be_leaf_rw_av(an, bn, al_list(al_sym("var"), v));
  if (al_equal(ty, "f64")) {
    return al_list(al_sym("f64"));
  } else if (al_equal(ty, "i64") &&
    al_has(al_if(al_is_null(al_get(ref, "vb")), [&]() { return AlMap{}; }, [&]() { return al_get(ref, "vb"); }), v)) {
    return al_list(al_sym("vb"));
  } else if (al_equal(ty, "i64")) {
    if (al_has(al_get(ref, "rp"), v)) {
      return al_list(al_sym("raw"), al_get(al_get(ref, "rp"), v), av);
    } else {
      return nullptr;
    }
  } else if (al_equal(ty, "val") && al_truthy(hc) && al_truthy(xa_be_leaf_rw_bool_const(ref, v))) {
    return al_list(al_sym("bool"), al_nth(int64_t{1}, xa_be_leaf_rw_bool_const(ref, v)));
  } else if (al_equal(ty, "val") &&
    al_truthy(hc) &&
    al_is_pair(xa_be_leaf_rw_arg(hc, int64_t{0})) &&
    al_eq(al_head(xa_be_leaf_rw_arg(hc, int64_t{0})), al_sym("imm-i")) &&
    al_truthy(xa_be_leaf_iv_fix_p(al_nth(int64_t{1}, xa_be_leaf_rw_arg(hc, int64_t{0}))))) {
    return al_list(al_sym("fx"), al_nth(int64_t{1}, xa_be_leaf_rw_arg(hc, int64_t{0})), av);
  } else if (al_equal(ty, "val") && al_truthy(xa_be_leaf_iv_z(av))) {
    return al_list(al_sym("fx"), nullptr, av);
  } else {
    return nullptr;
  }
}

/// Conversion plan of class cl for C return type cret: `('imm n)`, `('var)`, `('sar)`, `('chk-sar lo hi)` (tagged
/// word range then `sar 3`), `('chk-s lo hi)` / `('chk-u hi)` (raw word range), or nil (declines).
[[nodiscard]] AlVal xa_be_leaf_rw_r6_plan(auto cl, auto cret) {
  const auto k = al_if(al_is_pair(cl), [&]() { return al_head(cl); }, [&]() { return nullptr; });
  if (al_is_null(k)) {
    if (al_equal(cret, "void")) {
      return al_list(al_sym("imm"), int64_t{0});
    } else {
      return nullptr;
    }
  } else if (al_equal(cret, "void")) {
    return al_list(al_sym("imm"), int64_t{0});
  } else if (al_equal(cret, "f64")) {
    if (al_eq(k, al_sym("f64"))) {
      return al_list(al_sym("var"));
    } else {
      return nullptr;
    }
  } else if (al_equal(cret, "bool")) {
    if (al_eq(k, al_sym("vb"))) {
      return al_list(al_sym("var"));
    } else if (al_eq(k, al_sym("fx"))) {
      return al_list(al_sym("imm"), int64_t{1});
    } else if (al_eq(k, al_sym("bool"))) {
      return al_list(al_sym("imm"), al_nth(int64_t{1}, cl));
    } else {
      return nullptr;
    }
  } else if (al_eq(k, al_sym("fx"))) {
    return xa_be_leaf_rw_r6_fx(al_nth(int64_t{1}, cl), al_nth(int64_t{2}, cl), cret);
  } else if (al_eq(k, al_sym("raw"))) {
    return xa_be_leaf_rw_r6_raw(al_nth(int64_t{1}, cl), al_nth(int64_t{2}, cl), cret);
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r6_fx(auto n, auto av, auto cret) {
  const auto rng = [&]() -> AlVal {
    if (al_equal(cret, "i64") || al_equal(cret, "int")) {
      return al_list(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax());
    } else if (al_equal(cret, "u64")) {
      return al_list(int64_t{0}, xa_be_leaf_iv_smax());
    } else if (al_equal(cret, "i32")) {
      return al_list(
        (int64_t{0} - xa_be_leaf_iv_pow2(int64_t{34})),
        (xa_be_leaf_iv_pow2(int64_t{34}) - int64_t{8})
      );
    } else if (al_equal(cret, "u32")) {
      return al_list(int64_t{0}, (xa_be_leaf_iv_pow2(int64_t{35}) - int64_t{8}));
    } else {
      return nullptr;
    }
  }();
  const auto lo = al_if(al_truthy(rng), [&]() { return al_nth(int64_t{0}, rng); }, [&]() { return int64_t{0}; });
  const auto hi = al_if(al_truthy(rng), [&]() { return al_nth(int64_t{1}, rng); }, [&]() { return int64_t{0}; });
  if (al_is_null(rng)) {
    return nullptr;
  } else if (al_truthy(n) && ((int64_t{8} * n) >= lo) && ((int64_t{8} * n) <= hi)) {
    return al_list(al_sym("imm"), n);
  } else if ((xa_be_leaf_iv_lo(av) >= lo) && (xa_be_leaf_iv_hi(av) <= hi)) {
    return al_list(al_sym("sar"));
  } else {
    return al_list(al_sym("chk-sar"), lo, hi);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_s_in_p(auto av, auto lo, auto hi) {
  return ((xa_be_leaf_iv_lo(av) >= lo) && (xa_be_leaf_iv_hi(av) <= hi));
}

[[nodiscard]] AlVal xa_be_leaf_rw_r6_raw(auto rp, auto av, auto cret) {
  const auto m63 = xa_be_leaf_iv_smax();
  const auto m31 = (xa_be_leaf_iv_pow2(int64_t{31}) - int64_t{1});
  const auto m32 = (xa_be_leaf_iv_pow2(int64_t{32}) - int64_t{1});
  const auto n31 = (int64_t{0} - xa_be_leaf_iv_pow2(int64_t{31}));
  if (al_equal(cret, "i64") || al_equal(cret, "int")) {
    if (al_eq(rp, al_sym("signed"))) {
      return al_list(al_sym("var"));
    } else if (xa_be_leaf_iv_uhi(av) <= m63) {
      return al_list(al_sym("var"));
    } else {
      return al_list(al_sym("chk-u"), m63);
    }
  } else if (al_equal(cret, "u64")) {
    if (al_eq(rp, al_sym("unsigned"))) {
      return al_list(al_sym("var"));
    } else if (xa_be_leaf_iv_lo(av) >= int64_t{0}) {
      return al_list(al_sym("var"));
    } else {
      return al_list(al_sym("chk-u"), m63);
    }
  } else if (al_equal(cret, "i32")) {
    if (al_eq(rp, al_sym("signed"))) {
      if (al_truthy(xa_be_leaf_rw_s_in_p(av, n31, m31))) {
        return al_list(al_sym("var"));
      } else {
        return al_list(al_sym("chk-s"), n31, m31);
      }
    } else if (xa_be_leaf_iv_uhi(av) <= m31) {
      return al_list(al_sym("var"));
    } else {
      return al_list(al_sym("chk-u"), m31);
    }
  } else if (al_equal(cret, "u32")) {
    if (al_truthy(al_if(al_eq(rp, al_sym("signed")), [&]() { return xa_be_leaf_rw_s_in_p(av, int64_t{0}, m32); }, [&]() { return (xa_be_leaf_iv_uhi(av) <= m32); }))) {
      return al_list(al_sym("var"));
    } else {
      return al_list(al_sym("chk-u"), m32);
    }
  } else {
    return nullptr;
  }
}

/// Fresh names `(n1 n2 ...)` from bases, threading ref: returns `(names . ref)`.
[[nodiscard]] AlVal xa_be_leaf_rw_freshes(auto ref, auto bases, auto acc) {
  if (al_is_null(bases)) {
    return al_cons(al_reverse(acc), ref);
  } else {
    const auto r = xa_be_leaf_rw_fresh(ref, al_head(bases));
    return xa_be_leaf_rw_freshes(al_tail(r), al_tail(bases), al_cons(al_head(r), acc));
  }
}

/// Instruction `(= (d ty) (op args...))`.
[[nodiscard]] AlVal xa_be_leaf_rw_mk(auto d, auto ty, auto op, auto args) {
  return xa_air_mk_inst(al_list(al_list(d, ty)), op, args, nullptr, nullptr, nullptr);
}

/// Range-check instructions on word operand x for `x in [lo, hi]` (signed view; `lo = 0` folds to one unsigned
/// compare) or unsigned `x <= hi` (lo nil): `(insts . ck-name)`, threading fresh names from base.
[[nodiscard]] AlVal xa_be_leaf_rw_chk_insts(auto ref, auto base, auto x, auto lo, auto hi) {
  const auto fr = xa_be_leaf_rw_freshes(ref, al_list(al_cat(base, "_rca"), al_cat(base, "_rck")), nullptr);
  const auto a = al_nth(int64_t{0}, al_head(fr));
  const auto ck = al_nth(int64_t{1}, al_head(fr));
  if (al_is_null(lo) || (lo == int64_t{0})) {
    return al_list(
      al_tail(fr),
      al_list(xa_be_leaf_rw_mk(ck, "b1", "l.ule", al_list(x, al_list(al_sym("imm-i"), hi)))),
      ck
    );
  } else {
    return al_list(
      al_tail(fr),
      al_list(
        xa_be_leaf_rw_mk(a, "i64", "l.sub", al_list(x, al_list(al_sym("imm-i"), lo))),
        xa_be_leaf_rw_mk(
          ck,
          "b1",
          "l.ule",
          al_list(al_list(al_sym("var"), a), al_list(al_sym("imm-i"), (hi - lo)))
        )
      ),
      ck
    );
  }
}

/// (R6) Lower the C-ABI return conversion of the reachable `ret` of block bn in that block (Section 3.4 return matrix);
/// an unproven range inserts a `PRE` range check whose failure edge enters a fresh cold `(trap "leaf_bail")` block
/// (the R0 bail block), legal only at `touched-effect == false`.
[[nodiscard]] AlVal xa_be_leaf_rw_r6(auto ref, auto bn) {
  const auto ra = xa_be_leaf_rw_an(ref);
  const auto ref1 = al_head(ra);
  const auto an = al_tail(ra);
  const auto b = xa_be_leaf_rw_blk(ref1, bn);
  const auto ta = al_if((al_truthy(b) && al_equal(xa_be_leaf_rw_top(b), "ret")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(b)); }, [&]() { return nullptr; });
  const auto v = al_if((al_truthy(ta) && al_is_null(al_tail(ta))), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
  const auto done = al_has(al_if(al_is_null(al_get(ref1, "conv")), [&]() { return AlMap{}; }, [&]() { return al_get(ref1, "conv"); }), bn);
  const auto cret = al_get(ref1, "cret");
  const auto plan = [&]() -> AlVal {
    if (al_truthy(v) && (!al_truthy(done)) && (!(al_eq(an, al_sym("fail"))))) {
      return xa_be_leaf_rw_r6_plan(xa_be_leaf_rw_ret_class(ref1, an, bn, v), cret);
    } else if (al_truthy(ta) && (!al_truthy(done)) && al_equal(cret, "void")) {
      return al_list(al_sym("imm"), int64_t{0});
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(plan)) {
    return al_sym("fail");
  } else if ((al_len(al_str(al_head(plan))) >= int64_t{3}) &&
    al_equal(al_sub(al_str(al_head(plan)), int64_t{0}, int64_t{3}), "chk") &&
    (al_has(xa_be_leaf_rw_touched(ref1), bn) ||
      al_truthy(xa_be_leaf_rw_nonpre_blk_at_p(ref1, an, bn, b)))) {
    return al_sym("fail");
  } else {
    return xa_be_leaf_rw_dirty(
      xa_be_leaf_rw_log(
        xa_be_leaf_rw_conv_add(xa_be_leaf_rw_r6_apply(ref1, bn, b, v, plan), bn),
        al_list(al_sym("r6"), bn, al_head(plan))
      )
    );
  }
}

/// Apply conversion plan to ret block bn returning v.
[[nodiscard]] AlVal xa_be_leaf_rw_r6_apply(auto ref, auto bn, auto b, auto v, auto plan) {
  const auto k = al_head(plan);
  const auto is = xa_be_leaf_rb_insts(b);
  if (al_eq(k, al_sym("imm"))) {
    return xa_be_leaf_rw_set_term(
      ref,
      bn,
      xa_air_mk_term(
        "ret",
        al_list(al_list(al_sym("imm-i"), al_nth(int64_t{1}, plan))),
        nullptr,
        nullptr
      )
    );
  } else if (al_eq(k, al_sym("var"))) {
    return ref;
  } else if (al_eq(k, al_sym("sar"))) {
    const auto fr = xa_be_leaf_rw_freshes(ref, al_list(al_cat(bn, "_rcw"), al_cat(bn, "_rcd")), nullptr);
    const auto w = al_nth(int64_t{0}, al_head(fr));
    const auto d = al_nth(int64_t{1}, al_head(fr));
    return xa_be_leaf_rw_put_blk(
      al_tail(fr),
      xa_be_leaf_rb_mk(
        bn,
        xa_be_leaf_rb_params(b),
        xa_append_fast(
          is,
          al_list(
            xa_be_leaf_rw_mk(w, "i64", "l.val.bits", al_list(al_list(al_sym("var"), v))),
            xa_be_leaf_rw_mk(
              d,
              "i64",
              "l.sar",
              al_list(al_list(al_sym("var"), w), al_list(al_sym("imm-i"), int64_t{3}))
            )
          )
        ),
        xa_air_mk_term("ret", al_list(al_list(al_sym("var"), d)), nullptr, nullptr),
        xa_be_leaf_rb_attrs(b)
      )
    );
  } else {
    return xa_be_leaf_rw_r6_chk(ref, bn, b, v, plan);
  }
}

/// Range-checked conversion: block bn ends `br ck ok bail`, `ok` returns the converted word, `bail` is cold
/// `(trap "leaf_bail")`.
[[nodiscard]] AlVal xa_be_leaf_rw_r6_chk(auto ref, auto bn, auto b, auto v, auto plan) {
  const auto sar_p = al_eq(al_head(plan), al_sym("chk-sar"));
  const auto fr = xa_be_leaf_rw_freshes(
    ref,
    al_list(
      al_cat(bn, "_rcw"),
      al_cat(bn, "_rcd"),
      al_cat(bn, "_rok"),
      al_cat(bn, "_rbail")
    ),
    nullptr
  );
  const auto w = al_nth(int64_t{0}, al_head(fr));
  const auto d = al_nth(int64_t{1}, al_head(fr));
  const auto okn = al_nth(int64_t{2}, al_head(fr));
  const auto bln = al_nth(int64_t{3}, al_head(fr));
  const auto x = al_if(al_truthy(sar_p), [&]() { return al_list(al_sym("var"), w); }, [&]() { return al_list(al_sym("var"), v); });
  const auto ci = xa_be_leaf_rw_chk_insts(
    al_tail(fr),
    bn,
    x,
    al_if(al_eq(al_head(plan), al_sym("chk-u")), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, plan); }),
    al_if(al_eq(al_head(plan), al_sym("chk-u")), [&]() { return al_nth(int64_t{1}, plan); }, [&]() { return al_nth(int64_t{2}, plan); })
  );
  const auto pre = al_if(al_truthy(sar_p), [&]() { return al_list(xa_be_leaf_rw_mk(w, "i64", "l.val.bits", al_list(al_list(al_sym("var"), v)))); }, [&]() { return nullptr; });
  const auto r1 = xa_be_leaf_rw_put_blk(
    al_nth(int64_t{0}, ci),
    xa_be_leaf_rb_mk(
      bn,
      xa_be_leaf_rb_params(b),
      xa_append_fast(xa_be_leaf_rb_insts(b), xa_append_fast(pre, al_nth(int64_t{1}, ci))),
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), al_nth(int64_t{2}, ci)),
          al_list(al_sym("blk-ref"), okn, nullptr),
          al_list(al_sym("blk-ref"), bln, nullptr)
        ),
        nullptr,
        nullptr
      ),
      xa_be_leaf_rb_attrs(b)
    )
  );
  const auto r2 = xa_be_leaf_rw_put_blk(
    r1,
    xa_be_leaf_rb_mk(
      okn,
      nullptr,
      [&]() -> AlVal {
        if (al_truthy(sar_p)) {
          return al_list(
            xa_be_leaf_rw_mk(
              d,
              "i64",
              "l.sar",
              al_list(al_list(al_sym("var"), w), al_list(al_sym("imm-i"), int64_t{3}))
            )
          );
        } else {
          return nullptr;
        }
      }(),
      xa_air_mk_term(
        "ret",
        al_list(al_if(al_truthy(sar_p), [&]() { return al_list(al_sym("var"), d); }, [&]() { return al_list(al_sym("var"), v); })),
        nullptr,
        nullptr
      ),
      nullptr
    )
  );
  const auto r3 = xa_be_leaf_rw_put_blk(
    r2,
    xa_be_leaf_rb_mk(bln, nullptr, nullptr, xa_be_leaf_rw_bail_term(), al_list("cold"))
  );
  return xa_be_leaf_rw_conv_add(
    xa_be_leaf_rw_log(
      xa_be_leaf_rw_log(
        al_put(r3, "order", xa_be_leaf_rw_splice(al_get(r3, "order"), bn, al_list(bn, okn, bln))),
        al_list(al_sym("r0"), bln, al_sym("bail"))
      ),
      al_list(al_sym("r6ok"), okn)
    ),
    okn
  );
}

/// Mark ret block bn converted.
[[nodiscard]] AlVal xa_be_leaf_rw_conv_add(auto ref, auto bn) {
  return al_put(ref, "conv", al_put(al_if(al_is_null(al_get(ref, "conv")), [&]() { return AlMap{}; }, [&]() { return al_get(ref, "conv"); }), bn, true));
}

/// Ret blocks of ref, in order.
[[nodiscard]] AlVal xa_be_leaf_rw_ret_blks(auto ref, auto ns) {
  return xa_be_leaf_rw_ret_blks_acc(ref, ns, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_ret_blks_acc(auto ref, auto ns, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else if (al_equal(xa_be_leaf_rw_top(xa_be_leaf_rw_blk(ref, al_head(ns))), "ret")) {
    return xa_be_leaf_rw_ret_blks_acc(ref, al_tail(ns), al_cons(al_head(ns), acc));
  } else {
    return xa_be_leaf_rw_ret_blks_acc(ref, al_tail(ns), acc);
  }
}

/// True when the ret operand of block bn has the uniform type ty.
[[nodiscard]] AlVal xa_be_leaf_rw_ret_ty_ok_p(auto ref, auto bn, auto ty) {
  const auto ta = xa_air_term_args(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, bn)));
  const auto o = al_if(al_is_pair(ta), [&]() { return al_head(ta); }, [&]() { return nullptr; });
  return al_and(
    al_is_pair(ta),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_tail(ta)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            if (al_is_pair(o) && al_eq(al_head(o), al_sym("imm-i"))) {
              return al_equal(ty, "i64");
            } else if (al_truthy(xa_be_leaf_rw_vname(o))) {
              return al_equal(xa_be_leaf_rw_ty(ref, xa_be_leaf_rw_vname(o)), ty);
            } else {
              return nullptr;
            }
          }();
        }
      );
    }
  );
}

/// (R6, final) Once every reachable `ret` is converted, the function return type becomes the uniform type.
[[nodiscard]] AlVal xa_be_leaf_rw_r6_final(auto ref) {
  const auto ty = xa_be_leaf_rw_uniform_ret(al_get(ref, "cret"));
  const auto rb = xa_be_leaf_rw_ret_blks(ref, al_get(ref, "order"));
  const auto conv = al_if(al_is_null(al_get(ref, "conv")), [&]() { return AlMap{}; }, [&]() { return al_get(ref, "conv"); });
  if (al_is_pair(rb) && al_truthy(xa_be_leaf_rw_all_conv_p(ref, rb, conv, ty))) {
    return xa_be_leaf_rw_dirty(
      xa_be_leaf_rw_log(
        al_put(ref, "rets", al_list(ty)),
        al_list(al_sym("r6"), al_sym("final"), ty)
      )
    );
  } else {
    return al_sym("fail");
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_all_conv_p(auto ref, auto rb, auto conv, auto ty) {
  if (al_is_null(rb)) {
    return true;
  } else if (al_has(conv, al_head(rb)) && al_truthy(xa_be_leaf_rw_ret_ty_ok_p(ref, al_head(rb), ty))) {
    return xa_be_leaf_rw_all_conv_p(ref, al_tail(rb), conv, ty);
  } else {
    return nullptr;
  }
}

/// Instruction attrs without keys ks.
[[nodiscard]] AlVal xa_be_leaf_rw_attrs_rm(auto as, auto ks) {
  return xa_be_leaf_rw_attrs_rm_acc(as, ks, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_attrs_rm_acc(auto as, auto ks, auto acc) {
  if (al_is_null(as)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(as)) && al_truthy(al_member(al_str(al_head(al_head(as))), ks))) {
    return xa_be_leaf_rw_attrs_rm_acc(al_tail(as), ks, acc);
  } else if (al_truthy(al_member(al_str(al_head(as)), ks))) {
    return xa_be_leaf_rw_attrs_rm_acc(al_tail(as), ks, acc);
  } else {
    return xa_be_leaf_rw_attrs_rm_acc(al_tail(as), ks, al_cons(al_head(as), acc));
  }
}

/// Flip an integer compare opcode when swapping operands `(imm op x) -> (x op' imm)`.
[[nodiscard]] AlVal xa_be_leaf_rw_swap_cmp(auto op) {
  if (al_equal(op, "l.eq")) {
    return "l.eq";
  } else if (al_equal(op, "l.ne")) {
    return "l.ne";
  } else if (al_equal(op, "l.lt")) {
    return "l.gt";
  } else if (al_equal(op, "l.le")) {
    return "l.ge";
  } else if (al_equal(op, "l.gt")) {
    return "l.lt";
  } else if (al_equal(op, "l.ge")) {
    return "l.le";
  } else if (al_equal(op, "l.ult")) {
    return "l.ugt";
  } else if (al_equal(op, "l.ule")) {
    return "l.uge";
  } else if (al_equal(op, "l.ugt")) {
    return "l.ult";
  } else if (al_equal(op, "l.uge")) {
    return "l.ule";
  } else {
    return "";
  }
}

/// Branch slot (`1` true edge, `2` false edge, or nil) of `(op x (imm-i k))` that proves 64-bit `x != 0`, restricted
/// to immediate bounds lowered directly by x86-64 `cmp r, i32` / `test r, r` and AArch64 `cmp-i`/`cmn-i`/`cbz`/`tbz`.
/// For `l.ne`/`l.eq` against 0, matches full-width zero tests; for ordered compares against small signed 32-bit
/// immediates, matches exact sign/range proofs (`x > c >= 0`, `x >= c >= 1`, `x < c <= 0`, `x <= c <= -1`, `u(x) > u`,
/// `u(x) >= u >= 1`) that both MIR verifiers independently re-verify on the final post-peephole machine stream.
[[nodiscard]] AlVal xa_be_leaf_rw_w2_slot(auto op, auto k) {
  const auto w = xa_be_leaf_iv_word(k);
  const auto s = al_head(w);
  const auto u = al_tail(w);
  const auto i32_p = ((s >= int64_t{-2147483648}) && (s <= int64_t{2147483647}));
  if (al_equal(op, "l.ne") && (u == int64_t{0})) {
    return int64_t{1};
  } else if (al_equal(op, "l.eq") && (u == int64_t{0})) {
    return int64_t{2};
  } else if (!al_truthy(i32_p)) {
    return nullptr;
  } else if (al_equal(op, "l.gt") && (s >= int64_t{0})) {
    return int64_t{1};
  } else if (al_equal(op, "l.gt") && (s <= int64_t{-1})) {
    return int64_t{2};
  } else if (al_equal(op, "l.le") && (s >= int64_t{0})) {
    return int64_t{2};
  } else if (al_equal(op, "l.le") && (s <= int64_t{-1})) {
    return int64_t{1};
  } else if (al_equal(op, "l.ge") && (s >= int64_t{1})) {
    return int64_t{1};
  } else if (al_equal(op, "l.ge") && (s <= int64_t{0})) {
    return int64_t{2};
  } else if (al_equal(op, "l.lt") && (s <= int64_t{0})) {
    return int64_t{1};
  } else if (al_equal(op, "l.lt") && (s >= int64_t{1})) {
    return int64_t{2};
  } else if (al_equal(op, "l.ugt")) {
    return int64_t{1};
  } else if (al_equal(op, "l.ule")) {
    return int64_t{2};
  } else if (al_equal(op, "l.uge") && (u >= int64_t{1})) {
    return int64_t{1};
  } else if (al_equal(op, "l.ult") && (u >= int64_t{1})) {
    return int64_t{2};
  } else {
    return nullptr;
  }
}

/// Extract `(x-name . nz-slot)` from a 64-bit compare instruction ci against an immediate proving `x != 0`, or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_w2_cmp(auto ci) {
  const auto op = al_if(al_truthy(ci), [&]() { return xa_be_leaf_rw_op(ci); }, [&]() { return ""; });
  const auto as = al_if(al_truthy(ci), [&]() { return xa_air_inst_args(ci); }, [&]() { return nullptr; });
  const auto a0 = al_if(al_is_pair(as), [&]() { return al_head(as); }, [&]() { return nullptr; });
  const auto a1 = al_if((al_is_pair(as) && al_is_pair(al_tail(as))), [&]() { return al_nth(int64_t{1}, as); }, [&]() { return nullptr; });
  if (al_truthy(xa_be_leaf_rw_vname(a0)) &&
    al_is_pair(a1) &&
    al_eq(al_head(a1), al_sym("imm-i")) &&
    al_is_int(al_nth(int64_t{1}, a1))) {
    const auto sl = xa_be_leaf_rw_w2_slot(op, al_nth(int64_t{1}, a1));
    if (al_truthy(sl)) {
      return al_cons(xa_be_leaf_rw_vname(a0), sl);
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_be_leaf_rw_vname(a1)) &&
    al_is_pair(a0) &&
    al_eq(al_head(a0), al_sym("imm-i")) &&
    al_is_int(al_nth(int64_t{1}, a0))) {
    const auto sl = xa_be_leaf_rw_w2_slot(xa_be_leaf_rw_swap_cmp(op), al_nth(int64_t{1}, a0));
    if (al_truthy(sl)) {
      return al_cons(xa_be_leaf_rw_vname(a1), sl);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// W2 witness of divisor dv at block dbn: a surviving nonzero compare (`l.ne`/`l.eq` 0, or ordered nonzero compare
/// `l.gt`/`l.le`/`l.ge`/`l.lt`/`l.ugt`/`l.ule`/`l.uge`/`l.ult` against a signed 32-bit immediate) on a word congruent
/// to dv itself, or on a word w with `Z(w)` and `dv = (l.sar w' 3)` (w, w' congruent), whose nonzero-edge target has
/// that single incoming reference and dominates dbn. Returns `('w2 . sar-p)` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_w2(auto ref, auto an, auto dbn, auto dv) {
  return xa_be_leaf_rw_w2_ns(ref, an, dbn, dv, al_get(ref, "order"));
}

[[nodiscard]] AlVal xa_be_leaf_rw_w2_ns(auto ref, auto an, auto dbn, auto dv, auto ns) {
  if (al_is_null(ns)) {
    return nullptr;
  } else {
    const auto r = xa_be_leaf_rw_w2_at(ref, an, dbn, dv, al_head(ns));
    if (al_truthy(r)) {
      return r;
    } else {
      return xa_be_leaf_rw_w2_ns(ref, an, dbn, dv, al_tail(ns));
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_w2_at(auto ref, auto an, auto dbn, auto dv, auto tn) {
  const auto b = xa_be_leaf_rw_blk(ref, tn);
  const auto ta = al_if(al_equal(xa_be_leaf_rw_top(b), "br"), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(b)); }, [&]() { return nullptr; });
  const auto ci = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_dinst(ref, xa_be_leaf_rw_vname(al_head(ta))); }, [&]() { return nullptr; });
  const auto cm = xa_be_leaf_rw_w2_cmp(ci);
  const auto x = al_if(al_truthy(cm), [&]() { return al_head(cm); }, [&]() { return nullptr; });
  const auto sl = al_if(al_truthy(cm), [&]() { return al_tail(cm); }, [&]() { return nullptr; });
  const auto nz = al_if(al_truthy(sl), [&]() { return al_nth(int64_t{1}, al_nth(sl, ta)); }, [&]() { return nullptr; });
  const auto cfg = al_if(al_eq(an, al_sym("fail")), [&]() { return nullptr; }, [&]() { return al_get(an, "cfg"); });
  const auto dir_p = al_and(
    x,
    [&]() -> AlVal {
      return al_and(
        cfg,
        [&]() -> AlVal {
          return (al_equal(x, dv) || al_equal(xa_be_leaf_iv_ckey(cfg, x), xa_be_leaf_iv_ckey(cfg, dv)));
        }
      );
    }
  );
  const auto si = al_if(al_truthy(dir_p), [&]() { return nullptr; }, [&]() { return xa_be_leaf_rw_dop(ref, dv, "l.sar"); });
  const auto sar_p = al_and(
    x,
    [&]() -> AlVal {
      return al_and(
        cfg,
        [&]() -> AlVal {
          return al_and(
            si,
            [&]() -> AlVal {
              return al_and(
                xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, int64_t{1}), int64_t{3}),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, int64_t{0})),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(xa_be_leaf_iv_ckey(cfg, x), xa_be_leaf_iv_ckey(cfg, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, int64_t{0})))),
                        [&]() -> AlVal {
                          return xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, tn, al_list(al_sym("var"), x)));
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
  if (al_truthy(nz) &&
    al_truthy(cfg) &&
    (al_truthy(dir_p) || al_truthy(sar_p)) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, nz, tn, sl)) &&
    al_truthy(xa_be_leaf_iv_bidx(an, nz)) &&
    al_truthy(xa_be_leaf_iv_bidx(an, dbn)) &&
    al_truthy(xa_be_leaf_iv_dom_p(
      al_get(an, "idom"),
      xa_be_leaf_iv_bidx(an, nz),
      xa_be_leaf_iv_bidx(an, dbn)
    ))) {
    return al_cons(al_sym("w2"), sar_p);
  } else {
    return nullptr;
  }
}

/// Index of candidate W2 nonzero-branch witnesses `ckey(x) -> list of (tn nz-bidx x sl)` under analysis an:
/// walks `order` checking `single-entry-p` (constant for 0/1 pred at this two-edge `br` site; in general `refs-to`
/// avoids an `order` scan for 0/1 distinct pred while inspecting terminator edges, and scans `order` on multi-pred joins).
[[nodiscard]] AlVal xa_be_leaf_rw_w2_index(auto ref, auto an) {
  if (al_eq(an, al_sym("fail"))) {
    return AlMap{};
  } else {
    return xa_be_leaf_rw_w2i_ns(ref, an, al_get(an, "cfg"), al_get(ref, "order"), AlMap{});
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_w2i_ns(auto ref, auto an, auto cfg, auto ns, auto wm) {
  if (al_is_null(ns)) {
    return wm;
  } else {
    const auto tn = al_head(ns);
    const auto b = xa_be_leaf_rw_blk(ref, tn);
    const auto ta = al_if((al_truthy(b) && al_equal(xa_be_leaf_rw_top(b), "br")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(b)); }, [&]() { return nullptr; });
    const auto ci = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_dinst(ref, xa_be_leaf_rw_vname(al_head(ta))); }, [&]() { return nullptr; });
    const auto cm = xa_be_leaf_rw_w2_cmp(ci);
    const auto x = al_if(al_truthy(cm), [&]() { return al_head(cm); }, [&]() { return nullptr; });
    const auto sl = al_if(al_truthy(cm), [&]() { return al_tail(cm); }, [&]() { return nullptr; });
    const auto nz = al_if(al_truthy(sl), [&]() { return al_nth(int64_t{1}, al_nth(sl, ta)); }, [&]() { return nullptr; });
    const auto nzbi = al_if((al_truthy(nz) && al_truthy(xa_be_leaf_rw_single_entry_p(ref, nz, tn, sl))), [&]() { return xa_be_leaf_iv_bidx(an, nz); }, [&]() { return nullptr; });
    if (al_truthy(nzbi)) {
      const auto k = xa_be_leaf_iv_ckey(cfg, x);
      const auto e = al_list(tn, nzbi, x, sl);
      const auto wm1 = al_put(wm, k, al_cons(e, al_if(al_has(wm, k), [&]() { return al_get(wm, k); }, [&]() { return nullptr; })));
      return xa_be_leaf_rw_w2i_ns(ref, an, cfg, al_tail(ns), wm1);
    } else {
      return xa_be_leaf_rw_w2i_ns(ref, an, cfg, al_tail(ns), wm);
    }
  }
}

/// Indexed W2 lookup for divisor dv at block dbn via `wm` (walks `idom` in `xa-be-leaf-iv-dom-p` per candidate): returns `('w2 . sar-p)` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_w2_wm(auto ref, auto an, auto wm, auto dbn, auto dv) {
  const auto dbi = al_if(al_eq(an, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_leaf_iv_bidx(an, dbn); });
  if (al_is_null(dbi)) {
    return nullptr;
  } else {
    const auto cfg = al_get(an, "cfg");
    const auto idom = al_get(an, "idom");
    const auto dk = xa_be_leaf_iv_ckey(cfg, dv);
    const auto d_hit = al_if(al_has(wm, dk), [&]() { return xa_be_leaf_rw_w2i_hit(an, idom, dbi, al_get(wm, dk), nullptr); }, [&]() { return nullptr; });
    if (al_truthy(d_hit)) {
      return al_cons(al_sym("w2"), nullptr);
    } else {
      const auto si = xa_be_leaf_rw_dop(ref, dv, "l.sar");
      const auto v0 = [&]() -> AlVal {
        if (al_truthy(si) &&
          al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, int64_t{1}), int64_t{3}))) {
          return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, int64_t{0}));
        } else {
          return nullptr;
        }
      }();
      const auto sk = al_if(al_truthy(v0), [&]() { return xa_be_leaf_iv_ckey(cfg, v0); }, [&]() { return nullptr; });
      if (al_truthy(sk) &&
        al_has(wm, sk) &&
        al_truthy(xa_be_leaf_rw_w2i_hit(an, idom, dbi, al_get(wm, sk), true))) {
        return al_cons(al_sym("w2"), true);
      } else {
        return nullptr;
      }
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_w2i_hit(auto an, auto idom, auto dbi, auto es, auto need_z) {
  if (al_is_null(es)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto e = al_head(es);
    return al_and(
      xa_be_leaf_iv_dom_p(idom, al_nth(int64_t{1}, e), dbi),
      [&]() -> AlVal {
        return al_or(
          (!al_truthy(need_z)),
          [&]() -> AlVal {
            return xa_be_leaf_iv_z(
              xa_be_leaf_rw_av(
                an,
                al_nth(int64_t{0}, e),
                al_list(al_sym("var"), al_nth(int64_t{2}, e))
              )
            );
          }
        );
      }
    );
  }())) {
    return al_nth(int64_t{0}, al_head(es));
  } else {
    return xa_be_leaf_rw_w2i_hit(an, idom, dbi, al_tail(es), need_z);
  }
}

/// Return the SOLE W2 witness block name `tn` for divisor dv at block dbn via `wm` (walks `idom` per candidate), or nil when 0 or >= 2.
[[nodiscard]] AlVal xa_be_leaf_rw_w2_sole_wm(auto ref, auto an, auto wm, auto dbn, auto dv) {
  const auto dbi = al_if(al_eq(an, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_leaf_iv_bidx(an, dbn); });
  if (al_is_null(dbi)) {
    return nullptr;
  } else {
    const auto cfg = al_get(an, "cfg");
    const auto idom = al_get(an, "idom");
    const auto dk = xa_be_leaf_iv_ckey(cfg, dv);
    const auto acc1 = al_if(al_has(wm, dk), [&]() { return xa_be_leaf_rw_w2i_collect(an, idom, dbi, al_get(wm, dk), nullptr, nullptr); }, [&]() { return nullptr; });
    if (al_is_pair(acc1) && al_is_pair(al_tail(acc1))) {
      return nullptr;
    } else {
      const auto si = xa_be_leaf_rw_dop(ref, dv, "l.sar");
      const auto v0 = [&]() -> AlVal {
        if (al_truthy(si) &&
          al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, int64_t{1}), int64_t{3}))) {
          return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, int64_t{0}));
        } else {
          return nullptr;
        }
      }();
      const auto sk = al_if(al_truthy(v0), [&]() { return xa_be_leaf_iv_ckey(cfg, v0); }, [&]() { return nullptr; });
      const auto acc2 = al_if((al_truthy(sk) && al_has(wm, sk)), [&]() { return xa_be_leaf_rw_w2i_collect(an, idom, dbi, al_get(wm, sk), true, acc1); }, [&]() { return acc1; });
      if (al_is_pair(acc2) && al_is_null(al_tail(acc2))) {
        return al_head(acc2);
      } else {
        return nullptr;
      }
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_w2i_collect(auto an, auto idom, auto dbi, auto es, auto need_z, auto acc) {
  if (al_is_null(es) || (al_is_pair(acc) && al_is_pair(al_tail(acc)))) {
    return acc;
  } else if (al_truthy([&]() -> AlVal {
    const auto e = al_head(es);
    return al_and(
      (!(al_truthy(al_member(al_nth(int64_t{0}, e), acc)))),
      [&]() -> AlVal {
        return al_and(
          xa_be_leaf_iv_dom_p(idom, al_nth(int64_t{1}, e), dbi),
          [&]() -> AlVal {
            return al_or(
              (!al_truthy(need_z)),
              [&]() -> AlVal {
                return xa_be_leaf_iv_z(
                  xa_be_leaf_rw_av(
                    an,
                    al_nth(int64_t{0}, e),
                    al_list(al_sym("var"), al_nth(int64_t{2}, e))
                  )
                );
              }
            );
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_rw_w2i_collect(
      an,
      idom,
      dbi,
      al_tail(es),
      need_z,
      al_cons(al_nth(int64_t{0}, al_head(es)), acc)
    );
  } else {
    return xa_be_leaf_rw_w2i_collect(an, idom, dbi, al_tail(es), need_z, acc);
  }
}

/// Indexed W1/W2 divisor witness derivation using precomputed `wm`.
[[nodiscard]] AlVal xa_be_leaf_rw_div_wit_wm(auto ref, auto an, auto wm, auto dbn, auto i) {
  const auto op = al_if(al_truthy(i), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
  if (!(al_truthy(i) &&
    al_truthy(xa_be_x64_leaf_in_p(op, sexp("l.sdiv", "l.srem", "l.udiv", "l.urem"))) &&
    al_equal(xa_be_leaf_rw_dty(i), "i64"))) {
    return nullptr;
  } else {
    const auto dvo = xa_be_leaf_rw_arg(i, int64_t{1});
    const auto w1 = (al_is_pair(dvo) &&
      al_eq(al_head(dvo), al_sym("imm-i")) &&
      al_is_int(al_nth(int64_t{1}, dvo)) &&
      (!(al_tail(xa_be_leaf_iv_word(al_nth(int64_t{1}, dvo))) == int64_t{0})));
    if (al_truthy(w1)) {
      return al_cons(al_sym("w1"), al_tail(xa_be_leaf_iv_word(al_nth(int64_t{1}, dvo))));
    } else if ((!(al_eq(an, al_sym("fail")))) && al_truthy(xa_be_leaf_rw_vname(dvo))) {
      return xa_be_leaf_rw_w2_wm(
        ref,
        an,
        wm,
        dbn,
        xa_be_leaf_rw_alias_src(ref, xa_be_leaf_rw_vname(dvo), int64_t{8})
      );
    } else {
      return nullptr;
    }
  }
}

/// Shared W1/W2 divisor witness derivation for a 64-bit integer division instruction `i` in block `dbn` of `ref`:
/// returns `('w1 . u)` (u nonzero normalized word), `('w2 . sar-p)`, or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_div_wit(auto ref, auto an, auto dbn, auto i) {
  const auto op = al_if(al_truthy(i), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
  if (!(al_truthy(i) &&
    al_truthy(xa_be_x64_leaf_in_p(op, sexp("l.sdiv", "l.srem", "l.udiv", "l.urem"))) &&
    al_equal(xa_be_leaf_rw_dty(i), "i64"))) {
    return nullptr;
  } else {
    const auto dvo = xa_be_leaf_rw_arg(i, int64_t{1});
    const auto w1 = (al_is_pair(dvo) &&
      al_eq(al_head(dvo), al_sym("imm-i")) &&
      al_is_int(al_nth(int64_t{1}, dvo)) &&
      (!(al_tail(xa_be_leaf_iv_word(al_nth(int64_t{1}, dvo))) == int64_t{0})));
    if (al_truthy(w1)) {
      return al_cons(al_sym("w1"), al_tail(xa_be_leaf_iv_word(al_nth(int64_t{1}, dvo))));
    } else if ((!(al_eq(an, al_sym("fail")))) && al_truthy(xa_be_leaf_rw_vname(dvo))) {
      return xa_be_leaf_rw_w2(
        ref,
        an,
        dbn,
        xa_be_leaf_rw_alias_src(ref, xa_be_leaf_rw_vname(dvo), int64_t{8})
      );
    } else {
      return nullptr;
    }
  }
}

/// The divisor value itself through single-source block parameters (a non-entry parameter every incoming reference
/// of which passes the same SSA value is that value).
[[nodiscard]] AlVal xa_be_leaf_rw_alias_src(auto ref, auto nm, auto fuel) {
  const auto d = xa_be_leaf_rw_def(ref, nm);
  const auto src = [&]() -> AlVal {
    if (al_truthy(d) &&
      al_eq(al_tail(d), al_sym("param")) &&
      (!(al_equal(al_head(d), al_head(al_get(ref, "order"))))) &&
      (fuel > int64_t{0})) {
      return xa_be_leaf_rw_single_src(
        xa_be_leaf_rw_refs_to(ref, al_head(d)),
        xa_be_leaf_rw_pidx(
          xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, al_head(d))),
          nm,
          int64_t{0}
        ),
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(src)) {
    return xa_be_leaf_rw_alias_src(ref, src, al_fx_sub(fuel, int64_t{1}));
  } else {
    return nm;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_single_src(auto rs, auto j, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else if (al_truthy([&]() -> AlVal {
    const auto a = xa_be_leaf_rw_vname(al_nth(j, al_nth(int64_t{2}, al_head(rs))));
    return al_and(a, [&]() -> AlVal { return (al_is_null(acc) || al_equal(a, acc)); });
  }())) {
    return xa_be_leaf_rw_single_src(
      al_tail(rs),
      j,
      xa_be_leaf_rw_vname(al_nth(j, al_nth(int64_t{2}, al_head(rs))))
    );
  } else {
    return nullptr;
  }
}

/// (R9) Strip every `"u32"` attribute from division dn and attach `(attr nz t)` only with a re-derived full-width
/// witness (inherited `"nz"` is never trusted). Records the witness for the MIR verifier: `('w1 . u)` with u the
/// normalized nonzero divisor word, or `('w2 . sar-p)`.
[[nodiscard]] AlVal xa_be_leaf_rw_r9(auto ref, auto dn) {
  const auto ra = xa_be_leaf_rw_an(ref);
  const auto ref1 = al_head(ra);
  const auto an = al_tail(ra);
  const auto d = xa_be_leaf_rw_def(ref1, dn);
  const auto i = al_if((al_truthy(d) && (!(al_eq(al_tail(d), al_sym("param"))))), [&]() { return al_tail(d); }, [&]() { return nullptr; });
  const auto op = al_if(al_truthy(i), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
  if (al_is_null(i) ||
    (!(al_truthy(xa_be_x64_leaf_in_p(op, sexp("l.sdiv", "l.srem", "l.udiv", "l.urem"))))) ||
    (!(al_equal(xa_be_leaf_rw_dty(i), "i64")))) {
    return al_sym("fail");
  } else {
    const auto wit = xa_be_leaf_rw_div_wit(ref1, an, al_head(d), i);
    const auto as = xa_be_leaf_rw_attrs_rm(xa_air_inst_attrs(i), al_list("u32", "nz"));
    const auto ni = xa_air_mk_inst(
      xa_air_inst_dsts(i),
      xa_air_inst_op(i),
      xa_air_inst_args(i),
      xa_air_inst_facts(i),
      xa_air_inst_src(i),
      al_if(al_truthy(wit), [&]() { return xa_append_fast(as, al_list(al_list("nz", true))); }, [&]() { return as; })
    );
    return xa_be_leaf_rw_log(
      al_put(xa_be_leaf_rw_repl_inst(ref1, al_head(d), i, ni), "nz", al_put(al_if(al_is_null(al_get(ref1, "nz")), [&]() { return AlMap{}; }, [&]() { return al_get(ref1, "nz"); }), dn, al_if(al_truthy(wit), [&]() { return wit; }, [&]() { return al_sym("none"); }))),
      al_list(
        al_sym("r9"),
        dn,
        al_if(al_truthy(wit), [&]() { return al_head(wit); }, [&]() { return al_sym("none"); })
      )
    );
  }
}

