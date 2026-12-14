// [Alien pure view (cpp) | 133 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_be_leaf_rw_inst_sites_acc(auto ss, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_sites_in_p(auto ss, auto allowed);
[[nodiscard]] AlVal xa_be_leaf_rw_memq(auto x, auto xs);
[[nodiscard]] AlVal xa_be_leaf_rw_term_blk_ns(auto ref, auto ns, auto tm);
[[nodiscard]] AlVal xa_be_leaf_rw_retype_ps(auto ps, auto pn, auto ty);
[[nodiscard]] AlVal xa_be_leaf_rw_retype_ps_acc(auto ps, auto pn, auto ty, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_pass_step(auto ref, auto ns, auto pset);
[[nodiscard]] AlVal xa_be_leaf_rw_pass_ps(auto ps, auto j, auto rs, auto pset);
[[nodiscard]] AlVal xa_be_leaf_rw_all_args_in_p(auto rs, auto j, auto pset);
[[nodiscard]] AlVal xa_be_leaf_rw_count_ref_args(auto rs, auto nm, auto n);
[[nodiscard]] AlVal xa_be_leaf_rw_edge_args_ok_p(auto ref, auto rs, auto nm, auto pset);
[[nodiscard]] AlVal xa_be_leaf_rw_edge_args_in_p(auto as, auto ps, auto nm, auto pset);
[[nodiscard]] AlVal xa_be_leaf_rw_jump_tgt(auto tm, auto v);
[[nodiscard]] AlVal xa_be_leaf_rw_word_of_p(auto ref, auto w, auto q);
[[nodiscard]] AlVal xa_be_leaf_rw_int_guard_ns(auto ref, auto ns, auto w);
[[nodiscard]] AlVal xa_be_leaf_rw_int_guard_at(auto ref, auto hn, auto w);
[[nodiscard]] AlVal xa_be_leaf_rw_word_eq_p(auto ref, auto a, auto b);
[[nodiscard]] AlVal xa_be_leaf_rw_type_trap_p(auto tm);
[[nodiscard]] AlVal xa_be_leaf_rw_sweep_pass(auto ref, auto ns, auto chg);
[[nodiscard]] AlVal xa_be_leaf_rw_all_dsts_ns(auto ref, auto ns, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_pidx(auto ps, auto pn, auto i);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_q(auto ref, auto pset, auto q, auto ss, auto ws, auto ts);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_w(auto ref, auto w, auto ss, auto ts);
[[nodiscard]] AlVal xa_be_leaf_rw_tag_uses_ok_p(auto ref, auto tn);
[[nodiscard]] AlVal xa_be_leaf_rw_tag_sites_ok_p(auto ss, auto tn);
[[nodiscard]] AlVal xa_be_leaf_rw_collapse_q(auto ref, auto q, auto heads);
[[nodiscard]] AlVal xa_be_leaf_rw_no_val_reads_p(auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_cdrs(auto xs, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_tag_eqs(auto ref, auto ts, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_site_dsts(auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_site_dsts_acc(auto ss, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_guard(auto ref, auto pn, auto ws);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_guard_ws(auto ref, auto pn, auto ws, auto found);
[[nodiscard]] AlVal xa_be_leaf_rw_guard_fold_keep(auto ref, auto g);
[[nodiscard]] AlVal xa_be_leaf_rw_bool_q(auto ref, auto pset, auto q, auto ss, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_truthy_sites_p(auto ss, auto w);
[[nodiscard]] AlVal xa_be_leaf_rw_truthy_sites(auto ref, auto ss, auto q);
[[nodiscard]] AlVal xa_be_leaf_rw_bool_word_sites(auto ref, auto pset, auto ss, auto q, auto w);
[[nodiscard]] AlVal xa_be_leaf_rw_bool_op_rw(auto ref, auto pset, auto o, auto q, auto w);
[[nodiscard]] AlVal xa_be_leaf_rw_bool_q_ext(auto ref, auto pset, auto q, auto ss, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_pending_bool_acc(auto ref, auto ps, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_set_add(auto m, auto xs);
[[nodiscard]] AlVal xa_be_leaf_rw_find_param(auto ps, auto n);
[[nodiscard]] AlVal xa_be_leaf_rw_boxes_ns(auto ref, auto ns, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_boxes_is(auto ref, auto bn, auto is, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_box_tail(auto ref, auto p, auto is, auto st);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_admit_ps(auto ps, auto m);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_admit_boxes(auto bs, auto m);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_promote(auto ref, auto adm);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_promote_ns(auto ref, auto ns, auto adm);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_promote_is(auto is, auto adm);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_promote_ps(auto ps, auto j, auto rs, auto adm);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_trues_is(auto ref, auto adm, auto is, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_true_p(auto ref, auto adm, auto i);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_base_p(auto ref, auto adm, auto o);
[[nodiscard]] AlVal xa_be_leaf_rw_hdr_load_p(auto ref, auto adm, auto h);
[[nodiscard]] AlVal xa_be_leaf_rw_fold_trues_ns(auto ref, auto ns, auto trues);
[[nodiscard]] AlVal xa_be_leaf_rw_true_params(auto ref, auto ns, auto trues);
[[nodiscard]] AlVal xa_be_leaf_rw_true_ps(auto ps, auto j, auto rs, auto trues);
[[nodiscard]] AlVal xa_be_leaf_rw_tagword_ok_p(auto ref, auto trues, auto w);
[[nodiscard]] AlVal xa_be_leaf_rw_hdr_uses_ok_p(auto ref, auto trues, auto h);
[[nodiscard]] AlVal xa_be_leaf_rw_chain_ok_p(auto ref, auto trues, auto ss, auto w, auto mask);
[[nodiscard]] AlVal xa_be_leaf_rw_true_uses_ok_p(auto ref, auto trues, auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_true_edge_uses_ok_p(auto ref, auto trues, auto c);
[[nodiscard]] AlVal xa_be_leaf_rw_true_edge_sites_p(auto ref, auto trues, auto ss, auto c);
[[nodiscard]] AlVal xa_be_leaf_rw_refine_ok_p(auto ref, auto adm, auto trues, auto r);
[[nodiscard]] AlVal xa_be_leaf_rw_refine_sites_p(auto ref, auto adm, auto trues, auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_payloads(auto ref, auto adm, auto ns);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_payloads_is(auto ref, auto adm, auto is);
[[nodiscard]] AlVal xa_be_leaf_rw_prune_true_params(auto ref, auto trues, auto ns);
[[nodiscard]] AlVal xa_be_leaf_rw_prune_tps(auto ref, auto bn, auto trues, auto j);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_del_chains(auto ref, auto adm);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_del_pass(auto ref, auto adm, auto ns, auto chg);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_chain_inst_p(auto ref, auto adm, auto i);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_del_boxes(auto ref, auto bs);
[[nodiscard]] AlVal xa_be_leaf_rw_box_named(auto bs, auto bn);
[[nodiscard]] AlVal xa_be_leaf_rw_box_insts(auto ref, auto bn, auto is);
[[nodiscard]] AlVal xa_be_leaf_rw_del_insts(auto ref, auto bn, auto is);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_retype(auto ref, auto ks);
[[nodiscard]] AlVal xa_be_leaf_rw_adm_sub_p(auto adm, auto adm1, auto ks);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_live(auto ref, auto ks);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_live_acc(auto ref, auto ks, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_boxes_gone_p(auto ref, auto bs);
[[nodiscard]] AlVal xa_be_leaf_rw_tag_all(auto m, auto ps, auto tg);
[[nodiscard]] AlVal xa_be_leaf_rw_pending_f64(auto ref, auto ps);
[[nodiscard]] AlVal xa_be_leaf_rw_pending_f64_acc(auto ref, auto ps, auto acc);

/// True when operand o is `(imm-i v)`.
[[nodiscard]] AlVal xa_be_leaf_rw_imm_p(auto o, auto v) {
  return (al_is_pair(o) &&
    al_eq(al_head(o), al_sym("imm-i")) &&
    al_is_int(al_nth(int64_t{1}, o)) &&
    (al_nth(int64_t{1}, o) == v));
}

/// Instruction defining nm when its opcode is op, else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_dop(auto ref, auto nm, auto op) {
  const auto i = al_if(al_truthy(nm), [&]() { return xa_be_leaf_rw_dinst(ref, nm); }, [&]() { return nullptr; });
  if (al_truthy(i) && al_equal(xa_be_leaf_rw_op(i), op)) {
    return i;
  } else {
    return nullptr;
  }
}

/// `(call.rt (sym s) args...)` symbol name of ins, or "".
[[nodiscard]] AlVal xa_be_leaf_rw_rt_sym(auto ins) {
  const auto a = xa_air_inst_args(ins);
  if (al_equal(xa_be_leaf_rw_op(ins), "call.rt") &&
    al_is_pair(a) &&
    al_is_pair(al_head(a)) &&
    al_eq(al_head(al_head(a)), al_sym("imm-sym"))) {
    return al_str(al_nth(int64_t{1}, al_head(a)));
  } else {
    return "";
  }
}

/// Operand i of ins.
[[nodiscard]] AlVal xa_be_leaf_rw_arg(auto ins, auto i) {
  return al_nth(i, xa_air_inst_args(ins));
}

/// Use sites of nm restricted to instructions.
[[nodiscard]] AlVal xa_be_leaf_rw_inst_sites(auto ss) {
  return xa_be_leaf_rw_inst_sites_acc(ss, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_inst_sites_acc(auto ss, auto acc) {
  if (al_is_null(ss)) {
    return al_reverse(acc);
  } else if (al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst"))) {
    return xa_be_leaf_rw_inst_sites_acc(al_tail(ss), al_cons(al_head(ss), acc));
  } else {
    return xa_be_leaf_rw_inst_sites_acc(al_tail(ss), acc);
  }
}

/// True when the only reads of nm are the instructions/terminators whose identity is in allowed (a list of records).
[[nodiscard]] AlVal xa_be_leaf_rw_uses_within_p(auto ref, auto nm, auto allowed) {
  return xa_be_leaf_rw_sites_in_p(xa_be_leaf_rw_sites(ref, nm), allowed);
}

[[nodiscard]] AlVal xa_be_leaf_rw_sites_in_p(auto ss, auto allowed) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_memq(al_nth(int64_t{2}, al_head(ss)), allowed))) {
    return xa_be_leaf_rw_sites_in_p(al_tail(ss), allowed);
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_memq(auto x, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_eq(x, al_head(xs))) {
    return true;
  } else {
    return xa_be_leaf_rw_memq(x, al_tail(xs));
  }
}

/// Block whose terminator is tm (by identity), or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_term_blk(auto ref, auto tm) {
  return xa_be_leaf_rw_term_blk_ns(ref, al_get(ref, "order"), tm);
}

[[nodiscard]] AlVal xa_be_leaf_rw_term_blk_ns(auto ref, auto ns, auto tm) {
  if (al_is_null(ns)) {
    return nullptr;
  } else if (al_eq(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, al_head(ns))), tm)) {
    return al_head(ns);
  } else {
    return xa_be_leaf_rw_term_blk_ns(ref, al_tail(ns), tm);
  }
}

/// True when block bn has no parameters and exactly one incoming reference, from block pb slot k (calls `refs-to`,
/// which avoids an `order` scan for 0 or 1 distinct predecessor block while still scanning that predecessor's
/// terminator and matching edges, and scans `order` on multi-pred joins).
[[nodiscard]] AlVal xa_be_leaf_rw_single_entry_p(auto ref, auto bn, auto pb, auto k) {
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  const auto rs = xa_be_leaf_rw_refs_to(ref, bn);
  return al_and(
    b,
    [&]() -> AlVal {
      return (al_is_null(xa_be_leaf_rb_params(b)) &&
        al_is_pair(rs) &&
        al_is_null(al_tail(rs)) &&
        al_equal(al_nth(int64_t{0}, al_head(rs)), pb) &&
        (al_nth(int64_t{1}, al_head(rs)) == k));
    }
  );
}

/// Retype parameter pn to type ty in the function parameter list and in its defining block's parameter list.
[[nodiscard]] AlVal xa_be_leaf_rw_retype_param(auto ref, auto pn, auto ty) {
  const auto d = xa_be_leaf_rw_def(ref, pn);
  const auto b = al_if(al_truthy(d), [&]() { return xa_be_leaf_rw_blk(ref, al_head(d)); }, [&]() { return nullptr; });
  const auto r1 = al_if((al_truthy(b) && al_equal(al_head(d), al_head(al_get(ref, "order")))), [&]() { return al_put(ref, "params", xa_be_leaf_rw_retype_ps(al_get(ref, "params"), pn, ty)); }, [&]() { return ref; });
  if (al_is_null(b)) {
    return r1;
  } else {
    return xa_be_leaf_rw_put_blk(
      r1,
      xa_be_leaf_rb_mk(
        al_head(d),
        xa_be_leaf_rw_retype_ps(xa_be_leaf_rb_params(b), pn, ty),
        xa_be_leaf_rb_insts(b),
        xa_be_leaf_rb_term(b),
        xa_be_leaf_rb_attrs(b)
      )
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_retype_ps(auto ps, auto pn, auto ty) {
  return xa_be_leaf_rw_retype_ps_acc(ps, pn, ty, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_retype_ps_acc(auto ps, auto pn, auto ty, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(al_head(ps)), pn)) {
    return xa_rev_prepend(acc, al_cons(al_list(pn, ty, nullptr), al_tail(ps)));
  } else {
    return xa_be_leaf_rw_retype_ps_acc(al_tail(ps), pn, ty, al_cons(al_head(ps), acc));
  }
}

/// Retype the (single) destination nm of its defining instruction to ty, optionally replacing its operands.
[[nodiscard]] AlVal xa_be_leaf_rw_retype_dst(auto ref, auto nm, auto ty, auto args) {
  const auto d = xa_be_leaf_rw_def(ref, nm);
  const auto ins = al_tail(d);
  return xa_be_leaf_rw_repl_inst(
    ref,
    al_head(d),
    ins,
    xa_air_mk_inst(
      al_list(al_list(nm, ty)),
      xa_air_inst_op(ins),
      al_if(al_is_null(args), [&]() { return xa_air_inst_args(ins); }, [&]() { return args; }),
      nullptr,
      xa_air_inst_src(ins),
      xa_air_inst_attrs(ins)
    )
  );
}

/// Pass-through closure: P grows by every non-entry block parameter receiving `(var q)` with q in P on EVERY incoming
/// reference (R10's enumeration). Returns the list.
[[nodiscard]] AlVal xa_be_leaf_rw_pass_closure(auto ref, auto pset) {
  const auto n = xa_be_leaf_rw_pass_step(ref, al_tail(al_get(ref, "order")), pset);
  if (xa_list_len(n) == xa_list_len(pset)) {
    return pset;
  } else {
    return xa_be_leaf_rw_pass_closure(ref, n);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_pass_step(auto ref, auto ns, auto pset) {
  if (al_is_null(ns)) {
    return pset;
  } else {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(ns));
    const auto rs = xa_be_leaf_rw_refs_to(ref, al_head(ns));
    return xa_be_leaf_rw_pass_step(
      ref,
      al_tail(ns),
      xa_be_leaf_rw_pass_ps(xa_be_leaf_rb_params(b), int64_t{0}, rs, pset)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_pass_ps(auto ps, auto j, auto rs, auto pset) {
  if (al_is_null(ps)) {
    return pset;
  } else if (al_is_pair(rs) &&
    (!(al_truthy(al_member(al_head(al_head(ps)), pset)))) &&
    al_truthy(xa_be_leaf_rw_all_args_in_p(rs, j, pset))) {
    return xa_be_leaf_rw_pass_ps(
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      rs,
      al_cons(al_head(al_head(ps)), pset)
    );
  } else {
    return xa_be_leaf_rw_pass_ps(al_tail(ps), al_fx_add(j, int64_t{1}), rs, pset);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_all_args_in_p(auto rs, auto j, auto pset) {
  if (al_is_null(rs)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto a = al_nth(j, al_nth(int64_t{2}, al_head(rs)));
    return al_and(
      xa_be_leaf_rw_vname(a),
      [&]() -> AlVal {
        return al_member(xa_be_leaf_rw_vname(a), pset);
      }
    );
  }())) {
    return xa_be_leaf_rw_all_args_in_p(al_tail(rs), j, pset);
  } else {
    return nullptr;
  }
}

/// True when site s is a terminator that passes nm only as block-reference arguments into parameters in P.
[[nodiscard]] AlVal xa_be_leaf_rw_edge_site_p(auto ref, auto s, auto nm, auto pset) {
  return al_and(
    al_eq(al_nth(int64_t{1}, s), al_sym("term")),
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_rw_edge_args_ok_p(
          ref,
          xa_be_leaf_iv_term_refs(al_nth(int64_t{2}, s)),
          nm,
          pset
        ),
        [&]() -> AlVal {
          return (xa_be_leaf_rw_count_ops(xa_air_term_args(al_nth(int64_t{2}, s)), nm, int64_t{0}) == xa_be_leaf_rw_count_ref_args(
            xa_be_leaf_iv_term_refs(al_nth(int64_t{2}, s)),
            nm,
            int64_t{0}
          ));
        }
      );
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_count_ref_args(auto rs, auto nm, auto n) {
  if (al_is_null(rs)) {
    return n;
  } else {
    return xa_be_leaf_rw_count_ref_args(
      al_tail(rs),
      nm,
      xa_be_leaf_rw_count_ops(al_nth(int64_t{2}, al_head(rs)), nm, n)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_edge_args_ok_p(auto ref, auto rs, auto nm, auto pset) {
  if (al_is_null(rs)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_edge_args_in_p(
    al_nth(int64_t{2}, al_head(rs)),
    xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, al_nth(int64_t{1}, al_head(rs)))),
    nm,
    pset
  ))) {
    return xa_be_leaf_rw_edge_args_ok_p(ref, al_tail(rs), nm, pset);
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_edge_args_in_p(auto as, auto ps, auto nm, auto pset) {
  if (al_is_null(as) || al_is_null(ps)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_var_p(al_head(as), nm)) &&
    (!(al_truthy(al_member(al_head(al_head(ps)), pset))))) {
    return nullptr;
  } else {
    return xa_be_leaf_rw_edge_args_in_p(al_tail(as), al_tail(ps), nm, pset);
  }
}

/// Match the R4 diamond headed by block hn on carrier name q (`(l.eq (l.and W 7) 0)` true -> F, false -> C):
/// `(F C J tt c)` or nil. F is exactly `(= x (l.sar W' 3))` + `(jump J x)`, C a cold block holding exactly
/// `(= y (call.rt rt_w1d_val_to_low_u64 q))` + `(jump J y)`, both parameterless single-entry arms, and J has exactly
/// one parameter and exactly the two predecessors F and C.
[[nodiscard]] AlVal xa_be_leaf_rw_r4_match(auto ref, auto hn, auto q) {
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
  if (al_truthy(w) &&
    al_truthy(xa_be_leaf_rw_word_of_p(ref, w, q)) &&
    al_truthy(fb) &&
    al_truthy(cb) &&
    (!(al_equal(fn, cn))) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, fn, hn, int64_t{1})) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, cn, hn, int64_t{2})) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta)))) {
    const auto fi = xa_be_leaf_rb_insts(fb);
    const auto ci2 = xa_be_leaf_rb_insts(cb);
    const auto ftm = xa_be_leaf_rb_term(fb);
    const auto ctm = xa_be_leaf_rb_term(cb);
    const auto x = [&]() -> AlVal {
      if (al_is_pair(fi) &&
        al_is_null(al_tail(fi)) &&
        al_equal(xa_be_leaf_rw_op(al_head(fi)), "l.sar") &&
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_head(fi), int64_t{1}), int64_t{3})) &&
        al_truthy(xa_be_leaf_rw_word_of_p(
          ref,
          xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_head(fi), int64_t{0})),
          q
        ))) {
        return xa_be_leaf_rw_d0(al_head(fi));
      } else {
        return nullptr;
      }
    }();
    const auto y = [&]() -> AlVal {
      if (al_is_pair(ci2) &&
        al_is_null(al_tail(ci2)) &&
        al_truthy(xa_be_leaf_rw_cold_p(cb)) &&
        al_equal(xa_be_leaf_rw_rt_sym(al_head(ci2)), "rt_w1d_val_to_low_u64") &&
        (xa_list_len(xa_air_inst_args(al_head(ci2))) == int64_t{2}) &&
        al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_head(ci2), int64_t{1}), q))) {
        return xa_be_leaf_rw_d0(al_head(ci2));
      } else {
        return nullptr;
      }
    }();
    const auto jn = xa_be_leaf_rw_jump_tgt(ftm, x);
    const auto jb = al_if(al_truthy(jn), [&]() { return xa_be_leaf_rw_blk(ref, jn); }, [&]() { return nullptr; });
    if (al_truthy(x) &&
      al_truthy(y) &&
      al_truthy(jn) &&
      al_equal(jn, xa_be_leaf_rw_jump_tgt(ctm, y)) &&
      al_truthy(jb) &&
      (xa_list_len(xa_be_leaf_rb_params(jb)) == int64_t{1}) &&
      (xa_list_len(xa_be_leaf_rw_refs_to(ref, jn)) == int64_t{2})) {
      return al_list(fn, cn, jn, tt, c);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Target of `(jump J (var v))` terminator tm passing exactly v, else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_jump_tgt(auto tm, auto v) {
  const auto ta = xa_air_term_args(tm);
  if (al_truthy(v) &&
    al_equal(al_str(xa_air_term_op(tm)), "jump") &&
    al_is_pair(ta) &&
    al_is_pair(al_nth(int64_t{2}, al_head(ta))) &&
    al_is_null(al_tail(al_nth(int64_t{2}, al_head(ta)))) &&
    al_truthy(xa_be_leaf_rw_var_p(al_head(al_nth(int64_t{2}, al_head(ta))), v))) {
    return al_nth(int64_t{1}, al_head(ta));
  } else {
    return nullptr;
  }
}

/// True when i64 name w is `(l.val.bits q)` (the word of carrier q; vb-m congruent through h.refine) or q itself.
[[nodiscard]] AlVal xa_be_leaf_rw_word_of_p(auto ref, auto w, auto q) {
  if (al_is_null(w)) {
    return nullptr;
  } else if (al_equal(w, q)) {
    return true;
  } else {
    const auto i = xa_be_leaf_rw_dop(ref, w, "l.val.bits");
    return al_and(
      i,
      [&]() -> AlVal {
        return xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), q);
      }
    );
  }
}

/// Apply a matched diamond `(F C J tt c)` headed by hn: J's parameter becomes the raw word `word` (operand), the head
/// becomes `(jump J)`, and both arms are deleted (the dead tag test is left to the closure sweep).
[[nodiscard]] AlVal xa_be_leaf_rw_r4_apply(auto ref, auto hn, auto m, auto word) {
  const auto jn = al_nth(int64_t{2}, m);
  const auto jb = xa_be_leaf_rw_blk(ref, jn);
  const auto pn = al_head(al_head(xa_be_leaf_rb_params(jb)));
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
    hn,
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), jn, nullptr)),
      nullptr,
      nullptr
    )
  );
  const auto r3 = xa_be_leaf_rw_rm_blks(r2, al_list(al_nth(int64_t{0}, m), al_nth(int64_t{1}, m)));
  return xa_be_leaf_rw_log(xa_be_leaf_rw_subst(r3, pn, word), al_list(al_sym("r4"), hn, jn));
}

/// Match the exact `int` type guard on word w (`t = (l.and w 7)`, `(br (l.eq t 0) ok n1)`, `n1: (br (l.eq t 6) ok tr)`,
/// tr a cold block holding only `(trap (sym type))` reachable only from n1's false edge, n1 reachable only from the
/// head's false edge): `(head n1 tr t g0 g1)` or nil. The exemption's tag t may also feed R4 diamond heads.
[[nodiscard]] AlVal xa_be_leaf_rw_int_guard(auto ref, auto w) {
  return xa_be_leaf_rw_int_guard_ns(ref, al_get(ref, "order"), w);
}

[[nodiscard]] AlVal xa_be_leaf_rw_int_guard_ns(auto ref, auto ns, auto w) {
  if (al_is_null(ns)) {
    return nullptr;
  } else {
    const auto m = xa_be_leaf_rw_int_guard_at(ref, al_head(ns), w);
    if (al_truthy(m)) {
      return m;
    } else {
      return xa_be_leaf_rw_int_guard_ns(ref, al_tail(ns), w);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_int_guard_at(auto ref, auto hn, auto w) {
  const auto h = xa_be_leaf_rw_blk(ref, hn);
  const auto ta = al_if(al_equal(xa_be_leaf_rw_top(h), "br"), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(h)); }, [&]() { return nullptr; });
  const auto g0 = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
  const auto gi = xa_be_leaf_rw_dop(ref, g0, "l.eq");
  const auto tn = [&]() -> AlVal {
    if (al_truthy(gi) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(gi, int64_t{1}), int64_t{0}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(gi, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  const auto ti = xa_be_leaf_rw_dop(ref, tn, "l.and");
  const auto ok = [&]() -> AlVal {
    if (al_truthy(ti) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, int64_t{1}), int64_t{7})) &&
      al_truthy(xa_be_leaf_rw_word_eq_p(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, int64_t{0})), w))) {
      return al_nth(int64_t{1}, al_nth(int64_t{1}, ta));
    } else {
      return nullptr;
    }
  }();
  const auto n1 = al_if(al_truthy(ok), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{2}, ta)); }, [&]() { return nullptr; });
  const auto nb = al_if(al_truthy(n1), [&]() { return xa_be_leaf_rw_blk(ref, n1); }, [&]() { return nullptr; });
  const auto nta = al_if((al_truthy(nb) && al_equal(xa_be_leaf_rw_top(nb), "br")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(nb)); }, [&]() { return nullptr; });
  const auto g1 = al_if(al_truthy(nta), [&]() { return xa_be_leaf_rw_vname(al_head(nta)); }, [&]() { return nullptr; });
  const auto g1i = xa_be_leaf_rw_dop(ref, g1, "l.eq");
  const auto tr = al_if(al_truthy(nta), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{2}, nta)); }, [&]() { return nullptr; });
  const auto trb = al_if(al_truthy(tr), [&]() { return xa_be_leaf_rw_blk(ref, tr); }, [&]() { return nullptr; });
  if (al_truthy(g1i) &&
    al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(g1i, int64_t{0}), tn)) &&
    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(g1i, int64_t{1}), int64_t{6})) &&
    al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, nta)), ok) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, nta))) &&
    al_equal(xa_be_leaf_rb_insts(nb), al_list(xa_be_leaf_rw_dinst(ref, g1))) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, n1, hn, int64_t{2})) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, tr, n1, int64_t{2})) &&
    al_truthy(trb) &&
    al_truthy(xa_be_leaf_rw_cold_p(trb)) &&
    al_is_null(xa_be_leaf_rb_insts(trb)) &&
    al_truthy(xa_be_leaf_rw_type_trap_p(xa_be_leaf_rb_term(trb))) &&
    (xa_be_leaf_rw_nuses(ref, g0) == int64_t{1}) &&
    (xa_be_leaf_rw_nuses(ref, g1) == int64_t{1})) {
    return al_list(hn, n1, tr, tn, g0, g1);
  } else {
    return nullptr;
  }
}

/// True when word names a and b are congruent (`l.val.bits` of the same val, or equal).
[[nodiscard]] AlVal xa_be_leaf_rw_word_eq_p(auto ref, auto a, auto b) {
  if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else if (al_equal(a, b)) {
    return true;
  } else {
    const auto ia = xa_be_leaf_rw_dop(ref, a, "l.val.bits");
    const auto ib = xa_be_leaf_rw_dop(ref, b, "l.val.bits");
    return al_and(
      ia,
      [&]() -> AlVal {
        return al_and(
          ib,
          [&]() -> AlVal {
            return al_equal(xa_be_leaf_rw_arg(ia, int64_t{0}), xa_be_leaf_rw_arg(ib, int64_t{0}));
          }
        );
      }
    );
  }
}

/// True when tm is exactly `(trap (sym type))`.
[[nodiscard]] AlVal xa_be_leaf_rw_type_trap_p(auto tm) {
  return (al_equal(al_str(xa_air_term_op(tm)), "trap") &&
    al_is_pair(xa_air_term_args(tm)) &&
    al_is_null(al_tail(xa_air_term_args(tm))) &&
    al_equal(xa_air_v_trap_kind_norm(al_head(xa_air_term_args(tm))), "type"));
}

/// Delete, to a fixpoint, every pure instruction among names ns that became dead.
[[nodiscard]] AlVal xa_be_leaf_rw_sweep(auto ref, auto ns) {
  const auto r = xa_be_leaf_rw_sweep_pass(ref, ns, nullptr);
  if (al_truthy(al_tail(r))) {
    return xa_be_leaf_rw_sweep(al_head(r), ns);
  } else {
    return al_head(r);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_sweep_pass(auto ref, auto ns, auto chg) {
  if (al_is_null(ns)) {
    return al_cons(ref, chg);
  } else {
    const auto i = xa_be_leaf_rw_dinst(ref, al_head(ns));
    if (al_truthy(i) &&
      al_truthy(xa_be_leaf_rw_pure_p(i)) &&
      al_truthy(xa_be_leaf_rw_all_dead_p(ref, xa_be_x64_leaf_names(xa_air_inst_dsts(i), nullptr)))) {
      return xa_be_leaf_rw_sweep_pass(
        xa_be_leaf_rw_del_def(ref, al_head(ns), al_sym("r10")),
        al_tail(ns),
        true
      );
    } else {
      return xa_be_leaf_rw_sweep_pass(ref, al_tail(ns), chg);
    }
  }
}

/// Every SSA name defined by an instruction in ref.
[[nodiscard]] AlVal xa_be_leaf_rw_all_dsts(auto ref) {
  return xa_be_leaf_rw_all_dsts_ns(ref, al_get(ref, "order"), nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_all_dsts_ns(auto ref, auto ns, auto acc) {
  if (al_is_null(ns)) {
    return acc;
  } else {
    return xa_be_leaf_rw_all_dsts_ns(
      ref,
      al_tail(ns),
      xa_be_leaf_rw_blk_dsts(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns))), acc)
    );
  }
}

/// True when every incoming reference to the entry block (a self-tail backedge) passes `(var pn)` at position j.
[[nodiscard]] AlVal xa_be_leaf_rw_entry_pass_p(auto ref, auto pn) {
  const auto en = al_head(al_get(ref, "order"));
  const auto j = xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, en)), pn, int64_t{0});
  return al_and(
    j,
    [&]() -> AlVal {
      return xa_be_leaf_rw_all_args_in_p(xa_be_leaf_rw_refs_to(ref, en), j, al_list(pn));
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_pidx(auto ps, auto pn, auto i) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(ps)), pn)) {
    return i;
  } else {
    return xa_be_leaf_rw_pidx(al_tail(ps), pn, al_fx_add(i, int64_t{1}));
  }
}

/// Classify the use closure of a `raw-u64-mod` carrier set P (Section 3.4 admission rule): each q in P is read only by
/// `l.val.bits` words, the cold `rt_w1d_val_to_low_u64` arm of an R4 diamond, and edge arguments into P; each word
/// only by its tag `l.and w 7` or an R4 fast-arm `l.sar w 3`; each tag only by `l.eq t 0` / `l.eq t 6`. Returns
/// `(words tags)` or 'fail.
[[nodiscard]] AlVal xa_be_leaf_rw_u64_closure(auto ref, auto pset, auto qs, auto ws, auto ts) {
  if (al_is_null(qs)) {
    return al_list(ws, ts);
  } else {
    const auto r = xa_be_leaf_rw_u64_q(
      ref,
      pset,
      al_head(qs),
      xa_be_leaf_rw_sites(ref, al_head(qs)),
      ws,
      ts
    );
    if (al_eq(r, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_u64_closure(
        ref,
        pset,
        al_tail(qs),
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r)
      );
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_u64_q(auto ref, auto pset, auto q, auto ss, auto ws, auto ts) {
  if (al_is_null(ss)) {
    return al_list(ws, ts);
  } else {
    const auto s = al_head(ss);
    const auto ins = al_nth(int64_t{2}, s);
    const auto op = al_if(al_eq(al_nth(int64_t{1}, s), al_sym("inst")), [&]() { return xa_be_leaf_rw_op(ins); }, [&]() { return ""; });
    if (al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, q, pset))) {
      return xa_be_leaf_rw_u64_q(ref, pset, q, al_tail(ss), ws, ts);
    } else if (al_equal(op, "call.rt") && al_equal(xa_be_leaf_rw_rt_sym(ins), "rt_w1d_val_to_low_u64")) {
      return xa_be_leaf_rw_u64_q(ref, pset, q, al_tail(ss), ws, ts);
    } else if (al_equal(op, "l.val.bits")) {
      const auto tr = xa_be_leaf_rw_u64_w(
        ref,
        xa_be_leaf_rw_d0(ins),
        xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(ins)),
        ts
      );
      if (al_eq(tr, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_rw_u64_q(
          ref,
          pset,
          q,
          al_tail(ss),
          al_cons(al_cons(q, xa_be_leaf_rw_d0(ins)), ws),
          tr
        );
      }
    } else {
      return al_sym("fail");
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_u64_w(auto ref, auto w, auto ss, auto ts) {
  if (al_is_null(ss)) {
    return ts;
  } else {
    const auto ins = al_nth(int64_t{2}, al_head(ss));
    const auto op = al_if(al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")), [&]() { return xa_be_leaf_rw_op(ins); }, [&]() { return ""; });
    if (al_equal(op, "l.and") &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, int64_t{0}), w)) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ins, int64_t{1}), int64_t{7})) &&
      al_truthy(xa_be_leaf_rw_tag_uses_ok_p(ref, xa_be_leaf_rw_d0(ins)))) {
      return xa_be_leaf_rw_u64_w(ref, w, al_tail(ss), al_cons(xa_be_leaf_rw_d0(ins), ts));
    } else if (al_equal(op, "l.sar") &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, int64_t{0}), w)) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ins, int64_t{1}), int64_t{3}))) {
      return xa_be_leaf_rw_u64_w(ref, w, al_tail(ss), ts);
    } else {
      return al_sym("fail");
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_tag_uses_ok_p(auto ref, auto tn) {
  return xa_be_leaf_rw_tag_sites_ok_p(xa_be_leaf_rw_sites(ref, tn), tn);
}

[[nodiscard]] AlVal xa_be_leaf_rw_tag_sites_ok_p(auto ss, auto tn) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto i = al_nth(int64_t{2}, al_head(ss));
    return al_and(
      al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")),
      [&]() -> AlVal {
        return al_and(
          al_equal(xa_be_leaf_rw_op(i), "l.eq"),
          [&]() -> AlVal {
            return al_and(
              xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), tn),
              [&]() -> AlVal {
                return al_or(
                  xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{0}),
                  [&]() -> AlVal {
                    return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{6});
                  }
                );
              }
            );
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_rw_tag_sites_ok_p(al_tail(ss), tn);
  } else {
    return nullptr;
  }
}

/// Heads of R4 diamonds on carrier q: blocks whose `br` condition is `(l.eq t 0)` over a tag of a word of q, except the
/// entry-guard head g0name.
[[nodiscard]] AlVal xa_be_leaf_rw_diamond_heads(auto ref, auto q, auto ns, auto g0name, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(ns));
    const auto ta = al_if(al_equal(xa_be_leaf_rw_top(b), "br"), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(b)); }, [&]() { return nullptr; });
    const auto c = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
    const auto ci = xa_be_leaf_rw_dop(ref, c, "l.eq");
    const auto ti = [&]() -> AlVal {
      if (al_truthy(ci) &&
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, int64_t{1}), int64_t{0}))) {
        return xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, int64_t{0})), "l.and");
      } else {
        return nullptr;
      }
    }();
    const auto hit = al_and(
      ti,
      [&]() -> AlVal {
        return al_and(
          (!(al_equal(c, g0name))),
          [&]() -> AlVal {
            return xa_be_leaf_rw_word_of_p(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, int64_t{0})), q);
          }
        );
      }
    );
    return xa_be_leaf_rw_diamond_heads(
      ref,
      q,
      al_tail(ns),
      g0name,
      al_if(al_truthy(hit), [&]() { return al_cons(al_head(ns), acc); }, [&]() { return acc; })
    );
  }
}

/// Collapse every R4 diamond on each carrier of qs (each re-matched on the current ref); 'fail when a head does not
/// match exactly.
[[nodiscard]] AlVal xa_be_leaf_rw_collapse_all(auto ref, auto qs, auto g0name) {
  if (al_is_null(qs)) {
    return ref;
  } else {
    const auto r = xa_be_leaf_rw_collapse_q(
      ref,
      al_head(qs),
      xa_be_leaf_rw_diamond_heads(ref, al_head(qs), al_get(ref, "order"), g0name, nullptr)
    );
    if (al_eq(r, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_collapse_all(r, al_tail(qs), g0name);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_collapse_q(auto ref, auto q, auto heads) {
  if (al_is_null(heads)) {
    return ref;
  } else {
    const auto m = xa_be_leaf_rw_r4_match(ref, al_head(heads), q);
    if (al_is_null(m)) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_collapse_q(
        xa_be_leaf_rw_r4_apply(ref, al_head(heads), m, al_list(al_sym("var"), q)),
        q,
        al_tail(heads)
      );
    }
  }
}

/// True when no carrier of qs keeps an `l.val.bits`, `h.refine`, or `call.rt` read (empty old-val closure).
[[nodiscard]] AlVal xa_be_leaf_rw_closure_empty_p(auto ref, auto qs) {
  if (al_is_null(qs)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_no_val_reads_p(xa_be_leaf_rw_sites(ref, al_head(qs))))) {
    return xa_be_leaf_rw_closure_empty_p(ref, al_tail(qs));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_no_val_reads_p(auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")) &&
    al_truthy(xa_be_x64_leaf_in_p(
      xa_be_leaf_rw_op(al_nth(int64_t{2}, al_head(ss))),
      sexp("l.val.bits", "h.refine", "call.rt", "l.store", "l.storex", "l.load", "l.loadx")
    ))) {
    return nullptr;
  } else {
    return xa_be_leaf_rw_no_val_reads_p(al_tail(ss));
  }
}

/// Retype every name of qs (block or function parameters) to ty.
[[nodiscard]] AlVal xa_be_leaf_rw_retype_all(auto ref, auto qs, auto ty) {
  if (al_is_null(qs)) {
    return ref;
  } else {
    return xa_be_leaf_rw_retype_all(
      xa_be_leaf_rw_retype_param(ref, al_head(qs), ty),
      al_tail(qs),
      ty
    );
  }
}

/// (R11) `raw-u64-mod` carrier transaction for C `u64` / `i64` / `int` parameter pn: retype the parameter and every
/// pass-through parameter carrying it to `i64`, fold its exempt `int` entry guard to `jump ok`, collapse every R4
/// diamond, and require the old-val use closure to be empty afterwards; 'fail otherwise (the parameter then keeps its
/// tagged fallback tag).
[[nodiscard]] AlVal xa_be_leaf_rw_r11_u64(auto ref, auto pn) {
  const auto tg = al_get(al_get(ref, "tags"), pn);
  const auto pset = [&]() -> AlVal {
    if ((al_equal(tg, "tagged-60-unsigned") || al_equal(tg, "tagged-61-signed")) &&
      al_truthy(xa_be_leaf_rw_entry_pass_p(ref, pn))) {
      return xa_be_leaf_rw_pass_closure(ref, al_list(pn));
    } else {
      return nullptr;
    }
  }();
  const auto cl = al_if(al_truthy(pset), [&]() { return xa_be_leaf_rw_u64_closure(ref, pset, pset, nullptr, nullptr); }, [&]() { return al_sym("fail"); });
  const auto g = al_if(al_eq(cl, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_leaf_rw_u64_guard(ref, pn, al_nth(int64_t{0}, cl)); });
  if (al_eq(cl, al_sym("fail")) || al_eq(g, al_sym("fail"))) {
    return al_sym("fail");
  } else {
    const auto r1 = al_if(al_is_null(g), [&]() { return ref; }, [&]() { return xa_be_leaf_rw_guard_fold_keep(ref, g); });
    const auto r2 = xa_be_leaf_rw_collapse_all(
      r1,
      pset,
      al_if(al_truthy(g), [&]() { return al_nth(int64_t{4}, g); }, [&]() { return nullptr; })
    );
    const auto r3 = [&]() -> AlVal {
      if (al_eq(r2, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_rw_sweep(
          r2,
          xa_append_fast(
            xa_be_leaf_rw_tag_eqs(ref, al_nth(int64_t{1}, cl), nullptr),
            xa_append_fast(
              al_nth(int64_t{1}, cl),
              xa_be_leaf_rw_cdrs(al_nth(int64_t{0}, cl), nullptr)
            )
          )
        );
      }
    }();
    const auto r4 = al_if(al_eq(r3, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return xa_be_leaf_rw_retype_all(r3, pset, "i64"); });
    if (al_eq(r4, al_sym("fail")) || (!(al_truthy(xa_be_leaf_rw_closure_empty_p(r4, pset))))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_dirty(
        xa_be_leaf_rw_log(
          al_put(r4, "tags", al_put(al_get(r4, "tags"), pn, "raw-u64-mod")),
          al_list(al_sym("r11"), pn, "raw-u64-mod")
        )
      );
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_cdrs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_be_leaf_rw_cdrs(al_tail(xs), al_cons(al_tail(al_head(xs)), acc));
  }
}

/// Destinations of the `(l.eq t k)` tests of tags ts (the transaction's own head/guard compares).
[[nodiscard]] AlVal xa_be_leaf_rw_tag_eqs(auto ref, auto ts, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    return xa_be_leaf_rw_tag_eqs(
      ref,
      al_tail(ts),
      xa_append_fast(xa_be_leaf_rw_site_dsts(xa_be_leaf_rw_sites(ref, al_head(ts))), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_site_dsts(auto ss) {
  return xa_be_leaf_rw_site_dsts_acc(ss, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_site_dsts_acc(auto ss, auto acc) {
  if (al_is_null(ss)) {
    return al_reverse(acc);
  } else if (al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst"))) {
    return xa_be_leaf_rw_site_dsts_acc(
      al_tail(ss),
      al_cons(xa_be_leaf_rw_d0(al_nth(int64_t{2}, al_head(ss))), acc)
    );
  } else {
    return xa_be_leaf_rw_site_dsts_acc(al_tail(ss), acc);
  }
}

/// The exempt `int` entry guard of parameter pn among its words (at most one; nil when absent; 'fail when a word's
/// tag test is a guard of any other shape, e.g. a narrow `(a i64)` tag-0-only guard).
[[nodiscard]] AlVal xa_be_leaf_rw_u64_guard(auto ref, auto pn, auto ws) {
  return xa_be_leaf_rw_u64_guard_ws(ref, pn, ws, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_u64_guard_ws(auto ref, auto pn, auto ws, auto found) {
  if (al_is_null(ws)) {
    return found;
  } else {
    const auto g = al_if(al_equal(al_head(al_head(ws)), pn), [&]() { return xa_be_leaf_rw_int_guard(ref, al_tail(al_head(ws))); }, [&]() { return nullptr; });
    if (al_truthy(g) &&
      al_truthy(found) &&
      (!(al_equal(al_nth(int64_t{0}, g), al_nth(int64_t{0}, found))))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_u64_guard_ws(
        ref,
        pn,
        al_tail(ws),
        al_if(al_truthy(g), [&]() { return g; }, [&]() { return found; })
      );
    }
  }
}

/// Fold an exempt guard (idempotent if already folded) but keep its tag value when an R4 diamond head still reads it.
[[nodiscard]] AlVal xa_be_leaf_rw_guard_fold_keep(auto ref, auto g) {
  const auto h = xa_be_leaf_rw_blk(ref, al_nth(int64_t{0}, g));
  if (al_is_null(h) || (!(al_equal(xa_be_leaf_rw_top(h), "br")))) {
    return ref;
  } else {
    const auto ok = al_nth(int64_t{1}, xa_air_term_args(xa_be_leaf_rb_term(h)));
    const auto r1 = xa_be_leaf_rw_set_term(
      ref,
      al_nth(int64_t{0}, g),
      xa_air_mk_term("jump", al_list(ok), nullptr, nullptr)
    );
    return xa_be_leaf_rw_log(
      xa_be_leaf_rw_sweep(
        xa_be_leaf_rw_prune(r1),
        al_list(al_nth(int64_t{4}, g), al_nth(int64_t{3}, g))
      ),
      al_list(al_sym("guard"), al_nth(int64_t{0}, g))
    );
  }
}

/// Classify the `raw-bool` closure of carrier set P: each q read only by truthiness words (`l.val.bits` whose only
/// reads are `(l.eq w 7)` / `(l.ne w 7)`), edge arguments into P, and `ret`. Returns the word names or 'fail.
[[nodiscard]] AlVal xa_be_leaf_rw_bool_closure(auto ref, auto pset, auto qs, auto acc) {
  if (al_is_null(qs)) {
    return acc;
  } else {
    const auto r = xa_be_leaf_rw_bool_q(ref, pset, al_head(qs), xa_be_leaf_rw_sites(ref, al_head(qs)), acc);
    if (al_eq(r, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_bool_closure(ref, pset, al_tail(qs), r);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_bool_q(auto ref, auto pset, auto q, auto ss, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else {
    const auto s = al_head(ss);
    const auto ins = al_nth(int64_t{2}, s);
    if (al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, q, pset))) {
      return xa_be_leaf_rw_bool_q(ref, pset, q, al_tail(ss), acc);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("term")) &&
      al_equal(al_str(xa_air_term_op(ins)), "ret")) {
      return xa_be_leaf_rw_bool_q(ref, pset, q, al_tail(ss), acc);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("inst")) &&
      al_equal(xa_be_leaf_rw_op(ins), "l.val.bits") &&
      al_truthy(xa_be_leaf_rw_truthy_sites_p(
        xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(ins)),
        xa_be_leaf_rw_d0(ins)
      ))) {
      return xa_be_leaf_rw_bool_q(
        ref,
        pset,
        q,
        al_tail(ss),
        al_cons(al_cons(q, xa_be_leaf_rw_d0(ins)), acc)
      );
    } else {
      return al_sym("fail");
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_truthy_sites_p(auto ss, auto w) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto i = al_nth(int64_t{2}, al_head(ss));
    return al_and(
      al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")),
      [&]() -> AlVal {
        return al_and(
          (al_equal(xa_be_leaf_rw_op(i), "l.eq") || al_equal(xa_be_leaf_rw_op(i), "l.ne")),
          [&]() -> AlVal {
            return al_and(
              xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), w),
              [&]() -> AlVal {
                return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{7});
              }
            );
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_rw_truthy_sites_p(al_tail(ss), w);
  } else {
    return nullptr;
  }
}

/// Rewrite every truthiness test `(l.eq|l.ne (l.val.bits v) 7)` of the words ws to `(l.eq|l.ne vb 0)` and delete the
/// words (R7 consumers).
[[nodiscard]] AlVal xa_be_leaf_rw_truthy_rewrite(auto ref, auto ws) {
  if (al_is_null(ws)) {
    return ref;
  } else {
    const auto q = al_head(al_head(ws));
    const auto w = al_tail(al_head(ws));
    const auto r1 = xa_be_leaf_rw_truthy_sites(ref, xa_be_leaf_rw_sites(ref, w), q);
    return xa_be_leaf_rw_truthy_rewrite(xa_be_leaf_rw_del_def(r1, w, al_sym("r7")), al_tail(ws));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_truthy_sites(auto ref, auto ss, auto q) {
  if (al_is_null(ss)) {
    return ref;
  } else {
    const auto i = al_nth(int64_t{2}, al_head(ss));
    const auto ni = xa_air_mk_inst(
      xa_air_inst_dsts(i),
      xa_air_inst_op(i),
      al_list(al_list(al_sym("var"), q), al_list(al_sym("imm-i"), int64_t{0})),
      xa_air_inst_facts(i),
      xa_air_inst_src(i),
      xa_air_inst_attrs(i)
    );
    return xa_be_leaf_rw_truthy_sites(
      xa_be_leaf_rw_repl_inst(ref, al_nth(int64_t{0}, al_head(ss)), i, ni),
      al_tail(ss),
      q
    );
  }
}

/// (R11) `raw-bool` carrier transaction for C `bool` parameter pn: the closure is exactly the R7 consumers
/// (truthiness tests, pass-through parameters, `ret`), rewritten in the same transaction; the carrier becomes `i64`
/// (sort `val-bool`).
[[nodiscard]] AlVal xa_be_leaf_rw_r11_bool(auto ref, auto pn) {
  const auto tg = al_get(al_get(ref, "tags"), pn);
  const auto pset = al_if((al_equal(tg, "val-bool-pending") && al_truthy(xa_be_leaf_rw_entry_pass_p(ref, pn))), [&]() { return xa_be_leaf_rw_pass_closure(ref, al_list(pn)); }, [&]() { return nullptr; });
  const auto ws = al_if(al_truthy(pset), [&]() { return xa_be_leaf_rw_bool_closure(ref, pset, pset, nullptr); }, [&]() { return al_sym("fail"); });
  if (al_eq(ws, al_sym("fail"))) {
    return al_sym("fail");
  } else {
    const auto r1 = xa_be_leaf_rw_retype_all(xa_be_leaf_rw_truthy_rewrite(ref, ws), pset, "i64");
    if (!(al_truthy(xa_be_leaf_rw_closure_empty_p(r1, pset)))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_dirty(
        xa_be_leaf_rw_log(
          al_put(al_put(r1, "tags", al_put(al_get(r1, "tags"), pn, "raw-bool")), "vb", xa_be_leaf_rw_set_add(al_get(r1, "vb"), pset)),
          al_list(al_sym("r11"), pn, "raw-bool")
        )
      );
    }
  }
}

/// Canonical operand for a `val-bool` word w = `(l.val.bits v)` when v is in pset or a `t`/`nil` constant, else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_bool_word_canon(auto ref, auto pset, auto o) {
  const auto wn = xa_be_leaf_rw_vname(o);
  const auto wi = al_if(al_truthy(wn), [&]() { return xa_be_leaf_rw_dop(ref, wn, "l.val.bits"); }, [&]() { return nullptr; });
  const auto vn = al_if(al_truthy(wi), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(wi, int64_t{0})); }, [&]() { return nullptr; });
  if (al_is_null(vn)) {
    return nullptr;
  } else if (al_truthy(al_member(vn, pset))) {
    return al_list(al_sym("var"), vn);
  } else {
    return xa_be_leaf_rw_bool_const(ref, vn);
  }
}

/// True when every read of `l.val.bits` word w is a truthiness test `(l.eq|l.ne w 7)` (either order) OR a boolean
/// equality `(l.eq|l.ne w w2)` where w2 is also `(l.val.bits v2)` of a `val-bool` in pset or `h.const t`/`nil`.
[[nodiscard]] AlVal xa_be_leaf_rw_bool_word_ok_p(auto ref, auto pset, auto ss, auto w) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto i = al_nth(int64_t{2}, al_head(ss));
    const auto op = al_if(al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
    const auto a0 = al_if(al_is_pair(xa_air_inst_args(i)), [&]() { return xa_be_leaf_rw_arg(i, int64_t{0}); }, [&]() { return nullptr; });
    const auto a1 = al_if((al_is_pair(xa_air_inst_args(i)) && al_is_pair(al_tail(xa_air_inst_args(i)))), [&]() { return xa_be_leaf_rw_arg(i, int64_t{1}); }, [&]() { return nullptr; });
    return al_and(
      (al_equal(op, "l.eq") || al_equal(op, "l.ne")),
      [&]() -> AlVal {
        return al_or(
          al_and(
            xa_be_leaf_rw_var_p(a0, w),
            [&]() -> AlVal {
              return al_or(
                xa_be_leaf_rw_imm_p(a1, int64_t{7}),
                [&]() -> AlVal {
                  return (!(al_is_null(xa_be_leaf_rw_bool_word_canon(ref, pset, a1))));
                }
              );
            }
          ),
          [&]() -> AlVal {
            return al_and(
              xa_be_leaf_rw_var_p(a1, w),
              [&]() -> AlVal {
                return al_or(
                  xa_be_leaf_rw_imm_p(a0, int64_t{7}),
                  [&]() -> AlVal {
                    return (!(al_is_null(xa_be_leaf_rw_bool_word_canon(ref, pset, a0))));
                  }
                );
              }
            );
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_rw_bool_word_ok_p(ref, pset, al_tail(ss), w);
  } else {
    return nullptr;
  }
}

/// Rewrite every truthiness or bool-eq read of words ws (`(q . w)`) to canonical `{0, 1}` comparisons and delete the
/// words (R7 consumers).
[[nodiscard]] AlVal xa_be_leaf_rw_bool_words_rw(auto ref, auto pset, auto ws) {
  if (al_is_null(ws)) {
    return ref;
  } else {
    const auto q = al_head(al_head(ws));
    const auto w = al_tail(al_head(ws));
    const auto r1 = xa_be_leaf_rw_bool_word_sites(ref, pset, xa_be_leaf_rw_sites(ref, w), q, w);
    return xa_be_leaf_rw_bool_words_rw(
      xa_be_leaf_rw_del_def(r1, w, al_sym("r7")),
      pset,
      al_tail(ws)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_bool_word_sites(auto ref, auto pset, auto ss, auto q, auto w) {
  if (al_is_null(ss)) {
    return ref;
  } else {
    const auto i = al_nth(int64_t{2}, al_head(ss));
    const auto a0 = xa_be_leaf_rw_arg(i, int64_t{0});
    const auto a1 = xa_be_leaf_rw_arg(i, int64_t{1});
    const auto na0 = xa_be_leaf_rw_bool_op_rw(ref, pset, a0, q, w);
    const auto na1 = xa_be_leaf_rw_bool_op_rw(ref, pset, a1, q, w);
    const auto ni = xa_air_mk_inst(
      xa_air_inst_dsts(i),
      xa_air_inst_op(i),
      al_list(na0, na1),
      xa_air_inst_facts(i),
      xa_air_inst_src(i),
      xa_air_inst_attrs(i)
    );
    return xa_be_leaf_rw_bool_word_sites(
      xa_be_leaf_rw_repl_inst(ref, al_nth(int64_t{0}, al_head(ss)), i, ni),
      pset,
      al_tail(ss),
      q,
      w
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_bool_op_rw(auto ref, auto pset, auto o, auto q, auto w) {
  if (al_truthy(xa_be_leaf_rw_var_p(o, w))) {
    return al_list(al_sym("var"), q);
  } else if (al_truthy(xa_be_leaf_rw_imm_p(o, int64_t{7}))) {
    return al_list(al_sym("imm-i"), int64_t{0});
  } else if (al_truthy([&]() -> AlVal {
    const auto c = xa_be_leaf_rw_bool_word_canon(ref, pset, o);
    return al_and(c, [&]() -> AlVal { return al_eq(al_head(c), al_sym("imm-i")); });
  }())) {
    return xa_be_leaf_rw_bool_word_canon(ref, pset, o);
  } else {
    return o;
  }
}

/// Classify the extended `raw-bool` closure of carrier set P (admitting truthiness and bool-eq among P / t / nil).
[[nodiscard]] AlVal xa_be_leaf_rw_bool_closure_ext(auto ref, auto pset, auto qs, auto acc) {
  if (al_is_null(qs)) {
    return acc;
  } else {
    const auto r = xa_be_leaf_rw_bool_q_ext(
      ref,
      pset,
      al_head(qs),
      xa_be_leaf_rw_sites(ref, al_head(qs)),
      acc
    );
    if (al_eq(r, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_bool_closure_ext(ref, pset, al_tail(qs), r);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_bool_q_ext(auto ref, auto pset, auto q, auto ss, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else {
    const auto s = al_head(ss);
    const auto ins = al_nth(int64_t{2}, s);
    if (al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, q, pset))) {
      return xa_be_leaf_rw_bool_q_ext(ref, pset, q, al_tail(ss), acc);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("term")) &&
      al_equal(al_str(xa_air_term_op(ins)), "ret")) {
      return xa_be_leaf_rw_bool_q_ext(ref, pset, q, al_tail(ss), acc);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("inst")) &&
      al_equal(xa_be_leaf_rw_op(ins), "l.val.bits") &&
      al_truthy(xa_be_leaf_rw_bool_word_ok_p(
        ref,
        pset,
        xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(ins)),
        xa_be_leaf_rw_d0(ins)
      ))) {
      return xa_be_leaf_rw_bool_q_ext(
        ref,
        pset,
        q,
        al_tail(ss),
        al_cons(al_cons(q, xa_be_leaf_rw_d0(ins)), acc)
      );
    } else {
      return al_sym("fail");
    }
  }
}

/// Pending `bool` parameters of ref.
[[nodiscard]] AlVal xa_be_leaf_rw_pending_bool(auto ref, auto ps) {
  return xa_be_leaf_rw_pending_bool_acc(ref, ps, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_pending_bool_acc(auto ref, auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_equal(al_get(al_get(ref, "tags"), al_head(al_head(ps))), "val-bool-pending")) {
    return xa_be_leaf_rw_pending_bool_acc(ref, al_tail(ps), al_cons(al_head(al_head(ps)), acc));
  } else {
    return xa_be_leaf_rw_pending_bool_acc(ref, al_tail(ps), acc);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_all_entry_pass_p(auto ref, auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_entry_pass_p(ref, al_head(ps)))) {
    return xa_be_leaf_rw_all_entry_pass_p(ref, al_tail(ps));
  } else {
    return nullptr;
  }
}

/// (R11, joint `raw-bool` batch) over all pending `bool` parameters (needed when two bool parameters are compared with
/// `(eq a b)`): rewrites truthiness and bool-eq comparisons atomically and retypes all carriers to `i64`.
[[nodiscard]] AlVal xa_be_leaf_rw_r11_bool_joint(auto ref) {
  const auto bpend = xa_be_leaf_rw_pending_bool(ref, al_get(ref, "params"));
  const auto pset = al_if((al_is_pair(bpend) && al_truthy(xa_be_leaf_rw_all_entry_pass_p(ref, bpend))), [&]() { return xa_be_leaf_rw_pass_closure(ref, bpend); }, [&]() { return nullptr; });
  const auto ws = al_if(al_truthy(pset), [&]() { return xa_be_leaf_rw_bool_closure_ext(ref, pset, pset, nullptr); }, [&]() { return al_sym("fail"); });
  if (al_eq(ws, al_sym("fail"))) {
    return al_sym("fail");
  } else {
    const auto r1 = xa_be_leaf_rw_retype_all(xa_be_leaf_rw_bool_words_rw(ref, pset, ws), pset, "i64");
    if (!(al_truthy(xa_be_leaf_rw_closure_empty_p(r1, pset)))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_dirty(
        xa_be_leaf_rw_log(
          al_put(al_put(r1, "tags", xa_be_leaf_rw_tag_all(al_get(r1, "tags"), bpend, "raw-bool")), "vb", xa_be_leaf_rw_set_add(al_get(r1, "vb"), pset)),
          al_list(al_sym("r11"), bpend, "raw-bool")
        )
      );
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_set_add(auto m, auto xs) {
  if (al_is_null(xs)) {
    if (al_is_null(m)) {
      return AlMap{};
    } else {
      return m;
    }
  } else {
    return xa_be_leaf_rw_set_add(
      al_put(al_if(al_is_null(m), [&]() { return AlMap{}; }, [&]() { return m; }), al_head(xs), true),
      al_tail(xs)
    );
  }
}

/// f64-typed operand check: an `f64` SSA value of ref.
[[nodiscard]] AlVal xa_be_leaf_rw_f64_var_p(auto ref, auto o) {
  const auto n = xa_be_leaf_rw_vname(o);
  return al_and(
    n,
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto d = xa_be_leaf_rw_def(ref, n);
        if (al_is_null(d)) {
          return nullptr;
        } else if (al_eq(al_tail(d), al_sym("param"))) {
          return al_equal(al_str(xa_air_v_param_type(xa_be_leaf_rw_find_param(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, al_head(d))), n))), "f64");
        } else {
          return al_equal(xa_be_leaf_rw_dty(al_tail(d)), "f64");
        }
      }();
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_find_param(auto ps, auto n) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(ps)), n)) {
    return al_head(ps);
  } else {
    return xa_be_leaf_rw_find_param(al_tail(ps), n);
  }
}

/// Fresh non-escaping `f64` boxes of ref: `(b payload footprint-insts blk)` for the inline triple
/// `p = l.alloc 16 4312; l.store f64 p 8 r; b = l.tag p 5` (one block, this order, p read only by the store and tag) or
/// `b = call.rt rt_f64_box r`.
[[nodiscard]] AlVal xa_be_leaf_rw_boxes(auto ref) {
  return xa_be_leaf_rw_boxes_ns(ref, al_get(ref, "order"), nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_boxes_ns(auto ref, auto ns, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_rw_boxes_ns(
      ref,
      al_tail(ns),
      xa_be_leaf_rw_boxes_is(
        ref,
        al_head(ns),
        xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns))),
        acc
      )
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_boxes_is(auto ref, auto bn, auto is, auto acc) {
  if (al_is_null(is)) {
    return acc;
  } else {
    const auto i = al_head(is);
    const auto op = xa_be_leaf_rw_op(i);
    if (al_equal(xa_be_leaf_rw_rt_sym(i), "rt_f64_box") &&
      (xa_list_len(xa_air_inst_args(i)) == int64_t{2}) &&
      al_truthy(xa_be_leaf_rw_f64_var_p(ref, xa_be_leaf_rw_arg(i, int64_t{1})))) {
      return xa_be_leaf_rw_boxes_is(
        ref,
        bn,
        al_tail(is),
        al_cons(al_list(xa_be_leaf_rw_d0(i), xa_be_leaf_rw_arg(i, int64_t{1}), al_list(i), bn), acc)
      );
    } else if (al_equal(op, "l.alloc") &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{0}), int64_t{16})) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{4312}))) {
      const auto m = xa_be_leaf_rw_box_tail(ref, xa_be_leaf_rw_d0(i), al_tail(is), nullptr);
      return xa_be_leaf_rw_boxes_is(
        ref,
        bn,
        al_tail(is),
        [&]() -> AlVal {
          if (al_truthy(m)) {
            return al_cons(al_list(
              al_nth(int64_t{0}, m),
              al_nth(int64_t{1}, m),
              al_cons(i, al_nth(int64_t{2}, m)),
              bn
            ), acc);
          } else {
            return acc;
          }
        }()
      );
    } else {
      return xa_be_leaf_rw_boxes_is(ref, bn, al_tail(is), acc);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_box_tail(auto ref, auto p, auto is, auto st) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_is_null(st) &&
    al_equal(xa_be_leaf_rw_op(al_head(is)), "l.store") &&
    (xa_list_len(xa_air_inst_args(al_head(is))) == int64_t{4}) &&
    al_truthy(xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(al_head(is), int64_t{0}), "f64")) &&
    al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_head(is), int64_t{1}), p)) &&
    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_head(is), int64_t{2}), int64_t{8})) &&
    al_truthy(xa_be_leaf_rw_f64_var_p(ref, xa_be_leaf_rw_arg(al_head(is), int64_t{3})))) {
    return xa_be_leaf_rw_box_tail(ref, p, al_tail(is), al_head(is));
  } else if (al_truthy(st) &&
    al_equal(xa_be_leaf_rw_op(al_head(is)), "l.tag") &&
    al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_head(is), int64_t{0}), p)) &&
    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_head(is), int64_t{1}), int64_t{5})) &&
    (xa_be_leaf_rw_nuses(ref, p) == int64_t{2})) {
    return al_list(
      xa_be_leaf_rw_d0(al_head(is)),
      xa_be_leaf_rw_arg(st, int64_t{3}),
      al_list(st, al_head(is))
    );
  } else {
    return xa_be_leaf_rw_box_tail(ref, p, al_tail(is), st);
  }
}

/// Admitted map name -> payload operand: raw-f64 parameters (payload themselves) and boxes (their `f64` payload),
/// then promoted `f64` selects and block parameters to a fixpoint.
[[nodiscard]] AlVal xa_be_leaf_rw_f64_admit(auto ref, auto fpend, auto boxes) {
  return xa_be_leaf_rw_f64_promote(
    ref,
    xa_be_leaf_rw_f64_admit_boxes(boxes, xa_be_leaf_rw_f64_admit_ps(fpend, AlMap{}))
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_admit_ps(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    return xa_be_leaf_rw_f64_admit_ps(
      al_tail(ps),
      al_put(m, al_head(ps), al_list(al_sym("var"), al_head(ps)))
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_admit_boxes(auto bs, auto m) {
  if (al_is_null(bs)) {
    return m;
  } else {
    return xa_be_leaf_rw_f64_admit_boxes(
      al_tail(bs),
      al_put(m, al_nth(int64_t{0}, al_head(bs)), al_nth(int64_t{1}, al_head(bs)))
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_promote(auto ref, auto adm) {
  const auto adm1 = xa_be_leaf_rw_f64_promote_ns(ref, al_get(ref, "order"), adm);
  if (al_len(adm1) == al_len(adm)) {
    return adm;
  } else {
    return xa_be_leaf_rw_f64_promote(ref, adm1);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_promote_ns(auto ref, auto ns, auto adm) {
  if (al_is_null(ns)) {
    return adm;
  } else {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(ns));
    const auto adm1 = xa_be_leaf_rw_f64_promote_is(xa_be_leaf_rb_insts(b), adm);
    const auto a2 = [&]() -> AlVal {
      if (al_equal(al_head(ns), al_head(al_get(ref, "order")))) {
        return adm1;
      } else {
        return xa_be_leaf_rw_f64_promote_ps(
          xa_be_leaf_rb_params(b),
          int64_t{0},
          xa_be_leaf_rw_refs_to(ref, al_head(ns)),
          adm1
        );
      }
    }();
    return xa_be_leaf_rw_f64_promote_ns(ref, al_tail(ns), a2);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_promote_is(auto is, auto adm) {
  if (al_is_null(is)) {
    return adm;
  } else if (al_equal(xa_be_leaf_rw_op(al_head(is)), "l.select") &&
    al_equal(xa_be_leaf_rw_dty(al_head(is)), "val") &&
    (!(al_has(adm, xa_be_leaf_rw_d0(al_head(is))))) &&
    al_truthy(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_head(is), int64_t{1}))) &&
    al_has(adm, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_head(is), int64_t{1}))) &&
    al_truthy(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_head(is), int64_t{2}))) &&
    al_has(adm, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_head(is), int64_t{2})))) {
    return xa_be_leaf_rw_f64_promote_is(
      al_tail(is),
      al_put(adm, xa_be_leaf_rw_d0(al_head(is)), al_list(al_sym("var"), xa_be_leaf_rw_d0(al_head(is))))
    );
  } else {
    return xa_be_leaf_rw_f64_promote_is(al_tail(is), adm);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_promote_ps(auto ps, auto j, auto rs, auto adm) {
  if (al_is_null(ps)) {
    return adm;
  } else if (al_is_pair(rs) &&
    al_equal(al_str(xa_air_v_param_type(al_head(ps))), "val") &&
    (!(al_has(adm, al_head(al_head(ps))))) &&
    al_truthy(xa_be_leaf_rw_all_args_in_p(rs, j, al_map_keys(adm)))) {
    return xa_be_leaf_rw_f64_promote_ps(
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      rs,
      al_put(adm, al_head(al_head(ps)), al_list(al_sym("var"), al_head(al_head(ps))))
    );
  } else {
    return xa_be_leaf_rw_f64_promote_ps(al_tail(ps), al_fx_add(j, int64_t{1}), rs, adm);
  }
}

/// Provenance-true check b1s of admitted values: `(l.eq (l.and (l.val.bits a) 7) 5)` (tag 5) and
/// `(l.eq (l.and (l.load i64 a|alias -5) 248) 216)` (header 4312 subtag), proved by provenance, never by an interval.
[[nodiscard]] AlVal xa_be_leaf_rw_f64_trues(auto ref, auto adm, auto ns, auto acc) {
  if (al_is_null(ns)) {
    return acc;
  } else {
    return xa_be_leaf_rw_f64_trues(
      ref,
      adm,
      al_tail(ns),
      xa_be_leaf_rw_f64_trues_is(
        ref,
        adm,
        xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns))),
        acc
      )
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_trues_is(auto ref, auto adm, auto is, auto acc) {
  if (al_is_null(is)) {
    return acc;
  } else {
    return xa_be_leaf_rw_f64_trues_is(
      ref,
      adm,
      al_tail(is),
      al_if(al_truthy(xa_be_leaf_rw_f64_true_p(ref, adm, al_head(is))), [&]() { return al_cons(xa_be_leaf_rw_d0(al_head(is)), acc); }, [&]() { return acc; })
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_true_p(auto ref, auto adm, auto i) {
  return al_and(
    al_equal(xa_be_leaf_rw_op(i), "l.eq"),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto t1 = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, int64_t{0})), "l.and");
        return al_and(
          t1,
          [&]() -> AlVal {
            return [&]() -> AlVal {
              if (al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{5})) &&
                al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(t1, int64_t{1}), int64_t{7}))) {
                const auto w = xa_be_leaf_rw_dop(
                  ref,
                  xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(t1, int64_t{0})),
                  "l.val.bits"
                );
                return al_and(
                  w,
                  [&]() -> AlVal {
                    return xa_be_leaf_rw_f64_base_p(ref, adm, xa_be_leaf_rw_arg(w, int64_t{0}));
                  }
                );
              } else if (al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{216})) &&
                al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(t1, int64_t{1}), int64_t{248}))) {
                const auto h = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(t1, int64_t{0})), "l.load");
                return al_and(h, [&]() -> AlVal { return xa_be_leaf_rw_hdr_load_p(ref, adm, h); });
              } else {
                return nullptr;
              }
            }();
          }
        );
      }();
    }
  );
}

/// Admitted base: an admitted value or an `h.refine` alias `(h.refine a (fact (tag 5)))` of one.
[[nodiscard]] AlVal xa_be_leaf_rw_f64_base_p(auto ref, auto adm, auto o) {
  const auto n = xa_be_leaf_rw_vname(o);
  if (al_is_null(n)) {
    return nullptr;
  } else if (al_has(adm, n)) {
    return true;
  } else {
    const auto r = xa_be_leaf_rw_dop(ref, n, "h.refine");
    return al_and(
      r,
      [&]() -> AlVal {
        return al_has(adm, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(r, int64_t{0})));
      }
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_hdr_load_p(auto ref, auto adm, auto h) {
  return al_and(
    xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(h, int64_t{0}), "i64"),
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(h, int64_t{2}), int64_t{-5}),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(xa_air_inst_args(h)) == int64_t{3}),
            [&]() -> AlVal {
              return xa_be_leaf_rw_f64_base_p(ref, adm, xa_be_leaf_rw_arg(h, int64_t{1}));
            }
          );
        }
      );
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_pay_load_p(auto ref, auto adm, auto h) {
  return al_and(
    al_equal(xa_be_leaf_rw_op(h), "l.load"),
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(h, int64_t{0}), "f64"),
        [&]() -> AlVal {
          return al_and(
            xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(h, int64_t{2}), int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                (xa_list_len(xa_air_inst_args(h)) == int64_t{3}),
                [&]() -> AlVal {
                  return xa_be_leaf_rw_f64_base_p(ref, adm, xa_be_leaf_rw_arg(h, int64_t{1}));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Fold every `br` whose condition is in the provenance-true set T to its true edge, propagate constant-`b1` block
/// parameters (every remaining incoming argument true), and prune the false-edge blocks, to a fixpoint.
[[nodiscard]] AlVal xa_be_leaf_rw_fold_trues(auto ref, auto trues, auto fuel) {
  const auto r1 = xa_be_leaf_rw_prune(xa_be_leaf_rw_fold_trues_ns(ref, al_get(ref, "order"), trues));
  const auto trues1 = xa_be_leaf_rw_true_params(r1, al_tail(al_get(r1, "order")), trues);
  if ((fuel <= int64_t{0}) || (xa_list_len(trues1) == xa_list_len(trues))) {
    return r1;
  } else {
    return xa_be_leaf_rw_fold_trues(r1, trues1, al_fx_sub(fuel, int64_t{1}));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_fold_trues_ns(auto ref, auto ns, auto trues) {
  if (al_is_null(ns)) {
    return ref;
  } else {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(ns));
    const auto ta = al_if(al_equal(xa_be_leaf_rw_top(b), "br"), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(b)); }, [&]() { return nullptr; });
    const auto c = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
    return xa_be_leaf_rw_fold_trues_ns(
      [&]() -> AlVal {
        if (al_truthy(c) && al_truthy(al_member(c, trues))) {
          return xa_be_leaf_rw_log(
            xa_be_leaf_rw_set_term(
              ref,
              al_head(ns),
              xa_air_mk_term("jump", al_list(al_nth(int64_t{1}, ta)), nullptr, nullptr)
            ),
            al_list(al_sym("r11f"), al_head(ns))
          );
        } else {
          return ref;
        }
      }(),
      al_tail(ns),
      trues
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_true_params(auto ref, auto ns, auto trues) {
  if (al_is_null(ns)) {
    return trues;
  } else {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(ns));
    const auto rs = xa_be_leaf_rw_refs_to(ref, al_head(ns));
    return xa_be_leaf_rw_true_params(
      ref,
      al_tail(ns),
      xa_be_leaf_rw_true_ps(xa_be_leaf_rb_params(b), int64_t{0}, rs, trues)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_true_ps(auto ps, auto j, auto rs, auto trues) {
  if (al_is_null(ps)) {
    return trues;
  } else if (al_is_pair(rs) &&
    al_equal(al_str(xa_air_v_param_type(al_head(ps))), "b1") &&
    (!(al_truthy(al_member(al_head(al_head(ps)), trues)))) &&
    al_truthy(xa_be_leaf_rw_all_args_in_p(rs, j, trues))) {
    return xa_be_leaf_rw_true_ps(
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      rs,
      al_cons(al_head(al_head(ps)), trues)
    );
  } else {
    return xa_be_leaf_rw_true_ps(al_tail(ps), al_fx_add(j, int64_t{1}), rs, trues);
  }
}

/// Classify every remaining read of admitted value a (after the provenance folds): `ret` of a C `-> f64` export, a
/// value operand of an admitted select, an edge argument into an admitted parameter, or an unbox read (tag check word,
/// `h.refine` alias, header load, payload load). Returns the list of unbox-read instructions or 'fail.
[[nodiscard]] AlVal xa_be_leaf_rw_f64_sites(auto ref, auto adm, auto trues, auto a, auto ss, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else {
    const auto s = al_head(ss);
    const auto i = al_nth(int64_t{2}, s);
    const auto op = al_if(al_eq(al_nth(int64_t{1}, s), al_sym("inst")), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
    if (al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, a, al_map_keys(adm)))) {
      return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, al_tail(ss), acc);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("term")) &&
      al_equal(al_str(xa_air_term_op(i)), "ret") &&
      al_equal(al_get(ref, "cret"), "f64")) {
      return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, al_tail(ss), acc);
    } else if (al_equal(op, "l.select") &&
      al_has(adm, xa_be_leaf_rw_d0(i)) &&
      (!(al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), a))))) {
      return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, al_tail(ss), acc);
    } else if (al_equal(op, "l.val.bits") &&
      al_truthy(xa_be_leaf_rw_tagword_ok_p(ref, trues, xa_be_leaf_rw_d0(i)))) {
      return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, al_tail(ss), al_cons(i, acc));
    } else if (al_equal(op, "h.refine") &&
      al_truthy(xa_be_leaf_rw_refine_ok_p(ref, adm, trues, xa_be_leaf_rw_d0(i)))) {
      return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, al_tail(ss), al_cons(i, acc));
    } else if (al_equal(op, "l.load") &&
      al_truthy(xa_be_leaf_rw_hdr_load_p(ref, adm, i)) &&
      al_truthy(xa_be_leaf_rw_hdr_uses_ok_p(ref, trues, xa_be_leaf_rw_d0(i)))) {
      return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, al_tail(ss), al_cons(i, acc));
    } else if (al_equal(op, "l.load") && al_truthy(xa_be_leaf_rw_pay_load_p(ref, adm, i))) {
      return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, al_tail(ss), al_cons(i, acc));
    } else {
      return al_sym("fail");
    }
  }
}

/// A tag-check word: read only by `(l.and w 7)` tags read only by provenance-true `(l.eq t 5)` checks.
[[nodiscard]] AlVal xa_be_leaf_rw_tagword_ok_p(auto ref, auto trues, auto w) {
  return xa_be_leaf_rw_chain_ok_p(ref, trues, xa_be_leaf_rw_sites(ref, w), w, int64_t{7});
}

/// A header word: read only by `(l.and h 248)` read only by provenance-true `(l.eq m 216)` checks.
[[nodiscard]] AlVal xa_be_leaf_rw_hdr_uses_ok_p(auto ref, auto trues, auto h) {
  return xa_be_leaf_rw_chain_ok_p(ref, trues, xa_be_leaf_rw_sites(ref, h), h, int64_t{248});
}

[[nodiscard]] AlVal xa_be_leaf_rw_chain_ok_p(auto ref, auto trues, auto ss, auto w, auto mask) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto i = al_nth(int64_t{2}, al_head(ss));
    return al_and(
      al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")),
      [&]() -> AlVal {
        return al_and(
          al_equal(xa_be_leaf_rw_op(i), "l.and"),
          [&]() -> AlVal {
            return al_and(
              xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), w),
              [&]() -> AlVal {
                return al_and(
                  xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), mask),
                  [&]() -> AlVal {
                    return xa_be_leaf_rw_true_uses_ok_p(ref, trues, xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i)));
                  }
                );
              }
            );
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_rw_chain_ok_p(ref, trues, al_tail(ss), w, mask);
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_true_uses_ok_p(auto ref, auto trues, auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")) &&
    al_truthy(al_member(xa_be_leaf_rw_d0(al_nth(int64_t{2}, al_head(ss))), trues)) &&
    al_truthy(xa_be_leaf_rw_true_edge_uses_ok_p(
      ref,
      trues,
      xa_be_leaf_rw_d0(al_nth(int64_t{2}, al_head(ss)))
    ))) {
    return xa_be_leaf_rw_true_uses_ok_p(ref, trues, al_tail(ss));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_true_edge_uses_ok_p(auto ref, auto trues, auto c) {
  return xa_be_leaf_rw_true_edge_sites_p(ref, trues, xa_be_leaf_rw_sites(ref, c), c);
}

[[nodiscard]] AlVal xa_be_leaf_rw_true_edge_sites_p(auto ref, auto trues, auto ss, auto c) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_edge_site_p(ref, al_head(ss), c, trues))) {
    return xa_be_leaf_rw_true_edge_sites_p(ref, trues, al_tail(ss), c);
  } else {
    return nullptr;
  }
}

/// An `h.refine` alias read only by header and payload loads.
[[nodiscard]] AlVal xa_be_leaf_rw_refine_ok_p(auto ref, auto adm, auto trues, auto r) {
  return xa_be_leaf_rw_refine_sites_p(ref, adm, trues, xa_be_leaf_rw_sites(ref, r));
}

[[nodiscard]] AlVal xa_be_leaf_rw_refine_sites_p(auto ref, auto adm, auto trues, auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto i = al_nth(int64_t{2}, al_head(ss));
    return al_and(
      al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")),
      [&]() -> AlVal {
        return al_or(
          al_and(
            xa_be_leaf_rw_hdr_load_p(ref, adm, i),
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_be_leaf_rw_op(i), "l.load"),
                [&]() -> AlVal {
                  return xa_be_leaf_rw_hdr_uses_ok_p(ref, trues, xa_be_leaf_rw_d0(i));
                }
              );
            }
          ),
          [&]() -> AlVal {
            return xa_be_leaf_rw_pay_load_p(ref, adm, i);
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_rw_refine_sites_p(ref, adm, trues, al_tail(ss));
  } else {
    return nullptr;
  }
}

/// Classify the reads of every admitted name; returns all unbox-read instructions or 'fail.
[[nodiscard]] AlVal xa_be_leaf_rw_f64_classify(auto ref, auto adm, auto trues, auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto r = xa_be_leaf_rw_f64_sites(
      ref,
      adm,
      trues,
      al_head(ks),
      xa_be_leaf_rw_sites(ref, al_head(ks)),
      acc
    );
    if (al_eq(r, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_f64_classify(ref, adm, trues, al_tail(ks), r);
    }
  }
}

/// Payload operand of the admitted base of a payload/header load (through an `h.refine` alias).
[[nodiscard]] AlVal xa_be_leaf_rw_f64_payload(auto ref, auto adm, auto o) {
  const auto n = xa_be_leaf_rw_vname(o);
  if (al_has(adm, n)) {
    return al_get(adm, n);
  } else {
    return al_get(adm, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(xa_be_leaf_rw_dop(ref, n, "h.refine"), int64_t{0})));
  }
}

/// Apply the transaction footprint: payload loads replaced by their payload, constant-`b1` parameters pruned on every
/// incoming reference, the dead check chains, aliases and header loads deleted, boxes deleted and replaced by their
/// payload, and admitted selects / parameters retyped to `f64`.
[[nodiscard]] AlVal xa_be_leaf_rw_f64_apply(auto ref, auto adm, auto trues, auto boxes, [[maybe_unused]] auto rule) {
  const auto r1 = xa_be_leaf_rw_f64_payloads(ref, adm, al_get(ref, "order"));
  const auto r2 = xa_be_leaf_rw_prune_true_params(r1, trues, al_tail(al_get(r1, "order")));
  const auto r3 = xa_be_leaf_rw_f64_del_chains(r2, adm);
  const auto r4 = xa_be_leaf_rw_f64_del_boxes(r3, boxes);
  const auto r5 = xa_be_leaf_rw_f64_retype(r4, al_map_keys(adm));
  return r5;
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_payloads(auto ref, auto adm, auto ns) {
  if (al_is_null(ns)) {
    return ref;
  } else {
    return xa_be_leaf_rw_f64_payloads(
      xa_be_leaf_rw_f64_payloads_is(
        ref,
        adm,
        xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns)))
      ),
      adm,
      al_tail(ns)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_payloads_is(auto ref, auto adm, auto is) {
  if (al_is_null(is)) {
    return ref;
  } else if (al_truthy(xa_be_leaf_rw_pay_load_p(ref, adm, al_head(is)))) {
    const auto f = xa_be_leaf_rw_d0(al_head(is));
    const auto pl = xa_be_leaf_rw_f64_payload(ref, adm, xa_be_leaf_rw_arg(al_head(is), int64_t{1}));
    return xa_be_leaf_rw_f64_payloads_is(
      xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(ref, f, pl), f, al_sym("r11f")),
      adm,
      al_tail(is)
    );
  } else {
    return xa_be_leaf_rw_f64_payloads_is(ref, adm, al_tail(is));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_prune_true_params(auto ref, auto trues, auto ns) {
  if (al_is_null(ns)) {
    return ref;
  } else {
    return xa_be_leaf_rw_prune_true_params(
      xa_be_leaf_rw_prune_tps(ref, al_head(ns), trues, int64_t{0}),
      trues,
      al_tail(ns)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_prune_tps(auto ref, auto bn, auto trues, auto j) {
  const auto ps = xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, bn));
  if (j >= xa_list_len(ps)) {
    return ref;
  } else if (al_truthy(al_member(al_head(al_nth(j, ps)), trues)) &&
    (xa_be_leaf_rw_nuses(ref, al_head(al_nth(j, ps))) == int64_t{0})) {
    const auto r = xa_be_leaf_rw_r10p(ref, bn, j);
    if (al_eq(r, al_sym("fail"))) {
      return ref;
    } else {
      return xa_be_leaf_rw_prune_tps(r, bn, trues, j);
    }
  } else {
    return xa_be_leaf_rw_prune_tps(ref, bn, trues, al_fx_add(j, int64_t{1}));
  }
}

/// Delete the provenance check chains, header loads and aliases now unread (checks, tags, words, loads, refines).
[[nodiscard]] AlVal xa_be_leaf_rw_f64_del_chains(auto ref, auto adm) {
  const auto r = xa_be_leaf_rw_f64_del_pass(ref, adm, xa_be_leaf_rw_all_dsts(ref), nullptr);
  if (al_truthy(al_tail(r))) {
    return xa_be_leaf_rw_f64_del_chains(al_head(r), adm);
  } else {
    return al_head(r);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_del_pass(auto ref, auto adm, auto ns, auto chg) {
  if (al_is_null(ns)) {
    return al_cons(ref, chg);
  } else {
    const auto i = xa_be_leaf_rw_dinst(ref, al_head(ns));
    if (al_truthy(i) &&
      (xa_be_leaf_rw_nuses(ref, al_head(ns)) == int64_t{0}) &&
      al_truthy(xa_be_leaf_rw_f64_chain_inst_p(ref, adm, i))) {
      return xa_be_leaf_rw_f64_del_pass(
        xa_be_leaf_rw_del_def(ref, al_head(ns), al_sym("r11f")),
        adm,
        al_tail(ns),
        true
      );
    } else {
      return xa_be_leaf_rw_f64_del_pass(ref, adm, al_tail(ns), chg);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_chain_inst_p(auto ref, auto adm, auto i) {
  const auto op = xa_be_leaf_rw_op(i);
  return al_or(
    al_and(
      al_equal(op, "l.load"),
      [&]() -> AlVal {
        return xa_be_leaf_rw_hdr_load_p(ref, adm, i);
      }
    ),
    [&]() -> AlVal {
      return al_or(
        (al_equal(op, "h.refine") &&
          al_has(adm, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, int64_t{0})))),
        [&]() -> AlVal {
          return al_or(
            (al_equal(op, "l.val.bits") &&
              al_has(adm, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, int64_t{0})))),
            [&]() -> AlVal {
              return al_and(
                (al_equal(op, "l.and") || al_equal(op, "l.eq")),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_leaf_rw_pure_p(i),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto s = xa_be_leaf_rw_dinst(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, int64_t{0})));
                        return al_and(s, [&]() -> AlVal { return xa_be_leaf_rw_f64_chain_inst_p(ref, adm, s); });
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

[[nodiscard]] AlVal xa_be_leaf_rw_f64_del_boxes(auto ref, auto bs) {
  if (al_is_null(bs)) {
    return ref;
  } else {
    const auto b = xa_be_leaf_rw_box_named(xa_be_leaf_rw_boxes(ref), al_nth(int64_t{0}, al_head(bs)));
    const auto r1 = al_if(al_truthy(b), [&]() { return xa_be_leaf_rw_subst(ref, al_nth(int64_t{0}, b), al_nth(int64_t{1}, b)); }, [&]() { return ref; });
    const auto r2 = [&]() -> AlVal {
      if (al_truthy(b)) {
        return xa_be_leaf_rw_del_insts(
          r1,
          al_nth(int64_t{3}, b),
          xa_be_leaf_rw_box_insts(r1, al_nth(int64_t{3}, b), al_nth(int64_t{2}, b))
        );
      } else {
        return r1;
      }
    }();
    return xa_be_leaf_rw_f64_del_boxes(
      xa_be_leaf_rw_log(r2, al_list(al_sym("r5f"), al_nth(int64_t{0}, al_head(bs)))),
      al_tail(bs)
    );
  }
}

/// Box record named bn among bs, or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_box_named(auto bs, auto bn) {
  if (al_is_null(bs)) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{0}, al_head(bs)), bn)) {
    return al_head(bs);
  } else {
    return xa_be_leaf_rw_box_named(al_tail(bs), bn);
  }
}

/// Current records (by destination name, or by identity for the 0-destination store) of footprint is in block bn.
[[nodiscard]] AlVal xa_be_leaf_rw_box_insts([[maybe_unused]] auto ref, [[maybe_unused]] auto bn, auto is) {
  return is;
}

[[nodiscard]] AlVal xa_be_leaf_rw_del_insts(auto ref, auto bn, auto is) {
  if (al_is_null(is)) {
    return ref;
  } else {
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    return xa_be_leaf_rw_del_insts(
      xa_be_leaf_rw_log(
        xa_be_leaf_rw_put_blk(
          ref,
          xa_be_leaf_rb_mk(
            bn,
            xa_be_leaf_rb_params(b),
            xa_be_leaf_rw_rm_inst(xa_be_leaf_rb_insts(b), al_head(is), nullptr),
            xa_be_leaf_rb_term(b),
            xa_be_leaf_rb_attrs(b)
          )
        ),
        al_list(al_sym("r5f"), bn, xa_be_leaf_rw_d0(al_head(is)), xa_be_leaf_rw_op(al_head(is)))
      ),
      bn,
      al_tail(is)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_retype(auto ref, auto ks) {
  if (al_is_null(ks)) {
    return ref;
  } else {
    const auto d = xa_be_leaf_rw_def(ref, al_head(ks));
    return xa_be_leaf_rw_f64_retype(
      [&]() -> AlVal {
        if (al_is_null(d)) {
          return ref;
        } else if (al_eq(al_tail(d), al_sym("param"))) {
          return xa_be_leaf_rw_retype_param(ref, al_head(ks), "f64");
        } else if (al_equal(xa_be_leaf_rw_op(al_tail(d)), "l.select")) {
          return xa_be_leaf_rw_retype_dst(ref, al_head(ks), "f64", nullptr);
        } else {
          return ref;
        }
      }(),
      al_tail(ks)
    );
  }
}

/// Joint `raw-f64` R11 batch over the pending `f64` parameters FP (or, with FP empty, a pure R5f transaction) together
/// with every fresh box and every value they promote: fold the provenance-true checks, remove the false-edge blocks
/// under (a), require the whole use closure to be admitted, then apply; all-or-nothing. The admission is recomputed on
/// the folded function and must contain every value admitted before the fold; it may grow when a join parameter loses
/// its only non-box incoming values with the removed false-edge copies (the untyped `(f64+ a b)` shape, whose shared
/// `rt_b_f64_add` cold arm R0 split per edge feeds the result join).
[[nodiscard]] AlVal xa_be_leaf_rw_f64_tx(auto ref, auto fpend, auto rule) {
  const auto boxes = xa_be_leaf_rw_boxes(ref);
  const auto adm = xa_be_leaf_rw_f64_admit(ref, fpend, boxes);
  const auto trues = xa_be_leaf_rw_f64_trues(ref, adm, al_get(ref, "order"), nullptr);
  if (al_is_null(fpend) && al_is_null(boxes)) {
    return al_sym("fail");
  } else {
    const auto r1 = xa_be_leaf_rw_fold_trues(ref, trues, int64_t{16});
    const auto adm1 = xa_be_leaf_rw_f64_admit(r1, fpend, xa_be_leaf_rw_boxes(r1));
    const auto trues1 = xa_be_leaf_rw_true_params(r1, al_tail(al_get(r1, "order")), trues);
    const auto cl = xa_be_leaf_rw_f64_classify(r1, adm1, trues1, al_map_keys(adm1), nullptr);
    if (al_eq(cl, al_sym("fail")) ||
      (al_len(adm1) < al_len(adm)) ||
      (!(al_truthy(xa_be_leaf_rw_adm_sub_p(adm, adm1, al_map_keys(adm)))))) {
      return al_sym("fail");
    } else {
      const auto r2 = xa_be_leaf_rw_f64_apply(r1, adm1, trues1, xa_be_leaf_rw_boxes(r1), rule);
      if ((!(al_truthy(xa_be_leaf_rw_closure_empty_p(r2, xa_be_leaf_rw_f64_live(r2, al_map_keys(adm1)))))) ||
        (!(al_truthy(xa_be_leaf_rw_boxes_gone_p(r2, boxes))))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_rw_dirty(
          xa_be_leaf_rw_log(
            al_put(r2, "tags", xa_be_leaf_rw_tag_all(al_get(r2, "tags"), fpend, "raw-f64")),
            al_list(rule, fpend)
          )
        );
      }
    }
  }
}

/// True when every key of ks (admitted in adm) is admitted in adm1.
[[nodiscard]] AlVal xa_be_leaf_rw_adm_sub_p(auto adm, auto adm1, auto ks) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_has(adm1, al_head(ks))) {
    return xa_be_leaf_rw_adm_sub_p(adm, adm1, al_tail(ks));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_live(auto ref, auto ks) {
  return xa_be_leaf_rw_f64_live_acc(ref, ks, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_live_acc(auto ref, auto ks, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_be_leaf_rw_def(ref, al_head(ks)))) {
    return xa_be_leaf_rw_f64_live_acc(ref, al_tail(ks), al_cons(al_head(ks), acc));
  } else {
    return xa_be_leaf_rw_f64_live_acc(ref, al_tail(ks), acc);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_boxes_gone_p(auto ref, auto bs) {
  if (al_is_null(bs)) {
    return true;
  } else if (xa_be_leaf_rw_nuses(ref, al_nth(int64_t{0}, al_head(bs))) > int64_t{0}) {
    return nullptr;
  } else {
    return xa_be_leaf_rw_boxes_gone_p(ref, al_tail(bs));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_tag_all(auto m, auto ps, auto tg) {
  if (al_is_null(ps)) {
    return m;
  } else {
    return xa_be_leaf_rw_tag_all(al_put(m, al_head(ps), tg), al_tail(ps), tg);
  }
}

/// (R11, joint `raw-f64` batch) over every pending `f64` parameter.
[[nodiscard]] AlVal xa_be_leaf_rw_r11_f64(auto ref) {
  const auto fpend = xa_be_leaf_rw_pending_f64(ref, al_get(ref, "params"));
  if (al_is_null(fpend)) {
    return al_sym("fail");
  } else {
    return xa_be_leaf_rw_f64_tx(ref, fpend, al_sym("r11"));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_pending_f64(auto ref, auto ps) {
  return xa_be_leaf_rw_pending_f64_acc(ref, ps, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_pending_f64_acc(auto ref, auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_equal(al_get(al_get(ref, "tags"), al_head(al_head(ps))), "f64-pending")) {
    return xa_be_leaf_rw_pending_f64_acc(ref, al_tail(ps), al_cons(al_head(al_head(ps)), acc));
  } else {
    return xa_be_leaf_rw_pending_f64_acc(ref, al_tail(ps), acc);
  }
}

/// (R5f) Box-only transaction (no pending `f64` parameter).
[[nodiscard]] AlVal xa_be_leaf_rw_r5f(auto ref) {
  if (al_is_pair(xa_be_leaf_rw_pending_f64(ref, al_get(ref, "params")))) {
    return al_sym("fail");
  } else {
    return xa_be_leaf_rw_f64_tx(ref, nullptr, al_sym("r5f"));
  }
}

