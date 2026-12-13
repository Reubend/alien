// [Alien pure view (cpp) | 90 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_is_pair(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.head; x.tail; } || requires { x.first; x.second; }) { (void)x; return true; }
  else if constexpr (requires { x.empty(); } && !std::is_same_v<D, std::string>) return !x.empty();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_pair(*x);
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }

[[nodiscard]] AlVal xa_air_m4b_tramp_start_prefix_ir_a(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_start_prefix_ir_b_opts(auto dd_p, auto sse41_p, auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_helpers_ir_a(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_helpers_ir_b(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_helpers_ir_c(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_call_ir_a(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_call_ir_b(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_call_ir_c(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_call_ir_d(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_call_ir_e(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_call_ir_f(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_call_ir_g(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_clo_ir_core_a(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_clo_ir_opts_b(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_try_unwind_ir_opts(auto acc, auto ffi_p);
[[nodiscard]] AlVal xa_air_m4b_tramp_try_ir_a(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_try_ffi_save(auto ffi_p, auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_try_ir_b(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_try_ffi_unwind(auto ffi_p, auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_try_ir_c(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_par_sb_ir_opts(auto acc, auto tc_r15_p);
[[nodiscard]] AlVal xa_air_m4b_tramp_par_sb_ir(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_par_sb_ir_a(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_par_sb_ir_b(auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_par_sb_ir_c(auto acc);
[[nodiscard]] AlVal xa_rt_ffi_bmi2_x64_ir();
[[nodiscard]] AlVal xa_air_m4b_tramp_fpx_override(auto word, auto prefix, auto disabled, auto acc);
[[nodiscard]] AlVal xa_air_m4b_tramp_detect_f16c(auto acc);
[[nodiscard]] AlVal xa_ffi_cstr_leaf_tramp_try(auto d, auto flbl, auto fn_lbl_map, auto idx, auto td);

/// Set up the native thread/heap and find xa-cli-main in the finished export table (optional `--` list build & SSE4.1 probe).
[[nodiscard]] AlVal xa_air_m4b_tramp_start_prefix_ir_opts(auto dd_p, auto sse41_p, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_air_m4b_tramp_start_prefix_ir_a(_x_th_1);
  return xa_air_m4b_tramp_start_prefix_ir_b_opts(dd_p, sse41_p, _x_th_2);
}

/// Set up the native thread/heap and find xa-cli-main in the finished export table.
[[nodiscard]] AlVal xa_air_m4b_tramp_start_prefix_ir(auto acc) {
  return xa_air_m4b_tramp_start_prefix_ir_opts(true, true, acc);
}

/// Segment A of `xa-air-m4b-tramp-start-prefix-ir`: emits `_start`.
[[nodiscard]] AlVal xa_air_m4b_tramp_start_prefix_ir_a(auto acc) {
  return xa_asm(
    acc,
    label("_start"),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{0}),
    lea_rm(int64_t{6}, int64_t{4}, int64_t{8}),
    mov_ripr("rt_cli_argc", int64_t{7}),
    mov_ripr("rt_cli_argv", int64_t{6}),
    mov_rr(int64_t{2}, int64_t{7}),
    add_ri(int64_t{2}, int64_t{1}),
    shl_ri(int64_t{2}, int64_t{3}),
    add_rr(int64_t{2}, int64_t{6}),
    mov_ripr("rt_cli_envp", int64_t{2}),
    and_ri(int64_t{4}, int64_t{-16}),
    mov_ri(int64_t{15}, int64_t{1}),
    label(".Lm4b_pre_lp"),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{15}, int64_t{8}),
    jcc("ge", ".Lm4b_pre_dn"),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{15}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", ".Lm4b_pre_dn"),
    lea_rip(int64_t{6}, "m4b_fl_dashdash"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lm4b_pre_dn"),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{15}),
    lea_rip(int64_t{6}, "m4b_fl_sbworker"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_pre_gc"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_ripr("rt_opt_sbworker", int64_t{0}),
    jmp(".Lm4b_pre_nx"),
    label(".Lm4b_pre_gc"),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{15}),
    lea_rip(int64_t{6}, "m4b_fl_gcsize"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lm4b_pre_gcsz"),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{15}),
    lea_rip(int64_t{6}, "m4b_fl_gcthresh"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lm4b_pre_gcsz"),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{15}),
    lea_rip(int64_t{6}, "m4b_fl_gcs"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_pre_nx"),
    label(".Lm4b_pre_gcsz"),
    add_ri(int64_t{15}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{15}, int64_t{8}),
    jcc("ge", ".Lm4b_pre_dn"),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{15}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", ".Lm4b_pre_dn"),
    mov_ri(int64_t{0}, int64_t{0}),
    mov_ri(int64_t{1}, int64_t{0}),
    label(".Lm4b_num_lp"),
    movzx_rx8(int64_t{2}, int64_t{7}, int64_t{1}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", ".Lm4b_num_dn"),
    sub_ri(int64_t{2}, int64_t{48}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("l", ".Lm4b_pre_nx"),
    cmp_ri(int64_t{2}, int64_t{9}),
    jcc("g", ".Lm4b_pre_nx"),
    imul_rri(int64_t{0}, int64_t{0}, int64_t{10}),
    add_rr(int64_t{0}, int64_t{2}),
    cmp_ri(int64_t{0}, int64_t{1073741824}),
    jcc("le", ".Lm4b_num_nx"),
    mov_ri(int64_t{0}, int64_t{1073741824}),
    label(".Lm4b_num_nx"),
    add_ri(int64_t{1}, int64_t{1}),
    jmp(".Lm4b_num_lp"),
    label(".Lm4b_num_dn"),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", ".Lm4b_pre_nx"),
    cmp_ri(int64_t{0}, int64_t{65536}),
    jcc("ae", ".Lm4b_num_ok"),
    mov_ri(int64_t{0}, int64_t{65536}),
    label(".Lm4b_num_ok"),
    add_ri(int64_t{0}, int64_t{4095}),
    and_ri(int64_t{0}, int64_t{-4096}),
    mov_ripr("rt_semi_size", int64_t{0}),
    label(".Lm4b_pre_nx"),
    add_ri(int64_t{15}, int64_t{1}),
    jmp(".Lm4b_pre_lp"),
    label(".Lm4b_pre_dn")
  );
}

/// Segment B of `xa-air-m4b-tramp-start-prefix-ir`: continues `_start` (`.Lm4b_env_nogc` .. `.Lm4b_chk_climain`).
[[nodiscard]] AlVal xa_air_m4b_tramp_start_prefix_ir_b_opts(auto dd_p, auto sse41_p, auto acc) {
  const auto a0 = xa_asm(
    acc,
    mov_ri(int64_t{7}, int64_t{0}),
    mov_ri(int64_t{6}, int64_t{131072}),
    mov_ri(int64_t{2}, int64_t{3}),
    mov_ri(int64_t{10}, int64_t{34}),
    mov_ri(int64_t{8}, int64_t{-1}),
    mov_ri(int64_t{9}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{9}),
    syscall(),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("le", ".Lm4b_oom"),
    mov_rr(int64_t{14}, int64_t{0}),
    mov_ri(int64_t{7}, int64_t{4097}),
    mov_rr(int64_t{6}, int64_t{14}),
    mov_ri(int64_t{0}, int64_t{158}),
    syscall(),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("l", ".Lm4b_oom"),
    mov_gsr(int64_t{0}, int64_t{14}),
    mov_ri(int64_t{11}, int64_t{7}),
    mov_gsr(int64_t{65480}, int64_t{11}),
    mov_rrip(int64_t{3}, "rt_semi_size"),
    mov_rr(int64_t{7}, int64_t{3}),
    call("rt_w1s_init_heap"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("le", ".Lm4b_oom"),
    mov_rr(int64_t{2}, int64_t{0}),
    add_rr(int64_t{2}, int64_t{3}),
    mov_gsr(int64_t{16}, int64_t{0}),
    mov_gsr(int64_t{24}, int64_t{2}),
    mov_gsr(int64_t{32}, int64_t{3}),
    mov_rr(int64_t{12}, int64_t{0}),
    mov_rr(int64_t{13}, int64_t{2}),
    mov_rr(int64_t{0}, int64_t{4}),
    sub_ri(int64_t{0}, int64_t{6291456}),
    mov_gsr(int64_t{504}, int64_t{0}),
    lea_rip(int64_t{0}, "rt_str_empty"),
    add_ri(int64_t{0}, int64_t{2}),
    mov_ripr("rt_val_empty_str", int64_t{0}),
    mov_ri(int64_t{5}, int64_t{0}),
    mov_ri(int64_t{3}, int64_t{7}),
    mov_ri(int64_t{14}, int64_t{7}),
    mov_ri(int64_t{15}, int64_t{7}),
    call("rt_sigaction_ign_pipe"),
    call("rt_init_main_stk"),
    call("m4b_detect_cpu_features"),
    call("rt_cli_env_telemetry"),
    test_ri(int64_t{0}, int64_t{1}),
    jcc("e", ".Lm4b_env_nogc"),
    mov_ri(int64_t{1}, int64_t{1}),
    mov_ripr("m4b_opt_gcstats", int64_t{1}),
    label(".Lm4b_env_nogc"),
    test_ri(int64_t{0}, int64_t{2}),
    jcc("e", ".Lm4b_env_noprof"),
    mov_ri(int64_t{1}, int64_t{1}),
    mov_ripr("m4b_opt_profile", int64_t{1}),
    mov_ripr("m4b_opt_profjson", int64_t{1}),
    label(".Lm4b_env_noprof"),
    lea_rip(int64_t{7}, "m4b_str_t_raw"),
    mov_ri(int64_t{6}, int64_t{1}),
    call("rt_intern_buf"),
    mov_ripr("rt_val_t", int64_t{0})
  );
  const auto a0b = al_if(al_truthy(sse41_p), [&]() { return xa_asm(a0, call("m4b_detect_sse41")); }, [&]() { return a0; });
  const auto a1 = al_if(al_truthy(dd_p), [&]() { return xa_asm(a0b, call("m4b_parse_cli_dashdash")); }, [&]() { return a0b; });
  return xa_asm(
    a1,
    call("xa_init_program"),
    call("rt_freeze_const_globals"),
    mov_rrip(int64_t{0}, "rt_opt_sbworker"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_chk_climain"),
    jmp("rt_sandbox_worker_main"),
    label(".Lm4b_chk_climain"),
    lea_rip(int64_t{7}, "xa_exports_table"),
    lea_rip(int64_t{6}, "m4b_cstr_xa_cli_main"),
    call("rt_find_export"),
    cmp_ri(int64_t{0}, int64_t{0})
  );
}

/// Default segment B of `xa-air-m4b-tramp-start-prefix-ir` including `m4b_parse_cli_dashdash`.
[[nodiscard]] AlVal xa_air_m4b_tramp_start_prefix_ir_b(auto acc) {
  return xa_air_m4b_tramp_start_prefix_ir_b_opts(true, true, acc);
}

/// Call the custom CLI and preserve its exit status, profiling and GC-stat epilogue.
[[nodiscard]] AlVal xa_air_m4b_tramp_start_custom_ir(auto acc) {
  return xa_asm(
    acc,
    mov_rr(int64_t{7}, int64_t{0}),
    mov_ri(int64_t{6}, int64_t{0}),
    mov_rr(int64_t{2}, int64_t{4}),
    call("rt_call_clo"),
    mov_rr(int64_t{14}, int64_t{0}),
    mov_rrip(int64_t{0}, "m4b_opt_profile"),
    mov_rrip(int64_t{1}, "m4b_opt_profjson"),
    or_rr(int64_t{0}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_climain_gc"),
    mov_rr(int64_t{7}, int64_t{1}),
    call("rt_print_profile"),
    label(".Lm4b_climain_gc"),
    mov_rrip(int64_t{0}, "m4b_opt_gcstats"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_climain_exit"),
    call("m4b_print_gc_stats"),
    label(".Lm4b_climain_exit"),
    mov_ri(int64_t{7}, int64_t{0}),
    test_ri(int64_t{14}, int64_t{7}),
    jcc("ne", ".Lm4b_do_exit"),
    mov_rr(int64_t{7}, int64_t{14}),
    sar_ri(int64_t{7}, int64_t{3}),
    jmp(".Lm4b_do_exit")
  );
}

/// Validate generic runtime flags and dispatch --call, --jit-aln, the REPL or compile daemon.
[[nodiscard]] AlVal xa_air_m4b_tramp_start_generic_ir(auto acc) {
  return xa_asm(
    acc,
    label(".Lm4b_nocli"),
    call("rt_cli_validate_flags"),
    call("m4b_run_cli_call"),
    mov_rrip(int64_t{0}, "m4b_opt_profile"),
    mov_rrip(int64_t{1}, "m4b_opt_profjson"),
    or_rr(int64_t{0}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_nocli_gc"),
    mov_rr(int64_t{7}, int64_t{1}),
    call("rt_print_profile"),
    label(".Lm4b_nocli_gc"),
    mov_rrip(int64_t{0}, "m4b_opt_gcstats"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_exit0"),
    call("m4b_print_gc_stats")
  );
}

/// Terminate with the selected status, or report startup heap mapping failure.
[[nodiscard]] AlVal xa_air_m4b_tramp_start_exit_ir(auto acc) {
  return xa_asm(
    acc,
    label(".Lm4b_exit0"),
    mov_ri(int64_t{7}, int64_t{0}),
    label(".Lm4b_do_exit"),
    mov_ri(int64_t{0}, int64_t{231}),
    syscall(),
    label(".Lm4b_oom"),
    mov_ri(int64_t{7}, int64_t{2}),
    lea_rip(int64_t{6}, "m4b_msg_init_oom"),
    mov_ri(int64_t{2}, int64_t{64}),
    mov_ri(int64_t{0}, int64_t{1}),
    syscall(),
    mov_ri(int64_t{7}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{231}),
    syscall()
  );
}

/// Emit M4b low-level startup/CLI helpers with optional `m4b_parse_cli_dashdash` (only needed when `cli-args` is live).
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_helpers_ir_opts(auto dd_p, auto sse41_p, auto acc) {
  const auto a0 = xa_air_m4b_tramp_cli_helpers_ir_a(acc);
  const auto a = xa_air_m4b_tramp_cli_helpers_ir_b(al_if(al_truthy(sse41_p), [&]() { return xa_rt_detect_sse41_onto(a0); }, [&]() { return a0; }));
  if (al_truthy(dd_p)) {
    return xa_air_m4b_tramp_cli_helpers_ir_c(a);
  } else {
    return a;
  }
}

/// Emit M4b low-level startup/CLI helpers (`m4b_detect_cpu_features`, `m4b_cstr_eq/len`, `m4b_write_u64`, `m4b_print_gc_stats`, `--` parser).
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_helpers_ir(auto acc) {
  return xa_air_m4b_tramp_cli_helpers_ir_opts(true, true, acc);
}

/// Emit the startup feature detector and the C-string equality helper.
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_helpers_ir_a(auto acc) {
  const auto a = xa_asm(
    acc,
    label("m4b_detect_cpu_features"),
    call("m4b_detect_sse42"),
    push(int64_t{3}),
    mov_ri(int64_t{0}, int64_t{0}),
    mov_ripr("rt_has_avx2_fma", int64_t{0}),
    mov_ripr("rt_has_f16c", int64_t{0}),
    mov_ripr("rt_has_sha_ni", int64_t{0}),
    cpuid(),
    mov_rr(int64_t{8}, int64_t{0}),
    cmp_ri(int64_t{8}, int64_t{1}),
    jcc("b", ".Lm4b_cpu_done"),
    mov_ri(int64_t{0}, int64_t{1}),
    cpuid(),
    mov_rr(int64_t{9}, int64_t{1})
  );
  const auto b = xa_air_m4b_tramp_detect_f16c(a);
  const auto c = xa_asm(
    b,
    cmp_ri(int64_t{8}, int64_t{7}),
    jcc("b", ".Lm4b_cpu_done"),
    mov_rr(int64_t{10}, int64_t{9}),
    and_ri(int64_t{10}, int64_t{402657280}),
    cmp_ri(int64_t{10}, int64_t{402657280}),
    jcc("ne", ".Lm4b_cpu_chk_shani"),
    xor_rr(int64_t{1}, int64_t{1}),
    xgetbv(),
    and_ri(int64_t{0}, int64_t{6}),
    cmp_ri(int64_t{0}, int64_t{6}),
    jcc("ne", ".Lm4b_cpu_chk_shani"),
    mov_ri(int64_t{0}, int64_t{7}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    test_ri(int64_t{3}, int64_t{32}),
    jcc("e", ".Lm4b_cpu_chk_shani")
  );
  const auto d = xa_air_m4b_tramp_fpx_override(
    "m4b_env_force_no_fma3",
    ".Lm4b_no_fma3",
    ".Lm4b_cpu_chk_shani",
    c
  );
  const auto e = xa_air_m4b_tramp_fpx_override(
    "m4b_env_no_avx2",
    ".Lm4b_no_avx2",
    ".Lm4b_cpu_chk_shani",
    d
  );
  return xa_asm(
    e,
    mov_ri(int64_t{0}, int64_t{1}),
    mov_ripr("rt_has_avx2_fma", int64_t{0}),
    label(".Lm4b_cpu_chk_shani"),
    mov_rr(int64_t{10}, int64_t{9}),
    and_ri(int64_t{10}, int64_t{524800}),
    cmp_ri(int64_t{10}, int64_t{524800}),
    jcc("ne", ".Lm4b_cpu_done"),
    mov_ri(int64_t{0}, int64_t{7}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    test_ri(int64_t{3}, int64_t{536870912}),
    jcc("e", ".Lm4b_cpu_done"),
    mov_rrip(int64_t{8}, "rt_cli_envp"),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", ".Lm4b_cpu_set_shani"),
    label(".Lm4b_shani_env_lp"),
    mov_rm(int64_t{9}, int64_t{8}, int64_t{0}),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", ".Lm4b_cpu_set_shani"),
    add_ri(int64_t{8}, int64_t{8}),
    lea_rip(int64_t{10}, "m4b_env_no_shani"),
    mov_ri(int64_t{11}, int64_t{16}),
    label(".Lm4b_shani_env_cmp"),
    cmp_ri(int64_t{11}, int64_t{0}),
    jcc("e", ".Lm4b_shani_env_hit"),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{0}),
    movzx_rm8(int64_t{2}, int64_t{10}, int64_t{0}),
    cmp_rr(int64_t{0}, int64_t{2}),
    jcc("ne", ".Lm4b_shani_env_lp"),
    add_ri(int64_t{9}, int64_t{1}),
    add_ri(int64_t{10}, int64_t{1}),
    sub_ri(int64_t{11}, int64_t{1}),
    jmp(".Lm4b_shani_env_cmp"),
    label(".Lm4b_shani_env_hit"),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{49}),
    jcc("ne", ".Lm4b_cpu_set_shani"),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cpu_done"),
    label(".Lm4b_cpu_set_shani"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_ripr("rt_has_sha_ni", int64_t{0}),
    label(".Lm4b_cpu_done"),
    pop(int64_t{3}),
    ret(),
    label("m4b_cstr_eq"),
    mov_ri(int64_t{2}, int64_t{0}),
    label(".Lm4b_ce_lp"),
    movzx_rx8(int64_t{0}, int64_t{7}, int64_t{2}),
    movzx_rx8(int64_t{1}, int64_t{6}, int64_t{2}),
    cmp_rr(int64_t{0}, int64_t{1}),
    jcc("ne", ".Lm4b_ce_no"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_ce_yes"),
    add_ri(int64_t{2}, int64_t{1}),
    jmp(".Lm4b_ce_lp"),
    label(".Lm4b_ce_yes"),
    mov_ri(int64_t{0}, int64_t{1}),
    ret(),
    label(".Lm4b_ce_no"),
    mov_ri(int64_t{0}, int64_t{0}),
    ret()
  );
}

/// Segment B of `xa-air-m4b-tramp-cli-helpers-ir`: emits `m4b_cstr_len`, `m4b_write_u64`, `m4b_print_gc_stats`.
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_helpers_ir_b(auto acc) {
  return xa_asm(
    acc,
    label("m4b_cstr_len"),
    mov_ri(int64_t{0}, int64_t{0}),
    label(".Lm4b_cl_lp"),
    movzx_rx8(int64_t{1}, int64_t{7}, int64_t{0}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", ".Lm4b_cl_dn"),
    add_ri(int64_t{0}, int64_t{1}),
    jmp(".Lm4b_cl_lp"),
    label(".Lm4b_cl_dn"),
    ret(),
    label("m4b_write_u64"),
    push(int64_t{5}),
    mov_rr(int64_t{5}, int64_t{4}),
    sub_ri(int64_t{4}, int64_t{32}),
    mov_mr(int64_t{5}, int64_t{-32}, int64_t{7}),
    mov_rr(int64_t{0}, int64_t{6}),
    mov_rr(int64_t{8}, int64_t{5}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lm4b_wu_lp"),
    sub_ri(int64_t{8}, int64_t{1}),
    mov_ri(int64_t{2}, int64_t{48}),
    mov_mr8(int64_t{8}, int64_t{0}, int64_t{2}),
    jmp(".Lm4b_wu_wr"),
    label(".Lm4b_wu_lp"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_wu_wr"),
    mov_ri(int64_t{2}, int64_t{0}),
    mov_ri(int64_t{1}, int64_t{10}),
    div_r(int64_t{1}),
    add_ri(int64_t{2}, int64_t{48}),
    sub_ri(int64_t{8}, int64_t{1}),
    mov_mr8(int64_t{8}, int64_t{0}, int64_t{2}),
    jmp(".Lm4b_wu_lp"),
    label(".Lm4b_wu_wr"),
    mov_rm(int64_t{7}, int64_t{5}, int64_t{-32}),
    mov_rr(int64_t{6}, int64_t{8}),
    mov_rr(int64_t{2}, int64_t{5}),
    sub_rr(int64_t{2}, int64_t{8}),
    call("rt_write_all"),
    mov_rr(int64_t{4}, int64_t{5}),
    pop(int64_t{5}),
    ret(),
    label("m4b_print_gc_stats"),
    push(int64_t{5}),
    mov_rr(int64_t{5}, int64_t{4}),
    mov_ri(int64_t{7}, int64_t{2}),
    lea_rip(int64_t{6}, "m4b_msg_gc_pfx"),
    add_ri(int64_t{6}, int64_t{2}),
    call("rt_write_cstr"),
    mov_ri(int64_t{7}, int64_t{2}),
    mov_rgs(int64_t{6}, int64_t{144}),
    mov_rgs(int64_t{0}, int64_t{152}),
    add_rr(int64_t{6}, int64_t{0}),
    call("m4b_write_u64"),
    mov_ri(int64_t{7}, int64_t{2}),
    lea_rip(int64_t{6}, "m4b_msg_gc_peak"),
    add_ri(int64_t{6}, int64_t{2}),
    call("rt_write_cstr"),
    mov_ri(int64_t{7}, int64_t{2}),
    mov_rgs(int64_t{6}, int64_t{168}),
    call("m4b_write_u64"),
    mov_ri(int64_t{7}, int64_t{2}),
    lea_rip(int64_t{6}, "m4b_msg_gc_alloc"),
    add_ri(int64_t{6}, int64_t{2}),
    call("rt_write_cstr"),
    mov_ri(int64_t{7}, int64_t{2}),
    mov_rgs(int64_t{6}, int64_t{160}),
    mov_rr(int64_t{0}, int64_t{12}),
    mov_rgs(int64_t{1}, int64_t{16}),
    sub_rr(int64_t{0}, int64_t{1}),
    add_rr(int64_t{6}, int64_t{0}),
    call("m4b_write_u64"),
    mov_ri(int64_t{7}, int64_t{2}),
    lea_rip(int64_t{6}, "m4b_msg_gc_minor"),
    add_ri(int64_t{6}, int64_t{2}),
    call("rt_write_cstr"),
    mov_ri(int64_t{7}, int64_t{2}),
    mov_rgs(int64_t{6}, int64_t{144}),
    call("m4b_write_u64"),
    mov_ri(int64_t{7}, int64_t{2}),
    lea_rip(int64_t{6}, "m4b_msg_gc_major"),
    add_ri(int64_t{6}, int64_t{2}),
    call("rt_write_cstr"),
    mov_ri(int64_t{7}, int64_t{2}),
    mov_rgs(int64_t{6}, int64_t{152}),
    call("m4b_write_u64"),
    mov_ri(int64_t{7}, int64_t{2}),
    lea_rip(int64_t{6}, "m4b_msg_gc_wswept"),
    add_ri(int64_t{6}, int64_t{2}),
    call("rt_write_cstr"),
    mov_ri(int64_t{7}, int64_t{2}),
    mov_rrip(int64_t{6}, "rt_weak_swept"),
    call("m4b_write_u64"),
    mov_ri(int64_t{7}, int64_t{2}),
    lea_rip(int64_t{6}, "m4b_msg_nl"),
    add_ri(int64_t{6}, int64_t{2}),
    call("rt_write_cstr"),
    pop(int64_t{5}),
    ret()
  );
}

/// Segment C of `xa-air-m4b-tramp-cli-helpers-ir`: emits `m4b_parse_cli_dashdash`.
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_helpers_ir_c(auto acc) {
  return xa_asm(
    acc,
    label("m4b_parse_cli_dashdash"),
    push(int64_t{5}),
    mov_rr(int64_t{5}, int64_t{4}),
    push_i(int64_t{1}),
    push_i(int64_t{7}),
    sub_ri(int64_t{4}, int64_t{16}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_ri(int64_t{10}, int64_t{1}),
    label(".Lm4b_dd_find"),
    cmp_rr(int64_t{10}, int64_t{8}),
    jcc("ge", ".Lm4b_dd_dn"),
    mov_mr(int64_t{5}, int64_t{-24}, int64_t{10}),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{10}),
    lea_rip(int64_t{6}, "m4b_fl_dashdash"),
    call("m4b_cstr_eq"),
    mov_rm(int64_t{10}, int64_t{5}, int64_t{-24}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lm4b_dd_build"),
    add_ri(int64_t{10}, int64_t{1}),
    jmp(".Lm4b_dd_find"),
    label(".Lm4b_dd_build"),
    add_ri(int64_t{10}, int64_t{1}),
    mov_mr(int64_t{5}, int64_t{-24}, int64_t{10}),
    sub_ri(int64_t{8}, int64_t{1}),
    mov_mr(int64_t{5}, int64_t{-32}, int64_t{8}),
    mov_ri(int64_t{0}, int64_t{7}),
    mov_mr(int64_t{5}, int64_t{-16}, int64_t{0}),
    label(".Lm4b_dd_lp"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-32}),
    mov_rm(int64_t{2}, int64_t{5}, int64_t{-24}),
    cmp_rr(int64_t{1}, int64_t{2}),
    jcc("l", ".Lm4b_dd_st"),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    call("rt_w1s_str_from_cstr"),
    mov_rr(int64_t{7}, int64_t{0}),
    mov_rm(int64_t{6}, int64_t{5}, int64_t{-16}),
    call("rt_b_cons"),
    mov_mr(int64_t{5}, int64_t{-16}, int64_t{0}),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-32}),
    sub_ri(int64_t{1}, int64_t{1}),
    mov_mr(int64_t{5}, int64_t{-32}, int64_t{1}),
    jmp(".Lm4b_dd_lp"),
    label(".Lm4b_dd_st"),
    mov_rm(int64_t{0}, int64_t{5}, int64_t{-16}),
    mov_ripr("rt_user_cli_list", int64_t{0}),
    label(".Lm4b_dd_dn"),
    mov_rr(int64_t{4}, int64_t{5}),
    pop(int64_t{5}),
    ret()
  );
}

/// Emit `m4b_run_cli_call` parsing `--call`, `--arg`, `--int-arg`, `--args`, `--file-arg`, `--jit-aln`, `--bench`, `--out*`, and invoking exports.
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_call_ir(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_air_m4b_tramp_cli_call_ir_a(_x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_air_m4b_tramp_cli_call_ir_b(_x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_air_m4b_tramp_cli_call_ir_c(_x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_air_m4b_tramp_cli_call_ir_d(_x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_air_m4b_tramp_cli_call_ir_e(_x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_air_m4b_tramp_cli_call_ir_f(_x_th_6);
  return xa_air_m4b_tramp_cli_call_ir_g(_x_th_7);
}

/// Segment A of `xa-air-m4b-tramp-cli-call-ir`: emits `m4b_run_cli_call`.
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_call_ir_a(auto acc) {
  return xa_asm(
    acc,
    label("m4b_run_cli_call"),
    push(int64_t{5}),
    mov_rr(int64_t{5}, int64_t{4}),
    push_i(int64_t{3}),
    push_i(int64_t{7}),
    push_i(int64_t{7}),
    push_i(int64_t{7}),
    sub_ri(int64_t{4}, int64_t{48}),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{0}),
    label(".Lm4b_cf_lp"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_dn"),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_dashdash"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lm4b_cf_dn"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_call"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_arg"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_bad"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{0}, int64_t{9}, int64_t{1}),
    mov_ripr("m4b_opt_call_cstr", int64_t{0}),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_arg"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_arg"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_intarg"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_bad"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    call("rt_w1s_str_from_cstr"),
    mov_rr(int64_t{7}, int64_t{0}),
    mov_rm(int64_t{6}, int64_t{5}, int64_t{-16}),
    call("rt_b_cons"),
    mov_mr(int64_t{5}, int64_t{-16}, int64_t{0}),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_intarg"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_intarg"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_args"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_bad"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    mov_mr(int64_t{5}, int64_t{-48}, int64_t{7}),
    call("m4b_cstr_len"),
    mov_rm(int64_t{7}, int64_t{5}, int64_t{-48}),
    mov_rr(int64_t{6}, int64_t{0}),
    call("rt_cstr_to_num"),
    mov_rr(int64_t{7}, int64_t{0}),
    mov_rm(int64_t{6}, int64_t{5}, int64_t{-16}),
    call("rt_b_cons"),
    mov_mr(int64_t{5}, int64_t{-16}, int64_t{0}),
    jmp(".Lm4b_cf_nx")
  );
}

/// Segment B of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_args` .. `.Lm4b_cf_raw`).
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_call_ir_b(auto acc) {
  return xa_asm(
    acc,
    label(".Lm4b_cf_args"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_args"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_bench"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_bad"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    call("rt_w1s_str_from_cstr"),
    mov_rr(int64_t{7}, int64_t{0}),
    call("rt_b_parse_lisp"),
    mov_rr(int64_t{7}, int64_t{0}),
    call("rt_cli_args_list"),
    mov_mr(int64_t{5}, int64_t{-24}, int64_t{0}),
    label(".Lm4b_cfa_lp"),
    mov_rm(int64_t{0}, int64_t{5}, int64_t{-24}),
    mov_rr(int64_t{1}, int64_t{0}),
    and_ri(int64_t{1}, int64_t{7}),
    cmp_ri(int64_t{1}, int64_t{1}),
    jcc("ne", ".Lm4b_cf_nx"),
    mov_rm(int64_t{7}, int64_t{0}, int64_t{7}),
    mov_rm(int64_t{2}, int64_t{0}, int64_t{15}),
    mov_mr(int64_t{5}, int64_t{-24}, int64_t{2}),
    mov_rm(int64_t{6}, int64_t{5}, int64_t{-16}),
    call("rt_b_cons"),
    mov_mr(int64_t{5}, int64_t{-16}, int64_t{0}),
    jmp(".Lm4b_cfa_lp"),
    label(".Lm4b_cf_bench"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_bench"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_gcs"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_bad"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{0}),
    mov_ri(int64_t{1}, int64_t{0}),
    label(".Lm4b_bn_lp"),
    movzx_rx8(int64_t{2}, int64_t{7}, int64_t{1}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", ".Lm4b_bn_dn"),
    sub_ri(int64_t{2}, int64_t{48}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("l", ".Lm4b_cf_bad"),
    cmp_ri(int64_t{2}, int64_t{9}),
    jcc("g", ".Lm4b_cf_bad"),
    imul_rri(int64_t{0}, int64_t{0}, int64_t{10}),
    add_rr(int64_t{0}, int64_t{2}),
    add_ri(int64_t{1}, int64_t{1}),
    cmp_ri(int64_t{1}, int64_t{18}),
    jcc("g", ".Lm4b_cf_bad"),
    jmp(".Lm4b_bn_lp"),
    label(".Lm4b_bn_dn"),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", ".Lm4b_cf_bad"),
    mov_ripr("m4b_opt_bench", int64_t{0}),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_gcs"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_gcstats"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_raw"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_ripr("m4b_opt_gcstats", int64_t{0}),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_raw"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_raw"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_skipgc"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_ripr("m4b_opt_raw", int64_t{0}),
    jmp(".Lm4b_cf_nx")
  );
}

/// Segment C of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_skipgc` .. `.Lm4b_cf_out`).
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_call_ir_c(auto acc) {
  return xa_asm(
    acc,
    label(".Lm4b_cf_skipgc"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_filearg"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lm4b_cf_do_filearg"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_filearg2"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_alnfilearg"),
    label(".Lm4b_cf_do_filearg"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_bad"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    call("rt_cli_file_arg"),
    mov_rr(int64_t{7}, int64_t{0}),
    mov_rm(int64_t{6}, int64_t{5}, int64_t{-16}),
    call("rt_b_cons"),
    mov_mr(int64_t{5}, int64_t{-16}, int64_t{0}),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_alnfilearg"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_alnfilearg"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_alnmanifest"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_bad"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    call("rt_cli_aln_file_arg"),
    mov_rr(int64_t{7}, int64_t{0}),
    mov_rm(int64_t{6}, int64_t{5}, int64_t{-16}),
    call("rt_b_cons"),
    mov_mr(int64_t{5}, int64_t{-16}, int64_t{0}),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_alnmanifest"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_alnmanifest"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_out"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_bad"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    call("rt_cli_aln_manifest"),
    mov_rr(int64_t{7}, int64_t{0}),
    mov_rm(int64_t{6}, int64_t{5}, int64_t{-16}),
    call("rt_b_cons"),
    mov_mr(int64_t{5}, int64_t{-16}, int64_t{0}),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_out"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_out"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_outelf"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_bad"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{0}, int64_t{9}, int64_t{1}),
    mov_ripr("m4b_opt_out_cstr", int64_t{0}),
    jmp(".Lm4b_cf_nx")
  );
}

/// Segment D of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_outelf` .. `.Lm4b_cf_fmtp`).
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_call_ir_d(auto acc) {
  return xa_asm(
    acc,
    label(".Lm4b_cf_outelf"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_outelf"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_outelfhex"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_bad"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{0}, int64_t{9}, int64_t{1}),
    mov_ripr("m4b_opt_outelf_cstr", int64_t{0}),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_outelfhex"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_outelfhex"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_jitaln"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_bad"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{0}, int64_t{9}, int64_t{1}),
    mov_ripr("m4b_opt_outelfhex_cstr", int64_t{0}),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_jitaln"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_jitaln"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_prof"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_bad"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{0}, int64_t{9}, int64_t{1}),
    mov_ripr("m4b_opt_jit_cstr", int64_t{0}),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_prof"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_profile"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_profj"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_ripr("m4b_opt_profile", int64_t{0}),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_profj"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_profjson"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_fmtp"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_ripr("m4b_opt_profile", int64_t{0}),
    mov_ripr("m4b_opt_profjson", int64_t{0}),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_fmtp"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_fmtprog"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_compd"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_ripr("m4b_opt_fmtprog", int64_t{0}),
    jmp(".Lm4b_cf_nx")
  );
}

/// Segment E of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_compd` .. `.Lm4b_cf_sfile`).
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_call_ir_e(auto acc) {
  return xa_asm(
    acc,
    label(".Lm4b_cf_compd"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_compd"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_rinit"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_ripr("m4b_opt_compd", int64_t{0}),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_rinit"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_rinit"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_rstep"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_bad"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{0}, int64_t{9}, int64_t{1}),
    mov_ripr("m4b_opt_rinit", int64_t{0}),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_rstep"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_rstep"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_rreply"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_bad"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{0}, int64_t{9}, int64_t{1}),
    mov_ripr("m4b_opt_rstep", int64_t{0}),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_rreply"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_rreply"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_tsep"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_bad"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{0}, int64_t{9}, int64_t{1}),
    mov_ripr("m4b_opt_rreply", int64_t{0}),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_tsep"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_tsep"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_sfile"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_bad"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{0}, int64_t{9}, int64_t{1}),
    mov_ripr("m4b_opt_tsep", int64_t{0}),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_sfile"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_sfile"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_skgc2"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_bad"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{0}, int64_t{9}, int64_t{1}),
    mov_ripr("m4b_opt_sfile", int64_t{0}),
    jmp(".Lm4b_cf_nx")
  );
}

/// Segment F of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_skgc2` .. `.Lm4b_rc_found`).
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_call_ir_f(auto acc) {
  return xa_asm(
    acc,
    label(".Lm4b_cf_skgc2"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_gcsize"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lm4b_cf_sk1"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_gcthresh"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lm4b_cf_sk1"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    mov_rrip(int64_t{9}, "rt_cli_argv"),
    mov_rx64(int64_t{7}, int64_t{9}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_fl_gcs"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_cf_nx"),
    label(".Lm4b_cf_sk1"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rrip(int64_t{8}, "rt_cli_argc"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ge", ".Lm4b_cf_bad"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    label(".Lm4b_cf_nx"),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-40}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{1}),
    jmp(".Lm4b_cf_lp"),
    label(".Lm4b_cf_dn"),
    mov_rm(int64_t{7}, int64_t{5}, int64_t{-16}),
    call("rt_b_reverse"),
    mov_ripr("rt_cli_call_args", int64_t{0}),
    mov_rrip(int64_t{0}, "m4b_opt_compd"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_rc_chkrepl"),
    call("rt_cli_run_comp_daemon"),
    jmp(".Lm4b_rc_ret"),
    label(".Lm4b_rc_chkrepl"),
    mov_rrip(int64_t{7}, "m4b_opt_rinit"),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", ".Lm4b_rc_chkjit"),
    mov_rrip(int64_t{6}, "m4b_opt_rstep"),
    mov_rrip(int64_t{2}, "m4b_opt_rreply"),
    mov_rrip(int64_t{1}, "m4b_opt_tsep"),
    mov_rrip(int64_t{8}, "m4b_opt_sfile"),
    mov_rrip(int64_t{9}, "m4b_opt_raw"),
    call("rt_cli_run_repl"),
    jmp(".Lm4b_rc_ret"),
    label(".Lm4b_rc_chkjit"),
    mov_rrip(int64_t{7}, "m4b_opt_jit_cstr"),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", ".Lm4b_rc_nojit"),
    call("rt_cli_aln_file_arg"),
    mov_rr(int64_t{7}, int64_t{0}),
    mov_rrip(int64_t{6}, "m4b_opt_call_cstr"),
    mov_rrip(int64_t{2}, "rt_cli_call_args"),
    call("rt_w2s_jit_cli_exec"),
    mov_mr(int64_t{5}, int64_t{-32}, int64_t{0}),
    mov_rrip(int64_t{6}, "m4b_opt_call_cstr"),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", ".Lm4b_rc_ret"),
    jmp(".Lm4b_rc_out"),
    label(".Lm4b_rc_nojit"),
    mov_rrip(int64_t{6}, "m4b_opt_call_cstr"),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", ".Lm4b_rc_ret"),
    lea_rip(int64_t{7}, "xa_exports_table"),
    call("rt_find_export"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lm4b_rc_found"),
    lea_rip(int64_t{7}, "m4b_msg_bad_call"),
    add_ri(int64_t{7}, int64_t{2}),
    call("rt_fatal_str"),
    label(".Lm4b_rc_found"),
    mov_mr(int64_t{5}, int64_t{-64}, int64_t{0}),
    mov_rrip(int64_t{1}, "m4b_opt_bench"),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("g", ".Lm4b_rc_hi"),
    mov_ri(int64_t{1}, int64_t{1})
  );
}

/// Segment G of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_rc_hi` .. `.Lm4b_cf_bad`).
[[nodiscard]] AlVal xa_air_m4b_tramp_cli_call_ir_g(auto acc) {
  return xa_asm(
    acc,
    label(".Lm4b_rc_hi"),
    mov_mr(int64_t{5}, int64_t{-48}, int64_t{1}),
    mov_mr(int64_t{5}, int64_t{-56}, int64_t{1}),
    mov_rrip(int64_t{0}, "m4b_opt_bench"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("le", ".Lm4b_rc_blp"),
    mov_ri(int64_t{0}, int64_t{228}),
    mov_ri(int64_t{7}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_bench_ts0"),
    syscall(),
    label(".Lm4b_rc_blp"),
    mov_rm(int64_t{7}, int64_t{5}, int64_t{-64}),
    mov_rrip(int64_t{6}, "rt_cli_call_args"),
    call("rt_apply_list"),
    mov_mr(int64_t{5}, int64_t{-32}, int64_t{0}),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-56}),
    sub_ri(int64_t{1}, int64_t{1}),
    mov_mr(int64_t{5}, int64_t{-56}, int64_t{1}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("g", ".Lm4b_rc_blp"),
    mov_rrip(int64_t{0}, "m4b_opt_bench"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("le", ".Lm4b_rc_out"),
    mov_ri(int64_t{0}, int64_t{228}),
    mov_ri(int64_t{7}, int64_t{1}),
    lea_rip(int64_t{6}, "m4b_bench_ts1"),
    syscall(),
    mov_rrip(int64_t{0}, "m4b_bench_ts1"),
    mov_rrip(int64_t{1}, "m4b_bench_ts0"),
    sub_rr(int64_t{0}, int64_t{1}),
    mov_ri(int64_t{2}, int64_t{1000000000}),
    imul_rr(int64_t{0}, int64_t{2}),
    lea_rip(int64_t{8}, "m4b_bench_ts1"),
    mov_rm(int64_t{1}, int64_t{8}, int64_t{8}),
    add_rr(int64_t{0}, int64_t{1}),
    lea_rip(int64_t{8}, "m4b_bench_ts0"),
    mov_rm(int64_t{1}, int64_t{8}, int64_t{8}),
    sub_rr(int64_t{0}, int64_t{1}),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-48}),
    mov_ri(int64_t{2}, int64_t{1000}),
    imul_rr(int64_t{1}, int64_t{2}),
    mov_ri(int64_t{2}, int64_t{0}),
    div_r(int64_t{1}),
    mov_ri(int64_t{1}, int64_t{1000}),
    mov_ri(int64_t{2}, int64_t{0}),
    div_r(int64_t{1}),
    mov_mr(int64_t{5}, int64_t{-72}, int64_t{0}),
    mov_mr(int64_t{5}, int64_t{-80}, int64_t{2}),
    mov_ri(int64_t{7}, int64_t{2}),
    lea_rip(int64_t{6}, "m4b_msg_bench_pfx"),
    add_ri(int64_t{6}, int64_t{2}),
    call("rt_write_cstr"),
    mov_rm(int64_t{6}, int64_t{5}, int64_t{-72}),
    mov_ri(int64_t{7}, int64_t{2}),
    call("m4b_write_u64"),
    mov_ri(int64_t{7}, int64_t{2}),
    lea_rip(int64_t{6}, "m4b_msg_dot"),
    add_ri(int64_t{6}, int64_t{2}),
    call("rt_write_cstr"),
    mov_rm(int64_t{6}, int64_t{5}, int64_t{-80}),
    mov_ri(int64_t{7}, int64_t{2}),
    call("m4b_write_u64"),
    mov_ri(int64_t{7}, int64_t{2}),
    lea_rip(int64_t{6}, "m4b_msg_nl"),
    add_ri(int64_t{6}, int64_t{2}),
    call("rt_write_cstr"),
    label(".Lm4b_rc_out"),
    mov_rm(int64_t{7}, int64_t{5}, int64_t{-32}),
    mov_rrip(int64_t{6}, "m4b_opt_fmtprog"),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", ".Lm4b_rc_raw"),
    mov_ri(int64_t{6}, int64_t{2}),
    jmp(".Lm4b_rc_emit"),
    label(".Lm4b_rc_raw"),
    mov_rrip(int64_t{6}, "m4b_opt_raw"),
    label(".Lm4b_rc_emit"),
    mov_rrip(int64_t{2}, "m4b_opt_out_cstr"),
    mov_rrip(int64_t{1}, "m4b_opt_outelf_cstr"),
    mov_rrip(int64_t{8}, "m4b_opt_outelfhex_cstr"),
    call("rt_cli_emit_result"),
    call("rt_w2s_jit_cli_cleanup"),
    label(".Lm4b_rc_ret"),
    mov_rr(int64_t{4}, int64_t{5}),
    pop(int64_t{5}),
    ret(),
    label(".Lm4b_cf_bad"),
    mov_ri(int64_t{7}, int64_t{2}),
    lea_rip(int64_t{6}, "m4b_msg_bad_cli"),
    add_ri(int64_t{6}, int64_t{2}),
    call("rt_write_cstr"),
    mov_ri(int64_t{7}, int64_t{2}),
    mov_ri(int64_t{0}, int64_t{231}),
    syscall()
  );
}

/// Emit shared x86-64 out-of-line slow half `rt_x64_wr_slow(r10=obj) -> r10=0|1` of `rt_w1d_vec_writable` (0 pushes,
/// clobbers only r10/r11/RFLAGS; works in both gs: and tc-r15 modes).
// local
[[nodiscard]] AlVal xa_air_m4b_tramp_wr_slow_onto(auto acc) {
  return xa_asm(
    acc,
    label("rt_x64_wr_slow"),
    mov_rr(int64_t{11}, int64_t{10}),
    mov_rgs(int64_t{10}, int64_t{65488}),
    test_rr(int64_t{10}, int64_t{10}),
    jcc("ne", ".Lm4b_wrs_no"),
    mov_rgs(int64_t{10}, int64_t{65496}),
    test_rr(int64_t{10}, int64_t{10}),
    jcc("ne", ".Lm4b_wrs_no"),
    mov_rgs(int64_t{10}, int64_t{320}),
    test_rr(int64_t{10}, int64_t{10}),
    jcc("e", ".Lm4b_wrs_sbok"),
    cmp_ri(int64_t{10}, int64_t{3}),
    jcc("ne", ".Lm4b_wrs_no"),
    label(".Lm4b_wrs_sbok"),
    mov_rgs(int64_t{10}, int64_t{40}),
    cmp_rr(int64_t{11}, int64_t{10}),
    jcc("b", ".Lm4b_wrs_slab"),
    mov_rgs(int64_t{10}, int64_t{56}),
    cmp_rr(int64_t{11}, int64_t{10}),
    jcc("b", ".Lm4b_wrs_yes"),
    label(".Lm4b_wrs_slab"),
    mov_rr(int64_t{10}, int64_t{11}),
    and_ri(int64_t{10}, int64_t{4095}),
    cmp_ri(int64_t{10}, int64_t{16}),
    jcc("ne", ".Lm4b_wrs_no"),
    mov_rm(int64_t{10}, int64_t{11}, int64_t{0}),
    and_ri(int64_t{10}, int64_t{4}),
    test_rr(int64_t{10}, int64_t{10}),
    jcc("e", ".Lm4b_wrs_no"),
    mov_rm(int64_t{10}, int64_t{11}, int64_t{-8}),
    cmp_ri(int64_t{10}, int64_t{1}),
    jcc("ne", ".Lm4b_wrs_no"),
    mov_rm(int64_t{10}, int64_t{11}, int64_t{0}),
    shr_ri(int64_t{10}, int64_t{8}),
    add_rr(int64_t{10}, int64_t{11}),
    mov_rm(int64_t{10}, int64_t{10}, int64_t{0}),
    test_rr(int64_t{10}, int64_t{10}),
    jcc("ne", ".Lm4b_wrs_no"),
    label(".Lm4b_wrs_yes"),
    mov_ri(int64_t{10}, int64_t{1}),
    ret(),
    label(".Lm4b_wrs_no"),
    xor_rr(int64_t{10}, int64_t{10}),
    ret()
  );
}

/// Emit M4b `rt_gc_entry` (when `gc-p`), `rt_x64_wr_slow` (when `wr-p`), `rt_call_clo`, `rt_tail_guard*`, `rt_call_clo_vec`.
[[nodiscard]] AlVal xa_air_m4b_tramp_clo_ir_shaken(auto acc, auto tc_r15_p, auto gc_p, auto tguard_p, auto cvec_p, auto wr_p) {
  const auto a00 = [&]() -> AlVal {
    if (!al_truthy(gc_p)) {
      return acc;
    } else if (al_truthy(tc_r15_p)) {
      return xa_asm(
        acc,
        label("rt_gc_entry"),
        push(int64_t{5}),
        mov_rr(int64_t{5}, int64_t{4}),
        push_i(int64_t{2}),
        push(int64_t{3}),
        push(int64_t{14}),
        call("rt_gc_run"),
        pop(int64_t{14}),
        pop(int64_t{3}),
        mov_rr(int64_t{4}, int64_t{5}),
        pop(int64_t{5}),
        ret()
      );
    } else {
      return xa_asm(
        acc,
        label("rt_gc_entry"),
        push(int64_t{5}),
        mov_rr(int64_t{5}, int64_t{4}),
        push_i(int64_t{3}),
        push(int64_t{3}),
        push(int64_t{14}),
        push(int64_t{15}),
        call("rt_gc_run"),
        pop(int64_t{15}),
        pop(int64_t{14}),
        pop(int64_t{3}),
        mov_rr(int64_t{4}, int64_t{5}),
        pop(int64_t{5}),
        ret()
      );
    }
  }();
  const auto a0 = al_if(al_truthy(wr_p), [&]() { return xa_air_m4b_tramp_wr_slow_onto(a00); }, [&]() { return a00; });
  const auto a1 = xa_air_m4b_tramp_clo_ir_core_a(a0);
  const auto a2 = al_if(al_truthy(tguard_p), [&]() { return xa_air_rt_emit_tail_guard_x64_onto(a1); }, [&]() { return a1; });
  if (al_truthy(cvec_p)) {
    return xa_air_m4b_tramp_clo_ir_opts_b(a2);
  } else {
    return a2;
  }
}

/// Emit M4b `rt_gc_entry`, `rt_x64_wr_slow`, `rt_call_clo`, and `rt_call_clo_vec` with optional tc-r15 2-root GC mode.
[[nodiscard]] AlVal xa_air_m4b_tramp_clo_ir_opts(auto acc, auto tc_r15_p) {
  return xa_air_m4b_tramp_clo_ir_shaken(acc, tc_r15_p, true, true, true, true);
}

/// Segment A core of `rt_call_clo` (without `rt_tail_guard`, emitted conditionally by caller).
[[nodiscard]] AlVal xa_air_m4b_tramp_clo_ir_core_a(auto acc) {
  return xa_asm(
    acc,
    label("rt_call_clo"),
    mov_rr(int64_t{0}, int64_t{7}),
    and_ri(int64_t{0}, int64_t{7}),
    cmp_ri(int64_t{0}, int64_t{4}),
    jcc("ne", "rt_err_notfn"),
    mov_rr(int64_t{10}, int64_t{7}),
    mov_rm(int64_t{11}, int64_t{10}, int64_t{4}),
    mov_rm(int64_t{0}, int64_t{10}, int64_t{12}),
    cmp_ri(int64_t{0}, int64_t{-1}),
    jcc("ne", ".Lm4b_cclo_chk"),
    mov_rr(int64_t{7}, int64_t{6}),
    mov_rr(int64_t{6}, int64_t{2}),
    jmp_r(int64_t{11}),
    label(".Lm4b_cclo_chk"),
    cmp_rr(int64_t{0}, int64_t{6}),
    jcc("ne", "rt_err_arity_clo"),
    label(".Lm4b_cclo_unpack"),
    cmp_ri(int64_t{6}, int64_t{6}),
    jcc("le", ".Lm4b_cclo_regs"),
    mov_rgs(int64_t{8}, int64_t{0}),
    add_ri(int64_t{8}, int64_t{512}),
    mov_rr(int64_t{1}, int64_t{6}),
    sub_ri(int64_t{1}, int64_t{6}),
    cmp_ri(int64_t{1}, int64_t{1024}),
    jcc("a", "rt_err_arity"),
    mov_gsr(int64_t{200}, int64_t{1}),
    mov_ri(int64_t{9}, int64_t{0}),
    label(".Lm4b_cclo_xlp"),
    cmp_rr(int64_t{9}, int64_t{1}),
    jcc("ae", ".Lm4b_cclo_regs"),
    mov_rr(int64_t{0}, int64_t{9}),
    add_ri(int64_t{0}, int64_t{6}),
    mov_rx64(int64_t{7}, int64_t{2}, int64_t{0}),
    mov_xr64(int64_t{8}, int64_t{9}, int64_t{7}),
    add_ri(int64_t{9}, int64_t{1}),
    jmp(".Lm4b_cclo_xlp"),
    label(".Lm4b_cclo_regs"),
    mov_rr(int64_t{0}, int64_t{2}),
    cmp_ri(int64_t{6}, int64_t{1}),
    jcc("l", ".Lm4b_cclo_go"),
    mov_rm(int64_t{7}, int64_t{0}, int64_t{0}),
    cmp_ri(int64_t{6}, int64_t{2}),
    jcc("l", ".Lm4b_cclo_go"),
    mov_rr(int64_t{1}, int64_t{6}),
    mov_rm(int64_t{6}, int64_t{0}, int64_t{8}),
    cmp_ri(int64_t{1}, int64_t{3}),
    jcc("l", ".Lm4b_cclo_go"),
    mov_rm(int64_t{2}, int64_t{0}, int64_t{16}),
    cmp_ri(int64_t{1}, int64_t{4}),
    jcc("l", ".Lm4b_cclo_go"),
    cmp_ri(int64_t{1}, int64_t{5}),
    jcc("l", ".Lm4b_cclo_4"),
    mov_rm(int64_t{8}, int64_t{0}, int64_t{32}),
    cmp_ri(int64_t{1}, int64_t{6}),
    jcc("l", ".Lm4b_cclo_4"),
    mov_rm(int64_t{9}, int64_t{0}, int64_t{40}),
    label(".Lm4b_cclo_4"),
    mov_rm(int64_t{1}, int64_t{0}, int64_t{24}),
    label(".Lm4b_cclo_go"),
    jmp_r(int64_t{11})
  );
}

/// Segment A of `xa-air-m4b-tramp-clo-ir-opts`: emits `rt_call_clo` plus `rt_tail_guard`.
[[nodiscard]] AlVal xa_air_m4b_tramp_clo_ir_opts_a(auto acc) {
  return xa_air_rt_emit_tail_guard_x64_onto(xa_air_m4b_tramp_clo_ir_core_a(acc));
}

/// Segment B of `xa-air-m4b-tramp-clo-ir-opts`: emits `rt_call_clo_vec`.
[[nodiscard]] AlVal xa_air_m4b_tramp_clo_ir_opts_b(auto acc) {
  return xa_asm(
    acc,
    label("rt_call_clo_vec"),
    mov_rr(int64_t{0}, int64_t{7}),
    and_ri(int64_t{0}, int64_t{7}),
    cmp_ri(int64_t{0}, int64_t{4}),
    jcc("ne", "rt_err_notfn"),
    mov_rr(int64_t{0}, int64_t{6}),
    and_ri(int64_t{0}, int64_t{7}),
    cmp_ri(int64_t{0}, int64_t{5}),
    jcc("ne", "rt_err_type"),
    mov_rm(int64_t{0}, int64_t{6}, int64_t{-5}),
    and_ri(int64_t{0}, int64_t{248}),
    cmp_ri(int64_t{0}, int64_t{104}),
    jcc("ne", "rt_err_type"),
    mov_rr(int64_t{10}, int64_t{7}),
    mov_rm(int64_t{11}, int64_t{10}, int64_t{4}),
    mov_rm(int64_t{0}, int64_t{10}, int64_t{12}),
    mov_rm(int64_t{2}, int64_t{6}, int64_t{3}),
    lea_rm(int64_t{6}, int64_t{6}, int64_t{11}),
    cmp_ri(int64_t{0}, int64_t{-1}),
    jcc("e", ".Lm4b_ccv_var"),
    cmp_rr(int64_t{0}, int64_t{2}),
    jcc("ne", ".Lm4b_ccv_arerr"),
    mov_rr(int64_t{0}, int64_t{6}),
    mov_rr(int64_t{6}, int64_t{2}),
    mov_rr(int64_t{2}, int64_t{0}),
    jmp(".Lm4b_cclo_unpack"),
    label(".Lm4b_ccv_arerr"),
    mov_rr(int64_t{6}, int64_t{2}),
    jmp("rt_err_arity_clo"),
    label(".Lm4b_ccv_var"),
    cmp_ri(int64_t{2}, int64_t{1030}),
    jcc("a", "rt_prim_oob"),
    mov_rr(int64_t{0}, int64_t{2}),
    shl_ri(int64_t{0}, int64_t{3}),
    add_ri(int64_t{0}, int64_t{32}),
    mov_rgs(int64_t{8}, int64_t{504}),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", ".Lm4b_ccv_stk"),
    add_rr(int64_t{8}, int64_t{0}),
    cmp_rr(int64_t{4}, int64_t{8}),
    jcc("be", "rt_sb_stack_err"),
    label(".Lm4b_ccv_stk"),
    push(int64_t{5}),
    mov_rr(int64_t{5}, int64_t{4}),
    mov_rr(int64_t{1}, int64_t{2}),
    or_ri(int64_t{1}, int64_t{1}),
    push(int64_t{1}),
    mov_rr(int64_t{0}, int64_t{1}),
    shl_ri(int64_t{0}, int64_t{3}),
    sub_rr(int64_t{4}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{7}),
    mov_mr(int64_t{5}, int64_t{-16}, int64_t{0}),
    mov_ri(int64_t{8}, int64_t{0}),
    label(".Lm4b_ccv_cp"),
    cmp_rr(int64_t{8}, int64_t{2}),
    jcc("ae", ".Lm4b_ccv_call"),
    mov_rx64(int64_t{0}, int64_t{6}, int64_t{8}),
    mov_xr64(int64_t{4}, int64_t{8}, int64_t{0}),
    add_ri(int64_t{8}, int64_t{1}),
    jmp(".Lm4b_ccv_cp"),
    label(".Lm4b_ccv_call"),
    mov_rr(int64_t{7}, int64_t{2}),
    mov_rr(int64_t{6}, int64_t{4}),
    call_r(int64_t{11}),
    mov_rgs(int64_t{11}, int64_t{224}),
    cmp_rr(int64_t{11}, int64_t{4}),
    jcc("ne", ".Lm4b_ccv_nomv"),
    lea_rm(int64_t{11}, int64_t{5}, int64_t{16}),
    mov_gsr(int64_t{224}, int64_t{11}),
    label(".Lm4b_ccv_nomv"),
    mov_rr(int64_t{4}, int64_t{5}),
    pop(int64_t{5}),
    ret()
  );
}

/// Emit default SysV M4b `rt_gc_entry`, `rt_call_clo`, and `rt_call_clo_vec` trampolines.
[[nodiscard]] AlVal xa_air_m4b_tramp_clo_ir(auto acc) {
  return xa_air_m4b_tramp_clo_ir_opts(acc, nullptr);
}

/// Emit M4b structured unwind and error-trapping trampolines: `rt_catch_barrier`, `rt_unwind_return`, and `rt_b_xa_try`.
[[nodiscard]] AlVal xa_air_m4b_tramp_try_unwind_ir(auto acc) {
  return xa_air_m4b_tramp_try_unwind_ir_opts(acc, nullptr);
}

/// Argument-order adapter of xa-air-m4b-tramp-try-unwind-ir-opts for `->>` pipelines.
[[nodiscard]] AlVal xa_air_m4b_tramp_try_unwind_ir_opts_acc(auto ffi_p, auto acc) {
  return xa_air_m4b_tramp_try_unwind_ir_opts(acc, ffi_p);
}

/// Emit the M4b unwind and try trampolines. ffi-p (relocatable objects with C FFI or --lib) also saves TC[70064]
/// (ffi-cleanup-top) at try entry and, when the try catches a trap, unwinds the c-str buffers marshaled inside the
/// thunk back to that saved top (static builds never marshal C strings and keep the plain trampoline).
[[nodiscard]] AlVal xa_air_m4b_tramp_try_unwind_ir_opts(auto acc, auto ffi_p) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_air_m4b_tramp_try_ir_a(_x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_air_m4b_tramp_try_ffi_save(ffi_p, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_air_m4b_tramp_try_ir_b(_x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_air_m4b_tramp_try_ffi_unwind(ffi_p, _x_th_4);
  return xa_air_m4b_tramp_try_ir_c(_x_th_5);
}

/// Try trampoline segment A: rt_catch_barrier, rt_bad_ret, rt_unwind_return, and rt_b_xa_try entry through the
/// TC state saves into its frame.
[[nodiscard]] AlVal xa_air_m4b_tramp_try_ir_a(auto acc) {
  return xa_asm(
    acc,
    label("rt_catch_barrier"),
    push(int64_t{0}),
    push(int64_t{1}),
    push(int64_t{2}),
    mov_rgs(int64_t{1}, int64_t{208}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", ".Lm4b_cb_zero"),
    lea_rm(int64_t{2}, int64_t{1}, int64_t{32}),
    mov_rgs(int64_t{0}, int64_t{0}),
    add_ri(int64_t{0}, int64_t{63392}),
    cmp_rr(int64_t{2}, int64_t{0}),
    jcc("ne", ".Lm4b_cb_nj"),
    mov_rgs(int64_t{2}, int64_t{0}),
    add_ri(int64_t{2}, int64_t{66624}),
    jmp(".Lm4b_cb_push"),
    label(".Lm4b_cb_nj"),
    cmp_rr(int64_t{2}, int64_t{0}),
    jcc("b", ".Lm4b_cb_push"),
    mov_rgs(int64_t{0}, int64_t{0}),
    add_ri(int64_t{0}, int64_t{69632}),
    cmp_rr(int64_t{2}, int64_t{0}),
    jcc("ae", "rt_err_catch_depth"),
    jmp(".Lm4b_cb_push"),
    label(".Lm4b_cb_zero"),
    mov_rgs(int64_t{2}, int64_t{0}),
    add_ri(int64_t{2}, int64_t{8704}),
    label(".Lm4b_cb_push"),
    mov_mr(int64_t{2}, int64_t{0}, int64_t{1}),
    mov_mr(int64_t{2}, int64_t{8}, int64_t{5}),
    lea_rm(int64_t{0}, int64_t{4}, int64_t{32}),
    mov_mr(int64_t{2}, int64_t{16}, int64_t{0}),
    lea_rip(int64_t{0}, "rt_bad_ret"),
    mov_mr(int64_t{2}, int64_t{24}, int64_t{0}),
    mov_gsr(int64_t{208}, int64_t{2}),
    pop(int64_t{2}),
    pop(int64_t{1}),
    pop(int64_t{0}),
    ret(),
    label("rt_bad_ret"),
    lea_rip(int64_t{7}, "m4b_msg_bad_ret"),
    add_ri(int64_t{7}, int64_t{2}),
    jmp("rt_fatal_str"),
    label("rt_unwind_return"),
    mov_rgs(int64_t{9}, int64_t{208}),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", "rt_bad_ret"),
    mov_rgs(int64_t{0}, int64_t{65496}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_ur_noar"),
    push(int64_t{7}),
    push(int64_t{9}),
    mov_rr(int64_t{10}, int64_t{4}),
    and_ri(int64_t{4}, int64_t{-16}),
    push(int64_t{10}),
    sub_ri(int64_t{4}, int64_t{8}),
    mov_rm(int64_t{7}, int64_t{9}, int64_t{8}),
    mov_rr(int64_t{6}, int64_t{9}),
    call("rt_arena_unwind_to"),
    add_ri(int64_t{4}, int64_t{8}),
    pop(int64_t{10}),
    mov_rr(int64_t{4}, int64_t{10}),
    pop(int64_t{9}),
    pop(int64_t{7}),
    label(".Lm4b_ur_noar"),
    mov_rm(int64_t{10}, int64_t{9}, int64_t{0}),
    mov_gsr(int64_t{208}, int64_t{10}),
    mov_rm(int64_t{5}, int64_t{9}, int64_t{8}),
    mov_rm(int64_t{4}, int64_t{9}, int64_t{16}),
    mov_ri(int64_t{11}, int64_t{0}),
    mov_gsr(int64_t{224}, int64_t{11}),
    mov_rm(int64_t{11}, int64_t{9}, int64_t{24}),
    mov_rr(int64_t{0}, int64_t{7}),
    jmp_r(int64_t{11}),
    label("rt_b_xa_try"),
    mov_rgs(int64_t{0}, int64_t{320}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_try_mok"),
    cmp_ri(int64_t{0}, int64_t{3}),
    jcc("ne", ".Lm4b_try_nested"),
    label(".Lm4b_try_mok"),
    mov_rr(int64_t{0}, int64_t{7}),
    and_ri(int64_t{0}, int64_t{7}),
    cmp_ri(int64_t{0}, int64_t{4}),
    jcc("ne", ".Lm4b_try_notfn"),
    mov_rgs(int64_t{0}, int64_t{504}),
    cmp_rr(int64_t{4}, int64_t{0}),
    jcc("be", "rt_sb_stack_err"),
    push(int64_t{5}),
    mov_rr(int64_t{5}, int64_t{4}),
    push_i(int64_t{5}),
    push(int64_t{3}),
    push(int64_t{14}),
    push(int64_t{15}),
    push(int64_t{7}),
    push_i(int64_t{7}),
    sub_ri(int64_t{4}, int64_t{176}),
    mov_rgs(int64_t{8}, int64_t{320}),
    mov_mr(int64_t{5}, int64_t{-56}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{344}),
    mov_mr(int64_t{5}, int64_t{-64}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{352}),
    mov_mr(int64_t{5}, int64_t{-72}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{360}),
    mov_mr(int64_t{5}, int64_t{-80}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{376}),
    mov_mr(int64_t{5}, int64_t{-88}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{384}),
    mov_mr(int64_t{5}, int64_t{-96}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{392}),
    mov_mr(int64_t{5}, int64_t{-104}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{208}),
    mov_mr(int64_t{5}, int64_t{-112}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{224}),
    mov_mr(int64_t{5}, int64_t{-120}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{504}),
    mov_mr(int64_t{5}, int64_t{-128}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{65496}),
    mov_mr(int64_t{5}, int64_t{-136}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{496}),
    mov_mr(int64_t{5}, int64_t{-144}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{63400}),
    mov_mr(int64_t{5}, int64_t{-152}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{65528}),
    mov_mr(int64_t{5}, int64_t{-160}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{69696}),
    mov_mr(int64_t{5}, int64_t{-168}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{63408}),
    mov_mr(int64_t{5}, int64_t{-176}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{69656}),
    mov_mr(int64_t{5}, int64_t{-184}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{69664}),
    mov_mr(int64_t{5}, int64_t{-192}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{69672}),
    mov_mr(int64_t{5}, int64_t{-200}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{69680}),
    mov_mr(int64_t{5}, int64_t{-208}, int64_t{8}),
    mov_rgs(int64_t{8}, int64_t{69688}),
    mov_mr(int64_t{5}, int64_t{-216}, int64_t{8})
  );
}

/// Save TC[70064] (ffi-cleanup-top) into the free try-frame slot [rbp-224] when ffi-p.
[[nodiscard]] AlVal xa_air_m4b_tramp_try_ffi_save(auto ffi_p, auto acc) {
  if (al_truthy(ffi_p)) {
    return xa_asm(
      acc,
      mov_rgs(int64_t{8}, int64_t{70064}),
      mov_mr(int64_t{5}, int64_t{-224}, int64_t{8})
    );
  } else {
    return acc;
  }
}

/// Try trampoline segment B: catch barrier and handler install, thunk call, normal-return restore, and the
/// rt_try_catch TC restore.
[[nodiscard]] AlVal xa_air_m4b_tramp_try_ir_b(auto acc) {
  return xa_asm(
    acc,
    call("rt_catch_barrier"),
    mov_gsr(int64_t{344}, int64_t{5}),
    mov_gsr(int64_t{352}, int64_t{4}),
    lea_rip(int64_t{0}, "rt_try_catch"),
    mov_gsr(int64_t{360}, int64_t{0}),
    mov_gsr(int64_t{376}, int64_t{3}),
    mov_gsr(int64_t{384}, int64_t{14}),
    mov_gsr(int64_t{392}, int64_t{15}),
    mov_ri(int64_t{0}, int64_t{0}),
    mov_gsr(int64_t{69656}, int64_t{0}),
    mov_gsr(int64_t{69664}, int64_t{0}),
    mov_gsr(int64_t{69672}, int64_t{0}),
    mov_gsr(int64_t{69680}, int64_t{0}),
    mov_gsr(int64_t{69688}, int64_t{0}),
    mov_gsr(int64_t{69696}, int64_t{0}),
    mov_rgs(int64_t{0}, int64_t{400}),
    mov_gsr(int64_t{63408}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{4}),
    sub_ri(int64_t{0}, int64_t{1048576}),
    cmp_rr(int64_t{0}, int64_t{4}),
    jcc("b", ".Lm4b_try_nw"),
    mov_ri(int64_t{0}, int64_t{0}),
    label(".Lm4b_try_nw"),
    mov_rgs(int64_t{1}, int64_t{504}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", ".Lm4b_try_fok"),
    cmp_rr(int64_t{0}, int64_t{1}),
    jcc("ae", ".Lm4b_try_fok"),
    mov_rr(int64_t{0}, int64_t{1}),
    label(".Lm4b_try_fok"),
    mov_gsr(int64_t{504}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{3}),
    mov_gsr(int64_t{320}, int64_t{0}),
    mov_rm(int64_t{7}, int64_t{5}, int64_t{-40}),
    mov_ri(int64_t{6}, int64_t{0}),
    mov_rr(int64_t{2}, int64_t{4}),
    call("rt_call_clo"),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{0}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-56}),
    mov_gsr(int64_t{320}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-64}),
    mov_gsr(int64_t{344}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-72}),
    mov_gsr(int64_t{352}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-80}),
    mov_gsr(int64_t{360}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-88}),
    mov_gsr(int64_t{376}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-96}),
    mov_gsr(int64_t{384}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-104}),
    mov_gsr(int64_t{392}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-112}),
    mov_gsr(int64_t{208}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-120}),
    mov_gsr(int64_t{224}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-128}),
    mov_gsr(int64_t{504}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-144}),
    mov_gsr(int64_t{496}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-152}),
    mov_gsr(int64_t{63400}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-160}),
    mov_gsr(int64_t{65528}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-168}),
    mov_gsr(int64_t{69696}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-176}),
    mov_gsr(int64_t{63408}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-184}),
    mov_gsr(int64_t{69656}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-192}),
    mov_gsr(int64_t{69664}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-200}),
    mov_gsr(int64_t{69672}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-208}),
    mov_gsr(int64_t{69680}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-216}),
    mov_gsr(int64_t{69688}, int64_t{8}),
    mov_ri(int64_t{8}, int64_t{0}),
    mov_gsr(int64_t{200}, int64_t{8}),
    lea_rip(int64_t{7}, "m4b_str_ok_raw"),
    mov_ri(int64_t{6}, int64_t{2}),
    call("rt_intern_buf"),
    mov_mr(int64_t{5}, int64_t{-48}, int64_t{0}),
    jmp(".Lm4b_try_mkvec"),
    label("rt_try_catch"),
    mov_rm(int64_t{3}, int64_t{5}, int64_t{-16}),
    mov_rm(int64_t{14}, int64_t{5}, int64_t{-24}),
    mov_rm(int64_t{15}, int64_t{5}, int64_t{-32}),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{0}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-56}),
    mov_gsr(int64_t{320}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-64}),
    mov_gsr(int64_t{344}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-72}),
    mov_gsr(int64_t{352}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-80}),
    mov_gsr(int64_t{360}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-88}),
    mov_gsr(int64_t{376}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-96}),
    mov_gsr(int64_t{384}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-104}),
    mov_gsr(int64_t{392}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-112}),
    mov_gsr(int64_t{208}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-120}),
    mov_gsr(int64_t{224}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-128}),
    mov_gsr(int64_t{504}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-144}),
    mov_gsr(int64_t{496}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-152}),
    mov_gsr(int64_t{63400}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-160}),
    mov_gsr(int64_t{65528}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-168}),
    mov_gsr(int64_t{69696}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-176}),
    mov_gsr(int64_t{63408}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-184}),
    mov_gsr(int64_t{69656}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-192}),
    mov_gsr(int64_t{69664}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-200}),
    mov_gsr(int64_t{69672}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-208}),
    mov_gsr(int64_t{69680}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-216}),
    mov_gsr(int64_t{69688}, int64_t{8}),
    mov_ri(int64_t{8}, int64_t{0}),
    mov_gsr(int64_t{200}, int64_t{8})
  );
}

/// On a caught trap, unwind the c-str cleanup list back to the top saved at try entry when ffi-p.
[[nodiscard]] AlVal xa_air_m4b_tramp_try_ffi_unwind(auto ffi_p, auto acc) {
  if (al_truthy(ffi_p)) {
    return xa_asm(
      acc,
      mov_rgs(int64_t{0}, int64_t{70064}),
      mov_rm(int64_t{7}, int64_t{5}, int64_t{-224}),
      cmp_rr(int64_t{0}, int64_t{7}),
      jcc("e", ".Lm4b_try_noffi"),
      call("rt_ffi_cleanup_unwind"),
      label(".Lm4b_try_noffi")
    );
  } else {
    return acc;
  }
}

/// Try trampoline segment C: arena unwind, result vector build, epilogue, and the error entry stubs.
[[nodiscard]] AlVal xa_air_m4b_tramp_try_ir_c(auto acc) {
  return xa_asm(
    acc,
    mov_rgs(int64_t{0}, int64_t{65496}),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-136}),
    cmp_rr(int64_t{0}, int64_t{1}),
    jcc("be", ".Lm4b_try_noar"),
    mov_rr(int64_t{7}, int64_t{5}),
    mov_ri(int64_t{6}, int64_t{0}),
    call("rt_arena_unwind_to"),
    label(".Lm4b_try_noar"),
    lea_rip(int64_t{7}, "m4b_str_err_raw"),
    mov_ri(int64_t{6}, int64_t{3}),
    call("rt_intern_buf"),
    mov_mr(int64_t{5}, int64_t{-48}, int64_t{0}),
    label(".Lm4b_try_mkvec"),
    mov_ri(int64_t{7}, int64_t{2}),
    lea_rm(int64_t{6}, int64_t{5}, int64_t{-48}),
    call("rt_b_vec"),
    mov_rm(int64_t{3}, int64_t{5}, int64_t{-16}),
    mov_rm(int64_t{14}, int64_t{5}, int64_t{-24}),
    mov_rm(int64_t{15}, int64_t{5}, int64_t{-32}),
    mov_rr(int64_t{4}, int64_t{5}),
    pop(int64_t{5}),
    ret(),
    label(".Lm4b_try_notfn"),
    lea_rip(int64_t{7}, "m4b_msg_bad_try"),
    add_ri(int64_t{7}, int64_t{2}),
    jmp("rt_fatal_str"),
    label(".Lm4b_try_nested"),
    lea_rip(int64_t{7}, "m4b_msg_sb_try"),
    add_ri(int64_t{7}, int64_t{2}),
    jmp("rt_fatal_str")
  );
}

/// Drop the first n elements of list xs (tail-recursive).
[[nodiscard]] AlVal xa_air_m4b_drop_n(auto n, auto xs) {
  if ((n <= int64_t{0}) || al_is_null(xs)) {
    return xs;
  } else {
    return xa_air_m4b_drop_n((n - int64_t{1}), al_tail(xs));
  }
}

/// Patch forward numeric M4b try/unwind IR for tc-r15: push 15 (18 15) becomes push-i 7 (20 7); r15 save/reload is dropped.
/// The 14-instruction realigned arena-unwind call of rt_unwind_return (push rdi; push r9; ...; pop rdi) becomes a call
/// to rt_m4b_ur_arena_r15, an rbp-framed helper whose Win64 SEH record can describe its dynamic stack alignment.
[[nodiscard]] AlVal xa_air_m4b_patch_r15_try_loop(auto ir, auto acc) {
  if (al_is_null(ir)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(ir);
    if (al_equal(ins, al_list(int64_t{18}, int64_t{15}))) {
      return xa_air_m4b_patch_r15_try_loop(
        al_tail(ir),
        al_cons(al_list(int64_t{20}, int64_t{7}), acc)
      );
    } else if (al_equal(ins, al_list(int64_t{18}, int64_t{7})) &&
      al_is_pair(al_tail(ir)) &&
      al_equal(al_head(al_tail(ir)), al_list(int64_t{18}, int64_t{9})) &&
      al_equal(al_nth(int64_t{8}, ir), al_list(int64_t{9}, "rt_arena_unwind_to")) &&
      al_equal(al_nth(int64_t{13}, ir), al_list(int64_t{19}, int64_t{7}))) {
      return xa_air_m4b_patch_r15_try_loop(
        xa_air_m4b_drop_n(int64_t{14}, ir),
        al_cons(al_list(int64_t{9}, "rt_m4b_ur_arena_r15"), acc)
      );
    } else if (al_equal(ins, al_list(int64_t{71}, int64_t{392}, int64_t{15})) ||
      al_equal(ins, al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}))) {
      return xa_air_m4b_patch_r15_try_loop(al_tail(ir), acc);
    } else {
      return xa_air_m4b_patch_r15_try_loop(al_tail(ir), al_cons(ins, acc));
    }
  }
}

/// Take instructions from forward IR `ir` up to `(0 stop-lbl)`, returning reversed onto `acc`.
// local
[[nodiscard]] AlVal xa_air_m4b_take_until_lbl(auto ir, auto stop_lbl, auto acc) {
  if (al_is_null(ir)) {
    return acc;
  } else if (al_is_pair(al_head(ir)) &&
    (al_head(al_head(ir)) == int64_t{0}) &&
    al_equal(al_nth(int64_t{1}, al_head(ir)), stop_lbl)) {
    return acc;
  } else {
    return xa_air_m4b_take_until_lbl(al_tail(ir), stop_lbl, al_cons(al_head(ir), acc));
  }
}

/// Emit only `rt_catch_barrier`, `rt_bad_ret`, and `rt_unwind_return` (without `rt_b_xa_try`), honoring `tc-r15-p`.
[[nodiscard]] AlVal xa_air_m4b_tramp_catch_only_ir_td(auto acc, auto tc_r15_p) {
  const auto fwd = al_reverse(xa_air_m4b_take_until_lbl(
    al_reverse(xa_air_m4b_tramp_try_ir_a(nullptr)),
    "rt_b_xa_try",
    nullptr
  ));
  if (al_truthy(tc_r15_p)) {
    return xa_asm(
      xa_rev_prepend(xa_air_m4b_patch_r15_try_loop(fwd, nullptr), acc),
      label("rt_m4b_ur_arena_r15"),
      push(int64_t{5}),
      mov_rr(int64_t{5}, int64_t{4}),
      push(int64_t{7}),
      push(int64_t{9}),
      and_ri(int64_t{4}, int64_t{-16}),
      mov_rm(int64_t{7}, int64_t{9}, int64_t{8}),
      mov_rr(int64_t{6}, int64_t{9}),
      call("rt_arena_unwind_to"),
      lea_rm(int64_t{4}, int64_t{5}, int64_t{-16}),
      pop(int64_t{9}),
      pop(int64_t{7}),
      pop(int64_t{5}),
      ret()
    );
  } else {
    return xa_rev_prepend(fwd, acc);
  }
}

/// Emit M4b try/unwind trampolines with optional tc-r15 2-root mode (preserving exact stack frame offsets); ffi-p
/// selects the try trampoline that also unwinds c-str FFI buffers (see xa-air-m4b-tramp-try-unwind-ir-opts).
[[nodiscard]] AlVal xa_air_m4b_tramp_try_unwind_ir_td(auto acc, auto tc_r15_p, auto ffi_p) {
  if (al_truthy(tc_r15_p)) {
    return xa_asm(
      xa_rev_prepend(
        xa_air_m4b_patch_r15_try_loop(
          al_reverse(xa_air_m4b_tramp_try_unwind_ir_opts(nullptr, ffi_p)),
          nullptr
        ),
        acc
      ),
      label("rt_m4b_ur_arena_r15"),
      push(int64_t{5}),
      mov_rr(int64_t{5}, int64_t{4}),
      push(int64_t{7}),
      push(int64_t{9}),
      and_ri(int64_t{4}, int64_t{-16}),
      mov_rm(int64_t{7}, int64_t{9}, int64_t{8}),
      mov_rr(int64_t{6}, int64_t{9}),
      call("rt_arena_unwind_to"),
      lea_rm(int64_t{4}, int64_t{5}, int64_t{-16}),
      pop(int64_t{9}),
      pop(int64_t{7}),
      pop(int64_t{5}),
      ret()
    );
  } else {
    return xa_air_m4b_tramp_try_unwind_ir_opts(acc, ffi_p);
  }
}

/// Emit M4b concurrency and sandbox trampolines for target flags: x86-64 Android (android-p, tc-r15) gets a raw-mode
/// `rt_jit_invoke_tramp` that tail-jumps to the entry with its arguments unpacked (the actor error hook runs through
/// it, so a trapping actor unwinds to its catch point instead of exiting the process) and returns nil for every
/// sandboxed (!jit) mode; Win64 and SysV keep xa-air-m4b-tramp-par-sb-ir-opts.
[[nodiscard]] AlVal xa_air_m4b_tramp_par_sb_ir_td(auto acc, auto tc_r15_p, auto android_p) {
  if (al_truthy(tc_r15_p) && al_truthy(android_p)) {
    return xa_asm(
      acc,
      label("rt_clone_thread"),
      mov_ri(int64_t{0}, int64_t{-38}),
      ret(),
      label("rt_sb_longjmp"),
      mov_rr(int64_t{0}, int64_t{7}),
      mov_rgs(int64_t{5}, int64_t{344}),
      mov_rgs(int64_t{4}, int64_t{352}),
      mov_rgs(int64_t{3}, int64_t{376}),
      mov_rgs(int64_t{14}, int64_t{384}),
      mov_rgs(int64_t{11}, int64_t{360}),
      jmp_r(int64_t{11}),
      label("rt_jit_invoke_tramp"),
      cmp_ri(int64_t{1}, int64_t{0}),
      jcc("ne", ".Lm4b_jit_r15_deny"),
      mov_ri(int64_t{0}, int64_t{0}),
      mov_gsr(int64_t{200}, int64_t{0}),
      mov_rr(int64_t{11}, int64_t{7}),
      jmp(".Lm4b_cclo_unpack"),
      label(".Lm4b_jit_r15_deny"),
      mov_ri(int64_t{0}, int64_t{7}),
      ret()
    );
  } else {
    return xa_air_m4b_tramp_par_sb_ir_opts(acc, tc_r15_p);
  }
}

/// Emit M4b concurrency and sandbox trampolines with optional tc-r15 mode (no Linux syscall/arch_prctl or r15 clobber).
[[nodiscard]] AlVal xa_air_m4b_tramp_par_sb_ir_opts(auto acc, auto tc_r15_p) {
  if (al_truthy(tc_r15_p)) {
    return xa_asm(
      acc,
      label("rt_clone_thread"),
      mov_ri(int64_t{0}, int64_t{-38}),
      ret(),
      label("rt_sb_longjmp"),
      mov_rr(int64_t{0}, int64_t{7}),
      mov_rgs(int64_t{5}, int64_t{344}),
      mov_rgs(int64_t{4}, int64_t{352}),
      mov_rgs(int64_t{3}, int64_t{376}),
      mov_rgs(int64_t{14}, int64_t{384}),
      mov_rgs(int64_t{11}, int64_t{360}),
      jmp_r(int64_t{11}),
      label("rt_jit_invoke_tramp"),
      mov_ri(int64_t{0}, int64_t{7}),
      ret()
    );
  } else {
    return xa_air_m4b_tramp_par_sb_ir(acc);
  }
}

/// Emit M4b concurrency and sandbox trampolines: `rt_clone_thread` (Linux `clone`), `rt_sb_longjmp`, and `rt_jit_invoke_tramp`.
[[nodiscard]] AlVal xa_air_m4b_tramp_par_sb_ir(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_air_m4b_tramp_par_sb_ir_a(_x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_air_m4b_tramp_par_sb_ir_b(_x_th_2);
  return xa_air_m4b_tramp_par_sb_ir_c(_x_th_3);
}

/// Segment A of `xa-air-m4b-tramp-par-sb-ir`: emits `rt_clone_thread`, `rt_sb_longjmp`, `rt_jit_invoke_tramp`.
[[nodiscard]] AlVal xa_air_m4b_tramp_par_sb_ir_a(auto acc) {
  return xa_asm(
    acc,
    label("rt_clone_thread"),
    and_ri(int64_t{2}, int64_t{-16}),
    sub_ri(int64_t{2}, int64_t{32}),
    mov_mr(int64_t{2}, int64_t{0}, int64_t{7}),
    mov_mr(int64_t{2}, int64_t{8}, int64_t{6}),
    mov_mr(int64_t{2}, int64_t{16}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{2}, int64_t{24}, int64_t{0}),
    mov_ri(int64_t{7}, int64_t{331520}),
    mov_rr(int64_t{6}, int64_t{2}),
    mov_ri(int64_t{2}, int64_t{0}),
    mov_ri(int64_t{10}, int64_t{0}),
    mov_ri(int64_t{8}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{56}),
    syscall(),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lm4b_ct_parent"),
    mov_rm(int64_t{14}, int64_t{4}, int64_t{0}),
    mov_rm(int64_t{15}, int64_t{4}, int64_t{8}),
    mov_rm(int64_t{3}, int64_t{4}, int64_t{16}),
    add_ri(int64_t{4}, int64_t{32}),
    mov_ri(int64_t{7}, int64_t{4097}),
    mov_rr(int64_t{6}, int64_t{3}),
    mov_ri(int64_t{0}, int64_t{158}),
    syscall(),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("l", ".Lm4b_ct_fail"),
    mov_gsr(int64_t{0}, int64_t{3}),
    mov_ri(int64_t{5}, int64_t{0}),
    mov_rgs(int64_t{12}, int64_t{16}),
    mov_rgs(int64_t{13}, int64_t{24}),
    mov_rgs(int64_t{0}, int64_t{504}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lm4b_ct_slok"),
    mov_rr(int64_t{0}, int64_t{4}),
    sub_ri(int64_t{0}, int64_t{262144}),
    mov_gsr(int64_t{504}, int64_t{0}),
    label(".Lm4b_ct_slok"),
    mov_rr(int64_t{0}, int64_t{14}),
    mov_rr(int64_t{7}, int64_t{15}),
    mov_ri(int64_t{3}, int64_t{7}),
    mov_ri(int64_t{14}, int64_t{7}),
    mov_ri(int64_t{15}, int64_t{7}),
    call_r(int64_t{0}),
    xor_rr(int64_t{7}, int64_t{7}),
    mov_ri(int64_t{0}, int64_t{60}),
    syscall(),
    label(".Lm4b_ct_fail"),
    mov_ri(int64_t{7}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{60}),
    syscall(),
    label(".Lm4b_ct_parent"),
    ret(),
    label("rt_sb_longjmp"),
    mov_rr(int64_t{0}, int64_t{7}),
    mov_rgs(int64_t{5}, int64_t{344}),
    mov_rgs(int64_t{4}, int64_t{352}),
    mov_rgs(int64_t{3}, int64_t{376}),
    mov_rgs(int64_t{14}, int64_t{384}),
    mov_rgs(int64_t{15}, int64_t{392}),
    mov_rgs(int64_t{11}, int64_t{360}),
    jmp_r(int64_t{11}),
    label("rt_jit_invoke_tramp"),
    mov_rgs(int64_t{10}, int64_t{512}),
    mov_ri(int64_t{0}, int64_t{0}),
    mov_gsr(int64_t{200}, int64_t{0}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", ".Lm4b_jit_sb"),
    mov_rr(int64_t{11}, int64_t{7}),
    jmp(".Lm4b_cclo_unpack"),
    label(".Lm4b_jit_sb"),
    mov_rgs(int64_t{0}, int64_t{504}),
    cmp_rr(int64_t{4}, int64_t{0}),
    jcc("be", "rt_sb_stack_err"),
    push(int64_t{5}),
    mov_rr(int64_t{5}, int64_t{4}),
    push_i(int64_t{5}),
    push(int64_t{3}),
    push(int64_t{14}),
    push(int64_t{15}),
    push_i(int64_t{7}),
    push_i(int64_t{7}),
    sub_ri(int64_t{4}, int64_t{192}),
    mov_mr(int64_t{5}, int64_t{-56}, int64_t{7}),
    mov_mr(int64_t{5}, int64_t{-64}, int64_t{6}),
    mov_mr(int64_t{5}, int64_t{-72}, int64_t{2}),
    mov_mr(int64_t{5}, int64_t{-80}, int64_t{1}),
    mov_mr(int64_t{5}, int64_t{-88}, int64_t{8}),
    mov_mr(int64_t{5}, int64_t{-96}, int64_t{9}),
    mov_mr(int64_t{5}, int64_t{-104}, int64_t{10}),
    mov_rgs(int64_t{11}, int64_t{320}),
    mov_mr(int64_t{5}, int64_t{-112}, int64_t{11}),
    mov_rgs(int64_t{11}, int64_t{344}),
    mov_mr(int64_t{5}, int64_t{-120}, int64_t{11}),
    mov_rgs(int64_t{11}, int64_t{352})
  );
}

/// Segment B of `xa-air-m4b-tramp-par-sb-ir`: continues `rt_jit_invoke_tramp` (`.Lm4b_jit_stk` .. `.Lm4b_jit_invoke`).
[[nodiscard]] AlVal xa_air_m4b_tramp_par_sb_ir_b(auto acc) {
  return xa_asm(
    acc,
    mov_mr(int64_t{5}, int64_t{-128}, int64_t{11}),
    mov_rgs(int64_t{11}, int64_t{360}),
    mov_mr(int64_t{5}, int64_t{-136}, int64_t{11}),
    mov_rgs(int64_t{11}, int64_t{376}),
    mov_mr(int64_t{5}, int64_t{-144}, int64_t{11}),
    mov_rgs(int64_t{11}, int64_t{384}),
    mov_mr(int64_t{5}, int64_t{-152}, int64_t{11}),
    mov_rgs(int64_t{11}, int64_t{392}),
    mov_mr(int64_t{5}, int64_t{-160}, int64_t{11}),
    mov_rgs(int64_t{11}, int64_t{208}),
    mov_mr(int64_t{5}, int64_t{-168}, int64_t{11}),
    mov_rgs(int64_t{11}, int64_t{224}),
    mov_mr(int64_t{5}, int64_t{-176}, int64_t{11}),
    mov_rgs(int64_t{11}, int64_t{496}),
    mov_mr(int64_t{5}, int64_t{-184}, int64_t{11}),
    mov_rgs(int64_t{11}, int64_t{504}),
    mov_mr(int64_t{5}, int64_t{-192}, int64_t{11}),
    mov_rgs(int64_t{11}, int64_t{65496}),
    mov_mr(int64_t{5}, int64_t{-200}, int64_t{11}),
    mov_rgs(int64_t{11}, int64_t{408}),
    mov_mr(int64_t{5}, int64_t{-208}, int64_t{11}),
    mov_rgs(int64_t{11}, int64_t{416}),
    mov_mr(int64_t{5}, int64_t{-216}, int64_t{11}),
    mov_rgs(int64_t{11}, int64_t{424}),
    mov_mr(int64_t{5}, int64_t{-224}, int64_t{11}),
    mov_rgs(int64_t{11}, int64_t{368}),
    mov_mr(int64_t{5}, int64_t{-232}, int64_t{11}),
    call("rt_catch_barrier"),
    mov_gsr(int64_t{344}, int64_t{5}),
    mov_gsr(int64_t{352}, int64_t{4}),
    lea_rip(int64_t{0}, "rt_sb_catch"),
    mov_gsr(int64_t{360}, int64_t{0}),
    mov_gsr(int64_t{376}, int64_t{3}),
    mov_gsr(int64_t{384}, int64_t{14}),
    mov_gsr(int64_t{392}, int64_t{15}),
    mov_rm(int64_t{0}, int64_t{5}, int64_t{-88}),
    mov_gsr(int64_t{328}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{5}, int64_t{-96}),
    mov_gsr(int64_t{336}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{5}, int64_t{-104}),
    mov_gsr(int64_t{496}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{5}, int64_t{-80}),
    mov_gsr(int64_t{320}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{2}),
    jcc("ne", ".Lm4b_jit_stk"),
    mov_gsr(int64_t{408}, int64_t{12}),
    mov_gsr(int64_t{368}, int64_t{13}),
    mov_ri(int64_t{0}, int64_t{0}),
    mov_gsr(int64_t{416}, int64_t{0}),
    mov_gsr(int64_t{424}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{12}),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-96}),
    add_rr(int64_t{0}, int64_t{1}),
    jcc("b", ".Lm4b_jit_stk"),
    cmp_rr(int64_t{0}, int64_t{13}),
    jcc("ae", ".Lm4b_jit_stk"),
    mov_rr(int64_t{13}, int64_t{0}),
    label(".Lm4b_jit_stk"),
    mov_rgs(int64_t{0}, int64_t{65472}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_jit_hstk"),
    mov_gsr(int64_t{504}, int64_t{0}),
    add_ri(int64_t{0}, int64_t{16646128}),
    mov_rr(int64_t{4}, int64_t{0}),
    jmp(".Lm4b_jit_invoke"),
    label(".Lm4b_jit_hstk"),
    mov_rr(int64_t{0}, int64_t{4}),
    mov_ri(int64_t{1}, int64_t{1048576}),
    cmp_rr(int64_t{0}, int64_t{1}),
    jcc("ae", ".Lm4b_jit_sub"),
    mov_ri(int64_t{0}, int64_t{0}),
    jmp(".Lm4b_jit_max"),
    label(".Lm4b_jit_sub"),
    sub_rr(int64_t{0}, int64_t{1}),
    label(".Lm4b_jit_max"),
    mov_rgs(int64_t{1}, int64_t{504}),
    cmp_rr(int64_t{1}, int64_t{0}),
    jcc("ae", ".Lm4b_jit_invoke"),
    mov_gsr(int64_t{504}, int64_t{0}),
    label(".Lm4b_jit_invoke"),
    mov_rm(int64_t{11}, int64_t{5}, int64_t{-56}),
    mov_rm(int64_t{6}, int64_t{5}, int64_t{-64}),
    mov_rm(int64_t{2}, int64_t{5}, int64_t{-72}),
    call(".Lm4b_cclo_unpack"),
    mov_rgs(int64_t{4}, int64_t{352}),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{5}, int64_t{-80}),
    cmp_ri(int64_t{0}, int64_t{2}),
    jcc("ne", ".Lm4b_jit_rst"),
    mov_rgs(int64_t{0}, int64_t{368}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_jit_rst"),
    mov_rr(int64_t{13}, int64_t{0})
  );
}

/// Segment C of `xa-air-m4b-tramp-par-sb-ir`: finishes `rt_jit_invoke_tramp`, then emits `rt_sb_catch`.
[[nodiscard]] AlVal xa_air_m4b_tramp_par_sb_ir_c(auto acc) {
  return xa_asm(
    acc,
    label(".Lm4b_jit_rst"),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-112}),
    mov_gsr(int64_t{320}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-120}),
    mov_gsr(int64_t{344}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-128}),
    mov_gsr(int64_t{352}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-136}),
    mov_gsr(int64_t{360}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-144}),
    mov_gsr(int64_t{376}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-152}),
    mov_gsr(int64_t{384}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-160}),
    mov_gsr(int64_t{392}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-168}),
    mov_gsr(int64_t{208}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-176}),
    mov_gsr(int64_t{224}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-184}),
    mov_gsr(int64_t{496}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-192}),
    mov_gsr(int64_t{504}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-232}),
    mov_gsr(int64_t{368}, int64_t{8}),
    mov_ri(int64_t{8}, int64_t{0}),
    mov_gsr(int64_t{200}, int64_t{8}),
    mov_rgs(int64_t{0}, int64_t{65496}),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-200}),
    cmp_rr(int64_t{0}, int64_t{1}),
    jcc("be", ".Lm4b_jit_noar"),
    mov_rm(int64_t{7}, int64_t{5}, int64_t{-200}),
    mov_ri(int64_t{6}, int64_t{0}),
    call("rt_arena_unwind_to_depth"),
    label(".Lm4b_jit_noar"),
    lea_rip(int64_t{7}, "m4b_str_ok_raw"),
    mov_ri(int64_t{6}, int64_t{2}),
    call("rt_intern_buf"),
    mov_mr(int64_t{5}, int64_t{-48}, int64_t{0}),
    jmp(".Lm4b_jit_mkvec"),
    label("rt_sb_catch"),
    mov_rm(int64_t{3}, int64_t{5}, int64_t{-16}),
    mov_rm(int64_t{14}, int64_t{5}, int64_t{-24}),
    mov_rm(int64_t{15}, int64_t{5}, int64_t{-32}),
    mov_mr(int64_t{5}, int64_t{-40}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{5}, int64_t{-80}),
    cmp_ri(int64_t{0}, int64_t{2}),
    jcc("ne", ".Lm4b_jcat_rst"),
    mov_rgs(int64_t{0}, int64_t{368}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lm4b_jcat_rst"),
    mov_rr(int64_t{13}, int64_t{0}),
    label(".Lm4b_jcat_rst"),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-112}),
    mov_gsr(int64_t{320}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-120}),
    mov_gsr(int64_t{344}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-128}),
    mov_gsr(int64_t{352}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-136}),
    mov_gsr(int64_t{360}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-144}),
    mov_gsr(int64_t{376}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-152}),
    mov_gsr(int64_t{384}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-160}),
    mov_gsr(int64_t{392}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-168}),
    mov_gsr(int64_t{208}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-176}),
    mov_gsr(int64_t{224}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-184}),
    mov_gsr(int64_t{496}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-192}),
    mov_gsr(int64_t{504}, int64_t{8}),
    mov_rm(int64_t{8}, int64_t{5}, int64_t{-232}),
    mov_gsr(int64_t{368}, int64_t{8}),
    mov_ri(int64_t{8}, int64_t{0}),
    mov_gsr(int64_t{200}, int64_t{8}),
    mov_rgs(int64_t{0}, int64_t{65496}),
    mov_rm(int64_t{1}, int64_t{5}, int64_t{-200}),
    cmp_rr(int64_t{0}, int64_t{1}),
    jcc("be", ".Lm4b_jcat_noar"),
    mov_rm(int64_t{7}, int64_t{5}, int64_t{-200}),
    mov_ri(int64_t{6}, int64_t{0}),
    call("rt_arena_unwind_to_depth"),
    label(".Lm4b_jcat_noar"),
    lea_rip(int64_t{7}, "m4b_str_err_raw"),
    mov_ri(int64_t{6}, int64_t{3}),
    call("rt_intern_buf"),
    mov_mr(int64_t{5}, int64_t{-48}, int64_t{0}),
    label(".Lm4b_jit_mkvec"),
    mov_ri(int64_t{7}, int64_t{2}),
    lea_rm(int64_t{6}, int64_t{5}, int64_t{-48}),
    call("rt_b_vec"),
    mov_rm(int64_t{3}, int64_t{5}, int64_t{-16}),
    mov_rm(int64_t{14}, int64_t{5}, int64_t{-24}),
    mov_rm(int64_t{15}, int64_t{5}, int64_t{-32}),
    mov_rr(int64_t{4}, int64_t{5}),
    pop(int64_t{5}),
    ret()
  );
}

/// Emit only the x86-64 SHA-NI multi-block SHA-256 compressor leaf `rt_sha256_blocks_shani(rdi=st_u32x8, rsi=blk, rdx=nblocks)`.
/// Frameless leaf: preserves all callee-saved registers and clobbers only rsi, rdx, r8, xmm0..xmm10, which are zeroed
/// before return so no hash state or message words survive.
[[nodiscard]] AlVal xa_air_m4b_tramp_shani_only_ir(auto acc) {
  return xa_asm(
    acc,
    label("rt_sha256_blocks_shani"),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("le", ".Lm4b_shani_ret"),
    movdqu_xm(int64_t{4}, int64_t{7}, int64_t{0}),
    movdqu_xm(int64_t{5}, int64_t{7}, int64_t{16}),
    pshufd_xxi(int64_t{4}, int64_t{4}, int64_t{27}),
    pshufd_xxi(int64_t{5}, int64_t{5}, int64_t{27}),
    movdqa_xx(int64_t{1}, int64_t{5}),
    punpckhqdq_xx(int64_t{1}, int64_t{4}),
    movdqa_xx(int64_t{2}, int64_t{5}),
    punpcklqdq_xx(int64_t{2}, int64_t{4}),
    lea_rip(int64_t{8}, "m4b_shani_shuf"),
    movdqu_xm(int64_t{8}, int64_t{8}, int64_t{0}),
    lea_rip(int64_t{8}, "m4b_shani_k32"),
    movdqu_xm(int64_t{11}, int64_t{8}, int64_t{0}),
    movdqu_xm(int64_t{12}, int64_t{8}, int64_t{16}),
    movdqu_xm(int64_t{13}, int64_t{8}, int64_t{32}),
    movdqu_xm(int64_t{14}, int64_t{8}, int64_t{48}),
    align16(),
    label(".Lm4b_shani_blk_lp"),
    xa_rt_act_emit_shani_64rounds_onto,
    add_ri(int64_t{6}, int64_t{64}),
    sub_ri(int64_t{2}, int64_t{1}),
    jcc("ne", ".Lm4b_shani_blk_lp"),
    movdqa_xx(int64_t{4}, int64_t{2}),
    punpckhqdq_xx(int64_t{4}, int64_t{1}),
    movdqa_xx(int64_t{5}, int64_t{2}),
    punpcklqdq_xx(int64_t{5}, int64_t{1}),
    pshufd_xxi(int64_t{4}, int64_t{4}, int64_t{27}),
    pshufd_xxi(int64_t{5}, int64_t{5}, int64_t{27}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{4}),
    movdqu_mx(int64_t{7}, int64_t{16}, int64_t{5}),
    pxor_xx(int64_t{0}, int64_t{0}),
    pxor_xx(int64_t{1}, int64_t{1}),
    pxor_xx(int64_t{2}, int64_t{2}),
    pxor_xx(int64_t{3}, int64_t{3}),
    pxor_xx(int64_t{4}, int64_t{4}),
    pxor_xx(int64_t{5}, int64_t{5}),
    pxor_xx(int64_t{6}, int64_t{6}),
    pxor_xx(int64_t{7}, int64_t{7}),
    pxor_xx(int64_t{8}, int64_t{8}),
    pxor_xx(int64_t{9}, int64_t{9}),
    pxor_xx(int64_t{10}, int64_t{10}),
    pxor_xx(int64_t{11}, int64_t{11}),
    pxor_xx(int64_t{12}, int64_t{12}),
    pxor_xx(int64_t{13}, int64_t{13}),
    pxor_xx(int64_t{14}, int64_t{14}),
    label(".Lm4b_shani_ret"),
    ret()
  );
}

/// Emit M4b x86-64 CRC32C and SHA-NI trampolines together (kept for callers that need both).
[[nodiscard]] AlVal xa_air_m4b_tramp_shani_ir(auto acc) {
  return xa_air_m4b_tramp_shani_only_ir(xa_rt_crc32c_hw_onto(acc));
}

/// Emit only `rt_clone_thread` (Linux `clone`), omitting `rt_sb_longjmp` and `rt_jit_invoke_tramp`.
[[nodiscard]] AlVal xa_air_m4b_tramp_clone_only_ir(auto acc) {
  return xa_asm(
    acc,
    label("rt_clone_thread"),
    and_ri(int64_t{2}, int64_t{-16}),
    sub_ri(int64_t{2}, int64_t{32}),
    mov_mr(int64_t{2}, int64_t{0}, int64_t{7}),
    mov_mr(int64_t{2}, int64_t{8}, int64_t{6}),
    mov_mr(int64_t{2}, int64_t{16}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{2}, int64_t{24}, int64_t{0}),
    mov_ri(int64_t{7}, int64_t{331520}),
    mov_rr(int64_t{6}, int64_t{2}),
    mov_ri(int64_t{2}, int64_t{0}),
    mov_ri(int64_t{10}, int64_t{0}),
    mov_ri(int64_t{8}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{56}),
    syscall(),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lm4b_ct_parent"),
    mov_rm(int64_t{14}, int64_t{4}, int64_t{0}),
    mov_rm(int64_t{15}, int64_t{4}, int64_t{8}),
    mov_rm(int64_t{3}, int64_t{4}, int64_t{16}),
    add_ri(int64_t{4}, int64_t{32}),
    mov_ri(int64_t{7}, int64_t{4097}),
    mov_rr(int64_t{6}, int64_t{3}),
    mov_ri(int64_t{0}, int64_t{158}),
    syscall(),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("l", ".Lm4b_ct_fail"),
    mov_gsr(int64_t{0}, int64_t{3}),
    mov_ri(int64_t{5}, int64_t{0}),
    mov_rgs(int64_t{12}, int64_t{16}),
    mov_rgs(int64_t{13}, int64_t{24}),
    mov_rgs(int64_t{0}, int64_t{504}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lm4b_ct_slok"),
    mov_rr(int64_t{0}, int64_t{4}),
    sub_ri(int64_t{0}, int64_t{262144}),
    mov_gsr(int64_t{504}, int64_t{0}),
    label(".Lm4b_ct_slok"),
    mov_rr(int64_t{0}, int64_t{14}),
    mov_rr(int64_t{7}, int64_t{15}),
    mov_ri(int64_t{3}, int64_t{7}),
    mov_ri(int64_t{14}, int64_t{7}),
    mov_ri(int64_t{15}, int64_t{7}),
    call_r(int64_t{0}),
    xor_rr(int64_t{7}, int64_t{7}),
    mov_ri(int64_t{0}, int64_t{60}),
    syscall(),
    label(".Lm4b_ct_fail"),
    mov_ri(int64_t{7}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{60}),
    syscall(),
    label(".Lm4b_ct_parent"),
    ret()
  );
}

/// Emit compact non-JIT `rt_sb_longjmp` and raw-mode `rt_jit_invoke_tramp` (24 B; denies sandbox modes != 0).
[[nodiscard]] AlVal xa_air_m4b_tramp_sblj_raw_ir(auto acc, auto tc_r15_p) {
  const auto a1 = [&]() -> AlVal {
    if (al_truthy(tc_r15_p)) {
      return xa_asm(
        acc,
        label("rt_sb_longjmp"),
        mov_rr(int64_t{0}, int64_t{7}),
        mov_rgs(int64_t{5}, int64_t{344}),
        mov_rgs(int64_t{4}, int64_t{352}),
        mov_rgs(int64_t{3}, int64_t{376}),
        mov_rgs(int64_t{14}, int64_t{384}),
        mov_rgs(int64_t{11}, int64_t{360}),
        jmp_r(int64_t{11})
      );
    } else {
      return xa_asm(
        acc,
        label("rt_sb_longjmp"),
        mov_rr(int64_t{0}, int64_t{7}),
        mov_rgs(int64_t{5}, int64_t{344}),
        mov_rgs(int64_t{4}, int64_t{352}),
        mov_rgs(int64_t{3}, int64_t{376}),
        mov_rgs(int64_t{14}, int64_t{384}),
        mov_rgs(int64_t{15}, int64_t{392}),
        mov_rgs(int64_t{11}, int64_t{360}),
        jmp_r(int64_t{11})
      );
    }
  }();
  return xa_asm(
    a1,
    label("rt_jit_invoke_tramp"),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", ".Lm4b_jit_raw_deny"),
    mov_ri(int64_t{0}, int64_t{0}),
    mov_gsr(int64_t{200}, int64_t{0}),
    mov_rr(int64_t{11}, int64_t{7}),
    jmp(".Lm4b_cclo_unpack"),
    label(".Lm4b_jit_raw_deny"),
    mov_ri(int64_t{0}, int64_t{7}),
    ret()
  );
}

/// Emit shaken x86-64 concurrency/sandbox trampolines for object builds (`--out-obj`).
[[nodiscard]] AlVal xa_air_m4b_tramp_par_sb_ir_shaken(auto acc, auto tc_r15_p, auto android_p, auto clone_p, auto sblj_p, auto full_sb_p) {
  if (al_truthy(full_sb_p)) {
    return xa_air_m4b_tramp_par_sb_ir_td(acc, tc_r15_p, android_p);
  } else {
    const auto a1 = [&]() -> AlVal {
      if (!al_truthy(clone_p)) {
        return acc;
      } else if (al_truthy(tc_r15_p)) {
        return xa_asm(acc, label("rt_clone_thread"), mov_ri(int64_t{0}, int64_t{-38}), ret());
      } else {
        return xa_air_m4b_tramp_clone_only_ir(acc);
      }
    }();
    if (al_truthy(sblj_p)) {
      return xa_air_m4b_tramp_sblj_raw_ir(a1, tc_r15_p);
    } else {
      return a1;
    }
  }
}

/// Assemble the x86-64 static ELF startup and trampoline prefix according to bitmask `mask`:
/// 1=cli-main, 2=gc_entry, 4=try/unwind, 8=clone_thread, 16=full-sb-jit, 32=tail_guard, 64=call_clo_vec, 128=dashdash, 256=sblj+raw-jit, 512=crc32c.
[[nodiscard]] AlVal xa_air_m4b_trampoline_ir_mask(auto mask) {
  const auto cli_main_p = (!((mask & int64_t{1}) == int64_t{0}));
  const auto gc_p = (!((mask & int64_t{2}) == int64_t{0}));
  const auto try_p = (!((mask & int64_t{4}) == int64_t{0}));
  const auto clone_p = (!((mask & int64_t{8}) == int64_t{0}));
  const auto full_sb_p = (!((mask & int64_t{16}) == int64_t{0}));
  const auto tguard_p = (!((mask & int64_t{32}) == int64_t{0}));
  const auto cvec_p = (!((mask & int64_t{64}) == int64_t{0}));
  const auto dd_p = (!((mask & int64_t{128}) == int64_t{0}));
  const auto sblj_p = (!((mask & int64_t{256}) == int64_t{0}));
  const auto crc_p = (!((mask & int64_t{512}) == int64_t{0}));
  const auto catch_p = (!((mask & int64_t{1024}) == int64_t{0}));
  const auto wr_p = (!((mask & int64_t{2048}) == int64_t{0}));
  const auto sse41_p = (!((mask & int64_t{4096}) == int64_t{0}));
  const auto a0 = xa_air_m4b_tramp_start_prefix_ir_opts(dd_p, sse41_p, nullptr);
  const auto a1 = xa_asm(a0, jcc("e", (al_truthy(cli_main_p) ? ".Lm4b_exit0" : ".Lm4b_nocli")));
  const auto a2 = xa_air_m4b_tramp_start_custom_ir(a1);
  const auto a3 = al_if(al_truthy(cli_main_p), [&]() { return a2; }, [&]() { return xa_air_m4b_tramp_start_generic_ir(a2); });
  const auto a4 = xa_air_m4b_tramp_cli_helpers_ir_opts(dd_p, sse41_p, xa_air_m4b_tramp_start_exit_ir(a3));
  const auto a5 = al_if(al_truthy(cli_main_p), [&]() { return a4; }, [&]() { return xa_air_m4b_tramp_cli_call_ir(a4); });
  const auto a6 = xa_air_m4b_tramp_clo_ir_shaken(a5, nullptr, gc_p, tguard_p, cvec_p, wr_p);
  const auto a7 = [&]() -> AlVal {
    if (al_truthy(try_p)) {
      return xa_air_m4b_tramp_try_unwind_ir(a6);
    } else if (al_truthy(catch_p)) {
      return xa_air_m4b_tramp_catch_only_ir_td(a6, nullptr);
    } else {
      return a6;
    }
  }();
  const auto a8 = [&]() -> AlVal {
    if (al_truthy(full_sb_p)) {
      return xa_air_m4b_tramp_par_sb_ir(a7);
    } else {
      const auto b0 = al_if(al_truthy(clone_p), [&]() { return xa_air_m4b_tramp_clone_only_ir(a7); }, [&]() { return a7; });
      if (al_truthy(sblj_p)) {
        return xa_air_m4b_tramp_sblj_raw_ir(b0, nullptr);
      } else {
        return b0;
      }
    }
  }();
  const auto a9 = al_if(al_truthy(crc_p), [&]() { return xa_rt_crc32c_hw_onto(a8); }, [&]() { return xa_rt_crc32c_detect_onto(a8); });
  return al_reverse(a9);
}

/// Assemble the startup path, leaving out the generic dispatcher only for a proven custom CLI export.
[[nodiscard]] AlVal xa_air_m4b_trampoline_ir_opts(auto cli_main_p) {
  return xa_air_m4b_trampoline_ir_mask((al_truthy(cli_main_p) ? int64_t{7167} : int64_t{7166}));
}

/// General-purpose trampoline layout used by JIT hosts and by template/self-test tooling.
[[nodiscard]] AlVal xa_air_m4b_trampoline_ir() {
  return xa_air_m4b_trampoline_ir_opts(nullptr);
}

/// Concatenate a list of raw byte integers into a binary string for `(ascii ...)`.
// local
[[nodiscard]] AlVal xa_rt_bmi2_bytes(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xa_rt_bmi2_bytes(al_tail(bs), al_cons(al_bytes_byte(al_head(bs)), acc));
  }
}

/// Environment key whose value `1` makes `rt_ffi_bmi2_probe` pick the portable LEB128/ZigZag path (14 bytes).
[[nodiscard]] AlVal xa_rt_bmi2_env_key() {
  return "ALIEN_NO_BMI2=";
}

/// Little-endian 32-bit word of env-key bytes `i..i+3`, so the probe's stack copy of the key always spells it
/// (hand-typed immediates once stored "ALIEN_NO?BMI2=" and silently ignored ALIEN_NO_BMI2=1).
// local
[[nodiscard]] AlVal xa_rt_bmi2_key_le32(auto i) {
  const auto k = xa_rt_bmi2_env_key();
  return (al_at(k, i) | (al_shl(al_at(k, al_fx_add(i, int64_t{1})), int64_t{8}) | (al_shl(al_at(k, al_fx_add(i, int64_t{2})), int64_t{16}) | al_shl(al_at(k, al_fx_add(i, int64_t{3})), int64_t{24}))));
}

/// Emit `rt_ffi_bmi2_probe(rdi=dummy) -> rax` (1=BMI1+BMI2 available, 2=portable fallback).
// local
[[nodiscard]] AlVal xa_rt_ffi_bmi2_probe_onto(auto acc) {
  return xa_asm(
    acc,
    label("rt_ffi_bmi2_probe"),
    mov_rrip(int64_t{8}, "rt_cli_envp"),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", ".Lbmi2_cpuid"),
    sub_ri(int64_t{4}, int64_t{24}),
    mov_ri(int64_t{0}, xa_rt_bmi2_key_le32(int64_t{0})),
    mov_mr32(int64_t{4}, int64_t{0}, int64_t{0}),
    mov_ri(int64_t{0}, xa_rt_bmi2_key_le32(int64_t{4})),
    mov_mr32(int64_t{4}, int64_t{4}, int64_t{0}),
    mov_ri(int64_t{0}, xa_rt_bmi2_key_le32(int64_t{8})),
    mov_mr32(int64_t{4}, int64_t{8}, int64_t{0}),
    mov_ri(int64_t{0}, al_at_c<12>(xa_rt_bmi2_env_key())),
    mov_mr8(int64_t{4}, int64_t{12}, int64_t{0}),
    mov_ri(int64_t{0}, al_at_c<13>(xa_rt_bmi2_env_key())),
    mov_mr8(int64_t{4}, int64_t{13}, int64_t{0}),
    label(".Lbmi2_env_lp"),
    mov_rm(int64_t{9}, int64_t{8}, int64_t{0}),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", ".Lbmi2_env_none"),
    add_ri(int64_t{8}, int64_t{8}),
    mov_rr(int64_t{10}, int64_t{4}),
    mov_ri(int64_t{11}, int64_t{14}),
    label(".Lbmi2_env_cmp"),
    cmp_ri(int64_t{11}, int64_t{0}),
    jcc("e", ".Lbmi2_env_hit"),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{0}),
    movzx_rm8(int64_t{2}, int64_t{10}, int64_t{0}),
    cmp_rr(int64_t{0}, int64_t{2}),
    jcc("ne", ".Lbmi2_env_lp"),
    add_ri(int64_t{9}, int64_t{1}),
    add_ri(int64_t{10}, int64_t{1}),
    sub_ri(int64_t{11}, int64_t{1}),
    jmp(".Lbmi2_env_cmp"),
    label(".Lbmi2_env_hit"),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{49}),
    jcc("ne", ".Lbmi2_env_lp"),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lbmi2_env_lp"),
    add_ri(int64_t{4}, int64_t{24}),
    mov_ri(int64_t{0}, int64_t{2}),
    ret(),
    label(".Lbmi2_env_none"),
    add_ri(int64_t{4}, int64_t{24}),
    label(".Lbmi2_cpuid"),
    push(int64_t{3}),
    mov_ri(int64_t{0}, int64_t{0}),
    cpuid(),
    cmp_ri(int64_t{0}, int64_t{7}),
    jcc("b", ".Lbmi2_no"),
    mov_ri(int64_t{0}, int64_t{7}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    and_ri(int64_t{3}, int64_t{264}),
    cmp_ri(int64_t{3}, int64_t{264}),
    jcc("ne", ".Lbmi2_no"),
    pop(int64_t{3}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret(),
    label(".Lbmi2_no"),
    pop(int64_t{3}),
    mov_ri(int64_t{0}, int64_t{2}),
    ret()
  );
}

/// Emit `rt_ffi_leb128_dec_bmi2` part A: frameless 1-byte single fast path + bulk ZigZag array PEXT loop.
// local
[[nodiscard]] AlVal xa_rt_ffi_bmi2_dec_arr_onto(auto acc) {
  const auto pext_rax_r11 = xa_rt_bmi2_bytes(
    sexp(int64_t{196}, int64_t{194}, int64_t{250}, int64_t{245}, int64_t{195}),
    nullptr
  );
  const auto pext_rax_rbx = xa_rt_bmi2_bytes(
    sexp(int64_t{196}, int64_t{226}, int64_t{250}, int64_t{245}, int64_t{195}),
    nullptr
  );
  return xa_asm(
    acc,
    label("rt_ffi_leb128_dec_bmi2"),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("ge", ".Lbd_multi"),
    cmp_rr(int64_t{6}, int64_t{2}),
    jcc("ae", ".Lbd_err0"),
    movzx_rx8(int64_t{0}, int64_t{7}, int64_t{6}),
    cmp_ri(int64_t{0}, int64_t{128}),
    jcc("ae", ".Lbd_multi"),
    cmp_ri(int64_t{8}, int64_t{-1}),
    jcc("e", ".Lbd_1b_raw"),
    mov_rr(int64_t{10}, int64_t{0}),
    shr_ri(int64_t{0}, int64_t{1}),
    and_ri(int64_t{10}, int64_t{1}),
    neg_r(int64_t{10}),
    xor_rr(int64_t{0}, int64_t{10}),
    label(".Lbd_1b_raw"),
    mov_mr(int64_t{1}, int64_t{0}, int64_t{0}),
    lea_rm(int64_t{0}, int64_t{6}, int64_t{1}),
    shl_ri(int64_t{0}, int64_t{3}),
    ret(),
    label(".Lbd_err0"),
    mov_ri(int64_t{0}, int64_t{-8}),
    ret(),
    label(".Lbd_multi"),
    push(int64_t{3}),
    push(int64_t{12}),
    mov_rr(int64_t{12}, int64_t{1}),
    add_rr(int64_t{2}, int64_t{7}),
    add_rr(int64_t{6}, int64_t{7}),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", ".Lbd_done"),
    mov_ri(int64_t{9}, int64_t{-9187201950435737472LL}),
    mov_ri(int64_t{3}, int64_t{9187201950435737471LL}),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("l", ".Lbd_one"),
    label(".Lbd_arr_lp"),
    mov_rr(int64_t{0}, int64_t{2}),
    sub_rr(int64_t{0}, int64_t{6}),
    cmp_ri(int64_t{0}, int64_t{10}),
    jcc("b", ".Lbd_arr_tail"),
    mov_rm(int64_t{0}, int64_t{6}, int64_t{0}),
    mov_rr(int64_t{10}, int64_t{0}),
    not_r(int64_t{10}),
    and_rr(int64_t{10}, int64_t{9}),
    jcc("e", ".Lbd_arr_910"),
    lea_rm(int64_t{11}, int64_t{10}, int64_t{-1}),
    xor_rr(int64_t{11}, int64_t{10}),
    and_rr(int64_t{11}, int64_t{3}),
    ascii(pext_rax_r11),
    bsf_rr(int64_t{10}, int64_t{10}),
    add_ri(int64_t{10}, int64_t{1}),
    shr_ri(int64_t{10}, int64_t{3}),
    add_rr(int64_t{6}, int64_t{10}),
    label(".Lbd_arr_zz"),
    mov_rr(int64_t{11}, int64_t{0}),
    shr_ri(int64_t{0}, int64_t{1}),
    and_ri(int64_t{11}, int64_t{1}),
    neg_r(int64_t{11}),
    xor_rr(int64_t{0}, int64_t{11}),
    mov_mr(int64_t{12}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{12}, int64_t{8}),
    sub_ri(int64_t{8}, int64_t{1}),
    jcc("ne", ".Lbd_arr_lp"),
    jmp(".Lbd_done"),
    label(".Lbd_arr_910"),
    ascii(pext_rax_rbx),
    movzx_rm8(int64_t{10}, int64_t{6}, int64_t{8}),
    cmp_ri(int64_t{10}, int64_t{128}),
    jcc("ae", ".Lbd_arr_10"),
    shl_ri(int64_t{10}, int64_t{56}),
    or_rr(int64_t{0}, int64_t{10}),
    add_ri(int64_t{6}, int64_t{9}),
    jmp(".Lbd_arr_zz"),
    label(".Lbd_arr_10"),
    and_ri(int64_t{10}, int64_t{127}),
    shl_ri(int64_t{10}, int64_t{56}),
    or_rr(int64_t{0}, int64_t{10}),
    movzx_rm8(int64_t{11}, int64_t{6}, int64_t{9}),
    cmp_ri(int64_t{11}, int64_t{1}),
    jcc("a", ".Lbd_err"),
    shl_ri(int64_t{11}, int64_t{63}),
    or_rr(int64_t{0}, int64_t{11}),
    add_ri(int64_t{6}, int64_t{10}),
    jmp(".Lbd_arr_zz"),
    label(".Lbd_arr_tail"),
    xor_rr(int64_t{0}, int64_t{0}),
    xor_rr(int64_t{1}, int64_t{1}),
    label(".Lbd_at_b"),
    cmp_rr(int64_t{6}, int64_t{2}),
    jcc("ae", ".Lbd_err"),
    movzx_rm8(int64_t{10}, int64_t{6}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{1}),
    cmp_ri(int64_t{1}, int64_t{63}),
    jcc("e", ".Lbd_at_b9"),
    mov_rr(int64_t{11}, int64_t{10}),
    and_ri(int64_t{11}, int64_t{127}),
    shl_rcl(int64_t{11}),
    or_rr(int64_t{0}, int64_t{11}),
    cmp_ri(int64_t{10}, int64_t{128}),
    jcc("b", ".Lbd_at_st"),
    add_ri(int64_t{1}, int64_t{7}),
    jmp(".Lbd_at_b"),
    label(".Lbd_at_b9"),
    cmp_ri(int64_t{10}, int64_t{1}),
    jcc("a", ".Lbd_err"),
    shl_ri(int64_t{10}, int64_t{63}),
    or_rr(int64_t{0}, int64_t{10}),
    label(".Lbd_at_st"),
    mov_rr(int64_t{11}, int64_t{0}),
    shr_ri(int64_t{0}, int64_t{1}),
    and_ri(int64_t{11}, int64_t{1}),
    neg_r(int64_t{11}),
    xor_rr(int64_t{0}, int64_t{11}),
    mov_mr(int64_t{12}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{12}, int64_t{8}),
    sub_ri(int64_t{8}, int64_t{1}),
    jcc("ne", ".Lbd_arr_tail"),
    jmp(".Lbd_done")
  );
}

/// Emit `rt_ffi_leb128_dec_bmi2` part B: multi-byte single scalar PEXT decoder (-1 unsigned, -2 zigzag) + exit.
// local
[[nodiscard]] AlVal xa_rt_ffi_bmi2_dec_one_onto(auto acc) {
  const auto pext_rax_r11 = xa_rt_bmi2_bytes(
    sexp(int64_t{196}, int64_t{194}, int64_t{250}, int64_t{245}, int64_t{195}),
    nullptr
  );
  const auto pext_rax_rbx = xa_rt_bmi2_bytes(
    sexp(int64_t{196}, int64_t{226}, int64_t{250}, int64_t{245}, int64_t{195}),
    nullptr
  );
  return xa_asm(
    acc,
    label(".Lbd_one"),
    mov_rr(int64_t{0}, int64_t{2}),
    sub_rr(int64_t{0}, int64_t{6}),
    cmp_ri(int64_t{0}, int64_t{10}),
    jcc("b", ".Lbd_one_tail"),
    mov_rm(int64_t{0}, int64_t{6}, int64_t{0}),
    mov_rr(int64_t{10}, int64_t{0}),
    not_r(int64_t{10}),
    and_rr(int64_t{10}, int64_t{9}),
    jcc("e", ".Lbd_one_910"),
    lea_rm(int64_t{11}, int64_t{10}, int64_t{-1}),
    xor_rr(int64_t{11}, int64_t{10}),
    and_rr(int64_t{11}, int64_t{3}),
    ascii(pext_rax_r11),
    bsf_rr(int64_t{10}, int64_t{10}),
    add_ri(int64_t{10}, int64_t{1}),
    shr_ri(int64_t{10}, int64_t{3}),
    add_rr(int64_t{6}, int64_t{10}),
    jmp(".Lbd_one_st"),
    label(".Lbd_one_910"),
    ascii(pext_rax_rbx),
    movzx_rm8(int64_t{10}, int64_t{6}, int64_t{8}),
    cmp_ri(int64_t{10}, int64_t{128}),
    jcc("ae", ".Lbd_one_10"),
    shl_ri(int64_t{10}, int64_t{56}),
    or_rr(int64_t{0}, int64_t{10}),
    add_ri(int64_t{6}, int64_t{9}),
    jmp(".Lbd_one_st"),
    label(".Lbd_one_10"),
    and_ri(int64_t{10}, int64_t{127}),
    shl_ri(int64_t{10}, int64_t{56}),
    or_rr(int64_t{0}, int64_t{10}),
    movzx_rm8(int64_t{11}, int64_t{6}, int64_t{9}),
    cmp_ri(int64_t{11}, int64_t{1}),
    jcc("a", ".Lbd_err"),
    shl_ri(int64_t{11}, int64_t{63}),
    or_rr(int64_t{0}, int64_t{11}),
    add_ri(int64_t{6}, int64_t{10}),
    jmp(".Lbd_one_st"),
    label(".Lbd_one_tail"),
    xor_rr(int64_t{0}, int64_t{0}),
    xor_rr(int64_t{1}, int64_t{1}),
    label(".Lbd_ot_b"),
    cmp_rr(int64_t{6}, int64_t{2}),
    jcc("ae", ".Lbd_err"),
    movzx_rm8(int64_t{10}, int64_t{6}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{1}),
    cmp_ri(int64_t{1}, int64_t{63}),
    jcc("e", ".Lbd_ot_b9"),
    mov_rr(int64_t{11}, int64_t{10}),
    and_ri(int64_t{11}, int64_t{127}),
    shl_rcl(int64_t{11}),
    or_rr(int64_t{0}, int64_t{11}),
    cmp_ri(int64_t{10}, int64_t{128}),
    jcc("b", ".Lbd_one_st"),
    add_ri(int64_t{1}, int64_t{7}),
    jmp(".Lbd_ot_b"),
    label(".Lbd_ot_b9"),
    cmp_ri(int64_t{10}, int64_t{1}),
    jcc("a", ".Lbd_err"),
    shl_ri(int64_t{10}, int64_t{63}),
    or_rr(int64_t{0}, int64_t{10}),
    label(".Lbd_one_st"),
    cmp_ri(int64_t{8}, int64_t{-1}),
    jcc("e", ".Lbd_one_raw"),
    mov_rr(int64_t{11}, int64_t{0}),
    shr_ri(int64_t{0}, int64_t{1}),
    and_ri(int64_t{11}, int64_t{1}),
    neg_r(int64_t{11}),
    xor_rr(int64_t{0}, int64_t{11}),
    label(".Lbd_one_raw"),
    mov_mr(int64_t{12}, int64_t{0}, int64_t{0}),
    label(".Lbd_done"),
    mov_rr(int64_t{0}, int64_t{6}),
    sub_rr(int64_t{0}, int64_t{7}),
    shl_ri(int64_t{0}, int64_t{3}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    ret(),
    label(".Lbd_err"),
    mov_ri(int64_t{0}, int64_t{-8}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    ret()
  );
}

/// Emit `rt_ffi_leb128_enc_bmi2` part A: zero-push frameless array & 1-byte single encoder (atomic on cap full).
// local
[[nodiscard]] AlVal xa_rt_ffi_bmi2_enc_arr_onto(auto acc) {
  return xa_asm(
    acc,
    label("rt_ffi_leb128_enc_bmi2"),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("ge", ".Lbe_arr_entry"),
    cmp_rr(int64_t{1}, int64_t{8}),
    jcc("ae", ".Lbe_err0"),
    mov_rr(int64_t{0}, int64_t{7}),
    cmp_ri(int64_t{6}, int64_t{-1}),
    jcc("e", ".Lbe_1b_chk"),
    mov_rr(int64_t{10}, int64_t{0}),
    shl_ri(int64_t{0}, int64_t{1}),
    sar_ri(int64_t{10}, int64_t{63}),
    xor_rr(int64_t{0}, int64_t{10}),
    label(".Lbe_1b_chk"),
    cmp_ri(int64_t{0}, int64_t{128}),
    jcc("ae", ".Lbe_one_mb"),
    mov_xr8(int64_t{2}, int64_t{1}, int64_t{0}),
    lea_rm(int64_t{0}, int64_t{1}, int64_t{1}),
    shl_ri(int64_t{0}, int64_t{3}),
    ret(),
    label(".Lbe_err0"),
    mov_ri(int64_t{0}, int64_t{-8}),
    ret(),
    label(".Lbe_arr_entry"),
    mov_rr(int64_t{11}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{1}),
    add_rr(int64_t{8}, int64_t{2}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", ".Lbe_done"),
    label(".Lbe_arr_lp"),
    mov_rr(int64_t{0}, int64_t{8}),
    sub_rr(int64_t{0}, int64_t{11}),
    cmp_ri(int64_t{0}, int64_t{10}),
    jcc("b", ".Lbe_arr_tail"),
    mov_rm(int64_t{0}, int64_t{7}, int64_t{0}),
    add_ri(int64_t{7}, int64_t{8}),
    mov_rr(int64_t{1}, int64_t{0}),
    shl_ri(int64_t{0}, int64_t{1}),
    sar_ri(int64_t{1}, int64_t{63}),
    xor_rr(int64_t{0}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{128}),
    jcc("ae", ".Lbe_arr_mb"),
    mov_mr8(int64_t{11}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{11}, int64_t{1}),
    sub_ri(int64_t{6}, int64_t{1}),
    jcc("ne", ".Lbe_arr_lp"),
    jmp(".Lbe_done"),
    label(".Lbe_arr_mb"),
    mov_rr(int64_t{1}, int64_t{0}),
    or_ri(int64_t{1}, int64_t{128}),
    mov_mr8(int64_t{11}, int64_t{0}, int64_t{1}),
    shr_ri(int64_t{0}, int64_t{7}),
    add_ri(int64_t{11}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{128}),
    jcc("ae", ".Lbe_arr_mb"),
    mov_mr8(int64_t{11}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{11}, int64_t{1}),
    sub_ri(int64_t{6}, int64_t{1}),
    jcc("ne", ".Lbe_arr_lp"),
    jmp(".Lbe_done"),
    label(".Lbe_arr_tail"),
    mov_rm(int64_t{0}, int64_t{7}, int64_t{0}),
    add_ri(int64_t{7}, int64_t{8}),
    mov_rr(int64_t{1}, int64_t{0}),
    shl_ri(int64_t{0}, int64_t{1}),
    sar_ri(int64_t{1}, int64_t{63}),
    xor_rr(int64_t{0}, int64_t{1}),
    mov_rr(int64_t{9}, int64_t{0}),
    mov_ri(int64_t{10}, int64_t{1}),
    label(".Lbe_at_cnt"),
    cmp_ri(int64_t{9}, int64_t{128}),
    jcc("b", ".Lbe_at_chk"),
    shr_ri(int64_t{9}, int64_t{7}),
    add_ri(int64_t{10}, int64_t{1}),
    jmp(".Lbe_at_cnt"),
    label(".Lbe_at_chk"),
    mov_rr(int64_t{9}, int64_t{8}),
    sub_rr(int64_t{9}, int64_t{11}),
    cmp_rr(int64_t{9}, int64_t{10}),
    jcc("b", ".Lbe_err0"),
    label(".Lbe_at_wr"),
    cmp_ri(int64_t{0}, int64_t{128}),
    jcc("b", ".Lbe_at_last"),
    mov_rr(int64_t{1}, int64_t{0}),
    or_ri(int64_t{1}, int64_t{128}),
    mov_mr8(int64_t{11}, int64_t{0}, int64_t{1}),
    shr_ri(int64_t{0}, int64_t{7}),
    add_ri(int64_t{11}, int64_t{1}),
    jmp(".Lbe_at_wr"),
    label(".Lbe_at_last"),
    mov_mr8(int64_t{11}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{11}, int64_t{1}),
    sub_ri(int64_t{6}, int64_t{1}),
    jcc("ne", ".Lbe_arr_tail"),
    jmp(".Lbe_done")
  );
}

/// Emit `rt_ffi_leb128_enc_bmi2` part B: zero-push multi-byte single scalar encoder (atomic on cap full).
// local
[[nodiscard]] AlVal xa_rt_ffi_bmi2_enc_one_onto(auto acc) {
  return xa_asm(
    acc,
    label(".Lbe_one_mb"),
    mov_rr(int64_t{11}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{1}),
    add_rr(int64_t{8}, int64_t{2}),
    mov_rr(int64_t{9}, int64_t{8}),
    sub_rr(int64_t{9}, int64_t{11}),
    cmp_ri(int64_t{9}, int64_t{10}),
    jcc("b", ".Lbe_one_tail"),
    label(".Lbe_one_lp"),
    mov_rr(int64_t{1}, int64_t{0}),
    or_ri(int64_t{1}, int64_t{128}),
    mov_mr8(int64_t{11}, int64_t{0}, int64_t{1}),
    shr_ri(int64_t{0}, int64_t{7}),
    add_ri(int64_t{11}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{128}),
    jcc("ae", ".Lbe_one_lp"),
    mov_mr8(int64_t{11}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{11}, int64_t{1}),
    label(".Lbe_done"),
    mov_rr(int64_t{0}, int64_t{11}),
    sub_rr(int64_t{0}, int64_t{2}),
    shl_ri(int64_t{0}, int64_t{3}),
    ret(),
    label(".Lbe_one_tail"),
    mov_rr(int64_t{9}, int64_t{0}),
    mov_ri(int64_t{10}, int64_t{1}),
    label(".Lbe_ot_cnt"),
    cmp_ri(int64_t{9}, int64_t{128}),
    jcc("b", ".Lbe_ot_chk"),
    shr_ri(int64_t{9}, int64_t{7}),
    add_ri(int64_t{10}, int64_t{1}),
    jmp(".Lbe_ot_cnt"),
    label(".Lbe_ot_chk"),
    mov_rr(int64_t{9}, int64_t{8}),
    sub_rr(int64_t{9}, int64_t{11}),
    cmp_rr(int64_t{9}, int64_t{10}),
    jcc("b", ".Lbe_err0"),
    jmp(".Lbe_one_lp")
  );
}

/// True when any LEB128/ZigZag FFI runtime routine is in the shaken runtime routine set `rt-names`.
[[nodiscard]] AlVal xa_rt_ffi_bmi2_needed_p(auto rt_names) {
  return ((!(al_is_null(xa_sb_has_p("rt_ffi_read_leb128_core", rt_names)))) ||
    (!(al_is_null(xa_sb_has_p("rt_ffi_read_zigzag_arr_core", rt_names)))) ||
    (!(al_is_null(xa_sb_has_p("rt_ffi_write_leb128_core", rt_names)))) ||
    (!(al_is_null(xa_sb_has_p("rt_ffi_write_zigzag_arr_core", rt_names)))));
}

/// True when any LEB128/ZigZag FFI runtime routine appears in AIR-L function list `fns`.
[[nodiscard]] AlVal xa_rt_ffi_bmi2_needed_p_fns(auto fns) {
  if (al_is_null(fns)) {
    return nullptr;
  } else {
    const auto nm = al_str(xa_air_fn_name(al_head(fns)));
    if (al_equal(nm, "rt_ffi_read_leb128_core") ||
      al_equal(nm, "rt_ffi_read_zigzag_arr_core") ||
      al_equal(nm, "rt_ffi_write_leb128_core") ||
      al_equal(nm, "rt_ffi_write_zigzag_arr_core")) {
      return true;
    } else {
      return xa_rt_ffi_bmi2_needed_p_fns(al_tail(fns));
    }
  }
}

/// Append the x86-64 BMI2 LEB128/ZigZag hardware leaf suite onto `base` if `rt-mod` includes any LEB128 core routine.
[[nodiscard]] AlVal xa_rt_ffi_bmi2_maybe_append(auto base, auto rt_mod) {
  if (al_truthy(xa_rt_ffi_bmi2_needed_p_fns(xa_air_mod_funcs(rt_mod)))) {
    return xa_append_fast(base, xa_rt_ffi_bmi2_x64_ir());
  } else {
    return base;
  }
}

/// Emit the x86-64 BMI1/BMI2 LEB128/ZigZag hardware leaf suite as an xa-asm IR list.
[[nodiscard]] AlVal xa_rt_ffi_bmi2_x64_ir() {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = nullptr;
    [[maybe_unused]] const auto _x_th_2 = xa_rt_ffi_bmi2_probe_onto(_x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_rt_ffi_bmi2_dec_arr_onto(_x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_rt_ffi_bmi2_dec_one_onto(_x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_rt_ffi_bmi2_enc_arr_onto(_x_th_4);
    return xa_rt_ffi_bmi2_enc_one_onto(_x_th_5);
  }());
}

/// Skip a feature's set-to-one block if the environment contains an exact override string.
/// Keep r8 (maximum CPUID leaf) and r9 (CPUID.1 ECX) live across the scan.
// local
[[nodiscard]] AlVal xa_air_m4b_tramp_fpx_override(auto word, auto prefix, auto disabled, auto acc) {
  const auto lp = al_cat(prefix, "_next");
  const auto cmp = al_cat(prefix, "_cmp");
  const auto done = al_cat(prefix, "_done");
  return xa_asm(
    acc,
    mov_rrip(int64_t{11}, "rt_cli_envp"),
    cmp_ri(int64_t{11}, int64_t{0}),
    jcc("e", done),
    label(lp),
    mov_rm(int64_t{1}, int64_t{11}, int64_t{0}),
    add_ri(int64_t{11}, int64_t{8}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", done),
    lea_rip(int64_t{10}, word),
    label(cmp),
    movzx_rm8(int64_t{0}, int64_t{1}, int64_t{0}),
    movzx_rm8(int64_t{2}, int64_t{10}, int64_t{0}),
    cmp_rr(int64_t{0}, int64_t{2}),
    jcc("ne", lp),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", disabled),
    add_ri(int64_t{1}, int64_t{1}),
    add_ri(int64_t{10}, int64_t{1}),
    jmp(cmp),
    label(done)
  );
}

/// Detect F16C independently of AVX2 or FMA, including operating system support for XMM/YMM state.
// local
[[nodiscard]] AlVal xa_air_m4b_tramp_detect_f16c(auto acc) {
  const auto a = xa_asm(
    acc,
    mov_rr(int64_t{10}, int64_t{9}),
    and_ri(int64_t{10}, int64_t{939524096}),
    cmp_ri(int64_t{10}, int64_t{939524096}),
    jcc("ne", ".Lm4b_cpu_chk_avx2"),
    xor_rr(int64_t{1}, int64_t{1}),
    xgetbv(),
    and_ri(int64_t{0}, int64_t{6}),
    cmp_ri(int64_t{0}, int64_t{6}),
    jcc("ne", ".Lm4b_cpu_chk_avx2")
  );
  const auto b = xa_air_m4b_tramp_fpx_override(
    "m4b_env_force_no_f16c",
    ".Lm4b_no_f16c",
    ".Lm4b_cpu_chk_avx2",
    a
  );
  return xa_asm(
    b,
    mov_ri(int64_t{0}, int64_t{1}),
    mov_ripr("rt_has_f16c", int64_t{0}),
    label(".Lm4b_cpu_chk_avx2")
  );
}

/// Env key that the emitted `rt_ffi_bmi2_probe` IR stores at `[rsp+0..)` before scanning envp, rebuilt from each
/// `mov-ri rax, imm` and the contiguous 4- or 1-byte rax store after it (self-test guard), or nil when not contiguous.
[[nodiscard]] AlVal xa_rt_bmi2_probe_key(auto ir, auto imm, auto acc, auto n) {
  if (al_is_null(ir)) {
    return nullptr;
  } else {
    const auto ins = al_head(ir);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) && al_equal(al_nth(int64_t{1}, ins), ".Lbmi2_env_lp")) {
      return al_bytes_concat(al_reverse(acc));
    } else if ((op == int64_t{4}) && (al_nth(int64_t{1}, ins) == int64_t{0})) {
      return xa_rt_bmi2_probe_key(al_tail(ir), al_nth(int64_t{2}, ins), acc, n);
    } else if ((op == int64_t{136}) &&
      (al_nth(int64_t{1}, ins) == int64_t{4}) &&
      (al_nth(int64_t{2}, ins) == n) &&
      (al_nth(int64_t{3}, ins) == int64_t{0})) {
      return xa_rt_bmi2_probe_key(
        al_tail(ir),
        imm,
        al_cons(al_bytes_byte((al_shr(imm, int64_t{24}) & int64_t{255})), al_cons(al_bytes_byte((al_shr(imm, int64_t{16}) & int64_t{255})), al_cons(al_bytes_byte((al_shr(imm, int64_t{8}) & int64_t{255})), al_cons(al_bytes_byte((imm & int64_t{255})), acc)))),
        al_fx_add(n, int64_t{4})
      );
    } else if ((op == int64_t{39}) &&
      (al_nth(int64_t{1}, ins) == int64_t{4}) &&
      (al_nth(int64_t{2}, ins) == n) &&
      (al_nth(int64_t{3}, ins) == int64_t{0})) {
      return xa_rt_bmi2_probe_key(
        al_tail(ir),
        imm,
        al_cons(al_bytes_byte((imm & int64_t{255})), acc),
        al_fx_add(n, int64_t{1})
      );
    } else {
      return xa_rt_bmi2_probe_key(al_tail(ir), imm, acc, n);
    }
  }
}

/// Report whether target descriptor `td` enables the x86-64 Linux ELF zero-copy `c-str` leaf entry (`gs:` only).
[[nodiscard]] AlVal xa_ffi_cstr_leaf_target_p(auto td) {
  return al_or(
    al_is_null(td),
    [&]() -> AlVal {
      return al_and(xa_tgt_x64_p(td), [&]() -> AlVal { return (!al_truthy(xa_tgt_tc_r15_p(td))); });
    }
  );
}

/// Report whether `ret-ty` is a scalar C return type supported by the zero-copy `c-str` leaf wrapper.
[[nodiscard]] AlVal xa_ffi_cstr_ret_ok_p(auto ret_ty) {
  return xa_be_x64_leaf_in_p(
    ret_ty,
    sexp("i64", "int", "u64", "c-ptr", "i32", "u32", "bool", "void")
  );
}

/// Report whether `ret-ty` requires the AIR-L closure to prove a tagged fixnum return value.
[[nodiscard]] AlVal xa_ffi_cstr_ret_fix_p(auto ret_ty) {
  return xa_be_x64_leaf_in_p(ret_ty, sexp("i64", "int", "u64", "c-ptr", "i32", "u32"));
}

/// Check `export-c` signature eligibility: 1..6 SysV GPR params with at least one `c-str` and a supported scalar return.
[[nodiscard]] AlVal xa_ffi_cstr_sig_ok_p(auto params, auto ret_ty, auto n, auto has_cstr) {
  if (al_is_null(params)) {
    return al_and(has_cstr, [&]() -> AlVal { return xa_ffi_cstr_ret_ok_p(ret_ty); });
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    if (n >= int64_t{6}) {
      return nullptr;
    } else if (al_equal(fty, "c-str")) {
      return xa_ffi_cstr_sig_ok_p(al_tail(params), ret_ty, al_fx_add(n, int64_t{1}), true);
    } else if (al_truthy(xa_be_x64_leaf_int_fty_p(fty)) || al_equal(fty, "bool")) {
      return xa_ffi_cstr_sig_ok_p(al_tail(params), ret_ty, al_fx_add(n, int64_t{1}), has_cstr);
    } else {
      return nullptr;
    }
  }
}

/// Return SysV GPR numbers holding `c-str` parameters at root entry.
// local
[[nodiscard]] AlVal xa_ffi_cstr_cstr_regs(auto params, auto gi, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    return xa_ffi_cstr_cstr_regs(
      al_tail(params),
      al_fx_add(gi, int64_t{1}),
      al_if(al_equal(xa_be_x64_param_fty(al_head(params)), "c-str"), [&]() { return al_cons(al_nth(gi, sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9})), acc); }, [&]() { return acc; })
    );
  }
}

/// Count `c-str` parameters in `params`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_cnt_cstr(auto params, auto n) {
  if (al_is_null(params)) {
    return n;
  } else {
    return xa_ffi_cstr_cnt_cstr(
      al_tail(params),
      al_if(al_equal(xa_be_x64_param_fty(al_head(params)), "c-str"), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return n; })
    );
  }
}

/// Compute wrapper stack frame size `W >= raw` with `W % 16 == 8` (24 bytes for single `c-str` arg).
// local
[[nodiscard]] AlVal xa_ffi_cstr_frame_size(auto ng, auto nc) {
  if ((ng == int64_t{1}) && (nc == int64_t{1})) {
    return int64_t{24};
  } else {
    const auto raw = al_fx_add(al_fx_mul(ng, int64_t{8}), al_fx_mul(nc, int64_t{24}));
    const auto rem = (raw & int64_t{15});
    if (rem <= int64_t{8}) {
      return al_fx_add(al_fx_sub(raw, rem), int64_t{8});
    } else {
      return al_fx_add(al_fx_sub(raw, rem), int64_t{24});
    }
  }
}

/// Emit NULL checks (`test r, r; je l-slow`) for every `c-str` parameter register onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_null_chks(auto params, auto gi, auto l_slow, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    const auto reg = al_nth(gi, sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}));
    return xa_ffi_cstr_null_chks(
      al_tail(params),
      al_fx_add(gi, int64_t{1}),
      l_slow,
      al_if(al_equal(fty, "c-str"), [&]() { return al_cons(al_list(int64_t{5}, "e", l_slow), al_cons(al_list(int64_t{28}, reg, reg), acc)); }, [&]() { return acc; })
    );
  }
}

/// Save all original SysV C GPR arguments to `[rsp + i*8]` (or `[rsp + 16]` for the single `c-str` fast frame).
// local
[[nodiscard]] AlVal xa_ffi_cstr_save_args(auto ng, auto nc, auto i, auto acc) {
  if ((ng == int64_t{1}) && (nc == int64_t{1})) {
    return al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{16}, int64_t{7}), acc);
  } else if (i >= ng) {
    return acc;
  } else {
    return xa_ffi_cstr_save_args(
      ng,
      nc,
      al_fx_add(i, int64_t{1}),
      al_cons(al_list(
        int64_t{3},
        int64_t{4},
        al_fx_mul(i, int64_t{8}),
        al_nth(i, sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}))
      ), acc)
    );
  }
}

/// Restore all original SysV C GPR arguments from the wrapper frame onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_restore_args(auto ng, auto nc, auto i, auto acc) {
  if ((ng == int64_t{1}) && (nc == int64_t{1})) {
    return al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{4}, int64_t{16}), acc);
  } else if (i >= ng) {
    return acc;
  } else {
    return xa_ffi_cstr_restore_args(
      ng,
      nc,
      al_fx_add(i, int64_t{1}),
      al_cons(al_list(
        int64_t{2},
        al_nth(i, sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9})),
        int64_t{4},
        al_fx_mul(i, int64_t{8})
      ), acc)
    );
  }
}

/// Emit `rt_lib_cstr_len` + 24-byte stack descriptor stores for each `c-str` parameter onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_emit_descs(auto params, auto gi, auto ng, auto nc, auto doff, auto l_bail, auto first_p, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else if (!(al_equal(xa_be_x64_param_fty(al_head(params)), "c-str"))) {
    return xa_ffi_cstr_emit_descs(
      al_tail(params),
      al_fx_add(gi, int64_t{1}),
      ng,
      nc,
      doff,
      l_bail,
      first_p,
      acc
    );
  } else {
    const auto one_cstr = ((ng == int64_t{1}) && (nc == int64_t{1}));
    const auto a0 = al_if((al_truthy(first_p) && (gi == int64_t{0})), [&]() { return acc; }, [&]() { return al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{4}, al_fx_mul(gi, int64_t{8})), acc); });
    const auto a1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{9}, "rt_lib_cstr_len"), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{28}, int64_t{0}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{5}, "s", l_bail), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{142}, int64_t{4}, doff, int64_t{-1}), _x_th_4);
      return al_cons(al_list(int64_t{3}, int64_t{4}, al_fx_add(doff, int64_t{8}), int64_t{0}), _x_th_5);
    }();
    const auto a2 = al_if(al_truthy(one_cstr), [&]() { return a1; }, [&]() { return al_cons(al_list(int64_t{3}, int64_t{4}, al_fx_add(doff, int64_t{16}), int64_t{11}), al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{4}, al_fx_mul(gi, int64_t{8})), a1)); });
    return xa_ffi_cstr_emit_descs(
      al_tail(params),
      al_fx_add(gi, int64_t{1}),
      ng,
      nc,
      al_fx_add(doff, int64_t{24}),
      l_bail,
      nullptr,
      a2
    );
  }
}

/// Load Alien argument registers `rdi..r9` from saved C args and stack borrowed descriptors onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_load_args(auto params, auto gi, auto ng, auto nc, auto doff, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    const auto reg = al_nth(gi, sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}));
    if (al_equal(fty, "c-str")) {
      return xa_ffi_cstr_load_args(
        al_tail(params),
        al_fx_add(gi, int64_t{1}),
        ng,
        nc,
        al_fx_add(doff, int64_t{24}),
        al_cons(al_list(int64_t{14}, reg, int64_t{4}, al_fx_add(doff, int64_t{2})), acc)
      );
    } else if (al_equal(fty, "i64") ||
      al_equal(fty, "int") ||
      al_equal(fty, "u64") ||
      al_equal(fty, "c-ptr")) {
      return xa_ffi_cstr_load_args(
        al_tail(params),
        al_fx_add(gi, int64_t{1}),
        ng,
        nc,
        doff,
        al_cons(al_list(int64_t{34}, reg, int64_t{3}), al_cons(al_list(int64_t{2}, reg, int64_t{4}, al_fx_mul(gi, int64_t{8})), acc))
      );
    } else if (al_equal(fty, "i32")) {
      return xa_ffi_cstr_load_args(
        al_tail(params),
        al_fx_add(gi, int64_t{1}),
        ng,
        nc,
        doff,
        al_cons(al_list(int64_t{34}, reg, int64_t{3}), al_cons(al_list(int64_t{145}, int64_t{32}, reg, reg), al_cons(al_list(int64_t{2}, reg, int64_t{4}, al_fx_mul(gi, int64_t{8})), acc)))
      );
    } else if (al_equal(fty, "u32")) {
      return xa_ffi_cstr_load_args(
        al_tail(params),
        al_fx_add(gi, int64_t{1}),
        ng,
        nc,
        doff,
        al_cons(al_list(int64_t{34}, reg, int64_t{3}), al_cons(al_list(int64_t{56}, reg, reg), al_cons(al_list(int64_t{2}, reg, int64_t{4}, al_fx_mul(gi, int64_t{8})), acc)))
      );
    } else if (al_equal(fty, "bool")) {
      return xa_ffi_cstr_load_args(
        al_tail(params),
        al_fx_add(gi, int64_t{1}),
        ng,
        nc,
        doff,
        [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{38}, reg, int64_t{4}, al_fx_mul(gi, int64_t{8})), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{141}, reg), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{28}, reg, reg), _x_th_3);
          [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{4}, int64_t{11}, int64_t{7}), _x_th_4);
          [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{16}, int64_t{10}, "rt_val_t"), _x_th_5);
          [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{76}, "ne", int64_t{11}, int64_t{10}), _x_th_6);
          return al_cons(al_list(int64_t{1}, reg, int64_t{11}), _x_th_7);
        }()
      );
    } else {
      return xa_ffi_cstr_load_args(al_tail(params), al_fx_add(gi, int64_t{1}), ng, nc, doff, acc);
    }
  }
}

/// Emit scalar C return conversion and range-check bailout for `ret-ty` onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_ret_conv(auto ret_ty, auto l_bail, auto acc) {
  if (al_equal(ret_ty, "i64") || al_equal(ret_ty, "int")) {
    return al_cons(al_list(int64_t{36}, int64_t{0}, int64_t{3}), acc);
  } else if (al_equal(ret_ty, "u64") || al_equal(ret_ty, "c-ptr")) {
    return al_cons(al_list(int64_t{5}, "s", l_bail), al_cons(al_list(int64_t{28}, int64_t{0}, int64_t{0}), al_cons(al_list(int64_t{36}, int64_t{0}, int64_t{3}), acc)));
  } else if (al_equal(ret_ty, "i32")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{36}, int64_t{0}, int64_t{3}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{145}, int64_t{32}, int64_t{11}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{22}, int64_t{0}, int64_t{11}), _x_th_3);
    return al_cons(al_list(int64_t{5}, "ne", l_bail), _x_th_4);
  } else if (al_equal(ret_ty, "u32")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{36}, int64_t{0}, int64_t{3}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{1}, int64_t{11}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{35}, int64_t{11}, int64_t{32}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_4);
    return al_cons(al_list(int64_t{5}, "ne", l_bail), _x_th_5);
  } else if (al_equal(ret_ty, "bool")) {
    return al_cons(al_list(int64_t{141}, int64_t{0}), al_cons(al_list(int64_t{140}, "ne", int64_t{0}), al_cons(al_list(int64_t{10}, int64_t{0}, int64_t{7}), acc)));
  } else {
    return acc;
  }
}

/// Assign unique STB_LOCAL clone symbols `xa_cz_<c-sym>_<k>` so each clone receives its own DWARF FDE.
// local
[[nodiscard]] AlVal xa_ffi_cstr_cl_map(auto order, auto c_sym, auto k, auto m) {
  if (al_is_null(order)) {
    return m;
  } else {
    return xa_ffi_cstr_cl_map(
      al_tail(order),
      c_sym,
      al_fx_add(k, int64_t{1}),
      al_put(m, al_head(order), al_cat("xa_cz_", al_cat(c_sym, al_cat("_", al_str(k)))))
    );
  }
}

/// Clone every verified user function in `order`, returning concatenated MIR or nil if any clone fails.
// local
[[nodiscard]] AlVal xa_ffi_cstr_clone_all(auto order, auto idx, auto cl_map, auto only_bor, auto root_lbl, auto root_cregs, auto c_sym, auto k, auto acc) {
  if (al_is_null(order)) {
    return xa_obj_flatten_irs_rev(al_reverse(acc), nullptr);
  } else {
    const auto hlbl = al_head(order);
    const auto hit = al_get(idx, hlbl);
    const auto l_cl = al_get(cl_map, hlbl);
    const auto pfx = al_cat(".Lcz_b_", al_cat(c_sym, al_cat("_", al_cat(al_str(k), "_"))));
    const auto cregs = al_if(al_equal(hlbl, root_lbl), [&]() { return root_cregs; }, [&]() { return nullptr; });
    const auto cir = al_if(al_is_null(hit), [&]() { return nullptr; }, [&]() { return xa_ffi_cstr_clone_one(hlbl, al_tail(hit), cl_map, only_bor, cregs, l_cl, pfx); });
    if (al_is_null(cir)) {
      return nullptr;
    } else {
      return xa_ffi_cstr_clone_all(
        al_tail(order),
        idx,
        cl_map,
        only_bor,
        root_lbl,
        root_cregs,
        c_sym,
        al_fx_add(k, int64_t{1}),
        al_cons(cir, acc)
      );
    }
  }
}

/// Emit inline page-safe 0..32B SSE2 strnlen fast path (3 aligned 16B loads cover 0..32B at any alignment), else call.
// local
[[nodiscard]] AlVal xa_ffi_cstr_emit_len_fast(auto l_len0, auto l_len1, auto l_lens, auto l_dn, auto acc) {
  return xa_rev_prepend(
    al_list(
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{31}, int64_t{0}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{1}, int64_t{7}),
      al_list(int64_t{31}, int64_t{1}, int64_t{15}),
      al_list(int64_t{168}, int64_t{0}, int64_t{0}),
      al_list(int64_t{81}, int64_t{1}, int64_t{0}, int64_t{0}),
      al_list(int64_t{82}, int64_t{1}, int64_t{0}),
      al_list(int64_t{84}, int64_t{11}, int64_t{1}),
      al_list(int64_t{58}, int64_t{11}),
      al_list(int64_t{28}, int64_t{11}, int64_t{11}),
      al_list(int64_t{5}, "ne", l_len0),
      al_list(int64_t{81}, int64_t{1}, int64_t{0}, int64_t{16}),
      al_list(int64_t{82}, int64_t{1}, int64_t{0}),
      al_list(int64_t{84}, int64_t{2}, int64_t{1}),
      al_list(int64_t{28}, int64_t{2}, int64_t{2}),
      al_list(int64_t{5}, "ne", l_len1),
      al_list(int64_t{81}, int64_t{1}, int64_t{0}, int64_t{32}),
      al_list(int64_t{82}, int64_t{1}, int64_t{0}),
      al_list(int64_t{84}, int64_t{2}, int64_t{1}),
      al_list(int64_t{28}, int64_t{2}, int64_t{2}),
      al_list(int64_t{5}, "e", l_lens),
      al_list(int64_t{189}, int64_t{0}, int64_t{2}),
      al_list(int64_t{11}, int64_t{0}, int64_t{32}),
      al_list(int64_t{24}, int64_t{0}, int64_t{1}),
      al_list(int64_t{0}, l_dn),
      al_list(int64_t{142}, int64_t{4}, int64_t{0}, int64_t{-1}),
      al_list(int64_t{3}, int64_t{4}, int64_t{8}, int64_t{0})
    ),
    acc
  );
}

/// Emit cold inline-strnlen tails (`l-len0` for chunk 0, `l-len1` for chunk 1, `l-lens` calling `rt_lib_cstr_len`).
// local
[[nodiscard]] AlVal xa_ffi_cstr_emit_len_tails(auto l_len0, auto l_len1, auto l_lens, auto l_dn, auto l_bail, auto acc) {
  return xa_rev_prepend(
    al_list(
      al_list(int64_t{0}, l_len0),
      al_list(int64_t{189}, int64_t{0}, int64_t{11}),
      al_list(int64_t{7}, l_dn),
      al_list(int64_t{0}, l_len1),
      al_list(int64_t{189}, int64_t{0}, int64_t{2}),
      al_list(int64_t{11}, int64_t{0}, int64_t{16}),
      al_list(int64_t{24}, int64_t{0}, int64_t{1}),
      al_list(int64_t{7}, l_dn),
      al_list(int64_t{0}, l_lens),
      al_list(int64_t{9}, "rt_lib_cstr_len"),
      al_list(int64_t{28}, int64_t{0}, int64_t{0}),
      al_list(int64_t{5}, "s", l_bail),
      al_list(int64_t{7}, l_dn)
    ),
    acc
  );
}

/// Assemble the zero-copy `c-str` leaf-entry trampoline ahead of `slow0`, placing `xa_cz_*` FDEs after `slow0`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_emit_tramp(auto c_sym, auto flbl, auto params, auto ret_ty, auto on_err, auto l_cl0, auto clones) {
  const auto l_slow = al_cat(".Ltramp_slow_", c_sym);
  const auto l_bail = al_cat(".Lcz_bail_", c_sym);
  const auto slow0 = xa_be_x64_emit_export_c_tramp_sysv_v2_err(c_sym, flbl, params, ret_ty, nullptr, on_err);
  const auto ng = xa_list_len(params);
  const auto nc = xa_ffi_cstr_cnt_cstr(params, int64_t{0});
  const auto one_cstr = ((ng == int64_t{1}) && (nc == int64_t{1}));
  const auto w = xa_ffi_cstr_frame_size(ng, nc);
  const auto doff0 = al_if(al_truthy(one_cstr), [&]() { return int64_t{0}; }, [&]() { return al_fx_mul(ng, int64_t{8}); });
  const auto l_len0 = al_cat(".Lcz_l0_", c_sym);
  const auto l_len1 = al_cat(".Lcz_l1_", c_sym);
  const auto l_lens = al_cat(".Lcz_ls_", c_sym);
  const auto l_dn = al_cat(".Lcz_ld_", c_sym);
  const auto g0 = xa_rev_prepend(
    al_list(
      al_list(int64_t{0}, c_sym),
      al_list(int64_t{16}, int64_t{11}, "rt_lib_init_state"),
      al_list(int64_t{33}, int64_t{11}, int64_t{1}),
      al_list(int64_t{16}, int64_t{10}, "rt_lib_err_active"),
      al_list(int64_t{25}, int64_t{11}, int64_t{10}),
      al_list(int64_t{16}, int64_t{10}, "rt_lib_init_errbuf"),
      al_list(int64_t{31}, int64_t{10}, int64_t{255}),
      al_list(int64_t{25}, int64_t{11}, int64_t{10})
    ),
    nullptr
  );
  const auto g1 = xa_ffi_cstr_null_chks(
    params,
    int64_t{0},
    l_slow,
    al_cons(al_list(int64_t{5}, "ne", l_slow), xa_be_x64_leaf_chk_args_td(params, nullptr, g0))
  );
  const auto g1b = xa_ffi_cstr_save_args(
    ng,
    nc,
    int64_t{0},
    al_cons(al_list(int64_t{12}, int64_t{4}, w), g1)
  );
  const auto g1c = al_if(al_truthy(one_cstr), [&]() { return xa_ffi_cstr_emit_len_fast(l_len0, l_len1, l_lens, l_dn, g1b); }, [&]() { return xa_ffi_cstr_emit_descs(params, int64_t{0}, ng, nc, doff0, l_bail, true, g1b); });
  const auto g2a = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = g1c;
    [[maybe_unused]] const auto _x_th_2 = xa_ffi_cstr_load_args(params, int64_t{0}, ng, nc, doff0, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, l_cl0), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{10}, int64_t{0}, int64_t{15}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{5}, "e", l_bail), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_ffi_cstr_ret_conv(ret_ty, l_bail, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{11}, int64_t{4}, w), _x_th_6);
    return al_cons(al_list(int64_t{21}), _x_th_7);
  }();
  const auto g2b = al_if(al_truthy(one_cstr), [&]() { return xa_ffi_cstr_emit_len_tails(l_len0, l_len1, l_lens, l_dn, l_bail, g2a); }, [&]() { return g2a; });
  const auto g2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_cons(al_list(int64_t{0}, l_bail), g2b);
    [[maybe_unused]] const auto _x_th_2 = xa_ffi_cstr_restore_args(ng, nc, int64_t{0}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{11}, int64_t{4}, w), _x_th_2);
    return al_cons(al_list(int64_t{7}, l_slow), _x_th_3);
  }();
  if (al_equal(al_head(slow0), al_list(int64_t{0}, c_sym))) {
    return xa_rev_prepend(
      g2,
      xa_append_fast(al_cons(al_list(int64_t{0}, l_slow), al_tail(slow0)), clones)
    );
  } else {
    throw std::runtime_error(al_str(al_cat("xa-ffi-cstr-emit-tramp: general trampoline must start at its C symbol: ", c_sym)));
  }
}

/// Dispatch x86-64 `--lib` leaf trampoline: scalar/f64 leaf first, falling back to zero-copy borrowed `c-str` leaf.
[[nodiscard]] AlVal xa_ffi_cstr_leaf_or_scalar(auto d, auto flbl, auto fn_lbl_map, auto idx, auto td) {
  const auto s = xa_be_x64_leaf_tramp_try(d, flbl, idx, td);
  if (!al_is_null(s)) {
    return s;
  } else {
    return xa_ffi_cstr_leaf_tramp_try(d, flbl, fn_lbl_map, idx, td);
  }
}

/// Try to build a TC-free zero-copy borrowed `c-str` leaf trampoline for export `d`, returning MIR or nil when declined.
[[nodiscard]] AlVal xa_ffi_cstr_leaf_tramp_try(auto d, auto flbl, auto fn_lbl_map, auto idx, auto td) {
  const auto params = xa_ffi_exp_params(d);
  const auto ret_ty = al_str(xa_ffi_exp_ret(d));
  const auto c_sym = xa_ffi_exp_c_sym(d);
  const auto hit = al_get(idx, flbl);
  if (!(al_truthy(xa_ffi_cstr_leaf_target_p(td)) &&
    al_is_pair(hit) &&
    al_truthy(xa_ffi_cstr_sig_ok_p(params, ret_ty, int64_t{0}, nullptr)) &&
    al_equal(al_string_downcase(al_str(xa_air_fn_name(al_head(hit)))), al_string_downcase(al_str(xa_ffi_exp_alien_fn(d)))))) {
    return nullptr;
  } else {
    const auto ar = xa_ffi_cstr_air_closure_ok(flbl, params, ret_ty, fn_lbl_map, idx);
    if (al_is_null(ar)) {
      return nullptr;
    } else {
      const auto order = al_nth(int64_t{0}, ar);
      const auto only_bor = (!(al_truthy(al_nth(int64_t{1}, ar))));
      const auto rcalled = al_nth(int64_t{2}, ar);
      const auto cl_map = xa_ffi_cstr_cl_map(order, c_sym, int64_t{0}, AlMap{});
      const auto cregs = al_if(al_truthy(rcalled), [&]() { return nullptr; }, [&]() { return xa_ffi_cstr_cstr_regs(params, int64_t{0}, nullptr); });
      const auto clones = xa_ffi_cstr_clone_all(
        order,
        idx,
        cl_map,
        only_bor,
        flbl,
        cregs,
        c_sym,
        int64_t{0},
        nullptr
      );
      if (al_is_null(clones)) {
        return nullptr;
      } else {
        return xa_ffi_cstr_emit_tramp(
          c_sym,
          flbl,
          params,
          ret_ty,
          xa_ffi_exp_on_error(d),
          al_get(cl_map, flbl),
          clones
        );
      }
    }
  }
}

