// [Alien pure view (cpp) | 9 fns, 0 structs | 4 effectful]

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
template <typename M, typename K> inline bool al_has(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; m.find(static_cast<typename DM::key_type>(k)); }) {
    return m.find(static_cast<typename DM::key_type>(k)) != m.end();
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_has(*mp, k);
    return false;
  } else { (void)m; (void)k; return false; }
}
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline std::vector<std::string> al_sys_argv() { return {}; }

/// Format a user-facing CLI flag name for an alien-eval mode symbol.
// local
[[nodiscard]] std::string xae_mode_flag(auto m) {
  if (al_eq(m, al_sym("self-test"))) {
    return "--self-test";
  } else if (al_eq(m, al_sym("eval-file"))) {
    return "--eval-file";
  } else if (al_eq(m, al_sym("eval-expr"))) {
    return "--eval";
  } else if (al_eq(m, al_sym("dist-node2"))) {
    return "--dist-node2";
  } else {
    return "";
  }
}

/// Reject conflicting or repeated mode flags, otherwise continue parsing with `new-mode`.
// local
[[nodiscard]] AlVal xae_cli_set_mode(auto cur, auto new_mode) {
  if (al_is_null(cur)) {
    return nullptr;
  } else {
    return std::vector<AlVal>{
      al_sym("err"),
      al_cat("Conflicting mode flags: ", xae_mode_flag(cur), " and ", xae_mode_flag(new_mode)),
    };
  }
}

/// Reject CLI options that the selected mode cannot honor so flags are never silently dropped.
// local
[[nodiscard]] AlVal xae_cli_mode_err(auto cfg) {
  const auto mode = al_at_c<0>(cfg);
  const auto call_fn = al_at_c<2>(cfg);
  const auto args_str = al_at_c<3>(cfg);
  const auto raw_flag = al_at_c<4>(cfg);
  const auto contracts = al_at_c<7>(cfg);
  if (al_is_null(mode) || al_eq(mode, al_sym("err")) || al_eq(mode, al_sym("help"))) {
    return nullptr;
  } else if ((!al_is_null(call_fn)) && (!(al_eq(mode, al_sym("eval-file"))))) {
    return al_cat("--call cannot be combined with ", xae_mode_flag(mode));
  } else if ((!al_is_null(args_str)) && (!(al_eq(mode, al_sym("eval-file"))))) {
    return al_cat("--args cannot be combined with ", xae_mode_flag(mode));
  } else if ((!al_is_null(args_str)) && al_is_null(call_fn)) {
    return "--args requires --call <fn>";
  } else if ((al_eq(mode, al_sym("self-test")) || al_eq(mode, al_sym("dist-node2"))) &&
    (al_truthy(raw_flag) || al_truthy(contracts))) {
    return al_cat((al_truthy(raw_flag) ? "--raw" : "--check-contracts"), " cannot be combined with ", xae_mode_flag(mode));
  } else {
    return nullptr;
  }
}

/// Parse flags once so a path or argument that spells --check-contracts stays data.
[[nodiscard]] std::vector<AlVal> xae_cli_parse(XaeStrList argv, auto mode, auto eval_file, auto call_fn, auto args_str, bool raw_flag, auto eval_expr, auto dist_args, bool contracts) {
  if (al_is_null(argv)) {
    const auto cfg = std::vector<AlVal>{
      mode,
      eval_file,
      call_fn,
      args_str,
      raw_flag,
      eval_expr,
      dist_args,
      contracts,
    };
    const auto merr = xae_cli_mode_err(cfg);
    if (al_is_null(merr)) {
      return cfg;
    } else {
      return std::vector<AlVal>{al_sym("err"), merr};
    }
  } else {
    const auto a = al_head(argv);
    const auto rem = al_tail(argv);
    if (al_equal(a, "--")) {
      const auto cfg = std::vector<AlVal>{
        mode,
        eval_file,
        call_fn,
        args_str,
        raw_flag,
        eval_expr,
        dist_args,
        contracts,
      };
      const auto merr = xae_cli_mode_err(cfg);
      if (al_is_null(merr)) {
        return cfg;
      } else {
        return std::vector<AlVal>{al_sym("err"), merr};
      }
    } else if (al_equal(a, "--gc-size") || al_equal(a, "--gc-thresh")) {
      if (al_is_pair(rem)) {
        return xae_cli_parse(
          al_tail(rem),
          mode,
          eval_file,
          call_fn,
          args_str,
          raw_flag,
          eval_expr,
          dist_args,
          contracts
        );
      } else {
        return std::vector<AlVal>{al_sym("err"), al_cat("Missing value for ", a)};
      }
    } else if (al_equal(a, "--gc-stats") || al_equal(a, "--profile")) {
      return xae_cli_parse(
        rem,
        mode,
        eval_file,
        call_fn,
        args_str,
        raw_flag,
        eval_expr,
        dist_args,
        contracts
      );
    } else if (al_equal(a, "--check-contracts")) {
      return xae_cli_parse(
        rem,
        mode,
        eval_file,
        call_fn,
        args_str,
        raw_flag,
        eval_expr,
        dist_args,
        true
      );
    } else if (al_equal(a, "--help") || al_equal(a, "-h")) {
      return std::vector<AlVal>{al_sym("help")};
    } else if (al_equal(a, "--self-test")) {
      const auto ce = xae_cli_set_mode(mode, al_sym("self-test"));
      if (al_is_null(ce)) {
        return xae_cli_parse(
          rem,
          al_sym("self-test"),
          eval_file,
          call_fn,
          args_str,
          raw_flag,
          eval_expr,
          dist_args,
          contracts
        );
      } else {
        return ce;
      }
    } else if (al_equal(a, "--raw")) {
      return xae_cli_parse(
        rem,
        mode,
        eval_file,
        call_fn,
        args_str,
        true,
        eval_expr,
        dist_args,
        contracts
      );
    } else if (al_equal(a, "--eval-file")) {
      const auto ce = xae_cli_set_mode(mode, al_sym("eval-file"));
      if (!al_is_null(ce)) {
        return ce;
      } else if (al_is_pair(rem)) {
        return xae_cli_parse(
          al_tail(rem),
          al_sym("eval-file"),
          al_head(rem),
          call_fn,
          args_str,
          raw_flag,
          eval_expr,
          dist_args,
          contracts
        );
      } else {
        return std::vector<AlVal>{al_sym("err"), "Missing path for --eval-file"};
      }
    } else if (al_equal(a, "--call")) {
      if (al_is_pair(rem)) {
        return xae_cli_parse(
          al_tail(rem),
          mode,
          eval_file,
          al_head(rem),
          args_str,
          raw_flag,
          eval_expr,
          dist_args,
          contracts
        );
      } else {
        return std::vector<AlVal>{al_sym("err"), "Missing fn for --call"};
      }
    } else if (al_equal(a, "--args")) {
      if (al_is_pair(rem)) {
        return xae_cli_parse(
          al_tail(rem),
          mode,
          eval_file,
          call_fn,
          al_head(rem),
          raw_flag,
          eval_expr,
          dist_args,
          contracts
        );
      } else {
        return std::vector<AlVal>{al_sym("err"), "Missing sexp for --args"};
      }
    } else if (al_equal(a, "--eval")) {
      const auto ce = xae_cli_set_mode(mode, al_sym("eval-expr"));
      if (!al_is_null(ce)) {
        return ce;
      } else if (al_is_pair(rem)) {
        return xae_cli_parse(
          al_tail(rem),
          al_sym("eval-expr"),
          eval_file,
          call_fn,
          args_str,
          raw_flag,
          al_head(rem),
          dist_args,
          contracts
        );
      } else {
        return std::vector<AlVal>{al_sym("err"), "Missing expr for --eval"};
      }
    } else if (al_equal(a, "--dist-node2")) {
      const auto ce = xae_cli_set_mode(mode, al_sym("dist-node2"));
      if (!al_is_null(ce)) {
        return ce;
      } else if (al_is_pair(rem) && al_is_pair(al_tail(rem)) && al_is_pair(al_tail(al_tail(rem)))) {
        return xae_cli_parse(
          al_tail(al_tail(al_tail(rem))),
          al_sym("dist-node2"),
          eval_file,
          call_fn,
          args_str,
          raw_flag,
          eval_expr,
          al_list(al_head(rem), al_head(al_tail(rem)), al_nth(int64_t{2}, rem)),
          contracts
        );
      } else {
        return std::vector<AlVal>{al_sym("err"), "Missing args for --dist-node2"};
      }
    } else {
      return std::vector<AlVal>{al_sym("err"), al_cat("Unknown CLI option: ", a)};
    }
  }
}

/// Prints an evaluation result either raw (for strings under --raw) or formatted via xae-format-sexp.
// effects: !io
[[nodiscard]] AlVal xae_print_result(auto val, auto raw_flag) {
  if (al_truthy(raw_flag) && al_is_str(val)) {
    return al_print(val);
  } else {
    return al_print(xae_format_sexp(val));
  }
}

/// Loads and evaluates a regular source file from disk, optionally invoking --call with parsed --args, and returns a process exit code.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_cli_eval_file(auto path, auto call_fn, auto args_str, auto raw_flag, bool contracts) {
  const auto st_r = al_try([=]() -> AlVal {
    return al_sys_stat(path);
  });
  if (!(al_is_vec(st_r) && al_eq(al_at_c<0>(st_r), al_sym("ok")))) {
    (void)(print("Error: cannot read file:", path));
    return int64_t{1};
  } else {
    const auto st = al_at_c<1>(st_r);
    if (al_is_null(st)) {
      (void)(print("Error: file not found:", path));
      return int64_t{1};
    } else if (al_truthy(al_nth(int64_t{3}, st)) ||
      (!((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}))) {
      (void)(print("Error: cannot read file:", path));
      return int64_t{1};
    } else {
      const auto rd = al_try([=]() -> AlVal {
        return al_read_file(path);
      });
      if (!(al_is_vec(rd) && al_eq(al_at_c<0>(rd), al_sym("ok")))) {
        (void)(print("Error: cannot read file:", path));
        return int64_t{1};
      } else {
        const auto src = al_at_c<1>(rd);
        const auto env = al_put(al_if(contracts, [&]() { return xae_make_env_ct(); }, [&]() { return xae_make_env(); }), int64_t{17}, al_sym("check-maps"));
        const auto [load_ok, load_val, env1] = xae_try_run_ex(src, env);
        if (!al_truthy(load_ok)) {
          (void)(print("LispError:", load_val));
          return int64_t{1};
        } else if (al_is_null(call_fn)) {
          (void)(xae_print_result(load_val, raw_flag));
          return int64_t{0};
        } else if (al_has(xae_genv_bindings(env1), al_sym("xa-cli-main"))) {
          const auto call_r = xae_try_call(env1, "xa-cli-main", nullptr);
          if (!al_truthy(al_head(call_r))) {
            (void)(print("LispError:", al_tail(call_r)));
            return int64_t{1};
          } else {
            const auto v = al_tail(call_r);
            if (al_truthy(fixnump(v))) {
              return (v & int64_t{255});
            } else {
              return int64_t{0};
            }
          }
        } else {
          const auto parsed_a = al_if(al_is_null(args_str), [&]() { return al_cons(true, nullptr); }, [&]() { return xae_try_parse_args(args_str); });
          if (!al_truthy(al_head(parsed_a))) {
            (void)(print("LispError:", al_tail(parsed_a)));
            return int64_t{1};
          } else {
            const auto call_r = xae_try_call(env1, call_fn, al_tail(parsed_a));
            if (!al_truthy(al_head(call_r))) {
              (void)(print("LispError:", al_tail(call_r)));
              return int64_t{1};
            } else {
              (void)(xae_print_result(al_tail(call_r), raw_flag));
              return int64_t{0};
            }
          }
        }
      }
    }
  }
}

/// Evaluates an inline --eval expression string (honoring --check-contracts and --raw) and returns a process exit code.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_cli_eval_expr(auto src, auto raw_flag, bool contracts) {
  const auto env = al_put(al_if(contracts, [&]() { return xae_make_env_ct(); }, [&]() { return xae_make_env(); }), int64_t{17}, al_sym("check-maps"));
  const auto r = xae_try_run(src, env);
  if (al_truthy(al_head(r))) {
    (void)(xae_print_result(al_tail(r), raw_flag));
    return int64_t{0};
  } else {
    (void)(print("LispError:", al_tail(r)));
    return int64_t{1};
  }
}

/// Returns the canonical CLI usage line for alien-eval.
[[nodiscard]] std::string xae_usage_line() {
  return "Usage: alien-eval --self-test | --eval-file <path> [--call <fn>] [--args <sexp>] [--raw] [--check-contracts] | --eval <expr> [--raw] [--check-contracts] | --help";
}

/// Standalone CLI entry point for alien-eval dispatching self-test, file/expr evaluation, distributed test worker, and help.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xa_cli_main() {
  const auto cfg = xae_cli_parse(
    al_tail(al_sys_argv()),
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    false,
    nullptr,
    nullptr,
    false
  );
  const auto mode = al_at_c<0>(cfg);
  if (al_eq(mode, al_sym("self-test"))) {
    return xae_run_self_test();
  } else if (al_eq(mode, al_sym("eval-file"))) {
    return xae_cli_eval_file(
      al_at_c<1>(cfg),
      al_at_c<2>(cfg),
      al_at_c<3>(cfg),
      al_at_c<4>(cfg),
      al_truthy(al_at_c<7>(cfg))
    );
  } else if (al_eq(mode, al_sym("eval-expr"))) {
    return xae_cli_eval_expr(al_at_c<5>(cfg), al_at_c<4>(cfg), al_truthy(al_at_c<7>(cfg)));
  } else if (al_eq(mode, al_sym("dist-node2"))) {
    const auto da = al_at_c<6>(cfg);
    return xae_run_dist_node2(
      al_nth(int64_t{0}, da),
      al_nth(int64_t{1}, da),
      al_nth(int64_t{2}, da)
    );
  } else if (al_eq(mode, al_sym("err"))) {
    (void)(print("Error:", al_at_c<1>(cfg)));
    return int64_t{1};
  } else if (al_eq(mode, al_sym("help"))) {
    (void)(al_print(xae_usage_line()));
    return int64_t{0};
  } else {
    (void)(al_print(xae_usage_line()));
    return int64_t{1};
  }
}

