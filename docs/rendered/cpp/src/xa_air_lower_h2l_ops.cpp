// [Alien pure view (cpp) | 146 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_air_h2l_subst_ops(auto ops, auto subst);
[[nodiscard]] AlVal xa_air_h2l_arg_kind_p(auto j, auto ak, auto orig_args, auto args, auto kmap, auto kind);
[[nodiscard]] AlVal xa_air_h2l_nth_steps(auto k, auto cur_op, auto nblk, auto src, auto st);
[[nodiscard]] AlVal xa_air_h2l_ascii_p(auto s, auto i, auto n);
[[nodiscard]] AlVal xa_air_h2l_equal_str_words(auto x_op, auto s, auto off, auto n, auto cv, auto jblk, auto src, auto st);
[[nodiscard]] AlVal xa_air_h2l_cold_call_join(auto blk, auto rtn, auto args, auto jblk, auto src, auto st);
[[nodiscard]] AlVal xa_air_h2l_const_join(auto blk, auto cop, auto jblk, auto src, auto st);
[[nodiscard]] AlVal xa_air_h2l_drop_attr(auto attrs, auto k);
[[nodiscard]] AlVal xa_air_h2l_drop_attr_loop(auto attrs, auto k, auto acc);
[[nodiscard]] AlVal xa_air_h2l_fma_known_p(auto args, auto orig, auto kmap);
[[nodiscard]] AlVal xa_air_h2l_lookup_unboxed_f64(auto x_op, auto st);
[[nodiscard]] AlVal xa_air_h2l_unbox_f64_chk(auto x_op, auto known_f64, auto fail_blk, auto src, auto st);
[[nodiscard]] AlVal xa_air_h2l_box_f64_to(auto fvar, auto dst, auto facts, auto attrs, auto st);
[[nodiscard]] AlVal xa_air_h2l_emit_f64_dyn_unboxed_ex(auto num_op, auto dst, auto num_only_p, auto st);
[[nodiscard]] AlVal xa_air_h2l_op_is_num_p(auto opnd, auto valtbl, auto blocks, auto kmap, auto fuel);
[[nodiscard]] AlVal xa_air_h2l_select_num_p(auto a, auto b, auto valtbl, auto blocks, auto kmap, auto fuel);
[[nodiscard]] AlVal xa_air_h2l_f64_const_raw(auto dsts, auto args, auto st);
[[nodiscard]] AlVal xa_air_h2l_inst_h(auto ins, auto op0, auto op, auto dsts, auto orig_args, auto args, auto facts, auto src, auto attrs, auto subst, auto valtbl, auto blocks, auto st0);
[[nodiscard]] AlVal xa_air_h2l_arg_fix_p(auto j, auto ak, auto orig_args, auto args, auto kmap, auto valtbl, auto blocks);
[[nodiscard]] AlVal xa_air_h2l_all_val_ops_p(auto ops, auto valtbl);
[[nodiscard]] AlVal xa_air_h2l_inst_slow(auto ins, auto op, auto dsts, auto orig_args, auto args, auto facts, auto src, auto attrs, auto valtbl, auto blocks, auto st0);
[[nodiscard]] AlVal xa_air_h2l_vs_action(auto dsts, auto vs);

/// Chase the `h.refine`/`h.check` substitution map up to 64 hops to find the underlying SSA value name.
[[nodiscard]] AlVal xa_air_h2l_resolve_var(auto vn, auto subst, auto steps) {
  if (steps >= int64_t{64}) {
    return vn;
  } else {
    const auto nv = xa_sb_get_val(vn, subst);
    if (al_is_null(nv)) {
      return vn;
    } else {
      return xa_air_h2l_resolve_var(nv, subst, al_fx_add(steps, int64_t{1}));
    }
  }
}

/// Rewrite SSA variable arguments inside a `blk-ref` operand through the substitution map.
[[nodiscard]] AlVal xa_air_h2l_subst_blkref(auto opnd, auto subst) {
  if (al_is_pair(opnd) && al_eq(al_head(opnd), al_sym("blk-ref"))) {
    const auto args = al_nth(int64_t{2}, opnd);
    const auto next = xa_air_h2l_subst_ops(args, subst);
    if (al_eq(args, next)) {
      return opnd;
    } else {
      return al_list(al_sym("blk-ref"), al_nth(int64_t{1}, opnd), next);
    }
  } else {
    return opnd;
  }
}

/// Rewrite a single AIR operand, keeping the original record when an alias does not change it.
[[nodiscard]] AlVal xa_air_h2l_subst_op(auto opnd, auto subst) {
  if (!al_is_pair(opnd)) {
    return opnd;
  } else {
    const auto tag = al_head(opnd);
    if (al_eq(tag, al_sym("var"))) {
      const auto v = al_head(al_tail(opnd));
      const auto root = xa_air_h2l_resolve_var(v, subst, int64_t{0});
      if (al_eq(v, root)) {
        return opnd;
      } else {
        return al_list(al_sym("var"), root);
      }
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_h2l_subst_blkref(opnd, subst);
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      const auto ref = al_nth(int64_t{2}, opnd);
      const auto next = xa_air_h2l_subst_blkref(ref, subst);
      if (al_eq(ref, next)) {
        return opnd;
      } else {
        return al_list(al_sym("sw-arm"), al_nth(int64_t{1}, opnd), next);
      }
    } else {
      return opnd;
    }
  }
}

/// Copy the checked prefix only after finding a changed operand.
// local
[[nodiscard]] AlVal xa_air_h2l_subst_prefix(auto ops, auto stop, auto acc) {
  if (al_eq(ops, stop)) {
    return acc;
  } else {
    return xa_air_h2l_subst_prefix(al_tail(ops), stop, al_cons(al_head(ops), acc));
  }
}

/// Rewrite the suffix once the first alias is found.
// local
[[nodiscard]] AlVal xa_air_h2l_subst_tail(auto ops, auto subst, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    return xa_air_h2l_subst_tail(
      al_tail(ops),
      subst,
      al_cons(xa_air_h2l_subst_op(al_head(ops), subst), acc)
    );
  }
}

/// Find the first changed operand, returning the input list without allocation if nothing changes.
// local
[[nodiscard]] AlVal xa_air_h2l_subst_scan(auto ops, auto orig, auto subst) {
  if (al_is_null(ops)) {
    return orig;
  } else {
    const auto next = xa_air_h2l_subst_op(al_head(ops), subst);
    if (al_eq(next, al_head(ops))) {
      return xa_air_h2l_subst_scan(al_tail(ops), orig, subst);
    } else {
      return xa_air_h2l_subst_tail(
        al_tail(ops),
        subst,
        al_cons(next, xa_air_h2l_subst_prefix(orig, ops, nullptr))
      );
    }
  }
}

/// Reuse the original operand list unless the refine/check map actually rewrites it.
[[nodiscard]] AlVal xa_air_h2l_subst_ops(auto ops, auto subst) {
  if (al_is_null(ops) || (al_len(subst) == int64_t{0})) {
    return ops;
  } else {
    return xa_air_h2l_subst_scan(ops, ops, subst);
  }
}

/// Direct runtime-mapped H ops (fallback for larger vec.new or ops without inline fast paths)
[[nodiscard]] AlVal xa_air_h2l_rt_op_name(auto op, auto args) {
  if (al_equal(op, "h.div")) {
    return "rt_div2";
  } else if (al_equal(op, "h.mod")) {
    return "rt_mod2";
  } else if (al_equal(op, "h.vec.len")) {
    return "rt_b_vec_len";
  } else if (al_equal(op, "h.vec.new")) {
    return "rt_b_vec";
  } else if (al_equal(op, "h.vec.ref")) {
    return "rt_b_vec_ref";
  } else if (al_equal(op, "h.vec.set")) {
    return "rt_b_vec_set";
  } else if (al_equal(op, "h.vec.set.reuse")) {
    return "rt_fbip_vec_set";
  } else if (al_equal(op, "h.str.len")) {
    return "rt_b_string_length";
  } else if (al_equal(op, "h.str.byte")) {
    return "rt_b_char_code_at";
  } else if (al_equal(op, "h.str.cat")) {
    if (xa_list_len(args) == int64_t{2}) {
      return "rt_str_append2";
    } else {
      return "rt_b_string_append";
    }
  } else if (al_equal(op, "h.map.get")) {
    return "rt_b_map_get";
  } else if (al_equal(op, "h.map.put")) {
    return "rt_b_map_put";
  } else if (al_equal(op, "h.map.put.reuse")) {
    return "rt_fbip_map_put";
  } else if (al_equal(op, "h.rev.reuse")) {
    return "rt_fbip_reverse";
  } else if (al_equal(op, "h.f64.box")) {
    return "rt_f64_box";
  } else if (al_equal(op, "h.f64.unbox")) {
    return "rt_f64_unbox";
  } else if (al_equal(op, "h.fuel")) {
    return "rt_sandbox_tick";
  } else {
    return nullptr;
  }
}

/// Pair alloc / car / cdr
/// Lower `h.cons` into a 24-byte `l.alloc` (header 6152), car/cdr stores at offsets 8 and 16, and tag-1
/// pointer tagging.
[[nodiscard]] AlVal xa_air_h2l_emit_cons(auto a_op, auto b_op, auto dst, auto facts, auto attrs, auto st) {
  const auto pr = xa_air_h2l_emit_fresh(
    "ptr",
    "l.alloc",
    al_list(al_list(al_sym("imm-i"), int64_t{24}), al_list(al_sym("imm-i"), int64_t{6152})),
    st
  );
  const auto p = al_head(pr);
  [[maybe_unused]] const auto _x_th_1 = xa_air_h2l_emit(
    nullptr,
    "l.store",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), p),
      al_list(al_sym("imm-i"), int64_t{8}),
      a_op
    ),
    nullptr,
    al_tail(pr)
  );
  [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_emit(
    nullptr,
    "l.store",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), p),
      al_list(al_sym("imm-i"), int64_t{16}),
      b_op
    ),
    nullptr,
    _x_th_1
  );
  return xa_air_h2l_emit_facts(
    al_list(al_list(dst, "val")),
    "l.tag",
    al_list(al_list(al_sym("var"), p), al_list(al_sym("imm-i"), int64_t{1})),
    facts,
    attrs,
    _x_th_2
  );
}

/// Lower `h.car`/`h.cdr` into a direct `l.load` when known-pair, a tag-1 trap-pair check when proven
/// non-nil, otherwise check tag 1, return `nil` on `nil` (word 7), or trap `pair`.
[[nodiscard]] AlVal xa_air_h2l_emit_car_cdr(auto off, auto x_op, auto dst, auto known_pair, auto non_nil_p, auto st) {
  if (al_truthy(known_pair)) {
    return xa_air_h2l_emit_dst(
      dst,
      "val",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "val"), x_op, al_list(al_sym("imm-i"), off)),
      nullptr,
      st
    );
  } else if (al_truthy(non_nil_p)) {
    const auto src = xa_air_h2l_st_src(st);
    const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x_op), st);
    const auto tgr = xa_air_h2l_emit_fresh(
      "i64",
      "l.and",
      al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
      al_tail(wr)
    );
    const auto ipr = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(tgr)), al_list(al_sym("imm-i"), int64_t{1})),
      al_tail(tgr)
    );
    const auto brp = xa_air_h2l_fresh_blk(al_tail(ipr));
    const auto pblk = al_head(brp);
    const auto brt = xa_air_h2l_ensure_type_trap_blk("pair", src, al_tail(brp));
    const auto tblk = al_head(brt);
    [[maybe_unused]] const auto _x_th_1 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(ipr), pblk, nullptr, tblk, nullptr, src),
      al_tail(brt)
    );
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_finish_local_trap_blk("pair", tblk, src, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_h2l_open_blk(pblk, nullptr, nullptr, _x_th_2);
    return xa_air_h2l_emit_dst(
      dst,
      "val",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "val"), x_op, al_list(al_sym("imm-i"), off)),
      nullptr,
      _x_th_3
    );
  } else {
    const auto src = xa_air_h2l_st_src(st);
    const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x_op), st);
    const auto w = al_head(wr);
    const auto tgr = xa_air_h2l_emit_fresh(
      "i64",
      "l.and",
      al_list(al_list(al_sym("var"), w), al_list(al_sym("imm-i"), int64_t{7})),
      al_tail(wr)
    );
    const auto ipr = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(tgr)), al_list(al_sym("imm-i"), int64_t{1})),
      al_tail(tgr)
    );
    const auto brp = xa_air_h2l_fresh_blk(al_tail(ipr));
    const auto pblk = al_head(brp);
    const auto brc = xa_air_h2l_fresh_blk(al_tail(brp));
    const auto cblk = al_head(brc);
    const auto brn = xa_air_h2l_fresh_blk(al_tail(brc));
    const auto nblk = al_head(brn);
    const auto brt = xa_air_h2l_ensure_type_trap_blk("pair", src, al_tail(brn));
    const auto tblk = al_head(brt);
    const auto brj = xa_air_h2l_fresh_blk(al_tail(brt));
    const auto jblk = al_head(brj);
    const auto st1 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(ipr), pblk, nullptr, cblk, nullptr, src),
      al_tail(brj)
    );
    const auto st2 = xa_air_h2l_open_blk(pblk, nullptr, nullptr, st1);
    const auto lr = xa_air_h2l_emit_fresh(
      "val",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "val"), x_op, al_list(al_sym("imm-i"), off)),
      st2
    );
    const auto st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(lr)), src), al_tail(lr));
    const auto st4 = xa_air_h2l_open_blk(cblk, nullptr, al_list("cold"), st3);
    const auto inr = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), w), al_list(al_sym("imm-i"), int64_t{7})),
      st4
    );
    const auto st5 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(inr), nblk, nullptr, tblk, nullptr, src),
      al_tail(inr)
    );
    const auto st5b = xa_air_h2l_finish_local_trap_blk("pair", tblk, src, st5);
    const auto st6 = xa_air_h2l_open_blk(nblk, nullptr, al_list("cold"), st5b);
    const auto rnr = xa_air_h2l_emit_fresh("val", "h.const", al_list(al_list(al_sym("imm-nil"))), st6);
    [[maybe_unused]] const auto _x_th_1 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(rnr)), src),
      al_tail(rnr)
    );
    return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, _x_th_1);
  }
}

/// For a proven pair-or-nil, branch on nil alone and retain the nil result without touching memory.
[[nodiscard]] AlVal xa_air_h2l_emit_list_field(auto off, auto x_op, auto dst, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x_op), st);
  const auto nr = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
    al_tail(wr)
  );
  const auto p = xa_air_h2l_fresh_blk(al_tail(nr));
  const auto n = xa_air_h2l_fresh_blk(al_tail(p));
  const auto j = xa_air_h2l_fresh_blk(al_tail(n));
  const auto ps = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(j);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(nr), al_head(n), nullptr, al_head(p), nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(p), nullptr, nullptr, _x_th_2);
  }();
  const auto lr = xa_air_h2l_emit_fresh(
    "val",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "val"), x_op, al_list(al_sym("imm-i"), off)),
    ps
  );
  const auto ns = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(lr);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(al_head(j), al_list(al_head(lr)), src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(n), nullptr, al_list("cold"), _x_th_2);
  }();
  const auto nv = xa_air_h2l_emit_fresh("val", "h.const", al_list(al_list(al_sym("imm-nil"))), ns);
  [[maybe_unused]] const auto _x_th_1 = al_tail(nv);
  [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(al_head(j), al_list(al_head(nv)), src),
    _x_th_1
  );
  return xa_air_h2l_open_blk(al_head(j), al_list(al_list(dst, "val", nullptr)), nullptr, _x_th_2);
}

/// Lower pair access without computing arithmetic metadata, selecting the weakest check needed by the operand facts.
[[nodiscard]] AlVal xa_air_h2l_lower_car_cdr(auto op, auto dsts, auto orig_args, auto args, auto attrs, auto valtbl, auto blocks, auto st) {
  const auto x = al_head(args);
  const auto o = al_head(orig_args);
  const auto kmap = xa_air_h2l_st_kmap(st);
  const auto k = xa_air_v_get_attr(attrs, "k0");
  const auto nn = (!(al_is_null(xa_air_v_get_attr(attrs, "non-nil"))));
  const auto dst = al_if(al_is_pair(dsts), [&]() { return al_head(al_head(dsts)); }, [&]() { return nullptr; });
  const auto off = (al_equal(op, "h.car") ? int64_t{7} : int64_t{15});
  const auto xk = xa_air_h2l_op_known_kind(x, kmap, valtbl, blocks);
  const auto kp = al_or(
    al_equal(al_tail(k), "pair"),
    [&]() -> AlVal {
      return al_or(
        xa_air_h2l_op_is_kind_p(o, kmap, "pair"),
        [&]() -> AlVal {
          return xa_air_h2l_op_is_kind_p(x, kmap, "pair");
        }
      );
    }
  );
  const auto kl = al_and(
    (!al_truthy(kp)),
    [&]() -> AlVal {
      return al_or(
        al_equal(al_tail(k), "list"),
        [&]() -> AlVal {
          return al_or(
            xa_air_h2l_op_is_kind_p(o, kmap, "list"),
            [&]() -> AlVal {
              return xa_air_h2l_op_is_kind_p(x, kmap, "list");
            }
          );
        }
      );
    }
  );
  if ((!al_truthy(kp)) &&
    (!al_truthy(kl)) &&
    (!(al_truthy(xa_air_h2l_kind_may_be_p(xk, "pair"))))) {
    if (al_equal(xk, "nil")) {
      return xa_air_h2l_emit_dst(
        dst,
        "val",
        "h.const",
        al_list(al_list(al_sym("imm-nil"))),
        nullptr,
        st
      );
    } else {
      return xa_air_h2l_emit_facts(
        dsts,
        "call.rt",
        al_list(
          al_list(al_sym("imm-sym"), (al_equal(op, "h.car") ? "rt_b_car" : "rt_b_cdr")),
          x
        ),
        nullptr,
        attrs,
        st
      );
    }
  } else if (al_truthy(kl) && (!al_truthy(nn))) {
    return xa_air_h2l_emit_list_field(off, x, dst, st);
  } else {
    return xa_air_h2l_emit_car_cdr(
      off,
      x,
      dst,
      al_or(kp, [&]() -> AlVal { return al_and(kl, [&]() -> AlVal { return nn; }); }),
      nn,
      st
    );
  }
}

/// Lower `(at x i)` of unknown kind: a plain vector (tag 5, subtag 104) with a fixnum 0 <= i < len loads inline; any
/// other value or index takes a cold `rt_b_at` call, so results and errors are unchanged.
[[nodiscard]] AlVal xa_air_h2l_emit_at_fast(auto x_op, auto i_op, auto const_k, auto known_fix, auto dst, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto brs = xa_air_h2l_fresh_blk(st);
  const auto sblk = al_head(brs);
  const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
  const auto jblk = al_head(brj);
  const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x_op), al_tail(brj));
  const auto tgr = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
    al_tail(wr)
  );
  const auto i5r = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(tgr)), al_list(al_sym("imm-i"), int64_t{5})),
    al_tail(tgr)
  );
  const auto brh = xa_air_h2l_fresh_blk(al_tail(i5r));
  const auto st1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(brh);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(i5r), al_head(brh), nullptr, sblk, nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(brh), nullptr, nullptr, _x_th_2);
  }();
  const auto hdrr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), x_op, al_list(al_sym("imm-i"), int64_t{-5})),
    st1
  );
  const auto subr = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(hdrr)), al_list(al_sym("imm-i"), int64_t{248})),
    al_tail(hdrr)
  );
  const auto isr = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(subr)), al_list(al_sym("imm-i"), int64_t{104})),
    al_tail(subr)
  );
  const auto brl = xa_air_h2l_fresh_blk(al_tail(isr));
  const auto st2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(brl);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(isr), al_head(brl), nullptr, sblk, nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(brl), nullptr, nullptr, _x_th_2);
  }();
  const auto st3 = [&]() -> AlVal {
    if ((!al_is_null(const_k)) || al_truthy(known_fix)) {
      return st2;
    } else {
      const auto wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(i_op), st2);
      const auto itr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        al_list(al_list(al_sym("var"), al_head(wir)), al_list(al_sym("imm-i"), int64_t{7})),
        al_tail(wir)
      );
      const auto ifr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), al_head(itr)), al_list(al_sym("imm-i"), int64_t{0})),
        al_tail(itr)
      );
      const auto bri = xa_air_h2l_fresh_blk(al_tail(ifr));
      [[maybe_unused]] const auto _x_th_1 = al_tail(bri);
      [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(al_head(ifr), al_head(bri), nullptr, sblk, nullptr, src),
        _x_th_1
      );
      return xa_air_h2l_open_blk(al_head(bri), nullptr, nullptr, _x_th_2);
    }
  }();
  const auto uir = [&]() -> AlVal {
    if (!al_is_null(const_k)) {
      return al_cons(al_list(al_sym("imm-i"), const_k), st3);
    } else {
      const auto wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(i_op), st3);
      const auto sr = xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        al_list(al_list(al_sym("var"), al_head(wir)), al_list(al_sym("imm-i"), int64_t{3})),
        al_tail(wir)
      );
      return al_cons(al_list(al_sym("var"), al_head(sr)), al_tail(sr));
    }
  }();
  const auto ui_op = al_head(uir);
  const auto lr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), x_op, al_list(al_sym("imm-i"), int64_t{3})),
    al_tail(uir)
  );
  const auto bndr = xa_air_h2l_emit_fresh(
    "b1",
    "l.ult",
    al_list(ui_op, al_list(al_sym("var"), al_head(lr))),
    al_tail(lr)
  );
  const auto brf = xa_air_h2l_fresh_blk(al_tail(bndr));
  const auto st4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(brf);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(bndr), al_head(brf), nullptr, sblk, nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(brf), nullptr, nullptr, _x_th_2);
  }();
  const auto er = [&]() -> AlVal {
    if (!al_is_null(const_k)) {
      return xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        al_list(
          al_list(al_sym("imm-type"), "val"),
          x_op,
          al_list(al_sym("imm-i"), (int64_t{11} + (int64_t{8} * const_k)))
        ),
        st4
      );
    } else {
      return xa_air_h2l_emit_fresh(
        "val",
        "l.loadx",
        al_list(
          al_list(al_sym("imm-type"), "val"),
          x_op,
          ui_op,
          al_list(al_sym("imm-i"), int64_t{8}),
          al_list(al_sym("imm-i"), int64_t{11})
        ),
        st4
      );
    }
  }();
  const auto st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(er)), src), al_tail(er));
  const auto st6 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st5);
  const auto svr = xa_air_h2l_emit_fresh(
    "val",
    "call.rt",
    al_list(al_list(al_sym("imm-sym"), "rt_b_at"), x_op, i_op),
    st6
  );
  const auto st7 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(jblk, al_list(al_head(svr)), src),
    al_tail(svr)
  );
  return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st7);
}

/// Emit the tag-5 and header-subtag `sub` checks on `x-op`, branching to `fail-blk` on a mismatch; returns the state
/// positioned in the block where both checks passed.
[[nodiscard]] AlVal xa_air_h2l_emit_subtag_guard(auto x_op, auto sub, auto fail_blk, auto src, auto st) {
  const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x_op), st);
  const auto tgr = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
    al_tail(wr)
  );
  const auto i5r = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(tgr)), al_list(al_sym("imm-i"), int64_t{5})),
    al_tail(tgr)
  );
  const auto brh = xa_air_h2l_fresh_blk(al_tail(i5r));
  const auto st1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(brh);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(i5r), al_head(brh), nullptr, fail_blk, nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(brh), nullptr, nullptr, _x_th_2);
  }();
  const auto hdrr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), x_op, al_list(al_sym("imm-i"), int64_t{-5})),
    st1
  );
  const auto subr = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(hdrr)), al_list(al_sym("imm-i"), int64_t{248})),
    al_tail(hdrr)
  );
  const auto isr = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(subr)), al_list(al_sym("imm-i"), sub)),
    al_tail(subr)
  );
  const auto brl = xa_air_h2l_fresh_blk(al_tail(isr));
  [[maybe_unused]] const auto _x_th_1 = al_tail(brl);
  [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
    xa_air_h2l_br_term(al_head(isr), al_head(brl), nullptr, fail_blk, nullptr, src),
    _x_th_1
  );
  return xa_air_h2l_open_blk(al_head(brl), nullptr, nullptr, _x_th_2);
}

/// Emit the fixnum-tag check on `i-op`, branching to `fail-blk` otherwise; returns the state positioned in the block
/// where it passed.
[[nodiscard]] AlVal xa_air_h2l_emit_fix_guard(auto i_op, auto fail_blk, auto src, auto st) {
  const auto wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(i_op), st);
  const auto itr = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(wir)), al_list(al_sym("imm-i"), int64_t{7})),
    al_tail(wir)
  );
  const auto ifr = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(itr)), al_list(al_sym("imm-i"), int64_t{0})),
    al_tail(itr)
  );
  const auto bri = xa_air_h2l_fresh_blk(al_tail(ifr));
  [[maybe_unused]] const auto _x_th_1 = al_tail(bri);
  [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
    xa_air_h2l_br_term(al_head(ifr), al_head(bri), nullptr, fail_blk, nullptr, src),
    _x_th_1
  );
  return xa_air_h2l_open_blk(al_head(bri), nullptr, nullptr, _x_th_2);
}

/// Continue in a fresh block after a successful runtime guard, or branch to the shared fallback.
[[nodiscard]] AlVal xa_air_h2l_guard(auto cmp, auto args, auto fail, auto src, auto st) {
  const auto test = xa_air_h2l_emit_fresh("b1", cmp, args, st);
  const auto next = xa_air_h2l_fresh_blk(al_tail(test));
  [[maybe_unused]] const auto _x_th_1 = al_tail(next);
  [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
    xa_air_h2l_br_term(al_head(test), al_head(next), nullptr, fail, nullptr, src),
    _x_th_1
  );
  return xa_air_h2l_open_blk(al_head(next), nullptr, nullptr, _x_th_2);
}

/// Guard an inline FFI base pointer (and optional byte offset) as fixnums with `wp > 0` (and `wp + wo > 0`),
/// branching to `fail` on any edge case and returning `(cons ptr-var st)` in the open fast block.
// local
[[nodiscard]] AlVal xa_air_h2l_emit_ffi_ptr_guard(auto p_op, auto off_op, auto kp, auto koff, auto fail, auto src, auto st) {
  const auto s0 = al_if(al_truthy(kp), [&]() { return st; }, [&]() { return xa_air_h2l_emit_fix_guard(p_op, fail, src, st); });
  const auto wpr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(p_op), s0);
  const auto s1 = xa_air_h2l_guard(
    "l.gt",
    al_list(al_list(al_sym("var"), al_head(wpr)), al_list(al_sym("imm-i"), int64_t{0})),
    fail,
    src,
    al_tail(wpr)
  );
  if (al_is_null(off_op)) {
    const auto sr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shr",
      al_list(al_list(al_sym("var"), al_head(wpr)), al_list(al_sym("imm-i"), int64_t{3})),
      s1
    );
    return xa_air_h2l_emit_fresh_attrs(
      "ptr",
      "l.i64.to.ptr",
      al_list(al_list(al_sym("var"), al_head(sr))),
      al_list(al_list("cap", "ffi")),
      al_tail(sr)
    );
  } else {
    const auto s2 = al_if(al_truthy(koff), [&]() { return s1; }, [&]() { return xa_air_h2l_emit_fix_guard(off_op, fail, src, s1); });
    const auto wor = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(off_op), s2);
    const auto sumr = xa_air_h2l_emit_fresh(
      "i64",
      "l.add",
      al_list(al_list(al_sym("var"), al_head(wpr)), al_list(al_sym("var"), al_head(wor))),
      al_tail(wor)
    );
    const auto s3 = xa_air_h2l_guard(
      "l.gt",
      al_list(al_list(al_sym("var"), al_head(sumr)), al_list(al_sym("imm-i"), int64_t{0})),
      fail,
      src,
      al_tail(sumr)
    );
    const auto sr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shr",
      al_list(al_list(al_sym("var"), al_head(sumr)), al_list(al_sym("imm-i"), int64_t{3})),
      s3
    );
    return xa_air_h2l_emit_fresh_attrs(
      "ptr",
      "l.i64.to.ptr",
      al_list(al_list(al_sym("var"), al_head(sr))),
      al_list(al_list("cap", "ffi")),
      al_tail(sr)
    );
  }
}

/// Guard inline FFI base pointer and byte offset as fixnums with `wp > 0` and `wp + wo > 0`, returning
/// `(list base-ptr off-i64 st)` in the open fast block so LICM hoists `base-ptr` and `l.loadx`/`l.storex` fold constants.
// local
[[nodiscard]] AlVal xa_air_h2l_emit_ffi_base_off(auto p_op, auto off_op, auto kp, auto koff, auto fail, auto src, auto st) {
  const auto s0 = al_if(al_truthy(kp), [&]() { return st; }, [&]() { return xa_air_h2l_emit_fix_guard(p_op, fail, src, st); });
  const auto wpr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(p_op), s0);
  const auto s1 = xa_air_h2l_guard(
    "l.gt",
    al_list(al_list(al_sym("var"), al_head(wpr)), al_list(al_sym("imm-i"), int64_t{0})),
    fail,
    src,
    al_tail(wpr)
  );
  const auto s2 = al_if(al_truthy(koff), [&]() { return s1; }, [&]() { return xa_air_h2l_emit_fix_guard(off_op, fail, src, s1); });
  const auto wor = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(off_op), s2);
  const auto sumr = xa_air_h2l_emit_fresh(
    "i64",
    "l.add",
    al_list(al_list(al_sym("var"), al_head(wpr)), al_list(al_sym("var"), al_head(wor))),
    al_tail(wor)
  );
  const auto s3 = xa_air_h2l_guard(
    "l.gt",
    al_list(al_list(al_sym("var"), al_head(sumr)), al_list(al_sym("imm-i"), int64_t{0})),
    fail,
    src,
    al_tail(sumr)
  );
  const auto br = xa_air_h2l_emit_fresh(
    "i64",
    "l.shr",
    al_list(al_list(al_sym("var"), al_head(wpr)), al_list(al_sym("imm-i"), int64_t{3})),
    s3
  );
  const auto pr = xa_air_h2l_emit_fresh_attrs(
    "ptr",
    "l.i64.to.ptr",
    al_list(al_list(al_sym("var"), al_head(br))),
    al_list(al_list("cap", "ffi")),
    al_tail(br)
  );
  const auto or1 = xa_air_h2l_emit_fresh(
    "i64",
    "l.sar",
    al_list(al_list(al_sym("var"), al_head(wor)), al_list(al_sym("imm-i"), int64_t{3})),
    al_tail(pr)
  );
  return al_list(al_head(pr), al_head(or1), al_tail(or1));
}

/// True for an `ffi-read-f64` / `ffi-read-f32` call lowered inline to an unboxed `f64` join.
[[nodiscard]] AlVal xa_air_h2l_ffi_f64_read_p(auto cname, auto args, auto valtbl) {
  return ((al_equal(cname, "rt_ffi_read_f64") || al_equal(cname, "rt_ffi_read_f32")) &&
    (xa_list_len(args) == int64_t{3}) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val"));
}

/// True for an `ffi-write-f64` / `ffi-write-f32` call lowered inline as an unboxed `f64` consumer.
[[nodiscard]] AlVal xa_air_h2l_ffi_f64_write_p(auto cname, auto args, auto valtbl) {
  return ((al_equal(cname, "rt_ffi_write_f64") || al_equal(cname, "rt_ffi_write_f32")) &&
    (xa_list_len(args) == int64_t{4}) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{3}, args), valtbl), "val"));
}

/// True for an `ffi-f64-dot-ptr` call lowered through `rt_ffi_f64_dot_ptr_u` to an unboxed `f64`.
[[nodiscard]] AlVal xa_air_h2l_ffi_f64_dot_p(auto cname, auto args, auto dst, auto valtbl) {
  return ((!al_is_null(dst)) &&
    al_equal(cname, "rt_ffi_f64_dot_ptr") &&
    (xa_list_len(args) == int64_t{4}) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{3}, args), valtbl), "val"));
}

/// Lower `(ffi-read-f64 p off)` / `(ffi-read-f32 p off)` inline with canonical sandbox/address guards into an
/// unboxed `f64` join (`cvtss2sd`/`fcvt` widens f32), eliding heap boxing for f64 consumers.
// local
[[nodiscard]] AlVal xa_air_h2l_emit_ffi_f64_read(auto f32_p, auto args, auto orig_args, auto valtbl, auto blocks, auto kmap, auto dst, auto facts, auto attrs, auto st0) {
  const auto src = xa_air_h2l_st_src(st0);
  const auto slow = xa_air_h2l_fresh_blk(st0);
  const auto fail = al_head(slow);
  const auto join = xa_air_h2l_fresh_blk(al_tail(slow));
  const auto sbm = xa_air_h2l_emit_fresh(
    "i64",
    "l.tc.load",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("imm-sym"), "sandbox")),
    al_tail(join)
  );
  const auto sbc = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(sbm)), al_list(al_sym("imm-i"), int64_t{2})),
    al_tail(sbm)
  );
  const auto sbo = xa_air_h2l_fresh_blk(al_tail(sbc));
  const auto s0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(sbo);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(sbc), fail, nullptr, al_head(sbo), nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(sbo), nullptr, nullptr, _x_th_2);
  }();
  const auto kp = xa_air_h2l_arg_fix_p(int64_t{1}, nullptr, orig_args, args, kmap, valtbl, blocks);
  const auto koff = xa_air_h2l_arg_fix_p(int64_t{2}, nullptr, orig_args, args, kmap, valtbl, blocks);
  const auto bo = xa_air_h2l_emit_ffi_base_off(
    al_nth(int64_t{1}, args),
    al_nth(int64_t{2}, args),
    kp,
    koff,
    fail,
    src,
    s0
  );
  const auto mty = (al_truthy(f32_p) ? "f32" : "f64");
  const auto lr = xa_air_h2l_emit_fresh(
    mty,
    "l.loadx",
    al_list(
      al_list(al_sym("imm-type"), mty),
      al_list(al_sym("var"), al_nth(int64_t{0}, bo)),
      al_list(al_sym("var"), al_nth(int64_t{1}, bo)),
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{0})
    ),
    al_nth(int64_t{2}, bo)
  );
  const auto fr = [&]() -> AlVal {
    if (al_truthy(f32_p)) {
      return xa_air_h2l_emit_fresh(
        "f64",
        "l.cvt.f64.f32",
        al_list(al_list(al_sym("var"), al_head(lr))),
        al_tail(lr)
      );
    } else {
      return lr;
    }
  }();
  const auto s1 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(al_head(join), al_list(al_head(fr)), src),
    al_tail(fr)
  );
  const auto s2 = xa_air_h2l_open_blk(fail, nullptr, al_list("cold"), s1);
  const auto cattrs = al_if(al_is_null(attrs), [&]() { return al_list(al_list("cap", "ffi")); }, [&]() { return attrs; });
  const auto cv = xa_air_h2l_emit_fresh_attrs("val", "call.rt", args, cattrs, s2);
  const auto uv = xa_air_h2l_emit_fresh(
    "f64",
    "call.rt",
    al_list(al_list(al_sym("imm-sym"), "rt_f64_unbox"), al_list(al_sym("var"), al_head(cv))),
    al_tail(cv)
  );
  const auto s3 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(al_head(join), al_list(al_head(uv)), src),
    al_tail(uv)
  );
  const auto fvr = xa_air_h2l_fresh_val(s3);
  const auto s4 = xa_air_h2l_open_blk(
    al_head(join),
    al_list(al_list(al_head(fvr), "f64", nullptr)),
    nullptr,
    al_tail(fvr)
  );
  return al_tail(xa_air_h2l_box_f64_to(al_head(fvr), dst, facts, nullptr, s4));
}

/// Lower `(ffi-write-f64 p off v)` / `(ffi-write-f32 p off v)` inline, reading unboxed `f64` directly from
/// `f64-unbox-map` (re-boxing only on the cold fallback for sandbox/OOB/BigInt/non-f64 values).
// local
[[nodiscard]] AlVal xa_air_h2l_emit_ffi_f64_write(auto f32_p, auto args, auto orig_args, auto valtbl, auto blocks, auto kmap, auto dst, auto attrs, auto st0) {
  const auto x_op = al_nth(int64_t{3}, args);
  const auto uv_x = xa_air_h2l_lookup_unboxed_f64(x_op, st0);
  const auto src = xa_air_h2l_st_src(st0);
  const auto slow = xa_air_h2l_fresh_blk(st0);
  const auto fail = al_head(slow);
  const auto join = xa_air_h2l_fresh_blk(al_tail(slow));
  const auto sbm = xa_air_h2l_emit_fresh(
    "i64",
    "l.tc.load",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("imm-sym"), "sandbox")),
    al_tail(join)
  );
  const auto sbc = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(sbm)), al_list(al_sym("imm-i"), int64_t{2})),
    al_tail(sbm)
  );
  const auto sbo = xa_air_h2l_fresh_blk(al_tail(sbc));
  const auto s0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(sbo);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(sbc), fail, nullptr, al_head(sbo), nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(sbo), nullptr, nullptr, _x_th_2);
  }();
  const auto kp = xa_air_h2l_arg_fix_p(int64_t{1}, nullptr, orig_args, args, kmap, valtbl, blocks);
  const auto koff = xa_air_h2l_arg_fix_p(int64_t{2}, nullptr, orig_args, args, kmap, valtbl, blocks);
  const auto bo = xa_air_h2l_emit_ffi_base_off(
    al_nth(int64_t{1}, args),
    al_nth(int64_t{2}, args),
    kp,
    koff,
    fail,
    src,
    s0
  );
  const auto kx = al_or(
    (!al_is_null(uv_x)),
    [&]() -> AlVal {
      return xa_air_h2l_arg_kind_p(int64_t{3}, nullptr, orig_args, args, kmap, "f64");
    }
  );
  const auto fr = xa_air_h2l_unbox_f64_chk(x_op, kx, fail, src, al_nth(int64_t{2}, bo));
  const auto lane = [&]() -> AlVal {
    if (al_truthy(f32_p)) {
      return xa_air_h2l_emit_fresh(
        "f32",
        "l.cvt.f32.f64",
        al_list(al_list(al_sym("var"), al_head(fr))),
        al_tail(fr)
      );
    } else {
      return fr;
    }
  }();
  const auto mty = (al_truthy(f32_p) ? "f32" : "f64");
  const auto s1 = xa_air_h2l_emit_facts(
    nullptr,
    "l.storex",
    al_list(
      al_list(al_sym("imm-type"), mty),
      al_list(al_sym("var"), al_nth(int64_t{0}, bo)),
      al_list(al_sym("var"), al_nth(int64_t{1}, bo)),
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{0}),
      al_list(al_sym("var"), al_head(lane))
    ),
    nullptr,
    nullptr,
    al_tail(lane)
  );
  const auto nr = xa_air_h2l_emit_fresh("val", "h.const", al_list(al_list(al_sym("imm-nil"))), s1);
  const auto s2 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(al_head(join), al_list(al_head(nr)), src),
    al_tail(nr)
  );
  const auto s3 = xa_air_h2l_open_blk(fail, nullptr, al_list("cold"), s2);
  const auto cattrs = al_if(al_is_null(attrs), [&]() { return al_list(al_list("cap", "ffi")); }, [&]() { return attrs; });
  const auto ret = [&]() -> AlVal {
    if (!al_is_null(uv_x)) {
      const auto bx = xa_air_h2l_box_f64_to(uv_x, nullptr, nullptr, nullptr, s3);
      return xa_air_h2l_emit_fresh_attrs(
        "val",
        "call.rt",
        al_list(
          al_nth(int64_t{0}, args),
          al_nth(int64_t{1}, args),
          al_nth(int64_t{2}, args),
          al_list(al_sym("var"), al_head(bx))
        ),
        cattrs,
        al_tail(bx)
      );
    } else {
      return xa_air_h2l_emit_fresh_attrs("val", "call.rt", args, cattrs, s3);
    }
  }();
  const auto s4 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(al_head(join), al_list(al_head(ret)), src),
    al_tail(ret)
  );
  return xa_air_h2l_open_blk(al_head(join), al_list(al_list(dst, "val", nullptr)), nullptr, s4);
}

/// Lower `(ffi-f64-dot-ptr a b n)` through its zero-alloc raw-f64 entry `rt_ffi_f64_dot_ptr_u`.
// local
[[nodiscard]] AlVal xa_air_h2l_emit_ffi_f64_dot(auto args, auto dst, auto facts, auto attrs, auto st) {
  const auto cattrs = al_if(al_is_null(attrs), [&]() { return al_list(al_list("cap", "ffi")); }, [&]() { return attrs; });
  const auto ur = xa_air_h2l_emit_fresh_attrs(
    "f64",
    "call.rt",
    al_cons(al_list(al_sym("imm-sym"), "rt_ffi_f64_dot_ptr_u"), al_tail(args)),
    cattrs,
    st
  );
  return al_tail(xa_air_h2l_box_f64_to(al_head(ur), dst, facts, nullptr, al_tail(ur)));
}

/// Inline constant-length (`0 <= klen <= 64`) `ffi-memcpy` / `ffi-copy-at` into `l.memcpy` with canonical
/// `(tc.load sandbox == 2)` and address guards, falling back to the cold runtime routine on edge cases.
// local
[[nodiscard]] AlVal xa_air_h2l_emit_ffi_copy(auto copy_at_p, auto args, auto orig_args, auto klen, auto valtbl, auto blocks, auto kmap, auto dst, auto attrs, auto st0) {
  const auto src = xa_air_h2l_st_src(st0);
  const auto slow = xa_air_h2l_fresh_blk(st0);
  const auto fail = al_head(slow);
  const auto join = xa_air_h2l_fresh_blk(al_tail(slow));
  const auto sbm = xa_air_h2l_emit_fresh(
    "i64",
    "l.tc.load",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("imm-sym"), "sandbox")),
    al_tail(join)
  );
  const auto sbc = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(sbm)), al_list(al_sym("imm-i"), int64_t{2})),
    al_tail(sbm)
  );
  const auto sbo = xa_air_h2l_fresh_blk(al_tail(sbc));
  const auto s0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(sbo);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(sbc), fail, nullptr, al_head(sbo), nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(sbo), nullptr, nullptr, _x_th_2);
  }();
  const auto kd = xa_air_h2l_arg_fix_p(int64_t{1}, nullptr, orig_args, args, kmap, valtbl, blocks);
  const auto kdo = al_if(al_truthy(copy_at_p), [&]() { return xa_air_h2l_arg_fix_p(int64_t{2}, nullptr, orig_args, args, kmap, valtbl, blocks); }, [&]() { return nullptr; });
  const auto ks = xa_air_h2l_arg_fix_p(
    (al_truthy(copy_at_p) ? int64_t{3} : int64_t{2}),
    nullptr,
    orig_args,
    args,
    kmap,
    valtbl,
    blocks
  );
  const auto kso = al_if(al_truthy(copy_at_p), [&]() { return xa_air_h2l_arg_fix_p(int64_t{4}, nullptr, orig_args, args, kmap, valtbl, blocks); }, [&]() { return nullptr; });
  const auto dr = xa_air_h2l_emit_ffi_ptr_guard(
    al_nth(int64_t{1}, args),
    al_if(al_truthy(copy_at_p), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; }),
    kd,
    kdo,
    fail,
    src,
    s0
  );
  const auto sr = xa_air_h2l_emit_ffi_ptr_guard(
    al_nth((al_truthy(copy_at_p) ? int64_t{3} : int64_t{2}), args),
    al_if(al_truthy(copy_at_p), [&]() { return al_nth(int64_t{4}, args); }, [&]() { return nullptr; }),
    ks,
    kso,
    fail,
    src,
    al_tail(dr)
  );
  const auto s1 = [&]() -> AlVal {
    if (klen > int64_t{0}) {
      return xa_air_h2l_emit_facts(
        nullptr,
        "l.memcpy",
        al_list(
          al_list(al_sym("var"), al_head(dr)),
          al_list(al_sym("var"), al_head(sr)),
          al_list(al_sym("imm-i"), klen)
        ),
        nullptr,
        nullptr,
        al_tail(sr)
      );
    } else {
      return al_tail(sr);
    }
  }();
  const auto res = xa_air_h2l_emit_fresh("val", "h.const", al_list(al_list(al_sym("imm-i"), klen)), s1);
  const auto s2 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(al_head(join), al_list(al_head(res)), src),
    al_tail(res)
  );
  const auto s3 = xa_air_h2l_open_blk(fail, nullptr, al_list("cold"), s2);
  const auto ret = xa_air_h2l_emit_fresh_attrs(
    "val",
    "call.rt",
    args,
    al_if(al_is_null(attrs), [&]() { return al_list(al_list("cap", "ffi")); }, [&]() { return attrs; }),
    s3
  );
  const auto s4 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(al_head(join), al_list(al_head(ret)), src),
    al_tail(ret)
  );
  return xa_air_h2l_open_blk(al_head(join), al_list(al_list(dst, "val", nullptr)), nullptr, s4);
}

/// Inline certified affine `strbuf-push-byte!` updates for writable builders with spare capacity (the nursery or
/// current arena, or old space outside arenas: `xa-air-h2l-word-owner-guard`, the test the runtime appends apply).
/// Frozen, full, sandboxed, and ill-typed calls branch to the cold `rt_fbip_strbuf_push_byte` slow path. The byte's
/// fixnum check (skipped when `kf` proves it) comes first and the builder's tag and subtag guards are skipped when
/// `ksb` proves it a builder, so the sandbox check heads the checks the writable-flag pass (xa-air-opt-pwf-fn) elides.
// local
[[nodiscard]] AlVal xa_air_h2l_emit_strbuf_push_byte(auto args, auto kf, auto ksb, auto dst, auto st) {
  const auto sb_op = al_nth(int64_t{1}, args);
  const auto b_op = al_nth(int64_t{2}, args);
  const auto src = xa_air_h2l_st_src(st);
  const auto slow = xa_air_h2l_fresh_blk(st);
  const auto fail = al_head(slow);
  const auto join = xa_air_h2l_fresh_blk(al_tail(slow));
  const auto sf = al_if(al_truthy(kf), [&]() { return al_tail(join); }, [&]() { return xa_air_h2l_emit_fix_guard(b_op, fail, src, al_tail(join)); });
  const auto sbm = xa_air_h2l_emit_fresh(
    "i64",
    "l.tc.load",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("imm-sym"), "sandbox")),
    sf
  );
  const auto s0 = xa_air_h2l_guard(
    "l.ne",
    al_list(al_list(al_sym("var"), al_head(sbm)), al_list(al_sym("imm-i"), int64_t{2})),
    fail,
    src,
    al_tail(sbm)
  );
  const auto s2 = al_if(al_truthy(ksb), [&]() { return s0; }, [&]() { return xa_air_h2l_emit_subtag_guard(sb_op, int64_t{208}, fail, src, s0); });
  const auto s3 = xa_air_h2l_word_owner_guard(sb_op, fail, src, s2);
  const auto nr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), sb_op, al_list(al_sym("imm-i"), int64_t{3})),
    s3
  );
  const auto capr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      sb_op,
      al_list(al_sym("imm-i"), int64_t{11})
    ),
    al_tail(nr)
  );
  const auto s4 = xa_air_h2l_guard(
    "l.ult",
    al_list(al_list(al_sym("var"), al_head(nr)), al_list(al_sym("var"), al_head(capr))),
    fail,
    src,
    al_tail(capr)
  );
  const auto bw = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(b_op), s4);
  const auto raw = xa_air_h2l_emit_fresh(
    "i64",
    "l.sar",
    al_list(al_list(al_sym("var"), al_head(bw)), al_list(al_sym("imm-i"), int64_t{3})),
    al_tail(bw)
  );
  const auto b8 = xa_air_h2l_emit_fresh(
    "i8",
    "l.trunc",
    al_list(al_list(al_sym("imm-type"), "i8"), al_list(al_sym("var"), al_head(raw))),
    al_tail(raw)
  );
  const auto s5 = xa_air_h2l_emit_facts(
    nullptr,
    "l.storex",
    al_list(
      al_list(al_sym("imm-type"), "i8"),
      sb_op,
      al_list(al_sym("var"), al_head(nr)),
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{19}),
      al_list(al_sym("var"), al_head(b8))
    ),
    nullptr,
    nullptr,
    al_tail(b8)
  );
  const auto n1 = xa_air_h2l_emit_fresh(
    "i64",
    "l.add",
    al_list(al_list(al_sym("var"), al_head(nr)), al_list(al_sym("imm-i"), int64_t{1})),
    s5
  );
  const auto s6 = xa_air_h2l_emit_facts(
    nullptr,
    "l.store",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      sb_op,
      al_list(al_sym("imm-i"), int64_t{3}),
      al_list(al_sym("var"), al_head(n1))
    ),
    nullptr,
    nullptr,
    al_tail(n1)
  );
  const auto s7 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(al_head(join), al_list(xa_air_v_op_arg1(sb_op)), src),
    s6
  );
  const auto s8 = xa_air_h2l_open_blk(fail, nullptr, al_list("cold"), s7);
  const auto ret = xa_air_h2l_emit_fresh("val", "call.rt", args, s8);
  const auto s9 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(al_head(join), al_list(al_head(ret)), src),
    al_tail(ret)
  );
  return xa_air_h2l_open_blk(al_head(join), al_list(al_list(dst, "val", nullptr)), nullptr, s9);
}

/// Lower a length read whose exact value a dominating fact proved (a `len == N` guard edge, or an
/// `h.vec.new` of `N` elements) as that fixnum constant: no header load at all. Alien vectors never change
/// length, so the fact holds for every later read of the same value.
[[nodiscard]] AlVal xa_air_h2l_emit_const_len(auto nlen, auto dst, auto st) {
  return xa_air_h2l_emit_dst(
    dst,
    "val",
    "h.const",
    al_list(al_list(al_sym("imm-i"), nlen)),
    nullptr,
    st
  );
}

/// Lower the length of a typed vector or map (`rt_b_len` on a known one, `rt_b_i64_vec_len`, `rt_b_f64_vec_len`) inline
/// as the element count at +3, the runtime's own formula. Unless `known`, the tag-5/subtag-`sub` check comes first and a
/// mismatch calls `rtn` (cold) for its result or error.
[[nodiscard]] AlVal xa_air_h2l_emit_tvec_len(auto x_op, auto sub, auto known, auto rtn, auto dst, auto st) {
  if (al_truthy(known)) {
    const auto lr = xa_air_h2l_emit_fresh(
      "i64",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "i64"), x_op, al_list(al_sym("imm-i"), int64_t{3})),
      st
    );
    const auto shr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(lr)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(lr)
    );
    return xa_air_h2l_emit_dst(
      dst,
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(shr))),
      al_list(al_list("tag0", true)),
      al_tail(shr)
    );
  } else {
    const auto src = xa_air_h2l_st_src(st);
    const auto brs = xa_air_h2l_fresh_blk(st);
    const auto sblk = al_head(brs);
    const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
    const auto jblk = al_head(brj);
    const auto st1 = xa_air_h2l_emit_subtag_guard(x_op, sub, sblk, src, al_tail(brj));
    const auto lr = xa_air_h2l_emit_fresh(
      "i64",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "i64"), x_op, al_list(al_sym("imm-i"), int64_t{3})),
      st1
    );
    const auto shr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(lr)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(lr)
    );
    const auto fwr = xa_air_h2l_emit_fresh_attrs(
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(shr))),
      al_list(al_list("tag0", true)),
      al_tail(shr)
    );
    const auto st2 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(fwr)), src),
      al_tail(fwr)
    );
    const auto st3 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st2);
    const auto svr = xa_air_h2l_emit_fresh(
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), rtn), x_op),
      st3
    );
    const auto st4 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(svr)), src),
      al_tail(svr)
    );
    return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st4);
  }
}

/// True when argument `j` of an instruction is known to have `kind`: its `kJ` attribute value `ak`, or the kind map
/// entry of the operand before or after substitution.
[[nodiscard]] AlVal xa_air_h2l_arg_kind_p(auto j, auto ak, auto orig_args, auto args, auto kmap, auto kind) {
  return al_or(
    al_equal(ak, kind),
    [&]() -> AlVal {
      return al_or(
        al_and(
          (j < xa_list_len(orig_args)),
          [&]() -> AlVal {
            return xa_air_h2l_op_is_kind_p(al_nth(j, orig_args), kmap, kind);
          }
        ),
        [&]() -> AlVal {
          return al_and(
            (j < xa_list_len(args)),
            [&]() -> AlVal {
              return xa_air_h2l_op_is_kind_p(al_nth(j, args), kmap, kind);
            }
          );
        }
      );
    }
  );
}

/// Header subtag of a typed vector or map kind whose length `rt_b_len` reads at +3, else nil.
[[nodiscard]] AlVal xa_air_h2l_tlen_subtag(auto k) {
  if (al_equal(k, "i64-vec")) {
    return int64_t{136};
  } else if (al_equal(k, "f64-vec")) {
    return int64_t{56};
  } else if (al_equal(k, "f32-vec")) {
    return int64_t{88};
  } else if (al_equal(k, "i32-vec")) {
    return int64_t{184};
  } else if (al_equal(k, "u8-vec")) {
    return int64_t{248};
  } else if (al_equal(k, "map")) {
    return int64_t{168};
  } else {
    return nullptr;
  }
}

/// Proven typed vector or map kind (`xa-air-h2l-tlen-subtag`) of argument `j`, else nil.
[[nodiscard]] AlVal xa_air_h2l_arg_tlen_kind(auto j, auto ak, auto orig_args, auto args, auto kmap) {
  const auto oa = al_if((j < xa_list_len(orig_args)), [&]() { return al_nth(j, orig_args); }, [&]() { return nullptr; });
  const auto a = al_if((j < xa_list_len(args)), [&]() { return al_nth(j, args); }, [&]() { return nullptr; });
  const auto ko = al_if(((!al_is_null(oa)) && al_eq(xa_air_v_op_tag(oa), al_sym("var"))), [&]() { return xa_sb_get_val(xa_air_v_op_arg1(oa), kmap); }, [&]() { return nullptr; });
  const auto ka = al_if(((!al_is_null(a)) && al_eq(xa_air_v_op_tag(a), al_sym("var"))), [&]() { return xa_sb_get_val(xa_air_v_op_arg1(a), kmap); }, [&]() { return nullptr; });
  if (!al_is_null(xa_air_h2l_tlen_subtag(ak))) {
    return ak;
  } else if (!al_is_null(xa_air_h2l_tlen_subtag(ko))) {
    return ko;
  } else if (!al_is_null(xa_air_h2l_tlen_subtag(ka))) {
    return ka;
  } else {
    return nullptr;
  }
}

/// Lower `(nth k lst)` for a constant 0 <= k <= 3 inline: k pair-guarded cdr steps then a pair-guarded car, any
/// non-pair yielding nil, exactly rt_b_nth's walk for a non-negative fixnum index; no allocation or call.
[[nodiscard]] AlVal xa_air_h2l_emit_nth(auto k, auto lst_op, auto dst, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto brn = xa_air_h2l_fresh_blk(st);
  const auto nblk = al_head(brn);
  const auto brj = xa_air_h2l_fresh_blk(al_tail(brn));
  const auto jblk = al_head(brj);
  const auto r = xa_air_h2l_nth_steps(k, lst_op, nblk, src, al_tail(brj));
  const auto lr = xa_air_h2l_emit_fresh(
    "val",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_head(r),
      al_list(al_sym("imm-i"), int64_t{7})
    ),
    al_tail(r)
  );
  const auto st1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(lr)), src), al_tail(lr));
  const auto st2 = xa_air_h2l_open_blk(nblk, nullptr, nullptr, st1);
  const auto rnr = xa_air_h2l_emit_fresh("val", "h.const", al_list(al_list(al_sym("imm-nil"))), st2);
  [[maybe_unused]] const auto _x_th_1 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(jblk, al_list(al_head(rnr)), src),
    al_tail(rnr)
  );
  return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, _x_th_1);
}

/// Emit the pair guard on `cur-op` (a non-pair jumps to `nblk`) and, while `k` > 0, a cdr step; returns the operand
/// known to be a pair, with the state positioned after its guard.
[[nodiscard]] AlVal xa_air_h2l_nth_steps(auto k, auto cur_op, auto nblk, auto src, auto st) {
  const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(cur_op), st);
  const auto tgr = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
    al_tail(wr)
  );
  const auto ipr = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(tgr)), al_list(al_sym("imm-i"), int64_t{1})),
    al_tail(tgr)
  );
  const auto brp = xa_air_h2l_fresh_blk(al_tail(ipr));
  const auto st1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(brp);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(ipr), al_head(brp), nullptr, nblk, nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(brp), nullptr, nullptr, _x_th_2);
  }();
  if (k == int64_t{0}) {
    return al_cons(cur_op, st1);
  } else {
    const auto dr = xa_air_h2l_emit_fresh(
      "val",
      "l.load",
      al_list(
        al_list(al_sym("imm-type"), "val"),
        cur_op,
        al_list(al_sym("imm-i"), int64_t{15})
      ),
      st1
    );
    return xa_air_h2l_nth_steps(
      al_fx_sub(k, int64_t{1}),
      al_list(al_sym("var"), al_head(dr)),
      nblk,
      src,
      al_tail(dr)
    );
  }
}

/// Inline vec.new / vec.len / vec.ref / str.len / str.byte
/// Emit sequential `l.store` instructions writing vector element operands at byte offsets `16 + 8*i`.
[[nodiscard]] AlVal xa_air_h2l_store_vec_elems(auto p, auto elems, auto idx, auto st) {
  if (al_is_null(elems)) {
    return st;
  } else {
    const auto st1 = xa_air_h2l_emit(
      nullptr,
      "l.store",
      al_list(
        al_list(al_sym("imm-type"), "val"),
        al_list(al_sym("var"), p),
        al_list(al_sym("imm-i"), al_fx_add(int64_t{16}, al_fx_mul(idx, int64_t{8}))),
        al_head(elems)
      ),
      nullptr,
      st
    );
    return xa_air_h2l_store_vec_elems(p, al_tail(elems), al_fx_add(idx, int64_t{1}), st1);
  }
}

/// Lower small `h.vec.new` (<= 12 elems) inline via `l.alloc` (subtag 104), length store at offset 8,
/// element stores, and tag 5.
[[nodiscard]] AlVal xa_air_h2l_emit_vec_new(auto args, auto dst, auto facts, auto attrs, auto st) {
  const auto n = xa_list_len(args);
  const auto totb = al_fx_add(int64_t{16}, al_fx_mul(n, int64_t{8}));
  const auto hdr = al_fx_add(al_fx_mul(totb, int64_t{256}), int64_t{104});
  const auto pr = xa_air_h2l_emit_fresh(
    "ptr",
    "l.alloc",
    al_list(al_list(al_sym("imm-i"), totb), al_list(al_sym("imm-i"), hdr)),
    st
  );
  const auto p = al_head(pr);
  [[maybe_unused]] const auto _x_th_1 = xa_air_h2l_emit(
    nullptr,
    "l.store",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), p),
      al_list(al_sym("imm-i"), int64_t{8}),
      al_list(al_sym("imm-i"), n)
    ),
    nullptr,
    al_tail(pr)
  );
  [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_store_vec_elems(p, args, int64_t{0}, _x_th_1);
  return xa_air_h2l_emit_facts(
    al_list(al_list(dst, "val")),
    "l.tag",
    al_list(al_list(al_sym("var"), p), al_list(al_sym("imm-i"), int64_t{5})),
    facts,
    attrs,
    _x_th_2
  );
}

/// Lower `rt_b_numberp` inline as `(tag == 0 || tag == 6)` (fixnum or bigint, excluding f64) into a
/// boolean `val` via `l.select` so AIR-L jump-threading eliminates the select in branch positions.
[[nodiscard]] AlVal xa_air_h2l_emit_numberp(auto x_op, auto dst, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x_op), st);
  const auto tr = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
    al_tail(wr)
  );
  const auto tg = al_head(tr);
  const auto f0r = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), tg), al_list(al_sym("imm-i"), int64_t{0})),
    al_tail(tr)
  );
  const auto is0 = al_head(f0r);
  const auto br6 = xa_air_h2l_fresh_blk(al_tail(f0r));
  const auto b6 = al_head(br6);
  const auto brj = xa_air_h2l_fresh_blk(al_tail(br6));
  const auto jblk = al_head(brj);
  const auto st1 = xa_air_h2l_close_blk(
    xa_air_h2l_br_term(is0, jblk, al_list(is0), b6, nullptr, src),
    al_tail(brj)
  );
  const auto st2 = xa_air_h2l_open_blk(b6, nullptr, nullptr, st1);
  const auto f6r = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), tg), al_list(al_sym("imm-i"), int64_t{6})),
    st2
  );
  const auto st3 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(jblk, al_list(al_head(f6r)), src),
    al_tail(f6r)
  );
  const auto vr = xa_air_h2l_fresh_val(st3);
  const auto rv = al_head(vr);
  const auto st4 = xa_air_h2l_open_blk(jblk, al_list(al_list(rv, "b1", nullptr)), nullptr, al_tail(vr));
  const auto tvr = xa_air_h2l_emit_fresh("val", "h.const", al_list(al_list(al_sym("imm-t"))), st4);
  const auto nvr = xa_air_h2l_emit_fresh(
    "val",
    "h.const",
    al_list(al_list(al_sym("imm-nil"))),
    al_tail(tvr)
  );
  return xa_air_h2l_emit_dst(
    dst,
    "val",
    "l.select",
    al_list(
      al_list(al_sym("var"), rv),
      al_list(al_sym("var"), al_head(tvr)),
      al_list(al_sym("var"), al_head(nvr))
    ),
    nullptr,
    al_tail(nvr)
  );
}

/// Lower `h.vec.len` inline for known `h.vec.new` (direct load), known `vec` (subtag 104 vs raw-struct
/// 120/152 with zero runtime fallback), or general values falling back to `rt_b_vec_len`. A raw struct's length is its
/// header size minus 8 (a multiple of 8, so already the tagged fixnum), but only the backend's `and -8` of an untagged
/// `l.fix.word` shows that to the MIR verifier (no `tag0`): kept in a callee-saved GC root across a call, a
/// `tag0`-trusted size fails R1 there (a newtype over a vector reaches these paths).
[[nodiscard]] AlVal xa_air_h2l_emit_vec_len(auto v_op, auto dst, auto known_vec_new, auto known_vec, auto st) {
  if (al_truthy(known_vec_new)) {
    const auto lr = xa_air_h2l_emit_fresh(
      "i64",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "i64"), v_op, al_list(al_sym("imm-i"), int64_t{3})),
      st
    );
    const auto shr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(lr)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(lr)
    );
    return xa_air_h2l_emit_dst(
      dst,
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(shr))),
      al_list(al_list("tag0", true)),
      al_tail(shr)
    );
  } else if (al_truthy(known_vec)) {
    const auto src = xa_air_h2l_st_src(st);
    const auto hr = xa_air_h2l_vs_hdr(v_op, st);
    const auto isr = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(hr)), al_list(al_sym("imm-i"), int64_t{104})),
      al_tail(hr)
    );
    const auto brf = xa_air_h2l_fresh_blk(al_tail(isr));
    const auto fblk = al_head(brf);
    const auto brrb = xa_air_h2l_fresh_blk(al_tail(brf));
    const auto rblk = al_head(brrb);
    const auto brj = xa_air_h2l_fresh_blk(al_tail(brrb));
    const auto jblk = al_head(brj);
    const auto st1 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(isr), fblk, nullptr, rblk, nullptr, src),
      al_tail(brj)
    );
    const auto st2 = xa_air_h2l_open_blk(fblk, nullptr, nullptr, st1);
    const auto lr = xa_air_h2l_emit_fresh(
      "i64",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "i64"), v_op, al_list(al_sym("imm-i"), int64_t{3})),
      st2
    );
    const auto shr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(lr)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(lr)
    );
    const auto fwr = xa_air_h2l_emit_fresh_attrs(
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(shr))),
      al_list(al_list("tag0", true)),
      al_tail(shr)
    );
    const auto st3 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(fwr)), src),
      al_tail(fwr)
    );
    const auto st4 = xa_air_h2l_open_blk(rblk, nullptr, al_list("cold"), st3);
    const auto hdrr = xa_air_h2l_emit_fresh(
      "i64",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "i64"), v_op, al_list(al_sym("imm-i"), int64_t{-5})),
      st4
    );
    const auto szr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shr",
      al_list(al_list(al_sym("var"), al_head(hdrr)), al_list(al_sym("imm-i"), int64_t{8})),
      al_tail(hdrr)
    );
    const auto sub8 = xa_air_h2l_emit_fresh(
      "i64",
      "l.sub",
      al_list(al_list(al_sym("var"), al_head(szr)), al_list(al_sym("imm-i"), int64_t{8})),
      al_tail(szr)
    );
    const auto fwr0 = xa_air_h2l_emit_fresh(
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(sub8))),
      al_tail(sub8)
    );
    const auto st5 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(fwr0)), src),
      al_tail(fwr0)
    );
    return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st5);
  } else {
    const auto src = xa_air_h2l_st_src(st);
    const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(v_op), st);
    const auto tgr = xa_air_h2l_emit_fresh(
      "i64",
      "l.and",
      al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
      al_tail(wr)
    );
    const auto i5r = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(tgr)), al_list(al_sym("imm-i"), int64_t{5})),
      al_tail(tgr)
    );
    const auto brh = xa_air_h2l_fresh_blk(al_tail(i5r));
    const auto hblk = al_head(brh);
    const auto brr = xa_air_h2l_fresh_blk(al_tail(brh));
    const auto rcblk = al_head(brr);
    const auto brr2 = xa_air_h2l_fresh_blk(al_tail(brr));
    const auto rc2blk = al_head(brr2);
    const auto brrb = xa_air_h2l_fresh_blk(al_tail(brr2));
    const auto rblk = al_head(brrb);
    const auto brf = xa_air_h2l_fresh_blk(al_tail(brrb));
    const auto fblk = al_head(brf);
    const auto brs = xa_air_h2l_fresh_blk(al_tail(brf));
    const auto sblk = al_head(brs);
    const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
    const auto jblk = al_head(brj);
    const auto st1 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(i5r), hblk, nullptr, sblk, nullptr, src),
      al_tail(brj)
    );
    const auto st2 = xa_air_h2l_open_blk(hblk, nullptr, nullptr, st1);
    const auto hdrr = xa_air_h2l_emit_fresh(
      "i64",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "i64"), v_op, al_list(al_sym("imm-i"), int64_t{-5})),
      st2
    );
    const auto subr = xa_air_h2l_emit_fresh(
      "i64",
      "l.and",
      al_list(al_list(al_sym("var"), al_head(hdrr)), al_list(al_sym("imm-i"), int64_t{248})),
      al_tail(hdrr)
    );
    const auto isr = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(subr)), al_list(al_sym("imm-i"), int64_t{104})),
      al_tail(subr)
    );
    const auto st2a = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(isr), fblk, nullptr, rcblk, nullptr, src),
      al_tail(isr)
    );
    const auto st2b = xa_air_h2l_open_blk(rcblk, nullptr, nullptr, st2a);
    const auto i120r = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(subr)), al_list(al_sym("imm-i"), int64_t{120})),
      st2b
    );
    const auto st2b2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(i120r), rblk, nullptr, rc2blk, nullptr, src),
      al_tail(i120r)
    );
    const auto st2b3 = xa_air_h2l_open_blk(rc2blk, nullptr, nullptr, st2b2);
    const auto i152r = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(subr)), al_list(al_sym("imm-i"), int64_t{152})),
      st2b3
    );
    const auto st2c = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(i152r), rblk, nullptr, sblk, nullptr, src),
      al_tail(i152r)
    );
    const auto st2d = xa_air_h2l_open_blk(rblk, nullptr, nullptr, st2c);
    const auto szr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shr",
      al_list(al_list(al_sym("var"), al_head(hdrr)), al_list(al_sym("imm-i"), int64_t{8})),
      st2d
    );
    const auto sub8 = xa_air_h2l_emit_fresh(
      "i64",
      "l.sub",
      al_list(al_list(al_sym("var"), al_head(szr)), al_list(al_sym("imm-i"), int64_t{8})),
      al_tail(szr)
    );
    const auto fwr0 = xa_air_h2l_emit_fresh(
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(sub8))),
      al_tail(sub8)
    );
    const auto st3 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(fwr0)), src),
      al_tail(fwr0)
    );
    const auto st4 = xa_air_h2l_open_blk(fblk, nullptr, nullptr, st3);
    const auto lr = xa_air_h2l_emit_fresh(
      "i64",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "i64"), v_op, al_list(al_sym("imm-i"), int64_t{3})),
      st4
    );
    const auto shr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(lr)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(lr)
    );
    const auto fwr = xa_air_h2l_emit_fresh_attrs(
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(shr))),
      al_list(al_list("tag0", true)),
      al_tail(shr)
    );
    const auto st5 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(fwr)), src),
      al_tail(fwr)
    );
    const auto st6 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st5);
    const auto svr = xa_air_h2l_emit_fresh(
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_b_vec_len"), v_op),
      st6
    );
    const auto st7 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(svr)), src),
      al_tail(svr)
    );
    return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st7);
  }
}

/// Re-box an unboxed `i64` index operand as a tagged fixnum `val` for slow-path runtime calls, clamping
/// overflowing indices out of bounds.
[[nodiscard]] AlVal xa_air_h2l_box_i64_idx(auto idx_op, auto st) {
  if (al_eq(xa_air_v_op_tag(idx_op), al_sym("imm-i"))) {
    const auto n = xa_air_v_op_arg1(idx_op);
    const auto sn = al_if((al_is_int(n) && (!al_is_f64(n)) && al_truthy(xa_air_l_fixnum_fits(n))), [&]() { return n; }, [&]() { return int64_t{1152921504606846975LL}; });
    const auto cr = xa_air_h2l_emit_fresh("val", "h.const", al_list(al_list(al_sym("imm-i"), sn)), st);
    return al_cons(al_list(al_sym("var"), al_head(cr)), al_tail(cr));
  } else {
    const auto shvr = xa_air_h2l_fresh_val(st);
    const auto ovvr = xa_air_h2l_fresh_val(al_tail(shvr));
    const auto st1 = xa_air_h2l_emit(
      al_list(al_list(al_head(shvr), "i64"), al_list(al_head(ovvr), "b1")),
      "l.mul.ovf",
      al_list(idx_op, al_list(al_sym("imm-i"), int64_t{8})),
      nullptr,
      al_tail(ovvr)
    );
    const auto selr = xa_air_h2l_emit_fresh(
      "i64",
      "l.select",
      al_list(
        al_list(al_sym("var"), al_head(ovvr)),
        al_list(al_sym("imm-i"), int64_t{9223372036854775800LL}),
        al_list(al_sym("var"), al_head(shvr))
      ),
      st1
    );
    const auto fwr = xa_air_h2l_emit_fresh_attrs(
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(selr))),
      al_list(al_list("tag0", true)),
      al_tail(selr)
    );
    return al_cons(al_list(al_sym("var"), al_head(fwr)), al_tail(fwr));
  }
}

/// True when `idx-op` is a proven non-negative fixnum (constant `>= 0` or `(range lo hi)` fact with `lo >= 0`),
/// so any OOB `vec-ref` on plain subtag-104 `vec` is always a fatal `bounds` trap with zero `rt_b_vec_ref` call.
// local
[[nodiscard]] AlVal xa_air_h2l_facts_nonneg_p(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "range") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_is_int(al_nth(int64_t{1}, al_head(fs))) &&
    (!(al_is_f64(al_nth(int64_t{1}, al_head(fs))))) &&
    (al_nth(int64_t{1}, al_head(fs)) >= int64_t{0})) {
    return true;
  } else {
    return xa_air_h2l_facts_nonneg_p(al_tail(fs));
  }
}

/// If `v-op` is defined by `(h.const (data NAME))` referencing a static subtag-104 `vec` literal in `data-map`,
/// returns `(cons vlen all-fix-p)`, else nil.
// local
[[nodiscard]] AlVal xa_air_h2l_const_vec_info(auto v_op, auto valtbl, auto blocks, auto st) {
  if (!(al_eq(xa_air_v_op_tag(v_op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ve = xa_air_v_val_entry(xa_air_v_op_arg1(v_op), valtbl);
    if (al_is_null(ve) || (!(al_equal(al_str(al_nth(int64_t{5}, ve)), "h.const")))) {
      return nullptr;
    } else {
      const auto ins = xa_air_v_inst_at(
        xa_air_blk_insts(al_vec_ref(blocks, al_nth(int64_t{3}, ve))),
        al_nth(int64_t{4}, ve)
      );
      const auto args = xa_air_inst_args(ins);
      if (!(al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-data")))) {
        return nullptr;
      } else {
        const auto dn = al_str(xa_air_v_op_arg1(al_head(args)));
        const auto dm = xa_air_h2l_st_dkmap(st);
        const auto vl = xa_sb_get_val(al_cat("$vl:", dn), dm);
        if (al_is_null(vl)) {
          return nullptr;
        } else {
          return al_cons(vl, (!(al_is_null(xa_sb_get_val(al_cat("$vf:", dn), dm)))));
        }
      }
    }
  }
}

/// True when `idx-op` is produced by `h.str.byte` (always a fixnum byte in `0..255`).
// local
[[nodiscard]] AlVal xa_air_h2l_str_byte_idx_p(auto idx_op, auto valtbl) {
  return al_and(
    al_eq(xa_air_v_op_tag(idx_op), al_sym("var")),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto ve = xa_air_v_val_entry(xa_air_v_op_arg1(idx_op), valtbl);
        return ((!al_is_null(ve)) && al_equal(al_str(al_nth(int64_t{5}, ve)), "h.str.byte"));
      }();
    }
  );
}

/// True when `idx-op` carries a proven non-negative range fact, is produced by `h.str.byte`, or is a non-negative const.
// local
[[nodiscard]] AlVal xa_air_h2l_idx_nonneg_p(auto idx_op, auto const_k, auto valtbl) {
  return al_or(
    (!al_is_null(const_k)),
    [&]() -> AlVal {
      return al_or(
        xa_air_h2l_str_byte_idx_p(idx_op, valtbl),
        [&]() -> AlVal {
          return al_and(
            al_eq(xa_air_v_op_tag(idx_op), al_sym("var")),
            [&]() -> AlVal {
              return xa_air_h2l_facts_nonneg_p(xa_air_v_val_facts(xa_air_v_op_arg1(idx_op), valtbl));
            }
          );
        }
      );
    }
  );
}

/// Lower `h.vec.ref` into inline tag/subtag/bounds checks and `l.load`/`l.loadx` (emitting a single `l.load`/`l.loadx`
/// with zero extra blocks when known plain subtag-104 vec + proven in-bounds index, skipping tag-5 checks when
/// `known-vec`, trapping `bounds` directly for proven non-negative OOB, and omitting cold `rt_b_vec_ref` when unreachable).
[[nodiscard]] AlVal xa_air_h2l_emit_vec_ref(auto v_op, auto idx_op, auto is_i64_idx, auto known_fix_idx, auto nonneg_idx, auto known_vec_new, auto known_vec, auto const_k, auto cvi_inb, auto cvi_fix, auto dst, auto st) {
  const auto inb = al_or(
    cvi_inb,
    [&]() -> AlVal {
      return al_and(
        ((!al_is_null(const_k)) || (!al_truthy(is_i64_idx))),
        [&]() -> AlVal {
          return xa_air_h2l_vs_inb_p(dst, st);
        }
      );
    }
  );
  const auto efacts = al_if(al_truthy(cvi_fix), [&]() { return al_list("fix"); }, [&]() { return nullptr; });
  if (al_truthy(known_vec_new) && al_truthy(inb) && (!al_is_null(const_k))) {
    return xa_air_h2l_emit_facts(
      al_list(al_list(dst, "val")),
      "l.load",
      al_list(
        al_list(al_sym("imm-type"), "val"),
        v_op,
        al_list(al_sym("imm-i"), (int64_t{11} + (int64_t{8} * const_k)))
      ),
      efacts,
      nullptr,
      st
    );
  } else if (al_truthy(known_vec_new) &&
    al_truthy(inb) &&
    (al_truthy(is_i64_idx) || al_truthy(known_fix_idx))) {
    const auto uir = [&]() -> AlVal {
      if (al_truthy(is_i64_idx)) {
        return al_cons(idx_op, st);
      } else {
        const auto wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(idx_op), st);
        return al_cons(al_list(al_sym("var"), al_head(wir)), al_tail(wir));
      }
    }();
    return xa_air_h2l_emit_facts(
      al_list(al_list(dst, "val")),
      "l.loadx",
      al_list(
        al_list(al_sym("imm-type"), "val"),
        v_op,
        al_head(uir),
        al_list(al_sym("imm-i"), (al_truthy(is_i64_idx) ? int64_t{8} : int64_t{1})),
        al_list(al_sym("imm-i"), int64_t{11})
      ),
      efacts,
      nullptr,
      al_tail(uir)
    );
  } else {
    const auto src = xa_air_h2l_st_src(st);
    const auto has_const_k = (!al_is_null(const_k));
    const auto idx_known = al_or(
      is_i64_idx,
      [&]() -> AlVal {
        return al_or(known_fix_idx, [&]() -> AlVal { return has_const_k; });
      }
    );
    const auto nn_trap = al_and(nonneg_idx, [&]() -> AlVal { return idx_known; });
    const auto no_sblk = al_or(
      al_and(known_vec_new, [&]() -> AlVal { return nn_trap; }),
      [&]() -> AlVal {
        return al_and(
          known_vec,
          [&]() -> AlVal {
            return al_and(has_const_k, [&]() -> AlVal { return (const_k == int64_t{0}); });
          }
        );
      }
    );
    const auto brf = xa_air_h2l_fresh_blk(st);
    const auto fblk = al_head(brf);
    const auto brs = al_if(al_truthy(no_sblk), [&]() { return al_cons(nullptr, al_tail(brf)); }, [&]() { return xa_air_h2l_fresh_blk(al_tail(brf)); });
    const auto sblk = al_head(brs);
    const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
    const auto jblk = al_head(brj);
    const auto st1 = al_tail(brj);
    const auto st4 = [&]() -> AlVal {
      if (al_truthy(known_vec_new)) {
        if (al_truthy(idx_known)) {
          return st1;
        } else {
          const auto brl = xa_air_h2l_fresh_blk(st1);
          const auto lblk = al_head(brl);
          const auto wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(idx_op), al_tail(brl));
          const auto itr = xa_air_h2l_emit_fresh(
            "i64",
            "l.and",
            al_list(al_list(al_sym("var"), al_head(wir)), al_list(al_sym("imm-i"), int64_t{7})),
            al_tail(wir)
          );
          const auto ifr = xa_air_h2l_emit_fresh(
            "b1",
            "l.eq",
            al_list(al_list(al_sym("var"), al_head(itr)), al_list(al_sym("imm-i"), int64_t{0})),
            al_tail(itr)
          );
          const auto s0 = xa_air_h2l_close_blk(
            xa_air_h2l_br_term(al_head(ifr), lblk, nullptr, sblk, nullptr, src),
            al_tail(ifr)
          );
          return xa_air_h2l_open_blk(lblk, nullptr, nullptr, s0);
        }
      } else if (al_truthy(known_vec)) {
        const auto brl = xa_air_h2l_fresh_blk(st1);
        const auto lblk = al_head(brl);
        const auto hr = xa_air_h2l_vs_hdr(v_op, al_tail(brl));
        const auto isr = xa_air_h2l_emit_fresh(
          "b1",
          "l.eq",
          al_list(al_list(al_sym("var"), al_head(hr)), al_list(al_sym("imm-i"), int64_t{104})),
          al_tail(hr)
        );
        const auto s2 = [&]() -> AlVal {
          if (al_truthy(has_const_k) && (const_k == int64_t{0})) {
            const auto br0 = xa_air_h2l_fresh_blk(al_tail(isr));
            const auto r0blk = al_head(br0);
            const auto s2a = xa_air_h2l_close_blk(
              xa_air_h2l_br_term(al_head(isr), lblk, nullptr, r0blk, nullptr, src),
              al_tail(br0)
            );
            const auto s2d = xa_air_h2l_open_blk(r0blk, nullptr, al_list("cold"), s2a);
            const auto er0 = xa_air_h2l_emit_fresh(
              "val",
              "l.load",
              al_list(al_list(al_sym("imm-type"), "val"), v_op, al_list(al_sym("imm-i"), int64_t{3})),
              s2d
            );
            return xa_air_h2l_close_blk(
              xa_air_h2l_jump_term(jblk, al_list(al_head(er0)), src),
              al_tail(er0)
            );
          } else if (al_truthy(idx_known)) {
            return xa_air_h2l_close_blk(
              xa_air_h2l_br_term(al_head(isr), lblk, nullptr, sblk, nullptr, src),
              al_tail(isr)
            );
          } else {
            const auto brix = xa_air_h2l_fresh_blk(al_tail(isr));
            const auto ixblk = al_head(brix);
            const auto s2a = xa_air_h2l_close_blk(
              xa_air_h2l_br_term(al_head(isr), ixblk, nullptr, sblk, nullptr, src),
              al_tail(brix)
            );
            const auto s2b = xa_air_h2l_open_blk(ixblk, nullptr, nullptr, s2a);
            const auto wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(idx_op), s2b);
            const auto itr = xa_air_h2l_emit_fresh(
              "i64",
              "l.and",
              al_list(al_list(al_sym("var"), al_head(wir)), al_list(al_sym("imm-i"), int64_t{7})),
              al_tail(wir)
            );
            const auto ifr = xa_air_h2l_emit_fresh(
              "b1",
              "l.eq",
              al_list(al_list(al_sym("var"), al_head(itr)), al_list(al_sym("imm-i"), int64_t{0})),
              al_tail(itr)
            );
            return xa_air_h2l_close_blk(
              xa_air_h2l_br_term(al_head(ifr), lblk, nullptr, sblk, nullptr, src),
              al_tail(ifr)
            );
          }
        }();
        return xa_air_h2l_open_blk(lblk, nullptr, nullptr, s2);
      } else {
        const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(v_op), st1);
        const auto tgr = xa_air_h2l_emit_fresh(
          "i64",
          "l.and",
          al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
          al_tail(wr)
        );
        const auto i5r = xa_air_h2l_emit_fresh(
          "b1",
          "l.eq",
          al_list(al_list(al_sym("var"), al_head(tgr)), al_list(al_sym("imm-i"), int64_t{5})),
          al_tail(tgr)
        );
        const auto brh = xa_air_h2l_fresh_blk(al_tail(i5r));
        const auto hblk = al_head(brh);
        const auto brl = xa_air_h2l_fresh_blk(al_tail(brh));
        const auto lblk = al_head(brl);
        const auto s0 = xa_air_h2l_close_blk(
          xa_air_h2l_br_term(al_head(i5r), hblk, nullptr, sblk, nullptr, src),
          al_tail(brl)
        );
        const auto s1 = xa_air_h2l_open_blk(hblk, nullptr, nullptr, s0);
        const auto hdrr = xa_air_h2l_emit_fresh(
          "i64",
          "l.load",
          al_list(al_list(al_sym("imm-type"), "i64"), v_op, al_list(al_sym("imm-i"), int64_t{-5})),
          s1
        );
        const auto subr = xa_air_h2l_emit_fresh(
          "i64",
          "l.and",
          al_list(al_list(al_sym("var"), al_head(hdrr)), al_list(al_sym("imm-i"), int64_t{248})),
          al_tail(hdrr)
        );
        const auto isr = xa_air_h2l_emit_fresh(
          "b1",
          "l.eq",
          al_list(al_list(al_sym("var"), al_head(subr)), al_list(al_sym("imm-i"), int64_t{104})),
          al_tail(subr)
        );
        const auto s2 = [&]() -> AlVal {
          if (al_truthy(has_const_k) && (const_k == int64_t{0})) {
            const auto brr = xa_air_h2l_fresh_blk(al_tail(isr));
            const auto rchk_blk = al_head(brr);
            const auto brr2 = xa_air_h2l_fresh_blk(al_tail(brr));
            const auto rchk2_blk = al_head(brr2);
            const auto br0 = xa_air_h2l_fresh_blk(al_tail(brr2));
            const auto r0blk = al_head(br0);
            const auto s2a = xa_air_h2l_close_blk(
              xa_air_h2l_br_term(al_head(isr), lblk, nullptr, rchk_blk, nullptr, src),
              al_tail(br0)
            );
            const auto s2b = xa_air_h2l_open_blk(rchk_blk, nullptr, nullptr, s2a);
            const auto i120r = xa_air_h2l_emit_fresh(
              "b1",
              "l.eq",
              al_list(al_list(al_sym("var"), al_head(subr)), al_list(al_sym("imm-i"), int64_t{120})),
              s2b
            );
            const auto s2b2 = xa_air_h2l_close_blk(
              xa_air_h2l_br_term(al_head(i120r), r0blk, nullptr, rchk2_blk, nullptr, src),
              al_tail(i120r)
            );
            const auto s2b3 = xa_air_h2l_open_blk(rchk2_blk, nullptr, nullptr, s2b2);
            const auto i152r = xa_air_h2l_emit_fresh(
              "b1",
              "l.eq",
              al_list(al_list(al_sym("var"), al_head(subr)), al_list(al_sym("imm-i"), int64_t{152})),
              s2b3
            );
            const auto s2c = xa_air_h2l_close_blk(
              xa_air_h2l_br_term(al_head(i152r), r0blk, nullptr, sblk, nullptr, src),
              al_tail(i152r)
            );
            const auto s2d = xa_air_h2l_open_blk(r0blk, nullptr, nullptr, s2c);
            const auto er0 = xa_air_h2l_emit_fresh(
              "val",
              "l.load",
              al_list(al_list(al_sym("imm-type"), "val"), v_op, al_list(al_sym("imm-i"), int64_t{3})),
              s2d
            );
            return xa_air_h2l_close_blk(
              xa_air_h2l_jump_term(jblk, al_list(al_head(er0)), src),
              al_tail(er0)
            );
          } else if (al_truthy(idx_known)) {
            return xa_air_h2l_close_blk(
              xa_air_h2l_br_term(al_head(isr), lblk, nullptr, sblk, nullptr, src),
              al_tail(isr)
            );
          } else {
            const auto brix = xa_air_h2l_fresh_blk(al_tail(isr));
            const auto ixblk = al_head(brix);
            const auto s2a = xa_air_h2l_close_blk(
              xa_air_h2l_br_term(al_head(isr), ixblk, nullptr, sblk, nullptr, src),
              al_tail(brix)
            );
            const auto s2b = xa_air_h2l_open_blk(ixblk, nullptr, nullptr, s2a);
            const auto wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(idx_op), s2b);
            const auto itr = xa_air_h2l_emit_fresh(
              "i64",
              "l.and",
              al_list(al_list(al_sym("var"), al_head(wir)), al_list(al_sym("imm-i"), int64_t{7})),
              al_tail(wir)
            );
            const auto ifr = xa_air_h2l_emit_fresh(
              "b1",
              "l.eq",
              al_list(al_list(al_sym("var"), al_head(itr)), al_list(al_sym("imm-i"), int64_t{0})),
              al_tail(itr)
            );
            return xa_air_h2l_close_blk(
              xa_air_h2l_br_term(al_head(ifr), lblk, nullptr, sblk, nullptr, src),
              al_tail(ifr)
            );
          }
        }();
        return xa_air_h2l_open_blk(lblk, nullptr, nullptr, s2);
      }
    }();
    const auto uir = [&]() -> AlVal {
      if (al_truthy(has_const_k)) {
        return al_cons(al_list(al_sym("imm-i"), const_k), st4);
      } else if (al_truthy(is_i64_idx)) {
        return al_cons(idx_op, st4);
      } else {
        const auto wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(idx_op), st4);
        return al_cons(al_list(al_sym("var"), al_head(wir)), al_tail(wir));
      }
    }();
    const auto ui_op = al_head(uir);
    const auto bits_p = (!(al_truthy(has_const_k) || al_truthy(is_i64_idx)));
    const auto st6 = [&]() -> AlVal {
      if (al_truthy(inb)) {
        return al_tail(uir);
      } else {
        const auto lr0 = xa_air_h2l_emit_fresh(
          "i64",
          "l.load",
          al_list(al_list(al_sym("imm-type"), "i64"), v_op, al_list(al_sym("imm-i"), int64_t{3})),
          al_tail(uir)
        );
        const auto lr = [&]() -> AlVal {
          if (al_truthy(bits_p)) {
            return xa_air_h2l_emit_fresh(
              "i64",
              "l.shl",
              al_list(al_list(al_sym("var"), al_head(lr0)), al_list(al_sym("imm-i"), int64_t{3})),
              al_tail(lr0)
            );
          } else {
            return lr0;
          }
        }();
        const auto bndr = xa_air_h2l_emit_fresh(
          "b1",
          "l.ult",
          al_list(ui_op, al_list(al_sym("var"), al_head(lr))),
          al_tail(lr)
        );
        const auto st5 = [&]() -> AlVal {
          if (al_truthy(nn_trap)) {
            const auto brt = xa_air_h2l_ensure_type_trap_blk("bounds", src, al_tail(bndr));
            const auto tblk = al_head(brt);
            [[maybe_unused]] const auto _x_th_1 = xa_air_h2l_close_blk(
              xa_air_h2l_br_term(al_head(bndr), fblk, nullptr, tblk, nullptr, src),
              al_tail(brt)
            );
            return xa_air_h2l_finish_local_trap_blk("bounds", tblk, src, _x_th_1);
          } else {
            return xa_air_h2l_close_blk(
              xa_air_h2l_br_term(al_head(bndr), fblk, nullptr, sblk, nullptr, src),
              al_tail(bndr)
            );
          }
        }();
        return xa_air_h2l_open_blk(fblk, nullptr, nullptr, st5);
      }
    }();
    const auto er = [&]() -> AlVal {
      if (al_truthy(has_const_k)) {
        return xa_air_h2l_emit_fresh(
          "val",
          "l.load",
          al_list(
            al_list(al_sym("imm-type"), "val"),
            v_op,
            al_list(al_sym("imm-i"), (int64_t{11} + (int64_t{8} * const_k)))
          ),
          st6
        );
      } else {
        return xa_air_h2l_emit_fresh(
          "val",
          "l.loadx",
          al_list(
            al_list(al_sym("imm-type"), "val"),
            v_op,
            ui_op,
            al_list(al_sym("imm-i"), (al_truthy(bits_p) ? int64_t{1} : int64_t{8})),
            al_list(al_sym("imm-i"), int64_t{11})
          ),
          st6
        );
      }
    }();
    const auto st7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(er)), src), al_tail(er));
    const auto st9 = [&]() -> AlVal {
      if (al_truthy(no_sblk)) {
        return st7;
      } else {
        const auto st8 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st7);
        const auto boxr = al_if(al_truthy(is_i64_idx), [&]() { return xa_air_h2l_box_i64_idx(idx_op, st8); }, [&]() { return al_cons(idx_op, st8); });
        const auto svr = xa_air_h2l_emit_fresh(
          "val",
          "call.rt",
          al_list(al_list(al_sym("imm-sym"), "rt_b_vec_ref"), v_op, al_head(boxr)),
          al_tail(boxr)
        );
        return xa_air_h2l_close_blk(
          xa_air_h2l_jump_term(jblk, al_list(al_head(svr)), src),
          al_tail(svr)
        );
      }
    }();
    return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", efacts)), nullptr, st9);
  }
}

/// Lower `h.str.len` into a direct offset-6 length load shifted to fixnum when known-string, or tag-2
/// check with cold `rt_b_string_length` fallback.
[[nodiscard]] AlVal xa_air_h2l_emit_str_len(auto s_op, auto dst, auto known_str, auto st) {
  if (al_truthy(known_str)) {
    const auto lr = xa_air_h2l_emit_fresh(
      "i64",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "i64"), s_op, al_list(al_sym("imm-i"), int64_t{6})),
      st
    );
    const auto shr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(lr)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(lr)
    );
    return xa_air_h2l_emit_dst(
      dst,
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(shr))),
      al_list(al_list("tag0", true)),
      al_tail(shr)
    );
  } else {
    const auto src = xa_air_h2l_st_src(st);
    const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(s_op), st);
    const auto tgr = xa_air_h2l_emit_fresh(
      "i64",
      "l.and",
      al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
      al_tail(wr)
    );
    const auto i2r = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(tgr)), al_list(al_sym("imm-i"), int64_t{2})),
      al_tail(tgr)
    );
    const auto brf = xa_air_h2l_fresh_blk(al_tail(i2r));
    const auto fblk = al_head(brf);
    const auto brs = xa_air_h2l_fresh_blk(al_tail(brf));
    const auto sblk = al_head(brs);
    const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
    const auto jblk = al_head(brj);
    const auto st1 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(i2r), fblk, nullptr, sblk, nullptr, src),
      al_tail(brj)
    );
    const auto st2 = xa_air_h2l_open_blk(fblk, nullptr, nullptr, st1);
    const auto lr = xa_air_h2l_emit_fresh(
      "i64",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "i64"), s_op, al_list(al_sym("imm-i"), int64_t{6})),
      st2
    );
    const auto shr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(lr)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(lr)
    );
    const auto fwr = xa_air_h2l_emit_fresh_attrs(
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(shr))),
      al_list(al_list("tag0", true)),
      al_tail(shr)
    );
    const auto st3 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(fwr)), src),
      al_tail(fwr)
    );
    const auto st4 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st3);
    const auto svr = xa_air_h2l_emit_fresh(
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_b_string_length"), s_op),
      st4
    );
    const auto st5 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(svr)), src),
      al_tail(svr)
    );
    return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st5);
  }
}

/// Inline a checked byte read, preserving char-code-at as the cold fallback.
[[nodiscard]] AlVal xa_air_h2l_emit_str_byte(auto s_op, auto idx_op, auto is_i64_idx, auto known_str, auto known_fix_idx, auto const_k, auto dst, auto st) {
  return xa_air_h2l_emit_str_word(
    s_op,
    idx_op,
    is_i64_idx,
    known_str,
    known_fix_idx,
    const_k,
    "i8",
    "rt_b_char_code_at",
    dst,
    st
  );
}

/// Tagged bits of an `h.const` fixnum or nil operand, or nil: `equal` against such a value is word identity, since
/// rt_equal_bool treats equal words as equal for these kinds and differing words (any tag) as unequal.
[[nodiscard]] AlVal xa_air_h2l_eqv_imm_bits(auto opnd, auto valtbl, auto blocks) {
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto c = xa_air_h2l_const_fixnum(opnd, valtbl, blocks);
    if (al_is_pair(c)) {
      return (al_tail(c) * int64_t{8});
    } else {
      const auto ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl);
      if (al_is_null(ve) ||
        (!(al_equal(al_str(al_nth(int64_t{5}, ve)), "h.const"))) ||
        (!(al_is_int(al_nth(int64_t{3}, ve)))) ||
        (!(al_is_int(al_nth(int64_t{4}, ve)))) ||
        (al_nth(int64_t{3}, ve) < int64_t{0}) ||
        (al_nth(int64_t{4}, ve) < int64_t{0})) {
        return nullptr;
      } else {
        const auto iargs = xa_air_inst_args(
          xa_air_v_inst_at(
            xa_air_blk_insts(xa_air_v_blk_at(blocks, al_nth(int64_t{3}, ve))),
            al_nth(int64_t{4}, ve)
          )
        );
        if (al_is_pair(iargs) && al_eq(xa_air_v_op_tag(al_head(iargs)), al_sym("imm-nil"))) {
          return int64_t{7};
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// The payload of a short ASCII string constant operand (a var defined by `h.const` of string data kept in the
/// data-kind map, see xa-air-h2l-build-data-kinds), or nil.
[[nodiscard]] AlVal xa_air_h2l_short_str_const(auto opnd, auto valtbl, auto blocks, auto dkmap) {
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl);
    if (al_is_null(ve) ||
      (!(al_equal(al_str(al_nth(int64_t{5}, ve)), "h.const"))) ||
      (!(al_is_int(al_nth(int64_t{3}, ve)))) ||
      (!(al_is_int(al_nth(int64_t{4}, ve)))) ||
      (al_nth(int64_t{3}, ve) < int64_t{0}) ||
      (al_nth(int64_t{4}, ve) < int64_t{0})) {
      return nullptr;
    } else {
      const auto inst = xa_air_v_inst_at(
        xa_air_blk_insts(xa_air_v_blk_at(blocks, al_nth(int64_t{3}, ve))),
        al_nth(int64_t{4}, ve)
      );
      const auto iargs = xa_air_inst_args(inst);
      const auto s = al_if((al_is_pair(iargs) && al_eq(xa_air_v_op_tag(al_head(iargs)), al_sym("imm-data"))), [&]() { return xa_sb_get_val(al_cat("$s:", al_str(xa_air_v_op_arg1(al_head(iargs)))), dkmap); }, [&]() { return nullptr; });
      if (al_is_str(s) && al_truthy(xa_air_h2l_ascii_p(s, int64_t{0}, al_len(s)))) {
        return s;
      } else {
        return nullptr;
      }
    }
  }
}

/// True when every byte of `s` from index `i` is 7-bit ASCII.
[[nodiscard]] AlVal xa_air_h2l_ascii_p(auto s, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_at(s, i) >= int64_t{128}) {
    return nullptr;
  } else {
    return xa_air_h2l_ascii_p(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Little-endian word of the bytes of `s` from `off` (at most 8, fewer at the end; `mul` = 256^k); ASCII keeps it
/// below 2^63.
[[nodiscard]] AlVal xa_air_h2l_str_word(auto s, auto off, auto k, auto n, auto mul, auto acc) {
  if ((k >= int64_t{8}) || (al_fx_add(off, k) >= n)) {
    return acc;
  } else {
    return xa_air_h2l_str_word(
      s,
      off,
      al_fx_add(k, int64_t{1}),
      n,
      (mul * int64_t{256}),
      (acc + (al_at(s, al_fx_add(off, k)) * mul))
    );
  }
}

/// Lower `(equal x "lit")` (short ASCII literal) inline as rt_equal_bool's string case: tag 2, equal length, equal data
/// words (last one masked); each failing check passes its false condition to the join. No allocation or call.
[[nodiscard]] AlVal xa_air_h2l_emit_equal_str(auto x_op, auto s, auto dst, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto brj = xa_air_h2l_fresh_blk(st);
  const auto jblk = al_head(brj);
  const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x_op), al_tail(brj));
  const auto tr = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
    al_tail(wr)
  );
  const auto cr = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(tr)), al_list(al_sym("imm-i"), int64_t{2})),
    al_tail(tr)
  );
  const auto brl = xa_air_h2l_fresh_blk(al_tail(cr));
  const auto st1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(brl);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(cr), al_head(brl), nullptr, jblk, al_list(al_head(cr)), src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(brl), nullptr, nullptr, _x_th_2);
  }();
  const auto lr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), x_op, al_list(al_sym("imm-i"), int64_t{6})),
    st1
  );
  const auto n = al_len(s);
  const auto er = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(lr)), al_list(al_sym("imm-i"), n)),
    al_tail(lr)
  );
  const auto st2 = xa_air_h2l_equal_str_words(x_op, s, int64_t{0}, n, al_head(er), jblk, src, al_tail(er));
  return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "b1", nullptr)), nullptr, st2);
}

/// Emit the word compares of xa-air-h2l-emit-equal-str from byte `off`; `cv` is the previous check's condition.
[[nodiscard]] AlVal xa_air_h2l_equal_str_words(auto x_op, auto s, auto off, auto n, auto cv, auto jblk, auto src, auto st) {
  if (off >= n) {
    return xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(cv), src), st);
  } else {
    const auto brw = xa_air_h2l_fresh_blk(st);
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_tail(brw);
      [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(cv, al_head(brw), nullptr, jblk, al_list(cv), src),
        _x_th_1
      );
      return xa_air_h2l_open_blk(al_head(brw), nullptr, nullptr, _x_th_2);
    }();
    const auto rem = al_fx_sub(n, off);
    const auto wr = xa_air_h2l_emit_fresh(
      "i64",
      "l.load",
      al_list(
        al_list(al_sym("imm-type"), "i64"),
        x_op,
        al_list(al_sym("imm-i"), al_fx_add(int64_t{14}, off))
      ),
      st1
    );
    const auto mr = [&]() -> AlVal {
      if (rem >= int64_t{8}) {
        return wr;
      } else {
        return xa_air_h2l_emit_fresh(
          "i64",
          "l.and",
          al_list(
            al_list(al_sym("var"), al_head(wr)),
            al_list(
              al_sym("imm-i"),
              al_fx_sub(al_shl(int64_t{1}, al_fx_mul(int64_t{8}, rem)), int64_t{1})
            )
          ),
          al_tail(wr)
        );
      }
    }();
    const auto er = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(
        al_list(al_sym("var"), al_head(mr)),
        al_list(
          al_sym("imm-i"),
          xa_air_h2l_str_word(s, off, int64_t{0}, n, int64_t{1}, int64_t{0})
        )
      ),
      al_tail(mr)
    );
    return xa_air_h2l_equal_str_words(
      x_op,
      s,
      al_fx_add(off, int64_t{8}),
      n,
      al_head(er),
      jblk,
      src,
      al_tail(er)
    );
  }
}

/// Lower `bytes-skip-ws` inline for token boundaries (byte at idx > 32 -> idx; one space then > 32 -> idx + 1).
/// In sandbox mode 2 use the cold runtime call even at a token boundary; it accounts for fuel as well as scanning.
[[nodiscard]] AlVal xa_air_h2l_emit_skip_ws(auto s_op, auto i_op, auto known_str, auto known_fix, auto dst, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto i_nm = xa_air_v_op_arg1(i_op);
  const auto brs = xa_air_h2l_fresh_blk(st);
  const auto sblk = al_head(brs);
  const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
  const auto jblk = al_head(brj);
  const auto brf = xa_air_h2l_fresh_blk(al_tail(brj));
  const auto fblk = al_head(brf);
  const auto sbr = xa_air_h2l_emit_fresh(
    "i64",
    "l.tc.load",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("imm-sym"), "sandbox")),
    al_tail(brf)
  );
  const auto scr = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(sbr)), al_list(al_sym("imm-i"), int64_t{2})),
    al_tail(sbr)
  );
  const auto stf = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(scr);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(scr), sblk, nullptr, fblk, nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(fblk, nullptr, nullptr, _x_th_2);
  }();
  const auto st1 = [&]() -> AlVal {
    if (al_truthy(known_str)) {
      return stf;
    } else {
      const auto brn = xa_air_h2l_fresh_blk(stf);
      const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(s_op), al_tail(brn));
      const auto tr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
        al_tail(wr)
      );
      const auto cr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), al_head(tr)), al_list(al_sym("imm-i"), int64_t{2})),
        al_tail(tr)
      );
      [[maybe_unused]] const auto _x_th_1 = al_tail(cr);
      [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(al_head(cr), al_head(brn), nullptr, sblk, nullptr, src),
        _x_th_1
      );
      return xa_air_h2l_open_blk(al_head(brn), nullptr, nullptr, _x_th_2);
    }
  }();
  const auto wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(i_op), st1);
  const auto wi_op = al_list(al_sym("var"), al_head(wir));
  const auto st2 = [&]() -> AlVal {
    if (al_truthy(known_fix)) {
      return al_tail(wir);
    } else {
      const auto brn = xa_air_h2l_fresh_blk(al_tail(wir));
      const auto tr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        al_list(wi_op, al_list(al_sym("imm-i"), int64_t{7})),
        al_tail(brn)
      );
      const auto cr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), al_head(tr)), al_list(al_sym("imm-i"), int64_t{0})),
        al_tail(tr)
      );
      [[maybe_unused]] const auto _x_th_1 = al_tail(cr);
      [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(al_head(cr), al_head(brn), nullptr, sblk, nullptr, src),
        _x_th_1
      );
      return xa_air_h2l_open_blk(al_head(brn), nullptr, nullptr, _x_th_2);
    }
  }();
  const auto posr = xa_air_h2l_emit_fresh(
    "i64",
    "l.sar",
    al_list(wi_op, al_list(al_sym("imm-i"), int64_t{3})),
    st2
  );
  const auto pos_op = al_list(al_sym("var"), al_head(posr));
  const auto lenr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), s_op, al_list(al_sym("imm-i"), int64_t{6})),
    al_tail(posr)
  );
  const auto len_op = al_list(al_sym("var"), al_head(lenr));
  const auto in0r = xa_air_h2l_emit_fresh("b1", "l.ult", al_list(pos_op, len_op), al_tail(lenr));
  const auto br0 = xa_air_h2l_fresh_blk(al_tail(in0r));
  const auto b0blk = al_head(br0);
  const auto st3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(br0);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(in0r), b0blk, nullptr, sblk, nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(b0blk, nullptr, nullptr, _x_th_2);
  }();
  const auto c0r = xa_air_h2l_emit_fresh(
    "i8",
    "l.loadx",
    al_list(
      al_list(al_sym("imm-type"), "i8"),
      s_op,
      pos_op,
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{14})
    ),
    st3
  );
  const auto z0r = xa_air_h2l_emit_fresh(
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(c0r))),
    al_tail(c0r)
  );
  const auto z0_op = al_list(al_sym("var"), al_head(z0r));
  const auto g0r = xa_air_h2l_emit_fresh(
    "b1",
    "l.gt",
    al_list(z0_op, al_list(al_sym("imm-i"), int64_t{32})),
    al_tail(z0r)
  );
  const auto brsp = xa_air_h2l_fresh_blk(al_tail(g0r));
  const auto spblk = al_head(brsp);
  const auto st4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(brsp);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(g0r), jblk, al_list(i_nm), spblk, nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(spblk, nullptr, nullptr, _x_th_2);
  }();
  const auto e0r = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(z0_op, al_list(al_sym("imm-i"), int64_t{32})),
    st4
  );
  const auto brn1 = xa_air_h2l_fresh_blk(al_tail(e0r));
  const auto n1blk = al_head(brn1);
  const auto st5 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(brn1);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(e0r), n1blk, nullptr, sblk, nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(n1blk, nullptr, nullptr, _x_th_2);
  }();
  const auto p1r = xa_air_h2l_emit_fresh(
    "i64",
    "l.add",
    al_list(pos_op, al_list(al_sym("imm-i"), int64_t{1})),
    st5
  );
  const auto p1_op = al_list(al_sym("var"), al_head(p1r));
  const auto in1r = xa_air_h2l_emit_fresh("b1", "l.ult", al_list(p1_op, len_op), al_tail(p1r));
  const auto br1 = xa_air_h2l_fresh_blk(al_tail(in1r));
  const auto b1blk = al_head(br1);
  const auto st6 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(br1);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(in1r), b1blk, nullptr, sblk, nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(b1blk, nullptr, nullptr, _x_th_2);
  }();
  const auto c1r = xa_air_h2l_emit_fresh(
    "i8",
    "l.loadx",
    al_list(
      al_list(al_sym("imm-type"), "i8"),
      s_op,
      p1_op,
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{14})
    ),
    st6
  );
  const auto z1r = xa_air_h2l_emit_fresh(
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(c1r))),
    al_tail(c1r)
  );
  const auto g1r = xa_air_h2l_emit_fresh(
    "b1",
    "l.gt",
    al_list(al_list(al_sym("var"), al_head(z1r)), al_list(al_sym("imm-i"), int64_t{32})),
    al_tail(z1r)
  );
  const auto bra = xa_air_h2l_fresh_blk(al_tail(g1r));
  const auto ablk = al_head(bra);
  const auto st7 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(bra);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(g1r), ablk, nullptr, sblk, nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(ablk, nullptr, nullptr, _x_th_2);
  }();
  const auto w8r = xa_air_h2l_emit_fresh(
    "i64",
    "l.add",
    al_list(wi_op, al_list(al_sym("imm-i"), int64_t{8})),
    st7
  );
  const auto fwr = xa_air_h2l_emit_fresh_attrs(
    "val",
    "l.fix.word",
    al_list(al_list(al_sym("var"), al_head(w8r))),
    al_list(al_list("tag0", true)),
    al_tail(w8r)
  );
  const auto st8 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(jblk, al_list(al_head(fwr)), src),
    al_tail(fwr)
  );
  const auto st9 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st8);
  const auto svr = xa_air_h2l_emit_fresh(
    "val",
    "call.rt",
    al_list(al_list(al_sym("imm-sym"), "rt_b_bytes_skip_ws"), s_op, i_op),
    st9
  );
  const auto st10 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(jblk, al_list(al_head(svr)), src),
    al_tail(svr)
  );
  return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st10);
}

/// Inline empty-root fast path for h.map.get when map kind is known and key is statically known non-symbol.
[[nodiscard]] AlVal xa_air_h2l_emit_map_get_raw(auto m_op, auto k_op, auto dst, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto bre = xa_air_h2l_fresh_blk(st);
  const auto eblk = al_head(bre);
  const auto brs = xa_air_h2l_fresh_blk(al_tail(bre));
  const auto sblk = al_head(brs);
  const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
  const auto jblk = al_head(brj);
  const auto rootr = xa_air_h2l_emit_fresh(
    "val",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "val"), m_op, al_list(al_sym("imm-i"), int64_t{11})),
    al_tail(brj)
  );
  const auto rwr = xa_air_h2l_emit_fresh(
    "i64",
    "l.val.bits",
    al_list(al_list(al_sym("var"), al_head(rootr))),
    al_tail(rootr)
  );
  const auto ier = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(rwr)), al_list(al_sym("imm-i"), int64_t{7})),
    al_tail(rwr)
  );
  const auto st1 = xa_air_h2l_close_blk(
    xa_air_h2l_br_term(al_head(ier), eblk, nullptr, sblk, nullptr, src),
    al_tail(ier)
  );
  const auto st2 = xa_air_h2l_open_blk(eblk, nullptr, nullptr, st1);
  const auto nilr = xa_air_h2l_emit_fresh("val", "h.const", al_list(al_list(al_sym("imm-nil"))), st2);
  const auto st3 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(jblk, al_list(al_head(nilr)), src),
    al_tail(nilr)
  );
  const auto st4 = xa_air_h2l_open_blk(sblk, nullptr, nullptr, st3);
  const auto rvr = xa_air_h2l_emit_fresh(
    "val",
    "call.rt",
    al_list(al_list(al_sym("imm-sym"), "rt_b_map_get_raw"), m_op, k_op),
    st4
  );
  const auto st5 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(jblk, al_list(al_head(rvr)), src),
    al_tail(rvr)
  );
  return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st5);
}

/// Keyed splitmix64 hash of tagged immediate/fixnum key `k-op` matching `rt_w1d_mix_i64`: `(h-var . st)`.
// local
[[nodiscard]] AlVal xa_air_h2l_emit_fix_hash(auto k_op, auto st) {
  const auto kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(k_op), st);
  const auto sr = xa_air_h2l_emit_fresh(
    "i64",
    "call.rt",
    al_list(al_list(al_sym("imm-sym"), "rt_w1d_hash_seed")),
    al_tail(kwr)
  );
  const auto xr = xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(al_list(al_sym("var"), al_head(kwr)), al_list(al_sym("var"), al_head(sr))),
    al_tail(sr)
  );
  const auto x1 = xa_air_h2l_emit_fresh(
    "i64",
    "l.shr",
    al_list(al_list(al_sym("var"), al_head(xr)), al_list(al_sym("imm-i"), int64_t{30})),
    al_tail(xr)
  );
  const auto x2 = xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(al_list(al_sym("var"), al_head(xr)), al_list(al_sym("var"), al_head(x1))),
    al_tail(x1)
  );
  const auto yr = xa_air_h2l_emit_fresh(
    "i64",
    "l.mul",
    al_list(
      al_list(al_sym("var"), al_head(x2)),
      al_list(al_sym("imm-i"), int64_t{-4658895280553007687LL})
    ),
    al_tail(x2)
  );
  const auto y1 = xa_air_h2l_emit_fresh(
    "i64",
    "l.shr",
    al_list(al_list(al_sym("var"), al_head(yr)), al_list(al_sym("imm-i"), int64_t{27})),
    al_tail(yr)
  );
  const auto y2 = xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(al_list(al_sym("var"), al_head(yr)), al_list(al_sym("var"), al_head(y1))),
    al_tail(y1)
  );
  const auto zr = xa_air_h2l_emit_fresh(
    "i64",
    "l.mul",
    al_list(
      al_list(al_sym("var"), al_head(y2)),
      al_list(al_sym("imm-i"), int64_t{-7723592293110705685LL})
    ),
    al_tail(y2)
  );
  const auto z1 = xa_air_h2l_emit_fresh(
    "i64",
    "l.shr",
    al_list(al_list(al_sym("var"), al_head(zr)), al_list(al_sym("imm-i"), int64_t{31})),
    al_tail(zr)
  );
  return xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(al_list(al_sym("var"), al_head(zr)), al_list(al_sym("var"), al_head(z1))),
    al_tail(z1)
  );
}

/// 128-bit wymix step `(a * b) ^ umulh(a, b)` matching `rt_w1d_map_get_str`: `(h-var . st)`.
// local
[[nodiscard]] AlVal xa_air_h2l_emit_wymix(auto a_op, auto b_op, auto st) {
  const auto lo = xa_air_h2l_emit_fresh("i64", "l.mul", al_list(a_op, b_op), st);
  const auto hi = xa_air_h2l_emit_fresh("i64", "l.umulh", al_list(a_op, b_op), al_tail(lo));
  return xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(al_list(al_sym("var"), al_head(lo)), al_list(al_sym("var"), al_head(hi))),
    al_tail(hi)
  );
}

/// Keyed wymix hash of string key `k-op` of length `slen` in `0..16` (matching `rt_w1d_map_get_str`), opening a join
/// block carrying `(h-var i64)` and returning `(h-var . st)`.
// local
[[nodiscard]] AlVal xa_air_h2l_emit_str_hash16(auto k_op, auto slen, auto src, auto st) {
  const auto br8 = xa_air_h2l_fresh_blk(st);
  const auto brlt8 = xa_air_h2l_fresh_blk(al_tail(br8));
  const auto br4 = xa_air_h2l_fresh_blk(al_tail(brlt8));
  const auto brlt4 = xa_air_h2l_fresh_blk(al_tail(br4));
  const auto br1 = xa_air_h2l_fresh_blk(al_tail(brlt4));
  const auto br0 = xa_air_h2l_fresh_blk(al_tail(br1));
  const auto brhj = xa_air_h2l_fresh_blk(al_tail(br0));
  const auto hvr = xa_air_h2l_fresh_val(al_tail(brhj));
  const auto hj = al_head(brhj);
  const auto sdr = xa_air_h2l_emit_fresh(
    "i64",
    "call.rt",
    al_list(al_list(al_sym("imm-sym"), "rt_w1d_hash_seed")),
    al_tail(hvr)
  );
  const auto sd = al_list(al_sym("var"), al_head(sdr));
  const auto sx = xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(sd, al_list(al_sym("var"), slen)),
    al_tail(sdr)
  );
  const auto snr = xa_air_h2l_emit_fresh(
    "i64",
    "l.mul",
    al_list(
      al_list(al_sym("var"), al_head(sx)),
      al_list(al_sym("imm-i"), int64_t{-1800455987208640293LL})
    ),
    al_tail(sx)
  );
  const auto sn = al_list(al_sym("var"), al_head(snr));
  const auto c8 = xa_air_h2l_emit_fresh(
    "b1",
    "l.ge",
    al_list(al_list(al_sym("var"), slen), al_list(al_sym("imm-i"), int64_t{8})),
    al_tail(snr)
  );
  const auto s0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(c8);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(c8), al_head(br8), nullptr, al_head(brlt8), nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(br8), nullptr, nullptr, _x_th_2);
  }();
  const auto l8a = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), k_op, al_list(al_sym("imm-i"), int64_t{14})),
    s0
  );
  const auto a8 = xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(al_list(al_sym("var"), al_head(l8a)), sd),
    al_tail(l8a)
  );
  const auto l8b = xa_air_h2l_emit_fresh(
    "i64",
    "l.loadx",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      k_op,
      al_list(al_sym("var"), slen),
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{6})
    ),
    al_tail(a8)
  );
  const auto b8 = xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(al_list(al_sym("var"), al_head(l8b)), sn),
    al_tail(l8b)
  );
  const auto h8 = xa_air_h2l_emit_wymix(
    al_list(al_sym("var"), al_head(a8)),
    al_list(al_sym("var"), al_head(b8)),
    al_tail(b8)
  );
  const auto s1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(h8);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(hj, al_list(al_head(h8)), src), _x_th_1);
    return xa_air_h2l_open_blk(al_head(brlt8), nullptr, nullptr, _x_th_2);
  }();
  const auto c4 = xa_air_h2l_emit_fresh(
    "b1",
    "l.ge",
    al_list(al_list(al_sym("var"), slen), al_list(al_sym("imm-i"), int64_t{4})),
    s1
  );
  const auto s2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(c4);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(c4), al_head(br4), nullptr, al_head(brlt4), nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(br4), nullptr, nullptr, _x_th_2);
  }();
  const auto l4a = xa_air_h2l_emit_fresh(
    "i32",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i32"), k_op, al_list(al_sym("imm-i"), int64_t{14})),
    s2
  );
  const auto z4a = xa_air_h2l_emit_fresh(
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(l4a))),
    al_tail(l4a)
  );
  const auto a4 = xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(al_list(al_sym("var"), al_head(z4a)), sd),
    al_tail(z4a)
  );
  const auto l4b = xa_air_h2l_emit_fresh(
    "i32",
    "l.loadx",
    al_list(
      al_list(al_sym("imm-type"), "i32"),
      k_op,
      al_list(al_sym("var"), slen),
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{10})
    ),
    al_tail(a4)
  );
  const auto z4b = xa_air_h2l_emit_fresh(
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(l4b))),
    al_tail(l4b)
  );
  const auto b4 = xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(al_list(al_sym("var"), al_head(z4b)), sn),
    al_tail(z4b)
  );
  const auto h4 = xa_air_h2l_emit_wymix(
    al_list(al_sym("var"), al_head(a4)),
    al_list(al_sym("var"), al_head(b4)),
    al_tail(b4)
  );
  const auto s3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(h4);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(hj, al_list(al_head(h4)), src), _x_th_1);
    return xa_air_h2l_open_blk(al_head(brlt4), nullptr, nullptr, _x_th_2);
  }();
  const auto c1 = xa_air_h2l_emit_fresh(
    "b1",
    "l.gt",
    al_list(al_list(al_sym("var"), slen), al_list(al_sym("imm-i"), int64_t{0})),
    s3
  );
  const auto s4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(c1);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(c1), al_head(br1), nullptr, al_head(br0), nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(br1), nullptr, nullptr, _x_th_2);
  }();
  const auto b0r = xa_air_h2l_emit_fresh(
    "i8",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i8"), k_op, al_list(al_sym("imm-i"), int64_t{14})),
    s4
  );
  const auto z0r = xa_air_h2l_emit_fresh(
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(b0r))),
    al_tail(b0r)
  );
  const auto mdr = xa_air_h2l_emit_fresh(
    "i64",
    "l.shr",
    al_list(al_list(al_sym("var"), slen), al_list(al_sym("imm-i"), int64_t{1})),
    al_tail(z0r)
  );
  const auto bmr = xa_air_h2l_emit_fresh(
    "i8",
    "l.loadx",
    al_list(
      al_list(al_sym("imm-type"), "i8"),
      k_op,
      al_list(al_sym("var"), al_head(mdr)),
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{14})
    ),
    al_tail(mdr)
  );
  const auto zmr = xa_air_h2l_emit_fresh(
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(bmr))),
    al_tail(bmr)
  );
  const auto smr = xa_air_h2l_emit_fresh(
    "i64",
    "l.shl",
    al_list(al_list(al_sym("var"), al_head(zmr)), al_list(al_sym("imm-i"), int64_t{8})),
    al_tail(zmr)
  );
  const auto blr = xa_air_h2l_emit_fresh(
    "i8",
    "l.loadx",
    al_list(
      al_list(al_sym("imm-type"), "i8"),
      k_op,
      al_list(al_sym("var"), slen),
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{13})
    ),
    al_tail(smr)
  );
  const auto zlr = xa_air_h2l_emit_fresh(
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(blr))),
    al_tail(blr)
  );
  const auto slr = xa_air_h2l_emit_fresh(
    "i64",
    "l.shl",
    al_list(al_list(al_sym("var"), al_head(zlr)), al_list(al_sym("imm-i"), int64_t{16})),
    al_tail(zlr)
  );
  const auto w1r = xa_air_h2l_emit_fresh(
    "i64",
    "l.or",
    al_list(al_list(al_sym("var"), al_head(smr)), al_list(al_sym("var"), al_head(slr))),
    al_tail(slr)
  );
  const auto w2r = xa_air_h2l_emit_fresh(
    "i64",
    "l.or",
    al_list(al_list(al_sym("var"), al_head(z0r)), al_list(al_sym("var"), al_head(w1r))),
    al_tail(w1r)
  );
  const auto a1 = xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(al_list(al_sym("var"), al_head(w2r)), sd),
    al_tail(w2r)
  );
  const auto h1 = xa_air_h2l_emit_wymix(al_list(al_sym("var"), al_head(a1)), sn, al_tail(a1));
  const auto s5 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(h1);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(hj, al_list(al_head(h1)), src), _x_th_1);
    return xa_air_h2l_open_blk(al_head(br0), nullptr, nullptr, _x_th_2);
  }();
  const auto h0 = xa_air_h2l_emit_wymix(sd, sn, s5);
  const auto s6 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(h0);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(hj, al_list(al_head(h0)), src), _x_th_1);
    return xa_air_h2l_open_blk(
      hj,
      al_list(al_list(al_head(hvr), "i64", nullptr)),
      nullptr,
      _x_th_2
    );
  }();
  return al_cons(al_head(hvr), s6);
}

/// Compare leaf key `ek` against string `k-op` of length `slen` (0..16), branching to `hit` or `miss`.
// local
[[nodiscard]] AlVal xa_air_h2l_emit_str_eq16(auto ek, auto k_op, auto slen, auto hit, auto miss, auto src, auto st) {
  const auto brt = xa_air_h2l_fresh_blk(st);
  const auto br8 = xa_air_h2l_fresh_blk(al_tail(brt));
  const auto brlt8 = xa_air_h2l_fresh_blk(al_tail(br8));
  const auto br4 = xa_air_h2l_fresh_blk(al_tail(brlt8));
  const auto brlt4 = xa_air_h2l_fresh_blk(al_tail(br4));
  const auto br1 = xa_air_h2l_fresh_blk(al_tail(brlt4));
  const auto ekwr = xa_air_h2l_emit_fresh(
    "i64",
    "l.val.bits",
    al_list(al_list(al_sym("var"), ek)),
    al_tail(br1)
  );
  const auto kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(k_op), al_tail(ekwr));
  const auto peq = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(ekwr)), al_list(al_sym("var"), al_head(kwr))),
    al_tail(kwr)
  );
  const auto s0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(peq);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(peq), hit, nullptr, al_head(brt), nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(brt), nullptr, nullptr, _x_th_2);
  }();
  const auto etg = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(ekwr)), al_list(al_sym("imm-i"), int64_t{7})),
    s0
  );
  const auto s1 = xa_air_h2l_guard(
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(etg)), al_list(al_sym("imm-i"), int64_t{2})),
    miss,
    src,
    al_tail(etg)
  );
  const auto elr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), ek),
      al_list(al_sym("imm-i"), int64_t{6})
    ),
    s1
  );
  const auto s2 = xa_air_h2l_guard(
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(elr)), al_list(al_sym("var"), slen)),
    miss,
    src,
    al_tail(elr)
  );
  const auto c8 = xa_air_h2l_emit_fresh(
    "b1",
    "l.ge",
    al_list(al_list(al_sym("var"), slen), al_list(al_sym("imm-i"), int64_t{8})),
    s2
  );
  const auto s3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(c8);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(c8), al_head(br8), nullptr, al_head(brlt8), nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(br8), nullptr, nullptr, _x_th_2);
  }();
  const auto a0 = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), ek),
      al_list(al_sym("imm-i"), int64_t{14})
    ),
    s3
  );
  const auto b0 = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), k_op, al_list(al_sym("imm-i"), int64_t{14})),
    al_tail(a0)
  );
  const auto x0 = xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(al_list(al_sym("var"), al_head(a0)), al_list(al_sym("var"), al_head(b0))),
    al_tail(b0)
  );
  const auto a1 = xa_air_h2l_emit_fresh(
    "i64",
    "l.loadx",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), ek),
      al_list(al_sym("var"), slen),
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{6})
    ),
    al_tail(x0)
  );
  const auto b1 = xa_air_h2l_emit_fresh(
    "i64",
    "l.loadx",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      k_op,
      al_list(al_sym("var"), slen),
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{6})
    ),
    al_tail(a1)
  );
  const auto x1 = xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(al_list(al_sym("var"), al_head(a1)), al_list(al_sym("var"), al_head(b1))),
    al_tail(b1)
  );
  const auto d8 = xa_air_h2l_emit_fresh(
    "i64",
    "l.or",
    al_list(al_list(al_sym("var"), al_head(x0)), al_list(al_sym("var"), al_head(x1))),
    al_tail(x1)
  );
  const auto q8 = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(d8)), al_list(al_sym("imm-i"), int64_t{0})),
    al_tail(d8)
  );
  const auto s4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(q8);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(q8), hit, nullptr, miss, nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(brlt8), nullptr, nullptr, _x_th_2);
  }();
  const auto c4 = xa_air_h2l_emit_fresh(
    "b1",
    "l.ge",
    al_list(al_list(al_sym("var"), slen), al_list(al_sym("imm-i"), int64_t{4})),
    s4
  );
  const auto s5 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(c4);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(c4), al_head(br4), nullptr, al_head(brlt4), nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(br4), nullptr, nullptr, _x_th_2);
  }();
  const auto p0 = xa_air_h2l_emit_fresh(
    "i32",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "i32"),
      al_list(al_sym("var"), ek),
      al_list(al_sym("imm-i"), int64_t{14})
    ),
    s5
  );
  const auto p0z = xa_air_h2l_emit_fresh(
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(p0))),
    al_tail(p0)
  );
  const auto q0 = xa_air_h2l_emit_fresh(
    "i32",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i32"), k_op, al_list(al_sym("imm-i"), int64_t{14})),
    al_tail(p0z)
  );
  const auto q0z = xa_air_h2l_emit_fresh(
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(q0))),
    al_tail(q0)
  );
  const auto y0 = xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(al_list(al_sym("var"), al_head(p0z)), al_list(al_sym("var"), al_head(q0z))),
    al_tail(q0z)
  );
  const auto p1 = xa_air_h2l_emit_fresh(
    "i32",
    "l.loadx",
    al_list(
      al_list(al_sym("imm-type"), "i32"),
      al_list(al_sym("var"), ek),
      al_list(al_sym("var"), slen),
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{10})
    ),
    al_tail(y0)
  );
  const auto p1z = xa_air_h2l_emit_fresh(
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(p1))),
    al_tail(p1)
  );
  const auto q1 = xa_air_h2l_emit_fresh(
    "i32",
    "l.loadx",
    al_list(
      al_list(al_sym("imm-type"), "i32"),
      k_op,
      al_list(al_sym("var"), slen),
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{10})
    ),
    al_tail(p1z)
  );
  const auto q1z = xa_air_h2l_emit_fresh(
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(q1))),
    al_tail(q1)
  );
  const auto y1 = xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(al_list(al_sym("var"), al_head(p1z)), al_list(al_sym("var"), al_head(q1z))),
    al_tail(q1z)
  );
  const auto d4 = xa_air_h2l_emit_fresh(
    "i64",
    "l.or",
    al_list(al_list(al_sym("var"), al_head(y0)), al_list(al_sym("var"), al_head(y1))),
    al_tail(y1)
  );
  const auto eq4 = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(d4)), al_list(al_sym("imm-i"), int64_t{0})),
    al_tail(d4)
  );
  const auto s6 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(eq4);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(eq4), hit, nullptr, miss, nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(brlt4), nullptr, nullptr, _x_th_2);
  }();
  const auto c0 = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), slen), al_list(al_sym("imm-i"), int64_t{0})),
    s6
  );
  const auto s7 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(c0);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(c0), hit, nullptr, al_head(br1), nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(br1), nullptr, nullptr, _x_th_2);
  }();
  const auto e0 = xa_air_h2l_emit_fresh(
    "i8",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "i8"),
      al_list(al_sym("var"), ek),
      al_list(al_sym("imm-i"), int64_t{14})
    ),
    s7
  );
  const auto e0z = xa_air_h2l_emit_fresh(
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(e0))),
    al_tail(e0)
  );
  const auto k0 = xa_air_h2l_emit_fresh(
    "i8",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i8"), k_op, al_list(al_sym("imm-i"), int64_t{14})),
    al_tail(e0z)
  );
  const auto k0z = xa_air_h2l_emit_fresh(
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(k0))),
    al_tail(k0)
  );
  const auto u0 = xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(al_list(al_sym("var"), al_head(e0z)), al_list(al_sym("var"), al_head(k0z))),
    al_tail(k0z)
  );
  const auto e1 = xa_air_h2l_emit_fresh(
    "i8",
    "l.loadx",
    al_list(
      al_list(al_sym("imm-type"), "i8"),
      al_list(al_sym("var"), ek),
      al_list(al_sym("var"), slen),
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{13})
    ),
    al_tail(u0)
  );
  const auto e1z = xa_air_h2l_emit_fresh(
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(e1))),
    al_tail(e1)
  );
  const auto k1 = xa_air_h2l_emit_fresh(
    "i8",
    "l.loadx",
    al_list(
      al_list(al_sym("imm-type"), "i8"),
      k_op,
      al_list(al_sym("var"), slen),
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{13})
    ),
    al_tail(e1z)
  );
  const auto k1z = xa_air_h2l_emit_fresh(
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(k1))),
    al_tail(k1)
  );
  const auto u1 = xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(al_list(al_sym("var"), al_head(e1z)), al_list(al_sym("var"), al_head(k1z))),
    al_tail(k1z)
  );
  const auto mr = xa_air_h2l_emit_fresh(
    "i64",
    "l.shr",
    al_list(al_list(al_sym("var"), slen), al_list(al_sym("imm-i"), int64_t{1})),
    al_tail(u1)
  );
  const auto em = xa_air_h2l_emit_fresh(
    "i8",
    "l.loadx",
    al_list(
      al_list(al_sym("imm-type"), "i8"),
      al_list(al_sym("var"), ek),
      al_list(al_sym("var"), al_head(mr)),
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{14})
    ),
    al_tail(mr)
  );
  const auto emz = xa_air_h2l_emit_fresh(
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(em))),
    al_tail(em)
  );
  const auto km = xa_air_h2l_emit_fresh(
    "i8",
    "l.loadx",
    al_list(
      al_list(al_sym("imm-type"), "i8"),
      k_op,
      al_list(al_sym("var"), al_head(mr)),
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{14})
    ),
    al_tail(emz)
  );
  const auto kmz = xa_air_h2l_emit_fresh(
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(km))),
    al_tail(km)
  );
  const auto um = xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(al_list(al_sym("var"), al_head(emz)), al_list(al_sym("var"), al_head(kmz))),
    al_tail(kmz)
  );
  const auto d1a = xa_air_h2l_emit_fresh(
    "i64",
    "l.or",
    al_list(al_list(al_sym("var"), al_head(u0)), al_list(al_sym("var"), al_head(u1))),
    al_tail(um)
  );
  const auto d1b = xa_air_h2l_emit_fresh(
    "i64",
    "l.or",
    al_list(al_list(al_sym("var"), al_head(d1a)), al_list(al_sym("var"), al_head(um))),
    al_tail(d1a)
  );
  const auto eq1 = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(d1b)), al_list(al_sym("imm-i"), int64_t{0})),
    al_tail(d1b)
  );
  return xa_air_h2l_close_blk(
    xa_air_h2l_br_term(al_head(eq1), hit, nullptr, miss, nullptr, src),
    al_tail(eq1)
  );
}

/// Probe one HAMT root slot for hash `h-var` in `root`, with a direct full-node fast path (`bm == 0xffffffff`):
/// branches to `miss` on absent bit, `cold` on root collision, and `sub` (carrying `(subnode val)`) directly from
/// both full and sparse arms when bit 2 is set; returns `(leaf-entry-var . st)` in an open leaf block (tag-1 pair).
// local
[[nodiscard]] AlVal xa_air_h2l_hamt_probe_slot(auto root, auto h_var, auto miss, auto sub, auto cold, auto src, auto st) {
  const auto brfl = xa_air_h2l_fresh_blk(st);
  const auto brsp = xa_air_h2l_fresh_blk(al_tail(brfl));
  const auto brlf = xa_air_h2l_fresh_blk(al_tail(brsp));
  const auto evr = xa_air_h2l_fresh_val(al_tail(brlf));
  const auto flblk = al_head(brfl);
  const auto spblk = al_head(brsp);
  const auto lfblk = al_head(brlf);
  const auto ev = al_head(evr);
  const auto bmr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), root),
      al_list(al_sym("imm-i"), int64_t{3})
    ),
    al_tail(evr)
  );
  const auto idx5 = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), h_var), al_list(al_sym("imm-i"), int64_t{31})),
    al_tail(bmr)
  );
  const auto fulp = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(
      al_list(al_sym("var"), al_head(bmr)),
      al_list(al_sym("imm-i"), int64_t{4294967295LL})
    ),
    al_tail(idx5)
  );
  const auto s0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(fulp);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(fulp), flblk, nullptr, spblk, nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(flblk, nullptr, nullptr, _x_th_2);
  }();
  const auto fent = xa_air_h2l_emit_fresh(
    "val",
    "l.loadx",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), root),
      al_list(al_sym("var"), al_head(idx5)),
      al_list(al_sym("imm-i"), int64_t{8}),
      al_list(al_sym("imm-i"), int64_t{11})
    ),
    s0
  );
  const auto few = xa_air_h2l_emit_fresh(
    "i64",
    "l.val.bits",
    al_list(al_list(al_sym("var"), al_head(fent))),
    al_tail(fent)
  );
  const auto fsub = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(few)), al_list(al_sym("imm-i"), int64_t{4})),
    al_tail(few)
  );
  const auto fiss = xa_air_h2l_emit_fresh(
    "b1",
    "l.ne",
    al_list(al_list(al_sym("var"), al_head(fsub)), al_list(al_sym("imm-i"), int64_t{0})),
    al_tail(fsub)
  );
  const auto s1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(fiss);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(
        al_head(fiss),
        sub,
        al_list(al_head(fent)),
        lfblk,
        al_list(al_head(fent)),
        src
      ),
      _x_th_1
    );
    return xa_air_h2l_open_blk(spblk, nullptr, nullptr, _x_th_2);
  }();
  const auto colr = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(
      al_list(al_sym("var"), al_head(bmr)),
      al_list(al_sym("imm-i"), int64_t{4294967296LL})
    ),
    s1
  );
  const auto s2 = xa_air_h2l_guard(
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(colr)), al_list(al_sym("imm-i"), int64_t{0})),
    cold,
    src,
    al_tail(colr)
  );
  const auto bitr = xa_air_h2l_emit_fresh(
    "i64",
    "l.shl",
    al_list(al_list(al_sym("imm-i"), int64_t{1}), al_list(al_sym("var"), al_head(idx5))),
    s2
  );
  const auto pres = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(bmr)), al_list(al_sym("var"), al_head(bitr))),
    al_tail(bitr)
  );
  const auto s3 = xa_air_h2l_guard(
    "l.ne",
    al_list(al_list(al_sym("var"), al_head(pres)), al_list(al_sym("imm-i"), int64_t{0})),
    miss,
    src,
    al_tail(pres)
  );
  const auto msk = xa_air_h2l_emit_fresh(
    "i64",
    "l.sub",
    al_list(al_list(al_sym("var"), al_head(bitr)), al_list(al_sym("imm-i"), int64_t{1})),
    s3
  );
  const auto msd = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(bmr)), al_list(al_sym("var"), al_head(msk))),
    al_tail(msk)
  );
  const auto slr = xa_air_h2l_emit_fresh(
    "i64",
    "l.popcnt",
    al_list(al_list(al_sym("var"), al_head(msd))),
    al_tail(msd)
  );
  const auto sent = xa_air_h2l_emit_fresh(
    "val",
    "l.loadx",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), root),
      al_list(al_sym("var"), al_head(slr)),
      al_list(al_sym("imm-i"), int64_t{8}),
      al_list(al_sym("imm-i"), int64_t{11})
    ),
    al_tail(slr)
  );
  const auto sew = xa_air_h2l_emit_fresh(
    "i64",
    "l.val.bits",
    al_list(al_list(al_sym("var"), al_head(sent))),
    al_tail(sent)
  );
  const auto ssub = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(sew)), al_list(al_sym("imm-i"), int64_t{4})),
    al_tail(sew)
  );
  const auto sislf = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(ssub)), al_list(al_sym("imm-i"), int64_t{0})),
    al_tail(ssub)
  );
  const auto s4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(sislf);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(
        al_head(sislf),
        lfblk,
        al_list(al_head(sent)),
        sub,
        al_list(al_head(sent)),
        src
      ),
      _x_th_1
    );
    return xa_air_h2l_open_blk(lfblk, al_list(al_list(ev, "val", nullptr)), nullptr, _x_th_2);
  }();
  return al_cons(ev, s4);
}

/// Close block `blk` with a runtime call `rtn args...` (cold when `cold-p`) rejoining `jblk` with its result.
// local
[[nodiscard]] AlVal xa_air_h2l_call_join(auto blk, auto rtn, auto args, auto cold_p, auto jblk, auto src, auto st) {
  const auto cr = xa_air_h2l_emit_fresh(
    "val",
    "call.rt",
    al_cons(al_list(al_sym("imm-sym"), rtn), args),
    xa_air_h2l_open_blk(
      blk,
      nullptr,
      al_if(al_truthy(cold_p), [&]() { return al_list("cold"); }, [&]() { return nullptr; }),
      st
    )
  );
  return xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(cr)), src), al_tail(cr));
}

/// Close a non-cold sub-node continuation block `blk` (taking one `val` sub-node parameter) calling `rtn` with
/// `(subnode k-op h-var)` and jumping to `jblk` with its result.
// local
[[nodiscard]] AlVal xa_air_h2l_sub_call_join(auto blk, auto rtn, auto k_op, auto h_var, auto jblk, auto src, auto st) {
  const auto nvr = xa_air_h2l_fresh_val(st);
  const auto nv = al_head(nvr);
  const auto s0 = xa_air_h2l_open_blk(blk, al_list(al_list(nv, "val", nullptr)), nullptr, al_tail(nvr));
  const auto cr = xa_air_h2l_emit_fresh(
    "val",
    "call.rt",
    al_list(
      al_list(al_sym("imm-sym"), rtn),
      al_list(al_sym("var"), nv),
      k_op,
      al_list(al_sym("var"), h_var)
    ),
    s0
  );
  return xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(cr)), src), al_tail(cr));
}

/// Inline 1-level HAMT root lookup for `h.map.get` with statically proven fixnum (`i64`) key, handing sub-nodes
/// directly to non-cold `rt_b_map_get_id_sub` with the already-computed hash.
[[nodiscard]] AlVal xa_air_h2l_emit_map_get_fix(auto m_op, auto k_op, auto dst, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto bre = xa_air_h2l_fresh_blk(st);
  const auto brsub = xa_air_h2l_fresh_blk(al_tail(bre));
  const auto brs = xa_air_h2l_fresh_blk(al_tail(brsub));
  const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
  const auto eblk = al_head(bre);
  const auto subblk = al_head(brsub);
  const auto sblk = al_head(brs);
  const auto jblk = al_head(brj);
  const auto rootr = xa_air_h2l_emit_fresh(
    "val",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "val"), m_op, al_list(al_sym("imm-i"), int64_t{11})),
    al_tail(brj)
  );
  const auto rwr = xa_air_h2l_emit_fresh(
    "i64",
    "l.val.bits",
    al_list(al_list(al_sym("var"), al_head(rootr))),
    al_tail(rootr)
  );
  const auto s0 = xa_air_h2l_guard(
    "l.ne",
    al_list(al_list(al_sym("var"), al_head(rwr)), al_list(al_sym("imm-i"), int64_t{7})),
    eblk,
    src,
    al_tail(rwr)
  );
  const auto hr = xa_air_h2l_emit_fix_hash(k_op, s0);
  const auto pr = xa_air_h2l_hamt_probe_slot(
    al_head(rootr),
    al_head(hr),
    eblk,
    subblk,
    sblk,
    src,
    al_tail(hr)
  );
  const auto ekr = xa_air_h2l_emit_fresh(
    "val",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), al_head(pr)),
      al_list(al_sym("imm-i"), int64_t{7})
    ),
    al_tail(pr)
  );
  const auto ekwr = xa_air_h2l_emit_fresh(
    "i64",
    "l.val.bits",
    al_list(al_list(al_sym("var"), al_head(ekr))),
    al_tail(ekr)
  );
  const auto kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(k_op), al_tail(ekwr));
  const auto s1 = xa_air_h2l_guard(
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(ekwr)), al_list(al_sym("var"), al_head(kwr))),
    eblk,
    src,
    al_tail(kwr)
  );
  const auto vr = xa_air_h2l_emit_fresh(
    "val",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), al_head(pr)),
      al_list(al_sym("imm-i"), int64_t{15})
    ),
    s1
  );
  const auto s2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(vr);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(vr)), src), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_h2l_const_join(eblk, al_list(al_sym("imm-nil")), jblk, src, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_air_h2l_sub_call_join(
      subblk,
      "rt_b_map_get_id_sub",
      k_op,
      al_head(hr),
      jblk,
      src,
      _x_th_3
    );
    return xa_air_h2l_cold_call_join(
      sblk,
      "rt_b_map_get_raw",
      al_list(m_op, k_op),
      jblk,
      src,
      _x_th_4
    );
  }();
  return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, s2);
}

/// Inline 1-level HAMT root lookup for `h.map.get` with statically proven string key (short strings `<= 16B`,
/// unsandboxed); sub-nodes continue non-cold via `rt_b_map_get_str_sub` reusing the computed hash, while `> 16B`,
/// sandbox mode 2 and root collisions delegate cold to `rt_b_map_get_raw`.
[[nodiscard]] AlVal xa_air_h2l_emit_map_get_str(auto m_op, auto k_op, auto dst, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto bre = xa_air_h2l_fresh_blk(st);
  const auto brsub = xa_air_h2l_fresh_blk(al_tail(bre));
  const auto brs = xa_air_h2l_fresh_blk(al_tail(brsub));
  const auto brv = xa_air_h2l_fresh_blk(al_tail(brs));
  const auto brj = xa_air_h2l_fresh_blk(al_tail(brv));
  const auto eblk = al_head(bre);
  const auto subblk = al_head(brsub);
  const auto sblk = al_head(brs);
  const auto vblk = al_head(brv);
  const auto jblk = al_head(brj);
  const auto rootr = xa_air_h2l_emit_fresh(
    "val",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "val"), m_op, al_list(al_sym("imm-i"), int64_t{11})),
    al_tail(brj)
  );
  const auto rwr = xa_air_h2l_emit_fresh(
    "i64",
    "l.val.bits",
    al_list(al_list(al_sym("var"), al_head(rootr))),
    al_tail(rootr)
  );
  const auto s0 = xa_air_h2l_guard(
    "l.ne",
    al_list(al_list(al_sym("var"), al_head(rwr)), al_list(al_sym("imm-i"), int64_t{7})),
    eblk,
    src,
    al_tail(rwr)
  );
  const auto sbm = xa_air_h2l_emit_fresh(
    "i64",
    "l.tc.load",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("imm-sym"), "sandbox")),
    s0
  );
  const auto s1 = xa_air_h2l_guard(
    "l.ne",
    al_list(al_list(al_sym("var"), al_head(sbm)), al_list(al_sym("imm-i"), int64_t{2})),
    sblk,
    src,
    al_tail(sbm)
  );
  const auto slr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), k_op, al_list(al_sym("imm-i"), int64_t{6})),
    s1
  );
  const auto s2 = xa_air_h2l_guard(
    "l.ule",
    al_list(al_list(al_sym("var"), al_head(slr)), al_list(al_sym("imm-i"), int64_t{16})),
    sblk,
    src,
    al_tail(slr)
  );
  const auto hr = xa_air_h2l_emit_str_hash16(k_op, al_head(slr), src, s2);
  const auto pr = xa_air_h2l_hamt_probe_slot(
    al_head(rootr),
    al_head(hr),
    eblk,
    subblk,
    sblk,
    src,
    al_tail(hr)
  );
  const auto ekr = xa_air_h2l_emit_fresh(
    "val",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), al_head(pr)),
      al_list(al_sym("imm-i"), int64_t{7})
    ),
    al_tail(pr)
  );
  const auto s3 = xa_air_h2l_emit_str_eq16(
    al_head(ekr),
    k_op,
    al_head(slr),
    vblk,
    eblk,
    src,
    al_tail(ekr)
  );
  const auto s4 = xa_air_h2l_open_blk(vblk, nullptr, nullptr, s3);
  const auto vr = xa_air_h2l_emit_fresh(
    "val",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), al_head(pr)),
      al_list(al_sym("imm-i"), int64_t{15})
    ),
    s4
  );
  const auto s5 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(vr);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(vr)), src), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_h2l_const_join(eblk, al_list(al_sym("imm-nil")), jblk, src, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_air_h2l_sub_call_join(
      subblk,
      "rt_b_map_get_str_sub",
      k_op,
      al_head(hr),
      jblk,
      src,
      _x_th_3
    );
    return xa_air_h2l_cold_call_join(
      sblk,
      "rt_b_map_get_raw",
      al_list(m_op, k_op),
      jblk,
      src,
      _x_th_4
    );
  }();
  return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, s5);
}

/// Inline 1-level HAMT root lookup for `h.map.get` when map kind is known: symbol-only when `known-sym`, else
/// dispatches both tag-3 symbol and tag-0 fixnum keys into the shared 1-level probe; sub-nodes continue non-cold
/// via `rt_b_map_get_id_sub` reusing the computed hash.
[[nodiscard]] AlVal xa_air_h2l_emit_map_get(auto m_op, auto k_op, auto known_sym, auto dst, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto bre = xa_air_h2l_fresh_blk(st);
  const auto brh = xa_air_h2l_fresh_blk(al_tail(bre));
  const auto brsub = xa_air_h2l_fresh_blk(al_tail(brh));
  const auto brs = xa_air_h2l_fresh_blk(al_tail(brsub));
  const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
  const auto eblk = al_head(bre);
  const auto hblk = al_head(brh);
  const auto subblk = al_head(brsub);
  const auto sblk = al_head(brs);
  const auto jblk = al_head(brj);
  const auto hvr = al_if(al_truthy(known_sym), [&]() { return al_cons(nullptr, al_tail(brj)); }, [&]() { return xa_air_h2l_fresh_val(al_tail(brj)); });
  const auto rootr = xa_air_h2l_emit_fresh(
    "val",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "val"), m_op, al_list(al_sym("imm-i"), int64_t{11})),
    al_tail(hvr)
  );
  const auto root = al_head(rootr);
  const auto rwr = xa_air_h2l_emit_fresh(
    "i64",
    "l.val.bits",
    al_list(al_list(al_sym("var"), root)),
    al_tail(rootr)
  );
  const auto ier = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(rwr)), al_list(al_sym("imm-i"), int64_t{7})),
    al_tail(rwr)
  );
  const auto st1 = [&]() -> AlVal {
    if (al_truthy(known_sym)) {
      return xa_air_h2l_close_blk(
        xa_air_h2l_br_term(al_head(ier), eblk, nullptr, hblk, nullptr, src),
        al_tail(ier)
      );
    } else {
      const auto brc = xa_air_h2l_fresh_blk(al_tail(ier));
      const auto brsy = xa_air_h2l_fresh_blk(al_tail(brc));
      const auto brf = xa_air_h2l_fresh_blk(al_tail(brsy));
      const auto brf2 = xa_air_h2l_fresh_blk(al_tail(brf));
      const auto s0 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_tail(brf2);
        [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
          xa_air_h2l_br_term(al_head(ier), eblk, nullptr, al_head(brc), nullptr, src),
          _x_th_1
        );
        return xa_air_h2l_open_blk(al_head(brc), nullptr, nullptr, _x_th_2);
      }();
      const auto kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(k_op), s0);
      const auto ktg = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        al_list(al_list(al_sym("var"), al_head(kwr)), al_list(al_sym("imm-i"), int64_t{7})),
        al_tail(kwr)
      );
      const auto isr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), al_head(ktg)), al_list(al_sym("imm-i"), int64_t{3})),
        al_tail(ktg)
      );
      const auto s1 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_tail(isr);
        [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
          xa_air_h2l_br_term(al_head(isr), al_head(brsy), nullptr, al_head(brf), nullptr, src),
          _x_th_1
        );
        return xa_air_h2l_open_blk(al_head(brsy), nullptr, nullptr, _x_th_2);
      }();
      const auto sh = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        al_list(al_list(al_sym("imm-type"), "i64"), k_op, al_list(al_sym("imm-i"), int64_t{13})),
        s1
      );
      const auto s2 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_tail(sh);
        [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(hblk, al_list(al_head(sh)), src), _x_th_1);
        return xa_air_h2l_open_blk(al_head(brf), nullptr, nullptr, _x_th_2);
      }();
      const auto ifr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), al_head(ktg)), al_list(al_sym("imm-i"), int64_t{0})),
        s2
      );
      const auto s3 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_tail(ifr);
        [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
          xa_air_h2l_br_term(al_head(ifr), al_head(brf2), nullptr, sblk, nullptr, src),
          _x_th_1
        );
        return xa_air_h2l_open_blk(al_head(brf2), nullptr, nullptr, _x_th_2);
      }();
      const auto fh = xa_air_h2l_emit_fix_hash(k_op, s3);
      return xa_air_h2l_close_blk(xa_air_h2l_jump_term(hblk, al_list(al_head(fh)), src), al_tail(fh));
    }
  }();
  const auto st2 = xa_air_h2l_open_blk(
    hblk,
    al_if(al_truthy(known_sym), [&]() { return nullptr; }, [&]() { return al_list(al_list(al_head(hvr), "i64", nullptr)); }),
    nullptr,
    st1
  );
  const auto hr = [&]() -> AlVal {
    if (al_truthy(known_sym)) {
      return xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        al_list(al_list(al_sym("imm-type"), "i64"), k_op, al_list(al_sym("imm-i"), int64_t{13})),
        st2
      );
    } else {
      return al_cons(al_head(hvr), st2);
    }
  }();
  const auto pr = xa_air_h2l_hamt_probe_slot(root, al_head(hr), eblk, subblk, sblk, src, al_tail(hr));
  const auto ekr = xa_air_h2l_emit_fresh(
    "val",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), al_head(pr)),
      al_list(al_sym("imm-i"), int64_t{7})
    ),
    al_tail(pr)
  );
  const auto ekwr = xa_air_h2l_emit_fresh(
    "i64",
    "l.val.bits",
    al_list(al_list(al_sym("var"), al_head(ekr))),
    al_tail(ekr)
  );
  const auto kwr2 = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(k_op), al_tail(ekwr));
  const auto st3 = xa_air_h2l_guard(
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(ekwr)), al_list(al_sym("var"), al_head(kwr2))),
    eblk,
    src,
    al_tail(kwr2)
  );
  const auto vr = xa_air_h2l_emit_fresh(
    "val",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), al_head(pr)),
      al_list(al_sym("imm-i"), int64_t{15})
    ),
    st3
  );
  const auto st4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(vr);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(vr)), src), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_h2l_const_join(eblk, al_list(al_sym("imm-nil")), jblk, src, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_air_h2l_sub_call_join(
      subblk,
      "rt_b_map_get_id_sub",
      k_op,
      al_head(hr),
      jblk,
      src,
      _x_th_3
    );
    return xa_air_h2l_call_join(
      sblk,
      (al_truthy(known_sym) ? "rt_b_map_get_sym_raw" : "rt_b_map_get_raw"),
      al_list(m_op, k_op),
      known_sym,
      jblk,
      src,
      _x_th_4
    );
  }();
  return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st4);
}

/// Probe one HAMT level inline for symbol key `k-op` in the non-empty root node `root` (the `h.map.get` fast path): a
/// collision node or a sub-node entry branches to `cold`, an absent bitmap bit or a different leaf key to `miss`. On a
/// hit the block stays open and the result is `(leaf-entry-var . st)`.
// local
[[nodiscard]] AlVal xa_air_h2l_hamt_probe1(auto root, auto k_op, auto miss, auto cold, auto src, auto st) {
  const auto hr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), k_op, al_list(al_sym("imm-i"), int64_t{13})),
    st
  );
  const auto bmr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), root),
      al_list(al_sym("imm-i"), int64_t{3})
    ),
    al_tail(hr)
  );
  const auto colr = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(
      al_list(al_sym("var"), al_head(bmr)),
      al_list(al_sym("imm-i"), int64_t{4294967296LL})
    ),
    al_tail(bmr)
  );
  const auto s1 = xa_air_h2l_guard(
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(colr)), al_list(al_sym("imm-i"), int64_t{0})),
    cold,
    src,
    al_tail(colr)
  );
  const auto idx5r = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(hr)), al_list(al_sym("imm-i"), int64_t{31})),
    s1
  );
  const auto bitr = xa_air_h2l_emit_fresh(
    "i64",
    "l.shl",
    al_list(al_list(al_sym("imm-i"), int64_t{1}), al_list(al_sym("var"), al_head(idx5r))),
    al_tail(idx5r)
  );
  const auto presr = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(bmr)), al_list(al_sym("var"), al_head(bitr))),
    al_tail(bitr)
  );
  const auto s2 = xa_air_h2l_guard(
    "l.ne",
    al_list(al_list(al_sym("var"), al_head(presr)), al_list(al_sym("imm-i"), int64_t{0})),
    miss,
    src,
    al_tail(presr)
  );
  const auto maskr = xa_air_h2l_emit_fresh(
    "i64",
    "l.sub",
    al_list(al_list(al_sym("var"), al_head(bitr)), al_list(al_sym("imm-i"), int64_t{1})),
    s2
  );
  const auto maskedr = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(bmr)), al_list(al_sym("var"), al_head(maskr))),
    al_tail(maskr)
  );
  const auto slotr = xa_air_h2l_emit_fresh(
    "i64",
    "l.popcnt",
    al_list(al_list(al_sym("var"), al_head(maskedr))),
    al_tail(maskedr)
  );
  const auto entr = xa_air_h2l_emit_fresh(
    "val",
    "l.loadx",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), root),
      al_list(al_sym("var"), al_head(slotr)),
      al_list(al_sym("imm-i"), int64_t{8}),
      al_list(al_sym("imm-i"), int64_t{11})
    ),
    al_tail(slotr)
  );
  const auto ewr = xa_air_h2l_emit_fresh(
    "i64",
    "l.val.bits",
    al_list(al_list(al_sym("var"), al_head(entr))),
    al_tail(entr)
  );
  const auto etgr = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(ewr)), al_list(al_sym("imm-i"), int64_t{7})),
    al_tail(ewr)
  );
  const auto s3 = xa_air_h2l_guard(
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(etgr)), al_list(al_sym("imm-i"), int64_t{1})),
    cold,
    src,
    al_tail(etgr)
  );
  const auto ekr = xa_air_h2l_emit_fresh(
    "val",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), al_head(entr)),
      al_list(al_sym("imm-i"), int64_t{7})
    ),
    s3
  );
  const auto ekwr = xa_air_h2l_emit_fresh(
    "i64",
    "l.val.bits",
    al_list(al_list(al_sym("var"), al_head(ekr))),
    al_tail(ekr)
  );
  const auto kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(k_op), al_tail(ekwr));
  const auto s4 = xa_air_h2l_guard(
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(ekwr)), al_list(al_sym("var"), al_head(kwr))),
    miss,
    src,
    al_tail(kwr)
  );
  return al_cons(al_head(entr), s4);
}

/// Enter the inline map probe: unless proven, guard the map receiver (tag 5, subtag 168) and the symbol key (tag 3)
/// into `full`; an empty root goes to `miss`. Returns `(root-var . st)` with the probe block open.
// local
[[nodiscard]] AlVal xa_air_h2l_hamt_enter(auto m_op, auto k_op, auto known_map, auto known_sym, auto miss, auto full, auto src, auto st) {
  const auto s1 = al_if(al_truthy(known_map), [&]() { return st; }, [&]() { return xa_air_h2l_emit_subtag_guard(m_op, int64_t{168}, full, src, st); });
  const auto s2 = [&]() -> AlVal {
    if (al_truthy(known_sym)) {
      return s1;
    } else {
      const auto kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(k_op), s1);
      const auto ktr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        al_list(al_list(al_sym("var"), al_head(kwr)), al_list(al_sym("imm-i"), int64_t{7})),
        al_tail(kwr)
      );
      return xa_air_h2l_guard(
        "l.eq",
        al_list(al_list(al_sym("var"), al_head(ktr)), al_list(al_sym("imm-i"), int64_t{3})),
        full,
        src,
        al_tail(ktr)
      );
    }
  }();
  const auto rootr = xa_air_h2l_emit_fresh(
    "val",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "val"), m_op, al_list(al_sym("imm-i"), int64_t{11})),
    s2
  );
  const auto rwr = xa_air_h2l_emit_fresh(
    "i64",
    "l.val.bits",
    al_list(al_list(al_sym("var"), al_head(rootr))),
    al_tail(rootr)
  );
  const auto s3 = xa_air_h2l_guard(
    "l.ne",
    al_list(al_list(al_sym("var"), al_head(rwr)), al_list(al_sym("imm-i"), int64_t{7})),
    miss,
    src,
    al_tail(rwr)
  );
  return al_cons(al_head(rootr), s3);
}

/// Close the open block with a cold runtime call `rtn args...` that rejoins `jblk` with its result.
// local
[[nodiscard]] AlVal xa_air_h2l_cold_call_join(auto blk, auto rtn, auto args, auto jblk, auto src, auto st) {
  const auto cr = xa_air_h2l_emit_fresh(
    "val",
    "call.rt",
    al_cons(al_list(al_sym("imm-sym"), rtn), args),
    xa_air_h2l_open_blk(blk, nullptr, al_list("cold"), st)
  );
  return xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(cr)), src), al_tail(cr));
}

/// Open `blk`, emit `h.const` operand `cop` and jump to `jblk` with it.
// local
[[nodiscard]] AlVal xa_air_h2l_const_join(auto blk, auto cop, auto jblk, auto src, auto st) {
  const auto cr = xa_air_h2l_emit_fresh(
    "val",
    "h.const",
    al_list(cop),
    xa_air_h2l_open_blk(blk, nullptr, nullptr, st)
  );
  return xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(cr)), src), al_tail(cr));
}

/// Lower `has`/`map-has` (`call.rt rt_b_map_has m k`) inline with the one-level HAMT probe of `h.map.get`: t on a leaf
/// hit, nil for an empty map, an absent bit or another leaf key. An unproven non-map receiver or non-symbol key re-runs
/// `rt_b_map_has` cold (its exact result or error); a collision node or deeper level takes `rt_b_map_has_sym_raw`.
[[nodiscard]] AlVal xa_air_h2l_emit_map_has(auto m_op, auto k_op, auto known_map, auto known_sym, auto dst, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto brn = xa_air_h2l_fresh_blk(st);
  const auto brc = xa_air_h2l_fresh_blk(al_tail(brn));
  const auto brf = al_if((al_truthy(known_map) && al_truthy(known_sym)), [&]() { return al_cons(nullptr, al_tail(brc)); }, [&]() { return xa_air_h2l_fresh_blk(al_tail(brc)); });
  const auto brj = xa_air_h2l_fresh_blk(al_tail(brf));
  const auto jblk = al_head(brj);
  const auto er = xa_air_h2l_hamt_enter(
    m_op,
    k_op,
    known_map,
    known_sym,
    al_head(brn),
    al_head(brf),
    src,
    al_tail(brj)
  );
  const auto pr = xa_air_h2l_hamt_probe1(al_head(er), k_op, al_head(brn), al_head(brc), src, al_tail(er));
  const auto tr = xa_air_h2l_emit_fresh("val", "h.const", al_list(al_list(al_sym("imm-t"))), al_tail(pr));
  const auto st1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(tr);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(tr)), src), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_h2l_const_join(al_head(brn), al_list(al_sym("imm-nil")), jblk, src, _x_th_2);
    return xa_air_h2l_cold_call_join(
      al_head(brc),
      "rt_b_map_has_sym_raw",
      al_list(m_op, k_op),
      jblk,
      src,
      _x_th_3
    );
  }();
  const auto st2 = [&]() -> AlVal {
    if (al_is_null(al_head(brf))) {
      return st1;
    } else {
      return xa_air_h2l_cold_call_join(
        al_head(brf),
        "rt_b_map_has",
        al_list(m_op, k_op),
        jblk,
        src,
        st1
      );
    }
  }();
  return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st2);
}

/// Lower a call to the embedded stdlib `get-or`/`map-get-or` (marked `std-getor` by `xa-air-l-std-getor-p`) inline: the
/// default is already evaluated, a one-level leaf hit returns its stored value (a present nil stays nil) and an empty
/// map, absent bit or other leaf key returns the default. A collision node or deeper level takes the cold
/// `rt_b_map_get_sym_raw` and keeps a non-nil result; an unproven receiver or key, or a nil deep result (absent or
/// present-nil), re-runs the original call, so errors keep the callee's exact behavior.
[[nodiscard]] AlVal xa_air_h2l_emit_get_or(auto callee, auto m_op, auto k_op, auto d_op, auto known_map, auto known_sym, auto dst, auto attrs, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto brm = xa_air_h2l_fresh_blk(st);
  const auto brd = xa_air_h2l_fresh_blk(al_tail(brm));
  const auto brc = xa_air_h2l_fresh_blk(al_tail(brd));
  const auto brj = xa_air_h2l_fresh_blk(al_tail(brc));
  const auto jblk = al_head(brj);
  const auto er = xa_air_h2l_hamt_enter(
    m_op,
    k_op,
    known_map,
    known_sym,
    al_head(brm),
    al_head(brc),
    src,
    al_tail(brj)
  );
  const auto pr = xa_air_h2l_hamt_probe1(al_head(er), k_op, al_head(brm), al_head(brd), src, al_tail(er));
  const auto vr = xa_air_h2l_emit_fresh(
    "val",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), al_head(pr)),
      al_list(al_sym("imm-i"), int64_t{15})
    ),
    al_tail(pr)
  );
  const auto st1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(vr);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(vr)), src), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_h2l_open_blk(al_head(brm), nullptr, nullptr, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(xa_air_v_op_arg1(d_op)), src),
      _x_th_3
    );
    return xa_air_h2l_open_blk(al_head(brd), nullptr, al_list("cold"), _x_th_4);
  }();
  const auto dr = xa_air_h2l_emit_fresh(
    "val",
    "call.rt",
    al_list(al_list(al_sym("imm-sym"), "rt_b_map_get_sym_raw"), m_op, k_op),
    st1
  );
  const auto dwr = xa_air_h2l_emit_fresh(
    "i64",
    "l.val.bits",
    al_list(al_list(al_sym("var"), al_head(dr))),
    al_tail(dr)
  );
  const auto dnr = xa_air_h2l_emit_fresh(
    "b1",
    "l.ne",
    al_list(al_list(al_sym("var"), al_head(dwr)), al_list(al_sym("imm-i"), int64_t{7})),
    al_tail(dwr)
  );
  const auto st2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(dnr);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(dnr), jblk, al_list(al_head(dr)), al_head(brc), nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(brc), nullptr, al_list("cold"), _x_th_2);
  }();
  const auto cv = xa_air_h2l_fresh_val(st2);
  [[maybe_unused]] const auto _x_th_1 = xa_air_h2l_emit(
    al_list(al_list(al_head(cv), "val")),
    "call",
    al_list(al_list(al_sym("imm-sym"), callee), m_op, k_op, d_op),
    xa_air_h2l_drop_attr(attrs, "std-getor"),
    al_tail(cv)
  );
  [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(cv)), src), _x_th_1);
  return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, _x_th_2);
}

/// `attrs` without the entries keyed `k` (order kept).
[[nodiscard]] AlVal xa_air_h2l_drop_attr(auto attrs, auto k) {
  return xa_air_h2l_drop_attr_loop(attrs, k, nullptr);
}

/// Tail-recursive worker of `xa-air-h2l-drop-attr`, accumulating kept entries in reverse.
[[nodiscard]] AlVal xa_air_h2l_drop_attr_loop(auto attrs, auto k, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(attrs)) && al_equal(al_head(al_head(attrs)), k)) {
    return xa_air_h2l_drop_attr_loop(al_tail(attrs), k, acc);
  } else {
    return xa_air_h2l_drop_attr_loop(al_tail(attrs), k, al_cons(al_head(attrs), acc));
  }
}

/// Callee name of a `call` the stdlib `get-or` fast path can lower (three variable `val` arguments, one `val` result,
/// the `std-getor` attribute AST lowering puts on calls to the unshadowed stdlib body, a receiver/key that may be a
/// map/symbol), else nil.
[[nodiscard]] AlVal xa_air_h2l_getor_callee(auto args, auto dsts, auto attrs, auto valtbl, auto blocks, auto st) {
  const auto cn = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return ""; });
  if ((al_equal(cn, "get-or") || al_equal(cn, "map-get-or")) &&
    (xa_list_len(args) == int64_t{4}) &&
    al_is_pair(dsts) &&
    al_is_null(al_tail(dsts)) &&
    (al_is_null(xa_air_v_dst_type(al_head(dsts))) ||
      al_equal(xa_air_v_dst_type(al_head(dsts)), "val")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, args)), al_sym("var")) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{3}, args), valtbl), "val") &&
    (!(al_is_null(xa_air_v_get_attr(attrs, "std-getor")))) &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(
      al_nth(int64_t{1}, args),
      xa_air_h2l_st_kmap(st),
      valtbl,
      blocks,
      "map"
    )) &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(
      al_nth(int64_t{2}, args),
      xa_air_h2l_st_kmap(st),
      valtbl,
      blocks,
      "symbol"
    ))) {
    return cn;
  } else {
    return nullptr;
  }
}

/// Resolve receiver/key facts for a stdlib `get-or` call and lower it with `xa-air-h2l-emit-get-or`.
[[nodiscard]] AlVal xa_air_h2l_lower_get_or(auto cn, auto dsts, auto args, auto attrs, auto st) {
  const auto kmap = xa_air_h2l_st_kmap(st);
  const auto km = xa_air_h2l_op_is_kind_p(al_nth(int64_t{1}, args), kmap, "map");
  const auto ks = al_or(
    xa_air_h2l_op_is_kind_p(al_nth(int64_t{2}, args), kmap, "symbol"),
    [&]() -> AlVal {
      return xa_air_h2l_op_is_kind_p(al_nth(int64_t{2}, args), kmap, "sym");
    }
  );
  return xa_air_h2l_emit_get_or(
    cn,
    al_nth(int64_t{1}, args),
    al_nth(int64_t{2}, args),
    al_nth(int64_t{3}, args),
    km,
    ks,
    al_nth(int64_t{0}, al_head(dsts)),
    attrs,
    st
  );
}

/// Inline f64 math, comparisons & box/unbox
/// Map binary f64 runtime builtin names (`rt_b_f64_{add,sub,mul,div}`) to their AIR-L floating-point opcodes.
[[nodiscard]] AlVal xa_air_h2l_f64_bin_lop(auto rtn) {
  if (al_equal(rtn, "rt_b_f64_add")) {
    return "l.fadd";
  } else if (al_equal(rtn, "rt_b_f64_sub")) {
    return "l.fsub";
  } else if (al_equal(rtn, "rt_b_f64_mul")) {
    return "l.fmul";
  } else if (al_equal(rtn, "rt_b_f64_div")) {
    return "l.fdiv";
  } else {
    return nullptr;
  }
}

/// Find a contractible product used exactly once, counting edge arguments and terminators too.
[[nodiscard]] AlVal xa_air_h2l_contract_mul(auto a, auto uses, auto fn) {
  if (al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
    al_equal(al_get(uses, al_nth(int64_t{1}, a)), int64_t{1})) {
    const auto site = xa_air_opt_licm_site(al_nth(int64_t{1}, a), xa_air_fn_valtbl(fn), xa_air_fn_blocks(fn));
    const auto ins = al_nth(int64_t{1}, site);
    if (al_truthy(ins) && al_equal(al_str(xa_air_inst_op(ins)), "l.fmul")) {
      return xa_air_inst_args(ins);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Replace only add or subtract of a single-use product. FMSUB is c - a*b, never a*b - c.
[[nodiscard]] AlVal xa_air_h2l_contract_inst(auto ins, auto uses, auto fn) {
  const auto op = al_str(xa_air_inst_op(ins));
  if (al_equal(op, "l.fadd") || al_equal(op, "l.fsub")) {
    const auto as = xa_air_inst_args(ins);
    const auto a = al_head(as);
    const auto b = al_nth(int64_t{1}, as);
    const auto left = al_if(al_equal(op, "l.fadd"), [&]() { return xa_air_h2l_contract_mul(a, uses, fn); }, [&]() { return nullptr; });
    const auto right = al_if(al_truthy(left), [&]() { return nullptr; }, [&]() { return xa_air_h2l_contract_mul(b, uses, fn); });
    const auto mp = al_if(al_truthy(left), [&]() { return left; }, [&]() { return right; });
    if (al_truthy(mp)) {
      return xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        (al_equal(op, "l.fadd") ? "l.fma" : "l.fmsub"),
        al_list(
          al_nth(int64_t{0}, mp),
          al_nth(int64_t{1}, mp),
          al_if(al_truthy(left), [&]() { return b; }, [&]() { return a; })
        ),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
    } else {
      return ins;
    }
  } else {
    return ins;
  }
}

/// Rewrite arithmetic sites in one block using the original SSA graph and use counts.
[[nodiscard]] AlVal xa_air_h2l_contract_insts(auto is, int64_t i, int64_t n, auto uses, auto fn, auto acc) {
  if (i == n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_h2l_contract_insts(
      is,
      al_fx_add(i, int64_t{1}),
      n,
      uses,
      fn,
      al_cons(xa_air_h2l_contract_inst(al_vec_ref(is, i), uses, fn), acc)
    );
  }
}

/// Keep CFG and block parameters unchanged while contracting arithmetic sites.
[[nodiscard]] AlVal xa_air_h2l_contract_blks(auto bs, int64_t i, int64_t n, auto uses, auto fn, auto acc) {
  if (i == n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto b = al_vec_ref(bs, i);
    const auto is = xa_air_blk_insts(b);
    return xa_air_h2l_contract_blks(
      bs,
      al_fx_add(i, int64_t{1}),
      n,
      uses,
      fn,
      al_cons(xa_air_mk_blk(
        i,
        xa_air_blk_name(b),
        xa_air_blk_params(b),
        xa_air_h2l_contract_insts(is, int64_t{0}, al_len(is), uses, fn, nullptr),
        xa_air_blk_term(b),
        xa_air_blk_attrs(b)
      ), acc)
    );
  }
}

/// Contract before AIR-L optimization, so the scalar remainder and optimized vector lanes agree.
[[nodiscard]] AlVal xa_air_h2l_contract_fn(auto fn) {
  if (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "fp-contract-fast"))) {
    const auto bs = xa_air_fn_blocks(fn);
    const auto n = al_len(bs);
    const auto uses = xa_air_opt_count_uses_blks(bs, int64_t{0}, n, AlMap{});
    return xa_air_opt_rebuild_fn_bi(
      fn,
      xa_air_h2l_contract_blks(bs, int64_t{0}, n, uses, fn, nullptr),
      xa_air_fn_blkidx(fn)
    );
  } else {
    return fn;
  }
}

/// A typed FMA call can inline without changing runtime coercions or type errors.
[[nodiscard]] AlVal xa_air_h2l_fma_inline_p(auto cname, auto args, auto orig, auto kmap) {
  return al_and(
    (al_equal(cname, "rt_b_f64_fma") || al_equal(cname, "rt_b_f32_fma")),
    [&]() -> AlVal {
      return al_and(
        (xa_list_len(args) == int64_t{4}),
        [&]() -> AlVal {
          return xa_air_h2l_fma_known_p(al_tail(args), al_tail(orig), kmap);
        }
      );
    }
  );
}

/// Check both the original and substituted names for the f64 proofs used by the raw FMA path.
[[nodiscard]] AlVal xa_air_h2l_fma_known_p(auto args, auto orig, auto kmap) {
  return al_or(
    al_is_null(args),
    [&]() -> AlVal {
      return al_and(
        al_or(
          xa_air_h2l_op_is_kind_p(al_head(orig), kmap, "f64"),
          [&]() -> AlVal {
            return xa_air_h2l_op_is_kind_p(al_head(args), kmap, "f64");
          }
        ),
        [&]() -> AlVal {
          return xa_air_h2l_fma_known_p(al_tail(args), al_tail(orig), kmap);
        }
      );
    }
  );
}

/// Let each proven float input reach an inline FMA unboxed where its raw definition dominates.
[[nodiscard]] AlVal xa_air_h2l_mark_fma_args(auto args, auto orig, auto b, auto def_blk, auto kmap, auto pbox, auto must_box) {
  if (al_is_null(args)) {
    return must_box;
  } else {
    return xa_air_h2l_mark_fma_args(
      al_tail(args),
      al_tail(orig),
      b,
      def_blk,
      kmap,
      pbox,
      xa_air_h2l_mark_f64_arg(
        al_head(args),
        al_head(orig),
        b,
        nullptr,
        nullptr,
        nullptr,
        def_blk,
        kmap,
        pbox,
        must_box
      )
    );
  }
}

/// Map f64 comparison runtime builtin names (`rt_b_f64_{lt,gt,eq}`) to ordered `l.fcmp` predicates
/// (`olt`/`ogt`/`oeq`).
[[nodiscard]] AlVal xa_air_h2l_f64_cmp_pred(auto rtn) {
  if (al_equal(rtn, "rt_b_f64_lt")) {
    return "olt";
  } else if (al_equal(rtn, "rt_b_f64_gt")) {
    return "ogt";
  } else if (al_equal(rtn, "rt_b_f64_eq")) {
    return "oeq";
  } else {
    return nullptr;
  }
}

/// Look up whether a boxed `val` operand has an already-live unboxed `f64` SSA register in the current
/// block's `f64-unbox-map`.
[[nodiscard]] AlVal xa_air_h2l_lookup_unboxed_f64(auto x_op, auto st) {
  if (al_eq(xa_air_v_op_tag(x_op), al_sym("var"))) {
    return xa_sb_get_val(xa_air_v_op_arg1(x_op), xa_air_h2l_st_f64map(st));
  } else {
    return nullptr;
  }
}

/// Obtain an unboxed `f64` SSA value by reusing `f64-unbox-map`, directly loading offset 3 if known-f64,
/// or checking tag 5 / subtag 216 before loading.
[[nodiscard]] AlVal xa_air_h2l_unbox_f64_chk(auto x_op, auto known_f64, auto fail_blk, auto src, auto st) {
  const auto uv = xa_air_h2l_lookup_unboxed_f64(x_op, st);
  if (!al_is_null(uv)) {
    return al_cons(uv, st);
  } else if (al_truthy(known_f64)) {
    return xa_air_h2l_emit_fresh(
      "f64",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "f64"), x_op, al_list(al_sym("imm-i"), int64_t{3})),
      st
    );
  } else {
    const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x_op), st);
    const auto tgr = xa_air_h2l_emit_fresh(
      "i64",
      "l.and",
      al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
      al_tail(wr)
    );
    const auto i5r = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(tgr)), al_list(al_sym("imm-i"), int64_t{5})),
      al_tail(tgr)
    );
    const auto brh = xa_air_h2l_fresh_blk(al_tail(i5r));
    const auto hblk = al_head(brh);
    const auto bro = xa_air_h2l_fresh_blk(al_tail(brh));
    const auto oblk = al_head(bro);
    const auto st1 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(i5r), hblk, nullptr, fail_blk, nullptr, src),
      al_tail(bro)
    );
    const auto st2 = xa_air_h2l_open_blk(hblk, nullptr, nullptr, st1);
    const auto hdrr = xa_air_h2l_emit_fresh(
      "i64",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "i64"), x_op, al_list(al_sym("imm-i"), int64_t{-5})),
      st2
    );
    const auto subr = xa_air_h2l_emit_fresh(
      "i64",
      "l.and",
      al_list(al_list(al_sym("var"), al_head(hdrr)), al_list(al_sym("imm-i"), int64_t{248})),
      al_tail(hdrr)
    );
    const auto isr = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(subr)), al_list(al_sym("imm-i"), int64_t{216})),
      al_tail(subr)
    );
    [[maybe_unused]] const auto _x_th_1 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(isr), oblk, nullptr, fail_blk, nullptr, src),
      al_tail(isr)
    );
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_open_blk(oblk, nullptr, nullptr, _x_th_1);
    return xa_air_h2l_emit_fresh(
      "f64",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "f64"), x_op, al_list(al_sym("imm-i"), int64_t{3})),
      _x_th_2
    );
  }
}

/// Box an `f64` SSA value into a 16-byte tag-5/header-4312 heap object, recording it in `f64-unbox-map`
/// and skipping allocation when in `elide-box-set`.
[[nodiscard]] AlVal xa_air_h2l_box_f64_to(auto fvar, auto dst, auto facts, auto attrs, auto st) {
  if (al_is_null(dst)) {
    const auto pr = xa_air_h2l_emit_fresh(
      "ptr",
      "l.alloc",
      al_list(al_list(al_sym("imm-i"), int64_t{16}), al_list(al_sym("imm-i"), int64_t{4312})),
      st
    );
    const auto p = al_head(pr);
    const auto st1 = xa_air_h2l_emit(
      nullptr,
      "l.store",
      al_list(
        al_list(al_sym("imm-type"), "f64"),
        al_list(al_sym("var"), p),
        al_list(al_sym("imm-i"), int64_t{8}),
        al_list(al_sym("var"), fvar)
      ),
      nullptr,
      al_tail(pr)
    );
    return xa_air_h2l_emit_fresh(
      "val",
      "l.tag",
      al_list(al_list(al_sym("var"), p), al_list(al_sym("imm-i"), int64_t{5})),
      st1
    );
  } else {
    const auto st_rec = xa_air_h2l_st_set_f64map(st, xa_sb_put(dst, fvar, xa_air_h2l_st_f64map(st)));
    if (al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elidebox(st_rec)))) {
      return al_cons(dst, st_rec);
    } else {
      const auto pr = xa_air_h2l_emit_fresh(
        "ptr",
        "l.alloc",
        al_list(al_list(al_sym("imm-i"), int64_t{16}), al_list(al_sym("imm-i"), int64_t{4312})),
        st_rec
      );
      const auto p = al_head(pr);
      const auto st1 = xa_air_h2l_emit(
        nullptr,
        "l.store",
        al_list(
          al_list(al_sym("imm-type"), "f64"),
          al_list(al_sym("var"), p),
          al_list(al_sym("imm-i"), int64_t{8}),
          al_list(al_sym("var"), fvar)
        ),
        nullptr,
        al_tail(pr)
      );
      return al_cons(dst, xa_air_h2l_emit_facts(
        al_list(al_list(dst, "val")),
        "l.tag",
        al_list(al_list(al_sym("var"), p), al_list(al_sym("imm-i"), int64_t{5})),
        facts,
        attrs,
        st1
      ));
    }
  }
}

/// Lower `(f64 x)` on a known fixnum via `l.cvt.f64.i64` followed by (potentially elided) f64 boxing.
[[nodiscard]] AlVal xa_air_h2l_emit_f64_from_fix(auto x_op, auto a_const, auto dst, auto facts, auto attrs, auto st) {
  const auto fr = [&]() -> AlVal {
    if (!al_is_null(a_const)) {
      return xa_air_h2l_emit_fresh(
        "f64",
        "l.cvt.f64.i64",
        al_list(al_list(al_sym("imm-i"), al_tail(a_const))),
        st
      );
    } else {
      const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x_op), st);
      const auto sr = xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{3})),
        al_tail(wr)
      );
      return xa_air_h2l_emit_fresh(
        "f64",
        "l.cvt.f64.i64",
        al_list(al_list(al_sym("var"), al_head(sr))),
        al_tail(sr)
      );
    }
  }();
  return al_tail(xa_air_h2l_box_f64_to(al_head(fr), dst, facts, attrs, al_tail(fr)));
}

/// Selects the `f64->int` (`rt_b_f64_to_int`) and `int` (`rt_b_int`) sites the H-to-L lowering may take inline (one
/// tagged operand and a destination). The box-elision scan applies the same test, so such a site reads its operand
/// from `f64-unbox-map` when the producer's box was elided (`int` inlines only a proven or unboxed f64 operand).
[[nodiscard]] AlVal xa_air_h2l_f2i_p(auto cname, auto args, auto valtbl, auto dst) {
  return ((al_equal(cname, "rt_b_f64_to_int") || al_equal(cname, "rt_b_int")) &&
    (xa_list_len(args) == int64_t{2}) &&
    (!al_is_null(dst)) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val"));
}

/// Lowers `(f64->int x)` (or `(int x)` on an f64) inline with no allocation: the unboxed f64 (an elided box's value,
/// a proven f64's payload or a checked box) truncated by `l.cvt.i64.f64` and tagged in place when it round-trips the
/// 3-bit tag shift (|x| < 2^60; NaN, infinities and |x| >= 2^63 truncate to INT64_MIN, which never does). Anything
/// else joins from a cold `rtn` call on the original operand or a re-box of an elided one, so a BigInt from 2^60 up,
/// the range error and a non-f64 operand stay exactly the runtime's.
[[nodiscard]] AlVal xa_air_h2l_emit_f64_to_int(auto rtn, auto x_op, auto kf, auto dst, auto st) {
  const auto uv = xa_air_h2l_lookup_unboxed_f64(x_op, st);
  const auto src = xa_air_h2l_st_src(st);
  const auto brs = xa_air_h2l_fresh_blk(st);
  const auto sblk = al_head(brs);
  const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
  const auto jblk = al_head(brj);
  const auto fr = xa_air_h2l_unbox_f64_chk(x_op, kf, sblk, src, al_tail(brj));
  const auto ir = xa_air_h2l_emit_fresh(
    "i64",
    "l.cvt.i64.f64",
    al_list(al_list(al_sym("var"), al_head(fr))),
    al_tail(fr)
  );
  const auto shr = xa_air_h2l_emit_fresh(
    "i64",
    "l.shl",
    al_list(al_list(al_sym("var"), al_head(ir)), al_list(al_sym("imm-i"), int64_t{3})),
    al_tail(ir)
  );
  const auto bkr = xa_air_h2l_emit_fresh(
    "i64",
    "l.sar",
    al_list(al_list(al_sym("var"), al_head(shr)), al_list(al_sym("imm-i"), int64_t{3})),
    al_tail(shr)
  );
  const auto st1 = xa_air_h2l_word_guard(
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(bkr)), al_list(al_sym("var"), al_head(ir))),
    sblk,
    src,
    al_tail(bkr)
  );
  const auto wr = xa_air_h2l_emit_fresh_attrs(
    "val",
    "l.fix.word",
    al_list(al_list(al_sym("var"), al_head(shr))),
    al_list(al_list("tag0", true)),
    st1
  );
  const auto st2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(wr)), src), al_tail(wr));
  const auto st3 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st2);
  const auto ar = [&]() -> AlVal {
    if (al_is_null(uv)) {
      return al_cons(x_op, st3);
    } else {
      const auto bx = xa_air_h2l_box_f64_to(uv, nullptr, nullptr, nullptr, st3);
      return al_cons(al_list(al_sym("var"), al_head(bx)), al_tail(bx));
    }
  }();
  const auto cr = xa_air_h2l_emit_fresh(
    "val",
    "call.rt",
    al_list(al_list(al_sym("imm-sym"), rtn), al_head(ar)),
    al_tail(ar)
  );
  const auto st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(cr)), src), al_tail(cr));
  return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st4);
}

/// Lower `(f64 x)` on a value proven non-string (`int`, `bigint`, `f64`, `number`, etc.) via inline fixnum
/// conversion + cold `rt_b_f64_i64` (preserving `eq` on existing `f64` boxes with zero string-parser pull-in),
/// delegating to unboxed lowering when `elidebox` hits.
[[nodiscard]] AlVal xa_air_h2l_emit_f64_num(auto num_op, auto dst, [[maybe_unused]] auto facts, [[maybe_unused]] auto attrs, auto st) {
  if ((!al_is_null(dst)) && al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elidebox(st)))) {
    return xa_air_h2l_emit_f64_dyn_unboxed_ex(num_op, dst, true, st);
  } else {
    const auto src = xa_air_h2l_st_src(st);
    const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(num_op), st);
    const auto w = al_head(wr);
    const auto tgr = xa_air_h2l_emit_fresh(
      "i64",
      "l.and",
      al_list(al_list(al_sym("var"), w), al_list(al_sym("imm-i"), int64_t{7})),
      al_tail(wr)
    );
    const auto ifr = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(tgr)), al_list(al_sym("imm-i"), int64_t{0})),
      al_tail(tgr)
    );
    const auto brf = xa_air_h2l_fresh_blk(al_tail(ifr));
    const auto fblk = al_head(brf);
    const auto brs = xa_air_h2l_fresh_blk(al_tail(brf));
    const auto sblk = al_head(brs);
    const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
    const auto jblk = al_head(brj);
    const auto rvr = al_if(al_is_null(dst), [&]() { return xa_air_h2l_fresh_val(al_tail(brj)); }, [&]() { return al_cons(dst, al_tail(brj)); });
    const auto r_dst = al_head(rvr);
    const auto st1 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(ifr), fblk, nullptr, sblk, nullptr, src),
      al_tail(rvr)
    );
    const auto st2 = xa_air_h2l_open_blk(fblk, nullptr, nullptr, st1);
    const auto sr = xa_air_h2l_emit_fresh(
      "i64",
      "l.sar",
      al_list(al_list(al_sym("var"), w), al_list(al_sym("imm-i"), int64_t{3})),
      st2
    );
    const auto cvr = xa_air_h2l_emit_fresh(
      "f64",
      "l.cvt.f64.i64",
      al_list(al_list(al_sym("var"), al_head(sr))),
      al_tail(sr)
    );
    const auto bxr = xa_air_h2l_box_f64_to(al_head(cvr), nullptr, nullptr, nullptr, al_tail(cvr));
    const auto st3 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(bxr)), src),
      al_tail(bxr)
    );
    const auto st4 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st3);
    const auto cr = xa_air_h2l_emit_fresh(
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_b_f64_i64"), num_op),
      st4
    );
    const auto st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(cr)), src), al_tail(cr));
    return xa_air_h2l_open_blk(jblk, al_list(al_list(r_dst, "val", nullptr)), nullptr, st5);
  }
}

/// Lower an elided-box `(f64 x)` on a dynamic value directly into an unboxed `f64` join value (inline
/// fixnum convert or cold `rt_f64_from_i64_u` when `num-only-p`, else cold `rt_b_f64` + `rt_f64_unbox`).
[[nodiscard]] AlVal xa_air_h2l_emit_f64_dyn_unboxed_ex(auto num_op, auto dst, auto num_only_p, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(num_op), st);
  const auto w = al_head(wr);
  const auto tgr = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), w), al_list(al_sym("imm-i"), int64_t{7})),
    al_tail(wr)
  );
  const auto ifr = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(tgr)), al_list(al_sym("imm-i"), int64_t{0})),
    al_tail(tgr)
  );
  const auto brf = xa_air_h2l_fresh_blk(al_tail(ifr));
  const auto fblk = al_head(brf);
  const auto brs = xa_air_h2l_fresh_blk(al_tail(brf));
  const auto sblk = al_head(brs);
  const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
  const auto jblk = al_head(brj);
  const auto fvr = xa_air_h2l_fresh_val(al_tail(brj));
  const auto f_res = al_head(fvr);
  const auto st1 = xa_air_h2l_close_blk(
    xa_air_h2l_br_term(al_head(ifr), fblk, nullptr, sblk, nullptr, src),
    al_tail(fvr)
  );
  const auto st2 = xa_air_h2l_open_blk(fblk, nullptr, nullptr, st1);
  const auto sr = xa_air_h2l_emit_fresh(
    "i64",
    "l.sar",
    al_list(al_list(al_sym("var"), w), al_list(al_sym("imm-i"), int64_t{3})),
    st2
  );
  const auto cvr = xa_air_h2l_emit_fresh(
    "f64",
    "l.cvt.f64.i64",
    al_list(al_list(al_sym("var"), al_head(sr))),
    al_tail(sr)
  );
  const auto st3 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(jblk, al_list(al_head(cvr)), src),
    al_tail(cvr)
  );
  const auto st4 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st3);
  const auto uvr = [&]() -> AlVal {
    if (al_truthy(num_only_p)) {
      return xa_air_h2l_emit_fresh(
        "f64",
        "call.rt",
        al_list(al_list(al_sym("imm-sym"), "rt_f64_from_i64_u"), num_op),
        st4
      );
    } else {
      const auto bvr = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        al_list(al_list(al_sym("imm-sym"), "rt_b_f64"), num_op),
        st4
      );
      return xa_air_h2l_emit_fresh(
        "f64",
        "call.rt",
        al_list(
          al_list(al_sym("imm-sym"), "rt_f64_unbox"),
          al_list(al_sym("var"), al_head(bvr))
        ),
        al_tail(bvr)
      );
    }
  }();
  const auto st5 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(jblk, al_list(al_head(uvr)), src),
    al_tail(uvr)
  );
  const auto st6 = xa_air_h2l_open_blk(jblk, al_list(al_list(f_res, "f64", nullptr)), nullptr, st5);
  return xa_air_h2l_st_set_f64map(st6, xa_sb_put(dst, f_res, xa_air_h2l_st_f64map(st6)));
}

/// Legacy wrapper for `xa-air-h2l-emit-f64-dyn-unboxed-ex` using general `rt_b_f64`.
[[nodiscard]] AlVal xa_air_h2l_emit_f64_dyn_unboxed(auto num_op, auto dst, auto st) {
  return xa_air_h2l_emit_f64_dyn_unboxed_ex(num_op, dst, nullptr, st);
}

/// True when `call.rt` target `rtn` always produces an integer or f64 value (never a string), so `(f64 x)` can use
/// `rt_b_f64_i64` / `rt_f64_from_i64_u` without pulling `rt_f64_parse_str` into the binary.
// local
[[nodiscard]] AlVal xa_air_h2l_rt_num_ret_p(auto rtn) {
  return (al_equal(rtn, "rt_add2") ||
    al_equal(rtn, "rt_sub2") ||
    al_equal(rtn, "rt_mul2") ||
    al_equal(rtn, "rt_div2") ||
    al_equal(rtn, "rt_mod2") ||
    al_equal(rtn, "rt_neg") ||
    al_equal(rtn, "rt_i64_to_val") ||
    al_equal(rtn, "rt_u64_to_val") ||
    al_equal(rtn, "rt_w1d_i64_to_val") ||
    al_equal(rtn, "rt_w1d_u64_to_val") ||
    al_equal(rtn, "rt_b_i64_vec_ref") ||
    al_equal(rtn, "rt_b_i32_vec_ref") ||
    al_equal(rtn, "rt_b_u8_vec_ref") ||
    al_equal(rtn, "rt_b_f64_vec_ref") ||
    al_equal(rtn, "rt_b_f32_vec_ref") ||
    al_equal(rtn, "rt_b_int") ||
    al_equal(rtn, "rt_b_f64_to_int") ||
    al_equal(rtn, "rt_b_f64") ||
    al_equal(rtn, "rt_b_f64_i64") ||
    al_equal(rtn, "rt_b_f64_add") ||
    al_equal(rtn, "rt_b_f64_sub") ||
    al_equal(rtn, "rt_b_f64_mul") ||
    al_equal(rtn, "rt_b_f64_div") ||
    al_equal(rtn, "rt_b_f64_sqrt") ||
    al_equal(rtn, "rt_b_f64_floor") ||
    al_equal(rtn, "rt_b_f64_ceil") ||
    al_equal(rtn, "rt_b_f64_trunc") ||
    al_equal(rtn, "rt_b_f64_vec_sum") ||
    al_equal(rtn, "rt_b_f64_vec_dot") ||
    al_equal(rtn, "rt_b_i64_vec_sum") ||
    al_equal(rtn, "rt_b_i32_vec_sum") ||
    al_equal(rtn, "rt_b_u8_vec_sum") ||
    al_equal(rtn, "rt_b_bytes_byte") ||
    al_equal(rtn, "rt_b_bytes_u16_at") ||
    al_equal(rtn, "rt_b_bytes_u32_at") ||
    al_equal(rtn, "rt_b_bytes_u56_at") ||
    al_equal(rtn, "rt_b_bytes_u64_at") ||
    al_equal(rtn, "rt_b_bytes_i64_at") ||
    al_equal(rtn, "rt_b_length") ||
    al_equal(rtn, "rt_b_len") ||
    al_equal(rtn, "rt_b_string_length") ||
    al_equal(rtn, "rt_b_vec_len") ||
    al_equal(rtn, "rt_b_map_len") ||
    al_equal(rtn, "rt_b_slice_len") ||
    al_equal(rtn, "rt_b_char_code") ||
    al_equal(rtn, "rt_b_char_code_at") ||
    al_equal(rtn, "rt_b_i64_popcnt") ||
    al_equal(rtn, "rt_b_i64_ctz") ||
    al_equal(rtn, "rt_b_i64_clz") ||
    al_string_eq_at(rtn, int64_t{0}, "rt_b_fx") ||
    al_string_eq_at(rtn, int64_t{0}, "rt_b_u64"));
}

/// Check whether every incoming edge argument at parameter index `pos` of block `bname` is numeric (`xa-air-h2l-op-is-num-p`).
// local
[[nodiscard]] AlVal xa_air_h2l_phi_edges_num_p(auto ops, auto bname, auto pos, auto valtbl, auto blocks, auto kmap, auto fuel, auto seen_any) {
  if (al_is_null(ops)) {
    return seen_any;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("blk-ref")) &&
    al_equal(xa_air_v_op_arg1(al_head(ops)), bname)) {
    const auto ea = xa_air_v_op_arg2(al_head(ops));
    if ((pos < xa_list_len(ea)) &&
      al_truthy(xa_air_h2l_op_is_num_p(al_nth(pos, ea), valtbl, blocks, kmap, fuel))) {
      return xa_air_h2l_phi_edges_num_p(al_tail(ops), bname, pos, valtbl, blocks, kmap, fuel, true);
    } else {
      return al_sym("fail");
    }
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("sw-arm"))) {
    return xa_air_h2l_phi_edges_num_p(
      al_cons(al_nth(int64_t{2}, al_head(ops)), al_tail(ops)),
      bname,
      pos,
      valtbl,
      blocks,
      kmap,
      fuel,
      seen_any
    );
  } else {
    return xa_air_h2l_phi_edges_num_p(
      al_tail(ops),
      bname,
      pos,
      valtbl,
      blocks,
      kmap,
      fuel,
      seen_any
    );
  }
}

/// Scan blocks `b..nb-1` checking that every incoming edge to block `bname` passes a numeric arg at `pos`.
// local
[[nodiscard]] AlVal xa_air_h2l_phi_blks_num_p(auto blocks, auto b, auto nb, auto bname, auto pos, auto valtbl, auto kmap, auto fuel, auto seen_any) {
  if (b >= nb) {
    return seen_any;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
    const auto r = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return seen_any;
      } else {
        return xa_air_h2l_phi_edges_num_p(
          xa_air_term_args(tm),
          bname,
          pos,
          valtbl,
          blocks,
          kmap,
          fuel,
          seen_any
        );
      }
    }();
    if (al_eq(r, al_sym("fail"))) {
      return nullptr;
    } else {
      return xa_air_h2l_phi_blks_num_p(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        bname,
        pos,
        valtbl,
        kmap,
        fuel,
        r
      );
    }
  }
}

/// Return 0-based index of parameter `vn` in `bparams`, or -1 if absent.
// local
[[nodiscard]] AlVal xa_air_h2l_bparam_pos(auto bparams, auto vn, auto i) {
  if (al_is_null(bparams)) {
    return int64_t{-1};
  } else if (al_equal(xa_air_v_param_name(al_head(bparams)), vn)) {
    return i;
  } else {
    return xa_air_h2l_bparam_pos(al_tail(bparams), vn, al_fx_add(i, int64_t{1}));
  }
}

/// True when AIR-H operand `opnd` is statically guaranteed to be an integer or f64 (never a string).
// local
[[nodiscard]] AlVal xa_air_h2l_op_is_num_p(auto opnd, auto valtbl, auto blocks, auto kmap, auto fuel) {
  const auto tg = xa_air_v_op_tag(opnd);
  if (al_eq(tg, al_sym("imm-i")) || al_eq(tg, al_sym("imm-f"))) {
    return true;
  } else if (!(al_eq(tg, al_sym("var")))) {
    return nullptr;
  } else {
    const auto vn = xa_air_v_op_arg1(opnd);
    const auto km = al_if(al_is_null(kmap), [&]() { return nullptr; }, [&]() { return al_get(kmap, vn); });
    const auto ve = xa_air_v_val_entry(vn, valtbl);
    if (al_equal(km, "fix") || al_equal(km, "f64") || al_equal(km, "bigint")) {
      return true;
    } else if (al_is_null(ve)) {
      return nullptr;
    } else if (al_truthy([&]() -> AlVal {
      const auto kk = xa_air_h2l_op_known_kind(opnd, kmap, valtbl, blocks);
      return al_or(
        al_equal(kk, "fix"),
        [&]() -> AlVal {
          return al_or(
            al_equal(kk, "f64"),
            [&]() -> AlVal {
              return al_or(
                al_equal(kk, "bigint"),
                [&]() -> AlVal {
                  return xa_air_v_has_fact_p(al_nth(int64_t{2}, ve), "fix");
                }
              );
            }
          );
        }
      );
    }())) {
      return true;
    } else if (al_is_int(al_nth(int64_t{3}, ve)) &&
      (al_nth(int64_t{3}, ve) >= int64_t{0}) &&
      al_is_int(al_nth(int64_t{4}, ve)) &&
      (al_nth(int64_t{4}, ve) >= int64_t{0}) &&
      (!al_is_null(blocks)) &&
      (al_nth(int64_t{3}, ve) < al_len(blocks))) {
      const auto ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, al_nth(int64_t{3}, ve))), al_nth(int64_t{4}, ve));
      const auto op = al_str(xa_air_inst_op(ins));
      const auto ias = xa_air_inst_args(ins);
      if (al_equal(op, "h.add") ||
        al_equal(op, "h.sub") ||
        al_equal(op, "h.mul") ||
        al_equal(op, "h.div") ||
        al_equal(op, "h.mod") ||
        al_equal(op, "h.f64.box") ||
        al_equal(op, "l.fix.word") ||
        al_string_eq_at(op, int64_t{0}, "h.fx.")) {
        return true;
      } else if (al_equal(op, "h.const") &&
        al_is_pair(ias) &&
        (al_eq(xa_air_v_op_tag(al_head(ias)), al_sym("imm-i")) ||
          al_eq(xa_air_v_op_tag(al_head(ias)), al_sym("imm-f")))) {
        return true;
      } else if (al_equal(op, "call.rt") &&
        al_is_pair(ias) &&
        al_eq(xa_air_v_op_tag(al_head(ias)), al_sym("imm-sym"))) {
        return xa_air_h2l_rt_num_ret_p(al_str(xa_air_v_op_arg1(al_head(ias))));
      } else if (al_equal(op, "l.select") && (fuel > int64_t{0}) && (xa_list_len(ias) == int64_t{3})) {
        return xa_air_h2l_select_num_p(
          al_nth(int64_t{1}, ias),
          al_nth(int64_t{2}, ias),
          valtbl,
          blocks,
          kmap,
          al_fx_sub(fuel, int64_t{1})
        );
      } else if ((al_equal(op, "h.refine") || al_equal(op, "h.check")) &&
        (fuel > int64_t{0}) &&
        al_is_pair(ias)) {
        return xa_air_h2l_op_is_num_p(
          al_if(al_equal(op, "h.check"), [&]() { return al_nth(int64_t{1}, ias); }, [&]() { return al_nth(int64_t{0}, ias); }),
          valtbl,
          blocks,
          kmap,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return nullptr;
      }
    } else if ((fuel > int64_t{0}) &&
      al_is_int(al_nth(int64_t{3}, ve)) &&
      (al_nth(int64_t{3}, ve) > int64_t{0}) &&
      (al_nth(int64_t{4}, ve) < int64_t{0}) &&
      (!al_is_null(blocks)) &&
      (al_nth(int64_t{3}, ve) < al_len(blocks))) {
      const auto blk = al_vec_ref(blocks, al_nth(int64_t{3}, ve));
      const auto pos = xa_air_h2l_bparam_pos(xa_air_blk_params(blk), vn, int64_t{0});
      return al_and(
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))),
        [&]() -> AlVal {
          return al_and(
            (pos >= int64_t{0}),
            [&]() -> AlVal {
              return xa_air_h2l_phi_blks_num_p(
                blocks,
                int64_t{0},
                al_len(blocks),
                xa_air_blk_name(blk),
                pos,
                valtbl,
                kmap,
                al_fx_sub(fuel, int64_t{1}),
                nullptr
              );
            }
          );
        }
      );
    } else {
      return nullptr;
    }
  }
}

/// Non-self-recursive helper checking both arms of `l.select` are numeric (keeps `xa-air-h2l-op-is-num-p` Stage-0 tail-only).
// local
[[nodiscard]] AlVal xa_air_h2l_select_num_p(auto a, auto b, auto valtbl, auto blocks, auto kmap, auto fuel) {
  return al_and(
    xa_air_h2l_op_is_num_p(a, valtbl, blocks, kmap, fuel),
    [&]() -> AlVal {
      return xa_air_h2l_op_is_num_p(b, valtbl, blocks, kmap, fuel);
    }
  );
}

/// Lower `rt_b_f64_{add,sub,mul,div}` into inline unbox + `l.fadd/fsub/fmul/fdiv` + box (eliding
/// guards/boxing when proven safe), with cold runtime fallback.
[[nodiscard]] AlVal xa_air_h2l_emit_f64_bin(auto lop, auto rtn, auto a_op, auto b_op, auto ka, auto kb, auto dst, auto facts, auto attrs, auto st) {
  const auto ka1 = al_or(
    ka,
    [&]() -> AlVal {
      return (!(al_is_null(xa_air_h2l_lookup_unboxed_f64(a_op, st))));
    }
  );
  const auto kb1 = al_or(
    kb,
    [&]() -> AlVal {
      return (!(al_is_null(xa_air_h2l_lookup_unboxed_f64(b_op, st))));
    }
  );
  if (al_truthy(ka1) && al_truthy(kb1)) {
    const auto src = xa_air_h2l_st_src(st);
    const auto ar = xa_air_h2l_unbox_f64_chk(a_op, true, nullptr, src, st);
    const auto br = xa_air_h2l_unbox_f64_chk(b_op, true, nullptr, src, al_tail(ar));
    const auto vr = xa_air_h2l_emit_fresh(
      "f64",
      lop,
      al_list(al_list(al_sym("var"), al_head(ar)), al_list(al_sym("var"), al_head(br))),
      al_tail(br)
    );
    return al_tail(xa_air_h2l_box_f64_to(al_head(vr), dst, facts, attrs, al_tail(vr)));
  } else {
    const auto src = xa_air_h2l_st_src(st);
    const auto brs = xa_air_h2l_fresh_blk(st);
    const auto sblk = al_head(brs);
    const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
    const auto jblk = al_head(brj);
    const auto ar = xa_air_h2l_unbox_f64_chk(a_op, ka1, sblk, src, al_tail(brj));
    const auto br = xa_air_h2l_unbox_f64_chk(b_op, kb1, sblk, src, al_tail(ar));
    const auto vr = xa_air_h2l_emit_fresh(
      "f64",
      lop,
      al_list(al_list(al_sym("var"), al_head(ar)), al_list(al_sym("var"), al_head(br))),
      al_tail(br)
    );
    const auto bxr = xa_air_h2l_box_f64_to(al_head(vr), nullptr, nullptr, nullptr, al_tail(vr));
    const auto st1 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(bxr)), src),
      al_tail(bxr)
    );
    const auto st2 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st1);
    const auto svr = xa_air_h2l_emit_fresh(
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), rtn), a_op, b_op),
      st2
    );
    const auto st3 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(svr)), src),
      al_tail(svr)
    );
    return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st3);
  }
}

/// Map unary boxed f64 runtime builtin name to its AIR-L opcode, or nil.
[[nodiscard]] AlVal xa_air_h2l_f64_un_lop(auto rtn) {
  if (al_equal(rtn, "rt_b_f64_sqrt")) {
    return "l.fsqrt";
  } else if (al_equal(rtn, "rt_b_f64_floor")) {
    return "l.ffloor";
  } else if (al_equal(rtn, "rt_b_f64_ceil")) {
    return "l.fceil";
  } else if (al_equal(rtn, "rt_b_f64_trunc")) {
    return "l.ftrunc";
  } else {
    return nullptr;
  }
}

/// Lower unary f64 builtins (`rt_b_f64_{sqrt,floor,ceil,trunc}`) into inline unbox + AIR-L op + box with fallback.
[[nodiscard]] AlVal xa_air_h2l_emit_f64_unop(auto lop, auto rtn, auto a_op, auto ka, auto dst, auto facts, auto attrs, auto st) {
  const auto ka1 = al_or(
    ka,
    [&]() -> AlVal {
      return (!(al_is_null(xa_air_h2l_lookup_unboxed_f64(a_op, st))));
    }
  );
  if (al_truthy(ka1)) {
    const auto ar = xa_air_h2l_unbox_f64_chk(a_op, true, nullptr, xa_air_h2l_st_src(st), st);
    const auto vr = xa_air_h2l_emit_fresh(
      "f64",
      lop,
      al_list(al_list(al_sym("var"), al_head(ar))),
      al_tail(ar)
    );
    return al_tail(xa_air_h2l_box_f64_to(al_head(vr), dst, facts, attrs, al_tail(vr)));
  } else {
    const auto src = xa_air_h2l_st_src(st);
    const auto brs = xa_air_h2l_fresh_blk(st);
    const auto sblk = al_head(brs);
    const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
    const auto jblk = al_head(brj);
    const auto ar = xa_air_h2l_unbox_f64_chk(a_op, nullptr, sblk, src, al_tail(brj));
    const auto vr = xa_air_h2l_emit_fresh(
      "f64",
      lop,
      al_list(al_list(al_sym("var"), al_head(ar))),
      al_tail(ar)
    );
    const auto bxr = xa_air_h2l_box_f64_to(al_head(vr), nullptr, nullptr, nullptr, al_tail(vr));
    const auto st1 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(bxr)), src),
      al_tail(bxr)
    );
    const auto st2 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st1);
    const auto svr = xa_air_h2l_emit_fresh(
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), rtn), a_op),
      st2
    );
    const auto st3 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(svr)), src),
      al_tail(svr)
    );
    return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st3);
  }
}

/// Lower `rt_b_f64_{lt,gt,eq}` into inline unbox + `l.fcmp` + `l.select` of `t`/`nil`, with cold runtime
/// fallback on non-f64 inputs.
[[nodiscard]] AlVal xa_air_h2l_emit_f64_cmp(auto pred, auto rtn, auto a_op, auto b_op, auto ka, auto kb, auto dst, auto st) {
  const auto ka1 = al_or(
    ka,
    [&]() -> AlVal {
      return (!(al_is_null(xa_air_h2l_lookup_unboxed_f64(a_op, st))));
    }
  );
  const auto kb1 = al_or(
    kb,
    [&]() -> AlVal {
      return (!(al_is_null(xa_air_h2l_lookup_unboxed_f64(b_op, st))));
    }
  );
  if (al_truthy(ka1) && al_truthy(kb1)) {
    const auto src = xa_air_h2l_st_src(st);
    const auto ar = xa_air_h2l_unbox_f64_chk(a_op, true, nullptr, src, st);
    const auto br = xa_air_h2l_unbox_f64_chk(b_op, true, nullptr, src, al_tail(ar));
    const auto cr = xa_air_h2l_emit_fresh(
      "b1",
      "l.fcmp",
      al_list(
        al_list(al_sym("imm-sym"), pred),
        al_list(al_sym("var"), al_head(ar)),
        al_list(al_sym("var"), al_head(br))
      ),
      al_tail(br)
    );
    const auto tvr = xa_air_h2l_emit_fresh("val", "h.const", al_list(al_list(al_sym("imm-t"))), al_tail(cr));
    const auto nvr = xa_air_h2l_emit_fresh(
      "val",
      "h.const",
      al_list(al_list(al_sym("imm-nil"))),
      al_tail(tvr)
    );
    return xa_air_h2l_emit_dst(
      dst,
      "val",
      "l.select",
      al_list(
        al_list(al_sym("var"), al_head(cr)),
        al_list(al_sym("var"), al_head(tvr)),
        al_list(al_sym("var"), al_head(nvr))
      ),
      nullptr,
      al_tail(nvr)
    );
  } else {
    const auto src = xa_air_h2l_st_src(st);
    const auto brs = xa_air_h2l_fresh_blk(st);
    const auto sblk = al_head(brs);
    const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
    const auto jblk = al_head(brj);
    const auto ar = xa_air_h2l_unbox_f64_chk(a_op, ka1, sblk, src, al_tail(brj));
    const auto br = xa_air_h2l_unbox_f64_chk(b_op, kb1, sblk, src, al_tail(ar));
    const auto cr = xa_air_h2l_emit_fresh(
      "b1",
      "l.fcmp",
      al_list(
        al_list(al_sym("imm-sym"), pred),
        al_list(al_sym("var"), al_head(ar)),
        al_list(al_sym("var"), al_head(br))
      ),
      al_tail(br)
    );
    const auto tvr = xa_air_h2l_emit_fresh("val", "h.const", al_list(al_list(al_sym("imm-t"))), al_tail(cr));
    const auto nvr = xa_air_h2l_emit_fresh(
      "val",
      "h.const",
      al_list(al_list(al_sym("imm-nil"))),
      al_tail(tvr)
    );
    const auto selr = xa_air_h2l_emit_fresh(
      "val",
      "l.select",
      al_list(
        al_list(al_sym("var"), al_head(cr)),
        al_list(al_sym("var"), al_head(tvr)),
        al_list(al_sym("var"), al_head(nvr))
      ),
      al_tail(nvr)
    );
    const auto st1 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(selr)), src),
      al_tail(selr)
    );
    const auto st2 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st1);
    const auto svr = xa_air_h2l_emit_fresh(
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), rtn), a_op, b_op),
      st2
    );
    const auto st3 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(svr)), src),
      al_tail(svr)
    );
    return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st3);
  }
}

/// Lower `h.f64.unbox` by forwarding a cached unboxed `f64`, loading offset 3 for known f64, or guarding
/// with cold `rt_f64_unbox` fallback.
[[nodiscard]] AlVal xa_air_h2l_emit_f64_unbox(auto x_op, auto known_f64, auto dst, auto st) {
  const auto uv = xa_air_h2l_lookup_unboxed_f64(x_op, st);
  if ((!al_is_null(uv)) &&
    (!al_is_null(dst)) &&
    al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_localf(st)))) {
    return xa_air_h2l_st_set_subst(st, xa_sb_put(dst, uv, xa_air_h2l_st_subst(st)));
  } else if (!al_is_null(uv)) {
    return xa_air_h2l_emit_dst(
      dst,
      "f64",
      "l.fsub",
      al_list(al_list(al_sym("var"), uv), al_list(al_sym("imm-f"), "0.0")),
      nullptr,
      st
    );
  } else if (al_truthy(known_f64)) {
    return xa_air_h2l_emit_dst(
      dst,
      "f64",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "f64"), x_op, al_list(al_sym("imm-i"), int64_t{3})),
      nullptr,
      st
    );
  } else {
    const auto src = xa_air_h2l_st_src(st);
    const auto brs = xa_air_h2l_fresh_blk(st);
    const auto sblk = al_head(brs);
    const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
    const auto jblk = al_head(brj);
    const auto fr = xa_air_h2l_unbox_f64_chk(x_op, nullptr, sblk, src, al_tail(brj));
    const auto st1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(fr)), src), al_tail(fr));
    const auto st2 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st1);
    const auto svr = xa_air_h2l_emit_fresh(
      "f64",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_f64_unbox"), x_op),
      st2
    );
    const auto st3 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(svr)), src),
      al_tail(svr)
    );
    return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "f64", nullptr)), nullptr, st3);
  }
}

/// Re-box an `i64` index operand back to `val` before lowering container ops (`h.vec.ref`/`set`,
/// `h.str.byte`) to runtime fallback calls.
[[nodiscard]] AlVal xa_air_h2l_box_i64_idx_op(auto op, auto args, auto valtbl, auto st) {
  if ((al_equal(op, "h.vec.ref") ||
      al_equal(op, "h.vec.set") ||
      al_equal(op, "h.vec.set.reuse") ||
      al_equal(op, "h.str.byte")) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "i64")) {
    const auto br = xa_air_h2l_box_i64_idx(al_nth(int64_t{1}, args), st);
    const auto vop = al_head(br);
    const auto nargs = al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return al_cons(al_nth(int64_t{0}, args), al_cons(vop, al_tail(al_tail(args)))); }, [&]() { return al_list(al_nth(int64_t{0}, args), vop); });
    return al_cons(nargs, al_tail(br));
  } else {
    return al_cons(args, st);
  }
}

/// Ensure FBIP in-place reuse ops (`*.reuse`) retain a `("reuse" t)` attribute when lowered to `call.rt`.
[[nodiscard]] AlVal xa_air_h2l_reuse_attrs(auto op, auto attrs) {
  if ((al_equal(op, "h.vec.set.reuse") ||
      al_equal(op, "h.map.put.reuse") ||
      al_equal(op, "h.rev.reuse")) &&
    al_is_null(xa_air_v_get_attr(attrs, "reuse")) &&
    (!(al_truthy(xa_air_v_in_list_p("reuse", attrs))))) {
    return al_cons(al_list("reuse", true), attrs);
  } else {
    return attrs;
  }
}

/// Extract a compile-time non-negative index within `[0, max-k]` from an `i64` immediate or constant
/// fixnum for direct-offset loads.
[[nodiscard]] AlVal xa_air_h2l_const_nonneg_idx(auto idx_op, auto is_i64, auto b_const, auto max_k) {
  if (al_truthy(is_i64)) {
    if (al_eq(xa_air_v_op_tag(idx_op), al_sym("imm-i"))) {
      const auto k = xa_air_v_op_arg1(idx_op);
      if (al_is_int(k) && (!al_is_f64(k)) && (k >= int64_t{0}) && (k <= max_k)) {
        return k;
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if ((!al_is_null(b_const)) && (al_tail(b_const) >= int64_t{0}) && (al_tail(b_const) <= max_k)) {
    return al_tail(b_const);
  } else {
    return nullptr;
  }
}

/// Lower `rt_b_f64_to_str` to `rt_f64_to_str_raw` when the input is an unboxed/known f64 or known fixnum,
/// avoiding intermediate boxing.
[[nodiscard]] AlVal xa_air_h2l_emit_f64_to_str(auto ins, auto args, auto orig_args, auto dsts, auto facts, auto attrs, auto kmap, auto kfix1, auto b_const, auto src, auto st) {
  const auto a0 = al_nth(int64_t{1}, args);
  const auto oa0 = al_if((al_is_pair(orig_args) && al_is_pair(al_tail(orig_args))), [&]() { return al_nth(int64_t{1}, orig_args); }, [&]() { return a0; });
  const auto uv = xa_air_h2l_lookup_unboxed_f64(a0, st);
  const auto kf = al_or(
    xa_air_h2l_op_is_kind_p(oa0, kmap, "f64"),
    [&]() -> AlVal {
      return xa_air_h2l_op_is_kind_p(a0, kmap, "f64");
    }
  );
  if (!al_is_null(uv)) {
    return xa_air_h2l_emit_facts(
      dsts,
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_f64_to_str_raw"), al_list(al_sym("var"), uv)),
      facts,
      attrs,
      st
    );
  } else if (al_truthy(kf)) {
    const auto fr = xa_air_h2l_emit_fresh(
      "f64",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "f64"), a0, al_list(al_sym("imm-i"), int64_t{3})),
      st
    );
    return xa_air_h2l_emit_facts(
      dsts,
      "call.rt",
      al_list(
        al_list(al_sym("imm-sym"), "rt_f64_to_str_raw"),
        al_list(al_sym("var"), al_head(fr))
      ),
      facts,
      attrs,
      al_tail(fr)
    );
  } else if (al_truthy(kfix1)) {
    const auto fr = [&]() -> AlVal {
      if (!al_is_null(b_const)) {
        return xa_air_h2l_emit_fresh(
          "f64",
          "l.cvt.f64.i64",
          al_list(al_list(al_sym("imm-i"), al_tail(b_const))),
          st
        );
      } else {
        const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(a0), st);
        const auto sr = xa_air_h2l_emit_fresh(
          "i64",
          "l.sar",
          al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{3})),
          al_tail(wr)
        );
        return xa_air_h2l_emit_fresh(
          "f64",
          "l.cvt.f64.i64",
          al_list(al_list(al_sym("var"), al_head(sr))),
          al_tail(sr)
        );
      }
    }();
    return xa_air_h2l_emit_facts(
      dsts,
      "call.rt",
      al_list(
        al_list(al_sym("imm-sym"), "rt_f64_to_str_raw"),
        al_list(al_sym("var"), al_head(fr))
      ),
      facts,
      attrs,
      al_tail(fr)
    );
  } else {
    return xa_air_h2l_emit_inst(
      xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs),
      st
    );
  }
}

/// True when the H->L kind map proves variable `x-op` is an `f64` or a fixnum, the exact kinds a `h.check` of that kind
/// tests (its result is already substituted by its source): the same map licenses every consumer's unchecked fast path,
/// and an inlined `f64` helper's parameter guard on a typed-vector element read is the case AIR-H facts cannot see.
[[nodiscard]] AlVal xa_air_h2l_check_known_p(auto kind, auto x_op, auto kmap) {
  return (al_eq(xa_air_v_op_tag(x_op), al_sym("var")) &&
    (al_equal(kind, "f64") || al_equal(kind, "fix")) &&
    al_equal(xa_sb_get_val(xa_air_v_op_arg1(x_op), kmap), kind));
}

/// Dispatch one AIR-H instruction via O(1) flat-vector field reads; forward unchanged instructions verbatim.
[[nodiscard]] AlVal xa_air_h2l_inst(auto ins, auto valtbl, auto blocks, auto st) {
  const auto isv = al_is_vec(ins);
  const auto dsts = al_if(al_truthy(isv), [&]() { return al_at_c<1>(ins); }, [&]() { return xa_air_inst_dsts(ins); });
  const auto op0 = al_if(al_truthy(isv), [&]() { return al_at_c<2>(ins); }, [&]() { return xa_air_inst_op(ins); });
  const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
  const auto src = al_if(al_truthy(isv), [&]() { return al_at_c<5>(ins); }, [&]() { return xa_air_inst_src(ins); });
  const auto c0st = al_at_c<5>(st);
  const auto st0 = al_if(al_eq(al_at_c<3>(c0st), src), [&]() { return st; }, [&]() { return xa_air_h2l_st_set_src(st, src); });
  const auto vs = xa_air_h2l_st_vs(st0);
  const auto action = al_if(al_is_null(vs), [&]() { return nullptr; }, [&]() { return xa_air_h2l_vs_action(dsts, vs); });
  if (al_eq(action, al_sym("skip"))) {
    return st0;
  } else if (!al_is_null(action)) {
    return xa_air_h2l_emit_dst(
      al_head(al_head(dsts)),
      "b1",
      "l.eq",
      al_list(
        al_list(al_sym("imm-i"), int64_t{0}),
        al_list(al_sym("imm-i"), (al_eq(action, true) ? int64_t{0} : int64_t{1}))
      ),
      nullptr,
      st0
    );
  } else {
    const auto orig_args = al_if(al_truthy(isv), [&]() { return al_at_c<3>(ins); }, [&]() { return xa_air_inst_args(ins); });
    const auto subst = al_at_c<2>(al_at_c<5>(st0));
    const auto args = al_if((al_is_null(orig_args) || (al_len(subst) == int64_t{0})), [&]() { return orig_args; }, [&]() { return xa_air_h2l_subst_scan(orig_args, orig_args, subst); });
    const auto c0 = al_if((al_len(op) > int64_t{0}), [&]() { return al_at_c<0>(op); }, [&]() { return int64_t{0}; });
    if ((c0 == int64_t{104}) && al_equal(op, "h.const")) {
      const auto st1 = xa_air_h2l_emit_inst(ins, st0);
      if (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-data"))) {
        return xa_air_h2l_f64_const_raw(dsts, args, st1);
      } else {
        return st1;
      }
    } else if ((c0 == int64_t{99}) && al_equal(op, "call")) {
      const auto a0 = al_if(al_truthy(isv), [&]() { return al_at_c<6>(ins); }, [&]() { return xa_air_inst_attrs(ins); });
      const auto gc = xa_air_h2l_getor_callee(args, dsts, a0, valtbl, blocks, st0);
      if (!al_is_null(gc)) {
        return xa_air_h2l_lower_get_or(gc, dsts, args, a0, st0);
      } else {
        const auto a1 = al_if(((!al_is_null(a0)) && (!(al_is_null(xa_air_v_get_attr(a0, "bmask"))))), [&]() { return xa_air_h2l_drop_attr(a0, "bmask"); }, [&]() { return a0; });
        return xa_air_h2l_emit_inst(
          [&]() -> AlVal {
            if (al_eq(args, orig_args) && al_eq(a1, a0)) {
              return ins;
            } else {
              return xa_air_mk_inst(
                dsts,
                op0,
                args,
                al_if(al_truthy(isv), [&]() { return al_at_c<4>(ins); }, [&]() { return xa_air_inst_facts(ins); }),
                src,
                a1
              );
            }
          }(),
          st0
        );
      }
    } else if (((c0 == int64_t{108}) && al_string_eq_at(op, int64_t{0}, "l.")) ||
      ((c0 == int64_t{99}) && al_equal(op, "call.clo"))) {
      return xa_air_h2l_emit_inst(
        [&]() -> AlVal {
          if (al_eq(args, orig_args)) {
            return ins;
          } else {
            return xa_air_mk_inst(
              dsts,
              op0,
              args,
              al_if(al_truthy(isv), [&]() { return al_at_c<4>(ins); }, [&]() { return xa_air_inst_facts(ins); }),
              src,
              al_if(al_truthy(isv), [&]() { return al_at_c<6>(ins); }, [&]() { return xa_air_inst_attrs(ins); })
            );
          }
        }(),
        st0
      );
    } else {
      return xa_air_h2l_inst_h(
        ins,
        op0,
        op,
        dsts,
        orig_args,
        args,
        al_if(al_truthy(isv), [&]() { return al_at_c<4>(ins); }, [&]() { return xa_air_inst_facts(ins); }),
        src,
        al_if(al_truthy(isv), [&]() { return al_at_c<6>(ins); }, [&]() { return xa_air_inst_attrs(ins); }),
        subst,
        valtbl,
        blocks,
        st0
      );
    }
  }
}

/// After an `h.const` of an interned `f64` datum, materialize its raw IEEE-754 bits once with an `l.bitcast` of the
/// exact pattern (`-0.0` keeps its sign bit; a NaN keeps the load) and record them in `f64-unbox-map`: every inline f64
/// consumer the definition dominates uses that register instead of loading through the boxed constant, which DCE then
/// drops when nothing needs the box.
[[nodiscard]] AlVal xa_air_h2l_f64_const_raw(auto dsts, auto args, auto st) {
  const auto a = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
  const auto fv = [&]() -> AlVal {
    if (al_eq(xa_air_v_op_tag(a), al_sym("imm-data")) &&
      al_is_pair(dsts) &&
      al_is_null(al_tail(dsts))) {
      return xa_sb_get_val(al_cat("$f:", al_str(xa_air_v_op_arg1(a))), xa_air_h2l_st_dkmap(st));
    } else {
      return nullptr;
    }
  }();
  if ((!al_is_f64(fv)) || (!(fv == fv))) {
    return st;
  } else {
    const auto r = xa_air_h2l_emit_fresh(
      "f64",
      "l.bitcast",
      al_list(
        al_list(al_sym("imm-type"), "f64"),
        al_list(al_sym("imm-i"), xa_be_a64_f64_to_bits(fv))
      ),
      st
    );
    return xa_air_h2l_st_set_f64map(
      al_tail(r),
      xa_sb_put(al_head(al_head(dsts)), al_head(r), xa_air_h2l_st_f64map(al_tail(r)))
    );
  }
}

/// Lower simple H-ops before handing arithmetic and runtime specializations to the slow dispatch.
// local
[[nodiscard]] AlVal xa_air_h2l_inst_h(auto ins, auto op0, auto op, auto dsts, auto orig_args, auto args, auto facts, auto src, auto attrs, auto subst, auto valtbl, auto blocks, auto st0) {
  if (al_equal(op, "h.refine")) {
    const auto a0 = al_nth(int64_t{0}, args);
    if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
      al_is_pair(dsts) &&
      al_is_null(xa_sb_get_val(al_head(al_head(dsts)), subst))) {
      return xa_air_h2l_emit_inst(
        al_if(al_eq(args, orig_args), [&]() { return ins; }, [&]() { return xa_air_mk_inst(dsts, op0, args, facts, src, attrs); }),
        st0
      );
    } else if (al_eq(xa_air_v_op_tag(a0), al_sym("var"))) {
      return st0;
    } else {
      const auto d0ty = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_type(al_head(dsts)); }, [&]() { return nullptr; });
      const auto ty = al_if(al_is_null(d0ty), [&]() { return "val"; }, [&]() { return d0ty; });
      if (al_equal(ty, "i64")) {
        return xa_air_h2l_emit_facts(
          dsts,
          "l.add",
          al_list(a0, al_list(al_sym("imm-i"), int64_t{0})),
          facts,
          attrs,
          st0
        );
      } else {
        return xa_air_h2l_emit_facts(dsts, "h.const", al_list(a0), facts, attrs, st0);
      }
    }
  } else if (al_equal(op, "h.check") &&
    al_truthy(xa_air_h2l_check_known_p(
      xa_air_v_op_arg1(al_nth(int64_t{0}, args)),
      al_nth(int64_t{1}, args),
      xa_air_h2l_st_kmap(st0)
    ))) {
    return st0;
  } else if (al_equal(op, "h.check")) {
    const auto kind = xa_air_v_op_arg1(al_nth(int64_t{0}, args));
    const auto x_op = al_nth(int64_t{1}, args);
    const auto is_var = al_eq(xa_air_v_op_tag(x_op), al_sym("var"));
    const auto imr = al_if(al_truthy(is_var), [&]() { return al_cons(nullptr, st0); }, [&]() { return xa_air_h2l_emit_fresh("val", "h.const", al_list(x_op), st0); });
    const auto chk_op = al_if(al_truthy(is_var), [&]() { return x_op; }, [&]() { return al_list(al_sym("var"), al_head(imr)); });
    const auto ir = xa_air_h2l_emit_is(kind, chk_op, nullptr, al_tail(imr));
    const auto cvar = al_head(ir);
    const auto bro = xa_air_h2l_fresh_blk(al_tail(ir));
    const auto oblk = al_head(bro);
    const auto i64_p = al_equal(kind, "fix");
    const auto brt = al_if(al_truthy(i64_p), [&]() { return xa_air_h2l_fresh_blk(al_tail(bro)); }, [&]() { return xa_air_h2l_ensure_type_trap_blk("type", src, al_tail(bro)); });
    const auto tblk = al_head(brt);
    const auto st1 = [&]() -> AlVal {
      if (al_truthy(i64_p)) {
        [[maybe_unused]] const auto _x_th_1 = xa_air_h2l_close_blk(
          xa_air_h2l_br_term(cvar, oblk, nullptr, tblk, nullptr, src),
          al_tail(brt)
        );
        [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_emit_trap_blk_val(tblk, "i64", chk_op, src, _x_th_1);
        return xa_air_h2l_open_blk(oblk, nullptr, nullptr, _x_th_2);
      } else {
        [[maybe_unused]] const auto _x_th_1 = xa_air_h2l_close_blk(
          xa_air_h2l_br_term(cvar, oblk, nullptr, tblk, nullptr, src),
          al_tail(brt)
        );
        [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_finish_local_trap_blk("type", tblk, src, _x_th_1);
        return xa_air_h2l_open_blk(oblk, nullptr, nullptr, _x_th_2);
      }
    }();
    if (al_truthy(is_var)) {
      return st1;
    } else {
      return xa_air_h2l_emit_facts(dsts, "h.const", al_list(x_op), facts, attrs, st1);
    }
  } else if (al_equal(op, "h.null?")) {
    const auto dst = al_if(al_is_pair(dsts), [&]() { return al_nth(int64_t{0}, al_head(dsts)); }, [&]() { return nullptr; });
    const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(al_nth(int64_t{0}, args)), st0);
    return xa_air_h2l_emit_dst(
      dst,
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
      attrs,
      al_tail(wr)
    );
  } else if (al_equal(op, "h.eq") || al_equal(op, "h.ne")) {
    const auto dst = al_if(al_is_pair(dsts), [&]() { return al_nth(int64_t{0}, al_head(dsts)); }, [&]() { return nullptr; });
    const auto lcmp = (al_equal(op, "h.eq") ? "l.eq" : "l.ne");
    const auto ar = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(al_nth(int64_t{0}, args)), st0);
    const auto br = xa_air_h2l_emit_fresh(
      "i64",
      "l.val.bits",
      al_list(al_nth(int64_t{1}, args)),
      al_tail(ar)
    );
    return xa_air_h2l_emit_dst(
      dst,
      "b1",
      lcmp,
      al_list(al_list(al_sym("var"), al_head(ar)), al_list(al_sym("var"), al_head(br))),
      attrs,
      al_tail(br)
    );
  } else if (al_equal(op, "h.is")) {
    const auto dst = al_if(al_is_pair(dsts), [&]() { return al_nth(int64_t{0}, al_head(dsts)); }, [&]() { return nullptr; });
    const auto kind = xa_air_v_op_arg1(al_nth(int64_t{0}, args));
    const auto x_op = al_nth(int64_t{1}, args);
    return al_tail(xa_air_h2l_emit_is(kind, x_op, dst, st0));
  } else if (al_equal(op, "h.cons")) {
    return xa_air_h2l_emit_cons(
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      al_if(al_is_pair(dsts), [&]() { return al_nth(int64_t{0}, al_head(dsts)); }, [&]() { return nullptr; }),
      facts,
      attrs,
      st0
    );
  } else if (al_equal(op, "h.equal")) {
    const auto dst = al_if(al_is_pair(dsts), [&]() { return al_nth(int64_t{0}, al_head(dsts)); }, [&]() { return nullptr; });
    const auto has_a0 = al_is_pair(args);
    const auto has_a1 = al_and(has_a0, [&]() -> AlVal { return al_is_pair(al_tail(args)); });
    const auto dkm = xa_air_h2l_st_dkmap(st0);
    const auto kb1 = al_if(al_truthy(has_a1), [&]() { return xa_air_h2l_eqv_imm_bits(al_nth(int64_t{1}, args), valtbl, blocks); }, [&]() { return nullptr; });
    const auto kb0 = al_if((al_is_null(kb1) && al_truthy(has_a0)), [&]() { return xa_air_h2l_eqv_imm_bits(al_nth(int64_t{0}, args), valtbl, blocks); }, [&]() { return nullptr; });
    const auto s1 = al_if(al_truthy(has_a1), [&]() { return xa_air_h2l_short_str_const(al_nth(int64_t{1}, args), valtbl, blocks, dkm); }, [&]() { return nullptr; });
    const auto s0 = al_if((al_is_null(s1) && al_truthy(has_a0)), [&]() { return xa_air_h2l_short_str_const(al_nth(int64_t{0}, args), valtbl, blocks, dkm); }, [&]() { return nullptr; });
    if ((!al_is_null(kb1)) &&
      al_truthy(has_a0) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var"))) {
      const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(al_nth(int64_t{0}, args)), st0);
      return xa_air_h2l_emit_dst(
        dst,
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), kb1)),
        attrs,
        al_tail(wr)
      );
    } else if ((!al_is_null(kb0)) &&
      al_truthy(has_a1) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var"))) {
      const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(al_nth(int64_t{1}, args)), st0);
      return xa_air_h2l_emit_dst(
        dst,
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), kb0)),
        attrs,
        al_tail(wr)
      );
    } else if ((!al_is_null(s1)) &&
      al_truthy(has_a0) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
      al_truthy(xa_air_h2l_op_may_be_kind_p(
        al_nth(int64_t{0}, args),
        xa_air_h2l_st_kmap(st0),
        valtbl,
        blocks,
        "string"
      ))) {
      return xa_air_h2l_emit_equal_str(al_nth(int64_t{0}, args), s1, dst, st0);
    } else if ((!al_is_null(s0)) &&
      al_truthy(has_a1) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
      al_truthy(xa_air_h2l_op_may_be_kind_p(
        al_nth(int64_t{1}, args),
        xa_air_h2l_st_kmap(st0),
        valtbl,
        blocks,
        "string"
      ))) {
      return xa_air_h2l_emit_equal_str(al_nth(int64_t{1}, args), s0, dst, st0);
    } else {
      const auto srr = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        al_cons(al_list(al_sym("imm-sym"), "rt_b_equal"), args),
        st0
      );
      const auto swr = xa_air_h2l_emit_fresh(
        "i64",
        "l.val.bits",
        al_list(al_list(al_sym("var"), al_head(srr))),
        al_tail(srr)
      );
      return xa_air_h2l_emit_dst(
        dst,
        "b1",
        "l.ne",
        al_list(al_list(al_sym("var"), al_head(swr)), al_list(al_sym("imm-i"), int64_t{7})),
        attrs,
        al_tail(swr)
      );
    }
  } else if (al_equal(op, "h.car") || al_equal(op, "h.cdr")) {
    return xa_air_h2l_lower_car_cdr(op, dsts, orig_args, args, attrs, valtbl, blocks, st0);
  } else if (al_equal(op, "h.vec.new") && (xa_list_len(args) <= int64_t{12})) {
    return xa_air_h2l_emit_vec_new(
      args,
      al_if(al_is_pair(dsts), [&]() { return al_nth(int64_t{0}, al_head(dsts)); }, [&]() { return nullptr; }),
      facts,
      attrs,
      st0
    );
  } else {
    return xa_air_h2l_inst_slow(
      ins,
      op,
      dsts,
      orig_args,
      args,
      facts,
      src,
      attrs,
      valtbl,
      blocks,
      st0
    );
  }
}

/// Check the kind attribute and the operand's aliases before looking up its defining AIR instruction.
[[nodiscard]] AlVal xa_air_h2l_arg_fix_p(auto j, auto ak, auto orig_args, auto args, auto kmap, auto valtbl, auto blocks) {
  return al_or(
    al_equal(ak, "fix"),
    [&]() -> AlVal {
      return al_or(
        xa_air_h2l_op_is_kind_p(al_nth(j, orig_args), kmap, "fix"),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto a = al_nth(j, args);
            return al_or(
              xa_air_h2l_op_is_kind_p(a, kmap, "fix"),
              [&]() -> AlVal {
                return xa_air_h2l_op_known_fix_p(a, valtbl, blocks);
              }
            );
          }();
        }
      );
    }
  );
}

/// Choose the vector length fast path from known allocation, kind, or a published header.
// local
[[nodiscard]] AlVal xa_air_h2l_lower_vec_len_op(auto orig_args, auto args, auto valtbl, auto st0, auto kmap, auto dst, auto has_a0, auto ak0) {
  const auto kvn = al_or(
    xa_air_h2l_known_vec_new_p(al_nth(int64_t{0}, args), valtbl),
    [&]() -> AlVal {
      return xa_air_h2l_vs_plain_p(dst, st0);
    }
  );
  const auto kv = al_or(
    kvn,
    [&]() -> AlVal {
      return al_or(
        al_equal(ak0, "vec"),
        [&]() -> AlVal {
          return al_or(
            al_and(
              al_is_pair(orig_args),
              [&]() -> AlVal {
                return xa_air_h2l_op_is_kind_p(al_nth(int64_t{0}, orig_args), kmap, "vec");
              }
            ),
            [&]() -> AlVal {
              return al_or(
                al_and(
                  has_a0,
                  [&]() -> AlVal {
                    return xa_air_h2l_op_is_kind_p(al_nth(int64_t{0}, args), kmap, "vec");
                  }
                ),
                [&]() -> AlVal {
                  return al_and(
                    has_a0,
                    [&]() -> AlVal {
                      return (!(al_is_null(xa_air_h2l_vs_hdr_get(al_nth(int64_t{0}, args), st0))));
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
  return xa_air_h2l_emit_vec_len(al_nth(int64_t{0}, args), dst, kvn, kv, st0);
}

/// Resolve the vector and index facts, including normalized negative constant indices.
// local
[[nodiscard]] AlVal xa_air_h2l_lower_vec_ref_op(auto orig_args, auto args, auto valtbl, auto blocks, auto st0, auto kmap, auto dst, auto has_a0, auto ak0, auto ak1) {
  const auto is_i64 = al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "i64");
  const auto b_const = al_if(al_truthy(is_i64), [&]() { return nullptr; }, [&]() { return xa_air_h2l_const_fixnum(al_nth(int64_t{1}, args), valtbl, blocks); });
  const auto kfix1 = al_or(
    (!al_is_null(b_const)),
    [&]() -> AlVal {
      return xa_air_h2l_arg_fix_p(int64_t{1}, ak1, orig_args, args, kmap, valtbl, blocks);
    }
  );
  const auto cvi = xa_air_h2l_const_vec_info(al_nth(int64_t{0}, args), valtbl, blocks, st0);
  const auto kvn = al_or(
    (!al_is_null(cvi)),
    [&]() -> AlVal {
      return al_or(
        xa_air_h2l_known_vec_new_p(al_nth(int64_t{0}, args), valtbl),
        [&]() -> AlVal {
          return xa_air_h2l_vs_plain_p(dst, st0);
        }
      );
    }
  );
  const auto kv = al_or(
    kvn,
    [&]() -> AlVal {
      return al_or(
        al_equal(ak0, "vec"),
        [&]() -> AlVal {
          return al_or(
            al_and(
              al_is_pair(orig_args),
              [&]() -> AlVal {
                return xa_air_h2l_op_is_kind_p(al_nth(int64_t{0}, orig_args), kmap, "vec");
              }
            ),
            [&]() -> AlVal {
              return al_or(
                al_and(
                  has_a0,
                  [&]() -> AlVal {
                    return xa_air_h2l_op_is_kind_p(al_nth(int64_t{0}, args), kmap, "vec");
                  }
                ),
                [&]() -> AlVal {
                  return al_and(
                    has_a0,
                    [&]() -> AlVal {
                      return (!(al_is_null(xa_air_h2l_vs_hdr_get(al_nth(int64_t{0}, args), st0))));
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
  const auto ck0 = xa_air_h2l_const_nonneg_idx(
    al_nth(int64_t{1}, args),
    is_i64,
    b_const,
    int64_t{268435454}
  );
  const auto ck = al_if(al_is_null(ck0), [&]() { return xa_air_h2l_vs_negk(dst, st0); }, [&]() { return ck0; });
  const auto nn = xa_air_h2l_idx_nonneg_p(al_nth(int64_t{1}, args), ck, valtbl);
  const auto cvi_inb = al_and(
    (!al_is_null(cvi)),
    [&]() -> AlVal {
      return al_or(
        ((!al_is_null(ck)) && (ck < al_head(cvi))),
        [&]() -> AlVal {
          return al_and(
            xa_air_h2l_str_byte_idx_p(al_nth(int64_t{1}, args), valtbl),
            [&]() -> AlVal {
              return (al_head(cvi) >= int64_t{256});
            }
          );
        }
      );
    }
  );
  const auto cvi_fix = al_and((!al_is_null(cvi)), [&]() -> AlVal { return al_tail(cvi); });
  return xa_air_h2l_emit_vec_ref(
    al_nth(int64_t{0}, args),
    al_nth(int64_t{1}, args),
    is_i64,
    kfix1,
    nn,
    kvn,
    kv,
    ck,
    cvi_inb,
    cvi_fix,
    dst,
    st0
  );
}

/// Use a known string kind to omit the redundant length guard.
// local
[[nodiscard]] AlVal xa_air_h2l_lower_str_len_op(auto orig_args, auto args, auto st0, auto kmap, auto dst, auto has_a0, auto ak0) {
  const auto ks = al_or(
    al_equal(ak0, "string"),
    [&]() -> AlVal {
      return al_or(
        al_and(
          al_is_pair(orig_args),
          [&]() -> AlVal {
            return xa_air_h2l_op_is_kind_p(al_nth(int64_t{0}, orig_args), kmap, "string");
          }
        ),
        [&]() -> AlVal {
          return al_and(
            has_a0,
            [&]() -> AlVal {
              return xa_air_h2l_op_is_kind_p(al_nth(int64_t{0}, args), kmap, "string");
            }
          );
        }
      );
    }
  );
  return xa_air_h2l_emit_str_len(al_nth(int64_t{0}, args), dst, ks, st0);
}

/// Resolve string and byte-index facts before emitting the guarded byte load.
// local
[[nodiscard]] AlVal xa_air_h2l_lower_str_byte_op(auto orig_args, auto args, auto valtbl, auto blocks, auto st0, auto kmap, auto dst, auto has_a0, auto ak0, auto ak1) {
  const auto ks = al_or(
    al_equal(ak0, "string"),
    [&]() -> AlVal {
      return al_or(
        al_and(
          al_is_pair(orig_args),
          [&]() -> AlVal {
            return xa_air_h2l_op_is_kind_p(al_nth(int64_t{0}, orig_args), kmap, "string");
          }
        ),
        [&]() -> AlVal {
          return al_and(
            has_a0,
            [&]() -> AlVal {
              return xa_air_h2l_op_is_kind_p(al_nth(int64_t{0}, args), kmap, "string");
            }
          );
        }
      );
    }
  );
  const auto is_i64 = al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "i64");
  const auto b_const = al_if(al_truthy(is_i64), [&]() { return nullptr; }, [&]() { return xa_air_h2l_const_fixnum(al_nth(int64_t{1}, args), valtbl, blocks); });
  const auto kfix1 = al_or(
    (!al_is_null(b_const)),
    [&]() -> AlVal {
      return xa_air_h2l_arg_fix_p(int64_t{1}, ak1, orig_args, args, kmap, valtbl, blocks);
    }
  );
  const auto ck = xa_air_h2l_const_nonneg_idx(
    al_nth(int64_t{1}, args),
    is_i64,
    b_const,
    int64_t{2147483600}
  );
  return xa_air_h2l_emit_str_byte(
    al_nth(int64_t{0}, args),
    al_nth(int64_t{1}, args),
    is_i64,
    ks,
    kfix1,
    ck,
    dst,
    st0
  );
}

/// Dispatch `h.map.get` to its specialized 1-level inline HAMT fast path (`-O2` non-compact: symbol, fixnum,
/// short-string, or dynamic; `-O1`/`--wasm-compact`: symbol-only inline, delegating other keys to `rt_b_map_get_raw`).
// local
[[nodiscard]] AlVal xa_air_h2l_lower_map_get_op(auto orig_args, auto args, auto valtbl, auto blocks, auto st0, auto kmap, auto dst, auto has_a1, auto ak1) {
  const auto a1 = al_if(al_truthy(has_a1), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
  const auto oa1 = al_if((al_is_pair(orig_args) && al_is_pair(al_tail(orig_args))), [&]() { return al_nth(int64_t{1}, orig_args); }, [&]() { return nullptr; });
  const auto o2_p = xa_air_h2l_st_o2_p(st0);
  const auto ksym = al_or(
    al_equal(ak1, "symbol"),
    [&]() -> AlVal {
      return al_or(
        al_equal(ak1, "sym"),
        [&]() -> AlVal {
          return al_or(
            al_and(
              (!al_is_null(oa1)),
              [&]() -> AlVal {
                return al_or(
                  xa_air_h2l_op_is_kind_p(oa1, kmap, "symbol"),
                  [&]() -> AlVal {
                    return xa_air_h2l_op_is_kind_p(oa1, kmap, "sym");
                  }
                );
              }
            ),
            [&]() -> AlVal {
              return al_and(
                has_a1,
                [&]() -> AlVal {
                  return al_or(
                    xa_air_h2l_op_is_kind_p(a1, kmap, "symbol"),
                    [&]() -> AlVal {
                      return xa_air_h2l_op_is_kind_p(a1, kmap, "sym");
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
  const auto kfix = al_and(
    o2_p,
    [&]() -> AlVal {
      return al_and(
        (!al_truthy(ksym)),
        [&]() -> AlVal {
          return al_and(
            has_a1,
            [&]() -> AlVal {
              return al_or(
                al_equal(ak1, "fix"),
                [&]() -> AlVal {
                  return al_or(
                    (!(al_is_null(xa_air_h2l_const_fixnum(a1, valtbl, blocks)))),
                    [&]() -> AlVal {
                      return xa_air_h2l_arg_fix_p(int64_t{1}, ak1, orig_args, args, kmap, valtbl, blocks);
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
  const auto kstr = al_and(
    o2_p,
    [&]() -> AlVal {
      return al_and(
        (!al_truthy(ksym)),
        [&]() -> AlVal {
          return al_and(
            (!al_truthy(kfix)),
            [&]() -> AlVal {
              return al_and(
                has_a1,
                [&]() -> AlVal {
                  return al_or(
                    al_equal(ak1, "string"),
                    [&]() -> AlVal {
                      return al_or(
                        al_equal(ak1, "str"),
                        [&]() -> AlVal {
                          return al_or(
                            al_and(
                              (!al_is_null(oa1)),
                              [&]() -> AlVal {
                                return al_or(
                                  xa_air_h2l_op_is_kind_p(oa1, kmap, "string"),
                                  [&]() -> AlVal {
                                    return xa_air_h2l_op_is_kind_p(oa1, kmap, "str");
                                  }
                                );
                              }
                            ),
                            [&]() -> AlVal {
                              return al_or(
                                xa_air_h2l_op_is_kind_p(a1, kmap, "string"),
                                [&]() -> AlVal {
                                  return xa_air_h2l_op_is_kind_p(a1, kmap, "str");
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
  const auto may_id = al_and(
    o2_p,
    [&]() -> AlVal {
      return al_or(
        (!al_truthy(has_a1)),
        [&]() -> AlVal {
          return al_or(
            xa_air_h2l_op_may_be_kind_p(a1, kmap, valtbl, blocks, "symbol"),
            [&]() -> AlVal {
              return xa_air_h2l_op_may_be_kind_p(a1, kmap, valtbl, blocks, "fix");
            }
          );
        }
      );
    }
  );
  if (al_truthy(ksym)) {
    return xa_air_h2l_emit_map_get(al_nth(int64_t{0}, args), a1, true, dst, st0);
  } else if (al_truthy(kfix)) {
    return xa_air_h2l_emit_map_get_fix(al_nth(int64_t{0}, args), a1, dst, st0);
  } else if (al_truthy(kstr)) {
    return xa_air_h2l_emit_map_get_str(al_nth(int64_t{0}, args), a1, dst, st0);
  } else if (al_truthy(may_id)) {
    return xa_air_h2l_emit_map_get(al_nth(int64_t{0}, args), a1, nullptr, dst, st0);
  } else {
    return xa_air_h2l_emit_map_get_raw(al_nth(int64_t{0}, args), a1, dst, st0);
  }
}

/// Resolve the map receiver and symbol key facts of a runtime `has` call and lower it inline.
// local
[[nodiscard]] AlVal xa_air_h2l_lower_map_has_op(auto orig_args, auto args, auto st0, auto kmap, auto dst, auto ak1, auto ak2) {
  const auto oa = al_if((al_is_pair(orig_args) && (xa_list_len(orig_args) == int64_t{3})), [&]() { return orig_args; }, [&]() { return args; });
  const auto km = al_or(
    al_equal(ak1, "map"),
    [&]() -> AlVal {
      return al_or(
        xa_air_h2l_op_is_kind_p(al_nth(int64_t{1}, oa), kmap, "map"),
        [&]() -> AlVal {
          return xa_air_h2l_op_is_kind_p(al_nth(int64_t{1}, args), kmap, "map");
        }
      );
    }
  );
  const auto ks = al_or(
    al_equal(ak2, "symbol"),
    [&]() -> AlVal {
      return al_or(
        al_equal(ak2, "sym"),
        [&]() -> AlVal {
          return al_or(
            xa_air_h2l_op_is_kind_p(al_nth(int64_t{2}, oa), kmap, "symbol"),
            [&]() -> AlVal {
              return al_or(
                xa_air_h2l_op_is_kind_p(al_nth(int64_t{2}, oa), kmap, "sym"),
                [&]() -> AlVal {
                  return al_or(
                    xa_air_h2l_op_is_kind_p(al_nth(int64_t{2}, args), kmap, "symbol"),
                    [&]() -> AlVal {
                      return xa_air_h2l_op_is_kind_p(al_nth(int64_t{2}, args), kmap, "sym");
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
  return xa_air_h2l_emit_map_has(
    al_nth(int64_t{1}, args),
    al_nth(int64_t{2}, args),
    km,
    ks,
    dst,
    st0
  );
}

/// Reuse the raw f64 SSA value when it is a variable, otherwise call the boxer.
// local
[[nodiscard]] AlVal xa_air_h2l_lower_f64_box_op(auto dsts, auto args, auto facts, auto attrs, auto st0, auto dst) {
  const auto fv = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, args)); }, [&]() { return nullptr; });
  if (al_is_null(fv)) {
    return xa_air_h2l_emit_facts(
      dsts,
      "call.rt",
      al_cons(al_list(al_sym("imm-sym"), "rt_f64_box"), args),
      facts,
      attrs,
      st0
    );
  } else {
    return al_tail(xa_air_h2l_box_f64_to(fv, dst, facts, attrs, st0));
  }
}

/// Pass the proven f64 kind to the unbox emitter when a redundant check can be skipped.
// local
[[nodiscard]] AlVal xa_air_h2l_lower_f64_unbox_op(auto orig_args, auto args, auto st0, auto kmap, auto dst, auto has_a0, auto ak0) {
  const auto kf = al_or(
    al_equal(ak0, "f64"),
    [&]() -> AlVal {
      return al_or(
        al_and(
          al_is_pair(orig_args),
          [&]() -> AlVal {
            return xa_air_h2l_op_is_kind_p(al_nth(int64_t{0}, orig_args), kmap, "f64");
          }
        ),
        [&]() -> AlVal {
          return al_and(
            has_a0,
            [&]() -> AlVal {
              return xa_air_h2l_op_is_kind_p(al_nth(int64_t{0}, args), kmap, "f64");
            }
          );
        }
      );
    }
  );
  return xa_air_h2l_emit_f64_unbox(al_nth(int64_t{0}, args), kf, dst, st0);
}

/// Resolve an exact typed vector kind and lower its runtime length call.
// local
[[nodiscard]] AlVal xa_air_h2l_lower_rt_tvec_len(auto orig_args, auto args, auto st0, auto kmap, auto dst, auto ak1, auto cname) {
  const auto kd = xa_air_h2l_tvec_len_kind(cname);
  return xa_air_h2l_emit_tvec_len(
    al_nth(int64_t{1}, args),
    xa_air_h2l_tlen_subtag(kd),
    xa_air_h2l_arg_kind_p(int64_t{1}, ak1, orig_args, args, kmap, kd),
    cname,
    dst,
    st0
  );
}

/// Use kind, index, and bounds facts to lower a runtime typed vector read.
// local
[[nodiscard]] AlVal xa_air_h2l_lower_rt_tvec_ref(auto orig_args, auto args, auto facts, auto attrs, auto valtbl, auto blocks, auto st0, auto kmap, auto dst, auto ak1, auto ak2, auto cname, auto tvk, auto tvk0) {
  const auto a1 = al_nth(int64_t{2}, args);
  const auto c2 = xa_air_h2l_const_fixnum(a1, valtbl, blocks);
  const auto kf2 = al_or(
    al_equal(ak2, "fix"),
    [&]() -> AlVal {
      return al_or(
        (!al_is_null(c2)),
        [&]() -> AlVal {
          return al_or(
            xa_air_h2l_op_is_kind_p(a1, kmap, "fix"),
            [&]() -> AlVal {
              return xa_air_h2l_op_known_fix_p(a1, valtbl, blocks);
            }
          );
        }
      );
    }
  );
  const auto ck1 = xa_air_h2l_const_nonneg_idx(a1, nullptr, c2, int64_t{268435454});
  const auto ck = al_if(al_is_null(ck1), [&]() { return xa_air_h2l_vs_negk(dst, st0); }, [&]() { return ck1; });
  const auto known = [&]() -> AlVal {
    if (al_equal(cname, "rt_b_at")) {
      return (!al_is_null(tvk0));
    } else {
      return xa_air_h2l_arg_kind_p(
        int64_t{1},
        ak1,
        orig_args,
        args,
        kmap,
        xa_air_h2l_tvec_kind_str(tvk)
      );
    }
  }();
  const auto vinb = xa_air_h2l_vs_inb_p(dst, st0);
  const auto inb = [&]() -> AlVal {
    if (!al_is_null(ck)) {
      return vinb;
    } else if (al_truthy(vinb)) {
      return al_sym("var");
    } else {
      return nullptr;
    }
  }();
  return xa_air_h2l_emit_tvec_ref(
    tvk,
    cname,
    al_nth(int64_t{1}, args),
    a1,
    known,
    ck,
    kf2,
    inb,
    dst,
    facts,
    attrs,
    st0
  );
}

/// Dispatch polymorphic len using known string, vector, or typed-vector facts.
// local
[[nodiscard]] AlVal xa_air_h2l_lower_rt_len(auto ins, auto dsts, auto orig_args, auto args, auto facts, auto src, auto attrs, auto valtbl, auto st0, auto kmap, auto dst, auto ak1, auto cname) {
  const auto a0 = al_nth(int64_t{1}, args);
  const auto oa0 = al_if((al_is_pair(orig_args) && al_is_pair(al_tail(orig_args))), [&]() { return al_nth(int64_t{1}, orig_args); }, [&]() { return a0; });
  const auto ks = al_or(
    al_equal(ak1, "string"),
    [&]() -> AlVal {
      return al_or(
        xa_air_h2l_op_is_kind_p(oa0, kmap, "string"),
        [&]() -> AlVal {
          return al_or(
            xa_air_h2l_op_is_kind_p(oa0, kmap, "str"),
            [&]() -> AlVal {
              return al_or(
                xa_air_h2l_op_is_kind_p(a0, kmap, "string"),
                [&]() -> AlVal {
                  return xa_air_h2l_op_is_kind_p(a0, kmap, "str");
                }
              );
            }
          );
        }
      );
    }
  );
  const auto kvn = al_or(
    xa_air_h2l_known_vec_new_p(a0, valtbl),
    [&]() -> AlVal {
      return xa_air_h2l_vs_plain_p(dst, st0);
    }
  );
  const auto kv = al_or(
    kvn,
    [&]() -> AlVal {
      return al_or(
        al_equal(ak1, "vec"),
        [&]() -> AlVal {
          return al_or(
            xa_air_h2l_op_is_kind_p(oa0, kmap, "vec"),
            [&]() -> AlVal {
              return al_or(
                xa_air_h2l_op_is_kind_p(a0, kmap, "vec"),
                [&]() -> AlVal {
                  return (!(al_is_null(xa_air_h2l_vs_hdr_get(a0, st0))));
                }
              );
            }
          );
        }
      );
    }
  );
  const auto tl = xa_air_h2l_arg_tlen_kind(int64_t{1}, ak1, orig_args, args, kmap);
  if (al_truthy(ks)) {
    return xa_air_h2l_emit_str_len(a0, dst, true, st0);
  } else if (al_truthy(kv)) {
    return xa_air_h2l_emit_vec_len(a0, dst, kvn, true, st0);
  } else if ((!al_is_null(tl)) && (!al_is_null(dst))) {
    return xa_air_h2l_emit_tvec_len(a0, xa_air_h2l_tlen_subtag(tl), true, cname, dst, st0);
  } else {
    return xa_air_h2l_emit_inst(
      xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs),
      st0
    );
  }
}

/// Dispatch polymorphic at to the best known string or vector path, or keep the call.
// local
[[nodiscard]] AlVal xa_air_h2l_lower_rt_at(auto ins, auto dsts, auto orig_args, auto args, auto facts, auto src, auto attrs, auto valtbl, auto blocks, auto st0, auto kmap, auto dst, auto ak1, auto ak2) {
  const auto a0 = al_nth(int64_t{1}, args);
  const auto a1 = al_nth(int64_t{2}, args);
  const auto oa0 = al_if((al_is_pair(orig_args) && al_is_pair(al_tail(orig_args))), [&]() { return al_nth(int64_t{1}, orig_args); }, [&]() { return a0; });
  const auto ks = al_or(
    al_equal(ak1, "string"),
    [&]() -> AlVal {
      return al_or(
        xa_air_h2l_op_is_kind_p(oa0, kmap, "string"),
        [&]() -> AlVal {
          return al_or(
            xa_air_h2l_op_is_kind_p(oa0, kmap, "str"),
            [&]() -> AlVal {
              return al_or(
                xa_air_h2l_op_is_kind_p(a0, kmap, "string"),
                [&]() -> AlVal {
                  return xa_air_h2l_op_is_kind_p(a0, kmap, "str");
                }
              );
            }
          );
        }
      );
    }
  );
  const auto kvn = al_or(
    xa_air_h2l_known_vec_new_p(a0, valtbl),
    [&]() -> AlVal {
      return xa_air_h2l_vs_plain_p(dst, st0);
    }
  );
  const auto kv = al_or(
    kvn,
    [&]() -> AlVal {
      return al_or(
        al_equal(ak1, "vec"),
        [&]() -> AlVal {
          return al_or(
            xa_air_h2l_op_is_kind_p(oa0, kmap, "vec"),
            [&]() -> AlVal {
              return al_or(
                xa_air_h2l_op_is_kind_p(a0, kmap, "vec"),
                [&]() -> AlVal {
                  return (!(al_is_null(xa_air_h2l_vs_hdr_get(a0, st0))));
                }
              );
            }
          );
        }
      );
    }
  );
  const auto c2 = xa_air_h2l_const_fixnum(a1, valtbl, blocks);
  const auto kf2 = al_or(
    al_equal(ak2, "fix"),
    [&]() -> AlVal {
      return al_or(
        (!al_is_null(c2)),
        [&]() -> AlVal {
          return al_or(
            xa_air_h2l_op_is_kind_p(a1, kmap, "fix"),
            [&]() -> AlVal {
              return xa_air_h2l_op_known_fix_p(a1, valtbl, blocks);
            }
          );
        }
      );
    }
  );
  const auto ck = xa_air_h2l_const_nonneg_idx(a1, nullptr, c2, int64_t{268435454});
  if (al_truthy(ks)) {
    return xa_air_h2l_emit_str_byte(a0, a1, nullptr, true, kf2, ck, dst, st0);
  } else if (al_truthy(kv)) {
    const auto cvi = xa_air_h2l_const_vec_info(a0, valtbl, blocks, st0);
    const auto kvn1 = al_or(kvn, [&]() -> AlVal { return (!al_is_null(cvi)); });
    const auto cvi_inb = al_and(
      (!al_is_null(cvi)),
      [&]() -> AlVal {
        return al_or(
          ((!al_is_null(ck)) && (ck < al_head(cvi))),
          [&]() -> AlVal {
            return al_and(
              xa_air_h2l_str_byte_idx_p(a1, valtbl),
              [&]() -> AlVal {
                return (al_head(cvi) >= int64_t{256});
              }
            );
          }
        );
      }
    );
    const auto cvi_fix = al_and((!al_is_null(cvi)), [&]() -> AlVal { return al_tail(cvi); });
    return xa_air_h2l_emit_vec_ref(
      a0,
      a1,
      nullptr,
      kf2,
      xa_air_h2l_idx_nonneg_p(a1, ck, valtbl),
      kvn1,
      true,
      ck,
      cvi_inb,
      cvi_fix,
      dst,
      st0
    );
  } else if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
    (!al_is_null(dst)) &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(a0, kmap, valtbl, blocks, "vec"))) {
    return xa_air_h2l_emit_at_fast(a0, a1, ck, kf2, dst, st0);
  } else {
    return xa_air_h2l_emit_inst(
      xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs),
      st0
    );
  }
}

/// Skip integer validation for the buffer mutation when the byte is a known fixnum, and the builder guards when a
/// dominating fact proves the builder.
// local
[[nodiscard]] AlVal xa_air_h2l_lower_rt_push_byte(auto orig_args, auto args, auto valtbl, auto blocks, auto st0, auto kmap, auto dst, auto ak1, auto ak2) {
  const auto b_op = al_nth(int64_t{2}, args);
  const auto kf = al_or(
    al_equal(ak2, "fix"),
    [&]() -> AlVal {
      return al_or(
        xa_air_h2l_op_is_kind_p(b_op, kmap, "fix"),
        [&]() -> AlVal {
          return xa_air_h2l_op_known_fix_p(b_op, valtbl, blocks);
        }
      );
    }
  );
  return xa_air_h2l_emit_strbuf_push_byte(
    args,
    kf,
    xa_air_h2l_arg_kind_p(int64_t{1}, ak1, orig_args, args, kmap, "strbuf"),
    dst,
    st0
  );
}

/// Resolve string and fixnum kind facts before entering the inline whitespace scan.
// local
[[nodiscard]] AlVal xa_air_h2l_lower_rt_skip_ws(auto orig_args, auto args, auto valtbl, auto blocks, auto st0, auto kmap, auto dst, auto ak1, auto ak2) {
  const auto a0 = al_nth(int64_t{1}, args);
  const auto a1 = al_nth(int64_t{2}, args);
  const auto oa0 = al_if((al_is_pair(orig_args) && al_is_pair(al_tail(orig_args))), [&]() { return al_nth(int64_t{1}, orig_args); }, [&]() { return a0; });
  const auto oa1 = [&]() -> AlVal {
    if (al_is_pair(orig_args) &&
      al_is_pair(al_tail(orig_args)) &&
      al_is_pair(al_tail(al_tail(orig_args)))) {
      return al_nth(int64_t{2}, orig_args);
    } else {
      return a1;
    }
  }();
  const auto ks = al_or(
    al_equal(ak1, "string"),
    [&]() -> AlVal {
      return al_or(
        xa_air_h2l_op_is_kind_p(oa0, kmap, "string"),
        [&]() -> AlVal {
          return al_or(
            xa_air_h2l_op_is_kind_p(oa0, kmap, "str"),
            [&]() -> AlVal {
              return al_or(
                xa_air_h2l_op_is_kind_p(a0, kmap, "string"),
                [&]() -> AlVal {
                  return xa_air_h2l_op_is_kind_p(a0, kmap, "str");
                }
              );
            }
          );
        }
      );
    }
  );
  const auto kf = al_or(
    al_equal(ak2, "fix"),
    [&]() -> AlVal {
      return al_or(
        xa_air_h2l_op_is_kind_p(oa1, kmap, "fix"),
        [&]() -> AlVal {
          return al_or(
            xa_air_h2l_op_is_kind_p(a1, kmap, "fix"),
            [&]() -> AlVal {
              return xa_air_h2l_op_known_fix_p(a1, valtbl, blocks);
            }
          );
        }
      );
    }
  );
  return xa_air_h2l_emit_skip_ws(a0, a1, ks, kf, dst, st0);
}

/// Unbox an explicit FP operation's operand, retaining the checked runtime conversion for unknown numeric values.
// local
[[nodiscard]] AlVal xa_air_h2l_fpx_arg(auto op, auto single, auto orig, auto kmap, auto st) {
  const auto known = al_or(
    xa_air_h2l_op_is_kind_p(op, kmap, "f64"),
    [&]() -> AlVal {
      return al_or(
        xa_air_h2l_op_is_kind_p(orig, kmap, "f64"),
        [&]() -> AlVal {
          return (!(al_is_null(xa_air_h2l_lookup_unboxed_f64(op, st))));
        }
      );
    }
  );
  const auto raw = [&]() -> AlVal {
    if (al_truthy(known)) {
      return xa_air_h2l_unbox_f64_chk(op, true, nullptr, xa_air_h2l_st_src(st), st);
    } else {
      return xa_air_h2l_emit_fresh(
        "f64",
        "call.rt",
        al_list(al_list(al_sym("imm-sym"), "rt_f64_unbox"), op),
        st
      );
    }
  }();
  if (al_truthy(single)) {
    return xa_air_h2l_emit_fresh(
      "f32",
      "l.cvt.f32.f64",
      al_list(al_list(al_sym("var"), al_head(raw))),
      al_tail(raw)
    );
  } else {
    return raw;
  }
}

/// Emit one explicitly fused operation; binary32 rounds operands first and widens only the result for boxing.
// local
[[nodiscard]] AlVal xa_air_h2l_fpx_fma(auto single, auto args, auto orig, auto kmap, auto dst, auto facts, auto attrs, auto st) {
  const auto a = xa_air_h2l_fpx_arg(al_nth(int64_t{1}, args), single, al_nth(int64_t{1}, orig), kmap, st);
  const auto b = xa_air_h2l_fpx_arg(
    al_nth(int64_t{2}, args),
    single,
    al_nth(int64_t{2}, orig),
    kmap,
    al_tail(a)
  );
  const auto c = xa_air_h2l_fpx_arg(
    al_nth(int64_t{3}, args),
    single,
    al_nth(int64_t{3}, orig),
    kmap,
    al_tail(b)
  );
  const auto f = xa_air_h2l_emit_fresh(
    (al_truthy(single) ? "f32" : "f64"),
    "l.fma",
    al_list(
      al_list(al_sym("var"), al_head(a)),
      al_list(al_sym("var"), al_head(b)),
      al_list(al_sym("var"), al_head(c))
    ),
    al_tail(c)
  );
  const auto r = [&]() -> AlVal {
    if (al_truthy(single)) {
      return xa_air_h2l_emit_fresh(
        "f64",
        "l.cvt.f64.f32",
        al_list(al_list(al_sym("var"), al_head(f))),
        al_tail(f)
      );
    } else {
      return f;
    }
  }();
  return al_tail(xa_air_h2l_box_f64_to(al_head(r), dst, facts, attrs, al_tail(r)));
}

/// Convert a checked integer's low 16 bits and box the widened result without intervening arithmetic.
// local
[[nodiscard]] AlVal xa_air_h2l_fpx_widen(auto op, auto known, auto dst, auto facts, auto attrs, auto st) {
  const auto w = [&]() -> AlVal {
    if (al_truthy(known)) {
      return xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(op), st);
    } else {
      return xa_air_h2l_emit_fresh(
        "i64",
        "call.rt",
        al_list(al_list(al_sym("imm-sym"), "rt_val_to_i64"), op),
        st
      );
    }
  }();
  const auto i = [&]() -> AlVal {
    if (al_truthy(known)) {
      return xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        al_list(al_list(al_sym("var"), al_head(w)), al_list(al_sym("imm-i"), int64_t{3})),
        al_tail(w)
      );
    } else {
      return w;
    }
  }();
  const auto f = xa_air_h2l_emit_fresh(
    "f32",
    "l.f16.widen",
    al_list(al_list(al_sym("var"), al_head(i))),
    al_tail(i)
  );
  const auto r = xa_air_h2l_emit_fresh(
    "f64",
    "l.cvt.f64.f32",
    al_list(al_list(al_sym("var"), al_head(f))),
    al_tail(f)
  );
  return al_tail(xa_air_h2l_box_f64_to(al_head(r), dst, facts, attrs, al_tail(r)));
}

/// The narrowed unsigned 16-bit pattern always fits in a fixnum, so no integer allocation is needed.
// local
[[nodiscard]] AlVal xa_air_h2l_fpx_narrow(auto op, auto orig, auto kmap, auto dst, auto st) {
  const auto f = xa_air_h2l_fpx_arg(op, true, orig, kmap, st);
  const auto h = xa_air_h2l_emit_fresh(
    "i64",
    "l.f16.narrow",
    al_list(al_list(al_sym("var"), al_head(f))),
    al_tail(f)
  );
  const auto w = xa_air_h2l_emit_fresh(
    "i64",
    "l.shl",
    al_list(al_list(al_sym("var"), al_head(h)), al_list(al_sym("imm-i"), int64_t{3})),
    al_tail(h)
  );
  return xa_air_h2l_emit_dst(
    dst,
    "val",
    "l.fix.word",
    al_list(al_list(al_sym("var"), al_head(w))),
    al_list(al_list("tag0", true)),
    al_tail(w)
  );
}

/// Specialize numeric runtime calls when operand facts justify a fast path.
/// Otherwise preserve the original call with its rewritten operands.
// local
[[nodiscard]] AlVal xa_air_h2l_lower_rt_number(auto ins, auto dsts, auto orig_args, auto args, auto facts, auto src, auto attrs, auto valtbl, auto blocks, auto st0, auto kmap, auto dst, auto ak1, auto cname, auto blop, auto cpred) {
  if (al_truthy(dst) &&
    (al_equal(cname, "rt_b_f64_fma") || al_equal(cname, "rt_b_f32_fma")) &&
    (xa_list_len(args) == int64_t{4})) {
    return xa_air_h2l_fpx_fma(
      al_equal(cname, "rt_b_f32_fma"),
      args,
      orig_args,
      kmap,
      dst,
      facts,
      attrs,
      st0
    );
  } else if (al_truthy(dst) &&
    al_equal(cname, "rt_b_f16_bits_to_f32") &&
    (xa_list_len(args) == int64_t{2})) {
    return xa_air_h2l_fpx_widen(
      al_nth(int64_t{1}, args),
      xa_air_h2l_arg_fix_p(int64_t{1}, ak1, orig_args, args, kmap, valtbl, blocks),
      dst,
      facts,
      attrs,
      st0
    );
  } else if (al_truthy(dst) &&
    al_equal(cname, "rt_b_f32_to_f16_bits") &&
    (xa_list_len(args) == int64_t{2})) {
    return xa_air_h2l_fpx_narrow(
      al_nth(int64_t{1}, args),
      al_nth(int64_t{1}, orig_args),
      kmap,
      dst,
      st0
    );
  } else if (al_truthy(xa_air_h2l_f2i_p(cname, args, valtbl, dst)) &&
    (al_equal(cname, "rt_b_f64_to_int") ||
      (!(al_is_null(xa_air_h2l_lookup_unboxed_f64(al_nth(int64_t{1}, args), st0)))) ||
      al_truthy(xa_air_h2l_arg_kind_p(int64_t{1}, ak1, orig_args, args, kmap, "f64")))) {
    return xa_air_h2l_emit_f64_to_int(
      cname,
      al_nth(int64_t{1}, args),
      xa_air_h2l_arg_kind_p(int64_t{1}, ak1, orig_args, args, kmap, "f64"),
      dst,
      st0
    );
  } else if ((al_equal(cname, "rt_b_f64") || al_equal(cname, "rt_b_f64_i64")) &&
    (xa_list_len(args) == int64_t{2}) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val")) {
    const auto b_const = xa_air_h2l_const_fixnum(al_nth(int64_t{1}, args), valtbl, blocks);
    const auto kfix1 = al_or(
      (!al_is_null(b_const)),
      [&]() -> AlVal {
        return xa_air_h2l_arg_fix_p(int64_t{1}, ak1, orig_args, args, kmap, valtbl, blocks);
      }
    );
    const auto uvf = xa_air_h2l_lookup_unboxed_f64(al_nth(int64_t{1}, args), st0);
    const auto kf64 = al_or(
      (!al_is_null(uvf)),
      [&]() -> AlVal {
        return xa_air_h2l_arg_kind_p(int64_t{1}, ak1, orig_args, args, kmap, "f64");
      }
    );
    const auto non_str = ((!(al_truthy(xa_air_h2l_op_may_be_kind_p(
        al_nth(int64_t{1}, orig_args),
        kmap,
        valtbl,
        blocks,
        "string"
      )))) ||
      (!(al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(int64_t{1}, args), kmap, valtbl, blocks, "string")))));
    const auto num_p = al_or(
      al_equal(cname, "rt_b_f64_i64"),
      [&]() -> AlVal {
        return al_or(
          non_str,
          [&]() -> AlVal {
            return al_or(
              xa_air_h2l_op_is_num_p(al_nth(int64_t{1}, orig_args), valtbl, blocks, kmap, int64_t{3}),
              [&]() -> AlVal {
                return xa_air_h2l_op_is_num_p(al_nth(int64_t{1}, args), valtbl, blocks, kmap, int64_t{3});
              }
            );
          }
        );
      }
    );
    if (al_truthy(kfix1)) {
      return xa_air_h2l_emit_f64_from_fix(al_nth(int64_t{1}, args), b_const, dst, facts, attrs, st0);
    } else if (al_truthy(kf64)) {
      const auto a1 = al_nth(int64_t{1}, args);
      const auto elide_d = al_and(
        (!al_is_null(dst)),
        [&]() -> AlVal {
          return xa_sb_has_p(dst, xa_air_h2l_st_elidebox(st0));
        }
      );
      const auto is_var = al_eq(xa_air_v_op_tag(a1), al_sym("var"));
      const auto elide_s = al_and(
        is_var,
        [&]() -> AlVal {
          return xa_sb_has_p(xa_air_v_op_arg1(a1), xa_air_h2l_st_elidebox(st0));
        }
      );
      if (al_is_null(dst)) {
        return st0;
      } else if (al_truthy(is_var) && (!al_truthy(elide_d)) && (!al_truthy(elide_s))) {
        const auto brj = xa_air_h2l_fresh_blk(st0);
        const auto jblk = al_head(brj);
        const auto st1 = xa_air_h2l_close_blk(
          xa_air_h2l_jump_term(jblk, al_list(xa_air_v_op_arg1(a1)), src),
          al_tail(brj)
        );
        const auto st2 = xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st1);
        if (al_is_null(uvf)) {
          return st2;
        } else {
          return xa_air_h2l_st_set_f64map(st2, xa_sb_put(dst, uvf, xa_air_h2l_st_f64map(st2)));
        }
      } else {
        const auto fr = xa_air_h2l_unbox_f64_chk(a1, true, nullptr, src, st0);
        return al_tail(xa_air_h2l_box_f64_to(al_head(fr), dst, facts, attrs, al_tail(fr)));
      }
    } else if ((!al_is_null(dst)) && al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elidebox(st0)))) {
      return xa_air_h2l_emit_f64_dyn_unboxed_ex(al_nth(int64_t{1}, args), dst, num_p, st0);
    } else if (al_truthy(num_p)) {
      return xa_air_h2l_emit_f64_num(al_nth(int64_t{1}, args), dst, facts, attrs, st0);
    } else {
      return xa_air_h2l_emit_inst(
        xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs),
        st0
      );
    }
  } else if (al_equal(cname, "rt_b_f64_to_str") &&
    (xa_list_len(args) == int64_t{2}) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val")) {
    const auto b_const = xa_air_h2l_const_fixnum(al_nth(int64_t{1}, args), valtbl, blocks);
    const auto kfix1 = al_or(
      (!al_is_null(b_const)),
      [&]() -> AlVal {
        return xa_air_h2l_arg_fix_p(int64_t{1}, ak1, orig_args, args, kmap, valtbl, blocks);
      }
    );
    return xa_air_h2l_emit_f64_to_str(
      ins,
      args,
      orig_args,
      dsts,
      facts,
      attrs,
      kmap,
      kfix1,
      b_const,
      src,
      st0
    );
  } else if ((!al_is_null(blop)) &&
    (xa_list_len(args) == int64_t{3}) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val") &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(int64_t{1}, args), kmap, valtbl, blocks, "f64")) &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(int64_t{2}, args), kmap, valtbl, blocks, "f64"))) {
    const auto ka = al_or(
      xa_air_h2l_op_is_kind_p(al_nth(int64_t{1}, orig_args), kmap, "f64"),
      [&]() -> AlVal {
        return xa_air_h2l_op_is_kind_p(al_nth(int64_t{1}, args), kmap, "f64");
      }
    );
    const auto kb = al_or(
      xa_air_h2l_op_is_kind_p(al_nth(int64_t{2}, orig_args), kmap, "f64"),
      [&]() -> AlVal {
        return xa_air_h2l_op_is_kind_p(al_nth(int64_t{2}, args), kmap, "f64");
      }
    );
    return xa_air_h2l_emit_f64_bin(
      blop,
      cname,
      al_nth(int64_t{1}, args),
      al_nth(int64_t{2}, args),
      ka,
      kb,
      dst,
      facts,
      attrs,
      st0
    );
  } else if ((!al_is_null(xa_air_h2l_f64_un_lop(cname))) &&
    (xa_list_len(args) == int64_t{2}) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(int64_t{1}, args), kmap, valtbl, blocks, "f64"))) {
    const auto ka = al_or(
      xa_air_h2l_op_is_kind_p(al_nth(int64_t{1}, orig_args), kmap, "f64"),
      [&]() -> AlVal {
        return xa_air_h2l_op_is_kind_p(al_nth(int64_t{1}, args), kmap, "f64");
      }
    );
    return xa_air_h2l_emit_f64_unop(
      xa_air_h2l_f64_un_lop(cname),
      cname,
      al_nth(int64_t{1}, args),
      ka,
      dst,
      facts,
      attrs,
      st0
    );
  } else if ((!al_is_null(cpred)) &&
    (xa_list_len(args) == int64_t{3}) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val") &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(int64_t{1}, args), kmap, valtbl, blocks, "f64")) &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(int64_t{2}, args), kmap, valtbl, blocks, "f64"))) {
    const auto ka = al_or(
      xa_air_h2l_op_is_kind_p(al_nth(int64_t{1}, orig_args), kmap, "f64"),
      [&]() -> AlVal {
        return xa_air_h2l_op_is_kind_p(al_nth(int64_t{1}, args), kmap, "f64");
      }
    );
    const auto kb = al_or(
      xa_air_h2l_op_is_kind_p(al_nth(int64_t{2}, orig_args), kmap, "f64"),
      [&]() -> AlVal {
        return xa_air_h2l_op_is_kind_p(al_nth(int64_t{2}, args), kmap, "f64");
      }
    );
    return xa_air_h2l_emit_f64_cmp(
      cpred,
      cname,
      al_nth(int64_t{1}, args),
      al_nth(int64_t{2}, args),
      ka,
      kb,
      dst,
      st0
    );
  } else {
    return xa_air_h2l_emit_inst(
      xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs),
      st0
    );
  }
}

/// True for an `f64-vec-sum` / `f64-vec-dot` runtime call with a destination and val operands: it lowers through the
/// raw-f64 entry (`xa-air-h2l-emit-f64v-red`), and the box-elision scan treats its result as an f64 box candidate.
[[nodiscard]] AlVal xa_air_h2l_f64v_red_p(auto cname, auto args, auto dst, auto valtbl) {
  return al_and(
    (!al_is_null(dst)),
    [&]() -> AlVal {
      return al_or(
        (al_equal(cname, "rt_b_f64_vec_sum") &&
          (xa_list_len(args) == int64_t{2}) &&
          al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val")),
        [&]() -> AlVal {
          return al_or(
            (al_equal(cname, "rt_b_f64_vec_dot") &&
              (xa_list_len(args) == int64_t{3}) &&
              al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
              al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val")),
            [&]() -> AlVal {
              return al_and(
                (al_equal(cname, "rt_ext_bytes_f32_dot_at") || al_equal(cname, "rt_ext_bytes_f32_l2_at")),
                [&]() -> AlVal {
                  return al_and(
                    (xa_list_len(args) == int64_t{5}),
                    [&]() -> AlVal {
                      return xa_air_h2l_all_val_ops_p(al_tail(args), valtbl);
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

/// Lower `f64-vec-sum` / `f64-vec-dot` through its raw-f64 runtime entry (`rt_b_f64_vec_sum_u` / `_dot_u`, the same
/// checks and charges): the result joins `f64-unbox-map`, and its box is built only when a boxed use remains.
[[nodiscard]] AlVal xa_air_h2l_emit_f64v_red(auto cname, auto args, auto dst, auto facts, auto attrs, auto st) {
  const auto ur = xa_air_h2l_emit_fresh(
    "f64",
    "call.rt",
    al_cons(al_list(al_sym("imm-sym"), al_cat(cname, "_u")), al_tail(args)),
    st
  );
  return al_tail(xa_air_h2l_box_f64_to(al_head(ur), dst, facts, attrs, al_tail(ur)));
}

/// `(kind . entry)` for an `f64-vec-axpy` (allocating or in-place) or `f64-vec-scale` runtime call with a destination
/// and val operands: kind 'f64-sc1 (the scalar is operand 1, axpy) or 'f64-sc2 (operand 2, scale) and the raw-scalar
/// runtime entry `xa-air-h2l-emit-f64v-sc` lowers it through, else nil. The box-elision scans treat the scalar
/// operand as an unboxed f64 consumer and the vector operands as boxed uses.
[[nodiscard]] AlVal xa_air_h2l_f64v_sc_site(auto cname, auto args, auto dst, auto valtbl) {
  const auto n = xa_list_len(args);
  if (al_is_null(dst) ||
    (n < int64_t{3}) ||
    (n > int64_t{4}) ||
    (!(al_truthy(xa_air_h2l_all_val_ops_p(al_tail(args), valtbl))))) {
    return nullptr;
  } else if ((n == int64_t{4}) && al_equal(cname, "rt_b_f64_vec_axpy")) {
    return al_cons(al_sym("f64-sc1"), "rt_b_f64_vec_axpy_u");
  } else if ((n == int64_t{4}) && al_equal(cname, "rt_fbip_f64_vec_axpy")) {
    return al_cons(al_sym("f64-sc1"), "rt_fbip_f64_vec_axpy_u");
  } else if ((n == int64_t{3}) && al_equal(cname, "rt_b_f64_vec_scale")) {
    return al_cons(al_sym("f64-sc2"), "rt_b_f64_vec_scale_u");
  } else {
    return nullptr;
  }
}

/// True when every operand in `ops` has type `val`.
[[nodiscard]] AlVal xa_air_h2l_all_val_ops_p(auto ops, auto valtbl) {
  if (al_is_null(ops)) {
    return true;
  } else if (!(al_equal(xa_air_v_op_type(al_head(ops), valtbl), "val"))) {
    return nullptr;
  } else {
    return xa_air_h2l_all_val_ops_p(al_tail(ops), valtbl);
  }
}

/// Operand index of the f64 scalar of an `xa-air-h2l-f64v-sc-site` kind.
[[nodiscard]] AlVal xa_air_h2l_f64v_sc_idx(auto kind) {
  if (al_eq(kind, al_sym("f64-sc1"))) {
    return int64_t{1};
  } else {
    return int64_t{2};
  }
}

/// The vector operands (all but the callee symbol and the scalar) of an `xa-air-h2l-f64v-sc-site` call.
[[nodiscard]] AlVal xa_air_h2l_f64v_sc_rest(auto kind, auto args) {
  if (al_eq(kind, al_sym("f64-sc1"))) {
    return al_list(al_nth(int64_t{2}, args), al_nth(int64_t{3}, args));
  } else {
    return al_list(al_nth(int64_t{1}, args));
  }
}

/// Lower an `xa-air-h2l-f64v-sc-site` call through its raw-scalar entry when the scalar is unboxed in `f64-unbox-map`
/// (its box may be elided) or proven `f64` (its payload is read directly), so neither the caller nor the runtime boxes
/// or re-checks it; any other scalar keeps the boxed call, whose scalar check raises "expected an f64 value".
[[nodiscard]] AlVal xa_air_h2l_emit_f64v_sc(auto site, auto ins, auto dsts, auto orig_args, auto args, auto facts, auto src, auto attrs, auto kmap, auto st) {
  const auto si = xa_air_h2l_f64v_sc_idx(al_head(site));
  const auto sc_op = al_nth(si, args);
  const auto uv = xa_air_h2l_lookup_unboxed_f64(sc_op, st);
  if (al_is_null(uv) &&
    (!(al_truthy(xa_air_h2l_arg_kind_p(si, nullptr, orig_args, args, kmap, "f64"))))) {
    return xa_air_h2l_emit_inst(
      xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs),
      st
    );
  } else {
    const auto fr = [&]() -> AlVal {
      if (al_is_null(uv)) {
        return xa_air_h2l_emit_fresh(
          "f64",
          "l.load",
          al_list(al_list(al_sym("imm-type"), "f64"), sc_op, al_list(al_sym("imm-i"), int64_t{3})),
          st
        );
      } else {
        return al_cons(uv, st);
      }
    }();
    const auto rv = al_list(al_sym("var"), al_head(fr));
    const auto uargs = [&]() -> AlVal {
      if (si == int64_t{1}) {
        return al_list(
          al_list(al_sym("imm-sym"), al_tail(site)),
          rv,
          al_nth(int64_t{2}, args),
          al_nth(int64_t{3}, args)
        );
      } else {
        return al_list(al_list(al_sym("imm-sym"), al_tail(site)), al_nth(int64_t{1}, args), rv);
      }
    }();
    return xa_air_h2l_emit_inst(
      xa_air_mk_inst(dsts, "call.rt", uargs, facts, src, attrs),
      al_tail(fr)
    );
  }
}

/// Specialize runtime container and byte operations before trying the numeric paths.
// local
[[nodiscard]] AlVal xa_air_h2l_lower_rt_access(auto ins, auto dsts, auto orig_args, auto args, auto facts, auto src, auto attrs, auto valtbl, auto blocks, auto st0, auto kmap, auto dst, auto ak1, auto ak2, auto cname, auto tvk, auto tvk0, auto blop, auto cpred) {
  if (al_truthy(xa_air_h2l_f64v_red_p(cname, args, dst, valtbl))) {
    return xa_air_h2l_emit_f64v_red(cname, args, dst, facts, attrs, st0);
  } else if (!(al_is_null(xa_air_h2l_f64v_sc_site(cname, args, dst, valtbl)))) {
    return xa_air_h2l_emit_f64v_sc(
      xa_air_h2l_f64v_sc_site(cname, args, dst, valtbl),
      ins,
      dsts,
      orig_args,
      args,
      facts,
      src,
      attrs,
      kmap,
      st0
    );
  } else if (al_equal(cname, "rt_b_map_has") &&
    (xa_list_len(args) == int64_t{3}) &&
    (!al_is_null(dst)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("var")) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val") &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(int64_t{1}, args), kmap, valtbl, blocks, "map")) &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(int64_t{2}, args), kmap, valtbl, blocks, "symbol"))) {
    return xa_air_h2l_lower_map_has_op(orig_args, args, st0, kmap, dst, ak1, ak2);
  } else if (al_equal(cname, "rt_b_numberp") &&
    (xa_list_len(args) == int64_t{2}) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val")) {
    if (al_truthy(xa_air_h2l_arg_fix_p(int64_t{1}, ak1, orig_args, args, kmap, valtbl, blocks))) {
      return xa_air_h2l_emit_dst(
        dst,
        "val",
        "h.const",
        al_list(al_list(al_sym("imm-t"))),
        nullptr,
        st0
      );
    } else {
      return xa_air_h2l_emit_numberp(al_nth(int64_t{1}, args), dst, st0);
    }
  } else if ((!al_is_null(dst)) &&
    (!(al_is_null(xa_air_h2l_vs_len_known(dst, st0)))) &&
    (al_truthy(xa_air_h2l_vs_tlen_rt_p(cname)) || al_equal(cname, "rt_b_len")) &&
    (xa_list_len(args) == int64_t{2})) {
    return xa_air_h2l_emit_const_len(xa_air_h2l_vs_len_known(dst, st0), dst, st0);
  } else if ((!al_is_null(xa_air_h2l_tvec_len_kind(cname))) &&
    (xa_list_len(args) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
    (!al_is_null(dst)) &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(
      al_nth(int64_t{1}, args),
      kmap,
      valtbl,
      blocks,
      xa_air_h2l_tvec_len_kind(cname)
    ))) {
    return xa_air_h2l_lower_rt_tvec_len(orig_args, args, st0, kmap, dst, ak1, cname);
  } else if ((!al_is_null(tvk)) &&
    (((!al_is_null(dst)) && al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elidebox(st0)))) ||
      al_truthy(xa_air_h2l_op_may_be_kind_p(
        al_nth(int64_t{1}, args),
        kmap,
        valtbl,
        blocks,
        xa_air_h2l_tvec_kind_str(tvk)
      )))) {
    return xa_air_h2l_lower_rt_tvec_ref(
      orig_args,
      args,
      facts,
      attrs,
      valtbl,
      blocks,
      st0,
      kmap,
      dst,
      ak1,
      ak2,
      cname,
      tvk,
      tvk0
    );
  } else if (al_equal(cname, "rt_b_len") &&
    (xa_list_len(args) == int64_t{2}) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val")) {
    return xa_air_h2l_lower_rt_len(
      ins,
      dsts,
      orig_args,
      args,
      facts,
      src,
      attrs,
      valtbl,
      st0,
      kmap,
      dst,
      ak1,
      cname
    );
  } else if (al_equal(cname, "rt_b_nth") &&
    (xa_list_len(args) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("var")) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val") &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(int64_t{2}, args), kmap, valtbl, blocks, "pair")) &&
    al_truthy([&]() -> AlVal {
      const auto c = xa_air_h2l_const_fixnum(al_nth(int64_t{1}, args), valtbl, blocks);
      return (al_is_pair(c) && (al_tail(c) >= int64_t{0}) && (al_tail(c) <= int64_t{3}));
    }())) {
    return xa_air_h2l_emit_nth(
      al_tail(xa_air_h2l_const_fixnum(al_nth(int64_t{1}, args), valtbl, blocks)),
      al_nth(int64_t{2}, args),
      dst,
      st0
    );
  } else if (al_equal(cname, "rt_b_at") &&
    (xa_list_len(args) == int64_t{3}) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val")) {
    return xa_air_h2l_lower_rt_at(
      ins,
      dsts,
      orig_args,
      args,
      facts,
      src,
      attrs,
      valtbl,
      blocks,
      st0,
      kmap,
      dst,
      ak1,
      ak2
    );
  } else if ((!al_is_null(dst)) &&
    (!al_is_null(xa_air_h2l_packed_set_kind(cname))) &&
    (xa_list_len(args) == int64_t{4}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{3}, args), valtbl), "val")) {
    const auto ek = xa_air_h2l_packed_set_kind(cname);
    const auto kv = xa_air_h2l_arg_kind_p(
      int64_t{1},
      ak1,
      orig_args,
      args,
      kmap,
      xa_air_h2l_tvec_kind_str(ek)
    );
    const auto ki = xa_air_h2l_arg_fix_p(int64_t{2}, ak2, orig_args, args, kmap, valtbl, blocks);
    const auto kx = al_if(al_truthy(xa_air_h2l_tvec_float_p(ek)), [&]() { return xa_air_h2l_arg_kind_p(int64_t{3}, nullptr, orig_args, args, kmap, "f64"); }, [&]() { return xa_air_h2l_arg_fix_p(int64_t{3}, nullptr, orig_args, args, kmap, valtbl, blocks); });
    return xa_air_h2l_emit_packed_set(ek, args, kv, ki, kx, dst, st0);
  } else if ((!al_is_null(dst)) &&
    (xa_word_u8set_width(cname) > int64_t{0}) &&
    (xa_list_len(args) == int64_t{4}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{3}, args), valtbl), "val")) {
    const auto w = xa_word_u8set_width(cname);
    const auto kv = xa_air_h2l_arg_kind_p(int64_t{1}, ak1, orig_args, args, kmap, "u8-vec");
    const auto ck = xa_air_h2l_const_nonneg_idx(
      al_nth(int64_t{2}, args),
      nullptr,
      xa_air_h2l_const_fixnum(al_nth(int64_t{2}, args), valtbl, blocks),
      int64_t{268435450}
    );
    const auto ki = al_or(
      (!al_is_null(ck)),
      [&]() -> AlVal {
        return xa_air_h2l_arg_fix_p(int64_t{2}, ak2, orig_args, args, kmap, valtbl, blocks);
      }
    );
    const auto kx = xa_air_h2l_arg_fix_p(int64_t{3}, nullptr, orig_args, args, kmap, valtbl, blocks);
    return xa_air_h2l_word_emit_u8set(w, args, kv, ki, kx, ck, dst, st0);
  } else if (al_equal(cname, "rt_fbip_strbuf_push_byte") &&
    (!al_is_null(dst)) &&
    (xa_list_len(args) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val")) {
    return xa_air_h2l_lower_rt_push_byte(orig_args, args, valtbl, blocks, st0, kmap, dst, ak1, ak2);
  } else if (al_truthy(xa_air_h2l_word_f2b_p(cname, args, valtbl, dst))) {
    return xa_air_h2l_word_emit_f2b(
      al_nth(int64_t{1}, args),
      xa_air_h2l_arg_kind_p(int64_t{1}, ak1, orig_args, args, kmap, "f64"),
      dst,
      st0
    );
  } else if (al_truthy(xa_air_h2l_word_bitop_p(cname, args, valtbl, dst))) {
    return xa_air_h2l_word_emit_bitop(
      cname,
      al_nth(int64_t{1}, args),
      xa_air_h2l_arg_fix_p(int64_t{1}, ak1, orig_args, args, kmap, valtbl, blocks),
      dst,
      st0
    );
  } else if (al_truthy(xa_air_h2l_word_b2f_p(cname, args, valtbl))) {
    return xa_air_h2l_word_emit_b2f(
      al_nth(int64_t{1}, args),
      xa_air_h2l_arg_fix_p(int64_t{1}, ak1, orig_args, args, kmap, valtbl, blocks),
      dst,
      facts,
      attrs,
      st0
    );
  } else if (al_truthy(xa_air_h2l_word_f64_p(cname, args, valtbl))) {
    return xa_air_h2l_word_emit_f64(
      cname,
      args,
      orig_args,
      ak1,
      ak2,
      kmap,
      valtbl,
      blocks,
      dst,
      facts,
      attrs,
      st0
    );
  } else if (al_truthy(xa_air_h2l_word_p(cname, args, orig_args, ak1, kmap, valtbl, dst))) {
    return xa_air_h2l_word_emit(cname, args, orig_args, ak1, ak2, kmap, valtbl, blocks, dst, st0);
  } else if (al_truthy(xa_word_u64_call_p(cname, args, dst, valtbl))) {
    return xa_word_u64_emit(cname, args, orig_args, kmap, valtbl, blocks, dst, st0);
  } else if (al_equal(cname, "rt_b_bytes_skip_ws") &&
    (xa_list_len(args) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("var")) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val") &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(int64_t{1}, args), kmap, valtbl, blocks, "string"))) {
    return xa_air_h2l_lower_rt_skip_ws(orig_args, args, valtbl, blocks, st0, kmap, dst, ak1, ak2);
  } else {
    return xa_air_h2l_lower_rt_number(
      ins,
      dsts,
      orig_args,
      args,
      facts,
      src,
      attrs,
      valtbl,
      blocks,
      st0,
      kmap,
      dst,
      ak1,
      cname,
      blop,
      cpred
    );
  }
}

/// Resolve the eligible runtime callee and carry its kind and unboxed-f64 hints into specialization.
// local
[[nodiscard]] AlVal xa_air_h2l_lower_rt_call(auto ins, auto dsts, auto orig_args, auto args, auto facts, auto src, auto attrs, auto valtbl, auto blocks, auto st0, auto kmap, auto dst, auto ak1, auto ak2) {
  const auto cname = al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
  const auto f64_name = al_string_eq_at(cname, int64_t{0}, "rt_b_f64_");
  const auto blop = al_if(al_truthy(f64_name), [&]() { return xa_air_h2l_f64_bin_lop(cname); }, [&]() { return nullptr; });
  const auto cpred = al_if(al_truthy(f64_name), [&]() { return xa_air_h2l_f64_cmp_pred(cname); }, [&]() { return nullptr; });
  const auto tvk0 = xa_air_h2l_tvec_ref_kind(cname, args, orig_args, dsts, attrs, kmap, valtbl);
  const auto tvk = [&]() -> AlVal {
    if (al_is_null(tvk0) &&
      (!al_is_null(dst)) &&
      (xa_list_len(args) == int64_t{3}) &&
      (al_equal(cname, "rt_b_at") || al_equal(cname, "rt_b_f64_vec_ref")) &&
      al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elidebox(st0)))) {
      return al_sym("f64");
    } else {
      return tvk0;
    }
  }();
  return xa_air_h2l_lower_rt_access(
    ins,
    dsts,
    orig_args,
    args,
    facts,
    src,
    attrs,
    valtbl,
    blocks,
    st0,
    kmap,
    dst,
    ak1,
    ak2,
    cname,
    tvk,
    tvk0,
    blop,
    cpred
  );
}

/// Specialize arithmetic and comparisons, or emit the runtime or unchanged instruction fallback.
// local
[[nodiscard]] AlVal xa_air_h2l_lower_arith_or_rt(auto ins, auto op, auto dsts, auto orig_args, auto args, auto facts, auto src, auto attrs, auto valtbl, auto blocks, auto st0, auto kmap, auto dst, auto has_a0, auto has_a1, auto ak0, auto ak1) {
  const auto fx_p = al_string_eq_at(op, int64_t{0}, "h.fx.");
  const auto gai = al_if(al_truthy(fx_p), [&]() { return nullptr; }, [&]() { return xa_air_h2l_gen_arith_info_attrs(op, attrs); });
  const auto gci = al_if(al_truthy(fx_p), [&]() { return nullptr; }, [&]() { return xa_air_h2l_gen_cmp_info(op); });
  if ((al_truthy(fx_p) &&
      ((!al_is_null(xa_air_h2l_fx_bin_l_op(op))) ||
        (!al_is_null(xa_air_h2l_fx_cmp_l_op(op))) ||
        al_equal(op, "h.fx.mul") ||
        al_equal(op, "h.fx.shl") ||
        al_equal(op, "h.fx.shr") ||
        al_equal(op, "h.fx.div") ||
        al_equal(op, "h.fx.mod"))) ||
    (!al_is_null(gai)) ||
    (!al_is_null(gci)) ||
    al_equal(op, "h.div") ||
    al_equal(op, "h.mod")) {
    const auto a_const = al_if(al_truthy(has_a0), [&]() { return xa_air_h2l_const_fixnum(al_nth(int64_t{0}, args), valtbl, blocks); }, [&]() { return nullptr; });
    const auto b_const = al_if(al_truthy(has_a1), [&]() { return xa_air_h2l_const_fixnum(al_nth(int64_t{1}, args), valtbl, blocks); }, [&]() { return nullptr; });
    const auto kfix0 = al_or(
      (!al_is_null(a_const)),
      [&]() -> AlVal {
        return xa_air_h2l_arg_fix_p(int64_t{0}, ak0, orig_args, args, kmap, valtbl, blocks);
      }
    );
    const auto kfix1 = al_or(
      (!al_is_null(b_const)),
      [&]() -> AlVal {
        return xa_air_h2l_arg_fix_p(int64_t{1}, ak1, orig_args, args, kmap, valtbl, blocks);
      }
    );
    const auto dvp = [&]() -> AlVal {
      if (al_equal(op, "h.fx.eq") && (!al_is_null(dst))) {
        return xa_air_h2l_fx_eq0_mod(
          orig_args,
          args,
          a_const,
          b_const,
          valtbl,
          blocks,
          xa_air_h2l_st_subst(st0)
        );
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(dvp)) {
      return xa_air_h2l_emit_fx_divisible(al_head(dvp), al_tail(dvp), dst, st0);
    } else if (!al_is_null(gai)) {
      return xa_air_h2l_emit_gen_arith(
        gai,
        al_nth(int64_t{0}, args),
        al_nth(int64_t{1}, args),
        dst,
        kfix0,
        kfix1,
        a_const,
        b_const,
        st0
      );
    } else if (!al_is_null(gci)) {
      return xa_air_h2l_emit_gen_cmp(
        gci,
        al_nth(int64_t{0}, args),
        al_nth(int64_t{1}, args),
        dst,
        kfix0,
        kfix1,
        a_const,
        b_const,
        st0
      );
    } else if (al_equal(op, "h.div") || al_equal(op, "h.mod")) {
      return xa_air_h2l_emit_gen_divmod(
        al_equal(op, "h.div"),
        al_nth(int64_t{0}, args),
        al_nth(int64_t{1}, args),
        dst,
        kfix0,
        kfix1,
        a_const,
        b_const,
        st0
      );
    } else {
      return xa_air_h2l_emit_fx(
        op,
        al_nth(int64_t{0}, args),
        al_nth(int64_t{1}, args),
        dst,
        attrs,
        kfix0,
        kfix1,
        a_const,
        b_const,
        st0
      );
    }
  } else {
    const auto rtn = xa_air_h2l_rt_op_name(op, args);
    if (al_is_null(rtn)) {
      return xa_air_h2l_emit_inst(
        al_if(al_eq(args, orig_args), [&]() { return ins; }, [&]() { return xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs); }),
        st0
      );
    } else {
      const auto br = xa_air_h2l_box_i64_idx_op(op, args, valtbl, st0);
      const auto rargs = al_head(br);
      const auto st1 = al_tail(br);
      const auto rattrs = xa_air_h2l_reuse_attrs(op, attrs);
      return xa_air_h2l_emit_facts(
        dsts,
        "call.rt",
        al_cons(al_list(al_sym("imm-sym"), rtn), rargs),
        facts,
        rattrs,
        st1
      );
    }
  }
}

/// Legalize container reads and f64 boxing, then dispatch runtime calls and arithmetic.
[[nodiscard]] AlVal xa_air_h2l_inst_slow(auto ins, auto op, auto dsts, auto orig_args, auto args, auto facts, auto src, auto attrs, auto valtbl, auto blocks, auto st0) {
  const auto kmap = xa_air_h2l_st_kmap(st0);
  const auto dst = al_if(al_is_pair(dsts), [&]() { return al_nth(int64_t{0}, al_head(dsts)); }, [&]() { return nullptr; });
  const auto d0ty = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_type(al_head(dsts)); }, [&]() { return nullptr; });
  const auto has_a0 = al_is_pair(args);
  const auto has_a1 = al_and(has_a0, [&]() -> AlVal { return al_is_pair(al_tail(args)); });
  const auto ak0 = al_if(al_is_null(attrs), [&]() { return nullptr; }, [&]() { return al_tail(xa_air_v_get_attr(attrs, "k0")); });
  const auto ak1 = al_if(al_is_null(attrs), [&]() { return nullptr; }, [&]() { return al_tail(xa_air_v_get_attr(attrs, "k1")); });
  const auto ak2 = al_if(al_is_null(attrs), [&]() { return nullptr; }, [&]() { return al_tail(xa_air_v_get_attr(attrs, "k2")); });
  if (al_equal(op, "h.vec.len") && (!(al_is_null(xa_air_h2l_vs_len_known(dst, st0))))) {
    return xa_air_h2l_emit_const_len(xa_air_h2l_vs_len_known(dst, st0), dst, st0);
  } else if (al_equal(op, "h.vec.len") &&
    al_truthy(has_a0) &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(int64_t{0}, args), kmap, valtbl, blocks, "vec"))) {
    return xa_air_h2l_lower_vec_len_op(orig_args, args, valtbl, st0, kmap, dst, has_a0, ak0);
  } else if (al_equal(op, "h.vec.ref") &&
    al_truthy(has_a0) &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(int64_t{0}, args), kmap, valtbl, blocks, "vec"))) {
    return xa_air_h2l_lower_vec_ref_op(
      orig_args,
      args,
      valtbl,
      blocks,
      st0,
      kmap,
      dst,
      has_a0,
      ak0,
      ak1
    );
  } else if (al_equal(op, "h.str.len") &&
    al_truthy(has_a0) &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(int64_t{0}, args), kmap, valtbl, blocks, "string"))) {
    return xa_air_h2l_lower_str_len_op(orig_args, args, st0, kmap, dst, has_a0, ak0);
  } else if (al_equal(op, "h.str.byte") &&
    al_truthy(has_a0) &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(int64_t{0}, args), kmap, valtbl, blocks, "string"))) {
    return xa_air_h2l_lower_str_byte_op(
      orig_args,
      args,
      valtbl,
      blocks,
      st0,
      kmap,
      dst,
      has_a0,
      ak0,
      ak1
    );
  } else if (al_equal(op, "h.map.get") &&
    (al_equal(ak0, "map") ||
      (al_is_pair(orig_args) &&
        al_truthy(xa_air_h2l_op_is_kind_p(al_nth(int64_t{0}, orig_args), kmap, "map"))) ||
      (al_truthy(has_a0) &&
        al_truthy(xa_air_h2l_op_is_kind_p(al_nth(int64_t{0}, args), kmap, "map"))))) {
    return xa_air_h2l_lower_map_get_op(
      orig_args,
      args,
      valtbl,
      blocks,
      st0,
      kmap,
      dst,
      has_a1,
      ak1
    );
  } else if (al_equal(op, "h.f64.box") &&
    (xa_list_len(args) == int64_t{1}) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl), "f64") &&
    (al_is_null(d0ty) || al_equal(d0ty, "val"))) {
    return xa_air_h2l_lower_f64_box_op(dsts, args, facts, attrs, st0, dst);
  } else if (al_equal(op, "h.f64.unbox") &&
    (xa_list_len(args) == int64_t{1}) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl), "val") &&
    al_equal(d0ty, "f64") &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(int64_t{0}, args), kmap, valtbl, blocks, "f64"))) {
    return xa_air_h2l_lower_f64_unbox_op(orig_args, args, st0, kmap, dst, has_a0, ak0);
  } else if (al_equal(op, "call.rt") &&
    al_is_pair(dsts) &&
    al_is_null(al_tail(dsts)) &&
    (al_is_null(d0ty) || al_equal(d0ty, "val")) &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-sym")) &&
    al_truthy([&]() -> AlVal {
      const auto cn = al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
      const auto ca = xa_air_v_get_attr(attrs, "cap");
      return al_and(
        (al_is_null(ca) || al_equal(al_str(al_tail(ca)), "ffi")),
        [&]() -> AlVal {
          return al_or(
            xa_air_h2l_ffi_f64_read_p(cn, args, valtbl),
            [&]() -> AlVal {
              return al_or(
                xa_air_h2l_ffi_f64_write_p(cn, args, valtbl),
                [&]() -> AlVal {
                  return xa_air_h2l_ffi_f64_dot_p(cn, args, dst, valtbl);
                }
              );
            }
          );
        }
      );
    }())) {
    const auto cn = al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
    if (al_truthy(xa_air_h2l_ffi_f64_read_p(cn, args, valtbl))) {
      return xa_air_h2l_emit_ffi_f64_read(
        al_equal(cn, "rt_ffi_read_f32"),
        args,
        orig_args,
        valtbl,
        blocks,
        kmap,
        dst,
        facts,
        attrs,
        st0
      );
    } else if (al_truthy(xa_air_h2l_ffi_f64_write_p(cn, args, valtbl))) {
      return xa_air_h2l_emit_ffi_f64_write(
        al_equal(cn, "rt_ffi_write_f32"),
        args,
        orig_args,
        valtbl,
        blocks,
        kmap,
        dst,
        attrs,
        st0
      );
    } else {
      return xa_air_h2l_emit_ffi_f64_dot(args, dst, facts, attrs, st0);
    }
  } else if (al_equal(op, "call.rt") &&
    al_is_pair(dsts) &&
    al_is_null(al_tail(dsts)) &&
    (al_is_null(d0ty) || al_equal(d0ty, "val")) &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-sym")) &&
    al_truthy([&]() -> AlVal {
      const auto cn = al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
      return al_or(
        al_and(
          al_equal(cn, "rt_ffi_memcpy"),
          [&]() -> AlVal {
            return al_and(
              (xa_list_len(args) == int64_t{4}),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto kc = xa_air_h2l_const_fixnum(al_nth(int64_t{3}, args), valtbl, blocks);
                  return ((!al_is_null(kc)) && (al_tail(kc) >= int64_t{0}) && (al_tail(kc) <= int64_t{64}));
                }();
              }
            );
          }
        ),
        [&]() -> AlVal {
          return al_and(
            al_equal(cn, "rt_ffi_copy_at"),
            [&]() -> AlVal {
              return al_and(
                (xa_list_len(args) == int64_t{6}),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto kc = xa_air_h2l_const_fixnum(al_nth(int64_t{5}, args), valtbl, blocks);
                    return ((!al_is_null(kc)) && (al_tail(kc) >= int64_t{0}) && (al_tail(kc) <= int64_t{64}));
                  }();
                }
              );
            }
          );
        }
      );
    }())) {
    const auto cat_p = al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args))), "rt_ffi_copy_at");
    return xa_air_h2l_emit_ffi_copy(
      cat_p,
      args,
      orig_args,
      al_tail(xa_air_h2l_const_fixnum(
        al_nth((al_truthy(cat_p) ? int64_t{5} : int64_t{3}), args),
        valtbl,
        blocks
      )),
      valtbl,
      blocks,
      kmap,
      dst,
      attrs,
      st0
    );
  } else if (al_equal(op, "call.rt") &&
    (al_is_null(dsts) ||
      (al_is_null(al_tail(dsts)) && (al_is_null(d0ty) || al_equal(d0ty, "val")))) &&
    al_is_pair(args) &&
    (xa_list_len(args) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-sym")) &&
    al_truthy([&]() -> AlVal {
      const auto cn = al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
      return (al_equal(cn, "rt_b_print") || al_equal(cn, "rt_b_print_err"));
    }()) &&
    al_truthy(xa_air_h2l_arg_kind_p(int64_t{1}, ak1, orig_args, args, kmap, "string"))) {
    const auto cn = (al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args))), "rt_b_print") ? "rt_b_print_str" : "rt_b_print_err_str");
    return xa_air_h2l_emit_inst(
      xa_air_mk_inst(
        dsts,
        "call.rt",
        al_list(al_list(al_sym("imm-sym"), cn), al_nth(int64_t{1}, args)),
        facts,
        src,
        attrs
      ),
      st0
    );
  } else if (al_equal(op, "call.rt") &&
    al_is_pair(dsts) &&
    al_is_null(al_tail(dsts)) &&
    (al_is_null(d0ty) || al_equal(d0ty, "val")) &&
    al_is_null(xa_air_v_get_attr(attrs, "cap")) &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-sym"))) {
    return xa_air_h2l_lower_rt_call(
      ins,
      dsts,
      orig_args,
      args,
      facts,
      src,
      attrs,
      valtbl,
      blocks,
      st0,
      kmap,
      dst,
      ak1,
      ak2
    );
  } else {
    return xa_air_h2l_lower_arith_or_rt(
      ins,
      op,
      dsts,
      orig_args,
      args,
      facts,
      src,
      attrs,
      valtbl,
      blocks,
      st0,
      kmap,
      dst,
      has_a0,
      has_a1,
      ak0,
      ak1
    );
  }
}

/// Skip a read replaced by a dominating one, fold a decided length comparison ('t / 'f), or lower normally (nil).
// local
[[nodiscard]] AlVal xa_air_h2l_vs_action(auto dsts, auto vs) {
  if ((!al_is_null(vs)) && al_is_pair(dsts) && al_is_null(al_tail(dsts))) {
    const auto dst = al_head(al_head(dsts));
    if (al_truthy(xa_sb_has_p(dst, al_at_c<0>(vs)))) {
      return al_sym("skip");
    } else {
      return xa_sb_get_val(dst, al_at_c<5>(vs));
    }
  } else {
    return nullptr;
  }
}

/// True when operand list `args` references SSA variable `vn`.
// local
[[nodiscard]] AlVal xa_air_h2l_args_has_var_p(auto args, auto vn) {
  if (al_is_null(args)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(args)), vn)) {
    return true;
  } else {
    return xa_air_h2l_args_has_var_p(al_tail(args), vn);
  }
}

/// True when `insts[j..lim)` reaches an `h.fx.*` instruction consuming `dst` after only pure non-trapping `h.const`/`copy` ops.
// local
[[nodiscard]] AlVal xa_air_h2l_fx_next_p(auto insts, auto j, auto lim, auto dst) {
  if (j >= lim) {
    return nullptr;
  } else {
    const auto ni = al_vec_ref(insts, j);
    const auto nop = al_str(xa_air_inst_op(ni));
    if (al_equal(nop, "h.const") || al_equal(nop, "h.copy") || al_equal(nop, "l.copy")) {
      return xa_air_h2l_fx_next_p(insts, al_fx_add(j, int64_t{1}), lim, dst);
    } else if (al_string_eq_at(nop, int64_t{0}, "h.fx.") &&
      ((!al_is_null(xa_air_h2l_fx_bin_l_op(nop))) ||
        (!al_is_null(xa_air_h2l_fx_cmp_l_op(nop))) ||
        al_equal(nop, "h.fx.mul") ||
        al_equal(nop, "h.fx.shl") ||
        al_equal(nop, "h.fx.shr") ||
        al_equal(nop, "h.fx.div") ||
        al_equal(nop, "h.fx.mod")) &&
      al_truthy(xa_air_h2l_args_has_var_p(xa_air_inst_args(ni), dst))) {
      return true;
    } else {
      return nullptr;
    }
  }
}

/// Tag an `rt_b_i64_vec_ref` call with transient `fxuse` when its result is immediately consumed by `h.fx.*`
/// (after only pure constants/copies) and the receiver may be an `i64-vec`, so out-of-range lanes trap `int` directly.
[[nodiscard]] AlVal xa_air_h2l_maybe_fxuse_inst(auto ins, auto insts, auto i, auto n, auto valtbl, auto blocks, auto st) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto dsts = xa_air_inst_dsts(ins);
  const auto args = xa_air_inst_args(ins);
  if (al_equal(op, "call.rt") &&
    al_is_pair(dsts) &&
    al_is_null(al_tail(dsts)) &&
    (!(al_is_null(al_nth(int64_t{0}, al_head(dsts))))) &&
    (xa_list_len(args) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-sym")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args))), "rt_b_i64_vec_ref") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val") &&
    al_truthy(xa_air_h2l_op_may_be_kind_p(
      xa_air_h2l_subst_op(al_nth(int64_t{1}, args), xa_air_h2l_st_subst(st)),
      xa_air_h2l_st_kmap(st),
      valtbl,
      blocks,
      "i64-vec"
    )) &&
    al_truthy(xa_air_h2l_fx_next_p(
      insts,
      al_fx_add(i, int64_t{1}),
      al_if((al_fx_add(i, int64_t{6}) < n), [&]() { return al_fx_add(i, int64_t{6}); }, [&]() { return n; }),
      al_nth(int64_t{0}, al_head(dsts))
    ))) {
    return xa_air_mk_inst(
      dsts,
      xa_air_inst_op(ins),
      args,
      xa_air_inst_facts(ins),
      xa_air_inst_src(ins),
      al_cons(al_list("fxuse", true), xa_air_inst_attrs(ins))
    );
  } else {
    return ins;
  }
}

