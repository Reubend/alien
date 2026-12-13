// [Alien pure view (cpp) | 64 fns, 0 structs | 0 effectful]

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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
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
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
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

[[nodiscard]] AlVal xa_air_rt_w1d_mask8_pad(auto cnt, auto acc);
[[nodiscard]] AlVal xa_air_rt_w1d_rep_rev(auto b, auto n, auto acc);
[[nodiscard]] AlVal xa_air_rt_w1d_concat_rev(auto rparts, auto acc);
[[nodiscard]] AlVal xa_air_rt_w1d_x64_subst_off(auto step, auto off);
[[nodiscard]] AlVal xa_air_rt_w1d_x64_subst_sym(auto form, auto from, auto to);
[[nodiscard]] AlVal xa_air_rt_w1d_x64_subst_sym_list(auto forms, auto from, auto to);
[[nodiscard]] AlVal xa_air_rt_w1d_x64_subst_walk(auto stk, auto from, auto to);
[[nodiscard]] AlVal xa_air_rt_w1d_all_once_p(auto names, auto forms);
[[nodiscard]] AlVal xa_air_rt_w1d_add_a64_arm(auto f);

/// Builds the raw byte table of 256 pre-allocated 1-byte Alien string heap objects (255..0)
/// so rt_d_byte_strs serves zero-allocation single-byte strings for byte and slice indexing.
[[nodiscard]] AlVal xa_air_rt_w1d_byte_strs_rev(auto b, auto acc) {
  if (b < int64_t{0}) {
    return acc;
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(int64_t{0}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(int64_t{0}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(int64_t{0}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(int64_t{0}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(int64_t{0}, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(int64_t{0}, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(int64_t{0}, _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(b, _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(int64_t{0}, _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(int64_t{0}, _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(int64_t{0}, _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(int64_t{0}, _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(int64_t{0}, _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(int64_t{0}, _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(int64_t{0}, _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(int64_t{1}, _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(int64_t{0}, _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(int64_t{0}, _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(int64_t{0}, _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(int64_t{0}, _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(int64_t{0}, _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(int64_t{0}, _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(int64_t{24}, _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(int64_t{16}, _x_th_24);
    return xa_air_rt_w1d_byte_strs_rev((b - int64_t{1}), _x_th_25);
  }
}

/// Tail-recursively encodes 32-bit unsigned integers into reversed little-endian bytes for static tables.
[[nodiscard]] AlVal xa_air_rt_w1d_u32s_to_le_rev(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto w = al_head(xs);
    const auto b0 = (w & int64_t{255});
    const auto b1 = (al_shr(w, int64_t{8}) & int64_t{255});
    const auto b2 = (al_shr(w, int64_t{16}) & int64_t{255});
    const auto b3 = (al_shr(w, int64_t{24}) & int64_t{255});
    return xa_air_rt_w1d_u32s_to_le_rev(
      al_tail(xs),
      al_cons(b3, al_cons(b2, al_cons(b1, al_cons(b0, acc))))
    );
  }
}

/// Serializes a list of 32-bit unsigned constants (SHA-256 H0 and K) to little-endian raw data bytes.
[[nodiscard]] AlVal xa_air_rt_w1d_u32s_to_le(auto xs) {
  return al_reverse(xa_air_rt_w1d_u32s_to_le_rev(xs, nullptr));
}

/// Single bit-loop computing one entry of the Castagnoli CRC32C (0x82F63B78) lookup table.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_crc32c_bits(auto c, auto k) {
  if (k <= int64_t{0}) {
    return c;
  } else {
    return xa_air_rt_w1d_crc32c_bits(
      al_if(((c & int64_t{1}) == int64_t{1}), [&]() { return (al_shr(c, int64_t{1}) ^ int64_t{2197175160LL}); }, [&]() { return al_shr(c, int64_t{1}); }),
      al_fx_sub(k, int64_t{1})
    );
  }
}

/// Builds the base 256-entry Castagnoli CRC32C table T0 in a fresh mutable i64-vec.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_crc32c_t0(auto i, auto v) {
  if (i >= int64_t{256}) {
    return v;
  } else {
    return xa_air_rt_w1d_crc32c_t0(
      al_fx_add(i, int64_t{1}),
      al_vec_set(v, i, xa_air_rt_w1d_crc32c_bits(i, int64_t{8}))
    );
  }
}

/// Derives slicing-by-8 table T_k from T0 and T_{k-1}.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_crc32c_next(auto t0, auto prev, auto i, auto out) {
  if (i >= int64_t{256}) {
    return out;
  } else {
    const auto p = al_vec_ref(prev, i);
    const auto nx = (al_vec_ref(t0, (p & int64_t{255})) ^ al_shr(p, int64_t{8}));
    return xa_air_rt_w1d_crc32c_next(t0, prev, al_fx_add(i, int64_t{1}), al_vec_set(out, i, nx));
  }
}

/// Appends 256 u32 entries of one CRC32C table in little-endian order onto reversed byte list acc.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_crc32c_ser(auto tbl, auto i, auto acc) {
  if (i >= int64_t{256}) {
    return acc;
  } else {
    const auto w = al_vec_ref(tbl, i);
    const auto b0 = (w & int64_t{255});
    const auto b1 = (al_shr(w, int64_t{8}) & int64_t{255});
    const auto b2 = (al_shr(w, int64_t{16}) & int64_t{255});
    const auto b3 = (al_shr(w, int64_t{24}) & int64_t{255});
    return xa_air_rt_w1d_crc32c_ser(
      tbl,
      al_fx_add(i, int64_t{1}),
      al_cons(b3, al_cons(b2, al_cons(b1, al_cons(b0, acc))))
    );
  }
}

/// Builds all 8 slicing-by-8 Castagnoli CRC32C tables (T0..T7, 8192 bytes) for static .rodata.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_crc32c_s8_loop(auto t0, auto cur, auto k, auto acc) {
  const auto acc1 = xa_air_rt_w1d_crc32c_ser(cur, int64_t{0}, acc);
  if (k >= int64_t{7}) {
    return al_reverse(acc1);
  } else {
    const auto nxt = xa_air_rt_w1d_crc32c_next(
      t0,
      cur,
      int64_t{0},
      al_i64_vec_make(int64_t{256}, int64_t{0})
    );
    return xa_air_rt_w1d_crc32c_s8_loop(t0, nxt, al_fx_add(k, int64_t{1}), acc1);
  }
}

/// Returns the 8192-byte little-endian slicing-by-8 Castagnoli CRC32C table (T0..T7).
[[nodiscard]] AlVal xa_air_rt_w1d_crc32c_s8_bytes() {
  const auto t0 = xa_air_rt_w1d_crc32c_t0(int64_t{0}, al_i64_vec_make(int64_t{256}, int64_t{0}));
  return xa_air_rt_w1d_crc32c_s8_loop(t0, t0, int64_t{0}, nullptr);
}

/// Builds one 8-byte row of rt_d_mask8_idx for 8-bit mask m: set bit positions 0..7 packed first, padded with 0.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_mask8_row(auto m, auto bit, auto cnt, auto acc) {
  if (bit >= int64_t{8}) {
    return xa_air_rt_w1d_mask8_pad(cnt, acc);
  } else if (!((al_shr(m, bit) & int64_t{1}) == int64_t{0})) {
    return xa_air_rt_w1d_mask8_row(
      m,
      al_fx_add(bit, int64_t{1}),
      al_fx_add(cnt, int64_t{1}),
      al_cons(bit, acc)
    );
  } else {
    return xa_air_rt_w1d_mask8_row(m, al_fx_add(bit, int64_t{1}), cnt, acc);
  }
}

/// Pads a reversed mask8 row to 8 bytes with trailing 0s.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_mask8_pad(auto cnt, auto acc) {
  if (cnt >= int64_t{8}) {
    return acc;
  } else {
    return xa_air_rt_w1d_mask8_pad(al_fx_add(cnt, int64_t{1}), al_cons(int64_t{0}, acc));
  }
}

/// Builds the 2048-byte static LUT rt_d_mask8_idx (256 x 8 bytes) for branchless AVX2 mask unpacking.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_mask8_bytes_loop(auto m, auto acc) {
  if (m >= int64_t{256}) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_w1d_mask8_bytes_loop(
      al_fx_add(m, int64_t{1}),
      xa_air_rt_w1d_mask8_row(m, int64_t{0}, int64_t{0}, acc)
    );
  }
}

/// Returns the 2048-byte static LUT rt_d_mask8_idx mapping each 8-bit mask to 8 packed lane indices.
[[nodiscard]] AlVal xa_air_rt_w1d_mask8_bytes() {
  return xa_air_rt_w1d_mask8_bytes_loop(int64_t{0}, nullptr);
}

/// Tail-recursively zero-extends 32-bit constants to 64-bit little-endian bytes in reverse order.
[[nodiscard]] AlVal xa_air_rt_w1d_u32s_to_u64_le_rev(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto w = al_head(xs);
    const auto b0 = (w & int64_t{255});
    const auto b1 = (al_shr(w, int64_t{8}) & int64_t{255});
    const auto b2 = (al_shr(w, int64_t{16}) & int64_t{255});
    const auto b3 = (al_shr(w, int64_t{24}) & int64_t{255});
    return xa_air_rt_w1d_u32s_to_u64_le_rev(
      al_tail(xs),
      al_cons(int64_t{0}, al_cons(int64_t{0}, al_cons(int64_t{0}, al_cons(int64_t{0}, al_cons(b3, al_cons(b2, al_cons(b1, al_cons(b0, acc))))))))
    );
  }
}

/// Zero-extends SHA-256 round constants to 64-bit little-endian slots for unextended i64 loads.
[[nodiscard]] AlVal xa_air_rt_w1d_u32s_to_u64_le(auto xs) {
  return al_reverse(xa_air_rt_w1d_u32s_to_u64_le_rev(xs, nullptr));
}

/// Generates one unrolled Alien-S v2 SHA-256 compression round, reading bswapped input pairs
/// for rounds 0..15 or expanding the message schedule W[t] on the fly for rounds 16..63.
[[nodiscard]] AlVal xa_air_rt_w1d_sha_round_form(auto idx, auto is_sched, auto stvars) {
  const auto va = al_nth(int64_t{0}, stvars);
  const auto vb = al_nth(int64_t{1}, stvars);
  const auto vc = al_nth(int64_t{2}, stvars);
  const auto vd = al_nth(int64_t{3}, stvars);
  const auto ve = al_nth(int64_t{4}, stvars);
  const auto vf = al_nth(int64_t{5}, stvars);
  const auto vg = al_nth(int64_t{6}, stvars);
  const auto vh = al_nth(int64_t{7}, stvars);
  const auto koff = (idx * int64_t{8});
  const auto wbind = [&]() -> AlVal {
    if (al_truthy(is_sched)) {
      const auto m15 = (int64_t{-60} + (idx * int64_t{4}));
      const auto m2 = (int64_t{-8} + (idx * int64_t{4}));
      const auto m16 = (int64_t{-64} + (idx * int64_t{4}));
      const auto m7 = (int64_t{-28} + (idx * int64_t{4}));
      return al_list(
        al_list(
          al_sym("x15"),
          al_sym("i64"),
          al_list(
            al_sym("zext"),
            al_sym("i64"),
            al_list(al_sym("load"), al_sym("i32"), al_sym("wp"), m15)
          )
        ),
        al_list(
          al_sym("x2"),
          al_sym("i64"),
          al_list(
            al_sym("zext"),
            al_sym("i64"),
            al_list(al_sym("load"), al_sym("i32"), al_sym("wp"), m2)
          )
        ),
        al_list(
          al_sym("w0"),
          al_sym("i64"),
          al_list(
            al_sym("+"),
            al_list(
              al_sym("zext"),
              al_sym("i64"),
              al_list(al_sym("load"), al_sym("i32"), al_sym("wp"), m16)
            ),
            al_list(
              al_sym("xor"),
              al_list(al_sym("rotr32"), al_sym("x15"), int64_t{7}),
              al_list(al_sym("rotr32"), al_sym("x15"), int64_t{18}),
              al_list(al_sym("shr"), al_sym("x15"), int64_t{3})
            ),
            al_list(
              al_sym("zext"),
              al_sym("i64"),
              al_list(al_sym("load"), al_sym("i32"), al_sym("wp"), m7)
            ),
            al_list(
              al_sym("xor"),
              al_list(al_sym("rotr32"), al_sym("x2"), int64_t{17}),
              al_list(al_sym("rotr32"), al_sym("x2"), int64_t{19}),
              al_list(al_sym("shr"), al_sym("x2"), int64_t{10})
            )
          )
        ),
        al_list(
          al_sym("t1"),
          al_sym("i64"),
          al_list(
            al_sym("+"),
            vh,
            al_list(
              al_sym("xor"),
              al_list(al_sym("rotr32"), ve, int64_t{6}),
              al_list(al_sym("rotr32"), ve, int64_t{11}),
              al_list(al_sym("rotr32"), ve, int64_t{25})
            )
          )
        )
      );
    } else {
      const auto wexpr = [&]() -> AlVal {
        if (al_equal(idx, int64_t{0})) {
          return sexp(al_sym("shr"), al_sym("q01"), int64_t{32});
        } else if (al_equal(idx, int64_t{1})) {
          return al_sym("q01");
        } else if (al_equal(idx, int64_t{2})) {
          return sexp(al_sym("shr"), al_sym("q23"), int64_t{32});
        } else {
          return al_sym("q23");
        }
      }();
      return al_list(
        al_list(al_sym("w0"), al_sym("i64"), wexpr),
        al_list(
          al_sym("t1"),
          al_sym("i64"),
          al_list(
            al_sym("+"),
            vh,
            al_list(
              al_sym("xor"),
              al_list(al_sym("rotr32"), ve, int64_t{6}),
              al_list(al_sym("rotr32"), ve, int64_t{11}),
              al_list(al_sym("rotr32"), ve, int64_t{25})
            )
          )
        )
      );
    }
  }();
  return al_list(
    al_sym("let*"),
    wbind,
    al_list(
      al_sym("store"),
      al_sym("i32"),
      al_sym("wp"),
      (idx * int64_t{4}),
      sexp(al_sym("trunc"), al_sym("i32"), al_sym("w0"))
    ),
    al_list(
      al_sym("set!"),
      al_sym("t1"),
      al_list(
        al_sym("+"),
        al_sym("t1"),
        al_list(al_sym("xor"), vg, al_list(al_sym("and"), ve, al_list(al_sym("xor"), vf, vg)))
      )
    ),
    al_list(
      al_sym("set!"),
      al_sym("t1"),
      al_list(
        al_sym("+"),
        al_sym("t1"),
        al_list(al_sym("load"), al_sym("i64"), al_sym("kptr"), koff),
        al_sym("w0")
      )
    ),
    al_list(al_sym("set!"), vd, al_list(al_sym("+"), vd, al_sym("t1"))),
    al_list(
      al_sym("set!"),
      al_sym("t1"),
      al_list(
        al_sym("+"),
        al_sym("t1"),
        al_list(
          al_sym("xor"),
          al_list(al_sym("rotr32"), va, int64_t{2}),
          al_list(al_sym("rotr32"), va, int64_t{13}),
          al_list(al_sym("rotr32"), va, int64_t{22})
        )
      )
    ),
    al_list(
      al_sym("set!"),
      vh,
      al_list(
        al_sym("+"),
        al_sym("t1"),
        al_list(
          al_sym("or"),
          al_list(al_sym("and"), va, vb),
          al_list(al_sym("and"), vc, al_list(al_sym("or"), va, vb))
        )
      )
    )
  );
}

/// Emits consecutive unrolled SHA-256 round forms while rotating the 8 state variable names each step.
[[nodiscard]] AlVal xa_air_rt_w1d_sha_rounds_loop(auto idx, auto n, auto is_sched, auto stvars, auto acc) {
  if (idx >= n) {
    return al_reverse(acc);
  } else {
    const auto frm = xa_air_rt_w1d_sha_round_form(idx, is_sched, stvars);
    const auto nst = al_list(
      al_nth(int64_t{7}, stvars),
      al_nth(int64_t{0}, stvars),
      al_nth(int64_t{1}, stvars),
      al_nth(int64_t{2}, stvars),
      al_nth(int64_t{3}, stvars),
      al_nth(int64_t{4}, stvars),
      al_nth(int64_t{5}, stvars),
      al_nth(int64_t{6}, stvars)
    );
    return xa_air_rt_w1d_sha_rounds_loop((idx + int64_t{1}), n, is_sched, nst, al_cons(frm, acc));
  }
}

/// Constructs the noguard multi-block rt_w1d_sha256_blocks_scalar(st, blk, nblks) routine with 8x-unrolled
/// 64-round compression over a stack-allocated 264-byte message schedule scratch buffer wiped once on exit.
[[nodiscard]] AlVal xa_air_rt_w1d_sha256_block_routine() {
  const auto stvars = sexp(
    al_sym("a"),
    al_sym("b"),
    al_sym("c"),
    al_sym("d"),
    al_sym("e"),
    al_sym("f"),
    al_sym("g"),
    al_sym("h")
  );
  const auto stvars4 = sexp(
    al_sym("e"),
    al_sym("f"),
    al_sym("g"),
    al_sym("h"),
    al_sym("a"),
    al_sym("b"),
    al_sym("c"),
    al_sym("d")
  );
  const auto r0_3 = xa_air_rt_w1d_sha_rounds_loop(int64_t{0}, int64_t{4}, nullptr, stvars, nullptr);
  const auto r4_7 = xa_air_rt_w1d_sha_rounds_loop(int64_t{0}, int64_t{4}, nullptr, stvars4, nullptr);
  const auto r_sched8 = xa_air_rt_w1d_sha_rounds_loop(int64_t{0}, int64_t{8}, true, stvars, nullptr);
  return al_list(
    al_sym("routine"),
    "rt_w1d_sha256_blocks_scalar",
    sexp(
      sexp(al_sym("st"), al_sym("ptr")),
      sexp(al_sym("blk"), al_sym("i64")),
      sexp(al_sym("nblks"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(al_sym("if"), sexp(al_sym("<="), al_sym("nblks"), int64_t{0}), sexp(al_sym("ret"))),
    al_list(
      al_sym("let"),
      sexp(
        sexp(al_sym("wbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{264})),
        sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("blk"))),
        sexp(al_sym("nrem"), al_sym("i64"), al_sym("nblks"))
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("wbuf"),
        int64_t{256},
        sexp(al_sym("ptr->i64"), al_sym("st"))
      ),
      al_list(
        al_sym("while"),
        sexp(al_sym(">"), al_sym("nrem"), int64_t{0}),
        al_list(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("stp0"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("wbuf"), int64_t{256})
              )
            ),
            sexp(
              al_sym("kptr"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_sha_k64")))
            ),
            sexp(al_sym("wp"), al_sym("ptr"), al_sym("wbuf")),
            sexp(
              al_sym("a"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("stp0"), int64_t{0})
              )
            ),
            sexp(
              al_sym("b"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("stp0"), int64_t{4})
              )
            ),
            sexp(
              al_sym("c"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("stp0"), int64_t{8})
              )
            ),
            sexp(
              al_sym("d"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("stp0"), int64_t{12})
              )
            ),
            sexp(
              al_sym("e"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("stp0"), int64_t{16})
              )
            ),
            sexp(
              al_sym("f"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("stp0"), int64_t{20})
              )
            ),
            sexp(
              al_sym("g"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("stp0"), int64_t{24})
              )
            ),
            sexp(
              al_sym("h"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("stp0"), int64_t{28})
              )
            ),
            sexp(al_sym("rem"), al_sym("i64"), int64_t{2})
          ),
          al_list(
            al_sym("progn"),
            al_list(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
              al_list(
                al_sym("progn"),
                al_cons(al_sym("let"), al_cons(sexp(
                  sexp(
                    al_sym("q01"),
                    al_sym("i64"),
                    sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{0}))
                  ),
                  sexp(
                    al_sym("q23"),
                    al_sym("i64"),
                    sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{8}))
                  )
                ), r0_3)),
                sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("ptr+"), al_sym("wp"), int64_t{16})),
                sexp(al_sym("set!"), al_sym("kptr"), sexp(al_sym("ptr+"), al_sym("kptr"), int64_t{32})),
                al_cons(al_sym("let"), al_cons(sexp(
                  sexp(
                    al_sym("q01"),
                    al_sym("i64"),
                    sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{16}))
                  ),
                  sexp(
                    al_sym("q23"),
                    al_sym("i64"),
                    sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{24}))
                  )
                ), r4_7)),
                sexp(al_sym("set!"), al_sym("bp"), sexp(al_sym("ptr+"), al_sym("bp"), int64_t{32})),
                sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("ptr+"), al_sym("wp"), int64_t{16})),
                sexp(al_sym("set!"), al_sym("kptr"), sexp(al_sym("ptr+"), al_sym("kptr"), int64_t{32})),
                sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{1}))
              )
            ),
            sexp(al_sym("set!"), al_sym("rem"), int64_t{6}),
            al_list(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
              al_cons(al_sym("progn"), al_append(r_sched8, al_list(
                sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("ptr+"), al_sym("wp"), int64_t{32})),
                sexp(al_sym("set!"), al_sym("kptr"), sexp(al_sym("ptr+"), al_sym("kptr"), int64_t{64})),
                sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{1}))
              )))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("stp"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("wbuf"), int64_t{256})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("stp"),
                int64_t{0},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), al_sym("stp"), int64_t{0})
                    ),
                    al_sym("a")
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("stp"),
                int64_t{4},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), al_sym("stp"), int64_t{4})
                    ),
                    al_sym("b")
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("stp"),
                int64_t{8},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), al_sym("stp"), int64_t{8})
                    ),
                    al_sym("c")
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("stp"),
                int64_t{12},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), al_sym("stp"), int64_t{12})
                    ),
                    al_sym("d")
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("stp"),
                int64_t{16},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), al_sym("stp"), int64_t{16})
                    ),
                    al_sym("e")
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("stp"),
                int64_t{20},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), al_sym("stp"), int64_t{20})
                    ),
                    al_sym("f")
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("stp"),
                int64_t{24},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), al_sym("stp"), int64_t{24})
                    ),
                    al_sym("g")
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("stp"),
                int64_t{28},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), al_sym("stp"), int64_t{28})
                    ),
                    al_sym("h")
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("nrem"), sexp(al_sym("-"), al_sym("nrem"), int64_t{1}))
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wbase"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("wbuf"))),
          sexp(al_sym("wi"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("wi"), int64_t{264}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wbase"), al_sym("wi"))),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("wi"), sexp(al_sym("+"), al_sym("wi"), int64_t{8}))
        )
      ),
      sexp(al_sym("fence"))
    )
  );
}

/// Stage-0 tail-recursive membership test used when constructing static 256-byte lookup tables.
[[nodiscard]] AlVal xa_air_rt_w1d_in_list_p(auto x, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(x, al_head(xs))) {
    return true;
  } else {
    return xa_air_rt_w1d_in_list_p(x, al_tail(xs));
  }
}

/// Builds a 256-byte 0/1 classification LUT (whitespace or S-exp delimiters) in reverse countdown order.
[[nodiscard]] AlVal xa_air_rt_w1d_lut256_rev(auto i, auto vals, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    const auto v = (al_truthy(xa_air_rt_w1d_in_list_p(i, vals)) ? int64_t{1} : int64_t{0});
    return xa_air_rt_w1d_lut256_rev((i - int64_t{1}), vals, al_cons(v, acc));
  }
}

/// Builds 32-byte splat rows (one per byte value, in the order of the reversed list `rvals`) for the AVX2 byte
/// classifiers (rt_w1x_skip_ws_avx / rt_w1x_scan_atom_avx).
[[nodiscard]] AlVal xa_air_rt_w1d_splats32_rev(auto rvals, auto acc) {
  if (al_is_null(rvals)) {
    return acc;
  } else {
    return xa_air_rt_w1d_splats32_rev(
      al_tail(rvals),
      xa_air_rt_w1d_rep_rev(al_head(rvals), int64_t{32}, acc)
    );
  }
}

/// Builds the little-endian u64 table hmask[k] = 2^32 - 2^k (bits k..31), k = 0..32: ANDing a byte-match bitmask of
/// an overlapping final block with hmask[k] drops its first k (already scanned) bytes with no variable shift.
[[nodiscard]] AlVal xa_air_rt_w1d_hmask_rev(auto k, auto acc) {
  if (k < int64_t{0}) {
    return acc;
  } else {
    const auto w = (int64_t{4294967296LL} - al_shl(int64_t{1}, k));
    const auto b0 = (w & int64_t{255});
    const auto b1 = (al_shr(w, int64_t{8}) & int64_t{255});
    const auto b2 = (al_shr(w, int64_t{16}) & int64_t{255});
    const auto b3 = (al_shr(w, int64_t{24}) & int64_t{255});
    return xa_air_rt_w1d_hmask_rev(
      (k - int64_t{1}),
      al_cons(b0, al_cons(b1, al_cons(b2, al_cons(b3, al_cons(int64_t{0}, al_cons(int64_t{0}, al_cons(int64_t{0}, al_cons(int64_t{0}, acc))))))))
    );
  }
}

/// Prepends n copies of byte b onto acc.
[[nodiscard]] AlVal xa_air_rt_w1d_rep_rev(auto b, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_air_rt_w1d_rep_rev(b, (n - int64_t{1}), al_cons(b, acc));
  }
}

/// Concatenates a list of routine-form lists in order; every shard aggregator uses it to splice its
/// per-part `def-` helpers back into one bundle `equal` to the original single quoted list.
[[nodiscard]] AlVal xa_air_rt_w1d_concat(auto parts) {
  return xa_air_rt_w1d_concat_rev(al_reverse(parts), nullptr);
}

/// Tail-recursive worker for xa-air-rt-w1d-concat: prepends each part, last to first, onto acc.
[[nodiscard]] AlVal xa_air_rt_w1d_concat_rev(auto rparts, auto acc) {
  if (al_is_null(rparts)) {
    return acc;
  } else {
    return xa_air_rt_w1d_concat_rev(al_tail(rparts), xa_append_fast(al_head(rparts), acc));
  }
}

/// Exports Wave 1 Data static (data ...) forms: canonical empty HAMT map, 256 single-byte strings,
/// SHA-256 H0/K tables, scanner LUTs, and data-structure error/formatting strings.
[[nodiscard]] AlVal xa_air_rt_w1d_data() {
  const auto empty_map_raw = al_list(
    al_sym("data"),
    "rt_d_empty_map_raw",
    "raw",
    al_list(
      int64_t{168},
      int64_t{24},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{7},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0}
    )
  );
  const auto byte_strs = al_list(
    al_sym("data"),
    "rt_d_byte_strs",
    "raw",
    xa_air_rt_w1d_byte_strs_rev(int64_t{255}, nullptr)
  );
  const auto sha_h0 = al_list(
    al_sym("data"),
    "rt_d_sha_h0",
    "raw",
    xa_air_rt_w1d_u32s_to_le(
      al_list(
        int64_t{1779033703},
        int64_t{3144134277LL},
        int64_t{1013904242},
        int64_t{2773480762LL},
        int64_t{1359893119},
        int64_t{2600822924LL},
        int64_t{528734635},
        int64_t{1541459225}
      )
    )
  );
  const auto sha_k = al_list(
    al_sym("data"),
    "rt_d_sha_k",
    "raw",
    xa_air_rt_w1d_u32s_to_le(
      al_list(
        int64_t{1116352408},
        int64_t{1899447441},
        int64_t{3049323471LL},
        int64_t{3921009573LL},
        int64_t{961987163},
        int64_t{1508970993},
        int64_t{2453635748LL},
        int64_t{2870763221LL},
        int64_t{3624381080LL},
        int64_t{310598401},
        int64_t{607225278},
        int64_t{1426881987},
        int64_t{1925078388},
        int64_t{2162078206LL},
        int64_t{2614888103LL},
        int64_t{3248222580LL},
        int64_t{3835390401LL},
        int64_t{4022224774LL},
        int64_t{264347078},
        int64_t{604807628},
        int64_t{770255983},
        int64_t{1249150122},
        int64_t{1555081692},
        int64_t{1996064986},
        int64_t{2554220882LL},
        int64_t{2821834349LL},
        int64_t{2952996808LL},
        int64_t{3210313671LL},
        int64_t{3336571891LL},
        int64_t{3584528711LL},
        int64_t{113926993},
        int64_t{338241895},
        int64_t{666307205},
        int64_t{773529912},
        int64_t{1294757372},
        int64_t{1396182291},
        int64_t{1695183700},
        int64_t{1986661051},
        int64_t{2177026350LL},
        int64_t{2456956037LL},
        int64_t{2730485921LL},
        int64_t{2820302411LL},
        int64_t{3259730800LL},
        int64_t{3345764771LL},
        int64_t{3516065817LL},
        int64_t{3600352804LL},
        int64_t{4094571909LL},
        int64_t{275423344},
        int64_t{430227734},
        int64_t{506948616},
        int64_t{659060556},
        int64_t{883997877},
        int64_t{958139571},
        int64_t{1322822218},
        int64_t{1537002063},
        int64_t{1747873779},
        int64_t{1955562222},
        int64_t{2024104815},
        int64_t{2227730452LL},
        int64_t{2361852424LL},
        int64_t{2428436474LL},
        int64_t{2756734187LL},
        int64_t{3204031479LL},
        int64_t{3329325298LL}
      )
    )
  );
  const auto sha_k64 = al_list(
    al_sym("data"),
    "rt_d_sha_k64",
    "raw",
    xa_air_rt_w1d_u32s_to_u64_le(
      al_list(
        int64_t{1116352408},
        int64_t{1899447441},
        int64_t{3049323471LL},
        int64_t{3921009573LL},
        int64_t{961987163},
        int64_t{1508970993},
        int64_t{2453635748LL},
        int64_t{2870763221LL},
        int64_t{3624381080LL},
        int64_t{310598401},
        int64_t{607225278},
        int64_t{1426881987},
        int64_t{1925078388},
        int64_t{2162078206LL},
        int64_t{2614888103LL},
        int64_t{3248222580LL},
        int64_t{3835390401LL},
        int64_t{4022224774LL},
        int64_t{264347078},
        int64_t{604807628},
        int64_t{770255983},
        int64_t{1249150122},
        int64_t{1555081692},
        int64_t{1996064986},
        int64_t{2554220882LL},
        int64_t{2821834349LL},
        int64_t{2952996808LL},
        int64_t{3210313671LL},
        int64_t{3336571891LL},
        int64_t{3584528711LL},
        int64_t{113926993},
        int64_t{338241895},
        int64_t{666307205},
        int64_t{773529912},
        int64_t{1294757372},
        int64_t{1396182291},
        int64_t{1695183700},
        int64_t{1986661051},
        int64_t{2177026350LL},
        int64_t{2456956037LL},
        int64_t{2730485921LL},
        int64_t{2820302411LL},
        int64_t{3259730800LL},
        int64_t{3345764771LL},
        int64_t{3516065817LL},
        int64_t{3600352804LL},
        int64_t{4094571909LL},
        int64_t{275423344},
        int64_t{430227734},
        int64_t{506948616},
        int64_t{659060556},
        int64_t{883997877},
        int64_t{958139571},
        int64_t{1322822218},
        int64_t{1537002063},
        int64_t{1747873779},
        int64_t{1955562222},
        int64_t{2024104815},
        int64_t{2227730452LL},
        int64_t{2361852424LL},
        int64_t{2428436474LL},
        int64_t{2756734187LL},
        int64_t{3204031479LL},
        int64_t{3329325298LL}
      )
    )
  );
  const auto lut_ws = al_list(
    al_sym("data"),
    "rt_d_lut_ws",
    "raw",
    xa_air_rt_w1d_lut256_rev(
      int64_t{255},
      al_list(int64_t{9}, int64_t{10}, int64_t{13}, int64_t{32}),
      nullptr
    )
  );
  const auto lut_delim = al_list(
    al_sym("data"),
    "rt_d_lut_delim",
    "raw",
    xa_air_rt_w1d_lut256_rev(
      int64_t{255},
      al_list(
        int64_t{9},
        int64_t{10},
        int64_t{13},
        int64_t{32},
        int64_t{34},
        int64_t{39},
        int64_t{40},
        int64_t{41},
        int64_t{44},
        int64_t{59},
        int64_t{96}
      ),
      nullptr
    )
  );
  const auto simd_ws = al_list(
    al_sym("data"),
    "rt_d_simd_ws",
    "raw",
    xa_air_rt_w1d_splats32_rev(
      al_reverse(al_list(int64_t{9}, int64_t{10}, int64_t{13}, int64_t{32})),
      nullptr
    )
  );
  const auto simd_hmask = al_list(
    al_sym("data"),
    "rt_d_simd_hmask",
    "raw",
    xa_air_rt_w1d_hmask_rev(int64_t{32}, nullptr)
  );
  const auto simd_atom_k = al_list(
    al_sym("data"),
    "rt_d_simd_atom_k",
    "raw",
    xa_air_rt_w1d_splats32_rev(
      al_reverse(al_list(int64_t{211}, int64_t{59}, int64_t{96})),
      nullptr
    )
  );
  const auto bit32 = al_list(
    al_sym("data"),
    "rt_d_bit32",
    "raw",
    xa_air_rt_w1d_u32s_to_le(
      al_list(
        int64_t{1},
        int64_t{2},
        int64_t{4},
        int64_t{8},
        int64_t{16},
        int64_t{32},
        int64_t{64},
        int64_t{128},
        int64_t{256},
        int64_t{512},
        int64_t{1024},
        int64_t{2048},
        int64_t{4096},
        int64_t{8192},
        int64_t{16384},
        int64_t{32768},
        int64_t{65536},
        int64_t{131072},
        int64_t{262144},
        int64_t{524288},
        int64_t{1048576},
        int64_t{2097152},
        int64_t{4194304},
        int64_t{8388608},
        int64_t{16777216},
        int64_t{33554432},
        int64_t{67108864},
        int64_t{134217728},
        int64_t{268435456},
        int64_t{536870912},
        int64_t{1073741824},
        int64_t{2147483648LL}
      )
    )
  );
  const auto hmac_consts = al_list(
    al_sym("data"),
    "rt_d_hmac_consts",
    "raw",
    al_list(
      int64_t{54},
      int64_t{54},
      int64_t{54},
      int64_t{54},
      int64_t{54},
      int64_t{54},
      int64_t{54},
      int64_t{54},
      int64_t{54},
      int64_t{54},
      int64_t{54},
      int64_t{54},
      int64_t{54},
      int64_t{54},
      int64_t{54},
      int64_t{54},
      int64_t{92},
      int64_t{92},
      int64_t{92},
      int64_t{92},
      int64_t{92},
      int64_t{92},
      int64_t{92},
      int64_t{92},
      int64_t{92},
      int64_t{92},
      int64_t{92},
      int64_t{92},
      int64_t{92},
      int64_t{92},
      int64_t{92},
      int64_t{92},
      int64_t{128},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{3},
      int64_t{0}
    )
  );
  const auto crc32c_s8 = al_list(al_sym("data"), "rt_d_crc32c_s8", "raw", xa_air_rt_w1d_crc32c_s8_bytes());
  const auto mask8_idx = al_list(al_sym("data"), "rt_d_mask8_idx", "raw", xa_air_rt_w1d_mask8_bytes());
  const auto strs = sexp(
    sexp(al_sym("data"), "rt_d_msg_not_map", "string", "Expected map\n"),
    sexp(al_sym("data"), "rt_d_msg_not_slice", "string", "Expected slice\n"),
    sexp(al_sym("data"), "rt_d_msg_depth", "string", "Maximum recursion depth exceeded\n"),
    sexp(
      al_sym("data"),
      "rt_d_msg_i32_rng",
      "string",
      "i32 element out of range (expected -2147483648..2147483647)\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_u8_rng",
      "string",
      "u8 element out of range (expected 0..255)\n"
    ),
    sexp(al_sym("data"), "rt_d_msg_f32add_len", "string", "f32-vec-add length mismatch\n"),
    sexp(al_sym("data"), "rt_d_msg_i32add_len", "string", "i32-vec-add length mismatch\n"),
    sexp(al_sym("data"), "rt_d_msg_nul", "string", "Path contains interior NUL byte\n"),
    sexp(
      al_sym("data"),
      "rt_d_msg_map_odd",
      "string",
      "map expects even number of key/value arguments\n"
    ),
    sexp(al_sym("data"), "rt_d_fmt_map_pfx", "string", "#<map:"),
    sexp(al_sym("data"), "rt_d_fmt_pid_pfx", "string", "#<pid:"),
    sexp(al_sym("data"), "rt_d_fmt_fut", "string", "#<future>"),
    sexp(al_sym("data"), "rt_d_fmt_f64v_pfx", "string", "#<f64-vec:"),
    sexp(al_sym("data"), "rt_d_fmt_i64v_pfx", "string", "#<i64-vec:"),
    sexp(al_sym("data"), "rt_d_fmt_f32v_pfx", "string", "#<f32-vec:"),
    sexp(al_sym("data"), "rt_d_fmt_i32v_pfx", "string", "#<i32-vec:"),
    sexp(al_sym("data"), "rt_d_fmt_u8v_pfx", "string", "#<u8-vec:"),
    sexp(al_sym("data"), "rt_d_fmt_eb_pfx", "string", "#<ext-bytes len="),
    sexp(al_sym("data"), "rt_d_fmt_mb", "string", "#<mut-bytes>"),
    sexp(al_sym("data"), "rt_d_msg_eb_nothash", "string", "ext-bytes: not-hashable\n"),
    sexp(al_sym("data"), "rt_d_ef_strbuf", "string", "strbuf: expected builder, got "),
    sexp(al_sym("data"), "rt_d_fmt_gt", "string", ">"),
    sexp(al_sym("data"), "rt_d_fmt_squote", "string", "'"),
    sexp(al_sym("data"), "rt_d_fmt_dotch", "string", "."),
    sexp(al_sym("data"), "rt_d_fmt_bar", "string", "|"),
    sexp(al_sym("data"), "rt_d_fmt_esc_nl", "string", "\\n"),
    sexp(al_sym("data"), "rt_d_fmt_esc_tab", "string", "\\t"),
    sexp(al_sym("data"), "rt_d_fmt_esc_cr", "string", "\\r"),
    sexp(al_sym("data"), "rt_d_w1d_io", "string", "File I/O error\n")
  );
  return al_cons(empty_map_raw, al_cons(byte_strs, al_cons(sha_h0, al_cons(sha_k, al_cons(sha_k64, al_cons(lut_ws, al_cons(lut_delim, al_cons(simd_ws, al_cons(simd_hmask, al_cons(simd_atom_k, al_cons(bit32, al_cons(hmac_consts, al_cons(crc32c_s8, al_cons(mask8_idx, xa_append_fast(
    strs,
    xa_append_fast(
      xa_air_rt_w1d_html_data(),
      xa_append_fast(
        xa_air_rt_w1d_aead_data(),
        xa_append_fast(
          xa_air_rt_w1d_blake2b_data(),
          xa_append_fast(
            xa_air_rt_w1d_sha1_data(),
            xa_append_fast(
              xa_air_rt_w1d_hmac_data(),
              xa_append_fast(xa_air_rt_w1d_modexp_data(), xa_air_rt_w1d_siv_data())
            )
          )
        )
      )
    )
  )))))))))))))));
}

/// Part 1 of the Group A helper routine bundle assembled by xa-air-rt-w1d-helper-routines:
/// `rt_err_not_map` .. `rt_w1d_err_len_type_val` (28 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_helper_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_err_not_map",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_not_map"))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_not_slice",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_not_slice"))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_depth",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_depth"))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_i32_rng",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_i32_rng"))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_u8_rng",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_u8_rng"))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_vsz",
      sexp(sexp(al_sym("mx"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_restore_heap_regs"),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("mx"), int64_t{33554432}),
        sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_ef_vsz_33m"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("mx"), int64_t{134217724}),
        sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_ef_vsz_134m"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("mx"), int64_t{268435456}),
        sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_ef_vsz_268m"))
      ),
      sexp(al_sym("tailcall"), "rt_prim_oob")
    ),
    sexp(
      al_sym("routine"),
      "rt_err_not_f64",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noreturn")),
      sexp(
        al_sym("tailcall"),
        "rt_err_expects",
        sexp(al_sym("data"), "rt_d_ef_f64"),
        al_sym("w")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_err_not_i64v",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noreturn")),
      sexp(
        al_sym("tailcall"),
        "rt_err_expects",
        sexp(al_sym("data"), "rt_d_ef_i64v"),
        al_sym("w")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_err_not_f64v",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noreturn")),
      sexp(
        al_sym("tailcall"),
        "rt_err_expects",
        sexp(al_sym("data"), "rt_d_ef_f64v"),
        al_sym("w")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_err_not_f32v",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noreturn")),
      sexp(
        al_sym("tailcall"),
        "rt_err_expects",
        sexp(al_sym("data"), "rt_d_ef_f32v"),
        al_sym("w")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_err_not_i32v",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noreturn")),
      sexp(
        al_sym("tailcall"),
        "rt_err_expects",
        sexp(al_sym("data"), "rt_d_ef_i32v"),
        al_sym("w")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_err_not_u8v",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noreturn")),
      sexp(
        al_sym("tailcall"),
        "rt_err_expects",
        sexp(al_sym("data"), "rt_d_ef_u8v"),
        al_sym("w")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_err_f32add_len",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_f32add_len"))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_i32add_len",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_i32add_len"))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_nul",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_nul"))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_io",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1d_io"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_err_not_map_val",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_not_map"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_err_not_slice_val",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_not_slice"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_err_not_str_val",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_not_str"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_err_not_num_val",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_not_num"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_err_not_i64v_val",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_not_i64v", al_sym("w")),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_err_not_f64v_val",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_not_f64v", al_sym("w")),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_err_not_f32v_val",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_not_f32v", al_sym("w")),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_err_not_i32v_val",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_not_i32v", al_sym("w")),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_err_not_u8v_val",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_not_u8v", al_sym("w")),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_err_i32_rng_val",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_i32_rng"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_err_u8_rng_val",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_u8_rng"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_err_len_type_val",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_len_type", al_sym("v")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  );
}

/// Part 2 of the Group A helper routine bundle assembled by xa-air-rt-w1d-helper-routines:
/// `rt_w1d_err_expects_val` .. `rt_w1d_val_to_i32` (12 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_helper_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_err_expects_val",
      sexp(sexp(al_sym("pfx"), al_sym("val")), sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_expects", al_sym("pfx"), al_sym("w")),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_err_vsz_val",
      sexp(sexp(al_sym("mx"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_vsz", al_sym("mx")),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sb_charge",
      sexp(sexp(al_sym("cost"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{320})),
              int64_t{0}
            ),
            int64_t{2}
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("cur"), al_sym("cost")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
                  int64_t{0},
                  int64_t{-1}
                ),
                sexp(al_sym("call-void"), "rt_sandbox_fuel_err"),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
              int64_t{0},
              sexp(al_sym("-"), al_sym("cur"), al_sym("cost"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_in_nursery",
      sexp(sexp(al_sym("obj"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
          sexp(
            al_sym("lo"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("ns"), al_sym("ab")),
              al_sym("ab"),
              al_sym("ns")
            )
          ),
          sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u>="), al_sym("obj"), al_sym("lo")),
              sexp(al_sym("u<"), al_sym("obj"), al_sym("ne"))
            ),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_vec_writable",
      sexp(sexp(al_sym("obj"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
          sexp(
            al_sym("lo"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("ns"), al_sym("ab")),
              al_sym("ab"),
              al_sym("ns")
            )
          ),
          sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u>="), al_sym("obj"), al_sym("lo")),
            sexp(al_sym("u<"), al_sym("obj"), al_sym("ne"))
          ),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("ab"), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
              sexp(al_sym("!="), al_sym("sb"), int64_t{3})
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u>="), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-start"))),
              sexp(al_sym("u<"), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-bump")))
            ),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("obj"), int64_t{4095}), int64_t{16}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{4}), int64_t{0}),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("obj")),
                      int64_t{-8}
                    ),
                    int64_t{1}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("obj"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))
                      ),
                      int64_t{0}
                    ),
                    int64_t{0}
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_alloc_big2",
      sexp(sexp(al_sym("sign"), al_sym("i64")), sexp(al_sym("lo"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{32})),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{8240}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("sign")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, int64_t{2}),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("pp"),
          int64_t{24},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("lo"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("pp"),
          int64_t{28},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("shr"), al_sym("lo"), int64_t{32}))
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{6}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_u64_to_val",
      sexp(sexp(al_sym("u"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("shr"), al_sym("u"), int64_t{60}), int64_t{0}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("u"), int64_t{3}))
        )
      ),
      sexp(al_sym("tailcall"), "rt_w1d_alloc_big2", int64_t{1}, al_sym("u"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_i64_to_val",
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sx"), al_sym("i64"), sexp(al_sym("shl"), al_sym("x"), int64_t{3}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("sar"), al_sym("sx"), int64_t{3}), al_sym("x")),
          sexp(al_sym("ret"), sexp(al_sym("fix-word"), al_sym("sx")))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("x"), int64_t{0}),
        sexp(al_sym("tailcall"), "rt_w1d_alloc_big2", int64_t{1}, al_sym("x")),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_alloc_big2",
          int64_t{-1},
          sexp(al_sym("-"), int64_t{0}, al_sym("x"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_i128_to_val",
      sexp(sexp(al_sym("lo"), al_sym("i64")), sexp(al_sym("hi"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("hi"), sexp(al_sym("sar"), al_sym("lo"), int64_t{63})),
        sexp(al_sym("tailcall"), "rt_w1d_i64_to_val", al_sym("lo"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("sign"), al_sym("i64"), int64_t{1}),
          sexp(al_sym("mlo"), al_sym("i64"), al_sym("lo")),
          sexp(al_sym("mhi"), al_sym("i64"), al_sym("hi"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("hi"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("sign"), int64_t{-1}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("nlo"), al_sym("i64"), sexp(al_sym("xor"), al_sym("lo"), int64_t{-1})),
                sexp(al_sym("nhi"), al_sym("i64"), sexp(al_sym("xor"), al_sym("hi"), int64_t{-1}))
              ),
              sexp(al_sym("set!"), al_sym("mlo"), sexp(al_sym("+"), al_sym("nlo"), int64_t{1})),
              sexp(
                al_sym("set!"),
                al_sym("mhi"),
                sexp(
                  al_sym("+"),
                  al_sym("nhi"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("mlo"), al_sym("nlo")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("nl"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("mhi"), int64_t{0}),
                int64_t{2},
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("shr"), al_sym("mhi"), int64_t{32}), int64_t{0}),
                  int64_t{3},
                  int64_t{4}
                )
              )
            ),
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("+"), int64_t{24}, sexp(al_sym("*"), al_sym("nl"), int64_t{4}), int64_t{7}),
                int64_t{-8}
              )
            ),
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
            sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("pp"),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{48})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("sign")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("nl")),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("pp"),
            int64_t{24},
            sexp(al_sym("trunc"), al_sym("i32"), al_sym("mlo"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("pp"),
            int64_t{28},
            sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("shr"), al_sym("mlo"), int64_t{32}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("nl"), int64_t{2}),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("pp"),
              int64_t{32},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("mhi"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("nl"), int64_t{3}),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("pp"),
              int64_t{36},
              sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("shr"), al_sym("mhi"), int64_t{32}))
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{6}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_val_to_low_u64",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tg"), int64_t{6}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("op"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{6}))
            ),
            sexp(
              al_sym("sign"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
            ),
            sexp(
              al_sym("nl"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{16})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("nl"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("mag"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("op"), int64_t{24})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("nl"), int64_t{1}),
              sexp(
                al_sym("set!"),
                al_sym("mag"),
                sexp(
                  al_sym("or"),
                  al_sym("mag"),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), al_sym("op"), int64_t{28})
                    ),
                    int64_t{32}
                  )
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("sign"), int64_t{0}),
                sexp(al_sym("-"), int64_t{0}, al_sym("mag")),
                al_sym("mag")
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_val_to_i64_slow",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("lane"), al_sym("i64")), sexp(al_sym("ok"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_try_unbox_i64", al_sym("x")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(al_sym("ret"), al_sym("lane"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_val_to_i64",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_val_to_i64_slow",
          sexp(al_sym("i64->val"), al_sym("w"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_val_to_i32",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{6}),
              sexp(al_sym("call-void"), "rt_err_i32_rng"),
              sexp(al_sym("call-void"), "rt_err_not_num")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("v"), int64_t{-2147483648}),
              sexp(al_sym(">"), al_sym("v"), int64_t{2147483647})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_i32_rng"),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    )
  );
}

/// Part 3 of the Group A helper routine bundle assembled by xa-air-rt-w1d-helper-routines:
/// `rt_w1d_val_to_u8` .. `rt_w1d_f64_box` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_helper_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_val_to_u8",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{6}),
              sexp(al_sym("call-void"), "rt_err_u8_rng"),
              sexp(al_sym("call-void"), "rt_err_not_num")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("v"), int64_t{0}),
              sexp(al_sym(">"), al_sym("v"), int64_t{255})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_u8_rng"),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_big_to_f64",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("obj"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{6})
          ),
          sexp(
            al_sym("sign"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
          ),
          sexp(
            al_sym("nl"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("obj")),
              int64_t{16}
            )
          ),
          sexp(al_sym("lbase"), al_sym("i64"), sexp(al_sym("+"), al_sym("obj"), int64_t{24}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("nl"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("lbase")),
                  sexp(al_sym("*"), sexp(al_sym("-"), al_sym("nl"), int64_t{1}), int64_t{4})
                )
              ),
              int64_t{0}
            ),
            sexp(al_sym("break")),
            sexp(al_sym("set!"), al_sym("nl"), sexp(al_sym("-"), al_sym("nl"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("nl"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("zbits"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("sign"), int64_t{0}),
                  int64_t{-9223372036854775807LL-1},
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("bits->f64"), al_sym("zbits")))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("top_idx"), al_sym("i64"), sexp(al_sym("-"), al_sym("nl"), int64_t{1})),
            sexp(
              al_sym("l0"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("lbase")),
                  sexp(al_sym("*"), al_sym("top_idx"), int64_t{4})
                )
              )
            ),
            sexp(al_sym("hi64"), al_sym("i64"), sexp(al_sym("shl"), al_sym("l0"), int64_t{32})),
            sexp(al_sym("lo32"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("sticky"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("top_idx"), int64_t{1}),
            sexp(
              al_sym("set!"),
              al_sym("hi64"),
              sexp(
                al_sym("or"),
                al_sym("hi64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("lbase")),
                    sexp(al_sym("*"), sexp(al_sym("-"), al_sym("top_idx"), int64_t{1}), int64_t{4})
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("top_idx"), int64_t{2}),
            sexp(
              al_sym("set!"),
              al_sym("lo32"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("lbase")),
                  sexp(al_sym("*"), sexp(al_sym("-"), al_sym("top_idx"), int64_t{2}), int64_t{4})
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("si"), al_sym("i64"), sexp(al_sym("-"), al_sym("top_idx"), int64_t{2}))),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("si"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("-"), al_sym("si"), int64_t{1})),
              sexp(
                al_sym("set!"),
                al_sym("sticky"),
                sexp(
                  al_sym("or"),
                  al_sym("sticky"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("lbase")),
                      sexp(al_sym("*"), al_sym("si"), int64_t{4})
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("lz"), al_sym("i64"), sexp(al_sym("clz"), al_sym("hi64"))),
              sexp(
                al_sym("norm64"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("lz"), int64_t{0}),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), al_sym("hi64"), al_sym("lz")),
                    sexp(al_sym("shr"), al_sym("lo32"), sexp(al_sym("-"), int64_t{32}, al_sym("lz")))
                  ),
                  al_sym("hi64")
                )
              ),
              sexp(
                al_sym("rem_lo32"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("lz"), int64_t{0}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("shl"), al_sym("lo32"), al_sym("lz")),
                    int64_t{4294967295LL}
                  ),
                  al_sym("lo32")
                )
              ),
              sexp(
                al_sym("exp"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("top_idx"), int64_t{5}), int64_t{31}),
                  al_sym("lz")
                )
              ),
              sexp(al_sym("mant"), al_sym("i64"), sexp(al_sym("shr"), al_sym("norm64"), int64_t{11})),
              sexp(
                al_sym("rem11"),
                al_sym("i64"),
                sexp(al_sym("and"), al_sym("norm64"), int64_t{2047})
              ),
              sexp(al_sym("rnd"), al_sym("i64"), sexp(al_sym("shr"), al_sym("rem11"), int64_t{10})),
              sexp(
                al_sym("stk"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("and"), al_sym("rem11"), int64_t{1023}),
                  sexp(al_sym("or"), al_sym("rem_lo32"), al_sym("sticky"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rnd"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("stk"), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mant"), int64_t{1}), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("mant"), sexp(al_sym("+"), al_sym("mant"), int64_t{1})),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("mant"), int64_t{53}), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("mant"), sexp(al_sym("shr"), al_sym("mant"), int64_t{1})),
                      sexp(al_sym("set!"), al_sym("exp"), sexp(al_sym("+"), al_sym("exp"), int64_t{1}))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("bexp"), al_sym("i64"), sexp(al_sym("+"), al_sym("exp"), int64_t{1023})),
                sexp(
                  al_sym("fbits"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("bexp"), int64_t{2047}),
                    int64_t{9218868437227405312LL},
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("shl"), al_sym("bexp"), int64_t{52}),
                      sexp(al_sym("and"), al_sym("mant"), int64_t{4503599627370495LL})
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("sign"), int64_t{0}),
                sexp(
                  al_sym("set!"),
                  al_sym("fbits"),
                  sexp(al_sym("xor"), al_sym("fbits"), int64_t{-9223372036854775807LL-1})
                )
              ),
              sexp(al_sym("ret"), sexp(al_sym("bits->f64"), al_sym("fbits")))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_val_to_f64",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->f64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{216}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("load"),
                  al_sym("f64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{8}
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
          sexp(al_sym("tailcall"), "rt_w1d_big_to_f64", al_sym("x"))
        ),
        sexp(al_sym("call-void"), "rt_err_not_f64", al_sym("w")),
        sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_f64_box",
      sexp(sexp(al_sym("x"), al_sym("f64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_f64_box", al_sym("x"))
    )
  );
}

/// Part 4 of the Group A helper routine bundle assembled by xa-air-rt-w1d-helper-routines:
/// `rt_w1d_val_to_f32_bits` .. `rt_w1d_u64_to_str` (3 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_helper_part_04() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_val_to_f32_bits",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i32")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("v"), int64_t{0}),
              sexp(al_sym("ret"), sexp(al_sym("trunc"), al_sym("i32"), int64_t{0}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("neg"),
                  al_sym("i64"),
                  sexp(al_sym("if"), sexp(al_sym("<"), al_sym("v"), int64_t{0}), int64_t{1}, int64_t{0})
                ),
                sexp(
                  al_sym("mag"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                    sexp(al_sym("-"), int64_t{0}, al_sym("v")),
                    al_sym("v")
                  )
                ),
                sexp(al_sym("lz"), al_sym("i64"), sexp(al_sym("clz"), al_sym("mag"))),
                sexp(al_sym("norm64"), al_sym("i64"), sexp(al_sym("shl"), al_sym("mag"), al_sym("lz"))),
                sexp(al_sym("exp"), al_sym("i64"), sexp(al_sym("-"), int64_t{63}, al_sym("lz"))),
                sexp(al_sym("mant"), al_sym("i64"), sexp(al_sym("shr"), al_sym("norm64"), int64_t{40})),
                sexp(
                  al_sym("rem40"),
                  al_sym("i64"),
                  sexp(al_sym("and"), al_sym("norm64"), int64_t{1099511627775LL})
                ),
                sexp(al_sym("rnd"), al_sym("i64"), sexp(al_sym("shr"), al_sym("rem40"), int64_t{39})),
                sexp(
                  al_sym("stk"),
                  al_sym("i64"),
                  sexp(al_sym("and"), al_sym("rem40"), int64_t{549755813887LL})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("rnd"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("!="), al_sym("stk"), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mant"), int64_t{1}), int64_t{0})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("mant"), sexp(al_sym("+"), al_sym("mant"), int64_t{1})),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("mant"), int64_t{24}), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("mant"), sexp(al_sym("shr"), al_sym("mant"), int64_t{1})),
                        sexp(al_sym("set!"), al_sym("exp"), sexp(al_sym("+"), al_sym("exp"), int64_t{1}))
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("fbits"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("exp"), int64_t{127}), int64_t{23}),
                      sexp(al_sym("and"), al_sym("mant"), int64_t{8388607})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("fbits"),
                    sexp(al_sym("or"), al_sym("fbits"), int64_t{2147483648LL})
                  )
                ),
                sexp(al_sym("ret"), sexp(al_sym("trunc"), al_sym("i32"), al_sym("fbits")))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{216}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("f32->bits"),
                  sexp(
                    al_sym("f64->f32"),
                    sexp(
                      al_sym("load"),
                      al_sym("f64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                      int64_t{8}
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{6})),
              sexp(
                al_sym("sign"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
              ),
              sexp(
                al_sym("nl"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("obj")),
                  int64_t{16}
                )
              ),
              sexp(al_sym("lbase"), al_sym("i64"), sexp(al_sym("+"), al_sym("obj"), int64_t{24}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("nl"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("lbase")),
                      sexp(al_sym("*"), sexp(al_sym("-"), al_sym("nl"), int64_t{1}), int64_t{4})
                    )
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("break")),
                sexp(al_sym("set!"), al_sym("nl"), sexp(al_sym("-"), al_sym("nl"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("nl"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("sign"), int64_t{0}),
                    int64_t{-2147483648},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("top_idx"), al_sym("i64"), sexp(al_sym("-"), al_sym("nl"), int64_t{1})),
                sexp(
                  al_sym("l0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("lbase")),
                      sexp(al_sym("*"), al_sym("top_idx"), int64_t{4})
                    )
                  )
                ),
                sexp(al_sym("hi64"), al_sym("i64"), sexp(al_sym("shl"), al_sym("l0"), int64_t{32})),
                sexp(al_sym("lo32"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("sticky"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("top_idx"), int64_t{1}),
                sexp(
                  al_sym("set!"),
                  al_sym("hi64"),
                  sexp(
                    al_sym("or"),
                    al_sym("hi64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), al_sym("lbase")),
                        sexp(al_sym("*"), sexp(al_sym("-"), al_sym("top_idx"), int64_t{1}), int64_t{4})
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("top_idx"), int64_t{2}),
                sexp(
                  al_sym("set!"),
                  al_sym("lo32"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("lbase")),
                      sexp(al_sym("*"), sexp(al_sym("-"), al_sym("top_idx"), int64_t{2}), int64_t{4})
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("si"), al_sym("i64"), sexp(al_sym("-"), al_sym("top_idx"), int64_t{2}))),
                sexp(
                  al_sym("while"),
                  sexp(al_sym(">"), al_sym("si"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("-"), al_sym("si"), int64_t{1})),
                  sexp(
                    al_sym("set!"),
                    al_sym("sticky"),
                    sexp(
                      al_sym("or"),
                      al_sym("sticky"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("lbase")),
                          sexp(al_sym("*"), al_sym("si"), int64_t{4})
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("lz"), al_sym("i64"), sexp(al_sym("clz"), al_sym("hi64"))),
                  sexp(
                    al_sym("norm64"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("lz"), int64_t{0}),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("shl"), al_sym("hi64"), al_sym("lz")),
                        sexp(al_sym("shr"), al_sym("lo32"), sexp(al_sym("-"), int64_t{32}, al_sym("lz")))
                      ),
                      al_sym("hi64")
                    )
                  ),
                  sexp(
                    al_sym("rem_lo32"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("lz"), int64_t{0}),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("shl"), al_sym("lo32"), al_sym("lz")),
                        int64_t{4294967295LL}
                      ),
                      al_sym("lo32")
                    )
                  ),
                  sexp(
                    al_sym("exp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("top_idx"), int64_t{5}), int64_t{31}),
                      al_sym("lz")
                    )
                  ),
                  sexp(al_sym("mant"), al_sym("i64"), sexp(al_sym("shr"), al_sym("norm64"), int64_t{40})),
                  sexp(
                    al_sym("rem40"),
                    al_sym("i64"),
                    sexp(al_sym("and"), al_sym("norm64"), int64_t{1099511627775LL})
                  ),
                  sexp(al_sym("rnd"), al_sym("i64"), sexp(al_sym("shr"), al_sym("rem40"), int64_t{39})),
                  sexp(
                    al_sym("stk"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("and"), al_sym("rem40"), int64_t{549755813887LL}),
                      sexp(al_sym("or"), al_sym("rem_lo32"), al_sym("sticky"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("rnd"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("!="), al_sym("stk"), int64_t{0}),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mant"), int64_t{1}), int64_t{0})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("mant"), sexp(al_sym("+"), al_sym("mant"), int64_t{1})),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("mant"), int64_t{24}), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("mant"), sexp(al_sym("shr"), al_sym("mant"), int64_t{1})),
                          sexp(al_sym("set!"), al_sym("exp"), sexp(al_sym("+"), al_sym("exp"), int64_t{1}))
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("bexp"), al_sym("i64"), sexp(al_sym("+"), al_sym("exp"), int64_t{127})),
                    sexp(
                      al_sym("fbits"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">="), al_sym("bexp"), int64_t{255}),
                        int64_t{2139095040},
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("shl"), al_sym("bexp"), int64_t{23}),
                          sexp(al_sym("and"), al_sym("mant"), int64_t{8388607})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("sign"), int64_t{0}),
                    sexp(
                      al_sym("set!"),
                      al_sym("fbits"),
                      sexp(al_sym("or"), al_sym("fbits"), int64_t{2147483648LL})
                    )
                  ),
                  sexp(al_sym("ret"), sexp(al_sym("trunc"), al_sym("i32"), al_sym("fbits")))
                )
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(al_sym("trunc"), al_sym("i32"), int64_t{0}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_idx_bounds",
      sexp(sexp(al_sym("idx"), al_sym("val")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("i"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("i"), int64_t{0}),
              sexp(al_sym(">="), al_sym("i"), al_sym("n"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("i"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_u64_to_str",
      sexp(sexp(al_sym("u"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("tmp"), al_sym("i64"), al_sym("u")),
          sexp(al_sym("nd"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u>="), al_sym("tmp"), int64_t{10}),
          sexp(al_sym("set!"), al_sym("nd"), sexp(al_sym("+"), al_sym("nd"), int64_t{1})),
          sexp(al_sym("set!"), al_sym("tmp"), sexp(al_sym("udiv"), al_sym("tmp"), int64_t{10}))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("nd"))),
            sexp(
              al_sym("oo"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
            ),
            sexp(al_sym("rem"), al_sym("i64"), al_sym("u")),
            sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("-"), al_sym("nd"), int64_t{1}))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u>="), al_sym("rem"), int64_t{10}),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
              al_sym("idx"),
              sexp(
                al_sym("trunc"),
                al_sym("i8"),
                sexp(al_sym("+"), sexp(al_sym("urem"), al_sym("rem"), int64_t{10}), int64_t{48})
              )
            ),
            sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("udiv"), al_sym("rem"), int64_t{10})),
            sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("-"), al_sym("idx"), int64_t{1}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
            al_sym("idx"),
            sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("+"), al_sym("rem"), int64_t{48}))
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  );
}

/// Part 5 of the Group A helper routine bundle: native wrapping 64-bit u64 ALU runtime fallbacks (unary + arithmetic).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_helper_part_05() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_u64",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_u64_to_val",
        sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("x"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_to_i64",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_i64_to_val",
        sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("x"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_not",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_u64_to_val",
        sexp(
          al_sym("xor"),
          sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("x")),
          int64_t{-1}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_bswap",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_u64_to_val",
        sexp(al_sym("bswap64"), sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("x")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_add",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_u64_to_val",
          sexp(al_sym("+"), al_sym("ua"), al_sym("ub"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_sub",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_u64_to_val",
          sexp(al_sym("-"), al_sym("ua"), al_sym("ub"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_mul",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_u64_to_val",
          sexp(al_sym("*"), al_sym("ua"), al_sym("ub"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_mulhi",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_u64_to_val",
          sexp(al_sym("umulh"), al_sym("ua"), al_sym("ub"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_div",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ub"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_div_zero"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_u64_to_val",
          sexp(al_sym("udiv"), al_sym("ua"), al_sym("ub"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_rem",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ub"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_div_zero"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_u64_to_val",
          sexp(al_sym("urem"), al_sym("ua"), al_sym("ub"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_add_carry",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), sexp(al_sym("+"), al_sym("ua"), al_sym("ub")), al_sym("ua")),
            sexp(al_sym("fix-word"), int64_t{8}),
            sexp(al_sym("fix-word"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_sub_borrow",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("ua"), al_sym("ub")),
            sexp(al_sym("fix-word"), int64_t{8}),
            sexp(al_sym("fix-word"), int64_t{0})
          )
        )
      )
    )
  );
}

/// Part 6 of the Group A helper routine bundle: native wrapping 64-bit u64 bitwise, shift, rotate and compare fallbacks.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_helper_part_06() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_u64_and",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_u64_to_val",
          sexp(al_sym("and"), al_sym("ua"), al_sym("ub"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_or",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_u64_to_val",
          sexp(al_sym("or"), al_sym("ua"), al_sym("ub"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_xor",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_u64_to_val",
          sexp(al_sym("xor"), al_sym("ua"), al_sym("ub"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_shl",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_u64_to_val",
          sexp(al_sym("shl"), al_sym("ua"), al_sym("ub"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_shr",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_u64_to_val",
          sexp(al_sym("shr"), al_sym("ua"), al_sym("ub"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_sar",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_u64_to_val",
          sexp(al_sym("sar"), al_sym("ua"), al_sym("ub"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_rotl",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("k"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b")),
              int64_t{63}
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_u64_to_val",
          sexp(
            al_sym("or"),
            sexp(al_sym("shl"), al_sym("ua"), al_sym("k")),
            sexp(al_sym("shr"), al_sym("ua"), sexp(al_sym("-"), int64_t{0}, al_sym("k")))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_rotr",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("k"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b")),
              int64_t{63}
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_u64_to_val",
          sexp(
            al_sym("or"),
            sexp(al_sym("shr"), al_sym("ua"), al_sym("k")),
            sexp(al_sym("shl"), al_sym("ua"), sexp(al_sym("-"), int64_t{0}, al_sym("k")))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_eq",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ua"), al_sym("ub")),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_lt",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("ua"), al_sym("ub")),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_le",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("ua"), al_sym("ub")),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_gt",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("ua"), al_sym("ub")),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u64_ge",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ua"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("a"))
          ),
          sexp(
            al_sym("ub"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_low_u64", al_sym("b"))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("ua"), al_sym("ub")),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    )
  );
}

/// Returns Wave 1 Data error traps, sandbox-tick/nursery checks, bounds validation,
/// and numeric/BigInt/f64/f32 value conversion helper routines.
[[nodiscard]] AlVal xa_air_rt_w1d_helper_routines() {
  return xa_air_rt_w1d_concat(
    al_list(
      xa_air_rt_w1d_helper_part_01(),
      xa_air_rt_w1d_helper_part_02(),
      xa_air_rt_w1d_helper_part_03(),
      xa_air_rt_w1d_helper_part_04(),
      xa_air_rt_w1d_helper_part_05(),
      xa_air_rt_w1d_helper_part_06()
    )
  );
}

/// Builds an x86-64 elementwise kernel d[i] = x[i] OP y[i] (or x[i] OP s, s broadcast from the expression `bcast` over
/// the f64 param sc) over n lanes: four W-byte vector steps per iteration, single vector steps, then scalar lanes via
/// `tail`. W = 32 (AVX/AVX2, ending in vzeroupper) or 16 (SSE2); when `ret-res` is true, carries and returns `res` for
/// frameless tail-call dispatch. The 16-byte body is also the AArch64 arm (NEON).
[[nodiscard]] AlVal xa_air_rt_w1d_x64_ew_routine(auto rname, auto vop, auto vt, auto w, auto sh_grp, auto sh_vec, auto msk, auto esz, auto bcast, auto tail, auto ret_res) {
  const auto step = [&]() -> AlVal {
    if (al_truthy(bcast)) {
      return al_list(
        al_sym("vstore"),
        vt,
        al_sym("d"),
        al_sym("off"),
        al_list(vop, al_list(al_sym("vload"), vt, al_sym("x"), al_sym("off")), al_sym("vs"))
      );
    } else {
      return al_list(
        al_sym("vstore"),
        vt,
        al_sym("d"),
        al_sym("off"),
        al_list(
          vop,
          al_list(al_sym("vload"), vt, al_sym("x"), al_sym("off")),
          al_list(al_sym("vload"), vt, al_sym("y"), al_sym("off"))
        )
      );
    }
  }();
  const auto s0 = xa_air_rt_w1d_x64_subst_off(step, int64_t{0});
  const auto s1 = xa_air_rt_w1d_x64_subst_off(step, w);
  const auto s2 = xa_air_rt_w1d_x64_subst_off(step, (int64_t{2} * w));
  const auto s3 = xa_air_rt_w1d_x64_subst_off(step, (int64_t{3} * w));
  const auto adv4 = [&]() -> AlVal {
    if (al_truthy(bcast)) {
      return al_list(
        sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), al_sym("grp"))),
        sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), al_sym("grp")))
      );
    } else {
      return al_list(
        sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), al_sym("grp"))),
        sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), al_sym("grp"))),
        sexp(al_sym("set!"), al_sym("y"), sexp(al_sym("ptr+"), al_sym("y"), al_sym("grp")))
      );
    }
  }();
  const auto adv1 = [&]() -> AlVal {
    if (al_truthy(bcast)) {
      return al_list(
        sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), al_sym("vw"))),
        sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), al_sym("vw")))
      );
    } else {
      return al_list(
        sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), al_sym("vw"))),
        sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), al_sym("vw"))),
        sexp(al_sym("set!"), al_sym("y"), sexp(al_sym("ptr+"), al_sym("y"), al_sym("vw")))
      );
    }
  }();
  const auto adve = [&]() -> AlVal {
    if (al_truthy(bcast)) {
      return al_list(
        al_list(al_sym("set!"), al_sym("d"), al_list(al_sym("ptr+"), al_sym("d"), esz)),
        al_list(al_sym("set!"), al_sym("x"), al_list(al_sym("ptr+"), al_sym("x"), esz))
      );
    } else {
      return al_list(
        al_list(al_sym("set!"), al_sym("d"), al_list(al_sym("ptr+"), al_sym("d"), esz)),
        al_list(al_sym("set!"), al_sym("x"), al_list(al_sym("ptr+"), al_sym("x"), esz)),
        al_list(al_sym("set!"), al_sym("y"), al_list(al_sym("ptr+"), al_sym("y"), esz))
      );
    }
  }();
  const auto grp_loop = al_append(al_list(al_sym("while"), sexp(al_sym(">"), al_sym("k"), int64_t{0}), s0, s1, s2, s3), al_append(xa_air_rt_w1d_x64_subst_sym_list(adv4, al_sym("grp"), (int64_t{4} * w)), al_list(sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1})))));
  const auto vec_loop = al_append(al_list(al_sym("while"), sexp(al_sym(">"), al_sym("k"), int64_t{0}), s0), al_append(xa_air_rt_w1d_x64_subst_sym_list(adv1, al_sym("vw"), w), al_list(sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1})))));
  const auto tail_loop = al_append(al_list(al_sym("while"), sexp(al_sym(">"), al_sym("k"), int64_t{0}), tail), al_append(adve, al_list(sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1})))));
  const auto vs_bind = al_if(al_truthy(bcast), [&]() { return al_list(al_list(al_sym("vs"), vt, al_list(al_sym("vbcast"), vt, bcast))); }, [&]() { return nullptr; });
  const auto ret_form = al_if(al_truthy(ret_res), [&]() { return sexp(al_sym("ret"), al_sym("res")); }, [&]() { return sexp(al_sym("ret")); });
  const auto rets = al_if(al_truthy(ret_res), [&]() { return sexp(al_sym("val")); }, [&]() { return nullptr; });
  const auto body = al_append(al_list(
    al_list(al_sym("set!"), al_sym("k"), al_list(al_sym("shr"), al_sym("n"), sh_grp)),
    grp_loop,
    al_list(
      al_sym("set!"),
      al_sym("k"),
      al_list(al_sym("and"), al_list(al_sym("shr"), al_sym("n"), sh_vec), int64_t{3})
    ),
    vec_loop
  ), al_append(al_if((w == int64_t{32}), [&]() { return al_list(sexp(al_sym("vzeroupper"))); }, [&]() { return nullptr; }), al_list(
    al_list(al_sym("set!"), al_sym("k"), al_list(al_sym("and"), al_sym("n"), msk)),
    tail_loop,
    ret_form
  )));
  const auto base_params = [&]() -> AlVal {
    if (al_truthy(bcast)) {
      return sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("xp"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("sc"), al_sym("f64"))
      );
    } else {
      return sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("xp"), al_sym("i64")),
        sexp(al_sym("yp"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      );
    }
  }();
  const auto params = al_if(al_truthy(ret_res), [&]() { return al_append(base_params, sexp(sexp(al_sym("res"), al_sym("val")))); }, [&]() { return base_params; });
  const auto binds = al_append(al_list(
    sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
    sexp(al_sym("x"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("xp")))
  ), al_append(al_if(al_truthy(bcast), [&]() { return nullptr; }, [&]() { return al_list(sexp(al_sym("y"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("yp")))); }), al_append(al_list(sexp(al_sym("k"), al_sym("i64"), int64_t{0})), vs_bind)));
  return al_list(
    al_sym("routine"),
    rname,
    params,
    al_sym("->"),
    rets,
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_cons(al_sym("impl"), al_cons(al_list(al_sym("x86-64"), al_cons(al_sym("let"), al_cons(binds, body))), [&]() -> AlVal {
      if (w == int64_t{16}) {
        return al_list(
          al_list(al_sym("aarch64"), al_cons(al_sym("let"), al_cons(binds, body))),
          al_list(al_sym("portable"), ret_form)
        );
      } else {
        return al_list(al_list(al_sym("portable"), ret_form));
      }
    }()))
  );
}

/// Replaces the OFF placeholder of a vector step template with a byte offset.
[[nodiscard]] AlVal xa_air_rt_w1d_x64_subst_off(auto step, auto off) {
  return xa_air_rt_w1d_x64_subst_sym(step, al_sym("off"), off);
}

/// Replaces symbol `from` with `to` throughout a nested statement template (explicit-stack tree walk).
[[nodiscard]] AlVal xa_air_rt_w1d_x64_subst_sym(auto form, auto from, auto to) {
  return al_head(xa_air_rt_w1d_x64_subst_sym_list(al_list(form), from, to));
}

/// Replaces symbol `from` with `to` in every form of a list of templates, rebuilding nested lists iteratively.
[[nodiscard]] AlVal xa_air_rt_w1d_x64_subst_sym_list(auto forms, auto from, auto to) {
  return xa_air_rt_w1d_x64_subst_walk(al_list(al_cons(forms, nullptr)), from, to);
}

/// Explicit-stack tree rebuild for `xa-air-rt-w1d-x64-subst-sym-list`: each frame is (pending . done-reversed).
[[nodiscard]] AlVal xa_air_rt_w1d_x64_subst_walk(auto stk, auto from, auto to) {
  const auto fr = al_head(stk);
  const auto pending = al_head(fr);
  const auto done = al_tail(fr);
  if (al_is_null(pending)) {
    const auto built = al_reverse(done);
    if (al_is_null(al_tail(stk))) {
      return built;
    } else {
      const auto up = al_head(al_tail(stk));
      return xa_air_rt_w1d_x64_subst_walk(
        al_cons(al_cons(al_head(up), al_cons(built, al_tail(up))), al_tail(al_tail(stk))),
        from,
        to
      );
    }
  } else if (al_is_pair(al_head(pending))) {
    return xa_air_rt_w1d_x64_subst_walk(
      al_cons(al_cons(al_head(pending), nullptr), al_cons(al_cons(al_tail(pending), done), al_tail(stk))),
      from,
      to
    );
  } else {
    const auto x = al_head(pending);
    return xa_air_rt_w1d_x64_subst_walk(
      al_cons(al_cons(al_tail(pending), al_cons(al_if(al_eq(x, from), [&]() { return to; }, [&]() { return x; }), done)), al_tail(stk)),
      from,
      to
    );
  }
}

/// Returns the generated x86-64 elementwise kernels (AVX2 and SSE2 variants) behind the f64/f32/i32 vector add/mul/
/// scale lane routines.
[[nodiscard]] AlVal xa_air_rt_w1d_x64_ew_routines() {
  return al_list(
    xa_air_rt_w1d_x64_ew_routine(
      "rt_w1x_f64_add_avx",
      al_sym("vadd"),
      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
      int64_t{32},
      int64_t{4},
      int64_t{2},
      int64_t{3},
      int64_t{8},
      nullptr,
      sexp(
        al_sym("store"),
        al_sym("f64"),
        al_sym("d"),
        int64_t{0},
        sexp(
          al_sym("fadd"),
          sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{0}),
          sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{0})
        )
      ),
      true
    ),
    xa_air_rt_w1d_x64_ew_routine(
      "rt_w1x_f64_add_sse",
      al_sym("vadd"),
      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
      int64_t{16},
      int64_t{3},
      int64_t{1},
      int64_t{1},
      int64_t{8},
      nullptr,
      sexp(
        al_sym("store"),
        al_sym("f64"),
        al_sym("d"),
        int64_t{0},
        sexp(
          al_sym("fadd"),
          sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{0}),
          sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{0})
        )
      ),
      true
    ),
    xa_air_rt_w1d_x64_ew_routine(
      "rt_w1x_f64_mul_avx",
      al_sym("vmul"),
      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
      int64_t{32},
      int64_t{4},
      int64_t{2},
      int64_t{3},
      int64_t{8},
      nullptr,
      sexp(
        al_sym("store"),
        al_sym("f64"),
        al_sym("d"),
        int64_t{0},
        sexp(
          al_sym("fmul"),
          sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{0}),
          sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{0})
        )
      ),
      true
    ),
    xa_air_rt_w1d_x64_ew_routine(
      "rt_w1x_f64_mul_sse",
      al_sym("vmul"),
      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
      int64_t{16},
      int64_t{3},
      int64_t{1},
      int64_t{1},
      int64_t{8},
      nullptr,
      sexp(
        al_sym("store"),
        al_sym("f64"),
        al_sym("d"),
        int64_t{0},
        sexp(
          al_sym("fmul"),
          sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{0}),
          sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{0})
        )
      ),
      true
    ),
    xa_air_rt_w1d_x64_ew_routine(
      "rt_w1x_f64_scale_avx",
      al_sym("vmul"),
      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
      int64_t{32},
      int64_t{4},
      int64_t{2},
      int64_t{3},
      int64_t{8},
      al_sym("sc"),
      sexp(
        al_sym("store"),
        al_sym("f64"),
        al_sym("d"),
        int64_t{0},
        sexp(
          al_sym("fmul"),
          sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{0}),
          al_sym("sc")
        )
      ),
      nullptr
    ),
    xa_air_rt_w1d_x64_ew_routine(
      "rt_w1x_f64_scale_sse",
      al_sym("vmul"),
      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
      int64_t{16},
      int64_t{3},
      int64_t{1},
      int64_t{1},
      int64_t{8},
      al_sym("sc"),
      sexp(
        al_sym("store"),
        al_sym("f64"),
        al_sym("d"),
        int64_t{0},
        sexp(
          al_sym("fmul"),
          sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{0}),
          al_sym("sc")
        )
      ),
      nullptr
    ),
    xa_air_rt_w1d_x64_ew_routine(
      "rt_w1x_f32_add_avx",
      al_sym("vadd"),
      sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
      int64_t{32},
      int64_t{5},
      int64_t{3},
      int64_t{7},
      int64_t{4},
      nullptr,
      sexp(
        al_sym("store"),
        al_sym("f32"),
        al_sym("d"),
        int64_t{0},
        sexp(
          al_sym("f32-add"),
          sexp(al_sym("load"), al_sym("f32"), al_sym("x"), int64_t{0}),
          sexp(al_sym("load"), al_sym("f32"), al_sym("y"), int64_t{0})
        )
      ),
      true
    ),
    xa_air_rt_w1d_x64_ew_routine(
      "rt_w1x_f32_add_sse",
      al_sym("vadd"),
      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
      int64_t{16},
      int64_t{4},
      int64_t{2},
      int64_t{3},
      int64_t{4},
      nullptr,
      sexp(
        al_sym("store"),
        al_sym("f32"),
        al_sym("d"),
        int64_t{0},
        sexp(
          al_sym("f32-add"),
          sexp(al_sym("load"), al_sym("f32"), al_sym("x"), int64_t{0}),
          sexp(al_sym("load"), al_sym("f32"), al_sym("y"), int64_t{0})
        )
      ),
      true
    ),
    xa_air_rt_w1d_x64_ew_routine(
      "rt_w1x_f32_scale_avx",
      al_sym("vmul"),
      sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
      int64_t{32},
      int64_t{5},
      int64_t{3},
      int64_t{7},
      int64_t{4},
      sexp(al_sym("f64->f32"), al_sym("sc")),
      sexp(
        al_sym("store"),
        al_sym("f32"),
        al_sym("d"),
        int64_t{0},
        sexp(
          al_sym("f32-mul"),
          sexp(al_sym("load"), al_sym("f32"), al_sym("x"), int64_t{0}),
          sexp(al_sym("f64->f32"), al_sym("sc"))
        )
      ),
      true
    ),
    xa_air_rt_w1d_x64_ew_routine(
      "rt_w1x_f32_scale_sse",
      al_sym("vmul"),
      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
      int64_t{16},
      int64_t{4},
      int64_t{2},
      int64_t{3},
      int64_t{4},
      sexp(al_sym("f64->f32"), al_sym("sc")),
      sexp(
        al_sym("store"),
        al_sym("f32"),
        al_sym("d"),
        int64_t{0},
        sexp(
          al_sym("f32-mul"),
          sexp(al_sym("load"), al_sym("f32"), al_sym("x"), int64_t{0}),
          sexp(al_sym("f64->f32"), al_sym("sc"))
        )
      ),
      true
    ),
    xa_air_rt_w1d_x64_ew_routine(
      "rt_w1x_i32_add_avx",
      al_sym("vadd"),
      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
      int64_t{32},
      int64_t{5},
      int64_t{3},
      int64_t{7},
      int64_t{4},
      nullptr,
      sexp(
        al_sym("store"),
        al_sym("i32"),
        al_sym("d"),
        int64_t{0},
        sexp(
          al_sym("trunc"),
          al_sym("i32"),
          sexp(
            al_sym("+"),
            sexp(
              al_sym("sext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("x"), int64_t{0})
            ),
            sexp(
              al_sym("sext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("y"), int64_t{0})
            )
          )
        )
      ),
      true
    ),
    xa_air_rt_w1d_x64_ew_routine(
      "rt_w1x_i32_add_sse",
      al_sym("vadd"),
      sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
      int64_t{16},
      int64_t{4},
      int64_t{2},
      int64_t{3},
      int64_t{4},
      nullptr,
      sexp(
        al_sym("store"),
        al_sym("i32"),
        al_sym("d"),
        int64_t{0},
        sexp(
          al_sym("trunc"),
          al_sym("i32"),
          sexp(
            al_sym("+"),
            sexp(
              al_sym("sext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("x"), int64_t{0})
            ),
            sexp(
              al_sym("sext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("y"), int64_t{0})
            )
          )
        )
      ),
      true
    )
  );
}

/// Names of the 16-byte SSE2 kernels whose x86-64 body is also their AArch64 (NEON) arm, unchanged.
[[nodiscard]] AlVal xa_air_rt_w1d_a64_shared() {
  return al_list("rt_w1x_f64_sum_sse", "rt_w1x_f64_dot_sse", "rt_w1x_f64_axpy_sse");
}

/// Gives each routine form named in `names` an aarch64 `impl` arm equal to its x86-64 arm; others pass through. Raises
/// unless every name matched exactly one routine, so a rename cannot leave a kernel on its portable stub.
[[nodiscard]] AlVal xa_air_rt_w1d_share_x64_arms(auto names, auto forms, auto acc) {
  if (al_is_null(forms)) {
    if (al_truthy(xa_air_rt_w1d_all_once_p(names, acc))) {
      return al_reverse(acc);
    } else {
      throw std::runtime_error(al_str("xa-air-rt-w1d: a shared x86-64 kernel name matches no routine or several"));
    }
  } else {
    const auto f = al_head(forms);
    return xa_air_rt_w1d_share_x64_arms(
      names,
      al_tail(forms),
      al_cons(al_if(al_truthy(xa_air_rt_w1d_in_list_p(al_nth(int64_t{1}, f), names)), [&]() { return xa_air_rt_w1d_add_a64_arm(f); }, [&]() { return f; }), acc)
    );
  }
}

/// Number of routine forms in `forms` named `name`.
[[nodiscard]] AlVal xa_air_rt_w1d_name_count(auto forms, auto name, auto n) {
  if (al_is_null(forms)) {
    return n;
  } else {
    return xa_air_rt_w1d_name_count(
      al_tail(forms),
      name,
      al_if(al_equal(al_nth(int64_t{1}, al_head(forms)), name), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return n; })
    );
  }
}

/// Whether every name in `names` names exactly one routine form in `forms`.
[[nodiscard]] AlVal xa_air_rt_w1d_all_once_p(auto names, auto forms) {
  if (al_is_null(names)) {
    return true;
  } else if (!(xa_air_rt_w1d_name_count(forms, al_head(names), int64_t{0}) == int64_t{1})) {
    return nullptr;
  } else {
    return xa_air_rt_w1d_all_once_p(al_tail(names), forms);
  }
}

/// Whether an `impl` arm list already has an arm for target symbol `tgt`.
[[nodiscard]] AlVal xa_air_rt_w1d_has_arm_p(auto arms, auto tgt) {
  if (al_is_null(arms)) {
    return nullptr;
  } else if (al_is_pair(al_head(arms)) && al_eq(al_head(al_head(arms)), tgt)) {
    return true;
  } else {
    return xa_air_rt_w1d_has_arm_p(al_tail(arms), tgt);
  }
}

/// Inserts `(aarch64 . S)` right after the `(x86-64 . S)` arm of a `(routine name params -> rets (attrs ...) (impl ...))`
/// form, raising if the form does not have that shape or already has an aarch64 arm.
[[nodiscard]] AlVal xa_air_rt_w1d_add_a64_arm(auto f) {
  const auto impl = al_nth(int64_t{6}, f);
  const auto x86 = al_if((al_is_pair(impl) && al_eq(al_head(impl), al_sym("impl"))), [&]() { return al_nth(int64_t{1}, impl); }, [&]() { return nullptr; });
  if (!(al_is_pair(x86) &&
    al_eq(al_head(x86), al_sym("x86-64")) &&
    (xa_list_len(f) == int64_t{7}) &&
    (!(al_truthy(xa_air_rt_w1d_has_arm_p(al_tail(impl), al_sym("aarch64"))))))) {
    throw std::runtime_error(al_str(al_cat("xa-air-rt-w1d: cannot share the x86-64 arm of ", al_str(al_nth(int64_t{1}, f)))));
  } else {
    return al_list(
      al_nth(int64_t{0}, f),
      al_nth(int64_t{1}, f),
      al_nth(int64_t{2}, f),
      al_nth(int64_t{3}, f),
      al_nth(int64_t{4}, f),
      al_nth(int64_t{5}, f),
      al_cons(al_sym("impl"), al_cons(x86, al_cons(al_cons(al_sym("aarch64"), al_tail(x86)), al_tail(al_tail(impl)))))
    );
  }
}

/// Part 1 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
/// `rt_w1x_f64_sum_avx`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_simd_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1x_f64_sum_avx",
      sexp(sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("y0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("y1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("y2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("y3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(al_sym("cur"), al_sym("ptr"), al_sym("p")),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-16})),
              sexp(al_sym("lim32"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-32})),
              sexp(al_sym("res"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim32")),
              sexp(
                al_sym("set!"),
                al_sym("y0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("y0"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cur"),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y1"),
                sexp(
                  al_sym("vadd"),
                  al_sym("y1"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cur"),
                    int64_t{32}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y2"),
                sexp(
                  al_sym("vadd"),
                  al_sym("y2"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cur"),
                    int64_t{64}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y3"),
                sexp(
                  al_sym("vadd"),
                  al_sym("y3"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cur"),
                    int64_t{96}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("y0"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cur"),
                    int64_t{128}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y1"),
                sexp(
                  al_sym("vadd"),
                  al_sym("y1"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cur"),
                    int64_t{160}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y2"),
                sexp(
                  al_sym("vadd"),
                  al_sym("y2"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cur"),
                    int64_t{192}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y3"),
                sexp(
                  al_sym("vadd"),
                  al_sym("y3"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cur"),
                    int64_t{224}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{256})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{32}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("y0"),
                  sexp(
                    al_sym("vadd"),
                    al_sym("y0"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cur"),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("y1"),
                  sexp(
                    al_sym("vadd"),
                    al_sym("y1"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cur"),
                      int64_t{32}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("y2"),
                  sexp(
                    al_sym("vadd"),
                    al_sym("y2"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cur"),
                      int64_t{64}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("y3"),
                  sexp(
                    al_sym("vadd"),
                    al_sym("y3"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cur"),
                      int64_t{96}
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{128})),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
              )
            ),
            sexp(al_sym("set!"), al_sym("y0"), sexp(al_sym("vadd"), al_sym("y0"), al_sym("y1"))),
            sexp(al_sym("set!"), al_sym("y2"), sexp(al_sym("vadd"), al_sym("y2"), al_sym("y3"))),
            sexp(al_sym("set!"), al_sym("y0"), sexp(al_sym("vadd"), al_sym("y0"), al_sym("y2"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("y0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("y0"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cur"),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("hi"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(
                    al_sym("vget"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("y0"),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("lo"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(
                    al_sym("vget"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("y0"),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("vzeroupper")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("x"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(al_sym("vadd"), al_sym("lo"), al_sym("hi"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{2}), al_sym("m")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("x"),
                      sexp(
                        al_sym("vadd"),
                        al_sym("x"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                          al_sym("cur"),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{16})),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{2}))
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("res"),
                  sexp(
                    al_sym("fadd"),
                    sexp(al_sym("vget"), al_sym("f64"), al_sym("x"), int64_t{0}),
                    sexp(al_sym("vget"), al_sym("f64"), al_sym("x"), int64_t{1})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                  sexp(
                    al_sym("set!"),
                    al_sym("res"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("res"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{0})
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("a0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("a1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("a2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("a3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(al_sym("cur"), al_sym("ptr"), al_sym("p")),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-16})),
              sexp(al_sym("res"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
              sexp(
                al_sym("set!"),
                al_sym("a0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("a0"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cur"),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("b0"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cur"),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a1"),
                sexp(
                  al_sym("vadd"),
                  al_sym("a1"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cur"),
                    int64_t{32}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b1"),
                sexp(
                  al_sym("vadd"),
                  al_sym("b1"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cur"),
                    int64_t{48}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a2"),
                sexp(
                  al_sym("vadd"),
                  al_sym("a2"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cur"),
                    int64_t{64}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b2"),
                sexp(
                  al_sym("vadd"),
                  al_sym("b2"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cur"),
                    int64_t{80}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a3"),
                sexp(
                  al_sym("vadd"),
                  al_sym("a3"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cur"),
                    int64_t{96}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b3"),
                sexp(
                  al_sym("vadd"),
                  al_sym("b3"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cur"),
                    int64_t{112}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{128})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
            ),
            sexp(al_sym("set!"), al_sym("a0"), sexp(al_sym("vadd"), al_sym("a0"), al_sym("a1"))),
            sexp(al_sym("set!"), al_sym("b0"), sexp(al_sym("vadd"), al_sym("b0"), al_sym("b1"))),
            sexp(al_sym("set!"), al_sym("a2"), sexp(al_sym("vadd"), al_sym("a2"), al_sym("a3"))),
            sexp(al_sym("set!"), al_sym("b2"), sexp(al_sym("vadd"), al_sym("b2"), al_sym("b3"))),
            sexp(al_sym("set!"), al_sym("a0"), sexp(al_sym("vadd"), al_sym("a0"), al_sym("a2"))),
            sexp(al_sym("set!"), al_sym("b0"), sexp(al_sym("vadd"), al_sym("b0"), al_sym("b2"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("a0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("a0"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cur"),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("b0"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cur"),
                    int64_t{16}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("x"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(al_sym("vadd"), al_sym("a0"), al_sym("b0"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{2}), al_sym("m")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("x"),
                    sexp(
                      al_sym("vadd"),
                      al_sym("x"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                        al_sym("cur"),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{2}))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("res"),
                sexp(
                  al_sym("fadd"),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("x"), int64_t{0}),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("x"), int64_t{1})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                sexp(
                  al_sym("set!"),
                  al_sym("res"),
                  sexp(
                    al_sym("fadd"),
                    al_sym("res"),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{0})
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), sexp(al_sym("f"), 0.0)))
      )
    )
  );
}

/// Part 2 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
/// `rt_w1x_f64_sum_sse`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_simd_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1x_f64_sum_sse",
      sexp(sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("x0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("x1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("x2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("x3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(al_sym("cur"), al_sym("ptr"), al_sym("p")),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim8"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-8})),
              sexp(al_sym("res"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim8")),
              sexp(
                al_sym("set!"),
                al_sym("x0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("x0"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cur"),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("x1"),
                sexp(
                  al_sym("vadd"),
                  al_sym("x1"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cur"),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("x2"),
                sexp(
                  al_sym("vadd"),
                  al_sym("x2"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cur"),
                    int64_t{32}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("x3"),
                sexp(
                  al_sym("vadd"),
                  al_sym("x3"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cur"),
                    int64_t{48}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
            ),
            sexp(al_sym("set!"), al_sym("x0"), sexp(al_sym("vadd"), al_sym("x0"), al_sym("x1"))),
            sexp(al_sym("set!"), al_sym("x2"), sexp(al_sym("vadd"), al_sym("x2"), al_sym("x3"))),
            sexp(al_sym("set!"), al_sym("x0"), sexp(al_sym("vadd"), al_sym("x0"), al_sym("x2"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{2}), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("x0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("x0"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cur"),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{2}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("res"),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("x0"), int64_t{0}),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("x0"), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("k"), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("res"),
                sexp(
                  al_sym("fadd"),
                  al_sym("res"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("cur"), int64_t{0})
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), sexp(al_sym("f"), 0.0)))
      )
    )
  );
}

/// Part 3 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
/// `rt_w1x_f64_dot_avx`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_simd_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1x_f64_dot_avx",
      sexp(
        sexp(al_sym("pa"), al_sym("ptr")),
        sexp(al_sym("pb"), al_sym("ptr")),
        sexp(al_sym("m"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("y0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("y1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("y2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("y3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(al_sym("ca"), al_sym("ptr"), al_sym("pa")),
              sexp(al_sym("cb"), al_sym("ptr"), al_sym("pb")),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-16})),
              sexp(al_sym("lim32"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-32})),
              sexp(al_sym("res"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim32")),
              sexp(
                al_sym("set!"),
                al_sym("y0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("ca"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cb"),
                    int64_t{0}
                  ),
                  al_sym("y0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("ca"),
                    int64_t{32}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cb"),
                    int64_t{32}
                  ),
                  al_sym("y1")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y2"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("ca"),
                    int64_t{64}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cb"),
                    int64_t{64}
                  ),
                  al_sym("y2")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y3"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("ca"),
                    int64_t{96}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cb"),
                    int64_t{96}
                  ),
                  al_sym("y3")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("ca"),
                    int64_t{128}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cb"),
                    int64_t{128}
                  ),
                  al_sym("y0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("ca"),
                    int64_t{160}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cb"),
                    int64_t{160}
                  ),
                  al_sym("y1")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y2"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("ca"),
                    int64_t{192}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cb"),
                    int64_t{192}
                  ),
                  al_sym("y2")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y3"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("ca"),
                    int64_t{224}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cb"),
                    int64_t{224}
                  ),
                  al_sym("y3")
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{256})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{256})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{32}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("y0"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{0}
                    ),
                    al_sym("y0")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("y1"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{32}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{32}
                    ),
                    al_sym("y1")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("y2"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{64}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{64}
                    ),
                    al_sym("y2")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("y3"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{96}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{96}
                    ),
                    al_sym("y3")
                  )
                ),
                sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{128})),
                sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{128})),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
              )
            ),
            sexp(al_sym("set!"), al_sym("y0"), sexp(al_sym("vadd"), al_sym("y0"), al_sym("y1"))),
            sexp(al_sym("set!"), al_sym("y2"), sexp(al_sym("vadd"), al_sym("y2"), al_sym("y3"))),
            sexp(al_sym("set!"), al_sym("y0"), sexp(al_sym("vadd"), al_sym("y0"), al_sym("y2"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("y0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("ca"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cb"),
                    int64_t{0}
                  ),
                  al_sym("y0")
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("hi"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(
                    al_sym("vget"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("y0"),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("lo"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(
                    al_sym("vget"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("y0"),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("vzeroupper")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("x"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(al_sym("vadd"), al_sym("lo"), al_sym("hi"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{2}), al_sym("m")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("x"),
                      sexp(
                        al_sym("vadd"),
                        al_sym("x"),
                        sexp(
                          al_sym("vmul"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                            al_sym("ca"),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                            al_sym("cb"),
                            int64_t{0}
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{16})),
                    sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{16})),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{2}))
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("res"),
                  sexp(
                    al_sym("fadd"),
                    sexp(al_sym("vget"), al_sym("f64"), al_sym("x"), int64_t{0}),
                    sexp(al_sym("vget"), al_sym("f64"), al_sym("x"), int64_t{1})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                  sexp(
                    al_sym("set!"),
                    al_sym("res"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("res"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("a0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("a1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("a2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("a3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(al_sym("ca"), al_sym("ptr"), al_sym("pa")),
              sexp(al_sym("cb"), al_sym("ptr"), al_sym("pb")),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-16})),
              sexp(al_sym("res"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
              sexp(
                al_sym("set!"),
                al_sym("a0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{0}
                  ),
                  al_sym("a0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{16}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{16}
                  ),
                  al_sym("b0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{32}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{32}
                  ),
                  al_sym("a1")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{48}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{48}
                  ),
                  al_sym("b1")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a2"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{64}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{64}
                  ),
                  al_sym("a2")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b2"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{80}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{80}
                  ),
                  al_sym("b2")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a3"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{96}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{96}
                  ),
                  al_sym("a3")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b3"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{112}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{112}
                  ),
                  al_sym("b3")
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{128})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{128})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
            ),
            sexp(al_sym("set!"), al_sym("a0"), sexp(al_sym("vadd"), al_sym("a0"), al_sym("a1"))),
            sexp(al_sym("set!"), al_sym("b0"), sexp(al_sym("vadd"), al_sym("b0"), al_sym("b1"))),
            sexp(al_sym("set!"), al_sym("a2"), sexp(al_sym("vadd"), al_sym("a2"), al_sym("a3"))),
            sexp(al_sym("set!"), al_sym("b2"), sexp(al_sym("vadd"), al_sym("b2"), al_sym("b3"))),
            sexp(al_sym("set!"), al_sym("a0"), sexp(al_sym("vadd"), al_sym("a0"), al_sym("a2"))),
            sexp(al_sym("set!"), al_sym("b0"), sexp(al_sym("vadd"), al_sym("b0"), al_sym("b2"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("a0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{0}
                  ),
                  al_sym("a0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{16}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{16}
                  ),
                  al_sym("b0")
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("x"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(al_sym("vadd"), al_sym("a0"), al_sym("b0"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{2}), al_sym("m")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("x"),
                    sexp(
                      al_sym("vadd"),
                      al_sym("x"),
                      sexp(
                        al_sym("vmul"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                          al_sym("ca"),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                          al_sym("cb"),
                          int64_t{0}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{2}))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("res"),
                sexp(
                  al_sym("fadd"),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("x"), int64_t{0}),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("x"), int64_t{1})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                sexp(
                  al_sym("set!"),
                  al_sym("res"),
                  sexp(
                    al_sym("fadd"),
                    al_sym("res"),
                    sexp(
                      al_sym("fmul"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), sexp(al_sym("f"), 0.0)))
      )
    )
  );
}

/// Part 4 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
/// `rt_w1x_f64_dot_sse` .. `rt_w1x_f64_axpy_sse` (3 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_simd_part_04() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1x_f64_dot_sse",
      sexp(
        sexp(al_sym("pa"), al_sym("ptr")),
        sexp(al_sym("pb"), al_sym("ptr")),
        sexp(al_sym("m"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("x0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("x1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("x2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("x3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(al_sym("ca"), al_sym("ptr"), al_sym("pa")),
              sexp(al_sym("cb"), al_sym("ptr"), al_sym("pb")),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim8"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-8})),
              sexp(al_sym("res"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim8")),
              sexp(
                al_sym("set!"),
                al_sym("x0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("x0"),
                  sexp(
                    al_sym("vmul"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("x1"),
                sexp(
                  al_sym("vadd"),
                  al_sym("x1"),
                  sexp(
                    al_sym("vmul"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{16}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{16}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("x2"),
                sexp(
                  al_sym("vadd"),
                  al_sym("x2"),
                  sexp(
                    al_sym("vmul"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{32}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{32}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("x3"),
                sexp(
                  al_sym("vadd"),
                  al_sym("x3"),
                  sexp(
                    al_sym("vmul"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{48}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{48}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
            ),
            sexp(al_sym("set!"), al_sym("x0"), sexp(al_sym("vadd"), al_sym("x0"), al_sym("x1"))),
            sexp(al_sym("set!"), al_sym("x2"), sexp(al_sym("vadd"), al_sym("x2"), al_sym("x3"))),
            sexp(al_sym("set!"), al_sym("x0"), sexp(al_sym("vadd"), al_sym("x0"), al_sym("x2"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{2}), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("x0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("x0"),
                  sexp(
                    al_sym("vmul"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{2}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("res"),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("x0"), int64_t{0}),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("x0"), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("k"), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("res"),
                sexp(
                  al_sym("fadd"),
                  al_sym("res"),
                  sexp(
                    al_sym("fmul"),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), sexp(al_sym("f"), 0.0)))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1x_f64_axpy_avx",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("px"), al_sym("i64")),
        sexp(al_sym("py"), al_sym("i64")),
        sexp(al_sym("nf"), al_sym("i64")),
        sexp(al_sym("nu"), al_sym("i64")),
        sexp(al_sym("sc"), al_sym("f64")),
        sexp(al_sym("res"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
              sexp(al_sym("x"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("px"))),
              sexp(al_sym("y"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("py"))),
              sexp(
                al_sym("vs"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}), al_sym("sc"))
              ),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("nf"), int64_t{2}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                al_sym("d"),
                int64_t{0},
                sexp(
                  al_sym("vfma"),
                  al_sym("vs"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("x"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("y"),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                al_sym("d"),
                int64_t{32},
                sexp(
                  al_sym("vfma"),
                  al_sym("vs"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("x"),
                    int64_t{32}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("y"),
                    int64_t{32}
                  )
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                al_sym("d"),
                int64_t{64},
                sexp(
                  al_sym("vfma"),
                  al_sym("vs"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("x"),
                    int64_t{64}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("y"),
                    int64_t{64}
                  )
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                al_sym("d"),
                int64_t{96},
                sexp(
                  al_sym("vfma"),
                  al_sym("vs"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("x"),
                    int64_t{96}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("y"),
                    int64_t{96}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), int64_t{128})),
              sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), int64_t{128})),
              sexp(al_sym("set!"), al_sym("y"), sexp(al_sym("ptr+"), al_sym("y"), int64_t{128})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("and"), al_sym("nf"), int64_t{3})),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                al_sym("d"),
                int64_t{0},
                sexp(
                  al_sym("vfma"),
                  al_sym("vs"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("x"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("y"),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("y"), sexp(al_sym("ptr+"), al_sym("y"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("vzeroupper")),
            sexp(al_sym("set!"), al_sym("k"), al_sym("nu")),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{0},
                sexp(
                  al_sym("fadd"),
                  sexp(
                    al_sym("fmul"),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{0}),
                    al_sym("sc")
                  ),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{0})
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("y"), sexp(al_sym("ptr+"), al_sym("y"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
              sexp(al_sym("x"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("px"))),
              sexp(al_sym("y"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("py"))),
              sexp(
                al_sym("vs"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}), al_sym("sc"))
              ),
              sexp(al_sym("k"), al_sym("i64"), al_sym("nf"))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("y0"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("y"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("y1"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("y"),
                      int64_t{16}
                    )
                  ),
                  sexp(
                    al_sym("x0"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("x"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("x1"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("x"),
                      int64_t{16}
                    )
                  ),
                  sexp(
                    al_sym("r0"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(al_sym("vfma"), al_sym("vs"), al_sym("x0"), al_sym("y0"))
                  ),
                  sexp(
                    al_sym("r1"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(al_sym("vfma"), al_sym("vs"), al_sym("x1"), al_sym("y1"))
                  )
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  al_sym("d"),
                  int64_t{0},
                  al_sym("r0")
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  al_sym("d"),
                  int64_t{16},
                  al_sym("r1")
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("y"), sexp(al_sym("ptr+"), al_sym("y"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("set!"), al_sym("k"), al_sym("nu")),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{0},
                sexp(
                  al_sym("fadd"),
                  sexp(
                    al_sym("fmul"),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{0}),
                    al_sym("sc")
                  ),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{0})
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("y"), sexp(al_sym("ptr+"), al_sym("y"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), al_sym("res")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1x_f64_axpy_sse",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("px"), al_sym("i64")),
        sexp(al_sym("py"), al_sym("i64")),
        sexp(al_sym("nu"), al_sym("i64")),
        sexp(al_sym("sc"), al_sym("f64")),
        sexp(al_sym("res"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
              sexp(al_sym("x"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("px"))),
              sexp(al_sym("y"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("py"))),
              sexp(
                al_sym("vs"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}), al_sym("sc"))
              ),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("nu"), int64_t{1}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                al_sym("d"),
                int64_t{0},
                sexp(
                  al_sym("vadd"),
                  sexp(
                    al_sym("vmul"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("x"),
                      int64_t{0}
                    ),
                    al_sym("vs")
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("y"),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("ptr+"), al_sym("d"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("ptr+"), al_sym("x"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("y"), sexp(al_sym("ptr+"), al_sym("y"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("nu"), int64_t{1}), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                al_sym("d"),
                int64_t{0},
                sexp(
                  al_sym("fadd"),
                  sexp(
                    al_sym("fmul"),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("x"), int64_t{0}),
                    al_sym("sc")
                  ),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("y"), int64_t{0})
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), al_sym("res")))
      )
    )
  );
}

/// Part 5 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
/// `rt_w1x_f32_sum_avx`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_simd_part_05() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1x_f32_sum_avx",
      sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("y0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("y1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("y2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("y3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(al_sym("cur"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-16})),
              sexp(al_sym("lim32"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-32})),
              sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim32")),
              sexp(
                al_sym("set!"),
                al_sym("y0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("y0"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("cur"),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y1"),
                sexp(
                  al_sym("vadd"),
                  al_sym("y1"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("cur"),
                      int64_t{16}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y2"),
                sexp(
                  al_sym("vadd"),
                  al_sym("y2"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("cur"),
                      int64_t{32}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y3"),
                sexp(
                  al_sym("vadd"),
                  al_sym("y3"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("cur"),
                      int64_t{48}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("y0"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("cur"),
                      int64_t{64}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y1"),
                sexp(
                  al_sym("vadd"),
                  al_sym("y1"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("cur"),
                      int64_t{80}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y2"),
                sexp(
                  al_sym("vadd"),
                  al_sym("y2"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("cur"),
                      int64_t{96}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y3"),
                sexp(
                  al_sym("vadd"),
                  al_sym("y3"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("cur"),
                      int64_t{112}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{128})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{32}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("y0"),
                  sexp(
                    al_sym("vadd"),
                    al_sym("y0"),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("cur"),
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("y1"),
                  sexp(
                    al_sym("vadd"),
                    al_sym("y1"),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("cur"),
                        int64_t{16}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("y2"),
                  sexp(
                    al_sym("vadd"),
                    al_sym("y2"),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("cur"),
                        int64_t{32}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("y3"),
                  sexp(
                    al_sym("vadd"),
                    al_sym("y3"),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("cur"),
                        int64_t{48}
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{64})),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
              )
            ),
            sexp(al_sym("set!"), al_sym("y0"), sexp(al_sym("vadd"), al_sym("y0"), al_sym("y1"))),
            sexp(al_sym("set!"), al_sym("y2"), sexp(al_sym("vadd"), al_sym("y2"), al_sym("y3"))),
            sexp(al_sym("set!"), al_sym("y0"), sexp(al_sym("vadd"), al_sym("y0"), al_sym("y2"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("y0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("y0"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("cur"),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("hi"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(
                    al_sym("vget"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("y0"),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("lo"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(
                    al_sym("vget"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("y0"),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("vzeroupper")),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("fadd"),
                  sexp(
                    al_sym("fadd"),
                    sexp(
                      al_sym("fadd"),
                      sexp(
                        al_sym("fadd"),
                        al_sym("acc"),
                        sexp(al_sym("vget"), al_sym("f64"), al_sym("lo"), int64_t{0})
                      ),
                      sexp(al_sym("vget"), al_sym("f64"), al_sym("lo"), int64_t{1})
                    ),
                    sexp(al_sym("vget"), al_sym("f64"), al_sym("hi"), int64_t{0})
                  ),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("hi"), int64_t{1})
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("fadd"),
                  al_sym("acc"),
                  sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("cur"), int64_t{0}))
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("acc"))
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("a0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("a1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("a2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("a3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(al_sym("cur"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-16})),
              sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
              sexp(
                al_sym("set!"),
                al_sym("a0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("a0"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cur"),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("b0"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cur"),
                      int64_t{8}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a1"),
                sexp(
                  al_sym("vadd"),
                  al_sym("a1"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cur"),
                      int64_t{16}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b1"),
                sexp(
                  al_sym("vadd"),
                  al_sym("b1"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cur"),
                      int64_t{24}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a2"),
                sexp(
                  al_sym("vadd"),
                  al_sym("a2"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cur"),
                      int64_t{32}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b2"),
                sexp(
                  al_sym("vadd"),
                  al_sym("b2"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cur"),
                      int64_t{40}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a3"),
                sexp(
                  al_sym("vadd"),
                  al_sym("a3"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cur"),
                      int64_t{48}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b3"),
                sexp(
                  al_sym("vadd"),
                  al_sym("b3"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cur"),
                      int64_t{56}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
            ),
            sexp(al_sym("set!"), al_sym("a0"), sexp(al_sym("vadd"), al_sym("a0"), al_sym("a1"))),
            sexp(al_sym("set!"), al_sym("b0"), sexp(al_sym("vadd"), al_sym("b0"), al_sym("b1"))),
            sexp(al_sym("set!"), al_sym("a2"), sexp(al_sym("vadd"), al_sym("a2"), al_sym("a3"))),
            sexp(al_sym("set!"), al_sym("b2"), sexp(al_sym("vadd"), al_sym("b2"), al_sym("b3"))),
            sexp(al_sym("set!"), al_sym("a0"), sexp(al_sym("vadd"), al_sym("a0"), al_sym("a2"))),
            sexp(al_sym("set!"), al_sym("b0"), sexp(al_sym("vadd"), al_sym("b0"), al_sym("b2"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("a0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("a0"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cur"),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("b0"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cur"),
                      int64_t{8}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(
                al_sym("fadd"),
                sexp(
                  al_sym("fadd"),
                  sexp(
                    al_sym("fadd"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("acc"),
                      sexp(al_sym("vget"), al_sym("f64"), al_sym("a0"), int64_t{0})
                    ),
                    sexp(al_sym("vget"), al_sym("f64"), al_sym("a0"), int64_t{1})
                  ),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("b0"), int64_t{0})
                ),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("b0"), int64_t{1})
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("fadd"),
                  al_sym("acc"),
                  sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("cur"), int64_t{0}))
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("acc"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), sexp(al_sym("f"), 0.0)))
      )
    )
  );
}

/// Part 6 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
/// `rt_w1x_f32_dot_avx`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_simd_part_06() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1x_f32_dot_avx",
      sexp(
        sexp(al_sym("pa"), al_sym("i64")),
        sexp(al_sym("pb"), al_sym("i64")),
        sexp(al_sym("m"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("y0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("y1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("y2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("y3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(al_sym("ca"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa"))),
              sexp(al_sym("cb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb"))),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-16})),
              sexp(al_sym("lim32"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-32})),
              sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim32")),
              sexp(
                al_sym("set!"),
                al_sym("y0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{0}
                    )
                  ),
                  al_sym("y0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{16}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{16}
                    )
                  ),
                  al_sym("y1")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y2"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{32}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{32}
                    )
                  ),
                  al_sym("y2")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y3"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{48}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{48}
                    )
                  ),
                  al_sym("y3")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{64}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{64}
                    )
                  ),
                  al_sym("y0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{80}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{80}
                    )
                  ),
                  al_sym("y1")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y2"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{96}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{96}
                    )
                  ),
                  al_sym("y2")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y3"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{112}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{112}
                    )
                  ),
                  al_sym("y3")
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{128})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{128})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{32}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("y0"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("ca"),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("cb"),
                        int64_t{0}
                      )
                    ),
                    al_sym("y0")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("y1"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("ca"),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("cb"),
                        int64_t{16}
                      )
                    ),
                    al_sym("y1")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("y2"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("ca"),
                        int64_t{32}
                      )
                    ),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("cb"),
                        int64_t{32}
                      )
                    ),
                    al_sym("y2")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("y3"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("ca"),
                        int64_t{48}
                      )
                    ),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("cb"),
                        int64_t{48}
                      )
                    ),
                    al_sym("y3")
                  )
                ),
                sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{64})),
                sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{64})),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
              )
            ),
            sexp(al_sym("set!"), al_sym("y0"), sexp(al_sym("vadd"), al_sym("y0"), al_sym("y1"))),
            sexp(al_sym("set!"), al_sym("y2"), sexp(al_sym("vadd"), al_sym("y2"), al_sym("y3"))),
            sexp(al_sym("set!"), al_sym("y0"), sexp(al_sym("vadd"), al_sym("y0"), al_sym("y2"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("y0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{0}
                    )
                  ),
                  al_sym("y0")
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("hi"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(
                    al_sym("vget"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("y0"),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("lo"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(
                    al_sym("vget"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("y0"),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("vzeroupper")),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("fadd"),
                  sexp(
                    al_sym("fadd"),
                    sexp(
                      al_sym("fadd"),
                      sexp(
                        al_sym("fadd"),
                        al_sym("acc"),
                        sexp(al_sym("vget"), al_sym("f64"), al_sym("lo"), int64_t{0})
                      ),
                      sexp(al_sym("vget"), al_sym("f64"), al_sym("lo"), int64_t{1})
                    ),
                    sexp(al_sym("vget"), al_sym("f64"), al_sym("hi"), int64_t{0})
                  ),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("hi"), int64_t{1})
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("fadd"),
                  al_sym("acc"),
                  sexp(
                    al_sym("fmul"),
                    sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("ca"), int64_t{0})),
                    sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("cb"), int64_t{0}))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("acc"))
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("a0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("a1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("a2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("a3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(al_sym("ca"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa"))),
              sexp(al_sym("cb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb"))),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-16})),
              sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
              sexp(
                al_sym("set!"),
                al_sym("a0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{0}
                    )
                  ),
                  al_sym("a0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{8}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{8}
                    )
                  ),
                  al_sym("b0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{16}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{16}
                    )
                  ),
                  al_sym("a1")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{24}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{24}
                    )
                  ),
                  al_sym("b1")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a2"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{32}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{32}
                    )
                  ),
                  al_sym("a2")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b2"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{40}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{40}
                    )
                  ),
                  al_sym("b2")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a3"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{48}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{48}
                    )
                  ),
                  al_sym("a3")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b3"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{56}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{56}
                    )
                  ),
                  al_sym("b3")
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
            ),
            sexp(al_sym("set!"), al_sym("a0"), sexp(al_sym("vadd"), al_sym("a0"), al_sym("a1"))),
            sexp(al_sym("set!"), al_sym("b0"), sexp(al_sym("vadd"), al_sym("b0"), al_sym("b1"))),
            sexp(al_sym("set!"), al_sym("a2"), sexp(al_sym("vadd"), al_sym("a2"), al_sym("a3"))),
            sexp(al_sym("set!"), al_sym("b2"), sexp(al_sym("vadd"), al_sym("b2"), al_sym("b3"))),
            sexp(al_sym("set!"), al_sym("a0"), sexp(al_sym("vadd"), al_sym("a0"), al_sym("a2"))),
            sexp(al_sym("set!"), al_sym("b0"), sexp(al_sym("vadd"), al_sym("b0"), al_sym("b2"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("a0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{0}
                    )
                  ),
                  al_sym("a0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{8}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{8}
                    )
                  ),
                  al_sym("b0")
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(
                al_sym("fadd"),
                sexp(
                  al_sym("fadd"),
                  sexp(
                    al_sym("fadd"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("acc"),
                      sexp(al_sym("vget"), al_sym("f64"), al_sym("a0"), int64_t{0})
                    ),
                    sexp(al_sym("vget"), al_sym("f64"), al_sym("a0"), int64_t{1})
                  ),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("b0"), int64_t{0})
                ),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("b0"), int64_t{1})
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("fadd"),
                  al_sym("acc"),
                  sexp(
                    al_sym("fmul"),
                    sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("ca"), int64_t{0})),
                    sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("cb"), int64_t{0}))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("acc"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), sexp(al_sym("f"), 0.0)))
      )
    )
  );
}

/// Part 7 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
/// `rt_w1x_i32_sum_avx` .. `rt_w1x_find_byte_avx` (3 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_simd_part_07() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1x_i32_sum_avx",
      sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("s0"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("i64"), int64_t{4}))
              ),
              sexp(
                al_sym("s1"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("i64"), int64_t{4}))
              ),
              sexp(
                al_sym("s2"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("i64"), int64_t{4}))
              ),
              sexp(
                al_sym("s3"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("i64"), int64_t{4}))
              ),
              sexp(al_sym("c"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{4})),
              sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32})),
              sexp(al_sym("s"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("s0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("s0"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                      al_sym("c"),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("s1"),
                sexp(
                  al_sym("vadd"),
                  al_sym("s1"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                      al_sym("c"),
                      int64_t{16}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("s2"),
                sexp(
                  al_sym("vadd"),
                  al_sym("s2"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                      al_sym("c"),
                      int64_t{32}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("s3"),
                sexp(
                  al_sym("vadd"),
                  al_sym("s3"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                      al_sym("c"),
                      int64_t{48}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("ptr+"), al_sym("c"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("k"),
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("n"), int64_t{2}), int64_t{3})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("s0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("s0"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                      al_sym("c"),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("ptr+"), al_sym("c"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
              al_sym("buf"),
              int64_t{0},
              sexp(
                al_sym("vadd"),
                sexp(al_sym("vadd"), al_sym("s0"), al_sym("s1")),
                sexp(al_sym("vadd"), al_sym("s2"), al_sym("s3"))
              )
            ),
            sexp(al_sym("vzeroupper")),
            sexp(
              al_sym("set!"),
              al_sym("s"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{0}),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{8})
                ),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{16}),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{24})
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("and"), al_sym("n"), int64_t{3})),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("s"),
                sexp(
                  al_sym("+"),
                  al_sym("s"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("c"), int64_t{0})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("ptr+"), al_sym("c"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("s"))
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("s0"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("i64"), int64_t{2}))
              ),
              sexp(
                al_sym("s1"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("i64"), int64_t{2}))
              ),
              sexp(
                al_sym("s2"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("i64"), int64_t{2}))
              ),
              sexp(
                al_sym("s3"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("i64"), int64_t{2}))
              ),
              sexp(al_sym("c"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{3})),
              sexp(al_sym("s"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("s0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("s0"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{2}),
                      al_sym("c"),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("s1"),
                sexp(
                  al_sym("vadd"),
                  al_sym("s1"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{2}),
                      al_sym("c"),
                      int64_t{8}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("s2"),
                sexp(
                  al_sym("vadd"),
                  al_sym("s2"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{2}),
                      al_sym("c"),
                      int64_t{16}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("s3"),
                sexp(
                  al_sym("vadd"),
                  al_sym("s3"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{2}),
                      al_sym("c"),
                      int64_t{24}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("ptr+"), al_sym("c"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("s"),
              sexp(
                al_sym("vred"),
                al_sym("add"),
                sexp(
                  al_sym("vadd"),
                  sexp(al_sym("vadd"), al_sym("s0"), al_sym("s1")),
                  sexp(al_sym("vadd"), al_sym("s2"), al_sym("s3"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("and"), al_sym("n"), int64_t{7})),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("s"),
                sexp(
                  al_sym("+"),
                  al_sym("s"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("c"), int64_t{0})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("ptr+"), al_sym("c"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("s"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{0}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1x_eq_bytes",
      sexp(
        sexp(al_sym("pa"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("pb"), al_sym("i64")),
        sexp(al_sym("lb"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("n"), al_sym("lb")),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("pa"), al_sym("pb")),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("n"), int64_t{16}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa"))),
                sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb")))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("n"), int64_t{32}),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("select"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("veq"),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("a"),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("b"),
                              int64_t{0}
                            )
                          )
                        ),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("veq"),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("a"),
                              sexp(al_sym("-"), al_sym("n"), int64_t{16})
                            ),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("b"),
                              sexp(al_sym("-"), al_sym("n"), int64_t{16})
                            )
                          )
                        )
                      ),
                      int64_t{65535}
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("n"), int64_t{64}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                      int64_t{0}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("tailcall"), "rt_w1x_eq_bytes_avx", al_sym("pa"), al_sym("pb"), al_sym("n"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("a0"), al_sym("ptr"), al_sym("a")),
                  sexp(al_sym("b0"), al_sym("ptr"), al_sym("b")),
                  sexp(
                    al_sym("k"),
                    al_sym("i64"),
                    sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("n"), int64_t{1}), int64_t{5})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("a"),
                            sexp(al_sym("-"), al_sym("n"), int64_t{32})
                          ),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("b"),
                            sexp(al_sym("-"), al_sym("n"), int64_t{32})
                          )
                        )
                      ),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("a"),
                            sexp(al_sym("-"), al_sym("n"), int64_t{16})
                          ),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("b"),
                            sexp(al_sym("-"), al_sym("n"), int64_t{16})
                          )
                        )
                      )
                    ),
                    int64_t{65535}
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym(">"), al_sym("k"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("veq"),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("a"),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("b"),
                              int64_t{0}
                            )
                          )
                        ),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("veq"),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("a"),
                              int64_t{16}
                            ),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("b"),
                              int64_t{16}
                            )
                          )
                        )
                      ),
                      int64_t{65535}
                    ),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(al_sym("set!"), al_sym("a"), sexp(al_sym("ptr+"), al_sym("a"), int64_t{32})),
                  sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("ptr+"), al_sym("b"), int64_t{32})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
                ),
                sexp(al_sym("ret"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa"))),
              sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("n"), int64_t{8}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("select"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("xor"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{0}),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("b"), int64_t{0})
                      ),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("a"),
                          sexp(al_sym("-"), al_sym("n"), int64_t{8})
                        ),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("b"),
                          sexp(al_sym("-"), al_sym("n"), int64_t{8})
                        )
                      )
                    ),
                    int64_t{0}
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("n"), int64_t{4}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("select"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), al_sym("a"), int64_t{0})
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), al_sym("b"), int64_t{0})
                        )
                      ),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i32"),
                            al_sym("a"),
                            sexp(al_sym("-"), al_sym("n"), int64_t{4})
                          )
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i32"),
                            al_sym("b"),
                            sexp(al_sym("-"), al_sym("n"), int64_t{4})
                          )
                        )
                      )
                    ),
                    int64_t{0}
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("n"), int64_t{2}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("select"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i16"), al_sym("a"), int64_t{0})
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i16"), al_sym("b"), int64_t{0})
                        )
                      ),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i16"),
                            al_sym("a"),
                            sexp(al_sym("-"), al_sym("n"), int64_t{2})
                          )
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i16"),
                            al_sym("b"),
                            sexp(al_sym("-"), al_sym("n"), int64_t{2})
                          )
                        )
                      )
                    ),
                    int64_t{0}
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("n"), int64_t{1}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("select"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("a"), int64_t{0})
                    ),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("b"), int64_t{0})
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("ret"), int64_t{1})
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{0}))
      )
    )
  );
}

/// Part 7b of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
/// `rt_w1x_find_byte_avx`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_simd_part_07b() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1x_find_byte_avx",
      sexp(
        sexp(al_sym("sp"), al_sym("ptr")),
        sexp(al_sym("start"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64")),
        sexp(al_sym("target"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("tv"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{32}), al_sym("target"))
              ),
              sexp(al_sym("cur"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("sp"), al_sym("start"))),
              sexp(
                al_sym("m0"),
                al_sym("i64"),
                sexp(
                  al_sym("vmask"),
                  sexp(
                    al_sym("veq"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                      al_sym("cur"),
                      int64_t{0}
                    ),
                    al_sym("tv")
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("m0"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("vzeroupper")),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("fix-word"),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("+"), al_sym("start"), sexp(al_sym("ctz"), al_sym("m0"))),
                      int64_t{3}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("m1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("vmask"),
                    sexp(
                      al_sym("veq"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                        al_sym("cur"),
                        int64_t{32}
                      ),
                      al_sym("tv")
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("m1"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("vzeroupper")),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("fix-word"),
                      sexp(
                        al_sym("shl"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("+"), al_sym("start"), int64_t{32}),
                          sexp(al_sym("ctz"), al_sym("m1"))
                        ),
                        int64_t{3}
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{64})),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("start"), int64_t{96}), al_sym("slen")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("m2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("vmask"),
                      sexp(
                        al_sym("veq"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                          al_sym("cur"),
                          int64_t{0}
                        ),
                        al_sym("tv")
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("m2"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("vzeroupper")),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("fix-word"),
                        sexp(
                          al_sym("shl"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("+"), al_sym("start"), int64_t{64}),
                            sexp(al_sym("ctz"), al_sym("m2"))
                          ),
                          int64_t{3}
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{32}))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("k"),
                  al_sym("i64"),
                  sexp(
                    al_sym("shr"),
                    sexp(
                      al_sym("-"),
                      al_sym("slen"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("ptr->i64"), al_sym("cur")),
                        sexp(al_sym("ptr->i64"), al_sym("sp"))
                      )
                    ),
                    int64_t{7}
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym(">"), al_sym("k"), int64_t{0}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("e01"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                      sexp(
                        al_sym("vor"),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                            al_sym("cur"),
                            int64_t{0}
                          ),
                          al_sym("tv")
                        ),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                            al_sym("cur"),
                            int64_t{32}
                          ),
                          al_sym("tv")
                        )
                      )
                    ),
                    sexp(
                      al_sym("e23"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                      sexp(
                        al_sym("vor"),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                            al_sym("cur"),
                            int64_t{64}
                          ),
                          al_sym("tv")
                        ),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                            al_sym("cur"),
                            int64_t{96}
                          ),
                          al_sym("tv")
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("vmask"), sexp(al_sym("vor"), al_sym("e01"), al_sym("e23"))),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), sexp(al_sym("vmask"), al_sym("e01")), int64_t{0}),
                        sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{64}))
                      ),
                      sexp(al_sym("break"))
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{128})),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("pos"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("ptr->i64"), al_sym("cur")),
                    sexp(al_sym("ptr->i64"), al_sym("sp"))
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{32}), al_sym("slen")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("m"),
                      al_sym("i64"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                            al_sym("sp"),
                            al_sym("pos")
                          ),
                          al_sym("tv")
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("vzeroupper")),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("fix-word"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m"))),
                            int64_t{3}
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{32}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{32})),
                    sexp(
                      al_sym("hm"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_hmask"))
                      )
                    ),
                    sexp(
                      al_sym("m"),
                      al_sym("i64"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("veq"),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                              al_sym("sp"),
                              al_sym("last")
                            ),
                            al_sym("tv")
                          )
                        ),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("hm"),
                          sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("pos"), al_sym("last")), int64_t{3})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("vzeroupper")),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("fix-word"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("+"), al_sym("last"), sexp(al_sym("ctz"), al_sym("m"))),
                            int64_t{3}
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("vzeroupper")),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8})))
      )
    )
  );
}

/// Part 8 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
/// `rt_w1x_find_byte_sse`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_simd_part_08() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1x_find_byte_sse",
      sexp(
        sexp(al_sym("sp"), al_sym("ptr")),
        sexp(al_sym("start"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64")),
        sexp(al_sym("target"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), al_sym("start")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rem"), int64_t{8}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("pos"), al_sym("i64"), al_sym("start"))),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                      ),
                      al_sym("target")
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
                ),
                sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rem"), int64_t{16}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("ones"), al_sym("i64"), int64_t{72340172838076673LL}),
                  sexp(al_sym("highs"), al_sym("i64"), int64_t{-9187201950435737472LL}),
                  sexp(al_sym("pat"), al_sym("i64"), sexp(al_sym("*"), al_sym("target"), al_sym("ones"))),
                  sexp(
                    al_sym("x0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("start")),
                      al_sym("pat")
                    )
                  ),
                  sexp(
                    al_sym("hz0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("-"), al_sym("x0"), al_sym("ones")),
                        sexp(al_sym("xor"), al_sym("x0"), int64_t{-1})
                      ),
                      al_sym("highs")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("hz0"), int64_t{0}),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("fix-word"),
                      sexp(
                        al_sym("shl"),
                        sexp(
                          al_sym("+"),
                          al_sym("start"),
                          sexp(al_sym("shr"), sexp(al_sym("ctz"), al_sym("hz0")), int64_t{3})
                        ),
                        int64_t{3}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("last8"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{8})),
                    sexp(
                      al_sym("x1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("xor"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("last8")),
                        al_sym("pat")
                      )
                    ),
                    sexp(
                      al_sym("hz1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("-"), al_sym("x1"), al_sym("ones")),
                          sexp(al_sym("xor"), al_sym("x1"), int64_t{-1})
                        ),
                        al_sym("highs")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("hz1"), int64_t{0}),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("fix-word"),
                        sexp(
                          al_sym("shl"),
                          sexp(
                            al_sym("+"),
                            al_sym("last8"),
                            sexp(al_sym("shr"), sexp(al_sym("ctz"), al_sym("hz1")), int64_t{3})
                          ),
                          int64_t{3}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("tv"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), al_sym("target"))
                ),
                sexp(al_sym("cur"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("sp"), al_sym("start"))),
                sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("rem"), int64_t{5}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("k"), int64_t{0}),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("=="), int64_t{0}, int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("m"),
                        al_sym("i64"),
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("vmask"),
                            sexp(
                              al_sym("veq"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                al_sym("cur"),
                                int64_t{0}
                              ),
                              al_sym("tv")
                            )
                          ),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("vmask"),
                              sexp(
                                al_sym("veq"),
                                sexp(
                                  al_sym("vload"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("cur"),
                                  int64_t{16}
                                ),
                                al_sym("tv")
                              )
                            ),
                            int64_t{16}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("fix-word"),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("+"),
                              sexp(
                                al_sym("-"),
                                sexp(al_sym("ptr->i64"), al_sym("cur")),
                                sexp(al_sym("ptr->i64"), al_sym("sp"))
                              ),
                              sexp(al_sym("ctz"), al_sym("m"))
                            ),
                            int64_t{3}
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{32})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1})),
                  sexp(al_sym("if"), sexp(al_sym("=="), al_sym("k"), int64_t{0}), sexp(al_sym("break")))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("pos"),
                    al_sym("i64"),
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("ptr->i64"), al_sym("cur")),
                      sexp(al_sym("ptr->i64"), al_sym("sp"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("m"),
                        al_sym("i64"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("veq"),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("cur"),
                              int64_t{0}
                            ),
                            al_sym("tv")
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("fix-word"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m"))),
                            int64_t{3}
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{16})),
                      sexp(
                        al_sym("hm"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_hmask"))
                        )
                      ),
                      sexp(
                        al_sym("m"),
                        al_sym("i64"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("vmask"),
                            sexp(
                              al_sym("veq"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                al_sym("sp"),
                                al_sym("last")
                              ),
                              al_sym("tv")
                            )
                          ),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            al_sym("hm"),
                            sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("pos"), al_sym("last")), int64_t{3})
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("fix-word"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("+"), al_sym("last"), sexp(al_sym("ctz"), al_sym("m"))),
                            int64_t{3}
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
              )
            )
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), sexp(al_sym("+"), al_sym("start"), int64_t{16}), al_sym("slen")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("pos"), al_sym("i64"), al_sym("start"))),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                    ),
                    al_sym("target")
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                  )
                ),
                sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
              ),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("tv"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), al_sym("target"))
              ),
              sexp(al_sym("cur"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("sp"), al_sym("start"))),
              sexp(
                al_sym("k"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("slen"), al_sym("start")), int64_t{5})
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("e0"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("veq"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("cur"),
                        int64_t{0}
                      ),
                      al_sym("tv")
                    )
                  ),
                  sexp(
                    al_sym("e1"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("veq"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("cur"),
                        int64_t{16}
                      ),
                      al_sym("tv")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("vred"), al_sym("min"), sexp(al_sym("vor"), al_sym("e0"), al_sym("e1"))),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("at"),
                        al_sym("i64"),
                        sexp(
                          al_sym("-"),
                          sexp(al_sym("ptr->i64"), al_sym("cur")),
                          sexp(al_sym("ptr->i64"), al_sym("sp"))
                        )
                      ),
                      sexp(al_sym("m0"), al_sym("i64"), sexp(al_sym("vmask"), al_sym("e0")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("m0"), int64_t{0}),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("fix-word"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("+"), al_sym("at"), sexp(al_sym("ctz"), al_sym("m0"))),
                            int64_t{3}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("fix-word"),
                        sexp(
                          al_sym("shl"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("+"), al_sym("at"), int64_t{16}),
                            sexp(al_sym("ctz"), sexp(al_sym("vmask"), al_sym("e1")))
                          ),
                          int64_t{3}
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("pos"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("ptr->i64"), al_sym("cur")),
                    sexp(al_sym("ptr->i64"), al_sym("sp"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("e"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(
                        al_sym("veq"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("cur"),
                          int64_t{0}
                        ),
                        al_sym("tv")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("vred"), al_sym("min"), al_sym("e")), int64_t{0}),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("fix-word"),
                        sexp(
                          al_sym("shl"),
                          sexp(
                            al_sym("+"),
                            al_sym("pos"),
                            sexp(al_sym("ctz"), sexp(al_sym("vmask"), al_sym("e")))
                          ),
                          int64_t{3}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{16})),
                    sexp(
                      al_sym("hm"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_hmask"))
                      )
                    ),
                    sexp(
                      al_sym("m"),
                      al_sym("i64"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("veq"),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("sp"),
                              al_sym("last")
                            ),
                            al_sym("tv")
                          )
                        ),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("hm"),
                          sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("pos"), al_sym("last")), int64_t{3})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("fix-word"),
                        sexp(
                          al_sym("shl"),
                          sexp(al_sym("+"), al_sym("last"), sexp(al_sym("ctz"), al_sym("m"))),
                          int64_t{3}
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8})))
      )
    )
  );
}

/// Part 8b of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
/// `rt_w1x_skip_ws_avx`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_simd_part_08b() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1x_skip_ws_avx",
      sexp(
        sexp(al_sym("sp"), al_sym("ptr")),
        sexp(al_sym("pos"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("tb"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_ws")))
              ),
              sexp(
                al_sym("k0"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                  al_sym("tb"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("k1"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                  al_sym("tb"),
                  int64_t{32}
                )
              ),
              sexp(
                al_sym("k2"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                  al_sym("tb"),
                  int64_t{64}
                )
              ),
              sexp(
                al_sym("k3"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                  al_sym("tb"),
                  int64_t{96}
                )
              ),
              sexp(al_sym("all"), al_sym("i64"), int64_t{4294967295LL}),
              sexp(al_sym("cur"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("sp"), al_sym("pos"))),
              sexp(
                al_sym("k"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("slen"), al_sym("pos")), int64_t{6})
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("v0"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                      al_sym("cur"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("v1"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                      al_sym("cur"),
                      int64_t{32}
                    )
                  ),
                  sexp(
                    al_sym("m0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("vmask"),
                      sexp(
                        al_sym("vor"),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("veq"), al_sym("v0"), al_sym("k0")),
                          sexp(al_sym("veq"), al_sym("v0"), al_sym("k1"))
                        ),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("veq"), al_sym("v0"), al_sym("k2")),
                          sexp(al_sym("veq"), al_sym("v0"), al_sym("k3"))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("m1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("vmask"),
                      sexp(
                        al_sym("vor"),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("veq"), al_sym("v1"), al_sym("k0")),
                          sexp(al_sym("veq"), al_sym("v1"), al_sym("k1"))
                        ),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("veq"), al_sym("v1"), al_sym("k2")),
                          sexp(al_sym("veq"), al_sym("v1"), al_sym("k3"))
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("m0"), al_sym("m1")), al_sym("all")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("at"),
                        al_sym("i64"),
                        sexp(
                          al_sym("-"),
                          sexp(al_sym("ptr->i64"), al_sym("cur")),
                          sexp(al_sym("ptr->i64"), al_sym("sp"))
                        )
                      )
                    ),
                    sexp(al_sym("vzeroupper")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("m0"), al_sym("all")),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("fix-word"),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("+"),
                              al_sym("at"),
                              sexp(al_sym("ctz"), sexp(al_sym("xor"), al_sym("m0"), al_sym("all")))
                            ),
                            int64_t{3}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("fix-word"),
                        sexp(
                          al_sym("shl"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("+"), al_sym("at"), int64_t{32}),
                            sexp(al_sym("ctz"), sexp(al_sym("xor"), al_sym("m1"), al_sym("all")))
                          ),
                          int64_t{3}
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("pos"),
              sexp(
                al_sym("-"),
                sexp(al_sym("ptr->i64"), al_sym("cur")),
                sexp(al_sym("ptr->i64"), al_sym("sp"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{32}), al_sym("slen")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("v"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                      al_sym("cur"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("vmask"),
                      sexp(
                        al_sym("vor"),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("veq"), al_sym("v"), al_sym("k0")),
                          sexp(al_sym("veq"), al_sym("v"), al_sym("k1"))
                        ),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("veq"), al_sym("v"), al_sym("k2")),
                          sexp(al_sym("veq"), al_sym("v"), al_sym("k3"))
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("m"), al_sym("all")),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("vzeroupper")),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("fix-word"),
                        sexp(
                          al_sym("shl"),
                          sexp(
                            al_sym("+"),
                            al_sym("pos"),
                            sexp(al_sym("ctz"), sexp(al_sym("xor"), al_sym("m"), al_sym("all")))
                          ),
                          int64_t{3}
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{32}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{32})),
                  sexp(
                    al_sym("hm"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_hmask"))
                    )
                  ),
                  sexp(
                    al_sym("v"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                      al_sym("sp"),
                      al_sym("last")
                    )
                  ),
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("vor"),
                            sexp(
                              al_sym("vor"),
                              sexp(al_sym("veq"), al_sym("v"), al_sym("k0")),
                              sexp(al_sym("veq"), al_sym("v"), al_sym("k1"))
                            ),
                            sexp(
                              al_sym("vor"),
                              sexp(al_sym("veq"), al_sym("v"), al_sym("k2")),
                              sexp(al_sym("veq"), al_sym("v"), al_sym("k3"))
                            )
                          )
                        ),
                        al_sym("all")
                      ),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        al_sym("hm"),
                        sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("pos"), al_sym("last")), int64_t{3})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("vzeroupper")),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("fix-word"),
                        sexp(
                          al_sym("shl"),
                          sexp(al_sym("+"), al_sym("last"), sexp(al_sym("ctz"), al_sym("m"))),
                          int64_t{3}
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("vzeroupper")),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
            )
          )
        ),
        sexp(
          al_sym("windows"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("tb"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_ws")))
              ),
              sexp(
                al_sym("k0"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("tb"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("k1"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("tb"),
                  int64_t{32}
                )
              ),
              sexp(
                al_sym("k2"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("tb"),
                  int64_t{64}
                )
              ),
              sexp(
                al_sym("k3"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("tb"),
                  int64_t{96}
                )
              ),
              sexp(al_sym("cur"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("sp"), al_sym("pos")))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("v"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("cur"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("vor"),
                          sexp(
                            al_sym("vor"),
                            sexp(al_sym("veq"), al_sym("v"), al_sym("k0")),
                            sexp(al_sym("veq"), al_sym("v"), al_sym("k1"))
                          ),
                          sexp(
                            al_sym("vor"),
                            sexp(al_sym("veq"), al_sym("v"), al_sym("k2")),
                            sexp(al_sym("veq"), al_sym("v"), al_sym("k3"))
                          )
                        )
                      ),
                      int64_t{65535}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("fix-word"),
                      sexp(
                        al_sym("shl"),
                        sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m"))),
                        int64_t{3}
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{16})),
                  sexp(
                    al_sym("hm"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_hmask"))
                    )
                  ),
                  sexp(
                    al_sym("v"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      al_sym("last")
                    )
                  ),
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("vor"),
                            sexp(
                              al_sym("vor"),
                              sexp(al_sym("veq"), al_sym("v"), al_sym("k0")),
                              sexp(al_sym("veq"), al_sym("v"), al_sym("k1"))
                            ),
                            sexp(
                              al_sym("vor"),
                              sexp(al_sym("veq"), al_sym("v"), al_sym("k2")),
                              sexp(al_sym("veq"), al_sym("v"), al_sym("k3"))
                            )
                          )
                        ),
                        int64_t{65535}
                      ),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        al_sym("hm"),
                        sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("pos"), al_sym("last")), int64_t{3})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("fix-word"),
                      sexp(
                        al_sym("shl"),
                        sexp(al_sym("+"), al_sym("last"), sexp(al_sym("ctz"), al_sym("m"))),
                        int64_t{3}
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
            )
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("tb"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_ws")))
              ),
              sexp(
                al_sym("k0"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("tb"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("k1"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("tb"),
                  int64_t{32}
                )
              ),
              sexp(
                al_sym("k2"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("tb"),
                  int64_t{64}
                )
              ),
              sexp(
                al_sym("k3"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("tb"),
                  int64_t{96}
                )
              ),
              sexp(al_sym("cur"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("sp"), al_sym("pos")))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("v"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("cur"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("w"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vor"),
                      sexp(
                        al_sym("vor"),
                        sexp(al_sym("veq"), al_sym("v"), al_sym("k0")),
                        sexp(al_sym("veq"), al_sym("v"), al_sym("k1"))
                      ),
                      sexp(
                        al_sym("vor"),
                        sexp(al_sym("veq"), al_sym("v"), al_sym("k2")),
                        sexp(al_sym("veq"), al_sym("v"), al_sym("k3"))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("vred"), al_sym("max"), al_sym("w")), int64_t{0}),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("fix-word"),
                      sexp(
                        al_sym("shl"),
                        sexp(
                          al_sym("+"),
                          al_sym("pos"),
                          sexp(
                            al_sym("ctz"),
                            sexp(al_sym("xor"), sexp(al_sym("vmask"), al_sym("w")), int64_t{65535})
                          )
                        ),
                        int64_t{3}
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{16})),
                  sexp(
                    al_sym("hm"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_hmask"))
                    )
                  ),
                  sexp(
                    al_sym("v"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      al_sym("last")
                    )
                  ),
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("vor"),
                            sexp(
                              al_sym("vor"),
                              sexp(al_sym("veq"), al_sym("v"), al_sym("k0")),
                              sexp(al_sym("veq"), al_sym("v"), al_sym("k1"))
                            ),
                            sexp(
                              al_sym("vor"),
                              sexp(al_sym("veq"), al_sym("v"), al_sym("k2")),
                              sexp(al_sym("veq"), al_sym("v"), al_sym("k3"))
                            )
                          )
                        ),
                        int64_t{65535}
                      ),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        al_sym("hm"),
                        sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("pos"), al_sym("last")), int64_t{3})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("fix-word"),
                      sexp(
                        al_sym("shl"),
                        sexp(al_sym("+"), al_sym("last"), sexp(al_sym("ctz"), al_sym("m"))),
                        int64_t{3}
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), sexp(nullptr)))
      )
    )
  );
}

/// Part 9 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
/// `rt_w1x_scan_atom_avx`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_simd_part_09() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1x_scan_atom_avx",
      sexp(
        sexp(al_sym("sp"), al_sym("ptr")),
        sexp(al_sym("pos"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ak"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_atom_k"))
                )
              ),
              sexp(
                al_sym("c45"),
                al_sym("i64"),
                sexp(al_sym("or"), int64_t{45}, sexp(al_sym("and"), al_sym("pos"), int64_t{0}))
              ),
              sexp(
                al_sym("k45"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{32}), al_sym("c45"))
              ),
              sexp(
                al_sym("k59"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                  al_sym("ak"),
                  int64_t{32}
                )
              ),
              sexp(
                al_sym("k96"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                  al_sym("ak"),
                  int64_t{64}
                )
              ),
              sexp(
                al_sym("lut"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lut_delim"))
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{64}), al_sym("slen")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("v0"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                      al_sym("sp"),
                      al_sym("pos")
                    )
                  ),
                  sexp(
                    al_sym("v1"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                      al_sym("sp"),
                      sexp(al_sym("+"), al_sym("pos"), int64_t{32})
                    )
                  ),
                  sexp(
                    al_sym("a0"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                    sexp(
                      al_sym("vor"),
                      sexp(al_sym("vgt"), al_sym("k45"), al_sym("v0")),
                      sexp(
                        al_sym("vor"),
                        sexp(al_sym("veq"), al_sym("v0"), al_sym("k59")),
                        sexp(al_sym("veq"), al_sym("v0"), al_sym("k96"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("a1"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                    sexp(
                      al_sym("vor"),
                      sexp(al_sym("vgt"), al_sym("k45"), al_sym("v1")),
                      sexp(
                        al_sym("vor"),
                        sexp(al_sym("veq"), al_sym("v1"), al_sym("k59")),
                        sexp(al_sym("veq"), al_sym("v1"), al_sym("k96"))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("vmask"), sexp(al_sym("vor"), al_sym("a0"), al_sym("a1"))),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("m0"), al_sym("i64"), sexp(al_sym("vmask"), al_sym("a0")))),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("!="), al_sym("m0"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("idx"),
                            al_sym("i64"),
                            sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m0")))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                al_sym("lut"),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("idx"))
                                )
                              )
                            ),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("vzeroupper")),
                            sexp(
                              al_sym("ret"),
                              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                            )
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("m0"),
                          sexp(al_sym("and"), al_sym("m0"), sexp(al_sym("-"), al_sym("m0"), int64_t{1}))
                        )
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("m1"), al_sym("i64"), sexp(al_sym("vmask"), al_sym("a1")))),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("!="), al_sym("m1"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("idx"),
                              al_sym("i64"),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("+"), al_sym("pos"), int64_t{32}),
                                sexp(al_sym("ctz"), al_sym("m1"))
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("!="),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i8"),
                                  al_sym("lut"),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("idx"))
                                  )
                                )
                              ),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("vzeroupper")),
                              sexp(
                                al_sym("ret"),
                                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                              )
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("m1"),
                            sexp(al_sym("and"), al_sym("m1"), sexp(al_sym("-"), al_sym("m1"), int64_t{1}))
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{64}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{32}), al_sym("slen")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("v"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                      al_sym("sp"),
                      al_sym("pos")
                    )
                  ),
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("vmask"),
                      sexp(
                        al_sym("vor"),
                        sexp(al_sym("vgt"), al_sym("k45"), al_sym("v")),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("veq"), al_sym("v"), al_sym("k59")),
                          sexp(al_sym("veq"), al_sym("v"), al_sym("k96"))
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("idx"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m")))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            al_sym("lut"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("idx"))
                            )
                          )
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("vzeroupper")),
                        sexp(
                          al_sym("ret"),
                          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("m"),
                      sexp(al_sym("and"), al_sym("m"), sexp(al_sym("-"), al_sym("m"), int64_t{1}))
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{32}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{32})),
                  sexp(
                    al_sym("v"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                      al_sym("sp"),
                      al_sym("last")
                    )
                  ),
                  sexp(
                    al_sym("hm"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_hmask"))
                    )
                  ),
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("vgt"), al_sym("k45"), al_sym("v")),
                          sexp(
                            al_sym("vor"),
                            sexp(al_sym("veq"), al_sym("v"), al_sym("k59")),
                            sexp(al_sym("veq"), al_sym("v"), al_sym("k96"))
                          )
                        )
                      ),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        al_sym("hm"),
                        sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("pos"), al_sym("last")), int64_t{3})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("idx"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("last"), sexp(al_sym("ctz"), al_sym("m")))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            al_sym("lut"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("idx"))
                            )
                          )
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("vzeroupper")),
                        sexp(
                          al_sym("ret"),
                          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("m"),
                      sexp(al_sym("and"), al_sym("m"), sexp(al_sym("-"), al_sym("m"), int64_t{1}))
                    )
                  )
                )
              )
            ),
            sexp(al_sym("vzeroupper")),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
            )
          )
        ),
        sexp(
          al_sym("windows"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ak"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_atom_k"))
                )
              ),
              sexp(
                al_sym("k211"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("ak"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("k59"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("ak"),
                  int64_t{32}
                )
              ),
              sexp(
                al_sym("k96"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("ak"),
                  int64_t{64}
                )
              ),
              sexp(
                al_sym("lut"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lut_delim"))
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("v"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      al_sym("pos")
                    )
                  ),
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("vmask"),
                      sexp(
                        al_sym("vor"),
                        sexp(al_sym("vor"), sexp(al_sym("vadd"), al_sym("v"), al_sym("k211")), al_sym("v")),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("veq"), al_sym("v"), al_sym("k59")),
                          sexp(al_sym("veq"), al_sym("v"), al_sym("k96"))
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("idx"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m")))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            al_sym("lut"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("idx"))
                            )
                          )
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("m"),
                      sexp(al_sym("and"), al_sym("m"), sexp(al_sym("-"), al_sym("m"), int64_t{1}))
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{16})),
                  sexp(
                    al_sym("v"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      al_sym("last")
                    )
                  ),
                  sexp(
                    al_sym("hm"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_hmask"))
                    )
                  ),
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("vor"), sexp(al_sym("vadd"), al_sym("v"), al_sym("k211")), al_sym("v")),
                          sexp(
                            al_sym("vor"),
                            sexp(al_sym("veq"), al_sym("v"), al_sym("k59")),
                            sexp(al_sym("veq"), al_sym("v"), al_sym("k96"))
                          )
                        )
                      ),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        al_sym("hm"),
                        sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("pos"), al_sym("last")), int64_t{3})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("idx"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("last"), sexp(al_sym("ctz"), al_sym("m")))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            al_sym("lut"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("idx"))
                            )
                          )
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("m"),
                      sexp(al_sym("and"), al_sym("m"), sexp(al_sym("-"), al_sym("m"), int64_t{1}))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
            )
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ak"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_atom_k"))
                )
              ),
              sexp(
                al_sym("k211"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("ak"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("k59"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("ak"),
                  int64_t{32}
                )
              ),
              sexp(
                al_sym("k96"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("ak"),
                  int64_t{64}
                )
              ),
              sexp(
                al_sym("lut"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lut_delim"))
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("v"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      al_sym("pos")
                    )
                  ),
                  sexp(
                    al_sym("acc"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vor"),
                      sexp(al_sym("vor"), sexp(al_sym("vadd"), al_sym("v"), al_sym("k211")), al_sym("v")),
                      sexp(
                        al_sym("vor"),
                        sexp(al_sym("veq"), al_sym("v"), al_sym("k59")),
                        sexp(al_sym("veq"), al_sym("v"), al_sym("k96"))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), sexp(al_sym("vred"), al_sym("min"), al_sym("acc")), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("vmask"), al_sym("acc")))),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("idx"),
                            al_sym("i64"),
                            sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m")))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                al_sym("lut"),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("idx"))
                                )
                              )
                            ),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("ret"),
                            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("m"),
                          sexp(al_sym("and"), al_sym("m"), sexp(al_sym("-"), al_sym("m"), int64_t{1}))
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{16})),
                  sexp(
                    al_sym("v"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      al_sym("last")
                    )
                  ),
                  sexp(
                    al_sym("hm"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_hmask"))
                    )
                  ),
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("vor"), sexp(al_sym("vadd"), al_sym("v"), al_sym("k211")), al_sym("v")),
                          sexp(
                            al_sym("vor"),
                            sexp(al_sym("veq"), al_sym("v"), al_sym("k59")),
                            sexp(al_sym("veq"), al_sym("v"), al_sym("k96"))
                          )
                        )
                      ),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        al_sym("hm"),
                        sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("pos"), al_sym("last")), int64_t{3})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("idx"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("last"), sexp(al_sym("ctz"), al_sym("m")))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            al_sym("lut"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("idx"))
                            )
                          )
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("m"),
                      sexp(al_sym("and"), al_sym("m"), sexp(al_sym("-"), al_sym("m"), int64_t{1}))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), sexp(nullptr)))
      )
    )
  );
}

/// Returns the register-resident SIMD kernels behind the f64/f32/i32/u8 vector primitives and byte scans. Each keeps the
/// exact lane grouping and reduction order of its portable caller, so results are
/// bit-identical; 256-bit (AVX2) regions end in a single vzeroupper. AArch64 mirrors the AVX2+FMA order
/// (rt_has_avx2_fma = 1): the `_avx` routines carry 128-bit NEON arms of the same order and the 16-byte SSE2 bodies
/// double as NEON arms (xa-air-rt-w1d-a64-shared). Only the x86-64 and aarch64 arms of the callers' `impl` forms reach
/// them, so their portable arms are unreachable stubs.
/// AVX2 range-filter count & write kernels for i32-vec (8/16 lanes per iter via vpcmpgtd + vmovmskps).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_simd_filter_i32() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1x_i32_filter_count_avx",
      sexp(
        sexp(al_sym("vp"), al_sym("ptr")),
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("hi"), al_sym("i64")),
        sexp(al_sym("mn"), al_sym("i64")),
        sexp(al_sym("mx"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("vmn"),
                sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i32"), int64_t{8}), al_sym("mn"))
              ),
              sexp(
                al_sym("vmx"),
                sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i32"), int64_t{8}), al_sym("mx"))
              ),
              sexp(
                al_sym("cur"),
                al_sym("ptr"),
                sexp(al_sym("ptr+"), al_sym("vp"), sexp(al_sym("shl"), al_sym("lo"), int64_t{2}))
              ),
              sexp(al_sym("i"), al_sym("i64"), al_sym("lo")),
              sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("-"), al_sym("hi"), int64_t{15})),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("lim16")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("x0"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("cur"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("x1"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("cur"),
                      int64_t{32}
                    )
                  ),
                  sexp(
                    al_sym("m0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("vgt"), al_sym("vmn"), al_sym("x0")),
                          sexp(al_sym("vgt"), al_sym("x0"), al_sym("vmx"))
                        )
                      ),
                      int64_t{255}
                    )
                  ),
                  sexp(
                    al_sym("m1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("vgt"), al_sym("vmn"), al_sym("x1")),
                          sexp(al_sym("vgt"), al_sym("x1"), al_sym("vmx"))
                        )
                      ),
                      int64_t{255}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("k"),
                  sexp(
                    al_sym("+"),
                    al_sym("k"),
                    sexp(
                      al_sym("popcnt"),
                      sexp(al_sym("or"), al_sym("m0"), sexp(al_sym("shl"), al_sym("m1"), int64_t{8}))
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{64})),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{16}))
              )
            ),
            sexp(al_sym("vzeroupper")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("span"), al_sym("i64"), sexp(al_sym("-"), al_sym("mx"), al_sym("mn")))),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
                sexp(
                  al_sym("set!"),
                  al_sym("k"),
                  sexp(
                    al_sym("+"),
                    al_sym("k"),
                    sexp(
                      al_sym("select"),
                      sexp(
                        al_sym("u<="),
                        sexp(
                          al_sym("-"),
                          sexp(
                            al_sym("sext"),
                            al_sym("i64"),
                            sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("i"), int64_t{4}, int64_t{0})
                          ),
                          al_sym("mn")
                        ),
                        al_sym("span")
                      ),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            ),
            sexp(al_sym("ret"), al_sym("k"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{0}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1x_i32_filter_write_avx",
      sexp(
        sexp(al_sym("vp"), al_sym("ptr")),
        sexp(al_sym("dst"), al_sym("ptr")),
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("hi"), al_sym("i64")),
        sexp(al_sym("mn"), al_sym("i64")),
        sexp(al_sym("mx"), al_sym("i64")),
        sexp(al_sym("k_lim"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("vmn"),
                sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i32"), int64_t{8}), al_sym("mn"))
              ),
              sexp(
                al_sym("vmx"),
                sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i32"), int64_t{8}), al_sym("mx"))
              ),
              sexp(
                al_sym("lut"),
                al_sym("i64"),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_mask8_idx"))
              ),
              sexp(
                al_sym("cur"),
                al_sym("ptr"),
                sexp(al_sym("ptr+"), al_sym("vp"), sexp(al_sym("shl"), al_sym("lo"), int64_t{2}))
              ),
              sexp(al_sym("i"), al_sym("i64"), al_sym("lo")),
              sexp(al_sym("lim8"), al_sym("i64"), sexp(al_sym("-"), al_sym("hi"), int64_t{7})),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("lim8")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("x0"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("cur"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("vgt"), al_sym("vmn"), al_sym("x0")),
                          sexp(al_sym("vgt"), al_sym("x0"), al_sym("vmx"))
                        )
                      ),
                      int64_t{255}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("popcnt"), al_sym("m"))),
                      sexp(
                        al_sym("w"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), al_sym("lut"), sexp(al_sym("shl"), al_sym("m"), int64_t{3}))
                          ),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("k_lim")),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("storex"),
                          al_sym("i32"),
                          al_sym("dst"),
                          al_sym("k"),
                          int64_t{4},
                          int64_t{0},
                          sexp(
                            al_sym("trunc"),
                            al_sym("i32"),
                            sexp(al_sym("+"), al_sym("i"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
                          )
                        ),
                        sexp(
                          al_sym("storex"),
                          al_sym("i32"),
                          al_sym("dst"),
                          al_sym("k"),
                          int64_t{4},
                          int64_t{4},
                          sexp(
                            al_sym("trunc"),
                            al_sym("i32"),
                            sexp(
                              al_sym("+"),
                              al_sym("i"),
                              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{8}), int64_t{7})
                            )
                          )
                        ),
                        sexp(
                          al_sym("storex"),
                          al_sym("i32"),
                          al_sym("dst"),
                          al_sym("k"),
                          int64_t{4},
                          int64_t{8},
                          sexp(
                            al_sym("trunc"),
                            al_sym("i32"),
                            sexp(
                              al_sym("+"),
                              al_sym("i"),
                              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{16}), int64_t{7})
                            )
                          )
                        ),
                        sexp(
                          al_sym("storex"),
                          al_sym("i32"),
                          al_sym("dst"),
                          al_sym("k"),
                          int64_t{4},
                          int64_t{12},
                          sexp(
                            al_sym("trunc"),
                            al_sym("i32"),
                            sexp(
                              al_sym("+"),
                              al_sym("i"),
                              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{24}), int64_t{7})
                            )
                          )
                        ),
                        sexp(
                          al_sym("storex"),
                          al_sym("i32"),
                          al_sym("dst"),
                          al_sym("k"),
                          int64_t{4},
                          int64_t{16},
                          sexp(
                            al_sym("trunc"),
                            al_sym("i32"),
                            sexp(
                              al_sym("+"),
                              al_sym("i"),
                              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{32}), int64_t{7})
                            )
                          )
                        ),
                        sexp(
                          al_sym("storex"),
                          al_sym("i32"),
                          al_sym("dst"),
                          al_sym("k"),
                          int64_t{4},
                          int64_t{20},
                          sexp(
                            al_sym("trunc"),
                            al_sym("i32"),
                            sexp(
                              al_sym("+"),
                              al_sym("i"),
                              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{40}), int64_t{7})
                            )
                          )
                        ),
                        sexp(
                          al_sym("storex"),
                          al_sym("i32"),
                          al_sym("dst"),
                          al_sym("k"),
                          int64_t{4},
                          int64_t{24},
                          sexp(
                            al_sym("trunc"),
                            al_sym("i32"),
                            sexp(
                              al_sym("+"),
                              al_sym("i"),
                              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{48}), int64_t{7})
                            )
                          )
                        ),
                        sexp(
                          al_sym("storex"),
                          al_sym("i32"),
                          al_sym("dst"),
                          al_sym("k"),
                          int64_t{4},
                          int64_t{28},
                          sexp(
                            al_sym("trunc"),
                            al_sym("i32"),
                            sexp(
                              al_sym("+"),
                              al_sym("i"),
                              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{56}), int64_t{7})
                            )
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), al_sym("cnt")))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("rem"), al_sym("i64"), al_sym("cnt"))),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
                          sexp(
                            al_sym("storex"),
                            al_sym("i32"),
                            al_sym("dst"),
                            al_sym("k"),
                            int64_t{4},
                            int64_t{0},
                            sexp(
                              al_sym("trunc"),
                              al_sym("i32"),
                              sexp(al_sym("+"), al_sym("i"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("w"), sexp(al_sym("shr"), al_sym("w"), int64_t{8})),
                          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1})),
                          sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{1}))
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{32})),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
              )
            ),
            sexp(al_sym("vzeroupper")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("span"), al_sym("i64"), sexp(al_sym("-"), al_sym("mx"), al_sym("mn")))),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("u<="),
                    sexp(
                      al_sym("-"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("i"), int64_t{4}, int64_t{0})
                      ),
                      al_sym("mn")
                    ),
                    al_sym("span")
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("storex"),
                      al_sym("i32"),
                      al_sym("dst"),
                      al_sym("k"),
                      int64_t{4},
                      int64_t{0},
                      sexp(al_sym("trunc"), al_sym("i32"), al_sym("i"))
                    ),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            ),
            sexp(al_sym("ret"), al_sym("k"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{0}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1x_i32_mask_range_avx",
      sexp(
        sexp(al_sym("vp"), al_sym("ptr")),
        sexp(al_sym("dst"), al_sym("ptr")),
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("hi"), al_sym("i64")),
        sexp(al_sym("mn"), al_sym("i64")),
        sexp(al_sym("mx"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("vmn"),
                sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i32"), int64_t{8}), al_sym("mn"))
              ),
              sexp(
                al_sym("vmx"),
                sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i32"), int64_t{8}), al_sym("mx"))
              ),
              sexp(
                al_sym("cur"),
                al_sym("ptr"),
                sexp(al_sym("ptr+"), al_sym("vp"), sexp(al_sym("shl"), al_sym("lo"), int64_t{2}))
              ),
              sexp(al_sym("dp"), al_sym("ptr"), al_sym("dst")),
              sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("-"), al_sym("hi"), al_sym("lo"))),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{4}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("x0"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("cur"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("x1"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("cur"),
                      int64_t{32}
                    )
                  ),
                  sexp(
                    al_sym("m0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("vgt"), al_sym("vmn"), al_sym("x0")),
                          sexp(al_sym("vgt"), al_sym("x0"), al_sym("vmx"))
                        )
                      ),
                      int64_t{255}
                    )
                  ),
                  sexp(
                    al_sym("m1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("vgt"), al_sym("vmn"), al_sym("x1")),
                          sexp(al_sym("vgt"), al_sym("x1"), al_sym("vmx"))
                        )
                      ),
                      int64_t{255}
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("dp"),
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i8"), al_sym("m0"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("dp"),
                  int64_t{1},
                  sexp(al_sym("trunc"), al_sym("i8"), al_sym("m1"))
                ),
                sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{2})),
                sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{64})),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
              )
            ),
            sexp(al_sym("vzeroupper")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("rem_b"), al_sym("i64"), sexp(al_sym("and"), al_sym("n"), int64_t{-16})),
                sexp(al_sym("span"), al_sym("i64"), sexp(al_sym("-"), al_sym("mx"), al_sym("mn")))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("rem_b"), al_sym("n")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("b"), al_sym("i64"), int64_t{0}),
                    sexp(al_sym("bit"), al_sym("i64"), int64_t{0}),
                    sexp(
                      al_sym("lim"),
                      al_sym("i64"),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("<"), sexp(al_sym("+"), al_sym("rem_b"), int64_t{8}), al_sym("n")),
                        sexp(al_sym("+"), al_sym("rem_b"), int64_t{8}),
                        al_sym("n")
                      )
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), sexp(al_sym("+"), al_sym("rem_b"), al_sym("bit")), al_sym("lim")),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("u<="),
                        sexp(
                          al_sym("-"),
                          sexp(
                            al_sym("sext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("loadx"),
                              al_sym("i32"),
                              al_sym("vp"),
                              sexp(al_sym("+"), al_sym("lo"), sexp(al_sym("+"), al_sym("rem_b"), al_sym("bit"))),
                              int64_t{4},
                              int64_t{0}
                            )
                          ),
                          al_sym("mn")
                        ),
                        al_sym("span")
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("b"),
                        sexp(al_sym("or"), al_sym("b"), sexp(al_sym("shl"), int64_t{1}, al_sym("bit")))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("bit"), sexp(al_sym("+"), al_sym("bit"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("dp"),
                    int64_t{0},
                    sexp(al_sym("trunc"), al_sym("i8"), al_sym("b"))
                  ),
                  sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{1})),
                  sexp(al_sym("set!"), al_sym("rem_b"), sexp(al_sym("+"), al_sym("rem_b"), int64_t{8}))
                )
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1x_f64_mul_add1_avx",
      sexp(
        sexp(al_sym("pa"), al_sym("ptr")),
        sexp(al_sym("pb"), al_sym("ptr")),
        sexp(al_sym("pd"), al_sym("ptr")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("alpha"), al_sym("f64")),
        sexp(al_sym("one"), al_sym("f64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("va"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}), al_sym("alpha"))
              ),
              sexp(
                al_sym("v1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}), al_sym("one"))
              ),
              sexp(al_sym("ca"), al_sym("ptr"), al_sym("pa")),
              sexp(al_sym("cb"), al_sym("ptr"), al_sym("pb")),
              sexp(al_sym("cd"), al_sym("ptr"), al_sym("pd")),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{3}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("a0"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("a1"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{32}
                    )
                  ),
                  sexp(
                    al_sym("b0"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("b1"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{32}
                    )
                  )
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                  al_sym("cd"),
                  int64_t{0},
                  sexp(
                    al_sym("vmul"),
                    al_sym("a0"),
                    sexp(al_sym("vadd"), al_sym("v1"), sexp(al_sym("vmul"), al_sym("va"), al_sym("b0")))
                  )
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                  al_sym("cd"),
                  int64_t{32},
                  sexp(
                    al_sym("vmul"),
                    al_sym("a1"),
                    sexp(al_sym("vadd"), al_sym("v1"), sexp(al_sym("vmul"), al_sym("va"), al_sym("b1")))
                  )
                ),
                sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{64})),
                sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{64})),
                sexp(al_sym("set!"), al_sym("cd"), sexp(al_sym("ptr+"), al_sym("cd"), int64_t{64})),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
              )
            ),
            sexp(al_sym("vzeroupper")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("and"), al_sym("n"), int64_t{-8}))),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("n")),
                sexp(
                  al_sym("storex"),
                  al_sym("f64"),
                  al_sym("pd"),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{0},
                  sexp(
                    al_sym("fmul"),
                    sexp(al_sym("loadx"), al_sym("f64"), al_sym("pa"), al_sym("i"), int64_t{8}, int64_t{0}),
                    sexp(
                      al_sym("fadd"),
                      1.0,
                      sexp(
                        al_sym("fmul"),
                        al_sym("alpha"),
                        sexp(al_sym("loadx"), al_sym("f64"), al_sym("pb"), al_sym("i"), int64_t{8}, int64_t{0})
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    )
  );
}

/// AVX2 packed-bitmask f64 filter kernels (8 f64s/iter via vcmppd + vmovmskpd, 100% NaN-safe, zero branches!).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_simd_mask_f64() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1x_f64_mask_range_avx",
      sexp(
        sexp(al_sym("vp"), al_sym("ptr")),
        sexp(al_sym("mp"), al_sym("ptr")),
        sexp(al_sym("dp"), al_sym("ptr")),
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("vn"), al_sym("i64")),
        sexp(al_sym("nb"), al_sym("i64")),
        sexp(al_sym("mn"), al_sym("f64")),
        sexp(al_sym("mx"), al_sym("f64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("vmn"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}), al_sym("mn"))
              ),
              sexp(
                al_sym("vmx"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}), al_sym("mx"))
              ),
              sexp(
                al_sym("safe_b"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("vn"), al_sym("lo")), int64_t{3})
              ),
              sexp(
                al_sym("lim_b"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("<"), al_sym("nb"), al_sym("safe_b")),
                  al_sym("nb"),
                  al_sym("safe_b")
                )
              ),
              sexp(al_sym("bi"), al_sym("i64"), int64_t{0}),
              sexp(
                al_sym("cur"),
                al_sym("ptr"),
                sexp(al_sym("ptr+"), al_sym("vp"), sexp(al_sym("shl"), al_sym("lo"), int64_t{3}))
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("bi"), al_sym("lim_b")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("mb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i8"), al_sym("mp"), al_sym("bi"), int64_t{1}, int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("x0"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cur"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("x1"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cur"),
                      int64_t{32}
                    )
                  ),
                  sexp(
                    al_sym("m0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("vgt"), al_sym("x0"), al_sym("vmn")),
                          sexp(al_sym("veq"), al_sym("x0"), al_sym("vmn"))
                        )
                      ),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("vgt"), al_sym("vmx"), al_sym("x0")),
                          sexp(al_sym("veq"), al_sym("x0"), al_sym("vmx"))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("m1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("vgt"), al_sym("x1"), al_sym("vmn")),
                          sexp(al_sym("veq"), al_sym("x1"), al_sym("vmn"))
                        )
                      ),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("vor"),
                          sexp(al_sym("vgt"), al_sym("vmx"), al_sym("x1")),
                          sexp(al_sym("veq"), al_sym("x1"), al_sym("vmx"))
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("i8"),
                  al_sym("dp"),
                  al_sym("bi"),
                  int64_t{1},
                  int64_t{0},
                  sexp(
                    al_sym("trunc"),
                    al_sym("i8"),
                    sexp(
                      al_sym("and"),
                      al_sym("mb"),
                      sexp(al_sym("or"), al_sym("m0"), sexp(al_sym("shl"), al_sym("m1"), int64_t{4}))
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{64})),
                sexp(al_sym("set!"), al_sym("bi"), sexp(al_sym("+"), al_sym("bi"), int64_t{1}))
              )
            ),
            sexp(al_sym("vzeroupper")),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("bi"), al_sym("nb")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("mb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i8"), al_sym("mp"), al_sym("bi"), int64_t{1}, int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("base"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("lo"), sexp(al_sym("shl"), al_sym("bi"), int64_t{3}))
                  ),
                  sexp(al_sym("ob"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("!="), al_sym("mb"), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("tz"), al_sym("i64"), sexp(al_sym("ctz"), al_sym("mb"))),
                      sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("+"), al_sym("base"), al_sym("tz")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("idx"), al_sym("vn")),
                      sexp(al_sym("tailcall"), "rt_prim_oob")
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("x"),
                          al_sym("f64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("f64"),
                            al_sym("vp"),
                            al_sym("idx"),
                            int64_t{8},
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("ob"),
                        sexp(
                          al_sym("or"),
                          al_sym("ob"),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("and"),
                              sexp(
                                al_sym("select"),
                                sexp(al_sym("f>="), al_sym("x"), al_sym("mn")),
                                int64_t{1},
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("select"),
                                sexp(al_sym("f<="), al_sym("x"), al_sym("mx")),
                                int64_t{1},
                                int64_t{0}
                              )
                            ),
                            al_sym("tz")
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("mb"),
                      sexp(al_sym("and"), al_sym("mb"), sexp(al_sym("-"), al_sym("mb"), int64_t{1}))
                    )
                  )
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("i8"),
                  al_sym("dp"),
                  al_sym("bi"),
                  int64_t{1},
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i8"), al_sym("ob"))
                )
              ),
              sexp(al_sym("set!"), al_sym("bi"), sexp(al_sym("+"), al_sym("bi"), int64_t{1}))
            )
          )
        ),
        sexp(
          al_sym("windows"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("bi"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("bi"), al_sym("nb")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("mb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i8"), al_sym("mp"), al_sym("bi"), int64_t{1}, int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("base"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("lo"), sexp(al_sym("shl"), al_sym("bi"), int64_t{3}))
                  ),
                  sexp(al_sym("ob"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("!="), al_sym("mb"), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("tz"), al_sym("i64"), sexp(al_sym("ctz"), al_sym("mb"))),
                      sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("+"), al_sym("base"), al_sym("tz")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("idx"), al_sym("vn")),
                      sexp(al_sym("tailcall"), "rt_prim_oob")
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("x"),
                          al_sym("f64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("f64"),
                            al_sym("vp"),
                            al_sym("idx"),
                            int64_t{8},
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("ob"),
                        sexp(
                          al_sym("or"),
                          al_sym("ob"),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("and"),
                              sexp(
                                al_sym("select"),
                                sexp(al_sym("f>="), al_sym("x"), al_sym("mn")),
                                int64_t{1},
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("select"),
                                sexp(al_sym("f<="), al_sym("x"), al_sym("mx")),
                                int64_t{1},
                                int64_t{0}
                              )
                            ),
                            al_sym("tz")
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("mb"),
                      sexp(al_sym("and"), al_sym("mb"), sexp(al_sym("-"), al_sym("mb"), int64_t{1}))
                    )
                  )
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("i8"),
                  al_sym("dp"),
                  al_sym("bi"),
                  int64_t{1},
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i8"), al_sym("ob"))
                )
              ),
              sexp(al_sym("set!"), al_sym("bi"), sexp(al_sym("+"), al_sym("bi"), int64_t{1}))
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1x_f64_mask_lt_avx",
      sexp(
        sexp(al_sym("vp"), al_sym("ptr")),
        sexp(al_sym("mp"), al_sym("ptr")),
        sexp(al_sym("dp"), al_sym("ptr")),
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("vn"), al_sym("i64")),
        sexp(al_sym("nb"), al_sym("i64")),
        sexp(al_sym("mx"), al_sym("f64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("vmx"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}), al_sym("mx"))
              ),
              sexp(
                al_sym("safe_b"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("vn"), al_sym("lo")), int64_t{3})
              ),
              sexp(
                al_sym("lim_b"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("<"), al_sym("nb"), al_sym("safe_b")),
                  al_sym("nb"),
                  al_sym("safe_b")
                )
              ),
              sexp(al_sym("bi"), al_sym("i64"), int64_t{0}),
              sexp(
                al_sym("cur"),
                al_sym("ptr"),
                sexp(al_sym("ptr+"), al_sym("vp"), sexp(al_sym("shl"), al_sym("lo"), int64_t{3}))
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("bi"), al_sym("lim_b")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("mb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i8"), al_sym("mp"), al_sym("bi"), int64_t{1}, int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("x0"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cur"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("x1"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cur"),
                      int64_t{32}
                    )
                  ),
                  sexp(
                    al_sym("m0"),
                    al_sym("i64"),
                    sexp(al_sym("vmask"), sexp(al_sym("vgt"), al_sym("vmx"), al_sym("x0")))
                  ),
                  sexp(
                    al_sym("m1"),
                    al_sym("i64"),
                    sexp(al_sym("vmask"), sexp(al_sym("vgt"), al_sym("vmx"), al_sym("x1")))
                  )
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("i8"),
                  al_sym("dp"),
                  al_sym("bi"),
                  int64_t{1},
                  int64_t{0},
                  sexp(
                    al_sym("trunc"),
                    al_sym("i8"),
                    sexp(
                      al_sym("and"),
                      al_sym("mb"),
                      sexp(al_sym("or"), al_sym("m0"), sexp(al_sym("shl"), al_sym("m1"), int64_t{4}))
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("ptr+"), al_sym("cur"), int64_t{64})),
                sexp(al_sym("set!"), al_sym("bi"), sexp(al_sym("+"), al_sym("bi"), int64_t{1}))
              )
            ),
            sexp(al_sym("vzeroupper")),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("bi"), al_sym("nb")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("mb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i8"), al_sym("mp"), al_sym("bi"), int64_t{1}, int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("base"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("lo"), sexp(al_sym("shl"), al_sym("bi"), int64_t{3}))
                  ),
                  sexp(al_sym("ob"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("!="), al_sym("mb"), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("tz"), al_sym("i64"), sexp(al_sym("ctz"), al_sym("mb"))),
                      sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("+"), al_sym("base"), al_sym("tz")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("idx"), al_sym("vn")),
                      sexp(al_sym("tailcall"), "rt_prim_oob")
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("ob"),
                      sexp(
                        al_sym("or"),
                        al_sym("ob"),
                        sexp(
                          al_sym("shl"),
                          sexp(
                            al_sym("select"),
                            sexp(
                              al_sym("f<"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("f64"),
                                al_sym("vp"),
                                al_sym("idx"),
                                int64_t{8},
                                int64_t{0}
                              ),
                              al_sym("mx")
                            ),
                            int64_t{1},
                            int64_t{0}
                          ),
                          al_sym("tz")
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("mb"),
                      sexp(al_sym("and"), al_sym("mb"), sexp(al_sym("-"), al_sym("mb"), int64_t{1}))
                    )
                  )
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("i8"),
                  al_sym("dp"),
                  al_sym("bi"),
                  int64_t{1},
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i8"), al_sym("ob"))
                )
              ),
              sexp(al_sym("set!"), al_sym("bi"), sexp(al_sym("+"), al_sym("bi"), int64_t{1}))
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    )
  );
}

/// Assembles all register-resident SIMD kernels behind the vector, equality, fill, and byte-scan primitives.
[[nodiscard]] AlVal xa_air_rt_w1d_x64_simd_routines() {
  return xa_append_fast(
    xa_air_rt_w1d_x64_ew_routines(),
    xa_air_rt_w1d_share_x64_arms(
      xa_air_rt_w1d_a64_shared(),
      xa_air_rt_w1d_concat(
        al_list(
          xa_air_rt_w1d_simd_part_01(),
          xa_air_rt_w1d_simd_part_02(),
          xa_air_rt_w1d_simd_part_03(),
          xa_air_rt_w1d_simd_part_04(),
          xa_air_rt_w1d_simd_part_05(),
          xa_air_rt_w1d_simd_part_06(),
          xa_air_rt_w1d_simd_part_07(),
          xa_air_rt_w1d_simd_part_07b(),
          xa_air_rt_w1d_simd_part_08(),
          xa_air_rt_w1d_simd_part_08b(),
          xa_air_rt_w1d_simd_part_09(),
          xa_air_rt_w1d_simd_filter_i32(),
          xa_air_rt_w1d_simd_mask_f64(),
          xa_air_rt_w1d_simd_extra_a(),
          xa_air_rt_w1d_simd_extra_b()
        )
      ),
      nullptr
    )
  );
}

/// Beam-block checks and the pair kernels (reversal and the result max-heap sift) shared by the beam builtins.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_beam_core() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_beam_chk",
      sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("beam_v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("beam_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f64v", al_sym("ws")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{3})
            ),
            sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wb"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("b"), int64_t{0}),
              sexp(al_sym(">"), al_sym("b"), al_sym("n")),
              sexp(al_sym(">"), sexp(al_sym("+"), al_sym("b"), int64_t{4}), al_sym("n"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{11}))
              ),
              sexp(
                al_sym("kf"),
                al_sym("f64"),
                sexp(al_sym("loadx"), al_sym("f64"), al_sym("sp"), al_sym("b"), int64_t{8}, int64_t{0})
              ),
              sexp(
                al_sym("cf"),
                al_sym("f64"),
                sexp(al_sym("loadx"), al_sym("f64"), al_sym("sp"), al_sym("b"), int64_t{8}, int64_t{8})
              ),
              sexp(
                al_sym("af"),
                al_sym("f64"),
                sexp(al_sym("loadx"), al_sym("f64"), al_sym("sp"), al_sym("b"), int64_t{8}, int64_t{16})
              ),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("f64->i64"), al_sym("kf"))),
              sexp(al_sym("c"), al_sym("i64"), sexp(al_sym("f64->i64"), al_sym("cf"))),
              sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("f64->i64"), al_sym("af")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("f64->bits"), sexp(al_sym("i64->f64"), al_sym("k"))),
                  sexp(al_sym("f64->bits"), al_sym("kf"))
                ),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("f64->bits"), sexp(al_sym("i64->f64"), al_sym("c"))),
                  sexp(al_sym("f64->bits"), al_sym("cf"))
                ),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("f64->bits"), sexp(al_sym("i64->f64"), al_sym("a"))),
                  sexp(al_sym("f64->bits"), al_sym("af"))
                ),
                sexp(al_sym("<"), al_sym("k"), int64_t{0}),
                sexp(al_sym("<"), al_sym("c"), int64_t{0}),
                sexp(al_sym("<"), al_sym("a"), int64_t{0}),
                sexp(al_sym(">"), al_sym("c"), al_sym("a")),
                sexp(al_sym(">"), al_sym("k"), al_sym("n")),
                sexp(al_sym(">"), al_sym("a"), al_sym("n")),
                sexp(
                  al_sym(">"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("b"), int64_t{4}),
                    sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("k"), al_sym("a")), int64_t{1})
                  ),
                  al_sym("n")
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(al_sym("ret"), int64_t{1})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_pairs_reverse",
      sexp(sexp(al_sym("h"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("hp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("h"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("j"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), int64_t{1}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("j")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ka"),
                al_sym("f64"),
                sexp(al_sym("loadx"), al_sym("f64"), al_sym("hp"), al_sym("i"), int64_t{16}, int64_t{0})
              ),
              sexp(
                al_sym("pa"),
                al_sym("f64"),
                sexp(al_sym("loadx"), al_sym("f64"), al_sym("hp"), al_sym("i"), int64_t{16}, int64_t{8})
              )
            ),
            sexp(
              al_sym("storex"),
              al_sym("f64"),
              al_sym("hp"),
              al_sym("i"),
              int64_t{16},
              int64_t{0},
              sexp(al_sym("loadx"), al_sym("f64"), al_sym("hp"), al_sym("j"), int64_t{16}, int64_t{0})
            ),
            sexp(
              al_sym("storex"),
              al_sym("f64"),
              al_sym("hp"),
              al_sym("i"),
              int64_t{16},
              int64_t{8},
              sexp(al_sym("loadx"), al_sym("f64"), al_sym("hp"), al_sym("j"), int64_t{16}, int64_t{8})
            ),
            sexp(
              al_sym("storex"),
              al_sym("f64"),
              al_sym("hp"),
              al_sym("j"),
              int64_t{16},
              int64_t{0},
              al_sym("ka")
            ),
            sexp(
              al_sym("storex"),
              al_sym("f64"),
              al_sym("hp"),
              al_sym("j"),
              int64_t{16},
              int64_t{8},
              al_sym("pa")
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("-"), al_sym("j"), int64_t{1}))
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_heap_down_max",
      sexp(
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("key"), al_sym("f64")),
        sexp(al_sym("pay"), al_sym("f64")),
        sexp(al_sym("e"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("pe"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("h"), sexp(al_sym("shl"), al_sym("n"), int64_t{4}))
          ),
          sexp(al_sym("dh"), al_sym("i64"), sexp(al_sym("-"), int64_t{16}, al_sym("h"))),
          sexp(
            al_sym("pj"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("h"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
          ),
          sexp(
            al_sym("pl"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("pj"), al_sym("pj")), al_sym("dh"))
          ),
          sexp(al_sym("x"), al_sym("f64"), al_sym("key")),
          sexp(al_sym("y"), al_sym("f64"), al_sym("pay")),
          sexp(al_sym("left"), al_sym("i64"), al_sym("e"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">="), al_sym("left"), int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<"), al_sym("pl"), al_sym("pe")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("pc"), al_sym("i64"), al_sym("pl")),
                sexp(al_sym("tie"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), sexp(al_sym("+"), al_sym("pl"), int64_t{16}), al_sym("pe")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("ck"),
                      al_sym("f64"),
                      sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pl")), int64_t{0})
                    ),
                    sexp(
                      al_sym("rk"),
                      al_sym("f64"),
                      sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pl")), int64_t{16})
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("tie"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("f<"), al_sym("ck"), al_sym("rk")),
                      int64_t{0},
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("f<"), al_sym("rk"), al_sym("ck")),
                        int64_t{0},
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("pc"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("f<"), al_sym("ck"), al_sym("rk")),
                      sexp(al_sym("+"), al_sym("pl"), int64_t{16}),
                      al_sym("pl")
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ck"),
                    al_sym("f64"),
                    sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pc")), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("tie"), int64_t{0}),
                    sexp(al_sym("f<"), al_sym("x"), al_sym("ck"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("f64"),
                      sexp(al_sym("i64->ptr"), al_sym("pj")),
                      int64_t{0},
                      al_sym("ck")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("f64"),
                      sexp(al_sym("i64->ptr"), al_sym("pj")),
                      int64_t{8},
                      sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pc")), int64_t{8})
                    ),
                    sexp(al_sym("set!"), al_sym("pj"), al_sym("pc")),
                    sexp(
                      al_sym("set!"),
                      al_sym("pl"),
                      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("pc"), al_sym("pc")), al_sym("dh"))
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("pl"),
                    sexp(
                      al_sym("select"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("tie"), int64_t{0}),
                        sexp(al_sym("f<"), al_sym("ck"), al_sym("x"))
                      ),
                      al_sym("pe"),
                      sexp(al_sym("-"), int64_t{0}, al_sym("pl"))
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("pl"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("pl"), sexp(al_sym("-"), int64_t{0}, al_sym("pl")))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("pl"), al_sym("pe")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("pc"), al_sym("i64"), al_sym("pl")),
                sexp(al_sym("d"), al_sym("i64"), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), sexp(al_sym("+"), al_sym("pl"), int64_t{16}), al_sym("pe")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("ck"),
                      al_sym("f64"),
                      sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pl")), int64_t{0})
                    ),
                    sexp(
                      al_sym("rk"),
                      al_sym("f64"),
                      sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pl")), int64_t{16})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("f<"), al_sym("ck"), al_sym("rk")),
                          int64_t{1},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("f<"), al_sym("rk"), al_sym("ck")),
                          int64_t{1},
                          int64_t{0}
                        )
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("ta"),
                          al_sym("i64"),
                          sexp(
                            al_sym("select"),
                            sexp(al_sym("f-ord"), al_sym("ck"), al_sym("ck")),
                            sexp(al_sym("f64->bits"), al_sym("ck")),
                            int64_t{9223372036854775807LL}
                          )
                        ),
                        sexp(
                          al_sym("tb"),
                          al_sym("i64"),
                          sexp(
                            al_sym("select"),
                            sexp(al_sym("f-ord"), al_sym("rk"), al_sym("rk")),
                            sexp(al_sym("f64->bits"), al_sym("rk")),
                            int64_t{9223372036854775807LL}
                          )
                        ),
                        sexp(
                          al_sym("cp"),
                          al_sym("f64"),
                          sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pl")), int64_t{8})
                        ),
                        sexp(
                          al_sym("rp"),
                          al_sym("f64"),
                          sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pl")), int64_t{24})
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("ta"),
                        sexp(
                          al_sym("xor"),
                          al_sym("ta"),
                          sexp(al_sym("shr"), sexp(al_sym("sar"), al_sym("ta"), int64_t{63}), int64_t{1})
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("tb"),
                        sexp(
                          al_sym("xor"),
                          al_sym("tb"),
                          sexp(al_sym("shr"), sexp(al_sym("sar"), al_sym("tb"), int64_t{63}), int64_t{1})
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("d"),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("=="), al_sym("ta"), al_sym("tb")),
                          int64_t{0},
                          int64_t{1}
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("ta"), al_sym("tb")),
                        sexp(al_sym("set!"), al_sym("d"), int64_t{-1})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("d"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("set!"),
                            al_sym("ta"),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("f-ord"), al_sym("cp"), al_sym("cp")),
                              sexp(al_sym("f64->bits"), al_sym("cp")),
                              int64_t{9223372036854775807LL}
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("tb"),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("f-ord"), al_sym("rp"), al_sym("rp")),
                              sexp(al_sym("f64->bits"), al_sym("rp")),
                              int64_t{9223372036854775807LL}
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("ta"),
                            sexp(
                              al_sym("xor"),
                              al_sym("ta"),
                              sexp(al_sym("shr"), sexp(al_sym("sar"), al_sym("ta"), int64_t{63}), int64_t{1})
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("tb"),
                            sexp(
                              al_sym("xor"),
                              al_sym("tb"),
                              sexp(al_sym("shr"), sexp(al_sym("sar"), al_sym("tb"), int64_t{63}), int64_t{1})
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("d"),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("=="), al_sym("ta"), al_sym("tb")),
                              int64_t{0},
                              int64_t{1}
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("<"), al_sym("ta"), al_sym("tb")),
                            sexp(al_sym("set!"), al_sym("d"), int64_t{-1})
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("d"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("ta"), sexp(al_sym("f64->bits"), al_sym("ck"))),
                          sexp(al_sym("set!"), al_sym("tb"), sexp(al_sym("f64->bits"), al_sym("rk"))),
                          sexp(
                            al_sym("set!"),
                            al_sym("d"),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("=="), al_sym("ta"), al_sym("tb")),
                              int64_t{0},
                              int64_t{1}
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("<"), al_sym("ta"), al_sym("tb")),
                            sexp(al_sym("set!"), al_sym("d"), int64_t{-1})
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("=="), al_sym("d"), int64_t{0}),
                          sexp(
                            al_sym("<"),
                            sexp(al_sym("f64->bits"), al_sym("cp")),
                            sexp(al_sym("f64->bits"), al_sym("rp"))
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("d"), int64_t{-1})
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("pc"),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("<"), al_sym("d"), int64_t{0}),
                          sexp(al_sym("+"), al_sym("pl"), int64_t{16}),
                          al_sym("pl")
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("pc"),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("f<"), al_sym("ck"), al_sym("rk")),
                        sexp(al_sym("+"), al_sym("pl"), int64_t{16}),
                        al_sym("pl")
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ck"),
                    al_sym("f64"),
                    sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pc")), int64_t{0})
                  )
                ),
                sexp(al_sym("set!"), al_sym("d"), int64_t{1}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("f<"), al_sym("x"), al_sym("ck")),
                  sexp(al_sym("set!"), al_sym("d"), int64_t{-1}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("not"), sexp(al_sym("f<"), al_sym("ck"), al_sym("x"))),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("ta"),
                          al_sym("i64"),
                          sexp(
                            al_sym("select"),
                            sexp(al_sym("f-ord"), al_sym("x"), al_sym("x")),
                            sexp(al_sym("f64->bits"), al_sym("x")),
                            int64_t{9223372036854775807LL}
                          )
                        ),
                        sexp(
                          al_sym("tb"),
                          al_sym("i64"),
                          sexp(
                            al_sym("select"),
                            sexp(al_sym("f-ord"), al_sym("ck"), al_sym("ck")),
                            sexp(al_sym("f64->bits"), al_sym("ck")),
                            int64_t{9223372036854775807LL}
                          )
                        ),
                        sexp(
                          al_sym("cp"),
                          al_sym("f64"),
                          sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pc")), int64_t{8})
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("ta"),
                        sexp(
                          al_sym("xor"),
                          al_sym("ta"),
                          sexp(al_sym("shr"), sexp(al_sym("sar"), al_sym("ta"), int64_t{63}), int64_t{1})
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("tb"),
                        sexp(
                          al_sym("xor"),
                          al_sym("tb"),
                          sexp(al_sym("shr"), sexp(al_sym("sar"), al_sym("tb"), int64_t{63}), int64_t{1})
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("d"),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("=="), al_sym("ta"), al_sym("tb")),
                          int64_t{0},
                          int64_t{1}
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("ta"), al_sym("tb")),
                        sexp(al_sym("set!"), al_sym("d"), int64_t{-1})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("d"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("set!"),
                            al_sym("ta"),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("f-ord"), al_sym("y"), al_sym("y")),
                              sexp(al_sym("f64->bits"), al_sym("y")),
                              int64_t{9223372036854775807LL}
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("tb"),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("f-ord"), al_sym("cp"), al_sym("cp")),
                              sexp(al_sym("f64->bits"), al_sym("cp")),
                              int64_t{9223372036854775807LL}
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("ta"),
                            sexp(
                              al_sym("xor"),
                              al_sym("ta"),
                              sexp(al_sym("shr"), sexp(al_sym("sar"), al_sym("ta"), int64_t{63}), int64_t{1})
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("tb"),
                            sexp(
                              al_sym("xor"),
                              al_sym("tb"),
                              sexp(al_sym("shr"), sexp(al_sym("sar"), al_sym("tb"), int64_t{63}), int64_t{1})
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("d"),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("=="), al_sym("ta"), al_sym("tb")),
                              int64_t{0},
                              int64_t{1}
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("<"), al_sym("ta"), al_sym("tb")),
                            sexp(al_sym("set!"), al_sym("d"), int64_t{-1})
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("d"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("ta"), sexp(al_sym("f64->bits"), al_sym("x"))),
                          sexp(al_sym("set!"), al_sym("tb"), sexp(al_sym("f64->bits"), al_sym("ck"))),
                          sexp(
                            al_sym("set!"),
                            al_sym("d"),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("=="), al_sym("ta"), al_sym("tb")),
                              int64_t{0},
                              int64_t{1}
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("<"), al_sym("ta"), al_sym("tb")),
                            sexp(al_sym("set!"), al_sym("d"), int64_t{-1})
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("=="), al_sym("d"), int64_t{0}),
                          sexp(
                            al_sym("<"),
                            sexp(al_sym("f64->bits"), al_sym("y")),
                            sexp(al_sym("f64->bits"), al_sym("cp"))
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("d"), int64_t{-1})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("d"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("f64"),
                      sexp(al_sym("i64->ptr"), al_sym("pj")),
                      int64_t{0},
                      al_sym("ck")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("f64"),
                      sexp(al_sym("i64->ptr"), al_sym("pj")),
                      int64_t{8},
                      sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pc")), int64_t{8})
                    ),
                    sexp(al_sym("set!"), al_sym("pj"), al_sym("pc")),
                    sexp(
                      al_sym("set!"),
                      al_sym("pl"),
                      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("pc"), al_sym("pc")), al_sym("dh"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pl"), al_sym("pe"))
                )
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("pj")),
            int64_t{0},
            al_sym("x")
          ),
          sexp(
            al_sym("store"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("pj")),
            int64_t{8},
            al_sym("y")
          ),
          sexp(al_sym("set!"), al_sym("left"), sexp(al_sym("-"), al_sym("left"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("left"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("pe"), sexp(al_sym("-"), al_sym("pe"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("pj"), sexp(al_sym("-"), int64_t{16}, al_sym("dh"))),
              sexp(
                al_sym("set!"),
                al_sym("x"),
                sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pe")), int64_t{0})
              ),
              sexp(
                al_sym("set!"),
                al_sym("y"),
                sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pe")), int64_t{8})
              ),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("pe")),
                int64_t{0},
                sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pj")), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("pe")),
                int64_t{8},
                sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pj")), int64_t{8})
              ),
              sexp(al_sym("set!"), al_sym("pl"), sexp(al_sym("+"), al_sym("pj"), int64_t{16}))
            )
          )
        ),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Beam merge kernels: keys and payloads into a beam block's result heap and candidate heap (min-heap sift).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_beam_merge() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_beam_merge_run",
      sexp(
        sexp(al_sym("ws"), al_sym("i64")),
        sexp(al_sym("ko"), al_sym("i64")),
        sexp(al_sym("wi"), al_sym("i64")),
        sexp(al_sym("io"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("b"), al_sym("i64")),
        sexp(al_sym("wk"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("call-void"),
        "rt_w1d_beam_merge_core",
        al_sym("ws"),
        sexp(
          al_sym("+"),
          sexp(al_sym("+"), al_sym("ws"), int64_t{11}),
          sexp(al_sym("shl"), al_sym("ko"), int64_t{3})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wi")), int64_t{3}),
            int64_t{0}
          ),
          int64_t{0},
          sexp(
            al_sym("+"),
            sexp(al_sym("+"), al_sym("wi"), int64_t{11}),
            sexp(al_sym("shl"), al_sym("io"), int64_t{2})
          )
        ),
        al_sym("io"),
        al_sym("cnt"),
        al_sym("b"),
        al_sym("wk")
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_beam_merge_core",
      sexp(
        sexp(al_sym("ws"), al_sym("i64")),
        sexp(al_sym("kp"), al_sym("i64")),
        sexp(al_sym("ip"), al_sym("i64")),
        sexp(al_sym("io"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("b"), al_sym("i64")),
        sexp(al_sym("wk"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{11}))
          ),
          sexp(
            al_sym("k"),
            al_sym("i64"),
            sexp(
              al_sym("f64->i64"),
              sexp(al_sym("loadx"), al_sym("f64"), al_sym("sp"), al_sym("b"), int64_t{8}, int64_t{0})
            )
          ),
          sexp(
            al_sym("cn"),
            al_sym("i64"),
            sexp(
              al_sym("f64->i64"),
              sexp(al_sym("loadx"), al_sym("f64"), al_sym("sp"), al_sym("b"), int64_t{8}, int64_t{8})
            )
          ),
          sexp(
            al_sym("ccap"),
            al_sym("i64"),
            sexp(
              al_sym("f64->i64"),
              sexp(al_sym("loadx"), al_sym("f64"), al_sym("sp"), al_sym("b"), int64_t{8}, int64_t{16})
            )
          ),
          sexp(
            al_sym("rn"),
            al_sym("i64"),
            sexp(
              al_sym("f64->i64"),
              sexp(al_sym("loadx"), al_sym("f64"), al_sym("sp"), al_sym("b"), int64_t{8}, int64_t{24})
            )
          ),
          sexp(
            al_sym("rb"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), al_sym("ws"), int64_t{11}),
              sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("b"), int64_t{4}), int64_t{3})
            )
          ),
          sexp(al_sym("rp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("rb"))),
          sexp(
            al_sym("cp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("rb"), sexp(al_sym("shl"), al_sym("k"), int64_t{4}))
            )
          ),
          sexp(
            al_sym("nk"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wk")), int64_t{3})
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("rn"), int64_t{0}),
            sexp(al_sym(">"), al_sym("rn"), al_sym("k"))
          ),
          sexp(al_sym("set!"), al_sym("rn"), al_sym("k"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("k"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("i"), al_sym("cnt"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("kr"),
                al_sym("f64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("f64"),
                  sexp(al_sym("i64->ptr"), al_sym("kp")),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("rn"), al_sym("k")),
                sexp(
                  al_sym("f<"),
                  al_sym("kr"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("rp"), int64_t{0})
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("key"),
                    al_sym("f64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("f=="), al_sym("kr"), al_sym("kr")),
                      al_sym("kr"),
                      sexp(al_sym("bits->f64"), int64_t{9218868437227405312LL})
                    )
                  ),
                  sexp(
                    al_sym("p"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("ip"), int64_t{0}),
                      sexp(al_sym("+"), al_sym("io"), al_sym("i")),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("ip")),
                          al_sym("i"),
                          int64_t{4},
                          int64_t{0}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("pf"), al_sym("f64"), sexp(al_sym("i64->f64"), al_sym("p")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("cn"), al_sym("ccap")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("j"), al_sym("i64"), al_sym("cn")),
                      sexp(al_sym("go"), al_sym("i64"), int64_t{1})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("go"), int64_t{0}),
                        sexp(al_sym(">"), al_sym("j"), int64_t{0})
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("pj"),
                            al_sym("i64"),
                            sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("j"), int64_t{1}), int64_t{1})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("f>"),
                            sexp(
                              al_sym("loadx"),
                              al_sym("f64"),
                              al_sym("cp"),
                              al_sym("pj"),
                              int64_t{16},
                              int64_t{0}
                            ),
                            al_sym("key")
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("storex"),
                              al_sym("f64"),
                              al_sym("cp"),
                              al_sym("j"),
                              int64_t{16},
                              int64_t{0},
                              sexp(
                                al_sym("loadx"),
                                al_sym("f64"),
                                al_sym("cp"),
                                al_sym("pj"),
                                int64_t{16},
                                int64_t{0}
                              )
                            ),
                            sexp(
                              al_sym("storex"),
                              al_sym("f64"),
                              al_sym("cp"),
                              al_sym("j"),
                              int64_t{16},
                              int64_t{8},
                              sexp(
                                al_sym("loadx"),
                                al_sym("f64"),
                                al_sym("cp"),
                                al_sym("pj"),
                                int64_t{16},
                                int64_t{8}
                              )
                            ),
                            sexp(al_sym("set!"), al_sym("j"), al_sym("pj"))
                          ),
                          sexp(al_sym("set!"), al_sym("go"), int64_t{0})
                        )
                      )
                    ),
                    sexp(
                      al_sym("storex"),
                      al_sym("f64"),
                      al_sym("cp"),
                      al_sym("j"),
                      int64_t{16},
                      int64_t{0},
                      al_sym("key")
                    ),
                    sexp(
                      al_sym("storex"),
                      al_sym("f64"),
                      al_sym("cp"),
                      al_sym("j"),
                      int64_t{16},
                      int64_t{8},
                      al_sym("pf")
                    ),
                    sexp(al_sym("set!"), al_sym("cn"), sexp(al_sym("+"), al_sym("cn"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("nk"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wk"), int64_t{11})),
                          al_sym("p"),
                          int64_t{1},
                          int64_t{0}
                        )
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("rn"), al_sym("k")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("j"), al_sym("i64"), al_sym("rn")),
                        sexp(al_sym("go"), al_sym("i64"), int64_t{1})
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("!="), al_sym("go"), int64_t{0}),
                          sexp(al_sym(">"), al_sym("j"), int64_t{0})
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("pj"),
                              al_sym("i64"),
                              sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("j"), int64_t{1}), int64_t{1})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("f<"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("f64"),
                                al_sym("rp"),
                                al_sym("pj"),
                                int64_t{16},
                                int64_t{0}
                              ),
                              al_sym("key")
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("storex"),
                                al_sym("f64"),
                                al_sym("rp"),
                                al_sym("j"),
                                int64_t{16},
                                int64_t{0},
                                sexp(
                                  al_sym("loadx"),
                                  al_sym("f64"),
                                  al_sym("rp"),
                                  al_sym("pj"),
                                  int64_t{16},
                                  int64_t{0}
                                )
                              ),
                              sexp(
                                al_sym("storex"),
                                al_sym("f64"),
                                al_sym("rp"),
                                al_sym("j"),
                                int64_t{16},
                                int64_t{8},
                                sexp(
                                  al_sym("loadx"),
                                  al_sym("f64"),
                                  al_sym("rp"),
                                  al_sym("pj"),
                                  int64_t{16},
                                  int64_t{8}
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("j"), al_sym("pj"))
                            ),
                            sexp(al_sym("set!"), al_sym("go"), int64_t{0})
                          )
                        )
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("f64"),
                        al_sym("rp"),
                        al_sym("j"),
                        int64_t{16},
                        int64_t{0},
                        al_sym("key")
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("f64"),
                        al_sym("rp"),
                        al_sym("j"),
                        int64_t{16},
                        int64_t{8},
                        al_sym("pf")
                      ),
                      sexp(al_sym("set!"), al_sym("rn"), sexp(al_sym("+"), al_sym("rn"), int64_t{1}))
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
                        sexp(al_sym("go"), al_sym("i64"), int64_t{1})
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("!="), al_sym("go"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("l"),
                              al_sym("i64"),
                              sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("j"), int64_t{1}), int64_t{1})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym(">="), al_sym("l"), al_sym("k")),
                            sexp(al_sym("set!"), al_sym("go"), int64_t{0}),
                            sexp(
                              al_sym("let*"),
                              sexp(
                                sexp(
                                  al_sym("c"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("<"), sexp(al_sym("+"), al_sym("l"), int64_t{1}), al_sym("k")),
                                    sexp(
                                      al_sym("select"),
                                      sexp(
                                        al_sym("f>"),
                                        sexp(
                                          al_sym("loadx"),
                                          al_sym("f64"),
                                          al_sym("rp"),
                                          sexp(al_sym("+"), al_sym("l"), int64_t{1}),
                                          int64_t{16},
                                          int64_t{0}
                                        ),
                                        sexp(al_sym("loadx"), al_sym("f64"), al_sym("rp"), al_sym("l"), int64_t{16}, int64_t{0})
                                      ),
                                      sexp(al_sym("+"), al_sym("l"), int64_t{1}),
                                      al_sym("l")
                                    ),
                                    al_sym("l")
                                  )
                                ),
                                sexp(
                                  al_sym("ck"),
                                  al_sym("f64"),
                                  sexp(al_sym("loadx"), al_sym("f64"), al_sym("rp"), al_sym("c"), int64_t{16}, int64_t{0})
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("f>"), al_sym("ck"), al_sym("key")),
                                sexp(
                                  al_sym("progn"),
                                  sexp(
                                    al_sym("storex"),
                                    al_sym("f64"),
                                    al_sym("rp"),
                                    al_sym("j"),
                                    int64_t{16},
                                    int64_t{0},
                                    al_sym("ck")
                                  ),
                                  sexp(
                                    al_sym("storex"),
                                    al_sym("f64"),
                                    al_sym("rp"),
                                    al_sym("j"),
                                    int64_t{16},
                                    int64_t{8},
                                    sexp(al_sym("loadx"), al_sym("f64"), al_sym("rp"), al_sym("c"), int64_t{16}, int64_t{8})
                                  ),
                                  sexp(al_sym("set!"), al_sym("j"), al_sym("c"))
                                ),
                                sexp(al_sym("set!"), al_sym("go"), int64_t{0})
                              )
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("f64"),
                        al_sym("rp"),
                        al_sym("j"),
                        int64_t{16},
                        int64_t{0},
                        al_sym("key")
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("f64"),
                        al_sym("rp"),
                        al_sym("j"),
                        int64_t{16},
                        int64_t{8},
                        al_sym("pf")
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          al_sym("sp"),
          al_sym("b"),
          int64_t{8},
          int64_t{8},
          sexp(al_sym("i64->f64"), al_sym("cn"))
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          al_sym("sp"),
          al_sym("b"),
          int64_t{8},
          int64_t{24},
          sexp(al_sym("i64->f64"), al_sym("rn"))
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_heap_down_min",
      sexp(
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("key"), al_sym("f64")),
        sexp(al_sym("pay"), al_sym("f64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("hp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("h"))),
          sexp(al_sym("j"), al_sym("i64"), al_sym("i")),
          sexp(al_sym("go"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("go"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("l"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("j"), int64_t{1}), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("l"), al_sym("n")),
              sexp(al_sym("set!"), al_sym("go"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("c"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), sexp(al_sym("+"), al_sym("l"), int64_t{1}), al_sym("n")),
                      sexp(
                        al_sym("select"),
                        sexp(
                          al_sym("f<"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("f64"),
                            al_sym("hp"),
                            sexp(al_sym("+"), al_sym("l"), int64_t{1}),
                            int64_t{16},
                            int64_t{0}
                          ),
                          sexp(al_sym("loadx"), al_sym("f64"), al_sym("hp"), al_sym("l"), int64_t{16}, int64_t{0})
                        ),
                        sexp(al_sym("+"), al_sym("l"), int64_t{1}),
                        al_sym("l")
                      ),
                      al_sym("l")
                    )
                  ),
                  sexp(
                    al_sym("ck"),
                    al_sym("f64"),
                    sexp(al_sym("loadx"), al_sym("f64"), al_sym("hp"), al_sym("c"), int64_t{16}, int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("f<"), al_sym("ck"), al_sym("key")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("storex"),
                      al_sym("f64"),
                      al_sym("hp"),
                      al_sym("j"),
                      int64_t{16},
                      int64_t{0},
                      al_sym("ck")
                    ),
                    sexp(
                      al_sym("storex"),
                      al_sym("f64"),
                      al_sym("hp"),
                      al_sym("j"),
                      int64_t{16},
                      int64_t{8},
                      sexp(al_sym("loadx"), al_sym("f64"), al_sym("hp"), al_sym("c"), int64_t{16}, int64_t{8})
                    ),
                    sexp(al_sym("set!"), al_sym("j"), al_sym("c"))
                  ),
                  sexp(al_sym("set!"), al_sym("go"), int64_t{0})
                )
              )
            )
          )
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          al_sym("hp"),
          al_sym("j"),
          int64_t{16},
          int64_t{0},
          al_sym("key")
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          al_sym("hp"),
          al_sym("j"),
          int64_t{16},
          int64_t{8},
          al_sym("pay")
        ),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Beam-block argument checks and in-place runners.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_beam_run() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_f64v_copy",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("s"))),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb")))
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{5})
          ),
          al_sym("totb")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_f64v_inplace",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("ws"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_beam_reset_chk",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("beam_v"), al_sym("val")),
        sexp(al_sym("k_v"), al_sym("val")),
        sexp(al_sym("a_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("beam_v"))),
          sexp(al_sym("wk"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k_v"))),
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f64v", al_sym("ws")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("or"), al_sym("wb"), sexp(al_sym("or"), al_sym("wk"), al_sym("wa"))),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{3})
            ),
            sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wb"), int64_t{3})),
            sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wk"), int64_t{3})),
            sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wa"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("b"), int64_t{0}),
              sexp(al_sym("<"), al_sym("k"), int64_t{0}),
              sexp(al_sym("<"), al_sym("a"), int64_t{0}),
              sexp(al_sym(">"), al_sym("b"), al_sym("n")),
              sexp(al_sym(">"), al_sym("k"), al_sym("n")),
              sexp(al_sym(">"), al_sym("a"), al_sym("n")),
              sexp(
                al_sym(">"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), al_sym("b"), int64_t{4}),
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("k"), al_sym("a")), int64_t{1})
                ),
                al_sym("n")
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), al_sym("k"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_beam_reset_run",
      sexp(
        sexp(al_sym("ws"), al_sym("i64")),
        sexp(al_sym("b"), al_sym("i64")),
        sexp(al_sym("k"), al_sym("i64")),
        sexp(al_sym("a"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{11}))
          ),
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("ws"), int64_t{11}),
                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("b"), int64_t{4}), int64_t{3})
              )
            )
          ),
          sexp(al_sym("big"), al_sym("f64"), sexp(al_sym("f"), 1.0e+300)),
          sexp(al_sym("neg"), al_sym("f64"), sexp(al_sym("f"), -1.0)),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          al_sym("sp"),
          al_sym("b"),
          int64_t{8},
          int64_t{0},
          sexp(al_sym("i64->f64"), al_sym("k"))
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          al_sym("sp"),
          al_sym("b"),
          int64_t{8},
          int64_t{8},
          sexp(al_sym("f"), 0.0)
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          al_sym("sp"),
          al_sym("b"),
          int64_t{8},
          int64_t{16},
          sexp(al_sym("i64->f64"), al_sym("a"))
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          al_sym("sp"),
          al_sym("b"),
          int64_t{8},
          int64_t{24},
          sexp(al_sym("f"), 0.0)
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("k")),
          sexp(al_sym("store"), al_sym("f64"), al_sym("p"), int64_t{0}, al_sym("big")),
          sexp(al_sym("store"), al_sym("f64"), al_sym("p"), int64_t{8}, al_sym("neg")),
          sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("ptr+"), al_sym("p"), int64_t{16})),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_beam_merge_chk",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("ko_v"), al_sym("val")),
        sexp(al_sym("ids"), al_sym("val")),
        sexp(al_sym("io_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val")),
        sexp(al_sym("beam_v"), al_sym("val")),
        sexp(al_sym("skip"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_w1d_beam_chk", al_sym("s"), al_sym("beam_v")),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ids"))),
          sexp(al_sym("wk"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("skip"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ko_v"))),
          sexp(al_sym("wio"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("io_v"))),
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cnt_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wi")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{184}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_i32v", al_sym("wi")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wk"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wk")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{248}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_u8v", al_sym("wk")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("or"), al_sym("wo"), sexp(al_sym("or"), al_sym("wio"), al_sym("wc"))),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("s"))),
                int64_t{3}
              )
            ),
            sexp(
              al_sym("ni"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wi")), int64_t{3})
            ),
            sexp(
              al_sym("nk"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wk")), int64_t{3})
            ),
            sexp(al_sym("ko"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(al_sym("io"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wio"), int64_t{3})),
            sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wc"), int64_t{3})),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("ko"), int64_t{0}),
              sexp(al_sym("<"), al_sym("io"), int64_t{0}),
              sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
              sexp(al_sym(">"), al_sym("ko"), al_sym("n")),
              sexp(al_sym(">"), al_sym("cnt"), al_sym("n")),
              sexp(al_sym(">"), sexp(al_sym("+"), al_sym("ko"), al_sym("cnt")), al_sym("n")),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("ni"), int64_t{0}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym(">"), al_sym("io"), al_sym("ni")),
                  sexp(al_sym(">"), sexp(al_sym("+"), al_sym("io"), al_sym("cnt")), al_sym("ni"))
                )
              ),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("ni"), int64_t{0}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym(">"), al_sym("io"), int64_t{4503599627370496LL}),
                  sexp(
                    al_sym(">"),
                    sexp(al_sym("+"), al_sym("io"), al_sym("cnt")),
                    int64_t{4503599627370496LL}
                  )
                )
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("nk"), int64_t{0}),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("p"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("ni"), int64_t{0}),
                      sexp(al_sym("+"), al_sym("io"), al_sym("i")),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wi"), int64_t{11})),
                          sexp(al_sym("+"), al_sym("io"), al_sym("i")),
                          int64_t{4},
                          int64_t{0}
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("p"), int64_t{0}),
                    sexp(al_sym(">="), al_sym("p"), al_sym("nk"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_prim_oob"),
                    sexp(al_sym("ret"), int64_t{0})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), al_sym("cnt"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_beam_pop_run",
      sexp(sexp(al_sym("ws"), al_sym("i64")), sexp(al_sym("b"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{11}))
          ),
          sexp(
            al_sym("k"),
            al_sym("i64"),
            sexp(
              al_sym("f64->i64"),
              sexp(al_sym("loadx"), al_sym("f64"), al_sym("sp"), al_sym("b"), int64_t{8}, int64_t{0})
            )
          ),
          sexp(
            al_sym("cn"),
            al_sym("i64"),
            sexp(
              al_sym("f64->i64"),
              sexp(al_sym("loadx"), al_sym("f64"), al_sym("sp"), al_sym("b"), int64_t{8}, int64_t{8})
            )
          ),
          sexp(
            al_sym("cb"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), al_sym("ws"), int64_t{11}),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), al_sym("b"), int64_t{4}),
                  sexp(al_sym("shl"), al_sym("k"), int64_t{1})
                ),
                int64_t{3}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("cn"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("-"), al_sym("cn"), int64_t{1}))),
            sexp(
              al_sym("storex"),
              al_sym("f64"),
              al_sym("sp"),
              al_sym("b"),
              int64_t{8},
              int64_t{8},
              sexp(al_sym("i64->f64"), al_sym("m"))
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_heap_down_min",
              al_sym("cb"),
              al_sym("m"),
              int64_t{0},
              sexp(
                al_sym("loadx"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("cb")),
                al_sym("m"),
                int64_t{16},
                int64_t{0}
              ),
              sexp(
                al_sym("loadx"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("cb")),
                al_sym("m"),
                int64_t{16},
                int64_t{8}
              )
            )
          )
        ),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// The f64 beam-block routine bundle.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_beam() {
  return xa_air_rt_w1d_concat(
    al_list(
      xa_air_rt_w1d_beam_core(),
      xa_air_rt_w1d_beam_merge(),
      xa_air_rt_w1d_beam_run(),
      xa_air_rt_w1d_beam_sort(),
      xa_air_rt_w1d_beam_pub(),
      xa_air_rt_w1d_beam_step(),
      xa_air_rt_w1d_beam_search_routines(),
      xa_air_rt_w1d_code_scan_routines()
    )
  );
}

/// Public export assembling all Wave 1 Data Alien-S v2 routine groups for AIR runtime lowering.
[[nodiscard]] AlVal xa_air_rt_w1d_routines() {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_w1d_helper_routines();
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(xa_air_rt_w1d_map_routines(), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_append_fast(xa_air_rt_w1d_slice_routines(), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_append_fast(xa_air_rt_w1d_vec_make_routines(), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_append_fast(xa_air_rt_w1d_strbuf_freeze_routines(), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_append_fast(xa_air_rt_w1d_pvec_routines(), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_append_fast(xa_air_rt_w1d_u8_2d_routines(), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_append_fast(xa_air_rt_w1d_x64_simd_routines(), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_append_fast(xa_air_rt_w1d_bytes_routines(), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_append_fast(xa_air_rt_w1d_html_scan_routines(), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_append_fast(xa_air_rt_w1d_beam(), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_append_fast(xa_air_rt_w1d_rng(), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_append_fast(xa_air_rt_w1d_crypto_routines(), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_append_fast(xa_air_rt_w1d_poly_routines(), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_append_fast(xa_air_rt_w1d_aead_routines(), _x_th_14);
  return xa_append_fast(
    xa_append_fast(
      xa_air_rt_w1d_blake2b_routines(),
      xa_append_fast(
        xa_air_rt_w1d_hmac_routines(),
        xa_append_fast(
          xa_air_rt_w1d_sha1_routines(),
          xa_append_fast(xa_air_rt_w1d_modexp_routines(), xa_air_rt_w1d_siv_routines())
        )
      )
    ),
    _x_th_15
  );
}

