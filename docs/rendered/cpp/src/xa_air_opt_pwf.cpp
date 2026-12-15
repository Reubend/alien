// [Alien pure view (cpp) | 254 fns, 0 structs | 0 effectful]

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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_air_pwf_sw_ops(auto ops, auto k, auto blkidx, auto acc);
[[nodiscard]] AlVal xa_air_pwf_irr_insts(auto insts, auto i, auto n, auto blkidx, auto irr);
[[nodiscard]] AlVal xa_air_pwf_kill(auto st, auto k);
[[nodiscard]] AlVal xa_air_pwf_ekey(auto p, auto arm);
[[nodiscard]] AlVal xa_air_pwf_new_flag(auto b, auto j, auto mode, auto es, auto sts, auto fl);
[[nodiscard]] AlVal xa_air_pwf_outer_keys(auto ks, auto b, auto dom, auto acc);
[[nodiscard]] AlVal xa_air_pwf_def_insts(auto insts, auto i, auto b, auto m);
[[nodiscard]] AlVal xa_air_pwf_succ_add(auto es, auto tg, auto m);
[[nodiscard]] AlVal xa_air_pwf_versioned_p(auto blk, auto es, auto blocks);
[[nodiscard]] AlVal xa_air_pwf_carry_attrs(auto recs, auto attrs);
[[nodiscard]] AlVal xa_air_pwf_flag_params(auto recs, auto acc);
[[nodiscard]] AlVal xa_air_pwf_sanitize_args(auto args, auto names, auto acc);
[[nodiscard]] AlVal xa_air_pwf_any_elim_p(auto decs);
[[nodiscard]] AlVal xa_air_pwf_entry_loop_p(auto blocks, auto b, auto nb, auto ename);
[[nodiscard]] AlVal xa_air_pwf_names_blk_p(auto ops, auto bname);
[[nodiscard]] AlVal xa_air_pwf_carry_names(auto attrs, auto acc);
[[nodiscard]] AlVal xa_air_pwf_carry_idx(auto params, auto j, auto names, auto acc);
[[nodiscard]] AlVal xa_air_sbf_vars(auto stk, auto acc);
[[nodiscard]] AlVal xa_air_pwf_memo_group(auto os, auto acc);
[[nodiscard]] AlVal xa_air_pwf_memo_pairs_ok_p(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto hn, int64_t k, int64_t pr, auto m, auto rn);
[[nodiscard]] AlVal xa_air_pwf_memo_pairs_ops_p(auto ops, auto hn, int64_t k, int64_t pr, auto m, auto rn);
[[nodiscard]] int64_t xa_air_pwf_memo_test_pos(int64_t x, int64_t w, auto kp, auto m, auto ps, std::vector<AlVal> blocks, auto blkidx, auto unsafe);
[[nodiscard]] AlVal xa_air_pwf_memo_eq7_p(auto os, auto wn, auto cn, std::vector<AlVal> insts, int64_t x);
[[nodiscard]] int64_t xa_air_pwf_memo_arms(auto tr, auto fr, auto kp, auto m, auto ps, int64_t x, std::vector<AlVal> blocks, auto blkidx, auto unsafe);
[[nodiscard]] AlVal xa_air_pwf_memo_join_p(auto tterm, auto r, auto fr, int64_t fi, auto kp, auto m, int64_t x, std::vector<AlVal> blocks);
[[nodiscard]] AlVal xa_air_pwf_memo_same_args(auto xs, auto ys, int64_t q, int64_t k, auto m, auto r);
[[nodiscard]] AlVal xa_air_opt_l_dp_loop_srng_rec(auto from_b, auto tid, auto cfg, auto srng, auto cmp_m, int64_t depth);
[[nodiscard]] AlVal xa_air_opt_kd_apply_one(auto fn, auto kd_ctx);
[[nodiscard]] AlVal xa_air_ipa_lsub_fp(auto fns, auto pris, auto cands, auto rel_m, int64_t rnd);
[[nodiscard]] AlVal xa_air_ipa_lsub_round(auto fns, auto pris, auto cands, auto rel_m, auto nrel, auto chg);
[[nodiscard]] AlVal xa_air_ipa_lsub_rpo(auto fn, auto rpo, auto pi, auto pred_cnt, auto cands, auto rel_m, auto ex_m, auto nrel, auto chg);
[[nodiscard]] AlVal xa_air_ipa_lsub_preds(auto blks, int64_t b, int64_t nb, auto bn, auto acc);

/// Container kind of an inline FBIP slow-path routine (the cold callee of a fused update site), else nil.
[[nodiscard]] AlVal xa_air_pwf_rt_kind(auto rtn) {
  if (!al_is_str(rtn)) {
    return nullptr;
  } else if (al_equal(rtn, "rt_fbip_i64_vec_set")) {
    return al_sym("i64");
  } else if (al_equal(rtn, "rt_fbip_f64_vec_set")) {
    return al_sym("f64");
  } else if (al_equal(rtn, "rt_fbip_i32_vec_set")) {
    return al_sym("i32");
  } else if (al_equal(rtn, "rt_fbip_f32_vec_set")) {
    return al_sym("f32");
  } else if (al_equal(rtn, "rt_fbip_u8_vec_set") ||
    al_equal(rtn, "rt_fbip_u8_vec_set_u16") ||
    al_equal(rtn, "rt_fbip_u8_vec_set_u32") ||
    al_equal(rtn, "rt_fbip_u8_vec_set_u56")) {
    return al_sym("u8");
  } else if (al_string_eq_at(rtn, int64_t{0}, "rt_fbip_strbuf_push_")) {
    return al_sym("strbuf");
  } else {
    return nullptr;
  }
}

/// Header subtag (`header & 248`) of a container kind.
[[nodiscard]] AlVal xa_air_pwf_subtag(auto k) {
  if (al_eq(k, al_sym("f64"))) {
    return int64_t{56};
  } else if (al_eq(k, al_sym("f32"))) {
    return int64_t{88};
  } else if (al_eq(k, al_sym("i64"))) {
    return int64_t{136};
  } else if (al_eq(k, al_sym("i32"))) {
    return int64_t{184};
  } else if (al_eq(k, al_sym("u8"))) {
    return int64_t{248};
  } else if (al_eq(k, al_sym("strbuf"))) {
    return int64_t{208};
  } else {
    return int64_t{-1};
  }
}

/// Opcode string of an instruction (ops may be strings or symbols).
[[nodiscard]] AlVal xa_air_pwf_op(auto ins) {
  const auto o = xa_air_inst_op(ins);
  if (al_is_str(o)) {
    return o;
  } else {
    return al_str(o);
  }
}

/// Single destination name of an instruction, else nil.
[[nodiscard]] AlVal xa_air_pwf_dst(auto ins) {
  const auto ds = xa_air_inst_dsts(ins);
  if (al_is_pair(ds) && al_is_null(al_tail(ds))) {
    return xa_air_v_dst_name(al_head(ds));
  } else {
    return nullptr;
  }
}

/// SSA name of a `var` operand, else nil.
[[nodiscard]] AlVal xa_air_pwf_var(auto op) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    return xa_air_v_op_arg1(op);
  } else {
    return nullptr;
  }
}

/// Strictly read-only pure/load op allowlist for `ro-fns` (zero stores, atomics, calls, allocs, or TC writes).
[[nodiscard]] AlVal xa_air_pwf_ro_op_p(auto op) {
  return al_or(
    al_equal(op, "h.const"),
    [&]() -> AlVal {
      return al_or(
        al_equal(op, "h.refine"),
        [&]() -> AlVal {
          return al_or(
            al_equal(op, "l.add"),
            [&]() -> AlVal {
              return al_or(
                al_equal(op, "l.sub"),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(op, "l.mul"),
                    [&]() -> AlVal {
                      return al_or(
                        al_equal(op, "l.and"),
                        [&]() -> AlVal {
                          return al_or(
                            al_equal(op, "l.or"),
                            [&]() -> AlVal {
                              return al_or(
                                al_equal(op, "l.xor"),
                                [&]() -> AlVal {
                                  return al_or(
                                    al_equal(op, "l.shl"),
                                    [&]() -> AlVal {
                                      return al_or(
                                        al_equal(op, "l.shr"),
                                        [&]() -> AlVal {
                                          return al_or(
                                            al_equal(op, "l.sar"),
                                            [&]() -> AlVal {
                                              return al_or(
                                                al_equal(op, "l.neg"),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    al_equal(op, "l.not"),
                                                    [&]() -> AlVal {
                                                      return al_or(
                                                        al_equal(op, "l.add.ovf"),
                                                        [&]() -> AlVal {
                                                          return al_or(
                                                            al_equal(op, "l.sub.ovf"),
                                                            [&]() -> AlVal {
                                                              return al_or(
                                                                al_equal(op, "l.mul.ovf"),
                                                                [&]() -> AlVal {
                                                                  return al_or(
                                                                    al_equal(op, "l.add.c"),
                                                                    [&]() -> AlVal {
                                                                      return al_or(
                                                                        al_equal(op, "l.sub.c"),
                                                                        [&]() -> AlVal {
                                                                          return al_or(
                                                                            al_equal(op, "l.mulh"),
                                                                            [&]() -> AlVal {
                                                                              return al_or(
                                                                                al_equal(op, "l.umulh"),
                                                                                [&]() -> AlVal {
                                                                                  return al_or(
                                                                                    al_equal(op, "l.sdiv"),
                                                                                    [&]() -> AlVal {
                                                                                      return al_or(
                                                                                        al_equal(op, "l.srem"),
                                                                                        [&]() -> AlVal {
                                                                                          return al_or(
                                                                                            al_equal(op, "l.udiv"),
                                                                                            [&]() -> AlVal {
                                                                                              return al_or(
                                                                                                al_equal(op, "l.urem"),
                                                                                                [&]() -> AlVal {
                                                                                                  return al_or(
                                                                                                    al_equal(op, "l.eq"),
                                                                                                    [&]() -> AlVal {
                                                                                                      return al_or(
                                                                                                        al_equal(op, "l.ne"),
                                                                                                        [&]() -> AlVal {
                                                                                                          return al_or(
                                                                                                            al_equal(op, "l.lt"),
                                                                                                            [&]() -> AlVal {
                                                                                                              return al_or(
                                                                                                                al_equal(op, "l.le"),
                                                                                                                [&]() -> AlVal {
                                                                                                                  return al_or(
                                                                                                                    al_equal(op, "l.gt"),
                                                                                                                    [&]() -> AlVal {
                                                                                                                      return al_or(
                                                                                                                        al_equal(op, "l.ge"),
                                                                                                                        [&]() -> AlVal {
                                                                                                                          return al_or(
                                                                                                                            al_equal(op, "l.ult"),
                                                                                                                            [&]() -> AlVal {
                                                                                                                              return al_or(
                                                                                                                                al_equal(op, "l.ule"),
                                                                                                                                [&]() -> AlVal {
                                                                                                                                  return al_or(
                                                                                                                                    al_equal(op, "l.ugt"),
                                                                                                                                    [&]() -> AlVal {
                                                                                                                                      return al_or(
                                                                                                                                        al_equal(op, "l.uge"),
                                                                                                                                        [&]() -> AlVal {
                                                                                                                                          return al_or(
                                                                                                                                            al_equal(op, "l.select"),
                                                                                                                                            [&]() -> AlVal {
                                                                                                                                              return al_or(
                                                                                                                                                al_equal(op, "l.copy"),
                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                  return al_or(
                                                                                                                                                    al_equal(op, "l.load"),
                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                      return al_or(
                                                                                                                                                        al_equal(op, "l.loadx"),
                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                          return al_or(
                                                                                                                                                            al_equal(op, "l.load.imm"),
                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                              return al_or(
                                                                                                                                                                al_equal(op, "l.tc.load"),
                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                  return al_or(
                                                                                                                                                                    al_equal(op, "l.cpu.has"),
                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                      return al_or(
                                                                                                                                                                        al_equal(op, "l.fix.word"),
                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                          return al_or(
                                                                                                                                                                            al_equal(op, "l.val.bits"),
                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                              return al_or(
                                                                                                                                                                                al_equal(op, "l.tag"),
                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                  return al_or(
                                                                                                                                                                                    al_equal(op, "l.untag"),
                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                      return al_or(
                                                                                                                                                                                        al_equal(op, "l.i64.to.ptr"),
                                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                                          return al_or(
                                                                                                                                                                                            al_equal(op, "l.ptr.to.i64"),
                                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                                              return al_or(
                                                                                                                                                                                                al_equal(op, "l.ptr.add"),
                                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                                  return al_or(
                                                                                                                                                                                                    al_equal(op, "l.trunc"),
                                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                                      return al_or(
                                                                                                                                                                                                        al_equal(op, "l.zext"),
                                                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                                                          return al_or(
                                                                                                                                                                                                            al_equal(op, "l.sext"),
                                                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                                                              return al_or(
                                                                                                                                                                                                                al_equal(op, "l.fadd"),
                                                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                                                  return al_or(
                                                                                                                                                                                                                    al_equal(op, "l.fsub"),
                                                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                                                      return al_or(
                                                                                                                                                                                                                        al_equal(op, "l.fmul"),
                                                                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                                                                          return al_or(
                                                                                                                                                                                                                            al_equal(op, "l.fdiv"),
                                                                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                                                                              return al_or(
                                                                                                                                                                                                                                al_equal(op, "l.fsqrt"),
                                                                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                                                                  return al_or(
                                                                                                                                                                                                                                    al_equal(op, "l.ffloor"),
                                                                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                                                                      return al_or(
                                                                                                                                                                                                                                        al_equal(op, "l.fceil"),
                                                                                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                                                                                          return al_or(
                                                                                                                                                                                                                                            al_equal(op, "l.ftrunc"),
                                                                                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                                                                                              return al_or(
                                                                                                                                                                                                                                                al_equal(op, "l.fma"),
                                                                                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                                                                                  return al_or(
                                                                                                                                                                                                                                                    al_equal(op, "l.fmsub"),
                                                                                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                                                                                      return al_or(
                                                                                                                                                                                                                                                        al_equal(op, "l.fmin"),
                                                                                                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                                                                                                          return al_or(
                                                                                                                                                                                                                                                            al_equal(op, "l.fmax"),
                                                                                                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                                                                                                              return al_or(
                                                                                                                                                                                                                                                                al_equal(op, "l.fcmp"),
                                                                                                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                                                                                                  return al_or(
                                                                                                                                                                                                                                                                    al_equal(op, "l.cvt.i64.f64"),
                                                                                                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                                                                                                      return al_or(
                                                                                                                                                                                                                                                                        al_equal(op, "l.cvt.f64.i64"),
                                                                                                                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                                                                                                                          return al_or(
                                                                                                                                                                                                                                                                            al_equal(op, "l.cvt.f32.f64"),
                                                                                                                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                                                                                                                              return al_or(
                                                                                                                                                                                                                                                                                al_equal(op, "l.cvt.f64.f32"),
                                                                                                                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                                                                                                                  return al_or(
                                                                                                                                                                                                                                                                                    al_equal(op, "l.bitcast"),
                                                                                                                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                                                                                                                      return al_or(
                                                                                                                                                                                                                                                                                        al_equal(op, "l.bits.f64"),
                                                                                                                                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                                                                                                                                          return al_or(
                                                                                                                                                                                                                                                                                            al_equal(op, "l.f64.bits"),
                                                                                                                                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                                                                                                                                              return al_or(
                                                                                                                                                                                                                                                                                                al_equal(op, "l.clz"),
                                                                                                                                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                                                                                                                                  return al_or(
                                                                                                                                                                                                                                                                                                    al_equal(op, "l.ctz"),
                                                                                                                                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                                                                                                                                      return al_or(
                                                                                                                                                                                                                                                                                                        al_equal(op, "l.popcnt"),
                                                                                                                                                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                                                                                                                                                          return al_or(
                                                                                                                                                                                                                                                                                                            al_equal(op, "l.bswap"),
                                                                                                                                                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                                                                                                                                                              return al_or(
                                                                                                                                                                                                                                                                                                                al_equal(op, "l.rotr32"),
                                                                                                                                                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                                                                                                                                                  return al_or(
                                                                                                                                                                                                                                                                                                                    al_equal(op, "l.nop"),
                                                                                                                                                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                                                                                                                                                      return ((al_len(op) >= int64_t{2}) &&
                                                                                                                                                                                                                                                                                                                        al_string_eq_at(op, int64_t{0}, "v.") &&
                                                                                                                                                                                                                                                                                                                        (al_equal(op, "v.load") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.add") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.sub") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.mul") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.div") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.sqrt") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.min") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.max") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.or") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.and") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.xor") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.fma") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.sdot") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.f16.widen") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.f16.narrow") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.broadcast") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.pack") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.packh") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.cmpeq") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.cmpgt") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.movemask") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.reduce") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.widen") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.extract") ||
                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.zeroupper")));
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

/// Instructions that leave every proof intact: pure value computation, loads (including thread-context reads),
/// plain stores and the inline ownership probes. Nothing here calls, allocates, reaches a GC safepoint, changes the
/// thread context or an arena, or returns abnormally except by a noreturn trap.
[[nodiscard]] AlVal xa_air_pwf_safe_op_p(auto op) {
  return al_or(
    xa_air_pwf_ro_op_p(op),
    [&]() -> AlVal {
      return (al_equal(op, "l.store") || al_equal(op, "l.storex") || al_equal(op, "v.store"));
    }
  );
}

/// True when instruction `ins` keeps every proof: an allowlisted op, or one of the inline TC-window probes.
[[nodiscard]] AlVal xa_air_pwf_safe_inst_p(auto ins) {
  const auto op = xa_air_pwf_op(ins);
  if (al_equal(op, "call.rt")) {
    const auto rtn = xa_air_v_callee_name(xa_air_inst_args(ins));
    const auto na = xa_list_len(xa_air_inst_args(ins));
    return (((na == int64_t{1}) && al_equal(rtn, "rt_w1d_hash_seed")) ||
      ((na == int64_t{2}) &&
        (al_equal(rtn, "rt_w1d_vec_writable") ||
          al_equal(rtn, "rt_w1d_in_nursery") ||
          al_equal(rtn, "rt_b_i64_vec_len") ||
          al_equal(rtn, "rt_b_i32_vec_len") ||
          al_equal(rtn, "rt_b_f64_vec_len") ||
          al_equal(rtn, "rt_b_f32_vec_len") ||
          al_equal(rtn, "rt_b_u8_vec_len"))) ||
      ((na == int64_t{3}) &&
        (al_equal(rtn, "rt_b_i32_vec_ref") || al_equal(rtn, "rt_b_u8_vec_ref"))));
  } else {
    return xa_air_pwf_safe_op_p(op);
  }
}

/// Count every `var` use in an operand worklist `stk` into map `m` (nested block-reference arguments, switch arms
/// and any other list form included, so a count is never low).
[[nodiscard]] AlVal xa_air_pwf_use_stk(auto stk, auto m) {
  if (al_is_null(stk)) {
    return m;
  } else {
    const auto o = al_head(stk);
    if (!al_is_pair(o)) {
      return xa_air_pwf_use_stk(al_tail(stk), m);
    } else if (al_eq(al_head(o), al_sym("var")) && al_is_pair(al_tail(o))) {
      return xa_air_pwf_use_stk(al_tail(stk), xa_obj_wasm_pp_inc(m, al_nth(int64_t{1}, o)));
    } else {
      return xa_air_pwf_use_stk(xa_append_fast(o, al_tail(stk)), m);
    }
  }
}

/// Use counts of the instructions `i..n-1` of one block into map `m`.
[[nodiscard]] AlVal xa_air_pwf_use_insts(auto insts, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_air_pwf_use_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_pwf_use_stk(xa_air_inst_args(xa_air_v_inst_at(insts, i)), m)
    );
  }
}

/// Use counts (instruction and terminator operands) of the blocks `b..nb-1` into map `m`.
[[nodiscard]] AlVal xa_air_pwf_uses(auto blocks, auto b, auto nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto m1 = xa_air_pwf_use_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), m);
    const auto term = xa_air_blk_term(blk);
    return xa_air_pwf_uses(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_if(al_is_null(term), [&]() { return m1; }, [&]() { return xa_air_pwf_use_stk(xa_air_term_args(term), m1); })
    );
  }
}

/// Map every instruction destination of the blocks `b..nb-1` to `(block-index . instruction)`.
[[nodiscard]] AlVal xa_air_pwf_defs(auto blocks, auto b, auto nb, auto insts, auto i, auto m) {
  if (i < xa_air_v_ninsts(insts)) {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto d = xa_air_pwf_dst(ins);
    return xa_air_pwf_defs(
      blocks,
      b,
      nb,
      insts,
      al_fx_add(i, int64_t{1}),
      al_if(al_is_null(d), [&]() { return m; }, [&]() { return al_put(m, d, al_cons(al_fx_sub(b, int64_t{1}), ins)); })
    );
  } else if (b >= nb) {
    return m;
  } else {
    return xa_air_pwf_defs(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_blk_insts(al_vec_ref(blocks, b)),
      int64_t{0},
      m
    );
  }
}

/// Defining instruction of the SSA name in operand `op` when its opcode is `want`, else nil.
[[nodiscard]] AlVal xa_air_pwf_def_of(auto op, auto want, auto defs) {
  const auto n = xa_air_pwf_var(op);
  const auto d = al_if(al_is_null(n), [&]() { return nullptr; }, [&]() { return al_get(defs, n); });
  if (al_is_pair(d) && al_equal(xa_air_pwf_op(al_tail(d)), want)) {
    return al_tail(d);
  } else {
    return nullptr;
  }
}

/// Record every `blk-ref` target named anywhere in operand worklist `stk` as irregular (reached by a transfer this
/// pass does not model, so it never carries a proof).
[[nodiscard]] AlVal xa_air_pwf_irr_stk(auto stk, auto blkidx, auto m) {
  if (al_is_null(stk)) {
    return m;
  } else {
    const auto o = al_head(stk);
    if (!al_is_pair(o)) {
      return xa_air_pwf_irr_stk(al_tail(stk), blkidx, m);
    } else if (al_eq(al_head(o), al_sym("blk-ref"))) {
      const auto t0 = al_get(blkidx, xa_air_v_op_arg1(o));
      return xa_air_pwf_irr_stk(
        al_cons(al_nth(int64_t{2}, o), al_tail(stk)),
        blkidx,
        al_if(al_is_null(t0), [&]() { return m; }, [&]() { return al_put(m, t0, true); })
      );
    } else {
      return xa_air_pwf_irr_stk(xa_append_fast(o, al_tail(stk)), blkidx, m);
    }
  }
}

/// Regular `jump`/`br` edges of block `b` as `(target-index arm args)` (arm 0 = jump, 1/2 = br true/false), or nil.
[[nodiscard]] AlVal xa_air_pwf_edges(auto term, [[maybe_unused]] auto b, auto blkidx) {
  const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  if (al_equal(top, "jump") &&
    al_is_pair(targs) &&
    al_is_null(al_tail(targs)) &&
    al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("blk-ref"))) {
    return al_list(
      al_list(
        al_get(blkidx, xa_air_v_op_arg1(al_head(targs))),
        int64_t{0},
        xa_air_v_op_arg2(al_head(targs))
      )
    );
  } else if (al_equal(top, "br") &&
    (xa_list_len(targs) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, targs)), al_sym("blk-ref")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, targs)), al_sym("blk-ref"))) {
    return al_list(
      al_list(
        al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, targs))),
        int64_t{1},
        xa_air_v_op_arg2(al_nth(int64_t{1}, targs))
      ),
      al_list(
        al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{2}, targs))),
        int64_t{2},
        xa_air_v_op_arg2(al_nth(int64_t{2}, targs))
      )
    );
  } else {
    return nullptr;
  }
}

/// Add the regular in-edges of block `b` (`edges`) to predecessor map `pm` (target -> list of `(pred arm args)`).
[[nodiscard]] AlVal xa_air_pwf_add_preds(auto edges, auto b, auto pm) {
  if (al_is_null(edges)) {
    return pm;
  } else {
    const auto e = al_head(edges);
    const auto tg = al_nth(int64_t{0}, e);
    const auto old = al_get(pm, tg);
    return xa_air_pwf_add_preds(
      al_tail(edges),
      b,
      al_if(al_is_null(tg), [&]() { return pm; }, [&]() { return al_put(pm, tg, al_cons(al_list(b, al_nth(int64_t{1}, e), al_nth(int64_t{2}, e)), al_if(al_is_null(old), [&]() { return nullptr; }, [&]() { return old; }))); })
    );
  }
}

/// Edges of a `switch` terminator `term` as `(target-index arm args)`, one per `sw-arm` and one for the default in
/// operand order (arms 3, 4, ..., so a switch edge is never a site's in-place arm 1), or nil when an operand after the
/// scrutinee is not a `sw-arm` or `blk-ref` of a known block.
[[nodiscard]] AlVal xa_air_pwf_sw_edges(auto term, auto blkidx) {
  if ((!al_is_null(term)) &&
    al_equal(al_str(xa_air_term_op(term)), "switch") &&
    al_is_pair(xa_air_term_args(term))) {
    return xa_air_pwf_sw_ops(al_tail(xa_air_term_args(term)), int64_t{3}, blkidx, nullptr);
  } else {
    return nullptr;
  }
}

/// Switch edges of the target operands `ops`, numbered from arm `k` (see xa-air-pwf-sw-edges).
[[nodiscard]] AlVal xa_air_pwf_sw_ops(auto ops, auto k, auto blkidx, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto o = al_head(ops);
    const auto r = [&]() -> AlVal {
      if (!al_is_pair(o)) {
        return nullptr;
      } else if (al_eq(xa_air_v_op_tag(o), al_sym("blk-ref"))) {
        return o;
      } else if (al_eq(xa_air_v_op_tag(o), al_sym("sw-arm")) &&
        al_is_pair(al_tail(o)) &&
        al_is_pair(al_tail(al_tail(o))) &&
        al_is_pair(al_nth(int64_t{2}, o)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, o)), al_sym("blk-ref"))) {
        return al_nth(int64_t{2}, o);
      } else {
        return nullptr;
      }
    }();
    const auto tg = al_if(al_is_null(r), [&]() { return nullptr; }, [&]() { return al_get(blkidx, xa_air_v_op_arg1(r)); });
    if (al_is_null(tg)) {
      return nullptr;
    } else {
      return xa_air_pwf_sw_ops(
        al_tail(ops),
        al_fx_add(k, int64_t{1}),
        blkidx,
        al_cons(al_list(tg, k, xa_air_v_op_arg2(r)), acc)
      );
    }
  }
}

/// True when some in-edge of `es` is a switch edge (arm 3 or more).
[[nodiscard]] AlVal xa_air_pwf_sw_in_p(auto es) {
  if (al_is_null(es)) {
    return nullptr;
  } else if (al_nth(int64_t{1}, al_head(es)) >= int64_t{3}) {
    return true;
  } else {
    return xa_air_pwf_sw_in_p(al_tail(es));
  }
}

/// True when every in-edge of `es` is a switch edge from block `s`.
[[nodiscard]] AlVal xa_air_pwf_one_sw_p(auto es, auto s) {
  if (al_is_null(es)) {
    return true;
  } else if ((al_nth(int64_t{0}, al_head(es)) == s) && (al_nth(int64_t{1}, al_head(es)) >= int64_t{3})) {
    return xa_air_pwf_one_sw_p(al_tail(es), s);
  } else {
    return nullptr;
  }
}

/// Irregular set `irr` with each block of `ks` (predecessor map `pm`) that a switch edge enters added, unless all its
/// in-edges are switch edges of one block and it has no parameters. Such a target sees only that block's exit state on
/// every in-edge, so its join never makes a flag and the rewrite never has to touch a `switch` terminator.
[[nodiscard]] AlVal xa_air_pwf_sw_irr(auto ks, auto pm, auto blocks, auto irr) {
  if (al_is_null(ks)) {
    return irr;
  } else {
    const auto es = al_get(pm, al_head(ks));
    return xa_air_pwf_sw_irr(
      al_tail(ks),
      pm,
      blocks,
      [&]() -> AlVal {
        if (al_truthy(xa_air_pwf_sw_in_p(es)) &&
          (!(al_is_null(xa_air_blk_params(al_vec_ref(blocks, al_head(ks)))) &&
            al_truthy(xa_air_pwf_one_sw_p(es, al_nth(int64_t{0}, al_head(es))))))) {
          return al_put(irr, al_head(ks), true);
        } else {
          return irr;
        }
      }()
    );
  }
}

/// Predecessor map and irregular-target set of the blocks `b..nb-1`: `(preds . irregular)`. Instruction operands that
/// name blocks (case dispatch, catch entry) and terminators other than `jump`, `br` and `switch` make their targets
/// irregular, and so does a switch edge into a block with parameters or another predecessor (xa-air-pwf-sw-irr).
[[nodiscard]] AlVal xa_air_pwf_cfg(auto blocks, auto b, auto nb, auto blkidx, auto pm, auto irr) {
  if (b >= nb) {
    return al_cons(pm, xa_air_pwf_sw_irr(al_map_keys(pm), pm, blocks, irr));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto edges = xa_air_pwf_edges(term, b, blkidx);
    const auto sw = al_if((al_is_null(term) || al_is_pair(edges)), [&]() { return nullptr; }, [&]() { return xa_air_pwf_sw_edges(term, blkidx); });
    const auto irr1 = xa_air_pwf_irr_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), blkidx, irr);
    const auto irr2 = al_if((al_is_null(term) || al_is_pair(edges) || al_is_pair(sw)), [&]() { return irr1; }, [&]() { return xa_air_pwf_irr_stk(xa_air_term_args(term), blkidx, irr1); });
    return xa_air_pwf_cfg(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      xa_air_pwf_add_preds(
        al_if(al_is_pair(edges), [&]() { return edges; }, [&]() { return sw; }),
        b,
        pm
      ),
      irr2
    );
  }
}

/// Irregular targets named by the instruction operands `i..n-1` of one block.
[[nodiscard]] AlVal xa_air_pwf_irr_insts(auto insts, auto i, auto n, auto blkidx, auto irr) {
  if (i >= n) {
    return irr;
  } else {
    return xa_air_pwf_irr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      blkidx,
      xa_air_pwf_irr_stk(xa_air_inst_args(xa_air_v_inst_at(insts, i)), blkidx, irr)
    );
  }
}

/// The only `(pred arm args)` in-edge of block `b`, else nil.
[[nodiscard]] AlVal xa_air_pwf_sole_pred(auto preds, auto b) {
  const auto ps = al_get(preds, b);
  if (al_is_pair(ps) && al_is_null(al_tail(ps))) {
    return al_head(ps);
  } else {
    return nullptr;
  }
}

/// Condition SSA name of block `blk`'s `br` when its true arm and its false arm (to block `fname`) carry no
/// arguments, else nil.
[[nodiscard]] AlVal xa_air_pwf_br_cond(auto blk, auto fname) {
  const auto term = xa_air_blk_term(blk);
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  if ((!al_is_null(term)) &&
    al_equal(al_str(xa_air_term_op(term)), "br") &&
    (xa_list_len(targs) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, targs)), al_sym("blk-ref")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, targs)), al_sym("blk-ref")) &&
    al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, targs))) &&
    al_is_null(xa_air_v_op_arg2(al_nth(int64_t{2}, targs))) &&
    al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, targs)), fname)) {
    return xa_air_pwf_var(al_nth(int64_t{0}, targs));
  } else {
    return nullptr;
  }
}

/// True when block `blk` ends in the update's `sandbox != 2` check: `br (l.ne (l.tc.load sandbox) 2) _ FAIL`.
[[nodiscard]] AlVal xa_air_pwf_sb_check_p(auto blk, auto fname, auto defs) {
  const auto c = xa_air_pwf_br_cond(blk, fname);
  const auto ne = al_if(al_is_null(c), [&]() { return nullptr; }, [&]() { return xa_air_pwf_def_of(al_list(al_sym("var"), c), "l.ne", defs); });
  const auto nargs = al_if(al_is_null(ne), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ne); });
  const auto ld = [&]() -> AlVal {
    if ((xa_list_len(nargs) == int64_t{2}) &&
      al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(int64_t{1}, nargs), int64_t{2}))) {
      return xa_air_pwf_def_of(al_nth(int64_t{0}, nargs), "l.tc.load", defs);
    } else {
      return nullptr;
    }
  }();
  const auto largs = al_if(al_is_null(ld), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ld); });
  return ((xa_list_len(largs) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, largs)), al_sym("imm-type")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, largs))), "i64") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, largs)), al_sym("imm-sym")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, largs))), "sandbox"));
}

/// True when block `blk` is one of the two subtag guards on `v` of `xa-air-h2l-emit-subtag-guard`, branching to FAIL
/// otherwise: `which` 'tag is `((l.val.bits v) & 7) == 5`, 'sub is `((l.load i64 v -5) & 248) == want`.
[[nodiscard]] AlVal xa_air_pwf_guard_p(auto blk, auto fname, auto v, auto which, auto want, auto defs) {
  const auto c = xa_air_pwf_br_cond(blk, fname);
  const auto eq_ins = al_if(al_is_null(c), [&]() { return nullptr; }, [&]() { return xa_air_pwf_def_of(al_list(al_sym("var"), c), "l.eq", defs); });
  const auto eargs = al_if(al_is_null(eq_ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(eq_ins); });
  const auto and_ins = [&]() -> AlVal {
    if ((xa_list_len(eargs) == int64_t{2}) &&
      al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(int64_t{1}, eargs), want))) {
      return xa_air_pwf_def_of(al_nth(int64_t{0}, eargs), "l.and", defs);
    } else {
      return nullptr;
    }
  }();
  const auto aargs = al_if(al_is_null(and_ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(and_ins); });
  const auto src = [&]() -> AlVal {
    if ((xa_list_len(aargs) == int64_t{2}) &&
      al_truthy(xa_air_opt_licm_sink_imm_is_p(
        al_nth(int64_t{1}, aargs),
        (al_eq(which, al_sym("tag")) ? int64_t{7} : int64_t{248})
      ))) {
      return xa_air_pwf_def_of(
        al_nth(int64_t{0}, aargs),
        (al_eq(which, al_sym("tag")) ? "l.val.bits" : "l.load"),
        defs
      );
    } else {
      return nullptr;
    }
  }();
  const auto sargs = al_if(al_is_null(src), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(src); });
  if (al_is_null(src)) {
    return nullptr;
  } else if (al_eq(which, al_sym("tag"))) {
    return al_equal(xa_air_pwf_var(al_nth(int64_t{0}, sargs)), v);
  } else {
    return al_and(
      (xa_list_len(sargs) == int64_t{3}),
      [&]() -> AlVal {
        return al_and(
          al_equal(xa_air_pwf_var(al_nth(int64_t{1}, sargs)), v),
          [&]() -> AlVal {
            return xa_air_opt_licm_sink_imm_is_p(al_nth(int64_t{2}, sargs), int64_t{-5});
          }
        );
      }
    );
  }
}

/// Container kind of the update whose cold block `blk` calls an inline FBIP routine on `v`, else nil.
[[nodiscard]] AlVal xa_air_pwf_fail_kind(auto insts, auto i, auto n, auto v) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto args = xa_air_inst_args(ins);
    const auto k = al_if(al_equal(xa_air_pwf_op(ins), "call.rt"), [&]() { return xa_air_pwf_rt_kind(xa_air_v_callee_name(args)); }, [&]() { return nullptr; });
    if ((!al_is_null(k)) &&
      al_is_pair(al_tail(args)) &&
      al_equal(xa_air_pwf_var(al_nth(int64_t{1}, args)), v)) {
      return k;
    } else {
      return xa_air_pwf_fail_kind(insts, al_fx_add(i, int64_t{1}), n, v);
    }
  }
}

/// Pure guard computations the rewrite may skip (it never skips a store, call or trapping op).
[[nodiscard]] AlVal xa_air_pwf_skip_op_p(auto ins) {
  const auto op = xa_air_pwf_op(ins);
  return (al_equal(op, "l.val.bits") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.load") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "h.const") ||
    (al_equal(op, "call.rt") &&
      al_equal(xa_air_v_callee_name(xa_air_inst_args(ins)), "rt_w1d_vec_writable")));
}

/// True when every instruction `i..n-1` of a skipped block is a pure guard computation whose value is used only
/// inside the skipped blocks (`uses` counts the whole function, `lu` the skipped blocks).
[[nodiscard]] AlVal xa_air_pwf_skip_insts_ok_p(auto insts, auto i, auto n, auto uses, auto lu) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto d = xa_air_pwf_dst(ins);
    return al_and(
      xa_air_pwf_skip_op_p(ins),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(d)),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_get(uses, d), al_get(lu, d)),
              [&]() -> AlVal {
                return xa_air_pwf_skip_insts_ok_p(insts, al_fx_add(i, int64_t{1}), n, uses, lu);
              }
            );
          }
        );
      }
    );
  }
}

/// Use counts restricted to the blocks `bs` (instructions and terminators).
[[nodiscard]] AlVal xa_air_pwf_local_uses(auto blocks, auto bs, auto m) {
  if (al_is_null(bs)) {
    return m;
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bs));
    const auto insts = xa_air_blk_insts(blk);
    const auto m1 = xa_air_pwf_use_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), m);
    return xa_air_pwf_local_uses(
      blocks,
      al_tail(bs),
      xa_air_pwf_use_stk(xa_air_term_args(xa_air_blk_term(blk)), m1)
    );
  }
}

/// True when every block of `bs` passes `xa-air-pwf-skip-insts-ok-p`.
[[nodiscard]] AlVal xa_air_pwf_skip_ok_p(auto blocks, auto bs, auto uses, auto lu) {
  if (al_is_null(bs)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, al_head(bs)));
    return xa_air_pwf_skip_insts_ok_p(insts, int64_t{0}, xa_air_v_ninsts(insts), uses, lu);
  }())) {
    return xa_air_pwf_skip_ok_p(blocks, al_tail(bs), uses, lu);
  } else {
    return nullptr;
  }
}

/// Walk back from the probe block W through its subtag guards on `v` (when present) to the block H whose `br` checks
/// `sandbox != 2`: every hop is a sole in-edge on a guard's true arm and every false arm reaches FAIL. Returns the
/// site `(h w p f v kind guards)` when the skipped blocks are clean, else nil.
[[nodiscard]] AlVal xa_air_pwf_site_h(auto blocks, auto w, auto p, auto f, auto v, auto kind, auto preds, auto defs, auto uses) {
  const auto fname = xa_air_blk_name(al_vec_ref(blocks, f));
  const auto e1 = xa_air_pwf_sole_pred(preds, w);
  const auto x = al_if((al_is_pair(e1) && (al_nth(int64_t{1}, e1) == int64_t{1})), [&]() { return al_nth(int64_t{0}, e1); }, [&]() { return nullptr; });
  const auto sub_p = al_and(
    (!al_is_null(x)),
    [&]() -> AlVal {
      return xa_air_pwf_guard_p(
        al_vec_ref(blocks, x),
        fname,
        v,
        al_sym("sub"),
        xa_air_pwf_subtag(kind),
        defs
      );
    }
  );
  const auto e2 = al_if(al_truthy(sub_p), [&]() { return xa_air_pwf_sole_pred(preds, x); }, [&]() { return nullptr; });
  const auto g1 = [&]() -> AlVal {
    if (al_is_pair(e2) &&
      (al_nth(int64_t{1}, e2) == int64_t{1}) &&
      al_truthy(xa_air_pwf_guard_p(
        al_vec_ref(blocks, al_nth(int64_t{0}, e2)),
        fname,
        v,
        al_sym("tag"),
        int64_t{5},
        defs
      ))) {
      return al_nth(int64_t{0}, e2);
    } else {
      return nullptr;
    }
  }();
  const auto e3 = al_if(al_is_null(g1), [&]() { return nullptr; }, [&]() { return xa_air_pwf_sole_pred(preds, g1); });
  const auto h = [&]() -> AlVal {
    if (al_is_null(x)) {
      return nullptr;
    } else if (!al_truthy(sub_p)) {
      if (al_truthy(xa_air_pwf_sb_check_p(al_vec_ref(blocks, x), fname, defs))) {
        return x;
      } else {
        return nullptr;
      }
    } else if (al_is_pair(e3) &&
      (al_nth(int64_t{1}, e3) == int64_t{1}) &&
      al_truthy(xa_air_pwf_sb_check_p(al_vec_ref(blocks, al_nth(int64_t{0}, e3)), fname, defs))) {
      return al_nth(int64_t{0}, e3);
    } else {
      return nullptr;
    }
  }();
  const auto guards = al_if(al_truthy(sub_p), [&]() { return al_list(g1, x); }, [&]() { return nullptr; });
  const auto skip = al_cons(w, guards);
  if ((!al_is_null(h)) &&
    (!(h == w)) &&
    (!(h == p)) &&
    al_truthy(xa_air_pwf_skip_ok_p(blocks, skip, uses, xa_air_pwf_local_uses(blocks, skip, AlMap{})))) {
    return al_list(h, w, p, f, v, kind, guards);
  } else {
    return nullptr;
  }
}

/// Update site whose ownership probe ends block `w`: its last two instructions are `own = rt_w1d_vec_writable(obj)`,
/// `c = own != 0` and its `br c P FAIL` reaches the in-place block P (W its sole predecessor) and the cold FAIL block
/// that calls the update's FBIP routine on the same container. Returns the site record, else nil.
[[nodiscard]] AlVal xa_air_pwf_site(auto blocks, auto w, auto preds, auto defs, auto uses, auto blkidx) {
  const auto blk = al_vec_ref(blocks, w);
  const auto insts = xa_air_blk_insts(blk);
  const auto ni = xa_air_v_ninsts(insts);
  const auto term = xa_air_blk_term(blk);
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  const auto br_p = ((ni >= int64_t{2}) &&
    al_equal(al_str(xa_air_term_op(term)), "br") &&
    (xa_list_len(targs) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, targs)), al_sym("blk-ref")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, targs)), al_sym("blk-ref")));
  const auto own_ins = al_if(al_truthy(br_p), [&]() { return xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{2})); }, [&]() { return nullptr; });
  const auto tst_ins = al_if(al_truthy(br_p), [&]() { return xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1})); }, [&]() { return nullptr; });
  const auto oargs = al_if(al_truthy(br_p), [&]() { return xa_air_inst_args(own_ins); }, [&]() { return nullptr; });
  const auto targs2 = al_if(al_truthy(br_p), [&]() { return xa_air_inst_args(tst_ins); }, [&]() { return nullptr; });
  const auto probe_p = al_and(
    br_p,
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_air_pwf_op(own_ins), "call.rt"),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(oargs) == int64_t{2}),
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_air_v_callee_name(oargs), "rt_w1d_vec_writable"),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xa_air_pwf_op(tst_ins), "l.ne"),
                    [&]() -> AlVal {
                      return al_and(
                        (xa_list_len(targs2) == int64_t{2}),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(xa_air_pwf_var(al_nth(int64_t{0}, targs2)), xa_air_pwf_dst(own_ins)),
                            [&]() -> AlVal {
                              return al_and(
                                xa_air_opt_licm_sink_imm_is_p(al_nth(int64_t{1}, targs2), int64_t{0}),
                                [&]() -> AlVal {
                                  return al_equal(xa_air_pwf_var(al_nth(int64_t{0}, targs)), xa_air_pwf_dst(tst_ins));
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
  const auto sub_ins = al_if(al_truthy(probe_p), [&]() { return xa_air_pwf_def_of(al_nth(int64_t{1}, oargs), "l.sub", defs); }, [&]() { return nullptr; });
  const auto sargs = al_if(al_is_null(sub_ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(sub_ins); });
  const auto vb_ins = [&]() -> AlVal {
    if ((xa_list_len(sargs) == int64_t{2}) &&
      al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(int64_t{1}, sargs), int64_t{5}))) {
      return xa_air_pwf_def_of(al_nth(int64_t{0}, sargs), "l.val.bits", defs);
    } else {
      return nullptr;
    }
  }();
  const auto v = al_if(al_is_null(vb_ins), [&]() { return nullptr; }, [&]() { return xa_air_pwf_var(al_head(xa_air_inst_args(vb_ins))); });
  const auto p = al_if(al_is_null(v), [&]() { return nullptr; }, [&]() { return al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, targs))); });
  const auto f = al_if(al_is_null(v), [&]() { return nullptr; }, [&]() { return al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{2}, targs))); });
  const auto fins = al_if(al_is_null(f), [&]() { return nullptr; }, [&]() { return xa_air_blk_insts(al_vec_ref(blocks, f)); });
  const auto kind = al_if(al_is_null(f), [&]() { return nullptr; }, [&]() { return xa_air_pwf_fail_kind(fins, int64_t{0}, xa_air_v_ninsts(fins), v); });
  const auto pe = al_if(al_is_null(kind), [&]() { return nullptr; }, [&]() { return xa_air_pwf_sole_pred(preds, p); });
  if (al_is_pair(pe) &&
    (al_nth(int64_t{0}, pe) == w) &&
    (!(p == f)) &&
    al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, targs))) &&
    al_is_null(xa_air_v_op_arg2(al_nth(int64_t{2}, targs))) &&
    al_is_null(xa_air_blk_params(al_vec_ref(blocks, p)))) {
    return xa_air_pwf_site_h(blocks, w, p, f, v, kind, preds, defs, uses);
  } else {
    return nullptr;
  }
}

/// Update sites of the blocks `b..nb-1` (see `xa-air-pwf-site`).
[[nodiscard]] AlVal xa_air_pwf_sites(auto blocks, auto b, auto nb, auto preds, auto defs, auto uses, auto blkidx, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto s = xa_air_pwf_site(blocks, b, preds, defs, uses, blkidx);
    return xa_air_pwf_sites(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      preds,
      defs,
      uses,
      blkidx,
      al_if(al_is_null(s), [&]() { return acc; }, [&]() { return al_cons(s, acc); })
    );
  }
}

/// True when some block of `b..nb-1` ends with an ownership probe and its test (the cheap pre-screen).
[[nodiscard]] AlVal xa_air_pwf_any_probe_p(auto blocks, auto b, auto nb) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto n = xa_air_v_ninsts(insts);
    const auto ins = al_if((n >= int64_t{2}), [&]() { return xa_air_v_inst_at(insts, al_fx_sub(n, int64_t{2})); }, [&]() { return nullptr; });
    if ((!al_is_null(ins)) &&
      al_equal(xa_air_pwf_op(ins), "call.rt") &&
      al_equal(xa_air_v_callee_name(xa_air_inst_args(ins)), "rt_w1d_vec_writable")) {
      return true;
    } else {
      return xa_air_pwf_any_probe_p(blocks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// True when instruction `ins` keeps every proof: an allowlisted op, an inline TC-window probe, or a direct
/// call to a strictly read-only zero-store zero-alloc leaf function in `ro-fns` (which cannot alter sandbox,
/// arena depth, GC state, or any object header/address).
[[nodiscard]] AlVal xa_air_pwf_safe_inst_ro_p(auto ins, auto ro_fns) {
  const auto op = xa_air_pwf_op(ins);
  if (al_equal(op, "call") && (!al_is_null(ro_fns))) {
    const auto args = xa_air_inst_args(ins);
    return (al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
      al_has(ro_fns, al_str(xa_air_v_op_arg1(al_head(args)))));
  } else {
    return xa_air_pwf_safe_inst_p(ins);
  }
}

/// Collect module functions that are transitively strictly read-only zero-store zero-alloc (`ro-fns`).
[[nodiscard]] AlVal xa_air_pwf_ro_fns(auto fns, auto acc) {
  (void)(acc);
  return xa_air_pwf_ro_fns_gfp(fns);
}

/// Exit proofs of a block from its entry proofs: any instruction outside the allowlist drops them all (proofs are only
/// ever added on edges, so the walk can stop there), and an allowlisted one drops any proof of the name it defines.
[[nodiscard]] AlVal xa_air_pwf_xfer(auto insts, auto i, auto n, auto st, auto ro_fns) {
  if (i >= n) {
    return st;
  } else if (al_truthy(xa_air_pwf_safe_inst_ro_p(xa_air_v_inst_at(insts, i), ro_fns))) {
    return xa_air_pwf_xfer(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_pwf_kill(st, xa_air_pwf_dst(xa_air_v_inst_at(insts, i))),
      ro_fns
    );
  } else {
    return AlMap{};
  }
}

/// Proofs `st` without any proof of the SSA name `k` (a name being bound anew).
[[nodiscard]] AlVal xa_air_pwf_kill(auto st, auto k) {
  if ((!al_is_null(k)) && al_has(st, k)) {
    return al_del(st, k);
  } else {
    return st;
  }
}

/// Proofs on the in-edge `(pred arm args)`: the predecessor's exit proofs, plus the site container proven of its kind
/// on the in-place (true) arm of a site's probe block.
[[nodiscard]] AlVal xa_air_pwf_edge_st(auto e, auto exits, auto wsite) {
  const auto p = al_nth(int64_t{0}, e);
  const auto st = al_get(exits, p);
  const auto site = al_get(wsite, p);
  if (al_is_null(st)) {
    return AlMap{};
  } else if (al_is_pair(site) && (al_nth(int64_t{1}, e) == int64_t{1})) {
    return al_put(st, al_nth(int64_t{4}, site), al_cons(al_nth(int64_t{5}, site), true));
  } else {
    return st;
  }
}

/// Edge states of the in-edges `es`, in order.
[[nodiscard]] AlVal xa_air_pwf_edge_sts(auto es, auto exits, auto wsite, auto acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else {
    return xa_air_pwf_edge_sts(
      al_tail(es),
      exits,
      wsite,
      al_cons(xa_air_pwf_edge_st(al_head(es), exits, wsite), acc)
    );
  }
}

/// True when every edge state of `sts` maps key `k` to proof `pv`.
[[nodiscard]] AlVal xa_air_pwf_all_same_p(auto sts, auto k, auto pv) {
  if (al_is_null(sts)) {
    return true;
  } else if (al_equal(al_get(al_head(sts), k), pv)) {
    return xa_air_pwf_all_same_p(al_tail(sts), k, pv);
  } else {
    return nullptr;
  }
}

/// Keys of `ks` whose proof in `st0` is identical in every other edge state `sts`, added to `acc`.
[[nodiscard]] AlVal xa_air_pwf_meet_keys(auto ks, auto st0, auto sts, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xa_air_pwf_meet_keys(
      al_tail(ks),
      st0,
      sts,
      al_if(al_truthy(xa_air_pwf_all_same_p(sts, k, al_get(st0, k))), [&]() { return al_put(acc, k, al_get(st0, k)); }, [&]() { return acc; })
    );
  }
}

/// Proof on in-edge `e` (edge state `st`) of the join value `j`: argument `j` of the edge for a parameter index (only
/// `var` arguments carry one), the value itself for an SSA name that flows into the join unchanged.
[[nodiscard]] AlVal xa_air_pwf_arg_proof(auto e, auto j, auto st) {
  if (al_is_str(j)) {
    return al_get(st, j);
  } else {
    const auto a = al_nth(j, al_nth(int64_t{2}, e));
    if (al_eq(xa_air_v_op_tag(a), al_sym("var"))) {
      return al_get(st, xa_air_v_op_arg1(a));
    } else {
      return nullptr;
    }
  }
}

/// Mode of a join value (`xa-air-pwf-arg-proof`) from its per-edge proofs: `(yes kind)` when proven of one kind on every edge,
/// `(flag kind)` when proven or flagged of one kind on some edges, else nil.
[[nodiscard]] AlVal xa_air_pwf_param_mode(auto es, auto sts, auto j, auto kind, auto all_yes, auto any) {
  if (al_is_null(es)) {
    if (al_truthy(any) && al_truthy(all_yes)) {
      return al_list(al_sym("yes"), kind);
    } else if (al_truthy(any)) {
      return al_list(al_sym("flag"), kind);
    } else {
      return nullptr;
    }
  } else {
    const auto pf = xa_air_pwf_arg_proof(al_head(es), j, al_head(sts));
    if (al_is_null(pf)) {
      return xa_air_pwf_param_mode(al_tail(es), al_tail(sts), j, kind, nullptr, any);
    } else if (al_truthy(any) && (!(al_eq(al_head(pf), kind)))) {
      return nullptr;
    } else {
      return xa_air_pwf_param_mode(
        al_tail(es),
        al_tail(sts),
        j,
        al_head(pf),
        al_and(all_yes, [&]() -> AlVal { return al_eq(al_tail(pf), true); }),
        true
      );
    }
  }
}

/// Edge arguments `((edge-key . operand) ...)` of a new flag for join value `j` of kind `kind`: 1 when the edge proves
/// the container, the incoming flag when it flags it, else 0.
[[nodiscard]] AlVal xa_air_pwf_flag_args(auto es, auto sts, auto j, auto kind, auto acc) {
  if (al_is_null(es)) {
    return acc;
  } else {
    const auto e = al_head(es);
    const auto pf = xa_air_pwf_arg_proof(e, j, al_head(sts));
    const auto op = [&]() -> AlVal {
      if (al_is_null(pf) || (!(al_eq(al_head(pf), kind)))) {
        return al_list(al_sym("imm-i"), int64_t{0});
      } else if (al_eq(al_tail(pf), true)) {
        return al_list(al_sym("imm-i"), int64_t{1});
      } else {
        return al_list(al_sym("var"), al_tail(pf));
      }
    }();
    return xa_air_pwf_flag_args(
      al_tail(es),
      al_tail(sts),
      j,
      kind,
      al_cons(al_cons(xa_air_pwf_ekey(al_nth(int64_t{0}, e), al_nth(int64_t{1}, e)), op), acc)
    );
  }
}

/// Edge key of arm `arm` (0 jump, 1/2 br true/false) of block `p`.
[[nodiscard]] AlVal xa_air_pwf_ekey(auto p, auto arm) {
  return al_cat(al_str(p), al_cat(":", al_str(arm)));
}

/// Fresh name `pfx<n>` unused by the function's value table and block index; `fl` is `(n flags valtbl blkidx memo)`.
/// Returns `(name . fl)`.
[[nodiscard]] AlVal xa_air_pwf_fresh(auto pfx, auto fl) {
  const auto nm = al_cat(pfx, al_str(al_nth(int64_t{0}, fl)));
  const auto fl1 = al_cons(al_fx_add(al_nth(int64_t{0}, fl), int64_t{1}), al_tail(fl));
  if ((!(al_is_null(al_get(al_nth(int64_t{2}, fl), nm)))) ||
    (!(al_is_null(al_get(al_nth(int64_t{3}, fl), nm))))) {
    return xa_air_pwf_fresh(pfx, fl1);
  } else {
    return al_cons(nm, fl1);
  }
}

/// Mode `mode` of a join value at a cycle header (`hdr`), where every proof becomes a flag: `(yes kind)` turns into
/// `(flag kind)`, so xa-air-pwf-uncarry-fn can always revoke it.
[[nodiscard]] AlVal xa_air_pwf_hdr_mode(auto mode, auto hdr) {
  if (al_truthy(hdr) && al_is_pair(mode) && al_eq(al_head(mode), al_sym("yes"))) {
    return al_list(al_sym("flag"), al_nth(int64_t{1}, mode));
  } else {
    return mode;
  }
}

/// Proofs of the parameters `params` (from index `j`) of join `b` added to `st`, creating flags as needed: `(st . fl)`.
/// A parameter without a proof on every edge loses any proof of its name (it is bound anew here).
[[nodiscard]] AlVal xa_air_pwf_join_params(auto b, auto params, auto j, auto es, auto sts, auto st, auto fl, auto hdr) {
  if (al_is_null(params)) {
    return al_cons(st, fl);
  } else {
    const auto q = al_head(params);
    const auto mode = al_if(al_equal(al_str(xa_air_v_param_type(q)), "val"), [&]() { return xa_air_pwf_hdr_mode(xa_air_pwf_param_mode(es, sts, j, nullptr, true, nullptr), hdr); }, [&]() { return nullptr; });
    if (al_is_null(mode)) {
      return xa_air_pwf_join_params(
        b,
        al_tail(params),
        al_fx_add(j, int64_t{1}),
        es,
        sts,
        xa_air_pwf_kill(st, xa_air_v_param_name(q)),
        fl,
        hdr
      );
    } else if (al_eq(al_head(mode), al_sym("yes"))) {
      return xa_air_pwf_join_params(
        b,
        al_tail(params),
        al_fx_add(j, int64_t{1}),
        es,
        sts,
        al_put(st, xa_air_v_param_name(q), al_cons(al_nth(int64_t{1}, mode), true)),
        fl,
        hdr
      );
    } else {
      const auto nf = xa_air_pwf_new_flag(b, j, mode, es, sts, fl);
      return xa_air_pwf_join_params(
        b,
        al_tail(params),
        al_fx_add(j, int64_t{1}),
        es,
        sts,
        al_put(st, xa_air_v_param_name(q), al_cons(al_nth(int64_t{1}, mode), al_head(nf))),
        al_tail(nf),
        hdr
      );
    }
  }
}

/// New flag for join value `j` (parameter index or SSA name) of block `b` in mode `mode`: `(name . fl)`. The name is
/// memoized by block and join value, so both walks name the flag of one join alike.
[[nodiscard]] AlVal xa_air_pwf_new_flag(auto b, auto j, auto mode, auto es, auto sts, auto fl) {
  const auto key = al_cat(al_str(b), al_if(al_is_str(j), [&]() { return al_cat(" v", j); }, [&]() { return al_cat(" p", al_str(j)); }));
  const auto old = al_get(al_nth(int64_t{4}, fl), key);
  const auto nr = al_if(al_is_null(old), [&]() { return xa_air_pwf_fresh("pwf_", fl); }, [&]() { return al_cons(old, fl); });
  const auto fl1 = al_tail(nr);
  const auto rec = al_list(
    al_head(nr),
    b,
    al_nth(int64_t{1}, mode),
    xa_air_pwf_flag_args(es, sts, j, al_nth(int64_t{1}, mode), nullptr)
  );
  return al_cons(al_head(nr), al_list(
    al_nth(int64_t{0}, fl1),
    al_cons(rec, al_nth(int64_t{1}, fl1)),
    al_nth(int64_t{2}, fl1),
    al_nth(int64_t{3}, fl1),
    al_put(al_nth(int64_t{4}, fl1), key, al_head(nr))
  ));
}

/// Proofs of the values `ks` that reach join `b` unchanged but with differing proofs on its edges (any proof at a
/// cycle header `hdr`), added to `st`: a value proven or flagged with one kind on some edges gets a fresh flag.
/// Returns `(st . fl)`.
[[nodiscard]] AlVal xa_air_pwf_join_vals(auto b, auto ks, auto es, auto sts, auto st, auto fl, auto hdr) {
  if (al_is_null(ks)) {
    return al_cons(st, fl);
  } else {
    const auto mode = xa_air_pwf_hdr_mode(
      xa_air_pwf_param_mode(es, sts, al_head(ks), nullptr, true, nullptr),
      hdr
    );
    if (al_is_pair(mode) && al_eq(al_head(mode), al_sym("flag"))) {
      const auto nf = xa_air_pwf_new_flag(b, al_head(ks), mode, es, sts, fl);
      return xa_air_pwf_join_vals(
        b,
        al_tail(ks),
        es,
        sts,
        al_put(st, al_head(ks), al_cons(al_nth(int64_t{1}, mode), al_head(nf))),
        al_tail(nf),
        hdr
      );
    } else {
      return xa_air_pwf_join_vals(b, al_tail(ks), es, sts, st, fl, hdr);
    }
  }
}

/// Keys of the edge states `sts` missing from `base` (the values whose proofs differ between the edges).
[[nodiscard]] AlVal xa_air_pwf_cand_keys(auto sts, auto base, auto acc) {
  if (al_is_null(sts)) {
    return acc;
  } else {
    return xa_air_pwf_cand_keys(
      al_tail(sts),
      base,
      xa_air_opt_licm_optional_loop(al_map_keys(al_head(sts)), base, acc)
    );
  }
}

/// Entry proofs of the non-barrier join `b` (in-edges `es`) and the flags it creates: `(st . fl)`. A value proven
/// identically on every edge keeps its proof; one proven or flagged on only some edges, and every container
/// parameter with a proof on some edge, gets a flag instead. At a cycle header (`hdr`, the second walk's dominance
/// data) every proof is a flag, since a back edge's state is the first walk's exit state of its source block, and only
/// a value defined in a block that strictly dominates `b` keeps one: a parameter of `b` is bound anew by each edge and
/// a value defined inside the cycle is defined anew on each trip, so their back-edge proofs describe stale values.
[[nodiscard]] AlVal xa_air_pwf_join(auto b, auto params, auto es, auto exits, auto wsite, auto fl, auto hdr) {
  const auto sts = xa_air_pwf_edge_sts(es, exits, wsite, nullptr);
  const auto st0 = al_head(sts);
  const auto base = al_if(al_truthy(hdr), [&]() { return AlMap{}; }, [&]() { return xa_air_pwf_meet_keys(al_map_keys(st0), st0, al_tail(sts), AlMap{}); });
  const auto ks = al_map_keys(xa_air_pwf_cand_keys(sts, base, AlMap{}));
  const auto vr = xa_air_pwf_join_vals(
    b,
    al_if(al_truthy(hdr), [&]() { return xa_air_pwf_outer_keys(ks, b, hdr, nullptr); }, [&]() { return ks; }),
    es,
    sts,
    base,
    fl,
    hdr
  );
  return xa_air_pwf_join_params(b, params, int64_t{0}, es, sts, al_head(vr), al_tail(vr), hdr);
}

/// The names of `ks` defined in a block that strictly dominates block `b` (`dom` = `(def-blocks . idom)`), consed onto
/// `acc`.
[[nodiscard]] AlVal xa_air_pwf_outer_keys(auto ks, auto b, auto dom, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else if (al_truthy([&]() -> AlVal {
    const auto db = al_get(al_head(dom), al_head(ks));
    return al_and(
      (!al_is_null(db)),
      [&]() -> AlVal {
        return al_and((!(db == b)), [&]() -> AlVal { return xa_air_v_dom_p(db, b, al_tail(dom)); });
      }
    );
  }())) {
    return xa_air_pwf_outer_keys(al_tail(ks), b, dom, al_cons(al_head(ks), acc));
  } else {
    return xa_air_pwf_outer_keys(al_tail(ks), b, dom, acc);
  }
}

/// Map from every SSA name of the blocks `b..nb-1` (block parameters and instruction destinations) to its block.
[[nodiscard]] AlVal xa_air_pwf_def_blks(auto blocks, auto b, auto nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    return xa_air_pwf_def_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_pwf_def_insts(
        xa_air_blk_insts(blk),
        int64_t{0},
        b,
        xa_air_opt_jt_params_put(xa_air_blk_params(blk), b, m)
      )
    );
  }
}

/// Map `m` with the destination of each instruction of `insts` (from index `i`) mapped to block `b`.
[[nodiscard]] AlVal xa_air_pwf_def_insts(auto insts, auto i, auto b, auto m) {
  if (i >= xa_air_v_ninsts(insts)) {
    return m;
  } else {
    const auto d = xa_air_pwf_dst(xa_air_v_inst_at(insts, i));
    return xa_air_pwf_def_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      b,
      al_if(al_is_null(d), [&]() { return m; }, [&]() { return al_put(m, d, b); })
    );
  }
}

/// Map from block index to the list of its predecessor blocks, from the in-edge map `preds` over the blocks `ks`.
[[nodiscard]] AlVal xa_air_pwf_pred_blks(auto ks, auto preds, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    return xa_air_pwf_pred_blks(
      al_tail(ks),
      preds,
      al_put(m, al_head(ks), xa_ffi_cstr_uc_lbls(al_get(preds, al_head(ks)), nullptr))
    );
  }
}

/// Dominance data of the second walk: `(def-blocks . idom)` over the reverse post-order `rr` (`(rpo . ranks)`).
[[nodiscard]] AlVal xa_air_pwf_dom_info(auto rr, auto blocks, auto nb, auto preds) {
  return al_cons(xa_air_pwf_def_blks(blocks, int64_t{0}, nb, AlMap{}), xa_air_v_compute_idom_loop(
    al_head(rr),
    xa_air_pwf_pred_blks(al_map_keys(preds), preds, AlMap{}),
    al_put(AlMap{}, int64_t{0}, int64_t{0}),
    xa_air_opt_rn_map(al_head(rr), al_tail(rr))
  ));
}

/// True when some in-edge of `es` comes from a block that is unreachable or not strictly earlier in reverse
/// post-order than the block of rank `rb` (a retreating edge into a cycle header).
[[nodiscard]] AlVal xa_air_pwf_retreat_p(auto es, auto rb, auto rn) {
  if (al_is_null(es)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto rp = xa_air_opt_rn_get(rn, al_nth(int64_t{0}, al_head(es)));
    return (al_is_null(rp) || al_is_null(rb) || (rp >= rb));
  }())) {
    return true;
  } else {
    return xa_air_pwf_retreat_p(al_tail(es), rb, rn);
  }
}

/// True when some in-edge of `es` comes from a block with no reverse post-order rank (unreachable from the entry).
[[nodiscard]] AlVal xa_air_pwf_unreach_p(auto es, auto rn) {
  if (al_is_null(es)) {
    return nullptr;
  } else if (al_is_null(xa_air_opt_rn_get(rn, al_nth(int64_t{0}, al_head(es))))) {
    return true;
  } else {
    return xa_air_pwf_unreach_p(al_tail(es), rn);
  }
}

/// Barrier blocks start with no proofs: the entry, exception handlers, targets of unmodelled transfers and blocks
/// with an unreachable predecessor (cycle headers only in the first walk, see xa-air-pwf-walk).
[[nodiscard]] AlVal xa_air_pwf_barrier_p(auto b, auto blk, auto es, auto irr, auto rn) {
  return al_or(
    (b == int64_t{0}),
    [&]() -> AlVal {
      return al_or(
        al_is_null(es),
        [&]() -> AlVal {
          return al_or(
            al_has(irr, b),
            [&]() -> AlVal {
              return al_or(
                xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"),
                [&]() -> AlVal {
                  return xa_air_pwf_unreach_p(es, rn);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Count of GPR-class header parameters in `ps` (excluding FP/SIMD parameters `f64`/`f32`/`(vec ...)`).
// local
[[nodiscard]] int64_t xa_air_pwf_gp_cnt(auto ps, int64_t n) {
  if (al_is_null(ps)) {
    return n;
  } else {
    const auto ty = xa_air_v_param_type(al_head(ps));
    return xa_air_pwf_gp_cnt(
      al_tail(ps),
      al_if((al_is_pair(ty) || al_equal(al_str(ty), "f64") || al_equal(al_str(ty), "f32")), [&]() { return n; }, [&]() { return al_fx_add(n, int64_t{1}); })
    );
  }
}

/// True when parameter list `ps` carries at least one packed-vector container (`u8/i32/i64/f64/f32-vec`).
// local
[[nodiscard]] AlVal xa_air_pwf_has_pvec_p(auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto p = al_head(ps);
    return al_and(
      al_is_pair(al_tail(al_tail(p))),
      [&]() -> AlVal {
        return xa_air_opt_licm_pvec_kind_p(al_nth(int64_t{2}, p));
      }
    );
  }())) {
    return true;
  } else {
    return xa_air_pwf_has_pvec_p(al_tail(ps));
  }
}

/// True when the second/third walks may carry proofs into cycle header `blk` (block `b`): up to 6 total params, or
/// outside writable-versioned pairs up to 9 GPR params (up to 12 GPR params for packed-vector loops), or a header of
/// `ev` (xa-air-pwf-every-hdrs: an update runs on every trip). Keeps 10+ GPR rare-flush strbuf encoders spill-free
/// while hoisting writability checks out of wide packed-vector fill/encode loops even with non-writing back-edges.
[[nodiscard]] AlVal xa_air_pwf_carry_ok_p(auto blk, auto b, auto es, auto blocks, auto ev) {
  const auto ps = xa_air_blk_params(blk);
  const auto np = xa_list_len(ps);
  if (np <= int64_t{6}) {
    return true;
  } else if (al_has(ev, b)) {
    return true;
  } else if (al_truthy(xa_air_pwf_versioned_p(blk, es, blocks))) {
    return nullptr;
  } else {
    const auto ngp = xa_air_pwf_gp_cnt(ps, int64_t{0});
    return al_or(
      (ngp <= int64_t{9}),
      [&]() -> AlVal {
        return al_and((ngp <= int64_t{12}), [&]() -> AlVal { return xa_air_pwf_has_pvec_p(ps); });
      }
    );
  }
}

/// Source blocks of the retreating in-edges of `es` into the block of rank `rb` (its latches), consed onto `acc`.
[[nodiscard]] AlVal xa_air_pwf_latches(auto es, auto rb, auto rn, auto acc) {
  if (al_is_null(es)) {
    return acc;
  } else {
    const auto rp = xa_air_opt_rn_get(rn, al_nth(int64_t{0}, al_head(es)));
    return xa_air_pwf_latches(
      al_tail(es),
      rb,
      rn,
      al_if((al_is_null(rp) || al_is_null(rb) || (rp >= rb)), [&]() { return al_cons(al_nth(int64_t{0}, al_head(es)), acc); }, [&]() { return acc; })
    );
  }
}

/// Successor map (block -> list) of the modelled edges of the predecessor map `preds` over its target blocks `ks`.
[[nodiscard]] AlVal xa_air_pwf_succ_map(auto ks, auto preds, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    return xa_air_pwf_succ_map(
      al_tail(ks),
      preds,
      xa_air_pwf_succ_add(al_get(preds, al_head(ks)), al_head(ks), m)
    );
  }
}

/// Map `m` with block `tg` added to the successor list of the source of each in-edge of `es`.
[[nodiscard]] AlVal xa_air_pwf_succ_add(auto es, auto tg, auto m) {
  if (al_is_null(es)) {
    return m;
  } else {
    const auto old = al_get(m, al_nth(int64_t{0}, al_head(es)));
    return xa_air_pwf_succ_add(
      al_tail(es),
      tg,
      al_put(m, al_nth(int64_t{0}, al_head(es)), al_cons(tg, al_if(al_is_null(old), [&]() { return nullptr; }, [&]() { return old; })))
    );
  }
}

/// True when a walk over `succ` from the worklist `wl` reaches a latch of the set `ls` without passing a site check
/// block of the set `hs` or the header `b`: some trip of `b`'s cycle then runs no update. `seen` holds visited blocks.
[[nodiscard]] AlVal xa_air_pwf_avoid_p(auto wl, auto b, auto hs, auto ls, auto succ, auto seen) {
  if (al_is_null(wl)) {
    return nullptr;
  } else {
    const auto x = al_head(wl);
    if (al_has(hs, x) || al_has(seen, x)) {
      return xa_air_pwf_avoid_p(al_tail(wl), b, hs, ls, succ, seen);
    } else if (al_has(ls, x)) {
      return true;
    } else if (x == b) {
      return xa_air_pwf_avoid_p(al_tail(wl), b, hs, ls, succ, seen);
    } else {
      return xa_air_pwf_avoid_p(
        xa_rev_prepend(al_get(succ, x), al_tail(wl)),
        b,
        hs,
        ls,
        succ,
        al_put(seen, x, true)
      );
    }
  }
}

/// True when some in-edge of `es` comes from a writable-versioning dispatch block (`lv-wdisp`).
[[nodiscard]] AlVal xa_air_pwf_disp_in_p(auto es, auto blocks) {
  if (al_is_null(es)) {
    return nullptr;
  } else if (al_truthy(xa_air_v_has_attr_p(
    xa_air_blk_attrs(al_vec_ref(blocks, al_nth(int64_t{0}, al_head(es)))),
    "lv-wdisp"
  ))) {
    return true;
  } else {
    return xa_air_pwf_disp_in_p(al_tail(es), blocks);
  }
}

/// True when cycle header `blk` (in-edges `es`) heads a loop of a writable-versioned pair (xa-air-opt-loop-bce-apply):
/// the forced fast clone (`lv-wfh`) or the original loop its `lv-wdisp` dispatch falls back to. The clone runs without
/// checks, and a flag carried by the rarely run original only adds register pressure to the function it shares.
[[nodiscard]] AlVal xa_air_pwf_versioned_p(auto blk, auto es, auto blocks) {
  return al_or(
    xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "lv-wfh"),
    [&]() -> AlVal {
      return xa_air_pwf_disp_in_p(es, blocks);
    }
  );
}

/// Set of the cycle headers of `rpo` with more than six parameters, outside writable-versioned pairs, whose every trip
/// runs an update site's checks (no path from the header to a latch avoids the check blocks `hs`, xa-air-pwf-avoid-p),
/// added to `acc`.
[[nodiscard]] AlVal xa_air_pwf_every_hdrs(auto rpo, auto blocks, auto preds, auto rn, auto hs, auto succ, auto acc) {
  if (al_is_null(rpo)) {
    return acc;
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto es = al_get(preds, b);
    const auto rb = xa_air_opt_rn_get(rn, b);
    return xa_air_pwf_every_hdrs(
      al_tail(rpo),
      blocks,
      preds,
      rn,
      hs,
      succ,
      [&]() -> AlVal {
        if ((xa_list_len(xa_air_blk_params(blk)) > int64_t{6}) &&
          al_is_pair(es) &&
          al_truthy(xa_air_pwf_retreat_p(es, rb, rn)) &&
          (!(al_truthy(xa_air_pwf_versioned_p(blk, es, blocks)))) &&
          (al_has(hs, b) ||
            (!(al_truthy(xa_air_pwf_avoid_p(
              al_get(succ, b),
              b,
              hs,
              xa_obj_x64_str_set(xa_air_pwf_latches(es, rb, rn, nullptr), AlMap{}),
              succ,
              AlMap{}
            )))))) {
          return al_put(acc, b, true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Forward proof walk over the blocks of `rpo` (reverse post-order): `(exits fl hdrs)`, `exits` mapping each walked
/// block to the proofs at the end of its instructions and `hdrs` the cycle headers that may carry proofs. The first
/// walk (`pass2` nil) starts every cycle header empty; the second (`pass2` its dominance data, see
/// xa-air-pwf-dom-info) joins those of `hdrs` (xa-air-pwf-carry-ok-p over the wide headers `ev`), with the first walk's
/// exits seeded into `exits` (every block's own entry is rewritten before a later block reads it, so only back edges see
/// a seeded state).
[[nodiscard]] AlVal xa_air_pwf_walk(auto rpo, auto blocks, auto preds, auto irr, auto rn, auto wsite, auto exits, auto fl, auto pass2, auto hdrs, auto ev, auto ro_fns) {
  if (al_is_null(rpo)) {
    return al_list(exits, fl, hdrs);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto es = al_get(preds, b);
    const auto hard = xa_air_pwf_barrier_p(b, blk, es, irr, rn);
    const auto cyc = al_and(
      (!al_truthy(hard)),
      [&]() -> AlVal {
        return xa_air_pwf_retreat_p(es, xa_air_opt_rn_get(rn, b), rn);
      }
    );
    const auto carry = al_and(cyc, [&]() -> AlVal { return xa_air_pwf_carry_ok_p(blk, b, es, blocks, ev); });
    const auto jr = [&]() -> AlVal {
      if (al_truthy(hard) || (al_truthy(cyc) && (!(al_truthy(pass2) && al_truthy(carry))))) {
        return al_cons(AlMap{}, fl);
      } else {
        return xa_air_pwf_join(
          b,
          xa_air_blk_params(blk),
          es,
          exits,
          wsite,
          fl,
          al_if(al_truthy(cyc), [&]() { return pass2; }, [&]() { return nullptr; })
        );
      }
    }();
    const auto insts = xa_air_blk_insts(blk);
    const auto st = xa_air_pwf_xfer(insts, int64_t{0}, xa_air_v_ninsts(insts), al_head(jr), ro_fns);
    return xa_air_pwf_walk(
      al_tail(rpo),
      blocks,
      preds,
      irr,
      rn,
      wsite,
      al_put(exits, b, st),
      al_tail(jr),
      pass2,
      al_if(al_truthy(carry), [&]() { return al_put(hdrs, b, true); }, [&]() { return hdrs; }),
      ev,
      ro_fns
    );
  }
}

/// Rewrite decisions `(site . proof)` of the sites whose container is proven of the site's kind at the end of their
/// check block H: proof t (H's checks are redundant) or the flag that proves it.
[[nodiscard]] AlVal xa_air_pwf_decide(auto sites, auto exits, auto acc) {
  if (al_is_null(sites)) {
    return acc;
  } else {
    const auto s = al_head(sites);
    const auto st = al_get(exits, al_nth(int64_t{0}, s));
    const auto pf = al_if(al_is_null(st), [&]() { return nullptr; }, [&]() { return al_get(st, al_nth(int64_t{4}, s)); });
    return xa_air_pwf_decide(
      al_tail(sites),
      exits,
      al_if((al_is_pair(pf) && al_eq(al_head(pf), al_nth(int64_t{5}, s))), [&]() { return al_cons(al_cons(s, al_tail(pf)), acc); }, [&]() { return acc; })
    );
  }
}

/// Map from probe block index to its site.
[[nodiscard]] AlVal xa_air_pwf_wsite(auto sites, auto m) {
  if (al_is_null(sites)) {
    return m;
  } else {
    return xa_air_pwf_wsite(
      al_tail(sites),
      al_put(m, al_nth(int64_t{1}, al_head(sites)), al_head(sites))
    );
  }
}

/// Flag names the decisions test, consed onto `acc`.
[[nodiscard]] AlVal xa_air_pwf_dec_flags(auto decs, auto acc) {
  if (al_is_null(decs)) {
    return acc;
  } else if (al_is_str(al_tail(al_head(decs)))) {
    return xa_air_pwf_dec_flags(al_tail(decs), al_cons(al_tail(al_head(decs)), acc));
  } else {
    return xa_air_pwf_dec_flags(al_tail(decs), acc);
  }
}

/// Incoming flags forwarded by the edge arguments `args`, consed onto `acc`.
[[nodiscard]] AlVal xa_air_pwf_arg_flags(auto args, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else {
    const auto o = al_tail(al_head(args));
    return xa_air_pwf_arg_flags(
      al_tail(args),
      al_if(al_eq(xa_air_v_op_tag(o), al_sym("var")), [&]() { return al_cons(xa_air_v_op_arg1(o), acc); }, [&]() { return acc; })
    );
  }
}

/// Close the flags of `work` over the incoming flags their edge arguments forward: map name -> t.
[[nodiscard]] AlVal xa_air_pwf_need(auto work, auto fm, auto need) {
  if (al_is_null(work)) {
    return need;
  } else if (al_has(need, al_head(work))) {
    return xa_air_pwf_need(al_tail(work), fm, need);
  } else {
    return xa_air_pwf_need(
      xa_air_pwf_arg_flags(al_nth(int64_t{3}, al_get(fm, al_head(work))), al_tail(work)),
      fm,
      al_put(need, al_head(work), true)
    );
  }
}

/// Needed flag records grouped by their join block: map block -> records (one fixed order for params and arguments).
[[nodiscard]] AlVal xa_air_pwf_bflags(auto recs, auto need, auto m) {
  if (al_is_null(recs)) {
    return m;
  } else if (al_has(need, al_nth(int64_t{0}, al_head(recs)))) {
    const auto r = al_head(recs);
    const auto old = al_get(m, al_nth(int64_t{1}, r));
    return xa_air_pwf_bflags(
      al_tail(recs),
      need,
      al_put(m, al_nth(int64_t{1}, r), al_cons(r, al_if(al_is_null(old), [&]() { return nullptr; }, [&]() { return old; })))
    );
  } else {
    return xa_air_pwf_bflags(al_tail(recs), need, m);
  }
}

/// Flag arguments of the records `recs` on the edge `key` (0 when the edge was not recorded).
[[nodiscard]] AlVal xa_air_pwf_rec_args(auto recs, auto key, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else {
    const auto a = xa_air_h2l_trap_find(key, al_nth(int64_t{3}, al_head(recs)));
    return xa_air_pwf_rec_args(
      al_tail(recs),
      key,
      al_cons(al_if(al_is_null(a), [&]() { return al_list(al_sym("imm-i"), int64_t{0}); }, [&]() { return al_tail(a); }), acc)
    );
  }
}

/// Block reference `ref` (arm `arm` of block `p`) with the flag arguments of its target appended.
[[nodiscard]] AlVal xa_air_pwf_ref_args(auto ref, auto p, auto arm, auto blkidx, auto bflags) {
  const auto tg = al_get(blkidx, xa_air_v_op_arg1(ref));
  const auto recs = al_if(al_is_null(tg), [&]() { return nullptr; }, [&]() { return al_get(bflags, tg); });
  if (al_is_null(recs)) {
    return ref;
  } else {
    return al_list(
      al_sym("blk-ref"),
      xa_air_v_op_arg1(ref),
      xa_append_fast(
        xa_air_v_op_arg2(ref),
        xa_air_pwf_rec_args(recs, xa_air_pwf_ekey(p, arm), nullptr)
      )
    );
  }
}

/// Block `p` with flag arguments on its `jump`/`br` edges and flag parameters for its own needed flags. A cycle
/// header of the second walk (`hdrs`) also names each of its flags in a `pwfc-<flag>` attribute for
/// xa-air-pwf-uncarry-fn.
[[nodiscard]] AlVal xa_air_pwf_rw_block(auto blk, auto p, auto blkidx, auto bflags, auto hdrs) {
  const auto term = xa_air_blk_term(blk);
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
  const auto reg_p = al_is_pair(xa_air_pwf_edges(term, p, blkidx));
  const auto nargs = [&]() -> AlVal {
    if (!al_truthy(reg_p)) {
      return targs;
    } else if (al_equal(top, "jump")) {
      return al_list(xa_air_pwf_ref_args(al_head(targs), p, int64_t{0}, blkidx, bflags));
    } else {
      return al_list(
        al_head(targs),
        xa_air_pwf_ref_args(al_nth(int64_t{1}, targs), p, int64_t{1}, blkidx, bflags),
        xa_air_pwf_ref_args(al_nth(int64_t{2}, targs), p, int64_t{2}, blkidx, bflags)
      );
    }
  }();
  const auto recs = al_get(bflags, p);
  const auto params = al_if(al_is_null(recs), [&]() { return xa_air_blk_params(blk); }, [&]() { return xa_append_fast(xa_air_blk_params(blk), xa_air_pwf_flag_params(recs, nullptr)); });
  if (al_is_null(recs) && al_equal(nargs, targs)) {
    return blk;
  } else {
    return xa_air_mk_blk(
      xa_air_blk_id(blk),
      xa_air_blk_name(blk),
      params,
      xa_air_blk_insts(blk),
      [&]() -> AlVal {
        if (al_truthy(reg_p)) {
          return xa_air_mk_term(
            xa_air_term_op(term),
            nargs,
            xa_air_term_src(term),
            xa_air_term_attrs(term)
          );
        } else {
          return term;
        }
      }(),
      al_if(al_has(hdrs, p), [&]() { return xa_air_pwf_carry_attrs(recs, xa_air_blk_attrs(blk)); }, [&]() { return xa_air_blk_attrs(blk); })
    );
  }
}

/// Block attributes `attrs` with a `pwfc-<flag>` entry for each flag record of `recs`.
[[nodiscard]] AlVal xa_air_pwf_carry_attrs(auto recs, auto attrs) {
  if (al_is_null(recs)) {
    return attrs;
  } else {
    return xa_air_pwf_carry_attrs(
      al_tail(recs),
      al_cons(al_cat("pwfc-", al_nth(int64_t{0}, al_head(recs))), attrs)
    );
  }
}

/// i64 flag parameters of the records `recs`.
[[nodiscard]] AlVal xa_air_pwf_flag_params(auto recs, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else {
    return xa_air_pwf_flag_params(
      al_tail(recs),
      al_cons(al_list(al_nth(int64_t{0}, al_head(recs)), "i64", nullptr), acc)
    );
  }
}

/// Rewrite the blocks `b..nb-1` (`xa-air-pwf-rw-block`) into a list.
[[nodiscard]] AlVal xa_air_pwf_rw_blocks(auto blocks, auto b, auto nb, auto blkidx, auto bflags, auto hdrs, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    return xa_air_pwf_rw_blocks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      bflags,
      hdrs,
      al_cons(xa_air_pwf_rw_block(al_vec_ref(blocks, b), b, blkidx, bflags, hdrs), acc)
    );
  }
}

/// Instructions `i..n-1` of `insts` followed by the list `tail`, as a vector.
[[nodiscard]] AlVal xa_air_pwf_take(auto insts, auto i, auto n, auto tail, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(xa_rev_prepend(acc, tail));
  } else {
    return xa_air_pwf_take(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      tail,
      al_cons(xa_air_v_inst_at(insts, i), acc)
    );
  }
}

/// Number of trailing instructions of H that form its single-use sandbox check (`s = tc.load sandbox; c = s != 2`,
/// or just `c`): those move into the check block H2 (or die with H's checks).
[[nodiscard]] AlVal xa_air_pwf_sb_tail(auto insts, auto c, auto uses) {
  const auto n = xa_air_v_ninsts(insts);
  const auto last = al_if((n > int64_t{0}), [&]() { return xa_air_v_inst_at(insts, al_fx_sub(n, int64_t{1})); }, [&]() { return nullptr; });
  const auto c_p = ((!al_is_null(last)) &&
    al_equal(xa_air_pwf_dst(last), c) &&
    al_equal(al_get(uses, c), int64_t{1}));
  const auto prev = al_if((al_truthy(c_p) && (n > int64_t{1})), [&]() { return xa_air_v_inst_at(insts, al_fx_sub(n, int64_t{2})); }, [&]() { return nullptr; });
  const auto s = al_if(al_is_null(prev), [&]() { return nullptr; }, [&]() { return xa_air_pwf_dst(prev); });
  if (!al_truthy(c_p)) {
    return int64_t{0};
  } else if ((!al_is_null(s)) &&
    al_equal(xa_air_pwf_op(prev), "l.tc.load") &&
    al_equal(al_get(uses, s), int64_t{1}) &&
    al_equal(xa_air_pwf_var(al_head(xa_air_inst_args(last))), s)) {
    return int64_t{2};
  } else {
    return int64_t{1};
  }
}

/// Block `blk` with `"pwf-cold"` prepended to its attributes when not already present (layout-only hint for RA; leaves
/// AIR-L `"cold"` queries in `loop_slp` untouched).
[[nodiscard]] AlVal xa_air_pwf_mark_cold(auto blk) {
  const auto at = xa_air_blk_attrs(blk);
  if (al_truthy(xa_air_v_has_attr_p(at, "pwf-cold"))) {
    return blk;
  } else {
    return xa_air_mk_blk(
      xa_air_blk_id(blk),
      xa_air_blk_name(blk),
      xa_air_blk_params(blk),
      xa_air_blk_insts(blk),
      xa_air_blk_term(blk),
      al_cons("pwf-cold", at)
    );
  }
}

/// Mark every block id in `bs` (a flagged site's private probe/guard chain) as `"pwf-cold"` in `hmap`.
[[nodiscard]] AlVal xa_air_pwf_cold_ids(auto bs, auto bv, auto hmap) {
  if (al_is_null(bs)) {
    return hmap;
  } else {
    const auto id = al_head(bs);
    const auto cur = al_get(hmap, id);
    return xa_air_pwf_cold_ids(
      al_tail(bs),
      bv,
      al_put(hmap, id, xa_air_pwf_mark_cold(al_if(al_is_null(cur), [&]() { return al_vec_ref(bv, id); }, [&]() { return cur; })))
    );
  }
}

/// Apply one decision to its check block H (read from the rewritten blocks `bv`): H's checks become
/// `br (flag == 0) H2 P` (P on the false arm, so the proven path is the fall-through) with the new block H2 (block
/// index `nid`, marked `"pwf-cold"` so RA sinks all rare check diamonds off the hot fall-through) holding H's sandbox
/// check and original terminator, or a plain `jump P` for a proof t. Returns `(fl new-h h2-or-nil)`.
[[nodiscard]] AlVal xa_air_pwf_rw_site(auto dec, auto bv, auto uses, auto fl, auto nid) {
  const auto s = al_head(dec);
  const auto h = al_nth(int64_t{0}, s);
  const auto hb = al_vec_ref(bv, h);
  const auto insts = xa_air_blk_insts(hb);
  const auto n = xa_air_v_ninsts(insts);
  const auto term = xa_air_blk_term(hb);
  const auto k = xa_air_pwf_sb_tail(insts, xa_air_pwf_var(al_head(xa_air_term_args(term))), uses);
  const auto pref = al_list(
    al_sym("blk-ref"),
    xa_air_blk_name(al_vec_ref(bv, al_nth(int64_t{2}, s))),
    nullptr
  );
  if (al_eq(al_tail(dec), true)) {
    return al_list(
      fl,
      xa_air_mk_blk(
        h,
        xa_air_blk_name(hb),
        xa_air_blk_params(hb),
        xa_air_pwf_take(insts, int64_t{0}, al_fx_sub(n, k), nullptr, nullptr),
        xa_air_mk_term("jump", al_list(pref), xa_air_term_src(term), nullptr),
        xa_air_blk_attrs(hb)
      ),
      nullptr
    );
  } else {
    const auto tr = xa_air_pwf_fresh("pwt_", fl);
    const auto br = xa_air_pwf_fresh("pwfb_", al_tail(tr));
    const auto tst = xa_air_mk_inst(
      al_list(al_list(al_head(tr), "b1")),
      "l.eq",
      al_list(al_list(al_sym("var"), al_tail(dec)), al_list(al_sym("imm-i"), int64_t{0})),
      nullptr,
      nullptr,
      nullptr
    );
    return al_list(
      al_tail(br),
      xa_air_mk_blk(
        h,
        xa_air_blk_name(hb),
        xa_air_blk_params(hb),
        xa_air_pwf_take(insts, int64_t{0}, al_fx_sub(n, k), al_list(tst), nullptr),
        xa_air_mk_term(
          "br",
          al_list(
            al_list(al_sym("var"), al_head(tr)),
            al_list(al_sym("blk-ref"), al_head(br), nullptr),
            pref
          ),
          xa_air_term_src(term),
          nullptr
        ),
        xa_air_blk_attrs(hb)
      ),
      xa_air_mk_blk(
        nid,
        al_head(br),
        nullptr,
        xa_air_pwf_take(insts, al_fx_sub(n, k), n, nullptr, nullptr),
        term,
        al_list("pwf-cold")
      )
    );
  }
}

/// Apply every decision: `(fl hmap extra)` with `hmap` mapping each check block index (and flagged sites' private
/// probe/guard blocks, marked `"pwf-cold"`) to its new block and `extra` the new H2 blocks (reverse order, indices from `nid`).
[[nodiscard]] AlVal xa_air_pwf_rw_sites(auto decs, auto bv, auto uses, auto fl, auto hmap, auto extra, auto nid) {
  if (al_is_null(decs)) {
    return al_list(fl, hmap, extra);
  } else {
    const auto dec = al_head(decs);
    const auto s = al_head(dec);
    const auto r = xa_air_pwf_rw_site(dec, bv, uses, fl, nid);
    const auto hm1 = al_put(hmap, al_nth(int64_t{0}, s), al_nth(int64_t{1}, r));
    const auto hm2 = al_if(al_is_null(al_nth(int64_t{2}, r)), [&]() { return hm1; }, [&]() { return xa_air_pwf_cold_ids(al_cons(al_nth(int64_t{1}, s), al_nth(int64_t{6}, s)), bv, hm1); });
    return xa_air_pwf_rw_sites(
      al_tail(decs),
      bv,
      uses,
      al_nth(int64_t{0}, r),
      hm2,
      al_if(al_is_null(al_nth(int64_t{2}, r)), [&]() { return extra; }, [&]() { return al_cons(al_nth(int64_t{2}, r), extra); }),
      al_if(al_is_null(al_nth(int64_t{2}, r)), [&]() { return nid; }, [&]() { return al_fx_add(nid, int64_t{1}); })
    );
  }
}

/// Final block list: each block of `bv` (or its rewritten check block from `hmap`) followed by the new H2 blocks.
[[nodiscard]] AlVal xa_air_pwf_assemble(auto bv, auto i, auto nb, auto hmap, auto extra, auto acc) {
  if (i >= nb) {
    return xa_air_list_to_vec(xa_rev_prepend(acc, al_reverse(extra)));
  } else {
    const auto nbk = al_get(hmap, i);
    return xa_air_pwf_assemble(
      bv,
      al_fx_add(i, int64_t{1}),
      nb,
      hmap,
      extra,
      al_cons(al_if(al_is_null(nbk), [&]() { return al_vec_ref(bv, i); }, [&]() { return nbk; }), acc)
    );
  }
}

/// Three-walk proof pass: walk 1 treats cycle headers as barriers (discovering proofs established inside loops);
/// walk 2 seeds walk 1's exits to create loop-carried header flags `pwf_H` and propagate them along safe non-writing
/// paths; walk 3 seeds walk 2's exits with the same flag-name memo so safe non-writing back-edges preserve `pwf_H`
/// instead of resetting it to 0 (any unsafe op still kills proofs to 0). Returns `(exits fl hdrs)`.
[[nodiscard]] AlVal xa_air_pwf_walks(auto rr, auto blocks, auto preds, auto irr, auto wsite, auto fl0, auto sites, auto ro_fns) {
  const auto ev = xa_air_pwf_every_hdrs(
    al_head(rr),
    blocks,
    preds,
    al_tail(rr),
    xa_air_sroa_defs_dsts(sites, AlMap{}),
    xa_air_pwf_succ_map(al_map_keys(preds), preds, AlMap{}),
    AlMap{}
  );
  const auto w1 = xa_air_pwf_walk(
    al_head(rr),
    blocks,
    preds,
    irr,
    al_tail(rr),
    wsite,
    AlMap{},
    fl0,
    nullptr,
    AlMap{},
    ev,
    ro_fns
  );
  if (al_len(al_nth(int64_t{2}, w1)) == int64_t{0}) {
    return w1;
  } else {
    const auto dom = xa_air_pwf_dom_info(rr, blocks, al_len(blocks), preds);
    const auto fl1 = al_nth(int64_t{1}, w1);
    const auto w2 = xa_air_pwf_walk(
      al_head(rr),
      blocks,
      preds,
      irr,
      al_tail(rr),
      wsite,
      al_nth(int64_t{0}, w1),
      al_list(
        al_nth(int64_t{0}, fl1),
        nullptr,
        al_nth(int64_t{2}, fl1),
        al_nth(int64_t{3}, fl1),
        al_nth(int64_t{4}, fl1)
      ),
      dom,
      AlMap{},
      ev,
      ro_fns
    );
    const auto fl2 = al_nth(int64_t{1}, w2);
    if (al_is_null(al_nth(int64_t{1}, fl2))) {
      return w2;
    } else {
      return xa_air_pwf_walk(
        al_head(rr),
        blocks,
        preds,
        irr,
        al_tail(rr),
        wsite,
        al_nth(int64_t{0}, w2),
        al_list(
          al_nth(int64_t{0}, fl2),
          nullptr,
          al_nth(int64_t{2}, fl2),
          al_nth(int64_t{3}, fl2),
          al_nth(int64_t{4}, fl2)
        ),
        dom,
        AlMap{},
        ev,
        ro_fns
      );
    }
  }
}

/// Flag records `recs` with every forwarded incoming flag that no record of `names` defines replaced by 0 (a
/// first-walk flag that the second walk did not recreate; a 0 always runs the checks).
[[nodiscard]] AlVal xa_air_pwf_sanitize(auto recs, auto names, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else {
    const auto r = al_head(recs);
    return xa_air_pwf_sanitize(
      al_tail(recs),
      names,
      al_cons(al_list(
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        xa_air_pwf_sanitize_args(al_nth(int64_t{3}, r), names, nullptr)
      ), acc)
    );
  }
}

/// Edge arguments `args` of one flag record with undefined incoming flags replaced by 0.
[[nodiscard]] AlVal xa_air_pwf_sanitize_args(auto args, auto names, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto o = al_tail(al_head(args));
    return xa_air_pwf_sanitize_args(
      al_tail(args),
      names,
      al_cons(al_if((al_eq(xa_air_v_op_tag(o), al_sym("var")) && (!(al_has(names, xa_air_v_op_arg1(o))))), [&]() { return al_cons(al_head(al_head(args)), al_list(al_sym("imm-i"), int64_t{0})); }, [&]() { return al_head(args); }), acc)
    );
  }
}

/// Run the pass on a function that has at least one ownership probe: first fuse straight-line store chains, then
/// run site discovery, proof walks, decisions, needed flags and the rewrite (followed by CFG cleanup when needed).
[[nodiscard]] AlVal xa_air_pwf_run(auto fn, auto blocks, auto nb, auto ro_fns) {
  const auto blkidx0 = xa_air_fn_blkidx(fn);
  const auto cfg0 = xa_air_pwf_cfg(blocks, int64_t{0}, nb, blkidx0, AlMap{}, AlMap{});
  const auto preds0 = al_head(cfg0);
  const auto defs0 = xa_air_pwf_defs(blocks, int64_t{0}, nb, nullptr, int64_t{0}, AlMap{});
  const auto uses0 = xa_air_pwf_uses(blocks, int64_t{0}, nb, AlMap{});
  const auto sites0 = xa_air_pwf_sites(blocks, int64_t{0}, nb, preds0, defs0, uses0, blkidx0, nullptr);
  const auto fn_c = [&]() -> AlVal {
    if ((xa_list_len(sites0) >= int64_t{2}) &&
      (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "opt-size")))) &&
      (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "wasm-compact"))))) {
      return xa_air_pwf_fuse_chains(fn, blocks, nb, blkidx0, preds0, al_tail(cfg0), uses0, sites0);
    } else {
      return fn;
    }
  }();
  const auto fused = (!(al_eq(fn_c, fn)));
  const auto fn_2 = fn_c;
  const auto blocks_2 = al_if(al_truthy(fused), [&]() { return xa_air_fn_blocks(fn_2); }, [&]() { return blocks; });
  const auto nb_2 = al_if(al_truthy(fused), [&]() { return al_len(blocks_2); }, [&]() { return nb; });
  const auto blkidx = al_if(al_truthy(fused), [&]() { return xa_air_fn_blkidx(fn_2); }, [&]() { return blkidx0; });
  const auto cfg = al_if(al_truthy(fused), [&]() { return xa_air_pwf_cfg(blocks_2, int64_t{0}, nb_2, blkidx, AlMap{}, AlMap{}); }, [&]() { return cfg0; });
  const auto preds = al_head(cfg);
  const auto defs = al_if(al_truthy(fused), [&]() { return xa_air_pwf_defs(blocks_2, int64_t{0}, nb_2, nullptr, int64_t{0}, AlMap{}); }, [&]() { return defs0; });
  const auto uses = al_if(al_truthy(fused), [&]() { return xa_air_pwf_uses(blocks_2, int64_t{0}, nb_2, AlMap{}); }, [&]() { return uses0; });
  const auto sites = al_if(al_truthy(fused), [&]() { return xa_air_pwf_sites(blocks_2, int64_t{0}, nb_2, preds, defs, uses, blkidx, nullptr); }, [&]() { return sites0; });
  const auto rr = al_if(al_is_null(sites), [&]() { return nullptr; }, [&]() { return xa_air_opt_blks_rpo(blocks_2, blkidx); });
  const auto wr = [&]() -> AlVal {
    if (al_is_null(sites)) {
      return nullptr;
    } else {
      return xa_air_pwf_walks(
        rr,
        blocks_2,
        preds,
        al_tail(cfg),
        xa_air_pwf_wsite(sites, AlMap{}),
        al_list(int64_t{0}, nullptr, xa_air_fn_valtbl(fn_2), blkidx, AlMap{}),
        sites,
        ro_fns
      );
    }
  }();
  const auto decs = al_if(al_is_null(wr), [&]() { return nullptr; }, [&]() { return xa_air_pwf_decide(sites, al_nth(int64_t{0}, wr), nullptr); });
  if (al_is_null(decs)) {
    return fn_2;
  } else {
    const auto fl = al_nth(int64_t{1}, wr);
    const auto fm = xa_obj_x64_sym_map(al_nth(int64_t{1}, fl), AlMap{});
    const auto recs = xa_air_pwf_sanitize(al_nth(int64_t{1}, fl), fm, nullptr);
    const auto need = xa_air_pwf_need(
      xa_air_pwf_dec_flags(decs, nullptr),
      xa_obj_x64_sym_map(recs, AlMap{}),
      AlMap{}
    );
    const auto bv = xa_air_list_to_vec(
      xa_air_pwf_rw_blocks(
        blocks_2,
        int64_t{0},
        nb_2,
        blkidx,
        xa_air_pwf_bflags(recs, need, AlMap{}),
        al_nth(int64_t{2}, wr),
        nullptr
      )
    );
    const auto sr = xa_air_pwf_rw_sites(decs, bv, uses, fl, AlMap{}, nullptr, nb_2);
    const auto fn1 = xa_air_opt_rebuild_fn(
      fn_2,
      xa_air_pwf_assemble(
        bv,
        int64_t{0},
        nb_2,
        al_nth(int64_t{1}, sr),
        al_nth(int64_t{2}, sr),
        nullptr
      )
    );
    if (al_truthy(xa_air_pwf_any_elim_p(decs))) {
      return xa_air_opt_l_cfg_dce(fn1);
    } else {
      return fn1;
    }
  }
}

/// True when some decision is a proof t (a site whose checks the rewrite bypasses entirely).
[[nodiscard]] AlVal xa_air_pwf_any_elim_p(auto decs) {
  if (al_is_null(decs)) {
    return nullptr;
  } else if (al_eq(al_tail(al_head(decs)), true)) {
    return true;
  } else {
    return xa_air_pwf_any_elim_p(al_tail(decs));
  }
}

/// Thread writable-container proofs between the chained inline FBIP updates of AIR-L function `fn` (see the module
/// header), preserving proofs across calls to read-only leaves. The module pipeline schedules loop passes afterward.
[[nodiscard]] AlVal xa_air_opt_pwf_fn_ro(auto fn, auto ro_fns) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  if ((nb < int64_t{4}) || (!(al_truthy(xa_air_pwf_any_probe_p(blocks, int64_t{0}, nb))))) {
    return fn;
  } else if (!(al_truthy(xa_air_pwf_entry_loop_p(blocks, int64_t{0}, nb, xa_air_blk_name(al_at_c<0>(blocks)))))) {
    return xa_air_pwf_run(fn, blocks, nb, ro_fns);
  } else {
    const auto fn1 = xa_air_opt_rebuild_fn(
      fn,
      xa_air_list_to_vec(
        xa_air_opt_licm_entry_pre(
          xa_air_opt_licm_vec_to_list(blocks, al_fx_sub(nb, int64_t{1}), nullptr),
          nullptr,
          xa_air_fn_blkidx(fn),
          xa_air_fn_valtbl(fn)
        )
      )
    );
    const auto b1 = xa_air_fn_blocks(fn1);
    const auto fn2 = xa_air_pwf_run(fn1, b1, al_len(b1), ro_fns);
    if (al_eq(fn2, fn1)) {
      return fn;
    } else {
      return fn2;
    }
  }
}

/// Apply writable-check elision without assuming any read-only callees.
[[nodiscard]] AlVal xa_air_opt_pwf_fn(auto fn) {
  return xa_air_opt_pwf_fn_ro(fn, nullptr);
}

/// True when the terminator of some block of `b..nb-1` names the entry block `ename` (a loop through the entry).
[[nodiscard]] AlVal xa_air_pwf_entry_loop_p(auto blocks, auto b, auto nb, auto ename) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto term = xa_air_blk_term(al_vec_ref(blocks, b));
    return al_and(
      (!al_is_null(term)),
      [&]() -> AlVal {
        return xa_air_pwf_names_blk_p(xa_air_term_args(term), ename);
      }
    );
  }())) {
    return true;
  } else {
    return xa_air_pwf_entry_loop_p(blocks, al_fx_add(b, int64_t{1}), nb, ename);
  }
}

/// True when some `blk-ref` operand of `ops` (including `sw-arm` targets) names `bname`.
[[nodiscard]] AlVal xa_air_pwf_names_blk_p(auto ops, auto bname) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_is_pair(al_head(ops)) &&
    al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("blk-ref")) &&
    al_equal(xa_air_v_op_arg1(al_head(ops)), bname)) {
    return true;
  } else if (al_is_pair(al_head(ops)) &&
    al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("sw-arm")) &&
    al_is_pair(al_tail(al_head(ops))) &&
    al_is_pair(al_tail(al_tail(al_head(ops)))) &&
    al_is_pair(al_nth(int64_t{2}, al_head(ops))) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, al_head(ops))), al_sym("blk-ref")) &&
    al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, al_head(ops))), bname)) {
    return true;
  } else {
    return xa_air_pwf_names_blk_p(al_tail(ops), bname);
  }
}

/// `(cm . dead)` over the blocks `b..nb-1`: `cm` maps each block name with `pwfc-` flags to the set of their parameter
/// indices, `dead` is the set of those flag names.
[[nodiscard]] AlVal xa_air_pwf_carry_map(auto blocks, auto b, auto nb, auto cm, auto dead) {
  if (b >= nb) {
    return al_cons(cm, dead);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto names = xa_air_pwf_carry_names(xa_air_blk_attrs(blk), AlMap{});
    if (al_len(names) == int64_t{0}) {
      return xa_air_pwf_carry_map(blocks, al_fx_add(b, int64_t{1}), nb, cm, dead);
    } else {
      return xa_air_pwf_carry_map(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        al_put(cm, xa_air_blk_name(blk), xa_air_pwf_carry_idx(xa_air_blk_params(blk), int64_t{0}, names, AlMap{})),
        xa_obj_x64_str_set(al_map_keys(names), dead)
      );
    }
  }
}

/// Set of the flag names that the `pwfc-` attributes of `attrs` name.
[[nodiscard]] AlVal xa_air_pwf_carry_names(auto attrs, auto acc) {
  if (al_is_null(attrs)) {
    return acc;
  } else if (al_is_str(al_head(attrs)) && al_string_eq_at(al_head(attrs), int64_t{0}, "pwfc-")) {
    return xa_air_pwf_carry_names(
      al_tail(attrs),
      al_put(acc, al_sub(al_head(attrs), int64_t{5}, al_len(al_head(attrs))), true)
    );
  } else {
    return xa_air_pwf_carry_names(al_tail(attrs), acc);
  }
}

/// Set of the indices (from `j`) of the parameters of `params` named in `names`.
[[nodiscard]] AlVal xa_air_pwf_carry_idx(auto params, auto j, auto names, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    return xa_air_pwf_carry_idx(
      al_tail(params),
      al_fx_add(j, int64_t{1}),
      names,
      al_if(al_has(names, xa_air_v_param_name(al_head(params))), [&]() { return al_put(acc, j, true); }, [&]() { return acc; })
    );
  }
}

/// The elements of `xs` (from index `j`) whose indices are not in the set `ix`.
[[nodiscard]] AlVal xa_air_pwf_drop_idx(auto xs, auto j, auto ix, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_air_pwf_drop_idx(
      al_tail(xs),
      al_fx_add(j, int64_t{1}),
      ix,
      al_if(al_has(ix, j), [&]() { return acc; }, [&]() { return al_cons(al_head(xs), acc); })
    );
  }
}

/// Terminator operands `targs` with the flag arguments of every edge into a flagged header (`cm`) dropped.
[[nodiscard]] AlVal xa_air_pwf_uncarry_targs(auto targs, auto cm, auto acc) {
  if (al_is_null(targs)) {
    return al_reverse(acc);
  } else {
    const auto o = al_head(targs);
    const auto ix = al_if((al_is_pair(o) && al_eq(xa_air_v_op_tag(o), al_sym("blk-ref"))), [&]() { return al_get(cm, xa_air_v_op_arg1(o)); }, [&]() { return nullptr; });
    return xa_air_pwf_uncarry_targs(
      al_tail(targs),
      cm,
      al_cons([&]() -> AlVal {
        if (al_is_null(ix)) {
          return o;
        } else {
          return al_list(
            al_sym("blk-ref"),
            xa_air_v_op_arg1(o),
            xa_air_pwf_drop_idx(xa_air_v_op_arg2(o), int64_t{0}, ix, nullptr)
          );
        }
      }(), acc)
    );
  }
}

/// Instructions of a block whose terminator `br c T F` tests `c = (l.eq 0 0)`, a revoked flag's site test: the
/// test's definition dropped when it is `c`'s only use, else unchanged (`(insts . jump-p)`).
[[nodiscard]] AlVal xa_air_pwf_uncarry_test(auto insts, auto term, auto uses) {
  const auto n = xa_air_v_ninsts(insts);
  const auto last = al_if((n > int64_t{0}), [&]() { return xa_air_v_inst_at(insts, al_fx_sub(n, int64_t{1})); }, [&]() { return nullptr; });
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  const auto c = [&]() -> AlVal {
    if ((!al_is_null(term)) &&
      al_equal(al_str(xa_air_term_op(term)), "br") &&
      (xa_list_len(targs) == int64_t{3})) {
      return xa_air_pwf_var(al_head(targs));
    } else {
      return nullptr;
    }
  }();
  const auto largs = al_if(al_is_null(last), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(last); });
  if ((!al_is_null(c)) &&
    al_equal(xa_air_pwf_dst(last), c) &&
    al_equal(xa_air_pwf_op(last), "l.eq") &&
    al_equal(al_get(uses, c), int64_t{1}) &&
    (xa_list_len(largs) == int64_t{2}) &&
    al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(int64_t{0}, largs), int64_t{0})) &&
    al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(int64_t{1}, largs), int64_t{0}))) {
    return al_cons(xa_air_pwf_take(insts, int64_t{0}, al_fx_sub(n, int64_t{1}), nullptr, nullptr), true);
  } else {
    return al_cons(insts, nullptr);
  }
}

/// The blocks `b..nb-1` of `bv` (flag substitution already applied) without the flag parameters of the headers in
/// `cm`, without their in-edge flag arguments, and with each site test on a revoked flag folded to a jump to its
/// check block, as a list.
[[nodiscard]] AlVal xa_air_pwf_uncarry_blocks(auto bv, auto b, auto nb, auto cm, auto uses, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(bv, b);
    const auto term = xa_air_blk_term(blk);
    const auto ix = al_get(cm, xa_air_blk_name(blk));
    const auto tr = xa_air_pwf_uncarry_test(xa_air_blk_insts(blk), term, uses);
    const auto nterm = [&]() -> AlVal {
      if (al_is_null(term)) {
        return term;
      } else if (al_truthy(al_tail(tr))) {
        return xa_air_mk_term(
          "jump",
          al_list(al_nth(int64_t{1}, xa_air_term_args(term))),
          xa_air_term_src(term),
          nullptr
        );
      } else {
        return xa_air_mk_term(
          xa_air_term_op(term),
          xa_air_pwf_uncarry_targs(xa_air_term_args(term), cm, nullptr),
          xa_air_term_src(term),
          xa_air_term_attrs(term)
        );
      }
    }();
    return xa_air_pwf_uncarry_blocks(
      bv,
      al_fx_add(b, int64_t{1}),
      nb,
      cm,
      uses,
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        al_if(al_is_null(ix), [&]() { return xa_air_blk_params(blk); }, [&]() { return xa_air_pwf_drop_idx(xa_air_blk_params(blk), int64_t{0}, ix, nullptr); }),
        al_head(tr),
        nterm,
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Substitution map that replaces each flag name of `ns` by the immediate 0.
[[nodiscard]] AlVal xa_air_pwf_zero_subst(auto ns, auto m) {
  if (al_is_null(ns)) {
    return m;
  } else {
    return xa_air_pwf_zero_subst(
      al_tail(ns),
      al_put(m, al_head(ns), al_list(al_sym("imm-i"), int64_t{0}))
    );
  }
}

/// Revoke every loop-carried writable flag of AIR-L function `fn`: the `pwfc-` flag parameters of each cycle header
/// are removed with their edge arguments, every use becomes 0 and each site test on one jumps to its full checks,
/// which then run on every iteration. The ACR pass calls this before it puts a preemption poll, a GC safepoint that
/// may move or retire a container, at every cycle header.
[[nodiscard]] AlVal xa_air_pwf_uncarry_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  const auto cd = xa_air_pwf_carry_map(blocks, int64_t{0}, nb, AlMap{}, AlMap{});
  if (al_len(al_head(cd)) == int64_t{0}) {
    return fn;
  } else {
    const auto bv = xa_air_opt_apply_subst_blks(
      blocks,
      int64_t{0},
      nb,
      xa_air_pwf_zero_subst(al_map_keys(al_tail(cd)), AlMap{}),
      nullptr
    );
    const auto uses = xa_air_pwf_uses(bv, int64_t{0}, nb, AlMap{});
    return xa_air_opt_rebuild_fn(
      fn,
      xa_air_list_to_vec(xa_air_pwf_uncarry_blocks(bv, int64_t{0}, nb, al_head(cd), uses, nullptr))
    );
  }
}

/// True when AIR-H instruction `ins` is a freeze site (a call of `rt_fbip_strbuf_to_str` on one variable).
[[nodiscard]] AlVal xa_air_sbf_site_p(auto ins) {
  const auto args = xa_air_inst_args(ins);
  return (al_equal(xa_air_pwf_op(ins), "call.rt") &&
    (xa_list_len(args) == int64_t{2}) &&
    al_equal(xa_air_v_callee_name(args), "rt_fbip_strbuf_to_str") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")));
}

/// True when some instruction of the blocks `b..nb-1` (from instruction `i` of block `b`) is a freeze site.
[[nodiscard]] AlVal xa_air_sbf_any_p(auto blocks, auto b, auto nb, auto i) {
  if (b >= nb) {
    return nullptr;
  } else if (i >= xa_air_v_ninsts(xa_air_blk_insts(al_vec_ref(blocks, b)))) {
    return xa_air_sbf_any_p(blocks, al_fx_add(b, int64_t{1}), nb, int64_t{0});
  } else if (al_truthy(xa_air_sbf_site_p(xa_air_v_inst_at(xa_air_blk_insts(al_vec_ref(blocks, b)), i)))) {
    return true;
  } else {
    return xa_air_sbf_any_p(blocks, b, nb, al_fx_add(i, int64_t{1}));
  }
}

/// Operands whose value instruction `ins` may return: the operand of a check, a refinement or a copy, both arms of a
/// select, and the builder of a builder routine (an append or clear returns its builder when it reuses it in place;
/// `strbuf-new` takes a capacity, not a builder, and always returns a fresh one).
[[nodiscard]] AlVal xa_air_sbf_alias_ops(auto ins) {
  const auto op = xa_air_pwf_op(ins);
  const auto args = xa_air_inst_args(ins);
  const auto rtn = al_if((al_equal(op, "call.rt") && al_is_pair(al_tail(args))), [&]() { return xa_air_v_callee_name(args); }, [&]() { return nullptr; });
  if (al_equal(op, "h.check") || al_equal(op, "h.refine") || al_equal(op, "l.copy")) {
    return args;
  } else if (al_equal(op, "h.select") || al_equal(op, "l.select")) {
    return al_tail(args);
  } else if ((!al_is_null(rtn)) &&
    (!(al_equal(rtn, "rt_b_strbuf_new"))) &&
    al_truthy(xa_word_strbuf_rt_p(rtn))) {
    return al_list(al_nth(int64_t{1}, args));
  } else {
    return nullptr;
  }
}

/// True when the SSA name `m` is a variable operand of `ops` (at any depth).
[[nodiscard]] AlVal xa_air_sbf_names_p(auto m, auto ops) {
  return xa_air_h2l_bce_mem_p(m, xa_air_sbf_vars(ops, nullptr));
}

/// Key of parameter `j` of block `b` in the incoming-argument map.
[[nodiscard]] AlVal xa_air_sbf_pkey(auto b, auto j) {
  return al_cat(al_str(b), al_cat(" ", al_str(j)));
}

/// Map `m` with use record `u` added to the list of SSA name `n`.
[[nodiscard]] AlVal xa_air_sbf_add(auto m, auto n, auto u) {
  const auto old = al_get(m, n);
  return al_put(m, n, al_cons(u, al_if(al_is_null(old), [&]() { return nullptr; }, [&]() { return old; })));
}

/// True when operand worklist `stk` contains a block reference at any depth.
[[nodiscard]] AlVal xa_air_sbf_blkref_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (!al_is_pair(al_head(stk))) {
    return xa_air_sbf_blkref_p(al_tail(stk));
  } else if (al_eq(al_head(al_head(stk)), al_sym("blk-ref"))) {
    return true;
  } else {
    return xa_air_sbf_blkref_p(xa_append_fast(al_head(stk), al_tail(stk)));
  }
}

/// Use records `(b pos kind x)` of every `var` (at any depth) of operand worklist `stk` into map `m`.
[[nodiscard]] AlVal xa_air_sbf_use_stk(auto stk, auto b, auto pos, auto kind, auto x, auto m) {
  if (al_is_null(stk)) {
    return m;
  } else {
    const auto o = al_head(stk);
    if (!al_is_pair(o)) {
      return xa_air_sbf_use_stk(al_tail(stk), b, pos, kind, x, m);
    } else if (al_eq(al_head(o), al_sym("var")) && al_is_pair(al_tail(o))) {
      return xa_air_sbf_use_stk(
        al_tail(stk),
        b,
        pos,
        kind,
        x,
        xa_air_sbf_add(m, al_nth(int64_t{1}, o), al_list(b, pos, kind, x))
      );
    } else {
      return xa_air_sbf_use_stk(xa_append_fast(o, al_tail(stk)), b, pos, kind, x, m);
    }
  }
}

/// Variable names (at any depth) of operand worklist `stk`, consed onto `acc`.
[[nodiscard]] AlVal xa_air_sbf_vars(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto o = al_head(stk);
    if (!al_is_pair(o)) {
      return xa_air_sbf_vars(al_tail(stk), acc);
    } else if (al_eq(al_head(o), al_sym("var")) && al_is_pair(al_tail(o))) {
      return xa_air_sbf_vars(al_tail(stk), al_cons(al_nth(int64_t{1}, o), acc));
    } else {
      return xa_air_sbf_vars(xa_append_fast(o, al_tail(stk)), acc);
    }
  }
}

/// Scan state `(defs uses pin)` with the arguments `args` (from index `j`) of an edge into block index `tg`: each
/// variable gets an 'arg use `(tg . j)` and joins the incoming list of that parameter.
[[nodiscard]] AlVal xa_air_sbf_arg_uses(auto args, auto j, auto tg, auto b, auto pos, auto sc) {
  if (al_is_null(args)) {
    return sc;
  } else {
    const auto a = al_head(args);
    return xa_air_sbf_arg_uses(
      al_tail(args),
      al_fx_add(j, int64_t{1}),
      tg,
      b,
      pos,
      [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(a), al_sym("var"))) {
          return al_list(
            al_nth(int64_t{0}, sc),
            xa_air_sbf_add(
              al_nth(int64_t{1}, sc),
              xa_air_v_op_arg1(a),
              al_list(b, pos, al_sym("arg"), al_cons(tg, j))
            ),
            xa_air_sbf_add(al_nth(int64_t{2}, sc), xa_air_sbf_pkey(tg, j), xa_air_v_op_arg1(a))
          );
        } else {
          return sc;
        }
      }()
    );
  }
}

/// Scan state with the terminator operands `targs` of block `b`: jump and br targets bind arguments, and any other
/// operand is an opaque use.
[[nodiscard]] AlVal xa_air_sbf_term_uses(auto targs, auto b, auto pos, auto blkidx, auto sc) {
  if (al_is_null(targs)) {
    return sc;
  } else {
    const auto o = al_head(targs);
    const auto tg = al_if((al_is_pair(o) && al_eq(xa_air_v_op_tag(o), al_sym("blk-ref"))), [&]() { return al_get(blkidx, xa_air_v_op_arg1(o)); }, [&]() { return nullptr; });
    return xa_air_sbf_term_uses(
      al_tail(targs),
      b,
      pos,
      blkidx,
      [&]() -> AlVal {
        if (al_is_null(tg)) {
          return al_list(
            al_nth(int64_t{0}, sc),
            xa_air_sbf_use_stk(
              al_list(o),
              b,
              pos,
              al_sym("opaque"),
              nullptr,
              al_nth(int64_t{1}, sc)
            ),
            al_nth(int64_t{2}, sc)
          );
        } else {
          return xa_air_sbf_arg_uses(xa_air_v_op_arg2(o), int64_t{0}, tg, b, pos, sc);
        }
      }()
    );
  }
}

/// Definition records `(b -1 nil j)` of the parameters `ps` (from index `j`) of block `b` into map `m`.
[[nodiscard]] AlVal xa_air_sbf_param_defs(auto ps, auto j, auto b, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    return xa_air_sbf_param_defs(
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      b,
      al_put(m, xa_air_v_param_name(al_head(ps)), al_list(b, int64_t{-1}, nullptr, j))
    );
  }
}

/// Scan state with the instructions `i..n-1` of block `b`: definitions `(b i ins)` and their operand uses ('inst,
/// or 'opaque for an instruction that names a block).
[[nodiscard]] AlVal xa_air_sbf_scan_insts(auto insts, auto i, auto n, auto b, auto sc) {
  if (i >= n) {
    return sc;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto args = xa_air_inst_args(ins);
    const auto d = xa_air_pwf_dst(ins);
    return xa_air_sbf_scan_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      al_list(
        al_if(al_is_null(d), [&]() { return al_nth(int64_t{0}, sc); }, [&]() { return al_put(al_nth(int64_t{0}, sc), d, al_list(b, i, ins)); }),
        xa_air_sbf_use_stk(
          args,
          b,
          i,
          (al_truthy(xa_air_sbf_blkref_p(args)) ? al_sym("opaque") : al_sym("inst")),
          ins,
          al_nth(int64_t{1}, sc)
        ),
        al_nth(int64_t{2}, sc)
      )
    );
  }
}

/// Scan state `(defs uses pin)` of the blocks `b..nb-1`; terminator uses sit at position `ninsts`.
[[nodiscard]] AlVal xa_air_sbf_scan(auto blocks, auto b, auto nb, auto blkidx, auto sc) {
  if (b >= nb) {
    return sc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto n = xa_air_v_ninsts(insts);
    const auto sc1 = xa_air_sbf_scan_insts(
      insts,
      int64_t{0},
      n,
      b,
      al_list(
        xa_air_sbf_param_defs(xa_air_blk_params(blk), int64_t{0}, b, al_nth(int64_t{0}, sc)),
        al_nth(int64_t{1}, sc),
        al_nth(int64_t{2}, sc)
      )
    );
    const auto term = xa_air_blk_term(blk);
    return xa_air_sbf_scan(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      al_if(al_is_null(term), [&]() { return sc1; }, [&]() { return xa_air_sbf_term_uses(xa_air_term_args(term), b, n, blkidx, sc1); })
    );
  }
}

/// Names the definition record `d` aliases: the alias operands of its instruction (xa-air-sbf-alias-ops), or every
/// argument passed to a block parameter.
[[nodiscard]] AlVal xa_air_sbf_def_links(auto d, auto pin) {
  if (al_is_null(d)) {
    return nullptr;
  } else if (al_nth(int64_t{1}, d) == int64_t{-1}) {
    return al_get(pin, xa_air_sbf_pkey(al_nth(int64_t{0}, d), al_nth(int64_t{3}, d)));
  } else {
    return xa_air_sbf_vars(xa_air_sbf_alias_ops(al_nth(int64_t{2}, d)), nullptr);
  }
}

/// Names the use records `us` of the SSA name `m` alias (the destination of an instruction that may return `m`, the
/// parameter a block argument binds), consed onto `acc`.
[[nodiscard]] AlVal xa_air_sbf_use_links(auto m, auto us, auto blocks, auto acc) {
  if (al_is_null(us)) {
    return acc;
  } else {
    const auto u = al_head(us);
    const auto k = al_nth(int64_t{2}, u);
    const auto p = al_if(al_eq(k, al_sym("arg")), [&]() { return al_nth(al_tail(al_nth(int64_t{3}, u)), xa_air_blk_params(al_vec_ref(blocks, al_head(al_nth(int64_t{3}, u))))); }, [&]() { return nullptr; });
    const auto nm = [&]() -> AlVal {
      if (al_eq(k, al_sym("arg"))) {
        if (al_is_null(p)) {
          return nullptr;
        } else {
          return xa_air_v_param_name(p);
        }
      } else if (al_eq(k, al_sym("inst")) &&
        al_truthy(xa_air_sbf_names_p(m, xa_air_sbf_alias_ops(al_nth(int64_t{3}, u))))) {
        return xa_air_pwf_dst(al_nth(int64_t{3}, u));
      } else {
        return nullptr;
      }
    }();
    return xa_air_sbf_use_links(
      m,
      al_tail(us),
      blocks,
      al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return al_cons(nm, acc); })
    );
  }
}

/// Class `cls` (name -> t) closed over the worklist `wl` (see xa-air-sbf-def-links and xa-air-sbf-use-links).
[[nodiscard]] AlVal xa_air_sbf_class(auto wl, auto cls, auto defs, auto uses, auto pin, auto blocks) {
  if (al_is_null(wl)) {
    return cls;
  } else if (al_has(cls, al_head(wl))) {
    return xa_air_sbf_class(al_tail(wl), cls, defs, uses, pin, blocks);
  } else {
    const auto m = al_head(wl);
    return xa_air_sbf_class(
      xa_append_fast(
        xa_air_sbf_def_links(al_get(defs, m), pin),
        xa_air_sbf_use_links(m, al_get(uses, m), blocks, al_tail(wl))
      ),
      al_put(cls, m, true),
      defs,
      uses,
      pin,
      blocks
    );
  }
}

/// True when every occurrence of SSA name `m` among call arguments `xs` (starting at 0-based index `j`) sits in a
/// direct `(var m)` operand whose bit is set in borrow mask `bm` (guaranteed non-escaping by `xa_comp_borrow.aln`).
[[nodiscard]] AlVal xa_air_sbf_borrow_args_ok_p(auto m, auto xs, auto j, auto bm) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto a = al_head(xs);
    if (al_is_pair(a) &&
      al_eq(al_head(a), al_sym("var")) &&
      al_is_pair(al_tail(a)) &&
      al_is_null(al_tail(al_tail(a)))) {
      if (al_equal(al_nth(int64_t{1}, a), m)) {
        return al_and(
          (j < int64_t{60}),
          [&]() -> AlVal {
            return al_and(
              (!((bm & al_shl(int64_t{1}, j)) == int64_t{0})),
              [&]() -> AlVal {
                return xa_air_sbf_borrow_args_ok_p(m, al_tail(xs), al_fx_add(j, int64_t{1}), bm);
              }
            );
          }
        );
      } else {
        return xa_air_sbf_borrow_args_ok_p(m, al_tail(xs), al_fx_add(j, int64_t{1}), bm);
      }
    } else if (al_truthy(xa_air_sbf_names_p(m, al_list(a)))) {
      return nullptr;
    } else {
      return xa_air_sbf_borrow_args_ok_p(m, al_tail(xs), al_fx_add(j, int64_t{1}), bm);
    }
  }
}

/// True when `ins` is a direct `call` carrying a verified `(attr bmask B)` and every occurrence of `m` in its
/// operands is lent to a proven `&` borrow slot (never a non-borrowing sibling argument or callee).
[[nodiscard]] AlVal xa_air_sbf_borrow_call_p(auto m, auto ins) {
  if (!(al_equal(xa_air_pwf_op(ins), "call"))) {
    return nullptr;
  } else {
    const auto bh = xa_air_v_get_attr(xa_air_inst_attrs(ins), "bmask");
    const auto args = xa_air_inst_args(ins);
    return al_and(
      al_is_pair(bh),
      [&]() -> AlVal {
        return al_and(
          al_is_int(al_tail(bh)),
          [&]() -> AlVal {
            return al_and(
              (al_tail(bh) > int64_t{0}),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(args),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_truthy(xa_air_sbf_names_p(m, al_list(al_head(args)))))),
                      [&]() -> AlVal {
                        return xa_air_sbf_borrow_args_ok_p(m, al_tail(args), int64_t{0}, al_tail(bh));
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
}

/// True when the use record `u` of the class member `m` neither extends the class (a block argument, an alias
/// operand) nor only reads its value (the builder length, predicate, both to-str calls, identity/nil tests, or a
/// verified `&` borrow slot of a direct `call`).
[[nodiscard]] AlVal xa_air_sbf_escape_p(auto m, auto u) {
  const auto k = al_nth(int64_t{2}, u);
  if (al_eq(k, al_sym("arg"))) {
    return nullptr;
  } else if (!(al_eq(k, al_sym("inst")))) {
    return true;
  } else {
    const auto ins = al_nth(int64_t{3}, u);
    const auto op = xa_air_pwf_op(ins);
    const auto rtn = al_if(al_equal(op, "call.rt"), [&]() { return xa_air_v_callee_name(xa_air_inst_args(ins)); }, [&]() { return nullptr; });
    return (!(al_truthy(xa_air_sbf_names_p(m, xa_air_sbf_alias_ops(ins))) ||
      al_equal(op, "h.is") ||
      al_equal(op, "h.eq") ||
      al_equal(op, "h.null") ||
      al_equal(rtn, "rt_b_strbuf_len") ||
      al_equal(rtn, "rt_b_strbufp") ||
      al_equal(rtn, "rt_b_strbuf_to_str") ||
      al_equal(rtn, "rt_fbip_strbuf_to_str") ||
      al_truthy(xa_air_sbf_borrow_call_p(m, ins))));
  }
}

/// True when some use record of `us` (the uses of class member `m`) escapes.
[[nodiscard]] AlVal xa_air_sbf_any_escape_p(auto m, auto us) {
  if (al_is_null(us)) {
    return nullptr;
  } else if (al_truthy(xa_air_sbf_escape_p(m, al_head(us)))) {
    return true;
  } else {
    return xa_air_sbf_any_escape_p(m, al_tail(us));
  }
}

/// True when some use record of `us` lies in block `x` after position `pos` (-2: anywhere in the block).
[[nodiscard]] AlVal xa_air_sbf_use_in_p(auto us, auto x, auto pos) {
  if (al_is_null(us)) {
    return nullptr;
  } else if ((al_nth(int64_t{0}, al_head(us)) == x) && (al_nth(int64_t{1}, al_head(us)) > pos)) {
    return true;
  } else {
    return xa_air_sbf_use_in_p(al_tail(us), x, pos);
  }
}

/// Block indices of `xs` not in the set `seen`, consed onto `acc`.
[[nodiscard]] AlVal xa_air_sbf_unseen(auto xs, auto seen, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_has(seen, al_head(xs))) {
    return xa_air_sbf_unseen(al_tail(xs), seen, acc);
  } else {
    return xa_air_sbf_unseen(
      al_tail(xs),
      al_put(seen, al_head(xs), true),
      al_cons(al_head(xs), acc)
    );
  }
}

/// True when a use of `us` is reachable along the blocks of worklist `wl` before the path enters block `db` (the
/// value's definition block, nil when unknown); `seen` holds the blocks already queued.
[[nodiscard]] AlVal xa_air_sbf_reach_p(auto wl, auto db, auto us, auto succ, auto seen) {
  if (al_is_null(wl)) {
    return nullptr;
  } else {
    const auto x = al_head(wl);
    if ((!al_is_null(db)) && (x == db)) {
      return xa_air_sbf_reach_p(al_tail(wl), db, us, succ, seen);
    } else if (al_truthy(xa_air_sbf_use_in_p(us, x, int64_t{-2}))) {
      return true;
    } else {
      const auto nx = xa_air_sbf_unseen(al_get(succ, x), seen, nullptr);
      return xa_air_sbf_reach_p(
        xa_append_fast(nx, al_tail(wl)),
        db,
        us,
        succ,
        xa_obj_x64_str_set(nx, seen)
      );
    }
  }
}

/// True when class member `m` may be used after the freeze site at instruction `si` of block `sb`: a later use in
/// that block (unless `m` is only defined there after the site), or a use reachable from the block's successors.
[[nodiscard]] AlVal xa_air_sbf_live_after_p(auto m, auto sb, auto si, auto defs, auto uses, auto succ) {
  const auto d = al_get(defs, m);
  const auto db = al_if(al_is_null(d), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, d); });
  const auto us = al_get(uses, m);
  if ((!al_is_null(db)) && (db == sb) && (al_nth(int64_t{1}, d) > si)) {
    return nullptr;
  } else if (al_truthy(xa_air_sbf_use_in_p(us, sb, si))) {
    return true;
  } else {
    const auto s0 = al_get(succ, sb);
    return xa_air_sbf_reach_p(s0, db, us, succ, xa_obj_x64_str_set(s0, AlMap{}));
  }
}

/// True when no member of `ms` escapes or is live after the freeze site at instruction `i` of block `b`.
[[nodiscard]] AlVal xa_air_sbf_members_ok_p(auto ms, auto b, auto i, auto defs, auto uses, auto succ) {
  if (al_is_null(ms)) {
    return true;
  } else if (al_truthy(xa_air_sbf_any_escape_p(al_head(ms), al_get(uses, al_head(ms))))) {
    return nullptr;
  } else if (al_truthy(xa_air_sbf_live_after_p(al_head(ms), b, i, defs, uses, succ))) {
    return nullptr;
  } else {
    return xa_air_sbf_members_ok_p(al_tail(ms), b, i, defs, uses, succ);
  }
}

/// Successor map (block index -> list) of the blocks `b..nb-1`: every block an instruction or the terminator names,
/// plus each handler block of `hl` (an exception may reach a handler from anywhere).
[[nodiscard]] AlVal xa_air_sbf_succ(auto blocks, auto b, auto nb, auto blkidx, auto hl, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto r0 = xa_air_pwf_irr_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), blkidx, AlMap{});
    const auto r1 = al_if(al_is_null(term), [&]() { return r0; }, [&]() { return xa_air_pwf_irr_stk(xa_air_term_args(term), blkidx, r0); });
    return xa_air_sbf_succ(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      hl,
      al_put(m, b, xa_append_fast(hl, al_map_keys(r1)))
    );
  }
}

/// Indices of the handler blocks of `b..nb-1`, consed onto `acc`.
[[nodiscard]] AlVal xa_air_sbf_handlers(auto blocks, auto b, auto nb, auto acc) {
  if (b >= nb) {
    return acc;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler"))) {
    return xa_air_sbf_handlers(blocks, al_fx_add(b, int64_t{1}), nb, al_cons(b, acc));
  } else {
    return xa_air_sbf_handlers(blocks, al_fx_add(b, int64_t{1}), nb, acc);
  }
}

/// Demoted site set ("b i" -> t) of the freeze sites among the instructions of the blocks `b..nb-1` (from
/// instruction `i`) that fail xa-air-sbf-members-ok-p.
[[nodiscard]] AlVal xa_air_sbf_demote(auto blocks, auto b, auto nb, auto i, auto sc, auto succ, auto dem) {
  if (b >= nb) {
    return dem;
  } else if (i >= xa_air_v_ninsts(xa_air_blk_insts(al_vec_ref(blocks, b)))) {
    return xa_air_sbf_demote(blocks, al_fx_add(b, int64_t{1}), nb, int64_t{0}, sc, succ, dem);
  } else {
    const auto ins = xa_air_v_inst_at(xa_air_blk_insts(al_vec_ref(blocks, b)), i);
    return xa_air_sbf_demote(
      blocks,
      b,
      nb,
      al_fx_add(i, int64_t{1}),
      sc,
      succ,
      [&]() -> AlVal {
        if (al_truthy(xa_air_sbf_site_p(ins)) &&
          (!(al_truthy(xa_air_sbf_members_ok_p(
            al_map_keys(xa_air_sbf_class(
              al_list(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(ins)))),
              AlMap{},
              al_nth(int64_t{0}, sc),
              al_nth(int64_t{1}, sc),
              al_nth(int64_t{2}, sc),
              blocks
            )),
            b,
            i,
            al_nth(int64_t{0}, sc),
            al_nth(int64_t{1}, sc),
            succ
          ))))) {
          return al_put(dem, xa_air_sbf_pkey(b, i), true);
        } else {
          return dem;
        }
      }()
    );
  }
}

/// The instructions `i..n-1` of block `b` (list `acc` reversed in front) with every demoted site calling the copying
/// `rt_b_strbuf_to_str`, as a vector.
[[nodiscard]] AlVal xa_air_sbf_rw_insts(auto insts, auto i, auto n, auto b, auto dem, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    return xa_air_sbf_rw_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      dem,
      al_cons([&]() -> AlVal {
        if (al_has(dem, xa_air_sbf_pkey(b, i))) {
          return xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            xa_air_inst_op(ins),
            al_cons(al_list(al_sym("imm-sym"), "rt_b_strbuf_to_str"), al_tail(xa_air_inst_args(ins))),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
          );
        } else {
          return ins;
        }
      }(), acc)
    );
  }
}

/// The blocks `b..nb-1` with their demoted sites rewritten (xa-air-sbf-rw-insts), as a list.
[[nodiscard]] AlVal xa_air_sbf_rw_blocks(auto blocks, auto b, auto nb, auto dem, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    return xa_air_sbf_rw_blocks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      dem,
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_sbf_rw_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), b, dem, nullptr),
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Check every freeze site of AIR-H function `fn` (see the section header): a site that fails calls the copying
/// `rt_b_strbuf_to_str` instead. A function without a site is returned unchanged after one scan.
[[nodiscard]] AlVal xa_air_sbf_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  if (!(al_truthy(xa_air_sbf_any_p(blocks, int64_t{0}, nb, int64_t{0})))) {
    return fn;
  } else {
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto sc = xa_air_sbf_scan(blocks, int64_t{0}, nb, blkidx, al_list(AlMap{}, AlMap{}, AlMap{}));
    const auto succ = xa_air_sbf_succ(
      blocks,
      int64_t{0},
      nb,
      blkidx,
      xa_air_sbf_handlers(blocks, int64_t{0}, nb, nullptr),
      AlMap{}
    );
    const auto dem = xa_air_sbf_demote(blocks, int64_t{0}, nb, int64_t{0}, sc, succ, AlMap{});
    if (al_len(dem) == int64_t{0}) {
      return fn;
    } else {
      return xa_air_opt_rebuild_fn(
        fn,
        xa_air_list_to_vec(xa_air_sbf_rw_blocks(blocks, int64_t{0}, nb, dem, nullptr))
      );
    }
  }
}

/// Occurrences of the names of want among the edge arguments args of block b into block tgt (from position k),
/// prepended to acc as `(name b (tgt . position))`.
[[nodiscard]] AlVal xa_air_pwf_memo_occ_args(auto args, int64_t b, auto tgt, int64_t k, auto want, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else if (al_is_pair(al_head(args)) &&
    al_eq(al_head(al_head(args)), al_sym("var")) &&
    al_has(want, al_nth(int64_t{1}, al_head(args)))) {
    return xa_air_pwf_memo_occ_args(
      al_tail(args),
      b,
      tgt,
      al_fx_add(k, int64_t{1}),
      want,
      al_cons(al_list(al_nth(int64_t{1}, al_head(args)), b, al_cons(tgt, k)), acc)
    );
  } else {
    return xa_air_pwf_memo_occ_args(al_tail(args), b, tgt, al_fx_add(k, int64_t{1}), want, acc);
  }
}

/// Occurrences of the names of want among operands ops of block b, prepended to acc as `(name b where)`: where is
/// the instruction index, `(target . position)` for an edge argument, -1 for another terminator operand and -2 for a
/// parameter fact.
[[nodiscard]] AlVal xa_air_pwf_memo_occ_ops(auto ops, int64_t b, auto where, auto want, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto op = al_head(ops);
    if (!al_is_pair(op)) {
      return xa_air_pwf_memo_occ_ops(al_tail(ops), b, where, want, acc);
    } else if (al_eq(al_head(op), al_sym("var"))) {
      return xa_air_pwf_memo_occ_ops(
        al_tail(ops),
        b,
        where,
        want,
        al_if(al_has(want, al_nth(int64_t{1}, op)), [&]() { return al_cons(al_list(al_nth(int64_t{1}, op), b, where), acc); }, [&]() { return acc; })
      );
    } else if (al_eq(al_head(op), al_sym("blk-ref"))) {
      return xa_air_pwf_memo_occ_ops(
        al_tail(ops),
        b,
        where,
        want,
        xa_air_pwf_memo_occ_args(
          al_nth(int64_t{2}, op),
          b,
          al_nth(int64_t{1}, op),
          int64_t{0},
          want,
          acc
        )
      );
    } else if (al_eq(al_head(op), al_sym("sw-arm"))) {
      return xa_air_pwf_memo_occ_ops(
        al_cons(al_nth(int64_t{2}, op), al_tail(ops)),
        b,
        where,
        want,
        acc
      );
    } else {
      return xa_air_pwf_memo_occ_ops(al_tail(ops), b, where, want, acc);
    }
  }
}

/// xa-air-pwf-memo-occ-ops over the operands and `len-of` facts of insts[i..n) of block b.
[[nodiscard]] AlVal xa_air_pwf_memo_occ_insts(std::vector<AlVal> insts, int64_t i, int64_t n, int64_t b, auto want, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    return xa_air_pwf_memo_occ_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      want,
      xa_air_pwf_memo_occ_ops(
        xa_air_opt_licm_sink_fact_ops(xa_air_inst_facts(ins), xa_air_inst_args(ins)),
        b,
        i,
        want,
        acc
      )
    );
  }
}

/// Every occurrence (xa-air-pwf-memo-occ-ops) of the names of want in blocks[b..nb), as a name -> list map.
[[nodiscard]] AlVal xa_air_pwf_memo_occ(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto want, auto acc) {
  if (b >= nb) {
    return xa_air_pwf_memo_group(acc, AlMap{});
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto a1 = xa_air_pwf_memo_occ_ops(
      xa_air_opt_licm_sink_pfact_ops(xa_air_blk_params(blk), nullptr),
      b,
      int64_t{-2},
      want,
      acc
    );
    const auto a2 = xa_air_pwf_memo_occ_insts(insts, int64_t{0}, al_len(insts), b, want, a1);
    return xa_air_pwf_memo_occ(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      want,
      al_if(al_is_null(term), [&]() { return a2; }, [&]() { return xa_air_pwf_memo_occ_ops(xa_air_term_args(term), b, int64_t{-1}, want, a2); })
    );
  }
}

/// Groups occurrence records by name.
[[nodiscard]] AlVal xa_air_pwf_memo_group(auto os, auto acc) {
  if (al_is_null(os)) {
    return acc;
  } else {
    return xa_air_pwf_memo_group(
      al_tail(os),
      al_put(acc, al_head(al_head(os)), al_cons(al_head(os), al_get(acc, al_head(al_head(os)))))
    );
  }
}

/// Position of the parameter named v in the parameter list ps (from k), or -1.
[[nodiscard]] int64_t xa_air_pwf_memo_ppos(auto ps, auto v, int64_t k) {
  if (al_is_null(ps)) {
    return int64_t{-1};
  } else if (al_equal(xa_air_v_param_name(al_head(ps)), v)) {
    return k;
  } else {
    return xa_air_pwf_memo_ppos(al_tail(ps), v, al_fx_add(k, int64_t{1}));
  }
}

/// True when instruction ins is `(l.val.bits m)`, with m its only operand.
[[nodiscard]] AlVal xa_air_pwf_memo_bits_of_p(auto ins, auto m) {
  const auto args = xa_air_inst_args(ins);
  return al_and(
    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.val.bits"),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(args),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_tail(args)),
            [&]() -> AlVal {
              return xa_air_opt_licm_sink_var_is_p(al_head(args), m);
            }
          );
        }
      );
    }
  );
}

/// Classifies the occurrences os of memo parameter m (position k of the block named hn): `(x w keeps)` with x the block
/// of its single nil test `(= (W i64) (l.val.bits m))` (w = its index) and keeps the occurrences outside the test and
/// the self edges (into hn at k); nil when m has a second test or a parameter-fact read.
[[nodiscard]] AlVal xa_air_pwf_memo_classify(auto os, auto m, auto hn, int64_t k, std::vector<AlVal> blocks, auto st) {
  if (al_is_null(os)) {
    return st;
  } else {
    const auto o = al_head(os);
    const auto where = al_nth(int64_t{2}, o);
    if (al_is_pair(where) && al_equal(al_head(where), hn) && (al_tail(where) == k)) {
      return xa_air_pwf_memo_classify(al_tail(os), m, hn, k, blocks, st);
    } else if (al_is_int(where) &&
      (where >= int64_t{0}) &&
      (al_nth(int64_t{0}, st) < int64_t{0}) &&
      al_truthy(xa_air_pwf_memo_bits_of_p(
        al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, al_nth(int64_t{1}, o))), where),
        m
      ))) {
      return xa_air_pwf_memo_classify(
        al_tail(os),
        m,
        hn,
        k,
        blocks,
        al_list(al_nth(int64_t{1}, o), where, al_nth(int64_t{2}, st))
      );
    } else if (al_is_int(where) && (where == int64_t{-2})) {
      return nullptr;
    } else {
      return xa_air_pwf_memo_classify(
        al_tail(os),
        m,
        hn,
        k,
        blocks,
        al_list(
          al_nth(int64_t{0}, st),
          al_nth(int64_t{1}, st),
          al_cons(o, al_nth(int64_t{2}, st))
        )
      );
    }
  }
}

/// Raw parameter position of the pure memo parameter at position k of header block h (see the section header), or -1.
/// The memo m is pure when it has no parameter fact (nil must fit it), it is read only by one nil test (see
/// xa-air-pwf-memo-test-pos) and by the not-nil arm of that test, and every edge passing it back into h passes the raw
/// parameter unchanged too (xa-air-pwf-memo-pairs-ok-p).
[[nodiscard]] int64_t xa_air_pwf_memo_raw_pos(int64_t h, int64_t k, std::vector<AlVal> blocks, auto blkidx, auto unsafe) {
  const auto hb = al_vec_ref(blocks, h);
  const auto ps = xa_air_blk_params(hb);
  const auto m = al_if(((k < xa_list_len(ps)) && al_is_null(xa_air_v_param_facts(al_nth(k, ps)))), [&]() { return xa_air_v_param_name(al_nth(k, ps)); }, [&]() { return nullptr; });
  const auto cl = [&]() -> AlVal {
    if (al_is_null(m)) {
      return nullptr;
    } else {
      return xa_air_pwf_memo_classify(
        al_get(xa_air_pwf_memo_occ(
          blocks,
          int64_t{0},
          al_len(blocks),
          al_put(AlMap{}, m, true),
          nullptr
        ), m),
        m,
        xa_air_blk_name(hb),
        k,
        blocks,
        al_list(int64_t{-1}, int64_t{-1}, nullptr)
      );
    }
  }();
  const auto pr = [&]() -> AlVal {
    if (al_is_null(cl) ||
      (al_nth(int64_t{0}, cl) < int64_t{0}) ||
      al_is_null(al_nth(int64_t{2}, cl)) ||
      al_is_pair(al_tail(al_nth(int64_t{2}, cl)))) {
      return int64_t{-1};
    } else {
      return xa_air_pwf_memo_test_pos(
        al_nth(int64_t{0}, cl),
        al_nth(int64_t{1}, cl),
        al_head(al_nth(int64_t{2}, cl)),
        m,
        ps,
        blocks,
        blkidx,
        unsafe
      );
    }
  }();
  if ((pr >= int64_t{0}) &&
    al_truthy(xa_air_pwf_memo_pairs_ok_p(
      blocks,
      int64_t{0},
      al_len(blocks),
      xa_air_blk_name(hb),
      k,
      pr,
      m,
      xa_air_v_param_name(al_nth(pr, ps))
    ))) {
    return pr;
  } else {
    return int64_t{-1};
  }
}

/// True when every edge into the block named hn that passes the memo m at position k also passes the raw parameter
/// rn at position pr, checked over the terminators of blocks[b..nb): the memo then always boxes the current raw value,
/// or is nil.
[[nodiscard]] AlVal xa_air_pwf_memo_pairs_ok_p(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto hn, int64_t k, int64_t pr, auto m, auto rn) {
  if (b >= nb) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto term = xa_air_blk_term(al_vec_ref(blocks, b));
    return ((!al_is_null(term)) &&
      (!(al_truthy(xa_air_pwf_memo_pairs_ops_p(xa_air_term_args(term), hn, k, pr, m, rn)))));
  }())) {
    return nullptr;
  } else {
    return xa_air_pwf_memo_pairs_ok_p(blocks, al_fx_add(b, int64_t{1}), nb, hn, k, pr, m, rn);
  }
}

/// xa-air-pwf-memo-pairs-ok-p over the terminator operands ops (`blk-ref` targets, alone or in a `sw-arm`).
[[nodiscard]] AlVal xa_air_pwf_memo_pairs_ops_p(auto ops, auto hn, int64_t k, int64_t pr, auto m, auto rn) {
  if (al_is_null(ops)) {
    return true;
  } else {
    const auto op = al_head(ops);
    const auto br = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(op), al_sym("blk-ref"))) {
        return op;
      } else if (al_eq(xa_air_v_op_tag(op), al_sym("sw-arm")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, op)), al_sym("blk-ref"))) {
        return al_nth(int64_t{2}, op);
      } else {
        return nullptr;
      }
    }();
    const auto args = al_if(((!al_is_null(br)) && al_equal(al_nth(int64_t{1}, br), hn)), [&]() { return al_nth(int64_t{2}, br); }, [&]() { return nullptr; });
    return al_and(
      al_or(
        al_is_null(args),
        [&]() -> AlVal {
          return al_or(
            (!(al_truthy(xa_air_opt_licm_sink_var_is_p(al_nth(k, args), m)))),
            [&]() -> AlVal {
              return xa_air_opt_licm_sink_var_is_p(al_nth(pr, args), rn);
            }
          );
        }
      ),
      [&]() -> AlVal {
        return xa_air_pwf_memo_pairs_ops_p(al_tail(ops), hn, k, pr, m, rn);
      }
    );
  }
}

/// Raw parameter position for the nil test at index w of block x and the single other read kp of the memo m: the test
/// is `(= (W i64) (l.val.bits m))`, `(= (C b1) (l.eq W (i 7)))` and the terminator `br C T F` of x (W and C read
/// nowhere else), x lies off every cycle (it runs at most once per call), and the arms qualify
/// (xa-air-pwf-memo-arms); else -1.
[[nodiscard]] int64_t xa_air_pwf_memo_test_pos(int64_t x, int64_t w, auto kp, auto m, auto ps, std::vector<AlVal> blocks, auto blkidx, auto unsafe) {
  const auto xb = al_vec_ref(blocks, x);
  const auto insts = xa_air_blk_insts(xb);
  const auto wn = xa_air_v_dst_name(xa_air_opt_licm_sink_dst(al_vec_ref(insts, w)));
  const auto term = xa_air_blk_term(xb);
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  const auto cn = [&]() -> AlVal {
    if ((!al_is_null(wn)) &&
      (xa_list_len(targs) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var"))) {
      return al_nth(int64_t{1}, al_head(targs));
    } else {
      return nullptr;
    }
  }();
  const auto ow = [&]() -> AlVal {
    if (al_is_null(cn)) {
      return nullptr;
    } else {
      return xa_air_pwf_memo_occ(
        blocks,
        int64_t{0},
        al_len(blocks),
        al_put(al_put(AlMap{}, wn, true), cn, true),
        nullptr
      );
    }
  }();
  if (al_is_null(cn) || (!(al_equal(al_str(xa_air_term_op(term)), "br")))) {
    return int64_t{-1};
  } else if (!(al_truthy(xa_air_pwf_memo_eq7_p(al_get(ow, wn), wn, cn, insts, x)))) {
    return int64_t{-1};
  } else if (!((xa_list_len(al_get(ow, cn)) == int64_t{1}) &&
    al_equal(al_nth(int64_t{2}, al_head(al_get(ow, cn))), int64_t{-1}))) {
    return int64_t{-1};
  } else if (al_truthy(xa_air_opt_licm_sink_cyc_p(
    xa_air_opt_blk_succs_opt(xb, blkidx, nullptr),
    x,
    int64_t{-1},
    AlMap{},
    blocks,
    blkidx
  ))) {
    return int64_t{-1};
  } else {
    return xa_air_pwf_memo_arms(
      al_nth(int64_t{1}, targs),
      al_nth(int64_t{2}, targs),
      kp,
      m,
      ps,
      x,
      blocks,
      blkidx,
      unsafe
    );
  }
}

/// True when the only read of wn (occurrences os) is `(= (C b1) (l.eq wn (i 7)))` in block x, C named cn.
[[nodiscard]] AlVal xa_air_pwf_memo_eq7_p(auto os, auto wn, auto cn, std::vector<AlVal> insts, int64_t x) {
  const auto o = al_if((xa_list_len(os) == int64_t{1}), [&]() { return al_head(os); }, [&]() { return nullptr; });
  const auto i = al_if(((!al_is_null(o)) && (al_nth(int64_t{1}, o) == x) && al_is_int(al_nth(int64_t{2}, o))), [&]() { return al_nth(int64_t{2}, o); }, [&]() { return int64_t{-1}; });
  const auto ins = al_if((i >= int64_t{0}), [&]() { return al_vec_ref(insts, i); }, [&]() { return nullptr; });
  const auto ds = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_sink_dst(ins); });
  const auto args = al_if(al_is_null(ds), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  return al_and(
    (!al_is_null(ds)),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_air_v_dst_name(ds), cn),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.eq"),
            [&]() -> AlVal {
              return al_and(
                (xa_list_len(args) == int64_t{2}),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_opt_licm_sink_var_is_p(al_head(args), wn),
                    [&]() -> AlVal {
                      return xa_air_opt_licm_sink_imm_is_p(al_nth(int64_t{1}, args), int64_t{7});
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

/// Raw parameter position for the arms of the nil test in block x: the nil arm tr (a `blk-ref` without arguments)
/// holds exactly the box triple of a raw `f64` parameter of the header (ps; its position is the result), runs its
/// allocation where no raw pointer bits are live (it is not in the set unsafe) and joins the not-nil arm fr like m's
/// other read kp does (xa-air-pwf-memo-join-p); else -1.
[[nodiscard]] int64_t xa_air_pwf_memo_arms(auto tr, auto fr, auto kp, auto m, auto ps, int64_t x, std::vector<AlVal> blocks, auto blkidx, auto unsafe) {
  const auto t0 = al_if((al_eq(xa_air_v_op_tag(tr), al_sym("blk-ref")) && al_is_null(al_nth(int64_t{2}, tr))), [&]() { return al_get(blkidx, al_nth(int64_t{1}, tr)); }, [&]() { return nullptr; });
  const auto ti = al_if((al_is_null(t0) || al_has(unsafe, t0)), [&]() { return nullptr; }, [&]() { return t0; });
  const auto fi = al_if(al_eq(xa_air_v_op_tag(fr), al_sym("blk-ref")), [&]() { return al_get(blkidx, al_nth(int64_t{1}, fr)); }, [&]() { return nullptr; });
  const auto tb = al_if(al_is_null(ti), [&]() { return nullptr; }, [&]() { return al_vec_ref(blocks, ti); });
  const auto tis = al_if(al_is_null(tb), [&]() { return nullptr; }, [&]() { return xa_air_blk_insts(tb); });
  const auto bx = al_if(((!al_is_null(tis)) && (al_len(tis) == int64_t{3})), [&]() { return xa_air_opt_licm_sink_box_at(tis, int64_t{0}, int64_t{3}); }, [&]() { return nullptr; });
  const auto xv = al_if(al_is_null(bx), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{3}, xa_air_inst_args(al_at_c<1>(tis))); });
  const auto pr = al_if(al_eq(xa_air_v_op_tag(xv), al_sym("var")), [&]() { return xa_air_pwf_memo_ppos(ps, al_nth(int64_t{1}, xv), int64_t{0}); }, [&]() { return int64_t{-1}; });
  if ((pr >= int64_t{0}) &&
    (!al_is_null(fi)) &&
    al_equal(al_str(xa_air_v_param_type(al_nth(pr, ps))), "f64") &&
    al_truthy(xa_air_pwf_memo_join_p(xa_air_blk_term(tb), al_head(bx), fr, fi, kp, m, x, blocks))) {
    return pr;
  } else {
    return int64_t{-1};
  }
}

/// True when the nil arm's terminator tterm joins the not-nil arm fr (block fi) as m's other read kp does: either kp
/// is m passed at position q of x's edge into fr and tterm jumps to fr with the same arguments but the box r at q, or
/// kp is `ret m`, the whole of fr (entered from x without arguments), and tterm returns r.
[[nodiscard]] AlVal xa_air_pwf_memo_join_p(auto tterm, auto r, auto fr, int64_t fi, auto kp, auto m, int64_t x, std::vector<AlVal> blocks) {
  const auto where = al_nth(int64_t{2}, kp);
  const auto top = al_if(al_is_null(tterm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tterm)); });
  const auto targs = al_if(al_is_null(tterm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tterm); });
  const auto fb = al_vec_ref(blocks, fi);
  const auto fterm = xa_air_blk_term(fb);
  const auto fargs = al_if(al_is_null(fterm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(fterm); });
  if (al_is_pair(where) &&
    (al_nth(int64_t{1}, kp) == x) &&
    al_equal(al_head(where), al_nth(int64_t{1}, fr)) &&
    al_equal(top, "jump") &&
    (xa_list_len(targs) == int64_t{1}) &&
    al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("blk-ref")) &&
    al_equal(al_nth(int64_t{1}, al_head(targs)), al_nth(int64_t{1}, fr))) {
    return xa_air_pwf_memo_same_args(
      al_nth(int64_t{2}, fr),
      al_nth(int64_t{2}, al_head(targs)),
      al_tail(where),
      int64_t{0},
      m,
      r
    );
  } else if (al_equal(where, int64_t{-1}) &&
    (al_nth(int64_t{1}, kp) == fi) &&
    al_is_null(al_nth(int64_t{2}, fr)) &&
    al_equal(top, "ret") &&
    (xa_list_len(targs) == int64_t{1}) &&
    al_truthy(xa_air_opt_licm_sink_var_is_p(al_head(targs), r))) {
    return al_and(
      (al_len(xa_air_blk_insts(fb)) == int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_str(xa_air_term_op(fterm)), "ret"),
          [&]() -> AlVal {
            return al_and(
              (xa_list_len(fargs) == int64_t{1}),
              [&]() -> AlVal {
                return xa_air_opt_licm_sink_var_is_p(al_head(fargs), m);
              }
            );
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// True when the edge argument lists xs (of the test block) and ys (of the nil arm) agree everywhere but at position
/// q (counting from k), where xs passes m and ys passes r.
[[nodiscard]] AlVal xa_air_pwf_memo_same_args(auto xs, auto ys, int64_t q, int64_t k, auto m, auto r) {
  if (al_is_null(xs) && al_is_null(ys)) {
    return true;
  } else if (al_is_null(xs) || al_is_null(ys)) {
    return nullptr;
  } else if (k == q) {
    return al_and(
      xa_air_opt_licm_sink_var_is_p(al_head(xs), m),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_licm_sink_var_is_p(al_head(ys), r),
          [&]() -> AlVal {
            return xa_air_pwf_memo_same_args(al_tail(xs), al_tail(ys), q, al_fx_add(k, int64_t{1}), m, r);
          }
        );
      }
    );
  } else {
    return al_and(
      al_equal(al_head(xs), al_head(ys)),
      [&]() -> AlVal {
        return xa_air_pwf_memo_same_args(al_tail(xs), al_tail(ys), q, al_fx_add(k, int64_t{1}), m, r);
      }
    );
  }
}

/// True when every occurrence among os that lies in block b or s is an edge argument into block hn at position k.
[[nodiscard]] AlVal xa_air_pwf_memo_only_p(auto os, int64_t b, int64_t s, auto hn, int64_t k) {
  if (al_is_null(os)) {
    return true;
  } else if ((!(al_nth(int64_t{1}, al_head(os)) == b)) && (!(al_nth(int64_t{1}, al_head(os)) == s))) {
    return xa_air_pwf_memo_only_p(al_tail(os), b, s, hn, k);
  } else if (al_truthy([&]() -> AlVal {
    const auto w = al_nth(int64_t{2}, al_head(os));
    return (al_is_pair(w) && al_equal(al_head(w), hn) && (al_tail(w) == k));
  }())) {
    return xa_air_pwf_memo_only_p(al_tail(os), b, s, hn, k);
  } else {
    return nullptr;
  }
}

/// Set of the blocks of the occurrence records os.
[[nodiscard]] AlVal xa_air_pwf_memo_blks(auto os, auto acc) {
  if (al_is_null(os)) {
    return acc;
  } else {
    return xa_air_pwf_memo_blks(al_tail(os), al_put(acc, al_nth(int64_t{1}, al_head(os)), true));
  }
}

/// True when a walk over successors from the blocks wl reaches a block of the set us without entering block b: the box
/// defined in b (read in us) is then still live where the walk starts (the header), so a nil memo there could give
/// one value two boxes. A path through b meets a fresh definition of the box instead.
[[nodiscard]] AlVal xa_air_pwf_memo_live_p(auto wl, int64_t b, auto us, auto seen, std::vector<AlVal> blocks, auto blkidx) {
  if (al_is_null(wl)) {
    return nullptr;
  } else if ((al_head(wl) == b) || al_has(seen, al_head(wl))) {
    return xa_air_pwf_memo_live_p(al_tail(wl), b, us, seen, blocks, blkidx);
  } else if (al_has(us, al_head(wl))) {
    return true;
  } else {
    return xa_air_pwf_memo_live_p(
      xa_rev_prepend(
        xa_air_opt_blk_succs_opt(al_vec_ref(blocks, al_head(wl)), blkidx, nullptr),
        al_tail(wl)
      ),
      b,
      us,
      al_put(seen, al_head(wl), true),
      blocks,
      blkidx
    );
  }
}

/// True when block b is the only predecessor in the list ps.
[[nodiscard]] AlVal xa_air_pwf_memo_sole_pred_p(auto ps, int64_t b) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_head(ps) == b) {
    return xa_air_pwf_memo_sole_pred_p(al_tail(ps), b);
  } else {
    return nullptr;
  }
}

/// Memo-nil edges of box candidate c among its occurrences os (all occurrences: oc): `(s hn k r xr pr)` for each edge
/// argument r of block s at position k into block hn whose parameter there is a pure memo pairing the raw position pr
/// (cache mc: "h:k" -> pr), when s is r's block or its single successor, r has no other read in either, and r is dead
/// at hn (xa-air-pwf-memo-live-p). Prepended to acc; returns `(acc . mc)`.
[[nodiscard]] AlVal xa_air_pwf_memo_cand(auto c, auto os, auto oc, std::vector<AlVal> blocks, auto blkidx, auto preds, auto mc, auto unsafe, auto acc) {
  if (al_is_null(os)) {
    return al_cons(acc, mc);
  } else {
    const auto where = al_nth(int64_t{2}, al_head(os));
    const auto s = al_nth(int64_t{1}, al_head(os));
    const auto h = al_if(al_is_pair(where), [&]() { return al_get(blkidx, al_head(where)); }, [&]() { return nullptr; });
    const auto key = al_if(al_is_null(h), [&]() { return ""; }, [&]() { return al_cat(al_str(h), al_cat(":", al_str(al_tail(where)))); });
    const auto pr = [&]() -> AlVal {
      if (al_is_null(h)) {
        return int64_t{-1};
      } else if (al_has(mc, key)) {
        return al_get(mc, key);
      } else {
        return xa_air_pwf_memo_raw_pos(h, al_tail(where), blocks, blkidx, unsafe);
      }
    }();
    const auto xop = al_nth(int64_t{3}, xa_air_inst_args(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, al_nth(int64_t{2}, c))), al_fx_add(al_nth(int64_t{3}, c), int64_t{1}))));
    const auto xr = al_if(al_eq(xa_air_v_op_tag(xop), al_sym("var")), [&]() { return al_nth(int64_t{1}, xop); }, [&]() { return nullptr; });
    const auto ok = al_and(
      (pr >= int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(xr)),
          [&]() -> AlVal {
            return al_and(
              al_or(
                (s == al_nth(int64_t{2}, c)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(al_get(preds, s)),
                    [&]() -> AlVal {
                      return xa_air_pwf_memo_sole_pred_p(al_get(preds, s), al_nth(int64_t{2}, c));
                    }
                  );
                }
              ),
              [&]() -> AlVal {
                return al_and(
                  xa_air_pwf_memo_only_p(
                    al_get(oc, al_nth(int64_t{0}, c)),
                    al_nth(int64_t{2}, c),
                    s,
                    al_head(where),
                    al_tail(where)
                  ),
                  [&]() -> AlVal {
                    return (!(al_truthy(xa_air_pwf_memo_live_p(
                      al_list(h),
                      al_nth(int64_t{2}, c),
                      xa_air_pwf_memo_blks(al_get(oc, al_nth(int64_t{0}, c)), AlMap{}),
                      AlMap{},
                      blocks,
                      blkidx
                    ))));
                  }
                );
              }
            );
          }
        );
      }
    );
    return xa_air_pwf_memo_cand(
      c,
      al_tail(os),
      oc,
      blocks,
      blkidx,
      preds,
      al_if(al_is_null(h), [&]() { return mc; }, [&]() { return al_put(mc, key, pr); }),
      unsafe,
      al_if(al_truthy(ok), [&]() { return al_cons(al_list(s, al_head(where), al_tail(where), al_nth(int64_t{0}, c), xr, pr), acc); }, [&]() { return acc; })
    );
  }
}

/// Memo-nil plan over the candidates: block -> list of its edges `(s hn k r xr pr)` (xa-air-pwf-memo-cand).
[[nodiscard]] AlVal xa_air_pwf_memo_plan(auto cands, auto oc, std::vector<AlVal> blocks, auto blkidx, auto preds, auto mc, auto unsafe, auto acc) {
  if (al_is_null(cands)) {
    return acc;
  } else {
    const auto r = xa_air_pwf_memo_cand(
      al_head(cands),
      al_get(oc, al_nth(int64_t{0}, al_head(cands))),
      oc,
      blocks,
      blkidx,
      preds,
      mc,
      unsafe,
      nullptr
    );
    return xa_air_pwf_memo_plan(
      al_tail(cands),
      oc,
      blocks,
      blkidx,
      preds,
      al_tail(r),
      unsafe,
      xa_air_pwf_memo_group(al_head(r), acc)
    );
  }
}

/// args with position k replaced by v (from position i).
[[nodiscard]] AlVal xa_air_pwf_memo_set_nth(auto args, int64_t k, auto v, int64_t i, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else if (i == k) {
    return xa_air_pwf_memo_set_nth(al_tail(args), k, v, al_fx_add(i, int64_t{1}), al_cons(v, acc));
  } else {
    return xa_air_pwf_memo_set_nth(
      al_tail(args),
      k,
      v,
      al_fx_add(i, int64_t{1}),
      al_cons(al_head(args), acc)
    );
  }
}

/// Edge arguments args into block hn with each memo-nil edge of es that matches (its box at k, its raw value at pr)
/// passing the nil constant nv at k.
[[nodiscard]] AlVal xa_air_pwf_memo_rw_args(auto hn, auto args, auto es, auto nv) {
  if (al_is_null(es)) {
    return args;
  } else if (al_truthy([&]() -> AlVal {
    const auto e = al_head(es);
    return al_and(
      al_equal(al_nth(int64_t{1}, e), hn),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_licm_sink_var_is_p(
            al_nth(al_nth(int64_t{2}, e), args),
            al_nth(int64_t{3}, e)
          ),
          [&]() -> AlVal {
            return xa_air_opt_licm_sink_var_is_p(
              al_nth(al_nth(int64_t{5}, e), args),
              al_nth(int64_t{4}, e)
            );
          }
        );
      }
    );
  }())) {
    return xa_air_pwf_memo_rw_args(
      hn,
      xa_air_pwf_memo_set_nth(
        args,
        al_nth(int64_t{2}, al_head(es)),
        al_list(al_sym("var"), nv),
        int64_t{0},
        nullptr
      ),
      al_tail(es),
      nv
    );
  } else {
    return xa_air_pwf_memo_rw_args(hn, args, al_tail(es), nv);
  }
}

/// Terminator operand op with the memo-nil edges es applied: a `blk-ref` (alone or as a `sw-arm` target) gets its
/// arguments rewritten (xa-air-pwf-memo-rw-args); any other operand is returned as is.
[[nodiscard]] AlVal xa_air_pwf_memo_rw_op(auto op, auto es, auto nv) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("blk-ref"))) {
    return al_list(
      al_sym("blk-ref"),
      al_nth(int64_t{1}, op),
      xa_air_pwf_memo_rw_args(al_nth(int64_t{1}, op), al_nth(int64_t{2}, op), es, nv)
    );
  } else if (al_eq(xa_air_v_op_tag(op), al_sym("sw-arm")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, op)), al_sym("blk-ref"))) {
    const auto br = al_nth(int64_t{2}, op);
    return al_list(
      al_sym("sw-arm"),
      al_nth(int64_t{1}, op),
      al_list(
        al_sym("blk-ref"),
        al_nth(int64_t{1}, br),
        xa_air_pwf_memo_rw_args(al_nth(int64_t{1}, br), al_nth(int64_t{2}, br), es, nv)
      )
    );
  } else {
    return op;
  }
}

/// Terminator operands ops with the memo-nil edges es applied (xa-air-pwf-memo-rw-op).
[[nodiscard]] AlVal xa_air_pwf_memo_rw_ops(auto ops, auto es, auto nv, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    return xa_air_pwf_memo_rw_ops(
      al_tail(ops),
      es,
      nv,
      al_cons(xa_air_pwf_memo_rw_op(al_head(ops), es, nv), acc)
    );
  }
}

/// Applies the memo-nil plan to blocks[b..nb): each planned block ends with a fresh `(h.const nil)` that its edges pass
/// (names from id, kept clear of valtbl). Returns the new block vector.
[[nodiscard]] AlVal xa_air_pwf_memo_apply(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto plan, auto valtbl, int64_t id, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto es = al_get(plan, b);
    if (al_is_null(es)) {
      return xa_air_pwf_memo_apply(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        plan,
        valtbl,
        id,
        al_cons(blk, acc)
      );
    } else {
      const auto fr = xa_air_opt_fresh_var("kn_", id, valtbl);
      const auto insts = xa_air_blk_insts(blk);
      const auto term = xa_air_blk_term(blk);
      const auto nc = xa_air_mk_inst(
        al_list(al_list(al_head(fr), "val")),
        "h.const",
        al_list(al_list(al_sym("imm-nil"))),
        al_list(al_list("tag", int64_t{7})),
        nullptr,
        nullptr
      );
      const auto ninsts = xa_air_list_to_vec(
        xa_append_fast(
          xa_air_opt_licm_vec_to_list(insts, al_fx_sub(al_len(insts), int64_t{1}), nullptr),
          al_list(nc)
        )
      );
      const auto nterm = xa_air_mk_term(
        xa_air_term_op(term),
        xa_air_pwf_memo_rw_ops(xa_air_term_args(term), es, al_head(fr), nullptr),
        xa_air_term_src(term),
        xa_air_term_attrs(term)
      );
      return xa_air_pwf_memo_apply(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        plan,
        valtbl,
        al_tail(fr),
        al_cons(xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          ninsts,
          nterm,
          xa_air_blk_attrs(blk)
        ), acc)
      );
    }
  }
}

/// Blocks with the memo-nil edges of the candidates applied (see the section header), or blocks itself; no re-boxing
/// site may sit in a block of the set unsafe (xa-air-pwf-gc-unsafe).
[[nodiscard]] AlVal xa_air_pwf_memo_run(std::vector<AlVal> blocks, int64_t nb, auto cands, auto blkidx, auto valtbl, auto unsafe) {
  const auto oc = xa_air_pwf_memo_occ(
    blocks,
    int64_t{0},
    nb,
    xa_air_sroa_defs_dsts(cands, AlMap{}),
    nullptr
  );
  const auto plan = xa_air_pwf_memo_plan(
    cands,
    oc,
    blocks,
    blkidx,
    al_nth(int64_t{0}, xa_air_opt_blks_pri(blocks, blkidx)),
    AlMap{},
    unsafe,
    AlMap{}
  );
  if (al_len(plan) == int64_t{0}) {
    return blocks;
  } else {
    return xa_air_pwf_memo_apply(blocks, int64_t{0}, nb, plan, valtbl, int64_t{0}, nullptr);
  }
}

/// True when a value of type ty is raw bits that a moving GC does not update: anything but `val` (rooted), `b1` and
/// `ptr` (which never crosses a block, rule P1).
[[nodiscard]] AlVal xa_air_pwf_gc_raw_ty_p(auto ty) {
  const auto s = al_str(ty);
  return (!(al_equal(s, "val") || al_equal(s, "b1") || al_equal(s, "ptr")));
}

/// True when an operand is an immediate within the low 3 tag bits (0..7).
[[nodiscard]] AlVal xa_air_pwf_gc_low_imm_p(auto op) {
  return (al_eq(xa_air_v_op_tag(op), al_sym("imm-i")) &&
    al_is_int(xa_air_v_op_arg1(op)) &&
    (xa_air_v_op_arg1(op) >= int64_t{0}) &&
    (xa_air_v_op_arg1(op) <= int64_t{7}));
}

/// True when instruction ins (opcode opstr) yields pointer bits: `l.val.bits` of a `val` not proven a non-pointer (by
/// its facts in valtbl or a definition in the set np), `l.ptr.to.i64`, the heap pointer or limit, or any other non-load
/// instruction with a tainted operand (set tm), except `(l.and w m)` with 0 <= m <= 7: an object moves to another
/// 8-aligned address, so its tag bits stay.
[[nodiscard]] AlVal xa_air_pwf_gc_taints_p(auto ins, auto opstr, auto tm, auto np, auto valtbl) {
  const auto args = xa_air_inst_args(ins);
  if (al_equal(opstr, "l.val.bits")) {
    const auto a = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
    return (al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
      (!(al_has(np, xa_air_v_op_arg1(a)))) &&
      (!(al_truthy(xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(xa_air_v_op_arg1(a), valtbl))))));
  } else if (al_equal(opstr, "l.ptr.to.i64") ||
    al_equal(opstr, "l.hp.get") ||
    al_equal(opstr, "l.hl.get")) {
    return true;
  } else if (al_string_eq_at(opstr, int64_t{0}, "l.load") || al_equal(opstr, "l.tc.load")) {
    return nullptr;
  } else if (al_equal(opstr, "l.and") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    (al_truthy(xa_air_pwf_gc_low_imm_p(al_head(args))) ||
      al_truthy(xa_air_pwf_gc_low_imm_p(al_nth(int64_t{1}, args))))) {
    return nullptr;
  } else {
    return xa_air_l_r1w_any_tainted_p(args, tm);
  }
}

/// tm with every raw-typed destination of ds added.
[[nodiscard]] AlVal xa_air_pwf_gc_taint_dsts(auto ds, auto tm) {
  if (al_is_null(ds)) {
    return tm;
  } else if (al_truthy(xa_air_pwf_gc_raw_ty_p(xa_air_v_param_type(al_head(ds))))) {
    return xa_air_pwf_gc_taint_dsts(al_tail(ds), al_put(tm, xa_air_v_dst_name(al_head(ds)), true));
  } else {
    return xa_air_pwf_gc_taint_dsts(al_tail(ds), tm);
  }
}

/// Taint of the instructions insts[i..n) (see xa-air-pwf-gc-taints-p), added to tm.
[[nodiscard]] AlVal xa_air_pwf_gc_taint_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto tm, auto np, auto valtbl) {
  if (i >= n) {
    return tm;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    return xa_air_pwf_gc_taint_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if (al_is_pair(ds) &&
          al_truthy(xa_air_pwf_gc_taints_p(ins, xa_air_opt_licm_opstr(xa_air_inst_op(ins)), tm, np, valtbl))) {
          return xa_air_pwf_gc_taint_dsts(ds, tm);
        } else {
          return tm;
        }
      }(),
      np,
      valtbl
    );
  }
}

/// tm with each raw-typed parameter of ps added whose edge argument (args, in order) is tainted.
[[nodiscard]] AlVal xa_air_pwf_gc_taint_params(auto ps, auto args, auto tm) {
  if (al_is_null(ps) || al_is_null(args)) {
    return tm;
  } else if (al_truthy(xa_air_pwf_gc_raw_ty_p(xa_air_v_param_type(al_head(ps)))) &&
    al_truthy(xa_air_l_r1w_tainted_op_p(al_head(args), tm))) {
    return xa_air_pwf_gc_taint_params(
      al_tail(ps),
      al_tail(args),
      al_put(tm, xa_air_v_param_name(al_head(ps)), true)
    );
  } else {
    return xa_air_pwf_gc_taint_params(al_tail(ps), al_tail(args), tm);
  }
}

/// Taint of the block parameters fed by the edges among terminator operands ops (`blk-ref` and `sw-arm` targets).
[[nodiscard]] AlVal xa_air_pwf_gc_taint_edges(auto ops, auto tm, std::vector<AlVal> blocks, auto blkidx) {
  if (al_is_null(ops)) {
    return tm;
  } else {
    const auto op = al_head(ops);
    if (al_eq(xa_air_v_op_tag(op), al_sym("blk-ref"))) {
      const auto bi = al_get(blkidx, al_nth(int64_t{1}, op));
      return xa_air_pwf_gc_taint_edges(
        al_tail(ops),
        [&]() -> AlVal {
          if (al_is_null(bi)) {
            return tm;
          } else {
            return xa_air_pwf_gc_taint_params(
              xa_air_blk_params(al_vec_ref(blocks, bi)),
              al_nth(int64_t{2}, op),
              tm
            );
          }
        }(),
        blocks,
        blkidx
      );
    } else if (al_eq(xa_air_v_op_tag(op), al_sym("sw-arm"))) {
      return xa_air_pwf_gc_taint_edges(
        al_cons(al_nth(int64_t{2}, op), al_tail(ops)),
        tm,
        blocks,
        blkidx
      );
    } else {
      return xa_air_pwf_gc_taint_edges(al_tail(ops), tm, blocks, blkidx);
    }
  }
}

/// Set of the `val`s that non-pointer instructions (xa-air-opt-licm-nonptr-def-p) define in insts[i..n), added to acc.
[[nodiscard]] AlVal xa_air_pwf_gc_np_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_opt_licm_sink_dst(ins);
    return xa_air_pwf_gc_np_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if ((!al_is_null(ds)) &&
          al_truthy(xa_air_opt_licm_nonptr_def_p(
            xa_air_opt_licm_opstr(xa_air_inst_op(ins)),
            xa_air_inst_args(ins)
          ))) {
          return al_put(acc, xa_air_v_dst_name(ds), true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// xa-air-pwf-gc-np-insts over blocks[b..nb).
[[nodiscard]] AlVal xa_air_pwf_gc_np_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_pwf_gc_np_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_pwf_gc_np_insts(insts, int64_t{0}, al_len(insts), acc)
    );
  }
}

/// One taint round over blocks[b..nb): instructions in order, then the edges into block parameters.
[[nodiscard]] AlVal xa_air_pwf_gc_taint_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto tm, auto np, auto valtbl, auto blkidx) {
  if (b >= nb) {
    return tm;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto tm1 = xa_air_pwf_gc_taint_insts(insts, int64_t{0}, al_len(insts), tm, np, valtbl);
    const auto term = xa_air_blk_term(blk);
    return xa_air_pwf_gc_taint_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_if(al_is_null(term), [&]() { return tm1; }, [&]() { return xa_air_pwf_gc_taint_edges(xa_air_term_args(term), tm1, blocks, blkidx); }),
      np,
      valtbl,
      blkidx
    );
  }
}

/// Taint set of a function: the raw values that may hold moving-GC pointer bits, a fixpoint of
/// xa-air-pwf-gc-taint-blks (the set only grows); np is xa-air-pwf-gc-np-blks of the whole function.
[[nodiscard]] AlVal xa_air_pwf_gc_taint(std::vector<AlVal> blocks, int64_t nb, auto np, auto valtbl, auto blkidx, auto tm) {
  const auto tm1 = xa_air_pwf_gc_taint_blks(blocks, int64_t{0}, nb, tm, np, valtbl, blkidx);
  if (al_len(tm1) == al_len(tm)) {
    return tm1;
  } else {
    return xa_air_pwf_gc_taint(blocks, nb, np, valtbl, blkidx, tm1);
  }
}

/// Tainted operands among ops (edge arguments included) that the set def does not hold, added to the set acc.
[[nodiscard]] AlVal xa_air_pwf_gc_exposed_ops(auto ops, auto tm, auto def, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto op = al_head(ops);
    if (!al_is_pair(op)) {
      return xa_air_pwf_gc_exposed_ops(al_tail(ops), tm, def, acc);
    } else if (al_eq(al_head(op), al_sym("var"))) {
      return xa_air_pwf_gc_exposed_ops(
        al_tail(ops),
        tm,
        def,
        al_if((al_has(tm, al_nth(int64_t{1}, op)) && (!(al_has(def, al_nth(int64_t{1}, op))))), [&]() { return al_put(acc, al_nth(int64_t{1}, op), true); }, [&]() { return acc; })
      );
    } else if (al_eq(al_head(op), al_sym("blk-ref"))) {
      return xa_air_pwf_gc_exposed_ops(
        xa_rev_prepend(al_nth(int64_t{2}, op), al_tail(ops)),
        tm,
        def,
        acc
      );
    } else if (al_eq(al_head(op), al_sym("sw-arm"))) {
      return xa_air_pwf_gc_exposed_ops(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), tm, def, acc);
    } else {
      return xa_air_pwf_gc_exposed_ops(al_tail(ops), tm, def, acc);
    }
  }
}

/// Set of the destination names of ds added to acc.
[[nodiscard]] AlVal xa_air_pwf_gc_def_dsts(auto ds, auto acc) {
  if (al_is_null(ds)) {
    return acc;
  } else {
    return xa_air_pwf_gc_def_dsts(al_tail(ds), al_put(acc, xa_air_v_dst_name(al_head(ds)), true));
  }
}

/// `(ub . db)` of a block from insts[i..n) and its terminator term: ub the tainted values it reads before any
/// definition in the block (its parameters count as read), db the names its instructions define.
[[nodiscard]] AlVal xa_air_pwf_gc_ubdb(std::vector<AlVal> insts, int64_t i, int64_t n, auto term, auto tm, auto ub, auto db) {
  if (i >= n) {
    return al_cons(al_if(al_is_null(term), [&]() { return ub; }, [&]() { return xa_air_pwf_gc_exposed_ops(xa_air_term_args(term), tm, db, ub); }), db);
  } else {
    const auto ins = al_vec_ref(insts, i);
    return xa_air_pwf_gc_ubdb(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      term,
      tm,
      xa_air_pwf_gc_exposed_ops(xa_air_inst_args(ins), tm, db, ub),
      xa_air_pwf_gc_def_dsts(xa_air_inst_dsts(ins), db)
    );
  }
}

/// Union of the live-in sets lin of the blocks of the successor list ss, added to acc.
[[nodiscard]] AlVal xa_air_pwf_gc_out(auto ss, auto lin, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else {
    const auto s = al_get(lin, al_head(ss));
    return xa_air_pwf_gc_out(
      al_tail(ss),
      lin,
      al_if(al_is_null(s), [&]() { return acc; }, [&]() { return xa_air_opt_licm_optional_loop(al_map_keys(s), AlMap{}, acc); })
    );
  }
}

/// Tainted values live at the top of block b, after its parameters: ub(b) and the values live out of b that b does
/// not define (ubdm: block -> `(ub . db)`, lin: block -> live-in set).
[[nodiscard]] AlVal xa_air_pwf_gc_top(int64_t b, std::vector<AlVal> blocks, auto blkidx, auto ubdm, auto lin) {
  const auto ud = al_get(ubdm, b);
  return xa_air_opt_licm_optional_loop(
    al_map_keys(xa_air_pwf_gc_out(
      xa_air_opt_blk_succs_opt(al_vec_ref(blocks, b), blkidx, nullptr),
      lin,
      AlMap{}
    )),
    al_tail(ud),
    al_head(ud)
  );
}

/// One backward liveness round over the block list ord; returns `(lin . changed)`. A block's live-in set is its top
/// set (xa-air-pwf-gc-top) without its own parameters; the sets only grow.
[[nodiscard]] AlVal xa_air_pwf_gc_live_round(auto ord, std::vector<AlVal> blocks, auto blkidx, auto ubdm, auto lin, auto changed) {
  if (al_is_null(ord)) {
    return al_cons(lin, changed);
  } else {
    const auto b = al_head(ord);
    const auto top = xa_air_pwf_gc_top(b, blocks, blkidx, ubdm, lin);
    const auto in = xa_air_opt_licm_optional_loop(
      al_map_keys(top),
      xa_be_leaf_nnz_pmap(xa_air_blk_params(al_vec_ref(blocks, b)), AlMap{}),
      AlMap{}
    );
    const auto old = al_get(lin, b);
    if (al_len(in) > al_if(al_is_null(old), [&]() { return int64_t{0}; }, [&]() { return al_len(old); })) {
      return xa_air_pwf_gc_live_round(al_tail(ord), blocks, blkidx, ubdm, al_put(lin, b, in), true);
    } else {
      return xa_air_pwf_gc_live_round(al_tail(ord), blocks, blkidx, ubdm, lin, changed);
    }
  }
}

/// Fixpoint of xa-air-pwf-gc-live-round.
[[nodiscard]] AlVal xa_air_pwf_gc_live_fix(auto ord, std::vector<AlVal> blocks, auto blkidx, auto ubdm, auto lin) {
  const auto r = xa_air_pwf_gc_live_round(ord, blocks, blkidx, ubdm, lin, nullptr);
  if (al_truthy(al_tail(r))) {
    return xa_air_pwf_gc_live_fix(ord, blocks, blkidx, ubdm, al_head(r));
  } else {
    return al_head(r);
  }
}

/// Block -> `(ub . db)` map (xa-air-pwf-gc-ubdb) of the blocks of the list ord.
[[nodiscard]] AlVal xa_air_pwf_gc_ubdm(auto ord, std::vector<AlVal> blocks, auto tm, auto acc) {
  if (al_is_null(ord)) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, al_head(ord));
    const auto insts = xa_air_blk_insts(blk);
    return xa_air_pwf_gc_ubdm(
      al_tail(ord),
      blocks,
      tm,
      al_put(acc, al_head(ord), xa_air_pwf_gc_ubdb(
        insts,
        int64_t{0},
        al_len(insts),
        xa_air_blk_term(blk),
        tm,
        AlMap{},
        AlMap{}
      ))
    );
  }
}

/// Set of the blocks of ord whose top (xa-air-pwf-gc-top) holds a live tainted value, added to acc.
[[nodiscard]] AlVal xa_air_pwf_gc_unsafe_set(auto ord, std::vector<AlVal> blocks, auto blkidx, auto ubdm, auto lin, auto acc) {
  if (al_is_null(ord)) {
    return acc;
  } else {
    return xa_air_pwf_gc_unsafe_set(
      al_tail(ord),
      blocks,
      blkidx,
      ubdm,
      lin,
      al_if((al_len(xa_air_pwf_gc_top(al_head(ord), blocks, blkidx, ubdm, lin)) > int64_t{0}), [&]() { return al_put(acc, al_head(ord), true); }, [&]() { return acc; })
    );
  }
}

/// Blocks where a new allocation at the top would be a safepoint crossed by raw pointer bits (taint set tm): after a
/// moving GC there, such a value would still hold the object's old address. rpo is the reachable block order.
[[nodiscard]] AlVal xa_air_pwf_gc_unsafe(auto rpo, std::vector<AlVal> blocks, auto blkidx, auto tm) {
  const auto ord = al_reverse(rpo);
  const auto ubdm = xa_air_pwf_gc_ubdm(ord, blocks, tm, AlMap{});
  return xa_air_pwf_gc_unsafe_set(
    ord,
    blocks,
    blkidx,
    ubdm,
    xa_air_pwf_gc_live_fix(ord, blocks, blkidx, ubdm, AlMap{}),
    AlMap{}
  );
}

/// Wrapping-safe signed 64-bit interval addition or subtraction of two known intervals `(lo . hi)`, else nil.
/// Pre-checks all bounds against `[-2^63, 2^63-1]` before adding/subtracting and enforces `lo <= hi`.
[[nodiscard]] AlVal xa_air_opt_l_dp_srng_binop(auto sub_p, auto ra, auto rb) {
  if (al_is_null(ra) ||
    al_is_null(rb) ||
    al_is_null(al_head(ra)) ||
    al_is_null(al_tail(ra)) ||
    al_is_null(al_head(rb)) ||
    al_is_null(al_tail(rb))) {
    return nullptr;
  } else {
    const auto alo = al_head(ra);
    const auto ahi = al_tail(ra);
    const auto blo = al_head(rb);
    const auto bhi = al_tail(rb);
    if (!(al_truthy(xa_air_opt_kb_word_p(alo)) &&
      al_truthy(xa_air_opt_kb_word_p(ahi)) &&
      (alo <= ahi) &&
      al_truthy(xa_air_opt_kb_word_p(blo)) &&
      al_truthy(xa_air_opt_kb_word_p(bhi)) &&
      (blo <= bhi))) {
      return nullptr;
    } else if (al_truthy(sub_p)) {
      if (((bhi <= int64_t{0}) || (alo >= (int64_t{-9223372036854775807LL-1} + bhi))) &&
        ((blo >= int64_t{0}) || (ahi <= (int64_t{9223372036854775807LL} + blo)))) {
        const auto lo = (alo - bhi);
        const auto hi = (ahi - blo);
        if ((lo <= hi) &&
          (lo >= int64_t{-9223372036854775807LL-1}) &&
          (hi <= int64_t{9223372036854775807LL})) {
          return al_cons(lo, hi);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (((blo >= int64_t{0}) || (alo >= (int64_t{-9223372036854775807LL-1} - blo))) &&
      ((bhi <= int64_t{0}) || (ahi <= (int64_t{9223372036854775807LL} - bhi)))) {
      const auto lo = (alo + blo);
      const auto hi = (ahi + bhi);
      if ((lo <= hi) &&
        (lo >= int64_t{-9223372036854775807LL-1}) &&
        (hi <= int64_t{9223372036854775807LL})) {
        return al_cons(lo, hi);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Binds `i64` block parameter names in `params` to their edge argument intervals evaluated under `srng0`.
[[nodiscard]] AlVal xa_air_opt_l_dp_bind_params(auto params, auto eargs, auto srng0, auto srng) {
  if (al_is_null(params) || al_is_null(eargs)) {
    return srng;
  } else {
    const auto p = al_head(params);
    const auto pn = xa_air_v_param_name(p);
    const auto ty = al_str(xa_air_v_param_type(p));
    const auto r = al_if(al_equal(ty, "i64"), [&]() { return xa_air_opt_l_dp_op_srng(al_head(eargs), srng0); }, [&]() { return nullptr; });
    const auto s1 = [&]() -> AlVal {
      if (al_is_null(r)) {
        if (al_has(srng, pn)) {
          return al_del(srng, pn);
        } else {
          return srng;
        }
      } else {
        return al_put(srng, pn, r);
      }
    }();
    return xa_air_opt_l_dp_bind_params(al_tail(params), al_tail(eargs), srng0, s1);
  }
}

/// Computes the interval hull of two `(lo . hi)` intervals (nil = unbounded endpoint or top).
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_rng_hull(auto r1, auto r2) {
  if (al_is_null(r1) || al_is_null(r2)) {
    return nullptr;
  } else {
    const auto l1 = al_head(r1);
    const auto h1 = al_tail(r1);
    const auto l2 = al_head(r2);
    const auto h2 = al_tail(r2);
    const auto lo = [&]() -> AlVal {
      if (al_is_null(l1) || al_is_null(l2)) {
        return nullptr;
      } else if (l1 < l2) {
        return l1;
      } else {
        return l2;
      }
    }();
    const auto hi = [&]() -> AlVal {
      if (al_is_null(h1) || al_is_null(h2)) {
        return nullptr;
      } else if (h1 > h2) {
        return h1;
      } else {
        return h2;
      }
    }();
    if (al_is_null(lo) && al_is_null(hi)) {
      return nullptr;
    } else {
      return al_cons(lo, hi);
    }
  }
}

/// Tail-recursive key walk joining two `srng` interval maps into their sound intersection hull.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_srng_join_loop(auto ks, auto s1, auto s2, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto h = al_if(al_has(s2, k), [&]() { return xa_air_opt_l_dp_rng_hull(al_get(s1, k), al_get(s2, k)); }, [&]() { return nullptr; });
    return xa_air_opt_l_dp_srng_join_loop(
      al_tail(ks),
      s1,
      s2,
      al_if(al_is_null(h), [&]() { return acc; }, [&]() { return al_put(acc, k, h); })
    );
  }
}

/// Sound interval-map join across two predecessor CFG edges.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_srng_join(auto s1, auto s2) {
  if (al_eq(s1, s2)) {
    return s1;
  } else if ((al_len(s1) == int64_t{0}) || (al_len(s2) == int64_t{0})) {
    return AlMap{};
  } else if (al_len(s1) <= al_len(s2)) {
    return xa_air_opt_l_dp_srng_join_loop(al_map_keys(s1), s1, s2, AlMap{});
  } else {
    return xa_air_opt_l_dp_srng_join_loop(al_map_keys(s2), s2, s1, AlMap{});
  }
}

/// Collects all backedge predecessors of `tid` (predecessors other than `from-b`).
[[nodiscard]] AlVal xa_air_opt_l_dp_back_preds(auto ps, auto from_b, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else if (al_head(ps) == from_b) {
    return xa_air_opt_l_dp_back_preds(al_tail(ps), from_b, acc);
  } else {
    return xa_air_opt_l_dp_back_preds(al_tail(ps), from_b, al_cons(al_head(ps), acc));
  }
}

/// True when `blk` has only `jump`/`br`/`ret`/`trap`/`unreachable` terminators and zero `h.case`/`h.catch.enter` ops.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_loop_blk_ok_p(auto blk) {
  const auto tm = xa_air_blk_term(blk);
  const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
  return al_and(
    (al_equal(top, "jump") ||
      al_equal(top, "br") ||
      al_equal(top, "ret") ||
      al_equal(top, "trap") ||
      al_equal(top, "unreachable")),
    [&]() -> AlVal {
      return xa_air_opt_su_no_abn_insts_p(
        xa_air_blk_insts(blk),
        int64_t{0},
        al_len(xa_air_blk_insts(blk))
      );
    }
  );
}

/// Backward BFS from backedge predecessors `wl` to collect a bounded natural loop body (<= 32 blocks) dominated by `tid`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_collect_bfs(auto wl, auto tid, auto preds_m, auto idom, auto blocks, auto rpo_pos, auto body) {
  if (al_is_null(wl)) {
    return body;
  } else {
    const auto b = al_head(wl);
    if (al_has(body, b)) {
      return xa_air_opt_l_dp_collect_bfs(al_tail(wl), tid, preds_m, idom, blocks, rpo_pos, body);
    } else if ((al_len(body) >= int64_t{32}) ||
      al_is_null(xa_air_opt_rn_get(rpo_pos, b)) ||
      (!(al_truthy(xa_air_v_dom_p(tid, b, idom)))) ||
      (!(al_truthy(xa_air_opt_l_dp_loop_blk_ok_p(al_vec_ref(blocks, b)))))) {
      return nullptr;
    } else {
      const auto ps = al_if((b == tid), [&]() { return nullptr; }, [&]() { return al_get(preds_m, b); });
      return xa_air_opt_l_dp_collect_bfs(
        al_append(ps, al_tail(wl)),
        tid,
        preds_m,
        idom,
        blocks,
        rpo_pos,
        al_put(body, b, true)
      );
    }
  }
}

/// Inserts block id `b` into ascending `rpo-pos`-sorted list `xs`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_ins_rpo(auto b, auto xs, auto rpo_pos, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(al_cons(b, acc));
  } else {
    const auto rb = xa_air_opt_rn_get(rpo_pos, b);
    const auto rx = xa_air_opt_rn_get(rpo_pos, al_head(xs));
    if ((!al_is_null(rb)) && (!al_is_null(rx)) && (rb < rx)) {
      return xa_rev_prepend(acc, al_cons(b, xs));
    } else {
      return xa_air_opt_l_dp_ins_rpo(b, al_tail(xs), rpo_pos, al_cons(al_head(xs), acc));
    }
  }
}

/// Sorts block IDs `ks` in ascending RPO rank order.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_sort_rpo(auto ks, auto rpo_pos, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_air_opt_l_dp_sort_rpo(
      al_tail(ks),
      rpo_pos,
      xa_air_opt_l_dp_ins_rpo(al_head(ks), acc, rpo_pos, nullptr)
    );
  }
}

/// Returns the sole `blk-ref` to `tname` in block `bid`'s `jump`/`br` terminator, or nil if absent or ambiguous.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_sole_bref(auto bid, auto tname, auto blocks) {
  const auto tm = xa_air_blk_term(al_vec_ref(blocks, bid));
  const auto op = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
  const auto args = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  if (al_equal(op, "jump") &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("blk-ref")) &&
    al_equal(xa_air_v_op_arg1(al_head(args)), tname)) {
    return al_head(args);
  } else if (al_equal(op, "br") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args)))) {
    const auto t1 = al_nth(int64_t{1}, args);
    const auto f1 = al_nth(int64_t{2}, args);
    const auto mt = (al_eq(xa_air_v_op_tag(t1), al_sym("blk-ref")) && al_equal(xa_air_v_op_arg1(t1), tname));
    const auto mf = (al_eq(xa_air_v_op_tag(f1), al_sym("blk-ref")) && al_equal(xa_air_v_op_arg1(f1), tname));
    if (al_truthy(mt) && (!al_truthy(mf))) {
      return t1;
    } else if (al_truthy(mf) && (!al_truthy(mt))) {
      return f1;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Finds the defining `(op a b)` comparison for SSA name `cname` in `blk` (or fallback `cmp-m`), else nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_find_cmp_loop(std::vector<AlVal> insts, int64_t i, auto cname) {
  if (i < int64_t{0}) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(xa_air_v_dst_name(al_head(ds)), cname)) {
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      if (al_truthy(xa_air_opt_l_cmp_op_p(op)) && al_is_pair(as) && al_is_pair(al_tail(as))) {
        return al_list(op, al_head(as), al_nth(int64_t{1}, as));
      } else {
        return nullptr;
      }
    } else {
      return xa_air_opt_l_dp_find_cmp_loop(insts, al_fx_sub(i, int64_t{1}), cname);
    }
  }
}

/// Returns constant step `K > 0` (<= 1048576) if `arg` is `(l.add p K)` defined in `blk`, else nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_find_step_loop(std::vector<AlVal> insts, int64_t i, auto vn, auto pn) {
  if (i < int64_t{0}) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(ds) && al_is_null(al_tail(ds)) && al_equal(xa_air_v_dst_name(al_head(ds)), vn)) {
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      if (al_equal(op, "l.add") && al_is_pair(as) && al_is_pair(al_tail(as))) {
        const auto a = al_head(as);
        const auto b = al_nth(int64_t{1}, as);
        if (al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(a), pn) &&
          al_eq(xa_air_v_op_tag(b), al_sym("imm-i")) &&
          al_is_int(xa_air_v_op_arg1(b)) &&
          (!al_is_f64(xa_air_v_op_arg1(b))) &&
          (xa_air_v_op_arg1(b) > int64_t{0}) &&
          (xa_air_v_op_arg1(b) <= int64_t{1048576})) {
          return xa_air_v_op_arg1(b);
        } else if (al_eq(xa_air_v_op_tag(b), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(b), pn) &&
          al_eq(xa_air_v_op_tag(a), al_sym("imm-i")) &&
          al_is_int(xa_air_v_op_arg1(a)) &&
          (!al_is_f64(xa_air_v_op_arg1(a))) &&
          (xa_air_v_op_arg1(a) > int64_t{0}) &&
          (xa_air_v_op_arg1(a) <= int64_t{1048576})) {
          return xa_air_v_op_arg1(a);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else {
      return xa_air_opt_l_dp_find_step_loop(insts, al_fx_sub(i, int64_t{1}), vn, pn);
    }
  }
}

/// Derives a candidate upper bound for `pn` on backedge `bp -> tid` (from `bp`'s own branch guard or `tid`'s header guard).
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_be_cand_hi(auto bp, auto tid, auto tname, auto pn, auto k, auto body_set, auto base_srng, auto cmp_m, auto blocks, auto blkidx, auto valtbl) {
  const auto bblk = al_vec_ref(blocks, bp);
  const auto tm = xa_air_blk_term(bblk);
  const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
  const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  const auto bref = xa_air_opt_l_dp_sole_bref(bp, tname, blocks);
  const auto ea = al_if(al_is_null(bref), [&]() { return nullptr; }, [&]() { return xa_air_v_op_arg2(bref); });
  const auto ba = al_if((al_is_pair(ea) && (k < xa_list_len(ea))), [&]() { return al_nth(k, ea); }, [&]() { return nullptr; });
  const auto bav = al_if(((!al_is_null(ba)) && al_eq(xa_air_v_op_tag(ba), al_sym("var"))), [&]() { return xa_air_v_op_arg1(ba); }, [&]() { return nullptr; });
  const auto bi = xa_air_blk_insts(bblk);
  if (al_is_null(bav)) {
    return nullptr;
  } else if (al_equal(top, "br") && al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var"))) {
    const auto cn = xa_air_v_op_arg1(al_head(targs));
    const auto ci0 = xa_air_opt_l_dp_find_cmp_loop(bi, al_fx_sub(al_len(bi), int64_t{1}), cn);
    const auto ci = al_if(al_is_null(ci0), [&]() { return al_get(cmp_m, cn); }, [&]() { return ci0; });
    const auto pol = al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, targs)), tname);
    const auto sr1 = al_if(al_is_pair(ci), [&]() { return xa_air_opt_l_dp_srng_edge(ci, pol, valtbl, base_srng); }, [&]() { return nullptr; });
    const auto r = al_if(al_is_null(sr1), [&]() { return nullptr; }, [&]() { return al_get(sr1, bav); });
    if (al_is_pair(r) && (!al_is_null(al_tail(r)))) {
      return al_tail(r);
    } else {
      return nullptr;
    }
  } else {
    const auto step = xa_air_opt_l_dp_find_step_loop(bi, al_fx_sub(al_len(bi), int64_t{1}), bav, pn);
    const auto hblk = al_vec_ref(blocks, tid);
    const auto htm = xa_air_blk_term(hblk);
    const auto htargs = al_if(((!al_is_null(htm)) && al_equal(al_str(xa_air_term_op(htm)), "br")), [&]() { return xa_air_term_args(htm); }, [&]() { return nullptr; });
    if (al_is_null(step) ||
      al_is_null(htargs) ||
      (!(al_eq(xa_air_v_op_tag(al_head(htargs)), al_sym("var"))))) {
      return nullptr;
    } else {
      const auto hcn = xa_air_v_op_arg1(al_head(htargs));
      const auto hi = xa_air_blk_insts(hblk);
      const auto hci0 = xa_air_opt_l_dp_find_cmp_loop(hi, al_fx_sub(al_len(hi), int64_t{1}), hcn);
      const auto hci = al_if(al_is_null(hci0), [&]() { return al_get(cmp_m, hcn); }, [&]() { return hci0; });
      const auto tid1 = al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, htargs)));
      const auto fid1 = al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{2}, htargs)));
      const auto in_t = ((!al_is_null(tid1)) && al_has(body_set, tid1));
      const auto in_f = ((!al_is_null(fid1)) && al_has(body_set, fid1));
      if (al_is_null(hci) || al_eq(in_t, in_f)) {
        return nullptr;
      } else {
        const auto sr1 = xa_air_opt_l_dp_srng_edge(hci, in_t, valtbl, base_srng);
        const auto r = al_get(sr1, pn);
        if (al_is_pair(r) &&
          (!al_is_null(al_tail(r))) &&
          (al_tail(r) <= (int64_t{4611686018427387903LL} - step))) {
          return (al_tail(r) + step);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Computes the max candidate upper bound across all backedges `bps` for param `pn` (nil if any backedge has none).
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_all_be_hi(auto bps, auto tid, auto tname, auto pn, auto k, auto body_set, auto base_srng, auto cmp_m, auto blocks, auto blkidx, auto valtbl, auto cur) {
  if (al_is_null(bps)) {
    return cur;
  } else {
    const auto h = xa_air_opt_l_dp_be_cand_hi(
      al_head(bps),
      tid,
      tname,
      pn,
      k,
      body_set,
      base_srng,
      cmp_m,
      blocks,
      blkidx,
      valtbl
    );
    if (al_is_null(h) || (h > int64_t{4611686018427387903LL})) {
      return nullptr;
    } else {
      return xa_air_opt_l_dp_all_be_hi(
        al_tail(bps),
        tid,
        tname,
        pn,
        k,
        body_set,
        base_srng,
        cmp_m,
        blocks,
        blkidx,
        valtbl,
        al_if((h > cur), [&]() { return h; }, [&]() { return cur; })
      );
    }
  }
}

/// Builds candidate `(elo . H)` intervals for `i64` loop params of `tid` with non-negative entry bounds.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_cand_params(auto params, auto eargs, int64_t k, auto tid, auto tname, auto bps, auto body_set, auto base_srng, auto cmp_m, auto blocks, auto blkidx, auto valtbl, auto acc) {
  if (al_is_null(params) || al_is_null(eargs)) {
    return acc;
  } else {
    const auto p = al_head(params);
    const auto pn = xa_air_v_param_name(p);
    const auto ty = al_str(xa_air_v_param_type(p));
    const auto er = al_if(al_equal(ty, "i64"), [&]() { return xa_air_opt_l_dp_op_srng(al_head(eargs), base_srng); }, [&]() { return nullptr; });
    const auto h = [&]() -> AlVal {
      if (al_is_pair(er) &&
        (!al_is_null(al_head(er))) &&
        (al_head(er) >= int64_t{0}) &&
        (!al_is_null(al_tail(er))) &&
        (al_tail(er) <= int64_t{4611686018427387903LL})) {
        return xa_air_opt_l_dp_all_be_hi(
          bps,
          tid,
          tname,
          pn,
          k,
          body_set,
          base_srng,
          cmp_m,
          blocks,
          blkidx,
          valtbl,
          al_tail(er)
        );
      } else {
        return nullptr;
      }
    }();
    return xa_air_opt_l_dp_cand_params(
      al_tail(params),
      al_tail(eargs),
      al_fx_add(k, int64_t{1}),
      tid,
      tname,
      bps,
      body_set,
      base_srng,
      cmp_m,
      blocks,
      blkidx,
      valtbl,
      al_if(al_is_null(h), [&]() { return acc; }, [&]() { return al_put(acc, pn, al_cons(al_head(er), h)); })
    );
  }
}

/// Steps `srng` and `cmp-m` across all instructions of one block inside loop-IV post-fixpoint verification.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_vfy_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto srng, auto cmp_m, auto valtbl) {
  if (i >= n) {
    return al_cons(srng, cmp_m);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto attrs = xa_air_inst_attrs(ins);
    if (al_is_pair(ds) && al_is_null(al_tail(ds)) && al_is_null(attrs)) {
      const auto d0 = xa_air_v_dst_name(al_head(ds));
      const auto dty = al_str(xa_air_v_param_type(al_head(ds)));
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      const auto sr1 = al_if(al_equal(dty, "i64"), [&]() { return xa_air_opt_l_dp_srng_inst(d0, op, as, valtbl, srng); }, [&]() { return srng; });
      const auto cm1 = [&]() -> AlVal {
        if (al_equal(dty, "b1") &&
          al_truthy(xa_air_opt_l_cmp_op_p(op)) &&
          al_is_pair(as) &&
          al_is_pair(al_tail(as)) &&
          al_truthy(xa_air_opt_l_dp_i64_op_p(al_head(as), valtbl)) &&
          al_truthy(xa_air_opt_l_dp_i64_op_p(al_nth(int64_t{1}, as), valtbl))) {
          return al_put(cmp_m, d0, al_list(op, al_head(as), al_nth(int64_t{1}, as)));
        } else {
          return cmp_m;
        }
      }();
      return xa_air_opt_l_dp_vfy_insts(insts, al_fx_add(i, int64_t{1}), n, sr1, cm1, valtbl);
    } else {
      return xa_air_opt_l_dp_vfy_insts(insts, al_fx_add(i, int64_t{1}), n, srng, cmp_m, valtbl);
    }
  }
}

/// Checks every candidate param `(pn . (elo . H))` in `cand-m` against backedge args `ea` under `esrng`, updating `ok-m`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_vfy_be(auto params, auto ea, auto cand_m, auto esrng, auto ok_m) {
  if (al_is_null(params) || al_is_null(ea)) {
    return ok_m;
  } else {
    const auto pn = xa_air_v_param_name(al_head(params));
    const auto want = al_get(cand_m, pn);
    const auto ok1 = [&]() -> AlVal {
      if (al_is_null(want) || (!(al_truthy(al_get(ok_m, pn))))) {
        return ok_m;
      } else {
        const auto got = xa_air_opt_l_dp_op_srng(al_head(ea), esrng);
        if (al_is_pair(got) &&
          (!al_is_null(al_head(got))) &&
          (!al_is_null(al_tail(got))) &&
          (al_head(got) >= al_head(want)) &&
          (al_tail(got) <= al_tail(want))) {
          return ok_m;
        } else {
          return al_put(ok_m, pn, nullptr);
        }
      }
    }();
    return xa_air_opt_l_dp_vfy_be(al_tail(params), al_tail(ea), cand_m, esrng, ok1);
  }
}

/// True when block `b` has a predecessor inside `body-set` with `rpo-pos[p] >= rpo-pos[b]` (nested loop header).
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_nested_hdr_p(auto ps, auto b, auto body_set, auto rpo_pos) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_has(body_set, al_head(ps)) &&
    al_truthy([&]() -> AlVal {
      const auto rp = xa_air_opt_rn_get(rpo_pos, al_head(ps));
      const auto rb = xa_air_opt_rn_get(rpo_pos, b);
      return ((!al_is_null(rp)) && (!al_is_null(rb)) && (rp >= rb));
    }())) {
    return true;
  } else {
    return xa_air_opt_l_dp_nested_hdr_p(al_tail(ps), b, body_set, rpo_pos);
  }
}

/// Finds the unique non-backedge entry pred of nested header `b` inside `body-set`, or nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_nested_entry(auto ps, auto b, auto body_set, auto rpo_pos, auto found) {
  if (al_is_null(ps)) {
    return found;
  } else {
    const auto p = al_head(ps);
    const auto rp = xa_air_opt_rn_get(rpo_pos, p);
    const auto rb = xa_air_opt_rn_get(rpo_pos, b);
    if ((!al_is_null(rp)) && (!al_is_null(rb)) && (rp < rb)) {
      if (al_is_null(found) && al_has(body_set, p)) {
        return xa_air_opt_l_dp_nested_entry(al_tail(ps), b, body_set, rpo_pos, p);
      } else {
        return nullptr;
      }
    } else {
      return xa_air_opt_l_dp_nested_entry(al_tail(ps), b, body_set, rpo_pos, found);
    }
  }
}

/// Pushes one active edge `(bref, esrng)` during loop-IV verification (checking backedges to `tid`, joining body targets).
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_vfy_edge(auto bref, auto esrng, auto tid, auto params, auto cand_m, auto body_set, auto nest_m, auto cfg, auto in_m, auto ok_m) {
  const auto blocks = al_at_c<0>(cfg);
  const auto blkidx = al_at_c<1>(cfg);
  const auto s = al_if((al_is_pair(bref) && al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref"))), [&]() { return al_get(blkidx, xa_air_v_op_arg1(bref)); }, [&]() { return nullptr; });
  if (al_is_null(s)) {
    return al_cons(in_m, ok_m);
  } else if (s == tid) {
    return al_cons(in_m, xa_air_opt_l_dp_vfy_be(params, xa_air_v_op_arg2(bref), cand_m, esrng, ok_m));
  } else if (!(al_has(body_set, s))) {
    return al_cons(in_m, ok_m);
  } else {
    const auto sblk = al_vec_ref(blocks, s);
    const auto es1 = [&]() -> AlVal {
      if (al_has(nest_m, s)) {
        return xa_air_opt_l_sbpos_del_params(xa_air_blk_params(sblk), esrng);
      } else {
        return xa_air_opt_l_dp_bind_params(
          xa_air_blk_params(sblk),
          xa_air_v_op_arg2(bref),
          esrng,
          esrng
        );
      }
    }();
    const auto old = al_get(in_m, s);
    const auto jn = al_if(al_is_null(old), [&]() { return es1; }, [&]() { return xa_air_opt_l_dp_srng_join(old, es1); });
    return al_cons(al_put(in_m, s, jn), ok_m);
  }
}

/// Walks blocks `rpo` in RPO order to verify candidate invariants `cand-m` across all reachable loop backedges.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_vfy_walk(auto rpo, auto tid, auto params, auto cand_m, auto body_set, auto nest_m, auto cfg, auto in_m, auto cmp_m, auto ok_m, int64_t depth) {
  if (al_is_null(rpo)) {
    return ok_m;
  } else {
    const auto b = al_head(rpo);
    const auto blocks = al_at_c<0>(cfg);
    const auto preds_m = al_at_c<3>(cfg);
    const auto idom = al_at_c<4>(cfg);
    const auto valtbl = al_at_c<5>(cfg);
    const auto rpo_pos = al_at_c<6>(cfg);
    const auto sb0 = al_get(in_m, b);
    if (al_is_null(sb0)) {
      return xa_air_opt_l_dp_vfy_walk(
        al_tail(rpo),
        tid,
        params,
        cand_m,
        body_set,
        nest_m,
        cfg,
        in_m,
        cmp_m,
        ok_m,
        depth
      );
    } else {
      const auto blk = al_vec_ref(blocks, b);
      const auto sb = [&]() -> AlVal {
        if ((!(b == tid)) && al_has(nest_m, b) && (depth > int64_t{0})) {
          const auto ep = xa_air_opt_l_dp_nested_entry(al_get(preds_m, b), b, body_set, rpo_pos, nullptr);
          if ((!al_is_null(ep)) && al_truthy(xa_air_opt_l_dp_loop_entry_p(ep, b, preds_m, idom))) {
            return xa_air_opt_l_dp_loop_srng_rec(ep, b, cfg, sb0, cmp_m, al_fx_sub(depth, int64_t{1}));
          } else {
            return sb0;
          }
        } else {
          return sb0;
        }
      }();
      const auto ir = xa_air_opt_l_dp_vfy_insts(
        xa_air_blk_insts(blk),
        int64_t{0},
        al_len(xa_air_blk_insts(blk)),
        sb,
        cmp_m,
        valtbl
      );
      const auto sb1 = al_head(ir);
      const auto cm1 = al_tail(ir);
      const auto tm = xa_air_blk_term(blk);
      const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
      const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
      if (al_equal(top, "jump") && al_is_pair(targs)) {
        const auto r = xa_air_opt_l_dp_vfy_edge(
          al_head(targs),
          sb1,
          tid,
          params,
          cand_m,
          body_set,
          nest_m,
          cfg,
          in_m,
          ok_m
        );
        return xa_air_opt_l_dp_vfy_walk(
          al_tail(rpo),
          tid,
          params,
          cand_m,
          body_set,
          nest_m,
          cfg,
          al_head(r),
          cm1,
          al_tail(r),
          depth
        );
      } else if (al_equal(top, "br") &&
        al_is_pair(targs) &&
        al_is_pair(al_tail(targs)) &&
        al_is_pair(al_tail(al_tail(targs))) &&
        al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var"))) {
        const auto ci = al_get(cm1, xa_air_v_op_arg1(al_head(targs)));
        const auto ev = [&]() -> AlVal {
          if (al_is_pair(ci)) {
            return xa_air_opt_l_dp_eval_srng_cmp(
              al_head(ci),
              al_nth(int64_t{1}, ci),
              al_nth(int64_t{2}, ci),
              sb1
            );
          } else {
            return nullptr;
          }
        }();
        const auto srt = al_if(al_is_pair(ci), [&]() { return xa_air_opt_l_dp_srng_edge(ci, true, valtbl, sb1); }, [&]() { return sb1; });
        const auto srf = al_if(al_is_pair(ci), [&]() { return xa_air_opt_l_dp_srng_edge(ci, nullptr, valtbl, sb1); }, [&]() { return sb1; });
        const auto r1 = [&]() -> AlVal {
          if (al_eq(ev, al_sym("false"))) {
            return al_cons(in_m, ok_m);
          } else {
            return xa_air_opt_l_dp_vfy_edge(
              al_nth(int64_t{1}, targs),
              srt,
              tid,
              params,
              cand_m,
              body_set,
              nest_m,
              cfg,
              in_m,
              ok_m
            );
          }
        }();
        const auto r2 = [&]() -> AlVal {
          if (al_eq(ev, al_sym("true"))) {
            return r1;
          } else {
            return xa_air_opt_l_dp_vfy_edge(
              al_nth(int64_t{2}, targs),
              srf,
              tid,
              params,
              cand_m,
              body_set,
              nest_m,
              cfg,
              al_head(r1),
              al_tail(r1)
            );
          }
        }();
        return xa_air_opt_l_dp_vfy_walk(
          al_tail(rpo),
          tid,
          params,
          cand_m,
          body_set,
          nest_m,
          cfg,
          al_head(r2),
          cm1,
          al_tail(r2),
          depth
        );
      } else {
        return xa_air_opt_l_dp_vfy_walk(
          al_tail(rpo),
          tid,
          params,
          cand_m,
          body_set,
          nest_m,
          cfg,
          in_m,
          cm1,
          ok_m,
          depth
        );
      }
    }
  }
}

/// True when every backward/self edge `(p -> b)` in `body-set \ {tid}` satisfies `b dom p` (strictly reducible body).
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_reducible_preds_p(auto ps, auto b, auto rb, auto body_set, auto rpo_pos, auto idom) {
  if (al_is_null(ps)) {
    return true;
  } else {
    const auto p = al_head(ps);
    const auto rp = xa_air_opt_rn_get(rpo_pos, p);
    if (al_is_null(rp) ||
      (!(al_has(body_set, p))) ||
      ((rp >= rb) && (!(al_truthy(xa_air_v_dom_p(b, p, idom)))))) {
      return nullptr;
    } else {
      return xa_air_opt_l_dp_reducible_preds_p(al_tail(ps), b, rb, body_set, rpo_pos, idom);
    }
  }
}

/// Verifies strict reducibility across every non-header block in `loop-rpo` so one RPO pass is sound.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_reducible_p(auto rpo, auto tid, auto preds_m, auto body_set, auto rpo_pos, auto idom) {
  if (al_is_null(rpo)) {
    return true;
  } else if (al_head(rpo) == tid) {
    return xa_air_opt_l_dp_reducible_p(al_tail(rpo), tid, preds_m, body_set, rpo_pos, idom);
  } else {
    const auto b = al_head(rpo);
    const auto rb = xa_air_opt_rn_get(rpo_pos, b);
    if ((!al_is_null(rb)) &&
      al_truthy(xa_air_opt_l_dp_reducible_preds_p(al_get(preds_m, b), b, rb, body_set, rpo_pos, idom))) {
      return xa_air_opt_l_dp_reducible_p(al_tail(rpo), tid, preds_m, body_set, rpo_pos, idom);
    } else {
      return nullptr;
    }
  }
}

/// Builds the set of nested loop headers inside `body-set` (excluding `tid` itself).
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_nest_map(auto rpo, auto tid, auto preds_m, auto body_set, auto rpo_pos, auto acc) {
  if (al_is_null(rpo)) {
    return acc;
  } else {
    const auto b = al_head(rpo);
    return xa_air_opt_l_dp_nest_map(
      al_tail(rpo),
      tid,
      preds_m,
      body_set,
      rpo_pos,
      [&]() -> AlVal {
        if ((!(b == tid)) &&
          al_truthy(xa_air_opt_l_dp_nested_hdr_p(al_get(preds_m, b), b, body_set, rpo_pos))) {
          return al_put(acc, b, true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Installs all `(k . v)` entries of `cand-m` into `srng` and initializes `ok-m` to all `t`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_seed_cand(auto ks, auto cand_m, auto srng, auto ok_m) {
  if (al_is_null(ks)) {
    return al_cons(srng, ok_m);
  } else {
    const auto k = al_head(ks);
    return xa_air_opt_l_dp_seed_cand(
      al_tail(ks),
      cand_m,
      al_put(srng, k, al_get(cand_m, k)),
      al_put(ok_m, k, true)
    );
  }
}

/// Filters `cand-m` to only the keys that stayed `t` in `ok-m`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_keep_ok(auto ks, auto cand_m, auto ok_m, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xa_air_opt_l_dp_keep_ok(
      al_tail(ks),
      cand_m,
      ok_m,
      al_if(al_truthy(al_get(ok_m, k)), [&]() { return al_put(acc, k, al_get(cand_m, k)); }, [&]() { return acc; })
    );
  }
}

/// Verifies candidate loop-IV invariants `cand-m` by Tarski post-fixpoint check (re-verifying on partial failure).
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_vfy_fix(auto tid, auto params, auto loop_rpo, auto body_set, auto nest_m, auto base_srng, auto cand_m, auto cmp_m, auto cfg, int64_t depth) {
  if (al_len(cand_m) == int64_t{0}) {
    return base_srng;
  } else {
    const auto seeded = xa_air_opt_l_dp_seed_cand(al_map_keys(cand_m), cand_m, base_srng, AlMap{});
    const auto sr_hdr = al_head(seeded);
    const auto ok0 = al_tail(seeded);
    const auto ok1 = xa_air_opt_l_dp_vfy_walk(
      loop_rpo,
      tid,
      params,
      cand_m,
      body_set,
      nest_m,
      cfg,
      al_put(AlMap{}, tid, sr_hdr),
      cmp_m,
      ok0,
      depth
    );
    const auto kept = xa_air_opt_l_dp_keep_ok(al_map_keys(cand_m), cand_m, ok1, AlMap{});
    if (al_len(kept) == al_len(cand_m)) {
      return sr_hdr;
    } else {
      return xa_air_opt_l_dp_vfy_fix(
        tid,
        params,
        loop_rpo,
        body_set,
        nest_m,
        base_srng,
        kept,
        cmp_m,
        cfg,
        depth
      );
    }
  }
}

/// Recursive bounded-depth prover for natural-loop header `tid` entered from `from-b`; returns updated `srng`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_loop_srng_rec(auto from_b, auto tid, auto cfg, auto srng, auto cmp_m, int64_t depth) {
  const auto blocks = al_at_c<0>(cfg);
  const auto blkidx = al_at_c<1>(cfg);
  const auto pred_cnt = al_at_c<2>(cfg);
  const auto preds_m = al_at_c<3>(cfg);
  const auto idom = al_at_c<4>(cfg);
  const auto valtbl = al_at_c<5>(cfg);
  const auto rpo_pos = al_at_c<6>(cfg);
  const auto hblk = al_vec_ref(blocks, tid);
  const auto tname = xa_air_blk_name(hblk);
  const auto params = xa_air_blk_params(hblk);
  const auto base = xa_air_opt_l_sbpos_del_params(params, srng);
  const auto all_ps = al_get(preds_m, tid);
  const auto bps = xa_air_opt_l_dp_back_preds(all_ps, from_b, nullptr);
  const auto pc = al_get(pred_cnt, tid);
  const auto ebref = al_if((al_is_pair(params) && al_is_pair(bps) && (!al_is_null(pc)) && (pc == xa_list_len(all_ps))), [&]() { return xa_air_opt_l_dp_sole_bref(from_b, tname, blocks); }, [&]() { return nullptr; });
  if (al_is_null(ebref)) {
    return base;
  } else {
    const auto body_set = xa_air_opt_l_dp_collect_bfs(
      bps,
      tid,
      preds_m,
      idom,
      blocks,
      rpo_pos,
      al_put(AlMap{}, tid, true)
    );
    if (al_is_null(body_set) || (!al_truthy(xa_air_opt_l_dp_loop_blk_ok_p(hblk)))) {
      return base;
    } else {
      const auto cand_m = xa_air_opt_l_dp_cand_params(
        params,
        xa_air_v_op_arg2(ebref),
        int64_t{0},
        tid,
        tname,
        bps,
        body_set,
        base,
        cmp_m,
        blocks,
        blkidx,
        valtbl,
        AlMap{}
      );
      if (al_len(cand_m) == int64_t{0}) {
        return base;
      } else {
        const auto loop_rpo = xa_air_opt_l_dp_sort_rpo(al_map_keys(body_set), rpo_pos, nullptr);
        if (!(al_truthy(xa_air_opt_l_dp_reducible_p(loop_rpo, tid, preds_m, body_set, rpo_pos, idom)))) {
          return base;
        } else {
          const auto nest_m = xa_air_opt_l_dp_nest_map(loop_rpo, tid, preds_m, body_set, rpo_pos, AlMap{});
          return xa_air_opt_l_dp_vfy_fix(
            tid,
            params,
            loop_rpo,
            body_set,
            nest_m,
            base,
            cand_m,
            cmp_m,
            cfg,
            depth
          );
        }
      }
    }
  }
}

/// Entry point called by `xa-air-opt-l-dp-push-edge` to seed proven inductive `i64` IV intervals at natural loop `tid`.
[[nodiscard]] AlVal xa_air_opt_l_dp_loop_srng(auto from_b, auto tid, auto cfg, auto srng, auto cmp_m) {
  return xa_air_opt_l_dp_loop_srng_rec(from_b, tid, cfg, srng, cmp_m, int64_t{2});
}

/// Collect Alien function names targeted by `(export-c ...)` declarations into `acc` set.
// local
[[nodiscard]] AlVal xa_air_l_expc_fn_set(auto exps, auto acc) {
  if (al_is_null(exps)) {
    return acc;
  } else {
    return xa_air_l_expc_fn_set(
      al_tail(exps),
      al_put(acc, al_string_downcase(al_str(xa_ffi_exp_alien_fn(al_head(exps)))), true)
    );
  }
}

/// Build lowercased set of Alien function names targeted by static `ffi-callback` declarations.
// local
[[nodiscard]] AlVal xa_air_l_cb_fn_set(auto names, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_air_l_cb_fn_set(
      al_tail(names),
      al_put(acc, al_string_downcase(al_str(al_head(names))), true)
    );
  }
}

/// Attach `"mod-local"` to strictly private `def-` AIR functions (not entry, not hook, not `(export ...)`,
/// not `(export-c ...)`, not an `ffi-callback` target) so AIR-L may propagate closed-world call-site ranges.
// local
[[nodiscard]] AlVal xa_air_l_tag_mod_locals_loop(auto fns, auto locals, auto exports, auto expc_m, auto cb_set, auto tfn, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto nm = al_str(xa_air_fn_name(fn));
    const auto dnm = al_string_downcase(nm);
    const auto attrs = xa_air_fn_attrs(fn);
    const auto ok = al_and(
      xa_sb_get_val(nm, locals),
      [&]() -> AlVal {
        return ((!(al_equal(nm, tfn))) &&
          (!al_truthy(xa_air_l_cw_hook_name_p(nm))) &&
          (!(al_truthy(xa_sb_has_p(nm, exports)))) &&
          (!(al_has(expc_m, dnm))) &&
          (!(al_has(cb_set, dnm))) &&
          (!(al_truthy(xa_air_v_has_attr_p(attrs, "entry")))) &&
          (!(al_truthy(xa_air_v_has_attr_p(attrs, "ffi-export")))) &&
          (!(al_truthy(xa_air_v_has_attr_p(attrs, "mod-local")))));
      }
    );
    const auto nfn = [&]() -> AlVal {
      if (al_truthy(ok)) {
        return xa_air_mk_fn(
          xa_air_fn_name(fn),
          xa_air_fn_params(fn),
          xa_air_fn_rets(fn),
          xa_air_fn_effects(fn),
          xa_air_fn_caps(fn),
          xa_air_fn_blocks(fn),
          xa_air_fn_valtbl(fn),
          xa_air_fn_valord(fn),
          xa_air_fn_blkidx(fn),
          al_cons("mod-local", attrs)
        );
      } else {
        return fn;
      }
    }();
    return xa_air_l_tag_mod_locals_loop(
      al_tail(fns),
      locals,
      exports,
      expc_m,
      cb_set,
      tfn,
      al_cons(nfn, acc)
    );
  }
}

/// Tag strictly private `def-` AIR functions in `fns` with `"mod-local"` for closed-world seeding.
[[nodiscard]] AlVal xa_air_l_tag_mod_locals(auto fns, auto cmod, auto tfn, [[maybe_unused]] auto cb_map) {
  const auto locals = xa_cmod_xcmlocals(cmod);
  const auto exports = xa_air_l_cw_export_set(xa_cmod_xcmexports(cmod), AlMap{});
  const auto expc_m = xa_air_l_expc_fn_set(al_tail(xa_ffi_collect_decls(xa_cmod_xcmtops(cmod))), AlMap{});
  const auto cb_set = xa_air_l_cb_fn_set(xa_obj_cb_fn_names(xa_ffi_collect_callbacks(cmod), nullptr), AlMap{});
  return xa_air_l_tag_mod_locals_loop(fns, locals, exports, expc_m, cb_set, tfn, nullptr);
}

/// Mark any `imm-sym` (and its checked wproof partner, if a worker symbol) in operand worklist `stk` as escaped.
[[nodiscard]] AlVal xa_air_opt_kd_mark_esc_ops(auto stk, auto esc_m) {
  if (al_is_null(stk)) {
    return esc_m;
  } else {
    const auto a = al_head(stk);
    const auto r = al_tail(stk);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("imm-sym"))) {
      const auto s = al_str(xa_air_v_op_arg1(a));
      const auto pt = xa_air_wproof_partner(s);
      const auto e1 = al_put(esc_m, s, true);
      return xa_air_opt_kd_mark_esc_ops(
        r,
        al_if(al_is_null(pt), [&]() { return e1; }, [&]() { return al_put(e1, pt, true); })
      );
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_opt_kd_mark_esc_ops(xa_append_fast(xa_air_v_op_arg2(a), r), esc_m);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_opt_kd_mark_esc_ops(al_cons(al_nth(int64_t{2}, a), r), esc_m);
    } else {
      return xa_air_opt_kd_mark_esc_ops(r, esc_m);
    }
  }
}

/// Collect constant integer values defined locally in a caller block (respecting destination width and l.fix.word tag masking).
[[nodiscard]] AlVal xa_air_opt_kd_caller_consts(std::vector<AlVal> insts, int64_t i, int64_t n, auto cm) {
  if (i >= n) {
    return cm;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto dty = al_if(al_is_null(dn), [&]() { return ""; }, [&]() { return al_str(xa_air_v_param_type(al_head(dsts))); });
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto tag0_p = xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0");
    const auto ncm = [&]() -> AlVal {
      if (al_is_null(dn)) {
        return cm;
      } else if (al_equal(op, "h.const") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i")) &&
        al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_head(args))))) {
        const auto w = (int64_t{8} * xa_air_v_op_arg1(al_head(args)));
        return al_put(cm, dn, al_cons(w, w));
      } else if (al_equal(op, "l.add") &&
        al_equal(dty, "i64") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-i")) &&
        al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{0}))) {
        const auto w = xa_air_opt_kb_wrap(xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
        return al_put(cm, dn, al_cons(w, w));
      } else if (al_equal(op, "l.fix.word") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i"))) {
        const auto w0 = xa_air_opt_kb_wrap(xa_air_v_op_arg1(al_head(args)));
        const auto w = al_if(al_truthy(tag0_p), [&]() { return w0; }, [&]() { return xa_air_opt_kb_and(w0, int64_t{-8}); });
        return al_put(cm, dn, al_cons(w, w));
      } else if (al_equal(op, "l.fix.word") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
        al_has(cm, xa_air_v_op_arg1(al_head(args)))) {
        const auto r = al_get(cm, xa_air_v_op_arg1(al_head(args)));
        if (al_truthy(tag0_p)) {
          return al_put(cm, dn, r);
        } else if (al_is_pair(r) && (al_head(r) == al_tail(r))) {
          const auto w = xa_air_opt_kb_and(al_head(r), int64_t{-8});
          return al_put(cm, dn, al_cons(w, w));
        } else {
          return cm;
        }
      } else if ((al_equal(op, "l.val.bits") || al_equal(op, "h.refine")) &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
        al_has(cm, xa_air_v_op_arg1(al_head(args)))) {
        return al_put(cm, dn, al_get(cm, xa_air_v_op_arg1(al_head(args))));
      } else if (al_equal(op, "call.rt")) {
        return xa_word_kd_caller_u64_const(dn, args, cm);
      } else {
        return cm;
      }
    }();
    return xa_air_opt_kd_caller_consts(insts, al_fx_add(i, int64_t{1}), n, ncm);
  }
}

/// Resolve call argument operands under `cm` into a list of intervals (nil per unknown slot).
[[nodiscard]] AlVal xa_air_opt_kd_eval_cargs(auto args, auto cm, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    const auto tg = xa_air_v_op_tag(a);
    const auto r = [&]() -> AlVal {
      if (al_eq(tg, al_sym("var"))) {
        return al_get(cm, xa_air_v_op_arg1(a));
      } else if (al_eq(tg, al_sym("imm-i"))) {
        const auto w = xa_air_opt_kb_wrap(xa_air_v_op_arg1(a));
        return al_cons(w, w);
      } else {
        return nullptr;
      }
    }();
    return xa_air_opt_kd_eval_cargs(al_tail(args), cm, al_cons(r, acc));
  }
}

/// Join two equal-length interval lists elementwise.
[[nodiscard]] AlVal xa_air_opt_kd_join_tuples(auto a, auto b, auto acc) {
  if (al_is_null(a) || al_is_null(b)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(a);
    const auto y = al_head(b);
    const auto j = al_if((al_is_null(x) || al_is_null(y)), [&]() { return nullptr; }, [&]() { return al_cons(al_if((al_head(x) < al_head(y)), [&]() { return al_head(x); }, [&]() { return al_head(y); }), al_if((al_tail(x) > al_tail(y)), [&]() { return al_tail(x); }, [&]() { return al_tail(y); })); });
    return xa_air_opt_kd_join_tuples(al_tail(a), al_tail(b), al_cons(j, acc));
  }
}

/// Record one direct call's evaluated arg tuple `tup` into `seed-m` under `tgt`.
[[nodiscard]] AlVal xa_air_opt_kd_add_one(auto tgt, auto tup, auto seed_m) {
  if (!(al_has(seed_m, tgt))) {
    return al_put(seed_m, tgt, tup);
  } else {
    const auto old = al_get(seed_m, tgt);
    if ((!(al_eq(old, al_sym("bad")))) && (xa_list_len(old) == xa_list_len(tup))) {
      return al_put(seed_m, tgt, xa_air_opt_kd_join_tuples(old, tup, nullptr));
    } else {
      return al_put(seed_m, tgt, al_sym("bad"));
    }
  }
}

/// Record one external direct call to `tgt` (and its checked wproof fallback partner, if `tgt` is a worker symbol).
[[nodiscard]] AlVal xa_air_opt_kd_add_seed(auto tgt, auto tup, auto seed_m) {
  const auto sm1 = xa_air_opt_kd_add_one(tgt, tup, seed_m);
  const auto pt = xa_air_wproof_partner(tgt);
  if (al_is_null(pt)) {
    return sm1;
  } else {
    return xa_air_opt_kd_add_one(pt, tup, sm1);
  }
}

/// Scan instructions of caller `self` for escapes and ALL direct calls (including self-calls, which are fresh activations).
// local
[[nodiscard]] AlVal xa_air_opt_kd_scan_call_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto self, auto cm, auto esc_m, auto seed_m) {
  if (i >= n) {
    return al_cons(esc_m, seed_m);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    if (al_equal(op, "call") &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
      return xa_air_opt_kd_scan_call_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        self,
        cm,
        xa_air_opt_kd_mark_esc_ops(al_tail(args), esc_m),
        xa_air_opt_kd_add_seed(
          al_str(xa_air_v_op_arg1(al_head(args))),
          xa_air_opt_kd_eval_cargs(al_tail(args), cm, nullptr),
          seed_m
        )
      );
    } else {
      return xa_air_opt_kd_scan_call_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        self,
        cm,
        xa_air_opt_kd_mark_esc_ops(args, esc_m),
        seed_m
      );
    }
  }
}

/// Scan blocks `b..nb-1` of caller `self` for escapes and direct calls/tailcalls into `mod-local` callees.
// local
[[nodiscard]] AlVal xa_air_opt_kd_scan_call_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto self, auto cm, auto esc_m, auto seed_m) {
  if (b >= nb) {
    return al_cons(esc_m, seed_m);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto cm1 = xa_air_opt_kd_caller_consts(insts, int64_t{0}, al_len(insts), cm);
    const auto ir = xa_air_opt_kd_scan_call_insts(
      insts,
      int64_t{0},
      al_len(insts),
      self,
      cm1,
      esc_m,
      seed_m
    );
    const auto term = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    if (al_equal(top, "tailcall") &&
      al_is_pair(targs) &&
      al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym"))) {
      return xa_air_opt_kd_scan_call_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        self,
        cm1,
        xa_air_opt_kd_mark_esc_ops(al_tail(targs), al_head(ir)),
        xa_air_opt_kd_add_seed(
          al_str(xa_air_v_op_arg1(al_head(targs))),
          xa_air_opt_kd_eval_cargs(al_tail(targs), cm1, nullptr),
          al_tail(ir)
        )
      );
    } else {
      return xa_air_opt_kd_scan_call_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        self,
        cm1,
        xa_air_opt_kd_mark_esc_ops(targs, al_head(ir)),
        al_tail(ir)
      );
    }
  }
}

/// Scan all module functions `fns` for escapes and call-site constant seeds.
// local
[[nodiscard]] AlVal xa_air_opt_kd_scan_fns(auto fns, auto esc_m, auto seed_m) {
  if (al_is_null(fns)) {
    return al_cons(esc_m, seed_m);
  } else {
    const auto fn = al_head(fns);
    const auto blks = xa_air_fn_blocks(fn);
    const auto r = xa_air_opt_kd_scan_call_blks(
      blks,
      int64_t{0},
      al_len(blks),
      al_str(xa_air_fn_name(fn)),
      AlMap{},
      esc_m,
      seed_m
    );
    return xa_air_opt_kd_scan_fns(al_tail(fns), al_head(r), al_tail(r));
  }
}

/// Tail-recursively mark any `(sym name)` or `(imm-sym name)` inside module `data` records as escaped.
[[nodiscard]] AlVal xa_air_opt_kd_scan_data_stk(auto stk, auto esc_m) {
  if (al_is_null(stk)) {
    return esc_m;
  } else {
    const auto x = al_head(stk);
    const auto r = al_tail(stk);
    if (!al_is_pair(x)) {
      return xa_air_opt_kd_scan_data_stk(r, esc_m);
    } else if ((al_eq(al_head(x), al_sym("sym")) || al_eq(al_head(x), al_sym("imm-sym"))) &&
      al_is_pair(al_tail(x))) {
      return xa_air_opt_kd_scan_data_stk(r, al_put(esc_m, al_str(al_head(al_tail(x))), true));
    } else {
      return xa_air_opt_kd_scan_data_stk(al_cons(al_head(x), al_cons(al_tail(x), r)), esc_m);
    }
  }
}

/// True when `fn` is an eligible non-entry, non-FFI `mod-local` candidate for KD seeding.
[[nodiscard]] AlVal xa_air_opt_kd_mod_local_ok_p(auto fn) {
  const auto a = xa_air_fn_attrs(fn);
  return al_and(
    xa_air_v_has_attr_p(a, "mod-local"),
    [&]() -> AlVal {
      return ((!(al_truthy(xa_air_v_has_attr_p(a, "entry")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(a, "ffi-export")))));
    }
  );
}

/// Apply `xa-air-opt-kd-apply-one` across a list of AIR-L functions `fns`.
// local
[[nodiscard]] AlVal xa_air_opt_kd_apply_mod_fns(auto fns, auto kd_ctx, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_kd_apply_mod_fns(
      al_tail(fns),
      kd_ctx,
      al_cons(xa_air_opt_kd_apply_one(al_head(fns), kd_ctx), acc)
    );
  }
}

/// Collect `(esc-m . seed-m)` for closed-world `mod-local` functions once across a module's functions + data,
/// attaching AIR-H relational `(prng . lsub)` IPA seeds under `'__hrel_ipa__` in `esc-m` when `fns` are AIR-H.
[[nodiscard]] AlVal xa_air_opt_kd_collect_seeds(auto fns, auto data) {
  const auto sr = xa_air_opt_kd_scan_fns(fns, xa_air_opt_kd_scan_data_stk(data, AlMap{}), AlMap{});
  const auto hr = xa_air_ipa_hrel_mod(fns, data);
  if (al_is_null(hr)) {
    return sr;
  } else {
    return al_cons(al_put(al_head(sr), al_sym("__hrel_ipa__"), hr), al_tail(sr));
  }
}

/// Return base function name only when `fn` is a compiler-generated `<base>__pwf` PTW twin (verified via `ipa-owner`), else `nm`.
// local
[[nodiscard]] AlVal xa_air_opt_kd_pwf_owner(auto fn, auto nm) {
  const auto n = al_len(nm);
  if ((n > int64_t{5}) && al_string_eq_at(nm, al_fx_sub(n, int64_t{5}), "__pwf")) {
    const auto base = al_sub(nm, int64_t{0}, al_fx_sub(n, int64_t{5}));
    if (al_equal(xa_air_v_get_attr(xa_air_fn_attrs(fn), "ipa-owner"), al_cons(true, base))) {
      return base;
    } else {
      return nm;
    }
  } else {
    return nm;
  }
}

/// Apply `xa-air-opt-kd-fn-seeded` (plus singleton-fix stamp and AIR-H relational/range seeds if present) to one AIR-L function `fn`.
[[nodiscard]] AlVal xa_air_opt_kd_apply_one(auto fn, auto kd_ctx) {
  if (al_is_null(kd_ctx)) {
    return fn;
  } else {
    const auto nm = al_str(xa_air_fn_name(fn));
    const auto bnm = xa_air_opt_kd_pwf_owner(fn, nm);
    const auto ok_esc = ((!(al_has(al_head(kd_ctx), nm))) && (!(al_has(al_head(kd_ctx), bnm))));
    const auto ok_ml = al_and(ok_esc, [&]() -> AlVal { return xa_air_opt_kd_mod_local_ok_p(fn); });
    const auto fn1 = [&]() -> AlVal {
      if ((!al_truthy(ok_ml)) ||
        (al_len(al_tail(kd_ctx)) == int64_t{0}) ||
        (!(al_has(al_tail(kd_ctx), nm)))) {
        return fn;
      } else {
        const auto tup = al_get(al_tail(kd_ctx), nm);
        if (al_is_pair(tup) &&
          (xa_list_len(tup) == xa_list_len(xa_air_fn_params(fn))) &&
          al_truthy(xa_air_l_has_nonnil_p(tup))) {
          const auto f0 = xa_air_opt_kd_fn_seeded(fn, tup);
          if (al_eq(f0, fn)) {
            return fn;
          } else {
            return xa_air_opt_kd_stamp_fix_fn(f0, tup);
          }
        } else {
          return fn;
        }
      }
    }();
    const auto hr = al_if(al_truthy(ok_ml), [&]() { return al_get(al_head(kd_ctx), al_sym("__hrel_ipa__")); }, [&]() { return nullptr; });
    if (al_is_null(hr)) {
      return fn1;
    } else {
      return xa_air_ipa_hrel_apply_one(fn1, bnm, hr);
    }
  }
}

/// Module-level pass: propagate closed-world external call-site constant ranges into non-escaping `mod-local` functions.
[[nodiscard]] AlVal xa_air_opt_kd_mod_pass(auto fns, auto data) {
  const auto sr = xa_air_opt_kd_collect_seeds(fns, data);
  if (al_len(al_tail(sr)) == int64_t{0}) {
    return fns;
  } else {
    return xa_air_opt_kd_apply_mod_fns(fns, sr, nullptr);
  }
}

/// Meet two relational `len-sub` entries `(s_idx . K)` (`nil` = top, `'bot` = conflict).
// local
[[nodiscard]] AlVal xa_air_ipa_lsub_meet(auto old, auto new_) {
  if (al_is_null(old)) {
    return new_;
  } else if (al_eq(old, al_sym("bot")) || al_eq(new_, al_sym("bot"))) {
    return al_sym("bot");
  } else if (al_is_pair(old) && al_is_pair(new_) && (al_head(old) == al_head(new_))) {
    return al_cons(al_head(old), al_if((al_tail(old) < al_tail(new_)), [&]() { return al_tail(old); }, [&]() { return al_tail(new_); }));
  } else {
    return al_sym("bot");
  }
}

/// Find arg index `si` in `args` whose `ref:` root in `st` equals `rv`, or -1.
// local
[[nodiscard]] AlVal xa_air_ipa_lsub_find_ref(auto args, int64_t si, auto rv, auto st) {
  if (al_is_null(args)) {
    return int64_t{-1};
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_equal(xa_air_opt_dp_ref_get(xa_air_v_op_arg1(al_head(args)), st), rv)) {
    return si;
  } else {
    return xa_air_ipa_lsub_find_ref(al_tail(args), al_fx_add(si, int64_t{1}), rv, st);
  }
}

/// Merge one call/tailcall site's `lbv:` bounds into candidate `tgt` (and its wproof partner if any).
// local
[[nodiscard]] AlVal xa_air_ipa_lsub_merge_args(auto tgt, auto all_args, auto rem, int64_t j, auto st, auto nrel, auto chg) {
  if (al_is_null(rem)) {
    return al_cons(nrel, chg);
  } else {
    const auto a = al_head(rem);
    const auto k = al_cat(tgt, ":", al_str(j));
    const auto old = al_get(nrel, k);
    const auto lbv = al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return al_get(st, al_cat("lbv:", xa_air_v_op_arg1(a))); }, [&]() { return nullptr; });
    const auto si = al_if(al_is_pair(lbv), [&]() { return xa_air_ipa_lsub_find_ref(all_args, int64_t{0}, al_head(lbv), st); }, [&]() { return int64_t{-1}; });
    const auto nv = [&]() -> AlVal {
      if (al_eq(lbv, al_sym("top"))) {
        return old;
      } else {
        return xa_air_ipa_lsub_meet(
          old,
          al_if((si >= int64_t{0}), [&]() { return al_cons(si, al_tail(lbv)); }, [&]() { return al_sym("bot"); })
        );
      }
    }();
    const auto c1 = (!(al_equal(old, nv)));
    return xa_air_ipa_lsub_merge_args(
      tgt,
      all_args,
      al_tail(rem),
      al_fx_add(j, int64_t{1}),
      st,
      al_if(al_truthy(c1), [&]() { return al_put(nrel, k, nv); }, [&]() { return nrel; }),
      al_or(chg, [&]() -> AlVal { return c1; })
    );
  }
}

/// Public site merger for relational `len-sub` IPA (`xa-air-ipa-lsub-mod` and `xa-air-ipa-hrel-mod`).
[[nodiscard]] AlVal xa_air_ipa_lsub_site(auto tgt, auto args, auto cands, auto st, auto nrel, auto chg) {
  const auto r1 = al_if(al_has(cands, tgt), [&]() { return xa_air_ipa_lsub_merge_args(tgt, args, args, int64_t{0}, st, nrel, chg); }, [&]() { return al_cons(nrel, chg); });
  const auto pt = xa_air_wproof_partner(tgt);
  if ((!al_is_null(pt)) && al_has(cands, pt)) {
    return xa_air_ipa_lsub_merge_args(pt, args, args, int64_t{0}, st, al_head(r1), al_tail(r1));
  } else {
    return r1;
  }
}

/// Seed block-0 `lbv:` entries for candidate `fn` from `rel-m` (`top-p` seeds unseen fixnum params as `'top` during fixpoint).
[[nodiscard]] AlVal xa_air_ipa_lsub_seed_ps(auto nm, auto ps, int64_t j, auto all_ps, auto rel_m, auto top_p, auto st) {
  if (al_is_null(ps)) {
    return st;
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto v = al_get(rel_m, al_cat(nm, ":", al_str(j)));
    const auto fix_p = xa_air_v_has_fact_p(xa_air_v_param_facts(p), "fix");
    const auto sp = [&]() -> AlVal {
      if (al_truthy(fix_p) &&
        al_is_pair(v) &&
        (al_head(v) >= int64_t{0}) &&
        (al_head(v) < xa_list_len(all_ps))) {
        return al_nth(al_head(v), all_ps);
      } else {
        return nullptr;
      }
    }();
    const auto ok = al_and(
      (!al_is_null(sp)),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto sfs = xa_air_v_param_facts(sp);
          return al_or(
            xa_air_opt_licm_str_kind_p(sfs),
            [&]() -> AlVal {
              return xa_air_opt_licm_pvec_kind_p(sfs);
            }
          );
        }();
      }
    );
    const auto st1 = [&]() -> AlVal {
      if (al_truthy(ok)) {
        return al_put(st, al_cat("lbv:", pn), al_cons(xa_air_v_param_name(sp), al_tail(v)));
      } else if (al_truthy(top_p) && al_truthy(fix_p) && al_is_null(v)) {
        return al_put(st, al_cat("lbv:", pn), al_sym("top"));
      } else {
        return st;
      }
    }();
    return xa_air_ipa_lsub_seed_ps(
      nm,
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      all_ps,
      rel_m,
      top_p,
      st1
    );
  }
}

/// Transfer instructions of one block for relational `len-sub` IPA.
// local
[[nodiscard]] AlVal xa_air_ipa_lsub_insts(auto insts, int64_t i, int64_t n, auto valtbl, auto cands, auto st, auto nrel, auto chg) {
  if (i >= n) {
    return al_list(st, nrel, chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto one = (al_is_pair(dsts) && al_is_null(al_tail(dsts)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto dty = al_if(al_truthy(one), [&]() { return al_str(xa_air_v_param_type(al_head(dsts))); }, [&]() { return ""; });
    const auto st1 = [&]() -> AlVal {
      if (!al_truthy(one)) {
        return st;
      } else if (al_equal(op, "h.refine") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
        const auto av = xa_air_v_op_arg1(al_head(args));
        const auto s1 = al_put(st, al_cat("ref:", d0), xa_air_opt_dp_ref_get(av, st));
        const auto lb = al_get(st, al_cat("lbv:", av));
        if (al_is_null(lb)) {
          return s1;
        } else {
          return al_put(s1, al_cat("lbv:", d0), lb);
        }
      } else {
        return xa_air_opt_dp_track_rel(d0, dty, op, args, valtbl, st);
      }
    }();
    const auto mr = [&]() -> AlVal {
      if ((al_equal(op, "call") || al_equal(op, "call.u")) &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
        return xa_air_ipa_lsub_site(
          al_str(xa_air_v_op_arg1(al_head(args))),
          al_tail(args),
          cands,
          st1,
          nrel,
          chg
        );
      } else {
        return al_cons(nrel, chg);
      }
    }();
    return xa_air_ipa_lsub_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      cands,
      st1,
      al_head(mr),
      al_tail(mr)
    );
  }
}

/// Whole-module relational `len-sub` IPA fixpoint (`lim <= len(s) - K`, `0 <= K <= 64`) over non-escaping `cands`.
[[nodiscard]] AlVal xa_air_ipa_lsub_mod(auto fns, auto pris, auto cands) {
  return xa_air_ipa_lsub_fp(fns, pris, cands, AlMap{}, int64_t{0});
}

/// Iterates AIR-L inter-procedural `len(s) - K` relational fixpoint (fail-closed at 12 rounds).
// local
[[nodiscard]] AlVal xa_air_ipa_lsub_fp(auto fns, auto pris, auto cands, auto rel_m, int64_t rnd) {
  if (rnd >= int64_t{12}) {
    return AlMap{};
  } else {
    const auto r = xa_air_ipa_lsub_round(fns, pris, cands, rel_m, rel_m, nullptr);
    if (al_truthy(al_tail(r))) {
      return xa_air_ipa_lsub_fp(fns, pris, cands, al_head(r), al_fx_add(rnd, int64_t{1}));
    } else {
      return al_head(r);
    }
  }
}

/// Runs one whole-module AIR-L `len(s) - K` propagation round across all functions.
// local
[[nodiscard]] AlVal xa_air_ipa_lsub_round(auto fns, auto pris, auto cands, auto rel_m, auto nrel, auto chg) {
  if (al_is_null(fns)) {
    return al_cons(nrel, chg);
  } else {
    const auto fn = al_head(fns);
    const auto pi = al_get(pris, al_str(xa_air_fn_name(fn)));
    const auto blks = xa_air_fn_blocks(fn);
    const auto pc = [&]() -> AlVal {
      if (al_is_null(pi)) {
        return nullptr;
      } else {
        return xa_air_opt_l_dp_pred_counts(
          blks,
          int64_t{0},
          al_len(blks),
          xa_air_fn_blkidx(fn),
          AlMap{}
        );
      }
    }();
    const auto r = [&]() -> AlVal {
      if (al_is_null(pi)) {
        return al_cons(nrel, chg);
      } else {
        return xa_air_ipa_lsub_rpo(
          fn,
          al_nth(int64_t{0}, pi),
          pi,
          pc,
          cands,
          rel_m,
          AlMap{},
          nrel,
          chg
        );
      }
    }();
    return xa_air_ipa_lsub_round(al_tail(fns), pris, cands, rel_m, al_head(r), al_tail(r));
  }
}

/// Merges any terminator edges (`jump`/`br`/`switch`) targeting block 0 (`b0n`) into `rel-m` for candidate `nm`.
// local
[[nodiscard]] AlVal xa_air_ipa_lsub_b0_ops(auto ops, auto nm, auto b0n, auto cands, auto st, auto nrel, auto chg) {
  if (al_is_null(ops)) {
    return al_cons(nrel, chg);
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(op)), b0n)) {
      const auto r = xa_air_ipa_lsub_site(nm, xa_air_v_op_arg2(op), cands, st, nrel, chg);
      return xa_air_ipa_lsub_b0_ops(al_tail(ops), nm, b0n, cands, st, al_head(r), al_tail(r));
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_ipa_lsub_b0_ops(
        al_cons(al_nth(int64_t{2}, op), al_tail(ops)),
        nm,
        b0n,
        cands,
        st,
        nrel,
        chg
      );
    } else {
      return xa_air_ipa_lsub_b0_ops(al_tail(ops), nm, b0n, cands, st, nrel, chg);
    }
  }
}

/// Propagates `len(s) - K` relational facts across one function's RPO blocks, call sites, and block-0 back-edges.
// local
[[nodiscard]] AlVal xa_air_ipa_lsub_rpo(auto fn, auto rpo, auto pi, auto pred_cnt, auto cands, auto rel_m, auto ex_m, auto nrel, auto chg) {
  if (al_is_null(rpo)) {
    return al_cons(nrel, chg);
  } else {
    const auto b = al_head(rpo);
    const auto blks = xa_air_fn_blocks(fn);
    const auto blk = al_vec_ref(blks, b);
    const auto bn = al_str(xa_air_blk_name(blk));
    const auto b0n = al_str(xa_air_blk_name(al_at_c<0>(blks)));
    const auto idom = al_nth(int64_t{1}, pi);
    const auto be_m = al_nth(int64_t{2}, pi);
    const auto it = al_nth(int64_t{3}, pi);
    const auto nm = al_str(xa_air_fn_name(fn));
    const auto bad = al_or(
      xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"),
      [&]() -> AlVal {
        return al_has(it, bn);
      }
    );
    const auto d = al_if(((b > int64_t{0}) && (!al_truthy(bad))), [&]() { return al_get(idom, b); }, [&]() { return nullptr; });
    const auto st0 = [&]() -> AlVal {
      if (al_truthy(bad)) {
        return AlMap{};
      } else if (b == int64_t{0}) {
        if (al_has(cands, nm)) {
          return xa_air_ipa_lsub_seed_ps(
            nm,
            xa_air_blk_params(blk),
            int64_t{0},
            xa_air_blk_params(blk),
            rel_m,
            true,
            AlMap{}
          );
        } else {
          return AlMap{};
        }
      } else if (al_is_null(d)) {
        return AlMap{};
      } else {
        const auto dst = [&]() -> AlVal {
          const auto v = al_get(ex_m, d);
          if (al_is_null(v)) {
            return AlMap{};
          } else {
            return v;
          }
        }();
        const auto bps = xa_air_blk_params(blk);
        const auto ea = al_if(al_is_pair(bps), [&]() { return xa_air_opt_dp_pred_eargs(d, bn, blks); }, [&]() { return nullptr; });
        const auto aps = al_if(al_is_pair(ea), [&]() { return xa_air_ipa_lsub_preds(blks, int64_t{0}, al_len(blks), bn, nullptr); }, [&]() { return nullptr; });
        const auto pc_ok = (al_is_pair(aps) && al_equal(al_get(pred_cnt, b), xa_list_len(aps)));
        if (al_is_pair(ea) && al_truthy(pc_ok) && al_is_null(al_tail(aps))) {
          return xa_air_opt_dp_bind_rel(bps, ea, int64_t{0}, nullptr, bn, blks, dst, dst);
        } else if (al_is_pair(ea) &&
          al_truthy(pc_ok) &&
          al_has(be_m, b) &&
          al_truthy(xa_air_opt_l_dp_all_entry_or_be_p(aps, d, b, idom))) {
          return xa_air_opt_dp_bind_rel(
            bps,
            ea,
            int64_t{0},
            xa_air_opt_l_dp_back_preds(aps, d, nullptr),
            bn,
            blks,
            dst,
            dst
          );
        } else {
          return dst;
        }
      }
    }();
    const auto ir = xa_air_ipa_lsub_insts(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      xa_air_fn_valtbl(fn),
      cands,
      st0,
      nrel,
      chg
    );
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto mr = [&]() -> AlVal {
      if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
        al_is_pair(tas) &&
        al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("imm-sym"))) {
        return xa_air_ipa_lsub_site(
          al_str(xa_air_v_op_arg1(al_head(tas))),
          al_tail(tas),
          cands,
          al_nth(int64_t{0}, ir),
          al_nth(int64_t{1}, ir),
          al_nth(int64_t{2}, ir)
        );
      } else if (al_has(cands, nm) &&
        (al_equal(top, "jump") || al_equal(top, "br") || al_equal(top, "switch"))) {
        return xa_air_ipa_lsub_b0_ops(
          tas,
          nm,
          b0n,
          cands,
          al_nth(int64_t{0}, ir),
          al_nth(int64_t{1}, ir),
          al_nth(int64_t{2}, ir)
        );
      } else {
        return al_cons(al_nth(int64_t{1}, ir), al_nth(int64_t{2}, ir));
      }
    }();
    return xa_air_ipa_lsub_rpo(
      fn,
      al_tail(rpo),
      pi,
      pred_cnt,
      cands,
      rel_m,
      al_put(ex_m, b, al_nth(int64_t{0}, ir)),
      al_head(mr),
      al_tail(mr)
    );
  }
}

/// Builds block predecessor-count map for single-predecessor relational inheritance.
// local
[[nodiscard]] AlVal xa_air_ipa_lsub_preds(auto blks, int64_t b, int64_t nb, auto bn, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    return xa_air_ipa_lsub_preds(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      bn,
      al_if(al_is_null(xa_air_opt_dp_pred_eargs(b, bn, blks)), [&]() { return acc; }, [&]() { return al_cons(b, acc); })
    );
  }
}

