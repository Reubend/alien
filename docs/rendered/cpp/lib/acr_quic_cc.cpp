// [Alien pure view (cpp) | 36 fns, 4 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) {
    return static_cast<double>(a) / static_cast<double>(b);
  } else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);
    if (y == 0) throw std::runtime_error("division by zero");
    if (x == (-9223372036854775807LL - 1) && y == -1) return static_cast<int64_t>(-9223372036854775807LL - 1);
    const int64_t q = x / y, r = x % y;
    return (r != 0 && ((x < 0) != (y < 0))) ? (q - 1) : q;
  } else { (void)a; (void)b; return AlVal{}; }
}
template <typename A, typename B> inline auto al_fx_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(al_div(a, b)));
  } else { return al_div(a, b); }
}
template <typename A, typename B> inline auto al_mod(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);
    if (y == 0) throw std::runtime_error("modulo by zero");
    if (x == (-9223372036854775807LL - 1) && y == -1) return int64_t{0};
    const int64_t m = x % y;
    return (m != 0 && ((m < 0) != (y < 0))) ? (m + y) : m;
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
template <typename A, typename B> inline auto al_fx_mul(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) * static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) * AlVal(b); }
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_sha256(const std::string&) { return std::string(32, '\0'); }

namespace acr_quic_cc {

// export: qpath, make-qpath, qpath-ip, qpath-port, qpath-challenge, qpath-rx, qpath-tx, qpath-sent-ns, qpath-probe, qpath-secret, qpath-seq, qpath-with-rx, qpath-with-tx, qpath-with-probe, qpath-with-seq, empty-path, path-clear, path-next-token, path-record-client-chal, path-start-probe, path-amp-ok, path-add-rx, path-add-tx, qpeercid, make-qpeercid, qpeercid-seq, qpeercid-cid, qpeercid-tok, qlocalcid, make-qlocalcid, qlocalcid-seq, qlocalcid-cid, qcids, make-qcids, qcids-active-seq, qcids-retire-hi, qcids-peer, qcids-local, qcids-local-max, qcids-ep-reg, qcids-ep-unreg, cids-init, cids-has-local, cids-local-list, cids-issue-local, cids-retire-local, cids-clear-ep, cids-on-peer-new, cids-pop-peer, icbrt, cubic-k-ms, cubic-w-cubic, cubic-new-cong, cubic-on-path-change, cubic-rtt-update, cubic-on-ack, cubic-on-loss, cubic-burst-cap

// namespace w = acr_quic_wire  (import acr_quic_wire)

/// Candidate peer address awaiting PATH_CHALLENGE / PATH_RESPONSE validation (ip "" = none),
/// plus per-connection 32-byte CSPRNG secret and monotonic counter for unpredictable tokens.
struct QPath {
  std::string ip;
  int64_t port;
  std::string challenge;
  int64_t rx;
  int64_t tx;
  int64_t sent_ns;
  std::string probe;
  std::string secret;
  int64_t seq;
};

[[nodiscard]] inline QPath make_qpath(std::string ip, int64_t port, std::string challenge, int64_t rx, int64_t tx, int64_t sent_ns, std::string probe, std::string secret, int64_t seq) {
  return QPath{std::move(ip), std::move(port), std::move(challenge), std::move(rx), std::move(tx), std::move(sent_ns), std::move(probe), std::move(secret), std::move(seq)};
}

/// One spare peer-issued Connection ID received via NEW_CONNECTION_ID.
struct QPeerCid {
  int64_t seq;
  std::string cid;
  std::string tok;
};

[[nodiscard]] inline QPeerCid make_qpeercid(int64_t seq, std::string cid, std::string tok) {
  return QPeerCid{std::move(seq), std::move(cid), std::move(tok)};
}

/// One active locally issued Connection ID (seq 0 is initial scid; seq >= 1 issued via NEW_CONNECTION_ID).
struct QLocalCid {
  int64_t seq;
  std::string cid;
};

[[nodiscard]] inline QLocalCid make_qlocalcid(int64_t seq, std::string cid) {
  return QLocalCid{std::move(seq), std::move(cid)};
}

/// Per-connection CID pool tracking active peer DCID seq, retire_prior_to watermark, bounded spare peer
/// CIDs (max 8), active local SCIDs and pending endpoint routing table updates.
struct QCids {
  int64_t active_seq;
  int64_t retire_hi;
  std::vector<QPeerCid> peer;
  std::vector<QLocalCid> local;
  int64_t local_max;
  std::vector<std::string> ep_reg;
  std::vector<std::string> ep_unreg;
};

[[nodiscard]] inline QCids make_qcids(int64_t active_seq, int64_t retire_hi, std::vector<QPeerCid> peer, std::vector<QLocalCid> local, int64_t local_max, std::vector<std::string> ep_reg, std::vector<std::string> ep_unreg) {
  return QCids{std::move(active_seq), std::move(retire_hi), std::move(peer), std::move(local), std::move(local_max), std::move(ep_reg), std::move(ep_unreg)};
}

struct QPath;
struct QPeerCid;
struct QLocalCid;
struct QCids;
[[nodiscard]] QPath path_add_rx(QPath p, int64_t n);

/// Empty path state carrying the connection's 32-byte CSPRNG path secret.
[[nodiscard]] QPath empty_path(std::string secret) {
  return make_qpath(
    "",
    int64_t{0},
    "",
    int64_t{0},
    int64_t{0},
    int64_t{0},
    "",
    secret,
    int64_t{0}
  );
}

/// Clear the active candidate path while preserving the connection's CSPRNG secret and counter.
[[nodiscard]] QPath path_clear(QPath p) {
  return make_qpath("", int64_t{0}, "", int64_t{0}, int64_t{0}, int64_t{0}, "", p.secret, p.seq);
}

/// Derive an unpredictable 8-byte PATH_CHALLENGE token via sha256(secret || counter || ip || port)
/// and increment the monotonic per-connection counter (RFC 9000 Section 8.2.1).
[[nodiscard]] std::pair<QPath, std::string> path_next_token(QPath p, std::string ip, int64_t port) {
  const auto n = al_fx_add(p.seq, int64_t{1});
  const auto cnt = al_cat(w::be32(al_shr(n, int64_t{32})), w::be32(n));
  const auto tok = al_sub(al_sha256(al_cat(p.secret, cnt, ip, ":", al_str(port))), int64_t{0}, int64_t{8});
  return std::pair<QPath, std::string>{qpath_with_seq(p, n), tok};
}

/// Record a client-initiated PATH_CHALLENGE token awaiting matching PATH_RESPONSE (RFC 9000 Section 9.2).
[[nodiscard]] QPath path_record_client_chal(QPath p, std::string tok, int64_t now) {
  return make_qpath("", int64_t{0}, tok, int64_t{0}, int64_t{0}, now, "", p.secret, p.seq);
}

/// Start or continue probing candidate path (ip, port): reuse challenge on same candidate, else mint fresh token.
[[nodiscard]] QPath path_start_probe(QPath p, std::string ip, int64_t port, int64_t rx, int64_t now) {
  if (al_equal(ip, p.ip) && (port == p.port) && (al_len(p.challenge) > int64_t{0})) {
    return path_add_rx(p, rx);
  } else {
    const auto nt = path_next_token(p, ip, port);
    return make_qpath(
      ip,
      port,
      al_tail(nt),
      rx,
      int64_t{0},
      now,
      "",
      al_head(nt).secret,
      al_head(nt).seq
    );
  }
}

/// True when sending n bytes to the unvalidated candidate path respects the 3x anti-amplification limit.
[[nodiscard]] bool path_amp_ok(QPath p, int64_t n) {
  return ((n >= int64_t{0}) &&
    (w::fx_sat_add(w::imax(int64_t{0}, p.tx), n) <= w::fx_sat_mul_pos(int64_t{3}, w::imax(int64_t{0}, p.rx))));
}

/// Credit n received bytes on the candidate path (clamped non-negative, saturating at 2^60 - 1).
[[nodiscard]] QPath path_add_rx(QPath p, int64_t n) {
  return qpath_with_rx(p, w::fx_sat_add(w::imax(int64_t{0}, p.rx), w::imax(int64_t{0}, n)));
}

/// Debit n transmitted bytes on the candidate path (clamped non-negative, saturating at 2^60 - 1).
[[nodiscard]] QPath path_add_tx(QPath p, int64_t n) {
  return qpath_with_tx(p, w::fx_sat_add(w::imax(int64_t{0}, p.tx), w::imax(int64_t{0}, n)));
}

/// Binary search for floor(cbrt(n)) over [lo, hi] with hi <= 1048575 so mid^3 stays below 2^60.
// local
[[nodiscard]] int64_t icbrt_loop(int64_t n, int64_t lo, int64_t hi) {
  if (lo > hi) {
    return hi;
  } else {
    const auto mid = al_shr(al_fx_add(lo, hi), int64_t{1});
    const auto cube = al_fx_mul(al_fx_mul(mid, mid), mid);
    if (cube == n) {
      return mid;
    } else if (cube < n) {
      return icbrt_loop(n, al_fx_add(mid, int64_t{1}), hi);
    } else {
      return icbrt_loop(n, lo, al_fx_sub(mid, int64_t{1}));
    }
  }
}

/// Exact integer floor cube root for non-negative fixnums.
[[nodiscard]] int64_t icbrt(int64_t n) {
  if (n <= int64_t{0}) {
    return int64_t{0};
  } else if (n <= int64_t{1}) {
    return int64_t{1};
  } else {
    return icbrt_loop(n, int64_t{1}, w::imin(n, int64_t{1048575}));
  }
}

/// RFC 9438 Section 4.1 inflection time K in milliseconds: cbrt((W_max / SMSS) * (1 - beta) / C) * 1000
/// = cbrt(W_max * 625000) for SMSS = 1200, beta = 0.7, C = 0.4.
[[nodiscard]] int64_t cubic_k_ms(int64_t w_max) {
  if (w_max <= int64_t{0}) {
    return int64_t{0};
  } else {
    return icbrt(al_fx_mul(w::imin(w_max, int64_t{1000000000}), int64_t{625000}));
  }
}

/// RFC 9438 Section 4.1 W_cubic(t) in bytes at elapsed time t-ms (ms) for origin w-max and K = k-ms.
/// W_cubic(t) = W_max + 0.4 * 1200 * ((t - K) / 1000)^3 = W_max + (480 * (t - K)^3) / 10^9.
[[nodiscard]] int64_t cubic_w_cubic(int64_t w_max, int64_t k_ms, int64_t t_ms) {
  const auto raw = w::fx_sat_sub(t_ms, k_ms);
  const auto d = w::imax(int64_t{-100000}, w::imin(int64_t{100000}, raw));
  const auto delta = al_if(((d >= int64_t{-10000}) && (d <= int64_t{10000})), [&]() { return al_fx_div(al_fx_mul(al_fx_mul(al_fx_mul(d, d), d), int64_t{480}), int64_t{1000000000}); }, [&]() { return al_fx_div(al_fx_mul(al_fx_mul(al_fx_div(al_fx_mul(d, d), int64_t{1000}), d), int64_t{480}), int64_t{1000000}); });
  return w::imax(int64_t{2400}, w::fx_sat_add(w_max, delta));
}

/// Fresh RFC 9438 CUBIC congestion state (10-packet initial window = 12000 B, 333 ms initial SRTT).
[[nodiscard]] w::Qcong cubic_new_cong() {
  return w::make_qcong(
    int64_t{12000},
    int64_t{1000000000000LL},
    int64_t{0},
    int64_t{0},
    int64_t{333000000},
    int64_t{166000000},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{12000},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0}
  );
}

/// RFC 9000 Section 9.4: reset congestion controller and RTT estimator when peer IP changes;
/// preserve state across port-only NAT rebinding.
[[nodiscard]] w::Qcong cubic_on_path_change(w::Qcong cc, std::string old_ip, std::string new_ip) {
  if (al_equal(old_ip, new_ip)) {
    return cc;
  } else {
    return cubic_new_cong();
  }
}

/// Update RFC 9002 RTT estimates and HyStart++ (RFC 9406) slow-start delay detector.
[[nodiscard]] w::Qcong cubic_rtt_update(w::Qcong cc, int64_t sample) {
  const auto s = w::imax(sample, int64_t{1000});
  const auto cc1 = w::rtt_update(cc, s);
  const auto mr0 = w::qcong_min_rtt(cc1);
  const auto mr = al_if(((mr0 <= int64_t{0}) || (s < mr0)), [&]() { return s; }, [&]() { return mr0; });
  const auto cc2 = w::qcong_with_min_rtt(cc1, mr);
  if ((w::qcong_cwnd(cc2) >= w::qcong_ssthresh(cc2)) || (w::qcong_cwnd(cc2) < int64_t{19200})) {
    return cc2;
  } else {
    const auto cm0 = w::qcong_curr_rtt_min(cc2);
    const auto cm = al_if(((cm0 <= int64_t{0}) || (s < cm0)), [&]() { return s; }, [&]() { return cm0; });
    const auto n = al_fx_add(w::qcong_rtt_samples(cc2), int64_t{1});
    if (n < int64_t{8}) {
      return w::qcong_with_rtt_samples(w::qcong_with_curr_rtt_min(cc2, cm), n);
    } else {
      const auto thresh = w::imax(int64_t{4000000}, w::imin(int64_t{16000000}, al_fx_div(mr, int64_t{8})));
      const auto spike = (cm >= w::fx_sat_add(mr, thresh));
      const auto css = w::qcong_css_rounds(cc2);
      const auto cc3 = w::qcong_with_rtt_samples(w::qcong_with_curr_rtt_min(cc2, int64_t{0}), int64_t{0});
      if (al_truthy(spike) && (css == int64_t{0})) {
        return w::qcong_with_css_rounds(cc3, int64_t{5});
      } else if (al_truthy(spike) && (css == int64_t{1})) {
        return w::qcong_with_css_rounds(w::qcong_with_ssthresh(cc3, w::qcong_cwnd(cc3)), int64_t{0});
      } else if (css > int64_t{0}) {
        return w::qcong_with_css_rounds(cc3, al_fx_sub(css, int64_t{1}));
      } else {
        return cc3;
      }
    }
  }
}

/// Overflow-free floor((acked * 10800) / (17 * cw-safe)) for Reno-friendly W_est increment.
// local
[[nodiscard]] int64_t cubic_west_inc(int64_t acked, int64_t cw_safe) {
  if ((acked <= int64_t{100000000000000LL}) && (cw_safe <= int64_t{67818912035696880LL})) {
    return al_fx_div(al_fx_mul(acked, int64_t{10800}), al_fx_mul(int64_t{17}, cw_safe));
  } else {
    return al_fx_div(w::fx_sat_mul_pos(al_fx_div(acked, int64_t{17}), int64_t{10800}), cw_safe);
  }
}

/// Overflow-free floor((diff * acked) / cw-safe) with diff > 0, acked >= 0, cw-safe >= 1200.
// local
[[nodiscard]] int64_t cubic_scale_div(int64_t diff, int64_t acked, int64_t cw_safe) {
  if (acked <= int64_t{0}) {
    return int64_t{0};
  } else if (diff <= al_fx_div(int64_t{1152921504606846975LL}, acked)) {
    return al_fx_div(al_fx_mul(diff, acked), cw_safe);
  } else if (acked >= cw_safe) {
    return w::fx_sat_add(
      w::fx_sat_mul_pos(al_fx_div(acked, cw_safe), diff),
      al_fx_div(w::fx_sat_mul_pos(al_mod(acked, cw_safe), al_shr(diff, int64_t{30})), w::imax(int64_t{1}, al_shr(cw_safe, int64_t{30})))
    );
  } else {
    return al_fx_div(w::fx_sat_mul_pos(al_shr(diff, int64_t{30}), acked), w::imax(int64_t{1}, al_shr(cw_safe, int64_t{30})));
  }
}

/// Exact overflow-free floor((cw * num) / den) for small positive den (10 or 20) up to 2^60 - 1.
// local
[[nodiscard]] int64_t cubic_mul_ratio(int64_t cw, int64_t num, int64_t den) {
  const auto c = w::imax(int64_t{0}, cw);
  return al_fx_add(al_fx_mul(al_fx_div(c, den), num), al_fx_div(al_fx_mul(al_mod(c, den), num), den));
}

/// CUBIC congestion avoidance step on one acknowledged packet of size acked at timestamp now (ns).
// local
[[nodiscard]] w::Qcong cubic_ca_ack(w::Qcong cc, int64_t acked, int64_t now) {
  const auto cw = w::imax(int64_t{0}, w::qcong_cwnd(cc));
  const auto ap = w::imax(int64_t{0}, acked);
  const auto ep0 = w::qcong_epoch_start(cc);
  const auto cc1 = [&]() -> AlVal {
    if (ep0 > int64_t{0}) {
      return cc;
    } else {
      const auto wm = w::qcong_w_max(cc);
      const auto orig = al_if((cw < wm), [&]() { return wm; }, [&]() { return cw; });
      const auto kms = al_if((cw < wm), [&]() { return cubic_k_ms(wm); }, [&]() { return int64_t{0}; });
      return w::qcong_with_w_est(
        w::qcong_with_k_ms(
          w::qcong_with_origin_point(
            w::qcong_with_epoch_start(cc, w::imax(int64_t{1}, now)),
            orig
          ),
          kms
        ),
        cw
      );
    }
  }();
  const auto t_ms = w::imax(
    int64_t{0},
    al_fx_div(w::fx_sat_sub(now, w::qcong_epoch_start(cc1)), int64_t{1000000})
  );
  const auto rtt_ms = w::imax(
    int64_t{1},
    al_fx_div(w::imax(int64_t{0}, w::qcong_srtt(cc1)), int64_t{1000000})
  );
  const auto wt = cubic_w_cubic(
    w::qcong_origin_point(cc1),
    w::qcong_k_ms(cc1),
    w::fx_sat_add(t_ms, rtt_ms)
  );
  const auto cw_safe = w::imax(int64_t{1200}, cw);
  const auto west = w::fx_sat_add(w::qcong_w_est(cc1), w::imax(int64_t{1}, cubic_west_inc(ap, cw_safe)));
  const auto cap15 = w::fx_sat_add(cw, al_fx_div(cw, int64_t{2}));
  const auto target = w::imin(cap15, w::imax(wt, west));
  const auto inc = [&]() -> AlVal {
    if (target > cw) {
      return w::imax(int64_t{1}, cubic_scale_div(al_fx_sub(target, cw), ap, cw_safe));
    } else {
      return w::imax(
        int64_t{1},
        al_if((ap <= al_fx_div(int64_t{1152921504606846975LL}, int64_t{12})), [&]() { return al_fx_div(al_fx_mul(ap, int64_t{12}), cw_safe); }, [&]() { return w::fx_sat_mul_pos(int64_t{12}, al_fx_div(ap, cw_safe)); })
      );
    }
  }();
  return w::qcong_with_w_est(w::qcong_with_cwnd(cc1, w::fx_sat_add(cw, inc)), west);
}

/// RFC 9438 CUBIC window growth for one acknowledged packet at timestamp now (ns).
template <typename F = AlVal>
[[nodiscard]] w::Qcong cubic_on_ack(w::Qcong cc, w::Qsent<F> p, int64_t now) {
  const auto sz = w::imax(int64_t{0}, w::qsent_size(p));
  const auto bif = w::qcong_with_bif(cc, w::imax(int64_t{0}, w::fx_sat_sub(w::qcong_bif(cc), sz)));
  if (w::qsent_time(p) <= w::qcong_recovery(cc)) {
    return bif;
  } else if (w::qcong_cwnd(cc) < w::qcong_ssthresh(cc)) {
    const auto grow = al_if((w::qcong_css_rounds(cc) > int64_t{0}), [&]() { return w::imax(int64_t{1}, al_shr(sz, int64_t{2})); }, [&]() { return sz; });
    return w::qcong_with_cwnd(bif, w::fx_sat_add(w::imax(int64_t{0}, w::qcong_cwnd(cc)), grow));
  } else {
    return cubic_ca_ack(bif, sz, now);
  }
}

/// RFC 9438 Section 4.6/4.7 CUBIC congestion event: multiplicative decrease beta = 0.7 with fast convergence.
[[nodiscard]] w::Qcong cubic_on_loss(w::Qcong cc, int64_t sent_time, int64_t now) {
  if (sent_time <= w::qcong_recovery(cc)) {
    return cc;
  } else {
    const auto cw = w::imax(int64_t{0}, w::qcong_cwnd(cc));
    const auto wlast = w::qcong_w_last_max(cc);
    const auto wmax = al_if((cw < wlast), [&]() { return cubic_mul_ratio(cw, int64_t{17}, int64_t{20}); }, [&]() { return cw; });
    const auto ncw = w::imax(int64_t{2400}, cubic_mul_ratio(cw, int64_t{7}, int64_t{10}));
    return w::qcong_with_css_rounds(
      w::qcong_with_epoch_start(
        w::qcong_with_w_last_max(
          w::qcong_with_w_max(
            w::qcong_with_cwnd(w::qcong_with_ssthresh(w::qcong_with_recovery(cc, now), ncw), ncw),
            wmax
          ),
          cw
        ),
        int64_t{0}
      ),
      int64_t{0}
    );
  }
}

/// Paced burst cap (in packets) for a single 1-RTT flush based on available congestion window.
[[nodiscard]] int64_t cubic_burst_cap(w::Qcong cc) {
  if (w::qcong_probes(cc) > int64_t{0}) {
    return int64_t{2};
  } else {
    const auto avail = w::imax(int64_t{0}, w::fx_sat_sub(w::qcong_cwnd(cc), w::qcong_bif(cc)));
    if (avail >= int64_t{38400}) {
      return int64_t{32};
    } else {
      return w::imax(int64_t{1}, al_fx_div(al_fx_add(avail, int64_t{1199}), int64_t{1200}));
    }
  }
}

/// Initial CID pool seeded with the connection's initial local SCID at sequence number 0.
[[nodiscard]] QCids cids_init(std::string scid) {
  return make_qcids(
    int64_t{0},
    int64_t{0},
    nullptr,
    al_list(make_qlocalcid(int64_t{0}, scid)),
    int64_t{0},
    nullptr,
    nullptr
  );
}

/// True when cid matches any currently active local CID in xs.
// local
[[nodiscard]] bool local_has_loop(std::vector<QLocalCid> xs, std::string cid) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_equal(al_head(xs).cid, cid)) {
    return true;
  } else {
    return local_has_loop(al_tail(xs), cid);
  }
}

/// True when cid is an active local Connection ID for this connection.
[[nodiscard]] bool cids_has_local(QCids cs, std::string cid) {
  return local_has_loop(cs.local, cid);
}

/// Extract the raw byte strings of all active local CIDs.
// local
[[nodiscard]] std::vector<std::string> local_cids_loop(std::vector<QLocalCid> xs, std::vector<std::string> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    return local_cids_loop(al_tail(xs), al_cons(al_head(xs).cid, acc));
  }
}

/// List of all active local CID strings (for endpoint cleanup on close).
[[nodiscard]] std::vector<std::string> cids_local_list(QCids cs) {
  return local_cids_loop(cs.local, {});
}

/// Mint rem fresh 8-byte CSPRNG-derived local CIDs and 16-byte stateless reset tokens starting at seq.
// local
[[nodiscard]] std::pair<std::vector<QLocalCid>, std::pair<std::vector<std::string>, std::vector<std::pair<int64_t, std::pair<std::string, std::string>>>>> issue_local_loop(std::string secret, int64_t seq, int64_t rem, std::vector<QLocalCid> loc, std::vector<std::string> reg, std::vector<std::pair<int64_t, std::pair<std::string, std::string>>> out) {
  if (rem <= int64_t{0}) {
    return std::pair<std::vector<QLocalCid>, std::pair<std::vector<std::string>, std::vector<std::pair<int64_t, std::pair<std::string, std::string>>>>>{loc, al_cons(reg, al_reverse(out))};
  } else {
    const auto cid = al_sub(al_sha256(al_cat(secret, "cid-id:", al_str(seq))), int64_t{0}, int64_t{8});
    const auto tok = al_sub(al_sha256(al_cat(secret, "cid-rst:", al_str(seq))), int64_t{0}, int64_t{16});
    return issue_local_loop(
      secret,
      al_fx_add(seq, int64_t{1}),
      al_fx_sub(rem, int64_t{1}),
      al_append(loc, al_list(make_qlocalcid(seq, cid))),
      al_cons(cid, reg),
      al_cons(al_cons(seq, al_cons(cid, tok)), out)
    );
  }
}

/// Issue count spare local CIDs, recording them in local and ep-reg and returning (cs . ((seq . (cid . tok)) ...)).
[[nodiscard]] std::pair<QCids, std::vector<std::pair<int64_t, std::pair<std::string, std::string>>>> cids_issue_local(QCids cs, std::string secret, int64_t count) {
  if (count <= int64_t{0}) {
    return std::pair<QCids, std::vector<std::pair<int64_t, std::pair<std::string, std::string>>>>{cs, nullptr};
  } else {
    const auto start = al_fx_add(cs.local_max, int64_t{1});
    const auto r = issue_local_loop(secret, start, count, cs.local, cs.ep_reg, {});
    const auto cs1 = make_qcids(
      cs.active_seq,
      cs.retire_hi,
      cs.peer,
      al_head(r),
      al_fx_add(cs.local_max, count),
      al_head(al_tail(r)),
      cs.ep_unreg
    );
    return std::pair<QCids, std::vector<std::pair<int64_t, std::pair<std::string, std::string>>>>{cs1, al_tail(al_tail(r))};
  }
}

/// Remove local CID with sequence number seq, returning (remaining-reversed . retired-cid-or-empty).
// local
[[nodiscard]] std::pair<std::vector<QLocalCid>, std::string> drop_local_seq(std::vector<QLocalCid> xs, int64_t seq, std::vector<QLocalCid> acc, std::string found) {
  if (al_list_empty(xs)) {
    return std::pair<std::vector<QLocalCid>, std::string>{al_reverse(acc), found};
  } else if (al_head(xs).seq == seq) {
    return drop_local_seq(al_tail(xs), seq, acc, al_head(xs).cid);
  } else {
    return drop_local_seq(al_tail(xs), seq, al_cons(al_head(xs), acc), found);
  }
}

/// Handle RETIRE_CONNECTION_ID(seq): status 1 = PROTOCOL_VIOLATION (unknown seq), 0 = ok (unregisters retired CID).
[[nodiscard]] std::pair<QCids, int64_t> cids_retire_local(QCids cs, int64_t seq) {
  if ((seq < int64_t{0}) || (seq > cs.local_max)) {
    return std::pair<QCids, int64_t>{cs, int64_t{1}};
  } else if (al_len(cs.local) <= int64_t{1}) {
    return std::pair<QCids, int64_t>{cs, int64_t{0}};
  } else {
    const auto r = drop_local_seq(cs.local, seq, {}, "");
    const auto rcid = al_tail(r);
    if (al_len(rcid) == int64_t{0}) {
      return std::pair<QCids, int64_t>{cs, int64_t{0}};
    } else {
      return std::pair<QCids, int64_t>{make_qcids(
        cs.active_seq,
        cs.retire_hi,
        cs.peer,
        al_head(r),
        cs.local_max,
        cs.ep_reg,
        al_cons(rcid, cs.ep_unreg)
      ), int64_t{0}};
    }
  }
}

/// Clear pending endpoint registration/unregistration queues after flushing them to the endpoint actor.
[[nodiscard]] QCids cids_clear_ep(QCids cs) {
  return make_qcids(
    cs.active_seq,
    cs.retire_hi,
    cs.peer,
    cs.local,
    cs.local_max,
    nullptr,
    nullptr
  );
}

/// True when peer CID sequence number seq is already stored in xs.
// local
[[nodiscard]] bool peer_has_seq(std::vector<QPeerCid> xs, int64_t seq) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_head(xs).seq == seq) {
    return true;
  } else {
    return peer_has_seq(al_tail(xs), seq);
  }
}

/// Drop peer CIDs with seq < rhi, returning (kept . retired-seqs).
// local
[[nodiscard]] std::pair<std::vector<QPeerCid>, std::vector<int64_t>> peer_retire_below(std::vector<QPeerCid> xs, int64_t rhi, std::vector<QPeerCid> kept, std::vector<int64_t> rseqs) {
  if (al_list_empty(xs)) {
    return std::pair<std::vector<QPeerCid>, std::vector<int64_t>>{al_reverse(kept), al_reverse(rseqs)};
  } else {
    const auto e = al_head(xs);
    if (e.seq < rhi) {
      return peer_retire_below(al_tail(xs), rhi, kept, al_cons(e.seq, rseqs));
    } else {
      return peer_retire_below(al_tail(xs), rhi, al_cons(e, kept), rseqs);
    }
  }
}

/// Record a validated peer NEW_CONNECTION_ID(seq, ret, cid, tok), enforcing retire_prior_to and 8-entry cap.
/// Sequence numbers already below the prior retire_prior_to watermark are ignored (no duplicate retires).
/// Returns (updated-cs . (active-dcid . retire-seqs-to-send)).
[[nodiscard]] std::pair<QCids, std::pair<std::string, std::vector<int64_t>>> cids_on_peer_new(QCids cs, std::string cur_dcid, int64_t seq, int64_t ret, std::string cid, std::string tok) {
  const auto old_rhi = cs.retire_hi;
  const auto rhi = w::imax(old_rhi, ret);
  const auto aseq = cs.active_seq;
  if (seq < old_rhi) {
    return std::pair<QCids, std::pair<std::string, std::vector<int64_t>>>{cs, al_cons(cur_dcid, nullptr)};
  } else if (seq < rhi) {
    return std::pair<QCids, std::pair<std::string, std::vector<int64_t>>>{cs, al_cons(cur_dcid, al_if((seq == aseq), [&]() { return nullptr; }, [&]() { return al_list(seq); }))};
  } else {
    const auto pr = peer_retire_below(cs.peer, rhi, {}, {});
    const auto kept = al_head(pr);
    const auto rseqs = al_tail(pr);
    const auto add = ((!(seq == aseq)) && (!(peer_has_seq(kept, seq))) && (al_len(kept) < int64_t{8}));
    const auto kept2 = al_if(al_truthy(add), [&]() { return al_append(kept, al_list(make_qpeercid(seq, cid, tok))); }, [&]() { return kept; });
    if ((aseq < rhi) && (!al_is_null(kept2))) {
      const auto nxt = al_head(kept2);
      return std::pair<QCids, std::pair<std::string, std::vector<int64_t>>>{make_qcids(nxt.seq, rhi, al_tail(kept2), cs.local, cs.local_max, cs.ep_reg, cs.ep_unreg), al_cons(nxt.cid, al_cons(aseq, rseqs))};
    } else {
      return std::pair<QCids, std::pair<std::string, std::vector<int64_t>>>{make_qcids(aseq, rhi, kept2, cs.local, cs.local_max, cs.ep_reg, cs.ep_unreg), al_cons(cur_dcid, rseqs)};
    }
  }
}

/// Pop the next unused spare peer CID for active migration (RFC 9000 Section 9.5), returning
/// (updated-cs . (old-active-seq . new-dcid)), or nil when no unused peer CID is available.
[[nodiscard]] std::optional<std::pair<QCids, std::pair<int64_t, std::string>>> cids_pop_peer(QCids cs) {
  const auto ps = cs.peer;
  if (al_is_null(ps)) {
    return std::nullopt;
  } else {
    const auto nxt = al_head(ps);
    const auto old_seq = cs.active_seq;
    const auto cs1 = make_qcids(
      nxt.seq,
      cs.retire_hi,
      al_tail(ps),
      cs.local,
      cs.local_max,
      cs.ep_reg,
      cs.ep_unreg
    );
    return al_cons(cs1, al_cons(old_seq, nxt.cid));
  }
}

}  // namespace acr_quic_cc

