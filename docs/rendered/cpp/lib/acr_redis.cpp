// [Alien pure view (cpp) | 108 fns, 14 structs | 50 effectful]
// effects: spawn=3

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
template <typename T> inline double al_f64(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_arithmetic_v<D> && !std::is_same_v<D, bool>) return static_cast<double>(x);
  else if constexpr (std::is_same_v<D, AlVal>) return static_cast<double>(x);
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_f64(*x) : 0.0;
  else { (void)x; return 0.0; }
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
inline void al_assert(bool ok, const char* kind) { if (!ok) throw std::runtime_error(kind); }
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

namespace acr_redis {

struct RConnValReply;
struct RConnPipeReply;
struct RConnCloseReply;
using RedisConnReply = std::variant<RConnValReply, RConnPipeReply, RConnCloseReply>;
struct RPoolConnReply;
struct RPoolCancelAck;
struct RPoolStatsReply;
struct RPoolStopReply;
using RedisPoolReply = std::variant<RPoolConnReply, RPoolCancelAck, RPoolStatsReply, RPoolStopReply>;

// export: resp-max-depth, resp-max-bulk-len, resp-max-elems, resp-max-line-len, resp-max-push-skip, redis-max-timeout-ms, redis-pool-checkout-ms, respval, respsimple, resperror, respint, respbulk, respnull, respbool, respdouble, respbignum, respbloberror, respverbatim, resparray, respmap, respset, resppush, redisconn, make-redisconn, redisconn-p, redisconn-actor, redisconn-timeout-ms, redisconnmsg, rconncmd, rconnpipeline, rconnclose, rconnshutdown, redisconnreply, rconnvalreply, rconnpipereply, rconnclosereply, redispool, make-redispool, redispool-p, redispool-actor, redispoolmsg, rpoolcheckout, rpoolcheckin, rpooldrop, rpoolcancel, rpoolconnected, rpoolstats, rpoolstop, redispoolreply, rpoolconnreply, rpoolcancelack, rpoolstatsreply, rpoolstopreply, redispoolstats, make-redispoolstats, redispoolstats-p, redispoolstats-idle, redispoolstats-leased, redispoolstats-open, redispoolstats-waiters, redispoolstats-pending, redispoolstats-stopping, resp-encode, resp-encode-cmd, resp-decode-at, resp-decode, redis-connect, redis-cmd, redis-get, redis-set, redis-del, redis-incr, redis-pipeline, redis-close, redis-pool-start, redis-pool-checkout, redis-pool-checkin, redis-pool-drop, redis-pool-cmd, redis-pool-cmd-opts, redis-pool-stats, redis-pool-stop

// namespace net = acr_net  (import acr_net)
// namespace ref = acr_ref  (import acr_ref)
// using namespace result  (import result)

/// Unified RESP3 and RESP2 value AST supporting all wire types.
struct RespSimple {
  std::string val;
};

struct RespError {
  std::string val;
};

struct RespInt {
  int64_t val;
};

struct RespBulk {
  std::string val;
};

struct RespNull {};

struct RespBool {
  bool val;
};

struct RespDouble {
  double val;
};

struct RespBigNum {
  std::string val;
};

struct RespBlobError {
  std::string val;
};

struct RespVerbatim {
  std::string enc;
  std::string val;
};

struct RespArray {
  std::vector<RespVal> items;
};

struct RespMap {
  std::vector<std::pair<RespVal, RespVal>> entries;
};

struct RespSet {
  std::vector<RespVal> items;
};

struct RespPush {
  std::vector<RespVal> items;
};

using RespVal = std::variant<RespSimple, RespError, RespInt, RespBulk, RespNull, RespBool, RespDouble, RespBigNum, RespBlobError, RespVerbatim, RespArray, RespMap, RespSet, RespPush>;

/// Typed request protocol sent to a Redis connection actor (RConnShutdown closes without a reply).
struct RConnCmd {
  AlPid<AlBox<RedisConnReply>> reply;
  int64_t ref;
  std::vector<std::string> args;
};

struct RConnPipeline {
  AlPid<AlBox<RedisConnReply>> reply;
  int64_t ref;
  std::vector<std::vector<std::string>> cmds;
};

struct RConnClose {
  AlPid<AlBox<RedisConnReply>> reply;
  int64_t ref;
};

struct RConnShutdown {};

using RedisConnMsg = std::variant<RConnCmd, RConnPipeline, RConnClose, RConnShutdown>;

/// Typed response protocol returned by a Redis connection actor.
struct RConnValReply {
  int64_t ref;
  Result<RespVal, std::string> res;
};

struct RConnPipeReply {
  int64_t ref;
  Result<std::vector<RespVal>, std::string> res;
};

struct RConnCloseReply {
  int64_t ref;
  bool ok;
};

/// Handle wrapping a live Redis TCP connection actor and its per-request timeout.
struct RedisConn {
  AlPid<RedisConnMsg> actor;
  int64_t timeout_ms;
};

[[nodiscard]] inline RedisConn make_redisconn(AlPid<RedisConnMsg> actor, int64_t timeout_ms) {
  return RedisConn{std::move(actor), std::move(timeout_ms)};
}

/// Snapshot of pool accounting: idle and leased connections, open slots (idle + leased + pending
/// connects), queued waiters, in-flight background connects, and whether the pool is stopping.
struct RedisPoolStats {
  int64_t idle;
  int64_t leased;
  int64_t open;
  int64_t waiters;
  int64_t pending;
  bool stopping;
};

[[nodiscard]] inline RedisPoolStats make_redispoolstats(int64_t idle, int64_t leased, int64_t open, int64_t waiters, int64_t pending, bool stopping) {
  return RedisPoolStats{std::move(idle), std::move(leased), std::move(open), std::move(waiters), std::move(pending), std::move(stopping)};
}

/// Typed request protocol sent to a Redis connection pool manager actor. RPoolConnected is sent
/// only by the pool's own background connector actors.
struct RPoolCheckout {
  AlPid<AlBox<RedisPoolReply>> reply;
  int64_t ref;
};

struct RPoolCheckin {
  RedisConn conn;
};

struct RPoolDrop {
  RedisConn conn;
};

struct RPoolCancel {
  AlPid<AlBox<RedisPoolReply>> reply;
  int64_t ref;
};

struct RPoolConnected {
  Result<RedisConn, std::string> res;
};

struct RPoolStats {
  AlPid<AlBox<RedisPoolReply>> reply;
  int64_t ref;
};

struct RPoolStop {
  AlPid<AlBox<RedisPoolReply>> reply;
  int64_t ref;
};

using RedisPoolMsg = std::variant<RPoolCheckout, RPoolCheckin, RPoolDrop, RPoolCancel, RPoolConnected, RPoolStats, RPoolStop>;

/// Typed response protocol returned by a Redis connection pool manager actor.
struct RPoolConnReply {
  int64_t ref;
  Result<RedisConn, std::string> res;
};

struct RPoolCancelAck {
  int64_t ref;
};

struct RPoolStatsReply {
  int64_t ref;
  RedisPoolStats stats;
};

struct RPoolStopReply {
  int64_t ref;
  bool ok;
};

/// Handle wrapping a running Redis connection pool manager actor.
struct RedisPool {
  AlPid<RedisPoolMsg> actor;
};

[[nodiscard]] inline RedisPool make_redispool(AlPid<RedisPoolMsg> actor) {
  return RedisPool{std::move(actor)};
}

/// Explicit continuation frame for O(1)-stack RESP3 aggregate decoding under Wasm32 --wasm-no-tail-call.
/// DecSeq kind: 0 = RespArray, 1 = RespSet, 2 = RespPush.
struct DecSeq {
  int64_t kind;
  int64_t rem;
  std::vector<RespVal> items;
};

struct DecMap {
  int64_t rem;
  std::optional<RespVal> key;
  std::vector<std::pair<RespVal, RespVal>> entries;
};

struct DecAttr {
  int64_t rem_vals;
};

using RespDecFrame = std::variant<DecSeq, DecMap, DecAttr>;

/// Incremental O(N) RESP2/RESP3 frame-completion scanner for trickled reads (avoids O(N^2) buffer copy & re-parse).
/// status: 0 = need more bytes, 1 = frame complete or malformed (join chunks once and run resp-decode-at).
struct RespScan {
  int64_t status;
  int64_t rem;
  int64_t skip;
  std::vector<std::string> line_chunks;
  int64_t line_len;
  bool prev_cr;
};

[[nodiscard]] inline RespScan make_respscan(int64_t status, int64_t rem, int64_t skip, std::vector<std::string> line_chunks, int64_t line_len, bool prev_cr) {
  return RespScan{std::move(status), std::move(rem), std::move(skip), std::move(line_chunks), std::move(line_len), std::move(prev_cr)};
}

/// Static pool configuration used by background connector actors.
struct PoolCfg {
  std::string host;
  int64_t port;
  int64_t timeout_ms;
  int64_t size;
};

[[nodiscard]] inline PoolCfg make_poolcfg(std::string host, int64_t port, int64_t timeout_ms, int64_t size) {
  return PoolCfg{std::move(host), std::move(port), std::move(timeout_ms), std::move(size)};
}

/// Queued pool checkout request: the caller pid and its per-request correlation ref.
struct PoolWaiter {
  AlPid<RedisPoolReply> reply;
  int64_t ref;
};

[[nodiscard]] inline PoolWaiter make_poolwaiter(AlPid<RedisPoolReply> reply, int64_t ref) {
  return PoolWaiter{std::move(reply), std::move(ref)};
}

/// Active lease: the monitored caller holding conn under checkout ref.
struct PoolLease {
  AlPid<RedisPoolReply> holder;
  int64_t ref;
  RedisConn conn;
};

[[nodiscard]] inline PoolLease make_poollease(AlPid<RedisPoolReply> holder, int64_t ref, RedisConn conn) {
  return PoolLease{std::move(holder), std::move(ref), std::move(conn)};
}

/// Pool manager state. open counts idle + leased + pending connects and never exceeds the pool size;
/// waiters are newest-first; mons lists callers already monitored for crash cleanup.
struct PoolSt {
  std::vector<RedisConn> idle;
  std::vector<PoolWaiter> waiters;
  std::vector<PoolLease> leases;
  int64_t open;
  int64_t pending;
  std::vector<AlPid<RedisPoolReply>> mons;
  bool stopping;
};

[[nodiscard]] inline PoolSt make_poolst(std::vector<RedisConn> idle, std::vector<PoolWaiter> waiters, std::vector<PoolLease> leases, int64_t open, int64_t pending, std::vector<AlPid<RedisPoolReply>> mons, bool stopping) {
  return PoolSt{std::move(idle), std::move(waiters), std::move(leases), std::move(open), std::move(pending), std::move(mons), std::move(stopping)};
}

struct RedisConn;
struct RedisPoolStats;
struct RedisPool;
struct RespScan;
struct PoolCfg;
struct PoolWaiter;
struct PoolLease;
struct PoolSt;
[[nodiscard]] bool valid_bignum_p(std::string s);
[[nodiscard]] Result<double, std::string> parse_resp_double(std::string s);
[[nodiscard]] Result<std::pair<RespVal, std::pair<std::string, int64_t>>, std::string> resp_fill(int64_t fd, std::vector<std::string> chunks, int64_t total, RespScan sc, int64_t deadline, bool blocking);

/// Maximum aggregate nesting depth allowed during RESP3/RESP2 encoding and decoding.
[[nodiscard]] int64_t resp_max_depth() {
  return int64_t{64};
}

/// Maximum bulk string, blob error, or verbatim string payload length (16 MiB).
[[nodiscard]] int64_t resp_max_bulk_len() {
  return int64_t{16777216};
}

/// Maximum element count allowed in a single RESP3 array, map, set, or push.
[[nodiscard]] int64_t resp_max_elems() {
  return int64_t{65536};
}

/// Maximum single RESP header/simple line length before CRLF (64 KiB).
[[nodiscard]] int64_t resp_max_line_len() {
  return int64_t{65536};
}

/// Maximum consecutive out-of-band RESP3 Push frames skipped while awaiting one command reply.
[[nodiscard]] int64_t resp_max_push_skip() {
  return int64_t{4096};
}

/// Largest accepted per-request timeout-ms for Redis connections (1 hour); timeouts must be >= 1.
[[nodiscard]] int64_t redis_max_timeout_ms() {
  return int64_t{3600000};
}

/// Default time redis-pool-cmd waits for a pool checkout before cancelling its queued request.
[[nodiscard]] int64_t redis_pool_checkout_ms() {
  return int64_t{30000};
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

/// Pre-allocated decimal strings for 0..63 to avoid per-token integer formatting allocations.
// local
[[nodiscard]] std::vector<std::string> small_int_table() {
  return std::vector<std::string>{
    "0",
    "1",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
    "9",
    "10",
    "11",
    "12",
    "13",
    "14",
    "15",
    "16",
    "17",
    "18",
    "19",
    "20",
    "21",
    "22",
    "23",
    "24",
    "25",
    "26",
    "27",
    "28",
    "29",
    "30",
    "31",
    "32",
    "33",
    "34",
    "35",
    "36",
    "37",
    "38",
    "39",
    "40",
    "41",
    "42",
    "43",
    "44",
    "45",
    "46",
    "47",
    "48",
    "49",
    "50",
    "51",
    "52",
    "53",
    "54",
    "55",
    "56",
    "57",
    "58",
    "59",
    "60",
    "61",
    "62",
    "63",
  };
}

/// Format integer n as decimal string, using the zero-alloc constant table for 0..63.
// local
[[nodiscard]] std::string int_str(int64_t n) {
  if ((n >= int64_t{0}) && (n < int64_t{64})) {
    return al_vec_ref(small_int_table(), n);
  } else {
    return al_str(n);
  }
}

/// Return t iff s can be framed as a RESP line: no CR or LF bytes and at most RESP-MAX-LINE-LEN bytes.
// local
[[nodiscard]] bool line_safe_p(std::string s) {
  return ((al_len(s) <= int64_t{65536}) &&
    (al_bytes_find_byte(s, int64_t{0}, int64_t{13}) < int64_t{0}) &&
    (al_bytes_find_byte(s, int64_t{0}, int64_t{10}) < int64_t{0}));
}

/// Push a length-prefixed blob (bulk string or blob error) onto reversed chunk list acc.
// local
[[nodiscard]] Result<std::vector<std::string>, std::string> push_blob(std::string prefix, std::string s, std::vector<std::string> acc) {
  const auto n = al_len(s);
  if (n > int64_t{16777216}) {
    return err("limit: RESP bulk payload exceeds 16 MiB");
  } else {
    return ok(al_cons("\r\n", al_cons(s, al_cons("\r\n", al_cons(int_str(n), al_cons(prefix, acc))))));
  }
}

/// Prepend reversed RespVal items tagged with depth onto worklist rest in wire order (O(1) stack).
// local
[[nodiscard]] std::vector<std::pair<RespVal, int64_t>> push_enc_items_rev(std::vector<RespVal> rxs, int64_t depth, std::vector<std::pair<RespVal, int64_t>> rest) {
  if (al_list_empty(rxs)) {
    return rest;
  } else {
    return push_enc_items_rev(al_tail(rxs), depth, al_cons(al_cons(al_head(rxs), depth), rest));
  }
}

/// Prepend reversed (key . val) RespVal pairs tagged with depth onto worklist rest so keys precede values (O(1) stack).
// local
[[nodiscard]] std::vector<std::pair<RespVal, int64_t>> push_enc_pairs_rev(std::vector<std::pair<RespVal, RespVal>> rxs, int64_t depth, std::vector<std::pair<RespVal, int64_t>> rest) {
  if (al_list_empty(rxs)) {
    return rest;
  } else {
    const auto kv = al_head(rxs);
    return push_enc_pairs_rev(
      al_tail(rxs),
      depth,
      al_cons(al_cons(al_head(kv), depth), al_cons(al_cons(al_tail(kv), depth), rest))
    );
  }
}

/// Strictly self-tail-recursive explicit-worklist RESP3 encoder (O(1) stack under Wasm32 --wasm-no-tail-call).
// local
[[nodiscard]] Result<std::vector<std::string>, std::string> encode_stack_loop(std::vector<std::pair<RespVal, int64_t>> work, std::vector<std::string> acc) {
  if (al_list_empty(work)) {
    return ok(acc);
  } else {
    const auto item = al_head(work);
    const auto v = al_head(item);
    const auto depth = al_tail(item);
    const auto tail = al_tail(work);
    if (depth > int64_t{64}) {
      return err("limit: RESP nesting depth exceeds 64");
    } else {
      const auto xar_m = v;
      if (const auto* xar_v = al_get_if<RespSimple>(xar_m)) {
        const auto s = xar_v->val;
        if (line_safe_p(s)) {
          return encode_stack_loop(tail, al_cons("\r\n", al_cons(s, al_cons("+", acc))));
        } else {
          return err("protocol: CR/LF in RESP simple string");
        }
      }
      if (const auto* xar_v = al_get_if<RespError>(xar_m)) {
        const auto s = xar_v->val;
        if (line_safe_p(s)) {
          return encode_stack_loop(tail, al_cons("\r\n", al_cons(s, al_cons("-", acc))));
        } else {
          return err("protocol: CR/LF in RESP simple error");
        }
      }
      if (const auto* xar_v = al_get_if<RespInt>(xar_m)) {
        const auto n = xar_v->val;
        return encode_stack_loop(tail, al_cons("\r\n", al_cons(int_str(n), al_cons(":", acc))));
      }
      if (const auto* xar_v = al_get_if<RespBulk>(xar_m)) {
        const auto s = xar_v->val;
        (void)(push_blob("$", s, acc));
        if (false) {
          return err(e);
        }
        if (false) {
          return encode_stack_loop(tail, acc1);
        }
        return {};
      }
      if (const auto* xar_v = al_get_if<RespNull>(xar_m)) {
        (void)xar_v;
        return encode_stack_loop(tail, al_cons("_\r\n", acc));
      }
      if (const auto* xar_v = al_get_if<RespBool>(xar_m)) {
        const auto b = xar_v->val;
        return encode_stack_loop(tail, al_cons((al_truthy(b) ? "#t\r\n" : "#f\r\n"), acc));
      }
      if (const auto* xar_v = al_get_if<RespDouble>(xar_m)) {
        const auto d = xar_v->val;
        const auto s = al_str(d);
        (void)(parse_resp_double(s));
        if (false) {
          return err("protocol: RESP3 double has no valid wire form");
        }
        if (false) {
          return encode_stack_loop(tail, al_cons("\r\n", al_cons(s, al_cons(",", acc))));
        }
        return {};
      }
      if (const auto* xar_v = al_get_if<RespBigNum>(xar_m)) {
        const auto s = xar_v->val;
        if (line_safe_p(s) && valid_bignum_p(s)) {
          return encode_stack_loop(tail, al_cons("\r\n", al_cons(s, al_cons("(", acc))));
        } else {
          return err("protocol: invalid RESP3 bignum");
        }
      }
      if (const auto* xar_v = al_get_if<RespBlobError>(xar_m)) {
        const auto s = xar_v->val;
        (void)(push_blob("!", s, acc));
        if (false) {
          return err(e);
        }
        if (false) {
          return encode_stack_loop(tail, acc1);
        }
        return {};
      }
      if (const auto* xar_v = al_get_if<RespVerbatim>(xar_m)) {
        const auto enc = xar_v->enc;
        const auto s = xar_v->val;
        if (!(al_len(enc) == int64_t{3})) {
          return err("protocol: RESP3 verbatim encoding must be 3 bytes");
        } else {
          const auto n = al_fx_add(int64_t{4}, al_len(s));
          if (n > int64_t{16777216}) {
            return err("limit: RESP bulk payload exceeds 16 MiB");
          } else {
            return encode_stack_loop(
              tail,
              al_cons("\r\n", al_cons(s, al_cons(":", al_cons(enc, al_cons("\r\n", al_cons(int_str(n), al_cons("=", acc)))))))
            );
          }
        }
      }
      if (const auto* xar_v = al_get_if<RespArray>(xar_m)) {
        const auto items = xar_v->items;
        const auto cnt = al_len(items);
        if (cnt > int64_t{65536}) {
          return err("limit: RESP aggregate exceeds 65536 elements");
        } else {
          return encode_stack_loop(
            push_enc_items_rev(al_reverse(items), al_fx_add(depth, int64_t{1}), tail),
            al_cons("\r\n", al_cons(int_str(cnt), al_cons("*", acc)))
          );
        }
      }
      if (const auto* xar_v = al_get_if<RespMap>(xar_m)) {
        const auto entries = xar_v->entries;
        const auto cnt = al_len(entries);
        if (cnt > int64_t{65536}) {
          return err("limit: RESP aggregate exceeds 65536 elements");
        } else {
          return encode_stack_loop(
            push_enc_pairs_rev(al_reverse(entries), al_fx_add(depth, int64_t{1}), tail),
            al_cons("\r\n", al_cons(int_str(cnt), al_cons("%", acc)))
          );
        }
      }
      if (const auto* xar_v = al_get_if<RespSet>(xar_m)) {
        const auto items = xar_v->items;
        const auto cnt = al_len(items);
        if (cnt > int64_t{65536}) {
          return err("limit: RESP aggregate exceeds 65536 elements");
        } else {
          return encode_stack_loop(
            push_enc_items_rev(al_reverse(items), al_fx_add(depth, int64_t{1}), tail),
            al_cons("\r\n", al_cons(int_str(cnt), al_cons("~", acc)))
          );
        }
      }
      if (const auto* xar_v = al_get_if<RespPush>(xar_m)) {
        const auto items = xar_v->items;
        const auto cnt = al_len(items);
        if (cnt > int64_t{65536}) {
          return err("limit: RESP aggregate exceeds 65536 elements");
        } else {
          return encode_stack_loop(
            push_enc_items_rev(al_reverse(items), al_fx_add(depth, int64_t{1}), tail),
            al_cons("\r\n", al_cons(int_str(cnt), al_cons(">", acc)))
          );
        }
      }
      return {};
    }
  }
}

/// Encode one RespVal at nesting depth onto reversed chunk list acc using O(1) call stack.
// local
[[nodiscard]] Result<std::vector<std::string>, std::string> encode_depth_acc(RespVal v, int64_t depth, std::vector<std::string> acc) {
  return encode_stack_loop(std::vector<std::pair<RespVal, int64_t>>{al_cons(v, depth)}, acc);
}

/// Encode any RespVal into canonical RESP3 wire bytes in a single pass, or (Err msg) on error.
[[nodiscard]] Result<std::string, std::string> resp_encode(RespVal v) {
  const auto xar_m = v;
  if (const auto* xar_v = std::get_if<RespSimple>(&xar_m)) {
    const auto s = xar_v->val;
    if (line_safe_p(s)) {
      return ok(al_cat("+", s, "\r\n"));
    } else {
      return err("protocol: CR/LF in RESP simple string");
    }
  }
  if (const auto* xar_v = std::get_if<RespError>(&xar_m)) {
    const auto s = xar_v->val;
    if (line_safe_p(s)) {
      return ok(al_cat("-", s, "\r\n"));
    } else {
      return err("protocol: CR/LF in RESP simple error");
    }
  }
  if (const auto* xar_v = std::get_if<RespInt>(&xar_m)) {
    const auto n = xar_v->val;
    return ok(al_cat(":", int_str(n), "\r\n"));
  }
  if (const auto* xar_v = std::get_if<RespBulk>(&xar_m)) {
    const auto s = xar_v->val;
    const auto n = al_len(s);
    if (n > int64_t{16777216}) {
      return err("limit: RESP bulk payload exceeds 16 MiB");
    } else {
      return ok(al_cat("$", int_str(n), "\r\n", s, "\r\n"));
    }
  }
  if (const auto* xar_v = std::get_if<RespNull>(&xar_m)) {
    (void)xar_v;
    return ok("_\r\n");
  }
  if (const auto* xar_v = std::get_if<RespBool>(&xar_m)) {
    const auto b = xar_v->val;
    return ok((al_truthy(b) ? "#t\r\n" : "#f\r\n"));
  }
  (void)(encode_depth_acc(v, int64_t{0}, {}));
  if (false) {
    return err(e);
  }
  if (false) {
    return ok(al_bytes_concat(al_reverse(chunks)));
  }
  return {};
}

/// Push bulk string argument tokens onto reversed chunk list acc.
// local
[[nodiscard]] std::vector<std::string> push_cmd_args(std::vector<std::string> args, std::vector<std::string> acc) {
  if (al_list_empty(args)) {
    return acc;
  } else {
    const auto a = al_head(args);
    return push_cmd_args(
      al_tail(args),
      al_cons("\r\n", al_cons(a, al_cons("\r\n", al_cons(int_str(al_len(a)), al_cons("$", acc)))))
    );
  }
}

/// Encode a Redis command (list of argument strings) as a RESP array of length-prefixed bulk strings,
/// which is binary-safe and therefore immune to CRLF frame injection. Fast-paths 1..4 arg commands.
[[nodiscard]] std::string resp_encode_cmd(std::vector<std::string> args) {
  if (al_list_empty(args)) {
    return "*0\r\n";
  } else {
    const auto a0 = al_head(args);
    const auto r1 = al_tail(args);
    if (al_list_empty(r1)) {
      return al_cat("*1\r\n$", int_str(al_len(a0)), "\r\n", a0, "\r\n");
    } else {
      const auto a1 = al_head(r1);
      const auto r2 = al_tail(r1);
      if (al_list_empty(r2)) {
        return al_cat("*2\r\n$", int_str(al_len(a0)), "\r\n", a0, "\r\n$", int_str(al_len(a1)), "\r\n", a1, "\r\n");
      } else {
        const auto a2 = al_head(r2);
        const auto r3 = al_tail(r2);
        if (al_list_empty(r3)) {
          return al_cat("*3\r\n$", int_str(al_len(a0)), "\r\n", a0, "\r\n$", int_str(al_len(a1)), "\r\n", a1, "\r\n$", int_str(al_len(a2)), "\r\n", a2, "\r\n");
        } else {
          const auto a3 = al_head(r3);
          const auto r4 = al_tail(r3);
          if (al_list_empty(r4)) {
            return al_cat("*4\r\n$", int_str(al_len(a0)), "\r\n", a0, "\r\n$", int_str(al_len(a1)), "\r\n", a1, "\r\n$", int_str(al_len(a2)), "\r\n", a2, "\r\n$", int_str(al_len(a3)), "\r\n", a3, "\r\n");
          } else {
            return al_bytes_concat(al_reverse(push_cmd_args(args, al_cons("\r\n", al_cons(int_str(al_len(args)), al_list("*"))))));
          }
        }
      }
    }
  }
}

/// Find the next CRLF starting at pos within limit bytes, rejecting bare CR or LF inside the line.
/// Returns >= 0 on found, -1 if incomplete, -2 if line exceeds limit, -3 on bare CR or LF.
// local
[[nodiscard]] int64_t find_crlf(std::string buf, int64_t n, int64_t pos, int64_t limit) {
  const auto cr = al_bytes_find_byte(buf, pos, int64_t{13});
  const auto lf = al_bytes_find_byte(buf, pos, int64_t{10});
  if ((lf >= int64_t{0}) && ((cr < int64_t{0}) || (lf < cr))) {
    if (al_fx_sub(lf, pos) > limit) {
      return int64_t{-2};
    } else {
      return int64_t{-3};
    }
  } else if (cr < int64_t{0}) {
    if (al_fx_sub(n, pos) > limit) {
      return int64_t{-2};
    } else {
      return int64_t{-1};
    }
  } else if (al_fx_sub(cr, pos) > limit) {
    return int64_t{-2};
  } else if (al_fx_add(cr, int64_t{1}) >= n) {
    return int64_t{-1};
  } else if (al_at(buf, al_fx_add(cr, int64_t{1})) == int64_t{10}) {
    return cr;
  } else {
    return int64_t{-3};
  }
}

/// Strictly parse decimal digits in s[pos..end) by accumulating negative values so -2^60 fits exactly.
// local
[[nodiscard]] Result<int64_t, std::string> parse_strict_int_loop(std::string s, int64_t pos, int64_t end, bool neg, int64_t acc) {
  if (pos == end) {
    return ok(al_if(neg, [&]() { return acc; }, [&]() { return al_fx_sub(int64_t{0}, acc); }));
  } else {
    const auto c = al_at(s, pos);
    if ((c < int64_t{48}) || (c > int64_t{57})) {
      return err("protocol: invalid integer digit in RESP frame");
    } else {
      const auto d = al_fx_sub(c, int64_t{48});
      const auto max_last = (neg ? int64_t{6} : int64_t{5});
      if ((acc < int64_t{-115292150460684697LL}) ||
        ((acc == int64_t{-115292150460684697LL}) && (d > max_last))) {
        return err("limit: RESP integer overflows 61-bit i64");
      } else {
        return parse_strict_int_loop(
          s,
          al_fx_add(pos, int64_t{1}),
          end,
          neg,
          al_fx_sub(al_fx_mul(acc, int64_t{10}), d)
        );
      }
    }
  }
}

/// Strictly parse an exact signed 61-bit decimal integer from s[start..end) with zero slicing
/// (non-empty, optional leading '-' or '+').
// local
[[nodiscard]] Result<int64_t, std::string> parse_strict_int_range(std::string s, int64_t start, int64_t end) {
  if (start >= end) {
    return err("protocol: empty integer in RESP frame");
  } else if (al_at(s, start) == int64_t{45}) {
    if (al_fx_add(start, int64_t{1}) == end) {
      return err("protocol: lone minus sign in RESP integer");
    } else {
      return parse_strict_int_loop(s, al_fx_add(start, int64_t{1}), end, true, int64_t{0});
    }
  } else if (al_at(s, start) == int64_t{43}) {
    if (al_fx_add(start, int64_t{1}) == end) {
      return err("protocol: lone plus sign in RESP integer");
    } else {
      return parse_strict_int_loop(s, al_fx_add(start, int64_t{1}), end, false, int64_t{0});
    }
  } else {
    return parse_strict_int_loop(s, start, end, false, int64_t{0});
  }
}

/// Parse a non-negative RESP length directly from s[start..end) with zero slicing, rejecting '+'
/// signs, '-0', and negative lengths other than literal "-1" when allow-neg1 is true.
// local
[[nodiscard]] Result<int64_t, std::string> parse_resp_len_range(std::string s, int64_t start, int64_t end, bool allow_neg1) {
  if (start >= end) {
    return err("protocol: empty length in RESP frame");
  } else if (allow_neg1 &&
    (al_fx_sub(end, start) == int64_t{2}) &&
    (al_at(s, start) == int64_t{45}) &&
    (al_at(s, al_fx_add(start, int64_t{1})) == int64_t{49})) {
    return ok(int64_t{-1});
  } else if (al_at(s, start) == int64_t{45}) {
    return err("protocol: invalid negative RESP length");
  } else if (al_at(s, start) == int64_t{43}) {
    return err("protocol: invalid signed RESP length");
  } else {
    return parse_strict_int_loop(s, start, end, false, int64_t{0});
  }
}

/// Verify that s is a syntactically valid decimal big number (optional '-' or '+', 1+ ASCII digits).
// local
[[nodiscard]] bool valid_bignum_loop(std::string s, int64_t pos, int64_t n) {
  if (pos == n) {
    return true;
  } else {
    const auto c = al_at(s, pos);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return valid_bignum_loop(s, al_fx_add(pos, int64_t{1}), n);
    } else {
      return false;
    }
  }
}

/// Validate a RESP3 BigNumber payload string.
// local
[[nodiscard]] bool valid_bignum_p(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return false;
  } else if ((al_at_c<0>(s) == int64_t{45}) || (al_at_c<0>(s) == int64_t{43})) {
    return ((n > int64_t{1}) && valid_bignum_loop(s, int64_t{1}, n));
  } else {
    return valid_bignum_loop(s, int64_t{0}, n);
  }
}

/// Return the index of the first non-digit byte in s at or after pos (n when all digits).
// local
[[nodiscard]] int64_t skip_digits(std::string s, int64_t pos, int64_t n) {
  if ((pos < n) && (al_at(s, pos) >= int64_t{48}) && (al_at(s, pos) <= int64_t{57})) {
    return skip_digits(s, al_fx_add(pos, int64_t{1}), n);
  } else {
    return pos;
  }
}

/// Validate the exponent tail `[eE][+-]?digit+` (or nothing) of a RESP3 double starting at pos.
// local
[[nodiscard]] bool valid_double_exp(std::string s, int64_t pos, int64_t n) {
  if (pos == n) {
    return true;
  } else if (!((al_at(s, pos) == int64_t{101}) || (al_at(s, pos) == int64_t{69}))) {
    return false;
  } else {
    const auto p1 = al_fx_add(pos, int64_t{1});
    const auto p2 = al_if(((p1 < n) && ((al_at(s, p1) == int64_t{43}) || (al_at(s, p1) == int64_t{45}))), [&]() { return al_fx_add(p1, int64_t{1}); }, [&]() { return p1; });
    const auto p3 = skip_digits(s, p2, n);
    return ((p3 > p2) && (p3 == n));
  }
}

/// Validate a finite RESP3 double `[+-]?digit+(.digit+)?([eE][+-]?digit+)?` before calling f64.
// local
[[nodiscard]] bool valid_double_p(std::string s) {
  const auto n = al_len(s);
  const auto p0 = (((n > int64_t{0}) && ((al_at_c<0>(s) == int64_t{45}) || (al_at_c<0>(s) == int64_t{43}))) ? int64_t{1} : int64_t{0});
  const auto p1 = skip_digits(s, p0, n);
  if (p1 == p0) {
    return false;
  } else if ((p1 < n) && (al_at(s, p1) == int64_t{46})) {
    const auto p2 = skip_digits(s, al_fx_add(p1, int64_t{1}), n);
    return ((p2 > al_fx_add(p1, int64_t{1})) && valid_double_exp(s, p2, n));
  } else {
    return valid_double_exp(s, p1, n);
  }
}

/// Parse a RESP3 double payload (supporting inf, +inf, -inf, nan, and finite decimal/scientific forms).
// local
[[nodiscard]] Result<double, std::string> parse_resp_double(std::string s) {
  if (al_equal(s, "inf") || al_equal(s, "+inf")) {
    return ok(al_f64("inf"));
  } else if (al_equal(s, "-inf")) {
    return ok(al_f64("-inf"));
  } else if (al_equal(s, "nan")) {
    return ok(al_f64("nan"));
  } else if (valid_double_p(s)) {
    return ok(al_f64(s));
  } else {
    return err("protocol: invalid RESP3 double literal");
  }
}

/// Decode a length-prefixed bulk payload starting after the header CRLF.
// local
[[nodiscard]] Result<std::pair<std::string, int64_t>, std::string> decode_bulk_payload(std::string buf, int64_t n, int64_t body_start, int64_t blen) {
  if (blen > int64_t{16777216}) {
    return err("limit: RESP bulk length exceeds 16 MiB");
  } else if (blen < int64_t{0}) {
    return err("protocol: invalid negative RESP bulk length");
  } else if (al_fx_add(al_fx_add(body_start, blen), int64_t{2}) > n) {
    return err("incomplete: bulk payload truncated");
  } else {
    const auto end = al_fx_add(body_start, blen);
    if ((al_at(buf, end) == int64_t{13}) &&
      (al_at(buf, al_fx_add(end, int64_t{1})) == int64_t{10})) {
      return ok(al_cons(al_sub(buf, body_start, end), al_fx_add(end, int64_t{2})));
    } else {
      return err("protocol: missing CRLF after RESP bulk payload");
    }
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

/// Find the header CRLF at lstart, binding cr-var on success or returning the standard RESP header Err.
// macro
[[nodiscard]] AlVal with_crlf(auto cr_var, auto buf, auto n, auto lstart, auto body) {
  return al_list(
    al_sym("let"),
    al_list(al_list(cr_var, al_list(al_sym("find-crlf"), buf, n, lstart, int64_t{65536}))),
    al_list(
      al_sym("cond"),
      al_list(
        al_list(al_sym("fx="), cr_var, int64_t{-1}),
        al_list(al_sym("err"), "incomplete: header line awaiting CRLF")
      ),
      al_list(
        al_list(al_sym("fx="), cr_var, int64_t{-2}),
        al_list(al_sym("err"), "limit: RESP header line exceeds 64 KiB")
      ),
      al_list(
        al_list(al_sym("fx="), cr_var, int64_t{-3}),
        al_list(al_sym("err"), "protocol: bare CR or LF in RESP header line")
      ),
      al_list(true, body)
    )
  );
}

/// Emit an inline bounds + CRLF check for a fast-path RESP bulk string slice.
// macro
[[nodiscard]] AlVal decode_bulk_slice(auto buf, auto n, auto bstart, auto blen) {
  return al_list(
    al_sym("let*"),
    al_list(
      al_list(al_sym("__bl"), blen),
      al_list(al_sym("__bs"), bstart),
      al_list(al_sym("__end"), sexp(al_sym("fx+"), al_sym("__bs"), al_sym("__bl")))
    ),
    al_list(
      al_sym("cond"),
      al_list(
        al_list(al_sym("fx>"), sexp(al_sym("fx+"), al_sym("__end"), int64_t{2}), n),
        al_list(al_sym("err"), "incomplete: bulk payload truncated")
      ),
      al_list(
        al_list(
          al_sym("and"),
          al_list(al_sym("fx="), al_list(al_sym("byte"), buf, al_sym("__end")), int64_t{13}),
          al_list(
            al_sym("fx="),
            al_list(al_sym("byte"), buf, sexp(al_sym("fx+"), al_sym("__end"), int64_t{1})),
            int64_t{10}
          )
        ),
        al_list(
          al_sym("ok"),
          al_list(
            al_sym("cons"),
            al_list(
              al_sym("respbulk"),
              al_list(al_sym("sub"), buf, al_sym("__bs"), al_sym("__end"))
            ),
            sexp(al_sym("fx+"), al_sym("__end"), int64_t{2})
          )
        )
      ),
      al_list(true, al_list(al_sym("err"), "protocol: missing CRLF after RESP bulk payload"))
    )
  );
}

/// Wrap a completed sequence of RESP items according to DecSeq kind (0=Array, 1=Set, 2=Push).
// local
[[nodiscard]] RespVal wrap_seq_val(int64_t kind, std::vector<RespVal> items) {
  if (kind == int64_t{0}) {
    return RespArray{items};
  } else if (kind == int64_t{1}) {
    return RespSet{items};
  } else {
    return RespPush{items};
  }
}

/// Unwind completed aggregate frames after decoding one RespVal; returns (values done? top-val frames depth).
// local
[[nodiscard]] std::tuple<bool, RespVal, std::vector<RespDecFrame>, int64_t> deliver_resp_frames(RespVal val, std::vector<RespDecFrame> frames, int64_t depth) {
  if (al_list_empty(frames)) {
    return std::make_tuple(true, val, {}, depth);
  } else {
    const auto top = al_head(frames);
    const auto rest = al_tail(frames);
    const auto xar_m = top;
    if (const auto* xar_v = al_get_if<DecSeq>(xar_m)) {
      const auto kind = xar_v->kind;
      const auto rem = xar_v->rem;
      const auto items = xar_v->items;
      const auto items1 = al_cons(val, items);
      const auto rem1 = al_fx_sub(rem, int64_t{1});
      if (rem1 == int64_t{0}) {
        return deliver_resp_frames(
          wrap_seq_val(kind, al_reverse(items1)),
          rest,
          al_fx_sub(depth, int64_t{1})
        );
      } else {
        return std::make_tuple(false, val, al_cons(DecSeq{kind, rem1, items1}, rest), depth);
      }
    }
    if (const auto* xar_v = al_get_if<DecMap>(xar_m)) {
      const auto rem = xar_v->rem;
      const auto key = xar_v->key;
      const auto entries = xar_v->entries;
      if (al_is_null(key)) {
        return std::make_tuple(false, val, al_cons(DecMap{rem, val, entries}, rest), depth);
      } else {
        const auto entries1 = al_cons(al_cons(key, val), entries);
        const auto rem1 = al_fx_sub(rem, int64_t{1});
        if (rem1 == int64_t{0}) {
          return deliver_resp_frames(RespMap{al_reverse(entries1)}, rest, al_fx_sub(depth, int64_t{1}));
        } else {
          return std::make_tuple(false, val, al_cons(DecMap{rem1, std::nullopt, entries1}, rest), depth);
        }
      }
    }
    if (const auto* xar_v = al_get_if<DecAttr>(xar_m)) {
      const auto rem_vals = xar_v->rem_vals;
      if (rem_vals == int64_t{0}) {
        return deliver_resp_frames(val, rest, al_fx_sub(depth, int64_t{1}));
      } else {
        return std::make_tuple(false, val, al_cons(DecAttr{al_fx_sub(rem_vals, int64_t{1})}, rest), depth);
      }
    }
    return {};
  }
}

/// General bulk string decoder fallback after prefix '$' when length is not 1-2 ASCII digits.
// local
[[nodiscard]] Result<std::pair<RespVal, int64_t>, std::string> decode_bulk_slow(std::string buf, int64_t n, int64_t lstart) {
  return with_crlf(
    cr,
    buf,
    n,
    lstart,
    let_ok(
      (blen(parse_resp_len_range(buf, lstart, cr, true)))(),
      [&]() -> AlVal {
        if (blen == int64_t{-1}) {
          return ok(al_cons(RespNull{}, al_fx_add(cr, int64_t{2})));
        } else {
          return let_ok(
            (p(decode_bulk_payload(buf, n, al_fx_add(cr, int64_t{2}), blen)))(),
            ok(al_cons(RespBulk{al_head(p)}, al_tail(p)))
          );
        }
      }()
    )
  );
}

/// Fast-path bulk string decode after prefix '$': handles 1-digit and 2-digit lengths without
/// calling find-crlf or allocating intermediate Result/pair wrappers.
// local
[[nodiscard]] Result<std::pair<RespVal, int64_t>, std::string> decode_bulk_fast(std::string buf, int64_t n, int64_t lstart) {
  const auto b0 = al_if((lstart < n), [&]() { return al_at(buf, lstart); }, [&]() { return int64_t{-1}; });
  if ((b0 >= int64_t{48}) && (b0 <= int64_t{57}) && (al_fx_add(lstart, int64_t{2}) < n)) {
    const auto b1 = al_at(buf, al_fx_add(lstart, int64_t{1}));
    if ((b1 == int64_t{13}) && (al_at(buf, al_fx_add(lstart, int64_t{2})) == int64_t{10})) {
      return decode_bulk_slice(buf, n, al_fx_add(lstart, int64_t{3}), al_fx_sub(b0, int64_t{48}));
    } else if ((b1 >= int64_t{48}) &&
      (b1 <= int64_t{57}) &&
      (al_fx_add(lstart, int64_t{3}) < n) &&
      (al_at(buf, al_fx_add(lstart, int64_t{2})) == int64_t{13}) &&
      (al_at(buf, al_fx_add(lstart, int64_t{3})) == int64_t{10})) {
      return decode_bulk_slice(
        buf,
        n,
        al_fx_add(lstart, int64_t{4}),
        al_fx_add(al_fx_mul(al_fx_sub(b0, int64_t{48}), int64_t{10}), al_fx_sub(b1, int64_t{48}))
      );
    } else {
      return decode_bulk_slow(buf, n, lstart);
    }
  } else {
    return decode_bulk_slow(buf, n, lstart);
  }
}

/// Decode one leaf (non-aggregate) RESP3/RESP2 frame whose header line spans buf[lstart..cr).
// local
[[nodiscard]] Result<std::pair<RespVal, int64_t>, std::string> decode_leaf_frame(int64_t prefix, std::string buf, int64_t n, int64_t lstart, int64_t cr, int64_t next) {
  if (prefix == int64_t{43}) {
    return ok(al_cons(RespSimple{al_sub(buf, lstart, cr)}, next));
  } else if (prefix == int64_t{58}) {
    return let_ok((v(parse_strict_int_range(buf, lstart, cr)))(), ok(al_cons(RespInt{v}, next)));
  } else if (prefix == int64_t{45}) {
    return ok(al_cons(RespError{al_sub(buf, lstart, cr)}, next));
  } else if (prefix == int64_t{95}) {
    if (cr == lstart) {
      return ok(al_cons(RespNull{}, next));
    } else {
      return err("protocol: non-empty RESP3 null frame");
    }
  } else if (prefix == int64_t{35}) {
    if (al_fx_sub(cr, lstart) == int64_t{1}) {
      const auto bc = al_at(buf, lstart);
      if (bc == int64_t{116}) {
        return ok(al_cons(RespBool{true}, next));
      } else if (bc == int64_t{102}) {
        return ok(al_cons(RespBool{false}, next));
      } else {
        return err("protocol: invalid RESP3 boolean (expected t or f)");
      }
    } else {
      return err("protocol: invalid RESP3 boolean (expected t or f)");
    }
  } else if (prefix == int64_t{44}) {
    return let_ok(
      (d(parse_resp_double(al_sub(buf, lstart, cr))))(),
      ok(al_cons(RespDouble{d}, next))
    );
  } else if (prefix == int64_t{40}) {
    const auto line = al_sub(buf, lstart, cr);
    if (valid_bignum_p(line)) {
      return ok(al_cons(RespBigNum{line}, next));
    } else {
      return err("protocol: invalid RESP3 bignum");
    }
  } else if (prefix == int64_t{33}) {
    return let_ok(
      (blen(parse_resp_len_range(buf, lstart, cr, false)))(p(decode_bulk_payload(buf, n, next, blen))),
      ok(al_cons(RespBlobError{al_head(p)}, al_tail(p)))
    );
  } else if (prefix == int64_t{61}) {
    return let_ok(
      (blen(parse_resp_len_range(buf, lstart, cr, false)))(),
      [&]() -> AlVal {
        if (blen < int64_t{4}) {
          return err("protocol: RESP3 verbatim length < 4");
        } else {
          return let_ok(
            (p(decode_bulk_payload(buf, n, next, blen)))(),
            [&]() -> AlVal {
              const auto body = al_head(p);
              if (!(al_at_c<3>(body) == int64_t{58})) {
                return err("protocol: RESP3 verbatim missing ':' separator");
              } else {
                return ok(al_cons(RespVerbatim{al_sub(body, int64_t{0}, int64_t{3}), al_sub(body, int64_t{4}, al_len(body))}, al_tail(p)));
              }
            }()
          );
        }
      }()
    );
  } else {
    return err("protocol: unknown RESP prefix byte");
  }
}

/// Strictly self-tail-recursive explicit-stack RESP3/RESP2 decoder (O(1) stack on Wasm32 --wasm-no-tail-call).
// local
[[nodiscard]] Result<std::pair<RespVal, int64_t>, std::string> decode_resp_loop(std::string buf, int64_t n, int64_t pos, int64_t depth, std::vector<RespDecFrame> frames) {
  if (depth > int64_t{64}) {
    return err("limit: RESP nesting depth exceeds 64");
  } else if (pos >= n) {
    return err("incomplete: empty buffer");
  } else {
    const auto prefix = al_at(buf, pos);
    const auto lstart = al_fx_add(pos, int64_t{1});
    if (prefix == int64_t{36}) {
      return let_ok(
        (p(decode_bulk_fast(buf, n, lstart)))(),
        [&]() -> AlVal {
          const auto [done, v, fs, d1] = deliver_resp_frames(al_head(p), frames, depth);
          if (al_truthy(done)) {
            return ok(al_cons(v, al_tail(p)));
          } else {
            return decode_resp_loop(buf, n, al_tail(p), d1, fs);
          }
        }()
      );
    } else {
      return with_crlf(
        cr,
        buf,
        n,
        lstart,
        [&]() -> AlVal {
          const auto next = al_fx_add(cr, int64_t{2});
          if ((prefix == int64_t{42}) || (prefix == int64_t{126}) || (prefix == int64_t{62})) {
            return let_ok(
              (cnt(parse_resp_len_range(buf, lstart, cr, (prefix == int64_t{42}))))(),
              [&]() -> AlVal {
                if ((prefix == int64_t{42}) && (cnt == int64_t{-1})) {
                  const auto [done, v, fs, d1] = deliver_resp_frames(RespNull{}, frames, depth);
                  if (al_truthy(done)) {
                    return ok(al_cons(v, next));
                  } else {
                    return decode_resp_loop(buf, n, next, d1, fs);
                  }
                } else if ((cnt < int64_t{0}) || (cnt > int64_t{65536})) {
                  return err(
                    [&]() -> AlVal {
                      if (prefix == int64_t{42}) {
                        return "limit: RESP array length out of bounds";
                      } else if (prefix == int64_t{126}) {
                        return "limit: RESP3 set length out of bounds";
                      } else {
                        return "limit: RESP3 push length out of bounds";
                      }
                    }()
                  );
                } else if (cnt == int64_t{0}) {
                  const auto empty_v = [&]() -> AlVal {
                    if (prefix == int64_t{42}) {
                      return RespArray{{}};
                    } else if (prefix == int64_t{126}) {
                      return RespSet{{}};
                    } else {
                      return RespPush{{}};
                    }
                  }();
                  const auto [done, v, fs, d1] = deliver_resp_frames(empty_v, frames, depth);
                  if (al_truthy(done)) {
                    return ok(al_cons(v, next));
                  } else {
                    return decode_resp_loop(buf, n, next, d1, fs);
                  }
                } else {
                  const auto kind = [&]() -> AlVal {
                    if (prefix == int64_t{42}) {
                      return int64_t{0};
                    } else if (prefix == int64_t{126}) {
                      return int64_t{1};
                    } else {
                      return int64_t{2};
                    }
                  }();
                  return decode_resp_loop(
                    buf,
                    n,
                    next,
                    al_fx_add(depth, int64_t{1}),
                    al_cons(DecSeq{kind, cnt, {}}, frames)
                  );
                }
              }()
            );
          } else if (prefix == int64_t{37}) {
            return let_ok(
              (cnt(parse_resp_len_range(buf, lstart, cr, false)))(),
              [&]() -> AlVal {
                if ((cnt < int64_t{0}) || (cnt > int64_t{65536})) {
                  return err("limit: RESP3 map length out of bounds");
                } else if (cnt == int64_t{0}) {
                  const auto [done, v, fs, d1] = deliver_resp_frames(RespMap{{}}, frames, depth);
                  if (al_truthy(done)) {
                    return ok(al_cons(v, next));
                  } else {
                    return decode_resp_loop(buf, n, next, d1, fs);
                  }
                } else {
                  return decode_resp_loop(
                    buf,
                    n,
                    next,
                    al_fx_add(depth, int64_t{1}),
                    al_cons(DecMap{cnt, std::nullopt, {}}, frames)
                  );
                }
              }()
            );
          } else if (prefix == int64_t{124}) {
            return let_ok(
              (cnt(parse_resp_len_range(buf, lstart, cr, false)))(),
              [&]() -> AlVal {
                if ((cnt < int64_t{0}) || (cnt > int64_t{65536})) {
                  return err("limit: RESP3 attribute length out of bounds");
                } else {
                  return decode_resp_loop(
                    buf,
                    n,
                    next,
                    al_fx_add(depth, int64_t{1}),
                    al_cons(DecAttr{al_shl(cnt, int64_t{1})}, frames)
                  );
                }
              }()
            );
          } else {
            return let_ok(
              (p(decode_leaf_frame(prefix, buf, n, lstart, cr, next)))(),
              [&]() -> AlVal {
                const auto [done, v, fs, d1] = deliver_resp_frames(al_head(p), frames, depth);
                if (al_truthy(done)) {
                  return ok(al_cons(v, al_tail(p)));
                } else {
                  return decode_resp_loop(buf, n, al_tail(p), d1, fs);
                }
              }()
            );
          }
        }()
      );
    }
  }
}

/// Decode one RESP3/RESP2 frame at pos with explicit nesting depth guard in O(1) call stack.
// local
[[nodiscard]] Result<std::pair<RespVal, int64_t>, std::string> decode_resp_depth(std::string buf, int64_t n, int64_t pos, int64_t depth) {
  return decode_resp_loop(buf, n, pos, depth, {});
}

/// Decode one RESP3/RESP2 frame starting at pos, returning (Ok (cons RespVal next-pos)).
[[nodiscard]] Result<std::pair<RespVal, int64_t>, std::string> resp_decode_at(std::string buf, int64_t pos) {
  if (pos < int64_t{0}) {
    return err("protocol: negative decode offset");
  } else {
    return decode_resp_depth(buf, al_len(buf), pos, int64_t{0});
  }
}

/// Decode a single RESP3/RESP2 frame from buf starting at offset 0.
[[nodiscard]] Result<RespVal, std::string> resp_decode(std::string buf) {
  return let_ok((p(resp_decode_at(buf, int64_t{0})))(), ok(al_head(p)));
}

/// Return t iff err starts with "incomplete:" (meaning more TCP bytes are required).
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

/// Write all bytes of data to fd before deadline, returning t on full write.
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

/// Join a newest-first chunk list into one buffer with a single copy.
// local
[[nodiscard]] std::string join_chunks(std::vector<std::string> chunks) {
  if (al_list_empty(al_tail(chunks))) {
    return al_head(chunks);
  } else {
    return al_bytes_concat(al_reverse(chunks));
  }
}

/// Construct a terminal RespScan signaling resp-fill to join once and run resp-decode-at.
// local
[[nodiscard]] RespScan resp_scan_done() {
  return make_respscan(int64_t{1}, int64_t{0}, int64_t{0}, nullptr, int64_t{0}, nullptr);
}

/// Advance RespScan over one complete CRLF-terminated header line s[lo..hi).
// local
[[nodiscard]] RespScan resp_scan_line_range(std::string s, int64_t lo, int64_t hi, int64_t rem) {
  if (lo >= hi) {
    return resp_scan_done();
  } else {
    const auto prefix = al_at(s, lo);
    const auto lstart = al_fx_add(lo, int64_t{1});
    if ((prefix == int64_t{36}) || (prefix == int64_t{33}) || (prefix == int64_t{61})) {
      (void)(parse_resp_len_range(s, lstart, hi, (prefix == int64_t{36})));
      if (false) {
        return resp_scan_done();
      }
      if (false) {
        if ((prefix == int64_t{36}) && (blen == int64_t{-1})) {
          const auto rem1 = al_fx_sub(rem, int64_t{1});
          if (rem1 <= int64_t{0}) {
            return resp_scan_done();
          } else {
            return make_respscan(int64_t{0}, rem1, int64_t{0}, nullptr, int64_t{0}, nullptr);
          }
        } else if ((blen < int64_t{0}) || (blen > int64_t{16777216})) {
          return resp_scan_done();
        } else {
          return make_respscan(
            int64_t{0},
            rem,
            al_fx_add(blen, int64_t{2}),
            nullptr,
            int64_t{0},
            nullptr
          );
        }
      }
      return {};
    } else if ((prefix == int64_t{42}) || (prefix == int64_t{126}) || (prefix == int64_t{62})) {
      (void)(parse_resp_len_range(s, lstart, hi, (prefix == int64_t{42})));
      if (false) {
        return resp_scan_done();
      }
      if (false) {
        if ((prefix == int64_t{42}) && (cnt == int64_t{-1})) {
          const auto rem1 = al_fx_sub(rem, int64_t{1});
          if (rem1 <= int64_t{0}) {
            return resp_scan_done();
          } else {
            return make_respscan(int64_t{0}, rem1, int64_t{0}, nullptr, int64_t{0}, nullptr);
          }
        } else if ((cnt < int64_t{0}) || (cnt > int64_t{65536})) {
          return resp_scan_done();
        } else {
          const auto rem1 = al_fx_add(al_fx_sub(rem, int64_t{1}), cnt);
          if ((rem1 <= int64_t{0}) || (rem1 > int64_t{16842768})) {
            return resp_scan_done();
          } else {
            return make_respscan(int64_t{0}, rem1, int64_t{0}, nullptr, int64_t{0}, nullptr);
          }
        }
      }
      return {};
    } else if ((prefix == int64_t{37}) || (prefix == int64_t{124})) {
      (void)(parse_resp_len_range(s, lstart, hi, false));
      if (false) {
        return resp_scan_done();
      }
      if (false) {
        if ((cnt < int64_t{0}) || (cnt > int64_t{65536})) {
          return resp_scan_done();
        } else {
          const auto rem1 = al_fx_add(al_if((prefix == int64_t{37}), [&]() { return al_fx_sub(rem, int64_t{1}); }, [&]() { return rem; }), al_shl(cnt, int64_t{1}));
          if ((rem1 <= int64_t{0}) || (rem1 > int64_t{16842768})) {
            return resp_scan_done();
          } else {
            return make_respscan(int64_t{0}, rem1, int64_t{0}, nullptr, int64_t{0}, nullptr);
          }
        }
      }
      return {};
    } else if ((prefix == int64_t{43}) ||
      (prefix == int64_t{45}) ||
      (prefix == int64_t{58}) ||
      (prefix == int64_t{95}) ||
      (prefix == int64_t{35}) ||
      (prefix == int64_t{44}) ||
      (prefix == int64_t{40})) {
      const auto rem1 = al_fx_sub(rem, int64_t{1});
      if (rem1 <= int64_t{0}) {
        return resp_scan_done();
      } else {
        return make_respscan(int64_t{0}, rem1, int64_t{0}, nullptr, int64_t{0}, nullptr);
      }
    } else {
      return resp_scan_done();
    }
  }
}

/// Incrementally scan newly arrived chunk[pos..n) in O(|chunk|), skipping bulk payloads in O(1).
// local
[[nodiscard]] RespScan resp_scan_chunk(RespScan sc, std::string chunk, int64_t pos, int64_t n) {
  if ((!(sc.status == int64_t{0})) || (pos >= n)) {
    return sc;
  } else if (sc.skip > int64_t{0}) {
    const auto avail = al_fx_sub(n, pos);
    const auto sk = sc.skip;
    if (avail < sk) {
      return respscan_with_skip(sc, al_fx_sub(sk, avail));
    } else {
      const auto rem1 = al_fx_sub(sc.rem, int64_t{1});
      if (rem1 <= int64_t{0}) {
        return resp_scan_done();
      } else {
        return resp_scan_chunk(
          make_respscan(int64_t{0}, rem1, int64_t{0}, nullptr, int64_t{0}, nullptr),
          chunk,
          al_fx_add(pos, sk),
          n
        );
      }
    }
  } else if (al_truthy(sc.prev_cr) && (al_at(chunk, pos) == int64_t{10})) {
    const auto raw = join_chunks(sc.line_chunks);
    const auto rlen = al_len(raw);
    const auto sc1 = resp_scan_line_range(
      raw,
      int64_t{0},
      al_if((rlen > int64_t{0}), [&]() { return al_fx_sub(rlen, int64_t{1}); }, [&]() { return int64_t{0}; }),
      sc.rem
    );
    return resp_scan_chunk(sc1, chunk, al_fx_add(pos, int64_t{1}), n);
  } else {
    const auto lf = al_bytes_find_byte(chunk, pos, int64_t{10});
    const auto lcs = sc.line_chunks;
    const auto llen = sc.line_len;
    if (lf < int64_t{0}) {
      const auto nl = al_fx_add(llen, al_fx_sub(n, pos));
      if (nl > int64_t{65538}) {
        return resp_scan_done();
      } else {
        const auto seg = al_if((pos == int64_t{0}), [&]() { return chunk; }, [&]() { return al_sub(chunk, pos, n); });
        return make_respscan(
          int64_t{0},
          sc.rem,
          int64_t{0},
          al_cons(seg, lcs),
          nl,
          (al_at(chunk, al_fx_sub(n, int64_t{1})) == int64_t{13})
        );
      }
    } else if ((lf > pos) && (al_at(chunk, al_fx_sub(lf, int64_t{1})) == int64_t{13})) {
      const auto sc1 = [&]() -> AlVal {
        if (al_is_null(lcs)) {
          return resp_scan_line_range(chunk, pos, al_fx_sub(lf, int64_t{1}), sc.rem);
        } else {
          const auto line = join_chunks(al_cons(al_sub(chunk, pos, al_fx_sub(lf, int64_t{1})), lcs));
          return resp_scan_line_range(line, int64_t{0}, al_len(line), sc.rem);
        }
      }();
      return resp_scan_chunk(sc1, chunk, al_fx_add(lf, int64_t{1}), n);
    } else {
      const auto nl = al_fx_add(llen, al_fx_sub(al_fx_add(lf, int64_t{1}), pos));
      if (nl > int64_t{65538}) {
        return resp_scan_done();
      } else {
        return resp_scan_chunk(
          make_respscan(
            int64_t{0},
            sc.rem,
            int64_t{0},
            al_cons(al_sub(chunk, pos, al_fx_add(lf, int64_t{1})), lcs),
            nl,
            nullptr
          ),
          chunk,
          al_fx_add(lf, int64_t{1}),
          n
        );
      }
    }
  }
}

/// Read one socket chunk into chunks before deadline, advancing RespScan and continuing resp-fill.
// local
// effects: !io
[[nodiscard]] Result<std::pair<RespVal, std::pair<std::string, int64_t>>, std::string> resp_fill_read(int64_t fd, std::vector<std::string> chunks, int64_t total, RespScan sc, int64_t deadline, bool blocking) {
  const auto tmo = al_if(blocking, [&]() { return remaining_ms(deadline); }, [&]() { return int64_t{0}; });
  const auto rem_cap = al_fx_sub(int64_t{16842768}, total);
  const auto sk = sc.skip;
  const auto rem_exact = al_if(((sk > int64_t{0}) && (sc.rem == int64_t{1})), [&]() { return sk; }, [&]() { return rem_cap; });
  const auto want0 = al_if((rem_exact < rem_cap), [&]() { return rem_exact; }, [&]() { return rem_cap; });
  const auto want = [&]() -> AlVal {
    if (want0 > int64_t{65536}) {
      return int64_t{65536};
    } else if (want0 < int64_t{1}) {
      return int64_t{1};
    } else {
      return want0;
    }
  }();
  if (blocking && (tmo <= int64_t{0})) {
    return err("io: Redis request deadline exceeded");
  } else {
    const auto chunk = net::acr_tcp_read_opt(fd, want, tmo);
    if (al_is_null(chunk)) {
      if (blocking) {
        return err("io: TCP read timeout or error");
      } else {
        return resp_fill_read(fd, chunks, total, sc, deadline, true);
      }
    } else if (al_len(chunk) == int64_t{0}) {
      const auto joined = join_chunks(chunks);
      (void)(resp_decode_at(joined, int64_t{0}));
      if (false) {
        return ok(al_cons(al_head(p), al_cons(joined, al_tail(p))));
      }
      if (false) {
        if (err_incomplete_p(e)) {
          return err("io: unexpected EOF from Redis server");
        } else {
          return err(e);
        }
      }
      return {};
    } else {
      const auto cn = al_len(chunk);
      const auto sc1 = resp_scan_chunk(sc, chunk, int64_t{0}, cn);
      return resp_fill(fd, al_cons(chunk, chunks), al_fx_add(total, cn), sc1, deadline, false);
    }
  }
}

/// Self-tail-recursive RESP read/decode loop: accumulates trickled chunks without intermediate copies
/// or re-parses, joining and invoking resp-decode-at once when RespScan marks the frame complete (O(N)).
/// On an incomplete decode after a scanner stop, forces a blocking socket read via resp-fill-read so
/// the loop can never spin without I/O progress or bypass deadline.
// local
// effects: !io
[[nodiscard]] Result<std::pair<RespVal, std::pair<std::string, int64_t>>, std::string> resp_fill(int64_t fd, std::vector<std::string> chunks, int64_t total, RespScan sc, int64_t deadline, bool blocking) {
  if ((!(sc.status == int64_t{0})) || (total >= int64_t{16842768})) {
    const auto joined = join_chunks(chunks);
    (void)(resp_decode_at(joined, int64_t{0}));
    if (false) {
      return ok(al_cons(al_head(p), al_cons(joined, al_tail(p))));
    }
    if (false) {
      if (err_incomplete_p(e)) {
        if (total >= int64_t{16842768}) {
          return err("limit: RESP frame buffer exceeded 16 MiB");
        } else {
          const auto sc2 = resp_scan_chunk(
            make_respscan(int64_t{0}, int64_t{1}, int64_t{0}, nullptr, int64_t{0}, nullptr),
            joined,
            int64_t{0},
            total
          );
          return resp_fill_read(fd, std::vector<std::string>{joined}, total, sc2, deadline, true);
        }
      } else {
        return err(e);
      }
    }
    return {};
  } else {
    return resp_fill_read(fd, chunks, total, sc, deadline, blocking);
  }
}

/// Read one complete RESP frame at cursor cur (buffer . offset). Frames already buffered decode in
/// place without copying; otherwise the unread tail is compacted once and more bytes are read.
// local
// effects: !io
[[nodiscard]] Result<std::pair<RespVal, std::pair<std::string, int64_t>>, std::string> read_one_resp(int64_t fd, std::pair<std::string, int64_t> cur, int64_t deadline) {
  const auto buf = al_head(cur);
  const auto pos = al_tail(cur);
  (void)(resp_decode_at(buf, pos));
  if (false) {
    return ok(al_cons(al_head(p), al_cons(buf, al_tail(p))));
  }
  if (false) {
    if (err_incomplete_p(e)) {
      const auto rest = al_if((pos == int64_t{0}), [&]() { return buf; }, [&]() { return al_sub(buf, pos, al_len(buf)); });
      const auto rlen = al_len(rest);
      const auto sc0 = resp_scan_chunk(
        make_respscan(int64_t{0}, int64_t{1}, int64_t{0}, nullptr, int64_t{0}, nullptr),
        rest,
        int64_t{0},
        rlen
      );
      return resp_fill(
        fd,
        al_if((rlen == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(rest); }),
        rlen,
        sc0,
        deadline,
        true
      );
    } else {
      return err(e);
    }
  }
  return {};
}

/// Read the reply to one command, skipping (at most RESP-MAX-PUSH-SKIP) out-of-band RESP3 Push frames
/// so unsolicited pushes never shift command/reply correlation.
// local
// effects: !io
[[nodiscard]] Result<std::pair<RespVal, std::pair<std::string, int64_t>>, std::string> read_reply(int64_t fd, std::pair<std::string, int64_t> cur, int64_t deadline, int64_t skipped) {
  const auto xar_m = read_one_resp(fd, cur, deadline);
  if (false) {
    return err(e);
  }
  if (false) {
    const auto xar_m_2 = al_head(p);
    if (const auto* xar_v = al_get_if<RespPush>(xar_m_2)) {
      (void)xar_v;
      if (skipped >= int64_t{4096}) {
        return err("limit: too many out-of-band RESP3 push frames");
      } else {
        return read_reply(fd, al_tail(p), deadline, al_fx_add(skipped, int64_t{1}));
      }
    }
    return ok(p);
  }
  return {};
}

/// Read rem consecutive command replies for a pipelined batch, returning the replies and the cursor.
// local
// effects: !io
[[nodiscard]] Result<std::pair<std::vector<RespVal>, std::pair<std::string, int64_t>>, std::string> read_n_resps(int64_t fd, std::pair<std::string, int64_t> cur, int64_t deadline, int64_t rem, std::vector<RespVal> acc) {
  if (rem == int64_t{0}) {
    return ok(al_cons(al_reverse(acc), cur));
  } else {
    (void)(read_reply(fd, cur, deadline, int64_t{0}));
    if (false) {
      return err(e);
    }
    if (false) {
      return read_n_resps(
        fd,
        al_tail(p),
        deadline,
        al_fx_sub(rem, int64_t{1}),
        al_cons(al_head(p), acc)
      );
    }
    return {};
  }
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

/// Reject an empty Redis command locally (Redis does not reply to *0, which would otherwise stall
/// until timeout), without capping argument count or argument size below what Redis accepts.
// local
[[nodiscard]] std::optional<std::string> validate_cmd_args(std::vector<std::string> args) {
  if (al_list_empty(args)) {
    return "protocol: empty Redis command";
  } else {
    return std::nullopt;
  }
}

/// Reject any empty command inside a pipelined batch so reply framing stays aligned with cmds.
// local
[[nodiscard]] std::optional<std::string> validate_pipeline_cmds(std::vector<std::vector<std::string>> cmds) {
  if (al_list_empty(cmds)) {
    return std::nullopt;
  } else if (al_is_null(al_head(cmds))) {
    return "protocol: empty Redis command";
  } else {
    return validate_pipeline_cmds(al_tail(cmds));
  }
}

/// Encode a list of Redis commands into one contiguous pipelined byte buffer in a single pass.
// local
[[nodiscard]] std::string encode_pipeline(std::vector<std::vector<std::string>> cmds, std::vector<std::string> acc) {
  if (al_list_empty(cmds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto args = al_head(cmds);
    return encode_pipeline(
      al_tail(cmds),
      push_cmd_args(args, al_cons("\r\n", al_cons(int_str(al_len(args)), al_cons("*", acc))))
    );
  }
}

/// Tail-recursive Wave-T9A connection actor owning the TCP socket fd and leftover read buffer.
/// Each request runs against one monotonic deadline of timeout-ms covering its write and all reads.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym redis_conn_loop(int64_t fd, std::string buf, int64_t timeout_ms, bool closed) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<RConnCmd>(xar_msg)) {
    const auto reply = xar_v->reply;
    const auto ref_2 = xar_v->ref;
    const auto args = xar_v->args;
    const auto verr = validate_cmd_args(args);
    if (closed) {
      (void)(al_send(reply, RConnValReply{ref_2, err("io: connection closed")}));
      return redis_conn_loop(fd, buf, timeout_ms, true);
    } else if (!al_is_null(verr)) {
      (void)(al_send(reply, RConnValReply{ref_2, err(verr)}));
      return redis_conn_loop(fd, buf, timeout_ms, false);
    } else {
      const auto wire = resp_encode_cmd(args);
      const auto deadline = deadline_after(timeout_ms);
      if (!(tcp_write_all(fd, wire, deadline))) {
        (void)(net::acr_tcp_close(fd));
        (void)(al_send(reply, RConnValReply{ref_2, err("io: TCP write failed")}));
        return redis_conn_loop(fd, "", timeout_ms, true);
      } else {
        (void)(read_reply(fd, std::pair<std::string, int64_t>{buf, int64_t{0}}, deadline, int64_t{0}));
        if (false) {
          (void)(al_send(reply, RConnValReply{ref_2, ok(al_head(p))}));
          return redis_conn_loop(fd, cur_rest(al_tail(p)), timeout_ms, false);
        }
        if (false) {
          (void)(net::acr_tcp_close(fd));
          (void)(al_send(reply, RConnValReply{ref_2, err(e)}));
          return redis_conn_loop(fd, "", timeout_ms, true);
        }
        return {};
      }
    }
  }
  if (const auto* xar_v = al_get_if<RConnPipeline>(xar_msg)) {
    const auto reply = xar_v->reply;
    const auto ref_2 = xar_v->ref;
    const auto cmds = xar_v->cmds;
    const auto verr = al_if(al_is_null(cmds), [&]() { return nullptr; }, [&]() { return validate_pipeline_cmds(cmds); });
    if (closed) {
      (void)(al_send(reply, RConnPipeReply{ref_2, err("io: connection closed")}));
      return redis_conn_loop(fd, buf, timeout_ms, true);
    } else if (al_is_null(cmds)) {
      (void)(al_send(reply, RConnPipeReply{ref_2, ok(nullptr)}));
      return redis_conn_loop(fd, buf, timeout_ms, false);
    } else if (!al_is_null(verr)) {
      (void)(al_send(reply, RConnPipeReply{ref_2, err(verr)}));
      return redis_conn_loop(fd, buf, timeout_ms, false);
    } else {
      const auto wire = encode_pipeline(cmds, {});
      const auto deadline = deadline_after(timeout_ms);
      if (!(tcp_write_all(fd, wire, deadline))) {
        (void)(net::acr_tcp_close(fd));
        (void)(al_send(reply, RConnPipeReply{ref_2, err("io: TCP pipeline write failed")}));
        return redis_conn_loop(fd, "", timeout_ms, true);
      } else {
        (void)(read_n_resps(
          fd,
          std::pair<std::string, int64_t>{buf, int64_t{0}},
          deadline,
          al_len(cmds),
          {}
        ));
        if (false) {
          (void)(al_send(reply, RConnPipeReply{ref_2, ok(al_head(p))}));
          return redis_conn_loop(fd, cur_rest(al_tail(p)), timeout_ms, false);
        }
        if (false) {
          (void)(net::acr_tcp_close(fd));
          (void)(al_send(reply, RConnPipeReply{ref_2, err(e)}));
          return redis_conn_loop(fd, "", timeout_ms, true);
        }
        return {};
      }
    }
  }
  if (const auto* xar_v = al_get_if<RConnClose>(xar_msg)) {
    const auto reply = xar_v->reply;
    const auto ref_2 = xar_v->ref;
    if (!closed) {
      (void)(net::acr_tcp_close(fd));
    }
    (void)(al_send(reply, RConnCloseReply{ref_2, true}));
    return al_sym("closed");
  }
  if (const auto* xar_v = al_get_if<RConnShutdown>(xar_msg)) {
    (void)xar_v;
    if (!closed) {
      (void)(net::acr_tcp_close(fd));
    }
    return al_sym("closed");
  }
  return {};
}

/// Open a non-blocking ACR TCP connection to a Redis server at host:port and spawn its actor.
/// timeout-ms (1..REDIS-MAX-TIMEOUT-MS) bounds the connect and every later request end to end.
// effects: (!io !actors)
[[nodiscard]] Result<RedisConn, std::string> redis_connect(std::string host, int64_t port, int64_t timeout_ms) {
  if ((timeout_ms < int64_t{1}) || (timeout_ms > int64_t{3600000})) {
    return err("io: Redis timeout-ms must be in 1..3600000");
  } else {
    const auto fd = net::acr_tcp_connect_opt(host, port, timeout_ms);
    if (al_is_null(fd)) {
      return err("io: failed to connect to Redis server");
    } else {
      const auto actor = al_spawn([=]() -> AlVal {
        return redis_conn_loop(fd, "", timeout_ms, false);
      }, nullptr);
      return ok(make_redisconn(actor, timeout_ms));
    }
  }
}

/// Caller-side reply wait: the actor's own request deadline plus queueing and scheduling slack.
// local
[[nodiscard]] int64_t reply_wait_ms(RedisConn conn) {
  return al_fx_add(al_fx_mul(int64_t{2}, conn.timeout_ms), int64_t{1000});
}

/// Discard stale connection replies left by earlier timed-out requests of this (synchronous) caller.
// local
// effects: !actors
[[nodiscard]] bool drain_conn_replies() {
  const auto got = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<RConnValReply>(xar_m)) {
        (void)xar_v;
        return true;
      }
      if (const auto* xar_v = al_get_if<RConnPipeReply>(xar_m)) {
        (void)xar_v;
        return true;
      }
      if (const auto* xar_v = al_get_if<RConnCloseReply>(xar_m)) {
        (void)xar_v;
        return true;
      }
      return nullptr;
    }
  }();
  if (al_truthy(got)) {
    return drain_conn_replies();
  } else {
    return true;
  }
}

/// Await RConnValReply matching ref from actor up to rem ms, probing actor liveness on exponential slices.
// local
// effects: !actors
[[nodiscard]] Result<RespVal, std::string> await_rconn_val(AlPid<RedisConnMsg> actor, int64_t ref, int64_t slice, int64_t rem, Result<RespVal, std::string> dead_val, Result<RespVal, std::string> timeout_val) {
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
      if (const auto* xar_v = al_get_if<RConnValReply>(xar_m)) {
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
    return await_rconn_val(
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
      if (const auto* xar_v = al_get_if<RConnValReply>(xar_m)) {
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

/// Await RConnPipeReply matching ref from actor up to rem ms, probing actor liveness on exponential slices.
// local
// effects: !actors
[[nodiscard]] Result<std::vector<RespVal>, std::string> await_rconn_pipe(AlPid<RedisConnMsg> actor, int64_t ref, int64_t slice, int64_t rem, Result<std::vector<RespVal>, std::string> dead_val, Result<std::vector<RespVal>, std::string> timeout_val) {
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
      if (const auto* xar_v = al_get_if<RConnPipeReply>(xar_m)) {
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
    return await_rconn_pipe(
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
      if (const auto* xar_v = al_get_if<RConnPipeReply>(xar_m)) {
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

/// Emit a synchronous Redis connection-actor RPC: fast-fail if dead, drain stale replies, send req,
/// and await matching ref via sliced liveness probing (zero leaked monitors).
// macro
[[nodiscard]] AlVal conn_rpc(auto conn, auto req_ctor, auto req_args, auto await_fn, auto dead_val, auto timeout_val) {
  return al_list(
    al_sym("let"),
    al_list(al_list(al_sym("actor"), al_list(al_sym("redisconn-actor"), conn))),
    al_list(
      al_sym("if"),
      sexp(al_sym("not"), sexp(al_sym("__acr_rt_pid_alive"), al_sym("actor"))),
      dead_val,
      al_list(
        al_sym("progn"),
        al_list(al_sym("drain-conn-replies")),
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

/// Run a Redis command and match its RespVal against clauses, mapping RespError/RespBlobError/unexpected to Err.
// macro
[[nodiscard]] AlVal redis_cmd_match(auto conn, auto cmd_expr, auto cmd_name, const std::vector<AlVal>& clauses) {
  return al_list(
    al_sym("let-ok"),
    al_list(al_list(al_sym("__v"), al_list(al_sym("redis-cmd"), conn, cmd_expr))),
    al_cons(al_sym("match"), al_cons(al_sym("__v"), al_append(clauses, al_list(
      al_list(
        al_list(al_sym("resperror"), al_sym("__msg")),
        al_list(al_sym("err"), al_sym("__msg"))
      ),
      al_list(
        al_list(al_sym("respbloberror"), al_sym("__msg")),
        al_list(al_sym("err"), al_sym("__msg"))
      ),
      al_list(
        al_sym("_"),
        al_list(al_sym("err"), al_cat("protocol: unexpected RESP type for ", cmd_name))
      )
    ))))
  );
}

/// Execute a raw Redis command (list of argument strings) and return the decoded RespVal.
// effects: (!io !actors)
[[nodiscard]] Result<RespVal, std::string> redis_cmd(RedisConn conn, std::vector<std::string> args) {
  return conn_rpc(
    conn,
    rconncmd,
    args(),
    await_rconn_val,
    err("io: connection closed"),
    err("io: redis-cmd actor reply timeout")
  );
}

/// Execute GET key, returning (Ok nil) on RESP null, (Ok val) on string, or (Err msg).
// effects: (!io !actors)
[[nodiscard]] Result<std::optional<std::string>, std::string> redis_get(RedisConn conn, std::string key) {
  return redis_cmd_match(
    conn,
    al_list("GET", key),
    "GET",
    RespNull{}(ok(nullptr)),
    RespBulk{s}(ok(s)),
    RespSimple{s}(ok(s))
  );
}

/// Execute SET key val, returning (Ok t) on success or (Err msg) on error.
// effects: (!io !actors)
[[nodiscard]] Result<bool, std::string> redis_set(RedisConn conn, std::string key, std::string val) {
  return redis_cmd_match(
    conn,
    al_list("SET", key, val),
    "SET",
    RespSimple{s}(al_if(al_equal(s, "OK"), [&]() { return ok(true); }, [&]() { return err(s); })),
    RespBulk{s}(al_if(al_equal(s, "OK"), [&]() { return ok(true); }, [&]() { return err(s); }))
  );
}

/// Execute DEL key, returning the integer count of removed keys.
// effects: (!io !actors)
[[nodiscard]] Result<int64_t, std::string> redis_del(RedisConn conn, std::string key) {
  return redis_cmd_match(conn, al_list("DEL", key), "DEL", RespInt{n}(ok(n)));
}

/// Execute INCR key, returning the incremented integer value.
// effects: (!io !actors)
[[nodiscard]] Result<int64_t, std::string> redis_incr(RedisConn conn, std::string key) {
  return redis_cmd_match(conn, al_list("INCR", key), "INCR", RespInt{n}(ok(n)));
}

/// Send a batch of Redis commands in a single TCP write and return all RespVal replies in order.
// effects: (!io !actors)
[[nodiscard]] Result<std::vector<RespVal>, std::string> redis_pipeline(RedisConn conn, std::vector<std::vector<std::string>> cmds) {
  return conn_rpc(
    conn,
    rconnpipeline,
    cmds(),
    await_rconn_pipe,
    err("io: connection closed"),
    err("io: redis-pipeline actor reply timeout")
  );
}

/// Close the underlying Redis TCP connection, stop its connection actor, and consume its DOWN so
/// subsequent operations observe the closed actor immediately with zero stale mail.
// effects: (!io !actors)
[[nodiscard]] bool redis_close(RedisConn conn) {
  const auto actor = conn.actor;
  if (!_x_acr_rt_pid_alive(actor)) {
    return false;
  } else {
    (void)(drain_conn_replies());
    const auto ref_2 = fresh_ref();
    const auto wait = reply_wait_ms(conn);
    (void)(al_monitor(actor));
    (void)(al_send(actor, RConnClose{al_self(), ref_2}));
    const auto xar_msg = al_recv_timeout(wait); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<RConnCloseReply>(xar_m)) {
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

/// Ask a connection actor to close its socket and exit without waiting (never blocks the pool loop).
// local
// effects: !actors
[[nodiscard]] bool shutdown_conn(RedisConn c) {
  (void)(al_send(c.actor, RConnShutdown{}));
  return true;
}

/// Shut down every RedisConn in a list without waiting.
// local
// effects: !actors
[[nodiscard]] bool shutdown_conn_list(std::vector<RedisConn> xs) {
  if (al_list_empty(xs)) {
    return true;
  } else {
    (void)(shutdown_conn(al_head(xs)));
    return shutdown_conn_list(al_tail(xs));
  }
}

/// Open count Redis connections upfront for a pool, shutting down partial connections on failure.
// local
// effects: (!io !actors)
[[nodiscard]] Result<std::vector<RedisConn>, std::string> open_pool_conns(std::string host, int64_t port, int64_t timeout_ms, int64_t rem, std::vector<RedisConn> acc) {
  if (rem <= int64_t{0}) {
    return ok(al_reverse(acc));
  } else {
    (void)(redis_connect(host, port, timeout_ms));
    if (false) {
      return open_pool_conns(host, port, timeout_ms, al_fx_sub(rem, int64_t{1}), al_cons(c, acc));
    }
    if (false) {
      (void)(shutdown_conn_list(acc));
      return err(e);
    }
    return {};
  }
}

/// Return t iff connections a and b share the same connection actor.
// local
[[nodiscard]] bool same_conn_p(RedisConn a, RedisConn b) {
  return al_equal(a.actor, b.actor);
}

/// Return t iff pid p appears in xs.
// local
[[nodiscard]] bool pid_member_p(std::vector<AlPid<RedisPoolReply>> xs, AlPid<RedisPoolReply> p) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_equal(al_head(xs), p)) {
    return true;
  } else {
    return pid_member_p(al_tail(xs), p);
  }
}

/// Remove every occurrence of pid p from xs.
// local
[[nodiscard]] std::vector<AlPid<RedisPoolReply>> pid_remove(std::vector<AlPid<RedisPoolReply>> xs, AlPid<RedisPoolReply> p, std::vector<AlPid<RedisPoolReply>> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(xs), p)) {
    return pid_remove(al_tail(xs), p, acc);
  } else {
    return pid_remove(al_tail(xs), p, al_cons(al_head(xs), acc));
  }
}

/// Find the lease holding conn, or nil when conn is not currently leased (stale or duplicate return).
// local
[[nodiscard]] std::optional<PoolLease> find_lease_conn(std::vector<PoolLease> ls, RedisConn conn) {
  if (al_list_empty(ls)) {
    return std::nullopt;
  } else if (same_conn_p(al_head(ls).conn, conn)) {
    return al_head(ls);
  } else {
    return find_lease_conn(al_tail(ls), conn);
  }
}

/// Remove the lease holding conn.
// local
[[nodiscard]] std::vector<PoolLease> remove_lease_conn(std::vector<PoolLease> ls, RedisConn conn, std::vector<PoolLease> acc) {
  if (al_list_empty(ls)) {
    return al_reverse(acc);
  } else if (same_conn_p(al_head(ls).conn, conn)) {
    return remove_lease_conn(al_tail(ls), conn, acc);
  } else {
    return remove_lease_conn(al_tail(ls), conn, al_cons(al_head(ls), acc));
  }
}

/// Find the lease granted to holder under checkout ref, or nil.
// local
[[nodiscard]] std::optional<PoolLease> find_lease_ref(std::vector<PoolLease> ls, AlPid<RedisPoolReply> holder, int64_t ref) {
  if (al_list_empty(ls)) {
    return std::nullopt;
  } else if ((al_head(ls).ref == ref) && al_equal(al_head(ls).holder, holder)) {
    return al_head(ls);
  } else {
    return find_lease_ref(al_tail(ls), holder, ref);
  }
}

/// Return t iff a waiter (reply, ref) is queued.
// local
[[nodiscard]] bool waiter_member_p(std::vector<PoolWaiter> ws, AlPid<RedisPoolReply> reply, int64_t ref) {
  if (al_list_empty(ws)) {
    return false;
  } else if ((al_head(ws).ref == ref) && al_equal(al_head(ws).reply, reply)) {
    return true;
  } else {
    return waiter_member_p(al_tail(ws), reply, ref);
  }
}

/// Remove the queued waiter (reply, ref), preserving queue order.
// local
[[nodiscard]] std::vector<PoolWaiter> waiter_remove(std::vector<PoolWaiter> ws, AlPid<RedisPoolReply> reply, int64_t ref, std::vector<PoolWaiter> acc) {
  if (al_list_empty(ws)) {
    return al_reverse(acc);
  } else if ((al_head(ws).ref == ref) && al_equal(al_head(ws).reply, reply)) {
    return waiter_remove(al_tail(ws), reply, ref, acc);
  } else {
    return waiter_remove(al_tail(ws), reply, ref, al_cons(al_head(ws), acc));
  }
}

/// Remove every queued waiter belonging to caller p (used when p exits).
// local
[[nodiscard]] std::vector<PoolWaiter> waiters_without(std::vector<PoolWaiter> ws, AlPid<RedisPoolReply> p, std::vector<PoolWaiter> acc) {
  if (al_list_empty(ws)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(ws).reply, p)) {
    return waiters_without(al_tail(ws), p, acc);
  } else {
    return waiters_without(al_tail(ws), p, al_cons(al_head(ws), acc));
  }
}

/// Split leases into those held by p (shut down, returning the count) and the rest.
// local
// effects: !actors
[[nodiscard]] std::pair<std::vector<PoolLease>, int64_t> reap_holder(std::vector<PoolLease> ls, AlPid<RedisPoolReply> p, std::vector<PoolLease> keep, int64_t n) {
  if (al_list_empty(ls)) {
    return std::pair<std::vector<PoolLease>, int64_t>{al_reverse(keep), n};
  } else if (al_equal(al_head(ls).holder, p)) {
    (void)(shutdown_conn(al_head(ls).conn));
    return reap_holder(al_tail(ls), p, keep, al_fx_add(n, int64_t{1}));
  } else {
    return reap_holder(al_tail(ls), p, al_cons(al_head(ls), keep), n);
  }
}

/// Notify all queued checkout waiters (oldest first) of failure why.
// local
// effects: !actors
[[nodiscard]] bool fail_waiters(std::vector<PoolWaiter> ws, std::string why) {
  if (al_list_empty(ws)) {
    return true;
  } else {
    const auto w = al_head(ws);
    (void)(al_send(w.reply, RPoolConnReply{w.ref, err(why)}));
    return fail_waiters(al_tail(ws), why);
  }
}

/// Lease conn to waiter w and record the lease.
// local
// effects: !actors
[[nodiscard]] PoolSt pool_grant(PoolSt st, PoolWaiter w, RedisConn conn) {
  (void)(al_send(w.reply, RPoolConnReply{w.ref, ok(conn)}));
  return poolst_with_leases(st, al_cons(make_poollease(w.reply, w.ref, conn), st.leases));
}

/// Return a healthy unleased conn to service: shut it down while stopping, hand it to the oldest
/// waiter, or park it idle.
// local
// effects: !actors
[[nodiscard]] PoolSt pool_release(PoolSt st, RedisConn conn) {
  if (al_truthy(st.stopping)) {
    (void)(shutdown_conn(conn));
    return poolst_with_open(st, al_fx_sub(st.open, int64_t{1}));
  } else if (!al_is_null(st.waiters)) {
    const auto rev = al_reverse(st.waiters);
    return pool_grant(poolst_with_waiters(st, al_reverse(al_tail(rev))), al_head(rev), conn);
  } else {
    return poolst_with_idle(st, al_cons(conn, st.idle));
  }
}

/// Start background connects (off the pool loop) while waiters outnumber in-flight connects and
/// open capacity remains, so a transient failure never permanently shrinks the pool.
// local
// effects: (!io !actors)
[[nodiscard]] PoolSt pool_ensure_connects(PoolCfg cfg, PoolSt st, AlPid<RedisPoolMsg> pself) {
  if ((!al_truthy(st.stopping)) && (st.pending < al_len(st.waiters)) && (st.open < cfg.size)) {
    const auto host = cfg.host;
    const auto port = cfg.port;
    const auto tmo = cfg.timeout_ms;
    (void)(al_spawn([=]() -> AlVal {
      return al_send(pself, RPoolConnected{redis_connect(host, port, tmo)});
    }, nullptr));
    return pool_ensure_connects(
      cfg,
      poolst_with_open(
        poolst_with_pending(st, al_fx_add(st.pending, int64_t{1})),
        al_fx_add(st.open, int64_t{1})
      ),
      pself
    );
  } else {
    return st;
  }
}

/// Monitor caller p once so its leases and queued waiters are reclaimed if it exits.
// local
// effects: !actors
[[nodiscard]] PoolSt pool_monitor(PoolSt st, AlPid<RedisPoolReply> p) {
  if (pid_member_p(st.mons, p)) {
    return st;
  } else {
    (void)(al_monitor(p));
    return poolst_with_mons(st, al_cons(p, st.mons));
  }
}

/// Snapshot pool accounting for redis-pool-stats.
// local
[[nodiscard]] RedisPoolStats pool_stats_of(PoolSt st) {
  return make_redispoolstats(
    al_len(st.idle),
    al_len(st.leases),
    st.open,
    al_len(st.waiters),
    st.pending,
    st.stopping
  );
}

/// Handle a checkout: refuse while stopping, lease an idle conn, or queue and connect lazily.
// local
// effects: (!io !actors)
[[nodiscard]] PoolSt pool_on_checkout(PoolCfg cfg, PoolSt st, AlPid<RedisPoolMsg> pself, AlPid<RedisPoolReply> reply, int64_t ref) {
  if (al_truthy(st.stopping)) {
    (void)(al_send(reply, RPoolConnReply{ref, err("pool: stopped")}));
    return st;
  } else {
    const auto st1 = pool_monitor(st, reply);
    const auto w = make_poolwaiter(reply, ref);
    if (!al_is_null(st1.idle)) {
      return pool_grant(poolst_with_idle(st1, al_tail(st1.idle)), w, al_head(st1.idle));
    } else {
      return pool_ensure_connects(cfg, poolst_with_waiters(st1, al_cons(w, st1.waiters)), pself);
    }
  }
}

/// Handle a background connect result; on failure with nothing left to serve waiters, fail them.
// local
// effects: (!io !actors)
[[nodiscard]] PoolSt pool_on_connected(PoolCfg cfg, PoolSt st, AlPid<RedisPoolMsg> pself, Result<RedisConn, std::string> res) {
  const auto st1 = poolst_with_pending(st, al_fx_sub(st.pending, int64_t{1}));
  (void)(res);
  if (false) {
    return pool_ensure_connects(cfg, pool_release(st1, c), pself);
  }
  if (false) {
    const auto st2 = poolst_with_open(st1, al_fx_sub(st1.open, int64_t{1}));
    if (al_is_null(st2.leases) && (st2.pending == int64_t{0})) {
      (void)(fail_waiters(al_reverse(st2.waiters), al_cat("pool: reconnect failed: ", e)));
      return poolst_with_waiters(st2, nullptr);
    } else {
      return st2;
    }
  }
  return {};
}

/// Handle a caller exit notice: drop its waiters, shut down its leased conns, and refill capacity.
// local
// effects: (!io !actors)
[[nodiscard]] PoolSt pool_on_down(PoolCfg cfg, PoolSt st, AlPid<RedisPoolMsg> pself, AlPid<RedisPoolReply> p) {
  const auto reaped = reap_holder(st.leases, p, {}, int64_t{0});
  const auto st1 = make_poolst(
    st.idle,
    waiters_without(st.waiters, p, {}),
    al_head(reaped),
    al_fx_sub(st.open, al_tail(reaped)),
    st.pending,
    pid_remove(st.mons, p, {}),
    st.stopping
  );
  return pool_ensure_connects(cfg, st1, pself);
}

/// Handle a checkout cancel: dequeue the waiter, or reclaim a lease granted just before the cancel.
// local
// effects: !actors
[[nodiscard]] PoolSt pool_on_cancel(PoolSt st, AlPid<RedisPoolReply> reply, int64_t ref) {
  const auto st1 = [&]() -> AlVal {
    if (waiter_member_p(st.waiters, reply, ref)) {
      return poolst_with_waiters(st, waiter_remove(st.waiters, reply, ref, {}));
    } else {
      const auto l = find_lease_ref(st.leases, reply, ref);
      if (al_is_null(l)) {
        return st;
      } else {
        return pool_release(poolst_with_leases(st, remove_lease_conn(st.leases, l.conn, {})), l.conn);
      }
    }
  }();
  (void)(al_send(reply, RPoolCancelAck{ref}));
  return st1;
}

/// Dispatch one pool manager message and return the next state.
// local
// effects: (!io !actors)
[[nodiscard]] PoolSt pool_step(PoolCfg cfg, PoolSt st, AlPid<RedisPoolMsg> pself) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<RPoolCheckout>(xar_msg)) {
    const auto reply = xar_v->reply;
    const auto ref_2 = xar_v->ref;
    return pool_on_checkout(cfg, st, pself, reply, ref_2);
  }
  if (const auto* xar_v = al_get_if<RPoolCheckin>(xar_msg)) {
    const auto conn = xar_v->conn;
    if (al_is_null(find_lease_conn(st.leases, conn))) {
      return st;
    } else {
      return pool_release(poolst_with_leases(st, remove_lease_conn(st.leases, conn, {})), conn);
    }
  }
  if (const auto* xar_v = al_get_if<RPoolDrop>(xar_msg)) {
    const auto conn = xar_v->conn;
    if (al_is_null(find_lease_conn(st.leases, conn))) {
      return st;
    } else {
      (void)(shutdown_conn(conn));
      return pool_ensure_connects(
        cfg,
        poolst_with_open(
          poolst_with_leases(st, remove_lease_conn(st.leases, conn, {})),
          al_fx_sub(st.open, int64_t{1})
        ),
        pself
      );
    }
  }
  if (const auto* xar_v = al_get_if<RPoolCancel>(xar_msg)) {
    const auto reply = xar_v->reply;
    const auto ref_2 = xar_v->ref;
    return pool_on_cancel(st, reply, ref_2);
  }
  if (const auto* xar_v = al_get_if<RPoolConnected>(xar_msg)) {
    const auto res = xar_v->res;
    return pool_on_connected(cfg, st, pself, res);
  }
  if (const auto* xar_v = al_get_if<RPoolStats>(xar_msg)) {
    const auto reply = xar_v->reply;
    const auto ref_2 = xar_v->ref;
    (void)(al_send(reply, RPoolStatsReply{ref_2, pool_stats_of(st)}));
    return st;
  }
  if (const auto* xar_v = al_get_if<RPoolStop>(xar_msg)) {
    const auto reply = xar_v->reply;
    const auto ref_2 = xar_v->ref;
    (void)(shutdown_conn_list(st.idle));
    (void)(fail_waiters(al_reverse(st.waiters), "pool: stopped"));
    (void)(al_send(reply, RPoolStopReply{ref_2, true}));
    return make_poolst(
      nullptr,
      nullptr,
      st.leases,
      al_fx_sub(st.open, al_len(st.idle)),
      st.pending,
      st.mons,
      true
    );
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    return pool_on_down(cfg, st, pself, p);
  }
  return st;
}

/// Tail-recursive Wave-T9A pool manager actor. It never blocks on network I/O: connects run in
/// background actors and closes are fire-and-forget. After RPoolStop it keeps running until every
/// leased conn is returned (and shut down) or its holder exits, then stops.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym redis_pool_loop(PoolCfg cfg, PoolSt st) {
  const auto st2 = pool_step(cfg, st, al_self());
  if (al_truthy(st2.stopping) && (st2.open <= int64_t{0})) {
    return al_sym("stopped");
  } else {
    return redis_pool_loop(cfg, st2);
  }
}

/// Start an ACR Redis connection pool with pool-size pre-connected sockets.
// effects: (!io !actors)
[[nodiscard]] Result<RedisPool, std::string> redis_pool_start(std::string host, int64_t port, int64_t pool_size, int64_t timeout_ms) {
  if ((pool_size < int64_t{1}) || (pool_size > int64_t{256})) {
    return err("pool: pool-size must be in 1..256");
  } else {
    (void)(open_pool_conns(host, port, timeout_ms, pool_size, {}));
    if (false) {
      return err(e);
    }
    if (false) {
      const auto cfg = make_poolcfg(host, port, timeout_ms, pool_size);
      const auto st = make_poolst(conns, nullptr, nullptr, pool_size, int64_t{0}, nullptr, nullptr);
      const auto actor = al_spawn([=]() -> AlVal {
        return redis_pool_loop(cfg, st);
      }, nullptr);
      return ok(make_redispool(actor));
    }
    return {};
  }
}

/// Discard stale pool replies left by this caller's earlier timed-out requests. Any stale lease was
/// already reclaimed by the pool when it processed the matching RPoolCancel.
// local
// effects: !actors
[[nodiscard]] bool drain_pool_replies() {
  const auto got = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<RPoolConnReply>(xar_m)) {
        (void)xar_v;
        return true;
      }
      if (const auto* xar_v = al_get_if<RPoolCancelAck>(xar_m)) {
        (void)xar_v;
        return true;
      }
      if (const auto* xar_v = al_get_if<RPoolStatsReply>(xar_m)) {
        (void)xar_v;
        return true;
      }
      if (const auto* xar_v = al_get_if<RPoolStopReply>(xar_m)) {
        (void)xar_v;
        return true;
      }
      return nullptr;
    }
  }();
  if (al_truthy(got)) {
    return drain_pool_replies();
  } else {
    return true;
  }
}

/// Await RPoolConnReply matching ref from pactor up to rem ms, returning nil on timeout or dead pool.
// local
// effects: !actors
[[nodiscard]] P await_rpool_conn(AlPid<RedisPoolMsg> pactor, int64_t ref, int64_t slice, int64_t rem) {
  const P result_2 = [&]() -> P {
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
        return nullptr;
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (const auto* xar_v = al_get_if<RPoolConnReply>(xar_m)) {
          const auto r = xar_v->ref;
          const auto res = xar_v->res;
          if (r == ref) {
            return res;
          }
        }
        return nullptr;
      }
    }();
    if (!al_is_null(got)) {
      return got;
    } else if (al_fx_sub(rem, w) <= int64_t{0}) {
      return nullptr;
    } else if (_x_acr_rt_pid_alive(pactor)) {
      return await_rpool_conn(
        pactor,
        ref,
        al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{250}; }),
        al_fx_sub(rem, w)
      );
    } else {
      const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
      if (al_is_null(xar_msg)) {
        return nullptr;
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (const auto* xar_v = al_get_if<RPoolConnReply>(xar_m)) {
          const auto r = xar_v->ref;
          const auto res = xar_v->res;
          if (r == ref) {
            return res;
          }
        }
        return {};
      }
    }
  }();
  al_assert(al_truthy(result_2(redisconn, str)), "ensures");
  return result_2;
}

/// Await RPoolCancelAck matching ref from pactor up to rem ms, fast-failing if pactor exits.
// local
// effects: !actors
[[nodiscard]] bool await_rpool_cancel(AlPid<RedisPoolMsg> pactor, int64_t ref, int64_t slice, int64_t rem) {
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
      return nullptr;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<RPoolCancelAck>(xar_m)) {
        const auto r = xar_v->ref;
        if (r == ref) {
          return true;
        }
      }
      return nullptr;
    }
  }();
  if (al_truthy(got)) {
    return true;
  } else if (al_fx_sub(rem, w) <= int64_t{0}) {
    return false;
  } else if (_x_acr_rt_pid_alive(pactor)) {
    return await_rpool_cancel(
      pactor,
      ref,
      al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{250}; }),
      al_fx_sub(rem, w)
    );
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<RPoolCancelAck>(xar_m)) {
        const auto r = xar_v->ref;
        if (r == ref) {
          return true;
        }
      }
      return false;
    }
  }
}

/// Check out a pooled connection within timeout-ms. Fails immediately if the pool has exited; on
/// timeout the request is cancelled with the pool (which dequeues it or reclaims a just-granted lease).
// effects: (!io !actors)
[[nodiscard]] Result<RedisConn, std::string> redis_pool_checkout(RedisPool pool, int64_t timeout_ms) {
  const auto pactor = pool.actor;
  if (timeout_ms < int64_t{0}) {
    return err("pool: checkout timeout-ms must be >= 0");
  } else if (!_x_acr_rt_pid_alive(pactor)) {
    return err("pool: stopped");
  } else {
    (void)(drain_pool_replies());
    const auto ref_2 = fresh_ref();
    const auto me = al_self();
    (void)(al_send(pactor, RPoolCheckout{me, ref_2}));
    [[maybe_unused]] const auto _x_xar_t18_tmp475 = await_rpool_conn(pactor, ref_2, int64_t{25}, timeout_ms);
    if (al_is_null(_x_xar_t18_tmp475)) {
      if (_x_acr_rt_pid_alive(pactor)) {
        (void)(al_send(pactor, RPoolCancel{me, ref_2}));
        (void)(await_rpool_cancel(pactor, ref_2, int64_t{25}, int64_t{5000}));
      }
      (void)(drain_pool_replies());
      if (_x_acr_rt_pid_alive(pactor)) {
        return err("pool: checkout timeout");
      } else {
        return err("pool: stopped");
      }
    } else {
      const auto res = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp475);
      return res;
    }
  }
}

/// Return a healthy checked-out connection to the pool.
// effects: !actors
[[nodiscard]] bool redis_pool_checkin(RedisPool pool, RedisConn conn) {
  (void)(al_send(pool.actor, RPoolCheckin{conn}));
  return true;
}

/// Return a broken checked-out connection; the pool shuts it down and reconnects lazily on demand.
// effects: !actors
[[nodiscard]] bool redis_pool_drop(RedisPool pool, RedisConn conn) {
  (void)(al_send(pool.actor, RPoolDrop{conn}));
  return true;
}

/// Execute a Redis command on a connection checked out within checkout-ms, returning it to the pool
/// (or dropping it on an I/O or protocol error).
// effects: (!io !actors)
[[nodiscard]] Result<RespVal, std::string> redis_pool_cmd_opts(RedisPool pool, std::vector<std::string> args, int64_t checkout_ms) {
  (void)(redis_pool_checkout(pool, checkout_ms));
  if (false) {
    return err(e);
  }
  if (false) {
    const auto res = redis_cmd(conn, args);
    (void)(res);
    if (false) {
      (void)(redis_pool_checkin(pool, conn));
      return ok(v);
    }
    if (false) {
      (void)(redis_pool_drop(pool, conn));
      return err(e);
    }
    return {};
  }
  return {};
}

/// Execute a Redis command on a pooled connection with the default REDIS-POOL-CHECKOUT-MS checkout wait.
// effects: (!io !actors)
[[nodiscard]] Result<RespVal, std::string> redis_pool_cmd(RedisPool pool, std::vector<std::string> args) {
  return redis_pool_cmd_opts(pool, args, int64_t{30000});
}

/// Await RPoolStatsReply matching ref from pactor up to rem ms, fast-failing if pactor exits.
// local
// effects: !actors
[[nodiscard]] std::optional<RedisPoolStats> await_rpool_stats(AlPid<RedisPoolMsg> pactor, int64_t ref, int64_t slice, int64_t rem) {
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
      return nullptr;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<RPoolStatsReply>(xar_m)) {
        const auto r = xar_v->ref;
        const auto val = xar_v->stats;
        if (r == ref) {
          return val;
        }
      }
      return nullptr;
    }
  }();
  if (!al_is_null(got)) {
    return got;
  } else if (al_fx_sub(rem, w) <= int64_t{0}) {
    return std::nullopt;
  } else if (_x_acr_rt_pid_alive(pactor)) {
    return await_rpool_stats(
      pactor,
      ref,
      al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{250}; }),
      al_fx_sub(rem, w)
    );
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return std::nullopt;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<RPoolStatsReply>(xar_m)) {
        const auto r = xar_v->ref;
        const auto val = xar_v->stats;
        if (r == ref) {
          return val;
        }
      }
      return std::nullopt;
    }
  }
}

/// Await RPoolStopReply matching ref from pactor up to rem ms, fast-failing if pactor exits.
// local
// effects: !actors
[[nodiscard]] bool await_rpool_stop(AlPid<RedisPoolMsg> pactor, int64_t ref, int64_t slice, int64_t rem) {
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
      return al_cons(nullptr, nullptr);
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<RPoolStopReply>(xar_m)) {
        const auto r = xar_v->ref;
        const auto val = xar_v->ok;
        if (r == ref) {
          return al_cons(true, val);
        }
      }
      return nullptr;
    }
  }();
  if (al_truthy(al_head(got))) {
    return al_truthy(al_tail(got));
  } else if (al_fx_sub(rem, w) <= int64_t{0}) {
    return false;
  } else if (_x_acr_rt_pid_alive(pactor)) {
    return await_rpool_stop(
      pactor,
      ref,
      al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{250}; }),
      al_fx_sub(rem, w)
    );
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<RPoolStopReply>(xar_m)) {
        const auto r = xar_v->ref;
        const auto val = xar_v->ok;
        if (r == ref) {
          return al_truthy(val);
        }
      }
      return false;
    }
  }
}

/// Emit a synchronous Redis pool-actor RPC: fast-fail if dead, drain stale replies, send req,
/// and await matching ref via sliced liveness probing (zero leaked monitors).
// macro
[[nodiscard]] AlVal pool_rpc(auto pool, auto req_ctor, auto await_fn, auto timeout_ms) {
  return al_list(
    al_sym("let"),
    al_list(al_list(al_sym("pactor"), al_list(al_sym("redispool-actor"), pool))),
    al_list(
      al_sym("if"),
      sexp(al_sym("not"), sexp(al_sym("__acr_rt_pid_alive"), al_sym("pactor"))),
      nullptr,
      al_list(
        al_sym("progn"),
        al_list(al_sym("drain-pool-replies")),
        al_list(
          al_sym("let"),
          al_list(al_list(al_sym("ref"), al_list(al_sym("fresh-ref")))),
          al_list(
            al_sym("send"),
            al_sym("pactor"),
            al_list(req_ctor, sexp(al_sym("self")), al_sym("ref"))
          ),
          al_list(await_fn, al_sym("pactor"), al_sym("ref"), int64_t{25}, timeout_ms)
        )
      )
    )
  );
}

/// Query pool accounting, returning nil if the pool does not answer within 5 seconds.
// effects: (!io !actors)
[[nodiscard]] std::optional<RedisPoolStats> redis_pool_stats(RedisPool pool) {
  return pool_rpc(pool, rpoolstats, await_rpool_stats, int64_t{5000});
}

/// Stop a Redis connection pool: reject new checkouts, fail queued waiters, shut down idle conns now,
/// and shut down leased conns as they are returned or their holders exit.
// effects: (!io !actors)
[[nodiscard]] bool redis_pool_stop(RedisPool pool) {
  return al_truthy(pool_rpc(pool, rpoolstop, await_rpool_stop, int64_t{10000}));
}

}  // namespace acr_redis

