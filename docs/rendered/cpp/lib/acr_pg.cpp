// [Alien pure view (cpp) | 94 fns, 7 structs | 16 effectful]
// effects: spawn=1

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
inline AlVal al_recv() { return nullptr; }
inline AlVal al_recv_timeout(const AlVal&) { return nullptr; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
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
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
inline std::string al_bytes_u64(int64_t) { return std::string(8, '\0'); }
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

namespace acr_pg {

struct PgQueryReply;
struct PgCloseReply;
using PgConnReply = std::variant<PgQueryReply, PgCloseReply>;

// export: pg-protocol-v3, pg-max-msg-len, pg-max-cols, pg-max-rows, pg-max-result-bytes, pg-max-startup-msgs, pg-max-query-msgs, pg-max-startup-len, pg-max-err-fields, pg-max-timeout-ms, pgcoldesc, make-pgcoldesc, pgcoldesc-p, pgcoldesc-name, pgcoldesc-table-oid, pgcoldesc-attr-num, pgcoldesc-type-oid, pgcoldesc-type-size, pgcoldesc-type-mod, pgcoldesc-fmt-code, pgmsg, pgauthok, pgauthcleartext, pgauthmd5, pgauthunsupported, pgparamstatus, pgbackendkey, pgreadyforquery, pgrowdesc, pgdatarow, pgcmdcomplete, pgemptyquery, pgerrorresp, pgnoticeresp, pgunknown, pgqueryresult, make-pgqueryresult, pgqueryresult-p, pgqueryresult-cols, pgqueryresult-rows, pgqueryresult-command-tag, pgconn, make-pgconn, pgconn-p, pgconn-actor, pgconn-backend-pid, pgconn-backend-secret, pgconn-params, pgconn-timeout-ms, pgconnmsg, pgreqquery, pgreqclose, pgconnreply, pgqueryreply, pgclosereply, pg-md5-hex, pg-md5-password, pg-error-message, pg-encode-startup, pg-encode-password, pg-encode-query, pg-encode-terminate, pg-encode-copy-fail, pg-encode-auth-ok, pg-encode-auth-cleartext, pg-encode-auth-md5, pg-encode-param-status, pg-encode-backend-key, pg-encode-ready, pg-encode-row-desc, pg-encode-data-row, pg-encode-cmd-complete, pg-encode-error, pg-decode-msg-at, pg-decode-msg, pg-connect, pg-query, pg-close

// namespace net = acr_net  (import acr_net)
// namespace ref = acr_ref  (import acr_ref)
// using namespace result  (import result)

/// Metadata describing one column from a PostgreSQL RowDescription message.
struct PgColDesc {
  std::string name;
  int64_t table_oid;
  int64_t attr_num;
  int64_t type_oid;
  int64_t type_size;
  int64_t type_mod;
  int64_t fmt_code;
};

[[nodiscard]] inline PgColDesc make_pgcoldesc(std::string name, int64_t table_oid, int64_t attr_num, int64_t type_oid, int64_t type_size, int64_t type_mod, int64_t fmt_code) {
  return PgColDesc{std::move(name), std::move(table_oid), std::move(attr_num), std::move(type_oid), std::move(type_size), std::move(type_mod), std::move(fmt_code)};
}

/// Decoded PostgreSQL v3.0 backend wire message.
struct PgAuthOk {};

struct PgAuthCleartext {};

struct PgAuthMD5 {
  std::string salt;
};

struct PgAuthUnsupported {
  int64_t code;
};

struct PgParamStatus {
  std::string name;
  std::string val;
};

struct PgBackendKey {
  int64_t pid;
  int64_t secret;
};

struct PgReadyForQuery {
  int64_t status;
};

struct PgRowDesc {
  std::vector<PgColDesc> cols;
};

struct PgDataRow {
  std::vector<std::optional<std::string>> fields;
};

struct PgCmdComplete {
  std::string tag;
};

struct PgEmptyQuery {};

struct PgErrorResp {
  std::vector<std::pair<int64_t, std::string>> fields;
};

struct PgNoticeResp {
  std::vector<std::pair<int64_t, std::string>> fields;
};

struct PgUnknown {
  int64_t tag;
  std::string body;
};

using PgMsg = std::variant<PgAuthOk, PgAuthCleartext, PgAuthMD5, PgAuthUnsupported, PgParamStatus, PgBackendKey, PgReadyForQuery, PgRowDesc, PgDataRow, PgCmdComplete, PgEmptyQuery, PgErrorResp, PgNoticeResp, PgUnknown>;

/// Result of a PostgreSQL simple query containing columns, rows (nil = SQL NULL), and command tag.
struct PgQueryResult {
  std::vector<PgColDesc> cols;
  std::vector<std::vector<std::optional<std::string>>> rows;
  std::string command_tag;
};

[[nodiscard]] inline PgQueryResult make_pgqueryresult(std::vector<PgColDesc> cols, std::vector<std::vector<std::optional<std::string>>> rows, std::string command_tag) {
  return PgQueryResult{std::move(cols), std::move(rows), std::move(command_tag)};
}

/// Typed request protocol sent to a PostgreSQL connection actor.
struct PgReqQuery {
  AlPid<AlBox<PgConnReply>> reply;
  int64_t ref;
  std::string sql;
};

struct PgReqClose {
  AlPid<AlBox<PgConnReply>> reply;
  int64_t ref;
};

using PgConnMsg = std::variant<PgReqQuery, PgReqClose>;

/// Typed response protocol returned by a PostgreSQL connection actor.
struct PgQueryReply {
  int64_t ref;
  Result<PgQueryResult, std::string> res;
};

struct PgCloseReply {
  int64_t ref;
  bool ok;
};

/// Live PostgreSQL connection handle wrapping its typed actor, startup session metadata, and the
/// per-request timeout bounding each query end to end.
struct PgConn {
  AlPid<PgConnMsg> actor;
  int64_t backend_pid;
  int64_t backend_secret;
  std::vector<std::pair<std::string, std::string>> params;
  int64_t timeout_ms;
};

[[nodiscard]] inline PgConn make_pgconn(AlPid<PgConnMsg> actor, int64_t backend_pid, int64_t backend_secret, std::vector<std::pair<std::string, std::string>> params, int64_t timeout_ms) {
  return PgConn{std::move(actor), std::move(backend_pid), std::move(backend_secret), std::move(params), std::move(timeout_ms)};
}

/// Internal startup state accumulated between authentication and ReadyForQuery.
struct PgStartupState {
  int64_t pid;
  int64_t secret;
  std::vector<std::pair<std::string, std::string>> params;
  std::string buf;
};

[[nodiscard]] inline PgStartupState make_pgstartupstate(int64_t pid, int64_t secret, std::vector<std::pair<std::string, std::string>> params, std::string buf) {
  return PgStartupState{std::move(pid), std::move(secret), std::move(params), std::move(buf)};
}

struct PgColDesc;
struct PgQueryResult;
struct PgConn;
struct PgStartupState;
[[nodiscard]] Result<std::pair<PgMsg, std::pair<std::string, int64_t>>, std::string> read_one_pg_msg(int64_t fd, std::pair<std::string, int64_t> cur, int64_t deadline);

/// PostgreSQL v3.0 protocol version number (3 << 16 = 196608).
[[nodiscard]] int64_t pg_protocol_v3() {
  return int64_t{196608};
}

/// Maximum wire message length accepted (16 MiB, including the 4-byte length field).
[[nodiscard]] int64_t pg_max_msg_len() {
  return int64_t{16777216};
}

/// Maximum number of columns accepted in RowDescription or DataRow.
[[nodiscard]] int64_t pg_max_cols() {
  return int64_t{4096};
}

/// Maximum number of rows buffered in a single simple-query result.
[[nodiscard]] int64_t pg_max_rows() {
  return int64_t{100000};
}

/// Maximum DataRow payload bytes buffered in a single simple-query result (64 MiB).
[[nodiscard]] int64_t pg_max_result_bytes() {
  return int64_t{67108864};
}

/// Maximum backend messages accepted during startup before ReadyForQuery.
[[nodiscard]] int64_t pg_max_startup_msgs() {
  return int64_t{4096};
}

/// Maximum non-DataRow backend messages accepted while one simple query awaits ReadyForQuery.
[[nodiscard]] int64_t pg_max_query_msgs() {
  return int64_t{65536};
}

/// Maximum StartupMessage length (the PostgreSQL server's own MAX_STARTUP_PACKET_LENGTH).
[[nodiscard]] int64_t pg_max_startup_len() {
  return int64_t{10000};
}

/// Maximum field pairs accepted in a single ErrorResponse or NoticeResponse message.
[[nodiscard]] int64_t pg_max_err_fields() {
  return int64_t{256};
}

/// Largest accepted per-request timeout-ms for PostgreSQL connections (1 hour); timeouts must be >= 1.
[[nodiscard]] int64_t pg_max_timeout_ms() {
  return int64_t{3600000};
}

/// Mask an integer to unsigned 32-bit range (0 .. 4294967295).
// local
[[nodiscard]] int64_t u32(int64_t x) {
  return (x & int64_t{4294967295LL});
}

/// Wrapping unsigned 32-bit addition.
// local
[[nodiscard]] int64_t u32_plus_(int64_t a, int64_t b) {
  return u32(al_fx_add(a, b));
}

/// Unsigned 32-bit left rotation by n bits (1 <= n <= 31).
// local
[[nodiscard]] int64_t u32_rotl(int64_t v, int64_t n) {
  return u32((al_shl(v, n) | al_shr(u32(v), al_fx_sub(int64_t{32}, n))));
}

/// Encode an integer as 2 big-endian bytes via a single bytes-u32 slice.
// local
[[nodiscard]] std::string encode_i16_be(int64_t v) {
  return al_sub(al_bytes_u32(((al_shr(v, int64_t{8}) & int64_t{255}) | al_shl((v & int64_t{255}), int64_t{8}))), int64_t{0}, int64_t{2});
}

/// Encode an integer as 4 big-endian bytes in one allocation via bytes-u32.
// local
[[nodiscard]] std::string encode_i32_be(int64_t v) {
  return al_bytes_u32(((al_shr(v, int64_t{24}) & int64_t{255}) | (al_shl((al_shr(v, int64_t{16}) & int64_t{255}), int64_t{8}) | (al_shl((al_shr(v, int64_t{8}) & int64_t{255}), int64_t{16}) | al_shl((v & int64_t{255}), int64_t{24})))));
}

/// Encode the 5-byte PostgreSQL message header (tag byte + 4-byte BE length) via bytes-u64.
// local
[[nodiscard]] std::string encode_msg_hdr(int64_t tag, int64_t mlen) {
  return al_sub(al_bytes_u64(((tag & int64_t{255}) | (al_shl((al_shr(mlen, int64_t{24}) & int64_t{255}), int64_t{8}) | (al_shl((al_shr(mlen, int64_t{16}) & int64_t{255}), int64_t{16}) | (al_shl((al_shr(mlen, int64_t{8}) & int64_t{255}), int64_t{24}) | al_shl((mlen & int64_t{255}), int64_t{32})))))), int64_t{0}, int64_t{5});
}

/// Decode an unsigned 16-bit big-endian integer at pos.
// local
[[nodiscard]] int64_t decode_u16_be(std::string s, int64_t pos) {
  return (al_shl(al_at(s, pos), int64_t{8}) | al_at(s, al_fx_add(pos, int64_t{1})));
}

/// Decode a signed 16-bit big-endian integer at pos.
// local
[[nodiscard]] int64_t decode_i16_be(std::string s, int64_t pos) {
  const auto u = decode_u16_be(s, pos);
  if (u >= int64_t{32768}) {
    return al_fx_sub(u, int64_t{65536});
  } else {
    return u;
  }
}

/// Decode an unsigned 32-bit big-endian integer at pos.
// local
[[nodiscard]] int64_t decode_u32_be(std::string s, int64_t pos) {
  return (al_shl(al_at(s, pos), int64_t{24}) | (al_shl(al_at(s, al_fx_add(pos, int64_t{1})), int64_t{16}) | (al_shl(al_at(s, al_fx_add(pos, int64_t{2})), int64_t{8}) | al_at(s, al_fx_add(pos, int64_t{3})))));
}

/// Decode a signed 32-bit big-endian integer at pos.
// local
[[nodiscard]] int64_t decode_i32_be(std::string s, int64_t pos) {
  const auto u = decode_u32_be(s, pos);
  if (u >= int64_t{2147483648LL}) {
    return al_fx_sub(u, int64_t{4294967296LL});
  } else {
    return u;
  }
}

/// Decode an unsigned 32-bit little-endian integer at pos.
// local
[[nodiscard]] int64_t decode_u32_le(std::string s, int64_t pos) {
  return (al_at(s, pos) | (al_shl(al_at(s, al_fx_add(pos, int64_t{1})), int64_t{8}) | (al_shl(al_at(s, al_fx_add(pos, int64_t{2})), int64_t{16}) | al_shl(al_at(s, al_fx_add(pos, int64_t{3})), int64_t{24}))));
}

/// Return the 64-entry RFC 1321 MD5 sine constant table.
// local
[[nodiscard]] std::vector<int64_t> md5_k_table() {
  return std::vector<int64_t>{
    int64_t{3614090360LL},
    int64_t{3905402710LL},
    int64_t{606105819},
    int64_t{3250441966LL},
    int64_t{4118548399LL},
    int64_t{1200080426},
    int64_t{2821735955LL},
    int64_t{4249261313LL},
    int64_t{1770035416},
    int64_t{2336552879LL},
    int64_t{4294925233LL},
    int64_t{2304563134LL},
    int64_t{1804603682},
    int64_t{4254626195LL},
    int64_t{2792965006LL},
    int64_t{1236535329},
    int64_t{4129170786LL},
    int64_t{3225465664LL},
    int64_t{643717713},
    int64_t{3921069994LL},
    int64_t{3593408605LL},
    int64_t{38016083},
    int64_t{3634488961LL},
    int64_t{3889429448LL},
    int64_t{568446438},
    int64_t{3275163606LL},
    int64_t{4107603335LL},
    int64_t{1163531501},
    int64_t{2850285829LL},
    int64_t{4243563512LL},
    int64_t{1735328473},
    int64_t{2368359562LL},
    int64_t{4294588738LL},
    int64_t{2272392833LL},
    int64_t{1839030562},
    int64_t{4259657740LL},
    int64_t{2763975236LL},
    int64_t{1272893353},
    int64_t{4139469664LL},
    int64_t{3200236656LL},
    int64_t{681279174},
    int64_t{3936430074LL},
    int64_t{3572445317LL},
    int64_t{76029189},
    int64_t{3654602809LL},
    int64_t{3873151461LL},
    int64_t{530742520},
    int64_t{3299628645LL},
    int64_t{4096336452LL},
    int64_t{1126891415},
    int64_t{2878612391LL},
    int64_t{4237533241LL},
    int64_t{1700485571},
    int64_t{2399980690LL},
    int64_t{4293915773LL},
    int64_t{2240044497LL},
    int64_t{1873313359},
    int64_t{4264355552LL},
    int64_t{2734768916LL},
    int64_t{1309151649},
    int64_t{4149444226LL},
    int64_t{3174756917LL},
    int64_t{718787259},
    int64_t{3951481745LL},
  };
}

/// Return the 64-entry RFC 1321 MD5 per-round rotation shift counts.
// local
[[nodiscard]] std::vector<int64_t> md5_s_table() {
  return std::vector<int64_t>{
    int64_t{7},
    int64_t{12},
    int64_t{17},
    int64_t{22},
    int64_t{7},
    int64_t{12},
    int64_t{17},
    int64_t{22},
    int64_t{7},
    int64_t{12},
    int64_t{17},
    int64_t{22},
    int64_t{7},
    int64_t{12},
    int64_t{17},
    int64_t{22},
    int64_t{5},
    int64_t{9},
    int64_t{14},
    int64_t{20},
    int64_t{5},
    int64_t{9},
    int64_t{14},
    int64_t{20},
    int64_t{5},
    int64_t{9},
    int64_t{14},
    int64_t{20},
    int64_t{5},
    int64_t{9},
    int64_t{14},
    int64_t{20},
    int64_t{4},
    int64_t{11},
    int64_t{16},
    int64_t{23},
    int64_t{4},
    int64_t{11},
    int64_t{16},
    int64_t{23},
    int64_t{4},
    int64_t{11},
    int64_t{16},
    int64_t{23},
    int64_t{4},
    int64_t{11},
    int64_t{16},
    int64_t{23},
    int64_t{6},
    int64_t{10},
    int64_t{15},
    int64_t{21},
    int64_t{6},
    int64_t{10},
    int64_t{15},
    int64_t{21},
    int64_t{6},
    int64_t{10},
    int64_t{15},
    int64_t{21},
    int64_t{6},
    int64_t{10},
    int64_t{15},
    int64_t{21},
  };
}

/// Produce a string of count zero bytes.
// local
[[nodiscard]] std::string zero_bytes(int64_t count, std::vector<std::string> acc) {
  if (count <= int64_t{0}) {
    return al_bytes_concat(acc);
  } else {
    return zero_bytes(al_fx_sub(count, int64_t{1}), al_cons(al_bytes_byte(int64_t{0}), acc));
  }
}

/// Pad input bytes per RFC 1321 (0x80 + zeros to 56 mod 64 + 64-bit LE bit length).
// local
[[nodiscard]] std::string md5_pad(std::string msg) {
  const auto n = al_len(msg);
  const auto rem = al_mod(al_fx_add(n, int64_t{1}), int64_t{64});
  const auto pad_zeros = al_if((rem <= int64_t{56}), [&]() { return al_fx_sub(int64_t{56}, rem); }, [&]() { return al_fx_sub(int64_t{120}, rem); });
  const auto bit_lo = u32(al_shl(n, int64_t{3}));
  const auto bit_hi = u32(al_shr(n, int64_t{29}));
  return al_bytes_concat(al_list(
    msg,
    al_bytes_byte(int64_t{128}),
    zero_bytes(pad_zeros, {}),
    al_bytes_u32(bit_lo),
    al_bytes_u32(bit_hi)
  ));
}

/// Execute the 64 MD5 compression rounds on one 64-byte block at block-off.
// local
[[nodiscard]] std::tuple<int64_t, int64_t, int64_t, int64_t> md5_rounds(std::string blk, int64_t off, std::vector<int64_t> ktab, std::vector<int64_t> stab, int64_t i, int64_t a, int64_t b, int64_t c, int64_t d) {
  if (i == int64_t{64}) {
    return std::make_tuple(a, b, c, d);
  } else {
    const auto f = [&]() -> AlVal {
      if (i < int64_t{16}) {
        return u32(((b & c) | ((b ^ int64_t{4294967295LL}) & d)));
      } else if (i < int64_t{32}) {
        return u32(((d & b) | ((d ^ int64_t{4294967295LL}) & c)));
      } else if (i < int64_t{48}) {
        return u32((b ^ (c ^ d)));
      } else {
        return u32((c ^ (b | (d ^ int64_t{4294967295LL}))));
      }
    }();
    const auto g = [&]() -> AlVal {
      if (i < int64_t{16}) {
        return i;
      } else if (i < int64_t{32}) {
        return al_mod(al_fx_add(al_fx_mul(int64_t{5}, i), int64_t{1}), int64_t{16});
      } else if (i < int64_t{48}) {
        return al_mod(al_fx_add(al_fx_mul(int64_t{3}, i), int64_t{5}), int64_t{16});
      } else {
        return al_mod(al_fx_mul(int64_t{7}, i), int64_t{16});
      }
    }();
    const auto mg = decode_u32_le(blk, al_fx_add(off, al_fx_mul(g, int64_t{4})));
    const auto ki = al_vec_ref(ktab, i);
    const auto si = al_vec_ref(stab, i);
    const auto tmp = u32_plus_(a, u32_plus_(f, u32_plus_(ki, mg)));
    const auto nb = u32_plus_(b, u32_rotl(tmp, si));
    return md5_rounds(blk, off, ktab, stab, al_fx_add(i, int64_t{1}), d, nb, b, c);
  }
}

/// Process all 64-byte blocks of the padded message sequentially.
// local
[[nodiscard]] std::tuple<int64_t, int64_t, int64_t, int64_t> md5_blocks(std::string padded, int64_t n, int64_t off, std::vector<int64_t> ktab, std::vector<int64_t> stab, int64_t a, int64_t b, int64_t c, int64_t d) {
  if (off >= n) {
    return std::make_tuple(a, b, c, d);
  } else {
    const auto r = md5_rounds(padded, off, ktab, stab, int64_t{0}, a, b, c, d);
    const auto na = u32_plus_(a, al_at_c<0>(r));
    const auto nb = u32_plus_(b, al_at_c<1>(r));
    const auto nc = u32_plus_(c, al_at_c<2>(r));
    const auto nd = u32_plus_(d, al_at_c<3>(r));
    return md5_blocks(padded, n, al_fx_add(off, int64_t{64}), ktab, stab, na, nb, nc, nd);
  }
}

/// Convert a 4-bit nibble (0..15) to its lowercase ASCII hex character.
// local
[[nodiscard]] std::string hex_nibble(int64_t v) {
  return al_bytes_byte(al_if((v < int64_t{10}), [&]() { return al_fx_add(int64_t{48}, v); }, [&]() { return al_fx_add(int64_t{87}, v); }));
}

/// Convert a byte string to lowercase hexadecimal.
// local
[[nodiscard]] std::string bytes_to_hex_loop(std::string s, int64_t n, int64_t i, std::vector<std::string> acc) {
  if (i == n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto b = al_at(s, i);
    return bytes_to_hex_loop(
      s,
      n,
      al_fx_add(i, int64_t{1}),
      al_cons(hex_nibble((b & int64_t{15})), al_cons(hex_nibble(al_shr(b, int64_t{4})), acc))
    );
  }
}

/// Compute the lowercase 32-character RFC 1321 MD5 hex digest of msg.
[[nodiscard]] std::string pg_md5_hex(std::string msg) {
  const auto padded = md5_pad(msg);
  const auto st = md5_blocks(
    padded,
    al_len(padded),
    int64_t{0},
    md5_k_table(),
    md5_s_table(),
    int64_t{1732584193},
    int64_t{4023233417LL},
    int64_t{2562383102LL},
    int64_t{271733878}
  );
  const auto raw = al_bytes_concat(al_list(
    al_bytes_u32(al_at_c<0>(st)),
    al_bytes_u32(al_at_c<1>(st)),
    al_bytes_u32(al_at_c<2>(st)),
    al_bytes_u32(al_at_c<3>(st))
  ));
  return bytes_to_hex_loop(raw, int64_t{16}, int64_t{0}, {});
}

/// Compute the PostgreSQL MD5 authentication password string: "md5" + md5(md5(pw + user) + salt).
[[nodiscard]] std::string pg_md5_password(std::string user, std::string password, std::string salt) {
  const auto inner = pg_md5_hex(al_cat(password, user));
  return al_cat("md5", pg_md5_hex(al_cat(inner, salt)));
}

/// Return t iff s contains a NUL byte (which would truncate or inject C-string wire fields).
// local
[[nodiscard]] bool has_nul(std::string s) {
  return (al_bytes_find_byte(s, int64_t{0}, int64_t{0}) >= int64_t{0});
}

/// Return t iff v fits a signed 16-bit wire field.
// local
[[nodiscard]] bool i16_p(int64_t v) {
  return ((v >= int64_t{-32768}) && (v <= int64_t{32767}));
}

/// Return t iff v fits a signed 32-bit wire field.
// local
[[nodiscard]] bool i32_p(int64_t v) {
  return ((v >= int64_t{-2147483648}) && (v <= int64_t{2147483647}));
}

/// Return t iff v fits an unsigned 32-bit wire field (PostgreSQL OIDs).
// local
[[nodiscard]] bool u32_p(int64_t v) {
  return ((v >= int64_t{0}) && (v <= int64_t{4294967295LL}));
}

/// Validate extra startup parameters: reject empty keys, NUL bytes, and keys overriding user/database.
// local
[[nodiscard]] bool extra_startup_params_ok_p(std::vector<std::pair<std::string, std::string>> ps, bool has_db) {
  if (al_list_empty(ps)) {
    return true;
  } else {
    const auto k = al_head(al_head(ps));
    const auto v = al_tail(al_head(ps));
    if ((al_len(k) == int64_t{0}) || has_nul(k) || has_nul(v)) {
      return false;
    } else if (al_equal(k, "user")) {
      return false;
    } else if (has_db && al_equal(k, "database")) {
      return false;
    } else {
      return extra_startup_params_ok_p(al_tail(ps), has_db);
    }
  }
}

/// Compute exact wire size of startup parameters, stopping early once acc exceeds limit.
// local
[[nodiscard]] int64_t startup_params_size(std::vector<std::pair<std::string, std::string>> ps, int64_t acc, int64_t limit) {
  if (acc > limit) {
    return acc;
  } else if (al_list_empty(ps)) {
    return acc;
  } else {
    const auto kv = al_head(ps);
    const auto klen = al_len(al_head(kv));
    const auto vlen = al_len(al_tail(kv));
    if ((klen > limit) || (vlen > limit)) {
      return al_fx_add(limit, int64_t{1});
    } else {
      return startup_params_size(
        al_tail(ps),
        al_fx_add(al_fx_add(al_fx_add(acc, klen), vlen), int64_t{2}),
        limit
      );
    }
  }
}

/// Encode a list of (key . val) startup parameter pairs as NUL-terminated C-strings.
// local
[[nodiscard]] std::string encode_startup_params(std::vector<std::pair<std::string, std::string>> ps, std::vector<std::string> acc) {
  if (al_list_empty(ps)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto kv = al_head(ps);
    return encode_startup_params(
      al_tail(ps),
      al_cons(al_bytes_byte(int64_t{0}), al_cons(al_tail(kv), al_cons(al_bytes_byte(int64_t{0}), al_cons(al_head(kv), acc))))
    );
  }
}

/// Encode a PostgreSQL v3.0 StartupMessage frame (int32 len + int32 version + params + NUL), failing
/// closed on an empty user, NUL bytes, empty/override parameter keys, or frames above PG-MAX-STARTUP-LEN.
[[nodiscard]] Result<std::string, std::string> pg_encode_startup(std::string user, std::string database, std::vector<std::pair<std::string, std::string>> params) {
  const auto has_db = (al_len(database) > int64_t{0});
  if (al_len(user) == int64_t{0}) {
    return err("protocol: empty Postgres user");
  } else if (has_nul(user) || has_nul(database)) {
    return err("protocol: NUL byte in Postgres user or database");
  } else if (!(extra_startup_params_ok_p(params, al_truthy(has_db)))) {
    return err("protocol: invalid, NUL, or reserved key in Postgres startup parameters");
  } else {
    const auto base = al_cons(al_cons("user", user), al_if(al_truthy(has_db), [&]() { return al_cons(al_cons("database", database), params); }, [&]() { return params; }));
    const auto total = startup_params_size(base, int64_t{9}, int64_t{10000});
    if (total > int64_t{10000}) {
      return err("limit: Postgres StartupMessage exceeds 10000 bytes");
    } else {
      const auto pbytes = al_cat(encode_startup_params(base, {}), al_bytes_byte(int64_t{0}));
      return ok(al_bytes_concat(al_list(encode_i32_be(total), encode_i32_be(int64_t{196608}), pbytes)));
    }
  }
}

/// Encode a typed PostgreSQL message: tag(1) + int32(4 + len(body)) + body, failing closed when the
/// frame would exceed PG-MAX-MSG-LEN (so the 32-bit length can never wrap).
// local
[[nodiscard]] Result<std::string, std::string> encode_tagged_msg(int64_t tag, std::string body) {
  const auto blen = al_len(body);
  if (blen > int64_t{16777212}) {
    return err("limit: Postgres message body exceeds 16 MiB");
  } else {
    return ok(al_cat(encode_msg_hdr(tag, al_fx_add(int64_t{4}, blen)), body));
  }
}

/// Encode a tagged message whose body is one NUL-terminated C-string in a single copy, rejecting embedded NULs.
// local
[[nodiscard]] Result<std::string, std::string> encode_cstr_msg(int64_t tag, std::string s, std::string what) {
  const auto slen = al_len(s);
  if (has_nul(s)) {
    return err(al_cat("protocol: NUL byte in Postgres ", what));
  } else if (slen > int64_t{16777211}) {
    return err("limit: Postgres message body exceeds 16 MiB");
  } else {
    return ok(al_cat(encode_msg_hdr(tag, al_fx_add(int64_t{5}, slen)), s, al_bytes_byte(int64_t{0})));
  }
}

/// Encode a PostgreSQL PasswordMessage ('p') with NUL-terminated secret.
[[nodiscard]] Result<std::string, std::string> pg_encode_password(std::string secret) {
  return encode_cstr_msg(int64_t{112}, secret, "password");
}

/// Encode a PostgreSQL simple Query ('Q') message with NUL-terminated SQL string.
[[nodiscard]] Result<std::string, std::string> pg_encode_query(std::string sql) {
  return encode_cstr_msg(int64_t{81}, sql, "simple-query SQL");
}

/// Encode a PostgreSQL Terminate ('X') message.
[[nodiscard]] std::string pg_encode_terminate() {
  return encode_msg_hdr(int64_t{88}, int64_t{4});
}

/// Encode a frontend CopyFail ('f') message refusing a server CopyIn/CopyBoth request.
[[nodiscard]] Result<std::string, std::string> pg_encode_copy_fail(std::string reason) {
  return encode_cstr_msg(int64_t{102}, reason, "CopyFail reason");
}

/// Encode a backend AuthenticationOk ('R', code=0) message.
[[nodiscard]] std::string pg_encode_auth_ok() {
  return al_cat(encode_msg_hdr(int64_t{82}, int64_t{8}), al_bytes_u32(int64_t{0}));
}

/// Encode a backend AuthenticationCleartextPassword ('R', code=3) message.
[[nodiscard]] std::string pg_encode_auth_cleartext() {
  return al_cat(encode_msg_hdr(int64_t{82}, int64_t{8}), encode_i32_be(int64_t{3}));
}

/// Encode a backend AuthenticationMD5Password ('R', code=5) message; salt must be exactly 4 bytes.
[[nodiscard]] Result<std::string, std::string> pg_encode_auth_md5(std::string salt) {
  if (!(al_len(salt) == int64_t{4})) {
    return err("protocol: AuthenticationMD5Password salt must be 4 bytes");
  } else {
    return ok(al_cat(encode_msg_hdr(int64_t{82}, int64_t{12}), encode_i32_be(int64_t{5}), salt));
  }
}

/// Encode a backend ParameterStatus ('S') message, rejecting NULs in name or value.
[[nodiscard]] Result<std::string, std::string> pg_encode_param_status(std::string name, std::string val) {
  const auto blen = al_fx_add(al_fx_add(al_len(name), al_len(val)), int64_t{2});
  if (has_nul(name) || has_nul(val)) {
    return err("protocol: NUL byte in Postgres ParameterStatus");
  } else if (blen > int64_t{16777212}) {
    return err("limit: Postgres message body exceeds 16 MiB");
  } else {
    return ok(al_cat(encode_msg_hdr(int64_t{83}, al_fx_add(int64_t{4}, blen)), name, al_bytes_byte(int64_t{0}), val, al_bytes_byte(int64_t{0})));
  }
}

/// Encode a backend BackendKeyData ('K') message; pid and secret must fit signed 32 bits.
[[nodiscard]] Result<std::string, std::string> pg_encode_backend_key(int64_t pid, int64_t secret) {
  if (i32_p(pid) && i32_p(secret)) {
    return ok(al_cat(encode_msg_hdr(int64_t{75}, int64_t{12}), encode_i32_be(pid), encode_i32_be(secret)));
  } else {
    return err("protocol: BackendKeyData pid/secret outside signed 32-bit range");
  }
}

/// Encode a backend ReadyForQuery ('Z') message; status must be 73 ('I'), 84 ('T'), or 69 ('E').
[[nodiscard]] Result<std::string, std::string> pg_encode_ready(int64_t status) {
  if ((status == int64_t{73}) || (status == int64_t{84}) || (status == int64_t{69})) {
    return ok(al_sub(al_bytes_u64((int64_t{90} | (al_shl(int64_t{5}, int64_t{32}) | al_shl(status, int64_t{40})))), int64_t{0}, int64_t{6}));
  } else {
    return err("protocol: ReadyForQuery status must be I, T, or E");
  }
}

/// Validate all column descriptors and compute total RowDescription body bytes (-1 on invalid column, -2 on > 4096 cols).
// local
[[nodiscard]] std::pair<int64_t, int64_t> col_descs_measure(std::vector<PgColDesc> cols, int64_t cnt, int64_t blen) {
  if (cnt > int64_t{4096}) {
    return std::pair<int64_t, int64_t>{int64_t{-2}, int64_t{0}};
  } else if (al_list_empty(cols)) {
    return std::pair<int64_t, int64_t>{cnt, blen};
  } else {
    const auto c = al_head(cols);
    if ((!has_nul(c.name)) &&
      u32_p(c.table_oid) &&
      i16_p(c.attr_num) &&
      u32_p(c.type_oid) &&
      i16_p(c.type_size) &&
      i32_p(c.type_mod) &&
      i16_p(c.fmt_code)) {
      const auto nlen = al_len(c.name);
      return col_descs_measure(
        al_tail(cols),
        al_fx_add(cnt, int64_t{1}),
        al_if(((blen > int64_t{16777212}) || (nlen > int64_t{16777212})), [&]() { return int64_t{16777213}; }, [&]() { return al_fx_add(blen, al_fx_add(nlen, int64_t{19})); })
      );
    } else {
      return std::pair<int64_t, int64_t>{int64_t{-1}, int64_t{0}};
    }
  }
}

/// Push all PgColDesc wire chunks onto reversed list acc for a single-pass bytes-concat.
// local
[[nodiscard]] std::vector<std::string> push_col_descs(std::vector<PgColDesc> cols, std::vector<std::string> acc) {
  if (al_list_empty(cols)) {
    return acc;
  } else {
    const auto c = al_head(cols);
    const auto toid = c.table_oid;
    const auto anum = c.attr_num;
    const auto tyoid = c.type_oid;
    const auto tsize = c.type_size;
    const auto tmod = c.type_mod;
    const auto fcode = c.fmt_code;
    const auto nul_b = al_bytes_byte(int64_t{0});
    return push_col_descs(
      al_tail(cols),
      al_cons(encode_i16_be(fcode), al_cons(encode_i32_be(tmod), al_cons(encode_i16_be(tsize), al_cons(encode_i32_be(tyoid), al_cons(encode_i16_be(anum), al_cons(encode_i32_be(toid), al_cons(nul_b, al_cons(c.name, acc))))))))
    );
  }
}

/// Encode a backend RowDescription ('T') message with at most PG-MAX-COLS validated columns in one copy.
[[nodiscard]] Result<std::string, std::string> pg_encode_row_desc(std::vector<PgColDesc> cols) {
  const auto m = col_descs_measure(cols, int64_t{0}, int64_t{2});
  const auto cnt = al_head(m);
  const auto blen = al_tail(m);
  if (cnt == int64_t{-2}) {
    return err("limit: RowDescription exceeds 4096 columns");
  } else if (cnt == int64_t{-1}) {
    return err("protocol: invalid RowDescription column descriptor");
  } else if (blen > int64_t{16777212}) {
    return err("limit: Postgres message body exceeds 16 MiB");
  } else {
    return ok(
      al_bytes_concat(al_reverse(push_col_descs(
        cols,
        al_cons(encode_i16_be(cnt), al_list(encode_msg_hdr(int64_t{84}, al_fx_add(int64_t{4}, blen))))
      )))
    );
  }
}

/// Count DataRow fields and compute total body byte length in one pass.
// local
[[nodiscard]] std::pair<int64_t, int64_t> data_row_measure(std::vector<std::optional<std::string>> fields, int64_t cnt, int64_t blen) {
  if (cnt > int64_t{4096}) {
    return std::pair<int64_t, int64_t>{int64_t{-2}, int64_t{0}};
  } else if (al_list_empty(fields)) {
    return std::pair<int64_t, int64_t>{cnt, blen};
  } else {
    const auto f = al_head(fields);
    const auto flen = (al_is_null(f) ? int64_t{0} : al_len(f));
    return data_row_measure(
      al_tail(fields),
      al_fx_add(cnt, int64_t{1}),
      al_if(((blen > int64_t{16777212}) || (flen > int64_t{16777212})), [&]() { return int64_t{16777213}; }, [&]() { return al_fx_add(blen, al_fx_add(int64_t{4}, flen)); })
    );
  }
}

/// Push all DataRow field chunks onto reversed list acc for a single-pass bytes-concat.
// local
[[nodiscard]] std::vector<std::string> push_row_fields(std::vector<std::optional<std::string>> fields, std::vector<std::string> acc) {
  if (al_list_empty(fields)) {
    return acc;
  } else {
    const auto f = al_head(fields);
    if (al_is_null(f)) {
      return push_row_fields(al_tail(fields), al_cons(al_bytes_u32(int64_t{4294967295LL}), acc));
    } else {
      return push_row_fields(al_tail(fields), al_cons(f, al_cons(encode_i32_be(al_len(f)), acc)));
    }
  }
}

/// Encode a backend DataRow ('D') message with at most PG-MAX-COLS fields in a single copy.
[[nodiscard]] Result<std::string, std::string> pg_encode_data_row(std::vector<std::optional<std::string>> fields) {
  const auto m = data_row_measure(fields, int64_t{0}, int64_t{2});
  const auto cnt = al_head(m);
  const auto blen = al_tail(m);
  if (cnt == int64_t{-2}) {
    return err("limit: DataRow exceeds 4096 fields");
  } else if (blen > int64_t{16777212}) {
    return err("limit: Postgres message body exceeds 16 MiB");
  } else {
    return ok(
      al_bytes_concat(al_reverse(push_row_fields(
        fields,
        al_cons(encode_i16_be(cnt), al_list(encode_msg_hdr(int64_t{68}, al_fx_add(int64_t{4}, blen))))
      )))
    );
  }
}

/// Encode a backend CommandComplete ('C') message.
[[nodiscard]] Result<std::string, std::string> pg_encode_cmd_complete(std::string tag) {
  return encode_cstr_msg(int64_t{67}, tag, "CommandComplete tag");
}

/// Return t iff every error field has a non-zero code byte and a NUL-free value.
// local
[[nodiscard]] bool err_fields_ok_p(std::vector<std::pair<int64_t, std::string>> fields) {
  if (al_list_empty(fields)) {
    return true;
  } else if ((al_head(al_head(fields)) < int64_t{1}) ||
    (al_head(al_head(fields)) > int64_t{255}) ||
    has_nul(al_tail(al_head(fields)))) {
    return false;
  } else {
    return err_fields_ok_p(al_tail(fields));
  }
}

/// Compute exact ErrorResponse body byte length, stopping early once acc exceeds limit.
// local
[[nodiscard]] int64_t err_fields_body_size(std::vector<std::pair<int64_t, std::string>> fields, int64_t acc, int64_t limit) {
  if (acc > limit) {
    return acc;
  } else if (al_list_empty(fields)) {
    return acc;
  } else {
    const auto vlen = al_len(al_tail(al_head(fields)));
    if (vlen > limit) {
      return al_fx_add(limit, int64_t{1});
    } else {
      return err_fields_body_size(
        al_tail(fields),
        al_fx_add(al_fx_add(acc, int64_t{2}), vlen),
        limit
      );
    }
  }
}

/// Encode error/notice field pairs followed by a terminating NUL byte.
// local
[[nodiscard]] std::string encode_err_fields(std::vector<std::pair<int64_t, std::string>> fields, std::vector<std::string> acc) {
  if (al_list_empty(fields)) {
    return al_bytes_concat(al_reverse(al_cons(al_bytes_byte(int64_t{0}), acc)));
  } else {
    const auto kv = al_head(fields);
    return encode_err_fields(
      al_tail(fields),
      al_cons(al_bytes_byte(int64_t{0}), al_cons(al_tail(kv), al_cons(al_bytes_byte(al_head(kv)), acc)))
    );
  }
}

/// Encode a backend ErrorResponse ('E') message from at most PG-MAX-ERR-FIELDS (code . text) pairs.
[[nodiscard]] Result<std::string, std::string> pg_encode_error(std::vector<std::pair<int64_t, std::string>> fields) {
  if (al_len(fields) > int64_t{256}) {
    return err("limit: ErrorResponse exceeds 256 fields");
  } else if (!err_fields_ok_p(fields)) {
    return err("protocol: invalid ErrorResponse field code or NUL in text");
  } else if (err_fields_body_size(fields, int64_t{1}, int64_t{16777212}) > int64_t{16777212}) {
    return err("limit: Postgres message body exceeds 16 MiB");
  } else {
    return encode_tagged_msg(int64_t{69}, encode_err_fields(fields, {}));
  }
}

/// Unwrap Result bindings sequentially, short-circuiting immediately on Err.
// macro
[[nodiscard]] AlVal let_ok(auto bnds, const std::vector<AlVal>& body) {
  const auto go = [=](auto self, auto bs) -> AlVal {
    if (al_is_null(bs)) {
      if (al_list_empty(al_tail(body))) {
        return al_head(body);
      } else {
        return al_cons(al_sym("progn"), body);
      }
    } else {
      const auto v = al_head(al_head(bs));
      const auto expr = al_head(al_tail(al_head(bs)));
      return al_list(
        al_sym("match"),
        expr,
        al_list(al_list(al_sym("err"), al_sym("__e")), al_list(al_sym("err"), al_sym("__e"))),
        al_list(al_list(al_sym("ok"), v), self(self, al_tail(bs)))
      );
    }
  };
  return go(go, bnds);
}

/// Decode a 2-byte-counted Postgres table payload (RowDescription or DataRow) with 0..4096 bounds.
// macro
[[nodiscard]] AlVal decode_pg_counted(auto blen, auto buf, auto bstart, auto bend, auto label, auto dec_fn, auto ctor) {
  return al_list(
    al_sym("if"),
    al_list(al_sym("fx<"), blen, int64_t{2}),
    al_list(al_sym("err"), al_cat("protocol: truncated ", label, " header")),
    al_list(
      al_sym("let"),
      al_list(al_list(al_sym("ncols"), al_list(al_sym("decode-i16-be"), buf, bstart))),
      al_list(
        al_sym("if"),
        al_list(
          al_sym("or"),
          sexp(al_sym("fx<"), al_sym("ncols"), int64_t{0}),
          sexp(al_sym("fx>"), al_sym("ncols"), int64_t{4096})
        ),
        al_list(al_sym("err"), al_cat("limit: ", label, " column count out of bounds")),
        al_list(
          al_sym("let-ok"),
          al_list(
            al_list(
              al_sym("items"),
              al_list(
                dec_fn,
                buf,
                al_list(al_sym("fx+"), bstart, int64_t{2}),
                bend,
                al_sym("ncols"),
                nullptr
              )
            )
          ),
          al_list(al_sym("ok"), al_list(ctor, al_sym("items")))
        )
      )
    )
  );
}

/// Emit a synchronous connection-actor RPC: fast-fail if dead, drain stale replies, send req, await matching ref
/// via sliced liveness probing (zero leaked monitors) so a mid-RPC actor exit unblocks within 25 ms.
// macro
[[nodiscard]] AlVal pg_conn_rpc(auto conn, auto req_ctor, auto req_args, auto await_fn, auto dead_val, auto timeout_val) {
  return al_list(
    al_sym("let"),
    al_list(al_list(al_sym("actor"), al_list(al_sym("pgconn-actor"), conn))),
    al_list(
      al_sym("if"),
      sexp(al_sym("not"), sexp(al_sym("__acr_rt_pid_alive"), al_sym("actor"))),
      dead_val,
      al_list(
        al_sym("progn"),
        al_list(al_sym("drain-pg-replies")),
        al_list(
          al_sym("let"),
          al_list(
            al_list(al_sym("ref"), al_list(al_sym("fresh-ref"))),
            al_list(al_sym("wait"), al_list(al_sym("reply-wait-ms"), conn))
          ),
          al_list(
            al_sym("send"),
            al_sym("actor"),
            al_cons(req_ctor, al_cons(sexp(al_sym("self")), al_cons(al_sym("ref"), req_args)))
          ),
          al_list(
            await_fn,
            al_sym("actor"),
            al_sym("ref"),
            int64_t{25},
            al_sym("wait"),
            dead_val,
            timeout_val
          )
        )
      )
    )
  );
}

/// Read a NUL-terminated C-string starting at pos within [pos, end), returning (Ok (cons str next-pos)).
// local
[[nodiscard]] Result<std::pair<std::string, int64_t>, std::string> read_cstr(std::string buf, int64_t pos, int64_t end) {
  if (pos >= end) {
    return err("protocol: missing NUL terminator in Postgres string");
  } else {
    const auto nul = al_bytes_find_byte(buf, pos, int64_t{0});
    if ((nul < int64_t{0}) || (nul >= end)) {
      return err("protocol: unterminated C-string in Postgres message");
    } else {
      return ok(al_cons(al_sub(buf, pos, nul), al_fx_add(nul, int64_t{1})));
    }
  }
}

/// Decode rem column descriptors from a RowDescription body that must end exactly at end.
// local
[[nodiscard]] Result<std::vector<PgColDesc>, std::string> decode_row_desc_cols(std::string buf, int64_t pos, int64_t end, int64_t rem, std::vector<PgColDesc> acc) {
  if (rem == int64_t{0}) {
    if (pos == end) {
      return ok(al_reverse(acc));
    } else {
      return err("protocol: trailing bytes in RowDescription");
    }
  } else if (pos >= end) {
    return err("protocol: missing NUL terminator in Postgres string");
  } else {
    const auto nul = al_bytes_find_byte(buf, pos, int64_t{0});
    if ((nul < int64_t{0}) || (nul >= end)) {
      return err("protocol: unterminated C-string in Postgres message");
    } else {
      const auto p = al_fx_add(nul, int64_t{1});
      if (al_fx_add(p, int64_t{18}) > end) {
        return err("protocol: truncated RowDescription column metadata");
      } else {
        const auto col = make_pgcoldesc(
          al_sub(buf, pos, nul),
          decode_u32_be(buf, p),
          decode_i16_be(buf, al_fx_add(p, int64_t{4})),
          decode_u32_be(buf, al_fx_add(p, int64_t{6})),
          decode_i16_be(buf, al_fx_add(p, int64_t{10})),
          decode_i32_be(buf, al_fx_add(p, int64_t{12})),
          decode_i16_be(buf, al_fx_add(p, int64_t{16}))
        );
        return decode_row_desc_cols(
          buf,
          al_fx_add(p, int64_t{18}),
          end,
          al_fx_sub(rem, int64_t{1}),
          al_cons(col, acc)
        );
      }
    }
  }
}

/// Decode rem column values from a DataRow body that must end exactly at end.
// local
[[nodiscard]] Result<std::vector<std::optional<std::string>>, std::string> decode_data_row_fields(std::string buf, int64_t pos, int64_t end, int64_t rem, std::vector<std::optional<std::string>> acc) {
  if (rem == int64_t{0}) {
    if (pos == end) {
      return ok(al_reverse(acc));
    } else {
      return err("protocol: trailing bytes in DataRow");
    }
  } else if (al_fx_add(pos, int64_t{4}) > end) {
    return err("protocol: truncated DataRow column length");
  } else {
    const auto flen = decode_i32_be(buf, pos);
    const auto vstart = al_fx_add(pos, int64_t{4});
    if (flen == int64_t{-1}) {
      return decode_data_row_fields(
        buf,
        vstart,
        end,
        al_fx_sub(rem, int64_t{1}),
        al_cons(nullptr, acc)
      );
    } else if (flen < int64_t{-1}) {
      return err("protocol: invalid negative DataRow field length");
    } else if (flen > al_fx_sub(end, vstart)) {
      return err("protocol: DataRow field length exceeds message body");
    } else {
      return decode_data_row_fields(
        buf,
        al_fx_add(vstart, flen),
        end,
        al_fx_sub(rem, int64_t{1}),
        al_cons(al_sub(buf, vstart, al_fx_add(vstart, flen)), acc)
      );
    }
  }
}

/// Decode at most PG-MAX-ERR-FIELDS (code . text) pairs from an ErrorResponse or NoticeResponse body.
// local
[[nodiscard]] Result<std::vector<std::pair<int64_t, std::string>>, std::string> decode_err_fields(std::string buf, int64_t pos, int64_t end, int64_t count, std::vector<std::pair<int64_t, std::string>> acc) {
  if (pos >= end) {
    return err("protocol: ErrorResponse missing terminating NUL byte");
  } else {
    const auto code = al_at(buf, pos);
    if (code == int64_t{0}) {
      if (al_fx_add(pos, int64_t{1}) == end) {
        return ok(al_reverse(acc));
      } else {
        return err("protocol: trailing bytes in ErrorResponse");
      }
    } else if (count >= int64_t{256}) {
      return err("limit: ErrorResponse exceeds 256 fields");
    } else {
      return let_ok(
        (sp(read_cstr(buf, al_fx_add(pos, int64_t{1}), end)))(),
        decode_err_fields(
          buf,
          al_tail(sp),
          end,
          al_fx_add(count, int64_t{1}),
          al_cons(al_cons(code, al_head(sp)), acc)
        )
      );
    }
  }
}

/// Decode a framed backend message body given its tag byte and body bounds [bstart, bend), requiring
/// every known message to consume its body exactly.
// local
[[nodiscard]] Result<PgMsg, std::string> decode_pg_body(int64_t tag, std::string buf, int64_t bstart, int64_t bend) {
  const auto blen = al_fx_sub(bend, bstart);
  if (tag == int64_t{82}) {
    if (blen < int64_t{4}) {
      return err("protocol: truncated Authentication message");
    } else {
      const auto code = decode_i32_be(buf, bstart);
      if (code == int64_t{0}) {
        if (blen == int64_t{4}) {
          return ok(PgAuthOk{});
        } else {
          return err("protocol: AuthenticationOk must be 4 bytes");
        }
      } else if (code == int64_t{3}) {
        if (blen == int64_t{4}) {
          return ok(PgAuthCleartext{});
        } else {
          return err("protocol: AuthenticationCleartextPassword must be 4 bytes");
        }
      } else if (code == int64_t{5}) {
        if (!(blen == int64_t{8})) {
          return err("protocol: AuthenticationMD5Password requires 4-byte salt");
        } else {
          return ok(PgAuthMD5{al_sub(buf, al_fx_add(bstart, int64_t{4}), bend)});
        }
      } else {
        return ok(PgAuthUnsupported{code});
      }
    }
  } else if (tag == int64_t{83}) {
    return let_ok(
      (np(read_cstr(buf, bstart, bend)))(vp(read_cstr(buf, al_tail(np), bend))),
      al_if((al_tail(vp) == bend), [&]() { return ok(PgParamStatus{al_head(np), al_head(vp)}); }, [&]() { return err("protocol: trailing bytes in ParameterStatus"); })
    );
  } else if (tag == int64_t{75}) {
    if (!(blen == int64_t{8})) {
      return err("protocol: BackendKeyData must be 8 bytes");
    } else {
      return ok(PgBackendKey{decode_i32_be(buf, bstart), decode_i32_be(buf, al_fx_add(bstart, int64_t{4}))});
    }
  } else if (tag == int64_t{90}) {
    if (!(blen == int64_t{1})) {
      return err("protocol: ReadyForQuery must be 1 byte");
    } else {
      const auto st = al_at(buf, bstart);
      if ((st == int64_t{73}) || (st == int64_t{84}) || (st == int64_t{69})) {
        return ok(PgReadyForQuery{st});
      } else {
        return err("protocol: invalid ReadyForQuery transaction status");
      }
    }
  } else if (tag == int64_t{84}) {
    return decode_pg_counted(
      blen,
      buf,
      bstart,
      bend,
      "RowDescription",
      decode_row_desc_cols,
      pgrowdesc
    );
  } else if (tag == int64_t{68}) {
    return decode_pg_counted(blen, buf, bstart, bend, "DataRow", decode_data_row_fields, pgdatarow);
  } else if (tag == int64_t{67}) {
    if (bstart >= bend) {
      return err("protocol: missing NUL terminator in Postgres string");
    } else {
      const auto nul = al_bytes_find_byte(buf, bstart, int64_t{0});
      if ((nul < int64_t{0}) || (nul >= bend)) {
        return err("protocol: unterminated C-string in Postgres message");
      } else if (al_fx_add(nul, int64_t{1}) == bend) {
        return ok(PgCmdComplete{al_sub(buf, bstart, nul)});
      } else {
        return err("protocol: trailing bytes in CommandComplete");
      }
    }
  } else if (tag == int64_t{73}) {
    if (blen == int64_t{0}) {
      return ok(PgEmptyQuery{});
    } else {
      return err("protocol: EmptyQueryResponse must be empty");
    }
  } else if (tag == int64_t{69}) {
    return let_ok(
      (fs(decode_err_fields(buf, bstart, bend, int64_t{0}, {})))(),
      ok(PgErrorResp{fs})
    );
  } else if (tag == int64_t{78}) {
    return let_ok(
      (fs(decode_err_fields(buf, bstart, bend, int64_t{0}, {})))(),
      ok(PgNoticeResp{fs})
    );
  } else {
    return ok(PgUnknown{tag, al_sub(buf, bstart, bend)});
  }
}

/// Decode one PostgreSQL backend wire frame starting at pos, enforcing the 16 MiB message bound.
/// Bounds are written as `pos > n - k` so an extreme pos can never wrap the 61-bit fixnum sum.
[[nodiscard]] Result<std::pair<PgMsg, int64_t>, std::string> pg_decode_msg_at(std::string buf, int64_t pos) {
  const auto n = al_len(buf);
  if (pos < int64_t{0}) {
    return err("protocol: negative decode offset");
  } else if (pos > al_fx_sub(n, int64_t{5})) {
    return err("incomplete: awaiting 5-byte Postgres header");
  } else {
    const auto tag = al_at(buf, pos);
    const auto mlen = decode_i32_be(buf, al_fx_add(pos, int64_t{1}));
    if (mlen < int64_t{4}) {
      return err("limit: Postgres message length < 4");
    } else if (mlen > int64_t{16777216}) {
      return err("limit: Postgres message length exceeds 16 MiB");
    } else if (mlen > al_fx_sub(n, al_fx_add(pos, int64_t{1}))) {
      return err("incomplete: awaiting Postgres message payload");
    } else {
      const auto bstart = al_fx_add(pos, int64_t{5});
      const auto bend = al_fx_add(al_fx_add(pos, int64_t{1}), mlen);
      return let_ok((msg(decode_pg_body(tag, buf, bstart, bend)))(), ok(al_cons(msg, bend)));
    }
  }
}

/// Decode a single PostgreSQL backend wire message starting at offset 0.
[[nodiscard]] Result<PgMsg, std::string> pg_decode_msg(std::string buf) {
  return let_ok((p(pg_decode_msg_at(buf, int64_t{0})))(), ok(al_head(p)));
}

/// Find the first field value matching byte code in an ErrorResponse field list.
// local
[[nodiscard]] std::optional<std::string> find_err_field(std::vector<std::pair<int64_t, std::string>> fields, int64_t code) {
  if (al_list_empty(fields)) {
    return std::nullopt;
  } else {
    const auto kv = al_head(fields);
    if (al_head(kv) == code) {
      return al_tail(kv);
    } else {
      return find_err_field(al_tail(fields), code);
    }
  }
}

/// Format a PostgreSQL ErrorResponse field list into a human-readable diagnostic string, falling back
/// to the non-localized 'V' severity field when localized 'S' is absent.
[[nodiscard]] std::string pg_error_message(std::vector<std::pair<int64_t, std::string>> fields) {
  const auto sev_s = find_err_field(fields, int64_t{83});
  const auto sev = al_if(al_is_null(sev_s), [&]() { return find_err_field(fields, int64_t{86}); }, [&]() { return sev_s; });
  const auto sqlstate = find_err_field(fields, int64_t{67});
  const auto msg = find_err_field(fields, int64_t{77});
  return al_cat(al_if(al_is_null(sev), [&]() { return "ERROR"; }, [&]() { return sev; }), al_if(al_is_null(sqlstate), [&]() { return ""; }, [&]() { return al_cat(" [", sqlstate, "]"); }), ": ", al_if(al_is_null(msg), [&]() { return "unknown Postgres error"; }, [&]() { return msg; }));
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

/// Process-wide unique correlation ref via acr-make-ref (falling back to monotonic clock on stock runtime).
// local
// effects: (!io !actors)
[[nodiscard]] int64_t fresh_ref() {
  const auto r = ref::acr_make_ref();
  if (al_is_null(r)) {
    return al_sys_time_ns();
  } else {
    return r;
  }
}

/// Return t iff err starts with "incomplete:" (indicating more socket bytes are needed).
// local
[[nodiscard]] bool err_incomplete_p(std::string err) {
  return al_string_eq_at(err, int64_t{0}, "incomplete:");
}

/// Monotonic deadline in nanoseconds timeout-ms from now.
// local
// effects: !io
[[nodiscard]] int64_t deadline_after(int64_t timeout_ms) {
  return al_fx_add(al_sys_time_ns(), al_fx_mul(timeout_ms, int64_t{1000000}));
}

/// Milliseconds left before deadline (rounded up), or 0 once it has passed.
// local
// effects: !io
[[nodiscard]] int64_t remaining_ms(int64_t deadline) {
  const auto left = al_fx_sub(deadline, al_sys_time_ns());
  if (left <= int64_t{0}) {
    return int64_t{0};
  } else {
    return al_fx_add(al_fx_div(left, int64_t{1000000}), int64_t{1});
  }
}

/// Write all bytes of data to fd before deadline.
// local
// effects: !io
[[nodiscard]] bool tcp_write_all(int64_t fd, std::string data, int64_t deadline) {
  const auto tmo = remaining_ms(deadline);
  if (tmo <= int64_t{0}) {
    return false;
  } else {
    const auto w = net::acr_tcp_write_opt(fd, data, tmo);
    return ((!al_is_null(w)) && (w == al_len(data)));
  }
}

/// Encode a fallible frontend message and write it before deadline, returning nil on any failure.
// local
// effects: !io
[[nodiscard]] bool write_msg(int64_t fd, Result<std::string, std::string> msg, int64_t deadline) {
  (void)(msg);
  if (false) {
    return false;
  }
  if (false) {
    return tcp_write_all(fd, wire, deadline);
  }
  return false;
}

/// Join a newest-first chunk list into one buffer with a single copy.
// local
[[nodiscard]] std::string join_chunks(std::vector<std::string> chunks) {
  if (al_list_empty(al_tail(chunks))) {
    return al_head(chunks);
  } else {
    return al_bytes_concat(al_reverse(chunks));
  }
}

/// Total bytes buf must reach before its leading frame can decode: the 5-byte header, then the exact
/// frame size the header declares.
// local
[[nodiscard]] int64_t pg_need(std::string buf) {
  const auto n = al_len(buf);
  if (n < int64_t{5}) {
    return int64_t{5};
  } else {
    const auto mlen = decode_i32_be(buf, int64_t{1});
    if ((mlen < int64_t{4}) || (mlen > int64_t{16777216})) {
      return al_fx_add(n, int64_t{1});
    } else {
      return al_fx_add(int64_t{1}, mlen);
    }
  }
}

/// Accumulate socket chunks without re-copying until total reaches need, then join once and decode.
// local
// effects: !io
[[nodiscard]] Result<std::pair<PgMsg, std::pair<std::string, int64_t>>, std::string> pg_fill(int64_t fd, std::vector<std::string> chunks, int64_t total, int64_t need, int64_t deadline) {
  if (total >= need) {
    return read_one_pg_msg(
      fd,
      std::pair<std::string, int64_t>{join_chunks(chunks), int64_t{0}},
      deadline
    );
  } else {
    const auto tmo = remaining_ms(deadline);
    if (tmo <= int64_t{0}) {
      return err("io: Postgres request deadline exceeded");
    } else {
      const auto chunk = net::acr_tcp_read_opt(fd, int64_t{65536}, tmo);
      if (al_is_null(chunk)) {
        return err("io: TCP read timeout or error");
      } else if (al_len(chunk) == int64_t{0}) {
        return err("io: unexpected EOF from Postgres server");
      } else {
        return pg_fill(fd, al_cons(chunk, chunks), al_fx_add(total, al_len(chunk)), need, deadline);
      }
    }
  }
}

/// Read one complete PostgreSQL backend message at cursor cur (buffer . offset). Buffered messages
/// decode in place without copying; otherwise the unread tail is compacted once and more is read.
// local
// effects: !io
[[nodiscard]] Result<std::pair<PgMsg, std::pair<std::string, int64_t>>, std::string> read_one_pg_msg(int64_t fd, std::pair<std::string, int64_t> cur, int64_t deadline) {
  const auto buf = al_head(cur);
  const auto pos = al_tail(cur);
  (void)(pg_decode_msg_at(buf, pos));
  if (false) {
    return ok(al_cons(al_head(p), al_cons(buf, al_tail(p))));
  }
  if (false) {
    if (err_incomplete_p(e)) {
      const auto rest = al_if((pos == int64_t{0}), [&]() { return buf; }, [&]() { return al_sub(buf, pos, al_len(buf)); });
      return pg_fill(fd, std::vector<std::string>{rest}, al_len(rest), pg_need(rest), deadline);
    } else {
      return err(e);
    }
  }
  return {};
}

/// Compact a cursor to its unread tail, copying at most once per request.
// local
[[nodiscard]] std::string cur_rest(std::pair<std::string, int64_t> cur) {
  const auto buf = al_head(cur);
  const auto pos = al_tail(cur);
  if (pos == int64_t{0}) {
    return buf;
  } else if (pos >= al_len(buf)) {
    return "";
  } else {
    return al_sub(buf, pos, al_len(buf));
  }
}

/// Drive the PostgreSQL v3.0 startup and authentication loop until ReadyForQuery. auth-st is 0 before
/// any challenge, 1 after answering the single permitted challenge, and 2 after AuthenticationOk;
/// ReadyForQuery, ParameterStatus, and BackendKeyData are accepted only once authenticated, and the
/// loop fails closed after PG-MAX-STARTUP-MSGS messages.
// local
// effects: !io
[[nodiscard]] Result<PgStartupState, std::string> pg_startup_loop(int64_t fd, std::pair<std::string, int64_t> cur, std::string user, std::string password, int64_t deadline, int64_t bpid, int64_t bsec, std::vector<std::pair<std::string, std::string>> params, int64_t steps, int64_t auth_st) {
  const auto xar_m = al_if((steps >= int64_t{4096}), [&]() { return err("limit: Postgres startup exceeded 4096 messages"); }, [&]() { return read_one_pg_msg(fd, cur, deadline); });
  if (false) {
    return err(e);
  }
  if (false) {
    const auto msg = al_head(p);
    const auto nbuf = al_tail(p);
    const auto next = al_fx_add(steps, int64_t{1});
    const auto xar_m_2 = msg;
    if (const auto* xar_v = al_get_if<PgAuthOk>(xar_m_2)) {
      (void)xar_v;
      if (auth_st == int64_t{2}) {
        return err("protocol: duplicate AuthenticationOk");
      } else {
        return pg_startup_loop(
          fd,
          nbuf,
          user,
          password,
          deadline,
          bpid,
          bsec,
          params,
          next,
          int64_t{2}
        );
      }
    }
    if (const auto* xar_v = al_get_if<PgAuthCleartext>(xar_m_2)) {
      (void)xar_v;
      if (!(auth_st == int64_t{0})) {
        return err("auth: repeated or post-authentication challenge rejected");
      } else if (!(write_msg(fd, pg_encode_password(password), deadline))) {
        return err("io: failed sending cleartext PasswordMessage");
      } else {
        return pg_startup_loop(
          fd,
          nbuf,
          user,
          password,
          deadline,
          bpid,
          bsec,
          params,
          next,
          int64_t{1}
        );
      }
    }
    if (const auto* xar_v = al_get_if<PgAuthMD5>(xar_m_2)) {
      const auto salt = xar_v->salt;
      if (!(auth_st == int64_t{0})) {
        return err("auth: repeated or post-authentication challenge rejected");
      } else if (!(write_msg(fd, pg_encode_password(pg_md5_password(user, password, salt)), deadline))) {
        return err("io: failed sending MD5 PasswordMessage");
      } else {
        return pg_startup_loop(
          fd,
          nbuf,
          user,
          password,
          deadline,
          bpid,
          bsec,
          params,
          next,
          int64_t{1}
        );
      }
    }
    if (const auto* xar_v = al_get_if<PgAuthUnsupported>(xar_m_2)) {
      const auto code = xar_v->code;
      return err(al_cat("auth: unsupported Postgres auth method ", al_str(code)));
    }
    if (const auto* xar_v = al_get_if<PgParamStatus>(xar_m_2)) {
      const auto k = xar_v->name;
      const auto v = xar_v->val;
      if (auth_st == int64_t{2}) {
        return pg_startup_loop(
          fd,
          nbuf,
          user,
          password,
          deadline,
          bpid,
          bsec,
          al_cons(al_cons(k, v), params),
          next,
          auth_st
        );
      } else {
        return err("protocol: ParameterStatus before AuthenticationOk");
      }
    }
    if (const auto* xar_v = al_get_if<PgBackendKey>(xar_m_2)) {
      const auto pid = xar_v->pid;
      const auto sec = xar_v->secret;
      if (auth_st == int64_t{2}) {
        return pg_startup_loop(fd, nbuf, user, password, deadline, pid, sec, params, next, auth_st);
      } else {
        return err("protocol: BackendKeyData before AuthenticationOk");
      }
    }
    if (const auto* xar_v = al_get_if<PgErrorResp>(xar_m_2)) {
      const auto fs = xar_v->fields;
      return err(pg_error_message(fs));
    }
    if (const auto* xar_v = al_get_if<PgNoticeResp>(xar_m_2)) {
      (void)xar_v;
      return pg_startup_loop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, auth_st);
    }
    if (const auto* xar_v = al_get_if<PgReadyForQuery>(xar_m_2)) {
      (void)xar_v;
      if (auth_st == int64_t{2}) {
        return ok(make_pgstartupstate(bpid, bsec, al_reverse(params), cur_rest(nbuf)));
      } else {
        return err("auth: ReadyForQuery before AuthenticationOk");
      }
    }
    if (const auto* xar_v = al_get_if<PgUnknown>(xar_m_2)) {
      const auto utag = xar_v->tag;
      if (utag == int64_t{118}) {
        return pg_startup_loop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, auth_st);
      } else {
        return err("protocol: unexpected backend message during Postgres startup");
      }
    }
    return err("protocol: unexpected backend message during Postgres startup");
  }
  return {};
}

/// Sum the payload bytes of one DataRow (SQL NULL counts as 0) plus 16 bytes per-field overhead.
// local
[[nodiscard]] int64_t row_bytes(std::vector<std::optional<std::string>> fs, int64_t acc) {
  if (al_list_empty(fs)) {
    return acc;
  } else {
    const auto f = al_head(fs);
    return row_bytes(
      al_tail(fs),
      al_fx_add(acc, al_fx_add(int64_t{16}, (al_is_null(f) ? int64_t{0} : al_len(f))))
    );
  }
}

/// Collect RowDescription, DataRow*, CommandComplete, and ErrorResponse until ReadyForQuery.
/// Rows of a multi-statement query are concatenated (cols and tag come from the last statement).
/// Each DataRow must match the active RowDescription column count. Results are bounded by PG-MAX-ROWS,
/// PG-MAX-RESULT-BYTES, and PG-MAX-QUERY-MSGS. One CopyIn/CopyBoth request is refused with CopyFail;
/// CopyOut, stray CopyData/CopyDone, or repeated CopyIn fail closed.
// local
// effects: !io
[[nodiscard]] Result<std::pair<Result<PgQueryResult, std::string>, std::pair<std::string, int64_t>>, std::string> pg_query_loop(int64_t fd, std::pair<std::string, int64_t> cur, int64_t deadline, std::vector<PgColDesc> cols, bool has_rd, int64_t ncols, std::vector<std::vector<std::optional<std::string>>> rows, int64_t nrows, int64_t nbytes, std::string tag, std::optional<std::string> err_msg, int64_t steps, bool copy_failed) {
  const auto xar_m = al_if((steps >= int64_t{65536}), [&]() { return err("limit: Postgres query exceeded 65536 non-DataRow messages"); }, [&]() { return read_one_pg_msg(fd, cur, deadline); });
  if (false) {
    if (al_is_null(err_msg)) {
      return err(e);
    } else {
      return err(al_cat(err_msg, " (connection lost: ", e, ")"));
    }
  }
  if (false) {
    const auto msg = al_head(p);
    const auto nbuf = al_tail(p);
    const auto next = al_fx_add(steps, int64_t{1});
    const auto xar_m_2 = msg;
    if (const auto* xar_v = al_get_if<PgRowDesc>(xar_m_2)) {
      const auto cs = xar_v->cols;
      return pg_query_loop(
        fd,
        nbuf,
        deadline,
        cs,
        true,
        al_len(cs),
        rows,
        nrows,
        nbytes,
        tag,
        err_msg,
        next,
        copy_failed
      );
    }
    if (const auto* xar_v = al_get_if<PgDataRow>(xar_m_2)) {
      const auto fs = xar_v->fields;
      const auto nb = row_bytes(fs, nbytes);
      if ((!has_rd) || (!(al_len(fs) == ncols))) {
        return err("protocol: DataRow column count does not match RowDescription");
      } else if (nrows >= int64_t{100000}) {
        return err("limit: Postgres query result exceeded 100000 rows");
      } else if (nb > int64_t{67108864}) {
        return err("limit: Postgres query result exceeded 64 MiB");
      } else {
        return pg_query_loop(
          fd,
          nbuf,
          deadline,
          cols,
          has_rd,
          ncols,
          al_cons(fs, rows),
          al_fx_add(nrows, int64_t{1}),
          nb,
          tag,
          err_msg,
          steps,
          copy_failed
        );
      }
    }
    if (const auto* xar_v = al_get_if<PgCmdComplete>(xar_m_2)) {
      const auto ctag = xar_v->tag;
      return pg_query_loop(
        fd,
        nbuf,
        deadline,
        cols,
        false,
        int64_t{0},
        rows,
        nrows,
        nbytes,
        ctag,
        err_msg,
        next,
        copy_failed
      );
    }
    if (const auto* xar_v = al_get_if<PgEmptyQuery>(xar_m_2)) {
      (void)xar_v;
      return pg_query_loop(
        fd,
        nbuf,
        deadline,
        cols,
        false,
        int64_t{0},
        rows,
        nrows,
        nbytes,
        "",
        err_msg,
        next,
        copy_failed
      );
    }
    if (const auto* xar_v = al_get_if<PgErrorResp>(xar_m_2)) {
      const auto fs = xar_v->fields;
      const auto first_err = al_if(al_is_null(err_msg), [&]() { return pg_error_message(fs); }, [&]() { return err_msg; });
      return pg_query_loop(
        fd,
        nbuf,
        deadline,
        cols,
        false,
        int64_t{0},
        rows,
        nrows,
        nbytes,
        tag,
        first_err,
        next,
        copy_failed
      );
    }
    if (const auto* xar_v = al_get_if<PgReadyForQuery>(xar_m_2)) {
      (void)xar_v;
      if (!al_is_null(err_msg)) {
        return ok(al_cons(err(err_msg), nbuf));
      } else {
        return ok(al_cons(ok(make_pgqueryresult(cols, al_reverse(rows), tag)), nbuf));
      }
    }
    if (const auto* xar_v = al_get_if<PgUnknown>(xar_m_2)) {
      const auto utag = xar_v->tag;
      if ((utag == int64_t{71}) || (utag == int64_t{87})) {
        if (copy_failed) {
          return err("protocol: repeated CopyInResponse after CopyFail");
        } else if (write_msg(fd, pg_encode_copy_fail("COPY is not supported by acr_pg"), deadline)) {
          return pg_query_loop(
            fd,
            nbuf,
            deadline,
            cols,
            has_rd,
            ncols,
            rows,
            nrows,
            nbytes,
            tag,
            err_msg,
            next,
            true
          );
        } else {
          return err("io: failed sending CopyFail");
        }
      } else if (utag == int64_t{72}) {
        return err("protocol: COPY TO STDOUT (CopyOutResponse) is not supported by acr_pg");
      } else if ((utag == int64_t{100}) || (utag == int64_t{99})) {
        return err("protocol: unexpected CopyData/CopyDone outside COPY");
      } else {
        return pg_query_loop(
          fd,
          nbuf,
          deadline,
          cols,
          has_rd,
          ncols,
          rows,
          nrows,
          nbytes,
          tag,
          err_msg,
          next,
          copy_failed
        );
      }
    }
    return pg_query_loop(
      fd,
      nbuf,
      deadline,
      cols,
      has_rd,
      ncols,
      rows,
      nrows,
      nbytes,
      tag,
      err_msg,
      next,
      copy_failed
    );
  }
  return {};
}

/// Tail-recursive Wave-T9A connection actor serializing PostgreSQL queries and socket lifetime.
/// Each query runs against one monotonic deadline of timeout-ms covering its write and all reads.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym pg_conn_loop(int64_t fd, std::string buf, int64_t timeout_ms, bool closed) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<PgReqQuery>(xar_msg)) {
    const auto reply = xar_v->reply;
    const auto ref_2 = xar_v->ref;
    const auto sql = xar_v->sql;
    if (closed) {
      (void)(al_send(reply, PgQueryReply{ref_2, err("io: Postgres connection closed")}));
      return pg_conn_loop(fd, buf, timeout_ms, true);
    } else {
      (void)(pg_encode_query(sql));
      if (false) {
        (void)(al_send(reply, PgQueryReply{ref_2, err(e)}));
        return pg_conn_loop(fd, buf, timeout_ms, false);
      }
      if (false) {
        const auto deadline = deadline_after(timeout_ms);
        if (!(tcp_write_all(fd, wbytes, deadline))) {
          (void)(net::acr_tcp_close(fd));
          (void)(al_send(reply, PgQueryReply{ref_2, err("io: failed writing Query message")}));
          return pg_conn_loop(fd, "", timeout_ms, true);
        } else {
          (void)(pg_query_loop(
            fd,
            std::pair<std::string, int64_t>{buf, int64_t{0}},
            deadline,
            {},
            false,
            int64_t{0},
            {},
            int64_t{0},
            int64_t{0},
            "",
            std::nullopt,
            int64_t{0},
            false
          ));
          if (false) {
            (void)(al_send(reply, PgQueryReply{ref_2, al_head(p)}));
            return pg_conn_loop(fd, cur_rest(al_tail(p)), timeout_ms, false);
          }
          if (false) {
            (void)(net::acr_tcp_close(fd));
            (void)(al_send(reply, PgQueryReply{ref_2, err(e)}));
            return pg_conn_loop(fd, "", timeout_ms, true);
          }
          return {};
        }
      }
      return {};
    }
  }
  if (const auto* xar_v = al_get_if<PgReqClose>(xar_msg)) {
    const auto reply = xar_v->reply;
    const auto ref_2 = xar_v->ref;
    if (!closed) {
      (void)(tcp_write_all(fd, pg_encode_terminate(), deadline_after(timeout_ms)));
      (void)(net::acr_tcp_close(fd));
    }
    (void)(al_send(reply, PgCloseReply{ref_2, true}));
    return al_sym("closed");
  }
  return {};
}

/// Return t iff res is an Err.
// local
[[nodiscard]] bool is_err_p(Result<std::string, std::string> res) {
  (void)(res);
  if (false) {
    return true;
  }
  if (false) {
    return false;
  }
  return false;
}

/// Connect to a PostgreSQL v3.0 server, complete authentication, and spawn a connection actor.
/// timeout-ms (1..PG-MAX-TIMEOUT-MS) bounds the whole handshake and later each query end to end.
// effects: (!io !actors)
[[nodiscard]] Result<PgConn, std::string> pg_connect(std::string host, int64_t port, std::string user, std::string password, std::string database, int64_t timeout_ms) {
  const auto startup = pg_encode_startup(user, database, {});
  if ((timeout_ms < int64_t{1}) || (timeout_ms > int64_t{3600000})) {
    return err("io: Postgres timeout-ms must be in 1..3600000");
  } else if (has_nul(password)) {
    return err("protocol: NUL byte in Postgres password");
  } else if (is_err_p(startup)) {
    (void)(startup);
    if (false) {
      return err(e);
    }
    if (false) {
      return err("protocol: invalid StartupMessage");
    }
    return {};
  } else {
    const auto deadline = deadline_after(timeout_ms);
    const auto fd = net::acr_tcp_connect_opt(host, port, timeout_ms);
    if (al_is_null(fd)) {
      return err("io: failed to connect to Postgres server");
    } else if (!(write_msg(fd, startup, deadline))) {
      (void)(net::acr_tcp_close(fd));
      return err("io: failed sending Postgres StartupMessage");
    } else {
      (void)(pg_startup_loop(
        fd,
        std::pair<std::string, int64_t>{"", int64_t{0}},
        user,
        password,
        deadline,
        int64_t{0},
        int64_t{0},
        {},
        int64_t{0},
        int64_t{0}
      ));
      if (false) {
        (void)(net::acr_tcp_close(fd));
        return err(e);
      }
      if (false) {
        const auto actor = al_spawn([=]() -> AlVal {
          return pg_conn_loop(fd, st.buf, timeout_ms, false);
        }, nullptr);
        return ok(make_pgconn(actor, st.pid, st.secret, st.params, timeout_ms));
      }
      return {};
    }
  }
}

/// Caller-side reply wait: the actor's own request deadline plus queueing and scheduling slack.
// local
[[nodiscard]] int64_t reply_wait_ms(PgConn conn) {
  return al_fx_add(al_fx_mul(int64_t{2}, conn.timeout_ms), int64_t{1000});
}

/// Discard stale connection replies left by earlier timed-out requests of this (synchronous) caller.
// local
// effects: !actors
[[nodiscard]] bool drain_pg_replies() {
  const auto got = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<PgQueryReply>(xar_m)) {
        (void)xar_v;
        return true;
      }
      if (const auto* xar_v = al_get_if<PgCloseReply>(xar_m)) {
        (void)xar_v;
        return true;
      }
      return nullptr;
    }
  }();
  if (al_truthy(got)) {
    return drain_pg_replies();
  } else {
    return true;
  }
}

/// Await PgQueryReply matching ref from actor up to rem ms, probing actor liveness on exponential slices
/// (25..250 ms) so a dead connection actor never hangs callers until 2 * timeout-ms + 1000.
// local
// effects: !actors
[[nodiscard]] Result<PgQueryResult, std::string> await_pg_query(AlPid<PgConnMsg> actor, int64_t ref, int64_t slice, int64_t rem, Result<PgQueryResult, std::string> dead_val, Result<PgQueryResult, std::string> timeout_val) {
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
      return al_cons(nullptr, timeout_val);
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<PgQueryReply>(xar_m)) {
        const auto r = xar_v->ref;
        const auto val = xar_v->res;
        if (r == ref) {
          return al_cons(true, val);
        }
      }
      return nullptr;
    }
  }();
  if (al_truthy(al_head(got))) {
    return al_tail(got);
  } else if (al_fx_sub(rem, w) <= int64_t{0}) {
    return timeout_val;
  } else if (_x_acr_rt_pid_alive(actor)) {
    return await_pg_query(
      actor,
      ref,
      al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{250}; }),
      al_fx_sub(rem, w),
      dead_val,
      timeout_val
    );
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return dead_val;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<PgQueryReply>(xar_m)) {
        const auto r = xar_v->ref;
        const auto val = xar_v->res;
        if (r == ref) {
          return val;
        }
      }
      return {};
    }
  }
}

/// Execute a simple SQL query on conn and return (Ok PgQueryResult) or (Err message).
// effects: (!io !actors)
[[nodiscard]] Result<PgQueryResult, std::string> pg_query(PgConn conn, std::string sql) {
  if (has_nul(sql)) {
    return err("protocol: NUL byte in Postgres simple-query SQL");
  } else if (al_len(sql) > int64_t{16777211}) {
    return err("limit: Postgres message body exceeds 16 MiB");
  } else {
    return pg_conn_rpc(
      conn,
      pgreqquery,
      sql(),
      await_pg_query,
      err("io: Postgres connection closed"),
      err("io: pg-query actor reply timeout")
    );
  }
}

/// Send PostgreSQL Terminate ('X'), close the TCP socket, stop the connection actor, and consume
/// its DOWN so subsequent operations observe the closed actor immediately with zero stale mail.
// effects: (!io !actors)
[[nodiscard]] bool pg_close(PgConn conn) {
  const auto actor = conn.actor;
  if (!_x_acr_rt_pid_alive(actor)) {
    return false;
  } else {
    (void)(drain_pg_replies());
    const auto ref_2 = fresh_ref();
    const auto wait = reply_wait_ms(conn);
    (void)(al_monitor(actor));
    (void)(al_send(actor, PgReqClose{al_self(), ref_2}));
    const auto xar_msg = al_recv_timeout(wait); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<PgCloseReply>(xar_m)) {
        const auto r = xar_v->ref;
        const auto ok = xar_v->ok;
        if (r == ref_2) {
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
                if (al_equal(p, actor)) {
                  xar_mdone = true;
                  (void)(true);
                }
              }
            }
          }
          return al_truthy(ok);
        }
      }
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        if (al_equal(p, actor)) {
          return false;
        }
      }
      return false;
    }
  }
}

}  // namespace acr_pg

