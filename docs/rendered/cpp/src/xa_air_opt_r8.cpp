// [Alien pure view (cpp) | 26 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

/// True when `k` is in integer list `ks`.
// local
[[nodiscard]] bool xa_air_r22_mem_i(auto ks, int64_t k) {
  if (al_is_null(ks)) {
    return false;
  } else if (al_head(ks) == k) {
    return true;
  } else {
    return xa_air_r22_mem_i(al_tail(ks), k);
  }
}

/// Seed `s61-m` with every `i64` param whose `(range lo hi)` fact lies inside signed 61-bit `[-2^60, 2^60-1]`.
// local
[[nodiscard]] AlVal xa_air_r22_seed_s61_ps(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    const auto p = al_head(ps);
    const auto nm = xa_air_v_param_name(p);
    const auto ty = al_str(xa_air_v_param_type(p));
    const auto rg = xa_air_r18rf_range_fact(xa_air_v_param_facts(p));
    return xa_air_r22_seed_s61_ps(
      al_tail(ps),
      [&]() -> AlVal {
        if (al_equal(ty, "i64") &&
          al_is_pair(rg) &&
          (al_head(rg) >= int64_t{-1152921504606846976LL}) &&
          (al_tail(rg) <= int64_t{1152921504606846975LL})) {
          return al_put(m, nm, true);
        } else {
          return m;
        }
      }()
    );
  }
}

/// Scan instructions of one block to mark every `i64` value guaranteed in `[-2^60, 2^60-1]` (`l.sar >= 3`, `l.sext`/`l.zext i32`).
// local
[[nodiscard]] AlVal xa_air_r22_s61_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto vt, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto ok = al_and(
      al_is_pair(ds),
      [&]() -> AlVal {
        return al_and(
          al_is_null(al_tail(ds)),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "i64"),
              [&]() -> AlVal {
                return al_and(
                  (xa_list_len(as) == int64_t{2}),
                  [&]() -> AlVal {
                    return al_or(
                      al_and(
                        al_equal(op, "l.sar"),
                        [&]() -> AlVal {
                          return al_and(
                            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")),
                            [&]() -> AlVal {
                              return al_and(
                                xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))),
                                [&]() -> AlVal {
                                  return ((xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{3}) &&
                                    (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{63}));
                                }
                              );
                            }
                          );
                        }
                      ),
                      [&]() -> AlVal {
                        return ((al_equal(op, "l.sext") || al_equal(op, "l.zext")) &&
                          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
                          al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
                          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
                          al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, as), vt)), "i32"));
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
    return xa_air_r22_s61_iv(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      vt,
      al_if(al_truthy(ok), [&]() { return al_put(m, xa_air_v_dst_name(al_head(ds)), true); }, [&]() { return m; })
    );
  }
}

/// Scan all blocks to collect initial `s61-m` and all block names targeted by any instruction-level `blk-ref`.
// local
[[nodiscard]] AlVal xa_air_r22_s61_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto vt, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto m1 = xa_air_r22_seed_s61_ps(xa_air_blk_params(blk), m);
    return xa_air_r22_s61_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      vt,
      xa_air_r22_s61_iv(iv, int64_t{0}, al_len(iv), vt, m1)
    );
  }
}

/// Collect instruction-level `blk-ref` targets across `ops`.
// local
[[nodiscard]] AlVal xa_air_r22_iref_ops(auto ops, auto m) {
  if (al_is_null(ops)) {
    return m;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("blk-ref"))) {
    return xa_air_r22_iref_ops(
      al_tail(ops),
      al_put(m, al_str(xa_air_v_op_arg1(al_head(ops))), true)
    );
  } else {
    return xa_air_r22_iref_ops(al_tail(ops), m);
  }
}

/// Collect instruction-level `blk-ref` targets across one block's instructions.
// local
[[nodiscard]] AlVal xa_air_r22_iref_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_air_r22_iref_iv(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_r22_iref_ops(xa_air_inst_args(al_vec_ref(iv, i)), m)
    );
  }
}

/// Collect instruction-level `blk-ref` targets across all blocks.
// local
[[nodiscard]] AlVal xa_air_r22_iref_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    return xa_air_r22_iref_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r22_iref_iv(iv, int64_t{0}, al_len(iv), m)
    );
  }
}

/// Check whether every incoming terminator edge to `(bnm, pidx)` passes a value in `s61-m` (or fixnum imm or self `pnm`).
/// Returns `(cons ok-p non-self-p)`.
// local
[[nodiscard]] AlVal xa_air_r22_in_ops(auto ops, std::string bnm, int64_t pidx, std::string pnm, auto s61_m, auto ok, auto nself) {
  if ((!al_truthy(ok)) || al_is_null(ops)) {
    return al_cons(ok, nself);
  } else {
    const auto a = al_head(ops);
    if (al_eq(xa_air_v_op_tag(a), al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(a)), bnm)) {
      const auto ea = xa_air_v_op_arg2(a);
      if (xa_list_len(ea) <= pidx) {
        return al_cons(nullptr, nullptr);
      } else {
        const auto v = al_nth(pidx, ea);
        const auto tg = xa_air_v_op_tag(v);
        if (al_eq(tg, al_sym("var")) && al_equal(xa_air_v_op_arg1(v), pnm)) {
          return xa_air_r22_in_ops(al_tail(ops), bnm, pidx, pnm, s61_m, ok, nself);
        } else if (al_eq(tg, al_sym("var")) && al_has(s61_m, xa_air_v_op_arg1(v))) {
          return xa_air_r22_in_ops(al_tail(ops), bnm, pidx, pnm, s61_m, ok, true);
        } else if (al_eq(tg, al_sym("imm-i")) && al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(v)))) {
          return xa_air_r22_in_ops(al_tail(ops), bnm, pidx, pnm, s61_m, ok, true);
        } else {
          return al_cons(nullptr, nullptr);
        }
      }
    } else if (al_eq(xa_air_v_op_tag(a), al_sym("sw-arm"))) {
      return xa_air_r22_in_ops(
        al_cons(al_nth(int64_t{2}, a), al_tail(ops)),
        bnm,
        pidx,
        pnm,
        s61_m,
        ok,
        nself
      );
    } else {
      return xa_air_r22_in_ops(al_tail(ops), bnm, pidx, pnm, s61_m, ok, nself);
    }
  }
}

/// Walk all blocks' terminators checking incoming args for param `(bnm, pidx, pnm)`.
// local
[[nodiscard]] bool xa_air_r22_param_s61_p(std::vector<AlVal> blks, int64_t b, int64_t nb, std::string bnm, int64_t pidx, std::string pnm, auto s61_m, auto nself) {
  if (b >= nb) {
    return al_truthy(nself);
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    const auto r = al_if(al_is_null(tm), [&]() { return al_cons(true, nself); }, [&]() { return xa_air_r22_in_ops(xa_air_term_args(tm), bnm, pidx, pnm, s61_m, true, nself); });
    if (!al_truthy(al_head(r))) {
      return false;
    } else {
      return xa_air_r22_param_s61_p(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        bnm,
        pidx,
        pnm,
        s61_m,
        al_tail(r)
      );
    }
  }
}

/// Promote block params of `blk` whose every incoming edge is already in `s61-m`.
// local
[[nodiscard]] AlVal xa_air_r22_s61_blk_ps(auto ps, int64_t pidx, std::string bnm, std::vector<AlVal> blks, int64_t nb, auto s61_m) {
  if (al_is_null(ps)) {
    return s61_m;
  } else {
    const auto p = al_head(ps);
    const auto nm = xa_air_v_param_name(p);
    const auto ty = al_str(xa_air_v_param_type(p));
    return xa_air_r22_s61_blk_ps(
      al_tail(ps),
      al_fx_add(pidx, int64_t{1}),
      bnm,
      blks,
      nb,
      [&]() -> AlVal {
        if (al_equal(ty, "i64") &&
          (!(al_has(s61_m, nm))) &&
          xa_air_r22_param_s61_p(blks, int64_t{0}, nb, bnm, pidx, nm, s61_m, nullptr)) {
          return al_put(s61_m, nm, true);
        } else {
          return s61_m;
        }
      }()
    );
  }
}

/// Promote `s61-m` across all non-handler blocks without instruction-level `blk-ref`s.
// local
[[nodiscard]] AlVal xa_air_r22_s61_params(std::vector<AlVal> blks, int64_t b, int64_t nb, auto iref_m, auto s61_m) {
  if (b >= nb) {
    return s61_m;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto bnm = al_str(xa_air_blk_name(blk));
    const auto s1 = [&]() -> AlVal {
      if ((b == int64_t{0}) ||
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) ||
        al_has(iref_m, bnm)) {
        return s61_m;
      } else {
        return xa_air_r22_s61_blk_ps(xa_air_blk_params(blk), int64_t{0}, bnm, blks, nb, s61_m);
      }
    }();
    return xa_air_r22_s61_params(blks, al_fx_add(b, int64_t{1}), nb, iref_m, s1);
  }
}

/// True when `T` is a scalar memory type supported by alias-free `l.store -> l.load` forwarding / self-store DSE.
// local
[[nodiscard]] bool xa_air_r22_mty_p(std::string ty) {
  return (al_equal(ty, "i8") ||
    al_equal(ty, "i16") ||
    al_equal(ty, "i32") ||
    al_equal(ty, "i64") ||
    al_equal(ty, "f64") ||
    al_equal(ty, "val"));
}

/// Derive sole-predecessor edge state `(list eq-m ne-m nn-m ld-m st-m)` for block `b` from `out-m`.
/// Inherits `eq-m`/`ne-m`/`nn-m` from `idom[b]`; inherits `ld-m`/`st-m` ONLY along a sole non-handler pred edge.
// local
[[nodiscard]] AlVal xa_air_r22_edge_st(int64_t b, std::vector<AlVal> blks, auto bi, auto preds_m, auto def_m, auto vt, auto iref_m, auto out_m, auto idom) {
  const auto idb = al_get(idom, b);
  const auto id_st = al_if(((b > int64_t{0}) && (!al_is_null(idb)) && al_has(out_m, idb)), [&]() { return al_get(out_m, idb); }, [&]() { return nullptr; });
  const auto eq0 = al_if(al_is_null(id_st), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{0}, id_st); });
  const auto ne0 = al_if(al_is_null(id_st), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{1}, id_st); });
  const auto nn0 = al_if(al_is_null(id_st), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{2}, id_st); });
  const auto ps = al_get(preds_m, b);
  const auto bblk = al_if((b > int64_t{0}), [&]() { return al_vec_ref(blks, b); }, [&]() { return nullptr; });
  const auto bnm = al_if(al_is_null(bblk), [&]() { return ""; }, [&]() { return al_str(xa_air_blk_name(bblk)); });
  const auto sole_p = ((b > int64_t{0}) &&
    al_is_pair(ps) &&
    al_is_null(al_tail(ps)) &&
    (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bblk), "handler")))) &&
    (!(al_has(iref_m, bnm))));
  const auto p_st = al_if((al_truthy(sole_p) && al_has(out_m, al_head(ps))), [&]() { return al_get(out_m, al_head(ps)); }, [&]() { return nullptr; });
  const auto ld0 = al_if(al_is_null(p_st), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{3}, p_st); });
  const auto st0 = al_if(al_is_null(p_st), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{4}, p_st); });
  if (!al_truthy(sole_p)) {
    return al_list(eq0, ne0, nn0, ld0, st0);
  } else {
    const auto p = al_head(ps);
    const auto pblk = al_vec_ref(blks, p);
    const auto tm = xa_air_blk_term(pblk);
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    if (!((!al_is_null(tm)) &&
      al_equal(al_str(xa_air_term_op(tm)), "br") &&
      (xa_list_len(tas) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")))) {
      return al_list(eq0, ne0, nn0, ld0, st0);
    } else {
      const auto tb = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
      const auto fb = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))));
      if (al_is_null(tb) || al_is_null(fb) || (tb == fb) || ((!(b == tb)) && (!(b == fb)))) {
        return al_list(eq0, ne0, nn0, ld0, st0);
      } else {
        const auto is_t = (b == tb);
        const auto ci = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, tas)));
        const auto cop = al_if(al_is_null(ci), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ci)); });
        const auto cas = al_if(al_is_null(ci), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ci); });
        if (!((xa_list_len(cas) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
          al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, cas), vt)), "i64") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas)))))) {
          return al_list(eq0, ne0, nn0, ld0, st0);
        } else {
          const auto x = xa_air_v_op_arg1(al_nth(int64_t{0}, cas));
          const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, cas));
          const auto eq1 = [&]() -> AlVal {
            if ((al_equal(cop, "l.eq") && al_truthy(is_t)) ||
              (al_equal(cop, "l.ne") && (!al_truthy(is_t)))) {
              return al_put(eq0, x, k);
            } else {
              return eq0;
            }
          }();
          const auto ne_old = al_get(ne0, x);
          const auto ne1 = [&]() -> AlVal {
            if (((al_equal(cop, "l.eq") && (!al_truthy(is_t))) ||
                (al_equal(cop, "l.ne") && al_truthy(is_t))) &&
              (!(xa_air_r22_mem_i(ne_old, k))) &&
              (xa_list_len(ne_old) < int64_t{8})) {
              return al_put(ne0, x, al_cons(k, ne_old));
            } else {
              return ne0;
            }
          }();
          const auto nn1 = [&]() -> AlVal {
            if ((al_equal(cop, "l.lt") && (!al_truthy(is_t)) && (k >= int64_t{0})) ||
              (al_equal(cop, "l.ge") && al_truthy(is_t) && (k >= int64_t{0})) ||
              (al_equal(cop, "l.le") && (!al_truthy(is_t)) && (k >= int64_t{-1})) ||
              (al_equal(cop, "l.gt") && al_truthy(is_t) && (k >= int64_t{-1})) ||
              (al_equal(cop, "l.ult") && al_truthy(is_t) && (k > int64_t{0})) ||
              (al_equal(cop, "l.ule") && al_truthy(is_t) && (k >= int64_t{0}))) {
              return al_put(nn0, x, true);
            } else {
              return nn0;
            }
          }();
          return al_list(eq1, ne1, nn1, ld0, st0);
        }
      }
    }
  }
}

/// Rewrite one block's instructions for R22-A (eq/ne folding, sub-zero fold, 61-bit sar-shl unbox, self-store DSE & fwd).
// local
[[nodiscard]] AlVal xa_air_r22_fold_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto vt, auto def_m, auto href_m, auto s61_m, auto eq_m, auto ne_m, auto nn_m, auto ld_m, auto st_m, auto sub_m, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }),
      def_m,
      ld_m,
      st_m,
      sub_m,
      chg
    );
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto plain = (al_is_null(xa_air_inst_attrs(ins)) && al_is_null(xa_air_inst_facts(ins)));
    const auto one_d = al_and(plain, [&]() -> AlVal { return (al_is_pair(ds) && al_is_null(al_tail(ds))); });
    const auto dnm = al_if(al_truthy(one_d), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return ""; });
    const auto dty = al_if(al_truthy(one_d), [&]() { return al_str(xa_air_v_dst_type(al_head(ds))); }, [&]() { return ""; });
    if (al_truthy(plain) &&
      al_equal(op, "l.store") &&
      (xa_list_len(as) == int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      xa_air_r22_mty_p(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as)))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{2}, as)) >= int64_t{0})) {
      const auto ty = al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      const auto b = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto off = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
      const auto vop = xa_air_opt_subst_resolve(al_nth(int64_t{3}, as), sub_m, int64_t{0});
      const auto key = al_cat(ty, "|", b, "|", al_str(off));
      const auto vnm = al_if(al_eq(xa_air_v_op_tag(vop), al_sym("var")), [&]() { return xa_air_v_op_arg1(vop); }, [&]() { return ""; });
      const auto v_ok = ((!(al_equal(vnm, ""))) && al_equal(al_str(xa_air_v_op_type(vop, vt)), ty));
      if (al_truthy(v_ok) && al_equal(al_get(ld_m, vnm), key)) {
        return xa_air_r22_fold_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          def_m,
          href_m,
          s61_m,
          eq_m,
          ne_m,
          nn_m,
          ld_m,
          st_m,
          sub_m,
          acc,
          true
        );
      } else {
        const auto st1 = al_if(al_truthy(v_ok), [&]() { return al_put(AlMap{}, key, al_cons(vop, ty)); }, [&]() { return AlMap{}; });
        return xa_air_r22_fold_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          def_m,
          href_m,
          s61_m,
          eq_m,
          ne_m,
          nn_m,
          AlMap{},
          st1,
          sub_m,
          al_cons(ins, acc),
          chg
        );
      }
    } else if (al_truthy(one_d) &&
      al_equal(op, "l.load") &&
      (xa_list_len(as) == int64_t{3}) &&
      xa_air_r22_mty_p(dty) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), dty) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{2}, as)) >= int64_t{0})) {
      const auto key = al_cat(dty, "|", xa_air_v_op_arg1(al_nth(int64_t{1}, as)), "|", al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, as))));
      const auto hit = al_get(st_m, key);
      if (al_is_pair(hit) && al_equal(al_tail(hit), dty) && (!(al_has(href_m, dnm)))) {
        return xa_air_r22_fold_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          def_m,
          href_m,
          s61_m,
          eq_m,
          ne_m,
          nn_m,
          ld_m,
          st_m,
          al_put(sub_m, dnm, al_head(hit)),
          acc,
          true
        );
      } else {
        return xa_air_r22_fold_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          def_m,
          href_m,
          s61_m,
          eq_m,
          ne_m,
          nn_m,
          al_put(ld_m, dnm, key),
          al_put(st_m, key, al_cons(al_list(al_sym("var"), dnm), dty)),
          sub_m,
          al_cons(ins, acc),
          chg
        );
      }
    } else if (al_truthy(one_d) &&
      (al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      al_equal(dty, "b1") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, as), vt)), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
      const auto x0 = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto k0 = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto xi = al_if((k0 == int64_t{0}), [&]() { return al_get(def_m, x0); }, [&]() { return nullptr; });
      const auto xop = al_if(al_is_null(xi), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(xi)); });
      const auto xas = al_if(al_is_null(xi), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(xi); });
      const auto sub_ok = al_and(
        al_equal(xop, "l.sub"),
        [&]() -> AlVal {
          return al_and(
            al_is_null(xa_air_inst_attrs(xi)),
            [&]() -> AlVal {
              return al_and(
                al_is_null(xa_air_inst_facts(xi)),
                [&]() -> AlVal {
                  return al_and(
                    (xa_list_len(xas) == int64_t{2}),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xas)), al_sym("var")),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, xas), vt)), "i64"),
                            [&]() -> AlVal {
                              return al_and(
                                al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xas)), al_sym("imm-i")),
                                [&]() -> AlVal {
                                  return xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, xas)));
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
      const auto x = al_if(al_truthy(sub_ok), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, xas)); }, [&]() { return x0; });
      const auto k = al_if(al_truthy(sub_ok), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{1}, xas)); }, [&]() { return k0; });
      const auto is_eq = al_equal(op, "l.eq");
      const auto fold_v = [&]() -> AlVal {
        if ((al_has(eq_m, x) && (al_get(eq_m, x) == k)) ||
          (al_truthy(sub_ok) && al_has(eq_m, x0) && (al_get(eq_m, x0) == int64_t{0}))) {
          if (al_truthy(is_eq)) {
            return al_sym("b1-t");
          } else {
            return al_sym("b1-f");
          }
        } else if (al_has(eq_m, x) ||
          xa_air_r22_mem_i(al_get(ne_m, x), k) ||
          (al_truthy(sub_ok) && (al_has(eq_m, x0) || xa_air_r22_mem_i(al_get(ne_m, x0), int64_t{0})))) {
          if (al_truthy(is_eq)) {
            return al_sym("b1-f");
          } else {
            return al_sym("b1-t");
          }
        } else {
          return nullptr;
        }
      }();
      if (!al_is_null(fold_v)) {
        const auto ni = xa_air_mk_inst(
          ds,
          "l.eq",
          al_if(al_eq(fold_v, al_sym("b1-t")), [&]() { return sexp(sexp(al_sym("imm-i"), int64_t{0}), sexp(al_sym("imm-i"), int64_t{0})); }, [&]() { return sexp(sexp(al_sym("imm-i"), int64_t{0}), sexp(al_sym("imm-i"), int64_t{1})); }),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        );
        return xa_air_r22_fold_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          al_put(def_m, dnm, ni),
          href_m,
          s61_m,
          eq_m,
          ne_m,
          nn_m,
          ld_m,
          st_m,
          sub_m,
          al_cons(ni, acc),
          true
        );
      } else if (al_truthy(sub_ok)) {
        const auto ni = xa_air_mk_inst(
          ds,
          op,
          al_list(al_nth(int64_t{0}, xas), al_nth(int64_t{1}, xas)),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        );
        return xa_air_r22_fold_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          al_put(def_m, dnm, ni),
          href_m,
          s61_m,
          eq_m,
          ne_m,
          nn_m,
          ld_m,
          st_m,
          sub_m,
          al_cons(ni, acc),
          true
        );
      } else {
        return xa_air_r22_fold_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          def_m,
          href_m,
          s61_m,
          eq_m,
          ne_m,
          nn_m,
          ld_m,
          st_m,
          sub_m,
          al_cons(ins, acc),
          chg
        );
      }
    } else if (al_truthy(one_d) &&
      al_equal(op, "l.sar") &&
      al_equal(dty, "i64") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
      const auto xi = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      const auto xop = al_if(al_is_null(xi), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(xi)); });
      const auto xas = al_if(al_is_null(xi), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(xi); });
      const auto ni = [&]() -> AlVal {
        if ((al_equal(xop, "l.sub") || al_equal(xop, "l.add")) &&
          (xa_list_len(xas) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xas)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xas)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, xas))))) {
          const auto k2 = xa_air_v_op_arg1(al_nth(int64_t{1}, xas));
          const auto shi = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, xas)));
          if (((k2 & int64_t{7}) == int64_t{0}) &&
            (k2 >= int64_t{-8192}) &&
            (k2 <= int64_t{8192}) &&
            (!al_is_null(shi)) &&
            al_equal(al_str(xa_air_inst_op(shi)), "l.shl") &&
            (xa_list_len(xa_air_inst_args(shi)) == int64_t{2}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(shi))), al_sym("var")) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(shi))), al_sym("imm-i")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(shi))), int64_t{3})) {
            const auto wnm = xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(shi)));
            const auto dk = al_shr(k2, int64_t{3});
            const auto delta = al_if(al_equal(xop, "l.sub"), [&]() { return al_fx_sub(int64_t{0}, dk); }, [&]() { return dk; });
            if (al_has(s61_m, wnm) &&
              ((delta == int64_t{0}) ||
                ((delta < int64_t{0}) && (delta >= int64_t{-1024}) && al_has(nn_m, wnm)))) {
              return xa_air_mk_inst(
                ds,
                xop,
                al_list(al_list(al_sym("var"), wnm), al_list(al_sym("imm-i"), dk)),
                nullptr,
                xa_air_inst_src(ins),
                nullptr
              );
            } else {
              return nullptr;
            }
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      }();
      if (!al_is_null(ni)) {
        return xa_air_r22_fold_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          al_put(def_m, dnm, ni),
          href_m,
          s61_m,
          eq_m,
          ne_m,
          nn_m,
          ld_m,
          st_m,
          sub_m,
          al_cons(ni, acc),
          true
        );
      } else {
        return xa_air_r22_fold_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          def_m,
          href_m,
          s61_m,
          eq_m,
          ne_m,
          nn_m,
          ld_m,
          st_m,
          sub_m,
          al_cons(ins, acc),
          chg
        );
      }
    } else if (al_truthy(xa_air_r17sp_pure_op_p(op)) || al_equal(op, "l.load") || al_equal(op, "l.loadx")) {
      return xa_air_r22_fold_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        def_m,
        href_m,
        s61_m,
        eq_m,
        ne_m,
        nn_m,
        ld_m,
        st_m,
        sub_m,
        al_cons(ins, acc),
        chg
      );
    } else {
      return xa_air_r22_fold_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        def_m,
        href_m,
        s61_m,
        eq_m,
        ne_m,
        nn_m,
        AlMap{},
        AlMap{},
        sub_m,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

/// RPO walk for R22-A across all blocks of a function.
// local
[[nodiscard]] AlVal xa_air_r22_rpo(auto rpo, std::vector<AlVal> blks, auto bi, auto preds_m, auto idom, auto vt, auto def_m, auto href_m, auto iref_m, auto s61_m, int64_t nb, auto out_m, auto sub_m, auto edits, auto chg) {
  if (al_is_null(rpo)) {
    return al_list(xa_air_r2_apply_edits(blks, int64_t{0}, nb, edits, nullptr), sub_m, chg);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto es = xa_air_r22_edge_st(b, blks, bi, preds_m, def_m, vt, iref_m, out_m, idom);
    const auto r = xa_air_r22_fold_iv(
      iv,
      int64_t{0},
      al_len(iv),
      vt,
      def_m,
      href_m,
      s61_m,
      al_nth(int64_t{0}, es),
      al_nth(int64_t{1}, es),
      al_nth(int64_t{2}, es),
      al_nth(int64_t{3}, es),
      al_nth(int64_t{4}, es),
      sub_m,
      nullptr,
      nullptr
    );
    const auto bchg = al_nth(int64_t{5}, r);
    const auto edits1 = [&]() -> AlVal {
      if (al_truthy(bchg)) {
        return al_put(edits, b, xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ));
      } else {
        return edits;
      }
    }();
    const auto ost = al_list(
      al_nth(int64_t{0}, es),
      al_nth(int64_t{1}, es),
      al_nth(int64_t{2}, es),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r)
    );
    return xa_air_r22_rpo(
      al_tail(rpo),
      blks,
      bi,
      preds_m,
      idom,
      vt,
      al_nth(int64_t{1}, r),
      href_m,
      iref_m,
      s61_m,
      nb,
      al_put(out_m, b, ost),
      al_nth(int64_t{4}, r),
      edits1,
      al_or(chg, [&]() -> AlVal { return bchg; })
    );
  }
}

/// Extract `(len-is N)` when facts list `fs` carries both `(kind i32-vec)` and `(len-is N)` (`N > 0`), else -1.
// local
[[nodiscard]] int64_t xa_air_r22_facts_i32len(auto fs, auto has_k, int64_t n) {
  if (al_is_null(fs)) {
    if (al_truthy(has_k) && (n > int64_t{0})) {
      return n;
    } else {
      return int64_t{-1};
    }
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "kind") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_equal(al_str(al_head(al_tail(al_head(fs)))), "i32-vec")) {
    return xa_air_r22_facts_i32len(al_tail(fs), true, n);
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "len-is") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_truthy(xa_air_s3_fixnum_p(al_head(al_tail(al_head(fs))))) &&
    (al_head(al_tail(al_head(fs))) > int64_t{0})) {
    return xa_air_r22_facts_i32len(al_tail(fs), has_k, al_head(al_tail(al_head(fs))));
  } else {
    return xa_air_r22_facts_i32len(al_tail(fs), has_k, n);
  }
}

/// Find `(kind i32-vec) (len-is N)` in parameter list `ps` for `base`, else -1.
// local
[[nodiscard]] int64_t xa_air_r22_param_i32len(auto ps, std::string base) {
  if (al_is_null(ps)) {
    return int64_t{-1};
  } else if (al_equal(xa_air_v_param_name(al_head(ps)), base)) {
    return xa_air_r22_facts_i32len(xa_air_v_param_facts(al_head(ps)), nullptr, int64_t{-1});
  } else {
    return xa_air_r22_param_i32len(al_tail(ps), base);
  }
}

/// Proven `i32-vec` length of `base` dominating block `b1`, or -1.
// local
[[nodiscard]] int64_t xa_air_r22_i32v_len(auto fn, std::vector<AlVal> blks, std::string base, int64_t b1, auto vt, auto def_m, auto idom, int64_t nb) {
  const auto pl = xa_air_r22_param_i32len(xa_air_fn_params(fn), base);
  if (pl > int64_t{0}) {
    return pl;
  } else {
    const auto ve = al_get(vt, base);
    const auto db = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{3}, ve); });
    if ((!al_is_int(db)) ||
      (db < int64_t{0}) ||
      (!((db == b1) || al_truthy(xa_air_r1_dom_p(db, b1, idom, nb))))) {
      return int64_t{-1};
    } else {
      const auto bpl = xa_air_r22_param_i32len(xa_air_blk_params(al_vec_ref(blks, db)), base);
      if (bpl > int64_t{0}) {
        return bpl;
      } else {
        const auto ins = al_get(def_m, base);
        if (al_is_null(ins)) {
          return int64_t{-1};
        } else {
          return xa_air_r22_facts_i32len(xa_air_inst_facts(ins), nullptr, int64_t{-1});
        }
      }
    }
  }
}

/// True when instruction `ins` in `B2` is safe to speculate into `B1` (pure non-trapping ALU/cast or proven-in-bounds `i32-vec` load).
// local
[[nodiscard]] bool xa_air_r22_za_inst_ok_p(auto ins, auto fn, std::vector<AlVal> blks, int64_t b1, auto vt, auto def_m, auto idom, int64_t nb, auto rm) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto as = xa_air_inst_args(ins);
  if ((!al_is_null(xa_air_inst_attrs(ins))) || (!al_is_null(xa_air_inst_facts(ins)))) {
    return false;
  } else if (al_equal(op, "l.sext") ||
    al_equal(op, "l.zext") ||
    al_equal(op, "l.trunc") ||
    al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.shr") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne")) {
    return true;
  } else if (al_equal(op, "l.load") &&
    (xa_list_len(as) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, as))))) {
    const auto disp = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
    const auto blen = xa_air_r22_i32v_len(
      fn,
      blks,
      xa_air_v_op_arg1(al_nth(int64_t{1}, as)),
      b1,
      vt,
      def_m,
      idom,
      nb
    );
    return ((blen > int64_t{0}) &&
      (blen <= int64_t{268435455}) &&
      (disp >= int64_t{11}) &&
      ((al_fx_sub(disp, int64_t{11}) & int64_t{3}) == int64_t{0}) &&
      (al_shr(al_fx_sub(disp, int64_t{11}), int64_t{2}) < blen));
  } else if (al_equal(op, "l.loadx") &&
    (xa_list_len(as) == int64_t{5}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("imm-i")) &&
    al_equal(xa_air_v_op_arg1(al_nth(int64_t{3}, as)), int64_t{4}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, as)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{4}, as))))) {
    const auto disp = xa_air_v_op_arg1(al_nth(int64_t{4}, as));
    const auto blen = xa_air_r22_i32v_len(
      fn,
      blks,
      xa_air_v_op_arg1(al_nth(int64_t{1}, as)),
      b1,
      vt,
      def_m,
      idom,
      nb
    );
    const auto irg = al_get(rm, xa_air_v_op_arg1(al_nth(int64_t{2}, as)));
    return ((blen > int64_t{0}) &&
      (blen <= int64_t{268435455}) &&
      (disp >= int64_t{11}) &&
      ((al_fx_sub(disp, int64_t{11}) & int64_t{3}) == int64_t{0}) &&
      al_is_pair(irg) &&
      (al_head(irg) >= int64_t{0}) &&
      (al_tail(irg) <= int64_t{268435455}) &&
      (al_fx_add(al_shr(al_fx_sub(disp, int64_t{11}), int64_t{2}), al_tail(irg)) < blen));
  } else {
    return false;
  }
}

/// Check all instructions `i..lim-1` in `iv` are safe to speculate into `b1`.
// local
[[nodiscard]] bool xa_air_r22_za_iv_ok_p(std::vector<AlVal> iv, int64_t i, int64_t lim, auto fn, std::vector<AlVal> blks, int64_t b1, auto vt, auto def_m, auto idom, int64_t nb, auto rm) {
  if (i >= lim) {
    return true;
  } else if (!(xa_air_r22_za_inst_ok_p(al_vec_ref(iv, i), fn, blks, b1, vt, def_m, idom, nb, rm))) {
    return false;
  } else {
    return xa_air_r22_za_iv_ok_p(
      iv,
      al_fx_add(i, int64_t{1}),
      lim,
      fn,
      blks,
      b1,
      vt,
      def_m,
      idom,
      nb,
      rm
    );
  }
}

/// Extract `v` when `ins` is plain `(= (cnm b1) (l.eq v (i 0)))` with `v` an `i64` var, else `""`.
// local
[[nodiscard]] std::string xa_air_r22_za_eq0_var(auto ins, std::string cnm, auto vt) {
  const auto ds = xa_air_inst_dsts(ins);
  const auto as = xa_air_inst_args(ins);
  if (al_is_null(xa_air_inst_attrs(ins)) &&
    al_is_null(xa_air_inst_facts(ins)) &&
    al_equal(al_str(xa_air_inst_op(ins)), "l.eq") &&
    al_is_pair(ds) &&
    al_is_null(al_tail(ds)) &&
    al_equal(xa_air_v_dst_name(al_head(ds)), cnm) &&
    al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "b1") &&
    (xa_list_len(as) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
    al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, as), vt)), "i64") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
    al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{0})) {
    return xa_air_v_op_arg1(al_nth(int64_t{0}, as));
  } else {
    return "";
  }
}

/// Collect elements `i..lim-1` of `iv` onto `acc`, replacing `(l.sext (type i64) x_i32)` with `(l.zext (type i64) x_i32)`
/// in-place when its dest equals `ztarget` (and `ztarget` has single use, so x86-64 fuses directly into `op 42`/`135`!).
// local
[[nodiscard]] AlVal xa_air_r22_za_take_z(std::vector<AlVal> iv, int64_t i, int64_t lim, std::string ztarget, auto vt, auto acc) {
  if (i >= lim) {
    return acc;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto ni = [&]() -> AlVal {
      if ((!(al_equal(ztarget, ""))) &&
        al_is_null(xa_air_inst_attrs(ins)) &&
        al_is_null(xa_air_inst_facts(ins)) &&
        al_equal(al_str(xa_air_inst_op(ins)), "l.sext") &&
        al_is_pair(ds) &&
        al_is_null(al_tail(ds)) &&
        al_equal(xa_air_v_dst_name(al_head(ds)), ztarget) &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
        al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, as), vt)), "i32")) {
        return xa_air_mk_inst(ds, "l.zext", as, nullptr, xa_air_inst_src(ins), nullptr);
      } else {
        return ins;
      }
    }();
    return xa_air_r22_za_take_z(iv, al_fx_add(i, int64_t{1}), lim, ztarget, vt, al_cons(ni, acc));
  }
}

/// True when `b1` is itself a non-entry continuation of a short-circuit chain targeting `f-op`
/// (sole pred `p0` ends in `(br _ (blk b1) f-op)`), preserving the primary fast filter on `p0`.
// local
[[nodiscard]] bool xa_air_r22_za_chained_p(int64_t b1, std::vector<AlVal> blks, auto preds_m, auto f_op) {
  const auto ps1 = al_get(preds_m, b1);
  if (!(al_is_pair(ps1) && al_is_null(al_tail(ps1)))) {
    return false;
  } else {
    const auto p0 = al_head(ps1);
    const auto tm0 = xa_air_blk_term(al_vec_ref(blks, p0));
    const auto tas0 = al_if(al_is_null(tm0), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm0); });
    return ((!al_is_null(tm0)) &&
      al_equal(al_str(xa_air_term_op(tm0)), "br") &&
      (xa_list_len(tas0) == int64_t{3}) &&
      al_equal(al_nth(int64_t{2}, tas0), f_op));
  }
}

/// RPO pass collapsing `(v1 == 0) && (v2 == 0)` -> `((v1 | v2) == 0)` across sole-pred pure/in-bounds `B1 -> B2`
/// when `B1` is already a chained arm (`A && B && C` -> `A && ((B | C) == 0)`), rewriting single-use `l.sext(i32)`
/// in-place to zero-extending `l.zext(i32)` so x86-64 emits 1-cycle zero-STLF `op 42`/`op 135`.
// local
[[nodiscard]] AlVal xa_air_r22_za_rpo(auto rpo, auto fn, std::vector<AlVal> blks, auto bi, auto preds_m, auto idom, auto vt, auto def_m, auto uc_m, auto iref_m, int64_t nb, auto rm_entry, auto out_rm_m, auto edits, auto merged, int64_t fid, auto chg) {
  if (al_is_null(rpo)) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_r2_apply_edits(blks, int64_t{0}, nb, edits, nullptr); }, [&]() { return blks; }), chg);
  } else {
    const auto b1 = al_head(rpo);
    const auto blk1 = al_vec_ref(blks, b1);
    const auto iv1 = xa_air_blk_insts(blk1);
    const auto n1 = al_len(iv1);
    const auto rm_in = al_if((b1 == int64_t{0}), [&]() { return rm_entry; }, [&]() { return xa_air_r20_rf_edge_rm(b1, blks, bi, preds_m, def_m, vt, out_rm_m, idom); });
    const auto rm0 = xa_air_r18rf_seed_params(xa_air_blk_params(blk1), rm_in);
    const auto tm1 = xa_air_blk_term(blk1);
    const auto tas1 = al_if(al_is_null(tm1), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm1); });
    const auto ok1 = ((!(al_has(merged, b1))) &&
      (n1 >= int64_t{1}) &&
      (!al_is_null(tm1)) &&
      al_equal(al_str(xa_air_term_op(tm1)), "br") &&
      (xa_list_len(tas1) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas1)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas1)), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, tas1))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas1)), al_sym("blk-ref")) &&
      xa_air_r22_za_chained_p(b1, blks, preds_m, al_nth(int64_t{2}, tas1)));
    const auto c1nm = al_if(al_truthy(ok1), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, tas1)); }, [&]() { return ""; });
    const auto v1nm = al_if((al_truthy(ok1) && al_equal(al_get(uc_m, c1nm), int64_t{1})), [&]() { return xa_air_r22_za_eq0_var(al_vec_ref(iv1, al_fx_sub(n1, int64_t{1})), c1nm, vt); }, [&]() { return ""; });
    const auto b2 = al_if((!(al_equal(v1nm, ""))), [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas1)))); }, [&]() { return nullptr; });
    const auto ps2 = al_if(al_is_null(b2), [&]() { return nullptr; }, [&]() { return al_get(preds_m, b2); });
    const auto blk2 = [&]() -> AlVal {
      if ((!al_is_null(b2)) &&
        (!(b2 == b1)) &&
        (!(al_has(merged, b2))) &&
        al_is_pair(ps2) &&
        al_is_null(al_tail(ps2)) &&
        (al_head(ps2) == b1)) {
        return al_vec_ref(blks, b2);
      } else {
        return nullptr;
      }
    }();
    const auto b2nm = al_if(al_is_null(blk2), [&]() { return ""; }, [&]() { return al_str(xa_air_blk_name(blk2)); });
    const auto iv2 = al_if(al_is_null(blk2), [&]() { return nullptr; }, [&]() { return xa_air_blk_insts(blk2); });
    const auto n2 = (al_is_null(iv2) ? int64_t{0} : al_len(iv2));
    const auto tm2 = al_if(al_is_null(blk2), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(blk2); });
    const auto tas2 = al_if(al_is_null(tm2), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm2); });
    const auto ok2 = ((!al_is_null(blk2)) &&
      al_is_null(xa_air_blk_params(blk2)) &&
      (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk2), "handler")))) &&
      (!(al_has(iref_m, b2nm))) &&
      (n2 >= int64_t{1}) &&
      (n2 <= int64_t{4}) &&
      (!al_is_null(tm2)) &&
      al_equal(al_str(xa_air_term_op(tm2)), "br") &&
      (xa_list_len(tas2) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas2)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas2)), al_sym("blk-ref")) &&
      al_equal(al_nth(int64_t{2}, tas2), al_nth(int64_t{2}, tas1)) &&
      (!(al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas2))), b2nm))));
    const auto c2nm = al_if(al_truthy(ok2), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, tas2)); }, [&]() { return ""; });
    const auto v2nm = al_if((al_truthy(ok2) && al_equal(al_get(uc_m, c2nm), int64_t{1})), [&]() { return xa_air_r22_za_eq0_var(al_vec_ref(iv2, al_fx_sub(n2, int64_t{1})), c2nm, vt); }, [&]() { return ""; });
    const auto fire = ((!(al_equal(v2nm, ""))) &&
      xa_air_r22_za_iv_ok_p(
        iv2,
        int64_t{0},
        al_fx_sub(n2, int64_t{1}),
        fn,
        blks,
        b1,
        vt,
        def_m,
        idom,
        nb,
        rm0
      ));
    if (!al_truthy(fire)) {
      return xa_air_r22_za_rpo(
        al_tail(rpo),
        fn,
        blks,
        bi,
        preds_m,
        idom,
        vt,
        def_m,
        uc_m,
        iref_m,
        nb,
        rm_entry,
        al_put(out_rm_m, b1, rm0),
        edits,
        merged,
        fid,
        chg
      );
    } else {
      const auto src2 = xa_air_inst_src(al_vec_ref(iv2, al_fx_sub(n2, int64_t{1})));
      const auto z1 = al_if(al_equal(al_get(uc_m, v1nm), int64_t{1}), [&]() { return v1nm; }, [&]() { return ""; });
      const auto z2 = al_if(al_equal(al_get(uc_m, v2nm), int64_t{1}), [&]() { return v2nm; }, [&]() { return ""; });
      const auto p1 = xa_air_r22_za_take_z(iv1, int64_t{0}, al_fx_sub(n1, int64_t{1}), z1, vt, nullptr);
      const auto p2 = xa_air_r22_za_take_z(iv2, int64_t{0}, al_fx_sub(n2, int64_t{1}), z2, vt, p1);
      const auto fr = xa_air_opt_fresh_var("_r22zo_", fid, vt);
      const auto ornm = al_head(fr);
      const auto fid1 = al_tail(fr);
      const auto i_or = xa_air_mk_inst(
        al_list(al_list(ornm, "i64")),
        "l.or",
        al_list(al_list(al_sym("var"), v1nm), al_list(al_sym("var"), v2nm)),
        nullptr,
        src2,
        nullptr
      );
      const auto i_eq = xa_air_mk_inst(
        al_list(al_list(c2nm, "b1")),
        "l.eq",
        al_list(al_list(al_sym("var"), ornm), sexp(al_sym("imm-i"), int64_t{0})),
        nullptr,
        src2,
        nullptr
      );
      const auto niv1 = xa_air_list_to_vec(al_reverse(al_cons(i_eq, al_cons(i_or, p2))));
      const auto nb1 = xa_air_mk_blk(
        b1,
        xa_air_blk_name(blk1),
        xa_air_blk_params(blk1),
        niv1,
        tm2,
        xa_air_blk_attrs(blk1)
      );
      return xa_air_r22_za_rpo(
        al_tail(rpo),
        fn,
        blks,
        bi,
        preds_m,
        idom,
        vt,
        def_m,
        uc_m,
        iref_m,
        nb,
        rm_entry,
        al_put(out_rm_m, b1, rm0),
        al_put(edits, b1, nb1),
        al_put(al_put(merged, b1, true), b2, true),
        fid1,
        true
      );
    }
  }
}

/// General-purpose AIR-L branchless zero-and pass: collapses `(v1 == 0) && (v2 == 0)` -> `((v1 | v2) == 0)` when
/// `B2` contains only pure ALU/cast or proven-in-bounds `i32-vec` loads (up to `rem` rounds).
// local
[[nodiscard]] AlVal xa_air_r22_za_rounds(auto fn, int64_t rem) {
  if ((rem <= int64_t{0}) || (!al_truthy(xa_air_opt_loop_enabled_p(fn)))) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto bi = xa_air_fn_blkidx(fn);
    const auto pri = xa_air_opt_blks_pri(blks, bi);
    const auto preds_m = al_nth(int64_t{0}, pri);
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    if (!(xa_list_len(rpo) == nb)) {
      return fn;
    } else {
      const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
      const auto uc_m = xa_air_opt_count_uses_blks(blks, int64_t{0}, nb, AlMap{});
      const auto iref_m = xa_air_r22_iref_blks(blks, int64_t{0}, nb, AlMap{});
      const auto rm0 = xa_air_r18rf_seed_params(xa_air_fn_params(fn), AlMap{});
      const auto r = xa_air_r22_za_rpo(
        rpo,
        fn,
        blks,
        bi,
        preds_m,
        idom,
        vt,
        def_m,
        uc_m,
        iref_m,
        nb,
        rm0,
        AlMap{},
        AlMap{},
        AlMap{},
        int64_t{0},
        nullptr
      );
      if (!al_truthy(al_tail(r))) {
        return fn;
      } else {
        return xa_air_r22_za_rounds(
          xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, al_head(r)))),
          al_fx_sub(rem, int64_t{1})
        );
      }
    }
  }
}

/// General-purpose AIR-L R22 pass: dominated `l.eq`/`l.ne` folding, `(l.sub x C) == 0 -> x == C`,
/// 61-bit all-`sar-3` loop-param unbox, alias-free self-store DSE / forwarding, and branchless zero-and collapse.
[[nodiscard]] AlVal xa_air_opt_r22_fn(auto fn) {
  const auto f1 = [&]() -> AlVal {
    if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
      return fn;
    } else {
      const auto blks = xa_air_fn_blocks(fn);
      const auto nb = al_len(blks);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto bi = xa_air_fn_blkidx(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto preds_m = al_nth(int64_t{0}, pri);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
        const auto href_m = xa_air_r18_href_blks(blks, int64_t{0}, nb, AlMap{});
        const auto iref_m = xa_air_r22_iref_blks(blks, int64_t{0}, nb, AlMap{});
        const auto s61_0 = xa_air_r22_s61_blks(
          blks,
          int64_t{0},
          nb,
          vt,
          xa_air_r22_seed_s61_ps(xa_air_fn_params(fn), AlMap{})
        );
        const auto s61_m = xa_air_r22_s61_params(blks, int64_t{0}, nb, iref_m, s61_0);
        const auto r = xa_air_r22_rpo(
          rpo,
          blks,
          bi,
          preds_m,
          idom,
          vt,
          def_m,
          href_m,
          iref_m,
          s61_m,
          nb,
          AlMap{},
          AlMap{},
          AlMap{},
          nullptr
        );
        if (!(al_truthy(al_nth(int64_t{2}, r)))) {
          return fn;
        } else {
          const auto b1 = [&]() -> AlVal {
            if (al_len(al_nth(int64_t{1}, r)) == int64_t{0}) {
              return al_nth(int64_t{0}, r);
            } else {
              return xa_air_opt_apply_subst_blks(
                al_nth(int64_t{0}, r),
                int64_t{0},
                nb,
                al_nth(int64_t{1}, r),
                nullptr
              );
            }
          }();
          const auto nf = xa_air_opt_rebuild_fn(fn, b1);
          return xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(nf));
        }
      }
    }
  }();
  return xa_air_r22_za_rounds(f1, int64_t{2});
}

