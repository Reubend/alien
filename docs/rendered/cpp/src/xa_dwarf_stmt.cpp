// [Alien pure view (cpp) | 125 fns, 0 structs | 2 effectful]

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
template <typename T> inline bool al_is_map(const T& x) {
  if constexpr (requires { typename std::decay_t<T>::mapped_type; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_map(*x);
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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }

[[nodiscard]] AlVal xa_dws_sig(auto xs, auto k, auto acc);
[[nodiscard]] AlVal xa_dws_same_loop(auto wl, auto budget);
[[nodiscard]] AlVal xa_dws_same_level(auto x, auto y, auto wl, auto budget);
[[nodiscard]] AlVal xa_dws_step(auto s, auto n, auto fi, auto p, auto stk, auto lp, auto ln, auto acc);
[[nodiscard]] AlVal xa_dws_bare_dot_p(auto s, auto q, auto n);
[[nodiscard]] AlVal xa_dws_pad13(auto xs, auto i, auto info, auto acc);
[[nodiscard]] AlVal xa_dws_airl_set_locs(auto attrs, auto nlocs, auto acc);
[[nodiscard]] AlVal xa_dws_a64_pick_by_src(auto ms, auto want, auto acc);
[[nodiscard]] AlVal xa_dws_a64_non_ins_p(auto ins);
[[nodiscard]] AlVal xa_dws_last_us(auto s, auto i);
[[nodiscard]] AlVal xa_dws_rows_of(auto as, auto m, auto acc);
[[nodiscard]] AlVal xa_dws_inl_fns(auto fs, auto as, auto m, auto inl_map, auto acc);
[[nodiscard]] AlVal xa_dws_skip_below(auto as, auto lo);
[[nodiscard]] AlVal xa_dws_fn_inl_segs(auto as, auto fhi, auto m, auto inl_map, auto acc);
[[nodiscard]] AlVal xa_dws_inl_build_level(auto segs, auto depth, auto acc);
[[nodiscard]] AlVal xa_dws_nth_or_nil(auto xs, auto n);
[[nodiscard]] AlVal xa_dws_take_same_frame(auto segs, auto depth, auto frame, auto acc);

/// Pack a file index and a 1-based line into a source position.
[[nodiscard]] AlVal xa_dws_src(auto file, auto line) {
  return al_fx_add(al_fx_mul(file, int64_t{16777216}), line);
}

/// Raw packed position of a plain fixnum `src` or an inlined `#(inl pos chain)` vector.
[[nodiscard]] AlVal xa_dws_src_pos(auto src) {
  if (al_is_int(src)) {
    return src;
  } else if (al_is_vec(src) && al_eq(al_at_c<0>(src), al_sym("inl"))) {
    return al_at_c<1>(src);
  } else {
    return int64_t{0};
  }
}

/// Outermost-to-innermost inline chain `((callee . call-pos) ...)` of `src`, or nil when not inlined.
[[nodiscard]] AlVal xa_dws_src_chain(auto src) {
  if (al_is_vec(src) && al_eq(al_at_c<0>(src), al_sym("inl"))) {
    return al_at_c<2>(src);
  } else {
    return nullptr;
  }
}

/// File index of a source position.
[[nodiscard]] AlVal xa_dws_src_file(auto src) {
  return al_shr(xa_dws_src_pos(src), int64_t{24});
}

/// Line of a source position.
[[nodiscard]] AlVal xa_dws_src_line(auto src) {
  return (xa_dws_src_pos(src) & int64_t{16777215});
}

/// Wrap call-site `call-src` with `callee-name` and per-site `site-id` for AIR-H inlining; skips compiler-internal
/// wrapper names (`__*`) and returns nil when `-g` is off.
[[nodiscard]] AlVal xa_dws_inl_ctx(auto call_src, auto callee_name, auto site_id) {
  if (al_is_null(call_src)) {
    return nullptr;
  } else if ((!al_is_str(callee_name)) ||
    al_truthy(xa_dw_prefix_p(callee_name, "__air_lam_")) ||
    al_truthy(xa_dw_prefix_p(callee_name, "__"))) {
    return call_src;
  } else {
    return std::vector<AlVal>{al_sym("inl-site"), callee_name, call_src, site_id};
  }
}

/// Merge a cloned callee instruction's `inst-src` with `call-src` (nil, plain pos, or `#(inl-site callee orig site)`).
[[nodiscard]] AlVal xa_dws_inl_merge(auto inst_src, auto call_src) {
  if (al_is_null(call_src)) {
    return inst_src;
  } else if (al_is_vec(call_src) && al_eq(al_at_c<0>(call_src), al_sym("inl-site"))) {
    const auto callee = al_at_c<1>(call_src);
    const auto orig = al_at_c<2>(call_src);
    const auto sid = al_if((al_len(call_src) > int64_t{3}), [&]() { return al_at_c<3>(call_src); }, [&]() { return int64_t{0}; });
    const auto cpos = xa_dws_src_pos(orig);
    const auto outer = xa_dws_src_chain(orig);
    const auto ipos = al_if(al_is_null(inst_src), [&]() { return cpos; }, [&]() { return xa_dws_src_pos(inst_src); });
    [[maybe_unused]] const auto _x_th_1 = al_if(al_is_null(inst_src), [&]() { return nullptr; }, [&]() { return xa_dws_src_chain(inst_src); });
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(callee, cpos, sid), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_append(outer, _x_th_2);
    return std::vector<AlVal>{al_sym("inl"), ipos, _x_th_3};
  } else {
    if (al_is_null(inst_src)) {
      return call_src;
    } else {
      return inst_src;
    }
  }
}

/// Number of elements of the proper part of a list.
[[nodiscard]] AlVal xa_dws_plen(auto xs, auto n) {
  if (al_is_pair(xs)) {
    return xa_dws_plen(al_tail(xs), al_fx_add(n, int64_t{1}));
  } else {
    return n;
  }
}

/// Bucket key of a list form: `(head-name length signature)`, head-name "" for a non-symbol head, the signature
/// summarizing its first four arguments (symbols by name, numbers, a marker for anything else), so the structurally
/// equal forms the lookup needs share a key while unrelated forms of one shape (a deep `(fx+ (fx+ ...) v)` chain)
/// mostly do not.
[[nodiscard]] AlVal xa_dws_key(auto form) {
  return al_list(
    al_if(al_is_sym(al_head(form)), [&]() { return al_str(al_head(form)); }, [&]() { return ""; }),
    xa_dws_plen(form, int64_t{0}),
    xa_dws_sig(al_tail(form), int64_t{4}, nullptr)
  );
}

/// Signature string of up to `k` elements of `xs`.
[[nodiscard]] AlVal xa_dws_sig(auto xs, auto k, auto acc) {
  if ((k <= int64_t{0}) || (!al_is_pair(xs))) {
    return xa_dw_join(al_reverse(acc));
  } else {
    const auto x = al_head(xs);
    return xa_dws_sig(
      al_tail(xs),
      al_fx_sub(k, int64_t{1}),
      al_cons([&]() -> AlVal {
        if (al_is_sym(x)) {
          return al_cat(al_str(x), " ");
        } else if (al_is_int(x)) {
          return al_cat(al_str(x), " ");
        } else if (al_is_pair(x)) {
          return "( ";
        } else if (al_is_null(x)) {
          return "n ";
        } else {
          return "? ";
        }
      }(), acc)
    );
  }
}

/// True when forms `a` and `b` are structurally equal, compared level by level (the atoms of a list before its
/// sublists, so unrelated deep chains differ at once) with an explicit worklist and at most 4096 compared nodes
/// (nil beyond that: such a form keeps the enclosing position). Never recurses on the depth of the forms.
[[nodiscard]] AlVal xa_dws_same_p(auto a, auto b) {
  return xa_dws_same_loop(al_list(al_cons(a, b)), int64_t{4096});
}

/// Compare the pairs of the worklist `wl` within `budget` nodes.
[[nodiscard]] AlVal xa_dws_same_loop(auto wl, auto budget) {
  if (al_is_null(wl)) {
    return true;
  } else if (budget <= int64_t{0}) {
    return nullptr;
  } else {
    const auto x = al_head(al_head(wl));
    const auto y = al_tail(al_head(wl));
    if (al_eq(x, y)) {
      return xa_dws_same_loop(al_tail(wl), al_fx_sub(budget, int64_t{1}));
    } else if (al_is_pair(x) && al_is_pair(y)) {
      const auto r = xa_dws_same_level(x, y, al_tail(wl), al_fx_sub(budget, int64_t{1}));
      if (al_is_null(r)) {
        return nullptr;
      } else {
        return xa_dws_same_loop(al_head(r), al_tail(r));
      }
    } else if (al_is_pair(x) || al_is_pair(y) || al_is_vec(x) || al_is_vec(y)) {
      return nullptr;
    } else if (al_equal(x, y)) {
      return xa_dws_same_loop(al_tail(wl), al_fx_sub(budget, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Match the elements of lists `x` and `y` one level deep: atoms now, sublist pairs queued onto `wl`. Returns
/// `(worklist . budget)`, or nil on a mismatch (different lengths, an atom against a list, unequal atoms).
[[nodiscard]] AlVal xa_dws_same_level(auto x, auto y, auto wl, auto budget) {
  if (budget < int64_t{0}) {
    return nullptr;
  } else if (al_is_pair(x) && al_is_pair(y)) {
    const auto a = al_head(x);
    const auto b = al_head(y);
    if (al_is_pair(a) && al_is_pair(b)) {
      return xa_dws_same_level(
        al_tail(x),
        al_tail(y),
        al_cons(al_cons(a, b), wl),
        al_fx_sub(budget, int64_t{1})
      );
    } else if (al_is_pair(a) || al_is_pair(b) || al_is_vec(a) || al_is_vec(b)) {
      if (al_is_vec(a) && al_is_vec(b) && al_equal(a, b)) {
        return xa_dws_same_level(al_tail(x), al_tail(y), wl, al_fx_sub(budget, int64_t{1}));
      } else {
        return nullptr;
      }
    } else if (al_eq(a, b) || al_equal(a, b)) {
      return xa_dws_same_level(al_tail(x), al_tail(y), wl, al_fx_sub(budget, int64_t{1}));
    } else {
      return nullptr;
    }
  } else if (al_is_pair(x) || al_is_pair(y)) {
    return nullptr;
  } else if (al_eq(x, y) || al_equal(x, y)) {
    return al_cons(wl, budget);
  } else {
    return nullptr;
  }
}

/// Line of offset `to` given that offset `from` is on line `line` (counts the newlines in between).
[[nodiscard]] AlVal xa_dws_line_at(auto s, auto from, auto to, auto line) {
  const auto nl = al_string_find(s, "\n", from);
  if ((nl < int64_t{0}) || (nl >= to)) {
    return line;
  } else {
    return xa_dws_line_at(s, al_fx_add(nl, int64_t{1}), to, al_fx_add(line, int64_t{1}));
  }
}

/// Lowercased name of a symbol, or nil.
[[nodiscard]] AlVal xa_dws_sym_name(auto x) {
  if (al_is_sym(x)) {
    return al_string_downcase(al_str(x));
  } else {
    return nullptr;
  }
}

/// The defined name of a `def`-like form: its plain symbol, or the first symbol of a generic header list.
[[nodiscard]] AlVal xa_dws_def_name(auto form) {
  const auto h = al_if(al_is_pair(al_tail(form)), [&]() { return al_head(al_tail(form)); }, [&]() { return nullptr; });
  if (al_is_sym(h)) {
    return xa_dws_sym_name(h);
  } else if (al_is_pair(h)) {
    return xa_dws_sym_name(al_head(h));
  } else {
    return nullptr;
  }
}

/// Context for the elements of list form `form` met in context `ctx`: inside a function (a name string) everything
/// stays in it; at top level, or in a module or impl body (`#(mod pfx)` / `#(impl tr ty)`), a definition opens its
/// function, `module` and `impl` forms open their bodies, and anything else records nothing.
[[nodiscard]] AlVal xa_dws_child_ctx(auto form, auto ctx) {
  const auto hd = xa_dws_sym_name(al_head(form));
  if (al_is_str(ctx)) {
    return ctx;
  } else if (al_is_null(hd)) {
    return nullptr;
  } else if (al_truthy(xa_dw_def_head_p(hd))) {
    const auto nm = xa_dws_def_name(form);
    if (al_is_null(nm)) {
      return nullptr;
    } else if (al_is_null(ctx)) {
      return nm;
    } else if (al_eq(al_at_c<0>(ctx), al_sym("mod"))) {
      return al_cat(al_at_c<1>(ctx), nm);
    } else {
      return xa_tr_impl_name(al_at_c<1>(ctx), al_at_c<2>(ctx), nm);
    }
  } else if (al_equal(hd, "module") && al_is_null(ctx)) {
    const auto m = xa_dws_def_name(form);
    if (al_is_null(m)) {
      return nullptr;
    } else {
      return std::vector<AlVal>{al_sym("mod"), al_cat(m, "/")};
    }
  } else if (al_equal(hd, "impl") &&
    al_is_pair(al_tail(form)) &&
    al_is_pair(al_head(al_tail(form))) &&
    al_is_pair(al_tail(al_head(al_tail(form))))) {
    const auto tr = xa_dws_sym_name(al_head(al_head(al_tail(form))));
    const auto ty = xa_dws_sym_name(al_head(al_tail(al_head(al_tail(form)))));
    if (al_truthy(tr) && al_truthy(ty)) {
      return std::vector<AlVal>{al_sym("impl"), tr, ty};
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when `form` is the reader's expansion of the quote prefix at `q` (`'x`, backquote, `,x`, `,@x`).
[[nodiscard]] AlVal xa_dws_quote_p(auto form, auto c) {
  const auto hd = xa_dws_sym_name(al_head(form));
  return (al_is_pair(al_tail(form)) &&
    al_is_null(al_tail(al_tail(form))) &&
    (((c == int64_t{39}) && al_equal(hd, "quote")) ||
      ((c == int64_t{96}) && al_equal(hd, "quasiquote")) ||
      ((c == int64_t{44}) && (al_equal(hd, "unquote") || al_equal(hd, "unquote-splicing")))));
}

/// Visit datum `form` of context `ctx` whose text starts at or after `p` (`stk` the open frames, `lp`/`ln` the last
/// offset whose line is known, `acc` the reversed records `(owner form src)`, a def's own record having form nil).
/// Returns `#(end lp ln acc)` once the frames close, or nil when the text and the forms disagree.
[[nodiscard]] AlVal xa_dws_visit(auto form, auto ctx, auto s, auto n, auto fi, auto p, auto stk, auto lp, auto ln, auto acc) {
  const auto q = xa_dw_skip_ws(s, p, n);
  if (q >= n) {
    return nullptr;
  } else {
    const auto c = al_at(s, q);
    if (!al_is_pair(form)) {
      return xa_dws_step(s, n, fi, xa_dw_skip_datum(s, q, n, int64_t{0}), stk, lp, ln, acc);
    } else if (c == int64_t{40}) {
      const auto ln2 = xa_dws_line_at(s, lp, q, ln);
      const auto src = xa_dws_src(fi, ln2);
      const auto cctx = xa_dws_child_ctx(form, ctx);
      const auto acc1 = al_if(al_is_str(ctx), [&]() { return al_cons(al_list(ctx, form, src), acc); }, [&]() { return acc; });
      const auto acc2 = al_if((al_is_str(cctx) && (!al_is_str(ctx))), [&]() { return al_cons(al_list(cctx, nullptr, src), acc1); }, [&]() { return acc1; });
      return xa_dws_step(
        s,
        n,
        fi,
        al_fx_add(q, int64_t{1}),
        al_cons(std::vector<AlVal>{int64_t{0}, form, cctx}, stk),
        q,
        ln2,
        acc2
      );
    } else if (al_truthy(xa_dws_quote_p(form, c))) {
      const auto ln2 = xa_dws_line_at(s, lp, q, ln);
      const auto acc1 = al_if(al_is_str(ctx), [&]() { return al_cons(al_list(ctx, form, xa_dws_src(fi, ln2)), acc); }, [&]() { return acc; });
      const auto w = [&]() -> AlVal {
        if ((c == int64_t{44}) &&
          (al_fx_add(q, int64_t{1}) < n) &&
          (al_at(s, al_fx_add(q, int64_t{1})) == int64_t{64})) {
          return int64_t{2};
        } else {
          return int64_t{1};
        }
      }();
      return xa_dws_visit(
        al_head(al_tail(form)),
        ctx,
        s,
        n,
        fi,
        al_fx_add(q, w),
        al_cons(std::vector<AlVal>{int64_t{1}, nullptr, ctx}, stk),
        q,
        ln2,
        acc1
      );
    } else {
      return nullptr;
    }
  }
}

/// Continue the walk after a datum ends at `p`: the next element of the innermost open list, its closing
/// parenthesis, the dotted tail before it, or the end of a quote wrapper. A bare `.` is checked first: the reader
/// folds `(a . nil)` into `(a)`, `(a . (b c))` into `(a b c)` and `(a . ,x)` into `(a unquote x)`, so the datum after
/// the dot is the whole remaining list (or atom), whatever shape it now has.
[[nodiscard]] AlVal xa_dws_step(auto s, auto n, auto fi, auto p, auto stk, auto lp, auto ln, auto acc) {
  if (al_is_null(stk)) {
    return std::vector<AlVal>{p, lp, ln, acc};
  } else {
    const auto fr = al_head(stk);
    if (al_at_c<0>(fr) == int64_t{1}) {
      return xa_dws_step(s, n, fi, p, al_tail(stk), lp, ln, acc);
    } else {
      const auto rest = al_at_c<1>(fr);
      const auto q = xa_dw_skip_ws(s, p, n);
      if (q >= n) {
        return nullptr;
      } else if (al_truthy(xa_dws_bare_dot_p(s, q, n))) {
        return xa_dws_visit(
          rest,
          al_at_c<2>(fr),
          s,
          n,
          fi,
          al_fx_add(q, int64_t{1}),
          al_cons(std::vector<AlVal>{int64_t{0}, nullptr, al_at_c<2>(fr)}, al_tail(stk)),
          lp,
          ln,
          acc
        );
      } else if (al_is_pair(rest)) {
        return xa_dws_visit(
          al_head(rest),
          al_at_c<2>(fr),
          s,
          n,
          fi,
          p,
          al_cons(std::vector<AlVal>{int64_t{0}, al_tail(rest), al_at_c<2>(fr)}, al_tail(stk)),
          lp,
          ln,
          acc
        );
      } else if (al_is_null(rest)) {
        if (al_at(s, q) == int64_t{41}) {
          return xa_dws_step(s, n, fi, al_fx_add(q, int64_t{1}), al_tail(stk), lp, ln, acc);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// True when the token at `q` is a bare `.` (the dotted-pair marker): a dot followed by a delimiter or the end.
[[nodiscard]] AlVal xa_dws_bare_dot_p(auto s, auto q, auto n) {
  return al_and(
    (al_at(s, q) == int64_t{46}),
    [&]() -> AlVal {
      return al_or(
        (al_fx_add(q, int64_t{1}) >= n),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto c = al_at(s, al_fx_add(q, int64_t{1}));
            return ((c <= int64_t{32}) ||
              (c == int64_t{40}) ||
              (c == int64_t{41}) ||
              (c == int64_t{34}) ||
              (c == int64_t{59}) ||
              (c == int64_t{39}) ||
              (c == int64_t{96}) ||
              (c == int64_t{44}));
          }();
        }
      );
    }
  );
}

/// Walk the top-level forms of one source text from offset `p`; the reversed records. A top-level form the walk
/// cannot follow keeps no records of its own and the text is skipped one datum ahead, so the other forms keep theirs.
[[nodiscard]] AlVal xa_dws_walk_top(auto forms, auto s, auto n, auto fi, auto p, auto lp, auto ln, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto r = xa_dws_visit(al_head(forms), nullptr, s, n, fi, p, nullptr, lp, ln, acc);
    if (al_is_null(r)) {
      const auto q = xa_dw_skip_ws(s, p, n);
      if (q >= n) {
        return acc;
      } else {
        return xa_dws_walk_top(
          al_tail(forms),
          s,
          n,
          fi,
          xa_dw_skip_datum(s, q, n, int64_t{0}),
          lp,
          ln,
          acc
        );
      }
    } else {
      return xa_dws_walk_top(
        al_tail(forms),
        s,
        n,
        fi,
        al_at_c<0>(r),
        al_at_c<1>(r),
        al_at_c<2>(r),
        al_at_c<3>(r)
      );
    }
  }
}

/// Position records of source text `s` (file index `fi`): reversed `(owner form src)`, nil when unreadable.
[[nodiscard]] AlVal xa_dws_source_recs(auto s, auto fi) {
  const auto n = al_len(s);
  const auto start = al_if(((n >= int64_t{2}) && al_string_eq_at(s, int64_t{0}, "#!")), [&]() { return xa_std_tok_comment(s, int64_t{2}, n); }, [&]() { return int64_t{0}; });
  const auto pr = al_try_parse_lisp(s);
  if (!(al_eq(al_at_c<0>(pr), al_sym("ok")))) {
    return nullptr;
  } else {
    return xa_dws_walk_top(al_at_c<1>(pr), s, n, fi, start, int64_t{0}, int64_t{1}, nullptr);
  }
}

/// Add the records `recs` (latest first) to the tables `tb`: a def record sets the function's def position (the
/// earliest record wins, i.e. the later definition, as the compiler keeps it), a form record joins its bucket.
[[nodiscard]] AlVal xa_dws_add_recs(auto recs, auto tb) {
  if (al_is_null(recs)) {
    return tb;
  } else {
    const auto r = al_head(recs);
    const auto owner = al_head(r);
    const auto form = al_head(al_tail(r));
    const auto src = al_nth(int64_t{2}, r);
    const auto cur = al_get(tb, owner);
    const auto dsrc = al_if(al_is_null(cur), [&]() { return nullptr; }, [&]() { return al_at_c<0>(cur); });
    const auto km = al_if(al_is_null(cur), [&]() { return AlMap{}; }, [&]() { return al_at_c<1>(cur); });
    return xa_dws_add_recs(
      al_tail(recs),
      al_put(tb, owner, [&]() -> AlVal {
        if (al_is_null(form)) {
          return std::vector<AlVal>{
            al_if(al_is_null(dsrc), [&]() { return src; }, [&]() { return dsrc; }),
            km,
          };
        } else {
          const auto k = xa_dws_key(form);
          return std::vector<AlVal>{dsrc, al_put(km, k, al_cons(al_cons(form, src), al_get(km, k)))};
        }
      }())
    );
  }
}

/// Read every program source of `paths` (file indices from 1) into the function -> `#(def-src keymap)` tables.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_dws_tables(auto paths, auto fi, auto tb) {
  if (al_is_null(paths)) {
    return tb;
  } else {
    const auto r = al_try([=]() -> AlVal {
      return al_read_file(al_head(paths));
    });
    const auto txt = al_if((al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_str(al_at_c<1>(r))), [&]() { return al_at_c<1>(r); }, [&]() { return nullptr; });
    return xa_dws_tables(
      al_tail(paths),
      al_fx_add(fi, int64_t{1}),
      al_if(al_is_null(txt), [&]() { return tb; }, [&]() { return xa_dws_add_recs(xa_dws_source_recs(txt, fi), tb); })
    );
  }
}

/// The `-g` debug context stored on the compiler module: `#(xa-dwarf tables checkpoints inl-ctx fn-locals)` for `paths`.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_dws_ctx(auto paths) {
  return std::vector<AlVal>{
    al_sym("xa-dwarf"),
    xa_dws_tables(paths, int64_t{1}, AlMap{}),
    nullptr,
    std::vector<AlVal>{int64_t{1}, AlMap{}, AlMap{}},
    AlMap{},
  };
}

/// Rebuild the 5-slot `:dbg` vector preserving slots 3 (`inl-ctx`) and 4 (`fn-locals`) when present.
[[nodiscard]] AlVal xa_dws_dbg_with_ckpts(auto d, auto ckpts) {
  return std::vector<AlVal>{
    al_at_c<0>(d),
    al_at_c<1>(d),
    ckpts,
    al_if((al_len(d) > int64_t{3}), [&]() { return al_at_c<3>(d); }, [&]() { return std::vector<AlVal>{int64_t{1}, AlMap{}, AlMap{}}; }),
    al_if((al_len(d) > int64_t{4}), [&]() { return al_at_c<4>(d); }, [&]() { return AlMap{}; }),
  };
}

/// Initialize a worker chunk's `:dbg` vector with a disjoint `inl-ctx` id range starting at `base-id + 1`.
[[nodiscard]] AlVal xa_dws_dbg_worker(auto d, auto base_id) {
  if (!al_is_vec(d)) {
    return d;
  } else {
    return std::vector<AlVal>{
      al_at_c<0>(d),
      al_at_c<1>(d),
      nullptr,
      std::vector<AlVal>{al_fx_add(base_id, int64_t{1}), AlMap{}, AlMap{}},
      AlMap{},
    };
  }
}

/// Copy all key/value pairs from map `src` into map `dst`.
[[nodiscard]] AlVal xa_dws_merge_map_loop(auto ks, auto src, auto dst) {
  if (al_is_null(ks)) {
    return dst;
  } else {
    return xa_dws_merge_map_loop(
      al_tail(ks),
      src,
      al_put(dst, al_head(ks), al_get(src, al_head(ks)))
    );
  }
}

/// Merge map `src` into map `dst` (nil-safe).
[[nodiscard]] AlVal xa_dws_merge_map(auto src, auto dst) {
  if ((!al_is_map(src)) || (al_len(src) == int64_t{0})) {
    if (al_is_map(dst)) {
      return dst;
    } else {
      return AlMap{};
    }
  } else {
    return xa_dws_merge_map_loop(
      al_map_keys(src),
      src,
      al_if(al_is_map(dst), [&]() { return dst; }, [&]() { return AlMap{}; })
    );
  }
}

/// True when `d` is a genuine `'xa-dwarf` `:dbg` metadata vector.
[[nodiscard]] AlVal xa_dws_dbg_vec_p(auto d) {
  return (al_is_vec(d) && (al_len(d) > int64_t{0}) && al_eq(al_at_c<0>(d), al_sym("xa-dwarf")));
}

/// Merge worker `:dbg` vector `d2` (slots 3 `id->chain` and 4 `fn-locals`) into master `:dbg` vector `d1`.
[[nodiscard]] AlVal xa_dws_merge_dbg(auto d1, auto d2) {
  if ((!al_truthy(xa_dws_dbg_vec_p(d1))) || (!al_truthy(xa_dws_dbg_vec_p(d2)))) {
    return d1;
  } else {
    const auto ic1 = al_if((al_len(d1) > int64_t{3}), [&]() { return al_at_c<3>(d1); }, [&]() { return std::vector<AlVal>{int64_t{1}, AlMap{}, AlMap{}}; });
    const auto ic2 = al_if((al_len(d2) > int64_t{3}), [&]() { return al_at_c<3>(d2); }, [&]() { return nullptr; });
    const auto icm = [&]() -> AlVal {
      if (al_is_vec(ic2)) {
        return std::vector<AlVal>{
          al_if((al_at_c<0>(ic2) > al_at_c<0>(ic1)), [&]() { return al_at_c<0>(ic2); }, [&]() { return al_at_c<0>(ic1); }),
          xa_dws_merge_map(al_at_c<1>(ic2), al_at_c<1>(ic1)),
          xa_dws_merge_map(al_at_c<2>(ic2), al_at_c<2>(ic1)),
        };
      } else {
        return ic1;
      }
    }();
    const auto fl1 = al_if((al_len(d1) > int64_t{4}), [&]() { return al_at_c<4>(d1); }, [&]() { return AlMap{}; });
    const auto fl2 = al_if((al_len(d2) > int64_t{4}), [&]() { return al_at_c<4>(d2); }, [&]() { return nullptr; });
    return std::vector<AlVal>{
      al_at_c<0>(d1),
      al_at_c<1>(d1),
      al_at_c<2>(d1),
      icm,
      xa_dws_merge_map(fl2, fl1),
    };
  }
}

/// Merge worker `cmod`'s `:dbg` into master `mod` (no-op when `-g` is off).
[[nodiscard]] AlVal xa_dws_merge_dbg_cm(auto mod, auto cm) {
  const auto d1 = xa_cmod_xcmdbg(mod);
  const auto d2 = xa_cmod_xcmdbg(cm);
  if ((!al_truthy(xa_dws_dbg_vec_p(d1))) || (!al_truthy(xa_dws_dbg_vec_p(d2)))) {
    return mod;
  } else {
    return xa_cmod_upd(mod, al_sym(":dbg"), xa_dws_merge_dbg(d1, d2));
  }
}

/// Merge element `idx` (worker `:dbg`) of chunk result `cres` into master `mod` (no-op when `-g` is off).
[[nodiscard]] AlVal xa_dws_merge_dbg_cmod(auto mod, auto cres, auto idx) {
  if ((!al_truthy(xa_dws_dbg_vec_p(xa_cmod_xcmdbg(mod)))) || (xa_list_len(cres) <= idx)) {
    return mod;
  } else {
    const auto d2 = al_nth(idx, cres);
    if (!al_truthy(xa_dws_dbg_vec_p(d2))) {
      return mod;
    } else {
      return xa_cmod_upd(mod, al_sym(":dbg"), xa_dws_merge_dbg(xa_cmod_xcmdbg(mod), d2));
    }
  }
}

/// Intern an inline chain `chain` in `inl-ctx` (`#(next-id id->chain chain->id)`), returning `(id . new-inl-ctx)`.
[[nodiscard]] AlVal xa_dws_intern_inl(auto chain, auto inl_ctx) {
  const auto hit = al_get(al_at_c<2>(inl_ctx), chain);
  if (!al_is_null(hit)) {
    return al_cons(hit, inl_ctx);
  } else {
    const auto id = al_at_c<0>(inl_ctx);
    return al_cons(id, std::vector<AlVal>{
      al_fx_add(id, int64_t{1}),
      al_put(al_at_c<1>(inl_ctx), id, chain),
      al_put(al_at_c<2>(inl_ctx), chain, id),
    });
  }
}

/// True when lexical binding name `nm` is a user-authored local variable (not a compiler-generated temp or gensym).
[[nodiscard]] AlVal xa_dws_l_user_local_p(auto nm) {
  return (al_is_str(nm) &&
    (al_len(nm) > int64_t{0}) &&
    (!(al_equal(nm, "_"))) &&
    (!(al_truthy(xa_dw_prefix_p(nm, "__")))) &&
    (!(al_truthy(xa_dw_prefix_p(nm, "_xa_")))) &&
    (!(al_truthy(xa_dw_prefix_p(nm, "tcd_")))) &&
    (al_string_find(nm, "#", int64_t{0}) < int64_t{0}) &&
    (al_string_find(nm, "@", int64_t{0}) < int64_t{0}));
}

/// Record a named `let`/`let*`/`mv-let` binding on the lowering state's `-g` debug slot (no-op without `-g`),
/// using the just-finished binding initializer's line when available.
[[nodiscard]] AlVal xa_dws_l_record_local(auto st, auto nm, auto ssa_var) {
  const auto d = xa_air_l_st_dbg(st);
  if (al_is_null(d) || (!al_is_str(ssa_var)) || (!al_truthy(xa_dws_l_user_local_p(nm)))) {
    return st;
  } else {
    const auto locs = al_if((al_len(d) > int64_t{2}), [&]() { return al_at_c<2>(d); }, [&]() { return nullptr; });
    const auto dsrc = al_if(((al_len(d) > int64_t{3}) && al_is_int(al_at_c<3>(d))), [&]() { return al_at_c<3>(d); }, [&]() { return al_at_c<0>(d); });
    return xa_air_l_st_set_dbg(
      st,
      std::vector<AlVal>{
        al_at_c<0>(d),
        al_at_c<1>(d),
        al_cons(std::vector<AlVal>{nm, dsrc, ssa_var, "val"}, locs),
        nullptr,
      }
    );
  }
}

/// Remap `"dbg-locals"` SSA names through H2L's `f64map` so unboxed `f64` locals track their `f64` vreg.
[[nodiscard]] AlVal xa_dws_h2l_remap_locs(auto locs, auto f64map, auto acc) {
  if (al_is_null(locs)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(locs);
    const auto v = al_at_c<2>(it);
    const auto hit = al_get(f64map, v);
    return xa_dws_h2l_remap_locs(
      al_tail(locs),
      f64map,
      al_cons(al_if(al_is_str(hit), [&]() { return std::vector<AlVal>{al_at_c<0>(it), al_at_c<1>(it), hit, "f64"}; }, [&]() { return it; }), acc)
    );
  }
}

/// Update the `"dbg-locals"` attribute in `attrs` using H2L's `f64map` (O(1) no-op when `-g` is off or `f64map` empty).
[[nodiscard]] AlVal xa_dws_h2l_remap_attrs(auto attrs, auto f64map, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(attrs);
    if (al_is_pair(a) && al_equal(al_head(a), "dbg-locals") && al_is_pair(al_tail(a))) {
      return xa_dws_h2l_remap_attrs(
        al_tail(attrs),
        f64map,
        al_cons(al_list("dbg-locals", xa_dws_h2l_remap_locs(al_head(al_tail(a)), f64map, nullptr)), acc)
      );
    } else {
      return xa_dws_h2l_remap_attrs(al_tail(attrs), f64map, al_cons(a, acc));
    }
  }
}

/// Remap `"dbg-locals"` function attribute entries when `f64map` is non-empty (no-op without `-g`).
[[nodiscard]] AlVal xa_dws_h2l_remap_locals(auto attrs, auto f64map) {
  if (al_is_null(attrs) ||
    (!al_is_map(f64map)) ||
    (al_len(f64map) == int64_t{0}) ||
    al_is_null(xa_air_v_get_attr(attrs, "dbg-locals"))) {
    return attrs;
  } else {
    return xa_dws_h2l_remap_attrs(attrs, f64map, nullptr);
  }
}

/// Deduplicate recorded `(name, ssa-var)` local entries in program order, keeping the first declaration per pair.
[[nodiscard]] AlVal xa_dws_l_dedup_locals(auto xs, auto seen, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(xs);
    const auto k = al_cons(al_at_c<0>(it), al_at_c<2>(it));
    if (al_has(seen, k)) {
      return xa_dws_l_dedup_locals(al_tail(xs), seen, acc);
    } else {
      return xa_dws_l_dedup_locals(al_tail(xs), al_put(seen, k, true), al_cons(it, acc));
    }
  }
}

/// Attach recorded `-g` local bindings as a `"dbg-locals"` function attribute when present (unchanged without `-g`).
[[nodiscard]] AlVal xa_dws_l_attach_locals(auto st, auto attrs) {
  const auto d = xa_air_l_st_dbg(st);
  if (al_is_null(d) || (al_len(d) <= int64_t{2}) || al_is_null(al_at_c<2>(d))) {
    return attrs;
  } else {
    return al_cons(al_list(
      "dbg-locals",
      xa_dws_l_dedup_locals(al_reverse(al_at_c<2>(d)), AlMap{}, nullptr)
    ), attrs);
  }
}

/// Debug info of definition `fname` under `-g`: its own table, else that of its source owner (lambda owner or generic
/// function of a trait specialization); nil without `-g` or when the function has no table.
[[nodiscard]] AlVal xa_dws_def_info(auto fname, auto cmod) {
  const auto d = xa_cmod_xcmdbg(cmod);
  if (!al_is_vec(d)) {
    return nullptr;
  } else {
    const auto hit = al_get(al_at_c<1>(d), fname);
    if (al_is_null(hit)) {
      return al_get(al_at_c<1>(d), xa_dw_line_key(fname));
    } else {
      return hit;
    }
  }
}

/// Definition record `def` with field 13 set to the `-g` debug info of `fname` (unchanged when there is none).
[[nodiscard]] AlVal xa_dws_def_with_info(auto def, auto fname, auto cmod) {
  const auto info = xa_dws_def_info(fname, cmod);
  if (al_is_null(info) || al_is_null(al_at_c<0>(info))) {
    return def;
  } else {
    return al_append(def, al_list(info));
  }
}

/// Rebuilt definition record `nd` with the debug field 13 of the original record `d` carried over (fields up to 12
/// padded with nil), for the passes that keep only the first fields.
[[nodiscard]] AlVal xa_dws_def_keep(auto d, auto nd) {
  if (xa_list_len(d) > int64_t{13}) {
    return xa_dws_pad13(nd, int64_t{0}, al_nth(int64_t{13}, d), nullptr);
  } else {
    return nd;
  }
}

/// The first 13 fields of `xs` (nil-padded) followed by `info`.
[[nodiscard]] AlVal xa_dws_pad13(auto xs, auto i, auto info, auto acc) {
  if (i >= int64_t{13}) {
    return al_reverse(al_cons(info, acc));
  } else {
    return xa_dws_pad13(
      al_if(al_is_pair(xs), [&]() { return al_tail(xs); }, [&]() { return nullptr; }),
      al_fx_add(i, int64_t{1}),
      info,
      al_cons(al_if(al_is_pair(xs), [&]() { return al_head(xs); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Best candidate position of `form` among `cs`: the nearest at or after the current position `cur`, else the
/// nearest before it; nil when no candidate is structurally equal.
[[nodiscard]] AlVal xa_dws_pick(auto cs, auto form, auto cur, auto after, auto before) {
  if (al_is_null(cs)) {
    if (al_is_null(after)) {
      return before;
    } else {
      return after;
    }
  } else {
    const auto c = al_head(cs);
    if (!(al_truthy(xa_dws_same_p(al_head(c), form)))) {
      return xa_dws_pick(al_tail(cs), form, cur, after, before);
    } else {
      const auto s = al_tail(c);
      if (s >= cur) {
        return xa_dws_pick(
          al_tail(cs),
          form,
          cur,
          al_if((al_is_null(after) || (s < after)), [&]() { return s; }, [&]() { return after; }),
          before
        );
      } else {
        return xa_dws_pick(
          al_tail(cs),
          form,
          cur,
          after,
          al_if((al_is_null(before) || (s > before)), [&]() { return s; }, [&]() { return before; })
        );
      }
    }
  }
}

/// Source position of list form `form` for the debug slot `d`, or nil when it has no different known line.
[[nodiscard]] AlVal xa_dws_l_src(auto form, auto d) {
  const auto cs = al_get(al_at_c<1>(d), xa_dws_key(form));
  const auto s = al_if(al_is_null(cs), [&]() { return nullptr; }, [&]() { return xa_dws_pick(cs, form, al_at_c<0>(d), nullptr, nullptr); });
  if (al_is_null(s) || (s == al_at_c<0>(d))) {
    return nullptr;
  } else {
    return s;
  }
}

/// `-g` twin of the list arm of `xa-air-l-eval`: lower `expr` at its own line when it has one.
[[nodiscard]] AlVal xa_dws_l_eval_call(auto expr, auto env, auto in_tail, auto want_mv, auto kstk, auto st) {
  const auto d = xa_air_l_st_dbg(st);
  const auto s = xa_dws_l_src(expr, d);
  if (al_is_null(s)) {
    return xa_air_l_eval_call(expr, env, in_tail, want_mv, kstk, st);
  } else {
    return xa_air_l_eval_call(
      expr,
      env,
      in_tail,
      want_mv,
      al_cons(al_list(al_sym("dbg-src"), al_at_c<0>(d)), kstk),
      xa_air_l_st_set_dbg(
        st,
        std::vector<AlVal>{
          s,
          al_at_c<1>(d),
          al_if((al_len(d) > int64_t{2}), [&]() { return al_at_c<2>(d); }, [&]() { return nullptr; }),
          nullptr,
        }
      )
    );
  }
}

/// `-g` twin of `xa-air-l-eval-cond`: lower a branch condition at its own line when it has one.
[[nodiscard]] AlVal xa_dws_l_eval_cond(auto test, auto env, auto true_blk, auto false_blk, auto allow_t, auto allow_f, auto kstk, auto st) {
  const auto d = xa_air_l_st_dbg(st);
  const auto s = al_if(al_is_pair(test), [&]() { return xa_dws_l_src(test, d); }, [&]() { return nullptr; });
  if (al_is_null(s)) {
    return xa_air_l_eval_cond_at(test, env, true_blk, false_blk, allow_t, allow_f, kstk, st);
  } else {
    return xa_air_l_eval_cond_at(
      test,
      env,
      true_blk,
      false_blk,
      allow_t,
      allow_f,
      al_cons(al_list(al_sym("dbg-src"), al_at_c<0>(d)), kstk),
      xa_air_l_st_set_dbg(
        st,
        std::vector<AlVal>{
          s,
          al_at_c<1>(d),
          al_if((al_len(d) > int64_t{2}), [&]() { return al_at_c<2>(d); }, [&]() { return nullptr; }),
          nullptr,
        }
      )
    );
  }
}

/// Restore the current source position `src` saved by a `dbg-src` frame, remembering the popped child line in slot 3.
[[nodiscard]] AlVal xa_dws_l_restore(auto st, auto src) {
  const auto d = xa_air_l_st_dbg(st);
  if (al_is_null(d)) {
    return st;
  } else {
    return xa_air_l_st_set_dbg(
      st,
      std::vector<AlVal>{
        src,
        al_at_c<1>(d),
        al_if((al_len(d) > int64_t{2}), [&]() { return al_at_c<2>(d); }, [&]() { return nullptr; }),
        al_at_c<0>(d),
      }
    );
  }
}

/// Instruction `ins` stamped with the current position of debug slot `d` when it has no `src` yet.
[[nodiscard]] AlVal xa_dws_l_stamp(auto ins, auto d) {
  const auto is_inst = (al_is_vec(ins) ? al_eq(al_at_c<0>(ins), al_sym("air-inst")) : (al_is_pair(ins) && al_eq(al_head(ins), al_sym("air-inst"))));
  if ((!al_truthy(is_inst)) || al_is_null(al_at_c<0>(d)) || (!al_is_null(xa_air_inst_src(ins)))) {
    return ins;
  } else {
    return xa_air_mk_inst(
      xa_air_inst_dsts(ins),
      xa_air_inst_op(ins),
      xa_air_inst_args(ins),
      xa_air_inst_facts(ins),
      al_at_c<0>(d),
      xa_air_inst_attrs(ins)
    );
  }
}

/// Terminator `term` stamped with the current position of debug slot `d` when it has no `src` yet.
[[nodiscard]] AlVal xa_dws_l_stamp_term(auto term, auto d) {
  const auto is_term = (al_is_vec(term) ? al_eq(al_at_c<0>(term), al_sym("air-term")) : (al_is_pair(term) && al_eq(al_head(term), al_sym("air-term"))));
  if ((!al_truthy(is_term)) || al_is_null(al_at_c<0>(d)) || (!al_is_null(xa_air_term_src(term)))) {
    return term;
  } else {
    return xa_air_mk_term(
      xa_air_term_op(term),
      xa_air_term_args(term),
      al_at_c<0>(d),
      xa_air_term_attrs(term)
    );
  }
}

/// Compiler module `cmod` with an empty checkpoint list (unchanged when `-g` is off or the list is empty).
[[nodiscard]] AlVal xa_dws_x64_reset(auto cmod) {
  const auto d = xa_cmod_xcmdbg(cmod);
  if ((!al_is_vec(d)) || al_is_null(al_at_c<2>(d))) {
    return cmod;
  } else {
    return xa_cmod_upd(cmod, al_sym(":dbg"), xa_dws_dbg_with_ckpts(d, nullptr));
  }
}

/// Destination vreg names of an AIR-L instruction's `dsts` list.
[[nodiscard]] AlVal xa_dws_dst_names(auto dsts, auto acc) {
  if (al_is_null(dsts)) {
    return al_reverse(acc);
  } else {
    const auto nm = xa_air_v_dst_name(al_head(dsts));
    return xa_dws_dst_names(
      al_tail(dsts),
      al_if(al_is_str(nm), [&]() { return al_cons(nm, acc); }, [&]() { return acc; })
    );
  }
}

/// Codegen state `st` with a checkpoint for AIR-L instruction `i` of `insts` (unchanged without `-g`).
[[nodiscard]] AlVal xa_dws_x64_ckpt_at(auto insts, auto i, auto st) {
  const auto d = xa_cmod_xcmdbg(al_nth(int64_t{2}, st));
  if (!al_is_vec(d)) {
    return st;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto src = xa_air_inst_src(ins);
    const auto dns = xa_dws_dst_names(xa_air_inst_dsts(ins), nullptr);
    if (al_is_null(src) && al_is_null(dns)) {
      return st;
    } else {
      return al_list(
        al_nth(int64_t{0}, st),
        al_nth(int64_t{1}, st),
        xa_cmod_upd(
          al_nth(int64_t{2}, st),
          al_sym(":dbg"),
          xa_dws_dbg_with_ckpts(
            d,
            al_cons(al_list(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st), src, dns), al_at_c<2>(d))
          )
        )
      );
    }
  }
}

/// Checkpoint at the end of a block's separately lowered instructions: the first instruction fused into the
/// terminator, when there is one.
[[nodiscard]] AlVal xa_dws_x64_ckpt_end(auto insts, auto n, auto st) {
  if ((!(al_is_vec(xa_cmod_xcmdbg(al_nth(int64_t{2}, st))))) || (n >= xa_air_v_ninsts(insts))) {
    return st;
  } else {
    return xa_dws_x64_ckpt_at(insts, n, st);
  }
}

/// `(instruction . (src . dst-names))` pairs of the reversed IR list `pos`, split by the checkpoints `ks` (latest
/// first) whose list `w` (0 hot, 1 cold) marks where each one began; prepended to `acc` in program order.
/// Cold slow-path stubs (`w = 1`) keep `src` for lines/inlines but drop `dst-names` so they never hijack hot local defs.
[[nodiscard]] AlVal xa_dws_x64_assign(auto pos, auto ks, auto w, auto acc) {
  if (al_is_null(ks) || (!al_is_pair(pos))) {
    return acc;
  } else if (al_eq(pos, al_nth(w, al_head(ks)))) {
    return xa_dws_x64_assign(pos, al_tail(ks), w, acc);
  } else {
    return xa_dws_x64_assign(
      al_tail(pos),
      ks,
      w,
      al_cons(al_cons(al_head(pos), al_cons(al_nth(int64_t{2}, al_head(ks)), al_if((w == int64_t{0}), [&]() { return al_nth(int64_t{3}, al_head(ks)); }, [&]() { return nullptr; }))), acc)
    );
  }
}

/// Bucket the `(instruction . info)` pairs `rev` (reverse program order) by instruction content.
[[nodiscard]] AlVal xa_dws_x64_bucket(auto rev, auto m) {
  if (al_is_null(rev)) {
    return m;
  } else {
    const auto ins = al_head(al_head(rev));
    return xa_dws_x64_bucket(al_tail(rev), al_put(m, ins, al_cons(al_head(rev), al_get(m, ins))));
  }
}

/// The content -> `(object . (src . dst-names))` map of one function's freshly lowered IR `st3`, or nil without `-g`.
[[nodiscard]] AlVal xa_dws_x64_map(auto st3) {
  const auto d = xa_cmod_xcmdbg(al_nth(int64_t{2}, st3));
  if ((!al_is_vec(d)) || al_is_null(al_at_c<2>(d))) {
    return nullptr;
  } else {
    const auto hot = xa_dws_x64_assign(al_nth(int64_t{0}, st3), al_at_c<2>(d), int64_t{0}, nullptr);
    const auto cold = xa_dws_x64_assign(al_nth(int64_t{1}, st3), al_at_c<2>(d), int64_t{1}, nullptr);
    return xa_dws_x64_bucket(al_reverse(al_append(hot, cold)), AlMap{});
  }
}

/// Remove the entry for object `ins` from bucket `es`: `(info . remaining)`, or nil when absent.
[[nodiscard]] AlVal xa_dws_take_eq(auto es, auto ins, auto pre) {
  if (al_is_null(es)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(es)), ins)) {
    return al_cons(al_tail(al_head(es)), xa_rev_prepend(pre, al_tail(es)));
  } else {
    return xa_dws_take_eq(al_tail(es), ins, al_cons(al_head(es), pre));
  }
}

/// True when GPR id `r` is callee-saved on `a64` (x19..x25, x28) or x86-64 (rbx=3, r14=14, r15=15).
[[nodiscard]] AlVal xa_dws_cs_gpr_p(auto r, auto a64) {
  if (al_truthy(a64)) {
    return (((r >= int64_t{19}) && (r <= int64_t{25})) || (r == int64_t{28}));
  } else {
    return ((r == int64_t{3}) || (r == int64_t{14}) || (r == int64_t{15}));
  }
}

/// True when final backend IR instruction `ins` does not fall through (jump, branch-reg, return, trap).
[[nodiscard]] AlVal xa_dws_nofall_ir_p(auto ins, auto a64) {
  if (!al_is_pair(ins)) {
    return nullptr;
  } else {
    const auto op = al_head(ins);
    if (al_truthy(a64)) {
      return (al_eq(op, al_sym("b")) ||
        al_eq(op, al_sym("b-far")) ||
        al_eq(op, al_sym("br")) ||
        al_eq(op, al_sym("ret")) ||
        al_eq(op, al_sym("brk")) ||
        al_eq(op, al_sym("udf")));
    } else {
      return (al_is_int(op) &&
        ((op == int64_t{7}) ||
          (op == int64_t{8}) ||
          (op == int64_t{21}) ||
          (op == int64_t{60}) ||
          (op == int64_t{115})));
    }
  }
}

/// Scan one AIR-L block's instructions for `f64` boxing (`l.store f64` + `l.tag 5`), `i64` fixnum tagging
/// (`l.shl 3` + `l.fix.word`), and tagged-fixnum `l.fix.word` aliases, recording `boxed-var -> (var ty primary-p)` in `ubm`.
[[nodiscard]] AlVal xa_dws_unbox_scan_insts(auto insts, auto i, auto n, auto f64p, auto shl3, auto ubm) {
  if (i >= n) {
    return std::vector<AlVal>{f64p, shl3, ubm};
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto d0 = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    if (al_equal(op, "l.store") &&
      (xa_list_len(args) == int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args))), "f64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, args)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("imm-i")) &&
      (xa_air_v_op_arg1(al_nth(int64_t{2}, args)) == int64_t{8})) {
      return xa_dws_unbox_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(f64p, xa_air_v_op_arg1(al_nth(int64_t{1}, args)), xa_air_v_op_arg1(al_nth(int64_t{3}, args))),
        shl3,
        ubm
      );
    } else if (al_equal(op, "l.tag") &&
      al_is_str(d0) &&
      (xa_list_len(args) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, args)) == int64_t{5}) &&
      al_has(f64p, xa_air_v_op_arg1(al_nth(int64_t{0}, args)))) {
      return xa_dws_unbox_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        f64p,
        shl3,
        al_put(ubm, d0, al_list(al_get(f64p, xa_air_v_op_arg1(al_nth(int64_t{0}, args))), "f64", true))
      );
    } else if (al_equal(op, "l.shl") &&
      al_is_str(d0) &&
      (xa_list_len(args) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, args)) == int64_t{3})) {
      return xa_dws_unbox_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        f64p,
        al_put(shl3, d0, xa_air_v_op_arg1(al_nth(int64_t{0}, args))),
        ubm
      );
    } else if (al_equal(op, "l.fix.word") &&
      al_is_str(d0) &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
      const auto srcv = xa_air_v_op_arg1(al_head(args));
      return xa_dws_unbox_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        f64p,
        shl3,
        al_if(al_has(shl3, srcv), [&]() { return al_put(ubm, d0, al_list(al_get(shl3, srcv), "i64", true)); }, [&]() { return al_put(ubm, d0, al_list(srcv, "val", nullptr)); })
      );
    } else {
      return xa_dws_unbox_scan_insts(insts, al_fx_add(i, int64_t{1}), n, f64p, shl3, ubm);
    }
  }
}

/// Scan all blocks of AIR-L function `fn` to recover unboxed `f64`/`i64` and tagged-fixnum SSA vars for boxed `val` locals.
[[nodiscard]] AlVal xa_dws_unbox_scan_blks(auto blocks, auto b, auto nb, auto f64p, auto shl3, auto ubm) {
  if (b >= nb) {
    return ubm;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, b));
    const auto r = xa_dws_unbox_scan_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), f64p, shl3, ubm);
    return xa_dws_unbox_scan_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_at_c<0>(r),
      al_at_c<1>(r),
      al_at_c<2>(r)
    );
  }
}

/// Build `boxed-vname -> (unboxed-vname ty primary-p)` map for an AIR-L function.
[[nodiscard]] AlVal xa_dws_unbox_scan(auto air_l_fn) {
  const auto blocks = xa_air_fn_blocks(air_l_fn);
  return xa_dws_unbox_scan_blks(
    blocks,
    int64_t{0},
    xa_air_v_nblks(blocks),
    AlMap{},
    AlMap{},
    AlMap{}
  );
}

/// Remap `"dbg-locals"` entries with pre-DCE `ubm` so dead `l.tag`/`l.fix.word` boxing never drops `-g` local bindings.
[[nodiscard]] AlVal xa_dws_airl_remap_locs(auto locs, auto ubm, auto acc, auto chg) {
  if (al_is_null(locs)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto it = al_head(locs);
    const auto v = al_at_c<2>(it);
    const auto hit = al_get(ubm, v);
    if (al_is_pair(hit) && al_is_str(al_head(hit)) && (!(al_equal(al_head(hit), v)))) {
      const auto u = al_head(hit);
      const auto uty = al_head(al_tail(hit));
      const auto pri = al_nth(int64_t{2}, hit);
      const auto nit = [&]() -> AlVal {
        if (al_truthy(pri)) {
          return std::vector<AlVal>{al_at_c<0>(it), al_at_c<1>(it), u, uty, v, al_at_c<3>(it)};
        } else if (al_len(it) > int64_t{4}) {
          return it;
        } else {
          return std::vector<AlVal>{al_at_c<0>(it), al_at_c<1>(it), v, al_at_c<3>(it), u, uty};
        }
      }();
      return xa_dws_airl_remap_locs(
        al_tail(locs),
        ubm,
        al_cons(nit, acc),
        al_or(chg, [&]() -> AlVal { return (!(al_eq(nit, it))); })
      );
    } else {
      return xa_dws_airl_remap_locs(al_tail(locs), ubm, al_cons(it, acc), chg);
    }
  }
}

/// Follow `ret-subst` (`vname -> (var next)`) up to `lim` hops to find the surviving SSA variable name.
[[nodiscard]] AlVal xa_dws_h_subst_one(auto v, auto ret_subst, auto lim) {
  if ((lim <= int64_t{0}) || (!al_is_str(v))) {
    return v;
  } else {
    const auto hit = al_get(ret_subst, v);
    if (al_is_pair(hit) &&
      al_eq(al_head(hit), al_sym("var")) &&
      al_is_str(al_head(al_tail(hit))) &&
      (!(al_equal(al_head(al_tail(hit)), v)))) {
      return xa_dws_h_subst_one(al_head(al_tail(hit)), ret_subst, al_fx_sub(lim, int64_t{1}));
    } else {
      return v;
    }
  }
}

/// Remap `"dbg-locals"` SSA names through AIR-H inliner `ret-subst`: `(new-locs . chg-p)`.
[[nodiscard]] AlVal xa_dws_h_subst_locs(auto locs, auto ret_subst, auto acc, auto chg) {
  if (al_is_null(locs)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto it = al_head(locs);
    const auto v = al_at_c<2>(it);
    const auto nv = xa_dws_h_subst_one(v, ret_subst, int64_t{8});
    if (al_equal(nv, v)) {
      return xa_dws_h_subst_locs(al_tail(locs), ret_subst, al_cons(it, acc), chg);
    } else {
      return xa_dws_h_subst_locs(
        al_tail(locs),
        ret_subst,
        al_cons(std::vector<AlVal>{al_at_c<0>(it), al_at_c<1>(it), nv, al_at_c<3>(it)}, acc),
        true
      );
    }
  }
}

/// Preserve `-g` `"dbg-locals"` bindings across AIR-H single-block inlining `ret-subst` (O(1) no-op without `-g`).
[[nodiscard]] AlVal xa_dws_h_subst_locals(auto fn, auto ret_subst) {
  const auto attrs = xa_air_fn_attrs(fn);
  const auto dl = al_if((al_is_null(attrs) || (!al_is_map(ret_subst)) || (al_len(ret_subst) == int64_t{0})), [&]() { return nullptr; }, [&]() { return xa_air_v_get_attr(attrs, "dbg-locals"); });
  if (al_is_null(dl) || (!al_is_pair(al_tail(dl)))) {
    return fn;
  } else {
    const auto r = xa_dws_h_subst_locs(al_tail(dl), ret_subst, nullptr, nullptr);
    if (!al_truthy(al_tail(r))) {
      return fn;
    } else {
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
        xa_dws_airl_set_locs(attrs, al_head(r), nullptr)
      );
    }
  }
}

/// Replace the `"dbg-locals"` attribute in `attrs` with `nlocs`.
[[nodiscard]] AlVal xa_dws_airl_set_locs(auto attrs, auto nlocs, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(attrs);
    if (al_is_pair(a) && al_equal(al_head(a), "dbg-locals")) {
      return xa_dws_airl_set_locs(al_tail(attrs), nlocs, al_cons(al_list("dbg-locals", nlocs), acc));
    } else {
      return xa_dws_airl_set_locs(al_tail(attrs), nlocs, al_cons(a, acc));
    }
  }
}

/// Preserve `-g` `"dbg-locals"` bindings across AIR-L DCE by recording unboxed `f64`/`i64` and tagged-fixnum aliases
/// before dead `l.tag`/`l.fix.word` instructions are removed; O(1) no-op when `-g` is off.
[[nodiscard]] AlVal xa_dws_airl_unbox_locals(auto fn) {
  const auto attrs = xa_air_fn_attrs(fn);
  const auto dl = al_if(al_is_null(attrs), [&]() { return nullptr; }, [&]() { return xa_air_v_get_attr(attrs, "dbg-locals"); });
  if (al_is_null(dl) || (!al_is_pair(al_tail(dl)))) {
    return fn;
  } else {
    const auto ubm = xa_dws_unbox_scan(fn);
    const auto r = al_if((al_len(ubm) == int64_t{0}), [&]() { return al_cons(nullptr, nullptr); }, [&]() { return xa_dws_airl_remap_locs(al_tail(dl), ubm, nullptr, nullptr); });
    if (!al_truthy(al_tail(r))) {
      return fn;
    } else {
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
        xa_dws_airl_set_locs(attrs, al_head(r), nullptr)
      );
    }
  }
}

/// True when AIR type string `ty` is a supported DWARF base type (`val`, `i64`, `f64`, `b1`).
[[nodiscard]] AlVal xa_dws_dwarf_type(auto ty) {
  if (al_equal(ty, "i64")) {
    return "i64";
  } else if (al_equal(ty, "f64")) {
    return "f64";
  } else if (al_equal(ty, "b1")) {
    return "b1";
  } else {
    return "val";
  }
}

/// Resolve one SSA variable `vname` of DWARF type `vty` to a backend location `xloc`, or nil when ineligible.
[[nodiscard]] AlVal xa_dws_resolve_one_xloc(auto vname, auto vty, auto loc_map, auto vmap, auto fr, auto a64, auto skip_cs_p, auto skip_raw_p) {
  const auto vid = al_if(al_is_map(vmap), [&]() { return xa_air_ra_vmap_get(vmap, vname); }, [&]() { return nullptr; });
  const auto loc = al_if((al_is_int(vid) && al_is_map(loc_map)), [&]() { return al_get(loc_map, vid); }, [&]() { return nullptr; });
  const auto frameless = al_if(al_truthy(a64), [&]() { return xa_be_a64_fr_frameless_p(fr); }, [&]() { return xa_be_x64_fr_frameless_p(fr); });
  const auto raw_p = (al_is_pair(loc) && al_eq(al_head(loc), al_sym("raw-slot")));
  const auto ok0 = ((!al_is_null(loc)) &&
    (!(al_truthy(skip_raw_p) && al_truthy(raw_p))) &&
    (!(al_is_pair(loc) &&
      (al_eq(al_head(loc), al_sym("simd-slot")) ||
        al_eq(al_head(loc), al_sym("scratch-slot")) ||
        al_eq(al_head(loc), al_sym("fp-tmp")) ||
        al_eq(al_head(loc), al_sym("fp-tmp2")) ||
        al_eq(al_head(loc), al_sym("simd-tmp")) ||
        al_eq(al_head(loc), al_sym("simd-tmp2")) ||
        al_eq(al_head(loc), al_sym("ymm-tmp"))))));
  const auto xloc = [&]() -> AlVal {
    if (al_truthy(ok0)) {
      if (al_truthy(a64)) {
        return xa_be_a64_resolve_loc(loc, fr);
      } else {
        return xa_be_x64_resolve_loc(loc, fr);
      }
    } else {
      return nullptr;
    }
  }();
  if (al_is_pair(xloc) &&
    (!(al_eq(al_head(xloc), al_sym("mem")) && al_truthy(frameless))) &&
    (!(al_eq(al_head(xloc), al_sym("gpr")) &&
      al_truthy(skip_cs_p) &&
      al_truthy(xa_dws_cs_gpr_p(al_tail(xloc), a64)))) &&
    (!(al_eq(al_head(xloc), al_sym("ymm")))) &&
    (al_eq(al_head(xloc), al_sym("gpr")) ||
      al_eq(al_head(xloc), al_sym("mem")) ||
      (al_equal(vty, "f64") &&
        (al_eq(al_head(xloc), al_sym("xmm")) || al_eq(al_head(xloc), al_sym("fpr")))))) {
    return xloc;
  } else {
    return nullptr;
  }
}

/// Pick primary and fallback `(var . ty)` pair for one `"dbg-locals"` item using `ubm` and any pre-DCE slot 4/5 fallback.
[[nodiscard]] AlVal xa_dws_local_cands(auto it, auto v0, auto vty0, auto ubm) {
  const auto uh = al_if(al_is_map(ubm), [&]() { return al_get(ubm, v0); }, [&]() { return nullptr; });
  const auto pri_u = al_and(
    al_is_pair(uh),
    [&]() -> AlVal {
      return al_and(al_nth(int64_t{2}, uh), [&]() -> AlVal { return (!(al_equal(al_head(uh), v0))); });
    }
  );
  const auto fb_u = (al_is_pair(uh) && (!(al_truthy(al_nth(int64_t{2}, uh)))) && (!(al_equal(al_head(uh), v0))));
  const auto has_s4 = ((al_len(it) > int64_t{5}) &&
    al_is_str(al_at_c<4>(it)) &&
    (!(al_equal(al_at_c<4>(it), v0))));
  if (al_truthy(pri_u)) {
    return al_list(al_head(uh), al_head(al_tail(uh)), v0, vty0);
  } else if (al_truthy(fb_u)) {
    return al_list(v0, vty0, al_head(uh), al_head(al_tail(uh)));
  } else if (al_truthy(has_s4)) {
    return al_list(v0, vty0, al_at_c<4>(it), xa_dws_dwarf_type(al_at_c<5>(it)));
  } else {
    return al_list(v0, vty0, nullptr, nullptr);
  }
}

/// Resolve a function's recorded `"dbg-locals"` against RA `loc-map`, `vmap`, and frame `fr`.
/// Returns `(resolved-list . vname->idxs-map)` where each resolved entry is `#(idx nm file line vty xloc ssa-var fb)`.
[[nodiscard]] AlVal xa_dws_resolve_locals(auto locs, auto loc_map, auto vmap, auto fr, auto valtbl, auto ubm, auto a64, auto skip_cs_p, auto skip_raw_p, auto idx, auto acc, auto vm) {
  if (al_is_null(locs)) {
    return al_cons(al_reverse(acc), vm);
  } else {
    const auto it = al_head(locs);
    const auto nm = al_at_c<0>(it);
    const auto dsrc = al_at_c<1>(it);
    const auto fi = xa_dws_src_file(dsrc);
    const auto ln = xa_dws_src_line(dsrc);
    const auto v0 = al_at_c<2>(it);
    const auto vty00 = al_if(al_is_map(valtbl), [&]() { return xa_air_v_val_type(v0, valtbl); }, [&]() { return al_at_c<3>(it); });
    const auto vty0 = xa_dws_dwarf_type(al_if(al_is_str(vty00), [&]() { return vty00; }, [&]() { return al_at_c<3>(it); }));
    const auto cs = xa_dws_local_cands(it, v0, vty0, ubm);
    const auto vp = al_nth(int64_t{0}, cs);
    const auto tp = al_nth(int64_t{1}, cs);
    const auto vf = al_nth(int64_t{2}, cs);
    const auto tf = al_nth(int64_t{3}, cs);
    const auto xp = xa_dws_resolve_one_xloc(vp, tp, loc_map, vmap, fr, a64, skip_cs_p, skip_raw_p);
    const auto xf = al_if(al_is_str(vf), [&]() { return xa_dws_resolve_one_xloc(vf, tf, loc_map, vmap, fr, a64, skip_cs_p, skip_raw_p); }, [&]() { return nullptr; });
    if (!al_is_null(xp)) {
      const auto has_fb = (!al_is_null(xf));
      const auto fb_idx = al_fx_add(idx, int64_t{1});
      const auto fb = al_if(al_truthy(has_fb), [&]() { return std::vector<AlVal>{fb_idx, nm, fi, ln, tf, xf, vf, nullptr}; }, [&]() { return nullptr; });
      const auto rec = std::vector<AlVal>{idx, nm, fi, ln, tp, xp, vp, fb};
      const auto vm1 = al_put(vm, vp, al_cons(idx, al_get(vm, vp)));
      const auto vm2 = al_if(al_truthy(has_fb), [&]() { return al_put(vm1, vf, al_cons(fb_idx, al_get(vm1, vf))); }, [&]() { return vm1; });
      return xa_dws_resolve_locals(
        al_tail(locs),
        loc_map,
        vmap,
        fr,
        valtbl,
        ubm,
        a64,
        skip_cs_p,
        skip_raw_p,
        al_if(al_truthy(has_fb), [&]() { return al_fx_add(idx, int64_t{2}); }, [&]() { return al_fx_add(idx, int64_t{1}); }),
        al_cons(rec, acc),
        vm2
      );
    } else if (!al_is_null(xf)) {
      const auto rec = std::vector<AlVal>{idx, nm, fi, ln, tf, xf, vf, nullptr};
      return xa_dws_resolve_locals(
        al_tail(locs),
        loc_map,
        vmap,
        fr,
        valtbl,
        ubm,
        a64,
        skip_cs_p,
        skip_raw_p,
        al_fx_add(idx, int64_t{1}),
        al_cons(rec, acc),
        al_put(vm, vf, al_cons(idx, al_get(vm, vf)))
      );
    } else {
      return xa_dws_resolve_locals(
        al_tail(locs),
        loc_map,
        vmap,
        fr,
        valtbl,
        ubm,
        a64,
        skip_cs_p,
        skip_raw_p,
        idx,
        acc,
        vm
      );
    }
  }
}

/// Update `last-def` map (`vname -> seq`) for all names in `dnames` that appear in `vm`.
[[nodiscard]] AlVal xa_dws_mark_defs(auto dnames, auto vm, auto seq, auto last_def) {
  if (al_is_null(dnames)) {
    return last_def;
  } else {
    const auto v = al_head(dnames);
    return xa_dws_mark_defs(
      al_tail(dnames),
      vm,
      seq,
      al_if(al_has(vm, v), [&]() { return al_put(last_def, v, seq); }, [&]() { return last_def; })
    );
  }
}

/// Match every instruction in `xs` against `dm`, producing `(list matched-list last-def-map rem-dm)` in program order.
[[nodiscard]] AlVal xa_dws_match_ir_ex(auto xs, auto dm, auto vm, auto a64, auto seq, auto acc, auto last_def) {
  if (al_is_null(xs)) {
    return al_list(al_reverse(acc), last_def, dm);
  } else {
    const auto ins = al_head(xs);
    if (al_truthy(al_if(al_truthy(a64), [&]() { return xa_dws_a64_non_ins_p(ins); }, [&]() { return ((!al_is_pair(ins)) || al_eq(al_head(ins), int64_t{0})); }))) {
      return xa_dws_match_ir_ex(
        al_tail(xs),
        dm,
        vm,
        a64,
        al_fx_add(seq, int64_t{1}),
        al_cons(al_cons(ins, nullptr), acc),
        last_def
      );
    } else {
      const auto hit = xa_dws_take_eq(al_get(dm, ins), ins, nullptr);
      const auto info = al_if(al_is_null(hit), [&]() { return nullptr; }, [&]() { return al_head(hit); });
      const auto dm1 = al_if(al_is_null(hit), [&]() { return dm; }, [&]() { return al_put(dm, ins, al_tail(hit)); });
      const auto ld1 = [&]() -> AlVal {
        if (al_is_pair(info) &&
          al_is_pair(al_tail(info)) &&
          (!al_is_null(vm)) &&
          (!(al_truthy(xa_dws_nofall_ir_p(ins, a64))))) {
          return xa_dws_mark_defs(al_tail(info), vm, seq, last_def);
        } else {
          return last_def;
        }
      }();
      return xa_dws_match_ir_ex(
        al_tail(xs),
        dm1,
        vm,
        a64,
        al_fx_add(seq, int64_t{1}),
        al_cons(al_cons(ins, info), acc),
        ld1
      );
    }
  }
}

/// Match every instruction in `xs` against `dm`, producing `(matched-list . last-def-map)` in program order.
[[nodiscard]] AlVal xa_dws_match_ir(auto xs, auto dm, auto vm, auto a64, auto seq, auto acc, auto last_def) {
  const auto r = xa_dws_match_ir_ex(xs, dm, vm, a64, seq, acc, last_def);
  return al_cons(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r));
}

/// Return destination register key `(kind . reg)` (`'gpr` or `'fpr`) of an AArch64 IR instruction, or nil.
[[nodiscard]] AlVal xa_dws_a64_dst_reg(auto ins) {
  if ((!al_is_pair(ins)) ||
    (!al_is_pair(al_tail(ins))) ||
    (!(al_is_int(al_nth(int64_t{1}, ins))))) {
    return nullptr;
  } else {
    const auto op = al_head(ins);
    const auto rd = al_nth(int64_t{1}, ins);
    if (al_eq(op, al_sym("ldur-d")) ||
      al_eq(op, al_sym("ldr-d")) ||
      al_eq(op, al_sym("ldr-d-rx")) ||
      al_eq(op, al_sym("ldr-d-sx")) ||
      al_eq(op, al_sym("fmov-dd")) ||
      al_eq(op, al_sym("fmov-dx")) ||
      al_eq(op, al_sym("fadd-d")) ||
      al_eq(op, al_sym("fsub-d")) ||
      al_eq(op, al_sym("fmul-d")) ||
      al_eq(op, al_sym("fdiv-d")) ||
      al_eq(op, al_sym("fsqrt-d")) ||
      al_eq(op, al_sym("fneg-d")) ||
      al_eq(op, al_sym("fabs-d")) ||
      al_eq(op, al_sym("fmadd-d")) ||
      al_eq(op, al_sym("fmsub-d")) ||
      al_eq(op, al_sym("scvtf-dx")) ||
      al_eq(op, al_sym("fcsel-d")) ||
      al_eq(op, al_sym("fcvt-ds"))) {
      return al_cons(al_sym("fpr"), rd);
    } else if (al_eq(op, al_sym("add-r")) ||
      al_eq(op, al_sym("sub-r")) ||
      al_eq(op, al_sym("and-r")) ||
      al_eq(op, al_sym("orr-r")) ||
      al_eq(op, al_sym("eor-r")) ||
      al_eq(op, al_sym("add-i")) ||
      al_eq(op, al_sym("sub-i")) ||
      al_eq(op, al_sym("mov-rr")) ||
      al_eq(op, al_sym("movz")) ||
      al_eq(op, al_sym("movn")) ||
      al_eq(op, al_sym("mul")) ||
      al_eq(op, al_sym("madd")) ||
      al_eq(op, al_sym("msub")) ||
      al_eq(op, al_sym("ubfm")) ||
      al_eq(op, al_sym("sbfm")) ||
      al_eq(op, al_sym("ldur-x")) ||
      al_eq(op, al_sym("ldr-x")) ||
      al_eq(op, al_sym("ldursw")) ||
      al_eq(op, al_sym("ldrsw-rx")) ||
      al_eq(op, al_sym("ldr-rx")) ||
      al_eq(op, al_sym("add-r-lsl")) ||
      al_eq(op, al_sym("add-r-lsr")) ||
      al_eq(op, al_sym("add-r-asr")) ||
      al_eq(op, al_sym("sub-r-lsl")) ||
      al_eq(op, al_sym("sub-r-lsr")) ||
      al_eq(op, al_sym("sub-r-asr")) ||
      al_eq(op, al_sym("and-r-lsl")) ||
      al_eq(op, al_sym("and-r-lsr")) ||
      al_eq(op, al_sym("and-r-asr")) ||
      al_eq(op, al_sym("orr-r-lsl")) ||
      al_eq(op, al_sym("orr-r-lsr")) ||
      al_eq(op, al_sym("orr-r-asr")) ||
      al_eq(op, al_sym("eor-r-lsl")) ||
      al_eq(op, al_sym("eor-r-lsr")) ||
      al_eq(op, al_sym("eor-r-asr"))) {
      return al_cons(al_sym("gpr"), rd);
    } else {
      return nullptr;
    }
  }
}

/// Return destination location key `(kind . loc)` (`'mem`, `'gpr`, or `'xmm`) of an x86-64 IR instruction, or nil.
[[nodiscard]] AlVal xa_dws_x64_dst_loc(auto ins) {
  if ((!al_is_pair(ins)) || (!al_is_int(al_head(ins))) || (!al_is_pair(al_tail(ins)))) {
    return nullptr;
  } else {
    const auto op = al_head(ins);
    const auto a1 = al_nth(int64_t{1}, ins);
    if (((op == int64_t{3}) ||
        (op == int64_t{96}) ||
        (op == int64_t{115}) ||
        (op == int64_t{136}) ||
        (op == int64_t{142})) &&
      al_is_int(a1) &&
      (a1 == int64_t{5}) &&
      al_is_pair(al_tail(al_tail(ins))) &&
      al_is_int(al_nth(int64_t{2}, ins))) {
      return al_cons(al_sym("mem"), al_nth(int64_t{2}, ins));
    } else if ((op == int64_t{76}) &&
      al_is_pair(al_tail(al_tail(ins))) &&
      al_is_int(al_nth(int64_t{2}, ins))) {
      return al_cons(al_sym("gpr"), al_nth(int64_t{2}, ins));
    } else if (!al_is_int(a1)) {
      return nullptr;
    } else if ((op == int64_t{79}) ||
      (op == int64_t{86}) ||
      (op == int64_t{87}) ||
      (op == int64_t{88}) ||
      (op == int64_t{89}) ||
      (op == int64_t{90}) ||
      (op == int64_t{92}) ||
      (op == int64_t{94}) ||
      (op == int64_t{95}) ||
      (op == int64_t{114}) ||
      (op == int64_t{116}) ||
      (op == int64_t{117}) ||
      (op == int64_t{118}) ||
      (op == int64_t{119}) ||
      (op == int64_t{152}) ||
      (op == int64_t{161}) ||
      (op == int64_t{168}) ||
      (op == int64_t{184}) ||
      (op == int64_t{185}) ||
      (op == int64_t{215})) {
      return al_cons(al_sym("xmm"), a1);
    } else if ((op == int64_t{1}) ||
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
      (op == int64_t{31}) ||
      (op == int64_t{32}) ||
      (op == int64_t{33}) ||
      (op == int64_t{34}) ||
      (op == int64_t{35}) ||
      (op == int64_t{36}) ||
      (op == int64_t{37}) ||
      (op == int64_t{38}) ||
      (op == int64_t{56}) ||
      (op == int64_t{61}) ||
      (op == int64_t{62}) ||
      (op == int64_t{77}) ||
      (op == int64_t{80}) ||
      (op == int64_t{93}) ||
      (op == int64_t{120}) ||
      (op == int64_t{135}) ||
      (op == int64_t{141}) ||
      (op == int64_t{145}) ||
      (op == int64_t{148})) {
      return al_cons(al_sym("gpr"), a1);
    } else {
      return nullptr;
    }
  }
}

/// Return target-appropriate destination location key for `ins` (`a64` selects AArch64 vs x86-64).
[[nodiscard]] AlVal xa_dws_dst_key(auto ins, auto a64) {
  if (al_truthy(a64)) {
    return xa_dws_a64_dst_reg(ins);
  } else {
    return xa_dws_x64_dst_loc(ins);
  }
}

/// Build `vname -> xloc` map from resolved local records `rlocs` (including slot-7 fallbacks) so fused-def recovery
/// only matches instructions writing a variable's actual resolved home (`(mem . off)` / `(gpr . r)` / `(fpr|xmm . r)`).
[[nodiscard]] AlVal xa_dws_vloc_map(auto rlocs, auto m) {
  if (al_is_null(rlocs)) {
    return m;
  } else {
    const auto rec = al_head(rlocs);
    const auto m1 = al_put(m, al_at_c<6>(rec), al_at_c<5>(rec));
    const auto fb = al_if((al_len(rec) > int64_t{7}), [&]() { return al_at_c<7>(rec); }, [&]() { return nullptr; });
    const auto m2 = al_if(al_is_vec(fb), [&]() { return al_put(m1, al_at_c<6>(fb), al_at_c<5>(fb)); }, [&]() { return m1; });
    return xa_dws_vloc_map(al_tail(rlocs), m2);
  }
}

/// Collect missing `(src . vname)` pairs from `dnames` (in `vm`, absent from `last-def`, matching `rk`) onto `acc`.
[[nodiscard]] AlVal xa_dws_a64_miss_dnames(auto dnames, auto src, auto vm, auto last_def, auto vloc_m, auto rk, auto acc) {
  if (al_is_null(dnames)) {
    return acc;
  } else {
    const auto v = al_head(dnames);
    return xa_dws_a64_miss_dnames(
      al_tail(dnames),
      src,
      vm,
      last_def,
      vloc_m,
      rk,
      [&]() -> AlVal {
        if (al_has(vm, v) &&
          (!(al_has(last_def, v))) &&
          (al_is_null(vloc_m) || al_equal(al_get(vloc_m, v), rk))) {
          return al_cons(al_cons(src, v), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Collect missing `(src . vname)` entries from remaining unmatched `dm` bucket `es` onto `acc`.
[[nodiscard]] AlVal xa_dws_a64_rem_bucket(auto es, auto vm, auto last_def, auto vloc_m, auto rk, auto acc) {
  if (al_is_null(es)) {
    return acc;
  } else {
    const auto info = al_tail(al_head(es));
    const auto src = al_if(al_is_pair(info), [&]() { return al_head(info); }, [&]() { return nullptr; });
    const auto ms = al_if((al_is_pair(info) && al_is_pair(al_tail(info))), [&]() { return xa_dws_a64_miss_dnames(al_tail(info), src, vm, last_def, vloc_m, rk, nullptr); }, [&]() { return nullptr; });
    return xa_dws_a64_rem_bucket(al_tail(es), vm, last_def, vloc_m, rk, al_append(ms, acc));
  }
}

/// Index remaining unmatched defining instructions in `rem-dm` by destination key `(kind . loc)`.
[[nodiscard]] AlVal xa_dws_a64_rem_by_reg(auto ks, auto rem_dm, auto vm, auto last_def, auto vloc_m, auto a64, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto ins = al_head(ks);
    const auto es = al_get(rem_dm, ins);
    const auto rk = al_if(al_is_pair(es), [&]() { return xa_dws_dst_key(ins, a64); }, [&]() { return nullptr; });
    if (!al_is_null(rk)) {
      const auto ms = xa_dws_a64_rem_bucket(es, vm, last_def, vloc_m, rk, nullptr);
      return xa_dws_a64_rem_by_reg(
        al_tail(ks),
        rem_dm,
        vm,
        last_def,
        vloc_m,
        a64,
        al_if(al_is_null(ms), [&]() { return m; }, [&]() { return al_put(m, rk, al_append(ms, al_get(m, rk))); })
      );
    } else {
      return xa_dws_a64_rem_by_reg(al_tail(ks), rem_dm, vm, last_def, vloc_m, a64, m);
    }
  }
}

/// Collect variable names from `(src . vname)` list `ms` whose `src` falls in same file and `[lo-ln, hi-ln]` inclusive.
[[nodiscard]] AlVal xa_dws_a64_pick_in_span(auto ms, auto cur_src, auto next_src, auto acc) {
  if (al_is_null(ms) || al_is_null(cur_src) || al_is_null(next_src)) {
    return acc;
  } else {
    const auto it = al_head(ms);
    const auto s = al_head(it);
    const auto cf = xa_dws_src_file(cur_src);
    const auto nf = xa_dws_src_file(next_src);
    const auto cl = xa_dws_src_line(cur_src);
    const auto nl = xa_dws_src_line(next_src);
    const auto ok = ((!al_is_null(s)) &&
      (cf == nf) &&
      (xa_dws_src_file(s) == cf) &&
      (cl <= nl) &&
      (xa_dws_src_line(s) >= cl) &&
      (xa_dws_src_line(s) <= nl));
    return xa_dws_a64_pick_in_span(
      al_tail(ms),
      cur_src,
      next_src,
      al_if(al_truthy(ok), [&]() { return al_cons(al_tail(it), acc); }, [&]() { return acc; })
    );
  }
}

/// Pick a unique matching variable from `(src . vname)` candidates `ms` using surrounding source locations `cur-src`
/// and `next-src`, preferring an exact file+line match, else a unique candidate within `[cur-line, next-line]`.
[[nodiscard]] AlVal xa_dws_a64_pick_miss(auto ms, auto cur_src, auto next_src) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_is_null(al_tail(ms))) {
    return al_tail(al_head(ms));
  } else {
    const auto h1 = xa_dws_a64_pick_by_src(ms, cur_src, nullptr);
    if (al_is_pair(h1) && al_is_null(al_tail(h1))) {
      return al_head(h1);
    } else {
      const auto h2 = xa_dws_a64_pick_by_src(ms, next_src, nullptr);
      if (al_is_pair(h2) && al_is_null(al_tail(h2))) {
        return al_head(h2);
      } else {
        const auto h3 = xa_dws_a64_pick_in_span(ms, cur_src, next_src, nullptr);
        if (al_is_pair(h3) && al_is_null(al_tail(h3))) {
          return al_head(h3);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Collect variable names from `(src . vname)` list `ms` whose `src` matches `want` (same file and line).
[[nodiscard]] AlVal xa_dws_a64_pick_by_src(auto ms, auto want, auto acc) {
  if (al_is_null(ms) || al_is_null(want)) {
    return acc;
  } else {
    const auto it = al_head(ms);
    const auto s = al_head(it);
    const auto ok = ((!al_is_null(s)) &&
      (xa_dws_src_file(s) == xa_dws_src_file(want)) &&
      (xa_dws_src_line(s) == xa_dws_src_line(want)));
    return xa_dws_a64_pick_by_src(
      al_tail(ms),
      want,
      al_if(al_truthy(ok), [&]() { return al_cons(al_tail(it), acc); }, [&]() { return acc; })
    );
  }
}

/// Nearest non-nil statement `src` within the next `k` matched pairs.
[[nodiscard]] AlVal xa_dws_a64_next_src(auto pairs, auto k) {
  if (al_is_null(pairs) || (k <= int64_t{0})) {
    return nullptr;
  } else if (al_is_pair(al_tail(al_head(pairs))) && (!al_is_null(al_head(al_tail(al_head(pairs)))))) {
    return al_head(al_tail(al_head(pairs)));
  } else {
    return xa_dws_a64_next_src(al_tail(pairs), al_fx_sub(k, int64_t{1}));
  }
}

/// Walk matched `(ins . info)` pairs to recover `last-def` entries for peephole-rewritten/fused defining ops.
[[nodiscard]] AlVal xa_dws_a64_fused_walk(auto pairs, auto by_reg, auto cur_src, auto seq, auto a64, auto last_def) {
  if (al_is_null(pairs)) {
    return last_def;
  } else {
    const auto p = al_head(pairs);
    const auto ins = al_head(p);
    const auto info = al_tail(p);
    const auto cur1 = al_if((al_is_pair(info) && (!al_is_null(al_head(info)))), [&]() { return al_head(info); }, [&]() { return cur_src; });
    const auto rk = al_if(al_is_null(info), [&]() { return xa_dws_dst_key(ins, a64); }, [&]() { return nullptr; });
    const auto ms = al_if(al_is_null(rk), [&]() { return nullptr; }, [&]() { return al_get(by_reg, rk); });
    const auto v = al_if(al_is_null(ms), [&]() { return nullptr; }, [&]() { return xa_dws_a64_pick_miss(ms, cur1, xa_dws_a64_next_src(al_tail(pairs), int64_t{4})); });
    const auto ld1 = al_if(al_is_str(v), [&]() { return al_put(last_def, v, seq); }, [&]() { return last_def; });
    return xa_dws_a64_fused_walk(
      al_tail(pairs),
      by_reg,
      cur1,
      al_fx_add(seq, int64_t{1}),
      a64,
      ld1
    );
  }
}

/// Recover `last-def` positions for locals whose defining instruction was copy-forwarded or fused by peephole.
[[nodiscard]] AlVal xa_dws_recover_fused(auto pairs, auto rem_dm, auto vm, auto last_def, auto rlocs, auto a64) {
  if (al_is_null(vm) || (!al_is_map(rem_dm)) || (al_len(rem_dm) == int64_t{0})) {
    return last_def;
  } else {
    const auto vloc_m = al_if(al_is_null(rlocs), [&]() { return nullptr; }, [&]() { return xa_dws_vloc_map(rlocs, AlMap{}); });
    const auto by_reg = xa_dws_a64_rem_by_reg(al_map_keys(rem_dm), rem_dm, vm, last_def, vloc_m, a64, AlMap{});
    if (al_len(by_reg) == int64_t{0}) {
      return last_def;
    } else {
      return xa_dws_a64_fused_walk(pairs, by_reg, nullptr, int64_t{0}, a64, last_def);
    }
  }
}

/// Recover `last-def` positions for AArch64 locals whose defining instruction was copy-forwarded or fused by peephole.
[[nodiscard]] AlVal xa_dws_a64_recover_fused(auto pairs, auto rem_dm, auto vm, auto last_def) {
  return xa_dws_recover_fused(pairs, rem_dm, vm, last_def, nullptr, true);
}

/// Build `seq -> (list of var-idxs)` map from `last-def` (`vname -> seq`) and `vm` (`vname -> idxs`).
[[nodiscard]] AlVal xa_dws_seq_vars(auto vnames, auto vm, auto last_def, auto m) {
  if (al_is_null(vnames)) {
    return m;
  } else {
    const auto v = al_head(vnames);
    const auto s = al_get(last_def, v);
    return xa_dws_seq_vars(
      al_tail(vnames),
      vm,
      last_def,
      al_if(al_is_null(s), [&]() { return m; }, [&]() { return al_put(m, s, al_append(al_get(vm, v), al_get(m, s))); })
    );
  }
}

/// Prepend `xdbg_vs_<fl>_<idx>` label instructions for each index in `idxs` onto reversed `acc`.
[[nodiscard]] AlVal xa_dws_emit_vs_lbls(auto idxs, auto fl, auto a64, auto acc) {
  if (al_is_null(idxs)) {
    return acc;
  } else {
    const auto lbl = xa_dw_join(al_list("xdbg_vs_", fl, "_", al_str(al_head(idxs))));
    return xa_dws_emit_vs_lbls(
      al_tail(idxs),
      fl,
      a64,
      al_cons(al_if(al_truthy(a64), [&]() { return al_list(al_sym("lbl"), lbl); }, [&]() { return al_list(int64_t{0}, lbl); }), acc)
    );
  }
}

/// Build a statement or inline-site label name for `src`, updating `inl-ctx`: `(label-name . new-inl-ctx)`.
[[nodiscard]] AlVal xa_dws_mk_stmt_lbl(auto fl, auto k, auto src, auto inl_ctx) {
  const auto chain = xa_dws_src_chain(src);
  if (al_is_null(chain)) {
    return al_cons(xa_dw_join(al_list("xdbg_", fl, "_", al_str(k), "_", al_str(xa_dws_src_pos(src)))), inl_ctx);
  } else {
    const auto ir = xa_dws_intern_inl(chain, inl_ctx);
    return al_cons(xa_dw_join(
      al_list(
        "xdbg_",
        fl,
        "_",
        al_str(k),
        "_",
        al_str(xa_dws_src_pos(src)),
        "_i",
        al_str(al_head(ir))
      )
    ), al_tail(ir));
  }
}

/// Walk matched `(ins . info)` pairs, emitting statement/inline labels before instructions and `xdbg_vs_*` labels
/// after fall-through defining instructions. Resets inline chain when a real AIR-L instruction has `src = nil`
/// or when an unlabeled backend stub (`info = nil`) follows a no-fall-through terminator (`after-nf`).
[[nodiscard]] AlVal xa_dws_emit_labels(auto pairs, auto fl, auto cur, auto k, auto seq, auto sv_m, auto inl_ctx, auto a64, auto after_nf, auto acc) {
  if (al_is_null(pairs)) {
    return al_cons(al_reverse(acc), inl_ctx);
  } else {
    const auto p = al_head(pairs);
    const auto ins = al_head(p);
    const auto info = al_tail(p);
    const auto is_non = al_if(al_truthy(a64), [&]() { return xa_dws_a64_non_ins_p(ins); }, [&]() { return ((!al_is_pair(ins)) || al_eq(al_head(ins), int64_t{0})); });
    const auto src0 = al_if(al_is_pair(info), [&]() { return al_head(info); }, [&]() { return nullptr; });
    const auto cur_ch = xa_dws_src_chain(cur);
    const auto close_inl = al_and(
      (!al_truthy(is_non)),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(cur_ch),
          [&]() -> AlVal {
            return al_or(
              (al_is_pair(info) && al_is_null(src0)),
              [&]() -> AlVal {
                return al_and(after_nf, [&]() -> AlVal { return al_is_null(info); });
              }
            );
          }
        );
      }
    );
    const auto src = al_if(al_truthy(close_inl), [&]() { return al_nth(int64_t{1}, al_head(cur_ch)); }, [&]() { return src0; });
    const auto skip_pre = ((!al_truthy(a64)) && al_is_pair(ins) && al_eq(al_head(ins), int64_t{150}));
    const auto emit_s = ((!al_truthy(skip_pre)) && (!al_is_null(src)) && (!(al_equal(src, cur))));
    const auto sr = al_if(al_truthy(emit_s), [&]() { return xa_dws_mk_stmt_lbl(fl, k, src, inl_ctx); }, [&]() { return nullptr; });
    const auto acc1 = al_if(al_truthy(emit_s), [&]() { return al_cons(ins, al_cons(al_if(al_truthy(a64), [&]() { return al_list(al_sym("lbl"), al_head(sr)); }, [&]() { return al_list(int64_t{0}, al_head(sr)); }), acc)); }, [&]() { return al_cons(ins, acc); });
    const auto inl1 = al_if(al_truthy(emit_s), [&]() { return al_tail(sr); }, [&]() { return inl_ctx; });
    const auto cur1 = al_if(al_truthy(emit_s), [&]() { return src; }, [&]() { return cur; });
    const auto k1 = al_if(al_truthy(emit_s), [&]() { return al_fx_add(k, int64_t{1}); }, [&]() { return k; });
    const auto nf_p = al_and((!al_truthy(is_non)), [&]() -> AlVal { return xa_dws_nofall_ir_p(ins, a64); });
    const auto vidxs = al_if((al_is_null(sv_m) || al_truthy(nf_p)), [&]() { return nullptr; }, [&]() { return al_get(sv_m, seq); });
    const auto next_150 = ((!al_truthy(a64)) &&
      al_is_pair(al_tail(pairs)) &&
      al_is_pair(al_head(al_head(al_tail(pairs)))) &&
      al_eq(al_head(al_head(al_head(al_tail(pairs)))), int64_t{150}));
    const auto acc2 = al_if((al_is_pair(vidxs) && (!al_truthy(next_150))), [&]() { return xa_dws_emit_vs_lbls(vidxs, fl, a64, acc1); }, [&]() { return acc1; });
    return xa_dws_emit_labels(
      al_tail(pairs),
      fl,
      cur1,
      k1,
      al_fx_add(seq, int64_t{1}),
      sv_m,
      inl1,
      a64,
      al_if(al_truthy(is_non), [&]() { return after_nf; }, [&]() { return nf_p; }),
      acc2
    );
  }
}

/// Final x86-64 IR labeling & `-g` metadata capture for one function: emits statement, inline-site, and local-var
/// start labels, stores resolved locals and interned inline chains in `cmod`'s `:dbg`, and resets checkpoints.
[[nodiscard]] AlVal xa_dws_x64_finish_fn(auto ir, auto dm, auto fn_lbl, auto air_l_fn, auto loc_map, auto vmap, auto fr, auto skip_cs_p, auto skip_raw_p, auto cmod) {
  const auto d = xa_cmod_xcmdbg(cmod);
  if ((!al_is_vec(d)) || al_is_null(dm) || (!al_is_pair(ir))) {
    return al_cons(ir, xa_dws_x64_reset(cmod));
  } else {
    const auto fl = al_if(al_is_str(fn_lbl), [&]() { return fn_lbl; }, [&]() { return al_format_sexp(fn_lbl); });
    const auto lattr = xa_air_v_get_attr(xa_air_fn_attrs(air_l_fn), "dbg-locals");
    const auto ubm = al_if(al_is_null(lattr), [&]() { return nullptr; }, [&]() { return xa_dws_unbox_scan(air_l_fn); });
    const auto lr = [&]() -> AlVal {
      if (al_is_null(lattr)) {
        return al_cons(nullptr, nullptr);
      } else {
        return xa_dws_resolve_locals(
          al_tail(lattr),
          loc_map,
          vmap,
          fr,
          xa_air_fn_valtbl(air_l_fn),
          ubm,
          nullptr,
          skip_cs_p,
          skip_raw_p,
          int64_t{0},
          nullptr,
          AlMap{}
        );
      }
    }();
    const auto rlocs = al_head(lr);
    const auto vm = al_tail(lr);
    const auto mr = xa_dws_match_ir_ex(al_tail(ir), dm, vm, nullptr, int64_t{0}, nullptr, AlMap{});
    const auto ld = xa_dws_recover_fused(
      al_nth(int64_t{0}, mr),
      al_nth(int64_t{2}, mr),
      vm,
      al_nth(int64_t{1}, mr),
      rlocs,
      nullptr
    );
    const auto sv_m = al_if(al_is_null(vm), [&]() { return nullptr; }, [&]() { return xa_dws_seq_vars(al_map_keys(vm), vm, ld, AlMap{}); });
    const auto inl0 = al_if((al_len(d) > int64_t{3}), [&]() { return al_at_c<3>(d); }, [&]() { return std::vector<AlVal>{int64_t{1}, AlMap{}, AlMap{}}; });
    const auto er = xa_dws_emit_labels(
      al_nth(int64_t{0}, mr),
      fl,
      nullptr,
      int64_t{0},
      int64_t{0},
      sv_m,
      inl0,
      nullptr,
      nullptr,
      nullptr
    );
    const auto flm0 = al_if((al_len(d) > int64_t{4}), [&]() { return al_at_c<4>(d); }, [&]() { return AlMap{}; });
    const auto flm1 = al_if(al_is_null(rlocs), [&]() { return flm0; }, [&]() { return al_put(flm0, fl, rlocs); });
    const auto cmod1 = xa_cmod_upd(
      cmod,
      al_sym(":dbg"),
      std::vector<AlVal>{al_at_c<0>(d), al_at_c<1>(d), nullptr, al_tail(er), flm1}
    );
    return al_cons(al_cons(al_head(ir), al_cons(al_list(int64_t{0}, xa_dw_join(al_list("xdbg_", fl, "_m"))), al_head(er))), cmod1);
  }
}

/// Final AArch64 IR labeling & `-g` metadata capture for one function (twin of `xa-dws-x64-finish-fn`).
[[nodiscard]] AlVal xa_dws_a64_finish_fn(auto ir, auto dm_cmod, auto fn_lbl, auto air_l_fn, auto loc_map, auto vmap, auto fr, auto skip_cs_p, auto skip_raw_p, auto cmod, auto ev_p) {
  const auto d0 = xa_cmod_xcmdbg(dm_cmod);
  const auto dm = al_if((al_is_vec(d0) && al_is_map(al_at_c<2>(d0))), [&]() { return al_at_c<2>(d0); }, [&]() { return nullptr; });
  const auto d = xa_cmod_xcmdbg(cmod);
  if (al_truthy(ev_p) || (!al_is_vec(d)) || al_is_null(dm) || (!al_is_pair(ir))) {
    return al_cons(ir, xa_dws_x64_reset(cmod));
  } else {
    const auto fl = al_if(al_is_str(fn_lbl), [&]() { return fn_lbl; }, [&]() { return al_format_sexp(fn_lbl); });
    const auto lattr = xa_air_v_get_attr(xa_air_fn_attrs(air_l_fn), "dbg-locals");
    const auto ubm = al_if(al_is_null(lattr), [&]() { return nullptr; }, [&]() { return xa_dws_unbox_scan(air_l_fn); });
    const auto lr = [&]() -> AlVal {
      if (al_is_null(lattr)) {
        return al_cons(nullptr, nullptr);
      } else {
        return xa_dws_resolve_locals(
          al_tail(lattr),
          loc_map,
          vmap,
          fr,
          xa_air_fn_valtbl(air_l_fn),
          ubm,
          true,
          skip_cs_p,
          skip_raw_p,
          int64_t{0},
          nullptr,
          AlMap{}
        );
      }
    }();
    const auto rlocs = al_head(lr);
    const auto vm = al_tail(lr);
    const auto mr = xa_dws_match_ir_ex(al_tail(ir), dm, vm, true, int64_t{0}, nullptr, AlMap{});
    const auto ld = xa_dws_recover_fused(
      al_nth(int64_t{0}, mr),
      al_nth(int64_t{2}, mr),
      vm,
      al_nth(int64_t{1}, mr),
      rlocs,
      true
    );
    const auto sv_m = al_if(al_is_null(vm), [&]() { return nullptr; }, [&]() { return xa_dws_seq_vars(al_map_keys(vm), vm, ld, AlMap{}); });
    const auto inl0 = al_if((al_len(d) > int64_t{3}), [&]() { return al_at_c<3>(d); }, [&]() { return std::vector<AlVal>{int64_t{1}, AlMap{}, AlMap{}}; });
    const auto er = xa_dws_emit_labels(
      al_nth(int64_t{0}, mr),
      fl,
      nullptr,
      int64_t{0},
      int64_t{0},
      sv_m,
      inl0,
      true,
      nullptr,
      nullptr
    );
    const auto flm0 = al_if((al_len(d) > int64_t{4}), [&]() { return al_at_c<4>(d); }, [&]() { return AlMap{}; });
    const auto flm1 = al_if(al_is_null(rlocs), [&]() { return flm0; }, [&]() { return al_put(flm0, fl, rlocs); });
    const auto cmod1 = xa_cmod_upd(
      cmod,
      al_sym(":dbg"),
      std::vector<AlVal>{al_at_c<0>(d), al_at_c<1>(d), nullptr, al_tail(er), flm1}
    );
    return al_cons(al_cons(al_head(ir), al_head(er)), cmod1);
  }
}

/// True for a `-g` statement or marker label instruction.
[[nodiscard]] AlVal xa_dws_dbg_label_p(auto ins) {
  return al_and(
    al_is_pair(ins),
    [&]() -> AlVal {
      return al_and(
        al_eq(al_head(ins), int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(ins)),
            [&]() -> AlVal {
              return al_and(
                al_is_str(al_head(al_tail(ins))),
                [&]() -> AlVal {
                  return xa_dw_prefix_p(al_head(al_tail(ins)), "xdbg_");
                }
              );
            }
          );
        }
      );
    }
  );
}

/// True when function IR `insts` carries `-g` statement labels (the marker label right after its entry label, which
/// may follow an entry align16/align32).
[[nodiscard]] AlVal xa_dws_ir_marked_p(auto insts) {
  if (al_is_pair(insts) &&
    al_is_pair(al_head(insts)) &&
    (al_equal(al_head(insts), sexp(int64_t{51})) ||
      al_equal(al_head(insts), sexp(int64_t{191})))) {
    return xa_dws_ir_marked_p(al_tail(insts));
  } else {
    return al_and(
      al_is_pair(insts),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(al_tail(insts)),
          [&]() -> AlVal {
            return xa_dws_dbg_label_p(al_head(al_tail(insts)));
          }
        );
      }
    );
  }
}

/// True when the first non-`xdbg_*` item in `xs` is label `(0 lbl)`.
[[nodiscard]] AlVal xa_dws_next_is_lbl_p(auto xs, auto lbl) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xa_dws_dbg_label_p(al_head(xs)))) {
    return xa_dws_next_is_lbl_p(al_tail(xs), lbl);
  } else {
    return (al_is_pair(al_head(xs)) &&
      al_eq(al_head(al_head(xs)), int64_t{0}) &&
      al_is_pair(al_tail(al_head(xs))) &&
      al_equal(al_head(al_tail(al_head(xs))), lbl));
  }
}

/// True when `ins` is a fallthrough jump `(7|8 L)` targeting the immediately following label `(0 L)`,
/// which `xa-peephole` / `xa-peephole-o2` elides so `-g` labels must anchor to the post-label instruction instead.
[[nodiscard]] AlVal xa_dws_fall_jmp_p(auto ins, auto rest) {
  return al_and(
    al_is_pair(ins),
    [&]() -> AlVal {
      return al_and(
        (al_eq(al_head(ins), int64_t{7}) || al_eq(al_head(ins), int64_t{8})),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(ins)),
            [&]() -> AlVal {
              return xa_dws_next_is_lbl_p(rest, al_head(al_tail(ins)));
            }
          );
        }
      );
    }
  );
}

/// Remove the statement labels of `xs`: `(stripped . anchors)`, anchors mapping instruction content to the
/// `(object . labels)` entries (program order) of the instructions they preceded.
[[nodiscard]] AlVal xa_dws_split(auto xs, auto pend, auto acc, auto m) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(acc), m);
  } else if (al_truthy(xa_dws_dbg_label_p(al_head(xs)))) {
    return xa_dws_split(al_tail(xs), al_cons(al_head(xs), pend), acc, m);
  } else if (al_is_null(pend) ||
    (!al_is_pair(al_head(xs))) ||
    al_eq(al_head(al_head(xs)), int64_t{0}) ||
    al_truthy(xa_dws_fall_jmp_p(al_head(xs), al_tail(xs)))) {
    return xa_dws_split(al_tail(xs), pend, al_cons(al_head(xs), acc), m);
  } else {
    const auto ins = al_head(xs);
    return xa_dws_split(
      al_tail(xs),
      nullptr,
      al_cons(ins, acc),
      al_put(m, ins, al_append(al_get(m, ins), al_list(al_cons(ins, al_reverse(pend)))))
    );
  }
}

/// Put the anchored labels of `m` back before their instruction objects in the peephole output `xs`.
[[nodiscard]] AlVal xa_dws_merge(auto xs, auto m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    if ((!al_is_pair(ins)) || al_eq(al_head(ins), int64_t{0})) {
      return xa_dws_merge(al_tail(xs), m, al_cons(ins, acc));
    } else {
      const auto hit = xa_dws_take_eq(al_get(m, ins), ins, nullptr);
      if (al_is_null(hit)) {
        return xa_dws_merge(al_tail(xs), m, al_cons(ins, acc));
      } else {
        return xa_dws_merge(
          al_tail(xs),
          al_put(m, ins, al_tail(hit)),
          al_cons(ins, xa_rev_prepend(al_head(hit), acc))
        );
      }
    }
  }
}

/// Split leading `(51)`/`(191)` alignment ops off `insts`, returning `(rev-lead . rest)`.
[[nodiscard]] AlVal xa_dws_split_align_prefix(auto insts, auto acc) {
  if (al_is_pair(insts) &&
    al_is_pair(al_head(insts)) &&
    (al_equal(al_head(insts), sexp(int64_t{51})) ||
      al_equal(al_head(insts), sexp(int64_t{191})))) {
    return xa_dws_split_align_prefix(al_tail(insts), al_cons(al_head(insts), acc));
  } else {
    return al_cons(acc, insts);
  }
}

/// The `-O2` (`o2` true) or `-O1` production peephole of marked IR `insts`, statement labels kept in place.
[[nodiscard]] AlVal xa_dws_peep(auto insts, auto o2) {
  const auto ap = xa_dws_split_align_prefix(insts, nullptr);
  const auto lead = al_head(ap);
  const auto body = al_tail(ap);
  const auto sp = xa_dws_split(al_tail(al_tail(body)), nullptr, nullptr, AlMap{});
  const auto plain = al_cons(al_head(body), al_head(sp));
  const auto res = al_if(al_truthy(o2), [&]() { return xa_peephole_o2(plain); }, [&]() { return xa_peephole(plain); });
  const auto out = al_if(al_is_pair(res), [&]() { return al_cons(al_head(res), al_cons(al_head(al_tail(body)), xa_dws_merge(al_tail(res), al_tail(sp), nullptr))); }, [&]() { return res; });
  return xa_rev_prepend(lead, out);
}

/// Checkpoint at the end of an AArch64 block's separately lowered instructions: the first instruction fused into the
/// terminator when present, else the terminator's own position.
[[nodiscard]] AlVal xa_dws_a64_ckpt_end(auto insts, auto n, auto term, auto st) {
  const auto d = xa_cmod_xcmdbg(al_nth(int64_t{2}, st));
  if (!al_is_vec(d)) {
    return st;
  } else {
    const auto in_b = (n < xa_air_v_ninsts(insts));
    const auto ins = al_if(al_truthy(in_b), [&]() { return xa_air_v_inst_at(insts, n); }, [&]() { return nullptr; });
    const auto src = [&]() -> AlVal {
      if (al_truthy(in_b) && (!al_is_null(xa_air_inst_src(ins)))) {
        return xa_air_inst_src(ins);
      } else if ((!al_is_null(term)) && (!al_is_null(xa_air_term_src(term)))) {
        return xa_air_term_src(term);
      } else {
        return nullptr;
      }
    }();
    const auto dns = al_if(al_truthy(in_b), [&]() { return xa_dws_dst_names(xa_air_inst_dsts(ins), nullptr); }, [&]() { return nullptr; });
    if (al_is_null(src) && al_is_null(dns)) {
      return st;
    } else {
      return al_list(
        al_nth(int64_t{0}, st),
        al_nth(int64_t{1}, st),
        xa_cmod_upd(
          al_nth(int64_t{2}, st),
          al_sym(":dbg"),
          xa_dws_dbg_with_ckpts(
            d,
            al_cons(al_list(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st), src, dns), al_at_c<2>(d))
          )
        )
      );
    }
  }
}

/// Store the freshly lowered AArch64 instruction -> position map `dm` in slot 2 of `cmod`'s `:dbg` vector so the
/// post-peephole pass can attach `xdbg_*` labels without changing `xa-be-a64-emit-fn-body-ex`'s return shape.
[[nodiscard]] AlVal xa_dws_a64_save_map(auto cmod, auto dm) {
  const auto d = xa_cmod_xcmdbg(cmod);
  if (!al_is_vec(d)) {
    return cmod;
  } else {
    return xa_cmod_upd(cmod, al_sym(":dbg"), xa_dws_dbg_with_ckpts(d, dm));
  }
}

/// True for an AArch64 IR entry that is a label, alignment directive or inline data word rather than an instruction.
[[nodiscard]] AlVal xa_dws_a64_non_ins_p(auto ins) {
  return al_or(
    (!al_is_pair(ins)),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto op = al_head(ins);
        return (al_eq(op, al_sym("lbl")) ||
          al_eq(op, al_sym("align8")) ||
          al_eq(op, al_sym("align16")) ||
          al_eq(op, al_sym("align32")) ||
          al_eq(op, al_sym("zeros")) ||
          al_eq(op, al_sym("u64")) ||
          al_eq(op, al_sym("u64-lbl")) ||
          al_eq(op, al_sym("bytes")) ||
          al_eq(op, al_sym("air-mark")));
      }();
    }
  );
}

/// Parse `xdbg_<fn>_<k>_<src>` or `xdbg_<fn>_<k>_<src>_i<id>`: `#(k src inl-id)`, or nil for any other label.
[[nodiscard]] AlVal xa_dws_parse_label(auto l) {
  if ((!(al_is_str(l) && al_truthy(xa_dw_prefix_p(l, "xdbg_")))) ||
    al_truthy(xa_dw_prefix_p(l, "xdbg_vs_"))) {
    return nullptr;
  } else {
    const auto u2 = xa_dws_last_us(l, al_fx_sub(al_len(l), int64_t{1}));
    const auto has_i = ((u2 > int64_t{5}) &&
      (al_fx_add(u2, int64_t{2}) < al_len(l)) &&
      (al_at(l, al_fx_add(u2, int64_t{1})) == int64_t{105}));
    const auto inl_id = al_if(al_truthy(has_i), [&]() { return xa_dw_digits(l, al_fx_add(u2, int64_t{2})); }, [&]() { return int64_t{0}; });
    const auto end_s = al_if(al_truthy(has_i), [&]() { return u2; }, [&]() { return al_len(l); });
    const auto us = al_if(al_truthy(has_i), [&]() { return xa_dws_last_us(l, al_fx_sub(u2, int64_t{1})); }, [&]() { return u2; });
    const auto uk = al_if((us > int64_t{0}), [&]() { return xa_dws_last_us(l, al_fx_sub(us, int64_t{1})); }, [&]() { return int64_t{-1}; });
    if (al_is_null(inl_id) || (uk < int64_t{5})) {
      return nullptr;
    } else {
      const auto k = xa_dw_digits(al_sub(l, al_fx_add(uk, int64_t{1}), us), int64_t{0});
      const auto src = xa_dw_digits(al_sub(l, al_fx_add(us, int64_t{1}), end_s), int64_t{0});
      if (al_is_null(k) || al_is_null(src)) {
        return nullptr;
      } else {
        return std::vector<AlVal>{k, src, inl_id};
      }
    }
  }
}

/// Parse `xdbg_vs_<fn>_<idx>`: `(fn . idx)`, or nil for any other label.
[[nodiscard]] AlVal xa_dws_parse_vs_label(auto l) {
  if (!(al_is_str(l) && al_truthy(xa_dw_prefix_p(l, "xdbg_vs_")))) {
    return nullptr;
  } else {
    const auto u = xa_dws_last_us(l, al_fx_sub(al_len(l), int64_t{1}));
    if (u <= int64_t{8}) {
      return nullptr;
    } else {
      const auto idx = xa_dw_digits(l, al_fx_add(u, int64_t{1}));
      if (al_is_null(idx)) {
        return nullptr;
      } else {
        return al_cons(al_sub(l, int64_t{8}, u), idx);
      }
    }
  }
}

/// Index of the last `_` at or before `i`, or -1.
[[nodiscard]] AlVal xa_dws_last_us(auto s, auto i) {
  if (i < int64_t{0}) {
    return int64_t{-1};
  } else if (al_at(s, i) == int64_t{95}) {
    return i;
  } else {
    return xa_dws_last_us(s, al_fx_sub(i, int64_t{1}));
  }
}

/// Address -> `#(k src inl-id)` map of the `xdbg_*` statement labels of `lbls` in `[lo, hi)`; at one address the
/// label with the larger k (the later one, which the following bytes belong to) wins.
[[nodiscard]] AlVal xa_dws_label_map(auto lbls, auto tbl, auto lo, auto hi, auto m) {
  if (al_is_null(lbls)) {
    return m;
  } else {
    const auto l = al_head(lbls);
    const auto ks = xa_dws_parse_label(l);
    const auto a = al_if(al_is_null(ks), [&]() { return nullptr; }, [&]() { return xa_dw_lbl_addr(al_get(tbl, l)); });
    const auto old = al_if(al_is_int(a), [&]() { return al_get(m, a); }, [&]() { return nullptr; });
    return xa_dws_label_map(
      al_tail(lbls),
      tbl,
      lo,
      hi,
      [&]() -> AlVal {
        if (al_is_int(a) &&
          (a >= lo) &&
          (a < hi) &&
          (al_is_null(old) || (al_at_c<0>(ks) > al_at_c<0>(old)))) {
          return al_put(m, a, ks);
        } else {
          return m;
        }
      }()
    );
  }
}

/// Ascending `(addr . src)` statement rows from the final label table `tbl`, code range `[lo, hi)`.
[[nodiscard]] AlVal xa_dws_label_rows(auto tbl, auto lo, auto hi) {
  const auto m = xa_dws_label_map(al_map_keys(tbl), tbl, lo, hi, AlMap{});
  return xa_dws_rows_of(xa_dwc_isort(al_map_keys(m)), m, nullptr);
}

/// `(addr . src)` of the ascending addresses `as` from the address -> `#(k src inl-id)` map `m`.
[[nodiscard]] AlVal xa_dws_rows_of(auto as, auto m, auto acc) {
  if (al_is_null(as)) {
    return al_reverse(acc);
  } else {
    return xa_dws_rows_of(
      al_tail(as),
      m,
      al_cons(al_cons(al_head(as), al_at_c<1>(al_get(m, al_head(as)))), acc)
    );
  }
}

/// Collect `fn-lbl -> (idx -> addr)` map from `xdbg_vs_<fn>_<idx>` labels in `tbl` within `[lo, hi)`.
[[nodiscard]] AlVal xa_dws_var_starts(auto lbls, auto tbl, auto lo, auto hi, auto m) {
  if (al_is_null(lbls)) {
    return m;
  } else {
    const auto l = al_head(lbls);
    const auto vs = xa_dws_parse_vs_label(l);
    const auto a = al_if(al_is_null(vs), [&]() { return nullptr; }, [&]() { return xa_dw_lbl_addr(al_get(tbl, l)); });
    if (al_is_int(a) && (a >= lo) && (a < hi)) {
      const auto fn = al_head(vs);
      const auto sub = al_get(m, fn);
      const auto sub1 = al_put(al_if(al_is_map(sub), [&]() { return sub; }, [&]() { return AlMap{}; }), al_tail(vs), a);
      return xa_dws_var_starts(al_tail(lbls), tbl, lo, hi, al_put(m, fn, sub1));
    } else {
      return xa_dws_var_starts(al_tail(lbls), tbl, lo, hi, m);
    }
  }
}

/// Build per-function inline span trees from `tbl` and `id->chain` (`inl-map`): returns `fn-start-addr -> tree-list`.
/// Each tree node is `#(callee call-file call-line low-pc high-pc children)`.
[[nodiscard]] AlVal xa_dws_inline_spans(auto tbl, auto inl_map, auto ufs, auto lo, auto hi) {
  if (al_is_null(inl_map) || (al_len(inl_map) == int64_t{0})) {
    return AlMap{};
  } else {
    const auto m = xa_dws_label_map(al_map_keys(tbl), tbl, lo, hi, AlMap{});
    const auto as = xa_dwc_isort(al_map_keys(m));
    return xa_dws_inl_fns(ufs, as, m, inl_map, AlMap{});
  }
}

/// Build inline span trees for each user function record `fs`, advancing through ascending label addresses `as`.
[[nodiscard]] AlVal xa_dws_inl_fns(auto fs, auto as, auto m, auto inl_map, auto acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    const auto f = al_head(fs);
    const auto flo = al_at_c<0>(f);
    const auto fhi = al_at_c<1>(f);
    const auto as1 = xa_dws_skip_below(as, flo);
    const auto segs = xa_dws_fn_inl_segs(as1, fhi, m, inl_map, nullptr);
    const auto tree = xa_dws_inl_build_level(segs, int64_t{0}, nullptr);
    return xa_dws_inl_fns(
      al_tail(fs),
      as1,
      m,
      inl_map,
      al_if(al_is_null(tree), [&]() { return acc; }, [&]() { return al_put(acc, flo, tree); })
    );
  }
}

/// Skip addresses strictly below `lo`.
[[nodiscard]] AlVal xa_dws_skip_below(auto as, auto lo) {
  if (al_is_pair(as) && (al_head(as) < lo)) {
    return xa_dws_skip_below(al_tail(as), lo);
  } else {
    return as;
  }
}

/// Collect `(seg-lo seg-hi chain)` segments inside one function `[flo, fhi)` from ascending label addresses `as`.
[[nodiscard]] AlVal xa_dws_fn_inl_segs(auto as, auto fhi, auto m, auto inl_map, auto acc) {
  if (al_is_null(as) || (al_head(as) >= fhi)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(as);
    const auto nxt = al_if((al_is_pair(al_tail(as)) && (al_head(al_tail(as)) < fhi)), [&]() { return al_head(al_tail(as)); }, [&]() { return fhi; });
    const auto id = al_at_c<2>(al_get(m, a));
    const auto ch = al_if((id > int64_t{0}), [&]() { return al_get(inl_map, id); }, [&]() { return nullptr; });
    return xa_dws_fn_inl_segs(
      al_tail(as),
      fhi,
      m,
      inl_map,
      al_if((a < nxt), [&]() { return al_cons(std::vector<AlVal>{a, nxt, ch}, acc); }, [&]() { return acc; })
    );
  }
}

/// Build nested inline children at `depth` (capped at depth 8 so nesting always terminates cleanly).
[[nodiscard]] AlVal xa_dws_inl_build_kids(auto gsegs, auto depth) {
  if (depth >= int64_t{8}) {
    return nullptr;
  } else {
    return xa_dws_inl_build_level(gsegs, depth, nullptr);
  }
}

/// Group contiguous segments at inline depth `depth` into `#(callee call-file call-line lo hi children)` nodes.
[[nodiscard]] AlVal xa_dws_inl_build_level(auto segs, auto depth, auto acc) {
  if (al_is_null(segs)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(segs);
    const auto ch = al_at_c<2>(s);
    const auto frame = xa_dws_nth_or_nil(ch, depth);
    if (al_is_null(frame)) {
      return xa_dws_inl_build_level(al_tail(segs), depth, acc);
    } else {
      const auto grp = xa_dws_take_same_frame(segs, depth, frame, nullptr);
      const auto gsegs = al_head(grp);
      const auto rest = al_tail(grp);
      const auto glo = al_at_c<0>(al_head(gsegs));
      const auto ghi = al_at_c<1>(xa_dw_last(gsegs));
      const auto kids = xa_dws_inl_build_kids(gsegs, al_fx_add(depth, int64_t{1}));
      const auto cpos = al_nth(int64_t{1}, frame);
      return xa_dws_inl_build_level(
        rest,
        depth,
        [&]() -> AlVal {
          if (glo < ghi) {
            return al_cons(std::vector<AlVal>{
              al_head(frame),
              xa_dws_src_file(cpos),
              xa_dws_src_line(cpos),
              glo,
              ghi,
              kids,
            }, acc);
          } else {
            return acc;
          }
        }()
      );
    }
  }
}

/// Element `n` of list `xs`, or nil if out of range.
[[nodiscard]] AlVal xa_dws_nth_or_nil(auto xs, auto n) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (n == int64_t{0}) {
    return al_head(xs);
  } else {
    return xa_dws_nth_or_nil(al_tail(xs), al_fx_sub(n, int64_t{1}));
  }
}

/// Take leading contiguous segments in `segs` whose frame at `depth` equals `frame`: `(taken . remaining)`.
[[nodiscard]] AlVal xa_dws_take_same_frame(auto segs, auto depth, auto frame, auto acc) {
  if (al_is_null(segs)) {
    return al_cons(al_reverse(acc), nullptr);
  } else {
    const auto s = al_head(segs);
    if (al_equal(xa_dws_nth_or_nil(al_at_c<2>(s), depth), frame) &&
      (al_is_null(acc) || (al_at_c<1>(al_head(acc)) == al_at_c<0>(s)))) {
      return xa_dws_take_same_frame(al_tail(segs), depth, frame, al_cons(s, acc));
    } else {
      return al_cons(al_reverse(acc), segs);
    }
  }
}

