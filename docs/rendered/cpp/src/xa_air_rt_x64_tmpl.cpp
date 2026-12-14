// [Alien pure view (cpp) | 66 fns, 0 structs | 0 effectful]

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

using AlMap = std::unordered_map<AlVal, AlVal>;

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
template <typename T> inline int64_t al_int(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) return static_cast<int64_t>(x);
  else if constexpr (std::is_floating_point_v<D>) return static_cast<int64_t>(x);
  else if constexpr (std::is_same_v<D, std::string>) return x.empty() ? int64_t{0} : static_cast<int64_t>(std::stoll(x));
  else if constexpr (std::is_same_v<D, AlVal>) return x.is_str() ? (x.sv.empty() ? int64_t{0} : static_cast<int64_t>(std::stoll(x.sv))) : static_cast<int64_t>(x);
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_int(*x) : 0;
  else { (void)x; return 0; }
}
template <typename T> inline double al_f64(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_arithmetic_v<D> && !std::is_same_v<D, bool>) return static_cast<double>(x);
  else if constexpr (std::is_same_v<D, AlVal>) return static_cast<double>(x);
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_f64(*x) : 0.0;
  else { (void)x; return 0.0; }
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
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
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }

[[nodiscard]] AlVal xa_air_m4b_tmpl_start_deps(auto index, auto start, auto wl);

/// Abort an air-m4b compile on a malformed template table instead of linking wrong code.
[[nodiscard]] AlVal xa_air_m4b_tmpl_corrupt() {
  throw std::runtime_error(al_str("Corrupt AIR M4b x86-64 runtime template table (run make templates)"));
}

/// Map a byte to its 6-bit table value, or 64 when it is not a table character.
[[nodiscard]] AlVal xa_air_m4b_tmpl_b64_val(auto c) {
  if ((c >= int64_t{65}) && (c <= int64_t{90})) {
    return al_fx_sub(c, int64_t{65});
  } else if ((c >= int64_t{97}) && (c <= int64_t{122})) {
    return al_fx_sub(c, int64_t{71});
  } else if ((c >= int64_t{48}) && (c <= int64_t{57})) {
    return al_fx_add(c, int64_t{4});
  } else if (c == int64_t{43}) {
    return int64_t{62};
  } else if (c == int64_t{47}) {
    return int64_t{63};
  } else {
    return int64_t{64};
  }
}

/// Build the 256-byte lookup string that maps every byte to its table value (64 for non-table bytes).
[[nodiscard]] AlVal xa_air_m4b_tmpl_lut(auto c, auto acc) {
  if (c < int64_t{0}) {
    return al_bytes_concat(acc);
  } else {
    return xa_air_m4b_tmpl_lut(
      al_fx_sub(c, int64_t{1}),
      al_cons(al_bytes_byte(xa_air_m4b_tmpl_b64_val(c)), acc)
    );
  }
}

/// Look up the 6-bit value of the table character at offset i; a non-table byte means the table is corrupt.
[[nodiscard]] AlVal xa_air_m4b_tmpl_ch(auto lut, auto s, auto i) {
  const auto v = al_at(lut, al_at(s, i));
  if (v > int64_t{63}) {
    return xa_air_m4b_tmpl_corrupt();
  } else {
    return v;
  }
}

/// Read the two-character little-endian dictionary or pool index at offset i.
[[nodiscard]] AlVal xa_air_m4b_tmpl_idx(auto lut, auto s, auto i) {
  return (xa_air_m4b_tmpl_ch(lut, s, i) | al_shl(xa_air_m4b_tmpl_ch(lut, s, al_fx_add(i, int64_t{1})), int64_t{6}));
}

/// Accumulate the decimal digits of [i, j); a non-digit byte means the table is corrupt.
[[nodiscard]] AlVal xa_air_m4b_tmpl_num_loop(auto s, auto i, auto j, auto acc) {
  if (i >= j) {
    return acc;
  } else {
    const auto d = al_fx_sub(al_at(s, i), int64_t{48});
    if ((d >= int64_t{0}) && (d <= int64_t{9})) {
      return xa_air_m4b_tmpl_num_loop(
        s,
        al_fx_add(i, int64_t{1}),
        j,
        al_fx_add(al_fx_mul(acc, int64_t{10}), d)
      );
    } else {
      return xa_air_m4b_tmpl_corrupt();
    }
  }
}

/// Parse the non-empty unsigned decimal number occupying [i, j).
[[nodiscard]] AlVal xa_air_m4b_tmpl_num(auto s, auto i, auto j) {
  if (i < j) {
    return xa_air_m4b_tmpl_num_loop(s, i, j, int64_t{0});
  } else {
    return xa_air_m4b_tmpl_corrupt();
  }
}

/// Test whether [i, j) holds only decimal digits.
[[nodiscard]] AlVal xa_air_m4b_tmpl_digits_p(auto s, auto i, auto j) {
  if (i >= j) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_at(s, i);
    return ((c >= int64_t{48}) && (c <= int64_t{57}));
  }())) {
    return xa_air_m4b_tmpl_digits_p(s, al_fx_add(i, int64_t{1}), j);
  } else {
    return nullptr;
  }
}

/// Parse the signed decimal 64-bit data word in [i, j) (at most 19 digits); its value may exceed the fixnum range.
[[nodiscard]] AlVal xa_air_m4b_tmpl_int(auto s, auto i, auto j) {
  const auto d = al_if(((i < j) && (al_at(s, i) == int64_t{45})), [&]() { return al_fx_add(i, int64_t{1}); }, [&]() { return i; });
  if ((d < j) &&
    (al_fx_sub(j, d) <= int64_t{19}) &&
    al_truthy(xa_air_m4b_tmpl_digits_p(s, d, j))) {
    return al_int(al_sub(s, i, j));
  } else {
    return xa_air_m4b_tmpl_corrupt();
  }
}

/// Return the end of the space-delimited token starting at i, bounded by the end of its line.
[[nodiscard]] AlVal xa_air_m4b_tmpl_tok_end(auto s, auto i, auto end) {
  const auto sp = al_string_find(s, " ", i);
  if ((sp < int64_t{0}) || (sp > end)) {
    return end;
  } else {
    return sp;
  }
}

/// Decode eight table characters at i into one 48-bit little-endian value (six code bytes); the values are checked
/// together, since any non-table byte maps to 64 or more.
[[nodiscard]] AlVal xa_air_m4b_tmpl_w48(auto lut, auto s, auto i) {
  const auto v0 = al_at(lut, al_at(s, i));
  const auto v1 = al_at(lut, al_at(s, al_fx_add(i, int64_t{1})));
  const auto v2 = al_at(lut, al_at(s, al_fx_add(i, int64_t{2})));
  const auto v3 = al_at(lut, al_at(s, al_fx_add(i, int64_t{3})));
  const auto v4 = al_at(lut, al_at(s, al_fx_add(i, int64_t{4})));
  const auto v5 = al_at(lut, al_at(s, al_fx_add(i, int64_t{5})));
  const auto v6 = al_at(lut, al_at(s, al_fx_add(i, int64_t{6})));
  const auto v7 = al_at(lut, al_at(s, al_fx_add(i, int64_t{7})));
  if ((v0 | (v1 | (v2 | (v3 | (v4 | (v5 | (v6 | v7))))))) > int64_t{63}) {
    return xa_air_m4b_tmpl_corrupt();
  } else {
    return (v0 | (al_shl(v1, int64_t{6}) | (al_shl(v2, int64_t{12}) | (al_shl(v3, int64_t{18}) | (al_shl(v4, int64_t{24}) | (al_shl(v5, int64_t{30}) | (al_shl(v6, int64_t{36}) | al_shl(v7, int64_t{42}))))))));
  }
}

/// Accumulate the characters of a final partial group [i, j) little-endian, starting at bit `shift`.
[[nodiscard]] AlVal xa_air_m4b_tmpl_wpart(auto lut, auto s, auto i, auto j, auto shift, auto acc) {
  if (i >= j) {
    return acc;
  } else {
    return xa_air_m4b_tmpl_wpart(
      lut,
      s,
      al_fx_add(i, int64_t{1}),
      j,
      al_fx_add(shift, int64_t{6}),
      (acc | al_shl(xa_air_m4b_tmpl_ch(lut, s, i), shift))
    );
  }
}

/// Return the number of bytes held by the code run [i, j).
[[nodiscard]] AlVal xa_air_m4b_tmpl_run_len(auto i, auto j) {
  return al_shr(al_fx_mul(al_fx_sub(j, i), int64_t{3}), int64_t{2});
}

/// Decode the code run [i, j) onto a reversed chunk accumulator as packed words of six bytes (fewer for the tail),
/// rejecting impossible tail lengths and non-canonical padding bits.
[[nodiscard]] AlVal xa_air_m4b_tmpl_run(auto lut, auto s, auto i, auto j, auto acc) {
  if (al_fx_add(i, int64_t{8}) <= j) {
    return xa_air_m4b_tmpl_run(
      lut,
      s,
      al_fx_add(i, int64_t{8}),
      j,
      al_cons((int64_t{432345564227567616LL} | xa_air_m4b_tmpl_w48(lut, s, i)), acc)
    );
  } else {
    const auto nc = al_fx_sub(j, i);
    if (nc == int64_t{0}) {
      return acc;
    } else {
      const auto nb = al_shr(al_fx_mul(nc, int64_t{3}), int64_t{2});
      const auto w = xa_air_m4b_tmpl_wpart(lut, s, i, j, int64_t{0}, int64_t{0});
      if ((nb == al_shr(al_fx_mul(al_fx_sub(nc, int64_t{1}), int64_t{3}), int64_t{2})) ||
        (w >= al_shl(int64_t{1}, al_fx_mul(nb, int64_t{8})))) {
        return xa_air_m4b_tmpl_corrupt();
      } else {
        return al_cons((al_shl(nb, int64_t{56}) | w), acc);
      }
    }
  }
}

/// Decode the table characters [i, j) into a byte string.
[[nodiscard]] AlVal xa_air_m4b_tmpl_bytes(auto lut, auto s, auto i, auto j) {
  return xa_chunks_to_bytes(al_reverse(xa_air_m4b_tmpl_run(lut, s, i, j, nullptr)));
}

/// Collect the space-separated words of [i, end) in order.
[[nodiscard]] AlVal xa_air_m4b_tmpl_words(auto s, auto i, auto end, auto acc) {
  if (i >= end) {
    return al_reverse(acc);
  } else {
    const auto j = xa_air_m4b_tmpl_tok_end(s, i, end);
    return xa_air_m4b_tmpl_words(s, al_fx_add(j, int64_t{1}), end, al_cons(al_sub(s, i, j), acc));
  }
}

/// Decode reusable pool pieces once before workers link records, storing packed words in forward order.
[[nodiscard]] AlVal xa_air_m4b_tmpl_pieces(auto lut, auto s, auto i, auto end, auto acc) {
  if (i >= end) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto j = xa_air_m4b_tmpl_tok_end(s, i, end);
    const auto words = al_reverse(xa_air_m4b_tmpl_run(lut, s, i, j, nullptr));
    return xa_air_m4b_tmpl_pieces(
      lut,
      s,
      al_fx_add(j, int64_t{1}),
      end,
      al_cons(al_cons(xa_air_m4b_tmpl_run_len(i, j), words), acc)
    );
  }
}

/// Map each routine name to the start of its record (after the * of an -O2 variant line): the record's byte offset
/// shifted up by 4 bits with the shard number below it, so one map hit locates both. Returns (o1 . o2) maps.
[[nodiscard]] AlVal xa_air_m4b_tmpl_records(auto lut, auto s, auto i, auto n, auto dict, auto shard, auto acc, auto acc2) {
  if (i >= n) {
    return al_cons(acc, acc2);
  } else {
    const auto eol = al_string_find(s, "\n", i);
    const auto o2 = (al_at(s, i) == int64_t{42});
    const auto st = al_if(al_truthy(o2), [&]() { return al_fx_add(i, int64_t{1}); }, [&]() { return i; });
    if (eol < al_fx_add(st, int64_t{3})) {
      return xa_air_m4b_tmpl_corrupt();
    } else {
      const auto name = al_at(dict, xa_air_m4b_tmpl_idx(lut, s, st));
      const auto start = al_fx_add(al_shl(st, int64_t{4}), shard);
      if (al_truthy(o2)) {
        return xa_air_m4b_tmpl_records(
          lut,
          s,
          al_fx_add(eol, int64_t{1}),
          n,
          dict,
          shard,
          acc,
          xa_sb_put(name, start, acc2)
        );
      } else {
        return xa_air_m4b_tmpl_records(
          lut,
          s,
          al_fx_add(eol, int64_t{1}),
          n,
          dict,
          shard,
          xa_sb_put(name, start, acc),
          acc2
        );
      }
    }
  }
}

/// Return how many shards a record start can address, so adding one past the limit fails closed instead of aliasing.
[[nodiscard]] AlVal xa_air_m4b_tmpl_max_shards() {
  return int64_t{16};
}

/// Return the offset of the optional link line at line offset i (its first byte is =), or -1 when records start there.
[[nodiscard]] AlVal xa_air_m4b_tmpl_link_at(auto s, auto i, auto n) {
  if ((i < n) && (al_at(s, i) == int64_t{61})) {
    return i;
  } else {
    return int64_t{-1};
  }
}

/// Read the optional feature-precondition lines between link metadata and machine records (public: the MIR
/// emitter in src/xa_comp_mod_mir.aln reads them too, so a per-module XAO build must link it).
[[nodiscard]] AlVal xa_air_m4b_tmpl_read_fpre(auto text, auto i, auto n, auto p) {
  if ((i >= n) || (!(al_string_eq_at(text, i, "(fpre ")))) {
    return al_cons(i, p);
  } else {
    const auto start = al_fx_add(i, int64_t{6});
    const auto e = al_string_find(text, " ", start);
    const auto eol = al_string_find(text, "\n", start);
    const auto name = al_if((e > start), [&]() { return al_sub(text, start, e); }, [&]() { return ""; });
    if (al_equal(name, "") ||
      (!(eol == al_fx_add(e, int64_t{10}))) ||
      (!(al_string_eq_at(text, e, " avx2-fma)"))) ||
      al_truthy(xa_sb_get_val(name, p))) {
      return xa_air_m4b_tmpl_corrupt();
    } else {
      return xa_air_m4b_tmpl_read_fpre(text, al_fx_add(eol, int64_t{1}), n, xa_sb_put(name, true, p));
    }
  }
}

/// Parse the shard sub-index and extend the shared record and feature-precondition name maps.
[[nodiscard]] AlVal xa_air_m4b_tmpl_shard(auto lut, auto text, auto shard, auto o1, auto o2, auto fpre) {
  const auto n = al_len(text);
  if (n == int64_t{0}) {
    return al_list(
      std::vector<AlVal>{text, std::vector<AlVal>{}, std::vector<AlVal>{}, int64_t{-1}},
      o1,
      o2,
      fpre
    );
  } else {
    const auto e1 = al_string_find(text, "\n", int64_t{0});
    const auto e2 = ((e1 < int64_t{0}) ? int64_t{-1} : al_string_find(text, "\n", al_fx_add(e1, int64_t{1})));
    if ((e2 < int64_t{0}) || (!(al_at(text, al_fx_sub(n, int64_t{1})) == int64_t{10}))) {
      return xa_air_m4b_tmpl_corrupt();
    } else {
      const auto lk = xa_air_m4b_tmpl_link_at(text, al_fx_add(e2, int64_t{1}), n);
      const auto r0 = al_if((lk < int64_t{0}), [&]() { return al_fx_add(e2, int64_t{1}); }, [&]() { return al_fx_add(al_string_find(text, "\n", lk), int64_t{1}); });
      const auto dict = xa_air_list_to_vec(xa_air_m4b_tmpl_words(text, int64_t{0}, e1, nullptr));
      const auto features = xa_air_m4b_tmpl_read_fpre(text, r0, n, fpre);
      const auto recs = xa_air_m4b_tmpl_records(lut, text, al_head(features), n, dict, shard, o1, o2);
      return al_list(
        std::vector<AlVal>{
          text,
          dict,
          xa_air_m4b_tmpl_pieces(lut, text, al_fx_add(e1, int64_t{1}), e2, nullptr),
          lk,
        },
        al_head(recs),
        al_tail(recs),
        al_tail(features)
      );
    }
  }
}

/// Parse the shard tables in order, numbering them exactly as the record starts encode them.
[[nodiscard]] AlVal xa_air_m4b_tmpl_index_loop(auto lut, auto texts, auto shard, auto subs, auto o1, auto o2, auto fpre) {
  if (al_is_null(texts)) {
    return std::vector<AlVal>{
      xa_air_list_to_vec(al_reverse(subs)),
      nullptr,
      nullptr,
      o1,
      lut,
      o2,
      fpre,
    };
  } else if (shard >= xa_air_m4b_tmpl_max_shards()) {
    return xa_air_m4b_tmpl_corrupt();
  } else {
    const auto r = xa_air_m4b_tmpl_shard(lut, al_head(texts), shard, o1, o2, fpre);
    return xa_air_m4b_tmpl_index_loop(
      lut,
      al_tail(texts),
      al_fx_add(shard, int64_t{1}),
      al_cons(al_head(r), subs),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r)
    );
  }
}

/// Parse every shard's dictionary, pool and record starts once per air-m4b compile; the runtime workers share the
/// result. Empty shards have no records, so their routines compile live.
[[nodiscard]] AlVal xa_air_m4b_tmpl_index(auto texts) {
  return xa_air_m4b_tmpl_index_loop(
    xa_air_m4b_tmpl_lut(int64_t{255}, nullptr),
    texts,
    int64_t{0},
    nullptr,
    AlMap{},
    AlMap{},
    AlMap{}
  );
}

/// Expose shard feature metadata for whole-runtime equality checks.
[[nodiscard]] AlVal xa_air_m4b_tmpl_fpre_table(auto index) {
  return al_at_c<6>(index);
}

/// Read only the generated feature metadata without decoding machine records or allocating the large label dictionaries.
[[nodiscard]] AlVal xa_air_m4b_tmpl_fpre_only(auto texts, auto p) {
  if (al_is_null(texts)) {
    return p;
  } else {
    const auto s = al_head(texts);
    const auto n = al_len(s);
    const auto e1 = ((n > int64_t{0}) ? al_string_find(s, "\n", int64_t{0}) : int64_t{-1});
    const auto e2 = ((e1 >= int64_t{0}) ? al_string_find(s, "\n", al_fx_add(e1, int64_t{1})) : int64_t{-1});
    const auto lk = al_if((e2 >= int64_t{0}), [&]() { return xa_air_m4b_tmpl_link_at(s, al_fx_add(e2, int64_t{1}), n); }, [&]() { return int64_t{-1}; });
    const auto r0 = al_if((lk >= int64_t{0}), [&]() { return al_fx_add(al_string_find(s, "\n", lk), int64_t{1}); }, [&]() { return al_fx_add(e2, int64_t{1}); });
    const auto next = al_if((e2 >= int64_t{0}), [&]() { return al_tail(xa_air_m4b_tmpl_read_fpre(s, r0, n, p)); }, [&]() { return p; });
    return xa_air_m4b_tmpl_fpre_only(al_tail(texts), next);
  }
}

/// True when the shard records a computed AVX2/FMA precondition for this routine.
[[nodiscard]] AlVal xa_air_m4b_tmpl_fpre_p(auto index, auto name) {
  return xa_sb_has_p(name, xa_air_m4b_tmpl_fpre_table(index));
}

/// Return the packed start of the record to link for a routine into module `mod`: its -O2 variant when the module
/// compiles at -O2 and the routine has one, else its plain record; nil when the routine has no template.
[[nodiscard]] AlVal xa_air_m4b_tmpl_find(auto index, auto name, auto mod) {
  const auto o1 = xa_sb_get_val(name, al_at_c<3>(index));
  if ((!al_is_null(o1)) && al_truthy(xa_cmod_o2_p(mod))) {
    const auto o2 = xa_sb_get_val(name, al_at_c<5>(index));
    if (al_is_null(o2)) {
      return o1;
    } else {
      return o2;
    }
  } else {
    return o1;
  }
}

/// Test whether an x86-64 IR opcode (numeric or mnemonic) is an align8/align16 directive.
[[nodiscard]] AlVal xa_air_m4b_tmpl_align_op_p(auto op) {
  const auto id = al_if(al_is_int(op), [&]() { return op; }, [&]() { return xa_op_id(op); });
  return ((id == int64_t{50}) || (id == int64_t{51}));
}

/// Test whether a routine's IR contains alignment directives, whose padding depends on the routine's entry address.
/// Tracks the maximum required alignment (0, 16, 32, or 64) across the whole routine; only 64 can short-circuit.
// local
[[nodiscard]] AlVal xa_air_m4b_tmpl_align_kind_loop(auto ir, auto best) {
  if (al_is_null(ir)) {
    return best;
  } else if (al_is_int(al_head(al_head(ir))) && (al_head(al_head(ir)) == int64_t{267})) {
    return int64_t{64};
  } else if (al_is_int(al_head(al_head(ir))) && (al_head(al_head(ir)) == int64_t{191})) {
    return xa_air_m4b_tmpl_align_kind_loop(
      al_tail(ir),
      al_if((best < int64_t{32}), [&]() { return int64_t{32}; }, [&]() { return best; })
    );
  } else if (al_truthy(xa_air_m4b_tmpl_align_op_p(al_head(al_head(ir))))) {
    return xa_air_m4b_tmpl_align_kind_loop(
      al_tail(ir),
      al_if((best < int64_t{16}), [&]() { return int64_t{16}; }, [&]() { return best; })
    );
  } else {
    return xa_air_m4b_tmpl_align_kind_loop(al_tail(ir), best);
  }
}

/// Return the entry alignment requirement (0, 16, 32, or 64) of a runtime routine's IR (64 for op 267, 32 for op 191).
[[nodiscard]] AlVal xa_air_m4b_tmpl_align_kind(auto ir) {
  return xa_air_m4b_tmpl_align_kind_loop(ir, int64_t{0});
}

/// Backward-compatible predicate: true when the routine holds any alignment directive.
[[nodiscard]] AlVal xa_air_m4b_tmpl_align_p(auto ir) {
  return (xa_air_m4b_tmpl_align_kind(ir) > int64_t{0});
}

/// Compute runtime routine padding for kind (65='A': 32B at -O2 / 16B at -O1; 66='B': 32B always; 85='U': 0).
[[nodiscard]] AlVal xa_air_m4b_rt_align_pad(auto kind, auto mod, auto pos) {
  if (kind == int64_t{66}) {
    return xa_align32_pad(pos);
  } else if (kind == int64_t{65}) {
    if (al_truthy(xa_cmod_o2_p(mod))) {
      return xa_align32_pad(pos);
    } else {
      return (al_fx_sub(int64_t{16}, (pos & int64_t{15})) & int64_t{15});
    }
  } else if (kind == int64_t{85}) {
    return int64_t{0};
  } else {
    return xa_air_m4b_tmpl_corrupt();
  }
}

/// Pad a runtime chunk's stream with NOPs according to alignment requirement ak (0, 16, 32, or 64) and module tier.
[[nodiscard]] AlVal xa_air_m4b_tmpl_align_ak(auto sst, auto ak, auto mod) {
  const auto pos = al_head(sst);
  const auto pad = [&]() -> AlVal {
    if (ak == int64_t{64}) {
      return xa_align64_pad(pos);
    } else if (ak == int64_t{32}) {
      return xa_align32_pad(pos);
    } else if (ak == int64_t{16}) {
      if (al_truthy(xa_cmod_o2_p(mod))) {
        return xa_align32_pad(pos);
      } else {
        return (al_fx_sub(int64_t{16}, (pos & int64_t{15})) & int64_t{15});
      }
    } else {
      return int64_t{0};
    }
  }();
  if (pad == int64_t{0}) {
    return sst;
  } else {
    return al_list(
      al_fx_add(pos, pad),
      al_nth(int64_t{1}, sst),
      xa_push_nops_raw(pad, al_nth(int64_t{2}, sst))
    );
  }
}

/// Pad a runtime chunk's stream with NOPs up to the next 32-byte boundary.
[[nodiscard]] AlVal xa_air_m4b_tmpl_align(auto sst) {
  const auto pos = al_head(sst);
  const auto pad = xa_align32_pad(pos);
  if (pad == int64_t{0}) {
    return sst;
  } else {
    return al_list(
      al_fx_add(pos, pad),
      al_nth(int64_t{1}, sst),
      xa_push_nops_raw(pad, al_nth(int64_t{2}, sst))
    );
  }
}

/// Apply one event at generator id `id` to a module whose counter already skipped the generator's other allocations:
/// Functionally replace the monotonic id counter (3rd cons slot) of an xa-cmod without relying on late macros.
[[nodiscard]] AlVal xa_air_m4b_cmod_set_id(auto mod, auto nid) {
  const auto r1 = al_tail(mod);
  return al_cons(al_head(mod), al_cons(al_head(r1), al_cons(nid, al_tail(al_tail(r1)))));
}

/// $ interns a string (a hit consumes no id, exactly as in live lowering), ' adds an f64 quote and & allocates a label.
/// Returns (label-prefix id mod) for the label the event names.
[[nodiscard]] AlVal xa_air_m4b_tmpl_event(auto lut, auto s, auto c, auto colon, auto j, auto dict, auto mod) {
  if (c == int64_t{36}) {
    const auto r = xa_cmod_intern_str(xa_air_m4b_tmpl_bytes(lut, s, al_fx_add(colon, int64_t{1}), j), mod);
    return al_list("xstr_", al_head(r), al_tail(r));
  } else if (c == int64_t{39}) {
    const auto r = xa_cmod_add_quote(al_f64(al_sub(s, al_fx_add(colon, int64_t{1}), j)), mod);
    return al_list("xq_", al_head(r), al_tail(r));
  } else if (al_fx_sub(j, colon) == int64_t{3}) {
    const auto r = xa_cmod_next_id(mod);
    return al_list(
      al_at(dict, xa_air_m4b_tmpl_idx(lut, s, al_fx_add(colon, int64_t{1}))),
      al_head(r),
      al_tail(r)
    );
  } else {
    return xa_air_m4b_tmpl_corrupt();
  }
}

/// Replay a record's events in increasing generator id order, advancing the label-id counter over the generator's
/// other allocations between them. Returns (i mod labels next-id), where labels maps each label the generator named
/// for an event (xstr_ID, xq_ID or PFX<id>) to this module's label for the same event.
[[nodiscard]] AlVal xa_air_m4b_tmpl_events(auto lut, auto s, auto i, auto end, auto dict, auto next_id, auto mod, auto labels) {
  const auto c = al_if((i < end), [&]() { return al_at(s, i); }, [&]() { return int64_t{0}; });
  if (!((c == int64_t{36}) || (c == int64_t{39}) || (c == int64_t{38}))) {
    return al_list(i, mod, labels, next_id);
  } else {
    const auto j = xa_air_m4b_tmpl_tok_end(s, i, end);
    const auto colon = al_string_find(s, ":", i);
    const auto id = al_if(((colon < int64_t{0}) || (colon > j)), [&]() { return int64_t{-1}; }, [&]() { return xa_air_m4b_tmpl_num(s, al_fx_add(i, int64_t{1}), colon); });
    if (id < next_id) {
      return xa_air_m4b_tmpl_corrupt();
    } else {
      const auto ev = xa_air_m4b_tmpl_event(
        lut,
        s,
        c,
        colon,
        j,
        dict,
        xa_air_m4b_cmod_set_id(mod, al_fx_add(xa_cmod_xcmid(mod), al_fx_sub(id, next_id)))
      );
      const auto pfx = al_head(ev);
      const auto m1 = al_nth(int64_t{2}, ev);
      return xa_air_m4b_tmpl_events(
        lut,
        s,
        al_fx_add(j, int64_t{1}),
        end,
        dict,
        al_fx_add(id, int64_t{1}),
        m1,
        xa_sb_put(al_cat(pfx, al_str(id)), xa_obj_sym(pfx, al_nth(int64_t{1}, ev), m1), labels)
      );
    }
  }
}

/// Map a dictionary label through an event label map.
[[nodiscard]] AlVal xa_air_m4b_tmpl_label(auto dict, auto k, auto labels) {
  const auto g = al_at(dict, k);
  const auto hit = xa_sb_get_val(g, labels);
  if (al_is_null(hit)) {
    return g;
  } else {
    return hit;
  }
}

/// Collect a record's builtin-closure labels in order. Returns (i . labels).
[[nodiscard]] AlVal xa_air_m4b_tmpl_bclos(auto lut, auto s, auto i, auto end, auto dict, auto acc) {
  if ((i >= end) || (!(al_at(s, i) == int64_t{37}))) {
    return al_cons(i, al_reverse(acc));
  } else {
    const auto j = xa_air_m4b_tmpl_tok_end(s, i, end);
    if (al_fx_sub(j, i) == int64_t{3}) {
      return xa_air_m4b_tmpl_bclos(
        lut,
        s,
        al_fx_add(j, int64_t{1}),
        end,
        dict,
        al_cons(al_at(dict, xa_air_m4b_tmpl_idx(lut, s, al_fx_add(i, int64_t{1}))), acc)
      );
    } else {
      return xa_air_m4b_tmpl_corrupt();
    }
  }
}

/// Define a record's string labels relative to the routine's entry, extending the worker's label map and the chunk's
/// definition list in the same order as a live worker. Returns (i labels defs).
[[nodiscard]] AlVal xa_air_m4b_tmpl_defs(auto lut, auto s, auto i, auto end, auto dict, auto labels, auto pos, auto gtbl, auto sdefs) {
  if ((i >= end) || (!(al_at(s, i) == int64_t{33}))) {
    return al_list(i, gtbl, sdefs);
  } else {
    const auto j = xa_air_m4b_tmpl_tok_end(s, i, end);
    const auto label = xa_air_m4b_tmpl_label(
      dict,
      xa_air_m4b_tmpl_idx(lut, s, al_fx_add(i, int64_t{1})),
      labels
    );
    const auto addr = al_fx_add(pos, xa_air_m4b_tmpl_num(s, al_fx_add(i, int64_t{3}), j));
    return xa_air_m4b_tmpl_defs(
      lut,
      s,
      al_fx_add(j, int64_t{1}),
      end,
      dict,
      labels,
      pos,
      xa_lbl_put(label, addr, gtbl),
      al_cons(al_cons(label, addr), sdefs)
    );
  }
}

/// Decode one data token [i, j) into the x86-64 data instruction a live compile of the routine appends.
[[nodiscard]] AlVal xa_air_m4b_tmpl_data_ins(auto lut, auto s, auto i, auto j, auto dict, auto labels) {
  const auto k = al_if((al_fx_add(i, int64_t{1}) < j), [&]() { return al_at(s, al_fx_add(i, int64_t{1})); }, [&]() { return int64_t{0}; });
  if ((k == int64_t{65}) && (j == al_fx_add(i, int64_t{2}))) {
    return al_list(int64_t{50});
  } else if ((k == int64_t{76}) && (j == al_fx_add(i, int64_t{4}))) {
    return al_list(
      int64_t{0},
      xa_air_m4b_tmpl_label(
        dict,
        xa_air_m4b_tmpl_idx(lut, s, al_fx_add(i, int64_t{2})),
        labels
      )
    );
  } else if ((k == int64_t{82}) && (j == al_fx_add(i, int64_t{4}))) {
    return al_list(
      int64_t{47},
      xa_air_m4b_tmpl_label(
        dict,
        xa_air_m4b_tmpl_idx(lut, s, al_fx_add(i, int64_t{2})),
        labels
      )
    );
  } else if (k == int64_t{78}) {
    return al_list(int64_t{46}, xa_air_m4b_tmpl_int(s, al_fx_add(i, int64_t{2}), j));
  } else if (k == int64_t{83}) {
    return al_list(int64_t{48}, xa_air_m4b_tmpl_bytes(lut, s, al_fx_add(i, int64_t{2}), j));
  } else if (k == int64_t{90}) {
    return al_list(int64_t{49}, xa_air_m4b_tmpl_num(s, al_fx_add(i, int64_t{2}), j));
  } else {
    return xa_air_m4b_tmpl_corrupt();
  }
}

/// Append a record's static data items to the module in order, as the live compile does. Returns (i . mod).
[[nodiscard]] AlVal xa_air_m4b_tmpl_data(auto lut, auto s, auto i, auto end, auto dict, auto labels, auto mod) {
  if ((i >= end) || (!(al_at(s, i) == int64_t{46}))) {
    return al_cons(i, mod);
  } else {
    const auto j = xa_air_m4b_tmpl_tok_end(s, i, end);
    return xa_air_m4b_tmpl_data(
      lut,
      s,
      al_fx_add(j, int64_t{1}),
      end,
      dict,
      labels,
      xa_cmod_emit_data(xa_air_m4b_tmpl_data_ins(lut, s, i, j, dict, labels), mod)
    );
  }
}

/// Locate the end of the optional dependency token at record offset i.
[[nodiscard]] AlVal xa_air_m4b_tmpl_skip_deps(auto s, auto i, auto end) {
  if ((i < end) && (al_at(s, i) == int64_t{94})) {
    return al_fx_add(xa_air_m4b_tmpl_tok_end(s, i, end), int64_t{1});
  } else {
    return i;
  }
}

/// Return the end of the token at i, its next space or newline byte (every table line ends with a newline), without
/// scanning the rest of a long record line.
[[nodiscard]] AlVal xa_air_m4b_tmpl_tok_end_nl(auto s, auto i) {
  const auto c = al_at(s, i);
  if ((c == int64_t{32}) || (c == int64_t{10})) {
    return i;
  } else {
    return xa_air_m4b_tmpl_tok_end_nl(s, al_fx_add(i, int64_t{1}));
  }
}

/// Prepend decoded dependencies to the link worklist; all tokens are compiler-generated label indices.
[[nodiscard]] AlVal xa_air_m4b_tmpl_push_deps(auto lut, auto dict, auto s, auto i, auto end, auto wl) {
  if (i == end) {
    return wl;
  } else if (al_fx_add(i, int64_t{2}) > end) {
    return xa_air_m4b_tmpl_corrupt();
  } else {
    return xa_air_m4b_tmpl_push_deps(
      lut,
      dict,
      s,
      al_fx_add(i, int64_t{2}),
      end,
      al_cons(al_at(dict, xa_air_m4b_tmpl_idx(lut, s, i)), wl)
    );
  }
}

/// Read a routine's target-specific dependency prefix without decoding code, data, or events.
/// A missing record/prefix (live bootstrap or an older table) requires the raw-body scanner.
[[nodiscard]] AlVal xa_air_m4b_tmpl_deps(auto index, auto name, auto wl) {
  const auto start = al_if(al_is_null(index), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(name, al_at_c<3>(index)); });
  if (al_is_null(start)) {
    return nullptr;
  } else {
    return xa_air_m4b_tmpl_start_deps(index, start, wl);
  }
}

/// Prepend the dependency prefix of the record packed in `start` to wl, returning (t . wl1), or nil without a prefix.
[[nodiscard]] AlVal xa_air_m4b_tmpl_start_deps(auto index, auto start, auto wl) {
  const auto sub = al_at(al_at_c<0>(index), (start & int64_t{15}));
  const auto s = al_at_c<0>(sub);
  const auto h = xa_air_m4b_tmpl_tok_end_nl(s, al_fx_add(al_shr(start, int64_t{4}), int64_t{3}));
  if ((al_at(s, h) == int64_t{32}) && (al_at(s, al_fx_add(h, int64_t{1})) == int64_t{94})) {
    return al_cons(true, xa_air_m4b_tmpl_push_deps(
      al_at_c<4>(index),
      al_at_c<1>(sub),
      s,
      al_fx_add(h, int64_t{2}),
      xa_air_m4b_tmpl_tok_end_nl(s, al_fx_add(h, int64_t{1})),
      wl
    ));
  } else {
    return nullptr;
  }
}

/// Add the ~CANON ALIAS tokens of a link line, from the delimiter at i (a space, or the line's newline) on, to the
/// alias -> routine map acc.
[[nodiscard]] AlVal xa_air_m4b_tmpl_link_aliases(auto lut, auto dict, auto s, auto i, auto acc) {
  if (al_at(s, i) == int64_t{10}) {
    return acc;
  } else {
    const auto j = xa_air_m4b_tmpl_tok_end_nl(s, al_fx_add(i, int64_t{1}));
    if ((al_fx_sub(j, i) == int64_t{6}) && (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{126})) {
      return xa_air_m4b_tmpl_link_aliases(
        lut,
        dict,
        s,
        j,
        xa_sb_put(
          al_at(dict, xa_air_m4b_tmpl_idx(lut, s, al_fx_add(i, int64_t{4}))),
          al_at(dict, xa_air_m4b_tmpl_idx(lut, s, al_fx_add(i, int64_t{2}))),
          acc
        )
      );
    } else {
      return xa_air_m4b_tmpl_corrupt();
    }
  }
}

/// Collect every shard's link line from shard k on: (merged-order routine names, reversed . alias map), or nil when a
/// shard has none (a stubbed live-path or older table), so the caller falls back to the raw routine forms.
[[nodiscard]] AlVal xa_air_m4b_tmpl_link_info(auto index, auto k, auto names, auto als) {
  const auto subs = al_at_c<0>(index);
  if (k >= al_len(subs)) {
    return al_cons(names, als);
  } else {
    const auto sub = al_at(subs, k);
    const auto lk = al_if((al_len(sub) > int64_t{3}), [&]() { return al_at_c<3>(sub); }, [&]() { return int64_t{-1}; });
    if (lk < int64_t{0}) {
      return nullptr;
    } else {
      const auto s = al_at_c<0>(sub);
      const auto e = xa_air_m4b_tmpl_tok_end_nl(s, al_fx_add(lk, int64_t{1}));
      return xa_air_m4b_tmpl_link_info(
        index,
        al_fx_add(k, int64_t{1}),
        xa_air_m4b_tmpl_push_deps(
          al_at_c<4>(index),
          al_at_c<1>(sub),
          s,
          al_fx_add(lk, int64_t{1}),
          e,
          names
        ),
        xa_air_m4b_tmpl_link_aliases(al_at_c<4>(index), al_at_c<1>(sub), s, e, als)
      );
    }
  }
}

/// Fail back to live runtime lowering until all alternatives are represented in the template shards.
// local
[[nodiscard]] AlVal xa_air_m4b_tmpl_have_jit_alts_p(auto alts, auto recs) {
  return al_or(
    al_is_null(alts),
    [&]() -> AlVal {
      return al_and(
        xa_sb_has_p(al_tail(al_head(alts)), recs),
        [&]() -> AlVal {
          return xa_air_m4b_tmpl_have_jit_alts_p(al_tail(alts), recs);
        }
      );
    }
  );
}

/// Return (routine-names aliases records), binding the given alias list `alts` when non-nil and present in shards.
[[nodiscard]] AlVal xa_air_m4b_tmpl_standalone_link_info_alts(auto index, auto alts) {
  const auto li = xa_air_m4b_tmpl_link_info(index, int64_t{0}, nullptr, AlMap{});
  const auto recs = al_at_c<3>(index);
  if (al_is_null(li)) {
    return nullptr;
  } else if (al_is_null(alts)) {
    return al_list(al_head(li), al_tail(li), recs);
  } else if (al_truthy(xa_air_m4b_tmpl_have_jit_alts_p(alts, recs))) {
    const auto link = xa_air_rt_standalone_jit_aliases(alts, recs, al_tail(li));
    return al_list(al_head(li), al_tail(link), al_head(link));
  } else {
    return nullptr;
  }
}

/// Return (routine-names aliases records), optionally binding the compact static alternatives.
[[nodiscard]] AlVal xa_air_m4b_tmpl_standalone_link_info(auto index, auto compact_p) {
  return xa_air_m4b_tmpl_standalone_link_info_alts(
    index,
    al_if(al_truthy(compact_p), [&]() { return xa_air_rt_standalone_jit_alts(); }, [&]() { return nullptr; })
  );
}

/// Emit original runtime entry labels for the alternatives reached by the standalone dependency walk.
[[nodiscard]] AlVal xa_air_m4b_standalone_jit_stubs(auto alts, auto rt_names, auto acc) {
  if (al_is_null(alts)) {
    return acc;
  } else {
    const auto edge = al_head(alts);
    const auto a = al_if(al_truthy(xa_sb_has_p(al_tail(edge), rt_names)), [&]() { return xa_asm(acc, label(al_head(edge)), jmp(al_tail(edge))); }, [&]() { return acc; });
    return xa_air_m4b_standalone_jit_stubs(al_tail(alts), rt_names, a);
  }
}

/// Prepend the routine names starting with rt_err_ (runtime error entry points every shaken runtime keeps) onto acc.
[[nodiscard]] AlVal xa_air_m4b_tmpl_err_roots(auto names, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_air_m4b_tmpl_err_roots(
      al_tail(names),
      al_if(al_string_eq_at(al_head(names), int64_t{0}, "rt_err_"), [&]() { return al_cons(al_head(names), acc); }, [&]() { return acc; })
    );
  }
}

/// Raw runtime reachability from template dependency prefixes alone, reaching the same set as
/// xa-air-rt-raw-worklist-indexed: a name is a routine when the -O1 record map recs holds it, an alias in als stands for
/// its routine, and an rt_clo_* label reaches its builtin's target. Returns the visited set (routine names plus the
/// other labels they reference, for static-data liveness), or nil when a reached routine has no dependency prefix.
[[nodiscard]] AlVal xa_air_m4b_tmpl_reach(auto wl, auto visited, auto recs, auto als, auto bclo_tbl, auto index) {
  if (al_is_null(wl)) {
    return visited;
  } else {
    const auto sym = al_head(wl);
    const auto rest = al_tail(wl);
    if ((!al_is_str(sym)) || al_truthy(xa_sb_has_p(sym, visited))) {
      return xa_air_m4b_tmpl_reach(rest, visited, recs, als, bclo_tbl, index);
    } else {
      const auto start0 = xa_sb_get_val(sym, recs);
      const auto canon = al_if(al_is_null(start0), [&]() { return xa_sb_get_val(sym, als); }, [&]() { return nullptr; });
      const auto key = al_if(al_is_null(canon), [&]() { return sym; }, [&]() { return canon; });
      const auto start = al_if(al_is_null(canon), [&]() { return start0; }, [&]() { return xa_sb_get_val(canon, recs); });
      if ((!al_is_null(canon)) && al_truthy(xa_sb_has_p(key, visited))) {
        return xa_air_m4b_tmpl_reach(rest, visited, recs, als, bclo_tbl, index);
      } else if (al_is_null(start)) {
        const auto clo = al_if(al_string_eq_at(key, int64_t{0}, "rt_clo_"), [&]() { return xa_sb_get_val(key, bclo_tbl); }, [&]() { return nullptr; });
        const auto rest1 = al_if(al_is_null(clo), [&]() { return xa_air_rt_tramp_deps(key, rest); }, [&]() { return al_cons(al_head(clo), rest); });
        return xa_air_m4b_tmpl_reach(rest1, xa_sb_put(key, true, visited), recs, als, bclo_tbl, index);
      } else {
        const auto deps = xa_air_m4b_tmpl_start_deps(index, start, rest);
        if (al_is_null(deps)) {
          return nullptr;
        } else {
          return xa_air_m4b_tmpl_reach(
            al_tail(deps),
            xa_sb_put(key, true, visited),
            recs,
            als,
            bclo_tbl,
            index
          );
        }
      }
    }
  }
}

/// Keep the reached routines of the reversed merged-order name list in forward merged order. Returns nil when a reached
/// routine has no -O1 record, so it would have to be lowered live from its raw form.
[[nodiscard]] AlVal xa_air_m4b_tmpl_kept(auto rnames, auto visited, auto recs, auto acc) {
  if (al_is_null(rnames)) {
    return acc;
  } else if (!(al_truthy(xa_sb_has_p(al_head(rnames), visited)))) {
    return xa_air_m4b_tmpl_kept(al_tail(rnames), visited, recs, acc);
  } else if (al_truthy(xa_sb_has_p(al_head(rnames), recs))) {
    return xa_air_m4b_tmpl_kept(al_tail(rnames), visited, recs, al_cons(al_head(rnames), acc));
  } else {
    return nullptr;
  }
}

/// Append a record's code runs, pool pieces and deferred rel32 references at the chunk position, reading the labels
/// and pool of the record's own shard sub-index. Returns (pos . acc).
[[nodiscard]] AlVal xa_air_m4b_tmpl_code(auto lut, auto s, auto i, auto end, auto sub, auto pos, auto labels, auto acc) {
  if (i >= end) {
    return al_cons(pos, acc);
  } else {
    const auto j = xa_air_m4b_tmpl_tok_end(s, i, end);
    const auto c = al_at(s, i);
    if (c == int64_t{64}) {
      if (al_fx_sub(j, i) == int64_t{3}) {
        const auto label = xa_air_m4b_tmpl_label(
          al_at_c<1>(sub),
          xa_air_m4b_tmpl_idx(lut, s, al_fx_add(i, int64_t{1})),
          labels
        );
        const auto next = al_fx_add(pos, int64_t{4});
        return xa_air_m4b_tmpl_code(
          lut,
          s,
          al_fx_add(j, int64_t{1}),
          end,
          sub,
          next,
          labels,
          al_cons(al_cons(label, next), acc)
        );
      } else {
        return xa_air_m4b_tmpl_corrupt();
      }
    } else if (c == int64_t{35}) {
      if (al_fx_sub(j, i) == int64_t{3}) {
        const auto piece = al_at(al_at_c<2>(sub), xa_air_m4b_tmpl_idx(lut, s, al_fx_add(i, int64_t{1})));
        return xa_air_m4b_tmpl_code(
          lut,
          s,
          al_fx_add(j, int64_t{1}),
          end,
          sub,
          al_fx_add(pos, al_head(piece)),
          labels,
          xa_rev_prepend(al_tail(piece), acc)
        );
      } else {
        return xa_air_m4b_tmpl_corrupt();
      }
    } else {
      return xa_air_m4b_tmpl_code(
        lut,
        s,
        al_fx_add(j, int64_t{1}),
        end,
        sub,
        al_fx_add(pos, xa_air_m4b_tmpl_run_len(i, j)),
        labels,
        xa_air_m4b_tmpl_run(lut, s, i, j, acc)
      );
    }
  }
}

/// Link the record packed in `start` into a runtime worker's chunk, with the same stream, labels, definitions,
/// interned strings, quotes, static data and label-id counter as live emission of the routine. The low 4 bits of
/// `start` select the shard sub-index and the rest is the record's byte offset in it. Returns (mod sst sdefs bclos).
[[nodiscard]] AlVal xa_air_m4b_tmpl_link(auto index, auto start, auto mod, auto sst, auto sdefs) {
  const auto sub = al_at(al_at_c<0>(index), (start & int64_t{15}));
  const auto s = al_at_c<0>(sub);
  const auto dict = al_at_c<1>(sub);
  const auto lut = al_at_c<4>(index);
  const auto off = al_shr(start, int64_t{4});
  const auto end = al_string_find(s, "\n", off);
  const auto h = al_fx_add(off, int64_t{3});
  const auto hend = xa_air_m4b_tmpl_tok_end(s, h, end);
  const auto kind = al_at(s, h);
  const auto ev = xa_air_m4b_tmpl_events(
    lut,
    s,
    xa_air_m4b_tmpl_skip_deps(s, al_fx_add(hend, int64_t{1}), end),
    end,
    dict,
    int64_t{1},
    mod,
    nullptr
  );
  const auto labels = al_nth(int64_t{2}, ev);
  const auto bc = xa_air_m4b_tmpl_bclos(lut, s, al_head(ev), end, dict, nullptr);
  const auto sst1 = xa_air_m4b_tmpl_align_ak(
    sst,
    [&]() -> AlVal {
      if (kind == int64_t{66}) {
        return int64_t{32};
      } else if (kind == int64_t{65}) {
        return int64_t{16};
      } else if (kind == int64_t{85}) {
        return int64_t{0};
      } else {
        return xa_air_m4b_tmpl_corrupt();
      }
    }(),
    mod
  );
  const auto pos = al_head(sst1);
  const auto df = xa_air_m4b_tmpl_defs(
    lut,
    s,
    al_head(bc),
    end,
    dict,
    labels,
    pos,
    al_nth(int64_t{1}, sst1),
    sdefs
  );
  const auto dt = xa_air_m4b_tmpl_data(lut, s, al_head(df), end, dict, labels, al_nth(int64_t{1}, ev));
  const auto code = xa_air_m4b_tmpl_code(
    lut,
    s,
    al_head(dt),
    end,
    sub,
    pos,
    labels,
    al_nth(int64_t{2}, sst1)
  );
  const auto m1 = al_tail(dt);
  const auto gap = al_fx_sub(xa_air_m4b_tmpl_num(s, al_fx_add(h, int64_t{1}), hend), al_nth(int64_t{3}, ev));
  if (gap < int64_t{0}) {
    return xa_air_m4b_tmpl_corrupt();
  } else {
    return al_list(
      xa_air_m4b_cmod_set_id(m1, al_fx_add(xa_cmod_xcmid(m1), gap)),
      al_list(al_head(code), al_nth(int64_t{1}, df), al_tail(code)),
      al_nth(int64_t{2}, df),
      al_tail(bc)
    );
  }
}

/// Return every generated shard table in the order the packed record starts number them: one shard per portable
/// runtime source module, so a regeneration rewrites only the shards whose routines changed.
[[nodiscard]] AlVal xa_air_m4b_tmpl_texts() {
  return al_list(
    xa_air_m4b_tmpl_text_core(),
    xa_air_m4b_tmpl_text_num(),
    xa_air_m4b_tmpl_text_data(),
    xa_air_m4b_tmpl_text_sys(),
    xa_air_m4b_tmpl_text_sb(),
    xa_air_m4b_tmpl_text_par(),
    xa_air_m4b_tmpl_text_pal()
  );
}

/// Test whether any shard still holds a table, so a stubbed (all-empty) build lowers every routine live.
[[nodiscard]] AlVal xa_air_m4b_tmpl_any_text_p(auto texts) {
  if (al_is_null(texts)) {
    return nullptr;
  } else if (al_len(al_head(texts)) > int64_t{0}) {
    return true;
  } else {
    return xa_air_m4b_tmpl_any_text_p(al_tail(texts));
  }
}

/// Test whether an air-m4b compile can link preassembled records instead of lowering the whole runtime.
[[nodiscard]] AlVal xa_air_m4b_tmpl_have_p() {
  return xa_air_m4b_tmpl_any_text_p(xa_air_m4b_tmpl_texts());
}

/// An xa-jit-call reference by itself does not make a standalone ELF a JIT host. It checks the
/// immutable export table for xa-jit-compile BEFORE building or consuming the runtime symbol table.
/// Keep the builtin itself (and its diagnostic) via normal reachability. Any compiler hook or other
/// JIT/sandbox capability still takes the full-runtime path.
[[nodiscard]] AlVal xa_air_m4b_full_runtime_ref_p(auto ref) {
  return al_and(
    xa_air_rt_jit_ref_p(ref),
    [&]() -> AlVal {
      return ((!(al_equal(ref, "rt_b_xa_jit_call"))) && (!(al_equal(ref, "rt_clo_xa_jit_call"))));
    }
  );
}

/// Detect runtime references that require the reflective export table, not just a JIT-related name.
[[nodiscard]] AlVal xa_air_m4b_any_full_runtime_ref_p(auto refs) {
  if (al_is_null(refs)) {
    return nullptr;
  } else if (al_truthy(xa_air_m4b_full_runtime_ref_p(al_head(refs)))) {
    return true;
  } else {
    return xa_air_m4b_any_full_runtime_ref_p(al_tail(refs));
  }
}

/// Use the same policy in unfused AIR-L compiles, retaining the full set for embedded compiler hooks.
[[nodiscard]] AlVal xa_air_m4b_mod_uses_jit_p(auto lmod, auto bclos) {
  return al_or(
    xa_air_rt_any_jit_fn_p(xa_air_mod_funcs(lmod)),
    [&]() -> AlVal {
      return al_or(
        xa_air_m4b_any_full_runtime_ref_p(xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(lmod), nullptr)),
        [&]() -> AlVal {
          return xa_air_m4b_any_full_runtime_ref_p(bclos);
        }
      );
    }
  );
}

/// Preserve the no-compiler --jit-aln diagnostic for a binary that refers to xa-jit-call but cannot host JIT.
/// A plain call cannot launch an isolated worker; the actual isolated builtin roots its worker separately.
[[nodiscard]] AlVal xa_air_m4b_unbacked_jit_roots(auto refs, auto bclos, auto roots, auto compact_p) {
  if (al_truthy(xa_air_rt_m4b_str_in_p("rt_b_xa_jit_call", refs)) ||
    al_truthy(xa_air_rt_m4b_str_in_p("rt_clo_xa_jit_call", bclos))) {
    return al_cons("rt_w2s_jit_cli_exec", al_if(al_truthy(compact_p), [&]() { return roots; }, [&]() { return al_cons("rt_w2s_jit_cli_cleanup", roots); }));
  } else {
    return roots;
  }
}

