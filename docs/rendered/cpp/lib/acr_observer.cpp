// [Alien pure view (cpp) | 112 fns, 16 structs | 64 effectful]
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
template <typename R, typename T> inline R al_narrow(T&& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_same_v<D, R>) return static_cast<T&&>(x);
  else if constexpr (std::is_same_v<D, std::nullptr_t>) { (void)x; return R{}; }
  else if constexpr (requires { typename R::value_type; std::declval<const R&>().has_value(); *std::declval<const R&>(); }) {
    if constexpr (requires { x.is_null(); }) return x.is_null() ? R{} : R(al_narrow<typename R::value_type>(static_cast<T&&>(x)));
    else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? R(al_narrow<typename R::value_type>(*x)) : R{};
    else return R(al_narrow<typename R::value_type>(static_cast<T&&>(x)));
  } else if constexpr (requires { x.template try_as<R>(); }) {
    if (const auto* p = x.template try_as<R>()) return *p;
    if constexpr (requires { R(static_cast<T&&>(x)); }) return R(static_cast<T&&>(x));
    else return R{};
  } else if constexpr (requires { R(static_cast<T&&>(x)); }) return R(static_cast<T&&>(x));
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_narrow<R>(*x) : R{};
  else if constexpr (!std::is_pointer_v<D> && requires { static_cast<bool>(x); *x; }) return static_cast<bool>(x) ? al_narrow<R>(*x) : R{};
  else if constexpr (!std::is_same_v<R, std::string> && !std::is_same_v<D, std::string> &&
                     requires { typename R::value_type; std::declval<R&>().push_back(std::declval<typename R::value_type>()); } &&
                     requires { x.begin(); x.end(); x.size(); }) {
    R out;
    if constexpr (requires { out.reserve(x.size()); }) out.reserve(x.size());
    for (const auto& e : x) out.push_back(al_narrow<typename R::value_type>(e));
    return out;
  } else { (void)x; return R{}; }
}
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
inline AlVal al_unquote_splice(AlVal x) { return x; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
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

namespace acr_observer {

struct WsPushJson;
struct WsSubStop;
using WsSubCmd = std::variant<WsPushJson, WsSubStop>;
struct ObsSetHttpPort;
struct ObsGetHttpPort;
struct ObsReg;
struct ObsUnreg;
struct ObsMetric;
struct ObsRecordEvent;
struct ObsGetProcesses;
struct ObsGetProcessInfo;
struct ObsGetSummary;
struct ObsGetInternals;
struct ObsRegSup;
struct ObsUnregSup;
struct ObsRecordRestart;
struct ObsGetTree;
struct ObsGetEvents;
struct ObsGetSnapshotJson;
struct ObsGetSummaryJson;
struct ObsGetProcessesJson;
struct ObsGetTreeJson;
struct ObsGetEventsJson;
struct ObsKillById;
struct ObsWsAttach;
struct ObsWsAck;
struct ObsWsDetach;
struct ObsShutdown;
struct ObsEngineUp;
struct ObsPushHttpPort;
struct ObsTargetDown;
struct ObsGetEngine;
struct ObsRouterStop;
using ObsCmd = std::variant<ObsSetHttpPort, ObsGetHttpPort, ObsReg, ObsUnreg, ObsMetric, ObsRecordEvent, ObsGetProcesses, ObsGetProcessInfo, ObsGetSummary, ObsGetInternals, ObsRegSup, ObsUnregSup, ObsRecordRestart, ObsGetTree, ObsGetEvents, ObsGetSnapshotJson, ObsGetSummaryJson, ObsGetProcessesJson, ObsGetTreeJson, ObsGetEventsJson, ObsKillById, ObsWsAttach, ObsWsAck, ObsWsDetach, ObsShutdown, ObsEngineUp, ObsPushHttpPort, ObsTargetDown, ObsGetEngine, ObsRouterStop>;
struct ObsAck;
struct ObsIdReply;
struct ObsProcessesReply;
struct ObsProcInfoReply;
struct ObsSummaryReply;
struct ObsInternalsReply;
struct ObsTreeReply;
struct ObsEventsReply;
struct ObsJsonReply;
struct ObsKillReply;
struct ObsEngineReply;
using ObsReply = std::variant<ObsAck, ObsIdReply, ObsProcessesReply, ObsProcInfoReply, ObsSummaryReply, ObsInternalsReply, ObsTreeReply, ObsEventsReply, ObsJsonReply, ObsKillReply, ObsEngineReply>;

// export: observer, obsopts, obsprocess, obsevent, obssummary, obssupnode, obsinternals, obscmd, obsreply, wssubcmd, obswsattach, obswsdetach, obsshutdown, obstargetdown, obsack, obsidreply, make-obsopts, obsopts-event-cap, obsopts-allow-kill, obsopts-node-name, obsopts-ws-enabled, obsopts-read-timeout-ms, observer-default-opts, observer-port, observer-ws-port, observer-pid, observer-kill-token, obsprocess-id, obsprocess-pid, obsprocess-name, obsprocess-status, obsprocess-role, obsprocess-tags, obsprocess-msg-count, obsprocess-latency-us, obsprocess-registered-ms, obsprocess-exited-ms, obsprocess-exit-reason, obsevent-seq, obsevent-ts-ms, obsevent-kind, obsevent-pid-id, obsevent-name, obsevent-detail, obsevent-latency-us, obssummary-live, obssummary-dead, obssummary-crashes, obssummary-total-registered, obssummary-total-messages, obssummary-total-events, obssummary-event-count, obssummary-event-cap, obssummary-uptime-ms, obssummary-throughput-per-sec, obssummary-supervisors, obssummary-ws-clients, obssupnode-id, obssupnode-pid, obssupnode-name, obssupnode-strategy, obssupnode-parent-id, obssupnode-children, obssupnode-restarts, obssupnode-health, obsinternals-dead-queue-len, obsinternals-sup-dead-count, obsinternals-sup-dead-queue-len, obsinternals-monitored-count, observer-start, observer-start-opts, observer-start-opts-with-token, observer-stop, observer-register, observer-unregister, observer-record-metric, observer-record-event, observer-processes, observer-process-info, observer-summary, observer-internals, observer-register-supervisor, observer-unregister-supervisor, observer-record-restart, observer-tree, observer-events, obs-json-escape, obs-html-escape

// namespace http = acr_http  (import acr_http)
// namespace ws = acr_ws  (import acr_ws)
// namespace sup = acr_supervisor  (import acr_supervisor)
// using acr_observer_http::{queryparamres, qpmissing, qpfound, qpduplicate, parse-nonneg-i64, parse-pos-i64, const-time-eq-p, origin-loopback-syntax-p, allowed-origin-p, host-header-ok-p, parse-unique-query-param, json-str, html-escape-str, json-escape-str, bytes-to-hex}

/// Configuration options for an ACR observer instance.
/// allow-kill defaults to nil (fail-closed) so POST /api/kill is disabled unless explicitly opted in.
struct ObsOpts {
  int64_t event_cap;
  bool allow_kill;
  std::string node_name;
  bool ws_enabled;
  int64_t read_timeout_ms;
};

[[nodiscard]] inline ObsOpts make_obsopts(int64_t event_cap, bool allow_kill, std::string node_name, bool ws_enabled, int64_t read_timeout_ms) {
  return ObsOpts{std::move(event_cap), std::move(allow_kill), std::move(node_name), std::move(ws_enabled), std::move(read_timeout_ms)};
}

/// Canonical string identity "#<pid:<node>.<local>>" for observed actors and supervisors.
using ObsPidKey = std::string;

/// Control messages sent from the observer engine to a typed per-target watch/kill proxy actor.
struct ObsProxyArm {
  AlPid<AlBox<ObsCmd>> engine;
};

struct ObsProxyKill {};

struct ObsProxyStop {};

using ObsProxyCmd = std::variant<ObsProxyArm, ObsProxyKill, ObsProxyStop>;

/// One-shot readiness ack sent by a newly spawned proxy once its monitor on target is installed.
struct ObsProxyReady {
  AlPid<ObsProxyCmd> proxy;
};

using ObsProxyAck = std::variant<ObsProxyReady>;

/// Snapshot record for a tracked actor in the observer registry.
struct ObsProcess {
  int64_t id;
  ObsPidKey pid;
  std::string name;
  AlSym status;
  std::string role;
  std::vector<std::string> tags;
  int64_t msg_count;
  int64_t latency_us;
  int64_t registered_ms;
  int64_t exited_ms;
  std::string exit_reason;
};

[[nodiscard]] inline ObsProcess make_obsprocess(int64_t id, ObsPidKey pid, std::string name, AlSym status, std::string role, std::vector<std::string> tags, int64_t msg_count, int64_t latency_us, int64_t registered_ms, int64_t exited_ms, std::string exit_reason) {
  return ObsProcess{std::move(id), std::move(pid), std::move(name), std::move(status), std::move(role), std::move(tags), std::move(msg_count), std::move(latency_us), std::move(registered_ms), std::move(exited_ms), std::move(exit_reason)};
}

/// Single trace or lifecycle event stored in the bounded ring buffer.
struct ObsEvent {
  int64_t seq;
  int64_t ts_ms;
  std::string kind;
  int64_t pid_id;
  std::string name;
  std::string detail;
  int64_t latency_us;
};

[[nodiscard]] inline ObsEvent make_obsevent(int64_t seq, int64_t ts_ms, std::string kind, int64_t pid_id, std::string name, std::string detail, int64_t latency_us) {
  return ObsEvent{std::move(seq), std::move(ts_ms), std::move(kind), std::move(pid_id), std::move(name), std::move(detail), std::move(latency_us)};
}

/// Aggregate runtime telemetry returned by observer-summary and GET /api/summary.
struct ObsSummary {
  int64_t live;
  int64_t dead;
  int64_t crashes;
  int64_t total_registered;
  int64_t total_messages;
  int64_t total_events;
  int64_t event_count;
  int64_t event_cap;
  int64_t uptime_ms;
  int64_t throughput_per_sec;
  int64_t supervisors;
  int64_t ws_clients;
};

[[nodiscard]] inline ObsSummary make_obssummary(int64_t live, int64_t dead, int64_t crashes, int64_t total_registered, int64_t total_messages, int64_t total_events, int64_t event_count, int64_t event_cap, int64_t uptime_ms, int64_t throughput_per_sec, int64_t supervisors, int64_t ws_clients) {
  return ObsSummary{std::move(live), std::move(dead), std::move(crashes), std::move(total_registered), std::move(total_messages), std::move(total_events), std::move(event_count), std::move(event_cap), std::move(uptime_ms), std::move(throughput_per_sec), std::move(supervisors), std::move(ws_clients)};
}

/// Tracked supervisor node in the application topology tree.
struct ObsSupNode {
  int64_t id;
  ObsPidKey pid;
  std::string name;
  std::string strategy;
  int64_t parent_id;
  std::vector<int64_t> children;
  int64_t restarts;
  std::string health;
};

[[nodiscard]] inline ObsSupNode make_obssupnode(int64_t id, ObsPidKey pid, std::string name, std::string strategy, int64_t parent_id, std::vector<int64_t> children, int64_t restarts, std::string health) {
  return ObsSupNode{std::move(id), std::move(pid), std::move(name), std::move(strategy), std::move(parent_id), std::move(children), std::move(restarts), std::move(health)};
}

/// Internal queue and monitor-table telemetry for verifying bounded memory invariants.
struct ObsInternals {
  int64_t dead_queue_len;
  int64_t sup_dead_count;
  int64_t sup_dead_queue_len;
  int64_t monitored_count;
};

[[nodiscard]] inline ObsInternals make_obsinternals(int64_t dead_queue_len, int64_t sup_dead_count, int64_t sup_dead_queue_len, int64_t monitored_count) {
  return ObsInternals{std::move(dead_queue_len), std::move(sup_dead_count), std::move(sup_dead_queue_len), std::move(monitored_count)};
}

/// Running observer instance handle returned by observer-start / observer-start-opts. router is the
/// stable, crash-free forwarder that owns the engine supervisor and always targets the live engine.
struct Observer {
  AlPid<AlBox<ObsCmd>> router;
  int64_t http_port;
  int64_t ws_port;
  http::Httpserverhandle http_srv;
  std::optional<ws::Wsserver> ws_srv;
  ObsOpts opts;
  std::string kill_token;
};

[[nodiscard]] inline Observer make_observer(AlPid<AlBox<ObsCmd>> router, int64_t http_port, int64_t ws_port, http::Httpserverhandle http_srv, std::optional<ws::Wsserver> ws_srv, ObsOpts opts, std::string kill_token) {
  return Observer{std::move(router), std::move(http_port), std::move(ws_port), std::move(http_srv), std::move(ws_srv), std::move(opts), std::move(kill_token)};
}

/// Fixed-capacity ring buffer storing at most cap latest events keyed by (seq - 1) mod cap.
struct EventRing {
  int64_t cap;
  int64_t next_seq;
  std::unordered_map<int64_t, ObsEvent> slots;
};

[[nodiscard]] inline EventRing make_eventring(int64_t cap, int64_t next_seq, std::unordered_map<int64_t, ObsEvent> slots) {
  return EventRing{std::move(cap), std::move(next_seq), std::move(slots)};
}

/// Result of evicting or compacting dead process records from the bounded dead-actor FIFO queue.
struct DeadQueue {
  std::unordered_map<int64_t, ObsProcess> procs;
  std::unordered_map<ObsPidKey, int64_t> p2id;
  std::vector<int64_t> head;
  std::vector<int64_t> tail;
  int64_t count;
  int64_t q_len;
};

[[nodiscard]] inline DeadQueue make_deadqueue(std::unordered_map<int64_t, ObsProcess> procs, std::unordered_map<ObsPidKey, int64_t> p2id, std::vector<int64_t> head, std::vector<int64_t> tail, int64_t count, int64_t q_len) {
  return DeadQueue{std::move(procs), std::move(p2id), std::move(head), std::move(tail), std::move(count), std::move(q_len)};
}

/// Result of evicting or compacting dead supervisor records from the bounded supervisor FIFO queue.
struct SupDeadQueue {
  std::unordered_map<int64_t, ObsSupNode> sups;
  std::unordered_map<ObsPidKey, int64_t> sp2id;
  std::vector<int64_t> head;
  std::vector<int64_t> tail;
  int64_t count;
  int64_t q_len;
};

[[nodiscard]] inline SupDeadQueue make_supdeadqueue(std::unordered_map<int64_t, ObsSupNode> sups, std::unordered_map<ObsPidKey, int64_t> sp2id, std::vector<int64_t> head, std::vector<int64_t> tail, int64_t count, int64_t q_len) {
  return SupDeadQueue{std::move(sups), std::move(sp2id), std::move(head), std::move(tail), std::move(count), std::move(q_len)};
}

/// Internal mutable-by-recursion state owned exclusively by the observer engine actor.
struct ObsState {
  int64_t start_ns;
  ObsOpts opts;
  int64_t http_port;
  int64_t my_node;
  int64_t next_id;
  int64_t next_sup_id;
  std::unordered_map<int64_t, ObsProcess> procs;
  std::unordered_map<ObsPidKey, int64_t> pid_to_id;
  std::unordered_map<ObsPidKey, AlPid<ObsProxyCmd>> monitored;
  std::vector<int64_t> dead_head;
  std::vector<int64_t> dead_tail;
  int64_t dead_count;
  int64_t dead_q_len;
  int64_t max_dead;
  std::unordered_map<int64_t, ObsSupNode> sups;
  std::unordered_map<ObsPidKey, int64_t> sup_pid_to_id;
  std::vector<int64_t> sup_dead_head;
  std::vector<int64_t> sup_dead_tail;
  int64_t sup_dead_count;
  int64_t sup_dead_q_len;
  int64_t max_dead_sups;
  EventRing ring;
  int64_t total_messages;
  int64_t crashes;
  std::unordered_map<ObsPidKey, std::pair<AlPid<WsSubCmd>, int64_t>> ws_subs;
};

[[nodiscard]] inline ObsState make_obsstate(int64_t start_ns, ObsOpts opts, int64_t http_port, int64_t my_node, int64_t next_id, int64_t next_sup_id, std::unordered_map<int64_t, ObsProcess> procs, std::unordered_map<ObsPidKey, int64_t> pid_to_id, std::unordered_map<ObsPidKey, AlPid<ObsProxyCmd>> monitored, std::vector<int64_t> dead_head, std::vector<int64_t> dead_tail, int64_t dead_count, int64_t dead_q_len, int64_t max_dead, std::unordered_map<int64_t, ObsSupNode> sups, std::unordered_map<ObsPidKey, int64_t> sup_pid_to_id, std::vector<int64_t> sup_dead_head, std::vector<int64_t> sup_dead_tail, int64_t sup_dead_count, int64_t sup_dead_q_len, int64_t max_dead_sups, EventRing ring, int64_t total_messages, int64_t crashes, std::unordered_map<ObsPidKey, std::pair<AlPid<WsSubCmd>, int64_t>> ws_subs) {
  return ObsState{std::move(start_ns), std::move(opts), std::move(http_port), std::move(my_node), std::move(next_id), std::move(next_sup_id), std::move(procs), std::move(pid_to_id), std::move(monitored), std::move(dead_head), std::move(dead_tail), std::move(dead_count), std::move(dead_q_len), std::move(max_dead), std::move(sups), std::move(sup_pid_to_id), std::move(sup_dead_head), std::move(sup_dead_tail), std::move(sup_dead_count), std::move(sup_dead_q_len), std::move(max_dead_sups), std::move(ring), std::move(total_messages), std::move(crashes), std::move(ws_subs)};
}

/// Messages sent from the observer engine to a per-client WebSocket pusher actor.
struct WsPushJson {
  std::string payload;
};

struct WsSubStop {};

/// Messages accepted by the observer engine actor through its router (each RPC carries a unique
/// correlation ref). ObsEngineUp, ObsGetEngine and ObsRouterStop are answered by the router itself.
struct ObsSetHttpPort {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
  int64_t port;
};

struct ObsGetHttpPort {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
};

struct ObsReg {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
  ObsPidKey target;
  AlPid<ObsProxyCmd> proxy;
  std::string name;
  std::string role;
  std::vector<std::string> tags;
};

struct ObsUnreg {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
  ObsPidKey target;
};

struct ObsMetric {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
  ObsPidKey target;
  int64_t msg_delta;
  int64_t latency_us;
};

struct ObsRecordEvent {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
  std::string kind;
  int64_t pid_id;
  std::string name;
  std::string detail;
  int64_t latency_us;
};

struct ObsGetProcesses {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
};

struct ObsGetProcessInfo {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
  ObsPidKey target;
};

struct ObsGetSummary {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
};

struct ObsGetInternals {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
};

struct ObsRegSup {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
  ObsPidKey sup_pid;
  AlPid<ObsProxyCmd> proxy;
  std::string name;
  std::string strategy;
  int64_t parent_id;
  std::vector<int64_t> children;
  int64_t restarts;
  std::string health;
};

struct ObsUnregSup {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
  ObsPidKey sup_pid;
};

struct ObsRecordRestart {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
  int64_t sup_id;
  std::string detail;
};

struct ObsGetTree {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
};

struct ObsGetEvents {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
};

struct ObsGetSnapshotJson {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
};

struct ObsGetSummaryJson {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
};

struct ObsGetProcessesJson {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
};

struct ObsGetTreeJson {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
};

struct ObsGetEventsJson {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
};

struct ObsKillById {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
  int64_t id;
  std::string origin;
};

struct ObsWsAttach {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
  AlPid<WsSubCmd> sub;
};

struct ObsWsAck {
  AlPid<WsSubCmd> sub;
};

struct ObsWsDetach {
  AlPid<WsSubCmd> sub;
};

struct ObsShutdown {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
};

struct ObsEngineUp {
  AlPid<AlBox<ObsCmd>> engine;
};

struct ObsPushHttpPort {
  int64_t port;
};

struct ObsTargetDown {
  ObsPidKey target;
  AlSym reason;
};

struct ObsGetEngine {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
};

struct ObsRouterStop {
  AlPid<AlBox<ObsReply>> reply_to;
  int64_t ref;
};

/// Correlated replies sent back from the observer engine actor to callers.
struct ObsAck {
  int64_t ref;
  bool ok;
};

struct ObsIdReply {
  int64_t ref;
  int64_t id;
};

struct ObsProcessesReply {
  int64_t ref;
  std::vector<ObsProcess> procs;
};

struct ObsProcInfoReply {
  int64_t ref;
  std::optional<ObsProcess> proc;
};

struct ObsSummaryReply {
  int64_t ref;
  ObsSummary summary;
};

struct ObsInternalsReply {
  int64_t ref;
  ObsInternals internals;
};

struct ObsTreeReply {
  int64_t ref;
  std::vector<ObsSupNode> nodes;
};

struct ObsEventsReply {
  int64_t ref;
  std::vector<ObsEvent> events;
};

struct ObsJsonReply {
  int64_t ref;
  std::string json;
};

struct ObsKillReply {
  int64_t ref;
  int64_t status;
  std::string json;
};

struct ObsEngineReply {
  int64_t ref;
  AlPid<ObsCmd> engine;
};

struct ObsOpts;
struct ObsProcess;
struct ObsEvent;
struct ObsSummary;
struct ObsSupNode;
struct ObsInternals;
struct Observer;
struct EventRing;
struct DeadQueue;
struct SupDeadQueue;
struct ObsState;
[[nodiscard]] std::string sup_list_to_json(std::vector<ObsSupNode> nodes, std::vector<ObsSupNode> all_sups, std::unordered_map<int64_t, ObsProcess> procs, int64_t depth, std::vector<std::string> acc);
[[nodiscard]] bool _x_acr_rt_demonitor(int64_t ref);
[[nodiscard]] AlSym router_loop(AlPid<sup::Supctl> eng_sup, int64_t port, AlPid<ObsCmd> engine);

/// Escape string s for safe embedding inside double-quoted RFC 8259 JSON strings.
[[nodiscard]] std::string obs_json_escape(std::string s) {
  return json_escape_str(s);
}

/// Escape HTML metacharacters (&, <, >, ", ') to prevent XSS injection.
[[nodiscard]] std::string obs_html_escape(std::string s) {
  return html_escape_str(s);
}

/// Join a list of strings with separator sep using O(n) tail recursion.
// local
[[nodiscard]] std::string join_str_loop(std::vector<std::string> xs, std::string sep, bool first, std::vector<std::string> acc) {
  if (al_list_empty(xs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto next_acc = al_if(first, [&]() { return al_cons(al_head(xs), acc); }, [&]() { return al_cons(al_head(xs), al_cons(sep, acc)); });
    return join_str_loop(al_tail(xs), sep, false, next_acc);
  }
}

/// Join string list xs with separator sep.
// local
[[nodiscard]] std::string join_str(std::vector<std::string> xs, std::string sep) {
  return join_str_loop(xs, sep, true, {});
}

/// Format a symbol or fallback exit reason as a lowercase string.
// local
[[nodiscard]] std::string reason_to_str(AlSym r) {
  if (al_eq(r, al_sym("normal"))) {
    return "normal";
  } else if (al_eq(r, al_sym("error"))) {
    return "error";
  } else if (al_eq(r, al_sym("noproc"))) {
    return "noproc";
  } else if (al_eq(r, al_sym("kill"))) {
    return "kill";
  } else if (al_eq(r, al_sym("killed"))) {
    return "killed";
  } else if (al_eq(r, al_sym("shutdown"))) {
    return "shutdown";
  } else {
    return al_str(r);
  }
}

/// Return non-negative elapsed milliseconds since start-ns using monotonic clock.
// local
// effects: !io
[[nodiscard]] int64_t elapsed_ms(int64_t start_ns) {
  const auto d = al_div((al_sys_time_ns() - start_ns), int64_t{1000000});
  if (d < int64_t{0}) {
    return int64_t{0};
  } else {
    return d;
  }
}

/// Generate a 32-character lowercase hexadecimal CSPRNG token (128 bits of entropy).
// local
// effects: !fs-ro
[[nodiscard]] std::string generate_kill_token() {
  const auto raw = ws::acr_ws_rand_bytes(int64_t{16});
  return bytes_to_hex(raw);
}

/// Parse "#<pid:<node>.<local>>" into (node . local), or (-1 . -1) on unexpected format.
// local
[[nodiscard]] std::pair<int64_t, int64_t> parse_pid_parts(ObsPidKey s) {
  const auto n = al_len(s);
  if ((n < int64_t{10}) ||
    (!(al_equal(al_sub(s, int64_t{0}, int64_t{6}), "#<pid:"))) ||
    (!(al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{62}))) {
    return std::pair<int64_t, int64_t>{int64_t{-1}, int64_t{-1}};
  } else {
    const auto dot = al_string_find(s, ".", int64_t{6});
    if ((dot <= int64_t{6}) || (dot >= al_fx_sub(n, int64_t{1}))) {
      return std::pair<int64_t, int64_t>{int64_t{-1}, int64_t{-1}};
    } else {
      const auto node_id = parse_nonneg_i64(al_sub(s, int64_t{6}, dot));
      const auto local_id = parse_nonneg_i64(al_sub(s, al_fx_add(dot, int64_t{1}), al_fx_sub(n, int64_t{1})));
      if ((node_id < int64_t{0}) || (local_id < int64_t{0})) {
        return std::pair<int64_t, int64_t>{int64_t{-1}, int64_t{-1}};
      } else {
        return std::pair<int64_t, int64_t>{node_id, local_id};
      }
    }
  }
}

/// Create an empty bounded EventRing with capacity clamped to at least 1.
// local
[[nodiscard]] EventRing make_empty_ring(int64_t cap) {
  return make_eventring(((cap < int64_t{1}) ? int64_t{1} : cap), int64_t{1}, AlMap{});
}

/// Push a new event into ring, overwriting the oldest slot once capacity is reached.
// local
[[nodiscard]] std::pair<EventRing, ObsEvent> ring_push(EventRing ring, int64_t ts_ms, std::string kind, int64_t pid_id, std::string name, std::string detail, int64_t latency_us) {
  const auto cap = ring.cap;
  const auto seq = ring.next_seq;
  const auto slot = al_mod(al_fx_sub(seq, int64_t{1}), cap);
  const auto ev = make_obsevent(seq, ts_ms, kind, pid_id, name, detail, latency_us);
  const auto new_slots = al_put(ring.slots, slot, ev);
  return std::pair<EventRing, ObsEvent>{make_eventring(cap, al_fx_add(seq, int64_t{1}), new_slots), ev};
}

/// Collect retained ring events from seq cur up to end-seq in chronological order.
// local
[[nodiscard]] std::vector<ObsEvent> ring_collect_loop(std::unordered_map<int64_t, ObsEvent> slots, int64_t cap, int64_t cur, int64_t end_seq, std::vector<ObsEvent> acc) {
  if (cur > end_seq) {
    return al_reverse(acc);
  } else {
    const auto slot = al_mod(al_fx_sub(cur, int64_t{1}), cap);
    if (al_has(slots, slot)) {
      return ring_collect_loop(
        slots,
        cap,
        al_fx_add(cur, int64_t{1}),
        end_seq,
        al_cons(al_get(slots, slot), acc)
      );
    } else {
      return ring_collect_loop(slots, cap, al_fx_add(cur, int64_t{1}), end_seq, acc);
    }
  }
}

/// Return all retained events in chronological order (oldest retained to newest).
// local
[[nodiscard]] std::vector<ObsEvent> ring_to_list(EventRing ring) {
  const auto cap = ring.cap;
  const auto total = al_fx_sub(ring.next_seq, int64_t{1});
  const auto cnt = al_if((total < cap), [&]() { return total; }, [&]() { return cap; });
  const auto start_seq = al_fx_add(al_fx_sub(total, cnt), int64_t{1});
  if (cnt <= int64_t{0}) {
    return {};
  } else {
    return ring_collect_loop(ring.slots, cap, start_seq, total, {});
  }
}

/// Return the current number of events stored in ring (<= cap).
// local
[[nodiscard]] int64_t ring_count(EventRing ring) {
  const auto total = al_fx_sub(ring.next_seq, int64_t{1});
  const auto cap = ring.cap;
  if (total < cap) {
    return total;
  } else {
    return cap;
  }
}

/// Filter dead-queue IDs to only those still retained as non-alive in procs, preserving FIFO order.
// local
[[nodiscard]] std::pair<std::vector<int64_t>, int64_t> filter_live_dead_ids(std::unordered_map<int64_t, ObsProcess> procs, std::vector<int64_t> xs, std::vector<int64_t> acc, int64_t cnt) {
  if (al_list_empty(xs)) {
    return std::pair<std::vector<int64_t>, int64_t>{al_reverse(acc), cnt};
  } else {
    const auto id = al_head(xs);
    if (al_has(procs, id) && (!(al_eq((al_get(procs, id)).status, al_sym("alive"))))) {
      return filter_live_dead_ids(procs, al_tail(xs), al_cons(id, acc), al_fx_add(cnt, int64_t{1}));
    } else {
      return filter_live_dead_ids(procs, al_tail(xs), acc, cnt);
    }
  }
}

/// Compact dead-queue FIFO lists when stale unregistered IDs exceed 2 * max-dead or dead-count reaches 0.
// local
[[nodiscard]] DeadQueue compact_dead_queue(std::unordered_map<int64_t, ObsProcess> procs, std::unordered_map<ObsPidKey, int64_t> p2id, std::vector<int64_t> head, std::vector<int64_t> tail, int64_t cnt, int64_t q_len, int64_t max_dead) {
  if (cnt <= int64_t{0}) {
    return make_deadqueue(procs, p2id, nullptr, nullptr, int64_t{0}, int64_t{0});
  } else if (q_len <= al_fx_mul(int64_t{2}, max_dead)) {
    return make_deadqueue(procs, p2id, head, tail, cnt, q_len);
  } else {
    const auto ordered = al_append(head, al_reverse(tail));
    const auto kept = filter_live_dead_ids(procs, ordered, {}, int64_t{0});
    return make_deadqueue(procs, p2id, al_head(kept), nullptr, al_tail(kept), al_tail(kept));
  }
}

/// Evict oldest dead process records from the FIFO dead queue until dead-count <= max-dead, then compact.
// local
[[nodiscard]] DeadQueue evict_dead_loop(std::unordered_map<int64_t, ObsProcess> procs, std::unordered_map<ObsPidKey, int64_t> p2id, std::vector<int64_t> head, std::vector<int64_t> tail, int64_t cnt, int64_t q_len, int64_t max_dead) {
  if (cnt <= max_dead) {
    return compact_dead_queue(procs, p2id, head, tail, cnt, q_len, max_dead);
  } else if (!al_list_empty(head)) {
    const auto id = al_head(head);
    const auto rest = al_tail(head);
    const auto q1 = al_if((q_len > int64_t{0}), [&]() { return al_fx_sub(q_len, int64_t{1}); }, [&]() { return int64_t{0}; });
    if (al_has(procs, id) && (!(al_eq((al_get(procs, id)).status, al_sym("alive"))))) {
      const auto p = al_get(procs, id);
      const auto pid = p.pid;
      const auto procs1 = al_del(procs, id);
      const auto p2id1 = al_if((al_has(p2id, pid) && (al_get(p2id, pid) == id)), [&]() { return al_del(p2id, pid); }, [&]() { return p2id; });
      return evict_dead_loop(procs1, p2id1, rest, tail, al_fx_sub(cnt, int64_t{1}), q1, max_dead);
    } else {
      return evict_dead_loop(procs, p2id, rest, tail, cnt, q1, max_dead);
    }
  } else if (!al_list_empty(tail)) {
    return evict_dead_loop(procs, p2id, al_reverse(tail), {}, cnt, q_len, max_dead);
  } else {
    return make_deadqueue(procs, p2id, nullptr, nullptr, int64_t{0}, int64_t{0});
  }
}

/// Filter supervisor dead-queue IDs to only those still retained as "dead" in sups, preserving FIFO order.
// local
[[nodiscard]] std::pair<std::vector<int64_t>, int64_t> filter_live_dead_sup_ids(std::unordered_map<int64_t, ObsSupNode> sups, std::vector<int64_t> xs, std::vector<int64_t> acc, int64_t cnt) {
  if (al_list_empty(xs)) {
    return std::pair<std::vector<int64_t>, int64_t>{al_reverse(acc), cnt};
  } else {
    const auto sid = al_head(xs);
    if (al_has(sups, sid) && al_equal((al_get(sups, sid)).health, "dead")) {
      return filter_live_dead_sup_ids(
        sups,
        al_tail(xs),
        al_cons(sid, acc),
        al_fx_add(cnt, int64_t{1})
      );
    } else {
      return filter_live_dead_sup_ids(sups, al_tail(xs), acc, cnt);
    }
  }
}

/// Compact dead-supervisor FIFO lists when stale unregistered IDs exceed 2 * max-dead-sups or count reaches 0.
// local
[[nodiscard]] SupDeadQueue compact_dead_sup_queue(std::unordered_map<int64_t, ObsSupNode> sups, std::unordered_map<ObsPidKey, int64_t> sp2id, std::vector<int64_t> head, std::vector<int64_t> tail, int64_t cnt, int64_t q_len, int64_t max_dead) {
  if (cnt <= int64_t{0}) {
    return make_supdeadqueue(sups, sp2id, nullptr, nullptr, int64_t{0}, int64_t{0});
  } else if (q_len <= al_fx_mul(int64_t{2}, max_dead)) {
    return make_supdeadqueue(sups, sp2id, head, tail, cnt, q_len);
  } else {
    const auto ordered = al_append(head, al_reverse(tail));
    const auto kept = filter_live_dead_sup_ids(sups, ordered, {}, int64_t{0});
    return make_supdeadqueue(sups, sp2id, al_head(kept), nullptr, al_tail(kept), al_tail(kept));
  }
}

/// Evict oldest dead supervisor records from the FIFO dead queue until sup-dead-count <= max-dead-sups.
// local
[[nodiscard]] SupDeadQueue evict_dead_sups_loop(std::unordered_map<int64_t, ObsSupNode> sups, std::unordered_map<ObsPidKey, int64_t> sp2id, std::vector<int64_t> head, std::vector<int64_t> tail, int64_t cnt, int64_t q_len, int64_t max_dead) {
  if (cnt <= max_dead) {
    return compact_dead_sup_queue(sups, sp2id, head, tail, cnt, q_len, max_dead);
  } else if (!al_list_empty(head)) {
    const auto sid = al_head(head);
    const auto rest = al_tail(head);
    const auto q1 = al_if((q_len > int64_t{0}), [&]() { return al_fx_sub(q_len, int64_t{1}); }, [&]() { return int64_t{0}; });
    if (al_has(sups, sid) && al_equal((al_get(sups, sid)).health, "dead")) {
      const auto sn = al_get(sups, sid);
      const auto spid = sn.pid;
      const auto sups1 = al_del(sups, sid);
      const auto sp2id1 = al_if((al_has(sp2id, spid) && (al_get(sp2id, spid) == sid)), [&]() { return al_del(sp2id, spid); }, [&]() { return sp2id; });
      return evict_dead_sups_loop(
        sups1,
        sp2id1,
        rest,
        tail,
        al_fx_sub(cnt, int64_t{1}),
        q1,
        max_dead
      );
    } else {
      return evict_dead_sups_loop(sups, sp2id, rest, tail, cnt, q1, max_dead);
    }
  } else if (!al_list_empty(tail)) {
    return evict_dead_sups_loop(sups, sp2id, al_reverse(tail), {}, cnt, q_len, max_dead);
  } else {
    return make_supdeadqueue(sups, sp2id, nullptr, nullptr, int64_t{0}, int64_t{0});
  }
}

/// Split a list of i64 keys into two halves for tail-recursive merge sort.
// local
[[nodiscard]] std::pair<std::vector<int64_t>, std::vector<int64_t>> split_i64_list(std::vector<int64_t> xs, std::vector<int64_t> a, std::vector<int64_t> b) {
  if (al_list_empty(xs)) {
    return std::pair<std::vector<int64_t>, std::vector<int64_t>>{a, b};
  } else {
    return split_i64_list(al_tail(xs), b, al_cons(al_head(xs), a));
  }
}

/// Merge two ascending lists of i64 into ascending order using tail recursion.
// local
[[nodiscard]] std::vector<int64_t> merge_i64_lists(std::vector<int64_t> a, std::vector<int64_t> b, std::vector<int64_t> acc) {
  if (al_list_empty(a)) {
    return al_append(al_reverse(acc), b);
  } else if (al_list_empty(b)) {
    return al_append(al_reverse(acc), a);
  } else if (al_head(a) <= al_head(b)) {
    return merge_i64_lists(al_tail(a), b, al_cons(al_head(a), acc));
  } else {
    return merge_i64_lists(a, al_tail(b), al_cons(al_head(b), acc));
  }
}

/// Sort a list of i64 IDs in ascending order in O(k log k) time independent of historical ID churn.
// local
[[nodiscard]] std::vector<int64_t> sort_i64_list(std::vector<int64_t> xs) {
  if (al_list_empty(xs) || al_list_empty(al_tail(xs))) {
    return xs;
  } else {
    const auto halves = split_i64_list(xs, {}, {});
    return merge_i64_lists(sort_i64_list(al_head(halves)), sort_i64_list(al_tail(halves)), {});
  }
}

/// Collect processes for sorted ascending IDs from procs map.
// local
[[nodiscard]] std::vector<ObsProcess> collect_procs_by_ids(std::unordered_map<int64_t, ObsProcess> procs, std::vector<int64_t> ids, std::vector<ObsProcess> acc) {
  if (al_list_empty(ids)) {
    return al_reverse(acc);
  } else if (al_has(procs, al_head(ids))) {
    return collect_procs_by_ids(procs, al_tail(ids), al_cons(al_get(procs, al_head(ids)), acc));
  } else {
    return collect_procs_by_ids(procs, al_tail(ids), acc);
  }
}

/// Return all tracked processes ordered by registration ID.
// local
[[nodiscard]] std::vector<ObsProcess> state_processes(ObsState st) {
  const auto procs = st.procs;
  return collect_procs_by_ids(procs, sort_i64_list(al_map_keys(procs)), {});
}

/// Collect supervisor nodes for sorted ascending IDs from sups map.
// local
[[nodiscard]] std::vector<ObsSupNode> collect_sups_by_ids(std::unordered_map<int64_t, ObsSupNode> sups, std::vector<int64_t> ids, std::vector<ObsSupNode> acc) {
  if (al_list_empty(ids)) {
    return al_reverse(acc);
  } else if (al_has(sups, al_head(ids))) {
    return collect_sups_by_ids(sups, al_tail(ids), al_cons(al_get(sups, al_head(ids)), acc));
  } else {
    return collect_sups_by_ids(sups, al_tail(ids), acc);
  }
}

/// Return all tracked supervisor nodes ordered by registration ID.
// local
[[nodiscard]] std::vector<ObsSupNode> state_supervisors(ObsState st) {
  const auto sups = st.sups;
  return collect_sups_by_ids(sups, sort_i64_list(al_map_keys(sups)), {});
}

/// Count live and dead processes in procs list as (live . dead).
// local
[[nodiscard]] std::pair<int64_t, int64_t> count_status_loop(std::vector<ObsProcess> ps, int64_t live, int64_t dead) {
  if (al_list_empty(ps)) {
    return std::pair<int64_t, int64_t>{live, dead};
  } else if (al_eq(al_head(ps).status, al_sym("alive"))) {
    return count_status_loop(al_tail(ps), al_fx_add(live, int64_t{1}), dead);
  } else {
    return count_status_loop(al_tail(ps), live, al_fx_add(dead, int64_t{1}));
  }
}

/// Compute an ObsSummary snapshot from current engine state and monotonic elapsed time.
// local
[[nodiscard]] ObsSummary compute_summary(ObsState st, int64_t now_ms) {
  const auto ps = state_processes(st);
  const auto ld = count_status_loop(ps, int64_t{0}, int64_t{0});
  const auto live = al_head(ld);
  const auto dead = al_tail(ld);
  const auto ring = st.ring;
  const auto total_ev = al_fx_sub(ring.next_seq, int64_t{1});
  const auto ev_cnt = ring_count(ring);
  const auto ev_cap = ring.cap;
  const auto total_msgs = st.total_messages;
  const auto tput = al_if((now_ms > int64_t{0}), [&]() { return al_div((total_msgs * int64_t{1000}), now_ms); }, [&]() { return int64_t{0}; });
  const auto sup_cnt = al_len(st.sups);
  const auto ws_cnt = al_len(st.ws_subs);
  return make_obssummary(
    live,
    dead,
    st.crashes,
    al_fx_add(live, dead),
    total_msgs,
    total_ev,
    ev_cnt,
    ev_cap,
    now_ms,
    tput,
    sup_cnt,
    ws_cnt
  );
}

/// Serialize a list of strings as a JSON string array.
// local
[[nodiscard]] std::string json_str_list_loop(std::vector<std::string> xs, std::vector<std::string> acc) {
  if (al_list_empty(xs)) {
    return al_cat("[", join_str(al_reverse(acc), ","), "]");
  } else {
    return json_str_list_loop(al_tail(xs), al_cons(json_str(al_head(xs)), acc));
  }
}

/// Build static JSON field prefixes; values must already be JSON-encoded expressions.
// macro
[[nodiscard]] AlVal obs_json_object(const std::vector<AlVal>& fields) {
  const auto parts = [=](auto loop, auto remaining, auto prefix, auto acc) -> AlVal {
    if (al_is_null(remaining)) {
      return al_reverse(al_cons("}", acc));
    } else {
      const auto field = al_head(remaining);
      return loop(
        loop,
        al_tail(remaining),
        ",",
        al_cons(al_head(al_tail(field)), al_cons(al_cat(prefix, "\"", al_head(field), "\":"), acc))
      );
    }
  };
  if (al_list_empty(fields)) {
    return "{}";
  } else {
    return al_quasiquote(sexp(
      al_sym("bytes-concat"),
      sexp(al_sym("list"), al_unquote_splice(parts(parts, fields, "{", nullptr)))
    ));
  }
}

/// Serialize an ObsSummary record into a JSON object string.
// local
[[nodiscard]] std::string summary_to_json(ObsSummary s, std::string node_name, bool allow_kill) {
  return obs_json_object(
    "node"(json_str(node_name)),
    "live"(al_str(s.live)),
    "dead"(al_str(s.dead)),
    "crashes"(al_str(s.crashes)),
    "total_registered"(al_str(s.total_registered)),
    "total_messages"(al_str(s.total_messages)),
    "total_events"(al_str(s.total_events)),
    "event_count"(al_str(s.event_count)),
    "event_cap"(al_str(s.event_cap)),
    "uptime_ms"(al_str(s.uptime_ms)),
    "throughput_per_sec"(al_str(s.throughput_per_sec)),
    "supervisors"(al_str(s.supervisors)),
    "ws_clients"(al_str(s.ws_clients)),
    "allow_kill"((allow_kill ? "true" : "false"))
  );
}

/// Serialize one ObsProcess record into a JSON object string with live uptime calculation.
// local
[[nodiscard]] std::string process_to_json(ObsProcess p, int64_t now_ms) {
  const auto alive_p = al_eq(p.status, al_sym("alive"));
  const auto end_ms = al_if(al_truthy(alive_p), [&]() { return now_ms; }, [&]() { return p.exited_ms; });
  const auto up0 = al_fx_sub(end_ms, p.registered_ms);
  const auto up_ms = al_if((up0 < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return up0; });
  return obs_json_object(
    "id"(al_str(p.id)),
    "pid"(json_str(al_cat("pid#", al_str(p.id)))),
    "name"(json_str(p.name)),
    "status"(json_str((al_truthy(alive_p) ? "alive" : "dead"))),
    "role"(json_str(p.role)),
    "tags"(json_str_list_loop(p.tags, {})),
    "msg_count"(al_str(p.msg_count)),
    "latency_us"(al_str(p.latency_us)),
    "uptime_ms"(al_str(up_ms)),
    "registered_ms"(al_str(p.registered_ms)),
    "exited_ms"(al_str(p.exited_ms)),
    "exit_reason"(json_str(p.exit_reason))
  );
}

/// Serialize a list of ObsProcess records into a JSON array string.
// local
[[nodiscard]] std::string processes_to_json_loop(std::vector<ObsProcess> ps, int64_t now_ms, std::vector<std::string> acc) {
  if (al_list_empty(ps)) {
    return al_cat("[", join_str(al_reverse(acc), ","), "]");
  } else {
    return processes_to_json_loop(
      al_tail(ps),
      now_ms,
      al_cons(process_to_json(al_head(ps), now_ms), acc)
    );
  }
}

/// Serialize one ObsEvent record into a JSON object string.
// local
[[nodiscard]] std::string event_to_json(ObsEvent ev) {
  return obs_json_object(
    "seq"(al_str(ev.seq)),
    "ts_ms"(al_str(ev.ts_ms)),
    "kind"(json_str(ev.kind)),
    "pid_id"(al_str(ev.pid_id)),
    "name"(json_str(ev.name)),
    "detail"(json_str(ev.detail)),
    "latency_us"(al_str(ev.latency_us))
  );
}

/// Serialize a list of ObsEvent records into a JSON array string.
// local
[[nodiscard]] std::string events_to_json_loop(std::vector<ObsEvent> evs, std::vector<std::string> acc) {
  if (al_list_empty(evs)) {
    return al_cat("[", join_str(al_reverse(acc), ","), "]");
  } else {
    return events_to_json_loop(al_tail(evs), al_cons(event_to_json(al_head(evs)), acc));
  }
}

/// Serialize child process references for a supervisor node as JSON objects.
// local
[[nodiscard]] std::string sup_child_procs_json(std::vector<int64_t> child_ids, std::unordered_map<int64_t, ObsProcess> procs, std::vector<std::string> acc) {
  if (al_list_empty(child_ids)) {
    return al_cat("[", join_str(al_reverse(acc), ","), "]");
  } else {
    const auto cid = al_head(child_ids);
    const auto item = [&]() -> AlVal {
      if (al_has(procs, cid)) {
        const auto p = al_get(procs, cid);
        return al_bytes_concat(al_list(
          "{\"id\":",
          al_str(cid),
          ",\"name\":",
          json_str(p.name),
          ",\"status\":",
          json_str((al_eq(p.status, al_sym("alive")) ? "alive" : "dead")),
          ",\"role\":",
          json_str(p.role),
          "}"
        ));
      } else {
        return al_bytes_concat(al_list(
          "{\"id\":",
          al_str(cid),
          ",\"name\":",
          json_str(al_cat("actor#", al_str(cid))),
          ",\"status\":\"unknown\",\"role\":\"actor\"}"
        ));
      }
    }();
    return sup_child_procs_json(al_tail(child_ids), procs, al_cons(item, acc));
  }
}

/// Filter supervisor nodes whose parent-id equals target-parent.
// local
[[nodiscard]] std::vector<ObsSupNode> filter_child_sups(std::vector<ObsSupNode> nodes, int64_t target_parent, std::vector<ObsSupNode> acc) {
  if (al_list_empty(nodes)) {
    return al_reverse(acc);
  } else {
    const auto n = al_head(nodes);
    if (n.parent_id == target_parent) {
      return filter_child_sups(al_tail(nodes), target_parent, al_cons(n, acc));
    } else {
      return filter_child_sups(al_tail(nodes), target_parent, acc);
    }
  }
}

/// Serialize one supervisor node and its nested sub-supervisors (bounded depth for cycle safety).
// local
[[nodiscard]] std::string sup_node_to_json(ObsSupNode node, std::vector<ObsSupNode> all_sups, std::unordered_map<int64_t, ObsProcess> procs, int64_t depth) {
  const auto sub_sups = al_if((depth <= int64_t{0}), [&]() { return nullptr; }, [&]() { return filter_child_sups(all_sups, node.id, {}); });
  const auto sub_json = sup_list_to_json(sub_sups, all_sups, procs, al_fx_sub(depth, int64_t{1}), {});
  return al_bytes_concat(al_list(
    "{\"id\":",
    al_str(node.id),
    ",\"pid\":",
    json_str(al_cat("sup#", al_str(node.id))),
    ",\"name\":",
    json_str(node.name),
    ",\"strategy\":",
    json_str(node.strategy),
    ",\"parent_id\":",
    al_str(node.parent_id),
    ",\"restarts\":",
    al_str(node.restarts),
    ",\"health\":",
    json_str(node.health),
    ",\"children\":",
    sup_child_procs_json(node.children, procs, {}),
    ",\"sub_supervisors\":",
    sub_json,
    "}"
  ));
}

/// Serialize a list of supervisor nodes into a JSON array string.
// local
[[nodiscard]] std::string sup_list_to_json(std::vector<ObsSupNode> nodes, std::vector<ObsSupNode> all_sups, std::unordered_map<int64_t, ObsProcess> procs, int64_t depth, std::vector<std::string> acc) {
  if (al_list_empty(nodes)) {
    return al_cat("[", join_str(al_reverse(acc), ","), "]");
  } else {
    return sup_list_to_json(
      al_tail(nodes),
      all_sups,
      procs,
      depth,
      al_cons(sup_node_to_json(al_head(nodes), all_sups, procs, depth), acc)
    );
  }
}

/// Serialize the full supervisor topology starting from root supervisors (parent-id == 0).
// local
[[nodiscard]] std::string tree_to_json(ObsState st) {
  const auto all_sups = state_supervisors(st);
  const auto roots = filter_child_sups(all_sups, int64_t{0}, {});
  return sup_list_to_json(roots, all_sups, st.procs, int64_t{16}, {});
}

/// Serialize a full live snapshot JSON object for WebSocket initial sync and dashboard refresh.
// local
[[nodiscard]] std::string snapshot_to_json(ObsState st, int64_t now_ms) {
  const auto opts = st.opts;
  const auto sum = compute_summary(st, now_ms);
  const auto ps = state_processes(st);
  const auto evs = ring_to_list(st.ring);
  return al_bytes_concat(al_list(
    "{\"type\":\"snapshot\",\"summary\":",
    summary_to_json(sum, opts.node_name, al_truthy(opts.allow_kill)),
    ",\"processes\":",
    processes_to_json_loop(ps, now_ms, {}),
    ",\"tree\":",
    tree_to_json(st),
    ",\"events\":",
    events_to_json_loop(evs, {}),
    "}"
  ));
}

/// Safely send a command to a WS pusher actor, catching mailbox-full errors without crashing engine.
// local
// effects: (!actors !try)
[[nodiscard]] bool try_send_ws(AlPid<WsSubCmd> sub, WsSubCmd msg) {
  const auto r = al_try([=]() -> bool {
    (void)(al_send(sub, msg));
    return true;
  });
  return (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok")));
}

/// Safely send a reply to an RPC caller without letting a full caller mailbox crash the engine.
// local
// effects: (!actors !try)
[[nodiscard]] bool try_send_reply(AlPid<ObsReply> reply_to, ObsReply rep) {
  const auto r = al_try([=]() -> bool {
    (void)(al_send(reply_to, rep));
    return true;
  });
  return (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok")));
}

/// Safely send a command to the observer engine actor, returning nil if send raises.
// local
// effects: (!actors !try)
[[nodiscard]] bool try_send_engine(AlPid<ObsCmd> engine, ObsCmd cmd) {
  const auto r = al_try([=]() -> bool {
    (void)(al_send(engine, cmd));
    return true;
  });
  return (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok")));
}

/// Non-blocking bounded broadcast to WS subscribers: drops past 64 in-flight and auto-detaches failed sends.
// local
// effects: (!actors !try)
[[nodiscard]] std::unordered_map<ObsPidKey, std::pair<AlPid<WsSubCmd>, int64_t>> ws_broadcast_loop(std::vector<ObsPidKey> keys, std::unordered_map<ObsPidKey, std::pair<AlPid<WsSubCmd>, int64_t>> subs, std::string payload) {
  if (al_list_empty(keys)) {
    return subs;
  } else {
    const auto k = al_head(keys);
    if (!(al_has(subs, k))) {
      return ws_broadcast_loop(al_tail(keys), subs, payload);
    } else {
      const auto ent = al_get(subs, k);
      const auto sub = al_head(ent);
      const auto inflight = al_tail(ent);
      if (inflight >= int64_t{64}) {
        return ws_broadcast_loop(al_tail(keys), subs, payload);
      } else if (try_send_ws(sub, WsPushJson{payload})) {
        return ws_broadcast_loop(
          al_tail(keys),
          al_put(subs, k, al_cons(sub, al_fx_add(inflight, int64_t{1}))),
          payload
        );
      } else {
        return ws_broadcast_loop(al_tail(keys), al_del(subs, k), payload);
      }
    }
  }
}

/// Broadcast a newly recorded event to all WS clients, returning the updated subscriber map.
// local
// effects: (!actors !try)
[[nodiscard]] ObsState broadcast_event(ObsState st, ObsEvent ev) {
  const auto subs = st.ws_subs;
  if (al_len(subs) == int64_t{0}) {
    return st;
  } else {
    const auto subs1 = ws_broadcast_loop(
      al_map_keys(subs),
      subs,
      al_cat("{\"type\":\"event\",\"event\":", event_to_json(ev), "}")
    );
    return obsstate_with_ws_subs(st, subs1);
  }
}

/// Send WsSubStop to all attached WebSocket subscriber actors during observer shutdown.
// local
// effects: (!actors !try)
[[nodiscard]] bool ws_stop_all_loop(std::vector<ObsPidKey> keys, std::unordered_map<ObsPidKey, std::pair<AlPid<WsSubCmd>, int64_t>> subs) {
  if (al_list_empty(keys)) {
    return true;
  } else {
    if (al_has(subs, al_head(keys))) {
      (void)(try_send_ws(al_head(al_get(subs, al_head(keys))), WsSubStop{}));
    }
    return ws_stop_all_loop(al_tail(keys), subs);
  }
}

/// Safely send a control message to a per-target watch/kill proxy actor without crashing the engine.
// local
// effects: (!actors !try)
[[nodiscard]] bool try_send_proxy(AlPid<ObsProxyCmd> px, ObsProxyCmd cmd) {
  const auto r = al_try([=]() -> bool {
    (void)(al_send(px, cmd));
    return true;
  });
  return (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok")));
}

/// Active typed watcher/kill proxy loop: relays target DOWN/exit notices to engine and 'kill on request.
// local
// effects: !actors
template <typename M = AlVal>
[[nodiscard]] AlSym obs_proxy_armed(AlPid<M> target, AlPid<ObsCmd> engine, ObsPidKey key, int64_t mref) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<ObsProxyKill>(xar_msg)) {
    (void)xar_v;
    (void)(sup::exit_actor(target, al_sym("kill")));
    return obs_proxy_armed(target, engine, key, mref);
  }
  if (const auto* xar_v = al_get_if<ObsProxyStop>(xar_msg)) {
    (void)xar_v;
    if (mref > int64_t{0}) {
      (void)(_x_acr_rt_demonitor(mref));
    }
    return al_sym("stopped");
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    const auto reason = al_head(al_tail(al_tail(xar_msg)));
    if (al_equal(p, target) && al_is_sym(reason)) {
      (void)(al_send(engine, ObsTargetDown{key, reason}));
      return al_sym("target-down");
    }
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("exit")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    const auto reason = al_head(al_tail(al_tail(xar_msg)));
    if (al_equal(p, target) && al_is_sym(reason)) {
      (void)(al_send(engine, ObsTargetDown{key, reason}));
      return al_sym("target-down");
    }
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym(":down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) &&
        (al_is_pair(al_tail(al_tail(al_tail(xar_msg)))) &&
          al_is_null(al_tail(al_tail(al_tail(al_tail(xar_msg))))))))) {
    [[maybe_unused]] const auto _ref = al_head(al_tail(xar_msg));
    const auto p = al_head(al_tail(al_tail(xar_msg)));
    const auto reason = al_head(al_tail(al_tail(al_tail(xar_msg))));
    if (al_equal(p, target) && al_is_sym(reason)) {
      (void)(al_send(engine, ObsTargetDown{key, reason}));
      return al_sym("target-down");
    }
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    if (al_equal(p, engine)) {
      if (mref > int64_t{0}) {
        (void)(_x_acr_rt_demonitor(mref));
      }
      return al_sym("engine-down");
    }
  }
  return {};
}

/// Spawn a typed watcher/kill proxy for caller actor target: installs (monitor target) synchronously before
/// returning (preventing 'noproc races on fast exits), then waits selectively for ObsProxyArm/ObsProxyStop so
/// any early 'down notice stays queued in the proxy until the engine commits registration.
// local
// effects: !actors
template <typename M = AlVal>
[[nodiscard]] AlPid<ObsProxyCmd> spawn_target_proxy(AlPid<M> target, AlPid<ObsCmd> router, ObsPidKey key) {
  const AlPid<ObsProxyAck> caller = al_self();
  const AlPid<ObsProxyCmd> px = al_spawn([=]() -> AlSym {
    const auto mr = al_monitor(target);
    (void)(al_monitor(router));
    (void)(al_send(caller, ObsProxyReady{al_self()}));
    const auto mref = al_if(al_is_int(mr), [&]() { return al_fx_add(mr, int64_t{0}); }, [&]() { return int64_t{0}; });
    const auto xar_msg = al_recv(); // recv-match
    if (const auto* xar_v = al_get_if<ObsProxyArm>(xar_msg)) {
      const auto engine = xar_v->engine;
      (void)(al_monitor(engine));
      return obs_proxy_armed(target, engine, key, mref);
    }
    if (const auto* xar_v = al_get_if<ObsProxyStop>(xar_msg)) {
      (void)xar_v;
      if (mref > int64_t{0}) {
        (void)(_x_acr_rt_demonitor(mref));
      }
      return al_sym("stopped");
    }
    if (al_is_pair(xar_msg) &&
      al_eq(al_head(xar_msg), al_sym("down")) &&
      (al_is_pair(al_tail(xar_msg)) &&
        (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
      const auto p = al_head(al_tail(xar_msg));
      if (al_equal(p, router)) {
        if (mref > int64_t{0}) {
          (void)(_x_acr_rt_demonitor(mref));
        }
        return al_sym("router-down");
      }
    }
    return {};
  }, nullptr);
  const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
  if (al_is_null(xar_msg)) {
    return px;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<ObsProxyReady>(xar_m)) {
      const auto p = xar_v->proxy;
      if (al_equal(p, px)) {
        return px;
      }
    }
    return {};
  }
}

/// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_demonitor) ref).
/// Calls (self) so stock -O2 leaf inlining never eliminates the direct call site.
// local
// effects: !actors
[[nodiscard]] bool _x_acr_rt_demonitor(int64_t ref) {
  [[maybe_unused]] const auto _s = al_self();
  if (al_is_pid(_s)) {
    return (ref >= int64_t{0});
  } else {
    return false;
  }
}

/// Return t iff target is still referenced by processes, supervisors, or active WS subscribers.
// local
[[nodiscard]] bool target_still_tracked_p(ObsState st, ObsPidKey target) {
  return (al_has(st.pid_to_id, target) ||
    al_has(st.sup_pid_to_id, target) ||
    al_has(st.ws_subs, target));
}

/// Install at most one active watch proxy for target; duplicate proxies are stopped immediately without monitoring.
// local
// effects: (!actors !try)
[[nodiscard]] std::unordered_map<ObsPidKey, AlPid<ObsProxyCmd>> ensure_monitored(std::unordered_map<ObsPidKey, AlPid<ObsProxyCmd>> mon, ObsPidKey target, AlPid<ObsProxyCmd> proxy, AlPid<ObsCmd> engine) {
  if (al_has(mon, target)) {
    (void)(try_send_proxy(proxy, ObsProxyStop{}));
    return mon;
  } else {
    (void)(try_send_proxy(proxy, ObsProxyArm{engine}));
    return al_put(mon, target, proxy);
  }
}

/// Release the watch proxy for target cleanly (stops the proxy and removes its map entry).
// local
// effects: (!actors !try)
[[nodiscard]] std::unordered_map<ObsPidKey, AlPid<ObsProxyCmd>> unwatch_target(std::unordered_map<ObsPidKey, AlPid<ObsProxyCmd>> mon, ObsPidKey target) {
  if (!(al_has(mon, target))) {
    return mon;
  } else {
    (void)(try_send_proxy(al_narrow<AlPid<ObsProxyCmd>>(al_get(mon, target)), ObsProxyStop{}));
    return al_del(mon, target);
  }
}

/// Stop all active watch proxies on observer engine shutdown.
// local
// effects: (!actors !try)
[[nodiscard]] bool unwatch_all_loop(std::vector<ObsPidKey> ks, std::unordered_map<ObsPidKey, AlPid<ObsProxyCmd>> mon) {
  if (al_list_empty(ks)) {
    return true;
  } else {
    if (al_has(mon, al_head(ks))) {
      (void)(try_send_proxy(al_narrow<AlPid<ObsProxyCmd>>(al_get(mon, al_head(ks))), ObsProxyStop{}));
    }
    return unwatch_all_loop(al_tail(ks), mon);
  }
}

/// Handle a local/proxy/remote DOWN or exit notice for actors, supervisors, or WS subs.
// local
// effects: (!io !actors !try)
[[nodiscard]] ObsState handle_down_notice(ObsState st, ObsPidKey dead_pid, AlSym reason) {
  const auto now_ms = elapsed_ms(st.start_ns);
  const auto rstr = reason_to_str(reason);
  const auto is_crash = ((!(al_eq(reason, al_sym("normal")))) && (!(al_eq(reason, al_sym("shutdown")))));
  const auto mon0 = st.monitored;
  const auto mon1 = unwatch_target(mon0, dead_pid);
  const auto subs0 = st.ws_subs;
  const auto subs1 = al_if(al_has(subs0, dead_pid), [&]() { return al_del(subs0, dead_pid); }, [&]() { return subs0; });
  const auto st0 = obsstate_with_monitored(obsstate_with_ws_subs(st, subs1), mon1);
  const auto p2id = st0.pid_to_id;
  const auto procs0 = st0.procs;
  const auto st1 = [&]() -> AlVal {
    if (al_has(p2id, dead_pid)) {
      const auto id = al_get(p2id, dead_pid);
      if (al_has(procs0, id)) {
        const auto p = al_get(procs0, id);
        const auto was_alive = al_eq(p.status, al_sym("alive"));
        if (!al_truthy(was_alive)) {
          return st0;
        } else {
          const auto p2 = make_obsprocess(
            p.id,
            p.pid,
            p.name,
            al_sym("dead"),
            p.role,
            p.tags,
            p.msg_count,
            p.latency_us,
            p.registered_ms,
            now_ms,
            rstr
          );
          const auto dq = evict_dead_loop(
            al_put(procs0, id, p2),
            p2id,
            st0.dead_head,
            al_cons(id, st0.dead_tail),
            al_fx_add(st0.dead_count, int64_t{1}),
            al_fx_add(st0.dead_q_len, int64_t{1}),
            st0.max_dead
          );
          const auto ev_kind = (al_truthy(is_crash) ? "crash" : "exit");
          const auto pr = ring_push(st0.ring, now_ms, ev_kind, id, p.name, rstr, int64_t{0});
          const auto new_crashes = al_if(al_truthy(is_crash), [&]() { return al_fx_add(st0.crashes, int64_t{1}); }, [&]() { return st0.crashes; });
          const auto next_st = make_obsstate(
            st0.start_ns,
            st0.opts,
            st0.http_port,
            st0.my_node,
            st0.next_id,
            st0.next_sup_id,
            dq.procs,
            dq.p2id,
            mon1,
            dq.head,
            dq.tail,
            dq.count,
            dq.q_len,
            st0.max_dead,
            st0.sups,
            st0.sup_pid_to_id,
            st0.sup_dead_head,
            st0.sup_dead_tail,
            st0.sup_dead_count,
            st0.sup_dead_q_len,
            st0.max_dead_sups,
            al_head(pr),
            st0.total_messages,
            new_crashes,
            subs1
          );
          return broadcast_event(next_st, al_tail(pr));
        }
      } else {
        return st0;
      }
    } else {
      return st0;
    }
  }();
  const auto sp2id = st1.sup_pid_to_id;
  const auto sups0 = st1.sups;
  if (al_has(sp2id, dead_pid)) {
    const auto sid = al_get(sp2id, dead_pid);
    if (al_has(sups0, sid)) {
      const auto sn = al_get(sups0, sid);
      if (al_equal(sn.health, "dead")) {
        return st1;
      } else {
        const auto sn2 = obssupnode_with_health(sn, "dead");
        const auto sdq = evict_dead_sups_loop(
          al_put(sups0, sid, sn2),
          sp2id,
          st1.sup_dead_head,
          al_cons(sid, st1.sup_dead_tail),
          al_fx_add(st1.sup_dead_count, int64_t{1}),
          al_fx_add(st1.sup_dead_q_len, int64_t{1}),
          st1.max_dead_sups
        );
        const auto pr = ring_push(
          st1.ring,
          now_ms,
          (al_truthy(is_crash) ? al_str("crash") : al_str("exit")),
          sid,
          sn.name,
          al_cat("supervisor:", rstr),
          int64_t{0}
        );
        const auto next_st = make_obsstate(
          st1.start_ns,
          st1.opts,
          st1.http_port,
          st1.my_node,
          st1.next_id,
          st1.next_sup_id,
          st1.procs,
          st1.pid_to_id,
          st1.monitored,
          st1.dead_head,
          st1.dead_tail,
          st1.dead_count,
          st1.dead_q_len,
          st1.max_dead,
          sdq.sups,
          sdq.sp2id,
          sdq.head,
          sdq.tail,
          sdq.count,
          sdq.q_len,
          st1.max_dead_sups,
          al_head(pr),
          st1.total_messages,
          st1.crashes,
          st1.ws_subs
        );
        return broadcast_event(next_st, al_tail(pr));
      }
    } else {
      return st1;
    }
  } else {
    return st1;
  }
}

/// Handle ObsReg: assign/update process entry, deduplicate watches, preserve dead status on re-reg.
// local
// effects: (!io !actors !try)
[[nodiscard]] ObsState handle_reg(ObsState st, AlPid<ObsReply> reply_to, int64_t ref, ObsPidKey target, AlPid<ObsProxyCmd> proxy, std::string name, std::string role, std::vector<std::string> tags) {
  const auto now_ms = elapsed_ms(st.start_ns);
  const auto p2id = st.pid_to_id;
  const auto procs0 = st.procs;
  const auto existing = al_has(p2id, target);
  const auto id = al_if(al_truthy(existing), [&]() { return al_get(p2id, target); }, [&]() { return st.next_id; });
  const auto next_id = al_if(al_truthy(existing), [&]() { return st.next_id; }, [&]() { return al_fx_add(id, int64_t{1}); });
  const auto old_p = al_if((al_truthy(existing) && al_has(procs0, id)), [&]() { return al_get(procs0, id); }, [&]() { return nullptr; });
  const auto was_dead = ((!al_is_null(old_p)) && (!(al_eq(old_p.status, al_sym("alive")))));
  const auto proc = [&]() -> AlVal {
    if (al_truthy(was_dead)) {
      return make_obsprocess(
        id,
        target,
        name,
        al_sym("dead"),
        role,
        tags,
        old_p.msg_count,
        old_p.latency_us,
        old_p.registered_ms,
        old_p.exited_ms,
        old_p.exit_reason
      );
    } else {
      return make_obsprocess(
        id,
        target,
        name,
        al_sym("alive"),
        role,
        tags,
        int64_t{0},
        int64_t{0},
        now_ms,
        int64_t{0},
        ""
      );
    }
  }();
  const auto mon1 = [&]() -> AlVal {
    if (al_truthy(was_dead)) {
      (void)(try_send_proxy(proxy, ObsProxyStop{}));
      return st.monitored;
    } else {
      return ensure_monitored(st.monitored, target, proxy, al_self());
    }
  }();
  const auto pr = ring_push(st.ring, now_ms, "register", id, name, role, int64_t{0});
  const auto st1 = make_obsstate(
    st.start_ns,
    st.opts,
    st.http_port,
    st.my_node,
    next_id,
    st.next_sup_id,
    al_put(procs0, id, proc),
    al_put(p2id, target, id),
    mon1,
    st.dead_head,
    st.dead_tail,
    st.dead_count,
    st.dead_q_len,
    st.max_dead,
    st.sups,
    st.sup_pid_to_id,
    st.sup_dead_head,
    st.sup_dead_tail,
    st.sup_dead_count,
    st.sup_dead_q_len,
    st.max_dead_sups,
    al_head(pr),
    st.total_messages,
    st.crashes,
    st.ws_subs
  );
  const auto next_st = broadcast_event(st1, al_tail(pr));
  (void)(try_send_reply(reply_to, ObsIdReply{ref, id}));
  return next_st;
}

/// Handle ObsUnreg: remove target from registry, compact dead queue, and release runtime watch if unused.
// local
// effects: (!io !actors !try)
[[nodiscard]] ObsState handle_unreg(ObsState st, AlPid<ObsReply> reply_to, int64_t ref, ObsPidKey target) {
  const auto p2id = st.pid_to_id;
  if (!(al_has(p2id, target))) {
    (void)(try_send_reply(reply_to, ObsAck{ref, false}));
    return st;
  } else {
    const auto now_ms = elapsed_ms(st.start_ns);
    const auto id = al_get(p2id, target);
    const auto procs0 = st.procs;
    const auto has_p = al_has(procs0, id);
    const auto old_p = al_if(al_truthy(has_p), [&]() { return al_get(procs0, id); }, [&]() { return nullptr; });
    const auto pname = al_if(al_is_null(old_p), [&]() { return ""; }, [&]() { return old_p.name; });
    const auto was_dead = ((!al_is_null(old_p)) && (!(al_eq(old_p.status, al_sym("alive")))));
    const auto dc1 = al_if((al_truthy(was_dead) && (st.dead_count > int64_t{0})), [&]() { return al_fx_sub(st.dead_count, int64_t{1}); }, [&]() { return st.dead_count; });
    const auto procs1 = al_if(al_truthy(has_p), [&]() { return al_del(procs0, id); }, [&]() { return procs0; });
    const auto p2id1 = al_del(p2id, target);
    const auto dq = compact_dead_queue(
      procs1,
      p2id1,
      st.dead_head,
      st.dead_tail,
      dc1,
      st.dead_q_len,
      st.max_dead
    );
    const auto still_tracked = (al_has(st.sup_pid_to_id, target) || al_has(st.ws_subs, target));
    const auto mon1 = al_if(al_truthy(still_tracked), [&]() { return st.monitored; }, [&]() { return unwatch_target(st.monitored, target); });
    const auto pr = ring_push(st.ring, now_ms, "unregister", id, pname, "unregistered", int64_t{0});
    const auto st1 = make_obsstate(
      st.start_ns,
      st.opts,
      st.http_port,
      st.my_node,
      st.next_id,
      st.next_sup_id,
      dq.procs,
      dq.p2id,
      mon1,
      dq.head,
      dq.tail,
      dq.count,
      dq.q_len,
      st.max_dead,
      st.sups,
      st.sup_pid_to_id,
      st.sup_dead_head,
      st.sup_dead_tail,
      st.sup_dead_count,
      st.sup_dead_q_len,
      st.max_dead_sups,
      al_head(pr),
      st.total_messages,
      st.crashes,
      st.ws_subs
    );
    const auto next_st = broadcast_event(st1, al_tail(pr));
    (void)(try_send_reply(reply_to, ObsAck{ref, true}));
    return next_st;
  }
}

/// Handle ObsMetric: update message count and latency sample for target actor and global counter.
// local
// effects: (!io !actors !try)
[[nodiscard]] ObsState handle_metric(ObsState st, AlPid<ObsReply> reply_to, int64_t ref, ObsPidKey target, int64_t msg_delta, int64_t latency_us) {
  const auto p2id = st.pid_to_id;
  if (!(al_has(p2id, target))) {
    (void)(try_send_reply(reply_to, ObsAck{ref, false}));
    return st;
  } else {
    const auto id = al_get(p2id, target);
    const auto procs0 = st.procs;
    if (!(al_has(procs0, id))) {
      (void)(try_send_reply(reply_to, ObsAck{ref, false}));
      return st;
    } else {
      const auto p = al_get(procs0, id);
      const auto delta = ((msg_delta < int64_t{0}) ? int64_t{0} : msg_delta);
      const auto lat = ((latency_us < int64_t{0}) ? int64_t{0} : latency_us);
      const auto p2 = make_obsprocess(
        p.id,
        p.pid,
        p.name,
        p.status,
        p.role,
        p.tags,
        al_fx_add(p.msg_count, delta),
        al_if((lat > int64_t{0}), [&]() { return lat; }, [&]() { return p.latency_us; }),
        p.registered_ms,
        p.exited_ms,
        p.exit_reason
      );
      const auto next_st = obsstate_with_total_messages(
        obsstate_with_procs(st, al_put(procs0, id, p2)),
        al_fx_add(st.total_messages, delta)
      );
      (void)(try_send_reply(reply_to, ObsAck{ref, true}));
      return next_st;
    }
  }
}

/// Handle ObsRecordEvent: append a custom trace or latency event to the bounded ring buffer.
// local
// effects: (!io !actors !try)
[[nodiscard]] ObsState handle_record_event(ObsState st, AlPid<ObsReply> reply_to, int64_t ref, std::string kind, int64_t pid_id, std::string name, std::string detail, int64_t latency_us) {
  const auto now_ms = elapsed_ms(st.start_ns);
  const auto pr = ring_push(st.ring, now_ms, kind, pid_id, name, detail, latency_us);
  const auto next_st = broadcast_event(obsstate_with_ring(st, al_head(pr)), al_tail(pr));
  (void)(try_send_reply(reply_to, ObsIdReply{ref, al_tail(pr).seq}));
  return next_st;
}

/// Handle ObsRegSup: register or update a supervisor node, deduplicate watches, preserve dead status on re-reg.
// local
// effects: (!io !actors !try)
[[nodiscard]] ObsState handle_reg_sup(ObsState st, AlPid<ObsReply> reply_to, int64_t ref, ObsPidKey sup_pid, AlPid<ObsProxyCmd> proxy, std::string name, std::string strategy, int64_t parent_id, std::vector<int64_t> children, int64_t restarts, std::string health) {
  const auto now_ms = elapsed_ms(st.start_ns);
  const auto sp2id = st.sup_pid_to_id;
  const auto sups0 = st.sups;
  const auto existing = al_has(sp2id, sup_pid);
  const auto sid = al_if(al_truthy(existing), [&]() { return al_get(sp2id, sup_pid); }, [&]() { return st.next_sup_id; });
  const auto next_sid = al_if(al_truthy(existing), [&]() { return st.next_sup_id; }, [&]() { return al_fx_add(sid, int64_t{1}); });
  const auto old_sn = al_if((al_truthy(existing) && al_has(sups0, sid)), [&]() { return al_get(sups0, sid); }, [&]() { return nullptr; });
  const auto was_dead = ((!al_is_null(old_sn)) && al_equal(old_sn.health, "dead"));
  const auto node = make_obssupnode(
    sid,
    sup_pid,
    name,
    strategy,
    parent_id,
    children,
    restarts,
    al_if(al_truthy(was_dead), [&]() { return "dead"; }, [&]() { return health; })
  );
  const auto mon1 = [&]() -> AlVal {
    if (al_truthy(was_dead)) {
      (void)(try_send_proxy(proxy, ObsProxyStop{}));
      return st.monitored;
    } else {
      return ensure_monitored(st.monitored, sup_pid, proxy, al_self());
    }
  }();
  const auto pr = ring_push(st.ring, now_ms, "supervisor", sid, name, strategy, int64_t{0});
  const auto st1 = make_obsstate(
    st.start_ns,
    st.opts,
    st.http_port,
    st.my_node,
    st.next_id,
    next_sid,
    st.procs,
    st.pid_to_id,
    mon1,
    st.dead_head,
    st.dead_tail,
    st.dead_count,
    st.dead_q_len,
    st.max_dead,
    al_put(sups0, sid, node),
    al_put(sp2id, sup_pid, sid),
    st.sup_dead_head,
    st.sup_dead_tail,
    st.sup_dead_count,
    st.sup_dead_q_len,
    st.max_dead_sups,
    al_head(pr),
    st.total_messages,
    st.crashes,
    st.ws_subs
  );
  const auto next_st = broadcast_event(st1, al_tail(pr));
  (void)(try_send_reply(reply_to, ObsIdReply{ref, sid}));
  return next_st;
}

/// Handle ObsUnregSup: remove a supervisor node, compact dead-sup queue, and release runtime watch if unused.
// local
// effects: (!io !actors !try)
[[nodiscard]] ObsState handle_unreg_sup(ObsState st, AlPid<ObsReply> reply_to, int64_t ref, ObsPidKey sup_pid) {
  const auto sp2id = st.sup_pid_to_id;
  if (!(al_has(sp2id, sup_pid))) {
    (void)(try_send_reply(reply_to, ObsAck{ref, false}));
    return st;
  } else {
    const auto now_ms = elapsed_ms(st.start_ns);
    const auto sid = al_get(sp2id, sup_pid);
    const auto sups0 = st.sups;
    const auto has_sn = al_has(sups0, sid);
    const auto old_sn = al_if(al_truthy(has_sn), [&]() { return al_get(sups0, sid); }, [&]() { return nullptr; });
    const auto sname = al_if(al_is_null(old_sn), [&]() { return ""; }, [&]() { return old_sn.name; });
    const auto was_dead = ((!al_is_null(old_sn)) && al_equal(old_sn.health, "dead"));
    const auto sdc1 = al_if((al_truthy(was_dead) && (st.sup_dead_count > int64_t{0})), [&]() { return al_fx_sub(st.sup_dead_count, int64_t{1}); }, [&]() { return st.sup_dead_count; });
    const auto sups1 = al_if(al_truthy(has_sn), [&]() { return al_del(sups0, sid); }, [&]() { return sups0; });
    const auto sp2id1 = al_del(sp2id, sup_pid);
    const auto sdq = compact_dead_sup_queue(
      sups1,
      sp2id1,
      st.sup_dead_head,
      st.sup_dead_tail,
      sdc1,
      st.sup_dead_q_len,
      st.max_dead_sups
    );
    const auto still_tracked = (al_has(st.pid_to_id, sup_pid) || al_has(st.ws_subs, sup_pid));
    const auto mon1 = al_if(al_truthy(still_tracked), [&]() { return st.monitored; }, [&]() { return unwatch_target(st.monitored, sup_pid); });
    const auto pr = ring_push(
      st.ring,
      now_ms,
      "unregister-supervisor",
      sid,
      sname,
      "unregistered",
      int64_t{0}
    );
    const auto st1 = make_obsstate(
      st.start_ns,
      st.opts,
      st.http_port,
      st.my_node,
      st.next_id,
      st.next_sup_id,
      st.procs,
      st.pid_to_id,
      mon1,
      st.dead_head,
      st.dead_tail,
      st.dead_count,
      st.dead_q_len,
      st.max_dead,
      sdq.sups,
      sdq.sp2id,
      sdq.head,
      sdq.tail,
      sdq.count,
      sdq.q_len,
      st.max_dead_sups,
      al_head(pr),
      st.total_messages,
      st.crashes,
      st.ws_subs
    );
    const auto next_st = broadcast_event(st1, al_tail(pr));
    (void)(try_send_reply(reply_to, ObsAck{ref, true}));
    return next_st;
  }
}

/// Handle ObsRecordRestart: increment supervisor restart counter and append a restart event.
// local
// effects: (!io !actors !try)
[[nodiscard]] ObsState handle_record_restart(ObsState st, AlPid<ObsReply> reply_to, int64_t ref, int64_t sup_id, std::string detail) {
  const auto sups0 = st.sups;
  if (!(al_has(sups0, sup_id))) {
    (void)(try_send_reply(reply_to, ObsAck{ref, false}));
    return st;
  } else {
    const auto now_ms = elapsed_ms(st.start_ns);
    const auto sn = al_get(sups0, sup_id);
    const auto sn2 = obssupnode_with_restarts(sn, al_fx_add(sn.restarts, int64_t{1}));
    const auto pr = ring_push(st.ring, now_ms, "restart", sup_id, sn.name, detail, int64_t{0});
    const auto st1 = obsstate_with_ring(obsstate_with_sups(st, al_put(sups0, sup_id, sn2)), al_head(pr));
    const auto next_st = broadcast_event(st1, al_tail(pr));
    (void)(try_send_reply(reply_to, ObsAck{ref, true}));
    return next_st;
  }
}

/// Handle ObsKillById: enforce allow-kill, Origin match, and forbid killing main/remote/engine PIDs.
// local
// effects: (!io !actors !try)
[[nodiscard]] ObsState handle_kill_by_id(ObsState st, AlPid<ObsReply> reply_to, int64_t ref, int64_t id, std::string origin) {
  if (!al_truthy(st.opts.allow_kill)) {
    (void)(try_send_reply(
      reply_to,
      ObsKillReply{ref, int64_t{403}, "{\"ok\":false,\"error\":\"kill_disabled\"}"}
    ));
    return st;
  } else if (!(al_truthy(allowed_origin_p(origin, st.http_port)))) {
    (void)(try_send_reply(
      reply_to,
      ObsKillReply{ref, int64_t{403}, "{\"ok\":false,\"error\":\"forbidden_origin\"}"}
    ));
    return st;
  } else if (!(al_has(st.procs, id))) {
    (void)(try_send_reply(
      reply_to,
      ObsKillReply{ref, int64_t{404}, "{\"ok\":false,\"error\":\"not_found\"}"}
    ));
    return st;
  } else {
    const auto p = al_get(st.procs, id);
    const auto target = p.pid;
    const auto parts = parse_pid_parts(target);
    const auto dst_node = al_head(parts);
    const auto dst_local = al_tail(parts);
    const auto my_node = st.my_node;
    if (!(al_eq(p.status, al_sym("alive")))) {
      (void)(try_send_reply(
        reply_to,
        ObsKillReply{ref, int64_t{409}, "{\"ok\":false,\"error\":\"already_dead\"}"}
      ));
      return st;
    } else if ((dst_node > int64_t{0}) && (!(dst_node == my_node))) {
      (void)(try_send_reply(
        reply_to,
        ObsKillReply{ref, int64_t{400}, "{\"ok\":false,\"error\":\"cannot_kill_remote\"}"}
      ));
      return st;
    } else if (dst_local == int64_t{1}) {
      (void)(try_send_reply(
        reply_to,
        ObsKillReply{ref, int64_t{403}, "{\"ok\":false,\"error\":\"cannot_kill_main\"}"}
      ));
      return st;
    } else if (al_equal(target, al_str(al_self()))) {
      (void)(try_send_reply(
        reply_to,
        ObsKillReply{ref, int64_t{403}, "{\"ok\":false,\"error\":\"cannot_kill_observer\"}"}
      ));
      return st;
    } else {
      const auto now_ms = elapsed_ms(st.start_ns);
      const auto mon = st.monitored;
      [[maybe_unused]] const auto _k = al_if(al_has(mon, target), [&]() { return try_send_proxy(al_narrow<AlPid<ObsProxyCmd>>(al_get(mon, target)), ObsProxyKill{}); }, [&]() { return nullptr; });
      const auto pr = ring_push(st.ring, now_ms, "kill", id, p.name, "api_kill", int64_t{0});
      const auto next_st = broadcast_event(obsstate_with_ring(st, al_head(pr)), al_tail(pr));
      (void)(try_send_reply(
        reply_to,
        ObsKillReply{ref, int64_t{200}, al_cat("{\"ok\":true,\"killed_id\":", al_str(id), ",\"name\":", json_str(p.name), "}")}
      ));
      return next_st;
    }
  }
}

/// Main tail-recursive observer engine actor loop using recv-match TCO for O(1) stack.
// local
// effects: (!io !actors !try)
[[nodiscard]] AlSym obs_engine_loop(ObsState st) {
  const auto xar_msg = al_recv(); // recv-match
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    const auto reason = al_head(al_tail(al_tail(xar_msg)));
    if (al_is_pid(p) && al_is_sym(reason)) {
      return obs_engine_loop(handle_down_notice(st, al_str(p), reason));
    } else {
      return obs_engine_loop(st);
    }
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("exit")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    const auto reason = al_head(al_tail(al_tail(xar_msg)));
    if (al_is_pid(p) && al_is_sym(reason)) {
      return obs_engine_loop(handle_down_notice(st, al_str(p), reason));
    } else {
      return obs_engine_loop(st);
    }
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym(":down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) &&
        (al_is_pair(al_tail(al_tail(al_tail(xar_msg)))) &&
          al_is_null(al_tail(al_tail(al_tail(al_tail(xar_msg))))))))) {
    [[maybe_unused]] const auto _ref = al_head(al_tail(xar_msg));
    const auto p = al_head(al_tail(al_tail(xar_msg)));
    const auto reason = al_head(al_tail(al_tail(al_tail(xar_msg))));
    if (al_is_pid(p) && al_is_sym(reason)) {
      return obs_engine_loop(handle_down_notice(st, al_str(p), reason));
    } else {
      return obs_engine_loop(st);
    }
  }
  if (const auto* xar_v = al_get_if<ObsTargetDown>(xar_msg)) {
    const auto target = xar_v->target;
    const auto reason = xar_v->reason;
    return obs_engine_loop(handle_down_notice(st, target, reason));
  }
  if (const auto* xar_v = al_get_if<ObsSetHttpPort>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    const auto port = xar_v->port;
    (void)(try_send_reply(reply_to, ObsAck{ref, true}));
    return obs_engine_loop(obsstate_with_http_port(st, port));
  }
  if (const auto* xar_v = al_get_if<ObsGetHttpPort>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    (void)(try_send_reply(reply_to, ObsIdReply{ref, st.http_port}));
    return obs_engine_loop(st);
  }
  if (const auto* xar_v = al_get_if<ObsReg>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    const auto target = xar_v->target;
    const auto proxy = xar_v->proxy;
    const auto name = xar_v->name;
    const auto role = xar_v->role;
    const auto tags = xar_v->tags;
    return obs_engine_loop(handle_reg(st, reply_to, ref, target, proxy, name, role, tags));
  }
  if (const auto* xar_v = al_get_if<ObsUnreg>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    const auto target = xar_v->target;
    return obs_engine_loop(handle_unreg(st, reply_to, ref, target));
  }
  if (const auto* xar_v = al_get_if<ObsMetric>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    const auto target = xar_v->target;
    const auto msg_delta = xar_v->msg_delta;
    const auto latency_us = xar_v->latency_us;
    return obs_engine_loop(handle_metric(st, reply_to, ref, target, msg_delta, latency_us));
  }
  if (const auto* xar_v = al_get_if<ObsRecordEvent>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    const auto kind = xar_v->kind;
    const auto pid_id = xar_v->pid_id;
    const auto name = xar_v->name;
    const auto detail = xar_v->detail;
    const auto latency_us = xar_v->latency_us;
    return obs_engine_loop(handle_record_event(st, reply_to, ref, kind, pid_id, name, detail, latency_us));
  }
  if (const auto* xar_v = al_get_if<ObsGetProcesses>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    (void)(try_send_reply(reply_to, ObsProcessesReply{ref, state_processes(st)}));
    return obs_engine_loop(st);
  }
  if (const auto* xar_v = al_get_if<ObsGetProcessInfo>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    const auto target = xar_v->target;
    {
      const auto p2id = st.pid_to_id;
      if (al_has(p2id, target)) {
        const auto id = al_get(p2id, target);
        (void)(try_send_reply(
          reply_to,
          ObsProcInfoReply{ref, al_if(al_has(st.procs, id), [&]() { return al_get(st.procs, id); }, [&]() { return nullptr; })}
        ));
      } else {
        (void)(try_send_reply(reply_to, ObsProcInfoReply{ref, std::nullopt}));
      }
    }
    return obs_engine_loop(st);
  }
  if (const auto* xar_v = al_get_if<ObsGetSummary>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    {
      const auto now_ms = elapsed_ms(st.start_ns);
      (void)(try_send_reply(reply_to, ObsSummaryReply{ref, compute_summary(st, now_ms)}));
    }
    return obs_engine_loop(st);
  }
  if (const auto* xar_v = al_get_if<ObsGetInternals>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    (void)(try_send_reply(
      reply_to,
      ObsInternalsReply{ref, make_obsinternals(
        st.dead_q_len,
        st.sup_dead_count,
        st.sup_dead_q_len,
        al_len(st.monitored)
      )}
    ));
    return obs_engine_loop(st);
  }
  if (const auto* xar_v = al_get_if<ObsRegSup>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    const auto sup_pid = xar_v->sup_pid;
    const auto proxy = xar_v->proxy;
    const auto name = xar_v->name;
    const auto strategy = xar_v->strategy;
    const auto parent_id = xar_v->parent_id;
    const auto children = xar_v->children;
    const auto restarts = xar_v->restarts;
    const auto health = xar_v->health;
    return obs_engine_loop(
      handle_reg_sup(
        st,
        reply_to,
        ref,
        sup_pid,
        proxy,
        name,
        strategy,
        parent_id,
        children,
        restarts,
        health
      )
    );
  }
  if (const auto* xar_v = al_get_if<ObsUnregSup>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    const auto sup_pid = xar_v->sup_pid;
    return obs_engine_loop(handle_unreg_sup(st, reply_to, ref, sup_pid));
  }
  if (const auto* xar_v = al_get_if<ObsRecordRestart>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    const auto sup_id = xar_v->sup_id;
    const auto detail = xar_v->detail;
    return obs_engine_loop(handle_record_restart(st, reply_to, ref, sup_id, detail));
  }
  if (const auto* xar_v = al_get_if<ObsGetTree>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    (void)(try_send_reply(reply_to, ObsTreeReply{ref, state_supervisors(st)}));
    return obs_engine_loop(st);
  }
  if (const auto* xar_v = al_get_if<ObsGetEvents>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    (void)(try_send_reply(reply_to, ObsEventsReply{ref, ring_to_list(st.ring)}));
    return obs_engine_loop(st);
  }
  if (const auto* xar_v = al_get_if<ObsGetSnapshotJson>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    {
      const auto now_ms = elapsed_ms(st.start_ns);
      (void)(try_send_reply(reply_to, ObsJsonReply{ref, snapshot_to_json(st, now_ms)}));
    }
    return obs_engine_loop(st);
  }
  if (const auto* xar_v = al_get_if<ObsGetSummaryJson>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    {
      const auto now_ms = elapsed_ms(st.start_ns);
      const auto opts = st.opts;
      (void)(try_send_reply(
        reply_to,
        ObsJsonReply{ref, summary_to_json(compute_summary(st, now_ms), opts.node_name, al_truthy(opts.allow_kill))}
      ));
    }
    return obs_engine_loop(st);
  }
  if (const auto* xar_v = al_get_if<ObsGetProcessesJson>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    {
      const auto now_ms = elapsed_ms(st.start_ns);
      (void)(try_send_reply(
        reply_to,
        ObsJsonReply{ref, processes_to_json_loop(state_processes(st), now_ms, {})}
      ));
    }
    return obs_engine_loop(st);
  }
  if (const auto* xar_v = al_get_if<ObsGetTreeJson>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    (void)(try_send_reply(reply_to, ObsJsonReply{ref, tree_to_json(st)}));
    return obs_engine_loop(st);
  }
  if (const auto* xar_v = al_get_if<ObsGetEventsJson>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    (void)(try_send_reply(
      reply_to,
      ObsJsonReply{ref, events_to_json_loop(ring_to_list(st.ring), {})}
    ));
    return obs_engine_loop(st);
  }
  if (const auto* xar_v = al_get_if<ObsKillById>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    const auto id = xar_v->id;
    const auto origin = xar_v->origin;
    return obs_engine_loop(handle_kill_by_id(st, reply_to, ref, id, origin));
  }
  if (const auto* xar_v = al_get_if<ObsWsAttach>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    const auto sub = xar_v->sub;
    const auto subs0 = st.ws_subs;
    const auto sk = al_str(sub);
    const auto already = al_has(subs0, sk);
    const auto mon1 = al_if(al_truthy(already), [&]() { return st.monitored; }, [&]() { return ensure_monitored(st.monitored, sk, spawn_target_proxy(sub, al_self(), sk), al_self()); });
    const auto subs1 = al_if(al_truthy(already), [&]() { return subs0; }, [&]() { return al_put(subs0, sk, al_cons(sub, int64_t{0})); });
    const auto next_st = obsstate_with_monitored(obsstate_with_ws_subs(st, subs1), mon1);
    (void)(try_send_reply(reply_to, ObsAck{ref, true}));
    return obs_engine_loop(next_st);
  }
  if (const auto* xar_v = al_get_if<ObsWsAck>(xar_msg)) {
    const auto sub = xar_v->sub;
    const auto subs0 = st.ws_subs;
    const auto sk = al_str(sub);
    if (al_has(subs0, sk)) {
      const auto ent = al_get(subs0, sk);
      const auto n = al_tail(ent);
      return obs_engine_loop(
        obsstate_with_ws_subs(
          st,
          al_put(subs0, sk, al_cons(al_head(ent), al_if((n > int64_t{0}), [&]() { return al_fx_sub(n, int64_t{1}); }, [&]() { return int64_t{0}; })))
        )
      );
    } else {
      return obs_engine_loop(st);
    }
  }
  if (const auto* xar_v = al_get_if<ObsWsDetach>(xar_msg)) {
    const auto sub = xar_v->sub;
    const auto subs0 = st.ws_subs;
    const auto sk = al_str(sub);
    const auto subs1 = al_if(al_has(subs0, sk), [&]() { return al_del(subs0, sk); }, [&]() { return subs0; });
    const auto st1 = obsstate_with_ws_subs(st, subs1);
    const auto mon1 = al_if(target_still_tracked_p(st1, sk), [&]() { return st1.monitored; }, [&]() { return unwatch_target(st1.monitored, sk); });
    return obs_engine_loop(obsstate_with_monitored(st1, mon1));
  }
  if (const auto* xar_v = al_get_if<ObsPushHttpPort>(xar_msg)) {
    const auto port = xar_v->port;
    return obs_engine_loop(obsstate_with_http_port(st, port));
  }
  if (const auto* xar_v = al_get_if<ObsGetEngine>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    (void)(try_send_reply(reply_to, ObsEngineReply{ref, al_self()}));
    return obs_engine_loop(st);
  }
  if (const auto* xar_v = al_get_if<ObsRouterStop>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    (void)(try_send_reply(reply_to, ObsAck{ref, false}));
    return obs_engine_loop(st);
  }
  if (const auto* xar_v = al_get_if<ObsEngineUp>(xar_msg)) {
    (void)xar_v;
    return obs_engine_loop(st);
  }
  if (const auto* xar_v = al_get_if<ObsShutdown>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    (void)(ws_stop_all_loop(al_map_keys(st.ws_subs), st.ws_subs));
    (void)(unwatch_all_loop(al_map_keys(st.monitored), st.monitored));
    (void)(try_send_reply(reply_to, ObsAck{ref, true}));
    return al_sym("shutdown");
  }
  return {};
}

/// Supervised entry point for the observer engine actor; traps its supervisor's exit signals and announces
/// itself to the router on every (re)start, so only the router ever sees restart handshakes.
// local
// effects: (!io !actors !try)
[[nodiscard]] AlSym obs_engine_entry(AlPid<ObsCmd> router, int64_t start_ns, ObsOpts opts) {
  [[maybe_unused]] const auto _trap = sup::trap_exit(true);
  const auto parts = parse_pid_parts(al_str(al_self()));
  const auto my_node = al_if((al_head(parts) >= int64_t{0}), [&]() { return al_head(parts); }, [&]() { return int64_t{0}; });
  (void)(al_send(router, ObsEngineUp{al_self()}));
  return obs_engine_loop(
    make_obsstate(
      start_ns,
      opts,
      int64_t{0},
      my_node,
      int64_t{1},
      int64_t{1},
      AlMap{},
      AlMap{},
      AlMap{},
      nullptr,
      nullptr,
      int64_t{0},
      int64_t{0},
      int64_t{512},
      AlMap{},
      AlMap{},
      nullptr,
      nullptr,
      int64_t{0},
      int64_t{0},
      int64_t{256},
      make_empty_ring(opts.event_cap),
      int64_t{0},
      int64_t{0},
      AlMap{}
    )
  );
}

/// Stop the engine supervisor (killing any live engine), acknowledge the caller, and end the router.
// local
// effects: (!io !actors !try)
[[nodiscard]] AlSym router_stop(AlPid<sup::Supctl> eng_sup, AlPid<ObsReply> reply_to, int64_t ref) {
  (void)(al_send(eng_sup, al_cons(al_sym("stop"), al_cons(al_self(), nullptr))));
  const auto ok = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("sup-stopped")) &&
        (al_is_pair(al_tail(xar_m)) && al_is_null(al_tail(al_tail(xar_m))))) {
        const auto p = al_head(al_tail(xar_m));
        if (al_equal(p, eng_sup)) {
          return true;
        }
      }
      return nullptr;
    }
  }();
  (void)(try_send_reply(reply_to, ObsAck{ref, al_truthy(ok)}));
  return al_sym("stopped");
}

/// Adopt a newly (re)started engine: monitor it, replay the bound HTTP port, and resume forwarding.
// local
// effects: (!io !actors !try)
[[nodiscard]] AlSym router_adopt(AlPid<sup::Supctl> eng_sup, int64_t port, AlPid<ObsCmd> engine) {
  (void)(al_monitor(engine));
  if (port > int64_t{0}) {
    (void)(try_send_engine(engine, ObsPushHttpPort{port}));
  }
  return router_loop(eng_sup, port, engine);
}

/// No live engine (startup or restart in progress): answer stop, adopt the next engine, and drop notices,
/// leaving every client command queued so it reaches the restarted engine instead of a dead pid.
// local
// effects: (!io !actors !try)
[[nodiscard]] AlSym router_wait(AlPid<sup::Supctl> eng_sup, int64_t port) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<ObsEngineUp>(xar_msg)) {
    const auto p = xar_v->engine;
    return router_adopt(eng_sup, port, p);
  }
  if (const auto* xar_v = al_get_if<ObsRouterStop>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    return router_stop(eng_sup, reply_to, ref);
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("sup-max-restarts")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) &&
        (al_is_pair(al_tail(al_tail(al_tail(xar_msg)))) &&
          al_is_null(al_tail(al_tail(al_tail(al_tail(xar_msg))))))))) {
    return al_sym("engine-gone");
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    return router_wait(eng_sup, port);
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("sup-ready")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    return router_wait(eng_sup, port);
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("child-done")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    return router_wait(eng_sup, port);
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("child-restarted")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) &&
        (al_is_pair(al_tail(al_tail(al_tail(xar_msg)))) &&
          (al_is_pair(al_tail(al_tail(al_tail(al_tail(xar_msg))))) &&
            al_is_null(al_tail(al_tail(al_tail(al_tail(al_tail(xar_msg))))))))))) {
    return router_wait(eng_sup, port);
  }
  return {};
}

/// Live engine: answer router-level requests, track the bound HTTP port, fall back to waiting when the
/// engine dies, and forward every client ObsCmd with full static type safety (replies flow straight to caller).
// local
// effects: (!io !actors !try)
[[nodiscard]] AlSym router_loop(AlPid<sup::Supctl> eng_sup, int64_t port, AlPid<ObsCmd> engine) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<ObsEngineUp>(xar_msg)) {
    const auto p = xar_v->engine;
    return router_adopt(eng_sup, port, p);
  }
  if (const auto* xar_v = al_get_if<ObsRouterStop>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    return router_stop(eng_sup, reply_to, ref);
  }
  if (const auto* xar_v = al_get_if<ObsGetEngine>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    (void)(try_send_reply(reply_to, ObsEngineReply{ref, engine}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsSetHttpPort>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref = xar_v->ref;
    const auto p = xar_v->port;
    (void)(try_send_engine(engine, ObsSetHttpPort{reply_to, ref, p}));
    return router_loop(eng_sup, p, engine);
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    if (al_equal(p, engine)) {
      return router_wait(eng_sup, port);
    }
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("sup-max-restarts")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) &&
        (al_is_pair(al_tail(al_tail(al_tail(xar_msg)))) &&
          al_is_null(al_tail(al_tail(al_tail(al_tail(xar_msg))))))))) {
    return al_sym("engine-gone");
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    return router_loop(eng_sup, port, engine);
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("sup-ready")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    return router_loop(eng_sup, port, engine);
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("child-done")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    return router_loop(eng_sup, port, engine);
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("child-restarted")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) &&
        (al_is_pair(al_tail(al_tail(al_tail(xar_msg)))) &&
          (al_is_pair(al_tail(al_tail(al_tail(al_tail(xar_msg))))) &&
            al_is_null(al_tail(al_tail(al_tail(al_tail(al_tail(xar_msg))))))))))) {
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsGetHttpPort>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    (void)(try_send_engine(engine, ObsGetHttpPort{rt, r}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsReg>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    const auto pk = xar_v->target;
    const auto px = xar_v->proxy;
    const auto nm = xar_v->name;
    const auto ro = xar_v->role;
    const auto tg = xar_v->tags;
    (void)(try_send_engine(engine, ObsReg{rt, r, pk, px, nm, ro, tg}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsUnreg>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    const auto pk = xar_v->target;
    (void)(try_send_engine(engine, ObsUnreg{rt, r, pk}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsMetric>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    const auto pk = xar_v->target;
    const auto d = xar_v->msg_delta;
    const auto l = xar_v->latency_us;
    (void)(try_send_engine(engine, ObsMetric{rt, r, pk, d, l}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsRecordEvent>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    const auto k = xar_v->kind;
    const auto pid = xar_v->pid_id;
    const auto nm = xar_v->name;
    const auto det = xar_v->detail;
    const auto l = xar_v->latency_us;
    (void)(try_send_engine(engine, ObsRecordEvent{rt, r, k, pid, nm, det, l}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsGetProcesses>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    (void)(try_send_engine(engine, ObsGetProcesses{rt, r}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsGetProcessInfo>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    const auto pk = xar_v->target;
    (void)(try_send_engine(engine, ObsGetProcessInfo{rt, r, pk}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsGetSummary>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    (void)(try_send_engine(engine, ObsGetSummary{rt, r}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsGetInternals>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    (void)(try_send_engine(engine, ObsGetInternals{rt, r}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsRegSup>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    const auto pk = xar_v->sup_pid;
    const auto px = xar_v->proxy;
    const auto nm = xar_v->name;
    const auto st = xar_v->strategy;
    const auto pid = xar_v->parent_id;
    const auto ch = xar_v->children;
    const auto rs = xar_v->restarts;
    const auto hl = xar_v->health;
    (void)(try_send_engine(engine, ObsRegSup{rt, r, pk, px, nm, st, pid, ch, rs, hl}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsUnregSup>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    const auto pk = xar_v->sup_pid;
    (void)(try_send_engine(engine, ObsUnregSup{rt, r, pk}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsRecordRestart>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    const auto sid = xar_v->sup_id;
    const auto det = xar_v->detail;
    (void)(try_send_engine(engine, ObsRecordRestart{rt, r, sid, det}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsGetTree>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    (void)(try_send_engine(engine, ObsGetTree{rt, r}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsGetEvents>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    (void)(try_send_engine(engine, ObsGetEvents{rt, r}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsGetSnapshotJson>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    (void)(try_send_engine(engine, ObsGetSnapshotJson{rt, r}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsGetSummaryJson>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    (void)(try_send_engine(engine, ObsGetSummaryJson{rt, r}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsGetProcessesJson>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    (void)(try_send_engine(engine, ObsGetProcessesJson{rt, r}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsGetTreeJson>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    (void)(try_send_engine(engine, ObsGetTreeJson{rt, r}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsGetEventsJson>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    (void)(try_send_engine(engine, ObsGetEventsJson{rt, r}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsKillById>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    const auto id = xar_v->id;
    const auto orig = xar_v->origin;
    (void)(try_send_engine(engine, ObsKillById{rt, r, id, orig}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsWsAttach>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    const auto sub = xar_v->sub;
    (void)(try_send_engine(engine, ObsWsAttach{rt, r, sub}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsWsAck>(xar_msg)) {
    const auto sub = xar_v->sub;
    (void)(try_send_engine(engine, ObsWsAck{sub}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsWsDetach>(xar_msg)) {
    const auto sub = xar_v->sub;
    (void)(try_send_engine(engine, ObsWsDetach{sub}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsShutdown>(xar_msg)) {
    const auto rt = xar_v->reply_to;
    const auto r = xar_v->ref;
    (void)(try_send_engine(engine, ObsShutdown{rt, r}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsPushHttpPort>(xar_msg)) {
    const auto p = xar_v->port;
    (void)(try_send_engine(engine, ObsPushHttpPort{p}));
    return router_loop(eng_sup, port, engine);
  }
  if (const auto* xar_v = al_get_if<ObsTargetDown>(xar_msg)) {
    const auto pk = xar_v->target;
    const auto why = xar_v->reason;
    (void)(try_send_engine(engine, ObsTargetDown{pk, why}));
    return router_loop(eng_sup, port, engine);
  }
  return {};
}

/// Router actor entry: owns the engine supervisor, so its ready/restart notices and every engine restart
/// announcement reach only the router and never the mailbox of the actor that started the observer.
// local
// effects: (!io !actors !try)
[[nodiscard]] AlSym obs_router_entry(int64_t start_ns, ObsOpts opts) {
  const auto me = al_self();
  const auto specs = al_list(
    sup::acr_child_spec(
      al_sym("obs-engine"),
      [=]() -> AlSym {
        return obs_engine_entry(me, start_ns, opts);
      }
    )
  );
  const auto eng_sup = sup::start_supervisor_typed_opts(al_sym("one-for-one"), specs, int64_t{5}, int64_t{60});
  return router_wait(eng_sup, int64_t{0});
}

/// Generate a fresh positive 61-bit fixnum correlation reference for an engine RPC.
// local
// effects: !io
[[nodiscard]] int64_t next_rpc_ref() {
  const auto ns = al_mod(al_sys_time_ns(), int64_t{1000000000000000LL});
  return al_fx_add(int64_t{1}, al_if((ns < int64_t{0}), [&]() { return al_fx_sub(int64_t{0}, ns); }, [&]() { return ns; }));
}

/// Await the ObsReply matching correlation ref within timeout-ms, returning nil on timeout.
// local
// effects: !actors
[[nodiscard]] std::optional<ObsReply> await_obs_reply_opt(int64_t ref, int64_t timeout_ms) {
  const auto xar_msg = al_recv_timeout(timeout_ms); // recv-match
  if (al_is_null(xar_msg)) {
    return std::nullopt;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<ObsAck>(xar_m)) {
      const auto r = xar_v->ref;
      const auto ok = xar_v->ok;
      if (r == ref) {
        return ObsAck{r, al_truthy(ok)};
      }
    }
    if (const auto* xar_v = al_get_if<ObsIdReply>(xar_m)) {
      const auto r = xar_v->ref;
      const auto id = xar_v->id;
      if (r == ref) {
        return ObsIdReply{r, id};
      }
    }
    if (const auto* xar_v = al_get_if<ObsProcessesReply>(xar_m)) {
      const auto r = xar_v->ref;
      const auto ps = xar_v->procs;
      if (r == ref) {
        return ObsProcessesReply{r, ps};
      }
    }
    if (const auto* xar_v = al_get_if<ObsProcInfoReply>(xar_m)) {
      const auto r = xar_v->ref;
      const auto p = xar_v->proc;
      if (r == ref) {
        return ObsProcInfoReply{r, p};
      }
    }
    if (const auto* xar_v = al_get_if<ObsSummaryReply>(xar_m)) {
      const auto r = xar_v->ref;
      const auto s = xar_v->summary;
      if (r == ref) {
        return ObsSummaryReply{r, s};
      }
    }
    if (const auto* xar_v = al_get_if<ObsInternalsReply>(xar_m)) {
      const auto r = xar_v->ref;
      const auto iv = xar_v->internals;
      if (r == ref) {
        return ObsInternalsReply{r, iv};
      }
    }
    if (const auto* xar_v = al_get_if<ObsTreeReply>(xar_m)) {
      const auto r = xar_v->ref;
      const auto ns = xar_v->nodes;
      if (r == ref) {
        return ObsTreeReply{r, ns};
      }
    }
    if (const auto* xar_v = al_get_if<ObsEventsReply>(xar_m)) {
      const auto r = xar_v->ref;
      const auto evs = xar_v->events;
      if (r == ref) {
        return ObsEventsReply{r, evs};
      }
    }
    if (const auto* xar_v = al_get_if<ObsJsonReply>(xar_m)) {
      const auto r = xar_v->ref;
      const auto j = xar_v->json;
      if (r == ref) {
        return ObsJsonReply{r, j};
      }
    }
    if (const auto* xar_v = al_get_if<ObsKillReply>(xar_m)) {
      const auto r = xar_v->ref;
      const auto st = xar_v->status;
      const auto j = xar_v->json;
      if (r == ref) {
        return ObsKillReply{r, st, j};
      }
    }
    if (const auto* xar_v = al_get_if<ObsEngineReply>(xar_m)) {
      const auto r = xar_v->ref;
      const auto e = xar_v->engine;
      if (r == ref) {
        return ObsEngineReply{r, e};
      }
    }
    return std::nullopt;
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

/// Await ObsReply matching ref from target up to rem ms, fast-failing if target exits (zero leaked monitors).
// local
// effects: !actors
[[nodiscard]] std::optional<ObsReply> await_obs_reply_on(AlPid<ObsCmd> target, int64_t ref, int64_t slice, int64_t rem) {
  const auto w = [&]() -> AlVal {
    if (rem <= int64_t{0}) {
      return int64_t{0};
    } else if (rem < slice) {
      return rem;
    } else {
      return slice;
    }
  }();
  const auto got = await_obs_reply_opt(ref, w);
  if (!al_is_null(got)) {
    return al_narrow<std::optional<ObsReply>>(got);
  } else if (al_fx_sub(rem, w) <= int64_t{0}) {
    return std::nullopt;
  } else if (_x_acr_rt_pid_alive(target)) {
    return await_obs_reply_on(
      target,
      ref,
      al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{250}; }),
      al_fx_sub(rem, w)
    );
  } else {
    return await_obs_reply_opt(ref, int64_t{0});
  }
}

/// Await the ObsReply matching correlation ref from target with a 5s safety timeout, raising on timeout/dead target.
// local
// effects: !actors
[[nodiscard]] ObsReply await_obs_reply(AlPid<ObsCmd> target, int64_t ref) {
  [[maybe_unused]] const auto _x_xar_t18_tmp762 = await_obs_reply_on(target, ref, int64_t{25}, int64_t{5000});
  if (al_is_null(_x_xar_t18_tmp762)) {
    throw std::runtime_error(al_str("acr_observer: engine rpc timeout"));
  } else {
    const auto rep = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp762);
    return rep;
  }
}

/// Fetch a JSON string reply from engine with correlated ref, returning nil if engine is unavailable.
// local
// effects: (!actors !try)
[[nodiscard]] std::optional<std::string> rpc_json_opt(AlPid<ObsCmd> engine, int64_t ref, ObsCmd cmd, int64_t timeout_ms) {
  if ((!_x_acr_rt_pid_alive(engine)) || (!(try_send_engine(engine, cmd)))) {
    return std::nullopt;
  } else {
    [[maybe_unused]] const auto _x_xar_t18_tmp762 = await_obs_reply_on(engine, ref, int64_t{25}, timeout_ms);
    if (al_is_null(_x_xar_t18_tmp762)) {
      return std::nullopt;
    } else {
      const auto rep = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp762);
      const auto xar_m = rep;
      if (const auto* xar_v = al_get_if<ObsJsonReply>(xar_m)) {
        const auto j = xar_v->json;
        return j;
      }
      return std::nullopt;
    }
  }
}

/// Pre-render the fixed table skeleton from trusted literal column labels and a body id.
// macro
[[nodiscard]] AlVal obs_dashboard_table(auto body_id, const std::vector<AlVal>& labels) {
  const auto cells = [=](auto loop, auto remaining, auto acc) -> AlVal {
    if (al_is_null(remaining)) {
      return acc;
    } else {
      return loop(loop, al_tail(remaining), al_cat(acc, "<th>", al_head(remaining), "</th>"));
    }
  };
  return al_cat(cells(cells, labels, "<table><thead><tr>"), "</tr></thead><tbody id=\"", body_id, "\"></tbody></table>");
}

/// Render the self-contained HTML+CSS+JS Erlang :observer-style dashboard with XSS-safe node name.
// local
[[nodiscard]] std::string render_dashboard_html(ObsOpts opts, int64_t ws_port, std::string kill_token) {
  const auto safe_node = obs_html_escape(opts.node_name);
  const auto kill_flag = (al_truthy(opts.allow_kill) ? "true" : "false");
  const auto js_token = json_str(al_if(al_truthy(opts.allow_kill), [&]() { return kill_token; }, [&]() { return ""; }));
  return al_bytes_concat(al_list(
    "<!DOCTYPE html><html lang=\"en\"><head><meta charset=\"utf-8\">",
    "<meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">",
    "<title>Alien ACR Observer - ",
    safe_node,
    "</title>",
    "<style>",
    "body{margin:0;font-family:ui-monospace,SFMono-Regular,Menlo,Consolas,monospace;",
    "background:#0f172a;color:#e2e8f0;padding:18px;}",
    "h1{margin:0 0 6px;font-size:20px;color:#38bdf8;}",
    "h2{margin:20px 0 8px;font-size:15px;color:#94a3b8;text-transform:uppercase;letter-spacing:.06em;}",
    ".bar{display:flex;justify-content:space-between;align-items:center;margin-bottom:14px;}",
    ".badge{padding:3px 9px;border-radius:999px;font-size:12px;background:#1e293b;border:1px solid #334155;}",
    ".ok{color:#4ade80;border-color:#166534;background:#052e16;}",
    ".bad{color:#f87171;border-color:#991b1b;background:#450a0a;}",
    ".cards{display:grid;grid-template-columns:repeat(auto-fit,minmax(145px,1fr));gap:10px;}",
    ".card{background:#1e293b;border:1px solid #334155;border-radius:8px;padding:10px 12px;}",
    ".card .k{font-size:11px;color:#94a3b8;text-transform:uppercase;}",
    ".card .v{font-size:22px;font-weight:700;margin-top:4px;color:#f8fafc;}",
    "table{width:100%;border-collapse:collapse;background:#1e293b;border-radius:8px;overflow:hidden;font-size:13px;}",
    "th,td{text-align:left;padding:7px 10px;border-bottom:1px solid #334155;}",
    "th{background:#0b1220;color:#94a3b8;font-weight:600;}",
    ".tree{background:#1e293b;border:1px solid #334155;border-radius:8px;padding:10px 14px;font-size:13px;}",
    ".node{margin:4px 0 4px 14px;padding-left:8px;border-left:2px solid #334155;}",
    "button{background:#0284c7;color:#fff;border:0;border-radius:6px;padding:5px 10px;cursor:pointer;font-family:inherit;}",
    "button.kill{background:#dc2626;padding:3px 8px;font-size:12px;}",
    "</style></head><body>",
    "<div class=\"bar\"><div><h1>Alien ACR Observer: ",
    safe_node,
    "</h1></div>",
    "<div><span id=\"conn\" class=\"badge\">Polling</span> ",
    "<button onclick=\"refreshAll()\">Refresh</button></div></div>",
    "<div class=\"cards\" id=\"cards\"></div>",
    "<h2>Processes / Actors</h2>",
    obs_dashboard_table(
      "procs",
      "ID",
      "Name",
      "Role",
      "Status",
      "Tags",
      "Msgs",
      "Lat(us)",
      "Uptime(ms)",
      "Exit",
      "Action"
    ),
    "<h2>Supervisor Tree</h2><div class=\"tree\" id=\"tree\"></div>",
    "<h2>Recent Events</h2>",
    obs_dashboard_table("events", "Seq", "Time(ms)", "Kind", "Actor", "Detail", "Lat(us)"),
    "<script>",
    "const WS_PORT=",
    al_str(ws_port),
    ";const ALLOW_KILL=",
    kill_flag,
    ";const KILL_TOKEN=",
    js_token,
    ";",
    "function escHtml(s){return String(s==null?'':s).replace(/&/g,'&amp;').replace(/</g,'&lt;')",
    ".replace(/>/g,'&gt;').replace(/\"/g,'&quot;').replace(/'/g,'&#39;');}",
    "function renderSummary(s){",
    "const items=[['Live',s.live],['Dead',s.dead],['Crashes',s.crashes],['Messages',s.total_messages],",
    "['Throughput/s',s.throughput_per_sec],['Uptime(ms)',s.uptime_ms],['Supervisors',s.supervisors],",
    "['Events',s.event_count+'/'+s.event_cap]];",
    "document.getElementById('cards').innerHTML=items.map(([k,v])=>",
    "'<div class=\"card\"><div class=\"k\">'+escHtml(k)+'</div><div class=\"v\">'+escHtml(v)+'</div></div>').join('');}",
    "function renderProcs(ps){",
    "document.getElementById('procs').innerHTML=ps.map(p=>{",
    "const st=p.status==='alive'?'<span class=\"badge ok\">alive</span>':'<span class=\"badge bad\">dead</span>';",
    "const act=(ALLOW_KILL&&p.status==='alive')?",
    "'<button class=\"kill\" onclick=\"killPid('+Number(p.id)+')\">Kill</button>':'-';",
    "return '<tr><td>'+escHtml(p.pid)+'</td><td>'+escHtml(p.name)+'</td><td>'+escHtml(p.role)+'</td>'",
    "+'<td>'+st+'</td><td>'+escHtml((p.tags||[]).join(', '))+'</td><td>'+escHtml(p.msg_count)+'</td>'",
    "+'<td>'+escHtml(p.latency_us)+'</td><td>'+escHtml(p.uptime_ms)+'</td><td>'+escHtml(p.exit_reason)+'</td>'",
    "+'<td>'+act+'</td></tr>';}).join('');}",
    "function renderNode(n){",
    "const kids=(n.children||[]).map(c=>'<div class=\"node\">['+escHtml(c.status)+'] '+escHtml(c.name)",
    "+' ('+escHtml(c.role)+', #'+escHtml(c.id)+')</div>').join('');",
    "const subs=(n.sub_supervisors||[]).map(renderNode).join('');",
    "return '<div class=\"node\"><b>'+escHtml(n.name)+'</b> ('+escHtml(n.strategy)+', restarts='",
    "+escHtml(n.restarts)+', health='+escHtml(n.health)+')'+kids+subs+'</div>';}",
    "function renderTree(t){document.getElementById('tree').innerHTML=t.length?t.map(renderNode).join(''):'<i>No supervisors registered</i>';}",
    "function renderEvents(evs){",
    "document.getElementById('events').innerHTML=evs.slice().reverse().map(e=>",
    "'<tr><td>'+escHtml(e.seq)+'</td><td>'+escHtml(e.ts_ms)+'</td><td>'+escHtml(e.kind)+'</td>'",
    "+'<td>'+escHtml(e.name)+'</td><td>'+escHtml(e.detail)+'</td><td>'+escHtml(e.latency_us)+'</td></tr>').join('');}",
    "async function killPid(id){await fetch('/api/kill?pid='+encodeURIComponent(id),{method:'POST',headers:{'X-Observer-Token':KILL_TOKEN}});refreshAll();}",
    "async function refreshAll(){",
    "const [s,p,t,e]=await Promise.all(['/api/summary','/api/processes','/api/tree','/api/events'].map(u=>fetch(u).then(r=>r.json())));",
    "renderSummary(s);renderProcs(p);renderTree(t);renderEvents(e);}",
    "function connectWs(){if(!WS_PORT)return;try{",
    "const ws=new WebSocket('ws://'+location.hostname+':'+WS_PORT+'/ws');",
    "ws.onopen=()=>{const b=document.getElementById('conn');b.textContent='Live WS';b.className='badge ok';};",
    "ws.onmessage=(m)=>{try{const d=JSON.parse(m.data);if(d.type==='snapshot'){",
    "renderSummary(d.summary);renderProcs(d.processes);renderTree(d.tree);renderEvents(d.events);",
    "}else{refreshAll();}}catch(_){}};",
    "ws.onclose=()=>{const b=document.getElementById('conn');b.textContent='Polling';b.className='badge';};",
    "}catch(_){}}",
    "refreshAll();connectWs();setInterval(refreshAll,2000);",
    "</script></body></html>"
  ));
}

/// Build an HTTP response record with standard security headers and JSON content-type.
// local
[[nodiscard]] http::Httpresp http_json_resp(int64_t status, std::string body) {
  return http::acr_http_response(
    status,
    AlMap{
      {"content-type", "application/json; charset=utf-8"},
      {"cache-control", "no-store"},
    },
    body
  );
}

/// Build an HTML HTTP response record with XSS-safe headers.
// local
[[nodiscard]] http::Httpresp http_html_resp(int64_t status, std::string body) {
  return http::acr_http_response(
    status,
    AlMap{{"content-type", "text/html; charset=utf-8"}, {"cache-control", "no-store"}},
    body
  );
}

/// Extract lowercase HTTP header hname from request record req, returning "" if absent.
// local
[[nodiscard]] std::string req_header(http::Httpreq req, std::string hname) {
  [[maybe_unused]] const auto _x_xar_t18_tmp762 = req;
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp762)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp762, al_sym(":headers")))) {
    const auto hdrs = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp762, al_sym(":headers")));
    [[maybe_unused]] const auto _x_xar_t18_tmp762_2 = al_get(hdrs, hname);
    if (al_is_null(_x_xar_t18_tmp762_2)) {
      return "";
    } else {
      const auto val = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp762_2);
      if (al_is_str(val)) {
        return val;
      } else {
        return "";
      }
    }
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Report whether request record req carries header hname at all, so an empty value is told apart from absence.
// local
[[nodiscard]] bool req_has_header(http::Httpreq req, std::string hname) {
  [[maybe_unused]] const auto _x_xar_t18_tmp762 = req;
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp762)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp762, al_sym(":headers")))) {
    const auto hdrs = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp762, al_sym(":headers")));
    return al_has(hdrs, hname);
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Dispatch a read-only JSON RPC to engine, returning 503 cleanly if the engine is stopped/unavailable.
// local
// effects: (!actors !try)
[[nodiscard]] http::Httpresp http_json_rpc_resp(AlPid<ObsCmd> engine, int64_t ref, ObsCmd cmd) {
  [[maybe_unused]] const auto _x_xar_t18_tmp762 = rpc_json_opt(engine, ref, cmd, int64_t{1500});
  if (al_is_null(_x_xar_t18_tmp762)) {
    return http_json_resp(int64_t{503}, "{\"ok\":false,\"error\":\"engine_unavailable\"}");
  } else {
    const auto body = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp762);
    return http_json_resp(int64_t{200}, body);
  }
}

/// Handle POST /api/kill?pid=<id> enforcing allow-kill, Origin check, constant-time token, and safe PID parsing.
// local
// effects: (!io !actors !try)
[[nodiscard]] http::Httpresp handle_http_kill(AlPid<ObsCmd> engine, ObsOpts opts, std::string kill_token, std::string query, std::string origin, std::string req_tok) {
  if (!al_truthy(opts.allow_kill)) {
    return http_json_resp(int64_t{403}, "{\"ok\":false,\"error\":\"kill_disabled\"}");
  } else if (!al_truthy(origin_loopback_syntax_p(origin))) {
    return http_json_resp(int64_t{403}, "{\"ok\":false,\"error\":\"forbidden_origin\"}");
  } else if (!(al_truthy(const_time_eq_p(req_tok, kill_token)))) {
    return http_json_resp(int64_t{403}, "{\"ok\":false,\"error\":\"invalid_token\"}");
  } else {
    const auto xar_m = parse_unique_query_param(query, "pid");
    if (false) {
      return http_json_resp(int64_t{400}, "{\"ok\":false,\"error\":\"missing_pid\"}");
    }
    if (false) {
      return http_json_resp(int64_t{400}, "{\"ok\":false,\"error\":\"duplicate_pid\"}");
    }
    if (false) {
      const auto id = parse_pos_i64(raw_id);
      if (id <= int64_t{0}) {
        return http_json_resp(int64_t{400}, "{\"ok\":false,\"error\":\"invalid_pid\"}");
      } else {
        const auto ref = next_rpc_ref();
        if ((!_x_acr_rt_pid_alive(engine)) ||
          (!(try_send_engine(engine, ObsKillById{al_self(), ref, id, origin})))) {
          return http_json_resp(int64_t{503}, "{\"ok\":false,\"error\":\"engine_unavailable\"}");
        } else {
          [[maybe_unused]] const auto _x_xar_t18_tmp762 = await_obs_reply_on(engine, ref, int64_t{25}, int64_t{1500});
          if (al_is_null(_x_xar_t18_tmp762)) {
            return http_json_resp(int64_t{503}, "{\"ok\":false,\"error\":\"engine_unavailable\"}");
          } else {
            const auto rep = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp762);
            const auto xar_m_2 = rep;
            if (const auto* xar_v = al_get_if<ObsKillReply>(xar_m_2)) {
              const auto st = xar_v->status;
              const auto body = xar_v->json;
              return http_json_resp(st, body);
            }
            return http_json_resp(int64_t{500}, "{\"ok\":false,\"error\":\"internal_error\"}");
          }
        }
      }
    }
    return {};
  }
}

/// Dispatch one observer HTTP request to the dashboard HTML, a JSON API, or the opt-in /api/kill.
/// A top-level dispatcher keeps the server's handler a statically effect-checked call, not a dynamic one.
// local
// effects: (!io !actors !try)
[[nodiscard]] http::Httpresp obs_http_dispatch(AlPid<ObsCmd> engine, ObsOpts opts, std::string kill_token, std::string html_body, http::Httpreq req) {
  if (!(al_truthy(host_header_ok_p(req_has_header(req, "host"), req_header(req, "host"))))) {
    return http_json_resp(int64_t{403}, "{\"ok\":false,\"error\":\"forbidden_host\"}");
  } else {
    [[maybe_unused]] const auto _x_xar_t18_tmp762 = req;
    if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp762)) &&
      (([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp762, al_sym(":method"))) &&
        al_equal(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp762, al_sym(":method"))), "GET")) &&
      (([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp762, al_sym(":path"))) &&
        al_equal(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp762, al_sym(":path"))), "/"))) {
      return http_html_resp(int64_t{200}, html_body);
    } else if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp762)) &&
      (([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp762, al_sym(":method"))) &&
        al_equal(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp762, al_sym(":method"))), "GET")) &&
      (([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp762, al_sym(":path"))) &&
        al_equal(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp762, al_sym(":path"))), "/api/summary"))) {
      const auto ref = next_rpc_ref();
      return http_json_rpc_resp(engine, ref, ObsGetSummaryJson{al_self(), ref});
    } else if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp762)) &&
      (([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp762, al_sym(":method"))) &&
        al_equal(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp762, al_sym(":method"))), "GET")) &&
      (([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp762, al_sym(":path"))) &&
        al_equal(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp762, al_sym(":path"))), "/api/processes"))) {
      const auto ref = next_rpc_ref();
      return http_json_rpc_resp(engine, ref, ObsGetProcessesJson{al_self(), ref});
    } else if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp762)) &&
      (([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp762, al_sym(":method"))) &&
        al_equal(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp762, al_sym(":method"))), "GET")) &&
      (([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp762, al_sym(":path"))) &&
        al_equal(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp762, al_sym(":path"))), "/api/tree"))) {
      const auto ref = next_rpc_ref();
      return http_json_rpc_resp(engine, ref, ObsGetTreeJson{al_self(), ref});
    } else if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp762)) &&
      (([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp762, al_sym(":method"))) &&
        al_equal(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp762, al_sym(":method"))), "GET")) &&
      (([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp762, al_sym(":path"))) &&
        al_equal(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp762, al_sym(":path"))), "/api/events"))) {
      const auto ref = next_rpc_ref();
      return http_json_rpc_resp(engine, ref, ObsGetEventsJson{al_self(), ref});
    } else if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp762)) &&
      (([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp762, al_sym(":method"))) &&
        al_equal(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp762, al_sym(":method"))), "POST")) &&
      (([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp762, al_sym(":path"))) &&
        al_equal(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp762, al_sym(":path"))), "/api/kill")) &&
      ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp762, al_sym(":query")))) {
      const auto query = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp762, al_sym(":query")));
      return handle_http_kill(
        engine,
        opts,
        kill_token,
        query,
        req_header(req, "origin"),
        req_header(req, "x-observer-token")
      );
    } else {
      return http_json_resp(int64_t{404}, "{\"error\":\"not_found\"}");
    }
  }
}

/// Dedicated per-client WebSocket pusher actor receiving WsPushJson frames and acking backpressure.
// local
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] AlSym ws_pusher_loop(ws::Wsconn conn, AlPid<ObsCmd> engine) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<WsPushJson>(xar_msg)) {
    const auto payload = xar_v->payload;
    if (al_truthy(ws::acr_ws_send_text(conn, payload))) {
      (void)(try_send_engine(engine, ObsWsAck{al_self()}));
      return ws_pusher_loop(conn, engine);
    } else {
      return al_sym("closed");
    }
  }
  if (const auto* xar_v = al_get_if<WsSubStop>(xar_msg)) {
    (void)xar_v;
    return al_sym("stopped");
  }
  return {};
}

/// Handle one decoded incoming WebSocket message from a client, returning t to continue reading.
// local
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] bool ws_handle_incoming(ws::Wsconn conn, AlPid<ObsCmd> engine, ws::Wsmessage msg) {
  const auto k = ws::wsmessage_kind(msg);
  if (al_eq(k, al_sym("close")) || al_eq(k, al_sym("error"))) {
    return false;
  } else if (al_eq(k, al_sym("text"))) {
    if (al_equal(ws::wsmessage_data(msg), "snapshot") ||
      al_equal(ws::wsmessage_data(msg), "refresh")) {
      const auto ref = next_rpc_ref();
      [[maybe_unused]] const auto _x_xar_t18_tmp762 = rpc_json_opt(engine, ref, ObsGetSnapshotJson{al_self(), ref}, int64_t{1500});
      if (al_is_null(_x_xar_t18_tmp762)) {
        return false;
      } else {
        const auto snap = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp762);
        return al_truthy(ws::acr_ws_send_text(conn, snap));
      }
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/// Tail-recursive WebSocket client read loop detecting abrupt TCP EOF and pusher exit without spinning.
// local
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] AlSym ws_recv_loop(ws::Wsconn conn, AlPid<ObsCmd> engine, AlPid<WsSubCmd> pusher) {
  const auto pusher_dead = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        if (al_equal(p, pusher)) {
          return true;
        }
      }
      return nullptr;
    }
  }();
  if (al_truthy(pusher_dead)) {
    return al_sym("pusher-dead");
  } else {
    [[maybe_unused]] const auto _x_xar_t18_tmp762 = ws::acr_ws_recv_timeout(conn, int64_t{2000});
    if (al_is_null(_x_xar_t18_tmp762)) {
      const auto t0 = al_sys_time_ns();
      const auto probe = ws::acr_ws_recv_timeout(conn, int64_t{60});
      const auto dt_ms = al_div((al_sys_time_ns() - t0), int64_t{1000000});
      [[maybe_unused]] const auto _x_xar_t18_tmp762_2 = probe;
      if (al_is_null(_x_xar_t18_tmp762_2)) {
        if (dt_ms < int64_t{25}) {
          return al_sym("eof");
        } else {
          return ws_recv_loop(conn, engine, pusher);
        }
      } else {
        const auto pmsg = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp762_2);
        if (ws_handle_incoming(conn, engine, pmsg)) {
          return ws_recv_loop(conn, engine, pusher);
        } else {
          return al_sym("done");
        }
      }
    } else {
      const auto msg = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp762);
      if (ws_handle_incoming(conn, engine, msg)) {
        return ws_recv_loop(conn, engine, pusher);
      } else {
        return al_sym("done");
      }
    }
  }
}

/// Query the observer engine for its bound HTTP port, returning -1 if the engine is unavailable.
// local
// effects: (!io !actors !try)
[[nodiscard]] int64_t query_engine_http_port(AlPid<ObsCmd> engine) {
  const auto ref = next_rpc_ref();
  if ((!_x_acr_rt_pid_alive(engine)) ||
    (!(try_send_engine(engine, ObsGetHttpPort{al_self(), ref})))) {
    return int64_t{-1};
  } else {
    [[maybe_unused]] const auto _x_xar_t18_tmp762 = await_obs_reply_on(engine, ref, int64_t{25}, int64_t{1500});
    if (al_is_null(_x_xar_t18_tmp762)) {
      return int64_t{-1};
    } else {
      const auto rep = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp762);
      const auto xar_m = rep;
      if (const auto* xar_v = al_get_if<ObsIdReply>(xar_m)) {
        const auto p = xar_v->id;
        return p;
      }
      return int64_t{-1};
    }
  }
}

/// Serve one WebSocket connection, validating path, loopback Host & Origin before attaching and streaming,
/// so a non-browser client omitting Origin still cannot stream through a rebinding (non-loopback) Host.
/// A top-level handler keeps the server's callback a statically effect-checked call, not a dynamic one.
// local
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] AlSym obs_ws_dispatch(AlPid<ObsCmd> engine, ws::Wsconn conn) {
  const auto path = ws::wsconn_path(conn);
  const auto hdrs = ws::wsconn_headers(conn);
  const auto origin = al_map_get_or(hdrs, "origin", "");
  const auto http_port = query_engine_http_port(engine);
  if (http_port < int64_t{0}) {
    (void)(ws::acr_ws_close(conn, int64_t{1011}, "engine unavailable"));
    return al_sym("unavailable");
  } else if ((!(al_equal(path, "/ws"))) ||
    (!(al_truthy(host_header_ok_p(al_has(hdrs, "host"), al_map_get_or(hdrs, "host", ""))))) ||
    (!(al_truthy(allowed_origin_p(origin, http_port))))) {
    (void)(ws::acr_ws_close(conn, int64_t{1008}, "forbidden host, origin or path"));
    return al_sym("forbidden");
  } else {
    const auto pusher = al_spawn([=]() -> AlVal {
      return ws_pusher_loop(conn, engine);
    }, nullptr);
    [[maybe_unused]] const auto _mon = al_monitor(pusher);
    const auto aref = next_rpc_ref();
    if (_x_acr_rt_pid_alive(engine) &&
      try_send_engine(engine, ObsWsAttach{al_self(), aref, pusher}) &&
      (!(al_is_null(await_obs_reply_on(engine, aref, int64_t{25}, int64_t{1500}))))) {
      const auto sref = next_rpc_ref();
      [[maybe_unused]] const auto _x_xar_t18_tmp762 = rpc_json_opt(engine, sref, ObsGetSnapshotJson{al_self(), sref}, int64_t{1500});
      if (al_is_null(_x_xar_t18_tmp762)) {
        (void)(nullptr);
      } else {
        const auto snap = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp762);
        if (al_truthy(ws::acr_ws_send_text(conn, snap))) {
          (void)(ws_recv_loop(conn, engine, pusher));
        }
      }
    }
    (void)(try_send_engine(engine, ObsWsDetach{pusher}));
    (void)(try_send_ws(pusher, WsSubStop{}));
    (void)(ws::acr_ws_close(conn, int64_t{1000}, "bye"));
    return al_sym("ok");
  }
}

/// Return default observer options: 256-event ring buffer, kill disabled (fail-closed), WS enabled.
[[nodiscard]] ObsOpts observer_default_opts() {
  return make_obsopts(int64_t{256}, nullptr, "alien-acr", true, int64_t{5000});
}

/// Return the bound HTTP TCP port of a running observer.
[[nodiscard]] int64_t observer_port(Observer o) {
  return o.http_port;
}

/// Return the bound WebSocket TCP port of a running observer (0 if WebSocket stream is disabled).
[[nodiscard]] int64_t observer_ws_port(Observer o) {
  const auto xar_m = o;
  if (const auto* xar_v = al_get_if<Observer>(xar_m)) {
    const auto wp = xar_v->ws_port;
    return wp;
  }
  return {};
}

/// Return the active X-Observer-Token secret (empty string when allow-kill is disabled).
[[nodiscard]] std::string observer_kill_token(Observer o) {
  const auto xar_m = o;
  if (const auto* xar_v = al_get_if<Observer>(xar_m)) {
    const auto tok = xar_v->kill_token;
    return tok;
  }
  return {};
}

/// Return the typed handle of the live (possibly restarted) engine as reported by the router, or the
/// stable router handle itself when no engine answers within 2 s (both reach the current engine).
// effects: (!io !actors)
[[nodiscard]] AlPid<ObsCmd> observer_pid(Observer o) {
  const auto router = o.router;
  if (!_x_acr_rt_pid_alive(router)) {
    return router;
  } else {
    const auto ref = next_rpc_ref();
    (void)(al_send(router, ObsGetEngine{al_self(), ref}));
    [[maybe_unused]] const auto _x_xar_t18_tmp762 = await_obs_reply_on(router, ref, int64_t{25}, int64_t{2000});
    if (al_is_null(_x_xar_t18_tmp762)) {
      return router;
    } else {
      const auto rep = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp762);
      const auto xar_m = rep;
      if (const auto* xar_v = al_get_if<ObsEngineReply>(xar_m)) {
        const auto e = xar_v->engine;
        return e;
      }
      return router;
    }
  }
}

/// Stop the router (which stops the engine supervisor and any live engine), returning t once it confirms.
// local
// effects: (!io !actors !try)
[[nodiscard]] bool stop_router(AlPid<ObsCmd> router) {
  if (!_x_acr_rt_pid_alive(router)) {
    return false;
  } else {
    const auto ref = next_rpc_ref();
    if (!(try_send_engine(router, ObsRouterStop{al_self(), ref}))) {
      return false;
    } else {
      [[maybe_unused]] const auto _x_xar_t18_tmp762 = await_obs_reply_on(router, ref, int64_t{25}, int64_t{6000});
      if (al_is_null(_x_xar_t18_tmp762)) {
        return false;
      } else {
        const auto rep = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp762);
        const auto xar_m = rep;
        if (const auto* xar_v = al_get_if<ObsAck>(xar_m)) {
          const auto ok = xar_v->ok;
          return al_truthy(ok);
        }
        return false;
      }
    }
  }
}

/// Start a supervised observer with explicit kill-token; fails closed on invalid port or empty token when allow-kill is t.
/// The HTTP/WS handlers and the handle hold the stable router, so they keep working across engine restarts.
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<Observer> observer_start_opts_with_token(int64_t port, ObsOpts opts, std::string kill_token) {
  if ((port < int64_t{0}) || (port > int64_t{65535})) {
    return std::nullopt;
  } else if (al_truthy(opts.allow_kill) && (al_len(kill_token) <= int64_t{0})) {
    return std::nullopt;
  } else {
    const auto active_token = al_if(al_truthy(opts.allow_kill), [&]() { return kill_token; }, [&]() { return ""; });
    const auto start_ns = al_sys_time_ns();
    const auto me = al_self();
    const AlPid<ObsCmd> router = al_spawn([=]() -> AlVal {
      return obs_router_entry(start_ns, opts);
    }, nullptr);
    const auto eref = next_rpc_ref();
    [[maybe_unused]] const auto _ask = try_send_engine(router, ObsGetEngine{me, eref});
    const auto eng = await_obs_reply_opt(eref, int64_t{5000});
    if (al_is_null(eng)) {
      (void)(stop_router(router));
      return std::nullopt;
    } else {
      const auto ws_srv = [&]() -> AlVal {
        if (al_truthy(opts.ws_enabled)) {
          return ws::acr_ws_serve_opts(
            int64_t{0},
            [=](ws::Wsconn conn) -> AlSym {
              return obs_ws_dispatch(router, conn);
            },
            ws::acr_ws_default_opts()
          );
        } else {
          return nullptr;
        }
      }();
      const auto wport = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_xar_t18_tmp762 = ws_srv;
        if (al_is_null(_x_xar_t18_tmp762)) {
          return int64_t{0};
        } else {
          const auto w = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp762);
          return ws::acr_ws_port(w);
        }
      }();
      const auto html_body = render_dashboard_html(opts, wport, active_token);
      const auto http_srv = http::acr_http_start(
        port,
        [=](http::Httpreq req) -> http::Httpresp {
          return obs_http_dispatch(router, opts, active_token, html_body, req);
        },
        [&]() -> AlVal {
          const http::Httpstartopts hopts = AlMap{{al_sym(":read-timeout-ms"), opts.read_timeout_ms}};
          return hopts;
        }()
      );
      [[maybe_unused]] const auto _x_xar_t18_tmp762 = http_srv;
      if (al_is_null(_x_xar_t18_tmp762)) {
        const auto sref = next_rpc_ref();
        {
          [[maybe_unused]] const auto _x_xar_t18_tmp762_2 = ws_srv;
          if (al_is_null(_x_xar_t18_tmp762_2)) {
            (void)(nullptr);
          } else {
            const auto w = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp762_2);
            (void)(ws::acr_ws_stop(w));
          }
        }
        (void)(try_send_engine(router, ObsShutdown{me, sref}));
        (void)(await_obs_reply_opt(sref, int64_t{1500}));
        (void)(stop_router(router));
        return std::nullopt;
      } else {
        const auto srv = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp762);
        const auto bound_port = http::acr_http_port(srv);
        const auto pref = next_rpc_ref();
        (void)(al_send(router, ObsSetHttpPort{me, pref, bound_port}));
        (void)(await_obs_reply_opt(pref, int64_t{2000}));
        return make_observer(router, bound_port, wport, srv, ws_srv, opts, active_token);
      }
    }
  }
}

/// Start a supervised observer on port (0 = ephemeral), auto-generating a CSPRNG kill-token when allow-kill is t.
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<Observer> observer_start_opts(int64_t port, ObsOpts opts) {
  if ((port < int64_t{0}) || (port > int64_t{65535})) {
    return std::nullopt;
  } else {
    const auto tok = al_if(al_truthy(opts.allow_kill), [&]() { return generate_kill_token(); }, [&]() { return ""; });
    return observer_start_opts_with_token(port, opts, tok);
  }
}

/// Start a supervised observer on port (0 for ephemeral) with default fail-closed options.
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<Observer> observer_start(int64_t port) {
  return observer_start_opts(port, observer_default_opts());
}

/// Cleanly stop the observer HTTP server, WebSocket server, engine actor, engine supervisor, and router.
// effects: (!io !actors !try)
[[nodiscard]] bool observer_stop(Observer o) {
  const auto me = al_self();
  const auto ws_srv = o.ws_srv;
  const auto router = o.router;
  const auto sref = next_rpc_ref();
  (void)(http::acr_http_stop(o.http_srv));
  {
    [[maybe_unused]] const auto _x_xar_t18_tmp762 = ws_srv;
    if (al_is_null(_x_xar_t18_tmp762)) {
      (void)(nullptr);
    } else {
      const auto w = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp762);
      (void)(ws::acr_ws_stop(w));
    }
  }
  if (!_x_acr_rt_pid_alive(router)) {
    return false;
  } else {
    (void)(try_send_engine(router, ObsShutdown{me, sref}));
    (void)(await_obs_reply_on(router, sref, int64_t{25}, int64_t{1500}));
    return stop_router(router);
  }
}

/// Send a typed observer request and extract its reply payload, with a per-call fallback.
// macro
[[nodiscard]] AlVal obs_call(auto engine, auto command, auto args, auto reply, auto fallback) {
  return al_list(
    al_sym("let"),
    al_list(
      al_list(al_sym("eng#"), engine),
      al_list(al_sym("ref#"), al_list(al_sym("next-rpc-ref")))
    ),
    al_list(
      al_sym("if"),
      sexp(al_sym("not"), sexp(al_sym("__acr_rt_pid_alive"), al_sym("eng#"))),
      sexp(al_sym("error"), "acr_observer: engine rpc timeout"),
      al_list(
        al_sym("progn"),
        al_list(
          al_sym("send"),
          al_sym("eng#"),
          al_cons(command, al_cons(sexp(al_sym("self")), al_cons(al_sym("ref#"), args)))
        ),
        al_list(
          al_sym("match"),
          al_list(al_sym("await-obs-reply"), al_sym("eng#"), al_sym("ref#")),
          al_list(al_list(reply, al_sym("_"), al_sym("value#")), al_sym("value#")),
          al_list(al_sym("_"), fallback)
        )
      )
    )
  );
}

/// Register actor target with name, role, and tags; automatically monitors target for DOWN notices.
/// Returns the assigned stable integer process ID.
// effects: (!io !actors)
template <typename M = AlVal>
[[nodiscard]] int64_t observer_register(Observer o, AlPid<M> target, std::string name, std::string role, std::vector<std::string> tags) {
  const auto router = o.router;
  if (!_x_acr_rt_pid_alive(router)) {
    throw std::runtime_error(al_str("acr_observer: engine rpc timeout"));
  } else {
    const auto key = al_str(target);
    const auto proxy = spawn_target_proxy(target, router, key);
    return obs_call(router, obsreg, key(proxy, name, role, tags), obsidreply, int64_t{0});
  }
}

/// Remove actor target from the observer registry and log an unregister event.
// effects: (!io !actors)
template <typename M = AlVal>
[[nodiscard]] bool observer_unregister(Observer o, AlPid<M> target) {
  return al_truthy(obs_call(o.router, obsunreg, al_str(target)(), obsack, nullptr));
}

/// Record message count delta and optional latency sample (microseconds) for target actor.
// effects: (!io !actors)
template <typename M = AlVal>
[[nodiscard]] bool observer_record_metric(Observer o, AlPid<M> target, int64_t msg_delta, int64_t latency_us) {
  return al_truthy(obs_call(o.router, obsmetric, al_str(target)(msg_delta, latency_us), obsack, nullptr));
}

/// Append a custom trace or latency event to the bounded ring buffer, returning its sequence number.
// effects: (!io !actors)
[[nodiscard]] int64_t observer_record_event(Observer o, std::string kind, int64_t pid_id, std::string name, std::string detail, int64_t latency_us) {
  return obs_call(
    o.router,
    obsrecordevent,
    kind(pid_id, name, detail, latency_us),
    obsidreply,
    int64_t{0}
  );
}

/// Return all currently tracked process records ordered by registration ID.
// effects: (!io !actors)
[[nodiscard]] std::vector<ObsProcess> observer_processes(Observer o) {
  return obs_call(o.router, obsgetprocesses, nullptr, obsprocessesreply, nullptr);
}

/// Return the tracked ObsProcess record for target actor, or nil if not registered.
// effects: (!io !actors)
template <typename M = AlVal>
[[nodiscard]] std::optional<ObsProcess> observer_process_info(Observer o, AlPid<M> target) {
  return obs_call(o.router, obsgetprocessinfo, al_str(target)(), obsprocinforeply, nullptr);
}

/// Return aggregate live/dead/crash/throughput/ring-buffer summary metrics.
// effects: (!io !actors)
[[nodiscard]] ObsSummary observer_summary(Observer o) {
  return obs_call(
    o.router,
    obsgetsummary,
    nullptr,
    obssummaryreply,
    make_obssummary(
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0}
    )
  );
}

/// Return internal dead-queue and monitor-table telemetry for verifying bounded memory invariants.
// effects: (!io !actors)
[[nodiscard]] ObsInternals observer_internals(Observer o) {
  return obs_call(
    o.router,
    obsgetinternals,
    nullptr,
    obsinternalsreply,
    make_obsinternals(int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0})
  );
}

/// Register or update a supervisor node in the topology tree and monitor its pid.
/// Returns the assigned supervisor ID.
// effects: (!io !actors)
template <typename M = AlVal>
[[nodiscard]] int64_t observer_register_supervisor(Observer o, AlPid<M> sup_pid, std::string name, std::string strategy, int64_t parent_id, std::vector<int64_t> children, int64_t restarts, std::string health) {
  const auto router = o.router;
  if (!_x_acr_rt_pid_alive(router)) {
    throw std::runtime_error(al_str("acr_observer: engine rpc timeout"));
  } else {
    const auto key = al_str(sup_pid);
    const auto proxy = spawn_target_proxy(sup_pid, router, key);
    return obs_call(
      router,
      obsregsup,
      key(proxy, name, strategy, parent_id, children, restarts, health),
      obsidreply,
      int64_t{0}
    );
  }
}

/// Remove supervisor node sup-pid from the observer topology registry.
// effects: (!io !actors)
template <typename M = AlVal>
[[nodiscard]] bool observer_unregister_supervisor(Observer o, AlPid<M> sup_pid) {
  return al_truthy(obs_call(o.router, obsunregsup, al_str(sup_pid)(), obsack, nullptr));
}

/// Increment the restart counter of supervisor sup-id and record a restart event in the ring buffer.
// effects: (!io !actors)
[[nodiscard]] bool observer_record_restart(Observer o, int64_t sup_id, std::string detail) {
  return al_truthy(obs_call(o.router, obsrecordrestart, sup_id(detail), obsack, nullptr));
}

/// Return all registered supervisor nodes ordered by supervisor ID.
// effects: (!io !actors)
[[nodiscard]] std::vector<ObsSupNode> observer_tree(Observer o) {
  return obs_call(o.router, obsgettree, nullptr, obstreereply, nullptr);
}

/// Return the latest retained events from the bounded ring buffer in chronological order.
// effects: (!io !actors)
[[nodiscard]] std::vector<ObsEvent> observer_events(Observer o) {
  return obs_call(o.router, obsgetevents, nullptr, obseventsreply, nullptr);
}

}  // namespace acr_observer

