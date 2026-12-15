// [Alien pure view (cpp) | 218 fns, 16 structs | 73 effectful]
// effects: spawn=6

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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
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
inline void al_assert(bool ok, const char* kind) { if (!ok) throw std::runtime_error(kind); }
inline AlVal al_recv_timeout(const AlVal&) { return nullptr; }
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_sha256(const std::string&) { return std::string(32, '\0'); }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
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

namespace acr_quic {

struct QRBool;
struct QRInt;
struct QRData;
struct QRConn;
struct QRInfo;
struct QRPair;
struct QRRpc;
using QReply = std::variant<QRBool, QRInt, QRData, QRConn, QRInfo, QRPair, QRRpc>;

// export: quicconfig, quicidentity, quicconn, quiclistener, quicstats, qkeys, qhdr, qpacket, qframe, fpadding, fping, fack, fresetstream, fstopsending, fcrypto, fnewtoken, fstream, fmaxdata, fmaxstreamdata, fmaxstreams, fblocked, fnewconnid, fretireconnid, fpathchallenge, fpathresponse, fconnclose, fhandshakedone, qmsg, qreply, qrbool, qrint, qrdata, qrconn, qrinfo, qrpair, qrrpc, make-quicconfig, quicconfig-alpn, quicconfig-drop-every, quicconfig-pub, quicconfig-max-dgram, quicidentity-seed, quicidentity-pub, make-qkeys, qkeys-key, qkeys-iv, qkeys-hp, qhdr-long, qhdr-ptype, qhdr-dcid, qhdr-scid, qhdr-token, qhdr-pnoff, qhdr-end, qpacket-pn, qpacket-payload, make-quicconn, quicconn-pid, quicconn-client, quiclistener-port, quicstats-state, quicstats-cwnd, quicstats-ssthresh, quicstats-bif, quicstats-sent, quicstats-recv, quicstats-lost, quicstats-retx, quicstats-dropped, quicstats-srtt-us, quicstats-peer-code, quicstats-local-code, quicstats-streams, quicstats-dcid, quic-hex, quic-unhex, quic-vlq-len, quic-vlq-encode, quic-vlq-decode, quic-vlq-decode-min, quic-pn-encode-len, quic-pn-decode, quic-encode-frame, quic-encode-frames, quic-decode-frames, quic-parse-header, quic-unprotect, quic-protect-long, quic-protect-short, quic-initial-secrets, quic-derive-keys, quic-derive-aes128-keys, quic-derive-keys-for, quic-new-identity, quic-server-config, quic-client-config, quic-config-with-drop, quic-config-with-windows, quic-config-with-max-datagram, quic-listen, quic-listen-cipher, quic-listen-no-mig, quic-listener-port, quic-listener-conns, quic-accept, quic-accept-async, quic-listener-close, quic-pn-window-add, quic-pn-window-dup, quic-debug-frames, quic-debug-dgrams, quic-debug-acks, quic-debug-mig, quic-debug-ku, quic-debug-abort, quic-connect, quic-connect-cipher, quic-migrate, quic-open-stream, quic-stream-send, quic-stream-send-async, quic-open-send, quic-stream-rpc, quic-set-goaway, quic-stream-recv, quic-stream-reset, quic-stream-abort, quic-accept-stream, quic-accept-stream-async, quic-accept-stream-data-async, quic-close, quic-stats, quic-key-update, quic-key-phase, quic-gso-stats

// using namespace acr_net  (import acr_net)
// namespace tls = acr_tls  (import acr_tls)
// using namespace acr_quic_wire  (import acr_quic_wire)
// namespace qc = acr_quic_crypto  (import acr_quic_crypto)
// namespace qcc = acr_quic_cc  (import acr_quic_cc)
// namespace qtx = acr_quic_tx  (import acr_quic_tx)

/// QUIC frames; FAck ranges are descending (largest . smallest) pairs, FBlocked kind is the
/// wire type 0x14..0x17 (DATA_BLOCKED, STREAM_DATA_BLOCKED, STREAMS_BLOCKED bidi/uni).
struct FPadding {
  int64_t n;
};

struct FPing {};

struct FAck {
  int64_t delay;
  std::vector<std::pair<int64_t, int64_t>> ranges;
};

struct FResetStream {
  int64_t sid;
  int64_t code;
  int64_t final_;
};

struct FStopSending {
  int64_t sid;
  int64_t code;
};

struct FCrypto {
  int64_t off;
  std::string data;
};

struct FNewToken {
  std::string token;
};

struct FStream {
  int64_t sid;
  int64_t off;
  std::string data;
  bool fin;
};

struct FMaxData {
  int64_t limit;
};

struct FMaxStreamData {
  int64_t sid;
  int64_t limit;
};

struct FMaxStreams {
  bool bidi;
  int64_t limit;
};

struct FBlocked {
  int64_t kind;
  int64_t sid;
  int64_t limit;
};

struct FNewConnId {
  int64_t seq;
  int64_t retire;
  std::string cid;
  std::string token;
};

struct FRetireConnId {
  int64_t seq;
};

struct FPathChallenge {
  std::string data;
};

struct FPathResponse {
  std::string data;
};

struct FConnClose {
  bool app;
  int64_t code;
  int64_t ftype;
  std::string reason;
};

struct FHandshakeDone {};

using QFrame = std::variant<FPadding, FPing, FAck, FResetStream, FStopSending, FCrypto, FNewToken, FStream, FMaxData, FMaxStreamData, FMaxStreams, FBlocked, FNewConnId, FRetireConnId, FPathChallenge, FPathResponse, FConnClose, FHandshakeDone>;

/// Packet protection material for one direction of one packet number space ("" key = absent).
struct QKeys {
  std::string key;
  std::string iv;
  std::string hp;
};

[[nodiscard]] inline QKeys make_qkeys(std::string key, std::string iv, std::string hp) {
  return QKeys{std::move(key), std::move(iv), std::move(hp)};
}

/// Parsed but still protected packet header; pnoff and end are offsets into the packet bytes.
struct QHdr {
  bool long_;
  int64_t ptype;
  std::string dcid;
  std::string scid;
  std::string token;
  int64_t pnoff;
  int64_t end;
};

[[nodiscard]] inline QHdr make_qhdr(bool long_, int64_t ptype, std::string dcid, std::string scid, std::string token, int64_t pnoff, int64_t end) {
  return QHdr{std::move(long_), std::move(ptype), std::move(dcid), std::move(scid), std::move(token), std::move(pnoff), std::move(end)};
}

/// Successfully authenticated packet: full packet number, plaintext payload, unmasked first byte.
struct QPacket {
  int64_t pn;
  std::string payload;
  int64_t first;
};

[[nodiscard]] inline QPacket make_qpacket(int64_t pn, std::string payload, int64_t first) {
  return QPacket{std::move(pn), std::move(payload), std::move(first)};
}

/// Endpoint configuration: Ed25519 seed (server), server public key (server) or pinned key (client,
/// "" accepts any key that proves possession), ALPN, simulated loss, idle timeout, flow control
/// windows and peer stream limit (high bits 30..40 of max-streams store optional max-dgram 1200..1452).
struct QuicConfig {
  std::string seed;
  std::string pub;
  std::string alpn;
  int64_t drop_every;
  int64_t idle_ms;
  int64_t max_data;
  int64_t max_stream_data;
  int64_t max_streams;
};

[[nodiscard]] inline QuicConfig make_quicconfig(std::string seed, std::string pub, std::string alpn, int64_t drop_every, int64_t idle_ms, int64_t max_data, int64_t max_stream_data, int64_t max_streams) {
  return QuicConfig{std::move(seed), std::move(pub), std::move(alpn), std::move(drop_every), std::move(idle_ms), std::move(max_data), std::move(max_stream_data), std::move(max_streams)};
}

/// Server Ed25519 identity: 32-byte private seed and raw public key.
struct QuicIdentity {
  std::string seed;
  std::string pub;
};

[[nodiscard]] inline QuicIdentity make_quicidentity(std::string seed, std::string pub) {
  return QuicIdentity{std::move(seed), std::move(pub)};
}

/// Snapshot of connection state: state 0 handshake, 1 established, 2 closing, 3 draining/closed;
/// close codes are -1 until a CONNECTION_CLOSE is received (peer) or sent (local).
struct QuicStats {
  int64_t state;
  int64_t cwnd;
  int64_t ssthresh;
  int64_t bif;
  int64_t sent;
  int64_t recv;
  int64_t lost;
  int64_t retx;
  int64_t dropped;
  int64_t srtt_us;
  int64_t peer_code;
  int64_t local_code;
  int64_t streams;
  std::string dcid;
};

[[nodiscard]] inline QuicStats make_quicstats(int64_t state, int64_t cwnd, int64_t ssthresh, int64_t bif, int64_t sent, int64_t recv, int64_t lost, int64_t retx, int64_t dropped, int64_t srtt_us, int64_t peer_code, int64_t local_code, int64_t streams, std::string dcid) {
  return QuicStats{std::move(state), std::move(cwnd), std::move(ssthresh), std::move(bif), std::move(sent), std::move(recv), std::move(lost), std::move(retx), std::move(dropped), std::move(srtt_us), std::move(peer_code), std::move(local_code), std::move(streams), std::move(dcid)};
}

/// Mailbox protocol of the QUIC endpoint (listener) and connection actors.
struct QDgram {
  std::string data;
  std::string ip;
  int64_t port;
};

struct QDgrams {
  std::vector<std::pair<std::string, std::pair<std::string, std::vector<int64_t>>>> items;
};

struct QOpen {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
  bool bidi;
};

struct QSend {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
  int64_t sid;
  std::string data;
  bool fin;
};

struct QSendAsync {
  int64_t sid;
  std::string data;
  bool fin;
};

struct QSendPart {
  int64_t sid;
  std::string data;
};

struct QOpenSend {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
  bool bidi;
  std::string data;
  bool fin;
};

struct QOpenBuf {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
  std::string data;
};

struct QSendRecv {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
  int64_t sid;
  std::string data;
  int64_t tmo;
};

struct QOpenSendRecv {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
  std::string data;
  int64_t tmo;
};

struct QSetGoaway {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
  int64_t id;
};

struct QRecv {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
  int64_t sid;
  int64_t tmo;
};

struct QReset {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
  int64_t sid;
  int64_t code;
};

struct QAbort {
  int64_t sid;
  int64_t code;
};

struct QAcceptStream {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
  int64_t tmo;
};

struct QAcceptStreamData {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
  int64_t tmo;
};

struct QWaitReady {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
  int64_t tmo;
};

struct QClose {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
  int64_t code;
  std::string reason;
};

struct QMigrate {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
};

struct QKeyUpdate {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
};

struct QKuInfo {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
};

struct QGsoInfo {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
};

struct QInfo {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
};

struct QConnUp {
  AlPid<AlBox<QMsg>> conn;
};

struct QConnDown {
  std::vector<std::string> cids;
};

struct QRegCids {
  AlPid<AlBox<QMsg>> conn;
  std::vector<std::string> cids;
};

struct QAccept {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
  int64_t tmo;
};

struct QStop {
  AlPid<AlBox<QReply>> reply;
  int64_t tag;
};

using QMsg = std::variant<QDgram, QDgrams, QOpen, QSend, QSendAsync, QSendPart, QOpenSend, QOpenBuf, QSendRecv, QOpenSendRecv, QSetGoaway, QRecv, QReset, QAbort, QAcceptStream, QAcceptStreamData, QWaitReady, QClose, QMigrate, QKeyUpdate, QKuInfo, QGsoInfo, QInfo, QConnUp, QConnDown, QRegCids, QAccept, QStop>;

/// Replies to API callers, correlated by the caller's tag. QRData: ok nil means error/reset/closed,
/// ok t with empty data and fin nil means the receive timed out.
struct QRBool {
  int64_t tag;
  bool ok;
};

struct QRInt {
  int64_t tag;
  int64_t v;
};

struct QRData {
  int64_t tag;
  std::string data;
  bool fin;
  bool ok;
};

struct QRConn {
  int64_t tag;
  std::optional<AlPid<QMsg>> conn;
};

struct QRInfo {
  int64_t tag;
  QuicStats info;
};

struct QRPair {
  int64_t tag;
  int64_t a;
  int64_t b;
};

struct QRRpc {
  int64_t tag;
  int64_t sid;
  std::string data;
  bool fin;
  bool ok;
};

/// Handle to a QUIC connection actor.
struct QuicConn {
  AlPid<QMsg> pid;
  bool client;
};

[[nodiscard]] inline QuicConn make_quicconn(AlPid<QMsg> pid, bool client) {
  return QuicConn{std::move(pid), std::move(client)};
}

/// Handle to a QUIC listener (endpoint actor, bound port and UDP socket handle).
struct QuicListener {
  AlPid<QMsg> pid;
  int64_t port;
  int64_t fd;
};

[[nodiscard]] inline QuicListener make_quiclistener(AlPid<QMsg> pid, int64_t port, int64_t fd) {
  return QuicListener{std::move(pid), std::move(port), std::move(fd)};
}

/// One packet number space: numbering, received ranges and replay floor, sent packets, queued frames, CRYPTO
/// stream state (reassembly chunks, contiguous offset, unparsed handshake bytes) and keys.
struct QSpace {
  int64_t next_pn;
  int64_t largest_rx;
  std::vector<std::pair<int64_t, int64_t>> rx_ranges;
  int64_t rx_floor;
  bool ack_pending;
  int64_t largest_acked;
  Senttree<QFrame> sent;
  std::vector<QFrame> pending;
  int64_t crypto_tx;
  Chunktree crypto_rx;
  int64_t crypto_rx_off;
  std::string crypto_buf;
  QKeys tx;
  QKeys rx;
};

[[nodiscard]] inline QSpace make_qspace(int64_t next_pn, int64_t largest_rx, std::vector<std::pair<int64_t, int64_t>> rx_ranges, int64_t rx_floor, bool ack_pending, int64_t largest_acked, Senttree<QFrame> sent, std::vector<QFrame> pending, int64_t crypto_tx, Chunktree crypto_rx, int64_t crypto_rx_off, std::string crypto_buf, QKeys tx, QKeys rx) {
  return QSpace{std::move(next_pn), std::move(largest_rx), std::move(rx_ranges), std::move(rx_floor), std::move(ack_pending), std::move(largest_acked), std::move(sent), std::move(pending), std::move(crypto_tx), std::move(crypto_rx), std::move(crypto_rx_off), std::move(crypto_buf), std::move(tx), std::move(rx)};
}

/// A blocked API call waiting for data (rpc t sends QRRpc with sid), a peer stream or handshake completion.
struct QPend {
  AlPid<QReply> reply;
  int64_t tag;
  int64_t sid;
  int64_t deadline;
  bool rpc;
};

[[nodiscard]] inline QPend make_qpend(AlPid<QReply> reply, int64_t tag, int64_t sid, int64_t deadline, bool rpc) {
  return QPend{std::move(reply), std::move(tag), std::move(sid), std::move(deadline), std::move(rpc)};
}

/// Complete connection actor state; born, rx-bytes, tx-bytes and validated drive the server
/// handshake timeout and the RFC 9000 Section 8.1 anti-amplification limit, and path-resps counts
/// queued PATH_RESPONSE frames so a PATH_CHALLENGE flood cannot grow the send queue.
struct QConn {
  bool client;
  int64_t fd;
  std::string ip;
  int64_t port;
  std::string dcid;
  std::string scid;
  std::string odcid;
  QuicConfig cfg;
  int64_t state;
  QSpace sp0;
  QSpace sp1;
  QSpace sp2;
  std::unordered_map<int64_t, Qstream> streams;
  std::vector<int64_t> sendq;
  std::vector<int64_t> new_streams;
  Qflow flow;
  Qcong cc;
  Qcnt cnt;
  Qhs hs;
  std::vector<QPend> reads;
  std::vector<QPend> accepts;
  std::vector<QPend> readys;
  std::optional<AlPid<QMsg>> endpoint;
  std::vector<std::string> early;
  int64_t last_rx;
  int64_t err_code;
  std::string err_reason;
  int64_t peer_code;
  int64_t local_code;
  std::optional<QPend> close_req;
  int64_t close_code;
  std::string close_reason;
  std::string close_dgram;
  int64_t close_resends;
  bool close_due;
  int64_t linger;
  int64_t discard;
  bool announced;
  int64_t born;
  int64_t rx_bytes;
  int64_t tx_bytes;
  bool validated;
  int64_t path_resps;
  qcc::Qpath path;
  qcc::Qcids cids;
  std::optional<AlPid<QMsg>> rd;
  qtx::Qslotku ku;
  int64_t ku_prev_exp;
  qtx::Qgso gso;
  int64_t app_goaway;
};

[[nodiscard]] inline QConn make_qconn(bool client, int64_t fd, std::string ip, int64_t port, std::string dcid, std::string scid, std::string odcid, QuicConfig cfg, int64_t state, QSpace sp0, QSpace sp1, QSpace sp2, std::unordered_map<int64_t, Qstream> streams, std::vector<int64_t> sendq, std::vector<int64_t> new_streams, Qflow flow, Qcong cc, Qcnt cnt, Qhs hs, std::vector<QPend> reads, std::vector<QPend> accepts, std::vector<QPend> readys, std::optional<AlPid<QMsg>> endpoint, std::vector<std::string> early, int64_t last_rx, int64_t err_code, std::string err_reason, int64_t peer_code, int64_t local_code, std::optional<QPend> close_req, int64_t close_code, std::string close_reason, std::string close_dgram, int64_t close_resends, bool close_due, int64_t linger, int64_t discard, bool announced, int64_t born, int64_t rx_bytes, int64_t tx_bytes, bool validated, int64_t path_resps, qcc::Qpath path, qcc::Qcids cids, std::optional<AlPid<QMsg>> rd, qtx::Qslotku ku, int64_t ku_prev_exp, qtx::Qgso gso, int64_t app_goaway) {
  return QConn{std::move(client), std::move(fd), std::move(ip), std::move(port), std::move(dcid), std::move(scid), std::move(odcid), std::move(cfg), std::move(state), std::move(sp0), std::move(sp1), std::move(sp2), std::move(streams), std::move(sendq), std::move(new_streams), std::move(flow), std::move(cc), std::move(cnt), std::move(hs), std::move(reads), std::move(accepts), std::move(readys), std::move(endpoint), std::move(early), std::move(last_rx), std::move(err_code), std::move(err_reason), std::move(peer_code), std::move(local_code), std::move(close_req), std::move(close_code), std::move(close_reason), std::move(close_dgram), std::move(close_resends), std::move(close_due), std::move(linger), std::move(discard), std::move(announced), std::move(born), std::move(rx_bytes), std::move(tx_bytes), std::move(validated), std::move(path_resps), std::move(path), std::move(cids), std::move(rd), std::move(ku), std::move(ku_prev_exp), std::move(gso), std::move(app_goaway)};
}

/// Result of a read attempt: status 0 nothing yet, 1 data/FIN delivered, 2 error.
struct RdRes {
  QConn c;
  int64_t status;
  std::string data;
  bool fin;
};

[[nodiscard]] inline RdRes make_rdres(QConn c, int64_t status, std::string data, bool fin) {
  return RdRes{std::move(c), std::move(status), std::move(data), std::move(fin)};
}

/// Listener state: socket, routing table DCID -> connection, monitored live server connection actors,
/// accept queue, waiters, optional TLS 1.3 cipher preference and disable_active_migration flag.
struct QEp {
  int64_t fd;
  int64_t port;
  QuicConfig cfg;
  std::unordered_map<std::string, AlPid<QMsg>> conns;
  std::unordered_map<AlPid<QMsg>, int64_t> live;
  std::vector<AlPid<QMsg>> ready;
  std::vector<QPend> waiters;
  std::optional<QPend> stopping;
  int64_t kills;
  int64_t cipher_pref;
  bool no_mig;
};

[[nodiscard]] inline QEp make_qep(int64_t fd, int64_t port, QuicConfig cfg, std::unordered_map<std::string, AlPid<QMsg>> conns, std::unordered_map<AlPid<QMsg>, int64_t> live, std::vector<AlPid<QMsg>> ready, std::vector<QPend> waiters, std::optional<QPend> stopping, int64_t kills, int64_t cipher_pref, bool no_mig) {
  return QEp{std::move(fd), std::move(port), std::move(cfg), std::move(conns), std::move(live), std::move(ready), std::move(waiters), std::move(stopping), std::move(kills), std::move(cipher_pref), std::move(no_mig)};
}

struct QKeys;
struct QHdr;
struct QPacket;
struct QuicConfig;
struct QuicIdentity;
struct QuicStats;
struct QuicConn;
struct QuicListener;
struct QSpace;
struct QPend;
struct QConn;
struct RdRes;
struct QEp;
[[nodiscard]] QKeys quic_derive_keys_for(int64_t cipher, std::string secret);
[[nodiscard]] QSpace cspace(QConn c, int64_t i);
[[nodiscard]] QConn credit_streams(QConn c, bool uni);
[[nodiscard]] std::pair<QConn, std::vector<QFrame>> next_packet(QConn c, int64_t i);
[[nodiscard]] std::pair<QConn, std::string> build_packet(QConn c0, int64_t i, std::vector<QFrame> fs, int64_t now);
[[nodiscard]] int64_t close_space(QConn c);
[[nodiscard]] QConn consume_credit(QConn c, Qstream st, int64_t n);
[[nodiscard]] AlSym conn_loop(QConn c);
[[nodiscard]] AlSym conn_on_msg(QConn c, QMsg msg);
[[nodiscard]] AlSym reader_start(int64_t fd, AlPid<QMsg> target);
[[nodiscard]] bool call_bool(QuicConn c, QMsg msg, int64_t tag, int64_t wait);

/// 1. Wire re-exports: hex, RFC 9000 Section 16 varints & Section 17.1 packet numbers
/// Lowercase hex encoding of a byte string, used by tests and diagnostics.
[[nodiscard]] std::string quic_hex(std::string s) {
  return hex_loop(s, al_fx_sub(al_len(s), int64_t{1}), nullptr);
}

/// Decode a hex string to bytes, or nil for odd length or invalid digits.
[[nodiscard]] std::optional<std::string> quic_unhex(std::string s) {
  return unhex(s);
}

/// Minimal encoded size of v in bytes (1, 2, 4 or 8).
[[nodiscard]] int64_t quic_vlq_len(int64_t v) {
  return vlq_len(v);
}

/// Minimal varint encoding of v, or nil when v is negative or above the fixnum ceiling.
[[nodiscard]] std::optional<std::string> quic_vlq_encode(int64_t v) {
  return vlq_encode(v);
}

/// Decode a varint at off as (value . next-offset), or nil when truncated or overflowing.
[[nodiscard]] std::optional<std::pair<int64_t, int64_t>> quic_vlq_decode(std::string s, int64_t off) {
  return vlq_decode(s, off);
}

/// Like quic-vlq-decode but also rejects non-minimal encodings (required for frame types).
[[nodiscard]] std::optional<std::pair<int64_t, int64_t>> quic_vlq_decode_min(std::string s, int64_t off) {
  return vlq_decode_min(s, off);
}

/// Bytes needed to encode pn so the peer can recover it given our largest acknowledged packet.
[[nodiscard]] int64_t quic_pn_encode_len(int64_t pn, int64_t largest_acked) {
  return pn_encode_len(pn, largest_acked);
}

/// Recover a full packet number from its truncated nbits encoding (RFC 9000 Appendix A.3).
[[nodiscard]] int64_t quic_pn_decode(int64_t largest, int64_t truncated, int64_t nbits) {
  return pn_decode(largest, truncated, nbits);
}

/// STREAM frame header (type with OFF/LEN/FIN bits, stream id, optional offset, explicit length).
// local
[[nodiscard]] std::string stream_hdr(int64_t sid, int64_t off, int64_t n, bool fin) {
  return al_cat(b1((int64_t{10} | (((off > int64_t{0}) ? int64_t{4} : int64_t{0}) | (fin ? int64_t{1} : int64_t{0})))), vlq(sid), al_if((off > int64_t{0}), [&]() { return vlq(off); }, [&]() { return ""; }), vlq(n));
}

/// Wire encoding of one frame; STREAM frames always carry an explicit length.
[[nodiscard]] std::string quic_encode_frame(QFrame f) {
  const auto xar_m = f;
  if (const auto* xar_v = std::get_if<FPadding>(&xar_m)) {
    const auto n = xar_v->n;
    return zeros(n);
  }
  if (const auto* xar_v = std::get_if<FPing>(&xar_m)) {
    (void)xar_v;
    return b1(int64_t{1});
  }
  if (const auto* xar_v = std::get_if<FAck>(&xar_m)) {
    const auto delay = xar_v->delay;
    const auto rs = xar_v->ranges;
    return enc_ack(delay, rs);
  }
  if (const auto* xar_v = std::get_if<FResetStream>(&xar_m)) {
    const auto sid = xar_v->sid;
    const auto code = xar_v->code;
    const auto fin = xar_v->final_;
    return al_cat(b1(int64_t{4}), vlq(sid), vlq(code), vlq(fin));
  }
  if (const auto* xar_v = std::get_if<FStopSending>(&xar_m)) {
    const auto sid = xar_v->sid;
    const auto code = xar_v->code;
    return al_cat(b1(int64_t{5}), vlq(sid), vlq(code));
  }
  if (const auto* xar_v = std::get_if<FCrypto>(&xar_m)) {
    const auto off = xar_v->off;
    const auto d = xar_v->data;
    return al_cat(b1(int64_t{6}), vlq(off), vlq(al_len(d)), d);
  }
  if (const auto* xar_v = std::get_if<FNewToken>(&xar_m)) {
    const auto tk = xar_v->token;
    return al_cat(b1(int64_t{7}), vlq(al_len(tk)), tk);
  }
  if (const auto* xar_v = std::get_if<FStream>(&xar_m)) {
    const auto sid = xar_v->sid;
    const auto off = xar_v->off;
    const auto d = xar_v->data;
    const auto fin = xar_v->fin;
    return al_cat(stream_hdr(sid, off, al_len(d), al_truthy(fin)), d);
  }
  if (const auto* xar_v = std::get_if<FMaxData>(&xar_m)) {
    const auto n = xar_v->limit;
    return al_cat(b1(int64_t{16}), vlq(n));
  }
  if (const auto* xar_v = std::get_if<FMaxStreamData>(&xar_m)) {
    const auto sid = xar_v->sid;
    const auto n = xar_v->limit;
    return al_cat(b1(int64_t{17}), vlq(sid), vlq(n));
  }
  if (const auto* xar_v = std::get_if<FMaxStreams>(&xar_m)) {
    const auto bidi = xar_v->bidi;
    const auto n = xar_v->limit;
    return al_cat(b1((al_truthy(bidi) ? int64_t{18} : int64_t{19})), vlq(n));
  }
  if (const auto* xar_v = std::get_if<FBlocked>(&xar_m)) {
    const auto kind = xar_v->kind;
    const auto sid = xar_v->sid;
    const auto n = xar_v->limit;
    if (kind == int64_t{21}) {
      return al_cat(b1(int64_t{21}), vlq(sid), vlq(n));
    } else {
      return al_cat(b1(kind), vlq(n));
    }
  }
  if (const auto* xar_v = std::get_if<FNewConnId>(&xar_m)) {
    const auto seq = xar_v->seq;
    const auto ret = xar_v->retire;
    const auto cid = xar_v->cid;
    const auto tok = xar_v->token;
    return al_cat(b1(int64_t{24}), vlq(seq), vlq(ret), b1(al_len(cid)), cid, tok);
  }
  if (const auto* xar_v = std::get_if<FRetireConnId>(&xar_m)) {
    const auto seq = xar_v->seq;
    return al_cat(b1(int64_t{25}), vlq(seq));
  }
  if (const auto* xar_v = std::get_if<FPathChallenge>(&xar_m)) {
    const auto d = xar_v->data;
    return al_cat(b1(int64_t{26}), d);
  }
  if (const auto* xar_v = std::get_if<FPathResponse>(&xar_m)) {
    const auto d = xar_v->data;
    return al_cat(b1(int64_t{27}), d);
  }
  if (const auto* xar_v = std::get_if<FConnClose>(&xar_m)) {
    const auto app = xar_v->app;
    const auto code = xar_v->code;
    const auto ft = xar_v->ftype;
    const auto reason = xar_v->reason;
    return al_cat(b1((al_truthy(app) ? int64_t{29} : int64_t{28})), vlq(code), al_if(al_truthy(app), [&]() { return ""; }, [&]() { return vlq(ft); }), vlq(al_len(reason)), reason);
  }
  if (const auto* xar_v = std::get_if<FHandshakeDone>(&xar_m)) {
    (void)xar_v;
    return b1(int64_t{30});
  }
  return {};
}

/// Encode frames into chunks, preserving order; STREAM payloads join the final concat uncopied.
// local
[[nodiscard]] std::string enc_frames_loop(std::vector<QFrame> fs, std::vector<std::string> acc) {
  if (al_list_empty(fs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return enc_frames_loop(
      al_tail(fs),
      [&]() -> AlVal {
        const auto xar_m = al_head(fs);
        if (const auto* xar_v = al_get_if<FStream>(xar_m)) {
          const auto sid = xar_v->sid;
          const auto off = xar_v->off;
          const auto d = xar_v->data;
          const auto fin = xar_v->fin;
          return al_cons(d, al_cons(stream_hdr(sid, off, al_len(d), al_truthy(fin)), acc));
        }
        const auto f = xar_m;
        return al_cons(quic_encode_frame(f), acc);
      }()
    );
  }
}

/// Concatenated wire encoding of a frame list (fast path for single-frame packets).
[[nodiscard]] std::string quic_encode_frames(std::vector<QFrame> fs) {
  if (al_list_empty(fs)) {
    return "";
  } else if (al_list_empty(al_tail(fs))) {
    return quic_encode_frame(al_head(fs));
  } else {
    return enc_frames_loop(fs, {});
  }
}

/// Decode an ACK frame body (ECN counts are parsed and discarded for type 0x03).
// local
[[nodiscard]] std::optional<std::pair<QFrame, int64_t>> dec_ack(std::string s, int64_t p, int64_t end, bool ecn) {
  const auto r = dec_ack_raw(s, p, end, ecn);
  if (al_is_null(r)) {
    return std::nullopt;
  } else {
    return al_cons(FAck{al_head(al_head(r)), al_tail(al_head(r))}, al_tail(r));
  }
}

/// Decode a STREAM frame body using the OFF/LEN/FIN bits of its type byte.
// local
[[nodiscard]] std::optional<std::pair<QFrame, int64_t>> dec_stream(std::string s, int64_t p, int64_t end, int64_t ft) {
  const auto r = dec_stream_raw(s, p, end, ft);
  if (al_is_null(r)) {
    return std::nullopt;
  } else {
    return al_cons(FStream{al_head(al_head(al_head(r))), al_tail(al_head(al_head(r))), al_head(al_tail(al_head(r))), al_truthy(al_tail(al_tail(al_head(r))))}, al_tail(r));
  }
}

/// Decode a CONNECTION_CLOSE body (transport 0x1c carries the offending frame type).
// local
[[nodiscard]] std::optional<std::pair<QFrame, int64_t>> dec_close(std::string s, int64_t p, int64_t end, bool app) {
  const auto r = dec_close_raw(s, p, end, app);
  if (al_is_null(r)) {
    return std::nullopt;
  } else {
    return al_cons(FConnClose{app, al_head(al_head(al_head(r))), al_tail(al_head(al_head(r))), al_tail(al_head(r))}, al_tail(r));
  }
}

/// Decode a frame whose body is n varints, building it with mk.
// local
[[nodiscard]] std::optional<std::pair<QFrame, int64_t>> dec_ints(std::string s, int64_t p, int64_t end, int64_t n, std::function<QFrame(std::vector<int64_t>)> mk) {
  const auto r = vlqs(s, p, end, n, nullptr);
  if (al_is_null(r)) {
    return std::nullopt;
  } else {
    return al_cons(mk(al_head(r)), al_tail(r));
  }
}

/// Decode the body of a non-PADDING frame of wire type ft starting at p.
// local
[[nodiscard]] std::optional<std::pair<QFrame, int64_t>> dec_frame(std::string s, int64_t p, int64_t end, int64_t ft) {
  if (ft == int64_t{1}) {
    return al_cons(FPing{}, p);
  } else if ((ft == int64_t{2}) || (ft == int64_t{3})) {
    return dec_ack(s, p, end, (ft == int64_t{3}));
  } else if (ft == int64_t{4}) {
    return dec_ints(
      s,
      p,
      end,
      int64_t{3},
      [=](std::vector<int64_t> v) -> QFrame {
        return FResetStream{al_nth(int64_t{0}, v), al_nth(int64_t{1}, v), al_nth(int64_t{2}, v)};
      }
    );
  } else if (ft == int64_t{5}) {
    return dec_ints(
      s,
      p,
      end,
      int64_t{2},
      [=](std::vector<int64_t> v) -> QFrame {
        return FStopSending{al_nth(int64_t{0}, v), al_nth(int64_t{1}, v)};
      }
    );
  } else if (ft == int64_t{6}) {
    if (!(al_truthy(vlq_ok(s, p, end)))) {
      return std::nullopt;
    } else {
      const auto rs = dec_lenbytes(s, al_fx_add(p, vlq_size_at(s, p)), end);
      if (al_is_null(rs) || (vlq_at(s, p) > al_fx_sub(vlq_ceiling(), al_len(al_head(rs))))) {
        return std::nullopt;
      } else {
        return al_cons(FCrypto{vlq_at(s, p), al_head(rs)}, al_tail(rs));
      }
    }
  } else if (ft == int64_t{7}) {
    const auto rs = dec_lenbytes(s, p, end);
    if (al_is_null(rs) || (al_len(al_head(rs)) == int64_t{0})) {
      return std::nullopt;
    } else {
      return al_cons(FNewToken{al_head(rs)}, al_tail(rs));
    }
  } else if ((ft >= int64_t{8}) && (ft <= int64_t{15})) {
    return dec_stream(s, p, end, ft);
  } else if (ft == int64_t{16}) {
    return dec_ints(
      s,
      p,
      end,
      int64_t{1},
      [=](std::vector<int64_t> v) -> QFrame {
        return FMaxData{al_nth(int64_t{0}, v)};
      }
    );
  } else if (ft == int64_t{17}) {
    return dec_ints(
      s,
      p,
      end,
      int64_t{2},
      [=](std::vector<int64_t> v) -> QFrame {
        return FMaxStreamData{al_nth(int64_t{0}, v), al_nth(int64_t{1}, v)};
      }
    );
  } else if ((ft == int64_t{18}) || (ft == int64_t{19})) {
    const auto r = stream_count_at(s, p, end);
    if (al_is_null(r)) {
      return std::nullopt;
    } else {
      return al_cons(FMaxStreams{(ft == int64_t{18}), al_head(r)}, al_tail(r));
    }
  } else if (ft == int64_t{21}) {
    return dec_ints(
      s,
      p,
      end,
      int64_t{2},
      [=](std::vector<int64_t> v) -> QFrame {
        return FBlocked{int64_t{21}, al_nth(int64_t{0}, v), al_nth(int64_t{1}, v)};
      }
    );
  } else if (ft == int64_t{20}) {
    return dec_ints(
      s,
      p,
      end,
      int64_t{1},
      [=](std::vector<int64_t> v) -> QFrame {
        return FBlocked{int64_t{20}, int64_t{0}, al_nth(int64_t{0}, v)};
      }
    );
  } else if ((ft == int64_t{22}) || (ft == int64_t{23})) {
    const auto r = stream_count_at(s, p, end);
    if (al_is_null(r)) {
      return std::nullopt;
    } else {
      return al_cons(FBlocked{ft, int64_t{0}, al_head(r)}, al_tail(r));
    }
  } else if (ft == int64_t{24}) {
    const auto r = dec_new_cid_raw(s, p, end);
    if (al_is_null(r)) {
      return std::nullopt;
    } else {
      return al_cons(FNewConnId{al_head(al_head(r)), al_tail(al_head(r)), al_head(al_head(al_tail(r))), al_tail(al_head(al_tail(r)))}, al_tail(al_tail(r)));
    }
  } else if (ft == int64_t{25}) {
    if (!(al_truthy(vlq_ok(s, p, end)))) {
      return std::nullopt;
    } else {
      return al_cons(FRetireConnId{vlq_at(s, p)}, al_fx_add(p, vlq_size_at(s, p)));
    }
  } else if ((ft == int64_t{26}) || (ft == int64_t{27})) {
    if (al_fx_add(p, int64_t{8}) > end) {
      return std::nullopt;
    } else {
      return al_cons(al_if((ft == int64_t{26}), [&]() { return FPathChallenge{al_sub(s, p, al_fx_add(p, int64_t{8}))}; }, [&]() { return FPathResponse{al_sub(s, p, al_fx_add(p, int64_t{8}))}; }), al_fx_add(p, int64_t{8}));
    }
  } else if ((ft == int64_t{28}) || (ft == int64_t{29})) {
    return dec_close(s, p, end, (ft == int64_t{29}));
  } else if (ft == int64_t{30}) {
    return al_cons(FHandshakeDone{}, p);
  } else {
    return std::nullopt;
  }
}

/// Decode frames until end; frame types must be minimally encoded and fully present.
// local
[[nodiscard]] std::optional<std::vector<QFrame>> dec_frames_loop(std::string s, int64_t off, int64_t end, std::vector<QFrame> acc) {
  if (off >= end) {
    return al_reverse(acc);
  } else if (!(al_truthy(vlq_ok(s, off, end)))) {
    return std::nullopt;
  } else {
    const auto ft = vlq_at(s, off);
    const auto sz = vlq_size_at(s, off);
    if (!(sz == quic_vlq_len(ft))) {
      return std::nullopt;
    } else if (ft == int64_t{0}) {
      const auto stop = zero_run(s, off, end);
      return dec_frames_loop(s, stop, end, al_cons(FPadding{al_fx_sub(stop, off)}, acc));
    } else {
      const auto r = dec_frame(s, al_fx_add(off, sz), end, ft);
      if (al_is_null(r)) {
        return std::nullopt;
      } else {
        return dec_frames_loop(s, al_tail(r), end, al_cons(al_head(r), acc));
      }
    }
  }
}

/// Decode a packet payload into frames, or nil when empty or malformed (FRAME_ENCODING_ERROR).
[[nodiscard]] std::optional<std::vector<QFrame>> quic_decode_frames(std::string payload) {
  if (al_len(payload) == int64_t{0}) {
    return std::nullopt;
  } else {
    return dec_frames_loop(payload, int64_t{0}, al_len(payload), {});
  }
}

/// True when a frame obliges the peer to acknowledge its packet.
// local
[[nodiscard]] bool frame_eliciting(QFrame f) {
  const auto xar_m = f;
  if (const auto* xar_v = std::get_if<FPadding>(&xar_m)) {
    (void)xar_v;
    return false;
  }
  if (const auto* xar_v = std::get_if<FAck>(&xar_m)) {
    (void)xar_v;
    return false;
  }
  if (const auto* xar_v = std::get_if<FConnClose>(&xar_m)) {
    (void)xar_v;
    return false;
  }
  return true;
}

/// True when any frame in fs is ack-eliciting.
// local
[[nodiscard]] bool frames_eliciting(std::vector<QFrame> fs) {
  if (al_list_empty(fs)) {
    return false;
  } else if (frame_eliciting(al_head(fs))) {
    return true;
  } else {
    return frames_eliciting(al_tail(fs));
  }
}

/// Absent key material for spaces whose keys are not yet derived or already discarded.
// local
[[nodiscard]] QKeys no_keys() {
  return make_qkeys("", "", "");
}

/// True when the keys can protect packets (16 B AES-128-GCM or 32 B ChaCha20-Poly1305).
// local
[[nodiscard]] bool keys_ok(QKeys k) {
  return ((al_len(k.key) == int64_t{16}) || (al_len(k.key) == int64_t{32}));
}

/// Derive ChaCha20-Poly1305 packet keys from a traffic secret with the RFC 9001 labels.
[[nodiscard]] QKeys quic_derive_keys(std::string secret) {
  return quic_derive_keys_for(qc::cipher_chacha20_poly1305(), secret);
}

/// Derive RFC 9001 AES-128-GCM packet keys (16-byte key/hp, 12-byte iv) for Initial and TLS_AES_128_GCM_SHA256.
[[nodiscard]] QKeys quic_derive_aes128_keys(std::string secret) {
  return quic_derive_keys_for(qc::cipher_aes_128_gcm(), secret);
}

/// Derive packet keys matching the negotiated TLS 1.3 cipher suite (0x1301 AES-128-GCM or 0x1303 ChaCha20).
[[nodiscard]] QKeys quic_derive_keys_for(int64_t cipher, std::string secret) {
  const auto ks = qc::quic_packet_keys(cipher, secret);
  return make_qkeys(al_nth(int64_t{0}, ks), al_nth(int64_t{1}, ks), al_nth(int64_t{2}, ks));
}

/// RFC 9001 Section 5.2 Initial secrets (client . server) for the client's original DCID.
[[nodiscard]] std::pair<std::string, std::string> quic_initial_secrets(std::string odcid) {
  return qtx::initial_secrets_raw(odcid);
}

/// Build a protected 1-RTT short header packet (spin and key phase bits zero).
[[nodiscard]] std::string quic_protect_short(std::string dcid, int64_t pn, int64_t largest_acked, std::string payload, QKeys k) {
  return qc::protect_short_raw(dcid, pn, largest_acked, payload, k.key, k.iv, k.hp);
}

/// Build a protected long header packet; ptype 0 is Initial (with token) and 2 is Handshake.
[[nodiscard]] std::string quic_protect_long(int64_t ptype, std::string dcid, std::string scid, std::string token, int64_t pn, int64_t largest_acked, std::string payload, QKeys k) {
  return qc::protect_long_raw(
    ptype,
    dcid,
    scid,
    token,
    pn,
    largest_acked,
    payload,
    k.key,
    k.iv,
    k.hp
  );
}

/// Parse the invariant and version 1 header fields of the first packet in s; short headers use
/// short-dcid-len. Returns nil for malformed, Retry, 0-RTT-less version mismatches and truncation.
[[nodiscard]] std::optional<QHdr> quic_parse_header(std::string s, int64_t short_dcid_len) {
  const auto r = parse_hdr_raw(s, short_dcid_len);
  if (al_is_null(r)) {
    return std::nullopt;
  } else {
    return make_qhdr(
      hdrraw_long(r),
      hdrraw_ptype(r),
      hdrraw_dcid(r),
      hdrraw_scid(r),
      hdrraw_token(r),
      hdrraw_pnoff(r),
      hdrraw_end(r)
    );
  }
}

/// Remove header protection and authenticate the packet; nil on any failure, including nonzero
/// reserved bits after unmasking and a short header Key Phase of 1 (key updates are not implemented).
[[nodiscard]] std::optional<QPacket> quic_unprotect(std::string pkt, QHdr h, QKeys k, int64_t largest) {
  const auto r = qc::unprotect_raw(pkt, h.pnoff, h.end, h.long_, k.key, k.iv, k.hp, largest);
  if (al_is_null(r)) {
    return std::nullopt;
  } else {
    return make_qpacket(al_head(r), al_head(al_tail(r)), al_tail(al_tail(r)));
  }
}

/// Header protection removal and AEAD authentication under negotiated suite cs, leaving reserved bits to the caller.
// local
[[nodiscard]] std::optional<QPacket> unprotect_any(int64_t cs, std::string pkt, QHdr h, QKeys k, int64_t largest) {
  const auto r = qc::unprotect_raw_any_for(cs, pkt, h.pnoff, h.end, h.long_, k.key, k.iv, k.hp, largest);
  if (al_is_null(r)) {
    return std::nullopt;
  } else {
    return make_qpacket(al_head(r), al_head(al_tail(r)), al_tail(al_tail(r)));
  }
}

/// Unpacked peer stream limit from QuicConfig, clamped safely below 2^30 (0..1073741823).
// local
[[nodiscard]] int64_t cfg_max_streams(QuicConfig c) {
  const auto v = c.max_streams;
  if (v >= int64_t{0}) {
    return imin(int64_t{1073741823}, v);
  } else if ((v <= int64_t{-1288490188800LL}) && (v >= int64_t{-1560146870271LL})) {
    return (al_fx_sub(int64_t{0}, v) & int64_t{1073741823});
  } else {
    return int64_t{0};
  }
}

/// Configured maximum 1-RTT UDP datagram size (1200..1452 bytes; defaults to RFC 9000 Section 14 safe 1200).
[[nodiscard]] int64_t quicconfig_max_dgram(QuicConfig c) {
  const auto v = c.max_streams;
  if ((v <= int64_t{-1288490188800LL}) && (v >= int64_t{-1560146870271LL})) {
    return al_shr(al_fx_sub(int64_t{0}, v), int64_t{30});
  } else {
    return int64_t{1200};
  }
}

/// Create a fresh server identity from the kernel CSPRNG.
// effects: !fs-ro
[[nodiscard]] QuicIdentity quic_new_identity() {
  const auto cert = tls::acr_tls_self_signed_cert();
  const auto pub = tls::acr_tls_cert_pubkey(al_head(cert));
  if (al_is_null(pub)) {
    throw std::runtime_error(al_str("acr_quic: identity generation failed"));
  } else {
    return make_quicidentity(al_tail(cert), pub);
  }
}

/// Server configuration with defaults (30 s idle, 1 MiB connection / 256 KiB stream windows).
[[nodiscard]] QuicConfig quic_server_config(QuicIdentity id, std::string alpn) {
  return make_quicconfig(
    id.seed,
    id.pub,
    alpn,
    int64_t{0},
    int64_t{30000},
    int64_t{1048576},
    int64_t{262144},
    int64_t{100}
  );
}

/// Client configuration pinning the server Ed25519 key (pin "" accepts any authenticated key).
[[nodiscard]] QuicConfig quic_client_config(std::string pin, std::string alpn) {
  return make_quicconfig(
    "",
    pin,
    alpn,
    int64_t{0},
    int64_t{30000},
    int64_t{1048576},
    int64_t{262144},
    int64_t{100}
  );
}

/// Enable deterministic simulated loss of every nth outbound 1-RTT ack-eliciting packet.
[[nodiscard]] QuicConfig quic_config_with_drop(QuicConfig c, int64_t n) {
  return quicconfig_with_drop_every(c, n);
}

/// Override the advertised connection and per-stream receive windows.
[[nodiscard]] QuicConfig quic_config_with_windows(QuicConfig c, int64_t max_data, int64_t max_stream_data) {
  return quicconfig_with_max_stream_data(quicconfig_with_max_data(c, max_data), max_stream_data);
}

/// Opt into a larger validated 1-RTT datagram size (clamped to 1200..1452 bytes).
[[nodiscard]] QuicConfig quic_config_with_max_datagram(QuicConfig c, int64_t n) {
  return quicconfig_with_max_streams(
    c,
    al_fx_sub(int64_t{0}, (cfg_max_streams(c) | al_shl(imax(int64_t{1200}, imin(int64_t{1452}, n)), int64_t{30})))
  );
}

/// True when space i has active send keys (1-RTT reads live SecretSlots from qconn-ku).
// local
[[nodiscard]] bool space_tx_ok(QConn c, int64_t i) {
  if (i == int64_t{2}) {
    return al_truthy(qtx::sku_live_p(c.ku));
  } else {
    return keys_ok((cspace(c, i)).tx);
  }
}

/// Fresh packet number space with the given keys.
// local
[[nodiscard]] QSpace new_space(QKeys tx, QKeys rx) {
  return make_qspace(
    int64_t{0},
    int64_t{-1},
    nullptr,
    int64_t{0},
    nullptr,
    int64_t{-1},
    sntip(),
    nullptr,
    int64_t{0},
    cktip(),
    int64_t{0},
    "",
    tx,
    rx
  );
}

/// Build connection state; RFC 9001 Initial keys (AES-128-GCM) come from the client's original DCID.
// local
[[nodiscard]] QConn new_conn(bool client, int64_t fd, std::string ip, int64_t port, std::string dcid, std::string scid, std::string odcid, QuicConfig cfg, std::string seed, int64_t now, std::optional<AlPid<QMsg>> endpoint, int64_t cipher_pref, bool no_mig, std::optional<AlPid<QMsg>> rd) {
  const auto secs = quic_initial_secrets(odcid);
  const auto ck = quic_derive_aes128_keys(al_head(secs));
  const auto sk = quic_derive_aes128_keys(al_tail(secs));
  const auto priv = seed_bytes(seed, "x25519");
  const auto ms = cfg_max_streams(cfg);
  const auto flow = make_qflow(
    int64_t{0},
    int64_t{0},
    cfg.max_data,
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
    ms,
    ms,
    int64_t{0},
    int64_t{0},
    int64_t{2},
    nullptr,
    no_mig,
    int64_t{1200}
  );
  const auto hs = make_qhs(
    priv,
    tls::x25519_base(priv),
    seed_bytes(seed, "random"),
    "",
    "",
    "",
    "",
    "",
    (client ? int64_t{0} : int64_t{10}),
    qc::cipher_aes_128_gcm(),
    cipher_pref
  );
  return make_qconn(
    client,
    fd,
    ip,
    port,
    dcid,
    scid,
    odcid,
    cfg,
    int64_t{0},
    al_if(client, [&]() { return new_space(ck, sk); }, [&]() { return new_space(sk, ck); }),
    new_space(no_keys(), no_keys()),
    new_space(no_keys(), no_keys()),
    AlMap{},
    nullptr,
    nullptr,
    flow,
    qcc::cubic_new_cong(),
    make_qcnt(int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}),
    hs,
    nullptr,
    nullptr,
    nullptr,
    endpoint,
    nullptr,
    now,
    int64_t{-1},
    "",
    int64_t{-1},
    int64_t{-1},
    nullptr,
    int64_t{0},
    "",
    "",
    int64_t{0},
    nullptr,
    int64_t{0},
    int64_t{0},
    nullptr,
    now,
    int64_t{0},
    int64_t{0},
    client,
    int64_t{0},
    qcc::empty_path(seed_bytes(seed, "path-secret")),
    qcc::cids_init(scid),
    rd,
    qtx::sku_empty(),
    int64_t{-1},
    qtx::make_qgso(true, nullptr, int64_t{0}, int64_t{0}),
    int64_t{-1}
  );
}

/// Space i of the connection (0 Initial, 1 Handshake, 2 application).
// local
[[nodiscard]] QSpace cspace(QConn c, int64_t i) {
  if (i == int64_t{0}) {
    return c.sp0;
  } else if (i == int64_t{1}) {
    return c.sp1;
  } else {
    return c.sp2;
  }
}

/// Replace space i.
// local
[[nodiscard]] QConn cset(QConn c, int64_t i, QSpace sp) {
  if (i == int64_t{0}) {
    return qconn_with_sp0(c, sp);
  } else if (i == int64_t{1}) {
    return qconn_with_sp1(c, sp);
  } else {
    return qconn_with_sp2(c, sp);
  }
}

/// Record the first fatal error; the connection step closes with this transport error code.
// local
[[nodiscard]] QConn fail(QConn c, int64_t code, std::string reason) {
  if (c.err_code >= int64_t{0}) {
    return c;
  } else {
    return qconn_with_err_reason(qconn_with_err_code(c, code), reason);
  }
}

/// True once the connection stopped processing packets.
// local
[[nodiscard]] bool conn_done(QConn c) {
  return ((c.err_code >= int64_t{0}) || (c.state >= int64_t{2}));
}

/// True when n more bytes may be sent: a server whose client address is not yet validated may send
/// at most three times the bytes it received (RFC 9000 Section 8.1).
// local
[[nodiscard]] bool amp_ok(QConn c, int64_t n) {
  return (al_truthy(c.validated) ||
    ((n >= int64_t{0}) &&
      (fx_sat_add(imax(int64_t{0}, c.tx_bytes), n) <= fx_sat_mul_pos(int64_t{3}, imax(int64_t{0}, c.rx_bytes)))));
}

/// Account n transmitted bytes against the anti-amplification budget (no-op once address is validated).
// local
[[nodiscard]] QConn add_tx(QConn c, int64_t n) {
  if (al_truthy(c.validated)) {
    return c;
  } else {
    return qconn_with_tx_bytes(c, fx_sat_add(imax(int64_t{0}, c.tx_bytes), imax(int64_t{0}, n)));
  }
}

/// Server handshake deadline: an unestablished server connection is dropped after 5 s (or the idle
/// timeout when shorter) so unauthenticated Initials cannot pin connection slots.
// local
[[nodiscard]] int64_t hs_timeout_ns(QConn c) {
  return al_fx_mul(imin(int64_t{5000}, imax(int64_t{0}, c.cfg.idle_ms)), int64_t{1000000});
}

/// Append a control frame to space i.
// local
[[nodiscard]] QConn queue_frame(QConn c, int64_t i, QFrame f) {
  const auto sp = cspace(c, i);
  return cset(c, i, qspace_with_pending(sp, al_append(sp.pending, al_list(f))));
}

/// Split handshake bytes into CRYPTO frames of at most 900 bytes.
// local
[[nodiscard]] std::vector<QFrame> crypto_frames(std::string data, int64_t off, int64_t pos, std::vector<QFrame> acc) {
  if (pos >= al_len(data)) {
    return al_reverse(acc);
  } else {
    const auto n = imin(int64_t{900}, al_fx_sub(al_len(data), pos));
    return crypto_frames(
      data,
      off,
      al_fx_add(pos, n),
      al_cons(FCrypto{al_fx_add(off, pos), al_sub(data, pos, al_fx_add(pos, n))}, acc)
    );
  }
}

/// Queue handshake bytes on the CRYPTO stream of space i.
// local
[[nodiscard]] QConn queue_crypto(QConn c, int64_t i, std::string data) {
  const auto sp = cspace(c, i);
  const auto fs = crypto_frames(data, sp.crypto_tx, int64_t{0}, {});
  return cset(
    c,
    i,
    qspace_with_crypto_tx(
      qspace_with_pending(sp, al_append(sp.pending, fs)),
      al_fx_add(sp.crypto_tx, al_len(data))
    )
  );
}

/// Install traffic keys for space i.
// local
[[nodiscard]] QConn install_keys(QConn c, int64_t i, QKeys tx, QKeys rx) {
  return cset(c, i, qspace_with_rx(qspace_with_tx(cspace(c, i), tx), rx));
}

/// Discard space i (RFC 9001 Section 4.9): drop keys, queued frames and in-flight accounting.
// local
[[nodiscard]] QConn discard_space(QConn c, int64_t i) {
  const auto sp = cspace(c, i);
  const auto sent = sp.sent;
  const auto cc = c.cc;
  const auto freed = sent_bytes(sn_all(sent, nullptr), int64_t{0});
  return qconn_with_cc(
    cset(
      c,
      i,
      qspace_with_ack_pending(
        qspace_with_pending(
          qspace_with_sent(qspace_with_rx(qspace_with_tx(sp, no_keys()), no_keys()), sntip()),
          nullptr
        ),
        nullptr
      )
    ),
    qcong_with_bif(cc, imax(int64_t{0}, al_fx_sub(qcong_bif(cc), freed)))
  );
}

/// Record pn in the received ranges (keeping the 32 most recent) and raise the replay floor past evicted ranges.
[[nodiscard]] std::pair<std::vector<std::pair<int64_t, int64_t>>, int64_t> quic_pn_window_add(std::vector<std::pair<int64_t, int64_t>> rs, int64_t floor, int64_t pn) {
  return pn_window_add(rs, floor, pn);
}

/// True when pn must be ignored: already received or below the replay floor (RFC 9000 Section 12.3).
[[nodiscard]] bool quic_pn_window_dup(std::vector<std::pair<int64_t, int64_t>> rs, int64_t floor, int64_t pn) {
  return al_truthy(pn_window_dup(rs, floor, pn));
}

/// Our RFC 9000 Section 18 transport parameters (the server also echoes original_destination_connection_id).
// local
[[nodiscard]] std::string encode_tp(QConn c) {
  const auto cfg = c.cfg;
  return encode_tp_raw(
    c.client,
    c.odcid,
    c.scid,
    cfg.idle_ms,
    cfg.max_data,
    cfg.max_stream_data,
    cfg_max_streams(cfg),
    qflow_local_no_mig(c.flow)
  );
}

/// Start the client handshake by queueing a standard RFC 8446 TLS 1.3 ClientHello in the Initial space.
// local
[[nodiscard]] QConn client_start(QConn c) {
  const auto hs = c.hs;
  const auto ch = qc::quic_build_ch(
    qhs_random(hs),
    qhs_priv(hs),
    c.cfg.alpn,
    encode_tp(c),
    qhs_cipher_pref(hs)
  );
  return queue_crypto(qconn_with_hs(c, qhs_with_transcript(hs, ch)), int64_t{0}, ch);
}

/// Queue NEW_CONNECTION_ID frames for newly minted local spare CIDs.
// local
[[nodiscard]] QConn queue_new_cids(QConn c, std::vector<std::pair<int64_t, std::pair<std::string, std::string>>> xs) {
  if (al_list_empty(xs)) {
    return c;
  } else {
    const auto e = al_head(xs);
    return queue_new_cids(
      queue_frame(
        c,
        int64_t{2},
        FNewConnId{al_head(e), int64_t{0}, al_head(al_tail(e)), al_tail(al_tail(e))}
      ),
      al_tail(xs)
    );
  }
}

/// Server: once client Finished passes, queue HANDSHAKE_DONE and spare NEW_CONNECTION_IDs.
// local
[[nodiscard]] QConn srv_finish_est(QConn c) {
  const auto c1 = queue_frame(c, int64_t{2}, FHandshakeDone{});
  const auto n = imin(int64_t{2}, imax(int64_t{0}, al_fx_sub(qflow_peer_acl(c1.flow), int64_t{1})));
  const auto r = qcc::cids_issue_local(c1.cids, qcc::qpath_secret(c1.path), n);
  return queue_new_cids(qconn_with_cids(c1, al_head(r)), al_tail(r));
}

/// Dispatch one complete handshake message via lib/acr_quic_tx.aln and apply its keys/crypto output.
// local
[[nodiscard]] QConn hs_msg(QConn c, int64_t i, int64_t mt, std::string body, std::string raw) {
  const auto cfg = c.cfg;
  const auto r = qtx::hs_step_msg(
    c.client,
    i,
    mt,
    c.hs,
    c.flow,
    cfg.alpn,
    cfg.seed,
    cfg.pub,
    c.dcid,
    c.odcid,
    encode_tp(c),
    body,
    raw
  );
  if (qtx::hsstepres_err(r) >= int64_t{0}) {
    return fail(c, qtx::hsstepres_err(r), qtx::hsstepres_reason(r));
  } else {
    const auto hs2 = qtx::hsstepres_hs(r);
    const auto cipher = qhs_cipher(hs2);
    const auto c1 = qconn_with_flow(qconn_with_hs(c, hs2), qtx::hsstepres_flow(r));
    const auto c2 = al_if((al_len(qtx::hsstepres_c0(r)) > int64_t{0}), [&]() { return queue_crypto(c1, int64_t{0}, qtx::hsstepres_c0(r)); }, [&]() { return c1; });
    const auto c3 = [&]() -> AlVal {
      if (al_len(qtx::hsstepres_hs_tx(r)) > int64_t{0}) {
        return install_keys(
          c2,
          int64_t{1},
          quic_derive_keys_for(cipher, qtx::hsstepres_hs_tx(r)),
          quic_derive_keys_for(cipher, qtx::hsstepres_hs_rx(r))
        );
      } else {
        return c2;
      }
    }();
    const auto c4 = al_if((al_len(qtx::hsstepres_c1(r)) > int64_t{0}), [&]() { return queue_crypto(c3, int64_t{1}, qtx::hsstepres_c1(r)); }, [&]() { return c3; });
    const auto c5 = [&]() -> AlVal {
      if (al_len(qtx::hsstepres_ap_tx(r)) > int64_t{0}) {
        [[maybe_unused]] const auto _old = qtx::sku_wipe_bang(c4.ku);
        return qconn_with_ku(
          c4,
          qtx::sku_init(cipher, qtx::hsstepres_ap_tx(r), qtx::hsstepres_ap_rx(r))
        );
      } else {
        return c4;
      }
    }();
    const auto c6 = al_if((al_truthy(qtx::hsstepres_est(r)) && (!al_truthy(c5.client))), [&]() { return srv_finish_est(c5); }, [&]() { return c5; });
    const auto c7 = al_if(al_truthy(qtx::hsstepres_est(r)), [&]() { return qconn_with_state(c6, int64_t{1}); }, [&]() { return c6; });
    if (qtx::hsstepres_discard(r) > int64_t{0}) {
      return qconn_with_discard(c7, (c7.discard | qtx::hsstepres_discard(r)));
    } else {
      return c7;
    }
  }
}

/// Parse and dispatch every complete handshake message buffered in space i.
// local
[[nodiscard]] QConn hs_drive(QConn c, int64_t i) {
  const auto sp = cspace(c, i);
  const auto buf = sp.crypto_buf;
  if ((al_len(buf) < int64_t{4}) || conn_done(c)) {
    return c;
  } else {
    const auto mlen = rd24(buf, int64_t{1});
    if (mlen > int64_t{16384}) {
      return fail(c, int64_t{306}, "handshake message too large");
    } else if (al_fx_add(int64_t{4}, mlen) > al_len(buf)) {
      return c;
    } else {
      const auto raw = al_sub(buf, int64_t{0}, al_fx_add(int64_t{4}, mlen));
      const auto c1 = cset(
        c,
        i,
        qspace_with_crypto_buf(sp, al_sub(buf, al_fx_add(int64_t{4}, mlen), al_len(buf)))
      );
      return hs_drive(hs_msg(c1, i, al_at_c<0>(raw), al_sub(raw, int64_t{4}, al_len(raw)), raw), i);
    }
  }
}

/// Reassemble CRYPTO data in space i and run the handshake on any newly contiguous bytes.
// local
[[nodiscard]] QConn on_crypto(QConn c, int64_t i, int64_t off, std::string d) {
  const auto sp = cspace(c, i);
  const auto rxo = sp.crypto_rx_off;
  if (off < int64_t{0}) {
    return fail(c, int64_t{7}, "negative CRYPTO offset");
  } else if (off > al_fx_sub(al_fx_add(rxo, int64_t{65536}), al_len(d))) {
    return fail(c, int64_t{13}, "CRYPTO buffer exceeded");
  } else if (off <= al_fx_sub(rxo, al_len(d))) {
    return c;
  } else {
    const auto ins = reasm_insert(sp.crypto_rx, rxo, off, d, crypto_chunk_cap());
    if (!al_truthy(rxins_ok(ins))) {
      return fail(c, int64_t{13}, "too many CRYPTO fragments");
    } else {
      const auto sp2 = qspace_with_crypto_buf(
        qspace_with_crypto_rx_off(qspace_with_crypto_rx(sp, rxins_chunks(ins)), rxins_off(ins)),
        al_bytes_concat(al_cons(sp.crypto_buf, rxins_data(ins)))
      );
      return hs_drive(cset(c, i, sp2), i);
    }
  }
}

/// Keep only frames worth retransmitting (ACK, PADDING, CLOSE and PATH_RESPONSE are regenerated).
// local
[[nodiscard]] std::vector<QFrame> retx_frames(std::vector<QFrame> fs, std::vector<QFrame> acc) {
  if (al_list_empty(fs)) {
    return al_reverse(acc);
  } else {
    return retx_frames(
      al_tail(fs),
      [&]() -> AlVal {
        const auto xar_m = al_head(fs);
        if (const auto* xar_v = al_get_if<FAck>(xar_m)) {
          (void)xar_v;
          return acc;
        }
        if (const auto* xar_v = al_get_if<FPadding>(xar_m)) {
          (void)xar_v;
          return acc;
        }
        if (const auto* xar_v = al_get_if<FConnClose>(xar_m)) {
          (void)xar_v;
          return acc;
        }
        if (const auto* xar_v = al_get_if<FPathResponse>(xar_m)) {
          (void)xar_v;
          return acc;
        }
        const auto f = xar_m;
        return al_cons(f, acc);
      }()
    );
  }
}

/// Drop retransmissions of STREAM data for streams that were reset or garbage collected after FIN.
// local
[[nodiscard]] std::vector<QFrame> live_frames(QConn c, std::vector<QFrame> fs, std::vector<QFrame> acc) {
  if (al_list_empty(fs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fs);
    const auto dead = [&]() -> AlVal {
      const auto xar_m = f;
      if (const auto* xar_v = al_get_if<FStream>(xar_m)) {
        const auto sid = xar_v->sid;
        return al_and(
          al_has(c.streams, sid),
          [&]() -> AlVal {
            return qstream_tx_reset(al_get(c.streams, sid));
          }
        );
      }
      return nullptr;
    }();
    return live_frames(
      c,
      al_tail(fs),
      al_if(al_truthy(dead), [&]() { return acc; }, [&]() { return al_cons(f, acc); })
    );
  }
}

/// Requeue the retransmittable frames of a lost packet ahead of other queued frames in space i.
// local
[[nodiscard]] QConn requeue(QConn c, int64_t i, Qsent<QFrame> p) {
  const auto fs = live_frames(c, retx_frames(qsent_frames(p), {}), {});
  const auto sp = cspace(c, i);
  const auto cnt = c.cnt;
  return qconn_with_cnt(
    cset(c, i, qspace_with_pending(sp, al_append(fs, sp.pending))),
    qcnt_with_retx(cnt, al_fx_add(qcnt_retx(cnt), al_len(fs)))
  );
}

/// Declare packets lost: release in-flight bytes, requeue their frames and react once to congestion.
// local
[[nodiscard]] QConn declare_lost(QConn c, int64_t i, std::vector<Qsent<QFrame>> ps, int64_t latest, int64_t now) {
  if (al_list_empty(ps)) {
    return qconn_with_cc(c, qcc::cubic_on_loss(c.cc, latest, now));
  } else {
    const auto sp = cspace(c, i);
    const auto p = al_head(ps);
    const auto c1 = cset(c, i, qspace_with_sent(sp, sn_del(sp.sent, qsent_pn(p))));
    const auto cc = c1.cc;
    const auto cnt = c1.cnt;
    const auto c2 = qconn_with_cnt(
      qconn_with_cc(
        c1,
        qcong_with_bif(cc, imax(int64_t{0}, al_fx_sub(qcong_bif(cc), qsent_size(p))))
      ),
      qcnt_with_lost(cnt, al_fx_add(qcnt_lost(cnt), int64_t{1}))
    );
    return declare_lost(requeue(c2, i, p), i, al_tail(ps), imax(latest, qsent_time(p)), now);
  }
}

/// In-flight packets of space i numbered below its largest acknowledged packet, descending.
// local
[[nodiscard]] std::vector<AlVal> below_largest_acked(QSpace sp) {
  const std::vector<AlVal> result = sn_range_desc(sp.sent, int64_t{-1}, al_fx_sub(sp.largest_acked, int64_t{1}), nullptr);
  al_assert(al_truthy(qsent(qframe)), "ensures");
  return result;
}

/// Run packet- and time-threshold loss detection on space i.
// local
[[nodiscard]] QConn detect_loss(QConn c, int64_t i, int64_t now) {
  const auto sp = cspace(c, i);
  const auto la = sp.largest_acked;
  if (la < int64_t{0}) {
    return c;
  } else {
    const auto lost = lost_packets(below_largest_acked(sp), la, al_fx_sub(now, loss_delay(c.cc)), nullptr);
    if (al_is_null(lost)) {
      return c;
    } else {
      return declare_lost(c, i, lost, int64_t{0}, now);
    }
  }
}

/// Handle an ACK frame for space i: release acked packets in one pass, sample RTT, then detect losses.
// local
[[nodiscard]] QConn on_ack(QConn c, int64_t i, std::vector<std::pair<int64_t, int64_t>> rs, int64_t now) {
  if (al_list_empty(rs)) {
    return fail(c, int64_t{7}, "empty ACK ranges");
  } else {
    const auto sp = cspace(c, i);
    const auto largest = al_head(al_head(rs));
    if (largest >= sp.next_pn) {
      return fail(c, int64_t{10}, "ACK of unsent packet");
    } else {
      const auto sent = sp.sent;
      const auto acked = acked_packets(sent, rs);
      if (al_is_null(acked)) {
        return c;
      } else {
        const auto af = qtx::ack_fold(sent, c.cc, acked, rs, now);
        const auto lp = sn_get(sent, largest);
        const auto cc1 = al_if(al_is_null(lp), [&]() { return al_tail(af); }, [&]() { return qcc::cubic_rtt_update(al_tail(af), al_fx_sub(now, qsent_time(lp))); });
        const auto sp2 = qspace_with_largest_acked(
          qspace_with_sent(sp, al_head(af)),
          imax(largest, sp.largest_acked)
        );
        const auto c1 = qconn_with_cc(cset(c, i, sp2), qcong_with_pto_count(cc1, int64_t{0}));
        return detect_loss(c1, i, now);
      }
    }
  }
}

/// Earliest time-threshold loss deadline for space i, or -1.
// local
[[nodiscard]] int64_t loss_deadline(QConn c, int64_t i) {
  return loss_deadline_loop(below_largest_acked(cspace(c, i)), loss_delay(c.cc), int64_t{-1});
}

/// PTO deadline for space i (backoff 2^pto-count), or -1 when nothing is in flight.
// local
[[nodiscard]] int64_t pto_deadline(QConn c, int64_t i) {
  const auto sp = cspace(c, i);
  return qtx::pto_deadline_val(sn_tmax(sp.sent), space_tx_ok(c, i), c.cc, i);
}

/// Earliest PTO deadline across spaces.
// local
[[nodiscard]] int64_t pto_any(QConn c) {
  return dl_min(
    pto_deadline(c, int64_t{0}),
    dl_min(pto_deadline(c, int64_t{1}), pto_deadline(c, int64_t{2}))
  );
}

/// Requeue the oldest in-flight packet of space i as a probe (counted as lost, without a cwnd cut).
// local
[[nodiscard]] QConn probe_space(QConn c, int64_t i) {
  const auto sp = cspace(c, i);
  const auto p = sn_min(sp.sent);
  if (al_is_null(p) || (!(space_tx_ok(c, i)))) {
    return c;
  } else {
    const auto c1 = cset(c, i, qspace_with_sent(sp, sn_drop_min(sp.sent)));
    const auto cc = c1.cc;
    return requeue(
      qconn_with_cc(
        c1,
        qcong_with_bif(cc, imax(int64_t{0}, al_fx_sub(qcong_bif(cc), qsent_size(p))))
      ),
      i,
      p
    );
  }
}

/// PTO expiry: back off and send up to two probe packets that bypass the congestion window.
// local
[[nodiscard]] QConn on_pto(QConn c) {
  const auto c1 = probe_space(probe_space(probe_space(c, int64_t{0}), int64_t{1}), int64_t{2});
  const auto cc = c1.cc;
  return qconn_with_cc(
    c1,
    qcong_with_probes(
      qcong_with_pto_count(cc, al_fx_add(qcong_pto_count(cc), int64_t{1})),
      int64_t{2}
    )
  );
}

/// True when sid was initiated by this endpoint.
// local
[[nodiscard]] bool local_sid(QConn c, int64_t sid) {
  return ((sid & int64_t{1}) == (al_truthy(c.client) ? int64_t{0} : int64_t{1}));
}

/// Replace stream sid.
// local
[[nodiscard]] QConn put_stream(QConn c, Qstream st) {
  return qconn_with_streams(c, al_put(c.streams, qstream_id(st), st));
}

/// Append sid to the round-robin send queue unless already present.
// local
[[nodiscard]] QConn enqueue_send(QConn c, int64_t sid) {
  if (al_truthy(al_member(sid, c.sendq))) {
    return c;
  } else {
    return qconn_with_sendq(c, al_append(c.sendq, al_list(sid)));
  }
}

/// Re-enqueue every stream with pending data (after a MAX_DATA credit increase).
// local
[[nodiscard]] QConn enqueue_all(QConn c, std::vector<int64_t> ks) {
  if (al_list_empty(ks)) {
    return c;
  } else {
    return enqueue_all(
      al_if(al_truthy(stream_sendable(al_get(c.streams, al_head(ks)))), [&]() { return enqueue_send(c, al_head(ks)); }, [&]() { return c; }),
      al_tail(ks)
    );
  }
}

/// Validate a receive- or send-side stream frame and apply any implicitly opened peer streams.
// local
[[nodiscard]] QConn check_part_frame(QConn c, bool send_side, int64_t sid, std::string what) {
  const auto r = qtx::stream_part_check(
    c.client,
    send_side,
    sid,
    what,
    c.cfg.max_stream_data,
    c.streams,
    c.new_streams,
    c.flow
  );
  if (qtx::streampartres_err(r) >= int64_t{0}) {
    return fail(c, qtx::streampartres_err(r), qtx::streampartres_msg(r));
  } else if (al_eq(qtx::streampartres_streams(r), c.streams) &&
    al_eq(qtx::streampartres_flow(r), c.flow)) {
    return c;
  } else {
    return qconn_with_flow(
      qconn_with_new_streams(
        qconn_with_streams(c, qtx::streampartres_streams(r)),
        qtx::streampartres_new(r)
      ),
      qtx::streampartres_flow(r)
    );
  }
}

/// Garbage collect a stream once both directions are finished; peer streams return MAX_STREAMS credit.
// local
[[nodiscard]] QConn maybe_gc(QConn c, int64_t sid) {
  if (!(al_has(c.streams, sid))) {
    return c;
  } else {
    const auto local = local_sid(c, sid);
    const auto uni = uni_sid(sid);
    if (!(al_truthy(qtx::stream_gc_ready(al_get(c.streams, sid), local, uni)))) {
      return c;
    } else {
      const auto c1 = qconn_with_new_streams(
        qconn_with_streams(c, al_del(c.streams, sid)),
        drop_sid(c.new_streams, sid, nullptr)
      );
      if (al_truthy(local)) {
        return c1;
      } else {
        return credit_streams(c1, al_truthy(uni));
      }
    }
  }
}

/// Count a closed peer stream and raise MAX_STREAMS when half the window has been used.
// local
[[nodiscard]] QConn credit_streams(QConn c, bool uni) {
  const auto r = flow_credit_streams(c.flow, cfg_max_streams(c.cfg), uni);
  const auto c1 = qconn_with_flow(c, al_head(r));
  if (al_tail(r) > int64_t{0}) {
    return queue_frame(c1, int64_t{2}, FMaxStreams{(!uni), al_tail(r)});
  } else {
    return c1;
  }
}

/// Accept STREAM data for an existing stream with flow control and final size checks.
// local
[[nodiscard]] QConn stream_rx(QConn c, int64_t sid, int64_t off, std::string d, bool fin) {
  const auto r = stream_rx_step(al_get(c.streams, sid), c.flow, off, d, fin);
  if (streamrxres_err(r) >= int64_t{0}) {
    return fail(c, streamrxres_err(r), streamrxres_msg(r));
  } else {
    return qconn_with_flow(put_stream(c, streamrxres_st(r)), streamrxres_fl(r));
  }
}

/// RESET_STREAM from the peer: validate final size and flow limits (RFC 9000 Sections 4.5, 19.4),
/// drop buffered data, return credit and collect the stream once both directions are done.
// local
[[nodiscard]] QConn on_reset(QConn c, int64_t sid, int64_t code, int64_t final_) {
  const auto c1 = check_part_frame(c, false, sid, "RESET_STREAM");
  if (conn_done(c1) || (!(al_has(c1.streams, sid)))) {
    return c1;
  } else {
    const auto r = stream_reset_step(al_get(c1.streams, sid), c1.flow, code, final_);
    if (streamresetres_err(r) >= int64_t{0}) {
      return fail(c1, streamresetres_err(r), streamresetres_msg(r));
    } else if (streamresetres_credit(r) < int64_t{0}) {
      return c1;
    } else {
      const auto st2 = streamresetres_st(r);
      const auto c2 = qconn_with_flow(put_stream(c1, st2), streamresetres_fl(r));
      return maybe_gc(consume_credit(c2, st2, streamresetres_credit(r)), sid);
    }
  }
}

/// Abandon sending on a stream with RESET_STREAM carrying the bytes already sent as final size.
// local
[[nodiscard]] QConn reset_local(QConn c, int64_t sid, int64_t code) {
  if (!(al_has(c.streams, sid))) {
    return c;
  } else {
    const auto st = al_get(c.streams, sid);
    if (al_truthy(qstream_tx_reset(st)) || (al_truthy(uni_sid(sid)) && (!(local_sid(c, sid))))) {
      return c;
    } else {
      return maybe_gc(
        queue_frame(
          put_stream(c, qtx::stream_reset_tx(st)),
          int64_t{2},
          FResetStream{sid, code, qstream_tx_off(st)}
        ),
        sid
      );
    }
  }
}

/// Abandon sid (RFC 9000 Section 3.5): STOP_SENDING once (rx-reset -2 marks it), RESET_STREAM only while bytes or FIN are unsent.
// local
[[nodiscard]] QConn abort_stream(QConn c, int64_t sid, int64_t code) {
  if ((!(c.state == int64_t{1})) || (!(al_has(c.streams, sid)))) {
    return c;
  } else {
    const auto st = al_get(c.streams, sid);
    const auto c1 = [&]() -> AlVal {
      if ((qstream_rx_fin(st) >= int64_t{0}) ||
        (!(qstream_rx_reset(st) == int64_t{-1})) ||
        (al_truthy(uni_sid(sid)) && local_sid(c, sid))) {
        return c;
      } else {
        return queue_frame(
          put_stream(c, qstream_with_rx_reset(st, int64_t{-2})),
          int64_t{2},
          FStopSending{sid, code}
        );
      }
    }();
    if (al_truthy(stream_tx_done(st))) {
      return c1;
    } else {
      return reset_local(c1, sid, code);
    }
  }
}

/// Apply a MAX_STREAM_DATA credit and wake the stream's sender.
// local
[[nodiscard]] QConn on_max_stream_data(QConn c, int64_t sid, int64_t n) {
  if (!(al_has(c.streams, sid))) {
    return c;
  } else {
    const auto st = al_get(c.streams, sid);
    if (n <= qstream_tx_max(st)) {
      return c;
    } else {
      const auto c1 = put_stream(c, qstream_with_tx_max(st, n));
      if (al_truthy(stream_sendable(st))) {
        return enqueue_send(c1, sid);
      } else {
        return c1;
      }
    }
  }
}

/// Answer a PATH_CHALLENGE by prepending its PATH_RESPONSE (O(1), sent first) while fewer than
/// max-path-resps responses are queued.
// local
[[nodiscard]] QConn on_path_challenge(QConn c, std::string d) {
  if (c.path_resps >= max_path_resps()) {
    return c;
  } else {
    const auto sp = cspace(c, int64_t{2});
    return qconn_with_path_resps(
      cset(c, int64_t{2}, qspace_with_pending(sp, al_cons(FPathResponse{d}, sp.pending))),
      al_fx_add(c.path_resps, int64_t{1})
    );
  }
}

/// Number of PATH_RESPONSE frames among fs.
// local
[[nodiscard]] int64_t count_path_resps(std::vector<QFrame> fs, int64_t acc) {
  if (al_list_empty(fs)) {
    return acc;
  } else {
    return count_path_resps(
      al_tail(fs),
      [&]() -> AlVal {
        const auto xar_m = al_head(fs);
        if (const auto* xar_v = al_get_if<FPathResponse>(xar_m)) {
          (void)xar_v;
          return al_fx_add(acc, int64_t{1});
        }
        return acc;
      }()
    );
  }
}

/// Count queued RETIRE_CONNECTION_ID frames in pending space 2.
// local
[[nodiscard]] int64_t count_retires(std::vector<QFrame> fs, int64_t acc) {
  if (al_list_empty(fs)) {
    return acc;
  } else {
    return count_retires(
      al_tail(fs),
      [&]() -> AlVal {
        const auto xar_m = al_head(fs);
        if (const auto* xar_v = al_get_if<FRetireConnId>(xar_m)) {
          (void)xar_v;
          return al_fx_add(acc, int64_t{1});
        }
        return acc;
      }()
    );
  }
}

/// Queue RETIRE_CONNECTION_ID frames for sequence numbers retired by retire_prior_to.
// local
[[nodiscard]] QConn queue_retires(QConn c, std::vector<int64_t> seqs) {
  if (al_list_empty(seqs)) {
    return c;
  } else {
    return queue_retires(queue_frame(c, int64_t{2}, FRetireConnId{al_head(seqs)}), al_tail(seqs));
  }
}

/// Validate and apply a peer NEW_CONNECTION_ID frame (RFC 9000 Section 19.15), capping queued retires at 8.
// local
[[nodiscard]] QConn on_new_conn_id(QConn c, int64_t seq, int64_t ret, std::string cid, std::string tok) {
  if ((seq < int64_t{1}) ||
    (ret < int64_t{0}) ||
    (ret > seq) ||
    (al_len(cid) < int64_t{1}) ||
    (al_len(cid) > int64_t{20}) ||
    (!(al_len(tok) == int64_t{16}))) {
    return fail(c, int64_t{7}, "invalid NEW_CONNECTION_ID");
  } else {
    const auto r = qcc::cids_on_peer_new(c.cids, c.dcid, seq, ret, cid, tok);
    const auto rseqs = al_tail(al_tail(r));
    const auto c1 = qconn_with_dcid(qconn_with_cids(c, al_head(r)), al_head(al_tail(r)));
    if (al_fx_add(count_retires(c1.sp2.pending, int64_t{0}), al_len(rseqs)) > int64_t{8}) {
      return fail(c1, int64_t{9}, "CONNECTION_ID_LIMIT_ERROR");
    } else {
      return queue_retires(c1, rseqs);
    }
  }
}

/// Process an application-space-only frame.
// local
[[nodiscard]] QConn on_app_frame(QConn c, QFrame f) {
  const auto xar_m = f;
  if (const auto* xar_v = std::get_if<FStream>(&xar_m)) {
    const auto sid = xar_v->sid;
    const auto off = xar_v->off;
    const auto d = xar_v->data;
    const auto fin = xar_v->fin;
    const auto c1 = check_part_frame(c, false, sid, "STREAM");
    if (conn_done(c1) || (!(al_has(c1.streams, sid)))) {
      return c1;
    } else {
      return stream_rx(c1, sid, off, d, al_truthy(fin));
    }
  }
  if (const auto* xar_v = std::get_if<FResetStream>(&xar_m)) {
    const auto sid = xar_v->sid;
    const auto code = xar_v->code;
    const auto final_ = xar_v->final_;
    return on_reset(c, sid, code, final_);
  }
  if (const auto* xar_v = std::get_if<FStopSending>(&xar_m)) {
    const auto sid = xar_v->sid;
    const auto code = xar_v->code;
    const auto c1 = check_part_frame(c, true, sid, "STOP_SENDING");
    if (conn_done(c1)) {
      return c1;
    } else {
      return reset_local(c1, sid, code);
    }
  }
  if (const auto* xar_v = std::get_if<FMaxData>(&xar_m)) {
    const auto n = xar_v->limit;
    const auto fl = c.flow;
    if (n <= qflow_peer_max_data(fl)) {
      return c;
    } else {
      return enqueue_all(qconn_with_flow(c, qflow_with_peer_max_data(fl, n)), al_map_keys(c.streams));
    }
  }
  if (const auto* xar_v = std::get_if<FMaxStreamData>(&xar_m)) {
    const auto sid = xar_v->sid;
    const auto n = xar_v->limit;
    const auto c1 = check_part_frame(c, true, sid, "MAX_STREAM_DATA");
    if (conn_done(c1)) {
      return c1;
    } else {
      return on_max_stream_data(c1, sid, n);
    }
  }
  if (const auto* xar_v = std::get_if<FMaxStreams>(&xar_m)) {
    const auto bidi = xar_v->bidi;
    const auto n = xar_v->limit;
    const auto fl = c.flow;
    const auto lim = imin(n, max_stream_count());
    return qconn_with_flow(
      c,
      al_if(al_truthy(bidi), [&]() { return qflow_with_peer_max_bidi(fl, imax(lim, qflow_peer_max_bidi(fl))); }, [&]() { return qflow_with_peer_max_uni(fl, imax(lim, qflow_peer_max_uni(fl))); })
    );
  }
  if (const auto* xar_v = std::get_if<FBlocked>(&xar_m)) {
    const auto kind = xar_v->kind;
    const auto sid = xar_v->sid;
    if (kind == int64_t{21}) {
      return check_part_frame(c, false, sid, "STREAM_DATA_BLOCKED");
    } else {
      return c;
    }
  }
  if (const auto* xar_v = std::get_if<FNewConnId>(&xar_m)) {
    const auto seq = xar_v->seq;
    const auto ret = xar_v->retire;
    const auto cid = xar_v->cid;
    const auto tok = xar_v->token;
    return on_new_conn_id(c, seq, ret, cid, tok);
  }
  if (const auto* xar_v = std::get_if<FRetireConnId>(&xar_m)) {
    const auto seq = xar_v->seq;
    const auto r = qcc::cids_retire_local(c.cids, seq);
    if (!(al_tail(r) == int64_t{0})) {
      return fail(c, int64_t{10}, "invalid RETIRE_CONNECTION_ID");
    } else {
      return qconn_with_cids(c, al_head(r));
    }
  }
  if (const auto* xar_v = std::get_if<FPathChallenge>(&xar_m)) {
    const auto d = xar_v->data;
    return on_path_challenge(c, d);
  }
  if (const auto* xar_v = std::get_if<FPathResponse>(&xar_m)) {
    const auto d = xar_v->data;
    const auto ch = qcc::qpath_challenge(c.path);
    if ((al_len(ch) > int64_t{0}) && al_truthy(ct_eq(d, ch))) {
      return qconn_with_path(c, qcc::path_clear(c.path));
    } else {
      return c;
    }
  }
  if (const auto* xar_v = std::get_if<FNewToken>(&xar_m)) {
    (void)xar_v;
    if (al_truthy(c.client)) {
      return c;
    } else {
      return fail(c, int64_t{10}, "NEW_TOKEN from client");
    }
  }
  if (const auto* xar_v = std::get_if<FHandshakeDone>(&xar_m)) {
    (void)xar_v;
    if (al_truthy(c.client)) {
      return qconn_with_discard(c, (c.discard | int64_t{2}));
    } else {
      return fail(c, int64_t{10}, "HANDSHAKE_DONE from client");
    }
  }
  return c;
}

/// Process one frame from space i.
// local
[[nodiscard]] QConn on_frame(QConn c, int64_t i, QFrame f, int64_t now) {
  const auto xar_m = f;
  if (const auto* xar_v = std::get_if<FPadding>(&xar_m)) {
    (void)xar_v;
    return c;
  }
  if (const auto* xar_v = std::get_if<FPing>(&xar_m)) {
    (void)xar_v;
    return c;
  }
  if (const auto* xar_v = std::get_if<FAck>(&xar_m)) {
    const auto rs = xar_v->ranges;
    return on_ack(c, i, rs, now);
  }
  if (const auto* xar_v = std::get_if<FCrypto>(&xar_m)) {
    const auto off = xar_v->off;
    const auto d = xar_v->data;
    return on_crypto(c, i, off, d);
  }
  if (const auto* xar_v = std::get_if<FConnClose>(&xar_m)) {
    const auto app = xar_v->app;
    const auto code = xar_v->code;
    if (al_truthy(app) && (i < int64_t{2})) {
      return fail(c, int64_t{10}, "application CONNECTION_CLOSE in handshake space");
    } else {
      return qconn_with_peer_code(qconn_with_state(c, int64_t{3}), code);
    }
  }
  if (i < int64_t{2}) {
    return fail(c, int64_t{10}, "frame not permitted in handshake space");
  } else {
    return on_app_frame(c, f);
  }
}

/// Process frames in order until an error or close.
// local
[[nodiscard]] QConn frames_loop(QConn c, int64_t i, std::vector<QFrame> fs, int64_t now) {
  if (al_list_empty(fs) || conn_done(c)) {
    return c;
  } else {
    return frames_loop(on_frame(c, i, al_head(fs), now), i, al_tail(fs), now);
  }
}

/// Record an authenticated packet and process its frames; a server treats an authenticated Handshake
/// packet as client address validation (RFC 9000 Section 8.1). Set reserved bits are PROTOCOL_VIOLATION
/// and a duplicate is only re-acknowledged when it is ack-eliciting and not below the replay floor.
// local
[[nodiscard]] QConn accept_packet(QConn c, int64_t i, QHdr h, QPacket up, int64_t now) {
  const auto sp = cspace(c, i);
  const auto pn = up.pn;
  const auto fs = quic_decode_frames(up.payload);
  if (al_truthy(reserved_set(h.long_, up.first))) {
    return fail(c, int64_t{10}, "reserved header bits set");
  } else if (quic_pn_window_dup(sp.rx_ranges, sp.rx_floor, pn)) {
    if ((pn >= sp.rx_floor) && (!al_list_empty(fs)) && frames_eliciting((*fs))) {
      return cset(c, i, qspace_with_ack_pending(sp, true));
    } else {
      return c;
    }
  } else if (al_list_empty(fs)) {
    return fail(c, int64_t{7}, "frame encoding error");
  } else {
    const auto win = quic_pn_window_add(sp.rx_ranges, sp.rx_floor, pn);
    const auto sp2 = qspace_with_ack_pending(
      qspace_with_largest_rx(
        qspace_with_rx_floor(qspace_with_rx_ranges(sp, al_head(win)), al_tail(win)),
        imax(pn, sp.largest_rx)
      ),
      al_or(sp.ack_pending, [&]() -> AlVal { return frames_eliciting((*fs)); })
    );
    const auto c1 = cset(c, i, sp2);
    const auto c2 = al_if((al_truthy(c1.client) && (i < int64_t{2}) && al_equal(c1.dcid, c1.odcid)), [&]() { return qconn_with_dcid(c1, h.scid); }, [&]() { return c1; });
    const auto cnt = c2.cnt;
    const auto c3 = qconn_with_last_rx(
      qconn_with_cnt(c2, qcnt_with_recv(cnt, al_fx_add(qcnt_recv(cnt), int64_t{1}))),
      now
    );
    const auto c3v = al_if((i == int64_t{1}), [&]() { return qconn_with_validated(c3, true); }, [&]() { return c3; });
    const auto c4 = frames_loop(c3v, i, (*fs), now);
    if ((!al_truthy(c4.client)) && (i == int64_t{1}) && keys_ok(c4.sp0.tx)) {
      return discard_space(c4, int64_t{0});
    } else {
      return c4;
    }
  }
}

/// Rotate local 1-RTT write SecretSlots to the next key phase, preserving the header protection key.
// local
[[nodiscard]] QConn rotate_tx_keys(QConn c) {
  return qconn_with_ku(c, qtx::sku_rotate_tx_bang(c.ku, c.sp2.next_pn));
}

/// Clear and wipe expired previous-phase 1-RTT receive SecretSlot once the 3-PTO window elapses (RFC 9001 Section 6.5).
// local
[[nodiscard]] QConn expire_prev_ku(QConn c, int64_t now) {
  const auto exp_ = c.ku_prev_exp;
  if ((exp_ >= int64_t{0}) && (now >= exp_)) {
    return qconn_with_ku_prev_exp(qconn_with_ku(c, qtx::sku_clear_prev_bang(c.ku)), int64_t{-1});
  } else {
    return c;
  }
}

/// Commit a verified 1-RTT SecretSlot Key Update result (status 1 or 2) after state, reserved-bit and dup-PN checks.
// local
[[nodiscard]] QConn commit_1rtt_ku(QConn c, qtx::Skuopenres res, int64_t st, qtx::Qslotku ku2, int64_t now) {
  if (st == int64_t{1}) {
    if (qtx::qslotku_first_rx_pn(ku2) == qtx::qslotku_first_rx_pn(c.ku)) {
      return c;
    } else {
      return qconn_with_ku(c, ku2);
    }
  } else {
    const auto exp_ = fx_sat_add(
      now,
      fx_sat_mul_pos(
        int64_t{3},
        imax(int64_t{0}, qtx::pto_deadline_val(int64_t{0}, true, c.cc, int64_t{2}))
      )
    );
    return qconn_with_ku_prev_exp(
      qconn_with_ku(
        c,
        qtx::sku_commit_rx_bang(
          ku2,
          qtx::skuopenres_pn(res),
          qtx::skuopenres_rotate_tx(res),
          c.sp2.next_pn
        )
      ),
      exp_
    );
  }
}

/// Count a 1-RTT authentication failure; reaching the integrity limit is AEAD_LIMIT_REACHED (RFC 9001 Section 6.6).
// local
[[nodiscard]] QConn open_failed(QConn c, qtx::Qslotku ku2) {
  const auto c1 = qconn_with_ku(c, ku2);
  if (qtx::qslotku_rx_fails(ku2) >= qtx::qslotku_integ_limit(ku2)) {
    return fail(c1, int64_t{15}, "AEAD_LIMIT_REACHED");
  } else {
    return c1;
  }
}

/// Unprotect a 1-RTT packet with SecretSlot RFC 9001 Section 6 Key Update, Section 6.4/6.5 bounded prev-phase keys,
/// and Section 6.6 AEAD integrity limit enforcement (AEAD_LIMIT_REACHED = 0x0f).
// local
[[nodiscard]] QConn on_1rtt_packet(QConn c0, std::string pkt, QHdr h, int64_t now) {
  const auto c = expire_prev_ku(c0, now);
  const auto sp = c.sp2;
  const auto res = qtx::sku_unprotect_1rtt(c.ku, pkt, h.pnoff, h.end, sp.largest_rx);
  const auto st = qtx::skuopenres_status(res);
  const auto ku2 = qtx::skuopenres_ku(res);
  if (st == int64_t{0}) {
    return open_failed(c, ku2);
  } else if ((st == int64_t{2}) && (!(c.state == int64_t{1}))) {
    return fail(c, int64_t{14}, "KEY_UPDATE_ERROR");
  } else if ((st == int64_t{2}) && al_truthy(reserved_set(nullptr, qtx::skuopenres_b0(res)))) {
    return fail(c, int64_t{10}, "reserved header bits set");
  } else if ((st == int64_t{2}) &&
    quic_pn_window_dup(sp.rx_ranges, sp.rx_floor, qtx::skuopenres_pn(res))) {
    return c;
  } else {
    return accept_packet(
      commit_1rtt_ku(c, res, st, ku2, now),
      int64_t{2},
      h,
      make_qpacket(
        qtx::skuopenres_pn(res),
        qtx::skuopenres_payload(res),
        qtx::skuopenres_b0(res)
      ),
      now
    );
  }
}

/// Total bytes currently held in pre-authentication early 1-RTT packet buffer.
// local
[[nodiscard]] int64_t list_byte_sum(std::vector<std::string> xs, int64_t acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return list_byte_sum(al_tail(xs), al_fx_add(acc, al_len(al_head(xs))));
  }
}

/// Decrypt and process one packet (pkt starts at the packet; h parsed from it); a client drops server
/// Initials with a non-empty token (RFC 9000 Section 17.2.2).
// local
[[nodiscard]] QConn on_packet(QConn c, std::string pkt, QHdr h, int64_t now) {
  const auto i = [&]() -> AlVal {
    if (!al_truthy(h.long_)) {
      return int64_t{2};
    } else if (h.ptype == int64_t{0}) {
      return int64_t{0};
    } else if (h.ptype == int64_t{2}) {
      return int64_t{1};
    } else {
      return int64_t{-1};
    }
  }();
  const auto dcid = h.dcid;
  const auto dcid_ok = al_or(
    qcc::cids_has_local(c.cids, dcid),
    [&]() -> AlVal {
      return ((!al_truthy(c.client)) && (i < int64_t{2}) && al_equal(dcid, c.odcid));
    }
  );
  if ((i < int64_t{0}) ||
    (!al_truthy(dcid_ok)) ||
    (al_truthy(c.client) && (i == int64_t{0}) && (al_len(h.token) > int64_t{0}))) {
    return c;
  } else {
    const auto sp = cspace(c, i);
    if ((i == int64_t{2}) && (!al_truthy(c.client)) && (c.state == int64_t{0})) {
      if ((al_len(c.early) < int64_t{16}) &&
        (al_len(pkt) <= int64_t{1500}) &&
        (al_fx_add(list_byte_sum(c.early, int64_t{0}), al_len(pkt)) <= int64_t{16384})) {
        return qconn_with_early(c, al_append(c.early, al_list(pkt)));
      } else {
        return c;
      }
    } else if ((i == int64_t{2}) && al_truthy(qtx::sku_live_p(c.ku))) {
      return on_1rtt_packet(c, pkt, h, now);
    } else if (keys_ok(sp.rx)) {
      const auto up = unprotect_any(qhs_cipher(c.hs), pkt, h, sp.rx, sp.largest_rx);
      if (al_is_null(up)) {
        return c;
      } else {
        return accept_packet(c, i, h, (*up), now);
      }
    } else {
      return c;
    }
  }
}

/// Server: 1-RTT packets that arrived before the handshake completed.
// local
[[nodiscard]] QConn replay_early(QConn c, std::vector<std::string> xs, int64_t now) {
  if (al_list_empty(xs) || conn_done(c)) {
    return c;
  } else {
    const auto h = quic_parse_header(al_head(xs), int64_t{8});
    return replay_early(
      al_if(al_is_null(h), [&]() { return c; }, [&]() { return on_packet(c, al_head(xs), (*h), now); }),
      al_tail(xs),
      now
    );
  }
}

/// Process every coalesced packet in a datagram; a packet that would not advance strictly past its
/// packet number offset (or past the datagram) ends processing, so the loop always terminates.
// local
[[nodiscard]] QConn pkt_loop(QConn c, std::string d, int64_t now) {
  if ((al_len(d) == int64_t{0}) || conn_done(c)) {
    return c;
  } else {
    const auto h = quic_parse_header(d, int64_t{8});
    if (al_is_null(h)) {
      return c;
    } else {
      const auto end = h.end;
      if ((end <= h.pnoff) || (end <= int64_t{0}) || (end > al_len(d))) {
        return c;
      } else {
        return pkt_loop(
          on_packet(c, al_sub(d, int64_t{0}, end), (*h), now),
          al_sub(d, end, al_len(d)),
          now
        );
      }
    }
  }
}

/// Find a PATH_RESPONSE matching want in fs.
// local
[[nodiscard]] bool has_path_resp(std::vector<QFrame> fs, std::string want) {
  return ((!al_list_empty(fs)) &&
    (al_truthy([&]() -> AlVal {
        const auto xar_m = al_head(fs);
        if (const auto* xar_v = al_get_if<FPathResponse>(xar_m)) {
          const auto d = xar_v->data;
          return ct_eq(d, want);
        }
        return nullptr;
      }()) ||
      has_path_resp(al_tail(fs), want)));
}

/// Extract the first PATH_CHALLENGE token in fs, or "".
// local
[[nodiscard]] std::string first_path_chal(std::vector<QFrame> fs) {
  if (al_list_empty(fs)) {
    return "";
  } else {
    const auto xar_m = al_head(fs);
    if (const auto* xar_v = al_get_if<FPathChallenge>(xar_m)) {
      const auto d = xar_v->data;
      return d;
    }
    return first_path_chal(al_tail(fs));
  }
}

/// Handle an authenticated 1-RTT datagram from a new peer address (RFC 9000 Section 9):
/// drop unauthenticated or replayed (duplicate PN) packets before touching candidate state, promote on
/// matching PATH_RESPONSE (resetting CC/RTT on IP change per Section 9.4), else probe padded to 1200 B
/// when the 3x anti-amplification budget allows (RFC 9000 Section 8.2.1).
// local
[[nodiscard]] QConn on_mig_dgram(QConn c, std::string d, std::string ip, int64_t port, int64_t now) {
  if (!(c.state == int64_t{1})) {
    return c;
  } else {
    const auto h = quic_parse_header(d, int64_t{8});
    if (al_is_null(h) ||
      al_truthy(h.long_) ||
      (!(al_truthy(qcc::cids_has_local(c.cids, h.dcid)))) ||
      (!al_truthy(qtx::sku_live_p(c.ku)))) {
      return c;
    } else {
      const auto c_ex = expire_prev_ku(c, now);
      const auto sp2 = c_ex.sp2;
      const auto res = qtx::sku_unprotect_1rtt(c_ex.ku, d, h.pnoff, h.end, sp2.largest_rx);
      const auto st = qtx::skuopenres_status(res);
      const auto ku2 = qtx::skuopenres_ku(res);
      if (st == int64_t{0}) {
        return open_failed(c_ex, ku2);
      } else if (al_truthy(reserved_set(nullptr, qtx::skuopenres_b0(res)))) {
        return fail(c_ex, int64_t{10}, "reserved header bits set");
      } else if (quic_pn_window_dup(sp2.rx_ranges, sp2.rx_floor, qtx::skuopenres_pn(res))) {
        return c_ex;
      } else {
        const auto up = make_qpacket(
          qtx::skuopenres_pn(res),
          qtx::skuopenres_payload(res),
          qtx::skuopenres_b0(res)
        );
        const auto fs = quic_decode_frames(up.payload);
        if (al_list_empty(fs)) {
          return fail(c_ex, int64_t{7}, "frame encoding error");
        } else {
          const auto c0 = commit_1rtt_ku(c_ex, res, st, ku2, now);
          const auto sp2b = c0.sp2;
          const auto p0 = c0.path;
          if (al_equal(ip, qcc::qpath_ip(p0)) &&
            (port == qcc::qpath_port(p0)) &&
            (al_len(qcc::qpath_challenge(p0)) > int64_t{0}) &&
            has_path_resp((*fs), qcc::qpath_challenge(p0))) {
            const auto c1 = qconn_with_cc(c0, qcc::cubic_on_path_change(c0.cc, c0.ip, ip));
            return accept_packet(
              qconn_with_path(qconn_with_port(qconn_with_ip(c1, ip), port), qcc::path_clear(p0)),
              int64_t{2},
              (*h),
              up,
              now
            );
          } else {
            const auto p1 = qcc::path_start_probe(p0, ip, port, al_len(d), now);
            const auto rchal = first_path_chal((*fs));
            const auto pfs = al_if((al_len(rchal) > int64_t{0}), [&]() { return al_list(FPathResponse{rchal}, FPathChallenge{qcc::qpath_challenge(p1)}); }, [&]() { return al_list(FPathChallenge{qcc::qpath_challenge(p1)}); });
            const auto ku_m = c0.ku;
            const auto can_seal = (qtx::qslotku_tx_pkts(ku_m) < al_fx_sub(qtx::qslotku_conf_limit(ku_m), int64_t{1}));
            const auto pn = sp2b.next_pn;
            const auto pr = [&]() -> AlVal {
              if (al_truthy(can_seal)) {
                return qtx::sku_mig_finish_probe(
                  p1,
                  ku_m,
                  c0.dcid,
                  pn,
                  sp2b.largest_acked,
                  quic_encode_frames(pfs)
                );
              } else {
                return al_cons(p1, nullptr);
              }
            }();
            const auto c1 = [&]() -> AlVal {
              if (al_truthy(al_tail(pr))) {
                return qconn_with_ku(
                  cset(c0, int64_t{2}, qspace_with_next_pn(sp2b, al_fx_add(pn, int64_t{1}))),
                  qtx::sku_inc_tx_pkts(ku_m)
                );
              } else {
                return c0;
              }
            }();
            return accept_packet(qconn_with_path(c1, al_head(pr)), int64_t{2}, (*h), up, now);
          }
        }
      }
    }
  }
}

/// Entry point for a datagram from the network; closing connections answer with CONNECTION_CLOSE.
// local
[[nodiscard]] QConn on_dgram(QConn c, std::string d, std::string ip, int64_t port, int64_t now) {
  if (!(al_equal(ip, c.ip) && (port == c.port))) {
    return on_mig_dgram(c, d, ip, port, now);
  } else if (c.state == int64_t{2}) {
    const auto c1 = qconn_with_rx_bytes(c, al_fx_add(c.rx_bytes, al_len(d)));
    if (c1.close_resends < int64_t{3}) {
      return qconn_with_close_due(c1, true);
    } else {
      return c1;
    }
  } else if (c.state == int64_t{3}) {
    return c;
  } else {
    const auto c0 = al_if(al_truthy(c.validated), [&]() { return c; }, [&]() { return qconn_with_rx_bytes(c, al_fx_add(c.rx_bytes, al_len(d))); });
    const auto c1 = pkt_loop(c0, d, now);
    if ((c1.state == int64_t{1}) && (!al_truthy(c1.client)) && (!al_is_null(c1.early))) {
      return replay_early(qconn_with_early(c1, nullptr), c1.early, now);
    } else {
      return c1;
    }
  }
}

/// Process a batch of datagrams returned by udp-recv-batch.
// local
[[nodiscard]] QConn on_dgrams(QConn c, std::vector<std::pair<std::string, std::pair<std::string, std::vector<int64_t>>>> ds, int64_t now) {
  if (al_list_empty(ds)) {
    return c;
  } else {
    const auto it = al_head(ds);
    return on_dgrams(
      on_dgram(c, al_head(it), al_head(al_tail(it)), al_head(al_tail(al_tail(it))), now),
      al_tail(ds),
      now
    );
  }
}

/// Build a fresh offline connection for deterministic quic-debug-* test hooks.
// local
[[nodiscard]] QConn debug_conn(bool client, std::string ip, int64_t port, QuicConfig cfg, std::string seed) {
  return new_conn(
    client,
    int64_t{-1},
    ip,
    port,
    "peerscid",
    "ourscid1",
    "origdcid",
    cfg,
    seed,
    int64_t{0},
    std::nullopt,
    int64_t{0},
    false,
    std::nullopt
  );
}

/// Test hook: process frames as the payload of one packet in space i of a fresh connection (space 2
/// starts established) and report (err-code close-space streams rx-data buffered-bytes chunks
/// contiguous-offset accept-queue app-pending rx-max-data).
[[nodiscard]] std::vector<int64_t> quic_debug_frames(QuicConfig cfg, bool client, int64_t i, std::vector<QFrame> fs) {
  const auto c0 = debug_conn(client, "", int64_t{0}, cfg, al_sha256("acr_quic debug"));
  const auto c = frames_loop(
    al_if((i == int64_t{2}), [&]() { return qconn_with_state(c0, int64_t{1}); }, [&]() { return c0; }),
    i,
    fs,
    int64_t{0}
  );
  const auto sp = cspace(c, i);
  const auto cr = sp.crypto_rx;
  const auto tot = stream_totals_map(c.streams, al_map_keys(c.streams), int64_t{0}, int64_t{0}, int64_t{0});
  return std::vector<int64_t>{
    c.err_code,
    close_space(c),
    al_len(c.streams),
    qflow_rx_data(c.flow),
    al_fx_add(al_nth(int64_t{0}, tot), ck_bytes(cr)),
    al_fx_add(al_nth(int64_t{1}, tot), ck_count(cr)),
    al_fx_add(al_nth(int64_t{2}, tot), sp.crypto_rx_off),
    al_len(c.new_streams),
    al_len(c.sp2.pending),
    qflow_rx_max_data(c.flow),
  };
}

/// Test hook: abort (twice when abort, taking in-order then out-of-order STREAM data in between) bidi stream 0 of a fresh
/// client, its "GET" request buffered or sent with FIN (sent), then consume n bytes; return the frames queued for 1-RTT.
[[nodiscard]] std::vector<QFrame> quic_debug_abort(QuicConfig cfg, bool sent, bool abort, int64_t n) {
  const auto st = qstream_with_tx_fin(new_stream(int64_t{0}, int64_t{65536}, int64_t{65536}), true);
  const auto c0 = put_stream(
    qconn_with_state(
      debug_conn(true, "", int64_t{0}, cfg, al_sha256("acr_quic debug")),
      int64_t{1}
    ),
    al_if(sent, [&]() { return qstream_with_tx_fin_sent(qstream_with_tx_off(st, int64_t{3}), true); }, [&]() { return qtx::stream_append_tx(st, "GET", true); })
  );
  const auto c1 = [&]() -> AlVal {
    if (abort) {
      return abort_stream(
        stream_rx(
          stream_rx(
            abort_stream(c0, int64_t{0}, int64_t{268}),
            int64_t{0},
            int64_t{0},
            "ab",
            false
          ),
          int64_t{0},
          int64_t{10},
          "xy",
          false
        ),
        int64_t{0},
        int64_t{268}
      );
    } else {
      return c0;
    }
  }();
  return ((al_if(al_has(c1.streams, int64_t{0}), [&]() { return consume_credit(c1, al_narrow<Qstream>(al_get(c1.streams, int64_t{0})), n); }, [&]() { return c1; })).sp2).pending;
}

/// Feed datagrams into conn (from its peer address) one at a time, recording (err-code ack-pending recv)
/// after each and clearing ack-pending as a flush would.
// local
[[nodiscard]] std::vector<std::vector<int64_t>> debug_dgrams_loop(QConn c, int64_t i, std::vector<std::string> ds, std::vector<std::vector<int64_t>> acc) {
  if (al_list_empty(ds)) {
    return al_reverse(acc);
  } else {
    const auto c1 = on_dgram(c, al_head(ds), c.ip, c.port, int64_t{0});
    const auto sp = cspace(c1, i);
    return debug_dgrams_loop(
      cset(c1, i, qspace_with_ack_pending(sp, nullptr)),
      i,
      al_tail(ds),
      al_cons(al_list(
        c1.err_code,
        (al_truthy(sp.ack_pending) ? int64_t{1} : int64_t{0}),
        qcnt_recv(c1.cnt)
      ), acc)
    );
  }
}

/// Test hook: run raw datagrams through the receive path of a fresh connection (scid "ourscid1",
/// original DCID "origdcid", Initial keys only) and report (err-code ack-pending recv-count) of space i
/// after each datagram.
[[nodiscard]] std::vector<std::vector<int64_t>> quic_debug_dgrams(QuicConfig cfg, bool client, int64_t i, std::vector<std::string> ds) {
  return debug_dgrams_loop(
    debug_conn(client, "", int64_t{0}, cfg, al_sha256("acr_quic debug")),
    i,
    ds,
    {}
  );
}

/// Packets pn, pn+step, ... below hi added to st: packet pn has 1000 + 50 * (pn mod 5) bytes, was sent at
/// time 10 + pn and carries MAX_DATA pn.
// local
[[nodiscard]] Senttree<QFrame> debug_sent(int64_t pn, int64_t hi, int64_t step, Senttree<QFrame> st) {
  if (pn >= hi) {
    return st;
  } else {
    return debug_sent(
      al_fx_add(pn, step),
      hi,
      step,
      sn_put(
        st,
        make_qsent(
          pn,
          al_fx_add(int64_t{10}, pn),
          al_fx_add(int64_t{1000}, al_fx_mul(int64_t{50}, al_mod(pn, int64_t{5}))),
          al_list(FMaxData{pn})
        )
      )
    );
  }
}

/// Order-sensitive digest of queued MAX_DATA frames: the sum of (position + 1) * limit.
// local
[[nodiscard]] int64_t pending_digest(std::vector<QFrame> fs, int64_t i, int64_t acc) {
  if (al_list_empty(fs)) {
    return acc;
  } else {
    return pending_digest(
      al_tail(fs),
      al_fx_add(i, int64_t{1}),
      [&]() -> AlVal {
        const auto xar_m = al_head(fs);
        if (const auto* xar_v = al_get_if<FMaxData>(xar_m)) {
          const auto v = xar_v->limit;
          return al_fx_add(acc, al_fx_mul(al_fx_add(i, int64_t{1}), v));
        }
        return acc;
      }()
    );
  }
}

/// Run k PTO expiries.
// local
[[nodiscard]] QConn debug_ptos(QConn c, int64_t k) {
  if (k <= int64_t{0}) {
    return c;
  } else {
    return debug_ptos(on_pto(c), al_fx_sub(k, int64_t{1}));
  }
}

/// Test hook: feed an ACK into an established connection with n/step packets in flight, then run PTOs.
[[nodiscard]] std::vector<int64_t> quic_debug_acks(QuicConfig cfg, int64_t n, int64_t step, std::vector<QFrame> fs, int64_t now, int64_t ptos) {
  const auto sec = al_sha256("acr_quic debug acks");
  const auto c0 = qconn_with_ku(
    qconn_with_state(
      debug_conn(false, "", int64_t{0}, cfg, al_sha256("acr_quic debug")),
      int64_t{1}
    ),
    qtx::sku_init(qc::cipher_chacha20_poly1305(), sec, sec)
  );
  const auto sp = cspace(c0, int64_t{2});
  const auto sent = debug_sent(int64_t{0}, n, imax(step, int64_t{1}), sntip());
  const auto c1 = qconn_with_cc(
    cset(c0, int64_t{2}, qspace_with_next_pn(qspace_with_sent(sp, sent), n)),
    qcong_with_bif(c0.cc, sent_bytes(sn_all(sent, nullptr), int64_t{0}))
  );
  const auto c = debug_ptos(frames_loop(c1, int64_t{2}, fs, now), ptos);
  const auto sp2 = cspace(c, int64_t{2});
  const auto left = sn_all(sp2.sent, nullptr);
  const auto pto_dl = pto_deadline(c, int64_t{2});
  [[maybe_unused]] const auto _w = qtx::sku_wipe_bang(c.ku);
  return std::vector<int64_t>{
    c.err_code,
    al_len(left),
    qcong_bif(c.cc),
    sp2.largest_acked,
    qcong_cwnd(c.cc),
    qcnt_lost(c.cnt),
    al_len(sp2.pending),
    pn_sum(left, int64_t{0}),
    loss_deadline(c, int64_t{2}),
    pto_dl,
    pending_digest(sp2.pending, int64_t{0}, int64_t{0}),
  };
}

/// Feed (dgram . (ip . port)) migration test datagrams into c.
// local
[[nodiscard]] QConn debug_mig_loop(QConn c, std::vector<std::pair<std::string, std::pair<std::string, int64_t>>> ds, int64_t now) {
  if (al_list_empty(ds)) {
    return c;
  } else {
    const auto x = al_head(ds);
    return debug_mig_loop(
      on_dgram(c, al_head(x), al_head(al_tail(x)), al_tail(al_tail(x)), now),
      al_tail(ds),
      al_fx_add(now, int64_t{1000})
    );
  }
}

/// Test hook: run 1-RTT migration on a seeded path; return (ip port cwnd srtt challenge probe-len).
[[nodiscard]] std::vector<std::string> quic_debug_mig(QuicConfig cfg, std::string seed, std::vector<std::pair<std::string, std::pair<std::string, int64_t>>> ds) {
  const auto sec = al_sha256("acr_quic debug mig");
  const auto cc0 = qcong_with_srtt(
    qcong_with_cwnd(qcc::cubic_new_cong(), int64_t{60000}),
    int64_t{20000000}
  );
  const auto c00 = debug_conn(false, "10.0.0.1", int64_t{4433}, cfg, seed);
  const auto c0 = qconn_with_hs(
    qconn_with_cc(
      qconn_with_ku(
        qconn_with_state(c00, int64_t{1}),
        qtx::sku_init(qc::cipher_chacha20_poly1305(), sec, sec)
      ),
      cc0
    ),
    qhs_with_cipher(c00.hs, qc::cipher_chacha20_poly1305())
  );
  const auto c = debug_mig_loop(c0, ds, int64_t{1000});
  [[maybe_unused]] const auto _w = qtx::sku_wipe_bang(c.ku);
  return std::vector<std::string>{
    c.ip,
    al_str(c.port),
    al_str(qcong_cwnd(c.cc)),
    al_str(qcong_srtt(c.cc)),
    qcc::qpath_challenge(c.path),
    al_str(al_len(qcc::qpath_probe(c.path))),
  };
}

/// Test hook: exercise 1-RTT Key Update, migration AEAD limits, build-packet short-circuit, and MTU cap.
[[nodiscard]] std::vector<int64_t> quic_debug_ku(QuicConfig cfg, int64_t cipher, std::string tx_sec, std::string rx_sec, int64_t st0, int64_t integ_lim, int64_t conf_lim, int64_t mode, std::vector<std::pair<std::string, std::pair<std::string, int64_t>>> ds) {
  const auto ku0 = qtx::qslotku_with_conf_limit(
    qtx::qslotku_with_integ_limit(qtx::sku_init(cipher, tx_sec, rx_sec), integ_lim),
    conf_lim
  );
  const auto c00 = debug_conn((st0 == int64_t{0}), "10.0.0.1", int64_t{4433}, cfg, al_sha256("debug-ku"));
  const auto c0 = qconn_with_flow(
    qconn_with_ku(
      qconn_with_hs(qconn_with_state(c00, st0), qhs_with_cipher(c00.hs, cipher)),
      ku0
    ),
    qflow_with_peer_max_udp(
      qflow_with_peer_max_data(c00.flow, int64_t{65536}),
      int64_t{65527}
    )
  );
  const auto res = [&]() -> AlVal {
    if (mode == int64_t{0}) {
      return al_cons(debug_mig_loop(c0, ds, int64_t{1000}), "");
    } else if (mode == int64_t{1}) {
      return build_packet(
        qconn_with_ku(c0, qtx::qslotku_with_tx_pkts(ku0, conf_lim)),
        int64_t{2},
        std::vector<QFrame>{FPing{}},
        int64_t{1000}
      );
    } else {
      const auto c1 = qconn_with_sendq(
        put_stream(
          c0,
          qtx::stream_append_tx(
            new_stream(int64_t{1}, int64_t{65536}, int64_t{65536}),
            zeros(int64_t{2000}),
            nullptr
          )
        ),
        al_list(int64_t{1})
      );
      const auto np = next_packet(c1, int64_t{2});
      return build_packet(al_head(np), int64_t{2}, al_tail(np), int64_t{1000});
    }
  }();
  const auto ku = al_head(res).ku;
  const auto out = al_list(
    al_head(res).err_code,
    qtx::qslotku_rx_phase(ku),
    qtx::qslotku_tx_phase(ku),
    qtx::qslotku_updates(ku),
    qtx::qslotku_rx_fails(ku),
    qtx::qslotku_tx_pkts(ku),
    al_head(res).sp2.next_pn,
    al_len(al_tail(res))
  );
  [[maybe_unused]] const auto _w = qtx::sku_wipe_bang(ku);
  return out;
}

/// ACK frame for the received ranges of a space.
// local
[[nodiscard]] QFrame make_ack(QSpace sp) {
  return FAck{int64_t{0}, take_ranges(sp.rx_ranges, int64_t{16}, nullptr)};
}

/// Take queued frames in order while they fit in room bytes; returns (taken-reversed . rest).
// local
[[nodiscard]] std::pair<std::vector<QFrame>, std::vector<QFrame>> take_pending(std::vector<QFrame> fs, int64_t room, std::vector<QFrame> acc) {
  if (al_list_empty(fs)) {
    return std::pair<std::vector<QFrame>, std::vector<QFrame>>{acc, nullptr};
  } else {
    const auto n = al_len(quic_encode_frame(al_head(fs)));
    if (n > room) {
      return std::pair<std::vector<QFrame>, std::vector<QFrame>>{acc, fs};
    } else {
      return take_pending(al_tail(fs), al_fx_sub(room, n), al_cons(al_head(fs), acc));
    }
  }
}

/// Pack STREAM frames round-robin; blocked streams rejoin on MAX_DATA or MAX_STREAM_DATA.
// local
[[nodiscard]] std::pair<QConn, std::vector<QFrame>> fill_streams(QConn c, int64_t room, std::vector<QFrame> acc, int64_t tries) {
  const auto q = c.sendq;
  if (al_is_null(q) || (room < int64_t{48}) || (tries > int64_t{64})) {
    return std::pair<QConn, std::vector<QFrame>>{c, acc};
  } else {
    const auto sid = al_head(q);
    const auto rest = al_tail(q);
    if (!(al_has(c.streams, sid))) {
      return fill_streams(qconn_with_sendq(c, rest), room, acc, tries);
    } else {
      const auto fs = qtx::fill_one_stream(al_get(c.streams, sid), c.flow, sid, room);
      if (!al_truthy(qtx::fillstep_ok(fs))) {
        return fill_streams(qconn_with_sendq(c, rest), room, acc, al_fx_add(tries, int64_t{1}));
      } else {
        const auto nq = al_if(al_truthy(qtx::fillstep_more(fs)), [&]() { return al_append(rest, al_list(sid)); }, [&]() { return rest; });
        const auto c1 = qconn_with_flow(
          qconn_with_sendq(put_stream(c, qtx::fillstep_st(fs)), nq),
          qtx::fillstep_fl(fs)
        );
        const auto c2 = al_if(al_truthy(qtx::fillstep_fin(fs)), [&]() { return maybe_gc(c1, sid); }, [&]() { return c1; });
        return fill_streams(
          c2,
          al_fx_sub(room, qtx::fillstep_used(fs)),
          al_cons(FStream{sid, qtx::fillstep_off(fs), qtx::fillstep_data(fs), al_truthy(qtx::fillstep_fin(fs))}, acc),
          tries
        );
      }
    }
  }
}

/// Choose the frames of the next packet in space i: ACK first, then queued frames, then stream data,
/// with ack-eliciting content limited by the congestion window unless PTO probes are owed.
// local
[[nodiscard]] std::pair<QConn, std::vector<QFrame>> next_packet(QConn c, int64_t i) {
  const auto sp = cspace(c, i);
  const auto cc = c.cc;
  const auto ack = al_if(al_truthy(sp.ack_pending), [&]() { return al_list(make_ack(sp)); }, [&]() { return nullptr; });
  const auto base_room = al_if((i == int64_t{2}), [&]() { return qtx::app_frame_room(quicconfig_max_dgram(c.cfg), qflow_peer_max_udp(c.flow)); }, [&]() { return int64_t{1080}; });
  const auto room = al_fx_sub(base_room, (al_list_empty(ack) ? int64_t{0} : al_len(quic_encode_frame(al_head(ack)))));
  const auto can = ((qcong_probes(cc) > int64_t{0}) ||
    (al_fx_add(qcong_bif(cc), int64_t{1200}) <= qcong_cwnd(cc)));
  const auto tp = al_if(((!al_truthy(can)) || al_is_null(sp.pending)), [&]() { return al_cons(nullptr, sp.pending); }, [&]() { return take_pending(sp.pending, room, {}); });
  const auto taken = al_head(tp);
  const auto c0 = al_if((al_list_empty(ack) && al_is_null(taken)), [&]() { return c; }, [&]() { return cset(c, i, qspace_with_pending(qspace_with_ack_pending(sp, nullptr), al_tail(tp))); });
  const auto dpr = count_path_resps(taken, int64_t{0});
  const auto c1 = al_if((dpr > int64_t{0}), [&]() { return qconn_with_path_resps(c0, imax(int64_t{0}, al_fx_sub(c0.path_resps, dpr))); }, [&]() { return c0; });
  const auto fr = [&]() -> AlVal {
    if (al_truthy(can) && (i == int64_t{2}) && (c.state == int64_t{1}) && (!al_is_null(c1.sendq))) {
      return fill_streams(
        c1,
        al_fx_sub(room, (al_is_null(taken) ? int64_t{0} : al_len(quic_encode_frames(taken)))),
        {},
        int64_t{0}
      );
    } else {
      return al_cons(c1, nullptr);
    }
  }();
  return std::pair<QConn, std::vector<QFrame>>{al_head(fr), al_append(al_append(ack, al_reverse(taken)), al_reverse(al_tail(fr)))};
}

/// True when fs contains PATH_CHALLENGE or PATH_RESPONSE (must be padded to 1200 B per RFC 9000 Section 8.2.1).
// local
[[nodiscard]] bool has_path_frame(std::vector<QFrame> fs) {
  if (al_list_empty(fs)) {
    return false;
  } else {
    const auto xar_m = al_head(fs);
    if (const auto* xar_v = al_get_if<FPathChallenge>(xar_m)) {
      (void)xar_v;
      return true;
    }
    if (const auto* xar_v = al_get_if<FPathResponse>(xar_m)) {
      (void)xar_v;
      return true;
    }
    return has_path_frame(al_tail(fs));
  }
}

/// Protect frames as the next packet of space i (reserving 1 packet for terminal close at conf-limit - 1)
/// and flag client Initial discard upon sending the first Handshake packet (RFC 9001 Section 4.9.1).
// local
[[nodiscard]] std::pair<QConn, std::string> build_packet(QConn c0, int64_t i, std::vector<QFrame> fs, int64_t now) {
  const auto ku0 = c0.ku;
  const auto c = [&]() -> AlVal {
    if ((i == int64_t{2}) &&
      (qtx::qslotku_tx_pkts(ku0) >= al_fx_sub(qtx::qslotku_conf_limit(ku0), int64_t{1}))) {
      if (al_truthy(qtx::sku_can_initiate(ku0, c0.sp2.largest_acked))) {
        return rotate_tx_keys(c0);
      } else {
        return fail(c0, int64_t{15}, "AEAD_LIMIT_REACHED");
      }
    } else {
      return c0;
    }
  }();
  if (conn_done(c)) {
    return std::pair<QConn, std::string>{c, ""};
  } else {
    const auto sp = cspace(c, i);
    const auto pn = sp.next_pn;
    const auto elic = frames_eliciting(fs);
    const auto tx = sp.tx;
    const auto raw_fs = quic_encode_frames(fs);
    const auto pkt = [&]() -> AlVal {
      if (i == int64_t{2}) {
        return qtx::sku_protect_1rtt(
          c.ku,
          c.dcid,
          pn,
          sp.largest_acked,
          raw_fs,
          (has_path_frame(fs) && amp_ok(c, int64_t{1200}))
        );
      } else {
        return qtx::protect_space_pkt(
          i,
          qhs_cipher(c.hs),
          int64_t{0},
          c.dcid,
          c.scid,
          pn,
          sp.largest_acked,
          raw_fs,
          tx.key,
          tx.iv,
          tx.hp,
          nullptr
        );
      }
    }();
    const auto cnt = c.cnt;
    const auto app = al_and((i == int64_t{2}), [&]() -> AlVal { return elic; });
    const auto every = c.cfg.drop_every;
    const auto drop = al_and(
      app,
      [&]() -> AlVal {
        return ((every > int64_t{0}) &&
          (al_mod(qcnt_app_elic(cnt), every) == al_fx_sub(every, int64_t{1})));
      }
    );
    const auto cc = c.cc;
    const auto sp2 = qspace_with_next_pn(
      al_if(al_truthy(elic), [&]() { return qspace_with_sent(sp, sn_put(sp.sent, make_qsent(pn, now, al_len(pkt), fs))); }, [&]() { return sp; }),
      al_fx_add(pn, int64_t{1})
    );
    const auto cc2 = [&]() -> AlVal {
      if (al_truthy(elic)) {
        return qcong_with_probes(
          qcong_with_bif(cc, al_fx_add(qcong_bif(cc), al_len(pkt))),
          imax(int64_t{0}, al_fx_sub(qcong_probes(cc), int64_t{1}))
        );
      } else {
        return cc;
      }
    }();
    const auto cnt2 = qcnt_with_dropped(
      qcnt_with_app_elic(
        qcnt_with_sent(cnt, al_fx_add(qcnt_sent(cnt), int64_t{1})),
        al_fx_add(qcnt_app_elic(cnt), (al_truthy(app) ? int64_t{1} : int64_t{0}))
      ),
      al_fx_add(qcnt_dropped(cnt), (al_truthy(drop) ? int64_t{1} : int64_t{0}))
    );
    const auto c1 = al_if((i == int64_t{2}), [&]() { return qconn_with_ku(c, qtx::sku_inc_tx_pkts(c.ku)); }, [&]() { return c; });
    const auto c2 = al_if((al_truthy(c1.client) && (i == int64_t{1}) && keys_ok(c1.sp0.tx)), [&]() { return qconn_with_discard(c1, (c1.discard | int64_t{1})); }, [&]() { return c1; });
    return std::pair<QConn, std::string>{add_tx(qconn_with_cnt(qconn_with_cc(cset(c2, i, sp2), cc2), cnt2), al_len(pkt)), al_if(al_truthy(drop), [&]() { return ""; }, [&]() { return pkt; })};
  }
}

/// Transmit accumulated burst acc via GSO/sendmmsg and update QGso only when telemetry changed.
// local
// effects: !io
[[nodiscard]] QConn flush_gso(QConn c, std::vector<std::string> acc) {
  if (al_list_empty(acc)) {
    return c;
  } else {
    const auto g0 = c.gso;
    const auto g1 = qtx::tx_gso_send(c.fd, c.ip, c.port, acc, g0);
    if (al_eq(qtx::qgso_ok(g0), qtx::qgso_ok(g1)) &&
      (qtx::qgso_bursts(g0) == qtx::qgso_bursts(g1))) {
      return c;
    } else {
      return qconn_with_gso(c, g1);
    }
  }
}

/// Collect packets for space i up to burst cap and transmit via UDP_SEGMENT GSO with sendmmsg fallback.
// local
// effects: !io
[[nodiscard]] QConn flush_batch(QConn c, int64_t i, int64_t now, int64_t n, int64_t lim, std::vector<std::string> acc) {
  if ((n >= lim) || conn_done(c) || (!(space_tx_ok(c, i))) || (!(amp_ok(c, max_pkt())))) {
    return flush_gso(c, acc);
  } else {
    const auto r = next_packet(c, i);
    const auto fs = al_tail(r);
    if (al_is_null(fs)) {
      return flush_gso(al_head(r), acc);
    } else {
      const auto bp = build_packet(al_head(r), i, fs, now);
      return flush_batch(
        al_head(bp),
        i,
        now,
        al_fx_add(n, int64_t{1}),
        lim,
        al_if((al_len(al_tail(bp)) > int64_t{0}), [&]() { return al_cons(al_tail(bp), acc); }, [&]() { return acc; })
      );
    }
  }
}

/// Send packets in space i honouring CUBIC paced burst cap and anti-amplification budget.
// local
// effects: !io
[[nodiscard]] QConn flush_space(QConn c, int64_t i, int64_t now, int64_t n) {
  if (!(space_tx_ok(c, i))) {
    return c;
  } else {
    return flush_batch(
      c,
      i,
      now,
      n,
      al_if((i == int64_t{2}), [&]() { return qcc::cubic_burst_cap(c.cc); }, [&]() { return int64_t{16}; }),
      {}
    );
  }
}

/// Send any pending migration PATH_CHALLENGE/PATH_RESPONSE probe to the candidate peer address.
// local
// effects: !io
[[nodiscard]] QConn flush_mig_probe(QConn c) {
  const auto p = c.path;
  const auto pkt = qcc::qpath_probe(p);
  if (al_len(pkt) == int64_t{0}) {
    return c;
  } else {
    (void)(acr_net::acr_udp_send_to_opt(
      c.fd,
      qcc::qpath_ip(p),
      qcc::qpath_port(p),
      pkt,
      int64_t{0}
    ));
    return qconn_with_path(c, qcc::qpath_with_probe(p, ""));
  }
}

/// Discard the spaces flagged by the handshake once their final ACKs went out (no copy when none is flagged).
// local
[[nodiscard]] QConn apply_discards(QConn c) {
  const auto d = c.discard;
  const auto c1 = al_if(((d & int64_t{1}) == int64_t{1}), [&]() { return discard_space(c, int64_t{0}); }, [&]() { return c; });
  const auto c2 = al_if(((d & int64_t{2}) == int64_t{2}), [&]() { return discard_space(c1, int64_t{1}); }, [&]() { return c1; });
  if (d == int64_t{0}) {
    return c;
  } else {
    return qconn_with_discard(c2, int64_t{0});
  }
}

/// Transmit everything that is ready in all spaces; closing connections only repeat their close.
// local
// effects: !io
[[nodiscard]] QConn flush(QConn c, int64_t now) {
  if (c.state == int64_t{3}) {
    return c;
  } else if (c.state == int64_t{2}) {
    if (!al_truthy(c.close_due)) {
      return c;
    } else if (!(amp_ok(c, al_len(c.close_dgram)))) {
      return qconn_with_close_due(c, nullptr);
    } else {
      (void)(acr_net::acr_udp_send_to_opt(c.fd, c.ip, c.port, c.close_dgram, int64_t{0}));
      return add_tx(
        qconn_with_close_resends(
          qconn_with_close_due(c, nullptr),
          al_fx_add(c.close_resends, int64_t{1})
        ),
        al_len(c.close_dgram)
      );
    }
  } else {
    return apply_discards(
      flush_space(
        flush_space(
          flush_space(flush_mig_probe(c), int64_t{0}, now, int64_t{0}),
          int64_t{1},
          now,
          int64_t{0}
        ),
        int64_t{2},
        now,
        int64_t{0}
      )
    );
  }
}

/// Highest space with send keys, preferring 1-RTT for application closes.
// local
[[nodiscard]] int64_t close_space(QConn c) {
  return qtx::close_space_idx(
    keys_ok(c.sp0.tx),
    keys_ok(c.sp1.tx),
    qtx::sku_live_p(c.ku),
    c.state
  );
}

/// Send CONNECTION_CLOSE immediately and enter the closing state, enforcing the 1-RTT AEAD send budget.
// local
// effects: !io
[[nodiscard]] QConn local_close(QConn c, bool app, int64_t code, std::string reason, [[maybe_unused]] int64_t now) {
  const auto i = close_space(c);
  const auto f = al_if((app && (i == int64_t{2})), [&]() { return FConnClose{true, code, int64_t{0}, reason}; }, [&]() { return FConnClose{false, (app ? int64_t{12} : code), int64_t{0}, reason}; });
  const auto sp = al_if((i < int64_t{0}), [&]() { return cspace(c, int64_t{0}); }, [&]() { return cspace(c, i); });
  const auto tx = sp.tx;
  const auto ku = c.ku;
  const auto in_budget = ((!(i == int64_t{2})) || (qtx::qslotku_tx_pkts(ku) < qtx::qslotku_conf_limit(ku)));
  const auto pkt = [&]() -> AlVal {
    if (al_truthy(in_budget)) {
      if (i == int64_t{2}) {
        return qtx::sku_protect_1rtt(
          ku,
          c.dcid,
          sp.next_pn,
          sp.largest_acked,
          quic_encode_frame(f),
          nullptr
        );
      } else {
        return qtx::protect_space_pkt(
          i,
          qhs_cipher(c.hs),
          int64_t{0},
          c.dcid,
          c.scid,
          sp.next_pn,
          sp.largest_acked,
          quic_encode_frame(f),
          tx.key,
          tx.iv,
          tx.hp,
          nullptr
        );
      }
    } else {
      return "";
    }
  }();
  const auto sendable = ((al_len(pkt) > int64_t{0}) && amp_ok(c, al_len(pkt)));
  [[maybe_unused]] const auto _s = al_if(al_truthy(sendable), [&]() { return acr_net::acr_udp_send_to_opt(c.fd, c.ip, c.port, pkt, int64_t{0}); }, [&]() { return nullptr; });
  const auto c1 = al_if(((i == int64_t{2}) && (al_len(pkt) > int64_t{0})), [&]() { return qconn_with_ku(c, qtx::sku_inc_tx_pkts(ku)); }, [&]() { return c; });
  return add_tx(
    qconn_with_local_code(
      qconn_with_close_dgram(qconn_with_state(c1, int64_t{2}), pkt),
      code
    ),
    (al_truthy(sendable) ? al_len(pkt) : int64_t{0})
  );
}

/// Raise the receive windows after the application consumed n bytes; a stopped or reset stream gets only MAX_DATA.
// local
[[nodiscard]] QConn consume_credit(QConn c, Qstream st, int64_t n) {
  const auto cfg = c.cfg;
  const auto w = al_if((qstream_rx_reset(st) == int64_t{-1}), [&]() { return cfg.max_stream_data; }, [&]() { return int64_t{0}; });
  const auto r = flow_consume_credit(st, c.flow, w, cfg.max_data, n);
  const auto c1 = qconn_with_flow(put_stream(c, creditres_st(r)), creditres_fl(r));
  const auto c2 = al_if((creditres_smax(r) > int64_t{0}), [&]() { return queue_frame(c1, int64_t{2}, FMaxStreamData{qstream_id(st), creditres_smax(r)}); }, [&]() { return c1; });
  if (creditres_cmax(r) > int64_t{0}) {
    return queue_frame(c2, int64_t{2}, FMaxData{creditres_cmax(r)});
  } else {
    return c2;
  }
}

/// Deliver everything readable on stream sid.
// local
[[nodiscard]] RdRes read_ready(QConn c, int64_t sid) {
  if (!(al_has(c.streams, sid))) {
    return make_rdres(c, int64_t{2}, "", nullptr);
  } else {
    const auto st = al_get(c.streams, sid);
    const auto fin = ((qstream_rx_fin(st) >= int64_t{0}) && (qstream_rx_off(st) == qstream_rx_fin(st)));
    if (qstream_rx_reset(st) >= int64_t{0}) {
      return make_rdres(c, int64_t{2}, "", nullptr);
    } else if (qstream_rx_ready_len(st) > int64_t{0}) {
      const auto p = qtx::pull_rx_chunks(qstream_rx_ready(st), qstream_rx_ready_len(st), fin, int64_t{3600});
      const auto data = qtx::rxpull_data(p);
      const auto pfin = qtx::rxpull_fin(p);
      const auto st2 = qstream_with_fin_delivered(
        qstream_with_rx_ready_len(
          qstream_with_rx_ready(st, qtx::rxpull_rest(p)),
          qtx::rxpull_rest_len(p)
        ),
        pfin
      );
      const auto c1 = consume_credit(c, st2, al_len(data));
      return make_rdres(
        al_if(al_truthy(pfin), [&]() { return maybe_gc(c1, sid); }, [&]() { return c1; }),
        int64_t{1},
        data,
        pfin
      );
    } else if (al_truthy(fin)) {
      return make_rdres(
        maybe_gc(put_stream(c, qstream_with_fin_delivered(st, true)), sid),
        int64_t{1},
        "",
        true
      );
    } else if (c.state >= int64_t{2}) {
      return make_rdres(c, int64_t{2}, "", nullptr);
    } else if (local_sid(c, sid) && al_truthy(uni_sid(sid))) {
      return make_rdres(c, int64_t{2}, "", nullptr);
    } else {
      return make_rdres(c, int64_t{0}, "", nullptr);
    }
  }
}

/// Send a read reply in either QRRpc (for combined open+send+recv) or QRData shape.
// local
// effects: !actors
[[nodiscard]] bool reply_read(QPend p, std::string data, bool fin, bool ok) {
  return al_truthy(al_send(p.reply, al_if(al_truthy(p.rpc), [&]() { return QRRpc{p.tag, p.sid, data, fin, ok}; }, [&]() { return QRData{p.tag, data, fin, ok}; })));
}

/// Answer or keep pending stream reads (c is returned as is when every waiter keeps waiting).
// local
// effects: !actors
[[nodiscard]] QConn service_reads(QConn c, std::vector<QPend> ps, std::vector<QPend> keep, int64_t now) {
  if (al_list_empty(ps)) {
    if (al_len(keep) == al_len(c.reads)) {
      return c;
    } else {
      return qconn_with_reads(c, al_reverse(keep));
    }
  } else {
    const auto p = al_head(ps);
    const auto r = read_ready(c, p.sid);
    const auto st = r.status;
    if (st == int64_t{1}) {
      (void)(reply_read(p, r.data, al_truthy(r.fin), true));
      return service_reads(r.c, al_tail(ps), keep, now);
    } else if (st == int64_t{2}) {
      (void)(reply_read(p, "", false, false));
      return service_reads(r.c, al_tail(ps), keep, now);
    } else if (p.deadline <= now) {
      (void)(reply_read(p, "", false, true));
      return service_reads(r.c, al_tail(ps), keep, now);
    } else {
      return service_reads(r.c, al_tail(ps), al_cons(p, keep), now);
    }
  }
}

/// Reply to an accept-stream waiter, optionally bundling ready bidi request bytes + FIN (rpc = t).
// local
// effects: !actors
[[nodiscard]] QConn deliver_accept(QConn c, QPend p, int64_t sid) {
  if (!al_truthy(p.rpc)) {
    (void)(al_send(p.reply, QRInt{p.tag, sid}));
    return c;
  } else {
    const auto r = al_if(al_truthy(uni_sid(sid)), [&]() { return make_rdres(c, int64_t{0}, "", nullptr); }, [&]() { return read_ready(c, sid); });
    if (r.status == int64_t{1}) {
      (void)(al_send(p.reply, QRRpc{p.tag, sid, r.data, al_truthy(r.fin), true}));
      return r.c;
    } else {
      (void)(al_send(p.reply, QRRpc{p.tag, sid, "", false, true}));
      return c;
    }
  }
}

/// Hand newly opened peer streams to waiting accept-stream calls.
// local
// effects: !actors
[[nodiscard]] QConn service_accepts(QConn c, std::vector<QPend> ps, std::vector<QPend> keep, int64_t now) {
  if (al_list_empty(ps)) {
    if (al_len(keep) == al_len(c.accepts)) {
      return c;
    } else {
      return qconn_with_accepts(c, al_reverse(keep));
    }
  } else {
    const auto p = al_head(ps);
    const auto ns = c.new_streams;
    if (!al_is_null(ns)) {
      return service_accepts(
        deliver_accept(qconn_with_new_streams(c, al_tail(ns)), p, al_head(ns)),
        al_tail(ps),
        keep,
        now
      );
    } else if ((c.state >= int64_t{2}) || (p.deadline <= now)) {
      (void)(al_send(p.reply, al_if(al_truthy(p.rpc), [&]() { return QRRpc{p.tag, int64_t{-1}, "", false, false}; }, [&]() { return QRInt{p.tag, int64_t{-1}}; })));
      return service_accepts(c, al_tail(ps), keep, now);
    } else {
      return service_accepts(c, al_tail(ps), al_cons(p, keep), now);
    }
  }
}

/// Answer handshake completion waiters.
// local
// effects: !actors
[[nodiscard]] QConn service_readys(QConn c, std::vector<QPend> ps, std::vector<QPend> keep, int64_t now) {
  if (al_list_empty(ps)) {
    if (al_len(keep) == al_len(c.readys)) {
      return c;
    } else {
      return qconn_with_readys(c, al_reverse(keep));
    }
  } else {
    const auto p = al_head(ps);
    if ((c.state >= int64_t{1}) || (p.deadline <= now)) {
      (void)(al_send(p.reply, QRBool{p.tag, (c.state == int64_t{1})}));
      return service_readys(c, al_tail(ps), keep, now);
    } else {
      return service_readys(c, al_tail(ps), al_cons(p, keep), now);
    }
  }
}

/// Answer every kind of pending call (skipping empty waiter lists to avoid redundant QConn copies).
// local
// effects: !actors
[[nodiscard]] QConn service(QConn c, int64_t now) {
  const auto c1 = al_if(al_is_null(c.reads), [&]() { return c; }, [&]() { return service_reads(c, c.reads, {}, now); });
  const auto c2 = al_if(al_is_null(c1.accepts), [&]() { return c1; }, [&]() { return service_accepts(c1, c1.accepts, {}, now); });
  if (al_is_null(c2.readys)) {
    return c2;
  } else {
    return service_readys(c2, c2.readys, {}, now);
  }
}

/// Snapshot connection statistics.
// local
[[nodiscard]] QuicStats stats_of(QConn c) {
  const auto cc = c.cc;
  const auto cnt = c.cnt;
  return make_quicstats(
    c.state,
    qcong_cwnd(cc),
    imin(qcong_ssthresh(cc), int64_t{1000000000}),
    qcong_bif(cc),
    qcnt_sent(cnt),
    qcnt_recv(cnt),
    qcnt_lost(cnt),
    qcnt_retx(cnt),
    qcnt_dropped(cnt),
    al_fx_div(qcong_srtt(cc), int64_t{1000}),
    c.peer_code,
    c.local_code,
    al_len(c.streams),
    c.dcid
  );
}

/// Open a local stream if the peer's stream limit allows; returns (conn . sid or -1).
// local
[[nodiscard]] std::pair<QConn, int64_t> api_open(QConn c, bool bidi) {
  if (!(c.state == int64_t{1})) {
    return std::pair<QConn, int64_t>{c, int64_t{-1}};
  } else {
    const auto r = flow_open_stream(c.flow, c.client, bidi, c.cfg.max_stream_data);
    if (al_is_null(r)) {
      return std::pair<QConn, int64_t>{c, int64_t{-1}};
    } else {
      return std::pair<QConn, int64_t>{qconn_with_flow(put_stream(c, al_tail(r)), al_head(r)), qstream_id(al_tail(r))};
    }
  }
}

/// Buffer application data (and FIN) on a stream we may send on.
// local
[[nodiscard]] std::pair<QConn, bool> api_send(QConn c, int64_t sid, std::string data, bool fin) {
  if ((!(al_has(c.streams, sid))) || (!(c.state == int64_t{1}))) {
    return std::pair<QConn, bool>{c, nullptr};
  } else {
    const auto st = al_get(c.streams, sid);
    if (al_truthy(qstream_tx_fin(st)) ||
      al_truthy(qstream_tx_reset(st)) ||
      (al_truthy(uni_sid(sid)) && (!(local_sid(c, sid))))) {
      return std::pair<QConn, bool>{c, nullptr};
    } else {
      return std::pair<QConn, bool>{enqueue_send(put_stream(c, qtx::stream_append_tx(st, data, fin)), sid), true};
    }
  }
}

/// Earliest pending-call deadline.
// local
[[nodiscard]] int64_t pend_deadline(std::vector<QPend> ps, int64_t best) {
  if (al_list_empty(ps)) {
    return best;
  } else {
    return pend_deadline(al_tail(ps), dl_min(best, al_head(ps).deadline));
  }
}

/// Next timer deadline: loss, PTO, call deadlines, idle and handshake timeouts, close drain and linger.
// local
[[nodiscard]] int64_t next_deadline(QConn c) {
  const auto calls = pend_deadline(c.reads, pend_deadline(c.accepts, pend_deadline(c.readys, int64_t{-1})));
  const auto cr = c.close_req;
  return qtx::ku_next_deadline(
    c.state,
    c.client,
    calls,
    al_if(al_is_null(cr), [&]() { return int64_t{-1}; }, [&]() { return cr.deadline; }),
    c.linger,
    c.born,
    hs_timeout_ns(c),
    c.last_rx,
    c.cfg.idle_ms,
    pto_any(c),
    loss_deadline(c, int64_t{0}),
    loss_deadline(c, int64_t{1}),
    loss_deadline(c, int64_t{2})
  );
}

/// Timer expiry: time-threshold losses, PTO probes, prev-phase key expiry, idle and server handshake timeouts.
// local
[[nodiscard]] QConn on_timer(QConn c, int64_t now) {
  if (c.state >= int64_t{2}) {
    return c;
  } else {
    const auto c0 = expire_prev_ku(c, now);
    const auto c1 = detect_loss(
      detect_loss(detect_loss(c0, int64_t{0}, now), int64_t{1}, now),
      int64_t{2},
      now
    );
    const auto pto = pto_any(c1);
    const auto c2 = al_if(((pto >= int64_t{0}) && (pto <= now)), [&]() { return on_pto(c1); }, [&]() { return c1; });
    if (al_truthy(qtx::conn_idle_expired(
      now,
      c2.last_rx,
      c2.cfg.idle_ms,
      c2.client,
      c2.state,
      c2.born,
      hs_timeout_ns(c2)
    ))) {
      return qconn_with_state(c2, int64_t{3});
    } else {
      return c2;
    }
  }
}

/// Apply fatal errors and graceful close requests, notify the endpoint and set the linger deadline
/// (1 s for server connections sharing the listener socket, 3 s for clients owning their socket).
// local
// effects: (!io !actors)
[[nodiscard]] QConn check_close(QConn c, int64_t now) {
  const auto cr = c.close_req;
  const auto done_all = (al_is_null(c.sendq) && al_is_null(c.sp2.pending) && (sn_count(c.sp2.sent) == int64_t{0}));
  const auto c1 = [&]() -> AlVal {
    if ((c.err_code >= int64_t{0}) && (c.state < int64_t{2})) {
      return local_close(c, false, c.err_code, c.err_reason, now);
    } else if ((!al_is_null(cr)) &&
      (c.state < int64_t{2}) &&
      ((c.state == int64_t{0}) || al_truthy(done_all) || (cr.deadline <= now))) {
      return local_close(c, true, c.close_code, c.close_reason, now);
    } else {
      return c;
    }
  }();
  const auto done = (c1.state >= int64_t{2});
  const auto cr1 = c1.close_req;
  const auto c2 = [&]() -> AlVal {
    if ((!al_truthy(done)) || al_is_null(cr1)) {
      return c1;
    } else {
      (void)(al_send(cr1.reply, QRBool{cr1.tag, true}));
      return qconn_with_close_req(c1, nullptr);
    }
  }();
  const auto ep = c2.endpoint;
  if (al_truthy(done) && (c2.linger == int64_t{0})) {
    if (al_is_null(ep)) {
      (void)(nullptr);
    } else {
      (void)(al_send(ep, QConnDown{al_if((c2.state == int64_t{2}), [&]() { return al_list(c2.odcid); }, [&]() { return al_cons(c2.odcid, qcc::cids_local_list(c2.cids)); })}));
    }
    return qconn_with_linger(
      c2,
      al_fx_add(now, (al_truthy(c2.client) ? int64_t{3000000000LL} : int64_t{1000000000}))
    );
  } else {
    return c2;
  }
}

/// Tell the endpoint a server connection is ready to be accepted (once).
// local
// effects: !actors
[[nodiscard]] QConn announce(QConn c) {
  const auto ep = c.endpoint;
  if (al_truthy(c.announced) || (!(c.state == int64_t{1})) || al_is_null(ep)) {
    return c;
  } else {
    (void)(al_send(ep, QConnUp{al_self()}));
    return qconn_with_announced(c, true);
  }
}

/// Absorb further queued datagrams before flushing so one flush acknowledges a burst.
// local
// effects: (!io !actors)
[[nodiscard]] QConn drain_dgrams(QConn c, int64_t n) {
  if (n >= int64_t{32}) {
    return c;
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return c;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<QDgram>(xar_m)) {
        const auto d = xar_v->data;
        const auto ip = xar_v->ip;
        const auto port = xar_v->port;
        return drain_dgrams(on_dgram(c, d, ip, port, al_sys_time_ns()), al_fx_add(n, int64_t{1}));
      }
      if (const auto* xar_v = al_get_if<QDgrams>(xar_m)) {
        const auto ds = xar_v->items;
        return drain_dgrams(on_dgrams(c, ds, al_sys_time_ns()), al_fx_add(n, al_len(ds)));
      }
      return {};
    }
  }
}

/// Rebind the client UDP socket to a fresh ephemeral port and initiate RFC 9000 Section 9 active
/// migration: refuse if peer sent disable_active_migration (0x0c) or no unused spare peer CID exists
/// (Section 9.5), rotate DCID, retire the old CID, and send a padded PATH_CHALLENGE awaiting response.
// local
// effects: (!io !actors)
[[nodiscard]] std::pair<QConn, bool> api_migrate(QConn c) {
  const auto ok = al_and(
    c.client,
    [&]() -> AlVal {
      return ((c.state == int64_t{1}) && (!al_truthy(qflow_peer_no_mig(c.flow))));
    }
  );
  const auto popped = al_if(al_truthy(ok), [&]() { return qcc::cids_pop_peer(c.cids); }, [&]() { return nullptr; });
  const auto b = al_if(al_is_null(popped), [&]() { return nullptr; }, [&]() { return qtx::bind_any_udp(c.ip); });
  if (al_is_null(popped) || al_is_null(b)) {
    return std::pair<QConn, bool>{c, nullptr};
  } else {
    const auto nfd = al_head(b);
    const auto me = al_self();
    const auto nrd = al_spawn([=]() -> AlVal {
      return reader_start(nfd, me);
    }, nullptr);
    [[maybe_unused]] const auto _m = al_monitor(nrd);
    const auto old_rd = c.rd;
    [[maybe_unused]] const auto _cl = al_if(al_is_null(old_rd), [&]() { return true; }, [&]() { return qtx::close_after_reader_generic(old_rd, c.fd); });
    const auto nt = qcc::path_next_token(c.path, c.ip, c.port);
    const auto p1 = qcc::path_record_client_chal(al_head(nt), al_tail(nt), al_sys_time_ns());
    const auto c1 = qconn_with_dcid(
      qconn_with_cids(
        qconn_with_path(qconn_with_rd(qconn_with_fd(c, nfd), nrd), p1),
        al_head(popped)
      ),
      al_tail(al_tail(popped))
    );
    const auto c2 = queue_frame(
      queue_frame(c1, int64_t{2}, FPathChallenge{al_tail(nt)}),
      int64_t{2},
      FRetireConnId{al_head(al_tail(popped))}
    );
    return std::pair<QConn, bool>{c2, true};
  }
}

/// Synchronize newly issued or retired local CIDs with the endpoint's routing table before flushing.
// local
// effects: !actors
[[nodiscard]] QConn sync_ep_cids(QConn c) {
  const auto ep = c.endpoint;
  const auto cs = c.cids;
  if (al_is_null(ep) ||
    (al_is_null(qcc::qcids_ep_reg(cs)) && al_is_null(qcc::qcids_ep_unreg(cs)))) {
    return c;
  } else {
    if (al_is_null(qcc::qcids_ep_reg(cs))) {
      (void)(nullptr);
    } else {
      (void)(al_send(ep, QRegCids{al_self(), qcc::qcids_ep_reg(cs)}));
    }
    if (al_is_null(qcc::qcids_ep_unreg(cs))) {
      (void)(nullptr);
    } else {
      (void)(al_send(ep, QConnDown{qcc::qcids_ep_unreg(cs)}));
    }
    return qconn_with_cids(c, qcc::cids_clear_ep(cs));
  }
}

/// Answer every pending call before the connection actor exits, deterministically wipe all 1-RTT SecretSlots,
/// and close client reader/socket if owned.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym conn_exit(QConn c) {
  (void)(qtx::sku_wipe_bang(c.ku));
  (void)(service(c, al_fx_add(al_sys_time_ns(), int64_t{1000000000000000LL})));
  {
    const auto rd = c.rd;
    if (al_truthy(c.client) && (!al_is_null(rd))) {
      (void)(qtx::close_after_reader_generic(rd, c.fd));
    }
  }
  return al_sym("closed");
}

/// Advance transmission and timers before handling a message already dequeued by the send batcher.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym conn_step_next(QConn c, std::optional<QMsg> next) {
  const auto now = al_sys_time_ns();
  const auto c1 = sync_ep_cids(check_close(c, now));
  const auto c2 = announce(flush(c1, now));
  const auto c3 = service(c2, now);
  if ((c3.state >= int64_t{2}) && (c3.linger > int64_t{0}) && (now >= c3.linger)) {
    return conn_exit(c3);
  } else if (al_is_null(next)) {
    return conn_loop(c3);
  } else {
    return conn_on_msg(c3, (*next));
  }
}

/// Run the normal connection progress step when no message has yet been dequeued.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym conn_step(QConn c) {
  return conn_step_next(c, std::nullopt);
}

/// Initiate an RFC 9001 Section 6.2 self-initiated Key Update when allowed; returns (conn . ok).
// local
[[nodiscard]] std::pair<QConn, bool> api_key_update(QConn c) {
  if ((c.state == int64_t{1}) && al_truthy(qtx::sku_can_initiate(c.ku, c.sp2.largest_acked))) {
    return std::pair<QConn, bool>{queue_frame(rotate_tx_keys(c), int64_t{2}, FPing{}), true};
  } else {
    return std::pair<QConn, bool>{c, nullptr};
  }
}

/// Append a waiter for reply/tag on sid that expires tmo ms from now (rpc t answers with QRRpc).
// local
// effects: !io
[[nodiscard]] std::vector<QPend> park(std::vector<QPend> ps, AlPid<QReply> reply, int64_t tag, int64_t sid, int64_t tmo, bool rpc) {
  return al_append(ps, al_list(make_qpend(reply, tag, sid, deadline_after(al_sys_time_ns(), tmo), rpc)));
}

/// Handle QRecv on the fast path: reply immediately if data/EOF/error is already buffered, else park.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym handle_recv(QConn c, AlPid<QReply> reply, int64_t tag, int64_t sid, int64_t tmo) {
  const auto r = read_ready(c, sid);
  const auto st = r.status;
  if (st == int64_t{1}) {
    (void)(al_send(reply, QRData{tag, r.data, al_truthy(r.fin), true}));
    const auto c1 = r.c;
    if (al_is_null(c1.sp2.pending)) {
      return conn_loop(c1);
    } else {
      return conn_step(c1);
    }
  } else if (st == int64_t{2}) {
    (void)(al_send(reply, QRData{tag, "", false, false}));
    return conn_loop(c);
  } else if (tmo <= int64_t{0}) {
    (void)(al_send(reply, QRData{tag, "", false, true}));
    return conn_loop(c);
  } else {
    return conn_loop(qconn_with_reads(c, park(c.reads, reply, tag, sid, tmo, false)));
  }
}

/// Queue an RPC's final write and park its reader, or report that the stream cannot send.
// local
// effects: (!io !actors)
[[nodiscard]] QConn queue_rpc(QConn c, AlPid<QReply> reply, int64_t tag, int64_t sid, std::string data, int64_t tmo) {
  const auto r = al_if((sid < int64_t{0}), [&]() { return al_cons(c, nullptr); }, [&]() { return api_send(c, sid, data, true); });
  const auto c1 = al_head(r);
  if (al_truthy(al_tail(r))) {
    return qconn_with_reads(c1, park(c1.reads, reply, tag, sid, tmo, true));
  } else {
    (void)(al_send(reply, QRRpc{tag, sid, "", false, false}));
    return c1;
  }
}

/// Open a stream unless gated and GOAWAY has frozen opens; returns (conn . sid or -1).
// local
[[nodiscard]] std::pair<QConn, int64_t> gated_open(QConn c, bool bidi, bool gated) {
  if (gated && (c.app_goaway >= int64_t{0})) {
    return std::pair<QConn, int64_t>{c, int64_t{-1}};
  } else {
    return api_open(c, bidi);
  }
}

/// Open a stream and buffer data (and FIN) on it, replying with its id or -1.
// local
// effects: !actors
[[nodiscard]] QConn open_send(QConn c, AlPid<QReply> reply, int64_t tag, bool bidi, std::string data, bool fin, bool gated) {
  const auto ro = gated_open(c, bidi, gated);
  const auto rs = al_if((al_tail(ro) < int64_t{0}), [&]() { return al_cons(al_head(ro), nullptr); }, [&]() { return api_send(al_head(ro), al_tail(ro), data, fin); });
  (void)(al_send(reply, QRInt{tag, al_if(al_truthy(al_tail(rs)), [&]() { return al_tail(ro); }, [&]() { return int64_t{-1}; })}));
  return al_head(rs);
}

/// Apply a stream write command as (conn . bytes written), or nil for any other message; a multiplexed RPC
/// allocates its bidirectional stream unless GOAWAY has frozen opens.
// local
// effects: (!io !actors)
[[nodiscard]] std::optional<std::pair<QConn, int64_t>> write_msg(QConn c, QMsg msg) {
  const auto xar_m = msg;
  if (const auto* xar_v = std::get_if<QSendAsync>(&xar_m)) {
    const auto sid = xar_v->sid;
    const auto data = xar_v->data;
    const auto fin = xar_v->fin;
    return al_cons(al_head(api_send(c, sid, data, al_truthy(fin))), al_len(data));
  }
  if (const auto* xar_v = std::get_if<QSendPart>(&xar_m)) {
    const auto sid = xar_v->sid;
    const auto data = xar_v->data;
    return al_cons(al_head(api_send(c, sid, data, false)), al_len(data));
  }
  if (const auto* xar_v = std::get_if<QOpenSendRecv>(&xar_m)) {
    const auto reply = xar_v->reply;
    const auto tag = xar_v->tag;
    const auto data = xar_v->data;
    const auto tmo = xar_v->tmo;
    const auto r = gated_open(c, true, true);
    return al_cons(queue_rpc(al_head(r), reply, tag, al_tail(r), data, tmo), al_len(data));
  }
  if (const auto* xar_v = std::get_if<QSendRecv>(&xar_m)) {
    const auto reply = xar_v->reply;
    const auto tag = xar_v->tag;
    const auto sid = xar_v->sid;
    const auto data = xar_v->data;
    const auto tmo = xar_v->tmo;
    return al_cons(queue_rpc(c, reply, tag, sid, data, tmo), al_len(data));
  }
  return std::nullopt;
}

/// Gather at most 16 slab-sized writes without waiting (a larger write ends the burst). Process received
/// datagrams before servicing readers, so DATA already dequeued can satisfy a read whose deadline fell during the burst.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym conn_send_burst(QConn c, int64_t left) {
  if (left <= int64_t{0}) {
    return conn_step(c);
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return conn_step(c);
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<QDgram>(xar_m)) {
        const auto d = xar_v->data;
        const auto ip = xar_v->ip;
        const auto port = xar_v->port;
        return conn_step(drain_dgrams(on_dgram(c, d, ip, port, al_sys_time_ns()), int64_t{0}));
      }
      if (const auto* xar_v = al_get_if<QDgrams>(xar_m)) {
        const auto ds = xar_v->items;
        return conn_step(drain_dgrams(on_dgrams(c, ds, al_sys_time_ns()), int64_t{0}));
      }
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        return conn_step(c);
      }
      const auto next = xar_m;
      const auto w = write_msg(c, next);
      if (al_is_null(w)) {
        return conn_step_next(c, next);
      } else {
        return conn_send_burst(
          al_head(w),
          al_if((al_tail(w) > int64_t{3600}), [&]() { return int64_t{0}; }, [&]() { return al_fx_sub(left, int64_t{1}); })
        );
      }
    }
  }
}

/// Wait for the first message or timer before starting another connection turn.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym conn_loop(QConn c) {
  const auto dl = next_deadline(c);
  const auto ms = [&]() -> AlVal {
    if (dl < int64_t{0}) {
      return int64_t{60000};
    } else {
      return imax(
        int64_t{0},
        imin(
          int64_t{60000},
          al_fx_div(al_fx_add(al_fx_sub(dl, al_sys_time_ns()), int64_t{999999}), int64_t{1000000})
        )
      );
    }
  }();
  const auto xar_msg = al_recv_timeout(ms); // recv-match
  if (al_is_null(xar_msg)) {
    return conn_step(on_timer(c, al_sys_time_ns()));
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (al_is_pair(xar_m) &&
      al_eq(al_head(xar_m), al_sym("down")) &&
      (al_is_pair(al_tail(xar_m)) &&
        (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
      return conn_loop(c);
    }
    const auto msg = xar_m;
    return conn_on_msg(c, msg);
  }
}

/// Enforce absolute handshake deadline even during continuous datagram traffic.
// local
[[nodiscard]] QConn check_hs_deadline(QConn c, int64_t now) {
  if ((!al_truthy(c.client)) &&
    (c.state == int64_t{0}) &&
    al_truthy(qtx::conn_idle_expired(
      now,
      c.last_rx,
      c.cfg.idle_ms,
      nullptr,
      int64_t{0},
      c.born,
      hs_timeout_ns(c)
    ))) {
    return qconn_with_state(c, int64_t{3});
  } else {
    return c;
  }
}

/// Dispatch one connection command or network datagram, preserving the per-stream send order.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym conn_on_msg(QConn c, QMsg msg) {
  const auto xar_m = msg;
  if (const auto* xar_v = std::get_if<QDgram>(&xar_m)) {
    const auto d = xar_v->data;
    const auto ip = xar_v->ip;
    const auto port = xar_v->port;
    const auto now = al_sys_time_ns();
    return conn_step(check_hs_deadline(drain_dgrams(on_dgram(c, d, ip, port, now), int64_t{0}), now));
  }
  if (const auto* xar_v = std::get_if<QDgrams>(&xar_m)) {
    const auto ds = xar_v->items;
    const auto now = al_sys_time_ns();
    return conn_step(check_hs_deadline(drain_dgrams(on_dgrams(c, ds, now), int64_t{0}), now));
  }
  if (const auto* xar_v = std::get_if<QOpen>(&xar_m)) {
    const auto reply = xar_v->reply;
    const auto tag = xar_v->tag;
    const auto bidi = xar_v->bidi;
    const auto r = api_open(c, al_truthy(bidi));
    (void)(al_send(reply, QRInt{tag, al_tail(r)}));
    return conn_loop(al_head(r));
  }
  if (const auto* xar_v = std::get_if<QSend>(&xar_m)) {
    const auto reply = xar_v->reply;
    const auto tag = xar_v->tag;
    const auto sid = xar_v->sid;
    const auto data = xar_v->data;
    const auto fin = xar_v->fin;
    const auto r = api_send(c, sid, data, al_truthy(fin));
    (void)(al_send(reply, QRBool{tag, al_truthy(al_tail(r))}));
    return conn_step(al_head(r));
  }
  if (const auto* xar_v = std::get_if<QSendPart>(&xar_m)) {
    const auto sid = xar_v->sid;
    const auto data = xar_v->data;
    return conn_loop(al_head(api_send(c, sid, data, false)));
  }
  if (const auto* xar_v = std::get_if<QOpenSend>(&xar_m)) {
    const auto reply = xar_v->reply;
    const auto tag = xar_v->tag;
    const auto bidi = xar_v->bidi;
    const auto data = xar_v->data;
    const auto fin = xar_v->fin;
    return conn_step(open_send(c, reply, tag, al_truthy(bidi), data, al_truthy(fin), false));
  }
  if (const auto* xar_v = std::get_if<QOpenBuf>(&xar_m)) {
    const auto reply = xar_v->reply;
    const auto tag = xar_v->tag;
    const auto data = xar_v->data;
    return conn_loop(open_send(c, reply, tag, true, data, false, true));
  }
  if (const auto* xar_v = std::get_if<QSetGoaway>(&xar_m)) {
    const auto reply = xar_v->reply;
    const auto tag = xar_v->tag;
    const auto id = xar_v->id;
    (void)(al_send(reply, QRBool{tag, true}));
    return conn_loop(qconn_with_app_goaway(c, id));
  }
  if (const auto* xar_v = std::get_if<QRecv>(&xar_m)) {
    const auto reply = xar_v->reply;
    const auto tag = xar_v->tag;
    const auto sid = xar_v->sid;
    const auto tmo = xar_v->tmo;
    return handle_recv(c, reply, tag, sid, tmo);
  }
  if (const auto* xar_v = std::get_if<QReset>(&xar_m)) {
    const auto reply = xar_v->reply;
    const auto tag = xar_v->tag;
    const auto sid = xar_v->sid;
    const auto code = xar_v->code;
    const auto ok = ((c.state == int64_t{1}) &&
      al_has(c.streams, sid) &&
      (!(al_truthy(uni_sid(sid)) && (!(local_sid(c, sid))))));
    (void)(al_send(reply, QRBool{tag, al_truthy(ok)}));
    return conn_step(al_if(al_truthy(ok), [&]() { return reset_local(c, sid, code); }, [&]() { return c; }));
  }
  if (const auto* xar_v = std::get_if<QAbort>(&xar_m)) {
    const auto sid = xar_v->sid;
    const auto code = xar_v->code;
    return conn_step(abort_stream(c, sid, code));
  }
  if (const auto* xar_v = std::get_if<QAcceptStream>(&xar_m)) {
    const auto reply = xar_v->reply;
    const auto tag = xar_v->tag;
    const auto tmo = xar_v->tmo;
    const auto ns = c.new_streams;
    if (!al_is_null(ns)) {
      (void)(al_send(reply, QRInt{tag, al_head(ns)}));
      return conn_loop(qconn_with_new_streams(c, al_tail(ns)));
    } else {
      return conn_step(qconn_with_accepts(c, park(c.accepts, reply, tag, int64_t{-1}, tmo, false)));
    }
  }
  if (const auto* xar_v = std::get_if<QAcceptStreamData>(&xar_m)) {
    const auto reply = xar_v->reply;
    const auto tag = xar_v->tag;
    const auto tmo = xar_v->tmo;
    const auto ns = c.new_streams;
    if (!al_is_null(ns)) {
      const auto c1 = deliver_accept(
        qconn_with_new_streams(c, al_tail(ns)),
        make_qpend(reply, tag, int64_t{-1}, int64_t{0}, true),
        al_head(ns)
      );
      if (al_is_null(c1.sp2.pending)) {
        return conn_loop(c1);
      } else {
        return conn_step(c1);
      }
    } else {
      return conn_loop(qconn_with_accepts(c, park(c.accepts, reply, tag, int64_t{-1}, tmo, true)));
    }
  }
  if (const auto* xar_v = std::get_if<QWaitReady>(&xar_m)) {
    const auto reply = xar_v->reply;
    const auto tag = xar_v->tag;
    const auto tmo = xar_v->tmo;
    return conn_step(qconn_with_readys(c, park(c.readys, reply, tag, int64_t{-1}, tmo, false)));
  }
  if (const auto* xar_v = std::get_if<QClose>(&xar_m)) {
    const auto reply = xar_v->reply;
    const auto tag = xar_v->tag;
    const auto code = xar_v->code;
    const auto reason = xar_v->reason;
    if ((c.state >= int64_t{2}) || (!al_is_null(c.close_req))) {
      (void)(al_send(reply, QRBool{tag, true}));
      return conn_step(c);
    } else {
      return conn_step(
        qconn_with_close_reason(
          qconn_with_close_code(
            qconn_with_close_req(
              c,
              make_qpend(
                reply,
                tag,
                int64_t{-1},
                deadline_after(al_sys_time_ns(), int64_t{2000}),
                nullptr
              )
            ),
            code
          ),
          reason
        )
      );
    }
  }
  if (const auto* xar_v = std::get_if<QMigrate>(&xar_m)) {
    const auto reply = xar_v->reply;
    const auto tag = xar_v->tag;
    const auto r = api_migrate(c);
    (void)(al_send(reply, QRBool{tag, al_truthy(al_tail(r))}));
    return conn_step(al_head(r));
  }
  if (const auto* xar_v = std::get_if<QKeyUpdate>(&xar_m)) {
    const auto reply = xar_v->reply;
    const auto tag = xar_v->tag;
    const auto r = api_key_update(c);
    (void)(al_send(reply, QRBool{tag, al_truthy(al_tail(r))}));
    return conn_step(al_head(r));
  }
  if (const auto* xar_v = std::get_if<QKuInfo>(&xar_m)) {
    const auto reply = xar_v->reply;
    const auto tag = xar_v->tag;
    const auto ku = c.ku;
    (void)(al_send(reply, QRPair{tag, qtx::qslotku_tx_phase(ku), qtx::qslotku_updates(ku)}));
    return conn_loop(c);
  }
  if (const auto* xar_v = std::get_if<QGsoInfo>(&xar_m)) {
    const auto reply = xar_v->reply;
    const auto tag = xar_v->tag;
    const auto g = c.gso;
    (void)(al_send(reply, QRPair{tag, qtx::qgso_bursts(g), qtx::qgso_pkts(g)}));
    return conn_loop(c);
  }
  if (const auto* xar_v = std::get_if<QInfo>(&xar_m)) {
    const auto reply = xar_v->reply;
    const auto tag = xar_v->tag;
    (void)(al_send(reply, QRInfo{tag, stats_of(c)}));
    return conn_loop(c);
  }
  const auto w = write_msg(c, msg);
  if (al_is_null(w)) {
    return conn_loop(c);
  } else {
    return conn_send_burst(al_head(w), ((al_tail(w) > int64_t{3600}) ? int64_t{0} : int64_t{15}));
  }
}

/// Send pre-chunked datagram sublists to target as QDgram / QDgrams messages.
// local
// effects: !actors
[[nodiscard]] bool send_chunk_list(AlPid<QMsg> target, std::vector<std::vector<std::pair<std::string, std::pair<std::string, std::vector<int64_t>>>>> cs) {
  if (al_list_empty(cs)) {
    return true;
  } else {
    const auto g = al_head(cs);
    if (al_is_null(al_tail(g))) {
      const auto x = al_head(g);
      (void)(al_send(target, QDgram{al_head(x), al_head(al_tail(x)), al_head(al_tail(al_tail(x)))}));
    } else {
      (void)(al_send(target, QDgrams{g}));
    }
    return send_chunk_list(target, al_tail(cs));
  }
}

/// Forward batched datagrams from the UDP socket via UDP_GRO or recvmmsg(2) until owner exits.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym reader_loop(int64_t fd, AlPid<QMsg> target, bool gro) {
  const auto batch = qtx::recv_dgram_batch(fd, gro);
  if (al_is_null(batch)) {
    (void)(nullptr);
  } else {
    (void)(send_chunk_list(target, qtx::chunk_dgrams(batch)));
  }
  const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
  if (al_is_null(xar_msg)) {
    return reader_loop(fd, target, gro);
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (al_is_pair(xar_m) &&
      al_eq(al_head(xar_m), al_sym("down")) &&
      (al_is_pair(al_tail(xar_m)) &&
        (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
      return al_sym("owner-down");
    }
    return {};
  }
}

/// Reader actor entry: monitor the owner and enable UDP_GRO when supported by the kernel.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym reader_start(int64_t fd, AlPid<QMsg> target) {
  const auto gro = acr_net::acr_udp_set_gro(fd, true);
  (void)(al_monitor(target));
  return reader_loop(fd, target, al_truthy(gro));
}

/// Client connection actor: own the UDP socket and reader, run the connection (conn-exit closes socket/reader).
// local
// effects: (!io !actors)
[[nodiscard]] AlSym client_actor(int64_t fd, std::string ip, int64_t port, QuicConfig cfg, std::string seed, int64_t cipher_pref) {
  const auto me = al_self();
  const auto rd = al_spawn([=]() -> AlVal {
    return reader_start(fd, me);
  }, nullptr);
  [[maybe_unused]] const auto _m = al_monitor(rd);
  const auto dcid = al_sub(seed_bytes(seed, "dcid"), int64_t{0}, int64_t{8});
  const auto scid = al_sub(seed_bytes(seed, "scid"), int64_t{0}, int64_t{8});
  const auto c = new_conn(
    true,
    fd,
    ip,
    port,
    dcid,
    scid,
    dcid,
    cfg,
    seed,
    al_sys_time_ns(),
    std::nullopt,
    cipher_pref,
    false,
    rd
  );
  return conn_step(client_start(c));
}

/// Server connection actor: created by the endpoint for a new client Initial.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym server_actor(int64_t fd, std::string ip, int64_t port, std::string peer_scid, std::string odcid, std::string scid, QuicConfig cfg, std::string seed, AlPid<QMsg> ep, int64_t cipher_pref, bool no_mig) {
  return conn_loop(
    new_conn(
      false,
      fd,
      ip,
      port,
      peer_scid,
      scid,
      odcid,
      cfg,
      seed,
      al_sys_time_ns(),
      ep,
      cipher_pref,
      no_mig,
      std::nullopt
    )
  );
}

/// True when any frame is a non-empty CRYPTO frame.
// local
[[nodiscard]] bool has_crypto(std::vector<QFrame> fs) {
  if (al_list_empty(fs)) {
    return false;
  } else {
    const auto xar_m = al_head(fs);
    if (const auto* xar_v = al_get_if<FCrypto>(xar_m)) {
      const auto d = xar_v->data;
      if (al_len(d) > int64_t{0}) {
        return true;
      } else {
        return has_crypto(al_tail(fs));
      }
    }
    return has_crypto(al_tail(fs));
  }
}

/// True when a new connection's first packet authenticates under RFC 9001 AES-128-GCM Initial keys
/// of its DCID and carries CRYPTO data; checked before any actor or routing entry exists.
// local
[[nodiscard]] bool initial_ok(std::string d, QHdr h) {
  const auto k = quic_derive_aes128_keys(al_head(quic_initial_secrets(h.dcid)));
  const auto up = quic_unprotect(d, h, k, int64_t{-1});
  const auto fs = al_if(al_is_null(up), [&]() { return nullptr; }, [&]() { return quic_decode_frames(up.payload); });
  return ((!al_list_empty(fs)) && has_crypto(fs));
}

/// Route a datagram to its connection, or create a server connection for a new Initial only after
/// the packet authenticated (junk never allocates an actor or a routing entry).
// local
// effects: (!io !actors !fs-ro)
[[nodiscard]] QEp ep_route(QEp ep, std::string d, std::string ip, int64_t port) {
  const auto dcid = dgram_dcid(d);
  const auto conns = ep.conns;
  if (al_has(conns, dcid)) {
    (void)(al_send(al_get(conns, dcid), QDgram{d, ip, port}));
    return ep;
  } else if ((!al_is_null(ep.stopping)) ||
    (al_len(d) < int64_t{1200}) ||
    (al_len(ep.live) >= max_server_conns())) {
    return ep;
  } else {
    const auto h = quic_parse_header(d, int64_t{8});
    if (al_is_null(h) ||
      (!al_truthy(h.long_)) ||
      (!(h.ptype == int64_t{0})) ||
      (al_len(h.dcid) < int64_t{8}) ||
      (!(initial_ok(d, (*h))))) {
      return ep;
    } else {
      const auto seed = random_seed();
      const auto scid = al_sub(seed_bytes(seed, "scid"), int64_t{0}, int64_t{8});
      const auto me = al_self();
      const auto fd = ep.fd;
      const auto cfg = ep.cfg;
      const auto cp = ep.cipher_pref;
      const auto nm = ep.no_mig;
      const auto pscid = h.scid;
      const auto pid = al_spawn([=]() -> AlVal {
        return server_actor(fd, ip, port, pscid, dcid, scid, cfg, seed, me, cp, al_truthy(nm));
      }, nullptr);
      (void)(al_monitor(pid));
      (void)(al_send(pid, QDgram{d, ip, port}));
      return qep_with_live(
        qep_with_conns(ep, al_put(al_put(conns, dcid, pid), scid, pid)),
        al_put(ep.live, pid, int64_t{1})
      );
    }
  }
}

/// Send the datagrams gathered for connection cur (if any) as 4 KiB-slab-friendly QDgrams messages.
// local
// effects: !actors
[[nodiscard]] bool route_flush(std::optional<AlPid<QMsg>> cur, std::vector<std::pair<std::string, std::pair<std::string, std::vector<int64_t>>>> acc) {
  if (al_is_null(cur)) {
    return false;
  } else {
    return send_chunk_list((*cur), qtx::chunk_dgrams(al_reverse(acc)));
  }
}

/// Route a batch of datagrams returned by udp-recv-batch/acr-udp-recv-gro, coalescing consecutive
/// datagrams targeting the same connection pid.
// local
// effects: (!io !actors !fs-ro)
[[nodiscard]] QEp ep_route_run(QEp ep, std::vector<std::pair<std::string, std::pair<std::string, std::vector<int64_t>>>> ds, std::optional<AlPid<QMsg>> cur, std::vector<std::pair<std::string, std::pair<std::string, std::vector<int64_t>>>> acc) {
  if (al_list_empty(ds)) {
    (void)(route_flush(cur, acc));
    return ep;
  } else {
    const auto it = al_head(ds);
    const auto conns = ep.conns;
    const auto p = al_map_get_or(conns, dgram_dcid(al_head(it)), nullptr);
    if ((!al_is_null(p)) && al_equal(p, cur)) {
      return ep_route_run(ep, al_tail(ds), cur, al_cons(it, acc));
    } else if (!al_is_null(p)) {
      (void)(route_flush(cur, acc));
      return ep_route_run(
        ep,
        al_tail(ds),
        p,
        std::vector<std::pair<std::string, std::pair<std::string, std::vector<int64_t>>>>{it}
      );
    } else {
      (void)(route_flush(cur, acc));
      return ep_route_run(
        ep_route(ep, al_head(it), al_head(al_tail(it)), al_head(al_tail(al_tail(it)))),
        al_tail(ds),
        std::nullopt,
        {}
      );
    }
  }
}

/// A server connection actor exited: forget it, remove it from the ready queue and drop its routing keys.
// local
[[nodiscard]] QEp ep_down(QEp ep, AlPid<QMsg> p) {
  const auto conns = ep.conns;
  const auto live = ep.live;
  return qep_with_ready(
    qep_with_live(
      qep_with_conns(
        ep,
        map_del_keys(conns, map_keys_for(conns, al_map_keys(conns), p, nullptr))
      ),
      al_if(al_has(live, p), [&]() { return al_del(live, p); }, [&]() { return live; })
    ),
    list_drop_eq(ep.ready, p, nullptr)
  );
}

/// Match ready connections with accept waiters and expire waiters.
// local
// effects: !actors
[[nodiscard]] QEp ep_service(QEp ep, std::vector<QPend> ws, std::vector<QPend> keep, int64_t now) {
  if (al_list_empty(ws)) {
    return qep_with_waiters(ep, al_reverse(keep));
  } else {
    const auto w = al_head(ws);
    const auto rd = ep.ready;
    if ((!al_is_null(rd)) || (w.deadline <= now)) {
      (void)(al_send(w.reply, QRConn{w.tag, al_if(al_is_null(rd), [&]() { return nullptr; }, [&]() { return al_head(rd); })}));
      return ep_service(
        al_if(al_is_null(rd), [&]() { return ep; }, [&]() { return qep_with_ready(ep, al_tail(rd)); }),
        al_tail(ws),
        keep,
        now
      );
    } else {
      return ep_service(ep, al_tail(ws), al_cons(w, keep), now);
    }
  }
}

/// Endpoint event loop (message arms re-read the clock after waking); after QStop it waits for every server connection actor to exit, force-killing
/// lingering ones at each soft deadline (up to 10 rounds of 2 s), and closes the shared socket only
/// once every connection actor and the reader confirmed their exit with :DOWN.
// local
// effects: (!io !actors !fs-ro)
[[nodiscard]] AlSym ep_loop(QEp ep, AlPid<QMsg> rd) {
  const auto now = al_sys_time_ns();
  const auto st = ep.stopping;
  const auto dl = dl_min(
    pend_deadline(ep.waiters, int64_t{-1}),
    al_if(al_is_null(st), [&]() { return int64_t{-1}; }, [&]() { return st.deadline; })
  );
  const auto ms = [&]() -> AlVal {
    if (dl < int64_t{0}) {
      return int64_t{60000};
    } else {
      return imax(
        int64_t{0},
        imin(
          int64_t{60000},
          al_fx_div(al_fx_add(al_fx_sub(dl, now), int64_t{999999}), int64_t{1000000})
        )
      );
    }
  }();
  if ((!al_is_null(st)) &&
    ((al_len(ep.live) == int64_t{0}) || ((st.deadline <= now) && (ep.kills >= int64_t{10})))) {
    const auto clean = al_and(
      (al_len(ep.live) == int64_t{0}),
      [&]() -> AlVal {
        return qtx::stop_reader_generic(rd, int64_t{10});
      }
    );
    if (al_truthy(clean)) {
      (void)(acr_net::acr_udp_close(ep.fd));
    }
    (void)(ep_service(
      qep_with_ready(ep, nullptr),
      ep.waiters,
      {},
      al_fx_add(now, int64_t{1000000000000000LL})
    ));
    (void)(al_send(st.reply, QRBool{st.tag, al_truthy(clean)}));
    return al_sym("stopped");
  } else if ((!al_is_null(st)) && (st.deadline <= now)) {
    (void)(qtx::kill_all_generic(al_map_keys(ep.live)));
    return ep_loop(
      qep_with_kills(
        qep_with_stopping(
          ep,
          make_qpend(st.reply, st.tag, int64_t{-1}, deadline_after(now, int64_t{2000}), nullptr)
        ),
        al_fx_add(ep.kills, int64_t{1})
      ),
      rd
    );
  } else {
    const auto xar_msg = al_recv_timeout(ms); // recv-match
    if (al_is_null(xar_msg)) {
      return ep_loop(ep_service(ep, ep.waiters, {}, al_sys_time_ns()), rd);
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<QDgram>(xar_m)) {
        const auto d = xar_v->data;
        const auto ip = xar_v->ip;
        const auto port = xar_v->port;
        return ep_loop(ep_route(ep, d, ip, port), rd);
      }
      if (const auto* xar_v = al_get_if<QDgrams>(xar_m)) {
        const auto ds = xar_v->items;
        return ep_loop(ep_route_run(ep, ds, std::nullopt, {}), rd);
      }
      if (const auto* xar_v = al_get_if<QConnUp>(xar_m)) {
        const auto p = xar_v->conn;
        return ep_loop(
          ep_service(
            qep_with_ready(ep, al_append(ep.ready, al_list(p))),
            ep.waiters,
            {},
            al_sys_time_ns()
          ),
          rd
        );
      }
      if (const auto* xar_v = al_get_if<QConnDown>(xar_m)) {
        const auto cids = xar_v->cids;
        return ep_loop(qep_with_conns(ep, map_del_keys(ep.conns, cids)), rd);
      }
      if (const auto* xar_v = al_get_if<QRegCids>(xar_m)) {
        const auto p = xar_v->conn;
        const auto cids = xar_v->cids;
        return ep_loop(
          al_if(al_has(ep.live, p), [&]() { return qep_with_conns(ep, map_put_val(ep.conns, cids, p)); }, [&]() { return ep; }),
          rd
        );
      }
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        return ep_loop(ep_down(ep, p), rd);
      }
      if (const auto* xar_v = al_get_if<QInfo>(xar_m)) {
        const auto reply = xar_v->reply;
        const auto tag = xar_v->tag;
        (void)(al_send(reply, QRInt{tag, al_len(ep.live)}));
        return ep_loop(ep, rd);
      }
      if (const auto* xar_v = al_get_if<QAccept>(xar_m)) {
        const auto reply = xar_v->reply;
        const auto tag = xar_v->tag;
        const auto tmo = xar_v->tmo;
        return ep_loop(
          ep_service(
            ep,
            park(ep.waiters, reply, tag, int64_t{-1}, tmo, false),
            {},
            al_sys_time_ns()
          ),
          rd
        );
      }
      if (const auto* xar_v = al_get_if<QStop>(xar_m)) {
        const auto reply = xar_v->reply;
        const auto tag = xar_v->tag;
        if (!al_is_null(ep.stopping)) {
          (void)(al_send(reply, QRBool{tag, false}));
          return ep_loop(ep, rd);
        } else {
          (void)(qtx::close_all_generic(
            al_map_keys(ep.live),
            nullptr,
            QClose{al_self(), int64_t{0}, int64_t{0}, "listener closed"}
          ));
          return ep_loop(
            qep_with_stopping(
              ep,
              make_qpend(
                reply,
                tag,
                int64_t{-1},
                deadline_after(al_sys_time_ns(), int64_t{3000}),
                nullptr
              )
            ),
            rd
          );
        }
      }
      return ep_loop(ep, rd);
    }
  }
}

/// Endpoint actor entry: spawn the socket reader, then serve.
// local
// effects: (!io !actors !fs-ro)
[[nodiscard]] AlSym ep_start(int64_t fd, int64_t port, QuicConfig cfg, int64_t cipher_pref, bool no_mig) {
  const auto me = al_self();
  const auto rd = al_spawn([=]() -> AlVal {
    return reader_start(fd, me);
  }, nullptr);
  (void)(al_monitor(rd));
  return ep_loop(
    make_qep(
      fd,
      port,
      cfg,
      AlMap{},
      AlMap{},
      nullptr,
      nullptr,
      nullptr,
      int64_t{0},
      cipher_pref,
      no_mig
    ),
    rd
  );
}

/// Bind a UDP socket on host:port and start a QUIC listener with optional cipher preference and disable_active_migration.
// local
// effects: (!io !actors !fs-ro)
[[nodiscard]] std::optional<QuicListener> listen_opts(std::string host, int64_t port, QuicConfig cfg, int64_t cipher_pref, bool no_mig) {
  const auto b = acr_net::acr_udp_bind_opt(host, port);
  if (al_is_null(b)) {
    return std::nullopt;
  } else {
    const auto fd = al_head(b);
    const auto p = al_tail(b);
    const auto pid = al_spawn([=]() -> AlVal {
      return ep_start(fd, p, cfg, cipher_pref, no_mig);
    }, nullptr);
    return make_quiclistener(pid, p, fd);
  }
}

/// Bind a UDP socket on host:port and start a QUIC listener with an optional cipher preference OR qc/kex-* bits.
// effects: (!io !actors !fs-ro)
[[nodiscard]] std::optional<QuicListener> quic_listen_cipher(std::string host, int64_t port, QuicConfig cfg, int64_t cipher_pref) {
  return listen_opts(host, port, cfg, cipher_pref, false);
}

/// Bind a UDP socket on host:port and start a QUIC listener advertising disable_active_migration (0x0c).
// effects: (!io !actors !fs-ro)
[[nodiscard]] std::optional<QuicListener> quic_listen_no_mig(std::string host, int64_t port, QuicConfig cfg) {
  return listen_opts(host, port, cfg, int64_t{0}, true);
}

/// Bind a UDP socket on host:port (port 0 picks an ephemeral port) and start a QUIC listener.
// effects: (!io !actors !fs-ro)
[[nodiscard]] std::optional<QuicListener> quic_listen(std::string host, int64_t port, QuicConfig cfg) {
  return quic_listen_cipher(host, port, cfg, int64_t{0});
}

/// Bound UDP port of a listener.
[[nodiscard]] int64_t quic_listener_port(QuicListener l) {
  return l.port;
}

/// Ask the listener for the next established connection; the reply is (QRConn tag conn-or-nil).
// effects: !actors
[[nodiscard]] bool quic_accept_async(QuicListener l, int64_t tag, int64_t tmo) {
  return al_truthy(al_send(l.pid, QAccept{al_self(), tag, tmo}));
}

/// Await any QReply matching tag from peer up to rem ms, fast-failing if peer exits (zero leaked monitors).
// local
// effects: !actors
[[nodiscard]] std::optional<QReply> await_qreply(AlPid<QMsg> peer, int64_t tag, int64_t slice, int64_t rem) {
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
      if (const auto* xar_v = al_get_if<QRBool>(xar_m)) {
        const auto tg = xar_v->tag;
        const auto v = xar_v->ok;
        if (tg == tag) {
          return QRBool{tg, al_truthy(v)};
        }
      }
      if (const auto* xar_v = al_get_if<QRInt>(xar_m)) {
        const auto tg = xar_v->tag;
        const auto v = xar_v->v;
        if (tg == tag) {
          return QRInt{tg, v};
        }
      }
      if (const auto* xar_v = al_get_if<QRData>(xar_m)) {
        const auto tg = xar_v->tag;
        const auto d = xar_v->data;
        const auto f = xar_v->fin;
        const auto ok = xar_v->ok;
        if (tg == tag) {
          return QRData{tg, d, al_truthy(f), al_truthy(ok)};
        }
      }
      if (const auto* xar_v = al_get_if<QRConn>(xar_m)) {
        const auto tg = xar_v->tag;
        const auto p = xar_v->conn;
        if (tg == tag) {
          return QRConn{tg, p};
        }
      }
      if (const auto* xar_v = al_get_if<QRInfo>(xar_m)) {
        const auto tg = xar_v->tag;
        const auto info = xar_v->info;
        if (tg == tag) {
          return QRInfo{tg, info};
        }
      }
      if (const auto* xar_v = al_get_if<QRPair>(xar_m)) {
        const auto tg = xar_v->tag;
        const auto a = xar_v->a;
        const auto b = xar_v->b;
        if (tg == tag) {
          return QRPair{tg, a, b};
        }
      }
      if (const auto* xar_v = al_get_if<QRRpc>(xar_m)) {
        const auto tg = xar_v->tag;
        const auto s = xar_v->sid;
        const auto d = xar_v->data;
        const auto f = xar_v->fin;
        const auto ok = xar_v->ok;
        if (tg == tag) {
          return QRRpc{tg, s, d, al_truthy(f), al_truthy(ok)};
        }
      }
      return nullptr;
    }
  }();
  if (!al_is_null(got)) {
    return got;
  } else if (al_fx_sub(rem, w) <= int64_t{0}) {
    return std::nullopt;
  } else if (al_truthy(qtx::pid_alive_p(peer))) {
    return await_qreply(
      peer,
      tag,
      al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{250}; }),
      al_fx_sub(rem, w)
    );
  } else {
    return await_qreply(peer, tag, int64_t{0}, int64_t{0});
  }
}

/// Wait for a reply whose first field matches tag from peer, fast-failing if peer exits.
// macro
[[nodiscard]] AlVal quic_await(auto peer, auto tag, auto wait, auto reply, auto result, auto timed_out) {
  return al_quasiquote(sexp(
    al_sym("match"),
    sexp(
      al_sym("await-qreply"),
      al_unquote(peer),
      al_unquote(tag),
      int64_t{25},
      al_unquote(wait)
    ),
    sexp(al_unquote(reply), al_unquote(result)),
    sexp(al_sym("_"), al_unquote(timed_out))
  ));
}

/// Wait up to tmo ms for the next established server connection.
// effects: (!io !actors)
[[nodiscard]] std::optional<QuicConn> quic_accept(QuicListener l, int64_t tmo) {
  const auto p = l.pid;
  if (!al_truthy(qtx::pid_alive_p(p))) {
    return std::nullopt;
  } else {
    const auto tag = call_tag();
    (void)(quic_accept_async(l, tag, tmo));
    return quic_await(
      p,
      tag,
      fx_sat_add(imax(int64_t{0}, tmo), int64_t{5000}),
      QRConn{tg, c},
      al_if(al_is_pid(c), [&]() { return make_quicconn(c, nullptr); }, [&]() { return nullptr; }),
      nullptr
    );
  }
}

/// Number of live server connection actors of a listener (handshaking, established or lingering),
/// or -1 when the listener does not answer.
// effects: (!io !actors)
[[nodiscard]] int64_t quic_listener_conns(QuicListener l) {
  const auto p = l.pid;
  if (!al_truthy(qtx::pid_alive_p(p))) {
    return int64_t{-1};
  } else {
    const auto tag = call_tag();
    (void)(al_send(p, QInfo{al_self(), tag}));
    return quic_await(p, tag, int64_t{5000}, QRInt{tg, v}, v, int64_t{-1});
  }
}

/// Close every connection of the listener, stop it and release its socket; true only when every
/// connection actor and the reader confirmed their exit before the socket was closed.
// effects: (!io !actors)
[[nodiscard]] bool quic_listener_close(QuicListener l) {
  const auto p = l.pid;
  if (!al_truthy(qtx::pid_alive_p(p))) {
    return false;
  } else {
    const auto tag = call_tag();
    (void)(al_send(p, QStop{al_self(), tag}));
    return al_truthy(quic_await(p, tag, int64_t{60000}, QRBool{tg, al_truthy(ok)}, ok, nullptr));
  }
}

/// Connect to host:port with an optional TLS 1.3 cipher preference (0, 0x1301, 0x1302 or 0x1303) OR qc/kex-* bits.
// effects: (!io !actors !fs-ro)
[[nodiscard]] std::optional<QuicConn> quic_connect_cipher(std::string host, int64_t port, QuicConfig cfg, int64_t tmo, int64_t cipher_pref) {
  const auto ip = al_if(al_equal(host, "localhost"), [&]() { return "127.0.0.1"; }, [&]() { return host; });
  const auto b = qtx::bind_any_udp(ip);
  if (al_is_null(b)) {
    return std::nullopt;
  } else {
    const auto fd = al_head(b);
    const auto seed = random_seed();
    const auto pid = al_spawn([=]() -> AlVal {
      return client_actor(fd, ip, port, cfg, seed, cipher_pref);
    }, nullptr);
    const auto tag = call_tag();
    (void)(al_send(pid, QWaitReady{al_self(), tag, tmo}));
    const auto ok = quic_await(
      pid,
      tag,
      fx_sat_add(imax(int64_t{0}, tmo), int64_t{5000}),
      QRBool{tg, al_truthy(ok)},
      ok,
      nullptr
    );
    if (al_truthy(ok)) {
      return make_quicconn(pid, true);
    } else {
      const auto ctag = call_tag();
      (void)(call_bool(
        make_quicconn(pid, true),
        QClose{al_self(), ctag, int64_t{0}, "connect failed"},
        ctag,
        int64_t{3000}
      ));
      return std::nullopt;
    }
  }
}

/// Connect to host:port (IP literal or "localhost") and complete the authenticated handshake.
// effects: (!io !actors !fs-ro)
[[nodiscard]] std::optional<QuicConn> quic_connect(std::string host, int64_t port, QuicConfig cfg, int64_t tmo) {
  return quic_connect_cipher(host, port, cfg, tmo, int64_t{0});
}

/// Trigger RFC 9000 Section 9 active connection migration on a client connection (rebind UDP socket + PATH_CHALLENGE).
// effects: (!io !actors)
[[nodiscard]] bool quic_migrate(QuicConn c) {
  const auto tag = call_tag();
  return call_bool(c, QMigrate{al_self(), tag}, tag, int64_t{10000});
}

/// Send a request and wait for its QRInt reply, fast-failing if the connection actor is gone.
// local
// effects: (!io !actors)
[[nodiscard]] int64_t call_int(QuicConn c, QMsg msg, int64_t tag, int64_t wait) {
  const auto p = c.pid;
  if (!al_truthy(qtx::pid_alive_p(p))) {
    return int64_t{-1};
  } else {
    (void)(al_send(p, msg));
    return quic_await(p, tag, wait, QRInt{tg, v}, v, int64_t{-1});
  }
}

/// Send a request and wait for its QRBool reply, fast-failing if the connection actor is gone.
// local
// effects: (!io !actors)
[[nodiscard]] bool call_bool(QuicConn c, QMsg msg, int64_t tag, int64_t wait) {
  const auto p = c.pid;
  if (!al_truthy(qtx::pid_alive_p(p))) {
    return false;
  } else {
    (void)(al_send(p, msg));
    return al_truthy(quic_await(p, tag, wait, QRBool{tg, al_truthy(v)}, v, nullptr));
  }
}

/// Open a bidirectional (bidi t) or unidirectional stream; returns its id or -1.
// effects: (!io !actors)
[[nodiscard]] int64_t quic_open_stream(QuicConn c, bool bidi) {
  const auto tag = call_tag();
  return call_int(c, QOpen{al_self(), tag, bidi}, tag, int64_t{10000});
}

/// Queue data (and optionally FIN) on a stream; returns nil if the stream cannot send.
// effects: (!io !actors)
[[nodiscard]] bool quic_stream_send(QuicConn c, int64_t sid, std::string data, bool fin) {
  const auto tag = call_tag();
  return call_bool(c, QSend{al_self(), tag, sid, data, fin}, tag, int64_t{10000});
}

/// Send every chunk of a non-empty list but the last as QSendPart and return the last one.
// local
// effects: !actors
[[nodiscard]] std::string send_parts(AlPid<QMsg> p, int64_t sid, std::vector<std::string> cs) {
  if (al_list_empty(al_tail(cs))) {
    return al_head(cs);
  } else {
    (void)(al_send(p, QSendPart{sid, al_head(cs)}));
    return send_parts(p, sid, al_tail(cs));
  }
}

/// Queue data (and optionally FIN) on a stream asynchronously in <= 3600 B slab-friendly chunks.
// effects: !actors
[[nodiscard]] bool quic_stream_send_async(QuicConn c, int64_t sid, std::string data, bool fin) {
  const auto p = c.pid;
  return al_truthy(al_send(p, QSendAsync{sid, send_parts(p, sid, qtx::split_send_chunks(data, int64_t{3600})), fin}));
}

/// Open a stream and queue data (and optionally FIN) in one actor message; returns stream id or -1.
// effects: (!io !actors)
[[nodiscard]] int64_t quic_open_send(QuicConn c, bool bidi, std::string data, bool fin) {
  const auto tag = call_tag();
  return call_int(c, QOpenSend{al_self(), tag, bidi, data, fin}, tag, int64_t{10000});
}

/// Open a bidi stream, send data+FIN in <= 3600 B slab-friendly chunks, and wait up to tmo ms for the
/// first response chunk as (sid . (data . fin)), or nil (also nil once quic-set-goaway was set).
// effects: (!io !actors)
[[nodiscard]] std::optional<std::pair<int64_t, std::pair<std::string, bool>>> quic_stream_rpc(QuicConn c, std::string data, int64_t tmo) {
  const auto p = c.pid;
  if (!al_truthy(qtx::pid_alive_p(p))) {
    return std::nullopt;
  } else {
    const auto tag = call_tag();
    const auto big = (al_len(data) > int64_t{3600});
    const auto cs = al_if(al_truthy(big), [&]() { return qtx::split_send_chunks(data, int64_t{3600}); }, [&]() { return nullptr; });
    const auto sid = al_if(al_truthy(big), [&]() { return call_int(c, QOpenBuf{al_self(), tag, al_head(cs)}, tag, int64_t{10000}); }, [&]() { return int64_t{0}; });
    const auto rtag = al_if(al_truthy(big), [&]() { return call_tag(); }, [&]() { return tag; });
    if (sid < int64_t{0}) {
      return std::nullopt;
    } else {
      (void)(al_send(p, al_if(al_truthy(big), [&]() { return QSendRecv{al_self(), rtag, sid, send_parts(p, sid, al_tail(cs)), tmo}; }, [&]() { return QOpenSendRecv{al_self(), tag, data, tmo}; })));
      return quic_await(
        p,
        rtag,
        fx_sat_add(imax(int64_t{0}, tmo), int64_t{5000}),
        QRRpc{tg, s2, d, al_truthy(fin), al_truthy(ok)},
        al_if(al_truthy(ok), [&]() { return al_cons(s2, al_cons(d, fin)); }, [&]() { return nullptr; }),
        nullptr
      );
    }
  }
}

/// Record an application-level GOAWAY id on the QUIC connection so quic-stream-rpc fails fast without an extra RPC.
// effects: (!io !actors)
[[nodiscard]] bool quic_set_goaway(QuicConn c, int64_t id) {
  const auto tag = call_tag();
  return call_bool(c, QSetGoaway{al_self(), tag, id}, tag, int64_t{5000});
}

/// Initiate an RFC 9001 Section 6.2 self-initiated 1-RTT Key Update; returns nil if not yet permitted.
// effects: (!io !actors)
[[nodiscard]] bool quic_key_update(QuicConn c) {
  const auto tag = call_tag();
  return call_bool(c, QKeyUpdate{al_self(), tag}, tag, int64_t{10000});
}

/// Send a request and wait for its QRPair reply, returning defval on timeout or dead connection.
// local
// effects: (!io !actors)
[[nodiscard]] std::pair<int64_t, int64_t> call_pair(QuicConn c, QMsg msg, int64_t tag, std::pair<int64_t, int64_t> defval) {
  const auto p = c.pid;
  if (!al_truthy(qtx::pid_alive_p(p))) {
    return defval;
  } else {
    (void)(al_send(p, msg));
    return quic_await(p, tag, int64_t{5000}, QRPair{tg, a, b}, al_cons(a, b), defval);
  }
}

/// Return (tx-key-phase . completed-key-updates) for a connection, or (-1 . -1) if closed.
// effects: (!io !actors)
[[nodiscard]] std::pair<int64_t, int64_t> quic_key_phase(QuicConn c) {
  const auto tag = call_tag();
  return call_pair(
    c,
    QKuInfo{al_self(), tag},
    tag,
    std::pair<int64_t, int64_t>{int64_t{-1}, int64_t{-1}}
  );
}

/// Return (gso-bursts . gso-packets) transmitted on this connection, or (0 . 0) if closed.
// effects: (!io !actors)
[[nodiscard]] std::pair<int64_t, int64_t> quic_gso_stats(QuicConn c) {
  const auto tag = call_tag();
  return call_pair(
    c,
    QGsoInfo{al_self(), tag},
    tag,
    std::pair<int64_t, int64_t>{int64_t{0}, int64_t{0}}
  );
}

/// Receive available stream data: (data . fin), ("" . nil) on timeout, nil on reset/close/error.
// effects: (!io !actors)
[[nodiscard]] std::optional<std::pair<std::string, bool>> quic_stream_recv(QuicConn c, int64_t sid, int64_t tmo) {
  const auto p = c.pid;
  if (!al_truthy(qtx::pid_alive_p(p))) {
    return std::nullopt;
  } else {
    const auto tag = call_tag();
    (void)(al_send(p, QRecv{al_self(), tag, sid, tmo}));
    return quic_await(
      p,
      tag,
      fx_sat_add(imax(int64_t{0}, tmo), int64_t{5000}),
      QRData{tg, d, al_truthy(fin), al_truthy(ok)},
      al_if(al_truthy(ok), [&]() { return al_cons(d, fin); }, [&]() { return nullptr; }),
      nullptr
    );
  }
}

/// Abort sending on a stream with RESET_STREAM and an application error code.
// effects: (!io !actors)
[[nodiscard]] bool quic_stream_reset(QuicConn c, int64_t sid, int64_t code) {
  const auto tag = call_tag();
  return call_bool(c, QReset{al_self(), tag, sid, code}, tag, int64_t{10000});
}

/// Fire-and-forget cancel of both directions of a stream with one application error code: STOP_SENDING unless
/// the peer finished or the stream is our unidirectional one, RESET_STREAM unless it is the peer's; other streams go on.
// effects: !actors
[[nodiscard]] bool quic_stream_abort(QuicConn c, int64_t sid, int64_t code) {
  return al_truthy(al_send(c.pid, QAbort{sid, code}));
}

/// Ask for the next peer-initiated stream; the reply is (QRInt tag sid-or--1).
// effects: !actors
[[nodiscard]] bool quic_accept_stream_async(QuicConn c, int64_t tag, int64_t tmo) {
  return al_truthy(al_send(c.pid, QAcceptStream{al_self(), tag, tmo}));
}

/// Ask for the next peer-initiated stream plus any already-buffered bidi data; reply is (QRRpc tag sid data fin ok).
// effects: !actors
[[nodiscard]] bool quic_accept_stream_data_async(QuicConn c, int64_t tag, int64_t tmo) {
  return al_truthy(al_send(c.pid, QAcceptStreamData{al_self(), tag, tmo}));
}

/// Wait up to tmo ms for the next peer-initiated stream id, or -1.
// effects: (!io !actors)
[[nodiscard]] int64_t quic_accept_stream(QuicConn c, int64_t tmo) {
  const auto tag = call_tag();
  return call_int(
    c,
    QAcceptStream{al_self(), tag, tmo},
    tag,
    fx_sat_add(imax(int64_t{0}, tmo), int64_t{5000})
  );
}

/// Gracefully close: wait (up to 2 s) for queued stream data to be acknowledged, then send an
/// application CONNECTION_CLOSE with code and reason.
// effects: (!io !actors)
[[nodiscard]] bool quic_close(QuicConn c, int64_t code, std::string reason) {
  const auto tag = call_tag();
  return call_bool(c, QClose{al_self(), tag, code, reason}, tag, int64_t{10000});
}

/// Snapshot of congestion, loss and close statistics, or nil if the connection actor is gone.
// effects: (!io !actors)
[[nodiscard]] std::optional<QuicStats> quic_stats(QuicConn c) {
  const auto p = c.pid;
  if (!al_truthy(qtx::pid_alive_p(p))) {
    return std::nullopt;
  } else {
    const auto tag = call_tag();
    (void)(al_send(p, QInfo{al_self(), tag}));
    return quic_await(p, tag, int64_t{5000}, QRInfo{tg, info}, info, nullptr);
  }
}

}  // namespace acr_quic

