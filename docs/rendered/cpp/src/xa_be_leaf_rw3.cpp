// [Alien pure view (cpp) | 180 fns, 0 structs | 0 effectful]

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
[[nodiscard]] AlVal xa_be_leaf_rw_iga_ns(auto ref, auto ns, auto w, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_cold_scan(auto ref, auto is, auto r, auto call, auto rb, auto ne);
[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_fc_scan(auto is, auto r, auto w, auto k8, auto found);
[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_all_ns(auto ref, auto ns, auto r, auto w, auto signed_p, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_at_anyw_p(auto ref, auto hn, auto r, auto cbn, auto signed_p);
[[nodiscard]] AlVal xa_be_leaf_rw_r3_closure_t(auto ref, auto pset, auto r, auto ss, auto gs, auto ws, auto ts, auto eqs, auto signed_p);
[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_tags(auto eqs, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_rp_all(auto m, auto ns, auto v);
[[nodiscard]] AlVal xa_be_leaf_rw_fold_guards(auto ref, auto gs);
[[nodiscard]] AlVal xa_be_leaf_rw_r3_apply(auto ref, auto jn, auto m, auto r, auto w);
[[nodiscard]] AlVal xa_be_leaf_rw_r3_chain(auto ref, auto fits, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r3w_i64(auto ref, auto an, auto jn, auto sbn, auto cn);
[[nodiscard]] AlVal xa_be_leaf_rw_r3w_u64be(auto ref, auto an, auto jn, auto sbn, auto ca, auto cb0);
[[nodiscard]] AlVal xa_be_leaf_rw_r3w_tag_br(auto ref, auto ffo, auto vn);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_boxes_is(auto ref, auto is, auto m);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_grow_ns(auto ref, auto bm, auto ns, auto cm);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_grow_is(auto ref, auto bm, auto is, auto cm);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_grow_ps(auto ref, auto bm, auto ps, auto j, auto rs, auto cm);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_args_ok_p(auto ref, auto cm, auto bm, auto rs, auto j);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_lt0_cold_p(auto ref, auto cis, auto cta, auto v);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_find_wd(auto is, auto dn);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_arms(auto ref, auto fn, auto fb, auto cn, auto jn, auto v, auto dn, auto dk);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_hop(auto ref, auto fn, auto fb, auto cn, auto jn, auto v, auto dn, auto dk, auto trail, auto fuel);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_fchain(auto ref, auto fn, auto fb, auto cn, auto c2, auto jn, auto v, auto dn, auto dk, auto trail, auto fuel);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_cold(auto ref, auto cb, auto v);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_fast_ok_p(auto is, auto srem_nm);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_mask_p(auto ref, auto mn, auto rem, auto bu, auto dn, auto dk);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_immk_p(auto ref, auto o, auto dk);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_shlk_q(auto ref, auto qd, auto dk);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_gm_strip_sgn(auto ref, auto o0, auto o1, auto au);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_fast_eq(auto ref, auto arg0, auto v, auto dn, auto dk);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_keep(auto ref, auto an, auto bm, auto cm, auto ks, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_prod_ok_p(auto ref, auto bm, auto cm, auto v);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_uses_ok_p(auto ref, auto an, auto bm, auto cm, auto v, auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_w_ok_p(auto ref, auto an, auto v, auto w, auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_sar_ok_p(auto ref, auto an, auto v, auto bn);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_mod_blk_p(auto ref, auto an, auto v, auto bn, auto cur, auto fuel);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_lt_ok_p(auto ref, auto v, auto bn);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_tag_ok_p(auto ref, auto an, auto v, auto w, auto tn);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_tag_ss_p(auto ref, auto an, auto v, auto w, auto tn, auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_eq0_brs_p(auto ref, auto an, auto v, auto w, auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_eq6_brs_p(auto ref, auto w, auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_or_mod_p(auto ref, auto an, auto v, auto ov);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_cons_v(auto ref, auto an, auto v);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_words(auto ss, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_guards(auto ref, auto ws, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_guard_has_p(auto gs, auto hn);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_lt0s(auto ref, auto v, auto ns);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_mods(auto ref, auto an, auto v, auto ns);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_mods_sw(auto m);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_bare_unbox(auto ref, auto v, auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_wtags(auto ref, auto ws, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_wt_sites(auto ss, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_eops(auto ref, auto cm, auto bm, auto os, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_eargs(auto ref, auto cm, auto bm, auto as, auto ps, auto acc);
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
[[nodiscard]] AlVal xa_be_leaf_rw_freshes(auto ref, auto bases, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_mk(auto d, auto ty, auto op, auto args);
[[nodiscard]] AlVal xa_be_leaf_rw_r6_apply(auto ref, auto bn, auto b, auto v, auto plan);
[[nodiscard]] AlVal xa_be_leaf_rw_r6_chk(auto ref, auto bn, auto b, auto v, auto plan);
[[nodiscard]] AlVal xa_be_leaf_rw_conv_add(auto ref, auto bn);
[[nodiscard]] AlVal xa_be_leaf_rw_ret_blks_acc(auto ref, auto ns, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_all_conv_p(auto ref, auto rb, auto conv, auto ty);
[[nodiscard]] AlVal xa_be_leaf_rw_attrs_rm_acc(auto as, auto ks, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_w2(auto ref, auto an, auto dbn, auto dv);
[[nodiscard]] AlVal xa_be_leaf_rw_w2_ns(auto ref, auto an, auto dbn, auto dv, auto ns);
[[nodiscard]] AlVal xa_be_leaf_rw_w2_at(auto ref, auto an, auto dbn, auto dv, auto tn);
[[nodiscard]] AlVal xa_be_leaf_rw_w2i_ns(auto ref, auto an, auto cfg, auto ns, auto wm);
[[nodiscard]] AlVal xa_be_leaf_rw_w2i_hit(auto an, auto idom, auto dbi, auto es, auto need_z);
[[nodiscard]] AlVal xa_be_leaf_rw_w2i_collect(auto an, auto idom, auto dbi, auto es, auto need_z, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_alias_src(auto ref, auto nm, auto fuel);
[[nodiscard]] AlVal xa_be_leaf_rw_single_src(auto rs, auto j, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r9g_w2_doms_sar_p(auto ref, auto an, auto sbi, auto dbn, auto dv0);
[[nodiscard]] AlVal xa_be_leaf_rw_r9g_w2ds_ns(auto ref, auto an, auto sbi, auto dbn, auto dv0, auto ns);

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

/// Collect EVERY `int` type guard on word w across ref's blocks (unlike `int-guard` which stops at the first).
[[nodiscard]] AlVal xa_be_leaf_rw_int_guards_all(auto ref, auto w) {
  return xa_be_leaf_rw_iga_ns(ref, al_get(ref, "order"), w, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_iga_ns(auto ref, auto ns, auto w, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    const auto m = xa_be_leaf_rw_int_guard_at(ref, al_head(ns), w);
    return xa_be_leaf_rw_iga_ns(
      ref,
      al_tail(ns),
      w,
      al_if(al_truthy(m), [&]() { return al_cons(m, acc); }, [&]() { return acc; })
    );
  }
}

/// Exact constant operand key for R3-eq false-arm equivalence: `('imm . k)` for `(imm-i k)` or `(h.const (imm-i k))`,
/// `'nil` for `(h.const (imm-nil))`, else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_const(auto ref, auto o) {
  if (al_is_pair(o) && al_eq(al_head(o), al_sym("imm-i")) && al_is_int(al_nth(int64_t{1}, o))) {
    return al_cons(al_sym("imm"), al_nth(int64_t{1}, o));
  } else if (al_truthy(xa_be_leaf_rw_vname(o))) {
    const auto hi = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(o), "h.const");
    const auto a0 = al_if(al_truthy(hi), [&]() { return xa_be_leaf_rw_arg(hi, int64_t{0}); }, [&]() { return nullptr; });
    if (al_is_pair(a0) &&
      al_eq(al_head(a0), al_sym("imm-i")) &&
      al_is_int(al_nth(int64_t{1}, a0)) &&
      al_truthy(xa_be_leaf_iv_fix_p(al_nth(int64_t{1}, a0)))) {
      return al_cons(al_sym("imm"), al_nth(int64_t{1}, a0));
    } else if (al_is_pair(a0) && al_eq(al_head(a0), al_sym("imm-nil"))) {
      return nullptr;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Match the `rt_b_num_eq` cold arm `cb` of an R3-eq diamond on carrier `r`: returns `(k ne-nm)` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_cold(auto ref, auto cb, auto r, auto signed_p) {
  const auto hit = xa_be_leaf_rw_r3eq_cold_scan(ref, xa_be_leaf_rb_insts(cb), r, nullptr, nullptr, nullptr);
  if (al_is_null(hit) || al_eq(hit, al_sym("fail"))) {
    return nullptr;
  } else {
    const auto k = al_nth(int64_t{0}, hit);
    const auto ne = al_nth(int64_t{1}, hit);
    if (al_is_int(k) &&
      al_truthy(xa_be_leaf_iv_fix_p(k)) &&
      (al_truthy(signed_p) || (k >= int64_t{0})) &&
      al_truthy(ne)) {
      return al_list(k, ne);
    } else {
      return nullptr;
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_cold_scan(auto ref, auto is, auto r, auto call, auto rb, auto ne) {
  if (al_is_null(is)) {
    if (al_truthy(call) && al_truthy(rb) && al_truthy(ne)) {
      return al_list(al_head(call), ne);
    } else {
      return nullptr;
    }
  } else {
    const auto i = al_head(is);
    const auto op = xa_be_leaf_rw_op(i);
    const auto rs = xa_be_leaf_rw_rt_sym(i);
    if (al_is_null(call) &&
      al_equal(rs, "rt_b_num_eq") &&
      (xa_list_len(xa_air_inst_args(i)) == int64_t{3})) {
      const auto a1 = xa_be_leaf_rw_arg(i, int64_t{1});
      const auto a2 = xa_be_leaf_rw_arg(i, int64_t{2});
      const auto ko = [&]() -> AlVal {
        if (al_truthy(xa_be_leaf_rw_var_p(a1, r))) {
          return a2;
        } else if (al_truthy(xa_be_leaf_rw_var_p(a2, r))) {
          return a1;
        } else {
          return nullptr;
        }
      }();
      const auto kc = al_if(al_truthy(ko), [&]() { return xa_be_leaf_rw_r3eq_const(ref, ko); }, [&]() { return nullptr; });
      if (al_is_pair(kc) && al_eq(al_head(kc), al_sym("imm"))) {
        return xa_be_leaf_rw_r3eq_cold_scan(
          ref,
          al_tail(is),
          r,
          al_cons(al_tail(kc), xa_be_leaf_rw_d0(i)),
          rb,
          ne
        );
      } else {
        return al_sym("fail");
      }
    } else if (!al_truthy(xa_be_leaf_rw_pure_p(i))) {
      return al_sym("fail");
    } else if (al_truthy(call) &&
      al_is_null(rb) &&
      al_equal(op, "l.val.bits") &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), al_tail(call)))) {
      return xa_be_leaf_rw_r3eq_cold_scan(ref, al_tail(is), r, call, xa_be_leaf_rw_d0(i), ne);
    } else if (al_truthy(rb) &&
      al_is_null(ne) &&
      al_equal(op, "l.ne") &&
      ((al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), rb)) &&
          al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{7}))) ||
        (al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{1}), rb)) &&
          al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{0}), int64_t{7}))))) {
      return xa_be_leaf_rw_r3eq_cold_scan(ref, al_tail(is), r, call, rb, xa_be_leaf_rw_d0(i));
    } else {
      return xa_be_leaf_rw_r3eq_cold_scan(ref, al_tail(is), r, call, rb, ne);
    }
  }
}

/// Match `cmp = (l.eq w (imm-i 8*k))` (either order) in fast arm `fb` with NO other reads of `w` or `r`: returns `cmp-ins` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_fast_cmp([[maybe_unused]] auto ref, auto fb, auto r, auto w, auto k) {
  const auto hit = xa_be_leaf_rw_r3eq_fc_scan(xa_be_leaf_rb_insts(fb), r, w, (int64_t{8} * k), nullptr);
  if (al_truthy(hit) &&
    (!(al_eq(hit, al_sym("fail")))) &&
    (xa_be_leaf_rw_count_ops(xa_air_term_args(xa_be_leaf_rb_term(fb)), r, int64_t{0}) == int64_t{0}) &&
    (xa_be_leaf_rw_count_ops(xa_air_term_args(xa_be_leaf_rb_term(fb)), w, int64_t{0}) == int64_t{0})) {
    return hit;
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_fc_scan(auto is, auto r, auto w, auto k8, auto found) {
  if (al_is_null(is)) {
    return found;
  } else {
    const auto i = al_head(is);
    const auto op = xa_be_leaf_rw_op(i);
    const auto as = xa_air_inst_args(i);
    if (!al_truthy(xa_be_leaf_rw_pure_p(i))) {
      return al_sym("fail");
    } else if (al_is_null(found) &&
      al_equal(op, "l.eq") &&
      (xa_list_len(as) == int64_t{2}) &&
      ((al_truthy(xa_be_leaf_rw_var_p(al_head(as), w)) &&
          al_truthy(xa_be_leaf_rw_imm_p(al_nth(int64_t{1}, as), k8))) ||
        (al_truthy(xa_be_leaf_rw_var_p(al_nth(int64_t{1}, as), w)) &&
          al_truthy(xa_be_leaf_rw_imm_p(al_head(as), k8))))) {
      return xa_be_leaf_rw_r3eq_fc_scan(al_tail(is), r, w, k8, i);
    } else if ((xa_be_leaf_rw_count_ops(as, r, int64_t{0}) > int64_t{0}) ||
      (xa_be_leaf_rw_count_ops(as, w, int64_t{0}) > int64_t{0})) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_r3eq_fc_scan(al_tail(is), r, w, k8, found);
    }
  }
}

/// Unwrap optional `(l.fix.word (l.shl sel 3))` around a `l.select` return value for R3-eq `"ret"` arm matching.
[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_ret_sel(auto ref, auto o) {
  const auto vn = xa_be_leaf_rw_vname(o);
  const auto i0 = al_if(al_truthy(vn), [&]() { return xa_be_leaf_rw_dinst(ref, vn); }, [&]() { return nullptr; });
  if (al_is_null(i0)) {
    return nullptr;
  } else if (al_equal(xa_be_leaf_rw_op(i0), "l.select")) {
    return i0;
  } else if (al_equal(xa_be_leaf_rw_op(i0), "l.fix.word")) {
    const auto s1 = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i0, int64_t{0})), "l.shl");
    const auto v2 = [&]() -> AlVal {
      if (al_truthy(s1) &&
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(s1, int64_t{1}), int64_t{3}))) {
        return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(s1, int64_t{0}));
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(v2)) {
      return xa_be_leaf_rw_dop(ref, v2, "l.select");
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Verify false-case equivalence between fast arm `fb` (condition `fc`) and cold arm `cb` (condition `cc`).
[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_false_eq_p(auto ref, auto fb, auto fc, auto cb, auto cc) {
  const auto ft = xa_be_leaf_rw_top(fb);
  const auto ct = xa_be_leaf_rw_top(cb);
  const auto fta = xa_air_term_args(xa_be_leaf_rb_term(fb));
  const auto cta = xa_air_term_args(xa_be_leaf_rb_term(cb));
  if (al_equal(ft, "br") &&
    al_equal(ct, "br") &&
    al_truthy(xa_be_leaf_rw_var_p(al_head(fta), fc)) &&
    al_truthy(xa_be_leaf_rw_var_p(al_head(cta), cc)) &&
    al_equal(al_nth(int64_t{2}, fta), al_nth(int64_t{2}, cta))) {
    return true;
  } else if (al_equal(ft, "jump") &&
    al_equal(ct, "jump") &&
    al_is_pair(fta) &&
    al_is_pair(cta) &&
    al_equal(al_nth(int64_t{1}, al_head(fta)), al_nth(int64_t{1}, al_head(cta))) &&
    (xa_list_len(al_nth(int64_t{2}, al_head(fta))) == int64_t{1}) &&
    (xa_list_len(al_nth(int64_t{2}, al_head(cta))) == int64_t{1})) {
    const auto sf = xa_be_leaf_rw_r3eq_ret_sel(ref, al_head(al_nth(int64_t{2}, al_head(fta))));
    const auto sc = xa_be_leaf_rw_r3eq_ret_sel(ref, al_head(al_nth(int64_t{2}, al_head(cta))));
    const auto fv = al_if((al_truthy(sf) && al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(sf, int64_t{0}), fc))), [&]() { return xa_be_leaf_rw_r3eq_const(ref, xa_be_leaf_rw_arg(sf, int64_t{2})); }, [&]() { return nullptr; });
    const auto cv = al_if((al_truthy(sc) && al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(sc, int64_t{0}), cc))), [&]() { return xa_be_leaf_rw_r3eq_const(ref, xa_be_leaf_rw_arg(sc, int64_t{2})); }, [&]() { return nullptr; });
    return ((!al_is_null(fv)) && al_equal(fv, cv));
  } else if (al_equal(ft, "ret") &&
    al_equal(ct, "ret") &&
    al_is_pair(fta) &&
    al_is_pair(cta) &&
    al_is_null(al_tail(fta)) &&
    al_is_null(al_tail(cta))) {
    const auto sf = xa_be_leaf_rw_r3eq_ret_sel(ref, al_head(fta));
    const auto sc = xa_be_leaf_rw_r3eq_ret_sel(ref, al_head(cta));
    const auto fv = al_if((al_truthy(sf) && al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(sf, int64_t{0}), fc))), [&]() { return xa_be_leaf_rw_r3eq_const(ref, xa_be_leaf_rw_arg(sf, int64_t{2})); }, [&]() { return nullptr; });
    const auto cv = al_if((al_truthy(sc) && al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(sc, int64_t{0}), cc))), [&]() { return xa_be_leaf_rw_r3eq_const(ref, xa_be_leaf_rw_arg(sc, int64_t{2})); }, [&]() { return nullptr; });
    return ((!al_is_null(fv)) && al_equal(fv, cv));
  } else {
    return nullptr;
  }
}

/// Match a tag-guarded fixnum-constant equality diamond headed by `hn` on wide-read carrier `r` (word `w`):
/// returns `(hn fn cn n1 tr cmp-ins k tn c0 g1)` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_at(auto ref, auto hn, auto r, auto w, auto signed_p) {
  const auto h = xa_be_leaf_rw_blk(ref, hn);
  const auto ta = al_if((al_truthy(h) && al_equal(xa_be_leaf_rw_top(h), "br")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(h)); }, [&]() { return nullptr; });
  const auto c0 = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
  const auto ci = xa_be_leaf_rw_dop(ref, c0, "l.eq");
  const auto tn = [&]() -> AlVal {
    if (al_truthy(ci) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, int64_t{1}), int64_t{0}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  const auto ti = xa_be_leaf_rw_dop(ref, tn, "l.and");
  const auto fn = [&]() -> AlVal {
    if (al_truthy(ti) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, int64_t{1}), int64_t{7})) &&
      al_truthy(xa_be_leaf_rw_word_eq_p(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, int64_t{0})), w))) {
      return al_nth(int64_t{1}, al_nth(int64_t{1}, ta));
    } else {
      return nullptr;
    }
  }();
  const auto n1c = al_if(al_truthy(fn), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{2}, ta)); }, [&]() { return nullptr; });
  const auto fb = al_if(al_truthy(fn), [&]() { return xa_be_leaf_rw_blk(ref, fn); }, [&]() { return nullptr; });
  const auto nb = al_if(al_truthy(n1c), [&]() { return xa_be_leaf_rw_blk(ref, n1c); }, [&]() { return nullptr; });
  if (!(al_truthy(fb) &&
    al_truthy(nb) &&
    (!(al_equal(fn, n1c))) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta))) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, fn, hn, int64_t{1})) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, n1c, hn, int64_t{2})))) {
    return nullptr;
  } else {
    const auto direct_cold = xa_be_leaf_rw_cold_p(nb);
    const auto nta = al_if(((!al_truthy(direct_cold)) && al_equal(xa_be_leaf_rw_top(nb), "br")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(nb)); }, [&]() { return nullptr; });
    const auto g1 = al_if(al_truthy(nta), [&]() { return xa_be_leaf_rw_vname(al_head(nta)); }, [&]() { return nullptr; });
    const auto g1i = xa_be_leaf_rw_dop(ref, g1, "l.eq");
    const auto n1_ok = al_and(
      (!al_truthy(direct_cold)),
      [&]() -> AlVal {
        return al_and(
          g1i,
          [&]() -> AlVal {
            return al_and(
              xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(g1i, int64_t{0}), tn),
              [&]() -> AlVal {
                return al_and(
                  xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(g1i, int64_t{1}), int64_t{6}),
                  [&]() -> AlVal {
                    return (al_equal(xa_be_leaf_rb_insts(nb), al_list(g1i)) &&
                      (xa_be_leaf_rw_nuses(ref, g1) == int64_t{1}) &&
                      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, nta))) &&
                      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, nta))));
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto cn = [&]() -> AlVal {
      if (al_truthy(direct_cold)) {
        return n1c;
      } else if (al_truthy(n1_ok)) {
        return al_nth(int64_t{1}, al_nth(int64_t{1}, nta));
      } else {
        return nullptr;
      }
    }();
    const auto tr = al_if(al_truthy(n1_ok), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{2}, nta)); }, [&]() { return nullptr; });
    const auto cb = al_if(al_truthy(cn), [&]() { return xa_be_leaf_rw_blk(ref, cn); }, [&]() { return nullptr; });
    const auto trb = al_if(al_truthy(tr), [&]() { return xa_be_leaf_rw_blk(ref, tr); }, [&]() { return nullptr; });
    const auto tr_ok = al_or(
      direct_cold,
      [&]() -> AlVal {
        return al_and(
          trb,
          [&]() -> AlVal {
            return al_and(
              xa_be_leaf_rw_cold_p(trb),
              [&]() -> AlVal {
                return al_and(
                  al_is_null(xa_be_leaf_rb_insts(trb)),
                  [&]() -> AlVal {
                    return al_and(
                      xa_be_leaf_rw_type_trap_p(xa_be_leaf_rb_term(trb)),
                      [&]() -> AlVal {
                        return al_and(
                          xa_be_leaf_rw_single_entry_p(ref, tr, n1c, int64_t{2}),
                          [&]() -> AlVal {
                            return xa_be_leaf_rw_single_entry_p(ref, cn, n1c, int64_t{1});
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
    const auto cm = [&]() -> AlVal {
      if (al_truthy(cb) &&
        al_truthy(tr_ok) &&
        al_truthy(xa_be_leaf_rw_cold_p(cb)) &&
        al_truthy(xa_be_leaf_rw_local_defs_p(ref, cb))) {
        return xa_be_leaf_rw_r3eq_cold(ref, cb, r, signed_p);
      } else {
        return nullptr;
      }
    }();
    const auto cmp = al_if(al_truthy(cm), [&]() { return xa_be_leaf_rw_r3eq_fast_cmp(ref, fb, r, w, al_nth(int64_t{0}, cm)); }, [&]() { return nullptr; });
    if (al_truthy(cmp) &&
      al_truthy(xa_be_leaf_rw_r3eq_false_eq_p(
        ref,
        fb,
        xa_be_leaf_rw_d0(cmp),
        cb,
        al_nth(int64_t{1}, cm)
      ))) {
      return al_list(
        hn,
        fn,
        cn,
        al_if(al_truthy(direct_cold), [&]() { return nullptr; }, [&]() { return n1c; }),
        tr,
        cmp,
        al_nth(int64_t{0}, cm),
        tn,
        c0,
        g1
      );
    } else {
      return nullptr;
    }
  }
}

/// Collect all matched R3-eq diamonds on `(r, w)` across ref's blocks.
[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_all(auto ref, auto r, auto w, auto signed_p) {
  return xa_be_leaf_rw_r3eq_all_ns(ref, al_get(ref, "order"), r, w, signed_p, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_all_ns(auto ref, auto ns, auto r, auto w, auto signed_p, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    const auto m = xa_be_leaf_rw_r3eq_at(ref, al_head(ns), r, w, signed_p);
    return xa_be_leaf_rw_r3eq_all_ns(
      ref,
      al_tail(ns),
      r,
      w,
      signed_p,
      al_if(al_truthy(m), [&]() { return al_cons(m, acc); }, [&]() { return acc; })
    );
  }
}

/// True when cold block `cbn` is the cold arm of a matched R3-eq diamond on `r`.
[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_cold_p(auto ref, auto cbn, auto r, auto signed_p) {
  const auto prs = xa_be_leaf_rw_refs_to(ref, cbn);
  return al_and(
    al_is_pair(prs),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_tail(prs)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto p0 = al_nth(int64_t{0}, al_head(prs));
            const auto prs2 = xa_be_leaf_rw_refs_to(ref, p0);
            return al_or(
              xa_be_leaf_rw_r3eq_at_anyw_p(ref, p0, r, cbn, signed_p),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(prs2),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_null(al_tail(prs2)),
                      [&]() -> AlVal {
                        return xa_be_leaf_rw_r3eq_at_anyw_p(ref, al_nth(int64_t{0}, al_head(prs2)), r, cbn, signed_p);
                      }
                    );
                  }
                );
              }
            );
          }();
        }
      );
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_at_anyw_p(auto ref, auto hn, auto r, auto cbn, auto signed_p) {
  const auto h = xa_be_leaf_rw_blk(ref, hn);
  const auto ta = al_if((al_truthy(h) && al_equal(xa_be_leaf_rw_top(h), "br")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(h)); }, [&]() { return nullptr; });
  const auto c0 = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
  const auto ci = xa_be_leaf_rw_dop(ref, c0, "l.eq");
  const auto tn = [&]() -> AlVal {
    if (al_truthy(ci) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, int64_t{1}), int64_t{0}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  const auto ti = xa_be_leaf_rw_dop(ref, tn, "l.and");
  const auto w = [&]() -> AlVal {
    if (al_truthy(ti) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, int64_t{1}), int64_t{7}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  const auto m = al_if((al_truthy(w) && al_truthy(xa_be_leaf_rw_word_of_p(ref, w, r))), [&]() { return xa_be_leaf_rw_r3eq_at(ref, hn, r, w, signed_p); }, [&]() { return nullptr; });
  return al_and(m, [&]() -> AlVal { return al_equal(al_nth(int64_t{2}, m), cbn); });
}

/// Apply all matched R3-eq diamonds `(hn fn cn n1 tr cmp k tn c0 g1)` using raw loaded word `raw-w`.
[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_apply_all(auto ref, auto eqs, auto raw_w) {
  if (al_is_null(eqs)) {
    return ref;
  } else {
    const auto e = al_head(eqs);
    const auto hn = al_nth(int64_t{0}, e);
    const auto fn = al_nth(int64_t{1}, e);
    const auto cn = al_nth(int64_t{2}, e);
    const auto n1 = al_nth(int64_t{3}, e);
    const auto tr = al_nth(int64_t{4}, e);
    const auto cmp = al_nth(int64_t{5}, e);
    const auto k = al_nth(int64_t{6}, e);
    const auto dead = xa_append_fast(
      al_list(cn),
      al_if(al_truthy(n1), [&]() { return al_list(n1, tr); }, [&]() { return nullptr; })
    );
    const auto r1 = [&]() -> AlVal {
      if (al_truthy(xa_be_leaf_rw_blk(ref, hn))) {
        const auto ni = xa_air_mk_inst(
          xa_air_inst_dsts(cmp),
          "l.eq",
          al_list(al_list(al_sym("var"), raw_w), al_list(al_sym("imm-i"), k)),
          xa_air_inst_facts(cmp),
          xa_air_inst_src(cmp),
          xa_air_inst_attrs(cmp)
        );
        const auto ra = xa_be_leaf_rw_repl_inst(ref, fn, cmp, ni);
        const auto rb = xa_be_leaf_rw_set_term(
          ra,
          hn,
          xa_air_mk_term(
            "jump",
            al_list(al_list(al_sym("blk-ref"), fn, nullptr)),
            nullptr,
            nullptr
          )
        );
        return xa_be_leaf_rw_prune(xa_be_leaf_rw_rm_blks(rb, dead));
      } else {
        return ref;
      }
    }();
    return xa_be_leaf_rw_r3eq_apply_all(r1, al_tail(eqs), raw_w);
  }
}

/// Classify the reads of the join parameter r: `ret`, edge arguments into pass-through parameters, the exact
/// `-> int` return-guard exemption, R3-eq fixnum-constant equality diamonds, an R4 diamond head, or the cold
/// `rt_w1d_val_to_low_u64` arm of an R4 diamond. Returns `(guards words tags eqs)` or 'fail.
[[nodiscard]] AlVal xa_be_leaf_rw_r3_closure(auto ref, auto pset, auto r, auto ss, auto gs, auto ws) {
  return xa_be_leaf_rw_r3_closure_t(ref, pset, r, ss, gs, ws, nullptr, nullptr, true);
}

[[nodiscard]] AlVal xa_be_leaf_rw_r3_closure_t(auto ref, auto pset, auto r, auto ss, auto gs, auto ws, auto ts, auto eqs, auto signed_p) {
  if (al_is_null(ss)) {
    return al_list(gs, ws, ts, eqs);
  } else {
    const auto s = al_head(ss);
    const auto i = al_nth(int64_t{2}, s);
    if (al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, r, pset))) {
      return xa_be_leaf_rw_r3_closure_t(ref, pset, r, al_tail(ss), gs, ws, ts, eqs, signed_p);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("term")) && al_equal(al_str(xa_air_term_op(i)), "ret")) {
      return xa_be_leaf_rw_r3_closure_t(ref, pset, r, al_tail(ss), gs, ws, ts, eqs, signed_p);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("inst")) &&
      al_equal(xa_be_leaf_rw_op(i), "call.rt") &&
      al_equal(xa_be_leaf_rw_rt_sym(i), "rt_w1d_val_to_low_u64")) {
      return xa_be_leaf_rw_r3_closure_t(ref, pset, r, al_tail(ss), gs, ws, ts, eqs, signed_p);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("inst")) &&
      al_equal(xa_be_leaf_rw_op(i), "call.rt") &&
      al_equal(xa_be_leaf_rw_rt_sym(i), "rt_b_num_eq") &&
      al_truthy(xa_be_leaf_rw_r3eq_cold_p(ref, al_nth(int64_t{0}, s), r, signed_p))) {
      return xa_be_leaf_rw_r3_closure_t(ref, pset, r, al_tail(ss), gs, ws, ts, eqs, signed_p);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("inst")) &&
      al_equal(xa_be_leaf_rw_op(i), "l.val.bits")) {
      const auto w = xa_be_leaf_rw_d0(i);
      const auto gs1 = xa_be_leaf_rw_int_guards_all(ref, w);
      const auto eqs1 = xa_be_leaf_rw_r3eq_all(ref, r, w, signed_p);
      const auto wt = xa_be_leaf_rw_u64_w(ref, w, xa_be_leaf_rw_sites(ref, w), nullptr);
      if (al_is_null(gs1) && al_is_null(eqs1) && al_eq(wt, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_rw_r3_closure_t(
          ref,
          pset,
          r,
          al_tail(ss),
          xa_append_fast(gs1, gs),
          al_cons(w, ws),
          xa_append_fast(
            al_if(al_eq(wt, al_sym("fail")), [&]() { return nullptr; }, [&]() { return wt; }),
            xa_append_fast(xa_be_leaf_rw_r3eq_tags(eqs1, nullptr), ts)
          ),
          xa_append_fast(eqs1, eqs),
          signed_p
        );
      }
    } else {
      return al_sym("fail");
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r3eq_tags(auto eqs, auto acc) {
  if (al_is_null(eqs)) {
    return acc;
  } else {
    return xa_be_leaf_rw_r3eq_tags(al_tail(eqs), al_cons(al_nth(int64_t{7}, al_head(eqs)), acc));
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
    const auto signed_p = al_equal(al_nth(int64_t{3}, m), "rt_ffi_read_i64");
    const auto pset = al_if(al_truthy(r), [&]() { return xa_be_leaf_rw_pass_closure(ref1, al_list(r)); }, [&]() { return nullptr; });
    const auto cl = [&]() -> AlVal {
      if (al_truthy(r) && al_truthy(xa_be_leaf_rw_r3_safe_p(ref1, an, m))) {
        return xa_be_leaf_rw_r3_closure_t(
          ref1,
          pset,
          r,
          xa_be_leaf_rw_sites(ref1, r),
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          signed_p
        );
      } else {
        return al_sym("fail");
      }
    }();
    if (al_eq(cl, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      const auto w = al_nth(int64_t{4}, m);
      const auto r0 = xa_be_leaf_rw_r3eq_apply_all(ref1, al_nth(int64_t{3}, cl), w);
      const auto r1 = xa_be_leaf_rw_fold_guards(r0, al_nth(int64_t{0}, cl));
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
              (al_truthy(signed_p) ? al_sym("signed") : al_sym("unsigned"))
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
    const auto g = al_head(gs);
    return xa_be_leaf_rw_fold_guards(
      [&]() -> AlVal {
        if (al_truthy(xa_be_leaf_rw_blk(ref, al_nth(int64_t{0}, g))) &&
          al_truthy(xa_be_leaf_rw_blk(ref, al_nth(int64_t{1}, g)))) {
          return xa_be_leaf_rw_guard_fold_keep(ref, g);
        } else {
          return ref;
        }
      }(),
      al_tail(gs)
    );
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
/// return r (sort `i64-raw`, `rp = unsigned`), declining if r already carries conflicting `'signed` provenance.
[[nodiscard]] AlVal xa_be_leaf_rw_r5(auto ref, auto bn) {
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  const auto ta = al_if((al_truthy(b) && al_equal(xa_be_leaf_rw_top(b), "ret")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(b)); }, [&]() { return nullptr; });
  const auto v = al_if((al_truthy(ta) && al_is_null(al_tail(ta))), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
  const auto ci = al_if(al_truthy(v), [&]() { return xa_be_leaf_rw_dinst(ref, v); }, [&]() { return nullptr; });
  const auto x = [&]() -> AlVal {
    if (al_truthy(ci) &&
      al_equal(al_get(ref, "cret"), "u64") &&
      al_equal(xa_be_leaf_rw_rt_sym(ci), "rt_w1d_u64_to_val") &&
      (xa_list_len(xa_air_inst_args(ci)) == int64_t{2}) &&
      (xa_be_leaf_rw_nuses(ref, v) == int64_t{1})) {
      return xa_be_leaf_rw_arg(ci, int64_t{1});
    } else {
      return nullptr;
    }
  }();
  const auto xn = al_if(al_truthy(x), [&]() { return xa_be_leaf_rw_vname(x); }, [&]() { return nullptr; });
  const auto rp = al_get(ref, "rp");
  if (al_is_null(xn) || (al_has(rp, xn) && (!(al_eq(al_get(rp, xn), al_sym("unsigned")))))) {
    return al_sym("fail");
  } else {
    return xa_be_leaf_rw_dirty(
      xa_be_leaf_rw_log(
        al_put(xa_be_leaf_rw_del_def(
          xa_be_leaf_rw_set_term(ref, bn, xa_air_mk_term("ret", al_list(x), nullptr, nullptr)),
          v,
          al_sym("r5")
        ), "rp", al_put(rp, xn, al_sym("unsigned"))),
        al_list(al_sym("r5"), bn)
      )
    );
  }
}

/// (R5u) Interval-proved fixnum lowering of `(= (dn val) (call.rt (sym rt_w1d_u64_to_val|rt_u64_to_val) x))`:
/// when `U(x) <= 2^60 - 1`, the fast path ALWAYS returns `(l.fix.word (l.shl x 3))` (or `(h.const (i u))` for an
/// immediate operand) without allocating (`rt_w1d_i64_to_val` stays hot per Section 3.4 / Test #5).
[[nodiscard]] AlVal xa_be_leaf_rw_u64_box_sym_p(auto s) {
  return (al_equal(s, "rt_w1d_u64_to_val") || al_equal(s, "rt_u64_to_val"));
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u(auto ref, auto dn) {
  const auto d = xa_be_leaf_rw_def(ref, dn);
  const auto ci = al_if((al_truthy(d) && (!(al_eq(al_tail(d), al_sym("param"))))), [&]() { return al_tail(d); }, [&]() { return nullptr; });
  const auto xo = [&]() -> AlVal {
    if (al_truthy(ci) &&
      al_truthy(xa_be_leaf_rw_u64_box_sym_p(xa_be_leaf_rw_rt_sym(ci))) &&
      (xa_list_len(xa_air_inst_args(ci)) == int64_t{2})) {
      return xa_be_leaf_rw_arg(ci, int64_t{1});
    } else {
      return nullptr;
    }
  }();
  const auto xn = al_if(al_truthy(xo), [&]() { return xa_be_leaf_rw_vname(xo); }, [&]() { return nullptr; });
  const auto imm_u = [&]() -> AlVal {
    if (al_truthy(xo) &&
      al_is_pair(xo) &&
      al_eq(al_head(xo), al_sym("imm-i")) &&
      al_is_int(al_nth(int64_t{1}, xo))) {
      return al_tail(xa_be_leaf_iv_word(al_nth(int64_t{1}, xo)));
    } else {
      return nullptr;
    }
  }();
  if ((!al_is_null(imm_u)) && (imm_u <= int64_t{1152921504606846975LL})) {
    const auto r1 = xa_be_leaf_rw_repl_inst(
      ref,
      al_head(d),
      ci,
      xa_be_leaf_rw_mk(dn, "val", "h.const", al_list(al_list(al_sym("imm-i"), imm_u)))
    );
    return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r1, al_list(al_sym("r5u"), al_head(d), dn, "call.rt")));
  } else if (!(al_truthy(xn) && al_equal(xa_be_leaf_rw_ty(ref, xn), "i64"))) {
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

/// Non-negative fixnum constant operand `(h.const (i k))` with `0 <= k <= 2^60 - 1` -> `(imm-i k)`, else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_u64_const(auto ref, auto n) {
  const auto i = xa_be_leaf_rw_dop(ref, n, "h.const");
  const auto a0 = al_if((al_truthy(i) && al_equal(xa_be_leaf_rw_dty(i), "val")), [&]() { return xa_be_leaf_rw_arg(i, int64_t{0}); }, [&]() { return nullptr; });
  if (al_is_pair(a0) &&
    al_eq(al_head(a0), al_sym("imm-i")) &&
    al_is_int(al_nth(int64_t{1}, a0)) &&
    (al_nth(int64_t{1}, a0) >= int64_t{0}) &&
    (al_nth(int64_t{1}, a0) <= int64_t{1152921504606846975LL})) {
    return al_list(al_sym("imm-i"), al_nth(int64_t{1}, a0));
  } else {
    return nullptr;
  }
}

/// Collect all fresh `u64` box calls `dn = (call.rt rt_w1d_u64_to_val|rt_u64_to_val xo)` into map `dn -> xo`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_boxes(auto ref, auto ns, auto m) {
  if (al_is_null(ns)) {
    return m;
  } else {
    return xa_be_leaf_rw_r5u64_boxes(
      ref,
      al_tail(ns),
      xa_be_leaf_rw_r5u64_boxes_is(
        ref,
        xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns))),
        m
      )
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_boxes_is(auto ref, auto is, auto m) {
  if (al_is_null(is)) {
    return m;
  } else {
    const auto i = al_head(is);
    const auto xo = [&]() -> AlVal {
      if (al_truthy(xa_be_leaf_rw_u64_box_sym_p(xa_be_leaf_rw_rt_sym(i))) &&
        al_equal(xa_be_leaf_rw_dty(i), "val") &&
        (xa_list_len(xa_air_inst_args(i)) == int64_t{2})) {
        return xa_be_leaf_rw_arg(i, int64_t{1});
      } else {
        return nullptr;
      }
    }();
    const auto ok = al_and(
      xo,
      [&]() -> AlVal {
        return al_and(
          xa_be_leaf_rw_vname(xo),
          [&]() -> AlVal {
            return al_equal(xa_be_leaf_rw_ty(ref, xa_be_leaf_rw_vname(xo)), "i64");
          }
        );
      }
    );
    return xa_be_leaf_rw_r5u64_boxes_is(
      ref,
      al_tail(is),
      al_if(al_truthy(ok), [&]() { return al_put(m, xa_be_leaf_rw_d0(i), xo); }, [&]() { return m; })
    );
  }
}

/// Canonical raw `i64` operand of an admitted `u64` value relative to network `cm` and box map `bm`, or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_op(auto ref, auto cm, auto bm, auto o) {
  const auto n = xa_be_leaf_rw_vname(o);
  if (al_is_null(n)) {
    return nullptr;
  } else if (al_has(cm, n) && al_has(bm, n)) {
    return al_get(bm, n);
  } else if (al_has(cm, n)) {
    return o;
  } else {
    return xa_be_leaf_rw_u64_const(ref, n);
  }
}

/// Grow candidate `u64` network `cm` from boxes `bm`: adds `val` `l.select`s and non-entry `val` block params whose
/// every incoming value is in `cm` or a non-negative fixnum constant.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_seed(auto ks, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    return xa_be_leaf_rw_r5u64_seed(al_tail(ks), al_put(m, al_head(ks), al_sym("box")));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_grow(auto ref, auto bm, auto cm) {
  const auto cm1 = xa_be_leaf_rw_r5u64_grow_ns(ref, bm, al_get(ref, "order"), cm);
  if (al_len(cm1) == al_len(cm)) {
    return cm;
  } else {
    return xa_be_leaf_rw_r5u64_grow(ref, bm, cm1);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_grow_ns(auto ref, auto bm, auto ns, auto cm) {
  if (al_is_null(ns)) {
    return cm;
  } else {
    const auto bn = al_head(ns);
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    const auto c1 = xa_be_leaf_rw_r5u64_grow_is(ref, bm, xa_be_leaf_rb_insts(b), cm);
    const auto c2 = [&]() -> AlVal {
      if (al_equal(bn, al_head(al_get(ref, "order")))) {
        return c1;
      } else {
        return xa_be_leaf_rw_r5u64_grow_ps(
          ref,
          bm,
          xa_be_leaf_rb_params(b),
          int64_t{0},
          xa_be_leaf_rw_refs_to(ref, bn),
          c1
        );
      }
    }();
    return xa_be_leaf_rw_r5u64_grow_ns(ref, bm, al_tail(ns), c2);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_grow_is(auto ref, auto bm, auto is, auto cm) {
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
                  xa_be_leaf_rw_r5u64_op(ref, cm, bm, xa_be_leaf_rw_arg(i, int64_t{1})),
                  [&]() -> AlVal {
                    return xa_be_leaf_rw_r5u64_op(ref, cm, bm, xa_be_leaf_rw_arg(i, int64_t{2}));
                  }
                );
              }
            );
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_rw_r5u64_grow_is(
      ref,
      bm,
      al_tail(is),
      al_put(cm, xa_be_leaf_rw_d0(al_head(is)), al_sym("sel"))
    );
  } else {
    return xa_be_leaf_rw_r5u64_grow_is(ref, bm, al_tail(is), cm);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_grow_ps(auto ref, auto bm, auto ps, auto j, auto rs, auto cm) {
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
                    return xa_be_leaf_rw_r5u64_args_ok_p(ref, cm, bm, rs, j);
                  }
                );
              }
            );
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_rw_r5u64_grow_ps(
      ref,
      bm,
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      rs,
      al_put(cm, al_head(al_head(ps)), al_sym("param"))
    );
  } else {
    return xa_be_leaf_rw_r5u64_grow_ps(ref, bm, al_tail(ps), al_fx_add(j, int64_t{1}), rs, cm);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_args_ok_p(auto ref, auto cm, auto bm, auto rs, auto j) {
  if (al_is_null(rs)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_r5u64_op(ref, cm, bm, al_nth(j, al_nth(int64_t{2}, al_head(rs)))))) {
    return xa_be_leaf_rw_r5u64_args_ok_p(ref, cm, bm, al_tail(rs), j);
  } else {
    return nullptr;
  }
}

/// Match unsigned `< 0` comparison diamond headed by `hn` on `u64` carrier `v`: returns `(F C F_ref c tt w)` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_u64_lt0_match(auto ref, auto hn, auto v) {
  const auto h = xa_be_leaf_rw_blk(ref, hn);
  const auto ta = al_if((al_truthy(h) && al_equal(xa_be_leaf_rw_top(h), "br")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(h)); }, [&]() { return nullptr; });
  const auto c = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
  const auto ci = xa_be_leaf_rw_dop(ref, c, "l.eq");
  const auto tt = [&]() -> AlVal {
    if (al_truthy(ci) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, int64_t{1}), int64_t{0}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  const auto ti = xa_be_leaf_rw_dop(ref, tt, "l.and");
  const auto w = [&]() -> AlVal {
    if (al_truthy(ti) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, int64_t{1}), int64_t{7}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  const auto fn = al_if(al_truthy(ta), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{1}, ta)); }, [&]() { return nullptr; });
  const auto cn = al_if(al_truthy(ta), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{2}, ta)); }, [&]() { return nullptr; });
  const auto fb = al_if(al_truthy(fn), [&]() { return xa_be_leaf_rw_blk(ref, fn); }, [&]() { return nullptr; });
  const auto cb = al_if(al_truthy(cn), [&]() { return xa_be_leaf_rw_blk(ref, cn); }, [&]() { return nullptr; });
  if (!(al_truthy(w) &&
    al_truthy(xa_be_leaf_rw_word_of_p(ref, w, v)) &&
    al_truthy(fb) &&
    al_truthy(cb) &&
    (!(al_equal(fn, cn))) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta))) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, fn, hn, int64_t{1})) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, cn, hn, int64_t{2})) &&
    al_truthy(xa_be_leaf_rw_cold_p(cb)) &&
    al_truthy(xa_be_leaf_rw_local_defs_p(ref, fb)) &&
    al_truthy(xa_be_leaf_rw_local_defs_p(ref, cb)) &&
    al_equal(xa_be_leaf_rw_top(fb), "br") &&
    al_equal(xa_be_leaf_rw_top(cb), "br"))) {
    return nullptr;
  } else {
    const auto fis = xa_be_leaf_rb_insts(fb);
    const auto fta = xa_air_term_args(xa_be_leaf_rb_term(fb));
    const auto cis = xa_be_leaf_rb_insts(cb);
    const auto cta = xa_air_term_args(xa_be_leaf_rb_term(cb));
    const auto f_ok = al_and(
      al_is_pair(fis),
      [&]() -> AlVal {
        return al_and(
          al_is_null(al_tail(fis)),
          [&]() -> AlVal {
            return al_and(
              al_equal(xa_be_leaf_rw_op(al_head(fis)), "l.lt"),
              [&]() -> AlVal {
                return al_and(
                  xa_be_leaf_rw_word_of_p(
                    ref,
                    xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_head(fis), int64_t{0})),
                    v
                  ),
                  [&]() -> AlVal {
                    return al_and(
                      xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_head(fis), int64_t{1}), int64_t{0}),
                      [&]() -> AlVal {
                        return xa_be_leaf_rw_var_p(al_head(fta), xa_be_leaf_rw_d0(al_head(fis)));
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
    const auto c_ok = al_and(
      f_ok,
      [&]() -> AlVal {
        return al_and(
          al_equal(al_nth(int64_t{1}, fta), al_nth(int64_t{1}, cta)),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_nth(int64_t{2}, fta), al_nth(int64_t{2}, cta)),
              [&]() -> AlVal {
                return xa_be_leaf_rw_u64_lt0_cold_p(ref, cis, cta, v);
              }
            );
          }
        );
      }
    );
    if (al_truthy(c_ok)) {
      return al_list(fn, cn, al_nth(int64_t{2}, fta), c, tt, w);
    } else {
      return nullptr;
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_u64_lt0_cold_p(auto ref, auto cis, auto cta, auto v) {
  const auto n = xa_list_len(cis);
  const auto i0 = [&]() -> AlVal {
    if (n == int64_t{3}) {
      return al_nth(int64_t{0}, cis);
    } else if (n == int64_t{4}) {
      return al_nth(int64_t{1}, cis);
    } else {
      return nullptr;
    }
  }();
  const auto i1 = [&]() -> AlVal {
    if (n == int64_t{3}) {
      return al_nth(int64_t{1}, cis);
    } else if (n == int64_t{4}) {
      return al_nth(int64_t{2}, cis);
    } else {
      return nullptr;
    }
  }();
  const auto i2 = [&]() -> AlVal {
    if (n == int64_t{3}) {
      return al_nth(int64_t{2}, cis);
    } else if (n == int64_t{4}) {
      return al_nth(int64_t{3}, cis);
    } else {
      return nullptr;
    }
  }();
  const auto z = [&]() -> AlVal {
    if (al_truthy(i0) &&
      al_equal(xa_be_leaf_rw_rt_sym(i0), "rt_b_lt") &&
      (xa_list_len(xa_air_inst_args(i0)) == int64_t{3}) &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i0, int64_t{1}), v))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i0, int64_t{2}));
    } else {
      return nullptr;
    }
  }();
  const auto zc = al_if(al_truthy(z), [&]() { return xa_be_leaf_rw_u64_const(ref, z); }, [&]() { return nullptr; });
  const auto c0_ok = ((n == int64_t{3}) ||
    ((n == int64_t{4}) && al_equal(xa_be_leaf_rw_d0(al_nth(int64_t{0}, cis)), z)));
  return al_and(
    zc,
    [&]() -> AlVal {
      return al_and(
        (al_nth(int64_t{1}, zc) == int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            c0_ok,
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_be_leaf_rw_op(i1), "l.val.bits"),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i1, int64_t{0}), xa_be_leaf_rw_d0(i0)),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(xa_be_leaf_rw_op(i2), "l.ne"),
                        [&]() -> AlVal {
                          return al_and(
                            al_or(
                              al_and(
                                xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i2, int64_t{0}), xa_be_leaf_rw_d0(i1)),
                                [&]() -> AlVal {
                                  return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i2, int64_t{1}), int64_t{7});
                                }
                              ),
                              [&]() -> AlVal {
                                return al_and(
                                  xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i2, int64_t{1}), xa_be_leaf_rw_d0(i1)),
                                  [&]() -> AlVal {
                                    return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i2, int64_t{0}), int64_t{7});
                                  }
                                );
                              }
                            ),
                            [&]() -> AlVal {
                              return xa_be_leaf_rw_var_p(al_head(cta), xa_be_leaf_rw_d0(i2));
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

/// Match positive-fixnum `rt_mod2` diamond headed by `hn` on `u64` carrier `v` under analysis `an`:
/// `hn` tests `((w_v | w_d) & 7) == 0` -> `(fn, cn)` where `fn` is either the fast `l.srem` block jumping to `jn`
/// (2-arm) OR a zero-test block `(br (l.ne wd 0) fn2 cn2)` preserved by `keep-w2` (3-arm, both `fn2` and cold `cn2`
/// jumping to `jn`), `d` proven positive fixnum (`Z(d) && lo(d) >= 8`) with W1 constant or W2 witness.
/// Returns `(dead-blks jn d k-or-nil c tt mv wv)` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_match(auto ref, auto an, auto hn, auto v) {
  const auto h = xa_be_leaf_rw_blk(ref, hn);
  const auto ta = al_if((al_truthy(h) && al_equal(xa_be_leaf_rw_top(h), "br")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(h)); }, [&]() { return nullptr; });
  const auto c = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
  const auto ci = xa_be_leaf_rw_dop(ref, c, "l.eq");
  const auto tt = [&]() -> AlVal {
    if (al_truthy(ci) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, int64_t{1}), int64_t{0}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  const auto ti = xa_be_leaf_rw_dop(ref, tt, "l.and");
  const auto mv = [&]() -> AlVal {
    if (al_truthy(ti) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, int64_t{1}), int64_t{7}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  const auto oi = xa_be_leaf_rw_dop(ref, mv, "l.or");
  const auto direct_p = al_and(
    al_is_null(oi),
    [&]() -> AlVal {
      return al_and(mv, [&]() -> AlVal { return xa_be_leaf_rw_word_of_p(ref, mv, v); });
    }
  );
  const auto fn = al_if(al_truthy(ta), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{1}, ta)); }, [&]() { return nullptr; });
  const auto cn = al_if(al_truthy(ta), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{2}, ta)); }, [&]() { return nullptr; });
  const auto fb = al_if(al_truthy(fn), [&]() { return xa_be_leaf_rw_blk(ref, fn); }, [&]() { return nullptr; });
  const auto cb = al_if(al_truthy(cn), [&]() { return xa_be_leaf_rw_blk(ref, cn); }, [&]() { return nullptr; });
  if (!((al_truthy(oi) || al_truthy(direct_p)) &&
    al_truthy(fb) &&
    al_truthy(cb) &&
    (!(al_equal(fn, cn))) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta))) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, fn, hn, int64_t{1})) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, cn, hn, int64_t{2})) &&
    al_truthy(xa_be_leaf_rw_cold_p(cb)) &&
    al_truthy(xa_be_leaf_rw_local_defs_p(ref, fb)) &&
    al_truthy(xa_be_leaf_rw_local_defs_p(ref, cb)))) {
    return nullptr;
  } else {
    const auto call = xa_be_leaf_rw_u64_mod_cold(ref, cb, v);
    const auto dn = al_if(al_truthy(call), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(call, int64_t{2})); }, [&]() { return nullptr; });
    const auto jn = al_if(al_truthy(call), [&]() { return xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(cb), xa_be_leaf_rw_d0(call)); }, [&]() { return nullptr; });
    const auto jb = al_if(al_truthy(jn), [&]() { return xa_be_leaf_rw_blk(ref, jn); }, [&]() { return nullptr; });
    const auto o0 = al_if(al_truthy(oi), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, int64_t{0})); }, [&]() { return nullptr; });
    const auto o1 = al_if(al_truthy(oi), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, int64_t{1})); }, [&]() { return nullptr; });
    const auto wv = [&]() -> AlVal {
      if (al_truthy(direct_p)) {
        return mv;
      } else if (al_truthy(xa_be_leaf_rw_word_of_p(ref, o0, v)) &&
        al_truthy(xa_be_leaf_rw_word_of_p(ref, o1, dn))) {
        return o0;
      } else if (al_truthy(xa_be_leaf_rw_word_of_p(ref, o1, v)) &&
        al_truthy(xa_be_leaf_rw_word_of_p(ref, o0, dn))) {
        return o1;
      } else {
        return nullptr;
      }
    }();
    const auto wd = [&]() -> AlVal {
      if (!al_truthy(wv)) {
        return nullptr;
      } else if (al_truthy(direct_p)) {
        return xa_be_leaf_rw_u64_mod_find_wd(xa_be_leaf_rb_insts(h), dn);
      } else {
        if (al_equal(wv, o0)) {
          return o1;
        } else {
          return o0;
        }
      }
    }();
    const auto avd = al_if((al_truthy(dn) && (!(al_eq(an, al_sym("fail"))))), [&]() { return xa_be_leaf_rw_av(an, hn, al_list(al_sym("var"), dn)); }, [&]() { return nullptr; });
    const auto dc = al_if(al_truthy(dn), [&]() { return xa_be_leaf_rw_u64_const(ref, dn); }, [&]() { return nullptr; });
    const auto dk = al_if((al_truthy(dc) && (al_nth(int64_t{1}, dc) >= int64_t{1})), [&]() { return al_nth(int64_t{1}, dc); }, [&]() { return nullptr; });
    const auto wit_ok = al_and(
      avd,
      [&]() -> AlVal {
        return al_and(
          xa_be_leaf_iv_z(avd),
          [&]() -> AlVal {
            return al_and(
              (xa_be_leaf_iv_lo(avd) >= int64_t{8}),
              [&]() -> AlVal {
                return al_or(
                  (!al_is_null(dk)),
                  [&]() -> AlVal {
                    return al_and(wd, [&]() -> AlVal { return (!(al_is_null(xa_be_leaf_rw_w2(ref, an, hn, wd)))); });
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto arms = [&]() -> AlVal {
      if (al_truthy(wv) &&
        al_truthy(wit_ok) &&
        al_truthy(jb) &&
        (xa_list_len(xa_be_leaf_rb_params(jb)) == int64_t{1})) {
        return xa_be_leaf_rw_u64_mod_arms(ref, fn, fb, cn, jn, v, dn, dk);
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(arms)) {
      return al_list(
        arms,
        jn,
        dn,
        dk,
        c,
        tt,
        al_if(al_truthy(direct_p), [&]() { return nullptr; }, [&]() { return mv; }),
        wv
      );
    } else {
      return nullptr;
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_find_wd(auto is, auto dn) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_equal(xa_be_leaf_rw_op(al_head(is)), "l.val.bits") &&
    al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_head(is), int64_t{0}), dn))) {
    return xa_be_leaf_rw_d0(al_head(is));
  } else {
    return xa_be_leaf_rw_u64_mod_find_wd(al_tail(is), dn);
  }
}

/// Follow up to `fuel` single-entry pure 0-arg `jump` hops from `(cur . acc)` before matching the fast `l.srem` arm.
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_arms(auto ref, auto fn, auto fb, auto cn, auto jn, auto v, auto dn, auto dk) {
  return xa_be_leaf_rw_u64_mod_hop(ref, fn, fb, cn, jn, v, dn, dk, nullptr, int64_t{4});
}

[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_hop(auto ref, auto fn, auto fb, auto cn, auto jn, auto v, auto dn, auto dk, auto trail, auto fuel) {
  const auto top = xa_be_leaf_rw_top(fb);
  const auto jrefs = xa_list_len(xa_be_leaf_rw_refs_to(ref, jn));
  if (al_equal(top, "jump") && (jrefs == int64_t{2})) {
    const auto fta = xa_air_term_args(xa_be_leaf_rb_term(fb));
    const auto tgt = [&]() -> AlVal {
      if (al_is_pair(fta) &&
        al_is_pair(al_head(fta)) &&
        al_eq(al_head(al_head(fta)), al_sym("blk-ref"))) {
        return al_nth(int64_t{1}, al_head(fta));
      } else {
        return nullptr;
      }
    }();
    const auto targs = al_if(al_truthy(tgt), [&]() { return al_nth(int64_t{2}, al_head(fta)); }, [&]() { return nullptr; });
    if (al_equal(tgt, jn) && (xa_list_len(targs) == int64_t{1})) {
      const auto fm = xa_be_leaf_rw_u64_mod_fast_eq(ref, al_head(targs), v, dn, dk);
      if (al_truthy(fm) &&
        al_truthy(xa_be_leaf_rw_u64_mod_fast_ok_p(xa_be_leaf_rb_insts(fb), al_tail(fm)))) {
        return xa_append_fast(al_reverse(al_cons(fn, trail)), al_list(cn));
      } else {
        return nullptr;
      }
    } else if (al_truthy(tgt) &&
      al_is_null(targs) &&
      (fuel > int64_t{0}) &&
      (!(al_equal(tgt, cn))) &&
      (!(al_truthy(al_member(tgt, trail)))) &&
      al_truthy(xa_be_leaf_rw_single_entry_p(ref, tgt, fn, int64_t{0})) &&
      al_truthy(xa_be_leaf_rw_all_pure_p(xa_be_leaf_rb_insts(fb))) &&
      al_truthy(xa_be_leaf_rw_local_defs_p(ref, fb))) {
      const auto tb = xa_be_leaf_rw_blk(ref, tgt);
      if (al_truthy(tb) &&
        (!al_truthy(xa_be_leaf_rw_cold_p(tb))) &&
        al_truthy(xa_be_leaf_rw_local_defs_p(ref, tb))) {
        return xa_be_leaf_rw_u64_mod_hop(
          ref,
          tgt,
          tb,
          cn,
          jn,
          v,
          dn,
          dk,
          al_cons(fn, trail),
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(top, "br") &&
    (jrefs == int64_t{3}) &&
    al_truthy(xa_be_leaf_rw_all_pure_p(xa_be_leaf_rb_insts(fb)))) {
    const auto fta = xa_air_term_args(xa_be_leaf_rb_term(fb));
    const auto c2v = al_if(al_is_pair(fta), [&]() { return xa_be_leaf_rw_vname(al_head(fta)); }, [&]() { return nullptr; });
    const auto c2i = xa_be_leaf_rw_dop(ref, c2v, "l.ne");
    const auto nz_ok = al_and(
      c2i,
      [&]() -> AlVal {
        return al_or(
          al_and(
            xa_be_leaf_rw_word_of_p(
              ref,
              xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(c2i, int64_t{0})),
              dn
            ),
            [&]() -> AlVal {
              return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(c2i, int64_t{1}), int64_t{0});
            }
          ),
          [&]() -> AlVal {
            return al_and(
              xa_be_leaf_rw_word_of_p(
                ref,
                xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(c2i, int64_t{1})),
                dn
              ),
              [&]() -> AlVal {
                return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(c2i, int64_t{0}), int64_t{0});
              }
            );
          }
        );
      }
    );
    const auto f2 = al_nth(int64_t{1}, al_nth(int64_t{1}, fta));
    const auto c2 = al_nth(int64_t{1}, al_nth(int64_t{2}, fta));
    const auto fb2 = xa_be_leaf_rw_blk(ref, f2);
    const auto cb2 = xa_be_leaf_rw_blk(ref, c2);
    const auto k2 = al_if((al_truthy(nz_ok) && al_truthy(cb2) && al_truthy(xa_be_leaf_rw_cold_p(cb2))), [&]() { return xa_be_leaf_rw_u64_mod_cold(ref, cb2, v); }, [&]() { return nullptr; });
    const auto fchain = [&]() -> AlVal {
      if (al_truthy(k2) &&
        al_truthy(fb2) &&
        (!al_truthy(xa_be_leaf_rw_cold_p(fb2))) &&
        (!(al_equal(f2, c2))) &&
        (!(al_equal(c2, cn))) &&
        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, fta))) &&
        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, fta))) &&
        al_truthy(xa_be_leaf_rw_single_entry_p(ref, f2, fn, int64_t{1})) &&
        al_truthy(xa_be_leaf_rw_single_entry_p(ref, c2, fn, int64_t{2})) &&
        al_truthy(xa_be_leaf_rw_local_defs_p(ref, fb2)) &&
        al_truthy(xa_be_leaf_rw_local_defs_p(ref, cb2)) &&
        al_equal(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(k2, int64_t{2})), dn) &&
        al_equal(xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(cb2), xa_be_leaf_rw_d0(k2)), jn)) {
        return xa_be_leaf_rw_u64_mod_fchain(ref, f2, fb2, cn, c2, jn, v, dn, dk, nullptr, int64_t{4});
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(fchain)) {
      return xa_append_fast(al_reverse(al_cons(fn, trail)), xa_append_fast(fchain, al_list(cn, c2)));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Follow up to `fuel` single-entry pure 0-arg jump hops on the 3-arm inner fast branch and verify exact mod equivalence.
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_fchain(auto ref, auto fn, auto fb, auto cn, auto c2, auto jn, auto v, auto dn, auto dk, auto trail, auto fuel) {
  if (!(al_equal(xa_be_leaf_rw_top(fb), "jump"))) {
    return nullptr;
  } else {
    const auto fta = xa_air_term_args(xa_be_leaf_rb_term(fb));
    const auto tgt = [&]() -> AlVal {
      if (al_is_pair(fta) &&
        al_is_pair(al_head(fta)) &&
        al_eq(al_head(al_head(fta)), al_sym("blk-ref"))) {
        return al_nth(int64_t{1}, al_head(fta));
      } else {
        return nullptr;
      }
    }();
    const auto targs = al_if(al_truthy(tgt), [&]() { return al_nth(int64_t{2}, al_head(fta)); }, [&]() { return nullptr; });
    if (al_equal(tgt, jn) && (xa_list_len(targs) == int64_t{1})) {
      const auto fm = xa_be_leaf_rw_u64_mod_fast_eq(ref, al_head(targs), v, dn, dk);
      if (al_truthy(fm) &&
        al_truthy(xa_be_leaf_rw_u64_mod_fast_ok_p(xa_be_leaf_rb_insts(fb), al_tail(fm)))) {
        return al_reverse(al_cons(fn, trail));
      } else {
        return nullptr;
      }
    } else if (al_truthy(tgt) &&
      al_is_null(targs) &&
      (fuel > int64_t{0}) &&
      (!(al_equal(tgt, cn))) &&
      (!(al_equal(tgt, c2))) &&
      (!(al_truthy(al_member(tgt, trail)))) &&
      al_truthy(xa_be_leaf_rw_single_entry_p(ref, tgt, fn, int64_t{0})) &&
      al_truthy(xa_be_leaf_rw_all_pure_p(xa_be_leaf_rb_insts(fb))) &&
      al_truthy(xa_be_leaf_rw_local_defs_p(ref, fb))) {
      const auto tb = xa_be_leaf_rw_blk(ref, tgt);
      if (al_truthy(tb) &&
        (!al_truthy(xa_be_leaf_rw_cold_p(tb))) &&
        al_truthy(xa_be_leaf_rw_local_defs_p(ref, tb))) {
        return xa_be_leaf_rw_u64_mod_fchain(
          ref,
          tgt,
          tb,
          cn,
          c2,
          jn,
          v,
          dn,
          dk,
          al_cons(fn, trail),
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_cold(auto ref, auto cb, auto v) {
  const auto cis = xa_be_leaf_rb_insts(cb);
  if (al_is_pair(cis) &&
    al_is_null(al_tail(cis)) &&
    al_equal(xa_be_leaf_rw_rt_sym(al_head(cis)), "rt_mod2") &&
    (xa_list_len(xa_air_inst_args(al_head(cis))) == int64_t{3}) &&
    al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_head(cis), int64_t{1}), v))) {
    return al_head(cis);
  } else if (al_is_pair(cis) &&
    al_is_pair(al_tail(cis)) &&
    al_is_null(al_tail(al_tail(cis))) &&
    al_equal(xa_be_leaf_rw_rt_sym(al_nth(int64_t{1}, cis)), "rt_mod2") &&
    (xa_list_len(xa_air_inst_args(al_nth(int64_t{1}, cis))) == int64_t{3}) &&
    al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_nth(int64_t{1}, cis), int64_t{1}), v)) &&
    al_truthy(xa_be_leaf_rw_u64_const(ref, xa_be_leaf_rw_d0(al_head(cis)))) &&
    al_truthy(xa_be_leaf_rw_var_p(
      xa_be_leaf_rw_arg(al_nth(int64_t{1}, cis), int64_t{2}),
      xa_be_leaf_rw_d0(al_head(cis))
    ))) {
    return al_nth(int64_t{1}, cis);
  } else {
    return nullptr;
  }
}

/// Verify every instruction in the fast mod arm is pure or the single matched `l.srem` destination `srem-nm`.
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_fast_ok_p(auto is, auto srem_nm) {
  if (al_is_null(is)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_pure_p(al_head(is)))) {
    return xa_be_leaf_rw_u64_mod_fast_ok_p(al_tail(is), srem_nm);
  } else if (al_truthy(srem_nm) &&
    al_equal(xa_be_leaf_rw_op(al_head(is)), "l.srem") &&
    al_equal(xa_be_leaf_rw_d0(al_head(is)), srem_nm)) {
    return xa_be_leaf_rw_u64_mod_fast_ok_p(al_tail(is), srem_nm);
  } else {
    return nullptr;
  }
}

/// True when operand o unboxes fixnum carrier nm via `(l.sar w 3)` on a word of nm.
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_unbox_p(auto ref, auto o, auto nm) {
  const auto si = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(o), "l.sar");
  return al_and(
    si,
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, int64_t{1}), int64_t{3}),
        [&]() -> AlVal {
          return xa_be_leaf_rw_word_of_p(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, int64_t{0})), nm);
        }
      );
    }
  );
}

/// True when operand o is the exact unboxed divisor for `(dn, dk)`: `(l.sar wd 3)` or constant `dk`.
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_div_op_p(auto ref, auto o, auto dn, auto dk) {
  return al_or(
    xa_be_leaf_rw_u64_mod_unbox_p(ref, o, dn),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(dk)),
        [&]() -> AlVal {
          return xa_be_leaf_rw_u64_mod_immk_p(ref, o, dk);
        }
      );
    }
  );
}

/// Return the signed 64-bit immediate value of operand o, or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_imm(auto o) {
  const auto w = xa_be_leaf_iv_immw(o);
  if (al_truthy(w)) {
    return al_head(w);
  } else {
    return nullptr;
  }
}

/// True when `flr` matches `rem + adj` for constant or variable positive-divisor floored-mod sign adjustment.
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_adj_p(auto ref, auto rem, auto adj, auto dn, auto dk) {
  const auto ai = xa_be_leaf_rw_dop(ref, adj, "l.and");
  const auto a0 = al_if(al_truthy(ai), [&]() { return xa_be_leaf_rw_arg(ai, int64_t{0}); }, [&]() { return nullptr; });
  const auto a1 = al_if(al_truthy(ai), [&]() { return xa_be_leaf_rw_arg(ai, int64_t{1}); }, [&]() { return nullptr; });
  if (al_is_null(ai)) {
    return nullptr;
  } else {
    return al_or(
      al_and(
        xa_be_leaf_rw_u64_mod_div_op_p(ref, a1, dn, dk),
        [&]() -> AlVal {
          return xa_be_leaf_rw_u64_mod_mask_p(ref, xa_be_leaf_rw_vname(a0), rem, a1, dn, dk);
        }
      ),
      [&]() -> AlVal {
        return al_and(
          xa_be_leaf_rw_u64_mod_div_op_p(ref, a0, dn, dk),
          [&]() -> AlVal {
            return xa_be_leaf_rw_u64_mod_mask_p(ref, xa_be_leaf_rw_vname(a1), rem, a0, dn, dk);
          }
        );
      }
    );
  }
}

/// True when `mn` is the constant-divisor mask `(l.sar rem 63)` or variable-divisor mask `(((rem ^ sign) - sign) >> 63)`
/// (accepting both `(l.sar bu 63)` and `-O2`-folded `(l.sar wd 63)` since `sign(wd >> 3) == sign(wd)`).
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_mask_p(auto ref, auto mn, auto rem, auto bu, auto dn, auto dk) {
  const auto mi = xa_be_leaf_rw_dop(ref, mn, "l.sar");
  if (!(al_truthy(mi) &&
    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(mi, int64_t{1}), int64_t{63})))) {
    return nullptr;
  } else {
    const auto src = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(mi, int64_t{0}));
    const auto di = xa_be_leaf_rw_dop(ref, src, "l.sub");
    const auto flp = al_if(al_truthy(di), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(di, int64_t{0})); }, [&]() { return nullptr; });
    const auto sgn = al_if(al_truthy(di), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(di, int64_t{1})); }, [&]() { return nullptr; });
    const auto fi = xa_be_leaf_rw_dop(ref, flp, "l.xor");
    const auto si = xa_be_leaf_rw_dop(ref, sgn, "l.sar");
    return al_or(
      ((!al_is_null(dk)) && al_equal(src, rem)),
      [&]() -> AlVal {
        return al_and(
          fi,
          [&]() -> AlVal {
            return al_and(
              si,
              [&]() -> AlVal {
                return al_and(
                  xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, int64_t{1}), int64_t{63}),
                  [&]() -> AlVal {
                    return al_and(
                      al_or(
                        al_equal(xa_be_leaf_rw_arg(si, int64_t{0}), bu),
                        [&]() -> AlVal {
                          return xa_be_leaf_rw_word_of_p(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, int64_t{0})), dn);
                        }
                      ),
                      [&]() -> AlVal {
                        return al_or(
                          al_and(
                            xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(fi, int64_t{0}), rem),
                            [&]() -> AlVal {
                              return xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(fi, int64_t{1}), sgn);
                            }
                          ),
                          [&]() -> AlVal {
                            return al_and(
                              xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(fi, int64_t{1}), rem),
                              [&]() -> AlVal {
                                return xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(fi, int64_t{0}), sgn);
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

/// Strip optional floored-mod sign adjustment from `flrn`, returning the underlying truncated-remainder SSA name.
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_unfloor(auto ref, auto flrn, auto dn, auto dk) {
  const auto ai = xa_be_leaf_rw_dop(ref, flrn, "l.add");
  if (al_is_null(ai)) {
    return flrn;
  } else {
    const auto n0 = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ai, int64_t{0}));
    const auto n1 = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ai, int64_t{1}));
    if (al_truthy(n0) &&
      al_truthy(n1) &&
      al_truthy(xa_be_leaf_rw_u64_mod_adj_p(ref, n0, n1, dn, dk))) {
      return n0;
    } else if (al_truthy(n0) &&
      al_truthy(n1) &&
      al_truthy(xa_be_leaf_rw_u64_mod_adj_p(ref, n1, n0, dn, dk))) {
      return n1;
    } else {
      return flrn;
    }
  }
}

/// True when `qd` matches the `-O2` power-of-2 strength-reduced quotient `q << p` for `au srem dk` (`dk = 2^p >= 2`).
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_sr_pow2_p(auto ref, auto qd, auto au, auto dk) {
  const auto sh = xa_be_leaf_rw_dop(ref, qd, "l.shl");
  const auto p = al_if(al_truthy(sh), [&]() { return xa_be_leaf_iv_shcnt(xa_be_leaf_rw_arg(sh, int64_t{1})); }, [&]() { return nullptr; });
  const auto qi = al_if((al_truthy(p) && (p >= int64_t{1}) && (p <= int64_t{59}) && (dk == xa_be_leaf_iv_pow2(p))), [&]() { return xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(sh, int64_t{0})), "l.sar"); }, [&]() { return nullptr; });
  const auto ai = al_if((al_truthy(qi) && al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(qi, int64_t{1}), p))), [&]() { return xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(qi, int64_t{0})), "l.add"); }, [&]() { return nullptr; });
  const auto bias = [&]() -> AlVal {
    if (al_is_null(ai)) {
      return nullptr;
    } else if (al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ai, int64_t{0}), au))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ai, int64_t{1}));
    } else if (al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ai, int64_t{1}), au))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ai, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  const auto bi = xa_be_leaf_rw_dop(ref, bias, "l.shr");
  if (al_is_null(bi)) {
    return nullptr;
  } else if (p == int64_t{1}) {
    return al_and(
      xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(bi, int64_t{0}), au),
      [&]() -> AlVal {
        return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(bi, int64_t{1}), int64_t{63});
      }
    );
  } else {
    const auto si = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(bi, int64_t{0})), "l.sar");
    return al_and(
      si,
      [&]() -> AlVal {
        return al_and(
          xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(bi, int64_t{1}), al_fx_sub(int64_t{64}, p)),
          [&]() -> AlVal {
            return al_and(
              xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(si, int64_t{0}), au),
              [&]() -> AlVal {
                return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, int64_t{1}), int64_t{63});
              }
            );
          }
        );
      }
    );
  }
}

/// True when `qd` matches the `-O2` signed Granlund-Montgomery strength-reduced `q * dk` for `0 <= au <= 2^60 - 1`.
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_sr_gm_p(auto ref, auto qd, auto au, auto dk) {
  const auto mi = xa_be_leaf_rw_dop(ref, qd, "l.mul");
  const auto q = [&]() -> AlVal {
    if (al_is_null(mi)) {
      return xa_be_leaf_rw_u64_mod_shlk_q(ref, qd, dk);
    } else if (al_truthy(xa_be_leaf_rw_u64_mod_immk_p(ref, xa_be_leaf_rw_arg(mi, int64_t{1}), dk))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(mi, int64_t{0}));
    } else if (al_truthy(xa_be_leaf_rw_u64_mod_immk_p(ref, xa_be_leaf_rw_arg(mi, int64_t{0}), dk))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(mi, int64_t{1}));
    } else {
      return nullptr;
    }
  }();
  const auto qi = xa_be_leaf_rw_dop(ref, q, "l.add");
  const auto v2 = [&]() -> AlVal {
    if (al_truthy(qi)) {
      return xa_be_leaf_rw_u64_mod_gm_strip_sgn(
        ref,
        xa_be_leaf_rw_arg(qi, int64_t{0}),
        xa_be_leaf_rw_arg(qi, int64_t{1}),
        au
      );
    } else {
      return nullptr;
    }
  }();
  const auto si = xa_be_leaf_rw_dop(ref, v2, "l.sar");
  const auto s = al_if(al_truthy(si), [&]() { return xa_be_leaf_iv_shcnt(xa_be_leaf_rw_arg(si, int64_t{1})); }, [&]() { return int64_t{0}; });
  const auto v1 = al_if((al_truthy(si) && (!al_is_null(s)) && (s >= int64_t{1})), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, int64_t{0})); }, [&]() { return v2; });
  const auto shn = al_if((al_truthy(si) && (!al_is_null(s)) && (s >= int64_t{1})), [&]() { return s; }, [&]() { return int64_t{0}; });
  const auto ai = xa_be_leaf_rw_dop(ref, v1, "l.add");
  const auto t0 = [&]() -> AlVal {
    if (al_is_null(ai)) {
      return v1;
    } else if (al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ai, int64_t{1}), au))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ai, int64_t{0}));
    } else if (al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ai, int64_t{0}), au))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ai, int64_t{1}));
    } else {
      return nullptr;
    }
  }();
  const auto add_p = ((!al_is_null(ai)) && (!al_is_null(t0)));
  const auto hi = xa_be_leaf_rw_dop(ref, t0, "l.mulh");
  const auto ms = [&]() -> AlVal {
    if (al_is_null(hi)) {
      return nullptr;
    } else if (al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(hi, int64_t{0}), au))) {
      return xa_be_leaf_rw_u64_mod_imm(xa_be_leaf_rw_arg(hi, int64_t{1}));
    } else if (al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(hi, int64_t{1}), au))) {
      return xa_be_leaf_rw_u64_mod_imm(xa_be_leaf_rw_arg(hi, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  if ((!al_is_null(ms)) && al_eq(add_p, (ms < int64_t{0}))) {
    const auto m = al_if(al_truthy(add_p), [&]() { return (ms + xa_be_leaf_iv_p64()); }, [&]() { return ms; });
    const auto p = xa_be_leaf_iv_pow2(al_fx_add(int64_t{64}, shn));
    const auto md = (m * dk);
    return ((m > int64_t{0}) &&
      (md >= p) &&
      (((xa_be_leaf_iv_fdiv(int64_t{1152921504606846975LL}, dk) * (md - p)) + ((dk - int64_t{1}) * m)) < p));
  } else {
    return nullptr;
  }
}

/// True when operand o is the constant dk: `(imm-i dk)` or an `-O2` wide-constant materialization `(l.add (i dk) (i 0))`.
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_immk_p(auto ref, auto o, auto dk) {
  return al_or(
    xa_be_leaf_rw_imm_p(o, dk),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto ci = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(o), "l.add");
        return al_and(
          ci,
          [&]() -> AlVal {
            return al_or(
              al_and(
                xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, int64_t{0}), dk),
                [&]() -> AlVal {
                  return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, int64_t{1}), int64_t{0});
                }
              ),
              [&]() -> AlVal {
                return al_and(
                  xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, int64_t{1}), dk),
                  [&]() -> AlVal {
                    return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, int64_t{0}), int64_t{0});
                  }
                );
              }
            );
          }
        );
      }();
    }
  );
}

/// Quotient q of `-O2` strength-reduced `q * dk`: `(l.sub (l.shl q k) q)` for `dk = 2^k - 1` or `(l.add (l.shl q k) q)` for `dk = 2^k + 1`.
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_shlk_q(auto ref, auto qd, auto dk) {
  const auto si = xa_be_leaf_rw_dop(ref, qd, "l.sub");
  const auto ai = al_if(al_truthy(si), [&]() { return nullptr; }, [&]() { return xa_be_leaf_rw_dop(ref, qd, "l.add"); });
  if (al_truthy(si)) {
    const auto sh = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, int64_t{0})), "l.shl");
    const auto k = al_if(al_truthy(sh), [&]() { return xa_be_leaf_iv_shcnt(xa_be_leaf_rw_arg(sh, int64_t{1})); }, [&]() { return nullptr; });
    const auto q = al_if(al_truthy(sh), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(sh, int64_t{0})); }, [&]() { return nullptr; });
    if (al_truthy(k) &&
      al_truthy(q) &&
      (k >= int64_t{2}) &&
      (k <= int64_t{60}) &&
      (dk == (xa_be_leaf_iv_pow2(k) - int64_t{1})) &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(si, int64_t{1}), q))) {
      return q;
    } else {
      return nullptr;
    }
  } else if (al_truthy(ai)) {
    const auto s0 = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ai, int64_t{0})), "l.shl");
    const auto s1 = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ai, int64_t{1})), "l.shl");
    const auto sh = al_if(al_truthy(s0), [&]() { return s0; }, [&]() { return s1; });
    const auto oth = al_if(al_truthy(s0), [&]() { return xa_be_leaf_rw_arg(ai, int64_t{1}); }, [&]() { return xa_be_leaf_rw_arg(ai, int64_t{0}); });
    const auto k = al_if(al_truthy(sh), [&]() { return xa_be_leaf_iv_shcnt(xa_be_leaf_rw_arg(sh, int64_t{1})); }, [&]() { return nullptr; });
    const auto q = al_if(al_truthy(sh), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(sh, int64_t{0})); }, [&]() { return nullptr; });
    if (al_truthy(k) &&
      al_truthy(q) &&
      (k >= int64_t{1}) &&
      (k <= int64_t{59}) &&
      (dk == (xa_be_leaf_iv_pow2(k) + int64_t{1})) &&
      al_truthy(xa_be_leaf_rw_var_p(oth, q))) {
      return q;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Strip `+ (l.shr au 63)` from `(l.add o0 o1)` (either order), returning the sibling var name or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_gm_strip_sgn(auto ref, auto o0, auto o1, auto au) {
  const auto i0 = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(o0), "l.shr");
  const auto i1 = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(o1), "l.shr");
  if (al_truthy(i1) &&
    al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i1, int64_t{0}), au)) &&
    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i1, int64_t{1}), int64_t{63}))) {
    return xa_be_leaf_rw_vname(o0);
  } else if (al_truthy(i0) &&
    al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i0, int64_t{0}), au)) &&
    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i0, int64_t{1}), int64_t{63}))) {
    return xa_be_leaf_rw_vname(o1);
  } else {
    return nullptr;
  }
}

/// Strictly verify fast-arm join operand `arg0` computes exact reboxed `(v mod d)` for non-negative fixnum `v` and
/// positive fixnum `(dn, dk)`: returns `(t . srem-name-or-nil)` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_u64_mod_fast_eq(auto ref, auto arg0, auto v, auto dn, auto dk) {
  const auto rv = xa_be_leaf_rw_vname(arg0);
  const auto fwi = xa_be_leaf_rw_dop(ref, rv, "l.fix.word");
  const auto hc = al_if(al_truthy(fwi), [&]() { return nullptr; }, [&]() { return xa_be_leaf_rw_u64_const(ref, rv); });
  if (al_is_null(rv)) {
    return nullptr;
  } else if ((!al_is_null(dk)) &&
    (dk == int64_t{1}) &&
    ((al_truthy(fwi) &&
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(fwi, int64_t{0}), int64_t{0}))) ||
      (al_truthy(hc) && (al_nth(int64_t{1}, hc) == int64_t{0})))) {
    return al_cons(true, nullptr);
  } else if (al_is_null(fwi)) {
    return nullptr;
  } else {
    const auto fwn = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(fwi, int64_t{0}));
    const auto p2_ok = al_and(
      (!al_is_null(dk)),
      [&]() -> AlVal {
        return al_and(
          (dk >= int64_t{2}),
          [&]() -> AlVal {
            return al_and(
              (xa_be_leaf_iv_bcm((dk - int64_t{1}), int64_t{0}) == (dk - int64_t{1})),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto andi = xa_be_leaf_rw_dop(ref, fwn, "l.and");
                  const auto msk = (int64_t{8} * (dk - int64_t{1}));
                  return al_and(
                    andi,
                    [&]() -> AlVal {
                      return al_or(
                        al_and(
                          xa_be_leaf_rw_word_of_p(
                            ref,
                            xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(andi, int64_t{0})),
                            v
                          ),
                          [&]() -> AlVal {
                            return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(andi, int64_t{1}), msk);
                          }
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_leaf_rw_word_of_p(
                              ref,
                              xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(andi, int64_t{1})),
                              v
                            ),
                            [&]() -> AlVal {
                              return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(andi, int64_t{0}), msk);
                            }
                          );
                        }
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
    const auto shi = al_if(al_truthy(p2_ok), [&]() { return nullptr; }, [&]() { return xa_be_leaf_rw_dop(ref, fwn, "l.shl"); });
    const auto flrn = [&]() -> AlVal {
      if (al_truthy(shi) &&
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(shi, int64_t{1}), int64_t{3}))) {
        return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(shi, int64_t{0}));
      } else {
        return nullptr;
      }
    }();
    const auto remn = al_if(al_truthy(flrn), [&]() { return xa_be_leaf_rw_u64_mod_unfloor(ref, flrn, dn, dk); }, [&]() { return nullptr; });
    const auto sri = xa_be_leaf_rw_dop(ref, remn, "l.srem");
    const auto subi = al_if(al_truthy(sri), [&]() { return nullptr; }, [&]() { return xa_be_leaf_rw_dop(ref, remn, "l.sub"); });
    if (al_truthy(p2_ok)) {
      return al_cons(true, nullptr);
    } else if (al_truthy(sri) &&
      al_truthy(xa_be_leaf_rw_u64_mod_unbox_p(ref, xa_be_leaf_rw_arg(sri, int64_t{0}), v)) &&
      al_truthy(xa_be_leaf_rw_u64_mod_div_op_p(ref, xa_be_leaf_rw_arg(sri, int64_t{1}), dn, dk))) {
      return al_cons(true, remn);
    } else if (al_truthy(subi) &&
      (!al_is_null(dk)) &&
      (dk >= int64_t{2}) &&
      al_truthy(xa_be_leaf_rw_u64_mod_unbox_p(ref, xa_be_leaf_rw_arg(subi, int64_t{0}), v)) &&
      al_truthy([&]() -> AlVal {
        const auto au = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(subi, int64_t{0}));
        const auto qd = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(subi, int64_t{1}));
        return al_and(
          au,
          [&]() -> AlVal {
            return al_and(
              qd,
              [&]() -> AlVal {
                return al_or(
                  xa_be_leaf_rw_u64_mod_sr_pow2_p(ref, qd, au, dk),
                  [&]() -> AlVal {
                    return xa_be_leaf_rw_u64_mod_sr_gm_p(ref, qd, au, dk);
                  }
                );
              }
            );
          }
        );
      }())) {
      return al_cons(true, nullptr);
    } else {
      return nullptr;
    }
  }
}

/// Prune candidate `u64` network `cm` to the greatest closed subset whose every member has only admitted producers and
/// consumers (R4, bare `rt_w1d_val_to_low_u64`, exempt `int` guard, unsigned `< 0`, positive `rt_mod2`, `ret -> u64`,
/// admitted params/selects).
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_prune(auto ref, auto an, auto bm, auto cm) {
  const auto cm1 = xa_be_leaf_rw_r5u64_keep(ref, an, bm, cm, al_map_keys(cm), AlMap{});
  if (al_len(cm1) == al_len(cm)) {
    return cm;
  } else {
    return xa_be_leaf_rw_r5u64_prune(ref, an, bm, cm1);
  }
}

/// True when returning `u64` carrier `v` under C `-> u64` does not conflict with an existing `'signed` `rp` on its raw word.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_ret_ok_p(auto ref, auto bm, auto v) {
  const auto rp = al_get(ref, "rp");
  const auto rn = al_if(al_has(bm, v), [&]() { return xa_be_leaf_rw_vname(al_get(bm, v)); }, [&]() { return v; });
  return (al_equal(al_get(ref, "cret"), "u64") &&
    (al_is_null(rn) || (!(al_has(rp, rn))) || al_eq(al_get(rp, rn), al_sym("unsigned"))));
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_keep(auto ref, auto an, auto bm, auto cm, auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto v = al_head(ks);
    return xa_be_leaf_rw_r5u64_keep(
      ref,
      an,
      bm,
      cm,
      al_tail(ks),
      [&]() -> AlVal {
        if (al_truthy(xa_be_leaf_rw_r5u64_prod_ok_p(ref, bm, cm, v)) &&
          al_truthy(xa_be_leaf_rw_r5u64_uses_ok_p(ref, an, bm, cm, v, xa_be_leaf_rw_sites(ref, v)))) {
          return al_put(acc, v, al_get(cm, v));
        } else {
          return acc;
        }
      }()
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_prod_ok_p(auto ref, auto bm, auto cm, auto v) {
  const auto k = al_get(cm, v);
  const auto d = xa_be_leaf_rw_def(ref, v);
  if (al_eq(k, al_sym("box"))) {
    return al_and(d, [&]() -> AlVal { return al_has(bm, v); });
  } else if (al_is_null(d)) {
    return nullptr;
  } else if (al_eq(k, al_sym("param"))) {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(d));
    const auto j = xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(b), v, int64_t{0});
    return al_and(
      j,
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5u64_args_ok_p(ref, cm, bm, xa_be_leaf_rw_refs_to(ref, al_head(d)), j);
      }
    );
  } else {
    return al_and(
      xa_be_leaf_rw_r5u64_op(ref, cm, bm, xa_be_leaf_rw_arg(al_tail(d), int64_t{1})),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5u64_op(ref, cm, bm, xa_be_leaf_rw_arg(al_tail(d), int64_t{2}));
      }
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_uses_ok_p(auto ref, auto an, auto bm, auto cm, auto v, auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else {
    const auto s = al_head(ss);
    const auto bn = al_nth(int64_t{0}, s);
    const auto i = al_nth(int64_t{2}, s);
    const auto op = al_if(al_eq(al_nth(int64_t{1}, s), al_sym("inst")), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
    const auto rsym = al_if(al_eq(al_nth(int64_t{1}, s), al_sym("inst")), [&]() { return xa_be_leaf_rw_rt_sym(i); }, [&]() { return ""; });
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
          al_truthy(xa_be_leaf_rw_r5u64_ret_ok_p(ref, bm, v))) {
          return true;
        } else if (al_equal(rsym, "rt_w1d_val_to_low_u64")) {
          return true;
        } else if (al_equal(rsym, "rt_b_lt")) {
          const auto prs = xa_be_leaf_rw_refs_to(ref, bn);
          return (al_is_pair(prs) &&
            al_is_null(al_tail(prs)) &&
            (!(al_is_null(xa_be_leaf_rw_u64_lt0_match(ref, al_nth(int64_t{0}, al_head(prs)), v)))));
        } else if (al_equal(rsym, "rt_mod2")) {
          const auto prs = xa_be_leaf_rw_refs_to(ref, bn);
          return al_and(
            al_is_pair(prs),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_tail(prs)),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto p0 = al_nth(int64_t{0}, al_head(prs));
                    const auto prs2 = xa_be_leaf_rw_refs_to(ref, p0);
                    return ((!(al_is_null(xa_be_leaf_rw_u64_mod_match(ref, an, p0, v)))) ||
                      (al_is_pair(prs2) &&
                        al_is_null(al_tail(prs2)) &&
                        (!(al_is_null(xa_be_leaf_rw_u64_mod_match(ref, an, al_nth(int64_t{0}, al_head(prs2)), v))))));
                  }();
                }
              );
            }
          );
        } else if (al_equal(op, "l.val.bits")) {
          return xa_be_leaf_rw_r5u64_w_ok_p(
            ref,
            an,
            v,
            xa_be_leaf_rw_d0(i),
            xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i))
          );
        } else {
          return nullptr;
        }
      }(),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5u64_uses_ok_p(ref, an, bm, cm, v, al_tail(ss));
      }
    );
  }
}

/// Verify every use of `w = (l.val.bits v)` is strictly consumed by a matched R4, lt0, mod, or `int`-guard rewrite.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_w_ok_p(auto ref, auto an, auto v, auto w, auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto s = al_head(ss);
    const auto bn = al_nth(int64_t{0}, s);
    const auto i = al_nth(int64_t{2}, s);
    const auto op = al_if(al_eq(al_nth(int64_t{1}, s), al_sym("inst")), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
    return al_or(
      al_and(
        al_equal(op, "l.sar"),
        [&]() -> AlVal {
          return al_and(
            xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), w),
            [&]() -> AlVal {
              return al_and(
                xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{3}),
                [&]() -> AlVal {
                  return xa_be_leaf_rw_r5u64_sar_ok_p(ref, an, v, bn);
                }
              );
            }
          );
        }
      ),
      [&]() -> AlVal {
        return al_or(
          al_and(
            al_equal(op, "l.lt"),
            [&]() -> AlVal {
              return al_and(
                xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), w),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{0}),
                    [&]() -> AlVal {
                      return xa_be_leaf_rw_r5u64_lt_ok_p(ref, v, bn);
                    }
                  );
                }
              );
            }
          ),
          [&]() -> AlVal {
            return al_or(
              al_and(
                al_equal(op, "l.and"),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), w),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{7}),
                        [&]() -> AlVal {
                          return xa_be_leaf_rw_r5u64_tag_ok_p(ref, an, v, w, xa_be_leaf_rw_d0(i));
                        }
                      );
                    }
                  );
                }
              ),
              [&]() -> AlVal {
                return al_or(
                  al_and(
                    al_equal(op, "l.and"),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), w),
                        [&]() -> AlVal {
                          return xa_be_leaf_rw_r5u64_mod_blk_p(ref, an, v, bn, bn, int64_t{5});
                        }
                      );
                    }
                  ),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(op, "l.or"),
                      [&]() -> AlVal {
                        return xa_be_leaf_rw_r5u64_or_mod_p(ref, an, v, xa_be_leaf_rw_d0(i));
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
  }())) {
    return xa_be_leaf_rw_r5u64_w_ok_p(ref, an, v, w, al_tail(ss));
  } else {
    return nullptr;
  }
}

/// True when `bn` sits inside the fast arm of a matched R4 diamond or positive-divisor `u64-mod-match` on `v`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_sar_ok_p(auto ref, auto an, auto v, auto bn) {
  const auto prs = xa_be_leaf_rw_refs_to(ref, bn);
  return al_and(
    al_is_pair(prs),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_tail(prs)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto m4 = xa_be_leaf_rw_r4_match(ref, al_nth(int64_t{0}, al_head(prs)), v);
            return al_or(
              al_and(m4, [&]() -> AlVal { return al_equal(al_nth(int64_t{0}, m4), bn); }),
              [&]() -> AlVal {
                return xa_be_leaf_rw_r5u64_mod_blk_p(ref, an, v, bn, bn, int64_t{5});
              }
            );
          }();
        }
      );
    }
  );
}

/// Walk up to `fuel` single-predecessor hops from `cur` to confirm `bn` is in `dead-blks` of a matched `u64-mod-match`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_mod_blk_p(auto ref, auto an, auto v, auto bn, auto cur, auto fuel) {
  if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto prs = xa_be_leaf_rw_refs_to(ref, cur);
    if (!(al_is_pair(prs) && al_is_null(al_tail(prs)))) {
      return nullptr;
    } else {
      const auto p0 = al_nth(int64_t{0}, al_head(prs));
      const auto mm = xa_be_leaf_rw_u64_mod_match(ref, an, p0, v);
      if (al_truthy(mm) && al_truthy(al_member(bn, al_nth(int64_t{0}, mm)))) {
        return true;
      } else {
        return xa_be_leaf_rw_r5u64_mod_blk_p(ref, an, v, bn, p0, al_fx_sub(fuel, int64_t{1}));
      }
    }
  }
}

/// True when `bn` is the fast arm of a matched `u64-lt0-match` on `v`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_lt_ok_p(auto ref, auto v, auto bn) {
  const auto prs = xa_be_leaf_rw_refs_to(ref, bn);
  return al_and(
    al_is_pair(prs),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_tail(prs)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto m = xa_be_leaf_rw_u64_lt0_match(ref, al_nth(int64_t{0}, al_head(prs)), v);
            return al_and(m, [&]() -> AlVal { return al_equal(al_nth(int64_t{0}, m), bn); });
          }();
        }
      );
    }
  );
}

/// True when every use of tag `tn = (l.and w 7)` is `(l.eq tn 0|6)` feeding ONLY matched guard / lt0 / mod / R4 `br`s.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_tag_ok_p(auto ref, auto an, auto v, auto w, auto tn) {
  return xa_be_leaf_rw_r5u64_tag_ss_p(ref, an, v, w, tn, xa_be_leaf_rw_sites(ref, tn));
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_tag_ss_p(auto ref, auto an, auto v, auto w, auto tn, auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else {
    const auto s = al_head(ss);
    const auto i = al_nth(int64_t{2}, s);
    const auto ok = al_and(
      al_eq(al_nth(int64_t{1}, s), al_sym("inst")),
      [&]() -> AlVal {
        return al_and(
          al_equal(xa_be_leaf_rw_op(i), "l.eq"),
          [&]() -> AlVal {
            return al_and(
              xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), tn),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  if (al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{0}))) {
                    return xa_be_leaf_rw_r5u64_eq0_brs_p(
                      ref,
                      an,
                      v,
                      w,
                      xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i))
                    );
                  } else if (al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{6}))) {
                    return xa_be_leaf_rw_r5u64_eq6_brs_p(ref, w, xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i)));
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
    return al_and(
      ok,
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5u64_tag_ss_p(ref, an, v, w, tn, al_tail(ss));
      }
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_eq0_brs_p(auto ref, auto an, auto v, auto w, auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else {
    const auto s = al_head(ss);
    const auto hn = al_nth(int64_t{0}, s);
    const auto tm = al_nth(int64_t{2}, s);
    return al_and(
      al_eq(al_nth(int64_t{1}, s), al_sym("term")),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_str(xa_air_term_op(tm)), "br"),
          [&]() -> AlVal {
            return al_and(
              ((!(al_is_null(xa_be_leaf_rw_int_guard_at(ref, hn, w)))) ||
                (!(al_is_null(xa_be_leaf_rw_u64_lt0_match(ref, hn, v)))) ||
                (!(al_is_null(xa_be_leaf_rw_u64_mod_match(ref, an, hn, v)))) ||
                (!(al_is_null(xa_be_leaf_rw_r4_match(ref, hn, v))))),
              [&]() -> AlVal {
                return xa_be_leaf_rw_r5u64_eq0_brs_p(ref, an, v, w, al_tail(ss));
              }
            );
          }
        );
      }
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_eq6_brs_p(auto ref, auto w, auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else {
    const auto s = al_head(ss);
    const auto n1 = al_nth(int64_t{0}, s);
    const auto tm = al_nth(int64_t{2}, s);
    const auto prs = xa_be_leaf_rw_refs_to(ref, n1);
    const auto g = al_if((al_is_pair(prs) && al_is_null(al_tail(prs))), [&]() { return xa_be_leaf_rw_int_guard_at(ref, al_nth(int64_t{0}, al_head(prs)), w); }, [&]() { return nullptr; });
    return al_and(
      al_eq(al_nth(int64_t{1}, s), al_sym("term")),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_str(xa_air_term_op(tm)), "br"),
          [&]() -> AlVal {
            return al_and(
              g,
              [&]() -> AlVal {
                return al_and(
                  al_equal(al_nth(int64_t{1}, g), n1),
                  [&]() -> AlVal {
                    return xa_be_leaf_rw_r5u64_eq6_brs_p(ref, w, al_tail(ss));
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

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_or_mod_p(auto ref, auto an, auto v, auto ov) {
  const auto ss = xa_be_leaf_rw_sites(ref, ov);
  const auto ti = [&]() -> AlVal {
    if (al_is_pair(ss) &&
      al_is_null(al_tail(ss)) &&
      al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")) &&
      al_equal(xa_be_leaf_rw_op(al_nth(int64_t{2}, al_head(ss))), "l.and") &&
      al_truthy(xa_be_leaf_rw_imm_p(
        xa_be_leaf_rw_arg(al_nth(int64_t{2}, al_head(ss)), int64_t{1}),
        int64_t{7}
      ))) {
      return xa_be_leaf_rw_d0(al_nth(int64_t{2}, al_head(ss)));
    } else {
      return nullptr;
    }
  }();
  const auto cs = al_if(al_truthy(ti), [&]() { return xa_be_leaf_rw_sites(ref, ti); }, [&]() { return nullptr; });
  const auto ci = [&]() -> AlVal {
    if (al_is_pair(cs) &&
      al_is_null(al_tail(cs)) &&
      al_eq(al_nth(int64_t{1}, al_head(cs)), al_sym("inst")) &&
      al_equal(xa_be_leaf_rw_op(al_nth(int64_t{2}, al_head(cs))), "l.eq") &&
      al_truthy(xa_be_leaf_rw_imm_p(
        xa_be_leaf_rw_arg(al_nth(int64_t{2}, al_head(cs)), int64_t{1}),
        int64_t{0}
      ))) {
      return xa_be_leaf_rw_d0(al_nth(int64_t{2}, al_head(cs)));
    } else {
      return nullptr;
    }
  }();
  const auto bs = al_if(al_truthy(ci), [&]() { return xa_be_leaf_rw_sites(ref, ci); }, [&]() { return nullptr; });
  return (al_is_pair(bs) &&
    al_is_null(al_tail(bs)) &&
    al_eq(al_nth(int64_t{1}, al_head(bs)), al_sym("term")) &&
    (!(al_is_null(xa_be_leaf_rw_u64_mod_match(ref, an, al_nth(int64_t{0}, al_head(bs)), v)))));
}

/// Apply all consumer rewrites for `v` in `cm`: exempt `int` guards, unsigned `< 0` diamonds, positive `rt_mod2`
/// diamonds, R4 `rt_w1d_val_to_low_u64` diamonds, and bare `rt_w1d_val_to_low_u64` calls.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_consumers(auto ref, auto an, auto ks) {
  if (al_is_null(ks)) {
    return ref;
  } else {
    const auto r1 = xa_be_leaf_rw_r5u64_cons_v(ref, an, al_head(ks));
    if (al_eq(r1, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_r5u64_consumers(r1, an, al_tail(ks));
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_cons_v(auto ref, auto an, auto v) {
  const auto ws = xa_be_leaf_rw_r5u64_words(xa_be_leaf_rw_sites(ref, v), nullptr);
  const auto gs = xa_be_leaf_rw_r5u64_guards(ref, ws, nullptr);
  const auto r1 = xa_be_leaf_rw_fold_guards(ref, gs);
  const auto r2 = xa_be_leaf_rw_r5u64_lt0s(r1, v, al_get(r1, "order"));
  const auto r3 = xa_be_leaf_rw_r5u64_mods(r2, an, v, al_get(r2, "order"));
  const auto r4 = [&]() -> AlVal {
    if (al_eq(r3, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_collapse_q(
        r3,
        v,
        xa_be_leaf_rw_diamond_heads(r3, v, al_get(r3, "order"), nullptr, nullptr)
      );
    }
  }();
  const auto r5 = al_if(al_eq(r4, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return xa_be_leaf_rw_r5u64_bare_unbox(r4, v, xa_be_leaf_rw_sites(r4, v)); });
  if (al_eq(r5, al_sym("fail"))) {
    return al_sym("fail");
  } else {
    const auto ts = xa_be_leaf_rw_r5u64_wtags(r5, ws, nullptr);
    const auto sw = xa_append_fast(xa_be_leaf_rw_tag_eqs(r5, ts, nullptr), xa_append_fast(ts, ws));
    return xa_be_leaf_rw_sweep(r5, sw);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_words(auto ss, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else if (al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")) &&
    al_equal(xa_be_leaf_rw_op(al_nth(int64_t{2}, al_head(ss))), "l.val.bits")) {
    return xa_be_leaf_rw_r5u64_words(
      al_tail(ss),
      al_cons(xa_be_leaf_rw_d0(al_nth(int64_t{2}, al_head(ss))), acc)
    );
  } else {
    return xa_be_leaf_rw_r5u64_words(al_tail(ss), acc);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_guards(auto ref, auto ws, auto acc) {
  if (al_is_null(ws)) {
    return acc;
  } else {
    const auto g = xa_be_leaf_rw_int_guard(ref, al_head(ws));
    return xa_be_leaf_rw_r5u64_guards(
      ref,
      al_tail(ws),
      [&]() -> AlVal {
        if (al_truthy(g) &&
          (!(al_truthy(xa_be_leaf_rw_r5u64_guard_has_p(acc, al_nth(int64_t{0}, g)))))) {
          return al_cons(g, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_guard_has_p(auto gs, auto hn) {
  if (al_is_null(gs)) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{0}, al_head(gs)), hn)) {
    return true;
  } else {
    return xa_be_leaf_rw_r5u64_guard_has_p(al_tail(gs), hn);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_lt0s(auto ref, auto v, auto ns) {
  if (al_is_null(ns)) {
    return ref;
  } else {
    const auto m = xa_be_leaf_rw_u64_lt0_match(ref, al_head(ns), v);
    if (al_is_null(m)) {
      return xa_be_leaf_rw_r5u64_lt0s(ref, v, al_tail(ns));
    } else {
      const auto r1 = xa_be_leaf_rw_set_term(
        ref,
        al_head(ns),
        xa_air_mk_term("jump", al_list(al_nth(int64_t{2}, m)), nullptr, nullptr)
      );
      const auto r2 = xa_be_leaf_rw_sweep(
        xa_be_leaf_rw_prune(r1),
        al_list(al_nth(int64_t{3}, m), al_nth(int64_t{4}, m), al_nth(int64_t{5}, m))
      );
      return xa_be_leaf_rw_r5u64_lt0s(
        xa_be_leaf_rw_log(r2, al_list(al_sym("r5u64lt0"), al_head(ns))),
        v,
        al_tail(ns)
      );
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_mods(auto ref, auto an, auto v, auto ns) {
  if (al_is_null(ns)) {
    return ref;
  } else {
    const auto m = xa_be_leaf_rw_u64_mod_match(ref, an, al_head(ns), v);
    if (al_is_null(m)) {
      return xa_be_leaf_rw_r5u64_mods(ref, an, v, al_tail(ns));
    } else {
      const auto hn = al_head(ns);
      const auto hb = xa_be_leaf_rw_blk(ref, hn);
      const auto dblks = al_nth(int64_t{0}, m);
      const auto jn = al_nth(int64_t{1}, m);
      const auto dn = al_nth(int64_t{2}, m);
      const auto dk = al_nth(int64_t{3}, m);
      const auto fr = xa_be_leaf_rw_freshes(
        ref,
        al_list(
          al_cat(hn, "_umw"),
          al_cat(hn, "_umd"),
          al_cat(hn, "_umr"),
          al_cat(hn, "_ums"),
          al_cat(hn, "_umf")
        ),
        nullptr
      );
      const auto dw = al_nth(int64_t{0}, al_head(fr));
      const auto di = al_nth(int64_t{1}, al_head(fr));
      const auto rm = al_nth(int64_t{2}, al_head(fr));
      const auto sh = al_nth(int64_t{3}, al_head(fr));
      const auto fx = al_nth(int64_t{4}, al_head(fr));
      const auto add_is = [&]() -> AlVal {
        if (!al_is_null(dk)) {
          return al_list(
            xa_be_leaf_rw_mk(
              rm,
              "i64",
              "l.urem",
              al_list(al_list(al_sym("var"), v), al_list(al_sym("imm-i"), dk))
            ),
            xa_be_leaf_rw_mk(
              sh,
              "i64",
              "l.shl",
              al_list(al_list(al_sym("var"), rm), al_list(al_sym("imm-i"), int64_t{3}))
            ),
            xa_be_leaf_rw_mk(fx, "val", "l.fix.word", al_list(al_list(al_sym("var"), sh)))
          );
        } else {
          return al_list(
            xa_be_leaf_rw_mk(dw, "i64", "l.val.bits", al_list(al_list(al_sym("var"), dn))),
            xa_be_leaf_rw_mk(
              di,
              "i64",
              "l.sar",
              al_list(al_list(al_sym("var"), dw), al_list(al_sym("imm-i"), int64_t{3}))
            ),
            xa_be_leaf_rw_mk(
              rm,
              "i64",
              "l.urem",
              al_list(al_list(al_sym("var"), v), al_list(al_sym("var"), di))
            ),
            xa_be_leaf_rw_mk(
              sh,
              "i64",
              "l.shl",
              al_list(al_list(al_sym("var"), rm), al_list(al_sym("imm-i"), int64_t{3}))
            ),
            xa_be_leaf_rw_mk(fx, "val", "l.fix.word", al_list(al_list(al_sym("var"), sh)))
          );
        }
      }();
      const auto r1 = xa_be_leaf_rw_put_blk(
        al_tail(fr),
        xa_be_leaf_rb_mk(
          hn,
          xa_be_leaf_rb_params(hb),
          xa_append_fast(xa_be_leaf_rb_insts(hb), add_is),
          xa_air_mk_term(
            "jump",
            al_list(al_list(al_sym("blk-ref"), jn, al_list(al_list(al_sym("var"), fx)))),
            nullptr,
            nullptr
          ),
          xa_be_leaf_rb_attrs(hb)
        )
      );
      const auto r2 = xa_be_leaf_rw_sweep(xa_be_leaf_rw_rm_blks(r1, dblks), xa_be_leaf_rw_r5u64_mods_sw(m));
      return xa_be_leaf_rw_r5u64_mods(
        xa_be_leaf_rw_log(r2, al_list(al_sym("r5u64add"), hn, rm, "l.urem", al_sym("add"))),
        an,
        v,
        al_tail(ns)
      );
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_mods_sw(auto m) {
  const auto base = al_list(al_nth(int64_t{4}, m), al_nth(int64_t{5}, m), al_nth(int64_t{7}, m));
  if (al_truthy(al_nth(int64_t{6}, m))) {
    return al_cons(al_nth(int64_t{6}, m), base);
  } else {
    return base;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_bare_unbox(auto ref, auto v, auto ss) {
  if (al_is_null(ss)) {
    return ref;
  } else {
    const auto s = al_head(ss);
    const auto i = al_nth(int64_t{2}, s);
    if (al_eq(al_nth(int64_t{1}, s), al_sym("inst")) &&
      al_equal(xa_be_leaf_rw_rt_sym(i), "rt_w1d_val_to_low_u64") &&
      (xa_list_len(xa_air_inst_args(i)) == int64_t{2}) &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{1}), v))) {
      const auto dn = xa_be_leaf_rw_d0(i);
      return xa_be_leaf_rw_r5u64_bare_unbox(
        xa_be_leaf_rw_del_def(
          xa_be_leaf_rw_subst(ref, dn, al_list(al_sym("var"), v)),
          dn,
          al_sym("r5u64")
        ),
        v,
        al_tail(ss)
      );
    } else {
      return xa_be_leaf_rw_r5u64_bare_unbox(ref, v, al_tail(ss));
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_wtags(auto ref, auto ws, auto acc) {
  if (al_is_null(ws)) {
    return acc;
  } else {
    return xa_be_leaf_rw_r5u64_wtags(
      ref,
      al_tail(ws),
      xa_be_leaf_rw_r5u64_wt_sites(xa_be_leaf_rw_sites(ref, al_head(ws)), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_wt_sites(auto ss, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else if (al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")) &&
    (al_equal(xa_be_leaf_rw_op(al_nth(int64_t{2}, al_head(ss))), "l.and") ||
      al_equal(xa_be_leaf_rw_op(al_nth(int64_t{2}, al_head(ss))), "l.or"))) {
    return xa_be_leaf_rw_r5u64_wt_sites(
      al_tail(ss),
      al_cons(xa_be_leaf_rw_d0(al_nth(int64_t{2}, al_head(ss))), acc)
    );
  } else {
    return xa_be_leaf_rw_r5u64_wt_sites(al_tail(ss), acc);
  }
}

/// Rewrite non-negative `h.const` edge args into `cm` params, retype `cm` params/selects to `i64`, and substitute/delete boxes.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_edges(auto ref, auto cm, auto bm, auto ns) {
  if (al_is_null(ns)) {
    return ref;
  } else {
    const auto bn = al_head(ns);
    const auto tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, bn));
    const auto ntm = xa_air_mk_term(
      xa_air_term_op(tm),
      xa_be_leaf_rw_r5u64_eops(ref, cm, bm, xa_air_term_args(tm), nullptr),
      xa_air_term_src(tm),
      xa_air_term_attrs(tm)
    );
    return xa_be_leaf_rw_r5u64_edges(xa_be_leaf_rw_set_term(ref, bn, ntm), cm, bm, al_tail(ns));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_eops(auto ref, auto cm, auto bm, auto os, auto acc) {
  if (al_is_null(os)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(os)) && al_eq(al_head(al_head(os)), al_sym("blk-ref"))) {
    const auto b = xa_be_leaf_rw_blk(ref, al_nth(int64_t{1}, al_head(os)));
    return xa_be_leaf_rw_r5u64_eops(
      ref,
      cm,
      bm,
      al_tail(os),
      al_cons(al_list(
        al_sym("blk-ref"),
        al_nth(int64_t{1}, al_head(os)),
        xa_be_leaf_rw_r5u64_eargs(
          ref,
          cm,
          bm,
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
    return xa_be_leaf_rw_r5u64_eops(
      ref,
      cm,
      bm,
      al_tail(os),
      al_cons(al_list(
        al_sym("sw-arm"),
        al_nth(int64_t{1}, al_head(os)),
        al_list(
          al_sym("blk-ref"),
          al_nth(int64_t{1}, br),
          xa_be_leaf_rw_r5u64_eargs(
            ref,
            cm,
            bm,
            al_nth(int64_t{2}, br),
            xa_be_leaf_rb_params(b),
            nullptr
          )
        )
      ), acc)
    );
  } else {
    return xa_be_leaf_rw_r5u64_eops(ref, cm, bm, al_tail(os), al_cons(al_head(os), acc));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_eargs(auto ref, auto cm, auto bm, auto as, auto ps, auto acc) {
  if (al_is_null(as) || al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(as);
    const auto pn = al_head(al_head(ps));
    const auto na = [&]() -> AlVal {
      if (al_has(cm, pn)) {
        const auto c = xa_be_leaf_rw_r5u64_op(ref, cm, bm, a);
        if (al_truthy(c)) {
          return c;
        } else {
          return a;
        }
      } else {
        return a;
      }
    }();
    return xa_be_leaf_rw_r5u64_eargs(ref, cm, bm, al_tail(as), al_tail(ps), al_cons(na, acc));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_retype(auto ref, auto cm, auto bm, auto ks) {
  if (al_is_null(ks)) {
    return ref;
  } else {
    const auto v = al_head(ks);
    const auto k = al_get(cm, al_head(ks));
    return xa_be_leaf_rw_r5u64_retype(
      [&]() -> AlVal {
        if (al_eq(k, al_sym("param"))) {
          return xa_be_leaf_rw_retype_param(ref, v, "i64");
        } else if (al_eq(k, al_sym("sel"))) {
          const auto si = xa_be_leaf_rw_dinst(ref, v);
          return xa_be_leaf_rw_retype_dst(
            ref,
            v,
            "i64",
            al_list(
              xa_be_leaf_rw_arg(si, int64_t{0}),
              xa_be_leaf_rw_r5u64_op(ref, cm, bm, xa_be_leaf_rw_arg(si, int64_t{1})),
              xa_be_leaf_rw_r5u64_op(ref, cm, bm, xa_be_leaf_rw_arg(si, int64_t{2}))
            )
          );
        } else {
          return ref;
        }
      }(),
      cm,
      bm,
      al_tail(ks)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_del_boxes(auto ref, auto cm, auto bm, auto ks) {
  if (al_is_null(ks)) {
    return ref;
  } else {
    const auto v = al_head(ks);
    if (al_eq(al_get(cm, v), al_sym("box")) && al_truthy(xa_be_leaf_rw_dinst(ref, v))) {
      return xa_be_leaf_rw_r5u64_del_boxes(
        xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(ref, v, al_get(bm, v)), v, al_sym("r5u64")),
        cm,
        bm,
        al_tail(ks)
      );
    } else {
      return xa_be_leaf_rw_r5u64_del_boxes(ref, cm, bm, al_tail(ks));
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64_rp(auto rp, auto cm, auto bm, auto ks) {
  if (al_is_null(ks)) {
    return rp;
  } else {
    const auto v = al_head(ks);
    const auto k = al_get(cm, v);
    const auto rn = [&]() -> AlVal {
      if (al_eq(k, al_sym("box"))) {
        return xa_be_leaf_rw_vname(al_get(bm, v));
      } else {
        return v;
      }
    }();
    return xa_be_leaf_rw_r5u64_rp(
      al_if((al_truthy(rn) && (!(al_has(rp, rn)))), [&]() { return al_put(rp, rn, al_sym("unsigned")); }, [&]() { return rp; }),
      cm,
      bm,
      al_tail(ks)
    );
  }
}

/// (R5u64) Promote the maximal closed network of `rt_w1d_u64_to_val`/`rt_u64_to_val` boxes, `val` block parameters,
/// and `val` selects whose every use is an R4 `rt_w1d_val_to_low_u64` diamond, bare `rt_w1d_val_to_low_u64`, exempt
/// `int` guard, unsigned `< 0` diamond, positive-fixnum `rt_mod2` diamond (with W1/W2 witness), or C `-> u64` `ret`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64(auto ref) {
  const auto bm = xa_be_leaf_rw_r5u64_boxes(ref, al_get(ref, "order"), AlMap{});
  if (al_len(bm) == int64_t{0}) {
    return al_sym("fail");
  } else {
    const auto ra = xa_be_leaf_rw_an(ref);
    const auto ref1 = al_head(ra);
    const auto an = al_tail(ra);
    const auto cm0 = xa_be_leaf_rw_r5u64_grow(ref1, bm, xa_be_leaf_rw_r5u64_seed(al_map_keys(bm), AlMap{}));
    const auto cm = al_if(al_eq(an, al_sym("fail")), [&]() { return AlMap{}; }, [&]() { return xa_be_leaf_rw_r5u64_prune(ref1, an, bm, cm0); });
    if (al_len(cm) == int64_t{0}) {
      return al_sym("fail");
    } else {
      const auto ks = al_map_keys(cm);
      const auto r1 = xa_be_leaf_rw_r5u64_consumers(ref1, an, ks);
      const auto r2 = al_if(al_eq(r1, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return xa_be_leaf_rw_r5u64_edges(r1, cm, bm, al_get(r1, "order")); });
      const auto r3 = al_if(al_eq(r2, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return xa_be_leaf_rw_r5u64_retype(r2, cm, bm, ks); });
      const auto c3 = al_and(
        (!(al_eq(r3, al_sym("fail")))),
        [&]() -> AlVal {
          return xa_be_leaf_rw_closure_empty_p(r3, ks);
        }
      );
      const auto r4 = al_if(al_truthy(c3), [&]() { return xa_be_leaf_rw_r5u64_del_boxes(r3, cm, bm, ks); }, [&]() { return al_sym("fail"); });
      if (al_eq(r4, al_sym("fail")) ||
        (!(al_truthy(xa_be_leaf_rw_closure_empty_p(r4, xa_be_leaf_rw_f64_live(r4, ks)))))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_rw_dirty(
          xa_be_leaf_rw_log(
            al_put(r4, "rp", xa_be_leaf_rw_r5u64_rp(al_get(r4, "rp"), cm, bm, ks)),
            al_list(al_sym("r5u64"), ks)
          )
        );
      }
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
  const auto cached = al_get(ref, "r6-an");
  const auto ctch = al_if((!al_is_null(cached)), [&]() { return al_get(ref, "r6-tch"); }, [&]() { return nullptr; });
  const auto ra = al_if((!al_is_null(cached)), [&]() { return al_cons(ref, cached); }, [&]() { return xa_be_leaf_rw_an(ref); });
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
  const auto chk_p = al_and(
    plan,
    [&]() -> AlVal {
      return ((al_len(al_str(al_head(plan))) >= int64_t{3}) &&
        al_equal(al_sub(al_str(al_head(plan)), int64_t{0}, int64_t{3}), "chk"));
    }
  );
  const auto tm = [&]() -> AlVal {
    if (!al_truthy(chk_p)) {
      return nullptr;
    } else if (!al_is_null(ctch)) {
      return ctch;
    } else {
      return xa_be_leaf_rw_touched(ref1);
    }
  }();
  if (al_is_null(plan)) {
    return al_sym("fail");
  } else if (al_truthy(chk_p) &&
    (al_has(tm, bn) || al_truthy(xa_be_leaf_rw_nonpre_blk_at_p(ref1, an, bn, b)))) {
    return al_sym("fail");
  } else {
    const auto r2 = xa_be_leaf_rw_dirty(
      xa_be_leaf_rw_log(
        xa_be_leaf_rw_conv_add(xa_be_leaf_rw_r6_apply(ref1, bn, b, v, plan), bn),
        al_list(al_sym("r6"), bn, al_head(plan))
      )
    );
    if (al_eq(an, al_sym("fail"))) {
      return r2;
    } else {
      return al_put(al_put(r2, "r6-an", an), "r6-tch", al_if(al_is_null(tm), [&]() { return ctch; }, [&]() { return tm; }));
    }
  }
}

/// Seed the R6 caches of ref once before a run of R6 attempts: the interval analysis and the touched-effect map of the
/// current CFG, so attempts the gate rejects (which keep the previous state) do not recompute them.
[[nodiscard]] AlVal xa_be_leaf_rw_r6_seed(auto ref) {
  const auto ra = xa_be_leaf_rw_an(ref);
  const auto r1 = al_head(ra);
  const auto an = al_tail(ra);
  if (al_eq(an, al_sym("fail"))) {
    return r1;
  } else {
    const auto tr = xa_be_leaf_rw_touched_res(r1);
    return al_put(al_put(al_head(tr), "r6-an", an), "r6-tch", al_tail(tr));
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

/// Split instruction list `is` at target instruction `ins`: returns `(pre . post)` with `(car post) == ins`, or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r9g_split(auto is, auto ins, auto pre) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_eq(al_head(is), ins)) {
    return al_cons(al_reverse(pre), is);
  } else {
    return xa_be_leaf_rw_r9g_split(al_tail(is), ins, al_cons(al_head(is), pre));
  }
}

/// True when every instruction in `pre` is replayable in PRE under `ref` and `an` (PRE_OPS, `bigs`, or witnessed division).
[[nodiscard]] AlVal xa_be_leaf_rw_r9g_pre_ok_p(auto ref, auto an, auto dbn, auto pre) {
  if (al_is_null(pre)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_pre_inst_p(al_head(pre))) ||
    al_truthy(xa_be_leaf_rw_pre_big_p(ref, al_head(pre))) ||
    ((!(al_eq(an, al_sym("fail")))) &&
      (!(al_is_null(xa_be_leaf_rw_div_wit(ref, an, dbn, al_head(pre))))))) {
    return xa_be_leaf_rw_r9g_pre_ok_p(ref, an, dbn, al_tail(pre));
  } else {
    return nullptr;
  }
}

/// True when a `('w2 . t)` witness on `dv = (l.sar w 3)` either comes from a loop-header parameter (where MIR `zwalk`
/// fails closed on revisited loop labels) OR its `l.sar` is defined in a block NOT dominated by the W2 branch (so the
/// `sar` is hoisted above the zero-test and MIR `wwalk` walks past the test on the shifted register).
[[nodiscard]] AlVal xa_be_leaf_rw_r9g_sar_loop_p(auto ref, auto an, auto dbn, auto dv) {
  const auto dv0 = xa_be_leaf_rw_alias_src(ref, dv, int64_t{8});
  const auto sd = xa_be_leaf_rw_def(ref, dv0);
  const auto si = al_if((al_truthy(sd) && (!(al_eq(al_tail(sd), al_sym("param"))))), [&]() { return al_tail(sd); }, [&]() { return nullptr; });
  const auto w = [&]() -> AlVal {
    if (al_truthy(si) &&
      al_equal(xa_be_leaf_rw_op(si), "l.sar") &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, int64_t{1}), int64_t{3}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  const auto cfg = al_if((al_truthy(w) && (!(al_eq(an, al_sym("fail"))))), [&]() { return al_get(an, "cfg"); }, [&]() { return nullptr; });
  const auto k = al_if(al_truthy(cfg), [&]() { return xa_be_leaf_iv_ckey(cfg, w); }, [&]() { return nullptr; });
  const auto d = al_if(al_truthy(k), [&]() { return xa_be_leaf_rw_def(ref, k); }, [&]() { return nullptr; });
  const auto bi = al_if((al_truthy(d) && al_eq(al_tail(d), al_sym("param"))), [&]() { return xa_be_leaf_iv_bidx(an, al_head(d)); }, [&]() { return nullptr; });
  const auto sbi = al_if((al_truthy(cfg) && al_truthy(sd)), [&]() { return xa_be_leaf_iv_bidx(an, al_head(sd)); }, [&]() { return nullptr; });
  const auto w2_ok = al_and(
    sbi,
    [&]() -> AlVal {
      return xa_be_leaf_rw_r9g_w2_doms_sar_p(ref, an, sbi, dbn, dv0);
    }
  );
  return al_or(
    al_and(bi, [&]() -> AlVal { return al_has(al_get(an, "loops"), bi); }),
    [&]() -> AlVal {
      return (!al_truthy(w2_ok));
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_r9g_w2_doms_sar_p(auto ref, auto an, auto sbi, auto dbn, auto dv0) {
  return xa_be_leaf_rw_r9g_w2ds_ns(ref, an, sbi, dbn, dv0, al_get(ref, "order"));
}

[[nodiscard]] AlVal xa_be_leaf_rw_r9g_w2ds_ns(auto ref, auto an, auto sbi, auto dbn, auto dv0, auto ns) {
  if (al_is_null(ns)) {
    return nullptr;
  } else {
    const auto tn = al_head(ns);
    const auto m = xa_be_leaf_rw_w2_at(ref, an, dbn, dv0, tn);
    const auto tbi = al_if(al_truthy(m), [&]() { return xa_be_leaf_iv_bidx(an, tn); }, [&]() { return nullptr; });
    if (al_truthy(m) &&
      al_truthy(tbi) &&
      al_truthy(xa_be_leaf_iv_dom_p(al_get(an, "idom"), tbi, sbi))) {
      return true;
    } else {
      return xa_be_leaf_rw_r9g_w2ds_ns(ref, an, sbi, dbn, dv0, al_tail(ns));
    }
  }
}

/// (R9g) Guarded division W2 injection at `touched-effect == false` for 64-bit `l.sdiv`/`l.srem`/`l.udiv`/`l.urem` `dn`
/// whose variable divisor `dv` has no W1/W2 witness (or a loop-header / hoisted-sar `('w2 . t)` witness whose MIR
/// `wwalk`/`zwalk` fails closed): splits block `dbn` right before `dn` into `(br (l.ne dv 0) ok bail)` where `bail` is
/// cold `(trap "leaf_bail")` and `ok` holds `dn` and the block's tail, giving both AIR `R9` and the independent
/// x86-64/AArch64 MIR verifiers a textbook dominating `('w2 . nil)` nonzero witness with zero `#DE` risk.
[[nodiscard]] AlVal xa_be_leaf_rw_r9g(auto ref, auto dn) {
  const auto ra = xa_be_leaf_rw_an(ref);
  const auto ref1 = al_head(ra);
  const auto an = al_tail(ra);
  const auto d = xa_be_leaf_rw_def(ref1, dn);
  const auto dbn = al_if((al_truthy(d) && (!(al_eq(al_tail(d), al_sym("param"))))), [&]() { return al_head(d); }, [&]() { return nullptr; });
  const auto ins = al_if(al_truthy(dbn), [&]() { return al_tail(d); }, [&]() { return nullptr; });
  const auto op = al_if(al_truthy(ins), [&]() { return xa_be_leaf_rw_op(ins); }, [&]() { return ""; });
  const auto dv = [&]() -> AlVal {
    if (al_truthy(ins) &&
      al_truthy(xa_be_x64_leaf_in_p(op, sexp("l.sdiv", "l.srem", "l.udiv", "l.urem"))) &&
      al_equal(xa_be_leaf_rw_dty(ins), "i64")) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ins, int64_t{1}));
    } else {
      return nullptr;
    }
  }();
  const auto wit = al_if(al_truthy(dv), [&]() { return xa_be_leaf_rw_div_wit(ref1, an, dbn, ins); }, [&]() { return nullptr; });
  const auto need = al_and(
    dv,
    [&]() -> AlVal {
      return al_or(
        al_is_null(wit),
        [&]() -> AlVal {
          return al_and(
            al_eq(al_head(wit), al_sym("w2")),
            [&]() -> AlVal {
              return al_and(
                al_tail(wit),
                [&]() -> AlVal {
                  return xa_be_leaf_rw_r9g_sar_loop_p(ref1, an, dbn, dv);
                }
              );
            }
          );
        }
      );
    }
  );
  const auto b = al_if(al_truthy(need), [&]() { return xa_be_leaf_rw_blk(ref1, dbn); }, [&]() { return nullptr; });
  const auto sp = al_if(al_truthy(b), [&]() { return xa_be_leaf_rw_r9g_split(xa_be_leaf_rb_insts(b), ins, nullptr); }, [&]() { return nullptr; });
  if (al_is_null(sp) ||
    al_has(xa_be_leaf_rw_touched(ref1), dbn) ||
    (!(al_truthy(xa_be_leaf_rw_r9g_pre_ok_p(ref1, an, dbn, al_head(sp)))))) {
    return al_sym("fail");
  } else {
    const auto fr = xa_be_leaf_rw_freshes(
      ref1,
      al_list(al_cat(dn, "_r9gc"), al_cat(dn, "_r9go"), al_cat(dn, "_r9gb")),
      nullptr
    );
    const auto cn = al_nth(int64_t{0}, al_head(fr));
    const auto okn = al_nth(int64_t{1}, al_head(fr));
    const auto bln = al_nth(int64_t{2}, al_head(fr));
    const auto ci = xa_be_leaf_rw_mk(
      cn,
      "b1",
      "l.ne",
      al_list(al_list(al_sym("var"), dv), al_list(al_sym("imm-i"), int64_t{0}))
    );
    const auto r1 = xa_be_leaf_rw_put_blk(
      al_tail(fr),
      xa_be_leaf_rb_mk(
        dbn,
        xa_be_leaf_rb_params(b),
        xa_append_fast(al_head(sp), al_list(ci)),
        xa_air_mk_term(
          "br",
          al_list(
            al_list(al_sym("var"), cn),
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
      xa_be_leaf_rb_mk(okn, nullptr, al_tail(sp), xa_be_leaf_rb_term(b), nullptr)
    );
    const auto r3 = xa_be_leaf_rw_put_blk(
      r2,
      xa_be_leaf_rb_mk(bln, nullptr, nullptr, xa_be_leaf_rw_bail_term(), al_list("cold"))
    );
    const auto r4 = al_put(r3, "order", xa_be_leaf_rw_splice(al_get(r3, "order"), dbn, al_list(dbn, okn, bln)));
    return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r4, al_list(al_sym("r9g"), dbn, okn, bln, dn)));
  }
}

