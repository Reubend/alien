// [Alien pure view (cpp) | 129 fns, 0 structs | 0 effectful]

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
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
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

[[nodiscard]] AlVal xa_air_opt_st_find_fn_loop(auto fns, auto fname);
[[nodiscard]] AlVal xa_air_opt_st_count_op_blks(auto blocks, auto b, auto nb, auto opname, auto acc);
[[nodiscard]] AlVal xa_air_opt_st_find_inst_blks(auto blocks, auto b, auto nb, auto opname);
[[nodiscard]] AlVal xa_air_opt_st_count_attr_blks(auto blocks, auto b, auto nb, auto opname, auto key, auto val, auto acc);
[[nodiscard]] AlVal xa_air_opt_st_has_const_blks(auto blocks, auto b, auto nb, auto val);
[[nodiscard]] AlVal xa_air_opt_st_has_const_insts(auto insts, auto i, auto n, auto val);
[[nodiscard]] AlVal xa_air_opt_st_hcase_kept_p();
[[nodiscard]] AlVal xa_air_opt_st_w8_opt_p();
[[nodiscard]] AlVal xa_air_opt_st_w8_fd_gates_p();
[[nodiscard]] AlVal xa_air_opt_st_w8_fd_joins_kept_p(auto m, auto names);
[[nodiscard]] AlVal xa_air_opt_st_collect_fails(auto xs, auto acc);
[[nodiscard]] AlVal xa_air_opt_st_blk_like_loop(auto blocks, auto i, auto n, auto part);
[[nodiscard]] AlVal xa_air_opt_st_param_lenof_blks(auto blocks, auto i, auto n, auto vt);
[[nodiscard]] AlVal xa_air_opt_st_param_lenof_ps(auto ps, auto vt);
[[nodiscard]] AlVal xa_air_opt_st_dangling_lenof_p(auto facts, auto vt);
[[nodiscard]] AlVal xa_air_opt_st_loop_rp8c3_checks();
[[nodiscard]] AlVal xa_air_opt_st_w6c_checks();
[[nodiscard]] AlVal xa_air_sbb_has_kind_p(auto fs, auto k);
[[nodiscard]] AlVal xa_air_sbb_pure_slice_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto forbid, auto valtbl);
[[nodiscard]] AlVal xa_air_sbb_add_cold_refs(auto tas, auto blkidx, auto bset, int64_t depth);
[[nodiscard]] AlVal xa_air_sbb_mark_chain(auto ch, auto m);
[[nodiscard]] AlVal xa_air_opt_r496_insts_lenof_ok_p(auto insts, auto i, auto n, auto vt, auto bad);
[[nodiscard]] AlVal xa_air_opt_r496_facts_ok_p(auto fs, auto vt, auto bad);

/// Self-test helper looking up an optimized function record by name in an AIR module.
[[nodiscard]] AlVal xa_air_opt_st_find_fn(auto mod, auto fname) {
  return xa_air_opt_st_find_fn_loop(xa_air_mod_funcs(mod), fname);
}

/// Tail-recursive function-list search backing xa-air-opt-st-find-fn.
[[nodiscard]] AlVal xa_air_opt_st_find_fn_loop(auto fns, auto fname) {
  if (al_is_null(fns)) {
    return nullptr;
  } else if (al_equal(xa_air_fn_name(al_head(fns)), fname)) {
    return al_head(fns);
  } else {
    return xa_air_opt_st_find_fn_loop(al_tail(fns), fname);
  }
}

/// Self-test helper counting instructions with a given opcode within a single block.
[[nodiscard]] AlVal xa_air_opt_st_count_op_insts(auto insts, auto i, auto n, auto opname, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ok = al_equal(al_str(xa_air_inst_op(al_vec_ref(insts, i))), opname);
    return xa_air_opt_st_count_op_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      opname,
      al_if(al_truthy(ok), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Self-test helper counting total occurrences of an opcode across an AIR function.
[[nodiscard]] AlVal xa_air_opt_st_count_op(auto fn, auto opname) {
  return xa_air_opt_st_count_op_blks(
    xa_air_fn_blocks(fn),
    int64_t{0},
    al_len(xa_air_fn_blocks(fn)),
    opname,
    int64_t{0}
  );
}

/// Self-test helper: true when an instruction is a direct `call`/`call.u` to a specific symbolic callee.
[[nodiscard]] AlVal xa_air_opt_st_is_callee_ins_p(auto ins, auto callee) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  return ((al_equal(op, "call") || al_equal(op, "call.u")) &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_head(args))), callee));
}

/// Self-test helper: true when a terminator is a `tailcall`/`tailcall.u` to a specific symbolic callee.
[[nodiscard]] AlVal xa_air_opt_st_is_callee_term_p(auto term, auto callee) {
  if (al_is_null(term)) {
    return nullptr;
  } else {
    const auto op = al_str(xa_air_term_op(term));
    const auto targs = xa_air_term_args(term);
    return ((al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) &&
      al_is_pair(targs) &&
      al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(targs))), callee));
  }
}

/// Self-test helper counting `(call|tailcall ... (sym <callee>) ...)` sites across one function.
[[nodiscard]] AlVal xa_air_opt_st_count_callee_insts(auto insts, auto i, auto n, auto callee, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_opt_st_count_callee_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      callee,
      al_if(al_truthy(xa_air_opt_st_is_callee_ins_p(al_vec_ref(insts, i), callee)), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Tail-recursive block loop backing xa-air-opt-st-count-callee.
[[nodiscard]] AlVal xa_air_opt_st_count_callee_blks(auto blocks, auto b, auto nb, auto callee, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto ic = xa_air_opt_st_count_callee_insts(insts, int64_t{0}, al_len(insts), callee, acc);
    const auto tc = al_if(al_truthy(xa_air_opt_st_is_callee_term_p(term, callee)), [&]() { return al_fx_add(ic, int64_t{1}); }, [&]() { return ic; });
    return xa_air_opt_st_count_callee_blks(blocks, al_fx_add(b, int64_t{1}), nb, callee, tc);
  }
}

/// Self-test helper counting `(call (sym <callee>) ...)` or tail `(tailcall (sym <callee>) ...)` sites across one function.
[[nodiscard]] AlVal xa_air_opt_st_count_callee(auto fn, auto callee) {
  return xa_air_opt_st_count_callee_blks(
    xa_air_fn_blocks(fn),
    int64_t{0},
    al_len(xa_air_fn_blocks(fn)),
    callee,
    int64_t{0}
  );
}

/// Tail-recursive block loop backing xa-air-opt-st-count-op.
[[nodiscard]] AlVal xa_air_opt_st_count_op_blks(auto blocks, auto b, auto nb, auto opname, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_opt_st_count_op_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      opname,
      xa_air_opt_st_count_op_insts(insts, int64_t{0}, al_len(insts), opname, acc)
    );
  }
}

/// Self-test helper returning the first instruction matching an opcode name in a block.
[[nodiscard]] AlVal xa_air_opt_st_find_inst_op_loop(auto insts, auto i, auto n, auto opname) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    if (al_equal(al_str(xa_air_inst_op(ins)), opname)) {
      return ins;
    } else {
      return xa_air_opt_st_find_inst_op_loop(insts, al_fx_add(i, int64_t{1}), n, opname);
    }
  }
}

/// Self-test helper returning the first instruction matching an opcode across a function.
[[nodiscard]] AlVal xa_air_opt_st_find_inst(auto fn, auto opname) {
  return xa_air_opt_st_find_inst_blks(
    xa_air_fn_blocks(fn),
    int64_t{0},
    al_len(xa_air_fn_blocks(fn)),
    opname
  );
}

/// Tail-recursive block loop backing xa-air-opt-st-find-inst.
[[nodiscard]] AlVal xa_air_opt_st_find_inst_blks(auto blocks, auto b, auto nb, auto opname) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto r = xa_air_opt_st_find_inst_op_loop(insts, int64_t{0}, al_len(insts), opname);
    if (!al_is_null(r)) {
      return r;
    } else {
      return xa_air_opt_st_find_inst_blks(blocks, al_fx_add(b, int64_t{1}), nb, opname);
    }
  }
}

/// Self-test helper counting instructions in a block matching an opcode and (key . val) attribute.
[[nodiscard]] AlVal xa_air_opt_st_count_attr_insts(auto insts, auto i, auto n, auto opname, auto key, auto val, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ah = xa_air_v_get_attr(xa_air_inst_attrs(ins), key);
    const auto ok = (al_equal(al_str(xa_air_inst_op(ins)), opname) &&
      (!al_is_null(ah)) &&
      al_equal(al_tail(ah), val));
    return xa_air_opt_st_count_attr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      opname,
      key,
      val,
      al_if(al_truthy(ok), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Self-test helper counting instructions in a function matching an opcode and attribute value (e.g., tag0, alloc-batch-*).
[[nodiscard]] AlVal xa_air_opt_st_count_attr(auto fn, auto opname, auto key, auto val) {
  return xa_air_opt_st_count_attr_blks(
    xa_air_fn_blocks(fn),
    int64_t{0},
    al_len(xa_air_fn_blocks(fn)),
    opname,
    key,
    val,
    int64_t{0}
  );
}

/// Tail-recursive block loop backing xa-air-opt-st-count-attr.
[[nodiscard]] AlVal xa_air_opt_st_count_attr_blks(auto blocks, auto b, auto nb, auto opname, auto key, auto val, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_opt_st_count_attr_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      opname,
      key,
      val,
      xa_air_opt_st_count_attr_insts(insts, int64_t{0}, al_len(insts), opname, key, val, acc)
    );
  }
}

/// Self-test predicate checking whether a function contains an (h.const (i val)) matching a target integer.
[[nodiscard]] AlVal xa_air_opt_st_has_const_i_p(auto fn, auto val) {
  return xa_air_opt_st_has_const_blks(
    xa_air_fn_blocks(fn),
    int64_t{0},
    al_len(xa_air_fn_blocks(fn)),
    val
  );
}

/// Tail-recursive block loop backing xa-air-opt-st-has-const-i-p.
[[nodiscard]] AlVal xa_air_opt_st_has_const_blks(auto blocks, auto b, auto nb, auto val) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    if (al_truthy(xa_air_opt_st_has_const_insts(insts, int64_t{0}, al_len(insts), val))) {
      return true;
    } else {
      return xa_air_opt_st_has_const_blks(blocks, al_fx_add(b, int64_t{1}), nb, val);
    }
  }
}

/// Tail-recursive instruction scan checking for (h.const (i val)) inside a single block.
[[nodiscard]] AlVal xa_air_opt_st_has_const_insts(auto insts, auto i, auto n, auto val) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    if (al_equal(al_str(xa_air_inst_op(ins)), "h.const") &&
      al_is_pair(xa_air_inst_args(ins)) &&
      al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(ins))), al_sym("imm-i")) &&
      (xa_air_v_op_arg1(al_head(xa_air_inst_args(ins))) == val)) {
      return true;
    } else {
      return xa_air_opt_st_has_const_insts(insts, al_fx_add(i, int64_t{1}), n, val);
    }
  }
}

/// Self-test predicate verifying that every h.eq instruction in a block folded to (h.eq nil nil).
[[nodiscard]] AlVal xa_air_opt_st_all_heq_true_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    if (al_equal(al_str(xa_air_inst_op(ins)), "h.eq")) {
      if (al_equal(xa_air_inst_args(ins), al_list(al_list(al_sym("imm-nil")), al_list(al_sym("imm-nil"))))) {
        return xa_air_opt_st_all_heq_true_p(insts, al_fx_add(i, int64_t{1}), n);
      } else {
        return nullptr;
      }
    } else {
      return xa_air_opt_st_all_heq_true_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Self-test helper returning the target block name of a named block's `jump` terminator, or nil.
[[nodiscard]] AlVal xa_air_opt_st_jump_target(auto fn, auto bname) {
  const auto b = al_get(xa_air_fn_blkidx(fn), bname);
  if (al_is_null(b)) {
    return nullptr;
  } else {
    const auto term = xa_air_blk_term(al_vec_ref(xa_air_fn_blocks(fn), b));
    if ((!al_is_null(term)) &&
      al_equal(al_str(xa_air_term_op(term)), "jump") &&
      al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(term))), al_sym("blk-ref"))) {
      return xa_air_v_op_arg1(al_head(xa_air_term_args(term)));
    } else {
      return nullptr;
    }
  }
}

/// Checks that a threaded false edge reaches its final target after the second AIR-H pass prunes the empty intermediary.
// local
[[nodiscard]] AlVal xa_air_opt_st_false_edge_bypassed_p(auto fn, auto from, auto bypassed, auto target) {
  if (al_is_null(fn)) {
    return nullptr;
  } else {
    const auto idx = xa_air_fn_blkidx(fn);
    const auto b = al_get(idx, from);
    return al_and(
      (!al_is_null(b)),
      [&]() -> AlVal {
        return al_and(
          (!(al_has(idx, bypassed))),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto term = xa_air_blk_term(al_vec_ref(xa_air_fn_blocks(fn), b));
              return al_and(
                al_equal(xa_air_term_op(term), "br"),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto edge = al_nth(int64_t{2}, xa_air_term_args(term));
                    return (al_eq(xa_air_v_op_tag(edge), al_sym("blk-ref")) &&
                      al_equal(xa_air_v_op_arg1(edge), target));
                  }();
                }
              );
            }();
          }
        );
      }
    );
  }
}

/// Self-test: tagged constants beyond +-2^57 only prove tag 0, raw words beyond the fixnum range give nothing, and
/// tag extraction and masking stay BigInt-safe.
[[nodiscard]] AlVal xa_air_opt_st_jt_bigint_p() {
  return (al_equal(xa_air_opt_jt_imm_info(al_list(al_sym("imm-i"), int64_t{144115188075855872LL}), nullptr), al_cons(true, int64_t{0})) &&
    al_equal(xa_air_opt_jt_imm_info(
      al_list(al_sym("imm-i"), int64_t{-144115188075855872LL}),
      nullptr
    ), al_cons(al_sym("b"), int64_t{-1152921504606846976LL})) &&
    al_is_null(xa_air_opt_jt_imm_info(al_list(al_sym("imm-i"), int64_t{1152921504606846976LL}), true)) &&
    (xa_air_opt_jt_low3(int64_t{-9223372036854775807LL}) == int64_t{1}) &&
    al_equal(xa_air_opt_jt_and_info(
      al_cons(al_sym("b"), int64_t{9223372036854775807LL}),
      al_cons(al_sym("b"), int64_t{7})
    ), al_cons(al_sym("b"), int64_t{7})) &&
    al_is_null(xa_air_opt_jt_and_info(
      al_cons(al_sym("b"), int64_t{9223372036854775807LL}),
      al_cons(al_sym("b"), int64_t{12})
    )));
}

/// Self-test: `l.fix.word` clears the low three bits of an exact word and proves tag 0 otherwise.
[[nodiscard]] AlVal xa_air_opt_st_jt_fix_word_p() {
  const auto cst = al_cons(AlMap{}, AlMap{});
  return (al_equal(xa_air_opt_jt_eval_op(
      "l.fix.word",
      al_list(al_list(al_sym("imm-i"), int64_t{7})),
      nullptr,
      cst,
      "val",
      nullptr
    ), al_cons(al_sym("b"), int64_t{0})) &&
    al_equal(xa_air_opt_jt_eval_op(
      "l.fix.word",
      al_list(al_list(al_sym("imm-i"), int64_t{13})),
      nullptr,
      cst,
      "val",
      nullptr
    ), al_cons(al_sym("b"), int64_t{8})) &&
    al_equal(xa_air_opt_jt_eval_op(
      "l.fix.word",
      al_list(al_list(al_sym("var"), "w")),
      al_list(al_cons("w", al_cons(true, int64_t{5}))),
      cst,
      "val",
      "i64"
    ), al_cons(true, int64_t{0})));
}

/// Self-test: raw arithmetic and ordered comparisons fold only at i64, never at a narrower wrapping width.
[[nodiscard]] AlVal xa_air_opt_st_jt_narrow_p() {
  const auto cst = al_cons(AlMap{}, AlMap{});
  const auto big = al_list(
    al_list(al_sym("imm-i"), int64_t{2147483647}),
    al_list(al_sym("imm-i"), int64_t{1})
  );
  const auto cmp = al_list(
    al_list(al_sym("imm-i"), int64_t{2147483648LL}),
    al_list(al_sym("imm-i"), int64_t{0})
  );
  return (al_is_null(xa_air_opt_jt_eval_op("l.add", big, nullptr, cst, "i32", "i32")) &&
    al_equal(xa_air_opt_jt_eval_op("l.add", big, nullptr, cst, "i64", "i64"), al_cons(al_sym("b"), int64_t{2147483648LL})) &&
    al_is_null(xa_air_opt_jt_eval_op("l.lt", cmp, nullptr, cst, "b1", "i32")) &&
    al_equal(xa_air_opt_jt_eval_op("l.lt", cmp, nullptr, cst, "b1", "i64"), al_cons(al_sym("b"), int64_t{0})) &&
    al_is_null(xa_air_opt_jt_eval_op("l.eq", cmp, nullptr, cst, "b1", "i8")));
}

/// Builds the test-chain blocks of the wide-join self-test: block t<i> compares x with i and on a match jumps to the
/// join with y, else falls through to t<i+1>; the last block passes nil, the only edge the join's null test decides.
[[nodiscard]] AlVal xa_air_opt_st_wide_blks(int64_t i, int64_t n, auto acc) {
  if (i > n) {
    return acc;
  } else {
    const auto si = al_str(i);
    const auto line = al_if((i == n), [&]() { return al_cat("    (block t", si, " ()\n      (= (nv val) (h.const nil))\n      (jump (j nv)))\n"); }, [&]() { return al_cat("    (block t", si, " ()\n      (= (k", si, " val) (h.const (i ", si, ")))\n      (= (c", si, " b1) (h.eq x k", si, "))\n      (br c", si, " (j y) t", al_str(al_fx_add(i, int64_t{1})), "))\n"); });
    return xa_air_opt_st_wide_blks(al_fx_add(i, int64_t{1}), n, al_cat(acc, line));
  }
}

/// Self-test helper running the jump-threading dominance check for bypassing join `bn` toward `sn` (other successor
/// `on`, names used in block `un`) over a parsed function's own CFG; returns (ok . fuel-left).
[[nodiscard]] AlVal xa_air_opt_st_jt_dom(auto fn, auto bn, auto on, auto sn, auto un, int64_t fuel) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto rr = xa_air_opt_blks_rpo_opt(blocks, blkidx, nullptr);
  const auto pm = xa_air_opt_gvn_preds_opt(al_head(rr), blocks, blkidx, AlMap{}, true);
  const auto idom = xa_air_opt_jt_idom(al_head(rr), pm, al_tail(rr), AlMap{}, int64_t{6});
  return al_cons(al_and(
    (!al_is_null(idom)),
    [&]() -> AlVal {
      return xa_air_opt_jt_dom_ok_p(
        al_get(blkidx, bn),
        al_get(blkidx, on),
        al_get(blkidx, sn),
        al_list(al_get(blkidx, un)),
        al_cons(idom, pm)
      );
    }
  ), fuel);
}

/// Self-test: a join fed by a 600-deep test chain threads its decided nil edge (the unused entry test only makes the
/// function big enough for GVN), and the dominance check behind that bypass walks only the other successor's own region
/// (no fuel spent) instead of the whole dominator chain.
[[nodiscard]] AlVal xa_air_opt_st_jt_wide_join_p() {
  const auto n = int64_t{600};
  const auto src = al_cat("(air-module jt_wide\n  (func w ((x val) (y val)) -> (val)\n    (attrs (effects trap))\n", "    (block entry ((x val) (y val))\n      (= (q b1) (h.is (kind fix) x))\n      (jump t0))\n", xa_air_opt_st_wide_blks(int64_t{0}, n, ""), "    (block j ((v val))\n      (= (z b1) (h.null? v))\n      (br z none some))\n", "    (block none ()\n      (= (e val) (h.const (i 0)))\n      (ret e))\n", "    (block some () (ret v))))\n");
  const auto pr = xa_air_parse_str(src);
  const auto fn0 = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(pr), "w"); });
  const auto dr = al_if(al_is_null(fn0), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_jt_dom(fn0, "j", "some", "none", "some", int64_t{100}); });
  const auto or1 = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return pr; }, [&]() { return xa_air_opt_h_mod(al_tail(pr)); });
  const auto fn = al_if(al_truthy(xa_air_err_p(or1)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(or1), "w"); });
  return al_and(
    al_is_pair(dr),
    [&]() -> AlVal {
      return al_and(
        al_eq(al_head(dr), true),
        [&]() -> AlVal {
          return al_and(
            (al_tail(dr) == int64_t{100}),
            [&]() -> AlVal {
              return xa_air_opt_st_false_edge_bypassed_p(
                fn,
                al_cat("t", al_str(al_fx_sub(n, int64_t{1}))),
                al_cat("t", al_str(n)),
                "none"
              );
            }
          );
        }
      );
    }
  );
}

/// Self-test: a decided edge is not threaded past a join whose parameter is used where the other successor's path
/// merges with the taken one, and a use behind a diamond inside the other successor's region still threads.
[[nodiscard]] AlVal xa_air_opt_st_jt_merge_use_p() {
  const auto src = al_cat("(air-module jt_merge\n", "  (func m ((x val) (y val)) -> (val)\n", "    (attrs (effects read trap))\n", "    (block entry ((x val) (y val))\n", "      (= (c0 b1) (h.is (kind pair) x))\n", "      (br c0 isp notp))\n", "    (block isp ()\n      (= (hd val) (h.car x))\n      (jump (join hd)))\n", "    (block notp ()\n      (= (nv val) (h.const nil))\n      (jump (join nv)))\n", "    (block join ((v val))\n      (= (z b1) (h.null? v))\n      (br z empty full))\n", "    (block empty () (= (e0 val) (h.const (i 1))) (jump (tail e0)))\n", "    (block full () (= (e1 val) (h.const (i 2))) (jump (tail e1)))\n", "    (block tail ((k val)) (ret v)))\n", "  (func d ((x val) (y val)) -> (val)\n", "    (attrs (effects read trap))\n", "    (block entry ((x val) (y val))\n", "      (= (c0 b1) (h.is (kind pair) x))\n", "      (br c0 isp notp))\n", "    (block isp ()\n      (= (hd val) (h.car x))\n      (jump (join hd)))\n", "    (block notp ()\n      (= (nv val) (h.const nil))\n      (jump (join nv)))\n", "    (block join ((v val))\n      (= (z b1) (h.null? v))\n      (br z empty full))\n", "    (block empty ()\n      (= (e val) (h.const (i 0)))\n      (ret e))\n", "    (block full ()\n      (= (c1 b1) (h.is (kind fix) y))\n      (br c1 fa fb))\n", "    (block fa () (= (a0 val) (h.const (i 1))) (jump (fj a0)))\n", "    (block fb () (= (b0 val) (h.const (i 2))) (jump (fj b0)))\n", "    (block fj ((k val)) (ret v))))\n");
  const auto pr = xa_air_parse_str(src);
  const auto m0 = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(pr), "m"); });
  const auto d0 = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(pr), "d"); });
  const auto mr = al_if(al_is_null(m0), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_jt_dom(m0, "join", "full", "empty", "tail", int64_t{100}); });
  const auto dr = al_if(al_is_null(d0), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_jt_dom(d0, "join", "full", "empty", "fj", int64_t{100}); });
  const auto or1 = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return pr; }, [&]() { return xa_air_opt_h_mod(al_tail(pr)); });
  const auto vr = al_if(al_truthy(xa_air_err_p(or1)), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod(al_tail(or1)); });
  const auto m1 = al_if(al_truthy(xa_air_err_p(or1)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(or1), "m"); });
  const auto d1 = al_if(al_truthy(xa_air_err_p(or1)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(or1), "d"); });
  return al_and(
    al_is_pair(mr),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_head(mr)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(dr),
            [&]() -> AlVal {
              return al_and(
                al_eq(al_head(dr), true),
                [&]() -> AlVal {
                  return al_and(
                    (!al_is_null(al_head(vr))),
                    [&]() -> AlVal {
                      return al_and(
                        (!al_is_null(m1)),
                        [&]() -> AlVal {
                          return al_and(
                            (!al_is_null(d1)),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(xa_air_opt_st_jump_target(m1, "notp"), "join"),
                                [&]() -> AlVal {
                                  return xa_air_opt_st_false_edge_bypassed_p(d1, "entry", "notp", "empty");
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

/// Self-test: after jump threading leaves a join with one predecessor, the second fact round folds the type tests on
/// its parameter, so AIR-L carries no header load on the now statically known pair for the verifier to reject.
[[nodiscard]] AlVal xa_air_opt_st_refold_e2e_p() {
  const auto h0 = xa_air_lower_str(
    "opt_refold",
    al_cat("(def rf (x) (let ((v (if x nil (cons x x)))) (if (null v) 0 (list (i64-vecp v) (mapp v) (pairp v)))))", " (rf 1)")
  );
  const auto h1 = al_if(al_truthy(xa_air_err_p(h0)), [&]() { return h0; }, [&]() { return xa_air_opt_h_mod(al_tail(h0)); });
  const auto hv = al_if(al_truthy(xa_air_err_p(h1)), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod(al_tail(h1)); });
  const auto l0 = al_if(al_truthy(xa_air_err_p(h1)), [&]() { return h1; }, [&]() { return xa_air_h2l_mod(al_tail(h1)); });
  const auto l1 = al_if(al_truthy(xa_air_err_p(l0)), [&]() { return l0; }, [&]() { return xa_air_opt_l_mod(al_tail(l0)); });
  const auto lv = al_if(al_truthy(xa_air_err_p(l1)), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod(al_tail(l1)); });
  const auto fn = al_if(al_truthy(xa_air_err_p(h1)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(h1), "rf"); });
  return ((!al_is_null(al_head(hv))) &&
    (!al_is_null(al_head(lv))) &&
    (!al_is_null(fn)) &&
    (xa_air_opt_st_count_op(fn, "h.is") == int64_t{0}));
}

/// Self-test helper: lowers `src` to AIR-H, optimizes it, and reports whether AIR-H and the optimized AIR-L both
/// verify and function `fname` keeps no h.is type test.
[[nodiscard]] AlVal xa_air_opt_st_src_folds_p(auto mod_name, auto src, auto fname) {
  const auto h0 = xa_air_lower_str(mod_name, src);
  const auto h1 = al_if(al_truthy(xa_air_err_p(h0)), [&]() { return h0; }, [&]() { return xa_air_opt_h_mod(al_tail(h0)); });
  const auto hv = al_if(al_truthy(xa_air_err_p(h1)), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod(al_tail(h1)); });
  const auto l0 = al_if(al_truthy(xa_air_err_p(h1)), [&]() { return h1; }, [&]() { return xa_air_h2l_mod(al_tail(h1)); });
  const auto l1 = al_if(al_truthy(xa_air_err_p(l0)), [&]() { return l0; }, [&]() { return xa_air_opt_l_mod(al_tail(l0)); });
  const auto lv = al_if(al_truthy(xa_air_err_p(l1)), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod(al_tail(l1)); });
  const auto fn = al_if(al_truthy(xa_air_err_p(h1)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(h1), fname); });
  return ((!al_is_null(al_head(hv))) &&
    (!al_is_null(al_head(lv))) &&
    (!al_is_null(fn)) &&
    (xa_air_opt_st_count_op(fn, "h.is") == int64_t{0}));
}

/// Builds stages `i`..`n` of a refold cascade: stage i joins y with (cons v<i-1> z) on (i64-vecp v<i-1>), so its join
/// keeps a single live predecessor only once the previous stage's test folds.
[[nodiscard]] AlVal xa_air_opt_st_cascade_lets(int64_t i, int64_t n, auto acc) {
  if (i > n) {
    return acc;
  } else {
    const auto pv = al_cat("v", al_str(al_fx_sub(i, int64_t{1})));
    return xa_air_opt_st_cascade_lets(
      al_fx_add(i, int64_t{1}),
      n,
      al_cat(acc, " (let ((v", al_str(i), " (if (i64-vecp ", pv, ") y (cons ", pv, " z))))")
    );
  }
}

/// Appends `k` copies of `s` to `acc` (the closing parentheses of a generated cascade).
[[nodiscard]] AlVal xa_air_opt_st_repeat_str(auto s, int64_t k, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xa_air_opt_st_repeat_str(s, al_fx_sub(k, int64_t{1}), al_cat(acc, s));
  }
}

/// Source of an `n`-stage refold cascade function `casc` (threading the nil edge of v0 starts it).
[[nodiscard]] AlVal xa_air_opt_st_cascade_src(int64_t n) {
  const auto vn = al_cat("v", al_str(n));
  return al_cat("(def casc (x y z) (let ((v0 (if x nil (cons x x)))) (if (null v0) 0", xa_air_opt_st_cascade_lets(int64_t{1}, n, ""), " (if (i64-vecp ", vn, ") 1 (if (pairp ", vn, ") (car ", vn, ") 3))", xa_air_opt_st_repeat_str(")", n, ""), "))) (casc nil 1 2)");
}

/// Self-test (rev-2 R21 HIGH-1): joins left with one predecessor in a cascade (the second only once the first one's
/// type test folds and its dead arm goes) fold every type test, for the two-stage reproducer and a 24-stage chain, so
/// AIR-L verifies instead of rejecting a header load on a statically known pair.
[[nodiscard]] AlVal xa_air_opt_st_refold_cascade_p() {
  return al_and(
    xa_air_opt_st_src_folds_p(
      "opt_refold2",
      al_cat("(def worker (x y z) (let ((v1 (if x nil (cons x x)))) (if (null v1) 0", " (let ((v2 (if (i64-vecp v1) y (cons v1 z)))) (if (i64-vecp v2) 1 (if (pairp v2) (car v2) 3))))))", " (worker nil 1 2)"),
      "worker"
    ),
    [&]() -> AlVal {
      return xa_air_opt_st_src_folds_p(
        "opt_refold24",
        xa_air_opt_st_cascade_src(int64_t{24}),
        "casc"
      );
    }
  );
}

/// Self-test: one fact pass folds a type test that only a dead edge kept open. Entry's test on the pair `p` folds
/// false, so join `j` takes `v` only from `b` and folds its own test in the same pass, the two-block dead arm `a`/`a2`
/// included; `j`'s check on `z` is elided to `z` itself, not to b's check result (which does not dominate `j` while
/// `a2` still enters it), so the pass output verifies. In `g` the first test stays open and nothing folds.
[[nodiscard]] AlVal xa_air_opt_st_facts_dead_edge_p() {
  const auto src = al_cat("(air-module dedge\n", "  (func f ((x val) (y val) (z val)) -> (val)\n", "    (attrs (effects read alloc move hp trap))\n", "    (block entry ((x val) (y val) (z val))\n", "      (= (p val) (h.cons x y))\n", "      (= (c1 b1) (h.is (kind i64-vec) p))\n", "      (br c1 a b))\n", "    (block a () (jump a2))\n", "    (block a2 () (jump (j y)))\n", "    (block b ()\n", "      (= (k val) (h.check (kind pair) z))\n", "      (= (q val) (h.cons p k))\n", "      (jump (j q)))\n", "    (block j ((v val))\n", "      (= (k2 val) (h.check (kind pair) z))\n", "      (= (c2 b1) (h.is (kind i64-vec) v))\n", "      (br c2 t2 f2))\n", "    (block t2 () (ret k2))\n", "    (block f2 () (ret v)))\n", "  (func g ((x val) (y val) (z val)) -> (val)\n", "    (attrs (effects read alloc move hp trap))\n", "    (block entry ((x val) (y val) (z val))\n", "      (= (c1 b1) (h.is (kind i64-vec) x))\n", "      (br c1 a b))\n", "    (block a () (jump (j y)))\n", "    (block b ()\n", "      (= (q val) (h.cons x z))\n", "      (jump (j q)))\n", "    (block j ((v val))\n", "      (= (c2 b1) (h.is (kind i64-vec) v))\n", "      (br c2 t2 f2))\n", "    (block t2 () (ret y))\n", "    (block f2 () (ret v))))\n");
  const auto pr = xa_air_parse_str(src);
  const auto m0 = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return nullptr; }, [&]() { return al_tail(pr); });
  const auto f0 = al_if(al_is_null(m0), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m0, "f"); });
  const auto g0 = al_if(al_is_null(m0), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m0, "g"); });
  const auto f1 = al_if(al_is_null(f0), [&]() { return nullptr; }, [&]() { return xa_air_opt_h_facts(f0); });
  const auto g1 = al_if(al_is_null(g0), [&]() { return nullptr; }, [&]() { return xa_air_opt_h_facts(g0); });
  const auto vr = [&]() -> AlVal {
    if (al_is_null(f1) || al_is_null(g1)) {
      return al_list(nullptr, nullptr);
    } else {
      return xa_air_verify_mod(
        xa_air_mk_mod(
          xa_air_mod_name(m0),
          xa_air_mod_data(m0),
          al_list(f1, g1),
          xa_air_mod_attrs(m0)
        )
      );
    }
  }();
  return ((!al_is_null(al_head(vr))) &&
    (xa_air_opt_st_count_op(f1, "h.is") == int64_t{0}) &&
    (xa_air_opt_st_count_op(f1, "h.check") == int64_t{1}) &&
    (xa_air_opt_st_count_op(g1, "h.is") == int64_t{2}));
}

/// Self-test: refold repeats its round while one folds a branch. The entry branch on `(h.eq k1 k2)` of two distinct
/// constants is left to cfold (the fact pass only folds `cp`), and only the round after that fold sees join `j` with
/// one predecessor and folds its test on the pair `p`; a single round left that h.is for the AIR-L verifier.
[[nodiscard]] AlVal xa_air_opt_st_refold_repeat_p() {
  const auto src = al_cat("(air-module rrep\n", "  (func g ((x val) (y val)) -> (val)\n", "    (attrs (effects read alloc move hp trap))\n", "    (block entry ((x val) (y val))\n", "      (= (p val) (h.cons x y))\n", "      (= (cp b1) (h.is (kind pair) p))\n", "      (= (k1 val) (h.const (i 1)))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c b1) (h.eq k1 k2))\n", "      (br c a b))\n", "    (block a () (jump (j y)))\n", "    (block b () (jump (j p)))\n", "    (block j ((v val))\n", "      (= (c2 b1) (h.is (kind i64-vec) v))\n", "      (br c2 t2 f2))\n", "    (block t2 () (ret y))\n", "    (block f2 () (ret v))))\n");
  const auto pr = xa_air_parse_str(src);
  const auto m0 = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return nullptr; }, [&]() { return al_tail(pr); });
  const auto f0 = al_if(al_is_null(m0), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m0, "g"); });
  const auto rf = al_if(al_is_null(f0), [&]() { return nullptr; }, [&]() { return xa_air_opt_h_refold(xa_air_fn_blocks(f0), xa_air_fn_blkidx(f0)); });
  const auto f1 = al_if(al_is_pair(rf), [&]() { return xa_air_opt_rebuild_fn(f0, al_head(rf)); }, [&]() { return nullptr; });
  const auto vr = [&]() -> AlVal {
    if (al_is_null(f1)) {
      return al_list(nullptr, nullptr);
    } else {
      return xa_air_verify_mod(
        xa_air_mk_mod(
          xa_air_mod_name(m0),
          xa_air_mod_data(m0),
          al_list(f1),
          xa_air_mod_attrs(m0)
        )
      );
    }
  }();
  return (al_is_pair(rf) &&
    al_eq(al_tail(rf), true) &&
    (!al_is_null(al_head(vr))) &&
    (xa_air_opt_st_count_op(f1, "h.is") == int64_t{0}) &&
    al_is_null(al_get(xa_air_fn_blkidx(f1), "a")));
}

/// Self-test (rev-2 R21 CRIT-1): a decided edge is not threaded past a join whose other successor is the entry block,
/// here the target of a self-TCO jump from the join. The call enters it with no CFG edge, so it dominates the taken
/// successor and every use, and threading `notp` to `s` would leave u's use of `v` undominated.
[[nodiscard]] AlVal xa_air_opt_st_jt_entry_other_p() {
  const auto src = al_cat("(air-module ce1\n", "  (func bad_entry ((x val) (y val)) -> (val)\n", "    (attrs (effects read trap div))\n", "    (block entry ((x val) (y val)) (= (c0 b1) (h.is (kind pair) x)) (br c0 isp notp))\n", "    (block isp () (= (hd val) (h.car x)) (jump (join hd)))\n", "    (block notp () (= (nv val) (h.const nil)) (jump (join nv)))\n", "    (block join ((v val)) (= (k val) (h.car v)) (= (z b1) (h.null? v)) (br z s (entry v y)))\n", "    (block s () (= (t0 val) (h.const (i 1))) (jump u))\n", "    (block u () (ret k))))\n");
  const auto pr = xa_air_parse_str(src);
  const auto v0 = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod(al_tail(pr)); });
  const auto f0 = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(pr), "bad_entry"); });
  const auto dr = al_if(al_is_null(f0), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_jt_dom(f0, "join", "entry", "s", "u", int64_t{100}); });
  const auto or1 = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return pr; }, [&]() { return xa_air_opt_h_mod(al_tail(pr)); });
  const auto v1 = al_if(al_truthy(xa_air_err_p(or1)), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod(al_tail(or1)); });
  const auto f1 = al_if(al_truthy(xa_air_err_p(or1)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(or1), "bad_entry"); });
  return ((!al_is_null(al_head(v0))) &&
    al_is_pair(dr) &&
    al_is_null(al_head(dr)) &&
    (!al_is_null(al_head(v1))) &&
    (!al_is_null(f1)) &&
    al_equal(xa_air_opt_st_jump_target(f1, "notp"), "join"));
}

/// Converts a self-test boolean assertion into nil on pass or the check's name string on failure.
[[nodiscard]] AlVal xa_air_opt_st_check(auto ok, auto name) {
  if (al_truthy(ok)) {
    return nullptr;
  } else {
    return name;
  }
}

/// Builds the body of an n-block trivial parameter chain to verify path-compressed subst resolution > 64 hops.
[[nodiscard]] AlVal xa_air_opt_st_chain_blks(auto i, auto n, auto acc) {
  if (i > n) {
    return acc;
  } else {
    const auto si = al_str(i);
    const auto sn = al_str(al_fx_add(i, int64_t{1}));
    const auto line = al_if((i == n), [&]() { return al_cat("    (block b", si, " ((p", si, " i64)) (ret p", si, ")))\n"); }, [&]() { return al_cat("    (block b", si, " ((p", si, " i64)) (jump (b", sn, " p", si, ")))\n"); });
    return xa_air_opt_st_chain_blks(al_fx_add(i, int64_t{1}), n, al_cat(acc, line));
  }
}

/// Verifies that a 68-block trivial block-param chain collapses to 1 block and passes AIR verification.
[[nodiscard]] AlVal xa_air_opt_st_long_chain_p() {
  const auto src = al_cat("(air-module chain68\n  (func f ((x i64)) -> (i64)\n", "    (block entry ((x i64)) (jump (b1 x)))\n", xa_air_opt_st_chain_blks(int64_t{1}, int64_t{68}, ""), ")\n");
  const auto pr = xa_air_parse_str(src);
  const auto or1 = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return pr; }, [&]() { return xa_air_opt_l_mod(al_tail(pr)); });
  const auto vr = al_if(al_truthy(xa_air_err_p(or1)), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod(al_tail(or1)); });
  const auto fn = al_if(al_truthy(xa_air_err_p(or1)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(or1), "f"); });
  return ((!al_is_null(al_head(vr))) &&
    (!al_is_null(fn)) &&
    (al_len(xa_air_fn_blocks(fn)) == int64_t{1}));
}

/// Exercises M4b static closure dispatch, scalar tail truncation, and dynamic-call fallbacks.
[[nodiscard]] AlVal xa_air_opt_st_call_specialization_p() {
  const auto r = xa_air_lower_str(
    "call-test",
    al_cat("(def s (x) (+ 1 (funcall (lambda (a) (fx+ a 2)) x)))\n", "(def tt (x) -> any (let ((f (lambda (a) (fx+ a 2)))) (funcall f x)))\n", "(def gg (x) -> i64 (funcall (lambda (a) (fx+ a 2)) x))\n", "(def cap (x) (funcall (lambda (a) (fx+ a x)) 1))\n", "(def bad (x) (funcall (lambda (a) (fx+ a 2)) x x))\n", "(def mv (x) (bind (a b c) (funcall (lambda (a) (values a 2)) x) (list a b c)))\n", "(def keep (x) (let ((f (lambda (a) (fx+ a 2)))) (list (funcall f x) f)))\n")
  );
  const auto fs = al_if(al_truthy(xa_air_err_p(r)), [&]() { return nullptr; }, [&]() { return xa_air_mod_funcs(al_tail(r)); });
  const auto f1 = xa_air_opt_h_known_clo_local(fs);
  const auto m = xa_air_mk_mod("call-test", nullptr, f1, nullptr);
  const auto s = xa_air_opt_st_find_fn(m, "s");
  const auto tt = xa_air_opt_st_find_fn(m, "tt");
  const auto gg = xa_air_opt_st_find_fn(m, "gg");
  const auto cap = xa_air_opt_st_find_fn(m, "cap");
  const auto bad = xa_air_opt_st_find_fn(m, "bad");
  const auto mv = xa_air_opt_st_find_fn(m, "mv");
  const auto keep = xa_air_opt_st_find_fn(m, "keep");
  return al_and(
    s,
    [&]() -> AlVal {
      return al_and(
        tt,
        [&]() -> AlVal {
          return al_and(
            gg,
            [&]() -> AlVal {
              return al_and(
                cap,
                [&]() -> AlVal {
                  return al_and(
                    bad,
                    [&]() -> AlVal {
                      return al_and(
                        mv,
                        [&]() -> AlVal {
                          return al_and(
                            keep,
                            [&]() -> AlVal {
                              return ((xa_air_opt_st_count_op(s, "call") == int64_t{1}) &&
                                (xa_air_opt_st_count_op(s, "h.clo.new") == int64_t{0}) &&
                                al_equal(xa_air_term_op(xa_air_blk_term(al_at_c<0>(xa_air_fn_blocks(tt)))), "tailcall") &&
                                al_is_null(xa_air_term_attrs(xa_air_blk_term(al_at_c<0>(xa_air_fn_blocks(tt))))) &&
                                al_equal(xa_air_term_attrs(xa_air_blk_term(al_at_c<0>(xa_air_fn_blocks(gg)))), sexp(sexp("ret-guard", "fix"))) &&
                                (xa_air_opt_st_count_op(cap, "h.clo.new") == int64_t{1}) &&
                                (xa_air_opt_st_count_op(bad, "h.clo.new") == int64_t{1}) &&
                                (xa_air_opt_st_count_op(mv, "h.clo.new") == int64_t{1}) &&
                                (xa_air_opt_st_count_op(keep, "h.clo.new") == int64_t{1}));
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

/// Checks that DCE preserves untouched vectors and copies a retained suffix in order after a deletion.
[[nodiscard]] AlVal xa_air_opt_st_dce_vector_p() {
  const auto keep1 = xa_air_mk_inst(
    sexp(sexp("v1", "i64")),
    "l.add",
    sexp(sexp(al_sym("imm-i"), int64_t{1}), sexp(al_sym("imm-i"), int64_t{2})),
    nullptr,
    nullptr,
    nullptr
  );
  const auto dead = xa_air_mk_inst(
    sexp(sexp("v2", "i64")),
    "l.add",
    sexp(sexp(al_sym("imm-i"), int64_t{3}), sexp(al_sym("imm-i"), int64_t{4})),
    nullptr,
    nullptr,
    nullptr
  );
  const auto keep2 = xa_air_mk_inst(
    sexp(sexp("v3", "i64")),
    "l.add",
    sexp(sexp(al_sym("imm-i"), int64_t{5}), sexp(al_sym("imm-i"), int64_t{6})),
    nullptr,
    nullptr,
    nullptr
  );
  const auto keep3 = xa_air_mk_inst(
    sexp(sexp("v4", "i64")),
    "l.add",
    sexp(sexp(al_sym("imm-i"), int64_t{7}), sexp(al_sym("imm-i"), int64_t{8})),
    nullptr,
    nullptr,
    nullptr
  );
  const auto insts = std::vector<AlVal>{keep1, dead, keep2, keep3};
  const auto uses = AlMap{{"v1", int64_t{1}}, {"v3", int64_t{1}}, {"v4", int64_t{1}}};
  const auto filtered = xa_air_opt_dce_filter_rev(insts, int64_t{3}, uses, nullptr, nullptr);
  const auto kept = xa_air_opt_dce_filter_rev(
    insts,
    int64_t{3},
    al_put(uses, "v2", int64_t{1}),
    nullptr,
    nullptr
  );
  return (al_equal(al_head(filtered), std::vector<AlVal>{keep1, keep2, keep3}) &&
    al_eq(al_head(kept), insts) &&
    al_is_null(al_nth(int64_t{2}, kept)));
}

/// Check every current shortcut member against the authoritative effects/flags, not the optimized path itself.
[[nodiscard]] AlVal xa_air_opt_st_shortcuts_p(auto ops) {
  if (al_is_null(ops)) {
    return true;
  } else {
    const auto op = al_head(ops);
    const auto info = xa_air_op_info(op);
    const auto pure = xa_air_opt_dce_pure_fast_p(op);
    return al_and(
      (!al_is_null(info)),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_gvn_nonbarrier_fast_p(op),
          [&]() -> AlVal {
            return al_and(
              (!(al_truthy(xa_air_opt_gvn_barrier_p(op, sexp(al_sym("test-metadata")))))),
              [&]() -> AlVal {
                return al_and(
                  ((!al_truthy(pure)) ||
                    ((al_nth(int64_t{4}, info) == int64_t{0}) &&
                      (al_nth(int64_t{5}, info) == int64_t{0}) &&
                      (!al_truthy(xa_air_opt_protected_op_p(op))))),
                  [&]() -> AlVal {
                    return xa_air_opt_st_shortcuts_p(al_tail(ops));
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

/// Ensure shortcut opcodes keep their metadata contracts, including purity for the DCE subset.
[[nodiscard]] AlVal xa_air_opt_st_op_shortcuts_p() {
  return xa_air_opt_st_shortcuts_p(
    sexp(
      "h.const",
      "h.car",
      "h.cdr",
      "h.eq",
      "h.fx.add",
      "h.fx.sub",
      "h.fx.mul",
      "h.fx.and",
      "h.fx.or",
      "h.fx.xor",
      "h.fx.shl",
      "h.fx.shr",
      "h.fx.eq",
      "h.fx.lt",
      "h.fx.gt",
      "h.fx.le",
      "h.fx.ge",
      "h.is",
      "h.null?",
      "h.refine",
      "h.str.len",
      "h.str.byte",
      "h.vec.len",
      "h.vec.ref",
      "l.add",
      "l.and",
      "l.add.ovf",
      "l.eq",
      "l.fix.word",
      "l.fadd",
      "l.fsub",
      "l.fmul",
      "l.fdiv",
      "l.fsqrt",
      "l.ffloor",
      "l.fceil",
      "l.ftrunc",
      "l.fma",
      "l.fcmp",
      "l.gt",
      "l.ge",
      "l.load",
      "l.loadx",
      "l.load.imm",
      "l.lt",
      "l.le",
      "l.mul",
      "l.mul.ovf",
      "l.ne",
      "l.neg",
      "l.not",
      "l.or",
      "l.sub",
      "l.sub.ovf",
      "l.shl",
      "l.shr",
      "l.sar",
      "l.select",
      "l.sext",
      "l.tag",
      "l.tc.load",
      "l.ult",
      "l.ule",
      "l.ugt",
      "l.uge",
      "l.val.bits",
      "l.xor",
      "l.zext"
    )
  );
}

/// Exercise GVN's own branch fold, not the later jump threader, on both edges and at their merge.
[[nodiscard]] AlVal xa_air_opt_st_gvn_precomputed_complement_p() {
  const auto lt = "h.fxcmp.lt:vi:x:0";
  const auto ge = "h.fxcmp.ge:vi:x:0";
  const auto av = xa_air_opt_pmap_add(
    xa_air_opt_pmap_add(xa_air_opt_pmap_empty(), lt, sexp("lt", "b1", nullptr)),
    ge,
    sexp("ge", "b1", nullptr)
  );
  const auto state = al_cons(av, al_list(lt, "taken", "untaken"));
  const auto tests = AlMap{{"lt", lt}, {"ge", ge}};
  const auto term = xa_air_mk_term(
    "br",
    sexp(
      sexp(al_sym("var"), "ge"),
      sexp(al_sym("blk-ref"), "yes", sexp(sexp(al_sym("var"), "x"))),
      sexp(al_sym("blk-ref"), "no", sexp(sexp(al_sym("var"), "y")))
    ),
    nullptr,
    nullptr
  );
  const auto yes = xa_air_opt_gvn_in_edge(state, "untaken");
  const auto no = xa_air_opt_gvn_in_edge(state, "taken");
  const auto jyes = xa_air_opt_gvn_term(term, yes, tests);
  const auto jno = xa_air_opt_gvn_term(term, no, tests);
  return (al_equal(xa_air_term_op(jyes), "jump") &&
    al_equal(xa_air_term_args(jyes), sexp(sexp(al_sym("blk-ref"), "yes", sexp(sexp(al_sym("var"), "x"))))) &&
    al_equal(xa_air_term_op(jno), "jump") &&
    al_equal(xa_air_term_args(jno), sexp(sexp(al_sym("blk-ref"), "no", sexp(sexp(al_sym("var"), "y"))))) &&
    al_eq(term, xa_air_opt_gvn_term(term, xa_air_opt_pmap_inter(yes, no), tests)));
}

/// Verify that two successive fusions keep all three joins' edge values in SSA order.
[[nodiscard]] AlVal xa_air_opt_st_fd_chain_p() {
  const auto src = al_cat("(air-module fd_chain\n", "  (func f ((test b1) (x i64) (y i64)) -> (i64)\n", "    (block entry ((test b1) (x i64) (y i64)) (br test h1 c1))\n", "    (block h1 () (jump j1 x))\n", "    (block c1 () (jump j1 y))\n", "    (block j1 ((a i64)) (br test h2 c2))\n", "    (block h2 () (= (xh i64) (l.add a x)) (jump j2 xh))\n", "    (block c2 () (= (yc i64) (l.sub a x)) (jump j2 yc))\n", "    (block j2 ((b i64)) (br test h3 c3))\n", "    (block h3 () (= (rh i64) (l.add a b)) (jump j3 rh))\n", "    (block c3 () (= (rc i64) (l.sub a b)) (jump j3 rc))\n", "    (block j3 ((r i64)) (= (s i64) (l.add a b)) (= (v i64) (l.add s r)) (ret v))))");
  const auto pr = xa_air_parse_str(src);
  const auto m = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return nullptr; }, [&]() { return al_tail(pr); });
  const auto fn = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "f"); });
  return al_and(
    fn,
    [&]() -> AlVal {
      return al_and(
        al_head(xa_air_verify_mod(m)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto idx = xa_air_fn_blkidx(fn);
            const auto fd = xa_air_opt_l_fuse_diamonds_core(xa_air_fn_blocks(fn), idx, nullptr, nullptr);
            const auto p = xa_air_opt_prune_unreachable_core(al_head(fd), idx);
            const auto f = xa_air_opt_rebuild_fn(fn, al_nth(int64_t{0}, p));
            const auto j = al_get(xa_air_fn_blkidx(f), "j3");
            return al_and(
              al_tail(fd),
              [&]() -> AlVal {
                return al_and(
                  (al_len(xa_air_fn_blocks(f)) == int64_t{4}),
                  [&]() -> AlVal {
                    return al_and(
                      (!al_is_null(j)),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(xa_air_blk_params(al_vec_ref(xa_air_fn_blocks(f), j)), sexp(sexp("a", "i64", nullptr), sexp("b", "i64", nullptr), sexp("r", "i64", nullptr))),
                          [&]() -> AlVal {
                            return al_head(xa_air_verify_mod(xa_air_mk_mod("fd_chain", nullptr, al_list(f), nullptr)));
                          }
                        );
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

/// Supply AIR-H cases for propagation, branch-local refinements, and join threading.
// local
[[nodiscard]] AlVal xa_air_opt_st_h_flow_src() {
  return al_cat("  (func h_facts ((a val) (b val)) -> (val)\n", "    (attrs (effects alloc trap))\n", "    (block entry ((a val) (b val))\n", "      (= (s val) (h.fx.add a b))\n", "      (= (s2 val) (h.check (kind fix) s))\n", "      (= (c0 b1) (h.is (kind fix) s2))\n", "      (br c0 ok dead))\n", "    (block ok ()\n", "      (= (p val) (h.cons s2 b))\n", "      (= (p2 val) (h.check (kind pair) p))\n", "      (= (np b1) (h.null? p2))\n", "      (br np dead ok2))\n", "    (block ok2 ()\n", "      (= (v val) (h.vec.new s2 b))\n", "      (= (v2 val) (h.check (kind vec) v))\n", "      (ret v2))\n", "    (block dead ()\n", "      (= (z val) (h.const (i 99)))\n", "      (ret z)))\n", "  (func h_refine_no_hoist ((x val)) -> (val)\n", "    (attrs (effects trap))\n", "    (block entry ((x val))\n", "      (= (c0 b1) (h.is (kind pair) x))\n", "      (br c0 then_b else_b))\n", "    (block then_b ()\n", "      (= (xr val) (h.refine x (fact (kind pair))))\n", "      (= (xc val) (h.check (kind pair) xr))\n", "      (ret xc))\n", "    (block else_b ()\n", "      (= (xe val) (h.check (kind pair) x))\n", "      (ret xe)))\n", "  (func h_caret_names ((x val)) -> (val)\n", "    (attrs (effects trap))\n", "    (block entry ((x val))\n", "      (= (^r b1) (h.null? x))\n", "      (= (r val) (h.cdr x))\n", "      (br ^r none some))\n", "    (block none ()\n", "      (= (e val) (h.const (i 0)))\n", "      (ret e))\n", "    (block some () (ret r)))\n", "  (func h_jt_join ((x val)) -> (val)\n", "    (attrs (effects trap))\n", "    (block entry ((x val))\n", "      (= (c0 b1) (h.is (kind pair) x))\n", "      (br c0 isp notp))\n", "    (block isp ()\n", "      (= (hd val) (h.car x))\n", "      (jump (join hd)))\n", "    (block notp ()\n", "      (= (nv val) (h.const nil))\n", "      (jump (join nv)))\n", "    (block join ((v val))\n", "      (= (z b1) (h.null? v))\n", "      (br z empty full))\n", "    (block empty ()\n", "      (= (e val) (h.const (i 0)))\n", "      (ret e))\n", "    (block full () (ret v)))\n", "  (func h_jt_loop ((x val)) -> (val)\n", "    (attrs (effects alloc move hp trap div))\n", "    (block entry ((x val))\n", "      (= (z val) (h.const (i 0)))\n", "      (= (one val) (h.const (i 1)))\n", "      (= (empty val) (h.const nil))\n", "      (= (start b1) (h.eq z z))\n", "      (= (gate b1) (h.null? x))\n", "      (br gate skip (head start empty z)))\n", "    (block skip () (ret z))\n", "    (block head ((prev b1) (v val) (n val))\n", "      (= (next b1) (h.null? v))\n", "      (br prev body (done n)))\n", "    (block body ()\n", "      (= (m val) (h.add n one))\n", "      (jump (head next z m)))\n", "    (block done ((total val)) (ret total)))\n", "  (func h_cc_chain ((x val)) -> (val)\n", "    (attrs (effects trap))\n", "    (block entry ((x val))\n", "      (= (r val) (h.cdr x))\n", "      (= (z b1) (h.null? r))\n", "      (br z none some))\n", "    (block none ()\n", "      (= (e val) (h.const (i 0)))\n", "      (ret e))\n", "    (block some ()\n", "      (= (a val) (h.car x))\n", "      (ret a)))\n");
}

/// Supply AIR-H cases for value numbering, constant folding, and catch isolation.
// local
[[nodiscard]] AlVal xa_air_opt_st_h_fold_src() {
  return al_cat("  (func h_eq_facts ((x val) (y val)) -> (val)\n", "    (attrs (effects alloc trap))\n", "    (block entry ((x val) (y val))\n", "      (= (p val) (h.cons y y))\n", "      (= (e b1) (h.eq x p))\n", "      (br e same diff))\n", "    (block same ()\n", "      (= (a val) (h.car x))\n", "      (ret a))\n", "    (block diff () (ret y)))\n", "  (func h_gvn_diamond ((x val) (f b1)) -> (val val)\n", "    (block entry ((x val) (f b1))\n", "      (= (a val) (h.car x))\n", "      (br f yes no))\n", "    (block yes () (jump join))\n", "    (block no () (jump join))\n", "    (block join ()\n", "      (= (b val) (h.car x))\n", "      (ret a b)))\n", "  (func h_gvn_false ((x val)) -> (b1)\n", "    (block entry ((x val))\n", "      (= (a b1) (h.is (kind pair) x))\n", "      (br a yes no))\n", "    (block yes () (ret a))\n", "    (block no ()\n", "      (= (b b1) (h.is (kind pair) x))\n", "      (ret b)))\n", "  (func h_cfold_wrap ((x val)) -> (val)\n", "    (attrs (effects alloc trap))\n", "    (block entry ((x val))\n", "      (= (hi val) (h.const (i 1152921504606846975)))\n", "      (= (one val) (h.const (i 1)))\n", "      (= (w val) (h.fx.add hi one))\n", "      (= (big val) (h.add hi one))\n", "      (= (c0 b1) (h.fx.lt w one))\n", "      (br c0 yes_b no_b))\n", "    (block yes_b ()\n", "      (= (s val) (h.fx.add w big))\n", "      (ret s))\n", "    (block no_b ()\n", "      (ret big)))\n", "  (func h_catch_keep () -> (val)\n", "    (attrs (effects alloc move hp trap))\n", "    (block entry ()\n", "      (h.catch.enter (blk hnd))\n", "      (= (c b1) (h.eq nil nil))\n", "      (br c ok dead))\n", "    (block ok ()\n", "      (h.catch.exit)\n", "      (= (r val) (h.const (i 7)))\n", "      (ret r))\n", "    (block dead ()\n", "      (h.catch.exit)\n", "      (= (d val) (h.const (i 8)))\n", "      (ret d))\n", "    (block hnd ((hv val)) (attrs handler)\n", "      (ret hv)))\n", "  (func catch_leak ((x val)) -> (val)\n", "    (attrs (effects alloc move hp trap))\n", "    (block entry ((x val))\n", "      (h.catch.enter (blk hnd))\n", "      (= (r val) (call may_throw))\n", "      (= (xf val) (h.check (kind fix) x))\n", "      (h.catch.exit)\n", "      (ret xf))\n", "    (block hnd ((hv val)) (attrs handler)\n", "      (= (x2 val) (h.check (kind fix) x))\n", "      (ret x2)))\n", "  (func vec_subkind ((s val)) -> (b1)\n", "    (attrs (effects trap))\n", "    (block entry ((s val))\n", "      (= (v val) (h.check (kind vec) s))\n", "      (= (is_rf b1) (h.is (kind raw-f64-struct) v))\n", "      (ret is_rf)))\n", "  (func h_eq_t_sym () -> (b1 b1)\n", "    (block entry ()\n", "      (= (ct val) (h.const t))\n", "      (= (cst val) (h.const (sym t)))\n", "      (= (e1 b1) (h.eq ct cst))\n", "      (= (cfoo_u val) (h.const (sym FOO)))\n", "      (= (cfoo_l val) (h.const (sym foo)))\n", "      (= (e2 b1) (h.eq cfoo_u cfoo_l))\n", "      (ret e1 e2)))\n");
}

/// Supply AIR-H caller and callee cases for inlining and runtime return facts.
// local
[[nodiscard]] AlVal xa_air_opt_st_h_inline_src() {
  return al_cat("  (func h_inl_leaf ((x val)) -> (val)\n", "    (attrs (effects alloc trap))\n", "    (block entry ((x val))\n", "      (= (c1 val) (h.const (i 1)))\n", "      (= (r val) (h.fx.add x c1))\n", "      (ret r)))\n", "  (func h_inl_ret_nil ((x val)) -> (val)\n", "    (block entry ((x val))\n", "      (ret nil)))\n", "  (func h_inl_noinline ((x val)) -> (val)\n", "    (attrs noinline)\n", "    (block entry ((x val))\n", "      (ret x)))\n", "  (func h_inl_cap_io ((x val)) -> (val)\n", "    (attrs (caps io))\n", "    (block entry ((x val))\n", "      (ret x)))\n", "  (func h_inl_2blk ((x val)) -> (val)\n", "    (block entry ((x val))\n", "      (jump (done x)))\n", "    (block done ((y val))\n", "      (ret y)))\n", "  (func h_inl_diamond ((x val)) -> (val)\n", "    (block entry ((x val))\n", "      (= (c b1) (h.null? x))\n", "      (br c tb fb))\n", "    (block tb ()\n", "      (= (t0 val) (h.const (i 10)))\n", "      (jump (join t0)))\n", "    (block fb ()\n", "      (= (f0 val) (h.const (i 20)))\n", "      (jump (join f0)))\n", "    (block join ((res val))\n", "      (ret res)))\n", "  (func h_inl_loop ((x val)) -> (val)\n", "    (block entry ((x val))\n", "      (jump (hdr x)))\n", "    (block hdr ((v val))\n", "      (= (c b1) (h.null? v))\n", "      (br c done hdr_loop))\n", "    (block hdr_loop ()\n", "      (jump (hdr v)))\n", "    (block done ()\n", "      (ret x)))\n", "  (func h_inl_mv ((x val)) -> (val val)\n", "    (block entry ((x val))\n", "      (jump (done x)))\n", "    (block done ((y val))\n", "      (ret y x)))\n", "  (func h_inl_caller ((a val) (b val)) -> (val val)\n", "    (attrs (effects read write alloc move hp trap) (caps))\n", "    (block entry ((a val) (b val))\n", "      (= (r1 val) (call (sym h_inl_leaf) a))\n", "      (= (r2 val) (call (sym h_inl_ret_nil) nil))\n", "      (= (r3 val) (call (sym h_inl_noinline) r1))\n", "      (= (r4 val) (call (sym h_inl_2blk) r2))\n", "      (= (r5 val) (call (sym h_inl_diamond) r4))\n", "      (= (r6 val) (h.cons r3 r5))\n", "      (ret r6 r1)))\n", "  (func h_inl_rej_multi ((x val)) -> (val val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val))\n", "      (= (a val) (call (sym h_inl_loop) x))\n", "      (= ((b val) (c val)) (call (sym h_inl_mv) a))\n", "      (ret b c)))\n", "  (func h_fxshr_add_fix ((x val)) -> (val val)\n", "    (attrs (effects trap))\n", "    (block entry ((x val))\n", "      (= (xf val) (h.check (kind fix) x))\n", "      (= (k1 val) (h.const (i 1)))\n", "      (= (sh val) (h.fx.shr xf k1))\n", "      (= (c1 val) (h.const (i 10)))\n", "      (= (c5 val) (h.const (i 5)))\n", "      (= (s1 val) (h.add sh c1))\n", "      (= (s2 val) (h.sub c5 sh))\n", "      (= (c2 val) (h.check (kind fix) s1))\n", "      (= (c3 val) (h.check (kind fix) s2))\n", "      (ret c2 c3)))\n", "  (func h_inl_self ((n val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((n val))\n", "      (= (r val) (call (sym h_inl_self) n))\n", "      (ret r)))\n", "  (func h_inl_cap_ok ((a val)) -> (val)\n", "    (attrs (effects trap) (caps io))\n", "    (block entry ((a val))\n", "      (= (r val) (call (sym h_inl_cap_io) a))\n", "      (ret r)))\n", "  (func h_rt_facts ((a val) (b val)) -> (val val val val val)\n", "    (attrs (effects read write alloc move hp trap div sync))\n", "    (block entry ((a val) (b val))\n", "      (= (f val) (call.rt (sym rt_b_f64_add) a b))\n", "      (= (fc val) (h.check (kind f64) f))\n", "      (= (s val) (call.rt (sym rt_b_f64_to_str) fc))\n", "      (= (sc val) (h.check (kind string) s))\n", "      (= (n val) (call.rt (sym rt_b_string_length) sc))\n", "      (= (nc val) (h.check (kind fix) n))\n", "      (= (m val) (call.rt (sym rt_b_make_map)))\n", "      (= (mc val) (h.check (kind map) m))\n", "      (= (y val) (call.rt (sym rt_b_sym) sc))\n", "      (= (yc val) (h.check (kind symbol) y))\n", "      (ret fc sc nc mc yc)))\n", "  (func h_tc_cold ((n val)) -> (val)\n", "    (block entry ((n val))\n", "      (= (c val) (h.const (i 9)))\n", "      (ret c)))\n", "  (func h_tc_fast ((n val)) -> (val)\n", "    (block entry ((n val))\n", "      (= (c b1) (h.null? n))\n", "      (br c cold fast))\n", "    (block fast ()\n", "      (= (r val) (h.const (i 7)))\n", "      (ret r))\n", "    (block cold ()\n", "      (tailcall (sym h_tc_cold) n)))\n", "  (func h_tc_caller ((n val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((n val))\n", "      (= (r val) (call (sym h_tc_fast) n))\n", "      (ret r)))\n", "  (func h_tc_self ((n val)) -> (val)\n", "    (attrs (effects div trap))\n", "    (block entry ((n val))\n", "      (= (c b1) (h.null? n))\n", "      (br c done rec))\n", "    (block rec ()\n", "      (tailcall (sym h_tc_self) n))\n", "    (block done ()\n", "      (ret n)))\n", "  (func h_tc_self_caller ((n val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((n val))\n", "      (= (r val) (call (sym h_tc_self) n))\n", "      (ret r)))");
}

/// Assemble the shared AIR-H fixture as one module for optimization and verification.
// local
[[nodiscard]] AlVal xa_air_opt_st_h_src() {
  return al_cat("(air-module opt_h_test\n", xa_air_opt_st_h_flow_src(), xa_air_opt_st_h_fold_src(), xa_air_opt_st_h_inline_src(), ")\n");
}

/// Supply AIR-L cases for allocation coalescing and integer strength reduction.
// local
[[nodiscard]] AlVal xa_air_opt_st_l_strength_src() {
  return al_cat("  (func l_sr_tag0 ((x i64) (fv val fix)) -> (val val i64)\n", "    (attrs (effects trap))\n", "    (block entry ((x i64) (fv val fix))\n", "      (= (w0 i64) (l.val.bits fv))\n", "      (= (w1 i64) (l.mul x (i 8)))\n", "      (= (w2 i64) (l.add w0 w1))\n", "      (= (w3 i64) (l.add w2 (i 0)))\n", "      (= (fx0 val) (l.fix.word w3))\n", "      (= (rt1 i64) (l.val.bits fx0))\n", "      (= (rt2 val) (l.fix.word w0))\n", "      (= (dead i64) (l.add (i 10) (i 20)))\n", "      (= (cmp b1) (l.lt (i 3) (i 5)))\n", "      (br cmp pt deadb))\n", "    (block pt ()\n", "      (jump (done fx0 rt2 rt1)))\n", "    (block deadb ()\n", "      (= (z i64) (l.sdiv x (i 0)))\n", "      (ret fv fv x))\n", "    (block done ((r0 val) (r1 val) (r2 i64))\n", "      (ret r0 r1 r2)))\n", "  (func l_coalesce_ok ((a val) (b val) (c val)) -> (val)\n", "    (attrs (effects alloc move hp))\n", "    (block entry ((a val) (b val) (c val))\n", "      (= (p1 ptr) (l.alloc (i 24) (i 6152)))\n", "      (l.store (type val) p1 (i 8) a)\n", "      (l.store (type val) p1 (i 16) b)\n", "      (= (v1 val) (l.tag p1 (i 1)))\n", "      (= (p2 ptr) (l.alloc (i 24) (i 6152)))\n", "      (l.store (type val) p2 (i 8) v1)\n", "      (l.store (type val) p2 (i 16) c)\n", "      (= (v2 val) (l.tag p2 (i 1)))\n", "      (ret v2)))\n", "  (func l_coalesce_barrier ((a val) (b val) (d i64) (d2 i64)) -> (val)\n", "    (attrs (effects alloc move hp trap))\n", "    (block entry ((a val) (b val) (d i64) (d2 i64))\n", "      (= (p1 ptr) (l.alloc (i 24) (i 6152)))\n", "      (l.store (type val) p1 (i 8) a)\n", "      (l.store (type val) p1 (i 16) b)\n", "      (= (v1 val) (l.tag p1 (i 1)))\n", "      (= (q i64) (l.sdiv d d2))\n", "      (= (p2 ptr) (l.alloc (i 24) (i 6152)))\n", "      (l.store (type val) p2 (i 8) v1)\n", "      (l.store (type val) p2 (i 16) b)\n", "      (= (v2 val) (l.tag p2 (i 1)))\n", "      (ret v2)))\n", "  (func l_valbits_const ((x i64)) -> (i64)\n", "    (block entry ((x i64))\n", "      (= (c8 val) (h.const (i 8)))\n", "      (= (w8 i64) (l.val.bits c8))\n", "      (= (m i64) (l.mul x w8))\n", "      (= (c0 val) (h.const (i 0)))\n", "      (= (w0 i64) (l.val.bits c0))\n", "      (= (r i64) (l.add m w0))\n", "      (= (cn val) (h.const nil))\n", "      (= (wn i64) (l.val.bits cn))\n", "      (= (rn b1) (l.eq wn (i 7)))\n", "      (br rn then_b else_b))\n", "    (block then_b ()\n", "      (ret r))\n", "    (block else_b ()\n", "      (ret x)))\n", "  (func l_udivrem_sr ((x i64) (y i32)) -> (i64 i64 i64 i64 i64 i32)\n", "    (attrs (effects trap))\n", "    (block entry ((x i64) (y i32))\n", "      (= (q8 i64) (l.udiv x (i 8)))\n", "      (= (r8 i64) (l.urem x (i 8)))\n", "      (= (q3 i64) (l.udiv x (i 3)))\n", "      (= (r7 i64) (l.urem x (i 7)))\n", "      (= (q0 i64) (l.udiv x (i 0)))\n", "      (= (q32 i32) (l.udiv y (i 3)))\n", "      (ret q8 r8 q3 r7 q0 q32)))\n");
}

/// Supply AIR-L cases for select/branch folding, tag extraction, and f64 forwarding.
// local
[[nodiscard]] AlVal xa_air_opt_st_l_select_box_src() {
  return al_cat("  (func l_cbr_select ((a f64) (b f64) (flag b1)) -> (i64)\n", "    (block entry ((a f64) (b f64) (flag b1))\n", "      (br flag fast slow))\n", "    (block fast ()\n", "      (= (c b1) (l.fcmp (sym ogt) a b))\n", "      (= (vt val) (h.const t))\n", "      (= (vn val) (h.const nil))\n", "      (= (s val) (l.select c vt vn))\n", "      (jump (join s)))\n", "    (block slow ()\n", "      (= (k b1) (l.fcmp (sym olt) a b))\n", "      (= (vt2 val) (h.const t))\n", "      (= (vn2 val) (h.const nil))\n", "      (= (sv val) (l.select k vt2 vn2))\n", "      (jump (join sv)))\n", "    (block join ((r0 val))\n", "      (= (bits i64) (l.val.bits r0))\n", "      (= (is_nil b1) (l.eq bits (i 7)))\n", "      (br is_nil f_blk t_blk))\n", "    (block t_blk ()\n", "      (ret (i 1)))\n", "    (block f_blk ()\n", "      (ret (i 0))))\n", "  (func l_cbr_keep_multi ((a f64) (b f64)) -> (val)\n", "    (block entry ((a f64) (b f64))\n", "      (= (c b1) (l.fcmp (sym ogt) a b))\n", "      (= (vt val) (h.const t))\n", "      (= (vn val) (h.const nil))\n", "      (= (s val) (l.select c vt vn))\n", "      (jump (join s)))\n", "    (block join ((r0 val))\n", "      (= (bits i64) (l.val.bits r0))\n", "      (= (is_nil b1) (l.eq bits (i 7)))\n", "      (br is_nil f_blk t_blk))\n", "    (block t_blk ()\n", "      (ret r0))\n", "    (block f_blk ()\n", "      (ret r0)))\n", "  (func l_tag_valbits_and7 () -> (i64)\n", "    (attrs (effects alloc move hp))\n", "    (block entry ()\n", "      (= (p ptr) (l.alloc (i 16) (i 4312)))\n", "      (= (v val) (l.tag p (i 5)))\n", "      (= (b i64) (l.val.bits v))\n", "      (= (tg i64) (l.and b (i 7)))\n", "      (= (c b1) (l.eq tg (i 5)))\n", "      (br c ok bad))\n", "    (block ok ()\n", "      (ret tg))\n", "    (block bad ()\n", "      (ret (i 0))))\n", "  (func l_f64_box_fwd ((x f64)) -> (f64)\n", "    (attrs (effects read write alloc move hp))\n", "    (block entry ((x f64))\n", "      (= (p ptr) (l.alloc (i 16) (i 4312)))\n", "      (l.store (type f64) p (i 8) x)\n", "      (= (v val) (l.tag p (i 5)))\n", "      (= (y f64) (l.load (type f64) v (i 3)))\n", "      (= (z f64) (l.fadd y x))\n", "      (ret z)))\n", "  (func l_f64_box_barrier ((x f64) (k i64)) -> (f64 val)\n", "    (attrs (effects read write alloc move hp))\n", "    (block entry ((x f64) (k i64))\n", "      (= (p ptr) (l.alloc (i 16) (i 4312)))\n", "      (l.store (type f64) p (i 8) x)\n", "      (= (v val) (l.tag p (i 5)))\n", "      (= (p2 ptr) (l.alloc (i 16) (i 4312)))\n", "      (l.store (type i64) p2 (i 8) k)\n", "      (= (v2 val) (l.tag p2 (i 5)))\n", "      (= (y f64) (l.load (type f64) v (i 3)))\n", "      (ret y v2)))\n");
}

/// Supply AIR-L cases for arithmetic rewrites, guarded reuse, and load barriers.
// local
[[nodiscard]] AlVal xa_air_opt_st_l_arith_gvn_src() {
  return al_cat("  (func l_sar_shl_61 ((b8 i8) (u i64)) -> (i64 i64)\n", "    (block entry ((b8 i8) (u i64))\n", "      (= (z i64) (l.zext (type i64) b8))\n", "      (= (s1 i64) (l.shl z (i 3)))\n", "      (= (r1 i64) (l.sar s1 (i 3)))\n", "      (= (s2 i64) (l.shl u (i 3)))\n", "      (= (r2 i64) (l.sar s2 (i 3)))\n", "      (ret r1 r2)))\n", "  (func l_masked_shifts ((x i64) (n i64) (w i32)) -> (i64 i32 i64)\n", "    (block entry ((x i64) (n i64) (w i32))\n", "      (= (m i64) (l.and (i 63) n))\n", "      (jump (shift)))\n", "    (block shift ()\n", "      (= (a i64) (l.shr x m))\n", "      (= (b i32) (l.sar w m))\n", "      (ret a b m)))\n", "  (func l_sdivrem_sr ((x i64) (fv val fix)) -> (i64 i64 i64 i64 i64 i64)\n", "    (attrs (effects trap))\n", "    (block entry ((x i64) (fv val fix))\n", "      (= (q2 i64) (l.sdiv x (i 2)))\n", "      (= (r4 i64) (l.srem x (i 4)))\n", "      (= (q3 i64) (l.sdiv x (i 3)))\n", "      (= (r7 i64) (l.srem x (i 7)))\n", "      (= (q1b i64) (l.sdiv x (i 1000000007)))\n", "      (= (wb i64) (l.val.bits fv))\n", "      (= (tg0 i64) (l.and wb (i 7)))\n", "      (ret q2 r4 q3 r7 q1b tg0)))\n", "  (func l_add_sub_reassoc ((x i64)) -> (i64 i64 i64 i64)\n", "    (block entry ((x i64))\n", "      (= (a1 i64) (l.add x (i 8)))\n", "      (= (a2 i64) (l.add a1 (i 16)))\n", "      (= (b1 i64) (l.add x (i 10)))\n", "      (= (b2 i64) (l.sub b1 (i 10)))\n", "      (= (c1 i64) (l.add x (i 5)))\n", "      (= (c2 i64) (l.sub c1 (i 12)))\n", "      (= (d1 i64) (l.add x (i 2000000000)))\n", "      (= (d2 i64) (l.add d1 (i 2000000000)))\n", "      (ret a2 b2 c2 d2)))\n", "  (func l_gvn_guard ((x i64) (n i64)) -> (i64)\n", "    (block entry ((x i64) (n i64))\n", "      (= (a b1) (l.ult x n))\n", "      (br a yes no))\n", "    (block yes ()\n", "      (= (yt b1) (l.ult x n))\n", "      (br yt (out (i 1)) wrong))\n", "    (block no ()\n", "      (= (nt b1) (l.ult x n))\n", "      (br nt wrong (out (i 2))))\n", "    (block wrong () (ret (i 3)))\n", "    (block out ((v i64)) (ret v)))\n", "  (func l_gvn_valload ((v val)) -> (i64 i64)\n", "    (block entry ((v val))\n", "      (= (a i64) (l.load (type i64) v (i -5)))\n", "      (= (b i64) (l.load (type i64) v (i -5)))\n", "      (ret a b)))\n", "  (func l_jt_noparam ((x i64) (z i64)) -> (i64)\n", "    (block entry ((x i64) (z i64))\n", "      (= (c b1) (l.eq x (i 7)))\n", "      (br c pa j))\n", "    (block pa ()\n", "      (= (y i64) (l.add x (i 1)))\n", "      (= (e b1) (l.eq z (i 9)))\n", "      (br e out j))\n", "    (block out () (ret y))\n", "    (block j ()\n", "      (= (d b1) (l.eq x (i 7)))\n", "      (br d yes no))\n", "    (block yes () (ret (i 1)))\n", "    (block no () (ret (i 2))))\n", "  (func l_gvn_store ((p ptr)) -> (i64 i64)\n", "    (block entry ((p ptr))\n", "      (= (a i64) (l.load (type i64) p (i 0)))\n", "      (l.store (type i64) p (i 0) (i 42))\n", "      (= (b i64) (l.load (type i64) p (i 0)))\n", "      (ret a b)))\n", "  (func l_gvn_safepoint ((v val) (flag b1)) -> (i64 i64)\n", "    (block entry ((v val) (flag b1))\n", "      (= (a i64) (l.val.bits v))\n", "      (br flag call_arm join))\n", "    (block call_arm ()\n", "      (= (w val) (call.rt (sym rt_b_cons) v v))\n", "      (jump join))\n", "    (block join ()\n", "      (= (b i64) (l.val.bits v))\n", "      (ret a b)))\n", "  (func l_gvn_immutable ((v val (immutable))) -> (i64 i64)\n", "    (block entry ((v val (immutable)))\n", "      (= (a i64) (l.load.imm (type i64) v (i 0)))\n", "      (= (b i64) (l.load.imm (type i64) v (i 0)))\n", "      (ret a b)))\n");
}

/// Supply AIR-L cases for CFG cleanup and metadata preservation across block rewrites.
// local
[[nodiscard]] AlVal xa_air_opt_st_l_cfg_src() {
  return al_cat("  (func l_zext_cmp ((f b1)) -> (b1)\n", "    (block entry ((f b1))\n", "      (= (w i64) (l.zext (type i64) f))\n", "      (= (p b1) (l.eq (i 1) w))\n", "      (ret p)))\n", "  (func l_tag_cse_spred ((v val) (flag b1)) -> (i64 i64)\n", "    (block entry ((v val) (flag b1))\n", "      (= (b0 i64) (l.val.bits v))\n", "      (= (t0 i64) (l.and b0 (i 7)))\n", "      (br flag single_p other_p))\n", "    (block single_p ()\n", "      (= (b1 i64) (l.val.bits v))\n", "      (= (t1 i64) (l.and b1 (i 7)))\n", "      (jump (join t1)))\n", "    (block other_p ()\n", "      (jump (join t0)))\n", "    (block join ((jv i64))\n", "      (= (b2 i64) (l.val.bits v))\n", "      (ret jv b2)))\n", "  (func l_inv_bparam ((x val) (n i64)) -> (val i64)\n", "    (block entry ((x val) (n i64))\n", "      (jump (hdr x n)))\n", "    (block hdr ((px val) (pn i64)) (attrs loop-header)\n", "      (= (c b1) (l.gt pn (i 0)))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (n1 i64) (l.sub pn (i 1)))\n", "      (jump (hdr px n1)))\n", "    (block done ()\n", "      (ret px pn)))\n", "  (func l_merge_chain ((x i64)) -> (i64)\n", "    (block entry ((x i64))\n", "      (= (a i64) (l.add x (i 1)))\n", "      (jump (b1 a)))\n", "    (block b1 ((p1 i64))\n", "      (= (b i64) (l.add p1 (i 2)))\n", "      (jump (b2 b)))\n", "    (block b2 ((p2 i64))\n", "      (ret p2)))\n", "  (func l_merge_cold_split ((x i64) (f b1)) -> (i64)\n", "    (block entry ((x i64) (f b1))\n", "      (br f hot_b cold_pre))\n", "    (block hot_b ()\n", "      (jump cold_dst))\n", "    (block cold_pre ()\n", "      (ret x))\n", "    (block cold_dst () (attrs cold)\n", "      (ret (i 0))))\n", "  (func l_sc_imm_keep ((x val (immutable)) (v val)) -> (val)\n", "    (attrs (effects write) (caps))\n", "    (block entry ((x val (immutable)) (v val))\n", "      (jump (b1 x)))\n", "    (block b1 ((p val))\n", "      (l.store.wb p (i 8) v)\n", "      (ret p)))\n", "  (func l_sc_const_keep ((v val)) -> (val)\n", "    (attrs (effects write) (caps))\n", "    (block entry ((v val))\n", "      (= (c val) (h.const (i 0)))\n", "      (jump (b1 c)))\n", "    (block b1 ((p val))\n", "      (l.store.wb p (i 8) v)\n", "      (ret p)))\n", "  (func l_sc_hrefine_keep ((x val)) -> (val i64)\n", "    (attrs (effects) (caps))\n", "    (block entry ((x val))\n", "      (= (k i64) (l.val.bits x))\n", "      (jump b1))\n", "    (block b1 ()\n", "      (= (rx val) (h.refine x (fact fix)))\n", "      (ret rx k)))\n", "  (func l_sc_hcase_keep ((x val) (a i64) (b i64)) -> (i64)\n", "    (attrs (effects trap) (caps))\n", "    (block entry ((x val) (a i64) (b i64))\n", "      (h.case x (((i 1) (t1 b))) (default (t1 b)))\n", "      (jump (t1 a)))\n", "    (block t1 ((p i64))\n", "      (ret p)))\n", "  (func l_sc_lenof_rename ((x val) (base ptr)) -> (i64)\n", "    (attrs (effects read) (caps))\n", "    (block entry ((x val) (base ptr))\n", "      (jump (b1 x)))\n", "    (block b1 ((p val))\n", "      (= (n i64) (l.load (type i64) base (i 0)) (facts (len-of p)))\n", "      (ret n)))\n", "  (func l_sc_atomic_tag ((x val)) -> (i64)\n", "    (attrs (effects read sync) (caps))\n", "    (block entry ((x val))\n", "      (jump (b1 x)))\n", "    (block b1 ((p val (tag 1)))\n", "      (= (v i64) (l.load.acq (type i64) p (i 7)))\n", "      (ret v)))\n", "  (func l_sc_atomic_kind ((x val)) -> (i64)\n", "    (attrs (effects read sync) (caps))\n", "    (block entry ((x val))\n", "      (jump (b1 x)))\n", "    (block b1 ((p val (kind pair)))\n", "      (= (v i64) (l.load.acq (type i64) p (i 7)))\n", "      (ret v)))");
}

/// Assemble the shared AIR-L fixture as one module for optimization and verification.
// local
[[nodiscard]] AlVal xa_air_opt_st_l_src() {
  return al_cat("(air-module opt_l_test\n", xa_air_opt_st_l_strength_src(), xa_air_opt_st_l_select_box_src(), xa_air_opt_st_l_arith_gvn_src(), xa_air_opt_st_l_cfg_src(), ")\n");
}

/// Optimize the capability-rejected caller for the inlining check, or return nil on error.
// local
[[nodiscard]] AlVal xa_air_opt_st_cap_rej_fn() {
  const auto cap_src = al_cat("(air-module cap_rej_test\n", "  (func cap_callee ((x val)) -> (val)\n", "    (attrs (caps io))\n", "    (block entry ((x val))\n", "      (ret x)))\n", "  (func cap_caller ((a val)) -> (val)\n", "    (attrs (effects trap) (caps))\n", "    (block entry ((a val))\n", "      (= (r val) (call (sym cap_callee) a))\n", "      (ret r))))\n");
  const auto cap_p = xa_air_parse_str(cap_src);
  const auto cap_o = al_if(al_truthy(xa_air_err_p(cap_p)), [&]() { return cap_p; }, [&]() { return xa_air_opt_h_mod(al_tail(cap_p)); });
  const auto fn_cap_rej = al_if(al_truthy(xa_air_err_p(cap_o)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(cap_o), "cap_caller"); });
  return fn_cap_rej;
}

/// Capture the verifier result and optimized caller for the unprivileged effect check.
// local
[[nodiscard]] AlVal xa_air_opt_st_unpriv_eff_results() {
  const auto eff_src = al_cat("(air-module unpriv_eff_test\n", "  (func f ((a val) (b val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div) (caps))\n", "    (block entry ((a val) (b val))\n", "      (= (p val) (call.rt (sym rt_b_cons) a b) (eff read))\n", "      (ret p))))\n");
  const auto eff_p = xa_air_parse_str(eff_src);
  const auto eff_o = al_if(al_truthy(xa_air_err_p(eff_p)), [&]() { return eff_p; }, [&]() { return xa_air_opt_l_mod(al_tail(eff_p)); });
  const auto eff_v = al_if(al_truthy(xa_air_err_p(eff_o)), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod(al_tail(eff_o)); });
  const auto fn_eff_unpriv = al_if(al_truthy(xa_air_err_p(eff_o)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(eff_o), "f"); });
  return al_cons(eff_v, fn_eff_unpriv);
}

/// Check optimizer primitives and AIR-H facts, folding, and catch isolation in suite order.
// local
[[nodiscard]] AlVal xa_air_opt_st_h_checks(auto hver, auto fn_hf, auto fx_inst, auto cons_inst, auto vec_inst, auto fn_hn, auto fn_hc, auto fn_hk, auto fn_cl, auto cl_hnd_chk_kept, auto fn_vs, auto refined_flist, auto fn_eq, auto eq_insts) {
  return al_list(
    xa_air_opt_st_check(xa_air_opt_st_dce_vector_p(), "dce-vector-reuse"),
    xa_air_opt_st_check(xa_air_opt_st_op_shortcuts_p(), "op-shortcuts-match-metadata"),
    xa_air_opt_st_check(
      xa_air_opt_st_gvn_precomputed_complement_p(),
      "h-gvn-precomputed-complement"
    ),
    xa_air_opt_st_check(xa_air_opt_st_fd_chain_p(), "l-fuse-diamond-chain"),
    xa_air_opt_st_check((!al_is_null(al_head(hver))), "h-verify"),
    xa_air_opt_st_check(
      ((!al_is_null(fn_hf)) && (xa_air_opt_st_count_op(fn_hf, "h.check") == int64_t{0})),
      "h-check-elided"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_hf)) && (al_len(xa_air_fn_blocks(fn_hf)) == int64_t{3})),
      "h-dead-blk-pruned"
    ),
    xa_air_opt_st_check(
      al_and(
        (!al_is_null(fx_inst)),
        [&]() -> AlVal {
          return xa_air_v_has_fact_p(xa_air_inst_facts(fx_inst), "fix");
        }
      ),
      "h-fact-fix"
    ),
    xa_air_opt_st_check(
      al_and(
        (!al_is_null(cons_inst)),
        [&]() -> AlVal {
          return xa_air_opt_list_has_eq_p(xa_air_inst_facts(cons_inst), al_list("kind", "pair"));
        }
      ),
      "h-fact-pair"
    ),
    xa_air_opt_st_check(
      al_and(
        (!al_is_null(vec_inst)),
        [&]() -> AlVal {
          return xa_air_opt_list_has_eq_p(xa_air_inst_facts(vec_inst), al_list("kind", "vec"));
        }
      ),
      "h-fact-vec"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_hn)) && (xa_air_opt_st_count_op(fn_hn, "h.check") == int64_t{1})),
      "h-no-hoist-refine"
    ),
    xa_air_opt_st_check(
      al_and(
        (!al_is_null(fn_hc)),
        [&]() -> AlVal {
          return xa_air_opt_st_has_const_i_p(fn_hc, int64_t{-1152921504606846976LL});
        }
      ),
      "h-fx-wrap-fold"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_hc)) && (xa_air_opt_st_count_op(fn_hc, "h.add") == int64_t{1})),
      "h-bigint-kept"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_hc)) && (al_len(xa_air_fn_blocks(fn_hc)) == int64_t{2})),
      "h-br-folded"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_hk)) && (al_len(xa_air_fn_blocks(fn_hk)) == int64_t{3})),
      "h-catch-kept"
    ),
    xa_air_opt_st_check(
      al_and(
        (!al_is_null(fn_cl)),
        [&]() -> AlVal {
          return al_and(
            cl_hnd_chk_kept,
            [&]() -> AlVal {
              return (xa_air_opt_st_count_op(fn_cl, "h.check") == int64_t{2});
            }
          );
        }
      ),
      "h-catch-no-leak"
    ),
    xa_air_opt_st_check(
      al_and(
        (!al_is_null(fn_vs)),
        [&]() -> AlVal {
          return al_and(
            (xa_air_opt_st_count_op(fn_vs, "h.is") == int64_t{1}),
            [&]() -> AlVal {
              return al_and(
                al_is_null(xa_air_opt_h_facts_disjoint_p(al_list(al_list("kind", "vec")), "raw-f64-struct")),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_opt_h_facts_satisfy_p(al_list(al_list("kind", "raw-f64-struct")), "vec"),
                    [&]() -> AlVal {
                      return al_and(
                        xa_air_opt_h_facts_satisfy_p(refined_flist, "raw-f64-struct"),
                        [&]() -> AlVal {
                          return xa_air_opt_h_facts_disjoint_p(refined_flist, "raw-i64-struct");
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      ),
      "h-vec-subkind-sym"
    ),
    xa_air_opt_st_check(
      al_and(
        (!al_is_null(fn_eq)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(eq_insts)),
            [&]() -> AlVal {
              return al_and(
                (xa_air_opt_st_count_op(fn_eq, "h.eq") == int64_t{2}),
                [&]() -> AlVal {
                  return xa_air_opt_st_all_heq_true_p(eq_insts, int64_t{0}, al_len(eq_insts));
                }
              );
            }
          );
        }
      ),
      "h-eq-t-sym-fold"
    )
  );
}

/// Check AIR-L strength reduction, allocation batching, and select rewrites in suite order.
// local
[[nodiscard]] AlVal xa_air_opt_st_l_strength_checks(auto lver, auto fn_ls, auto fn_lc, auto fn_lb, auto fn_lvc, auto shl_lvc, auto fn_lms, auto fn_sum2, auto fn_lud, auto fn_cbr, auto fn_cbk) {
  return al_list(
    xa_air_opt_st_check((!al_is_null(al_head(lver))), "l-verify"),
    xa_air_opt_st_check(
      ((!al_is_null(fn_ls)) && (xa_air_opt_st_count_op(fn_ls, "l.mul") == int64_t{0})),
      "l-sr-mul-to-shl"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_ls)) && (xa_air_opt_st_count_op(fn_ls, "l.shl") == int64_t{1})),
      "l-sr-shl-emitted"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_ls)) &&
        (xa_air_opt_st_count_attr(fn_ls, "l.fix.word", "tag0", true) == int64_t{1})),
      "l-tag0-fixword"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_ls)) && (xa_air_opt_st_count_op(fn_ls, "l.val.bits") == int64_t{1})),
      "l-roundtrip-valbits"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_ls)) && (xa_air_opt_st_count_op(fn_ls, "l.fix.word") == int64_t{1})),
      "l-roundtrip-fixword"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_ls)) && (al_len(xa_air_fn_blocks(fn_ls)) == int64_t{1})),
      "l-jump-thread-prune"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_ls)) && ((xa_air_fn_effects(fn_ls) & int64_t{32}) == int64_t{0})),
      "l-fix-effects"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_lc)) &&
        (xa_air_opt_st_count_attr(fn_lc, "l.alloc", "alloc-batch-total", int64_t{48}) == int64_t{1})),
      "l-coalesce-leader"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_lc)) &&
        (xa_air_opt_st_count_attr(fn_lc, "l.alloc", "alloc-batch-member", true) == int64_t{1})),
      "l-coalesce-member"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_lb)) &&
        (xa_air_opt_st_count_attr(fn_lb, "l.alloc", "alloc-batch-member", true) == int64_t{0})),
      "l-coalesce-barrier"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_lvc)) &&
        (xa_air_opt_st_count_op(fn_lvc, "l.val.bits") == int64_t{0}) &&
        (xa_air_opt_st_count_op(fn_lvc, "l.mul") == int64_t{0}) &&
        (xa_air_opt_st_count_op(fn_lvc, "l.add") == int64_t{0})),
      "l-valbits-const-fold"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(shl_lvc)) &&
        al_equal(al_nth(int64_t{1}, xa_air_inst_args(shl_lvc)), al_list(al_sym("imm-i"), int64_t{6}))),
      "l-valbits-const-shl6"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_lms)) &&
        (xa_air_opt_st_count_op(fn_lms, "l.and") == int64_t{1}) &&
        al_equal(al_nth(int64_t{1}, xa_air_inst_args(xa_air_opt_st_find_inst(fn_lms, "l.shr"))), sexp(al_sym("var"), "n")) &&
        al_equal(al_nth(int64_t{1}, xa_air_inst_args(xa_air_opt_st_find_inst(fn_lms, "l.sar"))), sexp(al_sym("var"), "n"))),
      "l-bypass-mod64-shift-count-only"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_lvc)) && (al_len(xa_air_fn_blocks(fn_lvc)) == int64_t{1})),
      "l-valbits-nil-prune"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_sum2)) &&
        (xa_air_opt_st_count_op(fn_sum2, "l.val.bits") == int64_t{1}) &&
        (xa_air_opt_st_count_op(fn_sum2, "l.add.ovf") == int64_t{0})),
      "e2e-sum2-const-valbits"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_lud)) &&
        (xa_air_opt_st_count_op(fn_lud, "l.udiv") == int64_t{2}) &&
        (xa_air_opt_st_count_op(fn_lud, "l.urem") == int64_t{0}) &&
        (xa_air_opt_st_count_op(fn_lud, "l.umulh") == int64_t{2}) &&
        (xa_air_opt_st_count_op(fn_lud, "l.and") == int64_t{1})),
      "l-udivrem-sr"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_cbr)) &&
        (xa_air_opt_st_count_op(fn_cbr, "l.select") == int64_t{0}) &&
        (xa_air_opt_st_count_op(fn_cbr, "l.val.bits") == int64_t{0})),
      "l-cbr-select-elim"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_cbk)) && (xa_air_opt_st_count_op(fn_cbk, "l.select") == int64_t{1})),
      "l-cbr-keep-multi-use"
    )
  );
}

/// Check which AIR-H calls inline and which checks survive propagation in suite order.
// local
[[nodiscard]] AlVal xa_air_opt_st_h_inline_checks(auto fn_inlc, auto fn_inlrj, auto fn_fxshr, auto fn_inls, auto fn_inlio, auto fn_cap_rej, auto fn_rtf, auto fn_tcc, auto fn_tcs) {
  return al_list(
    xa_air_opt_st_check(
      xa_air_opt_st_call_specialization_p(),
      "h-known-call-specialization"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_tcc)) && (xa_air_opt_st_count_callee(fn_tcc, "h_tc_fast") == int64_t{0})),
      "h-inline-cold-tailcall-helper"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_tcs)) && (xa_air_opt_st_count_callee(fn_tcs, "h_tc_self") >= int64_t{1})),
      "h-inline-no-self-tailcall"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_inlc)) &&
        (xa_air_opt_st_count_op(fn_inlc, "call") == int64_t{1}) &&
        (al_len(xa_air_fn_blocks(fn_inlc)) >= int64_t{5}) &&
        (xa_air_opt_st_count_op(fn_inlc, "h.fx.add") == int64_t{1})),
      "h-inline-leaf-multiblk"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_inlrj,
        [&]() -> AlVal {
          return ((xa_air_opt_st_count_op(fn_inlrj, "call") == int64_t{1}) &&
            al_equal(xa_air_v_op_arg1(al_head(xa_air_inst_args(xa_air_opt_st_find_inst(fn_inlrj, "call")))), "h_inl_loop"));
        }
      ),
      "h-inline-reject-loop-accept-mv"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_fxshr)) && (xa_air_opt_st_count_op(fn_fxshr, "h.check") == int64_t{1})),
      "h-fxshr-add-fix"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_inls)) && (xa_air_opt_st_count_op(fn_inls, "call") == int64_t{1})),
      "h-inline-no-self"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_inlio)) && (xa_air_opt_st_count_op(fn_inlio, "call") == int64_t{0})),
      "h-inline-caps-ok"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_cap_rej)) && (xa_air_opt_st_count_op(fn_cap_rej, "call") == int64_t{1})),
      "h-inline-caps-reject"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_rtf)) && (xa_air_opt_st_count_op(fn_rtf, "h.check") == int64_t{0})),
      "h-rt-proven-facts"
    )
  );
}

/// Check AIR-L numeric and tagged-value rewrites in suite order.
// local
[[nodiscard]] AlVal xa_air_opt_st_l_numeric_checks(auto fn_ltg, auto fn_lff, auto fn_lfb, auto fn_lss, auto fn_lsd, auto fn_las, auto fn_ltc) {
  return al_list(
    xa_air_opt_st_check(
      ((!al_is_null(fn_ltg)) &&
        (xa_air_opt_st_count_op(fn_ltg, "l.and") == int64_t{0}) &&
        (al_len(xa_air_fn_blocks(fn_ltg)) == int64_t{1})),
      "l-tag-valbits-and7"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_lff)) && (xa_air_opt_st_count_op(fn_lff, "l.load") == int64_t{0})),
      "l-f64-box-fwd"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_lfb)) && (xa_air_opt_st_count_op(fn_lfb, "l.load") == int64_t{1})),
      "l-f64-box-barrier"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_lss)) &&
        (xa_air_opt_st_count_op(fn_lss, "l.sar") == int64_t{1}) &&
        (xa_air_opt_st_count_op(fn_lss, "l.shl") == int64_t{1})),
      "l-sar-shl-61"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_lsd)) &&
        (xa_air_opt_st_count_op(fn_lsd, "l.sdiv") == int64_t{0}) &&
        (xa_air_opt_st_count_op(fn_lsd, "l.srem") == int64_t{0}) &&
        (xa_air_opt_st_count_op(fn_lsd, "l.mulh") == int64_t{3}) &&
        (xa_air_opt_st_count_op(fn_lsd, "l.and") == int64_t{0})),
      "l-sdivrem-sr-tag0"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_las)) &&
        (xa_air_opt_st_count_op(fn_las, "l.add") == int64_t{3}) &&
        (xa_air_opt_st_count_op(fn_las, "l.sub") == int64_t{1})),
      "l-add-sub-reassoc"
    ),
    xa_air_opt_st_check(
      ((!al_is_null(fn_ltc)) &&
        (xa_air_opt_st_count_op(fn_ltc, "l.val.bits") == int64_t{1}) &&
        (xa_air_opt_st_count_op(fn_ltc, "l.and") == int64_t{1})),
      "l-tag-cse-at-join"
    )
  );
}

/// Check value numbering, edge facts, and jump threading across both IR levels in suite order.
// local
[[nodiscard]] AlVal xa_air_opt_st_edge_checks(auto fn_gvh, auto fn_gvf, auto fn_gvg, auto fn_gvs, auto fn_gva, auto fn_gvi, auto fn_jtj, auto fn_jtloop, auto fn_ccc, auto fn_eqf, auto fn_gvv, auto fn_jtl, auto fn_crt) {
  return al_list(
    xa_air_opt_st_check(
      al_and(
        fn_gvh,
        [&]() -> AlVal {
          return (xa_air_opt_st_count_op(fn_gvh, "h.car") == int64_t{1});
        }
      ),
      "h-gvn-diamond"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_gvf,
        [&]() -> AlVal {
          return ((xa_air_opt_st_count_op(fn_gvf, "h.is") == int64_t{1}) &&
            (xa_air_opt_st_count_op(fn_gvf, "h.eq") == int64_t{1}));
        }
      ),
      "h-gvn-false-edge"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_gvg,
        [&]() -> AlVal {
          return ((xa_air_opt_st_count_op(fn_gvg, "l.ult") == int64_t{1}) &&
            al_is_null(al_get(xa_air_fn_blkidx(fn_gvg), "wrong")));
        }
      ),
      "l-gvn-both-bounds-edges"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_gvs,
        [&]() -> AlVal {
          return (xa_air_opt_st_count_op(fn_gvs, "l.load") == int64_t{2});
        }
      ),
      "l-gvn-mutable-load"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_gva,
        [&]() -> AlVal {
          return (xa_air_opt_st_count_op(fn_gva, "l.val.bits") == int64_t{2});
        }
      ),
      "l-gvn-safepoint-arm"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_gvi,
        [&]() -> AlVal {
          return (xa_air_opt_st_count_op(fn_gvi, "l.load.imm") == int64_t{1});
        }
      ),
      "l-gvn-immutable-load"
    ),
    xa_air_opt_st_check(
      al_and(
        xa_air_opt_st_false_edge_bypassed_p(fn_jtj, "entry", "notp", "empty"),
        [&]() -> AlVal {
          return (xa_air_opt_st_count_op(fn_jtj, "h.null?") == int64_t{1});
        }
      ),
      "h-jt-decided-nil-edge"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_jtloop,
        [&]() -> AlVal {
          return al_equal(xa_air_opt_st_jump_target(fn_jtloop, "body"), "head");
        }
      ),
      "h-jt-unannotated-loop"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_ccc,
        [&]() -> AlVal {
          return (xa_air_opt_st_count_attr(fn_ccc, "h.car", "k0", "pair") == int64_t{1});
        }
      ),
      "h-cdr-non-nil-pair-src"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_eqf,
        [&]() -> AlVal {
          return (xa_air_opt_st_count_attr(fn_eqf, "h.car", "k0", "pair") == int64_t{1});
        }
      ),
      "h-eq-edge-shares-facts"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_gvv,
        [&]() -> AlVal {
          return (xa_air_opt_st_count_op(fn_gvv, "l.load") == int64_t{1});
        }
      ),
      "l-gvn-val-base-load"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_jtl,
        [&]() -> AlVal {
          return (al_is_null(al_get(xa_air_fn_blkidx(fn_jtl), "j")) &&
            (xa_air_opt_st_count_op(fn_jtl, "l.eq") == int64_t{2}));
        }
      ),
      "l-jt-paramless-join"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_crt,
        [&]() -> AlVal {
          return (xa_air_opt_st_count_op(fn_crt, "h.cdr") == int64_t{1});
        }
      ),
      "h-caret-ssa-names"
    ),
    xa_air_opt_st_check(xa_air_opt_st_jt_bigint_p(), "jt-bigint-words"),
    xa_air_opt_st_check(xa_air_opt_st_jt_fix_word_p(), "jt-fix-word-masks"),
    xa_air_opt_st_check(xa_air_opt_st_jt_narrow_p(), "jt-narrow-int-no-fold"),
    xa_air_opt_st_check(xa_air_opt_st_jt_wide_join_p(), "jt-wide-join-region-walk"),
    xa_air_opt_st_check(xa_air_opt_st_jt_merge_use_p(), "jt-merge-use-not-threaded"),
    xa_air_opt_st_check(xa_air_opt_st_refold_e2e_p(), "h-refold-single-pred-kind"),
    xa_air_opt_st_check(xa_air_opt_st_jt_entry_other_p(), "jt-entry-other-not-threaded"),
    xa_air_opt_st_check(xa_air_opt_st_refold_cascade_p(), "h-refold-cascade-fixpoint"),
    xa_air_opt_st_check(xa_air_opt_st_refold_repeat_p(), "h-refold-repeat-after-cfold"),
    xa_air_opt_st_check(xa_air_opt_st_facts_dead_edge_p(), "h-facts-dead-edge-joins")
  );
}

/// Check AIR-L block simplification and the diamond fusion safety gates in suite order.
// local
[[nodiscard]] AlVal xa_air_opt_st_cfg_checks(auto fn_zb, auto fn_invp, auto fn_mch, auto fn_mcs, auto lenof_ld) {
  return al_list(
    xa_air_opt_st_check(
      al_and(
        fn_zb,
        [&]() -> AlVal {
          return ((xa_air_opt_st_count_op(fn_zb, "l.zext") == int64_t{0}) &&
            (xa_air_opt_st_count_op(fn_zb, "l.eq") == int64_t{0}));
        }
      ),
      "l-zext-b1-cmp"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_invp,
        [&]() -> AlVal {
          return (xa_list_len(xa_air_blk_params(al_at_c<1>(xa_air_fn_blocks(fn_invp)))) == int64_t{1});
        }
      ),
      "l-inv-bparam-elim"
    ),
    xa_air_opt_st_check(
      al_and(fn_mch, [&]() -> AlVal { return (al_len(xa_air_fn_blocks(fn_mch)) == int64_t{1}); }),
      "l-merge-chain-1blk"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_mcs,
        [&]() -> AlVal {
          return (!(al_is_null(al_get(xa_air_fn_blkidx(fn_mcs), "cold_dst"))));
        }
      ),
      "l-merge-cold-kept"
    ),
    xa_air_opt_st_check(
      al_and(
        lenof_ld,
        [&]() -> AlVal {
          return xa_air_opt_list_has_eq_p(xa_air_inst_facts(lenof_ld), al_list("len-of", "x"));
        }
      ),
      "l-sc-lenof-renamed"
    ),
    xa_air_opt_st_check(xa_air_opt_st_long_chain_p(), "l-sc-chain68"),
    xa_air_opt_st_check(xa_air_opt_st_w8_opt_p(), "w8-h-jt-pre-nan-l-fuse-dia"),
    xa_air_opt_st_check(xa_air_opt_st_w8_fd_gates_p(), "w8-l-fuse-dia-safety-gates")
  );
}

/// Check end-to-end verification and optimizer boundary cases in suite order.
// local
[[nodiscard]] AlVal xa_air_opt_st_e2e_checks(auto e2e_hv, auto e2e_lv, auto eff_results) {
  const auto eff_v = al_head(eff_results);
  const auto fn_eff_unpriv = al_tail(eff_results);
  return al_list(
    xa_air_opt_st_check((!al_is_null(al_head(e2e_hv))), "e2e-h-verify"),
    xa_air_opt_st_check((!al_is_null(al_head(e2e_lv))), "e2e-l-verify"),
    xa_air_opt_st_check(
      ((!al_is_null(al_head(eff_v))) &&
        (!al_is_null(fn_eff_unpriv)) &&
        (xa_air_fn_effects(fn_eff_unpriv) == int64_t{127})),
      "l-unpriv-callrt-no-eff-forge"
    ),
    xa_air_opt_st_check(
      [&]() -> AlVal {
        const auto er = xa_air_opt_blks_rpo_opt(std::vector<AlVal>{}, nullptr, nullptr);
        return (al_is_null(al_head(er)) && (xa_air_opt_rn_count(al_tail(er)) == int64_t{0}));
      }(),
      "rpo-empty-blocks"
    ),
    xa_air_opt_st_check(xa_air_opt_st_hcase_kept_p(), "h-l-hcase-targets-kept")
  );
}

/// Check that known runtime returns lose their guards without misclassifying byte strings or wide integers.
// local
[[nodiscard]] AlVal xa_air_opt_st_ffi_facts_p() {
  const auto p = xa_air_parse_str(al_cat("(air-module ffi_facts (func f ((p val) (q val) (n val)) -> (val val val val) ", "(attrs (effects read write alloc move hp trap div sync)) (block entry ((p val) (q val) (n val)) ", "(= (a val) (call.rt (sym rt_b_bytes_find_json_special) p q n)) (= (aa val) (h.check (kind fix) a)) ", "(= (b val) (call.rt (sym rt_ffi_read_u8) p q)) (= (bb val) (h.check (kind fix) b)) ", "(= (c val) (call.rt (sym rt_ffi_memcpy) p q n)) (= (cc val) (h.check (kind fix) c)) ", "(= (d val) (call.rt (sym rt_b_bytes_byte) n)) (= (dd val) (h.check (kind string) d)) ", "(ret aa bb cc dd))))"));
  const auto r = al_if(al_truthy(xa_air_err_p(p)), [&]() { return p; }, [&]() { return xa_air_opt_h_mod(al_tail(p)); });
  const auto fn = al_if(al_truthy(xa_air_err_p(r)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(r), "f"); });
  return al_and(
    fn,
    [&]() -> AlVal {
      return ((xa_air_opt_st_count_op(fn, "h.check") == int64_t{0}) &&
        al_equal(xa_air_opt_h_rt_proven_fact("rt_b_bytes_byte"), sexp("kind", "string")) &&
        al_is_null(xa_air_opt_h_rt_proven_fact("rt_ffi_read_i64")) &&
        al_is_null(xa_air_opt_h_rt_proven_fact("rt_ffi_ptr_add")) &&
        al_is_null(xa_air_opt_h_rt_proven_fact("rt_ffi_read_cstr")) &&
        al_is_null(xa_air_opt_h_rt_proven_fact("rt_b_bytes_i64_at")) &&
        al_is_null(xa_air_opt_h_rt_proven_fact("rt_b_bytes_u64_at")));
    }
  );
}

/// Test tag-mask and comparison elimination through bitwise operations and dynamic left shifts.
// local
[[nodiscard]] AlVal xa_air_opt_st_ffi_tag0_p() {
  const auto p = xa_air_parse_str(al_cat("(air-module tag0_bits (func f ((x i64) (y i64)) -> (i64) (block entry ((x i64) (y i64)) ", "(= (a i64) (l.shl x (i 3))) (= (b i64) (l.shl y (i 4))) ", "(= (c i64) (l.or a b)) (= (d i64) (l.xor c b)) ", "(= (e i64) (l.and d y)) (= (f0 i64) (l.mul e x)) (= (g i64) (l.shl f0 y)) ", "(= (mask i64) (l.and g (i 7))) (= (ok b1) (l.eq mask (i 0))) ", "(br ok good bad)) (block good () (ret g)) (block bad () (ret y))))"));
  const auto r = al_if(al_truthy(xa_air_err_p(p)), [&]() { return p; }, [&]() { return xa_air_opt_l_mod(al_tail(p)); });
  const auto fn = al_if(al_truthy(xa_air_err_p(r)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(r), "f"); });
  return al_and(
    fn,
    [&]() -> AlVal {
      return ((xa_air_opt_st_count_op(fn, "l.and") == int64_t{1}) &&
        (xa_air_opt_st_count_op(fn, "l.eq") == int64_t{0}));
    }
  );
}

/// Run the same guard diamond with or without an intervening effect on one arm.
// local
[[nodiscard]] AlVal xa_air_opt_st_ffi_sandbox_p(auto cmp, auto arm, auto loads) {
  const auto p = xa_air_parse_str(al_cat("(air-module sb_guard ", (al_string_eq_at(arm, int64_t{0}, "(l.tc.store") ? "(attrs privileged) " : ""), "(func f ((x i64) (flag b1) (ptr0 ptr)) -> (i64) ", "(attrs (effects read write alloc move hp trap div sync)) (block entry ((x i64) (flag b1) (ptr0 ptr)) ", "(= (sb i64) (l.tc.load (type i64) (sym sandbox))) (= (s b1) (l.eq sb (i 2))) (br s cold fast)) ", "(block fast () (= (p b1) (", cmp, " x (i 0))) (br p split cold)) ", "(block split () (br flag dirty clean)) (block dirty () ", arm, " (jump join)) ", "(block clean () (jump join)) (block join () ", "(= (p2 b1) (", cmp, " x (i 0))) (br p2 check cold)) ", "(block check () (= (sb2 i64) (l.tc.load (type i64) (sym sandbox))) ", "(= (s2 b1) (l.eq sb2 (i 2))) (br s2 cold done)) ", "(block cold () (ret (i 0))) (block done () (ret (i 1)))))"));
  const auto r = al_if(al_truthy(xa_air_err_p(p)), [&]() { return p; }, [&]() { return xa_air_opt_l_mod(al_tail(p)); });
  const auto fn = al_if(al_truthy(xa_air_err_p(r)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(r), "f"); });
  return al_and(
    fn,
    [&]() -> AlVal {
      return al_and(
        (xa_air_opt_st_count_op(fn, "l.tc.load") == loads),
        [&]() -> AlVal {
          return al_and(
            (xa_air_opt_st_count_op(fn, "l.eq") == loads),
            [&]() -> AlVal {
              return al_and(
                ((loads == int64_t{2}) || (xa_air_opt_st_count_op(fn, cmp) == int64_t{1})),
                [&]() -> AlVal {
                  return al_head(xa_air_verify_mod_opts(al_tail(r), true));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// A catch handler and a loop header reached after a call both need a fresh sandbox read.
// local
[[nodiscard]] AlVal xa_air_opt_st_ffi_sandbox_abnormal_p() {
  const auto p = xa_air_parse_str(al_cat("(air-module sb_paths ", "(func catches () -> (i64) (attrs (effects read write alloc move hp trap div sync)) ", "(block entry () (= (s i64) (l.tc.load (type i64) (sym sandbox))) ", "(h.catch.enter (blk handler0)) (call.rt (sym rt_sandbox_tick)) (h.catch.exit) (ret s)) ", "(block handler0 ((err val)) (attrs handler) ", "(= (s2 i64) (l.tc.load (type i64) (sym sandbox))) (ret s2))) ", "(func loops ((again b1)) -> (i64) (attrs (effects read write alloc move hp trap div sync)) ", "(block entry ((again b1)) (= (s i64) (l.tc.load (type i64) (sym sandbox))) ", "(= (c b1) (l.eq s (i 2))) (br c cold loop)) ", "(block loop () (= (s2 i64) (l.tc.load (type i64) (sym sandbox))) ", "(= (d b1) (l.eq s2 (i 2))) (br d cold go)) ", "(block go () (br again back done)) (block back () (call.rt (sym rt_sandbox_tick)) (jump loop)) ", "(block cold () (ret (i 2))) (block done () (ret (i 0)))))"));
  const auto r = al_if(al_truthy(xa_air_err_p(p)), [&]() { return p; }, [&]() { return xa_air_opt_l_mod(al_tail(p)); });
  const auto h = al_if(al_truthy(xa_air_err_p(r)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(r), "catches"); });
  const auto l = al_if(al_truthy(xa_air_err_p(r)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(r), "loops"); });
  return al_and(
    h,
    [&]() -> AlVal {
      return al_and(
        l,
        [&]() -> AlVal {
          return ((xa_air_opt_st_count_op(h, "l.tc.load") == int64_t{2}) &&
            (xa_air_opt_st_count_op(l, "l.tc.load") == int64_t{2}));
        }
      );
    }
  );
}

/// Only the canonical one-slot access can share the sandbox key, never an explicit base or another slot/type.
// local
[[nodiscard]] AlVal xa_air_opt_st_ffi_sandbox_key_p() {
  return al_and(
    xa_air_opt_gvn_sandbox_key(
      sexp(sexp(al_sym("imm-type"), "i64"), sexp(al_sym("imm-sym"), "sandbox")),
      nullptr
    ),
    [&]() -> AlVal {
      return (al_is_null(xa_air_opt_gvn_sandbox_key(
          sexp(
            sexp(al_sym("imm-type"), "i64"),
            sexp(al_sym("imm-sym"), "sandbox"),
            sexp(al_sym("var"), "p")
          ),
          nullptr
        )) &&
        al_is_null(xa_air_opt_gvn_sandbox_key(
          sexp(sexp(al_sym("imm-type"), "i32"), sexp(al_sym("imm-sym"), "sandbox")),
          nullptr
        )) &&
        al_is_null(xa_air_opt_gvn_sandbox_key(
          sexp(sexp(al_sym("imm-type"), "i64"), sexp(al_sym("imm-sym"), "fuel")),
          nullptr
        )));
    }
  );
}

/// Check full result binding for valid calls and defensive rejection of malformed guard/arity shapes.
// local
[[nodiscard]] AlVal xa_air_opt_st_mv_inline_p(auto rets, auto dests, auto guard, auto calls) {
  const auto p = xa_air_parse_str(al_cat("(air-module mv_inline (func callee ((c b1) (a val) (b val) (v val)) -> (", rets, ") ", "(block entry ((c b1) (a val) (b val) (v val)) (br c lhs rhs)) ", "(block lhs () (ret a b", (al_equal(rets, "val val") ? "" : " v"), ")) ", "(block rhs () (ret b a", (al_equal(rets, "val val") ? "" : " a"), "))) ", "(func caller ((c b1) (a val) (b val) (v val)) -> (val val) ", "(attrs (effects read write alloc move hp trap div sync)) (block entry ((c b1) (a val) (b val) (v val)) ", "(= (", dests, ") (call (sym callee) c a b v) ", guard, ") (ret r s))))"));
  const auto r = al_if(al_truthy(xa_air_err_p(p)), [&]() { return p; }, [&]() { return xa_air_opt_h_mod(al_tail(p)); });
  const auto fn = al_if(al_truthy(xa_air_err_p(r)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(r), "caller"); });
  return al_and(
    fn,
    [&]() -> AlVal {
      return al_and(
        (xa_air_opt_st_count_op(fn, "call") == calls),
        [&]() -> AlVal {
          return al_or(
            (calls == int64_t{1}),
            [&]() -> AlVal {
              return al_head(xa_air_verify_mod(al_tail(r)));
            }
          );
        }
      );
    }
  );
}

/// Verify AIR-H inliner refuses to inline an `!ffi` callee into a pure (`caps == 0`) caller, while inlining it
/// into an `!ffi` caller (cap-subset soundness + real `(cap ffi)` call.rt acceptance).
// local
[[nodiscard]] AlVal xa_air_opt_st_ffi_cap_isolated_p() {
  const auto src = al_cat("(air-module t (attrs)\n", "  (func f_leaf ((p val) (lo val) (hi val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div) (caps ffi))\n", "    (block entry ((p val) (lo val) (hi val))\n", "      (= (r val) (call.rt (sym rt_ffi_find_json_special) p lo hi) (cap ffi))\n", "      (ret r)))\n", "  (func pure_caller ((p val) (lo val) (hi val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((p val) (lo val) (hi val))\n", "      (= (r val) (call (sym f_leaf) p lo hi))\n", "      (ret r)))\n", "  (func ffi_caller ((p val) (lo val) (hi val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div) (caps ffi))\n", "    (block entry ((p val) (lo val) (hi val))\n", "      (= (r val) (call (sym f_leaf) p lo hi))\n", "      (ret r))))\n");
  const auto p = xa_air_parse_str(src);
  const auto m = al_if(al_truthy(xa_air_err_p(p)), [&]() { return nullptr; }, [&]() { return xa_air_opt_h_inline_mod(al_tail(p)); });
  const auto fp = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "pure_caller"); });
  const auto ff = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "ffi_caller"); });
  return al_and(
    fp,
    [&]() -> AlVal {
      return al_and(
        ff,
        [&]() -> AlVal {
          return ((xa_air_opt_st_count_op(fp, "call") == int64_t{1}) &&
            (xa_air_opt_st_count_op(ff, "call") == int64_t{0}) &&
            (xa_air_opt_st_count_op(ff, "call.rt") == int64_t{1}));
        }
      );
    }
  );
}

/// Backtrace-frame regression: `xa-air-opt-h-inline-mod` (the default, JIT, AArch64 and ACR pipelines) keeps a callee
/// whose non-tail direct call keeps its frame live (`kf_wrap` stays called, so `kf_wrap` shows in backtraces raised
/// under `kf_slow`), still splices a tailcall-only fast path (`kf_tc`), while the x86-64 `-O2` M4b path inlines both.
// local
[[nodiscard]] AlVal xa_air_opt_st_keep_frames_p() {
  const auto src = al_cat("(air-module kf ", "(func kf_slow ((x val)) -> (val) (attrs noinline) (block entry ((x val)) (ret x))) ", "(func kf_wrap ((x val)) -> (val) (block entry ((x val)) ", "(= (r val) (call (sym kf_slow) x)) (= (c val) (h.cons x r)) (ret c))) ", "(func kf_tc ((x val)) -> (val) (block entry ((x val)) (= (n b1) (h.null? x)) (br n fast cold)) ", "(block fast () (ret x)) (block cold () (tailcall (sym kf_slow) x))) ", "(func kf_caller ((x val)) -> (val val) (attrs (effects read write alloc move hp trap div)) ", "(block entry ((x val)) (= (a val) (call (sym kf_wrap) x)) (= (b val) (call (sym kf_tc) x)) (ret a b))))");
  const auto p = xa_air_parse_str(src);
  const auto m1 = al_if(al_truthy(xa_air_err_p(p)), [&]() { return nullptr; }, [&]() { return xa_air_opt_h_inline_mod(al_tail(p)); });
  const auto f1 = al_if(al_is_null(m1), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m1, "kf_caller"); });
  const auto fs2 = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(p))) {
      return nullptr;
    } else {
      return xa_air_opt_h_inline_m4b_fns(
        xa_air_mod_funcs(al_tail(p)),
        xa_air_opt_h_inline_build_data_kinds(xa_air_mod_data(al_tail(p)), AlMap{})
      );
    }
  }();
  const auto f2 = xa_air_opt_st_find_fn_loop(fs2, "kf_caller");
  return al_and(
    f1,
    [&]() -> AlVal {
      return al_and(
        f2,
        [&]() -> AlVal {
          return ((xa_air_opt_st_count_callee(f1, "kf_wrap") == int64_t{1}) &&
            (xa_air_opt_st_count_callee(f1, "kf_tc") == int64_t{0}) &&
            (xa_air_opt_st_count_callee(f2, "kf_wrap") == int64_t{0}) &&
            (xa_air_opt_st_count_callee(f2, "kf_tc") == int64_t{0}));
        }
      );
    }
  );
}

/// W8A regression: `xa-air-opt-h-fn-slot-fix-build` proves every slot fix for a mv helper whose only `ret`
/// returns fixnum-fitting `imm-i` operands (soundness positive); a mixed-ret helper where one slot returns
/// `nil` leaves that slot unproven (soundness negative).
// local
[[nodiscard]] AlVal xa_air_opt_st_w8a_fn_fix_map_p() {
  const auto src = al_cat("(air-module w8a_fix ", "(func mv_fix ((x i64)) -> (val val) ", "(block entry ((x i64)) (ret (i 1) (i 2)))) ", "(func mv_mix ((x i64)) -> (val val) ", "(block entry ((x i64)) (= (c b1) (l.eq x (i 0))) (br c t0 f0)) ", "(block t0 () (ret (i 3) (i 4))) ", "(block f0 () (ret (i 5) nil))))");
  const auto p = xa_air_parse_str(src);
  const auto mod = al_if(al_truthy(xa_air_err_p(p)), [&]() { return nullptr; }, [&]() { return al_tail(p); });
  const auto funcs = al_if(al_is_null(mod), [&]() { return nullptr; }, [&]() { return xa_air_mod_funcs(mod); });
  const auto fm = al_if(al_is_null(funcs), [&]() { return AlMap{}; }, [&]() { return xa_air_opt_h_fn_slot_fix_build(funcs); });
  const auto fix_bs = al_get(fm, "mv_fix");
  const auto mix_bs = al_get(fm, "mv_mix");
  const auto csrc = al_cat("(air-module w8a_chain ", "(func f0 ((x i64)) -> (val val) (block e ((x i64)) (= (c b1) (l.eq x (i 0))) (br c t0 f0b)) (block t0 () (ret (i 1) (i 2))) (block f0b () (tailcall (sym f1) x))) ", "(func f1 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f2) x))) ", "(func f2 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f3) x))) ", "(func f3 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f4) x))) ", "(func f4 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f5) x))) ", "(func f5 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f6) x))) ", "(func f6 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f7) x))) ", "(func f7 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f8) x))) ", "(func f8 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f9) x))) ", "(func f9 ((x i64)) -> (val val) (block e ((x i64)) (ret (i 1) nil))))");
  const auto cp = xa_air_parse_str(csrc);
  const auto cfm = al_if(al_truthy(xa_air_err_p(cp)), [&]() { return nullptr; }, [&]() { return xa_air_opt_h_fn_slot_fix_build(xa_air_mod_funcs(al_tail(cp))); });
  const auto f0_bs = al_if(al_is_null(cfm), [&]() { return sexp(true, true); }, [&]() { return al_get(cfm, "f0"); });
  return ((!al_is_null(fix_bs)) &&
    (!al_is_null(mix_bs)) &&
    al_equal(fix_bs, sexp(true, true)) &&
    al_equal(mix_bs, sexp(true, nullptr)) &&
    (al_is_null(f0_bs) || (!(al_truthy(al_nth(int64_t{1}, f0_bs))))));
}

/// W8A regression: `xa-air-opt-l-sbpos-init-fix-v-params` seeds entry fix-v from (facts fix) params.
// local
[[nodiscard]] AlVal xa_air_opt_st_w8a_init_fix_v_p() {
  const auto m = xa_air_opt_l_sbpos_init_fix_v_params(
    sexp(
      sexp("p", al_sym("i64"), sexp("fix")),
      sexp("q", al_sym("i64")),
      sexp("r", al_sym("val"), sexp("kind", "vec"))
    ),
    AlMap{}
  );
  return ((al_len(m) == int64_t{1}) && al_has(m, "p"));
}

/// W8A regression: new FFI builtins (`rt_ffi_scan_copy_json_str`, `rt_ffi_parse_i64_to`,
/// `rt_ffi_parse_f64_to`) propagate nz facts on their pointer slots (slots 0 and 3).
// local
[[nodiscard]] AlVal xa_air_opt_st_w8a_rt_nz_args_p() {
  const auto args = al_list(
    al_list(al_sym("imm-sym"), "rt_ffi_scan_copy_json_str"),
    al_list(al_sym("var"), "p"),
    al_list(al_sym("var"), "i"),
    al_list(al_sym("var"), "n"),
    al_list(al_sym("var"), "dst"),
    al_list(al_sym("var"), "cap"),
    al_list(al_sym("var"), "pos")
  );
  const auto m = xa_air_opt_l_sbpos_rt_nz_args("rt_ffi_scan_copy_json_str", args, AlMap{}, AlMap{});
  const auto args2 = al_list(
    al_list(al_sym("imm-sym"), "rt_ffi_parse_i64_to"),
    al_list(al_sym("var"), "src"),
    al_list(al_sym("var"), "i"),
    al_list(al_sym("var"), "n"),
    al_list(al_sym("var"), "out"),
    al_list(al_sym("var"), "neg")
  );
  const auto m2 = xa_air_opt_l_sbpos_rt_nz_args("rt_ffi_parse_i64_to", args2, AlMap{}, AlMap{});
  const auto args3 = al_list(
    al_list(al_sym("imm-sym"), "rt_ffi_parse_f64_to"),
    al_list(al_sym("var"), "src"),
    al_list(al_sym("var"), "i"),
    al_list(al_sym("var"), "n"),
    al_list(al_sym("var"), "out"),
    al_list(al_sym("var"), "neg")
  );
  const auto m3 = xa_air_opt_l_sbpos_rt_nz_args("rt_ffi_parse_f64_to", args3, AlMap{}, AlMap{});
  return (al_has(m, "p") &&
    al_has(m, "dst") &&
    (al_len(m) == int64_t{2}) &&
    al_has(m2, "src") &&
    al_has(m2, "out") &&
    (al_len(m2) == int64_t{2}) &&
    al_has(m3, "src") &&
    al_has(m3, "out") &&
    (al_len(m3) == int64_t{2}));
}

/// W8A regression: the `l.gt > 0` guard on a `(p i64)` param with `(facts fix)` folds to a b1 constant after
/// a gated FFI runtime call, because init-fix-v is now seeded from parameter facts.
// local
[[nodiscard]] AlVal xa_air_opt_st_w8a_sbpos_param_fold_p() {
  const auto src = al_cat("(air-module w8a_fold ", "(func f ((p i64 fix) (lo i64) (hi i64)) -> (i64) ", "(attrs (effects read write alloc move hp trap div sync) (caps ffi)) ", "(block entry ((p i64 fix) (lo i64) (hi i64)) ", "(= (sb i64) (l.tc.load (type i64) (sym sandbox))) ", "(= (s b1) (l.eq sb (i 2))) (br s cold fast)) ", "(block fast () (= (r0 val) (call.rt (sym rt_ffi_skip_json_ws) p lo hi) (cap ffi)) ", "(= (pb i64) (l.val.bits p)) (= (gt b1) (l.gt pb (i 0))) (br gt use cold)) ", "(block use () (ret (i 1))) (block cold () (ret (i 0)))))");
  const auto p = xa_air_parse_str(src);
  const auto r = al_if(al_truthy(xa_air_err_p(p)), [&]() { return p; }, [&]() { return xa_air_opt_l_mod(al_tail(p)); });
  const auto fn = al_if(al_truthy(xa_air_err_p(r)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(r), "f"); });
  return al_and(
    fn,
    [&]() -> AlVal {
      return al_and(
        (xa_air_opt_st_count_op(fn, "l.gt") == int64_t{0}),
        [&]() -> AlVal {
          return al_head(xa_air_verify_mod_opts(al_tail(r), true));
        }
      );
    }
  );
}

/// W9A: `l.store` + gated `call.rt` preserves both `sb-not2` and `nz`, folding second guards.
// local
[[nodiscard]] AlVal xa_air_opt_st_w9a_store_preserves_sb_p() {
  return xa_air_opt_st_ffi_sandbox_p(
    "l.gt",
    "(l.store (type i64) ptr0 (i 0) x) (= (q val) (call.rt (sym rt_ffi_write_i64) x x x))",
    int64_t{1}
  );
}

/// W9A negative: `l.tc.store` STILL kills `sb-not2` (delegates to existing ffi-guard-tc-store-diamond).
// local
[[nodiscard]] AlVal xa_air_opt_st_w9a_tc_store_kills_sb_p() {
  return xa_air_opt_st_ffi_sandbox_p(
    "l.gt",
    "(l.tc.store (type i64) (sym sandbox) x)",
    int64_t{2}
  );
}

/// W9A: `rt_ffi_write_i64` with non-zero offset unconditionally marks `p1` as `nz`.
// local
[[nodiscard]] AlVal xa_air_opt_st_w9a_nz_unconditional_p() {
  const auto args = al_list(
    al_list(al_sym("imm-sym"), "rt_ffi_write_i64"),
    al_list(al_sym("var"), "p"),
    al_list(al_sym("var"), "off"),
    al_list(al_sym("var"), "v")
  );
  const auto m = xa_air_opt_l_sbpos_rt_nz_args("rt_ffi_write_i64", args, AlMap{}, AlMap{});
  const auto args2 = al_list(
    al_list(al_sym("imm-sym"), "rt_ffi_ptr_add"),
    al_list(al_sym("var"), "q"),
    al_list(al_sym("var"), "d")
  );
  const auto m2 = xa_air_opt_l_sbpos_rt_nz_args("rt_ffi_ptr_add", args2, AlMap{}, AlMap{});
  return (al_has(m, "p") &&
    (al_len(m) == int64_t{1}) &&
    al_has(m2, "q") &&
    (al_len(m2) == int64_t{1}));
}

/// W9A positive: `(facts fix)` param and `rt_ffi_scan_copy_json_str` return fold `(l.eq (l.and (l.val.bits v) 7) 0)` to true.
// local
[[nodiscard]] AlVal xa_air_opt_st_w9a_fix_tag_fold_p() {
  const auto src = "(air-module w9a_fixtag (func f ((p i64 fix)) -> (i64) (attrs (effects read trap)) (block entry ((p i64 fix)) (= (vb i64) (l.val.bits p)) (= (a7 i64) (l.and vb (i 7))) (= (tg b1) (l.eq a7 (i 0))) (br tg ok cold)) (block ok () (ret (i 1))) (block cold () (ret (i 0)))) (func g ((a val) (b val) (c val) (d val) (e val) (h val)) -> (i64) (attrs (effects read write trap)) (block entry ((a val) (b val) (c val) (d val) (e val) (h val)) (= (rv val) (call.rt (sym rt_ffi_scan_copy_json_str) a b c d e h)) (jump (join rv))) (block join ((jv val fix)) (= (rb i64) (l.val.bits jv)) (= (a7 i64) (l.and rb (i 7))) (= (tg b1) (l.eq a7 (i 0))) (br tg ok cold)) (block ok () (ret (i 1))) (block cold () (ret (i 0)))))";
  const auto p = xa_air_parse_str(src);
  const auto r = al_if(al_truthy(xa_air_err_p(p)), [&]() { return p; }, [&]() { return xa_air_opt_l_mod(al_tail(p)); });
  const auto fn = al_if(al_truthy(xa_air_err_p(r)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(r), "f"); });
  const auto gn = al_if(al_truthy(xa_air_err_p(r)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(r), "g"); });
  return al_and(
    fn,
    [&]() -> AlVal {
      return al_and(
        gn,
        [&]() -> AlVal {
          return al_and(
            (xa_air_opt_st_count_op(fn, "l.and") == int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                (xa_air_opt_st_count_op(gn, "l.and") == int64_t{0}),
                [&]() -> AlVal {
                  return al_head(xa_air_verify_mod_opts(al_tail(r), true));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// W9A: `(l.ne (l.and (l.val.bits v) 7) 0)` folds to false when v is known fix.
// local
[[nodiscard]] AlVal xa_air_opt_st_w9a_nfix_tag_fold_p() {
  const auto src = "(air-module w9a_nfix (func f ((p i64 fix)) -> (i64) (attrs (effects read trap)) (block entry ((p i64 fix)) (= (pb i64) (l.val.bits p)) (= (a7 i64) (l.and pb (i 7))) (= (tg b1) (l.ne a7 (i 0))) (br tg cold done)) (block done () (ret (i 1))) (block cold () (ret (i 0)))))";
  const auto p = xa_air_parse_str(src);
  const auto r = al_if(al_truthy(xa_air_err_p(p)), [&]() { return p; }, [&]() { return xa_air_opt_l_mod(al_tail(p)); });
  const auto fn = al_if(al_truthy(xa_air_err_p(r)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(r), "f"); });
  return al_and(
    fn,
    [&]() -> AlVal {
      return al_and(
        (xa_air_opt_st_count_op(fn, "l.ne") == int64_t{0}),
        [&]() -> AlVal {
          return al_head(xa_air_verify_mod_opts(al_tail(r), true));
        }
      );
    }
  );
}

/// W9A negative: an unknown `val` param does NOT fold fixnum tag checks.
// local
[[nodiscard]] AlVal xa_air_opt_st_w9a_unknown_no_fold_p() {
  const auto src = "(air-module w9a_unk (func f ((v val)) -> (i64) (attrs (effects read trap)) (block entry ((v val)) (= (vb i64) (l.val.bits v)) (= (a7 i64) (l.and vb (i 7))) (= (tg b1) (l.eq a7 (i 0))) (br tg done cold)) (block done () (ret (i 1))) (block cold () (ret (i 0)))))";
  const auto p = xa_air_parse_str(src);
  const auto r = al_if(al_truthy(xa_air_err_p(p)), [&]() { return p; }, [&]() { return xa_air_opt_l_mod(al_tail(p)); });
  const auto fn = al_if(al_truthy(xa_air_err_p(r)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(r), "f"); });
  return al_and(
    fn,
    [&]() -> AlVal {
      return al_and(
        (xa_air_opt_st_count_op(fn, "l.eq") == int64_t{1}),
        [&]() -> AlVal {
          return al_head(xa_air_verify_mod_opts(al_tail(r), true));
        }
      );
    }
  );
}

/// W10B positive: diamond join where one arm refines an unknown `val` via a fixnum branch guard and the other
/// passes a fixnum constant folds the join param's redundant fixnum tag check to true and collapses to 1 block (0 l.eq).
// local
[[nodiscard]] AlVal xa_air_opt_st_w10b_join_diamond_p() {
  const auto src = al_cat("(air-module w10b_dia (func f ((x val)) -> (i64) (attrs (effects read trap)) ", "(block entry ((x val)) (= (xb i64) (l.val.bits x)) (= (xa i64) (l.and xb (i 7))) ", "(= (isx b1) (l.eq xa (i 0))) (br isx (join x) armf)) ", "(block armf () (= (c0 val) (h.const (i 42))) (jump (join c0))) ", "(block join ((p val)) (= (pb i64) (l.val.bits p)) (= (pa i64) (l.and pb (i 7))) ", "(= (tg b1) (l.eq pa (i 0))) (br tg ok cold)) ", "(block ok () (ret (i 1))) (block cold () (ret (i 0)))))");
  const auto p = xa_air_parse_str(src);
  const auto r = al_if(al_truthy(xa_air_err_p(p)), [&]() { return p; }, [&]() { return xa_air_opt_l_mod(al_tail(p)); });
  const auto fn = al_if(al_truthy(xa_air_err_p(r)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(r), "f"); });
  return al_and(
    fn,
    [&]() -> AlVal {
      return al_and(
        (xa_air_opt_st_count_op(fn, "l.eq") == int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            (al_len(xa_air_fn_blocks(fn)) == int64_t{1}),
            [&]() -> AlVal {
              return al_head(xa_air_verify_mod_opts(al_tail(r), true));
            }
          );
        }
      );
    }
  );
}

/// W10B positive: loop header whose preheader passes a fixnum and whose backedges pass self-param or l.fix.word
/// folds the loop param's fixnum tag test to true.
// local
[[nodiscard]] AlVal xa_air_opt_st_w10b_join_loop_p() {
  const auto src = al_cat("(air-module w10b_lp (func f ((n i64)) -> (i64) (attrs (effects read trap)) ", "(block entry ((n i64)) (= (z val) (l.fix.word (i 0))) (jump (hdr n z))) ", "(block hdr ((k i64) (p val)) (= (pb i64) (l.val.bits p)) (= (pa i64) (l.and pb (i 7))) ", "(= (tg b1) (l.eq pa (i 0))) (br tg body cold)) ", "(block body () (= (d b1) (l.le k (i 0))) (br d done step)) ", "(block step () (= (k1 i64) (l.sub k (i 1))) (= (e b1) (l.eq k1 (i 1))) ", "(= (p1 val) (l.fix.word (i 8))) (br e (hdr k1 p) (hdr k1 p1))) ", "(block done () (ret (i 1))) (block cold () (ret (i 0)))))");
  const auto p = xa_air_parse_str(src);
  const auto r = al_if(al_truthy(xa_air_err_p(p)), [&]() { return p; }, [&]() { return xa_air_opt_l_mod(al_tail(p)); });
  const auto fn = al_if(al_truthy(xa_air_err_p(r)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(r), "f"); });
  return al_and(
    fn,
    [&]() -> AlVal {
      return al_and(
        (xa_air_opt_st_count_op(fn, "l.and") == int64_t{0}),
        [&]() -> AlVal {
          return al_head(xa_air_verify_mod_opts(al_tail(r), true));
        }
      );
    }
  );
}

/// W10B negative: a loop header with a fixnum preheader but an unproven backedge MUST keep its fixnum tag check
/// (verifying stale loop-header facts from sweep 1 are cleared on non-fix backedges).
// local
[[nodiscard]] AlVal xa_air_opt_st_w10b_bad_backedge_p() {
  const auto src = al_cat("(air-module w10b_neg1 (func f ((n i64) (u val)) -> (i64) (attrs (effects read trap)) ", "(block entry ((n i64) (u val)) (= (z val) (l.fix.word (i 0))) (jump (hdr n z))) ", "(block hdr ((k i64) (p val)) (= (pb i64) (l.val.bits p)) (= (pa i64) (l.and pb (i 7))) ", "(= (tg b1) (l.eq pa (i 0))) (br tg body cold)) ", "(block body () (= (d b1) (l.le k (i 0))) (br d done step)) ", "(block step () (= (k1 i64) (l.sub k (i 1))) (jump (hdr k1 u))) ", "(block done () (ret (i 1))) (block cold () (ret (i 0)))))");
  const auto p = xa_air_parse_str(src);
  const auto r = al_if(al_truthy(xa_air_err_p(p)), [&]() { return p; }, [&]() { return xa_air_opt_l_mod(al_tail(p)); });
  const auto fn = al_if(al_truthy(xa_air_err_p(r)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(r), "f"); });
  return al_and(
    fn,
    [&]() -> AlVal {
      return al_and(
        (xa_air_opt_st_count_op(fn, "l.eq") == int64_t{1}),
        [&]() -> AlVal {
          return al_head(xa_air_verify_mod_opts(al_tail(r), true));
        }
      );
    }
  );
}

/// W10B negative: a loop header with swapped params (p1, p0) from (fix, unknown) MUST keep its fixnum tag check.
// local
[[nodiscard]] AlVal xa_air_opt_st_w10b_swap_params_p() {
  const auto src = al_cat("(air-module w10b_neg2 (func f ((n i64) (u val)) -> (i64) (attrs (effects read trap)) ", "(block entry ((n i64) (u val)) (= (z val) (l.fix.word (i 0))) (jump (hdr n z u))) ", "(block hdr ((k i64) (p0 val) (p1 val)) (= (pb i64) (l.val.bits p0)) (= (pa i64) (l.and pb (i 7))) ", "(= (tg b1) (l.eq pa (i 0))) (br tg body cold)) ", "(block body () (= (d b1) (l.le k (i 0))) (br d done step)) ", "(block step () (= (k1 i64) (l.sub k (i 1))) (jump (hdr k1 p1 p0))) ", "(block done () (ret (i 1))) (block cold () (ret (i 0)))))");
  const auto p = xa_air_parse_str(src);
  const auto r = al_if(al_truthy(xa_air_err_p(p)), [&]() { return p; }, [&]() { return xa_air_opt_l_mod(al_tail(p)); });
  const auto fn = al_if(al_truthy(xa_air_err_p(r)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(r), "f"); });
  return al_and(
    fn,
    [&]() -> AlVal {
      return al_and(
        (xa_air_opt_st_count_op(fn, "l.eq") == int64_t{1}),
        [&]() -> AlVal {
          return al_head(xa_air_verify_mod_opts(al_tail(r), true));
        }
      );
    }
  );
}

/// Collect optimizer regressions for correctly classified runtime returns, FFI guards, and multi-value calls.
// local
[[nodiscard]] AlVal xa_air_opt_st_ffi_mv_checks() {
  return al_list(
    xa_air_opt_st_check(xa_air_opt_st_ffi_facts_p(), "ffi-rt-facts"),
    xa_air_opt_st_check(xa_air_opt_st_ffi_tag0_p(), "ffi-bitwise-tag0"),
    xa_air_opt_st_check(
      xa_air_opt_st_ffi_sandbox_p("l.gt", "", int64_t{1}),
      "ffi-guards-clean-diamond"
    ),
    xa_air_opt_st_check(
      xa_air_opt_st_ffi_sandbox_p("l.ge", "", int64_t{1}),
      "ffi-guards-nonnegative"
    ),
    xa_air_opt_st_check(
      xa_air_opt_st_ffi_sandbox_p("l.gt", "(call.rt (sym rt_sandbox_tick))", int64_t{2}),
      "ffi-guard-call-diamond"
    ),
    xa_air_opt_st_check(
      xa_air_opt_st_ffi_sandbox_p(
        "l.gt",
        "(call.rt (sym rt_ffi_find_json_special) x x x)",
        int64_t{2}
      ),
      "ffi-guard-leaf-rt-call-diamond"
    ),
    xa_air_opt_st_check(xa_air_opt_gvn_key_mem_p("l.load:var:0:i64:p"), "gvn-mem-l-load"),
    xa_air_opt_st_check(xa_air_opt_gvn_key_mem_p("l.loadx:var:0:i64:p"), "gvn-mem-l-loadx"),
    xa_air_opt_st_check(xa_air_opt_gvn_key_mem_p("l.tc.load:sandbox"), "gvn-mem-tc-load"),
    xa_air_opt_st_check(
      (!al_truthy(xa_air_opt_gvn_key_mem_p("l.gt:i0:wp"))),
      "gvn-pure-l-gt"
    ),
    xa_air_opt_st_check(
      (!al_truthy(xa_air_opt_gvn_key_mem_p("l.and:7:wp"))),
      "gvn-pure-l-and"
    ),
    xa_air_opt_st_check(
      (!al_truthy(xa_air_opt_gvn_key_mem_p("l.load.imm:data:0:val:cst"))),
      "gvn-pure-l-load-imm"
    ),
    xa_air_opt_st_check(xa_air_opt_st_ffi_cap_isolated_p(), "ffi-inline-cap-isolated"),
    xa_air_opt_st_check(xa_air_opt_st_keep_frames_p(), "h-inline-keep-frames"),
    xa_air_opt_st_check(
      xa_air_opt_h_inline_leaf_rt_p("rt_ffi_find_json_special"),
      "h-inline-leaf-rt-ffi"
    ),
    xa_air_opt_st_check(
      (!al_truthy(xa_air_opt_h_inline_leaf_rt_p("rt_sandbox_tick"))),
      "h-inline-leaf-rt-not-tick"
    ),
    xa_air_opt_st_check(
      (!al_truthy(xa_air_opt_h_inline_leaf_rt_p("rt_b_char_code_at"))),
      "h-inline-leaf-rt-not-non-ffi"
    ),
    xa_air_opt_st_check(
      xa_air_opt_st_ffi_sandbox_p("l.gt", "(l.store (type i64) ptr0 (i 0) x)", int64_t{1}),
      "ffi-guard-store-diamond"
    ),
    xa_air_opt_st_check(
      xa_air_opt_st_ffi_sandbox_p(
        "l.gt",
        "(l.tc.store (type i64) (sym sandbox) x)",
        int64_t{2}
      ),
      "ffi-guard-tc-store-diamond"
    ),
    xa_air_opt_st_check(xa_air_opt_st_ffi_sandbox_abnormal_p(), "ffi-guard-handler-loop"),
    xa_air_opt_st_check(xa_air_opt_st_ffi_sandbox_key_p(), "ffi-guard-canonical-key"),
    xa_air_opt_st_check(
      xa_air_opt_st_mv_inline_p("val val", "(r val) (s val)", "", int64_t{0}),
      "inline-two-results"
    ),
    xa_air_opt_st_check(
      xa_air_opt_st_mv_inline_p("val val val", "(r val) (s val) (t0 val)", "", int64_t{0}),
      "inline-three-results"
    ),
    xa_air_opt_st_check(
      xa_air_opt_st_mv_inline_p(
        "val val",
        "(r val) (s val)",
        "(attr ret-guard fix)",
        int64_t{1}
      ),
      "inline-ret-guard-kept"
    ),
    xa_air_opt_st_check(
      xa_air_opt_st_mv_inline_p("val val val", "(r val) (s val)", "", int64_t{1}),
      "inline-arity-mismatch"
    ),
    xa_air_opt_st_check(xa_air_opt_st_w8a_fn_fix_map_p(), "w8a-fn-slot-fix-map"),
    xa_air_opt_st_check(xa_air_opt_st_w8a_init_fix_v_p(), "w8a-init-fix-v-params"),
    xa_air_opt_st_check(xa_air_opt_st_w8a_rt_nz_args_p(), "w8a-rt-nz-args-new-ffi"),
    xa_air_opt_st_check(xa_air_opt_st_w8a_sbpos_param_fold_p(), "w8a-sbpos-param-fix-fold"),
    xa_air_opt_st_check(xa_air_opt_st_w9a_store_preserves_sb_p(), "w9a-store-preserves-sb"),
    xa_air_opt_st_check(xa_air_opt_st_w9a_tc_store_kills_sb_p(), "w9a-tc-store-kills-sb"),
    xa_air_opt_st_check(xa_air_opt_st_w9a_nz_unconditional_p(), "w9a-nz-unconditional"),
    xa_air_opt_st_check(xa_air_opt_st_w9a_fix_tag_fold_p(), "w9a-fix-tag-fold"),
    xa_air_opt_st_check(xa_air_opt_st_w9a_nfix_tag_fold_p(), "w9a-nfix-tag-fold"),
    xa_air_opt_st_check(xa_air_opt_st_w9a_unknown_no_fold_p(), "w9a-unknown-no-fold"),
    xa_air_opt_st_check(xa_air_opt_st_w10b_join_diamond_p(), "w10b-join-diamond-fix"),
    xa_air_opt_st_check(xa_air_opt_st_w10b_join_loop_p(), "w10b-join-loop-fix"),
    xa_air_opt_st_check(xa_air_opt_st_w10b_bad_backedge_p(), "w10b-bad-backedge-kept"),
    xa_air_opt_st_check(xa_air_opt_st_w10b_swap_params_p(), "w10b-swap-params-kept"),
    xa_air_opt_st_check(al_is_null(xa_air_wproof_selftest()), "w13c-wproof"),
    xa_air_opt_st_check(xa_word_loop_post_selftest(), "word-loop-post-sound")
  );
}

/// Run the AIR-H, AIR-L, and H-to-L optimizer regressions and report the count or failed labels.
[[nodiscard]] AlVal xa_air_opt_selftest() {
  const auto h_src = xa_air_opt_st_h_src();
  const auto hp = xa_air_parse_str(h_src);
  const auto hr = al_if(al_truthy(xa_air_err_p(hp)), [&]() { return hp; }, [&]() { return xa_air_opt_h_mod(al_tail(hp)); });
  const auto hmod = al_if(al_truthy(xa_air_err_p(hr)), [&]() { return nullptr; }, [&]() { return al_tail(hr); });
  const auto hver = al_if(al_is_null(hmod), [&]() { return al_list(nullptr, al_list("parse/opt error")); }, [&]() { return xa_air_verify_mod(hmod); });
  const auto fn_hf = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_facts"); });
  const auto fn_hn = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_refine_no_hoist"); });
  const auto fn_hc = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_cfold_wrap"); });
  const auto fn_hk = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_catch_keep"); });
  const auto fn_cl = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "catch_leak"); });
  const auto fn_vs = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "vec_subkind"); });
  const auto fn_eq = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_eq_t_sym"); });
  const auto fn_inlc = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_inl_caller"); });
  const auto fn_inls = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_inl_self"); });
  const auto fn_inlio = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_inl_cap_ok"); });
  const auto fn_inlrj = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_inl_rej_multi"); });
  const auto fn_tc_caller = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_tc_caller"); });
  const auto fn_tc_selfc = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_tc_self_caller"); });
  const auto fn_fxshr = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_fxshr_add_fix"); });
  const auto fn_rtf = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_rt_facts"); });
  const auto cl_hnd_insts = al_if(((!al_is_null(fn_cl)) && (al_len(xa_air_fn_blocks(fn_cl)) >= int64_t{2})), [&]() { return xa_air_blk_insts(al_at_c<1>(xa_air_fn_blocks(fn_cl))); }, [&]() { return nullptr; });
  const auto cl_hnd_chk_kept = ((!al_is_null(cl_hnd_insts)) &&
    (xa_air_opt_st_count_op_insts(
      cl_hnd_insts,
      int64_t{0},
      al_len(cl_hnd_insts),
      "h.check",
      int64_t{0}
    ) == int64_t{1}));
  const auto eq_insts = al_if(((!al_is_null(fn_eq)) && (al_len(xa_air_fn_blocks(fn_eq)) >= int64_t{1})), [&]() { return xa_air_blk_insts(al_at_c<0>(xa_air_fn_blocks(fn_eq))); }, [&]() { return nullptr; });
  const auto refined_flist = al_list(al_list("kind", "vec"), al_list("kind", "raw-f64-struct"));
  const auto fx_inst = al_if(al_is_null(fn_hf), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_inst(fn_hf, "h.fx.add"); });
  const auto cons_inst = al_if(al_is_null(fn_hf), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_inst(fn_hf, "h.cons"); });
  const auto vec_inst = al_if(al_is_null(fn_hf), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_inst(fn_hf, "h.vec.new"); });
  const auto l_src = xa_air_opt_st_l_src();
  const auto lp = xa_air_parse_str(l_src);
  const auto lr = al_if(al_truthy(xa_air_err_p(lp)), [&]() { return lp; }, [&]() { return xa_air_opt_l_mod(al_tail(lp)); });
  const auto lmod = al_if(al_truthy(xa_air_err_p(lr)), [&]() { return nullptr; }, [&]() { return al_tail(lr); });
  const auto lver = al_if(al_is_null(lmod), [&]() { return al_list(nullptr, al_list("parse/opt error")); }, [&]() { return xa_air_verify_mod(lmod); });
  const auto fn_ls = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_sr_tag0"); });
  const auto fn_lc = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_coalesce_ok"); });
  const auto fn_lb = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_coalesce_barrier"); });
  const auto fn_lvc = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_valbits_const"); });
  const auto fn_lud = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_udivrem_sr"); });
  const auto fn_cbr = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_cbr_select"); });
  const auto fn_cbk = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_cbr_keep_multi"); });
  const auto fn_ltg = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_tag_valbits_and7"); });
  const auto fn_lff = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_f64_box_fwd"); });
  const auto fn_lfb = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_f64_box_barrier"); });
  const auto fn_lss = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_sar_shl_61"); });
  const auto fn_lsd = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_sdivrem_sr"); });
  const auto fn_lms = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_masked_shifts"); });
  const auto fn_las = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_add_sub_reassoc"); });
  const auto fn_ltc = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_tag_cse_spred"); });
  const auto fn_gvh = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_gvn_diamond"); });
  const auto fn_gvf = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_gvn_false"); });
  const auto fn_gvg = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_gvn_guard"); });
  const auto fn_gvs = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_gvn_store"); });
  const auto fn_gva = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_gvn_safepoint"); });
  const auto fn_gvi = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_gvn_immutable"); });
  const auto fn_jtj = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_jt_join"); });
  const auto fn_jtloop = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_jt_loop"); });
  const auto fn_crt = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_caret_names"); });
  const auto fn_ccc = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_cc_chain"); });
  const auto fn_eqf = al_if(al_is_null(hmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(hmod, "h_eq_facts"); });
  const auto fn_gvv = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_gvn_valload"); });
  const auto fn_jtl = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_jt_noparam"); });
  const auto fn_zb = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_zext_cmp"); });
  const auto fn_invp = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_inv_bparam"); });
  const auto fn_mch = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_merge_chain"); });
  const auto fn_mcs = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_merge_cold_split"); });
  const auto fn_lenof = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(lmod, "l_sc_lenof_rename"); });
  const auto lenof_ld = al_if(al_is_null(fn_lenof), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_inst(fn_lenof, "l.load"); });
  const auto shl_lvc = al_if(al_is_null(fn_lvc), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_inst(fn_lvc, "l.shl"); });
  const auto e2e_src = "(def sum2 ((x fixnum)) (+ (fx+ x 10) 0)) (sum2 32)";
  const auto e2e_h0 = xa_air_lower_str("opt_e2e", e2e_src);
  const auto e2e_h1 = al_if(al_truthy(xa_air_err_p(e2e_h0)), [&]() { return e2e_h0; }, [&]() { return xa_air_opt_h_mod(al_tail(e2e_h0)); });
  const auto e2e_hv = al_if(al_truthy(xa_air_err_p(e2e_h1)), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod(al_tail(e2e_h1)); });
  const auto e2e_l0 = al_if(al_truthy(xa_air_err_p(e2e_h1)), [&]() { return e2e_h1; }, [&]() { return xa_air_h2l_mod(al_tail(e2e_h1)); });
  const auto e2e_l1 = al_if(al_truthy(xa_air_err_p(e2e_l0)), [&]() { return e2e_l0; }, [&]() { return xa_air_opt_l_mod(al_tail(e2e_l0)); });
  const auto e2e_lv = al_if(al_truthy(xa_air_err_p(e2e_l1)), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod(al_tail(e2e_l1)); });
  const auto fn_sum2 = al_if(al_truthy(xa_air_err_p(e2e_l1)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(e2e_l1), "sum2"); });
  const auto fn_cap_rej = xa_air_opt_st_cap_rej_fn();
  const auto eff_results = xa_air_opt_st_unpriv_eff_results();
  const auto h_checks = xa_air_opt_st_h_checks(
    hver,
    fn_hf,
    fx_inst,
    cons_inst,
    vec_inst,
    fn_hn,
    fn_hc,
    fn_hk,
    fn_cl,
    cl_hnd_chk_kept,
    fn_vs,
    refined_flist,
    fn_eq,
    eq_insts
  );
  const auto l_checks = xa_air_opt_st_l_strength_checks(
    lver,
    fn_ls,
    fn_lc,
    fn_lb,
    fn_lvc,
    shl_lvc,
    fn_lms,
    fn_sum2,
    fn_lud,
    fn_cbr,
    fn_cbk
  );
  const auto inline_checks = xa_air_opt_st_h_inline_checks(
    fn_inlc,
    fn_inlrj,
    fn_fxshr,
    fn_inls,
    fn_inlio,
    fn_cap_rej,
    fn_rtf,
    fn_tc_caller,
    fn_tc_selfc
  );
  const auto numeric_checks = xa_air_opt_st_l_numeric_checks(fn_ltg, fn_lff, fn_lfb, fn_lss, fn_lsd, fn_las, fn_ltc);
  const auto edge_checks = xa_air_opt_st_edge_checks(
    fn_gvh,
    fn_gvf,
    fn_gvg,
    fn_gvs,
    fn_gva,
    fn_gvi,
    fn_jtj,
    fn_jtloop,
    fn_ccc,
    fn_eqf,
    fn_gvv,
    fn_jtl,
    fn_crt
  );
  const auto cfg_checks = xa_air_opt_st_cfg_checks(fn_zb, fn_invp, fn_mch, fn_mcs, lenof_ld);
  const auto e2e_checks = xa_air_opt_st_e2e_checks(e2e_hv, e2e_lv, eff_results);
  const auto checks = al_append(h_checks, al_append(l_checks, al_append(inline_checks, al_append(numeric_checks, al_append(edge_checks, al_append(cfg_checks, al_append(e2e_checks, xa_air_opt_st_ffi_mv_checks())))))));
  const auto fails = al_append(xa_air_opt_st_collect_fails(
    al_append(checks, al_append(xa_air_opt_st_loop_rp8c3_checks(), xa_air_opt_st_w6c_checks())),
    nullptr
  ), al_append(xa_air_opt_licm_selftest(), al_append(xa_air_opt_kb_selftest(), al_append(xa_air_opt_loop_selftest(), al_append(xa_air_opt_lv_selftest(), al_append(xa_air_sroa_selftest(), al_append(xa_air_ipa_selftest(), xa_air_opt_st_scan_iv_selftest())))))));
  if (al_is_null(fails)) {
    return al_list(true, "xa-air-opt-selftest", al_fx_add(xa_list_len(checks), int64_t{2}));
  } else {
    return al_list(nullptr, "xa-air-opt-selftest", fails);
  }
}

/// Self-test: both AIR-H and AIR-L optimizers preserve h.case arm target blocks and stay verifier-clean.
// local
[[nodiscard]] AlVal xa_air_opt_st_hcase_kept_p() {
  const auto src = "(air-module st_hcase (func f ((x val)) -> (val) (attrs (effects trap) (caps)) (block entry ((x val)) (= (r val) (h.case x (foo (b1)) (default (b2)))) (ret r)) (block b1 () (ret x)) (block b2 () (ret x))))";
  const auto pr = xa_air_parse_str(src);
  const auto ho = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return pr; }, [&]() { return xa_air_opt_h_mod(al_tail(pr)); });
  const auto hv = al_if(al_truthy(xa_air_err_p(ho)), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod(al_tail(ho)); });
  const auto hfn = al_if(al_truthy(xa_air_err_p(ho)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(ho), "f"); });
  const auto lo = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return pr; }, [&]() { return xa_air_opt_l_mod(al_tail(pr)); });
  const auto lv = al_if(al_truthy(xa_air_err_p(lo)), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod(al_tail(lo)); });
  const auto lfn = al_if(al_truthy(xa_air_err_p(lo)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(lo), "f"); });
  return al_and(
    (!al_is_null(al_head(hv))),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(hfn)),
        [&]() -> AlVal {
          return al_and(
            (al_len(xa_air_fn_blocks(hfn)) == int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(al_head(lv))),
                [&]() -> AlVal {
                  return al_and(
                    (!al_is_null(lfn)),
                    [&]() -> AlVal {
                      return al_and(
                        (al_len(xa_air_fn_blocks(lfn)) == int64_t{3}),
                        [&]() -> AlVal {
                          return xa_air_ipa2_soundness_st_p();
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

/// Tests AIR-H fixnum-cmp complement + passthrough threading + first-inst read-only PRE, NaN safety for non-fixnum
/// comparisons, and AIR-L consecutive same-condition diamond fusion (all verified by xa-air-verify-mod).
[[nodiscard]] AlVal xa_air_opt_st_w8_opt_p() {
  const auto hsrc = al_cat("(air-module w8_h\n", "  (func jt_pre ((s val ((kind string))) (i0 val (fix)) (n val (fix))) -> (val)\n", "    (attrs (effects read trap))\n", "    (block entry ((s val ((kind string))) (i0 val (fix)) (n val (fix)))\n", "      (= (c1 b1) (h.lt i0 n))\n", "      (br c1 and_2 els_1))\n", "    (block and_2 ()\n", "      (= (v2 val) (h.str.byte s i0))\n", "      (= (v3 val) (h.const (i 59)))\n", "      (= (c4 b1) (h.num.eq v2 v3))\n", "      (br c4 thn_0 els_1))\n", "    (block thn_0 ()\n", "      (= (v5 val) (h.const (i 1)))\n", "      (= (r5 val) (h.fx.add i0 v5))\n", "      (jump ifj_3 r5))\n", "    (block els_1 ()\n", "      (jump ifj_3 i0))\n", "    (block ifj_3 ((mr val))\n", "      (= (c7 b1) (h.ge mr n))\n", "      (br c7 thn_4 els_5))\n", "    (block thn_4 ()\n", "      (= (z val) (h.const (i 0)))\n", "      (ret z))\n", "    (block els_5 ()\n", "      (= (v9 val) (h.str.byte s mr))\n", "      (ret v9)))\n", "  (func lift_chain ((flag b1) (x val (fix)) (y val (fix)) (n val (fix))) -> (val)\n", "    (attrs (effects trap))\n", "    (block entry ((flag b1) (x val (fix)) (y val (fix)) (n val (fix)))\n", "      (br flag e1 p3))\n", "    (block p3 () (jump b2 y))\n", "    (block e1 ()\n", "      (= (c0 b1) (h.lt x n))\n", "      (br c0 p1 p2))\n", "    (block p1 () (jump b x))\n", "    (block p2 () (jump b y))\n", "    (block b ((mr val))\n", "      (= (cb b1) (h.ge mr n))\n", "      (br cb (b2 mr) s))\n", "    (block s () (ret mr))\n", "    (block b2 ((k val))\n", "      (= (c2 b1) (h.lt k n))\n", "      (br c2 t2 (o2 k)))\n", "    (block t2 () (ret x))\n", "    (block o2 ((r val)) (ret r)))\n", "  (func nan_safe ((a val) (b val)) -> (val)\n", "    (attrs (effects trap))\n", "    (block entry ((a val) (b val))\n", "      (= (c1 b1) (h.lt a b))\n", "      (br c1 t1 f1))\n", "    (block t1 ()\n", "      (= (r1 val) (h.const (i 1)))\n", "      (ret r1))\n", "    (block f1 ()\n", "      (= (c2 b1) (h.ge a b))\n", "      (br c2 t2 f2))\n", "    (block t2 ()\n", "      (= (r2 val) (h.const (i 2)))\n", "      (ret r2))\n", "    (block f2 ()\n", "      (= (r3 val) (h.const (i 3)))\n", "      (ret r3))))");
  const auto hp = xa_air_parse_str(hsrc);
  const auto ho = al_if(al_truthy(xa_air_err_p(hp)), [&]() { return hp; }, [&]() { return xa_air_opt_h_mod_opts(al_tail(hp), true); });
  const auto hv = al_if(al_truthy(xa_air_err_p(ho)), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod(al_tail(ho)); });
  const auto f_pre = al_if(al_truthy(xa_air_err_p(ho)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(ho), "jt_pre"); });
  const auto f_nan = al_if(al_truthy(xa_air_err_p(ho)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(ho), "nan_safe"); });
  const auto lsrc = al_cat("(air-module w8_l\n", "  (func fuse_dia ((x val) (k i64)) -> (val)\n", "    (attrs (effects read))\n", "    (block entry ((x val) (k i64))\n", "      (= (c1 b1) (l.eq k (i 104)))\n", "      (br c1 h1 c1b))\n", "    (block h1 ()\n", "      (= (a1 val) (l.load (type val) x (i 19)))\n", "      (jump j1 a1))\n", "    (block c1b () (attrs cold)\n", "      (= (b1 val) (l.load (type val) x (i 11)))\n", "      (jump j1 b1))\n", "    (block j1 ((p1 val))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c2 b1) (l.eq k (i 104)))\n", "      (br c2 h2 c2b))\n", "    (block h2 ()\n", "      (= (a2 val) (l.load (type val) x (i 27)))\n", "      (jump j2 a2))\n", "    (block c2b () (attrs cold)\n", "      (= (b2 val) (l.load (type val) k2 (i 0)))\n", "      (jump j2 b2))\n", "    (block j2 ((p2 val))\n", "      (ret p1))))");
  const auto lp = xa_air_parse_str(lsrc);
  const auto lo = al_if(al_truthy(xa_air_err_p(lp)), [&]() { return lp; }, [&]() { return xa_air_opt_l_mod(al_tail(lp)); });
  const auto lv = al_if(al_truthy(xa_air_err_p(lo)), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod(al_tail(lo)); });
  const auto f_fd = al_if(al_truthy(xa_air_err_p(lo)), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(al_tail(lo), "fuse_dia"); });
  return ((!al_is_null(hv)) &&
    (!al_is_null(al_head(hv))) &&
    (!al_is_null(f_pre)) &&
    al_is_null(al_get(xa_air_fn_blkidx(f_pre), "els_1")) &&
    (xa_list_len(xa_air_blk_params(al_vec_ref(xa_air_fn_blocks(f_pre), al_get(xa_air_fn_blkidx(f_pre), "els_5")))) == int64_t{2}) &&
    (!al_is_null(f_nan)) &&
    (xa_air_opt_st_count_op(f_nan, "h.lt") == int64_t{1}) &&
    (xa_air_opt_st_count_op(f_nan, "h.ge") == int64_t{1}) &&
    (!al_is_null(lv)) &&
    (!al_is_null(al_head(lv))) &&
    (!al_is_null(f_fd)) &&
    al_is_null(al_get(xa_air_fn_blkidx(f_fd), "j1")) &&
    (xa_air_opt_st_count_op(f_fd, "l.eq") == int64_t{1}));
}

/// Regression gate for AIR-L diamond fusion safety: every join parameter that is `ptr`-typed or carries a
/// non-droppable fact (`unique`, `young`), every arm that kills carried values (`h.arena.exit`, consuming
/// reuse), and every arm whose leading instruction is pinned (`h.refine`) must block fusion, keeping `j1`
/// alive and `xa-air-verify-mod` clean after `xa-air-opt-l-mod`.
[[nodiscard]] AlVal xa_air_opt_st_w8_fd_gates_p() {
  const auto src = al_cat("(air-module w8_fd_gates\n", "  (func fd_arena ((x val) (y val) (k i64)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val) (y val) (k i64))\n", "      (h.arena.enter)\n", "      (= (c1 b1) (l.eq k (i 104)))\n", "      (br c1 h1 c1b))\n", "    (block h1 ()\n", "      (= (a1 val) (call.rt (sym rt_b_cons) x y))\n", "      (jump j1 a1))\n", "    (block c1b ()\n", "      (= (b1 val) (call.rt (sym rt_b_cons) y x))\n", "      (jump j1 b1))\n", "    (block j1 ((p1 val))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c2 b1) (l.eq k (i 104)))\n", "      (br c2 h2 c2b))\n", "    (block h2 ()\n", "      (= (v1 val) (l.load (type val) p1 (i 7)))\n", "      (= (r1 val) (h.arena.exit v1))\n", "      (jump j2 r1))\n", "    (block c2b ()\n", "      (= (v2 val) (l.load (type val) p1 (i 15)))\n", "      (= (r2 val) (h.arena.exit k2))\n", "      (jump j2 r2))\n", "    (block j2 ((p2 val))\n", "      (ret p2)))\n", "  (func fd_ptr ((x val) (y val) (k i64)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val) (y val) (k i64))\n", "      (= (c1 b1) (l.eq k (i 104)))\n", "      (br c1 h1 c1b))\n", "    (block h1 ()\n", "      (= (a1 ptr) (l.addr x))\n", "      (jump j1 a1))\n", "    (block c1b ()\n", "      (= (b1 ptr) (l.addr y))\n", "      (jump j1 b1))\n", "    (block j1 ((p1 ptr))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c2 b1) (l.eq k (i 104)))\n", "      (br c2 h2 c2b))\n", "    (block h2 ()\n", "      (= (v1 val) (l.load (type val) p1 (i 8)))\n", "      (= (r1 val) (call.rt (sym rt_b_cons) v1 x))\n", "      (jump j2 r1))\n", "    (block c2b ()\n", "      (= (v2 val) (l.load (type val) p1 (i 8)))\n", "      (= (r2 val) (call.rt (sym rt_b_cons) v2 k2))\n", "      (jump j2 r2))\n", "    (block j2 ((p2 val))\n", "      (ret p2)))\n", "  (func fd_unique ((x val) (idx val (fix)) (k i64)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val) (idx val (fix)) (k i64))\n", "      (= (c1 b1) (l.eq k (i 104)))\n", "      (br c1 h1 c1b))\n", "    (block h1 ()\n", "      (= (p0 ptr) (l.alloc (i 32) (i 8296)))\n", "      (l.store (type i64) p0 (i 8) (i 2))\n", "      (l.store (type val) p0 (i 16) x)\n", "      (l.store (type val) p0 (i 24) x)\n", "      (= (a1 val) (l.tag p0 (i 5)) (facts unique))\n", "      (jump j1 a1))\n", "    (block c1b ()\n", "      (= (p0b ptr) (l.alloc (i 32) (i 8296)))\n", "      (l.store (type i64) p0b (i 8) (i 2))\n", "      (l.store (type val) p0b (i 16) x)\n", "      (l.store (type val) p0b (i 24) idx)\n", "      (= (b1 val) (l.tag p0b (i 5)) (facts unique))\n", "      (jump j1 b1))\n", "    (block j1 ((p1 val (unique)))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c2 b1) (l.eq k (i 104)))\n", "      (br c2 h2 c2b))\n", "    (block h2 ()\n", "      (= (r1 val) (call.rt (sym rt_fbip_vec_set) p1 idx x) (reuse t))\n", "      (jump j2 r1))\n", "    (block c2b ()\n", "      (= (r2 val) (l.load (type val) k2 (i 0)))\n", "      (jump j2 r2))\n", "    (block j2 ((p2 val))\n", "      (ret p2)))\n", "  (func fd_young ((x val) (y val) (k i64)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val) (y val) (k i64))\n", "      (= (c1 b1) (l.eq k (i 104)))\n", "      (br c1 h1 c1b))\n", "    (block h1 ()\n", "      (= (p0 ptr) (l.alloc (i 24) (i 6152)))\n", "      (l.store (type val) p0 (i 8) x)\n", "      (l.store (type val) p0 (i 16) y)\n", "      (= (a1 val) (l.tag p0 (i 1)) (facts young))\n", "      (jump j1 a1))\n", "    (block c1b ()\n", "      (= (p0b ptr) (l.alloc (i 24) (i 6152)))\n", "      (l.store (type val) p0b (i 8) y)\n", "      (l.store (type val) p0b (i 16) x)\n", "      (= (b1 val) (l.tag p0b (i 1)) (facts young))\n", "      (jump j1 b1))\n", "    (block j1 ((p1 val (young)))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c2 b1) (l.eq k (i 104)))\n", "      (br c2 h2 c2b))\n", "    (block h2 ()\n", "      (= (r1 val) (call.rt (sym rt_b_cons) p1 x))\n", "      (jump j2 r1))\n", "    (block c2b ()\n", "      (= (r2 val) (call.rt (sym rt_b_cons) p1 k2))\n", "      (jump j2 r2))\n", "    (block j2 ((p2 val))\n", "      (ret p1)))\n", "  (func fd_refine ((x val) (y val) (k i64)) -> (val)\n", "    (attrs (effects read))\n", "    (block entry ((x val) (y val) (k i64))\n", "      (= (c1 b1) (l.eq k (i 104)))\n", "      (br c1 h1 c1b))\n", "    (block h1 ()\n", "      (= (a1 val) (l.load (type val) x (i 19)))\n", "      (jump j1 a1))\n", "    (block c1b ()\n", "      (= (b1 val) (l.load (type val) y (i 11)))\n", "      (jump j1 b1))\n", "    (block j1 ((p1 val))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c2 b1) (l.eq k (i 104)))\n", "      (br c2 h2 c2b))\n", "    (block h2 ()\n", "      (= (r1 val) (h.refine p1 (tag 0)))\n", "      (jump j2 r1))\n", "    (block c2b ()\n", "      (= (r2 val) (l.load (type val) k2 (i 0)))\n", "      (jump j2 r2))\n", "    (block j2 ((p2 val))\n", "      (ret p2))))");
  const auto pr = xa_air_parse_str(src);
  const auto pv = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod(al_tail(pr)); });
  const auto lo = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return pr; }, [&]() { return xa_air_opt_l_mod(al_tail(pr)); });
  const auto lv = al_if(al_truthy(xa_air_err_p(lo)), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod(al_tail(lo)); });
  const auto names = al_list("fd_arena", "fd_ptr", "fd_unique", "fd_young", "fd_refine");
  return al_and(
    (!al_is_null(al_head(pv))),
    [&]() -> AlVal {
      return al_and(
        (!al_truthy(xa_air_err_p(lo))),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(al_head(lv))),
            [&]() -> AlVal {
              return xa_air_opt_st_w8_fd_joins_kept_p(al_tail(lo), names);
            }
          );
        }
      );
    }
  );
}

/// Confirms each named function still owns its unfused `j1` join block after the AIR-L pipeline ran.
[[nodiscard]] AlVal xa_air_opt_st_w8_fd_joins_kept_p(auto m, auto names) {
  if (al_is_null(names)) {
    return true;
  } else {
    const auto fn = xa_air_opt_st_find_fn(m, al_head(names));
    if (al_is_null(fn) || al_is_null(al_get(xa_air_fn_blkidx(fn), "j1"))) {
      return nullptr;
    } else {
      return xa_air_opt_st_w8_fd_joins_kept_p(m, al_tail(names));
    }
  }
}

/// Filters a list of self-test check outcomes to collect only non-nil failure names.
[[nodiscard]] AlVal xa_air_opt_st_collect_fails(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_st_collect_fails(
      al_tail(xs),
      al_if(al_is_null(al_head(xs)), [&]() { return acc; }, [&]() { return al_cons(al_head(xs), acc); })
    );
  }
}

/// rp8c3 loop-pass fixture: a tagged-IV vector loop with a safepoint (`rt_b_cons`) whose limit `n` is `(fix)` when
/// `nfix` holds and an unproven `val` (possibly a heap pointer) otherwise.
[[nodiscard]] AlVal xa_air_opt_st_lp_gcb_src(auto fname, auto nfix) {
  return al_cat("  (func ", fname, " ((v val ((kind i64-vec))) (i val (fix)) (n val", (al_truthy(nfix) ? " (fix)" : ""), ") (acc val (fix))) -> (val)\n", "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (i val (fix)) (n val", (al_truthy(nfix) ? " (fix)" : ""), ") (acc val (fix)))\n", "      (jump (hdr i acc)))\n", "    (block hdr ((bi val (fix)) (ba val (fix))) (attrs loop-header)\n", "      (= (x i64) (l.val.bits bi))\n", "      (= (lim i64) (l.val.bits n))\n", "      (= (c b1) (l.lt x lim))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (x8 i64) (l.add x (i 8)))\n", "      (= (nx val) (l.fix.word x8) (attr tag0 t))\n", "      (= (ix i64) (l.sar x (i 3)))\n", "      (= (ln i64) (l.load (type i64) v (i 3)))\n", "      (= (ok b1) (l.ult ix ln))\n", "      (br ok rd oob))\n", "    (block rd ()\n", "      (= (w i64) (l.loadx (type i64) v ix (i 8) (i 11)))\n", "      (= (cc val) (call.rt (sym rt_b_cons) ba ba))\n", "      (= (ws i64) (l.shl w (i 3)))\n", "      (= (ab i64) (l.val.bits ba))\n", "      (= (s i64) (l.add ab ws))\n", "      (= (na val) (l.fix.word s) (attr tag0 t))\n", "      (jump (hdr nx na)))\n", "    (block oob () (attrs cold)\n", "      (trap (sym bounds)))\n", "    (block done ()\n", "      (ret ba)))\n");
}

/// rp8c3 loop-pass fixture: the header carries the vector `hv` and its length `hl` with a `(len-of hv)` fact, both
/// loop invariant, so the versioning dispatch block copies a `len-of` parameter fact.
[[nodiscard]] AlVal xa_air_opt_st_lp_lenof_src() {
  return al_cat("  (func lp_lenof ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix))) -> (val)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix)))\n", "      (= (l0 i64) (l.load (type i64) v (i 3)) (facts (len-of v)))\n", "      (jump (hdr i acc v l0)))\n", "    (block hdr ((bi val (fix)) (ba val (fix)) (hv val ((kind i64-vec))) (hl i64 ((len-of hv))))\n", "      (attrs loop-header)\n", "      (= (x i64) (l.val.bits bi))\n", "      (= (lim i64) (l.val.bits n))\n", "      (= (c b1) (l.lt x lim))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (x8 i64) (l.add x (i 8)))\n", "      (= (nx val) (l.fix.word x8) (attr tag0 t))\n", "      (= (ix i64) (l.sar x (i 3)))\n", "      (= (ln i64) (l.load (type i64) hv (i 3)))\n", "      (= (ok b1) (l.ult ix ln))\n", "      (br ok rd oob))\n", "    (block rd ()\n", "      (= (w i64) (l.loadx (type i64) hv ix (i 8) (i 11)))\n", "      (= (ws i64) (l.shl w (i 3)))\n", "      (= (ab i64) (l.val.bits ba))\n", "      (= (s i64) (l.add ab ws))\n", "      (= (na val) (l.fix.word s) (attr tag0 t))\n", "      (jump (hdr nx na hv hl)))\n", "    (block oob () (attrs cold)\n", "      (trap (sym bounds)))\n", "    (block done ()\n", "      (ret ba)))\n");
}

/// First block of `fn` whose name contains `part`, or nil.
[[nodiscard]] AlVal xa_air_opt_st_blk_named_like(auto fn, auto part) {
  return xa_air_opt_st_blk_like_loop(
    xa_air_fn_blocks(fn),
    int64_t{0},
    al_len(xa_air_fn_blocks(fn)),
    part
  );
}

/// Tail-recursive block loop backing xa-air-opt-st-blk-named-like.
[[nodiscard]] AlVal xa_air_opt_st_blk_like_loop(auto blocks, auto i, auto n, auto part) {
  if (i >= n) {
    return nullptr;
  } else if (al_string_find(al_str(xa_air_blk_name(al_vec_ref(blocks, i))), part, int64_t{0}) >= int64_t{0}) {
    return al_vec_ref(blocks, i);
  } else {
    return xa_air_opt_st_blk_like_loop(blocks, al_fx_add(i, int64_t{1}), n, part);
  }
}

/// True when the BCE phase versions `lp_lenof` (before any cleanup) with a dispatch block whose length parameter's
/// `len-of` fact names the dispatch block's own vector parameter, not the header's `hv`.
[[nodiscard]] AlVal xa_air_opt_st_lp_lenof_disp_p(auto fn0) {
  const auto f1 = al_if(al_is_null(fn0), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, xa_air_opt_loop_phase(al_sym("bce"), fn0, AlMap{}, int64_t{0}, int64_t{6})); });
  const auto d = al_if(al_is_null(f1), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_blk_named_like(f1, "_lvd"); });
  const auto ps = al_if(al_is_null(d), [&]() { return nullptr; }, [&]() { return xa_air_blk_params(d); });
  return ((xa_list_len(ps) == int64_t{4}) &&
    (!(al_equal(al_nth(int64_t{0}, al_nth(int64_t{2}, ps)), "hv"))) &&
    al_equal(al_nth(int64_t{2}, al_nth(int64_t{3}, ps)), al_list(al_list("len-of", al_nth(int64_t{0}, al_nth(int64_t{2}, ps))))));
}

/// True when every block-parameter `len-of` fact of `fn` names a value of its value table (no dangling referent).
[[nodiscard]] AlVal xa_air_opt_st_param_lenof_ok_p(auto fn) {
  return xa_air_opt_st_param_lenof_blks(
    xa_air_fn_blocks(fn),
    int64_t{0},
    al_len(xa_air_fn_blocks(fn)),
    xa_air_fn_valtbl(fn)
  );
}

/// Tail-recursive block loop backing xa-air-opt-st-param-lenof-ok-p.
[[nodiscard]] AlVal xa_air_opt_st_param_lenof_blks(auto blocks, auto i, auto n, auto vt) {
  if (i >= n) {
    return true;
  } else if (!(al_truthy(xa_air_opt_st_param_lenof_ps(xa_air_blk_params(al_vec_ref(blocks, i)), vt)))) {
    return nullptr;
  } else {
    return xa_air_opt_st_param_lenof_blks(blocks, al_fx_add(i, int64_t{1}), n, vt);
  }
}

/// True when no parameter of the list has a `len-of` fact naming a value missing from `vt`.
[[nodiscard]] AlVal xa_air_opt_st_param_lenof_ps(auto ps, auto vt) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_truthy(xa_air_opt_st_dangling_lenof_p(al_nth(int64_t{2}, al_head(ps)), vt))) {
    return nullptr;
  } else {
    return xa_air_opt_st_param_lenof_ps(al_tail(ps), vt);
  }
}

/// True when a fact list holds a `len-of` fact naming a value missing from `vt`.
[[nodiscard]] AlVal xa_air_opt_st_dangling_lenof_p(auto facts, auto vt) {
  if (!al_is_pair(facts)) {
    return nullptr;
  } else if (al_is_pair(al_head(facts)) &&
    al_equal(al_head(al_head(facts)), "len-of") &&
    (!(al_is_pair(al_get(vt, al_nth(int64_t{1}, al_head(facts))))))) {
    return true;
  } else {
    return xa_air_opt_st_dangling_lenof_p(al_tail(facts), vt);
  }
}

/// rp8c3 regressions for the loop pass: no stale pre-GC pointer bits materialized at the loop entry across a loop
/// safepoint (with a `(fix)` positive control), and dispatch parameter `len-of` facts renamed to dispatch names and
/// never left dangling after the cleanup, with the transformed module verifier clean.
[[nodiscard]] AlVal xa_air_opt_st_loop_rp8c3_checks() {
  const auto src = al_cat("(air-module loop_rp8c3 (attrs privileged)\n", xa_air_opt_st_lp_gcb_src("lp_gcb_ptr", nullptr), xa_air_opt_st_lp_gcb_src("lp_gcb_fix", true), xa_air_opt_st_lp_lenof_src(), ")\n");
  const auto pr = xa_air_parse_str(src);
  const auto m0 = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return nullptr; }, [&]() { return al_tail(pr); });
  const auto m = al_if(al_is_null(m0), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_mod(m0); });
  const auto fp = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "lp_gcb_ptr"); });
  const auto ff = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "lp_gcb_fix"); });
  const auto fl = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "lp_lenof"); });
  return al_list(
    xa_air_opt_st_check(
      al_and(m0, [&]() -> AlVal { return al_head(xa_air_verify_mod_opts(m0, true)); }),
      "loop-rp8c3-fixture-verify"
    ),
    xa_air_opt_st_check(
      al_and(m, [&]() -> AlVal { return al_head(xa_air_verify_mod_opts(m, true)); }),
      "loop-rp8c3-out-verify"
    ),
    xa_air_opt_st_check(
      al_and(fp, [&]() -> AlVal { return al_eq(fp, xa_air_opt_st_find_fn(m0, "lp_gcb_ptr")); }),
      "loop-valbits-ptr-not-materialized"
    ),
    xa_air_opt_st_check(
      al_and(
        ff,
        [&]() -> AlVal {
          return (!(al_is_null(xa_air_opt_st_blk_named_like(ff, "_lf"))));
        }
      ),
      "loop-valbits-fix-versioned"
    ),
    xa_air_opt_st_check(
      al_and(
        m0,
        [&]() -> AlVal {
          return xa_air_opt_st_lp_lenof_disp_p(xa_air_opt_st_find_fn(m0, "lp_lenof"));
        }
      ),
      "loop-disp-lenof-renamed"
    ),
    xa_air_opt_st_check(
      al_and(
        fl,
        [&]() -> AlVal {
          return al_and(
            (!(al_is_null(xa_air_opt_st_blk_named_like(fl, "_lf")))),
            [&]() -> AlVal {
              return xa_air_opt_st_param_lenof_ok_p(fl);
            }
          );
        }
      ),
      "loop-lenof-versioned-no-dangling"
    )
  );
}

/// Returns the target block name of arm `arm-i` (1=true, 2=false) of a `br` terminator in `bname`, or nil.
// local
[[nodiscard]] AlVal xa_air_opt_st_br_arm_target(auto fn, auto bname, int64_t arm_i) {
  const auto b = al_get(xa_air_fn_blkidx(fn), bname);
  if (al_is_null(b)) {
    return nullptr;
  } else {
    const auto term = xa_air_blk_term(al_vec_ref(xa_air_fn_blocks(fn), b));
    if ((!al_is_null(term)) &&
      al_equal(al_str(xa_air_term_op(term)), "br") &&
      al_eq(xa_air_v_op_tag(al_nth(arm_i, xa_air_term_args(term))), al_sym("blk-ref"))) {
      return xa_air_v_op_arg1(al_nth(arm_i, xa_air_term_args(term)));
    } else {
      return nullptr;
    }
  }
}

/// Regression tests for W6-C soundness fixes: signed-negative unsigned-cmp edge bounds and AIR-L jump-threading
/// purity (`l.load.vol`, `l.store`, `l.sdiv`) and join-parameter dominance checks.
// local
[[nodiscard]] AlVal xa_air_opt_st_w6c_checks() {
  const auto src = al_cat("(air-module w6c_sound (attrs privileged)\n", "  (func l_dp_ult_neg_no ((a i64) (b i64)) -> (i64)\n", "    (block entry ((a i64) (b i64))\n", "      (= (c1 b1) (l.ge b (i -5)))\n", "      (br c1 chk_hi bad))\n", "    (block chk_hi () (= (c2 b1) (l.le b (i 10))) (br c2 chk_u bad))\n", "    (block chk_u () (= (cu b1) (l.ult a b)) (br cu inner bad))\n", "    (block inner () (= (ca b1) (l.lt a (i 10))) (br ca ok bad))\n", "    (block ok () (ret (i 1))) (block bad () (ret (i 0))))\n", "  (func l_jt_vol_no ((p ptr) (x i64) (f2 b1)) -> (i64)\n", "    (attrs (effects read sync))\n", "    (block entry ((p ptr) (x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n", "    (block pa () (br f2 out1 (j (i 0))))\n", "    (block pb () (br f2 out2 (j (i -1))))\n", "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n", "    (block j ((r i64)) (= (v i64) (l.load.vol (type i64) p (i 0))) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n", "    (block neg () (ret (i -1))) (block pos () (ret (i 1))))\n", "  (func l_jt_store_no ((p ptr) (x i64) (f2 b1)) -> (i64)\n", "    (attrs (effects write))\n", "    (block entry ((p ptr) (x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n", "    (block pa () (br f2 out1 (j (i 0))))\n", "    (block pb () (br f2 out2 (j (i -1))))\n", "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n", "    (block j ((r i64)) (l.store (type i64) p (i 0) (i 9)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n", "    (block neg () (ret (i -1))) (block pos () (ret (i 1))))\n", "  (func l_jt_trap_no ((x i64) (f2 b1)) -> (i64)\n", "    (attrs (effects trap))\n", "    (block entry ((x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n", "    (block pa () (br f2 out1 (j (i 0))))\n", "    (block pb () (br f2 out2 (j (i -1))))\n", "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n", "    (block j ((r i64)) (= (q i64) (l.sdiv x r)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n", "    (block neg () (ret (i -1))) (block pos () (ret (i 1))))\n", "  (func l_jt_param_use_no ((x i64) (f2 b1)) -> (i64)\n", "    (block entry ((x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n", "    (block pa () (br f2 out1 (j (i 0))))\n", "    (block pb () (br f2 out2 (j x)))\n", "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n", "    (block j ((r i64)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n", "    (block neg () (ret (i -1))) (block pos () (ret r)))\n", "  (func l_jt_param_ok ((p ptr) (x i64) (f2 b1)) -> (i64)\n", "    (attrs (effects write))\n", "    (block entry ((p ptr) (x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n", "    (block pa () (br f2 out1 (j (i 0))))\n", "    (block pb () (br f2 out2 (j x)))\n", "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n", "    (block j ((r i64)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n", "    (block neg () (ret (i -1))) (block pos () (l.store (type i64) p (i 0) (i 7)) (ret (i 7)))))\n");
  const auto pr = xa_air_parse_str(src);
  const auto m0 = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return nullptr; }, [&]() { return al_tail(pr); });
  const auto r = al_if(al_is_null(m0), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_mod(m0); });
  const auto m = al_if((al_is_null(r) || al_truthy(xa_air_err_p(r))), [&]() { return nullptr; }, [&]() { return al_tail(r); });
  const auto fn_ult = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "l_dp_ult_neg_no"); });
  const auto fn_vol = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "l_jt_vol_no"); });
  const auto fn_st = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "l_jt_store_no"); });
  const auto fn_tr = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "l_jt_trap_no"); });
  const auto fn_pu = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "l_jt_param_use_no"); });
  const auto fn_ok = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "l_jt_param_ok"); });
  return al_list(
    xa_air_opt_st_check(
      al_and(m, [&]() -> AlVal { return al_head(xa_air_verify_mod_opts(m, true)); }),
      "w6c-sound-verify"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_ult,
        [&]() -> AlVal {
          return (xa_air_opt_st_count_op(fn_ult, "l.lt") == int64_t{1});
        }
      ),
      "w6c-dp-ult-neg-no-fold"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_vol,
        [&]() -> AlVal {
          return ((xa_air_opt_st_count_op(fn_vol, "l.load.vol") == int64_t{1}) &&
            al_equal(xa_air_opt_st_br_arm_target(fn_vol, "pa", int64_t{2}), "j"));
        }
      ),
      "w6c-jt-vol-no-bypass"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_st,
        [&]() -> AlVal {
          return ((xa_air_opt_st_count_op(fn_st, "l.store") == int64_t{1}) &&
            al_equal(xa_air_opt_st_br_arm_target(fn_st, "pa", int64_t{2}), "j"));
        }
      ),
      "w6c-jt-store-no-bypass"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_tr,
        [&]() -> AlVal {
          return ((xa_air_opt_st_count_op(fn_tr, "l.sdiv") == int64_t{1}) &&
            al_equal(xa_air_opt_st_br_arm_target(fn_tr, "pa", int64_t{2}), "j"));
        }
      ),
      "w6c-jt-trap-no-bypass"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_pu,
        [&]() -> AlVal {
          return al_equal(xa_air_opt_st_br_arm_target(fn_pu, "pa", int64_t{2}), "j");
        }
      ),
      "w6c-jt-param-use-no-bypass"
    ),
    xa_air_opt_st_check(
      al_and(
        fn_ok,
        [&]() -> AlVal {
          return al_equal(xa_air_opt_st_br_arm_target(fn_ok, "pa", int64_t{2}), "pos");
        }
      ),
      "w6c-jt-param-ok-threaded"
    ),
    xa_air_opt_st_r1_brs_check()
  );
}

/// True when `v` has a `(kind strbuf)` fact in `valtbl`.
// local
[[nodiscard]] AlVal xa_air_sbb_strbuf_p(auto v, auto valtbl) {
  return xa_air_sbb_has_kind_p(xa_air_v_val_facts(v, valtbl), "strbuf");
}

// local
[[nodiscard]] AlVal xa_air_sbb_has_kind_p(auto fs, auto k) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "kind") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_equal(al_str(al_nth(int64_t{1}, al_head(fs))), k)) {
    return true;
  } else {
    return xa_air_sbb_has_kind_p(al_tail(fs), k);
  }
}

/// Parse cap-check block `cblk`: `(l.load i64 sb 3)`, `(l.load i64 sb 11)`, `(l.add ln A)`, `(l.ule nx cp)`, `(br ok F G)`.
/// Returns `(vec c-id sb ln cp A f-id g-nm nx ok)` or nil.
// local
[[nodiscard]] AlVal xa_air_sbb_match_cap(auto cblk, auto blkidx, auto valtbl, auto need_sb_p) {
  const auto insts = xa_air_blk_insts(cblk);
  const auto tm = xa_air_blk_term(cblk);
  if ((!(al_len(insts) == int64_t{4})) ||
    al_is_null(tm) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br")))) {
    return nullptr;
  } else {
    const auto i0 = al_at_c<0>(insts);
    const auto i1 = al_at_c<1>(insts);
    const auto i2 = al_at_c<2>(insts);
    const auto i3 = al_at_c<3>(insts);
    const auto a0 = xa_air_inst_args(i0);
    const auto a1 = xa_air_inst_args(i1);
    const auto a2 = xa_air_inst_args(i2);
    const auto a3 = xa_air_inst_args(i3);
    const auto d0 = xa_air_inst_dsts(i0);
    const auto d1 = xa_air_inst_dsts(i1);
    const auto d2 = xa_air_inst_dsts(i2);
    const auto d3 = xa_air_inst_dsts(i3);
    const auto tas = xa_air_term_args(tm);
    if (!(al_equal(al_str(xa_air_inst_op(i0)), "l.load") &&
      al_equal(al_str(xa_air_inst_op(i1)), "l.load") &&
      al_equal(al_str(xa_air_inst_op(i2)), "l.add") &&
      al_equal(al_str(xa_air_inst_op(i3)), "l.ule") &&
      al_is_pair(d0) &&
      al_is_pair(d1) &&
      al_is_pair(d2) &&
      al_is_pair(d3) &&
      (xa_list_len(a0) == int64_t{3}) &&
      (xa_list_len(a1) == int64_t{3}) &&
      (xa_list_len(a2) == int64_t{2}) &&
      (xa_list_len(a3) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a0)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, a0))), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, a1))), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a0)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, a0)), int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a1)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, a1)), int64_t{11}) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a0)), xa_air_v_op_arg1(al_nth(int64_t{1}, a1))) &&
      ((!al_truthy(need_sb_p)) ||
        al_truthy(xa_air_sbb_strbuf_p(xa_air_v_op_arg1(al_nth(int64_t{1}, a0)), valtbl))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a2)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a2)), xa_air_v_dst_name(al_head(d0))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a2)), al_sym("imm-i")) &&
      al_is_int(xa_air_v_op_arg1(al_nth(int64_t{1}, a2))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a3)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a3)), xa_air_v_dst_name(al_head(d2))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a3)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a3)), xa_air_v_dst_name(al_head(d1))) &&
      (xa_list_len(tas) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tas)), xa_air_v_dst_name(al_head(d3))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, tas))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(al_nth(int64_t{2}, tas))))) {
      return nullptr;
    } else {
      const auto fid = al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, tas)));
      const auto a = xa_air_v_op_arg1(al_nth(int64_t{1}, a2));
      if ((!al_is_null(fid)) && (a >= int64_t{1}) && (a <= int64_t{8})) {
        return std::vector<AlVal>{
          xa_air_blk_id(cblk),
          xa_air_v_op_arg1(al_nth(int64_t{1}, a0)),
          xa_air_v_dst_name(al_head(d0)),
          xa_air_v_dst_name(al_head(d1)),
          a,
          fid,
          xa_air_v_op_arg1(al_nth(int64_t{2}, tas)),
          xa_air_v_dst_name(al_head(d2)),
          xa_air_v_dst_name(al_head(d3)),
        };
      } else {
        return nullptr;
      }
    }
  }
}

/// True when `v` has an immutable `(kind string)` fact in `valtbl` (cannot alias any mutable `!strbuf`).
// local
[[nodiscard]] AlVal xa_air_sbb_imm_str_p(auto v, auto valtbl) {
  return xa_air_opt_licm_str_kind_p(xa_air_v_val_facts(v, valtbl));
}

/// True when instruction `ins` uses no variable in `forbid` (map `name -> t`).
// local
[[nodiscard]] AlVal xa_air_sbb_uses_none_p(auto as, auto forbid) {
  if (al_is_null(as)) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
    al_has(forbid, xa_air_v_op_arg1(al_head(as)))) {
    return nullptr;
  } else {
    return xa_air_sbb_uses_none_p(al_tail(as), forbid);
  }
}

/// Parse fast-store block `fblk` matching `cap`: pure prep insts (never reading `sb`, `cap`'s defs `{ln, cp, nx, ok}`,
/// or `extra-forb`) + `(l.storex T sb ln 1 19 val)` + `ln1 = (l.add ln W)` + `(l.store i64 sb 3 ln1)` + `(jump J sb [(i 1)])`.
// local
[[nodiscard]] AlVal xa_air_sbb_match_fast(auto fblk, auto cap, auto blkidx, auto valtbl, auto extra_forb) {
  const auto sb = al_at_c<1>(cap);
  const auto ln = al_at_c<2>(cap);
  const auto f0 = al_if(al_is_null(extra_forb), [&]() { return AlMap{}; }, [&]() { return extra_forb; });
  const auto forb = al_put(al_put(al_put(al_put(al_put(f0, sb, true), ln, true), al_at_c<3>(cap), true), al_at_c<7>(cap), true), al_at_c<8>(cap), true);
  const auto insts = xa_air_blk_insts(fblk);
  const auto n = al_len(insts);
  const auto tm = xa_air_blk_term(fblk);
  if ((n < int64_t{3}) || al_is_null(tm) || (!(al_equal(al_str(xa_air_term_op(tm)), "jump")))) {
    return nullptr;
  } else {
    const auto sx = al_vec_ref(insts, al_fx_sub(n, int64_t{3}));
    const auto ad = al_vec_ref(insts, al_fx_sub(n, int64_t{2}));
    const auto st = al_vec_ref(insts, al_fx_sub(n, int64_t{1}));
    const auto sxa = xa_air_inst_args(sx);
    const auto ada = xa_air_inst_args(ad);
    const auto sta = xa_air_inst_args(st);
    const auto add = xa_air_inst_dsts(ad);
    const auto tas = xa_air_term_args(tm);
    const auto jref = [&]() -> AlVal {
      if (al_is_pair(tas) &&
        al_is_null(al_tail(tas)) &&
        al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("blk-ref"))) {
        return al_head(tas);
      } else {
        return nullptr;
      }
    }();
    const auto jargs = al_if(al_is_null(jref), [&]() { return nullptr; }, [&]() { return xa_air_v_op_arg2(jref); });
    const auto jn = xa_list_len(jargs);
    if (!(al_equal(al_str(xa_air_inst_op(sx)), "l.storex") &&
      (xa_list_len(sxa) == int64_t{6}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sxa)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, sxa)), sb) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, sxa)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, sxa)), ln) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, sxa)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{3}, sxa)), int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, sxa)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{4}, sxa)), int64_t{19}) &&
      al_truthy(xa_air_sbb_uses_none_p(al_list(al_nth(int64_t{5}, sxa)), forb)) &&
      al_equal(al_str(xa_air_inst_op(ad)), "l.add") &&
      al_is_pair(add) &&
      (xa_list_len(ada) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ada)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ada)), ln) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ada)), al_sym("imm-i")) &&
      al_is_int(xa_air_v_op_arg1(al_nth(int64_t{1}, ada))) &&
      al_equal(al_str(xa_air_inst_op(st)), "l.store") &&
      (xa_list_len(sta) == int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, sta)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, sta))), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sta)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, sta)), sb) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, sta)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, sta)), int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, sta)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{3}, sta)), xa_air_v_dst_name(al_head(add))) &&
      (!al_is_null(jref)) &&
      ((jn == int64_t{1}) || (jn == int64_t{2})) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, jargs)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, jargs)), sb) &&
      ((jn == int64_t{1}) ||
        (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, jargs)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, jargs)), int64_t{1}))) &&
      al_truthy(xa_air_sbb_pure_slice_p(insts, int64_t{0}, al_fx_sub(n, int64_t{3}), forb, valtbl)))) {
      return nullptr;
    } else {
      const auto jid = al_get(blkidx, xa_air_v_op_arg1(jref));
      const auto w = xa_air_v_op_arg1(al_nth(int64_t{1}, ada));
      if ((!al_is_null(jid)) && (w >= int64_t{1}) && (w <= int64_t{8})) {
        return std::vector<AlVal>{
          al_reverse(xa_air_opt_gvn_prefix(insts, int64_t{0}, al_fx_sub(n, int64_t{3}), nullptr)),
          sx,
          w,
          jid,
          (jn == int64_t{2}),
          tm,
          xa_air_v_dst_name(al_head(add)),
        };
      } else {
        return nullptr;
      }
    }
  }
}

/// True when every instruction in `insts[i..n)` is pure (or an `l.loadx` on an immutable `(kind string)` container
/// that can never alias a mutable `!strbuf`) and never references any variable in `forbid`.
// local
[[nodiscard]] AlVal xa_air_sbb_pure_slice_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto forbid, auto valtbl) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ok_op = [&]() -> AlVal {
      if (al_equal(op, "l.add") ||
        al_equal(op, "l.sub") ||
        al_equal(op, "l.mul") ||
        al_equal(op, "l.and") ||
        al_equal(op, "l.or") ||
        al_equal(op, "l.xor") ||
        al_equal(op, "l.shl") ||
        al_equal(op, "l.shr") ||
        al_equal(op, "l.sar") ||
        al_equal(op, "l.zext") ||
        al_equal(op, "l.sext") ||
        al_equal(op, "l.trunc") ||
        al_equal(op, "l.bswap") ||
        al_equal(op, "l.val.bits") ||
        al_equal(op, "l.fix.word") ||
        al_equal(op, "h.const")) {
        return true;
      } else if (al_equal(op, "l.loadx") &&
        al_is_pair(as) &&
        al_is_pair(al_tail(as)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
        (!(al_truthy(xa_air_opt_licm_tag_p(xa_air_inst_attrs(ins), "volatile")))) &&
        al_truthy(xa_air_sbb_imm_str_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), valtbl))) {
        return true;
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(ok_op) && al_truthy(xa_air_sbb_uses_none_p(as, forbid))) {
      return xa_air_sbb_pure_slice_p(insts, al_fx_add(i, int64_t{1}), n, forbid, valtbl);
    } else {
      return nullptr;
    }
  }
}

/// Check if join block `jblk` (entered with `(sb [1])`) runs only pure / immutable-string work and ends by branching/jumping
/// to the next cap-check block `c2-id` on `sb-p`. Returns `(list j-id sb-p body-insts c2-id pwf-eq-or-nil)` or nil.
// local
[[nodiscard]] AlVal xa_air_sbb_match_join(auto jblk, auto pwf_p, auto blkidx, auto valtbl, auto extra_forb) {
  const auto ps = xa_air_blk_params(jblk);
  const auto insts = xa_air_blk_insts(jblk);
  const auto n = al_len(insts);
  const auto tm = xa_air_blk_term(jblk);
  if (al_is_null(tm) || (!(xa_list_len(ps) == (al_truthy(pwf_p) ? int64_t{2} : int64_t{1})))) {
    return nullptr;
  } else {
    const auto sb_p = xa_air_v_dst_name(al_nth(int64_t{0}, ps));
    const auto pwf_nm = al_if(al_truthy(pwf_p), [&]() { return xa_air_v_dst_name(al_nth(int64_t{1}, ps)); }, [&]() { return nullptr; });
    const auto f0 = al_if(al_is_null(extra_forb), [&]() { return AlMap{}; }, [&]() { return extra_forb; });
    const auto forb = al_if(al_is_null(pwf_nm), [&]() { return al_put(f0, sb_p, true); }, [&]() { return al_put(al_put(f0, sb_p, true), pwf_nm, true); });
    const auto top = al_str(xa_air_term_op(tm));
    const auto tas = xa_air_term_args(tm);
    if (al_truthy(pwf_p) &&
      al_equal(top, "br") &&
      (n >= int64_t{1}) &&
      (xa_list_len(tas) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(al_nth(int64_t{2}, tas)))) {
      const auto last = al_vec_ref(insts, al_fx_sub(n, int64_t{1}));
      const auto la = xa_air_inst_args(last);
      const auto ld = xa_air_inst_dsts(last);
      const auto c2id = al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{2}, tas)));
      if ((!al_is_null(c2id)) &&
        al_equal(al_str(xa_air_inst_op(last)), "l.eq") &&
        al_is_pair(ld) &&
        al_equal(xa_air_v_dst_name(al_head(ld)), xa_air_v_op_arg1(al_nth(int64_t{0}, tas))) &&
        (xa_list_len(la) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, la)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, la)), pwf_nm) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, la)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, la)), int64_t{0}) &&
        al_truthy(xa_air_sbb_pure_slice_p(insts, int64_t{0}, al_fx_sub(n, int64_t{1}), forb, valtbl))) {
        return al_list(
          xa_air_blk_id(jblk),
          sb_p,
          al_reverse(xa_air_opt_gvn_prefix(insts, int64_t{0}, al_fx_sub(n, int64_t{1}), nullptr)),
          c2id,
          xa_air_v_dst_name(al_head(ld)),
          pwf_nm
        );
      } else {
        return nullptr;
      }
    } else if (al_equal(top, "jump") &&
      (xa_list_len(tas) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(al_head(tas))) &&
      al_truthy(xa_air_sbb_pure_slice_p(insts, int64_t{0}, n, forb, valtbl))) {
      const auto c2id = al_get(blkidx, xa_air_v_op_arg1(al_head(tas)));
      if (al_is_null(c2id)) {
        return nullptr;
      } else {
        return al_list(
          xa_air_blk_id(jblk),
          sb_p,
          al_reverse(xa_air_opt_gvn_prefix(insts, int64_t{0}, n, nullptr)),
          c2id,
          nullptr,
          pwf_nm
        );
      }
    } else {
      return nullptr;
    }
  }
}

/// Collect a chain of `strbuf-push-*!` sites starting at `c0-id`: list of `(list cap-v fast-v join-or-nil)` (max 16).
// local
[[nodiscard]] AlVal xa_air_sbb_chain(auto cid, auto exp_sb, auto blocks, auto blkidx, auto pred_cnt, auto valtbl, auto cforb, auto seen, int64_t rem, auto acc) {
  if ((rem <= int64_t{0}) || al_has(seen, cid)) {
    return al_reverse(acc);
  } else {
    const auto cap = xa_air_sbb_match_cap(al_vec_ref(blocks, cid), blkidx, valtbl, al_is_null(exp_sb));
    if (al_is_null(cap) || ((!al_is_null(exp_sb)) && (!(al_equal(al_at_c<1>(cap), exp_sb))))) {
      return al_reverse(acc);
    } else {
      const auto fid = al_at_c<5>(cap);
      const auto cf1 = al_put(al_put(al_if(al_is_null(cforb), [&]() { return AlMap{}; }, [&]() { return cforb; }), al_at_c<7>(cap), true), al_at_c<8>(cap), true);
      const auto cf2 = al_if(al_is_null(exp_sb), [&]() { return cf1; }, [&]() { return al_put(al_put(cf1, al_at_c<2>(cap), true), al_at_c<3>(cap), true); });
      const auto fst = al_if(al_equal(al_get(pred_cnt, fid), int64_t{1}), [&]() { return xa_air_sbb_match_fast(al_vec_ref(blocks, fid), cap, blkidx, valtbl, cf2); }, [&]() { return nullptr; });
      if (al_is_null(fst)) {
        return al_reverse(acc);
      } else {
        const auto jid = al_at_c<3>(fst);
        const auto cf3 = al_put(cf2, al_at_c<6>(fst), true);
        const auto jn = al_if((rem > int64_t{1}), [&]() { return xa_air_sbb_match_join(al_vec_ref(blocks, jid), al_at_c<4>(fst), blkidx, valtbl, cf3); }, [&]() { return nullptr; });
        if (al_is_null(jn)) {
          return al_reverse(al_cons(al_list(cap, fst, nullptr), acc));
        } else {
          const auto c2 = al_nth(int64_t{3}, jn);
          if (al_is_null(xa_air_sbb_match_cap(al_vec_ref(blocks, c2), blkidx, valtbl, nullptr))) {
            return al_reverse(al_cons(al_list(cap, fst, nullptr), acc));
          } else {
            return xa_air_sbb_chain(
              c2,
              al_nth(int64_t{1}, jn),
              blocks,
              blkidx,
              pred_cnt,
              valtbl,
              cf3,
              al_put(seen, cid, true),
              al_fx_sub(rem, int64_t{1}),
              al_cons(al_list(cap, fst, jn), acc)
            );
          }
        }
      }
    }
  }
}

/// Add all defs from instruction list `is` into set `m`.
// local
[[nodiscard]] AlVal xa_air_sbb_add_defs(auto is, auto m) {
  if (al_is_null(is)) {
    return m;
  } else {
    const auto ds = xa_air_inst_dsts(al_head(is));
    return xa_air_sbb_add_defs(
      al_tail(is),
      al_if(al_is_pair(ds), [&]() { return al_put(m, xa_air_v_dst_name(al_head(ds)), true); }, [&]() { return m; })
    );
  }
}

/// Collect internal block IDs (`F_j`, intermediate `J_j`, and bypassed `C_{j+1}`/`G_{j+1}`/`pwf-cold` blocks strictly
/// before `J_k`) and internal defined SSA vars of chain `ch`.
// local
[[nodiscard]] AlVal xa_air_sbb_add_cold(auto blk, auto blkidx, auto bset, int64_t depth) {
  if ((depth <= int64_t{0}) || al_is_null(blk)) {
    return bset;
  } else {
    const auto id = xa_air_blk_id(blk);
    if (al_has(bset, id)) {
      return bset;
    } else {
      const auto b1 = al_put(bset, id, true);
      const auto tm = xa_air_blk_term(blk);
      const auto op = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
      const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
      if ((al_equal(op, "jump") || al_equal(op, "br")) && al_is_pair(tas)) {
        return xa_air_sbb_add_cold_refs(tas, blkidx, b1, al_fx_sub(depth, int64_t{1}));
      } else {
        return b1;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_sbb_add_cold_refs(auto tas, auto blkidx, auto bset, int64_t depth) {
  if (al_is_null(tas)) {
    return bset;
  } else {
    const auto a = al_head(tas);
    const auto tid = al_if(al_eq(xa_air_v_op_tag(a), al_sym("blk-ref")), [&]() { return al_get(blkidx, xa_air_v_op_arg1(a)); }, [&]() { return nullptr; });
    return xa_air_sbb_add_cold_refs(
      al_tail(tas),
      blkidx,
      al_if((al_is_null(tid) || al_has(bset, tid)), [&]() { return bset; }, [&]() { return al_put(bset, tid, true); }),
      depth
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_sbb_chain_sets(auto ch, auto blocks, auto blkidx, auto bset, auto dset, auto first_p) {
  if (al_is_null(ch)) {
    return al_cons(bset, dset);
  } else {
    const auto e = al_head(ch);
    const auto cap = al_nth(int64_t{0}, e);
    const auto fst = al_nth(int64_t{1}, e);
    const auto jn = al_nth(int64_t{2}, e);
    const auto b1 = al_put(bset, al_at_c<5>(cap), true);
    const auto d0 = al_put(al_put(al_put(dset, al_at_c<6>(fst), true), al_at_c<7>(cap), true), al_at_c<8>(cap), true);
    const auto d0b = al_if(al_truthy(first_p), [&]() { return d0; }, [&]() { return al_put(al_put(d0, al_at_c<2>(cap), true), al_at_c<3>(cap), true); });
    const auto d1 = xa_air_sbb_add_defs(al_at_c<0>(fst), d0b);
    if (al_is_null(jn) || al_is_null(al_tail(ch))) {
      return xa_air_sbb_chain_sets(al_tail(ch), blocks, blkidx, b1, d1, nullptr);
    } else {
      const auto jid = al_nth(int64_t{0}, jn);
      const auto jblk = al_vec_ref(blocks, jid);
      const auto jtm = xa_air_blk_term(jblk);
      const auto jtas = al_if(al_is_null(jtm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(jtm); });
      const auto pwf_id = [&]() -> AlVal {
        if (al_equal(al_str(xa_air_term_op(jtm)), "br") &&
          (xa_list_len(jtas) == int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, jtas)), al_sym("blk-ref"))) {
          return al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, jtas)));
        } else {
          return nullptr;
        }
      }();
      const auto c2 = al_nth(int64_t{0}, al_head(al_tail(ch)));
      const auto c2id = al_at_c<0>(c2);
      const auto g2id = al_get(blkidx, al_at_c<6>(c2));
      const auto b2 = al_put(al_put(b1, jid, true), c2id, true);
      const auto b3 = al_if(al_is_null(g2id), [&]() { return b2; }, [&]() { return al_put(b2, g2id, true); });
      const auto b4 = al_if(al_is_null(pwf_id), [&]() { return b3; }, [&]() { return xa_air_sbb_add_cold(al_vec_ref(blocks, pwf_id), blkidx, b3, int64_t{2}); });
      const auto peq = al_nth(int64_t{4}, jn);
      const auto pnm = al_nth(int64_t{5}, jn);
      const auto d1b = al_put(d1, al_nth(int64_t{1}, jn), true);
      const auto d1c = al_if(al_is_null(pnm), [&]() { return d1b; }, [&]() { return al_put(d1b, pnm, true); });
      const auto d2 = xa_air_sbb_add_defs(
        al_nth(int64_t{2}, jn),
        al_if(al_is_null(peq), [&]() { return d1c; }, [&]() { return al_put(d1c, peq, true); })
      );
      return xa_air_sbb_chain_sets(al_tail(ch), blocks, blkidx, b4, d2, nullptr);
    }
  }
}

/// Clone instruction list `is` with fresh `valtbl`-checked destination names and operand map `vm`; returns `(list rev-insts vm1 taken1)`.
// local
[[nodiscard]] AlVal xa_air_sbb_clone_insts(auto is, auto pfx, auto vm, auto valtbl, auto taken, auto acc) {
  if (al_is_null(is)) {
    return al_list(acc, vm, taken);
  } else {
    const auto ins = al_head(is);
    const auto ds = xa_air_inst_dsts(ins);
    const auto nargs = xa_air_opt_subst_ops(xa_air_inst_args(ins), vm, nullptr);
    const auto has_d = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto onm = al_if(al_truthy(has_d), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto nnm = al_if(al_truthy(has_d), [&]() { return xa_air_opt_loop_fresh_blk(al_cat(pfx, onm), "_", int64_t{0}, valtbl, taken); }, [&]() { return nullptr; });
    const auto tk1 = al_if(al_truthy(has_d), [&]() { return al_put(taken, nnm, true); }, [&]() { return taken; });
    const auto nds = al_if(al_truthy(has_d), [&]() { return al_list(al_list(nnm, xa_air_v_dst_type(al_head(ds)))); }, [&]() { return ds; });
    const auto nins = xa_air_mk_inst(
      nds,
      xa_air_inst_op(ins),
      nargs,
      xa_air_inst_facts(ins),
      xa_air_inst_src(ins),
      xa_air_inst_attrs(ins)
    );
    return xa_air_sbb_clone_insts(
      al_tail(is),
      pfx,
      al_if(al_truthy(has_d), [&]() { return al_put(vm, onm, al_list(al_sym("var"), nnm)); }, [&]() { return vm; }),
      valtbl,
      tk1,
      al_cons(nins, acc)
    );
  }
}

/// Build fused block instructions for chain `ch` using base `(sb, ln)` and byte offset `off`; returns `(vec rev-insts off need last-term taken)`.
// local
[[nodiscard]] AlVal xa_air_sbb_build_body(auto ch, auto sb, auto ln, int64_t off, int64_t need, auto pfx, auto vm, auto valtbl, auto taken, auto acc) {
  const auto e = al_head(ch);
  const auto cap = al_nth(int64_t{0}, e);
  const auto fst = al_nth(int64_t{1}, e);
  const auto jn = al_nth(int64_t{2}, e);
  const auto cl1 = xa_air_sbb_clone_insts(al_at_c<0>(fst), pfx, vm, valtbl, taken, acc);
  const auto vm1 = al_nth(int64_t{1}, cl1);
  const auto tk1 = al_nth(int64_t{2}, cl1);
  const auto sx = al_at_c<1>(fst);
  const auto sxa = xa_air_inst_args(sx);
  const auto vop = al_head(xa_air_opt_subst_ops(al_list(al_nth(int64_t{5}, sxa)), vm1, nullptr));
  const auto nsx = xa_air_mk_inst(
    nullptr,
    "l.storex",
    al_list(
      al_nth(int64_t{0}, sxa),
      al_list(al_sym("var"), sb),
      al_list(al_sym("var"), ln),
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), al_fx_add(int64_t{19}, off)),
      vop
    ),
    xa_air_inst_facts(sx),
    xa_air_inst_src(sx),
    xa_air_inst_attrs(sx)
  );
  const auto a = al_at_c<4>(cap);
  const auto w = al_at_c<2>(fst);
  const auto need1 = [&]() -> AlVal {
    const auto c = al_fx_add(off, a);
    if (c > need) {
      return c;
    } else {
      return need;
    }
  }();
  const auto off1 = al_fx_add(off, w);
  const auto acc1 = al_cons(nsx, al_nth(int64_t{0}, cl1));
  if (al_is_null(al_tail(ch))) {
    const auto ln_end = xa_air_opt_loop_fresh_blk(al_cat(pfx, "ln_end"), "_", int64_t{0}, valtbl, tk1);
    const auto tk2 = al_put(tk1, ln_end, true);
    const auto iad = xa_air_mk_inst(
      al_list(al_list(ln_end, "i64")),
      "l.add",
      al_list(al_list(al_sym("var"), ln), al_list(al_sym("imm-i"), off1)),
      nullptr,
      nullptr,
      nullptr
    );
    const auto ist = xa_air_mk_inst(
      nullptr,
      "l.store",
      al_list(
        al_list(al_sym("imm-type"), "i64"),
        al_list(al_sym("var"), sb),
        al_list(al_sym("imm-i"), int64_t{3}),
        al_list(al_sym("var"), ln_end)
      ),
      nullptr,
      nullptr,
      nullptr
    );
    const auto ltm = al_at_c<5>(fst);
    const auto jref = al_head(xa_air_term_args(ltm));
    const auto njargs = xa_air_opt_subst_ops(xa_air_v_op_arg2(jref), vm1, nullptr);
    const auto ntm = xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), xa_air_v_op_arg1(jref), njargs)),
      xa_air_term_src(ltm),
      xa_air_term_attrs(ltm)
    );
    return std::vector<AlVal>{al_cons(ist, al_cons(iad, acc1)), off1, need1, ntm, tk2};
  } else {
    const auto vm2 = al_put(vm1, al_nth(int64_t{1}, jn), al_list(al_sym("var"), sb));
    const auto cl2 = xa_air_sbb_clone_insts(al_nth(int64_t{2}, jn), pfx, vm2, valtbl, tk1, acc1);
    return xa_air_sbb_build_body(
      al_tail(ch),
      sb,
      ln,
      off1,
      need1,
      pfx,
      al_nth(int64_t{1}, cl2),
      valtbl,
      al_nth(int64_t{2}, cl2),
      al_nth(int64_t{0}, cl2)
    );
  }
}

/// Walk blocks `b..nb-1`, fusing every qualifying `strbuf-push-*!` chain of length >= 2.
// local
[[nodiscard]] AlVal xa_air_sbb_scan(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto pred_cnt, auto valtbl, auto taken, auto skip_m, auto edits, auto extra, int64_t seq) {
  if (b >= nb) {
    return al_list(edits, al_reverse(extra));
  } else if (al_has(skip_m, b)) {
    return xa_air_sbb_scan(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      pred_cnt,
      valtbl,
      taken,
      skip_m,
      edits,
      extra,
      seq
    );
  } else {
    const auto ch = xa_air_sbb_chain(
      b,
      nullptr,
      blocks,
      blkidx,
      pred_cnt,
      valtbl,
      nullptr,
      AlMap{},
      int64_t{16},
      nullptr
    );
    if (xa_list_len(ch) < int64_t{2}) {
      return xa_air_sbb_scan(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        pred_cnt,
        valtbl,
        taken,
        skip_m,
        edits,
        extra,
        seq
      );
    } else {
      const auto last_jid = al_at_c<3>(al_nth(int64_t{1}, al_head(al_reverse(ch))));
      const auto sets = xa_air_sbb_chain_sets(ch, blocks, blkidx, al_put(AlMap{}, b, true), AlMap{}, true);
      const auto bset = al_del(al_head(sets), last_jid);
      if (!(al_truthy(xa_air_sbb_no_escape_p(blocks, int64_t{0}, nb, bset, al_tail(sets))))) {
        return xa_air_sbb_scan(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          pred_cnt,
          valtbl,
          taken,
          skip_m,
          edits,
          extra,
          seq
        );
      } else {
        const auto c0 = al_nth(int64_t{0}, al_head(ch));
        const auto sb = al_at_c<1>(c0);
        const auto ln = al_at_c<2>(c0);
        const auto cp = al_at_c<3>(c0);
        const auto cblk = al_vec_ref(blocks, b);
        const auto cinsts = xa_air_blk_insts(cblk);
        const auto pfx = al_cat(xa_air_opt_loop_fresh_blk("sbb", "_", seq, valtbl, taken), "_");
        const auto bf_nm = xa_air_opt_loop_fresh_blk("sbb_f", "", seq, blkidx, taken);
        const auto bs_nm = xa_air_opt_loop_fresh_blk("sbb_s", "", seq, blkidx, al_put(taken, bf_nm, true));
        const auto tk2 = al_put(al_put(taken, bf_nm, true), bs_nm, true);
        const auto bd = xa_air_sbb_build_body(
          ch,
          sb,
          ln,
          int64_t{0},
          int64_t{0},
          pfx,
          AlMap{},
          valtbl,
          tk2,
          nullptr
        );
        const auto need = al_at_c<2>(bd);
        const auto tk3 = al_at_c<4>(bd);
        const auto le_nm = xa_air_opt_loop_fresh_blk(al_cat(pfx, "le"), "_", int64_t{0}, valtbl, tk3);
        const auto rm_nm = xa_air_opt_loop_fresh_blk(
          al_cat(pfx, "rm"),
          "_",
          int64_t{0},
          valtbl,
          al_put(tk3, le_nm, true)
        );
        const auto ok_nm = xa_air_opt_loop_fresh_blk(
          al_cat(pfx, "ok"),
          "_",
          int64_t{0},
          valtbl,
          al_put(al_put(tk3, le_nm, true), rm_nm, true)
        );
        const auto c1_nm = xa_air_opt_loop_fresh_blk(
          "sbb_c",
          "",
          seq,
          blkidx,
          al_put(al_put(al_put(tk3, le_nm, true), rm_nm, true), ok_nm, true)
        );
        const auto tk4 = al_put(al_put(al_put(al_put(tk3, le_nm, true), rm_nm, true), ok_nm, true), c1_nm, true);
        const auto nc_insts = xa_air_list_to_vec(
          al_list(
            al_at_c<0>(cinsts),
            al_at_c<1>(cinsts),
            xa_air_mk_inst(
              al_list(al_list(le_nm, "b1")),
              "l.ule",
              al_list(al_list(al_sym("var"), ln), al_list(al_sym("var"), cp)),
              nullptr,
              nullptr,
              nullptr
            )
          )
        );
        const auto nc_blk = xa_air_mk_blk(
          b,
          xa_air_blk_name(cblk),
          xa_air_blk_params(cblk),
          nc_insts,
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), le_nm),
              al_list(al_sym("blk-ref"), c1_nm, nullptr),
              al_list(al_sym("blk-ref"), bs_nm, nullptr)
            ),
            nullptr,
            nullptr
          ),
          xa_air_blk_attrs(cblk)
        );
        const auto c1_blk = xa_air_mk_blk(
          int64_t{-1},
          c1_nm,
          nullptr,
          xa_air_list_to_vec(
            al_list(
              xa_air_mk_inst(
                al_list(al_list(rm_nm, "i64")),
                "l.sub",
                al_list(al_list(al_sym("var"), cp), al_list(al_sym("var"), ln)),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(ok_nm, "b1")),
                "l.ule",
                al_list(al_list(al_sym("imm-i"), need), al_list(al_sym("var"), rm_nm)),
                nullptr,
                nullptr,
                nullptr
              )
            )
          ),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), ok_nm),
              al_list(al_sym("blk-ref"), bf_nm, nullptr),
              al_list(al_sym("blk-ref"), bs_nm, nullptr)
            ),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto bf_blk = xa_air_mk_blk(
          int64_t{-1},
          bf_nm,
          nullptr,
          xa_air_list_to_vec(al_reverse(al_at_c<0>(bd))),
          al_at_c<3>(bd),
          nullptr
        );
        const auto bs_blk = xa_air_mk_blk(
          int64_t{-1},
          bs_nm,
          nullptr,
          xa_air_list_to_vec(al_list(al_at_c<2>(cinsts), al_at_c<3>(cinsts))),
          xa_air_blk_term(cblk),
          al_list("cold")
        );
        const auto skip1 = xa_air_sbb_mark_chain(ch, skip_m);
        return xa_air_sbb_scan(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          pred_cnt,
          valtbl,
          tk4,
          skip1,
          al_put(edits, b, nc_blk),
          al_cons(bs_blk, al_cons(bf_blk, al_cons(c1_blk, extra))),
          al_fx_add(seq, int64_t{1})
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_sbb_mark_chain(auto ch, auto m) {
  if (al_is_null(ch)) {
    return m;
  } else {
    return xa_air_sbb_mark_chain(
      al_tail(ch),
      al_put(m, al_at_c<0>(al_nth(int64_t{0}, al_head(ch))), true)
    );
  }
}

/// Public entry: Coalesce straight-line `strbuf-push-*!` chains on `-O2` functions.
[[nodiscard]] AlVal xa_air_opt_sb_batch_fn(auto fn) {
  const auto attrs = xa_air_fn_attrs(fn);
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if ((nb < int64_t{6}) ||
    al_truthy(xa_air_v_has_attr_p(attrs, "opt-size")) ||
    (!al_truthy(xa_air_opt_loop_enabled_p(fn)))) {
    return xa_air_opt_sar3_cancel_fn(fn);
  } else {
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto valtbl = xa_air_fn_valtbl(fn);
    const auto pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, blkidx, AlMap{});
    const auto res = xa_air_sbb_scan(
      blocks,
      int64_t{0},
      nb,
      blkidx,
      pred_cnt,
      valtbl,
      AlMap{},
      AlMap{},
      AlMap{},
      nullptr,
      int64_t{0}
    );
    const auto edits = al_nth(int64_t{0}, res);
    const auto extra = al_nth(int64_t{1}, res);
    if (al_is_null(extra)) {
      return xa_air_opt_sar3_cancel_fn(fn);
    } else {
      const auto merged = xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, edits, nullptr);
      return xa_air_opt_sar3_cancel_fn(
        xa_air_opt_dce_fn(
          xa_air_opt_rebuild_fn(
            fn,
            xa_air_opt_l_append_blks(merged, int64_t{0}, nb, extra, nullptr)
          )
        )
      );
    }
  }
}

/// Build a 3-site PWF chain AIR-L fixture whose intermediate join `j1` loads `(len-of vj1)` so chain fusion clones it.
// local
[[nodiscard]] AlVal xa_air_opt_r496_pwf_src() {
  return al_cat("(air-module r496_pwf (func f ((v0 val ((kind u8-vec))) (x val (fix))) -> (val) (attrs (effects read write alloc move hp trap div) loop-opt)\n", "  (block h1 ((v0 val ((kind u8-vec))) (x val (fix)))\n", "    (= (sb1 i64) (l.tc.load (type i64) (sym sandbox))) (= (c1 b1) (l.ne sb1 (i 2))) (br c1 w1 f1))\n", "  (block w1 () (= (b1 i64) (l.val.bits v0)) (= (o1 i64) (l.sub b1 (i 5)))\n", "    (= (ow1 i64) (call.rt (sym rt_w1d_vec_writable) o1)) (= (wc1 b1) (l.ne ow1 (i 0))) (br wc1 p1 f1))\n", "  (block p1 () (= (z1 i8) (l.trunc (type i8) (i 1))) (l.store (type i8) v0 (i 11) z1) (jump j1 v0))\n", "  (block f1 () (attrs cold) (= (r1 val) (call.rt (sym rt_fbip_u8_vec_set) v0 (i 0) x)) (jump j1 r1))\n", "  (block j1 ((vj1 val)) (= (ln1 i64) (l.load (type i64) vj1 (i 3)) (facts (len-of vj1)))\n", "    (= (sb2 i64) (l.tc.load (type i64) (sym sandbox))) (= (c2 b1) (l.ne sb2 (i 2))) (br c2 w2 f2))\n", "  (block w2 () (= (b2 i64) (l.val.bits vj1)) (= (o2 i64) (l.sub b2 (i 5)))\n", "    (= (ow2 i64) (call.rt (sym rt_w1d_vec_writable) o2)) (= (wc2 b1) (l.ne ow2 (i 0))) (br wc2 p2 f2))\n", "  (block p2 () (= (t2 i8) (l.trunc (type i8) ln1)) (l.store (type i8) vj1 (i 12) t2) (jump j2 vj1))\n", "  (block f2 () (attrs cold) (= (r2 val) (call.rt (sym rt_fbip_u8_vec_set) vj1 (i 8) x)) (jump j2 r2))\n", "  (block j2 ((vj2 val)) (= (sb3 i64) (l.tc.load (type i64) (sym sandbox))) (= (c3 b1) (l.ne sb3 (i 2))) (br c3 w3 f3))\n", "  (block w3 () (= (b3 i64) (l.val.bits vj2)) (= (o3 i64) (l.sub b3 (i 5)))\n", "    (= (ow3 i64) (call.rt (sym rt_w1d_vec_writable) o3)) (= (wc3 b1) (l.ne ow3 (i 0))) (br wc3 p3 f3))\n", "  (block p3 () (= (z3 i8) (l.trunc (type i8) (i 3))) (l.store (type i8) vj2 (i 13) z3) (jump j3 vj2))\n", "  (block f3 () (attrs cold) (= (r3 val) (call.rt (sym rt_fbip_u8_vec_set) vj2 (i 16) x)) (jump j3 r3))\n", "  (block j3 ((vj3 val)) (ret vj3))))\n");
}

/// True when every instruction `len-of` fact in `blocks[b..nb)` references a value present in `vt` and none names `bad`.
// local
[[nodiscard]] AlVal xa_air_opt_r496_inst_lenof_ok_p(auto blocks, auto b, auto nb, auto vt, auto bad) {
  if (b >= nb) {
    return true;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto ok = xa_air_opt_r496_insts_lenof_ok_p(insts, int64_t{0}, al_len(insts), vt, bad);
    if (al_truthy(ok)) {
      return xa_air_opt_r496_inst_lenof_ok_p(blocks, al_fx_add(b, int64_t{1}), nb, vt, bad);
    } else {
      return nullptr;
    }
  }
}

/// Inner loop for `xa-air-opt-r496-inst-lenof-ok-p`.
// local
[[nodiscard]] AlVal xa_air_opt_r496_insts_lenof_ok_p(auto insts, auto i, auto n, auto vt, auto bad) {
  if (i >= n) {
    return true;
  } else {
    const auto fs = xa_air_inst_facts(al_vec_ref(insts, i));
    if (al_truthy(xa_air_opt_r496_facts_ok_p(fs, vt, bad))) {
      return xa_air_opt_r496_insts_lenof_ok_p(insts, al_fx_add(i, int64_t{1}), n, vt, bad);
    } else {
      return nullptr;
    }
  }
}

/// True when no `("len-of" v)` in `fs` is absent from `vt` or equals `bad`.
// local
[[nodiscard]] AlVal xa_air_opt_r496_facts_ok_p(auto fs, auto vt, auto bad) {
  if (al_is_null(fs)) {
    return true;
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "len-of") &&
    al_is_pair(al_tail(al_head(fs)))) {
    const auto vn = al_str(al_nth(int64_t{1}, al_head(fs)));
    if (al_equal(vn, bad) || al_is_null(al_get(vt, vn))) {
      return nullptr;
    } else {
      return xa_air_opt_r496_facts_ok_p(al_tail(fs), vt, bad);
    }
  } else {
    return xa_air_opt_r496_facts_ok_p(al_tail(fs), vt, bad);
  }
}

/// Regressions for 05712de25 AIR passes: (1) dom-prop must not alias raw-struct `vec` across `rt_b_vec_set` into `s104:`/`vl:`,
/// and (2) PWF straight-line store-chain fusion must rewrite `(len-of vj1)` facts on cloned instructions to `v0`.
[[nodiscard]] AlVal xa_air_opt_r496_selftest() {
  const auto s_dp = al_cat("(air-module r496_dp (func f ((v val ((kind vec))) (k val (fix)) (x val)) -> (i64)\n", "  (attrs (effects write alloc trap) loop-opt)\n", "  (block e ((v val ((kind vec))) (k val (fix)) (x val))\n", "    (= (v2 val) (call.rt (sym rt_b_vec_set) v k x))\n", "    (= (h2 i64) (l.load (type i64) v2 (i -5))) (= (sub2 i64) (l.and h2 (i 248)))\n", "    (= (c b1) (l.eq sub2 (i 104))) (br c ok bad))\n", "  (block ok () (= (l2 i64) (l.load (type i64) v2 (i 3))) (= (l1 i64) (l.load (type i64) v (i 3)))\n", "    (= (sum i64) (l.add l2 l1)) (ret sum))\n", "  (block bad () (attrs cold) (ret (i 0)))))\n");
  const auto p_dp = xa_air_parse_str(s_dp);
  const auto f_dp = al_if(al_truthy(xa_air_err_p(p_dp)), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_dom_prop_fn(al_head(xa_air_mod_funcs(al_tail(p_dp)))); });
  const auto dp_ok = ((!al_is_null(f_dp)) && (xa_air_opt_st_count_op(f_dp, "l.load") == int64_t{3}));
  const auto p_pw = xa_air_parse_str(xa_air_opt_r496_pwf_src());
  const auto m_pw = al_if(al_truthy(xa_air_err_p(p_pw)), [&]() { return nullptr; }, [&]() { return al_tail(p_pw); });
  const auto f_pw0 = al_if(al_is_null(m_pw), [&]() { return nullptr; }, [&]() { return al_head(xa_air_mod_funcs(m_pw)); });
  const auto f_pw = al_if(al_is_null(f_pw0), [&]() { return nullptr; }, [&]() { return xa_air_pwf_run(f_pw0, xa_air_fn_blocks(f_pw0), al_len(xa_air_fn_blocks(f_pw0)), AlMap{}); });
  const auto p1_blk = al_if(al_is_null(f_pw), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_blk_named_like(f_pw, "p1"); });
  const auto vr_pw = al_if(al_is_null(f_pw), [&]() { return nullptr; }, [&]() { return xa_air_verify_mod_opts(xa_air_mk_mod("r496_pwf", nullptr, al_list(f_pw), nullptr), true); });
  const auto pw_ok = al_and(
    (!al_is_null(f_pw)),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(p1_blk)),
        [&]() -> AlVal {
          return al_and(
            (al_len(xa_air_blk_insts(p1_blk)) >= int64_t{4}),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_r496_inst_lenof_ok_p(
                  std::vector<AlVal>{p1_blk},
                  int64_t{0},
                  int64_t{1},
                  xa_air_fn_valtbl(f_pw),
                  "vj1"
                ),
                [&]() -> AlVal {
                  return ((!al_is_null(vr_pw)) && (!al_is_null(al_head(vr_pw))));
                }
              );
            }
          );
        }
      );
    }
  );
  const auto pst = al_put(al_put(al_put(al_put(AlMap{}, "v0", al_cons(al_sym("f64"), "p0")), "v1", al_cons(al_sym("f64"), "p1")), "v2", al_cons(al_sym("f64"), "p0")), "v3", al_cons(al_sym("f64"), nullptr));
  const auto pl2 = al_list(al_cons(int64_t{0}, "a"), al_cons(int64_t{1}, "b"));
  const auto pl1 = al_list(al_cons(int64_t{0}, "a"));
  const auto ptw_prov_ok = al_and(
    xa_air_ptw_call_args_ok_p(
      pl2,
      al_list(al_list(al_sym("var"), "v0"), al_list(al_sym("var"), "v1")),
      pst,
      al_sym("f64")
    ),
    [&]() -> AlVal {
      return al_and(
        (!(al_truthy(xa_air_ptw_call_args_ok_p(
          pl2,
          al_list(al_list(al_sym("var"), "v0"), al_list(al_sym("var"), "v2")),
          pst,
          al_sym("f64")
        )))),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xa_air_ptw_call_args_ok_p(
              pl2,
              al_list(al_list(al_sym("var"), "v0"), al_list(al_sym("var"), "v3")),
              pst,
              al_sym("f64")
            )))),
            [&]() -> AlVal {
              return al_and(
                xa_air_ptw_call_args_ok_p(
                  pl1,
                  al_list(al_list(al_sym("var"), "v3")),
                  pst,
                  al_sym("f64")
                ),
                [&]() -> AlVal {
                  return (al_equal(xa_air_ptw_meet_val(al_cons(al_sym("f64"), "p0"), al_cons(al_sym("f64"), "p1")), al_cons(al_sym("f64"), nullptr)) &&
                    al_equal(xa_air_ptw_meet_val(al_cons(al_sym("f64"), "p0"), al_cons(al_sym("f64"), "p0")), al_cons(al_sym("f64"), "p0")));
                }
              );
            }
          );
        }
      );
    }
  );
  const auto s_rg = al_cat("(air-module c3_sl_retguard\n", "  (func lp_any ((x val) (n i64)) -> (val) (attrs (effects div) loop-opt)\n", "    (block e ((x val) (n i64)) (jump (h x n)))\n", "    (block h ((px val) (pn i64)) (attrs loop-header) (= (c b1) (l.le pn (i 0))) (br c d s))\n", "    (block s () (= (nn i64) (l.sub pn (i 1))) (jump (h px nn)))\n", "    (block d () (ret px)))\n", "  (func caller ((v val) (n i64)) -> (val) (attrs (effects trap div) loop-opt)\n", "    (block e ((v val) (n i64)) (tailcall (sym lp_any) v n (attr ret-guard \"fix\")))))\n");
  const auto p_rg = xa_air_parse_str(s_rg);
  const auto fns_rg = al_if(al_truthy(xa_air_err_p(p_rg)), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_inline_straight_mod(xa_air_mod_funcs(al_tail(p_rg))); });
  const auto fc_rg = al_if(al_is_null(fns_rg), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn_loop(fns_rg, "caller"); });
  const auto vr_rg = al_if(al_is_null(fns_rg), [&]() { return nullptr; }, [&]() { return xa_air_verify_mod(xa_air_mk_mod("c3_sl_retguard", nullptr, fns_rg, nullptr)); });
  const auto rg_ok = ((!al_is_null(fc_rg)) &&
    (!al_is_null(vr_rg)) &&
    (!al_is_null(al_head(vr_rg))) &&
    (xa_air_opt_st_count_callee(fc_rg, "lp_any") == int64_t{1}));
  return al_append(xa_air_opt_licm_st_fails(
    al_list(
      xa_air_opt_licm_st_check(dp_ok, "r496-dp-raw-vec-set-no-vl-cse"),
      xa_air_opt_licm_st_check(pw_ok, "r496-pwf-chain-lenof-fact-subst"),
      xa_air_opt_licm_st_check(ptw_prov_ok, "ptw-provenance-alias-guard"),
      xa_air_opt_licm_st_check(rg_ok, "c3-sl-loop-retguard-fix-kept"),
      xa_air_opt_licm_st_check(xa_air_opt_r2_st_guards_p(), "r2-trm-width-and-r3-sink-refine")
    ),
    nullptr
  ), xa_air_opt_l_c3_selftest());
}

