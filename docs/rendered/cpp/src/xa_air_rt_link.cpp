// [Alien pure view (cpp) | 116 fns, 0 structs | 0 effectful]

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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_air_rt_reg_entry_names(auto names, auto arity, auto acc);
[[nodiscard]] AlVal xa_air_rt_full_data_forms_pal(auto pal);
[[nodiscard]] AlVal xa_air_rt_fixnum_fits_p(auto n);
[[nodiscard]] AlVal xa_air_rt_shake_core_roots();

/// Identifies runtime builtins using the variadic ABI (arity = -1) in the function-label table.
[[nodiscard]] AlVal xa_air_rt_variadic_rt_p(auto nm) {
  return (al_equal(nm, "rt_b_vec") ||
    al_equal(nm, "rt_b_list") ||
    al_equal(nm, "rt_b_append") ||
    al_equal(nm, "rt_b_string_append") ||
    al_equal(nm, "rt_b_print") ||
    al_equal(nm, "rt_b_print_err") ||
    al_equal(nm, "rt_b_error") ||
    al_equal(nm, "rt_b_add") ||
    al_equal(nm, "rt_b_sub") ||
    al_equal(nm, "rt_b_mul") ||
    al_equal(nm, "rt_b_funcall") ||
    al_equal(nm, "rt_b_apply") ||
    al_equal(nm, "rt_b_fx_sub_v") ||
    al_equal(nm, "rt_b_map_new") ||
    al_equal(nm, "rt_b_xa_jit_sandbox") ||
    al_equal(nm, "rt_b_xa_jit_sandbox_stats") ||
    al_equal(nm, "rt_b_xa_jit_sandbox_isolated"));
}

/// Registers any extra (entry alias ...) labels from a routine's attributes into the label map.
[[nodiscard]] AlVal xa_air_rt_reg_entry_aliases(auto aliases, auto arity, auto acc) {
  if (al_is_null(aliases)) {
    return acc;
  } else {
    const auto it = al_head(aliases);
    if (al_is_pair(it) && al_equal(al_str(al_head(it)), "entry")) {
      return xa_air_rt_reg_entry_aliases(
        al_tail(aliases),
        arity,
        xa_air_rt_reg_entry_names(al_tail(it), arity, acc)
      );
    } else {
      return xa_air_rt_reg_entry_aliases(al_tail(aliases), arity, acc);
    }
  }
}

/// Inserts each entry-alias symbol into the (label nil arity) dispatch map.
[[nodiscard]] AlVal xa_air_rt_reg_entry_names(auto names, auto arity, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto s = al_str(al_head(names));
    return xa_air_rt_reg_entry_names(
      al_tail(names),
      arity,
      xa_sb_put(s, al_list(s, nullptr, arity), acc)
    );
  }
}

/// Builds the runtime function-label map (name -> (label nil arity)) from lowered AIR-L functions.
[[nodiscard]] AlVal xa_air_rt_build_fn_lbl_loop(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto arity = al_if(al_truthy(xa_air_rt_variadic_rt_p(nm)), [&]() { return int64_t{-1}; }, [&]() { return xa_list_len(xa_air_fn_params(fn)); });
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_sb_put(nm, al_list(nm, nullptr, arity), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_rt_reg_entry_aliases(xa_air_fn_attrs(fn), arity, _x_th_2);
    return xa_air_rt_build_fn_lbl_loop(al_tail(fns), _x_th_3);
  }
}

/// Returns the function-label map for the M4a core runtime plus the hand-assembled rt_gc_entry trampoline.
[[nodiscard]] AlVal xa_air_rt_core_fn_lbl_map() {
  const auto m0 = xa_air_rt_build_fn_lbl_loop(xa_air_mod_funcs(xa_air_rt_core_mod("x86-64")), AlMap{});
  return xa_sb_put("rt_gc_entry", al_list("rt_gc_entry", nullptr, int64_t{0}), m0);
}

/// Flattens the static (data ...) forms of core, W1 (num/data/sys), W2 (sb/par), and PAL in merge order: the data
/// prefix of `xa-air-rt-full-merged-forms`, built without touching any routine form.
[[nodiscard]] AlVal xa_air_rt_full_data_forms() {
  return xa_air_rt_full_data_forms_pal(xa_air_rt_pal_data());
}

/// `xa-air-rt-full-data-forms` over an already computed PAL data list (callers that also index the PAL labels).
[[nodiscard]] AlVal xa_air_rt_full_data_forms_pal(auto pal) {
  return xa_air_rt_flatten_data(
    al_list(
      xa_air_rt_core_data(),
      xa_air_rt_w1n_data(),
      xa_air_rt_w1d_data(),
      xa_air_rt_w1s_data(),
      xa_air_rt_w1f_data(),
      xa_air_rt_w1u_data(),
      xa_air_rt_w2s_data(),
      xa_air_rt_w2p_data(),
      pal
    ),
    nullptr
  );
}

/// Assembles and merges all static data and layered routines across core, W1 (num/data/sys), W2 (sb/par), and PAL.
[[nodiscard]] AlVal xa_air_rt_full_merged_forms() {
  const auto dlist = xa_air_rt_full_data_forms();
  const auto routine_lists = al_list(
    xa_air_rt_core_routines(),
    xa_air_rt_w1n_routines(),
    xa_air_rt_w1d_routines(),
    xa_air_rt_w1s_routines(),
    xa_air_rt_w1f_routines(),
    xa_air_rt_w1u_routines(),
    xa_air_rt_w2s_routines(),
    xa_air_rt_w2p_routines(),
    xa_air_rt_pal_routines()
  );
  const auto routines = xa_air_rt_merge_routine_groups(routine_lists, nullptr);
  return xa_append_fast(dlist, routines);
}

/// Adds the arch-specific hand-assembled trampolines (GC, closure call, try/unwind, clone, JIT, longjmp) to a label map.
[[nodiscard]] AlVal xa_air_rt_add_tramp_lbls(auto m) {
  [[maybe_unused]] const auto _x_th_1 = m;
  [[maybe_unused]] const auto _x_th_2 = xa_sb_put("rt_gc_entry", al_list("rt_gc_entry", nullptr, int64_t{0}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_sb_put("rt_call_clo", al_list("rt_call_clo", nullptr, int64_t{3}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_sb_put("rt_call_clo_vec", al_list("rt_call_clo_vec", nullptr, int64_t{2}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_sb_put("rt_b_xa_try", al_list("rt_b_xa_try", nullptr, int64_t{1}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_sb_put("rt_unwind_return", al_list("rt_unwind_return", nullptr, int64_t{1}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_sb_put("rt_clone_thread", al_list("rt_clone_thread", nullptr, int64_t{4}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_sb_put(
    "rt_jit_invoke_tramp",
    al_list("rt_jit_invoke_tramp", nullptr, int64_t{7}),
    _x_th_7
  );
  [[maybe_unused]] const auto _x_th_9 = xa_sb_put("rt_sb_longjmp", al_list("rt_sb_longjmp", nullptr, int64_t{1}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_sb_put(
    "rt_lib_run_init_on_tc",
    al_list("rt_lib_run_init_on_tc", nullptr, int64_t{1}),
    _x_th_9
  );
  [[maybe_unused]] const auto _x_th_11 = xa_sb_put("xa_init_program", al_list("xa_init_program", nullptr, int64_t{0}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_sb_put(
    "rt_sha256_blocks_shani",
    al_list("rt_sha256_blocks_shani", nullptr, int64_t{3}),
    _x_th_11
  );
  [[maybe_unused]] const auto _x_th_13 = xa_sb_put("rt_crc32c_hw", al_list("rt_crc32c_hw", nullptr, int64_t{3}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_sb_put(
    "rt_x64_detect_avx2_fma",
    al_list("rt_x64_detect_avx2_fma", nullptr, int64_t{0}),
    _x_th_13
  );
  [[maybe_unused]] const auto _x_th_15 = xa_sb_put(
    "rt_x64_detect_avx512vl_dq",
    al_list("rt_x64_detect_avx512vl_dq", nullptr, int64_t{0}),
    _x_th_14
  );
  [[maybe_unused]] const auto _x_th_16 = xa_sb_put(
    "rt_x64_detect_sse41",
    al_list("rt_x64_detect_sse41", nullptr, int64_t{0}),
    _x_th_15
  );
  [[maybe_unused]] const auto _x_th_17 = xa_sb_put(
    "rt_x64_detect_sha_ni",
    al_list("rt_x64_detect_sha_ni", nullptr, int64_t{0}),
    _x_th_16
  );
  [[maybe_unused]] const auto _x_th_18 = xa_sb_put(
    "rt_aead_hw_probe",
    al_list("rt_aead_hw_probe", nullptr, int64_t{1}),
    _x_th_17
  );
  [[maybe_unused]] const auto _x_th_19 = xa_sb_put(
    "rt_aead_aes128_ecb_hw",
    al_list("rt_aead_aes128_ecb_hw", nullptr, int64_t{1}),
    _x_th_18
  );
  [[maybe_unused]] const auto _x_th_20 = xa_sb_put(
    "rt_aead_aes_ecb_hw",
    al_list("rt_aead_aes_ecb_hw", nullptr, int64_t{1}),
    _x_th_19
  );
  [[maybe_unused]] const auto _x_th_21 = xa_sb_put(
    "rt_aead_aes128_cbcmac_hw",
    al_list("rt_aead_aes128_cbcmac_hw", nullptr, int64_t{1}),
    _x_th_20
  );
  [[maybe_unused]] const auto _x_th_22 = xa_sb_put(
    "rt_aead_aes128_ctr_hw",
    al_list("rt_aead_aes128_ctr_hw", nullptr, int64_t{1}),
    _x_th_21
  );
  [[maybe_unused]] const auto _x_th_23 = xa_sb_put(
    "rt_aead_aes128_gcm_hw",
    al_list("rt_aead_aes128_gcm_hw", nullptr, int64_t{1}),
    _x_th_22
  );
  [[maybe_unused]] const auto _x_th_24 = xa_sb_put(
    "rt_aead_aes256_gcm_hw",
    al_list("rt_aead_aes256_gcm_hw", nullptr, int64_t{1}),
    _x_th_23
  );
  [[maybe_unused]] const auto _x_th_25 = xa_sb_put(
    "rt_aead_chacha20_avx2",
    al_list("rt_aead_chacha20_avx2", nullptr, int64_t{1}),
    _x_th_24
  );
  [[maybe_unused]] const auto _x_th_26 = xa_sb_put(
    "rt_aead_chacha20_avx512",
    al_list("rt_aead_chacha20_avx512", nullptr, int64_t{1}),
    _x_th_25
  );
  [[maybe_unused]] const auto _x_th_27 = xa_sb_put(
    "rt_aead_aes256_gcm_siv_hw",
    al_list("rt_aead_aes256_gcm_siv_hw", nullptr, int64_t{1}),
    _x_th_26
  );
  [[maybe_unused]] const auto _x_th_28 = xa_sb_put(
    "rt_argon2_fill_block_avx512",
    al_list("rt_argon2_fill_block_avx512", nullptr, int64_t{4}),
    _x_th_27
  );
  [[maybe_unused]] const auto _x_th_29 = xa_sb_put(
    "rt_argon2_fill_block_avx2",
    al_list("rt_argon2_fill_block_avx2", nullptr, int64_t{4}),
    _x_th_28
  );
  [[maybe_unused]] const auto _x_th_30 = xa_sb_put(
    "rt_sha512_hw_probe",
    al_list("rt_sha512_hw_probe", nullptr, int64_t{1}),
    _x_th_29
  );
  [[maybe_unused]] const auto _x_th_31 = xa_sb_put(
    "rt_sha512_blocks_hw",
    al_list("rt_sha512_blocks_hw", nullptr, int64_t{4}),
    _x_th_30
  );
  [[maybe_unused]] const auto _x_th_32 = xa_sb_put(
    "rt_sha512_blocks_avx512",
    al_list("rt_sha512_blocks_avx512", nullptr, int64_t{4}),
    _x_th_31
  );
  [[maybe_unused]] const auto _x_th_33 = xa_sb_put("rt_pqc_hw_probe", al_list("rt_pqc_hw_probe", nullptr, int64_t{1}), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = xa_sb_put("rt_keccak4x_hw", al_list("rt_keccak4x_hw", nullptr, int64_t{2}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = xa_sb_put("rt_keccak1x_hw", al_list("rt_keccak1x_hw", nullptr, int64_t{2}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = xa_sb_put(
    "rt_keccak1x_avx512",
    al_list("rt_keccak1x_avx512", nullptr, int64_t{2}),
    _x_th_35
  );
  [[maybe_unused]] const auto _x_th_37 = xa_sb_put(
    "rt_keccak1x_absorb_avx512",
    al_list("rt_keccak1x_absorb_avx512", nullptr, int64_t{5}),
    _x_th_36
  );
  [[maybe_unused]] const auto _x_th_38 = xa_sb_put("rt_pqmul_avx2", al_list("rt_pqmul_avx2", nullptr, int64_t{6}), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = xa_sb_put("rt_ntt_avx2", al_list("rt_ntt_avx2", nullptr, int64_t{4}), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = xa_sb_put("rt_ecc_hw_probe", al_list("rt_ecc_hw_probe", nullptr, int64_t{1}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = xa_sb_put(
    "rt_fe25519_mul_hw",
    al_list("rt_fe25519_mul_hw", nullptr, int64_t{3}),
    _x_th_40
  );
  [[maybe_unused]] const auto _x_th_42 = xa_sb_put(
    "rt_fe25519_sq_hw",
    al_list("rt_fe25519_sq_hw", nullptr, int64_t{3}),
    _x_th_41
  );
  [[maybe_unused]] const auto _x_th_43 = xa_sb_put(
    "rt_p256_mont_mul_hw",
    al_list("rt_p256_mont_mul_hw", nullptr, int64_t{3}),
    _x_th_42
  );
  [[maybe_unused]] const auto _x_th_44 = xa_sb_put(
    "rt_p256_mont_sq_hw",
    al_list("rt_p256_mont_sq_hw", nullptr, int64_t{3}),
    _x_th_43
  );
  [[maybe_unused]] const auto _x_th_45 = xa_sb_put(
    "rt_fe25519_add_hw",
    al_list("rt_fe25519_add_hw", nullptr, int64_t{3}),
    _x_th_44
  );
  [[maybe_unused]] const auto _x_th_46 = xa_sb_put(
    "rt_fe25519_sub_hw",
    al_list("rt_fe25519_sub_hw", nullptr, int64_t{3}),
    _x_th_45
  );
  [[maybe_unused]] const auto _x_th_47 = xa_sb_put("rt_p256_add_hw", al_list("rt_p256_add_hw", nullptr, int64_t{3}), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = xa_sb_put("rt_p256_sub_hw", al_list("rt_p256_sub_hw", nullptr, int64_t{3}), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = xa_sb_put("rt_p256_dbl_hw", al_list("rt_p256_dbl_hw", nullptr, int64_t{2}), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = xa_sb_put("rt_p256_madd_hw", al_list("rt_p256_madd_hw", nullptr, int64_t{4}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = xa_sb_put(
    "rt_fe25519_ed_dbl_hw",
    al_list("rt_fe25519_ed_dbl_hw", nullptr, int64_t{3}),
    _x_th_50
  );
  [[maybe_unused]] const auto _x_th_52 = xa_sb_put(
    "rt_fe25519_ed_add_hw",
    al_list("rt_fe25519_ed_add_hw", nullptr, int64_t{4}),
    _x_th_51
  );
  [[maybe_unused]] const auto _x_th_53 = xa_sb_put(
    "rt_ecc_lookup_hw",
    al_list("rt_ecc_lookup_hw", nullptr, int64_t{5}),
    _x_th_52
  );
  [[maybe_unused]] const auto _x_th_54 = xa_sb_put(
    "rt_p384_mont_mul_hw",
    al_list("rt_p384_mont_mul_hw", nullptr, int64_t{3}),
    _x_th_53
  );
  [[maybe_unused]] const auto _x_th_55 = xa_sb_put(
    "rt_p384_mont_sq_hw",
    al_list("rt_p384_mont_sq_hw", nullptr, int64_t{3}),
    _x_th_54
  );
  [[maybe_unused]] const auto _x_th_56 = xa_sb_put("rt_p384_add_hw", al_list("rt_p384_add_hw", nullptr, int64_t{3}), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = xa_sb_put("rt_p384_sub_hw", al_list("rt_p384_sub_hw", nullptr, int64_t{3}), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = xa_sb_put(
    "rt_p384_lookup_hw",
    al_list("rt_p384_lookup_hw", nullptr, int64_t{4}),
    _x_th_57
  );
  [[maybe_unused]] const auto _x_th_59 = xa_sb_put(
    "rt_modexp_hw_probe",
    al_list("rt_modexp_hw_probe", nullptr, int64_t{1}),
    _x_th_58
  );
  [[maybe_unused]] const auto _x_th_60 = xa_sb_put("rt_mont_mul_hw", al_list("rt_mont_mul_hw", nullptr, int64_t{6}), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = xa_sb_put("rt_mont_sqr_hw", al_list("rt_mont_sqr_hw", nullptr, int64_t{6}), _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = xa_sb_put(
    "rt_mont_gather_hw",
    al_list("rt_mont_gather_hw", nullptr, int64_t{4}),
    _x_th_61
  );
  [[maybe_unused]] const auto _x_th_63 = xa_sb_put(
    "rt_mont_rmodn_hw",
    al_list("rt_mont_rmodn_hw", nullptr, int64_t{4}),
    _x_th_62
  );
  [[maybe_unused]] const auto _x_th_64 = xa_sb_put(
    "rt_ffi_bmi2_probe",
    al_list("rt_ffi_bmi2_probe", nullptr, int64_t{1}),
    _x_th_63
  );
  [[maybe_unused]] const auto _x_th_65 = xa_sb_put(
    "rt_ffi_leb128_dec_bmi2",
    al_list("rt_ffi_leb128_dec_bmi2", nullptr, int64_t{5}),
    _x_th_64
  );
  return xa_sb_put(
    "rt_ffi_leb128_enc_bmi2",
    al_list("rt_ffi_leb128_enc_bmi2", nullptr, int64_t{5}),
    _x_th_65
  );
}

/// True when `target` (string or target descriptor) uses x86-64 SysV ABI (where hand-assembled AEAD/ECC/ModExp HW leaves are linked).
[[nodiscard]] AlVal xa_air_rt_target_x64_sysv_p(auto target) {
  const auto ch = xa_air_rt_target_chain(target);
  return ((!(al_is_null(xa_air_rt_in_list_p("x86-64", ch)))) &&
    al_is_null(xa_air_rt_in_list_p("windows", ch)));
}

/// True when `target` is a non-Apple, non-Windows AArch64 target whose backend substitutes the hand-written
/// AESE/PMULL AEAD leaves (`xa_comp_aead_a64.aln`) for the `a64-aead-hw` stubs.
[[nodiscard]] AlVal xa_air_rt_target_a64_hw_aead_p(auto target) {
  const auto ch = xa_air_rt_target_chain(target);
  return ((!(al_is_null(xa_air_rt_in_list_p("aarch64", ch)))) &&
    al_is_null(xa_air_rt_in_list_p("windows", ch)) &&
    (!al_truthy(xa_air_rt_target_apple_p(target))));
}

/// True when `target` (string or target descriptor) uses x86-64 SysV ABI for BMI2 LEB128 HW leaves.
[[nodiscard]] AlVal xa_air_rt_target_x64_sysv_bmi2_p(auto target) {
  const auto ch = xa_air_rt_target_chain(target);
  return ((!(al_is_null(xa_air_rt_in_list_p("x86-64", ch)))) &&
    al_is_null(xa_air_rt_in_list_p("windows", ch)));
}

/// Assembles merged runtime forms for a specific target, layering Win32 PAL overrides and non-x64 HW stubs.
[[nodiscard]] AlVal xa_air_rt_full_merged_forms_for(auto target) {
  if (al_truthy(xa_air_rt_target_windows_p(target))) {
    const auto data_list = al_list(
      xa_air_rt_core_data(),
      xa_air_rt_w1n_data(),
      xa_air_rt_w1d_data(),
      xa_air_rt_w1s_data(),
      xa_air_rt_w1f_data(),
      xa_air_rt_w1u_data(),
      xa_air_rt_w2s_data(),
      xa_air_rt_w2p_data(),
      xa_air_rt_pal_data(),
      xa_air_rt_pal_win_data()
    );
    const auto routine_lists = al_list(
      xa_air_rt_core_routines(),
      xa_air_rt_w1n_routines(),
      xa_air_rt_w1d_routines(),
      xa_air_rt_w1d_aead_nonx64_stubs(),
      xa_air_rt_w1d_modexp_nonx64_stubs(),
      xa_air_rt_w1s_routines(),
      xa_air_rt_w1f_routines(),
      xa_air_rt_w1u_routines(),
      xa_air_rt_w2s_routines(),
      xa_air_rt_w2p_routines(),
      xa_air_rt_pal_routines(),
      xa_air_rt_pal_ffi_bmi2_nonx64_stubs(),
      xa_air_rt_pal_win_routines()
    );
    const auto dlist = xa_air_rt_flatten_data(data_list, nullptr);
    const auto routines = xa_air_rt_merge_routine_groups(routine_lists, nullptr);
    return xa_append_fast(dlist, routines);
  } else {
    const auto f0 = xa_air_rt_full_merged_forms();
    const auto f1 = [&]() -> AlVal {
      if (al_truthy(xa_air_rt_target_x64_sysv_p(target))) {
        return f0;
      } else if (al_truthy(xa_air_rt_target_a64_hw_aead_p(target))) {
        return xa_append_fast(
          xa_append_fast(f0, xa_air_rt_w1d_aead_a64_stubs()),
          xa_air_rt_w1d_modexp_nonx64_stubs()
        );
      } else {
        return xa_append_fast(
          xa_append_fast(f0, xa_air_rt_w1d_aead_nonx64_stubs()),
          xa_air_rt_w1d_modexp_nonx64_stubs()
        );
      }
    }();
    if (al_truthy(xa_air_rt_target_x64_sysv_bmi2_p(target))) {
      return f1;
    } else {
      return xa_append_fast(f1, xa_air_rt_pal_ffi_bmi2_nonx64_stubs());
    }
  }
}

/// Lowers the complete merged portable runtime (xa_rt_full) with effect inference for the requested target.
[[nodiscard]] AlVal xa_air_rt_full_mod(auto target) {
  return xa_air_rt_lower_mod("xa_rt_full", xa_air_rt_full_merged_forms_for(target), target);
}

/// Lowers the full runtime without effect fixup and pairs it with its complete function-label map.
[[nodiscard]] AlVal xa_air_rt_full_mod_and_lbl_map(auto target) {
  const auto rt_mod = xa_air_rt_lower_mod_opts(
    "xa_rt_full",
    xa_air_rt_full_merged_forms_for(target),
    target,
    nullptr
  );
  const auto lbl_map = xa_air_rt_add_tramp_lbls(xa_air_rt_build_fn_lbl_loop(xa_air_mod_funcs(rt_mod), AlMap{}));
  return al_cons(rt_mod, lbl_map);
}

/// Builds the function-label map directly from raw routine headers without paying full lowering cost.
[[nodiscard]] AlVal xa_air_rt_hdr_lbl_loop(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_equal(xa_air_rt_kw_str(al_head(f)), "routine")) {
      const auto hdr = xa_air_rt_parse_routine_hdr(f);
      const auto nm = al_nth(int64_t{0}, hdr);
      const auto params = al_nth(int64_t{1}, hdr);
      const auto attrs = al_nth(int64_t{3}, hdr);
      const auto arity = al_if(al_truthy(xa_air_rt_variadic_rt_p(nm)), [&]() { return int64_t{-1}; }, [&]() { return xa_list_len(params); });
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = xa_sb_put(nm, al_list(nm, nullptr, arity), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_air_rt_reg_entry_aliases(attrs, arity, _x_th_2);
      return xa_air_rt_hdr_lbl_loop(al_tail(forms), _x_th_3);
    } else {
      return xa_air_rt_hdr_lbl_loop(al_tail(forms), acc);
    }
  }
}

/// Returns the complete runtime + trampoline function-label map parsed directly from merged routine headers.
[[nodiscard]] AlVal xa_air_rt_full_fn_lbl_map() {
  return xa_air_rt_add_tramp_lbls(xa_air_rt_hdr_lbl_loop(xa_air_rt_full_merged_forms(), AlMap{}));
}

/// Populates the builtin-closure table mapping rt_clo_* labels to (target-fn-label arity) descriptors.
[[nodiscard]] AlVal xa_air_rt_bclo_add_specs(auto specs, auto m) {
  if (al_is_null(specs)) {
    return m;
  } else {
    const auto sp = al_head(specs);
    const auto sfx = al_nth(int64_t{0}, sp);
    const auto arity = al_nth(int64_t{1}, sp);
    const auto flbl = al_if(al_is_null(al_tail(al_tail(sp))), [&]() { return al_cat("rt_b_", sfx); }, [&]() { return al_nth(int64_t{2}, sp); });
    const auto clbl = al_cat("rt_clo_", sfx);
    return xa_air_rt_bclo_add_specs(al_tail(specs), xa_sb_put(clbl, al_list(flbl, arity), m));
  }
}

/// First half of the builtin-closure descriptor map (core, collections, strings, packed vectors, concurrency).
// local
[[nodiscard]] AlVal xa_air_rt_bclo_table_a() {
  const auto m0 = xa_air_rt_bclo_add_specs(
    sexp(
      sexp("cons", int64_t{2}),
      sexp("car", int64_t{1}),
      sexp("cdr", int64_t{1}),
      sexp("cadr", int64_t{1}),
      sexp("cddr", int64_t{1}),
      sexp("caar", int64_t{1}),
      sexp("cdar", int64_t{1}),
      sexp("list", int64_t{-1}),
      sexp("null", int64_t{1}),
      sexp("not", int64_t{1}),
      sexp("pairp", int64_t{1}),
      sexp("symbolp", int64_t{1}),
      sexp("stringp", int64_t{1}),
      sexp("numberp", int64_t{1}),
      sexp("functionp", int64_t{1}),
      sexp("eq", int64_t{2}),
      sexp("equal", int64_t{2}),
      sexp("append", int64_t{-1}),
      sexp("reverse", int64_t{1}),
      sexp("length", int64_t{1}),
      sexp("nth", int64_t{2}),
      sexp("elt", int64_t{2}),
      sexp("assoc", int64_t{2}),
      sexp("member", int64_t{2}),
      sexp("add", int64_t{-1}),
      sexp("sub", int64_t{-1}),
      sexp("mul", int64_t{-1}),
      sexp("div", int64_t{2}, "rt_div2"),
      sexp("mod", int64_t{2}, "rt_mod2"),
      sexp("lt", int64_t{2}),
      sexp("gt", int64_t{2}),
      sexp("le", int64_t{2}),
      sexp("ge", int64_t{2}),
      sexp("num_eq", int64_t{2}),
      sexp("string_length", int64_t{1}),
      sexp("string_ref", int64_t{2}),
      sexp("substring", int64_t{3}),
      sexp("string_append", int64_t{-1}),
      sexp("string_downcase", int64_t{1}),
      sexp("char_code", int64_t{1}),
      sexp("string_to_symbol", int64_t{1}),
      sexp("symbol_to_string", int64_t{1}),
      sexp("string_to_number", int64_t{1}),
      sexp("number_to_string", int64_t{1}),
      sexp("funcall", int64_t{-1}),
      sexp("apply", int64_t{-1}),
      sexp("read_file", int64_t{1}),
      sexp("write_file", int64_t{2}),
      sexp("write_stdout", int64_t{1}),
      sexp("read_line", int64_t{0}),
      sexp("cli_args", int64_t{0}),
      sexp("format_sexp", int64_t{1}),
      sexp("format_program", int64_t{1}),
      sexp("parse_lisp", int64_t{1}),
      sexp("print", int64_t{-1}),
      sexp("print_err", int64_t{-1}),
      sexp("xa_try", int64_t{1}),
      sexp("error", int64_t{-1}),
      sexp("vec", int64_t{-1}),
      sexp("vec_ref", int64_t{2}),
      sexp("vec_set", int64_t{3}),
      sexp("vec_len", int64_t{1}),
      sexp("vecp", int64_t{1}),
      sexp("make_map", int64_t{0}),
      sexp("map", int64_t{-1}, "rt_b_map_new"),
      sexp("map_get", int64_t{2}),
      sexp("map_put", int64_t{3}),
      sexp("map_has", int64_t{2}),
      sexp("map_del", int64_t{2}),
      sexp("map_len", int64_t{1}),
      sexp("map_keys", int64_t{1}),
      sexp("mapp", int64_t{1}),
      sexp("bytes_byte", int64_t{1}),
      sexp("bytes_u32", int64_t{1}),
      sexp("bytes_u64", int64_t{1}),
      sexp("bytes_concat", int64_t{1}),
      sexp("bytes_patch_u32", int64_t{3}),
      sexp("bytes_write_file", int64_t{3}),
      sexp("spawn", int64_t{2}),
      sexp("self", int64_t{0}),
      sexp("pidp", int64_t{1}),
      sexp("send", int64_t{2}),
      sexp("recv", int64_t{0}),
      sexp("recv_timeout", int64_t{1}),
      sexp("recv_mbox_raw", int64_t{1}),
      sexp("recv_deadline", int64_t{1}),
      sexp("recv_stash_put", int64_t{1}),
      sexp("recv_stash_take", int64_t{0}),
      sexp("monitor", int64_t{1}),
      sexp("node_listen", int64_t{2}),
      sexp("node_connect", int64_t{3}),
      sexp("make_pid", int64_t{2}),
      sexp("char_code_at", int64_t{2}),
      sexp("string_eq_at", int64_t{3}),
      sexp("string_find", int64_t{3}),
      sexp("string_join", int64_t{2}),
      sexp("xa_jit_call", int64_t{3}),
      sexp("xa_jit_sandbox", int64_t{-1}),
      sexp("fx_add", int64_t{2}),
      sexp("fx_sub", int64_t{-1}, "rt_b_fx_sub_v"),
      sexp("fx_mul", int64_t{2}),
      sexp("fx_div", int64_t{2}),
      sexp("fx_mod", int64_t{2}),
      sexp("fx_lt", int64_t{2}),
      sexp("fx_gt", int64_t{2}),
      sexp("fx_le", int64_t{2}),
      sexp("fx_ge", int64_t{2}),
      sexp("fx_eq", int64_t{2}),
      sexp("fxand", int64_t{2}),
      sexp("fxor", int64_t{2}),
      sexp("fxxor", int64_t{2}),
      sexp("fxshl", int64_t{2}),
      sexp("fxshr", int64_t{2}),
      sexp("sys_argv", int64_t{0}),
      sexp("sys_stat", int64_t{1}),
      sexp("sys_lstat", int64_t{1}),
      sexp("sys_readlink", int64_t{1}),
      sexp("sys_getcwd", int64_t{0}),
      sexp("append_file", int64_t{2}),
      sexp("sys_mkdir", int64_t{1}),
      sexp("sys_rename", int64_t{2}),
      sexp("sys_unlink", int64_t{1}),
      sexp("sys_time_ns", int64_t{0}),
      sexp("sys_wall_seconds", int64_t{0}),
      sexp("sys_readdir", int64_t{1}),
      sexp("sys_exec", int64_t{2}),
      sexp("proc_spawn", int64_t{1}),
      sexp("proc_write", int64_t{2}),
      sexp("proc_read_line", int64_t{1}),
      sexp("proc_wait", int64_t{1}),
      sexp("bytes_u32_at", int64_t{2}),
      sexp("bytes_u64_at", int64_t{2}),
      sexp("mmap_file", int64_t{1}),
      sexp("f64_vec_axpy", int64_t{3}),
      sexp("xa_jit_sandbox_stats", int64_t{-1}),
      sexp("unix_listen", int64_t{1}),
      sexp("unix_accept", int64_t{1}),
      sexp("unix_connect", int64_t{1}),
      sexp("unix_read_line_bounded", int64_t{3}),
      sexp("unix_read_line", int64_t{1}),
      sexp("unix_write_bounded", int64_t{3}),
      sexp("unix_write", int64_t{2}),
      sexp("unix_close", int64_t{1}),
      sexp("write_elf_raw", int64_t{2}),
      sexp("shm_ring_attach", int64_t{1}),
      sexp("shm_ring_call", int64_t{3}),
      sexp("shm_ring_close", int64_t{1})
    ),
    AlMap{}
  );
  return xa_air_rt_bclo_add_specs(
    sexp(
      sexp("bytes_skip_ws", int64_t{2}),
      sexp("bytes_scan_atom", int64_t{2}),
      sexp("bytes_find_byte", int64_t{3}),
      sexp("bytes_find_non_ascii", int64_t{2}),
      sexp("bytes_find_html_special", int64_t{2}),
      sexp("bytes_find_byte_in", int64_t{4}),
      sexp("bytes_find_json_special", int64_t{3}),
      sexp("bytes_skip_json_ws", int64_t{3}),
      sexp("strbuf_new", int64_t{1}),
      sexp("strbufp", int64_t{1}),
      sexp("strbuf_len", int64_t{1}),
      sexp("strbuf_to_str", int64_t{1}),
      sexp("strbuf_clear", int64_t{1}),
      sexp("strbuf_push_byte", int64_t{2}),
      sexp("strbuf_push_str", int64_t{2}),
      sexp("strbuf_push_i64", int64_t{2}),
      sexp("strbuf_push_slice", int64_t{4}),
      sexp("strbuf_push_backref", int64_t{3}),
      sexp("bytes_i64_at", int64_t{2}),
      sexp("slice", int64_t{3}),
      sexp("slicep", int64_t{1}),
      sexp("slice_len", int64_t{1}),
      sexp("slice_ref", int64_t{2}),
      sexp("slice_to_string", int64_t{1}),
      sexp("slice_to_symbol", int64_t{1}),
      sexp("slice_eq", int64_t{2}),
      sexp("map_from_pairs", int64_t{1}),
      sexp("map_merge", int64_t{2}),
      sexp("map_fold", int64_t{3}),
      sexp("f64_vec_from_list", int64_t{1}),
      sexp("f64_vec_len", int64_t{1}),
      sexp("f64_vec_ref", int64_t{2}),
      sexp("f64_vec_dot", int64_t{2}),
      sexp("f64", int64_t{1}),
      sexp("f64_to_int", int64_t{1}),
      sexp("f64_to_str", int64_t{1}),
      sexp("f64p", int64_t{1}),
      sexp("f64_add", int64_t{2}),
      sexp("f64_sub", int64_t{2}),
      sexp("f64_mul", int64_t{2}),
      sexp("f64_div", int64_t{2}),
      sexp("f64_sqrt", int64_t{1}),
      sexp("f64_floor", int64_t{1}),
      sexp("f64_ceil", int64_t{1}),
      sexp("f64_trunc", int64_t{1}),
      sexp("f64_lt", int64_t{2}),
      sexp("f64_gt", int64_t{2}),
      sexp("f64_eq", int64_t{2}),
      sexp("pmap", int64_t{2}),
      sexp("len", int64_t{1}),
      sexp("at", int64_t{2}),
      sexp("put", int64_t{3}),
      sexp("str", int64_t{1}),
      sexp("sym", int64_t{1}),
      sexp("int", int64_t{1}),
      sexp("i64_vecp", int64_t{1}),
      sexp("i64_vec_len", int64_t{1}),
      sexp("i64_vec_make", int64_t{2}),
      sexp("i64_vec_from_list", int64_t{1}),
      sexp("i64_vec_ref", int64_t{2}),
      sexp("i64_vec_set", int64_t{3}),
      sexp("i64_vec_sum", int64_t{1}),
      sexp("f64_vec_add", int64_t{2}),
      sexp("f64_vec_mul", int64_t{2}),
      sexp("f64_vec_scale", int64_t{2}),
      sexp("f64_vec_sum", int64_t{1}),
      sexp("f64_vec_set", int64_t{3}),
      sexp("f32_vec_make", int64_t{2}),
      sexp("f32_vec_from_list", int64_t{1}),
      sexp("f32_vecp", int64_t{1}),
      sexp("f64_vecp", int64_t{1}),
      sexp("f32_vec_len", int64_t{1}),
      sexp("f32_vec_ref", int64_t{2}),
      sexp("f32_vec_set", int64_t{3}),
      sexp("f32_vec_dot", int64_t{2}),
      sexp("f32_vec_add", int64_t{2}),
      sexp("f32_vec_scale", int64_t{2}),
      sexp("f32_vec_sum", int64_t{1}),
      sexp("i32_vec_make", int64_t{2}),
      sexp("i32_vec_from_list", int64_t{1}),
      sexp("i32_vecp", int64_t{1}),
      sexp("i32_vec_len", int64_t{1}),
      sexp("i32_vec_ref", int64_t{2}),
      sexp("i32_vec_set", int64_t{3}),
      sexp("i32_vec_add", int64_t{2}),
      sexp("i32_vec_dot", int64_t{2}),
      sexp("i32_vec_sum", int64_t{1}),
      sexp("i32_vec_argon2_fill_block", int64_t{7}),
      sexp("i32_vec_vp8l_xform", int64_t{6}),
      sexp("i32_vec_jpeg_idct8x8", int64_t{5}),
      sexp("i64_vec_jpeg_fdct8x8", int64_t{7}),
      sexp("u8_vec_make", int64_t{2}),
      sexp("u8_vec_from_list", int64_t{1}),
      sexp("u8_vecp", int64_t{1}),
      sexp("u8_vec_len", int64_t{1}),
      sexp("u8_vec_ref", int64_t{2}),
      sexp("u8_vec_set", int64_t{3}),
      sexp("u8_vec_find", int64_t{3}),
      sexp("u8_vec_copy_str", int64_t{3}),
      sexp("u8_vec_copy_str_2d", int64_t{5}),
      sexp("u8_vec_blit_2d", int64_t{8}),
      sexp("u8_vec_u16_at", int64_t{2}),
      sexp("u8_vec_u32_at", int64_t{2}),
      sexp("u8_vec_u56_at", int64_t{2}),
      sexp("u8_vec_set_u16", int64_t{3}),
      sexp("u8_vec_set_u32", int64_t{3}),
      sexp("u8_vec_set_u56", int64_t{3}),
      sexp("u8_vec_copy", int64_t{5}),
      sexp("u8_vec_fill", int64_t{4}),
      sexp("u8_vec_eq_range", int64_t{5}),
      sexp("u8_vec_byte_op", int64_t{8}),
      sexp("u8_vec_lut256", int64_t{6}),
      sexp("u8_vec_swizzle4", int64_t{6}),
      sexp("u8_vec_deinterleave", int64_t{7}),
      sexp("u8_vec_interleave", int64_t{7}),
      sexp("u8_vec_macc_u8", int64_t{8}),
      sexp("u8_vec_resample_h", int64_t{8}),
      sexp("u8_vec_resample_v16", int64_t{8}),
      sexp("u8_vec_png_unfilter_row", int64_t{9}),
      sexp("u8_vec_vp8_lpf", int64_t{6}),
      sexp("u8_vec_sum", int64_t{1}),
      sexp("pmap_vec", int64_t{2}),
      sexp("pfold", int64_t{4}),
      sexp("par_run", int64_t{1}),
      sexp("future", int64_t{1}),
      sexp("force", int64_t{1}),
      sexp("futurep", int64_t{1}),
      sexp("sha256", int64_t{1}),
      sexp("hmac_sha256", int64_t{2}),
      sexp("xa_jit_sandbox_isolated", int64_t{-1})
    ),
    m0
  );
}

/// Second half of the builtin-closure descriptor map (FFI, fd/uring, SIMD kernels, crypto, word and vecx builtins).
// local
[[nodiscard]] AlVal xa_air_rt_bclo_table_b(auto m1) {
  [[maybe_unused]] const auto _x_th_1 = m1;
  [[maybe_unused]] const auto _x_th_2 = xa_air_rt_bclo_add_specs(
    sexp(
      sexp("ffi_ptr_add", int64_t{2}, "rt_ffi_ptr_add"),
      sexp("ffi_read_bytes", int64_t{2}, "rt_ffi_read_bytes"),
      sexp("ffi_write_bytes", int64_t{3}, "rt_ffi_write_bytes"),
      sexp("ffi_read_str", int64_t{2}, "rt_ffi_read_str"),
      sexp("ffi_read_cstr", int64_t{2}, "rt_ffi_read_cstr"),
      sexp("ffi_read_i64", int64_t{2}, "rt_ffi_read_i64"),
      sexp("ffi_read_i64_fx", int64_t{2}, "rt_ffi_read_i64_fx"),
      sexp("ffi_write_i64", int64_t{3}, "rt_ffi_write_i64"),
      sexp("ffi_read_i32", int64_t{2}, "rt_ffi_read_i32"),
      sexp("ffi_read_u32", int64_t{2}, "rt_ffi_read_u32"),
      sexp("ffi_write_i32", int64_t{3}, "rt_ffi_write_i32"),
      sexp("ffi_read_f64", int64_t{2}, "rt_ffi_read_f64"),
      sexp("ffi_read_f32", int64_t{2}, "rt_ffi_read_f32"),
      sexp("ffi_write_f64", int64_t{3}, "rt_ffi_write_f64"),
      sexp("ffi_write_f32", int64_t{3}, "rt_ffi_write_f32"),
      sexp("ffi_read_u32_be", int64_t{2}, "rt_ffi_read_u32_be"),
      sexp("ffi_write_u32_be", int64_t{3}, "rt_ffi_write_u32_be"),
      sexp("ffi_read_u64_be", int64_t{2}, "rt_ffi_read_u64_be"),
      sexp("ffi_write_u64_be", int64_t{3}, "rt_ffi_write_u64_be"),
      sexp("ffi_read_u8", int64_t{2}, "rt_ffi_read_u8"),
      sexp("ffi_write_u8", int64_t{3}, "rt_ffi_write_u8"),
      sexp("ffi_memcpy", int64_t{3}, "rt_ffi_memcpy"),
      sexp("ffi_memset", int64_t{3}, "rt_ffi_memset"),
      sexp("ffi_find_json_special", int64_t{3}, "rt_ffi_find_json_special"),
      sexp("ffi_skip_json_ws", int64_t{3}, "rt_ffi_skip_json_ws"),
      sexp("ffi_span_eq", int64_t{3}, "rt_ffi_span_eq"),
      sexp("ffi_copy_at", int64_t{5}, "rt_ffi_copy_at"),
      sexp("ffi_scan_copy_json_str", int64_t{6}, "rt_ffi_scan_copy_json_str"),
      sexp("ffi_parse_i64_to", int64_t{5}, "rt_ffi_parse_i64_to"),
      sexp("ffi_parse_f64_to", int64_t{5}, "rt_ffi_parse_f64_to"),
      sexp("ffi_memeq", int64_t{5}, "rt_ffi_memeq"),
      sexp("ffi_read_leb128_to", int64_t{5}, "rt_ffi_read_leb128_to"),
      sexp("ffi_read_zigzag_to", int64_t{5}, "rt_ffi_read_zigzag_to"),
      sexp("ffi_read_zigzag_array", int64_t{5}, "rt_ffi_read_zigzag_array"),
      sexp("ffi_write_leb128", int64_t{4}, "rt_ffi_write_leb128"),
      sexp("ffi_write_zigzag", int64_t{4}, "rt_ffi_write_zigzag"),
      sexp("ffi_write_zigzag_from", int64_t{5}, "rt_ffi_write_zigzag_from"),
      sexp("ffi_write_zigzag_array", int64_t{5}, "rt_ffi_write_zigzag_array"),
      sexp("ffi_write_i64_dec", int64_t{4}, "rt_ffi_write_i64_dec"),
      sexp("ffi_read_f64_vec", int64_t{2}, "rt_ffi_read_f64_vec"),
      sexp("ffi_read_f64_vec_into", int64_t{3}, "rt_ffi_read_f64_vec_into"),
      sexp("ffi_write_f64_vec", int64_t{3}, "rt_ffi_write_f64_vec"),
      sexp("ffi_read_i64_vec", int64_t{2}, "rt_ffi_read_i64_vec"),
      sexp("ffi_write_i64_vec", int64_t{3}, "rt_ffi_write_i64_vec"),
      sexp("ffi_f64_dot_ptr", int64_t{3}, "rt_ffi_f64_dot_ptr"),
      sexp("ffi_f64_dot_norm_ptr", int64_t{3}, "rt_ffi_f64_dot_norm_ptr"),
      sexp("ffi_alloc_buf", int64_t{1}, "rt_ffi_alloc_buf"),
      sexp("ffi_free_buf", int64_t{2}, "rt_ffi_free_buf"),
      sexp("ffi_state_get", int64_t{0}, "rt_ffi_state_get"),
      sexp("ffi_state_set", int64_t{1}, "rt_ffi_state_set"),
      sexp("ffi_handle_new", int64_t{1}, "rt_ffi_handle_new"),
      sexp("ffi_handle_get", int64_t{1}, "rt_ffi_handle_get"),
      sexp("ffi_handle_set", int64_t{2}, "rt_ffi_handle_set"),
      sexp("ffi_handle_take", int64_t{1}, "rt_ffi_handle_take"),
      sexp("ffi_handle_put", int64_t{2}, "rt_ffi_handle_put"),
      sexp("ffi_handle_poison", int64_t{1}, "rt_ffi_handle_poison"),
      sexp("ffi_handle_free", int64_t{1}, "rt_ffi_handle_free"),
      sexp("ffi_handle_valid_p", int64_t{1}, "rt_ffi_handle_valid_p"),
      sexp("ffi_ext_bytes_wrap", int64_t{1}, "rt_ffi_ext_bytes_wrap"),
      sexp("ext_bytes_p", int64_t{1}, "rt_ext_bytes_p"),
      sexp("ext_bytes_from_str", int64_t{1}, "rt_ext_bytes_from_str"),
      sexp("ext_bytes_len", int64_t{1}, "rt_ext_bytes_len"),
      sexp("mut_bytes_p", int64_t{1}, "rt_mut_bytes_p"),
      sexp("mut_bytes_len", int64_t{1}, "rt_mut_bytes_len"),
      sexp("mut_bytes_u8_at", int64_t{2}, "rt_mut_bytes_u8_at"),
      sexp("mut_bytes_u16_at", int64_t{2}, "rt_mut_bytes_u16_at"),
      sexp("mut_bytes_u32_at", int64_t{2}, "rt_mut_bytes_u32_at"),
      sexp("mut_bytes_i64_at", int64_t{2}, "rt_mut_bytes_i64_at"),
      sexp("mut_bytes_set_u8", int64_t{3}, "rt_mut_bytes_set_u8"),
      sexp("mut_bytes_set_u16", int64_t{3}, "rt_mut_bytes_set_u16"),
      sexp("mut_bytes_set_u32", int64_t{3}, "rt_mut_bytes_set_u32"),
      sexp("mut_bytes_set_i64", int64_t{3}, "rt_mut_bytes_set_i64"),
      sexp("mut_bytes_fill", int64_t{4}, "rt_mut_bytes_fill"),
      sexp("mut_bytes_copy_from", int64_t{5}, "rt_mut_bytes_copy_from"),
      sexp("mut_bytes_swizzle4", int64_t{6}, "rt_mut_bytes_swizzle4"),
      sexp("mut_bytes_color_conv", int64_t{9}, "rt_mut_bytes_color_conv"),
      sexp("mut_bytes_png_unfilter", int64_t{9}, "rt_mut_bytes_png_unfilter"),
      sexp("mut_bytes_yuv420_to_rgba", int64_t{9}, "rt_mut_bytes_yuv420_to_rgba"),
      sexp("ext_bytes_u8_at", int64_t{2}, "rt_ext_bytes_u8_at"),
      sexp("ext_bytes_u16_at", int64_t{2}, "rt_ext_bytes_u16_at"),
      sexp("ext_bytes_u32_at", int64_t{2}, "rt_ext_bytes_u32_at"),
      sexp("ext_bytes_i64_at", int64_t{2}, "rt_ext_bytes_i64_at"),
      sexp("ext_bytes_u64_at", int64_t{2}, "rt_ext_bytes_u64_at"),
      sexp("ext_bytes_slice", int64_t{3}, "rt_ext_bytes_slice"),
      sexp("ext_bytes_to_str", int64_t{3}, "rt_ext_bytes_to_str"),
      sexp("ext_bytes_crc32c", int64_t{4}, "rt_ext_bytes_crc32c"),
      sexp("ext_bytes_eq", int64_t{2}, "rt_ext_bytes_eq"),
      sexp("ext_bytes_eq_str_at", int64_t{3}, "rt_ext_bytes_eq_str_at"),
      sexp("ext_bytes_cmp_str_range", int64_t{4}, "rt_ext_bytes_cmp_str_range"),
      sexp("ext_bytes_f32_dot_at", int64_t{4}, "rt_ext_bytes_f32_dot_at"),
      sexp("ext_bytes_f32_l2_at", int64_t{4}, "rt_ext_bytes_f32_l2_at"),
      sexp("ext_bytes_f32_certify_slab", int64_t{5}, "rt_b_ext_bytes_f32_certify_slab"),
      sexp("ffi_secret_alloc", int64_t{1}, "rt_ffi_secret_alloc"),
      sexp("ffi_zeroize", int64_t{2}, "rt_ffi_zeroize"),
      sexp("sys_fd_read_ptr", int64_t{3}),
      sexp("sys_fd_read_exact_ptr", int64_t{3}),
      sexp("sys_fd_write_ptr", int64_t{3}),
      sexp("sys_fd_read_bytes", int64_t{2}),
      sexp("sys_fd_write_bytes", int64_t{4})
    ),
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xa_air_rt_bclo_add_specs(
    sexp(
      sexp("fd_open", int64_t{3}),
      sexp("fd_close", int64_t{1}),
      sexp("fd_size", int64_t{1}),
      sexp("fd_pread", int64_t{3}),
      sexp("fd_pwrite", int64_t{3}),
      sexp("fd_write_append", int64_t{2}),
      sexp("fd_pread_u8", int64_t{3}),
      sexp("fd_pwrite_u8", int64_t{5}),
      sexp("fd_fdatasync", int64_t{1}),
      sexp("fd_ftruncate", int64_t{2}),
      sexp("fd_fallocate", int64_t{3}),
      sexp("fd_fallocate_keep_size", int64_t{3}),
      sexp("fd_pwrite_u8_slice", int64_t{5}, "rt_b_fd_pwrite_u8"),
      sexp("crc32c_u8_vec", int64_t{4}),
      sexp("crc32c_str", int64_t{4}),
      sexp("crc32_ieee_u8_vec", int64_t{4}),
      sexp("crc32_ieee_str", int64_t{4}),
      sexp("adler32_update", int64_t{4}),
      sexp("adler32_combine", int64_t{3}),
      sexp("fd_fsync_dir", int64_t{1}),
      sexp("fd_flock", int64_t{2}),
      sexp("fd_mmap_ro", int64_t{3}),
      sexp("fd_munmap", int64_t{1}),
      sexp("fd_mmap_len", int64_t{1}),
      sexp("fd_mmap_read_u8", int64_t{3}),
      sexp("fd_mmap_read_i64", int64_t{2}),
      sexp("fd_mmap_read_i64_vec", int64_t{3}),
      sexp("fd_mmap_read_f64_vec", int64_t{3}),
      sexp("fd_mmap_read_i32_vec", int64_t{3}),
      sexp("fd_mmap_read_f32_vec", int64_t{3}),
      sexp("bytes_crc32c", int64_t{3}),
      sexp("bytes_to_i64_vec", int64_t{3}),
      sexp("bytes_to_f64_vec", int64_t{3}),
      sexp("bytes_to_i32_vec", int64_t{3}),
      sexp("bytes_to_f32_vec", int64_t{3}),
      sexp("bytes_from_tvec", int64_t{3}),
      sexp("i32_vec_filter_range", int64_t{5}),
      sexp("f64_vec_filter_sel", int64_t{5}),
      sexp("i32_vec_hist", int64_t{4}),
      sexp("f64_vec_scatter_add", int64_t{5}),
      sexp("i64_vec_radix_part8", int64_t{4}),
      sexp("i32_vec_pack_cond", int64_t{7}),
      sexp("i64_vec_count_distinct_sel", int64_t{2}),
      sexp("i64_vec_hash_sum", int64_t{4}),
      sexp("f64_vec_mul_add1", int64_t{3}),
      sexp("f64_vec_scatter_add2", int64_t{6}),
      sexp("i32_vec_filter_sel", int64_t{4}),
      sexp("f64_vec_dot_sel", int64_t{3}),
      sexp("i32_vec_mask_range", int64_t{5}),
      sexp("f64_vec_mask_filter", int64_t{6}),
      sexp("f64_vec_mask_dot", int64_t{4}),
      sexp("f32_vec_dot_batch", int64_t{8}),
      sexp("f32_vec_dot_rows", int64_t{7}),
      sexp("f32_vec_dot_at", int64_t{5}),
      sexp("ext_bytes_f32_dot_batch", int64_t{9}),
      sexp("ext_bytes_f32_beam_search", int64_t{4}),
      sexp("f64_beam_reset", int64_t{4}),
      sexp("f64_beam_merge", int64_t{7}),
      sexp("f64_beam_pop", int64_t{2}),
      sexp("f64_beam_sort", int64_t{3}),
      sexp("f32_vec_rng_select", int64_t{10}),
      sexp("f32_beam_step", int64_t{10}),
      sexp("f32_beam_search", int64_t{10}),
      sexp("u8_vec_hamming_rows", int64_t{6}),
      sexp("u8_vec_adc_rows", int64_t{6}),
      sexp("uring_probe", int64_t{0}),
      sexp("uring_batch_pwrite_sync", int64_t{4}),
      sexp("uring_batch_pread_u8", int64_t{3}),
      sexp("uring_open", int64_t{1}),
      sexp("uring_close", int64_t{1}),
      sexp("uring_ring_pwrite_sync", int64_t{5}),
      sexp("uring_ring_pread_u8", int64_t{4})
    ),
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xa_air_rt_bclo_add_specs(
    sexp(
      sexp("bytes_u16_at", int64_t{2}),
      sexp("bytes_u56_at", int64_t{2}),
      sexp("bytes_u16be_at", int64_t{2}),
      sexp("bytes_u32be_at", int64_t{2}),
      sexp("fxmulhi", int64_t{2}),
      sexp("strbuf_push_u16", int64_t{2}),
      sexp("strbuf_push_u32", int64_t{2}),
      sexp("strbuf_push_u56", int64_t{2}),
      sexp("strbuf_push_u64", int64_t{2}),
      sexp("bytes_f64_at", int64_t{2}),
      sexp("bytes_f32_at", int64_t{2}),
      sexp("bytes_f64be_at", int64_t{2}),
      sexp("f64_vec_make", int64_t{2}),
      sexp("vec_make", int64_t{2}),
      sexp("bytes_ascii_upcase", int64_t{1}),
      sexp("bytes_ascii_downcase", int64_t{1}),
      sexp("bytes_xxh32", int64_t{4}),
      sexp("bytes_xxh64", int64_t{4}),
      sexp("bytes_xxh64_low", int64_t{4}),
      sexp("bytes_aes128_ecb_block", int64_t{2}),
      sexp("bytes_aes256_ecb_block", int64_t{2}),
      sexp("bytes_aes128_ecb_decrypt_block", int64_t{2}),
      sexp("bytes_aes256_ecb_decrypt_block", int64_t{2}),
      sexp("bytes_aes128_cbc_mac", int64_t{3}),
      sexp("bytes_aes128_ctr32be", int64_t{3}),
      sexp("bytes_aes128_gcm_seal", int64_t{4}),
      sexp("bytes_aes128_gcm_open", int64_t{4}),
      sexp("bytes_aes256_gcm_seal", int64_t{4}),
      sexp("bytes_aes256_gcm_open", int64_t{4}),
      sexp("bytes_aes128_gcm_seal_iv", int64_t{4}),
      sexp("bytes_aes128_gcm_open_iv", int64_t{4}),
      sexp("bytes_aes256_gcm_seal_iv", int64_t{4}),
      sexp("bytes_aes256_gcm_open_iv", int64_t{4}),
      sexp("bytes_chacha20_poly1305_seal", int64_t{4}),
      sexp("bytes_chacha20_poly1305_open", int64_t{4}),
      sexp("secret_slot_from_ffi", int64_t{2}),
      sexp("secret_slot_aead_seal_into", int64_t{7}),
      sexp("secret_slot_aead_open_into", int64_t{7}),
      sexp("bytes_sha256_midstate", int64_t{1}),
      sexp("bytes_sha256_from_midstate", int64_t{5}),
      sexp("bytes_sha256_slice", int64_t{4}),
      sexp("bytes_sha512", int64_t{1}),
      sexp("bytes_sha384", int64_t{1}),
      sexp("bytes_sha1", int64_t{1}),
      sexp("bytes_hmac_sha1", int64_t{2}),
      sexp("bytes_hmac_sha256_init", int64_t{1}),
      sexp("bytes_hmac_sha256_mac", int64_t{2}),
      sexp("bytes_blake2b", int64_t{3}),
      sexp("bytes_blake2b_param", int64_t{5}),
      sexp("bytes_modexp_ct", int64_t{3}),
      sexp("bytes_keccak_f1600", int64_t{1}),
      sexp("bytes_keccak_absorb", int64_t{3}),
      sexp("bytes_keccak_sponge", int64_t{4}),
      sexp("i64_vec_ntt", int64_t{4}),
      sexp("bytes_keccak_f1600_4x", int64_t{1}),
      sexp("bytes_keccak_xof4x", int64_t{4}),
      sexp("i64_vec_pqmul", int64_t{4}),
      sexp("i64_vec_ecc", int64_t{4}),
      sexp("strbuf_push_f64", int64_t{2}),
      sexp("strbuf_push_f32", int64_t{2}),
      sexp("f64_to_bits", int64_t{1}),
      sexp("bits_to_f64", int64_t{1}),
      sexp("i64_popcnt", int64_t{1}),
      sexp("i64_ctz", int64_t{1}),
      sexp("i64_clz", int64_t{1}),
      sexp("f64_fma", int64_t{3}),
      sexp("f32_fma", int64_t{3}),
      sexp("f16_bits_to_f32", int64_t{1}),
      sexp("f32_to_f16_bits", int64_t{1}),
      sexp("vecx_append", int64_t{2}),
      sexp("vecx_push", int64_t{2}),
      sexp("vecx_sub", int64_t{3}),
      sexp("vecx_take", int64_t{2}),
      sexp("vecx_drop", int64_t{2}),
      sexp("vecx_tail", int64_t{1})
    ),
    _x_th_3
  );
  return xa_air_rt_bclo_add_specs(xa_word_u64_bclo_specs(), _x_th_4);
}

/// Returns the complete map of first-class builtin closure descriptors (rt_clo_*) emitted on demand.
[[nodiscard]] AlVal xa_air_rt_bclo_table() {
  return xa_air_rt_bclo_table_b(xa_air_rt_bclo_table_a());
}

/// Proven result kind of the f32 gather-dot, f64 beam, beam-step and diversity-selection runtime builtins (copying
/// and in-place forms), else nil.
[[nodiscard]] AlVal xa_air_rt_simd_fact(auto rtn) {
  if (al_equal(rtn, "rt_b_f32_vec_dot_at") ||
    al_equal(rtn, "rt_ext_bytes_f32_dot_at") ||
    al_equal(rtn, "rt_ext_bytes_f32_l2_at")) {
    return al_list("kind", "f64");
  } else if (al_equal(rtn, "rt_b_f32_vec_rng_select") || al_equal(rtn, "rt_fbip_f32_vec_rng_select")) {
    return al_list("kind", "i32-vec");
  } else if (al_equal(rtn, "rt_b_f32_vec_dot_batch") ||
    al_equal(rtn, "rt_fbip_f32_vec_dot_batch") ||
    al_equal(rtn, "rt_b_ext_bytes_f32_dot_batch") ||
    al_equal(rtn, "rt_fbip_ext_bytes_f32_dot_batch") ||
    al_equal(rtn, "rt_b_ext_bytes_f32_beam_search") ||
    al_equal(rtn, "rt_fbip_ext_bytes_f32_beam_search") ||
    al_equal(rtn, "rt_b_f32_vec_dot_rows") ||
    al_equal(rtn, "rt_fbip_f32_vec_dot_rows") ||
    al_string_eq_at(rtn, int64_t{0}, "rt_b_f64_beam_") ||
    al_string_eq_at(rtn, int64_t{0}, "rt_fbip_f64_beam_") ||
    al_equal(rtn, "rt_b_f32_beam_step") ||
    al_equal(rtn, "rt_fbip_f32_beam_step") ||
    al_equal(rtn, "rt_b_f32_beam_search") ||
    al_equal(rtn, "rt_fbip_f32_beam_search") ||
    al_equal(rtn, "rt_b_u8_vec_hamming_rows") ||
    al_equal(rtn, "rt_fbip_u8_vec_hamming_rows") ||
    al_equal(rtn, "rt_b_u8_vec_adc_rows") ||
    al_equal(rtn, "rt_fbip_u8_vec_adc_rows")) {
    return al_list("kind", "f64-vec");
  } else {
    return nullptr;
  }
}

/// Checks whether a string label is a fresh rt_clo_* entry in tbl (rejecting non-'r' prefixes before hashing).
[[nodiscard]] AlVal xa_air_rt_new_bclo_p(auto lbl, auto tbl, auto seen) {
  return al_and(
    (al_len(lbl) >= int64_t{7}),
    [&]() -> AlVal {
      return al_and(
        (al_at_c<0>(lbl) == int64_t{114}),
        [&]() -> AlVal {
          return al_and(
            al_string_eq_at(lbl, int64_t{0}, "rt_clo_"),
            [&]() -> AlVal {
              return al_and(
                xa_sb_has_p(lbl, tbl),
                [&]() -> AlVal {
                  return (!(al_truthy(xa_sb_has_p(lbl, seen))));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Records a referenced builtin closure label once if present in the builtin-closure table. Every table key
/// starts with "rt_clo_", so a non-allocating prefix test rejects all other strings before any hashing.
[[nodiscard]] AlVal xa_air_rt_add_bclo(auto lbl, auto tbl, auto seen, auto acc) {
  if (al_is_str(lbl) && al_truthy(xa_air_rt_new_bclo_p(lbl, tbl, seen))) {
    return al_cons(xa_sb_put(lbl, true, seen), al_cons(lbl, acc));
  } else {
    return al_cons(seen, acc);
  }
}

/// Resolves a __xa_b_* or builtin name from h.clo.new to its canonical rt_clo_* label.
[[nodiscard]] AlVal xa_air_rt_resolve_clo_lbl(auto cname) {
  const auto subnm = [&]() -> AlVal {
    if ((al_len(cname) >= int64_t{7}) &&
      al_equal(al_sub(cname, int64_t{0}, int64_t{7}), "__xa_b_")) {
      return al_sub(cname, int64_t{7}, al_len(cname));
    } else {
      return cname;
    }
  }();
  const auto bi = xa_builtin_info(subnm);
  if (!al_is_null(bi)) {
    return al_nth(int64_t{2}, bi);
  } else {
    return cname;
  }
}

/// Pushes vector elements onto an iterative scan stack for S-expression builtin-closure discovery.
[[nodiscard]] AlVal xa_air_rt_push_vec_elems(auto v, auto i, auto n, auto stk) {
  if (i >= n) {
    return stk;
  } else {
    return xa_air_rt_push_vec_elems(v, al_fx_add(i, int64_t{1}), n, al_cons(al_at(v, i), stk));
  }
}

/// Fast-rejects the common AIR operand tag symbols so symbol-to-string is never called on them during scanning.
[[nodiscard]] AlVal xa_air_rt_air_tag_sym_p(auto x) {
  return (al_eq(x, al_sym("var")) ||
    al_eq(x, al_sym("imm-i")) ||
    al_eq(x, al_sym("imm-sym")) ||
    al_eq(x, al_sym("imm-f")) ||
    al_eq(x, al_sym("imm-b")) ||
    al_eq(x, al_sym("type")) ||
    al_eq(x, al_sym("blk")));
}

/// Walks a list spine and deferred work stack without allocating cons cells for list traversal or 2-element AIR
/// operands, preserving exact left-to-right pair order and right-to-left vector element order with compact code.
[[nodiscard]] AlVal xa_air_rt_scan_list_bclos(auto xs, auto stk, auto tbl, auto seen, auto acc) {
  if (al_is_null(xs)) {
    if (al_is_null(stk)) {
      return al_cons(seen, acc);
    } else {
      return xa_air_rt_scan_list_bclos(al_head(stk), al_tail(stk), tbl, seen, acc);
    }
  } else if (al_is_pair(xs)) {
    const auto hd = al_head(xs);
    const auto tl = al_tail(xs);
    if (al_is_pair(hd)) {
      const auto h1 = al_head(hd);
      const auto h2 = al_tail(hd);
      if (al_is_pair(h2) &&
        al_is_null(al_tail(h2)) &&
        al_is_sym(h1) &&
        al_truthy(xa_air_rt_air_tag_sym_p(h1))) {
        const auto v = al_head(h2);
        if (al_is_str(v)) {
          if (al_truthy(xa_air_rt_new_bclo_p(v, tbl, seen))) {
            return xa_air_rt_scan_list_bclos(tl, stk, tbl, xa_sb_put(v, true, seen), al_cons(v, acc));
          } else {
            return xa_air_rt_scan_list_bclos(tl, stk, tbl, seen, acc);
          }
        } else if (al_is_int(v) || al_is_null(v) || al_is_f64(v)) {
          return xa_air_rt_scan_list_bclos(tl, stk, tbl, seen, acc);
        } else {
          return xa_air_rt_scan_list_bclos(
            h2,
            al_if(al_is_null(tl), [&]() { return stk; }, [&]() { return al_cons(tl, stk); }),
            tbl,
            seen,
            acc
          );
        }
      } else {
        return xa_air_rt_scan_list_bclos(
          hd,
          al_if(al_is_null(tl), [&]() { return stk; }, [&]() { return al_cons(tl, stk); }),
          tbl,
          seen,
          acc
        );
      }
    } else if (al_is_str(hd)) {
      if (al_truthy(xa_air_rt_new_bclo_p(hd, tbl, seen))) {
        return xa_air_rt_scan_list_bclos(tl, stk, tbl, xa_sb_put(hd, true, seen), al_cons(hd, acc));
      } else {
        return xa_air_rt_scan_list_bclos(tl, stk, tbl, seen, acc);
      }
    } else if (al_is_sym(hd)) {
      if (al_truthy(xa_air_rt_air_tag_sym_p(hd))) {
        return xa_air_rt_scan_list_bclos(tl, stk, tbl, seen, acc);
      } else {
        const auto s = al_str(hd);
        if (al_truthy(xa_air_rt_new_bclo_p(s, tbl, seen))) {
          return xa_air_rt_scan_list_bclos(tl, stk, tbl, xa_sb_put(s, true, seen), al_cons(s, acc));
        } else {
          return xa_air_rt_scan_list_bclos(tl, stk, tbl, seen, acc);
        }
      }
    } else if (al_is_vec(hd)) {
      return xa_air_rt_scan_list_bclos(
        xa_air_rt_push_vec_elems(hd, int64_t{0}, al_len(hd), nullptr),
        al_if(al_is_null(tl), [&]() { return stk; }, [&]() { return al_cons(tl, stk); }),
        tbl,
        seen,
        acc
      );
    } else {
      return xa_air_rt_scan_list_bclos(tl, stk, tbl, seen, acc);
    }
  } else if (al_is_str(xs) || al_is_sym(xs) || al_is_vec(xs)) {
    return xa_air_rt_scan_list_bclos(al_list(xs), stk, tbl, seen, acc);
  } else {
    return xa_air_rt_scan_list_bclos(nullptr, stk, tbl, seen, acc);
  }
}

/// Iteratively walks AIR/compiler data structures to find all referenced rt_clo_* builtin closure labels.
[[nodiscard]] AlVal xa_air_rt_scan_sexp_bclos(auto stk, auto tbl, auto seen, auto acc) {
  return xa_air_rt_scan_list_bclos(stk, nullptr, tbl, seen, acc);
}

/// Scans one block's instructions (including h.clo.new callees) for referenced builtin closure labels.
[[nodiscard]] AlVal xa_air_rt_collect_insts_bclos(auto insts, auto i, auto n, auto tbl, auto seen, auto acc) {
  if (i >= n) {
    return al_cons(seen, acc);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto args = xa_air_inst_args(ins);
    if ((al_len(op) == int64_t{9}) && al_equal(op, "h.clo.new")) {
      const auto lbl = xa_air_rt_resolve_clo_lbl(xa_air_v_callee_name(args));
      const auto res1 = [&]() -> AlVal {
        if (al_is_str(lbl) && al_truthy(xa_air_rt_new_bclo_p(lbl, tbl, seen))) {
          return xa_air_rt_scan_list_bclos(
            args,
            nullptr,
            tbl,
            xa_sb_put(lbl, true, seen),
            al_cons(lbl, acc)
          );
        } else {
          return xa_air_rt_scan_list_bclos(args, nullptr, tbl, seen, acc);
        }
      }();
      return xa_air_rt_collect_insts_bclos(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        tbl,
        al_head(res1),
        al_tail(res1)
      );
    } else {
      const auto res1 = xa_air_rt_scan_list_bclos(args, nullptr, tbl, seen, acc);
      return xa_air_rt_collect_insts_bclos(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        tbl,
        al_head(res1),
        al_tail(res1)
      );
    }
  }
}

/// Scans all basic blocks and terminators of a function for referenced builtin closure labels.
[[nodiscard]] AlVal xa_air_rt_collect_blks_bclos(auto blks, auto b, auto nb, auto tbl, auto seen, auto acc) {
  if (b >= nb) {
    return al_cons(seen, acc);
  } else {
    const auto blk = xa_air_v_blk_at(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r0 = xa_air_rt_collect_insts_bclos(insts, int64_t{0}, xa_air_v_ninsts(insts), tbl, seen, acc);
    const auto tm = xa_air_blk_term(blk);
    const auto r1 = al_if(al_is_null(tm), [&]() { return r0; }, [&]() { return xa_air_rt_scan_sexp_bclos(xa_air_term_args(tm), tbl, al_head(r0), al_tail(r0)); });
    return xa_air_rt_collect_blks_bclos(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      tbl,
      al_head(r1),
      al_tail(r1)
    );
  }
}

/// Scans all functions in a lowered module for referenced builtin closure labels.
[[nodiscard]] AlVal xa_air_rt_collect_fns_bclos(auto fns, auto tbl, auto seen, auto acc) {
  if (al_is_null(fns)) {
    return al_cons(seen, acc);
  } else {
    const auto blks = xa_air_fn_blocks(al_head(fns));
    const auto r = xa_air_rt_collect_blks_bclos(blks, int64_t{0}, xa_air_v_nblks(blks), tbl, seen, acc);
    return xa_air_rt_collect_fns_bclos(al_tail(fns), tbl, al_head(r), al_tail(r));
  }
}

/// Collects the deduplicated list of rt_clo_* builtin closures needed across lowered AIR and compiler data/quotes.
[[nodiscard]] AlVal xa_air_rt_collect_bclo_refs(auto lmod, auto cmod) {
  const auto tbl = xa_air_rt_bclo_table();
  const auto r0 = al_if(al_is_null(lmod), [&]() { return al_cons(AlMap{}, nullptr); }, [&]() { return xa_air_rt_collect_fns_bclos(xa_air_mod_funcs(lmod), tbl, AlMap{}, nullptr); });
  const auto r1 = al_if(al_is_null(lmod), [&]() { return r0; }, [&]() { return xa_air_rt_scan_sexp_bclos(xa_air_mod_data(lmod), tbl, al_head(r0), al_tail(r0)); });
  const auto r2 = al_if(al_is_null(cmod), [&]() { return r1; }, [&]() { return xa_air_rt_scan_sexp_bclos(xa_cmod_xcmdata(cmod), tbl, al_head(r1), al_tail(r1)); });
  const auto r3 = al_if(al_is_null(cmod), [&]() { return r2; }, [&]() { return xa_air_rt_scan_sexp_bclos(xa_cmod_xcmquos(cmod), tbl, al_head(r2), al_tail(r2)); });
  return al_reverse(al_tail(r3));
}

/// Maps an AIR trap kind string (type, bounds, div0, fuel, stack, etc.) to its runtime trap routine label.
[[nodiscard]] AlVal xa_air_rt_trap_label(auto kind) {
  if (al_equal(kind, "type")) {
    return "rt_err_type";
  } else if (al_equal(kind, "pair")) {
    return "rt_err_pair";
  } else if (al_equal(kind, "int")) {
    return "rt_err_not_num";
  } else if (al_equal(kind, "i64")) {
    return "rt_err_i64_val";
  } else if (al_equal(kind, "bounds")) {
    return "rt_prim_oob";
  } else if (al_equal(kind, "div0")) {
    return "rt_div_zero";
  } else if (al_equal(kind, "arity")) {
    return "rt_err_arity";
  } else if (al_equal(kind, "overflow")) {
    return "rt_err_i64raw_ovf";
  } else if (al_equal(kind, "cap")) {
    return "rt_sb_cap_err";
  } else if (al_equal(kind, "stack")) {
    return "rt_sb_stack_err";
  } else if (al_equal(kind, "fuel")) {
    return "rt_sandbox_fuel_err";
  } else if (al_equal(kind, "oom")) {
    return "rt_gc_oom";
  } else {
    return "rt_err_type";
  }
}

/// Adds both the underlying builtin function and rt_clo_* label referenced by an h.clo.new callee.
[[nodiscard]] AlVal xa_air_rt_shake_add_clo_ref(auto cname, auto acc) {
  const auto subnm = [&]() -> AlVal {
    if ((al_len(cname) >= int64_t{7}) &&
      al_equal(al_sub(cname, int64_t{0}, int64_t{7}), "__xa_b_")) {
      return al_sub(cname, int64_t{7}, al_len(cname));
    } else {
      return cname;
    }
  }();
  const auto bi = xa_builtin_info(subnm);
  if (al_is_null(bi)) {
    return al_cons(cname, acc);
  } else {
    return al_cons(al_nth(int64_t{1}, bi), al_cons(al_nth(int64_t{2}, bi), acc));
  }
}

/// Select the exact software fallback by opcode, floating-point lane type and lane count.
/// Scalar operations use one lane; integer vectors and preconditioned 32-byte FMA need no helper.
[[nodiscard]] AlVal xa_air_fpx_soft_helper(auto op, auto lane, auto lanes) {
  if (al_equal(op, "l.f16.widen")) {
    return "rt_f16_to_f32";
  } else if (al_equal(op, "l.f16.narrow")) {
    return "rt_f32_to_f16";
  } else if (al_equal(op, "l.ffloor")) {
    return "rt_soft_f64_floor";
  } else if (al_equal(op, "l.fceil")) {
    return "rt_soft_f64_ceil";
  } else if (al_equal(op, "l.ftrunc")) {
    return "rt_soft_f64_trunc";
  } else if (al_equal(op, "v.f16.widen")) {
    return "rt_f16_widen_v";
  } else if (al_equal(op, "v.f16.narrow")) {
    return "rt_f16_narrow_v";
  } else if (al_equal(op, "l.fma")) {
    if (al_equal(lane, "f32")) {
      return "rt_fma_soft_f32";
    } else {
      return "rt_fma_soft_f64";
    }
  } else if (al_equal(op, "l.fmsub")) {
    if (al_equal(lane, "f32")) {
      return "rt_fmsub_soft_f32";
    } else {
      return "rt_fmsub_soft_f64";
    }
  } else if (al_equal(op, "v.fma")) {
    if (al_equal(lane, "f32")) {
      if (al_equal(lanes, int64_t{4})) {
        return "rt_fma_soft_v4f32";
      } else if (al_equal(lanes, int64_t{8})) {
        return nullptr;
      } else {
        return "rt_fma_soft_f32";
      }
    } else if (al_equal(lane, "f64")) {
      if (al_equal(lanes, int64_t{2})) {
        return "rt_fma_soft_v2f64";
      } else if (al_equal(lanes, int64_t{4})) {
        return nullptr;
      } else {
        return "rt_fma_soft_f64";
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Extracts extra subtype roots from inline `l.alloc`/`l.alloc.fill` header subtags so closed-world shaking
/// never misses heap-allocated floats, raw structs, slices, maps, or typed vectors created without a runtime call.
// local
[[nodiscard]] AlVal xa_air_rt_shake_alloc_refs(auto args, auto acc) {
  const auto h = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
  if (al_is_pair(h) &&
    al_eq(xa_air_v_op_tag(h), al_sym("imm-i")) &&
    al_is_int(xa_air_v_op_arg1(h))) {
    const auto sub = (xa_air_v_op_arg1(h) & int64_t{248});
    const auto xar_case_k = sub;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{216}:
        {
          return al_cons("rt_f64_box", acc);
        }
        case int64_t{120}:
        {
          return al_cons("rt_f64_box", al_cons("rt_w1d_raws_at", acc));
        }
        case int64_t{152}:
        {
          return al_cons("rt_w1d_raws_at", acc);
        }
        case int64_t{56}:
        {
          return al_cons("rt_b_f64_vec_len", acc);
        }
        case int64_t{88}:
        {
          return al_cons("rt_b_f32_vec_len", acc);
        }
        case int64_t{136}:
        {
          return al_cons("rt_b_i64_vec_len", acc);
        }
        case int64_t{184}:
        {
          return al_cons("rt_b_i32_vec_len", acc);
        }
        case int64_t{248}:
        {
          return al_cons("rt_b_u8_vec_len", acc);
        }
        case int64_t{200}:
        {
          return al_cons("rt_b_slice_ref", acc);
        }
        case int64_t{168}:
        {
          return al_cons("rt_w1d_hnode_eq", acc);
        }
        default: break;
      }
    }
    return acc;
  } else {
    return al_cons("rt_f64_box", al_cons("rt_w1d_raws_at", al_cons("rt_b_f64_vec_len", al_cons("rt_b_f32_vec_len", al_cons("rt_b_i64_vec_len", al_cons("rt_b_i32_vec_len", al_cons("rt_b_u8_vec_len", al_cons("rt_b_slice_ref", al_cons("rt_w1d_hnode_eq", acc)))))))));
  }
}

/// Extracts all direct and implicit runtime routine dependencies from one lowered AIR instruction for tree shaking.
[[nodiscard]] AlVal xa_air_rt_shake_fn_refs_inst(auto ins, auto acc) {
  const auto op0 = xa_air_inst_op(ins);
  const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
  const auto args = xa_air_inst_args(ins);
  if (al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) {
    return al_cons(xa_air_v_callee_name(args), acc);
  } else if (al_equal(op, "l.sym.addr")) {
    return al_cons([&]() -> AlVal {
      const auto a0 = xa_air_v_op_arg1(al_nth(int64_t{0}, args));
      if (al_is_str(a0)) {
        return a0;
      } else {
        return al_str(a0);
      }
    }(), acc);
  } else if (al_equal(op, "h.clo.new")) {
    const auto acc1 = al_if((xa_list_len(args) > int64_t{1}), [&]() { return al_cons("rt_alloc_clo", al_cons("rt_rem_slot", acc)); }, [&]() { return acc; });
    return xa_air_rt_shake_add_clo_ref(xa_air_v_callee_name(args), acc1);
  } else if (al_equal(op, "h.const") || al_equal(op, "l.const")) {
    if (al_is_pair(args)) {
      const auto tg = xa_air_v_op_tag(al_head(args));
      const auto v = xa_air_v_op_arg1(al_head(args));
      if (al_eq(tg, al_sym("imm-sym"))) {
        const auto s = al_if(al_is_str(v), [&]() { return v; }, [&]() { return al_str(v); });
        if (al_equal(s, "t") || al_equal(s, "nil") || al_string_eq_at(s, int64_t{0}, "rt_")) {
          return al_cons(s, acc);
        } else {
          return al_cons("rt_intern_buf", al_cons(s, acc));
        }
      } else if (al_eq(tg, al_sym("imm-f"))) {
        return al_cons("rt_f64_box", acc);
      } else if (al_eq(tg, al_sym("imm-i")) &&
        al_is_int(v) &&
        (!al_is_f64(v)) &&
        (!al_truthy(xa_air_rt_fixnum_fits_p(v))) &&
        (al_equal(op, "h.const") ||
          al_truthy([&]() -> AlVal {
            const auto ds = xa_air_inst_dsts(ins);
            return (al_is_pair(ds) && al_equal(al_nth(int64_t{1}, al_head(ds)), "val"));
          }()))) {
        return al_cons("rt_cstr_to_num", acc);
      } else if (al_eq(tg, al_sym("imm-data"))) {
        const auto ds = al_if(al_is_str(v), [&]() { return v; }, [&]() { return al_str(v); });
        if ((al_len(ds) >= int64_t{3}) && al_equal(al_sub(ds, int64_t{0}, int64_t{3}), "bi_")) {
          return al_cons("rt_cstr_to_num", acc);
        } else if ((al_len(ds) >= int64_t{4}) && al_equal(al_sub(ds, int64_t{0}, int64_t{4}), "sym_")) {
          return al_cons("rt_intern_buf", acc);
        } else if (((al_len(ds) >= int64_t{4}) && al_equal(al_sub(ds, int64_t{0}, int64_t{4}), "f64_")) ||
          ((al_len(ds) >= int64_t{5}) && al_equal(al_sub(ds, int64_t{0}, int64_t{5}), "xf64_"))) {
          return al_cons("rt_f64_box", acc);
        } else {
          return acc;
        }
      } else {
        return acc;
      }
    } else {
      return acc;
    }
  } else if (al_equal(op, "h.arena.enter")) {
    return al_cons("rt_arena_enter", acc);
  } else if (al_equal(op, "h.arena.exit")) {
    return al_cons("rt_arena_exit", al_cons("rt_arena_exit_mv", acc));
  } else if (al_equal(op, "h.catch.enter")) {
    return al_cons("rt_catch_barrier", al_cons("rt_err_catch_depth", acc));
  } else if (al_equal(op, "call.clo") || al_equal(op, "h.mv.call")) {
    return al_cons("rt_call_clo", acc);
  } else if (al_equal(op, "l.alloc") || al_equal(op, "l.alloc.fill")) {
    return xa_air_rt_shake_alloc_refs(
      args,
      al_cons("rt_alloc", al_cons("rt_alloc_slow", al_cons("rt_rem_slot", acc)))
    );
  } else if (al_equal(op, "l.store.wb")) {
    return al_cons("rt_rem_slot", acc);
  } else if (al_equal(op, "l.sdiv") ||
    al_equal(op, "l.udiv") ||
    al_equal(op, "l.srem") ||
    al_equal(op, "l.urem")) {
    return al_cons("rt_div_zero", acc);
  } else if (al_equal(op, "l.fma") ||
    al_equal(op, "l.fmsub") ||
    al_equal(op, "v.fma") ||
    al_equal(op, "l.f16.widen") ||
    al_equal(op, "l.f16.narrow") ||
    al_equal(op, "v.f16.widen") ||
    al_equal(op, "v.f16.narrow") ||
    al_equal(op, "l.ffloor") ||
    al_equal(op, "l.fceil") ||
    al_equal(op, "l.ftrunc")) {
    const auto ty = al_nth(int64_t{1}, al_head(xa_air_inst_dsts(ins)));
    const auto lane = al_if(al_is_pair(ty), [&]() { return al_str(al_nth(int64_t{1}, ty)); }, [&]() { return ty; });
    const auto lanes = al_if(al_is_pair(ty), [&]() { return al_nth(int64_t{2}, ty); }, [&]() { return int64_t{1}; });
    const auto rt = xa_air_fpx_soft_helper(op, lane, lanes);
    if (al_equal(op, "v.f16.widen")) {
      return al_cons(rt, al_cons("rt_f16_to_f32", acc));
    } else if (al_equal(op, "v.f16.narrow")) {
      return al_cons(rt, al_cons("rt_f32_to_f16", acc));
    } else if (al_truthy(rt)) {
      return al_cons(rt, acc);
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/// Extracts direct and implicit runtime routine dependencies from a block terminator (tailcalls, catch-ret, traps).
[[nodiscard]] AlVal xa_air_rt_shake_fn_refs_term(auto tm, auto acc) {
  if (al_is_null(tm)) {
    return acc;
  } else {
    const auto op0 = xa_air_term_op(tm);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto args = xa_air_term_args(tm);
    if (al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt")) {
      const auto a1 = al_cons(xa_air_v_callee_name(args), acc);
      if (al_is_null(xa_air_v_get_attr(xa_air_term_attrs(tm), "ret-guard"))) {
        return a1;
      } else {
        return al_cons("rt_tail_guard", al_cons("rt_err_i64_val", a1));
      }
    } else if (al_equal(op, "tailcall.clo")) {
      const auto a1 = al_cons("rt_call_clo", acc);
      if (al_is_null(xa_air_v_get_attr(xa_air_term_attrs(tm), "ret-guard"))) {
        return a1;
      } else {
        return al_cons("rt_tail_guard", al_cons("rt_err_i64_val", a1));
      }
    } else if (al_equal(op, "h.catch-ret")) {
      return al_cons("rt_arena_unwind_to", al_cons("rt_unwind_return", acc));
    } else if (al_equal(op, "trap")) {
      if (al_is_pair(args)) {
        const auto k0 = xa_air_v_op_arg1(al_head(args));
        const auto kind = al_if(al_is_str(k0), [&]() { return k0; }, [&]() { return al_str(k0); });
        return al_cons(al_if(al_equal(kind, "user"), [&]() { return "rt_b_error"; }, [&]() { return xa_air_rt_trap_label(kind); }), acc);
      } else {
        return acc;
      }
    } else if (al_equal(op, "unreachable")) {
      return al_cons("rt_err_type", acc);
    } else {
      return acc;
    }
  }
}

/// Collects runtime routine references across all instructions in a basic block.
[[nodiscard]] AlVal xa_air_rt_shake_scan_insts(auto insts, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_rt_shake_scan_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_rt_shake_fn_refs_inst(xa_air_v_inst_at(insts, i), acc)
    );
  }
}

/// Collects runtime routine references across all blocks and terminators of an AIR function.
[[nodiscard]] AlVal xa_air_rt_shake_scan_blks(auto blks, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(blk);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_air_rt_shake_scan_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_rt_shake_fn_refs_term(xa_air_blk_term(blk), _x_th_2);
    return xa_air_rt_shake_scan_blks(blks, al_fx_add(i, int64_t{1}), n, _x_th_3);
  }
}

/// Scans every function in a user AIR module to seed the runtime tree-shaker root set.
[[nodiscard]] AlVal xa_air_rt_shake_scan_mod_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto blks = xa_air_fn_blocks(al_head(fns));
    return xa_air_rt_shake_scan_mod_fns(
      al_tail(fns),
      xa_air_rt_shake_scan_blks(blks, int64_t{0}, xa_air_v_nblks(blks), acc)
    );
  }
}

/// True when integer `n` fits in a 61-bit tagged fixnum without needing a `xbig_*` / `rt_cstr_to_num` slot.
// local
[[nodiscard]] AlVal xa_air_rt_fixnum_fits_p(auto n) {
  return (al_is_int(n) &&
    (!al_is_f64(n)) &&
    (n >= int64_t{-1152921504606846976LL}) &&
    (n <= int64_t{1152921504606846975LL}));
}

/// True when float literal string `s` lowers to static IEEE-754 bits (hex or special inf/nan) rather than `rt_b_f64`.
// local
[[nodiscard]] AlVal xa_air_rt_f64_static_str_p(auto s) {
  return al_or(
    xa_air_hex_imm_p(s),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto low = al_string_downcase(s);
        return (al_equal(low, "inf") ||
          al_equal(low, "+inf") ||
          al_equal(low, "-inf") ||
          al_equal(low, "nan"));
      }();
    }
  );
}

/// Push elements of vector `v` onto quote-root worklist `stk` at init-frame slot `slot`.
// local
[[nodiscard]] AlVal xa_air_rt_qval_push_vec(auto v, auto i, auto slot, auto stk) {
  if (i < int64_t{0}) {
    return stk;
  } else {
    return xa_air_rt_qval_push_vec(
      v,
      al_fx_sub(i, int64_t{1}),
      slot,
      al_cons(al_cons(slot, al_vec_ref(v, i)), stk)
    );
  }
}

/// Push every element of proper list `xs` onto quote-root worklist `stk` at `slot`.
// local
[[nodiscard]] AlVal xa_air_rt_qval_push_elems(auto xs, auto slot, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    return xa_air_rt_qval_push_elems(al_tail(xs), slot, al_cons(al_cons(slot, al_head(xs)), stk));
  }
}

/// Push every car and non-nil tail of proper or improper list `xs` onto quote-root worklist `stk` at `slot`,
/// preserving dotted `__xa_vec_lit` / `__xa_map_lit` tails as single values (matching `xa-be-a64-q-list-split`).
// local
[[nodiscard]] AlVal xa_air_rt_qval_push_list(auto xs, auto slot, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (al_is_pair(xs) &&
    al_is_sym(al_head(xs)) &&
    al_truthy([&]() -> AlVal {
      const auto hd = al_str(al_head(xs));
      return (al_equal(hd, "__xa_vec_lit") || al_equal(hd, "__xa_map_lit"));
    }())) {
    return al_cons(al_cons(slot, xs), stk);
  } else if (al_is_pair(xs)) {
    return xa_air_rt_qval_push_list(al_tail(xs), slot, al_cons(al_cons(slot, al_head(xs)), stk));
  } else {
    return al_cons(al_cons(slot, xs), stk);
  }
}

/// Push every key and value of compile-time map `m` onto quote-root worklist `stk` at `slot`.
// local
[[nodiscard]] AlVal xa_air_rt_qval_push_map(auto ks, auto m, auto slot, auto stk) {
  if (al_is_null(ks)) {
    return stk;
  } else {
    const auto k = al_head(ks);
    return xa_air_rt_qval_push_map(
      al_tail(ks),
      m,
      slot,
      al_cons(al_cons(slot, k), al_cons(al_cons(slot, al_get(m, k)), stk))
    );
  }
}

/// Walk quote-root worklist `stk` of `(slot . datum)` pairs, accumulating a 5-bit requirement bitmask:
/// 1=f64 (`rt_b_f64`), 2=bigint (`rt_cstr_to_num`), 4=map (`rt_b_map_from_pairs`),
/// 8=wide-vec (`rt_w2p_alloc_vec_nil`), 16=cons (`rt_b_cons`).
// local
[[nodiscard]] AlVal xa_air_rt_scan_qval_loop(auto stk, auto flags) {
  if (al_is_null(stk)) {
    return flags;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto slot = al_head(it);
    const auto x = al_tail(it);
    if (al_is_null(x)) {
      return xa_air_rt_scan_qval_loop(rem, flags);
    } else if (al_is_f64(x)) {
      return xa_air_rt_scan_qval_loop(rem, (flags | int64_t{1}));
    } else if (al_is_int(x)) {
      return xa_air_rt_scan_qval_loop(
        rem,
        al_if(al_truthy(xa_air_rt_fixnum_fits_p(x)), [&]() { return flags; }, [&]() { return (flags | int64_t{2}); })
      );
    } else if (al_is_str(x)) {
      return xa_air_rt_scan_qval_loop(rem, flags);
    } else if (al_is_sym(x)) {
      return xa_air_rt_scan_qval_loop(
        rem,
        al_if(al_equal(al_string_downcase(al_str(x)), "t"), [&]() { return flags; }, [&]() { return (flags | int64_t{128}); })
      );
    } else if (al_is_map(x)) {
      return xa_air_rt_scan_qval_loop(
        xa_air_rt_qval_push_map(al_map_keys(x), x, slot, rem),
        (flags | int64_t{4})
      );
    } else if (al_is_vec(x)) {
      const auto n = al_len(x);
      const auto staged = al_or((n == int64_t{0}), [&]() -> AlVal { return xa_init_qvec_staged_p(slot, n); });
      const auto slot1 = [&]() -> AlVal {
        if (n == int64_t{0}) {
          return slot;
        } else if (al_truthy(staged)) {
          return al_fx_add(slot, n);
        } else {
          return al_fx_add(slot, int64_t{1});
        }
      }();
      const auto f1 = (flags | (al_truthy(staged) ? int64_t{64} : int64_t{72}));
      return xa_air_rt_scan_qval_loop(
        xa_air_rt_qval_push_vec(x, al_fx_sub(n, int64_t{1}), slot1, rem),
        f1
      );
    } else if (al_is_pair(x)) {
      const auto hd = al_head(x);
      if (al_is_sym(hd) && al_equal(al_str(hd), "__xa_map_lit")) {
        return xa_air_rt_scan_qval_loop(al_cons(al_cons(slot, al_tail(x)), rem), (flags | int64_t{4}));
      } else if (al_is_sym(hd) && al_equal(al_str(hd), "__xa_vec_lit")) {
        const auto elems = al_tail(x);
        if (!al_truthy(xa_air_proper_list_p(elems))) {
          throw std::runtime_error(al_str("Malformed vector literal: improper argument list"));
        } else {
          const auto n = xa_list_len(elems);
          const auto staged = al_or((n == int64_t{0}), [&]() -> AlVal { return xa_init_qvec_staged_p(slot, n); });
          const auto slot1 = [&]() -> AlVal {
            if (n == int64_t{0}) {
              return slot;
            } else if (al_truthy(staged)) {
              return al_fx_add(slot, n);
            } else {
              return al_fx_add(slot, int64_t{1});
            }
          }();
          const auto f1 = (flags | (al_truthy(staged) ? int64_t{64} : int64_t{72}));
          return xa_air_rt_scan_qval_loop(xa_air_rt_qval_push_elems(elems, slot1, rem), f1);
        }
      } else {
        const auto s1 = al_fx_add(slot, int64_t{1});
        return xa_air_rt_scan_qval_loop(
          xa_air_rt_qval_push_list(al_tail(x), s1, al_cons(al_cons(s1, al_head(x)), rem)),
          (flags | int64_t{16})
        );
      }
    } else {
      return xa_air_rt_scan_qval_loop(rem, flags);
    }
  }
}

/// Convert a quote-requirement bitmask `flags` into exact runtime initializer roots onto `acc`.
/// Bit 1 records any float in quotes/data (`rt_f64_box` on both x86-64 and AArch64, or `rt_b_f64` when `f64-p` is
/// explicitly requested); bit 32 records a static IEEE-754 float datum (`inf`/`nan`/hex); bit 64 records any vector literal.
[[nodiscard]] AlVal xa_air_rt_qflags_to_roots(auto flags, auto f64_p, auto acc) {
  const auto a00 = al_if((!((flags & int64_t{32}) == int64_t{0})), [&]() { return al_cons("rt_f64_box", acc); }, [&]() { return acc; });
  const auto a0 = al_if((!((flags & int64_t{1}) == int64_t{0})), [&]() { return al_cons((al_truthy(f64_p) ? "rt_b_f64" : "rt_f64_box"), a00); }, [&]() { return a00; });
  const auto a1 = al_if((!((flags & int64_t{2}) == int64_t{0})), [&]() { return al_cons("rt_cstr_to_num", a0); }, [&]() { return a0; });
  const auto a2 = al_if((!((flags & int64_t{4}) == int64_t{0})), [&]() { return al_cons("rt_b_map_from_pairs", a1); }, [&]() { return a1; });
  const auto a3 = al_if((!((flags & int64_t{8}) == int64_t{0})), [&]() { return al_cons("rt_w2p_alloc_vec_nil", a2); }, [&]() { return a2; });
  const auto a4 = al_if((!((flags & int64_t{64}) == int64_t{0})), [&]() { return al_cons("rt_b_vec", a3); }, [&]() { return a3; });
  const auto a5 = al_if((!((flags & int64_t{128}) == int64_t{0})), [&]() { return al_cons("rt_intern_buf", a4); }, [&]() { return a4; });
  if (!((flags & int64_t{16}) == int64_t{0})) {
    return al_cons("rt_b_cons", a5);
  } else {
    return a5;
  }
}

/// Accumulate quote-requirement bitmask across `(qid . datum)` entries `quos`.
// local
[[nodiscard]] AlVal xa_air_rt_scan_quos_flags(auto quos, auto flags) {
  if (al_is_null(quos)) {
    return flags;
  } else {
    return xa_air_rt_scan_quos_flags(
      al_tail(quos),
      xa_air_rt_scan_qval_loop(al_list(al_cons(int64_t{0}, al_tail(al_head(quos)))), flags)
    );
  }
}

/// Scan `(qid . datum)` quote entries `quos` and prepend only the runtime initializer helpers they actually need.
[[nodiscard]] AlVal xa_air_rt_scan_quos_roots(auto quos, auto f64_p, auto acc) {
  if (al_is_null(quos)) {
    return acc;
  } else {
    return xa_air_rt_qflags_to_roots(xa_air_rt_scan_quos_flags(quos, int64_t{0}), f64_p, acc);
  }
}

/// Accumulate quote-requirement bitmask across AIR module `(data name kind payload)` entries `ds`.
// local
[[nodiscard]] AlVal xa_air_rt_scan_mod_data_flags(auto ds, auto flags) {
  if (al_is_null(ds)) {
    return flags;
  } else {
    const auto d = al_head(ds);
    const auto kd = al_nth(int64_t{1}, d);
    const auto pl = al_nth(int64_t{2}, d);
    if (al_equal(kd, "bigint")) {
      return xa_air_rt_scan_mod_data_flags(al_tail(ds), (flags | int64_t{2}));
    } else if (al_equal(kd, "symbol")) {
      return xa_air_rt_scan_mod_data_flags(
        al_tail(ds),
        al_if(al_equal(al_string_downcase(al_str(pl)), "t"), [&]() { return flags; }, [&]() { return (flags | int64_t{128}); })
      );
    } else if (al_equal(kd, "f64")) {
      const auto s = al_if(al_is_f64(pl), [&]() { return al_str(pl); }, [&]() { return al_str(pl); });
      return xa_air_rt_scan_mod_data_flags(
        al_tail(ds),
        al_if(al_truthy(xa_air_rt_f64_static_str_p(s)), [&]() { return (flags | int64_t{32}); }, [&]() { return (flags | int64_t{1}); })
      );
    } else if (al_equal(kd, "map")) {
      return xa_air_rt_scan_mod_data_flags(
        al_tail(ds),
        xa_air_rt_scan_qval_loop(al_list(al_cons(int64_t{0}, pl)), (flags | int64_t{4}))
      );
    } else if (al_equal(kd, "pair")) {
      return xa_air_rt_scan_mod_data_flags(
        al_tail(ds),
        xa_air_rt_scan_qval_loop(al_list(al_cons(int64_t{0}, pl)), (flags | int64_t{16}))
      );
    } else if (al_equal(kd, "vec")) {
      return xa_air_rt_scan_mod_data_flags(
        al_tail(ds),
        xa_air_rt_scan_qval_loop(al_list(al_cons(int64_t{0}, pl)), (flags | int64_t{64}))
      );
    } else {
      return xa_air_rt_scan_mod_data_flags(al_tail(ds), flags);
    }
  }
}

/// Scan AIR module data `ds` and prepend only the runtime initializer helpers required by bigint/f64/quote entries.
[[nodiscard]] AlVal xa_air_rt_scan_mod_data_roots(auto ds, auto f64_p, auto acc) {
  if (al_is_null(ds)) {
    return acc;
  } else {
    return xa_air_rt_qflags_to_roots(xa_air_rt_scan_mod_data_flags(ds, int64_t{0}), f64_p, acc);
  }
}

/// True when any operand in `ops` is a non-static `imm-f` literal that x86-64 codegen lowers via `rt_b_f64`.
// local
[[nodiscard]] AlVal xa_air_rt_ops_has_immf_p(auto ops) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_head(ops);
    return (al_eq(xa_air_v_op_tag(op), al_sym("imm-f")) &&
      (!al_truthy(xa_air_rt_f64_static_str_p(al_str(xa_air_v_op_arg1(op))))));
  }())) {
    return true;
  } else {
    return xa_air_rt_ops_has_immf_p(al_tail(ops));
  }
}

/// True when any instruction in block `insts[i..n)` holds a non-static `imm-f` operand.
// local
[[nodiscard]] AlVal xa_air_rt_insts_has_immf_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_rt_ops_has_immf_p(xa_air_inst_args(xa_air_v_inst_at(insts, i))))) {
    return true;
  } else {
    return xa_air_rt_insts_has_immf_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when any block in `blks[i..n)` holds a non-static `imm-f` operand.
// local
[[nodiscard]] AlVal xa_air_rt_blks_has_immf_p(auto blks, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    return al_or(
      xa_air_rt_insts_has_immf_p(insts, int64_t{0}, xa_air_v_ninsts(insts)),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(tm)),
          [&]() -> AlVal {
            return xa_air_rt_ops_has_immf_p(xa_air_term_args(tm));
          }
        );
      }
    );
  }())) {
    return true;
  } else {
    return xa_air_rt_blks_has_immf_p(blks, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when any AIR function in `fns` references a non-static inline `imm-f` operand (needing `rt_b_f64` on x86-64).
[[nodiscard]] AlVal xa_air_rt_scan_fns_immf_p(auto fns) {
  if (al_is_null(fns)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto blks = xa_air_fn_blocks(al_head(fns));
    return xa_air_rt_blks_has_immf_p(blks, int64_t{0}, xa_air_v_nblks(blks));
  }())) {
    return true;
  } else {
    return xa_air_rt_scan_fns_immf_p(al_tail(fns));
  }
}

/// Maps each (entry ...) alias label back to its canonical defining routine name.
[[nodiscard]] AlVal xa_air_rt_shake_collect_entry_names(auto names, auto canon, auto alias_m) {
  if (al_is_null(names)) {
    return alias_m;
  } else {
    return xa_air_rt_shake_collect_entry_names(
      al_tail(names),
      canon,
      xa_sb_put(al_str(al_head(names)), canon, alias_m)
    );
  }
}

/// Extracts (entry ...) aliases from a routine's attribute list into the canonical-name alias map.
[[nodiscard]] AlVal xa_air_rt_shake_reg_attr_aliases(auto attrs, auto canon, auto alias_m) {
  if (al_is_null(attrs)) {
    return alias_m;
  } else {
    const auto it = al_head(attrs);
    if (al_is_pair(it) && al_equal(al_str(al_head(it)), "entry")) {
      return xa_air_rt_shake_reg_attr_aliases(
        al_tail(attrs),
        canon,
        xa_air_rt_shake_collect_entry_names(al_tail(it), canon, alias_m)
      );
    } else {
      return xa_air_rt_shake_reg_attr_aliases(al_tail(attrs), canon, alias_m);
    }
  }
}

/// Builds function-lookup, alias-to-canonical, and always-kept rt_err_* maps for lowered runtime tree shaking.
[[nodiscard]] AlVal xa_air_rt_shake_build_rt_maps(auto fns, auto fn_m, auto alias_m, auto always_acc) {
  if (al_is_null(fns)) {
    return al_list(fn_m, alias_m, always_acc);
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto fn_m1 = xa_sb_put(nm, fn, fn_m);
    const auto alias_m1 = xa_air_rt_shake_reg_attr_aliases(xa_air_fn_attrs(fn), nm, xa_sb_put(nm, nm, alias_m));
    const auto alw1 = al_if(((al_len(nm) >= int64_t{7}) && al_equal(al_sub(nm, int64_t{0}, int64_t{7}), "rt_err_")), [&]() { return al_cons(nm, always_acc); }, [&]() { return always_acc; });
    return xa_air_rt_shake_build_rt_maps(al_tail(fns), fn_m1, alias_m1, alw1);
  }
}

/// Computes transitive reachability over lowered AIR runtime functions from the root worklist.
[[nodiscard]] AlVal xa_air_rt_shake_worklist(auto wl, auto visited, auto alias_m, auto fn_m) {
  if (al_is_null(wl)) {
    return visited;
  } else {
    const auto sym = al_head(wl);
    const auto rest = al_tail(wl);
    const auto ch = al_if(al_is_str(sym), [&]() { return xa_sb_get(sym, alias_m); }, [&]() { return nullptr; });
    if (al_is_null(ch)) {
      return xa_air_rt_shake_worklist(rest, visited, alias_m, fn_m);
    } else {
      const auto cname = al_tail(ch);
      if (!(al_is_null(xa_sb_get(cname, visited)))) {
        return xa_air_rt_shake_worklist(rest, visited, alias_m, fn_m);
      } else {
        const auto visited1 = xa_sb_put(cname, true, visited);
        const auto fh = xa_sb_get(cname, fn_m);
        const auto blks = al_if(al_is_null(fh), [&]() { return nullptr; }, [&]() { return xa_air_fn_blocks(al_tail(fh)); });
        const auto refs = al_if(al_is_null(blks), [&]() { return nullptr; }, [&]() { return xa_air_rt_shake_scan_blks(blks, int64_t{0}, xa_air_v_nblks(blks), nullptr); });
        return xa_air_rt_shake_worklist(xa_rev_prepend(refs, rest), visited1, alias_m, fn_m);
      }
    }
  }
}

/// Filters a runtime function list down to routines reached by the tree-shaker.
[[nodiscard]] AlVal xa_air_rt_shake_filter_fns(auto fns, auto visited, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    return xa_air_rt_shake_filter_fns(
      al_tail(fns),
      visited,
      al_if(al_is_null(xa_sb_get(xa_air_fn_name(fn), visited)), [&]() { return acc; }, [&]() { return al_cons(fn, acc); })
    );
  }
}

/// Tree-shakes an already-lowered AIR runtime module against user-module references, core GC/error roots, and extra roots.
[[nodiscard]] AlVal xa_air_rt_shake_mod(auto user_mod, auto rt_mod, auto extra_roots) {
  const auto rt_fns = xa_air_mod_funcs(rt_mod);
  const auto maps = xa_air_rt_shake_build_rt_maps(rt_fns, AlMap{}, AlMap{}, nullptr);
  const auto fn_m = al_nth(int64_t{0}, maps);
  const auto alias_m = al_nth(int64_t{1}, maps);
  const auto err_roots = al_nth(int64_t{2}, maps);
  const auto core_roots = xa_air_rt_shake_core_roots();
  const auto u_refs = al_if(al_is_null(user_mod), [&]() { return nullptr; }, [&]() { return xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(user_mod), nullptr); });
  const auto wl0 = xa_rev_prepend(
    err_roots,
    xa_rev_prepend(core_roots, xa_rev_prepend(extra_roots, u_refs))
  );
  const auto visited = xa_air_rt_shake_worklist(wl0, AlMap{}, alias_m, fn_m);
  const auto kept_fns = xa_air_rt_shake_filter_fns(rt_fns, visited, nullptr);
  return xa_air_mk_mod(
    xa_air_mod_name(rt_mod),
    xa_air_mod_data(rt_mod),
    kept_fns,
    xa_air_mod_attrs(rt_mod)
  );
}

/// Pushes a list of raw Alien-S v2 AST subforms onto the pre-lowering reachability scan stack.
[[nodiscard]] AlVal xa_air_rt_raw_push_list(auto xs, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    return xa_air_rt_raw_push_list(al_tail(xs), al_cons(al_head(xs), stk));
  }
}

/// Enqueues only initializer expressions from let/let* bindings during raw AST dependency scanning.
[[nodiscard]] AlVal xa_air_rt_raw_push_let_inits(auto bs, auto stk) {
  if (al_is_null(bs)) {
    return stk;
  } else {
    const auto b = al_head(bs);
    if (al_is_pair(b) && (xa_list_len(b) >= int64_t{3})) {
      return xa_air_rt_raw_push_let_inits(al_tail(bs), al_cons(al_nth(int64_t{2}, b), stk));
    } else {
      return xa_air_rt_raw_push_let_inits(al_tail(bs), stk);
    }
  }
}

/// Include calls introduced after Alien-S lowering in the raw runtime and template reachability graphs.
// local
[[nodiscard]] AlVal xa_air_rt_raw_fpx_refs(auto hd, auto target, auto acc) {
  const auto refs = [&]() -> AlVal {
    if (al_equal(hd, "fma")) {
      return sexp("rt_fma_soft_f64");
    } else if (al_equal(hd, "f32-fma")) {
      return sexp("rt_fma_soft_f32");
    } else if (al_equal(hd, "fmsub")) {
      return sexp("rt_fmsub_soft_f64");
    } else if (al_equal(hd, "f32-fmsub")) {
      return sexp("rt_fmsub_soft_f32");
    } else if (al_equal(hd, "f16-widen")) {
      return sexp("rt_f16_to_f32");
    } else if (al_equal(hd, "f16-narrow")) {
      return sexp("rt_f32_to_f16");
    } else if (al_equal(hd, "ffloor")) {
      return sexp("rt_soft_f64_floor");
    } else if (al_equal(hd, "fceil")) {
      return sexp("rt_soft_f64_ceil");
    } else if (al_equal(hd, "ftrunc")) {
      return sexp("rt_soft_f64_trunc");
    } else if (al_equal(hd, "vfma")) {
      return sexp("rt_fma_soft_v2f64", "rt_fma_soft_v4f32");
    } else {
      return nullptr;
    }
  }();
  const auto chain = al_if(al_truthy(refs), [&]() { return xa_air_rt_target_chain(target); }, [&]() { return nullptr; });
  if (al_truthy(xa_air_rt_in_list_p("x86-64", chain)) ||
    al_truthy(xa_air_rt_in_list_p("wasm32", chain))) {
    return xa_rev_prepend(refs, acc);
  } else {
    return acc;
  }
}

/// Scans an unlowered Alien-S v2 routine body for callee, data, closure, div-zero, and trap dependencies.
[[nodiscard]] AlVal xa_air_rt_raw_scan_body(auto stk, auto target, auto bclo_tbl, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto form = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_str(form)) {
      if ((al_len(form) >= int64_t{7}) && al_equal(al_sub(form, int64_t{0}, int64_t{7}), "rt_clo_")) {
        const auto h = xa_sb_get(form, bclo_tbl);
        return xa_air_rt_raw_scan_body(
          rem,
          target,
          bclo_tbl,
          al_if(al_is_null(h), [&]() { return al_cons(form, acc); }, [&]() { return al_cons(al_head(al_tail(h)), al_cons(form, acc)); })
        );
      } else {
        return xa_air_rt_raw_scan_body(rem, target, bclo_tbl, acc);
      }
    } else if (al_is_f64(form)) {
      return xa_air_rt_raw_scan_body(rem, target, bclo_tbl, acc);
    } else if (!al_is_pair(form)) {
      return xa_air_rt_raw_scan_body(rem, target, bclo_tbl, acc);
    } else if (!al_truthy(xa_air_proper_list_p(form))) {
      return xa_air_rt_raw_scan_body(
        al_cons(al_head(form), al_cons(al_tail(form), rem)),
        target,
        bclo_tbl,
        acc
      );
    } else {
      const auto hd = xa_air_rt_kw_str(al_head(form));
      const auto acc_2 = xa_air_rt_raw_fpx_refs(hd, target, acc);
      if (al_equal(hd, "impl")) {
        const auto branch = xa_air_rt_pick_impl(al_tail(form), target);
        return xa_air_rt_raw_scan_body(
          al_if(al_is_null(branch), [&]() { return rem; }, [&]() { return xa_air_rt_raw_push_list(branch, rem); }),
          target,
          bclo_tbl,
          acc_2
        );
      } else if (al_equal(hd, "let") || al_equal(hd, "let*")) {
        const auto stk1 = xa_air_rt_raw_push_list(al_tail(al_tail(form)), rem);
        const auto stk2 = xa_air_rt_raw_push_let_inits(al_nth(int64_t{1}, form), stk1);
        return xa_air_rt_raw_scan_body(stk2, target, bclo_tbl, acc_2);
      } else if (al_equal(hd, "let-mv")) {
        const auto stk1 = xa_air_rt_raw_push_list(al_tail(al_tail(al_tail(form))), rem);
        const auto stk2 = al_cons(al_nth(int64_t{2}, form), stk1);
        return xa_air_rt_raw_scan_body(stk2, target, bclo_tbl, acc_2);
      } else if (al_equal(hd, "call") ||
        al_equal(hd, "call-void") ||
        al_equal(hd, "call-rt") ||
        al_equal(hd, "tailcall")) {
        const auto nm = xa_air_rt_lbl_str(al_nth(int64_t{1}, form));
        const auto stk1 = xa_air_rt_raw_push_list(al_tail(al_tail(form)), rem);
        return xa_air_rt_raw_scan_body(
          stk1,
          target,
          bclo_tbl,
          al_if(al_is_str(nm), [&]() { return al_cons(nm, acc_2); }, [&]() { return acc_2; })
        );
      } else if (al_equal(hd, "call-ext") ||
        al_equal(hd, "call-ext-raw") ||
        al_equal(hd, "call-ext-void") ||
        al_equal(hd, "call-ext-raw-void")) {
        return xa_air_rt_raw_scan_body(
          xa_air_rt_raw_push_list(al_tail(al_tail(al_tail(form))), rem),
          target,
          bclo_tbl,
          acc_2
        );
      } else if (al_equal(hd, "call-ext-ty") || al_equal(hd, "call-ext-raw-ty")) {
        return xa_air_rt_raw_scan_body(
          xa_air_rt_raw_push_list(al_tail(al_tail(al_tail(al_tail(form)))), rem),
          target,
          bclo_tbl,
          acc_2
        );
      } else if (al_equal(hd, "sys") || al_equal(hd, "sys-void")) {
        const auto stk1 = xa_air_rt_raw_push_list(al_tail(al_tail(form)), rem);
        if (al_truthy(xa_air_rt_target_pal_sys_p(target))) {
          return xa_air_rt_raw_scan_body(
            stk1,
            target,
            bclo_tbl,
            al_cons(xa_air_rt_sys_pal_name(xa_air_rt_lbl_str(al_nth(int64_t{1}, form))), acc_2)
          );
        } else {
          return xa_air_rt_raw_scan_body(stk1, target, bclo_tbl, acc_2);
        }
      } else if (al_equal(hd, "sym-addr") || al_equal(hd, "data") || al_equal(hd, "sym")) {
        const auto nm = xa_air_rt_lbl_str(al_nth(int64_t{1}, form));
        return xa_air_rt_raw_scan_body(
          rem,
          target,
          bclo_tbl,
          al_if(al_is_str(nm), [&]() { return al_cons(nm, acc_2); }, [&]() { return acc_2; })
        );
      } else if (al_equal(hd, "call-clo") || al_equal(hd, "tailcall-clo")) {
        return xa_air_rt_raw_scan_body(
          xa_air_rt_raw_push_list(al_tail(form), rem),
          target,
          bclo_tbl,
          al_cons("rt_call_clo", acc_2)
        );
      } else if (al_equal(hd, "sdiv") ||
        al_equal(hd, "udiv") ||
        al_equal(hd, "srem") ||
        al_equal(hd, "urem")) {
        return xa_air_rt_raw_scan_body(
          xa_air_rt_raw_push_list(al_tail(form), rem),
          target,
          bclo_tbl,
          al_cons("rt_div_zero", acc_2)
        );
      } else if (al_equal(hd, "xa-s-byte-at") ||
        al_equal(hd, "xa-s-load-u64") ||
        al_equal(hd, "xa-s-byte-put") ||
        al_equal(hd, "xa-s-mmio-load") ||
        al_equal(hd, "xa-s-mmio-put") ||
        al_equal(hd, "xa-s-atomic-load") ||
        al_equal(hd, "xa-s-atomic-store") ||
        al_equal(hd, "xa-s-atomic-cas") ||
        al_equal(hd, "xa-s-atomic-xadd")) {
        return xa_air_rt_raw_scan_body(
          xa_air_rt_raw_push_list(al_tail(al_tail(form)), rem),
          target,
          bclo_tbl,
          al_cons("rt_prim_oob", acc_2)
        );
      } else if (al_equal(hd, "xa-s-load-w") || al_equal(hd, "xa-s-put-w")) {
        const auto mode = xa_air_rt_kw_str(al_nth(int64_t{3}, form));
        const auto w = al_nth(int64_t{1}, form);
        const auto args_rem = al_tail(al_tail(al_tail(al_tail(form))));
        return xa_air_rt_raw_scan_body(
          xa_air_rt_raw_push_list(args_rem, rem),
          target,
          bclo_tbl,
          al_if((al_equal(mode, "none") && (al_equal(hd, "xa-s-load-w") || (w == int64_t{8}))), [&]() { return acc_2; }, [&]() { return al_cons("rt_prim_oob", acc_2); })
        );
      } else if (al_equal(hd, "xa-s-call-leaf") || al_equal(hd, "xa-s-call-leaf-sync")) {
        const auto nm = xa_air_rt_lbl_str(al_nth(int64_t{1}, form));
        return xa_air_rt_raw_scan_body(
          xa_air_rt_raw_push_list(al_tail(al_tail(form)), rem),
          target,
          bclo_tbl,
          al_if(al_is_str(nm), [&]() { return al_cons(nm, acc_2); }, [&]() { return acc_2; })
        );
      } else if (al_equal(hd, "f")) {
        return xa_air_rt_raw_scan_body(rem, target, bclo_tbl, acc_2);
      } else if (al_equal(hd, "trap")) {
        const auto kind = xa_air_rt_kw_str(al_nth(int64_t{1}, form));
        return xa_air_rt_raw_scan_body(
          rem,
          target,
          bclo_tbl,
          al_cons(al_if(al_equal(kind, "user"), [&]() { return "rt_b_error"; }, [&]() { return xa_air_rt_trap_label(kind); }), acc_2)
        );
      } else {
        return xa_air_rt_raw_scan_body(
          xa_air_rt_raw_push_list(al_tail(form), rem),
          target,
          bclo_tbl,
          acc_2
        );
      }
    }
  }
}

/// Indexes raw merged runtime routines into body, alias, signature, error-root, and label maps in one pass.
[[nodiscard]] AlVal xa_air_rt_raw_build_maps_and_lbls(auto forms, auto body_m, auto alias_m, auto sigs, auto err_acc, auto lbl_m) {
  if (al_is_null(forms)) {
    return al_list(body_m, alias_m, sigs, err_acc, lbl_m);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_equal(xa_air_rt_kw_str(al_head(f)), "routine")) {
      const auto hdr = xa_air_rt_parse_routine_hdr(f);
      const auto nm = al_nth(int64_t{0}, hdr);
      const auto params = al_nth(int64_t{1}, hdr);
      const auto rets = al_nth(int64_t{2}, hdr);
      const auto attrs = al_nth(int64_t{3}, hdr);
      const auto body = al_nth(int64_t{4}, hdr);
      const auto arity = al_if(al_truthy(xa_air_rt_variadic_rt_p(nm)), [&]() { return int64_t{-1}; }, [&]() { return xa_list_len(params); });
      const auto body_m1 = xa_sb_put(nm, body, body_m);
      const auto alias_m1 = xa_air_rt_shake_reg_attr_aliases(attrs, nm, xa_sb_put(nm, nm, alias_m));
      const auto sigs1 = xa_sb_put(nm, rets, sigs);
      const auto err1 = al_if(((al_len(nm) >= int64_t{7}) && al_equal(al_sub(nm, int64_t{0}, int64_t{7}), "rt_err_")), [&]() { return al_cons(nm, err_acc); }, [&]() { return err_acc; });
      const auto lbl_m1 = xa_air_rt_reg_entry_aliases(
        attrs,
        arity,
        xa_sb_put(nm, al_list(nm, nullptr, arity), lbl_m)
      );
      return xa_air_rt_raw_build_maps_and_lbls(
        al_tail(forms),
        body_m1,
        alias_m1,
        sigs1,
        err1,
        lbl_m1
      );
    } else {
      return xa_air_rt_raw_build_maps_and_lbls(al_tail(forms), body_m, alias_m, sigs, err_acc, lbl_m);
    }
  }
}

/// Convenience wrapper returning the body, alias, signature, and error-root maps for raw pre-lowering shaking.
[[nodiscard]] AlVal xa_air_rt_raw_build_maps(auto forms, auto body_m, auto alias_m, auto sigs, auto err_acc) {
  const auto r = xa_air_rt_raw_build_maps_and_lbls(forms, body_m, alias_m, sigs, err_acc, AlMap{});
  return al_list(
    al_nth(int64_t{0}, r),
    al_nth(int64_t{1}, r),
    al_nth(int64_t{2}, r),
    al_nth(int64_t{3}, r)
  );
}

/// Computes transitive reachability directly on raw Alien-S v2 routine bodies before lowering.
[[nodiscard]] AlVal xa_air_rt_raw_worklist(auto wl, auto visited, auto alias_m, auto body_m, auto target, auto bclo_tbl) {
  if (al_is_null(wl)) {
    return visited;
  } else {
    const auto sym = al_head(wl);
    const auto rest = al_tail(wl);
    const auto ch = al_if(al_is_str(sym), [&]() { return xa_sb_get(sym, alias_m); }, [&]() { return nullptr; });
    if (al_is_null(ch)) {
      return xa_air_rt_raw_worklist(rest, visited, alias_m, body_m, target, bclo_tbl);
    } else {
      const auto cname = al_tail(ch);
      if (!(al_is_null(xa_sb_get(cname, visited)))) {
        return xa_air_rt_raw_worklist(rest, visited, alias_m, body_m, target, bclo_tbl);
      } else {
        const auto visited1 = xa_sb_put(cname, true, visited);
        const auto bh = xa_sb_get(cname, body_m);
        const auto refs = al_if(al_is_null(bh), [&]() { return nullptr; }, [&]() { return xa_air_rt_raw_scan_body(al_tail(bh), target, bclo_tbl, nullptr); });
        return xa_air_rt_raw_worklist(
          xa_rev_prepend(refs, rest),
          visited1,
          alias_m,
          body_m,
          target,
          bclo_tbl
        );
      }
    }
  }
}

/// Keeps all static data forms and only the reachable raw routine forms selected by pre-lowering tree shaking.
[[nodiscard]] AlVal xa_air_rt_raw_filter_forms(auto forms, auto visited, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_equal(xa_air_rt_kw_str(al_head(f)), "routine")) {
      const auto nm = xa_air_rt_routine_name(f);
      return xa_air_rt_raw_filter_forms(
        al_tail(forms),
        visited,
        al_if(al_is_null(xa_sb_get(nm, visited)), [&]() { return acc; }, [&]() { return al_cons(f, acc); })
      );
    } else {
      return xa_air_rt_raw_filter_forms(al_tail(forms), visited, al_cons(f, acc));
    }
  }
}

/// Reports whether target lowers runtime impl arms through the static zero-libc chain (legacy static ELF builds).
[[nodiscard]] AlVal xa_air_rt_static_target_p(auto target) {
  return (!(al_is_null(xa_air_rt_in_list_p("static", xa_air_rt_target_chain(target)))));
}

/// Maps every label declared by a PAL data form list to t.
[[nodiscard]] AlVal xa_air_rt_pal_data_label_set(auto ds, auto m) {
  if (al_is_null(ds)) {
    return m;
  } else {
    return xa_air_rt_pal_data_label_set(
      al_tail(ds),
      xa_sb_put(al_nth(int64_t{1}, al_head(ds)), true, m)
    );
  }
}

/// Returns true when a PAL data label is an FFI diagnostic string (`rt_d_ffi_*`) or FFI table (`rt_d_pow10_16`).
[[nodiscard]] AlVal xa_air_rt_pal_ffi_str_p(auto nm) {
  return (((al_len(nm) >= int64_t{9}) && al_equal(al_sub(nm, int64_t{0}, int64_t{9}), "rt_d_ffi_")) ||
    al_equal(nm, "rt_d_pow10_16"));
}

/// Maps PAL data labels that static x86-64 ELFs drop unconditionally (excluding `rt_d_ffi_*`, gated by `rt_ffi_trap_msg`).
[[nodiscard]] AlVal xa_air_rt_pal_nonffi_label_set(auto ds, auto m) {
  if (al_is_null(ds)) {
    return m;
  } else {
    const auto nm = al_nth(int64_t{1}, al_head(ds));
    return xa_air_rt_pal_nonffi_label_set(
      al_tail(ds),
      al_if(al_truthy(xa_air_rt_pal_ffi_str_p(nm)), [&]() { return m; }, [&]() { return xa_sb_put(nm, true, m); })
    );
  }
}

/// Drops PAL-only data forms (--lib lifecycle, thread state, Darwin futex table, and unused FFI strings) on static
/// targets; retains `rt_d_ffi_*` error strings when `keep-ffi` is non-nil (static binary uses `ffi-*`/`sys-fd-*-ptr`).
[[nodiscard]] AlVal xa_air_rt_drop_pal_data(auto forms, auto pal_m, auto keep_ffi, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    return xa_air_rt_drop_pal_data(
      al_tail(forms),
      pal_m,
      keep_ffi,
      [&]() -> AlVal {
        if (al_is_pair(f) &&
          al_equal(xa_air_rt_kw_str(al_head(f)), "data") &&
          al_is_pair(al_tail(f)) &&
          al_is_str(al_nth(int64_t{1}, f)) &&
          al_truthy(xa_sb_has_p(al_nth(int64_t{1}, f), pal_m)) &&
          (!(al_truthy(keep_ffi) && al_truthy(xa_air_rt_pal_ffi_str_p(al_nth(int64_t{1}, f)))))) {
          return acc;
        } else {
          return al_cons(f, acc);
        }
      }()
    );
  }
}

/// Returns the minimal GC, allocation, symbol and core trap routines every shaken raw runtime keeps.
/// Non-core helpers (`rt_b_error`, `rt_arena_*`, `rt_b_string_to_symbol`, `rt_alloc_clo`, `rt_div_zero`,
/// `rt_err_arity_clo`, and dead 1-gen GC helpers) stay reachable only when actually referenced.
[[nodiscard]] AlVal xa_air_rt_shake_core_roots() {
  return al_list(
    "rt_alloc",
    "rt_alloc_slow",
    "rt_rem_slot",
    "rt_gc_run",
    "rt_gc_grow_for",
    "rt_intern_buf",
    "rt_str_alloc",
    "rt_sb_stack_err",
    "rt_prim_oob",
    "rt_fatal_str",
    "rt_restore_heap_regs",
    "rt_err_notfn",
    "rt_err_arity",
    "rt_err_type",
    "rt_err_i64_val",
    "rt_err_catch_depth"
  );
}

/// Minimal core roots for compact shaken builds: GC, allocation, and symbol interning stay live only when reached.
[[nodiscard]] AlVal xa_air_rt_compact_core_roots() {
  return al_list(
    "rt_restore_heap_regs",
    "rt_err_notfn",
    "rt_err_arity",
    "rt_err_type",
    "rt_sb_stack_err",
    "rt_prim_oob"
  );
}

/// Compact core roots for non-JIT `--lib` objects: minimal core trap set.
[[nodiscard]] AlVal xa_air_rt_compact_lib_core_roots() {
  return xa_air_rt_compact_core_roots();
}

/// Transitive runtime dependencies of hand-assembled native trampolines for exact reachability worklists.
[[nodiscard]] AlVal xa_air_rt_tramp_deps(auto key, auto rest) {
  if (al_equal(key, "rt_gc_entry")) {
    return al_cons("rt_gc_run", rest);
  } else if (al_equal(key, "rt_b_xa_try")) {
    return al_cons("rt_intern_buf", al_cons("rt_b_vec", al_cons("rt_arena_unwind_to", al_cons("rt_err_catch_depth", al_cons("rt_fatal_str", al_cons("rt_call_clo", rest))))));
  } else if (al_equal(key, "rt_unwind_return") || al_equal(key, "rt_bad_ret")) {
    return al_cons("rt_err_catch_depth", al_cons("rt_arena_unwind_to", al_cons("rt_fatal_str", rest)));
  } else if (al_equal(key, "rt_catch_barrier")) {
    return al_cons("rt_err_catch_depth", al_cons("rt_arena_unwind_to", al_cons("rt_fatal_str", rest)));
  } else if (al_equal(key, "rt_tail_guard") || al_equal(key, "rt_tail_guard_chk")) {
    return al_cons("rt_err_i64_val", al_cons("rt_err_type", rest));
  } else if (al_equal(key, "rt_call_clo")) {
    return al_cons("rt_err_notfn", al_cons("rt_err_arity_clo", al_cons("rt_err_arity", rest)));
  } else if (al_equal(key, "rt_call_clo_vec")) {
    return al_cons("rt_err_notfn", al_cons("rt_err_type", al_cons("rt_err_not_vec", al_cons("rt_err_arity_clo", al_cons("rt_prim_oob", al_cons("rt_sb_stack_err", rest))))));
  } else if (al_equal(key, "rt_jit_invoke_tramp")) {
    return al_cons("rt_err_arity", rest);
  } else {
    return rest;
  }
}

/// A stock static ELF without a JIT host cannot populate the JIT chain. Bind the same ABI names
/// to the small diagnostic and no-op alternatives without retaining their unreachable JIT bodies.
[[nodiscard]] AlVal xa_air_rt_standalone_jit_alts() {
  return sexp(
    al_cons("rt_b_xa_jit_call", "rt_aot_jit_call"),
    al_cons("rt_w2s_jit_cli_exec", "rt_aot_jit_cli_exec"),
    al_cons("rt_w2s_unwind_try_jit", "rt_aot_jit_unwind")
  );
}

/// Unconditional non-JIT sandbox-mode-2 aliases: in any non-JIT binary TC[320] can never enter sandbox mode 1 or 2,
/// so sandbox-only fuel charges, cap checks, JIT-eval memo cleanup and `*_sb` slow paths are provably unreachable.
[[nodiscard]] AlVal xa_air_rt_nonjit_sb_alts() {
  return sexp(
    al_cons("rt_w2s_jev_memo_end", "rt_aot_jit_unwind"),
    al_cons("rt_w1d_sb_charge", "rt_aot_jit_unwind"),
    al_cons("rt_w1n_sb_charge", "rt_aot_jit_unwind"),
    al_cons("rt_sb_charge", "rt_aot_jit_unwind"),
    al_cons("rt_w1d_sb_fuel_chk", "rt_aot_jit_unwind"),
    al_cons("rt_w1s_chk_cap", "rt_aot_jit_unwind"),
    al_cons("rt_w1d_key_cmp_charge", "rt_aot_jit_unwind"),
    al_cons("rt_w1d_hnode_eq_sb", "rt_err_type"),
    al_cons("rt_w1d_hnode_no_nan_sb", "rt_err_type"),
    al_cons("rt_w1d_string_join_sb", "rt_err_type"),
    al_cons("rt_w1d_substring_sb", "rt_err_type"),
    al_cons("rt_w1d_str_append2_sb", "rt_err_type"),
    al_cons("rt_w1d_nth_sb", "rt_err_type"),
    al_cons("rt_w1d_length_sb", "rt_err_type"),
    al_cons("rt_w1d_hash_bytes_sb", "rt_err_type"),
    al_cons("rt_w2p_sb_sym_cap", "rt_err_type"),
    al_cons("rt_w1s_fatal_sb_mem", "rt_err_type"),
    al_cons("rt_w1n_fatal_sb_mem", "rt_err_type"),
    al_cons("rt_sandbox_mem_err", "rt_err_type"),
    al_cons("rt_sandbox_fuel_err", "rt_err_type")
  );
}

/// Compact no-par alternatives for `--lib` objects that never spawn actors, nodes, futures or work-steal pool jobs.
[[nodiscard]] AlVal xa_air_rt_compact_nopar_alts() {
  return sexp(
    al_cons("rt_sb_unlock_locks", "rt_sb_unlock_locks_nopar"),
    al_cons("rt_lib_stop_threads", "rt_lib_stop_threads_nopar"),
    al_cons("rt_lib_actor_detach", "rt_lib_actor_detach_nopar")
  );
}

/// Closed-world static-ELF aliases for programs with no reachable floats (`!flt-p`), bound to exclusive static-only
/// 3-6 B targets (`rt_lib_stop_threads_nopar` returning 0, `rt_lib_abi_version` returning 1) for AArch64 stub safety.
// local
[[nodiscard]] AlVal xa_air_rt_no_flt_elf_alts() {
  return sexp(
    al_cons("rt_w1d_has_nan", "rt_lib_stop_threads_nopar"),
    al_cons("rt_w1d_eq_self_kind", "rt_lib_stop_threads_nopar"),
    al_cons("rt_b_f64_to_str", "rt_lib_stop_threads_nopar"),
    al_cons("rt_f64_to_str_raw", "rt_lib_stop_threads_nopar"),
    al_cons("rt_ryu_format", "rt_lib_stop_threads_nopar"),
    al_cons("rt_b_f64_add", "rt_lib_stop_threads_nopar"),
    al_cons("rt_b_f64_sub", "rt_lib_stop_threads_nopar"),
    al_cons("rt_b_f64_mul", "rt_lib_stop_threads_nopar"),
    al_cons("rt_b_f64_div", "rt_lib_stop_threads_nopar"),
    al_cons("rt_b_f64_to_int", "rt_lib_stop_threads_nopar"),
    al_cons("rt_b_f64", "rt_lib_stop_threads_nopar"),
    al_cons("rt_b_f64_i64", "rt_lib_stop_threads_nopar"),
    al_cons("rt_f64_from_i64_u", "rt_lib_stop_threads_nopar"),
    al_cons("rt_f64_parse_str", "rt_lib_stop_threads_nopar"),
    al_cons("rt_f64_box", "rt_lib_stop_threads_nopar"),
    al_cons("rt_w1d_cmp_f64", "rt_lib_stop_threads_nopar"),
    al_cons("rt_w1d_has_nan_eq", "rt_lib_abi_version"),
    al_cons("rt_w1d_eq_self_fast", "rt_lib_abi_version"),
    al_cons("rt_w1d_hnode_no_nan", "rt_lib_abi_version")
  );
}

/// Closed-world static-ELF aliases for programs with no reachable `future`/`force` (`!fut-p`).
// local
[[nodiscard]] AlVal xa_air_rt_no_fut_elf_alts() {
  return sexp(
    al_cons("rt_w1s_fut_weak_sweep", "rt_lib_actor_detach_nopar"),
    al_cons("rt_w1s_fut_weak_release_all", "rt_lib_actor_detach_nopar"),
    al_cons("rt_w2p_fut_drain_dead", "rt_lib_actor_detach_nopar"),
    al_cons("rt_w2p_fut_gc_pressure", "rt_lib_actor_detach_nopar"),
    al_cons("rt_w2p_fut_release_blk", "rt_lib_actor_detach_nopar"),
    al_cons("rt_w1s_fut_weak_unmap_tab", "rt_lib_actor_detach_nopar"),
    al_cons("rt_pool_exec_future", "rt_lib_actor_detach_nopar"),
    al_cons("rt_w1s_fut_weak_reg", "rt_lib_actor_detach_nopar")
  );
}

/// Closed-world static-ELF aliases for minimal programs with no arenas, vectors, or file writes.
// local
[[nodiscard]] AlVal xa_air_rt_cli_min_elf_alts() {
  return sexp(
    al_cons("rt_arena_unwind_to", "rt_pal_futex_table_destroy"),
    al_cons("rt_arena_unwind_to_depth", "rt_pal_futex_table_destroy"),
    al_cons("rt_w1s_sync_arenas", "rt_pal_futex_table_destroy"),
    al_cons("rt_w1s_arena_grow", "rt_pal_futex_table_init"),
    al_cons("rt_b_vec", "rt_pal_futex_table_init"),
    al_cons("rt_w1s_file_str_storage", "rt_pal_futex_table_init")
  );
}

/// Closed-world static-ELF subtype and pool-kind aliases, each family bound to its own exclusive 3-6 B target.
// local
[[nodiscard]] AlVal xa_air_rt_sub_elf_alts() {
  return sexp(
    al_cons("rt_b_f64_vec_set", "rt_lib_free_perm_slabs"),
    al_cons("rt_b_f64_vec_ref", "rt_lib_free_perm_slabs"),
    al_cons("rt_b_f64_vec_len", "rt_lib_free_perm_slabs"),
    al_cons("rt_b_f32_vec_set", "rt_lib_release_msgs"),
    al_cons("rt_b_f32_vec_ref", "rt_lib_release_msgs"),
    al_cons("rt_b_f32_vec_len", "rt_lib_release_msgs"),
    al_cons("rt_b_i64_vec_set", "rt_lib_free_orphans_raw"),
    al_cons("rt_b_i64_vec_ref", "rt_lib_free_orphans_raw"),
    al_cons("rt_b_i64_vec_len", "rt_lib_free_orphans_raw"),
    al_cons("rt_b_i32_vec_set", "rt_lib_wake_actors"),
    al_cons("rt_b_i32_vec_ref", "rt_lib_wake_actors"),
    al_cons("rt_b_i32_vec_len", "rt_lib_wake_actors"),
    al_cons("rt_b_u8_vec_set", "rt_lib_evict_handshakes"),
    al_cons("rt_b_u8_vec_ref", "rt_lib_evict_handshakes"),
    al_cons("rt_b_u8_vec_len", "rt_lib_evict_handshakes"),
    al_cons("rt_b_slice_ref", "rt_lib_reap_all"),
    al_cons("rt_b_slice_to_string", "rt_lib_reap_all"),
    al_cons("rt_b_slice_to_symbol", "rt_lib_reap_all"),
    al_cons("rt_w1d_raws_at", "rt_lib_stop_pool"),
    al_cons("rt_w1d_eq_cross_struct", "rt_lib_stop_pool"),
    al_cons("rt_b_pvec_get", "rt_lib_thr_key_set"),
    al_cons("rt_b_pvec_set", "rt_lib_thr_key_set"),
    al_cons("rt_b_pvec_len", "rt_lib_thr_key_set"),
    al_cons("rt_w1d_map_put_unchecked", "rt_lib_thr_key_clear"),
    al_cons("rt_w1d_hnode_eq", "rt_lib_thr_key_clear"),
    al_cons("rt_w1d_hash_hnode", "rt_lib_thr_key_clear"),
    al_cons("rt_w2p_pfold_chunk_entry", "rt_lib_attach_tc"),
    al_cons("rt_w2p_pmap_chunk_entry", "rt_lib_thread_detach")
  );
}

/// Zero-stub standalone ELF aliases resolved directly to their alternative routine addresses on x86-64 (or via
/// branch stubs on AArch64) when parallelism, compile-daemon hooks, `apply`, sandbox paths, or unused subtypes are absent.
[[nodiscard]] AlVal xa_air_rt_zero_stub_alts() {
  return xa_append_fast(
    sexp(
      al_cons("rt_sb_unlock_locks", "rt_sb_unlock_locks_nopar"),
      al_cons("rt_cli_run_comp_daemon", "rt_cli_no_comp_daemon"),
      al_cons("rt_apply_list", "rt_apply_list_zero"),
      al_cons("rt_apply_list", "rt_apply_list_plain"),
      al_cons("rt_fatal_str", "rt_fatal_str_plain"),
      al_cons("rt_intern_buf", "rt_intern_t_only"),
      al_cons("rt_w1s_gc_sweep_syms_2gen", "rt_freeze_noop"),
      al_cons("rt_freeze_const_globals", "rt_freeze_soft_init"),
      al_cons("rt_freeze_const_globals", "rt_freeze_noop"),
      al_cons("rt_print_profile", "rt_print_profile_empty"),
      al_cons("rt_cli_emit_result", "rt_cli_emit_result_scalar"),
      al_cons("rt_b_parse_lisp", "rt_cli_parse_zero_args"),
      al_cons("rt_b_parse_lisp", "rt_cli_parse_zero_args_cstr"),
      al_cons("rt_cli_args_list", "rt_cli_noop_id"),
      al_cons("rt_b_reverse", "rt_cli_noop_id"),
      al_cons("rt_w1s_str_from_cstr", "rt_cli_noop_id"),
      al_cons("rt_cli_run_repl", "rt_err_arity"),
      al_cons("rt_cli_file_arg", "rt_err_arity"),
      al_cons("rt_cli_aln_file_arg", "rt_err_arity"),
      al_cons("rt_cli_aln_manifest", "rt_err_arity"),
      al_cons("rt_cstr_to_num", "rt_err_arity"),
      al_cons("rt_b_string_to_number", "rt_err_arity"),
      al_cons("rt_b_cons", "rt_err_arity"),
      al_cons("rt_b_car", "rt_err_arity"),
      al_cons("rt_b_cdr", "rt_err_arity"),
      al_cons("rt_err_arity_clo", "rt_err_arity")
    ),
    xa_append_fast(
      xa_air_rt_nonjit_sb_alts(),
      xa_append_fast(
        xa_air_rt_no_flt_elf_alts(),
        xa_append_fast(
          xa_air_rt_no_fut_elf_alts(),
          xa_append_fast(xa_air_rt_sub_elf_alts(), xa_air_rt_cli_min_elf_alts())
        )
      )
    )
  );
}

/// True when any runtime symbol reference can invoke variadic `apply` (`rt_b_apply` / `rt_apply_tp`).
[[nodiscard]] AlVal xa_air_rt_refs_use_apply_p(auto refs) {
  if (al_is_null(refs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto nm = al_head(refs);
    return (al_is_str(nm) &&
      (al_equal(nm, "rt_b_apply") ||
        al_equal(nm, "rt_apply_tp") ||
        al_equal(nm, "rt_clo_apply") ||
        al_equal(nm, "rt_w1s_apply")));
  }())) {
    return true;
  } else {
    return xa_air_rt_refs_use_apply_p(al_tail(refs));
  }
}

/// True when substring `pat` occurs anywhere in string `s`.
// local
[[nodiscard]] AlVal xa_air_rt_diet_has_sub_p(auto s, auto pat) {
  return (al_string_find(s, pat, int64_t{0}) >= int64_t{0});
}

/// Accumulate lower 8 capability bits (flt, fut, f64v, f32v, i64v, i32v, u8v, slice) for symbol `nm`.
// local
[[nodiscard]] AlVal xa_air_rt_diet_ref_bits_lo(auto nm, auto bits) {
  const auto b0 = [&]() -> AlVal {
    if (al_truthy(xa_air_rt_diet_has_sub_p(nm, "f64")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "f32")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "f16")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "ryu")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "parse_lisp")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "ffi_")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "json")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "raws")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "adc_")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "beam_")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "rng_")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "code_rows")) ||
      al_equal(nm, "rt_b_i64_vec_hash_sum") ||
      al_equal(nm, "rt_b_i64_vec_radix_part8")) {
      return (bits | int64_t{1});
    } else {
      return bits;
    }
  }();
  const auto b1 = [&]() -> AlVal {
    if (al_string_eq_at(nm, int64_t{0}, "rt_b_future") ||
      al_string_eq_at(nm, int64_t{0}, "rt_b_force") ||
      al_string_eq_at(nm, int64_t{0}, "rt_clo_future") ||
      al_string_eq_at(nm, int64_t{0}, "rt_clo_force") ||
      al_equal(nm, "rt_acr_future") ||
      al_equal(nm, "rt_acr_force") ||
      al_equal(nm, "rt_pool_exec_future")) {
      return (b0 | int64_t{2});
    } else {
      return b0;
    }
  }();
  const auto b2 = [&]() -> AlVal {
    if (al_truthy(xa_air_rt_diet_has_sub_p(nm, "f64_vec")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "f64v")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "adc_")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "beam_")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "code_rows")) ||
      al_equal(nm, "rt_b_i64_vec_hash_sum") ||
      al_equal(nm, "rt_b_i64_vec_radix_part8")) {
      return (b1 | int64_t{4});
    } else {
      return b1;
    }
  }();
  const auto b3 = [&]() -> AlVal {
    if (al_truthy(xa_air_rt_diet_has_sub_p(nm, "f32_vec")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "f32v")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "beam_")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "rng_"))) {
      return (b2 | int64_t{8});
    } else {
      return b2;
    }
  }();
  const auto b4 = [&]() -> AlVal {
    if (al_truthy(xa_air_rt_diet_has_sub_p(nm, "i64_vec")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "i64v")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "ecc_")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "pq_")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "pqmul")) ||
      al_equal(nm, "rt_b_i32_vec_hist")) {
      return (b3 | int64_t{16});
    } else {
      return b3;
    }
  }();
  const auto b5 = [&]() -> AlVal {
    if (al_truthy(xa_air_rt_diet_has_sub_p(nm, "i32_vec")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "i32v")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "beam_")) ||
      al_equal(nm, "rt_b_f64_vec_filter_sel")) {
      return (b4 | int64_t{32});
    } else {
      return b4;
    }
  }();
  const auto b6 = [&]() -> AlVal {
    if (al_truthy(xa_air_rt_diet_has_sub_p(nm, "u8_vec")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "u8v")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "u8_copy")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "u8_fill")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "u8_set")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "beam_")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "code_rows")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "pread_u8")) ||
      al_truthy(xa_air_rt_diet_has_sub_p(nm, "mmap_read_u8")) ||
      al_equal(nm, "rt_b_f64_vec_mask_filter") ||
      al_equal(nm, "rt_b_i32_vec_mask_range") ||
      al_equal(nm, "rt_b_i64_vec_count_distinct_sel") ||
      al_equal(nm, "rt_b_i64_vec_hash_sum") ||
      al_equal(nm, "rt_b_sys_fd_read_bytes") ||
      al_equal(nm, "rt_ffi_read_bytes") ||
      al_string_eq_at(nm, int64_t{0}, "rt_b_r5_") ||
      al_string_eq_at(nm, int64_t{0}, "rt_fbip_r5_")) {
      return (b5 | int64_t{64});
    } else {
      return b5;
    }
  }();
  if (al_truthy(xa_air_rt_diet_has_sub_p(nm, "slice"))) {
    return (b6 | int64_t{128});
  } else {
    return b6;
  }
}

/// True when `rtn` is the multiplexed R5 builtin entrypoint eligible for per-codec specialization.
// local
[[nodiscard]] AlVal xa_air_r5sp_target_p(auto rtn) {
  return (al_equal(rtn, "rt_b_u8_vec_png_unfilter_row") ||
    al_equal(rtn, "rt_fbip_u8_vec_png_unfilter_row"));
}

/// Quick check whether any instruction or terminator in block `blk` calls the multiplexed R5 entrypoint.
// local
[[nodiscard]] AlVal xa_air_r5sp_blk_has_p(auto insts, auto i, auto n, auto tm) {
  if (i >= n) {
    const auto top = xa_air_term_op(tm);
    const auto targs = xa_air_term_args(tm);
    return al_and(
      al_equal(al_if(al_is_str(top), [&]() { return top; }, [&]() { return al_str(top); }), "tailcall.rt"),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(targs),
          [&]() -> AlVal {
            return xa_air_r5sp_target_p(xa_air_v_callee_name(targs));
          }
        );
      }
    );
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_inst_op(ins);
    const auto args = xa_air_inst_args(ins);
    if (al_equal(al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); }), "call.rt") &&
      al_is_pair(args) &&
      al_truthy(xa_air_r5sp_target_p(xa_air_v_callee_name(args)))) {
      return true;
    } else {
      return xa_air_r5sp_blk_has_p(insts, al_fx_add(i, int64_t{1}), n, tm);
    }
  }
}

/// Quick check whether any block in `blocks` calls the multiplexed R5 entrypoint.
// local
[[nodiscard]] AlVal xa_air_r5sp_blks_has_p(auto blocks, auto i, auto nb) {
  if (i >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, i);
    if (al_truthy(xa_air_r5sp_blk_has_p(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      xa_air_blk_term(blk)
    ))) {
      return true;
    } else {
      return xa_air_r5sp_blks_has_p(blocks, al_fx_add(i, int64_t{1}), nb);
    }
  }
}

/// Quick module-level check whether any function in `fns` calls the multiplexed R5 entrypoint.
// local
[[nodiscard]] AlVal xa_air_r5sp_mod_has_p(auto fns) {
  if (al_is_null(fns)) {
    return nullptr;
  } else if (al_truthy(xa_air_r5sp_blks_has_p(
    xa_air_fn_blocks(al_head(fns)),
    int64_t{0},
    al_len(xa_air_fn_blocks(al_head(fns)))
  ))) {
    return true;
  } else {
    return xa_air_r5sp_mod_has_p(al_tail(fns));
  }
}

/// Resolve an AIR-L i64 operand to a constant integer from `imm-i` or `ci64-m`, else nil.
// local
[[nodiscard]] AlVal xa_air_r5sp_i64(auto opnd, auto ci64_m) {
  if (!al_is_pair(opnd)) {
    return nullptr;
  } else if (al_eq(al_head(opnd), al_sym("imm-i"))) {
    return al_cons(true, al_nth(int64_t{1}, opnd));
  } else if (al_eq(al_head(opnd), al_sym("var"))) {
    return al_get(ci64_m, al_nth(int64_t{1}, opnd));
  } else {
    return nullptr;
  }
}

/// Resolve an AIR-L val operand to a known constant fixnum `(t . K)` from `cfix-m`, else nil.
// local
[[nodiscard]] AlVal xa_air_r5sp_cfix(auto opnd, auto cfix_m) {
  if (al_is_pair(opnd) && al_eq(al_head(opnd), al_sym("var"))) {
    return al_get(cfix_m, al_nth(int64_t{1}, opnd));
  } else {
    return nullptr;
  }
}

/// True when an AIR-L val operand is proven to be a fixnum in `0..6`.
// local
[[nodiscard]] AlVal xa_air_r5sp_in06_p(auto opnd, auto in06_m) {
  return (al_is_pair(opnd) &&
    al_eq(al_head(opnd), al_sym("var")) &&
    (!(al_is_null(al_get(in06_m, al_nth(int64_t{1}, opnd))))));
}

/// Propagate `ci64-m`, `cfix-m`, and `in06-m` across one block's instructions.
// local
[[nodiscard]] AlVal xa_air_r5sp_scan_insts(auto insts, auto i, auto n, auto ret06_m, auto ci64, auto cfix, auto in06, auto chg) {
  if (i >= n) {
    return al_list(ci64, cfix, in06, chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    if (al_is_null(dsts) || (!al_is_null(al_tail(dsts)))) {
      return xa_air_r5sp_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        ret06_m,
        ci64,
        cfix,
        in06,
        chg
      );
    } else {
      const auto dn = al_head(al_head(dsts));
      const auto op0 = xa_air_inst_op(ins);
      const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
      const auto args = xa_air_inst_args(ins);
      const auto r = [&]() -> AlVal {
        if (al_equal(op, "h.const") && al_is_pair(args)) {
          const auto a0 = al_nth(int64_t{0}, args);
          if (al_is_pair(a0) &&
            al_eq(al_head(a0), al_sym("imm-i")) &&
            al_truthy(xa_air_l_fixnum_fits(al_nth(int64_t{1}, a0)))) {
            const auto k = al_nth(int64_t{1}, a0);
            const auto c2 = al_is_null(al_get(cfix, dn));
            const auto c3 = ((k >= int64_t{0}) && (k <= int64_t{6}) && al_is_null(al_get(in06, dn)));
            return al_list(
              ci64,
              al_if(al_truthy(c2), [&]() { return al_put(cfix, dn, al_cons(true, k)); }, [&]() { return cfix; }),
              al_if(al_truthy(c3), [&]() { return al_put(in06, dn, true); }, [&]() { return in06; }),
              al_or(chg, [&]() -> AlVal { return al_or(c2, [&]() -> AlVal { return c3; }); })
            );
          } else {
            return al_list(ci64, cfix, in06, chg);
          }
        } else if (al_equal(op, "l.const") || al_equal(op, "l.mov")) {
          const auto a0 = al_if(al_is_pair(args), [&]() { return al_nth(int64_t{0}, args); }, [&]() { return nullptr; });
          const auto iv = xa_air_r5sp_i64(a0, ci64);
          const auto fv = xa_air_r5sp_cfix(a0, cfix);
          const auto i06 = xa_air_r5sp_in06_p(a0, in06);
          const auto c1 = ((!al_is_null(iv)) && al_is_null(al_get(ci64, dn)));
          const auto c2 = ((!al_is_null(fv)) && al_is_null(al_get(cfix, dn)));
          const auto c3 = al_and(i06, [&]() -> AlVal { return al_is_null(al_get(in06, dn)); });
          return al_list(
            al_if(al_truthy(c1), [&]() { return al_put(ci64, dn, iv); }, [&]() { return ci64; }),
            al_if(al_truthy(c2), [&]() { return al_put(cfix, dn, fv); }, [&]() { return cfix; }),
            al_if(al_truthy(c3), [&]() { return al_put(in06, dn, true); }, [&]() { return in06; }),
            al_or(
              chg,
              [&]() -> AlVal {
                return al_or(c1, [&]() -> AlVal { return al_or(c2, [&]() -> AlVal { return c3; }); });
              }
            )
          );
        } else if (al_equal(op, "l.shl") && al_is_pair(args) && al_is_pair(al_tail(args))) {
          const auto av = xa_air_r5sp_i64(al_nth(int64_t{0}, args), ci64);
          const auto bv = xa_air_r5sp_i64(al_nth(int64_t{1}, args), ci64);
          const auto ok = ((!al_is_null(av)) &&
            (!al_is_null(bv)) &&
            (al_tail(bv) == int64_t{3}) &&
            (al_tail(av) >= int64_t{-1000000}) &&
            (al_tail(av) <= int64_t{1000000}) &&
            al_is_null(al_get(ci64, dn)));
          return al_list(
            al_if(al_truthy(ok), [&]() { return al_put(ci64, dn, al_cons(true, (al_tail(av) * int64_t{8}))); }, [&]() { return ci64; }),
            cfix,
            in06,
            al_or(chg, [&]() -> AlVal { return ok; })
          );
        } else if (al_equal(op, "l.fix.word") && al_is_pair(args)) {
          const auto wv = xa_air_r5sp_i64(al_nth(int64_t{0}, args), ci64);
          if ((!al_is_null(wv)) &&
            al_truthy(xa_air_l_fixnum_fits(al_tail(wv))) &&
            ((al_tail(wv) & int64_t{7}) == int64_t{0})) {
            const auto k = al_shr(al_tail(wv), int64_t{3});
            const auto c2 = al_is_null(al_get(cfix, dn));
            const auto c3 = ((k >= int64_t{0}) && (k <= int64_t{6}) && al_is_null(al_get(in06, dn)));
            return al_list(
              ci64,
              al_if(al_truthy(c2), [&]() { return al_put(cfix, dn, al_cons(true, k)); }, [&]() { return cfix; }),
              al_if(al_truthy(c3), [&]() { return al_put(in06, dn, true); }, [&]() { return in06; }),
              al_or(chg, [&]() -> AlVal { return al_or(c2, [&]() -> AlVal { return c3; }); })
            );
          } else {
            return al_list(ci64, cfix, in06, chg);
          }
        } else if (al_equal(op, "select") &&
          al_is_pair(args) &&
          al_is_pair(al_tail(args)) &&
          al_is_pair(al_tail(al_tail(args)))) {
          const auto a1 = al_nth(int64_t{1}, args);
          const auto a2 = al_nth(int64_t{2}, args);
          const auto f1 = xa_air_r5sp_cfix(a1, cfix);
          const auto f2 = xa_air_r5sp_cfix(a2, cfix);
          const auto c2 = ((!al_is_null(f1)) &&
            (!al_is_null(f2)) &&
            (al_tail(f1) == al_tail(f2)) &&
            al_is_null(al_get(cfix, dn)));
          const auto c3 = al_and(
            xa_air_r5sp_in06_p(a1, in06),
            [&]() -> AlVal {
              return al_and(
                xa_air_r5sp_in06_p(a2, in06),
                [&]() -> AlVal {
                  return al_is_null(al_get(in06, dn));
                }
              );
            }
          );
          return al_list(
            ci64,
            al_if(al_truthy(c2), [&]() { return al_put(cfix, dn, f1); }, [&]() { return cfix; }),
            al_if(al_truthy(c3), [&]() { return al_put(in06, dn, true); }, [&]() { return in06; }),
            al_or(chg, [&]() -> AlVal { return al_or(c2, [&]() -> AlVal { return c3; }); })
          );
        } else if (al_equal(op, "call") && al_is_pair(args)) {
          const auto cn = xa_air_v_callee_name(args);
          const auto c3 = ((!(al_is_null(al_get(ret06_m, cn)))) && al_is_null(al_get(in06, dn)));
          return al_list(
            ci64,
            cfix,
            al_if(al_truthy(c3), [&]() { return al_put(in06, dn, true); }, [&]() { return in06; }),
            al_or(chg, [&]() -> AlVal { return c3; })
          );
        } else {
          return al_list(ci64, cfix, in06, chg);
        }
      }();
      return xa_air_r5sp_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        ret06_m,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r)
      );
    }
  }
}

/// Propagate `ci64-m`, `cfix-m`, and `in06-m` across all blocks in `blocks`.
// local
[[nodiscard]] AlVal xa_air_r5sp_scan_blks(auto blocks, auto i, auto nb, auto ret06_m, auto ci64, auto cfix, auto in06, auto chg) {
  if (i >= nb) {
    return al_list(ci64, cfix, in06, chg);
  } else {
    const auto blk = al_vec_ref(blocks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto r = xa_air_r5sp_scan_insts(insts, int64_t{0}, al_len(insts), ret06_m, ci64, cfix, in06, chg);
    return xa_air_r5sp_scan_blks(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      ret06_m,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r)
    );
  }
}

/// Record one `blk-ref`'s edge arguments into `edges-m` keyed by target block name.
// local
[[nodiscard]] AlVal xa_air_r5sp_add_bref(auto bref, auto edges_m) {
  if (al_is_pair(bref) && al_eq(al_head(bref), al_sym("blk-ref"))) {
    const auto tgt = al_nth(int64_t{1}, bref);
    const auto eargs = al_nth(int64_t{2}, bref);
    return al_put(edges_m, tgt, al_cons(eargs, al_get(edges_m, tgt)));
  } else {
    return edges_m;
  }
}

/// Collect all `blk-ref` and `sw-arm` edge argument lists from terminator operand list `args`.
// local
[[nodiscard]] AlVal xa_air_r5sp_term_edges(auto args, auto edges_m) {
  if (al_is_null(args)) {
    return edges_m;
  } else {
    const auto op = al_head(args);
    if (al_is_pair(op) && al_eq(al_head(op), al_sym("blk-ref"))) {
      return xa_air_r5sp_term_edges(al_tail(args), xa_air_r5sp_add_bref(op, edges_m));
    } else if (al_is_pair(op) && al_eq(al_head(op), al_sym("sw-arm"))) {
      return xa_air_r5sp_term_edges(
        al_tail(args),
        xa_air_r5sp_add_bref(al_nth(int64_t{2}, op), edges_m)
      );
    } else {
      return xa_air_r5sp_term_edges(al_tail(args), edges_m);
    }
  }
}

/// Build incoming-edge map `block-name -> list of arg-lists` over all blocks in `blocks`.
// local
[[nodiscard]] AlVal xa_air_r5sp_collect_edges(auto blocks, auto i, auto nb, auto edges_m) {
  if (i >= nb) {
    return edges_m;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, i));
    return xa_air_r5sp_collect_edges(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      xa_air_r5sp_term_edges(xa_air_term_args(tm), edges_m)
    );
  }
}

/// Return `(cons all-in06? common-cfix-or-nil)` across every incoming edge at param index `pidx`.
// local
[[nodiscard]] AlVal xa_air_r5sp_edge_join(auto edges, auto pidx, auto cfix, auto in06, auto all06, auto seen_cf, auto cf_ok, auto cf_val) {
  if (al_is_null(edges)) {
    return al_cons(all06, al_if((al_truthy(seen_cf) && al_truthy(cf_ok)), [&]() { return cf_val; }, [&]() { return nullptr; }));
  } else {
    const auto ea = al_head(edges);
    const auto opnd = al_if((pidx < xa_list_len(ea)), [&]() { return al_nth(pidx, ea); }, [&]() { return nullptr; });
    const auto ok06 = al_and(all06, [&]() -> AlVal { return xa_air_r5sp_in06_p(opnd, in06); });
    const auto fv = al_if(al_truthy(cf_ok), [&]() { return xa_air_r5sp_cfix(opnd, cfix); }, [&]() { return nullptr; });
    if (al_is_null(fv)) {
      return xa_air_r5sp_edge_join(al_tail(edges), pidx, cfix, in06, ok06, seen_cf, nullptr, nullptr);
    } else if (!al_truthy(seen_cf)) {
      return xa_air_r5sp_edge_join(al_tail(edges), pidx, cfix, in06, ok06, true, true, fv);
    } else if (al_tail(fv) == al_tail(cf_val)) {
      return xa_air_r5sp_edge_join(al_tail(edges), pidx, cfix, in06, ok06, true, true, cf_val);
    } else {
      return xa_air_r5sp_edge_join(al_tail(edges), pidx, cfix, in06, ok06, true, nullptr, nullptr);
    }
  }
}

/// Propagate `cfix` and `in06` into one non-entry, non-handler block's parameters.
// local
[[nodiscard]] AlVal xa_air_r5sp_prop_params(auto ps, auto pidx, auto edges, auto cfix, auto in06, auto chg) {
  if (al_is_null(ps)) {
    return al_list(cfix, in06, chg);
  } else {
    const auto pn = al_head(al_head(ps));
    const auto jr = xa_air_r5sp_edge_join(edges, pidx, cfix, in06, true, nullptr, true, nullptr);
    const auto c3 = al_and(al_head(jr), [&]() -> AlVal { return al_is_null(al_get(in06, pn)); });
    const auto c2 = ((!al_is_null(al_tail(jr))) && al_is_null(al_get(cfix, pn)));
    return xa_air_r5sp_prop_params(
      al_tail(ps),
      al_fx_add(pidx, int64_t{1}),
      edges,
      al_if(al_truthy(c2), [&]() { return al_put(cfix, pn, al_tail(jr)); }, [&]() { return cfix; }),
      al_if(al_truthy(c3), [&]() { return al_put(in06, pn, true); }, [&]() { return in06; }),
      al_or(chg, [&]() -> AlVal { return al_or(c2, [&]() -> AlVal { return c3; }); })
    );
  }
}

/// Propagate `cfix` and `in06` into all non-entry block params across `blocks`.
// local
[[nodiscard]] AlVal xa_air_r5sp_prop_blks(auto blocks, auto i, auto nb, auto edges_m, auto cfix, auto in06, auto chg) {
  if (i >= nb) {
    return al_list(cfix, in06, chg);
  } else {
    const auto blk = al_vec_ref(blocks, i);
    const auto ps = xa_air_blk_params(blk);
    const auto bn = xa_air_blk_name(blk);
    const auto edges = al_if((al_is_pair(ps) && (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))), [&]() { return al_get(edges_m, bn); }, [&]() { return nullptr; });
    if (al_is_null(edges)) {
      return xa_air_r5sp_prop_blks(blocks, al_fx_add(i, int64_t{1}), nb, edges_m, cfix, in06, chg);
    } else {
      const auto r = xa_air_r5sp_prop_params(ps, int64_t{0}, edges, cfix, in06, chg);
      return xa_air_r5sp_prop_blks(
        blocks,
        al_fx_add(i, int64_t{1}),
        nb,
        edges_m,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r)
      );
    }
  }
}

/// Run bounded fixpoint (up to 4 rounds) computing `(cons cfix-m in06-m)` for function `fn`.
// local
[[nodiscard]] AlVal xa_air_r5sp_fixpt(auto blocks, auto nb, auto edges_m, auto ret06_m, auto ci64, auto cfix, auto in06, auto rem) {
  const auto r1 = xa_air_r5sp_scan_blks(blocks, int64_t{0}, nb, ret06_m, ci64, cfix, in06, nullptr);
  const auto r2 = xa_air_r5sp_prop_blks(
    blocks,
    int64_t{1},
    nb,
    edges_m,
    al_nth(int64_t{1}, r1),
    al_nth(int64_t{2}, r1),
    al_nth(int64_t{3}, r1)
  );
  if ((rem <= int64_t{1}) || (!(al_truthy(al_nth(int64_t{2}, r2))))) {
    return al_cons(al_nth(int64_t{0}, r2), al_nth(int64_t{1}, r2));
  } else {
    return xa_air_r5sp_fixpt(
      blocks,
      nb,
      edges_m,
      ret06_m,
      al_nth(int64_t{0}, r1),
      al_nth(int64_t{0}, r2),
      al_nth(int64_t{1}, r2),
      al_fx_sub(rem, int64_t{1})
    );
  }
}

/// Analyze one function returning `(cons cfix-m in06-m)`.
// local
[[nodiscard]] AlVal xa_air_r5sp_analyze_fn(auto fn, auto ret06_m) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto edges_m = xa_air_r5sp_collect_edges(blocks, int64_t{0}, nb, AlMap{});
  return xa_air_r5sp_fixpt(blocks, nb, edges_m, ret06_m, AlMap{}, AlMap{}, AlMap{}, int64_t{4});
}

/// True when every return terminator in `blocks` returns a single value in `in06-m` and no `tailcall` exists.
// local
[[nodiscard]] AlVal xa_air_r5sp_rets_in06_p(auto blocks, auto i, auto nb, auto in06, auto seen_ret) {
  if (i >= nb) {
    return seen_ret;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, i));
    const auto top0 = xa_air_term_op(tm);
    const auto top = al_if(al_is_str(top0), [&]() { return top0; }, [&]() { return al_str(top0); });
    const auto targs = xa_air_term_args(tm);
    if (al_equal(top, "ret")) {
      if (al_is_pair(targs) &&
        al_is_null(al_tail(targs)) &&
        al_truthy(xa_air_r5sp_in06_p(al_head(targs), in06))) {
        return xa_air_r5sp_rets_in06_p(blocks, al_fx_add(i, int64_t{1}), nb, in06, true);
      } else {
        return nullptr;
      }
    } else if (al_equal(top, "tailcall") || al_equal(top, "tailcall.rt") || al_equal(top, "tailcall.clo")) {
      return nullptr;
    } else {
      return xa_air_r5sp_rets_in06_p(blocks, al_fx_add(i, int64_t{1}), nb, in06, seen_ret);
    }
  }
}

/// Collect module helper functions whose every return value is a proven fixnum in `0..6` (e.g. `png-r5-flt`).
// local
[[nodiscard]] AlVal xa_air_r5sp_collect_ret06(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto ar = al_if((nb <= int64_t{16}), [&]() { return xa_air_r5sp_analyze_fn(fn, acc); }, [&]() { return nullptr; });
    return xa_air_r5sp_collect_ret06(
      al_tail(fns),
      [&]() -> AlVal {
        if ((!al_is_null(ar)) &&
          al_truthy(xa_air_r5sp_rets_in06_p(blocks, int64_t{0}, nb, al_tail(ar), nullptr))) {
          return al_put(acc, xa_air_fn_name(fn), true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Pick specialized R5 codec runtime suffix for call args `(sym flt bpp ...)`, or nil to keep general dispatcher.
// local
[[nodiscard]] AlVal xa_air_r5sp_pick_sfx(auto args, auto cfix, auto in06) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_pair(al_tail(al_tail(args))))) {
    return nullptr;
  } else {
    const auto flt_op = al_nth(int64_t{1}, args);
    const auto bpp_op = al_nth(int64_t{2}, args);
    const auto fv = xa_air_r5sp_cfix(flt_op, cfix);
    const auto bv = xa_air_r5sp_cfix(bpp_op, cfix);
    if (al_truthy(xa_air_r5sp_in06_p(flt_op, in06))) {
      return "png_core";
    } else if (al_is_null(fv)) {
      return nullptr;
    } else {
      const auto k = al_tail(fv);
      const auto has_b = (!al_is_null(bv));
      const auto b = al_if(al_is_null(bv), [&]() { return int64_t{-1}; }, [&]() { return al_tail(bv); });
      if ((k == int64_t{7}) && al_truthy(has_b) && (b == int64_t{11})) {
        return "pal8_rows";
      } else if ((k == int64_t{7}) && al_truthy(has_b)) {
        return "media_row";
      } else if (k == int64_t{7}) {
        return "media_ext";
      } else if ((k == int64_t{12}) && al_truthy(has_b) && (b == int64_t{4})) {
        return "alpha_splice";
      } else if ((k == int64_t{8}) || (k == int64_t{12})) {
        return "media_row";
      } else if ((k == int64_t{10}) && al_truthy(has_b) && (b == int64_t{11})) {
        return "color_strip420";
      } else if ((k == int64_t{10}) && al_truthy(has_b) && (b == int64_t{15})) {
        return "vp8_fancy_strip";
      } else if ((k == int64_t{11}) && al_truthy(has_b) && (b == int64_t{11})) {
        return "color_strip_rgb420";
      } else if (((k == int64_t{9}) || (k == int64_t{10}) || (k == int64_t{11})) && al_truthy(has_b)) {
        return "color_row";
      } else if ((k == int64_t{9}) || (k == int64_t{10}) || (k == int64_t{11})) {
        return "color_ext";
      } else if (k == int64_t{13}) {
        return "inflate_ext";
      } else if (k == int64_t{14}) {
        return "jpeg_emit_ext";
      } else if (k == int64_t{15}) {
        return "jpeg_enc_row_ext";
      } else if (k == int64_t{16}) {
        return "jpeg_dec_ext";
      } else if (k == int64_t{17}) {
        return "vp8l_dec_ext";
      } else if (k == int64_t{18}) {
        return "vp8l_xform_u8_ext";
      } else if (k == int64_t{19}) {
        return "jpeg_prog_ext";
      } else if (k == int64_t{20}) {
        return "vp8_ext";
      } else {
        return nullptr;
      }
    }
  }
}

/// Rewrite matching `call.rt` instructions in one block to per-codec R5 entrypoints.
// local
[[nodiscard]] AlVal xa_air_r5sp_rw_insts(auto insts, auto i, auto n, auto cfix, auto in06, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }), chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto args = xa_air_inst_args(ins);
    const auto cn = al_if((al_equal(op, "call.rt") && al_is_pair(args)), [&]() { return xa_air_v_callee_name(args); }, [&]() { return ""; });
    const auto sfx = al_if(al_truthy(xa_air_r5sp_target_p(cn)), [&]() { return xa_air_r5sp_pick_sfx(args, cfix, in06); }, [&]() { return nullptr; });
    if (al_is_null(sfx)) {
      return xa_air_r5sp_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cfix,
        in06,
        al_cons(ins, acc),
        chg
      );
    } else {
      const auto pfx = (al_equal(cn, "rt_fbip_u8_vec_png_unfilter_row") ? "rt_fbip_r5_" : "rt_b_r5_");
      const auto nargs = al_cons(al_list(al_sym("imm-sym"), al_cat(pfx, sfx)), al_tail(args));
      const auto nins = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        op0,
        nargs,
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_air_r5sp_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cfix,
        in06,
        al_cons(nins, acc),
        true
      );
    }
  }
}

/// Rewrite matching `call.rt` and `tailcall.rt` sites across all blocks of one function.
// local
[[nodiscard]] AlVal xa_air_r5sp_rw_blks(auto blocks, auto i, auto nb, auto cfix, auto in06, auto acc, auto chg) {
  if (i >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blocks; }), chg);
  } else {
    const auto blk = al_vec_ref(blocks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto ir = xa_air_r5sp_rw_insts(insts, int64_t{0}, al_len(insts), cfix, in06, nullptr, nullptr);
    const auto tm = xa_air_blk_term(blk);
    const auto top0 = xa_air_term_op(tm);
    const auto top = al_if(al_is_str(top0), [&]() { return top0; }, [&]() { return al_str(top0); });
    const auto targs = xa_air_term_args(tm);
    const auto cn = al_if((al_equal(top, "tailcall.rt") && al_is_pair(targs)), [&]() { return xa_air_v_callee_name(targs); }, [&]() { return ""; });
    const auto sfx = al_if(al_truthy(xa_air_r5sp_target_p(cn)), [&]() { return xa_air_r5sp_pick_sfx(targs, cfix, in06); }, [&]() { return nullptr; });
    const auto ntm = [&]() -> AlVal {
      if (al_is_null(sfx)) {
        return tm;
      } else {
        const auto pfx = (al_equal(cn, "rt_fbip_u8_vec_png_unfilter_row") ? "rt_fbip_r5_" : "rt_b_r5_");
        return xa_air_mk_term(
          top0,
          al_cons(al_list(al_sym("imm-sym"), al_cat(pfx, sfx)), al_tail(targs)),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    const auto bchg = al_or(al_tail(ir), [&]() -> AlVal { return (!al_is_null(sfx)); });
    const auto nblk = [&]() -> AlVal {
      if (al_truthy(bchg)) {
        return xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_head(ir),
          ntm,
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_r5sp_rw_blks(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      cfix,
      in06,
      al_cons(nblk, acc),
      al_or(chg, [&]() -> AlVal { return bchg; })
    );
  }
}

/// Rewrite all functions in `fns` that reference the multiplexed R5 entrypoint.
// local
[[nodiscard]] AlVal xa_air_r5sp_rw_fns(auto fns, auto ret06_m, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    if (!(al_truthy(xa_air_r5sp_blks_has_p(blocks, int64_t{0}, nb)))) {
      return xa_air_r5sp_rw_fns(al_tail(fns), ret06_m, al_cons(fn, acc));
    } else {
      const auto ar = xa_air_r5sp_analyze_fn(fn, ret06_m);
      const auto rr = xa_air_r5sp_rw_blks(blocks, int64_t{0}, nb, al_head(ar), al_tail(ar), nullptr, nullptr);
      const auto nfn = [&]() -> AlVal {
        if (al_truthy(al_tail(rr))) {
          return xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            al_head(rr),
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            xa_air_fn_attrs(fn)
          );
        } else {
          return fn;
        }
      }();
      return xa_air_r5sp_rw_fns(al_tail(fns), ret06_m, al_cons(nfn, acc));
    }
  }
}

/// Specialize calls to `rt_{b,fbip}_u8_vec_png_unfilter_row` into per-codec `rt_{b,fbip}_r5_*` entrypoints
/// so single-codec `--lib -Os` builds tree-shake all unrelated cross-codec R5 runtime code automatically.
[[nodiscard]] AlVal xa_air_rt_r5_split_fns(auto fns) {
  if (!al_truthy(xa_air_r5sp_mod_has_p(fns))) {
    return fns;
  } else {
    return xa_air_r5sp_rw_fns(fns, xa_air_r5sp_collect_ret06(fns, AlMap{}), nullptr);
  }
}

