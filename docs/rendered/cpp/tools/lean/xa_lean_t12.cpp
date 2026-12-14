// [Alien pure view (cpp) | 102 fns, 0 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_fx_add(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) + static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) + AlVal(b); }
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
template <typename T> inline bool al_is_vec(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.size(); x.data(); } && !std::is_same_v<D, std::string>) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_vec(*x);
  else { (void)x; return false; }
}
template <typename T> inline bool al_is_sym(const T& x) {
  if constexpr (requires { x.is_sym(); }) return x.is_sym();
  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_sym(*x);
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
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] std::optional<std::string> xal_t12_union_dup_error(AlVal ty);
[[nodiscard]] std::vector<std::string> xal_t12_union_symlits(AlVal xs, std::vector<std::string> acc);
[[nodiscard]] bool xal_t12_union_has_nested_or_p(AlVal xs);
[[nodiscard]] bool xal_t12_mentions_symlit_p(AlVal ty);
[[nodiscard]] bool xal_t12_mentions_symlit_list(AlVal xs);
[[nodiscard]] bool xal_t12_nested_symlit_top_list(AlVal xs);
[[nodiscard]] bool xal_t12_nested_symlit_list(AlVal xs);
[[nodiscard]] bool xal_t12_all_pairs_p(AlVal xs);
[[nodiscard]] bool xal_t12_ty_nonlen_list(AlVal xs, AlVal lv);
[[nodiscard]] int64_t xal_t12_len_slot_of(AlVal ty);
[[nodiscard]] std::unordered_map<std::string, bool> xal_t12_put_names(std::vector<std::string> nms, std::unordered_map<std::string, bool> acc);
[[nodiscard]] AlVal xal_t14_member_prop(std::vector<std::string> members, AlSym binder, std::vector<AlVal> acc);
[[nodiscard]] bool xal_t14_nullary_ctor_p(AlSym p, AlVal tenv);
[[nodiscard]] std::vector<AlVal> xal_t14_sig_and_field_types(std::vector<AlVal> defuns, AlVal vmap, AlVal sop);
[[nodiscard]] std::vector<AlVal> xal_t14_defun_types(std::vector<AlVal> defuns, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xal_t14_entry_types(std::vector<AlVal> ks, AlVal m, std::vector<AlVal> acc);
[[nodiscard]] std::unordered_map<AlVal, bool> xal_t14_proof_generic_adts(std::vector<AlVal> stk, AlVal tenv, std::unordered_map<AlVal, bool> acc);
[[nodiscard]] std::unordered_map<AlVal, bool> xal_t14_generic_ctors(std::vector<AlVal> ks, AlVal vmap, std::unordered_map<AlVal, bool> gen, std::unordered_map<AlVal, bool> acc);
[[nodiscard]] std::unordered_map<AlVal, bool> xal_t14_union_loop(std::vector<AlVal> ks, std::unordered_map<AlVal, bool> acc);
[[nodiscard]] std::vector<AlVal> xal_t14_drop_types(std::vector<AlVal> fs, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xal_t14_clause_bodies(AlVal cls, std::vector<AlVal> stk);
[[nodiscard]] bool xal_t14_after_pat_p(AlVal p);
[[nodiscard]] std::unordered_map<AlVal, bool> xal_t14_with_writes(std::unordered_map<AlVal, bool> names, std::unordered_map<AlVal, bool> ctors);
[[nodiscard]] std::pair<bool, AlVal> xal_t14_check_typed_proof_sigs(std::vector<AlVal> defuns, AlVal tsigs, AlVal tenv);
[[nodiscard]] std::pair<bool, AlVal> xal_t14_untyped_ctor_loop(std::vector<AlVal> defuns, AlVal tsigs, std::unordered_map<AlVal, bool> names);

/// Byte-wise `<` on two strings, used to canonicalize symbol-union member lists so
/// two spellings of one closed union produce the identical internal kind.
// local
[[nodiscard]] bool xal_t12_str_lt_loop(std::string a, std::string b, int64_t i, int64_t na, int64_t nb) {
  if (i >= na) {
    return (nb > na);
  } else if (i >= nb) {
    return false;
  } else {
    const auto ca = al_at(a, i);
    const auto cb = al_at(b, i);
    if (ca < cb) {
      return true;
    } else if (ca > cb) {
      return false;
    } else {
      return xal_t12_str_lt_loop(a, b, al_fx_add(i, int64_t{1}), na, nb);
    }
  }
}

/// Total order on member names; `xal-t12-sort-strs` relies on it for a canonical kind.
// local
[[nodiscard]] bool xal_t12_str_lt_p(std::string a, std::string b) {
  return xal_t12_str_lt_loop(a, b, int64_t{0}, al_len(a), al_len(b));
}

/// Inserts one name into an already sorted list, keeping the ascending order.
// local
[[nodiscard]] std::vector<std::string> xal_t12_insert_str(std::string x, std::vector<std::string> xs, std::vector<std::string> acc) {
  if (al_list_empty(xs)) {
    return xal_rev_append(acc, al_list(x));
  } else if (xal_t12_str_lt_p(x, al_head(xs))) {
    return xal_rev_append(acc, al_cons(x, xs));
  } else {
    return xal_t12_insert_str(x, al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Insertion-sorts member names; unions are tiny, so the quadratic cost is irrelevant.
// local
[[nodiscard]] std::vector<std::string> xal_t12_sort_strs(std::vector<std::string> xs, std::vector<std::string> acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return xal_t12_sort_strs(al_tail(xs), xal_t12_insert_str(al_head(xs), acc, {}));
  }
}

/// Reports the first name repeated in a sorted list, so a duplicate union arm is rejected
/// instead of being silently de-duplicated.
// local
[[nodiscard]] std::optional<std::string> xal_t12_sorted_dup(std::vector<std::string> xs) {
  if (al_list_empty(xs)) {
    return std::nullopt;
  } else if (al_list_empty(al_tail(xs))) {
    return std::nullopt;
  } else if (al_equal(al_head(xs), al_head(al_tail(xs)))) {
    return al_head(xs);
  } else {
    return xal_t12_sorted_dup(al_tail(xs));
  }
}

/// A singleton symbol literal names a REAL symbol: `'nil`, `'t` and an empty name are not types.
// local
[[nodiscard]] bool xal_t12_sym_ok_p(AlVal s) {
  return (al_is_sym(s) &&
    (!al_is_null(s)) &&
    (!(al_eq(s, true))) &&
    (al_len(al_str(s)) > int64_t{0}));
}

/// Recognizes the reader form of `'x`, whatever the quoted datum turns out to be.
// local
[[nodiscard]] bool xal_t12_quote_form_p(AlVal ty) {
  return (al_is_pair(ty) &&
    al_truthy(xal_proper_list_p(ty)) &&
    (xal_proper_list_len(ty) == int64_t{2}) &&
    al_eq(al_head(ty), al_sym("quote")));
}

/// Interned name of a valid singleton symbol literal type, or nil when the quoted datum is
/// not a real symbol (`'nil`, `'t`, `'(a b)`, `'"s"`, `'3` all yield nil).
[[nodiscard]] std::optional<std::string> xal_t12_symlit_name(AlVal ty) {
  if (xal_t12_quote_form_p(ty) && xal_t12_sym_ok_p(al_head(al_tail(ty)))) {
    return al_str(al_head(al_tail(ty)));
  } else {
    return std::nullopt;
  }
}

/// Collects member names of a union whose arms are ALL singleton symbol literals;
/// nil as soon as one arm is an ordinary type, which marks the union as mixed, not closed.
// local
[[nodiscard]] std::optional<std::vector<std::string>> xal_t12_union_names(AlVal xs, std::vector<std::string> acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (!al_is_pair(xs)) {
    return std::nullopt;
  } else {
    const auto nm = xal_t12_symlit_name(al_head(xs));
    if (al_is_null(nm)) {
      return std::nullopt;
    } else {
      return xal_t12_union_names(al_tail(xs), al_cons(nm, acc));
    }
  }
}

/// Is this type expression an `(or ...)` head, under any accepted spelling?
// local
[[nodiscard]] bool xal_t12_or_head_p(AlVal ty) {
  return (al_is_pair(ty) &&
    al_truthy(xal_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    (!(al_eq(al_head(ty), true))) &&
    al_equal(al_string_downcase(al_str(al_head(ty))), "or"));
}

/// Raw (unsorted, possibly duplicated) member names of a closed singleton symbol union,
/// covering both the one-member spelling `'ok` and `(or 'get 'post)`.
// local
[[nodiscard]] std::optional<std::vector<std::string>> xal_t12_raw_symset(AlVal ty) {
  const auto one = xal_t12_symlit_name(ty);
  if (!al_is_null(one)) {
    return al_list(one);
  } else if (xal_t12_or_head_p(ty)) {
    return xal_t12_union_names(al_tail(ty), {});
  } else {
    return std::nullopt;
  }
}

/// Drops repeated names from an already sorted list, so the canonical kind really is duplicate
/// free (the duplicate-preserving sort is what `xal-t12-symtype-error` needs to REPORT them).
// local
[[nodiscard]] std::vector<std::string> xal_t12_dedup_sorted(std::vector<std::string> xs, std::vector<std::string> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(acc) && al_equal(al_head(xs), al_head(acc))) {
    return xal_t12_dedup_sorted(al_tail(xs), acc);
  } else {
    return xal_t12_dedup_sorted(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Cross-tool parity caps from the shared SPEC: at most 512 arms in a closed symbol union and at
/// most 64 predicates in a refinement, so no tool can be driven past another's limit.
[[nodiscard]] int64_t xal_t12_max_union_arms() {
  return int64_t{512};
}

/// Predicate-count cap of one refinement, shared with `alien-verify` and `alien-opt`.
[[nodiscard]] int64_t xal_t12_max_preds() {
  return int64_t{64};
}

/// Canonical internal kind `(symset "a" "b" ...)` of a closed singleton symbol union, with
/// members sorted and de-duplicated; nil for every other type expression (a mixed union
/// included, since only a closed union drives `case` exhaustiveness).
[[nodiscard]] AlVal xal_t12_symset_kind(AlVal ty) {
  const auto raw = xal_t12_raw_symset(ty);
  if (al_list_empty(raw)) {
    return nullptr;
  } else {
    return al_cons(al_sym("symset"), xal_t12_dedup_sorted(xal_t12_sort_strs((*raw), {}), {}));
  }
}

/// Does this internal kind descriptor carry a closed singleton symbol union?
[[nodiscard]] bool xal_t12_symset_kind_p(AlVal k) {
  return (al_is_pair(k) &&
    al_truthy(xal_proper_list_p(k)) &&
    al_eq(al_head(k), al_sym("symset")) &&
    al_is_pair(al_tail(k)));
}

/// Member name list of a `(symset ...)` kind.
[[nodiscard]] std::vector<std::string> xal_t12_symset_members(AlVal k) {
  if (xal_t12_symset_kind_p(k)) {
    return al_tail(k);
  } else {
    return {};
  }
}

/// Is `x` one of the member names? Membership drives both `case` reachability and subkinding.
[[nodiscard]] bool xal_t12_member_p(std::string x, std::vector<std::string> xs) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_equal(x, al_head(xs))) {
    return true;
  } else {
    return xal_t12_member_p(x, al_tail(xs));
  }
}

/// Keeps a typed call site that passes a symbol literal (or a branch over several) to a
/// closed-symbol-union position on the typed lane instead of dropping the caller to the AVal
/// model. Every receiving position of a closed union carries its membership as a kernel-checked
/// obligation (a parameter as `_h_reqN`, a return or a constructor field as a `_spec` conjunct),
/// so a member argument is discharged and a non-member such as `'delete` is REFUTED by the Lean
/// kernel rather than silently skipped. Membership is deliberately not pre-filtered here: the
/// kernel, not this classifier, is what decides it.
[[nodiscard]] bool xal_t12_symset_flow_ok_p(AlVal actual, AlVal expected) {
  return (xal_t12_symset_kind_p(actual) && xal_t12_symset_kind_p(expected));
}

/// Least upper bound of two closed-symbol-union kinds at a control-flow merge, so
/// `(if c 'get 'post)` is kinded `(symset "get" "post")` rather than failing to join two
/// one-member kinds; members stay sorted and de-duplicated to keep kinds comparable with `equal`.
[[nodiscard]] AlVal xal_t12_symset_join(AlVal a, AlVal b) {
  if (!(xal_t12_symset_kind_p(a) && xal_t12_symset_kind_p(b))) {
    return nullptr;
  } else {
    return al_cons(al_sym("symset"), xal_t12_dedup_sorted(
      xal_t12_sort_strs(
        xal_append_fast(xal_t12_symset_members(a), xal_t12_symset_members(b)),
        {}
      ),
      {}
    ));
  }
}

/// Rejects the malformed singleton-symbol spellings with a precise message; nil when the type
/// expression is either a well-formed closed union or simply not a symbol-literal type at all.
[[nodiscard]] std::optional<std::string> xal_t12_symtype_error(AlVal ty) {
  if (xal_t12_quote_form_p(ty) && al_is_null(xal_t12_symlit_name(ty))) {
    return al_cat("Type error: singleton symbol literal type must quote a real symbol, not ", al_format_sexp(al_head(al_tail(ty))));
  } else if (xal_t12_or_head_p(ty) && (xal_proper_list_len(al_tail(ty)) > xal_t12_max_union_arms())) {
    return al_cat("Type error: singleton symbol union exceeds the ", al_str(xal_t12_max_union_arms()), " arm cap");
  } else if (!xal_t12_or_head_p(ty)) {
    return std::nullopt;
  } else if (xal_t12_union_has_nested_or_p(al_tail(ty)) && xal_t12_mentions_symlit_p(ty)) {
    return al_cat("Type error: nested union ", al_format_sexp(ty), " may not carry singleton symbol literals; write one flat (or ...)");
  } else if (!al_is_null(xal_t12_union_dup_error(ty))) {
    return xal_t12_union_dup_error(ty);
  } else {
    const auto raw = xal_t12_raw_symset(ty);
    if (al_list_empty(raw)) {
      return std::nullopt;
    } else if (xal_proper_list_len(raw) == int64_t{1}) {
      return al_cat("Type error: one-arm singleton symbol union ", al_format_sexp(ty), " is not a union; write ", al_format_sexp(al_head(al_tail(ty))));
    } else {
      const auto dup = xal_t12_sorted_dup(xal_t12_sort_strs((*raw), {}));
      if (al_is_null(dup)) {
        return std::nullopt;
      } else {
        return al_cat("Type error: duplicate member '", dup, " in singleton symbol union ", al_format_sexp(ty));
      }
    }
  }
}

/// Message naming a symbol-literal arm repeated in a union, whether or not the union is closed.
// local
[[nodiscard]] std::optional<std::string> xal_t12_union_dup_error(AlVal ty) {
  const auto dup = xal_t12_sorted_dup(xal_t12_sort_strs(xal_t12_union_symlits(al_tail(ty), {}), {}));
  if (al_is_null(dup)) {
    return std::nullopt;
  } else {
    return al_cat("Type error: duplicate member '", dup, " in singleton symbol union ", al_format_sexp(ty));
  }
}

/// Member names of the singleton symbol arms of a union, ordinary type arms skipped.  A duplicate
/// among them is rejected whether or not the union is closed.
// local
[[nodiscard]] std::vector<std::string> xal_t12_union_symlits(AlVal xs, std::vector<std::string> acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    const auto nm = xal_t12_symlit_name(al_head(xs));
    return xal_t12_union_symlits(
      al_tail(xs),
      al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return al_cons(nm, acc); })
    );
  }
}

/// Is one of this union's arms itself an `(or ...)`?  A nested union carrying symbol literals is
/// rejected rather than flattened, so both tools read one flat member list.
// local
[[nodiscard]] bool xal_t12_union_has_nested_or_p(AlVal xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xal_t12_or_head_p(al_head(xs))) {
    return true;
  } else {
    return xal_t12_union_has_nested_or_p(al_tail(xs));
  }
}

/// Does a type expression mention a singleton symbol literal anywhere?
// local
[[nodiscard]] bool xal_t12_mentions_symlit_p(AlVal ty) {
  if (!al_is_null(xal_t12_symlit_name(ty))) {
    return true;
  } else if (!al_is_pair(ty)) {
    return false;
  } else if (!al_truthy(xal_proper_list_p(ty))) {
    return false;
  } else {
    return xal_t12_mentions_symlit_list(al_tail(ty));
  }
}

/// Scans a type-argument list for a singleton symbol literal.
// local
[[nodiscard]] bool xal_t12_mentions_symlit_list(AlVal xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xal_t12_mentions_symlit_p(al_head(xs))) {
    return true;
  } else {
    return xal_t12_mentions_symlit_list(al_tail(xs));
  }
}

/// Does any nested position of a type expression hold a quoted symbol? A singleton symbol type
/// is only valid in parameter, return, field and alias-target position, so a nested one is rejected.
[[nodiscard]] bool xal_t12_nested_symlit_p(AlVal ty, bool top_p) {
  if (xal_t12_quote_form_p(ty)) {
    return (!top_p);
  } else if (!al_is_pair(ty)) {
    return false;
  } else if (!al_truthy(xal_proper_list_p(ty))) {
    return false;
  } else if (top_p && xal_t12_or_head_p(ty)) {
    return xal_t12_nested_symlit_top_list(al_tail(ty));
  } else {
    return xal_t12_nested_symlit_list(al_tail(ty));
  }
}

/// Applies the nested-position test to union arms, which inherit the union's own position.
[[nodiscard]] bool xal_t12_nested_symlit_top_list(AlVal xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xal_t12_nested_symlit_p(al_head(xs), true)) {
    return true;
  } else {
    return xal_t12_nested_symlit_top_list(al_tail(xs));
  }
}

/// Scans a type-argument list for a quoted symbol in a position nothing can discharge.
[[nodiscard]] bool xal_t12_nested_symlit_list(AlVal xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xal_t12_nested_symlit_p(al_head(xs), false)) {
    return true;
  } else {
    return xal_t12_nested_symlit_list(al_tail(xs));
  }
}

/// A binder must be a real symbol that is not a builtin type name.  It deliberately does NOT have
/// to differ from a declared type name: Alien folds symbol case, so `(type P (i64 p ...))` reads as
/// `(type p (i64 p ...))`, and there the binder SHADOWS the alias inside the predicate.  The base is
/// constrained separately by `xal-t12-atomic-base-p`, so nothing is confused by allowing this.
// local
[[nodiscard]] bool xal_t12_binder_ok_p(AlVal b, AlVal tmap) {
  return (al_is_sym(b) &&
    (!al_is_null(b)) &&
    (!(al_eq(b, true))) &&
    (!(al_eq(b, al_sym("_")))) &&
    (al_len(al_str(b)) > int64_t{0}) &&
    (!al_truthy(xal_known_type_sym_p(b))) &&
    (true || al_is_null(tmap)));
}

/// Binder hygiene: a refinement binder may not shadow a declared type, struct, ADT or variant name,
/// nor a builtin operation.  The alias's OWN name is the one exemption, because Alien folds symbol
/// case and module flattening qualifies a binder and its alias to the same symbol, so
/// `(type P (i64 p (>= p 1)))` is a legitimate shadow of the alias inside its own predicate.
[[nodiscard]] std::optional<std::string> xal_t12_binder_hygiene_error(AlVal b, std::unordered_map<AlVal, bool> blocked, AlVal self) {
  if ((!al_is_null(self)) && al_eq(b, self)) {
    return std::nullopt;
  } else if (al_has(blocked, b)) {
    return al_cat("Type error: refinement binder ", al_str(b), " shadows a declared type, struct, ADT or variant name");
  } else if (al_truthy(xal_pure_builtin_p(b)) || al_truthy(xal_impure_op_p(b))) {
    return al_cat("Type error: refinement binder ", al_str(b), " shadows the builtin operation ", al_str(b));
  } else {
    return std::nullopt;
  }
}

/// Reports a refinement that declares more predicates than the shared cross-tool cap allows.
[[nodiscard]] std::optional<std::string> xal_t12_pred_cap_error(AlVal ty) {
  if (xal_proper_list_len(al_tail(al_tail(ty))) <= xal_t12_max_preds()) {
    return std::nullopt;
  } else {
    return al_cat("Type error: refinement ", al_format_sexp(al_head(ty)), " exceeds the ", al_str(xal_t12_max_preds()), " predicate cap");
  }
}

/// A refinement base must name an ATOMIC type: a builtin scalar, or a declared 0-arity user type or
/// refinement alias.  Container and length-indexed heads are excluded, so `(i64-vec N)` and
/// `(map a (> a 1))` keep their ordinary readings instead of being parsed as refinements.
// local
[[nodiscard]] bool xal_t12_atomic_base_p(AlVal b, AlVal tmap) {
  if (!(al_is_sym(b) && (!al_is_null(b)) && (!(al_eq(b, true))))) {
    return false;
  } else {
    const auto s = al_string_downcase(al_str(b));
    return (al_equal(s, "i64") ||
      al_equal(s, "int") ||
      al_equal(s, "integer") ||
      al_equal(s, "fixnum") ||
      al_equal(s, "f64") ||
      al_equal(s, "float") ||
      al_equal(s, "bool") ||
      al_equal(s, "boolean") ||
      al_equal(s, "str") ||
      al_equal(s, "string") ||
      al_equal(s, "sym") ||
      al_equal(s, "symbol") ||
      al_equal(s, "num") ||
      al_equal(s, "number") ||
      ((!al_truthy(xal_known_type_sym_p(b))) &&
        (!al_is_null(tmap)) &&
        al_has(tmap, b) &&
        al_truthy(xal_tmap_entry_is_zero_p(al_get(tmap, b)))));
  }
}

/// Recognizes the GRAMMAR-LOCKed refinement shape: a proper list of length >= 3 whose head is a
/// symbol naming a base type, whose second element is a fresh binder and whose remaining
/// elements are all pairs (pure boolean contract expressions over the binder).
[[nodiscard]] bool xal_t12_refine_form_p(AlVal ty, AlVal tmap) {
  return (al_is_pair(ty) &&
    al_truthy(xal_proper_list_p(ty)) &&
    (xal_proper_list_len(ty) >= int64_t{3}) &&
    xal_t12_atomic_base_p(al_head(ty), tmap) &&
    xal_t12_binder_ok_p(al_head(al_tail(ty)), tmap) &&
    xal_t12_all_pairs_p(al_tail(al_tail(ty))));
}

/// Every predicate of a refinement must be a compound form; a bare symbol or literal is not one.
[[nodiscard]] bool xal_t12_all_pairs_p(AlVal xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return false;
  } else if (!al_is_pair(al_head(xs))) {
    return false;
  } else {
    return xal_t12_all_pairs_p(al_tail(xs));
  }
}

/// Flags the length-2 spelling `(i64 p)`, which carries no predicate and is therefore rejected
/// rather than silently treated as an ordinary alias with a stray binder.
[[nodiscard]] bool xal_t12_refine_zero_pred_p(AlVal ty, AlVal tmap) {
  return (al_is_pair(ty) &&
    al_truthy(xal_proper_list_p(ty)) &&
    (xal_proper_list_len(ty) == int64_t{2}) &&
    xal_t12_atomic_base_p(al_head(ty), tmap) &&
    xal_t12_binder_ok_p(al_head(al_tail(ty)), tmap));
}

/// Collects every symbol occurring anywhere in a form, used to build the parameter and
/// lexically-bound name sets the pass compares against.
[[nodiscard]] std::unordered_map<AlVal, bool> xal_t12_syms_loop(std::vector<AlVal> work, std::unordered_map<AlVal, bool> acc) {
  if (al_list_empty(work)) {
    return acc;
  } else {
    const auto e = al_head(work);
    const auto rem = al_tail(work);
    if (al_is_sym(e) && (!al_is_null(e)) && (!(al_eq(e, true)))) {
      return xal_t12_syms_loop(rem, al_put(acc, e, true));
    } else if (al_is_pair(e)) {
      return xal_t12_syms_loop(al_cons(al_head(e), al_cons(al_tail(e), rem)), acc);
    } else {
      return xal_t12_syms_loop(rem, acc);
    }
  }
}

/// Is every value position of a refinement predicate the binder, a literal or a name a predicate `let` binds
/// (Wave-T21 Section 5.5; such names are renamed fresh before substitution)? Any other name is REJECTED:
/// substituting the subject for the binder would capture it and yield a vacuous hypothesis such as `x < x`.
[[nodiscard]] bool xal_t12_pred_closed_p(AlVal e, AlVal binder) {
  return al_truthy(xal_t21_pred_closed_p(e, binder));
}

/// Applies the closed-predicate test across an argument or predicate list.
[[nodiscard]] bool xal_t12_pred_closed_list(AlVal xs, AlVal binder) {
  if (!al_is_pair(xs)) {
    return true;
  } else if (xal_t12_pred_closed_p(al_head(xs), binder)) {
    return xal_t12_pred_closed_list(al_tail(xs), binder);
  } else {
    return false;
  }
}

/// Reports the refinement whose predicates are not closed over their own binder, naming the
/// offending type so the author can see which predicate leaks a free name.
[[nodiscard]] std::optional<std::string> xal_t12_refine_open_error(AlVal ty) {
  if (xal_t12_pred_closed_list(al_tail(al_tail(ty)), al_head(al_tail(ty)))) {
    return std::nullopt;
  } else {
    return al_cat("Type error: refinement predicate in ", al_format_sexp(ty), " mentions a name other than its ", "binder ", al_str(al_head(al_tail(ty))), "; a refinement predicate must be closed over its binder");
  }
}

/// Rewrites every occurrence of the refinement binder to the concrete subject expression.
/// Quoted data is rewritten too only when it is not a `quote` form, so `'p` keeps its meaning.
[[nodiscard]] AlVal xal_t12_subst(AlVal e, AlVal from, AlVal to) {
  if (al_eq(e, from)) {
    return to;
  } else if (xal_t12_quote_form_p(e)) {
    return e;
  } else if (al_is_pair(e)) {
    return al_cons(xal_t12_subst(al_head(e), from, to), xal_t12_subst(al_tail(e), from, to));
  } else {
    return e;
  }
}

/// Substitutes the binder across a whole predicate list.
[[nodiscard]] std::vector<AlVal> xal_t12_subst_list(AlVal xs, AlVal from, AlVal to, std::vector<AlVal> acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xal_t12_subst_list(
      al_tail(xs),
      from,
      to,
      al_cons(xal_t12_subst(al_head(xs), from, to), acc)
    );
  }
}

/// Folds a predicate list into one contract expression: a single predicate stays as written and
/// several become the implicit conjunction the grammar lock prescribes.
[[nodiscard]] AlVal xal_t12_conj(AlVal preds) {
  if (!al_is_pair(preds)) {
    return nullptr;
  } else if (al_is_null(al_tail(preds))) {
    return al_head(preds);
  } else {
    return al_cons(al_sym("and"), preds);
  }
}

/// The six Wave-T9B length-indexed families and nothing else: `(vec T N)` plus the five packed
/// lanes.  Returns the canonical family name for a type head, or nil.
[[nodiscard]] std::optional<std::string> xal_t12_vec_family(AlVal hd) {
  if (!al_is_sym(hd)) {
    return std::nullopt;
  } else {
    const auto s = xal_unbang_type_str(hd);
    if (al_equal(s, "vec") || al_equal(s, "vector")) {
      return "vec";
    } else if (al_equal(s, "i64-vec")) {
      return "i64-vec";
    } else if (al_equal(s, "i32-vec")) {
      return "i32-vec";
    } else if (al_equal(s, "u8-vec")) {
      return "u8-vec";
    } else if (al_equal(s, "f32-vec")) {
      return "f32-vec";
    } else if (al_equal(s, "f64-vec")) {
      return "f64-vec";
    } else {
      return std::nullopt;
    }
  }
}

/// Length operator the verifier MODELS for a family; nil for the two float lanes, whose length
/// is unmodelled and therefore contributes neither an assumption nor an obligation.
[[nodiscard]] std::optional<AlSym> xal_t12_family_lenop(std::string fam) {
  if (al_equal(fam, "vec")) {
    return al_sym("vec-len");
  } else if (al_equal(fam, "i64-vec")) {
    return al_sym("i64-vec-len");
  } else if (al_equal(fam, "i32-vec")) {
    return al_sym("i32-vec-len");
  } else if (al_equal(fam, "u8-vec")) {
    return al_sym("u8-vec-len");
  } else {
    return std::nullopt;
  }
}

/// Index position of the length slot for a family: `(vec T N)` carries it second, the packed
/// lanes first.  Returns -1 when the arity does not match a length-indexed spelling.
// local
[[nodiscard]] int64_t xal_t12_len_slot(std::string fam, int64_t nargs) {
  if (al_equal(fam, "vec") && (nargs == int64_t{2})) {
    return int64_t{1};
  } else if ((!(al_equal(fam, "vec"))) && (nargs == int64_t{1})) {
    return int64_t{0};
  } else {
    return int64_t{-1};
  }
}

/// Splits a top-level length-indexed vector type into `(family . length-expression)`, or nil when
/// the type is not one of the six families applied with a length slot.
[[nodiscard]] AlVal xal_t12_vec_type_parts(AlVal ty) {
  if (!(al_is_pair(ty) && al_truthy(xal_proper_list_p(ty)) && al_is_sym(al_head(ty)))) {
    return nullptr;
  } else {
    const auto fam = xal_t12_vec_family(al_head(ty));
    const auto args = al_tail(ty);
    const auto n = xal_proper_list_len(args);
    if (al_is_null(fam)) {
      return nullptr;
    } else {
      const auto slot = xal_t12_len_slot((*fam), n);
      if (slot < int64_t{0}) {
        return nullptr;
      } else {
        return al_cons(fam, al_nth(slot, args));
      }
    }
  }
}

/// Length variable carried at the top level of a type, when that symbol is bound by the enclosing
/// generic header.  A literal length, an unbound symbol and a non-vector type all yield nil.
[[nodiscard]] std::optional<AlSym> xal_t12_type_lenvar(AlVal ty, AlVal tparams) {
  const auto parts = xal_t12_vec_type_parts(ty);
  if (al_is_null(parts)) {
    return std::nullopt;
  } else {
    const auto lv = al_tail(parts);
    if (al_is_sym(lv) &&
      (!al_is_null(lv)) &&
      (!(al_eq(lv, true))) &&
      (!(al_is_null(al_member(lv, tparams))))) {
      return lv;
    } else {
      return std::nullopt;
    }
  }
}

/// A length slot holding a symbol the enclosing header does NOT bind is a free length variable and
/// must be rejected fail closed rather than read as an element type or ignored.
[[nodiscard]] std::optional<AlSym> xal_t12_free_lenvar(AlVal ty, AlVal tparams) {
  const auto parts = xal_t12_vec_type_parts(ty);
  if (al_is_null(parts)) {
    return std::nullopt;
  } else {
    const auto lv = al_tail(parts);
    if (al_is_sym(lv) &&
      (!al_is_null(lv)) &&
      (!(al_eq(lv, true))) &&
      (!(al_eq(lv, al_sym("_")))) &&
      al_is_null(al_member(lv, tparams)) &&
      al_is_null(xal_vec_len_lit_p(lv))) {
      return lv;
    } else {
      return std::nullopt;
    }
  }
}

/// Type arguments of a length-indexed type with its LENGTH slot removed, so a length variable can
/// be looked for in every other position of the same type.
// local
[[nodiscard]] std::vector<AlVal> xal_t12_vec_nonlen_args(AlVal ty, int64_t idx, int64_t slot, std::vector<AlVal> acc) {
  if (!al_is_pair(ty)) {
    return al_reverse(acc);
  } else {
    return xal_t12_vec_nonlen_args(
      al_tail(ty),
      al_fx_add(idx, int64_t{1}),
      slot,
      al_if((idx == slot), [&]() { return acc; }, [&]() { return al_cons(al_head(ty), acc); })
    );
  }
}

/// Does a type mention `lv` anywhere OTHER than in its own top-level length slot?  A header
/// parameter is either a length variable or an element type variable, never both, so any such
/// mention is a clash and is rejected fail closed.
[[nodiscard]] bool xal_t12_ty_nonlen_mentions_p(AlVal ty, AlVal lv) {
  if (al_eq(ty, lv)) {
    return true;
  } else if (!al_is_pair(ty)) {
    return false;
  } else if (!al_truthy(xal_proper_list_p(ty))) {
    return false;
  } else {
    const auto parts = xal_t12_vec_type_parts(ty);
    if (al_is_null(parts)) {
      return xal_t12_ty_nonlen_list(al_tail(ty), lv);
    } else {
      return xal_t12_ty_nonlen_list(
        xal_t12_vec_nonlen_args(al_tail(ty), int64_t{0}, xal_t12_len_slot_of(ty), {}),
        lv
      );
    }
  }
}

/// Scans a type-argument list for a non-length mention of a length variable.
[[nodiscard]] bool xal_t12_ty_nonlen_list(AlVal xs, AlVal lv) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xal_t12_ty_nonlen_mentions_p(al_head(xs), lv)) {
    return true;
  } else {
    return xal_t12_ty_nonlen_list(al_tail(xs), lv);
  }
}

/// Argument index of the length slot of a length-indexed type (`-1` when it has none).
[[nodiscard]] int64_t xal_t12_len_slot_of(AlVal ty) {
  if (!(al_is_pair(ty) && al_truthy(xal_proper_list_p(ty)) && al_is_sym(al_head(ty)))) {
    return int64_t{-1};
  } else {
    const auto fam = xal_t12_vec_family(al_head(ty));
    if (al_is_null(fam)) {
      return int64_t{-1};
    } else {
      return xal_t12_len_slot((*fam), xal_proper_list_len(al_tail(ty)));
    }
  }
}

/// Builds the modelled length term `(<lenop> subject)` for a length-indexed type, or nil on an
/// unmodelled float lane.
[[nodiscard]] AlVal xal_t12_len_term(AlVal ty, AlVal subject) {
  const auto parts = xal_t12_vec_type_parts(ty);
  if (al_is_null(parts)) {
    return nullptr;
  } else {
    const auto op = xal_t12_family_lenop(al_head(parts));
    if (al_is_null(op)) {
      return nullptr;
    } else {
      return al_list(op, subject);
    }
  }
}

/// Could this length slot hold a symbolic length variable? Used where the enclosing header is not
/// available; the signature audit still rejects a symbol the header does not bind.
[[nodiscard]] bool xal_t12_len_sym_p(AlVal n) {
  return (al_is_sym(n) &&
    (!al_is_null(n)) &&
    (!(al_eq(n, true))) &&
    (!(al_eq(n, al_sym("_")))) &&
    (!al_truthy(xal_known_type_sym_p(n))));
}

/// Accepts a length slot that is either a literal within the existing cap or a symbol the type
/// environment binds as a 0-arity parameter, so a genuinely free symbol stays rejected.
[[nodiscard]] bool xal_t12_vlen_slot_ok_p(AlVal n, AlVal tmap) {
  return ((!al_is_null(xal_vec_len_lit_p(n))) ||
    (xal_t12_len_sym_p(n) &&
      (!al_is_null(tmap)) &&
      al_has(tmap, n) &&
      al_truthy(xal_tmap_entry_is_zero_p(al_get(tmap, n)))) ||
    al_truthy(xal_t21c_lin_slot_ok_p(n, tmap)));
}

/// Is this internal kind a symbol-valued one? Both plain `sym` and a closed `(symset ...)` are
/// `AVal` in Lean, so equality between them is ordinary AVal equality.
[[nodiscard]] bool xal_t12_symish_p(AlVal k) {
  return (al_eq(k, al_sym("sym")) || xal_t12_symset_kind_p(k));
}

/// Are two operand kinds admissible for `eq` / `equal` as symbol values? `AVal` has decidable
/// equality in the prelude and the runtime compares interned symbols by value, so the model agrees.
[[nodiscard]] bool xal_t12_sym_cmp_ok_p(AlVal a, AlVal b) {
  return (xal_t12_symish_p(a) && xal_t12_symish_p(b));
}

/// Every bare-symbol key of one `case` arm, or nil when the arm carries a key the closed-union
/// translation cannot turn into an `AVal.sym` test.
// local
[[nodiscard]] std::optional<std::vector<std::string>> xal_t12_arm_key_names(AlVal ks, std::vector<std::string> acc) {
  if (!al_is_pair(ks)) {
    return al_reverse(acc);
  } else if (xal_t12_sym_ok_p(al_head(ks))) {
    return xal_t12_arm_key_names(al_tail(ks), al_cons(al_str(al_head(ks)), acc));
  } else {
    return std::nullopt;
  }
}

/// Accumulates the member names an arm list covers; nil as soon as an arm is a catch-all or carries
/// a key that is not a bare symbol, since neither case needs the last-arm rewrite.
// local
[[nodiscard]] std::optional<std::unordered_map<std::string, bool>> xal_t12_cover_loop(AlVal cls, std::unordered_map<std::string, bool> acc) {
  if (!al_is_pair(cls)) {
    return acc;
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_is_pair(al_tail(cl)))) {
      return std::nullopt;
    } else if (al_eq(al_head(cl), true) || al_eq(al_head(cl), al_sym("else"))) {
      return std::nullopt;
    } else {
      const auto keys = al_head(cl);
      const auto nms = xal_t12_arm_key_names(
        al_if((al_is_pair(keys) && al_truthy(xal_proper_list_p(keys))), [&]() { return keys; }, [&]() { return al_list(keys); }),
        {}
      );
      if (al_list_empty(nms)) {
        return std::nullopt;
      } else {
        return xal_t12_cover_loop(al_tail(cls), xal_t12_put_names((*nms), acc));
      }
    }
  }
}

/// Adds a list of covered member names to the coverage set.
// local
[[nodiscard]] std::unordered_map<std::string, bool> xal_t12_put_names(std::vector<std::string> nms, std::unordered_map<std::string, bool> acc) {
  if (al_list_empty(nms)) {
    return acc;
  } else {
    return xal_t12_put_names(al_tail(nms), al_put(acc, al_head(nms), true));
  }
}

/// Is every member of the closed union covered by the accumulated arm keys?
// local
[[nodiscard]] bool xal_t12_covers_all_p(std::vector<std::string> members, std::unordered_map<std::string, bool> seen) {
  if (al_list_empty(members)) {
    return true;
  } else if (al_has(seen, al_head(members))) {
    return xal_t12_covers_all_p(al_tail(members), seen);
  } else {
    return false;
  }
}

/// Replaces the key list of the final clause with `else`.
// local
[[nodiscard]] AlVal xal_t12_last_as_else(AlVal cls, std::vector<AlVal> acc) {
  if (!al_is_pair(cls)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(cls))) {
    return xal_rev_append(acc, al_list(al_cons(al_sym("else"), al_tail(al_head(cls)))));
  } else {
    return xal_t12_last_as_else(al_tail(cls), al_cons(al_head(cls), acc));
  }
}

/// Drops one member name from a sorted singleton-symbol member list, used by false-branch `(eq x 's)` narrowing.
[[nodiscard]] std::vector<std::string> xal_t12_drop_member(std::string nm, std::vector<std::string> xs, std::vector<std::string> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(xs), nm)) {
    return xal_t12_drop_member(nm, al_tail(xs), acc);
  } else {
    return xal_t12_drop_member(nm, al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Narrows a `(symset ...)` or `sym` variable in `vt` under an `(eq x 's)` / `(equal 's x)` test and polarity.
[[nodiscard]] std::unordered_map<AlVal, AlVal> xal_t12_vt_narrow_sym_eq(AlVal a, AlVal b, bool truth, std::unordered_map<AlVal, AlVal> vt) {
  const auto an = xal_t12_symlit_name(a);
  const auto bn = xal_t12_symlit_name(b);
  const auto v = [&]() -> AlVal {
    if (al_is_sym(a) && (!al_is_null(bn))) {
      return a;
    } else if (al_is_sym(b) && (!al_is_null(an))) {
      return b;
    } else {
      return nullptr;
    }
  }();
  const auto nm = (al_is_null(an) ? bn : an);
  if (al_is_null(v) || al_is_null(nm) || (!(al_has(vt, v)))) {
    return vt;
  } else {
    const auto k = al_get(vt, v);
    if (xal_t12_symset_kind_p(k)) {
      const auto ms = xal_t12_symset_members(k);
      if (truth) {
        if (xal_t12_member_p(nm, ms)) {
          return al_put(vt, v, al_list(al_sym("symset"), nm));
        } else {
          return vt;
        }
      } else {
        const auto rest = xal_t12_drop_member(nm, ms, {});
        if (al_list_empty(rest)) {
          return vt;
        } else {
          return al_put(vt, v, al_cons(al_sym("symset"), rest));
        }
      }
    } else if (truth && al_eq(k, al_sym("sym"))) {
      return al_put(vt, v, al_list(al_sym("symset"), nm));
    } else {
      return vt;
    }
  }
}

/// Turns the LAST arm of a `case` that is exhaustive over a closed singleton symbol union into the
/// final `else` branch.  Sound only because the audit pass statically enforces exhaustiveness and
/// the entry membership disjunction is a hypothesis on every theorem about the definition; the
/// clause list is returned unchanged whenever either condition is not met, which fails closed.
[[nodiscard]] AlVal xal_t12_case_exhaustive_else(AlVal clauses, AlVal sk) {
  if (!xal_t12_symset_kind_p(sk)) {
    return clauses;
  } else {
    const auto seen = xal_t12_cover_loop(clauses, {});
    if ((!al_is_null(seen)) && xal_t12_covers_all_p(xal_t12_symset_members(sk), (*seen))) {
      return xal_t12_last_as_else(clauses, {});
    } else {
      return clauses;
    }
  }
}

/// Private type node; the raw-source reserved-name check excludes it before desugaring.
[[nodiscard]] AlVal xal_t14_ref_type(AlVal base, AlSym binder, std::vector<AlVal> preds) {
  return al_cons(al_sym("__xat_match_field"), al_cons(base, al_cons(binder, preds)));
}

/// Recognizes proof-carrying type nodes produced by field and ADT argument lowering.
[[nodiscard]] bool xal_t14_ref_type_p(AlVal ty) {
  return (al_is_pair(ty) && al_eq(al_head(ty), al_sym("__xat_match_field")));
}

/// Turns a closed union in a stored ADT position into a representation with a membership proof.
[[nodiscard]] AlVal xal_t14_store_symset(AlVal ty) {
  const auto k = xal_t12_symset_kind(ty);
  const auto b = al_sym("__xal_t12_fv");
  if (al_is_null(k)) {
    return ty;
  } else {
    return xal_t14_ref_type(
      ty,
      b,
      std::vector<AlVal>{xal_t14_member_prop(xal_t12_symset_members(k), b, {})}
    );
  }
}

/// Builds the membership predicate in the existing contract expression language.
// local
[[nodiscard]] AlVal xal_t14_member_prop(std::vector<std::string> members, AlSym binder, std::vector<AlVal> acc) {
  if (al_list_empty(members)) {
    if (al_list_empty(al_tail(acc))) {
      return al_head(acc);
    } else {
      return al_cons(al_sym("or"), al_reverse(acc));
    }
  } else {
    return xal_t14_member_prop(
      al_tail(members),
      binder,
      al_cons(al_list(al_sym("eq"), binder, al_list(al_sym("quote"), xal_sym_perm(al_head(members)))), acc)
    );
  }
}

/// Identifies a Lean subtype kind, distinct from the kind of its underlying Alien value.
[[nodiscard]] bool xal_t14_ref_kind_p(AlVal k) {
  return (al_is_pair(k) && al_eq(al_head(k), al_sym("t14-ref")));
}

/// Builds a subtype using the same kernel-level predicate as the ordinary requires emitter.
[[nodiscard]] AlVal xal_t14_ref_kind(AlVal ty, AlVal tp_env, AlVal smap, AlVal dmap) {
  const auto base = xal_type_kind_in(al_head(al_tail(ty)), tp_env, smap, dmap, nullptr);
  const auto binder = al_head(al_tail(al_tail(ty)));
  const auto vt = [&]() -> AlVal {
    if (al_eq(base, al_sym("int")) ||
      al_eq(base, al_sym("str")) ||
      xal_t12_symish_p(base) ||
      al_truthy(xal_t21a_nt_kind_p(base, smap))) {
      return al_put(AlMap{}, binder, base);
    } else {
      return nullptr;
    }
  }();
  const auto pred = [&]() -> AlVal {
    if (al_is_null(vt)) {
      return nullptr;
    } else {
      return xal_contract_prop(
        xal_t12_conj(al_tail(al_tail(al_tail(ty)))),
        vt,
        AlMap{},
        xal_t21a_ref_tenv(base, smap, dmap)
      );
    }
  }();
  if (al_is_null(pred)) {
    return nullptr;
  } else {
    return al_list(
      al_sym("t14-ref"),
      base,
      al_cat("(fun ", xal_lean_var(binder), " => ", pred, ")")
    );
  }
}

/// Packages a constructor argument only after Lean proves the stored predicate at that value.
[[nodiscard]] std::string xal_t14_pack(AlVal rk, std::string term) {
  if (xal_t14_ref_kind_p(rk)) {
    return al_cat("(⟨", term, ", by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega)⟩ : ", xal_kind_lean_type(rk), ")");
  } else {
    return term;
  }
}

/// Unwraps stored values at source value positions, leaving compound type arguments intact.
[[nodiscard]] AlVal xal_t14_value_kind(AlVal k) {
  if (xal_t14_ref_kind_p(k)) {
    return al_head(al_tail(k));
  } else {
    return k;
  }
}

/// Resolves a refined pattern into its value and an actual proof bound by the Lean subtype constructor.
[[nodiscard]] std::pair<bool, AlVal> xal_t14_subpat(AlVal p, AlVal fk, AlVal vt, AlVal tenv) {
  if (!xal_t14_ref_kind_p(fk)) {
    return xal_typed_match_pat(p, xal_utd_kind(fk), vt, tenv, nullptr, nullptr);
  } else if (al_eq(p, al_sym("_"))) {
    return std::pair<bool, AlVal>{true, std::vector<AlVal>{"_", vt}};
  } else if (al_is_sym(p) &&
    (!al_is_null(p)) &&
    (!(al_eq(p, true))) &&
    (!(xal_t14_nullary_ctor_p(p, tenv)))) {
    const auto pstr = xal_lean_var(p);
    return std::pair<bool, AlVal>{true, std::vector<AlVal>{
      al_cat("⟨", pstr, ", _h_t14", pstr, "⟩"),
      xal_vt_put_var(vt, p, xal_t14_value_kind(fk)),
    }};
  } else {
    return std::pair<bool, AlVal>{nullptr, nullptr};
  }
}

/// A nullary constructor name is a literal pattern, not a refined scalar binder.
// local
[[nodiscard]] bool xal_t14_nullary_ctor_p(AlSym p, AlVal tenv) {
  const auto vmap = xal_tenv_vmap(tenv);
  const auto v = al_if(al_is_null(vmap), [&]() { return nullptr; }, [&]() { return al_get(vmap, p); });
  return ((!al_is_null(v)) && al_is_null(al_at_c<2>(v)));
}

/// Indexes already flattened ADT names to distinguish stored type args from ordinary containers.
[[nodiscard]] std::unordered_map<AlVal, bool> xal_t14_data_names(AlVal forms, std::unordered_map<AlVal, bool> acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto h = al_if((al_is_pair(f) && al_eq(al_head(f), al_sym("data")) && al_is_pair(al_tail(f))), [&]() { return xal_parse_type_header(al_head(al_tail(f))); }, [&]() { return nullptr; });
    return xal_t14_data_names(
      al_tail(forms),
      al_if(al_is_null(h), [&]() { return acc; }, [&]() { return al_put(acc, al_at_c<0>(h), true); })
    );
  }
}

/// Only a resolved application of a declared ADT may turn a union type argument into stored evidence.
[[nodiscard]] std::vector<AlVal> xal_t14_store_adt_args(AlSym head, std::vector<AlVal> args, AlVal amap) {
  const auto names = al_if(al_is_null(amap), [&]() { return nullptr; }, [&]() { return al_get(amap, int64_t{0}); });
  if ((!al_is_null(names)) && al_has(names, head)) {
    return xal_list_map(
      [=](auto ty) -> AlVal {
        return xal_t14_store_symset(ty);
      },
      args
    );
  } else {
    return args;
  }
}

/// Collects variant field types for the typed-only signature check.
// local
[[nodiscard]] std::vector<AlVal> xal_t14_field_types(std::vector<AlVal> vs, std::vector<AlVal> work) {
  if (al_list_empty(vs)) {
    return work;
  } else {
    return xal_t14_field_types(al_tail(vs), xal_rev_append(al_at_c<2>(al_head(vs)), work));
  }
}

/// Finds a stored proof in a type or any of its declared fields, following recursive types once.
// local
[[nodiscard]] bool xal_t14_type_proof_p(std::vector<AlVal> work, std::unordered_map<AlVal, bool> seen, AlVal tenv) {
  if (al_list_empty(work)) {
    return false;
  } else {
    const auto ty = al_head(work);
    const auto rem = al_tail(work);
    const auto name = al_if(al_is_pair(ty), [&]() { return al_head(ty); }, [&]() { return ty; });
    const auto args = al_if((al_is_pair(ty) && al_truthy(xal_proper_list_p(ty))), [&]() { return al_tail(ty); }, [&]() { return nullptr; });
    if (xal_t14_ref_type_p(ty)) {
      return true;
    } else if ((!al_is_sym(name)) || al_is_null(name) || al_eq(name, true) || al_has(seen, name)) {
      return xal_t14_type_proof_p(xal_rev_append(args, rem), seen, tenv);
    } else {
      const auto s = al_get(xal_tenv_smap(tenv), name);
      const auto d = al_get(xal_tenv_dmap(tenv), name);
      const auto fs = [&]() -> AlVal {
        if (!al_is_null(d)) {
          return xal_t14_field_types(al_at_c<1>(d), rem);
        } else if (!al_is_null(s)) {
          return xal_rev_append(al_at_c<2>(s), rem);
        } else {
          return rem;
        }
      }();
      const auto visited = al_if(((!al_is_null(d)) || (!al_is_null(s))), [&]() { return al_put(seen, name, true); }, [&]() { return seen; });
      return xal_t14_type_proof_p(xal_rev_append(args, fs), visited, tenv);
    }
  }
}

/// Proof-backed types cannot be consumed or produced through the untyped AVal companion.
[[nodiscard]] bool xal_t14_signature_proof_p(AlVal d, AlVal tenv) {
  return xal_t14_type_proof_p(al_cons(al_at_c<4>(d), al_at_c<3>(d)), {}, tenv);
}

/// True when a declared field type stores a proof anywhere, including inside generic type arguments.
// local
[[nodiscard]] bool xal_t14_ftypes_proof_p(AlVal ftypes) {
  return al_truthy(xal_has_sym_loop(al_list(ftypes), al_sym("__xat_match_field")));
}

/// Adds each constructor, struct maker or struct updater whose stored fields carry a proof.
// local
[[nodiscard]] std::unordered_map<AlVal, bool> xal_t14_ctor_loop(std::vector<AlVal> ks, AlVal m, std::unordered_map<AlVal, bool> acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto e = al_get(m, al_head(ks));
    const auto hit = [&]() -> AlVal {
      if (!al_is_vec(e)) {
        return nullptr;
      } else if ((al_len(e) >= int64_t{4}) && al_is_sym(al_at_c<0>(e)) && (!al_is_null(al_at_c<0>(e)))) {
        if (al_eq(al_at_c<0>(e), al_sym("make"))) {
          return xal_t14_ftypes_proof_p(al_at_c<3>(e));
        } else if (al_eq(al_at_c<0>(e), al_sym("set"))) {
          return xal_t14_ftypes_proof_p(al_at_c<3>(e));
        } else if (al_eq(al_at_c<0>(e), al_sym("get"))) {
          return nullptr;
        } else {
          return xal_t14_ftypes_proof_p(al_at_c<3>(e));
        }
      } else {
        return nullptr;
      }
    }();
    return xal_t14_ctor_loop(
      al_tail(ks),
      m,
      al_if(al_truthy(hit), [&]() { return al_put(acc, al_head(ks), true); }, [&]() { return acc; })
    );
  }
}

/// Names whose untyped use could build a value with a stored field invariant that no proof checked: constructors,
/// makers and updaters with proof-carrying fields, and every constructor of a generic ADT that some signature or
/// field instantiates with a proof-carrying type argument (`(Good (- 0 5))` for a `(Result Port str)` consumer).
[[nodiscard]] std::unordered_map<AlVal, bool> xal_t14_proof_ctor_names(AlVal tenv, std::vector<AlVal> defuns) {
  const auto vmap = xal_tenv_vmap(tenv);
  const auto sop = xal_tenv_sop(tenv);
  const auto a1 = al_if(al_is_null(vmap), [&]() { return AlMap{}; }, [&]() { return xal_t14_ctor_loop(al_map_keys(vmap), vmap, {}); });
  const auto a2 = al_if(al_is_null(sop), [&]() { return a1; }, [&]() { return xal_t14_ctor_loop(al_map_keys(sop), sop, a1); });
  const auto gen = xal_t14_proof_generic_adts(xal_t14_sig_and_field_types(defuns, vmap, sop), tenv, {});
  if (al_is_null(vmap) || (al_len(gen) == int64_t{0})) {
    return a2;
  } else {
    return xal_t14_generic_ctors(al_map_keys(vmap), vmap, gen, a2);
  }
}

/// Every declared parameter and return type, constructor field type and struct-op field type of the program.
// local
[[nodiscard]] std::vector<AlVal> xal_t14_sig_and_field_types(std::vector<AlVal> defuns, AlVal vmap, AlVal sop) {
  const auto a0 = xal_t14_defun_types(defuns, {});
  return xal_t14_entry_types(
    al_if(al_is_null(sop), [&]() { return nullptr; }, [&]() { return al_map_keys(sop); }),
    sop,
    xal_t14_entry_types(
      al_if(al_is_null(vmap), [&]() { return nullptr; }, [&]() { return al_map_keys(vmap); }),
      vmap,
      a0
    )
  );
}

/// Signature types of each function record.
// local
[[nodiscard]] std::vector<AlVal> xal_t14_defun_types(std::vector<AlVal> defuns, std::vector<AlVal> acc) {
  if (al_list_empty(defuns)) {
    return acc;
  } else {
    return xal_t14_defun_types(
      al_tail(defuns),
      al_cons(al_at_c<4>(al_head(defuns)), al_cons(al_at_c<3>(al_head(defuns)), acc))
    );
  }
}

/// Field types of each constructor or struct-op table entry.
// local
[[nodiscard]] std::vector<AlVal> xal_t14_entry_types(std::vector<AlVal> ks, AlVal m, std::vector<AlVal> acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto e = al_get(m, al_head(ks));
    return xal_t14_entry_types(
      al_tail(ks),
      m,
      al_if((al_is_vec(e) && (al_len(e) >= int64_t{4})), [&]() { return al_cons(al_at_c<3>(e), acc); }, [&]() { return acc; })
    );
  }
}

/// Generic ADT names applied anywhere in the type worklist to an argument that stores a proof.
// local
[[nodiscard]] std::unordered_map<AlVal, bool> xal_t14_proof_generic_adts(std::vector<AlVal> stk, AlVal tenv, std::unordered_map<AlVal, bool> acc) {
  if (al_list_empty(stk)) {
    return acc;
  } else {
    const auto ty = al_head(stk);
    if (!al_is_pair(ty)) {
      return xal_t14_proof_generic_adts(al_tail(stk), tenv, acc);
    } else if (al_is_sym(al_head(ty)) &&
      (!al_is_null(al_head(ty))) &&
      (!(al_is_null(al_get(xal_tenv_dmap(tenv), al_head(ty))))) &&
      al_truthy(xal_proper_list_p(ty)) &&
      al_truthy(xal_has_sym_loop(al_list(al_tail(ty)), al_sym("__xat_match_field")))) {
      return xal_t14_proof_generic_adts(
        xal_rev_append(ty, al_tail(stk)),
        tenv,
        al_put(acc, al_head(ty), true)
      );
    } else {
      return xal_t14_proof_generic_adts(
        al_cons(al_head(ty), al_cons(al_tail(ty), al_tail(stk))),
        tenv,
        acc
      );
    }
  }
}

/// Adds every constructor of a flagged generic ADT.
// local
[[nodiscard]] std::unordered_map<AlVal, bool> xal_t14_generic_ctors(std::vector<AlVal> ks, AlVal vmap, std::unordered_map<AlVal, bool> gen, std::unordered_map<AlVal, bool> acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto e = al_get(vmap, al_head(ks));
    return xal_t14_generic_ctors(
      al_tail(ks),
      vmap,
      gen,
      al_if((al_is_vec(e) && al_has(gen, al_at_c<0>(e))), [&]() { return al_put(acc, al_head(ks), true); }, [&]() { return acc; })
    );
  }
}

/// Functions whose signature carries a stored proof, so every caller must supply checked values.
// local
[[nodiscard]] std::unordered_map<AlVal, bool> xal_t14_proof_fn_names(std::vector<AlVal> defuns, AlVal tenv, std::unordered_map<AlVal, bool> acc) {
  if (al_list_empty(defuns)) {
    return acc;
  } else {
    return xal_t14_proof_fn_names(
      al_tail(defuns),
      tenv,
      al_if(xal_t14_signature_proof_p(al_head(defuns), tenv), [&]() { return al_put(acc, al_at_c<0>(al_head(defuns)), true); }, [&]() { return acc; })
    );
  }
}

/// Merges the second name set into the first.
[[nodiscard]] std::unordered_map<AlVal, bool> xal_t14_union_names(std::unordered_map<AlVal, bool> a, std::unordered_map<AlVal, bool> b) {
  return xal_t14_union_loop(al_map_keys(b), a);
}

/// Folds a key list into a name set.
// local
[[nodiscard]] std::unordered_map<AlVal, bool> xal_t14_union_loop(std::vector<AlVal> ks, std::unordered_map<AlVal, bool> acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    return xal_t14_union_loop(al_tail(ks), al_put(acc, al_head(ks), true));
  }
}

/// Bodies the Lean model never extracts: top-level expressions and effectful functions.
// local
[[nodiscard]] std::vector<AlVal> xal_t14_unextracted(std::vector<AlVal> parsed, std::vector<AlVal> top_other, std::vector<AlVal> acc) {
  if (al_list_empty(parsed)) {
    return xal_t14_drop_types(top_other, acc);
  } else {
    const auto it = al_head(parsed);
    return xal_t14_unextracted(
      al_tail(parsed),
      top_other,
      [&]() -> AlVal {
        if (al_eq(al_at_c<0>(it), al_sym("defun")) &&
          al_eq(al_at_c<9>(al_at_c<2>(it)), al_sym("effect"))) {
          return al_cons(al_at_c<2>(al_at_c<2>(it)), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Appends the top-level expressions to the worklist, skipping alias declarations, which name no values.
// local
[[nodiscard]] std::vector<AlVal> xal_t14_drop_types(std::vector<AlVal> fs, std::vector<AlVal> acc) {
  if (al_list_empty(fs)) {
    return acc;
  } else if (al_is_pair(al_head(fs)) && al_truthy(xaln_tag_p(al_head(fs), al_sym("type")))) {
    return xal_t14_drop_types(al_tail(fs), acc);
  } else {
    return xal_t14_drop_types(al_tail(fs), al_cons(al_head(fs), acc));
  }
}

/// First name from the set used as a value or call, skipping `match` patterns, which only inspect values.
[[nodiscard]] AlVal xal_t14_find_mention(std::vector<AlVal> stk, std::unordered_map<AlVal, bool> names) {
  if (al_list_empty(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    if (al_is_sym(e)) {
      if ((!al_is_null(e)) && al_has(names, e)) {
        return e;
      } else {
        return xal_t14_find_mention(al_tail(stk), names);
      }
    } else if (al_is_pair(e) &&
      (al_eq(al_head(e), al_sym("match")) || al_eq(al_head(e), al_sym("recv-match"))) &&
      al_is_pair(al_tail(e))) {
      return xal_t14_find_mention(
        al_cons(al_head(al_tail(e)), xal_t14_clause_bodies(al_tail(al_tail(e)), al_tail(stk))),
        names
      );
    } else if (al_is_pair(e)) {
      return xal_t14_find_mention(al_cons(al_head(e), al_cons(al_tail(e), al_tail(stk))), names);
    } else {
      return xal_t14_find_mention(al_tail(stk), names);
    }
  }
}

/// Pushes each match clause's guard and body, dropping its pattern; a malformed clause is scanned whole.
// local
[[nodiscard]] std::vector<AlVal> xal_t14_clause_bodies(AlVal cls, std::vector<AlVal> stk) {
  if (!al_is_pair(cls)) {
    return al_cons(cls, stk);
  } else if (al_is_pair(al_head(cls)) && xal_t14_after_pat_p(al_head(al_head(cls)))) {
    return xal_t14_clause_bodies(
      al_tail(cls),
      al_cons(al_head(al_head(cls)), al_cons(al_tail(al_head(cls)), stk))
    );
  } else if (al_is_pair(al_head(cls))) {
    return xal_t14_clause_bodies(al_tail(cls), al_cons(al_tail(al_head(cls)), stk));
  } else {
    return xal_t14_clause_bodies(al_tail(cls), al_cons(al_head(cls), stk));
  }
}

/// A `recv-match` timeout head `(:after expr)` is code, not a pattern: its expression runs when the clause fires.
// local
[[nodiscard]] bool xal_t14_after_pat_p(AlVal p) {
  return (al_is_pair(p) &&
    al_is_sym(al_head(p)) &&
    (!al_is_null(al_head(p))) &&
    al_equal(al_string_downcase(al_str(al_head(p))), ":after"));
}

/// Rejects a top-level expression or an effectful function that names a proof-carrying constructor or
/// function: the Lean model never sees that code, so a value it builds could break a stored invariant.
[[nodiscard]] std::pair<bool, AlVal> xal_t14_check_unextracted(std::vector<AlVal> parsed, std::vector<AlVal> top_other, std::vector<AlVal> defuns, AlVal tenv, std::unordered_map<AlVal, bool> crefs) {
  const auto ctors = xal_t14_union_names(xal_t14_proof_ctor_names(tenv, defuns), crefs);
  const auto fns = xal_collect_req_names(defuns, tenv, xal_t14_proof_fn_names(defuns, tenv, {}));
  const auto u0 = xal_t14_union_names(ctors, fns);
  const auto names0 = xal_t14_with_writes(u0, ctors);
  const auto names = al_if(al_truthy(xal_t18_has_refined_types_p(defuns, xal_tenv_rmap(tenv))), [&]() { return al_put(al_put(al_put(names0, al_sym("vec-set"), true), al_sym("put"), true), al_sym("map-put"), true); }, [&]() { return names0; });
  if (al_len(names) == int64_t{0}) {
    return std::pair<bool, AlVal>{true, nullptr};
  } else {
    const auto hit = xal_t14_find_mention(xal_t14_unextracted(parsed, top_other, {}), names);
    if (al_is_null(hit)) {
      return std::pair<bool, AlVal>{true, nullptr};
    } else {
      return std::pair<bool, AlVal>{nullptr, al_cat("Lean verify error: a top-level expression or effectful function uses '", al_str(hit), "', which builds, rewrites or assumes a refined ADT, record, container or struct field, or has a precondition", " the Lean model assumes; move the code into a typed pure function so it is proved")};
    }
  }
}

/// Adds the raw positional writes `vec-set` and `put` once any constructor stores a proof: applied to such a value
/// outside the typed model, either would forge a payload no constructor proof checked.
[[nodiscard]] std::unordered_map<AlVal, bool> xal_t14_with_writes(std::unordered_map<AlVal, bool> names, std::unordered_map<AlVal, bool> ctors) {
  if (al_len(ctors) == int64_t{0}) {
    return names;
  } else {
    return al_put(al_put(names, al_sym("vec-set"), true), al_sym("put"), true);
  }
}

/// Rejects an untyped function that builds a value with proof-carrying fields: its AVal model checks no
/// constructor argument, so the value could break the invariant that typed `match` binders assume.
[[nodiscard]] std::pair<bool, AlVal> xal_t14_check_untyped_ctors(std::vector<AlVal> defuns, AlVal tsigs, AlVal tenv) {
  const auto ctors = xal_t14_proof_ctor_names(tenv, defuns);
  const auto names0 = xal_t14_with_writes(ctors, ctors);
  const auto names = al_if(al_truthy(xal_t18_has_refined_types_p(defuns, xal_tenv_rmap(tenv))), [&]() { return al_put(al_put(al_put(names0, al_sym("vec-set"), true), al_sym("put"), true), al_sym("map-put"), true); }, [&]() { return names0; });
  if (al_len(names) == int64_t{0}) {
    return xal_t14_check_typed_proof_sigs(defuns, tsigs, tenv);
  } else {
    return xal_let_ok(
      (_u(xal_t14_untyped_ctor_loop(defuns, tsigs, names)))(),
      xal_t14_check_typed_proof_sigs(defuns, tsigs, tenv)
    );
  }
}

/// Rejects a function whose return type carries a stored proof but whose typed model could not be extracted: its AVal
/// companion would build such a value unchecked while callers' theorems still assume the proof.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t14_check_typed_proof_sigs(std::vector<AlVal> defuns, AlVal tsigs, AlVal tenv) {
  if (al_list_empty(defuns)) {
    return std::pair<bool, AlVal>{true, nullptr};
  } else if (al_has(tsigs, al_at_c<0>(al_head(defuns))) ||
    (!(xal_t14_type_proof_p(std::vector<AlVal>{al_at_c<4>(al_head(defuns))}, {}, tenv)))) {
    return xal_t14_check_typed_proof_sigs(al_tail(defuns), tsigs, tenv);
  } else {
    return std::pair<bool, AlVal>{nullptr, al_cat("Lean verify error: function '", al_str(al_at_c<0>(al_head(defuns))), "' returns a type carrying a refined", " ADT payload but no typed Lean model could be extracted for its body; it fails closed", " instead of building that payload unchecked")};
  }
}

/// Scans each untyped function body for a proof-carrying constructor used as a value.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t14_untyped_ctor_loop(std::vector<AlVal> defuns, AlVal tsigs, std::unordered_map<AlVal, bool> names) {
  if (al_list_empty(defuns)) {
    return std::pair<bool, AlVal>{true, nullptr};
  } else if (al_has(tsigs, al_at_c<0>(al_head(defuns)))) {
    return xal_t14_untyped_ctor_loop(al_tail(defuns), tsigs, names);
  } else {
    const auto hit = xal_t14_find_mention(al_at_c<2>(al_head(defuns)), names);
    if (al_is_null(hit)) {
      return xal_t14_untyped_ctor_loop(al_tail(defuns), tsigs, names);
    } else {
      return std::pair<bool, AlVal>{nullptr, al_cat("Lean verify error: untyped function '", al_str(al_at_c<0>(al_head(defuns))), "' uses '", al_str(hit), "', which builds or rewrites a value whose fields carry a refinement the Lean model", " assumes; add type annotations so its constructor arguments are proved")};
    }
  }
}

