// [Alien pure view (cpp) | 83 fns, 0 structs | 0 effectful]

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
template <std::size_t I, typename C> inline auto al_at_c(const C& c) {
  using D = std::decay_t<C>;
  if constexpr (requires { std::tuple_size<D>::value; }) {
    if constexpr (I < std::tuple_size_v<D>) return std::get<I>(c);
    else return AlVal{};
  } else { return al_at(c, static_cast<int64_t>(I)); }
}
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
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

[[nodiscard]] AlVal xa_air_r16ds_union_m(auto a, auto b);
[[nodiscard]] bool xa_air_r16ds_one_use_p(std::string nm, auto um, auto ext_m);
[[nodiscard]] AlVal xa_air_r16_ref_nm(auto ref);
[[nodiscard]] AlVal xa_air_r16_ref_args(auto ref);
[[nodiscard]] AlVal xa_air_r16ds_map_fns(auto fns, auto acc);

/// AIR-L verifier helper for `v.pack` / `v.packh` (hosted in `xa_air_opt_r7` to keep `xa_air_verify` under 3000 LOC).
[[nodiscard]] AlVal xa_air_v_check_pack(std::string opstr, int64_t ndsts, auto d0ty, auto args, auto valtbl, auto fn_name, auto blk_name, auto src, auto errs) {
  const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
  const auto mty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; });
  const auto a0 = al_if((al_truthy(has_ty) && (xa_list_len(args) == int64_t{3})), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
  const auto a1 = al_if((al_truthy(has_ty) && (xa_list_len(args) == int64_t{3})), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; });
  const auto t0 = al_if(al_is_null(a0), [&]() { return nullptr; }, [&]() { return xa_air_v_op_type(a0, valtbl); });
  const auto t1 = al_if(al_is_null(a1), [&]() { return nullptr; }, [&]() { return xa_air_v_op_type(a1, valtbl); });
  const auto e1 = [&]() -> AlVal {
    if ((ndsts == int64_t{1}) &&
      al_truthy(has_ty) &&
      al_truthy(xa_air_v_vec_type_p(d0ty)) &&
      al_equal(al_str(al_nth(int64_t{1}, d0ty)), "f64") &&
      (al_equal(al_nth(int64_t{2}, d0ty), int64_t{2}) ||
        (al_equal(opstr, "v.pack") && al_equal(al_nth(int64_t{2}, d0ty), int64_t{4}))) &&
      al_truthy(xa_air_type_eq_p(d0ty, mty))) {
      return errs;
    } else {
      return xa_air_v_push_err(
        errs,
        fn_name,
        blk_name,
        src,
        al_cat(opstr, " must produce (vec f64 2|4) matching imm-type")
      );
    }
  }();
  const auto v2ty = al_list(al_sym("vec"), "f64", int64_t{2});
  const auto ok_lanes = [&]() -> AlVal {
    if (al_equal(opstr, "v.packh")) {
      return al_and(
        (!al_is_null(t0)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(t1)),
            [&]() -> AlVal {
              return al_and(xa_air_type_eq_p(t0, v2ty), [&]() -> AlVal { return xa_air_type_eq_p(t1, v2ty); });
            }
          );
        }
      );
    } else if (al_truthy(xa_air_v_vec_type_p(d0ty)) && al_equal(al_nth(int64_t{2}, d0ty), int64_t{4})) {
      return al_and(
        (!al_is_null(t0)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(t1)),
            [&]() -> AlVal {
              return al_and(xa_air_type_eq_p(t0, v2ty), [&]() -> AlVal { return xa_air_type_eq_p(t1, v2ty); });
            }
          );
        }
      );
    } else {
      return al_and(
        (!al_is_null(t0)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(t1)),
            [&]() -> AlVal {
              return al_or(
                (al_equal(al_str(t0), "f64") && al_equal(al_str(t1), "f64")),
                [&]() -> AlVal {
                  return al_and(xa_air_type_eq_p(t0, v2ty), [&]() -> AlVal { return xa_air_type_eq_p(t1, v2ty); });
                }
              );
            }
          );
        }
      );
    }
  }();
  if (al_truthy(ok_lanes)) {
    return e1;
  } else {
    return xa_air_v_push_err(e1, fn_name, blk_name, src, al_cat(opstr, " operand type mismatch"));
  }
}

/// True when `vnm:i64` is directly defined by `(= (vnm i64) (l.sext (type i64) x:i32))` in `blocks`.
// local
[[nodiscard]] bool xa_air_r16fw_sext32_p(std::string vnm, auto valtbl, std::vector<AlVal> blocks) {
  const auto se = al_get(valtbl, vnm);
  const auto sb = al_if(al_is_null(se), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{3}, se); });
  const auto si = al_if(al_is_null(se), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{4}, se); });
  return (al_is_int(sb) &&
    (sb >= int64_t{0}) &&
    al_is_int(si) &&
    (si >= int64_t{0}) &&
    al_truthy([&]() -> AlVal {
      const auto sins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, sb)), si);
      const auto sas = xa_air_inst_args(sins);
      return (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(sins)), "l.sext") &&
        (xa_list_len(sas) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, sas)), al_sym("imm-type")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, sas))), "i64") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sas)), al_sym("var")) &&
        al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, sas), valtbl)), "i32"));
    }()));
}

// local
[[nodiscard]] bool xa_air_r16fw_op_i32_p(auto op, auto valtbl, std::vector<AlVal> blocks) {
  const auto tg = xa_air_v_op_tag(op);
  if (al_eq(tg, al_sym("var"))) {
    return xa_air_r16fw_sext32_p(xa_air_v_op_arg1(op), valtbl, blocks);
  } else if (al_eq(tg, al_sym("imm-i")) && al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)))) {
    return ((xa_air_v_op_arg1(op) >= int64_t{-2147483648}) &&
      (xa_air_v_op_arg1(op) <= int64_t{2147483647}));
  } else {
    return false;
  }
}

// local
[[nodiscard]] int64_t xa_air_r16fw_pidx(auto ps, std::string nm, int64_t i) {
  if (al_is_null(ps)) {
    return int64_t{-1};
  } else if (al_equal(xa_air_v_param_name(al_head(ps)), nm)) {
    return i;
  } else {
    return xa_air_r16fw_pidx(al_tail(ps), nm, al_fx_add(i, int64_t{1}));
  }
}

// local
[[nodiscard]] int64_t xa_air_r16fw_ops_ok(auto ops, std::string bnm, int64_t pidx, auto valtbl, std::vector<AlVal> blocks, int64_t cnt) {
  if (al_is_null(ops)) {
    return cnt;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(a)), bnm)) {
      const auto as = xa_air_v_op_arg2(a);
      if ((pidx < xa_list_len(as)) && xa_air_r16fw_op_i32_p(al_nth(pidx, as), valtbl, blocks)) {
        return xa_air_r16fw_ops_ok(al_tail(ops), bnm, pidx, valtbl, blocks, al_fx_add(cnt, int64_t{1}));
      } else {
        return int64_t{-1};
      }
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r16fw_ops_ok(
        al_cons(al_nth(int64_t{2}, a), al_tail(ops)),
        bnm,
        pidx,
        valtbl,
        blocks,
        cnt
      );
    } else {
      return xa_air_r16fw_ops_ok(al_tail(ops), bnm, pidx, valtbl, blocks, cnt);
    }
  }
}

// local
[[nodiscard]] int64_t xa_air_r16fw_edges_ok(std::vector<AlVal> blocks, int64_t b, int64_t nb, std::string bnm, int64_t pidx, auto valtbl, int64_t cnt) {
  if (b >= nb) {
    return cnt;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
    if (al_is_null(tm)) {
      return xa_air_r16fw_edges_ok(blocks, al_fx_add(b, int64_t{1}), nb, bnm, pidx, valtbl, cnt);
    } else {
      const auto c1 = xa_air_r16fw_ops_ok(xa_air_term_args(tm), bnm, pidx, valtbl, blocks, cnt);
      if (c1 < int64_t{0}) {
        return int64_t{-1};
      } else {
        return xa_air_r16fw_edges_ok(blocks, al_fx_add(b, int64_t{1}), nb, bnm, pidx, valtbl, c1);
      }
    }
  }
}

/// True when `vnm:i64` is a non-entry, non-handler, non-inst-target block param whose EVERY incoming edge
/// passes a direct `sext32` var or `i32`-range immediate (`[-2^31, 2^31-1]`, zero cyclic self-refs).
// local
[[nodiscard]] bool xa_air_r16fw_bp_i32_p(std::string vnm, auto valtbl, std::vector<AlVal> blocks) {
  const auto se = al_get(valtbl, vnm);
  const auto sb = al_if(al_is_null(se), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{3}, se); });
  const auto si = al_if(al_is_null(se), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{4}, se); });
  const auto nb = al_len(blocks);
  if (!(al_is_int(sb) && (sb > int64_t{0}) && (sb < nb) && ((!al_is_int(si)) || (si < int64_t{0})))) {
    return false;
  } else {
    const auto blk = al_vec_ref(blocks, sb);
    const auto bnm = al_str(xa_air_blk_name(blk));
    const auto ps = xa_air_blk_params(blk);
    const auto pidx = xa_air_r16fw_pidx(ps, vnm, int64_t{0});
    return ((pidx >= int64_t{0}) &&
      al_equal(al_str(xa_air_v_param_type(al_nth(pidx, ps))), "i64") &&
      (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) &&
      (!(al_has(xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{}), bnm))) &&
      (xa_air_r16fw_edges_ok(blocks, int64_t{0}, nb, bnm, pidx, valtbl, int64_t{0}) >= int64_t{1}));
  }
}

/// True when `w-nm` (operand of `l.fix.word`) is `(= (w-nm i64) (l.shl sx (i 3)))` where `sx:i64` is provably in `[-2^31, 2^31-1]`.
[[nodiscard]] bool xa_air_opt_r16_fixword_i32_p(std::string w_nm, auto valtbl, std::vector<AlVal> blocks) {
  const auto we = al_get(valtbl, w_nm);
  const auto wb = al_if(al_is_null(we), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{3}, we); });
  const auto wi = al_if(al_is_null(we), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{4}, we); });
  return (al_is_int(wb) &&
    (wb >= int64_t{0}) &&
    al_is_int(wi) &&
    (wi >= int64_t{0}) &&
    al_truthy([&]() -> AlVal {
      const auto wins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, wb)), wi);
      const auto wds = xa_air_inst_dsts(wins);
      const auto was = xa_air_inst_args(wins);
      return al_and(
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(wins)), "l.shl"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(wds),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_tail(wds)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_str(xa_air_v_dst_type(al_head(wds))), "i64"),
                    [&]() -> AlVal {
                      return al_and(
                        (xa_list_len(was) == int64_t{2}),
                        [&]() -> AlVal {
                          return al_and(
                            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, was)), al_sym("var")),
                            [&]() -> AlVal {
                              return al_and(
                                al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, was)), al_sym("imm-i")),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, was)), int64_t{3}),
                                    [&]() -> AlVal {
                                      return [&]() -> AlVal {
                                        const auto sx = xa_air_v_op_arg1(al_nth(int64_t{0}, was));
                                        return (xa_air_r16fw_sext32_p(sx, valtbl, blocks) || xa_air_r16fw_bp_i32_p(sx, valtbl, blocks));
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
    }()));
}

/// True when `ins` is `(l.fix.word w)` with explicit `(attr tag0 t)` (proves low 3 bits == 0, i.e., `"fix"`).
[[nodiscard]] bool xa_air_opt_r16_fixword_tag0_p(auto ins) {
  return (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.fix.word") &&
    al_truthy(xa_air_r5ub_tag0_true_p(xa_air_inst_attrs(ins))));
}

// local
[[nodiscard]] AlVal xa_air_r16il_small_cands(auto fns, auto ptw_m, auto bad_m, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto at = xa_air_fn_attrs(fn);
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto ok0 = al_and(
      al_has(ptw_m, nm),
      [&]() -> AlVal {
        return al_and(
          (!(al_has(bad_m, nm))),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_licm_tag_p(at, "loop-opt"),
              [&]() -> AlVal {
                return ((!(al_truthy(xa_air_v_has_attr_p(at, "opt-size")))) &&
                  (!(al_truthy(xa_air_v_has_attr_p(at, "wproof-body")))) &&
                  (!(al_truthy(xa_air_v_has_attr_p(at, "acr-preempt")))) &&
                  (!(al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))) &&
                  (!al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn))) &&
                  (xa_list_len(xa_air_fn_rets(fn)) == int64_t{1}) &&
                  (nb >= int64_t{1}) &&
                  (nb <= int64_t{24}) &&
                  (xa_list_len(xa_air_blk_params(al_at_c<0>(blocks))) == xa_list_len(xa_air_fn_params(fn))));
              }
            );
          }
        );
      }
    );
    const auto ni = [&]() -> AlVal {
      if (al_truthy(ok0)) {
        return xa_air_r3ip_blks_ok(
          blocks,
          int64_t{0},
          nb,
          xa_air_fn_valtbl(fn),
          xa_air_fn_blkidx(fn),
          int64_t{0}
        );
      } else {
        return int64_t{-1};
      }
    }();
    return xa_air_r16il_small_cands(
      al_tail(fns),
      ptw_m,
      bad_m,
      al_if(((ni >= int64_t{0}) && (ni <= int64_t{80})), [&]() { return al_put(acc, nm, al_cons(fn, ni)); }, [&]() { return acc; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r16il_loop(auto fn, auto cands, int64_t rem, int64_t budget) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto ceff = [&]() -> AlVal {
    const auto v = xa_air_fn_effects(fn);
    if (al_is_int(v)) {
      return v;
    } else {
      return int64_t{0};
    }
  }();
  if ((rem <= int64_t{0}) || (budget <= int64_t{0}) || (nb > int64_t{2400})) {
    return fn;
  } else {
    const auto hit = xa_air_opt_ll_find_site_ex(
      int64_t{0},
      nb,
      xa_air_fn_name(fn),
      xa_air_fn_rets(fn),
      ceff,
      blocks,
      xa_air_fn_valtbl(fn),
      cands,
      budget,
      int64_t{2600},
      nullptr
    );
    if (al_is_null(hit)) {
      return fn;
    } else {
      return xa_air_r16il_loop(
        xa_air_opt_ll_apply_pub(fn, hit),
        cands,
        al_fx_sub(rem, int64_t{1}),
        al_fx_sub(budget, al_nth(int64_t{4}, hit))
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r16il_map(auto fns, auto ptw_m, auto cands, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto at = xa_air_fn_attrs(fn);
    const auto blocks = xa_air_fn_blocks(fn);
    const auto ok = al_and(
      al_has(ptw_m, nm),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_licm_tag_p(at, "loop-opt"),
          [&]() -> AlVal {
            return ((!(al_truthy(xa_air_v_has_attr_p(at, "opt-size")))) &&
              (!(al_truthy(xa_air_v_has_attr_p(at, "wproof-body")))) &&
              (!(al_truthy(xa_air_v_has_attr_p(at, "acr-preempt")))) &&
              (!(al_truthy(xa_air_v_has_attr_p(at, "pure")))) &&
              (!(al_truthy(xa_air_v_has_attr_p(at, "noalloc")))) &&
              (!(al_truthy(xa_air_v_has_attr_p(at, "total")))) &&
              (!(al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, al_len(blocks))))));
          }
        );
      }
    );
    const auto f1 = al_if(al_truthy(ok), [&]() { return xa_air_r16il_loop(fn, cands, int64_t{24}, int64_t{1600}); }, [&]() { return fn; });
    const auto f2 = al_if(al_eq(f1, fn), [&]() { return fn; }, [&]() { return xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(xa_air_opt_r6_vec_len_opt_fn(f1))); });
    return xa_air_r16il_map(al_tail(fns), ptw_m, cands, al_cons(f2, acc));
  }
}

[[nodiscard]] AlVal xa_air_opt_r16_inl_leaf_pwf_fns(auto fns, auto ptw_m) {
  if (al_len(ptw_m) == int64_t{0}) {
    return fns;
  } else {
    const auto bad0 = al_tail(xa_air_r3lp_scan_c_fns(fns, AlMap{}, AlMap{}));
    const auto cands = xa_air_r16il_small_cands(fns, ptw_m, bad0, AlMap{});
    if (al_len(cands) == int64_t{0}) {
      return fns;
    } else {
      return xa_air_r16il_map(fns, ptw_m, cands, nullptr);
    }
  }
}

// local
[[nodiscard]] bool xa_air_r16ds_pure_or_load_p(auto ins) {
  return (al_is_null(xa_air_inst_facts(ins)) &&
    al_is_null(xa_air_inst_attrs(ins)) &&
    al_truthy([&]() -> AlVal {
      const auto op = al_str(xa_air_inst_op(ins));
      return (al_equal(op, "l.fadd") ||
        al_equal(op, "l.fsub") ||
        al_equal(op, "l.fmul") ||
        al_equal(op, "l.fdiv") ||
        al_equal(op, "l.fsqrt") ||
        al_equal(op, "l.fneg") ||
        al_equal(op, "l.fabs") ||
        al_equal(op, "l.bitcast") ||
        al_equal(op, "l.load") ||
        al_equal(op, "v.load") ||
        al_equal(op, "v.add") ||
        al_equal(op, "v.sub") ||
        al_equal(op, "v.mul") ||
        al_equal(op, "v.div") ||
        al_equal(op, "v.sqrt") ||
        al_equal(op, "v.broadcast") ||
        al_equal(op, "v.pack") ||
        al_equal(op, "v.packh") ||
        al_equal(op, "v.extract") ||
        al_equal(op, "l.add") ||
        al_equal(op, "l.sub") ||
        al_equal(op, "l.mul") ||
        al_equal(op, "l.sext") ||
        al_equal(op, "l.zext") ||
        al_equal(op, "l.trunc") ||
        al_equal(op, "h.const"));
    }()));
}

// local
[[nodiscard]] bool xa_air_r16ds_nostore_range_p(std::vector<AlVal> iv, int64_t lo, int64_t hi) {
  if (lo > hi) {
    return true;
  } else if (!(xa_air_r16ds_pure_or_load_p(al_vec_ref(iv, lo)))) {
    return false;
  } else {
    return xa_air_r16ds_nostore_range_p(iv, al_fx_add(lo, int64_t{1}), hi);
  }
}

/// Recursively collect all SSA `var` names referenced anywhere in operand list `as`, descending into
/// composite CFG edge operands (`blk-ref` argument lists and `sw-arm` target refs) so `ext-m` never misses
/// a variable passed to a successor block parameter on `jump`, `br`, or `switch`!
// local
[[nodiscard]] AlVal xa_air_r16ds_var_args(auto as, auto acc) {
  if (al_is_null(as)) {
    return acc;
  } else {
    const auto a = al_head(as);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("var"))) {
      return xa_air_r16ds_var_args(al_tail(as), al_cons(xa_air_v_op_arg1(a), acc));
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r16ds_var_args(xa_append_fast(xa_air_v_op_arg2(a), al_tail(as)), acc);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r16ds_var_args(al_cons(al_nth(int64_t{2}, a), al_tail(as)), acc);
    } else {
      return xa_air_r16ds_var_args(al_tail(as), acc);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_add_uses(auto vs, int64_t idx, auto um) {
  if (al_is_null(vs)) {
    return um;
  } else {
    const auto v = al_head(vs);
    const auto cur = al_get(um, v);
    return xa_air_r16ds_add_uses(al_tail(vs), idx, al_put(um, v, al_cons(idx, cur)));
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_add_set(auto vs, auto sm) {
  if (al_is_null(vs)) {
    return sm;
  } else {
    return xa_air_r16ds_add_set(al_tail(vs), al_put(sm, al_head(vs), true));
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_ext_blk(std::vector<AlVal> iv, int64_t i, int64_t n, auto sm) {
  if (i >= n) {
    return sm;
  } else {
    return xa_air_r16ds_ext_blk(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_r16ds_add_set(
        xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, i)), nullptr),
        sm
      )
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_ext_uses(std::vector<AlVal> blks, int64_t k, int64_t nb, int64_t skip, auto sm) {
  if (k >= nb) {
    return sm;
  } else {
    const auto blk = al_vec_ref(blks, k);
    const auto tm = xa_air_blk_term(blk);
    const auto s1 = al_if(al_is_null(tm), [&]() { return sm; }, [&]() { return xa_air_r16ds_add_set(xa_air_r16ds_var_args(xa_air_term_args(tm), nullptr), sm); });
    const auto s2 = [&]() -> AlVal {
      if (k == skip) {
        return s1;
      } else {
        const auto iv = xa_air_blk_insts(blk);
        return xa_air_r16ds_ext_blk(iv, int64_t{0}, al_len(iv), s1);
      }
    }();
    return xa_air_r16ds_ext_uses(blks, al_fx_add(k, int64_t{1}), nb, skip, s2);
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_scan_blk(std::vector<AlVal> iv, int64_t i, int64_t n, auto dm, auto um, int64_t nsq, int64_t ndv) {
  if (i >= n) {
    return al_list(dm, um, nsq, ndv);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto dm1 = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return al_put(dm, xa_air_v_dst_name(al_head(ds)), i); }, [&]() { return dm; });
    const auto um1 = xa_air_r16ds_add_uses(xa_air_r16ds_var_args(xa_air_inst_args(ins), nullptr), i, um);
    return xa_air_r16ds_scan_blk(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      dm1,
      um1,
      al_if(al_equal(op, "l.fsqrt"), [&]() { return al_fx_add(nsq, int64_t{1}); }, [&]() { return nsq; }),
      al_if(al_equal(op, "l.fdiv"), [&]() { return al_fx_add(ndv, int64_t{1}); }, [&]() { return ndv; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_f64_dst_nm(auto ins) {
  const auto ds = xa_air_inst_dsts(ins);
  if (al_is_pair(ds) &&
    al_is_null(al_tail(ds)) &&
    al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "f64") &&
    al_is_null(xa_air_inst_facts(ins)) &&
    al_is_null(xa_air_inst_attrs(ins))) {
    return xa_air_v_dst_name(al_head(ds));
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_f64_var_nm(auto opnd, auto vt) {
  if (al_eq(xa_air_v_op_tag(opnd), al_sym("var")) &&
    al_equal(al_str(xa_air_v_op_type(opnd, vt)), "f64")) {
    return xa_air_v_op_arg1(opnd);
  } else {
    return nullptr;
  }
}

/// Backward intra-block slice `S` in `[lo..j-1]` needed to compute worklist `wl`; returns `nil` if it hits `<= lo`
/// (depends on lane 1 at `lo`), exceeds `24` insts, or hits any non-hoistable instruction.
// local
[[nodiscard]] AlVal xa_air_r16ds_slice(std::vector<AlVal> iv, int64_t lo, auto dm, auto wl, auto sl, int64_t cnt) {
  if (cnt > int64_t{24}) {
    return nullptr;
  } else if (al_is_null(wl)) {
    return sl;
  } else {
    const auto v = al_head(wl);
    const auto d = al_get(dm, v);
    if (al_is_null(d)) {
      return xa_air_r16ds_slice(iv, lo, dm, al_tail(wl), sl, cnt);
    } else if (d < lo) {
      return xa_air_r16ds_slice(iv, lo, dm, al_tail(wl), sl, cnt);
    } else if (d == lo) {
      return nullptr;
    } else if (al_has(sl, d)) {
      return xa_air_r16ds_slice(iv, lo, dm, al_tail(wl), sl, cnt);
    } else if (!(xa_air_r16ds_pure_or_load_p(al_vec_ref(iv, d)))) {
      return nullptr;
    } else {
      return xa_air_r16ds_slice(
        iv,
        lo,
        dm,
        xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, d)), al_tail(wl)),
        al_put(sl, d, true),
        al_fx_add(cnt, int64_t{1})
      );
    }
  }
}

/// Return `(idx dst-nm)` if `v` has a single intra-block use (and zero external uses) matching `(l.fmul x v)` or `(l.fmul v x)`.
// local
[[nodiscard]] AlVal xa_air_r16ds_match_mul(std::vector<AlVal> iv, std::string v, std::string x, auto um, auto ext_m, auto vt) {
  if (al_has(ext_m, v)) {
    return nullptr;
  } else {
    const auto us = al_get(um, v);
    if (!(al_is_pair(us) && al_is_null(al_tail(us)))) {
      return nullptr;
    } else {
      const auto k = al_head(us);
      const auto ins = al_vec_ref(iv, k);
      const auto dnm = xa_air_r16ds_f64_dst_nm(ins);
      const auto as = xa_air_inst_args(ins);
      if ((!al_is_null(dnm)) &&
        al_equal(al_str(xa_air_inst_op(ins)), "l.fmul") &&
        (xa_list_len(as) == int64_t{2})) {
        const auto a0 = xa_air_r16ds_f64_var_nm(al_nth(int64_t{0}, as), vt);
        const auto a1 = xa_air_r16ds_f64_var_nm(al_nth(int64_t{1}, as), vt);
        if ((al_equal(a0, x) && al_equal(a1, v)) || (al_equal(a0, v) && al_equal(a1, x))) {
          return al_list(k, dnm);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Return `(idx dst-nm num-nm)` if `v` has a single intra-block use (and zero external uses) matching `(l.fdiv num v)`.
// local
[[nodiscard]] AlVal xa_air_r16ds_match_div(std::vector<AlVal> iv, std::string v, auto um, auto ext_m, auto vt) {
  if (al_has(ext_m, v)) {
    return nullptr;
  } else {
    const auto us = al_get(um, v);
    if (!(al_is_pair(us) && al_is_null(al_tail(us)))) {
      return nullptr;
    } else {
      const auto k = al_head(us);
      const auto ins = al_vec_ref(iv, k);
      const auto dnm = xa_air_r16ds_f64_dst_nm(ins);
      const auto as = xa_air_inst_args(ins);
      if ((!al_is_null(dnm)) &&
        al_equal(al_str(xa_air_inst_op(ins)), "l.fdiv") &&
        (xa_list_len(as) == int64_t{2})) {
        const auto a0 = xa_air_r16ds_f64_var_nm(al_nth(int64_t{0}, as), vt);
        const auto a1 = xa_air_r16ds_f64_var_nm(al_nth(int64_t{1}, as), vt);
        if ((!al_is_null(a0)) && al_equal(a1, v)) {
          return al_list(k, dnm, a0);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_avail_p(std::string v, int64_t i, auto dm, auto sl) {
  const auto d = al_get(dm, v);
  return (al_is_null(d) || (d < i) || al_has(sl, d));
}

// local
[[nodiscard]] AlVal xa_air_r16ds_const_mem_info(auto ins) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto as = xa_air_inst_args(ins);
  if ((al_equal(op, "l.store") || al_equal(op, "v.store")) &&
    (xa_list_len(as) == int64_t{4}) &&
    al_is_null(xa_air_inst_facts(ins)) &&
    al_is_null(xa_air_inst_attrs(ins)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, as))))) {
    const auto sz = xa_air_r2m_ty_sz(xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
    if (sz > int64_t{0}) {
      return al_list(
        al_sym("st"),
        xa_air_v_op_arg1(al_nth(int64_t{1}, as)),
        xa_air_v_op_arg1(al_nth(int64_t{2}, as)),
        sz
      );
    } else {
      return nullptr;
    }
  } else if ((al_equal(op, "l.load") || al_equal(op, "v.load")) &&
    (xa_list_len(as) == int64_t{3}) &&
    al_is_null(xa_air_inst_facts(ins)) &&
    al_is_null(xa_air_inst_attrs(ins)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, as))))) {
    const auto sz = xa_air_r2m_ty_sz(xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
    if (sz > int64_t{0}) {
      return al_list(
        al_sym("ld"),
        xa_air_v_op_arg1(al_nth(int64_t{1}, as)),
        xa_air_v_op_arg1(al_nth(int64_t{2}, as)),
        sz
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_scan_range_stores(std::vector<AlVal> iv, int64_t lo, int64_t hi, auto acc) {
  if (lo > hi) {
    return al_cons(true, acc);
  } else {
    const auto ins = al_vec_ref(iv, lo);
    if (xa_air_r16ds_pure_or_load_p(ins)) {
      return xa_air_r16ds_scan_range_stores(iv, al_fx_add(lo, int64_t{1}), hi, acc);
    } else {
      const auto mi = xa_air_r16ds_const_mem_info(ins);
      if (al_is_pair(mi) && al_eq(al_head(mi), al_sym("st"))) {
        return xa_air_r16ds_scan_range_stores(iv, al_fx_add(lo, int64_t{1}), hi, al_cons(mi, acc));
      } else {
        return al_cons(nullptr, nullptr);
      }
    }
  }
}

/// Overflow-safe byte-interval disjointness: bounds offsets to `[0, 2^59]` (`<= 576460752303423488`)
/// and sizes to `(0, 64]` so `(fx+ off sz)` can never overflow Stage-0 fixnums (`[-2^60, 2^60-1]`).
// local
[[nodiscard]] AlVal xa_air_r16ds_ld_disjoint_sts_p(auto ld_mi, auto sts) {
  if (al_is_null(sts)) {
    return true;
  } else {
    const auto st = al_head(sts);
    const auto lb = al_nth(int64_t{1}, ld_mi);
    const auto lo = al_nth(int64_t{2}, ld_mi);
    const auto ls = al_nth(int64_t{3}, ld_mi);
    const auto sb = al_nth(int64_t{1}, st);
    const auto so = al_nth(int64_t{2}, st);
    const auto ss = al_nth(int64_t{3}, st);
    if (al_equal(lb, sb) &&
      (lo >= int64_t{0}) &&
      (lo <= int64_t{576460752303423488LL}) &&
      (ls > int64_t{0}) &&
      (ls <= int64_t{64}) &&
      (so >= int64_t{0}) &&
      (so <= int64_t{576460752303423488LL}) &&
      (ss > int64_t{0}) &&
      (ss <= int64_t{64}) &&
      ((al_fx_add(lo, ls) <= so) || (al_fx_add(so, ss) <= lo))) {
      return xa_air_r16ds_ld_disjoint_sts_p(ld_mi, al_tail(sts));
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_slice_mem_ok_p(std::vector<AlVal> iv, auto ks, auto sts) {
  if (al_is_null(ks)) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, al_head(ks));
    const auto op = al_str(xa_air_inst_op(ins));
    if (al_equal(op, "l.load") || al_equal(op, "v.load")) {
      const auto mi = xa_air_r16ds_const_mem_info(ins);
      if (al_is_pair(mi) &&
        al_eq(al_head(mi), al_sym("ld")) &&
        al_truthy(xa_air_r16ds_ld_disjoint_sts_p(mi, sts))) {
        return xa_air_r16ds_slice_mem_ok_p(iv, al_tail(ks), sts);
      } else {
        return nullptr;
      }
    } else {
      return xa_air_r16ds_slice_mem_ok_p(iv, al_tail(ks), sts);
    }
  }
}

// local
[[nodiscard]] bool xa_air_r16ds_uses_in_set_p(auto us, auto sl, int64_t j) {
  if (al_is_null(us)) {
    return true;
  } else {
    const auto u = al_head(us);
    if ((u == j) || al_has(sl, u)) {
      return xa_air_r16ds_uses_in_set_p(al_tail(us), sl, j);
    } else {
      return false;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_try_sqrt_pair(std::vector<AlVal> iv, int64_t i, int64_t j, auto dm, auto um, auto ext_m, auto vt) {
  const auto ins1 = al_vec_ref(iv, i);
  const auto ins2 = al_vec_ref(iv, j);
  const auto s1 = xa_air_r16ds_f64_dst_nm(ins1);
  const auto s2 = xa_air_r16ds_f64_dst_nm(ins2);
  const auto as1 = xa_air_inst_args(ins1);
  const auto as2 = xa_air_inst_args(ins2);
  const auto x1 = al_if(((!al_is_null(s1)) && (xa_list_len(as1) == int64_t{1})), [&]() { return xa_air_r16ds_f64_var_nm(al_head(as1), vt); }, [&]() { return nullptr; });
  const auto x2 = al_if(((!al_is_null(s2)) && (xa_list_len(as2) == int64_t{1})), [&]() { return xa_air_r16ds_f64_var_nm(al_head(as2), vt); }, [&]() { return nullptr; });
  const auto sr = [&]() -> AlVal {
    if (al_is_null(x1) || al_is_null(x2)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xa_air_r16ds_scan_range_stores(
        iv,
        al_fx_add(i, int64_t{1}),
        al_fx_sub(j, int64_t{1}),
        nullptr
      );
    }
  }();
  if (!al_truthy(al_head(sr))) {
    return nullptr;
  } else {
    const auto sl = xa_air_r16ds_slice(iv, i, dm, al_list(x2), AlMap{}, int64_t{0});
    if (al_is_null(sl) ||
      (al_is_pair(al_tail(sr)) &&
        (!(al_truthy(xa_air_r16ds_slice_mem_ok_p(iv, al_map_keys(sl), al_tail(sr))))))) {
      return nullptr;
    } else {
      const auto m1 = xa_air_r16ds_match_mul(iv, s1, x1, um, ext_m, vt);
      const auto m2 = al_if(al_is_null(m1), [&]() { return nullptr; }, [&]() { return xa_air_r16ds_match_mul(iv, s2, x2, um, ext_m, vt); });
      const auto use_mul = al_and(
        (!al_is_null(m1)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(m2)),
            [&]() -> AlVal {
              return al_head(xa_air_r16ds_scan_range_stores(
                iv,
                al_fx_add(i, int64_t{1}),
                al_if((al_head(m1) > al_head(m2)), [&]() { return al_head(m1); }, [&]() { return al_head(m2); }),
                nullptr
              ));
            }
          );
        }
      );
      const auto d1 = al_if(al_truthy(use_mul), [&]() { return al_nth(int64_t{1}, m1); }, [&]() { return s1; });
      const auto d2 = al_if(al_truthy(use_mul), [&]() { return al_nth(int64_t{1}, m2); }, [&]() { return s2; });
      const auto dv1 = xa_air_r16ds_match_div(iv, d1, um, ext_m, vt);
      const auto dv2 = al_if(al_is_null(dv1), [&]() { return nullptr; }, [&]() { return xa_air_r16ds_match_div(iv, d2, um, ext_m, vt); });
      const auto use_div = al_and(
        (!al_is_null(dv1)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(dv2)),
            [&]() -> AlVal {
              return al_and(
                xa_air_r16ds_avail_p(al_nth(int64_t{2}, dv1), i, dm, AlMap{}),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_r16ds_avail_p(al_nth(int64_t{2}, dv2), i, dm, sl),
                    [&]() -> AlVal {
                      return al_head(xa_air_r16ds_scan_range_stores(
                        iv,
                        al_fx_add(i, int64_t{1}),
                        al_if((al_head(dv1) > al_head(dv2)), [&]() { return al_head(dv1); }, [&]() { return al_head(dv2); }),
                        nullptr
                      ));
                    }
                  );
                }
              );
            }
          );
        }
      );
      return al_list(
        al_sym("sqrt"),
        i,
        j,
        sl,
        x1,
        x2,
        s1,
        s2,
        al_if(al_truthy(use_mul), [&]() { return m1; }, [&]() { return nullptr; }),
        al_if(al_truthy(use_mul), [&]() { return m2; }, [&]() { return nullptr; }),
        al_if(al_truthy(use_div), [&]() { return dv1; }, [&]() { return nullptr; }),
        al_if(al_truthy(use_div), [&]() { return dv2; }, [&]() { return nullptr; })
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_find_j(std::vector<AlVal> iv, int64_t i, int64_t j, int64_t n, auto dm, auto um, auto ext_m, auto vt) {
  if (j >= n) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_inst_op(al_vec_ref(iv, j))), "l.fsqrt")) {
    const auto h = xa_air_r16ds_try_sqrt_pair(iv, i, j, dm, um, ext_m, vt);
    if (!al_is_null(h)) {
      return h;
    } else {
      return xa_air_r16ds_find_j(iv, i, al_fx_add(j, int64_t{1}), n, dm, um, ext_m, vt);
    }
  } else {
    return xa_air_r16ds_find_j(iv, i, al_fx_add(j, int64_t{1}), n, dm, um, ext_m, vt);
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_find_pair(std::vector<AlVal> iv, int64_t i, int64_t n, auto dm, auto um, auto ext_m, auto vt) {
  if (i >= n) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_inst_op(al_vec_ref(iv, i))), "l.fsqrt")) {
    const auto h = xa_air_r16ds_find_j(iv, i, al_fx_add(i, int64_t{1}), n, dm, um, ext_m, vt);
    if (!al_is_null(h)) {
      return h;
    } else {
      return xa_air_r16ds_find_pair(iv, al_fx_add(i, int64_t{1}), n, dm, um, ext_m, vt);
    }
  } else {
    return xa_air_r16ds_find_pair(iv, al_fx_add(i, int64_t{1}), n, dm, um, ext_m, vt);
  }
}

/// Compute exact moved subset `move-m` backwards from `j-1` down to `i+1`: an instruction `k` in `sl`
/// can be moved (deleted at its original site) iff it has zero external uses AND every intra-block use
/// is either `j` or another instruction ALREADY in `move-m`. Otherwise it is cloned in the hoisted slice
/// and kept in place after `i` so its inputs do not stay live across lane-1's body!
// local
[[nodiscard]] AlVal xa_air_r16ds_calc_move(std::vector<AlVal> iv, int64_t k, int64_t i, int64_t j, auto sl, auto um, auto ext_m, auto move_m) {
  if (k <= i) {
    return move_m;
  } else if (!(al_has(sl, k))) {
    return xa_air_r16ds_calc_move(iv, al_fx_sub(k, int64_t{1}), i, j, sl, um, ext_m, move_m);
  } else {
    const auto ds = xa_air_inst_dsts(al_vec_ref(iv, k));
    const auto dnm = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return ""; });
    const auto mv = ((!(al_equal(dnm, ""))) &&
      (!(al_has(ext_m, dnm))) &&
      xa_air_r16ds_uses_in_set_p(al_get(um, dnm), move_m, j));
    return xa_air_r16ds_calc_move(
      iv,
      al_fx_sub(k, int64_t{1}),
      i,
      j,
      sl,
      um,
      ext_m,
      al_if(al_truthy(mv), [&]() { return al_put(move_m, k, true); }, [&]() { return move_m; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_emit_slice(std::vector<AlVal> iv, int64_t k, int64_t j, auto sl, auto move_m, auto vt, auto taken, auto csub, auto acc) {
  if (k >= j) {
    return al_list(acc, csub, taken);
  } else if (!(al_has(sl, k))) {
    return xa_air_r16ds_emit_slice(
      iv,
      al_fx_add(k, int64_t{1}),
      j,
      sl,
      move_m,
      vt,
      taken,
      csub,
      acc
    );
  } else {
    const auto ins0 = al_vec_ref(iv, k);
    const auto ds = xa_air_inst_dsts(ins0);
    const auto d0 = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return al_head(ds); }, [&]() { return nullptr; });
    const auto dnm = al_if(al_is_null(d0), [&]() { return ""; }, [&]() { return xa_air_v_dst_name(d0); });
    const auto dty = al_if(al_is_null(d0), [&]() { return nullptr; }, [&]() { return xa_air_v_dst_type(d0); });
    const auto as1 = al_if((al_len(csub) == int64_t{0}), [&]() { return xa_air_inst_args(ins0); }, [&]() { return xa_air_opt_subst_ops(xa_air_inst_args(ins0), csub, nullptr); });
    if (al_has(move_m, k)) {
      const auto ins1 = xa_air_mk_inst(ds, xa_air_inst_op(ins0), as1, nullptr, nullptr, nullptr);
      return xa_air_r16ds_emit_slice(
        iv,
        al_fx_add(k, int64_t{1}),
        j,
        sl,
        move_m,
        vt,
        taken,
        csub,
        al_cons(ins1, acc)
      );
    } else {
      const auto cnm = xa_air_opt_loop_fresh_blk("_r16c_", "", k, vt, taken);
      const auto ins1 = xa_air_mk_inst(
        al_list(al_list(cnm, dty)),
        xa_air_inst_op(ins0),
        as1,
        nullptr,
        nullptr,
        nullptr
      );
      return xa_air_r16ds_emit_slice(
        iv,
        al_fx_add(k, int64_t{1}),
        j,
        sl,
        move_m,
        vt,
        al_put(taken, cnm, true),
        al_put(csub, dnm, al_list(al_sym("var"), cnm)),
        al_cons(ins1, acc)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_copy_rest(std::vector<AlVal> iv, int64_t k, int64_t n, auto skip_m, auto acc) {
  if (k >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_r16ds_copy_rest(
      iv,
      al_fx_add(k, int64_t{1}),
      n,
      skip_m,
      al_if(al_has(skip_m, k), [&]() { return acc; }, [&]() { return al_cons(al_vec_ref(iv, k), acc); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_copy_pre(std::vector<AlVal> iv, int64_t k, int64_t hi, auto acc) {
  if (k >= hi) {
    return acc;
  } else {
    return xa_air_r16ds_copy_pre(iv, al_fx_add(k, int64_t{1}), hi, al_cons(al_vec_ref(iv, k), acc));
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_subst_nm(std::string nm, auto csub) {
  const auto v = al_get(csub, nm);
  if (al_is_null(v)) {
    return nm;
  } else {
    return xa_air_v_op_arg1(v);
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_apply(std::vector<AlVal> iv, auto hit, auto um, auto ext_m, auto vt, auto taken) {
  const auto i = al_nth(int64_t{1}, hit);
  const auto j = al_nth(int64_t{2}, hit);
  const auto sl = al_nth(int64_t{3}, hit);
  const auto x1 = al_nth(int64_t{4}, hit);
  const auto x20 = al_nth(int64_t{5}, hit);
  const auto s1 = al_nth(int64_t{6}, hit);
  const auto s2 = al_nth(int64_t{7}, hit);
  const auto m1 = al_nth(int64_t{8}, hit);
  const auto m2 = al_nth(int64_t{9}, hit);
  const auto dv1 = al_nth(int64_t{10}, hit);
  const auto dv2 = al_nth(int64_t{11}, hit);
  const auto vty = al_list(al_sym("vec"), "f64", int64_t{2});
  const auto move_m = xa_air_r16ds_calc_move(iv, al_fx_sub(j, int64_t{1}), i, j, sl, um, ext_m, AlMap{});
  const auto sr = xa_air_r16ds_emit_slice(
    iv,
    al_fx_add(i, int64_t{1}),
    j,
    sl,
    move_m,
    vt,
    taken,
    AlMap{},
    xa_air_r16ds_copy_pre(iv, int64_t{0}, i, nullptr)
  );
  const auto pre = al_nth(int64_t{0}, sr);
  const auto csub = al_nth(int64_t{1}, sr);
  const auto t0 = al_nth(int64_t{2}, sr);
  const auto x2 = xa_air_r16ds_subst_nm(x20, csub);
  const auto vx = xa_air_opt_loop_fresh_blk("_r16px_", "", i, vt, t0);
  const auto t1 = al_put(t0, vx, true);
  const auto vs = xa_air_opt_loop_fresh_blk("_r16sq_", "", i, vt, t1);
  const auto t2 = al_put(t1, vs, true);
  const auto i_pk = xa_air_mk_inst(
    al_list(al_list(vx, vty)),
    "v.pack",
    al_list(
      al_list(al_sym("imm-type"), vty),
      al_list(al_sym("var"), x1),
      al_list(al_sym("var"), x2)
    ),
    nullptr,
    nullptr,
    nullptr
  );
  const auto i_sq = xa_air_mk_inst(
    al_list(al_list(vs, vty)),
    "v.sqrt",
    al_list(al_list(al_sym("var"), vx)),
    nullptr,
    nullptr,
    nullptr
  );
  const auto a0 = al_cons(i_sq, al_cons(i_pk, pre));
  const auto sk0 = al_put(al_put(move_m, i, true), j, true);
  const auto mr = [&]() -> AlVal {
    if (al_is_null(m1)) {
      return al_list(vs, a0, sk0, t2);
    } else {
      const auto vp = xa_air_opt_loop_fresh_blk("_r16mp_", "", i, vt, t2);
      const auto t3 = al_put(t2, vp, true);
      const auto i_mp = xa_air_mk_inst(
        al_list(al_list(vp, vty)),
        "v.mul",
        al_list(al_list(al_sym("var"), vx), al_list(al_sym("var"), vs)),
        nullptr,
        nullptr,
        nullptr
      );
      return al_list(
        vp,
        al_cons(i_mp, a0),
        al_put(al_put(sk0, al_head(m1), true), al_head(m2), true),
        t3
      );
    }
  }();
  const auto vcur = al_nth(int64_t{0}, mr);
  const auto a1 = al_nth(int64_t{1}, mr);
  const auto sk1 = al_nth(int64_t{2}, mr);
  const auto t4 = al_nth(int64_t{3}, mr);
  const auto dr = [&]() -> AlVal {
    if (al_is_null(dv1)) {
      const auto o1 = al_if(al_is_null(m1), [&]() { return s1; }, [&]() { return al_nth(int64_t{1}, m1); });
      const auto o2 = al_if(al_is_null(m1), [&]() { return s2; }, [&]() { return al_nth(int64_t{1}, m2); });
      return al_list(vcur, o1, o2, a1, sk1, t4);
    } else {
      const auto n1 = al_nth(int64_t{2}, dv1);
      const auto n2 = xa_air_r16ds_subst_nm(al_nth(int64_t{2}, dv2), csub);
      const auto vn = xa_air_opt_loop_fresh_blk("_r16dn_", "", i, vt, t4);
      const auto t5 = al_put(t4, vn, true);
      const auto vm = xa_air_opt_loop_fresh_blk("_r16dv_", "", i, vt, t5);
      const auto t6 = al_put(t5, vm, true);
      const auto i_n = [&]() -> AlVal {
        if (al_equal(n1, n2)) {
          return xa_air_mk_inst(
            al_list(al_list(vn, vty)),
            "v.broadcast",
            al_list(al_list(al_sym("imm-type"), vty), al_list(al_sym("var"), n1)),
            nullptr,
            nullptr,
            nullptr
          );
        } else {
          return xa_air_mk_inst(
            al_list(al_list(vn, vty)),
            "v.pack",
            al_list(
              al_list(al_sym("imm-type"), vty),
              al_list(al_sym("var"), n1),
              al_list(al_sym("var"), n2)
            ),
            nullptr,
            nullptr,
            nullptr
          );
        }
      }();
      const auto i_dv = xa_air_mk_inst(
        al_list(al_list(vm, vty)),
        "v.div",
        al_list(al_list(al_sym("var"), vn), al_list(al_sym("var"), vcur)),
        nullptr,
        nullptr,
        nullptr
      );
      return al_list(
        vm,
        al_nth(int64_t{1}, dv1),
        al_nth(int64_t{1}, dv2),
        al_cons(i_dv, al_cons(i_n, a1)),
        al_put(al_put(sk1, al_head(dv1), true), al_head(dv2), true),
        t6
      );
    }
  }();
  const auto vf = al_nth(int64_t{0}, dr);
  const auto o1 = al_nth(int64_t{1}, dr);
  const auto o2 = al_nth(int64_t{2}, dr);
  const auto a2 = al_nth(int64_t{3}, dr);
  const auto sk2 = al_nth(int64_t{4}, dr);
  const auto t7 = al_nth(int64_t{5}, dr);
  const auto i_e0 = xa_air_mk_inst(
    al_list(al_list(o1, "f64")),
    "v.extract",
    al_list(
      sexp(al_sym("imm-type"), "f64"),
      al_list(al_sym("var"), vf),
      sexp(al_sym("imm-i"), int64_t{0})
    ),
    nullptr,
    nullptr,
    nullptr
  );
  const auto i_e1 = xa_air_mk_inst(
    al_list(al_list(o2, "f64")),
    "v.extract",
    al_list(
      sexp(al_sym("imm-type"), "f64"),
      al_list(al_sym("var"), vf),
      sexp(al_sym("imm-i"), int64_t{1})
    ),
    nullptr,
    nullptr,
    nullptr
  );
  return al_cons(xa_air_r16ds_copy_rest(
    iv,
    al_fx_add(i, int64_t{1}),
    al_len(iv),
    sk2,
    al_cons(i_e1, al_cons(i_e0, a2))
  ), t7);
}

// local
[[nodiscard]] AlVal xa_air_r16ds_blk_rounds(std::vector<AlVal> iv, auto ext_m, auto vt, auto taken, int64_t rem, auto chg) {
  if (rem <= int64_t{0}) {
    return al_list(iv, taken, chg);
  } else {
    const auto sc = xa_air_r16ds_scan_blk(
      iv,
      int64_t{0},
      al_len(iv),
      AlMap{},
      AlMap{},
      int64_t{0},
      int64_t{0}
    );
    const auto hit = [&]() -> AlVal {
      if (al_nth(int64_t{2}, sc) >= int64_t{2}) {
        return xa_air_r16ds_find_pair(
          iv,
          int64_t{0},
          al_len(iv),
          al_nth(int64_t{0}, sc),
          al_nth(int64_t{1}, sc),
          ext_m,
          vt
        );
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(hit)) {
      return al_list(iv, taken, chg);
    } else {
      const auto r = xa_air_r16ds_apply(iv, hit, al_nth(int64_t{1}, sc), ext_m, vt, taken);
      return xa_air_r16ds_blk_rounds(
        al_head(r),
        ext_m,
        vt,
        al_tail(r),
        al_fx_sub(rem, int64_t{1}),
        true
      );
    }
  }
}

/// Phase 2 of R16-3: Critical-Path FP Divider/Sqrt Grouping (`xa-air-r16ds-group-vsqrt`).
///   When a basic block contains multiple independent `(v.sqrt -> [v.mul] -> [v.div])` chains separated by
///   intervening non-aliasing FP work (e.g. velocity updates between unrolled body pairs), hoists each
///   subsequent chain (plus its minimal pure/load dependency slice, cloning any slice value also used
///   after the chain) right after the previous chain's `v.div`/`v.sqrt` while keeping `v.extract`s in place.
///   This packs all independent `sqrtpd`/`divpd` ops inside the CPU's FP register-file window so they
///   overlap back-to-back on the non-pipelined FP divider instead of serializing across 100+ intervening ops!
// local
[[nodiscard]] int64_t xa_air_r16ds_find_vsqrt(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return int64_t{-1};
  } else if (al_equal(al_str(xa_air_inst_op(al_vec_ref(iv, i))), "v.sqrt")) {
    return i;
  } else {
    return xa_air_r16ds_find_vsqrt(iv, al_fx_add(i, int64_t{1}), n);
  }
}

/// Match a strictly dataflow-linked `(vec f64 2)` chain starting at `v.sqrt` index `k`:
///   `k`: `sq = (v.sqrt vx)` -> optional `mp`: `p = (v.mul vx sq | sq vx)` -> optional `dn`+`dv`:
///   `n = (v.broadcast|v.pack ...)`, `d = (v.div n dcur)` (or `dv` directly without `dn`).
///   Never includes `dn` unless a matching `dv` consumes `dn`, and validates exact SSA linkage + types!
// local
[[nodiscard]] AlVal xa_air_r16ds_v2f64_dst(auto ins) {
  const auto ds = xa_air_inst_dsts(ins);
  if (al_is_pair(ds) &&
    al_is_null(al_tail(ds)) &&
    al_is_null(xa_air_inst_facts(ins)) &&
    al_is_null(xa_air_inst_attrs(ins)) &&
    al_truthy(xa_air_type_eq_p(
      xa_air_v_dst_type(al_head(ds)),
      al_list(al_sym("vec"), "f64", int64_t{2})
    ))) {
    return xa_air_v_dst_name(al_head(ds));
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_vchain(std::vector<AlVal> iv, int64_t k, int64_t n, auto um, auto ext_m) {
  const auto i0 = al_vec_ref(iv, k);
  const auto sq = xa_air_r16ds_v2f64_dst(i0);
  const auto a0 = xa_air_inst_args(i0);
  const auto vx = [&]() -> AlVal {
    if ((!al_is_null(sq)) &&
      (xa_list_len(a0) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(a0)), al_sym("var"))) {
      return xa_air_v_op_arg1(al_head(a0));
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(vx)) {
    return nullptr;
  } else {
    const auto k1 = al_fx_add(k, int64_t{1});
    const auto mp = [&]() -> AlVal {
      if ((k1 < n) && xa_air_r16ds_one_use_p(sq, um, ext_m)) {
        const auto i1 = al_vec_ref(iv, k1);
        const auto m1 = xa_air_r16ds_v2f64_dst(i1);
        const auto a1 = xa_air_inst_args(i1);
        if ((!al_is_null(m1)) &&
          al_equal(al_str(xa_air_inst_op(i1)), "v.mul") &&
          (xa_list_len(a1) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("var")) &&
          ((al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), vx) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), sq)) ||
            (al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), sq) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), vx)))) {
          return k1;
        } else {
          return int64_t{-1};
        }
      } else {
        return int64_t{-1};
      }
    }();
    const auto dcur = al_if((mp >= int64_t{0}), [&]() { return xa_air_r16ds_v2f64_dst(al_vec_ref(iv, mp)); }, [&]() { return sq; });
    const auto k2 = al_if((mp >= int64_t{0}), [&]() { return al_fx_add(mp, int64_t{1}); }, [&]() { return k1; });
    const auto cand_dn = [&]() -> AlVal {
      if ((k2 < n) && xa_air_r16ds_one_use_p(dcur, um, ext_m)) {
        const auto i2 = al_vec_ref(iv, k2);
        const auto op2 = al_str(xa_air_inst_op(i2));
        const auto dn2 = xa_air_r16ds_v2f64_dst(i2);
        if ((!al_is_null(dn2)) &&
          (al_equal(op2, "v.broadcast") || al_equal(op2, "v.pack")) &&
          xa_air_r16ds_one_use_p(dn2, um, ext_m)) {
          return k2;
        } else {
          return int64_t{-1};
        }
      } else {
        return int64_t{-1};
      }
    }();
    const auto k3 = al_if((cand_dn >= int64_t{0}), [&]() { return al_fx_add(cand_dn, int64_t{1}); }, [&]() { return k2; });
    const auto dv = [&]() -> AlVal {
      if ((k3 < n) && xa_air_r16ds_one_use_p(dcur, um, ext_m)) {
        const auto i3 = al_vec_ref(iv, k3);
        const auto d3 = xa_air_r16ds_v2f64_dst(i3);
        const auto a3 = xa_air_inst_args(i3);
        if ((!al_is_null(d3)) &&
          al_equal(al_str(xa_air_inst_op(i3)), "v.div") &&
          (xa_list_len(a3) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a3)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a3)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a3)), dcur) &&
          ((cand_dn < int64_t{0}) ||
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a3)), xa_air_r16ds_v2f64_dst(al_vec_ref(iv, cand_dn))))) {
          return k3;
        } else {
          return int64_t{-1};
        }
      } else {
        return int64_t{-1};
      }
    }();
    const auto dn = al_if((dv >= int64_t{0}), [&]() { return cand_dn; }, [&]() { return int64_t{-1}; });
    const auto end_i = [&]() -> AlVal {
      if (dv >= int64_t{0}) {
        return dv;
      } else if (mp >= int64_t{0}) {
        return mp;
      } else {
        return k;
      }
    }();
    return al_list(k, mp, dn, dv, end_i);
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_filter_not_in(auto vs, auto skip_m, auto acc) {
  if (al_is_null(vs)) {
    return acc;
  } else {
    return xa_air_r16ds_filter_not_in(
      al_tail(vs),
      skip_m,
      al_if(al_has(skip_m, al_head(vs)), [&]() { return acc; }, [&]() { return al_cons(al_head(vs), acc); })
    );
  }
}

/// Collect EVERY external (non-chain-defined) var operand of every instruction in `ch` (defense in depth!).
// local
[[nodiscard]] AlVal xa_air_r16ds_chain_roots(std::vector<AlVal> iv, auto ch) {
  const auto k = al_nth(int64_t{0}, ch);
  const auto mp = al_nth(int64_t{1}, ch);
  const auto dn = al_nth(int64_t{2}, ch);
  const auto dv = al_nth(int64_t{3}, ch);
  const auto ch_defs = [&]() -> AlVal {
    const auto m0 = al_put(AlMap{}, xa_air_v_dst_name(al_head(xa_air_inst_dsts(al_vec_ref(iv, k)))), true);
    const auto m1 = al_if((mp >= int64_t{0}), [&]() { return al_put(m0, xa_air_v_dst_name(al_head(xa_air_inst_dsts(al_vec_ref(iv, mp)))), true); }, [&]() { return m0; });
    if (dn >= int64_t{0}) {
      return al_put(m1, xa_air_v_dst_name(al_head(xa_air_inst_dsts(al_vec_ref(iv, dn)))), true);
    } else {
      return m1;
    }
  }();
  const auto r0 = xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, k)), nullptr);
  const auto r1 = al_if((mp >= int64_t{0}), [&]() { return xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, mp)), r0); }, [&]() { return r0; });
  const auto r2 = al_if((dn >= int64_t{0}), [&]() { return xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, dn)), r1); }, [&]() { return r1; });
  const auto r3 = al_if((dv >= int64_t{0}), [&]() { return xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, dv)), r2); }, [&]() { return r2; });
  return xa_air_r16ds_filter_not_in(r3, ch_defs, nullptr);
}

/// Slice backward from `wl` within `[ins-pos .. k-1]`; rejects if any dep hits `>= k`, exceeds 32 insts, or is non-hoistable.
// local
[[nodiscard]] AlVal xa_air_r16ds_gslice(std::vector<AlVal> iv, int64_t ins_pos, int64_t k, auto dm, auto wl, auto sl, int64_t cnt) {
  if (cnt > int64_t{32}) {
    return nullptr;
  } else if (al_is_null(wl)) {
    return sl;
  } else {
    const auto v = al_head(wl);
    const auto d = al_get(dm, v);
    if (al_is_null(d) || (d < ins_pos)) {
      return xa_air_r16ds_gslice(iv, ins_pos, k, dm, al_tail(wl), sl, cnt);
    } else if (d >= k) {
      return nullptr;
    } else if (al_has(sl, d)) {
      return xa_air_r16ds_gslice(iv, ins_pos, k, dm, al_tail(wl), sl, cnt);
    } else if (!(xa_air_r16ds_pure_or_load_p(al_vec_ref(iv, d)))) {
      return nullptr;
    } else {
      return xa_air_r16ds_gslice(
        iv,
        ins_pos,
        k,
        dm,
        xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, d)), al_tail(wl)),
        al_put(sl, d, true),
        al_fx_add(cnt, int64_t{1})
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_ch_map(auto ch, auto m) {
  const auto m0 = al_put(m, al_nth(int64_t{0}, ch), true);
  const auto m1 = al_if((al_nth(int64_t{1}, ch) >= int64_t{0}), [&]() { return al_put(m0, al_nth(int64_t{1}, ch), true); }, [&]() { return m0; });
  const auto m2 = al_if((al_nth(int64_t{2}, ch) >= int64_t{0}), [&]() { return al_put(m1, al_nth(int64_t{2}, ch), true); }, [&]() { return m1; });
  if (al_nth(int64_t{3}, ch) >= int64_t{0}) {
    return al_put(m2, al_nth(int64_t{3}, ch), true);
  } else {
    return m2;
  }
}

// local
[[nodiscard]] bool xa_air_r16ds_uses_in_map_p(auto us, auto mp) {
  if (al_is_null(us)) {
    return true;
  } else if (al_has(mp, al_head(us))) {
    return xa_air_r16ds_uses_in_map_p(al_tail(us), mp);
  } else {
    return false;
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_gcalc_move(std::vector<AlVal> iv, int64_t p, int64_t ins_pos, auto sl, auto ch_m, auto um, auto ext_m, auto move_m) {
  if (p < ins_pos) {
    return move_m;
  } else if (!(al_has(sl, p))) {
    return xa_air_r16ds_gcalc_move(
      iv,
      al_fx_sub(p, int64_t{1}),
      ins_pos,
      sl,
      ch_m,
      um,
      ext_m,
      move_m
    );
  } else {
    const auto ds = xa_air_inst_dsts(al_vec_ref(iv, p));
    const auto dnm = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return ""; });
    const auto mv = ((!(al_equal(dnm, ""))) &&
      (!(al_has(ext_m, dnm))) &&
      xa_air_r16ds_uses_in_map_p(al_get(um, dnm), xa_air_r16ds_union_m(move_m, ch_m)));
    return xa_air_r16ds_gcalc_move(
      iv,
      al_fx_sub(p, int64_t{1}),
      ins_pos,
      sl,
      ch_m,
      um,
      ext_m,
      al_if(al_truthy(mv), [&]() { return al_put(move_m, p, true); }, [&]() { return move_m; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_union_m(auto a, auto b) {
  return xa_air_r16ds_add_set(al_map_keys(a), b);
}

// local
[[nodiscard]] AlVal xa_air_r16ds_emit_chain_is(std::vector<AlVal> iv, int64_t p, int64_t hi, auto ch_m, auto csub, auto acc) {
  if (p > hi) {
    return acc;
  } else if (!(al_has(ch_m, p))) {
    return xa_air_r16ds_emit_chain_is(iv, al_fx_add(p, int64_t{1}), hi, ch_m, csub, acc);
  } else {
    const auto ins0 = al_vec_ref(iv, p);
    const auto as1 = al_if((al_len(csub) == int64_t{0}), [&]() { return xa_air_inst_args(ins0); }, [&]() { return xa_air_opt_subst_ops(xa_air_inst_args(ins0), csub, nullptr); });
    const auto ins1 = xa_air_mk_inst(
      xa_air_inst_dsts(ins0),
      xa_air_inst_op(ins0),
      as1,
      xa_air_inst_facts(ins0),
      xa_air_inst_src(ins0),
      xa_air_inst_attrs(ins0)
    );
    return xa_air_r16ds_emit_chain_is(
      iv,
      al_fx_add(p, int64_t{1}),
      hi,
      ch_m,
      csub,
      al_cons(ins1, acc)
    );
  }
}

/// Phase 3 of R16-3: Pack paired 3D Euclidean norm-squared trees feeding `(= (vx (v f64 2)) (v.pack (type (v f64 2)) d2_1 d2_2))`:
///   When each `d2_k` is `l.fadd (v.extract vxy2_k 0) (l.fadd (v.extract vxy2_k 1) (l.fmul dz_k dz_k))` with all
///   five scalar intermediates dead outside `d2_k`, collapses the 11 scalar/extract/pack ops into 6 IEEE-754
///   bit-exact `(vec f64 2)` ops: `v.pack vxy2_1 vxy2_2`, `v.packh vxy2_1 vxy2_2`, `v.pack dz_1 dz_2`,
///   `v.mul vz vz`, `v.add vy2 vz2`, `v.add vx2 vsy`!
// local
[[nodiscard]] bool xa_air_r16ds_one_use_p(std::string nm, auto um, auto ext_m) {
  return ((!(al_has(ext_m, nm))) &&
    al_truthy([&]() -> AlVal {
      const auto us = al_get(um, nm);
      return (al_is_pair(us) && al_is_null(al_tail(us)));
    }()));
}

/// Resolve SSA var type from current block `iv`/`dm` first (covers freshly cloned `_r16c_*` vars), then `vt`!
// local
[[nodiscard]] AlVal xa_air_r16ds_var_ty(std::vector<AlVal> iv, auto opnd, auto dm, auto vt) {
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto nm = xa_air_v_op_arg1(opnd);
    const auto k = al_get(dm, nm);
    if (al_is_null(k)) {
      return xa_air_v_op_type(opnd, vt);
    } else {
      const auto ds = xa_air_inst_dsts(al_vec_ref(iv, k));
      if (al_is_pair(ds) && al_is_null(al_tail(ds))) {
        return xa_air_v_dst_type(al_head(ds));
      } else {
        return nullptr;
      }
    }
  }
}

/// Strictly typed matchers for Phase 3 (`xa-air-r16ds-pack-d2`): require exact `f64` scalar types and `(vec f64 2)` vector types!
// local
[[nodiscard]] AlVal xa_air_r16ds_match_ext(std::vector<AlVal> iv, std::string nm, int64_t lane, auto dm, auto um, auto ext_m, auto vt) {
  if (!(xa_air_r16ds_one_use_p(nm, um, ext_m))) {
    return nullptr;
  } else {
    const auto k = al_get(dm, nm);
    if (al_is_null(k)) {
      return nullptr;
    } else {
      const auto ins = al_vec_ref(iv, k);
      const auto as = xa_air_inst_args(ins);
      const auto dnm = xa_air_r16ds_f64_dst_nm(ins);
      if ((!al_is_null(dnm)) &&
        al_equal(al_str(xa_air_inst_op(ins)), "v.extract") &&
        (xa_list_len(as) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "f64") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
        al_truthy(xa_air_type_eq_p(
          xa_air_r16ds_var_ty(iv, al_nth(int64_t{1}, as), dm, vt),
          al_list(al_sym("vec"), "f64", int64_t{2})
        )) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), lane)) {
        return al_cons(k, xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
      } else {
        return nullptr;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_match_sq(std::vector<AlVal> iv, std::string nm, auto dm, auto um, auto ext_m, auto vt) {
  if (!(xa_air_r16ds_one_use_p(nm, um, ext_m))) {
    return nullptr;
  } else {
    const auto k = al_get(dm, nm);
    if (al_is_null(k)) {
      return nullptr;
    } else {
      const auto ins = al_vec_ref(iv, k);
      const auto as = xa_air_inst_args(ins);
      const auto dnm = xa_air_r16ds_f64_dst_nm(ins);
      if ((!al_is_null(dnm)) &&
        al_equal(al_str(xa_air_inst_op(ins)), "l.fmul") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
        al_equal(al_str(xa_air_r16ds_var_ty(iv, al_nth(int64_t{0}, as), dm, vt)), "f64") &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) {
        return al_cons(k, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      } else {
        return nullptr;
      }
    }
  }
}

/// Match `d2:f64 = l.fadd(v.extract(vxy2:(vec f64 2), 0), l.fadd(v.extract(vxy2, 1), l.fmul(dz:f64, dz)))`.
// local
[[nodiscard]] AlVal xa_air_r16ds_match_d2(std::vector<AlVal> iv, std::string nm, auto dm, auto um, auto ext_m, auto vt) {
  if (!(xa_air_r16ds_one_use_p(nm, um, ext_m))) {
    return nullptr;
  } else {
    const auto kd = al_get(dm, nm);
    if (al_is_null(kd)) {
      return nullptr;
    } else {
      const auto ins = al_vec_ref(iv, kd);
      const auto as = xa_air_inst_args(ins);
      const auto dnm = xa_air_r16ds_f64_dst_nm(ins);
      if (!((!al_is_null(dnm)) &&
        al_equal(al_str(xa_air_inst_op(ins)), "l.fadd") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")))) {
        return nullptr;
      } else {
        const auto e0 = xa_air_r16ds_match_ext(
          iv,
          xa_air_v_op_arg1(al_nth(int64_t{0}, as)),
          int64_t{0},
          dm,
          um,
          ext_m,
          vt
        );
        const auto snm = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
        const auto ks = al_if(((!al_is_null(e0)) && xa_air_r16ds_one_use_p(snm, um, ext_m)), [&]() { return al_get(dm, snm); }, [&]() { return nullptr; });
        if (al_is_null(ks)) {
          return nullptr;
        } else {
          const auto sins = al_vec_ref(iv, ks);
          const auto sas = xa_air_inst_args(sins);
          const auto sdnm = xa_air_r16ds_f64_dst_nm(sins);
          if (!((!al_is_null(sdnm)) &&
            al_equal(al_str(xa_air_inst_op(sins)), "l.fadd") &&
            (xa_list_len(sas) == int64_t{2}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, sas)), al_sym("var")) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sas)), al_sym("var")))) {
            return nullptr;
          } else {
            const auto e1 = xa_air_r16ds_match_ext(
              iv,
              xa_air_v_op_arg1(al_nth(int64_t{0}, sas)),
              int64_t{1},
              dm,
              um,
              ext_m,
              vt
            );
            const auto sq = xa_air_r16ds_match_sq(iv, xa_air_v_op_arg1(al_nth(int64_t{1}, sas)), dm, um, ext_m, vt);
            if ((!al_is_null(e1)) && (!al_is_null(sq)) && al_equal(al_tail(e0), al_tail(e1))) {
              return al_list(
                al_tail(e0),
                al_tail(sq),
                al_list(kd, ks, al_head(e0), al_head(e1), al_head(sq))
              );
            } else {
              return nullptr;
            }
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_pack_d2_scan(std::vector<AlVal> iv, int64_t i, int64_t n, auto dm, auto um, auto ext_m, auto vt, auto taken, auto del_m, auto rep_m, auto chg) {
  if (i >= n) {
    return al_list(del_m, rep_m, taken, chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto v2ty = al_list(al_sym("vec"), "f64", int64_t{2});
    if (al_equal(op, "v.pack") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      al_truthy(xa_air_type_eq_p(xa_air_v_dst_type(al_head(ds)), v2ty)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_truthy(xa_air_type_eq_p(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), v2ty)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
      (!(al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), xa_air_v_op_arg1(al_nth(int64_t{2}, as)))))) {
      const auto m1 = xa_air_r16ds_match_d2(iv, xa_air_v_op_arg1(al_nth(int64_t{1}, as)), dm, um, ext_m, vt);
      const auto m2 = al_if(al_is_null(m1), [&]() { return nullptr; }, [&]() { return xa_air_r16ds_match_d2(iv, xa_air_v_op_arg1(al_nth(int64_t{2}, as)), dm, um, ext_m, vt); });
      if (al_is_null(m1) || al_is_null(m2)) {
        return xa_air_r16ds_pack_d2_scan(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          dm,
          um,
          ext_m,
          vt,
          taken,
          del_m,
          rep_m,
          chg
        );
      } else {
        const auto vx2 = xa_air_opt_loop_fresh_blk("_r16x2_", "", i, vt, taken);
        const auto t1 = al_put(taken, vx2, true);
        const auto vy2 = xa_air_opt_loop_fresh_blk("_r16y2_", "", i, vt, t1);
        const auto t2 = al_put(t1, vy2, true);
        const auto vz = xa_air_opt_loop_fresh_blk("_r16z_", "", i, vt, t2);
        const auto t3 = al_put(t2, vz, true);
        const auto vz2 = xa_air_opt_loop_fresh_blk("_r16z2_", "", i, vt, t3);
        const auto t4 = al_put(t3, vz2, true);
        const auto vsy = xa_air_opt_loop_fresh_blk("_r16sy_", "", i, vt, t4);
        const auto t5 = al_put(t4, vsy, true);
        const auto is6 = al_list(
          xa_air_mk_inst(
            al_list(al_list(vx2, v2ty)),
            "v.pack",
            al_list(
              al_list(al_sym("imm-type"), v2ty),
              al_list(al_sym("var"), al_nth(int64_t{0}, m1)),
              al_list(al_sym("var"), al_nth(int64_t{0}, m2))
            ),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(vy2, v2ty)),
            "v.packh",
            al_list(
              al_list(al_sym("imm-type"), v2ty),
              al_list(al_sym("var"), al_nth(int64_t{0}, m1)),
              al_list(al_sym("var"), al_nth(int64_t{0}, m2))
            ),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(vz, v2ty)),
            "v.pack",
            al_list(
              al_list(al_sym("imm-type"), v2ty),
              al_list(al_sym("var"), al_nth(int64_t{1}, m1)),
              al_list(al_sym("var"), al_nth(int64_t{1}, m2))
            ),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(vz2, v2ty)),
            "v.mul",
            al_list(al_list(al_sym("var"), vz), al_list(al_sym("var"), vz)),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(vsy, v2ty)),
            "v.add",
            al_list(al_list(al_sym("var"), vy2), al_list(al_sym("var"), vz2)),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            ds,
            "v.add",
            al_list(al_list(al_sym("var"), vx2), al_list(al_sym("var"), vsy)),
            nullptr,
            nullptr,
            nullptr
          )
        );
        const auto dm1 = xa_air_r16ds_add_set(
          al_nth(int64_t{2}, m1),
          xa_air_r16ds_add_set(al_nth(int64_t{2}, m2), del_m)
        );
        return xa_air_r16ds_pack_d2_scan(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          dm,
          um,
          ext_m,
          vt,
          t5,
          dm1,
          al_put(rep_m, i, is6),
          true
        );
      }
    } else {
      return xa_air_r16ds_pack_d2_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        dm,
        um,
        ext_m,
        vt,
        taken,
        del_m,
        rep_m,
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_pack_d2_emit(std::vector<AlVal> iv, int64_t i, int64_t n, auto del_m, auto rep_m, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    if (al_has(del_m, i)) {
      return xa_air_r16ds_pack_d2_emit(iv, al_fx_add(i, int64_t{1}), n, del_m, rep_m, acc);
    } else if (al_has(rep_m, i)) {
      return xa_air_r16ds_pack_d2_emit(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        del_m,
        rep_m,
        xa_append_fast(al_reverse(al_get(rep_m, i)), acc)
      );
    } else {
      return xa_air_r16ds_pack_d2_emit(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        del_m,
        rep_m,
        al_cons(al_vec_ref(iv, i), acc)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_pack_d2(std::vector<AlVal> iv, auto ext_m, auto vt, auto taken) {
  const auto n = al_len(iv);
  const auto sc = xa_air_r16ds_scan_blk(iv, int64_t{0}, n, AlMap{}, AlMap{}, int64_t{0}, int64_t{0});
  const auto r = xa_air_r16ds_pack_d2_scan(
    iv,
    int64_t{0},
    n,
    al_nth(int64_t{0}, sc),
    al_nth(int64_t{1}, sc),
    ext_m,
    vt,
    taken,
    AlMap{},
    AlMap{},
    nullptr
  );
  if (!(al_truthy(al_nth(int64_t{3}, r)))) {
    return al_list(iv, taken, nullptr);
  } else {
    return al_list(
      xa_air_r16ds_pack_d2_emit(
        iv,
        int64_t{0},
        n,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        nullptr
      ),
      al_nth(int64_t{2}, r),
      true
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_group_loop(std::vector<AlVal> iv, int64_t ins_pos, auto ext_m, auto vt, auto taken, int64_t rem, auto chg) {
  const auto n = al_len(iv);
  if ((rem <= int64_t{0}) || (ins_pos >= n)) {
    return al_list(iv, taken, chg, ins_pos);
  } else {
    const auto k = xa_air_r16ds_find_vsqrt(iv, ins_pos, n);
    if (k < int64_t{0}) {
      return al_list(iv, taken, chg, ins_pos);
    } else {
      const auto sc = xa_air_r16ds_scan_blk(iv, int64_t{0}, n, AlMap{}, AlMap{}, int64_t{0}, int64_t{0});
      const auto dm = al_nth(int64_t{0}, sc);
      const auto um = al_nth(int64_t{1}, sc);
      const auto ch = xa_air_r16ds_vchain(iv, k, n, um, ext_m);
      if (al_is_null(ch)) {
        return al_list(iv, taken, chg, ins_pos);
      } else {
        const auto end_i = al_nth(int64_t{4}, ch);
        const auto sr = xa_air_r16ds_scan_range_stores(iv, ins_pos, end_i, nullptr);
        if (!al_truthy(al_head(sr))) {
          return al_list(iv, taken, chg, ins_pos);
        } else {
          const auto sl = xa_air_r16ds_gslice(
            iv,
            ins_pos,
            k,
            dm,
            xa_air_r16ds_chain_roots(iv, ch),
            AlMap{},
            int64_t{0}
          );
          if (al_is_null(sl) ||
            (al_is_pair(al_tail(sr)) &&
              (!(al_truthy(xa_air_r16ds_slice_mem_ok_p(iv, al_map_keys(sl), al_tail(sr))))))) {
            return al_list(iv, taken, chg, ins_pos);
          } else {
            const auto ch_m = xa_air_r16ds_ch_map(ch, AlMap{});
            const auto move_m = xa_air_r16ds_gcalc_move(
              iv,
              al_fx_sub(k, int64_t{1}),
              ins_pos,
              sl,
              ch_m,
              um,
              ext_m,
              AlMap{}
            );
            const auto er = xa_air_r16ds_emit_slice(
              iv,
              ins_pos,
              k,
              sl,
              move_m,
              vt,
              taken,
              AlMap{},
              xa_air_r16ds_copy_pre(iv, int64_t{0}, ins_pos, nullptr)
            );
            const auto a1 = xa_air_r16ds_emit_chain_is(
              iv,
              k,
              end_i,
              ch_m,
              al_nth(int64_t{1}, er),
              al_nth(int64_t{0}, er)
            );
            const auto new_pos = xa_list_len(a1);
            const auto skip_m = xa_air_r16ds_union_m(move_m, ch_m);
            const auto niv = xa_air_r16ds_copy_rest(iv, ins_pos, n, skip_m, a1);
            return xa_air_r16ds_group_loop(
              niv,
              new_pos,
              ext_m,
              vt,
              al_nth(int64_t{2}, er),
              al_fx_sub(rem, int64_t{1}),
              true
            );
          }
        }
      }
    }
  }
}

/// Phase 4 of R16-3: Sink pure `v.load`/`l.load` instructions in `[0 .. hi)` whose FIRST use is `>= hi` (strictly
/// after the grouped `v.sqrt`/`v.div` prefix!) right to `hi` whenever no aliasing store sits in `[0 .. hi)`.
/// Frees XMM registers that are only needed for post-divider updates so all grouped `sqrtpd`/`divpd` results stay in registers!
// local
[[nodiscard]] int64_t xa_air_r16ds_first_use(auto us, int64_t best) {
  if (al_is_null(us)) {
    return best;
  } else {
    const auto u = al_head(us);
    return xa_air_r16ds_first_use(
      al_tail(us),
      al_if((u < best), [&]() { return u; }, [&]() { return best; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_sink_loads_scan(std::vector<AlVal> iv, int64_t i, int64_t hi, auto um, auto ext_m, auto sts, auto sink_m) {
  if (i >= hi) {
    return sink_m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto mi = xa_air_r16ds_const_mem_info(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dnm = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    if ((!al_is_null(dnm)) &&
      al_is_pair(mi) &&
      al_eq(al_head(mi), al_sym("ld")) &&
      (al_is_null(sts) || al_truthy(xa_air_r16ds_ld_disjoint_sts_p(mi, sts))) &&
      al_truthy([&]() -> AlVal {
        const auto us = al_get(um, dnm);
        return (al_is_pair(us) && (xa_air_r16ds_first_use(us, int64_t{999999999}) >= hi));
      }())) {
      return xa_air_r16ds_sink_loads_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        hi,
        um,
        ext_m,
        sts,
        al_put(sink_m, i, true)
      );
    } else {
      return xa_air_r16ds_sink_loads_scan(iv, al_fx_add(i, int64_t{1}), hi, um, ext_m, sts, sink_m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_sink_loads_emit(std::vector<AlVal> iv, int64_t i, int64_t hi, int64_t n, auto sink_m, auto sunk, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else if (i == hi) {
    return xa_air_r16ds_sink_loads_emit(
      iv,
      al_fx_add(i, int64_t{1}),
      hi,
      n,
      sink_m,
      nullptr,
      al_cons(al_vec_ref(iv, i), xa_append_fast(sunk, acc))
    );
  } else if ((i < hi) && al_has(sink_m, i)) {
    return xa_air_r16ds_sink_loads_emit(
      iv,
      al_fx_add(i, int64_t{1}),
      hi,
      n,
      sink_m,
      al_cons(al_vec_ref(iv, i), sunk),
      acc
    );
  } else {
    return xa_air_r16ds_sink_loads_emit(
      iv,
      al_fx_add(i, int64_t{1}),
      hi,
      n,
      sink_m,
      sunk,
      al_cons(al_vec_ref(iv, i), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_sink_prefix_loads(std::vector<AlVal> iv, int64_t hi, auto ext_m) {
  const auto n = al_len(iv);
  const auto sr = xa_air_r16ds_scan_range_stores(iv, int64_t{0}, al_fx_sub(hi, int64_t{1}), nullptr);
  if ((hi <= int64_t{1}) || (hi >= n) || (!al_truthy(al_head(sr)))) {
    return al_cons(iv, nullptr);
  } else {
    const auto sc = xa_air_r16ds_scan_blk(iv, int64_t{0}, n, AlMap{}, AlMap{}, int64_t{0}, int64_t{0});
    const auto sm = xa_air_r16ds_sink_loads_scan(
      iv,
      int64_t{0},
      hi,
      al_nth(int64_t{1}, sc),
      ext_m,
      al_tail(sr),
      AlMap{}
    );
    if (al_len(sm) == int64_t{0}) {
      return al_cons(iv, nullptr);
    } else {
      return al_cons(xa_air_r16ds_sink_loads_emit(iv, int64_t{0}, hi, n, sm, nullptr, nullptr), true);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto vt, auto taken, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blks; }), chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto ni = al_len(iv);
    const auto sc = [&]() -> AlVal {
      if ((ni >= int64_t{4}) &&
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) {
        return xa_air_r16ds_scan_blk(iv, int64_t{0}, ni, AlMap{}, AlMap{}, int64_t{0}, int64_t{0});
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(sc) || (al_nth(int64_t{2}, sc) < int64_t{2})) {
      return xa_air_r16ds_blks(blks, al_fx_add(b, int64_t{1}), nb, vt, taken, al_cons(blk, acc), chg);
    } else {
      const auto ext_m = xa_air_r16ds_ext_uses(blks, int64_t{0}, nb, b, AlMap{});
      const auto r = xa_air_r16ds_blk_rounds(iv, ext_m, vt, taken, int64_t{16}, nullptr);
      const auto iv1 = al_nth(int64_t{0}, r);
      const auto tk1 = al_nth(int64_t{1}, r);
      const auto ch1 = al_nth(int64_t{2}, r);
      const auto k0 = al_if(al_truthy(ch1), [&]() { return xa_air_r16ds_find_vsqrt(iv1, int64_t{0}, al_len(iv1)); }, [&]() { return int64_t{-1}; });
      const auto gr = [&]() -> AlVal {
        if (k0 >= int64_t{0}) {
          const auto sc0 = xa_air_r16ds_scan_blk(
            iv1,
            int64_t{0},
            al_len(iv1),
            AlMap{},
            AlMap{},
            int64_t{0},
            int64_t{0}
          );
          const auto ch0 = xa_air_r16ds_vchain(iv1, k0, al_len(iv1), al_nth(int64_t{1}, sc0), ext_m);
          if (al_is_null(ch0)) {
            return al_list(iv1, tk1, nullptr, int64_t{0});
          } else {
            return xa_air_r16ds_group_loop(
              iv1,
              al_fx_add(al_nth(int64_t{4}, ch0), int64_t{1}),
              ext_m,
              vt,
              tk1,
              int64_t{4},
              nullptr
            );
          }
        } else {
          return al_list(iv1, tk1, nullptr, int64_t{0});
        }
      }();
      const auto sk = al_if(al_truthy(al_nth(int64_t{2}, gr)), [&]() { return xa_air_r16ds_sink_prefix_loads(al_nth(int64_t{0}, gr), al_nth(int64_t{3}, gr), ext_m); }, [&]() { return al_cons(al_nth(int64_t{0}, gr), nullptr); });
      const auto dr = al_if((al_truthy(ch1) || al_truthy(al_nth(int64_t{2}, gr))), [&]() { return xa_air_r16ds_pack_d2(al_head(sk), ext_m, vt, al_nth(int64_t{1}, gr)); }, [&]() { return al_list(al_head(sk), al_nth(int64_t{1}, gr), nullptr); });
      const auto iv2 = al_nth(int64_t{0}, dr);
      const auto tk2 = al_nth(int64_t{1}, dr);
      const auto ch2 = al_or(
        ch1,
        [&]() -> AlVal {
          return al_or(
            al_nth(int64_t{2}, gr),
            [&]() -> AlVal {
              return al_or(al_tail(sk), [&]() -> AlVal { return al_nth(int64_t{2}, dr); });
            }
          );
        }
      );
      const auto nblk = [&]() -> AlVal {
        if (al_truthy(ch2)) {
          return xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            iv2,
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
          );
        } else {
          return blk;
        }
      }();
      return xa_air_r16ds_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        vt,
        tk2,
        al_cons(nblk, acc),
        al_or(chg, [&]() -> AlVal { return ch2; })
      );
    }
  }
}

/// Match a full 4-inst `(vec f64 2)` chain starting at `k`: `v.sqrt`, `v.mul`, `v.broadcast`, `v.div`.
/// Returns `(k end-i vx-nm num-nm dv-dst-nm)` or `nil`.
// local
[[nodiscard]] AlVal xa_air_r16a4_match_ch(std::vector<AlVal> iv, int64_t k, int64_t n, auto vt) {
  if (al_fx_add(k, int64_t{3}) > al_fx_sub(n, int64_t{1})) {
    return nullptr;
  } else {
    const auto i0 = al_vec_ref(iv, k);
    const auto i1 = al_vec_ref(iv, al_fx_add(k, int64_t{1}));
    const auto i2 = al_vec_ref(iv, al_fx_add(k, int64_t{2}));
    const auto i3 = al_vec_ref(iv, al_fx_add(k, int64_t{3}));
    const auto v2ty = al_list(al_sym("vec"), "f64", int64_t{2});
    const auto sq = xa_air_r16ds_v2f64_dst(i0);
    const auto mp = xa_air_r16ds_v2f64_dst(i1);
    const auto dn = xa_air_r16ds_v2f64_dst(i2);
    const auto dv = xa_air_r16ds_v2f64_dst(i3);
    const auto a0 = xa_air_inst_args(i0);
    const auto a1 = xa_air_inst_args(i1);
    const auto a2 = xa_air_inst_args(i2);
    const auto a3 = xa_air_inst_args(i3);
    if ((!al_is_null(sq)) &&
      (!al_is_null(mp)) &&
      (!al_is_null(dn)) &&
      (!al_is_null(dv)) &&
      al_equal(al_str(xa_air_inst_op(i0)), "v.sqrt") &&
      al_equal(al_str(xa_air_inst_op(i1)), "v.mul") &&
      al_equal(al_str(xa_air_inst_op(i2)), "v.broadcast") &&
      al_equal(al_str(xa_air_inst_op(i3)), "v.div") &&
      (xa_list_len(a0) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(a0)), al_sym("var")) &&
      (xa_list_len(a1) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("var")) &&
      (xa_list_len(a2) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a2)), al_sym("imm-type")) &&
      al_truthy(xa_air_type_eq_p(xa_air_v_op_arg1(al_nth(int64_t{0}, a2)), v2ty)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a2)), al_sym("var")) &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, a2), vt)), "f64") &&
      (xa_list_len(a3) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a3)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a3)), al_sym("var"))) {
      const auto vx = xa_air_v_op_arg1(al_head(a0));
      const auto num = xa_air_v_op_arg1(al_nth(int64_t{1}, a2));
      if (((al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), vx) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), sq)) ||
          (al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), sq) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), vx))) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a3)), dn) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a3)), mp)) {
        return al_list(k, al_fx_add(k, int64_t{3}), vx, num, dv, sq, mp, dn);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] bool xa_air_r16a4_uses_before_p(auto us, int64_t lim) {
  if (al_is_null(us)) {
    return false;
  } else if (al_head(us) <= lim) {
    return true;
  } else {
    return xa_air_r16a4_uses_before_p(al_tail(us), lim);
  }
}

/// Find next pair of widenable adjacent 128-bit chains `(c1 c2)` in `iv` starting at `i`.
// local
[[nodiscard]] AlVal xa_air_r16a4_find_pair(std::vector<AlVal> iv, int64_t i, int64_t n, auto um, auto ext_m, auto vt) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto c1 = xa_air_r16a4_match_ch(iv, i, n, vt);
    if (al_is_null(c1) ||
      (!(xa_air_r16ds_one_use_p(al_nth(int64_t{5}, c1), um, ext_m))) ||
      (!(xa_air_r16ds_one_use_p(al_nth(int64_t{6}, c1), um, ext_m))) ||
      (!(xa_air_r16ds_one_use_p(al_nth(int64_t{7}, c1), um, ext_m)))) {
      return xa_air_r16a4_find_pair(iv, al_fx_add(i, int64_t{1}), n, um, ext_m, vt);
    } else {
      const auto k2 = xa_air_r16ds_find_vsqrt(iv, al_fx_add(al_nth(int64_t{1}, c1), int64_t{1}), n);
      if ((k2 < int64_t{0}) || (al_fx_sub(k2, al_nth(int64_t{1}, c1)) > int64_t{32})) {
        return xa_air_r16a4_find_pair(
          iv,
          al_fx_add(al_nth(int64_t{1}, c1), int64_t{1}),
          n,
          um,
          ext_m,
          vt
        );
      } else {
        const auto c2 = xa_air_r16a4_match_ch(iv, k2, n, vt);
        if ((!al_is_null(c2)) &&
          al_equal(al_nth(int64_t{3}, c1), al_nth(int64_t{3}, c2)) &&
          (!(xa_air_r16a4_uses_before_p(al_get(um, al_nth(int64_t{4}, c1)), al_nth(int64_t{1}, c2)))) &&
          xa_air_r16ds_one_use_p(al_nth(int64_t{5}, c2), um, ext_m) &&
          xa_air_r16ds_one_use_p(al_nth(int64_t{6}, c2), um, ext_m) &&
          xa_air_r16ds_one_use_p(al_nth(int64_t{7}, c2), um, ext_m)) {
          return al_cons(c1, c2);
        } else {
          return xa_air_r16a4_find_pair(
            iv,
            al_fx_add(al_nth(int64_t{1}, c1), int64_t{1}),
            n,
            um,
            ext_m,
            vt
          );
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r16a4_widen_one(std::vector<AlVal> iv, auto c1, auto c2, auto vt, auto taken) {
  const auto k1 = al_nth(int64_t{0}, c1);
  const auto k2 = al_nth(int64_t{0}, c2);
  const auto v4ty = al_list(al_sym("vec"), "f64", int64_t{4});
  const auto v2ty = al_list(al_sym("vec"), "f64", int64_t{2});
  const auto ypk = xa_air_opt_loop_fresh_blk("_a4pk_", "", k2, vt, taken);
  const auto t1 = al_put(taken, ypk, true);
  const auto ysq = xa_air_opt_loop_fresh_blk("_a4sq_", "", k2, vt, t1);
  const auto t2 = al_put(t1, ysq, true);
  const auto ymp = xa_air_opt_loop_fresh_blk("_a4mp_", "", k2, vt, t2);
  const auto t3 = al_put(t2, ymp, true);
  const auto ydn = xa_air_opt_loop_fresh_blk("_a4dn_", "", k2, vt, t3);
  const auto t4 = al_put(t3, ydn, true);
  const auto ydv = xa_air_opt_loop_fresh_blk("_a4dv_", "", k2, vt, t4);
  const auto t5 = al_put(t4, ydv, true);
  const auto i8 = al_list(
    xa_air_mk_inst(
      al_list(al_list(ypk, v4ty)),
      "v.pack",
      al_list(
        al_list(al_sym("imm-type"), v4ty),
        al_list(al_sym("var"), al_nth(int64_t{2}, c1)),
        al_list(al_sym("var"), al_nth(int64_t{2}, c2))
      ),
      nullptr,
      nullptr,
      nullptr
    ),
    xa_air_mk_inst(
      al_list(al_list(ysq, v4ty)),
      "v.sqrt",
      al_list(al_list(al_sym("var"), ypk)),
      nullptr,
      nullptr,
      nullptr
    ),
    xa_air_mk_inst(
      al_list(al_list(ymp, v4ty)),
      "v.mul",
      al_list(al_list(al_sym("var"), ypk), al_list(al_sym("var"), ysq)),
      nullptr,
      nullptr,
      nullptr
    ),
    xa_air_mk_inst(
      al_list(al_list(ydn, v4ty)),
      "v.broadcast",
      al_list(
        al_list(al_sym("imm-type"), v4ty),
        al_list(al_sym("var"), al_nth(int64_t{3}, c1))
      ),
      nullptr,
      nullptr,
      nullptr
    ),
    xa_air_mk_inst(
      al_list(al_list(ydv, v4ty)),
      "v.div",
      al_list(al_list(al_sym("var"), ydn), al_list(al_sym("var"), ymp)),
      nullptr,
      nullptr,
      nullptr
    ),
    xa_air_mk_inst(
      al_list(al_list(al_nth(int64_t{4}, c1), v2ty)),
      "v.extract",
      al_list(
        al_list(al_sym("imm-type"), v2ty),
        al_list(al_sym("var"), ydv),
        sexp(al_sym("imm-i"), int64_t{0})
      ),
      nullptr,
      nullptr,
      nullptr
    ),
    xa_air_mk_inst(
      al_list(al_list(al_nth(int64_t{4}, c2), v2ty)),
      "v.extract",
      al_list(
        al_list(al_sym("imm-type"), v2ty),
        al_list(al_sym("var"), ydv),
        sexp(al_sym("imm-i"), int64_t{1})
      ),
      nullptr,
      nullptr,
      nullptr
    ),
    xa_air_mk_inst(nullptr, "v.zeroupper", nullptr, nullptr, nullptr, nullptr)
  );
  const auto del_m = al_put(al_put(al_put(al_put(al_put(al_put(al_put(AlMap{}, k1, true), al_fx_add(k1, int64_t{1}), true), al_fx_add(k1, int64_t{2}), true), al_fx_add(k1, int64_t{3}), true), al_fx_add(k2, int64_t{1}), true), al_fx_add(k2, int64_t{2}), true), al_fx_add(k2, int64_t{3}), true);
  return al_cons(xa_air_r16ds_pack_d2_emit(
    iv,
    int64_t{0},
    al_len(iv),
    del_m,
    al_put(AlMap{}, k2, i8),
    nullptr
  ), t5);
}

// local
[[nodiscard]] AlVal xa_air_r16a4_widen_iv(std::vector<AlVal> iv, auto ext_m, auto vt, auto taken, int64_t rem, int64_t cnt) {
  if (rem <= int64_t{0}) {
    return al_list(iv, taken, cnt);
  } else {
    const auto sc = xa_air_r16ds_scan_blk(
      iv,
      int64_t{0},
      al_len(iv),
      AlMap{},
      AlMap{},
      int64_t{0},
      int64_t{0}
    );
    const auto pr = xa_air_r16a4_find_pair(iv, int64_t{0}, al_len(iv), al_nth(int64_t{1}, sc), ext_m, vt);
    if (al_is_null(pr)) {
      return al_list(iv, taken, cnt);
    } else {
      const auto r = xa_air_r16a4_widen_one(iv, al_head(pr), al_tail(pr), vt, taken);
      return xa_air_r16a4_widen_iv(
        al_head(r),
        ext_m,
        vt,
        al_tail(r),
        al_fx_sub(rem, int64_t{1}),
        al_fx_add(cnt, int64_t{1})
      );
    }
  }
}

/// Collision-free fresh renaming of every SSA var defined in `ps`/`iv` via `xa-air-opt-loop-fresh-blk`!
// local
[[nodiscard]] AlVal xa_air_r16a4_ren_ps(auto ps, std::string sfx, int64_t idx, auto vt, auto taken, auto sm, auto acc) {
  if (al_is_null(ps)) {
    return al_list(al_reverse(acc), sm, taken);
  } else {
    const auto p = al_head(ps);
    const auto nm = xa_air_v_param_name(p);
    const auto nn = xa_air_opt_loop_fresh_blk(al_cat(nm, sfx), "", idx, vt, taken);
    return xa_air_r16a4_ren_ps(
      al_tail(ps),
      sfx,
      al_fx_add(idx, int64_t{1}),
      vt,
      al_put(taken, nn, true),
      al_put(sm, nm, al_list(al_sym("var"), nn)),
      al_cons(al_list(nn, xa_air_v_param_type(p), xa_air_v_param_facts(p)), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r16a4_ren_ds(auto ds, std::string sfx, int64_t idx, auto vt, auto taken, auto sm, auto acc) {
  if (al_is_null(ds)) {
    return al_list(al_reverse(acc), sm, taken);
  } else {
    const auto d = al_head(ds);
    const auto nm = xa_air_v_dst_name(d);
    const auto nn = xa_air_opt_loop_fresh_blk(al_cat(nm, sfx), "", idx, vt, taken);
    return xa_air_r16a4_ren_ds(
      al_tail(ds),
      sfx,
      al_fx_add(idx, int64_t{1}),
      vt,
      al_put(taken, nn, true),
      al_put(sm, nm, al_list(al_sym("var"), nn)),
      al_cons(al_list(nn, xa_air_v_dst_type(d)), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r16a4_ren_iv(std::vector<AlVal> iv, int64_t i, int64_t n, std::string sfx, auto vt, auto taken, auto sm, auto acc) {
  if (i >= n) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), sm, taken);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto as1 = xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, nullptr);
    const auto dr = xa_air_r16a4_ren_ds(xa_air_inst_dsts(ins), sfx, i, vt, taken, sm, nullptr);
    return xa_air_r16a4_ren_iv(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      sfx,
      vt,
      al_nth(int64_t{2}, dr),
      al_nth(int64_t{1}, dr),
      al_cons(xa_air_mk_inst(
        al_nth(int64_t{0}, dr),
        xa_air_inst_op(ins),
        as1,
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      ), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r16a4_ren_ref(auto ref, std::string old_nm, std::string new_nm, auto sm) {
  const auto tnm = xa_air_r16_ref_nm(ref);
  const auto as1 = xa_air_opt_subst_ops(xa_air_r16_ref_args(ref), sm, nullptr);
  return al_list(
    al_sym("blk-ref"),
    al_if(al_equal(tnm, old_nm), [&]() { return new_nm; }, [&]() { return tnm; }),
    as1
  );
}

// local
[[nodiscard]] AlVal xa_air_r16a4_pvars(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_air_r16a4_pvars(
      al_tail(ps),
      al_cons(al_list(al_sym("var"), xa_air_v_param_name(al_head(ps))), acc)
    );
  }
}

/// Dual-dispatch 3-block tail-loop `(entry -> br exit body, body -> jump entry)` behind `lv-avx2`!
[[nodiscard]] AlVal xa_air_opt_r16_avx2_divsqrt_fn(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  const auto at = xa_air_fn_attrs(fn);
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    (!(nb == int64_t{3})) ||
    al_truthy(xa_air_v_has_attr_p(at, "opt-size")) ||
    al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) ||
    al_truthy(xa_air_v_has_attr_p(at, "ffi-export")) ||
    al_truthy(xa_air_opt_lv_avx2_p(fn))) {
    return fn;
  } else {
    const auto b0 = al_at_c<0>(blks);
    const auto b1 = al_at_c<1>(blks);
    const auto b2 = al_at_c<2>(blks);
    const auto t0 = xa_air_blk_term(b0);
    const auto t1 = xa_air_blk_term(b1);
    const auto t2 = xa_air_blk_term(b2);
    if (!((!al_is_null(t0)) &&
      al_equal(al_str(xa_air_term_op(t0)), "br") &&
      (xa_list_len(xa_air_term_args(t0)) == int64_t{3}) &&
      (!al_is_null(t1)) &&
      al_equal(al_str(xa_air_term_op(t1)), "ret") &&
      (al_len(xa_air_blk_insts(b1)) == int64_t{0}) &&
      (!al_is_null(t2)) &&
      al_equal(al_str(xa_air_term_op(t2)), "jump") &&
      (xa_list_len(xa_air_term_args(t2)) == int64_t{1}) &&
      al_equal(xa_air_r16_ref_nm(al_nth(int64_t{1}, xa_air_term_args(t0))), al_str(xa_air_blk_name(b1))) &&
      al_equal(xa_air_r16_ref_nm(al_nth(int64_t{2}, xa_air_term_args(t0))), al_str(xa_air_blk_name(b2))) &&
      al_is_null(xa_air_blk_params(b1)) &&
      al_is_null(xa_air_blk_params(b2)) &&
      al_equal(xa_air_r16_ref_nm(al_head(xa_air_term_args(t2))), al_str(xa_air_blk_name(b0))))) {
      return fn;
    } else {
      const auto vt = xa_air_fn_valtbl(fn);
      const auto bi = xa_air_fn_blkidx(fn);
      const auto ext_m = xa_air_r16ds_ext_uses(blks, int64_t{0}, nb, int64_t{2}, AlMap{});
      const auto wr = xa_air_r16a4_widen_iv(xa_air_blk_insts(b2), ext_m, vt, bi, int64_t{8}, int64_t{0});
      if (al_nth(int64_t{2}, wr) < int64_t{1}) {
        return fn;
      } else {
        const auto tk0 = al_nth(int64_t{1}, wr);
        const auto hnm = al_str(xa_air_blk_name(b0));
        const auto hs2 = xa_air_opt_loop_fresh_blk("_a4s2_", "", int64_t{0}, vt, tk0);
        const auto tk1 = al_put(tk0, hs2, true);
        const auto ha4 = xa_air_opt_loop_fresh_blk("_a4h_", "", int64_t{0}, vt, tk1);
        const auto tk2 = al_put(tk1, ha4, true);
        const auto ba4 = xa_air_opt_loop_fresh_blk("_a4b_", "", int64_t{0}, vt, tk2);
        const auto tk3 = al_put(tk2, ba4, true);
        const auto ea4 = xa_air_opt_loop_fresh_blk("_a4e_", "", int64_t{0}, vt, tk3);
        const auto tk4 = al_put(tk3, ea4, true);
        const auto hx = xa_air_opt_loop_fresh_blk("_a4hx_", "", int64_t{0}, vt, tk4);
        const auto tk5 = al_put(tk4, hx, true);
        const auto ps0 = xa_air_blk_params(b0);
        const auto pv0 = xa_air_r16a4_pvars(ps0, nullptr);
        const auto r_h0 = xa_air_r16a4_ren_ps(ps0, "_s2_", int64_t{0}, vt, tk5, AlMap{}, nullptr);
        const auto r_h0i = xa_air_r16a4_ren_iv(
          xa_air_blk_insts(b0),
          int64_t{0},
          al_len(xa_air_blk_insts(b0)),
          "_s2_",
          vt,
          al_nth(int64_t{2}, r_h0),
          al_nth(int64_t{1}, r_h0),
          nullptr
        );
        const auto sm_s2 = al_nth(int64_t{1}, r_h0i);
        const auto tk6 = al_nth(int64_t{2}, r_h0i);
        const auto b_hs2 = xa_air_mk_blk(
          int64_t{1},
          hs2,
          al_nth(int64_t{0}, r_h0),
          al_nth(int64_t{0}, r_h0i),
          xa_air_mk_term(
            "br",
            al_list(
              al_head(xa_air_opt_subst_ops(al_list(al_nth(int64_t{0}, xa_air_term_args(t0))), sm_s2, nullptr)),
              al_nth(int64_t{1}, xa_air_term_args(t0)),
              al_nth(int64_t{2}, xa_air_term_args(t0))
            ),
            xa_air_term_src(t0),
            xa_air_term_attrs(t0)
          ),
          xa_air_blk_attrs(b0)
        );
        const auto b_e1 = xa_air_mk_blk(
          int64_t{2},
          xa_air_blk_name(b1),
          nullptr,
          xa_air_blk_insts(b1),
          xa_air_mk_term(
            "ret",
            xa_air_opt_subst_ops(xa_air_term_args(t1), sm_s2, nullptr),
            xa_air_term_src(t1),
            xa_air_term_attrs(t1)
          ),
          xa_air_blk_attrs(b1)
        );
        const auto r_b2 = xa_air_r16a4_ren_iv(
          xa_air_blk_insts(b2),
          int64_t{0},
          al_len(xa_air_blk_insts(b2)),
          "_s2_",
          vt,
          tk6,
          sm_s2,
          nullptr
        );
        const auto tk7 = al_nth(int64_t{2}, r_b2);
        const auto b_b2 = xa_air_mk_blk(
          int64_t{3},
          xa_air_blk_name(b2),
          nullptr,
          al_nth(int64_t{0}, r_b2),
          xa_air_mk_term(
            "jump",
            al_list(xa_air_r16a4_ren_ref(al_head(xa_air_term_args(t2)), hnm, hs2, al_nth(int64_t{1}, r_b2))),
            xa_air_term_src(t2),
            xa_air_term_attrs(t2)
          ),
          xa_air_blk_attrs(b2)
        );
        const auto r_ha = xa_air_r16a4_ren_ps(ps0, "_a4_", int64_t{0}, vt, tk7, AlMap{}, nullptr);
        const auto r_hai = xa_air_r16a4_ren_iv(
          xa_air_blk_insts(b0),
          int64_t{0},
          al_len(xa_air_blk_insts(b0)),
          "_a4_",
          vt,
          al_nth(int64_t{2}, r_ha),
          al_nth(int64_t{1}, r_ha),
          nullptr
        );
        const auto sm_a4 = al_nth(int64_t{1}, r_hai);
        const auto tk8 = al_nth(int64_t{2}, r_hai);
        const auto b_ha4 = xa_air_mk_blk(
          int64_t{4},
          ha4,
          al_nth(int64_t{0}, r_ha),
          al_nth(int64_t{0}, r_hai),
          xa_air_mk_term(
            "br",
            al_list(
              al_head(xa_air_opt_subst_ops(al_list(al_nth(int64_t{0}, xa_air_term_args(t0))), sm_a4, nullptr)),
              al_list(al_sym("blk-ref"), ea4, nullptr),
              al_list(al_sym("blk-ref"), ba4, nullptr)
            ),
            xa_air_term_src(t0),
            xa_air_term_attrs(t0)
          ),
          xa_air_blk_attrs(b0)
        );
        const auto b_ea4 = xa_air_mk_blk(
          int64_t{5},
          ea4,
          nullptr,
          std::vector<AlVal>{xa_air_mk_inst(nullptr, "v.zeroupper", nullptr, nullptr, nullptr, nullptr)},
          xa_air_mk_term(
            "ret",
            xa_air_opt_subst_ops(xa_air_term_args(t1), sm_a4, nullptr),
            xa_air_term_src(t1),
            xa_air_term_attrs(t1)
          ),
          nullptr
        );
        const auto r_ba = xa_air_r16a4_ren_iv(
          al_nth(int64_t{0}, wr),
          int64_t{0},
          al_len(al_nth(int64_t{0}, wr)),
          "_a4_",
          vt,
          tk8,
          sm_a4,
          nullptr
        );
        const auto b_ba4 = xa_air_mk_blk(
          int64_t{6},
          ba4,
          nullptr,
          al_nth(int64_t{0}, r_ba),
          xa_air_mk_term(
            "jump",
            al_list(xa_air_r16a4_ren_ref(al_head(xa_air_term_args(t2)), hnm, ha4, al_nth(int64_t{1}, r_ba))),
            xa_air_term_src(t2),
            xa_air_term_attrs(t2)
          ),
          xa_air_blk_attrs(b2)
        );
        const auto b_sel = xa_air_mk_blk(
          int64_t{0},
          hnm,
          ps0,
          std::vector<AlVal>{
            xa_air_mk_inst(
              al_list(al_list(hx, "b1")),
              "l.cpu.has",
              al_list(sexp(al_sym("imm-sym"), "avx2-fma")),
              nullptr,
              nullptr,
              nullptr
            ),
          },
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), hx),
              al_list(al_sym("blk-ref"), ha4, pv0),
              al_list(al_sym("blk-ref"), hs2, pv0)
            ),
            nullptr,
            nullptr
          ),
          al_list("lv-avx2")
        );
        return xa_air_opt_lv_avx2_eff(
          xa_air_opt_rebuild_fn(
            fn,
            std::vector<AlVal>{b_sel, b_hs2, b_e1, b_b2, b_ha4, b_ea4, b_ba4}
          )
        );
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r16_f64_divsqrt_slp_fn(auto fn) {
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "opt-size")) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "wproof-body"))) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    const auto r = xa_air_r16ds_blks(blks, int64_t{0}, nb, xa_air_fn_valtbl(fn), AlMap{}, nullptr, nullptr);
    if (!al_truthy(al_tail(r))) {
      return fn;
    } else {
      return xa_air_opt_r16_avx2_divsqrt_fn(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, al_head(r))));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r16_ref_nm(auto ref) {
  if (al_eq(xa_air_v_op_tag(ref), al_sym("blk-ref"))) {
    return al_str(xa_air_v_op_arg1(ref));
  } else {
    return "";
  }
}

// local
[[nodiscard]] AlVal xa_air_r16_ref_args(auto ref) {
  if (al_eq(xa_air_v_op_tag(ref), al_sym("blk-ref"))) {
    return xa_air_v_op_arg2(ref);
  } else {
    return nullptr;
  }
}

/// Direct AIR-L text wrapper for `xa-air-opt-r16-f64-divsqrt-slp-fn` (used by unit tests).
[[nodiscard]] std::string xa_air_opt_r16_f64_divsqrt_slp_text(std::string txt) {
  const auto pr = xa_air_parse_str(txt);
  if (al_is_null(al_head(pr))) {
    throw std::runtime_error(al_str(al_tail(pr)));
  } else {
    const auto m = al_tail(pr);
    const auto fns = xa_air_mod_funcs(m);
    return xa_air_print_mod(
      xa_air_mk_mod(
        xa_air_mod_name(m),
        xa_air_mod_data(m),
        xa_air_r16ds_map_fns(fns, nullptr),
        xa_air_mod_attrs(m)
      )
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r16ds_map_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_r16ds_map_fns(
      al_tail(fns),
      al_cons(xa_air_opt_r16_f64_divsqrt_slp_fn(al_head(fns)), acc)
    );
  }
}

