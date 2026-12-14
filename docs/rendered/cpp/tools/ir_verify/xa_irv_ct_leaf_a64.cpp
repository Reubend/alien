// [Alien pure view (cpp) | 21 fns, 0 structs | 0 effectful]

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
template <typename C, typename I, typename V> inline C al_vec_set(C c, const I& idx, const V& v) {
  if constexpr (requires { c.size(); c[std::size_t{0}]; typename C::value_type; }) {
    using E = typename C::value_type;
    const int64_t k = al_int(idx);
    if (k >= 0 && k < static_cast<int64_t>(c.size())) {
      if constexpr (std::is_integral_v<E> && !std::is_same_v<E, bool>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_int(v));
      else if constexpr (std::is_floating_point_v<E>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_f64(v));
      else c[static_cast<std::size_t>(k)] = static_cast<E>(v);
    }
  } else { (void)idx; (void)v; }
  return c;
}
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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline int64_t al_bytes_u32_at(const std::string& s, int64_t i) {
  if (i < 0 || static_cast<std::size_t>(i) + 4 > s.size()) return 0;
  const auto k = static_cast<std::size_t>(i);
  return static_cast<int64_t>(static_cast<uint32_t>(static_cast<unsigned char>(s[k])) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 1])) << 8) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 2])) << 16) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 3])) << 24));
}

[[nodiscard]] AlVal xcl_a64_br(int64_t w, int64_t addr);
[[nodiscard]] AlVal xcl_a64_dpi(int64_t w);
[[nodiscard]] AlVal xcl_a64_dpr(int64_t w);
[[nodiscard]] AlVal xcl_a64_dpr2(int64_t w, int64_t rd, int64_t rn, int64_t rm);
[[nodiscard]] AlVal xcl_a64_ls(int64_t w);
[[nodiscard]] AlVal xcl_a64_simd(int64_t w);
[[nodiscard]] AlVal xcl_a64_3same(int64_t w, int64_t rd, int64_t rn, int64_t rm);
[[nodiscard]] AlVal xcl_a64_copy(int64_t w, int64_t rd, int64_t rn);
[[nodiscard]] AlVal xcl_a64_modimm(int64_t w, int64_t rd);

/// Unsigned bit field w[lo, lo + n).
[[nodiscard]] int64_t xcl_ab(int64_t w, int64_t lo, int64_t n) {
  return (al_shr(w, lo) & al_fx_sub(al_shl(int64_t{1}, n), int64_t{1}));
}

/// Sign extension of the n-bit value v.
[[nodiscard]] int64_t xcl_asx(int64_t v, int64_t n) {
  if (v >= al_shl(int64_t{1}, al_fx_sub(n, int64_t{1}))) {
    return al_fx_sub(v, al_shl(int64_t{1}, n));
  } else {
    return v;
  }
}

/// Source key list of a zero-register-capable GPR field.
[[nodiscard]] AlVal xcl_az(int64_t r) {
  if (r == int64_t{31}) {
    return nullptr;
  } else {
    return al_list(r);
  }
}

/// Key of vector register n.
[[nodiscard]] int64_t xcl_avk(int64_t n) {
  return al_fx_add(int64_t{32}, n);
}

/// Generic 4-byte data instruction.
[[nodiscard]] AlVal xcl_a4(auto ds, auto ss, std::string txt) {
  return xcl_ins(int64_t{4}, int64_t{0}, ds, ss, nullptr, int64_t{-1}, txt);
}

/// Decode the A64 word at p (address addr) into an instruction record.
[[nodiscard]] AlVal xcl_a64_dec(std::string code, int64_t p, int64_t end, int64_t addr) {
  if (al_fx_add(p, int64_t{4}) > end) {
    return xcl_bad(int64_t{0}, "truncated");
  } else {
    const auto w = al_bytes_u32_at(code, p);
    const auto op0 = xcl_ab(w, int64_t{25}, int64_t{4});
    if ((op0 == int64_t{8}) || (op0 == int64_t{9})) {
      return xcl_a64_dpi(w);
    } else if ((op0 == int64_t{10}) || (op0 == int64_t{11})) {
      return xcl_a64_br(w, addr);
    } else if ((op0 & int64_t{5}) == int64_t{4}) {
      return xcl_a64_ls(w);
    } else if ((op0 & int64_t{7}) == int64_t{5}) {
      return xcl_a64_dpr(w);
    } else if ((op0 & int64_t{7}) == int64_t{7}) {
      return xcl_a64_simd(w);
    } else {
      return xcl_bad(int64_t{4}, al_cat("unknown A64 word 0x", xcl_hex(w)));
    }
  }
}

/// Branches, returns and hints.
[[nodiscard]] AlVal xcl_a64_br(int64_t w, int64_t addr) {
  if (w == int64_t{3573751839LL}) {
    return xcl_ins(int64_t{4}, int64_t{14}, nullptr, nullptr, nullptr, int64_t{-1}, "nop");
  } else if (w == int64_t{3596551104LL}) {
    return xcl_ins(int64_t{4}, int64_t{6}, nullptr, nullptr, nullptr, int64_t{-1}, "ret");
  } else if ((w & int64_t{4227858432LL}) == int64_t{335544320}) {
    return xcl_ins(
      int64_t{4},
      int64_t{5},
      nullptr,
      nullptr,
      nullptr,
      al_fx_add(addr, al_fx_mul(int64_t{4}, xcl_asx(xcl_ab(w, int64_t{0}, int64_t{26}), int64_t{26}))),
      "b"
    );
  } else if ((w & int64_t{4278190096LL}) == int64_t{1409286144}) {
    const auto cc = (w & int64_t{15});
    const auto tgt = al_fx_add(addr, al_fx_mul(int64_t{4}, xcl_asx(xcl_ab(w, int64_t{5}, int64_t{19}), int64_t{19})));
    if (cc >= int64_t{14}) {
      return xcl_ins(int64_t{4}, int64_t{5}, nullptr, nullptr, nullptr, tgt, "b.al");
    } else {
      return xcl_jcc(
        int64_t{4},
        tgt,
        [&]() -> AlVal {
          if (cc == int64_t{3}) {
            return int64_t{1};
          } else if (cc == int64_t{2}) {
            return int64_t{2};
          } else if (cc == int64_t{9}) {
            return int64_t{3};
          } else if (cc == int64_t{8}) {
            return int64_t{4};
          } else {
            return int64_t{0};
          }
        }(),
        "b.cond"
      );
    }
  } else if (((w & int64_t{2113929216}) == int64_t{872415232}) && (!((w & int64_t{31}) == int64_t{31}))) {
    return al_vec_set(xcl_ins(
      int64_t{4},
      int64_t{4},
      nullptr,
      al_list((w & int64_t{31})),
      nullptr,
      al_fx_add(addr, al_fx_mul(int64_t{4}, xcl_asx(xcl_ab(w, int64_t{5}, int64_t{19}), int64_t{19}))),
      "cbz/cbnz"
    ), int64_t{9}, al_fx_add(al_fx_add(int64_t{10}, xcl_ab(w, int64_t{24}, int64_t{1})), ((xcl_ab(w, int64_t{31}, int64_t{1}) == int64_t{1}) ? int64_t{0} : int64_t{2})));
  } else if (((w & int64_t{2113929216}) == int64_t{905969664}) && (!((w & int64_t{31}) == int64_t{31}))) {
    return xcl_ins(
      int64_t{4},
      int64_t{4},
      nullptr,
      al_list((w & int64_t{31})),
      nullptr,
      al_fx_add(addr, al_fx_mul(int64_t{4}, xcl_asx(xcl_ab(w, int64_t{5}, int64_t{14}), int64_t{14}))),
      "tbz/tbnz"
    );
  } else if ((w & int64_t{4227858432LL}) == int64_t{2483027968LL}) {
    return xcl_ins(
      int64_t{4},
      int64_t{18},
      nullptr,
      nullptr,
      nullptr,
      al_fx_add(addr, al_fx_mul(int64_t{4}, xcl_asx(xcl_ab(w, int64_t{0}, int64_t{26}), int64_t{26}))),
      "bl"
    );
  } else {
    return xcl_bad(int64_t{4}, al_cat("unmodeled branch/system word 0x", xcl_hex(w)));
  }
}

/// Data processing (immediate): add/sub (stack and bound tracking), logical, move wide, bitfield, extract, adr.
[[nodiscard]] AlVal xcl_a64_dpi(int64_t w) {
  const auto rd = (w & int64_t{31});
  const auto rn = xcl_ab(w, int64_t{5}, int64_t{5});
  const auto k = xcl_ab(w, int64_t{23}, int64_t{3});
  const auto s = (xcl_ab(w, int64_t{29}, int64_t{1}) == int64_t{1});
  if (k < int64_t{2}) {
    return xcl_ins(
      int64_t{4},
      int64_t{12},
      xcl_az(rd),
      nullptr,
      std::vector<AlVal>{
        int64_t{-2},
        int64_t{-1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1},
      },
      int64_t{-1},
      "adr"
    );
  } else if (k == int64_t{2}) {
    const auto imm = al_shl(xcl_ab(w, int64_t{10}, int64_t{12}), ((xcl_ab(w, int64_t{22}, int64_t{1}) == int64_t{1}) ? int64_t{12} : int64_t{0}));
    const auto sub = (xcl_ab(w, int64_t{30}, int64_t{1}) == int64_t{1});
    const auto sf = (xcl_ab(w, int64_t{31}, int64_t{1}) == int64_t{1});
    const auto ds = al_if(al_truthy(s), [&]() { return al_cons(int64_t{80}, xcl_az(rd)); }, [&]() { return al_list(rd); });
    const auto ins = [&]() -> AlVal {
      if (al_truthy(sf)) {
        return al_vec_set(xcl_ins(
          int64_t{4},
          int64_t{11},
          ds,
          al_list(rn),
          nullptr,
          int64_t{-1},
          (al_truthy(sub) ? "sub" : "add")
        ), int64_t{9}, al_if(al_truthy(sub), [&]() { return al_fx_sub(int64_t{0}, imm); }, [&]() { return imm; }));
      } else {
        return xcl_a4(ds, al_list(rn), (al_truthy(sub) ? al_str("sub") : al_str("add")));
      }
    }();
    if (al_truthy(s) &&
      al_truthy(sub) &&
      (rd == int64_t{31}) &&
      (!(rn == int64_t{31})) &&
      al_truthy(sf)) {
      return al_vec_set(ins, int64_t{10}, std::vector<AlVal>{rn, int64_t{-1}, imm});
    } else {
      return ins;
    }
  } else if (k == int64_t{4}) {
    const auto opc = xcl_ab(w, int64_t{29}, int64_t{2});
    if ((opc == int64_t{1}) && (rn == int64_t{31})) {
      return xcl_pub(int64_t{4}, al_list(rd), int64_t{-1}, "mov");
    } else if (opc == int64_t{3}) {
      return xcl_a4(al_cons(int64_t{80}, xcl_az(rd)), xcl_az(rn), "ands");
    } else {
      return xcl_a4(al_list(rd), xcl_az(rn), "logic-imm");
    }
  } else if (k == int64_t{5}) {
    const auto opc = xcl_ab(w, int64_t{29}, int64_t{2});
    const auto hw = xcl_ab(w, int64_t{21}, int64_t{2});
    const auto i16 = xcl_ab(w, int64_t{5}, int64_t{16});
    if (opc == int64_t{2}) {
      return xcl_pub(
        int64_t{4},
        xcl_az(rd),
        al_if((hw < int64_t{2}), [&]() { return al_shl(i16, al_fx_mul(int64_t{16}, hw)); }, [&]() { return int64_t{-1}; }),
        "movz"
      );
    } else if (opc == int64_t{0}) {
      return xcl_pub(int64_t{4}, xcl_az(rd), int64_t{-1}, "movn");
    } else if (opc == int64_t{3}) {
      return xcl_a4(xcl_az(rd), xcl_az(rd), "movk");
    } else {
      return xcl_bad(int64_t{4}, "unallocated move wide");
    }
  } else if (k == int64_t{3}) {
    return xcl_bad(int64_t{4}, "add/sub immediate with tags");
  } else if ((k == int64_t{6}) &&
    (xcl_ab(w, int64_t{29}, int64_t{3}) == int64_t{6}) &&
    (xcl_ab(w, int64_t{16}, int64_t{7}) == int64_t{64}) &&
    (xcl_ab(w, int64_t{10}, int64_t{6}) <= int64_t{30})) {
    return al_vec_set(xcl_ins(
      int64_t{4},
      int64_t{16},
      xcl_az(rd),
      xcl_az(rn),
      nullptr,
      int64_t{-1},
      "ubfx lo"
    ), int64_t{9}, al_fx_sub(al_shl(int64_t{2}, xcl_ab(w, int64_t{10}, int64_t{6})), int64_t{1}));
  } else if (k == int64_t{6}) {
    return xcl_a4(
      xcl_az(rd),
      xav_append_fast(
        xcl_az(rn),
        al_if((xcl_ab(w, int64_t{29}, int64_t{2}) == int64_t{1}), [&]() { return xcl_az(rd); }, [&]() { return nullptr; })
      ),
      "bitfield"
    );
  } else {
    return xcl_a4(
      xcl_az(rd),
      xav_append_fast(xcl_az(rn), xcl_az(xcl_ab(w, int64_t{16}, int64_t{5}))),
      "extr"
    );
  }
}

/// Data processing (register): logical / add / sub shifted, add/sub extended, adc, csel, ccmp, 1/2/3-source.
[[nodiscard]] AlVal xcl_a64_dpr(int64_t w) {
  const auto rd = (w & int64_t{31});
  const auto rn = xcl_ab(w, int64_t{5}, int64_t{5});
  const auto rm = xcl_ab(w, int64_t{16}, int64_t{5});
  const auto s = (xcl_ab(w, int64_t{29}, int64_t{1}) == int64_t{1});
  const auto sh0 = (xcl_ab(w, int64_t{10}, int64_t{6}) == int64_t{0});
  if ((w & int64_t{520093696}) == int64_t{167772160}) {
    const auto opc = xcl_ab(w, int64_t{29}, int64_t{2});
    const auto nb = xcl_ab(w, int64_t{21}, int64_t{1});
    if ((opc == int64_t{2}) &&
      (nb == int64_t{0}) &&
      (rn == rm) &&
      al_truthy(sh0) &&
      (!(rn == int64_t{31}))) {
      return xcl_pub(int64_t{4}, xcl_az(rd), int64_t{0}, "eor zero");
    } else if ((opc == int64_t{1}) && (nb == int64_t{0}) && (rn == int64_t{31}) && al_truthy(sh0)) {
      if (rm == int64_t{31}) {
        return xcl_pub(int64_t{4}, xcl_az(rd), int64_t{0}, "mov");
      } else if (xcl_ab(w, int64_t{31}, int64_t{1}) == int64_t{1}) {
        return xcl_ins(int64_t{4}, int64_t{1}, xcl_az(rd), al_list(rm), nullptr, int64_t{-1}, "mov");
      } else {
        return xcl_a4(xcl_az(rd), al_list(rm), "mov");
      }
    } else if (opc == int64_t{3}) {
      return xcl_a4(
        al_cons(int64_t{80}, xcl_az(rd)),
        xav_append_fast(xcl_az(rn), xcl_az(rm)),
        "ands"
      );
    } else if ((opc == int64_t{1}) &&
      (nb == int64_t{0}) &&
      al_truthy(sh0) &&
      (xcl_ab(w, int64_t{31}, int64_t{1}) == int64_t{1}) &&
      (!(rn == rm)) &&
      (!(rn == int64_t{31})) &&
      (!(rm == int64_t{31}))) {
      return xcl_vd(xcl_a4(xcl_az(rd), al_list(rn, rm), "orr"));
    } else {
      return xcl_a4(xcl_az(rd), xav_append_fast(xcl_az(rn), xcl_az(rm)), "logic");
    }
  } else if ((w & int64_t{522190848}) == int64_t{184549376}) {
    const auto sub = (xcl_ab(w, int64_t{30}, int64_t{1}) == int64_t{1});
    const auto ds = al_if(al_truthy(s), [&]() { return al_cons(int64_t{80}, xcl_az(rd)); }, [&]() { return xcl_az(rd); });
    const auto ss = xav_append_fast(xcl_az(rn), xcl_az(rm));
    if (al_truthy(sub) &&
      (!al_truthy(s)) &&
      (rn == rm) &&
      al_truthy(sh0) &&
      (!(rn == int64_t{31}))) {
      return xcl_pub(int64_t{4}, xcl_az(rd), int64_t{0}, "sub zero");
    } else if ((!al_truthy(sub)) &&
      (!al_truthy(s)) &&
      al_truthy(sh0) &&
      (!(rn == int64_t{31})) &&
      (!(rm == int64_t{31})) &&
      (xcl_ab(w, int64_t{31}, int64_t{1}) == int64_t{1})) {
      return xcl_ins(int64_t{4}, int64_t{15}, ds, al_list(rn, rm), nullptr, int64_t{-1}, "add");
    } else if (al_truthy(sub) &&
      al_truthy(s) &&
      (rd == int64_t{31}) &&
      al_truthy(sh0) &&
      (!(rn == int64_t{31})) &&
      (!(rm == int64_t{31})) &&
      (xcl_ab(w, int64_t{31}, int64_t{1}) == int64_t{1})) {
      return al_vec_set(xcl_a4(al_list(int64_t{80}), ss, "cmp"), int64_t{10}, std::vector<AlVal>{rn, rm, int64_t{0}});
    } else {
      return xcl_a4(ds, ss, (al_truthy(sub) ? al_str("sub") : al_str("add")));
    }
  } else if ((w & int64_t{522190848}) == int64_t{186646528}) {
    const auto ds = al_if(al_truthy(s), [&]() { return al_cons(int64_t{80}, xcl_az(rd)); }, [&]() { return al_list(rd); });
    if ((!al_truthy(s)) &&
      (xcl_ab(w, int64_t{30}, int64_t{1}) == int64_t{0}) &&
      (xcl_ab(w, int64_t{10}, int64_t{3}) == int64_t{0}) &&
      ((xcl_ab(w, int64_t{13}, int64_t{3}) & int64_t{3}) == int64_t{3}) &&
      (!(rm == int64_t{31})) &&
      (xcl_ab(w, int64_t{31}, int64_t{1}) == int64_t{1})) {
      return xcl_ins(int64_t{4}, int64_t{15}, ds, al_list(rn, rm), nullptr, int64_t{-1}, "add");
    } else {
      return xcl_a4(ds, al_cons(rn, xcl_az(rm)), "addsub-ext");
    }
  } else if ((w & int64_t{534838272}) == int64_t{436207616}) {
    return xcl_a4(
      al_if(al_truthy(s), [&]() { return al_cons(int64_t{80}, xcl_az(rd)); }, [&]() { return xcl_az(rd); }),
      al_cons(int64_t{80}, xav_append_fast(xcl_az(rn), xcl_az(rm))),
      (al_truthy(s) ? al_str("adcs/sbcs") : al_str("adc/sbc"))
    );
  } else if ((w & int64_t{534773760}) == int64_t{440401920}) {
    return xcl_a4(
      al_list(int64_t{80}),
      al_cons(int64_t{80}, xav_append_fast(
        xcl_az(rn),
        al_if((xcl_ab(w, int64_t{11}, int64_t{1}) == int64_t{0}), [&]() { return xcl_az(rm); }, [&]() { return nullptr; })
      )),
      "ccmp"
    );
  } else if ((w & int64_t{534773760}) == int64_t{444596224}) {
    return xcl_a4(
      xcl_az(rd),
      al_cons(int64_t{80}, xav_append_fast(xcl_az(rn), xcl_az(rm))),
      "csel"
    );
  } else {
    return xcl_a64_dpr2(w, rd, rn, rm);
  }
}

/// Data processing (register), remaining groups: 2-source (divides forbidden), 1-source (clz/cls are bit scans;
/// pointer authentication fails closed), 3-source multiplies.
[[nodiscard]] AlVal xcl_a64_dpr2(int64_t w, int64_t rd, int64_t rn, int64_t rm) {
  if ((w & int64_t{1608515584}) == int64_t{448790528}) {
    const auto o = xcl_ab(w, int64_t{10}, int64_t{6});
    if ((o == int64_t{2}) || (o == int64_t{3})) {
      return xcl_bad(
        int64_t{4},
        ((o == int64_t{2}) ? "udiv (variable-latency divide)" : "sdiv (variable-latency divide)")
      );
    } else if ((o >= int64_t{8}) && (o <= int64_t{11})) {
      if (rm == int64_t{31}) {
        return xcl_a4(xcl_az(rd), xcl_az(rn), "shiftv");
      } else {
        return al_vec_set(xcl_ins(
          int64_t{4},
          int64_t{17},
          xcl_az(rd),
          xav_append_fast(xcl_az(rn), al_list(rm)),
          nullptr,
          int64_t{-1},
          "shiftv"
        ), int64_t{9}, rm);
      }
    } else if ((o >= int64_t{16}) && (o <= int64_t{23})) {
      return xcl_a4(xcl_az(rd), xav_append_fast(xcl_az(rn), xcl_az(rm)), "crc32");
    } else {
      return xcl_bad(int64_t{4}, "unmodeled 2-source");
    }
  } else if ((w & int64_t{1608515584}) == int64_t{1522532352}) {
    const auto o = xcl_ab(w, int64_t{10}, int64_t{6});
    if ((!(xcl_ab(w, int64_t{16}, int64_t{5}) == int64_t{0})) ||
      (xcl_ab(w, int64_t{29}, int64_t{1}) == int64_t{1})) {
      return xcl_bad(int64_t{4}, "unmodeled 1-source (pointer authentication)");
    } else if (o <= int64_t{3}) {
      return xcl_a4(xcl_az(rd), xcl_az(rn), "rbit/rev");
    } else if (o <= int64_t{5}) {
      return xcl_ins(
        int64_t{4},
        int64_t{13},
        xcl_az(rd),
        xcl_az(rn),
        nullptr,
        int64_t{-1},
        "clz/cls"
      );
    } else {
      return xcl_bad(int64_t{4}, "unmodeled 1-source");
    }
  } else if ((w & int64_t{4292934656LL}) == int64_t{2613083136LL}) {
    return xcl_a4(xcl_az(rd), xav_append_fast(xcl_az(rn), xcl_az(rm)), "umulh");
  } else if ((w & int64_t{520093696}) == int64_t{452984832}) {
    return xcl_a4(
      xcl_az(rd),
      xav_append_fast(
        xcl_az(rn),
        xav_append_fast(xcl_az(rm), xcl_az(xcl_ab(w, int64_t{10}, int64_t{5})))
      ),
      "mul"
    );
  } else {
    return xcl_bad(int64_t{4}, al_cat("unmodeled data-processing word 0x", xcl_hex(w)));
  }
}

/// Load/store record for register(s) keys with mem (vec base index disp width dir scale); stores of one register
/// keep its exact value (mov), other stores join their sources; sign-extending loads (sx) drop bounds (gen).
[[nodiscard]] AlVal xcl_als(bool ld, auto keys, auto mem, std::string txt, bool sx) {
  if (ld && sx) {
    return xcl_ins(int64_t{4}, int64_t{0}, keys, nullptr, mem, int64_t{-1}, txt);
  } else if (ld) {
    return xcl_ins(int64_t{4}, int64_t{1}, keys, nullptr, mem, int64_t{-1}, txt);
  } else if (al_is_null(keys)) {
    return al_vec_set(xcl_ins(int64_t{4}, int64_t{2}, nullptr, nullptr, mem, int64_t{-1}, txt), int64_t{9}, int64_t{0});
  } else if (xav_list_len(keys) == int64_t{1}) {
    return xcl_ins(int64_t{4}, int64_t{1}, nullptr, keys, mem, int64_t{-1}, txt);
  } else {
    return xcl_ins(int64_t{4}, int64_t{0}, nullptr, keys, mem, int64_t{-1}, txt);
  }
}

/// Memory width, load flag and sign-extend flag of a single-register load/store (size, V, opc):
/// (vec width load-p sx-p) or nil (unmodeled); ldrsb/ldrsh/ldrsw access 1 << size bytes whatever the target width.
[[nodiscard]] AlVal xcl_als_wl(int64_t size, int64_t v, int64_t opc) {
  if (v == int64_t{1}) {
    if ((size == int64_t{0}) && (opc >= int64_t{2})) {
      return std::vector<AlVal>{int64_t{16}, (opc == int64_t{3}), nullptr};
    } else if (opc < int64_t{2}) {
      return std::vector<AlVal>{al_shl(int64_t{1}, size), (opc == int64_t{1}), nullptr};
    } else {
      return nullptr;
    }
  } else if (opc == int64_t{0}) {
    return std::vector<AlVal>{al_shl(int64_t{1}, size), nullptr, nullptr};
  } else if (opc == int64_t{1}) {
    return std::vector<AlVal>{al_shl(int64_t{1}, size), true, nullptr};
  } else if ((opc == int64_t{2}) && (size < int64_t{3})) {
    return std::vector<AlVal>{al_shl(int64_t{1}, size), true, true};
  } else if ((opc == int64_t{3}) && (size < int64_t{2})) {
    return std::vector<AlVal>{al_shl(int64_t{1}, size), true, true};
  } else {
    return nullptr;
  }
}

/// Loads and stores: unsigned offset, unscaled immediate and register offset single registers, and signed-offset
/// pairs; literal loads, writeback forms, exclusives and structure loads fail closed.
[[nodiscard]] AlVal xcl_a64_ls(int64_t w) {
  const auto rt = (w & int64_t{31});
  const auto rn = xcl_ab(w, int64_t{5}, int64_t{5});
  const auto v = xcl_ab(w, int64_t{26}, int64_t{1});
  const auto size = xcl_ab(w, int64_t{30}, int64_t{2});
  const auto opc = xcl_ab(w, int64_t{22}, int64_t{2});
  const auto key = al_if((v == int64_t{1}), [&]() { return xcl_avk(rt); }, [&]() { return rt; });
  const auto keys = al_if(((v == int64_t{0}) && (rt == int64_t{31})), [&]() { return nullptr; }, [&]() { return al_list(key); });
  if (((w & int64_t{1073740800}) == int64_t{148896768}) &&
    ((size == int64_t{0}) || (size == int64_t{3}))) {
    return xcl_ins(
      int64_t{4},
      int64_t{24},
      keys,
      nullptr,
      std::vector<AlVal>{
        rn,
        int64_t{-1},
        int64_t{0},
        al_shl(int64_t{1}, size),
        int64_t{1},
        int64_t{1},
      },
      int64_t{-1},
      "ldar"
    );
  } else if ((w & int64_t{4294966272LL}) == int64_t{3361733632LL}) {
    return xcl_ins(int64_t{4}, int64_t{23}, keys, al_list(rn), nullptr, int64_t{-1}, "ldaxr");
  } else if ((w & int64_t{4292934656LL}) == int64_t{3355507712LL}) {
    return xcl_ins(
      int64_t{4},
      int64_t{23},
      xcl_az(xcl_ab(w, int64_t{16}, int64_t{5})),
      al_cons(rn, keys),
      nullptr,
      int64_t{-1},
      "stlxr"
    );
  } else if ((w & int64_t{989855744}) == int64_t{402653184}) {
    return xcl_bad(int64_t{4}, "pc-relative literal load (inline data in .text)");
  } else if ((w & int64_t{989855744}) == int64_t{956301312}) {
    const auto wl = xcl_als_wl(size, v, opc);
    if (al_is_null(wl)) {
      return xcl_bad(int64_t{4}, "unmodeled load/store");
    } else {
      return xcl_als(
        al_truthy(al_at_c<1>(wl)),
        keys,
        std::vector<AlVal>{
          rn,
          int64_t{-1},
          al_fx_mul(xcl_ab(w, int64_t{10}, int64_t{12}), al_at_c<0>(wl)),
          al_at_c<0>(wl),
          (al_truthy(al_at_c<1>(wl)) ? int64_t{1} : int64_t{2}),
          int64_t{1},
        },
        "ldr/str",
        al_truthy(al_at_c<2>(wl))
      );
    }
  } else if ((w & int64_t{991952896}) == int64_t{939524096}) {
    const auto wl = xcl_als_wl(size, v, opc);
    const auto m = xcl_ab(w, int64_t{10}, int64_t{2});
    if (al_is_null(wl) || (!(m == int64_t{0}))) {
      return xcl_bad(int64_t{4}, "unmodeled load/store (writeback or unprivileged)");
    } else {
      return xcl_als(
        al_truthy(al_at_c<1>(wl)),
        keys,
        std::vector<AlVal>{
          rn,
          int64_t{-1},
          xcl_asx(xcl_ab(w, int64_t{12}, int64_t{9}), int64_t{9}),
          al_at_c<0>(wl),
          (al_truthy(al_at_c<1>(wl)) ? int64_t{1} : int64_t{2}),
          int64_t{1},
        },
        "ldur/stur",
        al_truthy(al_at_c<2>(wl))
      );
    }
  } else if ((w & int64_t{991955968}) == int64_t{941623296}) {
    const auto wl = xcl_als_wl(size, v, opc);
    const auto rm = xcl_ab(w, int64_t{16}, int64_t{5});
    const auto opt = xcl_ab(w, int64_t{13}, int64_t{3});
    if (al_is_null(wl) || (rm == int64_t{31}) || (!((opt == int64_t{2}) || (opt == int64_t{3})))) {
      return xcl_bad(int64_t{4}, "unmodeled register-offset load/store (only uxtw/lsl index)");
    } else {
      return xcl_als(
        al_truthy(al_at_c<1>(wl)),
        keys,
        std::vector<AlVal>{
          rn,
          rm,
          int64_t{0},
          al_at_c<0>(wl),
          (al_truthy(al_at_c<1>(wl)) ? int64_t{1} : int64_t{2}),
          al_if((xcl_ab(w, int64_t{12}, int64_t{1}) == int64_t{1}), [&]() { return al_at_c<0>(wl); }, [&]() { return int64_t{1}; }),
        },
        "ldr/str reg",
        al_truthy(al_at_c<2>(wl))
      );
    }
  } else if ((w & int64_t{973078528}) == int64_t{671088640}) {
    const auto m = xcl_ab(w, int64_t{23}, int64_t{2});
    const auto ld = (xcl_ab(w, int64_t{22}, int64_t{1}) == int64_t{1});
    const auto o2 = xcl_ab(w, int64_t{30}, int64_t{2});
    const auto wd = [&]() -> AlVal {
      if (v == int64_t{1}) {
        return al_shl(int64_t{4}, o2);
      } else if (o2 == int64_t{2}) {
        return int64_t{8};
      } else {
        return int64_t{4};
      }
    }();
    const auto rt2 = xcl_ab(w, int64_t{10}, int64_t{5});
    const auto k2 = al_if((v == int64_t{1}), [&]() { return xcl_avk(rt2); }, [&]() { return rt2; });
    const auto ks = xav_append_fast(
      keys,
      al_if(((v == int64_t{0}) && (rt2 == int64_t{31})), [&]() { return nullptr; }, [&]() { return al_list(k2); })
    );
    if ((v == int64_t{0}) &&
      (o2 == int64_t{2}) &&
      (((m == int64_t{3}) && (!al_truthy(ld))) || ((m == int64_t{1}) && al_truthy(ld))) &&
      (rn == int64_t{31})) {
      return al_vec_set(al_vec_set(xcl_ins(
        int64_t{4},
        int64_t{22},
        al_if(al_truthy(ld), [&]() { return ks; }, [&]() { return nullptr; }),
        al_if(al_truthy(ld), [&]() { return nullptr; }, [&]() { return ks; }),
        std::vector<AlVal>{
          rn,
          int64_t{-1},
          int64_t{0},
          int64_t{16},
          (al_truthy(ld) ? int64_t{1} : int64_t{2}),
          int64_t{1},
        },
        int64_t{-1},
        "ldp/stp-wb"
      ), int64_t{9}, al_fx_mul(xcl_asx(xcl_ab(w, int64_t{15}, int64_t{7}), int64_t{7}), wd)), int64_t{10}, std::vector<AlVal>{rt, rt2});
    } else if ((m == int64_t{1}) ||
      (m == int64_t{3}) ||
      (o2 == int64_t{3}) ||
      ((v == int64_t{0}) && (o2 == int64_t{1}))) {
      return xcl_bad(int64_t{4}, "unmodeled load/store pair (writeback)");
    } else {
      return xcl_ins(
        int64_t{4},
        int64_t{0},
        al_if(al_truthy(ld), [&]() { return ks; }, [&]() { return nullptr; }),
        al_if(al_truthy(ld), [&]() { return nullptr; }, [&]() { return ks; }),
        std::vector<AlVal>{
          rn,
          int64_t{-1},
          al_fx_mul(xcl_asx(xcl_ab(w, int64_t{15}, int64_t{7}), int64_t{7}), wd),
          al_fx_mul(int64_t{2}, wd),
          (al_truthy(ld) ? int64_t{1} : int64_t{2}),
          int64_t{1},
        },
        int64_t{-1},
        "ldp/stp"
      );
    }
  } else {
    return xcl_bad(int64_t{4}, al_cat("unmodeled load/store word 0x", xcl_hex(w)));
  }
}

/// Advanced SIMD and crypto extension instructions.
[[nodiscard]] AlVal xcl_a64_simd(int64_t w) {
  const auto rd = xcl_avk((w & int64_t{31}));
  const auto rn = xcl_avk(xcl_ab(w, int64_t{5}, int64_t{5}));
  const auto rm = xcl_avk(xcl_ab(w, int64_t{16}, int64_t{5}));
  if (((w & int64_t{4294904832LL}) == int64_t{1311246336}) &&
    (xcl_ab(w, int64_t{12}, int64_t{5}) >= int64_t{4}) &&
    (xcl_ab(w, int64_t{12}, int64_t{5}) <= int64_t{7})) {
    return xcl_a4(
      al_list(rd),
      al_if((xcl_ab(w, int64_t{12}, int64_t{5}) < int64_t{6}), [&]() { return al_list(rd, rn); }, [&]() { return al_list(rn); }),
      "aes"
    );
  } else if (((w & int64_t{4292905984LL}) == int64_t{1577058304}) &&
    (xcl_ab(w, int64_t{12}, int64_t{3}) <= int64_t{6})) {
    return xcl_a4(al_list(rd), al_list(rd, rn, rm), "sha 3-reg");
  } else if ((w & int64_t{4294966272LL}) == int64_t{1579681792}) {
    return xcl_a4(al_list(rd), al_list(rn), "sha1h");
  } else if (((w & int64_t{4294966272LL}) == int64_t{1579685888}) ||
    ((w & int64_t{4294966272LL}) == int64_t{1579689984})) {
    return xcl_a4(al_list(rd), al_list(rd, rn), "sha1su1/sha256su0");
  } else if ((w & int64_t{4292934656LL}) == int64_t{3462433792LL}) {
    return xcl_a4(al_list(rd), al_list(rn, rm), "rax1");
  } else if (((w & int64_t{4292931584LL}) == int64_t{3462430720LL}) &&
    (xcl_ab(w, int64_t{10}, int64_t{2}) <= int64_t{2})) {
    return xcl_a4(al_list(rd), al_list(rd, rn, rm), "sha512 3-reg");
  } else if ((w & int64_t{4294963200LL}) == int64_t{3468722176LL}) {
    return xcl_a4(al_list(rd), al_list(rd, rn), "sha512su0");
  } else if ((w & int64_t{4290805760LL}) == int64_t{3456106496LL}) {
    return xcl_a4(
      al_list(rd),
      al_list(rn, rm, xcl_avk(xcl_ab(w, int64_t{10}, int64_t{5}))),
      "eor3/bcax"
    );
  } else if ((w & int64_t{4292870144LL}) == int64_t{3464495104LL}) {
    return xcl_a4(al_list(rd), al_list(rn, rm), "xar");
  } else if ((w & int64_t{2669675520LL}) == int64_t{236979200}) {
    return xcl_a64_3same(w, rd, rn, rm);
  } else if ((w & int64_t{2669677568LL}) == int64_t{236978176}) {
    const auto o = xcl_ab(w, int64_t{12}, int64_t{4});
    return xcl_a4(
      al_list(rd),
      [&]() -> AlVal {
        if (al_truthy(al_member(o, sexp(int64_t{5}, int64_t{8}, int64_t{9}, int64_t{10}, int64_t{11}))) ||
          (al_truthy(al_member(o, sexp(int64_t{4}, int64_t{6}))) &&
            (xcl_ab(w, int64_t{30}, int64_t{1}) == int64_t{1}))) {
          return al_list(rd, rn, rm);
        } else {
          return al_list(rn, rm);
        }
      }(),
      "simd 3-diff"
    );
  } else if (((w & int64_t{2671643648LL}) == int64_t{236980224}) &&
    (xcl_ab(w, int64_t{12}, int64_t{5}) == int64_t{31}) &&
    (xcl_ab(w, int64_t{29}, int64_t{1}) == int64_t{1}) &&
    (xcl_ab(w, int64_t{22}, int64_t{2}) >= int64_t{2})) {
    return xcl_bad(int64_t{4}, "fsqrt (variable latency)");
  } else if ((w & int64_t{2671643648LL}) == int64_t{236980224}) {
    const auto o = xcl_ab(w, int64_t{12}, int64_t{5});
    return xcl_a4(
      al_list(rd),
      [&]() -> AlVal {
        if ((o == int64_t{3}) ||
          (o == int64_t{6}) ||
          (al_truthy(al_member(o, sexp(int64_t{18}, int64_t{20}, int64_t{22}))) &&
            (xcl_ab(w, int64_t{30}, int64_t{1}) == int64_t{1}))) {
          return al_list(rd, rn);
        } else {
          return al_list(rn);
        }
      }(),
      "simd 2-misc"
    );
  } else if ((w & int64_t{2671643648LL}) == int64_t{238028800}) {
    return xcl_a4(al_list(rd), al_list(rn), "simd across");
  } else if ((w & int64_t{2682291200LL}) == int64_t{234882048}) {
    return xcl_a64_copy(w, rd, rn);
  } else if ((w & int64_t{3219162112LL}) == int64_t{771751936}) {
    return xcl_a4(al_list(rd), al_list(rn, rm), "ext");
  } else if ((w & int64_t{3206581248LL}) == int64_t{234883072}) {
    return xcl_a4(al_list(rd), al_list(rn, rm), "zip/uzp/trn");
  } else if ((w & int64_t{3206585344LL}) == int64_t{234881024}) {
    return xcl_a4(
      al_list(rd),
      al_cons(rm, xav_append_fast(
        al_if((xcl_ab(w, int64_t{12}, int64_t{1}) == int64_t{1}), [&]() { return al_list(rd); }, [&]() { return nullptr; }),
        xcl_mapl(
          [=](auto i) -> AlVal {
            return xcl_avk((al_fx_add(xcl_ab(w, int64_t{5}, int64_t{5}), i) & int64_t{31}));
          },
          xcl_range(
            int64_t{0},
            al_fx_add(int64_t{1}, xcl_ab(w, int64_t{13}, int64_t{2})),
            nullptr
          )
        )
      )),
      "tbl/tbx"
    );
  } else if (((w & int64_t{2675966976LL}) == int64_t{251659264}) &&
    (xcl_ab(w, int64_t{19}, int64_t{4}) == int64_t{0})) {
    return xcl_a64_modimm(w, rd);
  } else if ((w & int64_t{2675966976LL}) == int64_t{251659264}) {
    const auto o = xcl_ab(w, int64_t{11}, int64_t{5});
    const auto u = xcl_ab(w, int64_t{29}, int64_t{1});
    const auto q = xcl_ab(w, int64_t{30}, int64_t{1});
    return xcl_a4(
      al_list(rd),
      [&]() -> AlVal {
        if (al_truthy(al_member(o, sexp(int64_t{2}, int64_t{6}, int64_t{8}))) ||
          ((o == int64_t{10}) && (u == int64_t{1})) ||
          ((o >= int64_t{16}) && (o <= int64_t{19}) && (q == int64_t{1}))) {
          return al_list(rd, rn);
        } else {
          return al_list(rn);
        }
      }(),
      "simd shift-imm"
    );
  } else {
    return xcl_bad(int64_t{4}, al_cat("unmodeled SIMD/FP word 0x", xcl_hex(w)));
  }
}

/// Advanced SIMD three-same: eor v, v (same register) is a zero idiom, orr v, v a move; bsl/bit/bif, mla/mls,
/// saba/uaba, fmla/fmls, fmlal/fmlsl (opcode 29, U = 0) and fmlal2/fmlsl2 also read the destination.
[[nodiscard]] AlVal xcl_a64_3same(int64_t w, int64_t rd, int64_t rn, int64_t rm) {
  const auto o = xcl_ab(w, int64_t{11}, int64_t{5});
  const auto u = xcl_ab(w, int64_t{29}, int64_t{1});
  const auto sz = xcl_ab(w, int64_t{22}, int64_t{2});
  if ((o == int64_t{31}) && (u == int64_t{1}) && (sz < int64_t{2})) {
    return xcl_bad(int64_t{4}, "fdiv (variable-latency divide)");
  } else if ((o == int64_t{3}) && (u == int64_t{1}) && (sz == int64_t{0}) && (rn == rm)) {
    return xcl_pub(int64_t{4}, al_list(rd), int64_t{0}, "eor zero");
  } else if ((o == int64_t{3}) && (u == int64_t{0}) && (sz == int64_t{2}) && (rn == rm)) {
    return xcl_ins(int64_t{4}, int64_t{1}, al_list(rd), al_list(rn), nullptr, int64_t{-1}, "mov");
  } else if (((o == int64_t{3}) && (u == int64_t{1}) && (sz > int64_t{0})) ||
    (o == int64_t{15}) ||
    (o == int64_t{18}) ||
    (o == int64_t{25}) ||
    ((o == int64_t{29}) && (u == int64_t{0}))) {
    return xcl_a4(al_list(rd), al_list(rd, rn, rm), "simd 3-same acc");
  } else {
    return xcl_a4(al_list(rd), al_list(rn, rm), "simd 3-same");
  }
}

/// Advanced SIMD copy: dup (element / general), ins (general / element), smov, umov.
[[nodiscard]] AlVal xcl_a64_copy(int64_t w, int64_t rd, int64_t rn) {
  const auto op = xcl_ab(w, int64_t{29}, int64_t{1});
  const auto i4 = xcl_ab(w, int64_t{11}, int64_t{4});
  const auto gd = (w & int64_t{31});
  const auto gn = xcl_ab(w, int64_t{5}, int64_t{5});
  if (op == int64_t{1}) {
    if (xcl_ab(w, int64_t{30}, int64_t{1}) == int64_t{1}) {
      return xcl_a4(al_list(rd), al_list(rd, rn), "ins element");
    } else {
      return xcl_bad(int64_t{4}, "unallocated copy");
    }
  } else if (i4 == int64_t{0}) {
    return xcl_a4(al_list(rd), al_list(rn), "dup element");
  } else if (i4 == int64_t{1}) {
    return xcl_a4(al_list(rd), xcl_az(gn), "dup general");
  } else if (i4 == int64_t{3}) {
    return xcl_a4(al_list(rd), al_cons(rd, xcl_az(gn)), "ins general");
  } else if ((i4 == int64_t{5}) || (i4 == int64_t{7})) {
    return xcl_a4(xcl_az(gd), al_list(rn), "umov/smov");
  } else {
    return xcl_bad(int64_t{4}, "unmodeled SIMD copy");
  }
}

/// Advanced SIMD modified immediate: orr/bic immediate read the destination; movi/mvni/fmov write a public constant
/// (zero when every immediate bit is clear and the form is movi).
[[nodiscard]] AlVal xcl_a64_modimm(int64_t w, int64_t rd) {
  const auto op = xcl_ab(w, int64_t{29}, int64_t{1});
  const auto cm = xcl_ab(w, int64_t{12}, int64_t{4});
  const auto imm = (al_shl(xcl_ab(w, int64_t{16}, int64_t{3}), int64_t{5}) | xcl_ab(w, int64_t{5}, int64_t{5}));
  if (((cm & int64_t{1}) == int64_t{1}) && (cm < int64_t{12})) {
    return xcl_a4(al_list(rd), al_list(rd), "orr/bic imm");
  } else {
    return xcl_pub(
      int64_t{4},
      al_list(rd),
      (((imm == int64_t{0}) && ((op == int64_t{0}) || (cm == int64_t{14}))) ? int64_t{0} : int64_t{-1}),
      "movi"
    );
  }
}

/// Synthetic machine-code units (arch hex expect-pass needle): secret branches, secret addresses, divides, missing
/// register / stack zeroization, unknown opcodes, calls, literal pools, partial-width writes, verdict loops and their
/// zeroized or public twins (an optional fifth element names the leaf policy).
[[nodiscard]] AlVal xcl_unit_cases() {
  return al_list(
    al_list("x86-64", "488b07 4885c0 7400 c3", nullptr, "conditional branch on secret data"),
    al_list("x86-64", "488b07 488b1c06 c3", nullptr, "secret-indexed memory access"),
    al_list("x86-64", "48f7f9 c3", nullptr, "variable-latency divide"),
    al_list("x86-64", "f30f6f07 c3", nullptr, "secret left in xmm0"),
    al_list(
      "x86-64",
      "4883ec10 f30f6f07 f30f7f0424 660fefc0 4883c410 c3",
      nullptr,
      "stack cells hold secret"
    ),
    al_list(
      "x86-64",
      "4883ec10 f30f6f07 f30f7f0424 660fefc0 f30f7f0424 4883c410 c3",
      true,
      ""
    ),
    al_list("x86-64", "c5fe6f07 660fefc0 c3", nullptr, "ymm0.hi"),
    al_list("x86-64", "c5fe6f07 c5f877 660fefc0 c3", true, ""),
    al_list("x86-64", "0f0b c3", nullptr, "unknown opcode"),
    al_list(
      "x86-64",
      "488b07 b005 4885c0 7400 c3",
      nullptr,
      "conditional branch on secret data"
    ),
    al_list("x86-64", "c3 0000", nullptr, "possible inline data"),
    al_list(
      "aarch64",
      "010040f9 410000b4 c0035fd6 c0035fd6",
      nullptr,
      "conditional branch on secret data"
    ),
    al_list(
      "aarch64",
      "010040f9 626861f8 c0035fd6",
      nullptr,
      "secret-indexed memory access"
    ),
    al_list("aarch64", "2008c29a c0035fd6", nullptr, "variable-latency divide"),
    al_list("aarch64", "0000c03d c0035fd6", nullptr, "secret left in v0"),
    al_list(
      "aarch64",
      "ff4300d1 0000c03d e003803d 00e4006f ff430091 c0035fd6",
      nullptr,
      "stack cells hold secret"
    ),
    al_list(
      "aarch64",
      "ff4300d1 0000c03d e003803d 00e4006f e003803d ff430091 c0035fd6",
      true,
      ""
    ),
    al_list("aarch64", "41000058 c0035fd6", nullptr, "literal load"),
    al_list(
      "x86-64",
      "488b07 30c0 4885c0 7400 c3",
      nullptr,
      "conditional branch on secret data"
    ),
    al_list(
      "x86-64",
      "488b07 30e4 4885c0 7400 c3",
      nullptr,
      "conditional branch on secret data"
    ),
    al_list(
      "x86-64",
      "488b07 6631c0 4885c0 7400 c3",
      nullptr,
      "conditional branch on secret data"
    ),
    al_list(
      "x86-64",
      "488b07 28c0 4885c0 7400 c3",
      nullptr,
      "conditional branch on secret data"
    ),
    al_list("x86-64", "488b07 31c0 4885c0 7400 c3", true, ""),
    al_list(
      "x86-64",
      "4881ec00010000 31c9 6681c18000 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 4881c400010000 c3",
      nullptr,
      "unbounded offset"
    ),
    al_list(
      "x86-64",
      "488b07 660fb6c1 4885c0 7400 c3",
      nullptr,
      "conditional branch on secret data"
    ),
    al_list(
      "x86-64",
      "488b07 668d4101 4885c0 7400 c3",
      nullptr,
      "conditional branch on secret data"
    ),
    al_list(
      "x86-64",
      "4883ec10 48896740 488b4740 488b7708 f30f6f06 f30f7f00 660fefc0 4883c410 c3",
      nullptr,
      "stack pointer stored outside",
      "rt_aead_aes128_gcm_hw"
    ),
    al_list(
      "x86-64",
      "4883ec20 c7042405000000 c744240405000000 488b0c24 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 f30f7f442410 4883c420 c3",
      nullptr,
      "unbounded offset"
    ),
    al_list(
      "x86-64",
      "4883ec20 48c7042405000000 488b0c24 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 f30f7f442410 4883c420 c3",
      true,
      ""
    ),
    al_list(
      "x86-64",
      "488b7708 488b5710 31c9 4531c9 0fb6040e 440fb6040a 4431c0 4c09c8 750d 4883c101 4883f910 72e5 31c0 c3 b801000000 c3",
      nullptr,
      "verdict branch inside a loop",
      "rt_aead_aes128_gcm_hw"
    ),
    al_list(
      "x86-64",
      "488b7708 488b06 488b4e08 4809c8 7400 c3",
      true,
      "",
      "rt_aead_aes128_gcm_hw"
    ),
    al_list(
      "x86-64",
      "488b442408 4885c0 7400 c3",
      nullptr,
      "stack load above the entry stack pointer"
    ),
    al_list(
      "x86-64",
      "488b4424c0 4885c0 7400 c3",
      nullptr,
      "conditional branch on secret data"
    ),
    al_list(
      "aarch64",
      "ff4300d1 e10340f9 610000b4 ff430091 c0035fd6 ff430091 c0035fd6",
      nullptr,
      "conditional branch on secret data"
    ),
    al_list(
      "x86-64",
      "488b7708 488b06 488b4e08 08c8 7a00 c3",
      nullptr,
      "conditional branch on secret data",
      "rt_aead_aes128_gcm_hw"
    ),
    al_list(
      "x86-64",
      "488b7708 488b06 488b4e08 09c8 7800 c3",
      nullptr,
      "conditional branch on secret data",
      "rt_aead_aes128_gcm_hw"
    ),
    al_list(
      "x86-64",
      "4883ec10 4885ff 740a 48c7042400000000 eb02 eb00 488b0424 4885c0 7400 4883c410 c3",
      nullptr,
      "conditional branch on secret data"
    ),
    al_list(
      "x86-64",
      "4883ec10 4885ff 7408 48c7042400000000 488b0424 4885c0 7400 4883c410 c3",
      nullptr,
      "conditional branch on secret data"
    ),
    al_list(
      "x86-64",
      "4883ec10 4885ff 7416 48c7042400000000 488b0424 4885c0 7400 4883c410 c3 48c7042401000000 ebe8",
      true,
      ""
    ),
    al_list(
      "aarch64",
      "ff4300d1 610000b4 ff0300f9 02000014 01000014 e20340f9 220000b4 ff430091 c0035fd6",
      nullptr,
      "conditional branch on secret data"
    ),
    al_list(
      "x86-64",
      "4883ec10 4885ff 740d f30f6f07 f30f7f0424 660fefc0 eb00 4883c410 c3",
      nullptr,
      "stack cells hold secret"
    ),
    al_list(
      "aarch64",
      "010440f9 020840f9 030080d2 24686338 45686338 8400054a 840007aa a40000b5 63040091 7f4000f1 23ffff54 c0035fd6 c0035fd6",
      nullptr,
      "verdict branch inside a loop",
      "rt_aead_aes128_gcm_hw"
    ),
    al_list(
      "aarch64",
      "010440f9 240040f9 250440f9 840005aa 240000b4 c0035fd6",
      true,
      "",
      "rt_aead_aes128_gcm_hw"
    ),
    al_list(
      "aarch64",
      "010440f9 240040f9 250440f9 8400052a 240000b4 c0035fd6",
      nullptr,
      "conditional branch on secret data",
      "rt_aead_aes128_gcm_hw"
    ),
    al_list(
      "aarch64",
      "010440f9 240040f9 250440f9 84fc45aa 240000b4 c0035fd6",
      nullptr,
      "conditional branch on secret data",
      "rt_aead_aes128_gcm_hw"
    ),
    al_list(
      "aarch64",
      "010440f9 240040f9 250440f9 840005aa 24000034 c0035fd6",
      nullptr,
      "conditional branch on secret data",
      "rt_aead_aes128_gcm_hw"
    ),
    al_list(
      "aarch64",
      "010440f9 240040f9 250440f9 840005aa 24000036 c0035fd6",
      nullptr,
      "conditional branch on secret data",
      "rt_aead_aes128_gcm_hw"
    ),
    al_list(
      "aarch64",
      "010440f9 240040f9 250440f9 400000b4 840005aa 240000b4 c0035fd6",
      nullptr,
      "conditional branch on secret data",
      "rt_aead_aes128_gcm_hw"
    ),
    al_list("aarch64", "0000c03d 2028a14e c0035fd6", nullptr, "secret left in v0"),
    al_list("aarch64", "0000c03d 2040a14e c0035fd6", nullptr, "secret left in v0"),
    al_list("aarch64", "0000c03d 038c65ce 00e4006f c0035fd6", nullptr, "secret left in v3"),
    al_list("aarch64", "0000c03d 038c65ce 00e4006f 03e4006f c0035fd6", true, ""),
    al_list("aarch64", "0000c03d 808c65ce c0035fd6", true, ""),
    al_list("aarch64", "ff831ff8 c0035fd6", nullptr, "outside the allocated frame"),
    al_list("aarch64", "e10340f9 c0035fd6", nullptr, "outside the allocated frame"),
    al_list("aarch64", "ff4308d1 212040d3 e06ba13c 00e4006f ff430891 c0035fd6", true, ""),
    al_list(
      "aarch64",
      "010040f9 212040d3 410000b4 c0035fd6 c0035fd6",
      nullptr,
      "conditional branch on secret data"
    ),
    al_list(
      "aarch64",
      "0b0040f9 610140b9 c0035fd6",
      nullptr,
      "secret left in x1",
      "rt_aead_aes128_ecb_hw"
    ),
    al_list(
      "aarch64",
      "0b0040f9 610140b9 010080d2 c0035fd6",
      true,
      "",
      "rt_aead_aes128_ecb_hw"
    ),
    al_list(
      "aarch64",
      "ef0300aa ee1d40f9 c60140f9 c70540f9 080106ca 290107ca 080109aa 280000b4 c0035fd6",
      true,
      "",
      "rt_aead_chacha20_avx2"
    ),
    al_list(
      "aarch64",
      "ef0300aa ee1d40f9 c60140f9 c70540f9 080106ca 1f2003d5 080109aa 280000b4 c0035fd6",
      nullptr,
      "conditional branch on secret data",
      "rt_aead_chacha20_avx2"
    ),
    al_list(
      "aarch64",
      "ff8300d1 0000c03d e003803d e10b8039 00e4006f e003803d ff830091 410000b4 c0035fd6 c0035fd6",
      nullptr,
      "conditional branch on secret data"
    ),
    al_list(
      "aarch64",
      "ff0304d1 021080d2 e20300f9 e1038039 0000c03d e06ba13c 00e4006f e003803d e007803d e00b803d e00f803d e013803d e017803d e01b803d e01f803d e023803d ff030491 c0035fd6",
      nullptr,
      "unbounded offset"
    ),
    al_list(
      "aarch64",
      "ff4300d1 0000c03d e003803d 00e4006f e003803d e10b8039 ff430091 410000b4 c0035fd6 c0035fd6",
      true,
      ""
    ),
    al_list(
      "x86-64",
      "4883ec20 48c744240200001000 8b4c2404 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 4883c420 c3",
      nullptr,
      "unbounded offset"
    ),
    al_list(
      "x86-64",
      "4883ec20 488b4f08 31c0 4889f7 aa f30f6f07 f30f7f040c 660fefc0 f30f7f0424 4883c420 c3",
      nullptr,
      "stos without rep",
      "rt_aead_aes128_gcm_hw"
    ),
    al_list("x86-64", "488b07 6651 6658 4885c0 7400 c3", nullptr, "16-bit push"),
    al_list("x86-64", "488b07 51 6658 4885c0 7400 c3", nullptr, "16-bit pop"),
    al_list("x86-64", "488b07 50 5c c3", nullptr, "unbalanced stack pointer"),
    al_list("x86-64", "62e1fe486f07 c5f877 c3", nullptr, "secret left in xmm16"),
    al_list("x86-64", "62e1fe486f07 62a17d40efc0 c3", true, ""),
    al_list("x86-64", "62e1fe496f07 c3", nullptr, "unmodeled EVEX"),
    al_list(
      "x86-64",
      "4881ec80000000 62f1fe486f07 62f1fe487f442401 c5fc77 4881c480000000 c3",
      nullptr,
      "stack cells hold secret"
    ),
    al_list(
      "x86-64",
      "4881ec80000000 62f1fe486f07 62f1fe487f442401 c5fc77 62f1fe487f842440000000 4881c480000000 c3",
      true,
      ""
    ),
    al_list("aarch64", "010040f9 20005fd6", nullptr, "unmodeled branch"),
    al_list("aarch64", "1e0040f9 c0035fd6", nullptr, "secret link register x30"),
    al_list(
      "x86-64",
      "4883ec10 f30f6f07 f30f7f0424 660fefc0 89e0 f30f7f00 4883c410 c3",
      nullptr,
      "missing zeroization"
    ),
    al_list(
      "aarch64",
      "ff4300d1 0000c03d e003803d 00e4006f e1030011 2000803d ff430091 c0035fd6",
      nullptr,
      "missing zeroization"
    ),
    al_list(
      "x86-64",
      "4883ec20 4889642410 4889642418 488b442414 f30f6f07 f30f7f0424 660fefc0 f30f7f00 4883c420 c3",
      nullptr,
      "missing zeroization"
    ),
    al_list(
      "aarch64",
      "ff8300d1 e1030091 e10b00f9 e2434039 0000c03d e003803d 00e4006f 4000803d ff830091 c0035fd6",
      nullptr,
      "missing zeroization"
    ),
    al_list(
      "aarch64",
      "ff8300d1 e1030091 e17f01a9 e20f40f9 0000c03d e003803d 00e4006f 4000803d ff830091 c0035fd6",
      nullptr,
      "missing zeroization"
    ),
    al_list(
      "aarch64",
      "200040f9 4000c1da 400000b4 c0035fd6 c0035fd6",
      nullptr,
      "pointer authentication"
    ),
    al_list(
      "aarch64",
      "200040f9 4010c1da 400000b4 c0035fd6 c0035fd6",
      nullptr,
      "pointer authentication"
    ),
    al_list(
      "aarch64",
      "0000c03d 01e4006f 2068204e 01e4006f c0035fd6",
      nullptr,
      "secret left in v0"
    ),
    al_list("aarch64", "0000c03d 01e4006f 2068204e 00e4006f 01e4006f c0035fd6", true, ""),
    al_list(
      "aarch64",
      "0000c03d 01e4006f 02e4006f 20ec220e 01e4006f 02e4006f c0035fd6",
      nullptr,
      "secret left in v0"
    ),
    al_list(
      "aarch64",
      "0000c03d 01e4006f 02e4006f 20eca20e 01e4006f 02e4006f c0035fd6",
      nullptr,
      "secret left in v0"
    ),
    al_list("x86-64", "488b07 31c9 660f8500000000 c3", nullptr, "operand-size prefixed"),
    al_list("x86-64", "66eb00 c3", nullptr, "operand-size prefixed"),
    al_list("x86-64", "66c3", nullptr, "operand-size prefixed"),
    al_list("x86-64", "f3c3", true, ""),
    al_list("x86-64", "31c9 480f8500000000 c3", true, ""),
    al_list("x86-64", "488b0f 48d3e0 c3", nullptr, "secret variable shift count"),
    al_list("x86-64", "b903000000 488b07 48d3e0 c3", true, ""),
    al_list("aarch64", "020040f9 2020c29a c0035fd6", nullptr, "secret variable shift count"),
    al_list("aarch64", "010040f9 620080d2 2020c29a c0035fd6", true, "")
  );
}

/// True when some message of errs contains needle.
[[nodiscard]] bool xcl_errs_has(auto errs, std::string needle) {
  if (al_is_null(errs)) {
    return false;
  } else if (al_string_find(al_head(errs), needle, int64_t{0}) >= int64_t{0}) {
    return true;
  } else {
    return xcl_errs_has(al_tail(errs), needle);
  }
}

/// Run the units: (pair ok-p "<passed>/<total>" or the failing unit).
[[nodiscard]] AlVal xcl_selftest_loop(auto cases, int64_t n) {
  if (al_is_null(cases)) {
    return al_cons(true, al_cat(al_str(n), "/", al_str(n)));
  } else {
    const auto c = al_head(cases);
    const auto code = xcl_unhex(al_nth(int64_t{1}, c), int64_t{0}, nullptr);
    const auto pol = al_if((xav_list_len(c) > int64_t{4}), [&]() { return xcl_policy(al_nth(int64_t{0}, c), al_nth(int64_t{4}, c)); }, [&]() { return std::vector<AlVal>{int64_t{2}, int64_t{0}}; });
    const auto r = xcl_audit(
      code,
      int64_t{0},
      al_len(code),
      int64_t{4194304},
      al_nth(int64_t{0}, c),
      "unit",
      pol
    );
    const auto ok = al_if(al_truthy(al_nth(int64_t{2}, c)), [&]() { return al_at_c<0>(r); }, [&]() { return ((!al_truthy(al_at_c<0>(r))) && xcl_errs_has(al_at_c<1>(r), al_nth(int64_t{3}, c))); });
    if (al_truthy(ok)) {
      return xcl_selftest_loop(al_tail(cases), al_fx_add(n, int64_t{1}));
    } else {
      return al_cons(nullptr, al_cat(al_nth(int64_t{0}, c), " ", al_nth(int64_t{1}, c)));
    }
  }
}

/// Leaf auditor and CT jump-table overflow regression self-test entry used by `alien-ir-verify --self-test`.
[[nodiscard]] AlVal xcl_selftest() {
  const auto jtbl_ok = (al_equal(xcb_digits("1152921504606846975", int64_t{0}, int64_t{0}), int64_t{1152921504606846975LL}) &&
    al_is_null(xcb_digits("1152921504606846976", int64_t{0}, int64_t{0})) &&
    al_is_null(xcb_digits("2305843009213693953", int64_t{0}, int64_t{0})) &&
    al_eq(xcb_jtbl_idxs(al_put(al_put(AlMap{}, "lmap", al_put(AlMap{}, int64_t{1}, int64_t{10})), "jtbls", al_list(al_cons("t", al_list("2305843009213693953"))))), al_sym("bad")));
  if (!al_truthy(jtbl_ok)) {
    return al_cons(nullptr, "xcb-digits 61-bit overflow wraparound regression");
  } else if (!al_truthy(xcb_coord_selftest_ok_p())) {
    return al_cons(nullptr, "xcb 61-bit checked stack-coordinate regression");
  } else {
    return xcl_selftest_loop(xcl_unit_cases(), int64_t{0});
  }
}

