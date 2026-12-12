// [Alien pure view (cpp) | 31 fns, 0 structs | 4 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<std::string> al_sys_argv() { return {}; }

[[nodiscard]] AlVal xa_be_leaf_stc_ffff();
[[nodiscard]] AlVal xa_be_leaf_stc_max(auto xs, auto m);
[[nodiscard]] AlVal xa_be_leaf_stc_a64_words(auto ws);
[[nodiscard]] AlVal xa_be_leaf_stc_words_rev(auto ws, auto acc);
[[nodiscard]] AlVal xa_be_leaf_stc_bundle(auto leaf_p);
[[nodiscard]] AlVal xa_be_leaf_stc_macho_shape(auto leaf_p);
[[nodiscard]] AlVal xa_be_leaf_stc_macho_payload();
[[nodiscard]] AlVal xa_be_leaf_stc_t9_fast(auto isa, auto c_sym, auto op);

/// `-O2` AIR-L of the spilling four-argument `f64` kernel `f64-wide` (bench/leaf_cabi/frames.aln).
[[nodiscard]] AlVal xa_be_leaf_fx_f64wide() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func f64-wide ((a val) (b val) (c val) (d val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap noreturn) loop-opt)",
      "    (block entry ((a val) (b val) (c val) (d val))",
      "      (= (l_0 i64) (l.val.bits a))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (l_2 b1) (l.eq l_1 (i 5)))",
      "      (br l_2 lb_0 lb_3))",
      "    (block lb_0 ()",
      "      (= (l_3 val) (h.refine a (fact (tag 5))))",
      "      (= (l_4 i64) (l.load (type i64) l_3 (i -5)))",
      "      (= (l_5 i64) (l.and l_4 (i 248)))",
      "      (= (l_6 b1) (l.eq l_5 (i 216)))",
      "      (br l_6 lb_2 lb_3))",
      "    (block lb_2 ()",
      "      (= (l_8 i64) (l.val.bits b))",
      "      (= (l_9 i64) (l.and l_8 (i 7)))",
      "      (= (l_10 b1) (l.eq l_9 (i 5)))",
      "      (br l_10 lb_4 lb_3))",
      "    (block lb_4 ()",
      "      (= (l_11 val) (h.refine b (fact (tag 5))))",
      "      (= (l_12 i64) (l.load (type i64) l_11 (i -5)))",
      "      (= (l_13 i64) (l.and l_12 (i 248)))",
      "      (= (l_14 b1) (l.eq l_13 (i 216)))",
      "      (br l_14 lb_6 lb_3))",
      "    (block lb_6 ()",
      "      (= (l_16 i64) (l.val.bits c))",
      "      (= (l_17 i64) (l.and l_16 (i 7)))",
      "      (= (l_18 b1) (l.eq l_17 (i 5)))",
      "      (br l_18 lb_7 lb_3))",
      "    (block lb_7 ()",
      "      (= (l_19 val) (h.refine c (fact (tag 5))))",
      "      (= (l_20 i64) (l.load (type i64) l_19 (i -5)))",
      "      (= (l_21 i64) (l.and l_20 (i 248)))",
      "      (= (l_22 b1) (l.eq l_21 (i 216)))",
      "      (br l_22 lb_9 lb_3))",
      "    (block lb_9 ()",
      "      (= (l_24 i64) (l.val.bits d))",
      "      (= (l_25 i64) (l.and l_24 (i 7)))",
      "      (= (l_26 b1) (l.eq l_25 (i 5)))",
      "      (br l_26 lb_10 lb_3))",
      "    (block lb_10 ()",
      "      (= (l_27 val) (h.refine d (fact (tag 5))))",
      "      (= (l_28 i64) (l.load (type i64) l_27 (i -5)))",
      "      (= (l_29 i64) (l.and l_28 (i 248)))",
      "      (= (l_30 b1) (l.eq l_29 (i 216)))",
      "      (br l_30 body_0 lb_3))",
      "    (block body_0 ()",
      "      (= (l_32 f64) (l.load (type f64) a (i 3)))",
      "      (= (l_33 f64) (l.load (type f64) b (i 3)))",
      "      (= (l_34 f64) (l.fmul l_32 l_33))",
      "      (= (l_35 f64) (l.load (type f64) c (i 3)))",
      "      (= (l_36 f64) (l.load (type f64) d (i 3)))",
      "      (= (l_37 f64) (l.fmul l_35 l_36))",
      "      (= (l_40 f64) (l.fadd l_32 l_35))",
      "      (= (l_43 f64) (l.fadd l_33 l_36))",
      "      (= (l_44 f64) (l.fsub l_34 l_37))",
      "      (= (l_45 f64) (l.fsub l_40 l_43))",
      "      (= (l_46 f64) (l.fmul l_44 l_45))",
      "      (= (l_47 f64) (l.fadd l_34 l_40))",
      "      (= (l_48 f64) (l.fmul l_46 l_47))",
      "      (= (l_49 f64) (l.fmul l_34 l_43))",
      "      (= (l_50 f64) (l.fadd l_48 l_49))",
      "      (= (l_51 f64) (l.fmul l_37 l_40))",
      "      (= (l_52 f64) (l.fmul l_45 l_47))",
      "      (= (l_53 f64) (l.fsub l_44 l_52))",
      "      (= (l_54 f64) (l.fadd l_51 l_53))",
      "      (= (l_55 f64) (l.fadd l_50 l_54))",
      "      (= (l_56 ptr) (l.alloc (i 16) (i 4312)))",
      "      (l.store (type f64) l_56 (i 8) l_55)",
      "      (= (r23 val) (l.tag l_56 (i 5)) (facts (kind f64)))",
      "      (ret r23))",
      "    (block lb_3 ()",
      "      (attrs cold)",
      "      (trap (sym type))))"
    )
  );
}

/// Unified clone MIR of f64-wide compiled under the explicit clone context: with the Win64 target descriptor its frame
/// draws XMM temporaries from `(5 4 3 2 1 0)` (w64-p), without it from the shared `(15 14 0 1 2 3)` (the forced-old
/// picker negative of Test #11). cs-p selects the framed callee-saved target.
[[nodiscard]] AlVal xa_be_leaf_stc_w64_mir(auto w64_p, auto cs_p) {
  const auto u = xa_be_leaf_unify(
    xa_be_leaf_st_fn(xa_be_leaf_fx_f64wide(), "f64-wide"),
    xa_be_leaf_stc_ffff(),
    "f64"
  );
  if (al_is_null(u)) {
    return nullptr;
  } else {
    return xa_be_x64_leaf_u_compile(
      al_nth(int64_t{0}, u),
      "f",
      "t",
      al_if(al_truthy(cs_p), [&]() { return xa_be_x64_leaf_ra_tgt_cs(true); }, [&]() { return xa_be_x64_leaf_ra_tgt_win64(); }),
      al_if(al_truthy(w64_p), [&]() { return xa_tgt_lookup("x86-64-pc-windows-msvc"); }, [&]() { return nullptr; })
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_stc_ffff() {
  return sexp(al_cons("a", "f64"), al_cons("b", "f64"), al_cons("c", "f64"), al_cons("d", "f64"));
}

/// Highest XMM register a MIR names (-1 without XMM operands).
[[nodiscard]] AlVal xa_be_leaf_stc_max_xmm(auto mir) {
  const auto us = xa_be_x64_leaf_xmm_used(mir, nullptr);
  if (al_eq(us, al_sym("unknown"))) {
    return int64_t{99};
  } else {
    return xa_be_leaf_stc_max(us, int64_t{-1});
  }
}

[[nodiscard]] AlVal xa_be_leaf_stc_max(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    return xa_be_leaf_stc_max(
      al_tail(xs),
      al_if((al_head(xs) > m), [&]() { return al_head(xs); }, [&]() { return m; })
    );
  }
}

/// Clone check of a Win64 MIR (cs-p framed target, private spill slots), tier or 0.
[[nodiscard]] AlVal xa_be_leaf_stc_w64_tier(auto mir, auto cs_p) {
  if (al_is_null(mir)) {
    return int64_t{-1};
  } else {
    const auto r = xa_be_x64_leaf_u_clone_checked(
      mir,
      "f",
      "t",
      nullptr,
      true,
      cs_p,
      nullptr,
      true,
      nullptr
    );
    if (al_is_null(r)) {
      return int64_t{0};
    } else {
      return al_at_c<1>(r);
    }
  }
}

/// Test #11 / Neon R1 MEDIUM-1 / Sol R1 B4: the Win64 leaf frame's candidate list is the frame-local `(5 4 3 2 1 0)` at
/// selection time (no post-pass rename): every other frame keeps `(15 14 0 1 2 3)`, the Win64 clone never names
/// xmm6..xmm15 and is selected, and the forced-old picker names xmm15 / xmm14 and declines.
[[nodiscard]] AlVal xa_be_leaf_stc_xmm_cases() {
  const auto f29 = xa_air_list_to_vec(xa_be_leaf_st_rep(nullptr, int64_t{29}, nullptr));
  const auto fw = xa_be_x64_fr_with_xmm_cands(
    f29,
    sexp(int64_t{5}, int64_t{4}, int64_t{3}, int64_t{2}, int64_t{1}, int64_t{0})
  );
  const auto nw = xa_be_leaf_stc_w64_mir(true, true);
  const auto no = xa_be_leaf_stc_w64_mir(nullptr, true);
  return al_list(
    al_list(
      "w64-frame-default-candidates",
      xa_be_x64_fr_xmm_cands(f29),
      sexp(int64_t{15}, int64_t{14}, int64_t{0}, int64_t{1}, int64_t{2}, int64_t{3})
    ),
    al_list(
      "w64-frame-leaf-candidates",
      xa_be_x64_fr_xmm_cands(fw),
      sexp(int64_t{5}, int64_t{4}, int64_t{3}, int64_t{2}, int64_t{1}, int64_t{0})
    ),
    al_list(
      "w64-frame-nil-candidates-unchanged",
      al_eq(xa_be_x64_fr_with_xmm_cands(f29, nullptr), f29),
      true
    ),
    al_list("w64-picker-first-volatile", xa_be_x64_pick_xmm_temp(fw, nullptr), int64_t{5}),
    al_list(
      "w64-picker-forbid-skips",
      xa_be_x64_pick_xmm_temp(fw, sexp(int64_t{5}, int64_t{4})),
      int64_t{3}
    ),
    al_list(
      "default-picker-unchanged",
      xa_be_x64_pick_xmm_temp(f29, sexp(int64_t{15})),
      int64_t{14}
    ),
    al_list(
      "w64-direct-temps-no-xmm-above-5",
      (xa_be_leaf_stc_max_xmm(nw) <= int64_t{5}),
      true
    ),
    al_list("w64-direct-temps-clone-tier1", xa_be_leaf_stc_w64_tier(nw, true), int64_t{1}),
    al_list(
      "w64-forced-old-picker-names-xmm14-15",
      (xa_be_leaf_stc_max_xmm(no) >= int64_t{14}),
      true
    ),
    al_list(
      "w64-forced-old-picker-clone-rejected",
      xa_be_leaf_stc_w64_tier(no, true),
      int64_t{0}
    )
  );
}

/// A two-record payload: a Tier-2 export and a declined one.
[[nodiscard]] AlVal xa_be_leaf_stc_recs() {
  return al_list(
    std::vector<AlVal>{
      "fa",
      int64_t{2},
      int64_t{16},
      int64_t{8},
      int64_t{32},
      int64_t{12},
      int64_t{48},
      int64_t{40},
    },
    std::vector<AlVal>{
      "nb",
      int64_t{0},
      int64_t{96},
      int64_t{20},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
    }
  );
}

/// Payload s with byte i replaced by v.
[[nodiscard]] AlVal xa_be_leaf_stc_poke(auto s, auto i, auto v) {
  return al_bytes_concat(al_list(
    al_sub(s, int64_t{0}, i),
    xa_dwc_bytes(al_list(v)),
    al_sub(s, al_fx_add(i, int64_t{1}), al_len(s))
  ));
}

[[nodiscard]] AlVal xa_be_leaf_stc_meta_cases() {
  const auto p = xa_be_leaf_gm_encode(xa_be_leaf_stc_recs());
  const auto d = xa_be_leaf_gm_decode(p);
  return al_list(
    al_list(
      "gm-size-exact",
      al_len(p),
      al_fx_add(al_fx_add(int64_t{16}, int64_t{80}), int64_t{6})
    ),
    al_list("gm-magic", al_sub(p, int64_t{0}, int64_t{8}), "ALNLEAF1"),
    al_list(
      "gm-roundtrip-names",
      al_list(al_at_c<0>(al_nth(int64_t{0}, d)), al_at_c<0>(al_nth(int64_t{1}, d))),
      al_list("fa", "nb")
    ),
    al_list(
      "gm-roundtrip-extents",
      al_list(
        al_at_c<3>(al_nth(int64_t{0}, d)),
        al_at_c<4>(al_nth(int64_t{0}, d)),
        al_at_c<5>(al_nth(int64_t{0}, d)),
        al_at_c<6>(al_nth(int64_t{0}, d)),
        al_at_c<7>(al_nth(int64_t{0}, d)),
        al_at_c<8>(al_nth(int64_t{0}, d))
      ),
      al_list(int64_t{16}, int64_t{8}, int64_t{32}, int64_t{12}, int64_t{48}, int64_t{40})
    ),
    al_list(
      "gm-tier0-zero-fields",
      al_list(
        al_at_c<1>(al_nth(int64_t{1}, d)),
        al_at_c<5>(al_nth(int64_t{1}, d)),
        al_at_c<7>(al_nth(int64_t{1}, d))
      ),
      al_list(int64_t{0}, int64_t{0}, int64_t{0})
    ),
    al_list(
      "gm-rejects-bad-magic",
      xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(p, int64_t{0}, int64_t{66})),
      nullptr
    ),
    al_list(
      "gm-rejects-version-2",
      xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(p, int64_t{8}, int64_t{2})),
      nullptr
    ),
    al_list("gm-rejects-trailing-byte", xa_be_leaf_gm_decode(al_cat(p, "x")), nullptr),
    al_list(
      "gm-rejects-truncated",
      xa_be_leaf_gm_decode(al_sub(p, int64_t{0}, al_fx_sub(al_len(p), int64_t{1}))),
      nullptr
    ),
    al_list(
      "gm-rejects-text-sec-2",
      xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(p, int64_t{24}, int64_t{2})),
      nullptr
    ),
    al_list(
      "gm-rejects-reserved",
      xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(p, int64_t{28}, int64_t{1})),
      nullptr
    ),
    al_list(
      "gm-rejects-tier0-with-fast",
      xa_be_leaf_gm_decode(
        xa_be_leaf_gm_encode(
          al_list(
            std::vector<AlVal>{
              "nb",
              int64_t{0},
              int64_t{96},
              int64_t{20},
              int64_t{120},
              int64_t{4},
              int64_t{0},
              int64_t{0},
            }
          )
        )
      ),
      nullptr
    ),
    al_list(
      "gm-rejects-tier1-zero-slow",
      xa_be_leaf_gm_decode(
        xa_be_leaf_gm_encode(
          al_list(
            std::vector<AlVal>{
              "fa",
              int64_t{1},
              int64_t{16},
              int64_t{8},
              int64_t{32},
              int64_t{12},
              int64_t{48},
              int64_t{0},
            }
          )
        )
      ),
      nullptr
    ),
    al_list(
      "gm-rejects-overlap",
      xa_be_leaf_gm_decode(
        xa_be_leaf_gm_encode(
          al_list(
            std::vector<AlVal>{
              "fa",
              int64_t{1},
              int64_t{16},
              int64_t{8},
              int64_t{32},
              int64_t{12},
              int64_t{48},
              int64_t{40},
            },
            std::vector<AlVal>{
              "nb",
              int64_t{0},
              int64_t{60},
              int64_t{4},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0},
            }
          )
        )
      ),
      nullptr
    ),
    al_list(
      "gm-rejects-dup-names",
      xa_be_leaf_gm_decode(
        xa_be_leaf_gm_encode(
          al_list(
            std::vector<AlVal>{
              "fa",
              int64_t{0},
              int64_t{16},
              int64_t{8},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0},
            },
            std::vector<AlVal>{
              "fa",
              int64_t{0},
              int64_t{32},
              int64_t{8},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0},
            }
          )
        )
      ),
      nullptr
    ),
    al_list(
      "gm-rejects-tier3",
      xa_be_leaf_gm_decode(
        xa_be_leaf_gm_encode(
          al_list(
            std::vector<AlVal>{
              "fa",
              int64_t{3},
              int64_t{16},
              int64_t{8},
              int64_t{32},
              int64_t{12},
              int64_t{48},
              int64_t{40},
            }
          )
        )
      ),
      nullptr
    ),
    al_list(
      "gm-empty-payload-ok",
      xa_be_leaf_gm_decode(xa_be_leaf_gm_encode(nullptr)),
      nullptr
    ),
    al_list(
      "gm-nops-10",
      xa_dwc_bytes(
        al_reverse(al_list(
          int64_t{102},
          int64_t{46},
          int64_t{15},
          int64_t{31},
          int64_t{132},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        ))
      ),
      xa_be_leaf_gm_nops(int64_t{10})
    ),
    al_list("gm-nops-12", al_len(xa_be_leaf_gm_nops(int64_t{12})), int64_t{12}),
    al_list(
      "gm-x64-fill-nops",
      xa_be_leaf_gm_x64_fill_p(
        al_cat(xa_dwc_bytes(al_list(int64_t{195})), xa_be_leaf_gm_nops(int64_t{15})),
        int64_t{1},
        int64_t{16}
      ),
      true
    ),
    al_list(
      "gm-x64-fill-rejects-int3",
      xa_be_leaf_gm_x64_fill_p(
        al_cat(xa_dwc_bytes(al_list(int64_t{195})), xa_be_leaf_gm_nops(int64_t{14}), xa_dwc_bytes(al_list(int64_t{204}))),
        int64_t{1},
        int64_t{16}
      ),
      nullptr
    ),
    al_list(
      "gm-x64-end-before-fill",
      xa_be_leaf_gm_end(
        al_cat(xa_dwc_bytes(al_list(int64_t{195})), xa_be_leaf_gm_nops(int64_t{15})),
        "x86-64",
        int64_t{0},
        int64_t{16}
      ),
      int64_t{1}
    ),
    al_list(
      "gm-a64-end-before-nops",
      xa_be_leaf_gm_end(
        xa_be_leaf_stc_a64_words(
          al_list(
            int64_t{3596551104LL},
            int64_t{3573751839LL},
            int64_t{3573751839LL},
            int64_t{3573751839LL},
            int64_t{3573751839LL},
            int64_t{3573751839LL},
            int64_t{3573751839LL},
            int64_t{3573751839LL}
          )
        ),
        "aarch64",
        int64_t{0},
        int64_t{32}
      ),
      int64_t{4}
    ),
    al_list(
      "gm-a64-end-no-fill",
      xa_be_leaf_gm_end(
        xa_be_leaf_stc_a64_words(al_list(int64_t{3596551104LL}, int64_t{3596551104LL})),
        "aarch64",
        int64_t{0},
        int64_t{8}
      ),
      int64_t{8}
    ),
    al_list(
      "macho-leaf-header",
      xa_be_leaf_stc_macho_shape(true),
      al_list(int64_t{4}, int64_t{520}, int64_t{4}, "__leaf", int64_t{33554432})
    ),
    al_list(
      "macho-no-leaf-header",
      xa_be_leaf_stc_macho_shape(nullptr),
      al_list(int64_t{4}, int64_t{440}, int64_t{3}, "", int64_t{0})
    ),
    al_list(
      "macho-leaf-g-layout-ok",
      xa_dwo_m_layout_ok_p(xa_obj_macho_emit(xa_be_leaf_stc_bundle(true))),
      true
    ),
    al_list(
      "macho-leaf-shift",
      xa_dwo_m_leaf_d(xa_obj_macho_emit(xa_be_leaf_stc_bundle(true))),
      int64_t{80}
    ),
    al_list("macho-leaf-payload-verbatim", xa_be_leaf_stc_macho_payload(), p),
    al_list("elf-note-padded", (al_len(xa_obj_leaf_elf_note(p)) & int64_t{3}), int64_t{0}),
    al_list("elf-note-desc-roundtrip", xa_be_leaf_note_desc(xa_obj_leaf_elf_note(p)), p),
    al_list(
      "coff-alienlf-flags",
      al_nth(int64_t{4}, al_head(xa_obj_leaf_coff_dsecs(xa_be_leaf_stc_bundle(true), nullptr))),
      int64_t{1110444096}
    )
  );
}

/// Little-endian words as a byte string.
[[nodiscard]] AlVal xa_be_leaf_stc_a64_words(auto ws) {
  return xa_dwc_bytes(xa_be_leaf_stc_words_rev(ws, nullptr));
}

[[nodiscard]] AlVal xa_be_leaf_stc_words_rev(auto ws, auto acc) {
  if (al_is_null(ws)) {
    return acc;
  } else {
    return xa_be_leaf_stc_words_rev(al_tail(ws), xa_be_leaf_md_u(al_head(ws), int64_t{4}, acc));
  }
}

/// A one-function AArch64 Apple bundle, with the Section 6.3 payload of `xa-be-leaf-stc-recs` in field 16 when leaf-p.
[[nodiscard]] AlVal xa_be_leaf_stc_bundle(auto leaf_p) {
  const auto b = xa_obj_mk_bundle(
    "aarch64",
    "darwin",
    "macho64",
    true,
    "",
    int64_t{0},
    int64_t{0},
    xa_be_leaf_stc_a64_words(al_list(int64_t{3596551104LL}, int64_t{3596551104LL})),
    nullptr,
    int64_t{0},
    nullptr,
    nullptr,
    nullptr,
    al_list(xa_obj_mk_sym("f", al_sym("text"), int64_t{0}, int64_t{0}, al_sym("func"))),
    nullptr
  );
  if (al_truthy(leaf_p)) {
    return xa_be_leaf_gm_set(b, xa_be_leaf_gm_encode(xa_be_leaf_stc_recs()), nullptr);
  } else {
    return b;
  }
}

/// `(ncmds sizeofcmds nsects sect4-name sect4-flags)` of the Mach-O object of the bundle.
[[nodiscard]] AlVal xa_be_leaf_stc_macho_shape(auto leaf_p) {
  const auto o = xa_obj_macho_emit(xa_be_leaf_stc_bundle(leaf_p));
  return al_list(
    xa_dwo_rd(o, int64_t{16}, int64_t{4}),
    xa_dwo_rd(o, int64_t{20}, int64_t{4}),
    xa_dwo_rd(o, int64_t{96}, int64_t{4}),
    al_if(al_truthy(leaf_p), [&]() { return xa_be_leaf_gm_cstr(al_sub(o, int64_t{344}, int64_t{360}), int64_t{0}, int64_t{16}); }, [&]() { return ""; }),
    al_if(al_truthy(leaf_p), [&]() { return xa_dwo_rd(o, int64_t{408}, int64_t{4}); }, [&]() { return int64_t{0}; })
  );
}

/// The `__ALIEN,__leaf` bytes of the leaf bundle's Mach-O object (section offset 392, size 384).
[[nodiscard]] AlVal xa_be_leaf_stc_macho_payload() {
  const auto o = xa_obj_macho_emit(xa_be_leaf_stc_bundle(true));
  return al_sub(o, xa_dwo_rd(o, int64_t{392}, int64_t{4}), al_fx_add(xa_dwo_rd(o, int64_t{392}, int64_t{4}), xa_dwo_rd(o, int64_t{384}, int64_t{8})));
}

/// Full validator replay of function fname of the AIR-L module text in file path for C parameters cps and C return
/// cret: `(unified replay-exact unpriv-verified one-return attrs-delta tier-tags)`; every flag nil when the unified
/// pipeline declines.
// effects: (!fs-ro)
[[nodiscard]] AlVal xa_be_leaf_st_replay_file(auto path, auto fname, auto cps, auto cret) {
  const auto f = xa_be_leaf_st_fn(al_read_file(path), fname);
  const auto u = xa_be_leaf_unify(f, cps, cret);
  if (al_is_null(u)) {
    return al_list(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
  } else {
    return al_list(
      true,
      xa_be_leaf_ub_verify_fn(f, al_nth(int64_t{1}, u), cps, cret, al_nth(int64_t{2}, u)),
      xa_be_leaf_ub_verify_air_p(al_nth(int64_t{1}, u), true),
      (xa_list_len(xa_air_fn_rets(al_nth(int64_t{1}, u))) == int64_t{1}),
      xa_be_leaf_ub_attrs_delta_p(al_nth(int64_t{0}, u), al_nth(int64_t{1}, u)),
      xa_be_leaf_ub_tag_list(xa_air_fn_params(f), al_nth(int64_t{3}, u))
    );
  }
}

/// `-O2` AIR-L of the untyped `(def f64-add-raw (a b) (f64+ a b))` (Test #15a, Opus R7-1c): header loads straight on the
/// parameters, the payload read of a between the two checks, and one shared cold `rt_b_f64_add` arm feeding the join.
[[nodiscard]] AlVal xa_be_leaf_fx_f64addraw() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func f64-add-raw ((a val) (b val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div) loop-opt)",
      "    (block entry ((a val) (b val))",
      "      (= (l_0 i64) (l.val.bits a))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (l_2 b1) (l.eq l_1 (i 5)))",
      "      (br l_2 lb_2 lb_0))",
      "    (block lb_2 ()",
      "      (= (l_3 i64) (l.load (type i64) a (i -5)))",
      "      (= (l_4 i64) (l.and l_3 (i 248)))",
      "      (= (l_5 b1) (l.eq l_4 (i 216)))",
      "      (br l_5 lb_3 lb_0))",
      "    (block lb_3 ()",
      "      (= (l_6 f64) (l.load (type f64) a (i 3)))",
      "      (= (l_7 i64) (l.val.bits b))",
      "      (= (l_8 i64) (l.and l_7 (i 7)))",
      "      (= (l_9 b1) (l.eq l_8 (i 5)))",
      "      (br l_9 lb_4 lb_0))",
      "    (block lb_4 ()",
      "      (= (l_10 i64) (l.load (type i64) b (i -5)))",
      "      (= (l_11 i64) (l.and l_10 (i 248)))",
      "      (= (l_12 b1) (l.eq l_11 (i 216)))",
      "      (br l_12 lb_5 lb_0))",
      "    (block lb_5 ()",
      "      (= (l_13 f64) (l.load (type f64) b (i 3)))",
      "      (= (l_14 f64) (l.fadd l_6 l_13))",
      "      (= (l_15 ptr) (l.alloc (i 16) (i 4312)))",
      "      (l.store (type f64) l_15 (i 8) l_14)",
      "      (= (l_16 val) (l.tag l_15 (i 5)))",
      "      (jump lb_1 l_16))",
      "    (block lb_0 ()",
      "      (attrs cold)",
      "      (= (l_17 val) (call.rt (sym rt_b_f64_add) a b))",
      "      (jump lb_1 l_17))",
      "    (block lb_1 ((r0 val))",
      "      (ret r0)))"
    )
  );
}

/// Unified result of the untyped f64 add for C `((a f64) (b f64)) -> f64`.
[[nodiscard]] AlVal xa_be_leaf_stc_addraw() {
  return xa_be_leaf_unify(
    xa_be_leaf_st_fn(xa_be_leaf_fx_f64addraw(), "f64-add-raw"),
    sexp(al_cons("a", "f64"), al_cons("b", "f64")),
    "f64"
  );
}

[[nodiscard]] AlVal xa_be_leaf_stc_replay_cases() {
  const auto u = xa_be_leaf_stc_addraw();
  return al_list(
    al_list("f64-add-raw-untyped-unified", (!al_is_null(u)), true),
    al_list(
      "f64-add-raw-untyped-raw-carriers",
      [&]() -> AlVal {
        if (al_is_null(u)) {
          return nullptr;
        } else {
          return xa_be_leaf_ub_tag_list(
            xa_air_fn_params(xa_be_leaf_st_fn(xa_be_leaf_fx_f64addraw(), "f64-add-raw")),
            al_nth(int64_t{3}, u)
          );
        }
      }(),
      sexp("raw-f64", "raw-f64")
    ),
    al_list(
      "f64-add-raw-untyped-script",
      al_if(al_is_null(u), [&]() { return nullptr; }, [&]() { return xa_be_leaf_st_rules(al_nth(int64_t{2}, u)); }),
      sexp("r0", "r11f", "r6", "r6final")
    ),
    al_list(
      "f64-add-raw-untyped-no-cold-call",
      al_if(al_is_null(u), [&]() { return true; }, [&]() { return xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, u), "call.rt", nullptr); }),
      nullptr
    ),
    al_list(
      "f64-add-raw-untyped-box-gone",
      al_if(al_is_null(u), [&]() { return true; }, [&]() { return xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, u), "l.alloc", nullptr); }),
      nullptr
    ),
    al_list(
      "f64-add-raw-untyped-one-ret",
      al_if(al_is_null(u), [&]() { return int64_t{0}; }, [&]() { return xa_list_len(xa_air_fn_rets(al_nth(int64_t{1}, u))); }),
      int64_t{1}
    )
  );
}

/// A raw-word AArch64 Apple bundle carrying an empty Section 6.3 payload (zero records), so the gate's Mach-O checks run.
[[nodiscard]] AlVal xa_be_leaf_stc_hb(auto words, auto data, auto locals, auto globals) {
  return xa_be_leaf_gm_set(
    xa_obj_mk_bundle(
      "aarch64",
      "darwin",
      "macho64",
      true,
      "",
      int64_t{0},
      int64_t{0},
      xa_be_leaf_stc_a64_words(words),
      xa_dwc_bytes(data),
      int64_t{0},
      nullptr,
      nullptr,
      locals,
      globals,
      nullptr
    ),
    xa_be_leaf_gm_encode(nullptr),
    nullptr
  );
}

/// An IR-built AArch64 Apple bundle (the compiler's own object collector) carrying an empty Section 6.3 payload.
[[nodiscard]] AlVal xa_be_leaf_stc_ir(auto code, auto data, auto globals) {
  return xa_be_leaf_gm_set(
    xa_be_a64_emit_obj_bundle(
      code,
      data,
      int64_t{0},
      globals,
      nullptr,
      xa_tgt_lookup("aarch64-apple-darwin"),
      nullptr
    ),
    xa_be_leaf_gm_encode(nullptr),
    nullptr
  );
}

/// The hand-built bundle of kind: "ws4" (the tests/multi_target/ws4_macho_test.aln subsections shape: roots 0, 16, 20,
/// one BRANCH26 at 4 against _fn_helper, N_ALT_ENTRY on L_intra and d_off8), "backspan" (a backward b.eq from 12 to 0
/// merges the candidate at 8), "globalonly" (a global _g at 16 merged by a fallthrough span and reached by a bl from
/// another atom: the BRANCH26 names _g), "pageoff1" (an 8-byte load at addend 16 and an ldrb at addend 1 against one data
/// label), "xid-a" / "xid-b" (one load of data + 8 through the label at 8, or through the label at 0 with addend 8),
/// "xpart-a" / "xpart-b" (a local T reached by a bl; the second build adds an unreferenced local behind a ret, a new
/// root that moves T to another atom).
[[nodiscard]] AlVal xa_be_leaf_stc_hb_kind(auto kind) {
  const auto nop = int64_t{3573751839LL};
  const auto ret = int64_t{3596551104LL};
  const auto d8 = al_list(
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0}
  );
  if (al_equal(kind, "ws4")) {
    return xa_be_leaf_stc_hb(
      al_list(int64_t{1409286208}, int64_t{2483027971LL}, ret, int64_t{0}, ret, ret),
      al_list(
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      ),
      al_list(
        xa_obj_mk_sym("L_intra", al_sym("text"), int64_t{8}, int64_t{0}, al_sym("func")),
        xa_obj_mk_sym("d_off8", al_sym("data"), int64_t{8}, int64_t{8}, al_sym("obj"))
      ),
      al_list(
        xa_obj_mk_sym("fn_live", al_sym("text"), int64_t{0}, int64_t{16}, al_sym("func")),
        xa_obj_mk_sym("fn_helper", al_sym("text"), int64_t{16}, int64_t{4}, al_sym("func")),
        xa_obj_mk_sym("fn_dead", al_sym("text"), int64_t{20}, int64_t{4}, al_sym("func"))
      )
    );
  } else if (al_equal(kind, "backspan")) {
    return xa_be_leaf_stc_hb(
      al_list(nop, ret, nop, int64_t{1426063264}, ret, ret),
      d8,
      al_list(xa_obj_mk_sym("L_mid", al_sym("text"), int64_t{8}, int64_t{0}, al_sym("func"))),
      al_list(
        xa_obj_mk_sym("fn_a", al_sym("text"), int64_t{0}, int64_t{16}, al_sym("func")),
        xa_obj_mk_sym("fn_b", al_sym("text"), int64_t{20}, int64_t{4}, al_sym("func"))
      )
    );
  } else if (al_equal(kind, "globalonly")) {
    return xa_be_leaf_stc_hb(
      al_list(int64_t{2483027972LL}, ret, nop, nop, nop, ret),
      d8,
      nullptr,
      al_list(
        xa_obj_mk_sym("fn_main", al_sym("text"), int64_t{0}, int64_t{8}, al_sym("func")),
        xa_obj_mk_sym("fn_c", al_sym("text"), int64_t{8}, int64_t{8}, al_sym("func")),
        xa_obj_mk_sym("g", al_sym("text"), int64_t{16}, int64_t{8}, al_sym("func"))
      )
    );
  } else if (al_equal(kind, "pageoff1")) {
    return xa_be_leaf_stc_ir(
      al_list(
        al_list(al_sym("lbl"), "pf_main"),
        al_list(al_sym("adrp-ldr-lbl"), int64_t{8}, "pf_tbl", int64_t{64}, int64_t{16}),
        al_list(al_sym("adrp-ldr-lbl"), int64_t{9}, "pf_tbl", int64_t{8}, int64_t{1}),
        al_list(al_sym("ret"))
      ),
      al_list(
        al_list(al_sym("lbl"), "pf_tbl"),
        al_list(al_sym("u64"), int64_t{1}),
        al_list(al_sym("u64"), int64_t{2}),
        al_list(al_sym("u64"), int64_t{3})
      ),
      al_list("pf_main")
    );
  } else if (al_equal(kind, "xid-a") || al_equal(kind, "xid-b")) {
    return xa_be_leaf_stc_ir(
      al_list(
        al_list(al_sym("lbl"), "xi_f"),
        al_if(al_equal(kind, "xid-a"), [&]() { return al_list(al_sym("adrp-ldr-lbl"), int64_t{8}, "xi_b", int64_t{64}, int64_t{0}); }, [&]() { return al_list(al_sym("adrp-ldr-lbl"), int64_t{8}, "xi_a", int64_t{64}, int64_t{8}); }),
        al_list(al_sym("ret"))
      ),
      al_list(
        al_list(al_sym("lbl"), "xi_a"),
        al_list(al_sym("u64"), int64_t{1}),
        al_list(al_sym("lbl"), "xi_b"),
        al_list(al_sym("u64"), int64_t{2})
      ),
      al_list("xi_f")
    );
  } else if (al_equal(kind, "xpart-a") || al_equal(kind, "xpart-b")) {
    return xa_be_leaf_stc_hb(
      al_list(int64_t{2483027973LL}, ret, nop, ret, nop, nop, ret),
      d8,
      [&]() -> AlVal {
        if (al_equal(kind, "xpart-a")) {
          return al_list(xa_obj_mk_sym("xp_t", al_sym("text"), int64_t{20}, int64_t{0}, al_sym("func")));
        } else {
          return al_list(
            xa_obj_mk_sym("xp_u", al_sym("text"), int64_t{16}, int64_t{0}, al_sym("func")),
            xa_obj_mk_sym("xp_t", al_sym("text"), int64_t{20}, int64_t{0}, al_sym("func"))
          );
        }
      }(),
      al_list(
        xa_obj_mk_sym("xp_main", al_sym("text"), int64_t{0}, int64_t{8}, al_sym("func")),
        xa_obj_mk_sym("xp_r", al_sym("text"), int64_t{8}, int64_t{8}, al_sym("func"))
      )
    );
  } else {
    throw std::runtime_error(al_str(al_cat("xa-be-leaf-stc-hb-kind: unknown kind ", kind)));
  }
}

/// Gate self-test entry: write the bundle of kind as the Mach-O object path, its ELF twin `<path>.twin.o` and its bundle
/// symbol manifest `<path>.manifest` (the three gate inputs of an Apple build). Returns t.
// effects: (!fs)
[[nodiscard]] AlVal xa_be_leaf_st_write_bundle(auto kind, auto path) {
  const auto b = xa_be_leaf_stc_hb_kind(kind);
  (void)(al_write_file(path, xa_obj_macho_emit(b)));
  (void)(al_write_file(al_cat(path, ".twin.o"), xa_obj_elf_emit(b)));
  (void)(al_write_file(al_cat(path, ".manifest"), xa_obj_leaf_manifest(b)));
  return true;
}

/// The synthetic `fn-pre` of op (`"l.sdiv"` or `"l.srem"`): the `xa-word-u64-unbox-op` diamond on each parameter, then
/// `(br (l.ne wb 0) ok z)` with a cold pre-effect `(trap (sym div0))`, the division, and the C `-> u64` box.
[[nodiscard]] AlVal xa_be_leaf_fx_sdivu(auto op) {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func sdiv-u ((a val) (b val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)",
      "    (block entry ((a val) (b val)) (= (l_0 i64) (l.val.bits a)) (= (l_1 i64) (l.and l_0 (i 7))) (= (mgk1 b1) (l.eq l_1 (i 0)))",
      "      (br mgk1 orok_3 orn_1))",
      "    (block orn_1 () (= (mgk3 b1) (l.eq l_1 (i 6))) (br mgk3 orok_3 ortr_4))",
      "    (block ortr_4 () (attrs cold) (trap (sym type)))",
      "    (block orok_3 () (= (l_4 i64) (l.val.bits b)) (= (l_5 i64) (l.and l_4 (i 7))) (= (mgk6 b1) (l.eq l_5 (i 0))) (br mgk6 orok_8 orn_6))",
      "    (block orn_6 () (= (mgk8 b1) (l.eq l_5 (i 6))) (br mgk8 orok_8 ortr_9))",
      "    (block ortr_9 () (attrs cold) (trap (sym type)))",
      "    (block orok_8 () (= (l_11 b1) (l.eq l_1 (i 0))) (br l_11 lb_0 lb_1))",
      "    (block lb_0 () (= (l_12 i64) (l.sar l_0 (i 3))) (jump lb_2 l_12))",
      "    (block lb_1 () (attrs cold) (= (l_13 i64) (call.rt (sym rt_w1d_val_to_low_u64) a)) (jump lb_2 l_13))",
      "    (block lb_2 ((l_8 i64)) (= (l_15 i64) (l.val.bits b)) (= (l_16 i64) (l.and l_15 (i 7))) (= (l_17 b1) (l.eq l_16 (i 0)))",
      "      (br l_17 lb_3 lb_4))",
      "    (block lb_3 () (= (l_18 i64) (l.sar l_15 (i 3))) (jump lb_5 l_18))",
      "    (block lb_4 () (attrs cold) (= (l_19 i64) (call.rt (sym rt_w1d_val_to_low_u64) b)) (jump lb_5 l_19))",
      "    (block lb_5 ((l_14 i64)) (= (nz1 b1) (l.ne l_14 (i 0))) (br nz1 ok_6 z_7))",
      "    (block z_7 () (attrs cold) (trap (sym div0)))",
      al_cat("    (block ok_6 () (= (q_8 i64) (", op, " l_8 l_14)) (= (r16 val) (call.rt (sym rt_w1d_u64_to_val) q_8)) (ret r16)))")
    )
  );
}

/// Test #9 full-replay cases: both ops unify through the whole replay (two R11 transactions, the witnessed division,
/// R5 / R6), keep the division with `(attr nz t)` and one `(trap "leaf_bail")`, and select Tier 2 on x86-64 SysV and
/// AArch64 (Win64 declines its Tier-2 outcome until the live RtlVirtualUnwind gate).
[[nodiscard]] AlVal xa_be_leaf_stc_t9_cases() {
  const auto uu = sexp(al_cons("a", "u64"), al_cons("b", "u64"));
  const auto d = xa_be_leaf_fx_sdivu("l.sdiv");
  const auto r = xa_be_leaf_fx_sdivu("l.srem");
  const auto ud = xa_be_leaf_st_unify(d, uu, "u64");
  const auto ur = xa_be_leaf_st_unify(r, uu, "u64");
  return al_list(
    al_list(
      "t9-sdiv-full-replay",
      xa_be_leaf_st_sum(ud),
      al_list(sexp("raw-u64-mod", "raw-u64-mod"), sexp("i64"), int64_t{1})
    ),
    al_list(
      "t9-srem-full-replay",
      xa_be_leaf_st_sum(ur),
      al_list(sexp("raw-u64-mod", "raw-u64-mod"), sexp("i64"), int64_t{1})
    ),
    al_list(
      "t9-sdiv-script",
      al_if(al_is_null(ud), [&]() { return nullptr; }, [&]() { return xa_be_leaf_st_rules(al_nth(int64_t{2}, ud)); }),
      sexp("r11u", "r11u", "r5", "r8", "r6", "r6final", "r9")
    ),
    al_list(
      "t9-sdiv-witnessed-nz",
      al_and(
        ud,
        [&]() -> AlVal {
          return xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, ud), "l.sdiv", "nz");
        }
      ),
      true
    ),
    al_list(
      "t9-srem-witnessed-nz",
      al_and(
        ur,
        [&]() -> AlVal {
          return xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, ur), "l.srem", "nz");
        }
      ),
      true
    ),
    al_list(
      "t9-sdiv-w2-witness-no-sar",
      al_if(al_is_null(ud), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{4}, ud); }),
      sexp(sexp("q_8", al_sym("w2")))
    ),
    al_list(
      "t9-sdiv-box-collapsed",
      al_and(
        ud,
        [&]() -> AlVal {
          return xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, ud), "call.rt", nullptr);
        }
      ),
      nullptr
    ),
    al_list(
      "t9-sdiv-x64-sysv-tier2",
      xa_be_leaf_st_x64_tier(d, uu, "u64", nullptr),
      int64_t{2}
    ),
    al_list(
      "t9-srem-x64-sysv-tier2",
      xa_be_leaf_st_x64_tier(r, uu, "u64", nullptr),
      int64_t{2}
    ),
    al_list("t9-sdiv-a64-tier2", xa_be_leaf_st_a64_tier(d, uu, "u64"), int64_t{2}),
    al_list("t9-srem-a64-tier2", xa_be_leaf_st_a64_tier(r, uu, "u64"), int64_t{2})
  );
}

/// Live Test #9 object for leaf_cabi_c.aln: the x86-64 SysV (isa "x86-64") or AArch64 (isa "aarch64") fast bodies
/// `xa_lf_fast_sdivu` / `xa_lf_fast_sremu` of the full-replay fixtures, as selected and checked by the real leaf drivers,
/// each followed by a stand-in `xa_lf_slow_*` returning 0xdeadbeef (the bailout target), written as an ELF object at
/// path. Returns t, or nil when either export declines.
// effects: (!fs)
[[nodiscard]] AlVal xa_be_leaf_st_write_t9(auto isa, auto path) {
  const auto cd = xa_be_leaf_stc_t9_fast(isa, "sdivu", "l.sdiv");
  const auto cr = xa_be_leaf_stc_t9_fast(isa, "sremu", "l.srem");
  if (al_is_null(cd) || al_is_null(cr)) {
    return nullptr;
  } else {
    const auto b = [&]() -> AlVal {
      if (al_equal(isa, "x86-64")) {
        return xa_emit_x64_obj_bundle(
          xa_append_fast(cd, cr),
          nullptr,
          int64_t{0},
          al_list("xa_lf_fast_sdivu", "xa_lf_fast_sremu"),
          nullptr,
          nullptr
        );
      } else {
        return xa_be_a64_emit_obj_bundle(
          xa_append_fast(cd, cr),
          nullptr,
          int64_t{0},
          al_list("xa_lf_fast_sdivu", "xa_lf_fast_sremu"),
          nullptr,
          xa_tgt_lookup("aarch64-linux"),
          nullptr
        );
      }
    }();
    (void)(al_write_file(path, xa_obj_elf_emit(b)));
    return true;
  }
}

[[nodiscard]] AlVal xa_be_leaf_stc_t9_fast(auto isa, auto c_sym, auto op) {
  const auto f = xa_be_leaf_st_fn(xa_be_leaf_fx_sdivu(op), "");
  const auto d = xa_ffi_mk_export(c_sym, "sdiv-u", sexp(al_cons("a", "u64"), al_cons("b", "u64")), "u64");
  const auto idx = al_put(AlMap{}, "f", al_list(f));
  const auto cl = al_if(al_equal(isa, "x86-64"), [&]() { return xa_be_x64_leaf_u_try(d, "f", idx, xa_tgt_lookup("x86-64-linux")); }, [&]() { return xa_be_a64_leaf_u_try(d, "f", idx); });
  if (al_is_null(cl) || (!(al_at_c<3>(cl) == int64_t{2}))) {
    return nullptr;
  } else if (al_equal(isa, "x86-64")) {
    return xa_append_fast(
      al_at_c<1>(cl),
      al_list(
        al_list(int64_t{0}, xa_be_leaf_slow_lbl(c_sym)),
        al_list(int64_t{4}, int64_t{0}, int64_t{3735928559LL}),
        al_list(int64_t{21})
      )
    );
  } else {
    return xa_append_fast(
      al_at_c<1>(cl),
      al_list(
        al_list(al_sym("lbl"), xa_be_leaf_slow_lbl(c_sym)),
        al_list(al_sym("movz"), int64_t{0}, int64_t{48879}, int64_t{0}),
        al_list(al_sym("movk"), int64_t{0}, int64_t{57005}, int64_t{1}),
        al_list(al_sym("ret"))
      )
    );
  }
}

/// `u64-inc` from the `-O2` dump of its kernel source; sym replaces the R4 cold arm's runtime routine.
[[nodiscard]] AlVal xa_be_leaf_fx_u64inc(auto sym) {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func u64-inc ((p val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div noreturn) (caps ffi) loop-opt)",
      "    (block entry ((p val))",
      "      (= (l_0 i64) (l.val.bits p))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (mgk1 b1) (l.eq l_1 (i 0)))",
      "      (br mgk1 body_0 orn_1))",
      "    (block orn_1 ()",
      "      (= (mgk3 b1) (l.eq l_1 (i 6)))",
      "      (br mgk3 body_0 ortr_4))",
      "    (block ortr_4 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block body_0 ()",
      "      (= (v6 val) (h.const (i 0)) (facts fix))",
      "      (= (sbm7 i64) (l.tc.load (type i64) (sym sandbox)))",
      "      (= (sbc8 b1) (l.eq sbm7 (i 2)))",
      "      (br sbc8 ffcl_5 sbo_7))",
      "    (block sbo_7 ()",
      "      (= (fpf11 b1) (l.eq l_1 (i 0)))",
      "      (br fpf11 ffp_8 ffcl_5))",
      "    (block ffp_8 ()",
      "      (= (fpp12 b1) (l.gt l_0 (i 0)))",
      "      (br fpp12 ffo_9 ffcl_5))",
      "    (block ffo_9 ()",
      "      (= (ffb18 i64) (l.shr l_0 (i 3)))",
      "      (= (ffp19 ptr) (l.i64.to.ptr ffb18) (cap ffi))",
      "      (= (ffv21 i64) (l.load (type i64) ffp19 (i 0)))",
      "      (= (ffh22 i64) (l.shl ffv21 (i 3)))",
      "      (= (ffk23 i64) (l.sar ffh22 (i 3)))",
      "      (= (ffq24 b1) (l.eq ffk23 ffv21))",
      "      (br ffq24 ffok_12 ffcl_5))",
      "    (block ffok_12 ()",
      "      (= (ffx25 val) (l.fix.word ffh22) (attr tag0 t))",
      "      (jump ffjn_6 ffx25))",
      "    (block ffcl_5 ()",
      "      (attrs cold)",
      "      (= (ffc26 val) (call.rt (sym rt_ffi_read_i64) p v6) (cap ffi))",
      "      (jump ffjn_6 ffc26))",
      "    (block ffjn_6 ((ffr_27 val))",
      "      (= (l_5 i64) (l.val.bits ffr_27))",
      "      (= (l_6 i64) (l.and l_5 (i 7)))",
      "      (= (l_7 b1) (l.eq l_6 (i 0)))",
      "      (br l_7 lb_0 lb_1))",
      "    (block lb_0 ()",
      "      (= (l_8 i64) (l.sar l_5 (i 3)))",
      "      (jump lb_2 l_8))",
      "    (block lb_1 ()",
      "      (attrs cold)",
      al_cat("      (= (l_9 i64) (call.rt (sym ", sym, ") ffr_27))"),
      "      (jump lb_2 l_9))",
      "    (block lb_2 ((l_4 i64))",
      "      (= (l_10 i64) (l.add l_4 (i 1)))",
      "      (= (r29 val) (call.rt (sym rt_w1d_u64_to_val) l_10))",
      "      (ret r29)))"
    )
  );
}

[[nodiscard]] AlVal xa_be_leaf_stc_t15b_cases() {
  const auto cp = sexp(al_cons("p", "c-ptr"));
  const auto src = xa_be_leaf_fx_u64inc("rt_w1d_val_to_low_u64");
  const auto u = xa_be_leaf_st_unify(src, cp, "u64");
  return al_list(
    al_list(
      "t15b-u64inc-full-replay",
      xa_be_leaf_st_sum(u),
      al_list(sexp("tagged-56-ptr"), sexp("i64"), int64_t{1})
    ),
    al_list(
      "t15b-u64inc-r3-consumes-r4",
      al_if(al_is_null(u), [&]() { return nullptr; }, [&]() { return xa_be_leaf_st_rules(al_nth(int64_t{2}, u)); }),
      sexp(
        "r0",
        "r2",
        "r1",
        "r1",
        "r5",
        "r10",
        "r10",
        "r10",
        "r8",
        "r3",
        "r10",
        "r6",
        "r6final"
      )
    ),
    al_list(
      "t15b-u64inc-no-val-reads",
      al_and(
        u,
        [&]() -> AlVal {
          return ((!(al_truthy(xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, u), "call.rt", nullptr)))) &&
            (!(al_truthy(xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, u), "l.val.bits", nullptr)))));
        }
      ),
      nullptr
    ),
    al_list(
      "t15b-u64inc-x64-tier2",
      xa_be_leaf_st_x64_tier(src, cp, "u64", nullptr),
      int64_t{2}
    ),
    al_list("t15b-u64inc-a64-tier2", xa_be_leaf_st_a64_tier(src, cp, "u64"), int64_t{2}),
    al_list(
      "t15b-u64inc-other-cold-routine-declines",
      xa_be_leaf_st_unify(xa_be_leaf_fx_u64inc("rt_w1d_val_to_u64"), cp, "u64"),
      nullptr
    ),
    al_list(
      "t15b-u64inc-u64-box-under-c-i64-return-declines",
      xa_be_leaf_st_sum(xa_be_leaf_st_unify(src, cp, "i64")),
      al_sym("decline")
    )
  );
}

/// Harness-only object CLI of the Test #12 two-export Apple negative control (Sol R9-1, Sol R2-M4): exactly the hosted object
/// CLI (`--call xa-be-leaf-st-obj-cli-short-catch -- <object CLI flags>`, twin and manifest modes included) with the
/// AArch64 `--lib` general trampoline's catch-depth check left as the short `(bcond "cs" "rt_err_catch_depth")`, so the
/// Mach-O object, its ELF twin, its manifest and its metadata are all re-emitted from that branch. No CLI flag sets it.
// effects: (!io !fs !exec !try !jit)
[[nodiscard]] AlVal xa_be_leaf_st_obj_cli_short_catch() {
  return xa_compile_air_obj_cli_opts(al_put(xa_obj_cli_parse(xa_obj_cli_after_dd(al_sys_argv()), xa_obj_cli_hosted_defaults()), "leaf-test-short-catch", true));
}

/// Part C self-test entry: "OK <n>" or raises.
[[nodiscard]] AlVal xa_be_leaf_partc_selftest() {
  return al_cat("OK ", al_str(xa_be_leaf_st_loop(
    "xa-be-leaf-partc-selftest",
    xa_append_fast(
      xa_be_leaf_stc_xmm_cases(),
      xa_append_fast(
        xa_be_leaf_stc_meta_cases(),
        xa_append_fast(
          xa_be_leaf_stc_replay_cases(),
          xa_append_fast(xa_be_leaf_stc_t9_cases(), xa_be_leaf_stc_t15b_cases())
        )
      )
    ),
    int64_t{0}
  )));
}

