// [Alien pure view (cpp) | 151 fns, 18 structs | 91 effectful]
// effects: spawn=11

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

namespace acr_h2 {

struct H2TrReadRes;
struct H2TrWriteRes;
struct H2TrCloseRes;
using H2TransportReply = std::variant<H2TrReadRes, H2TrWriteRes, H2TrCloseRes>;
struct H2CliReq;
struct H2CliPing;
struct H2CliPingCancel;
struct H2CliReset;
struct H2CliCancel;
struct H2CliClose;
struct H2CliWriterEv;
struct H2CliCtlAck;
struct H2CliInFrame;
struct H2CliInErr;
struct H2CliInEof;
using H2ClientCmd = std::variant<H2CliReq, H2CliPing, H2CliPingCancel, H2CliReset, H2CliCancel, H2CliClose, H2CliWriterEv, H2CliCtlAck, H2CliInFrame, H2CliInErr, H2CliInEof>;

// export: h2transport, h2tcptransport, h2actortransport, h2transportcmd, h2trread, h2trwrite, h2trclose, h2transportreply, h2trreadres, h2trwriteres, h2trcloseres, h2frame, h2framedecoderes, h2frameok, h2frameneedmore, h2frameerr, hpackintres, hpackintok, hpackinterr, hpackctx, hpackdecoderes, hpackok, hpackerr, h2reqmap, h2respmap, h2result, h2ok, h2streamreset, h2goawayerr, h2err, h2client, h2streamhandle, h2server, make-h2frame, h2frame-ftype, h2frame-flags, h2frame-stream-id, h2frame-payload, h2streamhandle-stream-id, hpackctx-entries, hpackctx-size, hpackctx-max-size, acr-h2-preface, acr-h2-encode-frame, acr-h2-decode-frame, acr-h2-frame-settings, acr-h2-frame-settings-ack, acr-h2-frame-ping, acr-h2-frame-goaway, acr-h2-frame-rst-stream, acr-h2-frame-window-update, acr-h2-hpack-int-encode, acr-h2-hpack-int-decode, acr-h2-huffman-encode, acr-h2-huffman-decode, acr-h2-hpack-new, acr-h2-hpack-set-max-size, acr-h2-hpack-set-proto-max, acr-h2-hpack-encode, acr-h2-hpack-decode, acr-h2-tcp-transport, acr-h2-make-transport, acr-h2-response, acr-h2-req-method, acr-h2-req-path, acr-h2-req-scheme, acr-h2-req-authority, acr-h2-req-headers, acr-h2-req-body, acr-h2-req-trailers, acr-h2-default-max-body, acr-h2-max-header-list, acr-h2-max-conn-buffer, acr-h2-max-pending-ctl, acr-h2-max-ctl-frames, acr-h2-reader-window, acr-h2-resp-status, acr-h2-resp-headers, acr-h2-resp-body, acr-h2-serve-transport, acr-h2-serve-transport-opts, acr-h2-start, acr-h2-start-opts, acr-h2-serve, acr-h2-port, acr-h2-stop, acr-h2-connect-transport, acr-h2-connect-transport-opts, acr-h2-connect, acr-h2-connect-opts, acr-h2-request, acr-h2-request-timeout, acr-h2-request-async, acr-h2-request-async-within, acr-h2-await, acr-h2-reset-stream, acr-h2-cancel-stream, acr-h2-ping, acr-h2-close

// namespace net = acr_net  (import acr_net)
// namespace sup = acr_supervisor  (import acr_supervisor)
// namespace hp = acr_h2_hpack  (import acr_h2_hpack)
// using namespace acr_h2_conn  (import acr_h2_conn)

/// Commands accepted by a pluggable custom transport actor (e.g. TLS 1.3 ALPN h2).
struct H2TrRead {
  AlPid<AlBox<H2TransportReply>> reply_to;
  int64_t max_bytes;
  int64_t timeout_ms;
};

struct H2TrWrite {
  AlPid<AlBox<H2TransportReply>> reply_to;
  std::string data;
  int64_t timeout_ms;
};

struct H2TrClose {
  AlPid<AlBox<H2TransportReply>> reply_to;
};

using H2TransportCmd = std::variant<H2TrRead, H2TrWrite, H2TrClose>;

/// Replies from a pluggable custom transport actor.
struct H2TrReadRes {
  AlPid<H2TransportCmd> from;
  std::optional<std::string> data;
};

struct H2TrWriteRes {
  AlPid<H2TransportCmd> from;
  std::optional<int64_t> wrote;
};

struct H2TrCloseRes {
  AlPid<H2TransportCmd> from;
  bool ok;
};

/// Pluggable byte-stream transport (cleartext TCP h2c or full-duplex actor-backed TLS 1.3 ALPN h2).
struct H2TcpTransport {
  int64_t fd;
};

struct H2ActorTransport {
  AlPid<H2TransportCmd> reader;
  AlPid<H2TransportCmd> writer;
};

using H2Transport = std::variant<H2TcpTransport, H2ActorTransport>;

/// Decoded RFC 9113 HTTP/2 frame header and payload bytes (the record lives in lib/acr_h2_hpack.aln).
using H2Frame = hp::H2frame;

/// RFC 7541 HPACK dynamic table state with cached Huffman tables (the record lives in lib/acr_h2_hpack.aln).
using HpackCtx = hp::Hpackctx;

/// Result of decoding and validating one RFC 9113 frame from a byte buffer.
struct H2FrameOk {
  H2Frame frame;
  std::string rest;
};

struct H2FrameNeedMore {};

struct H2FrameErr {
  int64_t code;
  std::string detail;
};

using H2FrameDecodeRes = std::variant<H2FrameOk, H2FrameNeedMore, H2FrameErr>;

/// Result of decoding an HPACK prefix-coded integer (value and next byte offset).
struct HpackIntOk {
  int64_t val;
  int64_t next_pos;
};

struct HpackIntErr {
  std::string detail;
};

using HpackIntRes = std::variant<HpackIntOk, HpackIntErr>;

/// Result of decoding an HPACK header block.
struct HpackOk {
  std::vector<std::pair<std::string, std::string>> headers;
  HpackCtx ctx;
};

struct HpackErr {
  std::string detail;
};

using HpackDecodeRes = std::variant<HpackOk, HpackErr>;

/// HTTP/2 request record containing :method, :path, :scheme, :authority, :headers, :trailers, :body.
using H2ReqMap = AlMap /* record {:authority: std::string, :body: std::string, :headers: std::unordered_map<std::string, std::string>, :method: std::string, :path: std::string, :scheme: std::string, :trailers: std::unordered_map<std::string, std::string>} */;

/// HTTP/2 response record containing :status, :headers, :body.
using H2RespMap = AlMap /* record {:body: std::string, :headers: std::unordered_map<std::string, std::string>, :status: int64_t} */;

/// Outcome of an HTTP/2 client request; trailers are kept apart from the initial response headers.
struct H2Ok {
  int64_t status;
  std::unordered_map<std::string, std::string> headers;
  std::string body;
  int64_t stream_id;
  std::unordered_map<std::string, std::string> trailers;
};

struct H2StreamReset {
  int64_t stream_id;
  int64_t err_code;
};

struct H2GoAwayErr {
  int64_t last_stream_id;
  int64_t err_code;
  std::string debug;
};

struct H2Err {
  std::string detail;
};

using H2Result = std::variant<H2Ok, H2StreamReset, H2GoAwayErr, H2Err>;

/// Replies sent from the client coordinator actor to callers.
struct H2StreamStarted {
  AlPid<AlBox<H2ClientCmd>> from;
  int64_t sid;
};

struct H2StreamDone {
  AlPid<AlBox<H2ClientCmd>> from;
  int64_t sid;
  H2Result res;
};

struct H2PingStarted {
  AlPid<AlBox<H2ClientCmd>> from;
  int64_t token;
};

struct H2PingAns {
  AlPid<AlBox<H2ClientCmd>> from;
  int64_t token;
  std::optional<std::string> opaque;
};

struct H2ResetAns {
  AlPid<AlBox<H2ClientCmd>> from;
  bool ok;
};

struct H2CloseAns {
  AlPid<AlBox<H2ClientCmd>> from;
  bool ok;
};

using H2ClientReply = std::variant<H2StreamStarted, H2StreamDone, H2PingStarted, H2PingAns, H2ResetAns, H2CloseAns>;

/// Commands, writer events, and incoming frame events handled by the client coordinator actor.
struct H2CliReq {
  AlPid<H2ClientReply> reply_to;
  std::string method;
  std::string path;
  std::unordered_map<std::string, std::string> headers;
  std::string body;
};

struct H2CliPing {
  AlPid<H2ClientReply> reply_to;
  std::string opaque8;
};

struct H2CliPingCancel {
  int64_t token;
};

struct H2CliReset {
  AlPid<H2ClientReply> reply_to;
  int64_t sid;
  int64_t err_code;
};

struct H2CliCancel {
  int64_t sid;
};

struct H2CliClose {
  AlPid<H2ClientReply> reply_to;
};

struct H2CliWriterEv {
  int64_t sid;
  int64_t kind;
};

struct H2CliCtlAck {};

struct H2CliInFrame {
  H2Frame frame;
};

struct H2CliInErr {
  int64_t code;
  std::string detail;
};

struct H2CliInEof {};

/// Per-stream client receive assembly state (clen is -1 when no content-length was received).
struct H2CliStream {
  AlPid<H2ClientReply> reply_to;
  std::string method;
  int64_t status;
  std::unordered_map<std::string, std::string> headers;
  std::vector<std::string> body_chunks;
  int64_t recv_bytes;
  int64_t clen;
  int64_t recv_win;
  int64_t recv_consumed;
  bool headers_done;
  int64_t interim;
};

[[nodiscard]] inline H2CliStream make_h2clistream(AlPid<H2ClientReply> reply_to, std::string method, int64_t status, std::unordered_map<std::string, std::string> headers, std::vector<std::string> body_chunks, int64_t recv_bytes, int64_t clen, int64_t recv_win, int64_t recv_consumed, bool headers_done, int64_t interim) {
  return H2CliStream{std::move(reply_to), std::move(method), std::move(status), std::move(headers), std::move(body_chunks), std::move(recv_bytes), std::move(clen), std::move(recv_win), std::move(recv_consumed), std::move(headers_done), std::move(interim)};
}

/// A client request with an assigned stream ID waiting for a peer MAX_CONCURRENT_STREAMS slot.
struct H2CliQueued {
  int64_t sid;
  AlPid<H2ClientReply> reply_to;
  std::string method;
  std::string path;
  std::unordered_map<std::string, std::string> headers;
  std::string body;
};

[[nodiscard]] inline H2CliQueued make_h2cliqueued(int64_t sid, AlPid<H2ClientReply> reply_to, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body) {
  return H2CliQueued{std::move(sid), std::move(reply_to), std::move(method), std::move(path), std::move(headers), std::move(body)};
}

/// Outstanding client PING keyed by opaque payload; a nil reply-to marks a timed-out (stale) waiter.
struct H2PingWait {
  int64_t token;
  std::optional<AlPid<H2ClientReply>> reply_to;
};

[[nodiscard]] inline H2PingWait make_h2pingwait(int64_t token, std::optional<AlPid<H2ClientReply>> reply_to) {
  return H2PingWait{std::move(token), std::move(reply_to)};
}

/// Complete client coordinator state threaded through its actor loop; ctl-pending counts control
/// replies handed to the writer but not yet flushed, ctl-recv counts PING/SETTINGS frames received,
/// and rd-consumed counts frames awaiting a reader credit refill.
struct H2CliState {
  AlPid<H2writercmd> writer;
  AlPid<H2readermsg> reader;
  std::string authority;
  std::string scheme;
  int64_t next_sid;
  int64_t last_sent;
  HpackCtx hpack;
  std::unordered_map<int64_t, H2CliStream> streams;
  std::vector<H2CliQueued> queue;
  std::unordered_map<std::string, H2PingWait> pings;
  int64_t ping_seq;
  int64_t cont_sid;
  std::vector<std::string> cont_chunks;
  bool cont_es;
  int64_t conn_win;
  int64_t conn_consumed;
  int64_t peer_init_win;
  int64_t peer_max_frame;
  int64_t peer_hdr_tbl;
  int64_t peer_max_streams;
  bool got_settings;
  bool goaway_recvd;
  int64_t max_body;
  int64_t ctl_pending;
  int64_t ctl_recv;
  int64_t rd_consumed;
};

[[nodiscard]] inline H2CliState make_h2clistate(AlPid<H2writercmd> writer, AlPid<H2readermsg> reader, std::string authority, std::string scheme, int64_t next_sid, int64_t last_sent, HpackCtx hpack, std::unordered_map<int64_t, H2CliStream> streams, std::vector<H2CliQueued> queue, std::unordered_map<std::string, H2PingWait> pings, int64_t ping_seq, int64_t cont_sid, std::vector<std::string> cont_chunks, bool cont_es, int64_t conn_win, int64_t conn_consumed, int64_t peer_init_win, int64_t peer_max_frame, int64_t peer_hdr_tbl, int64_t peer_max_streams, bool got_settings, bool goaway_recvd, int64_t max_body, int64_t ctl_pending, int64_t ctl_recv, int64_t rd_consumed) {
  return H2CliState{std::move(writer), std::move(reader), std::move(authority), std::move(scheme), std::move(next_sid), std::move(last_sent), std::move(hpack), std::move(streams), std::move(queue), std::move(pings), std::move(ping_seq), std::move(cont_sid), std::move(cont_chunks), std::move(cont_es), std::move(conn_win), std::move(conn_consumed), std::move(peer_init_win), std::move(peer_max_frame), std::move(peer_hdr_tbl), std::move(peer_max_streams), std::move(got_settings), std::move(goaway_recvd), std::move(max_body), std::move(ctl_pending), std::move(ctl_recv), std::move(rd_consumed)};
}

/// Handle to a multiplexed HTTP/2 client connection.
struct H2Client {
  AlPid<H2ClientCmd> coord;
  std::string authority;
  std::string scheme;
};

[[nodiscard]] inline H2Client make_h2client(AlPid<H2ClientCmd> coord, std::string authority, std::string scheme) {
  return H2Client{std::move(coord), std::move(authority), std::move(scheme)};
}

/// Handle to an in-flight asynchronous HTTP/2 client stream.
struct H2StreamHandle {
  int64_t stream_id;
  AlPid<H2ClientCmd> coord;
};

[[nodiscard]] inline H2StreamHandle make_h2streamhandle(int64_t stream_id, AlPid<H2ClientCmd> coord) {
  return H2StreamHandle{std::move(stream_id), std::move(coord)};
}

/// Running multiplexed HTTP/2 server handle.
struct H2Server {
  int64_t lfd;
  int64_t port;
  AlPid<H2srvmgrmsg> mgr;
};

[[nodiscard]] inline H2Server make_h2server(int64_t lfd, int64_t port, AlPid<H2srvmgrmsg> mgr) {
  return H2Server{std::move(lfd), std::move(port), std::move(mgr)};
}

/// Writer actor state: open-stream send windows (swins doubles as the set of streams the writer
/// may still send on), pending DATA, and the coordinator to notify when a stream ends or resets.
struct H2WState {
  H2Transport tr;
  HpackCtx hpack;
  int64_t conn_win;
  int64_t peer_init_win;
  int64_t max_frame;
  std::unordered_map<int64_t, int64_t> swins;
  std::vector<H2pendingdata> pending;
  bool closed;
  std::optional<AlPid<H2srvcoordmsg>> srv_owner;
  std::optional<AlPid<H2ClientCmd>> cli_owner;
  H2outbuf out;
  std::optional<H2resphpcache> rcache;
};

[[nodiscard]] inline H2WState make_h2wstate(H2Transport tr, HpackCtx hpack, int64_t conn_win, int64_t peer_init_win, int64_t max_frame, std::unordered_map<int64_t, int64_t> swins, std::vector<H2pendingdata> pending, bool closed, std::optional<AlPid<H2srvcoordmsg>> srv_owner, std::optional<AlPid<H2ClientCmd>> cli_owner, H2outbuf out, std::optional<H2resphpcache> rcache) {
  return H2WState{std::move(tr), std::move(hpack), std::move(conn_win), std::move(peer_init_win), std::move(max_frame), std::move(swins), std::move(pending), std::move(closed), std::move(srv_owner), std::move(cli_owner), std::move(out), std::move(rcache)};
}

/// Result of one round-robin pass draining pending outbound DATA frames.
struct DrainPassRes {
  H2WState ws;
  bool progressed;
};

[[nodiscard]] inline DrainPassRes make_drainpassres(H2WState ws, bool progressed) {
  return DrainPassRes{std::move(ws), std::move(progressed)};
}

struct H2CliStream;
struct H2CliQueued;
struct H2PingWait;
struct H2CliState;
struct H2Client;
struct H2StreamHandle;
struct H2Server;
struct H2WState;
struct DrainPassRes;
[[nodiscard]] H2WState writer_write(H2WState ws, std::string wire);
[[nodiscard]] H2StreamHandle acr_h2_request_async_within(H2Client client, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body, int64_t admit_ms);

/// Build a decoded frame record from its type, flags, stream ID and payload.
[[nodiscard]] H2Frame make_h2frame(int64_t ftype, int64_t flags, int64_t stream_id, std::string payload) {
  return hp::make_h2frame(ftype, flags, stream_id, payload);
}

/// Frame type byte of a decoded frame.
[[nodiscard]] int64_t h2frame_ftype(H2Frame f) {
  return hp::h2frame_ftype(f);
}

/// Flags byte of a decoded frame.
[[nodiscard]] int64_t h2frame_flags(H2Frame f) {
  return hp::h2frame_flags(f);
}

/// 31-bit stream identifier of a decoded frame.
[[nodiscard]] int64_t h2frame_stream_id(H2Frame f) {
  return hp::h2frame_stream_id(f);
}

/// Payload bytes of a decoded frame.
[[nodiscard]] std::string h2frame_payload(H2Frame f) {
  return hp::h2frame_payload(f);
}

/// Dynamic table entries of an HPACK context, newest first.
[[nodiscard]] std::vector<std::pair<std::string, std::string>> hpackctx_entries(HpackCtx c) {
  return hp::hpackctx_entries(c);
}

/// Current RFC 7541 size of the dynamic table in bytes.
[[nodiscard]] int64_t hpackctx_size(HpackCtx c) {
  return hp::hpackctx_size(c);
}

/// Active maximum dynamic table size in bytes.
[[nodiscard]] int64_t hpackctx_max_size(HpackCtx c) {
  return hp::hpackctx_max_size(c);
}

/// Return the 24-byte RFC 9113 client connection preface.
[[nodiscard]] std::string acr_h2_preface() {
  return hp::acr_h2_preface();
}

/// Encode one RFC 9113 frame with 9-byte header (24-bit len, 8-bit type, 8-bit flags, 31-bit stream ID).
[[nodiscard]] std::string acr_h2_encode_frame(int64_t ftype, int64_t flags, int64_t stream_id, std::string payload) {
  return hp::acr_h2_encode_frame(ftype, flags, stream_id, payload);
}

/// Decode and validate one RFC 9113 frame from buf, enforcing max-frame-size.
[[nodiscard]] H2FrameDecodeRes acr_h2_decode_frame(std::string buf, int64_t max_frame_size) {
  const auto blen = al_len(buf);
  if (blen < int64_t{9}) {
    return H2FrameNeedMore{};
  } else {
    const auto plen = hp::read_u24_be(buf, int64_t{0});
    const auto ftype = al_at_c<3>(buf);
    const auto flags = al_at_c<4>(buf);
    const auto sid = hp::read_u31_be(buf, int64_t{5});
    if (plen > max_frame_size) {
      return H2FrameErr{int64_t{6}, "frame length exceeds SETTINGS_MAX_FRAME_SIZE"};
    } else if (blen < al_fx_add(int64_t{9}, plen)) {
      return H2FrameNeedMore{};
    } else {
      const auto payload = al_sub(buf, int64_t{9}, al_fx_add(int64_t{9}, plen));
      const auto rest = al_if((blen == al_fx_add(int64_t{9}, plen)), [&]() { return ""; }, [&]() { return al_sub(buf, al_fx_add(int64_t{9}, plen), blen); });
      const auto frame = make_h2frame(ftype, flags, sid, payload);
      [[maybe_unused]] const auto _x_xar_t18_tmp933 = hp::validate_h2_frame(frame);
      if (al_is_null(_x_xar_t18_tmp933)) {
        return H2FrameOk{frame, rest};
      } else {
        const auto verr = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
        return H2FrameErr{al_head(verr), al_tail(verr)};
      }
    }
  }
}

/// Build a SETTINGS frame from a list of (setting-id . value) pairs.
[[nodiscard]] std::string acr_h2_frame_settings(std::vector<std::pair<int64_t, int64_t>> pairs) {
  return hp::acr_h2_frame_settings(pairs);
}

/// Build an empty SETTINGS ACK frame.
[[nodiscard]] std::string acr_h2_frame_settings_ack() {
  return hp::acr_h2_frame_settings_ack();
}

/// Build a PING (ack=nil) or PING ACK (ack=t) frame with an 8-byte opaque payload.
[[nodiscard]] std::string acr_h2_frame_ping(std::string opaque8, bool ack) {
  return hp::acr_h2_frame_ping(opaque8, ack);
}

/// Build a GOAWAY frame carrying last-stream-id, error-code, and optional debug bytes.
[[nodiscard]] std::string acr_h2_frame_goaway(int64_t last_sid, int64_t err_code, std::string debug) {
  return hp::acr_h2_frame_goaway(last_sid, err_code, debug);
}

/// Build a RST_STREAM frame for stream-id with a 32-bit error code.
[[nodiscard]] std::string acr_h2_frame_rst_stream(int64_t sid, int64_t err_code) {
  return hp::acr_h2_frame_rst_stream(sid, err_code);
}

/// Build a WINDOW_UPDATE frame for stream-id (0 for connection) with a 31-bit increment.
[[nodiscard]] std::string acr_h2_frame_window_update(int64_t sid, int64_t inc) {
  return hp::acr_h2_frame_window_update(sid, inc);
}

/// Encode non-negative integer val using RFC 7541 N-bit prefix coding ORed with prefix-bits.
[[nodiscard]] std::string acr_h2_hpack_int_encode(int64_t val, int64_t prefix_bits, int64_t n) {
  return hp::acr_h2_hpack_int_encode(val, prefix_bits, n);
}

/// Encode s using RFC 7541 Appendix B Huffman coding.
[[nodiscard]] std::string acr_h2_huffman_encode(std::string s) {
  return hp::acr_h2_huffman_encode(s);
}

/// Decode an RFC 7541 Appendix B Huffman-encoded byte string, returning nil on invalid code or padding.
[[nodiscard]] std::optional<std::string> acr_h2_huffman_decode(std::string s) {
  return hp::acr_h2_huffman_decode(s);
}

/// Construct a fresh HPACK context with the given initial and protocol max dynamic table size.
[[nodiscard]] HpackCtx acr_h2_hpack_new(int64_t max_table_size) {
  return hp::acr_h2_hpack_new(max_table_size);
}

/// Update the HPACK context's active max dynamic table size, evicting entries as needed.
[[nodiscard]] HpackCtx acr_h2_hpack_set_max_size(HpackCtx ctx, int64_t new_max) {
  return hp::acr_h2_hpack_set_max_size(ctx, new_max);
}

/// Apply a peer SETTINGS_HEADER_TABLE_SIZE to an encoder context; a shrink evicts entries and
/// queues the RFC 7541 Section 4.2 dynamic table size update for the next header block.
[[nodiscard]] HpackCtx acr_h2_hpack_set_proto_max(HpackCtx ctx, int64_t proto_max) {
  return hp::acr_h2_hpack_set_proto_max(ctx, proto_max);
}

/// Encode a list of (name . value) header pairs into an HPACK header block, returning (cons wire ctx).
[[nodiscard]] std::pair<std::string, HpackCtx> acr_h2_hpack_encode(HpackCtx ctx, std::vector<std::pair<std::string, std::string>> headers, bool use_huffman) {
  return hp::acr_h2_hpack_encode(ctx, headers, use_huffman);
}

/// Decoded header list bound (RFC 7541 Section 4.1 sizes: name + value + 32 per field). Indexed
/// references to one large dynamic entry would otherwise expand a 256 KiB block into gigabytes of
/// repeated fields (an HPACK bomb), so decoding fails closed past this many bytes.
[[nodiscard]] int64_t acr_h2_max_header_list() {
  return hp::acr_h2_max_header_list();
}

/// Decode an RFC 7541 N-bit prefix-coded integer from s starting at pos.
[[nodiscard]] HpackIntRes acr_h2_hpack_int_decode(std::string s, int64_t pos, int64_t n) {
  (void)(hp::hpack_int_decode(s, pos, n));
  if (false) {
    return HpackIntOk{v, p};
  }
  if (false) {
    return HpackIntErr{d};
  }
  return {};
}

/// Decode an RFC 7541 HPACK header block, returning HpackOk(headers, updated-ctx) or HpackErr.
[[nodiscard]] HpackDecodeRes acr_h2_hpack_decode(HpackCtx ctx, std::string block) {
  (void)(hp::hpack_decode_block(ctx, block));
  if (false) {
    return HpackOk{hs, c};
  }
  if (false) {
    return HpackErr{d};
  }
  return {};
}

/// Wrap a lib/acr_net.aln TCP socket descriptor in a pluggable H2Transport.
[[nodiscard]] H2Transport acr_h2_tcp_transport(int64_t fd) {
  return H2TcpTransport{fd};
}

/// Actor loop backing a closure-based pluggable H2Transport; only the owns-close actor invokes cfn
/// so the underlying descriptor is closed exactly once.
/// The !e parameter publishes the closures' capabilities, so each call is statically effect-checked.
// local
// effects: (!io !actors !e)
[[nodiscard]] AlSym h2_closure_tr_loop(std::function<std::optional<std::string>(int64_t, int64_t)> rfn, std::function<std::optional<int64_t>(std::string, int64_t)> wfn, std::function<bool()> cfn, bool owns_close) {
  const auto tself = al_self();
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<H2TrRead>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto max_bytes = xar_v->max_bytes;
    const auto timeout_ms = xar_v->timeout_ms;
    (void)(al_send(reply_to, H2TrReadRes{tself, rfn(max_bytes, timeout_ms)}));
    return h2_closure_tr_loop(rfn, wfn, cfn, owns_close);
  }
  if (const auto* xar_v = al_get_if<H2TrWrite>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto data = xar_v->data;
    const auto timeout_ms = xar_v->timeout_ms;
    (void)(al_send(reply_to, H2TrWriteRes{tself, wfn(data, timeout_ms)}));
    return h2_closure_tr_loop(rfn, wfn, cfn, owns_close);
  }
  if (const auto* xar_v = al_get_if<H2TrClose>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    (void)(al_send(reply_to, H2TrCloseRes{tself, al_if(owns_close, [&]() { return cfn(); }, [&]() { return true; })}));
    return al_sym("closed");
  }
  return {};
}

/// Construct a full-duplex pluggable H2Transport from read, write, and close closures (e.g. TLS 1.3 ALPN h2).
// effects: (!io !actors !e)
[[nodiscard]] H2Transport acr_h2_make_transport(std::function<std::optional<std::string>(int64_t, int64_t)> rfn, std::function<std::optional<int64_t>(std::string, int64_t)> wfn, std::function<bool()> cfn) {
  const auto r_actor = al_spawn([=]() -> AlVal {
    return h2_closure_tr_loop(rfn, wfn, cfn, false);
  }, nullptr);
  const auto w_actor = al_spawn([=]() -> AlVal {
    return h2_closure_tr_loop(rfn, wfn, cfn, true);
  }, nullptr);
  return H2ActorTransport{r_actor, w_actor};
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

/// Clamp a millisecond timeout to [0, 86400000] so adding 5000 ms never overflows 61-bit fixnums.
// local
[[nodiscard]] int64_t h2_clamp_tmo(int64_t ms) {
  if (ms <= int64_t{0}) {
    return int64_t{0};
  } else if (ms > int64_t{86400000}) {
    return int64_t{86400000};
  } else {
    return ms;
  }
}

/// Wait up to rem-ms for H2TrWriteRes from writer, fast-failing if writer exits (zero leaked monitors).
// local
// effects: !actors
[[nodiscard]] std::optional<int64_t> tr_await_write(AlPid<H2TransportCmd> writer, int64_t slice, int64_t rem) {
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
      if (const auto* xar_v = al_get_if<H2TrWriteRes>(xar_m)) {
        const auto from = xar_v->from;
        const auto wrote = xar_v->wrote;
        if (al_equal(from, writer)) {
          return al_cons(true, wrote);
        }
      }
      return nullptr;
    }
  }();
  if (al_truthy(al_head(got))) {
    return al_tail(got);
  } else if (al_fx_sub(rem, w) <= int64_t{0}) {
    return std::nullopt;
  } else if (_x_acr_rt_pid_alive(writer)) {
    return tr_await_write(
      writer,
      al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{500}; }),
      al_fx_sub(rem, w)
    );
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return std::nullopt;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<H2TrWriteRes>(xar_m)) {
        const auto from = xar_v->from;
        const auto wrote = xar_v->wrote;
        if (al_equal(from, writer)) {
          return wrote;
        }
      }
      return std::nullopt;
    }
  }
}

/// Perform one read on H2Transport tr; a negative timeout-ms waits indefinitely (idle connections).
// local
// effects: (!io !actors)
[[nodiscard]] std::optional<std::string> transport_read(H2Transport tr, int64_t max_bytes, int64_t timeout_ms) {
  const auto xar_m = tr;
  if (const auto* xar_v = std::get_if<H2TcpTransport>(&xar_m)) {
    const auto fd = xar_v->fd;
    return net::acr_tcp_read_opt(fd, max_bytes, timeout_ms);
  }
  if (const auto* xar_v = std::get_if<H2ActorTransport>(&xar_m)) {
    const auto reader = xar_v->reader;
    [[maybe_unused]] const auto _writer = xar_v->writer;
    if (!_x_acr_rt_pid_alive(reader)) {
      return std::nullopt;
    } else {
      (void)(al_send(reader, H2TrRead{al_self(), max_bytes, timeout_ms}));
      if (timeout_ms < int64_t{0}) {
        const auto xar_msg = al_recv(); // recv-match
        if (const auto* xar_v_2 = al_get_if<H2TrReadRes>(xar_msg)) {
          const auto from = xar_v_2->from;
          const auto data = xar_v_2->data;
          if (al_equal(from, reader)) {
            return data;
          }
        }
        if (al_is_pair(xar_msg) &&
          al_eq(al_head(xar_msg), al_sym("down")) &&
          (al_is_pair(al_tail(xar_msg)) &&
            (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
          const auto p = al_head(al_tail(xar_msg));
          if (al_equal(p, reader)) {
            return std::nullopt;
          }
        }
        return std::nullopt;
      } else {
        const auto xar_msg = al_recv_timeout(al_fx_add(h2_clamp_tmo(timeout_ms), int64_t{5000})); // recv-match
        if (al_is_null(xar_msg)) {
          return std::nullopt;
        } else {
          const auto xar_m_2 = al_at_c<1>(xar_msg);
          if (const auto* xar_v_2 = al_get_if<H2TrReadRes>(xar_m_2)) {
            const auto from = xar_v_2->from;
            const auto data = xar_v_2->data;
            if (al_equal(from, reader)) {
              return data;
            }
          }
          if (al_is_pair(xar_m_2) &&
            al_eq(al_head(xar_m_2), al_sym("down")) &&
            (al_is_pair(al_tail(xar_m_2)) &&
              (al_is_pair(al_tail(al_tail(xar_m_2))) && al_is_null(al_tail(al_tail(al_tail(xar_m_2))))))) {
            const auto p = al_head(al_tail(xar_m_2));
            if (al_equal(p, reader)) {
              return std::nullopt;
            }
          }
          return std::nullopt;
        }
      }
    }
  }
  return std::nullopt;
}

/// Monitor an actor-backed transport's read actor so close wakes an indefinitely blocked frame reader.
// local
// effects: !actors
[[nodiscard]] bool transport_watch(H2Transport tr) {
  const auto xar_m = tr;
  if (const auto* xar_v = std::get_if<H2ActorTransport>(&xar_m)) {
    const auto reader = xar_v->reader;
    [[maybe_unused]] const auto _writer = xar_v->writer;
    (void)(al_monitor(reader));
    return true;
  }
  return false;
}

/// Perform one write on H2Transport tr, fast-failing if an actor-backed writer already exited.
// local
// effects: (!io !actors)
[[nodiscard]] std::optional<int64_t> transport_write(H2Transport tr, std::string data, int64_t timeout_ms) {
  const auto xar_m = tr;
  if (const auto* xar_v = std::get_if<H2TcpTransport>(&xar_m)) {
    const auto fd = xar_v->fd;
    return net::acr_tcp_write_opt(fd, data, timeout_ms);
  }
  if (const auto* xar_v = std::get_if<H2ActorTransport>(&xar_m)) {
    [[maybe_unused]] const auto _reader = xar_v->reader;
    const auto writer = xar_v->writer;
    if (!_x_acr_rt_pid_alive(writer)) {
      return std::nullopt;
    } else {
      (void)(al_send(writer, H2TrWrite{al_self(), data, timeout_ms}));
      return tr_await_write(writer, int64_t{25}, al_fx_add(h2_clamp_tmo(timeout_ms), int64_t{5000}));
    }
  }
  return std::nullopt;
}

/// Close H2Transport tr within tmo-ms, monitoring actor writer so an already-exited writer never stalls.
// local
// effects: (!io !actors)
[[nodiscard]] bool transport_close(H2Transport tr, int64_t tmo_ms) {
  const auto xar_m = tr;
  if (const auto* xar_v = std::get_if<H2TcpTransport>(&xar_m)) {
    const auto fd = xar_v->fd;
    return al_truthy(net::acr_tcp_close(fd));
  }
  if (const auto* xar_v = std::get_if<H2ActorTransport>(&xar_m)) {
    const auto reader = xar_v->reader;
    const auto writer = xar_v->writer;
    const auto me = al_self();
    const auto wait = ((tmo_ms > int64_t{0}) ? tmo_ms : int64_t{0});
    (void)(al_monitor(writer));
    (void)(al_send(writer, H2TrClose{me}));
    const auto ok = [&]() -> AlVal {
      const auto xar_msg = al_recv_timeout(wait); // recv-match
      if (al_is_null(xar_msg)) {
        return nullptr;
      } else {
        const auto xar_m_2 = al_at_c<1>(xar_msg);
        if (const auto* xar_v_2 = al_get_if<H2TrCloseRes>(xar_m_2)) {
          const auto from = xar_v_2->from;
          const auto res = xar_v_2->ok;
          if (al_equal(from, writer)) {
            return res;
          }
        }
        if (al_is_pair(xar_m_2) &&
          al_eq(al_head(xar_m_2), al_sym("down")) &&
          (al_is_pair(al_tail(xar_m_2)) &&
            (al_is_pair(al_tail(al_tail(xar_m_2))) && al_is_null(al_tail(al_tail(al_tail(xar_m_2))))))) {
          const auto p = al_head(al_tail(xar_m_2));
          if (al_equal(p, writer)) {
            return nullptr;
          }
        }
        return nullptr;
      }
    }();
    (void)(al_send(reader, H2TrClose{me}));
    return al_truthy(ok);
  }
  return false;
}

/// Write all bytes of data to tr, returning t on full write or nil on error/EOF.
// local
// effects: (!io !actors)
[[nodiscard]] bool transport_write_all(H2Transport tr, std::string data, int64_t timeout_ms) {
  const auto n = al_len(data);
  if (n == int64_t{0}) {
    return true;
  } else {
    [[maybe_unused]] const auto _x_xar_t18_tmp933 = transport_write(tr, data, timeout_ms);
    if (al_is_null(_x_xar_t18_tmp933)) {
      return false;
    } else {
      const auto wrote = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
      if (wrote <= int64_t{0}) {
        return false;
      } else if (wrote >= n) {
        return true;
      } else {
        return transport_write_all(tr, al_sub(data, wrote, n), timeout_ms);
      }
    }
  }
}

/// Gather short transport reads without recopying the accumulated prefix or unread tail on every read.
// local
// effects: (!io !actors)
[[nodiscard]] H2exactres transport_read_more(H2Transport tr, int64_t rem, int64_t timeout_ms, std::vector<std::string> chunks) {
  [[maybe_unused]] const auto _x_xar_t18_tmp933 = transport_read(tr, hp::fx_max(int64_t{4096}, rem), timeout_ms);
  if (al_is_null(_x_xar_t18_tmp933)) {
    return h2exacteof();
  } else {
    const auto chunk = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
    const auto n = al_len(chunk);
    if (n == int64_t{0}) {
      return h2exacteof();
    } else if (n < rem) {
      return transport_read_more(tr, al_fx_sub(rem, n), timeout_ms, al_cons(chunk, chunks));
    } else {
      const auto last = al_if((n == rem), [&]() { return chunk; }, [&]() { return al_sub(chunk, int64_t{0}, rem); });
      return h2exactok(
        al_if(al_list_empty(chunks), [&]() { return last; }, [&]() { return al_bytes_concat(al_reverse(al_cons(last, chunks))); }),
        al_if((n == rem), [&]() { return ""; }, [&]() { return chunk; }),
        ((n == rem) ? int64_t{0} : rem)
      );
    }
  }
}

/// Read exactly need bytes from buf[off..) then tr, advancing off in place with zero O(N^2) tail copying.
// local
// effects: (!io !actors)
[[nodiscard]] H2exactres transport_read_exact(H2Transport tr, std::string buf, int64_t off, int64_t need, int64_t timeout_ms) {
  const auto blen = al_len(buf);
  const auto avail = al_fx_sub(blen, off);
  if (need == int64_t{0}) {
    return h2exactok("", buf, off);
  } else if (avail == need) {
    return h2exactok(
      al_if((off == int64_t{0}), [&]() { return buf; }, [&]() { return al_sub(buf, off, blen); }),
      "",
      int64_t{0}
    );
  } else if (avail > need) {
    return h2exactok(al_sub(buf, off, al_fx_add(off, need)), buf, al_fx_add(off, need));
  } else {
    return transport_read_more(
      tr,
      al_fx_sub(need, avail),
      timeout_ms,
      al_if((avail == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(al_if((off == int64_t{0}), [&]() { return buf; }, [&]() { return al_sub(buf, off, blen); })); })
    );
  }
}

/// Build a typed HTTP/2 response record with :status, :headers, and :body.
[[nodiscard]] H2RespMap acr_h2_response(int64_t status, std::unordered_map<std::string, std::string> headers, std::string body) {
  return AlMap{
    {al_sym(":status"), status},
    {al_sym(":headers"), headers},
    {al_sym(":body"), body},
  };
}

/// Return the :method string from an HTTP/2 request record.
[[nodiscard]] std::string acr_h2_req_method(H2ReqMap req) {
  [[maybe_unused]] const auto _x_xar_t18_tmp933 = req;
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp933)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp933, al_sym(":method")))) {
    const auto m = al_narrow<std::string>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp933, al_sym(":method"))));
    return m;
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Return the :path string from an HTTP/2 request record.
[[nodiscard]] std::string acr_h2_req_path(H2ReqMap req) {
  [[maybe_unused]] const auto _x_xar_t18_tmp933 = req;
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp933)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp933, al_sym(":path")))) {
    const auto p = al_narrow<std::string>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp933, al_sym(":path"))));
    return p;
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Return the :scheme string from an HTTP/2 request record.
[[nodiscard]] std::string acr_h2_req_scheme(H2ReqMap req) {
  [[maybe_unused]] const auto _x_xar_t18_tmp933 = req;
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp933)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp933, al_sym(":scheme")))) {
    const auto s = al_narrow<std::string>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp933, al_sym(":scheme"))));
    return s;
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Return the :authority string from an HTTP/2 request record.
[[nodiscard]] std::string acr_h2_req_authority(H2ReqMap req) {
  [[maybe_unused]] const auto _x_xar_t18_tmp933 = req;
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp933)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp933, al_sym(":authority")))) {
    const auto a = al_narrow<std::string>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp933, al_sym(":authority"))));
    return a;
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Return the :headers map from an HTTP/2 request record.
[[nodiscard]] std::unordered_map<std::string, std::string> acr_h2_req_headers(H2ReqMap req) {
  [[maybe_unused]] const auto _x_xar_t18_tmp933 = req;
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp933)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp933, al_sym(":headers")))) {
    const auto h = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp933, al_sym(":headers")));
    return h;
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Return the :body string from an HTTP/2 request record.
[[nodiscard]] std::string acr_h2_req_body(H2ReqMap req) {
  [[maybe_unused]] const auto _x_xar_t18_tmp933 = req;
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp933)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp933, al_sym(":body")))) {
    const auto b = al_narrow<std::string>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp933, al_sym(":body"))));
    return b;
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Return the :status code from an HTTP/2 response record.
[[nodiscard]] int64_t acr_h2_resp_status(H2RespMap resp) {
  [[maybe_unused]] const auto _x_xar_t18_tmp933 = resp;
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp933)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp933, al_sym(":status")))) {
    const auto s = al_narrow<int64_t>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp933, al_sym(":status"))));
    return s;
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Return the :headers map from an HTTP/2 response record.
[[nodiscard]] std::unordered_map<std::string, std::string> acr_h2_resp_headers(H2RespMap resp) {
  [[maybe_unused]] const auto _x_xar_t18_tmp933 = resp;
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp933)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp933, al_sym(":headers")))) {
    const auto h = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp933, al_sym(":headers")));
    return h;
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Return the :body string from an HTTP/2 response record.
[[nodiscard]] std::string acr_h2_resp_body(H2RespMap resp) {
  [[maybe_unused]] const auto _x_xar_t18_tmp933 = resp;
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp933)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp933, al_sym(":body")))) {
    const auto b = al_narrow<std::string>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp933, al_sym(":body"))));
    return b;
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Return the request trailer fields (kept apart from :headers so trailers never override them).
[[nodiscard]] std::unordered_map<std::string, std::string> acr_h2_req_trailers(H2ReqMap req) {
  [[maybe_unused]] const auto _x_xar_t18_tmp933 = req;
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp933)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp933, al_sym(":trailers")))) {
    const auto tr = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp933, al_sym(":trailers")));
    return tr;
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Build an HTTP/2 request record from decoded pseudo-headers, regular headers, trailers, and body.
// local
[[nodiscard]] H2ReqMap make_req_map(std::string method, std::string path, std::string scheme, std::string authority, std::unordered_map<std::string, std::string> headers, std::unordered_map<std::string, std::string> trailers, std::string body) {
  return AlMap{
    {al_sym(":method"), method},
    {al_sym(":path"), path},
    {al_sym(":scheme"), scheme},
    {al_sym(":authority"), authority},
    {al_sym(":headers"), headers},
    {al_sym(":trailers"), trailers},
    {al_sym(":body"), body},
  };
}

/// Return the default receive body bound (16 MiB) applied by servers and clients.
[[nodiscard]] int64_t acr_h2_default_max_body() {
  return hp::acr_h2_default_max_body();
}

/// Aggregate request-body bytes one connection may buffer across all of its streams before the server
/// withholds connection-level WINDOW_UPDATE credit (16 MiB), so unread uploads cannot grow unbounded.
[[nodiscard]] int64_t acr_h2_max_conn_buffer() {
  return hp::acr_h2_max_conn_buffer();
}

/// Control replies (PING ACK / SETTINGS ACK) a coordinator may hand to its writer before the writer
/// has flushed them. Past this the peer is flooding faster than the socket drains: GOAWAY
/// ENHANCE_YOUR_CALM (0x0b) and close instead of queueing without bound.
[[nodiscard]] int64_t acr_h2_max_pending_ctl() {
  return hp::acr_h2_max_pending_ctl();
}

/// PING and SETTINGS frames one connection may send in total; a keep-alive peer needs a handful, so a
/// flood past this earns GOAWAY ENHANCE_YOUR_CALM even when it drains every answer.
[[nodiscard]] int64_t acr_h2_max_ctl_frames() {
  return hp::acr_h2_max_ctl_frames();
}

/// Frames a reader actor may push to its coordinator before waiting for credit, and the batch size the
/// coordinator refills after consuming. The window bounds the coordinator's mailbox under any flood.
[[nodiscard]] int64_t acr_h2_reader_window() {
  return hp::acr_h2_reader_window();
}

/// Emit an HPACK header block split across contiguous HEADERS and CONTINUATION frames per peer-max-frame.
// local
// effects: (!io !actors)
[[nodiscard]] H2WState write_header_block(H2WState ws, int64_t sid, std::string hblock, int64_t off, bool end_stream, bool first) {
  const auto hlen = al_len(hblock);
  const auto take = hp::fx_min(al_fx_sub(hlen, off), ws.max_frame);
  const auto is_last = (al_fx_add(off, take) >= hlen);
  const auto f_es = ((first && end_stream) ? int64_t{1} : int64_t{0});
  const auto f_eh = (al_truthy(is_last) ? int64_t{4} : int64_t{0});
  const auto seg = al_if(((off == int64_t{0}) && al_truthy(is_last)), [&]() { return hblock; }, [&]() { return al_sub(hblock, off, al_fx_add(off, take)); });
  const auto ws1 = writer_write(
    ws,
    acr_h2_encode_frame((first ? int64_t{1} : int64_t{9}), (f_es | f_eh), sid, seg)
  );
  if (al_truthy(is_last) || al_truthy(ws1.closed)) {
    return ws1;
  } else {
    return write_header_block(ws1, sid, hblock, al_fx_add(off, take), end_stream, false);
  }
}

/// Queue a coordinator event behind the frames already batched, so it is only reported once they
/// have actually reached the transport.
// local
[[nodiscard]] H2WState writer_defer(H2WState ws, int64_t ev) {
  return h2wstate_with_out(ws, outbuf_defer(ws.out, ev));
}

/// Report to the owning coordinator that the writer finished sending (kind 0) or reset (kind 1) sid.
// local
[[nodiscard]] H2WState writer_notify(H2WState ws, int64_t sid, int64_t kind) {
  return writer_defer(ws, al_fx_add(al_fx_mul(sid, int64_t{2}), kind));
}

/// Report that one control reply left the writer, returning its credit to the coordinator.
// local
[[nodiscard]] H2WState writer_ctl_ack(H2WState ws) {
  return writer_defer(ws, int64_t{-1});
}

/// Deliver deferred coordinator events in the order they were queued.
// local
// effects: !actors
[[nodiscard]] bool writer_emit_evs(H2WState ws, std::vector<int64_t> evs) {
  if (al_list_empty(evs)) {
    return true;
  } else {
    const auto so = ws.srv_owner;
    const auto co = ws.cli_owner;
    const auto ev = al_head(evs);
    if (ev < int64_t{0}) {
      {
        [[maybe_unused]] const auto _x_xar_t18_tmp933 = so;
        if (al_is_null(_x_xar_t18_tmp933)) {
          (void)(nullptr);
        } else {
          const auto s = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
          (void)(al_send(s, h2srvctlack()));
        }
      }
      [[maybe_unused]] const auto _x_xar_t18_tmp933 = co;
      if (al_is_null(_x_xar_t18_tmp933)) {
        (void)(nullptr);
      } else {
        const auto c = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
        (void)(al_send(c, H2CliCtlAck{}));
      }
    } else {
      {
        [[maybe_unused]] const auto _x_xar_t18_tmp933 = so;
        if (al_is_null(_x_xar_t18_tmp933)) {
          (void)(nullptr);
        } else {
          const auto s = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
          (void)(al_send(s, h2srvwriterev(al_fx_div(ev, int64_t{2}), (ev & int64_t{1}))));
        }
      }
      [[maybe_unused]] const auto _x_xar_t18_tmp933 = co;
      if (al_is_null(_x_xar_t18_tmp933)) {
        (void)(nullptr);
      } else {
        const auto c = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
        (void)(al_send(c, H2CliWriterEv{al_fx_div(ev, int64_t{2}), (ev & int64_t{1})}));
      }
    }
    return writer_emit_evs(ws, al_tail(evs));
  }
}

/// Close the transport exactly once (waking the reader) and drop all send state and unsent bytes;
/// deferred events stay queued so every coordinator waiter is still answered.
// local
// effects: (!io !actors)
[[nodiscard]] H2WState writer_fail(H2WState ws) {
  if (al_truthy(ws.closed)) {
    return ws;
  } else {
    (void)(transport_close(ws.tr, int64_t{5000}));
    return h2wstate_with_out(
      h2wstate_with_closed(
        h2wstate_with_pending(h2wstate_with_swins(ws, AlMap{}), nullptr),
        true
      ),
      outbuf_drop_bytes(ws.out)
    );
  }
}

/// Hand the whole batch to ONE transport write (a single TLS record / sendto when it fits), then
/// release its deferred events; server events batch into one H2SrvWriterEvs message to cut lock contention.
// local
// effects: (!io !actors)
[[nodiscard]] H2WState writer_flush(H2WState ws, int64_t tmo) {
  const auto ob = ws.out;
  const auto ok = al_or(
    ws.closed,
    [&]() -> AlVal {
      return ((h2outbuf_bytes(ob) == int64_t{0}) || transport_write_all(ws.tr, outbuf_wire(ob), tmo));
    }
  );
  const auto ws1 = al_if(al_truthy(ok), [&]() { return ws; }, [&]() { return writer_fail(ws); });
  const auto evs = h2outbuf_evs(ob);
  const auto so = ws1.srv_owner;
  if ((!al_is_null(so)) && (!al_is_null(evs)) && al_is_null(ws1.cli_owner)) {
    (void)(al_send(so, h2srvwriterevs(al_reverse(evs))));
  } else {
    (void)(writer_emit_evs(ws1, al_reverse(evs)));
  }
  return h2wstate_with_out(ws1, outbuf_new());
}

/// Flush queued wire bytes and close the transport, returning t iff BOTH flush and transport close succeeded.
// local
// effects: (!io !actors)
[[nodiscard]] bool writer_flush_and_close(H2WState ws, int64_t tmo) {
  const auto ws1 = writer_flush(ws, tmo);
  const auto flush_ok = (!al_truthy(ws1.closed));
  const auto close_ok = al_if(al_truthy(flush_ok), [&]() { return transport_close(ws1.tr, tmo); }, [&]() { return nullptr; });
  return (al_truthy(flush_ok) && al_truthy(close_ok));
}

/// Flush everything still batched, then close the transport.
// local
// effects: (!io !actors)
[[nodiscard]] H2WState writer_close(H2WState ws, int64_t tmo) {
  return writer_fail(writer_flush(ws, tmo));
}

/// Per-write batch cap: one 16 KiB TLS plaintext record for actor-backed (TLS) transports, 64 KiB
/// for cleartext h2c sockets.
// local
[[nodiscard]] int64_t writer_cap(H2WState ws) {
  const auto xar_m = ws.tr;
  if (const auto* xar_v = al_get_if<H2TcpTransport>(xar_m)) {
    [[maybe_unused]] const auto _fd = xar_v->fd;
    return int64_t{65536};
  }
  return int64_t{16384};
}

/// Append wire bytes to the outbound batch unless already closed; a frame that would overflow the cap
/// flushes the batch first, and a full batch is flushed at once, so wire order is always preserved.
// local
// effects: (!io !actors)
[[nodiscard]] H2WState writer_write(H2WState ws, std::string wire) {
  if (al_truthy(ws.closed)) {
    return ws;
  } else {
    const auto cap = writer_cap(ws);
    const auto ws1 = al_if(al_truthy(outbuf_fits_p(ws.out, al_len(wire), cap)), [&]() { return ws; }, [&]() { return writer_flush(ws, int64_t{15000}); });
    if (al_truthy(ws1.closed)) {
      return ws1;
    } else {
      const auto ws2 = h2wstate_with_out(ws1, outbuf_push(ws1.out, wire));
      if (al_truthy(outbuf_full_p(ws2.out, cap))) {
        return writer_flush(ws2, int64_t{15000});
      } else {
        return ws2;
      }
    }
  }
}

/// Forget stream sid: drop its send window (so late responses are discarded) and pending DATA.
// local
[[nodiscard]] H2WState writer_drop_stream(H2WState ws, int64_t sid) {
  return h2wstate_with_pending(
    h2wstate_with_swins(ws, al_del(ws.swins, sid)),
    drop_pending_stream(ws.pending, sid, nullptr)
  );
}

/// Run one round-robin pass over pending DATA, sending up to one frame per unblocked open stream.
// local
// effects: (!io !actors)
[[nodiscard]] DrainPassRes drain_pending_pass(H2WState ws, std::vector<H2pendingdata> items, std::vector<H2pendingdata> kept, bool progressed) {
  if (al_truthy(ws.closed)) {
    return make_drainpassres(ws, nullptr);
  } else if (al_list_empty(items)) {
    return make_drainpassres(h2wstate_with_pending(ws, al_reverse(kept)), progressed);
  } else {
    const auto item = al_head(items);
    const auto sid = h2pendingdata_sid(item);
    const auto swins = ws.swins;
    if (!(al_has(swins, sid))) {
      return drain_pending_pass(ws, al_tail(items), kept, progressed);
    } else {
      const auto data = h2pendingdata_data(item);
      const auto off = h2pendingdata_off(item);
      const auto es = h2pendingdata_end_stream(item);
      const auto rem = al_fx_sub(al_len(data), off);
      const auto swin = al_get(swins, sid);
      const auto cwin = ws.conn_win;
      const auto avail = hp::fx_min(
        hp::fx_min(cwin, swin),
        hp::fx_min(
          hp::fx_min(ws.max_frame, rem),
          outbuf_data_limit(ws.out, writer_cap(ws), rem)
        )
      );
      if (avail <= int64_t{0}) {
        return drain_pending_pass(ws, al_tail(items), al_cons(item, kept), progressed);
      } else {
        const auto noff = al_fx_add(off, avail);
        const auto done = (noff >= al_len(data));
        const auto fin = al_and(done, [&]() -> AlVal { return es; });
        const auto wire = acr_h2_encode_frame(
          int64_t{0},
          (al_truthy(fin) ? int64_t{1} : int64_t{0}),
          sid,
          al_sub(data, off, noff)
        );
        const auto ws1 = writer_write(ws, wire);
        if (al_truthy(ws1.closed)) {
          return make_drainpassres(ws1, nullptr);
        } else {
          const auto ws2 = h2wstate_with_conn_win(ws1, al_fx_sub(cwin, avail));
          const auto ws3 = h2wstate_with_swins(
            ws2,
            al_if(al_truthy(fin), [&]() { return al_del(swins, sid); }, [&]() { return al_put(swins, sid, al_fx_sub(swin, avail)); })
          );
          const auto kept1 = al_if(al_truthy(done), [&]() { return kept; }, [&]() { return al_cons(make_h2pendingdata(sid, data, noff, es), kept); });
          return drain_pending_pass(
            al_if(al_truthy(fin), [&]() { return writer_notify(ws3, sid, int64_t{0}); }, [&]() { return ws3; }),
            al_tail(items),
            kept1,
            true
          );
        }
      }
    }
  }
}

/// Repeatedly drain pending outbound DATA until all is sent or flow-control windows block.
// local
// effects: (!io !actors)
[[nodiscard]] H2WState drain_pending_all(H2WState ws) {
  if (al_truthy(ws.closed) || al_is_null(ws.pending) || (ws.conn_win <= int64_t{0})) {
    return ws;
  } else {
    const auto r = drain_pending_pass(ws, ws.pending, {}, false);
    if (al_truthy(r.progressed)) {
      return drain_pending_all(r.ws);
    } else {
      return r.ws;
    }
  }
}

/// Emit a pre-encoded HPACK block and body; small bodies with open flow-control windows write directly.
// local
// effects: (!io !actors)
[[nodiscard]] H2WState writer_emit_block(H2WState ws, int64_t sid, std::string hblock, std::string body) {
  const auto blen = al_len(body);
  const auto ws1 = write_header_block(ws, sid, hblock, int64_t{0}, (blen == int64_t{0}), true);
  if (al_truthy(ws1.closed)) {
    return ws1;
  } else if (blen == int64_t{0}) {
    return h2wstate_with_swins(writer_notify(ws1, sid, int64_t{0}), al_del(ws1.swins, sid));
  } else {
    const auto sw = ws1.swins;
    const auto swin = al_if(al_has(sw, sid), [&]() { return al_get(sw, sid); }, [&]() { return ws1.peer_init_win; });
    const auto cwin = ws1.conn_win;
    if (al_is_null(ws1.pending) && (blen <= cwin) && (blen <= swin) && (blen <= ws1.max_frame)) {
      const auto ws2 = writer_write(ws1, acr_h2_encode_frame(int64_t{0}, int64_t{1}, sid, body));
      if (al_truthy(ws2.closed)) {
        return ws2;
      } else {
        return writer_notify(
          h2wstate_with_swins(h2wstate_with_conn_win(ws2, al_fx_sub(cwin, blen)), al_del(sw, sid)),
          sid,
          int64_t{0}
        );
      }
    } else {
      return drain_pending_all(
        h2wstate_with_pending(
          h2wstate_with_swins(
            ws1,
            al_if(al_has(sw, sid), [&]() { return sw; }, [&]() { return al_put(sw, sid, swin); })
          ),
          al_append(ws1.pending, al_list(make_h2pendingdata(sid, body, int64_t{0}, true)))
        )
      );
    }
  }
}

/// HPACK-encode and emit a header block for sid with optional body.
// local
// effects: (!io !actors)
[[nodiscard]] H2WState writer_send_headers(H2WState ws, int64_t sid, std::vector<std::pair<std::string, std::string>> pseudo, std::unordered_map<std::string, std::string> headers, std::string body) {
  const auto enc = acr_h2_hpack_encode(
    ws.hpack,
    al_append(pseudo, map_to_header_pairs(headers, al_map_keys(headers), nullptr)),
    true
  );
  return writer_emit_block(h2wstate_with_hpack(ws, al_tail(enc)), sid, al_head(enc), body);
}

/// Emit a response using the single-slot HPACK response cache via acr_h2_conn/resp-hpack-encode.
// local
// effects: (!io !actors)
[[nodiscard]] H2WState writer_send_resp(H2WState ws, int64_t sid, int64_t st, std::unordered_map<std::string, std::string> headers, std::string body) {
  const auto res = resp_hpack_encode(ws.hpack, ws.rcache, st, headers);
  const auto ws1 = h2wstate_with_rcache(h2wstate_with_hpack(ws, al_at_c<1>(res)), al_at_c<2>(res));
  return writer_emit_block(ws1, sid, al_at_c<0>(res), body);
}

/// HPACK-encode an interim 103 Early Hints HEADERS block (no END_STREAM) on a stream the writer still tracks.
// local
// effects: (!io !actors)
[[nodiscard]] H2WState writer_send_info(H2WState ws, int64_t sid, std::unordered_map<std::string, std::string> headers) {
  if (al_truthy(ws.closed) || (!(al_has(ws.swins, sid)))) {
    return ws;
  } else {
    const auto enc = acr_h2_hpack_encode(
      ws.hpack,
      al_cons(al_cons(":status", "103"), map_to_header_pairs(headers, al_map_keys(headers), nullptr)),
      true
    );
    return write_header_block(
      h2wstate_with_hpack(ws, al_tail(enc)),
      sid,
      al_head(enc),
      int64_t{0},
      false,
      true
    );
  }
}

/// Apply a peer WINDOW_UPDATE: connection overflow is a GOAWAY, stream overflow resets only that
/// stream (notifying the coordinator), and updates for streams the writer no longer tracks are ignored.
// local
// effects: (!io !actors)
[[nodiscard]] H2WState writer_window_update(H2WState ws, int64_t sid, int64_t inc) {
  const auto swins = ws.swins;
  if (al_truthy(ws.closed)) {
    return ws;
  } else if (sid == int64_t{0}) {
    const auto nw = al_fx_add(ws.conn_win, inc);
    if (nw > int64_t{2147483647}) {
      return writer_close(
        writer_write(
          ws,
          acr_h2_frame_goaway(int64_t{0}, int64_t{3}, "connection window overflow")
        ),
        int64_t{5000}
      );
    } else {
      return drain_pending_all(h2wstate_with_conn_win(ws, nw));
    }
  } else if (!(al_has(swins, sid))) {
    return ws;
  } else {
    const auto nw = al_fx_add(al_get(swins, sid), inc);
    if (nw > int64_t{2147483647}) {
      return writer_notify(
        writer_drop_stream(writer_write(ws, acr_h2_frame_rst_stream(sid, int64_t{3})), sid),
        sid,
        int64_t{1}
      );
    } else {
      return drain_pending_all(h2wstate_with_swins(ws, al_put(swins, sid, nw)));
    }
  }
}

/// Apply peer SETTINGS to the writer, failing closed with GOAWAY(FLOW_CONTROL_ERROR) when any
/// INITIAL_WINDOW_SIZE entry (including intermediate duplicates) pushes a stream window above 2^31 - 1.
// local
// effects: (!io !actors)
[[nodiscard]] H2WState writer_peer_settings(H2WState ws, int64_t mf, int64_t iw, int64_t ht, int64_t min_ht, int64_t peak_iw) {
  if (al_truthy(ws.closed)) {
    return ws;
  } else {
    const auto old_iw = ws.peer_init_win;
    const auto sw0 = ws.swins;
    const auto ks = al_map_keys(sw0);
    const auto peak_ovf = al_and(
      (peak_iw > iw),
      [&]() -> AlVal {
        return al_and(
          (peak_iw > old_iw),
          [&]() -> AlVal {
            return stream_wins_overflow_p(adjust_stream_wins(sw0, ks, al_fx_sub(peak_iw, old_iw)), ks);
          }
        );
      }
    );
    const auto delta = al_fx_sub(iw, old_iw);
    const auto sw1 = al_if((delta == int64_t{0}), [&]() { return sw0; }, [&]() { return adjust_stream_wins(sw0, ks, delta); });
    const auto hp1 = acr_h2_hpack_set_proto_max(acr_h2_hpack_set_proto_max(ws.hpack, min_ht), ht);
    const auto ws1 = make_h2wstate(
      ws.tr,
      hp1,
      ws.conn_win,
      iw,
      mf,
      sw1,
      ws.pending,
      nullptr,
      ws.srv_owner,
      ws.cli_owner,
      ws.out,
      nullptr
    );
    if (al_truthy(peak_ovf) || al_truthy(stream_wins_overflow_p(sw1, ks))) {
      return writer_close(
        writer_write(
          ws1,
          acr_h2_frame_goaway(int64_t{0}, int64_t{3}, "initial window size overflow")
        ),
        int64_t{5000}
      );
    } else {
      return drain_pending_all(ws1);
    }
  }
}

/// Dedicated per-connection writer actor owning HPACK encoder, wire writes, and send flow control;
/// any write failure closes the transport exactly once so descriptors never leak. Frames from every
/// command already queued are batched and flushed in one write once the mailbox is momentarily empty.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym h2_writer_loop(H2WState ws) {
  const auto xar_msg = al_recv_timeout((al_truthy(outbuf_idle_p(ws.out)) ? int64_t{3600000} : int64_t{0})); // recv-match
  if (al_is_null(xar_msg)) {
    return h2_writer_loop(writer_flush(ws, int64_t{15000}));
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (false) {
      return h2_writer_loop(writer_write(ws, wire));
    }
    if (false) {
      return h2_writer_loop(writer_ctl_ack(writer_write(ws, wire)));
    }
    if (false) {
      if (al_truthy(ws.closed)) {
        return h2_writer_loop(ws);
      } else {
        return h2_writer_loop(h2wstate_with_swins(ws, al_put(ws.swins, sid, ws.peer_init_win)));
      }
    }
    if (false) {
      if (al_truthy(ws.closed)) {
        return h2_writer_loop(ws);
      } else {
        return h2_writer_loop(
          writer_send_headers(
            ws,
            sid,
            [&]() -> AlVal {
              if (al_equal(method, "CONNECT")) {
                return al_list(al_cons(":method", method), al_cons(":authority", authority));
              } else {
                return al_list(
                  al_cons(":method", method),
                  al_cons(":scheme", scheme),
                  al_cons(":authority", authority),
                  al_cons(":path", path)
                );
              }
            }(),
            headers,
            body
          )
        );
      }
    }
    if (false) {
      return h2_writer_loop(writer_send_info(ws, sid, headers));
    }
    if (false) {
      if (al_truthy(ws.closed) || (!(al_has(ws.swins, sid)))) {
        return h2_writer_loop(ws);
      } else {
        const auto st = al_if(((status >= int64_t{200}) && (status <= int64_t{599})), [&]() { return status; }, [&]() { return int64_t{500}; });
        return h2_writer_loop(writer_send_resp(ws, sid, st, headers, body));
      }
    }
    if (false) {
      return h2_writer_loop(writer_window_update(ws, sid, inc));
    }
    if (false) {
      return h2_writer_loop(writer_peer_settings(ws, new_max_frame, new_init_win, new_hdr_tbl, min_ht, peak_iw));
    }
    if (false) {
      return h2_writer_loop(writer_drop_stream(ws, sid));
    }
    if (false) {
      return h2_writer_loop(writer_drop_stream(writer_write(ws, acr_h2_frame_rst_stream(sid, err_code)), sid));
    }
    if (false) {
      if (al_has(ws.swins, sid)) {
        return h2_writer_loop(writer_drop_stream(writer_write(ws, acr_h2_frame_rst_stream(sid, err_code)), sid));
      } else {
        return h2_writer_loop(ws);
      }
    }
    if (false) {
      return h2_writer_loop(writer_write(ws, acr_h2_frame_goaway(last_sid, err_code, debug)));
    }
    if (false) {
      const auto ok = writer_flush_and_close(
        writer_write(ws, acr_h2_frame_goaway(last_sid, err_code, debug)),
        int64_t{3000}
      );
      (void)(writer_ack_close(reply_to, ok));
      return al_sym("closed");
    }
    if (false) {
      (void)(writer_close(ws, int64_t{3000}));
      (void)(writer_ack(reply_to));
      return al_sym("stopped");
    }
    return {};
  }
}

/// Read one full validated RFC 9113 frame from tr + buf[off..) into a ReadFrameRes record in O(wire) time.
// local
// effects: (!io !actors)
[[nodiscard]] Readframeres read_frame_from_transport(H2Transport tr, std::string buf, int64_t off, int64_t max_frame) {
  (void)(transport_read_exact(tr, buf, off, int64_t{9}, int64_t{-1}));
  if (false) {
    return make_readframeres(al_sym("eof"), nullptr, int64_t{0}, "", "", int64_t{0});
  }
  if (false) {
    const auto plen = hp::read_u24_be(hdr9, int64_t{0});
    const auto ftype = al_at_c<3>(hdr9);
    const auto flags = al_at_c<4>(hdr9);
    const auto sid = hp::read_u31_be(hdr9, int64_t{5});
    if (plen > max_frame) {
      return make_readframeres(
        al_sym("err"),
        nullptr,
        int64_t{6},
        "frame exceeds SETTINGS_MAX_FRAME_SIZE",
        "",
        int64_t{0}
      );
    } else {
      (void)(transport_read_exact(tr, buf1, off1, plen, int64_t{-1}));
      if (false) {
        return make_readframeres(al_sym("eof"), nullptr, int64_t{0}, "", "", int64_t{0});
      }
      if (false) {
        const auto frame = make_h2frame(ftype, flags, sid, payload);
        [[maybe_unused]] const auto _x_xar_t18_tmp933 = hp::validate_h2_frame(frame);
        if (al_is_null(_x_xar_t18_tmp933)) {
          return make_readframeres(al_sym("ok"), frame, int64_t{0}, "", buf2, off2);
        } else {
          const auto verr = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
          return make_readframeres(al_sym("err"), nullptr, al_head(verr), al_tail(verr), "", int64_t{0});
        }
      }
      return {};
    }
  }
  return {};
}

/// Reader actor for a client connection: pushes decoded frames to the client coordinator, never more
/// than acr-h2-reader-window ahead of it.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym h2_cli_reader_loop(H2Transport tr, std::string buf, int64_t off, int64_t max_frame, AlPid<H2ClientCmd> coord, int64_t credits) {
  const auto cr = reader_await_credit(credits);
  if (cr < int64_t{0}) {
    return al_sym("stopped");
  } else {
    const auto r = read_frame_from_transport(tr, buf, off, max_frame);
    const auto tag = readframeres_tag(r);
    const auto mframe = readframeres_frame(r);
    if (al_eq(tag, al_sym("ok")) && (!al_is_null(mframe))) {
      (void)(al_send(coord, H2CliInFrame{mframe}));
      return h2_cli_reader_loop(
        tr,
        readframeres_rest(r),
        readframeres_off(r),
        max_frame,
        coord,
        al_fx_sub(cr, int64_t{1})
      );
    } else if (al_eq(tag, al_sym("err"))) {
      (void)(al_send(coord, H2CliInErr{readframeres_err_code(r), readframeres_err_detail(r)}));
      return al_sym("err");
    } else {
      (void)(al_send(coord, H2CliInEof{}));
      return al_sym("eof");
    }
  }
}

/// Reader actor for a server connection: pushes decoded frames to the server coordinator, never more
/// than acr-h2-reader-window ahead of it.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym h2_srv_reader_loop(H2Transport tr, std::string buf, int64_t off, int64_t max_frame, AlPid<H2srvcoordmsg> coord, int64_t credits) {
  const auto cr = reader_await_credit(credits);
  if (cr < int64_t{0}) {
    return al_sym("stopped");
  } else {
    const auto r = read_frame_from_transport(tr, buf, off, max_frame);
    const auto tag = readframeres_tag(r);
    const auto mframe = readframeres_frame(r);
    if (al_eq(tag, al_sym("ok")) && (!al_is_null(mframe))) {
      (void)(al_send(coord, h2srvinframe(mframe)));
      return h2_srv_reader_loop(
        tr,
        readframeres_rest(r),
        readframeres_off(r),
        max_frame,
        coord,
        al_fx_sub(cr, int64_t{1})
      );
    } else if (al_eq(tag, al_sym("err"))) {
      (void)(al_send(coord, h2srvinerr(readframeres_err_code(r), readframeres_err_detail(r))));
      return al_sym("err");
    } else {
      (void)(al_send(coord, h2srvineof()));
      return al_sym("eof");
    }
  }
}

/// Run one request on a pooled worker. Notify the coordinator before queueing the response on the writer so
/// H2SrvWorkerDone is in the coordinator's FIFO mailbox before the peer can observe the response and send a
/// follow-up request (the stream's open bit still holds its slot until the writer finishes); a large body asks
/// to retire the worker (srv-small-job-p).
// local
// effects: (!io !actors !e)
[[nodiscard]] bool srv_worker_run(std::function<H2RespMap(H2ReqMap)> handler, AlPid<H2writercmd> writer, AlPid<H2srvcoordmsg> coord, int64_t sid, H2ReqMap req) {
  [[maybe_unused]] const auto _x_xar_t18_tmp933 = handler(req);
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp933)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp933, al_sym(":status"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp933, al_sym(":headers"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp933, al_sym(":body")))) {
    const auto status = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp933, al_sym(":status")));
    const auto hdrs = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp933, al_sym(":headers")));
    const auto body = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp933, al_sym(":body")));
    (void)(al_send(coord, h2srvworkerdone(sid, al_self(), srv_small_job_p(acr_h2_req_body(req), body))));
    (void)(srv_send_resp(writer, sid, status, hdrs, body));
    return true;
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Pooled handler worker of one connection (like an HTTP/1.1 keep-alive connection actor), one stream at a time;
/// only clean completions of unreset streams are reused. It exits on a stop, a missing verdict, coordinator exit,
/// or a minute idle (asking first, so a job already sent is still served); stray messages are dropped while idle.
// local
// effects: (!io !actors !e)
[[nodiscard]] AlSym h2_srv_worker_loop(std::function<H2RespMap(H2ReqMap)> handler, AlPid<H2writercmd> writer, AlPid<H2srvcoordmsg> coord, bool retiring) {
  const auto xar_msg = al_recv_timeout((retiring ? int64_t{5000} : int64_t{60000})); // recv-match
  if (al_is_null(xar_msg)) {
    if (retiring) {
      return al_sym("retired");
    } else {
      (void)(al_send(coord, h2srvworkeridleexit(al_self())));
      return h2_srv_worker_loop(handler, writer, coord, true);
    }
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (false) {
      (void)(srv_worker_run(
        handler,
        writer,
        coord,
        sid,
        make_req_map(method, path, scheme, authority, headers, trailers, body)
      ));
      if (al_truthy(srv_worker_verdict(
        coord,
        al_fx_add(al_sys_time_ns(), int64_t{10000000000LL}),
        int64_t{10000}
      ))) {
        return h2_srv_worker_loop(handler, writer, coord, false);
      } else {
        return al_sym("stopped");
      }
    }
    if (false) {
      return al_sym("stopped");
    }
    if (al_is_pair(xar_m) &&
      al_eq(al_head(xar_m), al_sym("down")) &&
      (al_is_pair(al_tail(xar_m)) &&
        (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
      const auto p = al_head(al_tail(xar_m));
      if (al_equal(p, coord)) {
        return al_sym("orphaned");
      }
    }
    return h2_srv_worker_loop(handler, writer, coord, retiring);
  }
}

/// Spawn a pooled worker, each side monitoring the other; the handler closure is copied once per worker
/// rather than once per stream.
// local
// effects: (!io !actors !e)
[[nodiscard]] AlPid<H2workermsg> spawn_srv_worker(std::function<H2RespMap(H2ReqMap)> handler, AlPid<H2writercmd> writer) {
  const auto coord = al_self();
  const AlPid<H2workermsg> w = al_spawn([=]() -> AlVal {
    (void)(al_monitor(coord));
    return h2_srv_worker_loop(handler, writer, coord, false);
  }, nullptr);
  (void)(al_monitor(w));
  return w;
}

/// Dispatch a complete request on sid to an idle pooled worker (spawning one only when none is idle) and
/// mark the handler live.
// local
// effects: (!io !actors !e)
[[nodiscard]] H2srvstate srv_dispatch(H2srvstate ss, int64_t sid, std::string method, std::string path, std::string scheme, std::string authority, std::unordered_map<std::string, std::string> headers, std::unordered_map<std::string, std::string> trailers, std::string body, std::function<H2RespMap(H2ReqMap)> handler) {
  const auto w = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_xar_t18_tmp933 = srv_worker_take(ss);
    if (al_is_null(_x_xar_t18_tmp933)) {
      return spawn_srv_worker(handler, h2srvstate_writer(ss));
    } else {
      const auto pooled = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
      return pooled;
    }
  }();
  (void)(al_send(w, h2wkrun(sid, method, path, scheme, authority, headers, trailers, body)));
  return h2srvstate_with_active(
    srv_drop_stream(srv_worker_assign(ss, w, sid), sid),
    active_set(h2srvstate_active(ss), sid, int64_t{2})
  );
}

/// Open a new client stream: refuse past max-streams (counting reset streams whose handlers still
/// run), reject malformed headers, and dispatch at once when the request carries no body.
// local
// effects: (!io !actors !e)
[[nodiscard]] std::optional<H2srvstate> srv_on_new_stream(H2srvstate ss, int64_t sid, std::vector<std::pair<std::string, std::string>> pairs, bool es, std::function<H2RespMap(H2ReqMap)> handler) {
  const auto ss_2 = srv_await_slot(ss, int64_t{100});
  const auto ph = parse_header_block(pairs, int64_t{0});
  const auto writer = h2srvstate_writer(ss_2);
  if (al_len(h2srvstate_active(ss_2)) >= h2srvstate_max_streams(ss_2)) {
    return srv_reset_stream_checked(ss_2, sid, int64_t{7});
  } else if (!(al_equal(h2parsedheaders_err(ph), ""))) {
    return srv_reset_stream_checked(ss_2, sid, int64_t{1});
  } else if (h2parsedheaders_clen(ph) > h2srvstate_max_body(ss_2)) {
    return srv_reset_stream_checked(ss_2, sid, int64_t{8});
  } else {
    (void)(al_send(writer, h2wopenstream(sid)));
    const auto ss1 = h2srvstate_with_active(ss_2, active_set(h2srvstate_active(ss_2), sid, int64_t{1}));
    if (es && (h2parsedheaders_clen(ph) > int64_t{0})) {
      return srv_reset_stream_checked(ss1, sid, int64_t{1});
    } else if (es) {
      return srv_dispatch(
        ss1,
        sid,
        h2parsedheaders_method(ph),
        h2parsedheaders_path(ph),
        h2parsedheaders_scheme(ph),
        h2parsedheaders_authority(ph),
        h2parsedheaders_headers(ph),
        {},
        "",
        handler
      );
    } else {
      return h2srvstate_with_streams(
        ss1,
        al_put(h2srvstate_streams(ss1), sid, make_h2srvstream(
          h2parsedheaders_method(ph),
          h2parsedheaders_path(ph),
          h2parsedheaders_scheme(ph),
          h2parsedheaders_authority(ph),
          h2parsedheaders_headers(ph),
          nullptr,
          int64_t{0},
          h2parsedheaders_clen(ph),
          int64_t{65535},
          int64_t{0}
        ))
      );
    }
  }
}

/// Handle trailing HEADERS on an open server stream: it must carry END_STREAM, hold no
/// pseudo-headers, and satisfy content-length; trailers are delivered apart from the headers.
// local
// effects: (!io !actors !e)
[[nodiscard]] std::optional<H2srvstate> srv_on_trailers(H2srvstate ss, int64_t sid, std::vector<std::pair<std::string, std::string>> pairs, bool es, std::function<H2RespMap(H2ReqMap)> handler) {
  const auto st = al_get(h2srvstate_streams(ss), sid);
  const auto ph = parse_header_block(pairs, int64_t{2});
  if ((!es) || (!(al_equal(h2parsedheaders_err(ph), "")))) {
    return srv_reset_stream_checked(ss, sid, int64_t{1});
  } else if ((h2srvstream_clen(st) >= int64_t{0}) &&
    (!(h2srvstream_clen(st) == h2srvstream_recv_bytes(st)))) {
    return srv_reset_stream_checked(ss, sid, int64_t{1});
  } else {
    return srv_dispatch(
      ss,
      sid,
      h2srvstream_method(st),
      h2srvstream_path(st),
      h2srvstream_scheme(st),
      h2srvstream_authority(st),
      h2srvstream_headers(st),
      h2parsedheaders_headers(ph),
      al_bytes_concat(al_reverse(h2srvstream_body_chunks(st))),
      handler
    );
  }
}

/// Decode a complete server header block (keeping HPACK state in sync even for refused streams).
// local
// effects: (!io !actors !e)
[[nodiscard]] std::optional<H2srvstate> srv_finish_headers(H2srvstate ss, int64_t sid, std::string hblock, bool es, std::function<H2RespMap(H2ReqMap)> handler) {
  (void)(hp::hpack_decode_block(h2srvstate_hpack(ss), hblock));
  if (false) {
    return srv_goaway(ss, int64_t{9}, detail);
  }
  if (false) {
    const auto ss1 = h2srvstate_with_hpack(ss, hpack1);
    if (al_has(h2srvstate_streams(ss1), sid)) {
      return srv_on_trailers(ss1, sid, pairs, es, handler);
    } else {
      return srv_on_new_stream(ss1, sid, pairs, es, handler);
    }
  }
  return std::nullopt;
}

/// Handle a CONTINUATION frame while a header block is open on cont-sid.
// local
// effects: (!io !actors !e)
[[nodiscard]] std::optional<H2srvstate> srv_on_continuation(H2srvstate ss, H2Frame frame, std::function<H2RespMap(H2ReqMap)> handler) {
  const auto cont_sid = h2srvstate_cont_sid(ss);
  if ((!(h2frame_ftype(frame) == int64_t{9})) || (!(h2frame_stream_id(frame) == cont_sid))) {
    return srv_goaway(ss, int64_t{1}, "expected CONTINUATION frame");
  } else {
    const auto chunks1 = al_cons(h2frame_payload(frame), h2srvstate_cont_chunks(ss));
    const auto eh = (!((h2frame_flags(frame) & int64_t{4}) == int64_t{0}));
    if (al_truthy(header_block_too_big(chunks1))) {
      return srv_goaway(ss, int64_t{11}, "header block too large");
    } else if (!al_truthy(eh)) {
      return h2srvstate_with_cont_chunks(ss, chunks1);
    } else {
      return srv_finish_headers(
        srv_clear_cont(ss),
        cont_sid,
        al_bytes_concat(al_reverse(chunks1)),
        al_truthy(h2srvstate_cont_es(ss)),
        handler
      );
    }
  }
}

/// Handle a HEADERS frame: open a new stream (odd, increasing ID) or deliver trailers.
// local
// effects: (!io !actors !e)
[[nodiscard]] std::optional<H2srvstate> srv_on_headers(H2srvstate ss, H2Frame frame, std::function<H2RespMap(H2ReqMap)> handler) {
  const auto sid = h2frame_stream_id(frame);
  const auto flags = h2frame_flags(frame);
  if ((!(al_has(h2srvstate_streams(ss), sid))) &&
    (((sid & int64_t{1}) == int64_t{0}) || (sid <= h2srvstate_last_sid(ss)))) {
    return srv_goaway(ss, int64_t{1}, "invalid client stream ID");
  } else {
    const auto frag = hp::strip_headers_envelope(flags, h2frame_payload(frame));
    const auto es = (!((flags & int64_t{1}) == int64_t{0}));
    const auto eh = (!((flags & int64_t{4}) == int64_t{0}));
    const auto is_new = (!(al_has(h2srvstate_streams(ss), sid)));
    const auto ss0 = al_if(al_truthy(is_new), [&]() { return srv_note_open(ss); }, [&]() { return ss; });
    const auto ss1 = h2srvstate_with_last_sid(ss0, hp::fx_max(sid, h2srvstate_last_sid(ss0)));
    if (!al_truthy(eh)) {
      return h2srvstate_with_cont_es(
        h2srvstate_with_cont_chunks(h2srvstate_with_cont_sid(ss1, sid), al_list(frag)),
        es
      );
    } else {
      return srv_finish_headers(ss1, sid, frag, al_truthy(es), handler);
    }
  }
}

/// Handle a DATA frame: connection flow control, idle/closed checks, stream window, max-body,
/// content-length enforcement, the per-connection buffered-body budget, and dispatch on END_STREAM.
// local
// effects: (!io !actors !e)
[[nodiscard]] std::optional<H2srvstate> srv_on_data(H2srvstate ss, H2Frame frame, std::function<H2RespMap(H2ReqMap)> handler) {
  const auto sid = h2frame_stream_id(frame);
  const auto flags = h2frame_flags(frame);
  const auto payload = h2frame_payload(frame);
  const auto flen = al_len(payload);
  const auto writer = h2srvstate_writer(ss);
  const auto conn_win = h2srvstate_conn_win(ss);
  if (flen > conn_win) {
    return srv_goaway(ss, int64_t{3}, "connection receive window exceeded");
  } else {
    const auto cwin1 = al_fx_sub(conn_win, flen);
    const auto ccons1 = al_fx_add(h2srvstate_conn_consumed(ss), flen);
    const auto upd_c = (ccons1 >= int64_t{16384});
    const auto ss1 = h2srvstate_with_conn_consumed(
      h2srvstate_with_conn_win(
        ss,
        al_if(al_truthy(upd_c), [&]() { return al_fx_add(cwin1, ccons1); }, [&]() { return cwin1; })
      ),
      al_if(al_truthy(upd_c), [&]() { return int64_t{0}; }, [&]() { return ccons1; })
    );
    if (al_truthy(upd_c)) {
      (void)(al_send(writer, h2wsendraw(acr_h2_frame_window_update(int64_t{0}, ccons1))));
    }
    if (al_truthy(srv_idle_p(ss1, sid))) {
      return srv_goaway(ss1, int64_t{1}, "DATA on idle stream");
    } else if (!(al_has(h2srvstate_streams(ss1), sid))) {
      return srv_reset_stream_checked(ss1, sid, int64_t{5});
    } else {
      const auto st = al_get(h2srvstate_streams(ss1), sid);
      const auto data = hp::strip_data_padding(flags, payload);
      const auto dlen = al_len(data);
      const auto nbytes = al_fx_add(h2srvstream_recv_bytes(st), dlen);
      const auto nbuffered = al_fx_add(h2srvstate_buffered(ss1), dlen);
      const auto clen = h2srvstream_clen(st);
      const auto es = (!((flags & int64_t{1}) == int64_t{0}));
      const auto chunks1 = al_if((dlen == int64_t{0}), [&]() { return h2srvstream_body_chunks(st); }, [&]() { return al_cons(data, h2srvstream_body_chunks(st)); });
      if (flen > h2srvstream_recv_win(st)) {
        return srv_reset_stream_checked(ss1, sid, int64_t{3});
      } else if (nbytes > h2srvstate_max_body(ss1)) {
        return srv_reset_stream_checked(ss1, sid, int64_t{8});
      } else if ((clen >= int64_t{0}) && (nbytes > clen)) {
        return srv_reset_stream_checked(ss1, sid, int64_t{1});
      } else if (al_truthy(es) && (clen >= int64_t{0}) && (!(nbytes == clen))) {
        return srv_reset_stream_checked(ss1, sid, int64_t{1});
      } else if (al_truthy(es)) {
        return srv_dispatch(
          ss1,
          sid,
          h2srvstream_method(st),
          h2srvstream_path(st),
          h2srvstream_scheme(st),
          h2srvstream_authority(st),
          h2srvstream_headers(st),
          {},
          al_bytes_concat(al_reverse(chunks1)),
          handler
        );
      } else if (nbuffered > h2srvstate_buf_max(ss1)) {
        return srv_reset_stream_checked(ss1, sid, int64_t{11});
      } else {
        const auto swin1 = al_fx_sub(h2srvstream_recv_win(st), flen);
        const auto scons1 = al_fx_add(h2srvstream_recv_consumed(st), flen);
        const auto upd_s = (scons1 >= int64_t{16384});
        const auto st1 = make_h2srvstream(
          h2srvstream_method(st),
          h2srvstream_path(st),
          h2srvstream_scheme(st),
          h2srvstream_authority(st),
          h2srvstream_headers(st),
          chunks1,
          nbytes,
          clen,
          al_if(al_truthy(upd_s), [&]() { return al_fx_add(swin1, scons1); }, [&]() { return swin1; }),
          al_if(al_truthy(upd_s), [&]() { return int64_t{0}; }, [&]() { return scons1; })
        );
        if (al_truthy(upd_s)) {
          (void)(al_send(writer, h2wsendraw(acr_h2_frame_window_update(sid, scons1))));
        }
        return h2srvstate_with_buffered(
          h2srvstate_with_streams(ss1, al_put(h2srvstate_streams(ss1), sid, st1)),
          nbuffered
        );
      }
    }
  }
}

/// Dispatch one validated incoming frame on a server connection; nil ends the connection.
// local
// effects: (!io !actors !e)
[[nodiscard]] std::optional<H2srvstate> srv_on_frame(H2srvstate ss, H2Frame frame, std::function<H2RespMap(H2ReqMap)> handler) {
  const auto ftype = h2frame_ftype(frame);
  const auto flags = h2frame_flags(frame);
  const auto sid = h2frame_stream_id(frame);
  const auto payload = h2frame_payload(frame);
  const auto writer = h2srvstate_writer(ss);
  if (h2srvstate_cont_sid(ss) > int64_t{0}) {
    return srv_on_continuation(ss, frame, handler);
  } else if ((!al_truthy(h2srvstate_got_settings(ss))) &&
    (!((ftype == int64_t{4}) && ((flags & int64_t{1}) == int64_t{0})))) {
    return srv_goaway(ss, int64_t{1}, "first frame must be SETTINGS");
  } else if (ftype == int64_t{9}) {
    return srv_goaway(ss, int64_t{1}, "unexpected CONTINUATION frame");
  } else if (ftype == int64_t{4}) {
    if (!((flags & int64_t{1}) == int64_t{0})) {
      return ss;
    } else {
      return srv_on_settings(ss, payload);
    }
  } else if (ftype == int64_t{6}) {
    if ((flags & int64_t{1}) == int64_t{0}) {
      return srv_send_ctl(ss, acr_h2_frame_ping(payload, true));
    } else {
      return ss;
    }
  } else if (ftype == int64_t{8}) {
    if (sid == int64_t{0}) {
      (void)(al_send(writer, h2wwindowupdate(int64_t{0}, hp::read_u31_be(payload, int64_t{0}))));
      return ss;
    } else if (al_truthy(srv_idle_p(ss, sid))) {
      return srv_goaway(ss, int64_t{1}, "WINDOW_UPDATE on idle stream");
    } else if (al_has(h2srvstate_active(ss), sid)) {
      (void)(al_send(writer, h2wwindowupdate(sid, hp::read_u31_be(payload, int64_t{0}))));
      return ss;
    } else {
      return ss;
    }
  } else if (ftype == int64_t{3}) {
    if (al_truthy(srv_idle_p(ss, sid))) {
      return srv_goaway(ss, int64_t{1}, "RST_STREAM on idle stream");
    } else {
      return srv_on_rst(ss, sid);
    }
  } else if (ftype == int64_t{7}) {
    (void)(al_send(writer, h2wstop(nullptr)));
    (void)(srv_wake_reader(ss));
    return std::nullopt;
  } else if (ftype == int64_t{5}) {
    return srv_goaway(ss, int64_t{1}, "PUSH_PROMISE from client");
  } else if (ftype == int64_t{1}) {
    return srv_on_headers(ss, frame, handler);
  } else if (ftype == int64_t{0}) {
    return srv_on_data(ss, frame, handler);
  } else {
    return ss;
  }
}

/// Confirm GOAWAY wire-buffer flush and transport close within 3.5 s; on stall kill writer & close transport.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym srv_stop_conn_close(H2srvstate ss, H2Transport tr) {
  const auto dl = al_fx_add(net::acr_monotonic_ns(), int64_t{3500000000LL});
  const auto w = h2srvstate_writer(ss);
  const AlPid<H2writerack> rep = al_self();
  (void)(al_monitor(w));
  (void)(al_send(w, h2wgoawayandclose(h2srvstate_last_sid(ss), int64_t{0}, "server stopping", rep)));
  const auto ok = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(int64_t{3500}); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (false) {
        if (al_equal(from, w)) {
          return res;
        }
      }
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        if (al_equal(p, w)) {
          return nullptr;
        }
      }
      return nullptr;
    }
  }();
  (void)(srv_wake_reader(ss));
  (void)(srv_stop_workers(ss));
  if (al_truthy(ok)) {
    return al_sym("stopped");
  } else {
    const auto rem = al_fx_div(al_fx_sub(dl, net::acr_monotonic_ns()), int64_t{1000000});
    (void)(sup::unlink(w));
    (void)(sup::exit_actor(w, al_sym("kill")));
    if (!(transport_close(tr, rem))) {
      const auto xar_m = tr;
      bool xar_mdone = false;
      if (const auto* xar_v = std::get_if<H2ActorTransport>(&xar_m); !xar_mdone && xar_v != nullptr) {
        const auto rd = xar_v->reader;
        const auto wr = xar_v->writer;
        xar_mdone = true;
        (void)(sup::exit_actor(wr, al_sym("kill")));
        (void)(sup::exit_actor(rd, al_sym("kill")));
        (void)(nullptr);
      }
      if (!xar_mdone) {
        xar_mdone = true;
        (void)(nullptr);
      }
    }
    return al_sym("timeout");
  }
}

/// Server connection coordinator loop: processes frames and lifecycle events without blocking on handlers.
// local
// effects: (!io !actors !e)
[[nodiscard]] AlSym h2_srv_coord_loop(H2srvstate ss, H2Transport tr, std::function<H2RespMap(H2ReqMap)> handler) {
  const auto xar_msg = al_recv(); // recv-match
  if (false) {
    return srv_stop_conn_close(ss, tr);
  }
  if (false) {
    (void)(al_send(h2srvstate_writer(ss), h2wstop(nullptr)));
    (void)(srv_wake_reader(ss));
    (void)(srv_stop_workers(ss));
    return al_sym("eof");
  }
  if (false) {
    (void)(al_send(h2srvstate_writer(ss), h2wgoawayandclose(h2srvstate_last_sid(ss), code, detail, nullptr)));
    (void)(srv_wake_reader(ss));
    (void)(srv_stop_workers(ss));
    return al_sym("proto-err");
  }
  if (false) {
    [[maybe_unused]] const auto _x_xar_t18_tmp933 = srv_check_writer_flood(srv_apply_writer_ev(ss, sid, kind));
    if (al_is_null(_x_xar_t18_tmp933)) {
      (void)(srv_stop_workers(ss));
      return al_sym("closed");
    } else {
      const auto r = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
      return h2_srv_coord_loop(r, tr, handler);
    }
  }
  if (false) {
    [[maybe_unused]] const auto _x_xar_t18_tmp933 = srv_check_writer_flood(srv_apply_writer_evs(ss, evs));
    if (al_is_null(_x_xar_t18_tmp933)) {
      (void)(srv_stop_workers(ss));
      return al_sym("closed");
    } else {
      const auto r = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
      return h2_srv_coord_loop(r, tr, handler);
    }
  }
  if (false) {
    return h2_srv_coord_loop(
      h2srvstate_with_ctl_pending(
        ss,
        hp::fx_max(int64_t{0}, al_fx_sub(h2srvstate_ctl_pending(ss), int64_t{1}))
      ),
      tr,
      handler
    );
  }
  if (false) {
    return h2_srv_coord_loop(srv_worker_done(ss, sid, w, reuse), tr, handler);
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    if (al_has(h2srvstate_workers(ss), p)) {
      return h2_srv_coord_loop(srv_worker_down(ss, p), tr, handler);
    }
  }
  if (false) {
    return h2_srv_coord_loop(srv_worker_idle_exit(ss, w), tr, handler);
  }
  if (false) {
    [[maybe_unused]] const auto _x_xar_t18_tmp933 = srv_on_frame(ss, frame, handler);
    if (al_is_null(_x_xar_t18_tmp933)) {
      (void)(srv_stop_workers(ss));
      return al_sym("closed");
    } else {
      const auto r = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
      return h2_srv_coord_loop(srv_grant_credit(r), tr, handler);
    }
  }
  return {};
}

/// Run the HTTP/2 server protocol over a connected transport with explicit receive body and
/// concurrent-stream bounds (advertised as SETTINGS_MAX_CONCURRENT_STREAMS).
// effects: (!io !actors !e)
[[nodiscard]] AlSym acr_h2_serve_transport_opts(H2Transport tr, std::function<H2RespMap(H2ReqMap)> handler, int64_t max_body, int64_t max_streams) {
  const auto xar_m = transport_read_exact(tr, "", int64_t{0}, int64_t{24}, int64_t{10000});
  if (false) {
    (void)(transport_close(tr, int64_t{5000}));
    return al_sym("bad-preface");
  }
  if (false) {
    if (!(al_equal(pref, acr_h2_preface()))) {
      (void)(transport_close(tr, int64_t{5000}));
      return al_sym("bad-preface");
    } else {
      const auto init_settings = acr_h2_frame_settings(
        std::vector<std::pair<int64_t, int64_t>>{
          al_cons(int64_t{3}, max_streams),
          al_cons(int64_t{4}, int64_t{65535}),
          al_cons(int64_t{5}, int64_t{16384}),
          al_cons(int64_t{6}, acr_h2_max_header_list()),
        }
      );
      const auto ok_w = transport_write_all(tr, init_settings, int64_t{10000});
      if (!al_truthy(ok_w)) {
        (void)(transport_close(tr, int64_t{5000}));
        return al_sym("write-err");
      } else {
        const auto coord = al_self();
        const auto writer = al_spawn([=]() -> AlVal {
          return h2_writer_loop(
            make_h2wstate(
              tr,
              acr_h2_hpack_new(int64_t{4096}),
              int64_t{65535},
              int64_t{65535},
              int64_t{16384},
              AlMap{},
              nullptr,
              nullptr,
              coord,
              nullptr,
              outbuf_new(),
              nullptr
            )
          );
        }, nullptr);
        [[maybe_unused]] const auto _lw = sup::link(writer);
        const AlPid<H2readermsg> reader = al_spawn([=]() -> AlVal {
          const auto xar_msg = al_recv(); // recv-match
          if (false) {
            (void)(transport_watch(tr));
            return h2_srv_reader_loop(tr, rest, roff, int64_t{16384}, coord, n);
          }
          if (false) {
            return al_sym("stopped");
          }
          return nullptr;
        }, nullptr);
        [[maybe_unused]] const auto _lr = sup::link(reader);
        [[maybe_unused]] const auto _sr = al_send(reader, h2rdcredit(acr_h2_reader_window()));
        return h2_srv_coord_loop(
          make_h2srvstate(
            writer,
            reader,
            acr_h2_hpack_new(int64_t{4096}),
            AlMap{},
            AlMap{},
            int64_t{0},
            nullptr,
            nullptr,
            int64_t{65535},
            int64_t{0},
            int64_t{0},
            int64_t{65535},
            int64_t{16384},
            int64_t{4096},
            nullptr,
            max_body,
            max_streams,
            int64_t{0},
            hp::fx_max(acr_h2_max_conn_buffer(), max_body),
            int64_t{0},
            int64_t{0},
            int64_t{0},
            AlMap{},
            nullptr,
            AlMap{},
            int64_t{0},
            int64_t{0}
          ),
          tr,
          handler
        );
      }
    }
  }
  return {};
}

/// Run the HTTP/2 server protocol over an already-connected pluggable H2Transport (h2c or TLS ALPN h2).
// effects: (!io !actors !e)
[[nodiscard]] AlSym acr_h2_serve_transport(H2Transport tr, std::function<H2RespMap(H2ReqMap)> handler) {
  return acr_h2_serve_transport_opts(tr, handler, acr_h2_default_max_body(), int64_t{128});
}

/// Server manager actor tracking accepted connections; on stop it drains the accepter before
/// closing the listener so no accepted descriptor is ever orphaned.
// local
// effects: (!io !actors !e)
[[nodiscard]] AlSym h2_srv_mgr_loop(std::function<H2RespMap(H2ReqMap)> handler, int64_t lfd, int64_t max_body, int64_t max_streams, AlPid<H2acceptmsg> acc, std::unordered_map<AlPid<H2srvcoordmsg>, bool> conns) {
  const auto mself = al_self();
  const auto xar_msg = al_recv(); // recv-match
  if (false) {
    const auto cpid = al_spawn([=]() -> AlVal {
      (void)(acr_h2_serve_transport_opts(acr_h2_tcp_transport(cfd), handler, max_body, max_streams));
      (void)(al_send(mself, h2mgrconndone(al_self())));
      return al_sym("done");
    }, nullptr);
    return h2_srv_mgr_loop(handler, lfd, max_body, max_streams, acc, al_put(conns, cpid, true));
  }
  if (false) {
    return h2_srv_mgr_loop(handler, lfd, max_body, max_streams, acc, al_del(conns, cpid));
  }
  if (false) {
    return h2_srv_mgr_loop(handler, lfd, max_body, max_streams, acc, conns);
  }
  if (false) {
    (void)(al_send(acc, h2acceptstop()));
    (void)(h2_srv_mgr_drain());
    (void)(net::acr_tcp_close(lfd));
    (void)(stop_all_srv_conns(al_map_keys(conns)));
    (void)(al_send(reply_to, h2mgrstopped(mself)));
    return al_sym("stopped");
  }
  return {};
}

/// Start a multiplexed HTTP/2 (h2c) server with explicit max request body and max concurrent streams.
// effects: (!io !actors !e)
[[nodiscard]] std::optional<H2Server> acr_h2_start_opts(int64_t port, std::function<H2RespMap(H2ReqMap)> handler, int64_t max_body, int64_t max_streams) {
  [[maybe_unused]] const auto _x_xar_t18_tmp933 = net::acr_tcp_listen_opt(port);
  if (al_is_null(_x_xar_t18_tmp933)) {
    return std::nullopt;
  } else {
    const auto lp = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
    const auto lfd = al_head(lp);
    const auto bport = al_tail(lp);
    const auto mgr = al_spawn([=]() -> AlVal {
      const auto mself = al_self();
      const auto acc = al_spawn([=]() -> AlVal {
        return h2_accept_loop(lfd, mself);
      }, nullptr);
      return h2_srv_mgr_loop(handler, lfd, max_body, max_streams, acc, {});
    }, nullptr);
    return make_h2server(lfd, bport, mgr);
  }
}

/// Start a multiplexed HTTP/2 (h2c) server on port (0 for ephemeral) with handler and default bounds.
// effects: (!io !actors !e)
[[nodiscard]] std::optional<H2Server> acr_h2_start(int64_t port, std::function<H2RespMap(H2ReqMap)> handler) {
  return acr_h2_start_opts(port, handler, acr_h2_default_max_body(), int64_t{128});
}

/// Alias for acr-h2-start matching acr_http/acr_ws naming conventions.
// effects: (!io !actors !e)
[[nodiscard]] std::optional<H2Server> acr_h2_serve(int64_t port, std::function<H2RespMap(H2ReqMap)> handler) {
  return acr_h2_start(port, handler);
}

/// Return the bound TCP port of a running H2Server.
[[nodiscard]] int64_t acr_h2_port(H2Server srv) {
  return srv.port;
}

/// Stop a running H2Server: the manager stops the accepter, closes late descriptors and the
/// listener, and notifies active connections before confirming.
// effects: (!io !actors)
[[nodiscard]] bool acr_h2_stop(H2Server srv) {
  const auto me = al_self();
  const auto mgr = srv.mgr;
  (void)(al_send(mgr, h2mgrstop(me)));
  const auto xar_msg = al_recv_timeout(int64_t{10000}); // recv-match
  if (al_is_null(xar_msg)) {
    return false;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (false) {
      if (al_equal(from, mgr)) {
        return true;
      }
    }
    return false;
  }
}

/// Fail all pending client streams with res.
// local
// effects: !actors
[[nodiscard]] bool fail_all_cli_streams(std::unordered_map<int64_t, H2CliStream> streams, std::vector<int64_t> ks, AlPid<H2ClientCmd> cself, H2Result res) {
  if (al_list_empty(ks)) {
    return true;
  } else {
    const auto sid = al_head(ks);
    const auto st = al_get(streams, sid);
    (void)(al_send(st.reply_to, H2StreamDone{cself, sid, res}));
    return fail_all_cli_streams(streams, al_tail(ks), cself, res);
  }
}

/// Fail all queued (never sent) client requests with res.
// local
// effects: !actors
[[nodiscard]] bool fail_cli_queue(std::vector<H2CliQueued> q, AlPid<H2ClientCmd> cself, H2Result res) {
  if (al_list_empty(q)) {
    return true;
  } else {
    const auto item = al_head(q);
    (void)(al_send(item.reply_to, H2StreamDone{cself, item.sid, res}));
    return fail_cli_queue(al_tail(q), cself, res);
  }
}

/// Fail every live PING waiter with a nil answer.
// local
// effects: !actors
[[nodiscard]] bool fail_all_ping_waiters(std::unordered_map<std::string, H2PingWait> waiters, std::vector<std::string> ks, AlPid<H2ClientCmd> cself) {
  if (al_list_empty(ks)) {
    return true;
  } else {
    const auto w = al_get(waiters, al_head(ks));
    {
      [[maybe_unused]] const auto _x_xar_t18_tmp933 = w.reply_to;
      if (al_is_null(_x_xar_t18_tmp933)) {
        (void)(nullptr);
      } else {
        const auto rt = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
        (void)(al_send(rt, H2PingAns{cself, w.token, std::nullopt}));
      }
    }
    return fail_all_ping_waiters(waiters, al_tail(ks), cself);
  }
}

/// Fail every stream, queued request, and PING waiter of a client connection.
// local
// effects: !actors
[[nodiscard]] bool cli_fail_everything(H2CliState cs, H2Result res) {
  const auto cself = al_self();
  const auto streams = cs.streams;
  const auto pings = cs.pings;
  (void)(fail_all_cli_streams(streams, al_map_keys(streams), cself, res));
  (void)(fail_cli_queue(cs.queue, cself, res));
  return fail_all_ping_waiters(pings, al_map_keys(pings), cself);
}

/// Tell this connection's reader to exit, so a reader parked on credit never outlives its
/// coordinator. Harmless when the reader already exited: a send to a dead actor is dropped.
// local
// effects: !actors
[[nodiscard]] bool cli_wake_reader(H2CliState cs) {
  (void)(al_send(cs.reader, h2rdstop()));
  return true;
}

/// Send a connection error GOAWAY, fail everything, and end the coordinator (nil result).
// local
// effects: !actors
[[nodiscard]] std::optional<H2CliState> cli_fatal(H2CliState cs, int64_t code, std::string detail) {
  (void)(al_send(cs.writer, h2wgoawayandclose(int64_t{0}, code, detail, nullptr)));
  (void)(cli_wake_reader(cs));
  (void)(cli_fail_everything(cs, H2Err{detail}));
  return std::nullopt;
}

/// Hand one control reply (PING ACK / SETTINGS ACK) to the writer under bounded credit; past
/// acr-h2-max-pending-ctl unflushed replies or acr-h2-max-ctl-frames control frames from this server,
/// answer GOAWAY ENHANCE_YOUR_CALM (0x0b) and end the connection rather than queueing without bound.
// local
// effects: !actors
[[nodiscard]] std::optional<H2CliState> cli_ctl_reserve(H2CliState cs) {
  const auto nrecv = al_fx_add(cs.ctl_recv, int64_t{1});
  if ((cs.ctl_pending >= acr_h2_max_pending_ctl()) || (nrecv > acr_h2_max_ctl_frames())) {
    return cli_fatal(cs, int64_t{11}, "control frame flood");
  } else {
    return h2clistate_with_ctl_recv(
      h2clistate_with_ctl_pending(cs, al_fx_add(cs.ctl_pending, int64_t{1})),
      nrecv
    );
  }
}

/// Queue one reserved control reply for the writer.
// local
// effects: !actors
[[nodiscard]] H2CliState cli_ctl_emit(H2CliState cs, std::string wire) {
  (void)(al_send(cs.writer, h2wsendctl(wire)));
  return cs;
}

/// Reserve credit for one control reply and queue it.
// local
// effects: !actors
[[nodiscard]] std::optional<H2CliState> cli_send_ctl(H2CliState cs, std::string wire) {
  [[maybe_unused]] const auto _x_xar_t18_tmp933 = cli_ctl_reserve(cs);
  if (al_is_null(_x_xar_t18_tmp933)) {
    return std::nullopt;
  } else {
    const auto res = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
    return cli_ctl_emit(res, wire);
  }
}

/// Count one consumed frame and refill the reader's credit window in batches.
// local
// effects: !actors
[[nodiscard]] H2CliState cli_grant_credit(H2CliState cs) {
  const auto n = al_fx_add(cs.rd_consumed, int64_t{1});
  if (n < reader_refill()) {
    return h2clistate_with_rd_consumed(cs, n);
  } else {
    (void)(al_send(cs.reader, h2rdcredit(n)));
    return h2clistate_with_rd_consumed(cs, int64_t{0});
  }
}

/// Send queued requests while the peer's MAX_CONCURRENT_STREAMS allows more open streams.
// local
// effects: !actors
[[nodiscard]] H2CliState cli_dispatch(H2CliState cs) {
  const auto q = cs.queue;
  const auto streams = cs.streams;
  if (al_is_null(q) || al_truthy(cs.goaway_recvd) || (al_len(streams) >= cs.peer_max_streams)) {
    return cs;
  } else {
    const auto item = al_head(q);
    const auto sid = item.sid;
    const auto st = make_h2clistream(
      item.reply_to,
      item.method,
      int64_t{0},
      AlMap{},
      nullptr,
      int64_t{0},
      int64_t{-1},
      int64_t{65535},
      int64_t{0},
      nullptr,
      int64_t{0}
    );
    (void)(al_send(cs.writer, h2wsendreq(
      sid,
      item.method,
      item.path,
      cs.scheme,
      cs.authority,
      item.headers,
      item.body
    )));
    return cli_dispatch(
      h2clistate_with_last_sent(
        h2clistate_with_streams(h2clistate_with_queue(cs, al_tail(q)), al_put(streams, sid, st)),
        sid
      )
    );
  }
}

/// Complete stream sid with res, dropping any unsent upload body in the writer and freeing its slot.
// local
// effects: !actors
[[nodiscard]] H2CliState cli_stream_done(H2CliState cs, int64_t sid, H2Result res) {
  const auto st = al_get(cs.streams, sid);
  (void)(al_send(cs.writer, h2wcancelstream(sid)));
  (void)(al_send(st.reply_to, H2StreamDone{al_self(), sid, res}));
  return cli_dispatch(h2clistate_with_streams(cs, al_del(cs.streams, sid)));
}

/// Reset stream sid with err-code and fail its caller with an H2Err detail.
// local
// effects: !actors
[[nodiscard]] H2CliState cli_stream_error(H2CliState cs, int64_t sid, int64_t err_code, std::string detail) {
  (void)(al_send(cs.writer, h2wcancelandreset(sid, err_code)));
  return cli_stream_done(cs, sid, H2Err{detail});
}

/// Return t when sid is a stream this client never sent (or an even server-initiated ID).
// local
[[nodiscard]] bool cli_idle_p(H2CliState cs, int64_t sid) {
  return (((sid & int64_t{1}) == int64_t{0}) || (sid > cs.last_sent));
}

/// HEAD, 204 and 304 cannot carry content, regardless of their advertised length.
// local
[[nodiscard]] bool cli_bodyless_p(H2CliStream st) {
  return (al_equal(st.method, "HEAD") || (st.status == int64_t{204}) || (st.status == int64_t{304}));
}

/// Only responses that can carry content must match a declared length.
// local
[[nodiscard]] bool cli_clen_enforced(H2CliStream st) {
  return ((!cli_bodyless_p(st)) && (st.clen >= int64_t{0}));
}

/// Finish stream sid with H2Ok after verifying the received body against content-length.
/// Cancel any still-open upload on sid (e.g. early trailers-only rejection) so the writer drops it.
// local
// effects: !actors
[[nodiscard]] H2CliState cli_complete(H2CliState cs, int64_t sid, H2CliStream st, std::unordered_map<std::string, std::string> trailers) {
  if (cli_clen_enforced(st) && (!(st.clen == st.recv_bytes))) {
    return cli_stream_error(cs, sid, int64_t{1}, "content-length mismatch");
  } else {
    (void)(al_send(cs.writer, h2wresetifopen(sid, int64_t{8})));
    return cli_stream_done(
      cs,
      sid,
      H2Ok{st.status, st.headers, al_bytes_concat(al_reverse(st.body_chunks)), sid, trailers}
    );
  }
}

/// Handle the response HEADERS block: validate pseudo-headers, skip interim 1xx, and complete or record it.
// local
// effects: !actors
[[nodiscard]] H2CliState cli_on_response_headers(H2CliState cs, int64_t sid, H2CliStream st, std::vector<std::pair<std::string, std::string>> pairs, bool es) {
  const auto ph = parse_header_block(pairs, int64_t{1});
  const auto status = h2parsedheaders_status(ph);
  if (!(al_equal(h2parsedheaders_err(ph), ""))) {
    return cli_stream_error(
      cs,
      sid,
      int64_t{1},
      al_cat("malformed response headers: ", h2parsedheaders_err(ph))
    );
  } else if (status < int64_t{200}) {
    if (es || (status == int64_t{101})) {
      return cli_stream_error(cs, sid, int64_t{1}, "invalid interim response");
    } else if (st.interim >= int64_t{8}) {
      return cli_stream_error(cs, sid, int64_t{11}, "too many interim responses");
    } else {
      return h2clistate_with_streams(
        cs,
        al_put(cs.streams, sid, h2clistream_with_interim(st, al_fx_add(st.interim, int64_t{1})))
      );
    }
  } else {
    const auto st1 = make_h2clistream(
      st.reply_to,
      st.method,
      status,
      h2parsedheaders_headers(ph),
      st.body_chunks,
      st.recv_bytes,
      h2parsedheaders_clen(ph),
      st.recv_win,
      st.recv_consumed,
      true,
      st.interim
    );
    if (es) {
      return cli_complete(cs, sid, st1, {});
    } else {
      return h2clistate_with_streams(cs, al_put(cs.streams, sid, st1));
    }
  }
}

/// Handle trailing HEADERS: they must end the stream and hold no pseudo-headers.
// local
// effects: !actors
[[nodiscard]] H2CliState cli_on_trailers(H2CliState cs, int64_t sid, H2CliStream st, std::vector<std::pair<std::string, std::string>> pairs, bool es) {
  const auto ph = parse_header_block(pairs, int64_t{2});
  if (!es) {
    return cli_stream_error(cs, sid, int64_t{1}, "trailers without END_STREAM");
  } else if (!(al_equal(h2parsedheaders_err(ph), ""))) {
    return cli_stream_error(
      cs,
      sid,
      int64_t{1},
      al_cat("malformed trailers: ", h2parsedheaders_err(ph))
    );
  } else {
    return cli_complete(cs, sid, st, h2parsedheaders_headers(ph));
  }
}

/// Decode a complete client header block (HPACK state stays in sync for closed streams too).
// local
// effects: !actors
[[nodiscard]] std::optional<H2CliState> cli_finish_headers(H2CliState cs, int64_t sid, std::string hblock, bool es) {
  (void)(hp::hpack_decode_block(cs.hpack, hblock));
  if (false) {
    return cli_fatal(cs, int64_t{9}, detail);
  }
  if (false) {
    const auto cs1 = h2clistate_with_hpack(cs, hpack1);
    if (!(al_has(cs1.streams, sid))) {
      return cs1;
    } else {
      const auto st = al_get(cs1.streams, sid);
      if (al_truthy(st.headers_done)) {
        return cli_on_trailers(cs1, sid, st, pairs, es);
      } else {
        return cli_on_response_headers(cs1, sid, st, pairs, es);
      }
    }
  }
  return std::nullopt;
}

/// Clear any pending CONTINUATION accumulation.
// local
[[nodiscard]] H2CliState cli_clear_cont(H2CliState cs) {
  return h2clistate_with_cont_es(
    h2clistate_with_cont_chunks(h2clistate_with_cont_sid(cs, int64_t{0}), nullptr),
    nullptr
  );
}

/// Handle a CONTINUATION frame while a header block is open on cont-sid.
// local
// effects: !actors
[[nodiscard]] std::optional<H2CliState> cli_on_continuation(H2CliState cs, H2Frame frame) {
  const auto cont_sid = cs.cont_sid;
  if ((!(h2frame_ftype(frame) == int64_t{9})) || (!(h2frame_stream_id(frame) == cont_sid))) {
    return cli_fatal(cs, int64_t{1}, "expected CONTINUATION frame");
  } else {
    const auto chunks1 = al_cons(h2frame_payload(frame), cs.cont_chunks);
    const auto eh = (!((h2frame_flags(frame) & int64_t{4}) == int64_t{0}));
    if (al_truthy(header_block_too_big(chunks1))) {
      return cli_fatal(cs, int64_t{11}, "header block too large");
    } else if (!al_truthy(eh)) {
      return h2clistate_with_cont_chunks(cs, chunks1);
    } else {
      return cli_finish_headers(
        cli_clear_cont(cs),
        cont_sid,
        al_bytes_concat(al_reverse(chunks1)),
        al_truthy(cs.cont_es)
      );
    }
  }
}

/// Handle DATA: enforce flow control, frame order, body rules and length, and complete on END_STREAM.
// local
// effects: !actors
[[nodiscard]] std::optional<H2CliState> cli_on_data(H2CliState cs, H2Frame frame) {
  const auto sid = h2frame_stream_id(frame);
  const auto flags = h2frame_flags(frame);
  const auto payload = h2frame_payload(frame);
  const auto flen = al_len(payload);
  const auto writer = cs.writer;
  const auto conn_win = cs.conn_win;
  if (flen > conn_win) {
    return cli_fatal(cs, int64_t{3}, "connection receive window exceeded");
  } else {
    const auto cwin1 = al_fx_sub(conn_win, flen);
    const auto ccons1 = al_fx_add(cs.conn_consumed, flen);
    const auto upd_c = (ccons1 >= int64_t{16384});
    const auto cs1 = h2clistate_with_conn_consumed(
      h2clistate_with_conn_win(
        cs,
        al_if(al_truthy(upd_c), [&]() { return al_fx_add(cwin1, ccons1); }, [&]() { return cwin1; })
      ),
      al_if(al_truthy(upd_c), [&]() { return int64_t{0}; }, [&]() { return ccons1; })
    );
    if (al_truthy(upd_c)) {
      (void)(al_send(writer, h2wsendraw(acr_h2_frame_window_update(int64_t{0}, ccons1))));
    }
    if (cli_idle_p(cs1, sid)) {
      return cli_fatal(cs1, int64_t{1}, "DATA on idle stream");
    } else if (!(al_has(cs1.streams, sid))) {
      return cs1;
    } else {
      const auto st = al_get(cs1.streams, sid);
      const auto data = hp::strip_data_padding(flags, payload);
      const auto nbytes = al_fx_add(st.recv_bytes, al_len(data));
      const auto es = (!((flags & int64_t{1}) == int64_t{0}));
      const auto chunks1 = al_if((al_len(data) == int64_t{0}), [&]() { return st.body_chunks; }, [&]() { return al_cons(data, st.body_chunks); });
      const auto swin1 = al_fx_sub(st.recv_win, flen);
      const auto scons1 = al_fx_add(st.recv_consumed, flen);
      const auto upd_s = ((!al_truthy(es)) && (scons1 >= int64_t{16384}));
      const auto st1 = make_h2clistream(
        st.reply_to,
        st.method,
        st.status,
        st.headers,
        chunks1,
        nbytes,
        st.clen,
        al_if(al_truthy(upd_s), [&]() { return al_fx_add(swin1, scons1); }, [&]() { return swin1; }),
        al_if(al_truthy(upd_s), [&]() { return int64_t{0}; }, [&]() { return scons1; }),
        true,
        st.interim
      );
      if (!al_truthy(st.headers_done)) {
        return cli_stream_error(cs1, sid, int64_t{1}, "DATA before response HEADERS");
      } else if (flen > st.recv_win) {
        return cli_stream_error(cs1, sid, int64_t{3}, "stream flow control error");
      } else if ((al_len(data) > int64_t{0}) && cli_bodyless_p(st)) {
        return cli_stream_error(cs1, sid, int64_t{1}, "DATA on bodyless response");
      } else if (nbytes > cs1.max_body) {
        return cli_stream_error(cs1, sid, int64_t{8}, "response body exceeds max-body");
      } else if (cli_clen_enforced(st) && (nbytes > st.clen)) {
        return cli_stream_error(cs1, sid, int64_t{1}, "content-length mismatch");
      } else if (al_truthy(es)) {
        return cli_complete(cs1, sid, st1, {});
      } else {
        if (al_truthy(upd_s)) {
          (void)(al_send(writer, h2wsendraw(acr_h2_frame_window_update(sid, scons1))));
        }
        return h2clistate_with_streams(cs1, al_put(cs1.streams, sid, st1));
      }
    }
  }
}

/// Handle a non-ACK SETTINGS frame from the server, including SETTINGS_MAX_CONCURRENT_STREAMS.
// local
// effects: !actors
[[nodiscard]] std::optional<H2CliState> cli_on_settings(H2CliState cs, std::string payload) {
  const auto ht0 = cs.peer_hdr_tbl;
  const auto iw0 = cs.peer_init_win;
  const auto sv = hp::parse_settings_for_role(
    payload,
    int64_t{0},
    al_len(payload),
    hp::make_h2settingsvals(
      true,
      int64_t{0},
      ht0,
      iw0,
      cs.peer_max_frame,
      cs.peer_max_streams,
      ht0,
      iw0
    ),
    true
  );
  if (!al_truthy(hp::h2settingsvals_ok(sv))) {
    return cli_fatal(cs, hp::h2settingsvals_err_code(sv), "invalid peer SETTINGS");
  } else {
    [[maybe_unused]] const auto _x_xar_t18_tmp933 = cli_ctl_reserve(cs);
    if (al_is_null(_x_xar_t18_tmp933)) {
      return std::nullopt;
    } else {
      const auto acked = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
      const auto writer = acked.writer;
      (void)(al_send(writer, h2wpeersettings(
        hp::h2settingsvals_max_frame(sv),
        hp::h2settingsvals_init_win(sv),
        hp::h2settingsvals_hdr_tbl(sv),
        hp::h2settingsvals_min_hdr_tbl(sv),
        hp::h2settingsvals_peak_init_win(sv)
      )));
      (void)(cli_ctl_emit(acked, acr_h2_frame_settings_ack()));
      return cli_dispatch(
        h2clistate_with_got_settings(
          h2clistate_with_peer_max_streams(
            h2clistate_with_peer_hdr_tbl(
              h2clistate_with_peer_init_win(
                h2clistate_with_peer_max_frame(acked, hp::h2settingsvals_max_frame(sv)),
                hp::h2settingsvals_init_win(sv)
              ),
              hp::h2settingsvals_hdr_tbl(sv)
            ),
            hp::h2settingsvals_max_streams(sv)
          ),
          true
        )
      );
    }
  }
}

/// Fail streams above last-sid on GOAWAY, cancelling their outbound uploads in the writer.
// local
// effects: !actors
[[nodiscard]] H2CliState fail_streams_after_goaway(H2CliState cs, std::vector<int64_t> ks, int64_t last_sid, H2Result res) {
  if (al_list_empty(ks)) {
    return cs;
  } else {
    const auto sid = al_head(ks);
    if (sid > last_sid) {
      const auto st = al_get(cs.streams, sid);
      (void)(al_send(cs.writer, h2wcancelstream(sid)));
      (void)(al_send(st.reply_to, H2StreamDone{al_self(), sid, res}));
      return fail_streams_after_goaway(
        h2clistate_with_streams(cs, al_del(cs.streams, sid)),
        al_tail(ks),
        last_sid,
        res
      );
    } else {
      return fail_streams_after_goaway(cs, al_tail(ks), last_sid, res);
    }
  }
}

/// Handle a GOAWAY frame: unprocessed streams and every queued request fail; no new streams open.
// local
// effects: !actors
[[nodiscard]] H2CliState cli_on_goaway(H2CliState cs, std::string payload) {
  const auto lsid = hp::read_u31_be(payload, int64_t{0});
  const auto ecode = hp::read_u32_be(payload, int64_t{4});
  const auto dbg = al_if((al_len(payload) > int64_t{8}), [&]() { return al_sub(payload, int64_t{8}, al_len(payload)); }, [&]() { return ""; });
  const auto res = H2GoAwayErr{lsid, ecode, dbg};
  const auto cs1 = fail_streams_after_goaway(cs, al_map_keys(cs.streams), lsid, res);
  (void)(fail_cli_queue(cs1.queue, al_self(), res));
  return h2clistate_with_goaway_recvd(h2clistate_with_queue(cs1, nullptr), true);
}

/// Handle a PING frame: answer pings under bounded control credit and resolve the matching waiter of
/// a PING ACK.
// local
// effects: !actors
[[nodiscard]] std::optional<H2CliState> cli_on_ping(H2CliState cs, int64_t flags, std::string payload) {
  const auto pings = cs.pings;
  if ((flags & int64_t{1}) == int64_t{0}) {
    return cli_send_ctl(cs, acr_h2_frame_ping(payload, true));
  } else if (!(al_has(pings, payload))) {
    return cs;
  } else {
    const auto w = al_get(pings, payload);
    {
      [[maybe_unused]] const auto _x_xar_t18_tmp933 = w.reply_to;
      if (al_is_null(_x_xar_t18_tmp933)) {
        (void)(nullptr);
      } else {
        const auto rt = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
        (void)(al_send(rt, H2PingAns{al_self(), w.token, payload}));
      }
    }
    return h2clistate_with_pings(cs, al_del(pings, payload));
  }
}

/// Dispatch one validated incoming frame on a client connection; nil ends the connection.
// local
// effects: !actors
[[nodiscard]] std::optional<H2CliState> cli_on_frame(H2CliState cs, H2Frame frame) {
  const auto ftype = h2frame_ftype(frame);
  const auto flags = h2frame_flags(frame);
  const auto sid = h2frame_stream_id(frame);
  const auto payload = h2frame_payload(frame);
  const auto writer = cs.writer;
  if (cs.cont_sid > int64_t{0}) {
    return cli_on_continuation(cs, frame);
  } else if ((!al_truthy(cs.got_settings)) &&
    (!((ftype == int64_t{4}) && ((flags & int64_t{1}) == int64_t{0})))) {
    return cli_fatal(cs, int64_t{1}, "first server frame must be SETTINGS");
  } else if (ftype == int64_t{9}) {
    return cli_fatal(cs, int64_t{1}, "unexpected CONTINUATION frame");
  } else if (ftype == int64_t{4}) {
    if (!((flags & int64_t{1}) == int64_t{0})) {
      return cs;
    } else {
      return cli_on_settings(cs, payload);
    }
  } else if (ftype == int64_t{6}) {
    return cli_on_ping(cs, flags, payload);
  } else if (ftype == int64_t{8}) {
    if ((!(sid == int64_t{0})) && cli_idle_p(cs, sid)) {
      return cli_fatal(cs, int64_t{1}, "WINDOW_UPDATE on idle stream");
    } else {
      (void)(al_send(writer, h2wwindowupdate(sid, hp::read_u31_be(payload, int64_t{0}))));
      return cs;
    }
  } else if (ftype == int64_t{3}) {
    if (cli_idle_p(cs, sid)) {
      return cli_fatal(cs, int64_t{1}, "RST_STREAM on idle stream");
    } else if (al_has(cs.streams, sid)) {
      (void)(al_send(writer, h2wcancelstream(sid)));
      return cli_stream_done(cs, sid, H2StreamReset{sid, hp::read_u32_be(payload, int64_t{0})});
    } else {
      return cs;
    }
  } else if (ftype == int64_t{7}) {
    return cli_on_goaway(cs, payload);
  } else if (ftype == int64_t{5}) {
    return cli_fatal(cs, int64_t{1}, "PUSH_PROMISE received with ENABLE_PUSH=0");
  } else if (ftype == int64_t{1}) {
    if (cli_idle_p(cs, sid)) {
      return cli_fatal(cs, int64_t{1}, "HEADERS on idle stream");
    } else {
      const auto frag = hp::strip_headers_envelope(flags, payload);
      const auto es = (!((flags & int64_t{1}) == int64_t{0}));
      const auto eh = (!((flags & int64_t{4}) == int64_t{0}));
      if (!al_truthy(eh)) {
        return h2clistate_with_cont_es(
          h2clistate_with_cont_chunks(h2clistate_with_cont_sid(cs, sid), al_list(frag)),
          es
        );
      } else {
        return cli_finish_headers(cs, sid, frag, al_truthy(es));
      }
    }
  } else if (ftype == int64_t{0}) {
    return cli_on_data(cs, frame);
  } else {
    return cs;
  }
}

/// Queue a new request with the next stream ID (sent as soon as a concurrency slot is free).
// local
// effects: !actors
[[nodiscard]] H2CliState cli_on_req(H2CliState cs, AlPid<H2ClientReply> reply_to, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body) {
  const auto sid = cs.next_sid;
  const auto cself = al_self();
  if (al_truthy(cs.goaway_recvd) ||
    (sid > int64_t{2147483647}) ||
    (al_len(cs.queue) >= int64_t{4096})) {
    (void)(al_send(reply_to, H2StreamStarted{cself, int64_t{-1}}));
    return cs;
  } else {
    (void)(al_send(reply_to, H2StreamStarted{cself, sid}));
    return cli_dispatch(
      h2clistate_with_next_sid(
        h2clistate_with_queue(
          cs,
          al_append(cs.queue, al_list(make_h2cliqueued(sid, reply_to, method, path, headers, body)))
        ),
        al_fx_add(sid, int64_t{2})
      )
    );
  }
}

/// Return t when q holds a queued request for sid.
// local
[[nodiscard]] bool cli_queue_has(std::vector<H2CliQueued> q, int64_t sid) {
  if (al_list_empty(q)) {
    return false;
  } else if (al_head(q).sid == sid) {
    return true;
  } else {
    return cli_queue_has(al_tail(q), sid);
  }
}

/// Remove the queued request for sid from q.
// local
[[nodiscard]] std::vector<H2CliQueued> cli_queue_remove(std::vector<H2CliQueued> q, int64_t sid, std::vector<H2CliQueued> acc) {
  if (al_list_empty(q)) {
    return al_reverse(acc);
  } else if (al_head(q).sid == sid) {
    return cli_queue_remove(al_tail(q), sid, acc);
  } else {
    return cli_queue_remove(al_tail(q), sid, al_cons(al_head(q), acc));
  }
}

/// Cancel stream sid locally: RST_STREAM an open stream, or drop a queued (never sent) request.
// local
// effects: !actors
[[nodiscard]] H2CliState cli_cancel_stream(H2CliState cs, int64_t sid, int64_t err_code) {
  if (al_has(cs.streams, sid)) {
    (void)(al_send(cs.writer, h2wcancelandreset(sid, err_code)));
    return cli_dispatch(h2clistate_with_streams(cs, al_del(cs.streams, sid)));
  } else {
    return h2clistate_with_queue(cs, cli_queue_remove(cs.queue, sid, {}));
  }
}

/// Find the payload key of the oldest stale (timed-out, reply-to=nil) PING entry, or nil if none.
// local
[[nodiscard]] std::optional<std::string> cli_oldest_stale_ping(std::unordered_map<std::string, H2PingWait> pings, std::vector<std::string> ks, std::optional<std::string> best_k, int64_t best_tok) {
  if (al_list_empty(ks)) {
    return best_k;
  } else {
    const auto k = al_head(ks);
    const auto w = al_get(pings, k);
    const auto tok = w.token;
    if (al_is_null(w.reply_to) && (al_is_null(best_k) || (tok < best_tok))) {
      return cli_oldest_stale_ping(pings, al_tail(ks), k, tok);
    } else {
      return cli_oldest_stale_ping(pings, al_tail(ks), best_k, best_tok);
    }
  }
}

/// Register a PING waiter; refuses any payload already in the 64-slot table (live or stale) to
/// prevent ACK aliasing, and refuses when all 64 slots hold live waiters. When full for a distinct
/// fresh payload, evicts the oldest stale timed-out entry so transient timeouts cannot wedge PINGs.
// local
// effects: !actors
[[nodiscard]] H2CliState cli_on_ping_req(H2CliState cs, AlPid<H2ClientReply> reply_to, std::string opaque8) {
  const auto pings0 = cs.pings;
  const auto cself = al_self();
  const auto tok = cs.ping_seq;
  const auto evict = al_if(((!(al_has(pings0, opaque8))) && (al_len(pings0) >= int64_t{64})), [&]() { return cli_oldest_stale_ping(pings0, al_map_keys(pings0), std::nullopt, int64_t{0}); }, [&]() { return nullptr; });
  const auto pings = al_if(al_is_null(evict), [&]() { return pings0; }, [&]() { return al_del(pings0, evict); });
  if (al_has(pings, opaque8) || (al_len(pings) >= int64_t{64})) {
    (void)(al_send(reply_to, H2PingStarted{cself, int64_t{-1}}));
    return cs;
  } else {
    (void)(al_send(cs.writer, h2wsendraw(acr_h2_frame_ping(opaque8, false))));
    (void)(al_send(reply_to, H2PingStarted{cself, tok}));
    return h2clistate_with_ping_seq(
      h2clistate_with_pings(cs, al_put(pings, opaque8, make_h2pingwait(tok, reply_to))),
      al_fx_add(tok, int64_t{1})
    );
  }
}

/// Mark the waiter holding token as stale so its late ACK is absorbed without answering anyone.
// local
[[nodiscard]] std::unordered_map<std::string, H2PingWait> cli_ping_cancel_loop(std::unordered_map<std::string, H2PingWait> pings, std::vector<std::string> ks, int64_t tok) {
  if (al_list_empty(ks)) {
    return pings;
  } else {
    const auto w = al_get(pings, al_head(ks));
    if (w.token == tok) {
      return al_put(pings, al_head(ks), make_h2pingwait(tok, nullptr));
    } else {
      return cli_ping_cancel_loop(pings, al_tail(ks), tok);
    }
  }
}

/// Client connection coordinator loop: multiplexes streams, flow control, PING, RST_STREAM, and GOAWAY.
// local
// effects: !actors
[[nodiscard]] AlSym h2_cli_coord_loop(H2CliState cs) {
  const auto cself = al_self();
  const auto writer = cs.writer;
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<H2CliReq>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto method = xar_v->method;
    const auto path = xar_v->path;
    const auto headers = xar_v->headers;
    const auto body = xar_v->body;
    return h2_cli_coord_loop(cli_on_req(cs, reply_to, method, path, headers, body));
  }
  if (const auto* xar_v = al_get_if<H2CliPing>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto opaque8 = xar_v->opaque8;
    return h2_cli_coord_loop(cli_on_ping_req(cs, reply_to, opaque8));
  }
  if (const auto* xar_v = al_get_if<H2CliPingCancel>(xar_msg)) {
    const auto tok = xar_v->token;
    const auto pings = cs.pings;
    return h2_cli_coord_loop(h2clistate_with_pings(cs, cli_ping_cancel_loop(pings, al_map_keys(pings), tok)));
  }
  if (const auto* xar_v = al_get_if<H2CliReset>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto sid = xar_v->sid;
    const auto err_code = xar_v->err_code;
    const auto known = (al_has(cs.streams, sid) || cli_queue_has(cs.queue, sid));
    (void)(al_send(reply_to, H2ResetAns{cself, al_truthy(known)}));
    return h2_cli_coord_loop(cli_cancel_stream(cs, sid, err_code));
  }
  if (const auto* xar_v = al_get_if<H2CliCancel>(xar_msg)) {
    const auto sid = xar_v->sid;
    return h2_cli_coord_loop(cli_cancel_stream(cs, sid, int64_t{8}));
  }
  if (const auto* xar_v = al_get_if<H2CliWriterEv>(xar_msg)) {
    const auto sid = xar_v->sid;
    const auto kind = xar_v->kind;
    if ((kind == int64_t{1}) && al_has(cs.streams, sid)) {
      return h2_cli_coord_loop(cli_stream_done(cs, sid, H2StreamReset{sid, int64_t{3}}));
    } else {
      return h2_cli_coord_loop(cs);
    }
  }
  if (const auto* xar_v = al_get_if<H2CliCtlAck>(xar_msg)) {
    (void)xar_v;
    return h2_cli_coord_loop(
      h2clistate_with_ctl_pending(
        cs,
        hp::fx_max(int64_t{0}, al_fx_sub(cs.ctl_pending, int64_t{1}))
      )
    );
  }
  if (const auto* xar_v = al_get_if<H2CliClose>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    (void)(al_monitor(writer));
    (void)(al_send(writer, h2wgoawayandclose(int64_t{0}, int64_t{0}, "client close", nullptr)));
    const auto closed_ok = [&]() -> AlVal {
      const auto xar_msg_2 = al_recv_timeout(int64_t{2000}); // recv-match
      if (al_is_null(xar_msg_2)) {
        return nullptr;
      } else {
        const auto xar_m = al_at_c<1>(xar_msg_2);
        if (al_is_pair(xar_m) &&
          al_eq(al_head(xar_m), al_sym("down")) &&
          (al_is_pair(al_tail(xar_m)) &&
            (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
          const auto p = al_head(al_tail(xar_m));
          if (al_equal(p, writer)) {
            return true;
          }
        }
        return nullptr;
      }
    }();
    (void)(cli_wake_reader(cs));
    (void)(cli_fail_everything(cs, H2Err{"client closed"}));
    (void)(al_send(reply_to, H2CloseAns{cself, al_truthy(closed_ok)}));
    return al_sym("closed");
  }
  if (const auto* xar_v = al_get_if<H2CliInEof>(xar_msg)) {
    (void)xar_v;
    (void)(al_send(writer, h2wstop(nullptr)));
    (void)(cli_wake_reader(cs));
    (void)(cli_fail_everything(cs, H2Err{"connection closed"}));
    return al_sym("eof");
  }
  if (const auto* xar_v = al_get_if<H2CliInErr>(xar_msg)) {
    const auto code = xar_v->code;
    const auto detail = xar_v->detail;
    (void)(al_send(writer, h2wgoawayandclose(int64_t{0}, code, detail, nullptr)));
    (void)(cli_wake_reader(cs));
    (void)(cli_fail_everything(cs, H2Err{detail}));
    return al_sym("proto-err");
  }
  if (const auto* xar_v = al_get_if<H2CliInFrame>(xar_msg)) {
    const auto frame = xar_v->frame;
    [[maybe_unused]] const auto _x_xar_t18_tmp933 = cli_on_frame(cs, frame);
    if (al_is_null(_x_xar_t18_tmp933)) {
      return al_sym("closed");
    } else {
      const auto r = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
      return h2_cli_coord_loop(cli_grant_credit(r));
    }
  }
  return {};
}

/// Establish an HTTP/2 client connection over a transport with an explicit response body bound;
/// the coordinator owns its writer (to receive stream lifecycle events) and reader.
// effects: (!io !actors)
[[nodiscard]] std::optional<H2Client> acr_h2_connect_transport_opts(H2Transport tr, std::string authority, std::string scheme, int64_t max_body) {
  const auto init_wire = al_cat(acr_h2_preface(), acr_h2_frame_settings(
    std::vector<std::pair<int64_t, int64_t>>{
      al_cons(int64_t{2}, int64_t{0}),
      al_cons(int64_t{4}, int64_t{65535}),
      al_cons(int64_t{5}, int64_t{16384}),
      al_cons(int64_t{6}, acr_h2_max_header_list()),
    }
  ));
  const auto ok = transport_write_all(tr, init_wire, int64_t{10000});
  if (!al_truthy(ok)) {
    (void)(transport_close(tr, int64_t{5000}));
    return std::nullopt;
  } else {
    const auto coord = al_spawn([=]() -> AlVal {
      const auto cself = al_self();
      const auto writer = al_spawn([=]() -> AlVal {
        return h2_writer_loop(
          make_h2wstate(
            tr,
            acr_h2_hpack_new(int64_t{4096}),
            int64_t{65535},
            int64_t{65535},
            int64_t{16384},
            AlMap{},
            nullptr,
            nullptr,
            nullptr,
            cself,
            outbuf_new(),
            nullptr
          )
        );
      }, nullptr);
      const AlPid<H2readermsg> reader = al_spawn([=]() -> AlVal {
        (void)(transport_watch(tr));
        return h2_cli_reader_loop(tr, "", int64_t{0}, int64_t{16384}, cself, acr_h2_reader_window());
      }, nullptr);
      return h2_cli_coord_loop(
        make_h2clistate(
          writer,
          reader,
          authority,
          scheme,
          int64_t{1},
          int64_t{0},
          acr_h2_hpack_new(int64_t{4096}),
          AlMap{},
          nullptr,
          AlMap{},
          int64_t{0},
          int64_t{0},
          nullptr,
          nullptr,
          int64_t{65535},
          int64_t{0},
          int64_t{65535},
          int64_t{16384},
          int64_t{4096},
          int64_t{2147483647},
          nullptr,
          nullptr,
          max_body,
          int64_t{0},
          int64_t{0},
          int64_t{0}
        )
      );
    }, nullptr);
    return make_h2client(coord, authority, scheme);
  }
}

/// Establish an HTTP/2 client connection over an existing pluggable H2Transport (h2c or TLS ALPN h2).
// effects: (!io !actors)
[[nodiscard]] std::optional<H2Client> acr_h2_connect_transport(H2Transport tr, std::string authority, std::string scheme) {
  return acr_h2_connect_transport_opts(tr, authority, scheme, acr_h2_default_max_body());
}

/// Connect a cleartext HTTP/2 (h2c) client to host:port with an explicit response body bound.
// effects: (!io !actors)
[[nodiscard]] std::optional<H2Client> acr_h2_connect_opts(std::string host, int64_t port, int64_t max_body) {
  [[maybe_unused]] const auto _x_xar_t18_tmp933 = net::acr_tcp_connect_opt(host, port, int64_t{10000});
  if (al_is_null(_x_xar_t18_tmp933)) {
    return std::nullopt;
  } else {
    const auto fd = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp933);
    return acr_h2_connect_transport_opts(
      acr_h2_tcp_transport(fd),
      al_cat(host, ":", al_str(port)),
      "http",
      max_body
    );
  }
}

/// Connect a cleartext HTTP/2 (h2c) client to host:port over ACR non-blocking TCP.
// effects: (!io !actors)
[[nodiscard]] std::optional<H2Client> acr_h2_connect(std::string host, int64_t port) {
  return acr_h2_connect_opts(host, port, acr_h2_default_max_body());
}

/// Emit one liveness-sliced coordinator await helper (zero leaked monitors, drains final reply on exit).
// macro
[[nodiscard]] AlVal def_h2_coord_await(auto name, auto extra_params, auto extra_args, auto ret_ty, auto pat, auto guard, auto ok_expr, auto dead_expr, auto tmo_expr) {
  return al_quasiquote(sexp(
    al_sym("def-"),
    al_unquote(name),
    sexp(
      sexp(al_sym("coord"), sexp(al_sym("pid"), al_sym("h2clientcmd"))),
      al_unquote_splice(extra_params),
      sexp(al_sym("slice"), al_sym("i64")),
      sexp(al_sym("rem"), al_sym("i64"))
    ),
    al_sym("->"),
    al_unquote(ret_ty),
    al_sym("!actors"),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("w"),
          sexp(
            al_sym("cond"),
            sexp(sexp(al_sym("fx<="), al_sym("rem"), int64_t{0}), int64_t{0}),
            sexp(sexp(al_sym("fx<"), al_sym("rem"), al_sym("slice")), al_sym("rem")),
            sexp(true, al_sym("slice"))
          )
        ),
        sexp(
          al_sym("got"),
          sexp(
            al_sym("recv-match"),
            sexp(
              al_unquote(pat),
              al_sym(":when"),
              al_unquote(guard),
              sexp(al_sym("cons"), true, al_unquote(ok_expr))
            ),
            sexp(
              sexp(al_sym(":after"), al_sym("w")),
              sexp(al_sym("cons"), nullptr, al_unquote(tmo_expr))
            )
          )
        )
      ),
      sexp(
        al_sym("cond"),
        sexp(sexp(al_sym("car"), al_sym("got")), sexp(al_sym("cdr"), al_sym("got"))),
        sexp(
          sexp(al_sym("fx<="), sexp(al_sym("fx-"), al_sym("rem"), al_sym("w")), int64_t{0}),
          al_unquote(tmo_expr)
        ),
        sexp(
          sexp(al_sym("__acr_rt_pid_alive"), al_sym("coord")),
          sexp(
            al_unquote(name),
            al_sym("coord"),
            al_unquote_splice(extra_args),
            sexp(
              al_sym("if"),
              sexp(al_sym("fx<"), al_sym("slice"), int64_t{250}),
              sexp(al_sym("fx*"), al_sym("slice"), int64_t{2}),
              int64_t{500}
            ),
            sexp(al_sym("fx-"), al_sym("rem"), al_sym("w"))
          )
        ),
        sexp(
          true,
          sexp(
            al_sym("recv-match"),
            sexp(al_unquote(pat), al_sym(":when"), al_unquote(guard), al_unquote(ok_expr)),
            sexp(sexp(al_sym(":after"), int64_t{0}), al_unquote(dead_expr))
          )
        )
      )
    )
  ));
}

[[maybe_unused]] static const int xar_init_170 = []() -> int {
  (void)(def_h2_coord_await(
    h2_await_started,
    nullptr,
    nullptr,
    i64,
    H2StreamStarted{from, s},
    al_equal(from, coord),
    s,
    int64_t{-1},
    int64_t{-1}
  ));
  return 0;
}();

[[maybe_unused]] static const int xar_init_171 = []() -> int {
  (void)(def_h2_coord_await(
    h2_await_done,
    sid(i64)(),
    sid(),
    h2result,
    H2StreamDone{from, rsid, res},
    (al_equal(from, coord) && (rsid == sid)),
    res,
    H2Err{"connection closed"},
    H2Err{"request timeout"}
  ));
  return 0;
}();

[[maybe_unused]] static const int xar_init_172 = []() -> int {
  (void)(def_h2_coord_await(
    h2_await_reset,
    nullptr,
    nullptr,
    bool_,
    H2ResetAns{from, al_truthy(ok)},
    al_equal(from, coord),
    ok,
    nullptr,
    nullptr
  ));
  return 0;
}();

[[maybe_unused]] static const int xar_init_173 = []() -> int {
  (void)(def_h2_coord_await(
    h2_await_ping_tok,
    nullptr,
    nullptr,
    i64,
    H2PingStarted{from, tk},
    al_equal(from, coord),
    tk,
    int64_t{-1},
    int64_t{-1}
  ));
  return 0;
}();

[[maybe_unused]] static const int xar_init_174 = []() -> int {
  (void)(def_h2_coord_await(
    h2_await_ping_ans,
    tok(i64)(),
    tok(),
    _p(str),
    H2PingAns{from, tk, ans},
    (al_equal(from, coord) && (tk == tok)),
    ans,
    nullptr,
    nullptr
  ));
  return 0;
}();

/// Start an asynchronous HTTP/2 request on client, returning its H2StreamHandle (sid -1 if closed/timeout).
// effects: !actors
[[nodiscard]] H2StreamHandle acr_h2_request_async(H2Client client, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body) {
  return acr_h2_request_async_within(client, method, path, headers, body, int64_t{10000});
}

/// acr-h2-request-async waiting at most admit-ms for the stream ID; fast-fails immediately when coord is dead.
// effects: !actors
[[nodiscard]] H2StreamHandle acr_h2_request_async_within(H2Client client, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body, int64_t admit_ms) {
  const auto coord = client.coord;
  if (!_x_acr_rt_pid_alive(coord)) {
    return make_h2streamhandle(int64_t{-1}, coord);
  } else {
    (void)(al_send(coord, H2CliReq{al_self(), method, path, headers, body}));
    return make_h2streamhandle(
      h2_await_started(coord, int64_t{25}, hp::fx_max(admit_ms, int64_t{0})),
      coord
    );
  }
}

/// Wait up to timeout-ms for an asynchronous HTTP/2 stream handle to complete, fast-failing if coord dies.
// effects: !actors
[[nodiscard]] H2Result acr_h2_await(H2StreamHandle handle, int64_t timeout_ms) {
  const auto sid = handle.stream_id;
  const auto coord = handle.coord;
  if (sid < int64_t{0}) {
    return H2Err{"stream failed to start"};
  } else if (!_x_acr_rt_pid_alive(coord)) {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return H2Err{"connection closed"};
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<H2StreamDone>(xar_m)) {
        const auto from = xar_v->from;
        const auto rsid = xar_v->sid;
        const auto res = xar_v->res;
        if (al_equal(from, coord) && (rsid == sid)) {
          return res;
        }
      }
      return {};
    }
  } else {
    return h2_await_done(coord, sid, int64_t{25}, hp::fx_max(timeout_ms, int64_t{0}));
  }
}

/// Perform a synchronous request with a deadline; on timeout the stream is cancelled (RST_STREAM CANCEL or dequeued).
// effects: !actors
[[nodiscard]] H2Result acr_h2_request_timeout(H2Client client, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body, int64_t timeout_ms) {
  const auto h = acr_h2_request_async(client, method, path, headers, body);
  const auto r = acr_h2_await(h, timeout_ms);
  const auto xar_m = r;
  if (const auto* xar_v = al_get_if<H2Err>(xar_m)) {
    const auto d = xar_v->detail;
    if (al_equal(d, "request timeout") && (h.stream_id >= int64_t{0})) {
      (void)(al_send(h.coord, H2CliCancel{h.stream_id}));
    }
    return r;
  }
  return r;
}

/// Perform a synchronous HTTP/2 request on client (30 s deadline) and return its H2Result.
// effects: !actors
[[nodiscard]] H2Result acr_h2_request(H2Client client, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body) {
  return acr_h2_request_timeout(client, method, path, headers, body, int64_t{30000});
}

/// Cancel an active or queued client stream (RST_STREAM err-code); fast-fails immediately if coord is dead.
// effects: !actors
[[nodiscard]] bool acr_h2_reset_stream(H2Client client, int64_t stream_id, int64_t err_code) {
  const auto coord = client.coord;
  if (!_x_acr_rt_pid_alive(coord)) {
    return false;
  } else {
    (void)(al_send(coord, H2CliReset{al_self(), stream_id, err_code}));
    return al_truthy(h2_await_reset(coord, int64_t{25}, int64_t{5000}));
  }
}

/// Cancel a client stream like acr-h2-reset-stream with CANCEL (8) without waiting for an answer.
// effects: !actors
[[nodiscard]] bool acr_h2_cancel_stream(H2Client client, int64_t stream_id) {
  (void)(al_send(client.coord, H2CliCancel{stream_id}));
  return true;
}

/// Send an HTTP/2 PING with an 8-byte opaque payload and wait up to timeout-ms for its ACK; fast-fails if coord died.
// effects: !actors
[[nodiscard]] std::optional<std::string> acr_h2_ping(H2Client client, std::string opaque8, int64_t timeout_ms) {
  const auto coord = client.coord;
  if ((!(al_len(opaque8) == int64_t{8})) || (!_x_acr_rt_pid_alive(coord))) {
    return std::nullopt;
  } else {
    (void)(al_send(coord, H2CliPing{al_self(), opaque8}));
    const auto tok = h2_await_ping_tok(coord, int64_t{25}, int64_t{5000});
    if (tok < int64_t{0}) {
      return std::nullopt;
    } else {
      const auto ans = h2_await_ping_ans(coord, tok, int64_t{25}, hp::fx_max(timeout_ms, int64_t{0}));
      if (al_is_null(ans)) {
        (void)(al_send(coord, H2CliPingCancel{tok}));
        return std::nullopt;
      } else {
        return ans;
      }
    }
  }
}

/// Gracefully close an HTTP/2 client connection by sending GOAWAY(NO_ERROR) and closing transport.
// effects: !actors
[[nodiscard]] bool acr_h2_close(H2Client client) {
  const auto me = al_self();
  const auto coord = client.coord;
  if (!_x_acr_rt_pid_alive(coord)) {
    return false;
  } else {
    (void)(al_monitor(coord));
    (void)(al_send(coord, H2CliClose{me}));
    const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<H2CloseAns>(xar_m)) {
        const auto from = xar_v->from;
        const auto ok = xar_v->ok;
        if (al_equal(from, coord)) {
          {
            const auto xar_msg_2 = al_recv_timeout(int64_t{5000}); // recv-match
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
                if (al_equal(p, coord)) {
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
        if (al_equal(p, coord)) {
          return false;
        }
      }
      return false;
    }
  }
}

}  // namespace acr_h2

