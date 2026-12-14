// [Alien pure view (cpp) | 259 fns, 0 structs | 3 effectful]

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
template <typename A, typename B> inline auto al_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) {
    return static_cast<double>(a) / static_cast<double>(b);
  } else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);
    if (y == 0) throw std::runtime_error("division by zero");
    if (x == (-9223372036854775807LL - 1) && y == -1) return static_cast<int64_t>(-9223372036854775807LL - 1);
    const int64_t q = x / y, r = x % y;
    return (r != 0 && ((x < 0) != (y < 0))) ? (q - 1) : q;
  } else { (void)a; (void)b; return AlVal{}; }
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
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }

[[nodiscard]] AlVal xa_tr_rec_canon(auto ty);
[[nodiscard]] AlVal xa_tr_has_rec_p(auto stk);
[[nodiscard]] AlVal xa_tr_unstruct(auto ty, auto tvs);
[[nodiscard]] AlVal xa_tr_unstruct_list(auto xs, auto tvs, auto acc);
[[nodiscard]] AlVal xa_tr_ty_comp_1(auto ty);
[[nodiscard]] AlVal xa_tr_ty_comp_args(auto xs, auto acc);
[[nodiscard]] AlVal xa_tr_ty_arg_comp(auto x);
[[nodiscard]] AlVal xa_tr_ty_comp_join(auto acc, auto c);
[[nodiscard]] AlVal xa_tr_exp_seeded(auto ks, auto ctx);
[[nodiscard]] AlVal xa_tr_exp_recs(auto recs, auto tp, auto ctx, auto acc);
[[nodiscard]] AlVal xa_tr_subst_tp1(auto ty, auto tp, auto tysym);
[[nodiscard]] AlVal xa_tr_subst_one(auto ty, auto tyenv);
[[nodiscard]] AlVal xa_tr_all_supers(auto tlow, auto ctx);
[[nodiscard]] AlVal xa_tr_add_trait_1(auto f, auto ctx);
[[nodiscard]] AlVal xa_tr_ctr_binds(auto tps, auto ips, auto acc);
[[nodiscard]] AlVal xa_tr_rev_onto(auto acc, auto tail);
[[nodiscard]] AlVal xa_tr_chk_ctr_capture(auto cs, auto tps, auto ips, auto mdisp, auto tdisp, auto tydisp, auto tn);
[[nodiscard]] AlVal xa_tr_pname_set(auto tps, auto acc);
[[nodiscard]] AlVal xa_tr_ctr_capture_hit(auto cs, auto tset, auto iset, auto refs, auto tn);
[[nodiscard]] AlVal xa_tr_capture_preds(auto ps, auto tset, auto iset, auto refs, auto tn);
[[nodiscard]] AlVal xa_tr_ref_tn(auto ctx);
[[nodiscard]] AlVal xa_tr_capture_key(auto ks, auto tset, auto iset);
[[nodiscard]] AlVal xa_tr_carry_ctrs(auto cs, auto binds, auto acc);
[[nodiscard]] AlVal xa_tr_dm_list(auto xs, auto tp, auto tysym, auto acc);
[[nodiscard]] AlVal xa_tr_dm_expr(auto x, auto tp, auto tysym);
[[nodiscard]] AlVal xa_tr_dm_bnds(auto bs, auto tp, auto tysym, auto acc);
[[nodiscard]] AlVal xa_tr_dm_bnd(auto b, auto tp, auto tysym);
[[nodiscard]] AlVal xa_tr_dm_binder(auto v, auto tp, auto tysym);
[[nodiscard]] AlVal xa_tr_dm_binders(auto ps, auto tp, auto tysym, auto acc);
[[nodiscard]] AlVal xa_tr_dm_lambda(auto x, auto tp, auto tysym);
[[nodiscard]] AlVal xa_tr_dm_lam_rest(auto rest, auto tp, auto tysym);
[[nodiscard]] AlVal xa_tr_impl_notes(auto ctx);
[[nodiscard]] AlVal xa_tr_reserved_name_p(auto nm);
[[nodiscard]] AlVal xa_tr_cons_method_name(auto m, auto acc);
[[nodiscard]] AlVal xa_tr_impl_owner_loop(auto xs);
[[nodiscard]] AlVal xa_tr_note_inherited(auto ds, auto tmod, auto ctx);
[[nodiscard]] AlVal xa_tr_super_ok_p(auto slow, auto rec, auto ctx);
[[nodiscard]] AlVal xa_tr_psuper_ok_p(auto slow, auto ty, auto cps, auto ctx);
[[nodiscard]] AlVal xa_tr_entail_args(auto stps, auto targs, auto cps, auto ctx);
[[nodiscard]] AlVal xa_tr_entail_one(auto need, auto a, auto cps, auto ctx);
[[nodiscard]] AlVal xa_tr_cp_assoc(auto nm, auto cps);
[[nodiscard]] AlVal xa_tr_traits_cover_p(auto need, auto have);
[[nodiscard]] AlVal xa_tr_meta_params(auto ps, auto acc);
[[nodiscard]] AlVal xa_tr_impl_meta_methods(auto ds, auto tlow, auto tylow, auto bp, auto acc);
[[nodiscard]] AlVal xa_tr_cons_meta(auto m, auto acc);
[[nodiscard]] AlVal xa_tr_decl_p(auto forms);
[[nodiscard]] AlVal xa_tr_seed_supers(auto ss, auto acc);
[[nodiscard]] AlVal xa_tr_seed_methods(auto ms, auto tp, auto acc);
[[nodiscard]] AlVal xa_tr_seed_loop(auto forms, auto ctx);
[[nodiscard]] AlVal xa_tgx_first_unlinkable(auto ks, auto dtab, auto privmap);
[[nodiscard]] AlVal xa_tgx_frees(auto f, auto dtab);
[[nodiscard]] AlVal xa_tgx_lower_set(auto xs, auto acc);
[[nodiscard]] AlVal xa_tgx_frees_keep(auto ks, auto dtab, auto acc);
[[nodiscard]] AlVal xa_tgx_iface_records_core(auto forms0, auto ifm, auto pins, auto privmap);
[[nodiscard]] AlVal xa_tgx_meta_p(auto m);
[[nodiscard]] AlVal xa_tgx_all_syms_p(auto xs);
[[nodiscard]] AlVal xa_tgx_valid_name_p(auto nm);
[[nodiscard]] AlVal xa_tgx_has_body_p(auto xs);
[[nodiscard]] AlVal xa_tgx_cap_spec_p(auto x);
[[nodiscard]] AlVal xa_tgx_all_bang_p(auto xs);
[[nodiscard]] AlVal xa_tgx_valid_stub_p(auto st, auto nm, auto ar);
[[nodiscard]] AlVal xa_tgx_valid_frees_p(auto xs);
[[nodiscard]] AlVal xa_tgx_chk_stubs_loop(auto defs, auto used, auto ctx, auto acc);
[[nodiscard]] AlVal xa_tgx_chk_stub(auto nm, auto g, auto ctx);
[[nodiscard]] AlVal xa_tgx_sig_names(auto items, auto acc);
[[nodiscard]] AlVal xa_tgx_link_sig_items(auto recs, auto seen, auto acc);
[[nodiscard]] AlVal xa_tgx_link_sig_one(auto ls, auto seen, auto acc);
[[nodiscard]] AlVal xa_tr_k2(auto a, auto b);
[[nodiscard]] AlVal xa_tr_k3(auto a, auto b, auto c);

/// Caps the monomorphization chain so mutually instantiating constrained generics fail closed instead of
/// specializing forever.
[[nodiscard]] AlVal xa_tr_depth_cap() {
  return int64_t{16};
}

/// Tests whether a character code is ASCII lowercase or a digit, the bytes a z-encoded component keeps verbatim
/// (`z` itself excepted, which `xa-tr-zenc-loop` doubles).
[[nodiscard]] AlVal xa_tr_mangle_ok_p(auto c) {
  return (((c >= int64_t{97}) && (c <= int64_t{122})) || ((c >= int64_t{48}) && (c <= int64_t{57})));
}

/// Lowercase hex digit of one nibble, the alphabet of the `z<hh>` byte escape.
[[nodiscard]] AlVal xa_tr_hex_digit(auto v) {
  return al_sub("0123456789abcdef", v, (v + int64_t{1}));
}

/// Z-encodes a lowercased component byte by byte: `z` doubles to `zz`, `[a-y0-9]` is kept and any other byte
/// becomes `z` plus its two hex digits. Decoding is left to right and unambiguous (a `z` is followed by `z` or by
/// a hex digit), and the result never contains `_`, the separator of every generated name.
[[nodiscard]] AlVal xa_tr_zenc_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(s, i);
    return xa_tr_zenc_loop(
      s,
      (i + int64_t{1}),
      n,
      al_cat(acc, [&]() -> AlVal {
        if (al_equal(c, int64_t{122})) {
          return "zz";
        } else if (al_truthy(xa_tr_mangle_ok_p(c))) {
          return al_sub(s, i, (i + int64_t{1}));
        } else {
          return al_cat("z", al_cat(xa_tr_hex_digit(al_div(c, int64_t{16})), xa_tr_hex_digit((c - (int64_t{16} * al_div(c, int64_t{16}))))));
        }
      }())
    );
  }
}

/// Lowercases a trait, type or method name and z-encodes it into one component of a generated name.
[[nodiscard]] AlVal xa_tr_zenc(auto s) {
  const auto low = al_string_downcase(s);
  return xa_tr_zenc_loop(low, int64_t{0}, al_len(low), "");
}

/// Value of one lowercase hex digit of a `z<hh>` escape, or -1 for any other byte.
[[nodiscard]] AlVal xa_tr_hex_val(auto c) {
  if ((c >= int64_t{48}) && (c <= int64_t{57})) {
    return (c - int64_t{48});
  } else if ((c >= int64_t{97}) && (c <= int64_t{102})) {
    return (c - int64_t{87});
  } else {
    return int64_t{-1};
  }
}

/// Decodes one z-encoded component left to right, the inverse of `xa-tr-zenc-loop` (`zz` is `z`, `z<hh>` the byte
/// with those hex digits, any other byte itself); nil when the component is not a well-formed encoding.
[[nodiscard]] AlVal xa_tr_zdec_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else if (!(al_equal(al_at(s, i), int64_t{122}))) {
    return xa_tr_zdec_loop(s, (i + int64_t{1}), n, al_cat(acc, al_sub(s, i, (i + int64_t{1}))));
  } else if (((i + int64_t{1}) < n) && al_equal(al_at(s, (i + int64_t{1})), int64_t{122})) {
    return xa_tr_zdec_loop(s, (i + int64_t{2}), n, al_cat(acc, "z"));
  } else if ((i + int64_t{2}) >= n) {
    return nullptr;
  } else {
    const auto hi = xa_tr_hex_val(al_at(s, (i + int64_t{1})));
    const auto lo = xa_tr_hex_val(al_at(s, (i + int64_t{2})));
    if ((hi < int64_t{0}) || (lo < int64_t{0})) {
      return nullptr;
    } else {
      return xa_tr_zdec_loop(
        s,
        (i + int64_t{3}),
        n,
        al_cat(acc, al_bytes_byte(((hi * int64_t{16}) + lo)))
      );
    }
  }
}

/// Returns the trait-name start offset in an impl helper (`__xat_impl_` -> 11) or parameterized-impl template
/// (`__xat_bimpl_` -> 12), or 0 for any other symbol name.
[[nodiscard]] AlVal xa_tr_helper_trait_off(auto nm) {
  if ((al_len(nm) > int64_t{11}) &&
    al_equal(al_at_c<0>(nm), int64_t{95}) &&
    al_equal(al_at_c<4>(nm), int64_t{116}) &&
    al_equal(al_sub(nm, int64_t{0}, int64_t{11}), "__xat_impl_")) {
    return int64_t{11};
  } else if ((al_len(nm) > int64_t{12}) &&
    al_equal(al_at_c<0>(nm), int64_t{95}) &&
    al_equal(al_at_c<4>(nm), int64_t{116}) &&
    al_equal(al_sub(nm, int64_t{0}, int64_t{12}), "__xat_bimpl_")) {
    return int64_t{12};
  } else {
    return int64_t{0};
  }
}

/// Trait an impl helper `__xat_impl_<trait>_<type>_<method>` or parameterized-impl template
/// `__xat_bimpl_<trait>_<ctor>_<method>` implements a method of, decoded from the first component (`mz2ford` -> `m/ord`),
/// or nil for any other name. Module privacy checks a helper reference as this trait (`xa-mod-priv-fail`).
[[nodiscard]] AlVal xa_tr_helper_trait(auto nm) {
  const auto off = xa_tr_helper_trait_off(nm);
  if (off == int64_t{0}) {
    return nullptr;
  } else {
    const auto e = al_string_find(nm, "_", off);
    if (e <= off) {
      return nullptr;
    } else {
      return xa_tr_zdec_loop(al_sub(nm, off, e), int64_t{0}, (e - off), "");
    }
  }
}

/// Base name of a possibly module-qualified lowercase name: everything after the last `/`, the name itself when
/// it carries no module prefix.
[[nodiscard]] AlVal xa_tr_base_name(auto nm) {
  const auto sl = xa_mod_last_slash(nm, int64_t{0}, int64_t{-1});
  if (sl < int64_t{0}) {
    return nm;
  } else {
    return al_sub(nm, (sl + int64_t{1}), al_len(nm));
  }
}

/// Module a qualified lowercase name belongs to, or nil for an unqualified one.
[[nodiscard]] AlVal xa_tr_name_mod(auto nm) {
  const auto sl = xa_mod_last_slash(nm, int64_t{0}, int64_t{-1});
  if (sl <= int64_t{0}) {
    return nullptr;
  } else {
    return al_sub(nm, int64_t{0}, sl);
  }
}

/// Tests whether a declared trait or trait-method name is a plain name, or the `mod/name` form module flattening
/// gives a declaration written inside `(module ...)`: one `/`, a valid module name before it and a non-empty base
/// name after it. User source can spell neither (`xa-mod-rw-mem-name` rejects a `/` in a declared name), so this
/// keeps a forged qualified name out of the trait table.
[[nodiscard]] AlVal xa_tr_qual_name_ok_p(auto nm) {
  const auto sl = xa_mod_last_slash(nm, int64_t{0}, int64_t{-1});
  if (al_equal(al_len(nm), int64_t{0})) {
    return nullptr;
  } else if (sl < int64_t{0}) {
    return true;
  } else if (al_equal(sl, int64_t{0}) || al_equal(sl, (al_len(nm) - int64_t{1}))) {
    return nullptr;
  } else if (al_string_find(al_sub(nm, int64_t{0}, sl), "/", int64_t{0}) >= int64_t{0}) {
    return nullptr;
  } else {
    return xa_mod_valid_name_p(al_sub(nm, int64_t{0}, sl));
  }
}

/// Builds the impl helper name `__xat_impl_<trait>_<type>_<method>` of the shared naming contract from an
/// already-mangled type component, which is one z-encoded name for a named target and the `_`-joined components
/// of the constructor and its arguments for a structured one (`list_i64`).
[[nodiscard]] AlVal xa_tr_impl_name_c(auto tr, auto comp, auto m) {
  return al_cat("__xat_impl_", al_cat(xa_tr_zenc(tr), al_cat("_", al_cat(comp, al_cat("_", xa_tr_zenc(xa_tr_base_name(m)))))));
}

/// Builds the impl helper name `__xat_impl_<trait>_<type>_<method>` of the shared naming contract. The method
/// component is the trait's own base name: a trait declared inside `(module m ...)` names its methods `m/cmp`
/// and an impl written inside another module defines them under its own prefix, while both describe the one
/// method `cmp` of the one trait `m/Ord`, whose qualified name already keeps the helper apart from every other
/// trait's.
[[nodiscard]] AlVal xa_tr_impl_name(auto tr, auto ty, auto m) {
  return xa_tr_impl_name_c(tr, xa_tr_zenc(ty), m);
}

/// Name of the template definition one method of a parameterized impl lowers to. The template is an ordinary
/// constrained generic over the impl's own type parameters, from which Pass B monomorphizes the
/// `__xat_impl_<trait>_<target>_<method>` helper of each concrete target type it is asked for.
[[nodiscard]] AlVal xa_tr_bimpl_name(auto tr, auto hcomp, auto m) {
  return al_cat("__xat_bimpl_", al_cat(xa_tr_zenc(tr), al_cat("_", al_cat(hcomp, al_cat("_", xa_tr_zenc(xa_tr_base_name(m)))))));
}

/// Tests whether a lowered name is a parameterized impl's method template. Pass B registers one as a
/// constrained generic even when the impl constrains none of its type parameters, so an unconstrained blanket
/// impl is monomorphized through the same worklist as a constrained one.
[[nodiscard]] AlVal xa_tr_bimpl_name_p(auto nm) {
  return ((!al_is_null(nm)) &&
    (al_len(nm) > int64_t{12}) &&
    al_equal(al_sub(nm, int64_t{0}, int64_t{12}), "__xat_bimpl_"));
}

/// Appends one `_<component>` per concrete type argument of a monomorphized instance.
[[nodiscard]] AlVal xa_tr_spec_sfx(auto comps, auto acc) {
  if (al_is_null(comps)) {
    return acc;
  } else {
    return xa_tr_spec_sfx(al_tail(comps), al_cat(acc, al_cat("_", al_head(comps))));
  }
}

/// Builds the specialization name `<fn>__xat_<type>...` of the shared naming contract from the mangled
/// components of its concrete type arguments.
[[nodiscard]] AlVal xa_tr_spec_name(auto fn, auto comps) {
  return al_cat(al_string_downcase(fn), al_cat("__xat", xa_tr_spec_sfx(comps, "")));
}

/// Builds the name `<fn>__xat__chk` of a template's abstract check copy. Its empty first type component sets it
/// apart from every specialization, whose components are never empty.
[[nodiscard]] AlVal xa_tr_chk_name(auto fn) {
  return al_cat(al_string_downcase(fn), "__xat__chk");
}

/// Primitive types a trait may be implemented for, alongside named struct and ADT types. `int` and `num` are the
/// long-form spellings of the numeric builtins: an impl may target either, and a trait method signature or a
/// specialization may name either. Each keys as itself, so `int` and `i64` never share one impl.
[[nodiscard]] AlVal xa_tr_prim_type_p(auto s) {
  return xa_str_in(s, "i64", "f64", "str", "sym", "bool", "int", "num");
}

/// Tests whether a type expression is a `(struct X)` reference, the spelling the alias expander gives a bare struct
/// or ADT name inside an alias body.
[[nodiscard]] AlVal xa_tr_struct_ref_p(auto ty) {
  return (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    al_equal(al_string_downcase(al_str(al_head(ty))), "struct") &&
    al_is_pair(al_tail(ty)) &&
    al_is_null(al_tail(al_tail(ty))) &&
    al_is_sym(al_head(al_tail(ty))) &&
    (!al_is_null(al_head(al_tail(ty)))));
}

/// Returns the lowercase name of a named type expression (a `(struct X)` reference names `x`), or nil for compound
/// and non-type shapes.
[[nodiscard]] AlVal xa_tr_tyname(auto ty) {
  if (al_is_null(ty)) {
    return nullptr;
  } else if (al_is_sym(ty)) {
    return al_string_downcase(al_str(ty));
  } else if (al_truthy(xa_tr_struct_ref_p(ty))) {
    return al_string_downcase(al_str(al_head(al_tail(ty))));
  } else {
    return nullptr;
  }
}

/// Renders a type expression for an error message or for structural type comparison.
[[nodiscard]] AlVal xa_tr_ty_show(auto ty) {
  if (al_is_null(ty)) {
    return "?";
  } else if (al_is_sym(ty)) {
    return al_str(ty);
  } else if (al_is_str(ty)) {
    return ty;
  } else {
    return al_format_sexp(ty);
  }
}

/// Case-insensitive structural key of a type expression, the comparison used by every signature check. A
/// `(struct X)` reference left by alias expansion keys as `x`, the type it names, and every structural record keys
/// in its canonical field order, so two spellings of one record type share one key.
[[nodiscard]] AlVal xa_tr_ty_key(auto ty) {
  return al_string_downcase(xa_tr_ty_show(xa_tr_unstruct(xa_tr_rec_canon(ty), nullptr)));
}

/// Canonical spelling of a type expression: every `(record ...)` inside it with its fields sorted by key label
/// (`&open`, its row variable and `!record` kept, via Feature B's `xa-rec-sort-raw`); the identity when none.
[[nodiscard]] AlVal xa_tr_rec_canon(auto ty) {
  if (al_truthy(xa_tr_has_rec_p(al_list(ty)))) {
    return xa_rec_sort_raw(ty);
  } else {
    return ty;
  }
}

/// Explicit-stack test for a `record` / `!record` head anywhere inside a type expression.
[[nodiscard]] AlVal xa_tr_has_rec_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_null(al_is_pair(al_head(stk)))) {
    return xa_tr_has_rec_p(al_tail(stk));
  } else if (al_truthy(xa_rec_type_p(al_head(stk)))) {
    return true;
  } else {
    return xa_tr_has_rec_p(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
  }
}

/// Replaces every `(struct X)` reference inside a type expression with `X` itself, unless `X` is one of the type
/// variables `tvs` in scope (there the reference is what keeps the struct apart from the variable).
[[nodiscard]] AlVal xa_tr_unstruct(auto ty, auto tvs) {
  if (al_is_null(al_is_pair(ty))) {
    return ty;
  } else if (al_truthy(xa_tr_struct_ref_p(ty))) {
    if (al_truthy(xa_str_in_list_p(al_string_downcase(al_str(al_head(al_tail(ty)))), tvs))) {
      return ty;
    } else {
      return al_head(al_tail(ty));
    }
  } else {
    return xa_tr_unstruct_list(ty, tvs, nullptr);
  }
}

/// Spine walk of `xa-tr-unstruct`, preserving a dotted tail.
[[nodiscard]] AlVal xa_tr_unstruct_list(auto xs, auto tvs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    return xa_tr_rev_onto(acc, xs);
  } else {
    return xa_tr_unstruct_list(al_tail(xs), tvs, al_cons(xa_tr_unstruct(al_head(xs), tvs), acc));
  }
}

/// Canonical identity of an impl target type: the lowercase name of a named type, or the structural key of a
/// constructor application such as `(list i64)`. It keys the `i:` impl table and the `im:` method table, so a
/// concrete impl and the call site that dispatches to it always agree on one spelling for one type.
[[nodiscard]] AlVal xa_tr_ty_ident(auto ty) {
  const auto nm = xa_tr_tyname(ty);
  if (!al_is_null(nm)) {
    return nm;
  } else if (al_is_pair(ty)) {
    return xa_tr_ty_key(ty);
  } else {
    return nullptr;
  }
}

/// Mangled name component of a type expression: a named type gives its own z-encoding, and a constructor
/// application joins the z-encoded head and arguments with `_`, so `(list i64)` reads `list_i64` and
/// `(pair i64 str)` reads `pair_i64_str`. A `_` separator is the one byte a component may contain that a
/// z-encoded name may not, so two types of different nesting could in principle share a component;
/// `xa-tr-chk-impl-name-uniq` and `xa-tr-enqueue` compare the canonical owner key and reject that fail-closed,
/// which keeps one generated helper from silently answering two targets. Records mangle in canonical field order,
/// and the empty closed record `(record)` reads `record`. An argument no component spells gets one anyway
/// (`xa-tr-ty-arg-comp`), so `(list (fn (i64) i64))` reads `list_fn_z28i64z29_i64`. Every `(struct X)` reference is
/// read as `X` first, as `xa-tr-ty-key` reads it, so an alias-expanded `(fn ((struct Pt) i64) i64)` and the written
/// `(fn (Pt i64) i64)` share one component. nil for a non-type shape.
[[nodiscard]] AlVal xa_tr_ty_comp(auto ty) {
  return xa_tr_ty_comp_1(xa_tr_unstruct(xa_tr_rec_canon(ty), nullptr));
}

/// Worker of `xa-tr-ty-comp` over an already canonical type expression with no `(struct X)` reference.
[[nodiscard]] AlVal xa_tr_ty_comp_1(auto ty) {
  const auto nm = xa_tr_tyname(ty);
  if (!al_is_null(nm)) {
    return xa_tr_zenc(nm);
  } else if (al_truthy(xa_rec_type_p(ty)) && al_is_null(al_tail(ty))) {
    return xa_tr_zenc(al_string_downcase(al_str(al_head(ty))));
  } else if (al_is_pair(ty) &&
    al_truthy(xa_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    al_is_pair(al_tail(ty))) {
    return xa_tr_ty_comp_args(al_tail(ty), xa_tr_zenc(al_str(al_head(ty))));
  } else {
    return nullptr;
  }
}

/// Appends one `_<component>` per type argument of a constructor application (`xa-tr-ty-arg-comp`).
[[nodiscard]] AlVal xa_tr_ty_comp_args(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_is_null(al_is_pair(xs)) || al_is_null(acc)) {
    return nullptr;
  } else {
    return xa_tr_ty_comp_args(al_tail(xs), xa_tr_ty_comp_join(acc, xa_tr_ty_arg_comp(al_head(xs))));
  }
}

/// Component of one constructor argument: its own (`xa-tr-ty-comp-1`), else the z-encoding of its printed form (`()`
/// for nil) for a shape no component spells, such as a `fn` type's parameter list `(i64)`, `()` or
/// `((list i64) str)`, a pure `()` effect set or a literal vector length. Printing is injective under the One Reader
/// rule and the encoding holds no `_`, so no two such arguments share a component; a printed form can still meet a type
/// name (`(i64)` and a struct named `|(i64)|`) or a `_` join, which the owner-key checks above and in
/// `xa-trdyn-thunk` reject.
[[nodiscard]] AlVal xa_tr_ty_arg_comp(auto x) {
  const auto c = xa_tr_ty_comp_1(x);
  if (!al_is_null(c)) {
    return c;
  } else if (al_is_null(x)) {
    return xa_tr_zenc("()");
  } else {
    return xa_tr_zenc(al_format_sexp(x));
  }
}

/// Joins one more mangled component onto a constructor's; a nil component (none since `xa-tr-ty-arg-comp`) propagates.
[[nodiscard]] AlVal xa_tr_ty_comp_join(auto acc, auto c) {
  if (al_is_null(c)) {
    return nullptr;
  } else {
    return al_cat(acc, al_cat("_", c));
  }
}

/// Arity of a built-in impl target constructor, or -1 when the head names no built-in container. These are the
/// container types a parameterized or structured impl may target besides the program's own generic types.
[[nodiscard]] AlVal xa_tr_ctor_arity(auto h) {
  if (al_truthy(xa_str_in(h, "list", "vec", "pvec", "?"))) {
    return int64_t{1};
  } else if (al_equal(h, "pair")) {
    return int64_t{2};
  } else {
    return int64_t{-1};
  }
}

/// Diagnostic for a structured impl target whose constructor is applied to the wrong number of arguments.
[[nodiscard]] AlVal xa_tr_ctor_arity_err(auto h, auto n, auto tdisp, auto tydisp) {
  throw std::runtime_error(al_str(al_cat("Impl error: target ", al_cat(tydisp, al_cat(" of trait ", al_cat(tdisp, al_cat(" applies ", al_cat(h, al_cat(" to ", al_cat(al_str(n), " type arguments"))))))))));
}

/// Validates the constructor of a structured impl target: one of the built-in containers at its own arity, or a
/// declared generic struct or ADT at its declared arity. A type seeded from a sibling interface publishes no
/// arity, so any non-empty one is accepted there and the typechecker reports a wrong one.
[[nodiscard]] AlVal xa_tr_chk_ctor(auto h, auto n, auto tdisp, auto tydisp, auto ctx) {
  const auto a = xa_tr_ctor_arity(h);
  const auto hit = xa_avl_get(al_cat("tyn:", h), ctx);
  if (a >= int64_t{0}) {
    if (al_equal(a, n)) {
      return true;
    } else {
      return xa_tr_ctor_arity_err(h, n, tdisp, tydisp);
    }
  } else if (al_is_null(xa_sb_has_p(al_cat("ty:", h), ctx))) {
    throw std::runtime_error(al_str(al_cat("Impl error: unknown target constructor ", al_cat(h, al_cat(" in ", al_cat(tydisp, al_cat(" for trait ", tdisp)))))));
  } else if (al_is_null(hit) || al_equal(al_tail(hit), n)) {
    return true;
  } else {
    return xa_tr_ctor_arity_err(h, n, tdisp, tydisp);
  }
}

/// Records the program's type aliases in the trait table when it has any: its own `(type ...)` declarations and the
/// `__xa_type_meta` records of the sibling interface `xa-tr-seed-ctx` stashed, with the struct and ADT names they
/// may not shadow. Pass A runs before the alias pass, so it expands trait signatures, impl signatures and field
/// types with the same tables the alias pass then applies to the rest of the program.
[[nodiscard]] AlVal xa_tr_alias_env(auto forms, auto ctx) {
  const auto hit = xa_avl_get(" ?ifm", ctx);
  const auto ifm = al_if(al_is_null(hit), [&]() { return nullptr; }, [&]() { return al_tail(hit); });
  if (al_is_null(xa_ta_has_alias_p(forms, ifm))) {
    return ctx;
  } else {
    const auto sdmap = xa_ta_collect_sd_loop(ifm, xa_ta_collect_sd_loop(forms, nullptr));
    const auto tamap = al_head(xa_ta_collect_aliases(forms, sdmap, xa_ta_seed_metas(ifm, sdmap, nullptr), nullptr));
    const auto ctx1 = xa_avl_put(" ?ta", al_cons(sdmap, tamap), ctx);
    return xa_tr_exp_seeded(xa_avl_keys_stk(al_list(ctx1), nullptr), ctx1);
  }
}

/// Re-reads every trait seeded from a sibling interface through the alias tables, so a sibling's signature written
/// against an alias it exports compares like this unit's own (expansion is idempotent on expanded types).
[[nodiscard]] AlVal xa_tr_exp_seeded(auto ks, auto ctx) {
  if (al_is_null(ks)) {
    return ctx;
  } else {
    const auto k = al_head(ks);
    const auto hit = [&]() -> AlVal {
      if (al_is_str(k) &&
        (al_len(k) > int64_t{2}) &&
        al_equal(al_sub(k, int64_t{0}, int64_t{2}), "t:")) {
        return xa_avl_get(k, ctx);
      } else {
        return nullptr;
      }
    }();
    return xa_tr_exp_seeded(
      al_tail(ks),
      [&]() -> AlVal {
        if (al_is_null(hit)) {
          return ctx;
        } else {
          const auto rec = al_tail(hit);
          return xa_avl_put(
            k,
            al_cons(al_nth(int64_t{0}, rec), al_cons(al_nth(int64_t{1}, rec), al_cons(xa_tr_exp_recs(al_nth(int64_t{2}, rec), xa_trmp_trec_tps(rec), ctx, nullptr), al_tail(al_tail(al_tail(rec)))))),
            ctx
          );
        }
      }()
    );
  }
}

/// Expands the type aliases of one type expression the trait passes compare, the type variables `tvs` in scope
/// shadowing aliases of the same name, and unwraps the `(struct X)` references expansion writes. The identity
/// when the program declares no alias.
[[nodiscard]] AlVal xa_tr_exp_ty(auto ty, auto tvs, auto ctx) {
  const auto ta = xa_avl_get(" ?ta", ctx);
  if (al_is_null(ta) || al_is_null(ty)) {
    return ty;
  } else {
    return xa_tr_unstruct(
      xa_ta_rw_type(
        ty,
        xa_ta_tpset_submap(tvs, nullptr),
        al_head(al_tail(ta)),
        al_tail(al_tail(ta)),
        xa_ta_type_lim(int64_t{0})
      ),
      tvs
    );
  }
}

/// Expands the declared type of every `(name . type)` parameter pair.
[[nodiscard]] AlVal xa_tr_exp_params(auto ps, auto tvs, auto ctx, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else {
    return xa_tr_exp_params(
      al_tail(ps),
      tvs,
      ctx,
      al_cons(al_cons(al_head(al_head(ps)), xa_tr_exp_ty(al_tail(al_head(ps)), tvs, ctx)), acc)
    );
  }
}

/// Re-reads a trait's method signatures after alias expansion (the trait parameter shadowing any alias of the same
/// name), so call sites, impl checks and interface metadata all see the types the alias pass gives the program: a
/// `(k Num)` parameter under `(type Num i64)` then accepts an `i64` argument as an ordinary function does. A
/// defaulted method keeps its body in the eighth slot untouched: only its signature is expanded.
[[nodiscard]] AlVal xa_tr_exp_recs(auto recs, auto tp, auto ctx, auto acc) {
  if (al_is_null(xa_avl_get(" ?ta", ctx))) {
    return recs;
  } else if (al_is_null(recs)) {
    return al_reverse(acc);
  } else {
    const auto r = al_head(recs);
    const auto tvs = al_if(al_is_pair(tp), [&]() { return tp; }, [&]() { return al_list(tp); });
    return xa_tr_exp_recs(
      al_tail(recs),
      tp,
      ctx,
      al_cons(al_list(
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        xa_tr_exp_params(al_nth(int64_t{2}, r), tvs, ctx, nullptr),
        xa_tr_exp_ty(al_nth(int64_t{3}, r), tvs, ctx),
        al_nth(int64_t{4}, r),
        al_nth(int64_t{5}, r),
        xa_nth_safe(int64_t{6}, r),
        xa_nth_safe(int64_t{7}, r),
        xa_nth_safe(int64_t{8}, r)
      ), acc)
    );
  }
}

/// Lowercase names of the type parameters of a struct or ADT header `(Name a ...)`, nil for a plain name.
[[nodiscard]] AlVal xa_tr_hdr_tvs(auto hdr, auto acc) {
  if (al_is_null(al_is_pair(hdr))) {
    return al_reverse(acc);
  } else if (al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))) {
    return xa_tr_hdr_tvs(al_tail(hdr), al_cons(al_string_downcase(al_str(al_head(hdr))), acc));
  } else {
    return xa_tr_hdr_tvs(al_tail(hdr), acc);
  }
}

/// Tests whether any `!`-prefixed uniqueness or effect token appears inside a type expression.
[[nodiscard]] AlVal xa_tr_has_bang_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(x)) {
      return xa_tr_has_bang_loop(rem);
    } else if (al_is_sym(x)) {
      if (al_truthy(xa_sym_bang_p(x)) && al_is_null(xa_tref_efftok_p(x))) {
        return true;
      } else {
        return xa_tr_has_bang_loop(rem);
      }
    } else if (al_is_pair(x)) {
      return xa_tr_has_bang_loop(al_cons(al_head(x), al_cons(al_tail(x), rem)));
    } else {
      return xa_tr_has_bang_loop(rem);
    }
  }
}

/// Entry point of the `!unique` / `!effect` ban inside trait method parameter and return types.
[[nodiscard]] AlVal xa_tr_has_bang_p(auto x) {
  return xa_tr_has_bang_loop(al_list(x));
}

/// Substitutes one type-parameter name with a concrete type inside a declared type expression.
[[nodiscard]] AlVal xa_tr_subst_tp(auto ty, auto tp, auto tysym) {
  if (al_is_null(tp)) {
    return xa_trmp_subst_mode(ty, tysym);
  } else if (al_is_null(ty)) {
    return ty;
  } else if (al_is_sym(ty)) {
    if (al_equal(al_string_downcase(al_str(ty)), tp)) {
      return tysym;
    } else {
      return ty;
    }
  } else if (al_is_pair(ty)) {
    return al_cons(xa_tr_subst_tp1(al_head(ty), tp, tysym), xa_tr_subst_tp1(al_tail(ty), tp, tysym));
  } else {
    return ty;
  }
}

/// Indirection keeping `xa-tr-subst-tp` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_tr_subst_tp1(auto ty, auto tp, auto tysym) {
  return xa_tr_subst_tp(ty, tp, tysym);
}

/// Substitutes a whole type-parameter environment inside a declared type expression.
[[nodiscard]] AlVal xa_tr_subst_env(auto ty, auto tyenv) {
  if (al_is_null(ty)) {
    return ty;
  } else if (al_is_sym(ty)) {
    const auto hit = xa_avl_get(al_string_downcase(al_str(ty)), tyenv);
    if (al_is_null(hit)) {
      return ty;
    } else {
      return al_tail(hit);
    }
  } else if (al_is_pair(ty)) {
    return al_cons(xa_tr_subst_one(al_head(ty), tyenv), xa_tr_subst_one(al_tail(ty), tyenv));
  } else {
    return ty;
  }
}

/// Indirection keeping `xa-tr-subst-env` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_tr_subst_one(auto ty, auto tyenv) {
  return xa_tr_subst_env(ty, tyenv);
}

/// Flattens a `(!io !fs)` capability list into lowercase names for order-insensitive comparison.
[[nodiscard]] AlVal xa_tr_norm_effs_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(xs)) {
    return xa_tr_norm_effs_loop(al_tail(xs), al_cons(al_string_downcase(al_str(al_head(xs))), acc));
  } else {
    return al_reverse(acc);
  }
}

/// Normalizes the optional effect clause of a trait or impl method into a comparable name list.
[[nodiscard]] AlVal xa_tr_norm_effs(auto has, auto raw) {
  if (al_is_null(has)) {
    return nullptr;
  } else if (al_is_sym(raw)) {
    return al_list(al_string_downcase(al_str(raw)));
  } else {
    return xa_tr_norm_effs_loop(raw, nullptr);
  }
}

/// Tests membership of one effect name inside a normalized clause.
[[nodiscard]] AlVal xa_tr_eff_member_p(auto e, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(e, al_head(xs))) {
    return true;
  } else {
    return xa_tr_eff_member_p(e, al_tail(xs));
  }
}

/// Tests that every effect of the first clause appears in the second.
[[nodiscard]] AlVal xa_tr_eff_subset_p(auto as, auto bs) {
  if (al_is_null(as)) {
    return true;
  } else if (al_truthy(xa_tr_eff_member_p(al_head(as), bs))) {
    return xa_tr_eff_subset_p(al_tail(as), bs);
  } else {
    return nullptr;
  }
}

/// Compares two effect clauses as sets so declaration order never changes acceptance.
[[nodiscard]] AlVal xa_tr_eff_same_p(auto as, auto bs) {
  return al_and(xa_tr_eff_subset_p(as, bs), [&]() -> AlVal { return xa_tr_eff_subset_p(bs, as); });
}

/// Validates one typed trait method parameter, returning `(name . type)`. A parameter may not be named `result`,
/// the name a contract gives the return value: carried onto an impl, an `ensures` clause would read the argument.
[[nodiscard]] AlVal xa_tr_parse_param(auto p, auto mdisp, auto tdisp) {
  if (al_is_pair(p) &&
    al_truthy(xa_proper_list_p(p)) &&
    al_is_sym(al_head(p)) &&
    al_is_pair(al_tail(p)) &&
    al_is_null(al_tail(al_tail(p)))) {
    if (al_equal(al_string_downcase(al_str(al_head(p))), "result")) {
      throw std::runtime_error(al_str(al_cat("Trait error: method ", al_cat(mdisp, al_cat(" of trait ", al_cat(tdisp, " may not name a parameter result (result names the return value in contracts)"))))));
    } else {
      return al_cons(al_string_downcase(al_str(al_head(p))), al_nth(int64_t{1}, p));
    }
  } else {
    throw std::runtime_error(al_str(al_cat("Trait error: method ", al_cat(mdisp, al_cat(" of trait ", al_cat(tdisp, " requires typed parameters ((x a) ...)"))))));
  }
}

/// Tests whether a parameter list binds the name `result`.
[[nodiscard]] AlVal xa_tr_params_bind_result_p(auto ps) {
  if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else if (al_is_sym(al_head(ps)) && al_equal(al_string_downcase(al_str(al_head(ps))), "result")) {
    return true;
  } else if (al_is_pair(al_head(ps)) &&
    al_is_sym(al_head(al_head(ps))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(ps)))), "result")) {
    return true;
  } else {
    return xa_tr_params_bind_result_p(al_tail(ps));
  }
}

/// Collects and validates the typed parameter list of one trait method.
[[nodiscard]] AlVal xa_tr_parse_params(auto ps, auto mdisp, auto tdisp, auto seen, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(ps))) {
    throw std::runtime_error(al_str(al_cat("Trait error: method ", al_cat(mdisp, al_cat(" of trait ", al_cat(tdisp, " has a malformed parameter list"))))));
  } else {
    const auto pr = xa_tr_parse_param(al_head(ps), mdisp, tdisp);
    [[maybe_unused]] const auto _dup = [&]() -> AlVal {
      if (al_truthy(xa_sb_has_p(al_head(pr), seen))) {
        throw std::runtime_error(al_str(al_cat("Trait error: duplicate parameter ", al_cat(al_head(pr), al_cat(" in method ", al_cat(mdisp, al_cat(" of trait ", tdisp)))))));
      } else {
        return true;
      }
    }();
    return xa_tr_parse_params(
      al_tail(ps),
      mdisp,
      tdisp,
      xa_avl_put(al_head(pr), true, seen),
      al_cons(pr, acc)
    );
  }
}

/// Index of the first parameter declared with the trait's own type parameter: the dispatch position.
[[nodiscard]] AlVal xa_tr_disp_idx(auto ps, auto tp, auto i) {
  if (al_is_null(ps)) {
    return int64_t{-1};
  } else if (al_equal(xa_tr_tyname(al_tail(al_head(ps))), tp)) {
    return i;
  } else {
    return xa_tr_disp_idx(al_tail(ps), tp, (i + int64_t{1}));
  }
}

/// Tests whether a lowercase name belongs to the language itself: a runtime builtin, a special form or definition
/// keyword, a builtin type, a public embedded-stdlib helper, or a contract or declaration keyword. Calls resolve
/// by head name, so a trait method so named would redirect every ordinary call of the builtin (in this unit and in
/// every sibling seeded with the trait) to an impl of the trait author's choosing.
[[nodiscard]] AlVal xa_tr_builtin_name_p(auto nm) {
  return al_or(
    (!al_is_null(xa_builtin_info(nm))),
    [&]() -> AlVal {
      return al_or(
        xa_mac_thread_bad_head_p(nm),
        [&]() -> AlVal {
          return al_or(
            xa_chk_shape_special_p(nm),
            [&]() -> AlVal {
              return al_or(
                xa_builtin_type_name_p(nm),
                [&]() -> AlVal {
                  return al_or(
                    xa_pub_std_name_p(nm),
                    [&]() -> AlVal {
                      return xa_str_in(
                        nm,
                        "t",
                        "nil",
                        "result",
                        "requires",
                        "ensures",
                        "decreases",
                        "trait",
                        "impl",
                        "type",
                        "extern-c",
                        "export-c",
                        "law",
                        "bidi-law",
                        "verify-theorem",
                        "->"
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

/// Tests whether a datum is a capability clause: a `!cap` symbol or a list headed by one.
[[nodiscard]] AlVal xa_tr_cap_spec_p(auto x) {
  return al_or(
    xa_sym_bang_p(x),
    [&]() -> AlVal {
      return al_and(al_is_pair(x), [&]() -> AlVal { return xa_sym_bang_p(al_head(x)); });
    }
  );
}

/// Validates the contract clauses that may follow a trait method's return type and effect clause: each must be a
/// `(requires e)`, `(ensures e)` or `(decreases e ...)` form; anything else is a malformed effect clause.
[[nodiscard]] AlVal xa_tr_chk_contracts(auto cs, auto mdisp, auto tdisp) {
  if (al_is_null(cs)) {
    return true;
  } else if (al_is_pair(cs) &&
    al_is_pair(al_head(cs)) &&
    al_truthy(xa_proper_list_p(al_head(cs))) &&
    al_is_sym(al_head(al_head(cs))) &&
    al_is_pair(al_tail(al_head(cs))) &&
    al_truthy(xa_str_in(
      al_string_downcase(al_str(al_head(al_head(cs)))),
      "requires",
      "ensures",
      "decreases"
    ))) {
    return xa_tr_chk_contracts(al_tail(cs), mdisp, tdisp);
  } else {
    throw std::runtime_error(al_str(al_cat("Trait error: method ", al_cat(mdisp, al_cat(" of trait ", al_cat(tdisp, " has a malformed effect clause"))))));
  }
}

/// Validates one trait method form `(m ((x a) ...) -> R [!eff] [(requires ...) (ensures ...) ...])` into
/// `(mlow mdisp params ret effs dispatch-index contracts)`. The method name may not contain `/`, take a reserved
/// `__xat_` name, or name a builtin, so a trait can never capture a module helper or a builtin call.
[[nodiscard]] AlVal xa_tr_parse_method(auto m, auto tdisp, auto tp) {
  [[maybe_unused]] const auto _sh = [&]() -> AlVal {
    if (al_is_pair(m) &&
      al_truthy(xa_proper_list_p(m)) &&
      al_is_sym(al_head(m)) &&
      (!al_is_null(al_head(m))) &&
      al_is_pair(al_tail(m))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Trait error: malformed method in trait ", tdisp)));
    }
  }();
  const auto mdisp = al_str(al_head(m));
  const auto mlow = al_string_downcase(mdisp);
  [[maybe_unused]] const auto _nm = [&]() -> AlVal {
    if (al_equal(al_len(mdisp), int64_t{0}) ||
      al_is_null(xa_tr_qual_name_ok_p(mlow)) ||
      al_truthy(xa_sym_bang_p(al_head(m)))) {
      throw std::runtime_error(al_str(al_cat("Trait error: invalid method name ", al_cat(mdisp, al_cat(" in trait ", tdisp)))));
    } else if (al_truthy(xa_tr_reserved_name_p(mlow))) {
      throw std::runtime_error(al_str(al_cat("Trait error: forbidden internal compiler name ", al_cat(mlow, ": the __xat_ prefix is reserved for trait lowering"))));
    } else if (al_truthy(xa_tr_builtin_name_p(xa_tr_base_name(mlow)))) {
      throw std::runtime_error(al_str(al_cat("Trait error: method ", al_cat(mdisp, al_cat(" of trait ", al_cat(tdisp, " may not take the name of a builtin, special form or keyword"))))));
    } else {
      return true;
    }
  }();
  const auto ps = al_nth(int64_t{1}, m);
  const auto rest = al_tail(al_tail(m));
  [[maybe_unused]] const auto _ret = [&]() -> AlVal {
    if (al_is_pair(rest) &&
      al_is_sym(al_head(rest)) &&
      al_equal(al_str(al_head(rest)), "->") &&
      al_is_pair(al_tail(rest))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Trait error: method ", al_cat(mdisp, al_cat(" of trait ", al_cat(tdisp, " must declare a return type"))))));
    }
  }();
  const auto ret = al_nth(int64_t{1}, rest);
  const auto tail = al_tail(al_tail(rest));
  const auto has = al_and(al_is_pair(tail), [&]() -> AlVal { return xa_tr_cap_spec_p(al_head(tail)); });
  const auto ctrs = al_if(al_truthy(has), [&]() { return al_tail(tail); }, [&]() { return tail; });
  [[maybe_unused]] const auto _eok = xa_tr_chk_contracts(ctrs, mdisp, tdisp);
  const auto effs = xa_tr_norm_effs(
    has,
    al_if(al_truthy(has), [&]() { return al_head(tail); }, [&]() { return nullptr; })
  );
  [[maybe_unused]] const auto _bor = xa_bor_chk_trait_sig(ps, ret, mdisp, tdisp);
  [[maybe_unused]] const auto _bang = [&]() -> AlVal {
    if (al_truthy(xa_tr_has_bang_p(ps)) || al_truthy(xa_tr_has_bang_p(ret))) {
      throw std::runtime_error(al_str(al_cat("Trait error: uniqueness annotation ! is not supported in the signature of method ", al_cat(mdisp, al_cat(" of trait ", tdisp)))));
    } else {
      return true;
    }
  }();
  const auto params = xa_tr_parse_params(ps, mdisp, tdisp, nullptr, nullptr);
  const auto idx = xa_tr_disp_idx(params, tp, int64_t{0});
  [[maybe_unused]] const auto _idx = [&]() -> AlVal {
    if (al_truthy(tp) && (idx < int64_t{0})) {
      throw std::runtime_error(al_str(al_cat("Trait error: method ", al_cat(mdisp, al_cat(" of trait ", al_cat(tdisp, al_cat(" must take a parameter of type ", tp)))))));
    } else {
      return true;
    }
  }();
  return al_list(mlow, mdisp, params, ret, effs, idx, ctrs);
}

/// Tests whether a trait body entry is a default method definition rather than a body-less method header. The
/// head is matched by base name: module flattening qualifies the method name (`m/le`) and leaves the `def`
/// keyword bare, but a lowered form carrying an older qualified head (`m/def`) still reads as a default.
[[nodiscard]] AlVal xa_tr_dmethod_p(auto m) {
  return al_and(
    al_is_pair(m),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(m),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(al_head(m)),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(al_head(m))),
                [&]() -> AlVal {
                  return al_and(
                    xa_str_in(xa_tr_base_name(al_string_downcase(al_str(al_head(m)))), "def", "defun"),
                    [&]() -> AlVal {
                      return (al_is_pair(al_tail(m)) &&
                        al_is_sym(al_nth(int64_t{1}, m)) &&
                        (!(al_is_null(al_nth(int64_t{1}, m)))) &&
                        al_is_pair(al_tail(al_tail(m))));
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

/// Splits the leading `requires` / `ensures` / `decreases` clauses off a default method body, returning
/// `(contract-clauses . remaining-body)`.
[[nodiscard]] AlVal xa_tr_split_ctrs(auto body, auto acc) {
  if (al_is_pair(body) &&
    al_is_pair(al_head(body)) &&
    al_is_sym(al_head(al_head(body))) &&
    (!al_is_null(al_head(al_head(body)))) &&
    al_truthy(xa_str_in(
      al_string_downcase(al_str(al_head(al_head(body)))),
      "requires",
      "ensures",
      "decreases"
    ))) {
    return xa_tr_split_ctrs(al_tail(body), al_cons(al_head(body), acc));
  } else {
    return al_cons(al_reverse(acc), body);
  }
}

/// Validates one default method `(def m ((x a) ...) -> R [!eff] [contracts] body ...)` written inside a trait.
/// Its signature is rebuilt into the body-less header shape and validated by `xa-tr-parse-method`, so a default
/// is held to the same rules as a required method (declared return type, typed parameters, no `!unique`, a
/// parameter at the trait's own type parameter). The record's eighth slot keeps the body, which an impl that
/// omits the method inherits at its own target type.
[[nodiscard]] AlVal xa_tr_parse_dmethod(auto m, auto tdisp, auto tp) {
  const auto mdisp = al_str(al_nth(int64_t{1}, m));
  const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(m))));
  [[maybe_unused]] const auto _r = [&]() -> AlVal {
    if (al_truthy(al_nth(int64_t{0}, sig))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Trait error: default method ", al_cat(mdisp, al_cat(" of trait ", al_cat(tdisp, " must declare a return type"))))));
    }
  }();
  const auto sp = xa_tr_split_ctrs(al_nth(int64_t{4}, sig), nullptr);
  const auto body = al_tail(sp);
  [[maybe_unused]] const auto _b = [&]() -> AlVal {
    if (al_is_pair(body)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Trait error: default method ", al_cat(mdisp, al_cat(" of trait ", al_cat(tdisp, " has no body"))))));
    }
  }();
  const auto hdr = xa_append_fast(
    al_list(
      al_nth(int64_t{1}, m),
      al_nth(int64_t{2}, m),
      al_sym("->"),
      al_nth(int64_t{1}, sig)
    ),
    xa_append_fast(
      al_if(al_truthy(al_nth(int64_t{2}, sig)), [&]() { return al_list(al_nth(int64_t{3}, sig)); }, [&]() { return nullptr; }),
      al_head(sp)
    )
  );
  return xa_append_fast(xa_tr_parse_method(hdr, tdisp, tp), al_list(body));
}

/// Validates every method of one trait, rejecting duplicates and collisions with other traits in scope. A
/// `(def m ...)` entry declares a default method, a bare `(m ((x a) ...) -> R)` entry a required one.
/// True for the two definition heads a `(trait ...)` body may use to introduce a default method. A trait method
/// is always a member of the trait, so the private `def-` and `defun-local` heads are not among them. Module
/// flattening, the interface scanner, the CLI scanners, the self-test audit and Stage-0 all answer this same
/// question, so none of them ever reads an entry as a default method that Pass A then rejects.
[[nodiscard]] AlVal xa_tr_trait_def_head_p(auto hn) {
  return xa_str_in(xa_tr_base_name(hn), "def", "defun");
}

/// Rejects a `def-` or `defun-local` entry in a trait body by name, instead of letting it fall through to the
/// bare-signature parser and be reported as a method called `def-`.
[[nodiscard]] AlVal xa_tr_chk_trait_entry(auto m, auto tdisp) {
  if (al_is_pair(m) &&
    al_is_sym(al_head(m)) &&
    (!al_is_null(al_head(m))) &&
    al_truthy(xa_str_in(
      xa_tr_base_name(al_string_downcase(al_str(al_head(m)))),
      "def-",
      "defun-local"
    ))) {
    throw std::runtime_error(al_str(al_cat("Trait error: trait ", al_cat(tdisp, al_cat(" may not declare a private ", al_cat(al_str(al_head(m)), " method; every method of a trait is a member of it, so a default method is written (def ...)"))))));
  } else {
    return true;
  }
}

/// Parses and validates all required and default method entries of a trait declaration, rejecting duplicates.
[[nodiscard]] AlVal xa_tr_parse_methods(auto ms, auto tdisp, auto tp, auto ctx, auto seen, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(ms))) {
    throw std::runtime_error(al_str(al_cat("Trait error: malformed trait ", tdisp)));
  } else {
    [[maybe_unused]] const auto _pv = xa_tr_chk_trait_entry(al_head(ms), tdisp);
    const auto rec = al_if(al_truthy(xa_tr_dmethod_p(al_head(ms))), [&]() { return xa_tr_parse_dmethod(al_head(ms), tdisp, tp); }, [&]() { return xa_tr_parse_method(al_head(ms), tdisp, tp); });
    const auto mlow = al_nth(int64_t{0}, rec);
    [[maybe_unused]] const auto _bal = xa_bor_chk_trait_rec(rec, tdisp, ctx);
    [[maybe_unused]] const auto _dup = [&]() -> AlVal {
      if (al_truthy(xa_sb_has_p(mlow, seen))) {
        throw std::runtime_error(al_str(al_cat("Trait error: duplicate method ", al_cat(al_nth(int64_t{1}, rec), al_cat(" in trait ", tdisp)))));
      } else {
        return true;
      }
    }();
    const auto hit = al_if(al_truthy(xa_sb_has_p(al_cat("at:", mlow), ctx)), [&]() { return xa_avl_get(al_cat("at:", mlow), ctx); }, [&]() { return xa_avl_get(al_cat("m:", mlow), ctx); });
    [[maybe_unused]] const auto _col = [&]() -> AlVal {
      if (al_is_null(hit)) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("Trait error: method ", al_cat(al_nth(int64_t{1}, rec), al_cat(" of trait ", al_cat(tdisp, al_cat(" collides with trait ", al_tail(hit))))))));
      }
    }();
    return xa_tr_parse_methods(
      al_tail(ms),
      tdisp,
      tp,
      ctx,
      xa_avl_put(mlow, true, seen),
      al_cons(rec, acc)
    );
  }
}

/// Registers each method of a trait in the global method-to-trait index.
[[nodiscard]] AlVal xa_tr_add_methods(auto recs, auto tlow, auto ctx) {
  if (al_is_null(recs)) {
    return ctx;
  } else {
    return xa_tr_add_methods(
      al_tail(recs),
      tlow,
      xa_avl_put(al_cat("m:", al_nth(int64_t{0}, al_head(recs))), tlow, ctx)
    );
  }
}

/// Fails closed when a trait method is not owned by the trait's own module: module flattening qualifies every
/// method of a trait declared inside `(module m ...)` with that module, so a record naming another module (or a
/// qualified method on an unqualified trait) could only come from a forged lowered form. A default method is
/// the one exception: module flattening puts the module prefix on the `def` keyword that heads its entry
/// rather than on the method name, so its name arrives unqualified and stays a plain global call name.
[[nodiscard]] AlVal xa_tr_chk_method_mods(auto recs, auto tmod, auto tdisp) {
  if (al_is_null(recs)) {
    return true;
  } else if (al_equal(xa_tr_name_mod(al_nth(int64_t{0}, al_head(recs))), tmod)) {
    return xa_tr_chk_method_mods(al_tail(recs), tmod, tdisp);
  } else if ((!(al_is_null(xa_nth_safe(int64_t{7}, al_head(recs))))) &&
    al_is_null(xa_tr_name_mod(al_nth(int64_t{0}, al_head(recs))))) {
    return xa_tr_chk_method_mods(al_tail(recs), tmod, tdisp);
  } else {
    throw std::runtime_error(al_str(al_cat("Trait error: method ", al_cat(al_nth(int64_t{1}, al_head(recs)), al_cat(" of trait ", al_cat(tdisp, " is not owned by the module declaring the trait"))))));
  }
}

/// Bound on the supertrait closure walk, so a forged or future cyclic trait table stops instead of looping.
[[nodiscard]] AlVal xa_tr_super_cap() {
  return int64_t{256};
}

/// Tests whether a trait body entry is the `:super` keyword introducing the supertrait clause.
[[nodiscard]] AlVal xa_tr_super_kw_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), ":super"));
}

/// Splits an optional `:super <spec>` clause off a trait body, returning `(spec-entries . remaining-methods)`.
/// A single supertrait may be written `(Eq a)` and several `((Eq a) (Show a))`; the two are told apart by
/// whether the first element of the spec is the trait name or a nested clause.
[[nodiscard]] AlVal xa_tr_split_super(auto xs, auto disp) {
  if (al_is_null(al_and(al_is_pair(xs), [&]() -> AlVal { return xa_tr_super_kw_p(al_head(xs)); }))) {
    return al_cons(nullptr, xs);
  } else {
    [[maybe_unused]] const auto _p = [&]() -> AlVal {
      if (al_is_pair(al_tail(xs))) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("Trait error: trait ", al_cat(disp, " declares :super with no supertrait"))));
      }
    }();
    const auto spec = al_nth(int64_t{1}, xs);
    [[maybe_unused]] const auto _s = [&]() -> AlVal {
      if (al_is_pair(spec) && al_truthy(xa_proper_list_p(spec))) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("Trait error: trait ", al_cat(disp, " has a malformed :super clause"))));
      }
    }();
    const auto entries = al_if(al_is_sym(al_head(spec)), [&]() { return al_list(spec); }, [&]() { return spec; });
    return al_cons(entries, al_tail(al_tail(xs)));
  }
}

/// Validates one `(Super a)` entry of a `:super` clause into the supertrait's lowercase name: the name must be
/// a trait already declared (a module-qualified `m/Eq` included) and must be applied to the declaring trait's
/// own type parameter, so a supertrait can never constrain an unrelated type.
[[nodiscard]] AlVal xa_tr_super_name(auto e, auto disp, auto tp, auto low, auto ctx) {
  [[maybe_unused]] const auto _sh = [&]() -> AlVal {
    if (al_is_pair(e) &&
      al_truthy(xa_proper_list_p(e)) &&
      al_is_sym(al_head(e)) &&
      (!al_is_null(al_head(e))) &&
      al_is_pair(al_tail(e)) &&
      al_is_null(al_tail(al_tail(e))) &&
      al_is_sym(al_nth(int64_t{1}, e)) &&
      (!(al_is_null(al_nth(int64_t{1}, e))))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Trait error: trait ", al_cat(disp, " has a malformed :super clause"))));
    }
  }();
  const auto sdisp = al_str(al_head(e));
  const auto slow = al_string_downcase(sdisp);
  [[maybe_unused]] const auto _tv = [&]() -> AlVal {
    if (al_equal(al_string_downcase(al_str(al_nth(int64_t{1}, e))), tp)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Trait error: supertrait ", al_cat(sdisp, al_cat(" of trait ", al_cat(disp, al_cat(" must be applied to the type parameter ", tp)))))));
    }
  }();
  [[maybe_unused]] const auto _self = [&]() -> AlVal {
    if (al_equal(slow, low)) {
      throw std::runtime_error(al_str(al_cat("Trait error: trait ", al_cat(disp, " is its own supertrait"))));
    } else {
      return true;
    }
  }();
  [[maybe_unused]] const auto _k = [&]() -> AlVal {
    if (al_truthy(xa_sb_has_p(al_cat("t:", slow), ctx))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Trait error: unknown supertrait ", al_cat(sdisp, al_cat(" of trait ", disp)))));
    }
  }();
  [[maybe_unused]] const auto _cy = [&]() -> AlVal {
    if (al_truthy(xa_tr_eff_member_p(low, xa_tr_all_supers(slow, ctx)))) {
      throw std::runtime_error(al_str(al_cat("Trait error: supertrait cycle between ", al_cat(disp, al_cat(" and ", sdisp)))));
    } else {
      return true;
    }
  }();
  return slow;
}

/// Validates every entry of a `:super` clause, dropping a repeated supertrait.
[[nodiscard]] AlVal xa_tr_super_names(auto es, auto disp, auto tp, auto low, auto ctx, auto acc) {
  if (al_is_null(al_is_pair(es))) {
    return al_reverse(acc);
  } else {
    const auto s = xa_tr_super_name(al_head(es), disp, tp, low, ctx);
    return xa_tr_super_names(
      al_tail(es),
      disp,
      tp,
      low,
      ctx,
      al_if(al_truthy(xa_tr_eff_member_p(s, acc)), [&]() { return acc; }, [&]() { return al_cons(s, acc); })
    );
  }
}

/// Direct supertraits recorded for one trait, nil for a trait with none and for one seeded from a sibling
/// interface (the XIF1 metadata carries no supertrait slot, so a seeded trait is read as having none).
[[nodiscard]] AlVal xa_tr_supers_of(auto tlow, auto ctx) {
  const auto h = xa_avl_get(al_cat("t:", tlow), ctx);
  if (al_is_null(h)) {
    return nullptr;
  } else {
    return xa_nth_safe(int64_t{3}, al_tail(h));
  }
}

/// Breadth-first supertrait closure of a work list, each trait visited once and the walk bounded.
[[nodiscard]] AlVal xa_tr_super_close(auto work, auto ctx, auto seen, auto acc, auto n) {
  if (al_is_null(al_is_pair(work)) || (n > xa_tr_super_cap())) {
    return al_reverse(acc);
  } else if (al_truthy(xa_sb_has_p(al_head(work), seen))) {
    return xa_tr_super_close(al_tail(work), ctx, seen, acc, (n + int64_t{1}));
  } else {
    return xa_tr_super_close(
      xa_append_fast(al_tail(work), xa_tr_supers_of(al_head(work), ctx)),
      ctx,
      xa_avl_put(al_head(work), true, seen),
      al_cons(al_head(work), acc),
      (n + int64_t{1})
    );
  }
}

/// Every supertrait of one trait, transitively and without the trait itself: the constraints a `(a Ord)` bound
/// implies and the impls an `(impl (Ord T) ...)` must find for `T`.
[[nodiscard]] AlVal xa_tr_all_supers(auto tlow, auto ctx) {
  return xa_tr_super_close(
    xa_tr_supers_of(tlow, ctx),
    ctx,
    xa_avl_put(tlow, true, nullptr),
    nullptr,
    int64_t{0}
  );
}

/// Display name of a declared trait, falling back to its lowercase name for one seeded without a record.
[[nodiscard]] AlVal xa_tr_trait_disp(auto tlow, auto ctx) {
  const auto h = xa_avl_get(al_cat("t:", tlow), ctx);
  if (al_is_null(h)) {
    return tlow;
  } else {
    return al_nth(int64_t{0}, al_tail(h));
  }
}

/// Validates one `(trait (Name a) [:super ...] (method ...) ...)` declaration into the shared trait table.
[[nodiscard]] AlVal xa_tr_add_trait(auto f, auto ctx) {
  if (al_truthy(xa_trmp_trait_form_p(f))) {
    return xa_trmp_add_trait(f, ctx);
  } else {
    return xa_tr_add_trait_1(f, ctx);
  }
}

/// The Wave-T11 single-parameter path of `xa-tr-add-trait`.
[[nodiscard]] AlVal xa_tr_add_trait_1(auto f, auto ctx) {
  const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_nth(int64_t{1}, f); }, [&]() { return nullptr; });
  [[maybe_unused]] const auto _sh = [&]() -> AlVal {
    if (al_truthy(xa_proper_list_p(f)) &&
      al_is_pair(hdr) &&
      al_truthy(xa_proper_list_p(hdr)) &&
      al_is_sym(al_head(hdr))) {
      return true;
    } else {
      throw std::runtime_error(al_str("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...)"));
    }
  }();
  const auto disp = al_str(al_head(hdr));
  const auto low = al_string_downcase(disp);
  [[maybe_unused]] const auto _sp = xa_rec_chk_decl_name(disp);
  const auto tps = al_tail(hdr);
  [[maybe_unused]] const auto _np = [&]() -> AlVal {
    if (al_is_pair(tps) && al_is_null(al_tail(tps)) && al_is_sym(al_head(tps))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Trait error: trait ", al_cat(disp, " expects exactly 1 type parameter"))));
    }
  }();
  [[maybe_unused]] const auto _eff = [&]() -> AlVal {
    if (al_is_null(xa_sym_bang_p(al_head(tps)))) {
      return true;
    } else if (al_truthy(xa_tref_evar_name(al_head(tps)))) {
      throw std::runtime_error(al_str(al_cat("Trait error: trait ", al_cat(disp, " expects at least 1 type parameter"))));
    } else {
      throw std::runtime_error(al_str(al_cat("Trait error: invalid effect parameter ", al_cat(al_str(al_head(tps)), al_cat(" in the header of trait ", disp)))));
    }
  }();
  const auto tpraw = al_str(al_head(tps));
  const auto tp = al_string_downcase(tpraw);
  [[maybe_unused]] const auto _tpok = [&]() -> AlVal {
    if (al_truthy(xa_prim_type_name_p(tp)) ||
      (al_string_find(tpraw, "/", int64_t{0}) >= int64_t{0})) {
      throw std::runtime_error(al_str(al_cat("Trait error: invalid type parameter ", al_cat(tpraw, al_cat(" in trait ", disp)))));
    } else {
      return true;
    }
  }();
  [[maybe_unused]] const auto _nmok = [&]() -> AlVal {
    if (al_truthy(xa_builtin_type_name_p(xa_tr_base_name(low))) ||
      al_is_null(xa_tr_qual_name_ok_p(low)) ||
      al_truthy(xa_decl_name_bad_p(al_head(hdr)))) {
      throw std::runtime_error(al_str(al_cat("Trait error: invalid trait name ", disp)));
    } else {
      return true;
    }
  }();
  [[maybe_unused]] const auto _dup = [&]() -> AlVal {
    if (al_truthy(xa_sb_has_p(al_cat("t:", low), ctx))) {
      throw std::runtime_error(al_str(al_cat("Trait error: duplicate trait ", disp)));
    } else {
      return true;
    }
  }();
  const auto sp = xa_tr_split_super(al_tail(al_tail(f)), disp);
  const auto supers = xa_tr_super_names(al_head(sp), disp, tp, low, ctx, nullptr);
  const auto ms = al_tail(sp);
  [[maybe_unused]] const auto _m0 = [&]() -> AlVal {
    if (al_is_pair(ms)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Trait error: trait ", al_cat(disp, " declares no methods"))));
    }
  }();
  const auto recs = xa_tr_exp_recs(
    xa_tr_parse_methods(ms, disp, tp, ctx, nullptr, nullptr),
    tp,
    ctx,
    nullptr
  );
  [[maybe_unused]] const auto _mm = xa_tr_chk_method_mods(recs, xa_tr_name_mod(low), disp);
  [[maybe_unused]] const auto _ef = xa_tref_chk_trait(recs, nullptr, disp);
  const auto ctx1 = xa_avl_put(al_cat("t:", low), al_list(disp, tp, recs, supers), ctx);
  return xa_tr_add_methods(recs, low, ctx1);
}

/// Records a struct or variant field accessor so monomorphization can infer the type it reads back (after alias
/// expansion, the owner's type parameters `tvs` shadowing aliases of the same name).
[[nodiscard]] AlVal xa_tr_add_fields(auto owner, auto fields, auto tvs, auto ctx) {
  if (al_is_null(al_is_pair(fields))) {
    return ctx;
  } else {
    const auto fl = al_head(fields);
    const auto fname = [&]() -> AlVal {
      if (al_is_sym(fl)) {
        return al_string_downcase(al_str(fl));
      } else if (al_is_pair(fl) && al_is_sym(al_head(fl))) {
        return al_string_downcase(al_str(al_head(fl)));
      } else {
        return nullptr;
      }
    }();
    const auto fty = al_if((al_is_pair(fl) && al_is_pair(al_tail(fl))), [&]() { return xa_tr_exp_ty(xa_nt_strip_marker(al_nth(int64_t{1}, fl)), tvs, ctx); }, [&]() { return nullptr; });
    const auto ctx1 = al_if(al_is_null(fname), [&]() { return ctx; }, [&]() { return xa_avl_put(al_cat("acc:", al_cat(owner, al_cat("-", fname))), fty, ctx); });
    return xa_tr_add_fields(owner, al_tail(fields), tvs, ctx1);
  }
}

/// Records every ADT variant constructor and its accessors under the owning data type.
[[nodiscard]] AlVal xa_tr_add_variants(auto tlow, auto vars, auto tvs, auto ctx) {
  if (al_is_null(al_is_pair(vars))) {
    return ctx;
  } else {
    const auto v = al_head(vars);
    const auto vlow = [&]() -> AlVal {
      if (al_is_sym(v)) {
        return al_string_downcase(al_str(v));
      } else if (al_is_pair(v) && al_is_sym(al_head(v))) {
        return al_string_downcase(al_str(al_head(v)));
      } else {
        return nullptr;
      }
    }();
    const auto ctx1 = al_if(al_is_null(vlow), [&]() { return ctx; }, [&]() { return xa_avl_put(al_cat("var:", vlow), tlow, ctx); });
    const auto ctx2 = [&]() -> AlVal {
      if (al_truthy(vlow) && al_is_pair(v)) {
        return xa_trmp_note_fields(
          al_cat("vf:", vlow),
          tlow,
          tvs,
          al_tail(v),
          xa_tr_add_fields(vlow, al_tail(v), tvs, ctx1)
        );
      } else {
        return ctx1;
      }
    }();
    return xa_tr_add_variants(tlow, al_tail(vars), tvs, ctx2);
  }
}

/// Display name of a user type header, or nil when the header is malformed.
[[nodiscard]] AlVal xa_tr_hdr_disp(auto hdr) {
  if (al_is_null(hdr)) {
    return nullptr;
  } else if (al_is_sym(hdr)) {
    return al_str(hdr);
  } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr))) {
    return al_str(al_head(hdr));
  } else {
    return nullptr;
  }
}

/// Collects every user type name, constructor and accessor a trait impl or type inference may name.
[[nodiscard]] AlVal xa_tr_collect_types(auto forms, auto ctx) {
  if (al_is_null(forms)) {
    return ctx;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      const auto disp = xa_tr_hdr_disp(al_nth(int64_t{1}, f));
      if (al_truthy(disp) && (al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
        const auto low = al_string_downcase(disp);
        const auto tvs = xa_tr_hdr_tvs(
          al_if(al_is_pair(al_nth(int64_t{1}, f)), [&]() { return al_tail(al_nth(int64_t{1}, f)); }, [&]() { return nullptr; }),
          nullptr
        );
        const auto c1 = xa_avl_put(al_cat("ty:", low), disp, ctx);
        const auto c2 = xa_avl_put(
          al_cat("tyn:", low),
          xa_list_len(tvs),
          xa_avl_put(al_cat("mk:make-", low), low, c1)
        );
        return xa_tr_collect_types(
          al_tail(forms),
          xa_trmp_note_fields(
            al_cat("mkf:make-", low),
            low,
            tvs,
            al_tail(al_tail(f)),
            xa_tr_add_fields(low, al_tail(al_tail(f)), tvs, c2)
          )
        );
      } else if (al_truthy(disp) && al_equal(hn, "data")) {
        const auto low = al_string_downcase(disp);
        const auto tvs = xa_tr_hdr_tvs(
          al_if(al_is_pair(al_nth(int64_t{1}, f)), [&]() { return al_tail(al_nth(int64_t{1}, f)); }, [&]() { return nullptr; }),
          nullptr
        );
        const auto c1 = xa_avl_put(
          al_cat("tyn:", low),
          xa_list_len(tvs),
          xa_avl_put(al_cat("ty:", low), disp, ctx)
        );
        return xa_tr_collect_types(
          al_tail(forms),
          xa_tr_add_variants(low, al_tail(al_tail(f)), tvs, c1)
        );
      } else if (al_equal(hn, "__xa_struct_meta") && al_is_str(al_nth(int64_t{1}, f))) {
        const auto low = al_string_downcase(al_nth(int64_t{1}, f));
        return xa_tr_collect_types(
          al_tail(forms),
          xa_avl_put(al_cat("mk:make-", low), low, xa_avl_put(al_cat("ty:", low), low, ctx))
        );
      } else if (al_equal(hn, "__xa_data_meta") && al_is_str(al_nth(int64_t{1}, f))) {
        const auto low = al_string_downcase(al_nth(int64_t{1}, f));
        return xa_tr_collect_types(al_tail(forms), xa_avl_put(al_cat("ty:", low), low, ctx));
      } else if (al_truthy(disp) && al_equal(hn, "type")) {
        return xa_tr_collect_types(al_tail(forms), xa_trat_note_alias(f, disp, ctx));
      } else {
        return xa_tr_collect_types(al_tail(forms), ctx);
      }
    } else {
      return xa_tr_collect_types(al_tail(forms), ctx);
    }
  }
}

/// Collects and validates every `(trait ...)` declaration of the program.
[[nodiscard]] AlVal xa_tr_collect_traits(auto forms, auto ctx) {
  if (al_is_null(forms)) {
    return ctx;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "trait")) {
      return xa_tr_collect_traits(al_tail(forms), xa_tr_add_trait(f, ctx));
    } else {
      return xa_tr_collect_traits(al_tail(forms), ctx);
    }
  }
}

/// Display name of an impl target type, falling back to the lowercase name for primitives.
[[nodiscard]] AlVal xa_tr_type_disp(auto tylow, auto ctx) {
  const auto hit = al_if(al_is_null(tylow), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_cat("ty:", tylow), ctx); });
  if (al_is_null(hit)) {
    if (al_is_null(tylow)) {
      return "?";
    } else {
      return tylow;
    }
  } else {
    return al_tail(hit);
  }
}

/// Looks up one declared method of a trait by its lowercase name.
[[nodiscard]] AlVal xa_tr_find_method(auto recs, auto mlow) {
  if (al_is_null(recs)) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{0}, al_head(recs)), mlow)) {
    return al_head(recs);
  } else if (al_equal(xa_tr_base_name(al_nth(int64_t{0}, al_head(recs))), xa_tr_base_name(mlow))) {
    return al_head(recs);
  } else {
    return xa_tr_find_method(al_tail(recs), mlow);
  }
}

/// Lowercase names of a parameterized impl's type parameters, read from its lowered header parameters `hps` (`a` or
/// `(a Trait ...)`), so the impl's method signatures expand aliases with those variables shadowing same-named aliases.
[[nodiscard]] AlVal xa_tr_hps_names(auto hps, auto acc) {
  if (al_is_null(al_is_pair(hps))) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(hps))) {
    return xa_tr_hps_names(
      al_tail(hps),
      al_cons(al_string_downcase(al_str(al_head(al_head(hps)))), acc)
    );
  } else {
    return xa_tr_hps_names(al_tail(hps), al_cons(al_string_downcase(al_str(al_head(hps))), acc));
  }
}

/// Validates that an impl method's declared parameters match the trait signature at the target type, both sides
/// compared after type alias expansion (the impl's type variables `tvs` shadowing aliases of the same name).
[[nodiscard]] AlVal xa_tr_chk_params(auto ips, auto tps, auto tp, auto tysym, auto mdisp, auto tdisp, auto tydisp, auto i, auto ctx, auto tvs) {
  if (al_is_null(ips) && al_is_null(tps)) {
    return true;
  } else if (al_is_null(ips) || al_is_null(tps)) {
    throw std::runtime_error(al_str(al_cat("Impl error: method ", al_cat(mdisp, al_cat(" of trait ", al_cat(tdisp, al_cat(" for ", al_cat(tydisp, " has the wrong parameter count"))))))));
  } else {
    const auto ip = al_head(ips);
    const auto want = xa_tr_subst_tp(al_tail(al_head(tps)), tp, tysym);
    [[maybe_unused]] const auto _sh = [&]() -> AlVal {
      if (al_is_pair(ip) &&
        al_truthy(xa_proper_list_p(ip)) &&
        al_is_sym(al_head(ip)) &&
        al_is_pair(al_tail(ip))) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("Impl error: method ", al_cat(mdisp, al_cat(" of trait ", al_cat(tdisp, al_cat(" for ", al_cat(tydisp, " requires typed parameters"))))))));
      }
    }();
    [[maybe_unused]] const auto _ty = [&]() -> AlVal {
      if (al_equal(xa_tr_ty_key(xa_tr_exp_ty(al_nth(int64_t{1}, ip), tvs, ctx)), xa_tr_ty_key(want))) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("Impl error: parameter ", al_cat(al_str(al_head(ip)), al_cat(" of method ", al_cat(mdisp, al_cat(" of trait ", al_cat(tdisp, al_cat(" for ", al_cat(tydisp, al_cat(" must have type ", xa_tr_ty_show(want))))))))))));
      }
    }();
    return xa_tr_chk_params(
      al_tail(ips),
      al_tail(tps),
      tp,
      tysym,
      mdisp,
      tdisp,
      tydisp,
      (i + int64_t{1}),
      ctx,
      tvs
    );
  }
}

/// Generated name of one lowered impl method: the shared `__xat_impl_` contract for a concrete target, or the
/// `__xat_bimpl_` template name when `hps` names the type parameters of a parameterized impl.
[[nodiscard]] AlVal xa_tr_method_sym(auto tlow, auto tycomp, auto mlow, auto hps) {
  return al_sym(al_if(al_is_null(hps), [&]() { return xa_tr_impl_name_c(tlow, tycomp, mlow); }, [&]() { return xa_tr_bimpl_name(tlow, tycomp, mlow); }));
}

/// Header of one lowered impl method: the bare helper name, or a constrained generic header over the type
/// parameters of a parameterized impl.
[[nodiscard]] AlVal xa_tr_method_hdr(auto nm, auto hps) {
  if (al_is_null(hps)) {
    return nm;
  } else {
    return al_cons(nm, hps);
  }
}

/// Lowers one impl method `def` to its mangled definition after checking it against the trait signature.
[[nodiscard]] AlVal xa_tr_lower_method(auto d, auto trec, auto tlow, auto tdisp, auto tycomp, auto tydisp, auto tysym, auto hps, auto seen, auto ctx) {
  [[maybe_unused]] const auto _sh = [&]() -> AlVal {
    if (al_is_pair(d) &&
      al_is_sym(al_head(d)) &&
      al_truthy(xa_proper_list_p(d)) &&
      al_truthy(xa_str_in(al_string_downcase(al_str(al_head(d))), "def", "defun", "def-", "defun-local")) &&
      al_is_pair(al_tail(d)) &&
      al_is_sym(al_nth(int64_t{1}, d)) &&
      al_is_pair(al_tail(al_tail(d)))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Impl error: expected (def method ((x T) ...) -> R body) in impl of trait ", al_cat(tdisp, al_cat(" for ", tydisp)))));
    }
  }();
  const auto mdisp = al_str(al_nth(int64_t{1}, d));
  const auto mlow0 = al_string_downcase(mdisp);
  const auto tp = al_nth(int64_t{1}, trec);
  const auto mrec = xa_tr_find_method(al_nth(int64_t{2}, trec), mlow0);
  const auto mlow = al_if(al_is_null(mrec), [&]() { return mlow0; }, [&]() { return al_nth(int64_t{0}, mrec); });
  [[maybe_unused]] const auto _known = [&]() -> AlVal {
    if (al_is_null(mrec)) {
      throw std::runtime_error(al_str(al_cat("Impl error: trait ", al_cat(tdisp, al_cat(" has no method ", mdisp)))));
    } else {
      return true;
    }
  }();
  [[maybe_unused]] const auto _dup = [&]() -> AlVal {
    if (al_truthy(xa_sb_has_p(mlow, seen))) {
      throw std::runtime_error(al_str(al_cat("Impl error: duplicate method ", al_cat(mdisp, al_cat(" in impl of trait ", al_cat(tdisp, al_cat(" for ", tydisp)))))));
    } else {
      return true;
    }
  }();
  const auto ips = al_nth(int64_t{2}, d);
  const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(d))));
  const auto hasret = al_nth(int64_t{0}, sig);
  const auto rawret = al_nth(int64_t{1}, sig);
  const auto hascap = al_nth(int64_t{2}, sig);
  const auto rawcap = al_nth(int64_t{3}, sig);
  const auto body = al_nth(int64_t{4}, sig);
  [[maybe_unused]] const auto _r = [&]() -> AlVal {
    if (al_truthy(hasret)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Impl error: method ", al_cat(mdisp, al_cat(" of trait ", al_cat(tdisp, al_cat(" for ", al_cat(tydisp, " must declare a return type"))))))));
    }
  }();
  [[maybe_unused]] const auto _b = [&]() -> AlVal {
    if (al_is_pair(body)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Impl error: method ", al_cat(mdisp, al_cat(" of trait ", al_cat(tdisp, al_cat(" for ", al_cat(tydisp, " has no body"))))))));
    }
  }();
  [[maybe_unused]] const auto _res = [&]() -> AlVal {
    if (al_truthy(xa_tr_params_bind_result_p(ips))) {
      throw std::runtime_error(al_str(al_cat("Impl error: method ", al_cat(mdisp, al_cat(" of trait ", al_cat(tdisp, al_cat(" for ", al_cat(tydisp, " may not name a parameter result (result names the return value in contracts)"))))))));
    } else {
      return true;
    }
  }();
  const auto tvs = xa_tr_hps_names(hps, nullptr);
  [[maybe_unused]] const auto _p = xa_tr_chk_params(
    ips,
    al_nth(int64_t{2}, mrec),
    tp,
    tysym,
    mdisp,
    tdisp,
    tydisp,
    int64_t{0},
    ctx,
    tvs
  );
  [[maybe_unused]] const auto _cc = xa_tr_chk_ctr_capture(
    xa_nth_safe(int64_t{6}, mrec),
    al_nth(int64_t{2}, mrec),
    ips,
    mdisp,
    tdisp,
    tydisp,
    xa_tr_ref_tn(ctx)
  );
  const auto want = xa_tr_subst_tp(al_nth(int64_t{3}, mrec), tp, tysym);
  [[maybe_unused]] const auto _rt = [&]() -> AlVal {
    if (al_equal(xa_tr_ty_key(xa_tr_exp_ty(rawret, tvs, ctx)), xa_tr_ty_key(want))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Impl error: method ", al_cat(mdisp, al_cat(" of trait ", al_cat(tdisp, al_cat(" for ", al_cat(tydisp, al_cat(" must return ", xa_tr_ty_show(want))))))))));
    }
  }();
  [[maybe_unused]] const auto _ef = [&]() -> AlVal {
    if (al_truthy(xa_tref_set_eq_p(
      xa_tref_norm(
        al_if(al_truthy(hascap), [&]() { return rawcap; }, [&]() { return nullptr; }),
        nullptr
      ),
      xa_tref_norm(al_nth(int64_t{4}, mrec), nullptr)
    ))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Impl error: method ", al_cat(mdisp, al_cat(" of trait ", al_cat(tdisp, al_cat(" for ", al_cat(tydisp, " declares effects that differ from the trait"))))))));
    }
  }();
  const auto nm = xa_tr_method_sym(tlow, tycomp, mlow, hps);
  const auto tctr = xa_tr_carry_ctrs(
    xa_nth_safe(int64_t{6}, mrec),
    xa_tr_ctr_binds(al_nth(int64_t{2}, mrec), ips, nullptr),
    nullptr
  );
  const auto body2 = xa_append_fast(tctr, body);
  const auto tail = al_if(al_truthy(hascap), [&]() { return al_cons(rawcap, body2); }, [&]() { return body2; });
  return al_cons(mlow, al_cons(al_sym("def"), al_cons(xa_tr_method_hdr(nm, hps), al_cons(ips, al_cons(al_sym("->"), al_cons(rawret, tail))))));
}

/// Positional `let` bindings carrying a trait method's parameters onto one impl's: `(x n)` binds the trait's name
/// `x` to the impl parameter `n` in the same slot. Slots whose names agree, and `result`, need no binding.
[[nodiscard]] AlVal xa_tr_ctr_binds(auto tps, auto ips, auto acc) {
  if (al_is_null(al_is_pair(tps)) || al_is_null(al_is_pair(ips))) {
    return al_reverse(acc);
  } else {
    const auto tn = al_head(al_head(tps));
    const auto ip = al_head(ips);
    const auto in = al_if((al_is_pair(ip) && al_is_sym(al_head(ip)) && (!al_is_null(al_head(ip)))), [&]() { return al_head(ip); }, [&]() { return nullptr; });
    return xa_tr_ctr_binds(
      al_tail(tps),
      al_tail(ips),
      [&]() -> AlVal {
        if (al_is_null(in) ||
          al_is_null(tn) ||
          al_equal(tn, al_string_downcase(al_str(in))) ||
          al_equal(tn, "result")) {
          return acc;
        } else {
          return al_cons(al_list(al_sym(tn), in), acc);
        }
      }()
    );
  }
}

/// Pushes the reversed prefix back onto a list tail, rebuilding a list in source order.
[[nodiscard]] AlVal xa_tr_rev_onto(auto acc, auto tail) {
  if (al_is_null(acc)) {
    return tail;
  } else {
    return xa_tr_rev_onto(al_tail(acc), al_cons(al_head(acc), tail));
  }
}

/// Rejects an impl method parameter named like a function the trait's carried `requires` / `ensures` clauses call, or
/// like any other free name they read. The clauses run inside the impl method, where that parameter shadows the name: a
/// trait method refined with `Even`, or written `(requires (even-p y))` or `(requires (funcall even-p y))`, reached an
/// impl parameter `even-p` instead, waiving the contract or trapping "Not callable" on valid data. A trait parameter's
/// name is exempt, since the carried clause rebinds it to the impl argument in its slot (`xa-tr-ctr-binds`). `tn` holds
/// the unit's ADT variants (`xa-tr-ref-tn`), so a nullary variant `F1` in a carried `match` arm is a constructor, not a
/// pattern variable that hid the arm's `(F1)` call from the check.
[[nodiscard]] AlVal xa_tr_chk_ctr_capture(auto cs, auto tps, auto ips, auto mdisp, auto tdisp, auto tydisp, auto tn) {
  const auto tset = xa_tr_pname_set(tps, nullptr);
  const auto iset = xa_ref_fv_add_names(ips, nullptr);
  const auto hit = xa_tr_ctr_capture_hit(cs, tset, iset, nullptr, tn);
  const auto vhit = al_if(al_is_null(hit), [&]() { return xa_tr_ctr_capture_hit(cs, tset, iset, true, tn); }, [&]() { return nullptr; });
  if (al_is_null(hit) && al_is_null(vhit)) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("Impl error: a contract of method ", al_cat(mdisp, al_cat(" of trait ", al_cat(tdisp, al_cat(" carried onto its impl for ", al_cat(tydisp, al_cat((al_is_null(hit) ? " references " : " calls "), al_cat(al_if(al_is_null(hit), [&]() { return vhit; }, [&]() { return hit; }), ", which an impl parameter of the same name shadows there; rename that parameter"))))))))));
  }
}

/// Lowercase names of a trait method's parsed `(name . type)` parameters as a lookup set.
[[nodiscard]] AlVal xa_tr_pname_set(auto tps, auto acc) {
  if (al_is_null(al_is_pair(tps))) {
    return acc;
  } else {
    return xa_tr_pname_set(al_tail(tps), xa_avl_put(al_head(al_head(tps)), true, acc));
  }
}

/// First function name a `requires` / `ensures` clause of `cs` calls (or, with `refs`, first free name it calls or reads)
/// that an impl parameter of `iset` binds and no trait parameter of `tset` does, or nil.
[[nodiscard]] AlVal xa_tr_ctr_capture_hit(auto cs, auto tset, auto iset, auto refs, auto tn) {
  if (al_is_null(al_is_pair(cs))) {
    return nullptr;
  } else if (al_is_pair(al_head(cs)) &&
    al_is_sym(al_head(al_head(cs))) &&
    al_truthy(xa_str_in(al_string_downcase(al_str(al_head(al_head(cs)))), "requires", "ensures"))) {
    const auto hit = xa_tr_capture_preds(al_tail(al_head(cs)), tset, iset, refs, tn);
    if (al_is_null(hit)) {
      return xa_tr_ctr_capture_hit(al_tail(cs), tset, iset, refs, tn);
    } else {
      return hit;
    }
  } else {
    return xa_tr_ctr_capture_hit(al_tail(cs), tset, iset, refs, tn);
  }
}

/// `xa-tr-ctr-capture-hit` over the predicates of one clause, each read for its free call heads (`xa-ref-hy-heads`) or,
/// with `refs`, for every free name, a function passed by value included (`xa-ref-free-refs`).
[[nodiscard]] AlVal xa_tr_capture_preds(auto ps, auto tset, auto iset, auto refs, auto tn) {
  if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else {
    const auto ns = al_if(al_truthy(refs), [&]() { return xa_ref_free_refs(al_head(ps), tn); }, [&]() { return xa_ref_hy_heads(al_head(ps), tn); });
    const auto hit = xa_tr_capture_key(xa_avl_keys_stk(al_list(ns), nullptr), tset, iset);
    if (al_is_null(hit)) {
      return xa_tr_capture_preds(al_tail(ps), tset, iset, refs, tn);
    } else {
      return hit;
    }
  }
}

/// The unit's ADT variant names under `__data_var:`, the key the refinement scans read (`xa-ref-collect-vars`), as Pass
/// A records them under `" ?rtn"`, or nil.
[[nodiscard]] AlVal xa_tr_ref_tn(auto ctx) {
  const auto h = xa_avl_get(" ?rtn", ctx);
  if (al_is_null(h)) {
    return nullptr;
  } else {
    return al_tail(h);
  }
}

/// First key of `ks` that `iset` binds and `tset` does not, or nil.
[[nodiscard]] AlVal xa_tr_capture_key(auto ks, auto tset, auto iset) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if ((!(al_is_null(xa_sb_has_p(al_head(ks), iset)))) &&
    al_is_null(xa_sb_has_p(al_head(ks), tset))) {
    return al_head(ks);
  } else {
    return xa_tr_capture_key(al_tail(ks), tset, iset);
  }
}

/// Wraps every predicate of one contract clause in the `let` of `binds`.
[[nodiscard]] AlVal xa_tr_wrap_preds(auto ps, auto binds, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else {
    return xa_tr_wrap_preds(
      al_tail(ps),
      binds,
      al_cons(al_list(al_sym("let"), binds, al_head(ps)), acc)
    );
  }
}

/// The `requires`/`ensures` clauses of a trait method carried onto one impl, in declaration order, every predicate
/// in scope of the trait's parameter names bound to the impl's: capture-free by construction (a local binder of the
/// contract shadows nothing it should not), the meaning alien-lean's capture-avoiding substitution gives the same
/// contract. They precede the impl's own contracts in its lowered body, so `--check-contracts` checks every impl
/// against the trait; a `decreases` clause only describes the trait and is skipped.
[[nodiscard]] AlVal xa_tr_carry_ctrs(auto cs, auto binds, auto acc) {
  if (al_is_null(al_is_pair(cs))) {
    return al_reverse(acc);
  } else if (al_truthy(xa_str_in(al_string_downcase(al_str(al_head(al_head(cs)))), "requires", "ensures"))) {
    return xa_tr_carry_ctrs(
      al_tail(cs),
      binds,
      al_cons(al_if(al_is_null(binds), [&]() { return al_head(cs); }, [&]() { return al_cons(al_head(al_head(cs)), xa_tr_wrap_preds(al_tail(al_head(cs)), binds, nullptr)); }), acc)
    );
  } else {
    return xa_tr_carry_ctrs(al_tail(cs), binds, acc);
  }
}

/// Lowers each method of one impl, returning `(lowered-defs . implemented-method-set)`.
[[nodiscard]] AlVal xa_tr_lower_methods(auto ds, auto trec, auto tlow, auto tdisp, auto tycomp, auto tydisp, auto tysym, auto hps, auto seen, auto acc, auto ctx) {
  if (al_is_null(ds)) {
    return al_cons(al_reverse(acc), seen);
  } else {
    const auto r = xa_tr_lower_method(
      al_head(ds),
      trec,
      tlow,
      tdisp,
      tycomp,
      tydisp,
      tysym,
      hps,
      seen,
      ctx
    );
    return xa_tr_lower_methods(
      al_tail(ds),
      trec,
      tlow,
      tdisp,
      tycomp,
      tydisp,
      tysym,
      hps,
      xa_avl_put(al_head(r), true, seen),
      al_cons(al_tail(r), acc),
      ctx
    );
  }
}

/// Typed parameters of an inherited default method at one impl's target type: the trait's own parameter names
/// keep their spelling, so the default body binds exactly the names it was written against.
[[nodiscard]] AlVal xa_tr_default_params(auto ps, auto tp, auto tysym, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else {
    return xa_tr_default_params(
      al_tail(ps),
      tp,
      tysym,
      al_cons(al_list(al_sym(al_head(al_head(ps))), xa_tr_subst_tp(al_tail(al_head(ps)), tp, tysym)), acc)
    );
  }
}

/// Substitutes the trait's type parameter `tp` with one impl's target type inside every type annotation of an
/// inherited default method body. Module flattening already qualified the body's member references when the
/// trait was declared inside `(module m ...)` (`xa-mod-rw-trait-method` rewrites a default entry exactly as an
/// impl method), so nothing here touches a call head, a binder name or quoted data: re-qualifying them here
/// renamed the `cmp` of `(let ((cmp ...)) ...)` into a module member and unbound the body's own local.
[[nodiscard]] AlVal xa_tr_dm_subst(auto xs, auto tp, auto tysym) {
  if (al_is_null(al_is_pair(xs))) {
    return xs;
  } else {
    return xa_tr_dm_list(xs, tp, tysym, nullptr);
  }
}

/// Rewrites each element of a form's spine, preserving a dotted tail.
[[nodiscard]] AlVal xa_tr_dm_list(auto xs, auto tp, auto tysym, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    return xa_tr_rev_onto(acc, xs);
  } else {
    return xa_tr_dm_list(
      al_tail(xs),
      tp,
      tysym,
      al_cons(xa_tr_dm_expr(al_head(xs), tp, tysym), acc)
    );
  }
}

/// Rewrites one expression, descending into the binding forms that carry type annotations and stopping at
/// quoted data.
[[nodiscard]] AlVal xa_tr_dm_expr(auto x, auto tp, auto tysym) {
  if (al_is_null(al_is_pair(x))) {
    return x;
  } else {
    const auto hn = al_if(al_is_sym(al_head(x)), [&]() { return al_string_downcase(al_str(al_head(x))); }, [&]() { return nullptr; });
    if (al_is_null(hn)) {
      return xa_tr_dm_list(x, tp, tysym, nullptr);
    } else if (al_truthy(xa_str_in(hn, "quote", "quasiquote", "__xa_vec_lit"))) {
      return x;
    } else if (al_truthy(xa_str_in(hn, "let", "let*", "par-let")) &&
      al_is_pair(al_tail(x)) &&
      al_is_pair(al_nth(int64_t{1}, x))) {
      return al_cons(al_head(x), al_cons(xa_tr_dm_bnds(al_nth(int64_t{1}, x), tp, tysym, nullptr), xa_tr_dm_list(al_tail(al_tail(x)), tp, tysym, nullptr)));
    } else if (al_equal(hn, "lambda") && al_is_pair(al_tail(x))) {
      return xa_tr_dm_lambda(x, tp, tysym);
    } else if (al_truthy(xa_str_in(hn, "bind", "mv-let")) &&
      al_is_pair(al_tail(x)) &&
      al_is_pair(al_tail(al_tail(x)))) {
      return al_cons(al_head(x), al_cons(xa_tr_dm_binders(al_nth(int64_t{1}, x), tp, tysym, nullptr), xa_tr_dm_list(al_tail(al_tail(x)), tp, tysym, nullptr)));
    } else {
      return xa_tr_dm_list(x, tp, tysym, nullptr);
    }
  }
}

/// Rewrites one `let`/`let*`/`par-let` binding list: a typed `((x T) init)` binder substitutes `T` and every
/// initializer is rewritten, while the binder's own name is left exactly as written.
[[nodiscard]] AlVal xa_tr_dm_bnds(auto bs, auto tp, auto tysym, auto acc) {
  if (al_is_null(al_is_pair(bs))) {
    return al_reverse(acc);
  } else {
    return xa_tr_dm_bnds(
      al_tail(bs),
      tp,
      tysym,
      al_cons(xa_tr_dm_bnd(al_head(bs), tp, tysym), acc)
    );
  }
}

/// Rewrites one binding entry's binder and initializer.
[[nodiscard]] AlVal xa_tr_dm_bnd(auto b, auto tp, auto tysym) {
  if (al_is_null(al_is_pair(b))) {
    return b;
  } else {
    return al_cons(xa_tr_dm_binder(al_head(b), tp, tysym), xa_tr_dm_list(al_tail(b), tp, tysym, nullptr));
  }
}

/// Rewrites one binder: `(x T)` and `(x T pred)` substitute `T` (and rewrite the refinement predicate); a bare
/// `x` is a value name and is never substituted, so a local spelled like the type parameter keeps its name.
[[nodiscard]] AlVal xa_tr_dm_binder(auto v, auto tp, auto tysym) {
  if (al_is_pair(v) && al_is_pair(al_tail(v))) {
    return al_cons(al_head(v), al_cons(xa_tr_subst_tp(al_nth(int64_t{1}, v), tp, tysym), xa_tr_dm_list(al_tail(al_tail(v)), tp, tysym, nullptr)));
  } else {
    return v;
  }
}

/// Rewrites a typed binder list (`lambda` parameters, `bind` and `mv-let` binders).
[[nodiscard]] AlVal xa_tr_dm_binders(auto ps, auto tp, auto tysym, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(ps))) {
    return xa_tr_rev_onto(acc, ps);
  } else {
    return xa_tr_dm_binders(
      al_tail(ps),
      tp,
      tysym,
      al_cons(xa_tr_dm_binder(al_head(ps), tp, tysym), acc)
    );
  }
}

/// Rewrites a nested `lambda`: its typed parameters, then its optional `-> R` return annotation and body.
[[nodiscard]] AlVal xa_tr_dm_lambda(auto x, auto tp, auto tysym) {
  return al_cons(al_head(x), al_cons(xa_tr_dm_binders(al_nth(int64_t{1}, x), tp, tysym, nullptr), xa_tr_dm_lam_rest(al_tail(al_tail(x)), tp, tysym)));
}

/// Rewrites a lambda's optional `-> R` return annotation and then everything after it.
[[nodiscard]] AlVal xa_tr_dm_lam_rest(auto rest, auto tp, auto tysym) {
  if (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    al_equal(al_str(al_head(rest)), "->") &&
    al_is_pair(al_tail(rest))) {
    return al_cons(al_head(rest), al_cons(xa_tr_subst_tp(al_nth(int64_t{1}, rest), tp, tysym), xa_tr_dm_list(al_tail(al_tail(rest)), tp, tysym, nullptr)));
  } else {
    return xa_tr_dm_list(rest, tp, tysym, nullptr);
  }
}

/// Capability clause of an inherited default method, or nil when the trait declares it pure: the clause a `def`
/// takes, which names no capability at all for a pure method.
[[nodiscard]] AlVal xa_tr_default_caps(auto effs) {
  if (al_is_null(effs)) {
    return nullptr;
  } else if (al_is_null(al_tail(effs))) {
    return al_sym(al_head(effs));
  } else {
    return xa_tr_syms(effs, nullptr);
  }
}

/// Builds the lowered definition one impl inherits for a defaulted trait method it omits: the trait's own
/// parameter names, signature, contracts and body at the impl's target type, under the impl helper name of the
/// shared naming contract. Every parameter is concrete there, so Pass B resolves the sibling and supertrait
/// method calls of the body to the target's own impls and the inherited method dispatches no more than a
/// written one. The trait's `requires`/`ensures`/`decreases` clauses travel with the body, exactly as
/// `xa-tr-lower-method` carries them onto a written impl method, and the trait's type parameter is substituted
/// through every type annotation the body declares.
[[nodiscard]] AlVal xa_tr_default_def(auto mrec, auto tlow, auto tp, auto tycomp, auto tysym, auto hps, [[maybe_unused]] auto ctx) {
  const auto nm = xa_tr_method_sym(tlow, tycomp, al_nth(int64_t{0}, mrec), hps);
  const auto ps = xa_tr_default_params(al_nth(int64_t{2}, mrec), tp, tysym, nullptr);
  const auto ret = xa_tr_subst_tp(al_nth(int64_t{3}, mrec), tp, tysym);
  const auto cap = xa_tr_default_caps(al_nth(int64_t{4}, mrec));
  const auto ctrs = xa_tr_dm_subst(
    xa_tr_carry_ctrs(xa_nth_safe(int64_t{6}, mrec), nullptr, nullptr),
    tp,
    tysym
  );
  const auto body = xa_tr_dm_subst(al_nth(int64_t{7}, mrec), tp, tysym);
  const auto body2 = xa_append_fast(ctrs, body);
  const auto tail = al_if(al_is_null(cap), [&]() { return body2; }, [&]() { return al_cons(cap, body2); });
  return al_cons(al_sym("def"), al_cons(xa_tr_method_hdr(nm, hps), al_cons(ps, al_cons(al_sym("->"), al_cons(ret, tail)))));
}

/// Fails closed when an impl leaves a required trait method unimplemented, and generates the inherited
/// definition of every defaulted method it omits.
[[nodiscard]] AlVal xa_tr_inherit_methods(auto recs, auto seen, auto tlow, auto tp, auto tdisp, auto tycomp, auto tydisp, auto tysym, auto hps, auto ctx, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_sb_has_p(al_nth(int64_t{0}, al_head(recs)), seen))) {
    return xa_tr_inherit_methods(
      al_tail(recs),
      seen,
      tlow,
      tp,
      tdisp,
      tycomp,
      tydisp,
      tysym,
      hps,
      ctx,
      acc
    );
  } else if (al_is_null(xa_nth_safe(int64_t{7}, al_head(recs)))) {
    return xa_tr_inherit_methods(
      al_tail(recs),
      seen,
      tlow,
      tp,
      tdisp,
      tycomp,
      tydisp,
      tysym,
      hps,
      ctx,
      al_cons(xa_trxu_inherit_x(al_head(recs), tlow, tp, tdisp, tycomp, tydisp, tysym, hps, ctx), acc)
    );
  } else {
    return xa_tr_inherit_methods(
      al_tail(recs),
      seen,
      tlow,
      tp,
      tdisp,
      tycomp,
      tydisp,
      tysym,
      hps,
      ctx,
      al_cons(xa_tr_default_def(al_head(recs), tlow, tp, tycomp, tysym, hps, ctx), acc)
    );
  }
}

/// Fail-closed backstop for the naming contract: rejects two distinct `(trait, type, method)` triples that would
/// generate one `__xat_impl_` name. The z-encoding of `xa-tr-zenc` is injective, so `(impl (Ord A-B) ...)` and
/// `(impl (Ord A_B) ...)` lower to `__xat_impl_ord_az2db_cmp` and `__xat_impl_ord_az5fb_cmp` and this never fires;
/// it keeps a later generated `def` from silently answering both dispatch sites should the encoding ever regress.
[[nodiscard]] AlVal xa_tr_chk_impl_name_uniq(auto mangled, auto owner, auto ctx) {
  const auto prev = xa_avl_get(al_cat("mn:", mangled), ctx);
  if (al_is_null(prev) || al_equal(al_tail(prev), owner)) {
    return xa_avl_put(al_cat("mn:", mangled), owner, ctx);
  } else {
    throw std::runtime_error(al_str(al_cat("Impl error: trait impl methods ", al_cat(al_tail(prev), al_cat(" and ", al_cat(owner, al_cat(" both generate ", al_cat(mangled, "; rename one so the generated names stay distinct"))))))));
  }
}

/// Binds each of a trait's methods for one impl target to its generated helper name, checking first that no
/// other impl method already claims that name.
[[nodiscard]] AlVal xa_tr_reg_impl_methods(auto recs, auto tlow, auto tyident, auto tycomp, auto ctx) {
  if (al_is_null(recs)) {
    return ctx;
  } else {
    const auto m = al_nth(int64_t{0}, al_head(recs));
    const auto owner = xa_tr_k3(tlow, tyident, m);
    const auto mangled = xa_tr_impl_name_c(tlow, tycomp, m);
    const auto ctx1 = xa_tr_chk_impl_name_uniq(mangled, owner, ctx);
    return xa_tr_reg_impl_methods(
      al_tail(recs),
      tlow,
      tyident,
      tycomp,
      xa_avl_put(al_cat("im:", owner), mangled, ctx1)
    );
  }
}

/// Records one impl of the program for the supertrait check that runs once the whole top level is lowered.
[[nodiscard]] AlVal xa_tr_note_impl(auto tlow, auto tdisp, auto tysym, auto tydisp, auto pat, auto ctx) {
  return xa_avl_put(
    " ?impls",
    al_cons(al_list(tlow, tdisp, tysym, tydisp, pat), xa_tr_impl_notes(ctx)),
    ctx
  );
}

/// The impl records noted so far, in reverse declaration order.
[[nodiscard]] AlVal xa_tr_impl_notes(auto ctx) {
  const auto h = xa_avl_get(" ?impls", ctx);
  if (al_is_null(h)) {
    return nullptr;
  } else {
    return al_tail(h);
  }
}

/// Validates one `(impl (Trait Type) (def method ...) ...)` and returns `(lowered-defs . ctx)`. The target is a
/// named type: a structured one such as `(list i64)` is implemented through a parameterized impl of its
/// constructor (`xa-tr-lower-pimpl`), which keeps one impl per trait and constructor and so keeps coherence
/// decidable without an overlap search.
[[nodiscard]] AlVal xa_tr_lower_impl(auto f, auto ctx) {
  const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_nth(int64_t{1}, f); }, [&]() { return nullptr; });
  [[maybe_unused]] const auto _sh = [&]() -> AlVal {
    if (al_truthy(xa_proper_list_p(f)) &&
      al_is_pair(hdr) &&
      al_truthy(xa_proper_list_p(hdr)) &&
      al_is_sym(al_head(hdr)) &&
      al_is_pair(al_tail(hdr)) &&
      al_is_null(al_tail(al_tail(hdr)))) {
      return true;
    } else {
      throw std::runtime_error(al_str("Impl error: expected (impl (Trait Type) (def method ((x T) ...) -> R body) ...)"));
    }
  }();
  const auto tdisp = al_str(al_head(hdr));
  const auto tlow = al_string_downcase(tdisp);
  const auto trhit = xa_avl_get(al_cat("t:", tlow), ctx);
  [[maybe_unused]] const auto _tk = [&]() -> AlVal {
    if (al_is_null(trhit)) {
      throw std::runtime_error(al_str(al_cat("Impl error: unknown trait ", tdisp)));
    } else {
      return true;
    }
  }();
  const auto trec = al_tail(trhit);
  const auto tysym = al_nth(int64_t{1}, hdr);
  const auto tydisp = xa_tr_ty_show(tysym);
  const auto tylow = xa_tr_tyname(tysym);
  const auto tyhit = al_if(al_is_null(tylow), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_cat("ty:", tylow), ctx); });
  [[maybe_unused]] const auto _tyk = [&]() -> AlVal {
    if ((al_truthy(tylow) && al_truthy(xa_tr_prim_type_p(tylow))) || (!al_is_null(tyhit))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Impl error: invalid target type ", al_cat(tydisp, al_cat(" for trait ", al_cat(tdisp, "; a structured target is implemented by (impl ((a Trait) ...) (Trait (C a ...)) ...)"))))));
    }
  }();
  const auto tycomp = xa_tr_zenc(tylow);
  const auto ikey = al_cat("i:", xa_tr_k2(tlow, tylow));
  [[maybe_unused]] const auto _dup = [&]() -> AlVal {
    if (al_truthy(xa_sb_has_p(ikey, ctx))) {
      throw std::runtime_error(al_str(al_cat("Impl error: duplicate impl of trait ", al_cat(tdisp, al_cat(" for ", tydisp)))));
    } else {
      return true;
    }
  }();
  const auto ds = al_tail(al_tail(f));
  [[maybe_unused]] const auto _d0 = [&]() -> AlVal {
    if (al_is_pair(ds)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Impl error: impl of trait ", al_cat(tdisp, al_cat(" for ", al_cat(tydisp, " has no methods"))))));
    }
  }();
  const auto lr = xa_tr_lower_methods(
    ds,
    trec,
    tlow,
    tdisp,
    tycomp,
    tydisp,
    tysym,
    nullptr,
    nullptr,
    nullptr,
    ctx
  );
  const auto inh = xa_tr_inherit_methods(
    al_nth(int64_t{2}, trec),
    al_tail(lr),
    tlow,
    al_nth(int64_t{1}, trec),
    tdisp,
    tycomp,
    tydisp,
    tysym,
    nullptr,
    ctx,
    nullptr
  );
  const auto ctx1 = xa_avl_put(ikey, tydisp, ctx);
  return al_cons(xa_append_fast(al_head(lr), inh), xa_tr_reg_impl_methods(
    al_nth(int64_t{2}, trec),
    tlow,
    tylow,
    tycomp,
    xa_tr_note_impl(
      tlow,
      tdisp,
      tysym,
      tydisp,
      nullptr,
      xa_tr_note_inherited(inh, xa_tr_name_mod(tlow), ctx1)
    )
  ));
}

/// Tests whether an `(impl ...)` form is parameterized: its second element is the trait application and its
/// first the type-parameter list, where a concrete impl already holds a method definition.
[[nodiscard]] AlVal xa_tr_pimpl_form_p(auto f) {
  return xa_trmp_pimpl_form_p(f);
}

/// Parses the type-parameter list of a parameterized impl into `((name Trait ...) ...)` in declaration order,
/// accepting a bare `a` for an unconstrained parameter and `(a Ord ...)` for a constrained one.
[[nodiscard]] AlVal xa_tr_pimpl_tps(auto xs, auto disp, auto seen, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    throw std::runtime_error(al_str(al_cat("Impl error: malformed type parameter list of impl of trait ", disp)));
  } else {
    const auto p = al_head(xs);
    const auto s = [&]() -> AlVal {
      if (al_is_sym(p) && (!al_is_null(p))) {
        return p;
      } else if (al_is_pair(p) &&
        al_truthy(xa_proper_list_p(p)) &&
        al_is_sym(al_head(p)) &&
        (!al_is_null(al_head(p)))) {
        return al_head(p);
      } else {
        throw std::runtime_error(al_str(al_cat("Impl error: malformed type parameter list of impl of trait ", disp)));
      }
    }();
    const auto nm = al_string_downcase(al_str(s));
    [[maybe_unused]] const auto _v = [&]() -> AlVal {
      if (al_truthy(xa_prim_type_name_p(nm)) ||
        al_truthy(xa_sym_bang_p(s)) ||
        (al_string_find(al_str(s), "/", int64_t{0}) >= int64_t{0}) ||
        al_truthy(xa_sb_has_p(nm, seen))) {
        throw std::runtime_error(al_str(al_cat("Impl error: invalid type parameter ", al_cat(al_str(s), al_cat(" of impl of trait ", disp)))));
      } else {
        return true;
      }
    }();
    const auto ts = al_if(al_is_pair(p), [&]() { return xa_tr_cnames(al_tail(p), al_cat("impl of trait ", disp), al_str(s), nullptr); }, [&]() { return nullptr; });
    return xa_tr_pimpl_tps(
      al_tail(xs),
      disp,
      xa_avl_put(nm, true, seen),
      al_cons(al_cons(nm, ts), acc)
    );
  }
}

/// Header type parameters of the templates one parameterized impl lowers to, mirroring its own declaration.
[[nodiscard]] AlVal xa_tr_pimpl_hps(auto tps, auto acc) {
  if (al_is_null(tps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(tps);
    return xa_tr_pimpl_hps(
      al_tail(tps),
      al_cons(al_if(al_is_null(al_tail(p)), [&]() { return al_sym(al_head(p)); }, [&]() { return al_cons(al_sym(al_head(p)), xa_tr_syms(al_tail(p), nullptr)); }), acc)
    );
  }
}

/// Lowercase names of the target arguments of a parameterized impl `(C a b)`, or nil when any argument is not a
/// distinct type parameter the impl declares: a blanket impl abstracts over its whole target, never over part.
[[nodiscard]] AlVal xa_tr_targ_names(auto xs, auto tps, auto seen, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else if (al_is_null((al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs)))))) {
    return nullptr;
  } else {
    const auto nm = al_string_downcase(al_str(al_head(xs)));
    if (al_is_null(xa_tr_cp_member_p(nm, tps)) || al_truthy(xa_sb_has_p(nm, seen))) {
      return nullptr;
    } else {
      return xa_tr_targ_names(al_tail(xs), tps, xa_avl_put(nm, true, seen), al_cons(nm, acc));
    }
  }
}

/// Validates every constraint of a parameterized impl's type parameters against the declared traits.
[[nodiscard]] AlVal xa_tr_chk_pimpl_tps(auto tps, auto disp, auto ctx) {
  if (al_is_null(tps)) {
    return true;
  } else {
    [[maybe_unused]] const auto _c = xa_tr_chk_traits(
      al_tail(al_head(tps)),
      al_head(al_head(tps)),
      al_cat("impl of trait ", disp),
      ctx
    );
    return xa_tr_chk_pimpl_tps(al_tail(tps), disp, ctx);
  }
}

/// Validates one `(impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)` and returns
/// `(method-templates . ctx)`. Coherence is enforced here: one parameterized impl per trait and constructor,
/// and never alongside a concrete impl of the same trait for a target of that constructor.
[[nodiscard]] AlVal xa_tr_lower_pimpl(auto f, auto ctx) {
  const auto tpsraw = al_nth(int64_t{1}, f);
  const auto hdr = al_nth(int64_t{2}, f);
  [[maybe_unused]] const auto _sh = [&]() -> AlVal {
    if (al_truthy(xa_proper_list_p(f)) &&
      al_truthy(xa_proper_list_p(hdr)) &&
      al_is_sym(al_head(hdr)) &&
      al_is_pair(al_tail(hdr)) &&
      al_is_null(al_tail(al_tail(hdr)))) {
      return true;
    } else {
      throw std::runtime_error(al_str("Impl error: expected (impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)"));
    }
  }();
  const auto tdisp = al_str(al_head(hdr));
  const auto tlow = al_string_downcase(tdisp);
  const auto trhit = xa_avl_get(al_cat("t:", tlow), ctx);
  [[maybe_unused]] const auto _tk = [&]() -> AlVal {
    if (al_is_null(trhit)) {
      throw std::runtime_error(al_str(al_cat("Impl error: unknown trait ", tdisp)));
    } else {
      return true;
    }
  }();
  const auto trec = al_tail(trhit);
  const auto psplit = xa_tref_pimpl_split(tpsraw, tdisp, nullptr, nullptr, nullptr);
  const auto tps0 = xa_tr_pimpl_tps(al_head(psplit), tdisp, nullptr, nullptr);
  [[maybe_unused]] const auto _ct = xa_tr_chk_pimpl_tps(tps0, tdisp, ctx);
  [[maybe_unused]] const auto _cs = xa_tref_chk_shorthand(tps0, al_cat("impl of trait ", tdisp), ctx);
  const auto wcons = xa_tref_wcons(
    al_nth(int64_t{2}, psplit),
    al_nth(int64_t{1}, psplit),
    al_cat("impl of trait ", tdisp),
    ctx,
    nullptr
  );
  [[maybe_unused]] const auto _dt = xa_tref_chk_determined(al_nth(int64_t{1}, psplit), wcons, tdisp);
  const auto tps = xa_tref_merge_ivars(tps0, wcons, nullptr);
  const auto tysym = al_nth(int64_t{1}, hdr);
  const auto tydisp = xa_tr_ty_show(tysym);
  [[maybe_unused]] const auto _tc = [&]() -> AlVal {
    if (al_is_pair(tysym) &&
      al_truthy(xa_proper_list_p(tysym)) &&
      al_is_sym(al_head(tysym)) &&
      (!al_is_null(al_head(tysym))) &&
      al_is_pair(al_tail(tysym))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Impl error: invalid target type ", al_cat(tydisp, al_cat(" for trait ", tdisp)))));
    }
  }();
  const auto chead = al_string_downcase(al_str(al_head(tysym)));
  const auto targs = xa_tr_targ_names(al_tail(tysym), tps, nullptr, nullptr);
  [[maybe_unused]] const auto _ta = [&]() -> AlVal {
    if (al_truthy(targs) && al_equal(xa_list_len(targs), xa_list_len(tps))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Impl error: target ", al_cat(tydisp, al_cat(" of trait ", al_cat(tdisp, " must apply its constructor to each declared type parameter exactly once"))))));
    }
  }();
  [[maybe_unused]] const auto _ca = xa_tr_chk_ctor(chead, xa_list_len(targs), tdisp, tydisp, ctx);
  const auto pkey = al_cat("p:", xa_tr_k2(tlow, chead));
  [[maybe_unused]] const auto _dup = [&]() -> AlVal {
    if (al_truthy(xa_sb_has_p(pkey, ctx))) {
      throw std::runtime_error(al_str(al_cat("Impl error: overlapping impls of trait ", al_cat(tdisp, al_cat(" for ", al_cat(tydisp, " and for an earlier target of the same constructor"))))));
    } else {
      return true;
    }
  }();
  const auto hps = xa_tref_pimpl_hps(
    xa_tr_pimpl_hps(tps0, nullptr),
    al_nth(int64_t{1}, psplit),
    al_nth(int64_t{2}, psplit)
  );
  const auto hcomp = xa_tr_zenc(chead);
  const auto ds = al_tail(al_tail(al_tail(f)));
  [[maybe_unused]] const auto _d0 = [&]() -> AlVal {
    if (al_is_pair(ds)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Impl error: impl of trait ", al_cat(tdisp, al_cat(" for ", al_cat(tydisp, " has no methods"))))));
    }
  }();
  const auto lr = xa_tr_lower_methods(
    ds,
    trec,
    tlow,
    tdisp,
    hcomp,
    tydisp,
    tysym,
    hps,
    nullptr,
    nullptr,
    ctx
  );
  const auto inh = xa_tr_inherit_methods(
    al_nth(int64_t{2}, trec),
    al_tail(lr),
    tlow,
    al_nth(int64_t{1}, trec),
    tdisp,
    hcomp,
    tydisp,
    tysym,
    hps,
    ctx,
    nullptr
  );
  const auto ctx1 = xa_avl_put(pkey, al_list(tps, targs, tysym, tydisp), ctx);
  return al_cons(xa_append_fast(al_head(lr), inh), xa_tr_note_impl(
    tlow,
    tdisp,
    tysym,
    tydisp,
    tps,
    xa_tr_note_inherited(inh, xa_tr_name_mod(tlow), ctx1)
  ));
}

/// Tests whether any header parameter carries a `(a Trait ...)` constraint list.
[[nodiscard]] AlVal xa_tr_cparam_list_p(auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else if (al_is_pair(al_head(ps))) {
    return true;
  } else if (al_is_sym(al_head(ps)) &&
    (!al_is_null(al_head(ps))) &&
    al_equal(al_string_downcase(al_str(al_head(ps))), ":where")) {
    return true;
  } else {
    return xa_tr_cparam_list_p(al_tail(ps));
  }
}

/// Tests whether a `def` header declares at least one trait-constrained type parameter.
[[nodiscard]] AlVal xa_tr_cparam_hdr_p(auto hdr) {
  if (al_is_pair(hdr) && al_truthy(xa_proper_list_p(hdr))) {
    return xa_tr_cparam_list_p(al_tail(hdr));
  } else {
    return nullptr;
  }
}

/// Lowercase name a `def`/`def-`/`defun`/`defun-local` header declares, or nil for a malformed header; both the
/// plain `(def f ...)` and the generic `(def (f a) ...)` spellings are accepted without validating them yet.
[[nodiscard]] AlVal xa_tr_def_name(auto f) {
  const auto nm = xa_def_hdr_name(al_nth(int64_t{1}, f));
  if (al_is_null(nm) || al_is_null(al_is_sym(nm))) {
    return nullptr;
  } else {
    return al_string_downcase(al_str(nm));
  }
}

/// Tests whether a name intrudes on the `__xat_` namespace the trait lowering owns (impl helpers
/// `__xat_impl_<trait>_<type>_<method>`, specializations `<fn>__xat_<type>...` and template checks).
[[nodiscard]] AlVal xa_tr_reserved_name_p(auto nm) {
  if (al_is_null(nm)) {
    return nullptr;
  } else {
    return (al_string_find(nm, "__xat_", int64_t{0}) >= int64_t{0});
  }
}

/// Lowercase names of the fields of a struct or of one ADT variant (`f` or `(f T)` entries): every generated
/// accessor and updater name is derived from one of them.
[[nodiscard]] AlVal xa_tr_field_names(auto fields, auto acc) {
  if (al_is_null(al_is_pair(fields))) {
    return acc;
  } else {
    const auto fl = al_head(fields);
    const auto nm = [&]() -> AlVal {
      if (al_is_sym(fl) && (!al_is_null(fl))) {
        return al_string_downcase(al_str(fl));
      } else if (al_is_pair(fl) && al_is_sym(al_head(fl)) && (!al_is_null(al_head(fl)))) {
        return al_string_downcase(al_str(al_head(fl)));
      } else {
        return nullptr;
      }
    }();
    return xa_tr_field_names(
      al_tail(fields),
      al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return al_cons(nm, acc); })
    );
  }
}

/// Lowercase names the variants of one `data` declaration bind: each constructor and its field names.
[[nodiscard]] AlVal xa_tr_variant_names(auto vars, auto acc) {
  if (al_is_null(al_is_pair(vars))) {
    return acc;
  } else {
    const auto v = al_head(vars);
    return xa_tr_variant_names(
      al_tail(vars),
      [&]() -> AlVal {
        if (al_is_sym(v) && (!al_is_null(v))) {
          return al_cons(al_string_downcase(al_str(v)), acc);
        } else if (al_is_pair(v) && al_is_sym(al_head(v)) && (!al_is_null(al_head(v)))) {
          return xa_tr_field_names(al_tail(v), al_cons(al_string_downcase(al_str(al_head(v))), acc));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Lowercase names of the methods a trait declaration introduces as global call names, a default method's own
/// name included (its entry is headed by the `def` keyword, not by the method name).
[[nodiscard]] AlVal xa_tr_method_names(auto ms, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return acc;
  } else {
    return xa_tr_method_names(al_tail(ms), xa_tr_cons_method_name(al_head(ms), acc));
  }
}

/// Name one trait body entry binds as a global call name, or the accumulator unchanged for an entry that binds
/// none (the `:super` keyword and the supertrait clauses that follow it).
[[nodiscard]] AlVal xa_tr_cons_method_name(auto m, auto acc) {
  if (al_truthy(xa_tr_dmethod_p(m))) {
    return al_cons(al_string_downcase(al_str(al_nth(int64_t{1}, m))), acc);
  } else if (al_is_pair(m) && al_is_sym(al_head(m)) && (!al_is_null(al_head(m)))) {
    return al_cons(al_string_downcase(al_str(al_head(m))), acc);
  } else {
    return acc;
  }
}

/// Lowercase names one top-level form binds: a definition, macro, FFI import or `defvar` name, a struct or ADT
/// with its fields, variants and variant fields, a type alias, or a trait with its methods. A form left wrapped
/// by module flattening is read through its `__xa_mod_top` wrapper. Every name a generated helper (`make-`, `-p`,
/// accessor, updater, constructor) can be derived from is included.
[[nodiscard]] AlVal xa_tr_binder_names(auto f) {
  if (al_is_null((al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))))) {
    return nullptr;
  } else {
    const auto hn = al_string_downcase(al_str(al_head(f)));
    const auto disp = xa_tr_hdr_disp(al_nth(int64_t{1}, f));
    if (al_equal(hn, "__xa_mod_top")) {
      if (al_is_pair(al_tail(al_tail(f)))) {
        return xa_tr_binder_names(al_nth(int64_t{2}, f));
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_str_in(hn, "def", "def-", "defun", "defun-local"))) {
      const auto nm = xa_tr_def_name(f);
      if (al_is_null(nm)) {
        return nullptr;
      } else {
        return al_list(nm);
      }
    } else if (al_truthy(xa_str_in(hn, "defmacro", "extern-c", "defvar"))) {
      if (al_is_sym(al_nth(int64_t{1}, f)) && (!(al_is_null(al_nth(int64_t{1}, f))))) {
        return al_list(al_string_downcase(al_str(al_nth(int64_t{1}, f))));
      } else {
        return nullptr;
      }
    } else if (al_is_null(disp)) {
      return nullptr;
    } else if (al_truthy(xa_str_in(hn, "struct", "defstruct"))) {
      return xa_tr_field_names(al_tail(al_tail(f)), al_list(al_string_downcase(disp)));
    } else if (al_equal(hn, "data")) {
      return xa_tr_variant_names(al_tail(al_tail(f)), al_list(al_string_downcase(disp)));
    } else if (al_equal(hn, "type")) {
      return al_list(al_string_downcase(disp));
    } else if (al_equal(hn, "trait")) {
      return xa_tr_method_names(al_tail(al_tail(f)), al_list(al_string_downcase(disp)));
    } else {
      return nullptr;
    }
  }
}

/// First name of a list that intrudes on the reserved `__xat_` namespace, or nil.
[[nodiscard]] AlVal xa_tr_first_reserved(auto nms) {
  if (al_is_null(nms)) {
    return nullptr;
  } else if (al_truthy(xa_tr_reserved_name_p(al_head(nms)))) {
    return al_head(nms);
  } else {
    return xa_tr_first_reserved(al_tail(nms));
  }
}

/// Fails closed before the trait passes lower anything when user source binds a `__xat_` name at the top level:
/// a definition, an ADT constructor or field, a struct, macro, FFI import or alias so named would otherwise
/// silently take the place of a generated impl helper or specialization. Only binders are rejected, so a program
/// may still call a generated name by the shared naming contract.
[[nodiscard]] AlVal xa_tr_chk_reserved(auto forms) {
  if (al_is_null(forms)) {
    return true;
  } else {
    const auto bad = xa_tr_first_reserved(xa_tr_binder_names(al_head(forms)));
    if (al_is_null(bad)) {
      return xa_tr_chk_reserved(al_tail(forms));
    } else {
      throw std::runtime_error(al_str(al_cat("Trait error: forbidden internal compiler name ", al_cat(bad, ": the __xat_ prefix is reserved for trait lowering"))));
    }
  }
}

/// Detects forms the compiler itself prepared: the embedded stdlib region `(__xa_std_begin)` is only added by
/// `xa-prep-std-forms` after a full expansion, and user source can never spell an `__xa_` form. The sandbox and
/// JIT front ends re-scan their own expansion through `xa-scan-top-loop`, so this marks a second run in which
/// every `__xat_` definition is a helper the first run generated.
[[nodiscard]] AlVal xa_tr_prepared_p(auto forms) {
  if (al_is_null(forms)) {
    return nullptr;
  } else if (al_is_pair(al_head(forms)) && al_equal(al_head(al_head(forms)), al_sym("__xa_std_begin"))) {
    return true;
  } else {
    return xa_tr_prepared_p(al_tail(forms));
  }
}

/// Scans the top level for trait syntax, constrained generic headers, or a binder taking a reserved name.
[[nodiscard]] AlVal xa_tr_needs_loop(auto forms) {
  if (al_is_null(forms)) {
    return nullptr;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "trait") || al_equal(hn, "impl")) {
        return true;
      } else if (al_truthy(xa_str_in(hn, "def", "def-", "defun", "defun-local")) &&
        al_truthy(xa_tr_cparam_hdr_p(al_nth(int64_t{1}, f)))) {
        return true;
      } else if (!al_is_null(xa_tr_first_reserved(xa_tr_binder_names(f)))) {
        return true;
      } else if (al_truthy(xa_trdyn_needs_p(al_list(f), int64_t{0}))) {
        return true;
      } else {
        return xa_tr_needs_loop(al_tail(forms));
      }
    } else {
      return xa_tr_needs_loop(al_tail(forms));
    }
  }
}

/// Whole-program gate: both trait passes are skipped unless the program uses the feature at all. A binder taking
/// a reserved `__xat_` name counts, so Pass A reaches it and rejects it even in a trait-free program. Forms the
/// compiler already expanded (`xa-tr-prepared-p`) never need the passes again: re-running Pass A there would
/// reject the impl helpers and specializations the first run generated, so the passes are idempotent.
[[nodiscard]] AlVal xa_tr_needs_p(auto forms) {
  if (al_truthy(xa_tr_prepared_p(forms))) {
    return nullptr;
  } else {
    return xa_tr_needs_loop(forms);
  }
}

/// Separate-compilation gate: a unit with no trait syntax of its own still needs both passes when a sibling's
/// XIF1 preamble carries trait or impl metadata, which is the only way its trait-method calls resolve.
[[nodiscard]] AlVal xa_tr_ifm_needs_p(auto ifm) {
  if (al_is_null(ifm)) {
    return nullptr;
  } else {
    const auto f = al_head(ifm);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_truthy(xa_str_in(
        al_string_downcase(al_str(al_head(f))),
        "__xa_trait_meta",
        "__xa_impl_meta",
        "__xa_trait_meta2",
        "__xa_impl_meta2"
      ))) {
      return true;
    } else {
      return xa_tr_ifm_needs_p(al_tail(ifm));
    }
  }
}

/// Module a surface `(impl ...)` block was written in: the prefix module flattening gave its method definitions,
/// or nil for an impl written at the top level. The lowered helpers of a module's impl keep that module's
/// privacy, so its methods may call the module's own private helpers exactly as its functions do.
[[nodiscard]] AlVal xa_tr_impl_owner(auto f) {
  return xa_tr_impl_owner_loop(al_tail(f));
}

/// First module prefix a method definition inside an impl block carries, skipping the header forms that
/// precede it (a parameterized impl writes its type parameters and target before the first `def`).
[[nodiscard]] AlVal xa_tr_impl_owner_loop(auto xs) {
  if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else if (al_is_pair(al_head(xs)) &&
    al_is_sym(al_head(al_head(xs))) &&
    (!al_is_null(al_head(al_head(xs)))) &&
    al_truthy(xa_str_in(
      al_string_downcase(al_str(al_head(al_head(xs)))),
      "def",
      "defun",
      "def-",
      "defun-local"
    )) &&
    al_is_pair(al_tail(al_head(xs))) &&
    al_is_sym(al_nth(int64_t{1}, al_head(xs))) &&
    (!(al_is_null(al_nth(int64_t{1}, al_head(xs)))))) {
    return xa_tr_name_mod(al_string_downcase(al_str(al_nth(int64_t{1}, al_head(xs)))));
  } else {
    return xa_tr_impl_owner_loop(al_tail(xs));
  }
}

/// Records the module that wrote one impl against each helper its methods lowered to, under the `io:` keys
/// `xa-tr-own-privs` reads back. The helpers carry the shared global naming contract, so their own names cannot
/// say which module's private helpers their bodies may call.
[[nodiscard]] AlVal xa_tr_note_owners(auto ds, auto owner, auto ctx) {
  if (al_is_null(ds)) {
    return ctx;
  } else {
    const auto nm = xa_tr_def_name(al_head(ds));
    return xa_tr_note_owners(
      al_tail(ds),
      owner,
      al_if((al_is_null(nm) || al_truthy(xa_sb_has_p(al_cat("io:", nm), ctx))), [&]() { return ctx; }, [&]() { return xa_avl_put(al_cat("io:", nm), owner, ctx); })
    );
  }
}

/// Records the trait's own module as the owner of every default method body an impl inherits. That body is the
/// trait declaration's code, copied verbatim from inside `(module m ...)`, so it keeps the privacy of the
/// module that wrote it and may call that module's `def-` helpers even when the impl itself is written outside
/// `m`. A written impl method records the module that wrote the impl instead, which `xa-tr-lower-loop` does
/// afterwards and which never overwrites an owner recorded here.
[[nodiscard]] AlVal xa_tr_note_inherited(auto ds, auto tmod, auto ctx) {
  if (al_is_null(tmod)) {
    return ctx;
  } else {
    return xa_tr_note_owners(ds, tmod, ctx);
  }
}

/// Rewrites the program, dropping trait declarations and replacing each impl with its lowered methods.
[[nodiscard]] AlVal xa_tr_lower_loop(auto forms, auto ctx, auto acc) {
  if (al_is_null(forms)) {
    return al_cons(al_reverse(acc), ctx);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "trait")) {
        return xa_tr_lower_loop(al_tail(forms), ctx, acc);
      } else if (al_equal(hn, "impl")) {
        [[maybe_unused]] const auto _rt = xa_trmp_chk_rec_targets(f, ctx);
        const auto r = [&]() -> AlVal {
          if (al_truthy(xa_trmp_impl_form_p(f, ctx))) {
            return xa_trmp_lower_impl(f, ctx);
          } else if (al_truthy(xa_tr_pimpl_form_p(f))) {
            return xa_tr_lower_pimpl(f, ctx);
          } else {
            return xa_tr_lower_impl(f, ctx);
          }
        }();
        const auto own = xa_tr_impl_owner(f);
        const auto ctx1 = al_if(al_is_null(own), [&]() { return al_tail(r); }, [&]() { return xa_tr_note_owners(al_head(r), own, al_tail(r)); });
        return xa_tr_lower_loop(al_tail(forms), ctx1, xa_append_fast(al_reverse(al_head(r)), acc));
      } else {
        return xa_tr_lower_loop(al_tail(forms), ctx, al_cons(f, acc));
      }
    } else {
      return xa_tr_lower_loop(al_tail(forms), ctx, al_cons(f, acc));
    }
  }
}

/// Tests whether a type implements a trait through a registered impl of its exact shape, or through the
/// parameterized impl of its constructor: the structural coherence question a supertrait obligation asks.
[[nodiscard]] AlVal xa_tr_has_any_impl_p(auto tlow, auto ty, auto ctx) {
  const auto ident = xa_tr_ty_ident(ty);
  const auto head = xa_tr_ty_head(ty);
  return al_or(
    al_and(
      ident,
      [&]() -> AlVal {
        return xa_sb_has_p(al_cat("i:", xa_tr_k2(tlow, ident)), ctx);
      }
    ),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(ty),
        [&]() -> AlVal {
          return al_and(
            head,
            [&]() -> AlVal {
              return xa_sb_has_p(al_cat("p:", xa_tr_k2(tlow, head)), ctx);
            }
          );
        }
      );
    }
  );
}

/// Fails closed when one impl's target type implements the trait but not every supertrait the trait requires.
[[nodiscard]] AlVal xa_tr_chk_super_list(auto ss, auto rec, auto ctx) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_truthy(xa_tr_super_ok_p(al_head(ss), rec, ctx))) {
    return xa_tr_chk_super_list(al_tail(ss), rec, ctx);
  } else {
    throw std::runtime_error(al_str(al_cat("Impl error: type ", al_cat(al_nth(int64_t{3}, rec), al_cat(" must implement supertrait ", al_cat(xa_tr_trait_disp(al_head(ss), ctx), al_cat(" required by ", al_nth(int64_t{1}, rec))))))));
  }
}

/// Tests one supertrait obligation of one impl. A concrete impl asks only whether its target implements the
/// supertrait; a parameterized impl is held to the same obligation structurally, over its whole constructor.
[[nodiscard]] AlVal xa_tr_super_ok_p(auto slow, auto rec, auto ctx) {
  const auto ty = al_nth(int64_t{2}, rec);
  const auto cps = xa_nth_safe(int64_t{4}, rec);
  if (al_is_null(cps)) {
    return xa_tr_has_any_impl_p(slow, ty, ctx);
  } else {
    return xa_tr_psuper_ok_p(slow, ty, cps, ctx);
  }
}

/// Tests the supertrait obligation of a parameterized impl `(impl ((a Bounds) ...) (Trait (C a ...)) ...)`.
/// A concrete impl of the exact target satisfies it; otherwise the supertrait needs a parameterized impl of
/// the same constructor whose own element constraints this impl's bounds already entail. That is what rejects
/// `(impl (a) (Ord (list a)) ...)` beside `(impl ((a Eq)) (Eq (list a)) ...)`: the unconstrained `a` cannot
/// promise the `Eq a` the supertrait's impl demands, so no `Eq (list a)` exists for every `a`.
[[nodiscard]] AlVal xa_tr_psuper_ok_p(auto slow, auto ty, auto cps, auto ctx) {
  const auto ident = xa_tr_ty_ident(ty);
  const auto head = al_if((al_is_pair(ty) && al_truthy(xa_proper_list_p(ty))), [&]() { return xa_tr_ty_head(ty); }, [&]() { return nullptr; });
  const auto hit = al_if(al_is_null(head), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_cat("p:", xa_tr_k2(slow, head)), ctx); });
  if (al_truthy(ident) && al_truthy(xa_sb_has_p(al_cat("i:", xa_tr_k2(slow, ident)), ctx))) {
    return true;
  } else if (al_is_null(hit)) {
    return nullptr;
  } else {
    return xa_tr_entail_args(al_nth(int64_t{0}, al_tail(hit)), al_tail(ty), cps, ctx);
  }
}

/// Tests that every element constraint the supertrait's parameterized impl places on its type argument in one
/// position is already carried by the bound this impl declares on the parameter in that position.
[[nodiscard]] AlVal xa_tr_entail_args(auto stps, auto targs, auto cps, auto ctx) {
  if (al_is_null(stps)) {
    return true;
  } else if (al_is_null(al_is_pair(targs))) {
    return nullptr;
  } else if (al_truthy(xa_tr_entail_one(al_tail(al_head(stps)), al_head(targs), cps, ctx))) {
    return xa_tr_entail_args(al_tail(stps), al_tail(targs), cps, ctx);
  } else {
    return nullptr;
  }
}

/// Tests that the bounds this impl declares on one of its type parameters cover every trait `need` lists, the
/// supertrait closure of those bounds included.
[[nodiscard]] AlVal xa_tr_entail_one(auto need, auto a, auto cps, auto ctx) {
  const auto nm = al_if((al_is_sym(a) && (!al_is_null(a))), [&]() { return al_string_downcase(al_str(a)); }, [&]() { return nullptr; });
  const auto hit = al_if(al_is_null(nm), [&]() { return nullptr; }, [&]() { return xa_tr_cp_assoc(nm, cps); });
  const auto have = al_if(al_is_null(hit), [&]() { return nullptr; }, [&]() { return xa_tr_low_list(xa_tr_close_bounds(al_tail(hit), ctx), nullptr); });
  return xa_tr_traits_cover_p(xa_tr_low_list(need, nullptr), have);
}

/// The `(name . bounds)` entry one type parameter has in a constraint list, or nil when it is not there.
[[nodiscard]] AlVal xa_tr_cp_assoc(auto nm, auto cps) {
  if (al_is_null(cps)) {
    return nullptr;
  } else if (al_equal(nm, al_head(al_head(cps)))) {
    return al_head(cps);
  } else {
    return xa_tr_cp_assoc(nm, al_tail(cps));
  }
}

/// Tests that every lowercase trait name of `need` occurs in `have`.
[[nodiscard]] AlVal xa_tr_traits_cover_p(auto need, auto have) {
  if (al_is_null(need)) {
    return true;
  } else if (al_truthy(xa_tr_eff_member_p(al_head(need), have))) {
    return xa_tr_traits_cover_p(al_tail(need), have);
  } else {
    return nullptr;
  }
}

/// Checks the supertrait obligation of every impl the unit lowered, concrete and parameterized alike. It runs
/// once the whole top level is lowered, so an `(impl (Eq T) ...)` may be written after the `(impl (Ord T) ...)`
/// whose supertrait it satisfies, and a parameterized target is satisfied by a parameterized supertrait impl of
/// the same constructor.
[[nodiscard]] AlVal xa_tr_chk_supers(auto notes, auto ctx) {
  if (al_is_null(notes)) {
    return true;
  } else {
    [[maybe_unused]] const auto _c = xa_tr_chk_super_list(
      xa_tr_all_supers(al_nth(int64_t{0}, al_head(notes)), ctx),
      al_head(notes),
      ctx
    );
    return xa_tr_chk_supers(al_tail(notes), ctx);
  }
}

/// Pass A entry point: `(forms . ctx)` with traits validated, impls lowered and declarations removed. The unit's ADT
/// variants ride in the context for the carried-contract capture check (`xa-tr-ref-tn`).
[[nodiscard]] AlVal xa_tr_pass_a(auto forms, auto seedctx) {
  [[maybe_unused]] const auto _rsv = xa_tr_chk_reserved(forms);
  const auto ctx00 = xa_tr_alias_env(forms, seedctx);
  const auto ctx0 = xa_avl_put(" ?rtn", xa_ref_collect_vars(forms, nullptr), ctx00);
  const auto r = xa_trdyn_pass_a(
    forms,
    xa_tr_lower_loop(
      forms,
      xa_tr_collect_traits(forms, xa_tr_collect_types(forms, ctx0)),
      nullptr
    )
  );
  [[maybe_unused]] const auto _sup = xa_tr_chk_supers(xa_tr_impl_notes(al_tail(r)), al_tail(r));
  [[maybe_unused]] const auto _msup = xa_trmp_chk_supers(xa_trmp_notes(al_tail(r)), al_tail(r));
  return xa_trxu_pass_a_post(forms, r);
}

/// Renders one trait method as its metadata tuple `(<method> ((<param> <type>) ...) <ret> (<effect> ...))`, with a
/// fifth `((requires ...) (ensures ...) ...)` slot when the method declares contracts, so an impl in a sibling
/// unit carries the trait's contracts exactly as an impl in the declaring unit does.
[[nodiscard]] AlVal xa_tr_meta_methods(auto recs, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else {
    const auto r = al_head(recs);
    const auto ctrs = xa_nth_safe(int64_t{6}, r);
    const auto base = al_list(
      al_nth(int64_t{1}, r),
      xa_tr_meta_params(al_nth(int64_t{2}, r), nullptr),
      al_nth(int64_t{3}, r),
      al_nth(int64_t{4}, r)
    );
    return xa_tr_meta_methods(
      al_tail(recs),
      al_cons(al_if(al_is_null(ctrs), [&]() { return base; }, [&]() { return xa_append_fast(base, al_list(ctrs)); }), acc)
    );
  }
}

/// Renders a trait method's parameters as `(<name> <type>)` lists, the one shape the XIF1 line protocol, the
/// linker's validator and `xa-tr-seed-params` all agree on (the trait table's own `(name . type)` pairs never
/// cross a unit boundary).
[[nodiscard]] AlVal xa_tr_meta_params(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else {
    return xa_tr_meta_params(
      al_tail(ps),
      al_cons(al_list(al_head(al_head(ps)), al_tail(al_head(ps))), acc)
    );
  }
}

/// Rebuilds the `(name . type)` parameter pairs of a seeded trait method from its metadata tuple.
[[nodiscard]] AlVal xa_tr_seed_params(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else {
    return xa_tr_seed_params(
      al_tail(ps),
      al_cons(al_cons(al_nth(int64_t{0}, al_head(ps)), al_nth(int64_t{1}, al_head(ps))), acc)
    );
  }
}

/// Metadata record of one trait the unit declares itself, read back from the validated trait table. A trait
/// with supertraits carries them in a sixth slot, so a sibling unit's `(impl (Ord T) ...)` is held to the same
/// supertrait obligation as one written beside the declaration; a trait with none keeps the five-slot record.
[[nodiscard]] AlVal xa_tr_trait_meta(auto tlow, auto ctx) {
  const auto hit = xa_avl_get(al_cat("t:", tlow), ctx);
  if (al_is_null(hit)) {
    return nullptr;
  } else {
    const auto v = al_tail(hit);
    const auto sup = xa_nth_safe(int64_t{3}, v);
    const auto base = al_list(
      al_sym("__xa_trait_meta"),
      tlow,
      al_nth(int64_t{0}, v),
      al_nth(int64_t{1}, v),
      xa_tr_meta_methods(al_nth(int64_t{2}, v), nullptr)
    );
    if (al_is_null(sup)) {
      return base;
    } else {
      return xa_append_fast(base, al_list(sup));
    }
  }
}

/// Metadata record of one impl the unit provides, naming each method it defines under the shared mangling contract,
/// read from the impl block itself rather than the trait table. A parameterized impl passes its type-parameter list as `bp`: its record names the target CONSTRUCTOR, lists the `__xat_bimpl_` templates and carries a fifth constraint slot, so the linker rejects two units implementing one trait for one whole constructor.
[[nodiscard]] AlVal xa_tr_impl_meta(auto f, auto tlow, auto tylow, auto bp) {
  const auto ms = [&]() -> AlVal {
    if (al_is_null(tylow)) {
      return nullptr;
    } else {
      return xa_tr_impl_meta_methods(
        al_if(al_truthy(bp), [&]() { return al_tail(al_tail(al_tail(f))); }, [&]() { return al_tail(al_tail(f)); }),
        tlow,
        tylow,
        bp,
        nullptr
      );
    }
  }();
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_truthy(bp)) {
    return al_list(al_sym("__xa_impl_meta"), tlow, tylow, ms, xa_tr_bimpl_cons(bp, nullptr));
  } else {
    return al_list(al_sym("__xa_impl_meta"), tlow, tylow, ms);
  }
}

/// Collects the `(<method> <mangled>)` pairs of the methods one impl block defines.
[[nodiscard]] AlVal xa_tr_impl_meta_methods(auto ds, auto tlow, auto tylow, auto bp, auto acc) {
  if (al_is_null(al_is_pair(ds))) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(ds);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(d) &&
        al_is_sym(al_head(d)) &&
        al_is_pair(al_tail(d)) &&
        al_is_sym(al_nth(int64_t{1}, d)) &&
        al_truthy(xa_str_in(al_string_downcase(al_str(al_head(d))), "def", "defun", "def-", "defun-local"))) {
        return xa_tr_base_name(al_string_downcase(al_str(al_nth(int64_t{1}, d))));
      } else {
        return nullptr;
      }
    }();
    return xa_tr_impl_meta_methods(
      al_tail(ds),
      tlow,
      tylow,
      bp,
      [&]() -> AlVal {
        if (al_is_null(nm)) {
          return acc;
        } else {
          return al_cons(al_list(
            nm,
            al_if(al_truthy(bp), [&]() { return xa_tr_bimpl_name(tlow, xa_tr_zenc(tylow), nm); }, [&]() { return xa_tr_impl_name(tlow, tylow, nm); })
          ), acc);
        }
      }()
    );
  }
}

/// Walks the unit's own top level, emitting one metadata record per `trait` and per `impl` it declares. A trait
/// or impl seeded from a sibling's interface is deliberately not re-emitted: exactly one unit owns each, which
/// is what lets the linker reject a duplicate across units.
[[nodiscard]] AlVal xa_tr_metas_loop(auto forms, auto ctx, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      const auto hdr = al_nth(int64_t{1}, f);
      const auto hok = (al_is_pair(hdr) && al_is_sym(al_head(hdr)));
      if (al_equal(hn, "trait") && al_truthy(hok)) {
        return xa_tr_metas_loop(
          al_tail(forms),
          ctx,
          xa_tr_cons_meta(
            xa_trmp_trait_meta_any(al_string_downcase(al_str(al_head(hdr))), ctx),
            acc
          )
        );
      } else if (al_equal(hn, "impl")) {
        return xa_tr_metas_loop(
          al_tail(forms),
          ctx,
          xa_tr_cons_meta(xa_trmp_impl_meta_any(f, hdr, ctx), acc)
        );
      } else {
        return xa_tr_metas_loop(al_tail(forms), ctx, acc);
      }
    } else {
      return xa_tr_metas_loop(al_tail(forms), ctx, acc);
    }
  }
}

/// Accumulates one metadata record, dropping the nil a malformed declaration yields (the unit's own compile
/// reports it; interface derivation never turns a diagnostic into a crash).
[[nodiscard]] AlVal xa_tr_cons_meta(auto m, auto acc) {
  if (al_is_null(m)) {
    return acc;
  } else {
    return al_cons(m, acc);
  }
}

/// Exposes a unit's own trait and impl metadata for cross-unit seeding, nil for the common unit that declares
/// neither. `xa-xao-iface` emits each record as an XIF1 `M` line.
[[nodiscard]] AlVal xa_tr_metas(auto forms) {
  if (al_is_null(xa_tr_decl_p(forms))) {
    return nullptr;
  } else {
    return xa_tr_metas_loop(
      forms,
      xa_tr_collect_traits(
        forms,
        xa_avl_put(" ?iface", true, xa_tr_alias_env(forms, nullptr))
      ),
      nullptr
    );
  }
}

/// Cheap gate: does the unit declare any `trait` or `impl` of its own?
[[nodiscard]] AlVal xa_tr_decl_p(auto forms) {
  if (al_is_null(forms)) {
    return nullptr;
  } else if (al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_truthy(xa_str_in(al_string_downcase(al_str(al_head(al_head(forms)))), "trait", "impl"))) {
    return true;
  } else {
    return xa_tr_decl_p(al_tail(forms));
  }
}

/// Rebuilds the trait table of a sibling unit from its `__xa_trait_meta` records, the supertraits of its
/// optional sixth slot included, so a supertrait obligation a sibling unit declared is enforced on an impl
/// written here exactly as on one written beside the declaration.
[[nodiscard]] AlVal xa_tr_seed_trait(auto f, auto ctx) {
  const auto tlow = al_nth(int64_t{1}, f);
  const auto recs = xa_tr_seed_methods(al_nth(int64_t{4}, f), al_nth(int64_t{3}, f), nullptr);
  const auto sup = xa_tr_seed_supers(xa_nth_safe(int64_t{5}, f), nullptr);
  const auto ctx1 = xa_avl_put(
    al_cat("t:", tlow),
    al_list(al_nth(int64_t{2}, f), al_nth(int64_t{3}, f), recs, sup),
    ctx
  );
  return xa_tr_add_methods(recs, tlow, ctx1);
}

/// Lowercases the supertrait names of a seeded trait record; the trait table holds every trait name lowercased.
[[nodiscard]] AlVal xa_tr_seed_supers(auto ss, auto acc) {
  if (al_is_null(al_is_pair(ss))) {
    return al_reverse(acc);
  } else if (al_is_str(al_head(ss))) {
    return xa_tr_seed_supers(al_tail(ss), al_cons(al_string_downcase(al_head(ss)), acc));
  } else {
    return xa_tr_seed_supers(al_tail(ss), acc);
  }
}

/// Rebuilds the method records of a seeded trait, recomputing each dispatch index and keeping the contracts its
/// optional fifth slot carries.
[[nodiscard]] AlVal xa_tr_seed_methods(auto ms, auto tp, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    const auto m = al_head(ms);
    const auto ps = xa_tr_seed_params(al_nth(int64_t{1}, m), nullptr);
    return xa_tr_seed_methods(
      al_tail(ms),
      tp,
      al_cons(al_list(
        al_string_downcase(al_nth(int64_t{0}, m)),
        al_nth(int64_t{0}, m),
        ps,
        al_nth(int64_t{2}, m),
        al_nth(int64_t{3}, m),
        xa_tr_disp_idx(ps, tp, int64_t{0}),
        xa_nth_safe(int64_t{4}, m)
      ), acc)
    );
  }
}

/// Registers one seeded `__xa_impl_meta` record so its methods dispatch like a local impl. Seeded impls always name a
/// plain type, so the mangled component is that name's own z-encoding; a 5-slot blanket-impl coherence record names a constructor, not a type, and seeds nothing (the linker alone enforces it).
[[nodiscard]] AlVal xa_tr_seed_impl(auto f, auto ctx) {
  const auto trhit = xa_avl_get(al_cat("t:", al_nth(int64_t{1}, f)), ctx);
  if (al_is_null(trhit) || al_equal(xa_list_len(f), int64_t{5})) {
    return ctx;
  } else {
    return xa_trmp_seed_note_old(
      f,
      al_tail(trhit),
      xa_tr_reg_impl_methods(
        al_nth(int64_t{2}, al_tail(trhit)),
        al_nth(int64_t{1}, f),
        al_nth(int64_t{2}, f),
        xa_tr_zenc(al_nth(int64_t{2}, f)),
        xa_avl_put(
          al_cat("i:", xa_tr_k2(al_nth(int64_t{1}, f), al_nth(int64_t{2}, f))),
          al_nth(int64_t{2}, f),
          ctx
        )
      )
    );
  }
}

/// Tests whether a metadata slot holds a non-empty string, the shape every name slot of a trait or impl record
/// must take before it may seed this unit's trait table.
[[nodiscard]] AlVal xa_tr_meta_str_p(auto x) {
  return (al_is_str(x) && (al_len(x) > int64_t{0}));
}

/// Validates the `(("<param>" <type>) ...)` parameter list of one seeded trait method.
[[nodiscard]] AlVal xa_tr_valid_params_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else if (al_is_pair(al_head(ps)) &&
    al_truthy(xa_proper_list_p(al_head(ps))) &&
    al_equal(xa_list_len(al_head(ps)), int64_t{2}) &&
    al_truthy(xa_tr_meta_str_p(al_head(al_head(ps))))) {
    return xa_tr_valid_params_p(al_tail(ps));
  } else {
    return nullptr;
  }
}

/// Validates the effect clause of one seeded trait method: a list of lowercase effect names.
[[nodiscard]] AlVal xa_tr_valid_effs_p(auto es) {
  if (al_is_null(es)) {
    return true;
  } else if (al_is_null(al_is_pair(es))) {
    return nullptr;
  } else if (al_truthy(xa_tr_meta_str_p(al_head(es)))) {
    return xa_tr_valid_effs_p(al_tail(es));
  } else {
    return nullptr;
  }
}

/// Validates the optional contract slot of a seeded trait method: a non-empty proper list of `requires` / `ensures`
/// / `decreases` clauses, each a proper list with at least one predicate.
[[nodiscard]] AlVal xa_tr_valid_ctrs_p(auto cs) {
  if (al_is_null(cs)) {
    return true;
  } else if (al_is_null(al_is_pair(cs))) {
    return nullptr;
  } else if (al_is_pair(al_head(cs)) &&
    al_truthy(xa_proper_list_p(al_head(cs))) &&
    al_is_sym(al_head(al_head(cs))) &&
    al_is_pair(al_tail(al_head(cs))) &&
    al_truthy(xa_str_in(
      al_string_downcase(al_str(al_head(al_head(cs)))),
      "requires",
      "ensures",
      "decreases"
    ))) {
    return xa_tr_valid_ctrs_p(al_tail(cs));
  } else {
    return nullptr;
  }
}

/// Validates the optional supertrait slot of a seeded `__xa_trait_meta` record: a proper list of non-empty
/// trait names. It mirrors `xal-xif-trait-supers-p` in `tools/xa_xao_linker.aln` exactly, so both ends of the
/// XIF1 interface accept the same records.
[[nodiscard]] AlVal xa_tr_valid_supers_p(auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_is_null(al_is_pair(ss))) {
    return nullptr;
  } else if (al_truthy(xa_tr_meta_str_p(al_head(ss)))) {
    return xa_tr_valid_supers_p(al_tail(ss));
  } else {
    return nullptr;
  }
}

/// Validates the method list of a seeded `__xa_trait_meta` record (four slots, or five with contracts).
[[nodiscard]] AlVal xa_tr_valid_methods_p(auto ms) {
  if (al_is_null(ms)) {
    return true;
  } else if (al_is_null(al_is_pair(ms))) {
    return nullptr;
  } else if (al_is_pair(al_head(ms)) &&
    al_truthy(xa_proper_list_p(al_head(ms))) &&
    (al_equal(xa_list_len(al_head(ms)), int64_t{4}) ||
      (al_equal(xa_list_len(al_head(ms)), int64_t{5}) &&
        al_is_pair(al_nth(int64_t{4}, al_head(ms))) &&
        al_truthy(xa_tr_valid_ctrs_p(al_nth(int64_t{4}, al_head(ms)))))) &&
    al_truthy(xa_tr_meta_str_p(al_nth(int64_t{0}, al_head(ms)))) &&
    al_truthy(xa_tr_valid_params_p(al_nth(int64_t{1}, al_head(ms)))) &&
    (!(al_is_null(al_nth(int64_t{2}, al_head(ms))))) &&
    al_truthy(xa_tr_valid_effs_p(al_nth(int64_t{3}, al_head(ms))))) {
    return xa_tr_valid_methods_p(al_tail(ms));
  } else {
    return nullptr;
  }
}

/// Validates the `(("<method>" "<mangled>") ...)` list of a seeded `__xa_impl_meta` record.
[[nodiscard]] AlVal xa_tr_valid_impl_methods_p(auto ms) {
  if (al_is_null(ms)) {
    return true;
  } else if (al_is_null(al_is_pair(ms))) {
    return nullptr;
  } else if (al_is_pair(al_head(ms)) &&
    al_truthy(xa_proper_list_p(al_head(ms))) &&
    al_equal(xa_list_len(al_head(ms)), int64_t{2}) &&
    al_truthy(xa_tr_meta_str_p(al_nth(int64_t{0}, al_head(ms)))) &&
    al_truthy(xa_tr_meta_str_p(al_nth(int64_t{1}, al_head(ms))))) {
    return xa_tr_valid_impl_methods_p(al_tail(ms));
  } else {
    return nullptr;
  }
}

/// Tests whether a sibling unit's interface record is a well-formed trait or impl record; `xa-xao-chk-ifitems`
/// fails closed on anything else, so `xa-tr-seed-ctx` only ever walks shapes it can trust. The checks mirror
/// `xal-xif-valid-meta-p` in `tools/xa_xao_linker.aln` exactly, so both ends accept the same records.
[[nodiscard]] AlVal xa_tr_valid_meta_p(auto m) {
  const auto h = al_string_downcase(al_str(al_head(m)));
  if (al_truthy(xa_str_in(h, "__xa_trait_meta2", "__xa_impl_meta2", "__xa_xif_feat"))) {
    return xa_trmp_valid_meta_p(m);
  } else if (al_equal(h, "__xa_trait_meta")) {
    return al_and(
      xa_proper_list_p(m),
      [&]() -> AlVal {
        return al_and(
          (xa_list_len(m) >= int64_t{5}),
          [&]() -> AlVal {
            return al_and(
              (xa_list_len(m) <= int64_t{6}),
              [&]() -> AlVal {
                return al_and(
                  xa_tr_meta_str_p(al_nth(int64_t{1}, m)),
                  [&]() -> AlVal {
                    return al_and(
                      xa_tr_meta_str_p(al_nth(int64_t{2}, m)),
                      [&]() -> AlVal {
                        return al_and(
                          xa_tr_meta_str_p(al_nth(int64_t{3}, m)),
                          [&]() -> AlVal {
                            return al_and(
                              al_is_pair(al_nth(int64_t{4}, m)),
                              [&]() -> AlVal {
                                return al_and(
                                  xa_proper_list_p(al_nth(int64_t{4}, m)),
                                  [&]() -> AlVal {
                                    return al_and(
                                      xa_tr_valid_methods_p(al_nth(int64_t{4}, m)),
                                      [&]() -> AlVal {
                                        return al_or(
                                          al_equal(xa_list_len(m), int64_t{5}),
                                          [&]() -> AlVal {
                                            return al_and(
                                              xa_proper_list_p(al_nth(int64_t{5}, m)),
                                              [&]() -> AlVal {
                                                return xa_tr_valid_supers_p(al_nth(int64_t{5}, m));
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
  } else if (al_equal(h, "__xa_impl_meta")) {
    return al_and(
      xa_proper_list_p(m),
      [&]() -> AlVal {
        return al_and(
          (xa_list_len(m) >= int64_t{4}),
          [&]() -> AlVal {
            return al_and(
              (xa_list_len(m) <= int64_t{5}),
              [&]() -> AlVal {
                return al_and(
                  xa_tr_meta_str_p(al_nth(int64_t{1}, m)),
                  [&]() -> AlVal {
                    return al_and(
                      xa_tr_meta_str_p(al_nth(int64_t{2}, m)),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_pair(al_nth(int64_t{3}, m)),
                          [&]() -> AlVal {
                            return al_and(
                              xa_proper_list_p(al_nth(int64_t{3}, m)),
                              [&]() -> AlVal {
                                return al_and(
                                  xa_tr_valid_impl_methods_p(al_nth(int64_t{3}, m)),
                                  [&]() -> AlVal {
                                    return al_or(
                                      al_equal(xa_list_len(m), int64_t{4}),
                                      [&]() -> AlVal {
                                        return xa_tr_valid_impl_cons_p(al_nth(int64_t{4}, m));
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
  } else {
    return nullptr;
  }
}

/// Seeds the trait table from a sibling unit's interface metadata before Pass A validates this unit, stashing the
/// interface forms themselves so `xa-tr-alias-env` can read the type aliases they export.
[[nodiscard]] AlVal xa_tr_seed_ctx(auto forms, auto ctx) {
  return xa_tr_seed_loop(
    xa_trmp_impls_last(forms, nullptr, nullptr),
    xa_avl_put(" ?ifm", forms, ctx)
  );
}

/// Records the variant constructors of a sibling ADT (`(("<variant>" tag (field ...) ...) ...)` of its
/// `__xa_data_meta`) so a constructor call there infers the data type, as for a local `data` declaration.
[[nodiscard]] AlVal xa_tr_seed_variants(auto vs, auto tlow, auto ctx) {
  if (al_is_null(al_is_pair(vs))) {
    return ctx;
  } else if (al_is_pair(al_head(vs)) && al_is_str(al_head(al_head(vs)))) {
    return xa_tr_seed_variants(
      al_tail(vs),
      tlow,
      xa_avl_put(al_cat("var:", al_string_downcase(al_head(al_head(vs)))), tlow, ctx)
    );
  } else {
    return xa_tr_seed_variants(al_tail(vs), tlow, ctx);
  }
}

/// Seeds the trait table with every trait and impl the sibling interface exports, and with the struct and ADT types
/// its `__xa_struct_meta` / `__xa_data_meta` records declare, so this unit may implement a trait for a sibling's type.
[[nodiscard]] AlVal xa_tr_seed_loop(auto forms, auto ctx) {
  if (al_is_null(forms)) {
    return ctx;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "__xa_trait_meta")) {
        return xa_tr_seed_loop(al_tail(forms), xa_tr_seed_trait(f, ctx));
      } else if (al_equal(hn, "__xa_impl_meta")) {
        return xa_tr_seed_loop(al_tail(forms), xa_tr_seed_impl(f, ctx));
      } else if (al_equal(hn, "__xa_trait_meta2")) {
        return xa_tr_seed_loop(al_tail(forms), xa_trmp_seed_trait2(f, ctx));
      } else if (al_equal(hn, "__xa_impl_meta2")) {
        return xa_tr_seed_loop(al_tail(forms), xa_trmp_seed_impl2(f, ctx));
      } else if (al_truthy(xa_trxu_tdef_head_p(hn))) {
        return xa_tr_seed_loop(al_tail(forms), xa_trxu_seed_tdef(f, ctx));
      } else if (al_equal(hn, "__xa_struct_meta") && al_is_str(al_nth(int64_t{1}, f))) {
        const auto low = al_string_downcase(al_nth(int64_t{1}, f));
        return xa_tr_seed_loop(
          al_tail(forms),
          xa_avl_put(al_cat("mk:make-", low), low, xa_avl_put(al_cat("ty:", low), low, ctx))
        );
      } else if (al_equal(hn, "__xa_data_meta") && al_is_str(al_nth(int64_t{1}, f))) {
        const auto low = al_string_downcase(al_nth(int64_t{1}, f));
        return xa_tr_seed_loop(
          al_tail(forms),
          xa_trxu_seed_vfields(
            f,
            low,
            xa_tr_seed_variants(
              al_if(al_is_pair(al_tail(al_tail(al_tail(f)))), [&]() { return al_nth(int64_t{3}, f); }, [&]() { return nullptr; }),
              low,
              xa_avl_put(al_cat("ty:", low), low, xa_tr_collect_dmeta(f, ctx))
            )
          )
        );
      } else {
        return xa_tr_seed_loop(al_tail(forms), ctx);
      }
    } else {
      return xa_tr_seed_loop(al_tail(forms), ctx);
    }
  }
}

/// Unwraps a definition module flattening left inside a `__xa_mod_top` wrapper.
[[nodiscard]] AlVal xa_tgx_unwrap(auto f) {
  if (al_is_pair(f) &&
    al_equal(al_head(f), al_sym("__xa_mod_top")) &&
    al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f)))) {
    return al_nth(int64_t{2}, f);
  } else {
    return f;
  }
}

/// Lowercase name of a well-formed `def`/`def-`/`defun`/`defun-local` form, or nil for any other form.
[[nodiscard]] AlVal xa_tgx_def_name(auto f) {
  if (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f))) &&
    al_truthy(xa_str_in(al_string_downcase(al_str(al_head(f))), "def", "def-", "defun", "defun-local"))) {
    return xa_tr_def_name(f);
  } else {
    return nullptr;
  }
}

/// Maps every definition name of an expanded unit to its form (a later definition wins, as it does when compiled);
/// generated `__xat_` names (impl helpers, blanket templates) never cross a unit boundary this way.
[[nodiscard]] AlVal xa_tgx_def_table(auto forms, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return acc;
  } else {
    const auto f = xa_tgx_unwrap(al_head(forms));
    const auto nm = xa_tgx_def_name(f);
    return xa_tgx_def_table(
      al_tail(forms),
      al_if((al_is_null(nm) || al_truthy(xa_tr_reserved_name_p(nm))), [&]() { return acc; }, [&]() { return xa_avl_put(nm, f, acc); })
    );
  }
}

/// Tests whether a definition is public: a `def`/`defun` head the module privacy map does not mark private.
[[nodiscard]] AlVal xa_tgx_pub_p(auto f, auto nm, auto privmap) {
  return al_and(
    xa_str_in(al_string_downcase(al_str(al_head(f))), "def", "defun"),
    [&]() -> AlVal {
      return (al_is_null(privmap) || al_is_null(xa_mod_priv_hit(nm, privmap)));
    }
  );
}

/// Tests whether a definition is a trait-constrained generic template.
[[nodiscard]] AlVal xa_tgx_tmpl_p(auto f) {
  return xa_tr_cparam_hdr_p(al_nth(int64_t{1}, f));
}

/// Pushes every element of a (possibly dotted) list onto a walk stack, a non-nil dotted tail included.
[[nodiscard]] AlVal xa_tgx_push_elems(auto xs, auto stk) {
  if (al_is_pair(xs)) {
    return xa_tgx_push_elems(al_tail(xs), al_cons(al_head(xs), stk));
  } else if (al_is_null(xs)) {
    return stk;
  } else {
    return al_cons(xs, stk);
  }
}

/// Explicit-stack walk collecting the lowercase names of every symbol a form mentions outside quoted data.
[[nodiscard]] AlVal xa_tgx_syms(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x) && (!al_is_null(x))) {
      return xa_tgx_syms(rem, xa_avl_put(al_string_downcase(al_str(x)), true, acc));
    } else if (al_is_null(al_is_pair(x))) {
      return xa_tgx_syms(rem, acc);
    } else if (al_is_sym(al_head(x)) &&
      (!al_is_null(al_head(x))) &&
      al_equal(al_string_downcase(al_str(al_head(x))), "quote")) {
      return xa_tgx_syms(rem, acc);
    } else {
      return xa_tgx_syms(xa_tgx_push_elems(x, rem), acc);
    }
  }
}

/// Sorted lowercase names one definition's parameters, signature and body mention.
[[nodiscard]] AlVal xa_tgx_def_syms(auto f) {
  return xa_avl_keys_stk(al_list(xa_tgx_syms(al_list(al_tail(al_tail(f))), nullptr)), nullptr);
}

/// Sorts the names one template body mentions into templates still to visit and ordinary unit functions.
[[nodiscard]] AlVal xa_tgx_classify(auto ks, auto self, auto dtab, auto work, auto fs) {
  if (al_is_null(ks)) {
    return al_cons(work, fs);
  } else {
    const auto k = al_head(ks);
    const auto hit = al_if(al_equal(k, self), [&]() { return nullptr; }, [&]() { return xa_avl_get(k, dtab); });
    if (al_is_null(hit)) {
      return xa_tgx_classify(al_tail(ks), self, dtab, work, fs);
    } else if (al_truthy(xa_tgx_tmpl_p(al_tail(hit)))) {
      return xa_tgx_classify(al_tail(ks), self, dtab, al_cons(k, work), fs);
    } else {
      return xa_tgx_classify(al_tail(ks), self, dtab, work, xa_avl_put(k, true, fs));
    }
  }
}

/// Template closure of a worklist: `(templates . functions)`, the templates reachable through template bodies and
/// the ordinary unit functions those bodies name, both as AVL name sets.
[[nodiscard]] AlVal xa_tgx_closure(auto work, auto dtab, auto ts, auto fs) {
  if (al_is_null(work)) {
    return al_cons(ts, fs);
  } else {
    const auto nm = al_head(work);
    if (al_truthy(xa_sb_has_p(nm, ts))) {
      return xa_tgx_closure(al_tail(work), dtab, ts, fs);
    } else {
      const auto r = xa_tgx_classify(
        xa_tgx_def_syms(al_tail(xa_avl_get(nm, dtab))),
        nm,
        dtab,
        al_tail(work),
        fs
      );
      return xa_tgx_closure(al_head(r), dtab, xa_avl_put(nm, true, ts), al_tail(r));
    }
  }
}

/// Tests whether an ordinary function a template calls can be linked from a sibling unit: a private one only when
/// module-qualified, and never a variadic or effect-polymorphic definition whose calling convention an untyped
/// extern call cannot reproduce (its `&rest` packing and effect instantiation live in the defining unit).
[[nodiscard]] AlVal xa_tgx_linkable_p(auto nm, auto f, auto privmap) {
  const auto hdr = al_nth(int64_t{1}, f);
  const auto ps = al_nth(int64_t{2}, f);
  return al_and(
    xa_proper_list_p(ps),
    [&]() -> AlVal {
      return al_and(
        (xa_rest_marker_idx(ps, int64_t{0}) < int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            (al_is_null(al_is_pair(hdr)) || al_is_null(xa_xif_hdr_has_effvar_p(al_tail(hdr)))),
            [&]() -> AlVal {
              return al_or(
                xa_tgx_pub_p(f, nm, privmap),
                [&]() -> AlVal {
                  return (al_string_find(nm, "/", int64_t{0}) > int64_t{0});
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Tests every function of a closure with `xa-tgx-linkable-p`.
[[nodiscard]] AlVal xa_tgx_all_linkable_p(auto ks, auto dtab, auto privmap) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_truthy(xa_tgx_linkable_p(al_head(ks), al_tail(xa_avl_get(al_head(ks), dtab)), privmap))) {
    return xa_tgx_all_linkable_p(al_tail(ks), dtab, privmap);
  } else {
    return nullptr;
  }
}

/// Adds every name of a list to an AVL set.
[[nodiscard]] AlVal xa_tgx_union(auto ks, auto set) {
  if (al_is_null(ks)) {
    return set;
  } else {
    return xa_tgx_union(al_tail(ks), xa_avl_put(al_head(ks), true, set));
  }
}

/// Names of the public constrained generics of a unit, the roots of everything it publishes.
[[nodiscard]] AlVal xa_tgx_pub_roots(auto ks, auto dtab, auto privmap, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto f = al_tail(xa_avl_get(al_head(ks), dtab));
    return xa_tgx_pub_roots(
      al_tail(ks),
      dtab,
      privmap,
      al_if((al_truthy(xa_tgx_tmpl_p(f)) && al_truthy(xa_tgx_pub_p(f, al_head(ks), privmap))), [&]() { return al_cons(al_head(ks), acc); }, [&]() { return acc; })
    );
  }
}

/// Unions the closures of the roots whose closure is entirely linkable: `(templates functions refused)`, where
/// `refused` pairs every other root with the first function of its closure a sibling unit cannot link.
[[nodiscard]] AlVal xa_tgx_plan_roots(auto roots, auto dtab, auto privmap, auto ts, auto fs, auto bad) {
  if (al_is_null(roots)) {
    return al_list(ts, fs, al_reverse(bad));
  } else {
    const auto c = xa_tgx_closure(al_list(al_head(roots)), dtab, nullptr, nullptr);
    const auto fks = xa_avl_keys_stk(al_list(al_tail(c)), nullptr);
    const auto nk = xa_tgx_first_unlinkable(fks, dtab, privmap);
    return xa_tgx_plan_roots(
      al_tail(roots),
      dtab,
      privmap,
      al_if(al_is_null(nk), [&]() { return xa_tgx_union(xa_avl_keys_stk(al_list(al_head(c)), nullptr), ts); }, [&]() { return ts; }),
      al_if(al_is_null(nk), [&]() { return xa_tgx_union(fks, fs); }, [&]() { return fs; }),
      al_if(al_is_null(nk), [&]() { return bad; }, [&]() { return al_cons(al_cons(al_head(roots), nk), bad); })
    );
  }
}

/// First function of a closure that fails `xa-tgx-linkable-p`, or nil when all of them link.
[[nodiscard]] AlVal xa_tgx_first_unlinkable(auto ks, auto dtab, auto privmap) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_truthy(xa_tgx_linkable_p(al_head(ks), al_tail(xa_avl_get(al_head(ks), dtab)), privmap))) {
    return xa_tgx_first_unlinkable(al_tail(ks), dtab, privmap);
  } else {
    return al_head(ks);
  }
}

/// `(__xa_tgen_none "<name>" "<reason>")` records for the public constrained generics a unit cannot publish, so a
/// sibling that calls one gets this diagnostic at compile time instead of an unresolved symbol at link time.
[[nodiscard]] AlVal xa_tgx_none_records(auto bad, auto acc) {
  if (al_is_null(bad)) {
    return al_reverse(acc);
  } else {
    return xa_tgx_none_records(
      al_tail(bad),
      al_cons(al_list(
        al_sym("__xa_tgen_none"),
        al_head(al_head(bad)),
        al_cat("it calls ", al_cat(al_tail(al_head(bad)), ", which no sibling unit can link (a private top-level helper, or a variadic or effect-polymorphic one)"))
      ), acc)
    );
  }
}

/// Link-list entry `("<fn>" <arity> <umask> <cmask> <pub> <stub>)` of one ordinary function a published template
/// calls: the arity, unique-parameter mask and declared capability mask its compiled export carries, and its
/// body-less signature stub (parameters, return type and capability spec), from which a caller's Pass B infers the
/// types the call returns and its compile records the unique, typed and effectful signature, exactly as a sibling's
/// `S` line would (`xa-tgx-ext-items`).
[[nodiscard]] AlVal xa_tgx_link_entry(auto nm, auto f, auto privmap) {
  const auto ps = al_nth(int64_t{2}, f);
  const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
  const auto caps = al_if(al_truthy(al_nth(int64_t{2}, sig)), [&]() { return al_head(al_head(xa_parse_fn_cap_spec_in(al_nth(int64_t{3}, sig), nullptr))); }, [&]() { return nullptr; });
  const auto sp = xa_xif_strip_params(ps, nullptr);
  const auto ctail = al_if(al_truthy(al_nth(int64_t{2}, sig)), [&]() { return al_list(al_nth(int64_t{3}, sig), nullptr); }, [&]() { return al_list(nullptr); });
  const auto stub = al_cons(al_sym("defun"), al_cons(al_nth(int64_t{1}, f), al_cons(sp, al_if(al_truthy(al_nth(int64_t{0}, sig)), [&]() { return al_cons(al_sym("->"), al_cons(al_nth(int64_t{1}, sig), ctail)); }, [&]() { return ctail; }))));
  return al_list(
    nm,
    xa_xif_param_count(ps, int64_t{0}),
    xa_xao_pu_mask(
      al_head(xa_parse_param_uniques(ps, nullptr, nullptr)),
      int64_t{0},
      int64_t{0}
    ),
    xa_caps_to_mask(caps),
    al_if(al_truthy(xa_tgx_pub_p(f, nm, privmap)), [&]() { return true; }, [&]() { return nullptr; }),
    stub
  );
}

/// Link list of one template: an entry for every ordinary unit function its body names.
[[nodiscard]] AlVal xa_tgx_links(auto ks, auto self, auto dtab, auto privmap, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto hit = al_if(al_equal(al_head(ks), self), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_head(ks), dtab); });
    return xa_tgx_links(
      al_tail(ks),
      self,
      dtab,
      privmap,
      al_if((al_is_null(hit) || al_truthy(xa_tgx_tmpl_p(al_tail(hit)))), [&]() { return acc; }, [&]() { return al_cons(xa_tgx_link_entry(al_head(ks), al_tail(hit), privmap), acc); })
    );
  }
}

/// Builds the `__xa_tgen_meta` records of a set of template names.
[[nodiscard]] AlVal xa_tgx_records(auto ks, auto dtab, auto privmap, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto f = al_tail(xa_avl_get(al_head(ks), dtab));
    return xa_tgx_records(
      al_tail(ks),
      dtab,
      privmap,
      al_cons(al_list(
        al_sym("__xa_tgen_meta"),
        al_head(ks),
        al_if(al_truthy(xa_tgx_pub_p(f, al_head(ks), privmap)), [&]() { return true; }, [&]() { return nullptr; }),
        f,
        xa_tgx_links(xa_tgx_def_syms(f), al_head(ks), dtab, privmap, nullptr),
        xa_tgx_frees(f, dtab)
      ), acc)
    );
  }
}

/// Free references of a template outside its own unit's definitions, sorted and lowercased: the stdlib, builtin
/// and sibling-unit names its instances call in the caller's scope. The linker turns exactly these (with the link
/// list) into the caller's candidate references, and the caller refuses to define any of them, so every instance of
/// one specialization resolves them to the same symbols whichever unit emits it.
[[nodiscard]] AlVal xa_tgx_frees(auto f, auto dtab) {
  const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
  const auto bnd = xa_sym_set_add_list(xa_pure_param_names(al_nth(int64_t{2}, f), nullptr), nullptr);
  const auto fv = xa_free_vars_loop(
    xa_push_exprs_with(bnd, nullptr, al_nth(int64_t{4}, sig)),
    nullptr,
    nullptr,
    nullptr
  );
  return xa_tgx_frees_keep(
    xa_avl_keys_stk(al_list(xa_tgx_lower_set(al_tail(fv), nullptr)), nullptr),
    dtab,
    nullptr
  );
}

/// Lowercases a list of names into an AVL set.
[[nodiscard]] AlVal xa_tgx_lower_set(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_tgx_lower_set(
      al_tail(xs),
      xa_avl_put(al_string_downcase(al_str(al_head(xs))), true, acc)
    );
  }
}

/// Keeps the free names that are not definitions of the template's own unit (templates and linked functions
/// travel by their own records), nor the reserved `__xat_` names Pass B generates.
[[nodiscard]] AlVal xa_tgx_frees_keep(auto ks, auto dtab, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else if ((!(al_is_null(xa_avl_get(al_head(ks), dtab)))) ||
    al_truthy(xa_tr_reserved_name_p(al_head(ks))) ||
    al_equal(al_head(ks), "")) {
    return xa_tgx_frees_keep(al_tail(ks), dtab, acc);
  } else {
    return xa_tgx_frees_keep(al_tail(ks), dtab, al_cons(al_head(ks), acc));
  }
}

/// The private functions of a set, which the defining unit must compile as linkable symbols.
[[nodiscard]] AlVal xa_tgx_private_fns(auto ks, auto dtab, auto privmap, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    return xa_tgx_private_fns(
      al_tail(ks),
      dtab,
      privmap,
      al_if(al_truthy(xa_tgx_pub_p(al_tail(xa_avl_get(al_head(ks), dtab)), al_head(ks), privmap)), [&]() { return acc; }, [&]() { return al_cons(al_head(ks), acc); })
    );
  }
}

/// Plans a unit's cross-unit templates from its forms before Pass B: `(records linked private)`, the published
/// records, every unit function they call and the private ones among those. Interface derivation and the unit's
/// own compile both call it on the same expansion, so the interface promises exactly the symbols the object defines.
/// `ctx` is the unit's Pass A trait table, from which the Wave-T18E parameterized impls and default methods are
/// planned too (`xa-trxu-plan-xu`).
[[nodiscard]] AlVal xa_tgx_plan(auto forms, auto privmap, auto ctx) {
  const auto dtab = xa_tgx_def_table(forms, nullptr);
  const auto roots = xa_tgx_pub_roots(xa_avl_keys_stk(al_list(dtab), nullptr), dtab, privmap, nullptr);
  const auto pr = xa_tgx_plan_roots(roots, dtab, privmap, nullptr, nullptr, nullptr);
  const auto xu = xa_trxu_plan_xu(
    forms,
    dtab,
    privmap,
    ctx,
    al_nth(int64_t{0}, pr),
    al_nth(int64_t{1}, pr)
  );
  if (al_is_null(roots) && al_is_null(al_nth(int64_t{0}, xu))) {
    return al_list(nullptr, nullptr, nullptr);
  } else {
    const auto fks = xa_avl_keys_stk(al_list(al_nth(int64_t{2}, xu)), nullptr);
    return al_list(
      xa_append_fast(
        xa_tgx_records(
          xa_avl_keys_stk(al_list(al_nth(int64_t{1}, xu)), nullptr),
          dtab,
          privmap,
          nullptr
        ),
        xa_append_fast(
          xa_tgx_none_records(al_nth(int64_t{2}, pr), nullptr),
          al_nth(int64_t{0}, xu)
        )
      ),
      fks,
      xa_tgx_private_fns(fks, dtab, privmap, nullptr)
    );
  }
}

/// Cheap gate: does a unit's source (a `module` body included) define any public constrained generic?
[[nodiscard]] AlVal xa_tgx_maybe_p(auto forms) {
  if (al_is_null(al_is_pair(forms))) {
    return nullptr;
  } else if (al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    al_is_pair(al_tail(al_head(forms)))) {
    const auto hn = al_string_downcase(al_str(al_head(al_head(forms))));
    if (al_truthy(xa_str_in(hn, "def", "defun")) &&
      al_truthy(xa_tr_cparam_hdr_p(al_nth(int64_t{1}, al_head(forms))))) {
      return true;
    } else if (al_truthy(xa_trxu_maybe_form_p(hn, al_head(forms)))) {
      return true;
    } else if (al_equal(hn, "module") && al_truthy(xa_proper_list_p(al_head(forms)))) {
      return xa_tgx_maybe_p(xa_append_fast(al_tail(al_tail(al_head(forms))), al_tail(forms)));
    } else {
      return xa_tgx_maybe_p(al_tail(forms));
    }
  } else {
    return xa_tgx_maybe_p(al_tail(forms));
  }
}

/// Whole-program (sibling-free) expansion entry of a unit compile: `(forms . linked)` as
/// `xa-expand-macros-seeded-x` returns it.
[[nodiscard]] AlVal xa_tgx_expand_plain(auto forms, auto privmap, auto plan_p) {
  if (al_is_null(xa_mac_top_needs_p(forms)) && al_is_null(xa_tr_needs_p(forms))) {
    return al_cons(forms, nullptr);
  } else if (al_is_null(plan_p) || al_is_null(xa_tgx_maybe_p(forms))) {
    return al_cons(xa_expand_macros_body(forms, int64_t{0}), nullptr);
  } else {
    const auto pre = xa_expand_macros_pre_b(forms, int64_t{0});
    return al_cons(xa_expand_macros_post_b(pre, int64_t{0}), al_if(al_is_null(al_nth(int64_t{1}, pre)), [&]() { return nullptr; }, [&]() { return al_tail(xa_tgx_plan(al_nth(int64_t{0}, pre), privmap, al_tail(al_nth(int64_t{1}, pre)))); }));
  }
}

/// Expanded forms of a unit before Pass B for interface derivation, through the same front end its compile runs
/// (`xa-expand-program-if`, module flattening, seeded or whole-program expansion), paired with its Pass A trait
/// table as `(forms . ctx)`, or nil when it uses no traits.
// effects: !jit
[[nodiscard]] AlVal xa_tgx_iface_pre_b(auto forms0, auto ifm, auto pins) {
  const auto mf0 = xa_expand_program_if(forms0, ifm);
  const auto mf = al_if(al_truthy(xa_mod_has_forms_p(mf0)), [&]() { return xa_expand_modules_if(mf0, ifm); }, [&]() { return mf0; });
  const auto ifa = xa_append_fast(ifm, pins);
  if (al_is_null(xa_mac_top_needs_p(mf)) && al_is_null(xa_tr_needs_p(mf))) {
    return nullptr;
  } else if (al_is_null(ifa)) {
    const auto pre = xa_expand_macros_pre_b(mf, int64_t{0});
    if (al_is_null(al_nth(int64_t{1}, pre))) {
      return nullptr;
    } else {
      return al_cons(al_nth(int64_t{0}, pre), al_tail(al_nth(int64_t{1}, pre)));
    }
  } else {
    const auto pre = xa_expand_seeded_pre_b(mf, ifa, nullptr);
    if (al_is_null(al_tail(pre))) {
      return nullptr;
    } else {
      return al_cons(al_head(pre), al_tail(al_tail(pre)));
    }
  }
}

/// The `__xa_tgen_meta` records a unit publishes. Without sibling metas (interface phase 1, `partial`) a unit whose
/// templates need sibling declarations cannot expand yet: the attempt is trapped, and the unit publishes the
/// `(__xa_tgen_retry)` marker instead, which makes the linker re-derive its interface with sibling metas (phase 2),
/// where any failure is the real diagnostic its own compile would report.
// effects: (!jit !try)
[[nodiscard]] AlVal xa_tgx_iface_records(auto forms0, auto ifm, auto pins, auto privmap, auto partial) {
  if (al_is_null(xa_tgx_maybe_p(forms0))) {
    return nullptr;
  } else if (al_truthy(partial)) {
    const auto r = al_try([=]() -> AlVal {
      return xa_tgx_iface_records_core(forms0, ifm, pins, privmap);
    });
    if (al_equal(al_at_c<0>(r), al_sym("ok"))) {
      return al_at_c<1>(r);
    } else {
      return al_list(al_list(al_sym("__xa_tgen_retry")));
    }
  } else {
    return xa_tgx_iface_records_core(forms0, ifm, pins, privmap);
  }
}

/// Untrapped body of `xa-tgx-iface-records`.
// effects: !jit
[[nodiscard]] AlVal xa_tgx_iface_records_core(auto forms0, auto ifm, auto pins, auto privmap) {
  const auto pre = xa_tgx_iface_pre_b(forms0, ifm, pins);
  if (al_is_null(pre)) {
    return nullptr;
  } else {
    return al_head(xa_tgx_plan(al_head(pre), privmap, al_tail(pre)));
  }
}

/// Lowercase names of the published templates of a record list, the extra `T` triggers of their unit.
[[nodiscard]] AlVal xa_tgx_trigger_names(auto recs, auto acc) {
  if (al_is_null(recs)) {
    return acc;
  } else if (al_truthy(xa_str_in(
      al_string_downcase(al_str(al_head(al_head(recs)))),
      "__xa_tgen_meta",
      "__xa_tgen_none"
    )) &&
    al_is_str(al_nth(int64_t{1}, al_head(recs)))) {
    return xa_tgx_trigger_names(al_tail(recs), al_cons(al_nth(int64_t{1}, al_head(recs)), acc));
  } else {
    return xa_tgx_trigger_names(al_tail(recs), acc);
  }
}

/// The `__xa_tgen_meta` records of a list of interface items, the template imports of a unit compile.
[[nodiscard]] AlVal xa_tgx_pick_items(auto items, auto acc) {
  if (al_is_null(items)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(items);
    const auto m = al_if((al_truthy(xa_xif_item_kind_p(it, "xif-meta")) && al_is_pair(al_tail(it))), [&]() { return al_nth(int64_t{1}, it); }, [&]() { return nullptr; });
    return xa_tgx_pick_items(
      al_tail(items),
      al_if((al_truthy(xa_tgx_meta_p(m)) || al_truthy(xa_trxu_tdef_head_p(xa_trxu_head(m)))), [&]() { return al_cons(m, acc); }, [&]() { return acc; })
    );
  }
}

/// Tests whether a metadata form is a Wave-T14 record (`__xa_tgen_meta`, `__xa_tgen_none` or the
/// `__xa_tgen_retry` marker) or a Wave-T18E parameterized-impl record, case-insensitively: the records that reach
/// Pass B only, never the trait table seeding (`xa-xif-pick-item-metas`).
[[nodiscard]] AlVal xa_tgx_meta_p(auto m) {
  return al_and(
    al_is_pair(m),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(m)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(al_head(m))),
            [&]() -> AlVal {
              return al_or(
                xa_str_in(
                  al_string_downcase(al_str(al_head(m))),
                  "__xa_tgen_meta",
                  "__xa_tgen_none",
                  "__xa_tgen_retry"
                ),
                [&]() -> AlVal {
                  return xa_trxu_pimpl_head_p(al_string_downcase(al_str(al_head(m))));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Tests whether a Wave-T14 record is a refusal (`__xa_tgen_none`).
[[nodiscard]] AlVal xa_tgx_none_p(auto m) {
  return al_equal(al_string_downcase(al_str(al_head(m))), "__xa_tgen_none");
}

/// Splits Wave-T14 records into `(templates . refusals)`.
[[nodiscard]] AlVal xa_tgx_split_none(auto recs, auto ts, auto ns) {
  if (al_is_null(recs)) {
    return al_cons(al_reverse(ts), al_reverse(ns));
  } else if (al_truthy(xa_tgx_none_p(al_head(recs)))) {
    return xa_tgx_split_none(al_tail(recs), ts, al_cons(al_head(recs), ns));
  } else {
    return xa_tgx_split_none(al_tail(recs), al_cons(al_head(recs), ts), ns);
  }
}

/// Rejects this unit's call of a constrained generic its defining unit could not publish, with that unit's reason.
[[nodiscard]] AlVal xa_tgx_chk_none(auto ns, auto used) {
  if (al_is_null(ns)) {
    return true;
  } else if (al_truthy(xa_sb_has_p(al_nth(int64_t{1}, al_head(ns)), used))) {
    throw std::runtime_error(al_str(al_cat("Trait error: constrained generic ", al_cat(al_nth(int64_t{1}, al_head(ns)), al_cat(" of a separately compiled unit cannot be instantiated across units: ", al_nth(int64_t{2}, al_head(ns)))))));
  } else {
    return xa_tgx_chk_none(al_tail(ns), used);
  }
}

/// Validates a `(__xa_tgen_none "<name>" "<reason>")` record.
[[nodiscard]] AlVal xa_tgx_valid_none_p(auto m) {
  return al_and(
    al_is_pair(m),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(m),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_list_len(m), int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_head(m)),
                [&]() -> AlVal {
                  return al_and(
                    xa_tgx_none_p(m),
                    [&]() -> AlVal {
                      return al_and(
                        xa_tgx_valid_name_p(al_nth(int64_t{1}, m)),
                        [&]() -> AlVal {
                          return (al_is_str(al_nth(int64_t{2}, m)) && (al_len(al_nth(int64_t{2}, m)) > int64_t{0}));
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

/// Tests whether an imported template or linked function is private to its unit: its record says so, or it is
/// module-qualified and its module's `__xa_mod_meta` (when this unit sees it) does not export it, which wins over a
/// record claiming otherwise.
[[nodiscard]] AlVal xa_tgx_priv_p(auto nm, auto pub, auto mods) {
  return al_or(
    al_is_null(pub),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto m = xa_tr_name_mod(nm);
        if (al_is_null(m)) {
          return nullptr;
        } else {
          const auto hit = xa_avl_get(m, mods);
          return ((!al_is_null(hit)) &&
            al_is_null(xa_sb_has_p(al_tail(xa_split_mod_prefix(nm)), al_nth(int64_t{0}, al_tail(hit)))));
        }
      }();
    }
  );
}

/// Rejects an imported template or linked function name this unit defines itself: the unit's definition would stand
/// in for the one the template calls, capturing every instance (a public twin is a duplicate definition anyway).
[[nodiscard]] AlVal xa_tgx_chk_capture(auto nm, auto own) {
  if (al_truthy(xa_sb_has_p(nm, own))) {
    throw std::runtime_error(al_str(al_cat("Trait error: this unit defines ", al_cat(nm, ", which a constrained generic of a separately compiled unit calls; rename the local definition"))));
  } else {
    return true;
  }
}

/// Rejects every free reference of an imported template that this unit defines privately (`def-`, `defun-local`, a
/// private module member, a private stdlib override): the instance would call this unit's local definition instead
/// of the one every other instance of the same specialization calls. A public definition is the one global symbol of
/// that name in the manifest, so it is exactly what the reference means in every unit.
[[nodiscard]] AlVal xa_tgx_chk_capture_all(auto names, auto own) {
  if (al_is_null(al_is_pair(names))) {
    return true;
  } else {
    const auto hit = xa_avl_get(al_head(names), own);
    [[maybe_unused]] const auto _c = al_if((al_truthy(hit) && al_is_null(xa_tgx_pub_p(al_tail(hit), al_head(names), nullptr))), [&]() { return xa_tgx_chk_capture(al_head(names), own); }, [&]() { return true; });
    return xa_tgx_chk_capture_all(al_tail(names), own);
  }
}

/// Folds one template's link list into the private-name set, rejecting any linked name this unit redefines and any
/// entry that claims a module function public which its module does not export (`xa-trxu-chk-pub-link`).
[[nodiscard]] AlVal xa_tgx_link_privs(auto ls, auto own, auto mods, auto priv) {
  if (al_is_null(al_is_pair(ls))) {
    return priv;
  } else {
    const auto e = al_head(ls);
    [[maybe_unused]] const auto _cap = xa_tgx_chk_capture(al_nth(int64_t{0}, e), own);
    [[maybe_unused]] const auto _pub = xa_trxu_chk_pub_link(al_nth(int64_t{0}, e), al_nth(int64_t{4}, e), mods);
    return xa_tgx_link_privs(
      al_tail(ls),
      own,
      mods,
      al_if(al_truthy(xa_tgx_priv_p(al_nth(int64_t{0}, e), al_nth(int64_t{4}, e), mods)), [&]() { return xa_avl_put(al_nth(int64_t{0}, e), true, priv); }, [&]() { return priv; })
    );
  }
}

/// Prepends the signature stubs of one template's link list onto `acc`.
[[nodiscard]] AlVal xa_tgx_link_stubs(auto ls, auto acc) {
  if (al_is_null(al_is_pair(ls))) {
    return acc;
  } else {
    return xa_tgx_link_stubs(al_tail(ls), al_cons(al_nth(int64_t{5}, al_head(ls)), acc));
  }
}

/// Collects the imported template definitions with the signature stubs of the functions they link, and the private
/// names among them: `(defs . private-set)`.
[[nodiscard]] AlVal xa_tgx_imports(auto recs, auto own, auto mods, auto defs, auto priv) {
  if (al_is_null(recs)) {
    return al_cons(al_reverse(defs), priv);
  } else {
    const auto r = al_head(recs);
    const auto nm = al_nth(int64_t{1}, r);
    [[maybe_unused]] const auto _cap = xa_tgx_chk_capture(nm, own);
    [[maybe_unused]] const auto _fcap = xa_tgx_chk_capture_all(al_nth(int64_t{5}, r), own);
    const auto priv1 = al_if(al_truthy(xa_tgx_priv_p(nm, al_nth(int64_t{2}, r), mods)), [&]() { return xa_avl_put(nm, true, priv); }, [&]() { return priv; });
    return xa_tgx_imports(
      al_tail(recs),
      own,
      mods,
      xa_tgx_link_stubs(al_nth(int64_t{4}, r), al_cons(al_nth(int64_t{3}, r), defs)),
      xa_tgx_link_privs(al_nth(int64_t{4}, r), own, mods, priv1)
    );
  }
}

/// First name of a sorted list that a private set holds, or nil.
[[nodiscard]] AlVal xa_tgx_first_priv(auto ks, auto priv) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_truthy(xa_sb_has_p(al_head(ks), priv))) {
    return al_head(ks);
  } else {
    return xa_tgx_first_priv(al_tail(ks), priv);
  }
}

/// Templates imported from sibling units for Pass B (`xa-tr-pass-b-x`). This unit's own code (`forms`, before the
/// templates join it) may name neither a private template nor a private linked function, exactly as module privacy
/// forbids in a whole-program build, while the instances Pass B builds from a template keep its module-qualified
/// name and so belong to the template's own module.
[[nodiscard]] AlVal xa_tgx_inject(auto forms, auto ifm, auto tgen) {
  if (al_is_null(tgen)) {
    return nullptr;
  } else {
    const auto own = xa_tgx_def_table(forms, nullptr);
    const auto sp = xa_tgx_split_none(xa_trxu_norm_recs(tgen, nullptr), nullptr, nullptr);
    const auto used = xa_tgx_syms(al_list(forms), nullptr);
    [[maybe_unused]] const auto _none = xa_tgx_chk_none(al_tail(sp), used);
    const auto r = xa_tgx_imports(al_head(sp), own, xa_mod_ifm_mods(ifm, nullptr), nullptr, nullptr);
    const auto hit = al_if(al_is_null(al_tail(r)), [&]() { return nullptr; }, [&]() { return xa_tgx_first_priv(xa_avl_keys_stk(al_list(used), nullptr), al_tail(r)); });
    if (al_is_null(hit)) {
      return al_head(r);
    } else {
      throw std::runtime_error(al_str(al_cat("Module error: ", al_cat(hit, " is private to the separately compiled unit that defines it"))));
    }
  }
}

/// Rewrites the definitions of a unit's linked private functions to the public `defun` head, after privacy checks
/// and module-private localization ran, so the object defines them as linkable symbols with the ordinary calling
/// convention and guards (no closed-world assumption about their callers).
[[nodiscard]] AlVal xa_tgx_globalize(auto forms, auto names, auto acc) {
  if (al_is_null(names)) {
    return forms;
  } else if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    const auto nm = xa_tgx_def_name(f);
    return xa_tgx_globalize(
      al_tail(forms),
      names,
      al_cons(al_if((al_truthy(nm) && al_truthy(xa_sb_has_p(nm, names))), [&]() { return al_cons(al_sym("defun"), al_tail(f)); }, [&]() { return f; }), acc)
    );
  }
}

/// Records a unit's linked functions `(linked private)` in its globals: every one under `" ?tgx-keep"`, the roots tree
/// shaking keeps (`xa-shake-mod-opts`), and the private ones under `" ?tgx"`, which the name-addressable export table
/// leaves out (`xa-export-names-for`).
[[nodiscard]] AlVal xa_tgx_mark_mod(auto lk, auto mod) {
  if (al_is_null(al_head(lk))) {
    return mod;
  } else {
    return xa_cmod_upd(
      mod,
      al_sym(":globs"),
      xa_sb_put(
        " ?tgx-keep",
        al_head(lk),
        xa_sb_put(" ?tgx", al_nth(int64_t{1}, lk), xa_cmod_xcmglobs(mod))
      )
    );
  }
}

/// The linked private functions recorded by `xa-tgx-mark-mod` (left out of the export table), or nil.
[[nodiscard]] AlVal xa_tgx_marked(auto mod) {
  const auto globs = xa_cmod_xcmglobs(mod);
  if (al_is_null(globs)) {
    return nullptr;
  } else {
    return xa_sb_get_val(" ?tgx", globs);
  }
}

/// Every linked function recorded by `xa-tgx-mark-mod`, public ones included (tree-shaking roots), or nil.
[[nodiscard]] AlVal xa_tgx_keep(auto mod) {
  const auto globs = xa_cmod_xcmglobs(mod);
  if (al_is_null(globs)) {
    return nullptr;
  } else {
    return xa_sb_get_val(" ?tgx-keep", globs);
  }
}

/// Tests whether a value is an integer in `[lo, hi)` (fixnum bounds, so the value is a fixnum).
[[nodiscard]] AlVal xa_tgx_fx_in_p(auto x, auto lo, auto hi) {
  return (al_is_int(x) && al_is_null(al_is_f64(x)) && (x >= lo) && (x < hi));
}

/// Validates one generic header entry of a published template: a bare type or effect parameter, or a constrained
/// `(a Trait ...)` list of symbols.
[[nodiscard]] AlVal xa_tgx_valid_tp_p(auto x) {
  return al_or(
    (al_is_sym(x) && (!al_is_null(x))),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(x),
        [&]() -> AlVal {
          return al_and(
            xa_proper_list_p(x),
            [&]() -> AlVal {
              return al_and(al_is_pair(al_tail(x)), [&]() -> AlVal { return xa_tgx_all_syms_p(x); });
            }
          );
        }
      );
    }
  );
}

/// Tests whether a proper list holds only non-nil symbols.
[[nodiscard]] AlVal xa_tgx_all_syms_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs)))) {
    return xa_tgx_all_syms_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Tests every entry of a generic header tail with `xa-tgx-valid-tp-p`.
[[nodiscard]] AlVal xa_tgx_valid_tps_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && al_truthy(xa_trmp_kw_p(al_head(xs)))) {
    return xa_trmp_tgx_where_p(al_head(xs), al_tail(xs));
  } else if (al_is_pair(xs) && al_truthy(xa_tgx_valid_tp_p(al_head(xs)))) {
    return xa_tgx_valid_tps_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Validates a published name: a non-empty lowercase string outside the reserved `__xat_` namespace.
[[nodiscard]] AlVal xa_tgx_valid_name_p(auto nm) {
  return (al_is_str(nm) &&
    (al_len(nm) > int64_t{0}) &&
    al_equal(nm, al_string_downcase(nm)) &&
    al_is_null(xa_tr_reserved_name_p(nm)));
}

/// Validates the template definition of a `__xa_tgen_meta` record: a proper `def`/`def-`/`defun`/`defun-local`
/// form defining exactly `nm` under a constrained generic header, with a proper parameter list and a body.
[[nodiscard]] AlVal xa_tgx_valid_def_p(auto f, auto nm) {
  return al_and(
    al_is_pair(f),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(f),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(f) >= int64_t{4}),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_head(f)),
                [&]() -> AlVal {
                  return al_and(
                    (!al_is_null(al_head(f))),
                    [&]() -> AlVal {
                      return al_and(
                        xa_str_in(al_string_downcase(al_str(al_head(f))), "def", "def-", "defun", "defun-local"),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_pair(al_nth(int64_t{1}, f)),
                            [&]() -> AlVal {
                              return al_and(
                                xa_proper_list_p(al_nth(int64_t{1}, f)),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_is_sym(al_head(al_nth(int64_t{1}, f))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!(al_is_null(al_head(al_nth(int64_t{1}, f))))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_equal(al_string_downcase(al_str(al_head(al_nth(int64_t{1}, f)))), nm),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_tgx_valid_tps_p(al_tail(al_nth(int64_t{1}, f))),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_tr_cparam_hdr_p(al_nth(int64_t{1}, f)),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xa_proper_list_p(al_nth(int64_t{2}, f)),
                                                        [&]() -> AlVal {
                                                          return xa_tgx_has_body_p(al_tail(al_tail(al_tail(f))));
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

/// Tests whether a body follows a definition's parameters, an optional `-> <ret>` and an optional capability spec,
/// mirroring the linker's `xal-tgen-has-body-p`.
[[nodiscard]] AlVal xa_tgx_has_body_p(auto xs) {
  const auto r1 = al_if((al_is_pair(xs) && al_equal(al_head(xs), al_sym("->")) && al_is_pair(al_tail(xs))), [&]() { return al_tail(al_tail(xs)); }, [&]() { return xs; });
  const auto r2 = al_if((al_is_pair(r1) && al_is_pair(al_tail(r1)) && al_truthy(xa_tgx_cap_spec_p(al_head(r1)))), [&]() { return al_tail(r1); }, [&]() { return r1; });
  return al_is_pair(r2);
}

/// Validates a template's link list: `("<fn>" <arity> <umask> <cmask> <pub> <stub>)` entries naming functions of the
/// template's own module (a top-level template may link only public top-level functions), with an in-range arity,
/// a unique mask of at most 60 parameter bits, a capability mask of defined bits (0..9) and a body-less `defun` stub
/// of exactly that name and arity.
[[nodiscard]] AlVal xa_tgx_valid_links_p(auto ls, auto mod) {
  if (al_is_null(ls)) {
    return true;
  } else if (al_is_null(al_is_pair(ls))) {
    return nullptr;
  } else {
    const auto e = al_head(ls);
    return al_and(
      al_is_pair(e),
      [&]() -> AlVal {
        return al_and(
          xa_proper_list_p(e),
          [&]() -> AlVal {
            return al_and(
              al_equal(xa_list_len(e), int64_t{6}),
              [&]() -> AlVal {
                return al_and(
                  xa_tgx_valid_name_p(al_nth(int64_t{0}, e)),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(xa_tr_name_mod(al_nth(int64_t{0}, e)), mod),
                      [&]() -> AlVal {
                        return al_and(
                          xa_tgx_fx_in_p(al_nth(int64_t{1}, e), int64_t{0}, int64_t{4096}),
                          [&]() -> AlVal {
                            return al_and(
                              al_is_int(al_nth(int64_t{2}, e)),
                              [&]() -> AlVal {
                                return al_and(
                                  al_is_null(al_is_f64(al_nth(int64_t{2}, e))),
                                  [&]() -> AlVal {
                                    return al_and(
                                      xa_fixnum_fits(al_nth(int64_t{2}, e)),
                                      [&]() -> AlVal {
                                        return al_and(
                                          (al_nth(int64_t{2}, e) >= int64_t{0}),
                                          [&]() -> AlVal {
                                            return al_and(
                                              xa_tgx_fx_in_p(al_nth(int64_t{3}, e), int64_t{0}, int64_t{1024}),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  (al_is_null(al_nth(int64_t{4}, e)) || al_equal(al_nth(int64_t{4}, e), true)),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      ((!al_is_null(mod)) || al_equal(al_nth(int64_t{4}, e), true)),
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          xa_tgx_valid_stub_p(al_nth(int64_t{5}, e), al_nth(int64_t{0}, e), al_nth(int64_t{1}, e)),
                                                          [&]() -> AlVal {
                                                            return xa_tgx_valid_links_p(al_tail(ls), mod);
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
}

/// Validates a link-list signature stub: `(defun <hdr> (<params>) [-> <ret>] [<caps>] nil)` defining exactly `nm` (a
/// plain or generic header without trait constraints) with `ar` parameters and no `&rest` tail.
/// Validates the tail of a signature stub after its parameter list: an optional `-> <ret>`, an optional capability
/// spec (a `!cap` symbol or a proper list of them), then the `nil` body and nothing else.
[[nodiscard]] AlVal xa_tgx_valid_stub_tail_p(auto xs) {
  const auto r1 = al_if((al_is_pair(xs) && al_equal(al_head(xs), al_sym("->")) && al_is_pair(al_tail(xs))), [&]() { return al_tail(al_tail(xs)); }, [&]() { return xs; });
  const auto r2 = al_if((al_is_pair(r1) && al_is_pair(al_tail(r1)) && al_truthy(xa_tgx_cap_spec_p(al_head(r1)))), [&]() { return al_tail(r1); }, [&]() { return r1; });
  return (al_is_pair(r2) && al_is_null(al_head(r2)) && al_is_null(al_tail(r2)));
}

/// A capability spec: a `!cap` symbol or a non-empty proper list of them.
[[nodiscard]] AlVal xa_tgx_cap_spec_p(auto x) {
  return al_or(
    xa_sym_bang_p(x),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(x),
        [&]() -> AlVal {
          return al_and(xa_proper_list_p(x), [&]() -> AlVal { return xa_tgx_all_bang_p(x); });
        }
      );
    }
  );
}

/// Tests whether a proper list holds only `!`-prefixed symbols.
[[nodiscard]] AlVal xa_tgx_all_bang_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy(xa_sym_bang_p(al_head(xs)))) {
    return xa_tgx_all_bang_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_tgx_valid_stub_p(auto st, auto nm, auto ar) {
  return al_and(
    al_is_pair(st),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(st),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(al_head(st)),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_head(st), al_sym("defun")),
                [&]() -> AlVal {
                  return al_and(
                    (xa_list_len(st) >= int64_t{4}),
                    [&]() -> AlVal {
                      return al_and(
                        xa_tgx_valid_stub_tail_p(al_tail(al_tail(al_tail(st)))),
                        [&]() -> AlVal {
                          return al_and(
                            [&]() -> AlVal {
                              const auto hdr = al_nth(int64_t{1}, st);
                              return al_or(
                                (al_is_sym(hdr) && (!al_is_null(hdr)) && al_equal(al_string_downcase(al_str(hdr)), nm)),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_is_pair(hdr),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_proper_list_p(hdr),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_is_sym(al_head(hdr)),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (!al_is_null(al_head(hdr))),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_equal(al_string_downcase(al_str(al_head(hdr))), nm),
                                                    [&]() -> AlVal {
                                                      return xa_tgx_all_syms_p(al_tail(hdr));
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
                            }(),
                            [&]() -> AlVal {
                              return al_and(
                                xa_proper_list_p(al_nth(int64_t{2}, st)),
                                [&]() -> AlVal {
                                  return ((xa_rest_marker_idx(al_nth(int64_t{2}, st), int64_t{0}) < int64_t{0}) &&
                                    al_equal(xa_xif_param_count(al_nth(int64_t{2}, st), int64_t{0}), ar));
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

/// Validates a sibling's `__xa_tgen_meta` record before it may join this unit's Pass B, mirroring
/// `xal-tgen-valid-p` in `tools/xao_linker/xa_xao_build.aln`, so both ends accept the same records.
[[nodiscard]] AlVal xa_tgx_valid_meta_p(auto m) {
  return al_and(
    al_is_pair(m),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(m),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_list_len(m), int64_t{6}),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_head(m)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_string_downcase(al_str(al_head(m))), "__xa_tgen_meta"),
                    [&]() -> AlVal {
                      return al_and(
                        xa_tgx_valid_name_p(al_nth(int64_t{1}, m)),
                        [&]() -> AlVal {
                          return al_and(
                            (al_is_null(al_nth(int64_t{2}, m)) || al_equal(al_nth(int64_t{2}, m), true)),
                            [&]() -> AlVal {
                              return al_and(
                                xa_tgx_valid_def_p(al_nth(int64_t{3}, m), al_nth(int64_t{1}, m)),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_tgx_valid_links_p(al_nth(int64_t{4}, m), xa_tr_name_mod(al_nth(int64_t{1}, m))),
                                    [&]() -> AlVal {
                                      return xa_tgx_valid_frees_p(al_nth(int64_t{5}, m));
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

/// Validates a template's free-reference list: a proper list of non-empty lowercase names outside `__xat_`.
[[nodiscard]] AlVal xa_tgx_valid_frees_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && al_truthy(xa_tgx_valid_name_p(al_head(xs)))) {
    return xa_tgx_valid_frees_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Drops every name an AVL set holds from a list, keeping order.
[[nodiscard]] AlVal xa_tgx_drop_names(auto names, auto set, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_sb_has_p(al_head(names), set))) {
    return xa_tgx_drop_names(al_tail(names), set, acc);
  } else {
    return xa_tgx_drop_names(al_tail(names), set, al_cons(al_head(names), acc));
  }
}

/// Check-copy stubs for the imported templates this unit's own template check copies call. A check copy rewrites a
/// call of another template to that template's `<fn>__xat__chk` copy (`xa-tr-rw-generic`), which an imported
/// template never gets here (its defining unit checked it), so each one named is declared as a never-called
/// `defun-local` with the template's abstract header, parameters, return type and capability spec, enough for the
/// caller's check copy to typecheck and capability-check against.
[[nodiscard]] AlVal xa_tgx_chk_stubs(auto out, auto extra, auto ctx) {
  const auto used = xa_tgx_syms(al_list(out), nullptr);
  return xa_tgx_chk_stubs_loop(extra, used, ctx, nullptr);
}

/// Builds one stub per imported template definition whose check-copy name `used` holds.
[[nodiscard]] AlVal xa_tgx_chk_stubs_loop(auto defs, auto used, auto ctx, auto acc) {
  if (al_is_null(defs)) {
    return al_reverse(acc);
  } else {
    const auto nm = xa_tgx_def_name(al_head(defs));
    const auto hit = al_if((al_is_null(nm) || al_is_null(xa_tgx_tmpl_p(al_head(defs)))), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_cat("g:", nm), ctx); });
    return xa_tgx_chk_stubs_loop(
      al_tail(defs),
      used,
      ctx,
      al_if((al_truthy(hit) && al_truthy(xa_sb_has_p(xa_tr_chk_name(nm), used))), [&]() { return al_cons(xa_tgx_chk_stub(nm, al_tail(hit), ctx), acc); }, [&]() { return acc; })
    );
  }
}

/// The check-copy stub of one imported template from its Pass B signature record `g`.
[[nodiscard]] AlVal xa_tgx_chk_stub(auto nm, auto g, auto ctx) {
  const auto ab = xa_trmp_chk_tps(
    nm,
    g,
    xa_avl_put(
      " ?abs",
      true,
      xa_tr_abs_tps(al_nth(int64_t{10}, g), al_nth(int64_t{8}, g), nullptr)
    ),
    ctx
  );
  const auto hps = xa_append_fast(
    xa_tr_syms(al_nth(int64_t{10}, g), nullptr),
    xa_append_fast(al_tail(ab), xa_tr_eff_syms(al_nth(int64_t{11}, g), nullptr))
  );
  const auto nhdr = al_cons(al_sym(xa_tr_chk_name(nm)), hps);
  const auto body = al_list(al_list(al_sym("error"), "unreachable: cross-unit template check stub"));
  const auto tail = al_if(al_truthy(al_nth(int64_t{5}, g)), [&]() { return al_cons(al_nth(int64_t{6}, g), body); }, [&]() { return body; });
  const auto ret = xa_trat_fix_ty(al_nth(int64_t{4}, g), al_head(ab), ctx);
  const auto full = al_if(al_truthy(al_nth(int64_t{3}, g)), [&]() { return al_cons(al_sym("->"), al_cons(al_head(xa_tr_split_ret(ret)), tail)); }, [&]() { return tail; });
  return al_cons(al_sym("defun-local"), al_cons(nhdr, al_cons(xa_trmp_fix_params(al_nth(int64_t{2}, g), al_head(ab), ctx, nullptr), full)));
}

/// Interface items of a unit compile extended with one `(xif-sig "<fn>" <arity> <stub>)` item per function the link
/// lists of its imported templates name that no sibling `S` line already covers, so a linked private helper's unique
/// return, typed parameters and capability spec reach the unit's signature tables like any sibling function's.
[[nodiscard]] AlVal xa_tgx_ext_items(auto items) {
  const auto recs = xa_trxu_norm_recs(xa_tgx_pick_items(items, nullptr), nullptr);
  if (al_is_null(recs)) {
    return items;
  } else {
    return xa_append_fast(
      items,
      xa_tgx_link_sig_items(recs, xa_tgx_sig_names(items, nullptr), nullptr)
    );
  }
}

/// Names the `xif-sig` items of an item list declare, as an AVL set.
[[nodiscard]] AlVal xa_tgx_sig_names(auto items, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else if (al_truthy(xa_xif_item_kind_p(al_head(items), "xif-sig")) &&
    al_is_str(al_nth(int64_t{1}, al_head(items)))) {
    return xa_tgx_sig_names(
      al_tail(items),
      xa_avl_put(al_string_downcase(al_nth(int64_t{1}, al_head(items))), true, acc)
    );
  } else {
    return xa_tgx_sig_names(al_tail(items), acc);
  }
}

/// Builds the `xif-sig` items of the link lists of a record list, skipping names `seen` already holds.
[[nodiscard]] AlVal xa_tgx_link_sig_items(auto recs, auto seen, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_tgx_none_p(al_head(recs)))) {
    return xa_tgx_link_sig_items(al_tail(recs), seen, acc);
  } else {
    const auto r = xa_tgx_link_sig_one(al_nth(int64_t{4}, al_head(recs)), seen, acc);
    return xa_tgx_link_sig_items(al_tail(recs), al_head(r), al_tail(r));
  }
}

/// Adds one link list's `xif-sig` items: `(seen . acc)`.
[[nodiscard]] AlVal xa_tgx_link_sig_one(auto ls, auto seen, auto acc) {
  if (al_is_null(al_is_pair(ls))) {
    return al_cons(seen, acc);
  } else if (al_truthy(xa_sb_has_p(al_nth(int64_t{0}, al_head(ls)), seen))) {
    return xa_tgx_link_sig_one(al_tail(ls), seen, acc);
  } else {
    return xa_tgx_link_sig_one(
      al_tail(ls),
      xa_avl_put(al_nth(int64_t{0}, al_head(ls)), true, seen),
      al_cons(al_list(
        al_sym("xif-sig"),
        al_nth(int64_t{0}, al_head(ls)),
        al_nth(int64_t{1}, al_head(ls)),
        al_nth(int64_t{5}, al_head(ls))
      ), acc)
    );
  }
}

/// Key part `<len>:<s>`, whose byte-length prefix delimits `s` whatever bytes it holds.
[[nodiscard]] AlVal xa_tr_klen(auto s) {
  return al_cat(al_str(al_len(s)), al_cat(":", s));
}

/// Injective trait-table key of two components, `<len a>:<a>|<b>`. `|` is legal inside a symbol (`a|b` reads as one
/// name), so the old `<a>|<b>` spelling let trait `a|b` at type `c` and trait `a` at type `b|c` share one key (a false
/// duplicate impl, or one impl's method helper answering another impl's call); the length prefix rules that out.
[[nodiscard]] AlVal xa_tr_k2(auto a, auto b) {
  return al_cat(xa_tr_klen(a), al_cat("|", b));
}

/// Injective key of three components (`im:` method helpers, `normalize|` paths): `xa-tr-k2` nested on the last two.
[[nodiscard]] AlVal xa_tr_k3(auto a, auto b, auto c) {
  return xa_tr_k2(a, xa_tr_k2(b, c));
}

/// Decimal value of the bytes of `k` in [i, e), or -1 when one of them is not a digit.
[[nodiscard]] AlVal xa_tr_k_num(auto k, auto i, auto e, auto acc) {
  if (i >= e) {
    return acc;
  } else if ((al_at(k, i) >= int64_t{48}) && (al_at(k, i) <= int64_t{57})) {
    return xa_tr_k_num(k, (i + int64_t{1}), e, ((acc * int64_t{10}) + (al_at(k, i) - int64_t{48})));
  } else {
    return int64_t{-1};
  }
}

/// Components `(a . b)` of the `xa-tr-k2` key that starts at byte `off` of `k` (after its table tag), or nil when the
/// text there is not one.
[[nodiscard]] AlVal xa_tr_k2_split(auto k, auto off) {
  const auto c = al_string_find(k, ":", off);
  const auto n = al_if((c > off), [&]() { return xa_tr_k_num(k, off, c, int64_t{0}); }, [&]() { return int64_t{-1}; });
  const auto e = (c + (int64_t{1} + n));
  if ((n < int64_t{0}) || (e >= al_len(k)) || (!(al_equal(al_at(k, e), int64_t{124})))) {
    return nullptr;
  } else {
    return al_cons(al_sub(k, (c + int64_t{1}), e), al_sub(k, (e + int64_t{1}), al_len(k)));
  }
}

