// [Alien pure view (cpp) | 158 fns, 0 structs | 17 effectful]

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
template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));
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
template <typename T> inline bool al_is_f64(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_floating_point_v<D>) { (void)x; return true; }
  else if constexpr (requires { x.is_f64(); }) return x.is_f64();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_f64(*x);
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
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }

[[nodiscard]] AlVal xa_mod_spec_heads(auto ms, auto skip, auto acc);
[[nodiscard]] AlVal xa_mod_trait_elem_name(auto x);
[[nodiscard]] AlVal xa_mod_kw_name_p(auto s);
[[nodiscard]] AlVal xa_list_tail_safe(auto x, auto n);
[[nodiscard]] AlVal xa_list_nth_safe(auto x, auto n);
[[nodiscard]] AlVal xa_mod_uses_bind_name(auto b);
[[nodiscard]] AlVal xa_mod_uses_bind_one(auto nm, auto bnd);
[[nodiscard]] AlVal xa_mod_uses_let(auto x, auto hn, auto bnd, auto rem);
[[nodiscard]] AlVal xa_mod_uses_let_inits(auto bs, auto seq, auto bnd, auto stk);
[[nodiscard]] AlVal xa_mod_uses_steps(auto xs, auto bnd, auto stk);
[[nodiscard]] AlVal xa_mod_uses_cond_clauses(auto cs, auto bnd, auto stk);
[[nodiscard]] AlVal xa_mod_eff_form_p(auto x);
[[nodiscard]] AlVal xa_mod_bang_name_p(auto s);
[[nodiscard]] AlVal xa_mod_uses_specs(auto ps, auto bnd, auto stk);
[[nodiscard]] AlVal xa_mod_uses_variant_specs(auto vs, auto stk);
[[nodiscard]] AlVal xa_mod_trait_uses(auto ms, auto acc);
[[nodiscard]] AlVal xa_mod_impl_uses(auto ms, auto acc);
[[nodiscard]] AlVal xa_umac_chk_scope_traits(auto forms, auto binds);
[[nodiscard]] AlVal xa_mod_trait_forms(auto forms, auto acc);
[[nodiscard]] AlVal xa_mod_priv_union(auto ks, auto src, auto dst);
[[nodiscard]] AlVal xa_mod_priv_alist(auto ks, auto privmap, auto acc);
[[nodiscard]] AlVal xa_mod_xao_privmeta_loop(auto forms, auto pm, auto aliases, auto mods, auto acc);
[[nodiscard]] AlVal xa_mod_priv_from_src(auto x, auto pm);
[[nodiscard]] AlVal xa_mod_priv_put_alist(auto al, auto pm);
[[nodiscard]] AlVal xa_mpp_drop_syms(auto syms, auto mset, auto acc);
[[nodiscard]] AlVal xa_expand_program_source_mode(auto forms0, auto cacheable);
[[nodiscard]] AlVal xa_mod_flat_drops_privacy_p(auto forms, auto privmap);
[[nodiscard]] AlVal xa_mod_priv_owners(auto ks, auto privmap, auto acc);
[[nodiscard]] AlVal xa_mod_flat_decl_p(auto forms, auto owners);
[[nodiscard]] AlVal xa_mod_decl_owner_p(auto f, auto owners);
[[nodiscard]] AlVal xa_mod_nocache_marker();
[[nodiscard]] AlVal xa_expand_program_pm(auto forms0, auto ifm);
[[nodiscard]] AlVal xa_xme_raw_elems(auto x, auto i, auto acc);
[[nodiscard]] AlVal xa_xme_alias_scan(auto stk, auto seen, auto i, auto aliases);
[[nodiscard]] AlVal xa_xme_restore_aliases(auto forms, auto aliases);
[[nodiscard]] AlVal xa_xme_restore_loop(auto stk, auto vals, auto i, auto pending, auto saved);
[[nodiscard]] AlVal xa_esq_key(auto d);
[[nodiscard]] AlVal xa_esq_loop(auto stk, auto seen);
[[nodiscard]] AlVal xa_obj_fs_off_hits_slot_p(auto off, auto offs);

/// Lowercase method names of the `(trait ...)` forms in a module body, as an AVL set.
[[nodiscard]] AlVal xa_mod_own_trait_methods(auto body, auto acc) {
  if (al_is_null(al_is_pair(body))) {
    return acc;
  } else {
    return xa_mod_own_trait_methods(
      al_tail(body),
      [&]() -> AlVal {
        if (al_equal(xa_mpm_head(al_head(body)), "trait")) {
          return xa_mpm_put_syms(
            xa_mod_spec_heads(xa_list_tail_safe(al_head(body), int64_t{2}), nullptr, nullptr),
            acc
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Method names a trait body declares: a signature names itself by its head, a default method by the name after
/// `def`, while a `:super` keyword and the supertrait spec that follows it name no method at all.
[[nodiscard]] AlVal xa_mod_spec_heads(auto ms, auto skip, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return acc;
  } else {
    const auto x = al_head(ms);
    const auto kw = al_and(
      al_is_sym(x),
      [&]() -> AlVal {
        return al_and((!al_is_null(x)), [&]() -> AlVal { return xa_mod_kw_name_p(al_str(x)); });
      }
    );
    const auto nm = al_if((al_truthy(skip) || al_truthy(kw)), [&]() { return nullptr; }, [&]() { return xa_mod_trait_elem_name(x); });
    return xa_mod_spec_heads(
      al_tail(ms),
      kw,
      al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return al_cons(nm, acc); })
    );
  }
}

/// Method name of one trait body element, or nil when it declares none.
[[nodiscard]] AlVal xa_mod_trait_elem_name(auto x) {
  if (al_is_null(al_is_pair(x))) {
    return nullptr;
  } else if (al_is_null(al_is_sym(al_head(x)))) {
    return nullptr;
  } else if (al_truthy(xa_str_in(al_string_downcase(al_str(al_head(x))), "def", "def-", "defun", "defun-local"))) {
    return xa_def_hdr_name(xa_list_nth_safe(x, int64_t{1}));
  } else if (al_string_find(al_str(al_head(x)), "/", int64_t{0}) >= int64_t{0}) {
    return nullptr;
  } else {
    return al_head(x);
  }
}

/// Whether a symbol name is a keyword (`:super`).
[[nodiscard]] AlVal xa_mod_kw_name_p(auto s) {
  return ((al_len(s) > int64_t{1}) && al_equal(al_sub(s, int64_t{0}, int64_t{1}), ":"));
}

/// Tail of `x` after `n` elements, or nil when the structure runs out (improper lists included).
[[nodiscard]] AlVal xa_list_tail_safe(auto x, auto n) {
  if (al_is_null(al_is_pair(x))) {
    return nullptr;
  } else if (n <= int64_t{0}) {
    return x;
  } else {
    return xa_list_tail_safe(al_tail(x), (n - int64_t{1}));
  }
}

/// Element `n` of `x`, or nil when `x` is shorter or improper.
[[nodiscard]] AlVal xa_list_nth_safe(auto x, auto n) {
  const auto tl = xa_list_tail_safe(x, n);
  if (al_is_pair(tl)) {
    return al_head(tl);
  } else {
    return nullptr;
  }
}

/// Adds the lowercase names a `let`-style binding list binds to `bnd`, typed binders `((name T) init)` included.
[[nodiscard]] AlVal xa_mod_uses_bind_names(auto bs, auto bnd) {
  if (al_is_null(al_is_pair(bs))) {
    return bnd;
  } else {
    return xa_mod_uses_bind_names(
      al_tail(bs),
      xa_mod_uses_bind_one(xa_mod_uses_bind_name(al_head(bs)), bnd)
    );
  }
}

/// The name one binding pair binds, plain `(name init)` or typed `((name T) init)`, or nil.
[[nodiscard]] AlVal xa_mod_uses_bind_name(auto b) {
  if (al_is_null(al_is_pair(b))) {
    return nullptr;
  } else {
    const auto h = al_head(b);
    if (al_is_sym(h) && (!al_is_null(h))) {
      return h;
    } else if (al_is_pair(h) && al_is_sym(al_head(h)) && (!al_is_null(al_head(h)))) {
      return al_head(h);
    } else {
      return nullptr;
    }
  }
}

/// Adds one binder name to `bnd`.
[[nodiscard]] AlVal xa_mod_uses_bind_one(auto nm, auto bnd) {
  if (al_is_null(nm)) {
    return bnd;
  } else {
    return xa_avl_put(al_string_downcase(al_str(nm)), true, bnd);
  }
}

/// Adds every lowercase symbol of a parameter list to `bnd`.
[[nodiscard]] AlVal xa_mod_uses_pat_names(auto stk, auto bnd) {
  if (al_is_null(stk)) {
    return bnd;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x) && (!al_is_null(x))) {
      return xa_mod_uses_pat_names(rem, xa_avl_put(al_string_downcase(al_str(x)), true, bnd));
    } else if (al_is_pair(x)) {
      return xa_mod_uses_pat_names(al_cons(al_head(x), al_cons(al_tail(x), rem)), bnd);
    } else {
      return xa_mod_uses_pat_names(rem, bnd);
    }
  }
}

/// Queues sub-patterns and adds record pun binders from record pattern field items `fs` without throwing on malformed input.
[[nodiscard]] AlVal xa_mod_pat_rec_fields(auto fs, auto stk, auto bnd) {
  if (al_is_null(al_is_pair(fs))) {
    return al_cons(stk, bnd);
  } else {
    const auto it = al_head(fs);
    const auto n = al_if((al_is_pair(it) && al_truthy(xa_proper_list_p(it))), [&]() { return xa_list_len(it); }, [&]() { return int64_t{0}; });
    if (al_equal(n, int64_t{1})) {
      const auto ks = xa_rec_kw_name(al_head(it));
      if (al_is_null(ks)) {
        return xa_mod_pat_rec_fields(al_tail(fs), stk, bnd);
      } else {
        const auto nm = al_string_downcase(al_sub(ks, int64_t{1}, al_len(ks)));
        return xa_mod_pat_rec_fields(
          al_tail(fs),
          stk,
          al_if(al_truthy(xa_str_in(nm, "_", "nil", "t")), [&]() { return bnd; }, [&]() { return xa_avl_put(nm, true, bnd); })
        );
      }
    } else if (al_equal(n, int64_t{2})) {
      return xa_mod_pat_rec_fields(al_tail(fs), al_cons(al_nth(int64_t{1}, it), stk), bnd);
    } else if (al_equal(n, int64_t{3}) || al_equal(n, int64_t{4})) {
      return xa_mod_pat_rec_fields(al_tail(fs), al_cons(al_nth(int64_t{2}, it), stk), bnd);
    } else {
      return xa_mod_pat_rec_fields(al_tail(fs), stk, bnd);
    }
  }
}

/// Explicit-stack walk extracting every lowercase binder name of pattern worklist `stk` into AVL set `bnd`
/// (handling `record` puns/defaults, `(: p T)` type patterns, and skipping `quote`, `__xa_vec_lit`, and `_`/`nil`/`t`).
[[nodiscard]] AlVal xa_mod_pat_bind_loop(auto stk, auto bnd) {
  if (al_is_null(stk)) {
    return bnd;
  } else {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(p) || al_eq(p, true) || al_is_int(p) || al_is_str(p)) {
      return xa_mod_pat_bind_loop(rem, bnd);
    } else if (al_is_sym(p)) {
      const auto sn = al_string_downcase(al_str(p));
      return xa_mod_pat_bind_loop(
        rem,
        al_if(al_truthy(xa_str_in(sn, "_", "nil", "t")), [&]() { return bnd; }, [&]() { return xa_avl_put(sn, true, bnd); })
      );
    } else if (al_is_pair(p)) {
      const auto hn = al_if((al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))), [&]() { return al_string_downcase(al_str(al_head(p))); }, [&]() { return ""; });
      if (al_truthy(xa_str_in(hn, "quote", "__xa_vec_lit"))) {
        return xa_mod_pat_bind_loop(rem, bnd);
      } else if (al_equal(hn, ":")) {
        return xa_mod_pat_bind_loop(
          al_if(al_is_pair(al_tail(p)), [&]() { return al_cons(al_nth(int64_t{1}, p), rem); }, [&]() { return rem; }),
          bnd
        );
      } else if (al_equal(hn, "record")) {
        const auto pr = xa_mod_pat_rec_fields(al_tail(p), rem, bnd);
        return xa_mod_pat_bind_loop(al_head(pr), al_tail(pr));
      } else {
        return xa_mod_pat_bind_loop(xa_mod_push_any(al_tail(p), rem), bnd);
      }
    } else {
      return xa_mod_pat_bind_loop(rem, bnd);
    }
  }
}

/// Adds the binder names of one match clause pattern `pat` to `bnd` (bare top-level `else` catch-all binds nothing).
[[nodiscard]] AlVal xa_mod_clause_pat_bind_avl(auto pat, auto bnd) {
  if (al_is_sym(pat) && (!al_is_null(pat)) && al_equal(al_string_downcase(al_str(pat)), "else")) {
    return bnd;
  } else {
    return xa_mod_pat_bind_loop(al_list(pat), bnd);
  }
}

/// Pushes each element of `xs` onto the call-head work stack under binder set `bnd`.
[[nodiscard]] AlVal xa_mod_uses_push(auto xs, auto bnd, auto stk) {
  if (al_is_null(al_is_pair(xs))) {
    return stk;
  } else {
    return xa_mod_uses_push(al_tail(xs), bnd, al_cons(al_cons(al_head(xs), bnd), stk));
  }
}

/// Pushes each clause body of a `match` / `recv-match` (`patp`: under the pattern's variables, with `(:after ms)`
/// timeouts when `isrecv` and record defaults scanned under outer `bnd`) or of a `case` (keys are data).
[[nodiscard]] AlVal xa_mod_uses_clauses(auto cs, auto bnd, auto patp, auto isrecv, auto stk) {
  if (al_is_null(al_is_pair(cs))) {
    return stk;
  } else {
    return xa_mod_uses_clauses(
      al_tail(cs),
      bnd,
      patp,
      isrecv,
      [&]() -> AlVal {
        const auto c = al_head(cs);
        if (al_is_null(al_is_pair(c))) {
          return stk;
        } else if (al_truthy(isrecv) &&
          al_is_pair(al_head(c)) &&
          al_is_sym(al_head(al_head(c))) &&
          al_equal(al_string_downcase(al_str(al_head(al_head(c)))), ":after") &&
          al_is_pair(al_tail(al_head(c)))) {
          return xa_mod_uses_push(
            xa_list_tail_safe(c, int64_t{1}),
            bnd,
            al_cons(al_cons(al_nth(int64_t{1}, al_head(c)), bnd), stk)
          );
        } else {
          return xa_mod_uses_push(
            xa_list_tail_safe(c, int64_t{1}),
            al_if(al_truthy(patp), [&]() { return xa_mod_clause_pat_bind_avl(al_head(c), bnd); }, [&]() { return bnd; }),
            al_if(al_truthy(patp), [&]() { return xa_mod_uses_push(xa_mpat_dflt_exprs(al_head(c)), bnd, stk); }, [&]() { return stk; })
          );
        }
      }()
    );
  }
}

/// Pushes `if-some` / `when-some` sequential initializers, then-branch (under new binders), and optional else (outer `bnd`).
[[nodiscard]] AlVal xa_mod_uses_some(auto x, auto hn, auto bnd, auto rem) {
  const auto spec = xa_list_nth_safe(x, int64_t{1});
  const auto bs = al_if((al_is_pair(spec) && al_is_sym(al_head(spec))), [&]() { return al_list(spec); }, [&]() { return spec; });
  const auto nb = xa_mod_uses_bind_names(bs, bnd);
  const auto rest = xa_list_tail_safe(x, int64_t{2});
  const auto s0 = [&]() -> AlVal {
    if (al_equal(hn, "if-some")) {
      const auto s1 = al_if((al_is_pair(rest) && al_is_pair(al_tail(rest))), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, rest), bnd), rem); }, [&]() { return rem; });
      if (al_is_pair(rest)) {
        return al_cons(al_cons(al_head(rest), nb), s1);
      } else {
        return s1;
      }
    } else {
      return xa_mod_uses_push(rest, nb, rem);
    }
  }();
  return xa_mod_uses_let_inits(bs, true, bnd, s0);
}

/// Pushes `if-match` / `when-match` scrutinee, record defaults, then/body (under pattern binders), and optional else (outer `bnd`).
[[nodiscard]] AlVal xa_mod_uses_ifmatch(auto x, auto hn, auto bnd, auto rem) {
  const auto pat = xa_list_nth_safe(x, int64_t{1});
  const auto scr = xa_list_nth_safe(x, int64_t{2});
  const auto rest = xa_list_tail_safe(x, int64_t{3});
  const auto nb = xa_mod_pat_bind_loop(al_list(pat), bnd);
  const auto s0 = [&]() -> AlVal {
    if (al_equal(hn, "if-match")) {
      const auto s1 = al_if((al_is_pair(rest) && al_is_pair(al_tail(rest))), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, rest), bnd), rem); }, [&]() { return rem; });
      if (al_is_pair(rest)) {
        return al_cons(al_cons(al_head(rest), nb), s1);
      } else {
        return s1;
      }
    } else {
      return xa_mod_uses_push(rest, nb, rem);
    }
  }();
  return al_cons(al_cons(scr, bnd), xa_mod_uses_push(xa_mpat_dflt_exprs(pat), bnd, s0));
}

/// Lowercase names called in head position by the work stack's expressions, as an AVL set. Lexically bound names
/// (parameters, `let` / `bind` / `lambda` / `match` / `if-some` / `if-match` binders) and quoted data never count:
/// only a call of a free name can be captured by a module-scope binding of that name. Threading steps (`->>`, `->`)
/// name functions in argument position, and `quasiquote` templates are code wherever they unquote, so both are scanned.
[[nodiscard]] AlVal xa_mod_uses_loop(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto it = al_head(stk);
    const auto x = al_head(it);
    const auto bnd = al_tail(it);
    const auto rem = al_tail(stk);
    const auto hn = al_if(al_is_pair(x), [&]() { return xa_mpm_head(x); }, [&]() { return ""; });
    if (al_is_null(al_is_pair(x))) {
      return xa_mod_uses_loop(rem, acc);
    } else if (al_truthy(xa_str_in(hn, "quote", "__xa_vec_lit"))) {
      return xa_mod_uses_loop(rem, acc);
    } else if (al_equal(hn, "quasiquote")) {
      return xa_mod_uses_loop(
        xa_mod_uses_push(
          xa_chk_push_qq_unq_raw(
            al_list(al_cons(xa_list_nth_safe(x, int64_t{1}), int64_t{0})),
            nullptr
          ),
          bnd,
          rem
        ),
        acc
      );
    } else if (al_truthy(xa_str_in(hn, "let", "let*", "par-let"))) {
      return xa_mod_uses_loop(xa_mod_uses_let(x, hn, bnd, rem), acc);
    } else if (al_truthy(xa_str_in(hn, "lambda", "bind", "mv-let"))) {
      return xa_mod_uses_loop(
        xa_mod_uses_push(
          xa_list_tail_safe(x, (al_equal(hn, "lambda") ? int64_t{2} : int64_t{3})),
          xa_mod_uses_pat_names(al_list(xa_list_nth_safe(x, int64_t{1})), bnd),
          al_if(al_equal(hn, "lambda"), [&]() { return rem; }, [&]() { return xa_mod_uses_push(al_list(xa_list_nth_safe(x, int64_t{2})), bnd, rem); })
        ),
        acc
      );
    } else if (al_equal(hn, "match")) {
      return xa_mod_uses_loop(
        xa_mod_uses_clauses(
          xa_list_tail_safe(x, int64_t{2}),
          bnd,
          true,
          nullptr,
          xa_mod_uses_push(al_list(xa_list_nth_safe(x, int64_t{1})), bnd, rem)
        ),
        acc
      );
    } else if (al_equal(hn, "recv-match")) {
      return xa_mod_uses_loop(
        xa_mod_uses_clauses(xa_list_tail_safe(x, int64_t{1}), bnd, true, true, rem),
        acc
      );
    } else if (al_truthy(xa_str_in(hn, "if-some", "when-some"))) {
      return xa_mod_uses_loop(xa_mod_uses_some(x, hn, bnd, rem), acc);
    } else if (al_truthy(xa_str_in(hn, "if-match", "when-match"))) {
      return xa_mod_uses_loop(xa_mod_uses_ifmatch(x, hn, bnd, rem), acc);
    } else if (al_equal(hn, "case")) {
      return xa_mod_uses_loop(
        xa_mod_uses_clauses(
          xa_list_tail_safe(x, int64_t{2}),
          bnd,
          nullptr,
          nullptr,
          xa_mod_uses_push(al_list(xa_list_nth_safe(x, int64_t{1})), bnd, rem)
        ),
        acc
      );
    } else if (al_equal(hn, "cond")) {
      return xa_mod_uses_loop(
        xa_mod_uses_cond_clauses(xa_list_tail_safe(x, int64_t{1}), bnd, rem),
        acc
      );
    } else if (al_truthy(xa_str_in(hn, "->>", "->"))) {
      return xa_mod_uses_loop(xa_mod_uses_steps(xa_list_tail_safe(x, int64_t{1}), bnd, rem), acc);
    } else {
      const auto h = al_head(x);
      const auto nm = al_if((al_is_sym(h) && (!al_is_null(h))), [&]() { return al_string_downcase(al_str(h)); }, [&]() { return nullptr; });
      const auto acc2 = al_if((al_is_null(nm) || (!(al_is_null(xa_sb_has_p(nm, bnd))))), [&]() { return acc; }, [&]() { return xa_avl_put(nm, true, acc); });
      return xa_mod_uses_loop(
        xa_mod_uses_push(
          al_if(al_is_pair(h), [&]() { return x; }, [&]() { return xa_list_tail_safe(x, int64_t{1}); }),
          bnd,
          rem
        ),
        acc2
      );
    }
  }
}

/// Pushes a `let` family form: the body sees every binder, while a `let*` initializer sees only the binders before
/// it and a `let` or `par-let` initializer only the outer ones.
[[nodiscard]] AlVal xa_mod_uses_let(auto x, auto hn, auto bnd, auto rem) {
  const auto bs = xa_list_nth_safe(x, int64_t{1});
  const auto nb = xa_mod_uses_bind_names(bs, bnd);
  return xa_mod_uses_let_inits(
    bs,
    al_equal(hn, "let*"),
    bnd,
    xa_mod_uses_push(xa_list_tail_safe(x, int64_t{2}), nb, rem)
  );
}

/// Pushes each initializer of a binding list under the binders in scope for it.
[[nodiscard]] AlVal xa_mod_uses_let_inits(auto bs, auto seq, auto bnd, auto stk) {
  if (al_is_null(al_is_pair(bs))) {
    return stk;
  } else {
    return xa_mod_uses_let_inits(
      al_tail(bs),
      seq,
      al_if(al_truthy(seq), [&]() { return xa_mod_uses_bind_one(xa_mod_uses_bind_name(al_head(bs)), bnd); }, [&]() { return bnd; }),
      xa_mod_uses_push(xa_list_tail_safe(al_head(bs), int64_t{1}), bnd, stk)
    );
  }
}

/// Pushes the steps of a `->>` / `->` chain: a bare symbol step names the function the chain calls.
[[nodiscard]] AlVal xa_mod_uses_steps(auto xs, auto bnd, auto stk) {
  if (al_is_null(al_is_pair(xs))) {
    return stk;
  } else {
    return xa_mod_uses_steps(
      al_tail(xs),
      bnd,
      al_if((al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs)))), [&]() { return al_cons(al_cons(al_list(al_head(xs)), bnd), stk); }, [&]() { return al_cons(al_cons(al_head(xs), bnd), stk); })
    );
  }
}

/// Pushes every element of each `cond` clause: a clause is a test plus body forms, never a call.
[[nodiscard]] AlVal xa_mod_uses_cond_clauses(auto cs, auto bnd, auto stk) {
  if (al_is_null(al_is_pair(cs))) {
    return stk;
  } else {
    return xa_mod_uses_cond_clauses(
      al_tail(cs),
      bnd,
      al_if(al_is_pair(al_head(cs)), [&]() { return xa_mod_uses_push(al_head(cs), bnd, stk); }, [&]() { return stk; })
    );
  }
}

/// Body forms of a definition: the `-> <type>` return annotation and the effect tags that follow it name types and
/// effects, not calls, so the scanner starts after them.
[[nodiscard]] AlVal xa_mod_def_body(auto rest) {
  if (al_is_null(al_is_pair(rest))) {
    return nullptr;
  } else if (al_is_sym(al_head(rest)) && al_equal(al_str(al_head(rest)), "->")) {
    return xa_mod_def_body(xa_list_tail_safe(rest, int64_t{2}));
  } else if (al_truthy(xa_mod_eff_form_p(al_head(rest)))) {
    return xa_mod_def_body(al_tail(rest));
  } else {
    return rest;
  }
}

/// Whether a form is an effect tag (`!io`) or a list of them.
[[nodiscard]] AlVal xa_mod_eff_form_p(auto x) {
  if (al_is_sym(x) && (!al_is_null(x))) {
    return xa_mod_bang_name_p(al_str(x));
  } else if (al_is_pair(x) && al_is_sym(al_head(x)) && (!al_is_null(al_head(x)))) {
    return xa_mod_bang_name_p(al_str(al_head(x)));
  } else {
    return nullptr;
  }
}

/// Whether a symbol name starts with `!`.
[[nodiscard]] AlVal xa_mod_bang_name_p(auto s) {
  return ((al_len(s) > int64_t{1}) && al_equal(al_sub(s, int64_t{0}, int64_t{1}), "!"));
}

/// Adds the lowercase parameter names of a definition header's parameter list to `bnd`.
[[nodiscard]] AlVal xa_mod_uses_param_names(auto ps, auto bnd) {
  if (al_is_null(al_is_pair(ps))) {
    return bnd;
  } else {
    return xa_mod_uses_param_names(
      al_tail(ps),
      [&]() -> AlVal {
        const auto p = al_head(ps);
        if (al_is_sym(p) && (!al_is_null(p))) {
          return xa_avl_put(al_string_downcase(al_str(p)), true, bnd);
        } else if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
          return xa_avl_put(al_string_downcase(al_str(al_head(p))), true, bnd);
        } else {
          return bnd;
        }
      }()
    );
  }
}

/// Call heads of one module-body form: a definition's body under its parameter names, an impl block's methods, or a
/// top-level expression. A `defmacro` body is walked raw (every symbol of a template can become a call head), and
/// declarations and `import` / `export` clauses name nothing the body calls.
[[nodiscard]] AlVal xa_mod_form_uses(auto f, auto acc) {
  const auto hn = xa_mpm_head(f);
  if (al_truthy(xa_str_in(hn, "import", "export", "type"))) {
    return acc;
  } else if (al_truthy(xa_str_in(hn, "struct", "defstruct"))) {
    return xa_mod_uses_loop(
      xa_mod_uses_specs(xa_list_tail_safe(f, int64_t{2}), nullptr, nullptr),
      acc
    );
  } else if (al_equal(hn, "data")) {
    return xa_mod_uses_loop(
      xa_mod_uses_variant_specs(xa_list_tail_safe(f, int64_t{2}), nullptr),
      acc
    );
  } else if (al_equal(hn, "trait")) {
    return xa_mod_trait_uses(xa_list_tail_safe(f, int64_t{2}), acc);
  } else if (al_equal(hn, "defmacro") && al_is_pair(al_tail(f))) {
    return xa_mpm_sym_set_loop(al_list(xa_list_tail_safe(f, int64_t{2})), acc);
  } else if (al_truthy(xa_str_in(hn, "def", "def-", "defun", "defun-local")) && al_is_pair(al_tail(f))) {
    const auto bnd = xa_mod_uses_param_names(xa_list_nth_safe(f, int64_t{2}), nullptr);
    return xa_mod_uses_loop(
      xa_mod_uses_push(
        xa_mod_def_body(xa_list_tail_safe(f, int64_t{3})),
        bnd,
        xa_mod_uses_specs(xa_list_nth_safe(f, int64_t{2}), bnd, nullptr)
      ),
      acc
    );
  } else if (al_equal(hn, "impl") && al_is_pair(al_tail(f))) {
    return xa_mod_impl_uses(xa_list_tail_safe(f, int64_t{2}), acc);
  } else {
    return xa_mod_uses_loop(al_list(al_cons(f, nullptr)), acc);
  }
}

/// Pushes the refinement predicate of each `(name type pred ...)` spec: a predicate is code, a type is not.
[[nodiscard]] AlVal xa_mod_uses_specs(auto ps, auto bnd, auto stk) {
  if (al_is_null(al_is_pair(ps))) {
    return stk;
  } else {
    return xa_mod_uses_specs(
      al_tail(ps),
      bnd,
      al_if(al_is_pair(al_head(ps)), [&]() { return xa_mod_uses_push(xa_list_tail_safe(al_head(ps), int64_t{2}), bnd, stk); }, [&]() { return stk; })
    );
  }
}

/// Pushes the refinement predicates of every variant's fields in a `data` declaration.
[[nodiscard]] AlVal xa_mod_uses_variant_specs(auto vs, auto stk) {
  if (al_is_null(al_is_pair(vs))) {
    return stk;
  } else {
    return xa_mod_uses_variant_specs(
      al_tail(vs),
      al_if(al_is_pair(al_head(vs)), [&]() { return xa_mod_uses_specs(xa_list_tail_safe(al_head(vs), int64_t{1}), nullptr, stk); }, [&]() { return stk; })
    );
  }
}

/// Call heads of the default method bodies a trait declaration carries; its signatures declare no calls.
[[nodiscard]] AlVal xa_mod_trait_uses(auto ms, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return acc;
  } else {
    return xa_mod_trait_uses(
      al_tail(ms),
      [&]() -> AlVal {
        if (al_is_pair(al_head(ms)) &&
          al_is_sym(al_head(al_head(ms))) &&
          al_truthy(xa_str_in(
            al_string_downcase(al_str(al_head(al_head(ms)))),
            "def",
            "def-",
            "defun",
            "defun-local"
          ))) {
          return xa_mod_form_uses(al_head(ms), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Call heads of an impl block's method definitions.
[[nodiscard]] AlVal xa_mod_impl_uses(auto ms, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return acc;
  } else {
    return xa_mod_impl_uses(
      al_tail(ms),
      al_if(al_is_pair(al_head(ms)), [&]() { return xa_mod_form_uses(al_head(ms), acc); }, [&]() { return acc; })
    );
  }
}

/// Call heads of a whole module body.
[[nodiscard]] AlVal xa_mod_body_uses(auto body, auto acc) {
  if (al_is_null(al_is_pair(body))) {
    return acc;
  } else {
    return xa_mod_body_uses(al_tail(body), xa_mod_form_uses(al_head(body), acc));
  }
}

/// Adds each name of `ks` the module body calls to `acc` as `name -> "<what> in module <mname>"`, skipping the
/// methods of its own traits (`own`), which shadow a top-level trait's method of the same name by design; `pfx` is
/// nil for the body's own definitions and macros or the module an unqualified import binds `ks` from.
[[nodiscard]] AlVal xa_mod_scope_binds(auto ks, auto own, auto uses, auto pfx, auto mname, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_mod_scope_binds(
      al_tail(ks),
      own,
      uses,
      pfx,
      mname,
      [&]() -> AlVal {
        if (al_truthy(xa_sb_has_p(al_head(ks), own)) || al_is_null(xa_sb_has_p(al_head(ks), uses))) {
          return acc;
        } else {
          return xa_avl_put(
            al_head(ks),
            al_cat(al_if(al_is_null(pfx), [&]() { return al_cat("the definition of ", al_head(ks)); }, [&]() { return al_cat("imported ", al_cat(pfx, al_cat("/", al_head(ks)))); }), al_cat(" in module ", mname)),
            acc
          );
        }
      }()
    );
  }
}

/// Adds the names each unqualified `(import ...)` clause of a module body binds and calls (`:only` names, or every
/// export when there is neither `:as` nor `:only`) to `acc` through `xa-mod-scope-binds`.
[[nodiscard]] AlVal xa_mod_import_binds(auto body, auto modmap, auto uses, auto mname, auto acc) {
  if (al_is_null(al_is_pair(body))) {
    return acc;
  } else {
    const auto f = al_head(body);
    const auto tname = [&]() -> AlVal {
      if (al_equal(xa_mpm_head(f), "import") &&
        al_is_pair(al_tail(f)) &&
        al_is_sym(al_nth(int64_t{1}, f))) {
        return al_string_downcase(al_str(al_nth(int64_t{1}, f)));
      } else {
        return nullptr;
      }
    }();
    const auto mhit = al_if(al_is_null(tname), [&]() { return nullptr; }, [&]() { return xa_avl_get(tname, modmap); });
    const auto expmap = al_if(al_is_null(mhit), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(mhit)); });
    const auto opts = al_if(al_is_null(mhit), [&]() { return nullptr; }, [&]() { return xa_mod_parse_imp_opts(al_tail(al_tail(f)), tname, expmap, nullptr, nullptr, nullptr); });
    const auto ks = [&]() -> AlVal {
      if (al_is_null(opts) || (!(al_is_null(al_nth(int64_t{0}, opts))))) {
        return nullptr;
      } else {
        return xa_avl_keys_stk(
          al_list(al_if(al_truthy(al_nth(int64_t{2}, opts)), [&]() { return al_nth(int64_t{1}, opts); }, [&]() { return expmap; })),
          nullptr
        );
      }
    }();
    return xa_mod_import_binds(
      al_tail(body),
      modmap,
      uses,
      mname,
      xa_mod_scope_binds(ks, nullptr, uses, tname, mname, acc)
    );
  }
}

/// Every unqualified name the `(module ...)` bodies of `forms` bind and call, merged into one map
/// `name -> "<what> in module <m>"` for the trait-method capture checks.
[[nodiscard]] AlVal xa_mod_scope_binds_all(auto forms, auto modmap, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto mname = [&]() -> AlVal {
      if (al_equal(xa_mpm_head(f), "module") &&
        al_is_pair(al_tail(f)) &&
        al_is_sym(al_nth(int64_t{1}, f))) {
        return al_string_downcase(al_str(al_nth(int64_t{1}, f)));
      } else {
        return nullptr;
      }
    }();
    const auto mhit = al_if(al_is_null(mname), [&]() { return nullptr; }, [&]() { return xa_avl_get(mname, modmap); });
    const auto body = al_if(al_is_null(mhit), [&]() { return nullptr; }, [&]() { return al_tail(al_tail(f)); });
    const auto uses = al_if(al_is_null(mhit), [&]() { return nullptr; }, [&]() { return xa_mod_body_uses(body, nullptr); });
    return xa_mod_scope_binds_all(
      al_tail(forms),
      modmap,
      [&]() -> AlVal {
        if (al_is_null(uses)) {
          return acc;
        } else {
          return xa_mod_import_binds(
            body,
            modmap,
            uses,
            mname,
            xa_mod_scope_binds(
              xa_avl_keys_stk(al_list(al_nth(int64_t{1}, al_tail(mhit))), nullptr),
              xa_mod_own_trait_methods(body, nullptr),
              uses,
              nullptr,
              mname,
              acc
            )
          );
        }
      }()
    );
  }
}

/// Module-scope bindings of a unit's own modules, collected before macro expansion flattens them so every wave's
/// macro-generated top-level `(trait ...)` is checked against them too (`xa-umac-chk-scope-traits`).
[[nodiscard]] AlVal xa_mod_scope_bind_map(auto forms, auto ifm) {
  const auto outer_types = xa_mod_ifm_types(ifm, nullptr);
  const auto seed_mods = xa_mod_ifm_mods(ifm, nullptr);
  const auto global_types = xa_mod_prescan_types(forms, outer_types);
  const auto global_decls = xa_mod_put_tdecls(
    xa_avl_keys_stk(al_list(global_types), nullptr),
    global_types,
    nullptr
  );
  const auto mod_exptyps = xa_mod_prescan_mod_exptyps(
    forms,
    xa_mod_seed_exptyps(xa_avl_keys_stk(al_list(seed_mods), nullptr), seed_mods, nullptr)
  );
  const auto col = xa_mod_collect_loop(
    forms,
    seed_mods,
    nullptr,
    nullptr,
    nullptr,
    global_decls,
    mod_exptyps
  );
  return xa_mod_scope_binds_all(forms, al_nth(int64_t{0}, col), nullptr);
}

/// A trait method visible in a module body (a top-level trait's, or one a sibling interface seeds) may not be called
/// there under a name an unqualified binding of that body takes (a definition, a macro or an unqualified import),
/// exactly as at the top level: the binding would silently capture the call.
[[nodiscard]] AlVal xa_mod_chk_scope_traits(auto forms, auto ifm, auto modmap) {
  const auto binds = al_if(al_is_null(modmap), [&]() { return nullptr; }, [&]() { return xa_mod_scope_binds_all(forms, modmap, nullptr); });
  if (al_is_null(binds)) {
    return true;
  } else {
    return xa_umac_chk_scope_traits(
      al_if(al_is_null(ifm), [&]() { return forms; }, [&]() { return xa_append_fast(forms, ifm); }),
      binds
    );
  }
}

/// Rejects any top-level trait of `forms`, written or emitted by a macro wave, whose method name a module-scope
/// binding of `binds` takes and calls.
[[nodiscard]] AlVal xa_umac_chk_scope_traits(auto forms, auto binds) {
  if (al_is_null(binds)) {
    return true;
  } else {
    const auto hit = xa_tr_macro_hit(xa_mod_trait_forms(forms, nullptr), binds);
    if (al_is_null(hit)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Trait error: method ", al_cat(al_head(hit), al_cat(" of trait ", al_cat(al_tail(hit), al_cat(" collides with ", al_tail(xa_avl_get(al_head(hit), binds)))))))));
    }
  }
}

/// The top-level `(trait ...)` forms and seeded `__xa_trait_meta` records of `forms`, in order.
[[nodiscard]] AlVal xa_mod_trait_forms(auto forms, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return al_reverse(acc);
  } else {
    const auto hn = xa_mpm_head(al_head(forms));
    return xa_mod_trait_forms(
      al_tail(forms),
      al_if(al_truthy(xa_str_in(hn, "trait", "__xa_trait_meta", "__xa_trait_meta2")), [&]() { return al_cons(al_head(forms), acc); }, [&]() { return acc; })
    );
  }
}

/// Union the unit's written module privacy with its authenticated expansion metadata; written ownership wins.
[[nodiscard]] AlVal xa_mod_unit_privmap(auto forms, auto ifm, auto xme) {
  const auto own = al_if(al_truthy(xa_mod_has_forms_p(forms)), [&]() { return al_tail(xa_mod_unit_iface(forms, ifm)); }, [&]() { return nullptr; });
  if (al_is_null(xme)) {
    return own;
  } else {
    return xa_mod_priv_union(xa_avl_keys_stk(al_list(xme), nullptr), xme, own);
  }
}

/// Adds the entries of `src` that `dst` does not already own.
[[nodiscard]] AlVal xa_mod_priv_union(auto ks, auto src, auto dst) {
  if (al_is_null(ks)) {
    return dst;
  } else {
    return xa_mod_priv_union(
      al_tail(ks),
      src,
      al_if(al_is_null(xa_avl_get(al_head(ks), dst)), [&]() { return xa_avl_put(al_head(ks), al_tail(xa_avl_get(al_head(ks), src)), dst); }, [&]() { return dst; })
    );
  }
}

/// Write privacy, optional vector aliases, and optional module interface metas in the authenticated XME payload.
[[nodiscard]] AlVal xa_mod_privmeta_src_ex(auto privmap, auto aliases, auto mod_metas) {
  if (al_is_null(privmap) && al_is_null(aliases) && al_is_null(mod_metas)) {
    return nullptr;
  } else {
    const auto pm = al_list(
      al_sym("quote"),
      xa_mod_priv_alist(xa_avl_keys_stk(al_list(privmap), nullptr), privmap, nullptr)
    );
    if (!al_is_null(mod_metas)) {
      return al_list(
        al_sym("__xa_mod_priv_meta"),
        pm,
        al_list(al_sym("quote"), aliases),
        al_list(al_sym("quote"), xa_xao_mod_metas_to_entries(mod_metas, nullptr))
      );
    } else if (al_is_null(aliases)) {
      return al_list(al_sym("__xa_mod_priv_meta"), pm);
    } else {
      return al_list(al_sym("__xa_mod_priv_meta"), pm, al_list(al_sym("quote"), aliases));
    }
  }
}

/// `((name . owner) ...)` of a privacy map, in canonical key order.
[[nodiscard]] AlVal xa_mod_priv_alist(auto ks, auto privmap, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    return xa_mod_priv_alist(
      al_tail(ks),
      privmap,
      al_cons(al_cons(al_head(ks), al_tail(xa_avl_get(al_head(ks), privmap))), acc)
    );
  }
}

/// Whether `forms` carry a top-level privacy record.
[[nodiscard]] AlVal xa_mod_has_privmeta_p(auto forms) {
  if (al_is_null(al_is_pair(forms))) {
    return nullptr;
  } else if (al_equal(xa_mpm_head(al_head(forms)), "__xa_mod_priv_meta")) {
    return true;
  } else {
    return xa_mod_has_privmeta_p(al_tail(forms));
  }
}

/// Decode authenticated XME records into `(list forms privmap mod-metas)` with shared vector identity restored.
[[nodiscard]] AlVal xa_mod_xao_xme_meta(auto forms) {
  if (al_is_null(xa_mod_has_privmeta_p(forms))) {
    return al_list(forms, nullptr, nullptr);
  } else {
    return xa_mod_xao_privmeta_loop(forms, nullptr, nullptr, nullptr, nullptr);
  }
}

/// Decode the authenticated XME records, returning `(forms . privmap)` with shared vector identity restored.
[[nodiscard]] AlVal xa_mod_xao_privmeta(auto forms) {
  const auto r = xa_mod_xao_xme_meta(forms);
  return al_cons(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r));
}

/// Separate metadata from code before restoring aliases; ordinary compiler entry points reject the record.
[[nodiscard]] AlVal xa_mod_xao_privmeta_loop(auto forms, auto pm, auto aliases, auto mods, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return al_list(xa_xme_restore_aliases(al_reverse(acc), aliases), pm, mods);
  } else {
    const auto f = al_head(forms);
    if (al_equal(xa_mpm_head(f), "__xa_mod_priv_meta")) {
      const auto a = xa_list_nth_safe(f, int64_t{2});
      const auto m = xa_list_nth_safe(f, int64_t{3});
      const auto nmods = al_if((al_is_pair(m) && al_eq(al_head(m), al_sym("quote"))), [&]() { return xa_append_fast(mods, xa_xao_read_pre_mods(xa_list_nth_safe(m, int64_t{1}), nullptr)); }, [&]() { return mods; });
      return xa_mod_xao_privmeta_loop(
        al_tail(forms),
        xa_mod_priv_from_src(xa_list_nth_safe(f, int64_t{1}), pm),
        al_if((al_is_pair(a) && al_eq(al_head(a), al_sym("quote"))), [&]() { return xa_list_nth_safe(a, int64_t{1}); }, [&]() { return aliases; }),
        nmods,
        acc
      );
    } else {
      return xa_mod_xao_privmeta_loop(al_tail(forms), pm, aliases, mods, al_cons(f, acc));
    }
  }
}

/// Rebuilds a privacy map from the `((name . owner) ...)` alist a printed record carries; entries of any other shape
/// are ignored, and a hand-written record can only make more names private, never fewer.
[[nodiscard]] AlVal xa_mod_priv_from_src(auto x, auto pm) {
  return xa_mod_priv_put_alist(
    al_if((al_equal(xa_mpm_head(x), "quote") && al_is_pair(al_tail(x))), [&]() { return xa_list_nth_safe(x, int64_t{1}); }, [&]() { return x; }),
    pm
  );
}

/// Accumulating half of `xa-mod-priv-from-src`.
[[nodiscard]] AlVal xa_mod_priv_put_alist(auto al, auto pm) {
  if (al_is_null(al_is_pair(al))) {
    return pm;
  } else {
    return xa_mod_priv_put_alist(
      al_tail(al),
      [&]() -> AlVal {
        const auto e = al_head(al);
        if (al_is_pair(e) && al_is_str(al_head(e)) && al_is_str(al_tail(e))) {
          return xa_avl_put(al_head(e), al_tail(e), pm);
        } else {
          throw std::runtime_error(al_str("Module error: malformed module privacy record"));
        }
      }()
    );
  }
}

/// Leading `(module ...)` forms of `forms` and the forms after them: `(mods . rest)`.
[[nodiscard]] AlVal xa_mpp_split(auto forms, auto acc) {
  if (al_is_pair(forms) && al_equal(xa_mpm_head(al_head(forms)), "module")) {
    return xa_mpp_split(al_tail(forms), al_cons(al_head(forms), acc));
  } else {
    return al_cons(al_reverse(acc), forms);
  }
}

/// True when no form of `forms` is a `(module ...)` declaration.
[[nodiscard]] AlVal xa_mpp_no_mods_p(auto forms) {
  if (al_is_null(al_is_pair(forms))) {
    return true;
  } else if (al_equal(xa_mpm_head(al_head(forms)), "module")) {
    return nullptr;
  } else {
    return xa_mpp_no_mods_p(al_tail(forms));
  }
}

/// Body forms of module `mname` without the definitions the reference expansion pruned (`mname/name` absent from
/// `rdefs`, e.g. helpers only its macros called).
[[nodiscard]] AlVal xa_mpp_keep_defs(auto body, auto mname, auto rdefs, auto acc) {
  if (al_is_null(al_is_pair(body))) {
    return al_reverse(acc);
  } else {
    const auto nm = xa_umac_any_def_name(al_head(body));
    return xa_mpp_keep_defs(
      al_tail(body),
      mname,
      rdefs,
      al_if(((!al_is_null(nm)) && al_is_null(xa_avl_get(al_cat(mname, al_cat("/", nm)), rdefs))), [&]() { return acc; }, [&]() { return al_cons(al_head(body), acc); })
    );
  }
}

/// Header clauses with the macro names of `mset` dropped from every `(export ...)`: the expansion consumed the macros.
[[nodiscard]] AlVal xa_mpp_hdrs(auto hdrs, auto mset, auto acc) {
  if (al_is_null(hdrs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(hdrs);
    return xa_mpp_hdrs(
      al_tail(hdrs),
      mset,
      al_cons(al_if(al_equal(xa_mpm_head(f), "export"), [&]() { return al_cons(al_head(f), xa_mpp_drop_syms(al_tail(f), mset, nullptr)); }, [&]() { return f; }), acc)
    );
  }
}

/// Elements of `syms` other than symbols naming a key of `mset`.
[[nodiscard]] AlVal xa_mpp_drop_syms(auto syms, auto mset, auto acc) {
  if (al_is_null(al_is_pair(syms))) {
    return al_reverse(acc);
  } else {
    return xa_mpp_drop_syms(
      al_tail(syms),
      mset,
      [&]() -> AlVal {
        if (al_is_sym(al_head(syms)) &&
          (!al_is_null(al_head(syms))) &&
          (!(al_is_null(xa_avl_get(al_string_downcase(al_str(al_head(syms))), mset))))) {
          return acc;
        } else {
          return al_cons(al_head(syms), acc);
        }
      }()
    );
  }
}

/// Expands a module body's own macros in isolation, as Tier 1 does (`xa-mpm-body-prep`, the waves, `xa-mpm-body-post`),
/// returning `(t . expanded-body)`, or nil when any step rejects the body.
// effects: (!try !jit)
[[nodiscard]] AlVal xa_mpp_expand_body(auto body) {
  const auto pr = al_try([=]() -> AlVal {
    return xa_mpm_body_prep(body);
  });
  if (!(al_equal(al_at_c<0>(pr), al_sym("ok")))) {
    return nullptr;
  } else {
    const auto res = xa_umac_run_pass_try_mpm(
      body,
      al_at_c<1>(pr),
      int64_t{0},
      nullptr,
      xa_umac_total_fuel(),
      nullptr,
      nullptr,
      xa_mpm_sym_set_loop(al_list(body), nullptr)
    );
    if (al_is_null(al_head(res))) {
      return nullptr;
    } else {
      const auto po = al_try([=]() -> AlVal {
        return xa_mpm_body_post(al_head(al_tail(res)), al_tail(al_tail(res)));
      });
      if (al_equal(al_at_c<0>(po), al_sym("ok"))) {
        return al_cons(true, al_at_c<1>(po));
      } else {
        return nullptr;
      }
    }
  }
}

/// Module form `mf` with its own macros expanded inside its body and the definitions the reference expansion pruned
/// dropped (`xa-mpp-keep-defs`), or nil when its body cannot be expanded on its own.
// effects: (!try !jit)
[[nodiscard]] AlVal xa_mpp_module(auto mf, auto rdefs) {
  const auto sp = al_try([=]() -> AlVal {
    return xa_mpm_split_body(al_tail(al_tail(mf)), nullptr, nullptr);
  });
  if (!(al_equal(al_at_c<0>(sp), al_sym("ok")))) {
    return nullptr;
  } else {
    const auto hdrs = al_head(al_at_c<1>(sp));
    const auto body = al_tail(al_at_c<1>(sp));
    const auto mset = xa_mpm_macro_names(body, nullptr);
    const auto eb = al_if(al_is_null(mset), [&]() { return al_cons(true, body); }, [&]() { return xa_mpp_expand_body(body); });
    if (al_is_null(eb)) {
      return nullptr;
    } else {
      return al_cons(al_sym("module"), al_cons(al_nth(int64_t{1}, mf), xa_append_fast(
        xa_mpp_hdrs(hdrs, mset, nullptr),
        xa_mpp_keep_defs(
          al_tail(eb),
          al_string_downcase(al_str(al_nth(int64_t{1}, mf))),
          rdefs,
          nullptr
        )
      )));
    }
  }
}

/// `xa-mpp-module` of every leading module form, `(t . modules)`, or nil if any of them fails.
// effects: (!try !jit)
[[nodiscard]] AlVal xa_mpp_modules(auto mods, auto rdefs, auto acc) {
  if (al_is_null(mods)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto m2 = xa_mpp_module(al_head(mods), rdefs);
    if (al_is_null(m2)) {
      return nullptr;
    } else {
      return xa_mpp_modules(al_tail(mods), rdefs, al_cons(m2, acc));
    }
  }
}

/// `(import <mod> :only ())` for each module of `mods`: canonical qualified access with no unqualified binding.
[[nodiscard]] AlVal xa_mpp_imports(auto mods, auto acc) {
  if (al_is_null(mods)) {
    return al_reverse(acc);
  } else {
    return xa_mpp_imports(
      al_tail(mods),
      al_cons(al_list(al_sym("import"), al_nth(int64_t{1}, al_head(mods)), al_sym(":only"), nullptr), acc)
    );
  }
}

/// `xs` without its first `n` elements.
[[nodiscard]] AlVal xa_mpp_drop(auto xs, auto n) {
  if ((n <= int64_t{0}) || al_is_null(al_is_pair(xs))) {
    return xs;
  } else {
    return xa_mpp_drop(al_tail(xs), (n - int64_t{1}));
  }
}

/// Module-preserving source of `forms0` equal (up to gensym numbering) to its flattened reference expansion `ref`, or
/// nil: the leading modules stay `(module ...)` forms (own macros expanded inside, as in Tier 1), the rest comes from
/// `ref`. Flattened text loses the privacy only `__xa_mod_priv_meta` gives struct/data/trait helpers, so a Tier-2
/// cached build of it would export what the direct build keeps private; macro-free programs print the same way, so a
/// Tier-1 pre-expanded bundle and its uncached original give identical `--expand-macros` text.
// effects: (!try !jit)
[[nodiscard]] AlVal xa_mpp_source(auto forms0, auto ref) {
  const auto forms = xa_norm_vec_lits(forms0);
  const auto sp = xa_mpp_split(forms, nullptr);
  const auto mods = al_head(sp);
  const auto mr = al_if((al_is_null(mods) || al_is_null(xa_mpp_no_mods_p(al_tail(sp)))), [&]() { return nullptr; }, [&]() { return xa_mpp_modules(mods, xa_mpm_def_names(ref, nullptr), nullptr); });
  const auto fr = [&]() -> AlVal {
    if (al_is_null(mr)) {
      return nullptr;
    } else {
      return al_try([=]() -> AlVal {
        return xa_mpm_flatten(al_tail(mr));
      });
    }
  }();
  if (al_is_null(fr) || (!(al_equal(al_at_c<0>(fr), al_sym("ok"))))) {
    return nullptr;
  } else {
    const auto cand = xa_append_fast(
      al_tail(mr),
      xa_append_fast(
        xa_mpp_imports(mods, nullptr),
        xa_mpp_drop(ref, xa_list_len(al_at_c<1>(fr)))
      )
    );
    const auto txt = xa_fmt_src_prog_loop(cand, nullptr, xa_std_lparen(), xa_std_rparen());
    const auto chk = al_try([=]() -> AlVal {
      const auto back = xa_norm_vec_lits(xa_std_parse_lisp(txt));
      if (al_truthy(xa_umac_has_defmacro_p(back))) {
        return nullptr;
      } else {
        return xa_expand_program(back);
      }
    });
    if (al_equal(al_at_c<0>(chk), al_sym("ok")) &&
      (!al_is_null(al_at_c<1>(chk))) &&
      al_truthy(xa_mpm_alpha_eq(xa_norm_vec_lits(ref), xa_norm_vec_lits(al_at_c<1>(chk))))) {
      return txt;
    } else {
      return nullptr;
    }
  }
}

/// The private `(name . owning-module)` a lowercase name resolves to in `privmap`, or nil. An impl helper
/// `__xat_impl_*` is as private as the trait it implements, and a specialization or check copy
/// `<mod>/<fn>__xat_<suffix>` as its template `<mod>/<fn>`, so a macro synthesizing such a name reaches nothing
/// the module keeps private.
[[nodiscard]] AlVal xa_mod_priv_hit(auto low, auto privmap) {
  const auto hit = xa_avl_get(low, privmap);
  if (!al_is_null(hit)) {
    return al_cons(low, al_tail(hit));
  } else {
    const auto tr = xa_tr_helper_trait(low);
    const auto cut = al_if(al_is_null(tr), [&]() { return xa_tr_last_xat(low, int64_t{0}, int64_t{-1}); }, [&]() { return int64_t{-1}; });
    if (!al_is_null(tr)) {
      if (al_string_find(tr, "/", int64_t{0}) < int64_t{0}) {
        return nullptr;
      } else {
        return xa_mod_priv_hit(tr, privmap);
      }
    } else if ((cut > int64_t{0}) && (al_string_find(low, "/", int64_t{0}) >= int64_t{0})) {
      return xa_mod_priv_hit(al_sub(low, int64_t{0}, cut), privmap);
    } else {
      return nullptr;
    }
  }
}

/// Drops the `__xa_trait_meta` / impl records of traits a module keeps private, so a sibling unit never sees (or can
/// name) a trait its owner does not export. A private trait named in a public signature stays visible so that
/// signature keeps typechecking, matched by its full `<module>/<trait>` name: an unrelated public type of the same
/// base name must not republish it.
[[nodiscard]] AlVal xa_xif_pub_trait_metas(auto metas, auto privmap, auto sig_types, auto acc) {
  if (al_is_null(privmap)) {
    return metas;
  } else if (al_is_null(al_is_pair(metas))) {
    return al_reverse(acc);
  } else {
    const auto m = al_head(metas);
    const auto nm = al_if((al_is_pair(m) && al_is_pair(al_tail(m)) && al_is_str(al_nth(int64_t{1}, m))), [&]() { return al_string_downcase(al_nth(int64_t{1}, m)); }, [&]() { return nullptr; });
    const auto keep = (al_is_null(nm) ||
      al_is_null(xa_mod_priv_hit(nm, privmap)) ||
      (!(al_is_null(xa_sb_has_p(nm, sig_types)))));
    return xa_xif_pub_trait_metas(
      al_tail(metas),
      privmap,
      sig_types,
      al_if(al_truthy(keep), [&]() { return al_cons(m, acc); }, [&]() { return acc; })
    );
  }
}

/// Print the canonical macro expansion for tooling, preserving module structure when possible.
// effects: (!try !jit)
[[nodiscard]] AlVal xa_expand_program_source(auto forms0) {
  return xa_expand_program_source_mode(forms0, nullptr);
}

/// Return only the nocache marker when the expansion cannot be safely read back for compilation.
// effects: (!try !jit)
[[nodiscard]] AlVal xa_expand_program_source_cacheable(auto forms0) {
  return xa_expand_program_source_mode(forms0, true);
}

/// Share the source printer, but let tooling request text even when flattening loses privacy or vector identity.
// effects: (!try !jit)
[[nodiscard]] AlVal xa_expand_program_source_mode(auto forms0, auto cacheable) {
  const auto fp = xa_expand_program_pm(forms0, nullptr);
  const auto forms = al_head(fp);
  if (al_is_null(forms)) {
    return "";
  } else if (al_truthy(cacheable) && al_truthy(xa_esq_loop(forms, AlMap{}))) {
    return ";; xa-nocache: shared vector literal\n";
  } else {
    const auto mp = xa_mpp_source(forms0, forms);
    if (al_is_str(mp)) {
      return mp;
    } else {
      const auto loses_p = xa_mod_flat_drops_privacy_p(forms, al_tail(fp));
      if (al_truthy(cacheable) && al_truthy(loses_p)) {
        return ";; xa-nocache: flattened module privacy\n";
      } else {
        return al_cat(al_if(al_truthy(loses_p), [&]() { return xa_mod_nocache_marker(); }, [&]() { return ""; }), xa_fmt_src_prog_loop(forms, nullptr, xa_std_lparen(), xa_std_rparen()));
      }
    }
  }
}

/// Whether flattening `forms` loses privacy the expansion knew: a definition keeps it as `defun-local`, but a
/// `struct`, `data`, `trait` or `impl` declaration of a module with private names expands into helpers only the
/// privacy map can mark, so text carrying one is not reusable.
[[nodiscard]] AlVal xa_mod_flat_drops_privacy_p(auto forms, auto privmap) {
  if (al_is_null(privmap)) {
    return nullptr;
  } else {
    return xa_mod_flat_decl_p(
      forms,
      xa_mod_priv_owners(xa_avl_keys_stk(al_list(privmap), nullptr), privmap, nullptr)
    );
  }
}

/// The set of modules that own a private name.
[[nodiscard]] AlVal xa_mod_priv_owners(auto ks, auto privmap, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_mod_priv_owners(
      al_tail(ks),
      privmap,
      xa_avl_put(al_tail(xa_avl_get(al_head(ks), privmap)), true, acc)
    );
  }
}

/// Whether any flattened declaration belongs to a module of `owners`.
[[nodiscard]] AlVal xa_mod_flat_decl_p(auto forms, auto owners) {
  if (al_is_null(al_is_pair(forms))) {
    return nullptr;
  } else if (al_truthy(xa_mod_decl_owner_p(al_head(forms), owners))) {
    return true;
  } else {
    return xa_mod_flat_decl_p(al_tail(forms), owners);
  }
}

/// Whether one form declares a `struct`, `data`, `trait` or `impl` owned by a module of `owners`.
[[nodiscard]] AlVal xa_mod_decl_owner_p(auto f, auto owners) {
  const auto hn = xa_mpm_head(f);
  const auto hdr = al_if(al_truthy(xa_str_in(hn, "struct", "defstruct", "data", "trait", "impl")), [&]() { return xa_list_nth_safe(f, int64_t{1}); }, [&]() { return nullptr; });
  const auto nm0 = al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; });
  const auto nm = al_if((al_is_sym(nm0) && (!al_is_null(nm0))), [&]() { return al_string_downcase(al_str(nm0)); }, [&]() { return nullptr; });
  const auto sl = al_if(al_is_null(nm), [&]() { return int64_t{-1}; }, [&]() { return xa_mod_last_slash(nm, int64_t{0}, int64_t{-1}); });
  return ((sl > int64_t{0}) && (!(al_is_null(xa_sb_has_p(al_sub(nm, int64_t{0}, sl), owners)))));
}

/// Leading comment line marking printed source whose module privacy the flattening dropped: the CLI never caches it.
[[nodiscard]] AlVal xa_mod_nocache_marker() {
  return ";; xa-mod-flat: module privacy is not preserved in this flattened expansion; not cacheable\n";
}

/// Checks a symbol against `privmap` (through `xa-mod-priv-hit`) and raises a privacy error if referenced from
/// outside its owning module.
[[nodiscard]] AlVal xa_mod_priv_fail(auto low, auto privmap, auto ownmod) {
  const auto hit = xa_mod_priv_hit(low, privmap);
  if (al_is_null(hit) || ((!al_is_null(ownmod)) && al_equal(al_tail(hit), ownmod))) {
    return true;
  } else {
    const auto nm = al_head(hit);
    const auto sl = xa_mod_last_slash(nm, int64_t{0}, int64_t{-1});
    const auto mem = al_if((sl < int64_t{0}), [&]() { return nm; }, [&]() { return al_sub(nm, (sl + int64_t{1}), al_len(nm)); });
    throw std::runtime_error(al_str(al_cat("Module error: symbol ", al_cat(mem, al_cat(" is not exported by module ", al_tail(hit))))));
  }
}

/// Program frontend expansion returning `(forms . privmap)`: the privacy map of this unit's `(module ...)` forms, or
/// the one a cached or cross-unit expansion carried in its `(__xa_mod_priv_meta ...)` record, so the caller can
/// localize the struct, data and trait helpers that `xa-prep-forms-opts` generates after this point.
// effects: !jit
[[nodiscard]] AlVal xa_expand_program_pm(auto forms0, auto ifm) {
  if (al_truthy(xa_umac_has_defmacro_p(forms0))) {
    return xa_expand_user_macros_pm(forms0, nullptr, ifm);
  } else {
    const auto forms = xa_norm_vec_lits(forms0);
    const auto spm = nullptr;
    [[maybe_unused]] const auto _chk = xa_check_no_internal_ops(forms);
    [[maybe_unused]] const auto _chkx = xa_umac_chk_no_xam_defs(forms);
    [[maybe_unused]] const auto _nchk = xa_mod_chk_nested_modimp(forms);
    const auto hasm = xa_mod_has_forms_p(forms);
    if (al_is_null(hasm)) {
      return al_cons(xa_nt_desugar_forms(forms), spm);
    } else {
      const auto ex = xa_expand_modules_if(xa_nt_desugar_forms(forms), ifm);
      const auto pm = al_nth(int64_t{1}, xa_mod_find_privmeta(ex, nullptr, nullptr, nullptr, nullptr));
      return al_cons(xa_mod_enforce_privs(ex), al_if(al_is_null(pm), [&]() { return spm; }, [&]() { return pm; }));
    }
  }
}

/// Shares the frontend with standalone builds while keeping XIF type names visible during module flattening.
// effects: !jit
[[nodiscard]] AlVal xa_expand_program_if(auto forms0, auto ifm) {
  return al_head(xa_expand_program_pm(forms0, ifm));
}

/// Rejects a top-level `(trait (Name ...) ...)` that a macro wave produced (or a module macro left in a `__xa_mod_top`
/// wrapper) whose name an unqualified top-level import binds, exactly as module flattening rejects a written one.
[[nodiscard]] AlVal xa_umac_chk_trait_names(auto forms, auto unqual) {
  if (al_is_null(unqual) || al_is_null(al_is_pair(forms))) {
    return true;
  } else {
    const auto f0 = al_head(forms);
    const auto f = [&]() -> AlVal {
      if (al_equal(xa_mpm_head(f0), "__xa_mod_top") &&
        al_is_pair(al_tail(f0)) &&
        al_is_pair(al_tail(al_tail(f0)))) {
        return al_nth(int64_t{2}, f0);
      } else {
        return f0;
      }
    }();
    const auto hdr = al_if((al_equal(xa_mpm_head(f), "trait") && al_is_pair(al_tail(f))), [&]() { return al_nth(int64_t{1}, f); }, [&]() { return nullptr; });
    const auto tn = al_if((al_is_pair(hdr) && al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))), [&]() { return al_string_downcase(al_str(al_head(hdr))); }, [&]() { return nullptr; });
    const auto hit = al_if(al_is_null(tn), [&]() { return nullptr; }, [&]() { return xa_avl_get(tn, unqual); });
    if (al_is_null(hit)) {
      return xa_umac_chk_trait_names(al_tail(forms), unqual);
    } else {
      throw std::runtime_error(al_str(al_cat("Module error: top-level definition of ", al_cat(tn, al_cat(" conflicts with imported ", al_tail(al_tail(hit)))))));
    }
  }
}

/// The `.xme` variant `alien-link` calls for a unit it compiles from the authenticated macro-expansion cache: only
/// here is a `(__xa_mod_priv_meta ...)` record read, carrying the privacy of the modules that expansion flattened.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_xao_a64_xme(auto forms, auto objid, auto extforms) {
  const auto u = xa_xao_unpack_extforms(extforms);
  return xa_compile_xao_a64_core_fmt(
    forms,
    objid,
    al_head(u),
    nullptr,
    al_tail(u),
    nullptr,
    true
  );
}

/// `XAO7` sibling of `xa-compile-xao-a64-xme`.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_xao7_a64_xme(auto forms, auto objid, auto extforms) {
  const auto u = xa_xao_unpack_extforms(extforms);
  return xa_compile_xao_a64_core_fmt(forms, objid, al_head(u), nullptr, al_tail(u), true, true);
}

/// The `.xme` variant `alien-link` calls for a unit it compiles from the authenticated macro-expansion cache: only
/// here is a `(__xa_mod_priv_meta ...)` record read, carrying the privacy of the modules that expansion flattened.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_xao_air_x64_xme(auto forms, auto objid, auto extforms) {
  const auto u = xa_xao_unpack_extforms(extforms);
  return xa_compile_xao_air_x64_core_fmt(
    forms,
    objid,
    al_head(u),
    nullptr,
    al_tail(u),
    nullptr,
    true
  );
}

/// `XAO7` sibling of `xa-compile-xao-air-x64-xme`.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_xao7_air_x64_xme(auto forms, auto objid, auto extforms) {
  const auto u = xa_xao_unpack_extforms(extforms);
  return xa_compile_xao_air_x64_core_fmt(
    forms,
    objid,
    al_head(u),
    nullptr,
    al_tail(u),
    true,
    true
  );
}

/// The `.xme` variant of `xa-xao-iface-with`: reads the privacy record of an authenticated macro expansion.
// effects: (!jit !try)
[[nodiscard]] AlVal xa_xao_iface_with_xme(auto forms0, auto extforms) {
  [[maybe_unused]] const auto _shape = [&]() -> AlVal {
    if (al_is_null(extforms) || (al_is_pair(extforms) && al_is_null(al_tail(extforms)))) {
      return true;
    } else {
      throw std::runtime_error(al_str("Malformed XAO extforms"));
    }
  }();
  const auto items0 = al_if(al_is_pair(extforms), [&]() { return al_head(extforms); }, [&]() { return nullptr; });
  [[maybe_unused]] const auto _ok = xa_xao_chk_ifitems(items0);
  const auto items = xa_nte_items(items0);
  [[maybe_unused]] const auto _t18 = xa_tref_chk_items_t18(items, nullptr, nullptr);
  const auto ifm = xa_xif_pick_item_metas(items, nullptr);
  return xa_xao_iface_core(
    forms0,
    ifm,
    xa_xif_pick_dbase_pins(items, nullptr),
    al_is_null(ifm),
    true
  );
}

/// The `.xme` variant of `xa-xao-iface`: reads the privacy record of an authenticated macro expansion.
// effects: (!jit !try)
[[nodiscard]] AlVal xa_xao_iface_xme(auto forms0) {
  return xa_xao_iface_core(forms0, nullptr, nullptr, true, true);
}

/// Expanded source contains every vector in print order, plus a sparse list of `(use prior)` aliases for source
/// objects seen twice. Do not intern equal contents: they only select a bounded identity-lookup bucket.
[[nodiscard]] AlVal xa_xme_vec_aliases(auto forms) {
  return xa_xme_alias_scan(al_list(forms), AlMap{}, int64_t{0}, nullptr);
}

/// Match the source printer's raw and normalized vector forms, including quoted and nested data.
[[nodiscard]] AlVal xa_xme_vec_p(auto x) {
  return al_or(al_is_vec(x), [&]() -> AlVal { return xa_fmt_src_is_veclit_p(x); });
}

/// Return the vector's elements in source order regardless of its representation.
[[nodiscard]] AlVal xa_xme_vec_elems(auto x) {
  if (al_is_vec(x)) {
    return xa_xme_raw_elems(x, al_fx_sub(al_len(x), int64_t{1}), nullptr);
  } else {
    return al_tail(x);
  }
}

/// Build the sequence of children without recursion on vector depth.
[[nodiscard]] AlVal xa_xme_raw_elems(auto x, auto i, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xa_xme_raw_elems(x, al_fx_sub(i, int64_t{1}), al_cons(al_vec_ref(x, i), acc));
  }
}

/// Search only as far as AIR's identity bucket window, keeping the cost bounded even for identical contents.
[[nodiscard]] AlVal xa_xme_alias_find(auto entries, auto x, auto fuel) {
  if (al_is_null(entries) || (fuel == int64_t{0})) {
    return nullptr;
  } else if (al_eq(al_head(al_head(entries)), x)) {
    return al_tail(al_head(entries));
  } else {
    return xa_xme_alias_find(al_tail(entries), x, al_fx_sub(fuel, int64_t{1}));
  }
}

/// Walk the syntax in the same preorder as the source printer: vector before its children, then left to right.
[[nodiscard]] AlVal xa_xme_alias_scan(auto stk, auto seen, auto i, auto aliases) {
  if (al_is_null(stk)) {
    return al_reverse(aliases);
  } else {
    const auto x = al_head(stk);
    const auto rest = al_tail(stk);
    if (al_truthy(xa_xme_vec_p(x))) {
      const auto key = xa_esq_key(x);
      const auto ents = al_get(seen, key);
      const auto hit = xa_xme_alias_find(ents, x, int64_t{256});
      const auto kids = xa_append_fast(xa_xme_vec_elems(x), rest);
      if (al_is_null(hit)) {
        return xa_xme_alias_scan(
          kids,
          al_put(seen, key, al_cons(al_cons(x, i), ents)),
          al_fx_add(i, int64_t{1}),
          aliases
        );
      } else {
        return xa_xme_alias_scan(
          kids,
          seen,
          al_fx_add(i, int64_t{1}),
          al_cons(al_list(i, hit), aliases)
        );
      }
    } else if (al_is_pair(x)) {
      return xa_xme_alias_scan(al_cons(al_head(x), al_cons(al_tail(x), rest)), seen, i, aliases);
    } else {
      return xa_xme_alias_scan(rest, seen, i, aliases);
    }
  }
}

/// Index the sparse alias records and mark their referenced ordinals as canonical values to retain during re-read.
[[nodiscard]] AlVal xa_xme_alias_index(auto aliases, auto idx, auto prev) {
  if (al_is_null(aliases)) {
    return idx;
  } else {
    const auto a = al_if(al_is_pair(aliases), [&]() { return al_head(aliases); }, [&]() { return nullptr; });
    if (al_is_pair(a) &&
      al_is_pair(al_tail(a)) &&
      al_is_null(al_tail(al_tail(a))) &&
      al_is_int(al_head(a)) &&
      (!al_is_f64(al_head(a))) &&
      al_is_int(al_nth(int64_t{1}, a)) &&
      (!(al_is_f64(al_nth(int64_t{1}, a)))) &&
      (al_head(a) > prev) &&
      (al_nth(int64_t{1}, a) >= int64_t{0}) &&
      (al_nth(int64_t{1}, a) < al_head(a))) {
      const auto prior = al_nth(int64_t{1}, a);
      return xa_xme_alias_index(
        al_tail(aliases),
        al_put(al_put(idx, prior, prior), al_head(a), prior),
        al_head(a)
      );
    } else {
      throw std::runtime_error(al_str("Malformed XME vector identity metadata"));
    }
  }
}

/// Normalize first: normalizing two shared raw vectors separately would rebuild two distinct literal forms again.
[[nodiscard]] AlVal xa_xme_restore_aliases(auto forms, auto aliases) {
  if (al_is_null(aliases)) {
    return forms;
  } else {
    return xa_xme_restore_loop(
      al_list(al_cons(int64_t{0}, xa_norm_vec_lits(forms))),
      nullptr,
      int64_t{0},
      xa_xme_alias_index(aliases, AlMap{}, int64_t{-1}),
      AlMap{}
    );
  }
}

/// Schedule vector children from right to left so the explicit worklist visits them in source order.
[[nodiscard]] AlVal xa_xme_restore_kids(auto rev, auto stk) {
  if (al_is_null(rev)) {
    return stk;
  } else {
    return xa_xme_restore_kids(al_tail(rev), al_cons(al_cons(int64_t{0}, al_head(rev)), stk));
  }
}

/// Rebuild just the paths to aliases, retaining the first vector object for each referenced ordinal.
[[nodiscard]] AlVal xa_xme_restore_loop(auto stk, auto vals, auto i, auto pending, auto saved) {
  if (al_is_null(stk)) {
    if (al_len(pending) == int64_t{0}) {
      return al_head(vals);
    } else {
      throw std::runtime_error(al_str("Unresolved XME vector identity metadata"));
    }
  } else {
    const auto fr = al_head(stk);
    const auto kind = al_head(fr);
    const auto x = al_tail(fr);
    const auto rest = al_tail(stk);
    if (al_eq(kind, int64_t{1})) {
      const auto a = al_nth(int64_t{1}, vals);
      const auto d = al_head(vals);
      return xa_xme_restore_loop(
        rest,
        al_cons(al_if((al_eq(a, al_head(x)) && al_eq(d, al_tail(x))), [&]() { return x; }, [&]() { return al_cons(a, d); }), al_tail(al_tail(vals))),
        i,
        pending,
        saved
      );
    } else if (al_eq(kind, int64_t{2})) {
      const auto ord = al_nth(int64_t{0}, x);
      const auto orig = al_nth(int64_t{1}, x);
      const auto kids = al_nth(int64_t{2}, x);
      const auto p = xa_nvl_pop_n(xa_list_len(kids), vals, nullptr);
      const auto elems = al_head(p);
      const auto prior = al_get(pending, ord);
      if ((!al_is_null(prior)) && (!(al_eq(ord, prior)))) {
        const auto v = al_get(saved, prior);
        if (al_is_null(v)) {
          throw std::runtime_error(al_str("Missing XME vector identity target"));
        } else {
          return xa_xme_restore_loop(rest, al_cons(v, al_tail(p)), i, al_del(pending, ord), saved);
        }
      } else {
        const auto v = [&]() -> AlVal {
          if (al_truthy(xa_nvl_same_p(elems, kids))) {
            return orig;
          } else if (al_is_vec(orig)) {
            return al_vec_from_list(elems);
          } else {
            return al_cons(al_sym("__xa_vec_lit"), elems);
          }
        }();
        if (al_is_null(prior)) {
          return xa_xme_restore_loop(rest, al_cons(v, al_tail(p)), i, pending, saved);
        } else {
          return xa_xme_restore_loop(
            rest,
            al_cons(v, al_tail(p)),
            i,
            al_del(pending, ord),
            al_put(saved, ord, v)
          );
        }
      }
    } else if (al_truthy(xa_xme_vec_p(x))) {
      const auto kids = xa_xme_vec_elems(x);
      const auto resume = al_cons(al_cons(int64_t{2}, al_list(i, x, kids)), rest);
      return xa_xme_restore_loop(
        xa_xme_restore_kids(al_reverse(kids), resume),
        vals,
        al_fx_add(i, int64_t{1}),
        pending,
        saved
      );
    } else if (al_is_pair(x)) {
      return xa_xme_restore_loop(
        al_cons(al_cons(int64_t{0}, al_head(x)), al_cons(al_cons(int64_t{0}, al_tail(x)), al_cons(al_cons(int64_t{1}, x), rest))),
        vals,
        i,
        pending,
        saved
      );
    } else {
      return xa_xme_restore_loop(rest, al_cons(x, vals), i, pending, saved);
    }
  }
}

/// Expand one XAO unit. Attach literal aliases alongside privacy metadata, leaving its source readable by the linker.
// effects: !jit
[[nodiscard]] AlVal xa_xao_expand_unit_xme(auto unit_forms, auto prelude_items, auto unit_idx_str) {
  const auto res = xa_xao_expand_unit_core(unit_forms, prelude_items, unit_idx_str);
  const auto forms = xa_norm_vec_lits(al_nth(int64_t{0}, res));
  const auto hdr = al_cat(";; xao-xme-meta: ", al_cat(xa_std_format_sexp(al_list(al_nth(int64_t{1}, res), al_nth(int64_t{2}, res))), "\n"));
  const auto meta = xa_mod_privmeta_src_ex(
    al_nth(int64_t{3}, res),
    xa_xme_vec_aliases(forms),
    al_nth(int64_t{4}, res)
  );
  const auto out = al_if(al_is_null(meta), [&]() { return forms; }, [&]() { return xa_append_fast(forms, al_list(meta)); });
  const auto body = al_if(al_is_null(out), [&]() { return ""; }, [&]() { return xa_fmt_src_prog_loop(out, nullptr, xa_std_lparen(), xa_std_rparen()); });
  return al_cat(hdr, body);
}

/// Find identical vector datum `d` in bucket `ents`, returning `'hit`, `'miss`, or `'full` after `lim` entries.
[[nodiscard]] AlVal xa_esq_find(auto ents, auto d, auto lim) {
  if (al_is_null(ents)) {
    return al_sym("miss");
  } else if (lim <= int64_t{0}) {
    return al_sym("full");
  } else if (al_eq(al_head(ents), d)) {
    return al_sym("hit");
  } else {
    return xa_esq_find(al_tail(ents), d, al_fx_sub(lim, int64_t{1}));
  }
}

/// Count the pairs on `x`'s spine (improper tails allowed) for large-vector bucket keys.
[[nodiscard]] AlVal xa_esq_plen(auto x, auto n) {
  if (al_is_pair(x)) {
    return xa_esq_plen(al_tail(x), al_fx_add(n, int64_t{1}));
  } else {
    return n;
  }
}

/// Bucket key for a vector datum: compact printed text when <=128 nodes, else element count or spine length.
[[nodiscard]] AlVal xa_esq_key(auto d) {
  if (al_truthy(xa_air_l_small_sexp_p(d, nullptr, int64_t{128}))) {
    return al_cat("C:", xa_std_format_sexp(d));
  } else if (al_is_vec(d)) {
    return al_cat("V:", al_str(al_len(d)));
  } else {
    return al_cat("L:", al_str(xa_esq_plen(d, int64_t{0})));
  }
}

/// Check whether `d` is a vector datum (raw vector or `(__xa_vec_lit ...)` form).
[[nodiscard]] AlVal xa_esq_vec_p(auto d) {
  return (al_is_vec(d) ||
    (al_is_pair(d) && al_is_sym(al_head(d)) && al_equal(al_str(al_head(d)), "__xa_vec_lit")));
}

/// Record vector datum `d` in `seen`, failing closed (nil) on a duplicate object or a >256-entry equal-content bucket.
[[nodiscard]] AlVal xa_esq_note(auto d, auto seen) {
  const auto k = xa_esq_key(d);
  const auto ents = al_get(seen, k);
  if (al_eq(xa_esq_find(ents, d, int64_t{256}), al_sym("miss"))) {
    return al_put(seen, k, al_cons(d, ents));
  } else {
    return nullptr;
  }
}

/// Walk worklist `stk`; t when one quoted or code-position vector datum object is reached from two sites (or hits cap).
[[nodiscard]] AlVal xa_esq_loop(auto stk, auto seen) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rest = al_tail(stk);
    if (al_is_vec(x)) {
      const auto s1 = xa_esq_note(x, seen);
      if (al_is_null(s1)) {
        return true;
      } else {
        return xa_esq_loop(rest, s1);
      }
    } else if (!al_is_pair(x)) {
      return xa_esq_loop(rest, seen);
    } else if (al_is_sym(al_head(x)) && al_equal(al_str(al_head(x)), "quote") && al_is_pair(al_tail(x))) {
      const auto d = al_head(al_tail(x));
      if (al_truthy(xa_esq_vec_p(d))) {
        const auto s1 = xa_esq_note(d, seen);
        if (al_is_null(s1)) {
          return true;
        } else {
          return xa_esq_loop(rest, s1);
        }
      } else {
        return xa_esq_loop(rest, seen);
      }
    } else if (al_truthy(xa_esq_vec_p(x))) {
      const auto s1 = xa_esq_note(x, seen);
      if (al_is_null(s1)) {
        return true;
      } else {
        return xa_esq_loop(rest, s1);
      }
    } else {
      return xa_esq_loop(al_cons(al_head(x), al_cons(al_tail(x), rest)), seen);
    }
  }
}

/// Enforces module privacy on `(__xa_uniq kind expr (quote T))`, checking the type quote only when `chk-types-p` is set.
[[nodiscard]] AlVal xa_mod_chk_priv_uniq(auto args, auto rem, auto privmap, auto ownmod, auto chk_types_p) {
  [[maybe_unused]] const auto _tok = [&]() -> AlVal {
    if (al_truthy(chk_types_p) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_pair(al_tail(al_tail(args)))) {
      return xa_mod_chk_priv_quote(al_list(al_nth(int64_t{2}, args)), privmap, ownmod);
    } else {
      return true;
    }
  }();
  const auto next = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_cons(al_nth(int64_t{1}, args), rem); }, [&]() { return rem; });
  return xa_mod_chk_priv_loop_ex(next, privmap, ownmod, chk_types_p);
}

/// True when `insts[i..n-1]` contains only `h.const` instructions.
// local
[[nodiscard]] AlVal xa_obj_fs_only_const_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_equal(al_str(xa_air_inst_op(al_vec_ref(insts, i))), "h.const")) {
    return xa_obj_fs_only_const_p(insts, al_fx_add(i, int64_t{1}), n);
  } else {
    return nullptr;
  }
}

/// True when `fn` (optional module init top-fn) is trivial: 1 block with only `h.const` and `ret`.
// local
[[nodiscard]] AlVal xa_obj_fs_fn_trivial_p(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  if (!(al_len(blks) == int64_t{1})) {
    return nullptr;
  } else {
    const auto b0 = al_at_c<0>(blks);
    const auto tm = xa_air_blk_term(b0);
    const auto insts = xa_air_blk_insts(b0);
    return al_and(
      (!al_is_null(tm)),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_str(xa_air_term_op(tm)), "ret"),
          [&]() -> AlVal {
            return xa_obj_fs_only_const_p(insts, int64_t{0}, al_len(insts));
          }
        );
      }
    );
  }
}

/// Find AIR-L function by name in `fns`, or nil.
// local
[[nodiscard]] AlVal xa_obj_fs_find_fn(auto fns, auto nm) {
  if (al_is_null(fns)) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_fn_name(al_head(fns))), nm)) {
    return al_head(fns);
  } else {
    return xa_obj_fs_find_fn(al_tail(fns), nm);
  }
}

/// Fail-closed pre-check for `--freestanding` native `--lib --out-obj`.
// local
[[nodiscard]] AlVal xa_obj_fs_validate(auto lmod, auto cmod0, auto top_fn, auto exps, auto exts, auto cbs) {
  const auto tf = al_if(al_is_str(top_fn), [&]() { return xa_obj_fs_find_fn(xa_air_mod_funcs(lmod), top_fn); }, [&]() { return nullptr; });
  if (al_is_null(exps)) {
    throw std::runtime_error(al_str("--freestanding requires at least one export-c declaration"));
  } else if (al_is_pair(exts)) {
    throw std::runtime_error(al_str("--freestanding forbids extern-c host imports"));
  } else if (al_is_pair(cbs)) {
    throw std::runtime_error(al_str("--freestanding forbids callback trampolines"));
  } else if (al_is_pair(xa_cmod_xcmglobord(cmod0))) {
    throw std::runtime_error(al_str("--freestanding forbids mutable/global runtime state"));
  } else if ((!al_is_null(tf)) && (!al_truthy(xa_obj_fs_fn_trivial_p(tf)))) {
    throw std::runtime_error(al_str("--freestanding forbids non-trivial top-level module initialization"));
  } else {
    return true;
  }
}

/// Shared static data IR (`8 B` single atomic guard word + `rt_val_t` + 3 NUL-terminated error strings).
// local
[[nodiscard]] AlVal xa_obj_fs_data_x64() {
  return al_list(
    al_list(int64_t{50}),
    al_list(int64_t{0}, "rt_lib_fs_guard"),
    al_list(int64_t{46}, int64_t{1}),
    al_list(int64_t{0}, "rt_val_t"),
    al_list(int64_t{46}, int64_t{11}),
    al_list(int64_t{0}, "rt_fs_msg_uninit"),
    al_list(int64_t{48}, "alien: library not initialized"),
    al_list(int64_t{49}, int64_t{1}),
    al_list(int64_t{50}),
    al_list(int64_t{0}, "rt_fs_msg_ovf"),
    al_list(int64_t{48}, "alien: integer argument out of fixnum range"),
    al_list(int64_t{49}, int64_t{1}),
    al_list(int64_t{50}),
    al_list(int64_t{0}, "rt_fs_msg_shut"),
    al_list(int64_t{48}, "alien: library already shut down"),
    al_list(int64_t{49}, int64_t{1}),
    al_list(int64_t{50})
  );
}

/// Emit x86-64 freestanding error return sequence for return type `ret-ty` and sentinel `on-err`.
// local
[[nodiscard]] AlVal xa_obj_fs_x64_ret_err(auto ret_ty, auto on_err, auto acc) {
  const auto v = al_if(al_is_int(on_err), [&]() { return on_err; }, [&]() { return int64_t{0}; });
  if (al_equal(ret_ty, "void")) {
    return al_cons(al_list(int64_t{21}), acc);
  } else if (al_equal(ret_ty, "f64") || al_equal(ret_ty, "f32")) {
    return al_cons(al_list(int64_t{21}), al_cons(al_list(int64_t{168}, int64_t{0}, int64_t{0}), acc));
  } else if (v == int64_t{0}) {
    return al_cons(al_list(int64_t{21}), al_cons(al_list(int64_t{27}, int64_t{0}, int64_t{0}), acc));
  } else {
    return al_cons(al_list(int64_t{21}), al_cons(al_list(int64_t{4}, int64_t{0}, v), acc));
  }
}

/// Emit the 5 x86-64 freestanding lifecycle exports using one linearizable 7-state atomic word (`rt_lib_fs_guard`).
// local
[[nodiscard]] AlVal xa_obj_fs_x64_lifecycle(auto lib_pfx) {
  const auto pfx = al_if(al_is_str(lib_pfx), [&]() { return lib_pfx; }, [&]() { return ""; });
  return al_list(
    al_list(int64_t{0}, al_cat(pfx, "alien_abi_version")),
    al_list(int64_t{4}, int64_t{0}, int64_t{1}),
    al_list(int64_t{21}),
    al_list(int64_t{0}, al_cat(pfx, "alien_lib_thread_detach")),
    al_list(int64_t{27}, int64_t{0}, int64_t{0}),
    al_list(int64_t{21}),
    al_list(int64_t{0}, al_cat(pfx, "alien_last_error")),
    al_list(int64_t{16}, int64_t{11}, "rt_lib_fs_guard"),
    al_list(int64_t{10}, int64_t{11}, int64_t{2}),
    al_list(int64_t{5}, "e", ".Lfs_le_ovf"),
    al_list(int64_t{10}, int64_t{11}, int64_t{5}),
    al_list(int64_t{5}, "e", ".Lfs_le_shut"),
    al_list(int64_t{10}, int64_t{11}, int64_t{4}),
    al_list(int64_t{5}, "e", ".Lfs_le_un"),
    al_list(int64_t{10}, int64_t{11}, int64_t{6}),
    al_list(int64_t{5}, "e", ".Lfs_le_un"),
    al_list(int64_t{27}, int64_t{0}, int64_t{0}),
    al_list(int64_t{21}),
    al_list(int64_t{0}, ".Lfs_le_ovf"),
    al_list(int64_t{15}, int64_t{0}, "rt_fs_msg_ovf"),
    al_list(int64_t{21}),
    al_list(int64_t{0}, ".Lfs_le_shut"),
    al_list(int64_t{15}, int64_t{0}, "rt_fs_msg_shut"),
    al_list(int64_t{21}),
    al_list(int64_t{0}, ".Lfs_le_un"),
    al_list(int64_t{15}, int64_t{0}, "rt_fs_msg_uninit"),
    al_list(int64_t{21}),
    al_list(int64_t{0}, al_cat(pfx, "alien_lib_shutdown")),
    al_list(int64_t{15}, int64_t{10}, "rt_lib_fs_guard"),
    al_list(int64_t{4}, int64_t{11}, int64_t{3}),
    al_list(int64_t{73}, int64_t{10}, int64_t{0}, int64_t{11}),
    al_list(int64_t{27}, int64_t{0}, int64_t{0}),
    al_list(int64_t{21}),
    al_list(int64_t{0}, al_cat(pfx, "alien_lib_init")),
    al_list(int64_t{15}, int64_t{10}, "rt_lib_fs_guard"),
    al_list(int64_t{0}, ".Lfs_init_lp"),
    al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{0}),
    al_list(int64_t{10}, int64_t{0}, int64_t{1}),
    al_list(int64_t{5}, "e", ".Lfs_init_go"),
    al_list(int64_t{10}, int64_t{0}, int64_t{4}),
    al_list(int64_t{5}, "e", ".Lfs_init_go"),
    al_list(int64_t{10}, int64_t{0}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lfs_init_ok"),
    al_list(int64_t{10}, int64_t{0}, int64_t{2}),
    al_list(int64_t{5}, "e", ".Lfs_init_ok"),
    al_list(int64_t{4}, int64_t{11}, int64_t{5}),
    al_list(int64_t{74}, int64_t{10}, int64_t{0}, int64_t{11}),
    al_list(int64_t{5}, "ne", ".Lfs_init_lp"),
    al_list(int64_t{4}, int64_t{0}, int64_t{-1}),
    al_list(int64_t{21}),
    al_list(int64_t{0}, ".Lfs_init_go"),
    al_list(int64_t{27}, int64_t{11}, int64_t{11}),
    al_list(int64_t{74}, int64_t{10}, int64_t{0}, int64_t{11}),
    al_list(int64_t{5}, "ne", ".Lfs_init_lp"),
    al_list(int64_t{0}, ".Lfs_init_ok"),
    al_list(int64_t{27}, int64_t{0}, int64_t{0}),
    al_list(int64_t{21})
  );
}

/// True when export param list `ps` has at least one 64-bit integer param whose range check sets ZF on `%r11`.
// local
[[nodiscard]] AlVal xa_obj_fs_x64_has_chk64_p(auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto fty = xa_be_x64_param_fty(al_head(ps));
    return (al_equal(fty, "i64") ||
      al_equal(fty, "int") ||
      al_equal(fty, "u64") ||
      al_equal(fty, "c-ptr"));
  }())) {
    return true;
  } else {
    return xa_obj_fs_x64_has_chk64_p(al_tail(ps));
  }
}

/// Scan AIR-L instructions `i..n-1` of a freestanding pure-scalar helper; returns `(cons ok callees)`.
// local
[[nodiscard]] AlVal xa_obj_fs_air_insts_callees(auto insts, auto i, auto n, auto fn_lbl_map, auto acc) {
  if (i >= n) {
    return al_cons(true, acc);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto args = xa_air_inst_args(ins);
    if (al_equal(op, "call") || al_equal(op, "call.u")) {
      const auto cnm = xa_air_v_callee_name(args);
      const auto clbl = al_if(al_is_str(cnm), [&]() { return xa_obj_resolve_fn_lbl(cnm, fn_lbl_map); }, [&]() { return nullptr; });
      if (al_is_str(clbl)) {
        return xa_obj_fs_air_insts_callees(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          fn_lbl_map,
          al_cons(al_cons(clbl, nullptr), acc)
        );
      } else {
        return al_cons(nullptr, nullptr);
      }
    } else if (!al_truthy(xa_be_x64_leaf_air_op_ok_p(op))) {
      return al_cons(nullptr, nullptr);
    } else if (al_equal(op, "h.const") &&
      al_truthy([&]() -> AlVal {
        const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
        return (!(al_is_pair(a0) &&
          (al_eq(al_head(a0), al_sym("imm-i")) ||
            al_eq(al_head(a0), al_sym("imm-nil")) ||
            al_eq(al_head(a0), al_sym("imm-t")))));
      }())) {
      return al_cons(nullptr, nullptr);
    } else {
      return xa_obj_fs_air_insts_callees(insts, al_fx_add(i, int64_t{1}), n, fn_lbl_map, acc);
    }
  }
}

/// Scan AIR-L blocks `b..nb-1` of a freestanding pure-scalar helper; propagates `req-fix` along tailcall edges.
// local
[[nodiscard]] AlVal xa_obj_fs_air_blks_callees(auto blks, auto b, auto nb, auto fn_lbl_map, auto vt, auto req_fix, auto acc) {
  if (b >= nb) {
    return al_cons(true, acc);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ir = xa_obj_fs_air_insts_callees(insts, int64_t{0}, al_len(insts), fn_lbl_map, acc);
    const auto tm = xa_air_blk_term(blk);
    const auto top0 = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return xa_air_term_op(tm); });
    const auto top = al_if(al_is_str(top0), [&]() { return top0; }, [&]() { return al_str(top0); });
    const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    if (al_is_null(al_head(ir))) {
      return al_cons(nullptr, nullptr);
    } else if (al_equal(top, "ret") && al_is_pair(targs) && al_is_null(al_tail(targs))) {
      const auto rv = al_head(targs);
      const auto rv_ok = al_or(
        al_is_null(req_fix),
        [&]() -> AlVal {
          return al_or(
            al_and(
              al_eq(xa_air_v_op_tag(rv), al_sym("imm-i")),
              [&]() -> AlVal {
                return xa_air_l_fixnum_fits(xa_air_v_op_arg1(rv));
              }
            ),
            [&]() -> AlVal {
              return al_and(
                al_eq(xa_air_v_op_tag(rv), al_sym("var")),
                [&]() -> AlVal {
                  return xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(rv), vt), "fix");
                }
              );
            }
          );
        }
      );
      if (al_truthy(rv_ok)) {
        return xa_obj_fs_air_blks_callees(
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          fn_lbl_map,
          vt,
          req_fix,
          al_tail(ir)
        );
      } else {
        return al_cons(nullptr, nullptr);
      }
    } else if (al_equal(top, "jump") || al_equal(top, "br")) {
      return xa_obj_fs_air_blks_callees(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        fn_lbl_map,
        vt,
        req_fix,
        al_tail(ir)
      );
    } else if (al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) {
      const auto cnm = xa_air_v_callee_name(targs);
      const auto clbl = al_if(al_is_str(cnm), [&]() { return xa_obj_resolve_fn_lbl(cnm, fn_lbl_map); }, [&]() { return nullptr; });
      if (al_is_str(clbl)) {
        return xa_obj_fs_air_blks_callees(
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          fn_lbl_map,
          vt,
          req_fix,
          al_cons(al_cons(clbl, req_fix), al_tail(ir))
        );
      } else {
        return al_cons(nullptr, nullptr);
      }
    } else {
      return al_cons(nullptr, nullptr);
    }
  }
}

/// Per-export transitive closure of zero-GC pure-scalar helpers; `todo` holds `(lbl . req-fix)` pairs.
// local
[[nodiscard]] AlVal xa_obj_fs_air_closure(auto todo, auto idx, auto fn_lbl_map, auto vis) {
  if (al_is_null(todo)) {
    return vis;
  } else {
    const auto item = al_head(todo);
    const auto lbl = al_head(item);
    const auto rfx = al_tail(item);
    const auto prev = al_get(vis, lbl);
    if (al_eq(prev, al_sym("fix")) || ((!al_is_null(prev)) && al_is_null(rfx))) {
      return xa_obj_fs_air_closure(al_tail(todo), idx, fn_lbl_map, vis);
    } else {
      const auto hit = al_get(idx, lbl);
      if (al_is_null(hit) || (!(xa_list_len(xa_air_fn_rets(al_head(hit))) == int64_t{1}))) {
        return nullptr;
      } else {
        const auto fn = al_head(hit);
        const auto blks = xa_air_fn_blocks(fn);
        const auto r = xa_obj_fs_air_blks_callees(
          blks,
          int64_t{0},
          al_len(blks),
          fn_lbl_map,
          xa_air_fn_valtbl(fn),
          rfx,
          nullptr
        );
        if (al_is_null(al_head(r))) {
          return nullptr;
        } else {
          return xa_obj_fs_air_closure(
            xa_append_fast(al_tail(r), al_tail(todo)),
            idx,
            fn_lbl_map,
            al_put(vis, lbl, al_if(al_truthy(rfx), [&]() { return al_sym("fix"); }, [&]() { return true; }))
          );
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_merge_keys(auto ks, auto dst) {
  if (al_is_null(ks)) {
    return dst;
  } else {
    return xa_obj_fs_merge_keys(al_tail(ks), al_put(dst, al_head(ks), true));
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_call_sig_ok_p(auto params, auto ret_ty) {
  return al_and(
    xa_be_x64_leaf_sig_ok_td_p(params, ret_ty, nullptr, int64_t{0}, int64_t{0}),
    [&]() -> AlVal {
      return ((!al_truthy(xa_be_leaf_has_f64_p(params))) &&
        (al_equal(ret_ty, "i64") ||
          al_equal(ret_ty, "int") ||
          al_equal(ret_ty, "bool") ||
          al_equal(ret_ty, "void")));
    }
  );
}

/// Positive opcode allowlist for x86-64 freestanding helper MIR (no indexed heap loads/stores `40..45/190`, no XMM `220`, no `%gs:`, no syscall, no indirect call/jmp).
// local
[[nodiscard]] AlVal xa_obj_fs_x64_op_ok_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, int64_t{0}) || al_equal(xar_case_k, int64_t{1}) || al_equal(xar_case_k, int64_t{2}) || al_equal(xar_case_k, int64_t{3}) || al_equal(xar_case_k, int64_t{4}) || al_equal(xar_case_k, int64_t{5}) || al_equal(xar_case_k, int64_t{6}) || al_equal(xar_case_k, int64_t{7}) || al_equal(xar_case_k, int64_t{8}) || al_equal(xar_case_k, int64_t{9}) || al_equal(xar_case_k, int64_t{10}) || al_equal(xar_case_k, int64_t{11}) || al_equal(xar_case_k, int64_t{12}) || al_equal(xar_case_k, int64_t{13}) || al_equal(xar_case_k, int64_t{14}) || al_equal(xar_case_k, int64_t{15}) || al_equal(xar_case_k, int64_t{16}) || al_equal(xar_case_k, int64_t{18}) || al_equal(xar_case_k, int64_t{19}) || al_equal(xar_case_k, int64_t{20}) || al_equal(xar_case_k, int64_t{21}) || al_equal(xar_case_k, int64_t{22}) || al_equal(xar_case_k, int64_t{23}) || al_equal(xar_case_k, int64_t{24}) || al_equal(xar_case_k, int64_t{25}) || al_equal(xar_case_k, int64_t{26}) || al_equal(xar_case_k, int64_t{27}) || al_equal(xar_case_k, int64_t{28}) || al_equal(xar_case_k, int64_t{29}) || al_equal(xar_case_k, int64_t{30}) || al_equal(xar_case_k, int64_t{31}) || al_equal(xar_case_k, int64_t{32}) || al_equal(xar_case_k, int64_t{33}) || al_equal(xar_case_k, int64_t{34}) || al_equal(xar_case_k, int64_t{35}) || al_equal(xar_case_k, int64_t{36}) || al_equal(xar_case_k, int64_t{37}) || al_equal(xar_case_k, int64_t{38}) || al_equal(xar_case_k, int64_t{39}) || al_equal(xar_case_k, int64_t{51}) || al_equal(xar_case_k, int64_t{52}) || al_equal(xar_case_k, int64_t{56}) || al_equal(xar_case_k, int64_t{57}) || al_equal(xar_case_k, int64_t{58}) || al_equal(xar_case_k, int64_t{61}) || al_equal(xar_case_k, int64_t{62}) || al_equal(xar_case_k, int64_t{63}) || al_equal(xar_case_k, int64_t{64}) || al_equal(xar_case_k, int64_t{65}) || al_equal(xar_case_k, int64_t{66}) || al_equal(xar_case_k, int64_t{67}) || al_equal(xar_case_k, int64_t{69}) || al_equal(xar_case_k, int64_t{76}) || al_equal(xar_case_k, int64_t{77}) || al_equal(xar_case_k, int64_t{78}) || al_equal(xar_case_k, int64_t{137}) || al_equal(xar_case_k, int64_t{138}) || al_equal(xar_case_k, int64_t{139}) || al_equal(xar_case_k, int64_t{140}) || al_equal(xar_case_k, int64_t{141}) || al_equal(xar_case_k, int64_t{142}) || al_equal(xar_case_k, int64_t{143}) || al_equal(xar_case_k, int64_t{144}) || al_equal(xar_case_k, int64_t{145}) || al_equal(xar_case_k, int64_t{148}) || al_equal(xar_case_k, int64_t{163}) || al_equal(xar_case_k, int64_t{183}) || al_equal(xar_case_k, int64_t{189}) || al_equal(xar_case_k, int64_t{191}) || al_equal(xar_case_k, int64_t{207}) || al_equal(xar_case_k, int64_t{261}) || al_equal(xar_case_k, int64_t{263})) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("otherwise"))) {
    return nullptr;
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_x64_csave_p(auto r) {
  return (al_is_int(r) &&
    ((r == int64_t{3}) || (r == int64_t{5}) || ((r >= int64_t{12}) && (r <= int64_t{15}))));
}

// local
[[nodiscard]] AlVal xa_obj_fs_x64_local_defs(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    return xa_obj_fs_x64_local_defs(
      al_tail(xs),
      al_if((al_is_pair(ins) && al_equal(al_head(ins), int64_t{0})), [&]() { return al_put(m, al_nth(int64_t{1}, ins), true); }, [&]() { return m; })
    );
  }
}

/// Split control-transfer vs data targets on x86-64 (prevents jumping to `rt_val_t` or loading code labels).
// local
[[nodiscard]] AlVal xa_obj_fs_x64_ctl_target(auto ins) {
  const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
  if ((op == int64_t{5}) || (op == int64_t{6})) {
    return al_nth(int64_t{2}, ins);
  } else if ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{9})) {
    return al_nth(int64_t{1}, ins);
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_x64_data_target(auto ins) {
  const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
  if ((op == int64_t{15}) || (op == int64_t{16})) {
    return al_nth(int64_t{2}, ins);
  } else if (op == int64_t{17}) {
    return al_nth(int64_t{1}, ins);
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_x64_dst_reg(auto ins) {
  const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
  if ((op == int64_t{1}) ||
    (op == int64_t{2}) ||
    (op == int64_t{4}) ||
    (op == int64_t{11}) ||
    (op == int64_t{12}) ||
    (op == int64_t{14}) ||
    (op == int64_t{15}) ||
    (op == int64_t{16}) ||
    (op == int64_t{23}) ||
    (op == int64_t{24}) ||
    (op == int64_t{25}) ||
    (op == int64_t{26}) ||
    (op == int64_t{27}) ||
    (op == int64_t{29}) ||
    (op == int64_t{30}) ||
    (op == int64_t{31}) ||
    (op == int64_t{32}) ||
    (op == int64_t{33}) ||
    (op == int64_t{34}) ||
    (op == int64_t{35}) ||
    (op == int64_t{36}) ||
    (op == int64_t{37}) ||
    (op == int64_t{38}) ||
    (op == int64_t{56}) ||
    (op == int64_t{57}) ||
    (op == int64_t{58}) ||
    (op == int64_t{61}) ||
    (op == int64_t{62}) ||
    (op == int64_t{63}) ||
    (op == int64_t{64}) ||
    (op == int64_t{67}) ||
    (op == int64_t{69}) ||
    (op == int64_t{77}) ||
    (op == int64_t{78}) ||
    (op == int64_t{137}) ||
    (op == int64_t{138}) ||
    (op == int64_t{139}) ||
    (op == int64_t{141}) ||
    (op == int64_t{143}) ||
    (op == int64_t{148}) ||
    (op == int64_t{163}) ||
    (op == int64_t{183}) ||
    (op == int64_t{189}) ||
    (op == int64_t{207}) ||
    (op == int64_t{261})) {
    return al_nth(int64_t{1}, ins);
  } else if ((op == int64_t{76}) || (op == int64_t{140}) || (op == int64_t{145})) {
    return al_nth(int64_t{2}, ins);
  } else {
    return int64_t{-1};
  }
}

/// Parse contiguous x86-64 canonical prologue starting at `(18 5) (1 5 4)` with NO interior labels.
/// Records exact `[rbp + off]` save slot per callee-saved register; forbids any `push` after `sub rsp, N`
/// and requires every prologue store strictly below saved `rbp` (`off <= -8`) and disjoint from prior slots.
// local
[[nodiscard]] AlVal xa_obj_fs_x64_parse_prol_saves(auto xs, auto slot_m, auto s_offs, auto push_off, auto sub_seen) {
  if (al_is_null(xs)) {
    return al_list(slot_m, s_offs, nullptr);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    if ((!al_truthy(sub_seen)) &&
      (op == int64_t{20}) &&
      (!(al_truthy(xa_obj_fs_off_hits_slot_p(push_off, s_offs))))) {
      return xa_obj_fs_x64_parse_prol_saves(
        al_tail(xs),
        slot_m,
        al_cons(push_off, s_offs),
        al_fx_sub(push_off, int64_t{8}),
        nullptr
      );
    } else if ((!al_truthy(sub_seen)) &&
      (op == int64_t{18}) &&
      (!(al_truthy(xa_obj_fs_off_hits_slot_p(push_off, s_offs))))) {
      return xa_obj_fs_x64_parse_prol_saves(
        al_tail(xs),
        al_put(slot_m, al_nth(int64_t{1}, ins), push_off),
        al_cons(push_off, s_offs),
        al_fx_sub(push_off, int64_t{8}),
        nullptr
      );
    } else if ((op == int64_t{12}) && al_equal(al_nth(int64_t{1}, ins), int64_t{4})) {
      return xa_obj_fs_x64_parse_prol_saves(al_tail(xs), slot_m, s_offs, push_off, true);
    } else if ((op == int64_t{3}) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{5}) &&
      al_truthy(xa_obj_fs_x64_csave_p(al_nth(int64_t{3}, ins))) &&
      al_is_int(al_nth(int64_t{2}, ins)) &&
      (al_nth(int64_t{2}, ins) <= int64_t{-8}) &&
      (!(al_truthy(xa_obj_fs_off_hits_slot_p(al_nth(int64_t{2}, ins), s_offs))))) {
      return xa_obj_fs_x64_parse_prol_saves(
        al_tail(xs),
        al_put(slot_m, al_nth(int64_t{3}, ins), al_nth(int64_t{2}, ins)),
        al_cons(al_nth(int64_t{2}, ins), s_offs),
        push_off,
        sub_seen
      );
    } else {
      return al_list(slot_m, s_offs, xs);
    }
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_x64_parse_prol(auto fr) {
  if (al_is_pair(fr) &&
    al_is_pair(al_tail(fr)) &&
    al_equal(al_head(fr), al_list(int64_t{18}, int64_t{5})) &&
    al_equal(al_nth(int64_t{1}, fr), al_list(int64_t{1}, int64_t{5}, int64_t{4}))) {
    return xa_obj_fs_x64_parse_prol_saves(
      al_tail(al_tail(fr)),
      AlMap{},
      nullptr,
      int64_t{-8},
      nullptr
    );
  } else {
    return nullptr;
  }
}

/// Walk backwards from epilogue teardown; first-seen (last-before-ret) load per register is its final architectural value.
// local
[[nodiscard]] AlVal xa_obj_fs_x64_collect_restores(auto rev_prev, auto m) {
  if (al_is_null(rev_prev)) {
    return m;
  } else {
    const auto ins = al_head(rev_prev);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    if ((op == int64_t{2}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{5}) &&
      al_truthy(xa_obj_fs_x64_csave_p(al_nth(int64_t{1}, ins)))) {
      const auto r = al_nth(int64_t{1}, ins);
      return xa_obj_fs_x64_collect_restores(
        al_tail(rev_prev),
        al_if(al_has(m, r), [&]() { return m; }, [&]() { return al_put(m, r, al_nth(int64_t{3}, ins)); })
      );
    } else {
      return m;
    }
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_slots_match_p(auto ks, auto slot_m, auto rest_m) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_equal(al_get(rest_m, al_head(ks)), al_get(slot_m, al_head(ks)))) {
    return xa_obj_fs_slots_match_p(al_tail(ks), slot_m, rest_m);
  } else {
    return nullptr;
  }
}

/// Check overlap of an 8-byte slot `[off, off+8)` against accumulated saved slot offsets `offs`.
// local
[[nodiscard]] AlVal xa_obj_fs_off_hits_slot_p(auto off, auto offs) {
  if (al_is_null(offs)) {
    return nullptr;
  } else if ((off < al_fx_add(al_head(offs), int64_t{8})) &&
    (al_fx_add(off, int64_t{8}) > al_head(offs))) {
    return true;
  } else {
    return xa_obj_fs_off_hits_slot_p(off, al_tail(offs));
  }
}

/// Truncate an audited block's instructions immediately after its first `ret` or unconditional `jmp`/`b`
/// so zero dead trailing instructions after a terminator can ever enter `.text` unaudited.
// local
[[nodiscard]] AlVal xa_obj_fs_trim_block(auto xs, auto is_a64, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    const auto term_p = (al_truthy(is_a64) ? (al_eq(op, al_sym("ret")) || al_eq(op, al_sym("b"))) : (al_is_int(op) && ((op == int64_t{21}) || (op == int64_t{7}) || (op == int64_t{8}))));
    if (al_truthy(term_p)) {
      return al_reverse(al_cons(ins, acc));
    } else {
      return xa_obj_fs_trim_block(al_tail(xs), is_a64, al_cons(ins, acc));
    }
  }
}

/// Re-emit ONLY CFG-audited reachable blocks (trimmed at their audited terminator) in layout order.
// local
[[nodiscard]] AlVal xa_obj_fs_keep_seen_blks(auto blks, auto seen, auto is_a64, auto acc) {
  if (al_is_null(blks)) {
    return xa_obj_flatten_irs_rev(al_reverse(acc), nullptr);
  } else {
    const auto b = al_head(blks);
    const auto lbl = al_head(b);
    if (al_has(seen, lbl)) {
      const auto hdr = al_if(al_truthy(is_a64), [&]() { return al_list(al_sym("lbl"), lbl); }, [&]() { return al_list(int64_t{0}, lbl); });
      return xa_obj_fs_keep_seen_blks(
        al_tail(blks),
        seen,
        is_a64,
        al_cons(al_cons(hdr, xa_obj_fs_trim_block(al_tail(b), is_a64, nullptr)), acc)
      );
    } else {
      return xa_obj_fs_keep_seen_blks(al_tail(blks), seen, is_a64, acc);
    }
  }
}

/// 2-state CFG frame proof for x86-64 helpers: every reachable block has a unique frame state (`'pre` or `'framed`).
/// Pre-frame blocks may not write callee-saved GPRs or call; entering canonical prologue transitions `'pre -> 'framed`;
/// framed blocks preserve `rbp` and saved `[rbp+off]` slots immutably, allow `call` only to `need`, and restore exact slots on exit.
// local
[[nodiscard]] AlVal xa_obj_fs_x64_blk_step(auto xs, auto st, auto slot_m, auto s_offs, auto code_ok, auto need, auto prev, auto succs) {
  if (al_is_null(xs)) {
    return al_list(true, st, slot_m, s_offs, succs);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    if (al_eq(st, al_sym("pre")) && al_equal(ins, al_list(int64_t{18}, int64_t{5}))) {
      const auto pr = xa_obj_fs_x64_parse_prol(xs);
      if (al_is_null(pr)) {
        return al_list(nullptr, "non-canonical x86-64 prologue");
      } else {
        return xa_obj_fs_x64_blk_step(
          al_nth(int64_t{2}, pr),
          al_sym("framed"),
          al_nth(int64_t{0}, pr),
          al_nth(int64_t{1}, pr),
          code_ok,
          need,
          nullptr,
          succs
        );
      }
    } else {
      const auto ctl = xa_obj_fs_x64_ctl_target(ins);
      const auto dat = xa_obj_fs_x64_data_target(ins);
      const auto dst = xa_obj_fs_x64_dst_reg(ins);
      const auto is_jcc = ((op == int64_t{5}) || (op == int64_t{6}));
      const auto is_jmp = ((op == int64_t{7}) || (op == int64_t{8}));
      const auto is_call = (op == int64_t{9});
      const auto is_tail = al_and(is_jmp, [&]() -> AlVal { return (al_is_str(ctl) && al_has(need, ctl)); });
      const auto is_exit = al_or((op == int64_t{21}), [&]() -> AlVal { return is_tail; });
      const auto is_store = ((op == int64_t{3}) || (op == int64_t{39}) || (op == int64_t{142}) || (op == int64_t{144}));
      const auto bad_store = al_and(
        is_store,
        [&]() -> AlVal {
          return al_or(
            (!(al_eq(st, al_sym("framed")))),
            [&]() -> AlVal {
              return al_or(
                (!(al_equal(al_nth(int64_t{1}, ins), int64_t{5}))),
                [&]() -> AlVal {
                  return al_or(
                    (!(al_is_int(al_nth(int64_t{2}, ins)))),
                    [&]() -> AlVal {
                      return al_or(
                        (al_nth(int64_t{2}, ins) > int64_t{-8}),
                        [&]() -> AlVal {
                          return xa_obj_fs_off_hits_slot_p(al_nth(int64_t{2}, ins), s_offs);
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
      const auto is_epil_mov_rsp = (al_eq(st, al_sym("framed")) &&
        al_equal(ins, al_list(int64_t{1}, int64_t{4}, int64_t{5})) &&
        al_is_pair(al_tail(xs)) &&
        al_equal(al_head(al_tail(xs)), al_list(int64_t{19}, int64_t{5})));
      const auto is_epil_pop = al_and(
        al_eq(st, al_sym("framed")),
        [&]() -> AlVal {
          return al_and(
            al_equal(ins, al_list(int64_t{19}, int64_t{5})),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(xs)),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto nx = al_head(al_tail(xs));
                    const auto nop = al_if(al_is_pair(nx), [&]() { return al_head(nx); }, [&]() { return int64_t{-1}; });
                    return ((nop == int64_t{21}) ||
                      (((nop == int64_t{7}) || (nop == int64_t{8})) &&
                        al_is_str(al_nth(int64_t{1}, nx)) &&
                        al_has(need, al_nth(int64_t{1}, nx))));
                  }();
                }
              );
            }
          );
        }
      );
      const auto epil_ok = [&]() -> AlVal {
        if ((!(al_eq(st, al_sym("framed")))) || (!al_truthy(is_exit))) {
          return true;
        } else {
          return al_and(
            al_is_pair(prev),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(prev)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_head(prev), al_list(int64_t{19}, int64_t{5})),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(al_nth(int64_t{1}, prev), al_list(int64_t{1}, int64_t{4}, int64_t{5})),
                        [&]() -> AlVal {
                          return xa_obj_fs_slots_match_p(
                            al_map_keys(slot_m),
                            slot_m,
                            xa_obj_fs_x64_collect_restores(al_tail(al_tail(prev)), AlMap{})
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
      }();
      const auto err = [&]() -> AlVal {
        if (!al_truthy(xa_obj_fs_x64_op_ok_p(op))) {
          return al_cat("disallowed opcode ", al_str(op));
        } else if (al_truthy(is_call) && ((!al_is_str(ctl)) || (!(al_has(need, ctl))))) {
          return "call target outside audited helpers";
        } else if ((!al_truthy(is_call)) && al_is_str(ctl) && (!(al_has(code_ok, ctl)))) {
          return al_cat("disallowed ctl target ", ctl);
        } else if (al_is_str(dat) && (!((op == int64_t{16}) && al_equal(dat, "rt_val_t")))) {
          return al_cat("disallowed data target ", dat);
        } else if (al_eq(st, al_sym("pre")) &&
          ((op == int64_t{18}) || (op == int64_t{19}) || (op == int64_t{20}) || al_truthy(is_call))) {
          return "stack/call before prologue";
        } else if (al_eq(st, al_sym("pre")) && al_equal(dst, int64_t{4})) {
          return "clobbered rsp before prologue";
        } else if (al_eq(st, al_sym("pre")) && al_truthy(xa_obj_fs_x64_csave_p(dst))) {
          return al_cat("pre-frame csave write ", al_str(dst));
        } else if (al_eq(st, al_sym("framed")) &&
          ((op == int64_t{18}) ||
            (op == int64_t{20}) ||
            ((op == int64_t{19}) && (!al_truthy(is_epil_pop))))) {
          return "unbalanced push/pop";
        } else if (al_eq(st, al_sym("framed")) && al_equal(dst, int64_t{5})) {
          return "clobbered rbp";
        } else if (al_eq(st, al_sym("framed")) && al_equal(dst, int64_t{4}) && (!al_truthy(is_epil_mov_rsp))) {
          return "clobbered rsp";
        } else if (al_truthy(bad_store)) {
          return "store outside framed local spill slots";
        } else if (al_eq(st, al_sym("framed")) &&
          al_truthy(xa_obj_fs_x64_csave_p(dst)) &&
          (!(al_has(slot_m, dst)))) {
          return al_cat("unsaved csave reg ", al_str(dst));
        } else if (!al_truthy(epil_ok)) {
          return "missing/mismatched epilogue restore";
        } else {
          return nullptr;
        }
      }();
      if (!al_is_null(err)) {
        return al_list(nullptr, al_cat(err, " in ", al_str(ins)));
      } else if (al_truthy(is_exit)) {
        return al_list(true, st, slot_m, s_offs, succs);
      } else if (al_truthy(is_jmp) && (!al_is_null(ctl))) {
        return al_list(true, st, slot_m, s_offs, al_cons(al_list(ctl, st, slot_m, s_offs), succs));
      } else if (al_truthy(is_jcc) && (!al_is_null(ctl))) {
        return xa_obj_fs_x64_blk_step(
          al_tail(xs),
          st,
          slot_m,
          s_offs,
          code_ok,
          need,
          al_cons(ins, prev),
          al_cons(al_list(ctl, st, slot_m, s_offs), succs)
        );
      } else {
        return xa_obj_fs_x64_blk_step(
          al_tail(xs),
          st,
          slot_m,
          s_offs,
          code_ok,
          need,
          al_cons(ins, prev),
          succs
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_x64_cfg_audit(auto wl, auto bmap, auto nmap, auto code_ok, auto need, auto seen) {
  if (al_is_null(wl)) {
    return al_cons(true, seen);
  } else {
    const auto it = al_head(wl);
    const auto lbl = al_nth(int64_t{0}, it);
    const auto st = al_nth(int64_t{1}, it);
    const auto sm = al_nth(int64_t{2}, it);
    const auto so = al_nth(int64_t{3}, it);
    const auto prev = al_get(seen, lbl);
    if (!al_is_null(prev)) {
      if (al_eq(al_nth(int64_t{0}, prev), st) &&
        al_equal(al_nth(int64_t{1}, prev), sm) &&
        al_equal(al_nth(int64_t{2}, prev), so)) {
        return xa_obj_fs_x64_cfg_audit(al_tail(wl), bmap, nmap, code_ok, need, seen);
      } else {
        return al_cons(nullptr, al_cat("frame-state conflict at block ", al_str(lbl)));
      }
    } else if (!(al_has(bmap, lbl))) {
      return al_cons(nullptr, al_cat("missing local block ", al_str(lbl)));
    } else {
      const auto ins = al_get(bmap, lbl);
      const auto r = xa_obj_fs_x64_blk_step(ins, st, sm, so, code_ok, need, nullptr, nullptr);
      if (al_is_null(al_head(r))) {
        return al_cons(nullptr, al_nth(int64_t{1}, r));
      } else {
        const auto ft_p = [&]() -> AlVal {
          const auto rv = al_reverse(ins);
          return al_or(
            al_is_null(rv),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto op = al_if(al_is_pair(al_head(rv)), [&]() { return al_head(al_head(rv)); }, [&]() { return int64_t{-1}; });
                return ((!(op == int64_t{21})) && (!(op == int64_t{7})) && (!(op == int64_t{8})));
              }();
            }
          );
        }();
        const auto nxt = al_if(al_truthy(ft_p), [&]() { return al_get(nmap, lbl); }, [&]() { return nullptr; });
        const auto wl1 = al_if(al_is_null(nxt), [&]() { return al_tail(wl); }, [&]() { return al_cons(al_list(nxt, al_nth(int64_t{1}, r), al_nth(int64_t{2}, r), al_nth(int64_t{3}, r)), al_tail(wl)); });
        return xa_obj_fs_x64_cfg_audit(
          xa_append_fast(al_nth(int64_t{4}, r), wl1),
          bmap,
          nmap,
          code_ok,
          need,
          al_put(seen, lbl, al_list(st, sm, so))
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_x64_strip_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_be_x64_leaf_stack_chk_p(xs))) {
    return xa_obj_fs_x64_strip_loop(al_tail(al_tail(al_tail(xs))), acc);
  } else if (al_equal(al_head(xs), al_list(int64_t{150}, int64_t{224}, int64_t{0}))) {
    return xa_obj_fs_x64_strip_loop(al_tail(xs), acc);
  } else {
    return xa_obj_fs_x64_strip_loop(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_x64_strip_fn(auto ir, auto need) {
  if (al_is_null(ir) ||
    (!al_is_pair(al_head(ir))) ||
    (!(al_equal(al_head(al_head(ir)), int64_t{0})))) {
    return al_cons(nullptr, "missing entry label");
  } else {
    const auto hdr = al_head(ir);
    const auto flbl = al_nth(int64_t{1}, hdr);
    const auto b0 = xa_be_x64_leaf_strip_dbg(al_tail(ir), nullptr);
    const auto b1 = xa_obj_fs_x64_strip_loop(b0, nullptr);
    const auto code_ok = xa_obj_fs_x64_local_defs(ir, need);
    const auto blks = xa_be_x64_leaf_split(b1, flbl, nullptr, nullptr);
    const auto bmap = xa_be_x64_leaf_blk_map(blks, AlMap{});
    const auto nmap = xa_be_x64_leaf_next_map(blks, AlMap{});
    const auto ar = [&]() -> AlVal {
      if (al_is_null(b1)) {
        return al_cons(nullptr, "empty body");
      } else {
        return xa_obj_fs_x64_cfg_audit(
          al_list(al_list(flbl, al_sym("pre"), AlMap{}, nullptr)),
          bmap,
          nmap,
          code_ok,
          need,
          AlMap{}
        );
      }
    }();
    if (al_truthy(al_head(ar))) {
      return al_cons(true, xa_obj_fs_keep_seen_blks(blks, al_tail(ar), nullptr, nullptr));
    } else {
      return ar;
    }
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_x64_ext_refs(auto insts, auto def_m, auto acc) {
  if (al_is_null(insts)) {
    return acc;
  } else {
    const auto ins = al_head(insts);
    const auto c = xa_obj_fs_x64_ctl_target(ins);
    const auto d = xa_obj_fs_x64_data_target(ins);
    const auto lbl = al_if(al_is_str(c), [&]() { return c; }, [&]() { return d; });
    return xa_obj_fs_x64_ext_refs(
      al_tail(insts),
      def_m,
      al_if((al_is_str(lbl) && al_is_null(al_get(def_m, lbl))), [&]() { return al_cons(lbl, acc); }, [&]() { return acc; })
    );
  }
}

/// Drop trailing `(141 0)` (`movzbl %al, %eax`) before `(21)` (`ret`) in a straight-line body when `%rax` is already 0 on entry
/// and untouched before `(140 cc 0)` (proven by `nn-fast-p` + `nnz-p` where every edge to `l-tag` has `%rax == 0`).
// local
[[nodiscard]] AlVal xa_obj_fs_x64_drop_rax0_zext(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if ((al_head(al_head(xs)) == int64_t{140}) &&
    (al_nth(int64_t{2}, al_head(xs)) == int64_t{0}) &&
    al_is_pair(al_tail(xs)) &&
    al_equal(al_head(al_tail(xs)), sexp(int64_t{141}, int64_t{0})) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_equal(al_head(al_tail(al_tail(xs))), sexp(int64_t{21})) &&
    al_is_null(al_tail(al_tail(al_tail(xs))))) {
    return al_reverse(al_cons(sexp(int64_t{21}), al_cons(al_head(xs), acc)));
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_head(al_head(xs));
    return ((op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9}) ||
      (op == int64_t{21}));
  }())) {
    return nullptr;
  } else {
    const auto m = xa_be_x64_ccw_ins_gpr_mask(al_head(xs));
    if ((m >= int64_t{0}) && ((m & int64_t{1}) == int64_t{0})) {
      return xa_obj_fs_x64_drop_rax0_zext(al_tail(xs), al_cons(al_head(xs), acc));
    } else {
      return nullptr;
    }
  }
}

/// Reuse entry-proven `%r11 == 0` in straight-line freestanding leaf body: replace `(163 u u)` + `(76 cc d u)` with `(76 cc d 11)`
/// when `r11` is otherwise unused and `u` is only read by `(76 cc d u)`. Returns rewritten body or original `body`.
// local
[[nodiscard]] AlVal xa_obj_fs_x64_r11_ok_p(auto xs, auto u) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_equal(al_head(xs), sexp(int64_t{21}))) {
    return al_is_null(al_tail(xs));
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_head(al_head(xs));
    return ((op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9}) ||
      (op == int64_t{21}));
  }())) {
    return nullptr;
  } else if ((al_head(al_head(xs)) == int64_t{76}) &&
    (al_nth(int64_t{3}, al_head(xs)) == u) &&
    (!(al_nth(int64_t{2}, al_head(xs)) == u)) &&
    (!(al_nth(int64_t{2}, al_head(xs)) == int64_t{11}))) {
    return xa_obj_fs_x64_r11_ok_p(al_tail(xs), u);
  } else {
    const auto m = xa_be_x64_ccw_ins_gpr_mask(al_head(xs));
    if ((m >= int64_t{0}) &&
      ((m & al_shl(int64_t{1}, int64_t{11})) == int64_t{0}) &&
      ((m & al_shl(int64_t{1}, u)) == int64_t{0})) {
      return xa_obj_fs_x64_r11_ok_p(al_tail(xs), u);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_x64_r11_rw(auto xs, auto u, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    return xa_obj_fs_x64_r11_rw(
      al_tail(xs),
      u,
      al_cons(al_if(((al_head(ins) == int64_t{76}) && (al_nth(int64_t{3}, ins) == u)), [&]() { return al_list(int64_t{76}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), int64_t{11}); }, [&]() { return ins; }), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_x64_reuse_r11_zero(auto xs, auto pre) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if ((al_head(al_head(xs)) == int64_t{163}) &&
    (al_nth(int64_t{1}, al_head(xs)) == al_nth(int64_t{2}, al_head(xs))) &&
    (!(al_nth(int64_t{1}, al_head(xs)) == int64_t{0})) &&
    (!(al_nth(int64_t{1}, al_head(xs)) == int64_t{11})) &&
    al_truthy(xa_obj_fs_x64_r11_ok_p(al_tail(xs), al_nth(int64_t{1}, al_head(xs))))) {
    return xa_rev_prepend(
      pre,
      xa_obj_fs_x64_r11_rw(al_tail(xs), al_nth(int64_t{1}, al_head(xs)), nullptr)
    );
  } else if ((al_head(al_head(xs)) == int64_t{4}) &&
    (!(al_nth(int64_t{1}, al_head(xs)) == int64_t{11}))) {
    return xa_obj_fs_x64_reuse_r11_zero(al_tail(xs), al_cons(al_head(xs), pre));
  } else {
    return nullptr;
  }
}

/// Emit one x86-64 freestanding export trampoline: single-load fast path + linearizable single-word atomic CAS slow path.
// local
[[nodiscard]] AlVal xa_obj_fs_x64_tramp(auto d, auto flbl, auto idx, auto fn_lbl_map, auto td, auto need) {
  const auto c_sym = xa_ffi_exp_c_sym(d);
  const auto params = xa_ffi_exp_params(d);
  const auto ret_ty = al_str(xa_ffi_exp_ret(d));
  const auto on_err = xa_ffi_exp_on_error(d);
  const auto untag_r = xa_be_x64_leaf_untag_clone_try_ex(d, flbl, idx, td);
  const auto untag0 = al_if(al_is_null(untag_r), [&]() { return nullptr; }, [&]() { return al_head(untag_r); });
  const auto nnz_p = al_and((!al_is_null(untag_r)), [&]() -> AlVal { return al_tail(untag_r); });
  const auto clone0 = al_if(al_is_null(untag0), [&]() { return xa_be_x64_leaf_clone_try(d, flbl, idx, td); }, [&]() { return untag0; });
  const auto untag_p = (!al_is_null(untag0));
  const auto cl_res = [&]() -> AlVal {
    if (!al_is_null(clone0)) {
      return al_cons(clone0, need);
    } else if (!(al_truthy(xa_obj_fs_call_sig_ok_p(params, ret_ty)))) {
      return nullptr;
    } else {
      const auto req_fx = (al_equal(ret_ty, "i64") || al_equal(ret_ty, "int"));
      const auto cl = xa_obj_fs_air_closure(al_list(al_cons(flbl, req_fx)), idx, fn_lbl_map, AlMap{});
      if (al_is_null(cl)) {
        return nullptr;
      } else {
        return al_cons(xa_append_fast(
          al_list(
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{9}, flbl),
            al_list(int64_t{19}, int64_t{5})
          ),
          xa_append_fast(xa_be_x64_leaf_ret_conv(ret_ty), al_list(al_list(int64_t{21})))
        ), xa_obj_fs_merge_keys(al_map_keys(cl), need));
      }
    }
  }();
  if (al_is_null(cl_res)) {
    throw std::runtime_error(al_str(al_cat("--freestanding requires zero-GC pure-scalar exports (failed on ", c_sym, ")")));
  } else {
    const auto body0 = al_head(cl_res);
    const auto need1 = al_tail(cl_res);
    const auto has64 = xa_obj_fs_x64_has_chk64_p(params);
    const auto nn_fast_p = al_and(
      untag_p,
      [&]() -> AlVal {
        return al_and(has64, [&]() -> AlVal { return (xa_list_len(params) <= int64_t{5}); });
      }
    );
    const auto body1 = [&]() -> AlVal {
      if (al_truthy(nn_fast_p) &&
        al_truthy(nnz_p) &&
        al_is_pair(body0) &&
        (al_head(al_head(body0)) == int64_t{0})) {
        const auto dz = xa_obj_fs_x64_drop_rax0_zext(al_tail(body0), nullptr);
        if (al_is_null(dz)) {
          return body0;
        } else {
          return al_cons(al_head(body0), dz);
        }
      } else {
        return body0;
      }
    }();
    const auto body = [&]() -> AlVal {
      if (al_truthy(nn_fast_p) && al_is_pair(body1) && (al_head(al_head(body1)) == int64_t{0})) {
        const auto rz = xa_obj_fs_x64_reuse_r11_zero(al_tail(body1), nullptr);
        if (al_is_null(rz)) {
          return body1;
        } else {
          return al_cons(al_head(body1), rz);
        }
      } else {
        return body1;
      }
    }();
    const auto l_slow = al_cat(".Lfs_slow_", c_sym);
    const auto l_ovf = al_cat(".Lfs_ovf_", c_sym);
    const auto l_tag = al_cat(".Lfs_tag_", c_sym);
    const auto l_ok = al_if(al_truthy(nnz_p), [&]() { return al_cat(".Lfs_ok_", c_sym); }, [&]() { return l_tag; });
    const auto l_uninit = al_cat(".Lfs_uninit_", c_sym);
    const auto l_sh = al_cat(".Lfs_sh_", c_sym);
    const auto l_retu = al_cat(".Lfs_retu_", c_sym);
    const auto g0a = al_cons(al_list(int64_t{16}, int64_t{11}, "rt_lib_fs_guard"), al_cons(al_list(int64_t{0}, c_sym), al_list(al_list(int64_t{51}))));
    const auto g0 = al_if(al_truthy(has64), [&]() { return g0a; }, [&]() { return al_cons(al_list(int64_t{10}, int64_t{11}, int64_t{0}), g0a); });
    const auto g1 = al_cons(al_list(int64_t{5}, "ne", l_slow), al_if(al_truthy(nn_fast_p), [&]() { return xa_be_x64_leaf_chk_nn_args(params, g0); }, [&]() { return xa_be_x64_leaf_chk_args_td(params, nullptr, g0); }));
    const auto g2 = [&]() -> AlVal {
      if (al_truthy(untag_p)) {
        return al_cons(al_list(int64_t{0}, l_tag), g1);
      } else {
        return xa_be_x64_leaf_tag_args_td(
          params,
          int64_t{0},
          int64_t{0},
          int64_t{0},
          nullptr,
          al_cons(al_list(int64_t{0}, l_tag), g1)
        );
      }
    }();
    const auto s0 = al_cons(al_list(int64_t{27}, int64_t{11}, int64_t{11}), al_list(al_list(int64_t{0}, l_slow)));
    const auto s1 = al_if(al_truthy(has64), [&]() { return al_cons(al_list(int64_t{5}, "ne", l_ovf), xa_be_x64_leaf_chk_args_td(params, nullptr, s0)); }, [&]() { return s0; });
    const auto s1b = [&]() -> AlVal {
      if (al_truthy(nn_fast_p)) {
        [[maybe_unused]] const auto _x_th_1 = s1;
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{16}, int64_t{0}, "rt_lib_fs_guard"), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{10}, int64_t{0}, int64_t{0}), _x_th_2);
        return al_cons(al_list(int64_t{5}, "e", l_ok), _x_th_3);
      } else {
        return s1;
      }
    }();
    const auto s1c = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = s1b;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{15}, int64_t{10}, "rt_lib_fs_guard"), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{4}, int64_t{0}, int64_t{2}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{27}, int64_t{11}, int64_t{11}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{74}, int64_t{10}, int64_t{0}, int64_t{11}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{5}, "e", l_ok), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{10}, int64_t{0}, int64_t{0}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{5}, "e", l_ok), _x_th_7);
      return al_cons(al_list(int64_t{7}, l_uninit), _x_th_8);
    }();
    const auto s1d = [&]() -> AlVal {
      if (al_truthy(nnz_p)) {
        [[maybe_unused]] const auto _x_th_1 = s1c;
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{0}, l_ok), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_leaf_nn_test_rax(params, int64_t{0}, nullptr, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{5}, "e", l_tag), _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{27}, int64_t{0}, int64_t{0}), _x_th_4);
        return al_cons(al_list(int64_t{21}), _x_th_5);
      } else {
        return s1c;
      }
    }();
    const auto s2 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = s1d;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{0}, l_ovf), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{15}, int64_t{10}, "rt_lib_fs_guard"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{27}, int64_t{0}, int64_t{0}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{4}, int64_t{11}, int64_t{2}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{74}, int64_t{10}, int64_t{0}, int64_t{11}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{5}, "e", l_retu), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{10}, int64_t{0}, int64_t{2}), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{5}, "e", l_retu), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{0}, l_uninit), _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{10}, int64_t{0}, int64_t{1}), _x_th_10);
      [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{5}, "ne", l_sh), _x_th_11);
      [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{4}, int64_t{11}, int64_t{4}), _x_th_12);
      [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{74}, int64_t{10}, int64_t{0}, int64_t{11}), _x_th_13);
      [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{5}, "ne", l_slow), _x_th_14);
      [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{7}, l_retu), _x_th_15);
      [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{0}, l_sh), _x_th_16);
      [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{10}, int64_t{0}, int64_t{3}), _x_th_17);
      [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{5}, "e", al_cat(l_sh, "_w")), _x_th_18);
      [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{10}, int64_t{0}, int64_t{5}), _x_th_19);
      [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(int64_t{5}, "ne", l_retu), _x_th_20);
      [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(int64_t{0}, al_cat(l_sh, "_w")), _x_th_21);
      [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(int64_t{4}, int64_t{11}, int64_t{6}), _x_th_22);
      [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(int64_t{74}, int64_t{10}, int64_t{0}, int64_t{11}), _x_th_23);
      [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(int64_t{5}, "ne", l_slow), _x_th_24);
      [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(int64_t{0}, l_retu), _x_th_25);
      return xa_obj_fs_x64_ret_err(ret_ty, on_err, _x_th_26);
    }();
    return al_cons(xa_rev_prepend(g2, xa_append_fast(body, al_reverse(s2))), need1);
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_x64_emit_helpers(auto u_irs, auto need, auto acc) {
  if (al_is_null(u_irs)) {
    return xa_obj_flatten_irs_rev(al_reverse(acc), nullptr);
  } else {
    const auto ir = al_head(u_irs);
    const auto lbl = al_if((al_is_pair(ir) && al_is_pair(al_head(ir)) && al_equal(al_head(al_head(ir)), int64_t{0})), [&]() { return al_nth(int64_t{1}, al_head(ir)); }, [&]() { return nullptr; });
    if (al_is_str(lbl) && al_has(need, lbl)) {
      const auto st = xa_obj_fs_x64_strip_fn(ir, need);
      if (al_is_null(al_head(st))) {
        throw std::runtime_error(al_str(al_cat("--freestanding rejected non-freestanding x86-64 helper ", al_cat(lbl, al_cat(": ", al_tail(st))))));
      } else {
        return xa_obj_fs_x64_emit_helpers(al_tail(u_irs), need, al_cons(al_tail(st), acc));
      }
    } else {
      return xa_obj_fs_x64_emit_helpers(al_tail(u_irs), need, acc);
    }
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_x64_tramps_loop(auto exps, auto fn_lbl_map, auto idx, auto td, auto need, auto acc) {
  if (al_is_null(exps)) {
    return al_cons(xa_obj_flatten_irs_rev(al_reverse(acc), nullptr), need);
  } else {
    const auto d = al_head(exps);
    const auto flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(d), fn_lbl_map);
    const auto r = xa_obj_fs_x64_tramp(d, flbl, idx, fn_lbl_map, td, need);
    return xa_obj_fs_x64_tramps_loop(
      al_tail(exps),
      fn_lbl_map,
      idx,
      td,
      al_tail(r),
      al_cons(al_head(r), acc)
    );
  }
}

/// Emit a freestanding zero-GC, zero-libc, `0`-undefined-symbol x86-64-linux ELF64 `.o` object.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_obj_emit_x64_freestanding(auto lmod1, auto cmod0, auto top_fn, auto exps, auto exts, auto cbs, auto lib_pfx, auto tgt_desc, auto fn_lbl_map, auto u_irs) {
  [[maybe_unused]] const auto _v = xa_obj_fs_validate(lmod1, cmod0, top_fn, exps, exts, cbs);
  const auto idx = xa_be_x64_leaf_index(xa_air_mod_funcs(lmod1), u_irs, AlMap{});
  const auto life_ir = xa_obj_fs_x64_lifecycle(lib_pfx);
  const auto tr = xa_obj_fs_x64_tramps_loop(exps, fn_lbl_map, idx, tgt_desc, AlMap{}, nullptr);
  const auto help_ir = xa_obj_fs_x64_emit_helpers(u_irs, al_tail(tr), nullptr);
  const auto ncode = xa_norm_insts(xa_append_fast(life_ir, xa_append_fast(al_head(tr), help_ir)));
  const auto ndata = xa_norm_insts(xa_obj_fs_data_x64());
  const auto def_m = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = AlMap{};
    [[maybe_unused]] const auto _x_th_2 = xa_obj_x64_collect_defs(ncode, _x_th_1);
    return xa_obj_x64_collect_defs(ndata, _x_th_2);
  }();
  const auto ext_syms = xa_obj_fs_x64_ext_refs(ncode, def_m, nullptr);
  [[maybe_unused]] const auto _z = [&]() -> AlVal {
    if (al_is_null(ext_syms)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("--freestanding internal error: unresolved external symbols: ", al_str(ext_syms))));
    }
  }();
  const auto gdefs = xa_append_fast(
    xa_obj_life_names_opt(lib_pfx, nullptr),
    xa_obj_export_c_syms(exps, nullptr)
  );
  const auto bopts = al_list(
    al_cons(al_sym("lib-p"), true),
    al_cons(al_sym("lib-pfx"), al_if(al_is_str(lib_pfx), [&]() { return lib_pfx; }, [&]() { return ""; })),
    al_cons(al_sym("rt-bss-labels"), nullptr),
    al_cons(al_sym("tc-r15"), nullptr),
    al_cons(al_sym("win64"), nullptr),
    al_cons(al_sym("target"), tgt_desc)
  );
  const auto bundle = xa_emit_x64_obj_bundle_opts(ncode, ndata, int64_t{0}, gdefs, nullptr, bopts);
  return xa_obj_emit_elf_with_dbg(bundle, cmod0, tgt_desc);
}

/// Emit AArch64 freestanding error return sequence for return type `ret-ty` and sentinel `on-err`.
// local
[[nodiscard]] AlVal xa_obj_fs_a64_ret_err(auto ret_ty, auto on_err, auto acc) {
  const auto v = al_if(al_is_int(on_err), [&]() { return on_err; }, [&]() { return int64_t{0}; });
  if (al_equal(ret_ty, "void")) {
    return al_cons(sexp(al_sym("ret")), acc);
  } else if (al_equal(ret_ty, "f64") || al_equal(ret_ty, "f32")) {
    return al_cons(sexp(al_sym("ret")), al_cons(sexp(al_sym("fmov-dx"), int64_t{0}, int64_t{0}), al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), acc)));
  } else {
    return al_cons(sexp(al_sym("ret")), xa_be_a64_emit_imm64_onto(int64_t{0}, v, acc));
  }
}

/// Emit the 5 AArch64 freestanding lifecycle exports using one linearizable 7-state atomic word (`rt_lib_fs_guard`).
// local
[[nodiscard]] AlVal xa_obj_fs_a64_lifecycle(auto lib_pfx) {
  const auto pfx = al_if(al_is_str(lib_pfx), [&]() { return lib_pfx; }, [&]() { return ""; });
  return al_list(
    al_list(al_sym("lbl"), al_cat(pfx, "alien_abi_version")),
    sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
    sexp(al_sym("ret")),
    al_list(al_sym("lbl"), al_cat(pfx, "alien_lib_thread_detach")),
    sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
    sexp(al_sym("ret")),
    al_list(al_sym("lbl"), al_cat(pfx, "alien_last_error")),
    sexp(al_sym("adr-lbl"), int64_t{9}, "rt_lib_fs_guard"),
    sexp(al_sym("ldar-x"), int64_t{10}, int64_t{9}),
    sexp(al_sym("cmp-i"), int64_t{10}, int64_t{2}),
    sexp(al_sym("bcond"), "eq", ".Lfs_a64_le_ovf"),
    sexp(al_sym("cmp-i"), int64_t{10}, int64_t{5}),
    sexp(al_sym("bcond"), "eq", ".Lfs_a64_le_shut"),
    sexp(al_sym("cmp-i"), int64_t{10}, int64_t{4}),
    sexp(al_sym("bcond"), "eq", ".Lfs_a64_le_un"),
    sexp(al_sym("cmp-i"), int64_t{10}, int64_t{6}),
    sexp(al_sym("bcond"), "eq", ".Lfs_a64_le_un"),
    sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
    sexp(al_sym("ret")),
    sexp(al_sym("lbl"), ".Lfs_a64_le_ovf"),
    sexp(al_sym("adr-lbl"), int64_t{0}, "rt_fs_msg_ovf"),
    sexp(al_sym("ret")),
    sexp(al_sym("lbl"), ".Lfs_a64_le_shut"),
    sexp(al_sym("adr-lbl"), int64_t{0}, "rt_fs_msg_shut"),
    sexp(al_sym("ret")),
    sexp(al_sym("lbl"), ".Lfs_a64_le_un"),
    sexp(al_sym("adr-lbl"), int64_t{0}, "rt_fs_msg_uninit"),
    sexp(al_sym("ret")),
    al_list(al_sym("lbl"), al_cat(pfx, "alien_lib_shutdown")),
    sexp(al_sym("adr-lbl"), int64_t{9}, "rt_lib_fs_guard"),
    sexp(al_sym("movz"), int64_t{10}, int64_t{3}, int64_t{0}),
    sexp(al_sym("stlr-x"), int64_t{10}, int64_t{9}),
    sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
    sexp(al_sym("ret")),
    al_list(al_sym("lbl"), al_cat(pfx, "alien_lib_init")),
    sexp(al_sym("adr-lbl"), int64_t{9}, "rt_lib_fs_guard"),
    sexp(al_sym("lbl"), ".Lfs_a64_init_lp"),
    sexp(al_sym("ldaxr-x"), int64_t{10}, int64_t{9}),
    sexp(al_sym("cmp-i"), int64_t{10}, int64_t{1}),
    sexp(al_sym("bcond"), "eq", ".Lfs_a64_init_go"),
    sexp(al_sym("cmp-i"), int64_t{10}, int64_t{4}),
    sexp(al_sym("bcond"), "eq", ".Lfs_a64_init_go"),
    sexp(al_sym("cbz"), int64_t{10}, ".Lfs_a64_init_ok"),
    sexp(al_sym("cmp-i"), int64_t{10}, int64_t{2}),
    sexp(al_sym("bcond"), "eq", ".Lfs_a64_init_ok"),
    sexp(al_sym("movz"), int64_t{11}, int64_t{5}, int64_t{0}),
    sexp(al_sym("stlxr-x"), int64_t{12}, int64_t{11}, int64_t{9}),
    sexp(al_sym("cbnz"), int64_t{12}, ".Lfs_a64_init_lp"),
    sexp(al_sym("movn"), int64_t{0}, int64_t{0}, int64_t{0}),
    sexp(al_sym("ret")),
    sexp(al_sym("lbl"), ".Lfs_a64_init_go"),
    sexp(al_sym("movz"), int64_t{11}, int64_t{0}, int64_t{0}),
    sexp(al_sym("stlxr-x"), int64_t{12}, int64_t{11}, int64_t{9}),
    sexp(al_sym("cbnz"), int64_t{12}, ".Lfs_a64_init_lp"),
    sexp(al_sym("lbl"), ".Lfs_a64_init_ok"),
    sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
    sexp(al_sym("ret"))
  );
}

/// Positive AArch64 helper MIR audit: opcode allowlist + no `x28` + split code/data target + path/slot-sound frame proof.
// local
[[nodiscard]] AlVal xa_obj_fs_a64_inst_ok_p(auto ins) {
  const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("align8")) || al_equal(xar_case_k, al_sym("align16")) || al_equal(xar_case_k, al_sym("align32"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("adrp-ldr-lbl"))) {
    return (!(al_equal(al_nth(int64_t{1}, ins), int64_t{28})));
  } else if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("mov-sp")) || al_equal(xar_case_k, al_sym("add-sp")) || al_equal(xar_case_k, al_sym("sub-sp")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32"))) {
    return ((!(al_equal(al_nth(int64_t{1}, ins), int64_t{28}))) &&
      (!(al_equal(al_nth(int64_t{2}, ins), int64_t{28}))));
  } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("ldp-off"))) {
    return ((!(al_equal(al_nth(int64_t{1}, ins), int64_t{28}))) &&
      (!(al_equal(al_nth(int64_t{2}, ins), int64_t{28}))) &&
      (!(al_equal(al_nth(int64_t{3}, ins), int64_t{28}))));
  } else if (al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub"))) {
    return ((!(al_equal(al_nth(int64_t{1}, ins), int64_t{28}))) &&
      (!(al_equal(al_nth(int64_t{2}, ins), int64_t{28}))) &&
      (!(al_equal(al_nth(int64_t{3}, ins), int64_t{28}))) &&
      (!(al_equal(al_nth(int64_t{4}, ins), int64_t{28}))));
  } else if (al_equal(xar_case_k, al_sym("otherwise"))) {
    return nullptr;
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_a64_local_defs(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    return xa_obj_fs_a64_local_defs(
      al_tail(xs),
      al_if((al_is_pair(ins) && al_eq(al_head(ins), al_sym("lbl"))), [&]() { return al_put(m, al_nth(int64_t{1}, ins), true); }, [&]() { return m; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_a64_ctl_target(auto ins) {
  if (!al_is_pair(ins)) {
    return nullptr;
  } else {
    const auto xar_case_k = al_head(ins);
    if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("bl"))) {
      return al_nth(int64_t{1}, ins);
    } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far"))) {
      return al_nth(int64_t{2}, ins);
    } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
      return al_nth(int64_t{3}, ins);
    } else if (al_equal(xar_case_k, al_sym("otherwise"))) {
      return nullptr;
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_a64_data_target(auto ins) {
  if (!al_is_pair(ins)) {
    return nullptr;
  } else {
    const auto xar_case_k = al_head(ins);
    if (al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("adrp-ldr-lbl"))) {
      return al_nth(int64_t{2}, ins);
    } else if (al_equal(xar_case_k, al_sym("otherwise"))) {
      return nullptr;
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_a64_csave_p(auto r) {
  return (al_is_int(r) &&
    (((r >= int64_t{19}) && (r <= int64_t{27})) || (r == int64_t{29}) || (r == int64_t{30})));
}

// local
[[nodiscard]] AlVal xa_obj_fs_a64_wr_reg(auto ins) {
  const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("adrp-ldr-lbl")) || al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("mov-sp")) || al_equal(xar_case_k, al_sym("add-sp")) || al_equal(xar_case_k, al_sym("sub-sp")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldar-x"))) {
    return al_nth(int64_t{1}, ins);
  } else if (al_equal(xar_case_k, al_sym("otherwise"))) {
    return int64_t{-1};
  } else {
    return nullptr;
  }
}

/// Split AArch64 helper body into layout-ordered blocks `(lbl . insts)`.
// local
[[nodiscard]] AlVal xa_obj_fs_a64_split_blks(auto xs, auto cur, auto insts, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(al_cons(al_cons(cur, al_reverse(insts)), acc));
  } else if (al_is_pair(al_head(xs)) && al_eq(al_head(al_head(xs)), al_sym("lbl"))) {
    return xa_obj_fs_a64_split_blks(
      al_tail(xs),
      al_nth(int64_t{1}, al_head(xs)),
      nullptr,
      al_cons(al_cons(cur, al_reverse(insts)), acc)
    );
  } else {
    return xa_obj_fs_a64_split_blks(al_tail(xs), cur, al_cons(al_head(xs), insts), acc);
  }
}

/// Parse contiguous AArch64 canonical prologue starting at `(stp-pre 29 30 31 -2) (mov-rr 29 31)` with NO interior labels.
/// Requires every prologue store strictly below saved `x29`/`x30` (`off <= -8`, `stp-off <= -16`) and disjoint from prior slots.
// local
[[nodiscard]] AlVal xa_obj_fs_a64_parse_prol_saves(auto xs, auto slot_m, auto s_offs) {
  if (al_is_null(xs)) {
    return al_list(slot_m, s_offs, nullptr);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if ((al_eq(op, al_sym("sub-i")) || al_eq(op, al_sym("sub-i12")) || al_eq(op, al_sym("sub-ext"))) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{31}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{31})) {
      return xa_obj_fs_a64_parse_prol_saves(al_tail(xs), slot_m, s_offs);
    } else if (al_eq(op, al_sym("stp-off")) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
      al_is_int(al_nth(int64_t{4}, ins)) &&
      al_truthy([&]() -> AlVal {
        const auto b0 = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
        return ((b0 <= int64_t{-16}) &&
          (!(al_truthy(xa_obj_fs_off_hits_slot_p(b0, s_offs)))) &&
          (!(al_truthy(xa_obj_fs_off_hits_slot_p(al_fx_add(b0, int64_t{8}), s_offs)))));
      }())) {
      const auto r1 = al_nth(int64_t{1}, ins);
      const auto r2 = al_nth(int64_t{2}, ins);
      const auto b0 = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
      const auto b1 = al_fx_add(b0, int64_t{8});
      const auto m1 = al_if(((r1 >= int64_t{19}) && (r1 <= int64_t{27})), [&]() { return al_put(slot_m, r1, b0); }, [&]() { return slot_m; });
      const auto m2 = al_if(((r2 >= int64_t{19}) && (r2 <= int64_t{27})), [&]() { return al_put(m1, r2, b1); }, [&]() { return m1; });
      return xa_obj_fs_a64_parse_prol_saves(al_tail(xs), m2, al_cons(b1, al_cons(b0, s_offs)));
    } else if ((al_eq(op, al_sym("stur-x")) || al_eq(op, al_sym("str-x"))) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      al_is_int(al_nth(int64_t{3}, ins)) &&
      (al_nth(int64_t{3}, ins) <= int64_t{-8}) &&
      (!(al_truthy(xa_obj_fs_off_hits_slot_p(al_nth(int64_t{3}, ins), s_offs))))) {
      const auto r1 = al_nth(int64_t{1}, ins);
      const auto off = al_nth(int64_t{3}, ins);
      return xa_obj_fs_a64_parse_prol_saves(
        al_tail(xs),
        al_if(((r1 >= int64_t{19}) && (r1 <= int64_t{27})), [&]() { return al_put(slot_m, r1, off); }, [&]() { return slot_m; }),
        al_cons(off, s_offs)
      );
    } else if (al_eq(op, al_sym("movz")) || al_eq(op, al_sym("movk")) || al_eq(op, al_sym("nop"))) {
      if (al_equal(al_nth(int64_t{1}, ins), int64_t{16})) {
        return xa_obj_fs_a64_parse_prol_saves(al_tail(xs), slot_m, s_offs);
      } else {
        return al_list(slot_m, s_offs, xs);
      }
    } else {
      return al_list(slot_m, s_offs, xs);
    }
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_a64_parse_prol(auto fr) {
  if (al_is_pair(fr) &&
    al_is_pair(al_tail(fr)) &&
    al_equal(al_head(fr), sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2})) &&
    al_equal(al_nth(int64_t{1}, fr), sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}))) {
    return xa_obj_fs_a64_parse_prol_saves(al_tail(al_tail(fr)), AlMap{}, nullptr);
  } else {
    return nullptr;
  }
}

/// Walk backwards from epilogue teardown; first-seen (last-before-ret) restore per reg is its final architectural value.
// local
[[nodiscard]] AlVal xa_obj_fs_a64_collect_restores(auto rev_prev, auto m) {
  if (al_is_null(rev_prev)) {
    return m;
  } else {
    const auto ins = al_head(rev_prev);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_eq(op, al_sym("ldp-off")) && al_equal(al_nth(int64_t{3}, ins), int64_t{29})) {
      const auto r1 = al_nth(int64_t{1}, ins);
      const auto r2 = al_nth(int64_t{2}, ins);
      const auto b0 = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
      const auto m1 = al_if(((r1 >= int64_t{19}) && (r1 <= int64_t{27}) && (!(al_has(m, r1)))), [&]() { return al_put(m, r1, b0); }, [&]() { return m; });
      const auto m2 = al_if(((r2 >= int64_t{19}) && (r2 <= int64_t{27}) && (!(al_has(m1, r2)))), [&]() { return al_put(m1, r2, al_fx_add(b0, int64_t{8})); }, [&]() { return m1; });
      return xa_obj_fs_a64_collect_restores(al_tail(rev_prev), m2);
    } else if ((al_eq(op, al_sym("ldur-x")) || al_eq(op, al_sym("ldr-x"))) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      (al_nth(int64_t{1}, ins) >= int64_t{19}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{27})) {
      const auto r = al_nth(int64_t{1}, ins);
      return xa_obj_fs_a64_collect_restores(
        al_tail(rev_prev),
        al_if(al_has(m, r), [&]() { return m; }, [&]() { return al_put(m, r, al_nth(int64_t{3}, ins)); })
      );
    } else {
      return m;
    }
  }
}

/// 2-state CFG frame proof for AArch64 helpers (`'pre` vs `'framed`, `bl` restricted to `need`, immutable saved slots, reachable-only emit).
// local
[[nodiscard]] AlVal xa_obj_fs_a64_blk_step(auto xs, auto st, auto slot_m, auto s_offs, auto code_ok, auto need, auto prev, auto succs) {
  if (al_is_null(xs)) {
    return al_list(true, st, slot_m, s_offs, succs);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_eq(st, al_sym("pre")) &&
      al_equal(ins, sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}))) {
      const auto pr = xa_obj_fs_a64_parse_prol(xs);
      if (al_is_null(pr)) {
        return al_list(nullptr, nullptr, nullptr, nullptr, nullptr);
      } else {
        return xa_obj_fs_a64_blk_step(
          al_nth(int64_t{2}, pr),
          al_sym("framed"),
          al_nth(int64_t{0}, pr),
          al_nth(int64_t{1}, pr),
          code_ok,
          need,
          nullptr,
          succs
        );
      }
    } else {
      const auto ctl = xa_obj_fs_a64_ctl_target(ins);
      const auto dat = xa_obj_fs_a64_data_target(ins);
      const auto wr1 = al_if(al_eq(op, al_sym("ldp-off")), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return xa_obj_fs_a64_wr_reg(ins); });
      const auto wr2 = al_if(al_eq(op, al_sym("ldp-off")), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return int64_t{-1}; });
      const auto is_b = al_eq(op, al_sym("b"));
      const auto is_bl = al_eq(op, al_sym("bl"));
      const auto is_tail = al_and(is_b, [&]() -> AlVal { return (al_is_str(ctl) && al_has(need, ctl)); });
      const auto is_exit = al_or(al_eq(op, al_sym("ret")), [&]() -> AlVal { return is_tail; });
      const auto is_cond = (al_eq(op, al_sym("bcond")) ||
        al_eq(op, al_sym("bcond-far")) ||
        al_eq(op, al_sym("cbz")) ||
        al_eq(op, al_sym("cbnz")) ||
        al_eq(op, al_sym("cbz-far")) ||
        al_eq(op, al_sym("cbnz-far")) ||
        al_eq(op, al_sym("tbz")) ||
        al_eq(op, al_sym("tbnz")) ||
        al_eq(op, al_sym("tbz-far")) ||
        al_eq(op, al_sym("tbnz-far")));
      const auto is_stp = al_eq(op, al_sym("stp-off"));
      const auto is_str = (al_eq(op, al_sym("stur-x")) ||
        al_eq(op, al_sym("str-x")) ||
        al_eq(op, al_sym("stur-w")) ||
        al_eq(op, al_sym("str-w")) ||
        al_eq(op, al_sym("stur-b")) ||
        al_eq(op, al_sym("str-b")));
      const auto bad_store = al_or(
        al_and(
          is_stp,
          [&]() -> AlVal {
            return al_or(
              (!(al_eq(st, al_sym("framed")))),
              [&]() -> AlVal {
                return al_or(
                  (!(al_equal(al_nth(int64_t{3}, ins), int64_t{29}))),
                  [&]() -> AlVal {
                    return al_or(
                      (!(al_is_int(al_nth(int64_t{4}, ins)))),
                      [&]() -> AlVal {
                        return al_or(
                          (al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8}) > int64_t{-16}),
                          [&]() -> AlVal {
                            return al_or(
                              xa_obj_fs_off_hits_slot_p(al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8}), s_offs),
                              [&]() -> AlVal {
                                return xa_obj_fs_off_hits_slot_p(
                                  al_fx_add(al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8}), int64_t{8}),
                                  s_offs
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
        ),
        [&]() -> AlVal {
          return al_and(
            is_str,
            [&]() -> AlVal {
              return al_or(
                (!(al_eq(st, al_sym("framed")))),
                [&]() -> AlVal {
                  return al_or(
                    (!(al_equal(al_nth(int64_t{2}, ins), int64_t{29}))),
                    [&]() -> AlVal {
                      return al_or(
                        (!(al_is_int(al_nth(int64_t{3}, ins)))),
                        [&]() -> AlVal {
                          return al_or(
                            (al_nth(int64_t{3}, ins) > int64_t{-8}),
                            [&]() -> AlVal {
                              return xa_obj_fs_off_hits_slot_p(al_nth(int64_t{3}, ins), s_offs);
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
      const auto is_epil_mov_sp = (al_eq(st, al_sym("framed")) &&
        al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29})) &&
        al_is_pair(al_tail(xs)) &&
        al_equal(al_head(al_tail(xs)), sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2})));
      const auto is_epil_ldp = al_and(
        al_eq(st, al_sym("framed")),
        [&]() -> AlVal {
          return al_and(
            al_equal(ins, sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2})),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(xs)),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto nx = al_head(al_tail(xs));
                    const auto nop = al_if(al_is_pair(nx), [&]() { return al_head(nx); }, [&]() { return nullptr; });
                    return (al_eq(nop, al_sym("ret")) ||
                      (al_eq(nop, al_sym("b")) &&
                        al_is_str(al_nth(int64_t{1}, nx)) &&
                        al_has(need, al_nth(int64_t{1}, nx))));
                  }();
                }
              );
            }
          );
        }
      );
      const auto epil_ok = [&]() -> AlVal {
        if ((!(al_eq(st, al_sym("framed")))) || (!al_truthy(is_exit))) {
          return true;
        } else {
          return al_and(
            al_is_pair(prev),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(prev)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_head(prev), sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2})),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(al_nth(int64_t{1}, prev), sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29})),
                        [&]() -> AlVal {
                          return xa_obj_fs_slots_match_p(
                            al_map_keys(slot_m),
                            slot_m,
                            xa_obj_fs_a64_collect_restores(al_tail(al_tail(prev)), AlMap{})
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
      }();
      const auto wr_ok = [&]() -> AlVal {
        if (al_eq(st, al_sym("pre"))) {
          return ((!(al_equal(wr1, int64_t{31}))) &&
            (!(al_equal(wr2, int64_t{31}))) &&
            (!al_truthy(xa_obj_fs_a64_csave_p(wr1))) &&
            (!al_truthy(xa_obj_fs_a64_csave_p(wr2))));
        } else {
          return al_and(
            al_or((!(al_equal(wr1, int64_t{31}))), [&]() -> AlVal { return is_epil_mov_sp; }),
            [&]() -> AlVal {
              return ((!(al_equal(wr2, int64_t{31}))) &&
                (!(al_equal(wr1, int64_t{29}))) &&
                (!(al_equal(wr1, int64_t{30}))) &&
                (!(al_equal(wr2, int64_t{29}))) &&
                (!(al_equal(wr2, int64_t{30}))) &&
                ((!al_truthy(xa_obj_fs_a64_csave_p(wr1))) || al_has(slot_m, wr1)) &&
                ((!al_truthy(xa_obj_fs_a64_csave_p(wr2))) || al_has(slot_m, wr2)));
            }
          );
        }
      }();
      const auto ok = al_and(
        xa_obj_fs_a64_inst_ok_p(ins),
        [&]() -> AlVal {
          return al_and(
            ((!al_truthy(is_bl)) || (al_is_str(ctl) && al_has(need, ctl))),
            [&]() -> AlVal {
              return al_and(
                al_or(
                  is_bl,
                  [&]() -> AlVal {
                    return (al_is_null(ctl) || (!al_is_str(ctl)) || al_has(code_ok, ctl));
                  }
                ),
                [&]() -> AlVal {
                  return al_and(
                    (al_is_null(dat) || (al_eq(op, al_sym("adr-ldr-x")) && al_equal(dat, "rt_val_t"))),
                    [&]() -> AlVal {
                      return al_and(
                        (al_eq(st, al_sym("framed")) ||
                          ((!al_truthy(is_bl)) &&
                            (!(al_eq(op, al_sym("stp-pre")))) &&
                            (!(al_eq(op, al_sym("ldp-post")))))),
                        [&]() -> AlVal {
                          return al_and(
                            al_or(
                              al_eq(st, al_sym("pre")),
                              [&]() -> AlVal {
                                return al_and(
                                  (!(al_eq(op, al_sym("stp-pre")))),
                                  [&]() -> AlVal {
                                    return al_or((!(al_eq(op, al_sym("ldp-post")))), [&]() -> AlVal { return is_epil_ldp; });
                                  }
                                );
                              }
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                (!al_truthy(bad_store)),
                                [&]() -> AlVal {
                                  return al_and(wr_ok, [&]() -> AlVal { return epil_ok; });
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
      if (!al_truthy(ok)) {
        return al_list(nullptr, nullptr, nullptr, nullptr, nullptr);
      } else if (al_truthy(is_exit)) {
        return al_list(true, st, slot_m, s_offs, succs);
      } else if (al_truthy(is_b) && (!al_is_null(ctl))) {
        return al_list(true, st, slot_m, s_offs, al_cons(al_list(ctl, st, slot_m, s_offs), succs));
      } else if (al_truthy(is_cond) && (!al_is_null(ctl))) {
        return xa_obj_fs_a64_blk_step(
          al_tail(xs),
          st,
          slot_m,
          s_offs,
          code_ok,
          need,
          al_cons(ins, prev),
          al_cons(al_list(ctl, st, slot_m, s_offs), succs)
        );
      } else {
        return xa_obj_fs_a64_blk_step(
          al_tail(xs),
          st,
          slot_m,
          s_offs,
          code_ok,
          need,
          al_cons(ins, prev),
          succs
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_a64_cfg_audit(auto wl, auto bmap, auto nmap, auto code_ok, auto need, auto seen) {
  if (al_is_null(wl)) {
    return seen;
  } else {
    const auto it = al_head(wl);
    const auto lbl = al_nth(int64_t{0}, it);
    const auto st = al_nth(int64_t{1}, it);
    const auto sm = al_nth(int64_t{2}, it);
    const auto so = al_nth(int64_t{3}, it);
    const auto prev = al_get(seen, lbl);
    if (!al_is_null(prev)) {
      if (al_eq(al_nth(int64_t{0}, prev), st) &&
        al_equal(al_nth(int64_t{1}, prev), sm) &&
        al_equal(al_nth(int64_t{2}, prev), so)) {
        return xa_obj_fs_a64_cfg_audit(al_tail(wl), bmap, nmap, code_ok, need, seen);
      } else {
        return nullptr;
      }
    } else if (!(al_has(bmap, lbl))) {
      return nullptr;
    } else {
      const auto ins = al_get(bmap, lbl);
      const auto r = xa_obj_fs_a64_blk_step(ins, st, sm, so, code_ok, need, nullptr, nullptr);
      if (al_is_null(al_head(r))) {
        return nullptr;
      } else {
        const auto ft_p = [&]() -> AlVal {
          const auto rv = al_reverse(ins);
          return al_or(
            al_is_null(rv),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto op = al_if(al_is_pair(al_head(rv)), [&]() { return al_head(al_head(rv)); }, [&]() { return nullptr; });
                return ((!(al_eq(op, al_sym("ret")))) && (!(al_eq(op, al_sym("b")))));
              }();
            }
          );
        }();
        const auto nxt = al_if(al_truthy(ft_p), [&]() { return al_get(nmap, lbl); }, [&]() { return nullptr; });
        const auto wl1 = al_if(al_is_null(nxt), [&]() { return al_tail(wl); }, [&]() { return al_cons(al_list(nxt, al_nth(int64_t{1}, r), al_nth(int64_t{2}, r), al_nth(int64_t{3}, r)), al_tail(wl)); });
        return xa_obj_fs_a64_cfg_audit(
          xa_append_fast(al_nth(int64_t{4}, r), wl1),
          bmap,
          nmap,
          code_ok,
          need,
          al_put(seen, lbl, al_list(st, sm, so))
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_a64_strip_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_tail(xs)) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_equal(al_head(xs), sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504})) &&
    al_equal(al_nth(int64_t{1}, xs), sexp(al_sym("cmp-sp"), int64_t{31}, int64_t{16})) &&
    al_equal(al_nth(int64_t{2}, xs), sexp(al_sym("bcond"), "ls", "rt_sb_stack_err"))) {
    return xa_obj_fs_a64_strip_loop(al_tail(al_tail(al_tail(xs))), acc);
  } else if (al_equal(al_head(xs), sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}))) {
    return xa_obj_fs_a64_strip_loop(al_tail(xs), acc);
  } else {
    return xa_obj_fs_a64_strip_loop(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_a64_strip_fn(auto ir, auto need) {
  if (al_is_null(ir) ||
    (!al_is_pair(al_head(ir))) ||
    (!(al_eq(al_head(al_head(ir)), al_sym("lbl"))))) {
    return nullptr;
  } else {
    const auto flbl = al_nth(int64_t{1}, al_head(ir));
    const auto body = xa_obj_fs_a64_strip_loop(al_tail(ir), nullptr);
    const auto code_ok = xa_obj_fs_a64_local_defs(ir, need);
    const auto blks = xa_obj_fs_a64_split_blks(body, flbl, nullptr, nullptr);
    const auto bmap = xa_be_x64_leaf_blk_map(blks, AlMap{});
    const auto nmap = xa_be_x64_leaf_next_map(blks, AlMap{});
    const auto seen = [&]() -> AlVal {
      if (al_is_null(body)) {
        return nullptr;
      } else {
        return xa_obj_fs_a64_cfg_audit(
          al_list(al_list(flbl, al_sym("pre"), AlMap{}, nullptr)),
          bmap,
          nmap,
          code_ok,
          need,
          AlMap{}
        );
      }
    }();
    if (al_is_null(seen)) {
      return nullptr;
    } else {
      return xa_obj_fs_keep_seen_blks(blks, seen, true, nullptr);
    }
  }
}

/// Emit one AArch64 freestanding export trampoline: single acquire load fast path + linearizable single-word LL/SC CAS slow path.
// local
[[nodiscard]] AlVal xa_obj_fs_a64_tramp(auto d, auto flbl, auto idx, auto fn_lbl_map, auto need) {
  const auto c_sym = xa_ffi_exp_c_sym(d);
  const auto params = xa_ffi_exp_params(d);
  const auto ret_ty = al_str(xa_ffi_exp_ret(d));
  const auto on_err = xa_ffi_exp_on_error(d);
  const auto untag0 = xa_be_a64_leaf_untag_clone_try(d, flbl, idx);
  const auto clone0 = al_if(al_is_null(untag0), [&]() { return xa_be_a64_leaf_clone_try(d, flbl, idx); }, [&]() { return untag0; });
  const auto untag_p = (!al_is_null(untag0));
  const auto cl_res = [&]() -> AlVal {
    if (!al_is_null(clone0)) {
      return al_cons(clone0, need);
    } else if (!(al_truthy(xa_obj_fs_call_sig_ok_p(params, ret_ty)))) {
      return nullptr;
    } else {
      const auto req_fx = (al_equal(ret_ty, "i64") || al_equal(ret_ty, "int"));
      const auto cl = xa_obj_fs_air_closure(al_list(al_cons(flbl, req_fx)), idx, fn_lbl_map, AlMap{});
      const auto rc = [&]() -> AlVal {
        if (al_equal(ret_ty, "i64") || al_equal(ret_ty, "int")) {
          return sexp(
            sexp(al_sym("sbfm"), int64_t{0}, int64_t{0}, int64_t{3}, int64_t{63}),
            sexp(al_sym("ret"))
          );
        } else if (al_equal(ret_ty, "bool")) {
          return sexp(
            sexp(al_sym("cmp-i"), int64_t{0}, int64_t{7}),
            sexp(al_sym("cset"), int64_t{0}, "ne"),
            sexp(al_sym("ret"))
          );
        } else {
          return sexp(sexp(al_sym("ret")));
        }
      }();
      if (al_is_null(cl)) {
        return nullptr;
      } else {
        return al_cons(xa_append_fast(
          al_list(
            sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
            al_list(al_sym("bl"), flbl),
            sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2})
          ),
          rc
        ), xa_obj_fs_merge_keys(al_map_keys(cl), need));
      }
    }
  }();
  if (al_is_null(cl_res)) {
    throw std::runtime_error(al_str(al_cat("--freestanding requires zero-GC pure-scalar exports (failed on ", c_sym, ")")));
  } else {
    const auto body = al_head(cl_res);
    const auto need1 = al_tail(cl_res);
    const auto l_slow = al_cat(".Lfs_a64_slow_", c_sym);
    const auto l_cas = al_cat(".Lfs_a64_cas_", c_sym);
    const auto l_tag = al_cat(".Lfs_a64_tag_", c_sym);
    const auto l_ovf = al_cat(".Lfs_a64_ovf_", c_sym);
    const auto l_ocas = al_cat(".Lfs_a64_ocas_", c_sym);
    const auto l_uninit = al_cat(".Lfs_a64_un_", c_sym);
    const auto l_sh = al_cat(".Lfs_a64_sh_", c_sym);
    const auto l_shw = al_cat(".Lfs_a64_shw_", c_sym);
    const auto l_retu = al_cat(".Lfs_a64_ru_", c_sym);
    const auto g0 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), c_sym));
      [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("adr-lbl"), int64_t{9}, "rt_lib_fs_guard"), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ldar-x"), int64_t{9}, int64_t{9}), _x_th_2);
      return al_cons(al_list(al_sym("cbnz"), int64_t{9}, l_slow), _x_th_3);
    }();
    const auto g1 = xa_be_a64_leaf_check_args(params, int64_t{0}, l_slow, g0);
    const auto g2 = al_if(al_truthy(untag_p), [&]() { return al_cons(al_list(al_sym("lbl"), l_tag), g1); }, [&]() { return xa_be_a64_leaf_tag_args(params, int64_t{0}, al_cons(al_list(al_sym("lbl"), l_tag), g1)); });
    const auto s0 = xa_be_a64_leaf_check_args(
      params,
      int64_t{0},
      l_ovf,
      al_list(al_list(al_sym("lbl"), l_slow))
    );
    const auto s1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("adr-lbl"), int64_t{9}, "rt_lib_fs_guard"), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("lbl"), l_cas), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ldaxr-x"), int64_t{10}, int64_t{9}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("cbz"), int64_t{10}, l_tag), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{2}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("bcond"), "ne", l_uninit), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{0}, int64_t{0}), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("stlxr-x"), int64_t{12}, int64_t{11}, int64_t{9}), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("cbnz"), int64_t{12}, l_cas), _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("b"), l_tag), _x_th_10);
      [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("lbl"), l_ovf), _x_th_11);
      [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("adr-lbl"), int64_t{9}, "rt_lib_fs_guard"), _x_th_12);
      [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("lbl"), l_ocas), _x_th_13);
      [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("ldaxr-x"), int64_t{10}, int64_t{9}), _x_th_14);
      [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{2}), _x_th_15);
      [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(al_sym("bcond"), "eq", l_retu), _x_th_16);
      [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(al_sym("cbnz"), int64_t{10}, l_uninit), _x_th_17);
      [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{2}, int64_t{0}), _x_th_18);
      [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("stlxr-x"), int64_t{12}, int64_t{11}, int64_t{9}), _x_th_19);
      [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(al_sym("cbnz"), int64_t{12}, l_ocas), _x_th_20);
      [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(al_sym("b"), l_retu), _x_th_21);
      [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(al_sym("lbl"), l_uninit), _x_th_22);
      [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{1}), _x_th_23);
      [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(al_sym("bcond"), "ne", l_sh), _x_th_24);
      [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{4}, int64_t{0}), _x_th_25);
      [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("stlxr-x"), int64_t{12}, int64_t{11}, int64_t{9}), _x_th_26);
      [[maybe_unused]] const auto _x_th_28 = al_cons(al_list(al_sym("cbnz"), int64_t{12}, l_slow), _x_th_27);
      [[maybe_unused]] const auto _x_th_29 = al_cons(al_list(al_sym("b"), l_retu), _x_th_28);
      [[maybe_unused]] const auto _x_th_30 = al_cons(al_list(al_sym("lbl"), l_sh), _x_th_29);
      [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{3}), _x_th_30);
      [[maybe_unused]] const auto _x_th_32 = al_cons(al_list(al_sym("bcond"), "eq", l_shw), _x_th_31);
      [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{5}), _x_th_32);
      [[maybe_unused]] const auto _x_th_34 = al_cons(al_list(al_sym("bcond"), "ne", l_retu), _x_th_33);
      [[maybe_unused]] const auto _x_th_35 = al_cons(al_list(al_sym("lbl"), l_shw), _x_th_34);
      [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{6}, int64_t{0}), _x_th_35);
      [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("stlxr-x"), int64_t{12}, int64_t{11}, int64_t{9}), _x_th_36);
      [[maybe_unused]] const auto _x_th_38 = al_cons(al_list(al_sym("cbnz"), int64_t{12}, l_slow), _x_th_37);
      [[maybe_unused]] const auto _x_th_39 = al_cons(al_list(al_sym("lbl"), l_retu), _x_th_38);
      return xa_obj_fs_a64_ret_err(ret_ty, on_err, _x_th_39);
    }();
    return al_cons(xa_rev_prepend(g2, xa_append_fast(body, al_reverse(s1))), need1);
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_a64_emit_helpers(auto u_irs, auto need, auto acc) {
  if (al_is_null(u_irs)) {
    return xa_obj_flatten_irs_rev(al_reverse(acc), nullptr);
  } else {
    const auto ir = al_head(u_irs);
    const auto lbl = al_if((al_is_pair(ir) && al_is_pair(al_head(ir)) && al_eq(al_head(al_head(ir)), al_sym("lbl"))), [&]() { return al_nth(int64_t{1}, al_head(ir)); }, [&]() { return nullptr; });
    if (al_is_str(lbl) && al_has(need, lbl)) {
      const auto st = xa_obj_fs_a64_strip_fn(ir, need);
      if (al_is_null(st)) {
        throw std::runtime_error(al_str(al_cat("--freestanding rejected non-freestanding AArch64 helper ", lbl)));
      } else {
        return xa_obj_fs_a64_emit_helpers(al_tail(u_irs), need, al_cons(st, acc));
      }
    } else {
      return xa_obj_fs_a64_emit_helpers(al_tail(u_irs), need, acc);
    }
  }
}

// local
[[nodiscard]] AlVal xa_obj_fs_a64_tramps_loop(auto exps, auto fn_lbl_map, auto idx, auto need, auto acc) {
  if (al_is_null(exps)) {
    return al_cons(xa_obj_flatten_irs_rev(al_reverse(acc), nullptr), need);
  } else {
    const auto d = al_head(exps);
    const auto flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(d), fn_lbl_map);
    const auto r = xa_obj_fs_a64_tramp(d, flbl, idx, fn_lbl_map, need);
    return xa_obj_fs_a64_tramps_loop(
      al_tail(exps),
      fn_lbl_map,
      idx,
      al_tail(r),
      al_cons(al_head(r), acc)
    );
  }
}

/// Collect any control/data label referenced in AArch64 freestanding IR that is missing from `def-m`.
// local
[[nodiscard]] AlVal xa_obj_fs_a64_ext_refs(auto insts, auto def_m, auto acc) {
  if (al_is_null(insts)) {
    return acc;
  } else {
    const auto ins = al_head(insts);
    const auto c = xa_obj_fs_a64_ctl_target(ins);
    const auto d = xa_obj_fs_a64_data_target(ins);
    const auto lbl = al_if(al_is_str(c), [&]() { return c; }, [&]() { return d; });
    return xa_obj_fs_a64_ext_refs(
      al_tail(insts),
      def_m,
      al_if((al_is_str(lbl) && al_is_null(al_get(def_m, lbl))), [&]() { return al_cons(lbl, acc); }, [&]() { return acc; })
    );
  }
}

/// Build freestanding zero-GC, zero-libc, `0`-undefined-symbol AArch64 IR payload for `xa-obj-a64-build-bundle`.
[[nodiscard]] AlVal xa_obj_build_a64_freestanding_ir(auto lmod1, auto cmod0, auto top_fn, auto exps, auto exts, auto cbs, auto lib_pfx, auto fn_lbl_map, auto u_irs) {
  [[maybe_unused]] const auto _v = xa_obj_fs_validate(lmod1, cmod0, top_fn, exps, exts, cbs);
  const auto idx = xa_be_a64_leaf_index(xa_air_mod_funcs(lmod1), u_irs, AlMap{});
  const auto tr = xa_obj_fs_a64_tramps_loop(exps, fn_lbl_map, idx, AlMap{}, nullptr);
  const auto help_ir = xa_obj_fs_a64_emit_helpers(u_irs, al_tail(tr), nullptr);
  const auto code_all = xa_append_fast(xa_obj_fs_a64_lifecycle(lib_pfx), xa_append_fast(al_head(tr), help_ir));
  const auto data_all = xa_be_a64_x86data_to_a64_loop(xa_obj_fs_data_x64(), nullptr);
  const auto def_m = xa_obj_fs_a64_local_defs(data_all, xa_obj_fs_a64_local_defs(code_all, AlMap{}));
  const auto ext_syms = xa_obj_fs_a64_ext_refs(code_all, def_m, nullptr);
  [[maybe_unused]] const auto _z = [&]() -> AlVal {
    if (al_is_null(ext_syms)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("--freestanding internal error: unresolved AArch64 external symbols: ", al_str(ext_syms))));
    }
  }();
  const auto gdefs = xa_append_fast(
    xa_obj_life_names_opt(lib_pfx, nullptr),
    xa_obj_export_c_syms(exps, nullptr)
  );
  return al_list(code_all, data_all, int64_t{0}, gdefs, nullptr, xa_cmod_xcmdbg(cmod0));
}

