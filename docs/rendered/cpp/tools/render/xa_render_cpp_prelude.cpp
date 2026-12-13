// [Alien pure view (cpp) | 33 fns, 0 structs | 0 effectful]

#include <any>
#include <bit>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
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
template <typename T> struct al_is_tuple : std::false_type {};
template <typename... Ts> struct al_is_tuple<std::tuple<Ts...>> : std::true_type {};
template <typename T> inline auto al_first_val(T&& x) {
  using D = std::decay_t<T>;
  if constexpr (al_is_tuple<D>::value) {
    if constexpr (std::tuple_size_v<D> > 0) return std::get<0>(std::forward<T>(x));
    else return nullptr;
  } else {
    return std::forward<T>(x);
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
template <typename A> inline auto al_fx_neg(const A& a) {
  using DA = std::decay_t<A>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool>) {
    return al_fx_wrap(0ULL - static_cast<uint64_t>(static_cast<int64_t>(a)));
  } else if constexpr (std::is_floating_point_v<DA>) {
    return -static_cast<double>(a);
  } else { return -AlVal(a); }
}
template <typename A> inline auto al_neg(const A& a) {
  using DA = std::decay_t<A>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool>) {
    return static_cast<int64_t>(0ULL - static_cast<uint64_t>(static_cast<int64_t>(a)));
  } else if constexpr (std::is_floating_point_v<DA>) {
    return -static_cast<double>(a);
  } else { return -AlVal(a); }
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
template <typename C, typename D> inline auto al_list_head_or(const C& xs, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    return xs.empty() ? static_cast<E>(d) : xs.front();
  } else { (void)xs; return AlVal(d); }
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
template <typename T> inline bool al_is_list(const T& x) { return al_is_null(x) || al_is_pair(x); }
template <typename T> inline bool al_is_future(const T&) { return false; }
template <typename T> inline bool al_is_pid(const T& x) { return al_is_int(x); }
template <typename T> inline bool al_is_fn(const T&) { return false; }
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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
}
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
}
template <typename C> inline std::vector<int64_t> al_i64_vec_from_list(const C&) { return {}; }
template <typename C> inline std::vector<double> al_f64_vec_from_list(const C&) { return {}; }
template <typename C> inline std::vector<float> al_f32_vec_from_list(const C&) { return {}; }
template <typename C> inline std::vector<int32_t> al_i32_vec_from_list(const C&) { return {}; }
template <typename C> inline std::vector<uint8_t> al_u8_vec_from_list(const C&) { return {}; }
template <typename C> inline auto al_vec_sum(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); typename D::value_type; requires !std::is_same_v<D, std::string> && std::is_arithmetic_v<typename D::value_type>; }) {
    using R = std::conditional_t<std::is_floating_point_v<typename D::value_type>, double, int64_t>;
    R acc = 0; for (const auto& v : xs) acc += static_cast<R>(v); return acc;
  } else { (void)xs; return int64_t{0}; }
}
inline std::vector<int32_t> al_i32_vec_make(int64_t n, int64_t v) { return std::vector<int32_t>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<int32_t>(v)); }
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
inline std::vector<double> al_f64_vec_make(int64_t n, double v) { return std::vector<double>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
inline std::vector<float> al_f32_vec_make(int64_t n, double v) { return std::vector<float>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<float>(v)); }
inline std::vector<uint8_t> al_u8_vec_make(int64_t n, int64_t v) { return std::vector<uint8_t>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<uint8_t>(v)); }
inline std::vector<AlVal> al_vec_make(int64_t n, AlVal v) { return std::vector<AlVal>(static_cast<std::size_t>(n > 0 ? n : 0), std::move(v)); }
template <typename C, typename I, typename V> inline C al_vec_set(C c, const I& idx, const V& v) {
  if constexpr (requires { c.size(); c[std::size_t{0}]; typename C::value_type; }) {
    using E = typename C::value_type;
    const int64_t k = al_int(idx);
    if (k >= 0 && k < static_cast<int64_t>(c.size())) {
      if constexpr (std::is_integral_v<E> && !std::is_same_v<E, bool>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_int(v));
      else if constexpr (std::is_floating_point_v<E>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_f64(v));
      else c[static_cast<std::size_t>(k)] = static_cast<E>(v);
    }
  } else { (void)idx; (void)v; }
  return c;
}
template <typename C> inline auto al_vec_dot(const C& a, const C& b) {
  using E = typename std::decay_t<C>::value_type;
  using R = std::conditional_t<std::is_floating_point_v<E>, double, int64_t>;
  R acc = 0; const std::size_t n = a.size() < b.size() ? a.size() : b.size();
  for (std::size_t i = 0; i < n; ++i) acc += static_cast<R>(a[i]) * static_cast<R>(b[i]);
  return acc;
}
template <typename C> inline int64_t al_u8_vec_find(const C& v, int64_t byte_val, int64_t start) {
  for (int64_t i = start < 0 ? 0 : start; i < static_cast<int64_t>(v.size()); ++i) {
    if (static_cast<int64_t>(v[static_cast<std::size_t>(i)]) == byte_val) return i;
  }
  return -1;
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
template <typename K, typename C> inline AlVal al_assoc(const K&, const C&) { return nullptr; }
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
template <typename M> inline auto al_map_vals(const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::mapped_type; }) {
    std::vector<typename DM::mapped_type> out; out.reserve(m.size());
    for (const auto& kv : m) out.push_back(kv.second);
    return out;
  } else { (void)m; return std::vector<AlVal>{}; }
}
template <typename F, typename A, typename M> inline auto al_map_fold(F&& fn, A acc, const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    for (const auto& kv : m) acc = fn(acc, kv.first, kv.second);
    return acc;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_fold(std::forward<F>(fn), std::move(acc), *mp);
    throw std::runtime_error("Expected map");
  } else { (void)fn; (void)acc; (void)m; throw std::runtime_error("Expected map"); }
}
inline AlVal al_apply(const AlVal&, const AlVal&) { return {}; }
inline void al_assert(bool ok, const char* kind) { if (!ok) throw std::runtime_error(kind); }
[[noreturn]] inline AlVal al_error(const AlVal& msg) { throw std::runtime_error(al_str(msg)); }
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
inline double al_nan() { return std::numeric_limits<double>::quiet_NaN(); }
inline double al_inf(double sign) { return sign * std::numeric_limits<double>::infinity(); }
template <typename F> inline AlVal al_catch_return(F&& fn) { try { return fn(); } catch (const AlVal& v) { return v; } }
[[noreturn]] inline AlVal al_return_val(AlVal v) { throw v; }
template <typename F> inline AlVal al_future(F&& fn) { return fn(); }
inline AlVal al_force(AlVal f) { return f; }
inline AlVal al_recv() { return nullptr; }
inline AlVal al_recv_timeout(const AlVal&) { return nullptr; }
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }
inline AlVal al_values() { return {}; }
template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }
template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; bool first = true;
    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }
    return out;
  } else { (void)xs; (void)sep; return {}; }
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
inline std::string al_string_ref(const std::string& s, int64_t idx) {
  const int64_t n = static_cast<int64_t>(s.size()), k = idx < 0 ? idx + n : idx;
  if (k < 0 || k >= n) throw std::out_of_range("al_string_ref");
  return std::string(1, s[static_cast<std::size_t>(k)]);
}
inline std::string al_sha256(const std::string&) { return std::string(32, '\0'); }
inline std::string al_hmac_sha256(const std::string&, const std::string&) { return std::string(32, '\0'); }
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
inline int64_t al_bytes_skip_ws(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c == 32 || c == 9 || c == 10 || c == 13) ++i; else break;
  }
  return i;
}
inline int64_t al_bytes_scan_atom(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c <= 32 || c == '(' || c == ')' || c == '"' || c == ';') break;
    ++i;
  }
  return i;
}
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
inline std::string al_bytes_u16(int64_t) { return std::string(2, '\0'); }
inline std::string al_bytes_i64(int64_t) { return std::string(8, '\0'); }
inline AlVal al_bytes_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::string al_bytes_read_file(const std::string&) { return {}; }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline AlVal al_parse_lisp(const std::string&) { return {}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline AlVal al_write_stdout(const std::string&) { return nullptr; }
inline AlVal al_write_stderr(const std::string&) { return nullptr; }
inline AlVal al_print_err(const AlVal&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline int64_t al_sys_wall_seconds() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline std::vector<std::string> al_sys_argv() { return {}; }
inline AlVal al_sys_env(const std::string&) { return nullptr; }
inline int64_t al_sys_mkdir(const std::string&) { return 0; }
inline int64_t al_sys_unlink(const std::string&) { return 0; }
inline int64_t al_sys_rmdir(const std::string&) { return 0; }
[[noreturn]] inline void al_sys_exit(int64_t) { throw std::runtime_error("exit"); }
inline int64_t al_sys_getpid() { return 0; }
inline AlVal al_sys_sleep_ms(int64_t) { return nullptr; }
inline AlPid<> al_self() { return 0; }
inline AlPid<> al_make_pid(int64_t, int64_t) { return 0; }
template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }
inline AlVal al_monitor(const AlVal&) { return nullptr; }
template <typename... Args> inline AlVal al_node_listen(Args&&...) { return nullptr; }
template <typename... Args> inline AlVal al_node_connect(Args&&...) { return nullptr; }
template <typename... Args> inline AlVal al_node_send(Args&&...) { return nullptr; }
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }
inline AlVal al_pfold(const AlVal&, const AlVal&, const AlVal&) { return {}; }
template <typename T> inline auto al_abs(const T& x) { if constexpr (std::is_floating_point_v<std::decay_t<T>>) return std::fabs(x); else { const int64_t v = al_int(x); return v < 0 ? static_cast<int64_t>(0ULL - static_cast<uint64_t>(v)) : v; } }
template <typename A, typename B> inline auto al_min(const A& a, const B& b) { return a < b ? a : b; }
template <typename A, typename B> inline auto al_max(const A& a, const B& b) { return a > b ? a : b; }
inline double al_sqrt(double x) { return std::sqrt(x); }
inline double al_floor(double x) { return std::floor(x); }
inline double al_ceil(double x) { return std::ceil(x); }
inline double al_round(double x) { return std::round(x); }
template <typename... Args> inline AlVal al_jit_call(Args&&...) { return {}; }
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
template <typename T, typename U> inline bool al_is(const U& x) { return al_get_if<T>(x) != nullptr; }
template <template <typename...> class V, typename U> inline bool al_is(const U& x) { return al_get_if<V>(x) != nullptr; }
inline double al_f64_fma(double a, double b, double c) { return std::fma(a, b, c); }
inline double al_f64_floor(double x) { return std::floor(x); }
inline double al_f64_ceil(double x) { return std::ceil(x); }
inline double al_f64_trunc(double x) { return std::trunc(x); }
inline double al_f32_fma(double a, double b, double c) {
  return std::fma(static_cast<float>(a), static_cast<float>(b), static_cast<float>(c));
}
inline double al_f16_widen(int64_t h) {
  uint64_t sign = (static_cast<uint64_t>(h) & 0x8000) << 48;
  uint64_t frac = h & 1023;
  unsigned exp = (h >> 10) & 31;
  if (exp == 0) return (sign ? -1.0 : 1.0) * (static_cast<double>(frac) * 0x1p-24);
  if (exp == 31 && frac != 0) frac |= 512; // Quiet, preserving sign and payload.
  return std::bit_cast<double>(sign | (uint64_t(exp == 31 ? 2047 : exp + 1008) << 52) | (frac << 42));
}
inline int64_t al_f16_narrow(double x) {
  uint32_t bits = std::bit_cast<uint32_t>(static_cast<float>(x));
  uint32_t sign = (bits >> 16) & 0x8000, exp = (bits >> 23) & 255, frac = bits & 0x7fffff;
  if (exp == 255 && frac != 0) return 0x7e00;
  if (exp >= 143) return sign | 0x7c00;
  if (exp < 102) return sign;
  unsigned shift = exp >= 113 ? 13 : 126 - exp;
  uint32_t mant = exp >= 113 ? frac : frac | 0x800000;
  uint32_t base = exp >= 113 ? (exp - 112) << 10 : 0;
  // Add half minus one, plus the retained bit for ties-to-even.
  uint32_t rounded = (mant + ((1u << (shift - 1)) - 1) + ((mant >> shift) & 1)) >> shift;
  return sign | (base + rounded);
}

[[nodiscard]] AlVal xar_cpp_put_in(auto stbl, auto tbl, auto key, auto val);

/// Declare foundational C++20 value types selected by the dependency set.
// local
[[nodiscard]] std::string xar_cpp_prelude_base_types(AlMap used) {
  return xar_cge_m_prelude(
    used,
    "AlSym"("al_sym")("struct AlSym {\n", "  std::string name;\n", "  bool operator==(const AlSym&) const = default;\n", "};\n", "template <> struct std::hash<AlSym> {\n", "  std::size_t operator()(const AlSym& s) const noexcept { return std::hash<std::string>{}(s.name); }\n", "};\n\n"),
    "AlPid"("template <typename M = void>\n", "struct AlPid {\n", "  int64_t id{};\n", "  AlPid() = default;\n", "  AlPid(int64_t v) : id(v) {}\n", "  template <typename U, std::enable_if_t<!std::is_same_v<U, M> && (std::is_void_v<U> || std::is_void_v<M>), int> = 0>\n", "  AlPid(const AlPid<U>& o) : id(o.id) {}\n", "  operator int64_t() const { return id; }\n", "  bool operator==(const AlPid&) const = default;\n", "};\n\n"),
    "AlBox"("al_unbox")("template <typename T, typename U> struct al_box_accepts : std::is_same<T, U> {};\n", "template <typename... Alts, typename U>\n", "struct al_box_accepts<std::variant<Alts...>, U>\n", "  : std::bool_constant<std::is_same_v<std::variant<Alts...>, U> || (std::is_same_v<Alts, U> || ...)> {};\n", "template <typename T> struct AlBox {\n", "  std::shared_ptr<T> ptr;\n", "  AlBox() = default;\n", "  AlBox(std::nullptr_t) : ptr(nullptr) {}\n", "  AlBox(std::shared_ptr<T> p) : ptr(std::move(p)) {}\n", "  template <typename U, std::enable_if_t<al_box_accepts<T, std::decay_t<U>>::value, int> = 0>\n", "  AlBox(U&& v) : ptr(std::make_shared<T>(std::forward<U>(v))) {}\n", "  const T& operator*() const { return *ptr; }\n", "  T& operator*() { return *ptr; }\n", "  const T* operator->() const { return ptr.get(); }\n", "  T* operator->() { return ptr.get(); }\n", "  explicit operator bool() const { return ptr != nullptr; }\n", "  bool is_null() const { return ptr == nullptr; }\n", "  operator const T&() const { return *ptr; }\n", "};\n\n")
  );
}

/// Define the dynamic value and hash implementation when AlVal is needed.
// local
[[nodiscard]] std::string xar_cpp_prelude_dynamic_value(AlMap used) {
  return xar_cge_m_prelude(
    used,
    "AlVal"("struct AlVal {\n", "  enum class Kind : uint8_t { Nil, Bool, Int, F64, Str, Sym, Other } kind = Kind::Nil;\n", "  int64_t iv = 0;\n", "  double fv = 0.0;\n", "  std::string sv{};\n", "  std::any ov{};\n", "  AlVal() = default;\n", "  AlVal(std::nullptr_t) : kind(Kind::Nil) {}\n", "  AlVal(bool b) : kind(b ? Kind::Bool : Kind::Nil), iv(b ? 1 : 0) {}\n", "  template <typename T, std::enable_if_t<std::is_integral_v<std::decay_t<T>> && !std::is_same_v<std::decay_t<T>, bool>, int> = 0>\n", "  AlVal(T x) : kind(Kind::Int), iv(static_cast<int64_t>(x)) {}\n", "  template <typename T, std::enable_if_t<std::is_floating_point_v<std::decay_t<T>>, int> = 0>\n", "  AlVal(T x) : kind(Kind::F64), fv(static_cast<double>(x)) {}\n", "  AlVal(std::string s) : kind(Kind::Str), sv(std::move(s)) {}\n", "  AlVal(const char* s) : kind(s ? Kind::Str : Kind::Nil), sv(s ? s : \"\") {}\n", "  AlVal(const AlVal&) = default;\n", "  AlVal(AlVal&&) = default;\n", "  AlVal& operator=(const AlVal&) = default;\n", "  AlVal& operator=(AlVal&&) = default;\n", "  template <typename T, std::enable_if_t<\n", "    !std::is_same_v<std::decay_t<T>, AlVal> &&\n", "    !std::is_same_v<std::decay_t<T>, std::nullptr_t> &&\n", "    !std::is_same_v<std::decay_t<T>, bool> &&\n", "    !std::is_integral_v<std::decay_t<T>> &&\n", "    !std::is_floating_point_v<std::decay_t<T>> &&\n", "    !std::is_same_v<std::decay_t<T>, std::string> &&\n", "    !std::is_same_v<std::decay_t<T>, const char*> &&\n", "    !std::is_same_v<std::decay_t<T>, char*>, int> = 0>\n", "  AlVal(T&& x) : kind(Kind::Other) {\n", "    if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) {\n", "      kind = Kind::Sym; sv = x.name;\n", "    } else if constexpr (requires { x.has_value(); *x; }) {\n", "      if (x.has_value()) *this = AlVal(*x);\n", "      else kind = Kind::Nil;\n", "    } else if constexpr (std::is_copy_constructible_v<std::decay_t<T>>) { ov = std::forward<T>(x); }\n", "    else { (void)x; }\n", "  }\n", "  bool is_null() const { return kind == Kind::Nil; }\n", "  bool is_int() const { return kind == Kind::Int; }\n", "  bool is_f64() const { return kind == Kind::F64; }\n", "  bool is_str() const { return kind == Kind::Str; }\n", "  bool is_sym() const { return kind == Kind::Sym; }\n", "  explicit operator bool() const { return !is_null(); }\n", "  operator int64_t() const { return kind == Kind::Int ? iv : (kind == Kind::F64 ? static_cast<int64_t>(fv) : 0); }\n", "  explicit operator double() const { return kind == Kind::F64 ? fv : (kind == Kind::Int ? static_cast<double>(iv) : 0.0); }\n", "  operator std::string() const { return sv; }\n", ((al_has(used, "AlSym") || al_has(used, "al_sym")) ? "  operator AlSym() const { return AlSym{sv}; }\n" : ""), "  template <typename T> operator std::vector<T>() const { if (const auto* p = std::any_cast<std::vector<T>>(&ov)) return *p; return {}; }\n", "  template <typename K, typename V> operator std::unordered_map<K, V>() const { if (const auto* p = std::any_cast<std::unordered_map<K, V>>(&ov)) return *p; return {}; }\n", "  template <typename A, typename B> operator std::pair<A, B>() const { if (const auto* p = std::any_cast<std::pair<A, B>>(&ov)) return *p; return {}; }\n", "  template <typename... Ts> operator std::tuple<Ts...>() const { if (const auto* p = std::any_cast<std::tuple<Ts...>>(&ov)) return *p; return {}; }\n", "  template <typename T> const T* try_as() const { return std::any_cast<T>(&ov); }\n", "  template <typename... Args> AlVal operator()(Args&&...) const { return {}; }\n", "  AlVal operator-() const {\n", "    if (kind == Kind::Int) return AlVal(static_cast<int64_t>(0ULL - static_cast<uint64_t>(iv)));\n", "    if (kind == Kind::F64) return AlVal(-fv);\n", "    return {};\n", "  }\n", "  AlVal operator~() const { return kind == Kind::Int ? AlVal(~iv) : AlVal{}; }\n", "  bool operator!() const { return is_null(); }\n", "  template <typename T> static constexpr bool is_mix_v = std::is_arithmetic_v<std::decay_t<T>> || std::is_same_v<std::decay_t<T>, std::nullptr_t> || std::is_same_v<std::decay_t<T>, std::string> || std::is_same_v<std::decay_t<T>, const char*>;\n", "  template <typename A, typename B> static constexpr bool is_mixed_pair_v = (std::is_same_v<std::decay_t<A>, AlVal> && is_mix_v<B>) || (is_mix_v<A> && std::is_same_v<std::decay_t<B>, AlVal>);\n", "  friend AlVal operator+(const AlVal& a, const AlVal& b) {\n", "    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) + static_cast<uint64_t>(b.iv)));\n", "    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv + b.fv);\n", "    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error(\"Alien arithmetic: cannot mix int and f64 (Alien raises a type error)\");\n", "    return {};\n", "  }\n", "  friend AlVal operator-(const AlVal& a, const AlVal& b) {\n", "    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) - static_cast<uint64_t>(b.iv)));\n", "    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv - b.fv);\n", "    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error(\"Alien arithmetic: cannot mix int and f64 (Alien raises a type error)\");\n", "    return {};\n", "  }\n", "  friend AlVal operator*(const AlVal& a, const AlVal& b) {\n", "    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) * static_cast<uint64_t>(b.iv)));\n", "    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv * b.fv);\n", "    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error(\"Alien arithmetic: cannot mix int and f64 (Alien raises a type error)\");\n", "    return {};\n", "  }\n", "  friend AlVal operator/(const AlVal& a, const AlVal& b) {\n", "    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv / b.fv);\n", "    return {};\n", "  }\n", "  friend AlVal operator%(const AlVal&, const AlVal&) { return {}; }\n", "  friend AlVal operator<<(const AlVal&, const AlVal&) { return {}; }\n", "  friend AlVal operator>>(const AlVal&, const AlVal&) { return {}; }\n", "  friend AlVal operator&(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv & b.iv) : AlVal{}; }\n", "  friend AlVal operator|(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv | b.iv) : AlVal{}; }\n", "  friend AlVal operator^(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv ^ b.iv) : AlVal{}; }\n", "  friend bool operator==(const AlVal& a, const AlVal& b) {\n", "    if (a.kind != b.kind) return false;\n", "    switch (a.kind) {\n", "      case Kind::Nil: return true;\n", "      case Kind::Bool:\n", "      case Kind::Int: return a.iv == b.iv;\n", "      case Kind::F64: return a.fv == b.fv;\n", "      case Kind::Str:\n", "      case Kind::Sym: return a.sv == b.sv;\n", "      default: return false;\n", "    }\n", "  }\n", "  friend bool operator<(const AlVal& a, const AlVal& b) {\n", "    if (a.kind == Kind::Int && b.kind == Kind::Int) return a.iv < b.iv;\n", "    if (a.kind == Kind::F64 && b.kind == Kind::F64) return a.fv < b.fv;\n", "    return false;\n", "  }\n", "  friend bool operator<=(const AlVal& a, const AlVal& b) {\n", "    if (a.kind == Kind::Int && b.kind == Kind::Int) return a.iv <= b.iv;\n", "    if (a.kind == Kind::F64 && b.kind == Kind::F64) return a.fv <= b.fv;\n", "    return false;\n", "  }\n", "  friend bool operator>(const AlVal& a, const AlVal& b) { return b < a; }\n", "  friend bool operator>=(const AlVal& a, const AlVal& b) { return b <= a; }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator+(const A& a, const B& b) { return AlVal(a) + AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator-(const A& a, const B& b) { return AlVal(a) - AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator*(const A& a, const B& b) { return AlVal(a) * AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator/(const A& a, const B& b) { return AlVal(a) / AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator%(const A& a, const B& b) { return AlVal(a) % AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator&(const A& a, const B& b) { return AlVal(a) & AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator|(const A& a, const B& b) { return AlVal(a) | AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator^(const A& a, const B& b) { return AlVal(a) ^ AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<std::is_same_v<std::decay_t<A>, AlVal> && is_mix_v<B>, int> = 0> friend bool operator==(const A& a, const B& b) { return a == AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator<(const A& a, const B& b) { return AlVal(a) < AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator<=(const A& a, const B& b) { return AlVal(a) <= AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator>(const A& a, const B& b) { return AlVal(b) < AlVal(a); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator>=(const A& a, const B& b) { return AlVal(b) <= AlVal(a); }\n", "};\n", "template <> struct std::hash<AlVal> {\n", "  std::size_t operator()(const AlVal& v) const noexcept {\n", "    return std::hash<int64_t>{}(v.iv) ^ std::hash<std::string>{}(v.sv);\n", "  }\n", "};\n\n")
  );
}

/// Emit pair/map types, truthiness, conversions and branching helpers.
// local
[[nodiscard]] std::string xar_cpp_prelude_value_helpers(AlMap used) {
  return xar_cge_m_prelude(
    used,
    "AlPair"("struct AlPair {\n", "  AlVal head;\n", "  AlVal tail;\n", "  template <typename A, typename B>\n", "  operator std::pair<A, B>() const { return {static_cast<A>(head), static_cast<B>(tail)}; }\n", "};\n\n"),
    "AlMap"("using AlMap = std::unordered_map<AlVal, AlVal>;\n\n"),
    "al_sym"("inline AlSym al_sym(std::string s) { return AlSym{std::move(s)}; }\n"),
    "sexp"("template <typename... Args> inline AlVal sexp(Args&&...) { return {}; }\n"),
    "al_list"("template <typename T> using al_list_decay_t = std::conditional_t<std::is_same_v<std::decay_t<T>, const char*>, std::string, std::decay_t<T>>;\n", "template <typename... Args> struct al_list_elem { using type = void; };\n", "template <typename T, typename... Rest> struct al_list_elem<T, Rest...> { using type = std::conditional_t<(std::is_same_v<al_list_decay_t<T>, al_list_decay_t<Rest>> && ...), al_list_decay_t<T>, void>; };\n", "template <typename... Args> inline auto al_list(Args&&... xs) {  // same-typed elements build a real vector\n", "  using E = typename al_list_elem<Args...>::type;\n", "  if constexpr (std::is_void_v<E>) { ((void)xs, ...); return AlVal{}; }\n", "  else return std::vector<E>{E(std::forward<Args>(xs))...};\n", "}\n"),
    "al_is_null"("template <typename T> inline bool al_is_null(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (std::is_same_v<D, std::nullptr_t>) { (void)x; return true; }\n", "  else if constexpr (std::is_same_v<D, bool>) return !x;\n", "  else if constexpr (requires { x.is_null(); }) return x.is_null();\n", "  else if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_is_null(*x);\n", "  else if constexpr (requires { x.has_value(); }) return !x.has_value();\n", "  else if constexpr (std::is_pointer_v<std::remove_cv_t<std::remove_reference_t<T>>>) return x == nullptr;\n", "  else { (void)x; return false; }\n", "}\n"),
    "al_list_empty"("template <typename T> inline bool al_list_empty(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_list_empty(*x);\n", "  else if constexpr (!std::is_same_v<D, std::string> &&\n", "                     requires { typename D::value_type; x.empty(); std::declval<D&>().push_back(std::declval<typename D::value_type>()); }) return x.empty();\n", "  else return al_is_null(x);\n", "}\n"),
    "al_truthy"("template <typename T> inline bool al_truthy(const T& x) { return !al_is_null(x); }\n"),
    "al_narrow"("template <typename R, typename T> inline R al_narrow(T&& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (std::is_same_v<D, R>) return static_cast<T&&>(x);\n", "  else if constexpr (std::is_same_v<D, std::nullptr_t>) { (void)x; return R{}; }\n", "  else if constexpr (requires { typename R::value_type; std::declval<const R&>().has_value(); *std::declval<const R&>(); }) {\n", "    if constexpr (requires { x.is_null(); }) return x.is_null() ? R{} : R(al_narrow<typename R::value_type>(static_cast<T&&>(x)));\n", "    else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? R(al_narrow<typename R::value_type>(*x)) : R{};\n", "    else return R(al_narrow<typename R::value_type>(static_cast<T&&>(x)));\n", "  } else if constexpr (requires { x.template try_as<R>(); }) {\n", "    if (const auto* p = x.template try_as<R>()) return *p;\n", "    if constexpr (requires { R(static_cast<T&&>(x)); }) return R(static_cast<T&&>(x));\n", "    else return R{};\n", "  } else if constexpr (requires { R(static_cast<T&&>(x)); }) return R(static_cast<T&&>(x));\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_narrow<R>(*x) : R{};\n", "  else if constexpr (!std::is_pointer_v<D> && requires { static_cast<bool>(x); *x; }) return static_cast<bool>(x) ? al_narrow<R>(*x) : R{};\n", "  else if constexpr (!std::is_same_v<R, std::string> && !std::is_same_v<D, std::string> &&\n", "                     requires { typename R::value_type; std::declval<R&>().push_back(std::declval<typename R::value_type>()); } &&\n", "                     requires { x.begin(); x.end(); x.size(); }) {\n", "    R out;\n", "    if constexpr (requires { out.reserve(x.size()); }) out.reserve(x.size());\n", "    for (const auto& e : x) out.push_back(al_narrow<typename R::value_type>(e));\n", "    return out;\n", "  } else { (void)x; return R{}; }\n", "}\n"),
    "al_and"("template <typename A, typename F> inline AlVal al_and(const A& a, F&& b) { return al_truthy(a) ? AlVal(b()) : AlVal(nullptr); }\n"),
    "al_or"("template <typename A, typename F> inline AlVal al_or(const A& a, F&& b) { return al_truthy(a) ? AlVal(a) : AlVal(b()); }\n"),
    "al_if"("template <typename F1, typename F2> inline auto al_if(bool c, F1&& a, F2&& b) {\n", "  using R1 = std::decay_t<std::invoke_result_t<F1>>;\n", "  using R2 = std::decay_t<std::invoke_result_t<F2>>;\n", "  if constexpr (std::is_same_v<R1, R2>) {\n", "    return c ? a() : b();\n", "  } else if constexpr ((std::is_same_v<R1, std::string> && !std::is_same_v<R2, std::nullptr_t> && std::is_convertible_v<R2, std::string_view>) ||\n", "                       (std::is_same_v<R2, std::string> && !std::is_same_v<R1, std::nullptr_t> && std::is_convertible_v<R1, std::string_view>)) {\n", "    return c ? std::string(a()) : std::string(b());\n", "  } else if constexpr (std::is_integral_v<R1> && !std::is_same_v<R1, bool> &&\n", "                       std::is_integral_v<R2> && !std::is_same_v<R2, bool>) {\n", "    return c ? static_cast<int64_t>(a()) : static_cast<int64_t>(b());\n", "  } else {\n", "    return c ? AlVal(a()) : AlVal(b());\n", "  }\n", "}\n"),
    "al_first_val"("template <typename T> struct al_is_tuple : std::false_type {};\n", "template <typename... Ts> struct al_is_tuple<std::tuple<Ts...>> : std::true_type {};\n", "template <typename T> inline auto al_first_val(T&& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (al_is_tuple<D>::value) {\n", "    if constexpr (std::tuple_size_v<D> > 0) return std::get<0>(std::forward<T>(x));\n", "    else return nullptr;\n", "  } else {\n", "    return std::forward<T>(x);\n", "  }\n", "}\n"),
    "al_unbox"("template <typename T> inline const T& al_unbox(const T& x) { return x; }\n", "template <typename... Alts> inline const std::variant<Alts...>& al_unbox(const AlBox<std::variant<Alts...>>& x) { return *x.ptr; }\n")
  );
}

/// Emit fixnum arithmetic and equality in operator dependency order.
// local
[[nodiscard]] std::string xar_cpp_prelude_arithmetic(AlMap used) {
  return xar_cge_m_prelude(
    used,
    ("al_shl"("al_shr", "al_fx_add", "al_fx_sub", "al_fx_mul", "al_fx_div", "al_fx_neg"))("inline int64_t al_fx_wrap(uint64_t u) { return static_cast<int64_t>(u << 3) >> 3; }\n"),
    "al_div"("al_fx_div")("template <typename A, typename B> inline auto al_div(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) {\n", "    return static_cast<double>(a) / static_cast<double>(b);\n", "  } else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n", "    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);\n", "    if (y == 0) throw std::runtime_error(\"division by zero\");\n", "    if (x == (-9223372036854775807LL - 1) && y == -1) return static_cast<int64_t>(-9223372036854775807LL - 1);\n", "    const int64_t q = x / y, r = x % y;\n", "    return (r != 0 && ((x < 0) != (y < 0))) ? (q - 1) : q;\n", "  } else { (void)a; (void)b; return AlVal{}; }\n", "}\n"),
    "al_fx_div"("template <typename A, typename B> inline auto al_fx_div(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n", "    return al_fx_wrap(static_cast<uint64_t>(al_div(a, b)));\n", "  } else { return al_div(a, b); }\n", "}\n"),
    "al_mod"("template <typename A, typename B> inline auto al_mod(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n", "    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);\n", "    if (y == 0) throw std::runtime_error(\"modulo by zero\");\n", "    if (x == (-9223372036854775807LL - 1) && y == -1) return int64_t{0};\n", "    const int64_t m = x % y;\n", "    return (m != 0 && ((m < 0) != (y < 0))) ? (m + y) : m;\n", "  } else { (void)a; (void)b; return AlVal{}; }\n", "}\n"),
    "al_shl"("template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n", "    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));\n", "  } else { (void)a; (void)b; return AlVal{}; }\n", "}\n"),
    "al_shr"("template <typename A, typename B> inline auto al_shr(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n", "    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a))) >> (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL);\n", "  } else { (void)a; (void)b; return AlVal{}; }\n", "}\n"),
    "al_fx_add"("template <typename A, typename B> inline auto al_fx_add(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n", "    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) + static_cast<uint64_t>(static_cast<int64_t>(b)));\n", "  } else { return AlVal(a) + AlVal(b); }\n", "}\n"),
    "al_fx_sub"("template <typename A, typename B> inline auto al_fx_sub(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n", "    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) - static_cast<uint64_t>(static_cast<int64_t>(b)));\n", "  } else { return AlVal(a) - AlVal(b); }\n", "}\n"),
    "al_fx_mul"("template <typename A, typename B> inline auto al_fx_mul(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n", "    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) * static_cast<uint64_t>(static_cast<int64_t>(b)));\n", "  } else { return AlVal(a) * AlVal(b); }\n", "}\n"),
    "al_fx_neg"("template <typename A> inline auto al_fx_neg(const A& a) {\n", "  using DA = std::decay_t<A>;\n", "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool>) {\n", "    return al_fx_wrap(0ULL - static_cast<uint64_t>(static_cast<int64_t>(a)));\n", "  } else if constexpr (std::is_floating_point_v<DA>) {\n", "    return -static_cast<double>(a);\n", "  } else { return -AlVal(a); }\n", "}\n"),
    "al_neg"("template <typename A> inline auto al_neg(const A& a) {\n", "  using DA = std::decay_t<A>;\n", "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool>) {\n", "    return static_cast<int64_t>(0ULL - static_cast<uint64_t>(static_cast<int64_t>(a)));\n", "  } else if constexpr (std::is_floating_point_v<DA>) {\n", "    return -static_cast<double>(a);\n", "  } else { return -AlVal(a); }\n", "}\n"),
    "al_eq"("template <typename A, typename B> inline bool al_eq(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_same_v<DA, std::nullptr_t> && std::is_same_v<DB, std::nullptr_t>) { (void)a; (void)b; return true; }\n", "  else if constexpr (std::is_same_v<DA, std::nullptr_t> || std::is_same_v<DB, std::nullptr_t>) {\n", "    if constexpr (std::is_same_v<DA, bool>) { (void)b; return !a; }\n", "    else if constexpr (std::is_same_v<DB, bool>) { (void)a; return !b; }\n", "    else if constexpr (requires { a.is_null(); }) { (void)b; return a.is_null(); }\n", "    else if constexpr (requires { b.is_null(); }) { (void)a; return b.is_null(); }\n", "    else if constexpr (requires { a.has_value(); }) { (void)b; return !a.has_value(); }\n", "    else if constexpr (requires { b.has_value(); }) { (void)a; return !b.has_value(); }\n", "    else { (void)a; (void)b; return false; }\n", "  } else if constexpr (std::is_same_v<DA, bool> && std::is_same_v<DB, bool>) return a == b;\n", "  else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) return static_cast<int64_t>(a) == static_cast<int64_t>(b);\n", "  else if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) return static_cast<double>(a) == static_cast<double>(b);\n", "  else if constexpr (std::is_convertible_v<DA, std::string_view> && std::is_convertible_v<DB, std::string_view>) return std::string_view(a) == std::string_view(b);\n", "  else if constexpr (std::is_same_v<DA, DB> && requires { a == b; }) return a == b;\n", "  else if constexpr (std::is_same_v<DA, AlVal> || std::is_same_v<DB, AlVal>) return AlVal(a) == AlVal(b);\n", "  else { (void)a; (void)b; return false; }\n", "}\n"),
    "al_equal"("template <typename A, typename B> inline bool al_equal(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_same_v<DA, std::nullptr_t> && std::is_same_v<DB, std::nullptr_t>) { (void)a; (void)b; return true; }\n", "  else if constexpr (std::is_same_v<DA, std::nullptr_t> || std::is_same_v<DB, std::nullptr_t>) {\n", "    if constexpr (std::is_same_v<DA, bool>) { (void)b; return !a; }\n", "    else if constexpr (std::is_same_v<DB, bool>) { (void)a; return !b; }\n", "    else if constexpr (requires { a.is_null(); }) { (void)b; return a.is_null(); }\n", "    else if constexpr (requires { b.is_null(); }) { (void)a; return b.is_null(); }\n", "    else if constexpr (requires { a.has_value(); }) { (void)b; return !a.has_value(); }\n", "    else if constexpr (requires { b.has_value(); }) { (void)a; return !b.has_value(); }\n", "    else { (void)a; (void)b; return false; }\n", "  } else if constexpr (std::is_same_v<DA, bool> && std::is_same_v<DB, bool>) return a == b;\n", "  else if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) {\n", "    return static_cast<double>(a) == static_cast<double>(b);\n", "  } else if constexpr (std::is_convertible_v<DA, std::string_view> && std::is_convertible_v<DB, std::string_view>) {\n", "    return std::string_view(a) == std::string_view(b);\n", "  } else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) return static_cast<int64_t>(a) == static_cast<int64_t>(b);\n", "  else if constexpr (std::is_same_v<DA, DB> && requires { a == b; }) return a == b;\n", "  else if constexpr (std::is_same_v<DA, AlVal> || std::is_same_v<DB, AlVal>) return AlVal(a) == AlVal(b);\n", "  else { (void)a; (void)b; return false; }\n", "}\n")
  );
}

/// Emit list operations, predicates and scalar conversions.
// local
[[nodiscard]] std::string xar_cpp_prelude_list_and_scalar(AlMap used) {
  return xar_cge_m_prelude(
    used,
    "al_cons"("template <typename H, typename T> inline auto al_cons(H&& h, const T& t) {\n", "  using DT = std::decay_t<T>;\n", "  if constexpr (requires { t.begin(); t.end(); t.size(); typename DT::value_type; requires !std::is_same_v<DT, std::string>; }) {\n", "    using E = typename DT::value_type;\n", "    if constexpr (std::is_constructible_v<E, H>) {\n", "      DT r; r.reserve(t.size() + 1); r.push_back(E(std::forward<H>(h))); r.insert(r.end(), t.begin(), t.end()); return r;\n", "    } else if constexpr (requires { h.has_value(); *h; requires std::is_constructible_v<E, decltype(*h)>; }) {\n", "      DT r; r.reserve(t.size() + 1); r.push_back(h.has_value() ? E(*h) : E{}); r.insert(r.end(), t.begin(), t.end()); return r;\n", "    } else { return AlPair{AlVal(std::forward<H>(h)), AlVal(t)}; }\n", "  } else { return AlPair{AlVal(std::forward<H>(h)), AlVal(t)}; }\n", "}\n"),
    "al_head"("template <typename C> inline auto al_head(const C& xs) {\n", "  using D = std::decay_t<C>;\n", "  if constexpr (requires { xs.first; xs.second; }) return xs.first;\n", "  else if constexpr (requires { xs.head; }) return xs.head;\n", "  else if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<D, std::string>) return xs.empty() ? typename D::value_type{} : static_cast<typename D::value_type>(xs.front());\n", "  else { (void)xs; return AlVal{}; }\n", "}\n"),
    "al_tail"("template <typename C> inline auto al_tail(const C& xs) {\n", "  using D = std::decay_t<C>;\n", "  if constexpr (requires { xs.first; xs.second; }) return xs.second;\n", "  else if constexpr (requires { xs.tail; }) return xs.tail;\n", "  else if constexpr (requires { xs.begin(); xs.end(); xs.empty(); } && !std::is_same_v<D, std::string>) {\n", "    if (xs.empty()) return D{};\n", "    auto it = xs.begin(); ++it;\n", "    return D(it, xs.end());\n", "  } else { (void)xs; return AlVal{}; }\n", "}\n"),
    "al_list_head_or"("template <typename C, typename D> inline auto al_list_head_or(const C& xs, const D& d) {\n", "  using DC = std::decay_t<C>;\n", "  if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<DC, std::string>) {\n", "    using E = typename DC::value_type;\n", "    return xs.empty() ? static_cast<E>(d) : xs.front();\n", "  } else { (void)xs; return AlVal(d); }\n", "}\n"),
    "al_is_pair"("template <typename T> inline bool al_is_pair(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (requires { x.head; x.tail; } || requires { x.first; x.second; }) { (void)x; return true; }\n", "  else if constexpr (requires { x.empty(); } && !std::is_same_v<D, std::string>) return !x.empty();\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_pair(*x);\n", "  else { (void)x; return false; }\n", "}\n"),
    "al_is_vec"("template <typename T> inline bool al_is_vec(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (requires { x.size(); x.data(); } && !std::is_same_v<D, std::string>) { (void)x; return true; }\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_vec(*x);\n", "  else { (void)x; return false; }\n", "}\n"),
    "al_is_sym"("template <typename T> inline bool al_is_sym(const T& x) {\n", "  if constexpr (requires { x.is_sym(); }) return x.is_sym();\n", "  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) { (void)x; return true; }\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_sym(*x);\n", "  else { (void)x; return false; }\n", "}\n"),
    "al_is_str"("template <typename T> inline bool al_is_str(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, const char*> || std::is_same_v<D, std::string_view>) { (void)x; return true; }\n", "  else if constexpr (requires { x.is_str(); }) return x.is_str();\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_str(*x);\n", "  else { (void)x; return false; }\n", "}\n"),
    "al_is_int"("template <typename T> inline bool al_is_int(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) { (void)x; return true; }\n", "  else if constexpr (requires { x.is_int(); }) return x.is_int();\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_int(*x);\n", "  else { (void)x; return false; }\n", "}\n"),
    "al_is_f64"("template <typename T> inline bool al_is_f64(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (std::is_floating_point_v<D>) { (void)x; return true; }\n", "  else if constexpr (requires { x.is_f64(); }) return x.is_f64();\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_f64(*x);\n", "  else { (void)x; return false; }\n", "}\n"),
    "al_is_map"("template <typename T> inline bool al_is_map(const T& x) {\n", "  if constexpr (requires { typename std::decay_t<T>::mapped_type; }) { (void)x; return true; }\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_map(*x);\n", "  else { (void)x; return false; }\n", "}\n"),
    "al_is_list"("template <typename T> inline bool al_is_list(const T& x) { return al_is_null(x) || al_is_pair(x); }\n"),
    "al_is_future"("template <typename T> inline bool al_is_future(const T&) { return false; }\n"),
    "al_is_pid"("template <typename T> inline bool al_is_pid(const T& x) { return al_is_int(x); }\n"),
    "al_is_fn"("template <typename T> inline bool al_is_fn(const T&) { return false; }\n"),
    "al_int"("template <typename T> inline int64_t al_int(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) return static_cast<int64_t>(x);\n", "  else if constexpr (std::is_floating_point_v<D>) return static_cast<int64_t>(x);\n", "  else if constexpr (std::is_same_v<D, std::string>) return x.empty() ? int64_t{0} : static_cast<int64_t>(std::stoll(x));\n", "  else if constexpr (std::is_same_v<D, AlVal>) return x.is_str() ? (x.sv.empty() ? int64_t{0} : static_cast<int64_t>(std::stoll(x.sv))) : static_cast<int64_t>(x);\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_int(*x) : 0;\n", "  else { (void)x; return 0; }\n", "}\n"),
    "al_f64"("template <typename T> inline double al_f64(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (std::is_arithmetic_v<D> && !std::is_same_v<D, bool>) return static_cast<double>(x);\n", "  else if constexpr (std::is_same_v<D, AlVal>) return static_cast<double>(x);\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_f64(*x) : 0.0;\n", "  else { (void)x; return 0.0; }\n", "}\n"),
    "al_str"("template <typename T> inline std::string al_str(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (std::is_same_v<D, std::string>) return x;\n", "  else if constexpr (std::is_array_v<std::remove_reference_t<T>> && std::is_same_v<std::remove_cv_t<std::remove_extent_t<std::remove_reference_t<T>>>, char>) return std::string(x);\n", "  else if constexpr (std::is_same_v<D, const char*> || std::is_same_v<D, char*>) return x ? std::string(x) : std::string{};\n", "  else if constexpr (std::is_same_v<D, std::string_view>) return std::string(x);\n", "  else if constexpr (std::is_same_v<D, bool>) return x ? \"t\" : \"nil\";\n", "  else if constexpr (std::is_integral_v<D>) return std::to_string(static_cast<int64_t>(x));\n", "  else if constexpr (std::is_floating_point_v<D>) return std::to_string(static_cast<double>(x));\n", "  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) return x.name;\n", "  else if constexpr (std::is_same_v<D, AlVal>) return x.is_int() ? std::to_string(x.iv) : (x.is_f64() ? std::to_string(x.fv) : (x.kind == AlVal::Kind::Bool ? std::string(\"t\") : (x.is_null() ? std::string(\"nil\") : x.sv)));\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_str(*x) : std::string(\"nil\");\n", "  else { (void)x; return {}; }\n", "}\n")
  );
}

/// Emit sequence indexing, vector construction and vector operations.
// local
[[nodiscard]] std::string xar_cpp_prelude_sequences(AlMap used) {
  return xar_cge_m_prelude(
    used,
    "al_at"("template <typename C, typename I> inline auto al_at(const C& c, const I& idx) {\n", "  using D = std::decay_t<C>;\n", "  const int64_t raw = al_int(idx);\n", "  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, std::string_view>) {\n", "    const int64_t n = static_cast<int64_t>(c.size());\n", "    const int64_t k = raw < 0 ? raw + n : raw;\n", "    if (k < 0 || k >= n) throw std::out_of_range(\"al_at\");\n", "    return static_cast<int64_t>(static_cast<unsigned char>(c[static_cast<std::size_t>(k)]));\n", "  } else if constexpr (requires { c.size(); c[std::size_t{0}]; typename D::value_type; }) {\n", "    const int64_t n = static_cast<int64_t>(c.size());\n", "    const int64_t k = raw < 0 ? raw + n : raw;\n", "    if (k < 0 || k >= n) throw std::out_of_range(\"al_at\");\n", "    return c[static_cast<std::size_t>(k)];\n", "  } else { (void)c; (void)raw; return AlVal{}; }\n", "}\n"),
    "al_at_c"("template <std::size_t I, typename C> inline auto al_at_c(const C& c) {\n", "  using D = std::decay_t<C>;\n", "  if constexpr (requires { std::tuple_size<D>::value; }) {\n", "    if constexpr (I < std::tuple_size_v<D>) return std::get<I>(c);\n", "    else return AlVal{};\n", "  } else { return al_at(c, static_cast<int64_t>(I)); }\n", "}\n"),
    "al_nth"("template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }\n"),
    "al_vec_ref"("template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }\n"),
    "al_vec_get_or"("template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {\n", "  using DC = std::decay_t<C>;\n", "  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {\n", "    using E = typename DC::value_type;\n", "    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;\n", "    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);\n", "  } else { (void)c; (void)idx; return AlVal(d); }\n", "}\n"),
    "al_vec_from_list"("template <typename C> inline auto al_vec_from_list(const C& xs) {\n", "  using D = std::decay_t<C>;\n", "  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;\n", "  else { (void)xs; return std::vector<AlVal>{}; }\n", "}\n"),
    "al_i64_vec_from_list"("template <typename C> inline std::vector<int64_t> al_i64_vec_from_list(const C&) { return {}; }\n"),
    "al_f64_vec_from_list"("template <typename C> inline std::vector<double> al_f64_vec_from_list(const C&) { return {}; }\n"),
    "al_f32_vec_from_list"("template <typename C> inline std::vector<float> al_f32_vec_from_list(const C&) { return {}; }\n"),
    "al_i32_vec_from_list"("template <typename C> inline std::vector<int32_t> al_i32_vec_from_list(const C&) { return {}; }\n"),
    "al_u8_vec_from_list"("template <typename C> inline std::vector<uint8_t> al_u8_vec_from_list(const C&) { return {}; }\n"),
    "al_vec_sum"("template <typename C> inline auto al_vec_sum(const C& xs) {\n", "  using D = std::decay_t<C>;\n", "  if constexpr (requires { xs.begin(); xs.end(); typename D::value_type; requires !std::is_same_v<D, std::string> && std::is_arithmetic_v<typename D::value_type>; }) {\n", "    using R = std::conditional_t<std::is_floating_point_v<typename D::value_type>, double, int64_t>;\n", "    R acc = 0; for (const auto& v : xs) acc += static_cast<R>(v); return acc;\n", "  } else { (void)xs; return int64_t{0}; }\n", "}\n"),
    "al_i32_vec_make"("inline std::vector<int32_t> al_i32_vec_make(int64_t n, int64_t v) { return std::vector<int32_t>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<int32_t>(v)); }\n"),
    "al_i64_vec_make"("inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }\n"),
    "al_f64_vec_make"("inline std::vector<double> al_f64_vec_make(int64_t n, double v) { return std::vector<double>(static_cast<std::size_t>(n > 0 ? n : 0), v); }\n"),
    "al_f32_vec_make"("inline std::vector<float> al_f32_vec_make(int64_t n, double v) { return std::vector<float>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<float>(v)); }\n"),
    "al_u8_vec_make"("inline std::vector<uint8_t> al_u8_vec_make(int64_t n, int64_t v) { return std::vector<uint8_t>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<uint8_t>(v)); }\n"),
    "al_vec_make"("inline std::vector<AlVal> al_vec_make(int64_t n, AlVal v) { return std::vector<AlVal>(static_cast<std::size_t>(n > 0 ? n : 0), std::move(v)); }\n"),
    "al_vec_set"("template <typename C, typename I, typename V> inline C al_vec_set(C c, const I& idx, const V& v) {\n", "  if constexpr (requires { c.size(); c[std::size_t{0}]; typename C::value_type; }) {\n", "    using E = typename C::value_type;\n", "    const int64_t k = al_int(idx);\n", "    if (k >= 0 && k < static_cast<int64_t>(c.size())) {\n", "      if constexpr (std::is_integral_v<E> && !std::is_same_v<E, bool>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_int(v));\n", "      else if constexpr (std::is_floating_point_v<E>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_f64(v));\n", "      else c[static_cast<std::size_t>(k)] = static_cast<E>(v);\n", "    }\n", "  } else { (void)idx; (void)v; }\n", "  return c;\n", "}\n"),
    "al_vec_push"(xar_t21_cpp_vec_push_def()),
    "al_vec_dot"("template <typename C> inline auto al_vec_dot(const C& a, const C& b) {\n", "  using E = typename std::decay_t<C>::value_type;\n", "  using R = std::conditional_t<std::is_floating_point_v<E>, double, int64_t>;\n", "  R acc = 0; const std::size_t n = a.size() < b.size() ? a.size() : b.size();\n", "  for (std::size_t i = 0; i < n; ++i) acc += static_cast<R>(a[i]) * static_cast<R>(b[i]);\n", "  return acc;\n", "}\n"),
    "al_u8_vec_find"("template <typename C> inline int64_t al_u8_vec_find(const C& v, int64_t byte_val, int64_t start) {\n", "  for (int64_t i = start < 0 ? 0 : start; i < static_cast<int64_t>(v.size()); ++i) {\n", "    if (static_cast<int64_t>(v[static_cast<std::size_t>(i)]) == byte_val) return i;\n", "  }\n", "  return -1;\n", "}\n"),
    "al_append"("template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {\n", "  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());\n", "  else { (void)b; }\n", "  return a;\n", "}\n"),
    "al_member"("template <typename X, typename C> inline bool al_member(const X& x, const C& xs) {\n", "  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {\n", "    for (const auto& e : xs) { if (al_equal(x, e)) return true; }\n", "    return false;\n", "  } else { (void)x; (void)xs; return false; }\n", "}\n"),
    "al_assoc"("template <typename K, typename C> inline AlVal al_assoc(const K&, const C&) { return nullptr; }\n"),
    "al_len"("template <typename C> inline int64_t al_len(const C& c) {\n", "  using D = std::decay_t<C>;\n", "  if constexpr (requires { c.size(); }) return static_cast<int64_t>(c.size());\n", "  else if constexpr (requires { c.is_str(); requires std::is_same_v<std::decay_t<decltype(c.sv)>, std::string>; }) {\n", "    if (c.is_str()) return static_cast<int64_t>(c.sv.size());\n", "    if (const auto* vp = c.template try_as<std::vector<D>>()) return static_cast<int64_t>(vp->size());\n", "    if (const auto* mp = c.template try_as<std::unordered_map<D, D>>()) return static_cast<int64_t>(mp->size());\n", "    return 0;\n", "  }\n", "  else if constexpr (requires { c.has_value(); *c; }) return c.has_value() ? al_len(*c) : int64_t{0};\n", "  else if constexpr (requires { std::tuple_size<D>::value; }) { (void)c; return static_cast<int64_t>(std::tuple_size_v<D>); }\n", "  else if constexpr (std::is_array_v<std::remove_reference_t<C>> && std::is_same_v<std::remove_cv_t<std::remove_extent_t<std::remove_reference_t<C>>>, char>) return static_cast<int64_t>(std::string_view(c).size());\n", "  else if constexpr (std::is_same_v<D, const char*> || std::is_same_v<D, char*>) return c ? static_cast<int64_t>(std::string_view(c).size()) : 0;\n", "  else { (void)c; return 0; }\n", "}\n"),
    "al_sub"("template <typename C, typename I1, typename I2> inline auto al_sub(const C& c, const I1& a, const I2& b) {\n", "  using D = std::decay_t<C>;\n", "  const int64_t lo0 = al_int(a), hi0 = al_int(b);\n", "  if constexpr (std::is_same_v<D, std::string>) {\n", "    const int64_t n = static_cast<int64_t>(c.size());\n", "    const int64_t lo = lo0 < 0 ? 0 : (lo0 > n ? n : lo0);\n", "    const int64_t hi = hi0 < lo ? lo : (hi0 > n ? n : hi0);\n", "    return c.substr(static_cast<std::size_t>(lo), static_cast<std::size_t>(hi - lo));\n", "  } else if constexpr (requires { c.begin(); c.size(); }) {\n", "    const int64_t n = static_cast<int64_t>(c.size());\n", "    const int64_t lo = lo0 < 0 ? 0 : (lo0 > n ? n : lo0);\n", "    const int64_t hi = hi0 < lo ? lo : (hi0 > n ? n : hi0);\n", "    return D(c.begin() + lo, c.begin() + hi);\n", "  } else { (void)c; (void)lo0; (void)hi0; return AlVal{}; }\n", "}\n"),
    "al_cat"("template <typename... Args> inline std::string al_cat(const Args&... args) {\n", "  std::string out;\n", "  (out.append(al_str(args)), ...);\n", "  return out;\n", "}\n")
  );
}

/// Emit map operations after their key and value types are available.
// local
[[nodiscard]] std::string xar_cpp_prelude_maps(AlMap used) {
  return xar_cge_m_prelude(
    used,
    "al_get"("template <typename M, typename K> inline auto al_get(const M& m, const K& k) {\n", "  using DM = std::decay_t<M>;\n", "  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n", "    auto it = m.find(static_cast<typename DM::key_type>(k));\n", "    return it != m.end() ? it->second : typename DM::mapped_type{};\n", "  } else if constexpr (std::is_same_v<DM, AlVal>) {\n", "    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_get(*mp, k);\n", "    return AlVal{};\n", "  } else { (void)m; (void)k; return AlVal{}; }\n", "}\n"),
    "al_map_get_or"("template <typename M, typename K, typename D> inline auto al_map_get_or(const M& m, const K& k, const D& d) {\n", "  using DM = std::decay_t<M>;\n", "  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n", "    auto it = m.find(static_cast<typename DM::key_type>(k));\n", "    return it != m.end() ? it->second : static_cast<typename DM::mapped_type>(d);\n", "  } else if constexpr (std::is_same_v<DM, AlVal>) {\n", "    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_get_or(*mp, k, d);\n", "    return AlVal(d);\n", "  } else { (void)m; (void)k; return AlVal(d); }\n", "}\n"),
    "al_put"("template <typename M, typename K, typename V> inline auto al_put(const M& m, const K& k, const V& v) {\n", "  using DM = std::decay_t<M>;\n", "  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n", "    DM r = m; r[static_cast<typename DM::key_type>(k)] = static_cast<typename DM::mapped_type>(v); return r;\n", "  } else if constexpr (std::is_same_v<DM, AlVal>) {\n", "    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_put(*mp, k, v);\n", "    return AlMap{{AlVal(k), AlVal(v)}};\n", "  } else if constexpr (requires { m.size(); m[std::size_t{0}]; typename DM::value_type; } && !std::is_same_v<DM, std::string>) {\n", "    DM r = m; const int64_t idx = al_int(k);\n", "    if (idx >= 0 && idx < static_cast<int64_t>(r.size())) r[static_cast<std::size_t>(idx)] = static_cast<typename DM::value_type>(v);\n", "    return r;\n", "  } else { (void)m; (void)k; (void)v; return AlMap{}; }\n", "}\n"),
    "al_has"("template <typename M, typename K> inline bool al_has(const M& m, const K& k) {\n", "  using DM = std::decay_t<M>;\n", "  if constexpr (requires { typename DM::key_type; m.find(static_cast<typename DM::key_type>(k)); }) {\n", "    return m.find(static_cast<typename DM::key_type>(k)) != m.end();\n", "  } else if constexpr (std::is_same_v<DM, AlVal>) {\n", "    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_has(*mp, k);\n", "    return false;\n", "  } else { (void)m; (void)k; return false; }\n", "}\n"),
    "al_del"("template <typename M, typename K> inline auto al_del(const M& m, const K& k) {\n", "  using DM = std::decay_t<M>;\n", "  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n", "    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;\n", "  } else if constexpr (std::is_same_v<DM, AlVal>) {\n", "    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);\n", "    return AlMap{};\n", "  } else { (void)m; (void)k; return AlMap{}; }\n", "}\n"),
    "al_map_keys"("template <typename M> inline auto al_map_keys(const M& m) {\n", "  using DM = std::decay_t<M>;\n", "  if constexpr (requires { typename DM::key_type; }) {\n", "    std::vector<typename DM::key_type> out; out.reserve(m.size());\n", "    for (const auto& kv : m) out.push_back(kv.first);\n", "    return out;\n", "  } else { (void)m; return std::vector<AlVal>{}; }\n", "}\n"),
    "al_map_vals"("template <typename M> inline auto al_map_vals(const M& m) {\n", "  using DM = std::decay_t<M>;\n", "  if constexpr (requires { typename DM::mapped_type; }) {\n", "    std::vector<typename DM::mapped_type> out; out.reserve(m.size());\n", "    for (const auto& kv : m) out.push_back(kv.second);\n", "    return out;\n", "  } else { (void)m; return std::vector<AlVal>{}; }\n", "}\n"),
    "al_map_fold"("template <typename F, typename A, typename M> inline auto al_map_fold(F&& fn, A acc, const M& m) {\n", "  using DM = std::decay_t<M>;\n", "  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n", "    for (const auto& kv : m) acc = fn(acc, kv.first, kv.second);\n", "    return acc;\n", "  } else if constexpr (std::is_same_v<DM, AlVal>) {\n", "    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_fold(std::forward<F>(fn), std::move(acc), *mp);\n", "    throw std::runtime_error(\"Expected map\");\n", "  } else { (void)fn; (void)acc; (void)m; throw std::runtime_error(\"Expected map\"); }\n", "}\n")
  );
}

/// Emit call, contract, future and return helpers.
// local
[[nodiscard]] std::string xar_cpp_prelude_control(AlMap used) {
  return xar_cge_m_prelude(
    used,
    "al_apply"("inline AlVal al_apply(const AlVal&, const AlVal&) { return {}; }\n"),
    "al_assert"("inline void al_assert(bool ok, const char* kind) { if (!ok) throw std::runtime_error(kind); }\n"),
    "al_error"("[[noreturn]] inline AlVal al_error(const AlVal& msg) { throw std::runtime_error(al_str(msg)); }\n"),
    "al_big_int"("[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string(\"Alien integer literal \") + s + \" exceeds the C++20 view's 64-bit range\"); }\n"),
    "al_nan"("inline double al_nan() { return std::numeric_limits<double>::quiet_NaN(); }\n"),
    "al_inf"("inline double al_inf(double sign) { return sign * std::numeric_limits<double>::infinity(); }\n"),
    "al_catch_return"("template <typename F> inline AlVal al_catch_return(F&& fn) { try { return fn(); } catch (const AlVal& v) { return v; } }\n"),
    "al_return_val"("[[noreturn]] inline AlVal al_return_val(AlVal v) { throw v; }\n"),
    "al_future"("template <typename F> inline AlVal al_future(F&& fn) { return fn(); }\n"),
    "al_force"("inline AlVal al_force(AlVal f) { return f; }\n"),
    "al_recv"("inline AlVal al_recv() { return nullptr; }\n"),
    "al_recv_timeout"("inline AlVal al_recv_timeout(const AlVal&) { return nullptr; }\n"),
    "al_quasiquote"("inline AlVal al_quasiquote(AlVal x) { return x; }\n"),
    "al_unquote"("inline AlVal al_unquote(AlVal x) { return x; }\n"),
    "al_unquote_splice"("inline AlVal al_unquote_splice(AlVal x) { return x; }\n"),
    "al_values"("inline AlVal al_values() { return {}; }\n", "template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }\n"),
    "al_reverse"("template <typename C> inline auto al_reverse(const C& xs) {\n", "  using D = std::decay_t<C>;\n", "  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());\n", "  else return AlVal(xs);\n", "}\n"),
    "al_format_sexp"("inline std::string al_format_sexp(const AlVal&) { return {}; }\n")
  );
}

/// Emit text and byte helpers after the sequence and scalar primitives.
// local
[[nodiscard]] std::string xar_cpp_prelude_text_and_bytes(AlMap used) {
  return xar_cge_m_prelude(
    used,
    "al_string_join"("template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {\n", "  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {\n", "    std::string out; bool first = true;\n", "    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }\n", "    return out;\n", "  } else { (void)xs; (void)sep; return {}; }\n", "}\n"),
    "al_string_downcase"("inline std::string al_string_downcase(std::string s) {\n", "  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }\n", "  return s;\n", "}\n"),
    "al_string_find"("inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {\n", "  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;\n", "  const auto pos = s.find(pat, static_cast<std::size_t>(start));\n", "  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);\n", "}\n"),
    "al_string_eq_at"("inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {\n", "  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;\n", "  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;\n", "}\n"),
    "al_string_ref"("inline std::string al_string_ref(const std::string& s, int64_t idx) {\n", "  const int64_t n = static_cast<int64_t>(s.size()), k = idx < 0 ? idx + n : idx;\n", "  if (k < 0 || k >= n) throw std::out_of_range(\"al_string_ref\");\n", "  return std::string(1, s[static_cast<std::size_t>(k)]);\n", "}\n"),
    "al_sha256"("inline std::string al_sha256(const std::string&) { return std::string(32, '\\0'); }\n"),
    "al_hmac_sha256"("inline std::string al_hmac_sha256(const std::string&, const std::string&) { return std::string(32, '\\0'); }\n"),
    "al_print"("inline AlVal al_print(const AlVal&) { return nullptr; }\n"),
    "al_bytes_concat"("template <typename C> inline std::string al_bytes_concat(const C& xs) {\n", "  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {\n", "    std::string out; for (const auto& s : xs) out += al_str(s); return out;\n", "  } else { (void)xs; return {}; }\n", "}\n"),
    "al_bytes_byte"("inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }\n"),
    "al_bytes_find_byte"("inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {\n", "  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;\n", "  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));\n", "  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);\n", "}\n"),
    "al_bytes_skip_ws"("inline int64_t al_bytes_skip_ws(const std::string& s, int64_t i) {\n", "  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {\n", "    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);\n", "    if (c == 32 || c == 9 || c == 10 || c == 13) ++i; else break;\n", "  }\n", "  return i;\n", "}\n"),
    "al_bytes_scan_atom"("inline int64_t al_bytes_scan_atom(const std::string& s, int64_t i) {\n", "  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {\n", "    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);\n", "    if (c <= 32 || c == '(' || c == ')' || c == '\"' || c == ';') break;\n", "    ++i;\n", "  }\n", "  return i;\n", "}\n"),
    "al_bytes_u32_at"("inline int64_t al_bytes_u32_at(const std::string& s, int64_t i) {\n", "  if (i < 0 || static_cast<std::size_t>(i) + 4 > s.size()) return 0;\n", "  const auto k = static_cast<std::size_t>(i);\n", "  return static_cast<int64_t>(static_cast<uint32_t>(static_cast<unsigned char>(s[k])) |\n", "    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 1])) << 8) |\n", "    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 2])) << 16) |\n", "    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 3])) << 24));\n", "}\n"),
    "al_bytes_u32"("inline std::string al_bytes_u32(int64_t) { return std::string(4, '\\0'); }\n"),
    "al_bytes_u64"("inline std::string al_bytes_u64(int64_t) { return std::string(8, '\\0'); }\n"),
    "al_bytes_u16"("inline std::string al_bytes_u16(int64_t) { return std::string(2, '\\0'); }\n"),
    "al_bytes_i64"("inline std::string al_bytes_i64(int64_t) { return std::string(8, '\\0'); }\n"),
    "al_bytes_write_file"("inline AlVal al_bytes_write_file(const std::string&, const std::string&) { return nullptr; }\n"),
    "al_bytes_read_file"("inline std::string al_bytes_read_file(const std::string&) { return {}; }\n")
  );
}

/// Emit parser, system, actor, parallel and math runtime helpers.
// local
[[nodiscard]] std::string xar_cpp_prelude_runtime(AlMap used) {
  return xar_cge_m_prelude(
    used,
    "al_try"("template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }\n"),
    "al_parse_lisp"("inline AlVal al_parse_lisp(const std::string&) { return {}; }\n"),
    "al_try_parse_lisp"("inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }\n"),
    "al_read_file"("inline std::string al_read_file(const std::string&) { return {}; }\n"),
    "al_write_file"("inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }\n"),
    "al_write_stdout"("inline AlVal al_write_stdout(const std::string&) { return nullptr; }\n"),
    "al_write_stderr"("inline AlVal al_write_stderr(const std::string&) { return nullptr; }\n"),
    "al_print_err"("inline AlVal al_print_err(const AlVal&) { return nullptr; }\n"),
    "al_sys_exec"("inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }\n"),
    "al_sys_time_ns"("inline int64_t al_sys_time_ns() { return 0; }\n"),
    "al_sys_wall_seconds"("inline int64_t al_sys_wall_seconds() { return 0; }\n"),
    "al_sys_stat"("inline AlVal al_sys_stat(const std::string&) { return nullptr; }\n"),
    "al_sys_argv"("inline std::vector<std::string> al_sys_argv() { return {}; }\n"),
    "al_sys_env"("inline AlVal al_sys_env(const std::string&) { return nullptr; }\n"),
    "al_sys_mkdir"("inline int64_t al_sys_mkdir(const std::string&) { return 0; }\n"),
    "al_sys_unlink"("inline int64_t al_sys_unlink(const std::string&) { return 0; }\n"),
    "al_sys_rmdir"("inline int64_t al_sys_rmdir(const std::string&) { return 0; }\n"),
    "al_sys_exit"("[[noreturn]] inline void al_sys_exit(int64_t) { throw std::runtime_error(\"exit\"); }\n"),
    "al_sys_getpid"("inline int64_t al_sys_getpid() { return 0; }\n"),
    "al_sys_sleep_ms"("inline AlVal al_sys_sleep_ms(int64_t) { return nullptr; }\n"),
    "al_self"("inline AlPid<> al_self() { return 0; }\n"),
    "al_make_pid"("inline AlPid<> al_make_pid(int64_t, int64_t) { return 0; }\n"),
    "al_spawn"("template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }\n"),
    "al_send"("inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }\n"),
    "al_monitor"("inline AlVal al_monitor(const AlVal&) { return nullptr; }\n"),
    "al_node_listen"("template <typename... Args> inline AlVal al_node_listen(Args&&...) { return nullptr; }\n"),
    "al_node_connect"("template <typename... Args> inline AlVal al_node_connect(Args&&...) { return nullptr; }\n"),
    "al_node_send"("template <typename... Args> inline AlVal al_node_send(Args&&...) { return nullptr; }\n"),
    "al_pmap"("inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }\n"),
    "al_pfold"("inline AlVal al_pfold(const AlVal&, const AlVal&, const AlVal&) { return {}; }\n"),
    "al_abs"("template <typename T> inline auto al_abs(const T& x) { if constexpr (std::is_floating_point_v<std::decay_t<T>>) return std::fabs(x); else { const int64_t v = al_int(x); return v < 0 ? static_cast<int64_t>(0ULL - static_cast<uint64_t>(v)) : v; } }\n"),
    "al_min"("template <typename A, typename B> inline auto al_min(const A& a, const B& b) { return a < b ? a : b; }\n"),
    "al_max"("template <typename A, typename B> inline auto al_max(const A& a, const B& b) { return a > b ? a : b; }\n"),
    "al_sqrt"("inline double al_sqrt(double x) { return std::sqrt(x); }\n"),
    "al_floor"("inline double al_floor(double x) { return std::floor(x); }\n"),
    "al_ceil"("inline double al_ceil(double x) { return std::ceil(x); }\n"),
    "al_round"("inline double al_round(double x) { return std::round(x); }\n"),
    "al_jit_call"("template <typename... Args> inline AlVal al_jit_call(Args&&...) { return {}; }\n")
  );
}

/// Emit variant access and predicates after dynamic values and boxes.
// local
[[nodiscard]] std::string xar_cpp_prelude_variants(AlMap used) {
  return xar_cge_m_prelude(
    used,
    "al_get_if"("template <template <typename...> class V, typename T> struct al_is_spec_of : std::false_type {};\n", "template <template <typename...> class V, typename... Args> struct al_is_spec_of<V, V<Args...>> : std::true_type {};\n", "template <template <typename...> class V, typename... Alts> struct al_find_spec { using type = void; };\n", "template <template <typename...> class V, typename Head, typename... Tail>\n", "struct al_find_spec<V, Head, Tail...> {\n", "  using type = std::conditional_t<al_is_spec_of<V, Head>::value, Head, typename al_find_spec<V, Tail...>::type>;\n", "};\n", "template <typename T, typename U> inline const T* al_get_if(const U& x) {\n", "  using D = std::decay_t<U>;\n", "  if constexpr (std::is_same_v<D, T>) return &x;\n", "  else if constexpr (requires { std::get_if<T>(&x); }) return std::get_if<T>(&x);\n", "  else if constexpr (requires { x.ptr; std::get_if<T>(x.ptr.get()); }) return x.ptr ? std::get_if<T>(x.ptr.get()) : nullptr;\n", "  else if constexpr (requires { x.ptr; requires std::is_same_v<decltype(x.ptr), std::shared_ptr<T>>; }) return x.ptr.get();\n", "  else if constexpr (requires { x.template try_as<T>(); }) return x.template try_as<T>();\n", "  else { (void)x; return nullptr; }\n", "}\n", "template <template <typename...> class V, typename... Alts>\n", "inline auto al_get_if(const std::variant<Alts...>& x) {\n", "  using Match = typename al_find_spec<V, Alts...>::type;\n", "  if constexpr (std::is_void_v<Match>) return static_cast<const V<>*>(nullptr);\n", "  else return std::get_if<Match>(&x);\n", "}\n", "template <template <typename...> class V, typename U>\n", "inline auto al_get_if(const U& x) {\n", "  using D = std::decay_t<U>;\n", "  if constexpr (al_is_spec_of<V, D>::value) return &x;\n", "  else if constexpr (requires { x.ptr; al_get_if<V>(*x.ptr); }) {\n", "    return x.ptr ? al_get_if<V>(*x.ptr) : static_cast<decltype(al_get_if<V>(*x.ptr))>(nullptr);\n", "  } else if constexpr (requires { x.template try_as<V<>>(); }) return x.template try_as<V<>>();\n", "  else { (void)x; return static_cast<const V<>*>(nullptr); }\n", "}\n"),
    "al_is"("template <typename T, typename U> inline bool al_is(const U& x) { return al_get_if<T>(x) != nullptr; }\n", "template <template <typename...> class V, typename U> inline bool al_is(const U& x) { return al_get_if<V>(x) != nullptr; }\n")
  );
}

/// Emit selected C++20 helpers in declaration dependency order.
[[nodiscard]] AlVal xar_cpp_prelude_code(auto used) {
  return al_cat(xar_cpp_prelude_base_types(al_narrow<AlMap>(used)), xar_cpp_prelude_dynamic_value(al_narrow<AlMap>(used)), xar_cpp_prelude_value_helpers(al_narrow<AlMap>(used)), xar_cpp_prelude_arithmetic(al_narrow<AlMap>(used)), xar_cpp_prelude_list_and_scalar(al_narrow<AlMap>(used)), xar_cpp_prelude_sequences(al_narrow<AlMap>(used)), xar_cpp_prelude_maps(al_narrow<AlMap>(used)), xar_cpp_prelude_control(al_narrow<AlMap>(used)), xar_cpp_prelude_text_and_bytes(al_narrow<AlMap>(used)), xar_cpp_prelude_runtime(al_narrow<AlMap>(used)), xar_cpp_prelude_variants(al_narrow<AlMap>(used)));
}

/// Test whether byte `c` is a C++ identifier character (`[A-Za-z0-9_]`).
[[nodiscard]] AlVal xar_cpp_ident_byte_p(auto c) {
  return (((c >= int64_t{97}) && (c <= int64_t{122})) ||
    ((c >= int64_t{65}) && (c <= int64_t{90})) ||
    ((c >= int64_t{48}) && (c <= int64_t{57})) ||
    (c == int64_t{95}));
}

/// Advance `i` past C++ identifier characters `[A-Za-z0-9_]` starting inside `s`.
[[nodiscard]] AlVal xar_cpp_scan_ident_end(auto s, auto i, auto n) {
  if ((i < n) && al_truthy(xar_cpp_ident_byte_p(al_at(s, i)))) {
    return xar_cpp_scan_ident_end(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Single linear scan over `body` jumping directly between `"al_"` tokens via `string-find` to detect all referenced `al_*` helpers in one pass.
[[nodiscard]] AlVal xar_cpp_scan_al_loop(auto body, auto pos, auto n, auto hset, auto acc) {
  const auto hit = al_string_find(body, "al_", pos);
  if (hit < int64_t{0}) {
    return acc;
  } else {
    const auto prev_ok = ((hit == int64_t{0}) ||
      (!(al_truthy(xar_cpp_ident_byte_p(al_at(body, al_fx_sub(hit, int64_t{1})))))));
    const auto end = xar_cpp_scan_ident_end(body, al_fx_add(hit, int64_t{3}), n);
    const auto next_ok = al_and(
      (end < n),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto c = al_at(body, end);
          return ((c == int64_t{40}) || (c == int64_t{60}));
        }();
      }
    );
    const auto acc2 = [&]() -> AlVal {
      if (al_truthy(prev_ok) && al_truthy(next_ok)) {
        const auto tok = al_sub(body, hit, end);
        if (al_has(hset, tok)) {
          return al_put(acc, tok, true);
        } else {
          return acc;
        }
      } else {
        return acc;
      }
    }();
    return xar_cpp_scan_al_loop(body, end, n, hset, acc2);
  }
}

/// Single linear scan over `body` jumping between `"Al"` prefixes to detect `AlVal`/`AlSym`/`AlPid`/`AlPair`/`AlMap`/`AlBox`.
[[nodiscard]] AlVal xar_cpp_scan_altypes_loop(auto body, auto pos, auto n, auto tset, auto acc) {
  const auto hit = al_string_find(body, "Al", pos);
  if (hit < int64_t{0}) {
    return acc;
  } else {
    const auto prev_ok = ((hit == int64_t{0}) ||
      (!(al_truthy(xar_cpp_ident_byte_p(al_at(body, al_fx_sub(hit, int64_t{1})))))));
    const auto end = xar_cpp_scan_ident_end(body, al_fx_add(hit, int64_t{2}), n);
    const auto acc2 = [&]() -> AlVal {
      if (al_truthy(prev_ok)) {
        const auto tok = al_sub(body, hit, end);
        if (al_has(tset, tok)) {
          return al_put(acc, tok, true);
        } else {
          return acc;
        }
      } else {
        return acc;
      }
    }();
    return xar_cpp_scan_altypes_loop(body, end, n, tset, acc2);
  }
}

/// Emit typed IEEE floating-point helpers, using the float overload for the binary32 FMA.
// local
[[nodiscard]] std::string xar_cpp_fpx_prelude(AlMap used) {
  return xar_cge_m_prelude(
    used,
    "al_f64_fma"("inline double al_f64_fma(double a, double b, double c) { return std::fma(a, b, c); }\n"),
    "al_f64_floor"("inline double al_f64_floor(double x) { return std::floor(x); }\n"),
    "al_f64_ceil"("inline double al_f64_ceil(double x) { return std::ceil(x); }\n"),
    "al_f64_trunc"("inline double al_f64_trunc(double x) { return std::trunc(x); }\n"),
    "al_f32_fma"("inline double al_f32_fma(double a, double b, double c) {\n", "  return std::fma(static_cast<float>(a), static_cast<float>(b), static_cast<float>(c));\n}\n"),
    "al_f16_widen"("inline double al_f16_widen(int64_t h) {\n", "  uint64_t sign = (static_cast<uint64_t>(h) & 0x8000) << 48;\n", "  uint64_t frac = h & 1023;\n", "  unsigned exp = (h >> 10) & 31;\n", "  if (exp == 0) return (sign ? -1.0 : 1.0) * (static_cast<double>(frac) * 0x1p-24);\n", "  if (exp == 31 && frac != 0) frac |= 512; // Quiet, preserving sign and payload.\n", "  return std::bit_cast<double>(sign | (uint64_t(exp == 31 ? 2047 : exp + 1008) << 52) | (frac << 42));\n}\n"),
    "al_f16_narrow"("inline int64_t al_f16_narrow(double x) {\n", "  uint32_t bits = std::bit_cast<uint32_t>(static_cast<float>(x));\n", "  uint32_t sign = (bits >> 16) & 0x8000, exp = (bits >> 23) & 255, frac = bits & 0x7fffff;\n", "  if (exp == 255 && frac != 0) return 0x7e00;\n", "  if (exp >= 143) return sign | 0x7c00;\n", "  if (exp < 102) return sign;\n", "  unsigned shift = exp >= 113 ? 13 : 126 - exp;\n", "  uint32_t mant = exp >= 113 ? frac : frac | 0x800000;\n", "  uint32_t base = exp >= 113 ? (exp - 112) << 10 : 0;\n", "  // Add half minus one, plus the retained bit for ties-to-even.\n", "  uint32_t rounded = (mant + ((1u << (shift - 1)) - 1) + ((mant >> shift) & 1)) >> shift;\n", "  return sign | (base + rounded);\n}\n")
  );
}

/// Compute transitive helper/type dependencies via single-pass linear scanning and emit the selective C++20 runtime prelude.
[[nodiscard]] AlVal xar_cpp_render_prelude(auto body) {
  const auto n = al_len(body);
  const auto hset = xar_list_to_set(xar_cpp_helper_names());
  const auto tset = xar_list_to_set(al_list("AlVal", "AlSym", "AlPid", "AlPair", "AlMap", "AlBox"));
  const auto u0a = xar_cpp_scan_al_loop(body, int64_t{0}, n, hset, AlMap{});
  const auto u0b = al_if((al_string_find(body, "sexp(", int64_t{0}) >= int64_t{0}), [&]() { return al_put(u0a, "sexp", true); }, [&]() { return u0a; });
  const auto u0 = xar_cpp_scan_altypes_loop(body, int64_t{0}, n, tset, u0b);
  const auto u1 = al_if(al_has(u0, "al_is"), [&]() { return al_put(u0, "al_get_if", true); }, [&]() { return u0; });
  const auto u2 = al_if((al_has(u1, "al_and") || al_has(u1, "al_or")), [&]() { return al_put(u1, "al_truthy", true); }, [&]() { return u1; });
  const auto u3 = al_if((al_has(u2, "al_truthy") || al_has(u2, "al_is_list") || al_has(u2, "al_list_empty")), [&]() { return al_put(u2, "al_is_null", true); }, [&]() { return u2; });
  const auto u3b = al_if(al_has(u3, "al_is_list"), [&]() { return al_put(u3, "al_is_pair", true); }, [&]() { return u3; });
  const auto u3c = al_if(al_has(u3b, "al_is_pid"), [&]() { return al_put(u3b, "al_is_int", true); }, [&]() { return u3b; });
  const auto u4 = [&]() -> AlVal {
    if (al_has(u3c, "al_error") ||
      al_has(u3c, "al_cat") ||
      al_has(u3c, "al_string_join") ||
      al_has(u3c, "al_bytes_concat")) {
      return al_put(u3c, "al_str", true);
    } else {
      return u3c;
    }
  }();
  const auto u4b = al_if((al_has(u4, "al_at_c") || al_has(u4, "al_nth") || al_has(u4, "al_vec_ref")), [&]() { return al_put(u4, "al_at", true); }, [&]() { return u4; });
  const auto u4c = [&]() -> AlVal {
    if (al_has(u4b, "al_at") ||
      al_has(u4b, "al_vec_get_or") ||
      al_has(u4b, "al_vec_set") ||
      al_has(u4b, "al_sub") ||
      al_has(u4b, "al_abs") ||
      al_has(u4b, "al_put")) {
      return al_put(u4b, "al_int", true);
    } else {
      return u4b;
    }
  }();
  const auto u4d = al_if(al_has(u4c, "al_vec_set"), [&]() { return al_put(u4c, "al_f64", true); }, [&]() { return u4c; });
  const auto u4e = al_if(al_has(u4d, "al_member"), [&]() { return al_put(u4d, "al_equal", true); }, [&]() { return u4d; });
  const auto u5 = al_if((al_has(u4e, "al_self") || al_has(u4e, "al_make_pid") || al_has(u4e, "al_spawn")), [&]() { return al_put(u4e, "AlPid", true); }, [&]() { return u4e; });
  const auto u6 = al_if(al_has(u5, "al_cons"), [&]() { return al_put(u5, "AlPair", true); }, [&]() { return u5; });
  const auto u7 = al_if((al_has(u6, "al_put") || al_has(u6, "al_del")), [&]() { return al_put(u6, "AlMap", true); }, [&]() { return u6; });
  const auto needs_val = (al_has(u7, "AlVal") ||
    al_has(u7, "AlPair") ||
    al_has(u7, "AlMap") ||
    al_has(u7, "sexp") ||
    al_has(u7, "al_list") ||
    al_has(u7, "al_is_null") ||
    al_has(u7, "al_and") ||
    al_has(u7, "al_or") ||
    al_has(u7, "al_if") ||
    al_has(u7, "al_div") ||
    al_has(u7, "al_fx_div") ||
    al_has(u7, "al_mod") ||
    al_has(u7, "al_shl") ||
    al_has(u7, "al_shr") ||
    al_has(u7, "al_fx_add") ||
    al_has(u7, "al_fx_sub") ||
    al_has(u7, "al_fx_mul") ||
    al_has(u7, "al_fx_neg") ||
    al_has(u7, "al_neg") ||
    al_has(u7, "al_eq") ||
    al_has(u7, "al_equal") ||
    al_has(u7, "al_cons") ||
    al_has(u7, "al_head") ||
    al_has(u7, "al_tail") ||
    al_has(u7, "al_list_head_or") ||
    al_has(u7, "al_at") ||
    al_has(u7, "al_at_c") ||
    al_has(u7, "al_vec_get_or") ||
    al_has(u7, "al_vec_from_list") ||
    al_has(u7, "al_vec_make") ||
    al_has(u7, "al_sub") ||
    al_has(u7, "al_int") ||
    al_has(u7, "al_f64") ||
    al_has(u7, "al_str") ||
    al_has(u7, "al_get") ||
    al_has(u7, "al_map_get_or") ||
    al_has(u7, "al_map_fold") ||
    al_has(u7, "al_map_keys") ||
    al_has(u7, "al_map_vals") ||
    al_has(u7, "al_apply") ||
    al_has(u7, "al_error") ||
    al_has(u7, "al_big_int") ||
    al_has(u7, "al_catch_return") ||
    al_has(u7, "al_return_val") ||
    al_has(u7, "al_future") ||
    al_has(u7, "al_force") ||
    al_has(u7, "al_recv") ||
    al_has(u7, "al_recv_timeout") ||
    al_has(u7, "al_quasiquote") ||
    al_has(u7, "al_unquote") ||
    al_has(u7, "al_unquote_splice") ||
    al_has(u7, "al_values") ||
    al_has(u7, "al_reverse") ||
    al_has(u7, "al_format_sexp") ||
    al_has(u7, "al_print") ||
    al_has(u7, "al_print_err") ||
    al_has(u7, "al_bytes_write_file") ||
    al_has(u7, "al_try") ||
    al_has(u7, "al_parse_lisp") ||
    al_has(u7, "al_try_parse_lisp") ||
    al_has(u7, "al_write_file") ||
    al_has(u7, "al_write_stdout") ||
    al_has(u7, "al_write_stderr") ||
    al_has(u7, "al_sys_exec") ||
    al_has(u7, "al_sys_stat") ||
    al_has(u7, "al_sys_env") ||
    al_has(u7, "al_sys_sleep_ms") ||
    al_has(u7, "al_send") ||
    al_has(u7, "al_monitor") ||
    al_has(u7, "al_node_listen") ||
    al_has(u7, "al_node_connect") ||
    al_has(u7, "al_node_send") ||
    al_has(u7, "al_pmap") ||
    al_has(u7, "al_pfold") ||
    al_has(u7, "al_jit_call") ||
    al_has(u7, "al_assoc"));
  const auto u8 = al_if(al_truthy(needs_val), [&]() { return al_put(u7, "AlVal", true); }, [&]() { return u7; });
  const auto t21 = xar_t21_cpp_prelude(body);
  if ((al_len(al_map_keys(u8)) == int64_t{0}) && (al_len(t21) == int64_t{0})) {
    return "";
  } else {
    return al_cat("// Alien C++20 lightweight runtime declarations\n", xar_cpp_prelude_code(u8), xar_cpp_fpx_prelude(u8), t21, "\n");
  }
}

/// Check whether `needle` appears in the tiny `prelude` first before scanning `body`.
[[nodiscard]] AlVal xar_cpp_has_in_either(auto prelude, auto body, auto needle) {
  return al_or(
    xar_str_contains_p(prelude, needle),
    [&]() -> AlVal {
      return xar_str_contains_p(body, needle);
    }
  );
}

/// Emit minimal standard C++20 `#include` headers, probing the small prelude before scanning `body`.
[[nodiscard]] AlVal xar_cpp_render_includes(auto prelude, auto body) {
  const auto need_any = xar_str_contains_p(prelude, "std::any");
  const auto need_bit = xar_str_contains_p(prelude, "std::bit_cast");
  const auto need_cmath = al_or(
    xar_str_contains_p(prelude, "std::fma"),
    [&]() -> AlVal {
      return al_or(
        xar_str_contains_p(prelude, "std::isnan"),
        [&]() -> AlVal {
          return al_or(
            xar_str_contains_p(prelude, "std::sqrt"),
            [&]() -> AlVal {
              return al_or(
                xar_str_contains_p(prelude, "std::floor"),
                [&]() -> AlVal {
                  return al_or(
                    xar_str_contains_p(prelude, "std::ceil"),
                    [&]() -> AlVal {
                      return al_or(
                        xar_str_contains_p(prelude, "std::trunc"),
                        [&]() -> AlVal {
                          return al_or(
                            xar_str_contains_p(prelude, "std::round"),
                            [&]() -> AlVal {
                              return xar_str_contains_p(prelude, "std::fabs");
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
  const auto need_cstddef = al_or(
    xar_cpp_has_in_either(prelude, body, "std::size_t"),
    [&]() -> AlVal {
      return xar_cpp_has_in_either(prelude, body, "std::nullptr_t");
    }
  );
  const auto need_limits = xar_cpp_has_in_either(prelude, body, "std::numeric_limits");
  const auto need_stdexcept = al_or(
    xar_cpp_has_in_either(prelude, body, "std::runtime_error"),
    [&]() -> AlVal {
      return al_or(
        xar_str_contains_p(prelude, "std::out_of_range"),
        [&]() -> AlVal {
          return al_or(
            xar_str_contains_p(prelude, "std::overflow_error"),
            [&]() -> AlVal {
              return xar_str_contains_p(prelude, "std::domain_error");
            }
          );
        }
      );
    }
  );
  const auto need_sv = xar_str_contains_p(prelude, "std::string_view");
  const auto need_tuple = al_or(
    xar_cpp_has_in_either(prelude, body, "std::tuple"),
    [&]() -> AlVal {
      return xar_str_contains_p(body, "std::make_tuple");
    }
  );
  const auto need_tt = al_or(
    xar_str_contains_p(prelude, "std::is_"),
    [&]() -> AlVal {
      return al_or(
        xar_str_contains_p(prelude, "std::decay_t"),
        [&]() -> AlVal {
          return al_or(
            xar_str_contains_p(prelude, "std::enable_if_t"),
            [&]() -> AlVal {
              return al_or(
                xar_str_contains_p(prelude, "std::conditional_t"),
                [&]() -> AlVal {
                  return al_or(
                    xar_str_contains_p(body, "std::type_identity_t"),
                    [&]() -> AlVal {
                      return xar_str_contains_p(body, "std::decay_t");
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
  const auto need_concepts = al_or(
    xar_cpp_has_in_either(prelude, body, "std::convertible_to"),
    [&]() -> AlVal {
      return xar_cpp_has_in_either(prelude, body, "std::same_as");
    }
  );
  return al_cat((al_truthy(need_any) ? "#include <any>\n" : ""), (al_truthy(need_bit) ? "#include <bit>\n" : ""), (al_truthy(need_cmath) ? "#include <cmath>\n" : ""), (al_truthy(need_concepts) ? "#include <concepts>\n" : ""), (al_truthy(need_cstddef) ? "#include <cstddef>\n" : ""), "#include <cstdint>\n", "#include <functional>\n", (al_truthy(need_limits) ? "#include <limits>\n" : ""), "#include <memory>\n", "#include <optional>\n", (al_truthy(need_stdexcept) ? "#include <stdexcept>\n" : ""), "#include <string>\n", (al_truthy(need_sv) ? "#include <string_view>\n" : ""), (al_truthy(need_tuple) ? "#include <tuple>\n" : ""), (al_truthy(need_tt) ? "#include <type_traits>\n" : ""), "#include <unordered_map>\n", "#include <utility>\n", "#include <variant>\n", "#include <vector>\n\n");
}

/// Emit the C++20 view summary header comment and optional file-level effect summary.
[[nodiscard]] AlVal xar_cpp_render_banner(auto stats) {
  const auto df = al_at_c<0>(stats);
  const auto st = al_at_c<1>(stats);
  const auto ef = al_at_c<2>(stats);
  const auto head = al_cat("// [Alien pure view (cpp) | ", al_str(df), " fns, ", al_str(st), " structs | ", al_str(ef), " effectful]\n");
  const auto eff = xar_format_effects(stats);
  const auto eff_line = al_if(al_is_null(eff), [&]() { return ""; }, [&]() { return al_cat("// effects: ", eff, "\n"); });
  return al_cat(head, eff_line, "\n");
}

/// Record a PascalCase declared type name in `stbl`'s scope-keyed `__cpp_decl_types_*` set for C-C3 template-param disambiguation.
[[nodiscard]] AlVal xar_cpp_record_decl_type(auto mod_pfx, auto pname, auto stbl) {
  const auto key = al_if(al_is_null(mod_pfx), [&]() { return "__cpp_decl_types_top"; }, [&]() { return al_cat("__cpp_decl_types_", mod_pfx); });
  const auto cur = al_get(stbl, key);
  const auto m = al_if(al_is_null(cur), [&]() { return AlMap{}; }, [&]() { return cur; });
  return al_put(stbl, key, al_put(m, pname, true));
}

/// Extract field type expressions (or `nil` for untyped fields) from a struct/variant field list.
[[nodiscard]] AlVal xar_cpp_extract_field_tys(auto fields, auto acc) {
  if (!al_is_pair(fields)) {
    return al_reverse(acc);
  } else {
    const auto [_fs, has_ty, ty] = xar_split_typed_item(al_head(fields));
    return xar_cpp_extract_field_tys(
      al_tail(fields),
      al_cons(al_if(al_truthy(has_ty), [&]() { return ty; }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Register `<struct>-<field>` accessor mappings (and boxed field flags for `->` access) in `stbl`.
[[nodiscard]] AlVal xar_cpp_prescan_struct_accs(auto mod_pfx, auto slow, auto fields, auto box_set, auto kw, auto stbl) {
  if (!al_is_pair(fields)) {
    return stbl;
  } else {
    const auto [fsym, has_ty, ty] = xar_split_typed_item(al_head(fields));
    const auto fraw = al_str(fsym);
    const auto flow = al_string_downcase(fraw);
    const auto akey = al_if(al_is_null(mod_pfx), [&]() { return al_cat(slow, "-", flow); }, [&]() { return al_cat(mod_pfx, "/", slow, "-", flow); });
    const auto cfld = xar_cpp_sanitize_ident(fraw, kw);
    const auto s1 = xar_cpp_put_in(stbl, "__cpp_accs", akey, cfld);
    const auto is_bx = al_and(
      has_ty,
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(box_set)),
          [&]() -> AlVal {
            return al_or(
              al_and(
                al_is_sym(ty),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto [_b, nm] = xar_strip_bang(al_string_downcase(al_str(ty)));
                    return al_has(box_set, nm);
                  }();
                }
              ),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(ty),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_sym(al_head(ty)),
                      [&]() -> AlVal {
                        return [&]() -> AlVal {
                          const auto [_b, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
                          return al_has(box_set, hn);
                        }();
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
    const auto s2 = al_if(al_truthy(is_bx), [&]() { return xar_cpp_put_in(s1, "__cpp_acc_boxed", akey, true); }, [&]() { return s1; });
    return xar_cpp_prescan_struct_accs(mod_pfx, slow, al_tail(fields), box_set, kw, s2);
  }
}

/// Set `key` to `val` in the nested prescan table `stbl[tbl]`, creating that table on first use.
// local
[[nodiscard]] AlVal xar_cpp_put_in(auto stbl, auto tbl, auto key, auto val) {
  const auto m0 = al_get(stbl, tbl);
  return al_put(stbl, tbl, al_put(al_if(al_is_null(m0), [&]() { return AlMap{}; }, [&]() { return m0; }), key, val));
}

/// Register a qualified predicate entry `(cons mod-pfx pshort)` under `pkey` in `stbl["__cpp_preds"]`.
[[nodiscard]] AlVal xar_cpp_put_pred(auto pkey, auto mod_pfx, auto pshort, auto stbl) {
  return xar_cpp_put_in(stbl, "__cpp_preds", pkey, al_cons(mod_pfx, pshort));
}

/// Collect lowercased names of all `struct`/`defstruct`/`data`/`deftype` declared in a scope for boxed-accessor prescan.
[[nodiscard]] AlVal xar_cpp_prescan_scope_types(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (al_truthy(xar_str_eq2(al_str(al_head(f)), "struct", "defstruct")) ||
        al_truthy(xar_str_eq2(al_str(al_head(f)), "data", "deftype"))) &&
      (xar_proper_list_len(f) >= int64_t{2}) &&
      (al_is_sym(al_head(al_tail(f))) ||
        (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
      const auto [_ts, traw, _tps] = xar_split_type_hdr(al_head(al_tail(f)));
      return xar_cpp_prescan_scope_types(al_tail(forms), al_put(acc, al_string_downcase(traw), true));
    } else {
      return xar_cpp_prescan_scope_types(al_tail(forms), acc);
    }
  }
}

/// Record C++20 generic/single/renamed ADT variant metadata, owner types, field types, qualified predicates, and declared type names in `stbl`.
[[nodiscard]] AlVal xar_cpp_prescan_data_variants(auto vs, auto mod_pfx, auto tlow, auto tname, auto tps, auto is_multi, auto tarity, auto box_set, auto kw, auto stbl) {
  if (!al_is_pair(vs)) {
    return stbl;
  } else {
    const auto v = al_head(vs);
    const auto vraw = al_if(al_is_pair(v), [&]() { return al_str(al_head(v)); }, [&]() { return al_str(v); });
    const auto vlow = al_string_downcase(vraw);
    const auto vkey = al_if(al_is_null(mod_pfx), [&]() { return vlow; }, [&]() { return al_cat(mod_pfx, "/", vlow); });
    const auto vshort0 = xar_cpp_decl_pascal(vraw, mod_pfx, stbl, kw);
    const auto same = (al_equal(tlow, vlow) || al_equal(xar_cpp_short_type_name(tname), vshort0));
    const auto vshort = al_if((al_truthy(same) && al_truthy(is_multi)), [&]() { return al_cat(vshort0, "Variant"); }, [&]() { return vshort0; });
    const auto s0 = xar_cpp_record_decl_type(
      mod_pfx,
      vshort,
      xar_cpp_record_decl_type(
        mod_pfx,
        vshort0,
        al_put(stbl, al_cat("__cpp_vowner___adt_", vkey), tname)
      )
    );
    const auto s1 = [&]() -> AlVal {
      if (al_truthy(same) && (!al_truthy(is_multi))) {
        return al_put(s0, al_cat("__cpp_single___adt_", vkey), true);
      } else if (al_truthy(same) && al_truthy(is_multi)) {
        const auto ren = al_if(al_is_null(mod_pfx), [&]() { return vshort; }, [&]() { return al_cat(xar_cpp_fmt_mod_path(mod_pfx, kw), "::", vshort); });
        return al_put(s0, al_cat("__cpp_vrename___adt_", vkey), ren);
      } else {
        return s0;
      }
    }();
    const auto s2 = al_if((tarity > int64_t{0}), [&]() { return al_put(al_put(s1, al_cat("__cpp_vgeneric___adt_", vkey), tname), al_cat("__cpp_vtarity___adt_", vkey), tarity); }, [&]() { return s1; });
    const auto ftys = al_if(al_is_pair(v), [&]() { return xar_cpp_extract_field_tys(al_tail(v), nullptr); }, [&]() { return nullptr; });
    const auto s2b = al_if((al_is_pair(v) && (!al_is_null(ftys))), [&]() { return al_put(s2, al_cat("__cpp_vinfo___adt_", vkey), al_cons(tps, ftys)); }, [&]() { return s2; });
    const auto s3 = al_if(al_is_pair(v), [&]() { return xar_cpp_prescan_struct_accs(mod_pfx, vlow, al_tail(v), box_set, kw, s2b); }, [&]() { return s2b; });
    const auto pkey = al_if(al_is_null(mod_pfx), [&]() { return al_cat(vlow, "-p"); }, [&]() { return al_cat(mod_pfx, "/", vlow, "-p"); });
    const auto s4 = xar_cpp_put_pred(pkey, mod_pfx, vshort, s3);
    return xar_cpp_prescan_data_variants(
      al_tail(vs),
      mod_pfx,
      tlow,
      tname,
      tps,
      is_multi,
      tarity,
      box_set,
      kw,
      s4
    );
  }
}

/// Prescan C++20 structs, ADTs, type aliases, field accessors, qualified predicates, `-> bool` functions, and param types into `stbl`.
[[nodiscard]] AlVal xar_cpp_prescan_extras_loop(auto forms, auto mod_pfx, auto kw, auto stbl, auto cases, auto scope_tys, auto defined_tys) {
  if (al_is_null(forms)) {
    return stbl;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xar_cpp_prescan_extras_loop(rem, mod_pfx, kw, stbl, cases, scope_tys, defined_tys);
    } else {
      const auto hn = al_str(al_head(f));
      const auto flen = xar_proper_list_len(f);
      if (al_equal(hn, "module") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
        const auto mpfx = al_string_downcase(al_str(al_head(al_tail(f))));
        const auto mtys = xar_cpp_prescan_scope_types(al_tail(al_tail(f)), AlMap{});
        const auto s1 = xar_cpp_prescan_extras_loop(al_tail(al_tail(f)), mpfx, kw, stbl, cases, mtys, AlMap{});
        return xar_cpp_prescan_extras_loop(rem, mod_pfx, kw, s1, cases, scope_tys, defined_tys);
      } else if (al_truthy(xar_str_eq2(hn, "struct", "defstruct")) &&
        (flen >= int64_t{2}) &&
        (al_is_sym(al_head(al_tail(f))) ||
          (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
        const auto [_ssym, sraw, _tps] = xar_split_type_hdr(al_head(al_tail(f)));
        const auto slow = al_string_downcase(sraw);
        const auto menv = xar_env_with_mod(xar_cpp_env_empty(stbl), mod_pfx, AlMap{}, AlMap{});
        const auto sshort = xar_cpp_decl_pascal(sraw, mod_pfx, stbl, kw);
        const auto fields = xar_struct_fields_ctx(f, stbl, AlMap{}, xar_env_to_mod_ctx(menv));
        const auto undef_set = al_put(xar_cpp_diff_sets(al_map_keys(scope_tys), defined_tys, AlMap{}), slow, true);
        const auto s0 = xar_cpp_record_decl_type(mod_pfx, sshort, stbl);
        const auto s1 = xar_cpp_prescan_struct_accs(mod_pfx, slow, fields, undef_set, kw, s0);
        const auto pkey = al_if(al_is_null(mod_pfx), [&]() { return al_cat(slow, "-p"); }, [&]() { return al_cat(mod_pfx, "/", slow, "-p"); });
        const auto s2 = xar_cpp_put_pred(pkey, mod_pfx, sshort, s1);
        return xar_cpp_prescan_extras_loop(
          rem,
          mod_pfx,
          kw,
          s2,
          cases,
          scope_tys,
          al_put(defined_tys, slow, true)
        );
      } else if (al_truthy(xar_str_eq2(hn, "data", "deftype")) &&
        (flen >= int64_t{2}) &&
        (al_is_sym(al_head(al_tail(f))) ||
          (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
        const auto [_tsym, traw, tps0] = xar_split_type_hdr(al_head(al_tail(f)));
        const auto [vtps, _evs] = xar_partition_tparams(tps0);
        const auto vs = al_tail(al_tail(f));
        const auto tlow = al_string_downcase(traw);
        const auto stbl0 = al_if(al_equal(hn, "deftype"), [&]() { return xar_prescan_data_variants(tlow, vs, stbl, cases, mod_pfx); }, [&]() { return stbl; });
        const auto tshort = xar_cpp_decl_pascal(traw, mod_pfx, stbl0, kw);
        const auto tname = al_if(al_is_null(mod_pfx), [&]() { return tshort; }, [&]() { return al_cat(xar_cpp_fmt_mod_path(mod_pfx, kw), "::", tshort); });
        const auto is_multi = (al_is_pair(vs) && al_is_pair(al_tail(vs)));
        const auto tarity = xar_proper_list_len(vtps);
        const auto undef_set = al_put(xar_cpp_diff_sets(al_map_keys(scope_tys), defined_tys, AlMap{}), tlow, true);
        const auto s0 = xar_cpp_record_decl_type(mod_pfx, tshort, stbl0);
        const auto s0b = [&]() -> AlVal {
          if (tarity == int64_t{0}) {
            return xar_cpp_put_pred(
              al_if(al_is_null(mod_pfx), [&]() { return al_cat(tlow, "-p"); }, [&]() { return al_cat(mod_pfx, "/", tlow, "-p"); }),
              mod_pfx,
              tshort,
              s0
            );
          } else {
            return s0;
          }
        }();
        const auto s1 = xar_cpp_prescan_data_variants(
          vs,
          mod_pfx,
          tlow,
          tname,
          vtps,
          is_multi,
          tarity,
          undef_set,
          kw,
          s0b
        );
        return xar_cpp_prescan_extras_loop(
          rem,
          mod_pfx,
          kw,
          s1,
          cases,
          scope_tys,
          al_put(defined_tys, tlow, true)
        );
      } else if (al_equal(hn, "type") &&
        (flen >= int64_t{3}) &&
        (al_is_sym(al_head(al_tail(f))) ||
          (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
        const auto [_tsym, traw, tps] = xar_split_type_hdr(al_head(al_tail(f)));
        const auto cname = xar_cpp_decl_pascal(traw, mod_pfx, stbl, kw);
        const auto s0 = xar_cpp_record_decl_type(mod_pfx, cname, stbl);
        const auto s1 = [&]() -> AlVal {
          if (al_is_null(tps)) {
            const auto menv = xar_env_with_mod(xar_cpp_env_empty(s0), mod_pfx, AlMap{}, AlMap{});
            const auto rhs = xar_cpp_render_type(al_head(al_tail(al_tail(f))), kw, menv, s0);
            const auto al0 = al_get(s0, "__cpp_aliases");
            const auto al1 = al_if(al_is_null(al0), [&]() { return AlMap{}; }, [&]() { return al0; });
            const auto al2 = al_if(al_is_null(mod_pfx), [&]() { return al_put(al1, cname, rhs); }, [&]() { return al_put(al_put(al1, al_cat(mod_pfx, "::", cname), rhs), al_cat(xar_cpp_fmt_mod_path(mod_pfx, kw), "::", cname), rhs); });
            return al_put(s0, "__cpp_aliases", al2);
          } else {
            return s0;
          }
        }();
        return xar_cpp_prescan_extras_loop(rem, mod_pfx, kw, s1, cases, scope_tys, defined_tys);
      } else if ((flen >= int64_t{3}) &&
        (al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
        const auto [_fsym, fraw, tps0] = xar_split_fn_hdr(al_head(al_tail(f)));
        const auto [vtps, evs] = xar_partition_tparams(tps0);
        const auto params = al_head(al_tail(al_tail(f)));
        const auto rest = al_tail(al_tail(al_tail(f)));
        const auto evset = al_if(al_is_null(evs), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(evs, AlMap{}); });
        const auto vtpset = al_if(al_is_null(vtps), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(vtps, AlMap{}); });
        const auto ptys = al_if(al_is_pair(params), [&]() { return xar_go_extract_param_tys(params, stbl, nullptr); }, [&]() { return nullptr; });
        const auto flow = al_string_downcase(fraw);
        const auto fkey = al_if(al_is_null(mod_pfx), [&]() { return flow; }, [&]() { return al_cat(mod_pfx, "/", flow); });
        const auto s1 = al_if(al_is_null(ptys), [&]() { return stbl; }, [&]() { return xar_cpp_put_in(stbl, "__cpp_fn_ptys", fkey, std::vector<AlVal>{mod_pfx, vtpset, ptys}); });
        const auto [has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, _body] = xar_split_defun_parts_ev(rest, evset);
        const auto is_bool = al_and(
          has_ret,
          [&]() -> AlVal {
            return al_and(
              al_is_sym(raw_ret),
              [&]() -> AlVal {
                return xar_str_eq2(al_string_downcase(al_str(raw_ret)), "bool", "boolean");
              }
            );
          }
        );
        const auto is_opt = al_and(
          has_ret,
          [&]() -> AlVal {
            return (al_is_pair(raw_ret) &&
              al_is_sym(al_head(raw_ret)) &&
              al_equal(al_string_downcase(al_str(al_head(raw_ret))), "?"));
          }
        );
        const auto menv = al_if(al_is_null(mod_pfx), [&]() { return xar_cpp_env_empty(s1); }, [&]() { return xar_env_with_mod(xar_cpp_env_empty(s1), mod_pfx, AlMap{}, AlMap{}); });
        const auto is_lst = al_and(has_ret, [&]() -> AlVal { return xar_cpp_alien_ty_is_list_p(raw_ret, menv, s1); });
        const auto s2 = al_if(al_truthy(is_bool), [&]() { return xar_cpp_put_in(s1, "__cpp_fn_bool", fkey, true); }, [&]() { return s1; });
        const auto s3 = al_if(al_truthy(is_opt), [&]() { return xar_cpp_put_in(s2, "__cpp_fn_opt", fkey, true); }, [&]() { return s2; });
        const auto s4 = al_if(al_truthy(is_lst), [&]() { return xar_cpp_put_in(s3, "__cpp_fn_list", fkey, true); }, [&]() { return s3; });
        const auto s5 = [&]() -> AlVal {
          if (al_truthy(has_ret) &&
            (!al_is_null(vtps)) &&
            (!al_is_null(xar_t15_where(al_head(al_tail(f)))))) {
            return xar_cpp_put_in(s4, "__cpp_fn_t15_ret", fkey, std::vector<AlVal>{vtps, raw_ret});
          } else {
            return s4;
          }
        }();
        return xar_cpp_prescan_extras_loop(rem, mod_pfx, kw, s5, cases, scope_tys, defined_tys);
      } else {
        return xar_cpp_prescan_extras_loop(rem, mod_pfx, kw, stbl, cases, scope_tys, defined_tys);
      }
    }
  }
}

/// Entrypoint for C++20 extra prescan collecting scope types, aliases, accessors, predicates, and function signatures.
[[nodiscard]] AlVal xar_cpp_prescan_extras(auto forms, auto mod_pfx, auto kw, auto stbl, auto cases) {
  const auto stys = xar_cpp_prescan_scope_types(forms, AlMap{});
  return xar_cpp_prescan_extras_loop(forms, mod_pfx, kw, stbl, cases, stys, AlMap{});
}

/// Full C++20 rendering pipeline combining the Wave-T11 preparation, prescan, injective mangling, scope ordering, forward
/// decls, single-pass prelude, the checked exact-numeric preamble, includes, and UTF-8 hygiene.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xar_render_cpp_program_full(auto forms0, auto annotate, auto cases, auto docs) {
  const auto r = [&]() -> AlVal {
    // with-arena
    const auto [forms, info] = xar_t11_prepare(forms0, "cpp");
    const auto stats = xar_prescan_with_cases(forms, cases);
    const auto stbl_base = al_at_c<7>(stats);
    const auto kw = xar_cpp_build_mangle(forms, stbl_base);
    const auto stbl00 = xar_fix_pascal_collisions(al_put(stbl_base, "__kw_cpp", kw));
    const auto stbl0 = xar_t11_stbl(stbl00, info, "cpp");
    const auto stbl = xar_cpp_prescan_extras(forms, nullptr, kw, stbl0, cases);
    const auto banner = xar_cpp_render_banner(stats);
    const auto env0 = xar_cpp_env_seed_top_defs(forms, xar_cpp_env_empty(stbl));
    const auto body = xar_cpp_render_scope(forms, env0, stbl, annotate, docs, "t:");
    const auto numpre = xar_t11_num_prelude("cpp", stbl);
    const auto prelude0 = xar_cpp_render_prelude(al_cat(numpre, body));
    const auto prelude = al_cat(prelude0, numpre);
    const auto incs = xar_cpp_render_includes(prelude, body);
    const auto full = al_cat(prelude, body);
    const auto out = xar_cpp_fix_utf8(al_if((al_len(body) == int64_t{0}), [&]() { return al_cat(banner, incs); }, [&]() { return al_cat(banner, incs, full); }));
    return std::vector<AlVal>{
      out,
      al_at_c<0>(stats),
      al_at_c<1>(stats),
      al_at_c<2>(stats),
      xar_count_lines(out),
    };
  }();
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r), al_at_c<3>(r), al_at_c<4>(r));
}

/// Render parsed Alien forms to C++20 without raw-source docblocks.
[[nodiscard]] AlVal xar_render_cpp_program(auto forms, auto annotate, auto cases) {
  return xar_render_cpp_program_full(forms, annotate, cases, AlMap{});
}

/// Render an Alien file to C++20 using raw source text to preserve declaration casing and `///` docblocks.
[[nodiscard]] AlVal xar_render_cpp_program_src(auto src, auto forms, auto annotate) {
  return xar_render_cpp_program_full(
    forms,
    annotate,
    xar_scan_decl_cases(src),
    xar_scan_docblocks(src)
  );
}

