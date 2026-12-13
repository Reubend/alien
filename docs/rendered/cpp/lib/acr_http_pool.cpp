// [Alien pure view (cpp) | 112 fns, 17 structs | 70 effectful]
// effects: spawn=4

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
template <typename T> inline bool al_is_vec(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.size(); x.data(); } && !std::is_same_v<D, std::string>) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_vec(*x);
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
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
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

namespace acr_http_pool {

struct PoolCheckout;
struct PoolWaitCancel;
struct PoolH1Opened;
struct PoolReleaseH1;
struct PoolH2Register;
struct PoolH2Done;
struct PoolStatsReq;
struct PoolClose;
using PoolCmd = std::variant<PoolCheckout, PoolWaitCancel, PoolH1Opened, PoolReleaseH1, PoolH2Register, PoolH2Done, PoolStatsReq, PoolClose>;

// export: httppoolopts, make-httppoolopts, httppoolopts-max-conns-per-origin, httppoolopts-max-idle-ms, httppoolopts-request-timeout-ms, httppoolopts-max-concurrent-streams, httppoolopts-tls-opts, httppoolresp, make-httppoolresp, httppoolresp-status, httppoolresp-headers, httppoolresp-body, httppoolresp-reused, httppoolresp-resumed, httppoolresp-protocol, httppoolstats, make-httppoolstats, httppoolstats-requests, httppoolstats-connects, httppoolstats-reuses, httppoolstats-stale-retries, httppoolstats-idle-evictions, httppoolstats-psk-resumptions, httppoolstats-psk-tickets-cached, httppoolstats-h2-conns-opened, httppoolstats-h2-streams-muxed, httppoolstats-idle-conns, httppoolstats-active-conns, httppool, httppooldial, make-httppooldial, httppooldial-dial-ip, httppooldial-authority, httppooldial-partition-key, httppooldial-tls-opts, httppooldial-max-response-bytes, http-pool-default-opts, http-pool-new, http-pool-request, http-pool-request-opts, http-pool-dial, http-pool-dial-error, http-pool-request-pinned, http-pool-stats, http-pool-close, httppoolreqopts, make-httppoolreqopts, httppoolreqopts-p, httppoolreqopts-deadline-ns, httppoolreqopts-max-header-bytes, httppoolreqopts-max-response-bytes, httppoolreqopts-no-reuse, http-pool-req-opts-default, httppoolrespex, make-httppoolrespex, httppoolrespex-p, httppoolrespex-status, httppoolrespex-header-list, httppoolrespex-head-bytes, httppoolrespex-body, httppoolerr, poolerrinvalid, poolerrtrust, poolerrconnect, poolerrtlsorconnect, poolerrreset0, poolerrreset, poolerrtimeout, poolerrheadtoolarge, poolerrbodytoolarge, poolerrprotocol, poolerrbusy, poolerrclosed, http-pool-request-pinned-ex

// namespace res = result  (import result)
// namespace net = acr_net  (import acr_net)
// namespace tls = acr_tls  (import acr_tls)
// namespace asn1 = acr_tls_asn1  (import acr_tls_asn1)
// namespace psk = acr_tls_psk  (import acr_tls_psk)
// namespace hp = acr_http_parse  (import acr_http_parse)
// namespace hc = acr_http_client  (import acr_http_client)
// namespace h2 = acr_h2  (import acr_h2)
// namespace gt = acr_grpc_tls  (import acr_grpc_tls)

/// Heterogeneous response map value type returned by acr_http_client readers.
using RespVal = AlVal /* int64_t | std::string | std::unordered_map<std::string, std::string> */;

/// Pool configuration bounds and default TLS client options.
struct HttpPoolOpts {
  int64_t max_conns_per_origin;
  int64_t max_idle_ms;
  int64_t request_timeout_ms;
  int64_t max_concurrent_streams;
  std::unordered_map<AlSym, std::string> tls_opts;
};

[[nodiscard]] inline HttpPoolOpts make_httppoolopts(int64_t max_conns_per_origin, int64_t max_idle_ms, int64_t request_timeout_ms, int64_t max_concurrent_streams, std::unordered_map<AlSym, std::string> tls_opts) {
  return HttpPoolOpts{std::move(max_conns_per_origin), std::move(max_idle_ms), std::move(request_timeout_ms), std::move(max_concurrent_streams), std::move(tls_opts)};
}

/// Strongly-typed pooled HTTP/HTTPS/H2 response with reuse, PSK resumption, and protocol telemetry.
struct HttpPoolResp {
  int64_t status;
  std::unordered_map<std::string, std::string> headers;
  std::string body;
  bool reused;
  bool resumed;
  std::string protocol;
};

[[nodiscard]] inline HttpPoolResp make_httppoolresp(int64_t status, std::unordered_map<std::string, std::string> headers, std::string body, bool reused, bool resumed, std::string protocol) {
  return HttpPoolResp{std::move(status), std::move(headers), std::move(body), std::move(reused), std::move(resumed), std::move(protocol)};
}

/// Opt-in pinned dial target: dial-ip (IPv4 literal) is dialed verbatim, authority ("host[:port]") is sent as
/// Host / :authority with its host as TLS SNI, partition-key isolates per top-level site, tls-opts overlays the
/// pool TLS options, and max-response-bytes > 0 caps the returned body (0 keeps the 16 MiB reader bound).
struct HttpPoolDial {
  std::string dial_ip;
  std::string authority;
  std::string partition_key;
  std::unordered_map<AlSym, std::string> tls_opts;
  int64_t max_response_bytes;
};

[[nodiscard]] inline HttpPoolDial make_httppooldial(std::string dial_ip, std::string authority, std::string partition_key, std::unordered_map<AlSym, std::string> tls_opts, int64_t max_response_bytes) {
  return HttpPoolDial{std::move(dial_ip), std::move(authority), std::move(partition_key), std::move(tls_opts), std::move(max_response_bytes)};
}

/// Aggregate runtime statistics snapshot returned by http-pool-stats.
struct HttpPoolStats {
  int64_t requests;
  int64_t connects;
  int64_t reuses;
  int64_t stale_retries;
  int64_t idle_evictions;
  int64_t psk_resumptions;
  int64_t psk_tickets_cached;
  int64_t h2_conns_opened;
  int64_t h2_streams_muxed;
  int64_t idle_conns;
  int64_t active_conns;
};

[[nodiscard]] inline HttpPoolStats make_httppoolstats(int64_t requests, int64_t connects, int64_t reuses, int64_t stale_retries, int64_t idle_evictions, int64_t psk_resumptions, int64_t psk_tickets_cached, int64_t h2_conns_opened, int64_t h2_streams_muxed, int64_t idle_conns, int64_t active_conns) {
  return HttpPoolStats{std::move(requests), std::move(connects), std::move(reuses), std::move(stale_retries), std::move(idle_evictions), std::move(psk_resumptions), std::move(psk_tickets_cached), std::move(h2_conns_opened), std::move(h2_streams_muxed), std::move(idle_conns), std::move(active_conns)};
}

/// Monotonic checkout token allocator messages.
struct TokVal {
  int64_t tok;
};

using TokReply = std::variant<TokVal>;

struct TokNext {
  AlPid<TokReply> reply_to;
};

struct TokStop {};

using TokCmd = std::variant<TokNext, TokStop>;

/// Opaque handle to an actor-supervised connection pool.
struct HttpPool {
  AlPid<AlBox<PoolCmd>> coord;
  AlPid<TokCmd> tok_gen;
  HttpPoolOpts opts;
};

[[nodiscard]] inline HttpPool make_httppool(AlPid<AlBox<PoolCmd>> coord, AlPid<TokCmd> tok_gen, HttpPoolOpts opts) {
  return HttpPool{std::move(coord), std::move(tok_gen), std::move(opts)};
}

/// One idle HTTP/1.1 or HTTPS connection awaiting reuse before its expiry deadline.
struct IdleTcp {
  int64_t fd;
  int64_t expires_ns;
};

struct IdleTls {
  tls::Tlsconnection conn;
  int64_t expires_ns;
};

using IdleConn = std::variant<IdleTcp, IdleTls>;

/// One active multiplexed HTTP/2 client connection for an h2c/h2 origin (draining stops new checkouts).
struct H2Slot {
  int64_t id;
  h2::H2client client;
  int64_t in_flight;
  int64_t last_used_ns;
  bool draining;
};

[[nodiscard]] inline H2Slot make_h2slot(int64_t id, h2::H2client client, int64_t in_flight, int64_t last_used_ns, bool draining) {
  return H2Slot{std::move(id), std::move(client), std::move(in_flight), std::move(last_used_ns), std::move(draining)};
}

/// A lease retains the generation-checked TCP handle, even as the borrower spends TLS epochs.
struct LeaseH1 {
  std::string origin;
  std::optional<int64_t> handle;
};

struct LeaseH2Conn {
  std::string origin;
};

struct LeaseH2Stream {
  std::string origin;
  int64_t slot_id;
};

using PoolLease = std::variant<LeaseH1, LeaseH2Conn, LeaseH2Stream>;

/// Replies sent from the pool coordinator to caller actors.
struct CheckoutTcp {
  int64_t tok;
  int64_t fd;
};

struct CheckoutTls {
  int64_t tok;
  tls::Tlsconnection conn;
  std::string ticket;
};

struct CheckoutFresh {
  int64_t tok;
  std::string ticket;
};

struct H1Opened {
  int64_t tok;
  std::optional<hp::Dlsrc> conn;
};

struct CheckoutH2Use {
  int64_t tok;
  int64_t slot_id;
  h2::H2client client;
  bool reused;
};

struct CheckoutH2Connect {
  int64_t tok;
  std::string ticket;
};

struct CheckoutDenied {
  int64_t tok;
  std::string reason;
};

struct PoolCancelAck {
  int64_t tok;
};

struct PoolStatsRes {
  int64_t tok;
  HttpPoolStats stats;
};

struct PoolAck {
  int64_t tok;
  bool ok;
};

using PoolReply = std::variant<CheckoutTcp, CheckoutTls, CheckoutFresh, H1Opened, CheckoutH2Use, CheckoutH2Connect, CheckoutDenied, PoolCancelAck, PoolStatsRes, PoolAck>;

/// Commands accepted by the pool coordinator actor.
struct PoolCheckout {
  std::string origin;
  bool h2_p;
  AlPid<PoolReply> reply_to;
  int64_t tok;
};

struct PoolWaitCancel {
  std::string origin;
  bool h2_p;
  AlPid<PoolReply> reply_to;
  int64_t tok;
};

struct PoolH1Opened {
  AlPid<PoolReply> holder;
  int64_t tok;
  std::optional<hp::Dlsrc> conn;
};

struct PoolReleaseH1 {
  std::string origin;
  std::optional<IdleConn> conn;
  bool connected;
  bool resumed;
  bool stale_retry;
  std::string ticket;
  AlPid<PoolReply> holder;
  int64_t tok;
};

struct PoolH2Register {
  std::string origin;
  std::optional<h2::H2client> client;
  bool resumed;
  std::string ticket;
  AlPid<PoolReply> reply_to;
  int64_t conn_tok;
  int64_t reg_tok;
};

struct PoolH2Done {
  std::string origin;
  int64_t slot_id;
  AlSym health;
  bool stale_retry;
  AlPid<PoolReply> holder;
  int64_t tok;
};

struct PoolStatsReq {
  AlPid<PoolReply> reply_to;
  int64_t tok;
};

struct PoolClose {
  AlPid<PoolReply> reply_to;
  int64_t tok;
};

/// Per-origin state: HTTP/1.1+HTTPS idle queue, active count, H2 slots, PSK ticket, and waiters.
struct OriginSt {
  std::vector<IdleConn> idle;
  int64_t active;
  std::vector<std::pair<AlPid<PoolReply>, int64_t>> waiters;
  std::vector<H2Slot> h2_slots;
  int64_t h2_connecting;
  std::vector<std::pair<AlPid<PoolReply>, int64_t>> h2_waiters;
  std::string ticket;
};

[[nodiscard]] inline OriginSt make_originst(std::vector<IdleConn> idle, int64_t active, std::vector<std::pair<AlPid<PoolReply>, int64_t>> waiters, std::vector<H2Slot> h2_slots, int64_t h2_connecting, std::vector<std::pair<AlPid<PoolReply>, int64_t>> h2_waiters, std::string ticket) {
  return OriginSt{std::move(idle), std::move(active), std::move(waiters), std::move(h2_slots), std::move(h2_connecting), std::move(h2_waiters), std::move(ticket)};
}

/// Complete pool coordinator state including active holder leases, monitored PIDs, and graceful-close drain state.
struct PoolSt {
  HttpPoolOpts opts;
  std::unordered_map<std::string, OriginSt> origins;
  std::unordered_map<AlPid<PoolReply>, std::unordered_map<int64_t, PoolLease>> leases;
  std::unordered_map<AlPid<PoolReply>, bool> monitored;
  bool closing;
  std::vector<std::pair<AlPid<PoolReply>, int64_t>> close_waiters;
  int64_t next_h2_id;
  int64_t requests;
  int64_t connects;
  int64_t reuses;
  int64_t stale_retries;
  int64_t idle_evictions;
  int64_t psk_resumptions;
  int64_t h2_conns_opened;
  int64_t h2_streams_muxed;
};

[[nodiscard]] inline PoolSt make_poolst(HttpPoolOpts opts, std::unordered_map<std::string, OriginSt> origins, std::unordered_map<AlPid<PoolReply>, std::unordered_map<int64_t, PoolLease>> leases, std::unordered_map<AlPid<PoolReply>, bool> monitored, bool closing, std::vector<std::pair<AlPid<PoolReply>, int64_t>> close_waiters, int64_t next_h2_id, int64_t requests, int64_t connects, int64_t reuses, int64_t stale_retries, int64_t idle_evictions, int64_t psk_resumptions, int64_t h2_conns_opened, int64_t h2_streams_muxed) {
  return PoolSt{std::move(opts), std::move(origins), std::move(leases), std::move(monitored), std::move(closing), std::move(close_waiters), std::move(next_h2_id), std::move(requests), std::move(connects), std::move(reuses), std::move(stale_retries), std::move(idle_evictions), std::move(psk_resumptions), std::move(h2_conns_opened), std::move(h2_streams_muxed)};
}

/// Options of http-pool-request-pinned-ex: absolute monotonic deadline (net/acr-monotonic-ns), wire head cap
/// (1..1 MiB, cumulative over interim heads), body cap (0 keeps 16 MiB) and no-reuse (fresh, closed after use).
struct HttpPoolReqOpts {
  int64_t deadline_ns;
  int64_t max_header_bytes;
  int64_t max_response_bytes;
  bool no_reuse;
};

[[nodiscard]] inline HttpPoolReqOpts make_httppoolreqopts(int64_t deadline_ns, int64_t max_header_bytes, int64_t max_response_bytes, bool no_reuse) {
  return HttpPoolReqOpts{std::move(deadline_ns), std::move(max_header_bytes), std::move(max_response_bytes), std::move(no_reuse)};
}

/// Typed pinned response: status, raw header lines in wire order, the final head's raw byte count and the body.
struct HttpPoolRespEx {
  int64_t status;
  std::vector<std::pair<std::string, std::string>> header_list;
  int64_t head_bytes;
  std::string body;
};

[[nodiscard]] inline HttpPoolRespEx make_httppoolrespex(int64_t status, std::vector<std::pair<std::string, std::string>> header_list, int64_t head_bytes, std::string body) {
  return HttpPoolRespEx{std::move(status), std::move(header_list), std::move(head_bytes), std::move(body)};
}

/// Typed pinned failure. PoolErrTrust is a pre-I/O TLS policy refusal; PoolErrTlsOrConnect is every nil of the
/// TLS connector (never retried); only plaintext dials report PoolErrConnect. PoolErrReset0 means no response byte
/// arrived, unlike PoolErrReset. PoolErrBusy means all retained origin slots are in use.
struct PoolErrInvalid {
  std::string why;
};

struct PoolErrTrust {};

struct PoolErrConnect {};

struct PoolErrTlsOrConnect {};

struct PoolErrReset0 {};

struct PoolErrReset {};

struct PoolErrTimeout {};

struct PoolErrHeadTooLarge {};

struct PoolErrBodyTooLarge {};

struct PoolErrProtocol {
  std::string why;
};

struct PoolErrBusy {};

struct PoolErrClosed {};

using HttpPoolErr = std::variant<PoolErrInvalid, PoolErrTrust, PoolErrConnect, PoolErrTlsOrConnect, PoolErrReset0, PoolErrReset, PoolErrTimeout, PoolErrHeadTooLarge, PoolErrBodyTooLarge, PoolErrProtocol, PoolErrBusy, PoolErrClosed>;

struct HttpPoolOpts;
struct HttpPoolResp;
struct HttpPoolDial;
struct HttpPoolStats;
struct HttpPool;
struct H2Slot;
struct OriginSt;
struct PoolSt;
struct HttpPoolReqOpts;
struct HttpPoolRespEx;
[[nodiscard]] bool h2_slots_idle_p(std::vector<H2Slot> xs);
[[nodiscard]] std::vector<H2Slot> drain_h2_slots_on_close(std::vector<H2Slot> slots, std::vector<H2Slot> keep);
[[nodiscard]] PoolSt release_h1_core(PoolSt st, std::string origin, std::optional<IdleConn> conn);
[[nodiscard]] std::string fresh_ticket_or_empty(std::string ticket);
[[nodiscard]] std::optional<HttpPoolResp> run_h2_on_slot(HttpPool pool, std::string origin, bool tls_p, std::string host, std::string auth, int64_t port, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body, int64_t deadline_ns, int64_t cap, std::unordered_map<AlSym, std::string> topts, int64_t slot_id, h2::H2client cli, bool reused, bool resumed, bool can_retry, AlPid<PoolReply> me, int64_t tok);
[[nodiscard]] hc::Httpreadex exchange_ex(hp::Dlsrc src, std::string wire, std::string method, int64_t dl, int64_t mh, int64_t mb);

/// Default pool configuration: 8 conns/origin, 30 s idle TTL, 10 s request timeout, 100 H2 streams/conn.
[[nodiscard]] HttpPoolOpts http_pool_default_opts() {
  return make_httppoolopts(int64_t{8}, int64_t{30000}, int64_t{10000}, int64_t{100}, AlMap{});
}

/// Clamp positive option value into [lo, hi], substituting dflt when non-positive.
// local
[[nodiscard]] int64_t clamp_pos(int64_t v, int64_t dflt, int64_t lo, int64_t hi) {
  const auto x = ((v > int64_t{0}) ? v : dflt);
  if (x < lo) {
    return lo;
  } else if (x > hi) {
    return hi;
  } else {
    return x;
  }
}

/// Normalize user pool options into safe operational bounds.
// local
[[nodiscard]] HttpPoolOpts norm_opts(HttpPoolOpts o) {
  return make_httppoolopts(
    clamp_pos(o.max_conns_per_origin, int64_t{8}, int64_t{1}, int64_t{256}),
    clamp_pos(o.max_idle_ms, int64_t{30000}, int64_t{10}, int64_t{86400000}),
    clamp_pos(o.request_timeout_ms, int64_t{10000}, int64_t{50}, int64_t{86400000}),
    clamp_pos(o.max_concurrent_streams, int64_t{100}, int64_t{1}, int64_t{1024}),
    o.tls_opts
  );
}

/// Actor loop handing out strictly monotonic 64-bit sequence tokens; exits when coord stops or TokStop arrives.
// local
// effects: !actors
[[nodiscard]] AlSym tok_gen_loop(int64_t seq, AlPid<PoolCmd> coord) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<TokNext>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    (void)(al_send(reply_to, TokVal{seq}));
    return tok_gen_loop(al_fx_add(seq, int64_t{1}), coord);
  }
  if (const auto* xar_v = al_get_if<TokStop>(xar_msg)) {
    (void)xar_v;
    return al_sym("stopped");
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    if (al_equal(p, coord)) {
      return al_sym("stopped");
    }
  }
  return {};
}

/// Allocate the next globally unique monotonic token for pool, or -1 if the pool is already stopped.
// local
// effects: !actors
[[nodiscard]] int64_t next_tok(HttpPool pool) {
  const AlPid<TokReply> me = al_self();
  (void)(al_send(pool.tok_gen, TokNext{me}));
  const auto xar_msg = al_recv_timeout(int64_t{2000}); // recv-match
  if (al_is_null(xar_msg)) {
    return int64_t{-1};
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<TokVal>(xar_m)) {
      const auto t0 = xar_v->tok;
      return t0;
    }
    return {};
  }
}

/// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to the runtime's registration-free liveness probe
/// (no monitor): whether a local pid names a live actor.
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

/// Compare two ASCII/UTF-8 strings lexicographically by byte value.
// local
[[nodiscard]] bool str_lt_loop(std::string a, std::string b, int64_t i, int64_t na, int64_t nb) {
  if ((i >= na) && (i >= nb)) {
    return false;
  } else if (i >= na) {
    return true;
  } else if (i >= nb) {
    return false;
  } else if (al_at(a, i) < al_at(b, i)) {
    return true;
  } else if (al_at(a, i) > al_at(b, i)) {
    return false;
  } else {
    return str_lt_loop(a, b, al_fx_add(i, int64_t{1}), na, nb);
  }
}

/// Reverse-prepend a prefix of (key-str . sym) pairs onto tail in O(1) stack.
// local
[[nodiscard]] std::vector<std::pair<std::string, AlSym>> rev_sym_onto(std::vector<std::pair<std::string, AlSym>> pre, std::vector<std::pair<std::string, AlSym>> tail) {
  if (al_list_empty(pre)) {
    return tail;
  } else {
    return rev_sym_onto(al_tail(pre), al_cons(al_head(pre), tail));
  }
}

/// Tail-recursive insertion of (cons key-str sym) into a sorted list ascending by key-str (O(1) stack).
// local
[[nodiscard]] std::vector<std::pair<std::string, AlSym>> insert_sym_key_loop(std::pair<std::string, AlSym> item, std::vector<std::pair<std::string, AlSym>> xs, std::vector<std::pair<std::string, AlSym>> pre) {
  if (al_list_empty(xs)) {
    return rev_sym_onto(pre, std::vector<std::pair<std::string, AlSym>>{item});
  } else if (str_lt_loop(
    al_head(item),
    al_head(al_head(xs)),
    int64_t{0},
    al_len(al_head(item)),
    al_len(al_head(al_head(xs)))
  )) {
    return rev_sym_onto(pre, al_cons(item, xs));
  } else {
    return insert_sym_key_loop(item, al_tail(xs), al_cons(al_head(xs), pre));
  }
}

/// Insert (cons key-str sym) into a sorted list ascending by key-str.
// local
[[nodiscard]] std::vector<std::pair<std::string, AlSym>> insert_sym_key(std::pair<std::string, AlSym> item, std::vector<std::pair<std::string, AlSym>> xs) {
  return insert_sym_key_loop(item, xs, {});
}

/// Sort symbol keys deterministically by their string names.
// local
[[nodiscard]] std::vector<std::pair<std::string, AlSym>> sort_sym_keys(std::vector<AlSym> ks, std::vector<std::pair<std::string, AlSym>> acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return sort_sym_keys(
      al_tail(ks),
      insert_sym_key(std::pair<std::string, AlSym>{al_str(k), k}, acc)
    );
  }
}

/// Hash every sorted TLS security option key/value pair into acc.
// local
[[nodiscard]] std::vector<std::string> hash_tls_opts_loop(std::unordered_map<AlSym, std::string> m, std::vector<std::pair<std::string, AlSym>> ks, std::vector<std::string> acc) {
  if (al_list_empty(ks)) {
    return al_reverse(acc);
  } else {
    const auto k = al_tail(al_head(ks));
    const auto ks0 = al_head(al_head(ks));
    const auto v = al_get(m, k);
    return hash_tls_opts_loop(m, al_tail(ks), al_cons(al_cat(al_sha256(ks0), al_sha256(v)), acc));
  }
}

/// Compute a canonical 32-byte SHA-256 digest binding scheme, host, port, SNI, ALPN, and ALL TLS security
/// options (excluding transient 'session-ticket and 'timeout-ms) so distinct trust scopes never share conns.
// local
[[nodiscard]] std::string tls_scope_digest(std::string scheme, std::string host, int64_t port, std::unordered_map<AlSym, std::string> topts, std::string alpn) {
  const auto sni = al_map_get_or(topts, al_sym("sni"), host);
  const auto insec = (al_equal(al_map_get_or(topts, al_sym("insecure-skip-verify"), "false"), "true") ? "true" : "false");
  const auto m0 = al_del(al_del(topts, al_sym("session-ticket")), al_sym("timeout-ms"));
  const auto m1 = al_put(al_put(al_put(m0, al_sym("sni"), sni), al_sym("alpn"), alpn), al_sym("insecure-skip-verify"), insec);
  const auto sorted = sort_sym_keys(al_map_keys(m1), {});
  const auto hdr = al_cat("alien-http-pool-tls-scope-v1", al_sha256(scheme), al_sha256(host), al_sha256(al_str(port)));
  const auto parts = hash_tls_opts_loop(m1, sorted, std::vector<std::string>{hdr});
  return al_sha256(al_bytes_concat(parts));
}

/// Canonical origin + security scope key; TLS schemes ("https", "h2") include full TLS scope digest.
// local
[[nodiscard]] std::string origin_key_for(std::string scheme, std::string host, int64_t port, std::unordered_map<AlSym, std::string> topts) {
  if (al_equal(scheme, "https")) {
    return al_cat("https://", host, ":", al_str(port), "#", tls_scope_digest("https", host, port, topts, "http/1.1"));
  } else if (al_equal(scheme, "h2")) {
    return al_cat("h2://", host, ":", al_str(port), "#", tls_scope_digest("h2", host, port, topts, "h2"));
  } else {
    return al_cat(scheme, "://", host, ":", al_str(port));
  }
}

/// True when s[i, n) holds no control byte, space or DEL (partition keys are opaque visible strings).
// local
[[nodiscard]] bool visible_p(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if ((al_at(s, i) <= int64_t{32}) || (al_at(s, i) == int64_t{127})) {
    return false;
  } else {
    return visible_p(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Drop every caller header whose OWS-trimmed name is "host" (any case) so only the pinned authority is sent.
// local
[[nodiscard]] std::unordered_map<std::string, std::string> strip_host_headers(std::unordered_map<std::string, std::string> hdrs, std::vector<std::string> ks, std::unordered_map<std::string, std::string> acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return strip_host_headers(
      hdrs,
      al_tail(ks),
      al_if(al_equal(hp::http_ascii_lower(hp::http_trim_ows(k)), "host"), [&]() { return acc; }, [&]() { return al_put(acc, k, al_get(hdrs, k)); })
    );
  }
}

/// Reject caller-controlled HTTP/1.1 framing and connection headers (case-insensitive, OWS-trimmed) so a
/// caller cannot smuggle pipelined requests or desynchronize keep-alive state on a pooled connection.
// local
[[nodiscard]] bool pool_h1_headers_safe_p(std::unordered_map<std::string, std::string> headers, std::vector<std::string> keys) {
  if (al_list_empty(keys)) {
    return true;
  } else {
    const auto name = hp::http_ascii_lower(hp::http_trim_ows(al_head(keys)));
    return ((!(al_equal(name, "transfer-encoding") ||
        al_equal(name, "content-length") ||
        al_equal(name, "connection"))) &&
      pool_h1_headers_safe_p(headers, al_tail(keys)));
  }
}

/// Pool key binding partition-key, scheme, dial-ip, port, authority, body cap (an H2 connection's max-body) and,
/// for TLS, the full TLS scope digest; the "dial:" prefix keeps it disjoint from every legacy origin key.
// local
[[nodiscard]] std::string dial_origin_key(std::string scheme, std::string ip, int64_t port, std::string auth, std::string part, std::unordered_map<AlSym, std::string> topts, int64_t cap) {
  const auto tls_d = [&]() -> AlVal {
    if (al_equal(scheme, "https")) {
      return tls_scope_digest("https", ip, port, topts, "http/1.1");
    } else if (al_equal(scheme, "h2")) {
      return tls_scope_digest("h2", ip, port, topts, "h2");
    } else {
      return "";
    }
  }();
  return al_cat("dial:", scheme, "://", ip, ":", al_str(port), "#", al_sha256(al_bytes_concat(al_list(
    "alien-http-pool-dial-v1",
    al_sha256(scheme),
    al_sha256(ip),
    al_sha256(al_str(port)),
    al_sha256(auth),
    al_sha256(part),
    al_sha256(tls_d),
    al_sha256(al_str(cap))
  ))));
}

/// Empty per-origin state record.
// local
[[nodiscard]] OriginSt empty_origin() {
  return make_originst(nullptr, int64_t{0}, nullptr, nullptr, int64_t{0}, nullptr, "");
}

/// True when method is safe for one transparent retry after a 0-byte stale keep-alive EOF/reset.
// local
[[nodiscard]] bool idempotent_method_p(std::string method) {
  return (al_equal(method, "GET") ||
    al_equal(method, "HEAD") ||
    al_equal(method, "PUT") ||
    al_equal(method, "DELETE"));
}

/// Remaining milliseconds until deadline-ns (0 when expired).
// local
// effects: !io
[[nodiscard]] int64_t ms_left(int64_t deadline_ns) {
  const auto rem = al_fx_sub(deadline_ns, net::acr_monotonic_ns());
  if (rem <= int64_t{0}) {
    return int64_t{0};
  } else {
    return al_fx_div(al_fx_add(rem, int64_t{999999}), int64_t{1000000});
  }
}

/// Safe send ignoring full/dead mailboxes on cleanup or cancel paths.
// local
// effects: (!actors !try)
template <typename M = AlVal>
[[nodiscard]] bool safe_send(AlPid<M> to, M msg) {
  const auto r = al_try([=]() -> bool {
    (void)(al_send(to, msg));
    return true;
  });
  return (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok")));
}

/// Close one IdleConn (plain TCP fd or TLSConnection) cleanly.
// local
// effects: (!io !try)
[[nodiscard]] bool close_idle_conn(IdleConn c) {
  const auto xar_m = c;
  if (const auto* xar_v = std::get_if<IdleTcp>(&xar_m)) {
    const auto fd = xar_v->fd;
    return al_truthy(net::acr_tcp_close(fd));
  }
  if (const auto* xar_v = std::get_if<IdleTls>(&xar_m)) {
    const auto conn = xar_v->conn;
    (void)(al_try([=]() -> bool {
      return al_truthy(tls::acr_tls_close(conn));
    }));
    return true;
  }
  return false;
}

/// Close one H2Client asynchronously so the coordinator never blocks on transport teardown.
// local
// effects: (!io !actors !try)
[[nodiscard]] bool close_h2_async(h2::H2client cli) {
  (void)(al_spawn([=]() -> AlVal {
    (void)(al_try([=]() -> bool {
      return al_truthy(h2::acr_h2_close(cli));
    }));
    return al_sym("closed");
  }, nullptr));
  return true;
}

/// Extract the stable transport handle without relying on an old TLS epoch to close it.
// local
[[nodiscard]] int64_t src_handle(hp::Dlsrc s) {
  (void)(s);
  if (false) {
    return fd;
  }
  if (false) {
    (void)(tc);
    if (false) {
      return fd;
    }
    return {};
  }
  return {};
}

/// The handle remains safe to close after another path closes the same generation.
// local
[[nodiscard]] int64_t idle_handle(IdleConn c) {
  const auto xar_m = c;
  if (const auto* xar_v = std::get_if<IdleTcp>(&xar_m)) {
    const auto fd = xar_v->fd;
    return fd;
  }
  if (const auto* xar_v = std::get_if<IdleTls>(&xar_m)) {
    const auto tc = xar_v->conn;
    return src_handle(hp::dltls(tc));
  }
  return {};
}

/// Expiry timestamp in ns of an IdleConn.
// local
[[nodiscard]] int64_t idle_expires(IdleConn c) {
  const auto xar_m = c;
  if (const auto* xar_v = std::get_if<IdleTcp>(&xar_m)) {
    const auto exp_ = xar_v->expires_ns;
    return exp_;
  }
  if (const auto* xar_v = std::get_if<IdleTls>(&xar_m)) {
    const auto exp_ = xar_v->expires_ns;
    return exp_;
  }
  return {};
}

/// Close every IdleConn in xs and return the count closed.
// local
// effects: (!io !try)
[[nodiscard]] int64_t close_idle_list(std::vector<IdleConn> xs, int64_t acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    (void)(close_idle_conn(al_head(xs)));
    return close_idle_list(al_tail(xs), al_fx_add(acc, int64_t{1}));
  }
}

/// Partition idle entries into unexpired (kept in order) and expired (closed immediately).
// local
// effects: (!io !try)
[[nodiscard]] std::pair<std::vector<IdleConn>, int64_t> prune_idle_list(std::vector<IdleConn> xs, int64_t now, std::vector<IdleConn> keep, int64_t evicted) {
  if (al_list_empty(xs)) {
    return std::pair<std::vector<IdleConn>, int64_t>{al_reverse(keep), evicted};
  } else {
    const auto c = al_head(xs);
    if (idle_expires(c) <= now) {
      (void)(close_idle_conn(c));
      return prune_idle_list(al_tail(xs), now, keep, al_fx_add(evicted, int64_t{1}));
    } else {
      return prune_idle_list(al_tail(xs), now, al_cons(c, keep), evicted);
    }
  }
}

/// Evict idle H2 slots (in-flight == 0) that are past idle-ns or draining; returns (cons kept evicted).
// local
// effects: (!io !actors !try)
[[nodiscard]] std::pair<std::vector<H2Slot>, int64_t> prune_h2_slots(std::vector<H2Slot> slots, int64_t now, int64_t idle_ns, std::vector<H2Slot> keep, int64_t evicted) {
  if (al_list_empty(slots)) {
    return std::pair<std::vector<H2Slot>, int64_t>{al_reverse(keep), evicted};
  } else {
    const auto s = al_head(slots);
    if ((s.in_flight == int64_t{0}) &&
      (al_truthy(s.draining) || (al_fx_add(s.last_used_ns, idle_ns) <= now))) {
      (void)(close_h2_async(s.client));
      return prune_h2_slots(al_tail(slots), now, idle_ns, keep, al_fx_add(evicted, int64_t{1}));
    } else {
      return prune_h2_slots(al_tail(slots), now, idle_ns, al_cons(s, keep), evicted);
    }
  }
}

/// No outstanding work can depend on an origin once its leases and waiters are gone.
// local
[[nodiscard]] bool origin_quiescent_p(OriginSt o) {
  return ((o.active == int64_t{0}) &&
    (o.h2_connecting == int64_t{0}) &&
    al_is_null(o.waiters) &&
    al_is_null(o.h2_waiters) &&
    h2_slots_idle_p(o.h2_slots));
}

/// Do not evict an H2 origin while any multiplexed stream still uses it.
// local
[[nodiscard]] bool h2_slots_idle_p(std::vector<H2Slot> xs) {
  return (al_list_empty(xs) ||
    ((al_head(xs).in_flight == int64_t{0}) && h2_slots_idle_p(al_tail(xs))));
}

/// Evict expired connections and tickets, then drop origins with no remaining state.
// local
// effects: (!io !actors !try)
[[nodiscard]] PoolSt prune_all_origins(PoolSt st, std::vector<std::string> ks, int64_t now) {
  if (al_list_empty(ks)) {
    return st;
  } else {
    const auto k = al_head(ks);
    const auto o = al_get(st.origins, k);
    const auto idle_ns = al_fx_mul(st.opts.max_idle_ms, int64_t{1000000});
    const auto pr1 = prune_idle_list(o.idle, now, {}, int64_t{0});
    const auto pr2 = prune_h2_slots(o.h2_slots, now, idle_ns, {}, int64_t{0});
    const auto ticket = fresh_ticket_or_empty(o.ticket);
    const auto o1 = originst_with_ticket(
      originst_with_h2_slots(originst_with_idle(o, al_head(pr1)), al_head(pr2)),
      ticket
    );
    const auto ev = al_fx_add(al_tail(pr1), al_tail(pr2));
    const auto empty = (al_is_null(al_head(pr1)) &&
      al_is_null(al_head(pr2)) &&
      al_equal(ticket, "") &&
      origin_quiescent_p(o1));
    const auto origins = st.origins;
    const auto st1 = poolst_with_idle_evictions(
      poolst_with_origins(
        st,
        al_if(al_truthy(empty), [&]() { return al_del(origins, k); }, [&]() { return al_put(origins, k, o1); })
      ),
      al_fx_add(st.idle_evictions, ev)
    );
    return prune_all_origins(st1, al_tail(ks), now);
  }
}

/// Bound retained origin keys, including those holding only idle sockets or TLS tickets.
// local
[[nodiscard]] int64_t max_origins() {
  return int64_t{256};
}

/// Evict one quiescent origin under table pressure, even if it still has idle sockets or a fresh ticket.
// local
// effects: (!io !actors !try)
[[nodiscard]] PoolSt evict_origin(PoolSt st, std::vector<std::string> ks) {
  if (al_list_empty(ks)) {
    return st;
  } else {
    const auto os = st.origins;
    const auto k = al_head(ks);
    const auto o = al_get(os, k);
    if (!origin_quiescent_p(o)) {
      return evict_origin(st, al_tail(ks));
    } else {
      const auto h1 = close_idle_list(o.idle, int64_t{0});
      const auto h2_2 = o.h2_slots;
      (void)(drain_h2_slots_on_close(h2_2, {}));
      return poolst_with_idle_evictions(
        poolst_with_origins(st, al_del(os, k)),
        al_fx_add(st.idle_evictions, al_fx_add(h1, al_len(h2_2)))
      );
    }
  }
}

/// Earliest idle expiry timestamp across a single H1 idle list.
// local
[[nodiscard]] int64_t min_idle_exp(std::vector<IdleConn> xs, int64_t best) {
  if (al_list_empty(xs)) {
    return best;
  } else {
    const auto e = idle_expires(al_head(xs));
    return min_idle_exp(
      al_tail(xs),
      al_if(((best == int64_t{0}) || (e < best)), [&]() { return e; }, [&]() { return best; })
    );
  }
}

/// Earliest idle expiry timestamp across idle (in-flight == 0) H2 slots.
// local
[[nodiscard]] int64_t min_h2_exp(std::vector<H2Slot> slots, int64_t idle_ns, int64_t best) {
  if (al_list_empty(slots)) {
    return best;
  } else {
    const auto s = al_head(slots);
    if (s.in_flight == int64_t{0}) {
      const auto e = al_fx_add(s.last_used_ns, idle_ns);
      return min_h2_exp(
        al_tail(slots),
        idle_ns,
        al_if(((best == int64_t{0}) || (e < best)), [&]() { return e; }, [&]() { return best; })
      );
    } else {
      return min_h2_exp(al_tail(slots), idle_ns, best);
    }
  }
}

/// Earliest idle expiry timestamp across all origins (0 when no idle connections exist).
// local
[[nodiscard]] int64_t next_evict_ns(std::unordered_map<std::string, OriginSt> origins, std::vector<std::string> ks, int64_t idle_ns, int64_t best) {
  if (al_list_empty(ks)) {
    return best;
  } else {
    const auto o = al_get(origins, al_head(ks));
    const auto b1 = min_idle_exp(o.idle, best);
    const auto b2 = min_h2_exp(o.h2_slots, idle_ns, b1);
    return next_evict_ns(origins, al_tail(ks), idle_ns, b2);
  }
}

/// Remove a waiter matching both reply-to pid and tok from a waiter queue.
// local
[[nodiscard]] std::vector<std::pair<AlPid<PoolReply>, int64_t>> drop_waiter(std::vector<std::pair<AlPid<PoolReply>, int64_t>> ws, AlPid<PoolReply> who, int64_t tok, std::vector<std::pair<AlPid<PoolReply>, int64_t>> acc) {
  if (al_list_empty(ws)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(al_head(ws)), who) && (al_tail(al_head(ws)) == tok)) {
    return drop_waiter(al_tail(ws), who, tok, acc);
  } else {
    return drop_waiter(al_tail(ws), who, tok, al_cons(al_head(ws), acc));
  }
}

/// Remove every waiter belonging to exited actor who from a waiter queue.
// local
[[nodiscard]] std::vector<std::pair<AlPid<PoolReply>, int64_t>> drop_waiters_of(std::vector<std::pair<AlPid<PoolReply>, int64_t>> ws, AlPid<PoolReply> who, std::vector<std::pair<AlPid<PoolReply>, int64_t>> acc) {
  if (al_list_empty(ws)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(al_head(ws)), who)) {
    return drop_waiters_of(al_tail(ws), who, acc);
  } else {
    return drop_waiters_of(al_tail(ws), who, al_cons(al_head(ws), acc));
  }
}

/// Reply CheckoutDenied to every waiting actor in ws.
// local
// effects: (!actors !try)
[[nodiscard]] bool fail_waiters(std::vector<std::pair<AlPid<PoolReply>, int64_t>> ws, std::string reason) {
  if (al_list_empty(ws)) {
    return true;
  } else {
    (void)(safe_send(al_head(al_head(ws)), CheckoutDenied{al_tail(al_head(ws)), reason}));
    return fail_waiters(al_tail(ws), reason);
  }
}

/// Reply PoolAck to every pending PoolClose caller.
// local
// effects: (!actors !try)
[[nodiscard]] bool ack_close_waiters(std::vector<std::pair<AlPid<PoolReply>, int64_t>> ws, bool ok) {
  if (al_list_empty(ws)) {
    return true;
  } else {
    (void)(safe_send(al_head(al_head(ws)), PoolAck{al_tail(al_head(ws)), ok}));
    return ack_close_waiters(al_tail(ws), ok);
  }
}

/// Close idle H2 slots immediately and mark busy H2 slots as draining during PoolClose.
// local
// effects: (!io !actors !try)
[[nodiscard]] std::vector<H2Slot> drain_h2_slots_on_close(std::vector<H2Slot> slots, std::vector<H2Slot> keep) {
  if (al_list_empty(slots)) {
    return al_reverse(keep);
  } else {
    const auto s = al_head(slots);
    if (s.in_flight == int64_t{0}) {
      (void)(close_h2_async(s.client));
      return drain_h2_slots_on_close(al_tail(slots), keep);
    } else {
      return drain_h2_slots_on_close(al_tail(slots), al_cons(h2slot_with_draining(s, true), keep));
    }
  }
}

/// Begin graceful close across all origins: close idle conns/H2 slots, mark busy H2 draining, fail waiters.
// local
// effects: (!io !actors !try)
[[nodiscard]] std::unordered_map<std::string, OriginSt> begin_close_origins(std::unordered_map<std::string, OriginSt> origins, std::vector<std::string> ks) {
  if (al_list_empty(ks)) {
    return origins;
  } else {
    const auto k = al_head(ks);
    const auto o = al_get(origins, k);
    (void)(close_idle_list(o.idle, int64_t{0}));
    (void)(fail_waiters(o.waiters, "pool closed"));
    (void)(fail_waiters(o.h2_waiters, "pool closed"));
    const auto rem_h2 = drain_h2_slots_on_close(o.h2_slots, {});
    const auto o1 = originst_with_h2_waiters(
      originst_with_h2_slots(
        originst_with_waiters(originst_with_idle(o, nullptr), nullptr),
        rem_h2
      ),
      nullptr
    );
    return begin_close_origins(al_put(origins, k, o1), al_tail(ks));
  }
}

/// True when zero in-flight H1 requests, zero H2 connects, and zero busy H2 slots remain across all origins.
// local
[[nodiscard]] bool origins_drained_p(std::unordered_map<std::string, OriginSt> origins, std::vector<std::string> ks) {
  if (al_list_empty(ks)) {
    return true;
  } else {
    const auto o = al_get(origins, al_head(ks));
    if ((o.active > int64_t{0}) || (o.h2_connecting > int64_t{0}) || (!al_is_null(o.h2_slots))) {
      return false;
    } else {
      return origins_drained_p(origins, al_tail(ks));
    }
  }
}

/// Record a holder's active lease, monitoring each caller PID at most once until its 'down arrives.
// local
// effects: !actors
[[nodiscard]] PoolSt track_lease(PoolSt st, AlPid<PoolReply> holder, int64_t tok, PoolLease lease) {
  const auto ls = st.leases;
  const auto hm = al_map_get_or(ls, holder, nullptr);
  const auto mon = st.monitored;
  const auto st0 = [&]() -> AlVal {
    if (al_has(mon, holder)) {
      return st;
    } else {
      (void)(al_monitor(holder));
      return poolst_with_monitored(st, al_put(mon, holder, true));
    }
  }();
  return poolst_with_leases(
    st0,
    al_put(ls, holder, al_put(al_if(al_is_null(hm), [&]() { return AlMap{}; }, [&]() { return hm; }), tok, lease))
  );
}

/// Look up the lease before accepting a socket from a fresh connector or releasing a handle.
// local
[[nodiscard]] std::optional<PoolLease> holder_lease(PoolSt st, AlPid<PoolReply> holder, int64_t tok) {
  const auto hm = al_map_get_or(st.leases, holder, nullptr);
  if (al_is_null(hm)) {
    return std::nullopt;
  } else {
    return al_narrow<std::optional<PoolLease>>(al_map_get_or(hm, tok, nullptr));
  }
}

/// Remove a holder's lease for tok; returns (cons updated-st found-bool).
// local
[[nodiscard]] std::pair<PoolSt, bool> untrack_lease(PoolSt st, AlPid<PoolReply> holder, int64_t tok) {
  const auto ls = st.leases;
  const auto hm = al_map_get_or(ls, holder, nullptr);
  if (al_is_null(hm) || (!(al_has(hm, tok)))) {
    return std::pair<PoolSt, bool>{st, nullptr};
  } else {
    const auto hm1 = al_del(hm, tok);
    const auto ls1 = al_if((al_len(hm1) == int64_t{0}), [&]() { return al_del(ls, holder); }, [&]() { return al_put(ls, holder, hm1); });
    return std::pair<PoolSt, bool>{poolst_with_leases(st, ls1), true};
  }
}

/// Aggregate idle/active/ticket counts across origins for http-pool-stats.
// local
[[nodiscard]] std::tuple<int64_t, int64_t, int64_t> sum_origin_counts(std::unordered_map<std::string, OriginSt> origins, std::vector<std::string> ks, int64_t idle_c, int64_t act_c, int64_t tkt_c) {
  if (al_list_empty(ks)) {
    return std::make_tuple(idle_c, act_c, tkt_c);
  } else {
    const auto o = al_get(origins, al_head(ks));
    const auto ic = al_fx_add(idle_c, al_len(o.idle));
    const auto ac = al_fx_add(act_c, al_fx_add(o.active, al_len(o.h2_slots)));
    const auto tc = al_if((al_len(o.ticket) > int64_t{0}), [&]() { return al_fx_add(tkt_c, int64_t{1}); }, [&]() { return tkt_c; });
    return sum_origin_counts(origins, al_tail(ks), ic, ac, tc);
  }
}

/// Build an HttpPoolStats snapshot from current coordinator state.
// local
[[nodiscard]] HttpPoolStats build_stats(PoolSt st) {
  const auto c = sum_origin_counts(
    st.origins,
    al_map_keys(st.origins),
    int64_t{0},
    int64_t{0},
    int64_t{0}
  );
  return make_httppoolstats(
    st.requests,
    st.connects,
    st.reuses,
    st.stale_retries,
    st.idle_evictions,
    st.psk_resumptions,
    al_at_c<2>(c),
    st.h2_conns_opened,
    st.h2_streams_muxed,
    al_at_c<0>(c),
    al_at_c<1>(c)
  );
}

/// Count non-draining H2 slots for an origin.
// local
[[nodiscard]] int64_t h2_live_slot_count(std::vector<H2Slot> slots, int64_t acc) {
  if (al_list_empty(slots)) {
    return acc;
  } else {
    return h2_live_slot_count(
      al_tail(slots),
      al_if(al_truthy(al_head(slots).draining), [&]() { return acc; }, [&]() { return al_fx_add(acc, int64_t{1}); })
    );
  }
}

/// Find the first non-draining H2Slot with in-flight < max-streams, returning (cons matched updated-slots).
// local
[[nodiscard]] std::pair<std::optional<H2Slot>, std::vector<H2Slot>> h2_acquire_slot(std::vector<H2Slot> slots, int64_t max_s, int64_t now, std::vector<H2Slot> acc) {
  if (al_list_empty(slots)) {
    return std::pair<std::optional<H2Slot>, std::vector<H2Slot>>{nullptr, al_reverse(acc)};
  } else {
    const auto s = al_head(slots);
    if ((!al_truthy(s.draining)) && (s.in_flight < max_s)) {
      const auto s1 = h2slot_with_last_used_ns(
        h2slot_with_in_flight(s, al_fx_add(s.in_flight, int64_t{1})),
        now
      );
      return std::pair<std::optional<H2Slot>, std::vector<H2Slot>>{s1, al_append(al_reverse(acc), al_cons(s1, al_tail(slots)))};
    } else {
      return h2_acquire_slot(al_tail(slots), max_s, now, al_cons(s, acc));
    }
  }
}

/// Transfer a checked-out connection without dropping the coordinator's closeable reference.
// local
// effects: (!actors !try)
[[nodiscard]] std::pair<PoolSt, bool> grant_h1(PoolSt st, std::string origin, AlPid<PoolReply> holder, int64_t tok, std::optional<IdleConn> c, std::string ticket) {
  const auto next = track_lease(
    st,
    holder,
    tok,
    LeaseH1{origin, al_if(al_is_null(c), [&]() { return nullptr; }, [&]() { return idle_handle((*c)); })}
  );
  const auto ok = al_and(
    _x_acr_rt_pid_alive(holder),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto xar_m = c;
        if (const auto* xar_v = al_get_if<IdleTcp>(xar_m)) {
          const auto fd = xar_v->fd;
          return safe_send(holder, CheckoutTcp{tok, fd});
        }
        if (const auto* xar_v = al_get_if<IdleTls>(xar_m)) {
          const auto tc = xar_v->conn;
          return safe_send(holder, CheckoutTls{tok, tc, ticket});
        }
        return safe_send(holder, CheckoutFresh{tok, ticket});
      }();
    }
  );
  return std::pair<PoolSt, bool>{next, ok};
}

/// Abandon an undelivered grant; close the handle before freeing the slot.
// local
// effects: (!io !actors !try)
[[nodiscard]] PoolSt abandon_h1(PoolSt st, std::string origin, AlPid<PoolReply> holder, int64_t tok, std::optional<int64_t> handle) {
  if (al_is_null(handle)) {
    (void)(nullptr);
  } else {
    (void)(net::acr_tcp_close(handle));
  }
  return release_h1_core(al_head(untrack_lease(st, holder, tok)), origin, std::nullopt);
}

/// Handle an HTTP/1.1 or HTTPS checkout request for origin.
// local
// effects: (!io !actors !try)
[[nodiscard]] PoolSt coord_checkout_h1(PoolSt st, std::string origin, AlPid<PoolReply> reply_to, int64_t tok, int64_t now) {
  if (al_truthy(st.closing)) {
    (void)(safe_send(reply_to, CheckoutDenied{tok, "pool closed"}));
    return st;
  } else {
    const auto o0 = al_map_get_or(st.origins, origin, empty_origin());
    const auto pr = prune_idle_list(o0.idle, now, {}, int64_t{0});
    const auto o = originst_with_idle(o0, al_head(pr));
    const auto st0 = poolst_with_idle_evictions(
      poolst_with_requests(st, al_fx_add(st.requests, int64_t{1})),
      al_fx_add(st.idle_evictions, al_tail(pr))
    );
    const auto idle = o.idle;
    const auto max_c = st0.opts.max_conns_per_origin;
    if (!al_is_null(idle)) {
      const auto c = al_head(idle);
      const auto o1 = originst_with_active(
        originst_with_idle(o, al_tail(idle)),
        al_fx_add(o.active, int64_t{1})
      );
      const auto st1 = poolst_with_reuses(
        poolst_with_origins(st0, al_put(st0.origins, origin, o1)),
        al_fx_add(st0.reuses, int64_t{1})
      );
      const auto g = grant_h1(st1, origin, reply_to, tok, c, o.ticket);
      if (al_truthy(al_tail(g))) {
        return al_head(g);
      } else {
        return abandon_h1(al_head(g), origin, reply_to, tok, idle_handle(c));
      }
    } else if (o.active < max_c) {
      const auto o1 = originst_with_active(o, al_fx_add(o.active, int64_t{1}));
      const auto st1 = poolst_with_origins(st0, al_put(st0.origins, origin, o1));
      const auto g = grant_h1(st1, origin, reply_to, tok, std::nullopt, o.ticket);
      if (al_truthy(al_tail(g))) {
        return al_head(g);
      } else {
        return abandon_h1(al_head(g), origin, reply_to, tok, std::nullopt);
      }
    } else if (_x_acr_rt_pid_alive(reply_to)) {
      const auto o1 = originst_with_waiters(o, al_append(o.waiters, al_list(al_cons(reply_to, tok))));
      return poolst_with_origins(st0, al_put(st0.origins, origin, o1));
    } else {
      return st0;
    }
  }
}

/// Handle an H2 (h2c or h2 over TLS) checkout request for origin, sharing non-draining slots up to max-streams.
// local
// effects: (!actors !try)
[[nodiscard]] PoolSt coord_checkout_h2(PoolSt st, std::string origin, AlPid<PoolReply> reply_to, int64_t tok, int64_t now) {
  if (al_truthy(st.closing)) {
    (void)(safe_send(reply_to, CheckoutDenied{tok, "pool closed"}));
    return st;
  } else {
    const auto o = al_map_get_or(st.origins, origin, empty_origin());
    const auto st0 = poolst_with_requests(st, al_fx_add(st.requests, int64_t{1}));
    const auto max_c = st0.opts.max_conns_per_origin;
    const auto max_s = st0.opts.max_concurrent_streams;
    const auto live_cnt = h2_live_slot_count(o.h2_slots, int64_t{0});
    const auto acq = h2_acquire_slot(o.h2_slots, max_s, now, {});
    const auto slot = al_head(acq);
    if (!_x_acr_rt_pid_alive(reply_to)) {
      return st0;
    } else if (!al_is_null(slot)) {
      if (safe_send(reply_to, CheckoutH2Use{tok, slot.id, slot.client, true})) {
        return track_lease(
          poolst_with_h2_streams_muxed(
            poolst_with_reuses(
              poolst_with_origins(
                st0,
                al_put(st0.origins, origin, originst_with_h2_slots(o, al_tail(acq)))
              ),
              al_fx_add(st0.reuses, int64_t{1})
            ),
            al_fx_add(st0.h2_streams_muxed, int64_t{1})
          ),
          reply_to,
          tok,
          LeaseH2Stream{origin, slot.id}
        );
      } else {
        return st0;
      }
    } else if ((live_cnt == int64_t{0}) && (o.h2_connecting > int64_t{0})) {
      const auto o1 = originst_with_h2_waiters(o, al_append(o.h2_waiters, al_list(al_cons(reply_to, tok))));
      return poolst_with_origins(st0, al_put(st0.origins, origin, o1));
    } else if (al_fx_add(live_cnt, o.h2_connecting) < max_c) {
      if (safe_send(reply_to, CheckoutH2Connect{tok, o.ticket})) {
        const auto o1 = originst_with_h2_connecting(o, al_fx_add(o.h2_connecting, int64_t{1}));
        return track_lease(
          poolst_with_origins(st0, al_put(st0.origins, origin, o1)),
          reply_to,
          tok,
          LeaseH2Conn{origin}
        );
      } else {
        return st0;
      }
    } else {
      const auto o1 = originst_with_h2_waiters(o, al_append(o.h2_waiters, al_list(al_cons(reply_to, tok))));
      return poolst_with_origins(st0, al_put(st0.origins, origin, o1));
    }
  }
}

/// Dispatch waiting H2 actors onto available non-draining slots or allow one to open a fresh H2 connection.
// local
// effects: (!actors !try)
[[nodiscard]] PoolSt h2_wake_waiters(PoolSt st, std::string origin, OriginSt o, int64_t now) {
  const auto ws = o.h2_waiters;
  if (al_is_null(ws) || al_truthy(st.closing)) {
    return poolst_with_origins(st, al_put(st.origins, origin, o));
  } else {
    const auto w = al_head(ws);
    const auto max_s = st.opts.max_concurrent_streams;
    const auto max_c = st.opts.max_conns_per_origin;
    const auto live_cnt = h2_live_slot_count(o.h2_slots, int64_t{0});
    const auto acq = h2_acquire_slot(o.h2_slots, max_s, now, {});
    const auto slot = al_head(acq);
    if (!_x_acr_rt_pid_alive(al_head(w))) {
      return h2_wake_waiters(st, origin, originst_with_h2_waiters(o, al_tail(ws)), now);
    } else if (!al_is_null(slot)) {
      if (safe_send(al_head(w), CheckoutH2Use{al_tail(w), slot.id, slot.client, true})) {
        const auto o1 = originst_with_h2_waiters(originst_with_h2_slots(o, al_tail(acq)), al_tail(ws));
        const auto st1 = track_lease(
          poolst_with_h2_streams_muxed(
            poolst_with_reuses(st, al_fx_add(st.reuses, int64_t{1})),
            al_fx_add(st.h2_streams_muxed, int64_t{1})
          ),
          al_head(w),
          al_tail(w),
          LeaseH2Stream{origin, slot.id}
        );
        return h2_wake_waiters(st1, origin, o1, now);
      } else {
        return h2_wake_waiters(st, origin, originst_with_h2_waiters(o, al_tail(ws)), now);
      }
    } else if ((o.h2_connecting == int64_t{0}) && (live_cnt < max_c)) {
      if (safe_send(al_head(w), CheckoutH2Connect{al_tail(w), o.ticket})) {
        const auto o1 = originst_with_h2_connecting(originst_with_h2_waiters(o, al_tail(ws)), int64_t{1});
        return track_lease(
          poolst_with_origins(st, al_put(st.origins, origin, o1)),
          al_head(w),
          al_tail(w),
          LeaseH2Conn{origin}
        );
      } else {
        return h2_wake_waiters(st, origin, originst_with_h2_waiters(o, al_tail(ws)), now);
      }
    } else {
      return poolst_with_origins(st, al_put(st.origins, origin, o));
    }
  }
}

/// Release one H1 slot on origin (handing conn directly to next waiter, pooling, or closing if pool closing).
// local
// effects: (!io !actors !try)
[[nodiscard]] PoolSt release_h1_core(PoolSt st, std::string origin, std::optional<IdleConn> conn) {
  const auto o1 = al_map_get_or(st.origins, origin, empty_origin());
  const auto ws = o1.waiters;
  if (al_truthy(st.closing)) {
    if (!al_is_null(conn)) {
      (void)(close_idle_conn((*conn)));
    }
    const auto act = al_if((o1.active > int64_t{0}), [&]() { return al_fx_sub(o1.active, int64_t{1}); }, [&]() { return int64_t{0}; });
    const auto o2 = originst_with_active(o1, act);
    return poolst_with_origins(st, al_put(st.origins, origin, o2));
  } else if (!al_is_null(ws)) {
    const auto w = al_head(ws);
    const auto o2 = originst_with_waiters(o1, al_tail(ws));
    const auto st1 = poolst_with_origins(st, al_put(st.origins, origin, o2));
    const auto st2 = al_if(al_is_null(conn), [&]() { return st1; }, [&]() { return poolst_with_reuses(st1, al_fx_add(st1.reuses, int64_t{1})); });
    const auto g = grant_h1(st2, origin, al_head(w), al_tail(w), conn, o2.ticket);
    if (al_truthy(al_tail(g))) {
      return al_head(g);
    } else {
      if (al_is_null(conn)) {
        (void)(nullptr);
      } else {
        (void)(net::acr_tcp_close(idle_handle((*conn))));
      }
      return release_h1_core(
        al_head(untrack_lease(al_head(g), al_head(w), al_tail(w))),
        origin,
        std::nullopt
      );
    }
  } else {
    const auto act = al_if((o1.active > int64_t{0}), [&]() { return al_fx_sub(o1.active, int64_t{1}); }, [&]() { return int64_t{0}; });
    const auto idle1 = al_if(al_is_null(conn), [&]() { return o1.idle; }, [&]() { return al_cons(conn, o1.idle); });
    const auto o2 = originst_with_active(originst_with_idle(o1, idle1), act);
    return poolst_with_origins(st, al_put(st.origins, origin, o2));
  }
}

/// Handle PoolReleaseH1: untrack holder lease, update stats/ticket, and return/close conn.
// local
// effects: (!io !actors !try)
[[nodiscard]] PoolSt coord_release_h1(PoolSt st, std::string origin, std::optional<IdleConn> conn, bool connected, bool resumed, bool stale_retry, std::string ticket, AlPid<PoolReply> holder, int64_t tok) {
  const auto lease = holder_lease(st, holder, tok);
  const auto st0 = al_head(untrack_lease(st, holder, tok));
  if (al_is_null(lease)) {
    if (!al_is_null(conn)) {
      (void)(close_idle_conn((*conn)));
    }
    return st0;
  } else {
    const auto o0 = al_map_get_or(st0.origins, origin, empty_origin());
    const auto o1 = al_if((al_len(ticket) > int64_t{0}), [&]() { return originst_with_ticket(o0, ticket); }, [&]() { return o0; });
    const auto st1 = poolst_with_psk_resumptions(
      poolst_with_stale_retries(
        poolst_with_connects(
          poolst_with_origins(st0, al_put(st0.origins, origin, o1)),
          al_if(connected, [&]() { return al_fx_add(st0.connects, int64_t{1}); }, [&]() { return st0.connects; })
        ),
        al_if(stale_retry, [&]() { return al_fx_add(st0.stale_retries, int64_t{1}); }, [&]() { return st0.stale_retries; })
      ),
      al_if(resumed, [&]() { return al_fx_add(st0.psk_resumptions, int64_t{1}); }, [&]() { return st0.psk_resumptions; })
    );
    {
      const auto xar_m = lease;
      bool xar_mdone = false;
      if (const auto* xar_v = al_get_if<LeaseH1>(xar_m); !xar_mdone && xar_v != nullptr) {
        const auto fd = xar_v->handle;
        xar_mdone = true;
        if (al_is_null(conn) && (!al_is_null(fd))) {
          (void)(net::acr_tcp_close(fd));
        }
      }
      if (!xar_mdone) {
        xar_mdone = true;
        (void)(nullptr);
      }
    }
    return release_h1_core(st1, origin, conn);
  }
}

/// Accept a worker's fresh socket only while the borrower still holds its slot. Register before replying.
// local
// effects: (!io !actors !try)
[[nodiscard]] PoolSt coord_h1_opened(PoolSt st, AlPid<PoolReply> holder, int64_t tok, std::optional<hp::Dlsrc> src) {
  const auto fd = al_if(al_is_null(src), [&]() { return nullptr; }, [&]() { return src_handle((*src)); });
  const auto xar_m = holder_lease(st, holder, tok);
  if (const auto* xar_v = al_get_if<LeaseH1>(xar_m)) {
    const auto origin = xar_v->origin;
    const auto prev = xar_v->handle;
    if (al_is_null(prev)) {
      (void)(nullptr);
    } else {
      (void)(net::acr_tcp_close(prev));
    }
    const auto next = track_lease(st, holder, tok, LeaseH1{origin, fd});
    if (_x_acr_rt_pid_alive(holder) && safe_send(holder, H1Opened{tok, src})) {
      return next;
    } else {
      return abandon_h1(next, origin, holder, tok, fd);
    }
  }
  if (al_is_null(fd)) {
    (void)(nullptr);
  } else {
    (void)(net::acr_tcp_close(fd));
  }
  return st;
}

/// Register a newly connected H2Client (or nil on failure) and wake queued H2 waiters.
// local
// effects: (!io !actors !try)
[[nodiscard]] PoolSt coord_h2_register(PoolSt st, std::string origin, std::optional<h2::H2client> client, bool resumed, std::string ticket, AlPid<PoolReply> reply_to, int64_t conn_tok, int64_t reg_tok, int64_t now) {
  const auto ur = untrack_lease(st, reply_to, conn_tok);
  const auto st0 = al_head(ur);
  const auto had_lease = al_tail(ur);
  if ((!al_truthy(had_lease)) || al_truthy(st0.closing)) {
    const auto o0 = al_map_get_or(st0.origins, origin, empty_origin());
    const auto o1 = [&]() -> AlVal {
      if (al_truthy(had_lease)) {
        return originst_with_h2_connecting(
          o0,
          al_if((o0.h2_connecting > int64_t{0}), [&]() { return al_fx_sub(o0.h2_connecting, int64_t{1}); }, [&]() { return int64_t{0}; })
        );
      } else {
        return o0;
      }
    }();
    if (!al_is_null(client)) {
      (void)(close_h2_async((*client)));
    }
    (void)(safe_send(reply_to, CheckoutDenied{reg_tok, "pool closed"}));
    if (al_truthy(had_lease)) {
      return poolst_with_origins(st0, al_put(st0.origins, origin, o1));
    } else {
      return st0;
    }
  } else {
    const auto o0 = al_map_get_or(st0.origins, origin, empty_origin());
    const auto o1 = originst_with_h2_connecting(
      al_if((al_len(ticket) > int64_t{0}), [&]() { return originst_with_ticket(o0, ticket); }, [&]() { return o0; }),
      al_if((o0.h2_connecting > int64_t{0}), [&]() { return al_fx_sub(o0.h2_connecting, int64_t{1}); }, [&]() { return int64_t{0}; })
    );
    if (al_is_null(client)) {
      (void)(safe_send(reply_to, CheckoutDenied{reg_tok, "h2 connect failed"}));
      return h2_wake_waiters(st0, origin, o1, now);
    } else {
      const auto sid = st0.next_h2_id;
      const auto delivered = (_x_acr_rt_pid_alive(reply_to) &&
        safe_send(reply_to, CheckoutH2Use{reg_tok, sid, (*client), false}));
      const auto slot = make_h2slot(sid, client, (al_truthy(delivered) ? int64_t{1} : int64_t{0}), now, nullptr);
      const auto o2 = originst_with_h2_slots(o1, al_cons(slot, o1.h2_slots));
      const auto st_base = poolst_with_h2_conns_opened(
        poolst_with_psk_resumptions(
          poolst_with_connects(
            poolst_with_next_h2_id(st0, al_fx_add(sid, int64_t{1})),
            al_fx_add(st0.connects, int64_t{1})
          ),
          al_if(resumed, [&]() { return al_fx_add(st0.psk_resumptions, int64_t{1}); }, [&]() { return st0.psk_resumptions; })
        ),
        al_fx_add(st0.h2_conns_opened, int64_t{1})
      );
      const auto st1 = [&]() -> AlVal {
        if (al_truthy(delivered)) {
          return track_lease(
            poolst_with_h2_streams_muxed(st_base, al_fx_add(st_base.h2_streams_muxed, int64_t{1})),
            reply_to,
            reg_tok,
            LeaseH2Stream{origin, sid}
          );
        } else {
          return st_base;
        }
      }();
      return h2_wake_waiters(st1, origin, o2, now);
    }
  }
}

/// Update, drain, or evict an H2Slot when one multiplexed stream finishes.
/// health is 'ok (healthy), 'drain (GOAWAY: no new checkouts, close once in-flight == 0), or 'dead (close now).
// local
[[nodiscard]] std::pair<std::optional<h2::H2client>, std::vector<H2Slot>> h2_release_slot(std::vector<H2Slot> slots, int64_t slot_id, AlSym health, bool closing, int64_t now, std::vector<H2Slot> acc) {
  if (al_list_empty(slots)) {
    return std::pair<std::optional<h2::H2client>, std::vector<H2Slot>>{nullptr, al_reverse(acc)};
  } else {
    const auto s = al_head(slots);
    if (!(s.id == slot_id)) {
      return h2_release_slot(al_tail(slots), slot_id, health, closing, now, al_cons(s, acc));
    } else if (al_eq(health, al_sym("dead"))) {
      return std::pair<std::optional<h2::H2client>, std::vector<H2Slot>>{s.client, al_append(al_reverse(acc), al_tail(slots))};
    } else {
      const auto inf = al_if((s.in_flight > int64_t{0}), [&]() { return al_fx_sub(s.in_flight, int64_t{1}); }, [&]() { return int64_t{0}; });
      const auto dr = al_or(
        closing,
        [&]() -> AlVal {
          return al_or(al_eq(health, al_sym("drain")), [&]() -> AlVal { return s.draining; });
        }
      );
      if (al_truthy(dr) && (inf == int64_t{0})) {
        return std::pair<std::optional<h2::H2client>, std::vector<H2Slot>>{s.client, al_append(al_reverse(acc), al_tail(slots))};
      } else {
        const auto s1 = h2slot_with_draining(h2slot_with_last_used_ns(h2slot_with_in_flight(s, inf), now), dr);
        return std::pair<std::optional<h2::H2client>, std::vector<H2Slot>>{nullptr, al_append(al_reverse(acc), al_cons(s1, al_tail(slots)))};
      }
    }
  }
}

/// Release one H2 slot stream lease without untrack (shared by PoolH2Done and holder crash reclamation).
// local
// effects: (!io !actors !try)
[[nodiscard]] PoolSt release_h2_core(PoolSt st, std::string origin, int64_t slot_id, AlSym health, int64_t now) {
  const auto o = al_map_get_or(st.origins, origin, empty_origin());
  const auto res_2 = h2_release_slot(o.h2_slots, slot_id, health, al_truthy(st.closing), now, {});
  const auto dead_cli = al_head(res_2);
  const auto o1 = originst_with_h2_slots(o, al_tail(res_2));
  if (!al_is_null(dead_cli)) {
    (void)(close_h2_async(dead_cli));
  }
  return h2_wake_waiters(st, origin, o1, now);
}

/// Handle completion of one H2 multiplexed stream, supporting graceful GOAWAY drain and fatal eviction.
// local
// effects: (!io !actors !try)
[[nodiscard]] PoolSt coord_h2_done(PoolSt st, std::string origin, int64_t slot_id, AlSym health, bool stale_retry, AlPid<PoolReply> holder, int64_t tok, int64_t now) {
  const auto ur = untrack_lease(st, holder, tok);
  const auto st0 = al_head(ur);
  if (!al_truthy(al_tail(ur))) {
    return st0;
  } else {
    const auto st1 = al_if(stale_retry, [&]() { return poolst_with_stale_retries(st0, al_fx_add(st0.stale_retries, int64_t{1})); }, [&]() { return st0; });
    return release_h2_core(st1, origin, slot_id, health, now);
  }
}

/// Cancel a timed-out checkout waiter from origin's queue and send PoolCancelAck so the caller can drain races.
// local
// effects: (!actors !try)
[[nodiscard]] PoolSt coord_cancel_wait(PoolSt st, std::string origin, bool h2_p, AlPid<PoolReply> who, int64_t tok) {
  const auto st1 = [&]() -> AlVal {
    if (!(al_has(st.origins, origin))) {
      return st;
    } else {
      const auto o = al_get(st.origins, origin);
      const auto o1 = al_if(h2_p, [&]() { return originst_with_h2_waiters(o, drop_waiter(o.h2_waiters, who, tok, {})); }, [&]() { return originst_with_waiters(o, drop_waiter(o.waiters, who, tok, {})); });
      return poolst_with_origins(st, al_put(st.origins, origin, o1));
    }
  }();
  (void)(safe_send(who, PoolCancelAck{tok}));
  return st1;
}

/// Remove exited actor who from all origin waiter queues.
// local
[[nodiscard]] std::unordered_map<std::string, OriginSt> purge_waiters_all(std::unordered_map<std::string, OriginSt> origins, std::vector<std::string> ks, AlPid<PoolReply> who) {
  if (al_list_empty(ks)) {
    return origins;
  } else {
    const auto k = al_head(ks);
    const auto o = al_get(origins, k);
    const auto o1 = originst_with_h2_waiters(
      originst_with_waiters(o, drop_waiters_of(o.waiters, who, {})),
      drop_waiters_of(o.h2_waiters, who, {})
    );
    return purge_waiters_all(al_put(origins, k, o1), al_tail(ks), who);
  }
}

/// Reclaim every active lease held by a crashed/killed caller actor.
// local
// effects: (!io !actors !try)
[[nodiscard]] PoolSt reclaim_leases_loop(PoolSt st, std::unordered_map<int64_t, PoolLease> hm, std::vector<int64_t> ks, int64_t now) {
  if (al_list_empty(ks)) {
    return st;
  } else {
    const auto st1 = [&]() -> AlVal {
      const auto xar_m = al_get(hm, al_head(ks));
      if (const auto* xar_v = al_get_if<LeaseH1>(xar_m)) {
        const auto origin = xar_v->origin;
        const auto fd = xar_v->handle;
        if (al_is_null(fd)) {
          (void)(nullptr);
        } else {
          (void)(net::acr_tcp_close(fd));
        }
        return release_h1_core(st, origin, std::nullopt);
      }
      if (const auto* xar_v = al_get_if<LeaseH2Conn>(xar_m)) {
        const auto origin = xar_v->origin;
        const auto o0 = al_map_get_or(st.origins, origin, empty_origin());
        const auto o1 = originst_with_h2_connecting(
          o0,
          al_if((o0.h2_connecting > int64_t{0}), [&]() { return al_fx_sub(o0.h2_connecting, int64_t{1}); }, [&]() { return int64_t{0}; })
        );
        return h2_wake_waiters(st, origin, o1, now);
      }
      if (const auto* xar_v = al_get_if<LeaseH2Stream>(xar_m)) {
        const auto origin = xar_v->origin;
        const auto sid = xar_v->slot_id;
        return release_h2_core(st, origin, sid, al_sym("ok"), now);
      }
      return nullptr;
    }();
    return reclaim_leases_loop(st1, hm, al_tail(ks), now);
  }
}

/// Handle 'down for a monitored checkout holder, clearing its monitor entry, reclaiming slots, and purging waiters.
// local
// effects: (!io !actors !try)
[[nodiscard]] PoolSt coord_holder_down(PoolSt st, AlPid<PoolReply> who, int64_t now) {
  const auto ls = st.leases;
  const auto hm = al_map_get_or(ls, who, nullptr);
  const auto mon = st.monitored;
  const auto mon1 = al_if(al_has(mon, who), [&]() { return al_del(mon, who); }, [&]() { return mon; });
  const auto origins1 = purge_waiters_all(st.origins, al_map_keys(st.origins), who);
  const auto st0 = poolst_with_monitored(
    poolst_with_origins(
      poolst_with_leases(
        st,
        al_if(al_is_null(hm), [&]() { return ls; }, [&]() { return al_del(ls, who); })
      ),
      origins1
    ),
    mon1
  );
  if (al_is_null(hm)) {
    return st0;
  } else {
    return reclaim_leases_loop(st0, hm, al_map_keys(hm), now);
  }
}

/// Handle PoolClose: close idle connections immediately, drain in-flight requests, and record close waiter.
// local
// effects: (!io !actors !try)
[[nodiscard]] PoolSt coord_begin_close(PoolSt st, AlPid<PoolReply> reply_to, int64_t tok) {
  const auto origins1 = begin_close_origins(st.origins, al_map_keys(st.origins));
  const auto st1 = poolst_with_close_waiters(
    poolst_with_closing(poolst_with_origins(st, origins1), true),
    al_cons(al_cons(reply_to, tok), st.close_waiters)
  );
  return st1;
}

/// Admit existing keys, or make room for a new key within the global cap without disturbing in-flight work.
// local
// effects: (!io !actors !try)
[[nodiscard]] PoolSt coord_checkout(PoolSt st, std::string origin, bool h2_p, AlPid<PoolReply> holder, int64_t tok) {
  const auto os = st.origins;
  const auto full = ((!(al_has(os, origin))) && (al_len(os) >= max_origins()));
  const auto s = al_if((al_truthy(full) && (!al_truthy(st.closing))), [&]() { return evict_origin(st, al_map_keys(os)); }, [&]() { return st; });
  if (al_truthy(s.closing)) {
    (void)(safe_send(holder, CheckoutDenied{tok, "pool closed"}));
    return s;
  } else if (al_truthy(full) && (al_len(s.origins) >= max_origins())) {
    (void)(safe_send(holder, CheckoutDenied{tok, "origin capacity"}));
    return s;
  } else if (h2_p) {
    return coord_checkout_h2(s, origin, holder, tok, net::acr_monotonic_ns());
  } else {
    return coord_checkout_h1(s, origin, holder, tok, net::acr_monotonic_ns());
  }
}

/// Pool coordinator actor loop with automatic idle TTL eviction, holder crash reclamation, and drain-on-close.
// local
// effects: (!io !actors !try)
[[nodiscard]] AlSym pool_coord_loop(PoolSt st) {
  if (al_truthy(st.closing) && origins_drained_p(st.origins, al_map_keys(st.origins))) {
    (void)(ack_close_waiters(st.close_waiters, true));
    return al_sym("closed");
  } else {
    const auto now = net::acr_monotonic_ns();
    const auto idle_ns = al_fx_mul(st.opts.max_idle_ms, int64_t{1000000});
    const auto st0 = al_if(al_truthy(st.closing), [&]() { return st; }, [&]() { return prune_all_origins(st, al_map_keys(st.origins), now); });
    const auto nxt = al_if(al_truthy(st0.closing), [&]() { return int64_t{0}; }, [&]() { return next_evict_ns(st0.origins, al_map_keys(st0.origins), idle_ns, int64_t{0}); });
    const auto wait_ms = [&]() -> AlVal {
      if (nxt == int64_t{0}) {
        return int64_t{60000};
      } else {
        const auto diff = al_fx_sub(nxt, now);
        return clamp_pos(
          al_fx_add(al_fx_div(diff, int64_t{1000000}), int64_t{1}),
          int64_t{1},
          int64_t{1},
          int64_t{60000}
        );
      }
    }();
    const auto xar_msg = al_recv_timeout(wait_ms); // recv-match
    if (al_is_null(xar_msg)) {
      return pool_coord_loop(st0);
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<PoolCheckout>(xar_m)) {
        const auto origin = xar_v->origin;
        const auto h2_p = xar_v->h2_p;
        const auto reply_to = xar_v->reply_to;
        const auto tok = xar_v->tok;
        return pool_coord_loop(coord_checkout(st0, origin, al_truthy(h2_p), reply_to, tok));
      }
      if (const auto* xar_v = al_get_if<PoolH1Opened>(xar_m)) {
        const auto holder = xar_v->holder;
        const auto tok = xar_v->tok;
        const auto src = xar_v->conn;
        return pool_coord_loop(coord_h1_opened(st0, holder, tok, src));
      }
      if (const auto* xar_v = al_get_if<PoolWaitCancel>(xar_m)) {
        const auto origin = xar_v->origin;
        const auto h2_p = xar_v->h2_p;
        const auto who = xar_v->reply_to;
        const auto tok = xar_v->tok;
        return pool_coord_loop(coord_cancel_wait(st0, origin, al_truthy(h2_p), who, tok));
      }
      if (const auto* xar_v = al_get_if<PoolReleaseH1>(xar_m)) {
        const auto origin = xar_v->origin;
        const auto conn = xar_v->conn;
        const auto connected = xar_v->connected;
        const auto resumed = xar_v->resumed;
        const auto stale_retry = xar_v->stale_retry;
        const auto ticket = xar_v->ticket;
        const auto holder = xar_v->holder;
        const auto tok = xar_v->tok;
        return pool_coord_loop(
          coord_release_h1(
            st0,
            origin,
            conn,
            al_truthy(connected),
            al_truthy(resumed),
            al_truthy(stale_retry),
            ticket,
            holder,
            tok
          )
        );
      }
      if (const auto* xar_v = al_get_if<PoolH2Register>(xar_m)) {
        const auto origin = xar_v->origin;
        const auto client = xar_v->client;
        const auto resumed = xar_v->resumed;
        const auto ticket = xar_v->ticket;
        const auto reply_to = xar_v->reply_to;
        const auto conn_tok = xar_v->conn_tok;
        const auto reg_tok = xar_v->reg_tok;
        return pool_coord_loop(
          coord_h2_register(
            st0,
            origin,
            client,
            al_truthy(resumed),
            ticket,
            reply_to,
            conn_tok,
            reg_tok,
            net::acr_monotonic_ns()
          )
        );
      }
      if (const auto* xar_v = al_get_if<PoolH2Done>(xar_m)) {
        const auto origin = xar_v->origin;
        const auto slot_id = xar_v->slot_id;
        const auto health = xar_v->health;
        const auto stale_retry = xar_v->stale_retry;
        const auto holder = xar_v->holder;
        const auto tok = xar_v->tok;
        return pool_coord_loop(
          coord_h2_done(
            st0,
            origin,
            slot_id,
            health,
            al_truthy(stale_retry),
            holder,
            tok,
            net::acr_monotonic_ns()
          )
        );
      }
      if (const auto* xar_v = al_get_if<PoolStatsReq>(xar_m)) {
        const auto reply_to = xar_v->reply_to;
        const auto tok = xar_v->tok;
        const auto st1 = al_if(al_truthy(st0.closing), [&]() { return st0; }, [&]() { return prune_all_origins(st0, al_map_keys(st0.origins), net::acr_monotonic_ns()); });
        (void)(safe_send(reply_to, PoolStatsRes{tok, build_stats(st1)}));
        return pool_coord_loop(st1);
      }
      if (const auto* xar_v = al_get_if<PoolClose>(xar_m)) {
        const auto reply_to = xar_v->reply_to;
        const auto tok = xar_v->tok;
        return pool_coord_loop(coord_begin_close(st0, reply_to, tok));
      }
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        return pool_coord_loop(coord_holder_down(st0, p, net::acr_monotonic_ns()));
      }
      return {};
    }
  }
}

/// Fold raw (name . value) response headers into a lowercase map, joining duplicates with ", ".
// local
[[nodiscard]] std::unordered_map<std::string, std::string> ex_headers_to_map(std::vector<std::pair<std::string, std::string>> hl, std::unordered_map<std::string, std::string> acc) {
  if (al_list_empty(hl)) {
    return acc;
  } else {
    const auto k = hp::http_ascii_lower(al_head(al_head(hl)));
    const auto v = al_tail(al_head(hl));
    return ex_headers_to_map(
      al_tail(hl),
      al_put(acc, k, al_if(al_has(acc, k), [&]() { return al_cat(al_get(acc, k), ", ", v); }, [&]() { return v; }))
    );
  }
}

/// Extract strongly-typed HttpPoolResp fields from a deadline-bounded HttpRespEx record.
// local
[[nodiscard]] HttpPoolResp resp_ex_to_struct(hc::Httprespex rp, bool reused, bool resumed) {
  return make_httppoolresp(
    hc::httprespex_status(rp),
    ex_headers_to_map(hc::httprespex_header_list(rp), {}),
    hc::httprespex_body(rp),
    reused,
    resumed,
    "http/1.1"
  );
}

/// Return ticket when it holds a valid unexpired ACT1 client ticket (after its 32-byte scope prefix), else "".
// local
// effects: !io
[[nodiscard]] std::string fresh_ticket_or_empty(std::string ticket) {
  if (al_len(ticket) <= int64_t{36}) {
    return "";
  } else {
    const auto now0 = asn1::x509_now_seconds();
    const auto body = al_sub(ticket, int64_t{32}, al_len(ticket));
    const auto d0 = al_if((now0 < int64_t{0}), [&]() { return nullptr; }, [&]() { return psk::tls_psk_decode_client_ticket(body, now0); });
    const auto d1 = al_if((al_is_null(d0) && (now0 >= int64_t{0})), [&]() { return psk::tls_psk_decode_client_ticket(body, al_fx_add(now0, int64_t{1})); }, [&]() { return d0; });
    if ((!al_is_null(d1)) &&
      al_truthy(psk::tls_psk_client_fresh_p(
        d1,
        al_if(al_is_null(d0), [&]() { return al_fx_add(now0, int64_t{1}); }, [&]() { return now0; })
      ))) {
      return ticket;
    } else {
      return "";
    }
  }
}

/// Overlay keys from src onto dst.
// local
[[nodiscard]] std::unordered_map<AlSym, std::string> merge_sym_map(std::unordered_map<AlSym, std::string> dst, std::unordered_map<AlSym, std::string> src, std::vector<AlSym> ks) {
  if (al_list_empty(ks)) {
    return dst;
  } else {
    return merge_sym_map(al_put(dst, al_head(ks), al_get(src, al_head(ks))), src, al_tail(ks));
  }
}

/// Merge caller TLS options with optional validated PSK ticket and ALPN override.
/// Single-use 'ephemeral-seed is stripped so pooled connections and retries always use fresh OS CSPRNG entropy.
// local
// effects: !io
[[nodiscard]] std::unordered_map<AlSym, std::string> build_tls_opts(std::unordered_map<AlSym, std::string> base, std::optional<std::unordered_map<AlSym, std::string>> override_, std::string ticket, std::string alpn) {
  const auto m0 = al_del(al_if(al_is_null(override_), [&]() { return base; }, [&]() { return merge_sym_map(base, (*override_), al_map_keys(override_)); }), al_sym("ephemeral-seed"));
  const auto m1 = al_if((al_len(alpn) > int64_t{0}), [&]() { return al_put(m0, al_sym("alpn"), alpn); }, [&]() { return m0; });
  const auto tkt = fresh_ticket_or_empty(ticket);
  if (al_len(tkt) > int64_t{0}) {
    return al_put(m1, al_sym("session-ticket"), tkt);
  } else {
    return m1;
  }
}

/// Release an H1 connection back to coord, closing it locally if coord is unreachable.
// local
// effects: (!io !actors !try)
[[nodiscard]] bool send_release_h1(AlPid<PoolCmd> coord, std::string origin, std::optional<IdleConn> conn, bool connected, bool resumed, bool stale_retry, std::string ticket, AlPid<PoolReply> me, int64_t tok) {
  if (safe_send(
    coord,
    PoolReleaseH1{origin, conn, connected, resumed, stale_retry, ticket, me, tok}
  )) {
    return true;
  } else {
    if (!al_is_null(conn)) {
      (void)(close_idle_conn((*conn)));
    }
    return false;
  }
}

/// Connect in an independent worker so borrower exit during a dial or TLS handshake cannot orphan the socket.
/// Delivery to the coordinator transfers ownership, not to the borrower until its lease has the handle.
// local
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] bool open_h1_worker(AlPid<PoolCmd> coord, AlPid<PoolReply> holder, int64_t tok, std::string host, int64_t port, std::optional<std::unordered_map<AlSym, std::string>> topts, int64_t dl) {
  const auto ms = ms_left(dl);
  const std::optional<hp::Dlsrc> src = [&]() -> AlVal {
    if (ms <= int64_t{0}) {
      return nullptr;
    } else if (al_is_null(topts)) {
      const auto fd = net::acr_tcp_connect_opt(host, port, ms);
      if (al_is_null(fd)) {
        return nullptr;
      } else {
        return hp::dlfd(fd);
      }
    } else {
      const auto c = hc::tls_connect_safe(
        host,
        port,
        al_map_get_or(topts, al_sym("sni"), host),
        al_put(topts, al_sym("timeout-ms"), al_str(ms))
      );
      if (al_is_null(c)) {
        return nullptr;
      } else {
        return hp::dltls(c);
      }
    }
  }();
  if (safe_send(coord, PoolH1Opened{holder, tok, src}) && _x_acr_rt_pid_alive(coord)) {
    return true;
  } else if (al_is_null(src)) {
    return false;
  } else {
    return al_truthy(net::acr_tcp_close(src_handle((*src))));
  }
}

/// Fence a raced fresh grant after giving up its lease, so its reply cannot accumulate in the mailbox.
// local
// effects: !actors
[[nodiscard]] bool drain_h1_open(int64_t tok) {
  const auto xar_msg = al_recv_timeout(int64_t{2000}); // recv-match
  if (al_is_null(xar_msg)) {
    return false;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<H1Opened>(xar_m)) {
      const auto t0 = xar_v->tok;
      if (t0 == tok) {
        return drain_h1_open(tok);
      }
    }
    if (const auto* xar_v = al_get_if<PoolCancelAck>(xar_m)) {
      const auto t0 = xar_v->tok;
      if (t0 == tok) {
        return true;
      }
    }
    return false;
  }
}

/// Wait for a registered fresh connection within the exchange deadline.
// local
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<hp::Dlsrc> open_h1(AlPid<PoolCmd> coord, std::string origin, AlPid<PoolReply> holder, int64_t tok, std::string host, int64_t port, std::optional<std::unordered_map<AlSym, std::string>> topts, int64_t dl) {
  if (ms_left(dl) <= int64_t{0}) {
    return std::nullopt;
  } else {
    (void)(al_spawn(open_h1_worker, al_list(coord, holder, tok, host, port, topts, dl)));
    const auto left = ms_left(dl);
    const auto xar_msg = al_recv_timeout(left); // recv-match
    if (al_is_null(xar_msg)) {
      (void)(send_release_h1(coord, origin, std::nullopt, false, false, false, "", holder, tok));
      if (safe_send(coord, PoolWaitCancel{origin, false, holder, tok}) && _x_acr_rt_pid_alive(coord)) {
        (void)(drain_h1_open(tok));
      }
      return std::nullopt;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<H1Opened>(xar_m)) {
        const auto t0 = xar_v->tok;
        const auto src = xar_v->conn;
        if (t0 == tok) {
          return src;
        }
      }
      return std::nullopt;
    }
  }
}

/// Execute one HTTP/1.1 exchange under deadline-ns; returns #(resp keep-alive stale-0byte-eof).
/// Enforces absolute deadline-ns across write and every read; marks stale only on 0-byte EOF/reset before deadline.
// local
// effects: !io
[[nodiscard]] std::tuple<std::optional<HttpPoolResp>, bool, bool> exchange_http(int64_t fd, std::string host, int64_t port, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body, int64_t deadline_ns, int64_t cap, bool reused) {
  if (ms_left(deadline_ns) <= int64_t{0}) {
    return std::make_tuple(std::nullopt, false, false);
  } else {
    const auto wire = hc::format_http_request_wire(host, port, method, path, headers, body, true);
    const auto r = exchange_ex(hp::dlfd(fd), wire, method, deadline_ns, int64_t{65536}, cap);
    const auto rp = hc::httpreadex_resp(r);
    const auto tg = hc::httpreadex_tag(r);
    if (!al_is_null(rp)) {
      return std::make_tuple(
        resp_ex_to_struct(rp, reused, false),
        al_truthy(hc::httprespex_keep_alive(rp)),
        false
      );
    } else {
      return std::make_tuple(
        std::nullopt,
        false,
        (reused &&
          (al_eq(tg, al_sym("closed")) ||
            (al_eq(tg, al_sym("reset0")) && (ms_left(deadline_ns) > int64_t{5}))))
      );
    }
  }
}

/// Execute one HTTPS exchange under deadline-ns; returns #(resp keep-alive next-conn ticket stale-0byte-eof).
/// Enforces absolute deadline-ns across write and every read; marks stale only on 0-byte EOF/reset before deadline.
// local
// effects: !io
[[nodiscard]] std::tuple<std::optional<HttpPoolResp>, bool, tls::Tlsconnection, std::string, bool> exchange_https(tls::Tlsconnection conn, std::string host, int64_t port, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body, int64_t deadline_ns, int64_t cap, bool reused, bool resumed) {
  if (ms_left(deadline_ns) <= int64_t{0}) {
    return std::make_tuple(std::nullopt, false, conn, "", false);
  } else {
    const auto wire = hc::format_http_request_wire(host, port, method, path, headers, body, true);
    const auto r = exchange_ex(hp::dltls(conn), wire, method, deadline_ns, int64_t{65536}, cap);
    const auto rp = hc::httpreadex_resp(r);
    const auto tg = hc::httpreadex_tag(r);
    const auto c3 = [&]() -> AlVal {
      (void)(hc::httpreadex_src(r));
      if (false) {
        return c;
      }
      return conn;
    }();
    const auto tkt = tls::acr_tls_take_ticket(c3);
    if (!al_is_null(rp)) {
      return std::make_tuple(
        resp_ex_to_struct(rp, reused, resumed),
        al_truthy(hc::httprespex_keep_alive(rp)),
        c3,
        tkt,
        false
      );
    } else {
      return std::make_tuple(
        std::nullopt,
        false,
        c3,
        tkt,
        (reused &&
          (al_eq(tg, al_sym("closed")) ||
            (al_eq(tg, al_sym("reset0")) && (ms_left(deadline_ns) > int64_t{5}))))
      );
    }
  }
}

/// Perform one fresh HTTP/1.1 connect + exchange under deadline-ns and release back to pool.
// local
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<HttpPoolResp> run_fresh_http(AlPid<PoolCmd> coord, std::string origin, std::string host, int64_t port, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body, int64_t deadline_ns, int64_t cap, int64_t idle_ns, bool stale_retry, AlPid<PoolReply> me, int64_t tok) {
  (void)(open_h1(coord, origin, me, tok, host, port, std::nullopt, deadline_ns));
  if (false) {
    const auto ex = exchange_http(fd, host, port, method, path, headers, body, deadline_ns, cap, false);
    const auto resp = al_at_c<0>(ex);
    const auto ka = al_at_c<1>(ex);
    const auto ret = al_if(((!al_is_null(resp)) && al_truthy(ka)), [&]() { return IdleTcp{fd, al_fx_add(net::acr_monotonic_ns(), idle_ns)}; }, [&]() { return nullptr; });
    if (al_is_null(ret)) {
      (void)(net::acr_tcp_close(fd));
    }
    (void)(send_release_h1(coord, origin, ret, true, false, stale_retry, "", me, tok));
    return resp;
  }
  (void)(send_release_h1(coord, origin, std::nullopt, false, false, stale_retry, "", me, tok));
  return std::nullopt;
}

/// Perform one fresh HTTPS (TLS 1.3 + optional PSK ticket) connect + exchange under deadline-ns and release.
// local
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<HttpPoolResp> run_fresh_https(AlPid<PoolCmd> coord, std::string origin, std::string host, int64_t port, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body, int64_t deadline_ns, int64_t cap, int64_t idle_ns, std::unordered_map<AlSym, std::string> topts, std::string ticket, bool stale_retry, AlPid<PoolReply> me, int64_t tok) {
  (void)(open_h1(
    coord,
    origin,
    me,
    tok,
    host,
    port,
    build_tls_opts(topts, std::nullopt, ticket, "http/1.1"),
    deadline_ns
  ));
  if (false) {
    const auto resumed = tls::acr_tls_resumed(conn);
    const auto ex = exchange_https(
      conn,
      host,
      port,
      method,
      path,
      headers,
      body,
      deadline_ns,
      cap,
      false,
      al_truthy(resumed)
    );
    const auto resp = al_at_c<0>(ex);
    const auto ka = al_at_c<1>(ex);
    const auto c3 = al_at_c<2>(ex);
    const auto tkt = al_at_c<3>(ex);
    const auto ret = al_if(((!al_is_null(resp)) && al_truthy(ka)), [&]() { return IdleTls{c3, al_fx_add(net::acr_monotonic_ns(), idle_ns)}; }, [&]() { return nullptr; });
    if (al_is_null(ret)) {
      (void)(al_try([=]() -> bool {
        return al_truthy(tls::acr_tls_close(c3));
      }));
    }
    (void)(send_release_h1(coord, origin, ret, true, al_truthy(resumed), stale_retry, tkt, me, tok));
    return resp;
  }
  (void)(send_release_h1(coord, origin, std::nullopt, false, false, stale_retry, "", me, tok));
  return std::nullopt;
}

/// Drain any racing H1 checkout reply delivered before PoolCancelAck, returning resources cleanly.
// local
// effects: (!io !actors !try)
[[nodiscard]] bool drain_cancel_h1(AlPid<PoolCmd> coord, std::string origin, int64_t idle_ns, AlPid<PoolReply> me, int64_t tok) {
  const auto xar_msg = al_recv_timeout(int64_t{2000}); // recv-match
  if (al_is_null(xar_msg)) {
    return false;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<PoolCancelAck>(xar_m)) {
      const auto t0 = xar_v->tok;
      if (t0 == tok) {
        return true;
      }
    }
    if (const auto* xar_v = al_get_if<CheckoutTcp>(xar_m)) {
      const auto t0 = xar_v->tok;
      const auto fd = xar_v->fd;
      if (t0 == tok) {
        (void)(send_release_h1(
          coord,
          origin,
          IdleTcp{fd, al_fx_add(net::acr_monotonic_ns(), idle_ns)},
          false,
          false,
          false,
          "",
          me,
          tok
        ));
        return drain_cancel_h1(coord, origin, idle_ns, me, tok);
      }
    }
    if (const auto* xar_v = al_get_if<CheckoutTls>(xar_m)) {
      const auto t0 = xar_v->tok;
      const auto c = xar_v->conn;
      const auto tkt = xar_v->ticket;
      if (t0 == tok) {
        (void)(send_release_h1(
          coord,
          origin,
          IdleTls{c, al_fx_add(net::acr_monotonic_ns(), idle_ns)},
          false,
          false,
          false,
          tkt,
          me,
          tok
        ));
        return drain_cancel_h1(coord, origin, idle_ns, me, tok);
      }
    }
    if (const auto* xar_v = al_get_if<CheckoutFresh>(xar_m)) {
      const auto t0 = xar_v->tok;
      if (t0 == tok) {
        (void)(send_release_h1(coord, origin, std::nullopt, false, false, false, "", me, tok));
        return drain_cancel_h1(coord, origin, idle_ns, me, tok);
      }
    }
    if (const auto* xar_v = al_get_if<CheckoutDenied>(xar_m)) {
      const auto t0 = xar_v->tok;
      if (t0 == tok) {
        return drain_cancel_h1(coord, origin, idle_ns, me, tok);
      }
    }
    return false;
  }
}

/// Execute an HTTP/1.1 or HTTPS request under deadline-ns, retrying strictly on 0-byte stale keep-alive EOF/reset.
// local
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<HttpPoolResp> exec_h1(HttpPool pool, std::string origin, bool https_p, std::string host, int64_t port, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body, int64_t deadline_ns, int64_t cap, std::unordered_map<AlSym, std::string> topts) {
  const auto coord = pool.coord;
  const auto idle_ns = al_fx_mul(pool.opts.max_idle_ms, int64_t{1000000});
  const auto tok = next_tok(pool);
  const auto w_ms = ms_left(deadline_ns);
  const AlPid<PoolReply> me = al_self();
  if ((tok < int64_t{0}) ||
    (w_ms <= int64_t{0}) ||
    (!(safe_send(coord, PoolCheckout{origin, false, me, tok})))) {
    return std::nullopt;
  } else {
    const auto co = [&]() -> AlVal {
      const auto xar_msg = al_recv_timeout(w_ms); // recv-match
      if (al_is_null(xar_msg)) {
        (void)(safe_send(coord, PoolWaitCancel{origin, false, me, tok}));
        (void)(drain_cancel_h1(coord, origin, idle_ns, me, tok));
        return CheckoutDenied{tok, "checkout timeout"};
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (const auto* xar_v = al_get_if<CheckoutTcp>(xar_m)) {
          const auto t0 = xar_v->tok;
          const auto fd = xar_v->fd;
          if (t0 == tok) {
            return CheckoutTcp{t0, fd};
          }
        }
        if (const auto* xar_v = al_get_if<CheckoutTls>(xar_m)) {
          const auto t0 = xar_v->tok;
          const auto c = xar_v->conn;
          const auto tkt = xar_v->ticket;
          if (t0 == tok) {
            return CheckoutTls{t0, c, tkt};
          }
        }
        if (const auto* xar_v = al_get_if<CheckoutFresh>(xar_m)) {
          const auto t0 = xar_v->tok;
          const auto tkt = xar_v->ticket;
          if (t0 == tok) {
            return CheckoutFresh{t0, tkt};
          }
        }
        if (const auto* xar_v = al_get_if<CheckoutDenied>(xar_m)) {
          const auto t0 = xar_v->tok;
          const auto r = xar_v->reason;
          if (t0 == tok) {
            return CheckoutDenied{t0, r};
          }
        }
        return nullptr;
      }
    }();
    const auto xar_m = co;
    if (const auto* xar_v = al_get_if<CheckoutFresh>(xar_m)) {
      const auto tkt = xar_v->ticket;
      if (https_p) {
        return run_fresh_https(
          coord,
          origin,
          host,
          port,
          method,
          path,
          headers,
          body,
          deadline_ns,
          cap,
          idle_ns,
          topts,
          tkt,
          false,
          me,
          tok
        );
      } else {
        return run_fresh_http(
          coord,
          origin,
          host,
          port,
          method,
          path,
          headers,
          body,
          deadline_ns,
          cap,
          idle_ns,
          false,
          me,
          tok
        );
      }
    }
    if (const auto* xar_v = al_get_if<CheckoutTcp>(xar_m)) {
      const auto fd = xar_v->fd;
      const auto ex = exchange_http(fd, host, port, method, path, headers, body, deadline_ns, cap, true);
      const auto resp = al_at_c<0>(ex);
      const auto ka = al_at_c<1>(ex);
      const auto stale = al_at_c<2>(ex);
      if (!al_is_null(resp)) {
        const auto ret = al_if(al_truthy(ka), [&]() { return IdleTcp{fd, al_fx_add(net::acr_monotonic_ns(), idle_ns)}; }, [&]() { return nullptr; });
        if (al_is_null(ret)) {
          (void)(net::acr_tcp_close(fd));
        }
        (void)(send_release_h1(coord, origin, ret, false, false, false, "", me, tok));
        return resp;
      } else if (al_truthy(stale) && idempotent_method_p(method) && (ms_left(deadline_ns) > int64_t{0})) {
        (void)(net::acr_tcp_close(fd));
        return run_fresh_http(
          coord,
          origin,
          host,
          port,
          method,
          path,
          headers,
          body,
          deadline_ns,
          cap,
          idle_ns,
          true,
          me,
          tok
        );
      } else {
        (void)(net::acr_tcp_close(fd));
        (void)(send_release_h1(coord, origin, std::nullopt, false, false, false, "", me, tok));
        return std::nullopt;
      }
    }
    if (const auto* xar_v = al_get_if<CheckoutTls>(xar_m)) {
      const auto conn = xar_v->conn;
      const auto cached_tkt = xar_v->ticket;
      const auto ex = exchange_https(
        conn,
        host,
        port,
        method,
        path,
        headers,
        body,
        deadline_ns,
        cap,
        true,
        false
      );
      const auto resp = al_at_c<0>(ex);
      const auto ka = al_at_c<1>(ex);
      const auto c3 = al_at_c<2>(ex);
      const auto tkt = al_at_c<3>(ex);
      const auto stale = al_at_c<4>(ex);
      const auto best_tkt = al_if((al_len(tkt) > int64_t{0}), [&]() { return tkt; }, [&]() { return cached_tkt; });
      if (!al_is_null(resp)) {
        const auto ret = al_if(al_truthy(ka), [&]() { return IdleTls{c3, al_fx_add(net::acr_monotonic_ns(), idle_ns)}; }, [&]() { return nullptr; });
        if (al_is_null(ret)) {
          (void)(al_try([=]() -> bool {
            return al_truthy(tls::acr_tls_close(c3));
          }));
        }
        (void)(send_release_h1(coord, origin, ret, false, false, false, best_tkt, me, tok));
        return resp;
      } else if (al_truthy(stale) && idempotent_method_p(method) && (ms_left(deadline_ns) > int64_t{0})) {
        (void)(al_try([=]() -> bool {
          return al_truthy(tls::acr_tls_close(c3));
        }));
        return run_fresh_https(
          coord,
          origin,
          host,
          port,
          method,
          path,
          headers,
          body,
          deadline_ns,
          cap,
          idle_ns,
          topts,
          best_tkt,
          true,
          me,
          tok
        );
      } else {
        (void)(al_try([=]() -> bool {
          return al_truthy(tls::acr_tls_close(c3));
        }));
        (void)(send_release_h1(coord, origin, std::nullopt, false, false, false, best_tkt, me, tok));
        return std::nullopt;
      }
    }
    return std::nullopt;
  }
}

/// Open one fresh HTTP/2 client connection (h2c or TLS 1.3 ALPN h2) under deadline-ns; a non-empty auth is the
/// RFC 9113 :authority (else host:port for h2c, sni:port for h2).
// local
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::tuple<std::optional<h2::H2client>, bool, std::string> connect_h2_one(bool tls_p, std::string host, std::string auth, int64_t port, std::unordered_map<AlSym, std::string> topts, std::string ticket, int64_t deadline_ns, int64_t cap) {
  const auto c_ms = ms_left(deadline_ns);
  if (c_ms <= int64_t{0}) {
    return std::make_tuple(std::nullopt, false, "");
  } else if (!tls_p) {
    const auto fd = net::acr_tcp_connect_opt(host, port, c_ms);
    if (al_is_null(fd)) {
      return std::make_tuple(std::nullopt, false, "");
    } else {
      return std::make_tuple(
        h2::acr_h2_connect_transport_opts(
          h2::acr_h2_tcp_transport(fd),
          al_if((al_len(auth) > int64_t{0}), [&]() { return auth; }, [&]() { return al_cat(host, ":", al_str(port)); }),
          "http",
          cap
        ),
        false,
        ""
      );
    }
  } else {
    const auto sni = al_map_get_or(topts, al_sym("sni"), host);
    const auto copts0 = build_tls_opts(topts, std::nullopt, ticket, "h2");
    const auto copts = al_put(copts0, al_sym("timeout-ms"), al_str(c_ms));
    const auto conn = hc::tls_connect_safe(host, port, sni, copts);
    if (al_is_null(conn)) {
      return std::make_tuple(std::nullopt, false, "");
    } else if (!(al_equal(tls::acr_tls_alpn(conn), "h2"))) {
      (void)(al_try([=]() -> bool {
        return al_truthy(tls::acr_tls_close(conn));
      }));
      return std::make_tuple(std::nullopt, false, "");
    } else {
      const auto resumed = tls::acr_tls_resumed(conn);
      const auto tkt = tls::acr_tls_take_ticket(conn);
      const auto sp = gt::tls_split(conn);
      if (al_is_null(sp)) {
        (void)(al_try([=]() -> bool {
          return al_truthy(tls::acr_tls_close(conn));
        }));
        return std::make_tuple(std::nullopt, al_truthy(resumed), tkt);
      } else {
        const auto a1 = al_if((al_len(auth) > int64_t{0}), [&]() { return auth; }, [&]() { return al_cat(al_if((al_len(sni) > int64_t{0}), [&]() { return sni; }, [&]() { return host; }), ":", al_str(port)); });
        const auto cli = h2::acr_h2_connect_transport_opts(al_head(sp), a1, "https", cap);
        return std::make_tuple(cli, al_truthy(resumed), tkt);
      }
    }
  }
}

/// Drain any racing H2 checkout reply delivered before PoolCancelAck, returning slots cleanly.
// local
// effects: (!io !actors !try)
[[nodiscard]] bool drain_cancel_h2(AlPid<PoolCmd> coord, std::string origin, AlPid<PoolReply> me, int64_t tok) {
  const auto xar_msg = al_recv_timeout(int64_t{2000}); // recv-match
  if (al_is_null(xar_msg)) {
    return false;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<PoolCancelAck>(xar_m)) {
      const auto t0 = xar_v->tok;
      if (t0 == tok) {
        return true;
      }
    }
    if (const auto* xar_v = al_get_if<CheckoutH2Use>(xar_m)) {
      const auto t0 = xar_v->tok;
      const auto sid = xar_v->slot_id;
      if (t0 == tok) {
        (void)(safe_send(coord, PoolH2Done{origin, sid, al_sym("ok"), false, me, tok}));
        return drain_cancel_h2(coord, origin, me, tok);
      }
    }
    if (const auto* xar_v = al_get_if<CheckoutH2Connect>(xar_m)) {
      const auto t0 = xar_v->tok;
      if (t0 == tok) {
        (void)(safe_send(coord, PoolH2Register{origin, std::nullopt, false, "", me, tok, tok}));
        return drain_cancel_h2(coord, origin, me, tok);
      }
    }
    if (const auto* xar_v = al_get_if<CheckoutDenied>(xar_m)) {
      const auto t0 = xar_v->tok;
      if (t0 == tok) {
        return drain_cancel_h2(coord, origin, me, tok);
      }
    }
    return false;
  }
}

/// Execute an HTTP/2 request under one overall deadline-ns, with stream-isolated timeouts and GOAWAY drain.
// local
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<HttpPoolResp> exec_h2(HttpPool pool, std::string origin, bool tls_p, std::string host, std::string auth, int64_t port, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body, int64_t deadline_ns, int64_t cap, std::unordered_map<AlSym, std::string> topts, bool can_retry) {
  const auto coord = pool.coord;
  const auto tok = next_tok(pool);
  const auto w_ms = ms_left(deadline_ns);
  const AlPid<PoolReply> me = al_self();
  if ((tok < int64_t{0}) ||
    (w_ms <= int64_t{0}) ||
    (!(safe_send(coord, PoolCheckout{origin, true, me, tok})))) {
    return std::nullopt;
  } else {
    const auto co = [&]() -> AlVal {
      const auto xar_msg = al_recv_timeout(w_ms); // recv-match
      if (al_is_null(xar_msg)) {
        (void)(safe_send(coord, PoolWaitCancel{origin, true, me, tok}));
        (void)(drain_cancel_h2(coord, origin, me, tok));
        return CheckoutDenied{tok, "checkout timeout"};
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (const auto* xar_v = al_get_if<CheckoutH2Use>(xar_m)) {
          const auto t0 = xar_v->tok;
          const auto sid = xar_v->slot_id;
          const auto cli = xar_v->client;
          const auto reused = xar_v->reused;
          if (t0 == tok) {
            return CheckoutH2Use{t0, sid, cli, al_truthy(reused)};
          }
        }
        if (const auto* xar_v = al_get_if<CheckoutH2Connect>(xar_m)) {
          const auto t0 = xar_v->tok;
          const auto tkt = xar_v->ticket;
          if (t0 == tok) {
            return CheckoutH2Connect{t0, tkt};
          }
        }
        if (const auto* xar_v = al_get_if<CheckoutDenied>(xar_m)) {
          const auto t0 = xar_v->tok;
          const auto r = xar_v->reason;
          if (t0 == tok) {
            return CheckoutDenied{t0, r};
          }
        }
        return nullptr;
      }
    }();
    const auto xar_m = co;
    if (const auto* xar_v = al_get_if<CheckoutH2Connect>(xar_m)) {
      const auto tkt = xar_v->ticket;
      const auto cr = connect_h2_one(tls_p, host, auth, port, topts, tkt, deadline_ns, cap);
      const auto cli = al_at_c<0>(cr);
      const auto resumed = al_at_c<1>(cr);
      const auto tkt1 = al_at_c<2>(cr);
      const auto tok2 = next_tok(pool);
      const auto r_ms = ms_left(deadline_ns);
      if (tok2 < int64_t{0}) {
        if (!al_is_null(cli)) {
          (void)(close_h2_async(cli));
        }
        (void)(safe_send(coord, PoolH2Register{origin, std::nullopt, false, "", me, tok, int64_t{0}}));
        return std::nullopt;
      } else if (!(safe_send(coord, PoolH2Register{origin, cli, al_truthy(resumed), tkt1, me, tok, tok2}))) {
        if (!al_is_null(cli)) {
          (void)(close_h2_async(cli));
        }
        return std::nullopt;
      } else {
        const auto reg = [&]() -> AlVal {
          const auto xar_msg = al_recv_timeout(al_if((r_ms > int64_t{0}), [&]() { return r_ms; }, [&]() { return int64_t{500}; })); // recv-match
          if (al_is_null(xar_msg)) {
            (void)(safe_send(coord, PoolWaitCancel{origin, true, me, tok2}));
            (void)(drain_cancel_h2(coord, origin, me, tok2));
            return CheckoutDenied{tok2, "register timeout"};
          } else {
            const auto xar_m_2 = al_at_c<1>(xar_msg);
            if (const auto* xar_v_2 = al_get_if<CheckoutH2Use>(xar_m_2)) {
              const auto t0 = xar_v_2->tok;
              const auto sid = xar_v_2->slot_id;
              const auto c0 = xar_v_2->client;
              const auto reused = xar_v_2->reused;
              if (t0 == tok2) {
                return CheckoutH2Use{t0, sid, c0, al_truthy(reused)};
              }
            }
            if (const auto* xar_v_2 = al_get_if<CheckoutDenied>(xar_m_2)) {
              const auto t0 = xar_v_2->tok;
              const auto r = xar_v_2->reason;
              if (t0 == tok2) {
                return CheckoutDenied{t0, r};
              }
            }
            return nullptr;
          }
        }();
        const auto xar_m_2 = reg;
        if (const auto* xar_v_2 = al_get_if<CheckoutH2Use>(xar_m_2)) {
          const auto sid = xar_v_2->slot_id;
          const auto c0 = xar_v_2->client;
          const auto reused = xar_v_2->reused;
          return run_h2_on_slot(
            pool,
            origin,
            tls_p,
            host,
            auth,
            port,
            method,
            path,
            headers,
            body,
            deadline_ns,
            cap,
            topts,
            sid,
            c0,
            al_truthy(reused),
            al_truthy(resumed),
            can_retry,
            me,
            tok2
          );
        }
        return std::nullopt;
      }
    }
    if (const auto* xar_v = al_get_if<CheckoutH2Use>(xar_m)) {
      const auto sid = xar_v->slot_id;
      const auto cli = xar_v->client;
      const auto reused = xar_v->reused;
      return run_h2_on_slot(
        pool,
        origin,
        tls_p,
        host,
        auth,
        port,
        method,
        path,
        headers,
        body,
        deadline_ns,
        cap,
        topts,
        sid,
        cli,
        al_truthy(reused),
        false,
        can_retry,
        me,
        tok
      );
    }
    return std::nullopt;
  }
}

/// Run one H2 request strictly within deadline-ns, cancelling the stream via RST_STREAM on timeout.
// local
// effects: (!io !actors)
[[nodiscard]] h2::H2result h2_request_until(h2::H2client cli, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body, int64_t deadline_ns) {
  const auto a_ms = ms_left(deadline_ns);
  if (a_ms <= int64_t{0}) {
    return h2::h2err("request timeout");
  } else {
    const auto h = h2::acr_h2_request_async_within(cli, method, path, headers, body, a_ms);
    const auto sid = h2::h2streamhandle_stream_id(h);
    if (sid < int64_t{0}) {
      return h2::h2err("stream failed to start");
    } else {
      const auto r_ms = ms_left(deadline_ns);
      const auto r = al_if((r_ms <= int64_t{0}), [&]() { return h2::h2err("request timeout"); }, [&]() { return h2::acr_h2_await(h, r_ms); });
      (void)(r);
      if (false) {
        if (al_equal(d, "request timeout")) {
          (void)(h2::acr_h2_cancel_stream(cli, sid));
        }
        return r;
      }
      return r;
    }
  }
}

/// Execute one HTTP/2 stream on a checked-out H2Slot:
///   - per-stream timeout / RST_STREAM keeps the shared H2 connection healthy ('ok), never killing siblings
///   - GOAWAY marks the slot draining ('drain) so sibling streams <= last-stream-id finish cleanly
///   - fatal transport/protocol errors evict & close immediately ('dead)
// local
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<HttpPoolResp> run_h2_on_slot(HttpPool pool, std::string origin, bool tls_p, std::string host, std::string auth, int64_t port, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body, int64_t deadline_ns, int64_t cap, std::unordered_map<AlSym, std::string> topts, int64_t slot_id, h2::H2client cli, bool reused, bool resumed, bool can_retry, AlPid<PoolReply> me, int64_t tok) {
  const auto coord = pool.coord;
  const auto res_2 = h2_request_until(cli, method, path, headers, body, deadline_ns);
  (void)(res_2);
  if (false) {
    (void)(safe_send(coord, PoolH2Done{origin, slot_id, al_sym("ok"), false, me, tok}));
    return make_httppoolresp(status, hdrs, rbody, reused, resumed, "h2");
  }
  if (false) {
    (void)(safe_send(coord, PoolH2Done{origin, slot_id, al_sym("ok"), false, me, tok}));
    return std::nullopt;
  }
  if (false) {
    const auto retry = al_and(
      can_retry,
      [&]() -> AlVal {
        return al_and(
          reused,
          [&]() -> AlVal {
            return (idempotent_method_p(method) && (ms_left(deadline_ns) > int64_t{0}));
          }
        );
      }
    );
    (void)(safe_send(
      coord,
      PoolH2Done{origin, slot_id, al_sym("drain"), al_truthy(retry), me, tok}
    ));
    if (al_truthy(retry)) {
      return exec_h2(
        pool,
        origin,
        tls_p,
        host,
        auth,
        port,
        method,
        path,
        headers,
        body,
        deadline_ns,
        cap,
        topts,
        false
      );
    } else {
      return std::nullopt;
    }
  }
  if (false) {
    if (al_equal(detail, "request timeout") || al_equal(detail, "response body exceeds max-body")) {
      (void)(safe_send(coord, PoolH2Done{origin, slot_id, al_sym("ok"), false, me, tok}));
      return std::nullopt;
    } else if (al_equal(detail, "stream failed to start")) {
      const auto retry = al_and(can_retry, [&]() -> AlVal { return (ms_left(deadline_ns) > int64_t{0}); });
      (void)(safe_send(
        coord,
        PoolH2Done{origin, slot_id, al_sym("drain"), al_truthy(retry), me, tok}
      ));
      if (al_truthy(retry)) {
        return exec_h2(
          pool,
          origin,
          tls_p,
          host,
          auth,
          port,
          method,
          path,
          headers,
          body,
          deadline_ns,
          cap,
          topts,
          false
        );
      } else {
        return std::nullopt;
      }
    } else {
      const auto retry = al_and(
        can_retry,
        [&]() -> AlVal {
          return al_and(
            reused,
            [&]() -> AlVal {
              return (idempotent_method_p(method) && (ms_left(deadline_ns) > int64_t{0}));
            }
          );
        }
      );
      (void)(safe_send(coord, PoolH2Done{origin, slot_id, al_sym("dead"), al_truthy(retry), me, tok}));
      if (al_truthy(retry)) {
        return exec_h2(
          pool,
          origin,
          tls_p,
          host,
          auth,
          port,
          method,
          path,
          headers,
          body,
          deadline_ns,
          cap,
          topts,
          false
        );
      } else {
        return std::nullopt;
      }
    }
  }
  return std::nullopt;
}

/// Create a new actor-supervised persistent HTTP/1.1 + HTTPS/TLS-PSK + HTTP/2 connection pool.
// effects: (!io !actors !try)
[[nodiscard]] HttpPool http_pool_new(HttpPoolOpts opts) {
  const auto o = norm_opts(opts);
  const auto st = make_poolst(
    o,
    AlMap{},
    AlMap{},
    AlMap{},
    nullptr,
    nullptr,
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0}
  );
  const auto coord = al_spawn(pool_coord_loop, al_list(st));
  const auto tgen = al_spawn([=]() -> AlVal {
    (void)(al_monitor(coord));
    return tok_gen_loop(int64_t{1}, coord);
  }, nullptr);
  return make_httppool(coord, tgen, o);
}

/// Validate the request line target and route one pooled request to the HTTP/1.1, HTTPS, h2c or h2 executor;
/// host is the socket dial target, a non-empty auth overrides the HTTP/2 :authority, and cap bounds the body read.
// local
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<HttpPoolResp> pool_dispatch(HttpPool pool, std::string scheme, std::string origin, std::string host, std::string auth, int64_t port, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body, int64_t timeout_ms, std::unordered_map<AlSym, std::string> topts, int64_t cap) {
  const auto req_path = al_if((al_len(path) > int64_t{0}), [&]() { return path; }, [&]() { return "/"; });
  const auto tmo = clamp_pos(timeout_ms, pool.opts.request_timeout_ms, int64_t{1}, int64_t{86400000});
  const auto deadline_ns = al_fx_add(net::acr_monotonic_ns(), al_fx_mul(tmo, int64_t{1000000}));
  if (!(al_truthy(hp::http_token_range_p(method, int64_t{0}, al_len(method))) &&
    al_truthy(hp::wire_atom_p(req_path)) &&
    al_truthy(hp::wire_atom_p(host)) &&
    (port > int64_t{0}))) {
    return std::nullopt;
  } else if (al_equal(scheme, "http")) {
    if (pool_h1_headers_safe_p(headers, al_map_keys(headers))) {
      return exec_h1(
        pool,
        origin,
        false,
        host,
        port,
        method,
        req_path,
        headers,
        body,
        deadline_ns,
        cap,
        topts
      );
    } else {
      return std::nullopt;
    }
  } else if (al_equal(scheme, "https")) {
    if (pool_h1_headers_safe_p(headers, al_map_keys(headers))) {
      return exec_h1(
        pool,
        origin,
        true,
        host,
        port,
        method,
        req_path,
        headers,
        body,
        deadline_ns,
        cap,
        topts
      );
    } else {
      return std::nullopt;
    }
  } else if (al_equal(scheme, "h2c")) {
    return exec_h2(
      pool,
      origin,
      false,
      host,
      auth,
      port,
      method,
      req_path,
      headers,
      body,
      deadline_ns,
      cap,
      topts,
      true
    );
  } else if (al_equal(scheme, "h2")) {
    return exec_h2(
      pool,
      origin,
      true,
      host,
      auth,
      port,
      method,
      req_path,
      headers,
      body,
      deadline_ns,
      cap,
      topts,
      true
    );
  } else {
    return std::nullopt;
  }
}

/// Perform a pooled HTTP/HTTPS/H2 request with explicit timeout-ms (<= 0 uses pool default) and optional TLS overrides.
/// Supported schemes: "http" (HTTP/1.1), "https" (TLS 1.3 + PSK), "h2c" (cleartext HTTP/2), "h2" (TLS 1.3 ALPN h2).
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<HttpPoolResp> http_pool_request_opts(HttpPool pool, std::string scheme, std::string host, int64_t port, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body, int64_t timeout_ms, std::optional<std::unordered_map<AlSym, std::string>> tls_override) {
  const auto base = pool.opts.tls_opts;
  const auto has_seed = (al_has(base, al_sym("ephemeral-seed")) ||
    ((!al_is_null(tls_override)) && al_has(tls_override, al_sym("ephemeral-seed"))));
  if (al_truthy(has_seed) && (al_equal(scheme, "https") || al_equal(scheme, "h2"))) {
    return std::nullopt;
  } else {
    const auto topts = build_tls_opts(base, tls_override, "", "");
    return pool_dispatch(
      pool,
      scheme,
      origin_key_for(scheme, host, port, topts),
      host,
      "",
      port,
      method,
      path,
      headers,
      body,
      timeout_ms,
      topts,
      int64_t{16777216}
    );
  }
}

/// Build a pinned dial target with no extra response cap (see HttpPoolDial for field semantics).
[[nodiscard]] HttpPoolDial http_pool_dial(std::string dial_ip, std::string authority, std::string partition_key, std::unordered_map<AlSym, std::string> tls_opts) {
  return make_httppooldial(dial_ip, authority, partition_key, tls_opts, int64_t{0});
}

/// Fail-closed check of a pinned request: "" when valid, else the first defect as a stable ERR_POOL_* code. An
/// authority port must equal port. TLS schemes need a DNS-name or IPv4 authority (no bracketed IPv6 SNI), a 32-byte
/// 'pin or a 'ca-pem after merging pool defaults (CA contents are verified at connect), never
/// 'insecure-skip-verify, and any explicit 'sni must equal the authority host.
// effects: !io
[[nodiscard]] std::string http_pool_dial_error(HttpPool pool, std::string scheme, HttpPoolDial d, int64_t port) {
  const auto ip = d.dial_ip;
  const auto asp = hc::http_authority_split(d.authority);
  const auto ah = al_head(asp);
  const auto pk = d.partition_key;
  const auto to = build_tls_opts(pool.opts.tls_opts, d.tls_opts, "", "");
  const auto pin = al_map_get_or(to, al_sym("pin"), "");
  if (!(al_equal(scheme, "http") ||
    al_equal(scheme, "https") ||
    al_equal(scheme, "h2c") ||
    al_equal(scheme, "h2"))) {
    return "ERR_POOL_SCHEME";
  } else if (!((port > int64_t{0}) && (port <= int64_t{65535}))) {
    return "ERR_POOL_PORT";
  } else if (!al_truthy(hc::http_ipv4_literal_p(ip))) {
    return "ERR_POOL_DIAL_IP";
  } else if (al_equal(ah, "") || (!((al_tail(asp) == int64_t{0}) || (al_tail(asp) == port)))) {
    return "ERR_POOL_AUTHORITY";
  } else if (!((al_len(pk) <= int64_t{2048}) && visible_p(pk, int64_t{0}, al_len(pk)))) {
    return "ERR_POOL_PARTITION";
  } else if (d.max_response_bytes < int64_t{0}) {
    return "ERR_POOL_LIMIT";
  } else if (al_equal(scheme, "http") || al_equal(scheme, "h2c")) {
    return "";
  } else if (al_has(pool.opts.tls_opts, al_sym("ephemeral-seed")) ||
    al_has(d.tls_opts, al_sym("ephemeral-seed"))) {
    return "ERR_POOL_TLS_SEED";
  } else if ((al_at_c<0>(d.authority) == int64_t{91}) ||
    (!(al_equal(al_map_get_or(to, al_sym("sni"), ah), ah)))) {
    return "ERR_POOL_SNI";
  } else if (!(al_equal(al_map_get_or(to, al_sym("insecure-skip-verify"), "false"), "false"))) {
    return "ERR_POOL_TLS_INSECURE";
  } else if (!((al_len(pin) == int64_t{32}) ||
    (al_equal(pin, "") && (al_len(al_map_get_or(to, al_sym("ca-pem"), "")) > int64_t{0})))) {
    return "ERR_POOL_TLS_TRUST";
  } else {
    return "";
  }
}

/// DNS-rebind-safe pooled request: dials the validated dial-ip verbatim while sending the authority as the only
/// HTTP/1.1 Host (caller host headers are dropped) or as HTTP/2 :authority, and its host as TLS SNI. Connections,
/// H2 streams and PSK tickets are keyed by (partition-key, scheme, dial-ip, port, authority, cap, TLS scope), so
/// distinct sites, vhosts or pins never share one (a caller or pool-default 'session-ticket is dropped). Returns nil
/// on invalid input (before any I/O), on an unloadable 'ca-pem or client identity, on failure, or once a body exceeds
/// max-response-bytes (the read stops there and that HTTP/1.1 connection is not pooled).
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<HttpPoolResp> http_pool_request_pinned(HttpPool pool, std::string scheme, HttpPoolDial d, int64_t port, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body, int64_t timeout_ms) {
  if (!(al_equal(http_pool_dial_error(pool, scheme, d, port), ""))) {
    return std::nullopt;
  } else {
    const auto auth = d.authority;
    const auto ip = d.dial_ip;
    const auto to = al_del(build_tls_opts(pool.opts.tls_opts, d.tls_opts, "", ""), al_sym("session-ticket"));
    const auto topts = al_put(to, al_sym("sni"), al_head(hc::http_authority_split(auth)));
    const auto h1_p = (al_equal(scheme, "http") || al_equal(scheme, "https"));
    const auto hdrs0 = strip_host_headers(headers, al_map_keys(headers), {});
    const auto cap0 = d.max_response_bytes;
    const auto cap = al_if(((cap0 > int64_t{0}) && (cap0 < int64_t{16777216})), [&]() { return cap0; }, [&]() { return int64_t{16777216}; });
    const auto origin = dial_origin_key(scheme, ip, port, auth, d.partition_key, topts, cap);
    return pool_dispatch(
      pool,
      scheme,
      origin,
      ip,
      (al_truthy(h1_p) ? al_str("") : al_str(auth)),
      port,
      method,
      path,
      al_if(al_truthy(h1_p), [&]() { return al_put(hdrs0, "Host", auth); }, [&]() { return hdrs0; }),
      body,
      timeout_ms,
      topts,
      cap
    );
  }
}

/// Perform a pooled HTTP/HTTPS/H2 request using the pool's default timeout and TLS options.
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<HttpPoolResp> http_pool_request(HttpPool pool, std::string scheme, std::string host, int64_t port, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body) {
  return http_pool_request_opts(
    pool,
    scheme,
    host,
    port,
    method,
    path,
    headers,
    body,
    int64_t{0},
    std::nullopt
  );
}

/// Return a point-in-time HttpPoolStats snapshot (evicting expired idle sockets first).
// effects: (!io !actors)
[[nodiscard]] HttpPoolStats http_pool_stats(HttpPool pool) {
  const auto coord = pool.coord;
  const auto tok = next_tok(pool);
  const AlPid<PoolReply> me = al_self();
  if (tok < int64_t{0}) {
    return make_httppoolstats(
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
    );
  } else {
    (void)(al_send(coord, PoolStatsReq{me, tok}));
    const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
    if (al_is_null(xar_msg)) {
      return make_httppoolstats(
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
      );
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<PoolStatsRes>(xar_m)) {
        const auto t0 = xar_v->tok;
        const auto st = xar_v->stats;
        if (t0 == tok) {
          return st;
        }
      }
      return {};
    }
  }
}

/// Gracefully close all idle HTTP/1.1, HTTPS, and H2 connections, drain in-flight requests without leaking fds,
/// and stop the pool coordinator.
// effects: (!io !actors)
[[nodiscard]] bool http_pool_close(HttpPool pool) {
  const auto coord = pool.coord;
  const auto tok = next_tok(pool);
  const AlPid<PoolReply> me = al_self();
  (void)(al_monitor(coord));
  if (tok < int64_t{0}) {
    return true;
  } else {
    (void)(al_send(coord, PoolClose{me, tok}));
    const auto ok = [&]() -> AlVal {
      const auto xar_msg = al_recv_timeout(int64_t{10000}); // recv-match
      if (al_is_null(xar_msg)) {
        return nullptr;
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (const auto* xar_v = al_get_if<PoolAck>(xar_m)) {
          const auto t0 = xar_v->tok;
          const auto ok0 = xar_v->ok;
          if (t0 == tok) {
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
            return ok0;
          }
        }
        if (al_is_pair(xar_m) &&
          al_eq(al_head(xar_m), al_sym("down")) &&
          (al_is_pair(al_tail(xar_m)) &&
            (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
          const auto p = al_head(al_tail(xar_m));
          if (al_equal(p, coord)) {
            return true;
          }
        }
        return nullptr;
      }
    }();
    (void)(al_send(pool.tok_gen, TokStop{}));
    return al_truthy(ok);
  }
}

/// Default pinned-ex options: deadline timeout-ms from now (clamped to 1..86400000 ms), 64 KiB head cap,
/// 16 MiB body cap, reuse allowed.
// effects: !io
[[nodiscard]] HttpPoolReqOpts http_pool_req_opts_default(int64_t timeout_ms) {
  return make_httppoolreqopts(
    al_fx_add(net::acr_monotonic_ns(), al_fx_mul(clamp_pos(timeout_ms, int64_t{10000}, int64_t{1}, int64_t{86400000}), int64_t{1000000})),
    int64_t{65536},
    int64_t{16777216},
    nullptr
  );
}

/// HttpPoolErr of a failed -ex read outcome.
// local
[[nodiscard]] HttpPoolErr read_err(hc::Httpreadex r) {
  const auto tg = hc::httpreadex_tag(r);
  if (al_eq(tg, al_sym("timeout"))) {
    return PoolErrTimeout{};
  } else if (al_eq(tg, al_sym("head-too-large"))) {
    return PoolErrHeadTooLarge{};
  } else if (al_eq(tg, al_sym("body-too-large"))) {
    return PoolErrBodyTooLarge{};
  } else if (al_eq(tg, al_sym("closed"))) {
    return PoolErrClosed{};
  } else if (al_eq(tg, al_sym("reset0"))) {
    return PoolErrReset0{};
  } else if (al_eq(tg, al_sym("reset"))) {
    return PoolErrReset{};
  } else {
    return PoolErrProtocol{hc::httpreadex_why(r)};
  }
}

/// Write wire[i..] to fd in slices of at most 16 KiB, the deadline checked before each slice: t iff all were sent.
// local
// effects: !io
[[nodiscard]] bool write_slices_dl(int64_t fd, std::string wire, int64_t i, int64_t dl) {
  if (i >= al_len(wire)) {
    return true;
  } else {
    const auto left = ms_left(dl);
    const auto j = al_if((al_fx_add(i, int64_t{16384}) < al_len(wire)), [&]() { return al_fx_add(i, int64_t{16384}); }, [&]() { return al_len(wire); });
    const auto nw = al_if((left <= int64_t{0}), [&]() { return nullptr; }, [&]() { return net::acr_tcp_write_opt(fd, al_sub(wire, i, j), left); });
    if ((!al_is_null(nw)) && (nw == al_fx_sub(j, i))) {
      return write_slices_dl(fd, wire, j, dl);
    } else {
      return false;
    }
  }
}

/// Outcome of a failed request write on src: 'reset0 (no response byte arrived) or 'timeout.
// local
// effects: !io
[[nodiscard]] hc::Httpreadex write_fail(hp::Dlsrc src, int64_t dl) {
  return hc::make_httpreadex(
    ((ms_left(dl) <= int64_t{0}) ? al_sym("timeout") : al_sym("reset0")),
    "write failed",
    nullptr,
    "",
    src
  );
}

/// One request and response on src before dl.
// local
// effects: !io
[[nodiscard]] hc::Httpreadex exchange_ex(hp::Dlsrc src, std::string wire, std::string method, int64_t dl, int64_t mh, int64_t mb) {
  (void)(src);
  if (false) {
    if (write_slices_dl(fd, wire, int64_t{0}, dl)) {
      return hc::read_http_response_ex(src, "", method, dl, mh, mb);
    } else {
      return write_fail(src, dl);
    }
  }
  if (false) {
    const auto c2 = tls::acr_tls_write_deadline(c, wire, dl);
    if (al_is_null(c2)) {
      return write_fail(src, dl);
    } else {
      return hc::tls_read_http_response_ex(c2, "", method, dl, mh, mb);
    }
  }
  return {};
}

/// Close the connection of src (TLS close_notify best effort).
// local
// effects: (!io !try)
[[nodiscard]] bool close_src(hp::Dlsrc src) {
  (void)(src);
  if (false) {
    return al_truthy(net::acr_tcp_close(fd));
  }
  if (false) {
    (void)(al_try([=]() -> bool {
      return al_truthy(tls::acr_tls_close(c));
    }));
    return true;
  }
  return false;
}

/// Return src to the idle set when keep, else close it, then release the checkout slot (with any TLS ticket).
// local
// effects: (!io !actors !try)
[[nodiscard]] bool release_ex(AlPid<PoolCmd> coord, std::string origin, hp::Dlsrc src, bool keep, bool connected, bool resumed, std::string tkt, int64_t idle_ns, AlPid<PoolReply> me, int64_t tok) {
  const auto exp_ = al_fx_add(net::acr_monotonic_ns(), idle_ns);
  const std::optional<IdleConn> ic = [&]() -> AlVal {
    if (keep) {
      (void)(src);
      if (false) {
        return IdleTcp{fd, exp_};
      }
      if (false) {
        return IdleTls{c, exp_};
      }
      return nullptr;
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(ic)) {
    (void)(close_src(src));
  }
  return send_release_h1(coord, origin, ic, connected, resumed, false, tkt, me, tok);
}

/// Typed result of a finished exchange, releasing its connection (pooled only when ok, keep-alive and reusable); a
/// no-reuse exchange stores no TLS session ticket, so no-reuse callers never share resumption state.
// local
// effects: (!io !actors !try)
[[nodiscard]] res::Result<HttpPoolRespEx, HttpPoolErr> finish_ex(AlPid<PoolCmd> coord, std::string origin, hc::Httpreadex r, bool reuse, bool connected, bool resumed, std::string tkt0, int64_t idle_ns, AlPid<PoolReply> me, int64_t tok) {
  const auto src = hc::httpreadex_src(r);
  const auto rp = hc::httpreadex_resp(r);
  const auto tkt = [&]() -> AlVal {
    if (!reuse) {
      return "";
    } else {
      (void)(src);
      if (false) {
        const auto t1 = tls::acr_tls_take_ticket(c);
        if (al_len(t1) > int64_t{0}) {
          return t1;
        } else {
          return tkt0;
        }
      }
      return tkt0;
    }
  }();
  (void)(release_ex(
    coord,
    origin,
    src,
    (reuse && (!al_is_null(rp)) && al_truthy(hc::httprespex_keep_alive(rp))),
    connected,
    resumed,
    tkt,
    idle_ns,
    me,
    tok
  ));
  if (al_is_null(rp)) {
    return res::err(read_err(r));
  } else {
    return res::ok(
      make_httppoolrespex(
        hc::httprespex_status(rp),
        hc::httprespex_header_list(rp),
        hc::httprespex_head_bytes(rp),
        hc::httprespex_body(rp)
      )
    );
  }
}

/// Fresh connection and exchange: http dials under the deadline (nil is PoolErrConnect); https gives the TLS
/// connector min(remaining, 15 s) as 'timeout-ms, and every nil it returns is PoolErrTlsOrConnect. A no-reuse
/// request never offers a cached PSK ticket.
// local
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] res::Result<HttpPoolRespEx, HttpPoolErr> fresh_ex(AlPid<PoolCmd> coord, std::string origin, bool https_p, std::string ip, int64_t port, std::unordered_map<AlSym, std::string> topts, std::string tkt, std::string wire, std::string method, HttpPoolReqOpts o, int64_t mb, int64_t idle_ns, AlPid<PoolReply> me, int64_t tok) {
  const auto dl = o.deadline_ns;
  const auto expired = (ms_left(dl) <= int64_t{0});
  const auto mh = o.max_header_bytes;
  const auto top = [&]() -> AlVal {
    if (https_p) {
      return build_tls_opts(
        topts,
        std::nullopt,
        (al_truthy(o.no_reuse) ? al_str("") : al_str(tkt)),
        "http/1.1"
      );
    } else {
      return nullptr;
    }
  }();
  const auto tls_dl = al_fx_add(net::acr_monotonic_ns(), int64_t{15000000000LL});
  const auto dial_dl = al_if((https_p && (tls_dl < dl)), [&]() { return tls_dl; }, [&]() { return dl; });
  const auto src = open_h1(coord, origin, me, tok, ip, port, top, dial_dl);
  if (al_is_null(src)) {
    (void)(send_release_h1(coord, origin, std::nullopt, false, false, false, "", me, tok));
    return res::err(
      [&]() -> AlVal {
        if (al_truthy(expired)) {
          return PoolErrTimeout{};
        } else if (https_p) {
          return PoolErrTlsOrConnect{};
        } else if (ms_left(dl) <= int64_t{0}) {
          return PoolErrTimeout{};
        } else {
          return PoolErrConnect{};
        }
      }()
    );
  } else {
    return finish_ex(
      coord,
      origin,
      exchange_ex((*src), wire, method, dl, mh, mb),
      (!al_truthy(o.no_reuse)),
      true,
      [&]() -> AlVal {
        (void)(src);
        if (false) {
          return tls::acr_tls_resumed(c);
        }
        return nullptr;
      }(),
      "",
      idle_ns,
      me,
      tok
    );
  }
}

/// Exchange on a pooled connection; a 0-byte stale keep-alive EOF or reset of an idempotent request is retried once
/// on a fresh connection under the same deadline and checkout slot.
// local
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] res::Result<HttpPoolRespEx, HttpPoolErr> reused_ex(AlPid<PoolCmd> coord, std::string origin, bool https_p, std::string ip, int64_t port, std::unordered_map<AlSym, std::string> topts, std::string tkt, hp::Dlsrc src, std::string wire, std::string method, HttpPoolReqOpts o, int64_t mb, int64_t idle_ns, AlPid<PoolReply> me, int64_t tok) {
  const auto dl = o.deadline_ns;
  const auto r = exchange_ex(src, wire, method, dl, o.max_header_bytes, mb);
  const auto tg = hc::httpreadex_tag(r);
  if ((al_eq(tg, al_sym("closed")) || al_eq(tg, al_sym("reset0"))) &&
    idempotent_method_p(method) &&
    (ms_left(dl) > int64_t{0})) {
    (void)(close_src(hc::httpreadex_src(r)));
    return fresh_ex(
      coord,
      origin,
      https_p,
      ip,
      port,
      topts,
      tkt,
      wire,
      method,
      o,
      mb,
      idle_ns,
      me,
      tok
    );
  } else {
    return finish_ex(coord, origin, r, true, false, false, tkt, idle_ns, me, tok);
  }
}

/// Checkout under the absolute deadline (a timed-out wait is withdrawn by token and a late grant fenced) and dispatch.
/// A closed pool (token allocator or coordinator gone) answers PoolErrClosed at once, before the deadline check.
// local
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] res::Result<HttpPoolRespEx, HttpPoolErr> pinned_ex_run(HttpPool pool, std::string origin, bool https_p, std::string ip, int64_t port, std::unordered_map<AlSym, std::string> topts, std::string wire, std::string method, HttpPoolReqOpts o, int64_t mb) {
  const auto coord = pool.coord;
  const auto idle_ns = al_fx_mul(pool.opts.max_idle_ms, int64_t{1000000});
  const auto live = (_x_acr_rt_pid_alive(pool.tok_gen) && _x_acr_rt_pid_alive(coord));
  const auto tok = al_if(al_truthy(live), [&]() { return next_tok(pool); }, [&]() { return int64_t{-1}; });
  const auto w_ms = ms_left(o.deadline_ns);
  const AlPid<PoolReply> me = al_self();
  if ((tok < int64_t{0}) ||
    (w_ms <= int64_t{0}) ||
    (!(safe_send(coord, PoolCheckout{origin, false, me, tok})))) {
    return res::err(al_if(((tok < int64_t{0}) || (w_ms > int64_t{0})), [&]() { return PoolErrClosed{}; }, [&]() { return PoolErrTimeout{}; }));
  } else {
    const auto xar_m = [&]() -> AlVal {
      const auto xar_msg = al_recv_timeout(w_ms); // recv-match
      if (al_is_null(xar_msg)) {
        (void)(safe_send(coord, PoolWaitCancel{origin, false, me, tok}));
        (void)(drain_cancel_h1(coord, origin, idle_ns, me, tok));
        return CheckoutDenied{tok, "checkout timeout"};
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (const auto* xar_v = al_get_if<CheckoutTcp>(xar_m)) {
          const auto t0 = xar_v->tok;
          const auto fd = xar_v->fd;
          if (t0 == tok) {
            return CheckoutTcp{t0, fd};
          }
        }
        if (const auto* xar_v = al_get_if<CheckoutTls>(xar_m)) {
          const auto t0 = xar_v->tok;
          const auto c = xar_v->conn;
          const auto tkt = xar_v->ticket;
          if (t0 == tok) {
            return CheckoutTls{t0, c, tkt};
          }
        }
        if (const auto* xar_v = al_get_if<CheckoutFresh>(xar_m)) {
          const auto t0 = xar_v->tok;
          const auto tkt = xar_v->ticket;
          if (t0 == tok) {
            return CheckoutFresh{t0, tkt};
          }
        }
        if (const auto* xar_v = al_get_if<CheckoutDenied>(xar_m)) {
          const auto t0 = xar_v->tok;
          const auto r = xar_v->reason;
          if (t0 == tok) {
            return CheckoutDenied{t0, r};
          }
        }
        return nullptr;
      }
    }();
    if (const auto* xar_v = al_get_if<CheckoutFresh>(xar_m)) {
      const auto tkt = xar_v->ticket;
      return fresh_ex(
        coord,
        origin,
        https_p,
        ip,
        port,
        topts,
        tkt,
        wire,
        method,
        o,
        mb,
        idle_ns,
        me,
        tok
      );
    }
    if (const auto* xar_v = al_get_if<CheckoutTcp>(xar_m)) {
      const auto fd = xar_v->fd;
      return reused_ex(
        coord,
        origin,
        https_p,
        ip,
        port,
        topts,
        "",
        hp::dlfd(fd),
        wire,
        method,
        o,
        mb,
        idle_ns,
        me,
        tok
      );
    }
    if (const auto* xar_v = al_get_if<CheckoutTls>(xar_m)) {
      const auto c = xar_v->conn;
      const auto tkt = xar_v->ticket;
      return reused_ex(
        coord,
        origin,
        https_p,
        ip,
        port,
        topts,
        tkt,
        hp::dltls(c),
        wire,
        method,
        o,
        mb,
        idle_ns,
        me,
        tok
      );
    }
    if (const auto* xar_v = al_get_if<CheckoutDenied>(xar_m)) {
      const auto r = xar_v->reason;
      return res::err(
        [&]() -> AlVal {
          if (al_equal(r, "checkout timeout")) {
            return PoolErrTimeout{};
          } else if (al_equal(r, "origin capacity")) {
            return PoolErrBusy{};
          } else {
            return PoolErrClosed{};
          }
        }()
      );
    }
    return res::err(PoolErrClosed{});
  }
}

/// http-pool-request-pinned with one absolute deadline, a wire head cap and typed errors (HTTP/1.1 schemes "http" and
/// "https"): every dial, checkout, read, plaintext write slice and TLS write batch stops at o's deadline-ns (only the
/// TLS handshake connector is bounded by min(remaining, 15 s)), 101 is refused, and the raw header list is returned.
/// With no-reuse the connection is fresh and closed after the response. Validation happens before any I/O.
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] res::Result<HttpPoolRespEx, HttpPoolErr> http_pool_request_pinned_ex(HttpPool pool, std::string scheme, HttpPoolDial d, int64_t port, std::string method, std::string path, std::unordered_map<std::string, std::string> headers, std::string body, HttpPoolReqOpts o) {
  const auto code = http_pool_dial_error(pool, scheme, d, port);
  const auto req_path = al_if((al_len(path) > int64_t{0}), [&]() { return path; }, [&]() { return "/"; });
  const auto mh = o.max_header_bytes;
  const auto mb0 = o.max_response_bytes;
  const auto cap0 = d.max_response_bytes;
  const auto mb = [&]() -> AlVal {
    const auto a = al_if((mb0 > int64_t{0}), [&]() { return mb0; }, [&]() { return int64_t{16777216}; });
    if ((cap0 > int64_t{0}) && (cap0 < a)) {
      return cap0;
    } else {
      return a;
    }
  }();
  if (al_equal(code, "ERR_POOL_SNI") ||
    al_equal(code, "ERR_POOL_TLS_INSECURE") ||
    al_equal(code, "ERR_POOL_TLS_TRUST")) {
    return res::err(PoolErrTrust{});
  } else if (!(al_equal(code, ""))) {
    return res::err(PoolErrInvalid{code});
  } else if (!(al_equal(scheme, "http") || al_equal(scheme, "https"))) {
    return res::err(PoolErrInvalid{"ERR_POOL_SCHEME"});
  } else if (!(al_truthy(hp::http_token_range_p(method, int64_t{0}, al_len(method))) &&
    (!(al_equal(method, "CONNECT"))) &&
    al_truthy(hp::wire_atom_p(req_path)) &&
    pool_h1_headers_safe_p(headers, al_map_keys(headers)))) {
    return res::err(PoolErrInvalid{"ERR_POOL_REQUEST"});
  } else if ((mh < int64_t{64}) ||
    (mh > int64_t{1048576}) ||
    (mb0 < int64_t{0}) ||
    (mb0 > int64_t{1073741824}) ||
    (mb > int64_t{1073741824})) {
    return res::err(PoolErrInvalid{"ERR_POOL_LIMIT"});
  } else if (ms_left(o.deadline_ns) <= int64_t{0}) {
    return res::err(PoolErrTimeout{});
  } else {
    const auto auth = d.authority;
    const auto ip = d.dial_ip;
    const auto to = al_del(build_tls_opts(pool.opts.tls_opts, d.tls_opts, "", ""), al_sym("session-ticket"));
    const auto topts = al_put(to, al_sym("sni"), al_head(hc::http_authority_split(auth)));
    const auto nr = o.no_reuse;
    const auto origin = al_cat(dial_origin_key(scheme, ip, port, auth, d.partition_key, topts, mb), (al_truthy(nr) ? "#no-reuse" : "#ex"));
    const auto wire = hc::format_http_request_wire(
      ip,
      port,
      method,
      req_path,
      al_put(strip_host_headers(headers, al_map_keys(headers), {}), "Host", auth),
      body,
      (!al_truthy(nr))
    );
    return pinned_ex_run(
      pool,
      origin,
      al_equal(scheme, "https"),
      ip,
      port,
      topts,
      wire,
      method,
      o,
      mb
    );
  }
}

}  // namespace acr_http_pool

