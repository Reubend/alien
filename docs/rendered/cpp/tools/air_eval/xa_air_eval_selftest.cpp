// [Alien pure view (cpp) | 32 fns, 0 structs | 28 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline AlVal al_print_err(const AlVal&) { return nullptr; }

[[nodiscard]] std::string xaire_repeat_wrap(int64_t n, std::string inner);
[[nodiscard]] std::string xaire_repeat_wrap_loop(int64_t n, XaaeStrList opens, XaaeStrList closes);

/// Formats a terminal interpreter outcome (`done`, `trap`, or `fact-fail`) into its canonical CLI/test output line.
[[nodiscard]] std::string xaire_res_ok_str(XaaeAnyList res) {
  if (al_eq(al_head(res), al_sym("done"))) {
    const auto vs = al_tail(res);
    if (al_is_null(vs)) {
      return "(values)";
    } else if (al_is_null(al_tail(vs))) {
      return xaire_format_val(al_head(vs));
    } else {
      return al_cat("(values ", al_cat(xaire_join_sp(xaire_fmt_vals_list(vs, nullptr)), ")"));
    }
  } else if (al_eq(al_head(res), al_sym("trap"))) {
    return al_cat("(trap ", al_cat(al_nth(int64_t{1}, res), al_cat(" ", al_cat(al_format_sexp(al_nth(int64_t{2}, res)), ")"))));
  } else {
    return al_cat("(fact-fail ", al_cat(al_format_sexp(al_nth(int64_t{1}, res)), ")"));
  }
}

/// Executes one self-test AIR module against an expected result tag/value and records its pass/fail entry.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_st_check(std::string name, std::string src, std::optional<std::string> fn, XaaeAnyList args, AlVal fuel, bool chk, AlSym exp_tag, std::string exp_val, XaaeStList acc) {
  const auto [res, _out] = xaire_run_src_io(src, fn, args, fuel, chk);
  const auto tag = al_head(res);
  const auto pass = [&]() -> AlVal {
    if (!(al_eq(tag, exp_tag))) {
      return nullptr;
    } else if (al_eq(exp_tag, al_sym("done"))) {
      return al_equal(xaire_res_ok_str(res), exp_val);
    } else if (al_eq(exp_tag, al_sym("trap"))) {
      return al_equal(al_nth(int64_t{1}, res), exp_val);
    } else if (al_eq(exp_tag, al_sym("fact-fail"))) {
      return true;
    } else {
      return nullptr;
    }
  }();
  return al_cons(std::vector<AlVal>{name, pass, xaire_res_ok_str(res), exp_val}, acc);
}

/// Executes one self-test AIR module with stdout capture and verifies both outcome and exact stdout bytes.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_st_check_io(std::string name, std::string src, std::optional<std::string> fn, XaaeAnyList args, AlVal fuel, bool chk, AlSym exp_tag, std::string exp_val, std::string exp_out, XaaeStList acc) {
  const auto [res, out] = xaire_run_src_io(src, fn, args, fuel, chk);
  const auto tag = al_head(res);
  const auto res_ok = [&]() -> AlVal {
    if (!(al_eq(tag, exp_tag))) {
      return nullptr;
    } else if (al_eq(exp_tag, al_sym("done"))) {
      return al_equal(xaire_res_ok_str(res), exp_val);
    } else if (al_eq(exp_tag, al_sym("trap"))) {
      return al_equal(al_nth(int64_t{1}, res), exp_val);
    } else if (al_eq(exp_tag, al_sym("fact-fail"))) {
      return true;
    } else {
      return nullptr;
    }
  }();
  const auto pass = al_and(res_ok, [&]() -> AlVal { return al_equal(out, exp_out); });
  return al_cons(std::vector<AlVal>{
    name,
    pass,
    al_cat(xaire_res_ok_str(res), al_cat(" stdout=", al_format_sexp(out))),
    al_cat(exp_val, al_cat(" stdout=", al_format_sexp(exp_out))),
  }, acc);
}

/// Runs self-test cases `1.airh_sum_list` to `6.hfx_wrap_shift64` (6 checks), prepending each result to `acc`.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_01(XaaeStList acc) {
  const auto m1 = "(air-module m1\n                (func sum-list ((xs val) (acc val)) -> (val)\n                  (block entry ((xs val) (acc val))\n                    (= (c b1) (h.null? xs))\n                    (br c done step))\n                  (block done () (ret acc))\n                  (block step ()\n                    (= p (h.refine xs (kind pair)))\n                    (= tl (h.cdr p))\n                    (= hd (h.car p))\n                    (= s (h.add acc hd))\n                    (jump entry tl s)))\n                (func xa_main () -> (val)\n                  (block entry ()\n                    (= n0 (h.const nil))\n                    (= c4 (h.const 40)) (= l4 (h.cons c4 n0))\n                    (= c3 (h.const 30)) (= l3 (h.cons c3 l4))\n                    (= c2 (h.const 20)) (= l2 (h.cons c2 l3))\n                    (= c1 (h.const 10)) (= l1 (h.cons c1 l2))\n                    (= z (h.const 0))\n                    (= r (call sum-list l1 z))\n                    (ret r))))";
  const auto acc_2 = xaire_st_check(
    "1.airh_sum_list",
    m1,
    "xa_main",
    nullptr,
    int64_t{100000},
    true,
    al_sym("done"),
    "100",
    acc
  );
  const auto m2 = "(air-module m2\n                (func fact ((n val) (acc val)) -> (val)\n                  (block entry ((n val) (acc val))\n                    (= one (h.const 1))\n                    (= done? (h.le n one))\n                    (br done? bdone bstep))\n                  (block bdone () (ret acc))\n                  (block bstep ()\n                    (= one2 (h.const 1))\n                    (= n1 (h.sub n one2))\n                    (= acc1 (h.mul acc n))\n                    (tailcall fact n1 acc1)))\n                (func xa_main () -> (val)\n                  (block entry ()\n                    (= n (h.const 25))\n                    (= a (h.const 1))\n                    (= r (call fact n a))\n                    (ret r))))";
  const auto acc_3 = xaire_st_check(
    "2.airh_fact25_bigint",
    m2,
    "xa_main",
    nullptr,
    int64_t{100000},
    true,
    al_sym("done"),
    "15511210043330985984000000",
    acc_2
  );
  const auto m3 = "(air-module m3\n                (func ping ((n val) (acc val)) -> (val)\n                  (block entry ((n val) (acc val))\n                    (= z (h.const 0))\n                    (= c (h.le n z))\n                    (br c done step))\n                  (block done () (ret acc))\n                  (block step ()\n                    (= one (h.const 1))\n                    (= n1 (h.sub n one))\n                    (= a1 (h.add acc one))\n                    (tailcall pong n1 a1)))\n                (func pong ((n val) (acc val)) -> (val)\n                  (block entry ((n val) (acc val))\n                    (= z (h.const 0))\n                    (= c (h.le n z))\n                    (br c done step))\n                  (block done () (ret acc))\n                  (block step ()\n                    (= one (h.const 1))\n                    (= n1 (h.sub n one))\n                    (= a1 (h.add acc one))\n                    (tailcall ping n1 a1)))\n                (func xa_main () -> (val)\n                  (block entry ()\n                    (= n (h.const 50000))\n                    (= z (h.const 0))\n                    (tailcall ping n z))))";
  const auto acc_4 = xaire_st_check(
    "3.mutual_tco_50000",
    m3,
    "xa_main",
    nullptr,
    int64_t{2000000},
    false,
    al_sym("done"),
    "50000",
    acc_3
  );
  const auto m4 = "(air-module m4\n                (func xa_main () -> (val val)\n                  (block entry ()\n                    (= m (h.const -1152921504606846976))\n                    (= neg1 (h.const -1))\n                    (= big (h.div m neg1))\n                    (= fxw (h.fx.div m neg1))\n                    (ret big fxw))))";
  const auto acc_5 = xaire_st_check(
    "4.hdiv_vs_hfxdiv",
    m4,
    "xa_main",
    nullptr,
    int64_t{10000},
    false,
    al_sym("done"),
    "(values 1152921504606846976 -1152921504606846976)",
    acc_4
  );
  const auto m5 = "(air-module m5\n                (func xa_main () -> (val)\n                  (block entry ()\n                    (= a (h.const 10)) (= b (h.const 0))\n                    (= r (h.div a b)) (ret r))))";
  const auto acc_6 = xaire_st_check(
    "5.hdiv_div0_trap",
    m5,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "div0",
    acc_5
  );
  const auto m6 = "(air-module m6\n                (func xa_main () -> (val)\n                  (block entry ()\n                    (= a (h.const 1152921504606846975))\n                    (= one (h.const 1))\n                    (= w (h.fx.add a one))\n                    (= s65 (h.const 65))\n                    (= sh (h.fx.shl one s65))\n                    (= xr (h.fx.xor sh one))\n                    (= res (h.fx.add w xr))\n                    (ret res))))";
  const auto acc_7 = xaire_st_check(
    "6.hfx_wrap_shift64",
    m6,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "-1152921504606846973",
    acc_6
  );
  return acc_7;
}

/// Runs self-test cases `7.hvec_ops_neg_reuse` to `12.arena_evac_ok` (6 checks), prepending each result to `acc`.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_02(XaaeStList acc) {
  const auto m7 = "(air-module m7\n                (func xa_main () -> (val)\n                  (block entry ()\n                    (= c1 (h.const 10)) (= c2 (h.const 20)) (= c3 (h.const 30))\n                    (= v (h.vec.new c1 c2 c3))\n                    (= neg1 (h.const -1))\n                    (= last (h.vec.ref v neg1))\n                    (= i1 (h.const 1)) (= c99 (h.const 99))\n                    (= v2 (h.vec.set.reuse v i1 c99))\n                    (= mid (h.vec.ref v2 i1))\n                    (= ln (h.vec.len v2))\n                    (= s1 (h.add last mid))\n                    (= s2 (h.add s1 ln))\n                    (ret s2))))";
  const auto acc_2 = xaire_st_check(
    "7.hvec_ops_neg_reuse",
    m7,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "132",
    acc
  );
  const auto m7b = "(air-module m7b\n                 (func xa_main () -> (val)\n                   (block entry ()\n                     (= c1 (h.const 1))\n                     (= v (h.vec.new c1))\n                     (= i5 (h.const 5))\n                     (= r (h.vec.ref v i5))\n                     (ret r))))";
  const auto acc_3 = xaire_st_check(
    "8.hvec_bounds_trap",
    m7b,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "bounds",
    acc_2
  );
  const auto m9 = "(air-module m9\n                (func add-k ((k val) (x val)) -> (val)\n                  (block entry ((k val) (x val))\n                    (= s (h.add k x)) (ret s)))\n                (func xa_main () -> (val)\n                  (block entry ()\n                    (= k (h.const 7))\n                    (= clo (h.clo.new add-k k))\n                    (= arg (h.const 35))\n                    (= cv (call.clo clo arg))\n                    (= s1 (h.const (str \"ab\"))) (= s2 (h.const (str \"cd\")))\n                    (= sc (h.str.cat s1 s2))\n                    (= sl (h.str.len sc))\n                    (= i2 (h.const 2))\n                    (= ch (h.str.byte sc i2))\n                    (= mp0 (h.const (quote nil)))\n                    (= r1 (h.add cv sl))\n                    (= r2 (h.add r1 ch))\n                    (ret r2))))";
  const auto acc_4 = xaire_st_check(
    "9.hclo_and_hstr",
    m9,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "145",
    acc_3
  );
  const auto m9b = "(air-module m9b\n                 (func xa_main ((m val)) -> (val)\n                   (block entry ((m val))\n                     (= k1 (h.const (sym a))) (= v1 (h.const 11))\n                     (= k2 (h.const (sym b))) (= v2 (h.const 31))\n                     (= m1 (h.map.put m k1 v1))\n                     (= m2 (h.map.put.reuse m1 k2 v2))\n                     (= g1 (h.map.get m2 k1))\n                     (= g2 (h.map.get m2 k2))\n                     (= s (h.add g1 g2))\n                     (ret s))))";
  const auto acc_5 = xaire_st_check(
    "10.hmap_put_get",
    m9b,
    "xa_main",
    al_list(AlMap{}),
    int64_t{1000},
    false,
    al_sym("done"),
    "42",
    acc_4
  );
  const auto m11 = "(air-module m11\n                 (func thrower ((x val) (y val)) -> (val)\n                   (block entry ((x val) (y val))\n                     (h.arena.enter)\n                     (= p (h.cons x y))\n                     (h.catch-ret x y p)))\n                 (func mid ((a val) (b val)) -> (val val val)\n                   (block entry ((a val) (b val))\n                     (= r (call thrower a b))\n                     (ret r r r)))\n                 (func xa_main () -> (val val val)\n                   (block entry ()\n                     (= a (h.const 10)) (= b (h.const 20))\n                     (h.catch.enter (blk caught))\n                     (= (r1 r2 r3) (call mid a b))\n                     (h.catch.exit)\n                     (ret r1 r2 r3))\n                   (block caught ((v0 val) (v1 val) (vp val))\n                     (= hd (h.car vp))\n                     (= tl (h.cdr vp))\n                     (= s (h.add hd tl))\n                     (ret v0 v1 s))))";
  const auto acc_6 = xaire_st_check(
    "11.catch_ret_mv_unwind",
    m11,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 10 20 30)",
    acc_5
  );
  const auto m12 = "(air-module m12\n                 (func xa_main () -> (val)\n                   (block entry ()\n                     (h.arena.enter)\n                     (= a (h.const 11)) (= b (h.const 22))\n                     (= p (h.cons a b))\n                     (= p2 (h.arena.exit p))\n                     (= x (h.car p2))\n                     (= y (h.cdr p2))\n                     (= s (h.add x y))\n                     (ret s))))";
  const auto acc_7 = xaire_st_check(
    "12.arena_evac_ok",
    m12,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "33",
    acc_6
  );
  return acc_7;
}

/// Runs self-test cases `13.arena_uaf_trap` to `21.airl_f64_sentinel_fma` (9 checks), prepending each result to `acc`.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_03(XaaeStList acc) {
  const auto m12b = "(air-module m12b\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (h.arena.enter)\n                      (= a (h.const 11)) (= b (h.const 22))\n                      (= dead (h.cons a b))\n                      (= keep (h.const 7))\n                      (= _k (h.arena.exit keep))\n                      (= boom (h.car dead))\n                      (ret boom))))";
  const auto acc_2 = xaire_st_check(
    "13.arena_uaf_trap",
    m12b,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "arena-use-after-free",
    acc
  );
  const auto m14 = "(air-module m14\n                 (func xa_main () -> (val val)\n                   (block entry ()\n                     (= a (h.const 1)) (= b (h.const 2))\n                     (jump swapped b a))\n                   (block swapped ((x val) (y val))\n                     (ret x y))))";
  const auto acc_3 = xaire_st_check(
    "14.block_param_swap",
    m14,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 2 1)",
    acc_2
  );
  const auto m14b = "(air-module m14b\n                  (func xa_main () -> (val)\n                    (block entry () (jump loop))\n                    (block loop () (h.fuel) (jump loop))))";
  const auto acc_4 = xaire_st_check(
    "15.fuel_trap",
    m14b,
    "xa_main",
    nullptr,
    int64_t{200},
    false,
    al_sym("trap"),
    "fuel",
    acc_3
  );
  const auto m16 = "(air-module m16\n                 (func xa_main () -> (i64 i64 i64)\n                   (block entry ()\n                     (= (p ptr) (l.alloc (i 24) (i 2056)))\n                     (l.store i64 p (i 8) (i 111))\n                     (l.store i64 p (i 16) (i 222))\n                     (= (v val) (l.tag p (i 1)))\n                     (= (c0 i64) (l.load i64 v (i 7)))\n                     (= (c1 i64) (l.load i64 v (i 15)))\n                     (= (hdr i64) (l.load i64 v (i -1)))\n                     (ret c0 c1 hdr))))";
  const auto acc_5 = xaire_st_check(
    "16.airl_tag_folded_mem",
    m16,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 111 222 2056)",
    acc_4
  );
  const auto m17 = "(air-module m17\n                 (func xa_main () -> (i64 b1 i64 b1 i64 b1)\n                   (block entry ()\n                     (= ((s1 i64) (ov1 b1)) (l.add.ovf (i 9223372036854775807) (i 1)))\n                     (= ((p1 i64) (ov2 b1)) (l.mul.ovf (i 4294967296) (i 4294967296)))\n                     (= ((d1 i64) (bw b1)) (l.sub.c (i 1) (i 2)))\n                     (ret s1 ov1 p1 ov2 d1 bw))))";
  const auto acc_6 = xaire_st_check(
    "17.airl_ovf_carry",
    m17,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values -9223372036854775808 t 0 t -1 t)",
    acc_5
  );
  const auto m18 = "(air-module m18\n                 (func xa_main () -> (i64 i64 val val val val)\n                   (block entry ()\n                     (= (q i64) (l.sdiv (i -9223372036854775808) (i -1)))\n                     (= (r i64) (l.srem (i -9223372036854775808) (i -1)))\n                     (= lo (l.fix.word q) (facts fix))\n                     (= hi (l.fix.word (i 9223372036854775807)) (facts fix))\n                     (= neg (l.fix.word (i -7)) (facts fix))\n                     (= small (l.fix.word (i 15)) (facts fix))\n                     (ret q r lo hi neg small))))";
  const auto acc_7 = xaire_st_check(
    "18.airl_sdiv_min_neg1",
    m18,
    "xa_main",
    nullptr,
    int64_t{1000},
    true,
    al_sym("done"),
    "(values -9223372036854775808 0 -1152921504606846976 1152921504606846975 -1 1)",
    acc_6
  );
  const auto m18b = "(air-module m18b\n                  (func xa_main () -> (i64)\n                    (block entry ()\n                      (= (q i64) (l.sdiv (i 7) (i 0)))\n                      (ret q))))";
  const auto acc_8 = xaire_st_check(
    "19.airl_sdiv_div0",
    m18b,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "div0",
    acc_7
  );
  const auto m20 = "(air-module m20\n                 (func xa_main () -> (i64 i64 i64 i64)\n                   (block entry ()\n                     (= (z1 i64) (l.clz (i 0)))\n                     (= (z2 i64) (l.ctz (i 0)))\n                     (= (rr i64) (l.rotr32 (i 1) (i 1)))\n                     (= (pc i64) (l.popcnt (i 255)))\n                     (ret z1 z2 rr pc))))";
  const auto acc_9 = xaire_st_check(
    "20.airl_clz_ctz_rotr32",
    m20,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 64 64 2147483648 8)",
    acc_8
  );
  const auto m21 = "(air-module m21\n                 (func xa_main () -> (i64 i64 i64)\n                   (block entry ()\n                     (= (i1 i64) (l.cvt.i64.f64 (f nan)))\n                     (= (i2 i64) (l.cvt.i64.f64 (f 1e30)))\n                     (= (a f64) (l.fadd (f 1.0) (f #x3cb0000000000000)))\n                     (= (b f64) (l.fsub (f 1.0) (f #x3cb0000000000000)))\n                     (= (fm f64) (l.fma a b (f -1.0)))\n                     (= (fb i64) (l.bitcast i64 fm))\n                     (ret i1 i2 fb))))";
  const auto acc_10 = xaire_st_check(
    "21.airl_f64_sentinel_fma",
    m21,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values -9223372036854775808 -9223372036854775808 -5084563979301289984)",
    acc_9
  );
  return acc_10;
}

/// Runs self-test cases `22.airl_atomics` to `31.catch_ret_nonroot_mv_pad` (10 checks), prepending each result to `acc`.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_04(XaaeStList acc) {
  const auto m22 = "(air-module m22\n                 (func xa_main () -> (i64 b1 i64 i64)\n                   (block entry ()\n                     (= (p ptr) (l.alloc (i 16) (i 8)))\n                     (l.store i64 p (i 8) (i 10))\n                     (= ((old1 i64) (ok1 b1)) (l.cas i64 p (i 8) (i 10) (i 25)) (ord acqrel))\n                     (= (old2 i64) (l.xadd i64 p (i 8) (i 5)) (ord acqrel))\n                     (= (fin i64) (l.load.acq i64 p (i 8)) (ord acq))\n                     (ret old1 ok1 old2 fin))))";
  const auto acc_2 = xaire_st_check(
    "22.airl_atomics",
    m22,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 10 t 25 30)",
    acc
  );
  const auto m22b = "(air-module m22b\n                  (func xa_main () -> (i64)\n                    (block entry ()\n                      (= (p ptr) (l.alloc (i 16) (i 8)))\n                      (= (r i64) (l.xadd i64 p (i 3) (i 1)) (ord acqrel))\n                      (ret r))))";
  const auto acc_3 = xaire_st_check(
    "23.airl_atomic_misaligned",
    m22b,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "bounds",
    acc_2
  );
  const auto m24 = "(air-module m24\n                 (func xa_main () -> (i64)\n                   (block entry ()\n                     (= (va (v f64 4)) (v.broadcast (type (v f64 4)) (f 2.0)))\n                     (= (vb (v f64 4)) (v.broadcast (type (v f64 4)) (f 3.0)))\n                     (= (vc (v f64 4)) (v.broadcast (type (v f64 4)) (f 1.5)))\n                     (= (vd (v f64 4)) (v.fma va vb vc))\n                     (= (sum f64) (v.reduce add vd))\n                     (= (res i64) (l.cvt.i64.f64 sum))\n                     (ret res))))";
  const auto acc_4 = xaire_st_check(
    "24.airl_simd_vfma_reduce",
    m24,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "30",
    acc_3
  );
  const auto m25 = "(air-module m25\n                 (func xa_main ((xs val (kind pair)) (n val (fix (range 1 10) nonzero))) -> (val)\n                   (block entry ((xs val (kind pair)) (n val (fix (range 1 10) nonzero)))\n                     (= p (h.refine xs (tag 1)))\n                     (= hd (h.car p))\n                     (= s (h.add hd n))\n                     (ret s))))";
  const auto acc_5 = xaire_st_check(
    "25.check_facts_pass",
    m25,
    "xa_main",
    al_list(al_cons(int64_t{32}, nullptr), int64_t{10}),
    int64_t{1000},
    true,
    al_sym("done"),
    "42",
    acc_4
  );
  const auto m25b = "(air-module m25b\n                  (func xa_main ((xs val)) -> (val)\n                    (block entry ((xs val))\n                      (= p (h.refine xs (kind pair)))\n                      (ret p))))";
  const auto acc_6 = xaire_st_check(
    "26.check_facts_bad_kind",
    m25b,
    "xa_main",
    al_list(int64_t{99}),
    int64_t{1000},
    true,
    al_sym("fact-fail"),
    "",
    acc_5
  );
  const auto m25c = "(air-module m25c\n                  (func xa_main ((n val nonzero)) -> (val)\n                    (block entry ((n val nonzero)) (ret n))))";
  const auto acc_7 = xaire_st_check(
    "27.check_facts_bad_nonzero",
    m25c,
    "xa_main",
    al_list(int64_t{0}),
    int64_t{1000},
    true,
    al_sym("fact-fail"),
    "",
    acc_6
  );
  const auto m25d = "(air-module m25d\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (= x (h.const 15) (facts (range 0 10)))\n                      (ret x))))";
  const auto acc_8 = xaire_st_check(
    "28.check_facts_bad_range",
    m25d,
    "xa_main",
    nullptr,
    int64_t{1000},
    true,
    al_sym("fact-fail"),
    "",
    acc_7
  );
  const auto m26 = "(air-module m26\n                 (func xa_main () -> (val)\n                   (block entry ()\n                     (= c1 (h.const 1)) (= c2 (h.const 2)) (= c3 (h.const 3))\n                     (= v (h.vec.new c1 c2 c3))\n                     (= n (h.vec.len v) (facts (len-of v)))\n                     (ret n))))";
  const auto acc_9 = xaire_st_check(
    "29.check_facts_len_of",
    m26,
    "xa_main",
    nullptr,
    int64_t{1000},
    true,
    al_sym("done"),
    "3",
    acc_8
  );
  const auto m30 = "(air-module m30\n                 (func xa_main () -> (i64 val)\n                   (block entry ()\n                     (= k (h.const (sym beta)))\n                     (h.case k ((alpha (b_a)) (beta (b_b))) (default (b_def))))\n                   (block b_a () (= r0 (h.const 1)) (ret (i 0) r0))\n                   (block b_b ()\n                     (= f1 (h.f64.box (f 3.5)))\n                     (= (f2 f64) (h.f64.unbox f1))\n                     (= (f7 f64) (l.fmul f2 (f 2.0)))\n                     (= (i2 i64) (l.cvt.i64.f64 f7))\n                     (= st (h.struct.new raw-i64-struct i2 (i 35)))\n                     (= (v1 i64) (h.struct.get raw-i64-struct st (i 0)))\n                     (= (v2 i64) (h.struct.get raw-i64-struct st (i 1)))\n                     (= (sum i64) (l.add v1 v2))\n                     (= c1 (h.const 1)) (= c2 (h.const 2)) (= cnil (h.const nil))\n                     (= xs1 (h.cons c2 cnil))\n                     (= xs (h.cons c1 xs1))\n                     (= rev (h.rev.reuse xs))\n                     (= h2 (h.car rev))\n                     (= c40 (h.const 40))\n                     (= res (h.add c40 h2))\n                     (ret sum res))\n                   (block b_def () (= r9 (h.const 0)) (ret (i 0) r9))))";
  const auto acc_10 = xaire_st_check(
    "30.hcase_struct_f64_rev",
    m30,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 42 42)",
    acc_9
  );
  const auto m31 = "(air-module m31\n                 (func thrower ((x val)) -> (val)\n                   (block entry ((x val))\n                     (h.catch-ret x)))\n                 (func mid ((x val)) -> (val val val)\n                   (block entry ((x val))\n                     (h.catch.enter (blk caught))\n                     (= z (call thrower x))\n                     (h.catch.exit)\n                     (ret z z z))\n                   (block caught ((a val) (b val) (c val))\n                     (ret a b c)))\n                 (func xa_main () -> (val val val)\n                   (block entry ()\n                     (= v (h.const 42))\n                     (= (r1 r2 r3) (call mid v))\n                     (ret r1 r2 r3))))";
  const auto acc_11 = xaire_st_check(
    "31.catch_ret_nonroot_mv_pad",
    m31,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 42 nil nil)",
    acc_10
  );
  return acc_11;
}

/// Runs self-test cases `31b.catch_ret_extra_trunc` to `33c.vreduce_float_and_trap` (6 checks), prepending each result to `acc`.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_05(XaaeStList acc) {
  const auto m31b = "(air-module m31b\n                  (func thrower () -> (val)\n                    (block entry ()\n                      (= a (h.const 1)) (= b (h.const 2)) (= c (h.const 3))\n                      (h.catch-ret a b c)))\n                  (func xa_main () -> (val val)\n                    (block entry ()\n                      (= ex (h.const 99))\n                      (h.catch.enter (blk caught ex))\n                      (= _r (call thrower))\n                      (h.catch.exit)\n                      (ret ex ex))\n                    (block caught ((k val) (v0 val))\n                      (ret k v0))))";
  const auto acc_2 = xaire_st_check(
    "31b.catch_ret_extra_trunc",
    m31b,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 99 1)",
    acc
  );
  const auto m32 = "(air-module m32\n                 (func xa_main () -> (i64 i64 i64 i64)\n                   (block entry ()\n                     (= (a f64) (l.fadd (f 1.25) (f 0.0)))\n                     (= (b f64) (l.fadd (f #x3ff0000000000002) (f 0.0)))\n                     (= (f_neg f64) (l.fma a b (f #xb370000000000000)))\n                     (= (b_neg i64) (l.bitcast i64 f_neg))\n                     (= (sub32 i32) (l.bitcast i32 (f #x3800000000000000)))\n                     (= (sub64 i64) (l.zext i64 sub32))\n                     (= (c32 f64) (l.fsub (f #x3e70000000000000) (f #x3ca0000000000000)))\n                     (= (r32 f32) (l.fma (f #x3ff0000020000000) (f 1.0) c32))\n                     (= (rb32 i32) (l.bitcast i32 r32))\n                     (= (rb64 i64) (l.zext i64 rb32))\n                     (= (vf (v f32 2)) (v.broadcast (type (v f32 2)) (f #x3ff0000020000000)))\n                     (= (vone (v f32 2)) (v.broadcast (type (v f32 2)) (f 1.0)))\n                     (= (vc32 (v f32 2)) (v.broadcast (type (v f32 2)) c32))\n                     (= (vsum_v (v f32 2)) (v.fma vf vone vc32))\n                     (= (vsum f32) (v.reduce add vsum_v))\n                     (= (vsb i32) (l.bitcast i32 vsum))\n                     (= (vs64 i64) (l.zext i64 vsb))\n                     (ret b_neg sub64 rb64 vs64))))";
  const auto acc_3 = xaire_st_check(
    "32.fma_sticky_f32subnorm_directf32",
    m32,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 4608308318706860034 4194304 1065353217 1073741826)",
    acc_2
  );
  const auto m33 = "(air-module m33\n                 (func xa_main () -> (i64 i64 i64)\n                   (block entry ()\n                     (= (va (v f64 2)) (v.broadcast (type (v f64 2)) (f 2.5)))\n                     (= (vb (v f64 2)) (v.broadcast (type (v f64 2)) (f 2.5)))\n                     (= (vc (v f64 2)) (v.cmpeq va vb))\n                     (= (m64 i64) (v.movemask vc))\n                     (= (fa (v f32 4)) (v.broadcast (type (v f32 4)) (f 1.5)))\n                     (= (fb (v f32 4)) (v.broadcast (type (v f32 4)) (f 1.5)))\n                     (= (fc (v f32 4)) (v.cmpeq fa fb))\n                     (= (m32 i64) (v.movemask (type (v f32 4)) fc))\n                     (= (rmin f64) (v.reduce (sym min) (type (v f64 2)) va))\n                     (= (ri i64) (l.cvt.i64.f64 rmin))\n                     (ret m64 m32 ri))))";
  const auto acc_4 = xaire_st_check(
    "33.simd_float_cmpeq_movemask",
    m33,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 3 15 2)",
    acc_3
  );
  const auto m33b = "(air-module m33b\n                  (func xa_main () -> (i64 i64 i64)\n                    (block entry ()\n                      (= (p ptr) (l.alloc (i 24) (i 8)))\n                      (l.store i64 p (i 0) (i 9223372036854775807))\n                      (l.store i64 p (i 8) (i -1))\n                      (= (w (v i8 16)) (v.load (type (v i8 16)) p (i 0)))\n                      (= (v32 (v i8 16)) (v.broadcast (type (v i8 16)) (i 32)))\n                      (= (g (v i8 16)) (v.cmpgt v32 w))\n                      (= (mb i64) (v.movemask (type (v i8 16)) g))\n                      (= (fa (v f64 2)) (v.broadcast (type (v f64 2)) (f 3.5)))\n                      (= (fb (v f64 2)) (v.broadcast (type (v f64 2)) (f 1.5)))\n                      (= (fg (v f64 2)) (v.cmpgt fa fb))\n                      (= (mf i64) (v.movemask fg))\n                      (= (fg2 (v f64 2)) (v.cmpgt fb fa))\n                      (= (mf2 i64) (v.movemask fg2))\n                      (ret mb mf mf2))))";
  const auto acc_5 = xaire_st_check(
    "33b.simd_cmpgt",
    m33b,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 65407 3 0)",
    acc_4
  );
  const auto m33a = "(air-module m33a\n                  (func xa_main () -> (i64 i64 i64 i64)\n                    (block entry ()\n                      (= (p ptr) (l.alloc (i 24) (i 8)))\n                      (l.store i64 p (i 0) (i 34359738363))\n                      (l.store i64 p (i 8) (i 47244640265))\n                      (= (a (v i32 4)) (v.load (type (v i32 4)) p (i 0)))\n                      (= (b (v i32 4)) (v.broadcast (type (v i32 4)) (i 16)))\n                      (= (o (v i32 4)) (v.or a b))\n                      (= (o0 i32) (v.extract (type i32) o (i 0)))\n                      (= (o1 i32) (v.extract (type i32) o (i 1)))\n                      (= (w (v i64 2)) (v.widen (type (v i64 2)) o))\n                      (= (w0 i64) (v.extract (type i64) w (i 0)))\n                      (= (fv (v f32 4)) (v.broadcast (type (v f32 4)) (f 1.5)))\n                      (= (fw (v f64 2)) (v.widen (type (v f64 2)) fv))\n                      (= (fr f64) (v.reduce add fw))\n                      (= (fri i64) (l.cvt.i64.f64 fr))\n                      (v.zeroupper)\n                      (= (o0w i64) (l.sext i64 o0))\n                      (= (o1w i64) (l.sext i64 o1))\n                      (ret o0w o1w w0 fri))))";
  const auto acc_6 = xaire_st_check(
    "33a.simd_or_widen_extract",
    m33a,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values -5 23 -5 3)",
    acc_5
  );
  const auto m33b_2 = "(air-module m33b\n                  (func xa_main () -> (i64)\n                    (block entry ()\n                      (= (p ptr) (l.alloc (i 24) (i 8)))\n                      (l.store i64 p (i 0) (i 10))\n                      (l.store i64 p (i 8) (i 3))\n                      (= (v (v i64 2)) (v.load (type (v i64 2)) p (i 0)))\n                      (= (r i64) (v.reduce \"MIN\" v))\n                      (ret r))))";
  const auto acc_7 = xaire_st_check(
    "33b.vreduce_upper_min",
    m33b_2,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "3",
    acc_6
  );
  const auto m33c = "(air-module m33c\n                  (func xa_main () -> (f64)\n                    (block entry ()\n                      (= (vf (v f64 2)) (v.broadcast (type (v f64 2)) (f 2.5)))\n                      (= (r f64) (v.reduce (sym and) vf))\n                      (ret r))))";
  const auto acc_8 = xaire_st_check(
    "33c.vreduce_float_and_trap",
    m33c,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "type",
    acc_7
  );
  return acc_8;
}

/// Runs self-test cases `33d.vreduce_bogus_op_trap` to `36d.facts_backedge_len_of` (15 checks), prepending each result to `acc`.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_06(XaaeStList acc) {
  const auto m33d = "(air-module m33d\n                  (func xa_main () -> (i64)\n                    (block entry ()\n                      (= (v (v i64 2)) (v.broadcast (type (v i64 2)) (i 5)))\n                      (= (r i64) (v.reduce (sym bogus) v))\n                      (ret r))))";
  const auto acc_2 = xaire_st_check(
    "33d.vreduce_bogus_op_trap",
    m33d,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "type",
    acc
  );
  const auto m33e = "(air-module m33e\n                  (func xa_main () -> (i64)\n                    (block entry ()\n                      (= (v (v i64 2)) (v.broadcast (type (v i64 2)) (i 5)))\n                      (= (m i64) (v.movemask v (i 999)))\n                      (ret m))))";
  const auto acc_3 = xaire_st_check(
    "33e.vmovemask_extra_arg_trap",
    m33e,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "arity",
    acc_2
  );
  const auto m33f = "(air-module m33f\n                  (func xa_main () -> (i64)\n                    (block entry ()\n                      (= (v (v i64 2)) (v.broadcast (type (v i64 2)) (i 5)))\n                      (= (m i64) (v.movemask (type (v i32 4)) v))\n                      (ret m))))";
  const auto acc_4 = xaire_st_check(
    "33f.vmovemask_bad_mty_trap",
    m33f,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "type",
    acc_3
  );
  const auto m33g = "(air-module m33g\n                  (func xa_main () -> (i64)\n                    (block entry ()\n                      (= (v (v i64 2)) (v.broadcast (type (v i64 2)) (i 5)))\n                      (= (r i64) (v.reduce (sym min) (type (v i32 4)) v))\n                      (ret r))))";
  const auto acc_5 = xaire_st_check(
    "33g.vreduce_bad_mty_trap",
    m33g,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "type",
    acc_4
  );
  const auto m34a = "(air-module m34a (func xa_main () -> (val) (block entry () (h.fuel -1) (= r (h.const 0)) (ret r))))";
  const auto acc_6 = xaire_st_check(
    "34a.hfuel_neg_bounds",
    m34a,
    "xa_main",
    nullptr,
    int64_t{100},
    false,
    al_sym("trap"),
    "bounds",
    acc_5
  );
  const auto m34b = "(air-module m34b (func xa_main () -> (val) (block entry () (= (p ptr) (l.alloc.fill (i 8000) (i 8) (i 0))) (= r (h.const 1)) (ret r))))";
  const auto acc_7 = xaire_st_check(
    "34b.alloc_fill_fuel",
    m34b,
    "xa_main",
    nullptr,
    int64_t{50},
    false,
    al_sym("trap"),
    "fuel",
    acc_6
  );
  const auto m34c = "(air-module m34c (func xa_main () -> (val) (block entry () (= (p ptr) (l.alloc (i 16) (i 8))) (l.memset p (i 0) (i 1000)) (= r (h.const 1)) (ret r))))";
  const auto acc_8 = xaire_st_check(
    "34c.memset_fuel",
    m34c,
    "xa_main",
    nullptr,
    int64_t{50},
    false,
    al_sym("trap"),
    "fuel",
    acc_7
  );
  const auto m34d = "(air-module m34d (func xa_main () -> (val) (block entry () (= (p ptr) (l.alloc (i 16) (i 8))) (l.memcpy p p (i 1000)) (= r (h.const 1)) (ret r))))";
  const auto acc_9 = xaire_st_check(
    "34d.memcpy_fuel",
    m34d,
    "xa_main",
    nullptr,
    int64_t{50},
    false,
    al_sym("trap"),
    "fuel",
    acc_8
  );
  const auto m35a = "(air-module m35a\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (= c1 (h.const 1)) (= c2 (h.const 2)) (= cnil (h.const nil))\n                      (h.arena.enter)\n                      (= x (h.cons c1 cnil))\n                      (= c0 (h.const 0))\n                      (= _k (h.arena.exit c0))\n                      (= w1 (h.cons x c2))\n                      (= w2 (h.cons x c2))\n                      (= (eq? b1) (h.equal w1 w2))\n                      (ret eq?))))";
  const auto acc_10 = xaire_st_check(
    "35a.nested_dead_hequal",
    m35a,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "arena-use-after-free",
    acc_9
  );
  const auto m35b = "(air-module m35b\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (= c1 (h.const 1)) (= c2 (h.const 2)) (= cnil (h.const nil))\n                      (h.arena.enter)\n                      (= tl (h.cons c2 cnil))\n                      (= c0 (h.const 0))\n                      (= _k (h.arena.exit c0))\n                      (= lst (h.cons c1 tl))\n                      (= r (h.rev.reuse lst))\n                      (ret r))))";
  const auto acc_11 = xaire_st_check(
    "35b.nested_dead_rev_reuse",
    m35b,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "arena-use-after-free",
    acc_10
  );
  const auto m35c = "(air-module m35c\n                  (func f ((a val) (b val)) -> (val) (block entry ((a val) (b val)) (= s (h.add a b)) (ret s)))\n                  (func xa_main () -> (b1 b1)\n                    (block entry ()\n                      (= c1k (h.const 1))\n                      (= c1 (h.clo.new f c1k))\n                      (= c2 (h.clo.new f c1k))\n                      (= (same b1) (h.equal c1 c1))\n                      (= (diff b1) (h.equal c1 c2))\n                      (ret same diff))))";
  const auto acc_12 = xaire_st_check(
    "35c.closure_hequal_eq",
    m35c,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values t nil)",
    acc_11
  );
  const auto m36a = "(air-module m36a (func xa_main () -> (i64) (block entry () (= (x i64) (l.add (i 1) (i 2))) (= r (h.refine x (tag 1))) (ret r))))";
  const auto acc_13 = xaire_st_check(
    "36a.facts_raw_not_tag1",
    m36a,
    "xa_main",
    nullptr,
    int64_t{1000},
    true,
    al_sym("fact-fail"),
    "",
    acc_12
  );
  const auto m36b = "(air-module m36b (func xa_main () -> (val) (block entry () (= s (h.struct.new raw-i64-struct (i 1))) (= r (h.refine s (kind raw-f64-struct))) (ret r))))";
  const auto acc_14 = xaire_st_check(
    "36b.facts_struct_kind",
    m36b,
    "xa_main",
    nullptr,
    int64_t{1000},
    true,
    al_sym("fact-fail"),
    "",
    acc_13
  );
  const auto m36c = "(air-module m36c (func xa_main () -> (val) (block entry () (= (p ptr) (l.alloc (i 24) (i 0))) (= (v val) (l.tag p (i 1))) (= r (h.refine v (kind pair))) (ret r))))";
  const auto acc_15 = xaire_st_check(
    "36c.facts_uninit_href",
    m36c,
    "xa_main",
    nullptr,
    int64_t{1000},
    true,
    al_sym("fact-fail"),
    "",
    acc_14
  );
  const auto m36d = "(air-module m36d\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (= c1 (h.const 1)) (= c2 (h.const 2))\n                      (= v0 (h.vec.new c1 c2))\n                      (= n0 (h.const 2))\n                      (jump lp n0 v0))\n                    (block lp ((n val (len-of v)) (v val))\n                      (= k2 (h.const 2))\n                      (= (c b1) (h.fx.eq n k2))\n                      (br c step done))\n                    (block step ()\n                      (= c9 (h.const 9))\n                      (= v1 (h.vec.new c9))\n                      (= n1 (h.const 1))\n                      (jump lp n1 v1))\n                    (block done () (ret n))))";
  const auto acc_16 = xaire_st_check(
    "36d.facts_backedge_len_of",
    m36d,
    "xa_main",
    nullptr,
    int64_t{1000},
    true,
    al_sym("done"),
    "1",
    acc_15
  );
  return acc_16;
}

/// Runs self-test cases `36e.facts_reject_b1_range` to `40.hcase_nil_newops_rtbput_fmt` (10 checks), prepending each result to `acc`.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_07(XaaeStList acc) {
  const auto m36e = "(air-module m36e (func xa_main () -> (val) (block entry () (= c1 (h.const 1)) (= (b b1) (h.eq c1 c1)) (= r (h.refine b (range 0 10))) (ret r))))";
  const auto acc_2 = xaire_st_check(
    "36e.facts_reject_b1_range",
    m36e,
    "xa_main",
    nullptr,
    int64_t{1000},
    true,
    al_sym("fact-fail"),
    "",
    acc
  );
  const auto m36f = "(air-module m36f\n                  (func xa_main () -> (i64 b1)\n                    (block entry ()\n                      (= ((s i64) (ov b1)) (l.add.ovf (i 5) (i 6)) (facts (range 0 100)))\n                      (ret s ov))))";
  const auto acc_3 = xaire_st_check(
    "36f.facts_dst0_only_ovf",
    m36f,
    "xa_main",
    nullptr,
    int64_t{1000},
    true,
    al_sym("done"),
    "(values 11 nil)",
    acc_2
  );
  const auto acc_4 = xaire_st_check(
    "37a.parse_dangling_quote",
    "(air-module m '",
    "xa_main",
    nullptr,
    int64_t{100},
    false,
    al_sym("trap"),
    "parse",
    acc_3
  );
  const auto acc_5 = xaire_st_check(
    "37b.parse_bad_float",
    "(air-module m (func xa_main () -> (f64) (block entry () (ret (f \"not_a_float\")))))",
    "xa_main",
    nullptr,
    int64_t{100},
    false,
    al_sym("trap"),
    "parse",
    acc_4
  );
  const auto m37c = "(air-module m37c (func xa_main () -> (i32) (block entry () (= (r i32) (l.sdiv (i 7) (i 4294967296))) (ret r))))";
  const auto acc_6 = xaire_st_check(
    "37c.sdiv_i32_wrap_div0",
    m37c,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "div0",
    acc_5
  );
  const auto m38 = "(air-module m38\n                 (func xa_main () -> (i32 b1 val i64 val)\n                   (block entry ()\n                     (= (p ptr) (l.alloc (i 16) (i 8)))\n                     (l.store i32 p (i 8) (i 5))\n                     (= ((old i32) (ok b1)) (l.cas i32 p (i 8) (i 4294967301) (i 99)))\n                     (= (p1 ptr) (l.alloc (i 16) (i 8)))\n                     (= s_ok (h.const (str \"ok\")))\n                     (l.store val p1 (i 8) s_ok)\n                     (= (p2 ptr) (l.alloc (i 16) (i 8)))\n                     (l.memcpy p2 p1 (i 16))\n                     (= copied (l.load val p2 (i 8)))\n                     (= ct (h.const t))\n                     (= (tw i64) (l.bitcast i64 ct))\n                     (= tv (l.bitcast val (i 19)))\n                     (ret old ok copied tw tv))))";
  const auto acc_7 = xaire_st_check(
    "38.cas_memcpy_wval_t_tag3",
    m38,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 5 t \"ok\" 19 t)",
    acc_6
  );
  const auto m39a = "(air-module m39a\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (h.arena.enter)\n                      (= (p ptr) (l.alloc (i 24) (i 8)))\n                      (= c123 (h.const 123))\n                      (l.store val p (i 8) c123)\n                      (= (v val) (l.tag p (i 1)))\n                      (= v2 (h.arena.exit v))\n                      (= out (l.load val v2 (i 7)))\n                      (ret out))))";
  const auto acc_8 = xaire_st_check(
    "39a.arena_evac_href",
    m39a,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "123",
    acc_7
  );
  const auto m39b = "(air-module m39b\n                  (func xa_main () -> (i64)\n                    (block entry ()\n                      (h.arena.enter)\n                      (= (p ptr) (l.alloc (i 24) (i 8)))\n                      (l.store i64 p (i 8) (i 123))\n                      (= c0 (h.const 0))\n                      (= _k (h.arena.exit c0))\n                      (= (boom i64) (l.load i64 p (i 8)))\n                      (ret boom))))";
  const auto acc_9 = xaire_st_check(
    "39b.arena_interior_uaf",
    m39b,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "arena-use-after-free",
    acc_8
  );
  const auto m39c = "(air-module m39c\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (h.arena.enter)\n                      (= a (h.const 1152921504606846976))\n                      (= big (h.mul a a))\n                      (= c0 (h.const 0))\n                      (= _k (h.arena.exit c0))\n                      (= c1 (h.const 1))\n                      (= boom (h.add big c1))\n                      (ret boom))))";
  const auto acc_10 = xaire_st_check(
    "39c.arena_bigint_uaf",
    m39c,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "arena-use-after-free",
    acc_9
  );
  const auto m40 = "(air-module m40\n                 (data dstr string \"frozen\")\n                 (func xa_main ((m val)) -> (val b1 b1 b1 val b1 b1 val)\n                   (block entry ((m val))\n                     (= knil (h.const nil))\n                     (h.case knil ((nil bnil)) (default bdef)))\n                   (block bdef ()\n                     (= z0 (h.const 0))\n                     (= b0 (l.eq (i 0) (i 1)))\n                     (ret z0 b0 b0 b0 z0 b0 b0 z0))\n                   (block bnil ()\n                     (= big1 (h.const 1152921504606846976))\n                     (= big2 (h.const 1152921504606846976))\n                     (= (neq b1) (h.num.eq big1 big2))\n                     (= c3 (h.const 3)) (= c5 (h.const 5))\n                     (= (flt b1) (h.fx.lt c3 c5))\n                     (= c7 (h.const 7))\n                     (= (isf b1) (h.is fix c7))\n                     (= c55 (h.const 55))\n                     (= m1 (call.rt rt_b_put m (sym k) c55))\n                     (= mv (h.map.get m1 (sym k)))\n                     (= (p ptr) (l.alloc (i 16) (i 8)))\n                     (= (pi i64) (l.bitcast i64 p))\n                     (= (p_ok b1) (l.gt pi (i 0)))\n                     (= s1 (h.const (data dstr)))\n                     (= s2 (h.const (data dstr)))\n                     (= (deq b1) (h.eq s1 s2))\n                     (= stv (h.struct.new raw-i64-struct (i 7)))\n                     (ret mv neq flt isf m1 p_ok deq stv))))";
  const auto acc_11 = xaire_st_check(
    "40.hcase_nil_newops_rtbput_fmt",
    m40,
    "xa_main",
    al_list(AlMap{}),
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 55 t t t #{k:55} t t #<struct raw-i64-struct 7>)",
    acc_10
  );
  return acc_11;
}

/// Runs self-test cases `40b.tailcall_inside_catch_trap` to `43.m4a_priv_ops_and_tc` (5 checks), prepending each result to `acc`.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_08(XaaeStList acc) {
  const auto m40b = "(air-module m40b\n                  (func helper () -> (val) (block entry () (= r1 (h.const 1)) (ret r1)))\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (h.catch.enter (blk h))\n                      (tailcall helper))\n                    (block h () (= r2 (h.const 2)) (ret r2))))";
  const auto acc_2 = xaire_st_check(
    "40b.tailcall_inside_catch_trap",
    m40b,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "user",
    acc
  );
  const auto m41 = "(air-module m41\n                 (func vec ((x val)) -> (val) (block entry ((x val)) (= r (h.add x x)) (ret r)))\n                 (func xa_main () -> (val val b1 b1 b1 b1 val val i64 i64 val val b1 val)\n                   (block entry ()\n                     (= cnil (h.const nil))\n                     (= nc (h.car cnil))\n                     (= nd (h.cdr cnil))\n                     (= sa (h.const (sym a)))\n                     (= sb (h.const (sym b)))\n                     (= (wa i64) (l.val.bits sa))\n                     (= (wb i64) (l.val.bits sb))\n                     (= (sym-diff b1) (l.ne wa wb))\n                     (= (sym-same b1) (l.eq wa wa))\n                     (= (lnil b1) (h.is list cnil))\n                     (= c1 (h.const 1))\n                     (= p (h.cons c1 cnil))\n                     (= (lpair b1) (h.is list p))\n                     (= hd (l.load val p (i 7)))\n                     (= tl (l.load val p (i 15)))\n                     (= v (call.rt rt_b_vec c1 c1))\n                     (= (vh i64) (l.load i64 v (i -5)))\n                     (= (vh_k i64) (l.and vh (i 248)))\n                     (= fv (h.f64.box (f 1.5)))\n                     (= (fh i64) (l.load i64 fv (i -5)))\n                     (= (fh_k i64) (l.and fh (i 248)))\n                     (= fnp (call.rt rt_b_numberp fv))\n                     (= inp (call.rt rt_b_numberp c1))\n                     (= (fnum b1) (h.is number fv))\n                     (= bclo (h.clo.new __xa_b_vec))\n                     (= bv (call.clo bclo c1 c1))\n                     (ret nc nd sym-diff sym-same lnil lpair hd tl vh_k fh_k fnp inp fnum bv))))";
  const auto acc_3 = xaire_st_check(
    "41.m2_neon_eval_fixes",
    m41,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values nil nil t t t t 1 nil 104 216 nil t t #(1 1))",
    acc_2
  );
  const auto m41b = "(air-module m41b\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (= c42 (h.const 42))\n                      (= r (h.car c42))\n                      (ret r))))";
  const auto acc_4 = xaire_st_check(
    "41b.hcar_int_trap",
    m41b,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "type",
    acc_3
  );
  const auto m42 = "(air-module m42\n                 (func add_caps ((x val)) -> (val)\n                   (block entry ((x val))\n                     (= sc (l.clo.self))\n                     (= c0 (l.load val sc (i 36)))\n                     (= c1 (l.load val sc (i 44)))\n                     (= s0 (h.add c0 c1))\n                     (= s1 (h.add s0 x))\n                     (ret s1)))\n                 (func xa_main () -> (val)\n                   (block entry ()\n                     (= a (h.const 10))\n                     (= b (h.const 20))\n                     (= x (h.const 12))\n                     (= clo (h.clo.new add_caps a b))\n                     (= r (call.clo clo x))\n                     (ret r))))";
  const auto acc_5 = xaire_st_check(
    "42.l_clo_self",
    m42,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "42",
    acc_4
  );
  const auto m43 = "(air-module m43\n                 (attrs privileged)\n                 (data d_bytes bytes \"abc\")\n                 (data d_raw raw (1 2 3))\n                 (func xa_main () -> (val val val i64 b1 b1 b1 b1 b1 i64)\n                   (block entry ()\n                     (= (hp0 i64) (l.hp.get))\n                     (= (hl0 i64) (l.hl.get))\n                     (= (fp0 i64) (l.fp.get))\n                     (= (fp_ok b1) (l.ne fp0 (i 0)))\n                     (= (sa1 i64) (l.sym.addr (sym rt_symtab)))\n                     (= (sa2 i64) (l.sym.addr (sym rt_symtab)))\n                     (= (sa3 i64) (l.sym.addr (sym rt_other)))\n                     (= (sa_eq b1) (l.eq sa1 sa2))\n                     (= (sa_ne b1) (l.ne sa1 sa3))\n                     (= (p0 ptr) (l.i64.to.ptr hp0))\n                     (= (p1 ptr) (l.ptr.add p0 (i 8)))\n                     (= (p2 ptr) (l.ptr.add p0 (i 16)))\n                     (= (i1 i64) (l.ptr.to.i64 p1))\n                     (= (delta i64) (l.sub i1 hp0))\n                     (l.store i64 p0 (i 0) (i 6152))\n                     (= c10 (h.const 10))\n                     (= c20 (h.const 20))\n                     (l.store val p1 (i 0) c10)\n                     (l.store val p2 (i 0) c20)\n                     (= (nhp i64) (l.add hp0 (i 24)))\n                     (l.hp.set nhp)\n                     (= (hp1 i64) (l.hp.get))\n                     (= (hp_ok b1) (l.eq hp1 nhp))\n                     (= (nhl i64) (l.add hl0 (i 4096)))\n                     (l.hl.set nhl)\n                     (= (hl1 i64) (l.hl.get))\n                     (= (hl_ok b1) (l.eq hl1 nhl))\n                     (= (tagw i64) (l.add hp0 (i 1)))\n                     (= (pv val) (l.val.from.i64 tagw))\n                     (= (v7 val) (l.val.from.i64 (i 56)))\n                     (= (vnil val) (l.val.from.i64 (i 7)))\n                     (l.tc.store i64 (sym gc-minor-cnt) (i 42))\n                     (= (mc i64) (l.tc.load i64 (sym gc-minor-cnt)))\n                     (ret pv v7 vnil delta fp_ok hp_ok sa_eq sa_ne hl_ok mc))))";
  const auto acc_6 = xaire_st_check(
    "43.m4a_priv_ops_and_tc",
    m43,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values (10 . 20) 7 nil 8 t t t t t 42)",
    acc_5
  );
  return acc_6;
}

/// Runs self-test cases `44.tc_oob_trap` to `49a.rt_string_ref_and_helpers` (9 checks), prepending each result to `acc`.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_09(XaaeStList acc) {
  const auto m44 = "(air-module m44\n                 (func xa_main () -> (val)\n                   (block entry ()\n                     (= (v val) (l.tc.load extra-args (i -1)))\n                     (ret v))))";
  const auto acc_2 = xaire_st_check(
    "44.tc_oob_trap",
    m44,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "bounds",
    acc
  );
  const auto m45 = "(air-module m45\n                 (data db bytes (65 66 67))\n                 (func xa_main () -> (val)\n                   (block entry ()\n                     (= b (h.const (data db)))\n                     (ret b))))";
  const auto acc_3 = xaire_st_check(
    "45.data_bytes_list",
    m45,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "\"ABC\"",
    acc_2
  );
  const auto m46 = "(air-module m46\n                 (data dr raw (10 20 30 40))\n                 (func xa_main () -> (i64)\n                   (block entry ()\n                     (= (b0 i8) (l.load i8 (data dr) (i 0)))\n                     (= (b2 i8) (l.load i8 (data dr) (i 2)))\n                     (= (w0 i64) (l.zext i64 b0))\n                     (= (w2 i64) (l.zext i64 b2))\n                     (= (s i64) (l.add w0 w2))\n                     (ret s))))";
  const auto acc_4 = xaire_st_check(
    "46.data_raw_bytes",
    m46,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "40",
    acc_3
  );
  const auto m47 = "(air-module m47\n                 (attrs privileged)\n                 (func xa_main () -> (i64 i64 i64 i64 b1)\n                   (attrs (effects read write sync) (caps))\n                   (block entry ()\n                     (= (buf ptr) (l.alloca (i 24)))\n                     (= (z0 i64) (l.load i64 buf (i 0)))\n                     (= (z1 i64) (l.load i64 buf (i 16)))\n                     (l.store i64 buf (i 0) (i 12345))\n                     (l.store i64 buf (i 8) (i 67890))\n                     (= (v0 i64) (l.load i64 buf (i 0)))\n                     (= (v1 i64) (l.load i64 buf (i 8)))\n                     (= (addr i64) (l.ptr.to.i64 buf))\n                     (= (rem i64) (l.urem addr (i 16)))\n                     (= (aligned b1) (l.eq rem (i 0)))\n                     (l.icache.flush addr (i 32))\n                     (ret z0 z1 v0 v1 aligned))))";
  const auto acc_5 = xaire_st_check(
    "47.m4b_alloca_icache",
    m47,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 0 0 12345 67890 t)",
    acc_4
  );
  const auto m48 = "(air-module m48\n                 (data s1 string \"abcdefghij\")\n                 (func xa_main () -> (i64 i64 b1)\n                   (block entry ()\n                     (= x (h.const (data s1)))\n                     (= (w0 i64) (l.load i64 x (i 14)))\n                     (= (w1 i64) (l.load i64 x (i 22)))\n                     (= (m1 i64) (l.and w1 (i 65535)))\n                     (= (e b1) (l.eq m1 (i 27241)))\n                     (ret w0 w1 e))))";
  const auto acc_6 = xaire_st_check(
    "48.str_word_load",
    m48,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 7523094288207667809 27241 t)",
    acc_5
  );
  const auto m48a = "(air-module m48a\n                  (func xa_main () -> (val val val)\n                    (block entry ()\n                      (= s1 (h.const (str \"hi\\n\")))\n                      (= s2 (h.const (str \"\")))\n                      (= s3 (h.const (str \"!\")))\n                      (= r1 (call.rt (sym rt_b_write_stdout) s1))\n                      (= r2 (call.rt (sym rt_b_write_stdout) s2))\n                      (= wclo (h.clo.new __xa_b_write-stdout))\n                      (= r3 (call.clo wclo s3))\n                      (ret r1 r2 r3))))";
  const auto acc_7 = xaire_st_check_io(
    "48a.rt_write_stdout_ok",
    m48a,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values t t t)",
    "hi\n!",
    acc_6
  );
  const auto m48b = "(air-module m48b\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (= s (h.const (str \"tail\")))\n                      (tailcall.rt (sym rt_b_write_stdout) s))))";
  const auto acc_8 = xaire_st_check_io(
    "48b.rt_write_stdout_tail",
    m48b,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "t",
    "tail",
    acc_7
  );
  const auto m48c = "(air-module m48c\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (= x (h.const 123))\n                      (= r (call.rt (sym rt_b_write_stdout) x))\n                      (ret r))))";
  const auto acc_9 = xaire_st_check(
    "48c.rt_write_stdout_type_trap",
    m48c,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "type",
    acc_8
  );
  const auto m49a = "(air-module m49a\n                  (func xa_main () -> (val val val val val val val val val val val)\n                    (block entry ()\n                      (= s (h.const (str \"AbC\")))\n                      (= i0 (h.const 0)) (= ineg1 (h.const -1)) (= i1 (h.const 1)) (= i2 (h.const 2))\n                      (= c0 (call.rt (sym rt_b_string_ref) s i0))\n                      (= cm1 (call.rt (sym rt_b_string_ref) s ineg1))\n                      (= cc (call.rt (sym rt_b_char_code) c0))\n                      (= sub1 (call.rt (sym rt_b_substring) s i1 ineg1))\n                      (= low (call.rt (sym rt_b_string_downcase) s))\n                      (= numstr (h.const (str \"-42\")))\n                      (= nval (call.rt (sym rt_b_string_to_number) numstr))\n                      (= sym1 (call.rt (sym rt_b_string_to_symbol) low))\n                      (= sym2 (call.rt (sym rt_b_sym) (str \"Hi\")))\n                      (= iv (call.rt (sym rt_b_int) numstr))\n                      (= fv (call.rt (sym rt_b_f64) (str \"1.5\")))\n                      (= cn (h.const nil)) (= p2 (h.cons i2 cn)) (= p1 (h.cons i1 p2))\n                      (= rev (call.rt (sym rt_b_reverse) p1))\n                      (= nth0 (call.rt (sym rt_b_nth) i0 rev))\n                      (ret c0 cm1 cc sub1 low nval sym1 sym2 iv fv nth0))))";
  const auto acc_10 = xaire_st_check(
    "49a.rt_string_ref_and_helpers",
    m49a,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values \"A\" \"C\" 65 \"b\" \"abc\" -42 abc hi -42 1.5 2)",
    acc_9
  );
  return acc_10;
}

/// Runs self-test cases `49b.rt_string_ref_oob_hi` to `51b.rt_xa_try_nonfn_trap` (8 checks), prepending each result to `acc`.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_10(XaaeStList acc) {
  const auto m49b = "(air-module m49b\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (= s (h.const (str \"abc\")))\n                      (= i3 (h.const 3))\n                      (= r (call.rt (sym rt_b_string_ref) s i3))\n                      (ret r))))";
  const auto acc_2 = xaire_st_check(
    "49b.rt_string_ref_oob_hi",
    m49b,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "bounds",
    acc
  );
  const auto m49c = "(air-module m49c\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (= s (h.const (str \"abc\")))\n                      (= im4 (h.const -4))\n                      (= r (call.rt (sym rt_b_string_ref) s im4))\n                      (ret r))))";
  const auto acc_3 = xaire_st_check(
    "49c.rt_string_ref_oob_lo",
    m49c,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "bounds",
    acc_2
  );
  const auto m49d = "(air-module m49d\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (= x (h.const 99))\n                      (= i0 (h.const 0))\n                      (= r (call.rt (sym rt_b_string_ref) x i0))\n                      (ret r))))";
  const auto acc_4 = xaire_st_check(
    "49d.rt_string_ref_non_str",
    m49d,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "type",
    acc_3
  );
  const auto m49e = "(air-module m49e\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (= s (h.const (str \"abc\")))\n                      (= big (h.const 18446744073709551616))\n                      (= r (call.rt (sym rt_b_string_ref) s big))\n                      (ret r))))";
  const auto acc_5 = xaire_st_check(
    "49e.rt_string_ref_bigint_idx",
    m49e,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "type",
    acc_4
  );
  const auto m50a = "(air-module m50a\n                  (func xa_main () -> (val val val val val val val)\n                    (block entry ()\n                      (= m0 (call.rt (sym rt_b_make_map)))\n                      (= ka (h.const (str \"a\"))) (= v1 (h.const 1))\n                      (= kb (h.const (str \"b\"))) (= vnil (h.const nil))\n                      (= kc (h.const (sym c))) (= v0 (h.const 0))\n                      (= kz (h.const (str \"z\")))\n                      (= m1 (h.map.put m0 ka v1))\n                      (= m2 (h.map.put m1 kb vnil))\n                      (= m3 (h.map.put m2 kc v0))\n                      (= h1 (call.rt (sym rt_b_map_has) m3 ka))\n                      (= h2 (call.rt (sym rt_b_map_has) m3 kb))\n                      (= h3 (call.rt (sym rt_b_map_has) m3 kz))\n                      (= h4 (call.rt (sym rt_b_map_has_raw) m3 kb))\n                      (= h5 (call.rt (sym rt_b_map_has_sym_raw) m3 kc))\n                      (= hclo (h.clo.new __xa_b_map-has))\n                      (= h6 (call.clo hclo m3 kb))\n                      (= h7 (call.clo hclo m3 kz))\n                      (ret h1 h2 h3 h4 h5 h6 h7))))";
  const auto acc_6 = xaire_st_check(
    "50a.rt_map_has_present_nil_absent",
    m50a,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values t t nil t t t nil)",
    acc_5
  );
  const auto m50b = "(air-module m50b\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (= x (h.const 42))\n                      (= k (h.const (str \"a\")))\n                      (= r (call.rt (sym rt_b_map_has) x k))\n                      (ret r))))";
  const auto acc_7 = xaire_st_check(
    "50b.rt_map_has_type_trap",
    m50b,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "type",
    acc_6
  );
  const auto m51a = "(air-module m51a\n                  (func th_ok () -> (val) (block entry () (= a (h.const 1)) (= b (h.const 2)) (= s (h.add a b)) (ret s)))\n                  (func th_div0 () -> (val) (block entry () (= a (h.const 1)) (= z (h.const 0)) (= q (h.div a z)) (ret q)))\n                  (func th_err () -> (val) (block entry () (= m (h.const (str \"boom\"))) (trap (sym user) m)))\n                  (func th_oob () -> (val) (block entry () (= s (h.const (str \"a\"))) (= i5 (h.const 5)) (= r (call.rt (sym rt_b_string_ref) s i5)) (ret r)))\n                  (func th_arity ((x val)) -> (val) (block entry ((x val)) (ret x)))\n                  (func th_tail () -> (val) (block entry () (= c77 (h.const 77)) (ret c77)))\n                  (func xa_main () -> (val val val val val val)\n                    (block entry ()\n                      (= c1 (h.clo.new th_ok))\n                      (= r1 (call.rt (sym rt_b_xa_try) c1))\n                      (= c2 (h.clo.new th_div0))\n                      (= r2 (call.rt (sym rt_b_xa_try) c2))\n                      (= i0 (h.const 0)) (= t2 (h.vec.ref r2 i0))\n                      (= c3 (h.clo.new th_err))\n                      (= r3 (call.rt (sym rt_b_xa_try) c3))\n                      (= c4 (h.clo.new th_oob))\n                      (= r4 (call.rt (sym rt_b_xa_try) c4))\n                      (= t4 (h.vec.ref r4 i0))\n                      (= c5 (h.clo.new th_arity))\n                      (= r5 (call.rt (sym rt_b_xa_try) c5))\n                      (= t5 (h.vec.ref r5 i0))\n                      (= c6 (h.clo.new th_tail))\n                      (= tclo (h.clo.new __xa_b_xa-try))\n                      (= r6 (call.clo tclo c6))\n                      (ret r1 t2 r3 t4 t5 r6))))";
  const auto acc_8 = xaire_st_check(
    "51a.rt_xa_try_ok_and_traps",
    m51a,
    "xa_main",
    nullptr,
    int64_t{2000},
    false,
    al_sym("done"),
    "(values #(ok 3) err #(err \"boom\") err err #(ok 77))",
    acc_7
  );
  const auto m51b = "(air-module m51b\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (= x (h.const 42))\n                      (= r (call.rt (sym rt_b_xa_try) x))\n                      (ret r))))";
  const auto acc_9 = xaire_st_check(
    "51b.rt_xa_try_nonfn_trap",
    m51b,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "type",
    acc_8
  );
  return acc_9;
}

/// Runs self-test cases `51c.rt_xa_try_nested_barrier_arena_rg` to `52b.empty_sym_name_nul` (4 checks), prepending each result to `acc`.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_11(XaaeStList acc) {
  const auto m51c = "(air-module m51c\n                  (func th_inner_err () -> (val) (block entry () (= m (h.const (str \"inner\"))) (trap (sym user) m)))\n                  (func th_nested1 () -> (val) (block entry () (= ci (h.clo.new th_inner_err)) (tailcall.rt (sym rt_b_xa_try) ci)))\n                  (func th_ok1 () -> (val) (block entry () (= c1 (h.const 1)) (ret c1)))\n                  (func th_after () -> (val)\n                    (block entry ()\n                      (= c1 (h.clo.new th_ok1))\n                      (= _r (call.rt (sym rt_b_xa_try) c1))\n                      (= m (h.const (str \"after-inner\")))\n                      (trap (sym user) m)))\n                  (func th_nonfn () -> (val) (block entry () (= x (h.const 42)) (= r (call.rt (sym rt_b_xa_try) x)) (ret r)))\n                  (func th_ret_escape () -> (val) (block entry () (= c99 (h.const 99)) (h.catch-ret c99)))\n                  (func th_inner_catch () -> (val)\n                    (block entry ()\n                      (h.catch.enter (blk h))\n                      (= c99 (h.const 99))\n                      (h.catch-ret c99))\n                    (block h ((v val)) (ret v)))\n                  (func th_arena_err () -> (val)\n                    (block entry ()\n                      (h.arena.enter)\n                      (= s (h.const (str \"side\")))\n                      (= _w (call.rt (sym rt_b_write_stdout) s))\n                      (= m (h.const (str \"arena-boom\")))\n                      (trap (sym user) m)))\n                  (func th_bad_rg_helper () -> (val) (block entry () (= s (h.const (str \"not-fix\"))) (ret s)))\n                  (func th_bad_rg () -> (val) (block entry () (tailcall th_bad_rg_helper (attr ret-guard fix))))\n                  (func xa_main () -> (val val val val val val val)\n                    (block entry ()\n                      (= i0 (h.const 0))\n                      (= cn1 (h.clo.new th_nested1))\n                      (= r1 (call.rt (sym rt_b_xa_try) cn1))\n                      (= ca (h.clo.new th_after))\n                      (= r2 (call.rt (sym rt_b_xa_try) ca))\n                      (= cnf (h.clo.new th_nonfn))\n                      (= r3 (call.rt (sym rt_b_xa_try) cnf))\n                      (= t3 (h.vec.ref r3 i0))\n                      (h.catch.enter (blk ch))\n                      (= cre (h.clo.new th_ret_escape))\n                      (= r4 (call.rt (sym rt_b_xa_try) cre))\n                      (h.catch.exit)\n                      (jump cj r4))\n                    (block ch ((cv val)) (jump cj cv))\n                    (block cj ((cr val))\n                      (= i0b (h.const 0))\n                      (= t4 (h.vec.ref cr i0b))\n                      (= cic (h.clo.new th_inner_catch))\n                      (= r5 (call.rt (sym rt_b_xa_try) cic))\n                      (h.arena.enter)\n                      (= c10 (h.const 10)) (= c20 (h.const 20))\n                      (= outer_p (h.cons c10 c20))\n                      (= cae (h.clo.new th_arena_err))\n                      (= r6 (call.rt (sym rt_b_xa_try) cae))\n                      (= oh (h.car outer_p))\n                      (= _ev (h.arena.exit oh))\n                      (= crg (h.clo.new th_bad_rg))\n                      (= r7 (call.rt (sym rt_b_xa_try) crg))\n                      (= t7 (h.vec.ref r7 i0b))\n                      (ret r1 r2 t3 t4 r5 r6 t7))))";
  const auto acc_2 = xaire_st_check_io(
    "51c.rt_xa_try_nested_barrier_arena_rg",
    m51c,
    "xa_main",
    nullptr,
    int64_t{5000},
    false,
    al_sym("done"),
    "(values #(ok #(err \"inner\")) #(err \"after-inner\") err err #(ok 99) #(err \"arena-boom\") err)",
    "side",
    acc
  );
  const auto m51d = "(air-module m51d\n                  (func spin () -> (val) (block entry () (jump lp)) (block lp () (h.fuel) (jump lp)))\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (= cs (h.clo.new spin))\n                      (= r (call.rt (sym rt_b_xa_try) cs))\n                      (ret r))))";
  const auto acc_3 = xaire_st_check(
    "51d.rt_xa_try_fuel_propagates",
    m51d,
    "xa_main",
    nullptr,
    int64_t{200},
    false,
    al_sym("trap"),
    "fuel",
    acc_2
  );
  const auto m52 = "(air-module m52\n                 (func xa_main () -> (i64 i64 i64 i64 i64)\n                   (block entry ()\n                     (= s (h.const (sym FooBar)))\n                     (= nm (l.load val s (i 5)))\n                     (= (ln i64) (l.load i64 nm (i 6)))\n                     (= (b0 i8) (l.load i8 nm (i 14)))\n                     (= (b0z i64) (l.zext i64 b0))\n                     (= (i5 i64) (l.sub ln (i 1)))\n                     (= (bl i8) (l.loadx i8 nm i5 (i 1) (i 14)))\n                     (= (blz i64) (l.zext i64 bl))\n                     (= tv (h.const t))\n                     (= tnm (l.load val tv (i 5)))\n                     (= (tln i64) (l.load i64 tnm (i 6)))\n                     (= (tb i8) (l.load i8 tnm (i 14)))\n                     (= (tbz i64) (l.zext i64 tb))\n                     (ret ln b0z blz tln tbz))))";
  const auto acc_4 = xaire_st_check(
    "52.sym_name_load",
    m52,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 6 102 114 1 116)",
    acc_3
  );
  const auto m52b = "(air-module m52b\n                  (func xa_main () -> (i64 i64 i64 i64)\n                    (block entry ()\n                      (= e (h.const (sym ||)))\n                      (= enm (l.load val e (i 5)))\n                      (= (eln i64) (l.load i64 enm (i 6)))\n                      (= (eb0 i8) (l.load i8 enm (i 14)))\n                      (= (eb0z i64) (l.zext i64 eb0))\n                      (= s (h.const (sym ab)))\n                      (= snm (l.load val s (i 5)))\n                      (= (snul i8) (l.load i8 snm (i 16)))\n                      (= (snulz i64) (l.zext i64 snul))\n                      (= (i2 i64) (l.add eln (i 2)))\n                      (= (sxnul i8) (l.loadx i8 snm i2 (i 1) (i 14)))\n                      (= (sxnulz i64) (l.zext i64 sxnul))\n                      (ret eln eb0z snulz sxnulz))))";
  const auto acc_5 = xaire_st_check(
    "52b.empty_sym_name_nul",
    m52b,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 0 0 0 0)",
    acc_4
  );
  return acc_5;
}

/// Runs self-test cases `52c.str_load_past_nul_traps` to `52e.fmin_fmax_ieee_select` (3 checks), prepending each result to
/// `acc`.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_12(XaaeStList acc) {
  const auto m52c = "(air-module m52c\n                  (func xa_main () -> (i64)\n                    (block entry ()\n                      (= e (h.const (sym ||)))\n                      (= enm (l.load val e (i 5)))\n                      (= (oob i8) (l.load i8 enm (i 15)))\n                      (= (oobz i64) (l.zext i64 oob))\n                      (ret oobz))))";
  const auto acc_2 = xaire_st_check(
    "52c.str_load_past_nul_traps",
    m52c,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "type",
    acc
  );
  const auto m52d = "(air-module m52d\n                  (func xa_main () -> (val)\n                    (block entry ()\n                      (= (v1 val) (h.const (i 1)))\n                      (= (v2 val) (h.const (i 2)))\n                      (= (vn val) (h.const nil))\n                      (= (p1 ptr) (l.alloc (i 24) (i 6152)))\n                      (l.store val p1 (i 8) v2)\n                      (l.store val p1 (i 16) vn)\n                      (= (c1 val) (l.tag p1 (i 1)))\n                      (= (p2 ptr) (l.alloc (i 24) (i 6152)))\n                      (l.store val p2 (i 8) v1)\n                      (l.store val p2 (i 16) c1)\n                      (= (c2 val) (l.tag p2 (i 1)))\n                      (= (rev val) (call.rt (sym rt_fbip_reverse) c2))\n                      (ret rev))))";
  const auto acc_3 = xaire_st_check(
    "52d.fbip_reverse_href_pair",
    m52d,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(2 1)",
    acc_2
  );
  const auto m52e = "(air-module m52e\n                  (func xa_main () -> (i64 i64 i64 i64 i64 i64 i64 i64)\n                    (block entry ()\n                      (= (z1 f64) (l.fmin (f #x8000000000000000) (f 0.0)))\n                      (= (z2 f64) (l.fmin (f 0.0) (f #x8000000000000000)))\n                      (= (z3 f64) (l.fmax (f #x8000000000000000) (f 0.0)))\n                      (= (z4 f64) (l.fmax (f 0.0) (f #x8000000000000000)))\n                      (= (n1 f64) (l.fmin (f #x7ff8000000000001) (f #x7ff8000000000002)))\n                      (= (n2 f64) (l.fmax (f #x7ff8000000000001) (f 1.0)))\n                      (= (n3 f64) (l.fmin (f 1.0) (f #x7ff8000000000002)))\n                      (= (o1 f64) (l.fmax (f -1.0) (f 2.0)))\n                      (= (b1 i64) (l.bitcast i64 z1))\n                      (= (b2 i64) (l.bitcast i64 z2))\n                      (= (b3 i64) (l.bitcast i64 z3))\n                      (= (b4 i64) (l.bitcast i64 z4))\n                      (= (b5 i64) (l.bitcast i64 n1))\n                      (= (b6 i64) (l.bitcast i64 n2))\n                      (= (b7 i64) (l.bitcast i64 n3))\n                      (= (b8 i64) (l.bitcast i64 o1))\n                      (ret b1 b2 b3 b4 b5 b6 b7 b8))))";
  const auto acc_4 = xaire_st_check(
    "52e.fmin_fmax_ieee_select",
    m52e,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 0 -9223372036854775808 0 -9223372036854775808 9221120237041090562 4607182418800017408 9221120237041090562 4611686018427387904)",
    acc_3
  );
  return acc_4;
}

/// Runs self-test cases `53a.rt_map_len_href` to `56.rt_str_nested_clo_and_raw_structs` (8 checks), prepending each result to `acc`.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_13(XaaeStList acc) {
  const auto m53 = "(air-module m53\n                  (func heap_count () -> (val)\n                    (block entry ()\n                      (= (p ptr) (l.alloc (i 24) (i 6313)))\n                      (l.store i64 p (i 8) (i 3))\n                      (= (m val) (l.tag p (i 5)))\n                      (= (n val) (call.rt (sym rt_b_map_len) m))\n                      (ret n)))\n                  (func dead_count () -> (val)\n                    (block entry ()\n                      (h.arena.enter)\n                      (= (p ptr) (l.alloc (i 24) (i 6312)))\n                      (l.store i64 p (i 8) (i 2))\n                      (= (m val) (l.tag p (i 5)))\n                      (= (out val) (h.arena.exit nil))\n                      (= (n val) (call.rt (sym rt_b_map_len) m))\n                      (ret n))))";
  const auto m54 = "(air-module m54\n                  (func check_ok () -> (b1 b1 b1 val)\n                    (block entry ()\n                      (= vnil (h.const nil))\n                      (= v0 (h.const 0))\n                      (= vt (h.const t))\n                      (= (b_nil b1) (h.is (kind |nil|) vnil))\n                      (= (b_zero b1) (h.is (kind |nil|) v0))\n                      (= (b_true b1) (h.is (kind |nil|) vt))\n                      (= checked (h.check (kind |nil|) vnil))\n                      (ret b_nil b_zero b_true checked)))\n                  (func check_trap () -> (val)\n                    (block entry ()\n                      (= v42 (h.const 42))\n                      (= bad (h.check (kind |nil|) v42))\n                      (ret bad))))";
  const auto m55 = "(air-module m55\n                  (func f64_href_flagged () -> (val)\n                    (block entry ()\n                      (= (p ptr) (l.alloc (i 16) (i 4313)))\n                      (l.store f64 p (i 8) (f 3.5))\n                      (= (v val) (l.tag p (i 5)))\n                      (= (s val) (call.rt (sym rt_b_f64_to_str) v))\n                      (ret s)))\n                  (func f64_href_dead () -> (val)\n                    (block entry ()\n                      (h.arena.enter)\n                      (= (p ptr) (l.alloc (i 16) (i 4312)))\n                      (l.store f64 p (i 8) (f 3.5))\n                      (= (v val) (l.tag p (i 5)))\n                      (= (out val) (h.arena.exit nil))\n                      (= (s val) (call.rt (sym rt_b_f64_to_str) v))\n                      (ret s)))\n                  (func bigint_hrefs () -> (val val val)\n                    (block entry ()\n                      (= (p1 ptr) (l.alloc (i 32) (i 8240)))\n                      (l.store i64 p1 (i 8) (i 1))\n                      (l.store i64 p1 (i 16) (i 1))\n                      (l.store i32 p1 (i 24) (i 42))\n                      (= (v1 val) (l.tag p1 (i 6)))\n                      (= (s1 val) (call.rt (sym rt_b_f64_to_str) v1))\n                      (= (p2 ptr) (l.alloc (i 32) (i 8241)))\n                      (l.store i64 p2 (i 8) (i -1))\n                      (l.store i64 p2 (i 16) (i 2))\n                      (l.store i32 p2 (i 24) (i 4294967295))\n                      (l.store i32 p2 (i 28) (i 1))\n                      (= (v2 val) (l.tag p2 (i 6)))\n                      (= (s2 val) (call.rt (sym rt_b_f64_to_str) v2))\n                      (= (p3 ptr) (l.alloc (i 32) (i 8241)))\n                      (l.store i64 p3 (i 8) (i 1))\n                      (l.store i64 p3 (i 16) (i 1))\n                      (l.store i32 p3 (i 24) (i 7))\n                      (= (v3 val) (l.tag p3 (i 6)))\n                      (= (s3 val) (call.rt (sym rt_b_f64_to_str) v3))\n                      (ret s1 s2 s3))))";
  const auto m56 = "(air-module m56\n                  (func id ((x val)) -> (val) (block entry ((x val)) (ret x)))\n                  (func xa_main () -> (val val val val)\n                    (block entry ()\n                      (= f (h.clo.new id))\n                      (= c1 (h.const 1))\n                      (= vnil (h.const nil))\n                      (= tail (h.cons c1 vnil))\n                      (= lst (h.cons f tail))\n                      (= s1 (call.rt (sym rt_b_str) lst))\n                      (= v (h.vec.new f))\n                      (= s2 (call.rt (sym rt_b_format_sexp) v))\n                      (= (pf ptr) (l.alloc (i 32) (i 8313)))\n                      (= tf (h.const (sym __struct_v2)))\n                      (l.store val pf (i 8) tf)\n                      (l.store f64 pf (i 16) (f 1.5))\n                      (l.store f64 pf (i 24) (f 2.5))\n                      (= (vf val) (l.tag pf (i 5)))\n                      (= s3 (call.rt (sym rt_b_str) vf))\n                      (= (pi ptr) (l.alloc (i 32) (i 8344)))\n                      (= ti (h.const (sym __struct_p2)))\n                      (l.store val pi (i 8) ti)\n                      (l.store i64 pi (i 16) (i 7))\n                      (l.store i64 pi (i 24) (i -9))\n                      (= (vi val) (l.tag pi (i 5)))\n                      (= s4 (call.rt (sym rt_b_format_sexp) vi))\n                      (ret s1 s2 s3 s4))))";
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xaire_st_check(
    "53a.rt_map_len_href",
    m53,
    "heap_count",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "3",
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xaire_st_check(
    "53b.rt_map_len_dead_href",
    m53,
    "dead_count",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "arena-use-after-free",
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xaire_st_check(
    "54a.kind_nil_is_check",
    m54,
    "check_ok",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values t nil nil nil)",
    _x_th_3
  );
  [[maybe_unused]] const auto _x_th_5 = xaire_st_check(
    "54b.kind_nil_check_trap",
    m54,
    "check_trap",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "type",
    _x_th_4
  );
  [[maybe_unused]] const auto _x_th_6 = xaire_st_check(
    "55a.rt_f64_to_str_flagged_href",
    m55,
    "f64_href_flagged",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "\"3.5\"",
    _x_th_5
  );
  [[maybe_unused]] const auto _x_th_7 = xaire_st_check(
    "55b.rt_f64_to_str_dead_href",
    m55,
    "f64_href_dead",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "arena-use-after-free",
    _x_th_6
  );
  [[maybe_unused]] const auto _x_th_8 = xaire_st_check(
    "55c.rt_f64_to_str_bigint_href",
    m55,
    "bigint_hrefs",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values \"42.0\" \"-8589934591.0\" \"7.0\")",
    _x_th_7
  );
  return xaire_st_check(
    "56.rt_str_nested_clo_and_raw_structs",
    m56,
    "xa_main",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values \"(#<fn> 1)\" \"#(#<fn>)\" \"#(__struct_v2 1.5 2.5)\" \"#(__struct_p2 7 -9)\")",
    _x_th_8
  );
}

/// Runs self-test cases `57a.deep_reify_clo_200_500` to `57d.deep_reify_dead_arena_200` (4 checks), prepending each result to `acc`.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_14(XaaeStList acc) {
  const auto m57 = "(air-module m57\n                  (func id1 ((x val)) -> (val) (block entry ((x val)) (ret x)))\n                  (func id2 ((x val)) -> (val) (block entry ((x val)) (ret x)))\n                  (func wrap_h ((n i64) (x val)) -> (val)\n                    (block entry ((n i64) (x val)) (jump loop n x))\n                    (block loop ((k i64) (cur val))\n                      (= (z b1) (l.le k (i 0)))\n                      (br z (done cur) (step k cur)))\n                    (block step ((k i64) (cur val))\n                      (= vnil (h.const nil))\n                      (= nx (h.cons cur vnil))\n                      (= (k1 i64) (l.sub k (i 1)))\n                      (jump loop k1 nx))\n                    (block done ((res val)) (ret res)))\n                  (func wrap_l ((n i64) (x val)) -> (val)\n                    (block entry ((n i64) (x val)) (jump loop n x))\n                    (block loop ((k i64) (cur val))\n                      (= (z b1) (l.le k (i 0)))\n                      (br z (done cur) (step k cur)))\n                    (block step ((k i64) (cur val))\n                      (= (p ptr) (l.alloc (i 24) (i 6152)))\n                      (= vnil (h.const nil))\n                      (l.store val p (i 8) cur)\n                      (l.store val p (i 16) vnil)\n                      (= (nx val) (l.tag p (i 1)))\n                      (= (k1 i64) (l.sub k (i 1)))\n                      (jump loop k1 nx))\n                    (block done ((res val)) (ret res)))\n                  (func deep_clo () -> (val val val val val)\n                    (block entry ()\n                      (= f1 (h.clo.new id1))\n                      (= f2 (h.clo.new id2))\n                      (= a200 (call wrap_h (i 200) f1))\n                      (= b200 (call wrap_l (i 200) f2))\n                      (= sa (call.rt (sym rt_b_str) a200))\n                      (= sb (call.rt (sym rt_b_str) b200))\n                      (= eq200 (call.rt (sym rt_b_equal) sa sb))\n                      (= a500 (call wrap_l (i 500) f1))\n                      (= b500 (call wrap_h (i 500) f2))\n                      (= sc (call.rt (sym rt_b_str) a500))\n                      (= sd (call.rt (sym rt_b_str) b500))\n                      (= eq500 (call.rt (sym rt_b_equal) sc sd))\n                      (= len500 (call.rt (sym rt_b_len) sc))\n                      (= c500 (h.const 500))\n                      (= c505 (h.const 505))\n                      (= c1004 (h.const 1004))\n                      (= c1005 (h.const 1005))\n                      (= mid (call.rt (sym rt_b_substring) sc c500 c505))\n                      (= endc (call.rt (sym rt_b_substring) sc c1004 c1005))\n                      (ret eq200 eq500 len500 mid endc)))\n                  (func deep_data_dotted () -> (val val val val)\n                    (block entry ()\n                      (= c7 (h.const 7))\n                      (= d500 (call wrap_l (i 500) c7))\n                      (= sdata (call.rt (sym rt_b_str) d500))\n                      (= dlen (call.rt (sym rt_b_len) sdata))\n                      (= c500 (h.const 500))\n                      (= c501 (h.const 501))\n                      (= dmid (call.rt (sym rt_b_substring) sdata c500 c501))\n                      (= f1 (h.clo.new id1))\n                      (= c9 (h.const 9))\n                      (= (pd ptr) (l.alloc (i 24) (i 6152)))\n                      (l.store val pd (i 8) f1)\n                      (l.store val pd (i 16) c9)\n                      (= (dp val) (l.tag pd (i 1)))\n                      (= dd500 (call wrap_l (i 500) dp))\n                      (= sdot (call.rt (sym rt_b_format_sexp) dd500))\n                      (= dotlen (call.rt (sym rt_b_len) sdot))\n                      (= c511 (h.const 511))\n                      (= dotmid (call.rt (sym rt_b_substring) sdot c500 c511))\n                      (ret dlen dmid dotlen dotmid)))\n                  (func deep_top_ret () -> (val)\n                    (block entry ()\n                      (= c7 (h.const 7))\n                      (= r (call wrap_l (i 200) c7))\n                      (ret r)))\n                  (func deep_dead_uaf () -> (val)\n                    (block entry ()\n                      (h.arena.enter)\n                      (= (p ptr) (l.alloc (i 16) (i 4312)))\n                      (l.store f64 p (i 8) (f 1.25))\n                      (= (v val) (l.tag p (i 5)))\n                      (= (out val) (h.arena.exit nil))\n                      (= w (call wrap_l (i 200) v))\n                      (= s (call.rt (sym rt_b_str) w))\n                      (ret s))))";
  const auto exp200 = xaire_repeat_wrap(int64_t{200}, "7");
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xaire_st_check(
    "57a.deep_reify_clo_200_500",
    m57,
    "deep_clo",
    nullptr,
    int64_t{100000},
    false,
    al_sym("done"),
    "(values t t 1005 \"#<fn>\" \")\")",
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xaire_st_check(
    "57b.deep_reify_data_and_dotted_500",
    m57,
    "deep_data_dotted",
    nullptr,
    int64_t{100000},
    false,
    al_sym("done"),
    "(values 1001 \"7\" 1011 \"(#<fn> . 9)\")",
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xaire_st_check(
    "57c.deep_reify_top_ret_200",
    m57,
    "deep_top_ret",
    nullptr,
    int64_t{100000},
    false,
    al_sym("done"),
    exp200,
    _x_th_3
  );
  return xaire_st_check(
    "57d.deep_reify_dead_arena_200",
    m57,
    "deep_dead_uaf",
    nullptr,
    int64_t{100000},
    false,
    al_sym("trap"),
    "arena-use-after-free",
    _x_th_4
  );
}

/// Runs self-test cases `58a.map_168_2000_str_and_len` to `59.seq_packed_slice_byte_compose` (4 checks), prepending each result to `acc`.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_15(XaaeStList acc) {
  const auto m58 = "(air-module m58\n                  (func big_maps () -> (val val val val)\n                    (block entry ()\n                      (= (p1 ptr) (l.alloc (i 24) (i 6313)))\n                      (l.store i64 p1 (i 8) (i 2000))\n                      (= (m1 val) (l.tag p1 (i 5)))\n                      (= (p2 ptr) (l.alloc (i 24) (i 6312)))\n                      (l.store i64 p2 (i 8) (i 1000000))\n                      (= (m2 val) (l.tag p2 (i 5)))\n                      (= n1 (call.rt (sym rt_b_map_len) m1))\n                      (= n2 (call.rt (sym rt_b_len) m1))\n                      (= s1 (call.rt (sym rt_b_str) m1))\n                      (= s2 (call.rt (sym rt_b_format_sexp) m2))\n                      (ret n1 n2 s1 s2)))\n                  (func big_map_nested () -> (val val val val)\n                    (block entry ()\n                      (= (p1 ptr) (l.alloc (i 24) (i 6313)))\n                      (l.store i64 p1 (i 8) (i 2000))\n                      (= (m1 val) (l.tag p1 (i 5)))\n                      (= vnil (h.const nil))\n                      (= c1 (h.const 1))\n                      (= lst (h.cons m1 vnil))\n                      (= dot (h.cons c1 m1))\n                      (= v (h.vec.new m1))\n                      (= s_lst (call.rt (sym rt_b_str) lst))\n                      (= s_dot (call.rt (sym rt_b_format_sexp) dot))\n                      (= s_vec (call.rt (sym rt_b_str) v))\n                      (= s_prg (call.rt (sym rt_b_format_program) lst))\n                      (ret s_lst s_dot s_vec s_prg)))\n                  (func big_map_dead () -> (val)\n                    (block entry ()\n                      (h.arena.enter)\n                      (= (p1 ptr) (l.alloc (i 24) (i 6312)))\n                      (l.store i64 p1 (i 8) (i 2000))\n                      (= (m1 val) (l.tag p1 (i 5)))\n                      (= (out val) (h.arena.exit nil))\n                      (= s (call.rt (sym rt_b_str) m1))\n                      (ret s))))";
  const auto m59 = "(air-module m59\n                  (func xa_main () -> (val val val val val val val val)\n                    (block entry ()\n                      (= vnil (h.const nil))\n                      (= c10 (h.const 10))\n                      (= c20 (h.const 20))\n                      (= cm1 (h.const -1))\n                      (= c0 (h.const 0))\n                      (= c1 (h.const 1))\n                      (= c4 (h.const 4))\n                      (= c305 (h.const 305419896))\n                      (= t1 (h.cons c20 vnil))\n                      (= xs (h.cons c10 t1))\n                      (= iv (call.rt (sym rt_b_i64_vec_from_list) xs))\n                      (= iv_len (call.rt (sym rt_b_len) iv))\n                      (= iv_last (call.rt (sym rt_b_at) iv cm1))\n                      (= s0 (h.const (str \"xabc\")))\n                      (= sl (call.rt (sym rt_b_slice) s0 c1 c4))\n                      (= sl_len (call.rt (sym rt_b_len) sl))\n                      (= sl_last (call.rt (sym rt_b_at) sl cm1))\n                      (= el_last (call.rt (sym rt_b_elt) s0 cm1))\n                      (= b4 (call.rt (sym rt_b_bytes_u32) c305))\n                      (= u32v (call.rt (sym rt_b_bytes_u32_at) b4 c0))\n                      (= w1 (h.const (str \"ab\")))\n                      (= w2 (h.const (str \"cd\")))\n                      (= sep (h.const (str \"-\")))\n                      (= wt (h.cons w2 vnil))\n                      (= ws (h.cons w1 wt))\n                      (= bc (call.rt (sym rt_b_bytes_concat) ws))\n                      (= sj (call.rt (sym rt_b_string_join) ws sep))\n                      (ret iv_len iv_last sl_len sl_last el_last u32v bc sj))))";
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xaire_st_check(
    "58a.map_168_2000_str_and_len",
    m58,
    "big_maps",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values 2000 2000 \"#<map:2000>\" \"#<map:1000000>\")",
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xaire_st_check(
    "58b.map_168_2000_nested_and_dotted",
    m58,
    "big_map_nested",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values \"(#<map:2000>)\" \"(1 . #<map:2000>)\" \"#(#<map:2000>)\" \"#<map:2000>\\n\")",
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xaire_st_check(
    "58c.map_168_2000_dead_uaf",
    m58,
    "big_map_dead",
    nullptr,
    int64_t{1000},
    false,
    al_sym("trap"),
    "arena-use-after-free",
    _x_th_3
  );
  return xaire_st_check(
    "59.seq_packed_slice_byte_compose",
    m59,
    "xa_main",
    nullptr,
    int64_t{2000},
    false,
    al_sym("done"),
    "(values 2 20 3 99 \"c\" 305419896 \"abcd\" \"ab-cd\")",
    _x_th_4
  );
}

/// Runs self-test cases `60a.future_force_futurep` to `61c.href_len_of_fact_check` (5 checks), prepending each result to `acc`.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_16(XaaeStList acc) {
  const auto m60 = "(air-module m60\n                  (func thunk_add () -> (val)\n                    (block entry ()\n                      (= sclo (l.clo.self))\n                      (= c0 (l.load val sclo (i 36)))\n                      (= c1 (h.const 10))\n                      (= r (h.fx.add c0 c1))\n                      (ret r)))\n                  (func xa_main () -> (val val val val)\n                    (block entry ()\n                      (h.arena.enter)\n                      (= x (h.const 32))\n                      (= clo (h.clo.new thunk_add x))\n                      (= f0 (call.rt (sym rt_b_future) clo))\n                      (= f (h.arena.exit f0))\n                      (= fc (h.check (kind future) f))\n                      (= p1 (call.rt (sym rt_b_futurep) fc))\n                      (= p2 (call.rt (sym rt_b_futurep) x))\n                      (= v (call.rt (sym rt_b_force) fc))\n                      (= fs (call.rt (sym rt_b_str) fc))\n                      (ret p1 p2 v fs)))\n                  (func bad_force () -> (val)\n                    (block entry ()\n                      (= x (h.const 7))\n                      (= v (call.rt (sym rt_b_force) x))\n                      (ret v))))";
  const auto m61 = "(air-module m61\n                  (func raw_nan_eq () -> (val val val)\n                    (block entry ()\n                      (= (p ptr) (l.alloc (i 24) (i 6264)))\n                      (= tg (h.const (sym __struct_fp)))\n                      (l.store val p (i 8) tg)\n                      (= (nan f64) (l.fdiv (f 0.0) (f 0.0)))\n                      (l.store f64 p (i 16) nan)\n                      (= (fp val) (l.tag p (i 5)))\n                      (= (eq1 b1) (h.equal fp fp))\n                      (= eq2 (call.rt (sym rt_b_equal) fp fp))\n                      (= (p2 ptr) (l.alloc (i 24) (i 6264)))\n                      (l.store val p2 (i 8) tg)\n                      (l.store f64 p2 (i 16) (f 1.0))\n                      (= (fp2 val) (l.tag p2 (i 5)))\n                      (= eq3 (call.rt (sym rt_b_equal) fp2 fp2))\n                      (= vt (h.const t))\n                      (= vf (h.const nil))\n                      (= b1v (l.select eq1 vt vf))\n                      (ret b1v eq2 eq3)))\n                  (func raw_vec_set () -> (val val val val val val)\n                    (block entry ()\n                      (= (pi ptr) (l.alloc (i 32) (i 8344)))\n                      (= tgi (h.const (sym __struct_pt)))\n                      (l.store val pi (i 8) tgi)\n                      (l.store i64 pi (i 16) (i 10))\n                      (l.store i64 pi (i 24) (i 20))\n                      (= (pt val) (l.tag pi (i 5)))\n                      (= c0 (h.const 0))\n                      (= c1 (h.const 1))\n                      (= c2 (h.const 2))\n                      (= c99 (h.const 99))\n                      (= c88 (h.const 88))\n                      (= sbad (h.const (str \"hi\")))\n                      (= oth (h.const (sym other)))\n                      (= pt1 (h.vec.set pt c1 c99))\n                      (= pt2 (call.rt (sym rt_b_put) pt c2 c88))\n                      (= pt3 (call.rt (sym rt_b_vec_set) pt c1 sbad))\n                      (= pt4 (call.rt (sym rt_b_vec_set) pt c0 oth))\n                      (= (pf ptr) (l.alloc (i 32) (i 8312)))\n                      (= tgf (h.const (sym __struct_fp)))\n                      (l.store val pf (i 8) tgf)\n                      (l.store f64 pf (i 16) (f 1.5))\n                      (l.store f64 pf (i 24) (f 2.5))\n                      (= (fp val) (l.tag pf (i 5)))\n                      (= f9 (h.f64.box (f 9.5)))\n                      (= fp1 (call.rt (sym rt_b_vec_set) fp c1 f9))\n                      (= fp2 (call.rt (sym rt_b_put) fp c2 c99))\n                      (ret pt1 pt2 pt3 pt4 fp1 fp2)))\n                  (func href_len_fact () -> (val val)\n                    (block entry ()\n                      (= (pi ptr) (l.alloc (i 32) (i 8344)))\n                      (= tgi (h.const (sym __struct_pt)))\n                      (l.store val pi (i 8) tgi)\n                      (l.store i64 pi (i 16) (i 1))\n                      (l.store i64 pi (i 24) (i 2))\n                      (= (pt val) (l.tag pi (i 5)))\n                      (= n (h.const 3) (facts (len-of pt)))\n                      (= (pv ptr) (l.alloc (i 32) (i 8296)))\n                      (l.store i64 pv (i 8) (i 2))\n                      (l.store val pv (i 16) tgi)\n                      (l.store val pv (i 24) n)\n                      (= (v val) (l.tag pv (i 5)))\n                      (= nv (h.const 2) (facts (len-of v)))\n                      (ret n nv))))";
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xaire_st_check(
    "60a.future_force_futurep",
    m60,
    "xa_main",
    nullptr,
    int64_t{2000},
    false,
    al_sym("done"),
    "(values t nil 42 \"#<future>\")",
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xaire_st_check(
    "60b.force_non_future_trap",
    m60,
    "bad_force",
    nullptr,
    int64_t{2000},
    false,
    al_sym("trap"),
    "type",
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xaire_st_check(
    "61a.raw_f64_struct_same_addr_nan_eq",
    m61,
    "raw_nan_eq",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values nil nil t)",
    _x_th_3
  );
  [[maybe_unused]] const auto _x_th_5 = xaire_st_check(
    "61b.raw_struct_vec_set_and_put",
    m61,
    "raw_vec_set",
    nullptr,
    int64_t{1000},
    false,
    al_sym("done"),
    "(values #(__struct_pt 99 20) #(__struct_pt 10 88) #(__struct_pt \"hi\" 20) #(other 10 20) #(__struct_fp 9.5 2.5) #(__struct_fp 1.5 99))",
    _x_th_4
  );
  return xaire_st_check(
    "61c.href_len_of_fact_check",
    m61,
    "href_len_fact",
    nullptr,
    int64_t{1000},
    true,
    al_sym("done"),
    "(values 3 2)",
    _x_th_5
  );
}

/// Runs self-test cases `62a.arena_depth_64_ok` to `62f.first_class_map_error_clo_msgs` (6 checks), prepending each result to `acc`.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_17(XaaeStList acc) {
  const auto m62 = "(air-module m62\n                  (func nest ((n val)) -> (val)\n                    (block entry ((n val))\n                      (= z (h.const 0))\n                      (= (c b1) (h.le n z))\n                      (br c base deeper))\n                    (block base () (ret n))\n                    (block deeper ()\n                      (h.arena.enter)\n                      (= one (h.const 1))\n                      (= m (h.sub n one))\n                      (= r (call nest m))\n                      (= r2 (h.arena.exit r))\n                      (ret r2)))\n                  (func depth_ok () -> (val)\n                    (block entry () (= n (h.const 64)) (= r (call nest n)) (ret r)))\n                  (func depth_bad () -> (val)\n                    (block entry () (= n (h.const 65)) (= r (call nest n)) (ret r)))\n                  (func thunk10 () -> (val)\n                    (block entry () (= n (h.const 10)) (= r (call nest n)) (ret r)))\n                  (func thunk65 () -> (val)\n                    (block entry () (= n (h.const 65)) (= r (call nest n)) (ret r)))\n                  (func fut_nest ((n val) (th val)) -> (val)\n                    (block entry ((n val) (th val))\n                      (= z (h.const 0))\n                      (= (c b1) (h.le n z))\n                      (br c base deeper))\n                    (block base ()\n                      (= f (call.rt (sym rt_b_future) th))\n                      (= v (call.rt (sym rt_b_force) f))\n                      (ret v))\n                    (block deeper ()\n                      (h.arena.enter)\n                      (= one (h.const 1))\n                      (= m (h.sub n one))\n                      (= r (call fut_nest m th))\n                      (= r2 (h.arena.exit r))\n                      (ret r2)))\n                  (func fut_ok () -> (val)\n                    (block entry ()\n                      (= n (h.const 60))\n                      (= th (h.clo.new thunk10))\n                      (= r (call fut_nest n th))\n                      (ret r)))\n                  (func fut_bad () -> (val)\n                    (block entry ()\n                      (= n (h.const 2))\n                      (= th (h.clo.new thunk65))\n                      (= r (call fut_nest n th))\n                      (ret r)))\n                  (func map_clo () -> (val val val val)\n                    (block entry ()\n                      (= mc (h.clo.new map))\n                      (= ka (h.const (sym a))) (= kb (h.const (sym b)))\n                      (= v1 (h.const 1)) (= v2 (h.const 2)) (= v3 (h.const 3))\n                      (= m (call.clo mc ka v1 kb v2 ka v3))\n                      (= n (call.rt (sym rt_b_map_len) m))\n                      (= ga (h.map.get m ka))\n                      (= gb (h.map.get m kb))\n                      (= e (call.clo mc))\n                      (= ne (call.rt (sym rt_b_map_len) e))\n                      (ret n ga gb ne)))\n                  (func map_odd_thunk () -> (val)\n                    (block entry () (= mc (h.clo.new map)) (= ka (h.const (sym a))) (= r (call.clo mc ka)) (ret r)))\n                  (func err_thunk () -> (val)\n                    (block entry ()\n                      (= ec (h.clo.new error))\n                      (= s (h.const (str \"bad\")))\n                      (= v2 (h.const 2))\n                      (= y (h.const (sym y)))\n                      (= r (call.clo ec s v2 y))\n                      (ret r)))\n                  (func err0_thunk () -> (val)\n                    (block entry () (= ec (h.clo.new error)) (= r (call.clo ec)) (ret r)))\n                  (func clo_errs () -> (val val val)\n                    (block entry ()\n                      (= t1 (h.clo.new map_odd_thunk))\n                      (= r1 (call.rt (sym rt_b_xa_try) t1))\n                      (= t2 (h.clo.new err_thunk))\n                      (= r2 (call.rt (sym rt_b_xa_try) t2))\n                      (= t3 (h.clo.new err0_thunk))\n                      (= r3 (call.rt (sym rt_b_xa_try) t3))\n                      (ret r1 r2 r3))))";
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xaire_st_check(
    "62a.arena_depth_64_ok",
    m62,
    "depth_ok",
    nullptr,
    int64_t{100000},
    false,
    al_sym("done"),
    "0",
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xaire_st_check(
    "62b.arena_depth_65_trap",
    m62,
    "depth_bad",
    nullptr,
    int64_t{100000},
    false,
    al_sym("trap"),
    "user",
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xaire_st_check(
    "62c.forced_future_fresh_arena_budget",
    m62,
    "fut_ok",
    nullptr,
    int64_t{100000},
    false,
    al_sym("done"),
    "0",
    _x_th_3
  );
  [[maybe_unused]] const auto _x_th_5 = xaire_st_check(
    "62d.forced_future_own_65_trap",
    m62,
    "fut_bad",
    nullptr,
    int64_t{100000},
    false,
    al_sym("trap"),
    "user",
    _x_th_4
  );
  [[maybe_unused]] const auto _x_th_6 = xaire_st_check(
    "62e.first_class_map_clo",
    m62,
    "map_clo",
    nullptr,
    int64_t{10000},
    false,
    al_sym("done"),
    "(values 2 3 2 0)",
    _x_th_5
  );
  return xaire_st_check(
    "62f.first_class_map_error_clo_msgs",
    m62,
    "clo_errs",
    nullptr,
    int64_t{10000},
    false,
    al_sym("done"),
    "(values #(err \"map expects even number of key/value arguments\\n\") #(err \"bad 2 y\") #(err \"error\"))",
    _x_th_6
  );
}

/// Runs self-test cases `63a` to `63d` for recent builtin closures, byte scan bounds parity, the float appends'
/// native type name of a closure value and the IEEE-754 bit casts (a BigInt pattern, a closure and both errors).
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_18(XaaeStList acc) {
  const auto m63 = "(air-module m63\n                (func oob_clo_4 () -> (val)\n                  (block entry () (= nc (h.clo.new bytes-find-non-ascii)) (= s (h.const (str \"abc\"))) (= k (h.const 4)) (= r (call.clo nc s k)) (ret r)))\n                (func oob_clo_neg () -> (val)\n                  (block entry () (= nc (h.clo.new bytes-find-non-ascii)) (= s (h.const (str \"abc\"))) (= k (h.const -1)) (= r (call.clo nc s k)) (ret r)))\n                (func oob_clo_emp () -> (val)\n                  (block entry () (= nc (h.clo.new bytes-find-non-ascii)) (= s (h.const (str \"\"))) (= k (h.const 1)) (= r (call.clo nc s k)) (ret r)))\n                (func oob_clo_max () -> (val)\n                  (block entry () (= nc (h.clo.new bytes-find-non-ascii)) (= s (h.const (str \"abc\"))) (= k (h.const 1152921504606846975)) (= r (call.clo nc s k)) (ret r)))\n                (func oob_rt_9 () -> (val)\n                  (block entry () (= s (h.const (str \"abc\"))) (= k (h.const 9)) (= r (call.rt (sym rt_b_bytes_find_non_ascii) s k)) (ret r)))\n                (func pushf_clo () -> (val)\n                  (block entry () (= n8 (h.const 8)) (= sb (call.rt (sym rt_b_strbuf_new) n8)) (= fc (h.clo.new oob_clo_4))\n                    (= r (call.rt (sym rt_b_strbuf_push_f64) sb fc)) (ret r)))\n                (func pushf32_clo () -> (val)\n                  (block entry () (= n8 (h.const 8)) (= sb (call.rt (sym rt_b_strbuf_new) n8)) (= fc (h.clo.new oob_clo_4))\n                    (= r (call.rt (sym rt_b_strbuf_push_f32) sb fc)) (ret r)))\n                (func xa_pushf () -> (val val)\n                  (block entry () (= t0 (h.clo.new pushf_clo)) (= t1 (h.clo.new pushf32_clo))\n                    (= r0 (call.rt (sym rt_b_xa_try) t0)) (= r1 (call.rt (sym rt_b_xa_try) t1)) (ret r0 r1)))\n                (func bits_err () -> (val)\n                  (block entry () (= n5 (h.const 5)) (= r (call.rt (sym rt_b_f64_to_bits) n5)) (ret r)))\n                (func bits_rng () -> (val)\n                  (block entry () (= m1 (h.const -1)) (= r (call.rt (sym rt_b_bits_to_f64) m1)) (ret r)))\n                (func xa_bits () -> (val val val val val)\n                  (block entry ()\n                    (= n5 (h.const 5)) (= f5 (call.rt (sym rt_b_f64) n5))\n                    (= b5 (call.rt (sym rt_b_f64_to_bits) f5)) (= g5 (call.rt (sym rt_b_bits_to_f64) b5))\n                    (= bc (h.clo.new bits->f64)) (= one (h.const 1)) (= tiny (call.clo bc one))\n                    (= t0 (h.clo.new bits_err)) (= t1 (h.clo.new bits_rng))\n                    (= e0 (call.rt (sym rt_b_xa_try) t0)) (= e1 (call.rt (sym rt_b_xa_try) t1))\n                    (ret b5 g5 tiny e0 e1)))\n                (func xa_main () -> (val val val val val val val val val val)\n                  (block entry ()\n                    (= ic (h.clo.new integerp))\n                    (= fc (h.clo.new fixnump))\n                    (= nc (h.clo.new bytes-find-non-ascii))\n                    (= n0 (h.const 0))\n                    (= n3 (h.const 3))\n                    (= n5 (h.const 5))\n                    (= big0 (h.const 1152921504606846975))\n                    (= big (h.add big0 n5))\n                    (= flt (call.rt (sym rt_b_f64) n5))\n                    (= s0 (h.const (str \"abc\")))\n                    (= se (h.const (str \"\")))\n                    (= s_ab (h.const (str \"ab\")))\n                    (= c200 (h.const 200))\n                    (= bhi (call.rt (sym rt_b_bytes_byte) c200))\n                    (= s1 (call.rt (sym rt_b_string_append) s_ab bhi))\n                    (= r0 (call.clo ic n5))\n                    (= r1 (call.clo ic big))\n                    (= r2 (call.clo ic flt))\n                    (= r3 (call.clo fc n5))\n                    (= r4 (call.clo fc big))\n                    (= r5 (call.clo fc s0))\n                    (= r6 (call.clo nc s0 n0))\n                    (= r7 (call.rt (sym rt_b_bytes_find_non_ascii) s1 n0))\n                    (= r8 (call.clo nc s0 n3))\n                    (= r9 (call.clo nc se n0))\n                    (ret r0 r1 r2 r3 r4 r5 r6 r7 r8 r9)))\n                (func xa_oob () -> (val val val val val)\n                  (block entry ()\n                    (= t0 (h.clo.new oob_clo_4))\n                    (= t1 (h.clo.new oob_clo_neg))\n                    (= t2 (h.clo.new oob_clo_emp))\n                    (= t3 (h.clo.new oob_clo_max))\n                    (= t4 (h.clo.new oob_rt_9))\n                    (= r0 (call.rt (sym rt_b_xa_try) t0))\n                    (= r1 (call.rt (sym rt_b_xa_try) t1))\n                    (= r2 (call.rt (sym rt_b_xa_try) t2))\n                    (= r3 (call.rt (sym rt_b_xa_try) t3))\n                    (= r4 (call.rt (sym rt_b_xa_try) t4))\n                    (ret r0 r1 r2 r3 r4))))";
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xaire_st_check(
    "63a.first_class_integerp_fixnump_non_ascii",
    m63,
    "xa_main",
    nullptr,
    int64_t{10000},
    false,
    al_sym("done"),
    "(values t t nil t nil nil 3 2 3 0)",
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xaire_st_check(
    "63b.non_ascii_oob_bounds",
    m63,
    "xa_oob",
    nullptr,
    int64_t{10000},
    false,
    al_sym("done"),
    "(values #(err \"Index out of bounds\") #(err \"Index out of bounds\") #(err \"Index out of bounds\") #(err \"Index out of bounds\") #(err \"Index out of bounds\"))",
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xaire_st_check(
    "63c.float_append_closure_type_name",
    m63,
    "xa_pushf",
    nullptr,
    int64_t{10000},
    false,
    al_sym("done"),
    "(values #(err \"expected an f64 value, got function\\n\") #(err \"expected an f64 value, got function\\n\"))",
    _x_th_3
  );
  return xaire_st_check(
    "63d.f64_bits_casts",
    m63,
    "xa_bits",
    nullptr,
    int64_t{10000},
    false,
    al_sym("done"),
    al_cat("(values 4617315517961601024 5.0 5.0e-324 #(err \"expected an f64 value, got integer\\n\") ", "#(err \"bits->f64 expects an integer from 0 to 18446744073709551615\\n\"))"),
    _x_th_4
  );
}

/// Runs self-test case `64.airl_vol_io_fences` covering l.load.vol, l.store.vol, and every
/// compiler-verified attribute and positional symbol/string spelling of l.fence io-acq/io-rel/io-seq.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_19(XaaeStList acc) {
  const auto m64 = "(air-module m64\n             (attrs privileged)\n             (func xa_main () -> (i64 i64)\n               (attrs (effects read write sync))\n               (block entry ()\n                 (= (p ptr) (l.alloca (i 16)))\n                 (= (v32 i32) (l.trunc i32 (i 305419896)))\n                 (l.store.vol i32 p (i 0) v32)\n                 (l.fence (ord io-rel))\n                 (l.fence (ord \"io-rel\"))\n                 (l.fence (attr ordering \"io-rel\"))\n                 (l.fence (attr \"ordering\" \"io-rel\"))\n                 (l.fence io-rel)\n                 (l.fence \"io-rel\")\n                 (l.fence (sym io-rel))\n                 (l.fence (sym \"io-rel\"))\n                 (l.fence (str \"io-rel\"))\n                 (l.fence (ord io-rel) (src 1))\n                 (= (r32 i32) (l.load.vol i32 p (i 0)))\n                 (l.fence (ord io-acq))\n                 (l.fence (ord \"io-acq\"))\n                 (l.fence (attr ordering \"io-acq\"))\n                 (l.fence (attr \"ordering\" \"io-acq\"))\n                 (l.fence io-acq)\n                 (l.fence \"io-acq\")\n                 (l.fence (sym io-acq))\n                 (l.fence (sym \"io-acq\"))\n                 (l.fence (str \"io-acq\"))\n                 (l.fence (src 2) (ord io-acq))\n                 (l.store.vol i64 p (i 8) (i -1234567890123))\n                 (l.fence (ord io-seq))\n                 (l.fence (ord \"io-seq\"))\n                 (l.fence (attr ordering \"io-seq\"))\n                 (l.fence (attr \"ordering\" \"io-seq\"))\n                 (l.fence io-seq)\n                 (l.fence \"io-seq\")\n                 (l.fence (sym io-seq))\n                 (l.fence (sym \"io-seq\"))\n                 (l.fence (str \"io-seq\"))\n                 (l.fence \"io-seq\" (src 3))\n                 (\"l.fence\" (ord io-acq))\n                 (\"l.fence\" io-rel)\n                 (= (r64 i64) (l.load.vol i64 p (i 8)))\n                 (= (w32 i64) (l.zext i64 r32))\n                 (ret w32 r64))))";
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xaire_st_check(
    "64a.airl_vol_io_fences",
    m64,
    "xa_main",
    nullptr,
    int64_t{10000},
    false,
    al_sym("done"),
    "(values 305419896 -1234567890123)",
    _x_th_1
  );
  return xaire_st_check(
    "64b.airl_vol_io_fences_facts",
    m64,
    "xa_main",
    nullptr,
    int64_t{10000},
    true,
    al_sym("done"),
    "(values 305419896 -1234567890123)",
    _x_th_2
  );
}

/// Runs self-test cases `66a`/`66b` for bytes-find-html-special: direct and first-class calls (a negative start scans
/// from 0, a start past the end and a string of near misses give -1) and the native error order (a non-string first).
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_21_html(XaaeStList acc) {
  const auto m66 = "(air-module m66\n                (func hs_main () -> (val val val val val)\n                  (block entry ()\n                    (= hc (h.clo.new bytes-find-html-special))\n                    (= s (h.const (str \"ab<c&d\")))\n                    (= e (h.const (str \"#/!=?\")))\n                    (= n0 (h.const 0))\n                    (= n3 (h.const 3))\n                    (= nm (h.const -7))\n                    (= n9 (h.const 9))\n                    (= r0 (call.rt (sym rt_b_bytes_find_html_special) s n0))\n                    (= r1 (call.clo hc s n3))\n                    (= r2 (call.clo hc s nm))\n                    (= r3 (call.rt (sym rt_b_bytes_find_html_special) s n9))\n                    (= r4 (call.clo hc e n0))\n                    (ret r0 r1 r2 r3 r4)))\n                (func hs_nostr () -> (val)\n                  (block entry () (= k (h.const 5)) (= f (call.rt (sym rt_b_f64) k))\n                    (= r (call.rt (sym rt_b_bytes_find_html_special) k f)) (ret r)))\n                (func hs_nofix () -> (val)\n                  (block entry () (= s (h.const (str \"a<\"))) (= k (h.const 5)) (= f (call.rt (sym rt_b_f64) k))\n                    (= r (call.rt (sym rt_b_bytes_find_html_special) s f)) (ret r)))\n                (func hs_err () -> (val val)\n                  (block entry () (= t0 (h.clo.new hs_nostr)) (= t1 (h.clo.new hs_nofix))\n                    (= r0 (call.rt (sym rt_b_xa_try) t0)) (= r1 (call.rt (sym rt_b_xa_try) t1)) (ret r0 r1))))";
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xaire_st_check(
    "66a.html_special_direct_and_first_class",
    m66,
    "hs_main",
    nullptr,
    int64_t{10000},
    false,
    al_sym("done"),
    "(values 2 4 2 -1 -1)",
    _x_th_1
  );
  return xaire_st_check(
    "66b.html_special_error_order",
    m66,
    "hs_err",
    nullptr,
    int64_t{10000},
    false,
    al_sym("done"),
    "(values #(err \"Expected string\") #(err \"Index out of bounds\"))",
    _x_th_2
  );
}

/// Runs self-test cases `67a`..`67d`: map-fold tailcall ret-guard frame preservation and failure trapping,
/// v.fma lane-count mismatch trap, and arena evacuation preserving builtin-closure dispatch tags.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_22_audit(XaaeStList acc) {
  const auto m67a = "(air-module m67a\n                 (func id_fn ((x val)) -> (val)\n                   (block entry ((x val)) (ret x)))\n                 (func cb_ok ((acc val) (k val) (v val)) -> (val)\n                   (block entry ((acc val) (k val) (v val))\n                     (= s (h.add acc v))\n                     (tailcall (sym id_fn) s (attr ret-guard \"fix\"))))\n                 (func xa_main () -> (val)\n                   (block entry ()\n                     (= m0 (call.rt (sym rt_b_make_map)))\n                     (= k1 (h.const (str \"a\"))) (= v1 (h.const 1))\n                     (= k2 (h.const (str \"b\"))) (= v2 (h.const 2))\n                     (= k3 (h.const (str \"c\"))) (= v3 (h.const 3))\n                     (= m1 (call.rt (sym rt_b_map_put) m0 k1 v1))\n                     (= m2 (call.rt (sym rt_b_map_put) m1 k2 v2))\n                     (= m3 (call.rt (sym rt_b_map_put) m2 k3 v3))\n                     (= clo (h.clo.new cb_ok))\n                     (= z (h.const 0))\n                     (= r (call.rt (sym rt_b_map_fold) clo z m3))\n                     (ret r))))";
  const auto m67b = "(air-module m67b\n                 (func bad_fn ((x val)) -> (val)\n                   (block entry ((x val)) (= s (h.const (str \"oops\"))) (ret s)))\n                 (func cb_bad ((acc val) (k val) (v val)) -> (val)\n                   (block entry ((acc val) (k val) (v val))\n                     (= s (h.add acc v))\n                     (tailcall (sym bad_fn) s (attr ret-guard \"fix\"))))\n                 (func thunk () -> (val)\n                   (block entry ()\n                     (= m0 (call.rt (sym rt_b_make_map)))\n                     (= k1 (h.const (str \"a\"))) (= v1 (h.const 1))\n                     (= m1 (call.rt (sym rt_b_map_put) m0 k1 v1))\n                     (= clo (h.clo.new cb_bad))\n                     (= z (h.const 0))\n                     (= r (call.rt (sym rt_b_map_fold) clo z m1))\n                     (ret r)))\n                 (func xa_main () -> (val)\n                   (block entry ()\n                     (= th (h.clo.new thunk))\n                     (= r (call.rt (sym rt_b_xa_try) th))\n                     (ret r))))";
  const auto m67c = "(air-module m67c\n                 (func xa_main () -> (val)\n                   (block entry ()\n                     (= f1 (h.const (f 1.0)))\n                     (= v4 (v.broadcast (vec f64 4) f1))\n                     (= v2 (v.broadcast (vec f64 2) f1))\n                     (= r (v.fma v4 v2 v2))\n                     (ret r))))";
  const auto m67d = "(air-module m67d\n                 (func + ((a val) (b val)) -> (val)\n                   (block entry ((a val) (b val)) (= c (h.const 999)) (ret c)))\n                 (func xa_main () -> (val)\n                   (block entry ()\n                     (h.arena.enter)\n                     (= b (call.rt (sym rt_b_string_to_number) (str \"9223372036854775807\")))\n                     (= c (h.clo.new __xa_b_+ b))\n                     (= ev (h.arena.exit c))\n                     (= one (h.const 1))\n                     (= r (call.clo ev one))\n                     (ret r))))";
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xaire_st_check(
    "67a.map_fold_tail_retguard_ok",
    m67a,
    "xa_main",
    nullptr,
    int64_t{20000},
    false,
    al_sym("done"),
    "6",
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xaire_st_check(
    "67b.map_fold_tail_retguard_trap",
    m67b,
    "xa_main",
    nullptr,
    int64_t{20000},
    false,
    al_sym("done"),
    "#(err \"ret-guard failed: expected fix\")",
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xaire_st_check(
    "67c.simd_vfma_lane_mismatch",
    m67c,
    "xa_main",
    nullptr,
    int64_t{10000},
    false,
    al_sym("trap"),
    "type",
    _x_th_3
  );
  return xaire_st_check(
    "67d.arena_evac_builtin_clo_caps",
    m67d,
    "xa_main",
    nullptr,
    int64_t{10000},
    false,
    al_sym("done"),
    "9223372036854775808",
    _x_th_4
  );
}

/// Self-test group 23: v.reduce NaN propagation for min/max and single-rounding f64 accumulation for f32 add.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_23_vred(XaaeStList acc) {
  const auto m68a = "(air-module st68a (attrs privileged)\n             (func xa_main () -> (i64) (attrs (effects read write) noguard)\n               (block entry ()\n                 (= (buf ptr) (l.alloca (i 16)))\n                 (= (z f64) (l.bitcast (type f64) (i 0)))\n                 (= (nan f64) (l.fdiv z z))\n                 (= (five f64) (l.cvt.f64.i64 (i 5)))\n                 (l.store (type f64) buf (i 0) five)\n                 (l.store (type f64) buf (i 8) nan)\n                 (= (v (vec f64 2)) (v.load (type (vec f64 2)) buf (i 0)))\n                 (= (rmin f64) (v.reduce (sym min) (type (vec f64 2)) v))\n                 (= (rmax f64) (v.reduce (sym max) (type (vec f64 2)) v))\n                 (= (c1 b1) (l.fcmp (sym uno) rmin rmin))\n                 (= (c2 b1) (l.fcmp (sym uno) rmax rmax))\n                 (= (i1 i64) (l.zext (type i64) c1))\n                 (= (i2 i64) (l.zext (type i64) c2))\n                 (= (s i64) (l.add i1 i2))\n                 (ret s))))";
  const auto m68b = "(air-module st68b (attrs privileged)\n             (func xa_main () -> (i64) (attrs (effects read write) noguard)\n               (block entry ()\n                 (= (buf ptr) (l.alloca (i 16)))\n                 (= (a f32) (l.cvt.f32.f64 (f 16777216.0)))\n                 (= (b f32) (l.cvt.f32.f64 (f 0.5)))\n                 (l.store (type f32) buf (i 0) a)\n                 (l.store (type f32) buf (i 4) b)\n                 (l.store (type f32) buf (i 8) b)\n                 (l.store (type f32) buf (i 12) b)\n                 (= (v (vec f32 4)) (v.load (type (vec f32 4)) buf (i 0)))\n                 (= (r f32) (v.reduce (sym add) (type (vec f32 4)) v))\n                 (= (d f64) (l.cvt.f64.f32 r))\n                 (= (w i64) (l.cvt.i64.f64 d))\n                 (ret w))))";
  const auto f_big = xaire_parse_cli(sexp("--fuel", "99999999999999999999999"), xaire_default_cfg());
  const auto f_ovf = xaire_parse_cli(sexp("--fuel", "1152921504606846976"), xaire_default_cfg());
  const auto f_neg = xaire_parse_cli(sexp("--fuel", "-5"), xaire_default_cfg());
  const auto f_negz = xaire_parse_cli(sexp("--fuel", "-0"), xaire_default_cfg());
  const auto f_ok = xaire_parse_cli(sexp("--fuel", "1000"), xaire_default_cfg());
  const auto cli_ok = al_and(
    al_is_null(al_head(f_big)),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_head(f_ovf)),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_head(f_neg)),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_head(f_negz)),
                [&]() -> AlVal {
                  return al_and(
                    al_head(f_ok),
                    [&]() -> AlVal {
                      return (al_get(al_tail(f_ok), "fuel") == int64_t{1000});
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
  const auto acc_2 = al_cons(std::vector<AlVal>{
    "68c.cli_fuel_bigint_reject",
    cli_ok,
    (al_truthy(cli_ok) ? "ok" : "bad"),
    "ok",
  }, acc);
  [[maybe_unused]] const auto _x_th_1 = acc_2;
  [[maybe_unused]] const auto _x_th_2 = xaire_st_check(
    "68a.vreduce_nan_minmax",
    m68a,
    "xa_main",
    nullptr,
    int64_t{10000},
    false,
    al_sym("done"),
    "2",
    _x_th_1
  );
  return xaire_st_check(
    "68b.vreduce_f32_single_round",
    m68b,
    "xa_main",
    nullptr,
    int64_t{10000},
    false,
    al_sym("done"),
    "16777218",
    _x_th_2
  );
}

/// Runs self-test cases `69a.u64_word_and_conv` to `69d.u8_vec_2d_and_sha256_slice` (4 checks), prepending each result to `acc`.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_24_word_rt(XaaeStList acc) {
  const auto m69a = "(air-module m69a\n                  (func xa_main () -> (val val val val val)\n                    (block entry ()\n                      (= c10 (h.const 10))\n                      (= c32 (h.const 32))\n                      (= u10 (call.rt (sym rt_b_u64) c10))\n                      (= u32 (call.rt (sym rt_b_u64) c32))\n                      (= sum (call.rt (sym rt_b_u64_add) u10 u32))\n                      (= cadd (h.clo.new u64+))\n                      (= fsum (call.clo cadd u10 u32))\n                      (= (raw i64) (call.rt (sym rt_w1d_val_to_low_u64) sum))\n                      (= si (call.rt (sym rt_w1d_i64_to_val) raw))\n                      (= (neg1 i64) (l.sub (i 0) (i 1)))\n                      (= su (call.rt (sym rt_w1d_u64_to_val) neg1))\n                      (= lt (call.rt (sym rt_b_u64_lt) u10 su))\n                      (ret sum fsum si su lt)))\n                  (func div0 () -> (val)\n                    (block entry ()\n                      (= a (h.const 10))\n                      (= z (h.const 0))\n                      (= q (call.rt (sym rt_b_u64_div) a z))\n                      (ret q))))";
  const auto m69b = "(air-module m69b\n                  (func xa_main () -> (val val val val)\n                    (block entry ()\n                      (= n6 (h.const 6))\n                      (= z0 (h.const 0))\n                      (= i0 (h.const 0))\n                      (= i3 (h.const 3))\n                      (= i2 (h.const 2))\n                      (= i4 (h.const 4))\n                      (= i5 (h.const 5))\n                      (= s1 (h.const \"hello\"))\n                      (= s2 (h.const \"abc\"))\n                      (= v0 (call.rt (sym rt_b_u8_vec_make) n6 z0))\n                      (= v1 (call.rt (sym rt_fbip_u8_vec_copy_str) v0 i0 s1))\n                      (= b4 (call.rt (sym rt_b_u8_vec_ref) v1 i4))\n                      (= v2 (call.rt (sym rt_b_u8_vec_copy_str_2d) v0 i0 i3 i2 s2))\n                      (= v3 (call.rt (sym rt_fbip_u8_vec_blit_2d) v0 i0 i3 v2 i0 i3 i3 i2))\n                      (= b5 (call.rt (sym rt_b_u8_vec_ref) v3 i5))\n                      (= h (call.rt (sym rt_b_bytes_sha256_slice) s1 s2 i0 i3))\n                      (= hl (call.rt (sym rt_b_len) h))\n                      (= bad (call.rt (sym rt_b_u8_vec_ref) v2 i2))\n                      (ret b4 b5 hl bad))))";
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xaire_st_check(
    "69a.u64_word_and_conv",
    m69a,
    "xa_main",
    nullptr,
    int64_t{10000},
    false,
    al_sym("done"),
    "(values 42 42 42 18446744073709551615 t)",
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xaire_st_check(
    "69b.u64_div_zero_trap",
    m69a,
    "div0",
    nullptr,
    int64_t{10000},
    false,
    al_sym("trap"),
    "div0",
    _x_th_2
  );
  return xaire_st_check(
    "69c.u8_vec_2d_and_sha256_slice",
    m69b,
    "xa_main",
    nullptr,
    int64_t{10000},
    false,
    al_sym("done"),
    "(values 111 99 32 99)",
    _x_th_3
  );
}

/// Runs regression checks for cyclic heap reification/equality/list ops, forged header caps, and strict data parsing.
// local
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_tests_25_harden(XaaeStList acc) {
  const auto m_cdr = "(air-module m (func main () -> (val) (block entry () (= (p ptr) (l.alloc (i 24) (i 2056))) (= (c val) (l.tag p (i 1))) (l.store val p (i 8) c) (l.store val p (i 16) c) (ret c))))";
  const auto m_car = "(air-module m (func main () -> (val) (block entry () (= n (h.const nil)) (= (p ptr) (l.alloc (i 24) (i 2056))) (= (c val) (l.tag p (i 1))) (l.store val p (i 8) c) (l.store val p (i 16) n) (ret c))))";
  const auto m_vec = "(air-module m (func main () -> (val) (block entry () (= (p ptr) (l.alloc (i 24) (i 104))) (l.store i64 p (i 8) (i 1)) (= (v val) (l.tag p (i 5))) (l.store val p (i 16) v) (ret v))))";
  const auto m_vhg = "(air-module m (func main () -> (val) (block entry () (= (p ptr) (l.alloc (i 24) (i 104))) (l.store i64 p (i 8) (i 999999999)) (= (v val) (l.tag p (i 5))) (ret v))))";
  const auto m_rhg = "(air-module m (func main () -> (val) (block entry () (= (p ptr) (l.alloc (i 24) (i 25600000120))) (= (v val) (l.tag p (i 5))) (ret v))))";
  const auto m_big = "(air-module m (data d bigint \"not_an_int\") (func main () -> (val) (block entry () (= v (h.const (data d))) (ret v))))";
  const auto m_f64 = "(air-module m (data d f64 \"not_a_float\") (func main () -> (val) (block entry () (= v (h.const (data d))) (ret v))))";
  const auto m_ceq = "(air-module m (func main () -> (val) (block entry () (= one (h.const 1)) (= (p1 ptr) (l.alloc (i 24) (i 2056))) (= (c1 val) (l.tag p1 (i 1))) (l.store val p1 (i 8) one) (l.store val p1 (i 16) c1) (= (p2 ptr) (l.alloc (i 24) (i 2056))) (= (c2 val) (l.tag p2 (i 1))) (l.store val p2 (i 8) one) (l.store val p2 (i 16) c2) (= r (h.equal c1 c2)) (ret r))))";
  const auto m_cln = "(air-module m (func main () -> (val) (block entry () (= (p ptr) (l.alloc (i 24) (i 2056))) (= (c val) (l.tag p (i 1))) (l.store val p (i 8) c) (l.store val p (i 16) c) (= r (call.rt rt_b_length c)) (ret r))))";
  const auto m_crv = "(air-module m (func main () -> (val) (block entry () (= (p ptr) (l.alloc (i 24) (i 2056))) (= (c val) (l.tag p (i 1))) (l.store val p (i 8) c) (l.store val p (i 16) c) (= r (call.rt rt_b_reverse c)) (ret r))))";
  const auto m_cnt = "(air-module m (func main () -> (val) (block entry () (= k (h.const 999999)) (= (p ptr) (l.alloc (i 24) (i 2056))) (= (c val) (l.tag p (i 1))) (l.store val p (i 8) c) (l.store val p (i 16) c) (= r (call.rt rt_b_nth k c)) (ret r))))";
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xaire_st_check(
    "70a.reify_cdr_cycle",
    m_cdr,
    "main",
    nullptr,
    int64_t{500},
    false,
    al_sym("done"),
    "(#<href 0x10000001> . #<href 0x10000001>)",
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xaire_st_check(
    "70b.reify_car_cycle",
    m_car,
    "main",
    nullptr,
    int64_t{500},
    false,
    al_sym("done"),
    "(#<href 0x10000001>)",
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xaire_st_check(
    "70c.reify_vec_cycle",
    m_vec,
    "main",
    nullptr,
    int64_t{500},
    false,
    al_sym("done"),
    "#(#<href 0x10000005>)",
    _x_th_3
  );
  [[maybe_unused]] const auto _x_th_5 = xaire_st_check(
    "70d.reify_forged_vlen",
    m_vhg,
    "main",
    nullptr,
    int64_t{500},
    false,
    al_sym("done"),
    "#<href 0x10000005>",
    _x_th_4
  );
  [[maybe_unused]] const auto _x_th_6 = xaire_st_check(
    "70e.reify_forged_raw_totb",
    m_rhg,
    "main",
    nullptr,
    int64_t{500},
    false,
    al_sym("done"),
    "#<href 0x10000005>",
    _x_th_5
  );
  [[maybe_unused]] const auto _x_th_7 = xaire_st_check(
    "70f.data_bad_bigint_trap",
    m_big,
    "main",
    nullptr,
    int64_t{500},
    false,
    al_sym("trap"),
    "parse",
    _x_th_6
  );
  [[maybe_unused]] const auto _x_th_8 = xaire_st_check(
    "70g.data_bad_f64_trap",
    m_f64,
    "main",
    nullptr,
    int64_t{500},
    false,
    al_sym("trap"),
    "parse",
    _x_th_7
  );
  [[maybe_unused]] const auto _x_th_9 = xaire_st_check(
    "70h.cyclic_equal_trap",
    m_ceq,
    "main",
    nullptr,
    int64_t{500},
    false,
    al_sym("trap"),
    "fuel",
    _x_th_8
  );
  [[maybe_unused]] const auto _x_th_10 = xaire_st_check(
    "70i.cyclic_length_trap",
    m_cln,
    "main",
    nullptr,
    int64_t{500},
    false,
    al_sym("trap"),
    "fuel",
    _x_th_9
  );
  [[maybe_unused]] const auto _x_th_11 = xaire_st_check(
    "70j.cyclic_reverse_trap",
    m_crv,
    "main",
    nullptr,
    int64_t{500},
    false,
    al_sym("trap"),
    "fuel",
    _x_th_10
  );
  return xaire_st_check(
    "70k.cyclic_nth_trap",
    m_cnt,
    "main",
    nullptr,
    int64_t{500},
    false,
    al_sym("trap"),
    "fuel",
    _x_th_11
  );
}

/// Runs the built-in AIR-H, AIR-L, TCO, arena, catch-ret, IEEE-754/FMA, SIMD, atomic,
/// fact-check, and privileged-op regression suite.
// effects: (!io !try)
[[nodiscard]] XaaeStList xaire_run_all_self_tests() {
  [[maybe_unused]] const auto _x_th_1 = nullptr;
  [[maybe_unused]] const auto _x_th_2 = xaire_tests_01(_x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xaire_tests_02(_x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xaire_tests_03(_x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xaire_tests_04(_x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xaire_tests_05(_x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xaire_tests_06(_x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xaire_tests_07(_x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xaire_tests_08(_x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xaire_tests_09(_x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xaire_tests_10(_x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xaire_tests_11(_x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xaire_tests_12(_x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xaire_tests_13(_x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xaire_tests_14(_x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xaire_tests_15(_x_th_15);
  [[maybe_unused]] const auto _x_th_17 = xaire_tests_16(_x_th_16);
  [[maybe_unused]] const auto _x_th_18 = xaire_tests_17(_x_th_17);
  [[maybe_unused]] const auto _x_th_19 = xaire_tests_18(_x_th_18);
  [[maybe_unused]] const auto _x_th_20 = xaire_tests_19(_x_th_19);
  [[maybe_unused]] const auto _x_th_21 = xaire_tests_20_t21(_x_th_20);
  [[maybe_unused]] const auto _x_th_22 = xaire_tests_21_html(_x_th_21);
  [[maybe_unused]] const auto _x_th_23 = xaire_tests_22_audit(_x_th_22);
  [[maybe_unused]] const auto _x_th_24 = xaire_tests_23_vred(_x_th_23);
  [[maybe_unused]] const auto _x_th_25 = xaire_tests_24_word_rt(_x_th_24);
  [[maybe_unused]] const auto _x_th_26 = xaire_tests_25_harden(_x_th_25);
  return al_reverse(_x_th_26);
}

/// Wraps `inner` in `n` nested parenthesis pairs for deep-reification self-test expectations.
[[nodiscard]] std::string xaire_repeat_wrap(int64_t n, std::string inner) {
  return xaire_repeat_wrap_loop(n, nullptr, al_list(inner));
}

/// Tail-recursively prepends `n` opening parens and appends `n` closing parens around the initial element of `closes`.
[[nodiscard]] std::string xaire_repeat_wrap_loop(int64_t n, XaaeStrList opens, XaaeStrList closes) {
  if (n <= int64_t{0}) {
    return al_bytes_concat(xaire_append(opens, al_reverse(closes)));
  } else {
    return xaire_repeat_wrap_loop(
      al_fx_sub(n, int64_t{1}),
      al_cons("(", opens),
      al_cons(")", closes)
    );
  }
}

/// Little-endian 8-byte word of a host string's data from byte `idx` (bytes past the end read as the NUL terminator and
/// zero padding of the 8-byte-rounded data area), modelling an i64 `l.load` at `14 + idx` on a string.
[[nodiscard]] AlVal xaire_str_word(std::string s, int64_t idx, int64_t k, AlVal mul, AlVal acc) {
  if (k >= int64_t{8}) {
    return acc;
  } else {
    return xaire_str_word(
      s,
      idx,
      al_fx_add(k, int64_t{1}),
      (mul * int64_t{256}),
      al_if(((idx + k) < al_len(s)), [&]() { return (acc + (al_at(s, (idx + k)) * mul)); }, [&]() { return acc; })
    );
  }
}

/// Prints failing self-test diagnostics to stderr, prints the pass/total summary, and returns exit code 0 or 1.
// effects: !io
[[nodiscard]] int64_t xaire_report_self_tests(XaaeStList results, int64_t pass_cnt, int64_t fail_cnt) {
  if (al_is_null(results)) {
    (void)(al_print(al_cat("AIR-EVAL SELF-TEST: ", al_cat(al_str(pass_cnt), al_cat("/", al_cat(al_str((pass_cnt + fail_cnt)), " passed"))))));
    if (fail_cnt == int64_t{0}) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else {
    const auto r = al_head(results);
    const auto nm = al_at_c<0>(r);
    const auto ok = al_at_c<1>(r);
    const auto got = al_at_c<2>(r);
    const auto exp_ = al_at_c<3>(r);
    if (al_truthy(ok)) {
      return xaire_report_self_tests(al_tail(results), al_fx_add(pass_cnt, int64_t{1}), fail_cnt);
    } else {
      (void)(al_print_err(al_cat("FAIL ", al_cat(nm, al_cat(": got=", al_cat(got, al_cat(" expected=", exp_)))))));
      return xaire_report_self_tests(al_tail(results), pass_cnt, al_fx_add(fail_cnt, int64_t{1}));
    }
  }
}

