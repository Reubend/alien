// [Alien pure view (cpp) | 60 fns, 0 structs | 46 effectful]
// effects: sys-exec=30, io=3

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
template <typename M, typename K, typename D> inline auto al_map_get_or(const M& m, const K& k, const D& d) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    auto it = m.find(static_cast<typename DM::key_type>(k));
    return it != m.end() ? it->second : static_cast<typename DM::mapped_type>(d);
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_get_or(*mp, k, d);
    return AlVal(d);
  } else { (void)m; (void)k; return AlVal(d); }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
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
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline int64_t al_sys_unlink(const std::string&) { return 0; }

/// Read all compiler module files in order, inserting newline separators and verifying each exists.
// effects: (!fs-ro !try)
[[nodiscard]] XacResult<AlVal> xac_read_modules_loop(std::string dir, XacStrlist mods, bool first, XacStrlist acc_rev) {
  if (al_is_null(mods)) {
    return al_cons(true, al_reverse(acc_rev));
  } else {
    const auto mfile = al_head(mods);
    const auto mpath = xac_path_join(dir, mfile);
    if (!al_truthy(xac_regular_file_p(mpath))) {
      return al_cons(nullptr, al_cat("missing compiler module: ", mpath));
    } else {
      const auto txt = al_read_file(mpath);
      const auto acc1 = al_if(first, [&]() { return acc_rev; }, [&]() { return al_cons("\n", acc_rev); });
      const auto acc2 = al_cons(txt, acc1);
      const auto rem = al_tail(mods);
      if (al_is_null(rem)) {
        const auto n = al_len(txt);
        const auto acc3 = al_if(((n > int64_t{0}) && (al_at(txt, int64_t{-1}) == int64_t{10})), [&]() { return acc2; }, [&]() { return al_cons("\n", acc2); });
        return al_cons(true, al_reverse(acc3));
      } else {
        return xac_read_modules_loop(dir, rem, false, acc2);
      }
    }
  }
}

/// Concatenate modular compiler sources and atomically publish xa_compiler_all.aln via temp-file rename.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_do_assemble(std::string dir, XacOpts opts, bool emit_ok, int64_t t0) {
  return xac_let_ok_with(
    e(xac_err_opts(opts, "assemble", e, int64_t{1}, t0)),
    (parts(xac_read_modules_loop(dir, xac_compiler_modules(), true, nullptr)))(),
    [&]() -> AlVal {
      const auto prog = al_bytes_concat(parts);
      const auto out_path = xac_path_join(dir, "xa_compiler_all.aln");
      const auto script = al_cat("set -eu; PATH=/usr/bin:/bin; ", xac_sh_portable_fns(), "t=$(mktemp -- \"$1/.xa_compiler_all.XXXXXXXX\"); ", "trap 'rm -f -- \"$t\"' EXIT; cat > \"$t\"; chmod -- 644 \"$t\"; ", "mv_t \"$t\" \"$2\"");
      const auto run = al_sys_exec(al_list("/bin/sh", "-c", script, "_", dir, out_path), prog);
      if (!(al_head(run) == int64_t{0})) {
        return xac_err_opts(
          opts,
          "assemble",
          "failed to publish assembled compiler source",
          int64_t{1},
          t0
        );
      } else {
        if (emit_ok) {
          const auto t1 = al_sys_time_ns();
          const auto ms = xac_format_ms((t1 - t0));
          if (al_truthy(al_get(opts, "json"))) {
            (void)(al_print(al_bytes_concat(al_list(
              "{\"ok\":true,\"stage\":\"assemble\",\"out\":",
              xac_json_str(out_path),
              ",\"bytes\":",
              al_str(al_len(prog)),
              ",\"ms\":",
              ms,
              "}"
            ))));
          } else {
            (void)(al_print(al_cat("Assembled ", al_str(al_len(xac_compiler_modules())), " modules -> ", out_path, " (", al_str(al_len(prog)), " B) in ", ms, " ms")));
          }
        }
        return int64_t{0};
      }
    }()
  );
}

/// Resolve and ownership/mode-verify (0700, non-symlink) the background compile daemon directory.
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<std::string> xac_resolve_daemon_dir(XacOpts opts, bool create_p) {
  const auto d = al_get(opts, "daemon-dir");
  const auto xdg = al_if(al_is_null(d), [&]() { return xac_getenv("XDG_RUNTIME_DIR"); }, [&]() { return nullptr; });
  const auto xdg_ne = ((!al_is_null(xdg)) && (al_len(xdg) > int64_t{0}));
  if ((!al_is_null(d)) && ((al_len(d) == int64_t{0}) || al_truthy(xac_has_bad_path_ctrl_p(d)))) {
    return al_cons(nullptr, "invalid --daemon-dir path");
  } else if ((!al_is_null(d)) && (!al_is_null(xac_path_symlink_hit(d)))) {
    return al_cons(nullptr, al_cat("Security error: refusing symlinked --daemon-dir path: ", xac_path_symlink_hit(d)));
  } else if (al_truthy(xdg_ne) && al_truthy(xac_has_bad_path_ctrl_p(xdg))) {
    return al_cons(nullptr, "invalid XDG_RUNTIME_DIR path");
  } else if (al_truthy(xdg_ne) && (!al_is_null(xac_path_symlink_hit(xdg)))) {
    return al_cons(nullptr, al_cat("Security error: refusing symlinked daemon runtime directory: ", xac_path_symlink_hit(xdg)));
  } else {
    const auto sh_pfx = al_cat(xac_sh_portable_fns(), "chk_pfx() { p=\"$1\"; ", "while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; ", "case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; ", "cur=\"/\"; p=\"${p#/}\"; ", "while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; ", "case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; ", "if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; ", "if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; ", "while [ \"${#d}\" -gt 1 ]; do case \"$d\" in */) d=\"${d%/}\";; *) break;; esac; done; ", "chk_pfx \"$d\" || exit 1; ");
    const auto sh_def = "PATH=/usr/bin:/bin; d=\"${XDG_RUNTIME_DIR:-/tmp}/alien_daemon_$(id -u)\"";
    const auto sh_chk = al_if(create_p, [&]() { return al_cat(sh_pfx, "if [ -e \"$d\" ] || [ -L \"$d\" ]; then [ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 1; me=$(id -u); ow=$(st '%u' -- \"$d\" 2>/dev/null) || exit 1; [ \"$ow\" = \"$me\" ] || exit 1; else (umask 077 && mkdir -p -- \"$d\") || exit 1; chk_pfx \"$d\" || exit 1; [ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 1; fi; cm_d 0700 \"$d\" || exit 1; [ \"$(st '%u:%a' -- \"$d\" 2>/dev/null)\" = \"$(id -u):700\" ] || exit 1; printf %s \"$d\""); }, [&]() { return al_cat(sh_pfx, "if [ -e \"$d\" ] || [ -L \"$d\" ]; then [ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 1; me=$(id -u); [ \"$(st '%u:%a' -- \"$d\" 2>/dev/null)\" = \"$me:700\" ] || exit 1; fi; printf %s \"$d\""); });
    const auto ex = [&]() -> AlVal {
      if (al_is_null(d)) {
        return al_sys_exec(al_list("/bin/sh", "-c", al_cat(sh_def, "; ", sh_chk)), "");
      } else {
        return al_sys_exec(al_list(
          "/bin/sh",
          "-c",
          al_cat("PATH=/usr/bin:/bin; d=\"$1\"; [ -n \"$d\" ] || exit 1; ", sh_chk),
          "_",
          d
        ), "");
      }
    }();
    const auto rc = al_nth(int64_t{0}, ex);
    const auto out = al_nth(int64_t{1}, ex);
    if ((rc == int64_t{0}) && (al_len(out) > int64_t{0})) {
      const auto cwd = al_if(al_truthy(xac_abs_path_p(out)), [&]() { return nullptr; }, [&]() { return xac_current_dir(); });
      if (al_truthy(xac_abs_path_p(out)) || al_truthy(cwd)) {
        return al_cons(true, xac_caller_path(cwd, out));
      } else {
        return al_cons(nullptr, "could not resolve daemon directory");
      }
    } else {
      return al_cons(nullptr, "untrusted or inaccessible daemon directory");
    }
  }
}

/// Classify the daemon AF_UNIX socket path as ok, missing, or untrusted based on owner and non-symlink checks.
// effects: !exec
[[nodiscard]] std::string xac_check_daemon_sock(std::string ddir, std::string sock) {
  const auto sh_cmd = al_cat("PATH=/usr/bin:/bin; ", xac_sh_portable_fns(), "if [ -e \"$2\" ] || [ -L \"$2\" ]; then [ -d \"$1\" ] && [ ! -L \"$1\" ] && [ -S \"$2\" ] && [ ! -L \"$2\" ] || exit 2; me=$(id -u); owners=$(st '%u' -- \"$1\" \"$2\" 2>/dev/null) || exit 2; [ \"$owners\" = \"$me\n$me\" ] || exit 2; exit 0; fi; exit 1");
  const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd, "_", ddir, sock), "");
  const auto rc = al_nth(int64_t{0}, ex);
  if (rc == int64_t{0}) {
    return "ok";
  } else if (rc == int64_t{1}) {
    return "missing";
  } else {
    return "untrusted";
  }
}

/// Resolve the client endpoint without a shell, keeping the managed start/stop path separate.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<std::string> xac_daemon_client_dir(XacOpts opts, std::string uid) {
  const auto explicit_ = al_get(opts, "daemon-dir");
  const auto xdg = al_if(al_truthy(explicit_), [&]() { return nullptr; }, [&]() { return xac_getenv("XDG_RUNTIME_DIR"); });
  const auto runtime = al_if((al_truthy(xdg) && (al_len(xdg) > int64_t{0})), [&]() { return xdg; }, [&]() { return nullptr; });
  const auto raw = al_or(
    explicit_,
    [&]() -> AlVal {
      return xac_path_join(
        al_or(runtime, [&]() -> AlVal { return "/tmp"; }),
        al_cat("alien_daemon_", uid)
      );
    }
  );
  if (al_truthy(explicit_) &&
    ((al_len(explicit_) == int64_t{0}) || al_truthy(xac_has_bad_path_ctrl_p(explicit_)))) {
    return al_cons(nullptr, "invalid --daemon-dir path");
  } else if (al_truthy(runtime) && al_truthy(xac_has_bad_path_ctrl_p(runtime))) {
    return al_cons(nullptr, "invalid XDG_RUNTIME_DIR path");
  } else {
    const auto xdg_link = al_if(al_truthy(runtime), [&]() { return xac_path_symlink_hit(runtime); }, [&]() { return nullptr; });
    const auto link = al_if(al_truthy(xdg_link), [&]() { return nullptr; }, [&]() { return xac_path_symlink_hit(raw); });
    const auto cwd = al_if(al_truthy(xac_abs_path_p(raw)), [&]() { return nullptr; }, [&]() { return xac_current_dir(); });
    if (al_truthy(xdg_link)) {
      return al_cons(nullptr, al_cat("Security error: refusing symlinked daemon runtime directory: ", xdg_link));
    } else if (al_truthy(link)) {
      return al_cons(nullptr, al_if(al_truthy(explicit_), [&]() { return al_cat("Security error: refusing symlinked --daemon-dir path: ", link); }, [&]() { return "untrusted or inaccessible daemon directory"; }));
    } else if (al_truthy(cwd) || al_truthy(xac_abs_path_p(raw))) {
      return al_cons(true, xac_caller_path(cwd, xac_strip_trailing_slashes(raw)));
    } else {
      return al_cons(nullptr, "could not resolve daemon directory");
    }
  }
}

/// Fetch ownership, socket mode and the compiler identity in one no-follow stat batch.
/// sys-lstat lacks uid/dev/ino; canonicalize only the compiler, never the endpoint entries.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<AlVal> xac_daemon_client_endpoint(XacOpts opts, AlVal compiler) {
  const auto uid = al_or(
    xac_proc_euid(),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto r = al_sys_exec(al_list("/usr/bin/id", "-u"), "");
        if (al_head(r) == int64_t{0}) {
          return xac_trim(al_head(al_tail(r)));
        } else {
          return nullptr;
        }
      }();
    }
  );
  const auto comp = al_if(al_truthy(compiler), [&]() { return xac_realpath(compiler); }, [&]() { return nullptr; });
  if (al_is_null(uid) || (al_truthy(compiler) && al_is_null(comp))) {
    return al_cons(nullptr, "could not determine daemon client identity");
  } else {
    return xac_let_ok(
      (dir(xac_daemon_client_dir(opts, uid)))(),
      [&]() -> AlVal {
        const auto sock = xac_path_join(dir, "alien.sock");
        const auto paths = al_if(al_truthy(comp), [&]() { return al_list(dir, sock, comp); }, [&]() { return al_list(dir, sock); });
        const auto res = al_sys_exec(al_append(al_list("/usr/bin/stat", "-c", "%u:%f:%d:%i:%s:%Y", "--"), paths), "");
        const auto out = al_head(al_tail(res));
        const auto nl1 = al_bytes_find_byte(out, int64_t{0}, int64_t{10});
        const auto nl2 = ((nl1 < int64_t{0}) ? int64_t{-1} : al_bytes_find_byte(out, al_fx_add(nl1, int64_t{1}), int64_t{10}));
        if ((nl1 < int64_t{0}) || (!(al_string_eq_at(out, int64_t{0}, al_cat(uid, ":41c0:"))))) {
          return al_cons(nullptr, (al_is_null(xac_try_lstat(dir)) ? "daemon not running" : "untrusted or inaccessible daemon directory"));
        } else if ((nl2 < int64_t{0}) ||
          (!(al_string_eq_at(out, al_fx_add(nl1, int64_t{1}), al_cat(uid, ":c180:"))))) {
          return al_cons(nullptr, (al_is_null(xac_try_lstat(sock)) ? "daemon not running" : "untrusted daemon socket ownership or symlink"));
        } else if (!(al_head(res) == int64_t{0})) {
          return al_cons(nullptr, "could not fingerprint compiler");
        } else if (al_is_null(comp)) {
          return al_cons(true, al_cons(sock, nullptr));
        } else {
          const auto owner_end = al_bytes_find_byte(out, al_fx_add(nl2, int64_t{1}), int64_t{58});
          const auto mode_end = ((owner_end < int64_t{0}) ? int64_t{-1} : al_bytes_find_byte(out, al_fx_add(owner_end, int64_t{1}), int64_t{58}));
          const auto end = al_fx_sub(al_len(out), int64_t{1});
          if ((owner_end >= int64_t{0}) &&
            (mode_end >= int64_t{0}) &&
            (al_fx_add(mode_end, int64_t{1}) < end) &&
            (al_at(out, end) == int64_t{10})) {
            return al_cons(true, al_cons(sock, al_sub(out, al_fx_add(mode_end, int64_t{1}), end)));
          } else {
            return al_cons(nullptr, "could not fingerprint compiler");
          }
        }
      }()
    );
  }
}

/// Read a numeric daemon PID only from a regular, non-symlink, user-owned pidfile.
// effects: !exec
[[nodiscard]] std::string xac_read_trusted_pid(std::string pidfile) {
  const auto sh_cmd = al_cat("PATH=/usr/bin:/bin; ", xac_sh_portable_fns(), "[ -f \"$1\" ] && [ ! -L \"$1\" ] && [ \"$(st '%u' \"$1\" 2>/dev/null)\" = \"$(id -u)\" ] && cat \"$1\"");
  const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd, "_", pidfile), "");
  const auto rc = al_nth(int64_t{0}, ex);
  const auto raw = xac_trim(al_nth(int64_t{1}, ex));
  const auto pv = xac_parse_uint(raw);
  if ((rc == int64_t{0}) && (!al_is_null(pv))) {
    return raw;
  } else {
    return "0";
  }
}

/// Invoke the native compiler's one-shot --compile-daemon mode with optional --daemon-input batch stdin.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_do_daemon(XacOpts opts, std::string self_dir, int64_t t0) {
  return xac_let_ok_with(
    e(xac_err_opts(opts, "compile-daemon", e, int64_t{1}, t0)),
    (compiler(xac_resolve_compiler(opts, self_dir)))(),
    [&]() -> AlVal {
      const auto din_path = al_get(opts, "daemon-input");
      if ((!al_is_null(din_path)) && (!al_truthy(xac_regular_file_p(din_path)))) {
        return xac_err_opts(
          opts,
          "compile-daemon",
          al_cat("daemon input file not found: ", din_path),
          int64_t{1},
          t0
        );
      } else {
        return xac_let_ok_with(
          e(xac_err_opts(opts, "compile-daemon", e, int64_t{1}, t0)),
          (in_str(al_if(al_is_null(din_path), [&]() { return al_cons(true, ""); }, [&]() { return xac_try_read_file(din_path); })))(),
          [&]() -> AlVal {
            const auto r0 = al_list("--compile-daemon", compiler);
            const auto r1 = xac_push_opt_flag(r0, "--gc-stats", al_get(opts, "gc-stats"));
            const auto gcsz_s = al_get(opts, "gc-size");
            const auto r2 = al_if(al_truthy(xac_pos_uint_str(gcsz_s)), [&]() { return xac_push_opt_kv(r1, "--gc-size", gcsz_s); }, [&]() { return r1; });
            const auto r3 = xac_push_opt_flag(r2, "--no-typecheck", al_get(opts, "no-typecheck"));
            const auto r4 = xac_push_opt_flag(r3, "--strict-types", al_get(opts, "strict-types"));
            const auto cmd = al_reverse(r4);
            const auto ex = al_sys_exec(cmd, in_str);
            const auto rc = al_nth(int64_t{0}, ex);
            const auto out = al_nth(int64_t{1}, ex);
            const auto err = al_nth(int64_t{2}, ex);
            const auto nrc = xac_norm_rc(rc);
            if (al_truthy(al_get(opts, "json"))) {
              if (rc == int64_t{0}) {
                (void)(al_print(al_bytes_concat(al_list(
                  "{\"ok\":true,\"stage\":\"compile-daemon\",\"stdout\":",
                  xac_json_str(out),
                  ",\"stderr\":",
                  xac_json_str(err),
                  ",\"rc\":0,\"ms\":",
                  xac_format_ms((al_sys_time_ns() - t0)),
                  "}"
                ))));
                return int64_t{0};
              } else {
                return xac_emit_json_err(
                  "compile-daemon",
                  xac_pick_err_msg(out, err, "compile-daemon failed"),
                  nrc,
                  t0
                );
              }
            } else {
              (void)(xac_forward_io(out, err));
              if (al_is_null(din_path) && (rc == int64_t{0}) && (al_len(out) == int64_t{0})) {
                (void)(xac_write_stderr("Note: --compile-daemon invoked with empty stdin; pass --daemon-input <file> for batch requests.\n"));
              }
              return nrc;
            }
          }()
        );
      }
    }()
  );
}

/// Read the private pipe in chunks, avoiding one syscall per byte of RPC frame.
// local
// effects: (!io !fs-ro !try)
[[nodiscard]] AlVal xac_ux_rpc_read_request(bool pipe_p) {
  if (pipe_p) {
    const auto r = al_try([=]() -> AlVal {
      return al_read_file("/proc/self/fd/0");
    });
    if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
      const auto frame = al_at_c<1>(r);
      const auto n = al_len(frame);
      if ((n > int64_t{0}) &&
        (n <= int64_t{65536}) &&
        (al_bytes_find_byte(frame, int64_t{0}, int64_t{10}) == al_fx_sub(n, int64_t{1}))) {
        return frame;
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else {
    const auto ln = read_line();
    if (al_is_str(ln)) {
      return al_cat(ln, "\n");
    } else {
      return nullptr;
    }
  }
}

/// The watchdog covers connect, send and receive together. A full accept queue
/// can block unix-connect even before the bounded read and write operations.
// effects: (!io !fs-ro !net !try)
[[nodiscard]] int64_t xac_ux_rpc_worker(std::string sock, int64_t wait_ms, bool pipe_p) {
  const auto frame = xac_ux_rpc_read_request(pipe_p);
  const auto fd = al_if(al_truthy(frame), [&]() { return unix_connect(sock); }, [&]() { return nullptr; });
  if (al_is_null(fd)) {
    return int64_t{2};
  } else {
    const auto sent = unix_write_bounded(fd, frame, wait_ms);
    const auto reply = al_if(al_truthy(sent), [&]() { return unix_read_line_bounded(fd, int64_t{262144}, wait_ms); }, [&]() { return nullptr; });
    (void)(unix_close(fd));
    if (al_is_null(reply)) {
      return int64_t{3};
    } else {
      (void)(al_print(reply));
      return int64_t{0};
    }
  }
}

/// Keep the watchdog and the running executable, resolving its procfs path without a shell when possible.
// effects: (!fs-ro !exec)
[[nodiscard]] XacResult<std::string> xac_ux_rpc(std::string sock, std::string req_str, std::string deadline, std::string wait_ms) {
  if (al_truthy(xac_has_bad_ctrl_p(req_str)) ||
    al_truthy(xac_str_contains_p(req_str, "\n")) ||
    al_truthy(xac_str_contains_p(req_str, "\r"))) {
    return al_cons(nullptr, "unsafe control character in daemon request");
  } else if (al_len(req_str) > int64_t{65535}) {
    return al_cons(nullptr, "daemon request too large");
  } else {
    const auto self = sys_readlink("/proc/self");
    const auto ex = al_sys_exec([&]() -> AlVal {
      if (al_truthy(self) && al_truthy(xac_pos_uint_str(self))) {
        return al_list(
          "/usr/bin/timeout",
          "--kill-after=0.1s",
          deadline,
          al_cat("/proc/", self, "/exe"),
          "--internal-daemon-rpc",
          sock,
          wait_ms,
          "pipe"
        );
      } else {
        return al_list(
          "/bin/sh",
          "-c",
          "exec /usr/bin/timeout --kill-after=0.1s \"$1\" \"/proc/$PPID/exe\" --internal-daemon-rpc \"$2\" \"$3\"",
          "_",
          deadline,
          sock,
          wait_ms
        );
      }
    }(), al_cat(req_str, "\n"));
    const auto rc = al_head(ex);
    if (rc == int64_t{0}) {
      const auto out = al_head(al_tail(ex));
      return al_cons(true, al_sub(out, int64_t{0}, al_fx_sub(al_len(out), int64_t{1})));
    } else if (rc == int64_t{2}) {
      return al_cons(nullptr, "daemon not running");
    } else if ((rc == int64_t{124}) || (rc == int64_t{137})) {
      return al_cons(nullptr, "daemon RPC deadline exceeded");
    } else {
      return al_cons(nullptr, "daemon closed connection or timed out");
    }
  }
}

/// Send a short-timeout (0.5s) daemon control RPC such as (ping), (identity), or (quit).
// effects: (!fs-ro !exec)
[[nodiscard]] XacResult<std::string> xac_ux_rpc_control(std::string sock, std::string req) {
  return xac_ux_rpc(sock, req, "0.5s", "500");
}

/// Fingerprint a compiler binary via stat device/inode/size/mtime to detect stale daemons.
// effects: !exec
[[nodiscard]] AlVal xac_compiler_fingerprint(std::string compiler) {
  const auto ex = al_sys_exec(al_list("/usr/bin/stat", "-Lc", "%d:%i:%s:%Y", "--", compiler), "");
  const auto fingerprint = xac_trim(al_head(al_tail(ex)));
  if ((al_head(ex) == int64_t{0}) && (al_len(fingerprint) > int64_t{0})) {
    return fingerprint;
  } else {
    return nullptr;
  }
}

/// Compare an identity RPC reply with the selected compiler fingerprint.
[[nodiscard]] bool xac_daemon_identity_matches_p(XacResult<std::string> reply, std::string fingerprint) {
  return (al_truthy(al_head(reply)) && al_equal(al_tail(reply), al_cat("PONG ", fingerprint)));
}

/// Confirm the selected compiler fingerprint before sending a build request.
// effects: (!fs-ro !exec)
[[nodiscard]] bool xac_daemon_matches_p(std::string sock, std::string fingerprint) {
  return xac_daemon_identity_matches_p(xac_ux_rpc_control(sock, "(identity)"), fingerprint);
}

/// Poll briefly until a newly spawned compile daemon binds, listens, and reports the expected compiler identity.
// effects: (!fs-ro !exec)
[[nodiscard]] bool xac_wait_daemon_loop(std::string ddir, std::string sock, std::string fingerprint, int64_t tries) {
  const auto st = xac_check_daemon_sock(ddir, sock);
  if (al_equal(st, "ok")) {
    return (xac_daemon_matches_p(sock, fingerprint) ||
      al_truthy([&]() -> AlVal {
        (void)(al_sys_exec(al_list("/bin/sleep", "0.02"), ""));
        return xac_daemon_matches_p(sock, fingerprint);
      }()));
  } else if (al_equal(st, "untrusted") || (tries <= int64_t{0})) {
    return false;
  } else {
    (void)(al_sys_exec(al_list("/bin/sleep", "0.02"), ""));
    return xac_wait_daemon_loop(ddir, sock, fingerprint, al_fx_sub(tries, int64_t{1}));
  }
}

/// Print the --daemon-start success summary in either JSON or human-readable format.
// effects: !io
[[nodiscard]] int64_t xac_emit_daemon_start_ok(XacOpts opts, std::string pid_val, std::string sock, std::string ddir, int64_t t0) {
  const auto ms = xac_format_ms((al_sys_time_ns() - t0));
  if (al_truthy(al_get(opts, "json"))) {
    (void)(al_print(al_bytes_concat(al_list(
      "{\"ok\":true,\"stage\":\"daemon-start\",\"pid\":",
      pid_val,
      ",\"sock\":",
      xac_json_str(sock),
      ",\"dir\":",
      xac_json_str(ddir),
      ",\"ms\":",
      ms,
      "}"
    ))));
  } else {
    (void)(al_print(al_cat("Daemon started (pid=", pid_val, ", sock=", sock, ", dir=", ddir, ") in ", ms, " ms")));
  }
  return int64_t{0};
}

/// Acquire an atomic mkdir lock directory for daemon start/stop, reaping locks stale for >= 10 seconds.
// effects: !exec
[[nodiscard]] bool xac_acquire_start_lock(std::string lockdir, int64_t tries) {
  const auto ex = al_sys_exec(al_list("/bin/mkdir", lockdir), "");
  const auto rc = al_nth(int64_t{0}, ex);
  if (rc == int64_t{0}) {
    return true;
  } else if (tries <= int64_t{0}) {
    const auto sh_stale = al_cat("PATH=/usr/bin:/bin; ", xac_sh_portable_fns(), "if [ -d \"$1\" ] && [ ! -L \"$1\" ]; then mt=$(st '%Y' \"$1\" 2>/dev/null || echo 0); now=$(date +%s 2>/dev/null || echo 0); if [ \"$((now - mt))\" -ge 10 ]; then rmdir \"$1\" 2>/dev/null || true; fi; fi; mkdir \"$1\" 2>/dev/null");
    const auto ex2 = al_sys_exec(al_list("/bin/sh", "-c", sh_stale, "_", lockdir), "");
    return (al_nth(int64_t{0}, ex2) == int64_t{0});
  } else {
    (void)(al_sys_exec(al_list("/bin/sleep", "0.02"), ""));
    return xac_acquire_start_lock(lockdir, al_fx_sub(tries, int64_t{1}));
  }
}

/// Release the daemon start/stop mkdir lock directory.
// effects: !exec
[[nodiscard]] AlVal xac_release_start_lock(std::string lockdir) {
  (void)(al_sys_exec(al_list("/bin/rmdir", lockdir), ""));
  return nullptr;
}

/// Compiler entry `--daemon-start` launches: the warm AIR x86-64 compile daemon.
[[nodiscard]] std::string xac_daemon_entry() {
  return "xa-unix-daemon-serve-air";
}

/// Start the compile daemon (`xac-daemon-entry`) detached in the background, record its PID, and await identity readiness.
// effects: (!fs !exec)
[[nodiscard]] XacResult<AlVal> xac_launch_daemon(std::string ddir, std::string sock, std::string pidfile, std::string compiler, std::string fingerprint) {
  const auto sh_cmd = "\"$1\" --call \"$4\" --arg \"$2\" </dev/null >/dev/null 2>&1 & pid=$!; /bin/rm -f -- \"$3\" && printf '%s\\n' \"$pid\" > \"$3\"";
  const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd, "_", compiler, sock, pidfile, xac_daemon_entry()), "");
  if (!(al_head(ex) == int64_t{0})) {
    return al_cons(nullptr, xac_pick_err_msg(
      al_head(al_tail(ex)),
      al_nth(int64_t{2}, ex),
      "failed to launch compile daemon"
    ));
  } else if (xac_wait_daemon_loop(ddir, sock, fingerprint, int64_t{40})) {
    return al_cons(true, nullptr);
  } else {
    return al_cons(nullptr, "compile daemon failed to report its compiler identity");
  }
}

/// The start lock serializes CLI writers. Recheck the socket inode before unlinking it.
// effects: !exec
[[nodiscard]] AlVal xac_daemon_socket_id(std::string sock) {
  const auto r = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    al_cat("PATH=/usr/bin:/bin; ", xac_sh_portable_fns(), "st '%d:%i:%u:%f' -- \"$1\""),
    "_",
    sock
  ), "");
  if (al_head(r) == int64_t{0}) {
    return al_head(al_tail(r));
  } else {
    return nullptr;
  }
}

/// A failed unix-connect conflates several errors. Also require the trusted inode to have no
/// bound socket in the kernel table (including a daemon that has bound but not called listen).
// effects: !exec
[[nodiscard]] bool xac_reap_stale_daemon_sock(std::string sock, std::string socket_id) {
  const auto cmd = al_cat("set -eu; PATH=/usr/bin:/bin; ", xac_sh_portable_fns(), "[ -S \"$1\" ] && [ ! -L \"$1\" ] && [ -w \"$1\" ] || exit 1; ", "[ \"$(st '%u' -- \"$1\")\" = \"$(id -u)\" ] || exit 1; ", "paths=$(awk 'NR>1 && index($0,\"alien.sock\") && NF>=8 {for(i=0;i<7;i++) sub(/^[^[:space:]]+[[:space:]]+/,\"\"); print}' /proc/net/unix) || exit 1; ", "while IFS= read -r p; do case \"$p\" in ", "/*) if [ \"$p\" = \"$1\" ] || [ \"$p\" -ef \"$1\" ]; then exit 1; fi ;; ", "alien.sock|*/alien.sock) exit 1 ;; esac; done <<EOF\n$paths\nEOF\n", "[ \"$(st '%d:%i:%u:%f' -- \"$1\")\" = \"$2\" ] && [ ! -L \"$1\" ] && [ -S \"$1\" ] && rm -- \"$1\"");
  const auto ex = al_sys_exec(al_list("/bin/sh", "-c", cmd, "_", sock, xac_trim(socket_id)), "");
  return (al_head(ex) == int64_t{0});
}

/// Under the start lock, reuse a matching daemon or replace only a confirmed stale socket.
// effects: (!fs !exec)
[[nodiscard]] XacResult<AlVal> xac_daemon_start_locked(std::string ddir, std::string sock, std::string pidfile, std::string compiler, std::string fingerprint) {
  const auto sock_st = xac_check_daemon_sock(ddir, sock);
  if (al_equal(sock_st, "untrusted")) {
    return al_cons(nullptr, "untrusted daemon socket ownership or symlink");
  } else if (al_equal(sock_st, "missing")) {
    return xac_launch_daemon(ddir, sock, pidfile, compiler, fingerprint);
  } else {
    const auto socket_id = xac_daemon_socket_id(sock);
    const auto reply = xac_ux_rpc_control(sock, "(identity)");
    if (xac_daemon_identity_matches_p(reply, fingerprint)) {
      return al_cons(true, nullptr);
    } else if (al_is_null(al_head(reply)) &&
      al_equal(al_tail(reply), "daemon not running") &&
      al_truthy(socket_id) &&
      xac_reap_stale_daemon_sock(sock, socket_id)) {
      return xac_launch_daemon(ddir, sock, pidfile, compiler, fingerprint);
    } else {
      return al_cons(nullptr, "daemon identity mismatch or daemon unresponsive (use --daemon-stop before retrying)");
    }
  }
}

/// Handle --daemon-start: validate AF_UNIX sun_path length, acquire start lock, launch daemon, and report status.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_do_daemon_start(XacOpts opts, std::string self_dir, int64_t t0) {
  return xac_let_ok_with(
    e(xac_err_opts(opts, "daemon-start", e, int64_t{1}, t0)),
    (compiler(xac_resolve_compiler(opts, self_dir)))(ddir(xac_resolve_daemon_dir(opts, true))),
    [&]() -> AlVal {
      const auto fingerprint = xac_compiler_fingerprint(compiler);
      const auto sock = xac_path_join(ddir, "alien.sock");
      const auto pidfile = xac_path_join(ddir, "daemon.pid");
      const auto lockdir = xac_path_join(ddir, "start.lock");
      if (al_len(sock) > int64_t{107}) {
        return xac_err_opts(
          opts,
          "daemon-start",
          al_cat("daemon socket path is ", al_str(al_len(sock)), " bytes, over the 107-byte AF_UNIX sun_path limit: ", sock, " -- pass a shorter --daemon-dir or a shorter XDG_RUNTIME_DIR"),
          int64_t{1},
          t0
        );
      } else if (al_is_null(fingerprint)) {
        return xac_err_opts(opts, "daemon-start", "could not fingerprint compiler", int64_t{1}, t0);
      } else if (!(xac_acquire_start_lock(lockdir, int64_t{100}))) {
        return xac_err_opts(
          opts,
          "daemon-start",
          "timeout waiting for daemon start lock",
          int64_t{1},
          t0
        );
      } else {
        const auto res = xac_daemon_start_locked(ddir, sock, pidfile, compiler, fingerprint);
        (void)(xac_release_start_lock(lockdir));
        if (al_truthy(al_head(res))) {
          return xac_emit_daemon_start_ok(opts, xac_read_trusted_pid(pidfile), sock, ddir, t0);
        } else {
          return xac_err_opts(opts, "daemon-start", al_tail(res), int64_t{1}, t0);
        }
      }
    }()
  );
}

/// Confirm /proc/<pid>/cmdline is the managed daemon on this socket before waiting for exit or sending SIGTERM.
// effects: !exec
[[nodiscard]] bool xac_stop_managed_daemon(std::string pid_str, std::string sock) {
  const auto pid = xac_parse_uint(pid_str);
  return (al_truthy(pid) &&
    (pid > int64_t{1}) &&
    al_truthy([&]() -> AlVal {
      const auto sh_cmd = al_cat("PATH=/usr/bin:/bin; ", "is_daemon() { ALIEN_DAEMON_SOCKET=\"$2\" awk 'BEGIN {RS=\"\\0\"} ", "NR==2 {a=$0} NR==3 {b=$0} NR==4 {c=$0} NR==5 {d=$0} ", "END {exit !(NR==5 && a==\"--call\" && b==\"xa-unix-daemon-serve-air\" && c==\"--arg\" && d==ENVIRON[\"ALIEN_DAEMON_SOCKET\"])}' \"/proc/$1/cmdline\" 2>/dev/null; }; ", "wait_daemon() { i=0; while is_daemon \"$1\" \"$2\"; do ", "[ \"$i\" -lt 15 ] || return 1; sleep 0.02; i=$((i+1)); done; }; ", "is_daemon \"$1\" \"$2\" || exit 1; ", "wait_daemon \"$1\" \"$2\" || { is_daemon \"$1\" \"$2\" && kill \"$1\" 2>/dev/null; wait_daemon \"$1\" \"$2\"; }");
      const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd, "_", pid_str, sock), "");
      return (al_head(ex) == int64_t{0});
    }()));
}

/// Under the start lock, send (quit), stop any managed daemon process, and unlink pidfile and socket.
// effects: (!fs !exec)
[[nodiscard]] XacResult<AlVal> xac_daemon_stop_locked(std::string ddir, std::string sock, std::string pidfile) {
  const auto sock_st = xac_check_daemon_sock(ddir, sock);
  if (al_equal(sock_st, "untrusted")) {
    return al_cons(nullptr, "untrusted daemon socket ownership or symlink");
  } else {
    const auto pid = xac_read_trusted_pid(pidfile);
    const auto reply = al_if(al_equal(sock_st, "ok"), [&]() { return xac_ux_rpc_control(sock, "(quit)"); }, [&]() { return nullptr; });
    const auto managed_stopped = xac_stop_managed_daemon(pid, sock);
    if (al_truthy(managed_stopped) ||
      al_equal(xac_check_daemon_sock(ddir, sock), "missing") ||
      (al_truthy(reply) &&
        al_is_null(al_head(reply)) &&
        al_equal(al_tail(reply), "daemon not running"))) {
      (void)(al_sys_unlink(pidfile));
      (void)(al_sys_unlink(sock));
      return al_cons(true, nullptr);
    } else {
      return al_cons(nullptr, "daemon did not stop before the RPC deadline");
    }
  }
}

/// Handle --daemon-stop: lock the daemon directory, shut down the managed daemon cleanly, and report result.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_do_daemon_stop(XacOpts opts, int64_t t0) {
  return xac_let_ok_with(
    e(xac_err_opts(opts, "daemon-stop", e, int64_t{1}, t0)),
    (ddir(xac_resolve_daemon_dir(opts, false)))(),
    [&]() -> AlVal {
      const auto sock = xac_path_join(ddir, "alien.sock");
      const auto pidfile = xac_path_join(ddir, "daemon.pid");
      const auto lockdir = xac_path_join(ddir, "start.lock");
      const auto locked = al_and(
        xac_try_stat(ddir),
        [&]() -> AlVal {
          return xac_acquire_start_lock(lockdir, int64_t{100});
        }
      );
      const auto res = [&]() -> AlVal {
        if (al_truthy(locked)) {
          return xac_daemon_stop_locked(ddir, sock, pidfile);
        } else if (al_is_null(xac_try_stat(ddir))) {
          return al_cons(true, nullptr);
        } else {
          return al_cons(nullptr, "timeout waiting for daemon start lock");
        }
      }();
      const auto ms = xac_format_ms((al_sys_time_ns() - t0));
      if (al_truthy(locked)) {
        (void)(xac_release_start_lock(lockdir));
      }
      if (al_is_null(al_head(res))) {
        return xac_err_opts(opts, "daemon-stop", al_tail(res), int64_t{1}, t0);
      } else {
        if (al_truthy(al_get(opts, "json"))) {
          (void)(al_print(al_bytes_concat(al_list(
            "{\"ok\":true,\"stage\":\"daemon-stop\",\"dir\":",
            xac_json_str(ddir),
            ",\"ms\":",
            ms,
            "}"
          ))));
        } else {
          (void)(al_print(al_cat("Daemon stopped (dir=", ddir, ") in ", ms, " ms")));
        }
        return int64_t{0};
      }
    }()
  );
}

/// Handle --daemon-status: verify socket ownership, probe (ping), and report running/stopped status.
// effects: (!io !fs !net !exec !try)
[[nodiscard]] int64_t xac_do_daemon_status(XacOpts opts, int64_t t0) {
  return xac_let_ok_with(
    e(xac_err_opts(opts, "daemon-status", e, int64_t{1}, t0)),
    (ddir(xac_resolve_daemon_dir(opts, false)))(),
    [&]() -> AlVal {
      const auto sock = xac_path_join(ddir, "alien.sock");
      const auto sock_st = xac_check_daemon_sock(ddir, sock);
      if (al_equal(sock_st, "untrusted")) {
        return xac_err_opts(
          opts,
          "daemon-status",
          "untrusted daemon socket ownership or symlink",
          int64_t{1},
          t0
        );
      } else {
        const auto r = al_if(al_equal(sock_st, "ok"), [&]() { return xac_ux_rpc_control(sock, "(ping)"); }, [&]() { return al_cons(nullptr, "missing"); });
        const auto running = al_and(al_head(r), [&]() -> AlVal { return al_equal(al_tail(r), "PONG"); });
        if (al_truthy(al_get(opts, "json"))) {
          (void)(al_print(al_bytes_concat(al_list(
            "{\"ok\":true,\"stage\":\"daemon-status\",\"running\":",
            (al_truthy(running) ? "true" : "false"),
            ",\"sock\":",
            xac_json_str(sock),
            ",\"dir\":",
            xac_json_str(ddir),
            "}"
          ))));
        } else if (al_truthy(running)) {
          (void)(al_print(al_cat("Daemon running (sock=", sock, ", dir=", ddir, ")")));
        } else {
          (void)(al_print(al_cat("Daemon stopped (dir=", ddir, ")")));
        }
        return int64_t{0};
      }
    }()
  );
}

/// True when .gitattributes exists via lstat but is a symlink or not a regular file.
// effects: (!fs-ro !try)
[[nodiscard]] bool xac_gitattributes_unsafe_p() {
  const auto st = xac_try_lstat(".gitattributes");
  return ((!al_is_null(st)) && (!((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768})));
}

/// The new content is built in a fresh O_EXCL temp file (mktemp) in the same directory and
/// rename(2)d over .gitattributes, so a symlink/hardlink swapped in at .gitattributes is
/// replaced, never written through.  Preserves the original mode; refuses a read-only file.
/// Returns the sys-exec result (rc out err); rc 0 = success.
// effects: !exec
[[nodiscard]] std::vector<AlVal> xac_ensure_gitattributes(std::string attr_line) {
  const auto ex = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    al_cat("PATH=/usr/bin:/bin; ", xac_sh_portable_fns(), "if [ -L .gitattributes ]; then exit 1; fi; if [ -e .gitattributes ] && grep -qxF -- \"$1\" .gitattributes 2>/dev/null; then exit 0; fi; if [ -e .gitattributes ] && [ ! -w .gitattributes ]; then echo \".gitattributes is not writable\" >&2; exit 1; fi; t=$(mktemp ./.gitattributes.XXXXXX) || exit 1; if [ -f .gitattributes ]; then cat .gitattributes > \"$t\" || { rm -f \"$t\"; exit 1; }; if [ -s \"$t\" ] && [ \"$(tail -c 1 \"$t\" | od -An -tx1 | tr -d ' ')\" != 0a ]; then printf '\\n' >> \"$t\"; fi; fi; printf '%s\\n' \"$1\" >> \"$t\" && { if [ -f .gitattributes ]; then cp_mode .gitattributes \"$t\"; else chmod -- 644 \"$t\"; fi; } && mv_t \"$t\" .gitattributes || { rm -f \"$t\"; exit 1; }"),
    "_",
    attr_line
  ), "");
  return ex;
}

/// Check whether the current working directory is inside a Git work tree.
// effects: !exec
[[nodiscard]] bool xac_in_git_work_tree_p() {
  const auto ex = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "PATH=/usr/bin:/bin; [ \"$(git rev-parse --is-inside-work-tree 2>/dev/null)\" = true ]"
  ), "");
  return (al_nth(int64_t{0}, ex) == int64_t{0});
}

/// Handle --setup-git-diff: configure diff.alien.textconv with a canonical render path and safely update .gitattributes.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_do_setup_git_diff(XacOpts opts, std::string self_dir, int64_t t0) {
  return xac_let_ok_with(
    e(xac_err_opts(opts, "setup-git-diff", e, int64_t{1}, t0)),
    (render_bin0(xac_resolve_render_bin(opts, self_dir)))(),
    [&]() -> AlVal {
      const auto render_bin = xac_realpath(render_bin0);
      const auto lang = al_get(opts, "setup-git-diff");
      const auto textconv = al_cat(xac_sh_quote(render_bin), " --lang ", xac_sh_quote(lang), " --file");
      const auto attr_line = "*.aln diff=alien";
      const auto dry = (!(al_is_null(al_get(opts, "dry-run"))));
      if (al_is_null(render_bin) || (!al_truthy(xac_abs_path_p(render_bin)))) {
        return xac_err_opts(
          opts,
          "setup-git-diff",
          al_cat("refusing to store a non-absolute render path in git config: ", render_bin0),
          int64_t{1},
          t0
        );
      } else if (xac_gitattributes_unsafe_p()) {
        return xac_err_opts(
          opts,
          "setup-git-diff",
          ".gitattributes is a symlink or not a regular file; refusing to modify it",
          int64_t{1},
          t0
        );
      } else if ((!al_truthy(dry)) && (!xac_in_git_work_tree_p())) {
        return xac_err_opts(
          opts,
          "setup-git-diff",
          "not inside a git work tree (run --setup-git-diff from within a git repository); nothing was written",
          int64_t{1},
          t0
        );
      } else if (al_truthy(dry)) {
        const auto ms = xac_format_ms((al_sys_time_ns() - t0));
        if (al_truthy(al_get(opts, "json"))) {
          (void)(al_print(al_bytes_concat(al_list(
            "{\"ok\":true,\"stage\":\"setup-git-diff\",\"dry_run\":true,\"lang\":",
            xac_json_str(lang),
            ",\"config_key\":\"diff.alien.textconv\"",
            ",\"textconv\":",
            xac_json_str(textconv),
            ",\"attr\":",
            xac_json_str(attr_line),
            ",\"ms\":",
            ms,
            "}"
          ))));
        } else {
          (void)(al_print(al_cat("Would run: git config diff.alien.textconv \"", textconv, "\"")));
          (void)(al_print(al_cat("Would ensure .gitattributes contains: ", attr_line)));
        }
        return int64_t{0};
      } else {
        const auto ga = xac_ensure_gitattributes(attr_line);
        if (!(al_nth(int64_t{0}, ga) == int64_t{0})) {
          return xac_err_opts(
            opts,
            "setup-git-diff",
            xac_pick_err_msg(
              al_nth(int64_t{1}, ga),
              al_nth(int64_t{2}, ga),
              "failed to update .gitattributes"
            ),
            int64_t{1},
            t0
          );
        } else {
          const auto ex = al_sys_exec(al_list("git", "config", "diff.alien.textconv", textconv), "");
          const auto rc = al_nth(int64_t{0}, ex);
          const auto out = al_nth(int64_t{1}, ex);
          const auto err = al_nth(int64_t{2}, ex);
          if (!(rc == int64_t{0})) {
            return xac_err_opts(
              opts,
              "setup-git-diff",
              xac_pick_err_msg(out, err, "git config diff.alien.textconv failed"),
              xac_norm_rc(rc),
              t0
            );
          } else {
            const auto ms = xac_format_ms((al_sys_time_ns() - t0));
            if (al_truthy(al_get(opts, "json"))) {
              (void)(al_print(al_bytes_concat(al_list(
                "{\"ok\":true,\"stage\":\"setup-git-diff\",\"dry_run\":false,\"lang\":",
                xac_json_str(lang),
                ",\"config_key\":\"diff.alien.textconv\"",
                ",\"textconv\":",
                xac_json_str(textconv),
                ",\"attr\":",
                xac_json_str(attr_line),
                ",\"ms\":",
                ms,
                "}"
              ))));
            } else {
              (void)(al_print(al_cat("Configured git diff.alien.textconv -> ", textconv)));
              (void)(al_print(al_cat("Ensured .gitattributes contains: ", attr_line)));
            }
            return int64_t{0};
          }
        }
      }
    }()
  );
}

/// Reject --caps and --check-contracts when invoked in a mode that does not enforce them.
[[nodiscard]] AlVal xac_unsupported_sec_flags_err(XacOpts opts, std::string mode) {
  if (!(al_is_null(al_get(opts, "caps")))) {
    return al_cat(mode, " does not support --caps");
  } else if (al_truthy(al_get(opts, "check-contracts"))) {
    return al_cat(mode, " does not support --check-contracts");
  } else {
    return nullptr;
  }
}

/// Reject compiler flags (--caps, --check-contracts, --shake, --profile, --trace, --minos, --sdk-version, --lib-prefix,
/// or non-x86-64-linux --acr) unsupported by XAO linker mode.
[[nodiscard]] AlVal xac_unsupported_xao_flags_err(XacOpts opts, std::string mode) {
  const auto sec_err = xac_unsupported_sec_flags_err(opts, mode);
  if (!al_is_null(sec_err)) {
    return sec_err;
  } else if (al_truthy(al_get(opts, "acr")) && (!(al_equal(xac_xao_link_target(opts), "x86_64-linux")))) {
    return al_cat(mode, " does not support --acr for non-x86-64-linux targets");
  } else if (al_truthy(al_get(opts, "acr")) && al_truthy(al_get(opts, "acr-rt-qos"))) {
    return al_cat(mode, " does not support --acr-rt-qos");
  } else if (al_truthy(al_get(opts, "shake"))) {
    return al_cat(mode, " does not support --shake");
  } else if (al_truthy(al_get(opts, "profile"))) {
    return al_cat(mode, " does not support --profile / --profile-json");
  } else if (!(al_is_null(al_get(opts, "trace")))) {
    return al_cat(mode, " does not support --trace");
  } else if (!(al_is_null(al_get(opts, "minos")))) {
    return al_cat(mode, " does not support --minos");
  } else if (!(al_is_null(al_get(opts, "sdk-version")))) {
    return al_cat(mode, " does not support --sdk-version");
  } else if (!(al_is_null(al_get(opts, "lib-prefix")))) {
    return al_cat(mode, " does not support --lib-prefix");
  } else if (!(al_is_null(al_get(opts, "lib-tc")))) {
    return al_cat(mode, " does not support --lib-tc");
  } else if (al_truthy(al_get(opts, "win64-leaf-tier2"))) {
    return al_cat(mode, " does not support --win64-leaf-tier2");
  } else if (al_truthy(al_get(opts, "freestanding"))) {
    return al_cat(mode, " does not support --freestanding");
  } else {
    return nullptr;
  }
}

/// Build the Alien expression that unpacks validated --args and appends optional --file-arg/--aln-file-arg values.
[[nodiscard]] std::string xac_sjit_args_expr(AlVal farg_snap, bool has_lfarg) {
  const auto e0 = "(if (and (pairp raw-args) (null (cdr raw-args)) (let ((a0 (car raw-args))) (or (null a0) (and (pairp a0) (xac-proper-list-p a0))))) (car raw-args) (error \"invalid --args: expected single proper list\"))";
  const auto e1 = al_if(al_is_null(farg_snap), [&]() { return e0; }, [&]() { return al_cat("(append ", e0, " (list (read-file ", xac_lisp_str(farg_snap), ")))"); });
  const auto e2 = al_if(al_is_null(has_lfarg), [&]() { return e1; }, [&]() { return al_cat("(append ", e1, " (list lfval))"); });
  return e2;
}

/// Generate the temporary Alien driver module invoking xa-jit-sandbox or xa-jit-sandbox-isolated (Tier-2 seccomp).
[[nodiscard]] std::string xac_sjit_driver_src(AlVal farg_snap, bool has_lfarg, std::string fn_name, std::string caps_str, std::string max_bytes, std::string max_steps, std::string timeout_ms, bool safe_jit) {
  const auto args_expr = xac_sjit_args_expr(farg_snap, has_lfarg);
  const auto hdr = [&]() -> AlVal {
    if (safe_jit && has_lfarg) {
      return "(xac-safe-jit-run b c r)";
    } else if (safe_jit) {
      return "(xac-safe-jit-run b r)";
    } else if (has_lfarg) {
      return "(xac-safe-jit-run a b c r)";
    } else {
      return "(xac-safe-jit-run a b r)";
    }
  }();
  const auto prog_param = (safe_jit ? "(src-str str)" : "(forms (list a))");
  const auto params = al_if(has_lfarg, [&]() { return al_cat("(", prog_param, " (raw-args (list (list b))) (lfval (list c)))"); }, [&]() { return al_cat("(", prog_param, " (raw-args (list (list b))))"); });
  const auto caps_ann = (al_is_null(farg_snap) ? "!jit" : "(!jit !fs-ro)");
  const auto sb_call = al_if(safe_jit, [&]() { return al_cat("(xa-jit-sandbox-isolated src-str ", xac_lisp_str(fn_name), " args \"none\" ", max_bytes, " ", max_steps, " ", timeout_ms, ")"); }, [&]() { return al_cat("(xa-jit-sandbox forms ", xac_lisp_str(fn_name), " args ", xac_lisp_str(caps_str), " ", max_bytes, " ", max_steps, ")"); });
  return al_bytes_concat(al_list(
    "(def (xac-proper-list-p a) ((xs (list a))) -> bool\n",
    "  (if (null xs) t (let ((tl (cdr xs))) (if (null tl) t (if (pairp tl) (xac-proper-list-p tl) nil)))))\n",
    "(def ",
    hdr,
    " ",
    params,
    " -> r ",
    caps_ann,
    "\n",
    "  (let* ((args ",
    args_expr,
    ")\n",
    "         (res ",
    sb_call,
    "))\n",
    "    (if (and (vecp res) (fx>= (len res) 2) (eq (at res 0) 'ok))\n",
    "      (at res 1)\n",
    "      (let ((emsg (if (and (vecp res) (fx>= (len res) 2)) (at res 1) \"sandbox execution failed\")))\n",
    "        (error (if (stringp emsg) emsg (format-sexp emsg)))))))\n"
  ));
}

/// Report whether the host kernel runs natively on AArch64 (`uname -m` is aarch64 or arm64).
// effects: !exec
[[nodiscard]] bool xac_jit_host_a64_p() {
  const auto ex = al_sys_exec(al_list("uname", "-m"), "");
  const auto m = al_if((al_nth(int64_t{0}, ex) == int64_t{0}), [&]() { return xac_trim(al_nth(int64_t{1}, ex)); }, [&]() { return ""; });
  return (al_equal(m, "aarch64") || al_equal(m, "arm64"));
}

/// Report whether the host OS kernel is Darwin (`uname -s` is Darwin).
// effects: !exec
[[nodiscard]] bool xac_host_darwin_p() {
  const auto ex = al_sys_exec(al_list("uname", "-s"), "");
  const auto s = al_if((al_nth(int64_t{0}, ex) == int64_t{0}), [&]() { return xac_trim(al_nth(int64_t{1}, ex)); }, [&]() { return ""; });
  return al_equal(s, "Darwin");
}

/// Report whether this CLI runs on a macOS Apple Silicon host: a zero-fork stat of the macOS SystemVersion.plist
/// gates the `uname -sm` check, so a Linux host only pays one failed stat and never forks.
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool xac_host_macos_arm64_p() {
  return (al_truthy(xac_regular_file_p("/System/Library/CoreServices/SystemVersion.plist")) &&
    al_truthy([&]() -> AlVal {
      const auto ex = al_sys_exec(al_list("uname", "-sm"), "");
      return ((al_nth(int64_t{0}, ex) == int64_t{0}) &&
        al_equal(xac_trim(al_nth(int64_t{1}, ex)), "Darwin arm64"));
    }()));
}

/// True when opts describe a source build (a --file/--aln-manifest input with no non-compile mode such as --fmt,
/// --lean, --verify, --emit-air or --jit-aln), the only invocations whose default target follows the host.
// local
[[nodiscard]] bool xac_source_build_p(XacOpts opts) {
  return (((!(al_is_null(al_get(opts, "file")))) || (!(al_is_null(al_get(opts, "manifest"))))) &&
    al_is_null(al_get(opts, "help")) &&
    al_is_null(xac_active_non_compile_flag(opts)));
}

/// Native macOS Apple Silicon host defaults: a source build without --target targets aarch64-apple-darwin, and an
/// aarch64-apple-darwin build links through host clang: --bin/--out-elf <path> becomes --link-exe <path>, and a build
/// without any output flag links a private temporary executable (`darwin-tmp-link`; run under --run or --acr, then
/// removed). Linux hosts and explicit non-Darwin targets keep their options unchanged.
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacOpts xac_host_darwin_opts(XacOpts opts) {
  const auto tgt = al_get(opts, "target");
  if ((!xac_source_build_p(opts)) ||
    (!(al_is_null(tgt) || al_equal(tgt, "aarch64-apple-darwin"))) ||
    (!xac_host_macos_arm64_p())) {
    return opts;
  } else {
    const auto o1 = al_if(al_is_null(tgt), [&]() { return al_put(opts, "target", "aarch64-apple-darwin"); }, [&]() { return opts; });
    if (al_truthy(al_get(o1, "lib"))) {
      return o1;
    } else if ((!(al_is_null(al_get(o1, "bin")))) && (xac_output_mode_count(o1) == int64_t{1})) {
      return al_put(al_del(o1, "bin"), "link-exe", al_get(o1, "bin"));
    } else if (xac_output_mode_count(o1) == int64_t{0}) {
      return al_put(o1, "darwin-tmp-link", true);
    } else {
      return o1;
    }
  }
}

/// Apply `xac-host-darwin-opts` to a successful option parse, passing parse errors through unchanged.
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<AlVal> xac_host_darwin_result(XacResult<AlVal> r) {
  if (al_truthy(al_head(r))) {
    return al_cons(true, xac_host_darwin_opts(al_tail(r)));
  } else {
    return r;
  }
}

/// Validate a PATH-discovered helper before exec: absolute, regular, executable and free of control characters, then
/// `chk_hit`: neither it nor its directory is world-writable, every ancestor of the path and of its readlink -f target
/// passes `anc_ok`, and entries under $HOME are owned by the current user.
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool xac_jit_safe_exec_p(AlVal path) {
  if ((!al_is_str(path)) ||
    (!al_truthy(xac_abs_path_p(path))) ||
    (!al_truthy(xac_regular_file_p(path))) ||
    (!al_truthy(xac_executable_p(path))) ||
    al_truthy(xac_has_bad_path_ctrl_p(path))) {
    return false;
  } else {
    return (al_nth(int64_t{0}, al_sys_exec(al_list("/bin/sh", "-c", al_cat(xac_sh_trust_fns(), "; chk_hit \"$1\""), "_", path), "")) == int64_t{0});
  }
}

/// Locate one qemu binary: a system bin dir or verified ~/.local/bin first, else the first vetted absolute-$PATH hit
/// (`path_hit`) that also passes `xac-jit-safe-exec-p`; nil when absent or unsafe.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_jit_find_qemu_one(std::string name) {
  const auto q1 = xac_resolve_ext_bin(name);
  if (al_truthy(xac_abs_path_p(q1)) &&
    al_truthy(xac_regular_file_p(q1)) &&
    al_truthy(xac_executable_p(q1))) {
    return q1;
  } else {
    const auto ex = al_sys_exec(al_list("/bin/sh", "-c", al_cat(xac_sh_trust_fns(), "; path_hit \"$1\""), "_", name), "");
    const auto q2 = al_if((al_nth(int64_t{0}, ex) == int64_t{0}), [&]() { return al_nth(int64_t{1}, ex); }, [&]() { return nullptr; });
    if (xac_jit_safe_exec_p(q2)) {
      return q2;
    } else {
      return nullptr;
    }
  }
}

/// Locate qemu-aarch64 (or qemu-aarch64-static) used to run AArch64 compiler binaries on non-AArch64 hosts.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_jit_find_qemu() {
  const auto q1 = xac_jit_find_qemu_one("qemu-aarch64");
  if (!al_is_null(q1)) {
    return q1;
  } else {
    return xac_jit_find_qemu_one("qemu-aarch64-static");
  }
}

/// Read a little-endian u16 at `off` of a raw byte string.
[[nodiscard]] int64_t xac_jit_u16_at(auto raw, int64_t off) {
  return (al_at(raw, off) | al_shl(al_at(raw, al_fx_add(off, int64_t{1})), int64_t{8}));
}

/// Read a little-endian u64 at `off`, returning -1 for values >= 2^60 (never valid ELF offsets or sizes here).
[[nodiscard]] int64_t xac_jit_u64_at(auto raw, int64_t off) {
  const auto lo = al_bytes_u32_at(raw, off);
  const auto hi = al_bytes_u32_at(raw, al_fx_add(off, int64_t{4}));
  if (hi < int64_t{268435456}) {
    return al_fx_add(lo, al_shl(hi, int64_t{32}));
  } else {
    return int64_t{-1};
  }
}

/// Round a note field size up to the ELF 4-byte note alignment.
[[nodiscard]] int64_t xac_jit_align4(int64_t n) {
  const auto r = (n & int64_t{3});
  if (r == int64_t{0}) {
    return n;
  } else {
    return al_fx_add(n, al_fx_sub(int64_t{4}, r));
  }
}

/// Collect `(file-start . file-end)` ranges of non-empty PT_LOAD segments, or 'invalid when any PT_LOAD lies
/// outside the file or has memsz < filesz.
[[nodiscard]] AlVal xac_jit_collect_loads(auto raw, int64_t flen, int64_t phoff, int64_t i, int64_t phnum, auto acc) {
  if (i >= phnum) {
    return acc;
  } else {
    const auto ph = al_fx_add(phoff, al_fx_mul(i, int64_t{56}));
    const auto pty = al_bytes_u32_at(raw, ph);
    if (pty == int64_t{1}) {
      const auto poff = xac_jit_u64_at(raw, al_fx_add(ph, int64_t{8}));
      const auto pfsz = xac_jit_u64_at(raw, al_fx_add(ph, int64_t{32}));
      const auto pmsz = xac_jit_u64_at(raw, al_fx_add(ph, int64_t{40}));
      if ((poff < int64_t{0}) ||
        (pfsz < int64_t{0}) ||
        (pmsz < pfsz) ||
        (poff > flen) ||
        (pfsz > al_fx_sub(flen, poff))) {
        return al_sym("invalid");
      } else {
        return xac_jit_collect_loads(
          raw,
          flen,
          phoff,
          al_fx_add(i, int64_t{1}),
          phnum,
          al_if((pfsz > int64_t{0}), [&]() { return al_cons(al_cons(poff, al_fx_add(poff, pfsz)), acc); }, [&]() { return acc; })
        );
      }
    } else {
      return xac_jit_collect_loads(raw, flen, phoff, al_fx_add(i, int64_t{1}), phnum, acc);
    }
  }
}

/// True iff the file range [lo, hi) lies entirely inside one collected PT_LOAD range.
[[nodiscard]] bool xac_jit_in_loads_p(int64_t lo, int64_t hi, auto loads) {
  if (al_is_null(loads)) {
    return false;
  } else if ((lo >= al_head(al_head(loads))) && (hi <= al_tail(al_head(loads)))) {
    return true;
  } else {
    return xac_jit_in_loads_p(lo, hi, al_tail(loads));
  }
}

/// Walk the ELF notes in [pos, end) for the `ALIEN_AIR_1` JIT capability note (type 0x41495201) whose descriptor
/// matches the ELF machine: 'm4b-x64-jit (EM_X86_64) or 'a64-air-jit (EM_AARCH64); nil if none is present.
[[nodiscard]] AlVal xac_jit_scan_note_entries(auto raw, int64_t pos, int64_t end, int64_t emach) {
  if (al_fx_add(pos, int64_t{12}) > end) {
    return nullptr;
  } else {
    const auto nsz = al_bytes_u32_at(raw, pos);
    const auto dsz = al_bytes_u32_at(raw, al_fx_add(pos, int64_t{4}));
    const auto nty = al_bytes_u32_at(raw, al_fx_add(pos, int64_t{8}));
    if ((nsz > int64_t{1024}) || (dsz > int64_t{4096})) {
      return nullptr;
    } else {
      const auto npad = xac_jit_align4(nsz);
      const auto dpad = xac_jit_align4(dsz);
      const auto nxt = al_fx_add(al_fx_add(pos, int64_t{12}), al_fx_add(npad, dpad));
      if ((nxt <= pos) || (nxt > end)) {
        return nullptr;
      } else if ((nty == int64_t{1095324161}) &&
        (nsz == int64_t{12}) &&
        (dsz == int64_t{16}) &&
        al_equal(al_sub(raw, al_fx_add(pos, int64_t{12}), al_fx_add(pos, int64_t{24})), al_cat("ALIEN_", "AIR_1", al_bytes_byte(int64_t{0})))) {
        const auto desc = al_sub(raw, al_fx_add(pos, int64_t{24}), al_fx_add(pos, int64_t{40}));
        if ((emach == int64_t{62}) &&
          al_equal(desc, al_cat("M4B_X64_", "JIT_V01", al_bytes_byte(int64_t{0})))) {
          return al_sym("m4b-x64-jit");
        } else if ((emach == int64_t{183}) &&
          al_equal(desc, al_cat("A64_AIR_", "JIT_V01", al_bytes_byte(int64_t{0})))) {
          return al_sym("a64-air-jit");
        } else {
          return xac_jit_scan_note_entries(raw, nxt, end, emach);
        }
      } else {
        return xac_jit_scan_note_entries(raw, nxt, end, emach);
      }
    }
  }
}

/// Scan every PT_NOTE program header lying inside a PT_LOAD segment for the AIR JIT capability note.
[[nodiscard]] AlVal xac_jit_scan_note_phdrs(auto raw, int64_t flen, int64_t phoff, int64_t i, int64_t phnum, auto loads, int64_t emach) {
  if (i >= phnum) {
    return nullptr;
  } else {
    const auto ph = al_fx_add(phoff, al_fx_mul(i, int64_t{56}));
    const auto pty = al_bytes_u32_at(raw, ph);
    if (pty == int64_t{4}) {
      const auto poff = xac_jit_u64_at(raw, al_fx_add(ph, int64_t{8}));
      const auto pfsz = xac_jit_u64_at(raw, al_fx_add(ph, int64_t{32}));
      const auto pmsz = xac_jit_u64_at(raw, al_fx_add(ph, int64_t{40}));
      const auto hit = [&]() -> AlVal {
        if ((poff >= int64_t{64}) &&
          (pfsz >= int64_t{12}) &&
          (pfsz <= int64_t{65536}) &&
          (pmsz >= pfsz) &&
          (poff <= flen) &&
          (pfsz <= al_fx_sub(flen, poff)) &&
          xac_jit_in_loads_p(poff, al_fx_add(poff, pfsz), loads)) {
          return xac_jit_scan_note_entries(raw, poff, al_fx_add(poff, pfsz), emach);
        } else {
          return nullptr;
        }
      }();
      if (!al_is_null(hit)) {
        return hit;
      } else {
        return xac_jit_scan_note_phdrs(raw, flen, phoff, al_fx_add(i, int64_t{1}), phnum, loads, emach);
      }
    } else {
      return xac_jit_scan_note_phdrs(raw, flen, phoff, al_fx_add(i, int64_t{1}), phnum, loads, emach);
    }
  }
}

/// Structurally inspect a static ELF64 LE executable (ET_EXEC, EV_CURRENT, 64-byte header) and return (e_machine .
/// note-kind) where note-kind is the AIR JIT capability found via PT_NOTE (or nil); (0 . nil) for unreadable, non-ELF
/// or malformed files. Marker bytes appended to a file or stored in user data never count: only a bounded PT_NOTE
/// inside a PT_LOAD does.
// effects: (!fs-ro !try)
[[nodiscard]] std::pair<int64_t, AlVal> xac_jit_inspect_bin(std::string path) {
  if ((!al_truthy(xac_regular_file_p(path))) || (xac_file_size(path) > int64_t{268435456})) {
    return std::pair<int64_t, AlVal>{int64_t{0}, nullptr};
  } else {
    const auto tr = al_try([=]() -> AlVal {
      return al_read_file(path);
    });
    if (al_is_vec(tr) && (al_len(tr) >= int64_t{2}) && al_eq(al_at_c<0>(tr), al_sym("ok"))) {
      const auto raw = al_at_c<1>(tr);
      const auto flen = (al_is_str(raw) ? al_len(raw) : int64_t{0});
      if ((flen >= int64_t{64}) &&
        (al_at_c<0>(raw) == int64_t{127}) &&
        (al_at_c<1>(raw) == int64_t{69}) &&
        (al_at_c<2>(raw) == int64_t{76}) &&
        (al_at_c<3>(raw) == int64_t{70}) &&
        (al_at_c<4>(raw) == int64_t{2}) &&
        (al_at_c<5>(raw) == int64_t{1}) &&
        (al_at_c<6>(raw) == int64_t{1})) {
        const auto etype = xac_jit_u16_at(raw, int64_t{16});
        const auto emach = xac_jit_u16_at(raw, int64_t{18});
        const auto phoff = xac_jit_u64_at(raw, int64_t{32});
        const auto phent = xac_jit_u16_at(raw, int64_t{54});
        const auto phnum = xac_jit_u16_at(raw, int64_t{56});
        if ((etype == int64_t{2}) &&
          (al_bytes_u32_at(raw, int64_t{20}) == int64_t{1}) &&
          (xac_jit_u16_at(raw, int64_t{52}) == int64_t{64}) &&
          (phent == int64_t{56}) &&
          (phnum >= int64_t{1}) &&
          (phnum <= int64_t{128}) &&
          (phoff >= int64_t{64}) &&
          (phoff <= flen) &&
          (al_fx_mul(phnum, int64_t{56}) <= al_fx_sub(flen, phoff))) {
          const auto loads = xac_jit_collect_loads(raw, flen, phoff, int64_t{0}, phnum, nullptr);
          if (al_eq(loads, al_sym("invalid")) || al_is_null(loads)) {
            return std::pair<int64_t, AlVal>{int64_t{0}, nullptr};
          } else {
            return std::pair<int64_t, AlVal>{emach, xac_jit_scan_note_phdrs(raw, flen, phoff, int64_t{0}, phnum, loads, emach)};
          }
        } else {
          return std::pair<int64_t, AlVal>{int64_t{0}, nullptr};
        }
      } else {
        return std::pair<int64_t, AlVal>{int64_t{0}, nullptr};
      }
    } else {
      return std::pair<int64_t, AlVal>{int64_t{0}, nullptr};
    }
  }
}

/// Resolve the JIT compiler: an explicit --compiler wins; otherwise prefer an `alt-name` build (e.g.
/// alien-compiler-a64) next to the CLI's real executable, or on an absolute $PATH entry when it passes
/// `xac-jit-safe-exec-p`, before the default alien-compiler.
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<std::string> xac_jit_resolve_comp_for(XacOpts opts, std::string self_dir, AlVal alt_name) {
  if (al_is_null(al_get(opts, "compiler")) && al_is_str(alt_name)) {
    const auto sib = xac_probe_exec(xac_join_all(xac_real_self_dir(self_dir), al_list(alt_name)));
    const auto hit = [&]() -> AlVal {
      if (al_is_null(sib)) {
        const auto ph = xac_which(alt_name);
        if (xac_jit_safe_exec_p(ph)) {
          return ph;
        } else {
          return nullptr;
        }
      } else {
        return sib;
      }
    }();
    if (al_is_null(hit)) {
      return xac_resolve_compiler(opts, self_dir);
    } else {
      return al_cons(true, hit);
    }
  } else {
    return xac_resolve_compiler(opts, self_dir);
  }
}

/// Absolute, symlink-resolved form of a compiler path for running it under qemu-aarch64, whose option parser would
/// otherwise take a relative path such as `-x/comp` for a flag; the path itself when it cannot be resolved.
// effects: (!fs-ro !try)
[[nodiscard]] std::string xac_jit_abs_comp(std::string comp) {
  const auto rp = xac_realpath(comp);
  if (al_is_str(rp) && al_truthy(xac_abs_path_p(rp))) {
    return rp;
  } else {
    return comp;
  }
}

/// Resolve how to run a --jit-aln compiler as (exec-prefix . compiler): AArch64 targets need an AArch64 AIR binary
/// carrying the A64 JIT note (through qemu-aarch64 off-host); x86-64 needs a compiler carrying the M4B x86-64 JIT note.
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<AlVal> xac_jit_resolve_runner(XacOpts opts, std::string self_dir) {
  if (al_truthy(xac_a64_target_p(opts))) {
    const auto host_a64 = xac_jit_host_a64_p();
    const auto qbin = al_if(al_truthy(host_a64), [&]() { return nullptr; }, [&]() { return xac_jit_find_qemu(); });
    if ((!al_truthy(host_a64)) && al_is_null(qbin)) {
      return al_cons(nullptr, "--jit-aln --target aarch64-linux requires qemu-aarch64 on this host (not found)");
    } else {
      const auto cr = xac_jit_resolve_comp_for(opts, self_dir, "alien-compiler-a64");
      if (al_is_null(al_head(cr))) {
        return cr;
      } else {
        const auto comp = al_tail(cr);
        const auto info = xac_jit_inspect_bin(comp);
        if (al_eq(al_tail(info), al_sym("a64-air-jit"))) {
          if (al_is_null(qbin)) {
            return al_cons(true, al_cons(nullptr, comp));
          } else {
            return al_cons(true, al_cons(al_list(qbin), xac_jit_abs_comp(comp)));
          }
        } else if (al_head(info) == int64_t{183}) {
          return al_cons(nullptr, al_cat("--jit-aln --target aarch64-linux requires a JIT-capable AArch64 AIR compiler binary (missing A64 AIR JIT ELF note in: ", comp, ")"));
        } else {
          return al_cons(nullptr, al_cat("--jit-aln --target aarch64-linux requires an AArch64 AIR compiler binary (pass --compiler <aarch64-compiler>; got non-AArch64 binary: ", comp, ")"));
        }
      }
    }
  } else {
    const auto cr = xac_resolve_compiler(opts, self_dir);
    if (al_is_null(al_head(cr))) {
      return cr;
    } else {
      const auto comp = al_tail(cr);
      if (al_eq(al_tail(xac_jit_inspect_bin(comp)), al_sym("m4b-x64-jit"))) {
        return al_cons(true, al_cons(nullptr, comp));
      } else {
        return al_cons(nullptr, al_cat("--jit-aln requires a JIT-capable x86-64 compiler binary (missing M4B x86-64 JIT ELF note in: ", comp, ")"));
      }
    }
  }
}

/// Snapshot inputs into a private temp dir, execute the generated Tier-1/Tier-2 JIT sandbox driver (behind `exec-pfx`,
/// e.g. qemu-aarch64, when non-nil), and format output.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_sjit_run_driver(XacOpts opts, XacStrlist exec_pfx, std::string compiler, std::string jit_path, std::vector<AlVal> io_pack, std::string fn_name, std::string caps_str, std::string max_bytes, std::string max_steps, std::string timeout_ms, bool safe_jit, int64_t t0) {
  return xac_let_ok_with(
    e(xac_err_opts(opts, "jit", e, int64_t{1}, t0)),
    tmp_dir(xac_mktemp_dir("xa_cli_sjit"))(),
    [&]() -> AlVal {
      const auto input_path = xac_path_join(tmp_dir, "input.aln");
      const auto driver_path = xac_path_join(tmp_dir, "driver.aln");
      const auto src = al_nth(int64_t{0}, io_pack);
      const auto args_src = al_nth(int64_t{1}, io_pack);
      const auto args_body = [&]() -> AlVal {
        if (al_truthy(args_src)) {
          const auto sb = xac_skip_shebang(args_src, al_len(args_src));
          if (sb > int64_t{0}) {
            return al_sub(args_src, sb, al_len(args_src));
          } else {
            return args_src;
          }
        } else {
          return nullptr;
        }
      }();
      const auto farg_data = al_nth(int64_t{2}, io_pack);
      const auto lfarg_data = al_nth(int64_t{3}, io_pack);
      const auto wrapped_args = al_if(al_truthy(args_body), [&]() { return al_cat("((", args_body, "\n))"); }, [&]() { return "((nil))"; });
      const auto has_farg = (!al_is_null(farg_data));
      const auto has_lfarg = (!al_is_null(lfarg_data));
      const auto farg_snap = al_if(al_truthy(has_farg), [&]() { return xac_path_join(tmp_dir, "file_arg.dat"); }, [&]() { return nullptr; });
      const auto lfarg_snap = al_if(al_truthy(has_lfarg), [&]() { return xac_path_join(tmp_dir, "aln_file_arg.aln"); }, [&]() { return nullptr; });
      [[maybe_unused]] const auto _w1 = al_write_file(input_path, src);
      [[maybe_unused]] const auto _w1b = al_if(al_truthy(has_farg), [&]() { return al_write_file(farg_snap, farg_data); }, [&]() { return nullptr; });
      [[maybe_unused]] const auto _w1c = al_if(al_truthy(has_lfarg), [&]() { return al_write_file(lfarg_snap, lfarg_data); }, [&]() { return nullptr; });
      const auto drv = xac_sjit_driver_src(
        farg_snap,
        al_truthy(has_lfarg),
        fn_name,
        caps_str,
        max_bytes,
        max_steps,
        timeout_ms,
        safe_jit
      );
      [[maybe_unused]] const auto _w3 = al_write_file(driver_path, drv);
      const auto in_flag = (safe_jit ? "--file-arg" : "--aln-file-arg");
      const auto r0 = al_reverse(al_append(exec_pfx, al_list(
        compiler,
        "--jit-aln",
        driver_path,
        "--call",
        "xac-safe-jit-run",
        in_flag,
        input_path,
        "--args",
        wrapped_args
      )));
      const auto r0b = al_if(al_truthy(has_lfarg), [&]() { return xac_push_opt_kv(r0, "--aln-file-arg", lfarg_snap); }, [&]() { return r0; });
      const auto r1 = xac_push_opt_flag(r0b, "--raw", al_get(opts, "raw"));
      const auto r2 = xac_push_opt_flag(r1, "--format-program", al_get(opts, "format-program"));
      const auto r3 = xac_push_opt_flag(r2, "--gc-stats", al_get(opts, "gc-stats"));
      const auto gcsz_s = al_get(opts, "gc-size");
      const auto r4 = al_if(al_truthy(xac_pos_uint_str(gcsz_s)), [&]() { return xac_push_opt_kv(r3, "--gc-size", gcsz_s); }, [&]() { return r3; });
      const auto r5 = xac_push_opt_flag(r4, "--no-typecheck", al_get(opts, "no-typecheck"));
      const auto r6 = xac_push_opt_flag(r5, "--strict-types", al_get(opts, "strict-types"));
      const auto cmd = al_reverse(r6);
      const auto ex = al_sys_exec(cmd, "");
      [[maybe_unused]] const auto _rm = xac_rm_temp_dir(tmp_dir);
      const auto rc = al_nth(int64_t{0}, ex);
      const auto out = al_nth(int64_t{1}, ex);
      const auto err = al_nth(int64_t{2}, ex);
      const auto nrc = xac_norm_rc(rc);
      const auto mode_s = (safe_jit ? "safe-jit" : "sandbox");
      if (al_truthy(al_get(opts, "json"))) {
        if (rc == int64_t{0}) {
          (void)(al_print(al_bytes_concat(al_list(
            "{\"ok\":true,\"stage\":\"jit\",\"mode\":",
            xac_json_str(mode_s),
            ",\"file\":",
            xac_json_str(jit_path),
            ",\"fn\":",
            xac_json_str(fn_name),
            ",\"stdout\":",
            xac_json_str(out),
            ",\"stderr\":",
            xac_json_str(err),
            ",\"rc\":0,\"ms\":",
            xac_format_ms((al_sys_time_ns() - t0)),
            "}"
          ))));
          return int64_t{0};
        } else {
          return xac_emit_json_err_fn(
            "jit",
            xac_pick_err_msg(out, err, "JIT sandbox execution failed"),
            fn_name,
            nrc,
            t0
          );
        }
      } else {
        (void)(xac_forward_io(out, err));
        return nrc;
      }
    }()
  );
}

/// Handle --jit-aln with --sandbox or --safe-jit: enforce size/limit/caps guards, read inputs, and launch the sandbox driver.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_do_jit_sandboxed(XacOpts opts, std::string self_dir, bool safe_jit, int64_t t0) {
  const auto caps_str = al_map_get_or(opts, "caps", "none");
  const auto max_bytes = al_map_get_or(opts, "max-bytes", "4194304");
  const auto max_steps = al_map_get_or(opts, "max-steps", "1000000");
  const auto timeout_ms = al_map_get_or(opts, "timeout-ms", "5000");
  const auto fn_name = al_map_get_or(opts, "run", "main");
  const auto jit_path = al_get(opts, "jit-aln");
  const auto args_raw = al_get(opts, "args");
  const auto farg = al_get(opts, "file-arg");
  const auto lfarg = al_get(opts, "aln-file-arg");
  if (al_truthy(al_get(opts, "check-contracts"))) {
    return xac_err_opts(
      opts,
      "jit",
      "--jit-aln --sandbox/--safe-jit does not support --check-contracts",
      int64_t{1},
      t0
    );
  } else if (safe_jit && (!(al_equal(caps_str, "none")))) {
    return xac_err_opts(
      opts,
      "jit",
      "--safe-jit requires --caps none (fail closed)",
      int64_t{1},
      t0
    );
  } else if (!(al_truthy(xac_eval_limit_ok_p(max_bytes)) &&
    al_truthy(xac_eval_limit_ok_p(max_steps)) &&
    al_truthy(xac_eval_limit_ok_p(timeout_ms)))) {
    return xac_err_opts(
      opts,
      "jit",
      "--max-bytes, --max-steps, and --timeout-ms must be positive decimal integers (at most 18 digits)",
      int64_t{1},
      t0
    );
  } else if ((al_len(fn_name) == int64_t{0}) ||
    al_truthy(xac_has_bad_ctrl_p(fn_name)) ||
    al_truthy(xac_has_bad_ctrl_p(caps_str)) ||
    al_truthy(xac_has_bad_ctrl_p(jit_path)) ||
    al_truthy(xac_has_bad_ctrl_p(args_raw)) ||
    al_truthy(xac_has_bad_ctrl_p(farg)) ||
    al_truthy(xac_has_bad_ctrl_p(lfarg))) {
    return xac_err_opts(
      opts,
      "jit",
      "unsafe control character or empty function name in safe-jit input",
      int64_t{1},
      t0
    );
  } else if ((!al_is_null(args_raw)) && (al_len(args_raw) > int64_t{1048576})) {
    return xac_err_opts(opts, "jit", "--args exceeds 1048576 byte limit", int64_t{1}, t0);
  } else if (!al_truthy(xac_regular_file_p(jit_path))) {
    return xac_err_opts(
      opts,
      "jit",
      al_cat("JIT input file not found: ", jit_path),
      int64_t{1},
      t0
    );
  } else if (xac_file_size(jit_path) > int64_t{1048576}) {
    return xac_err_opts(
      opts,
      "jit",
      al_cat("JIT input file exceeds 1048576 byte limit: ", jit_path),
      int64_t{1},
      t0
    );
  } else if ((!al_is_null(farg)) &&
    ((!al_truthy(xac_regular_file_p(farg))) || (xac_file_size(farg) > int64_t{1048576}))) {
    return xac_err_opts(
      opts,
      "jit",
      al_cat("--file-arg missing or exceeds 1048576 byte limit: ", farg),
      int64_t{1},
      t0
    );
  } else if ((!al_is_null(lfarg)) &&
    ((!al_truthy(xac_regular_file_p(lfarg))) || (xac_file_size(lfarg) > int64_t{1048576}))) {
    return xac_err_opts(
      opts,
      "jit",
      al_cat("--aln-file-arg missing or exceeds 1048576 byte limit: ", lfarg),
      int64_t{1},
      t0
    );
  } else {
    return xac_let_ok_with(
      e(xac_err_opts(opts, "jit", e, int64_t{1}, t0)),
      args_src(xac_validate_args(args_raw))(runner(xac_jit_resolve_runner(opts, self_dir)), src(xac_try_read_file(jit_path)), farg_data(al_if(al_is_null(farg), [&]() { return al_cons(true, nullptr); }, [&]() { return xac_try_read_file(farg); })), lfarg_data(al_if(al_is_null(lfarg), [&]() { return al_cons(true, nullptr); }, [&]() { return xac_try_read_file(lfarg); }))),
      [&]() -> AlVal {
        if (al_len(src) > int64_t{1048576}) {
          return xac_err_opts(
            opts,
            "jit",
            al_cat("JIT input file exceeds 1048576 byte limit: ", jit_path),
            int64_t{1},
            t0
          );
        } else if ((!al_is_null(farg_data)) && (al_len(farg_data) > int64_t{1048576})) {
          return xac_err_opts(
            opts,
            "jit",
            al_cat("--file-arg exceeds 1048576 byte limit: ", farg),
            int64_t{1},
            t0
          );
        } else if ((!al_is_null(lfarg_data)) && (al_len(lfarg_data) > int64_t{1048576})) {
          return xac_err_opts(
            opts,
            "jit",
            al_cat("--aln-file-arg exceeds 1048576 byte limit: ", lfarg),
            int64_t{1},
            t0
          );
        } else {
          return xac_sjit_run_driver(
            opts,
            al_head(runner),
            al_tail(runner),
            jit_path,
            std::vector<AlVal>{src, args_src, farg_data, lfarg_data},
            fn_name,
            caps_str,
            max_bytes,
            max_steps,
            timeout_ms,
            safe_jit,
            t0
          );
        }
      }()
    );
  }
}

/// Handle --jit-aln: validate the target (x86-64, or aarch64-linux through qemu off-host), then route --sandbox/--safe-jit to the
/// sandboxed driver or direct JIT; --fp-contract=fast is rejected for every JIT mode (no JIT frontend stamps it; off is its behavior).
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_do_jit(XacOpts opts, std::string self_dir, int64_t t0) {
  const auto safe_jit = (!(al_is_null(al_get(opts, "safe-jit"))));
  const auto sandbox = (!(al_is_null(al_get(opts, "sandbox"))));
  const auto a64 = xac_a64_target_p(opts);
  if (al_equal(al_get(opts, "fp-contract"), "fast")) {
    return xac_err_opts(
      opts,
      "jit",
      "--jit-aln does not support --fp-contract=fast (including --sandbox, --safe-jit, and --target aarch64-linux); use --fp-contract=off, or compile an ELF, XAO, or object build",
      int64_t{1},
      t0
    );
  } else if (!(al_is_null(al_get(opts, "bench")))) {
    return xac_err_opts(opts, "jit", "--jit-aln does not support --bench", int64_t{1}, t0);
  } else if (al_truthy(al_get(opts, "profile"))) {
    return xac_err_opts(
      opts,
      "jit",
      "--jit-aln does not support --profile / --profile-json",
      int64_t{1},
      t0
    );
  } else if (!(al_is_null(al_get(opts, "trace")))) {
    return xac_err_opts(opts, "jit", "--jit-aln does not support --trace", int64_t{1}, t0);
  } else if (al_truthy(al_get(opts, "format-program"))) {
    return xac_err_opts(opts, "jit", "--jit-aln does not support --format-program", int64_t{1}, t0);
  } else if (al_truthy(a64) && al_truthy(safe_jit) && (!xac_jit_host_a64_p())) {
    return xac_err_opts(
      opts,
      "jit",
      "--jit-aln --target aarch64-linux --safe-jit requires a native aarch64 host (seccomp-bpf is unsupported under qemu-aarch64; use --sandbox for Tier-1 in-process sandboxing)",
      int64_t{1},
      t0
    );
  } else if (al_truthy(safe_jit) || al_truthy(sandbox)) {
    return xac_do_jit_sandboxed(opts, self_dir, al_truthy(safe_jit), t0);
  } else {
    const auto sec_err = xac_unsupported_sec_flags_err(opts, "--jit-aln");
    if (!al_is_null(sec_err)) {
      return xac_err_opts(opts, "jit", sec_err, int64_t{1}, t0);
    } else {
      const auto jit_path = al_get(opts, "jit-aln");
      if (!al_truthy(xac_regular_file_p(jit_path))) {
        return xac_err_opts(
          opts,
          "jit",
          al_cat("JIT input file not found: ", jit_path),
          int64_t{1},
          t0
        );
      } else {
        return xac_let_ok_with(
          e(xac_err_opts(opts, "jit", e, int64_t{1}, t0)),
          (runner(xac_jit_resolve_runner(opts, self_dir)))(),
          xac_let_tagged(
            e(xac_err_opts(opts, "jit", e, int64_t{1}, t0)),
            al_sym("bundled"),
            bundled_path,
            bpair,
            xac_prepare_bundled_file_ex(opts, jit_path, nullptr, self_dir, runner),
            [&]() -> AlVal {
              const auto mac = xac_macro_compile_input(opts, runner, bundled_path, bpair);
              const auto mpair = al_if(al_eq(al_head(mac), al_sym("expanded")), [&]() { return al_tail(mac); }, [&]() { return nullptr; });
              const auto work_path = al_if(al_truthy(mpair), [&]() { return al_tail(mpair); }, [&]() { return bundled_path; });
              const auto compiler = al_tail(runner);
              const auto run_fn = al_get(opts, "run");
              const auto base0 = al_append(al_head(runner), [&]() -> AlVal {
                if (al_truthy(al_get(opts, "no-typecheck"))) {
                  return al_list(compiler, "--no-typecheck", "--jit-aln", work_path);
                } else if (al_truthy(al_get(opts, "strict-types"))) {
                  return al_list(compiler, "--strict-types", "--jit-aln", work_path);
                } else {
                  return al_list(compiler, "--jit-aln", work_path);
                }
              }());
              const auto base1 = al_if(al_is_null(run_fn), [&]() { return base0; }, [&]() { return al_append(base0, al_list("--call", run_fn)); });
              const auto cmd = xac_append_run_flags(base1, opts);
              const auto ex = al_sys_exec(cmd, "");
              const auto rc = al_nth(int64_t{0}, ex);
              const auto out = al_nth(int64_t{1}, ex);
              const auto err = al_nth(int64_t{2}, ex);
              const auto nrc = xac_norm_rc(rc);
              (void)(xac_cleanup_mac(mpair));
              (void)(xac_cleanup_bundle(bpair));
              if (al_truthy(al_get(opts, "json"))) {
                if (rc == int64_t{0}) {
                  (void)(al_print(al_bytes_concat(al_list(
                    "{\"ok\":true,\"stage\":\"jit\",\"file\":",
                    xac_json_str(jit_path),
                    ",\"stdout\":",
                    xac_json_str(out),
                    ",\"stderr\":",
                    xac_json_str(err),
                    ",\"rc\":0,\"ms\":",
                    xac_format_ms((al_sys_time_ns() - t0)),
                    "}"
                  ))));
                  return int64_t{0};
                } else {
                  return xac_emit_json_err("jit", xac_pick_err_msg(out, err, "JIT execution failed"), nrc, t0);
                }
              } else {
                (void)(xac_forward_io(out, err));
                return nrc;
              }
            }()
          )
        );
      }
    }
  }
}

