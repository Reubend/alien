// [Alien pure view (cpp) | 109 fns, 23 structs | 81 effectful]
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

namespace acr_ws {

struct WsWriteFrame;
struct WsWriteClose;
struct WsWriterStop;
struct WsWriteKeyUpdate;
using WsWriterCmd = std::variant<WsWriteFrame, WsWriteClose, WsWriterStop, WsWriteKeyUpdate>;
struct WsWriteAck;
using WsWriterReply = std::variant<WsWriteAck>;
struct WsReadMsg;
struct WsReaderDrainClose;
struct WsReaderStop;
struct WsReaderPumpData;
struct WsReaderPumpEof;
using WsReaderCmd = std::variant<WsReadMsg, WsReaderDrainClose, WsReaderStop, WsReaderPumpData, WsReaderPumpEof>;
struct WsReadAns;
using WsReaderReply = std::variant<WsReadAns>;
struct WsReaperAccept;
struct WsReaperTrack;
struct WsReaperClosed;
struct WsReaperStop;
using WsReaperMsg = std::variant<WsReaperAccept, WsReaperTrack, WsReaperClosed, WsReaperStop>;
struct WsReaperStopped;
using WsReaperReply = std::variant<WsReaperStopped>;

// export: wsconn, wsmessage, wsserver, wsopts, make-wsopts, wsopts-max-frame-bytes, wsopts-read-timeout-ms, wsopts-write-timeout-ms, wsopts-accept-poll-ms, wsmessage-kind, wsmessage-data, wsmessage-code, wsconn-path, wsconn-headers, wsconn-is-client, wsconn-max-frame-bytes, acr-ws-sha1, acr-ws-base64-encode, acr-ws-accept-key, acr-ws-rand-bytes, acr-ws-default-opts, acr-ws-upgrade, acr-ws-serve-opts, acr-ws-serve, acr-ws-port, acr-ws-stop, acr-ws-connect-opts, acr-ws-connect, acr-ws-send-text, acr-ws-send-binary, acr-ws-send-fragment, acr-ws-ping, acr-ws-recv, acr-ws-recv-timeout, acr-ws-close, acr-wss-serve, acr-wss-serve-opts, acr-wss-connect-pinned, acr-wss-connect-ca

// namespace net = acr_net  (import acr_net)
// namespace sup = acr_supervisor  (import acr_supervisor)
// namespace tls = acr_tls  (import acr_tls)
// namespace wire = acr_ws_wire  (import acr_ws_wire)
// namespace h1x = http1_lex  (import http1_lex)

/// Configuration options for WebSocket servers, upgrades, and clients.
/// max-frame-bytes caps both single frames and reassembled fragmented messages (default 4 MiB).
struct WsOpts {
  int64_t max_frame_bytes;
  int64_t read_timeout_ms;
  int64_t write_timeout_ms;
  int64_t accept_poll_ms;
};

[[nodiscard]] inline WsOpts make_wsopts(int64_t max_frame_bytes, int64_t read_timeout_ms, int64_t write_timeout_ms, int64_t accept_poll_ms) {
  return WsOpts{std::move(max_frame_bytes), std::move(read_timeout_ms), std::move(write_timeout_ms), std::move(accept_poll_ms)};
}

/// Full-duplex-safe actor-native WebSocket connection handle.
/// Dedicated writer and reader actors serialize concurrent sends and buffered reads across green actors.
struct WsConn {
  int64_t fd;
  bool is_client;
  int64_t max_frame_bytes;
  int64_t timeout_ms;
  AlPid<AlBox<WsWriterCmd>> writer;
  AlPid<AlBox<WsReaderCmd>> reader;
  std::string path;
  std::unordered_map<std::string, std::string> headers;
};

[[nodiscard]] inline WsConn make_wsconn(int64_t fd, bool is_client, int64_t max_frame_bytes, int64_t timeout_ms, AlPid<AlBox<WsWriterCmd>> writer, AlPid<AlBox<WsReaderCmd>> reader, std::string path, std::unordered_map<std::string, std::string> headers) {
  return WsConn{std::move(fd), std::move(is_client), std::move(max_frame_bytes), std::move(timeout_ms), std::move(writer), std::move(reader), std::move(path), std::move(headers)};
}

/// Decoded WebSocket message returned by acr-ws-recv / acr-ws-recv-timeout.
/// kind is one of 'text, 'binary, 'pong, 'close, or 'error; code is status code (0 for data/pong).
struct WsMessage {
  AlSym kind;
  std::string data;
  int64_t code;
};

[[nodiscard]] inline WsMessage make_wsmessage(AlSym kind, std::string data, int64_t code) {
  return WsMessage{std::move(kind), std::move(data), std::move(code)};
}

/// Running supervised WebSocket server handle.
struct WsServer {
  int64_t lfd;
  int64_t port;
  AlPid<sup::Supctl> sup;
  AlPid<AlBox<WsReaperMsg>> reaper;
};

[[nodiscard]] inline WsServer make_wsserver(int64_t lfd, int64_t port, AlPid<sup::Supctl> sup, AlPid<AlBox<WsReaperMsg>> reaper) {
  return WsServer{std::move(lfd), std::move(port), std::move(sup), std::move(reaper)};
}

/// Replies an actor owning a WsConn receives from the connection's dedicated writer and reader actors.
using WsConnReply = AlVal /* WsWriterReply | WsReaderReply */;

/// Messages sent to a connection's dedicated writer actor.
struct WsWriteFrame {
  AlPid<AlBox<WsWriterReply>> reply_to;
  int64_t opcode;
  bool fin;
  std::string payload;
};

struct WsWriteClose {
  AlPid<AlBox<WsWriterReply>> reply_to;
  int64_t code;
  std::string reason;
  bool shutdown_fd;
};

struct WsWriterStop {
  AlPid<AlBox<WsWriterReply>> reply_to;
};

struct WsWriteKeyUpdate {};

/// Reply from writer actor confirming whether the frame/close completed, tagged with writer pid.
struct WsWriteAck {
  AlPid<WsWriterCmd> from;
  bool ok;
  bool already_closed;
};

/// Messages sent to a connection's dedicated reader actor.
/// WsReaderPumpData / WsReaderPumpEof carry decrypted plaintext from a WSS connection's TLS pump.
struct WsReadMsg {
  AlPid<AlBox<WsReaderReply>> reply_to;
  int64_t timeout_ms;
};

struct WsReaderDrainClose {
  AlPid<AlBox<WsReaderReply>> reply_to;
  int64_t timeout_ms;
};

struct WsReaderStop {
  AlPid<AlBox<WsReaderReply>> reply_to;
};

struct WsReaderPumpData {
  std::string chunk;
};

struct WsReaderPumpEof {};

/// Reply from reader actor carrying decoded message or nil on timeout/EOF, tagged with reader pid.
/// Callers drain stale answers and kill a reader that misses its deadline, so tags never go stale.
struct WsReadAns {
  AlPid<WsReaderCmd> from;
  std::optional<WsMessage> msg;
};

/// Internal messages handled by the WebSocket server connection reaper actor.
struct WsReaperAccept {
  int64_t cfd;
};

struct WsReaperTrack {
  AlPid<WsConnReply> cpid;
  AlPid<WsWriterCmd> writer;
  AlPid<WsReaderCmd> reader;
};

struct WsReaperClosed {
  AlPid<WsConnReply> cpid;
};

struct WsReaperStop {
  AlPid<AlBox<WsReaperReply>> reply_to;
};

/// Reply from the reaper actor confirming shutdown, tagged with the reaper pid.
struct WsReaperStopped {
  AlPid<WsReaperMsg> from;
};

/// Tracked resource record for one active server connection actor.
struct WsConnTrack {
  int64_t cfd;
  std::optional<AlPid<WsWriterCmd>> writer;
  std::optional<AlPid<WsReaderCmd>> reader;
};

[[nodiscard]] inline WsConnTrack make_wsconntrack(int64_t cfd, std::optional<AlPid<WsWriterCmd>> writer, std::optional<AlPid<WsReaderCmd>> reader) {
  return WsConnTrack{std::move(cfd), std::move(writer), std::move(reader)};
}

/// Actors the reaper killed and still owes a 'down notice, kept one map per protocol so every
/// tracked handle keeps its own invariant message type.
struct WsPendingDowns {
  std::unordered_map<AlPid<WsConnReply>, bool> conns;
  std::unordered_map<AlPid<WsWriterCmd>, bool> writers;
  std::unordered_map<AlPid<WsReaderCmd>, bool> readers;
};

[[nodiscard]] inline WsPendingDowns make_wspendingdowns(std::unordered_map<AlPid<WsConnReply>, bool> conns, std::unordered_map<AlPid<WsWriterCmd>, bool> writers, std::unordered_map<AlPid<WsReaderCmd>, bool> readers) {
  return WsPendingDowns{std::move(conns), std::move(writers), std::move(readers)};
}

/// Result of reading one raw WebSocket frame from the buffered TCP stream at cursor (next-buf, next-off).
struct WsFrameOk {
  bool fin;
  int64_t rsv;
  int64_t opcode;
  bool masked;
  std::string payload;
  std::string next_buf;
  int64_t next_off;
};

struct WsFrameProtoErr {
  int64_t code;
  std::string detail;
  std::string next_buf;
  int64_t next_off;
};

struct WsFrameTimeout {
  std::string partial_buf;
  int64_t partial_off;
};

struct WsFrameEof {};

using WsFrameRes = std::variant<WsFrameOk, WsFrameProtoErr, WsFrameTimeout, WsFrameEof>;

/// Result of reading an HTTP Upgrade header block from a socket.
struct WsHdrOk {
  std::string block;
  std::string rest;
};

struct WsHdrErr {
  AlSym tag;
  std::string detail;
};

using WsHdrReadRes = std::variant<WsHdrOk, WsHdrErr>;

/// Result of gathering at least want bytes from a buffered TCP stream, preserving partial bytes on timeout.
struct WsExactOk {
  std::string data;
};

struct WsExactTimeout {
  std::string partial_buf;
};

struct WsExactErr {};

using WsExactRes = std::variant<WsExactOk, WsExactTimeout, WsExactErr>;

/// In-progress fragmented message state preserved across ws:// receive timeouts.
struct WsFragState {
  int64_t op;
  int64_t total_len;
  std::vector<std::string> parts;
  int64_t count;
};

[[nodiscard]] inline WsFragState make_wsfragstate(int64_t op, int64_t total_len, std::vector<std::string> parts, int64_t count) {
  return WsFragState{std::move(op), std::move(total_len), std::move(parts), std::move(count)};
}

/// One-slot auto-Pong credit window for ws:// reader (mirrors WssRd pong-out/pong-pend, RFC 6455 5.5.3).
struct WsPongWin {
  bool out;
  std::optional<std::string> pend;
};

[[nodiscard]] inline WsPongWin make_wspongwin(bool out, std::optional<std::string> pend) {
  return WsPongWin{std::move(out), std::move(pend)};
}

/// Outcome of one ws-read-message-loop invocation: decoded message, leftover cursor, fragment state, pong window, and terminal flag.
struct WsReadStep {
  std::optional<WsMessage> msg;
  std::string next_buf;
  int64_t next_off;
  WsFragState frag;
  WsPongWin pong;
  bool terminal;
};

[[nodiscard]] inline WsReadStep make_wsreadstep(std::optional<WsMessage> msg, std::string next_buf, int64_t next_off, WsFragState frag, WsPongWin pong, bool terminal) {
  return WsReadStep{std::move(msg), std::move(next_buf), std::move(next_off), std::move(frag), std::move(pong), std::move(terminal)};
}

/// Result of reading an HTTP Upgrade header block from a TLS stream; both carry the latest TLS state.
struct WssTlsHdrOk {
  tls::Tlsconnection tconn;
  std::string block;
  std::string rest;
};

struct WssTlsHdrErr {
  tls::Tlsconnection tconn;
  AlSym tag;
  std::string detail;
};

using WssTlsHdr = std::variant<WssTlsHdrOk, WssTlsHdrErr>;

/// Result of parsing one WebSocket frame from buffered plaintext: bytes still needed past the offset,
/// a complete frame and the bytes it used, or a protocol error with its close code.
struct WssParseNeed {
  int64_t need;
};

struct WssParseFrame {
  bool fin;
  int64_t opcode;
  std::string payload;
  int64_t used;
};

struct WssParseErr {
  int64_t code;
  std::string detail;
};

using WssParse = std::variant<WssParseNeed, WssParseFrame, WssParseErr>;

/// Messages accepted by a WSS TLS pump actor: credits returned by the reader as it consumes chunks.
struct WssPumpCredit {
  int64_t n;
};

using WssPumpCmd = std::variant<WssPumpCredit>;

/// WSS reader buffering state: plaintext buf from off, unjoined chunks (newest first) with their byte
/// count, bytes needed for progress, fragmented-message reassembly, pump EOF / terminal flags, and the
/// auto-Pong window: whether a Pong awaits the writer's acknowledgement, and the latest unanswered Ping.
struct WssRd {
  std::string buf;
  int64_t off;
  std::vector<std::string> pend;
  int64_t pend_len;
  int64_t need;
  int64_t frag_op;
  int64_t frag_len;
  std::vector<std::string> frag_parts;
  int64_t frag_count;
  bool eof;
  bool closed;
  bool pong_out;
  std::optional<std::string> pong_pend;
};

[[nodiscard]] inline WssRd make_wssrd(std::string buf, int64_t off, std::vector<std::string> pend, int64_t pend_len, int64_t need, int64_t frag_op, int64_t frag_len, std::vector<std::string> frag_parts, int64_t frag_count, bool eof, bool closed, bool pong_out, std::optional<std::string> pong_pend) {
  return WssRd{std::move(buf), std::move(off), std::move(pend), std::move(pend_len), std::move(need), std::move(frag_op), std::move(frag_len), std::move(frag_parts), std::move(frag_count), std::move(eof), std::move(closed), std::move(pong_out), std::move(pong_pend)};
}

/// One reader step: the updated buffering state and the message to deliver (nil on timeout or EOF).
struct WssRdOut {
  WssRd st;
  std::optional<WsMessage> msg;
};

[[nodiscard]] inline WssRdOut make_wssrdout(WssRd st, std::optional<WsMessage> msg) {
  return WssRdOut{std::move(st), std::move(msg)};
}

struct WsOpts;
struct WsConn;
struct WsMessage;
struct WsServer;
struct WsConnTrack;
struct WsPendingDowns;
struct WsFragState;
struct WsPongWin;
struct WsReadStep;
struct WssRd;
struct WssRdOut;
[[nodiscard]] std::string ws_join_chunks(std::vector<std::string> chunks);
[[nodiscard]] int64_t wss_ms_left(int64_t deadline_ns);
[[nodiscard]] int64_t wss_deadline(int64_t timeout_ms);
[[nodiscard]] WssParse wss_parse_frame(std::string buf, int64_t off, bool is_client, int64_t max_frame_bytes);
[[nodiscard]] int64_t wss_max_fragments();
[[nodiscard]] bool wss_post_frame(AlPid<WsWriterCmd> writer, int64_t opcode, std::string payload);
[[nodiscard]] bool wss_post_close(AlPid<WsWriterCmd> writer, int64_t code, std::string reason, bool shutdown);
[[nodiscard]] WssRdOut wss_rd_next(WssRd st, bool is_client, int64_t max_frame_bytes, AlPid<WsWriterCmd> writer, std::optional<AlPid<WssPumpCmd>> pump, int64_t deadline_ns);

/// Compute the raw 20-byte SHA-1 digest of msg (RFC 3174).
[[nodiscard]] std::string acr_ws_sha1(std::string msg) {
  return wire::acr_ws_sha1(msg);
}

/// Encode raw byte string data using standard RFC 4648 Base64 with '=' padding.
[[nodiscard]] std::string acr_ws_base64_encode(std::string data) {
  return wire::acr_ws_base64_encode(data);
}

/// Compute RFC 6455 Sec-WebSocket-Accept = Base64(SHA-1(key + GUID)).
[[nodiscard]] std::string acr_ws_accept_key(std::string client_key) {
  return wire::acr_ws_accept_key(client_key);
}

/// Generate n cryptographic random bytes from the OS CSPRNG (0 <= n <= 1048576).
// effects: !fs-ro
[[nodiscard]] std::string acr_ws_rand_bytes(int64_t n) {
  return wire::acr_ws_rand_bytes(n);
}

/// Return the last n bytes of s (or all of s when shorter) for O(N) delimiter overlap probing.
// local
[[nodiscard]] std::string ws_tail(std::string s, int64_t n) {
  const auto m = al_len(s);
  if (m <= n) {
    return s;
  } else {
    return al_sub(s, al_fx_sub(m, n), m);
  }
}

/// Timeout for the next header read: -1 (wait forever) for the infinite deadline -1, 0 once it expired.
// local
// effects: !io
[[nodiscard]] int64_t ws_hdr_ms_left(int64_t deadline_ns) {
  if (deadline_ns < int64_t{0}) {
    return int64_t{-1};
  } else {
    return wss_ms_left(deadline_ns);
  }
}

/// Split a completed HTTP Upgrade header buffer at "\r\n\r\n" offset idx, failing closed above max-bytes.
// local
[[nodiscard]] WsHdrReadRes ws_hdr_split(std::string full, int64_t idx, int64_t max_bytes) {
  if (idx > max_bytes) {
    return WsHdrErr{al_sym("too-large"), "header too large"};
  } else {
    const auto after = al_fx_add(idx, int64_t{4});
    const auto flen = al_len(full);
    return WsHdrOk{al_sub(full, int64_t{0}, idx), ((after == flen) ? al_str("") : al_str(al_sub(full, after, flen)))};
  }
}

/// O(N) gather loop behind read-http-hdr-block: accumulates chunks in parts and probes only (tail + chunk)
/// for "\r\n\r\n" under one monotonic deadline-ns (prevents quadratic copying on 1-byte TCP trickles).
// local
// effects: !io
[[nodiscard]] WsHdrReadRes read_http_hdr_gather(int64_t fd, std::vector<std::string> parts, int64_t total, std::string tail, int64_t max_bytes, int64_t deadline_ns) {
  const auto ms = ws_hdr_ms_left(deadline_ns);
  if (total >= al_fx_add(max_bytes, int64_t{4})) {
    return WsHdrErr{al_sym("too-large"), "header too large"};
  } else if (ms == int64_t{0}) {
    return WsHdrErr{al_sym("timeout"), "header read timeout"};
  } else {
    const auto rem = al_fx_sub(al_fx_add(max_bytes, int64_t{4}), total);
    const auto want = al_if((rem < int64_t{4096}), [&]() { return rem; }, [&]() { return int64_t{4096}; });
    const auto chunk = net::acr_tcp_read_opt(fd, want, ms);
    if (al_is_null(chunk)) {
      return WsHdrErr{al_sym("timeout"), "header read timeout"};
    } else if (al_len(chunk) == int64_t{0}) {
      return WsHdrErr{al_sym("eof"), ((total == int64_t{0}) ? al_str("unexpected eof") : al_str("unexpected eof in headers"))};
    } else {
      const auto probe = al_if((al_len(tail) == int64_t{0}), [&]() { return chunk; }, [&]() { return al_cat(tail, chunk); });
      const auto k = al_string_find(probe, "\r\n\r\n", int64_t{0});
      const auto next_parts = al_cons(chunk, parts);
      const auto next_total = al_fx_add(total, al_len(chunk));
      if (k >= int64_t{0}) {
        return ws_hdr_split(
          ws_join_chunks(next_parts),
          al_fx_add(al_fx_sub(total, al_len(tail)), k),
          max_bytes
        );
      } else {
        return read_http_hdr_gather(
          fd,
          next_parts,
          next_total,
          ws_tail(probe, int64_t{3}),
          max_bytes,
          deadline_ns
        );
      }
    }
  }
}

/// Read HTTP headers until "\r\n\r\n" (bounded by max-bytes and one deadline of timeout-ms across all reads,
/// like the WSS handshake, so a 1-byte trickle cannot hold the handshake open or cause O(N^2) copying).
// local
// effects: !io
[[nodiscard]] WsHdrReadRes read_http_hdr_block(int64_t fd, std::string buf, int64_t max_bytes, int64_t timeout_ms, int64_t scan_from) {
  const auto blen = al_len(buf);
  const auto idx = ((blen == int64_t{0}) ? int64_t{-1} : al_string_find(buf, "\r\n\r\n", scan_from));
  if (idx >= int64_t{0}) {
    return ws_hdr_split(buf, idx, max_bytes);
  } else if (blen >= al_fx_add(max_bytes, int64_t{4})) {
    return WsHdrErr{al_sym("too-large"), "header too large"};
  } else {
    return read_http_hdr_gather(
      fd,
      al_if((blen == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(buf); }),
      blen,
      ws_tail(buf, int64_t{3}),
      max_bytes,
      wss_deadline(timeout_ms)
    );
  }
}

/// Return an empty ws:// fragmentation state.
// local
[[nodiscard]] WsFragState ws_empty_frag() {
  return make_wsfragstate(int64_t{0}, int64_t{0}, nullptr, int64_t{0});
}

/// Return an idle ws:// auto-Pong credit window with no Pong in flight.
// local
[[nodiscard]] WsPongWin ws_empty_pong() {
  return make_wspongwin(nullptr, nullptr);
}

/// Retire one in-flight ws:// Pong on writer ack: dispatch the latest queued Ping payload if any, unless closed.
// local
// effects: !actors
[[nodiscard]] WsPongWin ws_pong_acked(WsPongWin pw, AlPid<WsWriterCmd> writer, bool closed) {
  const auto pending = pw.pend;
  if (closed) {
    return ws_empty_pong();
  } else if (al_is_null(pending)) {
    return make_wspongwin(nullptr, nullptr);
  } else {
    (void)(wss_post_frame(writer, int64_t{10}, pending));
    return make_wspongwin(true, nullptr);
  }
}

/// Non-blockingly drain ready writer acknowledgements in the ws:// reader mailbox to free Pong credit.
// local
// effects: !actors
[[nodiscard]] WsPongWin ws_pong_drain_acks(WsPongWin pw, AlPid<WsWriterCmd> writer) {
  const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
  if (al_is_null(xar_msg)) {
    return pw;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<WsWriteAck>(xar_m)) {
      (void)xar_v;
      return ws_pong_drain_acks(ws_pong_acked(pw, writer, false), writer);
    }
    return {};
  }
}

/// Answer a ws:// Ping with at most one in-flight Pong (RFC 6455 5.5.3), never blocking on writer backpressure.
// local
// effects: !actors
[[nodiscard]] WsPongWin ws_queue_pong(WsPongWin pw, AlPid<WsWriterCmd> writer, std::string payload) {
  const auto pw1 = ws_pong_drain_acks(pw, writer);
  if (al_truthy(pw1.out)) {
    return make_wspongwin(true, payload);
  } else {
    (void)(wss_post_frame(writer, int64_t{10}, payload));
    return make_wspongwin(true, nullptr);
  }
}

/// Join a reversed chunk list into one contiguous byte string.
// local
[[nodiscard]] std::string ws_join_chunks(std::vector<std::string> chunks) {
  if (al_list_empty(chunks)) {
    return "";
  } else if (al_list_empty(al_tail(chunks))) {
    return al_head(chunks);
  } else {
    return al_bytes_concat(al_reverse(chunks));
  }
}

/// Convert a relative ws:// read timeout-ms to a deadline token: -1 infinite, -2 non-blocking poll (0), or >= 0 ns.
// local
// effects: !io
[[nodiscard]] int64_t ws_read_deadline(int64_t timeout_ms) {
  if (timeout_ms < int64_t{0}) {
    return int64_t{-1};
  } else if (timeout_ms == int64_t{0}) {
    return int64_t{-2};
  } else {
    return wss_deadline(timeout_ms);
  }
}

/// True when a non-blocking poll (-2) has completed one step or a monotonic deadline-ns has elapsed.
// local
// effects: !io
[[nodiscard]] bool ws_deadline_expired_p(int64_t deadline_ns) {
  return ((deadline_ns == int64_t{-2}) ||
    ((deadline_ns >= int64_t{0}) && (wss_ms_left(deadline_ns) == int64_t{0})));
}

/// Read from fd into reversed chunk list until at least want bytes are gathered, preserving all
/// already-read bytes on timeout. deadline-ns is -1 (infinite), -2 (non-blocking MSG_DONTWAIT), or >= 0.
// local
// effects: !io
[[nodiscard]] WsExactRes read_at_least_more(int64_t fd, int64_t want, int64_t got, int64_t deadline_ns, std::vector<std::string> chunks) {
  if (got >= want) {
    return WsExactOk{ws_join_chunks(chunks)};
  } else {
    const auto rem = al_fx_sub(want, got);
    const auto ask = [&]() -> AlVal {
      if (rem < int64_t{4096}) {
        return int64_t{4096};
      } else if (rem > int64_t{65536}) {
        return int64_t{65536};
      } else {
        return rem;
      }
    }();
    const auto ms = [&]() -> AlVal {
      if (deadline_ns == int64_t{-1}) {
        return int64_t{-1};
      } else if (deadline_ns == int64_t{-2}) {
        return int64_t{0};
      } else {
        return wss_ms_left(deadline_ns);
      }
    }();
    const auto chunk = al_if(((deadline_ns >= int64_t{0}) && (ms == int64_t{0})), [&]() { return nullptr; }, [&]() { return net::acr_tcp_read_opt(fd, ask, ms); });
    if (al_is_null(chunk)) {
      return WsExactTimeout{ws_join_chunks(chunks)};
    } else if (al_len(chunk) == int64_t{0}) {
      return WsExactErr{};
    } else {
      return read_at_least_more(
        fd,
        want,
        al_fx_add(got, al_len(chunk)),
        deadline_ns,
        al_cons(chunk, chunks)
      );
    }
  }
}

/// Write complete string data to fd within timeout-ms, returning t iff every byte was sent.
// local
// effects: !io
[[nodiscard]] bool tcp_write_all(int64_t fd, std::string data, int64_t timeout_ms) {
  const auto nw = net::acr_tcp_write_opt(fd, data, timeout_ms);
  return ((!al_is_null(nw)) && (nw == al_len(data)));
}

/// Read and validate one RFC 6455 frame from fd + buf[off..) in O(wire) time using wss-parse-frame:
/// advances off in place without copying the unread remainder, compacting only when more bytes are needed.
// local
// effects: !io
[[nodiscard]] WsFrameRes read_one_frame(int64_t fd, std::string buf, int64_t off, bool is_client, int64_t max_frame_bytes, int64_t deadline_ns) {
  const auto xar_m = wss_parse_frame(buf, off, is_client, max_frame_bytes);
  if (const auto* xar_v = al_get_if<WssParseFrame>(xar_m)) {
    const auto fin = xar_v->fin;
    const auto opcode = xar_v->opcode;
    const auto payload = xar_v->payload;
    const auto used = xar_v->used;
    const auto off1 = al_fx_add(off, used);
    const auto blen = al_len(buf);
    if (off1 == blen) {
      return WsFrameOk{al_truthy(fin), int64_t{0}, opcode, false, payload, "", int64_t{0}};
    } else {
      return WsFrameOk{al_truthy(fin), int64_t{0}, opcode, false, payload, buf, off1};
    }
  }
  if (const auto* xar_v = al_get_if<WssParseErr>(xar_m)) {
    const auto code = xar_v->code;
    const auto detail = xar_v->detail;
    return WsFrameProtoErr{code, detail, buf, off};
  }
  if (const auto* xar_v = al_get_if<WssParseNeed>(xar_m)) {
    const auto need = xar_v->need;
    const auto blen = al_len(buf);
    const auto rest = al_if((off == int64_t{0}), [&]() { return buf; }, [&]() { return al_sub(buf, off, blen); });
    const auto rlen = al_len(rest);
    const auto xar_m_2 = read_at_least_more(
      fd,
      need,
      rlen,
      deadline_ns,
      al_if((rlen == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(rest); })
    );
    if (const auto* xar_v_2 = al_get_if<WsExactOk>(xar_m_2)) {
      const auto buf1 = xar_v_2->data;
      return read_one_frame(fd, buf1, int64_t{0}, is_client, max_frame_bytes, deadline_ns);
    }
    if (const auto* xar_v_2 = al_get_if<WsExactTimeout>(xar_m_2)) {
      const auto partial = xar_v_2->partial_buf;
      return WsFrameTimeout{partial, int64_t{0}};
    }
    if (const auto* xar_v_2 = al_get_if<WsExactErr>(xar_m_2)) {
      (void)xar_v_2;
      return WsFrameEof{};
    }
    return {};
  }
  return {};
}

/// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p):
/// registration-free local actor liveness check (no monitor allocation per send/recv).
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

/// Discard writer acknowledgements left over from an earlier timed-out request (requests are synchronous).
// local
// effects: !actors
[[nodiscard]] bool ws_flush_write_acks() {
  const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
  if (al_is_null(xar_msg)) {
    return true;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<WsWriteAck>(xar_m)) {
      (void)xar_v;
      return ws_flush_write_acks();
    }
    return false;
  }
}

/// Wait up to rem-ms for writer's acknowledgement, checking liveness on doubling slices so a closed or
/// crashed writer returns nil promptly instead of stalling for 30 s.
// local
// effects: !actors
[[nodiscard]] bool ws_await_write_ack(AlPid<WsWriterCmd> writer, int64_t slice_ms, int64_t rem_ms) {
  if (rem_ms <= int64_t{0}) {
    return false;
  } else {
    const auto w = ((rem_ms < slice_ms) ? rem_ms : slice_ms);
    const auto st = [&]() -> AlVal {
      const auto xar_msg = al_recv_timeout(w); // recv-match
      if (al_is_null(xar_msg)) {
        return al_sym("wait");
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (const auto* xar_v = al_get_if<WsWriteAck>(xar_m)) {
          const auto from = xar_v->from;
          const auto ok = xar_v->ok;
          if (al_equal(from, writer)) {
            if (al_truthy(ok)) {
              return al_sym("ok");
            } else {
              return al_sym("fail");
            }
          }
        }
        return nullptr;
      }
    }();
    if (al_eq(st, al_sym("ok"))) {
      return true;
    } else if (al_eq(st, al_sym("fail"))) {
      return false;
    } else if (_x_acr_rt_pid_alive(writer)) {
      return ws_await_write_ack(
        writer,
        al_if((slice_ms < int64_t{500}), [&]() { return al_fx_mul(slice_ms, int64_t{2}); }, [&]() { return int64_t{500}; }),
        al_fx_sub(rem_ms, w)
      );
    } else {
      const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
      if (al_is_null(xar_msg)) {
        return false;
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (const auto* xar_v = al_get_if<WsWriteAck>(xar_m)) {
          const auto from = xar_v->from;
          const auto ok = xar_v->ok;
          if (al_equal(from, writer)) {
            return al_truthy(ok);
          }
        }
        return false;
      }
    }
  }
}

/// Synchronously request writer actor to transmit one frame, returning t on success (nil immediately if dead).
// local
// effects: !actors
[[nodiscard]] bool writer_send_frame(AlPid<WsWriterCmd> writer, int64_t opcode, bool fin, std::string payload) {
  (void)(ws_flush_write_acks());
  if (!_x_acr_rt_pid_alive(writer)) {
    return false;
  } else {
    const auto me = al_self();
    (void)(al_send(writer, WsWriteFrame{me, opcode, fin, payload}));
    return ws_await_write_ack(writer, int64_t{50}, int64_t{30000});
  }
}

/// Dedicated per-connection writer actor serializing all outgoing frames and close handshake on fd.
// local
// effects: (!io !fs-ro !actors)
[[nodiscard]] AlSym ws_writer_loop(int64_t fd, bool is_client, int64_t write_tmo, bool close_sent, bool fd_closed, std::optional<AlPid<WsConnReply>> owner) {
  const auto wself = al_self();
  const auto xar_msg = al_recv(); // recv-match
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    const auto reason = al_head(al_tail(al_tail(xar_msg)));
    if ((!al_is_null(owner)) && al_equal(p, owner)) {
      if (al_eq(reason, al_sym("normal")) && (!fd_closed)) {
        (void)(net::acr_tcp_close(fd));
      }
      return al_sym("owner-down");
    }
  }
  if (const auto* xar_v = al_get_if<WsWriteFrame>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto opcode = xar_v->opcode;
    const auto fin = xar_v->fin;
    const auto payload = xar_v->payload;
    if (close_sent || fd_closed) {
      (void)(al_send(reply_to, WsWriteAck{wself, false, true}));
      return ws_writer_loop(fd, is_client, write_tmo, close_sent, fd_closed, owner);
    } else {
      const auto mask4 = al_if(is_client, [&]() { return acr_ws_rand_bytes(int64_t{4}); }, [&]() { return ""; });
      const auto wire_2 = wire::encode_ws_frame(opcode, fin, is_client, mask4, payload);
      const auto ok = tcp_write_all(fd, wire_2, write_tmo);
      (void)(al_send(reply_to, WsWriteAck{wself, al_truthy(ok), false}));
      return ws_writer_loop(fd, is_client, write_tmo, close_sent, fd_closed, owner);
    }
  }
  if (const auto* xar_v = al_get_if<WsWriteClose>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto code = xar_v->code;
    const auto reason = xar_v->reason;
    const auto shutdown_fd = xar_v->shutdown_fd;
    const auto already = close_sent;
    const auto ok = [&]() -> AlVal {
      if (close_sent || fd_closed) {
        return true;
      } else {
        const auto payload = wire::encode_close_payload(code, reason);
        const auto mask4 = al_if(is_client, [&]() { return acr_ws_rand_bytes(int64_t{4}); }, [&]() { return ""; });
        const auto wire_2 = wire::encode_ws_frame(int64_t{8}, true, is_client, mask4, payload);
        return tcp_write_all(fd, wire_2, write_tmo);
      }
    }();
    [[maybe_unused]] const auto _cl = al_if((al_truthy(shutdown_fd) && (!fd_closed)), [&]() { return net::acr_tcp_close(fd); }, [&]() { return nullptr; });
    const auto next_closed = al_or(fd_closed, [&]() -> AlVal { return shutdown_fd; });
    (void)(al_send(reply_to, WsWriteAck{wself, al_truthy(ok), al_truthy(already)}));
    return ws_writer_loop(fd, is_client, write_tmo, true, al_truthy(next_closed), owner);
  }
  if (const auto* xar_v = al_get_if<WsWriterStop>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    if (!fd_closed) {
      (void)(net::acr_tcp_close(fd));
    }
    (void)(al_send(reply_to, WsWriteAck{wself, true, true}));
    return al_sym("stopped");
  }
  return ws_writer_loop(fd, is_client, write_tmo, close_sent, fd_closed, owner);
}

/// Read one complete WebSocket message (handling fragmentation, credit-bounded auto-Pong on Ping, and
/// Close reply) under one shared monotonic deadline-ns (-1 = infinite, -2 = non-blocking poll, >= 0 = ns)
/// so Ping floods or Slowloris frames cannot stretch a receive past its timeout while preserving partial
/// cursor, fragment state, and in-flight Pong state across timeouts.
// local
// effects: (!io !actors)
[[nodiscard]] WsReadStep ws_read_message_loop(int64_t fd, std::string buf, int64_t off, bool is_client, int64_t max_frame_bytes, int64_t deadline_ns, AlPid<WsWriterCmd> writer, WsFragState frag, WsPongWin pong) {
  const auto frag_op = frag.op;
  const auto frag_len = frag.total_len;
  const auto frag_parts = frag.parts;
  const auto frag_count = frag.count;
  const auto xar_m = read_one_frame(fd, buf, off, is_client, max_frame_bytes, deadline_ns);
  if (const auto* xar_v = al_get_if<WsFrameTimeout>(xar_m)) {
    const auto partial_buf = xar_v->partial_buf;
    const auto partial_off = xar_v->partial_off;
    return make_wsreadstep(nullptr, partial_buf, partial_off, frag, pong, nullptr);
  }
  if (const auto* xar_v = al_get_if<WsFrameEof>(xar_m)) {
    (void)xar_v;
    return make_wsreadstep(nullptr, "", int64_t{0}, ws_empty_frag(), ws_empty_pong(), true);
  }
  if (const auto* xar_v = al_get_if<WsFrameProtoErr>(xar_m)) {
    const auto code = xar_v->code;
    const auto detail = xar_v->detail;
    const auto buf1 = xar_v->next_buf;
    const auto off1 = xar_v->next_off;
    (void)(wss_post_close(writer, code, detail, false));
    return make_wsreadstep(
      make_wsmessage(al_sym("error"), detail, code),
      buf1,
      off1,
      ws_empty_frag(),
      ws_empty_pong(),
      true
    );
  }
  if (const auto* xar_v = al_get_if<WsFrameOk>(xar_m)) {
    const auto fin = xar_v->fin;
    [[maybe_unused]] const auto _rsv = xar_v->rsv;
    const auto opcode = xar_v->opcode;
    [[maybe_unused]] const auto _masked = xar_v->masked;
    const auto payload = xar_v->payload;
    const auto buf1 = xar_v->next_buf;
    const auto off1 = xar_v->next_off;
    if (opcode == int64_t{9}) {
      const auto pong1 = ws_queue_pong(pong, writer, payload);
      if (ws_deadline_expired_p(deadline_ns)) {
        return make_wsreadstep(nullptr, buf1, off1, frag, pong1, nullptr);
      } else {
        return ws_read_message_loop(
          fd,
          buf1,
          off1,
          is_client,
          max_frame_bytes,
          deadline_ns,
          writer,
          frag,
          pong1
        );
      }
    } else if (opcode == int64_t{10}) {
      if (frag_op > int64_t{0}) {
        if (ws_deadline_expired_p(deadline_ns)) {
          return make_wsreadstep(nullptr, buf1, off1, frag, pong, nullptr);
        } else {
          return ws_read_message_loop(
            fd,
            buf1,
            off1,
            is_client,
            max_frame_bytes,
            deadline_ns,
            writer,
            frag,
            pong
          );
        }
      } else {
        return make_wsreadstep(
          make_wsmessage(al_sym("pong"), payload, int64_t{0}),
          buf1,
          off1,
          ws_empty_frag(),
          pong,
          nullptr
        );
      }
    } else if (opcode == int64_t{8}) {
      const auto plen = al_len(payload);
      if (plen == int64_t{0}) {
        (void)(wss_post_close(writer, int64_t{0}, "", false));
        return make_wsreadstep(
          make_wsmessage(al_sym("close"), "", int64_t{1005}),
          buf1,
          off1,
          ws_empty_frag(),
          ws_empty_pong(),
          true
        );
      } else if (plen == int64_t{1}) {
        (void)(wss_post_close(writer, int64_t{1002}, "invalid close payload length", false));
        return make_wsreadstep(
          make_wsmessage(al_sym("error"), "invalid close payload length", int64_t{1002}),
          buf1,
          off1,
          ws_empty_frag(),
          ws_empty_pong(),
          true
        );
      } else {
        const auto code = wire::u16_be_at(payload, int64_t{0});
        const auto reason = al_if((plen > int64_t{2}), [&]() { return al_sub(payload, int64_t{2}, plen); }, [&]() { return ""; });
        if (!al_truthy(wire::ws_valid_close_code_p(code))) {
          (void)(wss_post_close(writer, int64_t{1002}, "invalid close status code", false));
          return make_wsreadstep(
            make_wsmessage(al_sym("error"), "invalid close status code", int64_t{1002}),
            buf1,
            off1,
            ws_empty_frag(),
            ws_empty_pong(),
            true
          );
        } else if (!al_truthy(wire::ws_valid_utf8_p(reason))) {
          (void)(wss_post_close(writer, int64_t{1007}, "invalid UTF-8 in close reason", false));
          return make_wsreadstep(
            make_wsmessage(al_sym("error"), "invalid UTF-8 in close reason", int64_t{1007}),
            buf1,
            off1,
            ws_empty_frag(),
            ws_empty_pong(),
            true
          );
        } else {
          (void)(wss_post_close(writer, code, reason, false));
          return make_wsreadstep(
            make_wsmessage(al_sym("close"), reason, code),
            buf1,
            off1,
            ws_empty_frag(),
            ws_empty_pong(),
            true
          );
        }
      }
    } else if (opcode == int64_t{0}) {
      if (frag_op == int64_t{0}) {
        (void)(wss_post_close(writer, int64_t{1002}, "unexpected continuation frame", false));
        return make_wsreadstep(
          make_wsmessage(al_sym("error"), "unexpected continuation frame", int64_t{1002}),
          buf1,
          off1,
          ws_empty_frag(),
          ws_empty_pong(),
          true
        );
      } else if (al_len(payload) > al_fx_sub(max_frame_bytes, frag_len)) {
        (void)(wss_post_close(
          writer,
          int64_t{1009},
          "fragmented message exceeds max-frame-bytes",
          false
        ));
        return make_wsreadstep(
          make_wsmessage(
            al_sym("error"),
            "fragmented message exceeds max-frame-bytes",
            int64_t{1009}
          ),
          buf1,
          off1,
          ws_empty_frag(),
          ws_empty_pong(),
          true
        );
      } else if (frag_count >= wss_max_fragments()) {
        (void)(wss_post_close(writer, int64_t{1009}, "fragmented message has too many frames", false));
        return make_wsreadstep(
          make_wsmessage(al_sym("error"), "fragmented message has too many frames", int64_t{1009}),
          buf1,
          off1,
          ws_empty_frag(),
          ws_empty_pong(),
          true
        );
      } else {
        const auto parts1 = al_if((al_len(payload) == int64_t{0}), [&]() { return frag_parts; }, [&]() { return al_cons(payload, frag_parts); });
        const auto frag1 = make_wsfragstate(
          frag_op,
          al_fx_add(frag_len, al_len(payload)),
          parts1,
          al_fx_add(frag_count, int64_t{1})
        );
        if (al_truthy(fin)) {
          const auto full = al_bytes_concat(al_reverse(parts1));
          if ((frag_op == int64_t{1}) && (!al_truthy(wire::ws_valid_utf8_p(full)))) {
            (void)(wss_post_close(writer, int64_t{1007}, "invalid UTF-8 in text message", false));
            return make_wsreadstep(
              make_wsmessage(al_sym("error"), "invalid UTF-8 in text message", int64_t{1007}),
              buf1,
              off1,
              ws_empty_frag(),
              ws_empty_pong(),
              true
            );
          } else {
            const auto kind = ((frag_op == int64_t{1}) ? al_sym("text") : al_sym("binary"));
            return make_wsreadstep(
              make_wsmessage(kind, full, int64_t{0}),
              buf1,
              off1,
              ws_empty_frag(),
              pong,
              nullptr
            );
          }
        } else if (ws_deadline_expired_p(deadline_ns)) {
          return make_wsreadstep(nullptr, buf1, off1, frag1, pong, nullptr);
        } else {
          return ws_read_message_loop(
            fd,
            buf1,
            off1,
            is_client,
            max_frame_bytes,
            deadline_ns,
            writer,
            frag1,
            pong
          );
        }
      }
    } else {
      if (frag_op > int64_t{0}) {
        (void)(wss_post_close(
          writer,
          int64_t{1002},
          "data frame interleaved in fragmented message",
          false
        ));
        return make_wsreadstep(
          make_wsmessage(
            al_sym("error"),
            "data frame interleaved in fragmented message",
            int64_t{1002}
          ),
          buf1,
          off1,
          ws_empty_frag(),
          ws_empty_pong(),
          true
        );
      } else if (al_truthy(fin)) {
        if ((opcode == int64_t{1}) && (!al_truthy(wire::ws_valid_utf8_p(payload)))) {
          (void)(wss_post_close(writer, int64_t{1007}, "invalid UTF-8 in text frame", false));
          return make_wsreadstep(
            make_wsmessage(al_sym("error"), "invalid UTF-8 in text frame", int64_t{1007}),
            buf1,
            off1,
            ws_empty_frag(),
            ws_empty_pong(),
            true
          );
        } else {
          const auto kind = ((opcode == int64_t{1}) ? al_sym("text") : al_sym("binary"));
          return make_wsreadstep(
            make_wsmessage(kind, payload, int64_t{0}),
            buf1,
            off1,
            ws_empty_frag(),
            pong,
            nullptr
          );
        }
      } else {
        const auto frag1 = make_wsfragstate(
          opcode,
          al_len(payload),
          al_if((al_len(payload) == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(payload); }),
          int64_t{1}
        );
        if (ws_deadline_expired_p(deadline_ns)) {
          return make_wsreadstep(nullptr, buf1, off1, frag1, pong, nullptr);
        } else {
          return ws_read_message_loop(
            fd,
            buf1,
            off1,
            is_client,
            max_frame_bytes,
            deadline_ns,
            writer,
            frag1,
            pong
          );
        }
      }
    }
  }
  return {};
}

/// After this side sent Close, keep reading (discarding in-flight data and Pong messages) until the
/// peer's Close, a protocol error, EOF, or the shared deadline; returns the terminating message or nil.
// local
// effects: (!io !actors)
[[nodiscard]] std::optional<WsMessage> ws_drain_close_loop(int64_t fd, std::string buf, int64_t off, bool is_client, int64_t max_frame_bytes, AlPid<WsWriterCmd> writer, WsFragState frag, WsPongWin pong, int64_t deadline_ns) {
  if (ws_hdr_ms_left(deadline_ns) == int64_t{0}) {
    return std::nullopt;
  } else {
    const auto step = ws_read_message_loop(
      fd,
      buf,
      off,
      is_client,
      max_frame_bytes,
      deadline_ns,
      writer,
      frag,
      pong
    );
    const auto msg = step.msg;
    if (al_is_null(msg) || al_truthy(step.terminal)) {
      return msg;
    } else if (al_eq(msg.kind, al_sym("close")) || al_eq(msg.kind, al_sym("error"))) {
      return msg;
    } else {
      return ws_drain_close_loop(
        fd,
        step.next_buf,
        step.next_off,
        is_client,
        max_frame_bytes,
        writer,
        step.frag,
        step.pong,
        deadline_ns
      );
    }
  }
}

/// Dedicated per-connection reader actor owning the leftover byte cursor, reassembly state, and Pong window.
/// Retires in-flight auto-Pong acknowledgements between reads so Pong bursts never backpressure the reader.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym ws_reader_loop(int64_t fd, std::string buf, int64_t off, bool is_client, int64_t max_frame_bytes, AlPid<WsWriterCmd> writer, WsFragState frag, WsPongWin pong, bool closed, std::optional<AlPid<WsConnReply>> owner) {
  const auto rself = al_self();
  const auto xar_msg = al_recv(); // recv-match
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    if ((!al_is_null(owner)) && al_equal(p, owner)) {
      return al_sym("owner-down");
    }
  }
  if (const auto* xar_v = al_get_if<WsWriteAck>(xar_msg)) {
    (void)xar_v;
    return ws_reader_loop(
      fd,
      buf,
      off,
      is_client,
      max_frame_bytes,
      writer,
      frag,
      ws_pong_acked(pong, writer, closed),
      closed,
      owner
    );
  }
  if (const auto* xar_v = al_get_if<WsReadMsg>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto timeout_ms = xar_v->timeout_ms;
    if (closed) {
      (void)(al_send(reply_to, WsReadAns{rself, std::nullopt}));
      return ws_reader_loop(
        fd,
        "",
        int64_t{0},
        is_client,
        max_frame_bytes,
        writer,
        ws_empty_frag(),
        ws_empty_pong(),
        true,
        owner
      );
    } else {
      const auto step = ws_read_message_loop(
        fd,
        buf,
        off,
        is_client,
        max_frame_bytes,
        ws_read_deadline(timeout_ms),
        writer,
        frag,
        pong
      );
      const auto msg = step.msg;
      const auto buf1 = step.next_buf;
      const auto off1 = step.next_off;
      const auto frag1 = step.frag;
      const auto pong1 = step.pong;
      const auto is_term = step.terminal;
      (void)(al_send(reply_to, WsReadAns{rself, msg}));
      return ws_reader_loop(
        fd,
        (al_truthy(is_term) ? al_str("") : al_str(buf1)),
        al_if(al_truthy(is_term), [&]() { return int64_t{0}; }, [&]() { return off1; }),
        is_client,
        max_frame_bytes,
        writer,
        al_if(al_truthy(is_term), [&]() { return ws_empty_frag(); }, [&]() { return frag1; }),
        al_if(al_truthy(is_term), [&]() { return ws_empty_pong(); }, [&]() { return pong1; }),
        al_truthy(is_term),
        owner
      );
    }
  }
  if (const auto* xar_v = al_get_if<WsReaderDrainClose>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto timeout_ms = xar_v->timeout_ms;
    if (closed) {
      (void)(al_send(reply_to, WsReadAns{rself, std::nullopt}));
      return al_sym("stopped");
    } else {
      const auto msg = ws_drain_close_loop(
        fd,
        buf,
        off,
        is_client,
        max_frame_bytes,
        writer,
        frag,
        pong,
        wss_deadline(timeout_ms)
      );
      (void)(al_send(reply_to, WsReadAns{rself, msg}));
      return al_sym("stopped");
    }
  }
  if (const auto* xar_v = al_get_if<WsReaderStop>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    (void)(al_send(reply_to, WsReadAns{rself, std::nullopt}));
    return al_sym("stopped");
  }
  return ws_reader_loop(
    fd,
    buf,
    off,
    is_client,
    max_frame_bytes,
    writer,
    frag,
    pong,
    closed,
    owner
  );
}

/// Construct a WsConn spawning its dedicated writer and reader green actors (monitoring owner when set).
// local
// effects: (!io !fs-ro !actors)
[[nodiscard]] WsConn ws_make_conn(int64_t fd, bool is_client, WsOpts opts, std::string leftover, std::string path, std::unordered_map<std::string, std::string> headers, std::optional<AlPid<WsConnReply>> owner) {
  const auto max_fb = opts.max_frame_bytes;
  const auto rd_tmo = opts.read_timeout_ms;
  const auto wr_tmo = opts.write_timeout_ms;
  const auto writer = al_spawn([=]() -> AlVal {
    if (!al_is_null(owner)) {
      (void)(al_monitor(owner));
    }
    return ws_writer_loop(fd, is_client, wr_tmo, false, false, owner);
  }, nullptr);
  const auto reader = al_spawn([=]() -> AlVal {
    if (!al_is_null(owner)) {
      (void)(al_monitor(owner));
    }
    return ws_reader_loop(
      fd,
      leftover,
      int64_t{0},
      is_client,
      max_fb,
      writer,
      ws_empty_frag(),
      ws_empty_pong(),
      false,
      owner
    );
  }, nullptr);
  return make_wsconn(fd, is_client, max_fb, rd_tmo, writer, reader, path, headers);
}

/// Return default WebSocket options (4 MiB max frame/message size, 30s read, 15s write, 200ms accept poll).
[[nodiscard]] WsOpts acr_ws_default_opts() {
  return make_wsopts(int64_t{4194304}, int64_t{30000}, int64_t{15000}, int64_t{200});
}

/// Send an HTTP error response on a failed WebSocket Upgrade handshake.
// local
// effects: !io
[[nodiscard]] bool send_upgrade_reject(int64_t fd, std::string status_line, std::string body, int64_t tmo) {
  const auto wire_2 = al_cat(status_line, "Content-Type: text/plain\r\n", "Content-Length: ", al_str(al_len(body)), "\r\n", "Connection: close\r\n\r\n", body);
  return tcp_write_all(fd, wire_2, tmo);
}

/// Validate an HTTP/1.1 Upgrade request line "GET <path> HTTP/1.1", returning (? path).
// local
[[nodiscard]] std::optional<std::string> parse_ws_req_line(std::string line) {
  const auto sp1 = al_bytes_find_byte(line, int64_t{0}, int64_t{32});
  if (sp1 <= int64_t{0}) {
    return std::nullopt;
  } else {
    const auto sp2 = al_bytes_find_byte(line, al_fx_add(sp1, int64_t{1}), int64_t{32});
    if ((sp2 <= al_fx_add(sp1, int64_t{1})) || (al_fx_add(sp2, int64_t{1}) >= al_len(line))) {
      return std::nullopt;
    } else {
      const auto method = al_sub(line, int64_t{0}, sp1);
      const auto target = al_sub(line, al_fx_add(sp1, int64_t{1}), sp2);
      const auto ver = al_sub(line, al_fx_add(sp2, int64_t{1}), al_len(line));
      if (al_equal(method, "GET") &&
        al_equal(ver, "HTTP/1.1") &&
        al_truthy(wire::wire_atom_p(target))) {
        return target;
      } else {
        return std::nullopt;
      }
    }
  }
}

/// Return t if Host header value is a non-empty, OWS-trimmed, valid RFC 9110 host[:port].
// local
[[nodiscard]] bool ws_valid_host_p(std::string host) {
  const auto trimmed = wire::trim_ows(host);
  return ((al_len(trimmed) > int64_t{0}) &&
    al_equal(trimmed, host) &&
    al_truthy(h1x::valid_host_value_p(trimmed)));
}

/// Bind path and hdrs from a parsed HTTP/1.1 Upgrade request head (hdrs is nil unless the request line and
/// framing are valid), then evaluate body. Shared by the plain-TCP and TLS server upgrades.
// macro
[[nodiscard]] AlVal ws_with_req_head(auto block, auto path, auto hdrs, auto body) {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("blen"), sexp(al_sym("len"), al_unquote(block))),
      sexp(
        al_sym("first-crlf"),
        sexp(al_sym("string-find"), al_unquote(block), "\r\n", int64_t{0})
      ),
      sexp(
        al_sym("rline"),
        sexp(
          al_sym("if"),
          sexp(al_sym("fx>="), al_sym("first-crlf"), int64_t{0}),
          sexp(al_sym("sub"), al_unquote(block), int64_t{0}, al_sym("first-crlf")),
          al_unquote(block)
        )
      ),
      sexp(
        al_sym("hdr-start"),
        sexp(
          al_sym("if"),
          sexp(al_sym("fx>="), al_sym("first-crlf"), int64_t{0}),
          sexp(al_sym("fx+"), al_sym("first-crlf"), int64_t{2}),
          al_sym("blen")
        )
      ),
      sexp(
        al_unquote(path),
        sexp(
          al_sym("if"),
          sexp(al_sym("wire/head-framing-ok-p"), al_unquote(block)),
          sexp(al_sym("parse-ws-req-line"), al_sym("rline")),
          nullptr
        )
      ),
      sexp(
        al_unquote(hdrs),
        sexp(
          al_sym("if"),
          sexp(al_sym("null"), al_unquote(path)),
          nullptr,
          sexp(
            al_sym("wire/parse-headers-loop"),
            al_unquote(block),
            al_sym("hdr-start"),
            al_sym("blen"),
            sexp(al_sym("map"))
          )
        )
      )
    ),
    al_unquote(body)
  ));
}

/// Bind hdrs from a parsed HTTP/1.1 101 response head (nil unless status line and framing are valid), then
/// evaluate body. Shared by the plain-TCP and TLS clients.
// macro
[[nodiscard]] AlVal ws_with_resp_head(auto block, auto hdrs, auto body) {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("blen"), sexp(al_sym("len"), al_unquote(block))),
      sexp(
        al_sym("first-crlf"),
        sexp(al_sym("string-find"), al_unquote(block), "\r\n", int64_t{0})
      ),
      sexp(
        al_sym("sline"),
        sexp(
          al_sym("if"),
          sexp(al_sym("fx>="), al_sym("first-crlf"), int64_t{0}),
          sexp(al_sym("sub"), al_unquote(block), int64_t{0}, al_sym("first-crlf")),
          al_unquote(block)
        )
      ),
      sexp(
        al_sym("hdr-start"),
        sexp(
          al_sym("if"),
          sexp(al_sym("fx>="), al_sym("first-crlf"), int64_t{0}),
          sexp(al_sym("fx+"), al_sym("first-crlf"), int64_t{2}),
          al_sym("blen")
        )
      ),
      sexp(
        al_unquote(hdrs),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("wire/head-framing-ok-p"), al_unquote(block)),
            sexp(al_sym("ws-status-101-p"), al_sym("sline"))
          ),
          sexp(
            al_sym("wire/parse-headers-loop"),
            al_unquote(block),
            al_sym("hdr-start"),
            al_sym("blen"),
            sexp(al_sym("map"))
          ),
          nullptr
        )
      )
    ),
    al_unquote(body)
  ));
}

/// True when an HTTP/1.1 Upgrade request carries Transfer-Encoding or a non-zero/duplicate Content-Length
/// (RFC 9112 / RFC 6455 request smuggling: body bytes would otherwise be parsed as WebSocket frames).
// local
[[nodiscard]] bool ws_req_body_framing_p(std::unordered_map<std::string, std::string> hdrs) {
  return (al_has(hdrs, "transfer-encoding") ||
    (al_has(hdrs, "content-length") && (!(al_equal(al_get(hdrs, "content-length"), "0")))));
}

/// Validate the Upgrade request in order: request line, body framing, version, then headers.
/// Run the matching rejection and return nil, or run the success form.
// macro
[[nodiscard]] AlVal ws_upgrade_dispatch(auto path, auto hdrs, auto bad_req, auto bad_ver, auto bad_hdrs, auto ok) {
  return al_quasiquote(sexp(
    al_sym("cond"),
    sexp(
      sexp(
        al_sym("or"),
        sexp(al_sym("null"), al_unquote(path)),
        sexp(al_sym("null"), al_unquote(hdrs)),
        sexp(al_sym("ws-req-body-framing-p"), al_unquote(hdrs))
      ),
      al_unquote(bad_req),
      nullptr
    ),
    sexp(
      sexp(
        al_sym("not"),
        sexp(
          al_sym("equal"),
          sexp(al_sym("get-or"), al_unquote(hdrs), "sec-websocket-version", ""),
          "13"
        )
      ),
      al_unquote(bad_ver),
      nullptr
    ),
    sexp(
      sexp(
        al_sym("not"),
        sexp(
          al_sym("and"),
          sexp(al_sym("ws-valid-host-p"), sexp(al_sym("get-or"), al_unquote(hdrs), "host", "")),
          sexp(
            al_sym("wire/header-has-token-ci"),
            sexp(al_sym("get-or"), al_unquote(hdrs), "upgrade", ""),
            "websocket"
          ),
          sexp(
            al_sym("wire/header-has-token-ci"),
            sexp(al_sym("get-or"), al_unquote(hdrs), "connection", ""),
            "upgrade"
          ),
          sexp(
            al_sym("wire/ws-valid-client-key-p"),
            sexp(al_sym("get-or"), al_unquote(hdrs), "sec-websocket-key", "")
          )
        )
      ),
      al_unquote(bad_hdrs),
      nullptr
    ),
    sexp(true, al_unquote(ok))
  ));
}

/// The 101 Switching Protocols response wire text carrying the computed accept value.
// macro
[[nodiscard]] AlVal ws_101_wire(auto accept) {
  return al_quasiquote(sexp(
    al_sym("cat"),
    "HTTP/1.1 101 Switching Protocols\r\n",
    "Upgrade: websocket\r\n",
    "Connection: Upgrade\r\n",
    "Sec-WebSocket-Accept: ",
    al_unquote(accept),
    "\r\n\r\n"
  ));
}

/// The client Upgrade request for host:port at req-path with key ws-key (bracketing raw IPv6 literals).
// macro
[[nodiscard]] AlVal ws_client_req_wire(auto req_path, auto host, auto port, auto ws_key) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("host-hdr#"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("fx>"), sexp(al_sym("len"), al_unquote(host)), int64_t{0}),
            sexp(
              al_sym("fx>="),
              sexp(al_sym("bytes-find-byte"), al_unquote(host), int64_t{0}, int64_t{58}),
              int64_t{0}
            ),
            sexp(
              al_sym("not"),
              sexp(al_sym("fx="), sexp(al_sym("byte"), al_unquote(host), int64_t{0}), int64_t{91})
            )
          ),
          sexp(al_sym("cat"), "[", al_unquote(host), "]"),
          al_unquote(host)
        )
      )
    ),
    sexp(
      al_sym("cat"),
      "GET ",
      al_unquote(req_path),
      " HTTP/1.1\r\n",
      "Host: ",
      al_sym("host-hdr#"),
      ":",
      sexp(al_sym("str"), al_unquote(port)),
      "\r\n",
      "Upgrade: websocket\r\n",
      "Connection: Upgrade\r\n",
      "Sec-WebSocket-Key: ",
      al_unquote(ws_key),
      "\r\n",
      "Sec-WebSocket-Version: 13\r\n\r\n"
    )
  ));
}

/// t when the parsed 101 response hdrs is non-nil, carries no forbidden 1xx body framing headers
/// (RFC 9112 Section 6.1/6.3), upgrades to websocket, offers neither a subprotocol nor an extension
/// (the client offered none), and carries the exact expected Sec-WebSocket-Accept.
// macro
[[nodiscard]] AlVal ws_client_resp_ok_p(auto hdrs, auto expected_accept) {
  return al_quasiquote(sexp(
    al_sym("and"),
    sexp(al_sym("not"), sexp(al_sym("null"), al_unquote(hdrs))),
    sexp(al_sym("not"), sexp(al_sym("has"), al_unquote(hdrs), "transfer-encoding")),
    sexp(al_sym("not"), sexp(al_sym("has"), al_unquote(hdrs), "content-length")),
    sexp(
      al_sym("wire/header-has-token-ci"),
      sexp(al_sym("get-or"), al_unquote(hdrs), "upgrade", ""),
      "websocket"
    ),
    sexp(
      al_sym("wire/header-has-token-ci"),
      sexp(al_sym("get-or"), al_unquote(hdrs), "connection", ""),
      "upgrade"
    ),
    sexp(al_sym("not"), sexp(al_sym("has"), al_unquote(hdrs), "sec-websocket-protocol")),
    sexp(al_sym("not"), sexp(al_sym("has"), al_unquote(hdrs), "sec-websocket-extensions")),
    sexp(
      al_sym("wire/bytes-ct-eq"),
      sexp(al_sym("get-or"), al_unquote(hdrs), "sec-websocket-accept", ""),
      al_unquote(expected_accept)
    )
  ));
}

/// Internal HTTP/1.1 Upgrade handshake allowing server connections to bind reader/writer lifetime to owner.
// local
// effects: (!io !fs-ro !actors)
[[nodiscard]] std::optional<WsConn> ws_upgrade_impl(int64_t fd, WsOpts opts, std::optional<AlPid<WsConnReply>> owner) {
  const auto rd_tmo = opts.read_timeout_ms;
  const auto wr_tmo = opts.write_timeout_ms;
  const auto xar_m = read_http_hdr_block(fd, "", int64_t{16384}, rd_tmo, int64_t{0});
  if (const auto* xar_v = al_get_if<WsHdrErr>(xar_m)) {
    (void)xar_v;
    return std::nullopt;
  }
  if (const auto* xar_v = al_get_if<WsHdrOk>(xar_m)) {
    const auto block = xar_v->block;
    const auto rest = xar_v->rest;
    return ws_with_req_head(
      block,
      path,
      hdrs,
      ws_upgrade_dispatch(
        path,
        hdrs,
        send_upgrade_reject(
          fd,
          "HTTP/1.1 400 Bad Request\r\n",
          "Bad WebSocket Upgrade Request",
          wr_tmo
        ),
        send_upgrade_reject(
          fd,
          "HTTP/1.1 426 Upgrade Required\r\nSec-WebSocket-Version: 13\r\n",
          "Unsupported WebSocket Version",
          wr_tmo
        ),
        send_upgrade_reject(
          fd,
          "HTTP/1.1 400 Bad Request\r\n",
          "Missing or Invalid WebSocket Headers",
          wr_tmo
        ),
        [&]() -> AlVal {
          const auto accept = acr_ws_accept_key(al_narrow<std::string>(al_get(hdrs, "sec-websocket-key")));
          const auto resp = ws_101_wire(accept);
          if (!(tcp_write_all(fd, resp, wr_tmo))) {
            return nullptr;
          } else {
            return ws_make_conn(fd, false, opts, rest, path, hdrs, owner);
          }
        }()
      )
    );
  }
  return std::nullopt;
}

/// Upgrade an already-accepted TCP socket fd via RFC 6455 HTTP/1.1 Upgrade handshake.
/// Returns WsConn on success, or sends 400/426 and returns nil on invalid handshake.
// effects: (!io !fs-ro !actors)
[[nodiscard]] std::optional<WsConn> acr_ws_upgrade(int64_t fd, WsOpts opts) {
  return ws_upgrade_impl(fd, opts, std::nullopt);
}

/// Validate HTTP/1.1 101 Switching Protocols response status line, rejecting CTL/DEL bytes in the reason phrase.
// local
[[nodiscard]] bool ws_status_101_p(std::string line) {
  const auto sp1 = al_bytes_find_byte(line, int64_t{0}, int64_t{32});
  if (sp1 <= int64_t{0}) {
    return false;
  } else {
    const auto ver = al_sub(line, int64_t{0}, sp1);
    const auto sp2 = al_bytes_find_byte(line, al_fx_add(sp1, int64_t{1}), int64_t{32});
    const auto code = al_if((sp2 >= int64_t{0}), [&]() { return al_sub(line, al_fx_add(sp1, int64_t{1}), sp2); }, [&]() { return al_sub(line, al_fx_add(sp1, int64_t{1}), al_len(line)); });
    return (al_equal(ver, "HTTP/1.1") &&
      al_equal(code, "101") &&
      ((sp2 < int64_t{0}) ||
        al_truthy(h1x::all_field_bytes_loop(line, al_fx_add(sp2, int64_t{1}), al_len(line)))));
  }
}

/// Connect as a WebSocket client to host:port at path with custom WsOpts.
/// Generates a cryptographic 16-byte Sec-WebSocket-Key and verifies 101 + Sec-WebSocket-Accept exact match.
// effects: (!io !fs-ro !actors)
[[nodiscard]] std::optional<WsConn> acr_ws_connect_opts(std::string host, int64_t port, std::string path, WsOpts opts) {
  const auto req_path = al_if((al_len(path) > int64_t{0}), [&]() { return path; }, [&]() { return "/"; });
  const auto rd_tmo = opts.read_timeout_ms;
  const auto wr_tmo = opts.write_timeout_ms;
  if (!(al_truthy(wire::wire_atom_p(host)) && al_truthy(wire::wire_atom_p(req_path)))) {
    return std::nullopt;
  } else {
    const auto fd = net::acr_tcp_connect_opt(host, port, rd_tmo);
    if (al_is_null(fd)) {
      return std::nullopt;
    } else {
      const auto nonce16 = acr_ws_rand_bytes(int64_t{16});
      const auto ws_key = acr_ws_base64_encode(nonce16);
      const auto expected_accept = acr_ws_accept_key(ws_key);
      const auto req = ws_client_req_wire(req_path, host, port, ws_key);
      if (!(tcp_write_all(fd, req, wr_tmo))) {
        (void)(net::acr_tcp_close(fd));
        return std::nullopt;
      } else {
        const auto xar_m = read_http_hdr_block(fd, "", int64_t{16384}, rd_tmo, int64_t{0});
        if (const auto* xar_v = al_get_if<WsHdrErr>(xar_m)) {
          (void)xar_v;
          (void)(net::acr_tcp_close(fd));
          return std::nullopt;
        }
        if (const auto* xar_v = al_get_if<WsHdrOk>(xar_m)) {
          const auto block = xar_v->block;
          const auto rest = xar_v->rest;
          return ws_with_resp_head(
            block,
            hdrs,
            [&]() -> AlVal {
              if (al_truthy(ws_client_resp_ok_p(hdrs, expected_accept))) {
                return ws_make_conn(fd, true, opts, rest, req_path, hdrs, std::nullopt);
              } else {
                (void)(net::acr_tcp_close(fd));
                return nullptr;
              }
            }()
          );
        }
        return std::nullopt;
      }
    }
  }
}

/// Connect as a WebSocket client to host:port at path using default WsOpts.
// effects: (!io !fs-ro !actors)
[[nodiscard]] std::optional<WsConn> acr_ws_connect(std::string host, int64_t port, std::string path) {
  return acr_ws_connect_opts(host, port, path, acr_ws_default_opts());
}

/// Send a complete RFC 6455 text frame (opcode 0x1, FIN=1), rejecting invalid UTF-8 and returning t on success.
// effects: !actors
[[nodiscard]] bool acr_ws_send_text(WsConn conn, std::string text) {
  if (!al_truthy(wire::ws_valid_utf8_p(text))) {
    return false;
  } else {
    return writer_send_frame(conn.writer, int64_t{1}, true, text);
  }
}

/// Send a complete RFC 6455 binary frame (opcode 0x2, FIN=1), returning t on success.
// effects: !actors
[[nodiscard]] bool acr_ws_send_binary(WsConn conn, std::string data) {
  return writer_send_frame(conn.writer, int64_t{2}, true, data);
}

/// Send an individual data or continuation frame (opcode 0x0/0x1/0x2, explicit fin flag).
// effects: !actors
[[nodiscard]] bool acr_ws_send_fragment(WsConn conn, int64_t opcode, bool fin, std::string payload) {
  if (!((opcode == int64_t{0}) || (opcode == int64_t{1}) || (opcode == int64_t{2}))) {
    return false;
  } else if ((opcode == int64_t{1}) && fin && (!al_truthy(wire::ws_valid_utf8_p(payload)))) {
    return false;
  } else {
    return writer_send_frame(conn.writer, opcode, fin, payload);
  }
}

/// Send an RFC 6455 Ping control frame (opcode 0x9, payload <= 125 bytes), returning t on success.
// effects: !actors
[[nodiscard]] bool acr_ws_ping(WsConn conn, std::string payload) {
  if (al_len(payload) > int64_t{125}) {
    return false;
  } else {
    return writer_send_frame(conn.writer, int64_t{9}, true, payload);
  }
}

/// Discard reader answers left over from an earlier call; receives are synchronous, so none are current.
// local
// effects: !actors
[[nodiscard]] bool ws_flush_read_answers() {
  const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
  if (al_is_null(xar_msg)) {
    return true;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<WsReadAns>(xar_m)) {
      (void)xar_v;
      return ws_flush_read_answers();
    }
    return false;
  }
}

/// Retire a reader that missed its answer deadline: kill it, wait for its 'down so it can send nothing
/// more, then drop any answer it sent meanwhile, so a late answer can never satisfy a later receive.
// local
// effects: !actors
[[nodiscard]] bool ws_abandon_reader(AlPid<WsReaderCmd> reader) {
  (void)(al_monitor(reader));
  (void)(sup::exit_actor(reader, al_sym("kill")));
  {
    const auto xar_msg = al_recv_timeout(int64_t{1000}); // recv-match
    if (al_is_null(xar_msg)) {
      (void)(nullptr);
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      bool xar_mdone = false;
      if (!xar_mdone && ((al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))))) {
        const auto p = al_head(al_tail(xar_m));
        if (al_equal(p, reader)) {
          xar_mdone = true;
          (void)(true);
        }
      }
    }
  }
  return ws_flush_read_answers();
}

/// Wait indefinitely for reader's answer, checking liveness on doubling slices so a closed/dead reader never hangs.
// local
// effects: !actors
[[nodiscard]] std::optional<WsMessage> ws_await_read_inf(AlPid<WsReaderCmd> reader, int64_t slice_ms) {
  const auto got = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(slice_ms); // recv-match
    if (al_is_null(xar_msg)) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<WsReadAns>(xar_m)) {
        const auto from = xar_v->from;
        const auto msg = xar_v->msg;
        if (al_equal(from, reader)) {
          return al_cons(true, msg);
        }
      }
      return nullptr;
    }
  }();
  if (al_truthy(al_head(got))) {
    return al_tail(got);
  } else if (_x_acr_rt_pid_alive(reader)) {
    return ws_await_read_inf(
      reader,
      al_if((slice_ms < int64_t{500}), [&]() { return al_fx_mul(slice_ms, int64_t{2}); }, [&]() { return int64_t{1000}; })
    );
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return std::nullopt;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<WsReadAns>(xar_m)) {
        const auto from = xar_v->from;
        const auto msg = xar_v->msg;
        if (al_equal(from, reader)) {
          return msg;
        }
      }
      return std::nullopt;
    }
  }
}

/// Wait up to rem-ms for reader's answer, returning nil promptly if reader exits and abandoning it on deadline miss.
// local
// effects: !actors
[[nodiscard]] std::optional<WsMessage> ws_await_read_bounded(AlPid<WsReaderCmd> reader, int64_t slice_ms, int64_t rem_ms) {
  if (rem_ms <= int64_t{0}) {
    (void)(ws_abandon_reader(reader));
    return std::nullopt;
  } else {
    const auto w = ((rem_ms < slice_ms) ? rem_ms : slice_ms);
    const auto got = [&]() -> AlVal {
      const auto xar_msg = al_recv_timeout(w); // recv-match
      if (al_is_null(xar_msg)) {
        return al_cons(nullptr, nullptr);
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (const auto* xar_v = al_get_if<WsReadAns>(xar_m)) {
          const auto from = xar_v->from;
          const auto msg = xar_v->msg;
          if (al_equal(from, reader)) {
            return al_cons(true, msg);
          }
        }
        return nullptr;
      }
    }();
    if (al_truthy(al_head(got))) {
      return al_tail(got);
    } else if (al_fx_sub(rem_ms, w) <= int64_t{0}) {
      (void)(ws_abandon_reader(reader));
      return std::nullopt;
    } else if (_x_acr_rt_pid_alive(reader)) {
      return ws_await_read_bounded(
        reader,
        al_if((slice_ms < int64_t{500}), [&]() { return al_fx_mul(slice_ms, int64_t{2}); }, [&]() { return int64_t{1000}; }),
        al_fx_sub(rem_ms, w)
      );
    } else {
      const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
      if (al_is_null(xar_msg)) {
        return std::nullopt;
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (const auto* xar_v = al_get_if<WsReadAns>(xar_m)) {
          const auto from = xar_v->from;
          const auto msg = xar_v->msg;
          if (al_equal(from, reader)) {
            return msg;
          }
        }
        return std::nullopt;
      }
    }
  }
}

/// Receive the next WebSocket message with explicit timeout-ms (handling fragmentation and Ping->Pong).
/// Values < 0 or > 1e12 ms wait until a message arrives or the reader exits, 0 polls non-blockingly, and
/// other values return nil on timeout (killing an unresponsive reader after timeout-ms + 5 s).
// effects: !actors
[[nodiscard]] std::optional<WsMessage> acr_ws_recv_timeout(WsConn conn, int64_t timeout_ms) {
  const auto me = al_self();
  const auto reader = conn.reader;
  (void)(ws_flush_read_answers());
  if (!_x_acr_rt_pid_alive(reader)) {
    return std::nullopt;
  } else {
    (void)(al_send(reader, WsReadMsg{me, timeout_ms}));
    if ((timeout_ms < int64_t{0}) || (timeout_ms > int64_t{1000000000000LL})) {
      return ws_await_read_inf(reader, int64_t{50});
    } else {
      return ws_await_read_bounded(reader, int64_t{50}, al_fx_add(timeout_ms, int64_t{5000}));
    }
  }
}

/// Receive the next WebSocket message using the connection's configured read timeout.
// effects: !actors
[[nodiscard]] std::optional<WsMessage> acr_ws_recv(WsConn conn) {
  return acr_ws_recv_timeout(conn, conn.timeout_ms);
}

/// Abandon a wedged Close handshake: kill the reader (and with it any TLS pump) and queue WsWriterStop,
/// which the writer runs as soon as its bounded in-progress write returns, closing the socket exactly once.
// local
// effects: !actors
[[nodiscard]] bool ws_force_teardown(WsConn conn) {
  const auto me = al_self();
  const auto writer = conn.writer;
  const auto reader = conn.reader;
  (void)(sup::exit_actor(reader, al_sym("kill")));
  (void)(al_send(writer, WsWriterStop{me}));
  {
    const auto xar_msg = al_recv_timeout(int64_t{1000}); // recv-match
    if (al_is_null(xar_msg)) {
      (void)(nullptr);
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      bool xar_mdone = false;
      if (!xar_mdone && ((al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))))) {
        const auto p = al_head(al_tail(xar_m));
        if (al_equal(p, reader)) {
          xar_mdone = true;
          (void)(true);
        }
      }
    }
  }
  return ws_flush_read_answers();
}

/// Perform a clean, idempotent RFC 6455 Close handshake (validating UTF-8 reason and wire close code),
/// stop helper actors, drain monitor notices, and close fd. Returns nil for an invalid code/reason or
/// when the writer could not finish within 5 s (the connection is then torn down forcibly).
// effects: !actors
[[nodiscard]] bool acr_ws_close(WsConn conn, int64_t code, std::string reason) {
  if ((!al_truthy(wire::ws_valid_utf8_p(reason))) ||
    ((code <= int64_t{0}) && (al_len(reason) > int64_t{0})) ||
    ((code > int64_t{0}) && (!al_truthy(wire::ws_valid_close_code_p(code))))) {
    return false;
  } else {
    const auto me = al_self();
    const auto writer = conn.writer;
    const auto reader = conn.reader;
    (void)(ws_flush_read_answers());
    (void)(ws_flush_write_acks());
    (void)(al_monitor(writer));
    (void)(al_monitor(reader));
    (void)(al_send(writer, WsWriteClose{me, code, reason, false}));
    const auto w_state = [&]() -> AlVal {
      const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
      if (al_is_null(xar_msg)) {
        return al_sym("timeout");
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (const auto* xar_v = al_get_if<WsWriteAck>(xar_m)) {
          const auto from = xar_v->from;
          const auto already = xar_v->already_closed;
          if (al_equal(from, writer)) {
            if (al_truthy(already)) {
              return al_sym("already");
            } else {
              return al_sym("sent");
            }
          }
        }
        if (al_is_pair(xar_m) &&
          al_eq(al_head(xar_m), al_sym("down")) &&
          (al_is_pair(al_tail(xar_m)) &&
            (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
          const auto p = al_head(al_tail(xar_m));
          if (al_equal(p, writer)) {
            return al_sym("dead");
          }
        }
        return nullptr;
      }
    }();
    if (al_eq(w_state, al_sym("dead"))) {
      {
        const auto xar_msg = al_recv_timeout(int64_t{50}); // recv-match
        if (al_is_null(xar_msg)) {
          (void)(true);
        } else {
          const auto xar_m = al_at_c<1>(xar_msg);
          bool xar_mdone = false;
          if (!xar_mdone && ((al_is_pair(xar_m) &&
            al_eq(al_head(xar_m), al_sym("down")) &&
            (al_is_pair(al_tail(xar_m)) &&
              (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))))) {
            const auto p = al_head(al_tail(xar_m));
            if (al_equal(p, reader)) {
              xar_mdone = true;
              (void)(true);
            }
          }
        }
      }
      return true;
    } else if (al_eq(w_state, al_sym("timeout"))) {
      (void)(ws_force_teardown(conn));
      return false;
    } else {
      if (al_eq(w_state, al_sym("sent"))) {
        (void)(al_send(reader, WsReaderDrainClose{me, int64_t{500}}));
      } else {
        (void)(al_send(reader, WsReaderStop{me}));
      }
      {
        const auto answered = [&]() -> AlVal {
          const auto xar_msg = al_recv_timeout(int64_t{1500}); // recv-match
          if (al_is_null(xar_msg)) {
            return nullptr;
          } else {
            const auto xar_m = al_at_c<1>(xar_msg);
            if (const auto* xar_v = al_get_if<WsReadAns>(xar_m)) {
              const auto from = xar_v->from;
              if (al_equal(from, reader)) {
                return true;
              }
            }
            if (al_is_pair(xar_m) &&
              al_eq(al_head(xar_m), al_sym("down")) &&
              (al_is_pair(al_tail(xar_m)) &&
                (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
              const auto p = al_head(al_tail(xar_m));
              if (al_equal(p, reader)) {
                return true;
              }
            }
            return nullptr;
          }
        }();
        if (al_truthy(answered)) {
          (void)(nullptr);
        } else {
          (void)(sup::exit_actor(reader, al_sym("kill")));
        }
      }
      (void)(al_send(writer, WsWriterStop{me}));
      {
        const auto xar_msg = al_recv_timeout(int64_t{2000}); // recv-match
        if (al_is_null(xar_msg)) {
          (void)(nullptr);
        } else {
          const auto xar_m = al_at_c<1>(xar_msg);
          bool xar_mdone = false;
          if (const auto* xar_v = al_get_if<WsWriteAck>(xar_m); !xar_mdone && xar_v != nullptr) {
            const auto from = xar_v->from;
            if (al_equal(from, writer)) {
              xar_mdone = true;
              (void)(true);
            }
          }
          if (!xar_mdone && ((al_is_pair(xar_m) &&
            al_eq(al_head(xar_m), al_sym("down")) &&
            (al_is_pair(al_tail(xar_m)) &&
              (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))))) {
            const auto p = al_head(al_tail(xar_m));
            if (al_equal(p, writer)) {
              xar_mdone = true;
              (void)(true);
            }
          }
        }
      }
      {
        const auto xar_msg = al_recv_timeout(int64_t{200}); // recv-match
        if (al_is_null(xar_msg)) {
          (void)(nullptr);
        } else {
          const auto xar_m = al_at_c<1>(xar_msg);
          bool xar_mdone = false;
          if (!xar_mdone && ((al_is_pair(xar_m) &&
            al_eq(al_head(xar_m), al_sym("down")) &&
            (al_is_pair(al_tail(xar_m)) &&
              (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))))) {
            const auto p = al_head(al_tail(xar_m));
            if (al_equal(p, writer)) {
              xar_mdone = true;
              (void)(true);
            }
          }
        }
      }
      {
        const auto xar_msg = al_recv_timeout(int64_t{200}); // recv-match
        if (al_is_null(xar_msg)) {
          (void)(nullptr);
        } else {
          const auto xar_m = al_at_c<1>(xar_msg);
          bool xar_mdone = false;
          if (!xar_mdone && ((al_is_pair(xar_m) &&
            al_eq(al_head(xar_m), al_sym("down")) &&
            (al_is_pair(al_tail(xar_m)) &&
              (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))))) {
            const auto p = al_head(al_tail(xar_m));
            if (al_equal(p, reader)) {
              xar_mdone = true;
              (void)(true);
            }
          }
        }
      }
      (void)(ws_flush_read_answers());
      return true;
    }
  }
}

/// Per-connection green actor: performs Upgrade handshake, invokes user handler, and cleans up.
// local
// effects: (!io !fs-ro !actors !e)
template <typename R = AlVal>
[[nodiscard]] AlSym ws_conn_actor(int64_t cfd, std::type_identity_t<std::function<R(WsConn)>> handler, WsOpts opts, AlPid<WsReaperMsg> reaper) {
  const auto conn = ws_upgrade_impl(cfd, opts, al_self());
  if (al_is_null(conn)) {
    (void)(net::acr_tcp_close(cfd));
    (void)(al_send(reaper, WsReaperClosed{al_self()}));
    return al_sym("bad-upgrade");
  } else {
    (void)(al_send(reaper, WsReaperTrack{al_self(), conn.writer, conn.reader}));
    (void)(handler(conn));
    (void)(acr_ws_close((*conn), int64_t{1000}, ""));
    (void)(al_send(reaper, WsReaperClosed{al_self()}));
    return al_sym("ok");
  }
}

/// Cleanly close socket fd and terminate helper actors when a WebSocket connection actor crashes.
// local
// effects: (!io !actors)
[[nodiscard]] bool ws_reaper_cleanup(WsConnTrack tr) {
  const auto w = tr.writer;
  const auto r = tr.reader;
  (void)(net::acr_tcp_close(tr.cfd));
  if (!al_is_null(r)) {
    (void)(sup::exit_actor(r, al_sym("kill")));
  }
  if (!al_is_null(w)) {
    (void)(sup::exit_actor(w, al_sym("kill")));
  }
  return true;
}

/// Close every active connection socket, monitor helper actors, kill all active actors, and return the
/// grouped set of handles still owing a 'down notice.
// local
// effects: (!io !actors)
[[nodiscard]] WsPendingDowns ws_reaper_kill_all(std::unordered_map<AlPid<WsConnReply>, WsConnTrack> active, std::vector<AlPid<WsConnReply>> pids, WsPendingDowns pending) {
  if (al_list_empty(pids)) {
    return pending;
  } else {
    const auto cpid = al_head(pids);
    const auto tr = al_get(active, cpid);
    const auto w = tr.writer;
    const auto r = tr.reader;
    const auto p1 = make_wspendingdowns(al_put(pending.conns, cpid, true), pending.writers, pending.readers);
    const auto p2 = [&]() -> AlVal {
      if (!al_is_null(r)) {
        (void)(al_monitor(r));
        return make_wspendingdowns(p1.conns, p1.writers, al_put(p1.readers, r, true));
      } else {
        return p1;
      }
    }();
    const auto p3 = [&]() -> AlVal {
      if (!al_is_null(w)) {
        (void)(al_monitor(w));
        return make_wspendingdowns(p2.conns, al_put(p2.writers, w, true), p2.readers);
      } else {
        return p2;
      }
    }();
    (void)(net::acr_tcp_close(tr.cfd));
    (void)(sup::exit_actor(cpid, al_sym("kill")));
    if (!al_is_null(r)) {
      (void)(sup::exit_actor(r, al_sym("kill")));
    }
    if (!al_is_null(w)) {
      (void)(sup::exit_actor(w, al_sym("kill")));
    }
    return ws_reaper_kill_all(active, al_tail(pids), p3);
  }
}

/// Count of killed actors still owing a 'down notice across all three protocol maps.
// local
[[nodiscard]] int64_t ws_pending_downs_count(WsPendingDowns pending) {
  return al_fx_add(al_len(pending.conns), al_fx_add(al_len(pending.writers), al_len(pending.readers)));
}

/// Wait for 'down from every killed connection/reader/writer actor (or deadline), cleaning up late arrivals.
// local
// effects: (!io !actors)
[[nodiscard]] bool ws_reaper_await_downs(WsPendingDowns pending, int64_t deadline_ns) {
  if (ws_pending_downs_count(pending) == int64_t{0}) {
    return true;
  } else {
    const auto rem_ms = al_div((deadline_ns - al_sys_time_ns()), int64_t{1000000});
    if (rem_ms <= int64_t{0}) {
      return false;
    } else {
      const auto xar_msg = al_recv_timeout(rem_ms); // recv-match
      if (al_is_null(xar_msg)) {
        return false;
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (al_is_pair(xar_m) &&
          al_eq(al_head(xar_m), al_sym("down")) &&
          (al_is_pair(al_tail(xar_m)) &&
            (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
          const auto p = al_head(al_tail(xar_m));
          return ws_reaper_await_downs(
            [&]() -> AlVal {
              if (al_is_pid(p)) {
                const auto cm = pending.conns;
                const auto wm = pending.writers;
                const auto rm = pending.readers;
                return make_wspendingdowns(
                  al_if(al_has(cm, p), [&]() { return al_del(cm, p); }, [&]() { return cm; }),
                  al_if(al_has(wm, p), [&]() { return al_del(wm, p); }, [&]() { return wm; }),
                  al_if(al_has(rm, p), [&]() { return al_del(rm, p); }, [&]() { return rm; })
                );
              } else {
                return pending;
              }
            }(),
            deadline_ns
          );
        }
        if (const auto* xar_v = al_get_if<WsReaperTrack>(xar_m)) {
          const auto writer = xar_v->writer;
          const auto reader = xar_v->reader;
          (void)(al_monitor(reader));
          (void)(al_monitor(writer));
          (void)(sup::exit_actor(reader, al_sym("kill")));
          (void)(sup::exit_actor(writer, al_sym("kill")));
          return ws_reaper_await_downs(
            make_wspendingdowns(
              pending.conns,
              al_put(pending.writers, writer, true),
              al_put(pending.readers, reader, true)
            ),
            deadline_ns
          );
        }
        if (const auto* xar_v = al_get_if<WsReaperAccept>(xar_m)) {
          const auto cfd = xar_v->cfd;
          (void)(net::acr_tcp_close(cfd));
          return ws_reaper_await_downs(pending, deadline_ns);
        }
        return false;
      }
    }
  }
}

/// Connection spawner & crash-cleanup reaper for supervised WebSocket servers.
// local
// effects: (!io !fs-ro !actors !e)
template <typename R = AlVal>
[[nodiscard]] AlSym ws_reaper_loop(std::type_identity_t<std::function<R(WsConn)>> handler, WsOpts opts, AlPid<WsReaperMsg> reaper_self, std::unordered_map<AlPid<WsConnReply>, WsConnTrack> active) {
  const auto xar_msg = al_recv(); // recv-match
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto cpid = al_head(al_tail(xar_msg));
    const auto reason = al_head(al_tail(al_tail(xar_msg)));
    if (al_is_pid(cpid) && al_has(active, cpid)) {
      if (!(al_eq(reason, al_sym("normal")))) {
        (void)(ws_reaper_cleanup(al_narrow<WsConnTrack>(al_get(active, cpid))));
      }
      return ws_reaper_loop(handler, opts, reaper_self, al_del(active, cpid));
    } else {
      return ws_reaper_loop(handler, opts, reaper_self, active);
    }
  }
  if (const auto* xar_v = al_get_if<WsReaperAccept>(xar_msg)) {
    const auto cfd = xar_v->cfd;
    const auto cpid = al_spawn([=]() -> AlVal {
      return ws_conn_actor(cfd, handler, opts, reaper_self);
    }, nullptr);
    (void)(al_monitor(cpid));
    return ws_reaper_loop(
      handler,
      opts,
      reaper_self,
      al_put(active, cpid, make_wsconntrack(cfd, nullptr, nullptr))
    );
  }
  if (const auto* xar_v = al_get_if<WsReaperTrack>(xar_msg)) {
    const auto cpid = xar_v->cpid;
    const auto writer = xar_v->writer;
    const auto reader = xar_v->reader;
    if (al_has(active, cpid)) {
      const auto tr = al_get(active, cpid);
      return ws_reaper_loop(
        handler,
        opts,
        reaper_self,
        al_put(active, cpid, make_wsconntrack(tr.cfd, writer, reader))
      );
    } else {
      return ws_reaper_loop(handler, opts, reaper_self, active);
    }
  }
  if (const auto* xar_v = al_get_if<WsReaperClosed>(xar_msg)) {
    const auto cpid = xar_v->cpid;
    return ws_reaper_loop(
      handler,
      opts,
      reaper_self,
      al_if(al_has(active, cpid), [&]() { return al_del(active, cpid); }, [&]() { return active; })
    );
  }
  if (const auto* xar_v = al_get_if<WsReaperStop>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    {
      const auto pending = ws_reaper_kill_all(
        active,
        al_map_keys(active),
        make_wspendingdowns(AlMap{}, AlMap{}, AlMap{})
      );
      (void)(ws_reaper_await_downs(pending, (al_sys_time_ns() + int64_t{2000000000})));
    }
    (void)(al_send(reply_to, WsReaperStopped{reaper_self}));
    return al_sym("stopped");
  }
  return ws_reaper_loop(handler, opts, reaper_self, active);
}

/// Supervised TCP accept loop forwarding each accepted socket to the WebSocket reaper.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym ws_accept_loop(int64_t lfd, AlPid<WsReaperMsg> reaper, int64_t poll_ms) {
  const auto cfd = net::acr_tcp_accept_opt(lfd, poll_ms);
  if (!al_is_null(cfd)) {
    (void)(al_send(reaper, WsReaperAccept{cfd}));
  }
  return ws_accept_loop(lfd, reaper, poll_ms);
}

/// Open the shared WS/WSS TCP listener and supervise the accept loop feeding its reaper.
/// Return the server handle, or nil if the port cannot be bound.
// macro
[[nodiscard]] AlVal ws_serve_listener(auto port, auto opts, auto child, auto reaper_expr) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("lp"), sexp(al_sym("net/acr-tcp-listen-opt"), al_unquote(port)))),
    sexp(
      al_sym("if"),
      sexp(al_sym("null"), al_sym("lp")),
      nullptr,
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("lfd"), sexp(al_sym("car"), al_sym("lp"))),
          sexp(al_sym("bound-port"), sexp(al_sym("cdr"), al_sym("lp"))),
          sexp(al_sym("poll-ms"), sexp(al_sym("wsopts-accept-poll-ms"), al_unquote(opts))),
          sexp(al_sym("reaper"), al_unquote(reaper_expr)),
          sexp(
            al_sym("specs"),
            sexp(
              al_sym("list"),
              sexp(
                al_sym("sup/acr-child-spec"),
                al_unquote(child),
                sexp(
                  al_sym("lambda"),
                  nullptr,
                  sexp(al_sym("ws-accept-loop"), al_sym("lfd"), al_sym("reaper"), al_sym("poll-ms"))
                )
              )
            )
          ),
          sexp(
            sexp(al_sym("sup-pid"), sexp(al_sym("pid"), al_sym("sup/supctl"))),
            sexp(
              al_sym("sup/start-supervisor-typed-opts"),
              sexp(al_sym("quote"), al_sym("one-for-one")),
              al_sym("specs"),
              int64_t{100},
              int64_t{60}
            )
          ),
          sexp(
            al_sym("_ready"),
            sexp(
              al_sym("recv-match"),
              sexp(
                sexp(
                  al_sym("list"),
                  sexp(al_sym("quote"), al_sym("sup-ready")),
                  al_sym("p"),
                  al_sym("_")
                ),
                al_sym(":when"),
                sexp(al_sym("equal"), al_sym("p"), al_sym("sup-pid")),
                sexp(al_sym("quote"), al_sym("ok"))
              ),
              sexp(sexp(al_sym(":after"), int64_t{5000}), sexp(al_sym("quote"), al_sym("timeout")))
            )
          )
        ),
        sexp(
          al_sym("make-wsserver"),
          al_sym("lfd"),
          al_sym("bound-port"),
          al_sym("sup-pid"),
          al_sym("reaper")
        )
      )
    )
  ));
}

/// Start a supervised green-actor WebSocket server on port (0 = ephemeral) with custom WsOpts.
// effects: (!io !fs-ro !actors !e)
template <typename R = AlVal>
[[nodiscard]] std::optional<WsServer> acr_ws_serve_opts(int64_t port, std::type_identity_t<std::function<R(WsConn)>> handler, WsOpts opts) {
  return ws_serve_listener(
    port,
    opts,
    al_sym("ws-listener"),
    al_spawn([=]() -> AlVal {
      return ws_reaper_loop(handler, opts, al_self(), {});
    }, nullptr)
  );
}

/// Start a supervised green-actor WebSocket server on port (0 = ephemeral) with default WsOpts.
// effects: (!io !fs-ro !actors !e)
template <typename R = AlVal>
[[nodiscard]] std::optional<WsServer> acr_ws_serve(int64_t port, std::type_identity_t<std::function<R(WsConn)>> handler) {
  return acr_ws_serve_opts(port, handler, acr_ws_default_opts());
}

/// Return the bound TCP port number of a running WebSocket server.
[[nodiscard]] int64_t acr_ws_port(WsServer srv) {
  return srv.port;
}

/// Cleanly stop a running WebSocket server: stop supervisor, close listener socket, stop reaper.
// effects: (!io !actors)
[[nodiscard]] bool acr_ws_stop(WsServer srv) {
  const auto sup_pid = srv.sup;
  const auto lfd = srv.lfd;
  const auto reaper = srv.reaper;
  const auto me = al_self();
  (void)(al_send(sup_pid, al_cons(al_sym("stop"), al_cons(me, nullptr))));
  (void)(net::acr_tcp_close(lfd));
  {
    const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
    if (al_is_null(xar_msg)) {
      (void)(al_sym("timeout"));
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      bool xar_mdone = false;
      if (!xar_mdone && ((al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("sup-stopped")) &&
        (al_is_pair(al_tail(xar_m)) && al_is_null(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        if (al_equal(p, sup_pid)) {
          xar_mdone = true;
          (void)(al_sym("ok"));
        }
      }
    }
  }
  (void)(al_send(reaper, WsReaperStop{me}));
  {
    const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
    if (al_is_null(xar_msg)) {
      (void)(al_sym("timeout"));
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      bool xar_mdone = false;
      if (const auto* xar_v = al_get_if<WsReaperStopped>(xar_m); !xar_mdone && xar_v != nullptr) {
        const auto p = xar_v->from;
        if (al_equal(p, reaper)) {
          xar_mdone = true;
          (void)(al_sym("ok"));
        }
      }
    }
  }
  return true;
}

/// Extract the underlying TCP socket descriptor from a TLSConnection.
// local
[[nodiscard]] int64_t wss_tls_fd(tls::Tlsconnection conn) {
  (void)(conn);
  if (false) {
    return f;
  }
  return {};
}

/// Write complete plaintext data through TLS, returning the updated connection or nil (socket closed).
// local
// effects: !io
[[nodiscard]] std::optional<tls::Tlsconnection> wss_tls_write_all(tls::Tlsconnection conn, std::string data) {
  return tls::acr_tls_write(conn, data);
}

/// Milliseconds left before an absolute deadline (at least 1 while time remains, 0 once expired).
// local
// effects: !io
[[nodiscard]] int64_t wss_ms_left(int64_t deadline_ns) {
  const auto left = al_fx_sub(deadline_ns, al_sys_time_ns());
  if (left <= int64_t{0}) {
    return int64_t{0};
  } else {
    return al_fx_add(al_fx_div(left, int64_t{1000000}), int64_t{1});
  }
}

/// Absolute deadline for a relative timeout, or -1 for an infinite (negative or overflow-clamped) timeout.
// local
// effects: !io
[[nodiscard]] int64_t wss_deadline(int64_t timeout_ms) {
  if (timeout_ms < int64_t{0}) {
    return int64_t{-1};
  } else {
    const auto now = al_sys_time_ns();
    const auto max_ms = al_fx_div(al_fx_sub(int64_t{1152921504606846975LL}, now), int64_t{1000000});
    if (timeout_ms > max_ms) {
      return int64_t{-1};
    } else {
      return al_fx_add(now, al_fx_mul(timeout_ms, int64_t{1000000}));
    }
  }
}

/// Split a completed WSS TLS Upgrade header buffer at "\r\n\r\n" offset idx, failing closed above max-bytes.
// local
[[nodiscard]] WssTlsHdr wss_tls_hdr_split(tls::Tlsconnection conn, std::string full, int64_t idx, int64_t max_bytes) {
  if (idx > max_bytes) {
    return WssTlsHdrErr{conn, al_sym("too-large"), "header too large"};
  } else {
    const auto after = al_fx_add(idx, int64_t{4});
    const auto flen = al_len(full);
    return WssTlsHdrOk{conn, al_sub(full, int64_t{0}, idx), ((after == flen) ? al_str("") : al_str(al_sub(full, after, flen)))};
  }
}

/// O(N) TLS header gather loop: accumulates decrypted records in parts and probes only (tail + data)
/// for "\r\n\r\n" under one deadline-ns (prevents quadratic copying on 1-byte TLS record trickles).
// local
// effects: !io
[[nodiscard]] WssTlsHdr wss_tls_hdr_gather(tls::Tlsconnection conn, std::vector<std::string> parts, int64_t total, std::string tail, int64_t max_bytes, int64_t deadline_ns, int64_t empty_budget) {
  if (total >= al_fx_add(max_bytes, int64_t{4})) {
    return WssTlsHdrErr{conn, al_sym("too-large"), "header too large"};
  } else {
    const auto ms = ws_hdr_ms_left(deadline_ns);
    if (ms == int64_t{0}) {
      return WssTlsHdrErr{conn, al_sym("timeout"), "header read timeout"};
    } else {
      const auto rd = tls::acr_tls_read(conn, ms);
      if (al_is_null(rd)) {
        return WssTlsHdrErr{conn, al_sym("eof"), "tls read failed"};
      } else if (!al_is_str(al_tail(rd))) {
        return WssTlsHdrErr{al_head(rd), al_sym("eof"), "unexpected eof in headers"};
      } else if (al_len(al_tail(rd)) == int64_t{0}) {
        if (empty_budget <= int64_t{0}) {
          return WssTlsHdrErr{al_head(rd), al_sym("eof"), "empty record flood"};
        } else {
          return wss_tls_hdr_gather(
            al_head(rd),
            parts,
            total,
            tail,
            max_bytes,
            deadline_ns,
            al_fx_sub(empty_budget, int64_t{1})
          );
        }
      } else {
        const auto data = al_tail(rd);
        const auto probe = al_if((al_len(tail) == int64_t{0}), [&]() { return data; }, [&]() { return al_cat(tail, data); });
        const auto k = al_string_find(probe, "\r\n\r\n", int64_t{0});
        const auto next_parts = al_cons(data, parts);
        const auto next_total = al_fx_add(total, al_len(data));
        if (k >= int64_t{0}) {
          return wss_tls_hdr_split(
            al_head(rd),
            ws_join_chunks(next_parts),
            al_fx_add(al_fx_sub(total, al_len(tail)), k),
            max_bytes
          );
        } else {
          return wss_tls_hdr_gather(
            al_head(rd),
            next_parts,
            next_total,
            ws_tail(probe, int64_t{3}),
            max_bytes,
            deadline_ns,
            int64_t{32}
          );
        }
      }
    }
  }
}

/// Read HTTP headers from TLS until "\r\n\r\n" (bounded by max-bytes and one absolute deadline) in O(N) time.
/// A nil TLS read is terminal, so every error returns the latest state for the caller to close.
// local
// effects: !io
[[nodiscard]] WssTlsHdr wss_tls_read_http_hdr(tls::Tlsconnection conn, std::string buf, int64_t max_bytes, int64_t deadline_ns, int64_t scan_from, int64_t empty_budget) {
  const auto blen = al_len(buf);
  const auto idx = ((blen == int64_t{0}) ? int64_t{-1} : al_string_find(buf, "\r\n\r\n", scan_from));
  if (idx >= int64_t{0}) {
    return wss_tls_hdr_split(conn, buf, idx, max_bytes);
  } else if (blen >= al_fx_add(max_bytes, int64_t{4})) {
    return WssTlsHdrErr{conn, al_sym("too-large"), "header too large"};
  } else {
    return wss_tls_hdr_gather(
      conn,
      al_if((blen == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(buf); }),
      blen,
      ws_tail(buf, int64_t{3}),
      max_bytes,
      deadline_ns,
      empty_budget
    );
  }
}

/// Finish parsing once header and payload length are known: wait for the whole frame, then unmask it.
/// Guard against 61-bit fixnum wraparound when plen approaches 2^60 - 1.
// local
[[nodiscard]] WssParse wss_parse_body(std::string buf, int64_t off, int64_t n, bool fin, int64_t opcode, bool masked, int64_t hlen, int64_t plen) {
  const auto hdr = al_fx_add(hlen, (masked ? int64_t{4} : int64_t{0}));
  const auto fx_max = int64_t{1152921504606846975LL};
  if ((n < hdr) || (plen > al_fx_sub(n, hdr))) {
    return WssParseNeed{al_if((plen > al_fx_sub(fx_max, hdr)), [&]() { return fx_max; }, [&]() { return al_fx_add(hdr, plen); })};
  } else {
    const auto pstart = al_fx_add(off, hdr);
    return WssParseFrame{fin, opcode, (masked ? al_str(wire::ws_unmask(buf, pstart, plen, al_fx_add(off, hlen))) : al_str(al_sub(buf, pstart, al_fx_add(pstart, plen)))), al_fx_add(hdr, plen)};
  }
}

/// Parse and validate one RFC 6455 frame at buf[off..]: RSV, opcode, control-frame FIN and length,
/// mask direction, minimal length encoding, and max-frame-bytes, reporting errors as soon as known.
// local
[[nodiscard]] WssParse wss_parse_frame(std::string buf, int64_t off, bool is_client, int64_t max_frame_bytes) {
  const auto n = al_fx_sub(al_len(buf), off);
  if (n < int64_t{2}) {
    return WssParseNeed{int64_t{2}};
  } else {
    const auto b0 = al_at(buf, off);
    const auto b1 = al_at(buf, al_fx_add(off, int64_t{1}));
    const auto fin = (!((b0 & int64_t{128}) == int64_t{0}));
    const auto rsv = (b0 & int64_t{112});
    const auto opcode = (b0 & int64_t{15});
    const auto masked = (!((b1 & int64_t{128}) == int64_t{0}));
    const auto len7 = (b1 & int64_t{127});
    const auto is_ctrl = (opcode >= int64_t{8});
    const auto hlen = [&]() -> AlVal {
      if (len7 == int64_t{126}) {
        return int64_t{4};
      } else if (len7 == int64_t{127}) {
        return int64_t{10};
      } else {
        return int64_t{2};
      }
    }();
    if (!(rsv == int64_t{0})) {
      return WssParseErr{int64_t{1002}, "non-zero RSV bits"};
    } else if (!al_truthy(wire::ws_valid_opcode_p(opcode))) {
      return WssParseErr{int64_t{1002}, "unsupported opcode"};
    } else if (al_truthy(is_ctrl) && (!al_truthy(fin))) {
      return WssParseErr{int64_t{1002}, "fragmented control frame"};
    } else if (al_truthy(is_ctrl) && (len7 > int64_t{125})) {
      return WssParseErr{int64_t{1002}, "control frame payload > 125"};
    } else if ((!is_client) && (!al_truthy(masked))) {
      return WssParseErr{int64_t{1002}, "unmasked client frame"};
    } else if (is_client && al_truthy(masked)) {
      return WssParseErr{int64_t{1002}, "masked server frame"};
    } else if (len7 <= int64_t{125}) {
      if (len7 > max_frame_bytes) {
        return WssParseErr{int64_t{1009}, "frame exceeds max-frame-bytes"};
      } else {
        return wss_parse_body(buf, off, n, al_truthy(fin), opcode, al_truthy(masked), int64_t{2}, len7);
      }
    } else if (n < hlen) {
      return WssParseNeed{hlen};
    } else if (len7 == int64_t{126}) {
      const auto plen = wire::u16_be_at(buf, al_fx_add(off, int64_t{2}));
      if (plen < int64_t{126}) {
        return WssParseErr{int64_t{1002}, "non-minimal 16-bit payload length"};
      } else if (plen > max_frame_bytes) {
        return WssParseErr{int64_t{1009}, "frame exceeds max-frame-bytes"};
      } else {
        return wss_parse_body(buf, off, n, al_truthy(fin), opcode, al_truthy(masked), int64_t{4}, plen);
      }
    } else {
      const auto hi = wire::u32_be_at(buf, al_fx_add(off, int64_t{2}));
      const auto lo = wire::u32_be_at(buf, al_fx_add(off, int64_t{6}));
      const auto max_hi = al_shr(max_frame_bytes, int64_t{32});
      const auto max_lo = (max_frame_bytes & int64_t{4294967295LL});
      if (!((hi & int64_t{2147483648LL}) == int64_t{0})) {
        return WssParseErr{int64_t{1002}, "64-bit payload length has MSB set"};
      } else if ((hi == int64_t{0}) && (lo < int64_t{65536})) {
        return WssParseErr{int64_t{1002}, "non-minimal 64-bit payload length"};
      } else if ((hi > max_hi) || ((hi == max_hi) && (lo > max_lo))) {
        return WssParseErr{int64_t{1009}, "frame exceeds max-frame-bytes"};
      } else {
        return wss_parse_body(
          buf,
          off,
          n,
          al_truthy(fin),
          opcode,
          al_truthy(masked),
          int64_t{10},
          (al_shl(hi, int64_t{32}) | lo)
        );
      }
    }
  }
}

/// Maximum frames (including empty continuations) in one fragmented message, for ws:// and wss://.
// local
[[nodiscard]] int64_t wss_max_fragments() {
  return int64_t{65536};
}

/// Plaintext chunks the pump may forward before it must wait for reader credit.
// local
[[nodiscard]] int64_t wss_pump_window() {
  return int64_t{16};
}

/// Fresh reader state holding the plaintext left over from the HTTP upgrade.
// local
[[nodiscard]] WssRd wss_rd_init(std::string leftover) {
  return make_wssrd(
    leftover,
    int64_t{0},
    nullptr,
    int64_t{0},
    int64_t{2},
    int64_t{0},
    int64_t{0},
    nullptr,
    int64_t{0},
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
}

/// Copy a WssRd, replacing the named fields: (wssrd-copy st buf expr off expr ...). Every other field is
/// read from st through its accessor, in declaration order.
// macro
[[nodiscard]] AlVal wssrd_copy(auto st, const std::vector<AlVal>& kvs) {
  const auto defaults = al_list(
    al_cons(al_sym("buf"), al_quasiquote(sexp(al_sym("wssrd-buf"), al_unquote(st)))),
    al_cons(al_sym("off"), al_quasiquote(sexp(al_sym("wssrd-off"), al_unquote(st)))),
    al_cons(al_sym("pend"), al_quasiquote(sexp(al_sym("wssrd-pend"), al_unquote(st)))),
    al_cons(al_sym("pend-len"), al_quasiquote(sexp(al_sym("wssrd-pend-len"), al_unquote(st)))),
    al_cons(al_sym("need"), al_quasiquote(sexp(al_sym("wssrd-need"), al_unquote(st)))),
    al_cons(al_sym("frag-op"), al_quasiquote(sexp(al_sym("wssrd-frag-op"), al_unquote(st)))),
    al_cons(al_sym("frag-len"), al_quasiquote(sexp(al_sym("wssrd-frag-len"), al_unquote(st)))),
    al_cons(al_sym("frag-parts"), al_quasiquote(sexp(al_sym("wssrd-frag-parts"), al_unquote(st)))),
    al_cons(al_sym("frag-count"), al_quasiquote(sexp(al_sym("wssrd-frag-count"), al_unquote(st)))),
    al_cons(al_sym("eof"), al_quasiquote(sexp(al_sym("wssrd-eof"), al_unquote(st)))),
    al_cons(al_sym("closed"), al_quasiquote(sexp(al_sym("wssrd-closed"), al_unquote(st)))),
    al_cons(al_sym("pong-out"), al_quasiquote(sexp(al_sym("wssrd-pong-out"), al_unquote(st)))),
    al_cons(al_sym("pong-pend"), al_quasiquote(sexp(al_sym("wssrd-pong-pend"), al_unquote(st))))
  );
  const auto find = [=](auto self, auto k, auto xs) -> AlVal {
    if (al_is_null(xs)) {
      return nullptr;
    } else if (al_eq(al_head(xs), k)) {
      return xs;
    } else {
      return self(self, k, al_tail(al_tail(xs)));
    }
  };
  const auto fill = [=](auto self, auto fields) -> AlVal {
    if (al_is_null(fields)) {
      return nullptr;
    } else {
      const auto field = al_head(fields);
      const auto hit = find(find, al_head(field), kvs);
      return al_cons(al_if(al_is_null(hit), [&]() { return al_tail(field); }, [&]() { return al_head(al_tail(hit)); }), self(self, al_tail(fields)));
    }
  };
  return al_quasiquote(sexp(al_sym("make-wssrd"), al_unquote_splice(fill(fill, defaults))));
}

/// Copy a reader state with new buffer position, need, and fragment state.
// local
[[nodiscard]] WssRd wss_rd_with(WssRd st, std::string buf, int64_t off, int64_t need, int64_t frag_op, int64_t frag_len, std::vector<std::string> frag_parts, int64_t frag_count) {
  return wssrd_copy(
    st,
    buf,
    buf,
    off,
    off,
    need,
    need,
    frag_op,
    frag_op,
    frag_len,
    frag_len,
    frag_parts,
    frag_parts,
    frag_count,
    frag_count
  );
}

/// Terminal reader state: every buffer released and further reads answered with nil.
// local
[[nodiscard]] WssRd wss_rd_closed([[maybe_unused]] WssRd st) {
  return make_wssrd(
    "",
    int64_t{0},
    nullptr,
    int64_t{0},
    int64_t{2},
    int64_t{0},
    int64_t{0},
    nullptr,
    int64_t{0},
    true,
    true,
    nullptr,
    nullptr
  );
}

/// Join pending chunks onto the unread tail of buf in one copy.
// local
[[nodiscard]] WssRd wss_rd_compact(WssRd st) {
  const auto buf = st.buf;
  const auto tail = al_sub(buf, st.off, al_len(buf));
  return wssrd_copy(
    st,
    buf,
    al_bytes_concat(al_cons(tail, al_reverse(st.pend))),
    off,
    int64_t{0},
    pend,
    nullptr,
    pend_len,
    int64_t{0}
  );
}

/// Queue one plaintext chunk from the pump without copying the buffer.
// local
[[nodiscard]] WssRd wss_rd_add_chunk(WssRd st, std::string chunk) {
  return wssrd_copy(
    st,
    pend,
    al_cons(chunk, st.pend),
    pend_len,
    al_fx_add(st.pend_len, al_len(chunk))
  );
}

/// Record that the pump finished (TLS EOF, close_notify, or a terminal TLS error).
// local
[[nodiscard]] WssRd wss_rd_set_eof(WssRd st) {
  return wssrd_copy(st, eof, true);
}

/// Copy a reader state with a new auto-Pong window (in-flight flag and pending Ping payload).
// local
[[nodiscard]] WssRd wss_rd_pong(WssRd st, bool out, std::optional<std::string> pending) {
  return wssrd_copy(st, pong_out, out, pong_pend, pending);
}

/// Queue a frame on the writer without waiting for its acknowledgement, so a backpressured writer cannot
/// stretch a receive past its deadline; the acknowledgement comes back to this reader.
// local
// effects: !actors
[[nodiscard]] bool wss_post_frame(AlPid<WsWriterCmd> writer, int64_t opcode, std::string payload) {
  const AlPid<WsWriterReply> me = al_self();
  return al_truthy(al_send(writer, WsWriteFrame{me, opcode, true, payload}));
}

/// Answer a Ping. At most one Pong is in flight: while the writer has not acknowledged it, only the
/// latest Ping payload is remembered (RFC 6455 5.5.3), so a Ping flood cannot queue unbounded Pong
/// records on the writer or acknowledgements on this reader.
// local
// effects: !actors
[[nodiscard]] WssRd wss_rd_queue_pong(WssRd st, AlPid<WsWriterCmd> writer, std::string payload) {
  if (al_truthy(st.pong_out)) {
    return wss_rd_pong(st, true, payload);
  } else {
    (void)(wss_post_frame(writer, int64_t{10}, payload));
    return wss_rd_pong(st, true, std::nullopt);
  }
}

/// A writer acknowledgement retires the in-flight Pong: send the latest pending Ping's Pong, if any,
/// or leave the window empty. Terminal states ignore it (only the Close acknowledgement remains).
// local
// effects: !actors
[[nodiscard]] WssRd wss_rd_pong_acked(WssRd st, AlPid<WsWriterCmd> writer) {
  const auto pending = st.pong_pend;
  if (al_truthy(st.closed)) {
    return st;
  } else if (al_is_null(pending)) {
    return wss_rd_pong(st, false, std::nullopt);
  } else {
    (void)(wss_post_frame(writer, int64_t{10}, pending));
    return wss_rd_pong(st, true, std::nullopt);
  }
}

/// Queue a Close frame (at most once per connection) on the writer, optionally closing the transport.
// local
// effects: !actors
[[nodiscard]] bool wss_post_close(AlPid<WsWriterCmd> writer, int64_t code, std::string reason, bool shutdown) {
  const AlPid<WsWriterReply> me = al_self();
  return al_truthy(al_send(writer, WsWriteClose{me, code, reason, shutdown}));
}

/// Fail the connection with a protocol error: queue the Close and deliver a terminal 'error message.
// local
// effects: !actors
[[nodiscard]] WssRdOut wss_rd_fail(AlPid<WsWriterCmd> writer, int64_t code, std::string detail) {
  (void)(wss_post_close(writer, code, detail, false));
  return make_wssrdout(
    wss_rd_closed(wss_rd_init("")),
    make_wsmessage(al_sym("error"), detail, code)
  );
}

/// Handle a validated peer Close frame: check status code and UTF-8 reason, echo Close, and finish.
// local
// effects: !actors
[[nodiscard]] WssRdOut wss_rd_close_frame(AlPid<WsWriterCmd> writer, std::string payload) {
  const auto plen = al_len(payload);
  const auto done = wss_rd_closed(wss_rd_init(""));
  if (plen == int64_t{0}) {
    (void)(wss_post_close(writer, int64_t{0}, "", false));
    return make_wssrdout(done, make_wsmessage(al_sym("close"), "", int64_t{1005}));
  } else if (plen == int64_t{1}) {
    return wss_rd_fail(writer, int64_t{1002}, "invalid close payload length");
  } else {
    const auto code = wire::u16_be_at(payload, int64_t{0});
    const auto reason = al_if((plen > int64_t{2}), [&]() { return al_sub(payload, int64_t{2}, plen); }, [&]() { return ""; });
    if (!al_truthy(wire::ws_valid_close_code_p(code))) {
      return wss_rd_fail(writer, int64_t{1002}, "invalid close status code");
    } else if (!al_truthy(wire::ws_valid_utf8_p(reason))) {
      return wss_rd_fail(writer, int64_t{1007}, "invalid UTF-8 in close reason");
    } else {
      (void)(wss_post_close(writer, code, reason, false));
      return make_wssrdout(done, make_wsmessage(al_sym("close"), reason, code));
    }
  }
}

/// True when a non-negative WSS deadline has elapsed.
// local
// effects: !io
[[nodiscard]] bool wss_deadline_expired_p(int64_t deadline_ns) {
  return ((deadline_ns >= int64_t{0}) && (wss_ms_left(deadline_ns) == int64_t{0}));
}

/// Wait (until the deadline, -1 = forever, 0 ms = non-blocking poll of already-queued pump chunks) for the
/// pump's next chunk or EOF, returning credit for each chunk consumed and retiring the in-flight Pong on each
/// writer acknowledgement; on timeout the state is returned with a nil message.
// local
// effects: (!io !actors)
[[nodiscard]] WssRdOut wss_rd_wait(WssRd st, bool is_client, int64_t max_frame_bytes, AlPid<WsWriterCmd> writer, std::optional<AlPid<WssPumpCmd>> pump, int64_t deadline_ns) {
  const auto ms = al_if((deadline_ns < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return wss_ms_left(deadline_ns); });
  if (ms < int64_t{0}) {
    const auto xar_msg = al_recv(); // recv-match
    if (const auto* xar_v = al_get_if<WsReaderPumpData>(xar_msg)) {
      const auto chunk = xar_v->chunk;
      if (al_is_null(pump)) {
        (void)(nullptr);
      } else {
        (void)(al_send(pump, WssPumpCredit{int64_t{1}}));
      }
      return wss_rd_next(
        wss_rd_add_chunk(st, chunk),
        is_client,
        max_frame_bytes,
        writer,
        pump,
        deadline_ns
      );
    }
    if (const auto* xar_v = al_get_if<WsReaderPumpEof>(xar_msg)) {
      (void)xar_v;
      return wss_rd_next(wss_rd_set_eof(st), is_client, max_frame_bytes, writer, pump, deadline_ns);
    }
    if (const auto* xar_v = al_get_if<WsWriteAck>(xar_msg)) {
      (void)xar_v;
      return wss_rd_wait(
        wss_rd_pong_acked(st, writer),
        is_client,
        max_frame_bytes,
        writer,
        pump,
        deadline_ns
      );
    }
    return {};
  } else {
    const auto xar_msg = al_recv_timeout(ms); // recv-match
    if (al_is_null(xar_msg)) {
      return make_wssrdout(st, nullptr);
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<WsReaderPumpData>(xar_m)) {
        const auto chunk = xar_v->chunk;
        if (al_is_null(pump)) {
          (void)(nullptr);
        } else {
          (void)(al_send(pump, WssPumpCredit{int64_t{1}}));
        }
        return wss_rd_next(
          wss_rd_add_chunk(st, chunk),
          is_client,
          max_frame_bytes,
          writer,
          pump,
          deadline_ns
        );
      }
      if (const auto* xar_v = al_get_if<WsReaderPumpEof>(xar_m)) {
        (void)xar_v;
        return wss_rd_next(wss_rd_set_eof(st), is_client, max_frame_bytes, writer, pump, deadline_ns);
      }
      if (const auto* xar_v = al_get_if<WsWriteAck>(xar_m)) {
        (void)xar_v;
        return wss_rd_wait(
          wss_rd_pong_acked(st, writer),
          is_client,
          max_frame_bytes,
          writer,
          pump,
          deadline_ns
        );
      }
      return {};
    }
  }
}

/// Apply one parsed frame: answer Pings through the one-Pong window, deliver Pongs outside fragmentation,
/// finish on Close, and reassemble data/continuation frames with size, fragment-count, and UTF-8 checks.
// local
// effects: (!io !actors)
[[nodiscard]] WssRdOut wss_rd_frame(WssRd st, bool fin, int64_t opcode, std::string payload, int64_t used, bool is_client, int64_t max_frame_bytes, AlPid<WsWriterCmd> writer, std::optional<AlPid<WssPumpCmd>> pump, int64_t deadline_ns) {
  const auto frag_op = st.frag_op;
  const auto frag_len = st.frag_len;
  const auto parts = st.frag_parts;
  const auto fcount = st.frag_count;
  const auto buf = st.buf;
  const auto off1 = al_fx_add(st.off, used);
  const auto plen = al_len(payload);
  if (opcode == int64_t{9}) {
    const auto st1 = wss_rd_queue_pong(
      wss_rd_with(st, buf, off1, int64_t{2}, frag_op, frag_len, parts, fcount),
      writer,
      payload
    );
    if (wss_deadline_expired_p(deadline_ns)) {
      return make_wssrdout(st1, nullptr);
    } else {
      return wss_rd_next(st1, is_client, max_frame_bytes, writer, pump, deadline_ns);
    }
  } else if (opcode == int64_t{10}) {
    const auto st1 = wss_rd_with(st, buf, off1, int64_t{2}, frag_op, frag_len, parts, fcount);
    if (frag_op > int64_t{0}) {
      if (wss_deadline_expired_p(deadline_ns)) {
        return make_wssrdout(st1, nullptr);
      } else {
        return wss_rd_next(st1, is_client, max_frame_bytes, writer, pump, deadline_ns);
      }
    } else {
      return make_wssrdout(st1, make_wsmessage(al_sym("pong"), payload, int64_t{0}));
    }
  } else if (opcode == int64_t{8}) {
    return wss_rd_close_frame(writer, payload);
  } else if (opcode == int64_t{0}) {
    if (frag_op == int64_t{0}) {
      return wss_rd_fail(writer, int64_t{1002}, "unexpected continuation frame");
    } else if (plen > al_fx_sub(max_frame_bytes, frag_len)) {
      return wss_rd_fail(writer, int64_t{1009}, "fragmented message exceeds max-frame-bytes");
    } else if (fcount >= wss_max_fragments()) {
      return wss_rd_fail(writer, int64_t{1009}, "fragmented message has too many frames");
    } else if (fin) {
      const auto full = al_bytes_concat(al_reverse(al_if((plen == int64_t{0}), [&]() { return parts; }, [&]() { return al_cons(payload, parts); })));
      if ((frag_op == int64_t{1}) && (!al_truthy(wire::ws_valid_utf8_p(full)))) {
        return wss_rd_fail(writer, int64_t{1007}, "invalid UTF-8 in text message");
      } else {
        return make_wssrdout(
          wss_rd_with(st, buf, off1, int64_t{2}, int64_t{0}, int64_t{0}, {}, int64_t{0}),
          make_wsmessage(
            ((frag_op == int64_t{1}) ? al_sym("text") : al_sym("binary")),
            full,
            int64_t{0}
          )
        );
      }
    } else {
      const auto st1 = wss_rd_with(
        st,
        buf,
        off1,
        int64_t{2},
        frag_op,
        al_fx_add(frag_len, plen),
        al_if((plen == int64_t{0}), [&]() { return parts; }, [&]() { return al_cons(payload, parts); }),
        al_fx_add(fcount, int64_t{1})
      );
      if (wss_deadline_expired_p(deadline_ns)) {
        return make_wssrdout(st1, nullptr);
      } else {
        return wss_rd_next(st1, is_client, max_frame_bytes, writer, pump, deadline_ns);
      }
    }
  } else if (frag_op > int64_t{0}) {
    return wss_rd_fail(writer, int64_t{1002}, "data frame interleaved in fragmented message");
  } else if (fin) {
    if ((opcode == int64_t{1}) && (!al_truthy(wire::ws_valid_utf8_p(payload)))) {
      return wss_rd_fail(writer, int64_t{1007}, "invalid UTF-8 in text frame");
    } else {
      return make_wssrdout(
        wss_rd_with(st, buf, off1, int64_t{2}, int64_t{0}, int64_t{0}, {}, int64_t{0}),
        make_wsmessage(
          ((opcode == int64_t{1}) ? al_sym("text") : al_sym("binary")),
          payload,
          int64_t{0}
        )
      );
    }
  } else {
    const auto st1 = wss_rd_with(
      st,
      buf,
      off1,
      int64_t{2},
      opcode,
      plen,
      al_if((plen == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(payload); }),
      int64_t{1}
    );
    if (wss_deadline_expired_p(deadline_ns)) {
      return make_wssrdout(st1, nullptr);
    } else {
      return wss_rd_next(st1, is_client, max_frame_bytes, writer, pump, deadline_ns);
    }
  }
}

/// Produce the next complete message from buffered plaintext, pulling pump chunks until the deadline.
/// Pending chunks are joined only once enough bytes for the next parse step have arrived.
// local
// effects: (!io !actors)
[[nodiscard]] WssRdOut wss_rd_next(WssRd st, bool is_client, int64_t max_frame_bytes, AlPid<WsWriterCmd> writer, std::optional<AlPid<WssPumpCmd>> pump, int64_t deadline_ns) {
  const auto avail = al_fx_add(al_fx_sub(al_len(st.buf), st.off), st.pend_len);
  if (al_truthy(st.closed)) {
    return make_wssrdout(st, nullptr);
  } else if ((!al_is_null(st.pend)) && (avail >= st.need)) {
    return wss_rd_next(wss_rd_compact(st), is_client, max_frame_bytes, writer, pump, deadline_ns);
  } else {
    const auto xar_m = wss_parse_frame(st.buf, st.off, is_client, max_frame_bytes);
    if (const auto* xar_v = al_get_if<WssParseErr>(xar_m)) {
      const auto code = xar_v->code;
      const auto detail = xar_v->detail;
      return wss_rd_fail(writer, code, detail);
    }
    if (const auto* xar_v = al_get_if<WssParseFrame>(xar_m)) {
      const auto fin = xar_v->fin;
      const auto opcode = xar_v->opcode;
      const auto payload = xar_v->payload;
      const auto used = xar_v->used;
      return wss_rd_frame(
        st,
        al_truthy(fin),
        opcode,
        payload,
        used,
        is_client,
        max_frame_bytes,
        writer,
        pump,
        deadline_ns
      );
    }
    if (const auto* xar_v = al_get_if<WssParseNeed>(xar_m)) {
      const auto k = xar_v->need;
      const auto st1 = wss_rd_with(
        st,
        st.buf,
        st.off,
        k,
        st.frag_op,
        st.frag_len,
        st.frag_parts,
        st.frag_count
      );
      if ((!al_is_null(st.pend)) && (avail >= k)) {
        return wss_rd_next(wss_rd_compact(st1), is_client, max_frame_bytes, writer, pump, deadline_ns);
      } else if (al_truthy(st.eof)) {
        return make_wssrdout(wss_rd_closed(st), nullptr);
      } else {
        return wss_rd_wait(st1, is_client, max_frame_bytes, writer, pump, deadline_ns);
      }
    }
    return {};
  }
}

/// After the peer's Close was requested, keep reading (discarding in-flight data and Pongs) until the
/// peer's Close, a protocol error, EOF, or the shared deadline.
// local
// effects: (!io !actors)
[[nodiscard]] std::optional<WsMessage> wss_rd_drain(WssRd st, bool is_client, int64_t max_frame_bytes, AlPid<WsWriterCmd> writer, std::optional<AlPid<WssPumpCmd>> pump, int64_t deadline_ns) {
  const auto out = wss_rd_next(st, is_client, max_frame_bytes, writer, pump, deadline_ns);
  const auto msg = out.msg;
  const auto st1 = out.st;
  if (al_is_null(msg) || al_truthy(st1.closed)) {
    return msg;
  } else if (al_eq(msg.kind, al_sym("close")) || al_eq(msg.kind, al_sym("error"))) {
    return msg;
  } else {
    return wss_rd_drain(st1, is_client, max_frame_bytes, writer, pump, deadline_ns);
  }
}

/// Collect returned credits without blocking, then block for credit while the window is full; a dead
/// reader never returns credit, but its link then kills the pump.
// local
// effects: !actors
[[nodiscard]] int64_t wss_pump_credits(int64_t inflight) {
  if (inflight >= wss_pump_window()) {
    const auto xar_msg = al_recv(); // recv-match
    if (const auto* xar_v = al_get_if<WssPumpCredit>(xar_msg)) {
      const auto n = xar_v->n;
      return wss_pump_credits(al_fx_sub(inflight, n));
    }
    return {};
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return inflight;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<WssPumpCredit>(xar_m)) {
        const auto n = xar_v->n;
        return wss_pump_credits(al_fx_sub(inflight, n));
      }
      return {};
    }
  }
}

/// Forward plaintext to the reader; signal authenticated KeyUpdate requests even without following data.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym wss_pump_loop(tls::Tlsconnection conn, AlPid<WsReaderCmd> reader, AlPid<WsWriterCmd> writer, int64_t inflight) {
  const auto credit = wss_pump_credits(inflight);
  const auto rd = tls::acr_tls_read_duplex(
    conn,
    int64_t{-1},
    [=]() -> AlVal {
      (void)(al_send(writer, WsWriteKeyUpdate{}));
      return true;
    }
  );
  if (al_is_null(rd)) {
    (void)(al_send(reader, WsReaderPumpEof{}));
    return al_sym("tls-error");
  } else if (!al_is_str(al_tail(rd))) {
    (void)(al_send(reader, WsReaderPumpEof{}));
    return al_sym("close-notify");
  } else {
    const auto c1 = al_head(rd);
    const auto chunk = al_tail(rd);
    if (al_len(chunk) == int64_t{0}) {
      return wss_pump_loop(c1, reader, writer, credit);
    } else {
      (void)(al_send(reader, WsReaderPumpData{chunk}));
      return wss_pump_loop(c1, reader, writer, al_fx_add(credit, int64_t{1}));
    }
  }
}

/// Prioritize already authenticated KeyUpdate requests over a queued application frame.
// local
// effects: (!io !actors)
[[nodiscard]] std::optional<tls::Tlsconnection> wss_write_ready(std::optional<tls::Tlsconnection> c) {
  if (al_is_null(c)) {
    return std::nullopt;
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return c;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<WsWriteKeyUpdate>(xar_m)) {
        (void)xar_v;
        return wss_write_ready(tls::acr_tls_key_update(c, nullptr));
      }
      return std::nullopt;
    }
  }
}

/// Dedicated WSS writer actor serializing outgoing frames through TLS (never reuses AEAD nonces). It
/// also answers a KeyUpdate the peer requested and sends close_notify with its latest state.
// local
// effects: (!io !fs-ro !actors)
[[nodiscard]] AlSym wss_writer_loop(std::optional<tls::Tlsconnection> conn, bool is_client, bool close_sent, bool conn_closed, std::optional<AlPid<WsConnReply>> owner) {
  const auto wself = al_self();
  const auto xar_msg = al_recv(); // recv-match
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    const auto reason = al_head(al_tail(al_tail(xar_msg)));
    if ((!al_is_null(owner)) && al_equal(p, owner)) {
      if (al_eq(reason, al_sym("normal")) && (!conn_closed) && (!al_is_null(conn))) {
        (void)(tls::acr_tls_close(conn));
      }
      return al_sym("owner-down");
    }
  }
  if (const auto* xar_v = al_get_if<WsWriteFrame>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto opcode = xar_v->opcode;
    const auto fin = xar_v->fin;
    const auto payload = xar_v->payload;
    if (close_sent || conn_closed || al_is_null(conn)) {
      (void)(al_send(reply_to, WsWriteAck{wself, false, true}));
      return wss_writer_loop(conn, is_client, close_sent, conn_closed, owner);
    } else {
      const auto mask4 = al_if(is_client, [&]() { return acr_ws_rand_bytes(int64_t{4}); }, [&]() { return ""; });
      const auto wire_2 = wire::encode_ws_frame(opcode, fin, is_client, mask4, payload);
      const auto ready = wss_write_ready(conn);
      const auto c1 = al_if(al_is_null(ready), [&]() { return nullptr; }, [&]() { return wss_tls_write_all((*ready), wire_2); });
      const auto ok = (!al_is_null(c1));
      (void)(al_send(reply_to, WsWriteAck{wself, al_truthy(ok), false}));
      return wss_writer_loop(
        al_if(al_truthy(ok), [&]() { return c1; }, [&]() { return conn; }),
        is_client,
        close_sent,
        (!al_truthy(ok)),
        owner
      );
    }
  }
  if (const auto* xar_v = al_get_if<WsWriteKeyUpdate>(xar_msg)) {
    (void)xar_v;
    if (conn_closed || al_is_null(conn)) {
      return wss_writer_loop(conn, is_client, close_sent, conn_closed, owner);
    } else {
      const auto c1 = tls::acr_tls_key_update(conn, nullptr);
      return wss_writer_loop(
        al_if(al_is_null(c1), [&]() { return conn; }, [&]() { return c1; }),
        is_client,
        close_sent,
        al_is_null(c1),
        owner
      );
    }
  }
  if (const auto* xar_v = al_get_if<WsWriteClose>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto code = xar_v->code;
    const auto reason = xar_v->reason;
    const auto shutdown_fd = xar_v->shutdown_fd;
    const auto already = close_sent;
    const auto c1 = [&]() -> AlVal {
      if (close_sent || conn_closed || al_is_null(conn)) {
        return conn;
      } else {
        const auto payload = wire::encode_close_payload(code, reason);
        const auto mask4 = al_if(is_client, [&]() { return acr_ws_rand_bytes(int64_t{4}); }, [&]() { return ""; });
        const auto wire_2 = wire::encode_ws_frame(int64_t{8}, true, is_client, mask4, payload);
        const auto ready = wss_write_ready(conn);
        if (al_is_null(ready)) {
          return nullptr;
        } else {
          return wss_tls_write_all((*ready), wire_2);
        }
      }
    }();
    const auto ok = al_or(
      close_sent,
      [&]() -> AlVal {
        return al_or(conn_closed, [&]() -> AlVal { return (al_is_null(conn) || (!al_is_null(c1))); });
      }
    );
    const auto write_failed = ((!close_sent) && (!conn_closed) && (!al_is_null(conn)) && al_is_null(c1));
    const auto already_closed = al_or(conn_closed, [&]() -> AlVal { return write_failed; });
    [[maybe_unused]] const auto _cl = al_if((al_truthy(shutdown_fd) && (!al_truthy(already_closed)) && (!al_is_null(c1))), [&]() { return tls::acr_tls_close(c1); }, [&]() { return nullptr; });
    const auto next_closed = al_or(already_closed, [&]() -> AlVal { return shutdown_fd; });
    (void)(al_send(reply_to, WsWriteAck{wself, al_truthy(ok), al_truthy(already)}));
    return wss_writer_loop(
      al_if(al_is_null(c1), [&]() { return conn; }, [&]() { return c1; }),
      is_client,
      true,
      al_truthy(next_closed),
      owner
    );
  }
  if (const auto* xar_v = al_get_if<WsWriterStop>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    if ((!conn_closed) && (!al_is_null(conn))) {
      (void)(tls::acr_tls_close(conn));
    }
    (void)(al_send(reply_to, WsWriteAck{wself, true, true}));
    return al_sym("stopped");
  }
  return wss_writer_loop(conn, is_client, close_sent, conn_closed, owner);
}

/// Unlink (so its death cannot propagate back to the reader), kill the pump if still running, and wait
/// briefly for its 'down so it is gone before the writer closes the socket.
// local
// effects: !actors
[[nodiscard]] bool wss_stop_pump(std::optional<AlPid<WssPumpCmd>> pump) {
  if (al_is_null(pump)) {
    return true;
  } else {
    (void)(sup::unlink(pump));
    (void)(al_monitor(pump));
    (void)(sup::exit_actor(pump, al_sym("kill")));
    const auto xar_msg = al_recv_timeout(int64_t{1000}); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        if (al_equal(p, pump)) {
          return true;
        }
      }
      return false;
    }
  }
}

/// React to the reader reaching a terminal state: stop the pump, and on a client (which has no owning
/// connection actor) ask the writer to close the transport so a dropped handle leaks nothing.
// local
// effects: !actors
[[nodiscard]] bool wss_rd_terminal(bool is_client, AlPid<WsWriterCmd> writer, std::optional<AlPid<WssPumpCmd>> pump, std::optional<AlPid<WsConnReply>> owner) {
  (void)(wss_stop_pump(pump));
  if (is_client && al_is_null(owner)) {
    return wss_post_close(writer, int64_t{0}, "", true);
  } else {
    return false;
  }
}

/// Dedicated WSS reader actor: owns buffered plaintext and reassembly state, answers each request by its
/// deadline, and leaves pump chunks in its mailbox between requests (preserving TLS backpressure).
// local
// effects: (!io !actors)
[[nodiscard]] AlSym wss_reader_loop(WssRd st, bool is_client, int64_t max_frame_bytes, AlPid<WsWriterCmd> writer, std::optional<AlPid<WssPumpCmd>> pump, std::optional<AlPid<WsConnReply>> owner) {
  const auto rself = al_self();
  const auto xar_msg = al_recv(); // recv-match
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    if ((!al_is_null(owner)) && al_equal(p, owner)) {
      (void)(wss_stop_pump(pump));
      return al_sym("owner-down");
    }
  }
  if (const auto* xar_v = al_get_if<WsReadMsg>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto timeout_ms = xar_v->timeout_ms;
    const auto out = wss_rd_next(st, is_client, max_frame_bytes, writer, pump, wss_deadline(timeout_ms));
    const auto st1 = out.st;
    const auto now_closed = al_and(st1.closed, [&]() -> AlVal { return (!al_truthy(st.closed)); });
    if (al_truthy(now_closed)) {
      (void)(wss_rd_terminal(is_client, writer, pump, owner));
    }
    (void)(al_send(reply_to, WsReadAns{rself, out.msg}));
    return wss_reader_loop(
      st1,
      is_client,
      max_frame_bytes,
      writer,
      al_if(al_truthy(st1.closed), [&]() { return nullptr; }, [&]() { return pump; }),
      owner
    );
  }
  if (const auto* xar_v = al_get_if<WsReaderDrainClose>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto timeout_ms = xar_v->timeout_ms;
    const auto msg = al_if(al_truthy(st.closed), [&]() { return nullptr; }, [&]() { return wss_rd_drain(st, is_client, max_frame_bytes, writer, pump, wss_deadline(timeout_ms)); });
    (void)(wss_stop_pump(pump));
    (void)(al_send(reply_to, WsReadAns{rself, msg}));
    return al_sym("stopped");
  }
  if (const auto* xar_v = al_get_if<WsReaderStop>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    (void)(wss_stop_pump(pump));
    (void)(al_send(reply_to, WsReadAns{rself, std::nullopt}));
    return al_sym("stopped");
  }
  if (const auto* xar_v = al_get_if<WsWriteAck>(xar_msg)) {
    (void)xar_v;
    return wss_reader_loop(
      wss_rd_pong_acked(st, writer),
      is_client,
      max_frame_bytes,
      writer,
      pump,
      owner
    );
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    return wss_reader_loop(st, is_client, max_frame_bytes, writer, pump, owner);
  }
  return {};
}

/// Give the writer only the sending capability and the linked pump only the receiving capability.
// local
// effects: (!io !fs-ro !actors)
[[nodiscard]] WsConn wss_start_owned(tls::Tlsconnection tx, tls::Tlsconnection rx, bool is_client, WsOpts opts, std::string leftover, std::string path, std::unordered_map<std::string, std::string> headers, std::optional<AlPid<WsConnReply>> owner) {
  const auto max_fb = opts.max_frame_bytes;
  const auto rd_tmo = opts.read_timeout_ms;
  const auto fd = wss_tls_fd(tx);
  const AlPid<WsWriterCmd> writer = al_spawn([=]() -> AlVal {
    if (!al_is_null(owner)) {
      (void)(al_monitor(owner));
    }
    return wss_writer_loop(tx, is_client, false, false, owner);
  }, nullptr);
  const AlPid<WsReaderCmd> reader = al_spawn([=]() -> AlVal {
    if (!al_is_null(owner)) {
      (void)(al_monitor(owner));
    }
    const AlPid<WsReaderCmd> rself = al_self();
    const AlPid<WssPumpCmd> pump = al_spawn([=]() -> AlVal {
      const auto xar_msg = al_recv(); // recv-match
      if (const auto* xar_v = al_get_if<WssPumpCredit>(xar_msg)) {
        const auto n = xar_v->n;
        return wss_pump_loop(rx, rself, writer, n);
      }
      return nullptr;
    }, nullptr);
    [[maybe_unused]] const auto _lp = sup::link(pump);
    [[maybe_unused]] const auto _sp = al_send(pump, WssPumpCredit{int64_t{0}});
    return wss_reader_loop(wss_rd_init(leftover), is_client, max_fb, writer, pump, owner);
  }, nullptr);
  return make_wsconn(fd, is_client, max_fb, rd_tmo, writer, reader, path, headers);
}

/// Consume the upgraded TLS state before starting either actor, never by copying the original handle.
// local
// effects: (!io !fs-ro !actors)
[[nodiscard]] std::optional<WsConn> wss_make_conn(tls::Tlsconnection conn, bool is_client, WsOpts opts, std::string leftover, std::string path, std::unordered_map<std::string, std::string> headers, std::optional<AlPid<WsConnReply>> owner) {
  const auto owned = tls::acr_tls_handoff_duplex(conn);
  if (al_is_null(owned)) {
    return std::nullopt;
  } else {
    return wss_start_owned(
      al_head(owned),
      al_tail(owned),
      is_client,
      opts,
      leftover,
      path,
      headers,
      owner
    );
  }
}

/// Send an HTTP rejection over TLS, then close with the state returned by that write (never an older
/// one, so close_notify cannot reuse the response's AEAD nonce); a nil write already closed the socket.
// local
// effects: !io
[[nodiscard]] bool wss_reject(tls::Tlsconnection conn, std::string wire) {
  const auto c1 = wss_tls_write_all(conn, wire);
  if (al_is_null(c1)) {
    return false;
  } else {
    return al_truthy(tls::acr_tls_close(c1));
  }
}

/// Perform HTTP/1.1 WebSocket Upgrade over an accepted TLS 1.3 connection. On any failure the TLS
/// connection is closed here with its latest state and nil returned; the caller must not close it again.
// local
// effects: (!io !fs-ro !actors)
[[nodiscard]] std::optional<WsConn> wss_upgrade_impl(tls::Tlsconnection tls_conn, WsOpts opts, std::optional<AlPid<WsConnReply>> owner) {
  const auto rd_tmo = opts.read_timeout_ms;
  const auto xar_m = wss_tls_read_http_hdr(
    tls_conn,
    "",
    int64_t{16384},
    wss_deadline(al_if((rd_tmo > int64_t{0}), [&]() { return rd_tmo; }, [&]() { return int64_t{15000}; })),
    int64_t{0},
    int64_t{32}
  );
  if (const auto* xar_v = al_get_if<WssTlsHdrErr>(xar_m)) {
    const auto c1 = xar_v->tconn;
    (void)(tls::acr_tls_close(c1));
    return std::nullopt;
  }
  if (const auto* xar_v = al_get_if<WssTlsHdrOk>(xar_m)) {
    const auto c1 = xar_v->tconn;
    const auto block = xar_v->block;
    const auto rest = xar_v->rest;
    return ws_with_req_head(
      block,
      path,
      hdrs,
      ws_upgrade_dispatch(
        path,
        hdrs,
        wss_reject(
          c1,
          "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"
        ),
        wss_reject(
          c1,
          al_cat("HTTP/1.1 426 Upgrade Required\r\nSec-WebSocket-Version: 13\r\n", "Content-Length: 0\r\nConnection: close\r\n\r\n")
        ),
        wss_reject(
          c1,
          "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"
        ),
        [&]() -> AlVal {
          const auto accept = acr_ws_accept_key(al_narrow<std::string>(al_get(hdrs, "sec-websocket-key")));
          const auto resp = ws_101_wire(accept);
          const auto c2 = wss_tls_write_all(c1, resp);
          if (al_is_null(c2)) {
            return nullptr;
          } else {
            return wss_make_conn((*c2), false, opts, rest, path, hdrs, owner);
          }
        }()
      )
    );
  }
  return std::nullopt;
}

/// Complete client-side HTTP/1.1 WebSocket Upgrade over an established TLS 1.3 connection, closing the
/// TLS connection with its latest state on any failure.
// local
// effects: (!io !fs-ro !actors)
[[nodiscard]] std::optional<WsConn> wss_client_upgrade(tls::Tlsconnection tls_conn, std::string host, int64_t port, std::string req_path, WsOpts opts) {
  const auto rd_tmo = opts.read_timeout_ms;
  const auto nonce16 = acr_ws_rand_bytes(int64_t{16});
  const auto ws_key = acr_ws_base64_encode(nonce16);
  const auto expected_accept = acr_ws_accept_key(ws_key);
  const auto req = ws_client_req_wire(req_path, host, port, ws_key);
  const auto c1 = wss_tls_write_all(tls_conn, req);
  if (al_is_null(c1)) {
    return std::nullopt;
  } else {
    const auto xar_m = wss_tls_read_http_hdr(
      (*c1),
      "",
      int64_t{16384},
      wss_deadline(al_if((rd_tmo > int64_t{0}), [&]() { return rd_tmo; }, [&]() { return int64_t{15000}; })),
      int64_t{0},
      int64_t{32}
    );
    if (const auto* xar_v = al_get_if<WssTlsHdrErr>(xar_m)) {
      const auto c2 = xar_v->tconn;
      (void)(tls::acr_tls_close(c2));
      return std::nullopt;
    }
    if (const auto* xar_v = al_get_if<WssTlsHdrOk>(xar_m)) {
      const auto c2 = xar_v->tconn;
      const auto block = xar_v->block;
      const auto rest = xar_v->rest;
      return ws_with_resp_head(
        block,
        hdrs,
        [&]() -> AlVal {
          if (al_truthy(ws_client_resp_ok_p(hdrs, expected_accept))) {
            return wss_make_conn(c2, true, opts, rest, req_path, hdrs, std::nullopt);
          } else {
            (void)(tls::acr_tls_close(c2));
            return nullptr;
          }
        }()
      );
    }
    return std::nullopt;
  }
}

/// Connect as a WSS client with Ed25519 public key pinning.
// effects: (!io !fs-ro !actors)
[[nodiscard]] std::optional<WsConn> acr_wss_connect_pinned(std::string host, int64_t port, std::string path, std::string expected_pub, WsOpts opts) {
  const auto req_path = al_if((al_len(path) > int64_t{0}), [&]() { return path; }, [&]() { return "/"; });
  const auto rd_tmo = opts.read_timeout_ms;
  if (!(al_truthy(wire::wire_atom_p(host)) && al_truthy(wire::wire_atom_p(req_path)))) {
    return std::nullopt;
  } else {
    const auto tls_conn = tls::acr_tls_connect_pinned(host, port, expected_pub, rd_tmo);
    if (al_is_null(tls_conn)) {
      return std::nullopt;
    } else {
      return wss_client_upgrade(tls_conn, host, port, req_path, opts);
    }
  }
}

/// Connect as a WSS client with CA-based certificate validation.
// effects: (!io !fs-ro !actors)
[[nodiscard]] std::optional<WsConn> acr_wss_connect_ca(std::string host, int64_t port, std::string sni, std::string path, std::string ca_pem_or_path, WsOpts opts) {
  const auto req_path = al_if((al_len(path) > int64_t{0}), [&]() { return path; }, [&]() { return "/"; });
  if (!(al_truthy(wire::wire_atom_p(host)) && al_truthy(wire::wire_atom_p(req_path)))) {
    return std::nullopt;
  } else {
    const auto tls_conn = tls::acr_tls_connect_ca(host, port, sni, ca_pem_or_path);
    if (al_is_null(tls_conn)) {
      return std::nullopt;
    } else {
      return wss_client_upgrade(tls_conn, host, port, req_path, opts);
    }
  }
}

/// Per-connection WSS green actor: runs the TLS handshake on the raw socket the reaper already tracks
/// (so a stalled client blocks only itself and is closed on stop), then upgrades and runs the handler.
// local
// effects: (!io !fs-ro !actors !e)
template <typename R = AlVal>
[[nodiscard]] AlSym wss_conn_actor(int64_t cfd, std::string cert_der, std::string priv_seed, std::type_identity_t<std::function<R(WsConn)>> handler, WsOpts opts, AlPid<WsReaperMsg> reaper) {
  const auto rd_tmo = opts.read_timeout_ms;
  const auto tls_conn = tls::acr_tls_accept_fd(
    cfd,
    cert_der,
    priv_seed,
    al_if((rd_tmo > int64_t{0}), [&]() { return rd_tmo; }, [&]() { return int64_t{15000}; })
  );
  if (al_is_null(tls_conn)) {
    (void)(al_send(reaper, WsReaperClosed{al_self()}));
    return al_sym("bad-handshake");
  } else {
    const auto ws_conn = wss_upgrade_impl(tls_conn, opts, al_self());
    if (al_is_null(ws_conn)) {
      (void)(al_send(reaper, WsReaperClosed{al_self()}));
      return al_sym("bad-upgrade");
    } else {
      (void)(al_send(reaper, WsReaperTrack{al_self(), ws_conn.writer, ws_conn.reader}));
      (void)(handler(ws_conn));
      (void)(acr_ws_close((*ws_conn), int64_t{1000}, ""));
      (void)(al_send(reaper, WsReaperClosed{al_self()}));
      return al_sym("ok");
    }
  }
}

/// WSS reaper: takes ownership of each accepted socket before its handshake, spawns its connection
/// actor, and closes sockets / kills helpers of crashed or (on stop) still-running connections.
// local
// effects: (!io !fs-ro !actors !e)
template <typename R = AlVal>
[[nodiscard]] AlSym wss_reaper_loop(std::string cert_der, std::string priv_seed, std::type_identity_t<std::function<R(WsConn)>> handler, WsOpts opts, AlPid<WsReaperMsg> reaper_self, std::unordered_map<AlPid<WsConnReply>, WsConnTrack> active) {
  const auto xar_msg = al_recv(); // recv-match
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto cpid = al_head(al_tail(xar_msg));
    const auto reason = al_head(al_tail(al_tail(xar_msg)));
    if (al_is_pid(cpid) && al_has(active, cpid)) {
      if (!(al_eq(reason, al_sym("normal")))) {
        (void)(ws_reaper_cleanup(al_narrow<WsConnTrack>(al_get(active, cpid))));
      }
      return wss_reaper_loop(cert_der, priv_seed, handler, opts, reaper_self, al_del(active, cpid));
    } else {
      return wss_reaper_loop(cert_der, priv_seed, handler, opts, reaper_self, active);
    }
  }
  if (const auto* xar_v = al_get_if<WsReaperAccept>(xar_msg)) {
    const auto cfd = xar_v->cfd;
    const auto cpid = al_spawn([=]() -> AlVal {
      return wss_conn_actor(cfd, cert_der, priv_seed, handler, opts, reaper_self);
    }, nullptr);
    (void)(al_monitor(cpid));
    return wss_reaper_loop(
      cert_der,
      priv_seed,
      handler,
      opts,
      reaper_self,
      al_put(active, cpid, make_wsconntrack(cfd, nullptr, nullptr))
    );
  }
  if (const auto* xar_v = al_get_if<WsReaperTrack>(xar_msg)) {
    const auto cpid = xar_v->cpid;
    const auto writer = xar_v->writer;
    const auto reader = xar_v->reader;
    if (al_has(active, cpid)) {
      const auto tr = al_get(active, cpid);
      return wss_reaper_loop(
        cert_der,
        priv_seed,
        handler,
        opts,
        reaper_self,
        al_put(active, cpid, make_wsconntrack(tr.cfd, writer, reader))
      );
    } else {
      return wss_reaper_loop(cert_der, priv_seed, handler, opts, reaper_self, active);
    }
  }
  if (const auto* xar_v = al_get_if<WsReaperClosed>(xar_msg)) {
    const auto cpid = xar_v->cpid;
    return wss_reaper_loop(
      cert_der,
      priv_seed,
      handler,
      opts,
      reaper_self,
      al_if(al_has(active, cpid), [&]() { return al_del(active, cpid); }, [&]() { return active; })
    );
  }
  if (const auto* xar_v = al_get_if<WsReaperStop>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    {
      const auto pending = ws_reaper_kill_all(
        active,
        al_map_keys(active),
        make_wspendingdowns(AlMap{}, AlMap{}, AlMap{})
      );
      (void)(ws_reaper_await_downs(pending, (al_sys_time_ns() + int64_t{2000000000})));
    }
    (void)(al_send(reply_to, WsReaperStopped{reaper_self}));
    return al_sym("stopped");
  }
  return wss_reaper_loop(cert_der, priv_seed, handler, opts, reaper_self, active);
}

/// Start a supervised green-actor WSS server on port (0 = ephemeral) with custom WsOpts. The accept loop
/// only accepts raw TCP (polling every accept-poll-ms); each TLS handshake runs in its own actor, bounded
/// by read-timeout-ms (15 s when <= 0). TLS record writes use acr_tls's fixed per-record write timeout.
// effects: (!io !fs-ro !actors !e)
template <typename R = AlVal>
[[nodiscard]] std::optional<WsServer> acr_wss_serve_opts(int64_t port, std::string cert_der, std::string priv_seed, std::type_identity_t<std::function<R(WsConn)>> handler, WsOpts opts) {
  return ws_serve_listener(
    port,
    opts,
    al_sym("wss-listener"),
    al_spawn([=]() -> AlVal {
      return wss_reaper_loop(cert_der, priv_seed, handler, opts, al_self(), {});
    }, nullptr)
  );
}

/// Start a supervised green-actor WSS server on port (0 = ephemeral) with default WsOpts.
// effects: (!io !fs-ro !actors !e)
template <typename R = AlVal>
[[nodiscard]] std::optional<WsServer> acr_wss_serve(int64_t port, std::string cert_der, std::string priv_seed, std::type_identity_t<std::function<R(WsConn)>> handler) {
  return acr_wss_serve_opts(port, cert_der, priv_seed, handler, acr_ws_default_opts());
}

}  // namespace acr_ws

