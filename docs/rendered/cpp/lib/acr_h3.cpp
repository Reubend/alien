// [Alien pure view (cpp) | 169 fns, 16 structs | 63 effectful]
// effects: spawn=9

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

template <typename M = void>
struct AlPid {
  int64_t id{};
  AlPid() = default;
  AlPid(int64_t v) : id(v) {}
  template <typename U, std::enable_if_t<!std::is_same_v<U, M> && (std::is_void_v<U> || std::is_void_v<M>), int> = 0>
  AlPid(const AlPid<U>& o) : id(o.id) {}
  operator int64_t() const { return id; }
  bool operator==(const AlPid&) const = default;
};

template <typename T, typename U> struct al_box_accepts : std::is_same<T, U> {};
template <typename... Alts, typename U>
struct al_box_accepts<std::variant<Alts...>, U>
  : std::bool_constant<std::is_same_v<std::variant<Alts...>, U> || (std::is_same_v<Alts, U> || ...)> {};
template <typename T> struct AlBox {
  std::shared_ptr<T> ptr;
  AlBox() = default;
  AlBox(std::nullptr_t) : ptr(nullptr) {}
  AlBox(std::shared_ptr<T> p) : ptr(std::move(p)) {}
  template <typename U, std::enable_if_t<al_box_accepts<T, std::decay_t<U>>::value, int> = 0>
  AlBox(U&& v) : ptr(std::make_shared<T>(std::forward<U>(v))) {}
  const T& operator*() const { return *ptr; }
  T& operator*() { return *ptr; }
  const T* operator->() const { return ptr.get(); }
  T* operator->() { return ptr.get(); }
  explicit operator bool() const { return ptr != nullptr; }
  bool is_null() const { return ptr == nullptr; }
  operator const T&() const { return *ptr; }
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
template <typename T> inline bool al_list_empty(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_list_empty(*x);
  else if constexpr (!std::is_same_v<D, std::string> &&
                     requires { typename D::value_type; x.empty(); std::declval<D&>().push_back(std::declval<typename D::value_type>()); }) return x.empty();
  else return al_is_null(x);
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
template <typename A, typename B> inline auto al_fx_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(al_div(a, b)));
  } else { return al_div(a, b); }
}
template <typename A, typename B> inline auto al_mod(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);
    if (y == 0) throw std::runtime_error("modulo by zero");
    if (x == (-9223372036854775807LL - 1) && y == -1) return int64_t{0};
    const int64_t m = x % y;
    return (m != 0 && ((m < 0) != (y < 0))) ? (m + y) : m;
  } else { (void)a; (void)b; return AlVal{}; }
}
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
template <typename T> inline bool al_is_int(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) { (void)x; return true; }
  else if constexpr (requires { x.is_int(); }) return x.is_int();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_int(*x);
  else { (void)x; return false; }
}
template <typename T> inline bool al_is_pid(const T& x) { return al_is_int(x); }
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
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
}
template <typename X, typename C> inline bool al_member(const X& x, const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    for (const auto& e : xs) { if (al_equal(x, e)) return true; }
    return false;
  } else { (void)x; (void)xs; return false; }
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
inline AlVal al_recv() { return nullptr; }
inline AlVal al_recv_timeout(const AlVal&) { return nullptr; }
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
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
inline int64_t al_sys_time_ns() { return 0; }
inline AlPid<> al_self() { return 0; }
template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }
inline AlVal al_monitor(const AlVal&) { return nullptr; }
template <template <typename...> class V, typename T> struct al_is_spec_of : std::false_type {};
template <template <typename...> class V, typename... Args> struct al_is_spec_of<V, V<Args...>> : std::true_type {};
template <template <typename...> class V, typename... Alts> struct al_find_spec { using type = void; };
template <template <typename...> class V, typename Head, typename... Tail>
struct al_find_spec<V, Head, Tail...> {
  using type = std::conditional_t<al_is_spec_of<V, Head>::value, Head, typename al_find_spec<V, Tail...>::type>;
};
template <typename T, typename U> inline const T* al_get_if(const U& x) {
  using D = std::decay_t<U>;
  if constexpr (std::is_same_v<D, T>) return &x;
  else if constexpr (requires { std::get_if<T>(&x); }) return std::get_if<T>(&x);
  else if constexpr (requires { x.ptr; std::get_if<T>(x.ptr.get()); }) return x.ptr ? std::get_if<T>(x.ptr.get()) : nullptr;
  else if constexpr (requires { x.ptr; requires std::is_same_v<decltype(x.ptr), std::shared_ptr<T>>; }) return x.ptr.get();
  else if constexpr (requires { x.template try_as<T>(); }) return x.template try_as<T>();
  else { (void)x; return nullptr; }
}
template <template <typename...> class V, typename... Alts>
inline auto al_get_if(const std::variant<Alts...>& x) {
  using Match = typename al_find_spec<V, Alts...>::type;
  if constexpr (std::is_void_v<Match>) return static_cast<const V<>*>(nullptr);
  else return std::get_if<Match>(&x);
}
template <template <typename...> class V, typename U>
inline auto al_get_if(const U& x) {
  using D = std::decay_t<U>;
  if constexpr (al_is_spec_of<V, D>::value) return &x;
  else if constexpr (requires { x.ptr; al_get_if<V>(*x.ptr); }) {
    return x.ptr ? al_get_if<V>(*x.ptr) : static_cast<decltype(al_get_if<V>(*x.ptr))>(nullptr);
  } else if constexpr (requires { x.template try_as<V<>>(); }) return x.template try_as<V<>>();
  else { (void)x; return static_cast<const V<>*>(nullptr); }
}

namespace acr_h3 {

struct H3Ok;
struct H3EncReply;
struct H3DecReply;
struct H3Pair;
using H3Ack = std::variant<H3Ok, H3EncReply, H3DecReply, H3Pair>;

// export: h3frame, h3data, h3headers, h3settings, h3goaway, h3cancelpush, h3maxpushid, h3unknown, h3request, h3response, h3server, h3client, make-h3request, h3request-method, h3request-path, h3request-authority, h3request-headers, h3request-body, make-h3response, h3response-status, h3response-headers, h3response-body, h3client-conn, qpack-static-count, qpack-static-entry, qpack-encode-int, qpack-decode-int, qpack-encode-field-section, qpack-decode-field-section, h3-encode-frame, h3-encode-frames, h3-decode-frames, h3-header-get, h3-parse-request, h3-parse-response, h3-parse-response-with, h3-control-check, h3-control-check-client, h3-request-frame-check, h3-uni-check, h3-scan-data-bytes, h3-qpack-enc-check, h3-qpack-parse-probe, acr-h3-start, acr-h3-start-opts, acr-h3-start-qpack, acr-h3-port, acr-h3-stop, acr-h3-stop-deadline, acr-h3-connect, acr-h3-connect-qpack, acr-h3-qpack-stats, acr-h3-client-with-authority, acr-h3-request, acr-h3-request-cap, acr-h3-request-cap-result, acr-h3-goaway, acr-h3-client-polling, acr-h3-close

// namespace net = acr_net  (import acr_net)
// namespace sup = acr_supervisor  (import acr_supervisor)
// namespace q = acr_quic  (import acr_quic)
// namespace qw = acr_quic_wire  (import acr_quic_wire)
// namespace qp = acr_h3_qpack  (import acr_h3_qpack)
// namespace h1x = http1_lex  (import http1_lex)
// namespace res = result  (import result)

/// HTTP/3 frames; H3Unknown keeps reserved/unknown frame types so receivers can skip them.
struct H3Data {
  std::string data;
};

struct H3Headers {
  std::string block;
};

struct H3Settings {
  std::vector<std::pair<int64_t, int64_t>> pairs;
};

struct H3Goaway {
  int64_t id;
};

struct H3CancelPush {
  int64_t id;
};

struct H3MaxPushId {
  int64_t id;
};

struct H3Unknown {
  int64_t ftype;
  std::string payload;
};

using H3Frame = std::variant<H3Data, H3Headers, H3Settings, H3Goaway, H3CancelPush, H3MaxPushId, H3Unknown>;

/// An HTTP/3 request as seen by handlers (headers exclude pseudo-header fields).
struct H3Request {
  std::string method;
  std::string path;
  std::string authority;
  std::vector<std::pair<std::string, std::string>> headers;
  std::string body;
};

[[nodiscard]] inline H3Request make_h3request(std::string method, std::string path, std::string authority, std::vector<std::pair<std::string, std::string>> headers, std::string body) {
  return H3Request{std::move(method), std::move(path), std::move(authority), std::move(headers), std::move(body)};
}

/// An HTTP/3 response (headers exclude :status).
struct H3Response {
  int64_t status;
  std::vector<std::pair<std::string, std::string>> headers;
  std::string body;
};

[[nodiscard]] inline H3Response make_h3response(int64_t status, std::vector<std::pair<std::string, std::string>> headers, std::string body) {
  return H3Response{std::move(status), std::move(headers), std::move(body)};
}

/// Command protocol for pooled per-connection HTTP/3 request worker actors.
struct H3WkRun {
  int64_t sid;
  bool qon;
  std::string init;
  bool init_fin;
};

struct H3WkPooled {};

struct H3WkStop {};

using H3WkCmd = std::variant<H3WkRun, H3WkPooled, H3WkStop>;

/// Control protocol of HTTP/3 server and client helper actors. H3Charge asks a server connection
/// actor to reserve n buffered request-body bytes for the sending stream (n <= 0 releases, unanswered).
struct H3Stop {
  AlPid<AlBox<H3Ack>> reply;
  int64_t tag;
};

struct H3StopDeadline {
  AlPid<AlBox<H3Ack>> reply;
  int64_t tag;
  int64_t dl_ns;
};

struct H3GoawaySeen {
  int64_t id;
};

struct H3PeerSettings {
  int64_t qcap;
  int64_t qblocked;
};

struct H3QpackEncBytes {
  std::string data;
};

struct H3QpackDecBytes {
  std::string data;
};

struct H3QpackEncReq {
  AlPid<AlBox<H3Ack>> reply;
  int64_t tag;
  int64_t sid;
  std::vector<std::pair<std::string, std::string>> fields;
};

struct H3QpackDecReq {
  AlPid<AlBox<H3Ack>> reply;
  int64_t tag;
  int64_t sid;
  std::string blk;
};

struct H3QpackCancel {
  int64_t sid;
};

struct H3QpackStats {
  AlPid<AlBox<H3Ack>> reply;
  int64_t tag;
};

struct H3Query {
  AlPid<AlBox<H3Ack>> reply;
  int64_t tag;
};

struct H3Polling {
  AlPid<AlBox<H3Ack>> reply;
  int64_t tag;
};

struct H3Claim {
  AlPid<AlBox<H3Ack>> reply;
  int64_t tag;
  int64_t ty;
};

struct H3Charge {
  AlPid<AlBox<H3Ack>> reply;
  int64_t tag;
  int64_t n;
};

struct H3WkDone {
  AlPid<H3WkCmd> w;
  int64_t sid;
  bool reuse;
};

using H3Ctl = std::variant<H3Stop, H3StopDeadline, H3GoawaySeen, H3PeerSettings, H3QpackEncBytes, H3QpackDecBytes, H3QpackEncReq, H3QpackDecReq, H3QpackCancel, H3QpackStats, H3Query, H3Polling, H3Claim, H3Charge, H3WkDone>;

/// Replies to H3Ctl RPCs.
struct H3Ok {
  int64_t tag;
  int64_t v;
};

struct H3EncReply {
  int64_t tag;
  std::string blk;
};

struct H3DecReply {
  int64_t tag;
  std::optional<std::vector<std::pair<std::string, std::string>>> fields;
  int64_t err;
};

struct H3Pair {
  int64_t tag;
  int64_t a;
  int64_t b;
};

/// Running HTTP/3 server handle.
struct H3Server {
  q::Quiclistener lst;
  AlPid<H3Ctl> pid;
  int64_t port;
};

[[nodiscard]] inline H3Server make_h3server(q::Quiclistener lst, AlPid<H3Ctl> pid, int64_t port) {
  return H3Server{std::move(lst), std::move(pid), std::move(port)};
}

/// Connected HTTP/3 client handle: QUIC connection, control stream id, helper actor, authority, and QPACK flag.
struct H3Client {
  q::Quicconn conn;
  int64_t ctl_sid;
  AlPid<H3Ctl> ctl;
  std::string host;
  bool qpack;
};

[[nodiscard]] inline H3Client make_h3client(q::Quicconn conn, int64_t ctl_sid, AlPid<H3Ctl> ctl, std::string host, bool qpack) {
  return H3Client{std::move(conn), std::move(ctl_sid), std::move(ctl), std::move(host), std::move(qpack)};
}

/// Preserve connection-level framing errors without allocating a frame list.
struct H3Parsed {
  int64_t code;
  std::vector<std::pair<std::string, std::string>> fields;
  int64_t status;
  std::string body;
};

[[nodiscard]] inline H3Parsed make_h3parsed(int64_t code, std::vector<std::pair<std::string, std::string>> fields, int64_t status, std::string body) {
  return H3Parsed{std::move(code), std::move(fields), std::move(status), std::move(body)};
}

/// Incremental response scan for the wire/body caps. Negative ft marks start (-1), a framing error (-2),
/// or an exhausted frame budget (-3). hb holds a split header; left counts ignorable frame slots; hdrs
/// counts HEADERS frames and phase tracks DATA/trailers (0 before DATA, 1 after DATA, 2 after trailers).
struct H3Scan {
  int64_t ft;
  int64_t rem;
  int64_t data;
  std::string hb;
  int64_t left;
  int64_t hdrs;
  int64_t phase;
};

[[nodiscard]] inline H3Scan make_h3scan(int64_t ft, int64_t rem, int64_t data, std::string hb, int64_t left, int64_t hdrs, int64_t phase) {
  return H3Scan{std::move(ft), std::move(rem), std::move(data), std::move(hb), std::move(left), std::move(hdrs), std::move(phase)};
}

/// Outcome of examining a frame at off in a control stream buffer: code 0 means more data is needed, 1
/// means one frame was consumed (next offset, GOAWAY id or -1, SETTINGS flag, peer QPACK cap & blocked),
/// and any code >= 256 is the H3 error to close the connection with.
struct H3CtlStep {
  int64_t code;
  int64_t next;
  int64_t goaway;
  bool settings;
  int64_t qcap;
  int64_t qblk;
};

[[nodiscard]] inline H3CtlStep make_h3ctlstep(int64_t code, int64_t next, int64_t goaway, bool settings, int64_t qcap, int64_t qblk) {
  return H3CtlStep{std::move(code), std::move(next), std::move(goaway), std::move(settings), std::move(qcap), std::move(qblk)};
}

/// One stream blocked awaiting Required Insert Count <= decoder insert-count.
struct H3QpackBlk {
  AlPid<H3Ack> reply;
  int64_t tag;
  int64_t sid;
  std::string blk;
  int64_t ric;
};

[[nodiscard]] inline H3QpackBlk make_h3qpackblk(AlPid<H3Ack> reply, int64_t tag, int64_t sid, std::string blk, int64_t ric) {
  return H3QpackBlk{std::move(reply), std::move(tag), std::move(sid), std::move(blk), std::move(ric)};
}

/// Linear chunk-list accumulator for peer QPACK encoder stream bytes: buffers incomplete chunks in O(1)
/// per arrival and flattens only once enough bytes arrive to decode or validate the next instruction.
struct H3QpackEncState {
  qp::Qpacktable tbl;
  std::vector<std::string> chunks;
  int64_t bytes;
  int64_t need;
  int64_t err;
};

[[nodiscard]] inline H3QpackEncState make_h3qpackencstate(qp::Qpacktable tbl, std::vector<std::string> chunks, int64_t bytes, int64_t need, int64_t err) {
  return H3QpackEncState{std::move(tbl), std::move(chunks), std::move(bytes), std::move(need), std::move(err)};
}

/// Per-connection QPACK state owned by server-conn or client-ctl.
struct H3QpackCtx {
  int64_t local_cap;
  int64_t local_blk;
  int64_t enc_sid;
  int64_t dec_sid;
  int64_t dec_acked;
  qp::Qpacktable enc_tbl;
  qp::Qpacktable dec_tbl;
  std::vector<std::string> enc_chunks;
  int64_t enc_bytes;
  int64_t enc_need;
  std::string dec_buf;
  std::vector<H3QpackBlk> blocked;
};

[[nodiscard]] inline H3QpackCtx make_h3qpackctx(int64_t local_cap, int64_t local_blk, int64_t enc_sid, int64_t dec_sid, int64_t dec_acked, qp::Qpacktable enc_tbl, qp::Qpacktable dec_tbl, std::vector<std::string> enc_chunks, int64_t enc_bytes, int64_t enc_need, std::string dec_buf, std::vector<H3QpackBlk> blocked) {
  return H3QpackCtx{std::move(local_cap), std::move(local_blk), std::move(enc_sid), std::move(dec_sid), std::move(dec_acked), std::move(enc_tbl), std::move(dec_tbl), std::move(enc_chunks), std::move(enc_bytes), std::move(enc_need), std::move(dec_buf), std::move(blocked)};
}

/// Outcome of reading one request stream: the frames (nil on error, timeout, size limit or refusal),
/// the bytes reserved from the connection budget (to release) and whether the budget refused it.
struct H3Body {
  std::optional<std::string> wire;
  int64_t held;
  bool refused;
};

[[nodiscard]] inline H3Body make_h3body(std::optional<std::string> wire, int64_t held, bool refused) {
  return H3Body{std::move(wire), std::move(held), std::move(refused)};
}

/// Per-connection request-body accounting: the byte cap, the bytes currently reserved and each request
/// actor's share (released when its body is complete or the actor exits).
struct H3Budget {
  int64_t cap;
  int64_t held;
  std::unordered_map<AlPid<H3Ack>, int64_t> charged;
};

[[nodiscard]] inline H3Budget make_h3budget(int64_t cap, int64_t held, std::unordered_map<AlPid<H3Ack>, int64_t> charged) {
  return H3Budget{std::move(cap), std::move(held), std::move(charged)};
}

struct H3Request;
struct H3Response;
struct H3Server;
struct H3Client;
struct H3Parsed;
struct H3Scan;
struct H3CtlStep;
struct H3QpackBlk;
struct H3QpackEncState;
struct H3QpackCtx;
struct H3Body;
struct H3Budget;
[[nodiscard]] bool pseudo_p(std::string n);
[[nodiscard]] bool req_forbidden(int64_t ft);
[[nodiscard]] H3Scan scan_all(H3Scan sc, std::vector<std::string> cs);
[[nodiscard]] AlSym control_loop(q::Quicconn c, int64_t sid, std::string buf, int64_t off, bool got_settings, AlPid<H3Ctl> owner, bool client, int64_t last);
[[nodiscard]] AlSym drain_until(q::Quicconn c, int64_t sid, int64_t deadline);
[[nodiscard]] std::vector<AlPid<H3Ctl>> remove_pid(std::vector<AlPid<H3Ctl>> ps, AlPid<H3Ctl> p, std::vector<AlPid<H3Ctl>> acc);
[[nodiscard]] AlSym client_ctl_closed(int64_t goaway);
[[nodiscard]] std::optional<H3Response> acr_h3_request_cap(H3Client cl, std::string method, std::string path, std::vector<std::pair<std::string, std::string>> headers, std::string body, int64_t tmo, int64_t max_bytes);
[[nodiscard]] res::Result<H3Response, AlSym> acr_h3_request_cap_result(H3Client cl, std::string method, std::string path, std::vector<std::pair<std::string, std::string>> headers, std::string body, int64_t tmo, int64_t max_bytes);
[[nodiscard]] res::Result<H3Response, AlSym> finish_response(H3Client cl, int64_t sid, std::pair<AlSym, std::string> rr, bool head, int64_t deadline);

/// Encode v with an n-bit prefix; flags supplies the bits above the prefix in the first byte.
[[nodiscard]] std::string qpack_encode_int(int64_t flags, int64_t n, int64_t v) {
  return qp::qpack_encode_int(flags, n, v);
}

/// Decode an n-bit prefix integer at off as (value . next-offset), or nil when truncated/oversized.
[[nodiscard]] std::optional<std::pair<int64_t, int64_t>> qpack_decode_int(std::string s, int64_t off, int64_t n) {
  return qp::qpack_decode_int(s, off, n);
}

/// Number of static table entries (99).
[[nodiscard]] int64_t qpack_static_count() {
  return qp::qpack_static_count();
}

/// Static table entry i as (name . value); i must be 0..98.
[[nodiscard]] std::pair<std::string, std::string> qpack_static_entry(int64_t i) {
  return qp::qpack_static_entry(i);
}

/// Encode a static-only field section (Required Insert Count = 0, Delta Base = 0).
[[nodiscard]] std::string qpack_encode_field_section(std::vector<std::pair<std::string, std::string>> fields) {
  return qp::qpack_encode_field_section_static(fields);
}

/// Decode a static-only field section (rejecting dynamic references and Huffman literals).
[[nodiscard]] std::optional<std::vector<std::pair<std::string, std::string>>> qpack_decode_field_section(std::string s) {
  return qp::qpack_decode_field_section_static(s);
}

/// Value of the first field named name, or "".
[[nodiscard]] std::string h3_header_get(std::vector<std::pair<std::string, std::string>> fs, std::string name) {
  if (al_list_empty(fs)) {
    return "";
  } else if (al_equal(al_head(al_head(fs)), name)) {
    return al_tail(al_head(fs));
  } else {
    return h3_header_get(al_tail(fs), name);
  }
}

/// Encode a varint the library produced itself; an out-of-range value is a bug.
// local
[[nodiscard]] std::string vlq(int64_t v) {
  const auto e = q::quic_vlq_encode(v);
  if (al_is_null(e)) {
    throw std::runtime_error(al_str("acr_h3: varint out of range"));
  } else {
    return e;
  }
}

/// Encode SETTINGS identifier/value pairs.
// local
[[nodiscard]] std::string enc_settings(std::vector<std::pair<int64_t, int64_t>> ps, std::vector<std::string> acc) {
  if (al_list_empty(ps)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return enc_settings(
      al_tail(ps),
      al_cons(al_cat(vlq(al_head(al_head(ps))), vlq(al_tail(al_head(ps)))), acc)
    );
  }
}

/// Frame type and payload of a frame.
// local
[[nodiscard]] std::pair<int64_t, std::string> frame_parts(H3Frame f) {
  const auto xar_m = f;
  if (const auto* xar_v = std::get_if<H3Data>(&xar_m)) {
    const auto d = xar_v->data;
    return std::pair<int64_t, std::string>{int64_t{0}, d};
  }
  if (const auto* xar_v = std::get_if<H3Headers>(&xar_m)) {
    const auto b = xar_v->block;
    return std::pair<int64_t, std::string>{int64_t{1}, b};
  }
  if (const auto* xar_v = std::get_if<H3Settings>(&xar_m)) {
    const auto ps = xar_v->pairs;
    return std::pair<int64_t, std::string>{int64_t{4}, enc_settings(ps, {})};
  }
  if (const auto* xar_v = std::get_if<H3Goaway>(&xar_m)) {
    const auto id = xar_v->id;
    return std::pair<int64_t, std::string>{int64_t{7}, vlq(id)};
  }
  if (const auto* xar_v = std::get_if<H3CancelPush>(&xar_m)) {
    const auto id = xar_v->id;
    return std::pair<int64_t, std::string>{int64_t{3}, vlq(id)};
  }
  if (const auto* xar_v = std::get_if<H3MaxPushId>(&xar_m)) {
    const auto id = xar_v->id;
    return std::pair<int64_t, std::string>{int64_t{13}, vlq(id)};
  }
  if (const auto* xar_v = std::get_if<H3Unknown>(&xar_m)) {
    const auto ft = xar_v->ftype;
    const auto p = xar_v->payload;
    return std::pair<int64_t, std::string>{ft, p};
  }
  return {};
}

/// Wire encoding: type varint, length varint, payload.
[[nodiscard]] std::string h3_encode_frame(H3Frame f) {
  const auto p = frame_parts(f);
  return al_cat(vlq(al_head(p)), vlq(al_len(al_tail(p))), al_tail(p));
}

/// Append type varint, length varint, and payload of each frame into a single reversed chunk list.
// local
[[nodiscard]] std::vector<std::string> h3_enc_parts(std::vector<H3Frame> fs, std::vector<std::string> acc) {
  if (al_list_empty(fs)) {
    return al_reverse(acc);
  } else {
    const auto p = frame_parts(al_head(fs));
    return h3_enc_parts(
      al_tail(fs),
      al_cons(al_tail(p), al_cons(vlq(al_len(al_tail(p))), al_cons(vlq(al_head(p)), acc)))
    );
  }
}

/// Concatenated wire encoding of several frames in a single bytes-concat allocation.
[[nodiscard]] std::string h3_encode_frames(std::vector<H3Frame> fs) {
  if (al_list_empty(fs)) {
    return "";
  } else {
    return al_bytes_concat(h3_enc_parts(fs, {}));
  }
}

/// True for identifiers reserved for greasing (0x1f * N + 0x21).
// local
[[nodiscard]] bool reserved_id(int64_t v) {
  return ((v >= int64_t{33}) && (al_mod(al_fx_sub(v, int64_t{33}), int64_t{31}) == int64_t{0}));
}

/// True when a SETTINGS payload is a complete list of pairs with no duplicate and no HTTP/2-only ids;
/// seen ids live in a map so the duplicate check stays linear.
// local
[[nodiscard]] bool settings_valid(std::string s, int64_t off, std::unordered_map<int64_t, bool> seen) {
  if (off >= al_len(s)) {
    return true;
  } else {
    const auto k = q::quic_vlq_decode(s, off);
    if (al_is_null(k)) {
      return false;
    } else {
      const auto v = q::quic_vlq_decode(s, al_tail(k));
      if (al_is_null(v)) {
        return false;
      } else if ((al_head(k) == int64_t{0}) || ((al_head(k) >= int64_t{2}) && (al_head(k) <= int64_t{5}))) {
        return false;
      } else if (al_has(seen, al_head(k))) {
        return false;
      } else {
        return settings_valid(s, al_tail(v), al_put(seen, al_head(k), true));
      }
    }
  }
}

/// Bind adjacent QUIC varint results without attempting the second read when the first fails.
// macro
[[nodiscard]] AlVal with_vlq_pair(auto names, auto s, auto off, const std::vector<AlVal>& body) {
  const auto fst = al_head(names);
  const auto snd = al_head(al_tail(names));
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(al_unquote(fst), sexp(al_sym("q/quic-vlq-decode"), al_unquote(s), al_unquote(off))),
      sexp(
        al_unquote(snd),
        sexp(
          al_sym("if"),
          sexp(al_sym("null"), al_unquote(fst)),
          nullptr,
          sexp(al_sym("q/quic-vlq-decode"), al_unquote(s), sexp(al_sym("cdr"), al_unquote(fst)))
        )
      )
    ),
    al_unquote_splice(body)
  ));
}

/// Decode the pairs of a validated SETTINGS payload.
// local
[[nodiscard]] std::vector<std::pair<int64_t, int64_t>> dec_settings(std::string s, int64_t off, std::vector<std::pair<int64_t, int64_t>> acc) {
  return with_vlq_pair(
    k(v),
    s,
    off,
    al_if((al_is_null(k) || al_is_null(v)), [&]() { return al_reverse(acc); }, [&]() { return dec_settings(s, al_tail(v), al_cons(al_cons(al_head(k), al_head(v)), acc)); })
  );
}

/// Decode a payload that must be exactly one varint.
// local
[[nodiscard]] int64_t dec_one(std::string p) {
  const auto r = q::quic_vlq_decode(p, int64_t{0});
  if ((!al_is_null(r)) && (al_tail(r) == al_len(p))) {
    return al_head(r);
  } else {
    return int64_t{-1};
  }
}

/// Build a frame of type ft from its payload; nil for malformed payloads, PUSH_PROMISE and HTTP/2 types.
// local
[[nodiscard]] std::optional<H3Frame> make_frame(int64_t ft, std::string p) {
  if (ft == int64_t{0}) {
    return H3Data{p};
  } else if (ft == int64_t{1}) {
    return H3Headers{p};
  } else if (ft == int64_t{4}) {
    if (settings_valid(p, int64_t{0}, {})) {
      return H3Settings{dec_settings(p, int64_t{0}, {})};
    } else {
      return std::nullopt;
    }
  } else if ((ft == int64_t{3}) || (ft == int64_t{7}) || (ft == int64_t{13})) {
    const auto v = dec_one(p);
    if (v < int64_t{0}) {
      return std::nullopt;
    } else if (ft == int64_t{3}) {
      return H3CancelPush{v};
    } else if (ft == int64_t{7}) {
      return H3Goaway{v};
    } else {
      return H3MaxPushId{v};
    }
  } else if ((ft == int64_t{2}) ||
    (ft == int64_t{5}) ||
    (ft == int64_t{6}) ||
    (ft == int64_t{8}) ||
    (ft == int64_t{9})) {
    return std::nullopt;
  } else {
    return H3Unknown{ft, p};
  }
}

/// Status of the frame at off: 1 complete, 0 incomplete, -1 malformed (a varint that does not decode
/// although 8 bytes are present); bounds use subtraction so a huge length cannot wrap.
// local
[[nodiscard]] int64_t frame_status(std::string s, int64_t off) {
  const auto t1 = q::quic_vlq_decode(s, off);
  if (al_is_null(t1)) {
    if (int64_t{8} <= al_fx_sub(al_len(s), off)) {
      return int64_t{-1};
    } else {
      return int64_t{0};
    }
  } else {
    const auto l1 = q::quic_vlq_decode(s, al_tail(t1));
    if (al_is_null(l1)) {
      if (int64_t{8} <= al_fx_sub(al_len(s), al_tail(t1))) {
        return int64_t{-1};
      } else {
        return int64_t{0};
      }
    } else if ((al_head(l1) < int64_t{0}) || (al_head(l1) > al_fx_sub(al_len(s), al_tail(l1)))) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  }
}

/// Decode the complete frame at off as (frame . next).
// local
[[nodiscard]] std::optional<std::pair<H3Frame, int64_t>> frame_at(std::string s, int64_t off) {
  return with_vlq_pair(
    t1(l1),
    s,
    off,
    [&]() -> AlVal {
      if (al_is_null(t1) || al_is_null(l1)) {
        return nullptr;
      } else {
        const auto p0 = al_tail(l1);
        const auto n = al_head(l1);
        const auto f = al_if(((n < int64_t{0}) || (n > al_fx_sub(al_len(s), p0))), [&]() { return nullptr; }, [&]() { return make_frame(al_head(t1), al_sub(s, p0, al_fx_add(p0, n))); });
        if (al_is_null(f)) {
          return nullptr;
        } else {
          return al_cons(f, al_fx_add(p0, n));
        }
      }
    }()
  );
}

/// Decode every frame in a complete buffer.
// local
[[nodiscard]] std::optional<std::vector<H3Frame>> dec_frames(std::string s, int64_t off, std::vector<H3Frame> acc) {
  if (off >= al_len(s)) {
    return al_reverse(acc);
  } else {
    const auto r = frame_at(s, off);
    if (al_is_null(r)) {
      return std::nullopt;
    } else {
      return dec_frames(s, al_tail(r), al_cons(al_head(r), acc));
    }
  }
}

/// Decode a complete sequence of frames (a finished request or response stream), or nil.
[[nodiscard]] std::optional<std::vector<H3Frame>> h3_decode_frames(std::string s) {
  return dec_frames(s, int64_t{0}, {});
}

/// Our SETTINGS: QPACK table capacity & blocked stream cap, 64 KiB field sections, plus one grease pair.
// local
[[nodiscard]] H3Frame our_settings(int64_t qcap, int64_t qblocked) {
  return H3Settings{std::vector<std::pair<int64_t, int64_t>>{
    al_cons(int64_t{1}, qcap),
    al_cons(int64_t{7}, qblocked),
    al_cons(int64_t{6}, int64_t{65536}),
    al_cons(int64_t{64}, int64_t{7}),
  }};
}

/// Control stream preface: stream type 0x00, SETTINGS, then a reserved frame receivers must skip.
// local
[[nodiscard]] std::string control_preface(int64_t qcap, int64_t qblocked) {
  return al_cat(al_bytes_byte(int64_t{0}), h3_encode_frame(our_settings(qcap, qblocked)), h3_encode_frame(H3Unknown{int64_t{33}, "grease"}));
}

/// Lowercase ASCII header names (RFC 9114 Section 4.2 requires lowercase field names).
// local
[[nodiscard]] std::string lower_loop(std::string s, int64_t i, std::vector<std::string> acc) {
  if (i >= al_len(s)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto c = al_at(s, i);
    return lower_loop(
      s,
      al_fx_add(i, int64_t{1}),
      al_cons(al_bytes_byte(al_if(((c >= int64_t{65}) && (c <= int64_t{90})), [&]() { return al_fx_add(c, int64_t{32}); }, [&]() { return c; })), acc)
    );
  }
}

/// Lowercase every header name.
// local
[[nodiscard]] std::vector<std::pair<std::string, std::string>> lower_headers(std::vector<std::pair<std::string, std::string>> hs, std::vector<std::pair<std::string, std::string>> acc) {
  if (al_list_empty(hs)) {
    return al_reverse(acc);
  } else {
    return lower_headers(
      al_tail(hs),
      al_cons(al_cons(lower_loop(al_head(al_head(hs)), int64_t{0}, {}), al_tail(al_head(hs))), acc)
    );
  }
}

/// True for an RFC 9110 tchar that may appear in an HTTP/3 field name: lowercase letters, digits and
/// !#$%&'*+-.^_`|~ (uppercase is malformed in HTTP/3, RFC 9114 Section 4.2).
// local
[[nodiscard]] bool tchar_lower(int64_t c) {
  return (((c >= int64_t{97}) && (c <= int64_t{122})) ||
    ((c >= int64_t{48}) && (c <= int64_t{57})) ||
    (c == int64_t{33}) ||
    (c == int64_t{35}) ||
    (c == int64_t{36}) ||
    (c == int64_t{37}) ||
    (c == int64_t{38}) ||
    (c == int64_t{39}) ||
    (c == int64_t{42}) ||
    (c == int64_t{43}) ||
    (c == int64_t{45}) ||
    (c == int64_t{46}) ||
    (c == int64_t{94}) ||
    (c == int64_t{95}) ||
    (c == int64_t{96}) ||
    (c == int64_t{124}) ||
    (c == int64_t{126}));
}

/// True when s[i..] is non-empty and made only of lowercase tchar bytes (an RFC 9110 token).
// local
[[nodiscard]] bool token_lower(std::string s, int64_t i) {
  if (i >= al_len(s)) {
    return (i > int64_t{0});
  } else if (tchar_lower(al_at(s, i))) {
    return token_lower(s, al_fx_add(i, int64_t{1}));
  } else {
    return false;
  }
}

/// True for any RFC 9110 tchar byte (including uppercase letters, used to validate :method).
// local
[[nodiscard]] bool tchar(int64_t c) {
  return (((c >= int64_t{65}) && (c <= int64_t{90})) || tchar_lower(c));
}

/// True when s[i..] is non-empty and made only of RFC 9110 tchar bytes.
// local
[[nodiscard]] bool token_ok(std::string s, int64_t i) {
  if (i >= al_len(s)) {
    return (i > int64_t{0});
  } else if (tchar(al_at(s, i))) {
    return token_ok(s, al_fx_add(i, int64_t{1}));
  } else {
    return false;
  }
}

/// True for an ASCII letter (A-Z or a-z).
// local
[[nodiscard]] bool alpha_p(int64_t c) {
  return (((c >= int64_t{65}) && (c <= int64_t{90})) || ((c >= int64_t{97}) && (c <= int64_t{122})));
}

/// True when s[i..] matches RFC 3986 Section 3.1 scheme tail characters (ALPHA / DIGIT / "+" / "-" / ".").
// local
[[nodiscard]] bool scheme_tail(std::string s, int64_t i) {
  if (i >= al_len(s)) {
    return true;
  } else {
    const auto c = al_at(s, i);
    if (alpha_p(c) ||
      ((c >= int64_t{48}) && (c <= int64_t{57})) ||
      (c == int64_t{43}) ||
      (c == int64_t{45}) ||
      (c == int64_t{46})) {
      return scheme_tail(s, al_fx_add(i, int64_t{1}));
    } else {
      return false;
    }
  }
}

/// True when s is a valid RFC 3986 URI scheme.
// local
[[nodiscard]] bool scheme_ok(std::string s) {
  return ((al_len(s) > int64_t{0}) && alpha_p(al_at_c<0>(s)) && scheme_tail(s, int64_t{1}));
}

/// True when s contains ASCII space or horizontal tab.
// local
[[nodiscard]] bool has_ws(std::string s) {
  return ((al_bytes_find_byte(s, int64_t{0}, int64_t{32}) >= int64_t{0}) ||
    (al_bytes_find_byte(s, int64_t{0}, int64_t{9}) >= int64_t{0}));
}

/// True when s is a well-formed RFC 9114 Section 4.3.1 :authority or host value (non-empty host[:port]).
// local
[[nodiscard]] bool authority_ok(std::string s) {
  return ((al_len(s) > int64_t{0}) && al_truthy(h1x::valid_host_value_p(s)));
}

/// True when validated authority a carries an explicit ":port" suffix (RFC 9114 Section 4.4 CONNECT).
// local
[[nodiscard]] bool has_port_p(std::string a) {
  const auto n = al_len(a);
  if (n == int64_t{0}) {
    return false;
  } else if (al_at_c<0>(a) == int64_t{91}) {
    const auto rb = al_bytes_find_byte(a, int64_t{1}, int64_t{93});
    return ((rb > int64_t{1}) &&
      (al_fx_add(rb, int64_t{2}) < n) &&
      (al_at(a, al_fx_add(rb, int64_t{1})) == int64_t{58}));
  } else {
    return (al_bytes_find_byte(a, int64_t{0}, int64_t{58}) > int64_t{0});
  }
}

/// True when n is a valid field name: a lowercase token, or ':' followed by one for pseudo-headers.
// local
[[nodiscard]] bool name_ok(std::string n) {
  if (pseudo_p(n)) {
    return ((al_len(n) > int64_t{1}) && token_lower(al_sub(n, int64_t{1}, al_len(n)), int64_t{0}));
  } else {
    return token_lower(n, int64_t{0});
  }
}

/// True for a byte allowed in a field value: HTAB, SP, VCHAR or obs-text (RFC 9110 Section 5.5).
// local
[[nodiscard]] bool value_byte(int64_t b) {
  return ((b == int64_t{9}) || ((b >= int64_t{32}) && (b <= int64_t{126})) || (b >= int64_t{128}));
}

/// True when s[i..] holds only field value bytes.
// local
[[nodiscard]] bool value_bytes(std::string s, int64_t i) {
  if (i >= al_len(s)) {
    return true;
  } else if (value_byte(al_at(s, i))) {
    return value_bytes(s, al_fx_add(i, int64_t{1}));
  } else {
    return false;
  }
}

/// True when b is SP or HTAB.
// local
[[nodiscard]] bool ows_byte(int64_t b) {
  return ((b == int64_t{32}) || (b == int64_t{9}));
}

/// True when s is not a valid field-content sequence: a control byte (NUL, CR, LF and other CTLs, DEL)
/// or leading/trailing SP/HTAB makes the field malformed (RFC 9114 Sections 4.2 and 10.3).
// local
[[nodiscard]] bool has_ctl(std::string s) {
  return ((!(value_bytes(s, int64_t{0}))) ||
    ((al_len(s) > int64_t{0}) &&
      (ows_byte(al_at_c<0>(s)) || ows_byte(al_at(s, al_fx_sub(al_len(s), int64_t{1}))))));
}

/// True when field names are lowercase RFC 9110 tokens, every value is valid field-content and every
/// pseudo-header precedes the regular fields.
// local
[[nodiscard]] bool fields_valid(std::vector<std::pair<std::string, std::string>> fs, bool seen_regular) {
  if (al_list_empty(fs)) {
    return true;
  } else {
    const auto n = al_head(al_head(fs));
    const auto pseudo = pseudo_p(n);
    if ((!name_ok(n)) || has_ctl(al_tail(al_head(fs)))) {
      return false;
    } else if (al_truthy(pseudo) && seen_regular) {
      return false;
    } else {
      return fields_valid(al_tail(fs), (seen_regular || (!al_truthy(pseudo))));
    }
  }
}

/// True for a pseudo-header field name (leading colon).
// local
[[nodiscard]] bool pseudo_p(std::string n) {
  return ((al_len(n) > int64_t{0}) && (al_at_c<0>(n) == int64_t{58}));
}

/// True for connection-specific fields that make an HTTP/3 message malformed (RFC 9114 Section 4.2);
/// te is allowed only with the value "trailers".
// local
[[nodiscard]] bool conn_specific(std::string n, std::string v) {
  return (al_equal(n, "connection") ||
    al_equal(n, "keep-alive") ||
    al_equal(n, "proxy-connection") ||
    al_equal(n, "transfer-encoding") ||
    al_equal(n, "upgrade") ||
    (al_equal(n, "te") && (!(al_equal(v, "trailers")))));
}

/// True when every pseudo-header is one of allowed and appears once, no connection-specific field is present,
/// and te: trailers appears at most once (RFC 9114 Sections 4.2 and 4.3).
// local
[[nodiscard]] bool fields_allowed(std::vector<std::pair<std::string, std::string>> fs, std::vector<std::string> allowed, std::vector<std::string> seen) {
  if (al_list_empty(fs)) {
    return true;
  } else {
    const auto n = al_head(al_head(fs));
    if (conn_specific(n, al_tail(al_head(fs)))) {
      return false;
    } else if (al_equal(n, "te")) {
      if (!(al_is_null(al_member("te", seen)))) {
        return false;
      } else {
        return fields_allowed(al_tail(fs), allowed, al_cons("te", seen));
      }
    } else if (pseudo_p(n)) {
      if (al_is_null(al_member(n, allowed)) || (!(al_is_null(al_member(n, seen))))) {
        return false;
      } else {
        return fields_allowed(al_tail(fs), allowed, al_cons(n, seen));
      }
    } else {
      return fields_allowed(al_tail(fs), allowed, seen);
    }
  }
}

/// Number of fields named name.
// local
[[nodiscard]] int64_t count_field(std::vector<std::pair<std::string, std::string>> fs, std::string name, int64_t acc) {
  if (al_list_empty(fs)) {
    return acc;
  } else {
    return count_field(
      al_tail(fs),
      name,
      al_if(al_equal(al_head(al_head(fs)), name), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// True when :authority and host headers (when present) are valid and consistent (RFC 9114 Section 4.3.1).
// local
[[nodiscard]] bool host_authority_ok(std::vector<std::pair<std::string, std::string>> fs) {
  const auto ac = count_field(fs, ":authority", int64_t{0});
  const auto hc = count_field(fs, "host", int64_t{0});
  const auto au = h3_header_get(fs, ":authority");
  const auto ho = h3_header_get(fs, "host");
  return ((hc <= int64_t{1}) &&
    ((ac == int64_t{0}) || authority_ok(au)) &&
    ((hc == int64_t{0}) ||
      (authority_ok(ho) &&
        ((ac == int64_t{0}) ||
          al_equal(lower_loop(au, int64_t{0}, {}), lower_loop(ho, int64_t{0}, {}))))));
}

/// True when :path is valid for the request scheme and method (RFC 9114 Section 4.3.1).
// local
[[nodiscard]] bool path_ok(std::string m, std::string sc, std::string p) {
  const auto sl = lower_loop(sc, int64_t{0}, {});
  return ((al_len(p) > int64_t{0}) &&
    (!has_ws(p)) &&
    ((!(al_equal(sl, "http") || al_equal(sl, "https"))) ||
      (al_at_c<0>(p) == int64_t{47}) ||
      (al_equal(m, "OPTIONS") && al_equal(p, "*"))));
}

/// True for a well-formed request header section: valid names/values, only request pseudo-headers, each at
/// most once, valid :method token, consistent :authority/host, and :scheme plus :path for every method but CONNECT.
// local
[[nodiscard]] bool request_fields_ok(std::vector<std::pair<std::string, std::string>> fs) {
  const auto m = h3_header_get(fs, ":method");
  const auto sc = h3_header_get(fs, ":scheme");
  const auto p = h3_header_get(fs, ":path");
  return (fields_valid(fs, false) &&
    fields_allowed(
      fs,
      std::vector<std::string>{":method", ":scheme", ":authority", ":path"},
      {}
    ) &&
    token_ok(m, int64_t{0}) &&
    host_authority_ok(fs) &&
    al_truthy([&]() -> AlVal {
      if (al_equal(m, "CONNECT")) {
        return ((count_field(fs, ":scheme", int64_t{0}) == int64_t{0}) &&
          (count_field(fs, ":path", int64_t{0}) == int64_t{0}) &&
          (count_field(fs, ":authority", int64_t{0}) == int64_t{1}) &&
          has_port_p(h3_header_get(fs, ":authority")));
      } else {
        return (scheme_ok(sc) && path_ok(m, sc, p));
      }
    }()));
}

/// True for a well-formed response header section: valid names and exactly one :status pseudo-header.
// local
[[nodiscard]] bool response_fields_ok(std::vector<std::pair<std::string, std::string>> fs) {
  return (fields_valid(fs, false) &&
    fields_allowed(fs, std::vector<std::string>{":status"}, {}) &&
    (count_field(fs, ":status", int64_t{0}) == int64_t{1}));
}

/// True when a decoded trailer section is well formed: valid names, no pseudo-headers, no
/// connection-specific fields, and no forbidden framing/routing trailers (RFC 9114 Section 4.1, RFC 9110 Section 6.5.1).
// local
[[nodiscard]] bool trailers_fields_ok(std::optional<std::vector<std::pair<std::string, std::string>>> fs) {
  return ((!al_list_empty(fs)) &&
    fields_valid((*fs), false) &&
    fields_allowed((*fs), {}, {}) &&
    (count_field((*fs), "content-length", int64_t{0}) == int64_t{0}) &&
    (count_field((*fs), "host", int64_t{0}) == int64_t{0}) &&
    (count_field((*fs), "te", int64_t{0}) == int64_t{0}));
}

/// Regular (non-pseudo) fields in order.
// local
[[nodiscard]] std::vector<std::pair<std::string, std::string>> regular_fields(std::vector<std::pair<std::string, std::string>> fs, std::vector<std::pair<std::string, std::string>> acc) {
  if (al_list_empty(fs)) {
    return al_reverse(acc);
  } else {
    return regular_fields(
      al_tail(fs),
      al_if(pseudo_p(al_head(al_head(fs))), [&]() { return acc; }, [&]() { return al_cons(al_head(fs), acc); })
    );
  }
}

/// Split DATA bodies into frames of at most 16 KiB (zero-copy fast path for <= 16 KiB).
// local
[[nodiscard]] std::vector<H3Frame> data_frames(std::string body, int64_t off, std::vector<H3Frame> acc) {
  if ((off == int64_t{0}) && (al_len(body) == int64_t{0})) {
    return {};
  } else if ((off == int64_t{0}) && (al_len(body) <= int64_t{16384})) {
    return std::vector<H3Frame>{H3Data{body}};
  } else if (off >= al_len(body)) {
    return al_reverse(acc);
  } else {
    const auto e = al_if((al_fx_add(off, int64_t{16384}) < al_len(body)), [&]() { return al_fx_add(off, int64_t{16384}); }, [&]() { return al_len(body); });
    return data_frames(body, e, al_cons(H3Data{al_sub(body, off, e)}, acc));
  }
}

/// Parse a decimal string of 1..18 digits, or -1.
// local
[[nodiscard]] int64_t parse_dec(std::string s, int64_t i, int64_t acc) {
  if ((al_len(s) == int64_t{0}) || (al_len(s) > int64_t{18})) {
    return int64_t{-1};
  } else if (i >= al_len(s)) {
    return acc;
  } else if ((al_at(s, i) >= int64_t{48}) && (al_at(s, i) <= int64_t{57})) {
    return parse_dec(
      s,
      al_fx_add(i, int64_t{1}),
      al_fx_add(al_fx_mul(acc, int64_t{10}), al_fx_sub(al_at(s, i), int64_t{48}))
    );
  } else {
    return int64_t{-1};
  }
}

/// True when content-length appears at most once with a decimal value that (when check) equals the
/// received body length; duplicate, empty or non-numeric values are malformed.
// local
[[nodiscard]] bool length_ok(std::vector<std::pair<std::string, std::string>> fields, int64_t n, bool check) {
  const auto k = count_field(fields, "content-length", int64_t{0});
  if (k == int64_t{0}) {
    return true;
  } else if (k > int64_t{1}) {
    return false;
  } else {
    const auto v = parse_dec(h3_header_get(fields, "content-length"), int64_t{0}, int64_t{0});
    return ((v >= int64_t{0}) && ((!check) || (v == n)));
  }
}

/// Parse a three-digit :status value in 100..599, or -1.
// local
[[nodiscard]] int64_t parse_status(std::string s) {
  if (!(al_len(s) == int64_t{3})) {
    return int64_t{-1};
  } else {
    const auto a = al_fx_sub(al_at_c<0>(s), int64_t{48});
    const auto b = al_fx_sub(al_at_c<1>(s), int64_t{48});
    const auto c = al_fx_sub(al_at_c<2>(s), int64_t{48});
    if ((a < int64_t{1}) ||
      (a > int64_t{5}) ||
      (b < int64_t{0}) ||
      (b > int64_t{9}) ||
      (c < int64_t{0}) ||
      (c > int64_t{9})) {
      return int64_t{-1};
    } else {
      return al_fx_add(al_fx_mul(a, int64_t{100}), al_fx_add(al_fx_mul(b, int64_t{10}), c));
    }
  }
}

/// Bound work on frames that make no progress on headers or body bytes.
// local
[[nodiscard]] int64_t ignorable_frame_limit() {
  return int64_t{8192};
}

/// Maximum interim 1xx HEADERS frames accepted on one response stream (matches HTTP/1.1).
// local
[[nodiscard]] int64_t interim_limit() {
  return int64_t{8};
}

/// Charge empty DATA and extensions only, after checking for forbidden frame types.
// local
[[nodiscard]] bool ignorable_frame(int64_t ft, int64_t n) {
  if (ft == int64_t{0}) {
    return (n == int64_t{0});
  } else {
    return (!(ft == int64_t{1}));
  }
}

/// Connection-level error for a prohibited type or truncated frame header/payload.
// local
[[nodiscard]] int64_t message_frame_error(int64_t ft, bool valid, bool response) {
  if (ft == int64_t{5}) {
    if (response) {
      return int64_t{264};
    } else {
      return int64_t{261};
    }
  } else if (req_forbidden(ft)) {
    return int64_t{261};
  } else if (!valid) {
    return int64_t{262};
  } else {
    return int64_t{0};
  }
}

/// Verify initial headers. A valid interim response has status 1 until final headers arrive.
// local
[[nodiscard]] int64_t message_status(std::vector<std::pair<std::string, std::string>> fs, bool response) {
  if (al_list_empty(fs)) {
    return int64_t{-1};
  } else if (!response) {
    if (request_fields_ok(fs)) {
      return int64_t{0};
    } else {
      return int64_t{-1};
    }
  } else if (!response_fields_ok(fs)) {
    return int64_t{-1};
  } else {
    const auto st = parse_status(h3_header_get(fs, ":status"));
    if ((st < int64_t{0}) || (st == int64_t{101})) {
      return int64_t{-1};
    } else if (st >= int64_t{200}) {
      return st;
    } else if ((count_field(fs, "content-length", int64_t{0}) > int64_t{0}) ||
      (count_field(fs, "transfer-encoding", int64_t{0}) > int64_t{0})) {
      return int64_t{-1};
    } else {
      return int64_t{1};
    }
  }
}

/// Static QPACK field-section decoder adapter returning (fields . timed-out).
// local
[[nodiscard]] std::pair<std::optional<std::vector<std::pair<std::string, std::string>>>, bool> decode_static(std::string blk) {
  return std::pair<std::optional<std::vector<std::pair<std::string, std::string>>>, bool>{qpack_decode_field_section(blk), nullptr};
}

/// Assemble DATA in an affine, growing buffer, with no per-frame slices or retained list cells.
/// Negative status (-1 malformed, -2 QPACK timeout) still checks frame envelopes but stops collecting payloads.
// local
// effects: !e
// !unique: body: !strbuf
[[nodiscard]] H3Parsed message_loop(std::string wire, int64_t off, int64_t left, int64_t interim, bool response, std::function<std::pair<std::optional<std::vector<std::pair<std::string, std::string>>>, bool>(std::string)> decode, std::vector<std::pair<std::string, std::string>> fs, int64_t st, Strbuf body, bool trailers) {
  if (off == al_len(wire)) {
    return make_h3parsed(
      ((st == int64_t{-2}) ? int64_t{-1} : int64_t{0}),
      fs,
      st,
      al_if((st < int64_t{0}), [&]() { return ""; }, [&]() { return strbuf_to_str(body); })
    );
  } else {
    const auto size = al_len(wire);
    const auto type_ok = qw::vlq_ok(wire, off, size);
    const auto ft = al_if(al_truthy(type_ok), [&]() { return qw::vlq_at(wire, off); }, [&]() { return int64_t{-1}; });
    const auto lo = al_if(al_truthy(type_ok), [&]() { return al_fx_add(off, qw::vlq_size_at(wire, off)); }, [&]() { return off; });
    const auto len_ok = al_and(type_ok, [&]() -> AlVal { return qw::vlq_ok(wire, lo, size); });
    const auto p = al_if(al_truthy(len_ok), [&]() { return al_fx_add(lo, qw::vlq_size_at(wire, lo)); }, [&]() { return off; });
    const auto n = al_if(al_truthy(len_ok), [&]() { return qw::vlq_at(wire, lo); }, [&]() { return int64_t{0}; });
    const auto rem = al_if(ignorable_frame(ft, n), [&]() { return al_fx_sub(left, int64_t{1}); }, [&]() { return left; });
    const auto err = message_frame_error(ft, (al_truthy(len_ok) && (n <= al_fx_sub(size, p))), response);
    const auto end = al_if((err == int64_t{0}), [&]() { return al_fx_add(p, n); }, [&]() { return p; });
    if (err > int64_t{0}) {
      return make_h3parsed(err, nullptr, int64_t{-1}, "");
    } else if (rem < int64_t{0}) {
      return make_h3parsed(int64_t{0}, nullptr, int64_t{-1}, "");
    } else if (st < int64_t{0}) {
      return message_loop(wire, end, rem, interim, response, decode, {}, st, body, false);
    } else if (ft == int64_t{0}) {
      if (al_list_empty(fs) || trailers) {
        return message_loop(wire, end, rem, interim, response, decode, {}, int64_t{-1}, body, false);
      } else if (n == int64_t{0}) {
        return message_loop(wire, end, rem, interim, response, decode, fs, st, body, false);
      } else {
        return message_loop(
          wire,
          end,
          rem,
          interim,
          response,
          decode,
          fs,
          st,
          strbuf_push_slice_bang(body, wire, p, end),
          false
        );
      }
    } else if (ft == int64_t{1}) {
      if (al_list_empty(fs)) {
        const auto dec = decode(al_sub(wire, p, end));
        const auto fields = al_head(dec);
        const auto status = al_if(al_truthy(al_tail(dec)), [&]() { return int64_t{-2}; }, [&]() { return message_status(fields, response); });
        if ((status == int64_t{1}) && (interim >= interim_limit())) {
          return make_h3parsed(int64_t{0}, nullptr, int64_t{-1}, "");
        } else {
          return message_loop(
            wire,
            end,
            rem,
            al_if((status == int64_t{1}), [&]() { return al_fx_add(interim, int64_t{1}); }, [&]() { return interim; }),
            response,
            decode,
            al_if(((status < int64_t{0}) || (status == int64_t{1})), [&]() { return nullptr; }, [&]() { return fields; }),
            status,
            body,
            false
          );
        }
      } else if (!trailers) {
        const auto dec = decode(al_sub(wire, p, end));
        if (al_truthy(al_tail(dec))) {
          return message_loop(wire, end, rem, interim, response, decode, {}, int64_t{-2}, body, false);
        } else if (trailers_fields_ok(al_head(dec))) {
          return message_loop(wire, end, rem, interim, response, decode, fs, st, body, true);
        } else {
          return message_loop(wire, end, rem, interim, response, decode, {}, int64_t{-1}, body, false);
        }
      } else {
        return message_loop(wire, end, rem, interim, response, decode, {}, int64_t{-1}, body, false);
      }
    } else {
      return message_loop(wire, end, rem, interim, response, decode, fs, st, body, trailers);
    }
  }
}

/// Build a validated request, checking content-length against the assembled DATA.
// local
[[nodiscard]] std::optional<H3Request> parsed_request(H3Parsed p) {
  const auto fs = p.fields;
  const auto body = p.body;
  if (al_is_null(fs) || (!(length_ok(fs, al_len(body), true)))) {
    return std::nullopt;
  } else {
    return make_h3request(
      h3_header_get(fs, ":method"),
      h3_header_get(fs, ":path"),
      h3_header_get(fs, ":authority"),
      regular_fields(fs, {}),
      body
    );
  }
}

/// Build a final response; HEAD, 204 and 304 forbid content independently of content-length.
// local
[[nodiscard]] std::optional<H3Response> parsed_response(H3Parsed p, bool head) {
  const auto fs = p.fields;
  const auto body = p.body;
  const auto st = p.status;
  const auto no_content = al_or(head, [&]() -> AlVal { return ((st == int64_t{204}) || (st == int64_t{304})); });
  if (al_is_null(fs) ||
    (al_truthy(no_content) && (al_len(body) > int64_t{0})) ||
    (!(length_ok(fs, al_len(body), (!al_truthy(no_content)))))) {
    return std::nullopt;
  } else {
    return make_h3response(st, regular_fields(fs, {}), body);
  }
}

/// Parse a complete request with static QPACK, or nil on malformed or excessive framing.
[[nodiscard]] std::optional<H3Request> h3_parse_request(std::string wire) {
  return parsed_request(
    message_loop(
      wire,
      int64_t{0},
      ignorable_frame_limit(),
      int64_t{0},
      false,
      decode_static,
      {},
      int64_t{0},
      strbuf_new(int64_t{0}),
      false
    )
  );
}

/// Parse a complete response with static QPACK, skipping valid interim responses.
[[nodiscard]] std::optional<H3Response> h3_parse_response(std::string wire, bool head) {
  return parsed_response(
    message_loop(
      wire,
      int64_t{0},
      ignorable_frame_limit(),
      int64_t{0},
      true,
      decode_static,
      {},
      int64_t{0},
      strbuf_new(int64_t{0}),
      false
    ),
    head
  );
}

/// Parse a complete response with a caller-provided QPACK decoder for both headers and trailers.
// effects: !e
[[nodiscard]] std::optional<H3Response> h3_parse_response_with(std::string wire, bool head, std::function<std::optional<std::vector<std::pair<std::string, std::string>>>(std::string)> decode) {
  return parsed_response(
    message_loop(
      wire,
      int64_t{0},
      ignorable_frame_limit(),
      int64_t{0},
      true,
      [=](std::string blk) -> AlVal {
        return al_cons(decode(blk), nullptr);
      },
      {},
      int64_t{0},
      strbuf_new(int64_t{0}),
      false
    ),
    head
  );
}

/// Drop pseudo-headers, content-length, connection-specific, and invalid/CTL-bearing fields so
/// the library-generated message stays well formed and immune to header injection.
// local
[[nodiscard]] std::vector<std::pair<std::string, std::string>> user_headers(std::vector<std::pair<std::string, std::string>> hs, std::vector<std::pair<std::string, std::string>> acc) {
  if (al_list_empty(hs)) {
    return al_reverse(acc);
  } else {
    const auto n = al_head(al_head(hs));
    const auto v = al_tail(al_head(hs));
    return user_headers(
      al_tail(hs),
      [&]() -> AlVal {
        if (pseudo_p(n) ||
          (!name_ok(n)) ||
          has_ctl(v) ||
          al_equal(n, "content-length") ||
          al_equal(n, "te") ||
          conn_specific(n, v)) {
          return acc;
        } else {
          return al_cons(al_head(hs), acc);
        }
      }()
    );
  }
}

/// Response header fields for r. A HEAD response sends no content (RFC 9110 8.6): a strict decimal content-length
/// supplied by the handler is the GET length it reports; without one the body length is used when a body was
/// supplied, and content-length is omitted for an empty body.
// local
[[nodiscard]] std::vector<std::pair<std::string, std::string>> response_fields(H3Response r, bool head) {
  const auto body = r.body;
  const auto st = r.status;
  const auto bare = ((st == int64_t{204}) || (st == int64_t{304}));
  const auto uhs = r.headers;
  const auto hcl = [&]() -> AlVal {
    if (head) {
      return parse_dec(
        h3_header_get(lower_headers(uhs, {}), "content-length"),
        int64_t{0},
        int64_t{0}
      );
    } else {
      return int64_t{-1};
    }
  }();
  const auto cl = [&]() -> AlVal {
    if (al_truthy(bare)) {
      return nullptr;
    } else if (hcl >= int64_t{0}) {
      return al_list(al_cons("content-length", al_str(hcl)));
    } else if (head && (al_len(body) == int64_t{0})) {
      return nullptr;
    } else {
      return al_list(al_cons("content-length", al_str(al_len(body))));
    }
  }();
  if (al_is_null(uhs)) {
    return al_cons(al_cons(":status", al_str(st)), cl);
  } else {
    return al_append(al_append(al_list(al_cons(":status", al_str(st))), user_headers(lower_headers(uhs, {}), {})), cl);
  }
}

/// Wire form of a response using a pre-encoded QPACK header block blk.
// local
[[nodiscard]] std::string response_wire_blk(H3Response r, bool head, std::string blk) {
  const auto st = r.status;
  return h3_encode_frames(al_cons(H3Headers{blk}, al_if((head || (st == int64_t{204}) || (st == int64_t{304})), [&]() { return nullptr; }, [&]() { return data_frames(r.body, int64_t{0}, {}); })));
}

/// Wire form of a response using static-only QPACK encoding.
// local
[[nodiscard]] std::string response_wire(H3Response r, bool head) {
  return response_wire_blk(r, head, qpack_encode_field_section(response_fields(r, head)));
}

/// H3 connection error for the first frame that may not appear on a request stream (RFC 9114 Sections
/// 7.1, 7.2): HTTP/2-only types (0x02, 0x06, 0x08, 0x09) and control-only frames (CANCEL_PUSH,
/// SETTINGS, GOAWAY, MAX_PUSH_ID) are H3_FRAME_UNEXPECTED (261), as is a client's PUSH_PROMISE; a
/// server's PUSH_PROMISE is H3_ID_ERROR (264) since push is never enabled, and a frame truncated by the
/// end of the stream is H3_FRAME_ERROR (262). Budget exhaustion is stream-local, so returns 0.
// local
[[nodiscard]] int64_t request_frame_code(std::string s, int64_t off, bool from_server, int64_t left) {
  if (off == al_len(s)) {
    return int64_t{0};
  } else {
    return with_vlq_pair(
      t1(l1),
      s,
      off,
      [&]() -> AlVal {
        const auto ft = al_if(al_is_null(t1), [&]() { return int64_t{-1}; }, [&]() { return al_head(t1); });
        const auto err = message_frame_error(
          ft,
          ((!al_is_null(l1)) && (al_head(l1) <= al_fx_sub(al_len(s), al_tail(l1)))),
          from_server
        );
        if ((err > int64_t{0}) || al_is_null(l1)) {
          return err;
        } else if (!(ignorable_frame(ft, al_head(l1)))) {
          return request_frame_code(s, al_fx_add(al_tail(l1), al_head(l1)), from_server, left);
        } else if (left == int64_t{0}) {
          return int64_t{0};
        } else {
          return request_frame_code(
            s,
            al_fx_add(al_tail(l1), al_head(l1)),
            from_server,
            al_fx_sub(left, int64_t{1})
          );
        }
      }()
    );
  }
}

/// Frame types never allowed on a request stream (RFC 9114 Section 7.2): reserved HTTP/2 types, SETTINGS,
/// PUSH_PROMISE, GOAWAY and MAX_PUSH_ID.
// local
[[nodiscard]] bool req_forbidden(int64_t ft) {
  return (((ft >= int64_t{2}) && (ft <= int64_t{9})) || (ft == int64_t{13}));
}

/// Test hook: the H3 connection error for a complete request (from-server nil) or response stream, or 0.
[[nodiscard]] int64_t h3_request_frame_check(std::string wire, bool from_server) {
  return request_frame_code(wire, int64_t{0}, from_server, ignorable_frame_limit());
}

/// Advance the response byte counter without per-frame allocations. Only a split header needs copying.
// local
[[nodiscard]] H3Scan scan_chunk_loop(std::string s, int64_t i, int64_t ft, int64_t rem, int64_t n, std::string hb, int64_t left, int64_t hdrs, int64_t phase) {
  if ((i >= al_len(s)) || (ft <= int64_t{-2})) {
    return make_h3scan(ft, rem, n, hb, left, hdrs, phase);
  } else if (rem > int64_t{0}) {
    const auto k = al_if((rem < al_fx_sub(al_len(s), i)), [&]() { return rem; }, [&]() { return al_fx_sub(al_len(s), i); });
    return scan_chunk_loop(
      s,
      al_fx_add(i, k),
      ft,
      al_fx_sub(rem, k),
      al_if((ft == int64_t{0}), [&]() { return al_fx_add(n, k); }, [&]() { return n; }),
      "",
      left,
      hdrs,
      phase
    );
  } else {
    const auto carry = al_len(hb);
    const auto start = ((carry == int64_t{0}) ? i : int64_t{0});
    const auto end = al_if((al_fx_add(i, int64_t{16}) < al_len(s)), [&]() { return al_fx_add(i, int64_t{16}); }, [&]() { return al_len(s); });
    const auto b = al_if((carry == int64_t{0}), [&]() { return s; }, [&]() { return al_cat(hb, al_sub(s, i, end)); });
    const auto type_ok = qw::vlq_ok(b, start, al_len(b));
    const auto ty = al_if(al_truthy(type_ok), [&]() { return qw::vlq_at(b, start); }, [&]() { return int64_t{-1}; });
    const auto lo = al_if(al_truthy(type_ok), [&]() { return al_fx_add(start, qw::vlq_size_at(b, start)); }, [&]() { return start; });
    const auto len_ok = al_and(type_ok, [&]() -> AlVal { return qw::vlq_ok(b, lo, al_len(b)); });
    if (req_forbidden(ty) || ((!al_truthy(len_ok)) && (al_fx_sub(al_len(b), lo) >= int64_t{8}))) {
      return make_h3scan(int64_t{-2}, int64_t{0}, n, "", left, hdrs, phase);
    } else if (al_truthy(len_ok)) {
      const auto next = al_fx_add(lo, qw::vlq_size_at(b, lo));
      const auto size = qw::vlq_at(b, lo);
      const auto slots = al_if(ignorable_frame(ty, size), [&]() { return al_fx_sub(left, int64_t{1}); }, [&]() { return left; });
      const auto hdr_over = [&]() -> AlVal {
        if (ty == int64_t{1}) {
          if (phase == int64_t{0}) {
            return (hdrs >= al_fx_add(interim_limit(), int64_t{2}));
          } else if (phase == int64_t{1}) {
            return nullptr;
          } else {
            return true;
          }
        } else if ((ty == int64_t{0}) && (phase == int64_t{0})) {
          return (hdrs > al_fx_add(interim_limit(), int64_t{1}));
        } else {
          return nullptr;
        }
      }();
      const auto nhdrs = al_if((ty == int64_t{1}), [&]() { return al_fx_add(hdrs, int64_t{1}); }, [&]() { return hdrs; });
      const auto nphase = [&]() -> AlVal {
        if ((ty == int64_t{1}) && (phase == int64_t{1})) {
          return int64_t{2};
        } else if ((ty == int64_t{0}) && (phase == int64_t{0}) && (hdrs > int64_t{0})) {
          return int64_t{1};
        } else {
          return phase;
        }
      }();
      if ((slots < int64_t{0}) || al_truthy(hdr_over)) {
        return make_h3scan(int64_t{-3}, int64_t{0}, n, "", int64_t{0}, nhdrs, nphase);
      } else {
        return scan_chunk_loop(
          s,
          al_if((carry == int64_t{0}), [&]() { return next; }, [&]() { return al_fx_add(i, al_fx_sub(next, carry)); }),
          ty,
          size,
          n,
          "",
          slots,
          nhdrs,
          nphase
        );
      }
    } else {
      return make_h3scan(ft, int64_t{0}, n, al_cat(hb, al_sub(s, i, al_len(s))), left, hdrs, phase);
    }
  }
}

/// Count DATA while receiving, so over-cap responses can be refused before FIN.
// local
[[nodiscard]] H3Scan scan_chunk(H3Scan sc, std::string s, int64_t i) {
  return scan_chunk_loop(s, i, sc.ft, sc.rem, sc.data, sc.hb, sc.left, sc.hdrs, sc.phase);
}

/// Test hook: DATA bytes counted across chunks, -1 for a bad header, or -2 for frame-budget exhaustion.
[[nodiscard]] int64_t h3_scan_data_bytes(std::vector<std::string> chunks) {
  const auto sc = scan_all(
    make_h3scan(
      int64_t{-1},
      int64_t{0},
      int64_t{0},
      "",
      ignorable_frame_limit(),
      int64_t{0},
      int64_t{0}
    ),
    chunks
  );
  const auto ft = sc.ft;
  if (ft == int64_t{-3}) {
    return int64_t{-2};
  } else if (ft == int64_t{-2}) {
    return int64_t{-1};
  } else {
    return sc.data;
  }
}

/// Scan every chunk in order.
// local
[[nodiscard]] H3Scan scan_all(H3Scan sc, std::vector<std::string> cs) {
  if (al_list_empty(cs)) {
    return sc;
  } else {
    return scan_all(scan_chunk(sc, al_head(cs), int64_t{0}), al_tail(cs));
  }
}

/// Scan a response stream as chunks arrive. Pass FIN or bad framing to the final parser but report the
/// ignorable-frame budget, byte caps (64 MiB raw or cap + 128 KiB) and deadline separately.
// local
// effects: (!io !actors)
[[nodiscard]] std::pair<AlSym, std::string> read_response(q::Quicconn c, int64_t sid, std::vector<std::string> acc, int64_t total, H3Scan sc, bool fin, int64_t cap, int64_t deadline) {
  const auto left = al_fx_div(al_fx_sub(deadline, al_sys_time_ns()), int64_t{1000000});
  const auto raw = al_if(((cap >= int64_t{0}) && (cap < al_fx_sub(int64_t{67108864}, int64_t{131072}))), [&]() { return al_fx_add(cap, int64_t{131072}); }, [&]() { return int64_t{67108864}; });
  if (sc.ft == int64_t{-3}) {
    return std::pair<AlSym, std::string>{al_sym("frame-budget"), ""};
  } else if ((!(sc.ft == int64_t{-2})) && ((total > raw) || ((cap >= int64_t{0}) && (sc.data > cap)))) {
    return std::pair<AlSym, std::string>{al_sym("too-large"), ""};
  } else if (fin || (sc.ft == int64_t{-2})) {
    return std::pair<AlSym, std::string>{al_sym("ok"), al_if(al_list_empty(al_tail(acc)), [&]() { return al_head(acc); }, [&]() { return al_bytes_concat(al_reverse(acc)); })};
  } else if (left <= int64_t{0}) {
    return std::pair<AlSym, std::string>{al_sym("timeout"), ""};
  } else {
    const auto r = q::quic_stream_recv(
      c,
      sid,
      al_if((left < int64_t{5000}), [&]() { return left; }, [&]() { return int64_t{5000}; })
    );
    if (al_is_null(r)) {
      return std::pair<AlSym, std::string>{al_sym("transport"), ""};
    } else {
      return read_response(
        c,
        sid,
        al_cons(al_head(r), acc),
        al_fx_add(total, al_len(al_head(r))),
        scan_chunk(sc, al_head(r), int64_t{0}),
        al_truthy(al_tail(r)),
        cap,
        deadline
      );
    }
  }
}

/// Abort only this stream, then drain for up to 10 s to return connection credit and collect the stream state.
// local
// effects: (!io !actors)
[[nodiscard]] bool cancel_stream(q::Quicconn c, int64_t sid, int64_t code) {
  (void)(q::quic_stream_abort(c, sid, code));
  (void)(al_spawn([=]() -> AlVal {
    return drain_until(c, sid, al_fx_add(al_sys_time_ns(), int64_t{10000000000LL}));
  }, nullptr));
  return true;
}

/// Look up setting identifier k in decoded SETTINGS pairs, returning defval when absent.
// local
[[nodiscard]] int64_t setting_val(std::vector<std::pair<int64_t, int64_t>> ps, int64_t k, int64_t defval) {
  if (al_list_empty(ps)) {
    return defval;
  } else if (al_head(al_head(ps)) == k) {
    return al_tail(al_head(ps));
  } else {
    return setting_val(al_tail(ps), k, defval);
  }
}

/// Largest control stream buffer kept while waiting for a frame to complete (64 KiB).
// local
[[nodiscard]] int64_t ctl_buf_max() {
  return int64_t{65536};
}

/// H3 error for a complete control frame at off that failed to decode: malformed SETTINGS is
/// H3_SETTINGS_ERROR, other malformed known frames H3_FRAME_ERROR and reserved HTTP/2 or
/// PUSH_PROMISE types H3_FRAME_UNEXPECTED, all preceded by the SETTINGS-first rule.
// local
[[nodiscard]] int64_t bad_ctl_code(std::string buf, int64_t off, bool got) {
  const auto t1 = q::quic_vlq_decode(buf, off);
  const auto ft = al_if(al_is_null(t1), [&]() { return int64_t{-1}; }, [&]() { return al_head(t1); });
  if (ft == int64_t{4}) {
    if (got) {
      return int64_t{261};
    } else {
      return int64_t{265};
    }
  } else if (!got) {
    return int64_t{266};
  } else if ((ft == int64_t{3}) || (ft == int64_t{7}) || (ft == int64_t{13})) {
    return int64_t{262};
  } else {
    return int64_t{261};
  }
}

/// Declared payload length of the frame at off in buf, or -1 while its header is incomplete.
// local
[[nodiscard]] int64_t declared_len(std::string buf, int64_t off) {
  return with_vlq_pair(
    t1(l1),
    buf,
    off,
    al_if(al_is_null(l1), [&]() { return int64_t{-1}; }, [&]() { return al_head(l1); })
  );
}

/// Apply the control stream rules (RFC 9114 Sections 5.2, 6.2.1, 7.2, 9) to the frame at off in buf.
// local
[[nodiscard]] H3CtlStep control_next(std::string buf, int64_t off, bool got, bool client, int64_t last) {
  const auto st = frame_status(buf, off);
  if (st < int64_t{0}) {
    return make_h3ctlstep(int64_t{262}, int64_t{0}, int64_t{-1}, nullptr, int64_t{0}, int64_t{0});
  } else if (declared_len(buf, off) > ctl_buf_max()) {
    return make_h3ctlstep(int64_t{263}, int64_t{0}, int64_t{-1}, nullptr, int64_t{0}, int64_t{0});
  } else if (st == int64_t{0}) {
    if (al_fx_sub(al_len(buf), off) > al_fx_add(ctl_buf_max(), int64_t{16})) {
      return make_h3ctlstep(int64_t{263}, int64_t{0}, int64_t{-1}, nullptr, int64_t{0}, int64_t{0});
    } else {
      return make_h3ctlstep(int64_t{0}, int64_t{0}, int64_t{-1}, nullptr, int64_t{0}, int64_t{0});
    }
  } else {
    const auto r = frame_at(buf, off);
    if (al_is_null(r)) {
      return make_h3ctlstep(
        bad_ctl_code(buf, off, got),
        int64_t{0},
        int64_t{-1},
        nullptr,
        int64_t{0},
        int64_t{0}
      );
    } else {
      const auto nx = al_tail(r);
      const auto xar_m = al_head(r);
      if (const auto* xar_v = al_get_if<H3Settings>(xar_m)) {
        const auto ps = xar_v->pairs;
        if (got) {
          return make_h3ctlstep(int64_t{261}, int64_t{0}, int64_t{-1}, nullptr, int64_t{0}, int64_t{0});
        } else {
          return make_h3ctlstep(
            int64_t{1},
            nx,
            int64_t{-1},
            true,
            setting_val(ps, int64_t{1}, int64_t{0}),
            setting_val(ps, int64_t{7}, int64_t{0})
          );
        }
      }
      if (const auto* xar_v = al_get_if<H3Goaway>(xar_m)) {
        const auto id = xar_v->id;
        if (!got) {
          return make_h3ctlstep(int64_t{266}, int64_t{0}, int64_t{-1}, nullptr, int64_t{0}, int64_t{0});
        } else if ((client && (!((id & int64_t{3}) == int64_t{0}))) || ((last >= int64_t{0}) && (id > last))) {
          return make_h3ctlstep(int64_t{264}, int64_t{0}, int64_t{-1}, nullptr, int64_t{0}, int64_t{0});
        } else {
          return make_h3ctlstep(int64_t{1}, nx, id, nullptr, int64_t{0}, int64_t{0});
        }
      }
      if (const auto* xar_v = al_get_if<H3Unknown>(xar_m)) {
        (void)xar_v;
        if (got) {
          return make_h3ctlstep(int64_t{1}, nx, int64_t{-1}, nullptr, int64_t{0}, int64_t{0});
        } else {
          return make_h3ctlstep(int64_t{266}, int64_t{0}, int64_t{-1}, nullptr, int64_t{0}, int64_t{0});
        }
      }
      if (const auto* xar_v = al_get_if<H3MaxPushId>(xar_m)) {
        (void)xar_v;
        if (!got) {
          return make_h3ctlstep(int64_t{266}, int64_t{0}, int64_t{-1}, nullptr, int64_t{0}, int64_t{0});
        } else if (client) {
          return make_h3ctlstep(int64_t{261}, int64_t{0}, int64_t{-1}, nullptr, int64_t{0}, int64_t{0});
        } else {
          return make_h3ctlstep(int64_t{1}, nx, int64_t{-1}, nullptr, int64_t{0}, int64_t{0});
        }
      }
      if (const auto* xar_v = al_get_if<H3CancelPush>(xar_m)) {
        (void)xar_v;
        if (got) {
          return make_h3ctlstep(int64_t{1}, nx, int64_t{-1}, nullptr, int64_t{0}, int64_t{0});
        } else {
          return make_h3ctlstep(int64_t{266}, int64_t{0}, int64_t{-1}, nullptr, int64_t{0}, int64_t{0});
        }
      }
      return make_h3ctlstep(
        (got ? int64_t{261} : int64_t{266}),
        int64_t{0},
        int64_t{-1},
        nullptr,
        int64_t{0},
        int64_t{0}
      );
    }
  }
}

/// Fold control-next over buf by offset (zero per-frame copies), returning the first H3 error code or 0.
// local
[[nodiscard]] int64_t ctl_check(std::string buf, int64_t off, bool got, bool client, int64_t last) {
  const auto s = control_next(buf, off, got, client, last);
  if (s.code == int64_t{1}) {
    return ctl_check(
      buf,
      s.next,
      (got || al_truthy(s.settings)),
      client,
      al_if((s.goaway >= int64_t{0}), [&]() { return s.goaway; }, [&]() { return last; })
    );
  } else {
    return s.code;
  }
}

/// Test hook: run the control stream rules a server applies to a client's control stream bytes
/// (after the stream type); returns the H3 error code the connection would close with, or 0.
[[nodiscard]] int64_t h3_control_check(std::string buf) {
  return ctl_check(buf, int64_t{0}, false, false, int64_t{-1});
}

/// Test hook: the control stream rules a client applies to a server's control stream bytes.
[[nodiscard]] int64_t h3_control_check_client(std::string buf) {
  return ctl_check(buf, int64_t{0}, false, true, int64_t{-1});
}

/// H3 error for a new peer unidirectional stream of type ty given the critical types already seen:
/// push streams and duplicate control/QPACK streams are H3_STREAM_CREATION_ERROR (259), else 0.
[[nodiscard]] int64_t h3_uni_check(std::vector<int64_t> claimed, int64_t ty) {
  if (ty == int64_t{1}) {
    return int64_t{259};
  } else if (((ty == int64_t{0}) || (ty == int64_t{2}) || (ty == int64_t{3})) &&
    (!(al_is_null(al_member(ty, claimed))))) {
    return int64_t{259};
  } else {
    return int64_t{0};
  }
}

/// True while the QUIC connection is still open (a closed or vanished connection ends reads quietly).
// local
// effects: (!io !actors)
[[nodiscard]] bool conn_open(q::Quicconn c) {
  const auto st = q::quic_stats(c);
  return ((!al_is_null(st)) && (q::quicstats_state(st) < int64_t{2}));
}

/// A critical stream ended: close with H3_CLOSED_CRITICAL_STREAM unless the connection is already closing.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym critical_closed(q::Quicconn c) {
  if (conn_open(c)) {
    (void)(q::quic_close(c, int64_t{260}, "critical stream closed"));
    return al_sym("error");
  } else {
    return al_sym("closed");
  }
}

/// Bytes required before the leading control frame in buf can decode: exact header + payload length
/// once both QUIC varints arrive, -2 if declared length exceeds ctl-buf-max, or -1 on invalid varint.
// local
[[nodiscard]] int64_t ctl_frame_need(std::string buf) {
  const auto n = al_len(buf);
  if (n == int64_t{0}) {
    return int64_t{2};
  } else {
    const auto t1 = q::quic_vlq_decode(buf, int64_t{0});
    if (al_is_null(t1)) {
      const auto ts = al_shl(int64_t{1}, al_shr(al_at_c<0>(buf), int64_t{6}));
      if (ts > n) {
        return al_fx_add(ts, int64_t{1});
      } else {
        return int64_t{-1};
      }
    } else {
      const auto p1 = al_tail(t1);
      if (p1 >= n) {
        return al_fx_add(p1, int64_t{1});
      } else {
        const auto l1 = q::quic_vlq_decode(buf, p1);
        if (al_is_null(l1)) {
          const auto ls = al_shl(int64_t{1}, al_shr(al_at(buf, p1), int64_t{6}));
          if (al_fx_add(p1, ls) > n) {
            return al_fx_add(p1, ls);
          } else {
            return int64_t{-1};
          }
        } else {
          const auto plen = al_head(l1);
          if (plen > ctl_buf_max()) {
            return int64_t{-2};
          } else {
            return al_fx_add(al_tail(l1), plen);
          }
        }
      }
    }
  }
}

/// Accumulate trickled control-stream chunks in O(1) per arrival without copying until have >= need,
/// then join once and hand the complete frame buffer back to control-loop (prevents O(N^2) buffer copy DoS).
// local
// effects: (!io !actors)
[[nodiscard]] AlSym control_fill(q::Quicconn c, int64_t sid, std::vector<std::string> chunks, int64_t have, int64_t need, bool got_settings, AlPid<H3Ctl> owner, bool client, int64_t last) {
  if (have >= need) {
    const auto joined = [&]() -> AlVal {
      if (al_list_empty(chunks)) {
        return "";
      } else if (al_list_empty(al_tail(chunks))) {
        return al_head(chunks);
      } else {
        return al_bytes_concat(al_reverse(chunks));
      }
    }();
    const auto need2 = ctl_frame_need(joined);
    if (need2 == int64_t{-2}) {
      (void)(q::quic_close(c, int64_t{263}, "control stream error"));
      return al_sym("error");
    } else if ((need2 < int64_t{0}) || (have >= need2)) {
      return control_loop(c, sid, joined, int64_t{0}, got_settings, owner, client, last);
    } else {
      return control_fill(
        c,
        sid,
        std::vector<std::string>{joined},
        have,
        need2,
        got_settings,
        owner,
        client,
        last
      );
    }
  } else {
    const auto r = q::quic_stream_recv(c, sid, int64_t{30000});
    if (al_is_null(r) || al_truthy(al_tail(r))) {
      return critical_closed(c);
    } else if (al_len(al_head(r)) == int64_t{0}) {
      return control_fill(c, sid, chunks, have, need, got_settings, owner, client, last);
    } else {
      const auto ch = al_head(r);
      return control_fill(
        c,
        sid,
        al_cons(ch, chunks),
        al_fx_add(have, al_len(ch)),
        need,
        got_settings,
        owner,
        client,
        last
      );
    }
  }
}

/// Read and act on a peer control stream: SETTINGS first, GOAWAY reported to owner; walks buf by offset
/// and accumulates trickled frames in a chunk list (O(N) copies). Violations close with the H3 error;
/// stream EOF closes with 260.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym control_loop(q::Quicconn c, int64_t sid, std::string buf, int64_t off, bool got_settings, AlPid<H3Ctl> owner, bool client, int64_t last) {
  const auto s = control_next(buf, off, got_settings, client, last);
  const auto code = s.code;
  if (code >= int64_t{256}) {
    (void)(q::quic_close(c, code, "control stream error"));
    return al_sym("error");
  } else if (code == int64_t{1}) {
    if (al_truthy(s.settings)) {
      (void)(al_send(owner, H3PeerSettings{s.qcap, s.qblk}));
    }
    if (s.goaway >= int64_t{0}) {
      (void)(al_send(owner, H3GoawaySeen{s.goaway}));
    }
    return control_loop(
      c,
      sid,
      buf,
      s.next,
      (got_settings || al_truthy(s.settings)),
      owner,
      client,
      al_if((s.goaway >= int64_t{0}), [&]() { return s.goaway; }, [&]() { return last; })
    );
  } else {
    const auto rem = [&]() -> AlVal {
      if (off == int64_t{0}) {
        return buf;
      } else if (off >= al_len(buf)) {
        return "";
      } else {
        return al_sub(buf, off, al_len(buf));
      }
    }();
    const auto rlen = al_len(rem);
    const auto nd0 = ctl_frame_need(rem);
    if (nd0 == int64_t{-2}) {
      (void)(q::quic_close(c, int64_t{263}, "control stream error"));
      return al_sym("error");
    } else {
      const auto need = al_if((nd0 > rlen), [&]() { return nd0; }, [&]() { return al_fx_add(rlen, int64_t{1}); });
      return control_fill(
        c,
        sid,
        al_if((rlen == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(rem); }),
        rlen,
        need,
        got_settings,
        owner,
        client,
        last
      );
    }
  }
}

/// Discard the rest of an unknown unidirectional stream.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym drain_loop(q::Quicconn c, int64_t sid) {
  const auto r = q::quic_stream_recv(c, sid, int64_t{30000});
  if (al_is_null(r) || al_truthy(al_tail(r))) {
    return al_sym("done");
  } else {
    return drain_loop(c, sid);
  }
}

/// Forward QPACK encoder (0x02) or decoder (0x03) stream bytes to owner; closing is H3_CLOSED_CRITICAL_STREAM.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym qpack_uni_loop(q::Quicconn c, int64_t sid, AlPid<H3Ctl> owner, bool is_enc, std::string init) {
  if (al_len(init) > int64_t{0}) {
    (void)(al_send(owner, al_if(is_enc, [&]() { return H3QpackEncBytes{init}; }, [&]() { return H3QpackDecBytes{init}; })));
  }
  const auto r = q::quic_stream_recv(c, sid, int64_t{30000});
  if (al_is_null(r) || al_truthy(al_tail(r))) {
    return critical_closed(c);
  } else {
    return qpack_uni_loop(c, sid, owner, is_enc, al_head(r));
  }
}

/// Ask the connection owner to register a critical stream type; returns the H3 error code (0 = ok,
/// -1 when the owner did not answer).
// local
// effects: (!io !actors)
[[nodiscard]] int64_t claim_type(AlPid<H3Ctl> owner, int64_t ty) {
  const auto tag = al_sys_time_ns();
  (void)(al_send(owner, H3Claim{al_self(), tag, ty}));
  const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
  if (al_is_null(xar_msg)) {
    return int64_t{-1};
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<H3Ok>(xar_m)) {
      const auto tg = xar_v->tag;
      const auto v = xar_v->v;
      if (tg == tag) {
        return v;
      }
    }
    return {};
  }
}

/// Peer unidirectional stream: dispatch on the stream type varint (at most 8 bytes; larger types
/// are unknown and drained); control and QPACK streams are registered with the owner first.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym uni_stream(q::Quicconn c, int64_t sid, AlPid<H3Ctl> owner, std::string buf, bool client) {
  const auto ty = q::quic_vlq_decode(buf, int64_t{0});
  if (al_is_null(ty) && (al_len(buf) >= int64_t{8})) {
    return drain_loop(c, sid);
  } else if (al_is_null(ty)) {
    const auto r = q::quic_stream_recv(c, sid, int64_t{30000});
    if (al_is_null(r) || (al_truthy(al_tail(r)) && (al_len(al_head(r)) == int64_t{0}))) {
      return al_sym("closed");
    } else {
      return uni_stream(c, sid, owner, al_cat(buf, al_head(r)), client);
    }
  } else if (al_head(ty) > int64_t{3}) {
    return drain_loop(c, sid);
  } else {
    const auto code = claim_type(owner, al_head(ty));
    const auto rest = al_sub(buf, al_tail(ty), al_len(buf));
    if (code < int64_t{0}) {
      return al_sym("closed");
    } else if (code > int64_t{0}) {
      (void)(q::quic_close(c, code, "unidirectional stream not allowed"));
      return al_sym("error");
    } else if (al_head(ty) == int64_t{0}) {
      return control_loop(c, sid, rest, int64_t{0}, false, owner, client, int64_t{-1});
    } else if (al_head(ty) == int64_t{2}) {
      return qpack_uni_loop(c, sid, owner, true, rest);
    } else {
      return qpack_uni_loop(c, sid, owner, false, rest);
    }
  }
}

/// Build initial QPACK connection context (enc-tbl stays cap=0 until peer SETTINGS advertises > 0).
// local
[[nodiscard]] H3QpackCtx h3_qpack_new(int64_t local_cap, int64_t local_blk, int64_t enc_sid, int64_t dec_sid) {
  return make_h3qpackctx(
    local_cap,
    local_blk,
    enc_sid,
    dec_sid,
    int64_t{0},
    qp::qpack_table_new(int64_t{0}, int64_t{0}),
    qp::qpack_table_new(local_cap, local_blk),
    nullptr,
    int64_t{0},
    int64_t{0},
    "",
    nullptr
  );
}

/// Open local QPACK encoder (0x02) and decoder (0x03) uni streams when local-cap > 0; returns (enc . dec).
// local
// effects: (!io !actors)
[[nodiscard]] std::pair<int64_t, int64_t> open_qpack_streams(q::Quicconn c, int64_t local_cap) {
  if (local_cap <= int64_t{0}) {
    return std::pair<int64_t, int64_t>{int64_t{-1}, int64_t{-1}};
  } else {
    const auto es = q::quic_open_stream(c, nullptr);
    const auto ds = q::quic_open_stream(c, nullptr);
    if (es >= int64_t{0}) {
      (void)(q::quic_stream_send(c, es, al_bytes_byte(int64_t{2}), nullptr));
    }
    if (ds >= int64_t{0}) {
      (void)(q::quic_stream_send(c, ds, al_bytes_byte(int64_t{3}), nullptr));
    }
    return std::pair<int64_t, int64_t>{es, ds};
  }
}

/// Apply peer's advertised SETTINGS_QPACK_MAX_TABLE_CAPACITY and SETTINGS_QPACK_BLOCKED_STREAMS,
/// preserving peer-max-cap separately from active eff-cap for RFC 9204 Section 3.2.3 MaxEntries.
// local
// effects: (!io !actors)
[[nodiscard]] H3QpackCtx h3_qpack_on_settings(q::Quicconn c, H3QpackCtx qctx, int64_t pcap, int64_t pblk) {
  const auto lcap = qctx.local_cap;
  const auto eff = [&]() -> AlVal {
    if ((lcap <= int64_t{0}) || (pcap <= int64_t{0})) {
      return int64_t{0};
    } else if (lcap < pcap) {
      return lcap;
    } else {
      return pcap;
    }
  }();
  const auto es = qctx.enc_sid;
  if ((eff <= int64_t{0}) || (es < int64_t{0})) {
    return qctx;
  } else {
    const auto t1 = qp::qpack_table_new_encoder(pcap, eff, pblk);
    if (al_is_null(t1)) {
      return qctx;
    } else {
      (void)(q::quic_stream_send(c, es, qp::qpack_enc_set_cap(eff), nullptr));
      return h3qpackctx_with_enc_tbl(qctx, t1);
    }
  }
}

/// Retry blocked QPACK decode waiters after dec-tbl insert-count advances; returns (kept . dec-acked).
// local
// effects: (!io !actors)
[[nodiscard]] std::pair<std::vector<H3QpackBlk>, int64_t> h3_qpack_unblock(q::Quicconn c, int64_t dec_sid, qp::Qpacktable dt, std::vector<H3QpackBlk> ws, std::vector<H3QpackBlk> keep, int64_t dack) {
  if (al_list_empty(ws)) {
    return std::pair<std::vector<H3QpackBlk>, int64_t>{al_reverse(keep), dack};
  } else {
    const auto w = al_head(ws);
    if (w.ric > qp::qpacktable_insert_count(dt)) {
      return h3_qpack_unblock(c, dec_sid, dt, al_tail(ws), al_cons(w, keep), dack);
    } else {
      const auto r = qp::qpack_decode_section_dyn(dt, w.blk);
      if (qp::qpackdecres_status(r) == int64_t{0}) {
        const auto ric = qp::qpackdecres_ric(r);
        const auto ndack = [&]() -> AlVal {
          if ((ric > int64_t{0}) && (dec_sid >= int64_t{0})) {
            (void)(q::quic_stream_send(c, dec_sid, qp::qpack_enc_section_ack(w.sid), nullptr));
            if (ric > dack) {
              return ric;
            } else {
              return dack;
            }
          } else {
            return dack;
          }
        }();
        (void)(al_send(w.reply, H3DecReply{w.tag, qp::qpackdecres_fields(r), int64_t{0}}));
        return h3_qpack_unblock(c, dec_sid, dt, al_tail(ws), keep, ndack);
      } else {
        (void)(q::quic_close(c, int64_t{512}, "QPACK decompression failed"));
        (void)(al_send(w.reply, H3DecReply{w.tag, std::nullopt, int64_t{512}}));
        return h3_qpack_unblock(c, dec_sid, dt, al_tail(ws), keep, dack);
      }
    }
  }
}

/// Maximum bytes buffered for one incomplete QPACK encoder stream instruction (active cap + header overhead).
// local
[[nodiscard]] int64_t h3_qpack_enc_cap(qp::Qpacktable dt) {
  return al_fx_add(qp::qpacktable_cap(dt), int64_t{32});
}

/// Store residual encoder stream bytes into an H3QpackEncState, computing the next byte target or error 513.
// local
[[nodiscard]] H3QpackEncState h3_qpack_enc_store(qp::Qpacktable dt, std::string rest) {
  const auto rlen = al_len(rest);
  if (rlen == int64_t{0}) {
    return make_h3qpackencstate(dt, nullptr, int64_t{0}, int64_t{0}, int64_t{0});
  } else {
    const auto need = qp::qpack_enc_stream_need(dt, rest);
    if ((need < int64_t{0}) || (rlen > h3_qpack_enc_cap(dt))) {
      return make_h3qpackencstate(dt, nullptr, int64_t{0}, int64_t{0}, int64_t{513});
    } else {
      return make_h3qpackencstate(dt, al_list(rest), rlen, need, int64_t{0});
    }
  }
}

/// Advance the encoder stream chunk accumulator by one incoming chunk without quadratic copying.
// local
[[nodiscard]] H3QpackEncState h3_qpack_enc_step(H3QpackEncState st, std::string chunk) {
  const auto clen = al_len(chunk);
  if (st.err > int64_t{0}) {
    return st;
  } else if (clen == int64_t{0}) {
    return st;
  } else {
    const auto dt0 = st.tbl;
    const auto prev = st.chunks;
    const auto chunks1 = al_cons(chunk, prev);
    const auto nbytes = al_fx_add(st.bytes, clen);
    const auto need = st.need;
    if ((need > int64_t{0}) && (nbytes < need)) {
      if (nbytes > h3_qpack_enc_cap(dt0)) {
        return make_h3qpackencstate(dt0, nullptr, int64_t{0}, int64_t{0}, int64_t{513});
      } else {
        return make_h3qpackencstate(dt0, chunks1, nbytes, need, int64_t{0});
      }
    } else {
      const auto buf = al_if(al_is_null(prev), [&]() { return chunk; }, [&]() { return al_bytes_concat(al_reverse(chunks1)); });
      const auto r = qp::qpack_apply_encoder_stream(dt0, buf);
      if (qp::qpackstreamres_err(r) > int64_t{0}) {
        return make_h3qpackencstate(dt0, nullptr, int64_t{0}, int64_t{0}, qp::qpackstreamres_err(r));
      } else {
        return h3_qpack_enc_store(qp::qpackstreamres_tbl(r), qp::qpackstreamres_rest(r));
      }
    }
  }
}

/// Fold chunks through h3-qpack-enc-step, returning (err . (insert-count . chunks-consumed)).
// local
[[nodiscard]] std::pair<int64_t, std::pair<int64_t, int64_t>> h3_qpack_enc_check_loop(H3QpackEncState st, std::vector<std::string> chunks, int64_t n) {
  if (st.err > int64_t{0}) {
    return std::pair<int64_t, std::pair<int64_t, int64_t>>{st.err, al_cons(qp::qpacktable_insert_count(st.tbl), n)};
  } else if (al_list_empty(chunks)) {
    return std::pair<int64_t, std::pair<int64_t, int64_t>>{int64_t{0}, al_cons(qp::qpacktable_insert_count(st.tbl), n)};
  } else {
    return h3_qpack_enc_check_loop(
      h3_qpack_enc_step(st, al_head(chunks)),
      al_tail(chunks),
      al_fx_add(n, int64_t{1})
    );
  }
}

/// Test hook: feed peer QPACK encoder stream chunks through the linear accumulator with decoder max-cap;
/// returns (err . (insert-count . chunks-consumed)) stopping immediately on error 513.
[[nodiscard]] std::pair<int64_t, std::pair<int64_t, int64_t>> h3_qpack_enc_check(int64_t max_cap, std::vector<std::string> chunks) {
  return h3_qpack_enc_check_loop(
    make_h3qpackencstate(
      qp::qpack_table_new(max_cap, int64_t{16}),
      nullptr,
      int64_t{0},
      int64_t{0},
      int64_t{0}
    ),
    chunks,
    int64_t{0}
  );
}

/// Apply incoming peer QPACK encoder stream bytes (0x02), buffering incomplete chunks linearly in a list,
/// waking unblocked streams, and emitting Insert Count Increment for inserts not covered by Section Ack.
// local
// effects: (!io !actors)
[[nodiscard]] H3QpackCtx h3_qpack_on_enc(q::Quicconn c, H3QpackCtx qctx, std::string chunk) {
  const auto dt0 = qctx.dec_tbl;
  const auto st0 = make_h3qpackencstate(dt0, qctx.enc_chunks, qctx.enc_bytes, qctx.enc_need, int64_t{0});
  const auto st1 = h3_qpack_enc_step(st0, chunk);
  if (st1.err > int64_t{0}) {
    (void)(q::quic_close(c, st1.err, "QPACK encoder stream error"));
    return h3qpackctx_with_enc_need(
      h3qpackctx_with_enc_bytes(h3qpackctx_with_enc_chunks(qctx, nullptr), int64_t{0}),
      int64_t{0}
    );
  } else {
    const auto dt2 = st1.tbl;
    const auto ds = qctx.dec_sid;
    const auto dack0 = qctx.dec_acked;
    const auto nic = qp::qpacktable_insert_count(dt2);
    const auto ub = al_if((al_is_null(qctx.blocked) || (nic == qp::qpacktable_insert_count(dt0))), [&]() { return al_cons(qctx.blocked, dack0); }, [&]() { return h3_qpack_unblock(c, ds, dt2, qctx.blocked, {}, dack0); });
    const auto rem = al_head(ub);
    const auto dack1 = al_tail(ub);
    const auto dack2 = [&]() -> AlVal {
      if ((nic > dack1) && (ds >= int64_t{0})) {
        (void)(q::quic_stream_send(c, ds, qp::qpack_enc_ic_inc(al_fx_sub(nic, dack1)), nullptr));
        return nic;
      } else {
        return dack1;
      }
    }();
    return h3qpackctx_with_dec_acked(
      h3qpackctx_with_blocked(
        h3qpackctx_with_enc_need(
          h3qpackctx_with_enc_bytes(
            h3qpackctx_with_enc_chunks(h3qpackctx_with_dec_tbl(qctx, dt2), st1.chunks),
            st1.bytes
          ),
          st1.need
        ),
        rem
      ),
      dack2
    );
  }
}

/// Apply incoming peer QPACK decoder stream bytes (0x03).
// local
// effects: (!io !actors)
[[nodiscard]] H3QpackCtx h3_qpack_on_dec(q::Quicconn c, H3QpackCtx qctx, std::string chunk) {
  const auto buf = al_if((al_len(qctx.dec_buf) == int64_t{0}), [&]() { return chunk; }, [&]() { return al_cat(qctx.dec_buf, chunk); });
  const auto r = qp::qpack_apply_decoder_stream(qctx.enc_tbl, buf);
  if (qp::qpackstreamres_err(r) > int64_t{0}) {
    (void)(q::quic_close(c, qp::qpackstreamres_err(r), "QPACK decoder stream error"));
    return qctx;
  } else {
    return h3qpackctx_with_dec_buf(
      h3qpackctx_with_enc_tbl(qctx, qp::qpackstreamres_tbl(r)),
      qp::qpackstreamres_rest(r)
    );
  }
}

/// Partition blocked waiters removing entries for sid; returns (kept . removed-any).
// local
[[nodiscard]] std::pair<std::vector<H3QpackBlk>, bool> drop_blocked_sid(std::vector<H3QpackBlk> ws, int64_t sid, std::vector<H3QpackBlk> keep, bool hit) {
  if (al_list_empty(ws)) {
    return std::pair<std::vector<H3QpackBlk>, bool>{al_reverse(keep), hit};
  } else if (al_head(ws).sid == sid) {
    return drop_blocked_sid(al_tail(ws), sid, keep, true);
  } else {
    return drop_blocked_sid(al_tail(ws), sid, al_cons(al_head(ws), keep), hit);
  }
}

/// Release any blocked QPACK decoder entry for stream sid and emit RFC 9204 Section 4.4.2
/// Stream Cancellation whenever QPACK dynamic table decoding is active.
// local
// effects: (!io !actors)
[[nodiscard]] H3QpackCtx h3_qpack_cancel_sid(q::Quicconn c, H3QpackCtx qctx, int64_t sid) {
  const auto ds = qctx.dec_sid;
  const auto active = ((sid >= int64_t{0}) &&
    (ds >= int64_t{0}) &&
    (qp::qpacktable_max_cap(qctx.dec_tbl) > int64_t{0}));
  const auto r = al_if(al_is_null(qctx.blocked), [&]() { return al_cons(nullptr, nullptr); }, [&]() { return drop_blocked_sid(qctx.blocked, sid, {}, false); });
  if (al_truthy(active)) {
    (void)(q::quic_stream_send(c, ds, qp::qpack_enc_stream_cancel(sid), nullptr));
  }
  if (al_truthy(al_tail(r))) {
    return h3qpackctx_with_blocked(qctx, al_head(r));
  } else {
    return qctx;
  }
}

/// Encode outbound fields for stream sid via dynamic table, transmitting encoder stream instructions first.
// local
// effects: (!io !actors)
[[nodiscard]] H3QpackCtx h3_qpack_do_enc(q::Quicconn c, H3QpackCtx qctx, AlPid<H3Ack> reply, int64_t tag, int64_t sid, std::vector<std::pair<std::string, std::string>> fields) {
  const auto r = qp::qpack_encode_section_stream(qctx.enc_tbl, sid, fields, true);
  const auto insts = qp::qpackencres_enc_insts(r);
  if ((al_len(insts) > int64_t{0}) && (qctx.enc_sid >= int64_t{0})) {
    (void)(q::quic_stream_send(c, qctx.enc_sid, insts, nullptr));
  }
  (void)(al_send(reply, H3EncReply{tag, qp::qpackencres_block(r)}));
  return h3qpackctx_with_enc_tbl(qctx, qp::qpackencres_tbl(r));
}

/// Decode an inbound HEADERS block via dynamic table, enforcing 64 KiB blocked cap & SETTINGS_QPACK_BLOCKED_STREAMS.
// local
// effects: (!io !actors)
[[nodiscard]] H3QpackCtx h3_qpack_do_dec(q::Quicconn c, H3QpackCtx qctx, AlPid<H3Ack> reply, int64_t tag, int64_t sid, std::string blk) {
  if (al_len(blk) > int64_t{65536}) {
    (void)(q::quic_close(c, int64_t{512}, "QPACK field section exceeds 64 KiB cap"));
    (void)(al_send(reply, H3DecReply{tag, std::nullopt, int64_t{512}}));
    return qctx;
  } else {
    const auto r = qp::qpack_decode_section_dyn(qctx.dec_tbl, blk);
    if (qp::qpackdecres_status(r) == int64_t{0}) {
      const auto ric = qp::qpackdecres_ric(r);
      const auto ds = qctx.dec_sid;
      const auto dack = qctx.dec_acked;
      const auto ndack = [&]() -> AlVal {
        if ((ric > int64_t{0}) && (ds >= int64_t{0})) {
          (void)(q::quic_stream_send(c, ds, qp::qpack_enc_section_ack(sid), nullptr));
          if (ric > dack) {
            return ric;
          } else {
            return dack;
          }
        } else {
          return dack;
        }
      }();
      (void)(al_send(reply, H3DecReply{tag, qp::qpackdecres_fields(r), int64_t{0}}));
      if (ndack == dack) {
        return qctx;
      } else {
        return h3qpackctx_with_dec_acked(qctx, ndack);
      }
    } else if (qp::qpackdecres_status(r) == int64_t{1}) {
      if (al_len(qctx.blocked) >= qctx.local_blk) {
        (void)(q::quic_close(c, int64_t{512}, "QPACK blocked streams exceeded"));
        (void)(al_send(reply, H3DecReply{tag, std::nullopt, int64_t{512}}));
        return qctx;
      } else {
        return h3qpackctx_with_blocked(
          qctx,
          al_append(qctx.blocked, al_list(make_h3qpackblk(reply, tag, sid, blk, qp::qpackdecres_ric(r))))
        );
      }
    } else {
      (void)(q::quic_close(c, int64_t{512}, "QPACK decompression failed"));
      (void)(al_send(reply, H3DecReply{tag, std::nullopt, int64_t{512}}));
      return qctx;
    }
  }
}

/// RPC helper: encode fields for stream sid via owner's QPACK encoder stream; returns nil on 5 s timeout.
// local
// effects: (!io !actors)
[[nodiscard]] std::optional<std::string> qpack_rpc_enc_opt(AlPid<H3Ctl> owner, int64_t sid, std::vector<std::pair<std::string, std::string>> fields) {
  const auto tag = al_sys_time_ns();
  (void)(al_send(owner, H3QpackEncReq{al_self(), tag, sid, fields}));
  const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
  if (al_is_null(xar_msg)) {
    return std::nullopt;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<H3EncReply>(xar_m)) {
      const auto tg = xar_v->tag;
      const auto blk = xar_v->blk;
      if (tg == tag) {
        return blk;
      }
    }
    return std::nullopt;
  }
}

/// RPC helper: encode fields for stream sid via owner's QPACK encoder stream, falling back to static encoding on timeout.
// local
// effects: (!io !actors)
[[nodiscard]] std::string qpack_rpc_enc(AlPid<H3Ctl> owner, int64_t sid, std::vector<std::pair<std::string, std::string>> fields) {
  const auto blk = qpack_rpc_enc_opt(owner, sid, fields);
  if (al_is_null(blk)) {
    return qpack_encode_field_section(fields);
  } else {
    return (*blk);
  }
}

/// RPC helper: decode HEADERS block via owner's QPACK decoder table, canceling blocked slot on timeout. Returns
/// (fields . timed-out); waits at most 5 s and uses ceiling ms up to dl (absolute sys-time-ns, 0 for none) so a
/// sub-millisecond remaining window never truncates to 0 and deadline aborts are always classified as 'timeout.
// local
// effects: (!io !actors)
[[nodiscard]] std::pair<std::optional<std::vector<std::pair<std::string, std::string>>>, bool> qpack_rpc_dec(AlPid<H3Ctl> owner, int64_t sid, std::string blk, int64_t dl) {
  const auto tag = al_sys_time_ns();
  const auto rem_ns = al_if((dl <= int64_t{0}), [&]() { return int64_t{5000000000LL}; }, [&]() { return al_fx_sub(dl, tag); });
  const auto wait = [&]() -> AlVal {
    if (rem_ns <= int64_t{0}) {
      return int64_t{0};
    } else if (rem_ns >= int64_t{5000000000LL}) {
      return int64_t{5000};
    } else {
      return al_fx_div(al_fx_add(rem_ns, int64_t{999999}), int64_t{1000000});
    }
  }();
  if (wait <= int64_t{0}) {
    return std::pair<std::optional<std::vector<std::pair<std::string, std::string>>>, bool>{nullptr, true};
  } else {
    (void)(al_send(owner, H3QpackDecReq{al_self(), tag, sid, blk}));
    const auto xar_msg = al_recv_timeout(wait); // recv-match
    if (al_is_null(xar_msg)) {
      (void)(al_send(owner, H3QpackCancel{sid}));
      return std::pair<std::optional<std::vector<std::pair<std::string, std::string>>>, bool>{nullptr, true};
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<H3DecReply>(xar_m)) {
        const auto tg = xar_v->tag;
        const auto fs = xar_v->fields;
        if (tg == tag) {
          return std::pair<std::optional<std::vector<std::pair<std::string, std::string>>>, bool>{fs, nullptr};
        }
      }
      return {};
    }
  }
}

/// Largest request (frames as received) one stream may buffer before it is refused (16 MiB).
// local
[[nodiscard]] int64_t max_request_bytes() {
  return int64_t{16777216};
}

/// Default request-body bytes one server connection may buffer across all of its unfinished request
/// streams (16 MiB, the acr_h2 per-connection cap; acr-h3-start-opts sets another); without it a single peer
/// could pin up to 100 streams x 16 MiB, since QUIC keeps granting credit while each stream's reader consumes.
// local
[[nodiscard]] int64_t conn_body_budget() {
  return int64_t{16777216};
}

/// Bytes each request stream buffers before charging the connection budget, and the reservation step
/// after that, so requests up to 64 KiB never message the connection actor.
// local
[[nodiscard]] int64_t body_quantum() {
  return int64_t{65536};
}

/// Ask the connection actor to reserve n more buffered request bytes for this stream; nil when the
/// connection budget is exhausted or the actor does not answer.
// local
// effects: (!io !actors)
[[nodiscard]] bool reserve(AlPid<H3Ctl> owner, int64_t n) {
  const auto tag = al_sys_time_ns();
  (void)(al_send(owner, H3Charge{al_self(), tag, n}));
  const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
  if (al_is_null(xar_msg)) {
    return false;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<H3Ok>(xar_m)) {
      const auto tg = xar_v->tag;
      const auto v = xar_v->v;
      if (tg == tag) {
        return (v == int64_t{1});
      }
    }
    return false;
  }
}

/// Server read-to-fin: past the free first quantum, buffered bytes are reserved from the connection
/// budget one quantum at a time, and a refusal stops buffering at once.
// local
// effects: (!io !actors)
[[nodiscard]] H3Body read_request(q::Quicconn c, int64_t sid, AlPid<H3Ctl> owner, std::vector<std::string> acc, int64_t total, int64_t held, int64_t deadline) {
  const auto left = al_fx_div(al_fx_sub(deadline, al_sys_time_ns()), int64_t{1000000});
  if (left <= int64_t{0}) {
    return make_h3body(nullptr, held, nullptr);
  } else {
    const auto r = q::quic_stream_recv(
      c,
      sid,
      al_if((left < int64_t{5000}), [&]() { return left; }, [&]() { return int64_t{5000}; })
    );
    if (al_is_null(r)) {
      return make_h3body(nullptr, held, nullptr);
    } else {
      const auto n = al_fx_add(total, al_len(al_head(r)));
      const auto need = al_fx_sub(n, al_fx_add(body_quantum(), held));
      const auto grant = al_if((need <= int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_fx_mul(body_quantum(), al_fx_div(al_fx_add(need, al_fx_sub(body_quantum(), int64_t{1})), body_quantum())); });
      if (n > max_request_bytes()) {
        return make_h3body(nullptr, held, nullptr);
      } else if ((grant > int64_t{0}) && (!(reserve(owner, grant)))) {
        return make_h3body(nullptr, held, true);
      } else if (al_truthy(al_tail(r))) {
        return make_h3body(
          al_if(al_list_empty(acc), [&]() { return al_head(r); }, [&]() { return al_bytes_concat(al_reverse(al_cons(al_head(r), acc))); }),
          al_fx_add(held, grant),
          nullptr
        );
      } else {
        return read_request(
          c,
          sid,
          owner,
          al_cons(al_head(r), acc),
          n,
          al_fx_add(held, grant),
          deadline
        );
      }
    }
  }
}

/// Discard the rest of a refused request stream until FIN, reset or the deadline: without
/// STOP_SENDING the peer keeps sending, and only reading returns that flow-control credit.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym drain_until(q::Quicconn c, int64_t sid, int64_t deadline) {
  const auto left = al_fx_div(al_fx_sub(deadline, al_sys_time_ns()), int64_t{1000000});
  if (left <= int64_t{0}) {
    return al_sym("drained");
  } else {
    const auto r = q::quic_stream_recv(
      c,
      sid,
      al_if((left < int64_t{5000}), [&]() { return left; }, [&]() { return int64_t{5000}; })
    );
    if (al_is_null(r) || al_truthy(al_tail(r))) {
      return al_sym("drained");
    } else {
      return drain_until(c, sid, deadline);
    }
  }
}

/// Parse a stream with optional dynamic QPACK, using the same bounded frame walk in both modes. Dynamic decodes
/// (each interim response, the final response and its trailers) share the deadline dl (absolute sys-time-ns, 0 for none).
// local
// effects: (!io !actors)
[[nodiscard]] H3Parsed parse_message_opt(std::string wire, int64_t sid, AlPid<H3Ctl> owner, bool response, bool qpack_on, int64_t dl) {
  if (qpack_on) {
    return message_loop(
      wire,
      int64_t{0},
      ignorable_frame_limit(),
      int64_t{0},
      response,
      [=](std::string blk) -> AlVal {
        return qpack_rpc_dec(owner, sid, blk, dl);
      },
      {},
      int64_t{0},
      strbuf_new(int64_t{0}),
      false
    );
  } else {
    return message_loop(
      wire,
      int64_t{0},
      ignorable_frame_limit(),
      int64_t{0},
      response,
      decode_static,
      {},
      int64_t{0},
      strbuf_new(int64_t{0}),
      false
    );
  }
}

/// Stand-in QPACK owner for h3-qpack-parse-probe: answers each decode request with the static decoding after
/// delay-ms, and answers H3QpackStats with the number of decode requests it answered, then exits.
// local
// effects: (!actors)
[[nodiscard]] bool probe_owner_loop(int64_t delay_ms, int64_t n) {
  const auto xar_msg = al_recv_timeout(int64_t{30000}); // recv-match
  if (al_is_null(xar_msg)) {
    return true;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<H3QpackDecReq>(xar_m)) {
      const auto r = xar_v->reply;
      const auto tag = xar_v->tag;
      const auto blk = xar_v->blk;
      {
        const auto xar_msg_2 = al_recv_timeout(delay_ms); // recv-match
        if (al_is_null(xar_msg_2)) {
          (void)(nullptr);
        } else {
        }
      }
      (void)(al_send(r, H3DecReply{tag, qpack_decode_field_section(blk), int64_t{0}}));
      return probe_owner_loop(delay_ms, al_fx_add(n, int64_t{1}));
    }
    if (const auto* xar_v = al_get_if<H3QpackStats>(xar_m)) {
      const auto r = xar_v->reply;
      const auto tag = xar_v->tag;
      (void)(al_send(r, H3Pair{tag, n, int64_t{0}}));
      return true;
    }
    if (const auto* xar_v = al_get_if<H3QpackCancel>(xar_m)) {
      (void)xar_v;
      return probe_owner_loop(delay_ms, n);
    }
    return false;
  }
}

/// Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
// local
// effects: !actors
template <typename M = AlVal>
[[nodiscard]] bool _x_acr_rt_pid_alive(AlPid<M> p) {
  [[maybe_unused]] const auto _s = al_self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return al_is_pid(p);
  }
}

/// Clamp a non-negative timeout in ms to [0, 86400000] so ms->ns conversion never overflows 61-bit fixnums.
// local
[[nodiscard]] int64_t h3_clamp_ms(int64_t ms) {
  if (ms <= int64_t{0}) {
    return int64_t{0};
  } else if (ms > int64_t{86400000}) {
    return int64_t{86400000};
  } else {
    return ms;
  }
}

/// Clamp a positive microsecond deadline to [1, 86400000000] so us->ns conversion never overflows 61-bit fixnums.
// local
[[nodiscard]] int64_t h3_clamp_us(int64_t us) {
  if (us > int64_t{86400000000LL}) {
    return int64_t{86400000000LL};
  } else {
    return us;
  }
}

/// Test hook: parse a response stream through the dynamic-QPACK decode path against a stand-in owner that answers
/// every field section after delay-ms, under a deadline dl-us microseconds from now (0 for none); returns
/// (Result H3Response sym . decodes answered), matching finish-response's 'timeout vs 'invalid-response classification.
// effects: (!io !actors)
[[nodiscard]] std::pair<res::Result<H3Response, AlSym>, int64_t> h3_qpack_parse_probe(std::string wire, int64_t delay_ms, int64_t dl_us) {
  const AlPid<H3Ctl> owner = al_spawn([=]() -> AlVal {
    return probe_owner_loop(delay_ms, int64_t{0});
  }, nullptr);
  const auto dl = al_if((dl_us <= int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_fx_add(al_sys_time_ns(), al_fx_mul(h3_clamp_us(dl_us), int64_t{1000})); });
  const auto parsed = parse_message_opt(wire, int64_t{0}, owner, true, true, dl);
  const auto code = parsed.code;
  const auto pr = parsed_response(parsed, false);
  const auto res_2 = [&]() -> AlVal {
    if (code > int64_t{0}) {
      return res::err(al_sym("invalid-response"));
    } else if (!al_is_null(pr)) {
      return res::ok(pr);
    } else if (code < int64_t{0}) {
      return res::err(al_sym("timeout"));
    } else {
      return res::err(al_sym("invalid-response"));
    }
  }();
  const auto tag = al_sys_time_ns();
  (void)(al_send(owner, H3QpackStats{al_self(), tag}));
  return std::pair<res::Result<H3Response, AlSym>, int64_t>{res_2, [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(int64_t{30000}); // recv-match
    if (al_is_null(xar_msg)) {
      return int64_t{-1};
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<H3Pair>(xar_m)) {
        const auto tg = xar_v->tag;
        const auto n = xar_v->a;
        if (tg == tag) {
          return n;
        }
      }
      return nullptr;
    }
  }()};
}

/// Serve one HTTP/3 request stream: consume pre-delivered bytes (or read within the connection budget),
/// release any reservation, run the handler and write the response with FIN asynchronously.
/// Skips the deadline clock read on the fast path where the complete request arrived in init.
// local
// effects: (!io !actors !e)
[[nodiscard]] bool request_actor(q::Quicconn c, int64_t sid, AlPid<H3Ctl> owner, std::function<H3Response(H3Request)> handler, bool qpack_on, std::string init, bool init_fin) {
  const auto ilen = al_len(init);
  const auto fast = al_and(init_fin, [&]() -> AlVal { return (ilen <= body_quantum()); });
  const auto deadline = al_if(al_truthy(fast), [&]() { return int64_t{0}; }, [&]() { return al_fx_add(al_sys_time_ns(), int64_t{30000000000LL}); });
  const auto rd = [&]() -> AlVal {
    if (al_truthy(fast)) {
      return make_h3body(init, int64_t{0}, nullptr);
    } else if (ilen > int64_t{0}) {
      const auto need = al_fx_sub(ilen, body_quantum());
      const auto grant = al_if((need <= int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_fx_mul(body_quantum(), al_fx_div(al_fx_add(need, al_fx_sub(body_quantum(), int64_t{1})), body_quantum())); });
      if (ilen > max_request_bytes()) {
        return make_h3body(nullptr, int64_t{0}, nullptr);
      } else if ((grant > int64_t{0}) && (!(reserve(owner, grant)))) {
        return make_h3body(nullptr, int64_t{0}, true);
      } else if (init_fin) {
        return make_h3body(init, grant, nullptr);
      } else {
        return read_request(c, sid, owner, std::vector<std::string>{init}, ilen, grant, deadline);
      }
    } else {
      return read_request(c, sid, owner, {}, int64_t{0}, int64_t{0}, deadline);
    }
  }();
  const auto wire = rd.wire;
  const auto parsed = al_if(al_is_null(wire), [&]() { return make_h3parsed(int64_t{0}, nullptr, int64_t{-1}, ""); }, [&]() { return parse_message_opt(wire, sid, owner, false, qpack_on, deadline); });
  const auto code = parsed.code;
  const auto req = parsed_request(parsed);
  [[maybe_unused]] const auto _rel = al_if((rd.held > int64_t{0}), [&]() { return al_send(owner, H3Charge{al_self(), int64_t{0}, al_fx_sub(int64_t{0}, rd.held)}); }, [&]() { return nullptr; });
  if (code > int64_t{0}) {
    (void)(q::quic_close(c, code, "frame not allowed on request stream"));
    return false;
  } else if (al_is_null(req)) {
    if (qpack_on) {
      (void)(al_send(owner, H3QpackCancel{sid}));
    }
    (void)(q::quic_stream_reset(c, sid, (al_truthy(rd.refused) ? int64_t{263} : int64_t{270})));
    if (al_is_null(wire)) {
      (void)(drain_until(
        c,
        sid,
        al_if((deadline == int64_t{0}), [&]() { return al_fx_add(al_sys_time_ns(), int64_t{30000000000LL}); }, [&]() { return deadline; })
      ));
    }
    return false;
  } else {
    const auto resp = handler(req);
    const auto head = al_equal(req.method, "HEAD");
    const auto enc_blk = al_if(qpack_on, [&]() { return qpack_rpc_enc_opt(owner, sid, response_fields(resp, al_truthy(head))); }, [&]() { return nullptr; });
    const auto enc_ok = ((!qpack_on) || (!al_is_null(enc_blk)));
    const auto out = [&]() -> AlVal {
      if (qpack_on) {
        return response_wire_blk(
          resp,
          al_truthy(head),
          (al_is_null(enc_blk) ? al_str(qpack_encode_field_section(response_fields(resp, al_truthy(head)))) : al_str(enc_blk))
        );
      } else {
        return response_wire(resp, al_truthy(head));
      }
    }();
    (void)(q::quic_stream_send_async(c, sid, out, true));
    return (al_truthy(fast) &&
      al_truthy(enc_ok) &&
      (resp.status < int64_t{500}) &&
      (al_len(out) <= int64_t{16384}));
  }
}

/// Wait for the connection actor's pool verdict after H3WkDone, draining any stray messages left
/// behind by the handler or late RPC replies so the next request sees a clean mailbox.
// local
// effects: (!io !actors)
[[nodiscard]] bool worker_verdict(AlPid<H3Ctl> owner, int64_t deadline_ns, int64_t rem_ms) {
  if (rem_ms <= int64_t{0}) {
    return false;
  } else {
    const auto xar_msg = al_recv_timeout(rem_ms); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<H3WkPooled>(xar_m)) {
        (void)xar_v;
        return true;
      }
      if (const auto* xar_v = al_get_if<H3WkStop>(xar_m)) {
        (void)xar_v;
        return false;
      }
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        if (al_equal(p, owner)) {
          return false;
        }
      }
      return worker_verdict(
        owner,
        deadline_ns,
        al_fx_div(al_fx_sub(deadline_ns, al_sys_time_ns()), int64_t{1000000})
      );
    }
  }
}

/// Pooled per-connection HTTP/3 request worker: serves small requests repeatedly without per-stream spawn/monitor.
/// Waits for the owner's pool verdict after each reusable request to drain stray mailbox messages before reuse.
// local
// effects: (!io !actors !e)
[[nodiscard]] AlSym request_worker_loop(q::Quicconn c, AlPid<H3Ctl> owner, std::function<H3Response(H3Request)> handler) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<H3WkRun>(xar_msg)) {
    const auto sid = xar_v->sid;
    const auto qon = xar_v->qon;
    const auto init = xar_v->init;
    const auto fin = xar_v->init_fin;
    const auto reuse = request_actor(c, sid, owner, handler, al_truthy(qon), init, al_truthy(fin));
    const AlPid<H3WkCmd> me = al_self();
    (void)(al_send(owner, H3WkDone{me, sid, al_truthy(reuse)}));
    if (al_truthy(reuse) &&
      worker_verdict(
        owner,
        al_fx_add(al_sys_time_ns(), int64_t{10000000000LL}),
        int64_t{10000}
      )) {
      return request_worker_loop(c, owner, handler);
    } else {
      return al_sym("retired");
    }
  }
  if (const auto* xar_v = al_get_if<H3WkStop>(xar_msg)) {
    (void)xar_v;
    return al_sym("stopped");
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    if (al_equal(p, owner)) {
      return al_sym("orphaned");
    }
  }
  return request_worker_loop(c, owner, handler);
}

/// Send H3WkStop to every idle worker in ws.
// local
// effects: !actors
[[nodiscard]] bool stop_idle_workers(std::vector<AlPid<H3WkCmd>> ws) {
  if (al_list_empty(ws)) {
    return true;
  } else {
    (void)(al_send(al_head(ws), H3WkStop{}));
    return stop_idle_workers(al_tail(ws));
  }
}

/// Remove worker p from an idle worker list.
// local
[[nodiscard]] std::vector<AlPid<H3WkCmd>> drop_idle_worker(std::vector<AlPid<H3WkCmd>> ws, AlPid<H3WkCmd> p, std::vector<AlPid<H3WkCmd>> acc) {
  if (al_list_empty(ws)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(ws), p)) {
    return drop_idle_worker(al_tail(ws), p, acc);
  } else {
    return drop_idle_worker(al_tail(ws), p, al_cons(al_head(ws), acc));
  }
}

/// Apply one H3Charge of n bytes from requester r (n <= 0 releases at most what r holds): returns
/// (reply . budget), reply 1 when granted and 0 when the cap would be exceeded.
// local
[[nodiscard]] std::pair<int64_t, H3Budget> budget_step(H3Budget b, AlPid<H3Ack> r, int64_t n) {
  const auto charged = b.charged;
  const auto held = b.held;
  const auto cap = b.cap;
  const auto have = al_map_get_or(charged, r, int64_t{0});
  const auto d = [&]() -> AlVal {
    if (n > int64_t{0}) {
      if ((held <= cap) && (n <= al_fx_sub(cap, held))) {
        return n;
      } else {
        return int64_t{0};
      }
    } else if (n < al_fx_sub(int64_t{0}, have)) {
      return al_fx_sub(int64_t{0}, have);
    } else {
      return n;
    }
  }();
  const auto left = al_fx_add(have, d);
  return std::pair<int64_t, H3Budget>{(((n <= int64_t{0}) || (d > int64_t{0})) ? int64_t{1} : int64_t{0}), make_h3budget(
    cap,
    al_fx_add(held, d),
    [&]() -> AlVal {
      if (left > int64_t{0}) {
        return al_put(charged, r, left);
      } else if (al_has(charged, r)) {
        return al_del(charged, r);
      } else {
        return charged;
      }
    }()
  )};
}

/// Release whatever an exited request actor p still held.
// local
[[nodiscard]] H3Budget budget_drop(H3Budget b, AlPid<H3Ack> p) {
  const auto charged = b.charged;
  if (al_has(charged, p)) {
    return make_h3budget(b.cap, al_fx_sub(b.held, al_get(charged, p)), al_del(charged, p));
  } else {
    return b;
  }
}

/// Remove one entry from a request tracking map if present.
// local
[[nodiscard]] std::unordered_map<AlPid<H3WkCmd>, int64_t> untrack(std::unordered_map<AlPid<H3WkCmd>, int64_t> active, AlPid<H3WkCmd> p) {
  if (al_has(active, p)) {
    return al_del(active, p);
  } else {
    return active;
  }
}

/// Wait for in-flight requests to finish (bounded), then close with H3_NO_ERROR. Budget requests keep
/// being answered so uploads already in flight can complete during the drain.
// local
// effects: (!io !actors)
[[nodiscard]] bool conn_drain(q::Quicconn c, std::unordered_map<AlPid<H3WkCmd>, int64_t> active, int64_t deadline, H3Budget bud) {
  if ((al_len(al_map_keys(active)) == int64_t{0}) || (al_sys_time_ns() >= deadline)) {
    return al_truthy(q::quic_close(c, int64_t{256}, "server shutdown"));
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{50}); // recv-match
    if (al_is_null(xar_msg)) {
      return conn_drain(c, active, deadline, bud);
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<H3WkDone>(xar_m)) {
        const auto w = xar_v->w;
        const auto reuse = xar_v->reuse;
        if (al_truthy(reuse)) {
          (void)(al_send(w, H3WkStop{}));
        }
        return conn_drain(c, untrack(active, w), deadline, bud);
      }
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        return conn_drain(c, untrack(active, p), deadline, budget_drop(bud, p));
      }
      if (const auto* xar_v = al_get_if<H3Charge>(xar_m)) {
        const auto reply = xar_v->reply;
        const auto rtag = xar_v->tag;
        const auto n = xar_v->n;
        const auto r = budget_step(bud, reply, n);
        if (n > int64_t{0}) {
          (void)(al_send(reply, H3Ok{rtag, al_head(r)}));
        }
        return conn_drain(c, active, deadline, al_tail(r));
      }
      return false;
    }
  }
}

/// Per-connection server actor: control stream, pooled request worker dispatch, critical unidirectional stream
/// registration, QPACK dynamic table encoder/decoder streams, request-body budget, and graceful GOAWAY.
// local
// effects: (!io !actors !e)
[[nodiscard]] AlSym server_conn(q::Quicconn c, std::function<H3Response(H3Request)> handler, int64_t ctl_sid, int64_t tag, std::unordered_map<AlPid<H3WkCmd>, int64_t> active, std::vector<AlPid<H3WkCmd>> idle, int64_t max_bidi, std::vector<int64_t> claimed, H3Budget bud, H3QpackCtx qctx) {
  const auto xar_msg = al_recv_timeout(int64_t{60000}); // recv-match
  if (al_is_null(xar_msg)) {
    return server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, bud, qctx);
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (false) {
      if (tg == tag) {
        if (sid >= int64_t{0}) {
          const auto me = al_self();
          const auto ntag = al_fx_add(tag, int64_t{1});
          [[maybe_unused]] const auto _acc = q::quic_accept_stream_data_async(c, ntag, int64_t{1000});
          if ((sid & int64_t{2}) == int64_t{2}) {
            const auto up = al_spawn([=]() -> AlVal {
              return uni_stream(c, sid, me, "", false);
            }, nullptr);
            (void)(al_monitor(up));
            return server_conn(c, handler, ctl_sid, ntag, active, idle, max_bidi, claimed, bud, qctx);
          } else {
            const auto qon = (qctx.local_cap > int64_t{0});
            const auto have_idle = (!al_list_empty(idle));
            const AlPid<H3WkCmd> w = [&]() -> AlVal {
              if (al_truthy(have_idle)) {
                return al_head(idle);
              } else {
                const AlPid<H3WkCmd> nw = al_spawn([=]() -> AlVal {
                  (void)(al_monitor(me));
                  return request_worker_loop(c, me, handler);
                }, nullptr);
                (void)(al_monitor(nw));
                return nw;
              }
            }();
            const auto idle1 = al_if(al_truthy(have_idle), [&]() { return al_tail(idle); }, [&]() { return idle; });
            (void)(al_send(w, H3WkRun{sid, al_truthy(qon), init, al_truthy(fin)}));
            return server_conn(
              c,
              handler,
              ctl_sid,
              ntag,
              al_put(active, w, sid),
              idle1,
              al_if((sid > max_bidi), [&]() { return sid; }, [&]() { return max_bidi; }),
              claimed,
              bud,
              qctx
            );
          }
        } else {
          if (!conn_open(c)) {
            (void)(stop_idle_workers(idle));
            return al_sym("closed");
          } else {
            const auto ntag = al_fx_add(tag, int64_t{1});
            (void)(q::quic_accept_stream_data_async(c, ntag, int64_t{1000}));
            return server_conn(c, handler, ctl_sid, ntag, active, idle, max_bidi, claimed, bud, qctx);
          }
        }
      }
    }
    if (const auto* xar_v = al_get_if<H3WkDone>(xar_m)) {
      const auto w = xar_v->w;
      const auto sid = xar_v->sid;
      const auto reuse = xar_v->reuse;
      const auto qctx2 = [&]() -> AlVal {
        if (al_is_null(qctx.blocked)) {
          return qctx;
        } else {
          const auto r = drop_blocked_sid(qctx.blocked, sid, {}, false);
          if (al_truthy(al_tail(r))) {
            return h3_qpack_cancel_sid(c, qctx, sid);
          } else {
            return qctx;
          }
        }
      }();
      const auto pool_ok = al_and(reuse, [&]() -> AlVal { return (al_len(idle) < int64_t{32}); });
      const auto idle1 = al_if(al_truthy(pool_ok), [&]() { return al_cons(w, idle); }, [&]() { return idle; });
      if (al_truthy(reuse)) {
        (void)(al_send(w, al_if(al_truthy(pool_ok), [&]() { return H3WkPooled{}; }, [&]() { return H3WkStop{}; })));
      }
      return server_conn(
        c,
        handler,
        ctl_sid,
        tag,
        untrack(active, w),
        idle1,
        max_bidi,
        claimed,
        bud,
        qctx2
      );
    }
    if (const auto* xar_v = al_get_if<H3Claim>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      const auto ty = xar_v->ty;
      const auto code = h3_uni_check(claimed, ty);
      (void)(al_send(reply, H3Ok{rtag, code}));
      return server_conn(
        c,
        handler,
        ctl_sid,
        tag,
        active,
        idle,
        max_bidi,
        al_if((code == int64_t{0}), [&]() { return al_cons(ty, claimed); }, [&]() { return claimed; }),
        bud,
        qctx
      );
    }
    if (const auto* xar_v = al_get_if<H3PeerSettings>(xar_m)) {
      const auto pcap = xar_v->qcap;
      const auto pblk = xar_v->qblocked;
      return server_conn(
        c,
        handler,
        ctl_sid,
        tag,
        active,
        idle,
        max_bidi,
        claimed,
        bud,
        h3_qpack_on_settings(c, qctx, pcap, pblk)
      );
    }
    if (const auto* xar_v = al_get_if<H3QpackEncBytes>(xar_m)) {
      const auto chunk = xar_v->data;
      return server_conn(
        c,
        handler,
        ctl_sid,
        tag,
        active,
        idle,
        max_bidi,
        claimed,
        bud,
        h3_qpack_on_enc(c, qctx, chunk)
      );
    }
    if (const auto* xar_v = al_get_if<H3QpackDecBytes>(xar_m)) {
      const auto chunk = xar_v->data;
      return server_conn(
        c,
        handler,
        ctl_sid,
        tag,
        active,
        idle,
        max_bidi,
        claimed,
        bud,
        h3_qpack_on_dec(c, qctx, chunk)
      );
    }
    if (const auto* xar_v = al_get_if<H3QpackEncReq>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      const auto sid = xar_v->sid;
      const auto fields = xar_v->fields;
      return server_conn(
        c,
        handler,
        ctl_sid,
        tag,
        active,
        idle,
        max_bidi,
        claimed,
        bud,
        h3_qpack_do_enc(c, qctx, reply, rtag, sid, fields)
      );
    }
    if (const auto* xar_v = al_get_if<H3QpackDecReq>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      const auto sid = xar_v->sid;
      const auto blk = xar_v->blk;
      return server_conn(
        c,
        handler,
        ctl_sid,
        tag,
        active,
        idle,
        max_bidi,
        claimed,
        bud,
        h3_qpack_do_dec(c, qctx, reply, rtag, sid, blk)
      );
    }
    if (const auto* xar_v = al_get_if<H3QpackCancel>(xar_m)) {
      const auto sid = xar_v->sid;
      return server_conn(
        c,
        handler,
        ctl_sid,
        tag,
        active,
        idle,
        max_bidi,
        claimed,
        bud,
        h3_qpack_cancel_sid(c, qctx, sid)
      );
    }
    if (const auto* xar_v = al_get_if<H3Charge>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      const auto n = xar_v->n;
      const auto r = budget_step(bud, reply, n);
      if (n > int64_t{0}) {
        (void)(al_send(reply, H3Ok{rtag, al_head(r)}));
      }
      return server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, al_tail(r), qctx);
    }
    if (al_is_pair(xar_m) &&
      al_eq(al_head(xar_m), al_sym("down")) &&
      (al_is_pair(al_tail(xar_m)) &&
        (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
      const auto p = al_head(al_tail(xar_m));
      const auto reason = al_head(al_tail(al_tail(xar_m)));
      const auto qctx2 = [&]() -> AlVal {
        if (al_has(active, p)) {
          const auto asid = al_get(active, p);
          if (!(al_eq(reason, al_sym("normal")))) {
            (void)(q::quic_stream_reset(c, asid, int64_t{258}));
            return h3_qpack_cancel_sid(c, qctx, asid);
          } else if (al_is_null(qctx.blocked)) {
            return qctx;
          } else {
            const auto r = drop_blocked_sid(qctx.blocked, asid, {}, false);
            if (al_truthy(al_tail(r))) {
              return h3_qpack_cancel_sid(c, qctx, asid);
            } else {
              return qctx;
            }
          }
        } else {
          return qctx;
        }
      }();
      return server_conn(
        c,
        handler,
        ctl_sid,
        tag,
        untrack(active, p),
        drop_idle_worker(idle, p, {}),
        max_bidi,
        claimed,
        budget_drop(bud, p),
        qctx2
      );
    }
    if (const auto* xar_v = al_get_if<H3Stop>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      const auto goaway = [&]() -> AlVal {
        if (max_bidi < int64_t{0}) {
          return int64_t{0};
        } else if (max_bidi > al_fx_sub(qw::vlq_ceiling(), int64_t{4})) {
          return qw::vlq_ceiling();
        } else {
          return al_fx_add(max_bidi, int64_t{4});
        }
      }();
      (void)(stop_idle_workers(idle));
      (void)(q::quic_stream_send(c, ctl_sid, h3_encode_frame(H3Goaway{goaway}), nullptr));
      (void)(conn_drain(c, active, al_fx_add(al_sys_time_ns(), int64_t{5000000000LL}), bud));
      (void)(al_send(reply, H3Ok{rtag, goaway}));
      return al_sym("stopped");
    }
    if (const auto* xar_v = al_get_if<H3StopDeadline>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      const auto dl_ns = xar_v->dl_ns;
      const auto goaway = [&]() -> AlVal {
        if (max_bidi < int64_t{0}) {
          return int64_t{0};
        } else if (max_bidi > al_fx_sub(qw::vlq_ceiling(), int64_t{4})) {
          return qw::vlq_ceiling();
        } else {
          return al_fx_add(max_bidi, int64_t{4});
        }
      }();
      const auto rem = al_fx_sub(dl_ns, net::acr_monotonic_ns());
      const auto span = [&]() -> AlVal {
        if (rem <= int64_t{0}) {
          return int64_t{0};
        } else if (rem < int64_t{5000000000LL}) {
          return rem;
        } else {
          return int64_t{5000000000LL};
        }
      }();
      (void)(stop_idle_workers(idle));
      (void)(q::quic_stream_send(c, ctl_sid, h3_encode_frame(H3Goaway{goaway}), nullptr));
      (void)(conn_drain(c, active, al_fx_add(al_sys_time_ns(), span), bud));
      (void)(al_send(reply, H3Ok{rtag, goaway}));
      return al_sym("stopped");
    }
    if (const auto* xar_v = al_get_if<H3GoawaySeen>(xar_m)) {
      (void)xar_v;
      return server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, bud, qctx);
    }
    return {};
  }
}

/// Per-connection actor entry: open the control stream (and QPACK uni streams if enabled), then serve.
// local
// effects: (!io !actors !e)
[[nodiscard]] AlSym server_conn_start(q::Quicconn c, std::function<H3Response(H3Request)> handler, int64_t cap, int64_t qcap, int64_t qblk) {
  const auto ctl = q::quic_open_stream(c, nullptr);
  const auto tag = int64_t{1};
  if (ctl < int64_t{0}) {
    (void)(q::quic_close(c, int64_t{259}, "cannot open control stream"));
    return al_sym("error");
  } else {
    const auto qs = open_qpack_streams(c, qcap);
    (void)(q::quic_stream_send(c, ctl, control_preface(qcap, qblk), nullptr));
    (void)(q::quic_accept_stream_data_async(c, tag, int64_t{1000}));
    return server_conn(
      c,
      handler,
      ctl,
      tag,
      {},
      {},
      int64_t{-1},
      {},
      make_h3budget(cap, int64_t{0}, AlMap{}),
      h3_qpack_new(qcap, qblk, al_head(qs), al_tail(qs))
    );
  }
}

/// Ask every connection actor to shut down gracefully, all at once.
// local
// effects: !actors
[[nodiscard]] bool send_stops(std::vector<AlPid<H3Ctl>> ps, int64_t tag) {
  if (al_list_empty(ps)) {
    return true;
  } else {
    (void)(al_send(al_head(ps), H3Stop{al_self(), tag}));
    return send_stops(al_tail(ps), tag);
  }
}

/// Ask every connection actor to shut down within dl-ns, all at once.
// local
// effects: !actors
[[nodiscard]] bool send_stops_dl(std::vector<AlPid<H3Ctl>> ps, int64_t tag, int64_t dl_ns) {
  if (al_list_empty(ps)) {
    return true;
  } else {
    (void)(al_send(al_head(ps), H3StopDeadline{al_self(), tag, dl_ns}));
    return send_stops_dl(al_tail(ps), tag, dl_ns);
  }
}

/// Run live acr_quic's 60 s quic-listener-close inside a spawned bounded-wait helper clipped to dl-ns.
/// Kills the wait helper on timeout and returns nil so callers report ShutdownDeadlineExpired.
// local
// effects: (!io !actors)
[[nodiscard]] bool close_quic_listener_bounded(q::Quiclistener l, int64_t dl_ns) {
  const auto tag = net::acr_monotonic_ns();
  const AlPid<H3Ack> me = al_self();
  const auto helper = al_spawn([=]() -> bool {
    const auto ok = q::quic_listener_close(l);
    (void)(al_send(me, H3Ok{tag, (al_truthy(ok) ? int64_t{1} : int64_t{0})}));
    return al_truthy(ok);
  }, nullptr);
  const auto rem_ms = al_fx_div(al_fx_sub(dl_ns, net::acr_monotonic_ns()), int64_t{1000000});
  const auto wait_ms = al_if((rem_ms > int64_t{0}), [&]() { return rem_ms; }, [&]() { return int64_t{0}; });
  const auto xar_msg = al_recv_timeout(wait_ms); // recv-match
  if (al_is_null(xar_msg)) {
    (void)(sup::exit_actor(helper, al_sym("kill")));
    return false;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<H3Ok>(xar_m)) {
      const auto tg = xar_v->tag;
      const auto v = xar_v->v;
      if (tg == tag) {
        return (v == int64_t{1});
      }
    }
    return false;
  }
}

/// Wait (bounded by deadline) until every connection actor acknowledged or exited.
// local
// effects: (!io !actors)
[[nodiscard]] bool await_stops(std::vector<AlPid<H3Ctl>> ps, int64_t tag, int64_t deadline) {
  const auto left = al_fx_div(al_fx_sub(deadline, al_sys_time_ns()), int64_t{1000000});
  if (al_list_empty(ps) || (left <= int64_t{0})) {
    return al_list_empty(ps);
  } else {
    const auto xar_msg = al_recv_timeout(left); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        return await_stops(remove_pid(ps, p, {}), tag, deadline);
      }
      if (const auto* xar_v = al_get_if<H3Ok>(xar_m)) {
        const auto tg = xar_v->tag;
        if (tg == tag) {
          return await_stops(ps, tag, deadline);
        }
      }
      return false;
    }
  }
}

/// Force-kill surviving H3 connection actors after deadline expiry so none are orphaned.
// local
// effects: !actors
[[nodiscard]] bool kill_h3_conns(std::vector<AlPid<H3Ctl>> ps) {
  if (al_list_empty(ps)) {
    return false;
  } else {
    (void)(sup::exit_actor(al_head(ps), al_sym("kill")));
    return kill_h3_conns(al_tail(ps));
  }
}

/// Wait (bounded by deadline) until every connection actor exits; kills survivors on expiry.
// local
// effects: (!io !actors)
[[nodiscard]] bool await_stops_kill(std::vector<AlPid<H3Ctl>> ps, int64_t tag, int64_t deadline) {
  const auto left = al_fx_div(al_fx_sub(deadline, al_sys_time_ns()), int64_t{1000000});
  if (al_list_empty(ps)) {
    return true;
  } else if (left <= int64_t{0}) {
    return kill_h3_conns(ps);
  } else {
    const auto xar_msg = al_recv_timeout(left); // recv-match
    if (al_is_null(xar_msg)) {
      return kill_h3_conns(ps);
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        return await_stops_kill(remove_pid(ps, p, {}), tag, deadline);
      }
      if (const auto* xar_v = al_get_if<H3Ok>(xar_m)) {
        const auto tg = xar_v->tag;
        if (tg == tag) {
          return await_stops_kill(ps, tag, deadline);
        }
      }
      return false;
    }
  }
}

/// Remove a pid from a list.
// local
[[nodiscard]] std::vector<AlPid<H3Ctl>> remove_pid(std::vector<AlPid<H3Ctl>> ps, AlPid<H3Ctl> p, std::vector<AlPid<H3Ctl>> acc) {
  if (al_list_empty(ps)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(ps), p)) {
    return remove_pid(al_tail(ps), p, acc);
  } else {
    return remove_pid(al_tail(ps), p, al_cons(al_head(ps), acc));
  }
}

/// Acceptor actor: accept QUIC connections and spawn a server actor for each until stopped.
// local
// effects: (!io !actors !e)
[[nodiscard]] AlSym acceptor(q::Quiclistener l, std::function<H3Response(H3Request)> handler, int64_t tag, std::vector<AlPid<H3Ctl>> conns, int64_t cap, int64_t qcap, int64_t qblk) {
  const auto xar_msg = al_recv_timeout(int64_t{60000}); // recv-match
  if (al_is_null(xar_msg)) {
    return acceptor(l, handler, tag, conns, cap, qcap, qblk);
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (false) {
      if (tg == tag) {
        const auto ntag = al_sys_time_ns();
        (void)(q::quic_accept_async(l, ntag, int64_t{1000}));
        if (al_is_pid(p)) {
          const auto qc = q::make_quicconn(p, nullptr);
          const auto cp = al_spawn([=]() -> AlVal {
            return server_conn_start(qc, handler, cap, qcap, qblk);
          }, nullptr);
          (void)(al_monitor(cp));
          return acceptor(l, handler, ntag, al_cons(cp, conns), cap, qcap, qblk);
        } else {
          return acceptor(l, handler, ntag, conns, cap, qcap, qblk);
        }
      }
    }
    if (al_is_pair(xar_m) &&
      al_eq(al_head(xar_m), al_sym("down")) &&
      (al_is_pair(al_tail(xar_m)) &&
        (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
      const auto p = al_head(al_tail(xar_m));
      return acceptor(l, handler, tag, remove_pid(conns, p, {}), cap, qcap, qblk);
    }
    if (const auto* xar_v = al_get_if<H3Stop>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      {
        const auto tag2 = al_sys_time_ns();
        (void)(send_stops(conns, tag2));
        (void)(await_stops(conns, tag2, al_fx_add(al_sys_time_ns(), int64_t{20000000000LL})));
      }
      (void)(q::quic_listener_close(l));
      (void)(al_send(reply, H3Ok{rtag, al_len(conns)}));
      return al_sym("stopped");
    }
    if (const auto* xar_v = al_get_if<H3StopDeadline>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      const auto dl_ns = xar_v->dl_ns;
      const auto tag2 = al_sys_time_ns();
      const auto rem = al_fx_sub(dl_ns, net::acr_monotonic_ns());
      const auto cdl = al_fx_add(al_sys_time_ns(), al_if((rem > int64_t{0}), [&]() { return rem; }, [&]() { return int64_t{0}; }));
      (void)(send_stops_dl(conns, tag2, dl_ns));
      const auto conns_ok = await_stops_kill(conns, tag2, cdl);
      const auto q_ok = close_quic_listener_bounded(l, dl_ns);
      (void)(al_send(reply, H3Ok{rtag, ((al_truthy(conns_ok) && al_truthy(q_ok)) ? int64_t{1} : int64_t{0})}));
      return al_sym("stopped");
    }
    return {};
  }
}

/// Start an HTTP/3 server with explicit request-body budget and RFC 9204 QPACK dynamic table limits.
// effects: (!io !actors !fs-ro !e)
[[nodiscard]] std::optional<H3Server> acr_h3_start_qpack(std::string host, int64_t port, q::Quicconfig cfg, std::function<H3Response(H3Request)> handler, int64_t max_buffered, int64_t qpack_cap, int64_t qpack_blocked) {
  const auto l = q::quic_listen(host, port, cfg);
  const auto cap = ((max_buffered < int64_t{0}) ? int64_t{0} : max_buffered);
  const auto qc = [&]() -> AlVal {
    if (qpack_cap < int64_t{0}) {
      return int64_t{0};
    } else if (qpack_cap > int64_t{65536}) {
      return int64_t{65536};
    } else {
      return qpack_cap;
    }
  }();
  const auto qb = [&]() -> AlVal {
    if (qpack_blocked < int64_t{0}) {
      return int64_t{0};
    } else if (qpack_blocked > int64_t{1024}) {
      return int64_t{1024};
    } else {
      return qpack_blocked;
    }
  }();
  if (al_is_null(l)) {
    return std::nullopt;
  } else {
    const auto p = al_spawn([=]() -> AlVal {
      const auto tag = al_sys_time_ns();
      (void)(q::quic_accept_async(l, tag, int64_t{1000}));
      return acceptor(l, handler, tag, {}, cap, qc, qb);
    }, nullptr);
    return make_h3server(l, p, q::quic_listener_port(l));
  }
}

/// Start an HTTP/3 server on host:port with max-buffered request-body budget and static QPACK (cap=0).
// effects: (!io !actors !fs-ro !e)
[[nodiscard]] std::optional<H3Server> acr_h3_start_opts(std::string host, int64_t port, q::Quicconfig cfg, std::function<H3Response(H3Request)> handler, int64_t max_buffered) {
  return acr_h3_start_qpack(host, port, cfg, handler, max_buffered, int64_t{0}, int64_t{0});
}

/// Start an HTTP/3 server with the default 16 MiB per-connection request-body budget.
// effects: (!io !actors !fs-ro !e)
[[nodiscard]] std::optional<H3Server> acr_h3_start(std::string host, int64_t port, q::Quicconfig cfg, std::function<H3Response(H3Request)> handler) {
  return acr_h3_start_opts(host, port, cfg, handler, conn_body_budget());
}

/// Bound UDP port of a server.
[[nodiscard]] int64_t acr_h3_port(H3Server s) {
  return s.port;
}

/// Gracefully stop: GOAWAY on every connection, drain in-flight requests, CONNECTION_CLOSE
/// with H3_NO_ERROR, then close the listener. Fast-fails if the acceptor is already gone and
/// consumes its DOWN notice so zero stale mail leaks.
// effects: (!io !actors)
[[nodiscard]] bool acr_h3_stop(H3Server s) {
  const auto ap = s.pid;
  if (!_x_acr_rt_pid_alive(ap)) {
    return false;
  } else {
    const auto tag = al_sys_time_ns();
    (void)(al_monitor(ap));
    (void)(al_send(ap, H3Stop{al_self(), tag}));
    const auto xar_msg = al_recv_timeout(int64_t{30000}); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<H3Ok>(xar_m)) {
        const auto tg = xar_v->tag;
        if (tg == tag) {
          {
            const auto xar_msg_2 = al_recv_timeout(int64_t{2000}); // recv-match
            if (al_is_null(xar_msg_2)) {
              (void)(nullptr);
            } else {
              const auto xar_m_2 = al_at_c<1>(xar_msg_2);
              bool xar_mdone = false;
              if (!xar_mdone && ((al_is_pair(xar_m_2) &&
                al_eq(al_head(xar_m_2), al_sym("down")) &&
                (al_is_pair(al_tail(xar_m_2)) &&
                  (al_is_pair(al_tail(al_tail(xar_m_2))) && al_is_null(al_tail(al_tail(al_tail(xar_m_2))))))))) {
                const auto p = al_head(al_tail(xar_m_2));
                if (al_equal(p, ap)) {
                  xar_mdone = true;
                  (void)(true);
                }
              }
            }
          }
          return true;
        }
      }
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        if (al_equal(p, ap)) {
          return false;
        }
      }
      return false;
    }
  }
}

/// Bounded deadline stop: bounds connection drain and quic-listener-close to monotonic dl-ns
/// with a 250 ms inner margin so the acceptor completes force-kill cleanup before the caller times out.
// effects: (!io !actors)
[[nodiscard]] bool acr_h3_stop_deadline(H3Server s, int64_t dl_ns) {
  const auto ap = s.pid;
  if (!_x_acr_rt_pid_alive(ap)) {
    return false;
  } else {
    const auto now = net::acr_monotonic_ns();
    const auto inner0 = al_fx_sub(dl_ns, int64_t{250000000});
    const auto inner_dl = al_if((inner0 > now), [&]() { return inner0; }, [&]() { return now; });
    const auto tag = now;
    const AlPid<H3Ack> me = al_self();
    const auto rem_ms = al_fx_div(al_fx_sub(dl_ns, now), int64_t{1000000});
    const auto wait_ms = al_if((rem_ms > int64_t{0}), [&]() { return rem_ms; }, [&]() { return int64_t{0}; });
    (void)(al_monitor(ap));
    (void)(al_send(ap, H3StopDeadline{me, tag, inner_dl}));
    const auto xar_msg = al_recv_timeout(wait_ms); // recv-match
    if (al_is_null(xar_msg)) {
      (void)(sup::exit_actor(ap, al_sym("kill")));
      {
        const auto xar_msg_2 = al_recv_timeout(int64_t{500}); // recv-match
        if (al_is_null(xar_msg_2)) {
          (void)(nullptr);
        } else {
          const auto xar_m = al_at_c<1>(xar_msg_2);
          bool xar_mdone = false;
          if (!xar_mdone && ((al_is_pair(xar_m) &&
            al_eq(al_head(xar_m), al_sym("down")) &&
            (al_is_pair(al_tail(xar_m)) &&
              (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))))) {
            const auto p = al_head(al_tail(xar_m));
            if (al_equal(p, ap)) {
              xar_mdone = true;
              (void)(true);
            }
          }
        }
      }
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<H3Ok>(xar_m)) {
        const auto tg = xar_v->tag;
        const auto v = xar_v->v;
        if (tg == tag) {
          {
            const auto xar_msg_2 = al_recv_timeout(int64_t{2000}); // recv-match
            if (al_is_null(xar_msg_2)) {
              (void)(nullptr);
            } else {
              const auto xar_m_2 = al_at_c<1>(xar_msg_2);
              bool xar_mdone = false;
              if (!xar_mdone && ((al_is_pair(xar_m_2) &&
                al_eq(al_head(xar_m_2), al_sym("down")) &&
                (al_is_pair(al_tail(xar_m_2)) &&
                  (al_is_pair(al_tail(al_tail(xar_m_2))) && al_is_null(al_tail(al_tail(al_tail(xar_m_2))))))))) {
                const auto p = al_head(al_tail(xar_m_2));
                if (al_equal(p, ap)) {
                  xar_mdone = true;
                  (void)(true);
                }
              }
            }
          }
          return (v == int64_t{1});
        }
      }
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        if (al_equal(p, ap)) {
          return false;
        }
      }
      return false;
    }
  }
}

/// Client helper actor: read server unidirectional streams, enforce critical stream uniqueness,
/// drive RFC 9204 QPACK dynamic table streams, and track GOAWAY until the QUIC connection closes.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym client_ctl(q::Quicconn c, int64_t tag, int64_t goaway, std::vector<int64_t> claimed, H3QpackCtx qctx) {
  const auto xar_msg = al_recv_timeout(int64_t{60000}); // recv-match
  if (al_is_null(xar_msg)) {
    if (conn_open(c)) {
      return client_ctl(c, tag, goaway, claimed, qctx);
    } else {
      return client_ctl_closed(goaway);
    }
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (al_is_pair(xar_m) &&
      al_eq(al_head(xar_m), al_sym("down")) &&
      (al_is_pair(al_tail(xar_m)) &&
        (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
      const auto p = al_head(al_tail(xar_m));
      if (al_equal(p, q::quicconn_pid(c))) {
        return client_ctl_closed(goaway);
      }
    }
    if (false) {
      if (tg == tag) {
        if ((sid < int64_t{0}) && (!conn_open(c))) {
          return client_ctl_closed(goaway);
        } else if ((sid >= int64_t{0}) && ((sid & int64_t{2}) == int64_t{0})) {
          (void)(q::quic_close(c, int64_t{259}, "server-initiated bidirectional stream"));
          return client_ctl_closed(goaway);
        } else {
          const auto ntag = al_sys_time_ns();
          const auto me = al_self();
          if (sid >= int64_t{0}) {
            (void)(al_spawn([=]() -> AlVal {
              return uni_stream(c, sid, me, "", true);
            }, nullptr));
          }
          (void)(q::quic_accept_stream_async(c, ntag, int64_t{1000}));
          return client_ctl(c, ntag, goaway, claimed, qctx);
        }
      }
    }
    if (const auto* xar_v = al_get_if<H3Claim>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      const auto ty = xar_v->ty;
      const auto code = h3_uni_check(claimed, ty);
      (void)(al_send(reply, H3Ok{rtag, code}));
      return client_ctl(
        c,
        tag,
        goaway,
        al_if((code == int64_t{0}), [&]() { return al_cons(ty, claimed); }, [&]() { return claimed; }),
        qctx
      );
    }
    if (const auto* xar_v = al_get_if<H3PeerSettings>(xar_m)) {
      const auto pcap = xar_v->qcap;
      const auto pblk = xar_v->qblocked;
      return client_ctl(c, tag, goaway, claimed, h3_qpack_on_settings(c, qctx, pcap, pblk));
    }
    if (const auto* xar_v = al_get_if<H3QpackEncBytes>(xar_m)) {
      const auto chunk = xar_v->data;
      return client_ctl(c, tag, goaway, claimed, h3_qpack_on_enc(c, qctx, chunk));
    }
    if (const auto* xar_v = al_get_if<H3QpackDecBytes>(xar_m)) {
      const auto chunk = xar_v->data;
      return client_ctl(c, tag, goaway, claimed, h3_qpack_on_dec(c, qctx, chunk));
    }
    if (const auto* xar_v = al_get_if<H3QpackEncReq>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      const auto sid = xar_v->sid;
      const auto fields = xar_v->fields;
      return client_ctl(c, tag, goaway, claimed, h3_qpack_do_enc(c, qctx, reply, rtag, sid, fields));
    }
    if (const auto* xar_v = al_get_if<H3QpackDecReq>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      const auto sid = xar_v->sid;
      const auto blk = xar_v->blk;
      return client_ctl(c, tag, goaway, claimed, h3_qpack_do_dec(c, qctx, reply, rtag, sid, blk));
    }
    if (const auto* xar_v = al_get_if<H3QpackCancel>(xar_m)) {
      const auto sid = xar_v->sid;
      return client_ctl(c, tag, goaway, claimed, h3_qpack_cancel_sid(c, qctx, sid));
    }
    if (const auto* xar_v = al_get_if<H3QpackStats>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      (void)(al_send(reply, H3Pair{rtag, qp::qpacktable_insert_count(qctx.enc_tbl), qp::qpacktable_insert_count(qctx.dec_tbl)}));
      return client_ctl(c, tag, goaway, claimed, qctx);
    }
    if (const auto* xar_v = al_get_if<H3GoawaySeen>(xar_m)) {
      const auto id = xar_v->id;
      if ((goaway >= int64_t{0}) && (id > goaway)) {
        (void)(q::quic_close(c, int64_t{264}, "GOAWAY id increased"));
        return client_ctl(c, tag, goaway, claimed, qctx);
      } else {
        (void)(q::quic_set_goaway(c, id));
        return client_ctl(c, tag, id, claimed, qctx);
      }
    }
    if (const auto* xar_v = al_get_if<H3Query>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      (void)(al_send(reply, H3Ok{rtag, goaway}));
      return client_ctl(c, tag, goaway, claimed, qctx);
    }
    if (const auto* xar_v = al_get_if<H3Polling>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      (void)(al_send(reply, H3Ok{rtag, int64_t{1}}));
      return client_ctl(c, tag, goaway, claimed, qctx);
    }
    if (const auto* xar_v = al_get_if<H3Stop>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      (void)(al_send(reply, H3Ok{rtag, goaway}));
      return al_sym("stopped");
    }
    return {};
  }
}

/// Client helper after the QUIC connection closed: answer queries without polling the connection.
// local
// effects: !actors
[[nodiscard]] AlSym client_ctl_closed(int64_t goaway) {
  const auto xar_msg = al_recv_timeout(int64_t{60000}); // recv-match
  if (al_is_null(xar_msg)) {
    return al_sym("closed");
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<H3GoawaySeen>(xar_m)) {
      const auto id = xar_v->id;
      return client_ctl_closed(al_if((goaway < int64_t{0}), [&]() { return id; }, [&]() { return goaway; }));
    }
    if (const auto* xar_v = al_get_if<H3Claim>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      (void)(al_send(reply, H3Ok{rtag, int64_t{0}}));
      return client_ctl_closed(goaway);
    }
    if (const auto* xar_v = al_get_if<H3Query>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      (void)(al_send(reply, H3Ok{rtag, goaway}));
      return client_ctl_closed(goaway);
    }
    if (const auto* xar_v = al_get_if<H3Polling>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      (void)(al_send(reply, H3Ok{rtag, int64_t{0}}));
      return client_ctl_closed(goaway);
    }
    if (const auto* xar_v = al_get_if<H3QpackStats>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      (void)(al_send(reply, H3Pair{rtag, int64_t{0}, int64_t{0}}));
      return client_ctl_closed(goaway);
    }
    if (const auto* xar_v = al_get_if<H3QpackDecReq>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      (void)(al_send(reply, H3DecReply{rtag, std::nullopt, int64_t{512}}));
      return client_ctl_closed(goaway);
    }
    if (const auto* xar_v = al_get_if<H3QpackEncReq>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      const auto fields = xar_v->fields;
      (void)(al_send(reply, H3EncReply{rtag, qpack_encode_field_section(fields)}));
      return client_ctl_closed(goaway);
    }
    if (const auto* xar_v = al_get_if<H3QpackCancel>(xar_m)) {
      (void)xar_v;
      return client_ctl_closed(goaway);
    }
    if (const auto* xar_v = al_get_if<H3Stop>(xar_m)) {
      const auto reply = xar_v->reply;
      const auto rtag = xar_v->tag;
      (void)(al_send(reply, H3Ok{rtag, goaway}));
      return al_sym("closed");
    }
    return {};
  }
}

/// Connect to an HTTP/3 server with explicit RFC 9204 QPACK dynamic table capacity and blocked-stream cap.
// effects: (!io !actors !fs-ro)
[[nodiscard]] std::optional<H3Client> acr_h3_connect_qpack(std::string host, int64_t port, q::Quicconfig cfg, int64_t tmo, int64_t qpack_cap, int64_t qpack_blocked) {
  const auto c = q::quic_connect(host, port, cfg, tmo);
  const auto qc = [&]() -> AlVal {
    if (qpack_cap < int64_t{0}) {
      return int64_t{0};
    } else if (qpack_cap > int64_t{65536}) {
      return int64_t{65536};
    } else {
      return qpack_cap;
    }
  }();
  const auto qb = [&]() -> AlVal {
    if (qpack_blocked < int64_t{0}) {
      return int64_t{0};
    } else if (qpack_blocked > int64_t{1024}) {
      return int64_t{1024};
    } else {
      return qpack_blocked;
    }
  }();
  if (al_is_null(c)) {
    return std::nullopt;
  } else {
    const auto ctl = q::quic_open_stream(c, nullptr);
    if ((ctl < int64_t{0}) ||
      (!(al_truthy(q::quic_stream_send(c, ctl, control_preface(qc, qb), nullptr))))) {
      (void)(q::quic_close(c, int64_t{258}, "control stream"));
      return std::nullopt;
    } else {
      const auto qs = open_qpack_streams(c, qc);
      const auto qctx = h3_qpack_new(qc, qb, al_head(qs), al_tail(qs));
      const auto p = al_spawn([=]() -> AlVal {
        const auto tag = al_sys_time_ns();
        (void)(al_monitor(q::quicconn_pid(c)));
        (void)(q::quic_accept_stream_async(c, tag, int64_t{1000}));
        return client_ctl(c, tag, int64_t{-1}, {}, qctx);
      }, nullptr);
      return make_h3client(c, ctl, p, host, (qc > int64_t{0}));
    }
  }
}

/// Connect to an HTTP/3 server with static QPACK (SETTINGS_QPACK_MAX_TABLE_CAPACITY = 0).
// effects: (!io !actors !fs-ro)
[[nodiscard]] std::optional<H3Client> acr_h3_connect(std::string host, int64_t port, q::Quicconfig cfg, int64_t tmo) {
  return acr_h3_connect_qpack(host, port, cfg, tmo, int64_t{0}, int64_t{0});
}

/// Return a copy of cl sending explicit RFC 9114 :authority (e.g. "host:port") on requests.
[[nodiscard]] H3Client acr_h3_client_with_authority(H3Client cl, std::string authority) {
  return h3client_with_host(cl, authority);
}

/// Wait up to rem-ms for H3Pair(tag) from ctl, fast-failing if ctl exits (zero leaked monitors).
// local
// effects: !actors
[[nodiscard]] std::pair<int64_t, int64_t> h3_await_pair(AlPid<H3Ctl> ctl, int64_t tag, int64_t slice, int64_t rem) {
  const auto w = [&]() -> AlVal {
    if (rem <= int64_t{0}) {
      return int64_t{0};
    } else if (rem < slice) {
      return rem;
    } else {
      return slice;
    }
  }();
  const auto got = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(w); // recv-match
    if (al_is_null(xar_msg)) {
      return al_cons(nullptr, al_cons(int64_t{0}, int64_t{0}));
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<H3Pair>(xar_m)) {
        const auto tg = xar_v->tag;
        const auto a = xar_v->a;
        const auto b = xar_v->b;
        if (tg == tag) {
          return al_cons(true, al_cons(a, b));
        }
      }
      return nullptr;
    }
  }();
  if (al_truthy(al_head(got))) {
    return al_tail(got);
  } else if (al_fx_sub(rem, w) <= int64_t{0}) {
    return std::pair<int64_t, int64_t>{int64_t{0}, int64_t{0}};
  } else if (_x_acr_rt_pid_alive(ctl)) {
    return h3_await_pair(
      ctl,
      tag,
      al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{500}; }),
      al_fx_sub(rem, w)
    );
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return std::pair<int64_t, int64_t>{int64_t{0}, int64_t{0}};
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<H3Pair>(xar_m)) {
        const auto tg = xar_v->tag;
        const auto a = xar_v->a;
        const auto b = xar_v->b;
        if (tg == tag) {
          return std::pair<int64_t, int64_t>{a, b};
        }
      }
      return {};
    }
  }
}

/// Wait up to rem-ms for H3Ok(tag) from ctl, fast-failing if ctl exits (zero leaked monitors).
// local
// effects: !actors
[[nodiscard]] int64_t h3_await_ok(AlPid<H3Ctl> ctl, int64_t tag, int64_t slice, int64_t rem) {
  const auto w = [&]() -> AlVal {
    if (rem <= int64_t{0}) {
      return int64_t{0};
    } else if (rem < slice) {
      return rem;
    } else {
      return slice;
    }
  }();
  const auto got = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(w); // recv-match
    if (al_is_null(xar_msg)) {
      return al_cons(nullptr, int64_t{-1});
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<H3Ok>(xar_m)) {
        const auto tg = xar_v->tag;
        const auto v = xar_v->v;
        if (tg == tag) {
          return al_cons(true, v);
        }
      }
      return nullptr;
    }
  }();
  if (al_truthy(al_head(got))) {
    return al_tail(got);
  } else if (al_fx_sub(rem, w) <= int64_t{0}) {
    return int64_t{-1};
  } else if (_x_acr_rt_pid_alive(ctl)) {
    return h3_await_ok(
      ctl,
      tag,
      al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{500}; }),
      al_fx_sub(rem, w)
    );
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return int64_t{-1};
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<H3Ok>(xar_m)) {
        const auto tg = xar_v->tag;
        const auto v = xar_v->v;
        if (tg == tag) {
          return v;
        }
      }
      return {};
    }
  }
}

/// Return (encoder-insert-count . decoder-insert-count) for an HTTP/3 client connection (fast-fails if closed).
// effects: (!io !actors)
[[nodiscard]] std::pair<int64_t, int64_t> acr_h3_qpack_stats(H3Client cl) {
  const auto ctl = cl.ctl;
  if (!_x_acr_rt_pid_alive(ctl)) {
    return std::pair<int64_t, int64_t>{int64_t{0}, int64_t{0}};
  } else {
    const auto tag = al_sys_time_ns();
    (void)(al_send(ctl, H3QpackStats{al_self(), tag}));
    return h3_await_pair(ctl, tag, int64_t{25}, int64_t{5000});
  }
}

/// GOAWAY stream id received from the server, or -1 when none arrived yet or the client is closed.
// effects: (!io !actors)
[[nodiscard]] int64_t acr_h3_goaway(H3Client cl) {
  const auto ctl = cl.ctl;
  if (!_x_acr_rt_pid_alive(ctl)) {
    return int64_t{-1};
  } else {
    const auto tag = al_sys_time_ns();
    (void)(al_send(ctl, H3Query{al_self(), tag}));
    return h3_await_ok(ctl, tag, int64_t{25}, int64_t{5000});
  }
}

/// Diagnostic hook: 1 while the client helper still polls the QUIC connection for peer streams, 0
/// once it noticed the connection is gone, -1 when the helper does not answer or is closed.
// effects: (!io !actors)
[[nodiscard]] int64_t acr_h3_client_polling(H3Client cl) {
  const auto ctl = cl.ctl;
  if (!_x_acr_rt_pid_alive(ctl)) {
    return int64_t{-1};
  } else {
    const auto tag = al_sys_time_ns();
    (void)(al_send(ctl, H3Polling{al_self(), tag}));
    return h3_await_ok(ctl, tag, int64_t{25}, int64_t{5000});
  }
}

/// Send one request on a new bidirectional stream (single-RPC quic-stream-rpc when static, or explicit
/// stream open + stream-scoped QPACK dynamic encoding when QPACK is enabled) and wait up to tmo ms.
// effects: (!io !actors)
[[nodiscard]] std::optional<H3Response> acr_h3_request(H3Client cl, std::string method, std::string path, std::vector<std::pair<std::string, std::string>> headers, std::string body, int64_t tmo) {
  return acr_h3_request_cap(cl, method, path, headers, body, tmo, int64_t{-1});
}

/// As acr-h3-request, but with max-bytes >= 0 a response whose DATA payload exceeds max-bytes is refused while
/// it streams in: only its stream is cancelled (H3_REQUEST_CANCELLED) and nil is returned, so the shared QUIC
/// connection keeps serving concurrent and later requests. A timed-out request is cancelled the same way.
// effects: (!io !actors)
[[nodiscard]] std::optional<H3Response> acr_h3_request_cap(H3Client cl, std::string method, std::string path, std::vector<std::pair<std::string, std::string>> headers, std::string body, int64_t tmo, int64_t max_bytes) {
  (void)(acr_h3_request_cap_result(cl, method, path, headers, body, tmo, max_bytes));
  if (false) {
    return r;
  }
  if (false) {
    return std::nullopt;
  }
  return std::nullopt;
}

/// Capped request with a diagnostic result. 'frame-budget means too many empty DATA or extension frames;
/// 'too-large, 'timeout, 'transport and 'invalid-response distinguish other known failures.
// effects: (!io !actors)
[[nodiscard]] res::Result<H3Response, AlSym> acr_h3_request_cap_result(H3Client cl, std::string method, std::string path, std::vector<std::pair<std::string, std::string>> headers, std::string body, int64_t tmo, int64_t max_bytes) {
  const auto c = cl.conn;
  const auto qon = cl.qpack;
  const auto base = al_list(
    al_cons(":method", method),
    al_cons(":scheme", "https"),
    al_cons(":authority", cl.host),
    al_cons(":path", path)
  );
  const auto tail = al_if((al_len(body) > int64_t{0}), [&]() { return al_list(al_cons("content-length", al_str(al_len(body)))); }, [&]() { return nullptr; });
  const auto fields = [&]() -> AlVal {
    if (al_list_empty(headers)) {
      if (al_list_empty(tail)) {
        return base;
      } else {
        return al_append(base, tail);
      }
    } else {
      return al_append(al_append(base, user_headers(lower_headers(headers, {}), {})), tail);
    }
  }();
  const auto tmo_c = h3_clamp_ms(tmo);
  const auto deadline = al_fx_add(al_sys_time_ns(), al_fx_mul(tmo_c, int64_t{1000000}));
  const auto sc0 = make_h3scan(
    int64_t{-1},
    int64_t{0},
    int64_t{0},
    "",
    ignorable_frame_limit(),
    int64_t{0},
    int64_t{0}
  );
  if (!al_truthy(qon)) {
    const auto wire = h3_encode_frames(al_cons(H3Headers{qpack_encode_field_section(fields)}, data_frames(body, int64_t{0}, {})));
    const auto r0 = q::quic_stream_rpc(c, wire, tmo_c);
    if (al_is_null(r0)) {
      return res::err(al_sym("transport"));
    } else {
      const auto sid = al_head(r0);
      const auto first = al_head(al_tail(r0));
      return finish_response(
        cl,
        sid,
        read_response(
          c,
          sid,
          std::vector<std::string>{first},
          al_len(first),
          scan_chunk(sc0, first, int64_t{0}),
          al_truthy(al_tail(al_tail(r0))),
          max_bytes,
          deadline
        ),
        al_equal(method, "HEAD"),
        deadline
      );
    }
  } else if (acr_h3_goaway(cl) >= int64_t{0}) {
    return res::err(al_sym("transport"));
  } else {
    const auto sid = q::quic_open_stream(c, true);
    if (sid < int64_t{0}) {
      return res::err(al_sym("transport"));
    } else {
      const auto hblk = qpack_rpc_enc(cl.ctl, sid, fields);
      const auto wire = h3_encode_frames(al_cons(H3Headers{hblk}, data_frames(body, int64_t{0}, {})));
      [[maybe_unused]] const auto _s = q::quic_stream_send_async(c, sid, wire, true);
      return finish_response(
        cl,
        sid,
        read_response(
          c,
          sid,
          std::vector<std::string>{""},
          int64_t{0},
          sc0,
          false,
          max_bytes,
          deadline
        ),
        al_equal(method, "HEAD"),
        deadline
      );
    }
  }
}

/// Parse the response or return a stream-local error. Only framing violations close the connection. Dynamic-QPACK
/// decodes share the request deadline, and a parse cut short by it reports 'timeout.
// local
// effects: (!io !actors)
[[nodiscard]] res::Result<H3Response, AlSym> finish_response(H3Client cl, int64_t sid, std::pair<AlSym, std::string> rr, bool head, int64_t deadline) {
  const auto c = cl.conn;
  const auto qon = cl.qpack;
  const auto tag = al_head(rr);
  const auto parsed = al_if(al_eq(tag, al_sym("ok")), [&]() { return parse_message_opt(al_tail(rr), sid, cl.ctl, true, al_truthy(qon), deadline); }, [&]() { return make_h3parsed(int64_t{0}, nullptr, int64_t{-1}, ""); });
  const auto code = parsed.code;
  const auto pr = parsed_response(parsed, head);
  if (code > int64_t{0}) {
    (void)(q::quic_close(c, code, "frame not allowed on request stream"));
    return res::err(al_sym("invalid-response"));
  } else if (!al_is_null(pr)) {
    return res::ok(pr);
  } else {
    if (al_truthy(qon)) {
      (void)(al_send(cl.ctl, H3QpackCancel{sid}));
    }
    if (al_eq(tag, al_sym("frame-budget"))) {
      (void)(cancel_stream(c, sid, int64_t{263}));
    } else if (al_eq(tag, al_sym("too-large")) || al_eq(tag, al_sym("timeout"))) {
      (void)(cancel_stream(c, sid, int64_t{268}));
    } else {
      (void)(nullptr);
    }
    return res::err(
      [&]() -> AlVal {
        if (!(al_eq(tag, al_sym("ok")))) {
          return tag;
        } else if (code < int64_t{0}) {
          return al_sym("timeout");
        } else {
          return al_sym("invalid-response");
        }
      }()
    );
  }
}

/// Close the client: GOAWAY on the control stream, stop the helper (consuming its DOWN), then close QUIC.
// effects: (!io !actors)
[[nodiscard]] bool acr_h3_close(H3Client cl) {
  const auto c = cl.conn;
  const auto ctl = cl.ctl;
  if (_x_acr_rt_pid_alive(ctl)) {
    const auto tag = al_sys_time_ns();
    (void)(q::quic_stream_send(c, cl.ctl_sid, h3_encode_frame(H3Goaway{int64_t{0}}), nullptr));
    (void)(al_monitor(ctl));
    (void)(al_send(ctl, H3Stop{al_self(), tag}));
    const auto xar_msg = al_recv_timeout(int64_t{2000}); // recv-match
    if (al_is_null(xar_msg)) {
      (void)(nullptr);
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      bool xar_mdone = false;
      if (const auto* xar_v = al_get_if<H3Ok>(xar_m); !xar_mdone && xar_v != nullptr) {
        const auto tg = xar_v->tag;
        if (tg == tag) {
          xar_mdone = true;
          {
            const auto xar_msg_2 = al_recv_timeout(int64_t{2000}); // recv-match
            if (al_is_null(xar_msg_2)) {
              (void)(nullptr);
            } else {
              const auto xar_m_2 = al_at_c<1>(xar_msg_2);
              bool xar_mdone_2 = false;
              if (!xar_mdone_2 && ((al_is_pair(xar_m_2) &&
                al_eq(al_head(xar_m_2), al_sym("down")) &&
                (al_is_pair(al_tail(xar_m_2)) &&
                  (al_is_pair(al_tail(al_tail(xar_m_2))) && al_is_null(al_tail(al_tail(al_tail(xar_m_2))))))))) {
                const auto p = al_head(al_tail(xar_m_2));
                if (al_equal(p, ctl)) {
                  xar_mdone_2 = true;
                  (void)(true);
                }
              }
            }
          }
          (void)(true);
        }
      }
      if (!xar_mdone && ((al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))))) {
        const auto p = al_head(al_tail(xar_m));
        if (al_equal(p, ctl)) {
          xar_mdone = true;
          (void)(true);
        }
      }
    }
  }
  return al_truthy(q::quic_close(c, int64_t{256}, "client done"));
}

}  // namespace acr_h3

