// [Alien pure view (cpp) | 152 fns, 13 structs | 2 effectful]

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
template <typename T> inline const T& al_unbox(const T& x) { return x; }
template <typename... Alts> inline const std::variant<Alts...>& al_unbox(const AlBox<std::variant<Alts...>>& x) { return *x.ptr; }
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
inline std::string al_hmac_sha256(const std::string&, const std::string&) { return std::string(32, '\0'); }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline int64_t al_bytes_u32_at(const std::string& s, int64_t i) {
  if (i < 0 || static_cast<std::size_t>(i) + 4 > s.size()) return 0;
  const auto k = static_cast<std::size_t>(i);
  return static_cast<int64_t>(static_cast<uint32_t>(static_cast<unsigned char>(s[k])) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 1])) << 8) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 2])) << 16) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 3])) << 24));
}
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
inline std::string al_bytes_u64(int64_t) { return std::string(8, '\0'); }
inline int64_t al_sys_time_ns() { return 0; }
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

namespace acr_quic_wire {

// export: b1, be32, rd24, rd32, be-int, zeros, xor-bytes, ct-eq, imin, imax, fx-sat-add, fx-sat-sub, fx-sat-mul-pos, hex-loop, unhex, hexc, vlq-ceiling, vlq-encode, vlq, vlq-size-at, vlq-ok, vlq-at, vlq-decode, vlqs, pn-bytes, enc-ack, max-stream-count, zero-run, stream-count-at, dec-ack-ranges, dec-lenbytes, pn-nonce, hp-mask, pad-min, pad-short-1200, reserved-set, qsent, make-qsent, qsent-pn, qsent-time, qsent-size, qsent-frames, chunktree, cktip, senttree, sntip, qstream, make-qstream, qstream-id, qstream-tx-head, qstream-tx-pos, qstream-tx-q, qstream-tx-rq, qstream-tx-unsent, qstream-tx-off, qstream-tx-fin, qstream-tx-fin-sent, qstream-tx-max, qstream-tx-reset, qstream-rx-chunks, qstream-rx-off, qstream-rx-ready, qstream-rx-ready-len, qstream-rx-fin, qstream-rx-high, qstream-rx-max, qstream-rx-read, qstream-rx-reset, qstream-fin-delivered, qstream-with-tx-off, qstream-with-tx-fin, qstream-with-tx-fin-sent, qstream-with-tx-max, qstream-with-tx-reset, qstream-with-rx-chunks, qstream-with-rx-ready, qstream-with-rx-ready-len, qstream-with-rx-fin, qstream-with-rx-max, qstream-with-rx-read, qstream-with-rx-reset, qstream-with-fin-delivered, qcong, make-qcong, qcong-cwnd, qcong-ssthresh, qcong-bif, qcong-recovery, qcong-srtt, qcong-rttvar, qcong-latest, qcong-pto-count, qcong-probes, qcong-w-max, qcong-w-last-max, qcong-epoch-start, qcong-origin-point, qcong-k-ms, qcong-w-est, qcong-min-rtt, qcong-curr-rtt-min, qcong-rtt-samples, qcong-css-rounds, qcong-with-cwnd, qcong-with-ssthresh, qcong-with-bif, qcong-with-recovery, qcong-with-srtt, qcong-with-rttvar, qcong-with-latest, qcong-with-pto-count, qcong-with-probes, qcong-with-w-max, qcong-with-w-last-max, qcong-with-epoch-start, qcong-with-origin-point, qcong-with-k-ms, qcong-with-w-est, qcong-with-min-rtt, qcong-with-curr-rtt-min, qcong-with-rtt-samples, qcong-with-css-rounds, qflow, make-qflow, qflow-peer-max-data, qflow-tx-data, qflow-rx-max-data, qflow-rx-data, qflow-rx-read, qflow-peer-sd-bl, qflow-peer-sd-br, qflow-peer-sd-uni, qflow-peer-max-bidi, qflow-peer-max-uni, qflow-next-bidi, qflow-next-uni, qflow-peer-bidi-count, qflow-peer-uni-count, qflow-our-max-bidi, qflow-our-max-uni, qflow-peer-bidi-closed, qflow-peer-uni-closed, qflow-peer-acl, qflow-peer-no-mig, qflow-local-no-mig, qflow-peer-max-udp, qflow-with-peer-max-data, qflow-with-tx-data, qflow-with-rx-max-data, qflow-with-rx-data, qflow-with-rx-read, qflow-with-peer-max-bidi, qflow-with-peer-max-uni, qflow-with-next-bidi, qflow-with-next-uni, qflow-with-peer-bidi-count, qflow-with-peer-uni-count, qflow-with-our-max-bidi, qflow-with-our-max-uni, qflow-with-peer-bidi-closed, qflow-with-peer-uni-closed, qflow-with-peer-acl, qflow-with-peer-no-mig, qflow-with-peer-max-udp, qcnt, make-qcnt, qcnt-sent, qcnt-recv, qcnt-lost, qcnt-retx, qcnt-dropped, qcnt-app-elic, qcnt-with-sent, qcnt-with-recv, qcnt-with-lost, qcnt-with-retx, qcnt-with-dropped, qcnt-with-app-elic, qhs, make-qhs, qhs-priv, qhs-pub, qhs-random, qhs-transcript, qhs-hs-secret, qhs-c-hs, qhs-s-hs, qhs-peer-key, qhs-step, qhs-cipher, qhs-cipher-pref, qhs-with-priv, qhs-with-transcript, qhs-with-hs-secret, qhs-with-c-hs, qhs-with-s-hs, qhs-with-peer-key, qhs-with-step, qhs-with-cipher, new-stream, seed-bytes, random-seed, sent-bytes, take-ranges, ranges-add-loop, drop-ranges, ranges-has, rxins, rxins-chunks, rxins-off, rxins-data, rxins-ok, stream-chunk-cap, crypto-chunk-cap, ck-count, ck-bytes, reasm-insert, chunks-len, rev-onto, tp-int, tp-bytes, decode-tp, peer-tp-flow, hs-wrap, hs-secrets, ap-secrets, finished-mac, cv-content, alpn-bytes, sn-count, sn-tmax, sn-put, sn-get, sn-min, sn-drop-min, sn-del, sn-del-acked, sn-range-desc, sn-all, loss-delay, pto-period, rtt-update, cc-on-ack, cc-on-loss, acked-packets, lost-packets, loss-deadline-loop, dl-min, uni-sid, stream-sendable, stream-tx-done, drop-sid, max-path-resps, pn-sum, max-pkt, deadline-after, max-server-conns, dgram-dcid, call-tag, vlq-len, vlq-decode-min, pn-encode-len, pn-decode, pn-window-add, pn-window-dup, hdrraw, hdrraw-long, hdrraw-ptype, hdrraw-dcid, hdrraw-scid, hdrraw-token, hdrraw-pnoff, hdrraw-end, parse-hdr-raw, map-keys-for, list-drop-eq, map-del-keys, map-put-val, dec-ack-raw, dec-stream-raw, dec-close-raw, dec-new-cid-raw, stream-totals-map, window-end, encode-tp-raw, streamrxres, streamrxres-err, streamrxres-msg, streamrxres-st, streamrxres-fl, stream-rx-step, streamresetres, streamresetres-err, streamresetres-msg, streamresetres-st, streamresetres-fl, streamresetres-credit, stream-reset-step, flow-credit-streams, flow-open-stream, creditres, creditres-st, creditres-fl, creditres-smax, creditres-cmax, flow-consume-credit

// namespace tls = acr_tls  (import acr_tls)
// namespace tc = acr_tls_crypto  (import acr_tls_crypto)

/// One sent ack-eliciting packet awaiting acknowledgement.
template <typename F = AlVal>
struct QSent {
  int64_t pn;
  int64_t time;
  int64_t size;
  std::vector<F> frames;
};

template <typename F>
[[nodiscard]] inline QSent<F> make_qsent(int64_t pn, int64_t time, int64_t size, std::vector<F> frames) {
  return QSent<F>{std::move(pn), std::move(time), std::move(size), std::move(frames)};
}

/// Out-of-order reassembly chunks of one CRYPTO or STREAM receive side, ordered by start offset: an AVL
/// tree whose nodes cache their height and chunk count (CkTip is the empty tree).
struct CkTip;
struct CkNode;
using ChunkTree = std::variant<CkTip, CkNode>;

struct CkTip {};

struct CkNode {
  AlBox<ChunkTree> l;
  int64_t k;
  std::string v;
  AlBox<ChunkTree> r;
  int64_t h;
  int64_t n;
};

/// In-flight packets of one packet number space, ordered by packet number: an AVL tree whose nodes cache
/// their height, packet count and latest send time (SnTip is the empty tree).
template <typename F = AlVal>
struct SnTip;
template <typename F = AlVal>
struct SnNode;
template <typename F = AlVal>
using SentTree = std::variant<SnTip<F>, SnNode<F>>;

template <typename F>
struct SnTip {};

template <typename F>
struct SnNode {
  AlBox<SentTree<F>> l;
  QSent<F> p;
  AlBox<SentTree<F>> r;
  int64_t h;
  int64_t n;
  int64_t tmax;
};

/// One stream: chunked send queue (head chunk and read position, forward and reversed tail chunks, unsent bytes), send
/// offset/FIN/limit/reset, and receive reassembly, ready queue (reversed), final size, high offset, limit, read, reset.
struct QStream {
  int64_t id;
  std::string tx_head;
  int64_t tx_pos;
  std::vector<std::string> tx_q;
  std::vector<std::string> tx_rq;
  int64_t tx_unsent;
  int64_t tx_off;
  bool tx_fin;
  bool tx_fin_sent;
  int64_t tx_max;
  bool tx_reset;
  ChunkTree rx_chunks;
  int64_t rx_off;
  std::vector<std::string> rx_ready;
  int64_t rx_ready_len;
  int64_t rx_fin;
  int64_t rx_high;
  int64_t rx_max;
  int64_t rx_read;
  int64_t rx_reset;
  bool fin_delivered;
};

[[nodiscard]] inline QStream make_qstream(int64_t id, std::string tx_head, int64_t tx_pos, std::vector<std::string> tx_q, std::vector<std::string> tx_rq, int64_t tx_unsent, int64_t tx_off, bool tx_fin, bool tx_fin_sent, int64_t tx_max, bool tx_reset, ChunkTree rx_chunks, int64_t rx_off, std::vector<std::string> rx_ready, int64_t rx_ready_len, int64_t rx_fin, int64_t rx_high, int64_t rx_max, int64_t rx_read, int64_t rx_reset, bool fin_delivered) {
  return QStream{std::move(id), std::move(tx_head), std::move(tx_pos), std::move(tx_q), std::move(tx_rq), std::move(tx_unsent), std::move(tx_off), std::move(tx_fin), std::move(tx_fin_sent), std::move(tx_max), std::move(tx_reset), std::move(rx_chunks), std::move(rx_off), std::move(rx_ready), std::move(rx_ready_len), std::move(rx_fin), std::move(rx_high), std::move(rx_max), std::move(rx_read), std::move(rx_reset), std::move(fin_delivered)};
}

/// RFC 9002 / RFC 9438 CUBIC congestion, HyStart++ and RTT state (nanoseconds).
struct QCong {
  int64_t cwnd;
  int64_t ssthresh;
  int64_t bif;
  int64_t recovery;
  int64_t srtt;
  int64_t rttvar;
  int64_t latest;
  int64_t pto_count;
  int64_t probes;
  int64_t w_max;
  int64_t w_last_max;
  int64_t epoch_start;
  int64_t origin_point;
  int64_t k_ms;
  int64_t w_est;
  int64_t min_rtt;
  int64_t curr_rtt_min;
  int64_t rtt_samples;
  int64_t css_rounds;
};

[[nodiscard]] inline QCong make_qcong(int64_t cwnd, int64_t ssthresh, int64_t bif, int64_t recovery, int64_t srtt, int64_t rttvar, int64_t latest, int64_t pto_count, int64_t probes, int64_t w_max, int64_t w_last_max, int64_t epoch_start, int64_t origin_point, int64_t k_ms, int64_t w_est, int64_t min_rtt, int64_t curr_rtt_min, int64_t rtt_samples, int64_t css_rounds) {
  return QCong{std::move(cwnd), std::move(ssthresh), std::move(bif), std::move(recovery), std::move(srtt), std::move(rttvar), std::move(latest), std::move(pto_count), std::move(probes), std::move(w_max), std::move(w_last_max), std::move(epoch_start), std::move(origin_point), std::move(k_ms), std::move(w_est), std::move(min_rtt), std::move(curr_rtt_min), std::move(rtt_samples), std::move(css_rounds)};
}

/// Connection flow control, stream accounting and migration transport parameter flags.
struct QFlow {
  int64_t peer_max_data;
  int64_t tx_data;
  int64_t rx_max_data;
  int64_t rx_data;
  int64_t rx_read;
  int64_t peer_sd_bl;
  int64_t peer_sd_br;
  int64_t peer_sd_uni;
  int64_t peer_max_bidi;
  int64_t peer_max_uni;
  int64_t next_bidi;
  int64_t next_uni;
  int64_t peer_bidi_count;
  int64_t peer_uni_count;
  int64_t our_max_bidi;
  int64_t our_max_uni;
  int64_t peer_bidi_closed;
  int64_t peer_uni_closed;
  int64_t peer_acl;
  bool peer_no_mig;
  bool local_no_mig;
  int64_t peer_max_udp;
};

[[nodiscard]] inline QFlow make_qflow(int64_t peer_max_data, int64_t tx_data, int64_t rx_max_data, int64_t rx_data, int64_t rx_read, int64_t peer_sd_bl, int64_t peer_sd_br, int64_t peer_sd_uni, int64_t peer_max_bidi, int64_t peer_max_uni, int64_t next_bidi, int64_t next_uni, int64_t peer_bidi_count, int64_t peer_uni_count, int64_t our_max_bidi, int64_t our_max_uni, int64_t peer_bidi_closed, int64_t peer_uni_closed, int64_t peer_acl, bool peer_no_mig, bool local_no_mig, int64_t peer_max_udp) {
  return QFlow{std::move(peer_max_data), std::move(tx_data), std::move(rx_max_data), std::move(rx_data), std::move(rx_read), std::move(peer_sd_bl), std::move(peer_sd_br), std::move(peer_sd_uni), std::move(peer_max_bidi), std::move(peer_max_uni), std::move(next_bidi), std::move(next_uni), std::move(peer_bidi_count), std::move(peer_uni_count), std::move(our_max_bidi), std::move(our_max_uni), std::move(peer_bidi_closed), std::move(peer_uni_closed), std::move(peer_acl), std::move(peer_no_mig), std::move(local_no_mig), std::move(peer_max_udp)};
}

/// Packet counters.
struct QCnt {
  int64_t sent;
  int64_t recv;
  int64_t lost;
  int64_t retx;
  int64_t dropped;
  int64_t app_elic;
};

[[nodiscard]] inline QCnt make_qcnt(int64_t sent, int64_t recv, int64_t lost, int64_t retx, int64_t dropped, int64_t app_elic) {
  return QCnt{std::move(sent), std::move(recv), std::move(lost), std::move(retx), std::move(dropped), std::move(app_elic)};
}

/// Handshake secrets, progress (client steps 0..5, server steps 10..12) and negotiated TLS 1.3 cipher.
struct QHs {
  std::string priv;
  std::string pub;
  std::string random;
  std::string transcript;
  std::string hs_secret;
  std::string c_hs;
  std::string s_hs;
  std::string peer_key;
  int64_t step;
  int64_t cipher;
  int64_t cipher_pref;
};

[[nodiscard]] inline QHs make_qhs(std::string priv, std::string pub, std::string random, std::string transcript, std::string hs_secret, std::string c_hs, std::string s_hs, std::string peer_key, int64_t step, int64_t cipher, int64_t cipher_pref) {
  return QHs{std::move(priv), std::move(pub), std::move(random), std::move(transcript), std::move(hs_secret), std::move(c_hs), std::move(s_hs), std::move(peer_key), std::move(step), std::move(cipher), std::move(cipher_pref)};
}

/// Reassembly outcome: remaining out-of-order chunks (disjoint, all above off), new contiguous offset,
/// newly contiguous data, and ok nil when the insert would exceed the chunk-count cap.
struct RxIns {
  ChunkTree chunks;
  int64_t off;
  std::vector<std::string> data;
  bool ok;
};

[[nodiscard]] inline RxIns make_rxins(ChunkTree chunks, int64_t off, std::vector<std::string> data, bool ok) {
  return RxIns{std::move(chunks), std::move(off), std::move(data), std::move(ok)};
}

/// Parsed raw QUIC header fields before wrapping in QHdr.
struct HdrRaw {
  bool long_;
  int64_t ptype;
  std::string dcid;
  std::string scid;
  std::string token;
  int64_t pnoff;
  int64_t end;
};

[[nodiscard]] inline HdrRaw make_hdrraw(bool long_, int64_t ptype, std::string dcid, std::string scid, std::string token, int64_t pnoff, int64_t end) {
  return HdrRaw{std::move(long_), std::move(ptype), std::move(dcid), std::move(scid), std::move(token), std::move(pnoff), std::move(end)};
}

/// Result of validating and reassembling one STREAM frame against a stream and flow state (err < 0 = ok).
struct StreamRxRes {
  int64_t err;
  std::string msg;
  QStream st;
  QFlow fl;
};

[[nodiscard]] inline StreamRxRes make_streamrxres(int64_t err, std::string msg, QStream st, QFlow fl) {
  return StreamRxRes{std::move(err), std::move(msg), std::move(st), std::move(fl)};
}

/// Result of validating a peer RESET_STREAM against an existing stream (err < 0 = ok, credit = bytes to return).
struct StreamResetRes {
  int64_t err;
  std::string msg;
  QStream st;
  QFlow fl;
  int64_t credit;
};

[[nodiscard]] inline StreamResetRes make_streamresetres(int64_t err, std::string msg, QStream st, QFlow fl, int64_t credit) {
  return StreamResetRes{std::move(err), std::move(msg), std::move(st), std::move(fl), std::move(credit)};
}

/// Result of advancing stream and connection receive windows after consuming n bytes (0 = no update).
struct CreditRes {
  QStream st;
  QFlow fl;
  int64_t smax;
  int64_t cmax;
};

[[nodiscard]] inline CreditRes make_creditres(QStream st, QFlow fl, int64_t smax, int64_t cmax) {
  return CreditRes{std::move(st), std::move(fl), std::move(smax), std::move(cmax)};
}

template <typename F>
struct QSent;
struct QStream;
struct QCong;
struct QFlow;
struct QCnt;
struct QHs;
struct RxIns;
struct HdrRaw;
struct StreamRxRes;
struct StreamResetRes;
struct CreditRes;
[[nodiscard]] std::string zeros_pos(int64_t n);
[[nodiscard]] bool ranges_desc_loop(std::vector<std::pair<int64_t, int64_t>> rs, std::pair<int64_t, int64_t> prev);
[[nodiscard]] int64_t pn_encode_len(int64_t pn, int64_t largest_acked);

/// Encode the low 8 bits of v as one byte.
[[nodiscard]] std::string b1(int64_t v) {
  return al_bytes_byte((v & int64_t{255}));
}

/// Encode the low 16 bits of v big-endian.
// local
[[nodiscard]] std::string be16(int64_t v) {
  return al_cat(b1(al_shr(v, int64_t{8})), b1(v));
}

/// Swap the 4 bytes of an unsigned 32-bit word between big-endian and little-endian order.
// local
[[nodiscard]] int64_t swap32(int64_t v) {
  return ((al_shl((v & int64_t{255}), int64_t{24}) | al_shl((v & int64_t{65280}), int64_t{8})) | ((al_shr(v, int64_t{8}) & int64_t{65280}) | (al_shr(v, int64_t{24}) & int64_t{255})));
}

/// Encode the low 24 bits of v big-endian (handshake message lengths).
// local
[[nodiscard]] std::string be24(int64_t v) {
  return al_cat(b1(al_shr(v, int64_t{16})), b1(al_shr(v, int64_t{8})), b1(v));
}

/// Encode the low 32 bits of v big-endian via a single native bytes-u32 allocation.
[[nodiscard]] std::string be32(int64_t v) {
  return al_bytes_u32(swap32(v));
}

/// Encode a non-negative fixnum as 8 big-endian bytes (AEAD nonce packet number).
// local
[[nodiscard]] std::string be64(int64_t v) {
  return al_cat(be32(al_shr(v, int64_t{32})), be32(v));
}

/// Read a big-endian 24-bit integer at offset i.
[[nodiscard]] int64_t rd24(std::string s, int64_t i) {
  return (al_shl(al_at(s, i), int64_t{16}) | (al_shl(al_at(s, al_fx_add(i, int64_t{1})), int64_t{8}) | al_at(s, al_fx_add(i, int64_t{2}))));
}

/// Read a big-endian 32-bit integer at offset i.
[[nodiscard]] int64_t rd32(std::string s, int64_t i) {
  return (al_shl(rd24(s, i), int64_t{8}) | al_at(s, al_fx_add(i, int64_t{3})));
}

/// Fold a bounded big-endian byte span into an integer for packet numbers and varints.
[[nodiscard]] int64_t be_int(std::string s, int64_t i, int64_t end, int64_t acc) {
  if (i >= end) {
    return acc;
  } else {
    return be_int(s, al_fx_add(i, int64_t{1}), end, (al_shl(acc, int64_t{8}) | al_at(s, i)));
  }
}

/// Accumulate n copies of byte b into chunk list acc.
// local
[[nodiscard]] std::string rep_loop(int64_t n, std::string b, std::vector<std::string> acc) {
  if (n <= int64_t{0}) {
    return al_bytes_concat(acc);
  } else {
    return rep_loop(al_fx_sub(n, int64_t{1}), b, al_cons(b, acc));
  }
}

/// Build n zero bytes for padding, nonces and HKDF inputs.
[[nodiscard]] std::string zeros(int64_t n) {
  if (n <= int64_t{0}) {
    return "";
  } else {
    return zeros_pos(n);
  }
}

/// n > 0 zero bytes built from 8-byte chunks.
// local
[[nodiscard]] std::string zeros_pos(int64_t n) {
  return rep_loop(
    al_shr(n, int64_t{3}),
    al_bytes_u64(int64_t{0}),
    std::vector<std::string>{al_sub(al_bytes_u64(int64_t{0}), int64_t{0}, (n & int64_t{7}))}
  );
}

/// Append XOR of a[i..n) and b[i..n) into sb.
// local
// !unique: sb: !strbuf
[[nodiscard]] std::string xor_sb_loop(std::string a, std::string b, int64_t i, int64_t n, Strbuf sb) {
  if (i >= n) {
    return strbuf_to_str(sb);
  } else {
    return xor_sb_loop(
      a,
      b,
      al_fx_add(i, int64_t{1}),
      n,
      strbuf_push_byte_bang(sb, (al_at(a, i) ^ al_at(b, i)))
    );
  }
}

/// XOR equal-length byte strings with zero-loop fast paths for 1..4 byte packet number masks.
[[nodiscard]] std::string xor_bytes(std::string a, std::string b) {
  const auto n = al_len(a);
  if (n == int64_t{1}) {
    return al_bytes_byte((al_at_c<0>(a) ^ al_at_c<0>(b)));
  } else if (n == int64_t{2}) {
    return al_cat(al_bytes_byte((al_at_c<0>(a) ^ al_at_c<0>(b))), al_bytes_byte((al_at_c<1>(a) ^ al_at_c<1>(b))));
  } else if (n == int64_t{4}) {
    return al_bytes_u32((al_bytes_u32_at(a, int64_t{0}) ^ al_bytes_u32_at(b, int64_t{0})));
  } else {
    return xor_sb_loop(a, b, int64_t{0}, n, strbuf_new(n));
  }
}

/// Accumulate byte differences so the comparison time depends only on the length.
// local
[[nodiscard]] bool ct_eq_loop(std::string a, std::string b, int64_t i, int64_t d) {
  if (i >= al_len(a)) {
    return (d == int64_t{0});
  } else {
    return ct_eq_loop(a, b, al_fx_add(i, int64_t{1}), (d | (al_at(a, i) ^ al_at(b, i))));
  }
}

/// Constant-time equality for Finished verification.
[[nodiscard]] bool ct_eq(std::string a, std::string b) {
  return ((al_len(a) == al_len(b)) && ct_eq_loop(a, b, int64_t{0}, int64_t{0}));
}

/// Smaller of two fixnums.
[[nodiscard]] int64_t imin(int64_t a, int64_t b) {
  if (a < b) {
    return a;
  } else {
    return b;
  }
}

/// Larger of two fixnums.
[[nodiscard]] int64_t imax(int64_t a, int64_t b) {
  if (a > b) {
    return a;
  } else {
    return b;
  }
}

/// Saturating 61-bit signed fixnum addition (clamps at +/-2^60 boundaries instead of wrapping).
[[nodiscard]] int64_t fx_sat_add(int64_t a, int64_t b) {
  if ((b > int64_t{0}) && (a > al_fx_sub(int64_t{1152921504606846975LL}, b))) {
    return int64_t{1152921504606846975LL};
  } else if ((b < int64_t{0}) && (a < al_fx_sub(int64_t{-1152921504606846976LL}, b))) {
    return int64_t{-1152921504606846976LL};
  } else {
    return al_fx_add(a, b);
  }
}

/// Saturating 61-bit signed fixnum subtraction (clamps at +/-2^60 boundaries instead of wrapping).
[[nodiscard]] int64_t fx_sat_sub(int64_t a, int64_t b) {
  if ((b < int64_t{0}) && (a > al_fx_add(int64_t{1152921504606846975LL}, b))) {
    return int64_t{1152921504606846975LL};
  } else if ((b > int64_t{0}) && (a < al_fx_add(int64_t{-1152921504606846976LL}, b))) {
    return int64_t{-1152921504606846976LL};
  } else {
    return al_fx_sub(a, b);
  }
}

/// Saturating 61-bit multiplication for non-negative fixnums (returns 0 when either operand <= 0).
[[nodiscard]] int64_t fx_sat_mul_pos(int64_t a, int64_t b) {
  if ((a <= int64_t{0}) || (b <= int64_t{0})) {
    return int64_t{0};
  } else if (a > al_fx_div(int64_t{1152921504606846975LL}, b)) {
    return int64_t{1152921504606846975LL};
  } else {
    return al_fx_mul(a, b);
  }
}

/// Lowercase hex digit for a nibble.
// local
[[nodiscard]] std::string hex_nib(int64_t v) {
  return al_bytes_byte(al_if((v < int64_t{10}), [&]() { return al_fx_add(int64_t{48}, v); }, [&]() { return al_fx_add(int64_t{87}, v); }));
}

/// Hex-encode s from the end so the chunk list comes out in order.
[[nodiscard]] std::string hex_loop(std::string s, int64_t i, std::vector<std::string> acc) {
  if (i < int64_t{0}) {
    return al_bytes_concat(acc);
  } else {
    return hex_loop(
      s,
      al_fx_sub(i, int64_t{1}),
      al_cons(hex_nib(al_shr(al_at(s, i), int64_t{4})), al_cons(hex_nib((al_at(s, i) & int64_t{15})), acc))
    );
  }
}

/// Decode one hex digit to 0..15, or -1 when invalid.
// local
[[nodiscard]] int64_t unhex_val(int64_t c) {
  if ((c >= int64_t{48}) && (c <= int64_t{57})) {
    return al_fx_sub(c, int64_t{48});
  } else if ((c >= int64_t{97}) && (c <= int64_t{102})) {
    return al_fx_sub(c, int64_t{87});
  } else if ((c >= int64_t{65}) && (c <= int64_t{70})) {
    return al_fx_sub(c, int64_t{55});
  } else {
    return int64_t{-1};
  }
}

/// Decode hex pairs from offset i, failing on any invalid digit.
// local
[[nodiscard]] std::optional<std::string> unhex_loop(std::string s, int64_t i, std::vector<std::string> acc) {
  if (i >= al_len(s)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto h = unhex_val(al_at(s, i));
    const auto l = unhex_val(al_at(s, al_fx_add(i, int64_t{1})));
    if ((h < int64_t{0}) || (l < int64_t{0})) {
      return std::nullopt;
    } else {
      return unhex_loop(s, al_fx_add(i, int64_t{2}), al_cons(b1((al_shl(h, int64_t{4}) | l)), acc));
    }
  }
}

/// Decode a hex string to bytes, or nil for odd length or invalid digits.
[[nodiscard]] std::optional<std::string> unhex(std::string s) {
  if ((al_len(s) & int64_t{1}) == int64_t{1}) {
    return std::nullopt;
  } else {
    return unhex_loop(s, int64_t{0}, {});
  }
}

/// Decode a trusted constant hex string, failing loudly on a typo.
[[nodiscard]] std::string hexc(std::string s) {
  const auto r = unhex(s);
  if (al_is_null(r)) {
    throw std::runtime_error(al_str("acr_quic: bad hex constant"));
  } else {
    return (*r);
  }
}

/// Largest varint this implementation represents (fixnum ceiling 2^60-1, below the RFC's 2^62-1).
[[nodiscard]] int64_t vlq_ceiling() {
  return int64_t{1152921504606846975LL};
}

/// Minimal varint encoding of v, or nil when v is negative or above the fixnum ceiling.
[[nodiscard]] std::optional<std::string> vlq_encode(int64_t v) {
  if ((v < int64_t{0}) || (v > vlq_ceiling())) {
    return std::nullopt;
  } else if (v < int64_t{64}) {
    return b1(v);
  } else if (v < int64_t{16384}) {
    return be16((v | int64_t{16384}));
  } else if (v < int64_t{1073741824}) {
    return be32((v | int64_t{2147483648LL}));
  } else {
    return al_cat(be32((al_shr(v, int64_t{32}) | int64_t{3221225472LL})), be32(v));
  }
}

/// Encode a varint the implementation produced itself; an out-of-range value is a bug.
[[nodiscard]] std::string vlq(int64_t v) {
  const auto e = vlq_encode(v);
  if (al_is_null(e)) {
    throw std::runtime_error(al_str("acr_quic: varint out of range"));
  } else {
    return (*e);
  }
}

/// Encoded size announced by the two high bits of the first byte.
[[nodiscard]] int64_t vlq_size_at(std::string s, int64_t off) {
  return al_shl(int64_t{1}, al_shr(al_at(s, off), int64_t{6}));
}

/// True when a complete varint fits before end and its value stays within the fixnum ceiling.
[[nodiscard]] bool vlq_ok(std::string s, int64_t off, int64_t end) {
  return ((off >= int64_t{0}) &&
    (off < end) &&
    (al_fx_add(off, vlq_size_at(s, off)) <= end) &&
    ((al_at(s, off) < int64_t{192}) || ((al_at(s, off) & int64_t{63}) < int64_t{16})));
}

/// Value of the varint at off (caller has checked vlq-ok).
[[nodiscard]] int64_t vlq_at(std::string s, int64_t off) {
  return be_int(
    s,
    al_fx_add(off, int64_t{1}),
    al_fx_add(off, vlq_size_at(s, off)),
    (al_at(s, off) & int64_t{63})
  );
}

/// Decode a varint at off as (value . next-offset), or nil when truncated or overflowing.
[[nodiscard]] std::optional<std::pair<int64_t, int64_t>> vlq_decode(std::string s, int64_t off) {
  if (vlq_ok(s, off, al_len(s))) {
    return al_cons(vlq_at(s, off), al_fx_add(off, vlq_size_at(s, off)));
  } else {
    return std::nullopt;
  }
}

/// Read n consecutive varints before end as (values . next-offset), or nil when malformed.
[[nodiscard]] std::optional<std::pair<std::vector<int64_t>, int64_t>> vlqs(std::string s, int64_t off, int64_t end, int64_t n, std::vector<int64_t> acc) {
  if (n <= int64_t{0}) {
    return al_cons(al_reverse(acc), off);
  } else if (vlq_ok(s, off, end)) {
    return vlqs(
      s,
      al_fx_add(off, vlq_size_at(s, off)),
      end,
      al_fx_sub(n, int64_t{1}),
      al_cons(vlq_at(s, off), acc)
    );
  } else {
    return std::nullopt;
  }
}

/// Low n bytes of pn, big-endian (fast paths for common 1- and 2-byte packet numbers).
[[nodiscard]] std::string pn_bytes(int64_t pn, int64_t n) {
  if (n == int64_t{1}) {
    return al_bytes_byte((pn & int64_t{255}));
  } else if (n == int64_t{2}) {
    return al_cat(al_bytes_byte((al_shr(pn, int64_t{8}) & int64_t{255})), al_bytes_byte((pn & int64_t{255})));
  } else if (n == int64_t{4}) {
    return be32(pn);
  } else {
    return al_sub(be32(pn), al_fx_sub(int64_t{4}, n), int64_t{4});
  }
}

/// Encode the additional ACK ranges as gap/length varint pairs after the first range.
// local
[[nodiscard]] std::string enc_ack_ranges(int64_t prev_lo, std::vector<std::pair<int64_t, int64_t>> rs, std::vector<std::string> acc) {
  if (al_list_empty(rs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto hi = al_head(al_head(rs));
    const auto lo = al_tail(al_head(rs));
    return enc_ack_ranges(
      lo,
      al_tail(rs),
      al_cons(al_cat(vlq(al_fx_sub(al_fx_sub(prev_lo, hi), int64_t{2})), vlq(al_fx_sub(hi, lo))), acc)
    );
  }
}

/// Encode an ACK frame (type 0x02) from descending ranges.
[[nodiscard]] std::string enc_ack(int64_t delay, std::vector<std::pair<int64_t, int64_t>> rs) {
  const auto hi = al_head(al_head(rs));
  const auto lo = al_tail(al_head(rs));
  return al_cat(b1(int64_t{2}), vlq(hi), vlq(delay), vlq(al_fx_sub(al_len(rs), int64_t{1})), vlq(al_fx_sub(hi, lo)), enc_ack_ranges(lo, al_tail(rs), {}));
}

/// Largest stream count we open or grant (index n has ID 4n+3, so more would pass the fixnum ceiling 2^60-1);
/// received counts up to the RFC 9000 maximum 2^60 are legal and are clamped to it.
[[nodiscard]] int64_t max_stream_count() {
  return int64_t{288230376151711744LL};
}

/// Count a run of zero bytes (consecutive PADDING frames).
[[nodiscard]] int64_t zero_run(std::string s, int64_t i, int64_t end) {
  if ((i < end) && (al_at(s, i) == int64_t{0})) {
    return zero_run(s, al_fx_add(i, int64_t{1}), end);
  } else {
    return i;
  }
}

/// Stream count at off as (count . next-offset), nil when truncated or above the RFC 9000 maximum 2^60 (Sections
/// 4.6, 18.2, 19.11, 19.14); 2^60's only encoding (d0 00 .. 00) exceeds the fixnum ceiling and reads as 2^60-1.
[[nodiscard]] std::optional<std::pair<int64_t, int64_t>> stream_count_at(std::string s, int64_t off, int64_t end) {
  if (vlq_ok(s, off, end)) {
    return al_cons(vlq_at(s, off), al_fx_add(off, vlq_size_at(s, off)));
  } else if ((off >= int64_t{0}) &&
    (al_fx_add(off, int64_t{8}) <= end) &&
    (al_at(s, off) == int64_t{208}) &&
    (zero_run(s, al_fx_add(off, int64_t{1}), al_fx_add(off, int64_t{8})) == al_fx_add(off, int64_t{8}))) {
    return al_cons(vlq_ceiling(), al_fx_add(off, int64_t{8}));
  } else {
    return std::nullopt;
  }
}

/// Decode additional ACK ranges, rejecting any that would go below packet number zero.
[[nodiscard]] std::optional<std::pair<std::vector<std::pair<int64_t, int64_t>>, int64_t>> dec_ack_ranges(std::string s, int64_t p, int64_t end, int64_t n, int64_t prev_lo, std::vector<std::pair<int64_t, int64_t>> acc) {
  if (n <= int64_t{0}) {
    return al_cons(al_reverse(acc), p);
  } else {
    const auto r = vlqs(s, p, end, int64_t{2}, {});
    if (al_is_null(r)) {
      return std::nullopt;
    } else {
      const auto gap = al_nth(int64_t{0}, al_head(r));
      const auto rl = al_nth(int64_t{1}, al_head(r));
      if ((gap < int64_t{0}) || (prev_lo < int64_t{2}) || (gap > al_fx_sub(prev_lo, int64_t{2}))) {
        return std::nullopt;
      } else {
        const auto hi = al_fx_sub(al_fx_sub(prev_lo, gap), int64_t{2});
        if ((rl < int64_t{0}) || (rl > hi)) {
          return std::nullopt;
        } else {
          return dec_ack_ranges(
            s,
            al_tail(r),
            end,
            al_fx_sub(n, int64_t{1}),
            al_fx_sub(hi, rl),
            al_cons(al_cons(hi, al_fx_sub(hi, rl)), acc)
          );
        }
      }
    }
  }
}

/// Decode a varint length followed by that many bytes as (bytes . next), or nil.
[[nodiscard]] std::optional<std::pair<std::string, int64_t>> dec_lenbytes(std::string s, int64_t p, int64_t end) {
  if (!(vlq_ok(s, p, end))) {
    return std::nullopt;
  } else {
    const auto n = vlq_at(s, p);
    const auto q = al_fx_add(p, vlq_size_at(s, p));
    if ((n < int64_t{0}) || (n > al_fx_sub(end, q))) {
      return std::nullopt;
    } else {
      return al_cons(al_sub(s, q, al_fx_add(q, n)), al_fx_add(q, n));
    }
  }
}

/// Per-packet AEAD nonce: the 12-byte IV XORed with the left-padded 64-bit big-endian packet number.
[[nodiscard]] std::string pn_nonce(std::string iv, int64_t pn) {
  const auto w1 = (al_bytes_u32_at(iv, int64_t{4}) ^ swap32(al_shr(pn, int64_t{32})));
  const auto w2 = (al_bytes_u32_at(iv, int64_t{8}) ^ swap32(pn));
  return al_cat(al_sub(iv, int64_t{0}, int64_t{4}), al_bytes_u32(w1), al_bytes_u32(w2));
}

/// ChaCha20 header protection mask (RFC 9001 Section 5.4.4): counter and nonce come from the sample.
[[nodiscard]] std::string hp_mask(std::string hp, std::string sample) {
  return al_sub(tls::chacha20_block(
    hp,
    al_bytes_u32_at(sample, int64_t{0}),
    al_sub(sample, int64_t{4}, int64_t{16})
  ), int64_t{0}, int64_t{5});
}

/// Append zero bytes (PADDING frames) until payload has at least n bytes.
[[nodiscard]] std::string pad_min(std::string payload, int64_t n) {
  if (al_len(payload) >= n) {
    return payload;
  } else {
    return al_cat(payload, zeros(al_fx_sub(n, al_len(payload))));
  }
}

/// Pad a 1-RTT short-header payload so the protected datagram reaches at least 1200 bytes (RFC 9000 Section 8.2.1).
[[nodiscard]] std::string pad_short_1200(std::string payload, int64_t dcid_len, int64_t pn, int64_t largest_acked) {
  return pad_min(
    payload,
    imax(
      int64_t{0},
      al_fx_sub(al_fx_sub(int64_t{1183}, dcid_len), pn_encode_len(pn, largest_acked))
    )
  );
}

/// True when the reserved bits of an unmasked first byte are set (long 0x0c, short 0x18).
[[nodiscard]] bool reserved_set(bool long_, int64_t b0) {
  return (!((b0 & (long_ ? int64_t{12} : int64_t{24})) == int64_t{0}));
}

/// Fresh stream with the given send and receive limits.
[[nodiscard]] QStream new_stream(int64_t sid, int64_t tx_max, int64_t rx_max) {
  return make_qstream(
    sid,
    "",
    int64_t{0},
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    nullptr,
    nullptr,
    tx_max,
    nullptr,
    CkTip{},
    int64_t{0},
    nullptr,
    int64_t{0},
    int64_t{-1},
    int64_t{0},
    rx_max,
    int64_t{0},
    int64_t{-1},
    nullptr
  );
}

/// Derive 32 independent bytes for purpose label from a connection seed.
[[nodiscard]] std::string seed_bytes(std::string seed, std::string label) {
  return al_hmac_sha256(seed, label);
}

/// Fresh 32-byte connection seed straight from the OS CSPRNG (runtime PAL getrandom / arc4random_buf /
/// BCryptGenRandom); sys-random-bytes raises instead of returning short or predictable output.
// effects: !fs-ro
[[nodiscard]] std::string random_seed() {
  const auto r = sys_random_bytes(int64_t{32});
  if (al_len(r) == int64_t{32}) {
    return r;
  } else {
    throw std::runtime_error(al_str("acr_quic: OS CSPRNG returned short output"));
  }
}

/// Sum the in-flight bytes of sent packets.
template <typename F = AlVal>
[[nodiscard]] int64_t sent_bytes(std::vector<QSent<F>> ps, int64_t acc) {
  if (al_list_empty(ps)) {
    return acc;
  } else {
    return sent_bytes(al_tail(ps), al_fx_add(acc, al_head(ps).size));
  }
}

/// Keep at most n leading ranges.
[[nodiscard]] std::vector<std::pair<int64_t, int64_t>> take_ranges(std::vector<std::pair<int64_t, int64_t>> rs, int64_t n, std::vector<std::pair<int64_t, int64_t>> acc) {
  if (al_list_empty(rs) || (n <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    return take_ranges(al_tail(rs), al_fx_sub(n, int64_t{1}), al_cons(al_head(rs), acc));
  }
}

/// Insert pn into descending disjoint ranges, merging neighbours (overflow-safe at hi = 2^60 - 1).
[[nodiscard]] std::vector<std::pair<int64_t, int64_t>> ranges_add_loop(std::vector<std::pair<int64_t, int64_t>> rs, int64_t pn, std::vector<std::pair<int64_t, int64_t>> prefix) {
  if (al_list_empty(rs)) {
    return al_append(al_reverse(prefix), al_list(al_cons(pn, pn)));
  } else {
    const auto hi = al_head(al_head(rs));
    const auto lo = al_tail(al_head(rs));
    if ((pn > hi) && (al_fx_sub(pn, hi) > int64_t{1})) {
      return al_append(al_reverse(prefix), al_cons(al_cons(pn, pn), rs));
    } else if ((pn > hi) && (al_fx_sub(pn, hi) == int64_t{1})) {
      return al_append(al_reverse(prefix), al_cons(al_cons(pn, lo), al_tail(rs)));
    } else if (pn >= lo) {
      return al_append(al_reverse(prefix), rs);
    } else if (al_fx_sub(lo, pn) == int64_t{1}) {
      const auto rest = al_tail(rs);
      if ((!al_list_empty(rest)) &&
        (pn > al_head(al_head(rest))) &&
        (al_fx_sub(pn, al_head(al_head(rest))) == int64_t{1})) {
        return al_append(al_reverse(prefix), al_cons(al_cons(hi, al_tail(al_head(rest))), al_tail(rest)));
      } else {
        return al_append(al_reverse(prefix), al_cons(al_cons(hi, pn), rest));
      }
    } else {
      return ranges_add_loop(al_tail(rs), pn, al_cons(al_head(rs), prefix));
    }
  }
}

/// Ranges after the first n (the ones take-ranges drops).
[[nodiscard]] std::vector<std::pair<int64_t, int64_t>> drop_ranges(std::vector<std::pair<int64_t, int64_t>> rs, int64_t n) {
  if (al_list_empty(rs) || (n <= int64_t{0})) {
    return rs;
  } else {
    return drop_ranges(al_tail(rs), al_fx_sub(n, int64_t{1}));
  }
}

/// True when pn was already received (duplicate suppression).
[[nodiscard]] bool ranges_has(std::vector<std::pair<int64_t, int64_t>> rs, int64_t pn) {
  if (al_list_empty(rs)) {
    return false;
  } else if ((pn <= al_head(al_head(rs))) && (pn >= al_tail(al_head(rs)))) {
    return true;
  } else {
    return ranges_has(al_tail(rs), pn);
  }
}

/// True when pn lies in one of the acknowledged ranges.
// local
[[nodiscard]] bool in_ranges(std::vector<std::pair<int64_t, int64_t>> rs, int64_t pn) {
  return ranges_has(rs, pn);
}

/// Most out-of-order chunks buffered per stream (legitimate 1000-byte framing of a 256 KiB window
/// needs about 262).
[[nodiscard]] int64_t stream_chunk_cap() {
  return int64_t{1024};
}

/// Most out-of-order CRYPTO chunks buffered per packet number space (a 64 KiB window of 900-byte
/// frames needs about 73).
[[nodiscard]] int64_t crypto_chunk_cap() {
  return int64_t{256};
}

/// Height of a chunk tree (0 when empty).
// local
[[nodiscard]] int64_t ck_height(ChunkTree ck) {
  const auto xar_m = ck;
  if (const auto* xar_v = std::get_if<CkNode>(&xar_m)) {
    const auto h = xar_v->h;
    return h;
  }
  return int64_t{0};
}

/// Number of chunks in a chunk tree, cached in every node so the chunk-cap check is O(1).
[[nodiscard]] int64_t ck_count(ChunkTree ck) {
  const auto xar_m = ck;
  if (const auto* xar_v = std::get_if<CkNode>(&xar_m)) {
    const auto n = xar_v->n;
    return n;
  }
  return int64_t{0};
}

/// Node over two subtrees with its cached height and chunk count.
// local
[[nodiscard]] ChunkTree ck_node(ChunkTree l, int64_t k, std::string v, ChunkTree r) {
  return CkNode{l, k, v, r, al_fx_add(int64_t{1}, imax(ck_height(l), ck_height(r))), al_fx_add(int64_t{1}, al_fx_add(ck_count(l), ck_count(r)))};
}

/// Node over subtrees whose heights differ by at most 2, rotated back into AVL balance.
// local
[[nodiscard]] ChunkTree ck_balance(ChunkTree l, int64_t k, std::string v, ChunkTree r) {
  const auto hl = ck_height(l);
  const auto hr = ck_height(r);
  if (hl > al_fx_add(hr, int64_t{1})) {
    const auto xar_m = l;
    if (const auto* xar_v = std::get_if<CkNode>(&xar_m)) {
      const auto ll = al_unbox(xar_v->l);
      const auto lk = xar_v->k;
      const auto lv = xar_v->v;
      const auto lr = al_unbox(xar_v->r);
      if (ck_height(ll) >= ck_height(lr)) {
        return ck_node(ll, lk, lv, ck_node(lr, k, v, r));
      } else {
        const auto xar_m_2 = lr;
        if (const auto* xar_v_2 = al_get_if<CkNode>(xar_m_2)) {
          const auto ml = al_unbox(xar_v_2->l);
          const auto mk = xar_v_2->k;
          const auto mv = xar_v_2->v;
          const auto mr = al_unbox(xar_v_2->r);
          return ck_node(ck_node(ll, lk, lv, ml), mk, mv, ck_node(mr, k, v, r));
        }
        return ck_node(l, k, v, r);
      }
    }
    return ck_node(l, k, v, r);
  } else if (hr > al_fx_add(hl, int64_t{1})) {
    const auto xar_m = r;
    if (const auto* xar_v = std::get_if<CkNode>(&xar_m)) {
      const auto rl = al_unbox(xar_v->l);
      const auto rk = xar_v->k;
      const auto rv = xar_v->v;
      const auto rr = al_unbox(xar_v->r);
      if (ck_height(rr) >= ck_height(rl)) {
        return ck_node(ck_node(l, k, v, rl), rk, rv, rr);
      } else {
        const auto xar_m_2 = rl;
        if (const auto* xar_v_2 = al_get_if<CkNode>(xar_m_2)) {
          const auto ml = al_unbox(xar_v_2->l);
          const auto mk = xar_v_2->k;
          const auto mv = xar_v_2->v;
          const auto mr = al_unbox(xar_v_2->r);
          return ck_node(ck_node(l, k, v, ml), mk, mv, ck_node(mr, rk, rv, rr));
        }
        return ck_node(l, k, v, r);
      }
    }
    return ck_node(l, k, v, r);
  } else {
    return ck_node(l, k, v, r);
  }
}

/// Insert the chunk v starting at k (replacing a chunk with an equal start).
// local
[[nodiscard]] ChunkTree ck_put(ChunkTree ck, int64_t k, std::string v) {
  const auto xar_m = ck;
  if (const auto* xar_v = std::get_if<CkNode>(&xar_m)) {
    const auto l = al_unbox(xar_v->l);
    const auto k0 = xar_v->k;
    const auto v0 = xar_v->v;
    const auto r = al_unbox(xar_v->r);
    if (k < k0) {
      return ck_balance(ck_put(l, k, v), k0, v0, r);
    } else if (k > k0) {
      return ck_balance(l, k0, v0, ck_put(r, k, v));
    } else {
      return ck_node(l, k, v, r);
    }
  }
  return ck_node(CkTip{}, k, v, CkTip{});
}

/// Lowest chunk as (start . data), or nil when the tree is empty.
// local
[[nodiscard]] std::optional<std::pair<int64_t, std::string>> ck_min(ChunkTree ck) {
  const auto xar_m = ck;
  if (const auto* xar_v = std::get_if<CkNode>(&xar_m)) {
    const auto l = al_unbox(xar_v->l);
    const auto k = xar_v->k;
    const auto v = xar_v->v;
    if (ck_count(l) == int64_t{0}) {
      return al_cons(k, v);
    } else {
      return ck_min(l);
    }
  }
  return std::nullopt;
}

/// Tree without its lowest chunk.
// local
[[nodiscard]] ChunkTree ck_drop_min(ChunkTree ck) {
  const auto xar_m = ck;
  if (const auto* xar_v = std::get_if<CkNode>(&xar_m)) {
    const auto l = al_unbox(xar_v->l);
    const auto k = xar_v->k;
    const auto v = xar_v->v;
    const auto r = al_unbox(xar_v->r);
    if (ck_count(l) == int64_t{0}) {
      return r;
    } else {
      return ck_balance(ck_drop_min(l), k, v, r);
    }
  }
  return ck;
}

/// Chunk with the greatest start at or below x as (start . data), else best.
// local
[[nodiscard]] std::optional<std::pair<int64_t, std::string>> ck_floor(ChunkTree ck, int64_t x, std::optional<std::pair<int64_t, std::string>> best) {
  const auto xar_m = ck;
  if (const auto* xar_v = std::get_if<CkNode>(&xar_m)) {
    const auto l = al_unbox(xar_v->l);
    const auto k = xar_v->k;
    const auto v = xar_v->v;
    const auto r = al_unbox(xar_v->r);
    if (k == x) {
      return al_cons(k, v);
    } else if (k < x) {
      return ck_floor(r, x, al_cons(k, v));
    } else {
      return ck_floor(l, x, best);
    }
  }
  return best;
}

/// Chunks starting in [lo, hi) as (start . data) in ascending start order, prepended to acc.
// local
[[nodiscard]] std::vector<std::pair<int64_t, std::string>> ck_range(ChunkTree ck, int64_t lo, int64_t hi, std::vector<std::pair<int64_t, std::string>> acc) {
  const auto xar_m = ck;
  if (const auto* xar_v = std::get_if<CkNode>(&xar_m)) {
    const auto l = al_unbox(xar_v->l);
    const auto k = xar_v->k;
    const auto v = xar_v->v;
    const auto r = al_unbox(xar_v->r);
    const auto acc1 = al_if((al_fx_add(k, int64_t{1}) < hi), [&]() { return ck_range(r, lo, hi, acc); }, [&]() { return acc; });
    const auto acc2 = al_if(((k >= lo) && (k < hi)), [&]() { return al_cons(al_cons(k, v), acc1); }, [&]() { return acc1; });
    if (k > lo) {
      return ck_range(l, lo, hi, acc2);
    } else {
      return acc2;
    }
  }
  return acc;
}

/// Total bytes buffered in a chunk tree.
[[nodiscard]] int64_t ck_bytes(ChunkTree ck) {
  const auto xar_m = ck;
  if (const auto* xar_v = std::get_if<CkNode>(&xar_m)) {
    const auto l = al_unbox(xar_v->l);
    const auto v = xar_v->v;
    const auto r = al_unbox(xar_v->r);
    return al_fx_add(al_len(v), al_fx_add(ck_bytes(l), ck_bytes(r)));
  }
  return int64_t{0};
}

/// Maximal sub-ranges of d (placed at off, ending at end) that the ascending buffered chunks cs leave
/// uncovered from a onward, prepended to acc.
// local
[[nodiscard]] std::vector<std::pair<int64_t, std::string>> gap_pieces(std::string d, int64_t off, int64_t end, int64_t a, std::vector<std::pair<int64_t, std::string>> cs, std::vector<std::pair<int64_t, std::string>> acc) {
  if (al_list_empty(cs)) {
    if (a < end) {
      return al_cons(al_cons(a, al_sub(d, al_fx_sub(a, off), al_fx_sub(end, off))), acc);
    } else {
      return acc;
    }
  } else {
    const auto k = al_head(al_head(cs));
    const auto acc1 = al_if((a < k), [&]() { return al_cons(al_cons(a, al_sub(d, al_fx_sub(a, off), al_fx_sub(k, off))), acc); }, [&]() { return acc; });
    return gap_pieces(
      d,
      off,
      end,
      imax(a, al_fx_add(k, al_len(al_tail(al_head(cs))))),
      al_tail(cs),
      acc1
    );
  }
}

/// Pieces of d at off that no buffered chunk covers yet. Only the chunk starting at or below off and the
/// chunks starting inside the frame can overlap it, so this costs O(log n) plus the overlapped chunks.
// local
[[nodiscard]] std::vector<std::pair<int64_t, std::string>> uncovered_pieces(ChunkTree ck, int64_t off, std::string d) {
  const auto end = al_fx_add(off, al_len(d));
  const auto p = ck_floor(ck, off, std::nullopt);
  const auto a = al_if(al_is_null(p), [&]() { return off; }, [&]() { return imax(off, al_fx_add(al_head(p), al_len(al_tail(p)))); });
  return gap_pieces(d, off, end, a, ck_range(ck, al_fx_add(off, int64_t{1}), end, {}), {});
}

/// Store disjoint pieces in the chunk tree.
// local
[[nodiscard]] ChunkTree put_pieces(ChunkTree ck, std::vector<std::pair<int64_t, std::string>> ps) {
  if (al_list_empty(ps)) {
    return ck;
  } else {
    return put_pieces(ck_put(ck, al_head(al_head(ps)), al_tail(al_head(ps))), al_tail(ps));
  }
}

/// Drop buffered chunks that start below end (newly covered by contiguous data), lowest first, returning
/// (chunks . tail) where tail is the part of the one chunk that may straddle end.
// local
[[nodiscard]] std::pair<ChunkTree, std::string> absorb(ChunkTree ck, int64_t end, std::string tail) {
  const auto m = ck_min(ck);
  if (al_is_null(m)) {
    return std::pair<ChunkTree, std::string>{ck, tail};
  } else {
    const auto k = al_head(m);
    const auto x = al_tail(m);
    if (k >= end) {
      return std::pair<ChunkTree, std::string>{ck, tail};
    } else {
      return absorb(
        ck_drop_min(ck),
        end,
        ((al_fx_add(k, al_len(x)) > end) ? al_str(al_sub(x, al_fx_sub(end, k), al_len(x))) : al_str(tail))
      );
    }
  }
}

/// Pull buffered chunks that start exactly at the contiguous offset rxo (chunks are disjoint and above rxo).
// local
[[nodiscard]] RxIns reasm_drain(ChunkTree ck, int64_t rxo, std::vector<std::string> acc) {
  const auto m = ck_min(ck);
  if (al_is_null(m)) {
    return make_rxins(ck, rxo, al_reverse(acc), true);
  } else if (!(al_head(m) == rxo)) {
    return make_rxins(ck, rxo, al_reverse(acc), true);
  } else {
    return reasm_drain(
      ck_drop_min(ck),
      al_fx_add(rxo, al_len(al_tail(m))),
      al_cons(al_tail(m), acc)
    );
  }
}

/// Insert data at off into a reassembly buffer whose contiguous prefix ends at rxo. Overlaps are
/// trimmed on insert so buffered bytes never exceed the receive window, and at most cap chunks are
/// held (ok nil when an insert would exceed it or off + len(d) would wrap past 2^60-1); empty data
/// is a no-op so it never replaces a buffered chunk or spends the chunk cap. The ordered chunk tree
/// keeps every frame, duplicates included, at O(log n) plus the chunks it overlaps, never a pass
/// over every buffered chunk.
[[nodiscard]] RxIns reasm_insert(ChunkTree chunks, int64_t rxo, int64_t off, std::string d, int64_t cap) {
  const auto dlen = al_len(d);
  if ((off < int64_t{0}) || (off > al_fx_sub(vlq_ceiling(), dlen))) {
    return make_rxins(chunks, rxo, nullptr, nullptr);
  } else {
    const auto end = al_fx_add(off, dlen);
    if ((dlen == int64_t{0}) || (end <= rxo)) {
      return make_rxins(chunks, rxo, nullptr, true);
    } else if (off <= rxo) {
      const auto head = al_sub(d, al_fx_sub(rxo, off), dlen);
      const auto ab = absorb(chunks, end, "");
      const auto first = al_if((al_len(al_tail(ab)) == int64_t{0}), [&]() { return al_list(head); }, [&]() { return al_list(al_tail(ab), head); });
      return reasm_drain(al_head(ab), al_fx_add(end, al_len(al_tail(ab))), first);
    } else {
      const auto ps = uncovered_pieces(chunks, off, d);
      if (al_list_empty(ps)) {
        return make_rxins(chunks, rxo, nullptr, true);
      } else if (al_fx_add(ck_count(chunks), al_len(ps)) > cap) {
        return make_rxins(chunks, rxo, nullptr, nullptr);
      } else {
        return make_rxins(put_pieces(chunks, ps), rxo, nullptr, true);
      }
    }
  }
}

/// Total length of byte chunks.
[[nodiscard]] int64_t chunks_len(std::vector<std::string> xs, int64_t acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return chunks_len(al_tail(xs), al_fx_add(acc, al_len(al_head(xs))));
  }
}

/// Prepend xs onto acc in reverse (pushes in-order chunks onto a reversed queue).
[[nodiscard]] std::vector<std::string> rev_onto(std::vector<std::string> xs, std::vector<std::string> acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return rev_onto(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Encode one integer transport parameter.
[[nodiscard]] std::string tp_int(int64_t id, int64_t v) {
  const auto e = vlq(v);
  return al_cat(vlq(id), vlq(al_len(e)), e);
}

/// Encode one byte-string transport parameter.
[[nodiscard]] std::string tp_bytes(int64_t id, std::string b) {
  return al_cat(vlq(id), vlq(al_len(b)), b);
}

/// Decode transport parameters into id -> raw value, rejecting duplicates and truncation.
[[nodiscard]] std::optional<std::unordered_map<int64_t, std::string>> decode_tp(std::string s, int64_t off, std::unordered_map<int64_t, std::string> acc) {
  if (off >= al_len(s)) {
    return acc;
  } else if (!(vlq_ok(s, off, al_len(s)))) {
    return std::nullopt;
  } else {
    const auto id = vlq_at(s, off);
    const auto rs = dec_lenbytes(s, al_fx_add(off, vlq_size_at(s, off)), al_len(s));
    if (al_is_null(rs) || al_has(acc, id)) {
      return std::nullopt;
    } else {
      return decode_tp(s, al_tail(rs), al_put(acc, id, al_head(rs)));
    }
  }
}

/// Integer transport parameter id, dflt when absent, or -1 when malformed.
// local
[[nodiscard]] int64_t tp_get(std::unordered_map<int64_t, std::string> m, int64_t id, int64_t dflt) {
  if (!(al_has(m, id))) {
    return dflt;
  } else {
    const auto raw = al_get(m, id);
    const auto r = vlq_decode(raw, int64_t{0});
    if ((!al_is_null(r)) && (al_tail(r) == al_len(raw))) {
      return al_head(r);
    } else {
      return int64_t{-1};
    }
  }
}

/// Stream-count transport parameter (initial_max_streams_bidi/uni) clamped to max-stream-count, dflt when
/// absent, or -1 when malformed or above the RFC 9000 Section 18.2 maximum 2^60.
// local
[[nodiscard]] int64_t tp_stream_count(std::unordered_map<int64_t, std::string> m, int64_t id, int64_t dflt) {
  if (!(al_has(m, id))) {
    return dflt;
  } else {
    const auto raw = al_get(m, id);
    const auto r = stream_count_at(raw, int64_t{0}, al_len(raw));
    if ((!al_is_null(r)) && (al_tail(r) == al_len(raw))) {
      return imin(al_head(r), max_stream_count());
    } else {
      return int64_t{-1};
    }
  }
}

/// Authenticate the peer's transport parameters (RFC 9000 Sections 7.3, 18.2) and fold its limits into fl,
/// or nil on any violation: a client must not send server-only parameters (0x00, 0x02, 0x0d, 0x10),
/// 0x02 (stateless_reset_token) must be 16 bytes, 0x0d (preferred_address) must be 41 + cid_len (cid_len <= 20),
/// and without Retry neither side sends 0x10.
[[nodiscard]] std::optional<QFlow> peer_tp_flow(std::unordered_map<int64_t, std::string> m, QFlow fl, bool client, std::string dcid, std::string odcid) {
  const auto idle = tp_get(m, int64_t{1}, int64_t{0});
  const auto udp = tp_get(m, int64_t{3}, int64_t{65527});
  const auto md = tp_get(m, int64_t{4}, int64_t{0});
  const auto bl = tp_get(m, int64_t{5}, int64_t{0});
  const auto br = tp_get(m, int64_t{6}, int64_t{0});
  const auto uni = tp_get(m, int64_t{7}, int64_t{0});
  const auto mb = tp_stream_count(m, int64_t{8}, int64_t{0});
  const auto mu = tp_stream_count(m, int64_t{9}, int64_t{0});
  const auto ade = tp_get(m, int64_t{10}, int64_t{3});
  const auto mad = tp_get(m, int64_t{11}, int64_t{25});
  const auto acl = tp_get(m, int64_t{14}, int64_t{2});
  const auto mig_bad = (al_has(m, int64_t{12}) && (!(al_len(al_get(m, int64_t{12})) == int64_t{0})));
  const auto srt_bad = (al_has(m, int64_t{2}) && (!(al_len(al_get(m, int64_t{2})) == int64_t{16})));
  const auto pa_bad = al_and(
    al_has(m, int64_t{13}),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto pa = al_get(m, int64_t{13});
        return al_or(
          (al_len(pa) < int64_t{41}),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto cl = al_at_c<24>(pa);
              return ((cl > int64_t{20}) || (!(al_len(pa) == al_fx_add(int64_t{41}, cl))));
            }();
          }
        );
      }();
    }
  );
  const auto cid_ok = (al_has(m, int64_t{15}) && al_equal(al_get(m, int64_t{15}), dcid));
  const auto odcid_ok = ((!client) || (al_has(m, int64_t{0}) && al_equal(al_get(m, int64_t{0}), odcid)));
  const auto role_ok = [&]() -> AlVal {
    if (client) {
      return (!(al_has(m, int64_t{16})));
    } else {
      return (!(al_has(m, int64_t{0}) ||
        al_has(m, int64_t{2}) ||
        al_has(m, int64_t{13}) ||
        al_has(m, int64_t{16})));
    }
  }();
  const auto bad = al_or(
    mig_bad,
    [&]() -> AlVal {
      return al_or(
        srt_bad,
        [&]() -> AlVal {
          return al_or(
            pa_bad,
            [&]() -> AlVal {
              return ((idle < int64_t{0}) ||
                (udp < int64_t{1200}) ||
                (md < int64_t{0}) ||
                (bl < int64_t{0}) ||
                (br < int64_t{0}) ||
                (uni < int64_t{0}) ||
                (mb < int64_t{0}) ||
                (mu < int64_t{0}) ||
                (ade < int64_t{0}) ||
                (ade > int64_t{20}) ||
                (mad < int64_t{0}) ||
                (mad >= int64_t{16384}) ||
                (acl < int64_t{2}));
            }
          );
        }
      );
    }
  );
  if (al_truthy(bad) || (!al_truthy(cid_ok)) || (!al_truthy(odcid_ok)) || (!al_truthy(role_ok))) {
    return std::nullopt;
  } else {
    return qflow_with_peer_max_udp(
      qflow_with_peer_no_mig(
        qflow_with_peer_acl(
          qflow_with_peer_max_uni(
            qflow_with_peer_max_bidi(
              qflow_with_peer_sd_uni(
                qflow_with_peer_sd_br(qflow_with_peer_sd_bl(qflow_with_peer_max_data(fl, md), bl), br),
                uni
              ),
              mb
            ),
            mu
          ),
          acl
        ),
        al_has(m, int64_t{12})
      ),
      imin(int64_t{1452}, udp)
    );
  }
}

/// Frame one handshake message as type, 24-bit length and body.
[[nodiscard]] std::string hs_wrap(int64_t mt, std::string body) {
  return al_cat(b1(mt), be24(al_len(body)), body);
}

/// TLS 1.3 handshake secrets (hs-secret c-hs s-hs) from the (EC)DHE secret and hello transcript hash; a 48-byte
/// hash selects the TLS_AES_256_GCM_SHA384 schedule (HKDF-SHA384, 48-byte secrets), any other SHA-256.
[[nodiscard]] std::vector<std::string> hs_secrets(std::string shared, std::string th) {
  const auto hl = ((al_len(th) == int64_t{48}) ? int64_t{48} : int64_t{32});
  const auto z = zeros(hl);
  const auto early = tc::hkdf_extract_h(hl, z, z);
  const auto hs = tc::hkdf_extract_h(hl, tc::derive_secret_h(hl, early, "derived", ""), shared);
  return std::vector<std::string>{
    hs,
    tc::hkdf_expand_label_h(hl, hs, "c hs traffic", th, hl),
    tc::hkdf_expand_label_h(hl, hs, "s hs traffic", th, hl),
  };
}

/// TLS 1.3 application secrets (c-ap . s-ap) from the handshake secret and full transcript hash (SHA-384 when the
/// hash is 48 bytes).
[[nodiscard]] std::pair<std::string, std::string> ap_secrets(std::string hs, std::string th) {
  const auto hl = ((al_len(th) == int64_t{48}) ? int64_t{48} : int64_t{32});
  const auto master = tc::hkdf_extract_h(hl, tc::derive_secret_h(hl, hs, "derived", ""), zeros(hl));
  return std::pair<std::string, std::string>{tc::hkdf_expand_label_h(hl, master, "c ap traffic", th, hl), tc::hkdf_expand_label_h(hl, master, "s ap traffic", th, hl)};
}

/// Finished verify_data: HMAC of the transcript hash under the finished key of base (HMAC-SHA384 for a 48-byte
/// SHA-384 traffic secret, else HMAC-SHA256).
[[nodiscard]] std::string finished_mac(std::string base, std::string th) {
  return tc::tls13_finished_verify(base, th);
}

/// TLS 1.3 CertificateVerify signed content for the server.
[[nodiscard]] std::string cv_content(std::string th) {
  return al_cat(rep_loop(int64_t{64}, " ", {}), "TLS 1.3, server CertificateVerify", b1(int64_t{0}), th);
}

/// Encode ALPN as a one-byte length prefix and the protocol name.
[[nodiscard]] std::string alpn_bytes(std::string alpn) {
  return al_cat(b1(al_len(alpn)), alpn);
}

/// Height of a sent-packet tree (0 when empty).
// local
template <typename F = AlVal>
[[nodiscard]] int64_t sn_height(SentTree<F> st) {
  const auto xar_m = st;
  if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
    const auto h = xar_v->h;
    return h;
  }
  return int64_t{0};
}

/// Number of in-flight packets in a sent-packet tree, cached in every node.
template <typename F = AlVal>
[[nodiscard]] int64_t sn_count(SentTree<F> st) {
  const auto xar_m = st;
  if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
    const auto n = xar_v->n;
    return n;
  }
  return int64_t{0};
}

/// Latest send time in a sent-packet tree, cached in every node; never below -1, the empty tree's value.
template <typename F = AlVal>
[[nodiscard]] int64_t sn_tmax(SentTree<F> st) {
  const auto xar_m = st;
  if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
    const auto tm = xar_v->tmax;
    return tm;
  }
  return int64_t{-1};
}

/// Node over two subtrees with its cached height, packet count and latest send time (at least -1). Reads
/// each child's cached fields with one match instead of six accessor calls: this is the SentTree hot path.
// local
template <typename F = AlVal>
[[nodiscard]] SentTree<F> sn_node(SentTree<F> l, QSent<F> p, SentTree<F> r) {
  const auto tp = p.time;
  const auto xar_m = l;
  if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
    const auto hl = xar_v->h;
    const auto nl = xar_v->n;
    const auto tl = xar_v->tmax;
    const auto t1 = al_if((tp > tl), [&]() { return tp; }, [&]() { return tl; });
    const auto xar_m_2 = r;
    if (const auto* xar_v_2 = std::get_if<SnNode<F>>(&xar_m_2)) {
      const auto hr = xar_v_2->h;
      const auto nr = xar_v_2->n;
      const auto tr = xar_v_2->tmax;
      return SnNode<F>{l, p, r, al_fx_add(int64_t{1}, al_if((hl > hr), [&]() { return hl; }, [&]() { return hr; })), al_fx_add(int64_t{1}, al_fx_add(nl, nr)), al_if((t1 > tr), [&]() { return t1; }, [&]() { return tr; })};
    }
    return SnNode<F>{l, p, r, al_fx_add(int64_t{1}, hl), al_fx_add(int64_t{1}, nl), t1};
  }
  const auto xar_m_2 = r;
  if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m_2)) {
    const auto hr = xar_v->h;
    const auto nr = xar_v->n;
    const auto tr = xar_v->tmax;
    return SnNode<F>{l, p, r, al_fx_add(int64_t{1}, hr), al_fx_add(int64_t{1}, nr), al_if((tp > tr), [&]() { return tp; }, [&]() { return tr; })};
  }
  return SnNode<F>{l, p, r, int64_t{1}, int64_t{1}, al_if((tp > int64_t{-1}), [&]() { return tp; }, [&]() { return int64_t{-1}; })};
}

/// Node over subtrees whose heights differ by at most 2, rotated back into AVL balance.
// local
template <typename F = AlVal>
[[nodiscard]] SentTree<F> sn_balance(SentTree<F> l, QSent<F> p, SentTree<F> r) {
  const auto hl = [&]() -> AlVal {
    const auto xar_m = l;
    if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
      const auto h = xar_v->h;
      return h;
    }
    return int64_t{0};
  }();
  const auto hr = [&]() -> AlVal {
    const auto xar_m = r;
    if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
      const auto h = xar_v->h;
      return h;
    }
    return int64_t{0};
  }();
  if (hl > al_fx_add(hr, int64_t{1})) {
    const auto xar_m = l;
    if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
      const auto ll = al_unbox(xar_v->l);
      const auto lp = xar_v->p;
      const auto lr = al_unbox(xar_v->r);
      if (sn_height(ll) >= sn_height(lr)) {
        return sn_node(ll, lp, sn_node(lr, p, r));
      } else {
        const auto xar_m_2 = lr;
        if (const auto* xar_v_2 = al_get_if<SnNode>(xar_m_2)) {
          const auto ml = al_unbox(xar_v_2->l);
          const auto mp = xar_v_2->p;
          const auto mr = al_unbox(xar_v_2->r);
          return sn_node(sn_node(ll, lp, ml), mp, sn_node(mr, p, r));
        }
        return sn_node(l, p, r);
      }
    }
    return sn_node(l, p, r);
  } else if (hr > al_fx_add(hl, int64_t{1})) {
    const auto xar_m = r;
    if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
      const auto rl = al_unbox(xar_v->l);
      const auto rp = xar_v->p;
      const auto rr = al_unbox(xar_v->r);
      if (sn_height(rr) >= sn_height(rl)) {
        return sn_node(sn_node(l, p, rl), rp, rr);
      } else {
        const auto xar_m_2 = rl;
        if (const auto* xar_v_2 = al_get_if<SnNode>(xar_m_2)) {
          const auto ml = al_unbox(xar_v_2->l);
          const auto mp = xar_v_2->p;
          const auto mr = al_unbox(xar_v_2->r);
          return sn_node(sn_node(l, p, ml), mp, sn_node(mr, rp, rr));
        }
        return sn_node(l, p, r);
      }
    }
    return sn_node(l, p, r);
  } else {
    return sn_node(l, p, r);
  }
}

/// Insert packet p (replacing an entry with the same packet number).
template <typename F = AlVal>
[[nodiscard]] SentTree<F> sn_put(SentTree<F> st, QSent<F> p) {
  const auto xar_m = st;
  if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
    const auto l = al_unbox(xar_v->l);
    const auto q = xar_v->p;
    const auto r = al_unbox(xar_v->r);
    if (p.pn < q.pn) {
      return sn_balance(sn_put(l, p), q, r);
    } else if (p.pn > q.pn) {
      return sn_balance(l, q, sn_put(r, p));
    } else {
      return sn_node(l, p, r);
    }
  }
  return sn_node(SnTip<AlVal>{}, p, SnTip<AlVal>{});
}

/// In-flight packet pn, or nil.
template <typename F = AlVal>
[[nodiscard]] std::optional<QSent<F>> sn_get(SentTree<F> st, int64_t pn) {
  const auto xar_m = st;
  if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
    const auto l = al_unbox(xar_v->l);
    const auto q = xar_v->p;
    const auto r = al_unbox(xar_v->r);
    if (pn < q.pn) {
      return sn_get(l, pn);
    } else if (pn > q.pn) {
      return sn_get(r, pn);
    } else {
      return q;
    }
  }
  return std::nullopt;
}

/// Oldest (lowest numbered) in-flight packet, or nil when the tree is empty.
template <typename F = AlVal>
[[nodiscard]] std::optional<QSent<F>> sn_min(SentTree<F> st) {
  const auto xar_m = st;
  if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
    const auto l = al_unbox(xar_v->l);
    const auto q = xar_v->p;
    if (sn_count(l) == int64_t{0}) {
      return q;
    } else {
      return sn_min(l);
    }
  }
  return std::nullopt;
}

/// Tree without its lowest numbered packet.
template <typename F = AlVal>
[[nodiscard]] SentTree<F> sn_drop_min(SentTree<F> st) {
  const auto xar_m = st;
  if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
    const auto l = al_unbox(xar_v->l);
    const auto q = xar_v->p;
    const auto r = al_unbox(xar_v->r);
    if (sn_count(l) == int64_t{0}) {
      return r;
    } else {
      return sn_balance(sn_drop_min(l), q, r);
    }
  }
  return st;
}

/// Tree without packet pn (unchanged when pn is not in flight).
template <typename F = AlVal>
[[nodiscard]] SentTree<F> sn_del(SentTree<F> st, int64_t pn) {
  const auto xar_m = st;
  if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
    const auto l = al_unbox(xar_v->l);
    const auto q = xar_v->p;
    const auto r = al_unbox(xar_v->r);
    if (pn < q.pn) {
      return sn_balance(sn_del(l, pn), q, r);
    } else if (pn > q.pn) {
      return sn_balance(l, q, sn_del(r, pn));
    } else {
      const auto m = sn_min(r);
      if (al_is_null(m)) {
        return l;
      } else {
        return sn_balance(l, m, sn_drop_min(r));
      }
    }
  }
  return st;
}

/// Join l, p and r, where every packet of l is numbered below p and every packet of r above it, into one
/// AVL tree in O(|height l - height r|) by descending the taller side's inner spine.
// local
template <typename F = AlVal>
[[nodiscard]] SentTree<F> sn_join3(SentTree<F> l, QSent<F> p, SentTree<F> r) {
  const auto hl = sn_height(l);
  const auto hr = sn_height(r);
  if (hl > al_fx_add(hr, int64_t{1})) {
    const auto xar_m = l;
    if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
      const auto ll = al_unbox(xar_v->l);
      const auto lp = xar_v->p;
      const auto lr = al_unbox(xar_v->r);
      return sn_balance(ll, lp, sn_join3(lr, p, r));
    }
    return sn_node(l, p, r);
  } else if (hr > al_fx_add(hl, int64_t{1})) {
    const auto xar_m = r;
    if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
      const auto rl = al_unbox(xar_v->l);
      const auto rp = xar_v->p;
      const auto rr = al_unbox(xar_v->r);
      return sn_balance(sn_join3(l, p, rl), rp, rr);
    }
    return sn_node(l, p, r);
  } else {
    return sn_node(l, p, r);
  }
}

/// Join two trees where every packet of l is numbered below every packet of r (r itself when l is empty, so the
/// right boundary of a cut stays O(log n)).
// local
template <typename F = AlVal>
[[nodiscard]] SentTree<F> sn_join2(SentTree<F> l, SentTree<F> r) {
  const auto xar_m = l;
  if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
    (void)xar_v;
    const auto m = sn_min(r);
    if (al_is_null(m)) {
      return l;
    } else {
      return sn_join3(l, m, sn_drop_min(r));
    }
  }
  return r;
}

/// Tree without packets numbered in [lo, hi], where every packet of st is numbered in [a, b]: a subtree inside the
/// range drops whole, so a range costs O(log n) rebuilds however many packets it removes (st itself when none).
// local
template <typename F = AlVal>
[[nodiscard]] SentTree<F> sn_cut(SentTree<F> st, int64_t lo, int64_t hi, int64_t a, int64_t b) {
  const auto xar_m = st;
  if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
    const auto l = al_unbox(xar_v->l);
    const auto q = xar_v->p;
    const auto r = al_unbox(xar_v->r);
    const auto k = q.pn;
    const auto lb = al_if((k > a), [&]() { return al_fx_sub(k, int64_t{1}); }, [&]() { return k; });
    const auto rb = al_if((k < b), [&]() { return al_fx_add(k, int64_t{1}); }, [&]() { return k; });
    if ((a >= lo) && (b <= hi)) {
      return SnTip<F>{};
    } else if (k < lo) {
      const auto r2 = sn_cut(r, lo, hi, rb, b);
      if (al_eq(r2, r)) {
        return st;
      } else {
        return sn_join3(l, q, r2);
      }
    } else if (k > hi) {
      const auto l2 = sn_cut(l, lo, hi, a, lb);
      if (al_eq(l2, l)) {
        return st;
      } else {
        return sn_join3(l2, q, r);
      }
    } else {
      return sn_join2(sn_cut(l, lo, hi, a, lb), sn_cut(r, lo, hi, rb, b));
    }
  }
  return st;
}

/// Tree without every packet that any (hi . lo) range of rs acknowledges: exactly the packets acked-packets
/// returns for rs, removed one range at a time instead of one O(log n) delete per acknowledged packet.
template <typename F = AlVal>
[[nodiscard]] SentTree<F> sn_del_acked(SentTree<F> st, std::vector<std::pair<int64_t, int64_t>> rs) {
  if (al_list_empty(rs)) {
    return st;
  } else {
    return sn_del_acked(
      sn_cut(
        st,
        al_tail(al_head(rs)),
        al_head(al_head(rs)),
        int64_t{-1152921504606846976LL},
        int64_t{1152921504606846975LL}
      ),
      al_tail(rs)
    );
  }
}

/// Packets numbered in [lo, hi] in descending packet number order, prepended to acc: O(log n) plus the
/// packets returned.
template <typename F = AlVal>
[[nodiscard]] std::vector<QSent<F>> sn_range_desc(SentTree<F> st, int64_t lo, int64_t hi, std::vector<QSent<F>> acc) {
  const auto xar_m = st;
  if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
    const auto l = al_unbox(xar_v->l);
    const auto q = xar_v->p;
    const auto r = al_unbox(xar_v->r);
    const auto k = q.pn;
    const auto acc1 = al_if((k > lo), [&]() { return sn_range_desc(l, lo, hi, acc); }, [&]() { return acc; });
    const auto acc2 = al_if(((k >= lo) && (k <= hi)), [&]() { return al_cons(q, acc1); }, [&]() { return acc1; });
    if (k < hi) {
      return sn_range_desc(r, lo, hi, acc2);
    } else {
      return acc2;
    }
  }
  return acc;
}

/// Every in-flight packet in descending packet number order, prepended to acc.
template <typename F = AlVal>
[[nodiscard]] std::vector<QSent<F>> sn_all(SentTree<F> st, std::vector<QSent<F>> acc) {
  const auto xar_m = st;
  if (const auto* xar_v = std::get_if<SnNode<F>>(&xar_m)) {
    const auto l = al_unbox(xar_v->l);
    const auto q = xar_v->p;
    const auto r = al_unbox(xar_v->r);
    return sn_all(r, al_cons(q, sn_all(l, acc)));
  }
  return acc;
}

/// Time-threshold loss delay: 9/8 of the larger RTT estimate without 61-bit multiply or add wrap, at least 1 ms.
[[nodiscard]] int64_t loss_delay(QCong cc) {
  const auto r = imax(int64_t{0}, imax(cc.srtt, cc.latest));
  return imax(int64_t{1000000}, fx_sat_add(r, al_fx_div(r, int64_t{8})));
}

/// Probe timeout period for space i, before exponential backoff (saturating 61-bit ns math).
[[nodiscard]] int64_t pto_period(QCong cc, int64_t i) {
  return fx_sat_add(
    imax(int64_t{0}, cc.srtt),
    fx_sat_add(
      imax(fx_sat_mul_pos(int64_t{4}, imax(int64_t{0}, cc.rttvar)), int64_t{1000000}),
      ((i == int64_t{2}) ? int64_t{5000000} : int64_t{0})
    )
  );
}

/// Fold an RTT sample into the smoothed estimates (RFC 9002 Section 5.3) without 61-bit multiply wrap.
[[nodiscard]] QCong rtt_update(QCong cc, int64_t sample) {
  const auto s = imax(sample, int64_t{1000});
  if (cc.latest == int64_t{0}) {
    return qcong_with_latest(
      qcong_with_rttvar(qcong_with_srtt(cc, s), al_fx_div(s, int64_t{2})),
      s
    );
  } else {
    const auto srtt = cc.srtt;
    const auto rv = cc.rttvar;
    const auto diff = al_if((srtt >= s), [&]() { return al_fx_sub(srtt, s); }, [&]() { return al_fx_sub(s, srtt); });
    const auto rv34 = al_fx_add(al_fx_mul(al_fx_div(rv, int64_t{4}), int64_t{3}), al_fx_div(al_fx_mul((rv & int64_t{3}), int64_t{3}), int64_t{4}));
    const auto var = al_fx_add(rv34, al_fx_div(diff, int64_t{4}));
    const auto sr78 = al_fx_add(al_fx_mul(al_fx_div(srtt, int64_t{8}), int64_t{7}), al_fx_div(al_fx_mul((srtt & int64_t{7}), int64_t{7}), int64_t{8}));
    return qcong_with_latest(
      qcong_with_rttvar(qcong_with_srtt(cc, al_fx_add(sr78, al_fx_div(s, int64_t{8}))), var),
      s
    );
  }
}

/// NewReno growth for one acknowledged packet: slow start below ssthresh, else congestion avoidance.
template <typename F = AlVal>
[[nodiscard]] QCong cc_on_ack(QCong cc, QSent<F> p) {
  const auto sz = imax(int64_t{0}, p.size);
  const auto cw = imax(int64_t{1}, cc.cwnd);
  const auto bif = qcong_with_bif(cc, imax(int64_t{0}, fx_sat_sub(cc.bif, sz)));
  if (p.time <= cc.recovery) {
    return bif;
  } else if (cc.cwnd < cc.ssthresh) {
    return qcong_with_cwnd(bif, fx_sat_add(cw, sz));
  } else {
    const auto inc = al_if((sz <= al_fx_div(int64_t{1152921504606846975LL}, int64_t{1200})), [&]() { return al_fx_div(al_fx_mul(int64_t{1200}, sz), cw); }, [&]() { return fx_sat_mul_pos(int64_t{1200}, al_fx_div(sz, cw)); });
    return qcong_with_cwnd(bif, fx_sat_add(cw, imax(int64_t{1}, inc)));
  }
}

/// NewReno congestion event: halve the window once per recovery period.
[[nodiscard]] QCong cc_on_loss(QCong cc, int64_t sent_time, int64_t now) {
  if (sent_time <= cc.recovery) {
    return cc;
  } else {
    const auto half = imax(int64_t{2400}, al_fx_div(cc.cwnd, int64_t{2}));
    return qcong_with_cwnd(qcong_with_ssthresh(qcong_with_recovery(cc, now), half), half);
  }
}

/// True when every range of rs is non-empty and lies strictly below the range before it, as in every
/// decoded ACK frame, so no packet number falls in two ranges.
// local
[[nodiscard]] bool ranges_descending(std::vector<std::pair<int64_t, int64_t>> rs) {
  if (al_list_empty(rs)) {
    return true;
  } else {
    return ranges_desc_loop(al_tail(rs), al_head(rs));
  }
}

/// ranges-descending step: prev is the range before rs.
// local
[[nodiscard]] bool ranges_desc_loop(std::vector<std::pair<int64_t, int64_t>> rs, std::pair<int64_t, int64_t> prev) {
  if (al_tail(prev) > al_head(prev)) {
    return false;
  } else if (al_list_empty(rs)) {
    return true;
  } else if (al_head(al_head(rs)) >= al_tail(prev)) {
    return false;
  } else {
    return ranges_desc_loop(al_tail(rs), al_head(rs));
  }
}

/// In-flight packets of ps (ascending) inside any range of rs, prepended to acc (so in descending order).
// local
template <typename F = AlVal>
[[nodiscard]] std::vector<QSent<F>> acked_scan(std::vector<QSent<F>> ps, std::vector<std::pair<int64_t, int64_t>> rs, std::vector<QSent<F>> acc) {
  if (al_list_empty(ps)) {
    return acc;
  } else {
    return acked_scan(
      al_tail(ps),
      rs,
      al_if(in_ranges(rs, al_head(ps).pn), [&]() { return al_cons(al_head(ps), acc); }, [&]() { return acc; })
    );
  }
}

/// In-flight packets of the ascending disjoint ranges rs, each range prepended to acc in descending order.
// local
template <typename F = AlVal>
[[nodiscard]] std::vector<QSent<F>> acked_ranges_loop(SentTree<F> sent, std::vector<std::pair<int64_t, int64_t>> rs, std::vector<QSent<F>> acc) {
  if (al_list_empty(rs)) {
    return acc;
  } else {
    return acked_ranges_loop(
      sent,
      al_tail(rs),
      sn_range_desc(sent, al_tail(al_head(rs)), al_head(al_head(rs)), acc)
    );
  }
}

/// In-flight packets the ACK ranges cover, in descending packet number order. Decoded ranges are disjoint
/// and descending, so each costs one O(log n) range query plus the packets it acknowledges, never a pass
/// over every packet in flight; any other range list (built only by local callers) is scanned in full.
template <typename F = AlVal>
[[nodiscard]] std::vector<QSent<F>> acked_packets(SentTree<F> sent, std::vector<std::pair<int64_t, int64_t>> rs) {
  if (ranges_descending(rs)) {
    return acked_ranges_loop(sent, al_reverse(rs), {});
  } else {
    return acked_scan(al_reverse(sn_all(sent, {})), rs, {});
  }
}

/// Packets of ps (in flight, numbered below la, descending) that cross the packet or time threshold, in
/// the same order.
template <typename F = AlVal>
[[nodiscard]] std::vector<QSent<F>> lost_packets(std::vector<QSent<F>> ps, int64_t la, int64_t cutoff, std::vector<QSent<F>> acc) {
  if (al_list_empty(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return lost_packets(
      al_tail(ps),
      la,
      cutoff,
      al_if(((al_fx_sub(la, p.pn) >= int64_t{3}) || (p.time <= cutoff)), [&]() { return al_cons(p, acc); }, [&]() { return acc; })
    );
  }
}

/// Earliest non-negative deadline of ps (send time plus delay, saturating), else best.
template <typename F = AlVal>
[[nodiscard]] int64_t loss_deadline_loop(std::vector<QSent<F>> ps, int64_t delay, int64_t best) {
  if (al_list_empty(ps)) {
    return best;
  } else {
    const auto dl = fx_sat_add(al_head(ps).time, imax(int64_t{0}, delay));
    return loss_deadline_loop(
      al_tail(ps),
      delay,
      al_if(((dl >= int64_t{0}) && ((best < int64_t{0}) || (dl < best))), [&]() { return dl; }, [&]() { return best; })
    );
  }
}

/// Minimum of two deadlines where -1 means none.
[[nodiscard]] int64_t dl_min(int64_t a, int64_t b) {
  if (a < int64_t{0}) {
    return b;
  } else if (b < int64_t{0}) {
    return a;
  } else if (a < b) {
    return a;
  } else {
    return b;
  }
}

/// True for unidirectional stream ids.
[[nodiscard]] bool uni_sid(int64_t sid) {
  return ((sid & int64_t{2}) == int64_t{2});
}

/// True when a stream has bytes or a FIN waiting to be sent.
[[nodiscard]] bool stream_sendable(QStream st) {
  return ((!al_truthy(st.tx_reset)) &&
    ((st.tx_unsent > int64_t{0}) || (al_truthy(st.tx_fin) && (!al_truthy(st.tx_fin_sent)))));
}

/// True once every queued byte and the FIN have been sent (RFC 9000 Section 3.1 "Data Sent" or later).
[[nodiscard]] bool stream_tx_done(QStream st) {
  return (al_truthy(st.tx_fin_sent) && (st.tx_unsent == int64_t{0}));
}

/// Remove sid from a pending accept queue, so a collected stream never stays queued and the queue
/// stays bounded by the live stream map (itself bounded by MAX_STREAMS).
[[nodiscard]] std::vector<int64_t> drop_sid(std::vector<int64_t> xs, int64_t sid, std::vector<int64_t> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else if (al_head(xs) == sid) {
    return drop_sid(al_tail(xs), sid, acc);
  } else {
    return drop_sid(al_tail(xs), sid, al_cons(al_head(xs), acc));
  }
}

/// Most PATH_RESPONSE frames queued at once; further PATH_CHALLENGEs are dropped until one is sent.
[[nodiscard]] int64_t max_path_resps() {
  return int64_t{8};
}

/// Sum of the packet numbers of ps.
template <typename F = AlVal>
[[nodiscard]] int64_t pn_sum(std::vector<QSent<F>> ps, int64_t acc) {
  if (al_list_empty(ps)) {
    return acc;
  } else {
    return pn_sum(al_tail(ps), al_fx_add(acc, al_head(ps).pn));
  }
}

/// Largest protected packet the send path builds (padded Initial with a 20-byte DCID), used to keep
/// the anti-amplification check conservative.
[[nodiscard]] int64_t max_pkt() {
  return int64_t{1300};
}

/// Absolute deadline tmo milliseconds after now (saturates at 2^60 - 1 instead of wrapping).
[[nodiscard]] int64_t deadline_after(int64_t now, int64_t tmo) {
  return fx_sat_add(now, fx_sat_mul_pos(imax(int64_t{0}, tmo), int64_t{1000000}));
}

/// Most concurrently live server connections per listener.
[[nodiscard]] int64_t max_server_conns() {
  return int64_t{512};
}

/// Destination connection ID of a datagram's first packet, or "".
[[nodiscard]] std::string dgram_dcid(std::string d) {
  if (al_len(d) < int64_t{9}) {
    return "";
  } else if ((al_at_c<0>(d) & int64_t{128}) == int64_t{0}) {
    return al_sub(d, int64_t{1}, int64_t{9});
  } else if (al_fx_add(int64_t{6}, al_at_c<5>(d)) > al_len(d)) {
    return "";
  } else {
    return al_sub(d, int64_t{6}, al_fx_add(int64_t{6}, al_at_c<5>(d)));
  }
}

/// Unique tag for correlating one call with its reply.
// effects: !io
[[nodiscard]] int64_t call_tag() {
  return al_sys_time_ns();
}

/// Minimal encoded size of v in bytes (1, 2, 4 or 8).
[[nodiscard]] int64_t vlq_len(int64_t v) {
  if (v < int64_t{64}) {
    return int64_t{1};
  } else if (v < int64_t{16384}) {
    return int64_t{2};
  } else if (v < int64_t{1073741824}) {
    return int64_t{4};
  } else {
    return int64_t{8};
  }
}

/// Decode a minimally encoded varint at off as (value . next-offset), or nil.
[[nodiscard]] std::optional<std::pair<int64_t, int64_t>> vlq_decode_min(std::string s, int64_t off) {
  if (vlq_ok(s, off, al_len(s)) && (vlq_size_at(s, off) == vlq_len(vlq_at(s, off)))) {
    return al_cons(vlq_at(s, off), al_fx_add(off, vlq_size_at(s, off)));
  } else {
    return std::nullopt;
  }
}

/// Bytes needed to encode pn so the peer can recover it given our largest acknowledged packet.
[[nodiscard]] int64_t pn_encode_len(int64_t pn, int64_t largest_acked) {
  const auto num = al_if((largest_acked < int64_t{0}), [&]() { return fx_sat_add(imax(int64_t{0}, pn), int64_t{1}); }, [&]() { return imax(int64_t{0}, fx_sat_sub(pn, largest_acked)); });
  if (num < int64_t{128}) {
    return int64_t{1};
  } else if (num < int64_t{32768}) {
    return int64_t{2};
  } else if (num < int64_t{8388608}) {
    return int64_t{3};
  } else {
    return int64_t{4};
  }
}

/// Recover a full packet number from its truncated nbits encoding (RFC 9000 Appendix A.3).
[[nodiscard]] int64_t pn_decode(int64_t largest, int64_t truncated, int64_t nbits) {
  const auto expected = [&]() -> AlVal {
    if (largest < int64_t{0}) {
      return int64_t{0};
    } else if (largest >= vlq_ceiling()) {
      return vlq_ceiling();
    } else {
      return al_fx_add(largest, int64_t{1});
    }
  }();
  const auto win = al_shl(int64_t{1}, imax(int64_t{1}, imin(int64_t{32}, nbits)));
  const auto hwin = al_shr(win, int64_t{1});
  const auto mask = al_fx_sub(win, int64_t{1});
  const auto cand = (al_fx_sub(expected, (expected & mask)) | (truncated & mask));
  if ((cand <= al_fx_sub(expected, hwin)) && (cand < al_fx_sub(vlq_ceiling(), win))) {
    return al_fx_add(cand, win);
  } else if ((al_fx_sub(cand, hwin) > expected) && (cand >= win)) {
    return al_fx_sub(cand, win);
  } else {
    return cand;
  }
}

/// Record pn in the received ranges (keeping the 32 most recent) and raise the replay floor past evicted ranges.
[[nodiscard]] std::pair<std::vector<std::pair<int64_t, int64_t>>, int64_t> pn_window_add(std::vector<std::pair<int64_t, int64_t>> rs, int64_t floor, int64_t pn) {
  const auto all = ranges_add_loop(rs, pn, {});
  const auto gone = drop_ranges(all, int64_t{32});
  return std::pair<std::vector<std::pair<int64_t, int64_t>>, int64_t>{take_ranges(all, int64_t{32}, {}), al_if(al_list_empty(gone), [&]() { return floor; }, [&]() { return imax(floor, al_fx_add(al_head(al_head(gone)), int64_t{1})); })};
}

/// True when pn was already received or lies below the replay floor.
[[nodiscard]] bool pn_window_dup(std::vector<std::pair<int64_t, int64_t>> rs, int64_t floor, int64_t pn) {
  return ((pn < floor) || ranges_has(rs, pn));
}

/// Parse the invariant and version 1 header fields of the first packet in s.
[[nodiscard]] std::optional<HdrRaw> parse_hdr_raw(std::string s, int64_t short_dcid_len) {
  const auto n = al_len(s);
  if (n < int64_t{1}) {
    return std::nullopt;
  } else if ((al_at_c<0>(s) & int64_t{64}) == int64_t{0}) {
    return std::nullopt;
  } else if ((al_at_c<0>(s) & int64_t{128}) == int64_t{0}) {
    if ((short_dcid_len < int64_t{0}) ||
      (short_dcid_len > int64_t{20}) ||
      (n < al_fx_add(int64_t{1}, short_dcid_len))) {
      return std::nullopt;
    } else {
      return make_hdrraw(
        nullptr,
        int64_t{3},
        al_sub(s, int64_t{1}, al_fx_add(int64_t{1}, short_dcid_len)),
        "",
        "",
        al_fx_add(int64_t{1}, short_dcid_len),
        n
      );
    }
  } else if ((n < int64_t{7}) || (!(rd32(s, int64_t{1}) == int64_t{1}))) {
    return std::nullopt;
  } else {
    const auto ptype = (al_shr(al_at_c<0>(s), int64_t{4}) & int64_t{3});
    const auto dl = al_at_c<5>(s);
    const auto p1 = al_fx_add(int64_t{6}, dl);
    if ((dl > int64_t{20}) || (p1 >= n) || (ptype == int64_t{3})) {
      return std::nullopt;
    } else {
      const auto sl = al_at(s, p1);
      const auto p2 = al_fx_add(al_fx_add(p1, int64_t{1}), sl);
      if ((sl > int64_t{20}) || (p2 > n)) {
        return std::nullopt;
      } else {
        const auto tk = al_if((ptype == int64_t{0}), [&]() { return dec_lenbytes(s, p2, n); }, [&]() { return al_cons("", p2); });
        if (al_is_null(tk) || (!(vlq_ok(s, al_tail(tk), n)))) {
          return std::nullopt;
        } else {
          const auto plen = vlq_at(s, al_tail(tk));
          const auto pnoff = al_fx_add(al_tail(tk), vlq_size_at(s, al_tail(tk)));
          if ((plen < int64_t{0}) || (plen > al_fx_sub(n, pnoff))) {
            return std::nullopt;
          } else {
            return make_hdrraw(
              true,
              ptype,
              al_sub(s, int64_t{6}, p1),
              al_sub(s, al_fx_add(p1, int64_t{1}), p2),
              al_head(tk),
              pnoff,
              al_fx_add(pnoff, plen)
            );
          }
        }
      }
    }
  }
}

/// Keys of map m whose value equals target.
template <typename V = AlVal>
[[nodiscard]] std::vector<std::string> map_keys_for(std::unordered_map<std::string, V> m, std::vector<std::string> ks, V target, std::vector<std::string> acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else if (al_equal(al_get(m, al_head(ks)), target)) {
    return map_keys_for(m, al_tail(ks), target, al_cons(al_head(ks), acc));
  } else {
    return map_keys_for(m, al_tail(ks), target, acc);
  }
}

/// Remove all entries equal to target from xs, preserving order.
template <typename V = AlVal>
[[nodiscard]] std::vector<V> list_drop_eq(std::vector<V> xs, V target, std::vector<V> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(xs), target)) {
    return list_drop_eq(al_tail(xs), target, acc);
  } else {
    return list_drop_eq(al_tail(xs), target, al_cons(al_head(xs), acc));
  }
}

/// Delete every key in ks from map m.
template <typename V = AlVal>
[[nodiscard]] std::unordered_map<std::string, V> map_del_keys(std::unordered_map<std::string, V> m, std::vector<std::string> ks) {
  if (al_list_empty(ks)) {
    return m;
  } else {
    return map_del_keys(
      al_if(al_has(m, al_head(ks)), [&]() { return al_del(m, al_head(ks)); }, [&]() { return m; }),
      al_tail(ks)
    );
  }
}

/// Associate every key in ks with val in map m.
template <typename V = AlVal>
[[nodiscard]] std::unordered_map<std::string, V> map_put_val(std::unordered_map<std::string, V> m, std::vector<std::string> ks, V val) {
  if (al_list_empty(ks)) {
    return m;
  } else {
    return map_put_val(al_put(m, al_head(ks), val), al_tail(ks), val);
  }
}

/// Decode an ACK frame body into ((delay . ranges) . next-offset), or nil.
[[nodiscard]] std::optional<std::pair<std::pair<int64_t, std::vector<std::pair<int64_t, int64_t>>>, int64_t>> dec_ack_raw(std::string s, int64_t p, int64_t end, bool ecn) {
  const auto r = vlqs(s, p, end, int64_t{4}, {});
  if (al_is_null(r)) {
    return std::nullopt;
  } else {
    const auto vs = al_head(r);
    const auto largest = al_nth(int64_t{0}, vs);
    const auto delay = al_nth(int64_t{1}, vs);
    const auto cnt = al_nth(int64_t{2}, vs);
    const auto first = al_nth(int64_t{3}, vs);
    if ((first > largest) || (cnt > int64_t{256})) {
      return std::nullopt;
    } else {
      const auto rr = dec_ack_ranges(s, al_tail(r), end, cnt, al_fx_sub(largest, first), {});
      if (al_is_null(rr)) {
        return std::nullopt;
      } else {
        const auto after = al_if(ecn, [&]() { return vlqs(s, al_tail(rr), end, int64_t{3}, {}); }, [&]() { return al_cons(nullptr, al_tail(rr)); });
        if (al_is_null(after)) {
          return std::nullopt;
        } else {
          return al_cons(al_cons(delay, al_cons(al_cons(largest, al_fx_sub(largest, first)), al_head(rr))), al_tail(after));
        }
      }
    }
  }
}

/// Decode a STREAM frame body into (((sid . off) . (data . fin)) . next-offset), or nil.
[[nodiscard]] std::optional<std::pair<std::pair<std::pair<int64_t, int64_t>, std::pair<std::string, bool>>, int64_t>> dec_stream_raw(std::string s, int64_t p, int64_t end, int64_t ft) {
  if (!(vlq_ok(s, p, end))) {
    return std::nullopt;
  } else {
    const auto sid = vlq_at(s, p);
    const auto p1 = al_fx_add(p, vlq_size_at(s, p));
    const auto has_off = ((ft & int64_t{4}) == int64_t{4});
    const auto has_len = ((ft & int64_t{2}) == int64_t{2});
    if (al_truthy(has_off) && (!(vlq_ok(s, p1, end)))) {
      return std::nullopt;
    } else {
      const auto off = al_if(al_truthy(has_off), [&]() { return vlq_at(s, p1); }, [&]() { return int64_t{0}; });
      const auto p2 = al_if(al_truthy(has_off), [&]() { return al_fx_add(p1, vlq_size_at(s, p1)); }, [&]() { return p1; });
      if (al_truthy(has_len) && (!(vlq_ok(s, p2, end)))) {
        return std::nullopt;
      } else {
        const auto n = al_if(al_truthy(has_len), [&]() { return vlq_at(s, p2); }, [&]() { return al_fx_sub(end, p2); });
        const auto p3 = al_if(al_truthy(has_len), [&]() { return al_fx_add(p2, vlq_size_at(s, p2)); }, [&]() { return p2; });
        if ((n < int64_t{0}) || (n > al_fx_sub(end, p3)) || (off > al_fx_sub(vlq_ceiling(), n))) {
          return std::nullopt;
        } else {
          return al_cons(al_cons(al_cons(sid, off), al_cons(al_sub(s, p3, al_fx_add(p3, n)), ((ft & int64_t{1}) == int64_t{1}))), al_fx_add(p3, n));
        }
      }
    }
  }
}

/// Decode a CONNECTION_CLOSE body into (((code . ftype) . reason) . next-offset), or nil.
[[nodiscard]] std::optional<std::pair<std::pair<std::pair<int64_t, int64_t>, std::string>, int64_t>> dec_close_raw(std::string s, int64_t p, int64_t end, bool app) {
  const auto r = vlqs(s, p, end, (app ? int64_t{1} : int64_t{2}), {});
  if (al_is_null(r)) {
    return std::nullopt;
  } else {
    const auto rs = dec_lenbytes(s, al_tail(r), end);
    if (al_is_null(rs)) {
      return std::nullopt;
    } else {
      return al_cons(al_cons(al_cons(al_nth(int64_t{0}, al_head(r)), al_if(app, [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{1}, al_head(r)); })), al_head(rs)), al_tail(rs));
    }
  }
}

/// Decode a NEW_CONNECTION_ID (0x18) frame body into ((seq . retire) . ((cid . token) . next)), or nil.
/// Enforces RFC 9000 Section 19.15: seq >= 1, 0 <= retire_prior_to <= seq, 1 <= cid_len <= 20, 16-byte token.
[[nodiscard]] std::optional<std::pair<std::pair<int64_t, int64_t>, std::pair<std::pair<std::string, std::string>, int64_t>>> dec_new_cid_raw(std::string s, int64_t p, int64_t end) {
  const auto r = vlqs(s, p, end, int64_t{2}, {});
  if (al_is_null(r) || (al_tail(r) >= end)) {
    return std::nullopt;
  } else {
    const auto seq = al_nth(int64_t{0}, al_head(r));
    const auto ret = al_nth(int64_t{1}, al_head(r));
    const auto q = al_tail(r);
    const auto cl = al_at(s, q);
    const auto c0 = al_fx_add(q, int64_t{1});
    const auto c1 = al_fx_add(c0, cl);
    const auto nxt = al_fx_add(c1, int64_t{16});
    if ((seq < int64_t{1}) ||
      (ret < int64_t{0}) ||
      (ret > seq) ||
      (cl < int64_t{1}) ||
      (cl > int64_t{20}) ||
      (nxt > end)) {
      return std::nullopt;
    } else {
      return al_cons(al_cons(seq, ret), al_cons(al_cons(al_sub(s, c0, c1), al_sub(s, c1, nxt)), nxt));
    }
  }
}

/// Sum (buffered-bytes chunk-count contiguous-offset) over streams in map m.
[[nodiscard]] std::vector<int64_t> stream_totals_map(std::unordered_map<int64_t, QStream> m, std::vector<int64_t> ks, int64_t b, int64_t n, int64_t off) {
  if (al_list_empty(ks)) {
    return std::vector<int64_t>{b, n, off};
  } else {
    const auto st = al_get(m, al_head(ks));
    const auto ch = st.rx_chunks;
    return stream_totals_map(
      m,
      al_tail(ks),
      al_fx_add(b, ck_bytes(ch)),
      al_fx_add(n, ck_count(ch)),
      al_fx_add(off, st.rx_off)
    );
  }
}

/// Receive limit consumed + w, capped at the varint ceiling 2^60-1 instead of wrapping past it.
[[nodiscard]] int64_t window_end(int64_t consumed, int64_t w) {
  const auto c = imax(int64_t{0}, consumed);
  const auto win = imax(int64_t{0}, w);
  if (win > al_fx_sub(vlq_ceiling(), c)) {
    return vlq_ceiling();
  } else {
    return al_fx_add(c, win);
  }
}

/// Encode standard RFC 9000 Section 18 transport parameters (active_connection_id_limit = 4, optional 0x0c).
[[nodiscard]] std::string encode_tp_raw(bool client, std::string odcid, std::string scid, int64_t idle_ms, int64_t max_data, int64_t msd, int64_t ms, bool no_mig) {
  return al_cat(al_if(client, [&]() { return ""; }, [&]() { return tp_bytes(int64_t{0}, odcid); }), tp_int(int64_t{1}, idle_ms), tp_int(int64_t{3}, int64_t{1452}), tp_int(int64_t{4}, max_data), tp_int(int64_t{5}, msd), tp_int(int64_t{6}, msd), tp_int(int64_t{7}, msd), tp_int(int64_t{8}, ms), tp_int(int64_t{9}, ms), tp_int(int64_t{10}, int64_t{3}), tp_int(int64_t{11}, int64_t{25}), al_if(no_mig, [&]() { return tp_bytes(int64_t{12}, ""); }, [&]() { return ""; }), tp_int(int64_t{14}, int64_t{4}), tp_bytes(int64_t{15}, scid));
}

/// Apply one STREAM frame to an existing stream with flow-control, final-size and reassembly checks.
[[nodiscard]] StreamRxRes stream_rx_step(QStream st, QFlow fl, int64_t off, std::string d, bool fin) {
  const auto sid = st.id;
  const auto rxfin = st.rx_fin;
  const auto high = st.rx_high;
  const auto end = al_if(((off < int64_t{0}) || (off > al_fx_sub(st.rx_max, al_len(d)))), [&]() { return int64_t{-1}; }, [&]() { return al_fx_add(off, al_len(d)); });
  if (off < int64_t{0}) {
    return make_streamrxres(int64_t{7}, "negative STREAM offset", st, fl);
  } else if ((st.rx_reset >= int64_t{0}) && (off > al_fx_sub(rxfin, al_len(d)))) {
    return make_streamrxres(int64_t{6}, "data beyond reset final size", st, fl);
  } else if ((st.rx_reset >= int64_t{0}) && fin && (!(al_fx_add(off, al_len(d)) == rxfin))) {
    return make_streamrxres(int64_t{6}, "final size changed after reset", st, fl);
  } else if (st.rx_reset >= int64_t{0}) {
    return make_streamrxres(int64_t{-1}, "", st, fl);
  } else if (end < int64_t{0}) {
    return make_streamrxres(int64_t{3}, "stream flow control exceeded", st, fl);
  } else if ((rxfin >= int64_t{0}) && (end > rxfin)) {
    return make_streamrxres(int64_t{6}, "data beyond final size", st, fl);
  } else if (fin && (rxfin >= int64_t{0}) && (!(end == rxfin))) {
    return make_streamrxres(int64_t{6}, "final size changed", st, fl);
  } else if (fin && (end < high)) {
    return make_streamrxres(int64_t{6}, "final size below received data", st, fl);
  } else {
    const auto delta = imax(int64_t{0}, al_fx_sub(end, high));
    if (delta > al_fx_sub(fl.rx_max_data, fl.rx_data)) {
      return make_streamrxres(int64_t{3}, "connection flow control exceeded", st, fl);
    } else {
      const auto rxo = st.rx_off;
      const auto ch = st.rx_chunks;
      const auto dlen = al_len(d);
      if ((off == rxo) &&
        al_truthy([&]() -> AlVal {
          const auto xar_m = ch;
          if (const auto* xar_v = al_get_if<CkTip>(xar_m)) {
            (void)xar_v;
            return true;
          }
          return nullptr;
        }())) {
        const auto st2 = make_qstream(
          sid,
          st.tx_head,
          st.tx_pos,
          st.tx_q,
          st.tx_rq,
          st.tx_unsent,
          st.tx_off,
          st.tx_fin,
          st.tx_fin_sent,
          st.tx_max,
          st.tx_reset,
          ch,
          end,
          al_if((dlen > int64_t{0}), [&]() { return al_cons(d, st.rx_ready); }, [&]() { return st.rx_ready; }),
          al_fx_add(st.rx_ready_len, dlen),
          al_if(fin, [&]() { return end; }, [&]() { return rxfin; }),
          imax(high, end),
          st.rx_max,
          st.rx_read,
          st.rx_reset,
          st.fin_delivered
        );
        return make_streamrxres(
          int64_t{-1},
          "",
          st2,
          al_if((delta == int64_t{0}), [&]() { return fl; }, [&]() { return qflow_with_rx_data(fl, al_fx_add(fl.rx_data, delta)); })
        );
      } else {
        const auto ins = reasm_insert(ch, rxo, off, d, stream_chunk_cap());
        if (!al_truthy(ins.ok)) {
          return make_streamrxres(int64_t{10}, "too many out-of-order stream fragments", st, fl);
        } else {
          const auto new_ = ins.data;
          const auto st2 = make_qstream(
            sid,
            st.tx_head,
            st.tx_pos,
            st.tx_q,
            st.tx_rq,
            st.tx_unsent,
            st.tx_off,
            st.tx_fin,
            st.tx_fin_sent,
            st.tx_max,
            st.tx_reset,
            ins.chunks,
            ins.off,
            rev_onto(new_, st.rx_ready),
            al_fx_add(st.rx_ready_len, chunks_len(new_, int64_t{0})),
            al_if(fin, [&]() { return end; }, [&]() { return rxfin; }),
            imax(high, end),
            st.rx_max,
            st.rx_read,
            st.rx_reset,
            st.fin_delivered
          );
          return make_streamrxres(
            int64_t{-1},
            "",
            st2,
            qflow_with_rx_data(fl, al_fx_add(fl.rx_data, delta))
          );
        }
      }
    }
  }
}

/// Validate and apply a peer RESET_STREAM to an existing stream, returning updated state and credit delta.
[[nodiscard]] StreamResetRes stream_reset_step(QStream st, QFlow fl, int64_t code, int64_t final_) {
  const auto delta = imax(int64_t{0}, al_fx_sub(final_, st.rx_high));
  if (st.rx_reset >= int64_t{0}) {
    if (final_ == st.rx_fin) {
      return make_streamresetres(int64_t{-1}, "", st, fl, int64_t{-1});
    } else {
      return make_streamresetres(int64_t{6}, "reset final size changed", st, fl, int64_t{0});
    }
  } else if (final_ < st.rx_high) {
    return make_streamresetres(
      int64_t{6},
      "reset final size below received data",
      st,
      fl,
      int64_t{0}
    );
  } else if ((st.rx_fin >= int64_t{0}) && (!(final_ == st.rx_fin))) {
    return make_streamresetres(int64_t{6}, "reset final size changed", st, fl, int64_t{0});
  } else if (final_ > st.rx_max) {
    return make_streamresetres(
      int64_t{3},
      "reset final size exceeds stream flow control",
      st,
      fl,
      int64_t{0}
    );
  } else if (delta > al_fx_sub(fl.rx_max_data, fl.rx_data)) {
    return make_streamresetres(
      int64_t{3},
      "reset final size exceeds connection flow control",
      st,
      fl,
      int64_t{0}
    );
  } else {
    const auto st2 = qstream_with_rx_chunks(
      qstream_with_rx_ready_len(
        qstream_with_rx_ready(
          qstream_with_rx_fin(qstream_with_rx_reset(st, code), final_),
          nullptr
        ),
        int64_t{0}
      ),
      CkTip{}
    );
    return make_streamresetres(
      int64_t{-1},
      "",
      st2,
      qflow_with_rx_data(fl, al_fx_add(fl.rx_data, delta)),
      imax(int64_t{0}, al_fx_sub(final_, st.rx_read))
    );
  }
}

/// Count a closed peer stream and compute any MAX_STREAMS update as (updated-flow . new-limit-or-0),
/// clamping at max-stream-count without 61-bit overflow.
[[nodiscard]] std::pair<QFlow, int64_t> flow_credit_streams(QFlow fl, int64_t w, bool uni) {
  const auto closed = al_fx_add(int64_t{1}, al_if(uni, [&]() { return fl.peer_uni_closed; }, [&]() { return fl.peer_bidi_closed; }));
  const auto lim = al_if(uni, [&]() { return fl.our_max_uni; }, [&]() { return fl.our_max_bidi; });
  const auto fl1 = al_if(uni, [&]() { return qflow_with_peer_uni_closed(fl, closed); }, [&]() { return qflow_with_peer_bidi_closed(fl, closed); });
  if (al_fx_sub(lim, closed) >= imax(int64_t{1}, al_fx_div(w, int64_t{2}))) {
    return std::pair<QFlow, int64_t>{fl1, int64_t{0}};
  } else {
    const auto cap = max_stream_count();
    const auto wpos = imax(int64_t{0}, w);
    const auto nl = al_if(((closed >= cap) || (wpos > al_fx_sub(cap, closed))), [&]() { return cap; }, [&]() { return al_fx_add(closed, wpos); });
    if (nl <= lim) {
      return std::pair<QFlow, int64_t>{fl1, int64_t{0}};
    } else {
      return std::pair<QFlow, int64_t>{al_if(uni, [&]() { return qflow_with_our_max_uni(fl1, nl); }, [&]() { return qflow_with_our_max_bidi(fl1, nl); }), nl};
    }
  }
}

/// Open the next local stream in fl if within peer limits and max-stream-count, returning (updated-flow . new-stream) or nil.
[[nodiscard]] std::optional<std::pair<QFlow, QStream>> flow_open_stream(QFlow fl, bool client, bool bidi, int64_t rx_max) {
  const auto n = al_if(bidi, [&]() { return fl.next_bidi; }, [&]() { return fl.next_uni; });
  const auto lim = al_if(bidi, [&]() { return fl.peer_max_bidi; }, [&]() { return fl.peer_max_uni; });
  if ((n < int64_t{0}) || (n >= lim) || (n >= max_stream_count())) {
    return std::nullopt;
  } else {
    const auto sid = al_fx_add(al_fx_mul(n, int64_t{4}), al_fx_add((client ? int64_t{0} : int64_t{1}), (bidi ? int64_t{0} : int64_t{2})));
    return al_cons(al_if(bidi, [&]() { return qflow_with_next_bidi(fl, al_fx_add(n, int64_t{1})); }, [&]() { return qflow_with_next_uni(fl, al_fx_add(n, int64_t{1})); }), new_stream(
      sid,
      al_if(bidi, [&]() { return fl.peer_sd_br; }, [&]() { return fl.peer_sd_uni; }),
      (bidi ? rx_max : int64_t{0})
    ));
  }
}

/// Advance stream and connection receive windows after consuming n bytes, returning updated state and new limits.
[[nodiscard]] CreditRes flow_consume_credit(QStream st, QFlow fl, int64_t w, int64_t cw, int64_t n) {
  const auto dn = imax(int64_t{0}, n);
  const auto read = fx_sat_add(imax(int64_t{0}, st.rx_read), dn);
  const auto smax = window_end(read, w);
  const auto bump = ((st.rx_fin < int64_t{0}) &&
    (fx_sat_sub(st.rx_max, read) < imax(int64_t{1}, al_fx_div(imax(int64_t{0}, w), int64_t{2}))) &&
    (smax > st.rx_max));
  const auto st2 = qstream_with_rx_max(
    qstream_with_rx_read(st, read),
    al_if(al_truthy(bump), [&]() { return smax; }, [&]() { return st.rx_max; })
  );
  const auto tot = fx_sat_add(imax(int64_t{0}, fl.rx_read), dn);
  const auto cmax = window_end(tot, cw);
  const auto cbump = ((fx_sat_sub(fl.rx_max_data, tot) < imax(int64_t{1}, al_fx_div(imax(int64_t{0}, cw), int64_t{2}))) &&
    (cmax > fl.rx_max_data));
  const auto fl2 = qflow_with_rx_max_data(
    qflow_with_rx_read(fl, tot),
    al_if(al_truthy(cbump), [&]() { return cmax; }, [&]() { return fl.rx_max_data; })
  );
  return make_creditres(
    st2,
    fl2,
    al_if(al_truthy(bump), [&]() { return smax; }, [&]() { return int64_t{0}; }),
    al_if(al_truthy(cbump), [&]() { return cmax; }, [&]() { return int64_t{0}; })
  );
}

}  // namespace acr_quic_wire

