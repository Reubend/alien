// [Alien pure view (cpp) | 111 fns, 7 structs | 90 effectful]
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
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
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
inline int64_t al_bytes_u32_at(const std::string& s, int64_t i) {
  if (i < 0 || static_cast<std::size_t>(i) + 4 > s.size()) return 0;
  const auto k = static_cast<std::size_t>(i);
  return static_cast<int64_t>(static_cast<uint32_t>(static_cast<unsigned char>(s[k])) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 1])) << 8) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 2])) << 16) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 3])) << 24));
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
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

namespace acr_http {

struct TlsGateReply;
using TlsGateAns = std::variant<TlsGateReply>;
struct HttpPoolSocket;
struct HttpPoolReturned;
struct HttpPoolCounts;
struct HttpPoolStopped;
using HttpPoolReply = std::variant<HttpPoolSocket, HttpPoolReturned, HttpPoolCounts, HttpPoolStopped>;

// export: httpreq, httpsendfilereq, httpresp, httpstreamhandle, httpstreamdone, httphandlerout, httpserverhandle, httpstartopts, httpclientresp, tlsgatecmd, acr-http-start, acr-http-listen, acr-http-serve, acr-http-serve-multi, acr-http-stop, acr-http-port, acr-http-response, acr-http-json, acr-http-text, acr-http-stream-start, acr-http-stream-chunk, acr-http-stream-end, acr-http-send-file, acr-http-router, acr-http-router-typed, acr-http-route, acr-http-route-prefix, route, acr-http-request, acr-http-get, acr-http-post, acr-http-pool-start, acr-http-pool-request, acr-http-pool-stats, acr-http-pool-stop, httppoolcmd, httpssession, acr-https-serve, acr-https-serve-opts, acr-https-serve-routes, acr-https-serve-routes-opts, acr-https-fetch-pinned, acr-https-connect-pinned, acr-https-session-request, acr-https-session-close

// namespace net = acr_net  (import acr_net)
// namespace sup = acr_supervisor  (import acr_supervisor)
// namespace tls = acr_tls  (import acr_tls)
// using namespace acr_http_parse  (import acr_http_parse)
// namespace hc = acr_http_client  (import acr_http_client)

/// Commands to a connection's TLS stream gate, the only encrypter of streamed HTTPS records: Claim hands over the
/// request's TLSConnection and head for one epoch, Write sends a chunk (or the terminator) of stream sid, Close
/// ends the epoch. Claim and Close come only from the connection actor; each command gets one keyed reply.
struct TlsGateClaim {
  AlPid<AlBox<TlsGateAns>> reply_to;
  int64_t epoch;
  int64_t nonce;
  tls::Tlsconnection conn;
  std::string wire;
  bool ka;
};

struct TlsGateWrite {
  AlPid<AlBox<TlsGateAns>> reply_to;
  int64_t sid;
  int64_t nonce;
  std::string wire;
  bool finish;
};

struct TlsGateClose {
  AlPid<AlBox<TlsGateAns>> reply_to;
  int64_t epoch;
  int64_t nonce;
};

using TlsGateCmd = std::variant<TlsGateClaim, TlsGateWrite, TlsGateClose>;

/// Gate replies: 'ok or 'fail for Claim and Write; for Close 'free (no stream, the connection's own state is
/// current), 'done (finished: continue with conn) or 'abort (close without another record).
struct TlsGateReply {
  AlPid<TlsGateCmd> from;
  int64_t key;
  int64_t nonce;
  AlSym outcome;
  std::optional<tls::Tlsconnection> conn;
  bool ka;
};

/// A waited gate reply #(outcome conn ka); outcome is also 'gone (the gate is dead) or 'timeout.
using GateRes = std::tuple<AlSym, std::optional<tls::Tlsconnection>, bool>;

/// Mailbox protocol of a per-connection HTTP/HTTPS actor as the reaper sees it: the reaper only monitors and
/// kills it, so it never sends a module message through this handle. The marker names that empty protocol and
/// closes the reaper alias chain; no value of it is built or sent.
struct HttpConnUnmodelled {};

using HttpConnMsg = std::variant<HttpConnUnmodelled>;

/// Messages accepted by the HTTPS reaper: (list 'accept-fd client-fd), (list 'closed conn-pid), (list 'drained
/// acceptor), (list 'drain n reply-to) and (list 'stop reply-to). The accept loop hands over a raw accepted
/// socket; its TLS handshake runs inside the per-connection actor the reaper spawns.
using HttpsReaperMsg = std::vector<AlVal /* AlSym | int64_t | AlPid<HttpConnMsg> | AlPid<sup::Supnotice> | sup::Suppid */>;

/// Messages accepted by the plain-HTTP connection reaper: a bare accepted client fd, or one of the
/// list commands (list 'accept fd), (list 'closed conn-pid), (list 'drained acceptor), (list 'drain n reply-to)
/// and (list 'stop reply-to). Typed senders build those commands with cons so the wire list keeps one
/// closed-union element type.
using HttpReaperMsg = AlVal /* int64_t | std::vector<AlVal> */;

/// The manager transfers idle sockets; callers perform all connect/write/read operations.
struct HttpPoolCheckout {
  AlPid<AlBox<HttpPoolReply>> reply_to;
  int64_t nonce;
  std::string key;
  int64_t deadline;
};

struct HttpPoolClaim {
  AlPid<AlBox<HttpPoolReply>> reply_to;
  int64_t claim_nonce;
};

struct HttpPoolRelease {
  AlPid<AlBox<HttpPoolReply>> reply_to;
  int64_t claim_nonce;
};

struct HttpPoolCheckin {
  AlPid<AlBox<HttpPoolReply>> reply_to;
  int64_t nonce;
  std::string key;
  std::optional<int64_t> fd;
  bool hit;
  bool miss;
};

struct HttpPoolStats {
  AlPid<AlBox<HttpPoolReply>> reply_to;
  int64_t nonce;
};

struct HttpPoolStop {
  AlPid<AlBox<HttpPoolReply>> reply_to;
  int64_t nonce;
};

using HttpPoolCmd = std::variant<HttpPoolCheckout, HttpPoolClaim, HttpPoolRelease, HttpPoolCheckin, HttpPoolStats, HttpPoolStop>;

/// Re-export parsed client response record from acr_http_client.
using HttpClientResp = hc::Httpclientresp;

/// HTTP/1.1 request record passed to server handlers (HTTPS adds optional :tls-conn and gate bindings).
using HttpReq = AlMap /* record {:body: std::string, :fd: int64_t, :headers: Httpheaders, :keep-alive: bool, :method: std::string, :path: std::string, :query: std::string, :tls-conn?: tls::Tlsconnection, :tls-epoch?: int64_t, :tls-gate?: AlPid<TlsGateCmd>, :tls-owner?: AlPid<TlsGateAns>, :version: std::string, :write-timeout-ms: int64_t} */;

/// Minimal request record accepted by acr-http-stream-start (satisfied by HttpReq, extended maps, and bare map).
using HttpStreamReq = AlMap /* record {:fd: int64_t, :keep-alive: bool, :method: std::string, :tls-conn?: tls::Tlsconnection, :tls-epoch?: int64_t, :tls-gate?: AlPid<TlsGateCmd>, :tls-owner?: AlPid<TlsGateAns>, :version: std::string, :write-timeout-ms: int64_t} open */;

/// Minimal request record accepted by acr-http-send-file (satisfied by HttpReq and lightweight test maps).
using HttpSendFileReq = AlMap /* record {:fd?: int64_t, :keep-alive?: bool, :method: std::string, :tls-conn?: tls::Tlsconnection, :write-timeout-ms?: int64_t} open */;

/// Buffered HTTP/1.1 response record built by acr-http-response / acr-http-json / acr-http-text.
using HttpResp = AlMap /* record {:body: std::string, :headers: Httprespheaders, :status: int64_t} */;

/// Active chunked/SSE stream handle returned by acr-http-stream-start.
using HttpStreamHandle = AlMap /* record {:fd: int64_t, :keep-alive: bool, :no-body: bool, :ok: bool, :raw: bool, :timeout-ms: int64_t, :tls-fd?: int64_t, :tls-gate?: AlPid<TlsGateCmd>, :tls-sid?: int64_t, :tls-starter?: AlPid<TlsGateAns>} */;

/// Stream completion marker returned by acr-http-stream-end and zero-copy acr-http-send-file.
using HttpStreamDone = AlMap /* record {:keep-alive: bool, :ok: bool, :streamed: bool} */;

/// Handler return union: either a buffered HttpResp or an HttpStreamDone completion marker.
using HttpHandlerOut = AlVal /* HttpResp | HttpStreamDone */;

/// Running HTTP/HTTPS server handle returned by acr-http-start and acr-https-serve*.
using HttpServerHandle = AlMap /* record {:acceptors?: int64_t, :lfd: int64_t, :listeners?: std::vector<int64_t>, :port: int64_t, :reaper: AlVal, :sup: AlPid<sup::Supctl>} */;

/// Optional server startup configuration record accepted by acr-http-start and acr-https-serve-opts.
using HttpStartOpts = AlMap /* record {:accept-poll-ms?: int64_t, :acceptors?: int64_t, :handshake-timeout-ms?: int64_t, :max-body-bytes?: int64_t, :max-header-bytes?: int64_t, :max-keep-alive-requests?: int64_t, :read-timeout-ms?: int64_t, :reuseport?: bool, :tls-session-tickets?: bool, :write-timeout-ms?: int64_t} open */;

/// Replies are correlated with the pool PID so independent pools can share a caller mailbox.
struct HttpPoolSocket {
  AlPid<HttpPoolCmd> from;
  int64_t nonce;
  int64_t claim_nonce;
  std::optional<int64_t> fd;
};

struct HttpPoolReturned {
  AlPid<HttpPoolCmd> from;
  int64_t nonce;
};

struct HttpPoolCounts {
  AlPid<HttpPoolCmd> from;
  int64_t nonce;
  std::unordered_map<AlSym, int64_t> counts;
};

struct HttpPoolStopped {
  AlPid<HttpPoolCmd> from;
  int64_t nonce;
};

/// Persistent keep-alive pinned HTTPS client session (thread latest returned value per request).
struct HttpsSession {
  tls::Tlsconnection conn;
  std::string host;
  int64_t port;
  std::string buf;
};

[[nodiscard]] inline HttpsSession make_httpssession(tls::Tlsconnection conn, std::string host, int64_t port, std::string buf) {
  return HttpsSession{std::move(conn), std::move(host), std::move(port), std::move(buf)};
}

/// One dispatch entry: its method ("*" matches any), match path, prefix flag and request handler.
/// The !e parameter publishes the handler's capabilities, so dispatch needs no dynamic call.
struct Route {
  std::string method;
  std::string path;
  bool prefix;
  std::function<HttpHandlerOut(HttpReq)> handler;
};

[[nodiscard]] inline Route make_route(std::string method, std::string path, bool prefix, std::function<HttpHandlerOut(HttpReq)> handler) {
  return Route{std::move(method), std::move(path), std::move(prefix), std::move(handler)};
}

/// The rank lets earlier prefix and wildcard routes retain precedence over an exact hit.
using ExactRoutes = std::unordered_map<std::string, std::unordered_map<std::string, int64_t>>;

/// The request fields a router reads. A router checks only these: the route handler it calls checks the request
/// as its own declaration demands, so a request is not checked twice on every call.
using RouteReq = AlMap /* record {:method: std::string, :path: std::string} open */;

/// Route table built from a legacy untyped route list: its handlers publish no effects, so the
/// table is instantiated at !dyn and only the legacy adapter below pays for dynamic dispatch.
using LegacyRoute = Route;

/// Last canonical keep-alive response on this connection: #(status body content-type wire wire-len head-p headers
/// resp). Kept as a tuple so per-request slot-7 identity reads avoid a struct-accessor HttpResp record check.
using WireCache = std::tuple<int64_t, std::string, std::optional<std::string>, std::string, int64_t, bool, std::optional<Httprespheaders>, std::optional<HttpResp>>;

/// Unclaimed checkouts are retained until reconciliation, release, or sweep expiry.
/// Each pending entry stores #(fd deadline claim-nonce) keyed by caller PID.
using HttpPoolPending = std::unordered_map<AlPid<HttpPoolReply>, std::tuple<int64_t, int64_t, int64_t>>;

struct HttpsSession;
struct Route;
[[nodiscard]] AlSym tls_gate_owner_down(AlPid<TlsGateCmd> me, bool used);
[[nodiscard]] AlSym tls_gate_linger(AlPid<TlsGateCmd> me, int64_t deadline_ns);
template <typename V = AlVal>
[[nodiscard]] bool serve_response(int64_t fd, std::unordered_map<AlSym, V> resp, bool ka, bool head_p, int64_t wr_tmo);
template <typename V = AlVal>
[[nodiscard]] std::optional<WireCache> serve_fresh_keep_alive(int64_t fd, std::unordered_map<AlSym, V> resp, bool head_p, int64_t wr_tmo, WireCache cache);
template <typename V = AlVal, typename U = AlVal, typename R = AlVal>
[[nodiscard]] AlSym conn_serve_memo(int64_t fd, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler, Httpcfg cfg, int64_t rem_reqs, std::string wire, int64_t wlen, int64_t wtail7, std::unordered_map<AlSym, U> req, Httpheaders hdrs, std::string pre, std::string suf, int64_t vlo0, int64_t suflen, std::string key, bool head_p, int64_t want, int64_t rd_tmo, int64_t wr_tmo, WireCache cache, std::string cwire, int64_t cwlen, R cresp);
template <typename V = AlVal>
[[nodiscard]] AlSym conn_serve_loop(int64_t fd, std::string buf, int64_t start, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler, Httpcfg cfg, int64_t rem_reqs, WireCache cache, Tcpreq prev);
[[nodiscard]] bool linger_drain_loop(int64_t fd, int64_t deadline_ns);
[[nodiscard]] bool acr_http_stop(std::optional<HttpServerHandle> handle);

/// Extract the underlying raw TCP file descriptor from an opaque TLSConnection without touching acr_tls.
/// The pattern lists every TLSConnection field (fd first, then keys, sequences, traffic secrets, KeyUpdate flag).
// local
[[nodiscard]] int64_t tls_conn_fd(tls::Tlsconnection conn) {
  (void)(conn);
  if (false) {
    return fd;
  }
  return {};
}

/// Builds an HTTP response record with :status, :headers, and :body fields.
[[nodiscard]] HttpResp acr_http_response(int64_t status, std::optional<Httprespheaders> headers, std::string body) {
  return AlMap{
    {al_sym(":status"), status},
    {al_sym(":headers"), al_if(al_is_null(headers), [&]() { return AlMap{}; }, [&]() { return headers; })},
    {al_sym(":body"), al_if(al_is_str(body), [&]() { return body; }, [&]() { return ""; })},
  };
}

/// Builds a JSON HTTP response with Content-Type: application/json; charset=utf-8.
[[nodiscard]] HttpResp acr_http_json(int64_t status, std::string body) {
  return acr_http_response(
    status,
    AlMap{{"content-type", "application/json; charset=utf-8"}},
    body
  );
}

/// Builds a plain-text HTTP response with Content-Type: text/plain; charset=utf-8.
[[nodiscard]] HttpResp acr_http_text(int64_t status, std::string body) {
  return acr_http_response(status, AlMap{{"content-type", "text/plain; charset=utf-8"}}, body);
}

/// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_tcp_read) fd max-bytes timeout-ms).
// local
// effects: !io
[[nodiscard]] std::optional<std::string> _x_acr_rt_tcp_read(int64_t fd, int64_t max_bytes, int64_t timeout_ms) {
  [[maybe_unused]] const auto _t = al_sys_time_ns();
  if ((_t == int64_t{0}) ||
    (fd < int64_t{0}) ||
    (max_bytes < int64_t{0}) ||
    (timeout_ms < int64_t{-1})) {
    return std::nullopt;
  } else {
    return "";
  }
}

/// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_tcp_write) fd data timeout-ms).
// local
// effects: !io
[[nodiscard]] std::optional<int64_t> _x_acr_rt_tcp_write(int64_t fd, std::string data, int64_t timeout_ms) {
  [[maybe_unused]] const auto _t = al_sys_time_ns();
  if ((_t == int64_t{0}) ||
    (fd < int64_t{0}) ||
    (!al_is_str(data)) ||
    (timeout_ms < int64_t{-1})) {
    return std::nullopt;
  } else {
    return int64_t{0};
  }
}

/// Writes an already framed response, checking that no partial write is reported as success.
// local
// effects: !io
[[nodiscard]] bool write_http_wire(int64_t fd, std::string wire, int64_t timeout_ms) {
  [[maybe_unused]] const auto _x_xar_t18_tmp697 = _x_acr_rt_tcp_write(fd, wire, timeout_ms);
  if (al_is_null(_x_xar_t18_tmp697)) {
    return false;
  } else {
    const auto nw = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
    return (nw == al_len(wire));
  }
}

/// Serializes and writes a complete non-chunked HTTP/1.1 response from pre-extracted fields.
// local
// effects: !io
[[nodiscard]] bool write_http_response_parts(int64_t fd, int64_t status, Httprespheaders hdrs, std::string body, bool keep_alive, int64_t timeout_ms, bool head_p) {
  return write_http_wire(
    fd,
    format_http_response_parts(status, hdrs, body, keep_alive, head_p),
    timeout_ms
  );
}

/// Serializes and writes a complete non-chunked HTTP/1.1 response to fd in a single write.
// local
// effects: !io
[[nodiscard]] bool write_http_response(int64_t fd, HttpResp resp, bool keep_alive, int64_t timeout_ms, bool head_p) {
  [[maybe_unused]] const auto _x_xar_t18_tmp697 = resp;
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":status"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":headers"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":body")))) {
    const auto status = al_narrow<int64_t>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":status"))));
    const auto hdrs = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":headers")));
    const auto body = al_narrow<std::string>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":body"))));
    return write_http_response_parts(fd, status, hdrs, body, keep_alive, timeout_ms, head_p);
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Serializes and writes a complete non-chunked HTTP/1.1 response over TLS 1.3 from pre-extracted fields.
// local
// effects: !io
[[nodiscard]] std::optional<tls::Tlsconnection> tls_write_http_response_parts(tls::Tlsconnection conn, int64_t status, Httprespheaders hdrs, std::string body, bool keep_alive, bool head_p) {
  const auto wire = format_http_response_parts(status, hdrs, body, keep_alive, head_p);
  return tls::acr_tls_write(conn, wire);
}

/// Serializes and writes a complete non-chunked HTTP/1.1 response over TLS 1.3, returning updated TLSConnection or nil.
// local
// effects: !io
[[nodiscard]] std::optional<tls::Tlsconnection> tls_write_http_response(tls::Tlsconnection conn, HttpResp resp, bool keep_alive, bool head_p) {
  [[maybe_unused]] const auto _x_xar_t18_tmp697 = resp;
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":status"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":headers"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":body")))) {
    const auto status = al_narrow<int64_t>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":status"))));
    const auto hdrs = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":headers")));
    const auto body = al_narrow<std::string>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":body"))));
    return tls_write_http_response_parts(conn, status, hdrs, body, keep_alive, head_p);
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p): whether a
/// local pid names a live actor, with no monitor, spawn or allocation. Calls (self) so stock -O2 leaf inlining
/// never eliminates the direct call site.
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

/// Connection-scoped TLS stream gate. Holding the stream's TLSConnection here, not as a marker in the handler's
/// mailbox, means no drain (recv, recv-timeout, wildcard recv-match) or ALIEN_ACR_MAX_MBOX can hide a hand-off:
/// one Claim per epoch, and Close tells the connection actor whether its own state is still current.
/// st: 'idle, 'open (streaming), 'done (conn kept for Close) or 'dead; used: some stream was ever granted.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym tls_gate_loop(AlPid<TlsGateAns> owner, int64_t epoch, AlSym st, std::optional<tls::Tlsconnection> conn, bool ka, bool used) {
  const AlPid<TlsGateCmd> me = al_self();
  if (!_x_acr_rt_pid_alive(owner)) {
    return tls_gate_owner_down(me, used);
  } else {
    const auto xar_msg = al_recv(); // recv-match
    if (const auto* xar_v = al_get_if<TlsGateClaim>(xar_msg)) {
      const auto r = xar_v->reply_to;
      const auto e = xar_v->epoch;
      const auto n = xar_v->nonce;
      const auto c = xar_v->conn;
      const auto wire = xar_v->wire;
      const auto k = xar_v->ka;
      if (al_eq(st, al_sym("idle")) && (e == epoch) && al_equal(r, owner)) {
        const auto c2 = tls::acr_tls_write(c, wire);
        (void)(al_send(r, TlsGateReply{me, e, n, (al_is_null(c2) ? al_sym("fail") : al_sym("ok")), std::nullopt, false}));
        return tls_gate_loop(
          owner,
          epoch,
          (al_is_null(c2) ? al_sym("dead") : al_sym("open")),
          c2,
          al_truthy(k),
          true
        );
      } else {
        (void)(al_send(r, TlsGateReply{me, e, n, al_sym("fail"), std::nullopt, false}));
        return tls_gate_loop(owner, epoch, st, conn, ka, used);
      }
    }
    if (const auto* xar_v = al_get_if<TlsGateWrite>(xar_msg)) {
      const auto r = xar_v->reply_to;
      const auto sid = xar_v->sid;
      const auto n = xar_v->nonce;
      const auto wire = xar_v->wire;
      const auto fin = xar_v->finish;
      if (al_eq(st, al_sym("open")) && (sid == epoch) && (!al_is_null(conn))) {
        const auto c2 = al_if((al_len(wire) == int64_t{0}), [&]() { return conn; }, [&]() { return tls::acr_tls_write(conn, wire); });
        (void)(al_send(r, TlsGateReply{me, sid, n, (al_is_null(c2) ? al_sym("fail") : al_sym("ok")), std::nullopt, false}));
        return tls_gate_loop(
          owner,
          epoch,
          [&]() -> AlVal {
            if (al_is_null(c2)) {
              return al_sym("dead");
            } else if (al_truthy(fin)) {
              return al_sym("done");
            } else {
              return al_sym("open");
            }
          }(),
          c2,
          ka,
          used
        );
      } else {
        (void)(al_send(r, TlsGateReply{me, sid, n, al_sym("fail"), std::nullopt, false}));
        return tls_gate_loop(owner, epoch, st, conn, ka, used);
      }
    }
    if (const auto* xar_v = al_get_if<TlsGateClose>(xar_msg)) {
      const auto r = xar_v->reply_to;
      const auto e = xar_v->epoch;
      const auto n = xar_v->nonce;
      if (!(al_equal(r, owner) && (e == epoch))) {
        (void)(al_send(r, TlsGateReply{me, e, n, al_sym("abort"), std::nullopt, false}));
        return tls_gate_loop(owner, epoch, st, conn, ka, used);
      } else if (al_eq(st, al_sym("idle"))) {
        (void)(al_send(r, TlsGateReply{me, e, n, al_sym("free"), std::nullopt, false}));
        return tls_gate_loop(
          owner,
          al_fx_add(epoch, int64_t{1}),
          al_sym("idle"),
          std::nullopt,
          false,
          used
        );
      } else if (al_eq(st, al_sym("done"))) {
        (void)(al_send(r, TlsGateReply{me, e, n, al_sym("done"), conn, ka}));
        return tls_gate_loop(
          owner,
          al_fx_add(epoch, int64_t{1}),
          al_sym("idle"),
          std::nullopt,
          false,
          used
        );
      } else {
        (void)(al_send(r, TlsGateReply{me, e, n, al_sym("abort"), std::nullopt, false}));
        return tls_gate_loop(owner, epoch, al_sym("dead"), std::nullopt, false, used);
      }
    }
    if (al_is_pair(xar_msg) &&
      al_eq(al_head(xar_msg), al_sym("down")) &&
      (al_is_pair(al_tail(xar_msg)) &&
        (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
      const auto p = al_head(al_tail(xar_msg));
      if (al_equal(p, owner)) {
        return tls_gate_owner_down(me, used);
      }
    }
    return tls_gate_loop(owner, epoch, st, conn, ka, used);
  }
}

/// The gate's connection actor exited: a gate that never streamed exits at once (no producer can hold one of
/// its handles); one that streamed lingers 500 ms first.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym tls_gate_owner_down(AlPid<TlsGateCmd> me, bool used) {
  if (used) {
    return tls_gate_linger(me, al_fx_add(al_sys_time_ns(), int64_t{500000000}));
  } else {
    return al_sym("owner-down");
  }
}

/// Linger until deadline-ns, failing every command (queued ones first) so a late producer returns at once; the
/// deadline is checked before each receive, so continuous producer traffic cannot extend it. Later callers find
/// the gate dead through the runtime's liveness check.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym tls_gate_linger(AlPid<TlsGateCmd> me, int64_t deadline_ns) {
  const auto left_ms = al_fx_div(al_fx_sub(deadline_ns, al_sys_time_ns()), int64_t{1000000});
  if (left_ms <= int64_t{0}) {
    return al_sym("owner-down");
  } else {
    const auto xar_msg = al_recv_timeout(left_ms); // recv-match
    if (al_is_null(xar_msg)) {
      return al_sym("owner-down");
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<TlsGateWrite>(xar_m)) {
        const auto r = xar_v->reply_to;
        const auto sid = xar_v->sid;
        const auto n = xar_v->nonce;
        [[maybe_unused]] const auto _w = xar_v->wire;
        [[maybe_unused]] const auto _f = xar_v->finish;
        (void)(al_send(r, TlsGateReply{me, sid, n, al_sym("fail"), std::nullopt, false}));
        return tls_gate_linger(me, deadline_ns);
      }
      if (const auto* xar_v = al_get_if<TlsGateClaim>(xar_m)) {
        const auto r = xar_v->reply_to;
        const auto e = xar_v->epoch;
        const auto n = xar_v->nonce;
        [[maybe_unused]] const auto _c = xar_v->conn;
        [[maybe_unused]] const auto _w = xar_v->wire;
        [[maybe_unused]] const auto _k = xar_v->ka;
        (void)(al_send(r, TlsGateReply{me, e, n, al_sym("fail"), std::nullopt, false}));
        return tls_gate_linger(me, deadline_ns);
      }
      if (const auto* xar_v = al_get_if<TlsGateClose>(xar_m)) {
        const auto r = xar_v->reply_to;
        const auto e = xar_v->epoch;
        const auto n = xar_v->nonce;
        (void)(al_send(r, TlsGateReply{me, e, n, al_sym("abort"), std::nullopt, false}));
        return tls_gate_linger(me, deadline_ns);
      }
      return tls_gate_linger(me, deadline_ns);
    }
  }
}

/// Spawn the gate for connection actor owner; it exits with owner (after the grace period if it streamed).
// local
// effects: (!io !actors)
[[nodiscard]] AlPid<TlsGateCmd> tls_gate_spawn(AlPid<TlsGateAns> owner) {
  return al_spawn([=]() -> AlVal {
    (void)(al_monitor(owner));
    return tls_gate_loop(owner, int64_t{1}, al_sym("idle"), std::nullopt, false, false);
  }, nullptr);
}

/// Build a GateRes; the typed signature carries the tuple type out of recv-match clauses.
// local
[[nodiscard]] GateRes gate_res(AlSym outcome, std::optional<tls::Tlsconnection> conn, bool ka) {
  return std::make_tuple(outcome, conn, ka);
}

/// Wait for the gate's reply to (key, nonce) without monitoring it: after each silent slice (doubling to 1 s) ask
/// the runtime whether the gate still lives. Returns the reply, 'gone (gate dead) or 'timeout at deadline-ns.
// local
// effects: (!io !actors)
[[nodiscard]] GateRes tls_gate_await(AlPid<TlsGateCmd> gate, int64_t key, int64_t nonce, int64_t slice_ms, int64_t deadline_ns) {
  const auto left_ms = al_fx_div(al_fx_sub(deadline_ns, al_sys_time_ns()), int64_t{1000000});
  const auto last = (left_ms <= slice_ms);
  const auto wait_ms = [&]() -> AlVal {
    if (!al_truthy(last)) {
      return slice_ms;
    } else if (left_ms > int64_t{0}) {
      return left_ms;
    } else {
      return int64_t{0};
    }
  }();
  const GateRes res = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(wait_ms); // recv-match
    if (al_is_null(xar_msg)) {
      return gate_res((al_truthy(last) ? al_sym("timeout") : al_sym("slow")), std::nullopt, false);
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<TlsGateReply>(xar_m)) {
        const auto from = xar_v->from;
        const auto k = xar_v->key;
        const auto n = xar_v->nonce;
        const auto outcome = xar_v->outcome;
        const auto conn = xar_v->conn;
        const auto ka = xar_v->ka;
        if (al_equal(from, gate) && (k == key) && (n == nonce)) {
          return gate_res(outcome, conn, al_truthy(ka));
        }
      }
      return nullptr;
    }
  }();
  if (!(al_eq(al_at_c<0>(res), al_sym("slow")))) {
    return res;
  } else if (_x_acr_rt_pid_alive(gate)) {
    return tls_gate_await(
      gate,
      key,
      nonce,
      al_if((slice_ms < int64_t{500}), [&]() { return al_fx_mul(slice_ms, int64_t{2}); }, [&]() { return int64_t{1000}; }),
      deadline_ns
    );
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return gate_res(al_sym("gone"), std::nullopt, false);
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<TlsGateReply>(xar_m)) {
        const auto from = xar_v->from;
        const auto k = xar_v->key;
        const auto n = xar_v->nonce;
        const auto outcome = xar_v->outcome;
        const auto conn = xar_v->conn;
        const auto ka = xar_v->ka;
        if (al_equal(from, gate) && (k == key) && (n == nonce)) {
          return gate_res(outcome, conn, al_truthy(ka));
        }
      }
      return {};
    }
  }
}

/// Send cmd, keyed by key and nonce, to gate and wait up to wait-ms (1 ms to one day) for its reply; a gate that
/// already exited answers 'gone at once. A timeout aborts the connection by closing raw-fd, which fails any
/// blocked gate write at once, then collects that late reply.
// local
// effects: (!io !actors)
[[nodiscard]] GateRes tls_gate_request(AlPid<TlsGateCmd> gate, TlsGateCmd cmd, int64_t key, int64_t nonce, int64_t wait_ms, int64_t raw_fd) {
  if (!_x_acr_rt_pid_alive(gate)) {
    return gate_res(al_sym("gone"), std::nullopt, false);
  } else {
    const auto ms = [&]() -> AlVal {
      if (wait_ms > int64_t{86400000}) {
        return int64_t{86400000};
      } else if (wait_ms < int64_t{1}) {
        return int64_t{1};
      } else {
        return wait_ms;
      }
    }();
    [[maybe_unused]] const auto _s = al_send(gate, cmd);
    const auto res = tls_gate_await(
      gate,
      key,
      nonce,
      int64_t{1},
      al_fx_add(al_sys_time_ns(), al_fx_mul(ms, int64_t{1000000}))
    );
    if (al_eq(al_at_c<0>(res), al_sym("timeout"))) {
      (void)(net::acr_tcp_close(raw_fd));
      (void)(tls_gate_await(
        gate,
        key,
        nonce,
        int64_t{1},
        al_fx_add(al_sys_time_ns(), int64_t{1000000000})
      ));
      return res;
    } else {
      return res;
    }
  }
}

/// Write one chunk (finish nil) or the terminator (finish t) of HTTPS stream st through its gate, from the
/// connection actor or any other actor, returning whether the gate encrypted and sent it.
// local
// effects: (!io !actors)
[[nodiscard]] bool tls_gate_call(HttpStreamHandle st, std::string wire, bool finish) {
  [[maybe_unused]] const auto _x_xar_t18_tmp697 = st;
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":tls-gate"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":tls-sid"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":tls-fd"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":timeout-ms")))) {
    const auto gate = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":tls-gate")));
    const auto sid = al_narrow<int64_t>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":tls-sid"))));
    const auto raw_fd = al_narrow<int64_t>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":tls-fd"))));
    const auto tmo = al_narrow<int64_t>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":timeout-ms"))));
    const AlPid<TlsGateAns> me = al_self();
    const auto nonce = al_sys_time_ns();
    const auto res = tls_gate_request(
      gate,
      TlsGateWrite{me, sid, nonce, wire, finish},
      sid,
      nonce,
      al_if((tmo > int64_t{0}), [&]() { return tmo; }, [&]() { return int64_t{15000}; }),
      raw_fd
    );
    return al_eq(al_at_c<0>(res), al_sym("ok"));
  } else {
    return false;
  }
}

/// Start a chunked/SSE response, or a header-only response when the method or status forbids a body.
/// Handler framing fields are replaced; an informational status never keeps the connection alive. Over HTTPS
/// only the connection actor may start, with the unmodified current request record (anything else is refused
/// without writing); its TLS gate grants one stream per request, whose handle any actor may write and end.
/// RFC 9112 Section 6.1: an HTTP/1.0 request never gets Transfer-Encoding, so its body streams raw and the
/// connection closes to delimit it (:raw), while HTTP/1.1 keeps chunked framing.
// effects: (!io !actors)
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] HttpStreamHandle acr_http_stream_start(HttpStreamReq rq, int64_t status0, std::optional<std::unordered_map<K, U>> headers) {
  [[maybe_unused]] const auto _x_xar_t18_tmp697 = rq;
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":fd"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":method"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":version"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":keep-alive"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":write-timeout-ms")))) {
    const auto fd = al_narrow<int64_t>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":fd"))));
    const auto method = al_narrow<std::string>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":method"))));
    const auto version = al_narrow<std::string>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":version"))));
    const auto req_ka = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":keep-alive")));
    const auto tmo = al_narrow<int64_t>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":write-timeout-ms"))));
    const auto status = valid_http_status(status0);
    const auto no_body = al_or(status_no_body_p(status), [&]() -> AlVal { return al_equal(method, "HEAD"); });
    const auto raw = ((!al_truthy(no_body)) && al_equal(version, "HTTP/1.0"));
    const auto ka = al_if(al_truthy(status_interim_p(status)), [&]() { return nullptr; }, [&]() { return req_ka; });
    const auto hdrs = al_if(al_is_null(headers), [&]() { return AlMap{}; }, [&]() { return headers; });
    const auto ka_eff = al_and(
      ka,
      [&]() -> AlVal {
        return ((!al_truthy(raw)) && (!al_truthy(headers_closes_conn_p(hdrs))));
      }
    );
    const auto wire = stream_head_wire(status, hdrs, no_body, raw, ka_eff);
    [[maybe_unused]] const auto _x_xar_t18_tmp697_2 = rq;
    if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697_2)) &&
      ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697_2, al_sym(":tls-conn"))) &&
      ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697_2, al_sym(":tls-owner"))) &&
      ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697_2, al_sym(":tls-gate"))) &&
      ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697_2, al_sym(":tls-epoch")))) {
      const auto tls_conn = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697_2, al_sym(":tls-conn")));
      const auto owner = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697_2, al_sym(":tls-owner")));
      const auto gate = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697_2, al_sym(":tls-gate")));
      const auto epoch = al_narrow<int64_t>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697_2, al_sym(":tls-epoch"))));
      const AlPid<TlsGateAns> me = al_self();
      if (al_equal(me, owner)) {
        const auto raw_fd = tls_conn_fd(tls_conn);
        const auto nonce = al_sys_time_ns();
        const auto res = tls_gate_request(
          gate,
          TlsGateClaim{me, epoch, nonce, tls_conn, wire, al_truthy(ka_eff)},
          epoch,
          nonce,
          al_if((tmo > int64_t{0}), [&]() { return tmo; }, [&]() { return int64_t{15000}; }),
          raw_fd
        );
        return AlMap{
          {al_sym(":fd"), fd},
          {al_sym(":keep-alive"), ka_eff},
          {al_sym(":timeout-ms"), tmo},
          {al_sym(":ok"), al_eq(al_at_c<0>(res), al_sym("ok"))},
          {al_sym(":no-body"), no_body},
          {al_sym(":raw"), raw},
          {al_sym(":tls-gate"), gate},
          {al_sym(":tls-sid"), epoch},
          {al_sym(":tls-fd"), raw_fd},
          {al_sym(":tls-starter"), me},
        };
      } else {
        return AlMap{
          {al_sym(":fd"), fd},
          {al_sym(":keep-alive"), nullptr},
          {al_sym(":timeout-ms"), tmo},
          {al_sym(":ok"), nullptr},
          {al_sym(":no-body"), no_body},
          {al_sym(":raw"), nullptr},
        };
      }
    } else if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697_2)) &&
      ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697_2, al_sym(":tls-conn")))) {
      return AlMap{
        {al_sym(":fd"), fd},
        {al_sym(":keep-alive"), nullptr},
        {al_sym(":timeout-ms"), tmo},
        {al_sym(":ok"), nullptr},
        {al_sym(":no-body"), no_body},
        {al_sym(":raw"), nullptr},
      };
    } else {
      const auto ok = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_xar_t18_tmp697_3 = net::acr_tcp_write_opt(fd, wire, tmo);
        if (al_is_null(_x_xar_t18_tmp697_3)) {
          return nullptr;
        } else {
          const auto nw = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697_3);
          return (nw == al_len(wire));
        }
      }();
      return AlMap{
        {al_sym(":fd"), fd},
        {al_sym(":keep-alive"), ka_eff},
        {al_sym(":timeout-ms"), tmo},
        {al_sym(":ok"), ok},
        {al_sym(":no-body"), no_body},
        {al_sym(":raw"), raw},
      };
    }
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Writes one HTTP/1.1 chunked transfer-encoding frame (raw bytes for an HTTP/1.0 :raw stream) to stream
/// handle st (HTTP or HTTPS), returning t on success.
// effects: (!io !actors)
[[nodiscard]] bool acr_http_stream_chunk(HttpStreamHandle st, std::string data) {
  [[maybe_unused]] const auto _x_xar_t18_tmp697 = st;
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":ok"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":no-body"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":fd"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":timeout-ms"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":raw")))) {
    const auto ok = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":ok")));
    const auto no_body = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":no-body")));
    const auto fd = al_narrow<int64_t>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":fd"))));
    const auto tmo = al_narrow<int64_t>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":timeout-ms"))));
    const auto raw = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":raw")));
    const auto gate = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":tls-gate")));
    if (!al_truthy(ok)) {
      return false;
    } else if (al_truthy(no_body) || (al_len(data) == int64_t{0})) {
      return true;
    } else {
      const auto frame = al_if(al_truthy(raw), [&]() { return data; }, [&]() { return al_cat(int_to_hex(al_len(data)), "\r\n", data, "\r\n"); });
      [[maybe_unused]] const auto _x_xar_t18_tmp697_2 = gate;
      if (al_is_null(_x_xar_t18_tmp697_2)) {
        [[maybe_unused]] const auto _x_xar_t18_tmp697_3 = net::acr_tcp_write_opt(fd, frame, tmo);
        if (al_is_null(_x_xar_t18_tmp697_3)) {
          return false;
        } else {
          const auto nw = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697_3);
          return (nw == al_len(frame));
        }
      } else {
        return tls_gate_call(st, frame, false);
      }
    }
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Finish a chunked stream (no terminator on header-only or HTTP/1.0 :raw responses, whose close ends the body),
/// returning a streamed completion marker record handlers can return directly; HTTPS final state stays at the gate.
// effects: (!io !actors)
[[nodiscard]] HttpStreamDone acr_http_stream_end(HttpStreamHandle st) {
  [[maybe_unused]] const auto _x_xar_t18_tmp697 = st;
  if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":ok"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":keep-alive"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":no-body"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":raw"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":fd"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":timeout-ms")))) {
    const auto ok = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":ok")));
    const auto ka = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":keep-alive")));
    const auto no_body = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":no-body")));
    const auto raw = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":raw")));
    const auto fd = al_narrow<int64_t>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":fd"))));
    const auto tmo = al_narrow<int64_t>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":timeout-ms"))));
    const auto gate = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":tls-gate")));
    if (!al_truthy(ok)) {
      return AlMap{
        {al_sym(":streamed"), true},
        {al_sym(":keep-alive"), nullptr},
        {al_sym(":ok"), nullptr},
      };
    } else if (!al_is_null(gate)) {
      const auto wrote_ok = tls_gate_call(
        st,
        ((al_truthy(no_body) || al_truthy(raw)) ? al_str("") : al_str("0\r\n\r\n")),
        true
      );
      return AlMap{
        {al_sym(":streamed"), true},
        {al_sym(":keep-alive"), al_and(wrote_ok, [&]() -> AlVal { return ka; })},
        {al_sym(":ok"), wrote_ok},
      };
    } else if (al_truthy(no_body) || al_truthy(raw)) {
      return AlMap{{al_sym(":streamed"), true}, {al_sym(":keep-alive"), ka}, {al_sym(":ok"), true}};
    } else {
      const auto wrote_ok = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_xar_t18_tmp697_2 = net::acr_tcp_write_opt(fd, "0\r\n\r\n", tmo);
        if (al_is_null(_x_xar_t18_tmp697_2)) {
          return nullptr;
        } else {
          const auto nw = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697_2);
          return (nw == int64_t{5});
        }
      }();
      return AlMap{
        {al_sym(":streamed"), true},
        {al_sym(":keep-alive"), al_and(wrote_ok, [&]() -> AlVal { return ka; })},
        {al_sym(":ok"), wrote_ok},
      };
    }
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Read path into a buffered HTTP response for HTTPS or fd-less requests, turning any read failure into 404.
// local
// effects: (!fs-ro !try)
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] HttpHandlerOut send_file_read_fallback(int64_t status, std::unordered_map<K, U> hdrs, bool closes, std::string path) {
  const auto rd = al_try([=]() -> std::string {
    return al_read_file(path);
  });
  const auto hdrs_tls = copy_str_headers(
    hdrs,
    al_map_keys(hdrs),
    al_if(closes, [&]() { return AlMap{{"connection", "close"}}; }, [&]() { return AlMap{}; })
  );
  if (al_is_vec(rd) && al_eq(al_at_c<0>(rd), al_sym("ok")) && al_is_str(al_at_c<1>(rd))) {
    return acr_http_response(status, hdrs_tls, al_at_c<1>(rd));
  } else {
    return acr_http_text(int64_t{404}, "Not Found");
  }
}

/// Zero-copy send-file path for plain TCP: writes headers and file bytes directly to fd.
// local
// effects: (!io !fs-ro !actors)
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] HttpHandlerOut send_file_zero_copy(int64_t fd, std::string method, bool req_ka, int64_t tmo, int64_t status, std::unordered_map<K, U> hdrs, bool closes, std::string path, int64_t size) {
  const auto bodyless = al_or(status_no_body_p(status), [&]() -> AlVal { return al_equal(method, "HEAD"); });
  const auto ka = al_if(al_truthy(status_interim_p(status)), [&]() { return nullptr; }, [&]() { return req_ka; });
  const auto ka_eff = al_and(ka, [&]() -> AlVal { return (!closes); });
  const auto ft = format_headers_tracked(
    hdrs,
    al_map_keys(hdrs),
    al_list(format_status_line(status)),
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    true,
    true
  );
  const auto h1 = al_at_c<0>(ft);
  const auto h2 = al_if(al_truthy(status_no_body_p(status)), [&]() { return h1; }, [&]() { return al_cons(al_cat("content-length: ", al_str(size), "\r\n"), h1); });
  const auto h3 = al_cons((al_truthy(ka_eff) ? "connection: keep-alive\r\n" : "connection: close\r\n"), h2);
  const auto wire = al_bytes_concat(al_reverse(al_cons("\r\n", h3)));
  const auto body_cnt = (al_truthy(bodyless) ? int64_t{0} : size);
  if ((body_cnt + al_len(wire)) > int64_t{1152921504606846975LL}) {
    return acr_http_text(int64_t{500}, "Internal Server Error");
  } else {
    [[maybe_unused]] const auto _x_xar_t18_tmp697 = net::acr_net_sendfile_status(fd, wire, path, int64_t{0}, body_cnt, tmo);
    if (al_is_null(_x_xar_t18_tmp697)) {
      return AlMap{
        {al_sym(":streamed"), true},
        {al_sym(":keep-alive"), nullptr},
        {al_sym(":ok"), nullptr},
      };
    } else {
      const auto nw = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
      if (nw < int64_t{0}) {
        return acr_http_text(int64_t{404}, "Not Found");
      } else {
        const auto ok = (nw == al_fx_add(al_len(wire), body_cnt));
        return AlMap{
          {al_sym(":streamed"), true},
          {al_sym(":keep-alive"), al_and(ok, [&]() -> AlVal { return ka_eff; })},
          {al_sym(":ok"), ok},
        };
      }
    }
  }
}

/// Serves regular file path as a complete response from inside a handler. Handler Content-Length,
/// Transfer-Encoding and Connection entries are normalized (one canonical Connection: close is emitted
/// if closing), on both transports. Over plain TCP (including HEAD/304) the runtime reopens path
/// non-blocking and validates regular-file mode & size before writing headers + zero-copy body; over
/// HTTPS the fallback catches open/read failures cleanly as 404. A missing, unreadable, or non-regular
/// path (directory, FIFO, socket, device) yields a 404 response; a size beyond the fixnum range yields 500.
// effects: (!io !actors !fs-ro !try)
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] HttpHandlerOut acr_http_send_file(HttpSendFileReq rq, int64_t status0, std::optional<std::unordered_map<K, U>> headers, std::string path) {
  const auto status = valid_http_status(status0);
  const auto st = al_sys_stat(path);
  const auto hdrs0 = al_if(al_is_null(headers), [&]() { return AlMap{}; }, [&]() { return headers; });
  const auto closes = headers_closes_conn_p(hdrs0);
  const auto hdrs = strip_framing_loop(hdrs0, al_map_keys(hdrs0));
  if (al_is_null(st) || (!((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}))) {
    return acr_http_text(int64_t{404}, "Not Found");
  } else if (al_head(st) > int64_t{1152921504606846975LL}) {
    return acr_http_text(int64_t{500}, "Internal Server Error");
  } else {
    [[maybe_unused]] const auto _x_xar_t18_tmp697 = rq;
    if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697)) &&
      ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":tls-conn")))) {
      return send_file_read_fallback(status, hdrs, al_truthy(closes), path);
    } else if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697)) &&
      ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":fd"))) &&
      ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":method")))) {
      [[maybe_unused]] const auto _x_xar_t18_tmp698 = al_if(([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":keep-alive"))), [&]() { return ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":keep-alive"))); }, [&]() { return nullptr; });
      [[maybe_unused]] const auto _x_xar_t18_tmp699 = al_narrow<int64_t>(al_if(([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":write-timeout-ms"))), [&]() { return ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":write-timeout-ms"))); }, [&]() { return int64_t{15000}; }));
      const auto fd = al_narrow<int64_t>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":fd"))));
      const auto method = al_narrow<std::string>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":method"))));
      const auto req_ka = _x_xar_t18_tmp698;
      const auto tmo = _x_xar_t18_tmp699;
      return send_file_zero_copy(
        fd,
        method,
        al_truthy(req_ka),
        tmo,
        status,
        hdrs,
        al_truthy(closes),
        path,
        al_head(st)
      );
    } else {
      return send_file_read_fallback(status, hdrs, al_truthy(closes), path);
    }
  }
}

/// Checks whether route method matches request method ("*" matches any method).
// local
[[nodiscard]] bool route_method_ok_p(std::string route_method, std::string req_method) {
  return (al_equal(route_method, "*") || al_equal(route_method, req_method));
}

/// Builds an exact-path route for acr-http-router-typed ("*" as the method matches every method).
// effects: !e
[[nodiscard]] Route acr_http_route(std::string method, std::string path, std::function<HttpHandlerOut(HttpReq)> handler) {
  return make_route(method, path, nullptr, handler);
}

/// Builds a prefix route matching every request path that starts with path.
// effects: !e
[[nodiscard]] Route acr_http_route_prefix(std::string method, std::string path, std::function<HttpHandlerOut(HttpReq)> handler) {
  return make_route(method, path, true, handler);
}

/// Index exact routes once, retaining the first declaration for each method/path pair.
/// Two map levels avoid allocating a composite string at dispatch or conflating keys with spaces.
// local
// effects: !e
[[nodiscard]] std::pair<ExactRoutes, std::vector<int64_t>> index_routes(std::vector<Route> routes, int64_t rank, ExactRoutes exact, std::vector<int64_t> dynamic) {
  if (al_list_empty(routes)) {
    return std::pair<ExactRoutes, std::vector<int64_t>>{exact, al_reverse(dynamic)};
  } else {
    const auto r = al_head(routes);
    const auto method = r.method;
    const auto path = r.path;
    if (al_truthy(r.prefix) || al_equal(method, "*")) {
      return index_routes(
        al_tail(routes),
        al_fx_add(rank, int64_t{1}),
        exact,
        al_cons(rank, dynamic)
      );
    } else {
      const auto paths = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_xar_t18_tmp697 = al_get(exact, method);
        if (al_is_null(_x_xar_t18_tmp697)) {
          return AlMap{};
        } else {
          const auto old = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
          return old;
        }
      }();
      return index_routes(
        al_tail(routes),
        al_fx_add(rank, int64_t{1}),
        al_if(al_has(paths, path), [&]() { return exact; }, [&]() { return al_put(exact, method, al_put(paths, path, rank)); }),
        dynamic
      );
    }
  }
}

/// Only prefix or wildcard routes declared before an exact match can override it. The dead-branch union hands the
/// request to the handler unchecked here (see RouteReq).
// local
// effects: (!io !actors !e)
[[nodiscard]] HttpHandlerOut route_dispatch_loop(std::vector<Route> routes, std::vector<int64_t> dynamic, RouteReq req, std::string method, std::string path, std::optional<int64_t> exact) {
  if (al_list_empty(dynamic) || ((!al_is_null(exact)) && (al_head(dynamic) >= exact))) {
    if (al_is_null(exact)) {
      return acr_http_text(int64_t{404}, "Not Found");
    } else {
      return ((al_at(routes, exact)).handler)(al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("req"); }, [&]() { return req; }));
    }
  } else {
    const auto r = al_at(routes, al_head(dynamic));
    if (route_method_ok_p(r.method, method) &&
      al_truthy(al_if(al_truthy(r.prefix), [&]() { return starts_with_p(path, r.path); }, [&]() { return al_equal(path, r.path); }))) {
      return r.handler(al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("req"); }, [&]() { return req; }));
    } else {
      return route_dispatch_loop(routes, al_tail(dynamic), req, method, path, exact);
    }
  }
}

/// Builds a typed handler with constant-time exact lookup and declaration-order fallback. The closures declare no
/// result type: each branch returns a route handler's HttpHandlerOut or a 404 HttpResp, so the result needs no
/// second runtime check on every request, and they check only the RouteReq fields of the request.
// effects: (!io !actors !e)
[[nodiscard]] std::function<HttpHandlerOut(HttpReq)> acr_http_router_typed(std::vector<Route> routes) {
  if ((!al_list_empty(routes)) &&
    al_list_empty(al_tail(routes)) &&
    (!al_truthy(al_head(routes).prefix))) {
    const auto r = al_head(routes);
    const auto method = http_intern_method(r.method);
    const auto path = r.path;
    const auto action = r.handler;
    const auto any_method = al_equal(method, "*");
    return [=](RouteReq req) -> AlVal {
      const auto m = al_get(req, al_sym(":method"));
      const auto p = al_get(req, al_sym(":path"));
      if ((al_truthy(any_method) || al_eq(method, m) || al_equal(method, m)) &&
        (al_eq(path, p) || al_equal(path, p))) {
        return action(al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("req"); }, [&]() { return req; }));
      } else {
        return acr_http_text(int64_t{404}, "Not Found");
      }
    };
  } else {
    const auto table = index_routes(routes, int64_t{0}, {}, {});
    const auto exact = al_head(table);
    const auto dynamic = al_tail(table);
    const std::vector<Route> entries = al_vec_from_list(routes);
    return [=](RouteReq req) -> AlVal {
      [[maybe_unused]] const auto _x_xar_t18_tmp697 = req;
      if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697)) &&
        ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":method"))) &&
        ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":path")))) {
        const auto method = al_narrow<std::string>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":method"))));
        const auto path = al_narrow<std::string>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":path"))));
        const auto hit = [&]() -> AlVal {
          [[maybe_unused]] const auto _x_xar_t18_tmp697_2 = al_get(exact, method);
          if (al_is_null(_x_xar_t18_tmp697_2)) {
            return nullptr;
          } else {
            const auto by_path = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697_2);
            return al_get(by_path, path);
          }
        }();
        return route_dispatch_loop(entries, dynamic, req, method, path, hit);
      } else {
        throw std::runtime_error(al_str("Match failure"));
      }
    };
  }
}

/// Keeps a legacy route's method/path typed: a non-string field can never match a request.
// local
template <typename A = AlVal>
[[nodiscard]] std::string route_field_str(A field) {
  if (al_is_str(field)) {
    return al_str(field);
  } else {
    return "";
  }
}

/// Coerce a runtime-checked map into HttpRespHeaders at the shallow container guard boundary.
// local
[[nodiscard]] Httprespheaders coerce_resp_hdrs(Httprespheaders h) {
  return h;
}

/// Normalize any map returned by an untyped/legacy handler into HttpHandlerOut (defaulting missing
/// :headers to an empty map, dropping unknown extra keys, and ignoring a falsy :streamed nil).
// local
template <typename V = AlVal>
[[nodiscard]] HttpHandlerOut normalize_handler_map(std::unordered_map<AlSym, V> res) {
  if (al_has(res, al_sym(":streamed")) && (!(al_is_null(al_get(res, al_sym(":streamed")))))) {
    return AlMap{
      {al_sym(":streamed"), true},
      {al_sym(":keep-alive"), (al_has(res, al_sym(":keep-alive")) && (!(al_is_null(al_get(res, al_sym(":keep-alive"))))))},
      {al_sym(":ok"), (al_has(res, al_sym(":ok")) ? (!(al_is_null(al_get(res, al_sym(":ok"))))) : true)},
    };
  } else {
    const auto s0 = al_if(al_has(res, al_sym(":status")), [&]() { return al_get(res, al_sym(":status")); }, [&]() { return int64_t{200}; });
    const auto status = al_if((al_truthy(fixnump(s0)) && (s0 >= int64_t{100}) && (s0 <= int64_t{999})), [&]() { return s0; }, [&]() { return int64_t{200}; });
    const auto h0 = al_if(al_has(res, al_sym(":headers")), [&]() { return al_get(res, al_sym(":headers")); }, [&]() { return nullptr; });
    const auto hdrs = al_if(al_is_map(h0), [&]() { return coerce_resp_hdrs(h0); }, [&]() { return AlMap{}; });
    const auto b0 = al_if(al_has(res, al_sym(":body")), [&]() { return al_get(res, al_sym(":body")); }, [&]() { return ""; });
    const auto body = al_if(al_is_str(b0), [&]() { return b0; }, [&]() { return ""; });
    return AlMap{{al_sym(":status"), status}, {al_sym(":headers"), hdrs}, {al_sym(":body"), body}};
  }
}

/// True when a legacy handler's map already is a normalized buffered response: exactly the three fields
/// :status (a valid 3-digit fixnum), :headers (a map) and :body (a string), which normalize-handler-map copies unchanged.
// local
template <typename V = AlVal>
[[nodiscard]] bool normalized_resp_p(std::unordered_map<AlSym, V> res) {
  const auto st = al_get(res, al_sym(":status"));
  return ((al_len(res) == int64_t{3}) &&
    al_truthy(fixnump(st)) &&
    (st >= int64_t{100}) &&
    (st <= int64_t{999}) &&
    al_is_map(al_get(res, al_sym(":headers"))) &&
    al_is_str(al_get(res, al_sym(":body"))));
}

/// Views a response map that normalized-resp-p accepted as an HttpResp; the parameter check proves the record.
// local
[[nodiscard]] HttpResp as_http_resp(HttpResp r) {
  return r;
}

/// Wrap an untyped legacy route handler in a closure whose return value is normalized to HttpHandlerOut.
// local
// effects: !dyn
template <typename H = AlVal>
[[nodiscard]] std::function<HttpHandlerOut(HttpReq)> wrap_legacy_handler(H handler) {
  return [=](auto req) -> AlVal {
    const auto out = (al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("fn"); }, [&]() { return handler; }))(al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("req"); }, [&]() { return req; }));
    const auto res = al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("res"); }, [&]() { return out; });
    if (!al_is_map(res)) {
      return acr_http_text(int64_t{500}, "Invalid Handler Response");
    } else if (normalized_resp_p(res)) {
      return out;
    } else {
      return normalize_handler_map(res);
    }
  };
}

/// Converts one legacy (method path handler) or ('prefix method path handler) list into a Route,
/// normalizing a trailing-star pattern to a prefix match; nil for a malformed entry.
// local
// effects: !dyn
template <typename R = AlVal>
[[nodiscard]] std::optional<LegacyRoute> legacy_route(R route0) {
  const auto route = al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("route"); }, [&]() { return route0; });
  if (!al_is_pair(route)) {
    return std::nullopt;
  } else if (al_eq(al_head(route), al_sym("prefix"))) {
    return make_route(
      route_field_str(al_nth(int64_t{1}, route)),
      route_field_str(al_nth(int64_t{2}, route)),
      true,
      wrap_legacy_handler(al_nth(int64_t{3}, route))
    );
  } else {
    const auto pattern = route_field_str(al_nth(int64_t{1}, route));
    const auto n = al_len(pattern);
    if ((n > int64_t{0}) && (al_at(pattern, al_fx_sub(n, int64_t{1})) == int64_t{42})) {
      return make_route(
        route_field_str(al_nth(int64_t{0}, route)),
        al_sub(pattern, int64_t{0}, al_fx_sub(n, int64_t{1})),
        true,
        wrap_legacy_handler(al_nth(int64_t{2}, route))
      );
    } else {
      return make_route(
        route_field_str(al_nth(int64_t{0}, route)),
        pattern,
        nullptr,
        wrap_legacy_handler(al_nth(int64_t{2}, route))
      );
    }
  }
}

/// Builds the typed route table of a legacy route list, preserving declaration order and skipping malformed entries.
// local
// effects: !dyn
template <typename R = AlVal>
[[nodiscard]] std::vector<LegacyRoute> legacy_routes(std::vector<R> routes, std::vector<LegacyRoute> acc) {
  if (al_list_empty(routes)) {
    return al_reverse(acc);
  } else {
    const auto rt = legacy_route(al_head(routes));
    return legacy_routes(
      al_tail(routes),
      al_if(al_is_null(rt), [&]() { return acc; }, [&]() { return al_cons(rt, acc); })
    );
  }
}

/// Dispatches a single exact 4..8B legacy route with direct closure call and zero-tag-check 32-bit path compares.
// local
// effects: !dyn
template <typename H = AlVal>
[[nodiscard]] std::function<HttpHandlerOut(HttpReq)> legacy_single_exact_4_8(std::string method, int64_t plen, int64_t w0, int64_t off1, int64_t w1, H handler) {
  return [=](auto req) -> AlVal {
    if (!al_is_map(req)) {
      return acr_http_text(int64_t{404}, "Not Found");
    } else {
      const auto m = al_get(req, al_sym(":method"));
      const auto p = al_get(req, al_sym(":path"));
      if ((al_eq(method, m) || al_equal(method, m)) &&
        al_is_str(p) &&
        al_eq(al_len(p), plen) &&
        al_eq(al_bytes_u32_at(p, int64_t{0}), w0) &&
        al_eq(al_bytes_u32_at(p, off1), w1)) {
        const auto out = (al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("fn"); }, [&]() { return handler; }))(al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("req"); }, [&]() { return req; }));
        const auto res = al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("res"); }, [&]() { return out; });
        if (!al_is_map(res)) {
          return acr_http_text(int64_t{500}, "Invalid Handler Response");
        } else if (al_eq(al_len(res), int64_t{3}) &&
          al_truthy([&]() -> AlVal {
            const auto st = al_get(res, al_sym(":status"));
            return al_and(
              fixnump(st),
              [&]() -> AlVal {
                return ((st >= int64_t{100}) && (st <= int64_t{999}));
              }
            );
          }()) &&
          al_is_map(al_get(res, al_sym(":headers"))) &&
          al_is_str(al_get(res, al_sym(":body")))) {
          return out;
        } else {
          return normalize_handler_map(res);
        }
      } else {
        return acr_http_text(int64_t{404}, "Not Found");
      }
    }
  };
}

/// Dispatches a single exact legacy route in one fused closure: specializes exact-method 4..8B paths into a
/// typed-capture direct-call closure and keeps a compact fused closure for wildcard or non-4..8B paths.
// local
// effects: !dyn
template <typename H = AlVal>
[[nodiscard]] std::function<HttpHandlerOut(HttpReq)> legacy_single_exact_router(std::string method0, std::string path, H handler) {
  const auto method = http_intern_method(method0);
  const auto any_method = al_equal(method, "*");
  const auto plen = al_len(path);
  if ((!al_truthy(any_method)) && (plen >= int64_t{4}) && (plen <= int64_t{8})) {
    return legacy_single_exact_4_8(
      method,
      plen,
      al_bytes_u32_at(path, int64_t{0}),
      al_fx_sub(plen, int64_t{4}),
      al_bytes_u32_at(path, al_fx_sub(plen, int64_t{4})),
      handler
    );
  } else {
    return [=](auto req) -> AlVal {
      if (!al_is_map(req)) {
        return acr_http_text(int64_t{404}, "Not Found");
      } else {
        const auto m = al_get(req, al_sym(":method"));
        const auto p = al_get(req, al_sym(":path"));
        if ((al_truthy(any_method) || al_eq(method, m) || al_equal(method, m)) &&
          al_is_str(p) &&
          (al_eq(path, p) || al_equal(path, p))) {
          const auto out = (al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("fn"); }, [&]() { return handler; }))(al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("req"); }, [&]() { return req; }));
          const auto res = al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("res"); }, [&]() { return out; });
          if (!al_is_map(res)) {
            return acr_http_text(int64_t{500}, "Invalid Handler Response");
          } else if (normalized_resp_p(res)) {
            return out;
          } else {
            return normalize_handler_map(res);
          }
        } else {
          return acr_http_text(int64_t{404}, "Not Found");
        }
      }
    };
  }
}

/// Builds an HTTP request handler closure dispatching exact and prefix routes with 404 fallback.
/// Legacy route lists carry untyped handlers, so their effects stay dynamic; acr-http-router-typed takes static tables.
// effects: (!io !actors !dyn)
template <typename R = AlVal>
[[nodiscard]] std::function<HttpHandlerOut(HttpReq)> acr_http_router(std::vector<R> routes) {
  if ((!al_list_empty(routes)) && al_list_empty(al_tail(routes))) {
    const auto r0 = al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("route"); }, [&]() { return al_head(routes); });
    if (al_is_pair(r0) && (!(al_eq(al_head(r0), al_sym("prefix"))))) {
      const auto pat = route_field_str(al_nth(int64_t{1}, r0));
      const auto n = al_len(pat);
      if ((n > int64_t{0}) && (al_at(pat, al_fx_sub(n, int64_t{1})) == int64_t{42})) {
        return acr_http_router_typed(legacy_routes(routes, {}));
      } else {
        return legacy_single_exact_router(
          route_field_str(al_nth(int64_t{0}, r0)),
          pat,
          al_nth(int64_t{2}, r0)
        );
      }
    } else {
      return acr_http_router_typed(legacy_routes(routes, {}));
    }
  } else {
    return acr_http_router_typed(legacy_routes(routes, {}));
  }
}

/// Invokes the handler on every request, including cache hits, and reports whether to read again. The request
/// type q is the handler's own parameter type, so a request the parser just built reaches the handler without a
/// second record check here; the handler checks it as its own declaration demands.
// local
// effects: (!io !actors !e)
template <typename V = AlVal, typename Q = AlVal>
[[nodiscard]] bool serve_tcp_request(int64_t fd, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(Q)>> handler, Q req, bool ka, bool head_p, int64_t wr_tmo) {
  return serve_response(fd, handler(req), ka, head_p, wr_tmo);
}

/// Writes one handler response and reports whether to read again.
/// An informational response ends the connection: it cannot be followed by another final response.
// local
// effects: !io
template <typename V>
[[nodiscard]] bool serve_response(int64_t fd, std::unordered_map<AlSym, V> resp, bool ka, bool head_p, int64_t wr_tmo) {
  if (!al_is_map(resp)) {
    (void)(write_http_response(
      fd,
      acr_http_text(int64_t{500}, "Invalid Handler Response"),
      false,
      wr_tmo,
      false
    ));
    return false;
  } else if (al_has(resp, al_sym(":streamed")) && (!(al_is_null(al_get(resp, al_sym(":streamed")))))) {
    return (ka &&
      al_has(resp, al_sym(":keep-alive")) &&
      (!(al_is_null(al_get(resp, al_sym(":keep-alive"))))));
  } else {
    const auto s0 = al_if(al_has(resp, al_sym(":status")), [&]() { return al_get(resp, al_sym(":status")); }, [&]() { return int64_t{200}; });
    const auto status = al_if((al_truthy(fixnump(s0)) && (s0 >= int64_t{100}) && (s0 <= int64_t{999})), [&]() { return s0; }, [&]() { return int64_t{200}; });
    const auto line = [&]() -> AlVal {
      if (status == int64_t{200}) {
        return "HTTP/1.1 200 OK\r\n";
      } else if (status == int64_t{404}) {
        return "HTTP/1.1 404 Not Found\r\n";
      } else {
        return nullptr;
      }
    }();
    const auto h0 = al_if(al_has(resp, al_sym(":headers")), [&]() { return al_get(resp, al_sym(":headers")); }, [&]() { return nullptr; });
    const auto hdrs = al_if(al_is_map(h0), [&]() { return coerce_resp_hdrs(h0); }, [&]() { return AlMap{}; });
    const auto type_line = al_if(((!al_is_null(line)) && (al_len(hdrs) == int64_t{1})), [&]() { return canonical_content_type_line(al_get(hdrs, "content-type")); }, [&]() { return nullptr; });
    const auto b0 = al_if(al_has(resp, al_sym(":body")), [&]() { return al_get(resp, al_sym(":body")); }, [&]() { return ""; });
    const auto body = al_if(al_is_str(b0), [&]() { return b0; }, [&]() { return ""; });
    if ((!al_is_null(type_line)) && (!al_is_null(line))) {
      const auto conn = (ka ? "connection: keep-alive\r\n\r\n" : "connection: close\r\n\r\n");
      const auto wire = format_simple_response(
        line,
        type_line,
        conn,
        al_if(head_p, [&]() { return ""; }, [&]() { return body; }),
        al_len(body),
        nullptr
      );
      return (write_http_wire(fd, wire, wr_tmo) && ka);
    } else {
      const auto keep = al_and(
        ka,
        [&]() -> AlVal {
          return ((!al_truthy(status_interim_p(status))) && (!al_truthy(hdrs_closes_conn_p(hdrs))));
        }
      );
      return (write_http_response_parts(fd, status, hdrs, body, al_truthy(keep), wr_tmo, head_p) &&
        al_truthy(keep));
    }
  }
}

/// Start each connection with no response to reuse.
// local
[[nodiscard]] WireCache empty_wire_cache() {
  return std::make_tuple(
    int64_t{0},
    "",
    std::nullopt,
    "",
    int64_t{0},
    false,
    std::nullopt,
    std::nullopt
  );
}

/// Inspect a fresh response header map only when it is not the cached single-entry map.
// local
template <typename H = AlVal>
[[nodiscard]] std::optional<std::string> repeat_content_type(H headers0, WireCache cache) {
  const auto headers = al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("headers"); }, [&]() { return headers0; });
  const auto ch = al_at_c<6>(cache);
  if ((!al_is_null(ch)) && al_eq(headers, ch)) {
    return al_at_c<2>(cache);
  } else if (al_is_map(headers) && (al_len(headers) == int64_t{1})) {
    const auto ct = al_get(headers, "content-type");
    if (al_is_str(ct)) {
      return ct;
    } else {
      return std::nullopt;
    }
  } else {
    return std::nullopt;
  }
}

/// Handle a response that missed the cached-response pointer hit in serve-keep-alive, conn-serve-exact, or conn-serve-memo.
// local
// effects: !io
template <typename V = AlVal>
[[nodiscard]] std::optional<WireCache> serve_keep_alive_miss(int64_t fd, std::unordered_map<AlSym, V> resp, bool head_p, int64_t wr_tmo, WireCache cache) {
  if ((!al_is_map(resp)) || (!(al_is_null(al_get(resp, al_sym(":streamed")))))) {
    if (serve_response(fd, resp, true, head_p, wr_tmo)) {
      return cache;
    } else {
      return std::nullopt;
    }
  } else {
    return serve_fresh_keep_alive(fd, resp, head_p, wr_tmo, cache);
  }
}

/// Always run the handler. Reuse response framing when the handler returns the cached response object itself, or
/// when status, body and content-type objects match, and both requests agree on HEAD. Returns the next cache, or
/// nil to stop. Generic in the request type q for the reason given at serve-tcp-request; a missing field reads as
/// nil, so each is looked up once.
// local
// effects: (!io !actors !e)
template <typename V = AlVal, typename Q = AlVal>
[[nodiscard]] std::optional<WireCache> serve_keep_alive(int64_t fd, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(Q)>> handler, Q req, bool head_p, int64_t wr_tmo, WireCache cache) {
  const auto resp = handler(req);
  if (al_eq(resp, al_at_c<7>(cache)) && (!al_is_null(resp)) && al_eq(head_p, al_at_c<5>(cache))) {
    [[maybe_unused]] const auto _x_xar_t18_tmp697 = _x_acr_rt_tcp_write(fd, al_at_c<3>(cache), wr_tmo);
    if (al_is_null(_x_xar_t18_tmp697)) {
      return std::nullopt;
    } else {
      const auto nw = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
      if (nw == al_at_c<4>(cache)) {
        return cache;
      } else {
        return std::nullopt;
      }
    }
  } else {
    return serve_keep_alive_miss(fd, resp, head_p, wr_tmo, cache);
  }
}

/// serve-keep-alive for a buffered response map that is not the cached response object.
// local
// effects: !io
template <typename V>
[[nodiscard]] std::optional<WireCache> serve_fresh_keep_alive(int64_t fd, std::unordered_map<AlSym, V> resp, bool head_p, int64_t wr_tmo, WireCache cache) {
  const auto s0 = al_get(resp, al_sym(":status"));
  const auto status = al_if((al_truthy(fixnump(s0)) && (s0 >= int64_t{100}) && (s0 <= int64_t{999})), [&]() { return s0; }, [&]() { return int64_t{200}; });
  const auto hdrs0 = al_get(resp, al_sym(":headers"));
  const auto b0 = al_get(resp, al_sym(":body"));
  const auto body0 = al_if(al_is_str(b0), [&]() { return b0; }, [&]() { return ""; });
  const auto ct = repeat_content_type(hdrs0, cache);
  if ((!al_is_null(ct)) &&
    (status == al_at_c<0>(cache)) &&
    al_eq(body0, al_at_c<1>(cache)) &&
    al_eq(ct, al_at_c<2>(cache)) &&
    al_eq(head_p, al_at_c<5>(cache))) {
    [[maybe_unused]] const auto _x_xar_t18_tmp697 = _x_acr_rt_tcp_write(fd, al_at_c<3>(cache), wr_tmo);
    if (al_is_null(_x_xar_t18_tmp697)) {
      return std::nullopt;
    } else {
      const auto nw = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
      if (nw == al_at_c<4>(cache)) {
        return cache;
      } else {
        return std::nullopt;
      }
    }
  } else {
    const auto line = [&]() -> AlVal {
      if (status == int64_t{200}) {
        return "HTTP/1.1 200 OK\r\n";
      } else if (status == int64_t{404}) {
        return "HTTP/1.1 404 Not Found\r\n";
      } else {
        return nullptr;
      }
    }();
    const auto type_line = al_if(((!al_is_null(line)) && (!al_is_null(ct))), [&]() { return canonical_content_type_line(ct); }, [&]() { return nullptr; });
    if ((!al_is_null(line)) && (!al_is_null(type_line)) && al_is_str(ct)) {
      const auto wire = format_simple_response(
        line,
        type_line,
        "connection: keep-alive\r\n\r\n",
        al_if(head_p, [&]() { return ""; }, [&]() { return body0; }),
        al_len(body0),
        nullptr
      );
      if (write_http_wire(fd, wire, wr_tmo)) {
        return std::vector<AlVal>{
          ((status == int64_t{200}) ? int64_t{200} : int64_t{404}),
          body0,
          ct,
          wire,
          al_len(wire),
          head_p,
          al_if(al_is_map(hdrs0), [&]() { return coerce_resp_hdrs(hdrs0); }, [&]() { return nullptr; }),
          al_if(normalized_resp_p(resp), [&]() { return as_http_resp(al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("resp"); }, [&]() { return resp; })); }, [&]() { return nullptr; }),
        };
      } else {
        return std::nullopt;
      }
    } else if (serve_response(fd, resp, true, head_p, wr_tmo)) {
      return cache;
    } else {
      return std::nullopt;
    }
  }
}

/// Inline 7-byte SWAR visible non-space ASCII test [33..126]: proves both RFC 9112 non-CTL and zero OWS in one check.
// local
[[nodiscard]] bool vis_nosp_word7_p(int64_t w) {
  const auto high = int64_t{36170086419038336LL};
  return (((w & high) == int64_t{0}) &&
    ((al_fx_sub((w | high), int64_t{9325100404908321LL}) & high) == high) &&
    ((al_fx_add(w, int64_t{282578800148737LL}) & high) == int64_t{0}));
}

/// Inline 7-byte SWAR visible ASCII test [32..126] (private to acr_http for closed-world inlining in memo-extract-slow).
// local
[[nodiscard]] bool vis_word7_p(int64_t w) {
  const auto high = int64_t{36170086419038336LL};
  return (((w & high) == int64_t{0}) &&
    ((al_fx_sub((w | high), int64_t{9042521604759584LL}) & high) == high) &&
    ((al_fx_add(w, int64_t{282578800148737LL}) & high) == int64_t{0}));
}

/// Serve the first single-header-delta request after try-delta-step succeeds, then enter the unpacked memo loop.
// local
// effects: (!io !actors !e)
template <typename V = AlVal, typename U = AlVal, typename R = AlVal>
[[nodiscard]] AlSym conn_serve_delta_enter(int64_t fd, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler, Httpcfg cfg, int64_t rem_reqs, std::string nwire, std::unordered_map<AlSym, U> nreq, Httpheaders nhdrs, Deltamemo memo, bool head_p, int64_t want, int64_t rd_tmo, int64_t wr_tmo, WireCache cache, std::string cwire, int64_t cwlen, R cresp) {
  const auto resp = handler(al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("req"); }, [&]() { return nreq; }));
  const auto wlen = al_len(nwire);
  const auto suflen = al_at_c<3>(memo);
  const auto wel = al_fx_sub(wlen, suflen);
  const auto wtail7 = al_if((wel >= int64_t{7}), [&]() { return bytes_u56_at(nwire, al_fx_sub(wel, int64_t{7})); }, [&]() { return int64_t{-1}; });
  if ((!al_is_null(cresp)) && al_eq(resp, cresp)) {
    [[maybe_unused]] const auto _x_xar_t18_tmp697 = _x_acr_rt_tcp_write(fd, cwire, wr_tmo);
    if (al_is_null(_x_xar_t18_tmp697)) {
      return al_sym("done");
    } else {
      const auto nw = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
      if (nw == cwlen) {
        return conn_serve_memo(
          fd,
          handler,
          cfg,
          al_fx_sub(rem_reqs, int64_t{1}),
          nwire,
          wlen,
          wtail7,
          nreq,
          nhdrs,
          al_at_c<0>(memo),
          al_at_c<1>(memo),
          al_at_c<2>(memo),
          suflen,
          al_at_c<4>(memo),
          head_p,
          want,
          rd_tmo,
          wr_tmo,
          cache,
          cwire,
          cwlen,
          cresp
        );
      } else {
        return al_sym("done");
      }
    }
  } else {
    [[maybe_unused]] const auto _x_xar_t18_tmp697 = serve_keep_alive_miss(fd, resp, head_p, wr_tmo, cache);
    if (al_is_null(_x_xar_t18_tmp697)) {
      return al_sym("done");
    } else {
      const auto nc = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
      return conn_serve_memo(
        fd,
        handler,
        cfg,
        al_fx_sub(rem_reqs, int64_t{1}),
        nwire,
        wlen,
        wtail7,
        nreq,
        nhdrs,
        al_at_c<0>(memo),
        al_at_c<1>(memo),
        al_at_c<2>(memo),
        suflen,
        al_at_c<4>(memo),
        head_p,
        want,
        rd_tmo,
        wr_tmo,
        nc,
        al_at_c<3>(nc),
        al_at_c<4>(nc),
        al_if(al_eq(head_p, al_at_c<5>(nc)), [&]() { return al_at_c<7>(nc); }, [&]() { return nullptr; })
      );
    }
  }
}

/// Cold fallback for conn-serve-memo when the inline 7-byte SWAR fast path sees OWS, obs-text, long values or CTLs.
// local
[[nodiscard]] std::optional<std::string> memo_extract_slow(std::string chunk, int64_t vlo0, int64_t nel) {
  const auto vl = al_fx_sub(nel, vlo0);
  if (!(al_truthy([&]() -> AlVal {
    if (vl <= int64_t{0}) {
      return true;
    } else if ((vl >= int64_t{8}) && (vl <= int64_t{14})) {
      if (vis_word7_p(bytes_u56_at(chunk, vlo0)) &&
        vis_word7_p(bytes_u56_at(chunk, al_fx_sub(nel, int64_t{7})))) {
        return true;
      } else {
        return http_no_ctl_p(chunk, vlo0, nel);
      }
    } else if ((vl <= int64_t{7}) &&
      (nel >= int64_t{7}) &&
      vis_word7_p(bytes_u56_at(chunk, al_fx_sub(nel, int64_t{7})))) {
      return true;
    } else {
      return http_no_ctl_p(chunk, vlo0, nel);
    }
  }()))) {
    return std::nullopt;
  } else {
    const auto v1 = al_fx_add(vlo0, int64_t{1});
    const auto vlo = [&]() -> AlVal {
      if ((vlo0 < nel) && (al_at(chunk, vlo0) <= int64_t{32})) {
        if ((al_at(chunk, vlo0) == int64_t{32}) && (v1 < nel) && (al_at(chunk, v1) > int64_t{32})) {
          return v1;
        } else {
          return http_trim_left(chunk, vlo0, nel);
        }
      } else {
        return vlo0;
      }
    }();
    const auto vhi = al_if(((nel > vlo) && (al_at(chunk, al_fx_sub(nel, int64_t{1})) <= int64_t{32})), [&]() { return http_trim_right(chunk, vlo, nel); }, [&]() { return nel; });
    if (vlo < vhi) {
      return al_sub(chunk, vlo, vhi);
    } else {
      return "";
    }
  }
}

/// Unpacked direct keep-alive loop for single-header-delta GET/HEAD requests; runs handlers outside any arena so
/// large FBIP vectors keep in-place updates and fresh dynamic responses never trigger old-gen arena evacuation.
// local
// effects: (!io !actors !e)
template <typename V, typename U, typename R>
[[nodiscard]] AlSym conn_serve_memo(int64_t fd, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler, Httpcfg cfg, int64_t rem_reqs, std::string wire, int64_t wlen, int64_t wtail7, std::unordered_map<AlSym, U> req, Httpheaders hdrs, std::string pre, std::string suf, int64_t vlo0, int64_t suflen, std::string key, bool head_p, int64_t want, int64_t rd_tmo, int64_t wr_tmo, WireCache cache, std::string cwire, int64_t cwlen, R cresp) {
  const auto chunk = _x_acr_rt_tcp_read(fd, want, rd_tmo);
  if (!al_is_str(chunk)) {
    return al_sym("timeout");
  } else {
    const auto cn = al_len(chunk);
    const auto nel = al_fx_sub(cn, suflen);
    if (cn == int64_t{0}) {
      return al_sym("eof");
    } else if (rem_reqs <= int64_t{1}) {
      return conn_serve_loop(
        fd,
        (*chunk),
        int64_t{0},
        handler,
        cfg,
        rem_reqs,
        cache,
        make_prev_req(
          al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("req"); }, [&]() { return req; }),
          wire
        )
      );
    } else if ((cn > int64_t{256}) ||
      (nel < vlo0) ||
      (!(al_string_eq_at(chunk, nel, suf))) ||
      (!(al_string_eq_at(chunk, int64_t{0}, pre)))) {
      const auto [st, nreq, nhdrs, nmemo] = try_delta_step(chunk, wire, req, hdrs, key);
      if ((st == int64_t{2}) && (!al_is_null(nmemo))) {
        return conn_serve_delta_enter(
          fd,
          handler,
          cfg,
          rem_reqs,
          (*chunk),
          nreq,
          nhdrs,
          nmemo,
          head_p,
          want,
          rd_tmo,
          wr_tmo,
          cache,
          cwire,
          cwlen,
          cresp
        );
      } else {
        return conn_serve_loop(
          fd,
          (*chunk),
          int64_t{0},
          handler,
          cfg,
          rem_reqs,
          cache,
          make_prev_req(
            al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("req"); }, [&]() { return req; }),
            wire
          )
        );
      }
    } else {
      const auto has_t7 = (nel >= int64_t{7});
      const auto tail7 = al_if(al_truthy(has_t7), [&]() { return bytes_u56_at(chunk, al_fx_sub(nel, int64_t{7})); }, [&]() { return int64_t{-1}; });
      const auto same_val = al_and(
        (cn == wlen),
        [&]() -> AlVal {
          return al_or(
            (vlo0 == nel),
            [&]() -> AlVal {
              return al_and(
                ((al_truthy(has_t7) && (wtail7 >= int64_t{0})) ? (tail7 == wtail7) : (al_at(chunk, al_fx_sub(nel, int64_t{1})) == al_at(wire, al_fx_sub(nel, int64_t{1})))),
                [&]() -> AlVal {
                  return (http_common_prefix_len(chunk, wire, vlo0, nel) == nel);
                }
              );
            }
          );
        }
      );
      if (al_truthy(same_val)) {
        const auto resp = handler(al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("req"); }, [&]() { return req; }));
        if ((!al_is_null(cresp)) && al_eq(resp, cresp)) {
          [[maybe_unused]] const auto _x_xar_t18_tmp697 = _x_acr_rt_tcp_write(fd, cwire, wr_tmo);
          if (al_is_null(_x_xar_t18_tmp697)) {
            return al_sym("done");
          } else {
            const auto nw = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
            if (nw == cwlen) {
              return conn_serve_memo(
                fd,
                handler,
                cfg,
                al_fx_sub(rem_reqs, int64_t{1}),
                wire,
                wlen,
                wtail7,
                req,
                hdrs,
                pre,
                suf,
                vlo0,
                suflen,
                key,
                head_p,
                want,
                rd_tmo,
                wr_tmo,
                cache,
                cwire,
                cwlen,
                cresp
              );
            } else {
              return al_sym("done");
            }
          }
        } else {
          [[maybe_unused]] const auto _x_xar_t18_tmp697 = serve_keep_alive_miss(fd, resp, head_p, wr_tmo, cache);
          if (al_is_null(_x_xar_t18_tmp697)) {
            return al_sym("done");
          } else {
            const auto nc = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
            return conn_serve_memo(
              fd,
              handler,
              cfg,
              al_fx_sub(rem_reqs, int64_t{1}),
              wire,
              wlen,
              wtail7,
              req,
              hdrs,
              pre,
              suf,
              vlo0,
              suflen,
              key,
              head_p,
              want,
              rd_tmo,
              wr_tmo,
              nc,
              al_at_c<3>(nc),
              al_at_c<4>(nc),
              al_if(al_eq(head_p, al_at_c<5>(nc)), [&]() { return al_at_c<7>(nc); }, [&]() { return nullptr; })
            );
          }
        }
      } else {
        const auto vl = al_fx_sub(nel, vlo0);
        const auto val = [&]() -> AlVal {
          if ((vl >= int64_t{8}) &&
            (vl <= int64_t{14}) &&
            al_truthy(has_t7) &&
            vis_nosp_word7_p(bytes_u56_at(chunk, vlo0)) &&
            vis_nosp_word7_p(tail7)) {
            return al_sub(chunk, vlo0, nel);
          } else if ((vl > int64_t{0}) && (vl <= int64_t{7}) && al_truthy(has_t7) && vis_nosp_word7_p(tail7)) {
            return al_sub(chunk, vlo0, nel);
          } else {
            return memo_extract_slow((*chunk), vlo0, nel);
          }
        }();
        if (al_is_null(val)) {
          const auto [st, nreq, nhdrs, nmemo] = try_delta_step(chunk, wire, req, hdrs, key);
          if ((st == int64_t{2}) && (!al_is_null(nmemo))) {
            return conn_serve_delta_enter(
              fd,
              handler,
              cfg,
              rem_reqs,
              (*chunk),
              nreq,
              nhdrs,
              nmemo,
              head_p,
              want,
              rd_tmo,
              wr_tmo,
              cache,
              cwire,
              cwlen,
              cresp
            );
          } else {
            return conn_serve_loop(
              fd,
              (*chunk),
              int64_t{0},
              handler,
              cfg,
              rem_reqs,
              cache,
              make_prev_req(
                al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("req"); }, [&]() { return req; }),
                wire
              )
            );
          }
        } else {
          const auto nhdrs = al_put(hdrs, key, val);
          const auto nreq = al_put(req, al_sym(":headers"), al_if((int64_t{0} == int64_t{1}), [&]() { return al_get(req, al_sym(":headers")); }, [&]() { return nhdrs; }));
          const auto resp = handler(al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("req"); }, [&]() { return nreq; }));
          if ((!al_is_null(cresp)) && al_eq(resp, cresp)) {
            [[maybe_unused]] const auto _x_xar_t18_tmp697 = _x_acr_rt_tcp_write(fd, cwire, wr_tmo);
            if (al_is_null(_x_xar_t18_tmp697)) {
              return al_sym("done");
            } else {
              const auto nw = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
              if (nw == cwlen) {
                return conn_serve_memo(
                  fd,
                  handler,
                  cfg,
                  al_fx_sub(rem_reqs, int64_t{1}),
                  wire,
                  wlen,
                  wtail7,
                  req,
                  hdrs,
                  pre,
                  suf,
                  vlo0,
                  suflen,
                  key,
                  head_p,
                  want,
                  rd_tmo,
                  wr_tmo,
                  cache,
                  cwire,
                  cwlen,
                  cresp
                );
              } else {
                return al_sym("done");
              }
            }
          } else {
            [[maybe_unused]] const auto _x_xar_t18_tmp697 = serve_keep_alive_miss(fd, resp, head_p, wr_tmo, cache);
            if (al_is_null(_x_xar_t18_tmp697)) {
              return al_sym("done");
            } else {
              const auto nc = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
              return conn_serve_memo(
                fd,
                handler,
                cfg,
                al_fx_sub(rem_reqs, int64_t{1}),
                wire,
                wlen,
                wtail7,
                req,
                hdrs,
                pre,
                suf,
                vlo0,
                suflen,
                key,
                head_p,
                want,
                rd_tmo,
                wr_tmo,
                nc,
                al_at_c<3>(nc),
                al_at_c<4>(nc),
                al_if(al_eq(head_p, al_at_c<5>(nc)), [&]() { return al_at_c<7>(nc); }, [&]() { return nullptr; })
              );
            }
          }
        }
      }
    }
  }
}

/// Direct keep-alive loop for byte-identical GET/HEAD requests; promotes to conn-serve-memo on a single non-framing
/// header delta, or falls back to conn-serve-loop on any other frame without opening an arena around user handlers.
// local
// effects: (!io !actors !e)
template <typename V = AlVal, typename U = AlVal, typename R = AlVal>
[[nodiscard]] AlSym conn_serve_exact(int64_t fd, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler, Httpcfg cfg, int64_t rem_reqs, std::string wire, int64_t wlen, std::unordered_map<AlSym, U> req, Httpheaders hdrs, bool head_p, int64_t want, int64_t rd_tmo, int64_t wr_tmo, WireCache cache, std::string cwire, int64_t cwlen, R cresp) {
  const auto chunk = _x_acr_rt_tcp_read(fd, want, rd_tmo);
  if (!al_is_str(chunk)) {
    return al_sym("timeout");
  } else {
    const auto cn = al_len(chunk);
    if (cn == int64_t{0}) {
      return al_sym("eof");
    } else if (rem_reqs <= int64_t{1}) {
      return conn_serve_loop(
        fd,
        (*chunk),
        int64_t{0},
        handler,
        cfg,
        rem_reqs,
        cache,
        make_prev_req(
          al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("req"); }, [&]() { return req; }),
          wire
        )
      );
    } else if ((!(cn == wlen)) || (!(al_string_eq_at(chunk, int64_t{0}, wire)))) {
      const auto [st, nreq, nhdrs, nmemo] = try_delta_step(chunk, wire, req, hdrs, "");
      if ((st == int64_t{2}) && (!al_is_null(nmemo))) {
        return conn_serve_delta_enter(
          fd,
          handler,
          cfg,
          rem_reqs,
          (*chunk),
          nreq,
          nhdrs,
          nmemo,
          head_p,
          want,
          rd_tmo,
          wr_tmo,
          cache,
          cwire,
          cwlen,
          cresp
        );
      } else {
        return conn_serve_loop(
          fd,
          (*chunk),
          int64_t{0},
          handler,
          cfg,
          rem_reqs,
          cache,
          make_prev_req(
            al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("req"); }, [&]() { return req; }),
            wire
          )
        );
      }
    } else {
      const auto resp = handler(al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("req"); }, [&]() { return req; }));
      if ((!al_is_null(cresp)) && al_eq(resp, cresp)) {
        [[maybe_unused]] const auto _x_xar_t18_tmp697 = _x_acr_rt_tcp_write(fd, cwire, wr_tmo);
        if (al_is_null(_x_xar_t18_tmp697)) {
          return al_sym("done");
        } else {
          const auto nw = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
          if (nw == cwlen) {
            return conn_serve_exact(
              fd,
              handler,
              cfg,
              al_fx_sub(rem_reqs, int64_t{1}),
              wire,
              wlen,
              req,
              hdrs,
              head_p,
              want,
              rd_tmo,
              wr_tmo,
              cache,
              cwire,
              cwlen,
              cresp
            );
          } else {
            return al_sym("done");
          }
        }
      } else {
        [[maybe_unused]] const auto _x_xar_t18_tmp697 = serve_keep_alive_miss(fd, resp, head_p, wr_tmo, cache);
        if (al_is_null(_x_xar_t18_tmp697)) {
          return al_sym("done");
        } else {
          const auto nc = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
          return conn_serve_exact(
            fd,
            handler,
            cfg,
            al_fx_sub(rem_reqs, int64_t{1}),
            wire,
            wlen,
            req,
            hdrs,
            head_p,
            want,
            rd_tmo,
            wr_tmo,
            nc,
            al_at_c<3>(nc),
            al_at_c<4>(nc),
            al_if(al_eq(head_p, al_at_c<5>(nc)), [&]() { return al_at_c<7>(nc); }, [&]() { return nullptr; })
          );
        }
      }
    }
  }
}

/// Serves sequential requests, retaining an unread pipeline suffix via its cursor. prev is the previous parse
/// on the connection, the template of the next request record (no-prev-req before the first).
// local
// effects: (!io !actors !e)
template <typename V>
[[nodiscard]] AlSym conn_serve_loop(int64_t fd, std::string buf, int64_t start, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler, Httpcfg cfg, int64_t rem_reqs, WireCache cache, Tcpreq prev) {
  if (rem_reqs <= int64_t{0}) {
    return al_sym("max-requests");
  } else {
    [[maybe_unused]] const auto _x_xar_t18_tmp697 = cfg;
    if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697)) &&
      ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":read-timeout-ms"))) &&
      ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":write-timeout-ms"))) &&
      ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":max-header-bytes"))) &&
      ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":max-body-bytes")))) {
      const auto rd_tmo = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":read-timeout-ms")));
      const auto wr_tmo = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":write-timeout-ms")));
      const auto max_hdr = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":max-header-bytes")));
      const auto max_body = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":max-body-bytes")));
      const auto rr = read_http_request_from(fd, buf, start, rd_tmo, max_hdr, max_body, wr_tmo, prev);
      const auto req0 = al_at_c<2>(rr);
      if ((!(al_eq(al_at_c<0>(rr), al_sym("ok")))) || al_is_null(req0)) {
        const auto tag = al_at_c<0>(rr);
        if (al_eq(tag, al_sym("too-large"))) {
          (void)(write_http_response(
            fd,
            acr_http_text(int64_t{431}, "Request Header Fields Too Large"),
            false,
            wr_tmo,
            false
          ));
        } else if (al_eq(tag, al_sym("body-too-large"))) {
          (void)(write_http_response(
            fd,
            acr_http_text(int64_t{413}, "Content Too Large"),
            false,
            wr_tmo,
            false
          ));
        } else if (al_eq(tag, al_sym("bad-request"))) {
          (void)(write_http_response(
            fd,
            acr_http_text(int64_t{400}, "Bad Request"),
            false,
            wr_tmo,
            false
          ));
        } else {
          (void)(nullptr);
        }
        return tag;
      } else {
        [[maybe_unused]] const auto _x_xar_t18_tmp697_2 = req0;
        if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697_2)) &&
          ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697_2, al_sym(":keep-alive"))) &&
          ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697_2, al_sym(":method"))) &&
          ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697_2, al_sym(":headers")))) {
          const auto req_ka = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697_2, al_sym(":keep-alive")));
          const auto method = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697_2, al_sym(":method")));
          const auto hdrs = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697_2, al_sym(":headers")));
          const auto next_buf = al_at_c<3>(rr);
          const auto next_start = al_at_c<4>(rr);
          const auto ka = al_and(req_ka, [&]() -> AlVal { return (rem_reqs > int64_t{1}); });
          const auto req = al_if(al_eq(req_ka, ka), [&]() { return req0; }, [&]() { return al_put(req0, al_sym(":keep-alive"), ka); });
          const auto head_p = al_equal(method, "HEAD");
          if (!al_truthy(ka)) {
            (void)(serve_tcp_request(fd, handler, req, false, al_truthy(head_p), wr_tmo));
            return al_sym("done");
          } else {
            [[maybe_unused]] const auto _x_xar_t18_tmp697_3 = serve_keep_alive(fd, handler, req, al_truthy(head_p), wr_tmo, cache);
            if (al_is_null(_x_xar_t18_tmp697_3)) {
              return al_sym("done");
            } else {
              const auto next = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697_3);
              if (al_truthy(al_at_c<5>(rr))) {
                const auto lim = al_fx_add(max_hdr, int64_t{4});
                return conn_serve_exact(
                  fd,
                  handler,
                  cfg,
                  al_fx_sub(rem_reqs, int64_t{1}),
                  next_buf,
                  al_len(next_buf),
                  req,
                  hdrs,
                  al_truthy(head_p),
                  al_if((lim < int64_t{4096}), [&]() { return lim; }, [&]() { return int64_t{4096}; }),
                  rd_tmo,
                  wr_tmo,
                  next,
                  al_at_c<3>(next),
                  al_at_c<4>(next),
                  al_if(al_eq(head_p, al_at_c<5>(next)), [&]() { return al_at_c<7>(next); }, [&]() { return nullptr; })
                );
              } else {
                return conn_serve_loop(
                  fd,
                  next_buf,
                  next_start,
                  handler,
                  cfg,
                  al_fx_sub(rem_reqs, int64_t{1}),
                  next,
                  rr
                );
              }
            }
          }
        } else {
          throw std::runtime_error(al_str("Match failure"));
        }
      }
    } else {
      throw std::runtime_error(al_str("Match failure"));
    }
  }
}

/// RFC 9112 9.6: closing a socket that still holds unread input makes the kernel reset the connection, which drops
/// response bytes still queued for the client. Wait up to first-ms for input (0 only takes what is pending); once
/// some arrives, discard input until the client closes or goes quiet for 100 ms (1 s at most) so the caller's close
/// is graceful. Returns nil only when that budget ran out.
// local
// effects: !io
[[nodiscard]] bool linger_drain(int64_t fd, int64_t first_ms) {
  const auto first = net::acr_tcp_read_opt(fd, int64_t{65536}, first_ms);
  if (al_is_null(first) || (al_len(first) == int64_t{0})) {
    return true;
  } else {
    return linger_drain_loop(fd, al_fx_add(al_sys_time_ns(), int64_t{1000000000}));
  }
}

/// Discard input in 64 KiB reads until EOF, an error, a 100 ms lull or deadline-ns.
// local
// effects: !io
[[nodiscard]] bool linger_drain_loop(int64_t fd, int64_t deadline_ns) {
  const auto left_ms = al_fx_div(al_fx_sub(deadline_ns, al_sys_time_ns()), int64_t{1000000});
  if (left_ms <= int64_t{0}) {
    return false;
  } else {
    const auto chunk = net::acr_tcp_read_opt(
      fd,
      int64_t{65536},
      al_if((left_ms < int64_t{100}), [&]() { return left_ms; }, [&]() { return int64_t{100}; })
    );
    if (al_is_null(chunk) || (al_len(chunk) == int64_t{0})) {
      return true;
    } else {
      return linger_drain_loop(fd, deadline_ns);
    }
  }
}

/// Per-connection green actor: serves requests, closes fd cleanly (lingering briefly on early error rejections
/// per RFC 9112 9.6 so in-flight client writes do not provoke a TCP RST that drops the 400/413/431 response),
/// and notifies reaper before exiting.
// local
// effects: (!io !actors !e)
template <typename V = AlVal>
[[nodiscard]] AlSym conn_actor(int64_t fd, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler, Httpcfg cfg, AlPid<HttpReaperMsg> reaper) {
  {
    const auto tag = conn_serve_loop(
      fd,
      "",
      int64_t{0},
      handler,
      cfg,
      al_narrow<int64_t>(al_get(cfg, al_sym(":max-keep-alive-requests"))),
      empty_wire_cache(),
      no_prev_req()
    );
    if (al_eq(tag, al_sym("eof")) || al_eq(tag, al_sym("eof-partial"))) {
      (void)(nullptr);
    } else if (al_eq(tag, al_sym("too-large")) ||
      al_eq(tag, al_sym("body-too-large")) ||
      al_eq(tag, al_sym("bad-request"))) {
      (void)(linger_drain(fd, int64_t{20}));
    } else {
      (void)(linger_drain(fd, int64_t{0}));
    }
  }
  (void)(net::acr_tcp_close(fd));
  (void)(al_send(reaper, al_cons(al_sym("closed"), al_cons(al_self(), nullptr))));
  return al_sym("ok");
}

/// Close every active connection socket (when fd >= 0) and forcefully kill its actor during server shutdown.
// local
// effects: (!io !actors)
template <typename M = AlVal>
[[nodiscard]] bool reaper_kill_all(std::unordered_map<AlPid<M>, int64_t> active, std::vector<AlPid<M>> pids) {
  if (al_list_empty(pids)) {
    return true;
  } else {
    const auto cpid = al_head(pids);
    const auto cfd = al_get(active, cpid);
    if (cfd >= int64_t{0}) {
      (void)(net::acr_tcp_close(cfd));
    }
    (void)(sup::exit_actor(cpid, al_sym("kill")));
    return reaper_kill_all(active, al_tail(pids));
  }
}

/// Wait for 'down from every killed plain-HTTP connection actor (or deadline), closing any late accepted sockets.
// local
// effects: (!io !actors)
[[nodiscard]] bool reaper_await_downs(std::unordered_map<AlPid<HttpConnMsg>, int64_t> active, int64_t deadline_ns) {
  if (al_len(active) == int64_t{0}) {
    return true;
  } else {
    const auto rem_ms = al_div((deadline_ns - al_sys_time_ns()), int64_t{1000000});
    if (rem_ms <= int64_t{0}) {
      return false;
    } else {
      [[maybe_unused]] const auto _x_xar_t18_tmp697 = recv_timeout(rem_ms);
      if (al_is_null(_x_xar_t18_tmp697)) {
        return false;
      } else {
        const auto got = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
        const auto msg = al_tail(got);
        if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("down"))) {
          const auto cpid = al_nth(int64_t{1}, msg);
          return reaper_await_downs(
            al_if((al_is_pid(cpid) && al_has(active, cpid)), [&]() { return al_del(active, cpid); }, [&]() { return active; }),
            deadline_ns
          );
        } else if (al_is_int(msg) && (!al_is_f64(msg))) {
          (void)(net::acr_tcp_close(msg));
          return reaper_await_downs(active, deadline_ns);
        } else if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("accept"))) {
          (void)(net::acr_tcp_close(al_nth(int64_t{1}, msg)));
          return reaper_await_downs(active, deadline_ns);
        } else {
          return reaper_await_downs(active, deadline_ns);
        }
      }
    }
  }
}

/// Ends a reaper drain: in their original order, every request set aside while draining is re-queued, except
/// that a concurrent stop's own drain request is answered at once (this drain has just covered it).
// local
// effects: !actors
template <typename H = AlVal>
[[nodiscard]] bool reaper_drain_finish(std::vector<H> held) {
  if (al_list_empty(held)) {
    return true;
  } else {
    const auto msg = al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("held"); }, [&]() { return al_head(held); });
    if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("drain"))) {
      (void)(al_send(al_nth(int64_t{2}, msg), al_list(al_sym("reaper-drained"), al_self())));
    } else {
      (void)(al_send(al_self(), msg));
    }
    return reaper_drain_finish(al_tail(held));
  }
}

/// Stop-time drain of a plain or HTTPS reaper (acr-http-stop): until pending distinct acceptors have reported
/// 'drained (each after handing over its last accepted fd; acked lists them, so a repeated report never counts
/// twice) or deadline-ns passes, every accepted socket still arriving is closed instead of served, and connection
/// exits are tracked as usual. Other requests are set aside for reaper-drain-finish.
/// Returns the updated active map.
// local
// effects: (!io !actors)
template <typename M = AlVal, typename A = AlVal, typename H = AlVal>
[[nodiscard]] std::unordered_map<AlPid<M>, int64_t> reaper_drain(std::unordered_map<AlPid<M>, int64_t> active, int64_t pending, std::vector<A> acked, int64_t deadline_ns, std::vector<H> held) {
  const auto rem_ms = al_div((deadline_ns - al_sys_time_ns()), int64_t{1000000});
  if ((pending <= int64_t{0}) || (rem_ms <= int64_t{0})) {
    (void)(reaper_drain_finish(al_reverse(held)));
    return active;
  } else {
    const auto got = recv_timeout(rem_ms);
    if (al_is_null(got)) {
      (void)(reaper_drain_finish(al_reverse(held)));
      return active;
    } else {
      const auto msg = al_tail(got);
      if (al_is_int(msg) && (!al_is_f64(msg))) {
        (void)(net::acr_tcp_close(msg));
        return reaper_drain(active, pending, acked, deadline_ns, held);
      } else if (al_is_pair(msg) &&
        (al_eq(al_head(msg), al_sym("accept")) || al_eq(al_head(msg), al_sym("accept-fd")))) {
        (void)(net::acr_tcp_close(al_nth(int64_t{1}, msg)));
        return reaper_drain(active, pending, acked, deadline_ns, held);
      } else if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("drained"))) {
        const auto from = al_nth(int64_t{1}, msg);
        if (al_truthy(al_member(from, acked))) {
          return reaper_drain(active, pending, acked, deadline_ns, held);
        } else {
          return reaper_drain(
            active,
            al_fx_sub(pending, int64_t{1}),
            al_cons(from, acked),
            deadline_ns,
            held
          );
        }
      } else if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("closed"))) {
        const auto cpid = al_nth(int64_t{1}, msg);
        return reaper_drain(
          al_if(al_has(active, cpid), [&]() { return al_del(active, cpid); }, [&]() { return active; }),
          pending,
          acked,
          deadline_ns,
          held
        );
      } else if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("down"))) {
        const auto cpid = al_nth(int64_t{1}, msg);
        if (al_has(active, cpid)) {
          const auto cfd = al_get(active, cpid);
          if ((!(al_eq(al_nth(int64_t{2}, msg), al_sym("normal")))) && (cfd >= int64_t{0})) {
            (void)(net::acr_tcp_close(cfd));
          }
          return reaper_drain(al_del(active, cpid), pending, acked, deadline_ns, held);
        } else {
          return reaper_drain(active, pending, acked, deadline_ns, held);
        }
      } else {
        return reaper_drain(active, pending, acked, deadline_ns, al_cons(msg, held));
      }
    }
  }
}

/// Waits for the acceptor drain only once per reaper.
// local
// effects: (!io !actors)
[[nodiscard]] std::unordered_map<AlPid<HttpConnMsg>, int64_t> reaper_start_drain(std::unordered_map<AlPid<HttpConnMsg>, int64_t> active, int64_t n, bool drained) {
  if (drained) {
    return active;
  } else {
    return reaper_drain(active, n, {}, (al_sys_time_ns() + int64_t{3000000000LL}), {});
  }
}

/// Spawns connection actors and closes their sockets if they crash.
// local
// effects: (!io !actors !e)
template <typename V = AlVal>
[[nodiscard]] AlSym conn_reaper_loop(std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler, Httpcfg cfg, AlPid<HttpReaperMsg> reaper_self, std::unordered_map<AlPid<HttpConnMsg>, int64_t> active, bool drained) {
  const auto msg = al_recv();
  if ((al_is_int(msg) && (!al_is_f64(msg))) ||
    (al_is_pair(msg) && al_eq(al_head(msg), al_sym("accept")))) {
    const auto cfd = al_if(al_is_pair(msg), [&]() { return al_nth(int64_t{1}, msg); }, [&]() { return msg; });
    if (drained) {
      (void)(net::acr_tcp_close(cfd));
      return conn_reaper_loop(handler, cfg, reaper_self, active, true);
    } else {
      const auto cpid = al_spawn([=]() -> AlVal {
        return conn_actor(cfd, handler, cfg, reaper_self);
      }, nullptr);
      (void)(al_monitor(cpid));
      return conn_reaper_loop(handler, cfg, reaper_self, al_put(active, cpid, cfd), false);
    }
  } else if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("closed"))) {
    const auto cpid = al_nth(int64_t{1}, msg);
    const auto next_active = al_if(al_has(active, cpid), [&]() { return al_del(active, cpid); }, [&]() { return active; });
    return conn_reaper_loop(handler, cfg, reaper_self, next_active, drained);
  } else if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("down"))) {
    const auto cpid = al_nth(int64_t{1}, msg);
    const auto reason = al_nth(int64_t{2}, msg);
    if (al_has(active, cpid)) {
      if (!(al_eq(reason, al_sym("normal")))) {
        (void)(net::acr_tcp_close(al_get(active, cpid)));
      }
      return conn_reaper_loop(handler, cfg, reaper_self, al_del(active, cpid), drained);
    } else {
      return conn_reaper_loop(handler, cfg, reaper_self, active, drained);
    }
  } else if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("drain"))) {
    const auto next = reaper_start_drain(active, al_nth(int64_t{1}, msg), drained);
    (void)(al_send(al_nth(int64_t{2}, msg), al_list(al_sym("reaper-drained"), reaper_self)));
    return conn_reaper_loop(handler, cfg, reaper_self, next, true);
  } else if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("stop"))) {
    (void)(reaper_kill_all(active, al_map_keys(active)));
    (void)(reaper_await_downs(active, (al_sys_time_ns() + int64_t{2000000000})));
    (void)(al_send(al_nth(int64_t{1}, msg), al_list(al_sym("reaper-stopped"), reaper_self)));
    return al_sym("stopped");
  } else {
    return conn_reaper_loop(handler, cfg, reaper_self, active, drained);
  }
}

/// True once listener handle lfd has been closed (acr-http-stop closes every listener before its acceptors drain).
/// A zero-byte read only borrows the handle, never touching the socket: "" while it is open, nil once closed.
// local
// effects: !io
[[nodiscard]] bool listener_closed_p(int64_t lfd) {
  return al_is_null(net::acr_tcp_read_opt(lfd, int64_t{0}, int64_t{0}));
}

/// A drained acceptor holds no socket and only waits for the supervisor to terminate it.
// local
// effects: !actors
[[nodiscard]] AlSym acceptor_park() {
  [[maybe_unused]] const auto _m = al_recv();
  return acceptor_park();
}

/// Supervised TCP accept loop forwarding each accepted client fd to the connection reaper. It drains on its own
/// once its listener is closed: every fd it accepted has then been handed over, so it reports (drained self) to
/// the reaper behind its last fd and parks, and the supervisor's stop never kills it while it holds a socket.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym accept_loop_actor(int64_t lfd, AlPid<HttpReaperMsg> reaper, int64_t poll_ms) {
  [[maybe_unused]] const auto _x_xar_t18_tmp697 = net::acr_tcp_accept_opt(lfd, poll_ms);
  if (al_is_null(_x_xar_t18_tmp697)) {
    if (listener_closed_p(lfd)) {
      (void)(al_send(reaper, al_cons(al_sym("drained"), al_cons(al_self(), nullptr))));
      return acceptor_park();
    } else {
      return accept_loop_actor(lfd, reaper, poll_ms);
    }
  } else {
    const auto cfd = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
    (void)(al_send(reaper, cfd));
    return accept_loop_actor(lfd, reaper, poll_ms);
  }
}

/// Closes every listener acquired by this server, including partial groups on bind failure.
// local
// effects: !io
[[nodiscard]] bool close_http_listeners(std::vector<int64_t> listeners) {
  if (al_list_empty(listeners)) {
    return true;
  } else {
    (void)(net::acr_tcp_close(al_head(listeners)));
    return close_http_listeners(al_tail(listeners));
  }
}

/// Binds the rest of a reuseport group to the first socket's address and actual port.
// local
// effects: !io
[[nodiscard]] std::vector<int64_t> bind_http_listeners(int64_t port, int64_t remaining, std::vector<int64_t> listeners) {
  if (remaining <= int64_t{0}) {
    return al_reverse(listeners);
  } else {
    [[maybe_unused]] const auto _x_xar_t18_tmp697 = net::acr_tcp_listen_reuseport_opt(port);
    if (al_is_null(_x_xar_t18_tmp697)) {
      (void)(close_http_listeners(listeners));
      return {};
    } else {
      const auto lp = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
      return bind_http_listeners(
        port,
        al_fx_sub(remaining, int64_t{1}),
        al_cons(al_head(lp), listeners)
      );
    }
  }
}

/// Repeats a shared listener for concurrent accept actors without binding the port again.
// local
[[nodiscard]] std::vector<int64_t> http_shared_listeners(int64_t fd, int64_t n) {
  if (n <= int64_t{0}) {
    return {};
  } else {
    return al_cons(fd, http_shared_listeners(fd, al_fx_sub(n, int64_t{1})));
  }
}

/// Builds supervisor specs for all listeners so shutdown covers the entire group; each listener child gets a
/// distinct id (http-listener-<i>) because the supervisor rejects duplicate child ids.
/// Each spec carries the listener's accept-actor thunk, so the supervisor starts it statically.
// local
// effects: (!io !actors !e)
[[nodiscard]] std::vector<AlVal> http_listener_specs(std::vector<int64_t> listeners, AlPid<HttpReaperMsg> reaper, int64_t poll_ms, int64_t idx) {
  const std::vector<AlVal> result = [&]() -> std::vector<AlVal> {
    if (al_list_empty(listeners)) {
      return {};
    } else {
      return al_cons(sup::acr_child_spec(
        al_sym(al_cat("http-listener-", al_str(idx))),
        [=]() -> AlVal {
          return accept_loop_actor(al_head(listeners), reaper, poll_ms);
        }
      ), http_listener_specs(al_tail(listeners), reaper, poll_ms, al_fx_add(idx, int64_t{1})));
    }
  }();
  al_assert(al_truthy(sup::childspec(sym, sym, _bange)), "ensures");
  return result;
}

/// Build an HttpCfg record from optional startup options.
// local
[[nodiscard]] Httpcfg build_http_cfg(std::optional<HttpStartOpts> opts) {
  [[maybe_unused]] const auto _x_xar_t18_tmp697 = opts;
  if (al_is_null(_x_xar_t18_tmp697)) {
    return AlMap{
      {al_sym(":read-timeout-ms"), int64_t{15000}},
      {al_sym(":write-timeout-ms"), int64_t{15000}},
      {al_sym(":max-header-bytes"), int64_t{65536}},
      {al_sym(":max-body-bytes"), int64_t{16777216}},
      {al_sym(":max-keep-alive-requests"), int64_t{1000}},
    };
  } else if ([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697)) {
    [[maybe_unused]] const auto _x_xar_t18_tmp698 = al_narrow<int64_t>(al_if(([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":read-timeout-ms"))), [&]() { return ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":read-timeout-ms"))); }, [&]() { return int64_t{15000}; }));
    [[maybe_unused]] const auto _x_xar_t18_tmp699 = al_narrow<int64_t>(al_if(([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":write-timeout-ms"))), [&]() { return ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":write-timeout-ms"))); }, [&]() { return int64_t{15000}; }));
    [[maybe_unused]] const auto _x_xar_t18_tmp700 = al_narrow<int64_t>(al_if(([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":max-header-bytes"))), [&]() { return ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":max-header-bytes"))); }, [&]() { return int64_t{65536}; }));
    [[maybe_unused]] const auto _x_xar_t18_tmp701 = al_narrow<int64_t>(al_if(([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":max-body-bytes"))), [&]() { return ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":max-body-bytes"))); }, [&]() { return int64_t{16777216}; }));
    [[maybe_unused]] const auto _x_xar_t18_tmp702 = al_narrow<int64_t>(al_if(([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":max-keep-alive-requests"))), [&]() { return ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":max-keep-alive-requests"))); }, [&]() { return int64_t{1000}; }));
    const auto rd = _x_xar_t18_tmp698;
    const auto wr = _x_xar_t18_tmp699;
    const auto mh = _x_xar_t18_tmp700;
    const auto mb = _x_xar_t18_tmp701;
    const auto mk = _x_xar_t18_tmp702;
    return AlMap{
      {al_sym(":read-timeout-ms"), rd},
      {al_sym(":write-timeout-ms"), wr},
      {al_sym(":max-header-bytes"), mh},
      {al_sym(":max-body-bytes"), mb},
      {al_sym(":max-keep-alive-requests"), mk},
    };
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Acquires all listeners before starting actors, returning nil if any bind fails.
// local
// effects: (!io !actors !e)
template <typename V = AlVal>
[[nodiscard]] std::optional<HttpServerHandle> http_start_impl(int64_t port, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler, std::optional<HttpStartOpts> opts, int64_t n, bool reuseport) {
  [[maybe_unused]] const auto _x_xar_t18_tmp697 = al_if(reuseport, [&]() { return net::acr_tcp_listen_reuseport_opt(port); }, [&]() { return net::acr_tcp_listen_opt(port); });
  if (al_is_null(_x_xar_t18_tmp697)) {
    return std::nullopt;
  } else {
    const auto lp = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
    const auto lfd = al_head(lp);
    const auto bound_port = al_tail(lp);
    const auto listeners = [&]() -> AlVal {
      if (reuseport) {
        return bind_http_listeners(
          al_if((port < int64_t{0}), [&]() { return al_fx_sub(int64_t{0}, bound_port); }, [&]() { return bound_port; }),
          al_fx_sub(n, int64_t{1}),
          std::vector<int64_t>{lfd}
        );
      } else {
        return al_list(lfd);
      }
    }();
    const auto accept_listeners = al_if(reuseport, [&]() { return listeners; }, [&]() { return http_shared_listeners(lfd, n); });
    if (al_list_empty(listeners)) {
      return std::nullopt;
    } else {
      const auto cfg = build_http_cfg(opts);
      const auto poll_ms = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_xar_t18_tmp697_2 = opts;
        if ([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697_2)) {
          [[maybe_unused]] const auto _x_xar_t18_tmp698 = al_narrow<int64_t>(al_if(([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697_2, al_sym(":accept-poll-ms"))), [&]() { return ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697_2, al_sym(":accept-poll-ms"))); }, [&]() { return int64_t{200}; }));
          const auto p = _x_xar_t18_tmp698;
          return p;
        } else {
          return int64_t{200};
        }
      }();
      const AlPid<HttpReaperMsg> reaper = al_spawn([=]() -> AlVal {
        return conn_reaper_loop(handler, cfg, al_self(), {}, false);
      }, nullptr);
      const auto specs = http_listener_specs(accept_listeners, reaper, poll_ms, int64_t{0});
      const auto sup_pid = sup::start_supervisor_typed_opts(
        al_sym("one-for-one"),
        specs,
        int64_t{100},
        int64_t{60}
      );
      const auto handle = AlMap{
        {al_sym(":lfd"), lfd},
        {al_sym(":listeners"), listeners},
        {al_sym(":port"), bound_port},
        {al_sym(":sup"), sup_pid},
        {al_sym(":reaper"), reaper},
        {al_sym(":acceptors"), al_len(accept_listeners)},
      };
      const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
      if (al_is_null(xar_msg)) {
        (void)(acr_http_stop(handle));
        return std::nullopt;
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (al_is_pair(xar_m) &&
          al_eq(al_head(xar_m), al_sym("sup-ready")) &&
          (al_is_pair(al_tail(xar_m)) &&
            (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
          const auto p = al_head(al_tail(xar_m));
          if (al_equal(p, sup_pid)) {
            return handle;
          }
        }
        return std::nullopt;
      }
    }
  }
}

/// Starts an exclusive HTTP server with concurrent acceptors sharing one listener by default.
/// :reuseport t explicitly permits kernel port sharing; :acceptors sets the count (1..16).
// effects: (!io !actors !e)
template <typename V = AlVal>
[[nodiscard]] std::optional<HttpServerHandle> acr_http_start(int64_t port, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler, std::optional<HttpStartOpts> opts) {
  const auto def_n = ((port < int64_t{0}) ? int64_t{1} : int64_t{4});
  [[maybe_unused]] const auto _x_xar_t18_tmp697 = opts;
  if (al_is_null(_x_xar_t18_tmp697)) {
    return http_start_impl(port, handler, opts, def_n, false);
  } else if ([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697)) {
    [[maybe_unused]] const auto _x_xar_t18_tmp698 = al_narrow<int64_t>(al_if(([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":acceptors"))), [&]() { return ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":acceptors"))); }, [&]() { return def_n; }));
    [[maybe_unused]] const auto _x_xar_t18_tmp699 = al_if(([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":reuseport"))), [&]() { return ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":reuseport"))); }, [&]() { return nullptr; });
    const auto n = _x_xar_t18_tmp698;
    const auto reuseport = _x_xar_t18_tmp699;
    return http_start_impl(
      port,
      handler,
      opts,
      [&]() -> AlVal {
        if (n < int64_t{1}) {
          return int64_t{1};
        } else if (n > int64_t{16}) {
          return int64_t{16};
        } else {
          return n;
        }
      }(),
      al_truthy(reuseport)
    );
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Starts a green-actor HTTP/1.1 server on port with default options, returning a server handle record.
// effects: (!io !actors !e)
template <typename V = AlVal>
[[nodiscard]] std::optional<HttpServerHandle> acr_http_listen(int64_t port, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler) {
  return acr_http_start(port, handler, AlMap{});
}

/// Alias for acr-http-listen starting a green-actor HTTP/1.1 server on port with default options.
// effects: (!io !actors !e)
template <typename V = AlVal>
[[nodiscard]] std::optional<HttpServerHandle> acr_http_serve(int64_t port, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler) {
  return acr_http_start(port, handler, AlMap{});
}

/// Returns the bound TCP port number of a running HTTP server handle.
[[nodiscard]] int64_t acr_http_port(std::optional<HttpServerHandle> handle) {
  [[maybe_unused]] const auto _x_xar_t18_tmp697 = handle;
  if (al_is_null(_x_xar_t18_tmp697)) {
    throw std::runtime_error(al_str("acr-http-port: nil server handle"));
  } else if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":port")))) {
    const auto port = al_narrow<int64_t>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":port"))));
    return port;
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Consumes one queued (tag from) acknowledgement if present so stop leaves no stale replies in the caller mailbox.
// local
// effects: !actors
template <typename P = AlVal>
[[nodiscard]] bool stop_drain_reply(AlSym tag, P from) {
  const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
  if (al_is_null(xar_msg)) {
    return false;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (al_is_pair(xar_m) && (al_is_pair(al_tail(xar_m)) && al_is_null(al_tail(al_tail(xar_m))))) {
      const auto k = al_head(xar_m);
      const auto pid = al_head(al_tail(xar_m));
      if (al_eq(k, tag) && al_equal(pid, from)) {
        return true;
      }
    }
    return false;
  }
}

/// Awaits the monitored child rather than its optional protocol acknowledgement.
// local
// effects: !actors
template <typename P = AlVal>
[[nodiscard]] bool stop_await_down(P child) {
  const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
  if (al_is_null(xar_msg)) {
    return false;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (al_is_pair(xar_m) &&
      al_eq(al_head(xar_m), al_sym("down")) &&
      (al_is_pair(al_tail(xar_m)) &&
        (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
      const auto pid = al_head(al_tail(xar_m));
      if (al_equal(pid, child)) {
        return true;
      }
    }
    return false;
  }
}

/// Drain accepts before shutdown, then monitor both children so concurrent or repeated stops do not wait on timeouts.
// effects: (!io !actors)
[[nodiscard]] bool acr_http_stop(std::optional<HttpServerHandle> handle) {
  [[maybe_unused]] const auto _x_xar_t18_tmp697 = handle;
  if (al_is_null(_x_xar_t18_tmp697)) {
    return false;
  } else if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697)) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":sup"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":lfd"))) &&
    ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":reaper")))) {
    [[maybe_unused]] const auto _x_xar_t18_tmp698 = al_narrow<int64_t>(al_if(([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":acceptors"))), [&]() { return ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":acceptors"))); }, [&]() { return int64_t{1}; }));
    const auto sup_pid = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":sup")));
    const auto lfd = al_narrow<int64_t>(([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":lfd"))));
    const auto reaper = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":reaper")));
    const auto acceptors = _x_xar_t18_tmp698;
    const AlPid<sup::Supnotice> me = al_self();
    (void)(al_monitor(reaper));
    (void)(al_send(reaper, al_cons(al_sym("drain"), al_cons(acceptors, al_cons(me, nullptr)))));
    {
      [[maybe_unused]] const auto _x_xar_t18_tmp697_2 = handle;
      if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697_2)) &&
        ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697_2, al_sym(":listeners")))) {
        const auto ls = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697_2, al_sym(":listeners")));
        (void)(close_http_listeners(ls));
      } else {
        (void)(net::acr_tcp_close(lfd));
      }
    }
    const auto reaper_dead = [&]() -> AlVal {
      const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
      if (al_is_null(xar_msg)) {
        return nullptr;
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (al_is_pair(xar_m) &&
          al_eq(al_head(xar_m), al_sym("reaper-drained")) &&
          (al_is_pair(al_tail(xar_m)) && al_is_null(al_tail(al_tail(xar_m))))) {
          const auto p = al_head(al_tail(xar_m));
          if (al_equal(p, reaper)) {
            return nullptr;
          }
        }
        if (al_is_pair(xar_m) &&
          al_eq(al_head(xar_m), al_sym("down")) &&
          (al_is_pair(al_tail(xar_m)) &&
            (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
          const auto p = al_head(al_tail(xar_m));
          if (al_equal(p, reaper)) {
            return true;
          }
        }
        return nullptr;
      }
    }();
    (void)(al_monitor(sup_pid));
    (void)(al_send(sup_pid, al_cons(al_sym("stop"), al_cons(me, nullptr))));
    (void)(stop_await_down(sup_pid));
    (void)(stop_drain_reply(al_sym("sup-stopped"), sup_pid));
    if (al_truthy(reaper_dead)) {
      (void)(nullptr);
    } else {
      (void)(al_send(reaper, al_cons(al_sym("stop"), al_cons(me, nullptr))));
      (void)(stop_await_down(reaper));
      (void)(stop_drain_reply(al_sym("reaper-stopped"), reaper));
    }
    (void)(stop_drain_reply(al_sym("reaper-drained"), reaper));
    return true;
  } else {
    throw std::runtime_error(al_str("Match failure"));
  }
}

/// Upgrade a parsed HTTPS request into HttpReq with its effective keep-alive flag and TLS gate binding.
// local
[[nodiscard]] HttpReq https_bind_req(HttpReq req, bool ka, AlPid<TlsGateAns> owner, AlPid<TlsGateCmd> gate, int64_t epoch) {
  const auto r1 = al_if(al_eq(al_get(req, al_sym(":keep-alive")), ka), [&]() { return req; }, [&]() { return al_put(req, al_sym(":keep-alive"), ka); });
  return al_put(al_put(al_put(r1, al_sym(":tls-owner"), owner), al_sym(":tls-gate"), gate), al_sym(":tls-epoch"), epoch);
}

/// Serves sequential keep-alive requests over one TLS 1.3 connection, closing each request's epoch at the
/// connection's TLS gate (spawned with the first request) before writing: its own state only on 'free, the
/// gate's final state on 'done, nothing otherwise. Returns the TLSConnection for close_notify, or nil.
// local
// effects: (!io !actors !e)
template <typename V = AlVal>
[[nodiscard]] std::optional<tls::Tlsconnection> https_conn_serve_loop(tls::Tlsconnection conn, std::string buf, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler, Httpcfg cfg, int64_t rem_reqs, std::optional<AlPid<TlsGateCmd>> gate0, int64_t epoch) {
  if (rem_reqs <= int64_t{0}) {
    return conn;
  } else {
    const auto rr = tls_read_http_request(conn, buf, cfg);
    const auto req0 = al_at_c<2>(rr);
    const auto c1 = al_at_c<4>(rr);
    if ((!(al_eq(al_at_c<0>(rr), al_sym("ok")))) || al_is_null(req0)) {
      const auto tag = al_at_c<0>(rr);
      if (al_eq(tag, al_sym("too-large"))) {
        return tls_write_http_response(
          c1,
          acr_http_text(int64_t{431}, "Request Header Fields Too Large"),
          false,
          false
        );
      } else if (al_eq(tag, al_sym("body-too-large"))) {
        return tls_write_http_response(
          c1,
          acr_http_text(int64_t{413}, "Content Too Large"),
          false,
          false
        );
      } else if (al_eq(tag, al_sym("bad-request"))) {
        return tls_write_http_response(c1, acr_http_text(int64_t{400}, "Bad Request"), false, false);
      } else {
        return c1;
      }
    } else {
      [[maybe_unused]] const auto _x_xar_t18_tmp697 = req0;
      if (([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697)) &&
        ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":keep-alive"))) &&
        ([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":method")))) {
        const auto req_ka = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":keep-alive")));
        const auto method = ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":method")));
        const AlPid<TlsGateAns> me = al_self();
        const auto gate = [&]() -> AlVal {
          [[maybe_unused]] const auto _x_xar_t18_tmp697_2 = gate0;
          if (al_is_null(_x_xar_t18_tmp697_2)) {
            return tls_gate_spawn(me);
          } else {
            const auto g = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697_2);
            return g;
          }
        }();
        const auto next_buf = al_at_c<3>(rr);
        const auto ka = al_and(req_ka, [&]() -> AlVal { return (rem_reqs > int64_t{1}); });
        const auto req = https_bind_req(req0, al_truthy(ka), me, gate, epoch);
        const auto head_p = al_equal(method, "HEAD");
        const auto resp = handler(req);
        const auto tmo = al_get(cfg, al_sym(":write-timeout-ms"));
        const auto nonce = al_sys_time_ns();
        const auto closed = tls_gate_request(
          gate,
          TlsGateClose{me, epoch, nonce},
          epoch,
          nonce,
          al_if((tmo > int64_t{0}), [&]() { return tmo; }, [&]() { return int64_t{15000}; }),
          tls_conn_fd(c1)
        );
        const auto outcome = al_at_c<0>(closed);
        if (al_eq(outcome, al_sym("done"))) {
          [[maybe_unused]] const auto _x_xar_t18_tmp697_2 = al_at_c<1>(closed);
          if (al_is_null(_x_xar_t18_tmp697_2)) {
            return std::nullopt;
          } else {
            const auto cf = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697_2);
            if (al_truthy(ka) &&
              al_truthy(al_at_c<2>(closed)) &&
              al_is_map(resp) &&
              al_has(resp, al_sym(":streamed")) &&
              (!(al_is_null(al_get(resp, al_sym(":streamed"))))) &&
              al_has(resp, al_sym(":keep-alive")) &&
              (!(al_is_null(al_get(resp, al_sym(":keep-alive")))))) {
              return https_conn_serve_loop(
                cf,
                next_buf,
                handler,
                cfg,
                al_fx_sub(rem_reqs, int64_t{1}),
                gate,
                al_fx_add(epoch, int64_t{1})
              );
            } else {
              return cf;
            }
          }
        } else if (!(al_eq(outcome, al_sym("free")))) {
          return std::nullopt;
        } else if (!al_is_map(resp)) {
          return tls_write_http_response(
            c1,
            acr_http_text(int64_t{500}, "Invalid Handler Response"),
            false,
            false
          );
        } else if (al_has(resp, al_sym(":streamed")) && (!(al_is_null(al_get(resp, al_sym(":streamed")))))) {
          return std::nullopt;
        } else {
          const auto s0 = al_if(al_has(resp, al_sym(":status")), [&]() { return al_get(resp, al_sym(":status")); }, [&]() { return int64_t{200}; });
          const auto status = al_if((al_truthy(fixnump(s0)) && (s0 >= int64_t{100}) && (s0 <= int64_t{999})), [&]() { return s0; }, [&]() { return int64_t{200}; });
          const auto h0 = al_if(al_has(resp, al_sym(":headers")), [&]() { return al_get(resp, al_sym(":headers")); }, [&]() { return nullptr; });
          const auto hdrs = al_if(al_is_map(h0), [&]() { return coerce_resp_hdrs(h0); }, [&]() { return AlMap{}; });
          const auto b0 = al_if(al_has(resp, al_sym(":body")), [&]() { return al_get(resp, al_sym(":body")); }, [&]() { return ""; });
          const auto body = al_if(al_is_str(b0), [&]() { return b0; }, [&]() { return ""; });
          const auto ka2 = al_and(
            ka,
            [&]() -> AlVal {
              return ((!al_truthy(status_interim_p(status))) && (!al_truthy(hdrs_closes_conn_p(hdrs))));
            }
          );
          [[maybe_unused]] const auto _x_xar_t18_tmp697_2 = tls_write_http_response_parts(c1, status, hdrs, body, al_truthy(ka2), al_truthy(head_p));
          if (al_is_null(_x_xar_t18_tmp697_2)) {
            return std::nullopt;
          } else {
            const auto c2 = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697_2);
            if (al_truthy(ka2)) {
              return https_conn_serve_loop(
                c2,
                next_buf,
                handler,
                cfg,
                al_fx_sub(rem_reqs, int64_t{1}),
                gate,
                al_fx_add(epoch, int64_t{1})
              );
            } else {
              return c2;
            }
          }
        }
      } else {
        throw std::runtime_error(al_str("Match failure"));
      }
    }
  }
}

/// Per-connection green actor for HTTPS: runs the TLS 1.3 handshake on the raw socket the reaper
/// already tracks (so one slow or idle client blocks only itself, never the accept loop), then serves
/// keep-alive requests, sends close_notify, lingers over unanswered input, closes, and notifies the reaper.
// local
// effects: (!io !fs-ro !actors !e)
template <typename V = AlVal>
[[nodiscard]] AlSym https_conn_actor(int64_t cfd, std::optional<tls::Tlsservercfg> tcfg, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler, Httpcfg cfg, int64_t hs_tmo, AlPid<HttpsReaperMsg> reaper) {
  [[maybe_unused]] const auto _x_xar_t18_tmp697 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_xar_t18_tmp697 = tcfg;
    if (al_is_null(_x_xar_t18_tmp697)) {
      return nullptr;
    } else {
      const auto tc = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
      return tls::acr_tls_accept_fd_opts(cfd, tc, hs_tmo);
    }
  }();
  if (al_is_null(_x_xar_t18_tmp697)) {
    (void)(net::acr_tcp_close(cfd));
    (void)(al_send(reaper, al_cons(al_sym("closed"), al_cons(al_self(), nullptr))));
    return al_sym("bad-handshake");
  } else {
    const auto conn = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
    {
      [[maybe_unused]] const auto _x_xar_t18_tmp697_2 = https_conn_serve_loop(
        conn,
        "",
        handler,
        cfg,
        al_narrow<int64_t>(al_get(cfg, al_sym(":max-keep-alive-requests"))),
        std::nullopt,
        int64_t{1}
      );
      if (al_is_null(_x_xar_t18_tmp697_2)) {
        (void)(nullptr);
      } else {
        const auto final_conn = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697_2);
        (void)(tls::acr_tls_close_notify(final_conn));
        (void)(linger_drain(cfd, int64_t{20}));
      }
    }
    (void)(net::acr_tcp_close(cfd));
    (void)(al_send(reaper, al_cons(al_sym("closed"), al_cons(al_self(), nullptr))));
    return al_sym("ok");
  }
}

/// Wait for 'down from every killed HTTPS connection actor (or deadline), closing any late accepted sockets.
// local
// effects: (!io !actors)
[[nodiscard]] bool https_reaper_await_downs(std::unordered_map<AlPid<HttpConnMsg>, int64_t> active, int64_t deadline_ns) {
  if (al_len(active) == int64_t{0}) {
    return true;
  } else {
    const auto rem_ms = al_div((deadline_ns - al_sys_time_ns()), int64_t{1000000});
    if (rem_ms <= int64_t{0}) {
      return false;
    } else {
      [[maybe_unused]] const auto _x_xar_t18_tmp697 = recv_timeout(rem_ms);
      if (al_is_null(_x_xar_t18_tmp697)) {
        return false;
      } else {
        const auto got = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
        const auto msg = al_tail(got);
        if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("down"))) {
          const auto cpid = al_nth(int64_t{1}, msg);
          return https_reaper_await_downs(
            al_if((al_is_pid(cpid) && al_has(active, cpid)), [&]() { return al_del(active, cpid); }, [&]() { return active; }),
            deadline_ns
          );
        } else if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("accept-fd"))) {
          (void)(net::acr_tcp_close(al_nth(int64_t{1}, msg)));
          return https_reaper_await_downs(active, deadline_ns);
        } else {
          return https_reaper_await_downs(active, deadline_ns);
        }
      }
    }
  }
}

/// Connection spawner & crash-cleanup reaper for HTTPS connections. Tracks only raw TCP fds (never TLS seq state),
/// so cleanup cannot reuse an AEAD nonce; each TLS gate monitors its connection actor and ends with it.
// local
// effects: (!io !fs-ro !actors !e)
template <typename V = AlVal>
[[nodiscard]] AlSym https_reaper_loop(std::optional<tls::Tlsservercfg> tcfg, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler, Httpcfg cfg, int64_t hs_tmo, AlPid<HttpsReaperMsg> reaper_self, std::unordered_map<AlPid<HttpConnMsg>, int64_t> active, bool drained) {
  const auto msg = al_recv();
  if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("accept-fd"))) {
    const auto cfd = al_nth(int64_t{1}, msg);
    if (drained) {
      (void)(net::acr_tcp_close(cfd));
      return https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, active, drained);
    } else {
      const auto cpid = al_spawn([=]() -> AlVal {
        return https_conn_actor(cfd, tcfg, handler, cfg, hs_tmo, reaper_self);
      }, nullptr);
      (void)(al_monitor(cpid));
      return https_reaper_loop(
        tcfg,
        handler,
        cfg,
        hs_tmo,
        reaper_self,
        al_put(active, cpid, cfd),
        drained
      );
    }
  } else if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("closed"))) {
    const auto cpid = al_nth(int64_t{1}, msg);
    const auto next_active = al_if(al_has(active, cpid), [&]() { return al_del(active, cpid); }, [&]() { return active; });
    return https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, next_active, drained);
  } else if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("down"))) {
    const auto cpid = al_nth(int64_t{1}, msg);
    const auto reason = al_nth(int64_t{2}, msg);
    if (al_has(active, cpid)) {
      if (!(al_eq(reason, al_sym("normal")))) {
        (void)(net::acr_tcp_close(al_get(active, cpid)));
      }
      return https_reaper_loop(
        tcfg,
        handler,
        cfg,
        hs_tmo,
        reaper_self,
        al_del(active, cpid),
        drained
      );
    } else {
      return https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, active, drained);
    }
  } else if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("drain"))) {
    const auto next = reaper_start_drain(active, al_nth(int64_t{1}, msg), drained);
    (void)(al_send(al_nth(int64_t{2}, msg), al_list(al_sym("reaper-drained"), reaper_self)));
    return https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, next, true);
  } else if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("stop"))) {
    (void)(reaper_kill_all(active, al_map_keys(active)));
    (void)(https_reaper_await_downs(active, (al_sys_time_ns() + int64_t{2000000000})));
    (void)(al_send(al_nth(int64_t{1}, msg), al_list(al_sym("reaper-stopped"), reaper_self)));
    return al_sym("stopped");
  } else {
    return https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, active, drained);
  }
}

/// Supervised TCP accept loop handing each accepted socket to the HTTPS reaper. Only the raw accept
/// happens here: the TLS handshake runs in the per-connection actor, so an idle or stalled client
/// cannot hold up every other connection for the handshake timeout. Drains like accept-loop-actor.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym https_accept_loop_actor(int64_t lfd, AlPid<HttpsReaperMsg> reaper, int64_t poll_ms) {
  [[maybe_unused]] const auto _x_xar_t18_tmp697 = net::acr_tcp_accept_opt(lfd, poll_ms);
  if (al_is_null(_x_xar_t18_tmp697)) {
    if (listener_closed_p(lfd)) {
      (void)(al_send(reaper, al_cons(al_sym("drained"), al_cons(al_self(), nullptr))));
      return acceptor_park();
    } else {
      return https_accept_loop_actor(lfd, reaper, poll_ms);
    }
  } else {
    const auto cfd = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
    (void)(al_send(reaper, al_cons(al_sym("accept-fd"), al_cons(cfd, nullptr))));
    return https_accept_loop_actor(lfd, reaper, poll_ms);
  }
}

/// Bind and supervise HTTPS once the shared TLS configuration has been validated.
// local
// effects: (!io !fs-ro !actors !e)
template <typename V = AlVal>
[[nodiscard]] std::optional<HttpServerHandle> https_start_impl(int64_t port, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler, tls::Tlsservercfg tcfg, std::optional<HttpStartOpts> opts) {
  [[maybe_unused]] const auto _x_xar_t18_tmp697 = net::acr_tcp_listen_opt(port);
  if (al_is_null(_x_xar_t18_tmp697)) {
    return std::nullopt;
  } else {
    const auto lp = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
    const auto lfd = al_head(lp);
    const auto bound_port = al_tail(lp);
    const auto cfg = build_http_cfg(opts);
    const auto rd_tmo = al_get(cfg, al_sym(":read-timeout-ms"));
    const auto hs_tmo = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_xar_t18_tmp697_2 = opts;
      if ([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697_2)) {
        [[maybe_unused]] const auto _x_xar_t18_tmp698 = al_narrow<int64_t>(al_if(([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697_2, al_sym(":handshake-timeout-ms"))), [&]() { return ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697_2, al_sym(":handshake-timeout-ms"))); }, [&]() { return rd_tmo; }));
        const auto h = _x_xar_t18_tmp698;
        return h;
      } else {
        return rd_tmo;
      }
    }();
    const auto poll_ms = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_xar_t18_tmp697_2 = opts;
      if ([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697_2)) {
        [[maybe_unused]] const auto _x_xar_t18_tmp698 = al_narrow<int64_t>(al_if(([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697_2, al_sym(":accept-poll-ms"))), [&]() { return ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697_2, al_sym(":accept-poll-ms"))); }, [&]() { return int64_t{200}; }));
        const auto p = _x_xar_t18_tmp698;
        return p;
      } else {
        return int64_t{200};
      }
    }();
    const AlPid<HttpsReaperMsg> reaper = al_spawn([=]() -> AlVal {
      return https_reaper_loop(tcfg, handler, cfg, hs_tmo, al_self(), {}, false);
    }, nullptr);
    const auto specs = al_list(
      sup::acr_child_spec(
        al_sym("https-listener"),
        [=]() -> AlVal {
          return https_accept_loop_actor(lfd, reaper, poll_ms);
        }
      )
    );
    const auto sup_pid = sup::start_supervisor_typed_opts(
      al_sym("one-for-one"),
      specs,
      int64_t{100},
      int64_t{60}
    );
    [[maybe_unused]] const auto _ready = [&]() -> AlVal {
      const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
      if (al_is_null(xar_msg)) {
        return al_sym("timeout");
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (al_is_pair(xar_m) &&
          al_eq(al_head(xar_m), al_sym("sup-ready")) &&
          (al_is_pair(al_tail(xar_m)) &&
            (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
          const auto p = al_head(al_tail(xar_m));
          if (al_equal(p, sup_pid)) {
            return al_sym("ok");
          }
        }
        return nullptr;
      }
    }();
    return AlMap{
      {al_sym(":lfd"), lfd},
      {al_sym(":port"), bound_port},
      {al_sym(":sup"), sup_pid},
      {al_sym(":reaper"), reaper},
      {al_sym(":acceptors"), int64_t{1}},
    };
  }
}

/// Starts a supervised green-actor HTTPS (TLS 1.3) server on port with handler, Ed25519 cert/seed, and opts.
/// Returned server handle works with acr-http-port and acr-http-stop.
// effects: (!io !fs-ro !actors !e)
template <typename V = AlVal>
[[nodiscard]] std::optional<HttpServerHandle> acr_https_serve_opts(int64_t port, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler, std::string cert_der, std::string priv_seed, std::optional<HttpStartOpts> opts) {
  const auto tickets = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_xar_t18_tmp697 = opts;
    if ([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; using _E = std::decay_t<decltype(*_x)>; if constexpr (requires { typename _E::mapped_type; }) return true; else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; else return false; } else { (void)_x; return false; } }(_x_xar_t18_tmp697)) {
      [[maybe_unused]] const auto _x_xar_t18_tmp698 = al_if(([&](const auto& _m, const auto& _k) -> bool { if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); else return al_has(_m, _k); }(_x_xar_t18_tmp697, al_sym(":tls-session-tickets"))), [&]() { return ([&](const auto& _m, const auto& _k) -> AlVal { if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(_x_xar_t18_tmp697, al_sym(":tls-session-tickets"))); }, [&]() { return nullptr; });
      const auto enabled = _x_xar_t18_tmp698;
      return enabled;
    } else {
      return nullptr;
    }
  }();
  const auto topts = al_if(al_truthy(tickets), [&]() { return AlMap{{al_sym("session-tickets"), "true"}}; }, [&]() { return AlMap{}; });
  [[maybe_unused]] const auto _x_xar_t18_tmp697 = tls::acr_tls_server_cfg_opts(cert_der, priv_seed, topts);
  if (al_is_null(_x_xar_t18_tmp697)) {
    return std::nullopt;
  } else {
    const auto tcfg = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
    return https_start_impl(port, handler, tcfg, opts);
  }
}

/// Starts a supervised green-actor HTTPS (TLS 1.3) server on port with default options.
// effects: (!io !fs-ro !actors !e)
template <typename V = AlVal>
[[nodiscard]] std::optional<HttpServerHandle> acr_https_serve(int64_t port, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler, std::string cert_der, std::string priv_seed) {
  return acr_https_serve_opts(port, handler, cert_der, priv_seed, AlMap{});
}

/// Starts a supervised HTTPS server dispatching routes via acr-http-router with custom options.
// effects: (!io !fs-ro !actors !dyn)
template <typename E = AlVal>
[[nodiscard]] std::optional<HttpServerHandle> acr_https_serve_routes_opts(int64_t port, std::vector<E> routes, std::string cert_der, std::string priv_seed, std::optional<HttpStartOpts> opts) {
  return acr_https_serve_opts(port, acr_http_router(routes), cert_der, priv_seed, opts);
}

/// Starts a supervised HTTPS server dispatching routes via acr-http-router with default options.
// effects: (!io !fs-ro !actors !dyn)
template <typename E = AlVal>
[[nodiscard]] std::optional<HttpServerHandle> acr_https_serve_routes(int64_t port, std::vector<E> routes, std::string cert_der, std::string priv_seed) {
  return acr_https_serve_opts(port, acr_http_router(routes), cert_der, priv_seed, AlMap{});
}

/// Performs an HTTP/1.1 request to host:port with method, path, headers map, body, and timeout-ms.
/// Supports Content-Length and Transfer-Encoding: chunked responses; returns HttpClientResp or nil.
/// Returns nil without connecting when method is not a token or path/host hold SP, CTL, or DEL bytes,
/// so caller-supplied strings can never inject extra header lines or a second pipelined request.
// effects: !io
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] std::optional<HttpClientResp> acr_http_request(std::string host, int64_t port, std::string method, std::string path, std::optional<std::unordered_map<K, U>> headers, std::string body, int64_t timeout_ms) {
  return hc::http_request_impl(host, port, method, path, headers, body, timeout_ms);
}

/// Convenience HTTP/1.1 GET client returning response record or nil on error.
// effects: !io
[[nodiscard]] std::optional<HttpClientResp> acr_http_get(std::string host, int64_t port, std::string path) {
  return acr_http_request(host, port, "GET", path, AlMap{}, "", int64_t{10000});
}

/// Convenience HTTP/1.1 POST client returning response record or nil on error.
// effects: !io
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] std::optional<HttpClientResp> acr_http_post(std::string host, int64_t port, std::string path, std::optional<std::unordered_map<K, U>> headers, std::string body) {
  return acr_http_request(host, port, "POST", path, headers, body, int64_t{10000});
}

/// Performs a one-shot pinned HTTPS/1.1 request returning the full HttpClientResp or nil.
/// Pins server identity to the 32-byte Ed25519 public key expected-pub and validates request inputs.
// effects: (!io !fs-ro)
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] std::optional<HttpClientResp> acr_https_fetch_pinned(std::string host, int64_t port, std::string method, std::string path, std::optional<std::unordered_map<K, U>> headers, std::string body, std::string expected_pub, int64_t timeout_ms) {
  return hc::https_fetch_pinned_impl(
    host,
    port,
    method,
    path,
    headers,
    body,
    expected_pub,
    timeout_ms
  );
}

/// Opens a persistent pinned TLS 1.3 HTTPS keep-alive session to host:port.
// effects: (!io !fs-ro)
[[nodiscard]] std::optional<HttpsSession> acr_https_connect_pinned(std::string host, int64_t port, std::string expected_pub, int64_t timeout_ms) {
  if (!(al_truthy(wire_atom_p(host)) && (al_len(expected_pub) == int64_t{32}))) {
    return std::nullopt;
  } else {
    [[maybe_unused]] const auto _x_xar_t18_tmp697 = tls::acr_tls_connect_pinned(host, port, expected_pub, timeout_ms);
    if (al_is_null(_x_xar_t18_tmp697)) {
      return std::nullopt;
    } else {
      const auto conn = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
      return make_httpssession(conn, host, port, "");
    }
  }
}

/// Internal implementation of acr-https-session-request returning (? (pair HttpsSession HttpClientResp)).
/// Always closes the session TLS connection on invalid inputs or framing/read error before returning nil.
// local
// effects: !io
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] std::optional<std::pair<HttpsSession, HttpClientResp>> https_session_request_impl(HttpsSession sess, std::string method, std::string path, std::optional<std::unordered_map<K, U>> headers, std::string body, int64_t timeout_ms) {
  const auto req_path = al_if((al_is_str(path) && (al_len(path) > int64_t{0})), [&]() { return path; }, [&]() { return "/"; });
  if (!(al_is_str(method) &&
    al_truthy(http_token_range_p(method, int64_t{0}, al_len(method))) &&
    al_truthy(wire_atom_p(req_path)))) {
    (void)(tls::acr_tls_close(sess.conn));
    return std::nullopt;
  } else {
    const auto conn = sess.conn;
    const auto host = sess.host;
    const auto port = sess.port;
    const auto buf = sess.buf;
    const auto wire = hc::format_http_request_wire(host, port, method, req_path, headers, body, true);
    [[maybe_unused]] const auto _x_xar_t18_tmp697 = tls::acr_tls_write(conn, wire);
    if (al_is_null(_x_xar_t18_tmp697)) {
      return std::nullopt;
    } else {
      const auto c2 = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp697);
      const auto rr = hc::tls_read_http_response_loop(c2, buf, method, timeout_ms, int64_t{16});
      const auto resp = al_at_c<1>(rr);
      if (al_eq(al_at_c<0>(rr), al_sym("ok")) && (!al_is_null(resp))) {
        return al_cons(make_httpssession(al_at_c<3>(rr), host, port, al_at_c<2>(rr)), resp);
      } else {
        (void)(tls::acr_tls_close(al_at_c<3>(rr)));
        return std::nullopt;
      }
    }
  }
}

/// Sends one HTTP/1.1 keep-alive request on an open pinned HttpsSession.
/// Returns (cons updated-session response-record) on success, or nil on error (closing the session socket).
// effects: !io
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] std::optional<std::pair<HttpsSession, HttpClientResp>> acr_https_session_request(HttpsSession sess, std::string method, std::string path, std::optional<std::unordered_map<K, U>> headers, std::string body, int64_t timeout_ms) {
  return https_session_request_impl(sess, method, path, headers, body, timeout_ms);
}

/// Cleanly closes a persistent pinned HttpsSession with authenticated TLS 1.3 close_notify.
// effects: !io
[[nodiscard]] bool acr_https_session_close(HttpsSession sess) {
  return al_truthy(tls::acr_tls_close(sess.conn));
}

/// Starts a supervised HTTP/1.1 server with 1..16 listeners on the same bind address.
// effects: (!io !actors !e)
template <typename V = AlVal>
[[nodiscard]] std::optional<HttpServerHandle> acr_http_serve_multi(int64_t port, std::type_identity_t<std::function<std::unordered_map<AlSym, V>(HttpReq)>> handler, int64_t n_acceptors, std::optional<HttpStartOpts> opts) {
  return http_start_impl(
    port,
    handler,
    opts,
    [&]() -> AlVal {
      if (n_acceptors < int64_t{1}) {
        return int64_t{1};
      } else if (n_acceptors > int64_t{16}) {
        return int64_t{16};
      } else {
        return n_acceptors;
      }
    }(),
    true
  );
}

/// Sweeps unclaimed checkouts 30 s after their deadline so queued claims have time to land.
/// Checkout reconciliation, explicit release and graceful stop still close immediately.
// local
// effects: !io
[[nodiscard]] HttpPoolPending pool_expire_pending(HttpPoolPending pending, std::vector<AlPid<HttpPoolReply>> keys, int64_t now, bool stop) {
  if (al_list_empty(keys)) {
    return pending;
  } else {
    const auto entry = al_get(pending, al_head(keys));
    if (stop || (al_fx_add(al_at_c<1>(entry), int64_t{30000000000LL}) <= now)) {
      (void)(net::acr_tcp_close(al_at_c<0>(entry)));
      return pool_expire_pending(al_del(pending, al_head(keys)), al_tail(keys), now, stop);
    } else {
      return pool_expire_pending(pending, al_tail(keys), now, stop);
    }
  }
}

/// Only manages idle ownership and statistics; no connect/read/write can stall other callers.
/// Full map sweeps run on idle timeout, every 64 messages, or on stats/stop; checkout and
/// full-origin checkin still enforce exact per-entry expiry and pending reconciliation immediately.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym pool_actor_loop(int64_t limit, int64_t idle_ns, hc::Httppoolidle old_idle, HttpPoolPending old_pending, int64_t hits, int64_t misses, int64_t sweep_cnt, int64_t seq) {
  const auto got = recv_timeout(int64_t{1000});
  const auto now = net::acr_monotonic_ns();
  const auto sweep_due = (al_is_null(got) || (sweep_cnt >= int64_t{63}));
  const auto next_sweep = al_if(al_truthy(sweep_due), [&]() { return int64_t{0}; }, [&]() { return al_fx_add(sweep_cnt, int64_t{1}); });
  const auto idle = al_if((al_truthy(sweep_due) && (al_len(old_idle) > int64_t{0})), [&]() { return hc::pool_expire_idle(old_idle, al_map_keys(old_idle), now, nullptr); }, [&]() { return old_idle; });
  const auto pending = al_if((al_truthy(sweep_due) && (al_len(old_pending) > int64_t{0})), [&]() { return pool_expire_pending(old_pending, al_map_keys(old_pending), now, false); }, [&]() { return old_pending; });
  const auto xar_m = al_if(al_is_null(got), [&]() { return nullptr; }, [&]() { return al_tail(got); });
  if (const auto* xar_v = al_get_if<HttpPoolCheckout>(xar_m)) {
    const auto reply_to = xar_v->reply_to;
    const auto nonce = xar_v->nonce;
    const auto key = xar_v->key;
    const auto deadline = xar_v->deadline;
    const auto entries = al_map_get_or(idle, key, nullptr);
    const auto popped = al_if((al_is_null(entries) || (now >= deadline)), [&]() { return al_cons(nullptr, entries); }, [&]() { return hc::pool_pop_live(entries, now); });
    const auto cached = al_head(popped);
    const auto rem_entries = al_tail(popped);
    const auto rest = [&]() -> AlVal {
      if (al_is_null(entries)) {
        return idle;
      } else if (al_is_null(rem_entries)) {
        return al_del(idle, key);
      } else if (al_is_null(cached) && (now >= deadline)) {
        return idle;
      } else {
        return al_put(idle, key, rem_entries);
      }
    }();
    const auto prev_pend = al_map_get_or(pending, reply_to, nullptr);
    const auto pending1 = [&]() -> AlVal {
      if (al_is_null(prev_pend)) {
        return pending;
      } else {
        (void)(net::acr_tcp_close(al_at_c<0>(prev_pend)));
        return al_del(pending, reply_to);
      }
    }();
    const auto next_seq = al_if(al_is_null(cached), [&]() { return seq; }, [&]() { return al_fx_add(seq, int64_t{1}); });
    const auto next_pending = al_if(al_is_null(cached), [&]() { return pending1; }, [&]() { return al_put(pending1, reply_to, std::vector<AlVal>{cached, deadline, next_seq}); });
    (void)(al_send(reply_to, HttpPoolSocket{al_self(), nonce, al_if(al_is_null(cached), [&]() { return int64_t{0}; }, [&]() { return next_seq; }), cached}));
    return pool_actor_loop(limit, idle_ns, rest, next_pending, hits, misses, next_sweep, next_seq);
  }
  if (const auto* xar_v = al_get_if<HttpPoolClaim>(xar_m)) {
    const auto reply_to = xar_v->reply_to;
    const auto claim_nonce = xar_v->claim_nonce;
    const auto cur = al_map_get_or(pending, reply_to, nullptr);
    return pool_actor_loop(
      limit,
      idle_ns,
      idle,
      al_if(((!al_is_null(cur)) && (al_at_c<2>(cur) == claim_nonce)), [&]() { return al_del(pending, reply_to); }, [&]() { return pending; }),
      hits,
      misses,
      next_sweep,
      seq
    );
  }
  if (const auto* xar_v = al_get_if<HttpPoolRelease>(xar_m)) {
    const auto reply_to = xar_v->reply_to;
    const auto claim_nonce = xar_v->claim_nonce;
    const auto cur = al_map_get_or(pending, reply_to, nullptr);
    if ((!al_is_null(cur)) && (al_at_c<2>(cur) == claim_nonce)) {
      (void)(net::acr_tcp_close(al_at_c<0>(cur)));
      return pool_actor_loop(
        limit,
        idle_ns,
        idle,
        al_del(pending, reply_to),
        hits,
        misses,
        next_sweep,
        seq
      );
    } else {
      return pool_actor_loop(limit, idle_ns, idle, pending, hits, misses, next_sweep, seq);
    }
  }
  if (const auto* xar_v = al_get_if<HttpPoolCheckin>(xar_m)) {
    const auto reply_to = xar_v->reply_to;
    const auto nonce = xar_v->nonce;
    const auto key = xar_v->key;
    const auto fd = xar_v->fd;
    const auto hit = xar_v->hit;
    const auto miss = xar_v->miss;
    const auto entries = al_map_get_or(idle, key, nullptr);
    const auto live = al_if(((!al_is_null(fd)) && (idle_ns > int64_t{0}) && (al_len(entries) >= limit)), [&]() { return hc::pool_expire_entries(entries, now, nullptr); }, [&]() { return entries; });
    const auto retain = ((!al_is_null(fd)) && (idle_ns > int64_t{0}) && (al_len(live) < limit));
    const auto next_idle = [&]() -> AlVal {
      if (al_truthy(retain)) {
        if (al_is_null(fd)) {
          return idle;
        } else {
          return al_put(idle, key, al_cons(al_cons(fd, al_fx_add(now, idle_ns)), live));
        }
      } else if ((!al_is_null(entries)) && al_is_null(live)) {
        return al_del(idle, key);
      } else if ((!al_is_null(entries)) && (al_len(live) < al_len(entries))) {
        return al_put(idle, key, live);
      } else {
        return idle;
      }
    }();
    if ((!al_is_null(fd)) && (!al_truthy(retain))) {
      (void)(net::acr_tcp_close(fd));
    }
    (void)(al_send(reply_to, HttpPoolReturned{al_self(), nonce}));
    return pool_actor_loop(
      limit,
      idle_ns,
      next_idle,
      pending,
      al_if(al_truthy(hit), [&]() { return al_fx_add(hits, int64_t{1}); }, [&]() { return hits; }),
      al_if(al_truthy(miss), [&]() { return al_fx_add(misses, int64_t{1}); }, [&]() { return misses; }),
      next_sweep,
      seq
    );
  }
  if (const auto* xar_v = al_get_if<HttpPoolStats>(xar_m)) {
    const auto reply_to = xar_v->reply_to;
    const auto nonce = xar_v->nonce;
    const auto s_idle = al_if(((!al_truthy(sweep_due)) && (al_len(idle) > int64_t{0})), [&]() { return hc::pool_expire_idle(idle, al_map_keys(idle), now, nullptr); }, [&]() { return idle; });
    const auto s_pending = al_if(((!al_truthy(sweep_due)) && (al_len(pending) > int64_t{0})), [&]() { return pool_expire_pending(pending, al_map_keys(pending), now, false); }, [&]() { return pending; });
    (void)(al_send(reply_to, HttpPoolCounts{al_self(), nonce, AlMap{
      {al_sym("hits"), hits},
      {al_sym("misses"), misses},
      {al_sym("idle"), hc::pool_idle_count(s_idle, al_map_keys(s_idle))},
    }}));
    return pool_actor_loop(limit, idle_ns, s_idle, s_pending, hits, misses, int64_t{0}, seq);
  }
  if (const auto* xar_v = al_get_if<HttpPoolStop>(xar_m)) {
    const auto reply_to = xar_v->reply_to;
    const auto nonce = xar_v->nonce;
    (void)(hc::pool_expire_idle(idle, al_map_keys(idle), now, true));
    (void)(pool_expire_pending(pending, al_map_keys(pending), now, true));
    (void)(al_send(reply_to, HttpPoolStopped{al_self(), nonce}));
    return al_sym("stopped");
  }
  return pool_actor_loop(limit, idle_ns, idle, pending, hits, misses, next_sweep, seq);
}

/// Wait up to rem-ms for a matching HttpPoolReply from pool, fast-failing if pool dies mid-RPC (zero leaked monitors).
// local
// effects: !actors
[[nodiscard]] std::optional<HttpPoolReply> pool_await_reply(AlPid<HttpPoolCmd> pool, int64_t nonce, int64_t slice, int64_t rem) {
  const auto w = ((rem < slice) ? rem : slice);
  const auto got = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(w); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<HttpPoolSocket>(xar_m)) {
        const auto from = xar_v->from;
        const auto tag = xar_v->nonce;
        const auto cn = xar_v->claim_nonce;
        const auto fd = xar_v->fd;
        if (al_equal(from, pool) && (tag == nonce)) {
          return HttpPoolSocket{from, tag, cn, fd};
        }
      }
      if (const auto* xar_v = al_get_if<HttpPoolReturned>(xar_m)) {
        const auto from = xar_v->from;
        const auto tag = xar_v->nonce;
        if (al_equal(from, pool) && (tag == nonce)) {
          return HttpPoolReturned{from, tag};
        }
      }
      if (const auto* xar_v = al_get_if<HttpPoolCounts>(xar_m)) {
        const auto from = xar_v->from;
        const auto tag = xar_v->nonce;
        const auto c = xar_v->counts;
        if (al_equal(from, pool) && (tag == nonce)) {
          return HttpPoolCounts{from, tag, c};
        }
      }
      return nullptr;
    }
  }();
  if (!al_is_null(got)) {
    return got;
  } else if (al_fx_sub(rem, w) <= int64_t{0}) {
    return std::nullopt;
  } else if (_x_acr_rt_pid_alive(pool)) {
    return pool_await_reply(
      pool,
      nonce,
      al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{500}; }),
      al_fx_sub(rem, w)
    );
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return std::nullopt;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<HttpPoolSocket>(xar_m)) {
        const auto from = xar_v->from;
        const auto tag = xar_v->nonce;
        const auto cn = xar_v->claim_nonce;
        const auto fd = xar_v->fd;
        if (al_equal(from, pool) && (tag == nonce)) {
          return HttpPoolSocket{from, tag, cn, fd};
        }
      }
      if (const auto* xar_v = al_get_if<HttpPoolReturned>(xar_m)) {
        const auto from = xar_v->from;
        const auto tag = xar_v->nonce;
        if (al_equal(from, pool) && (tag == nonce)) {
          return HttpPoolReturned{from, tag};
        }
      }
      if (const auto* xar_v = al_get_if<HttpPoolCounts>(xar_m)) {
        const auto from = xar_v->from;
        const auto tag = xar_v->nonce;
        const auto c = xar_v->counts;
        if (al_equal(from, pool) && (tag == nonce)) {
          return HttpPoolCounts{from, tag, c};
        }
      }
      return std::nullopt;
    }
  }
}

/// Runs caller-owned I/O and retries a failed cached exchange once, only for GET/HEAD/OPTIONS.
// local
// effects: (!io !actors)
[[nodiscard]] std::optional<HttpClientResp> pool_caller_exchange(AlPid<HttpPoolCmd> pool, std::string key, std::optional<int64_t> cached, std::string host, int64_t port, std::string method, std::string wire, int64_t timeout_ms) {
  const auto clean = ((!al_is_null(cached)) && al_is_null(net::acr_tcp_read_opt(cached, int64_t{1}, int64_t{0})));
  const auto fd = [&]() -> AlVal {
    if (al_truthy(clean)) {
      return cached;
    } else {
      if (!al_is_null(cached)) {
        (void)(net::acr_tcp_close(cached));
      }
      return net::acr_tcp_connect_opt(host, port, timeout_ms);
    }
  }();
  const auto first = al_if(al_is_null(fd), [&]() { return std::vector<AlVal>{nullptr, nullptr, nullptr}; }, [&]() { return hc::pool_exchange(fd, wire, method, timeout_ms); });
  const auto retry = al_and(
    clean,
    [&]() -> AlVal {
      return (((!al_truthy(al_at_c<2>(first))) || al_is_null(al_at_c<0>(first))) &&
        (al_equal(method, "GET") || al_equal(method, "HEAD") || al_equal(method, "OPTIONS")));
    }
  );
  const auto fresh = [&]() -> AlVal {
    if (al_truthy(retry)) {
      if (!al_is_null(fd)) {
        (void)(net::acr_tcp_close(fd));
      }
      return net::acr_tcp_connect_opt(host, port, timeout_ms);
    } else {
      return fd;
    }
  }();
  const auto result = [&]() -> AlVal {
    if (al_truthy(retry)) {
      if (al_is_null(fresh)) {
        return std::vector<AlVal>{nullptr, nullptr, nullptr};
      } else {
        return hc::pool_exchange(fresh, wire, method, timeout_ms);
      }
    } else {
      return first;
    }
  }();
  const auto retain = al_and((!al_is_null(fresh)), [&]() -> AlVal { return al_at_c<1>(result); });
  const auto hit = al_and(
    clean,
    [&]() -> AlVal {
      return al_and(al_at_c<2>(first), [&]() -> AlVal { return (!al_is_null(al_at_c<0>(first))); });
    }
  );
  if ((!al_is_null(fresh)) && (!al_truthy(retain))) {
    (void)(net::acr_tcp_close(fresh));
  }
  if (!_x_acr_rt_pid_alive(pool)) {
    if (al_truthy(retain) && (!al_is_null(fresh))) {
      (void)(net::acr_tcp_close(fresh));
    }
  } else {
    const auto nonce = net::acr_monotonic_ns();
    (void)(al_send(pool, HttpPoolCheckin{al_self(), nonce, key, al_if(al_truthy(retain), [&]() { return fresh; }, [&]() { return nullptr; }), al_truthy(hit), ((!al_truthy(clean)) || al_truthy(retry))}));
    if (al_is_null(pool_await_reply(pool, nonce, int64_t{25}, int64_t{2000})) &&
      al_truthy(retain) &&
      (!al_is_null(fresh))) {
      (void)(net::acr_tcp_close(fresh));
    }
  }
  return al_at_c<0>(result);
}

/// Starts a bounded per-origin idle pool; caller actors perform exchanges concurrently.
// effects: (!io !actors)
[[nodiscard]] AlPid<HttpPoolCmd> acr_http_pool_start(int64_t max_idle_per_host, int64_t idle_timeout_ms) {
  const auto idle_ms = [&]() -> AlVal {
    if ((max_idle_per_host <= int64_t{0}) || (idle_timeout_ms < int64_t{0})) {
      return int64_t{0};
    } else if (idle_timeout_ms > int64_t{86400000}) {
      return int64_t{86400000};
    } else {
      return idle_timeout_ms;
    }
  }();
  return al_spawn([=]() -> AlVal {
    return pool_actor_loop(
      max_idle_per_host,
      al_fx_mul(idle_ms, int64_t{1000000}),
      AlMap{},
      {},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0}
    );
  }, nullptr);
}

/// Validates framing, checks out an idle socket, then performs TCP I/O in the caller.
// local
// effects: (!io !actors)
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] std::optional<HttpClientResp> pool_request_impl(AlPid<HttpPoolCmd> pool, std::string host, int64_t port, std::string method, std::string path, std::optional<std::unordered_map<K, U>> headers, std::string body, int64_t timeout_ms) {
  const auto req_path = al_if((al_len(path) > int64_t{0}), [&]() { return path; }, [&]() { return "/"; });
  if ((!_x_acr_rt_pid_alive(pool)) ||
    (!(al_truthy(http_token_range_p(method, int64_t{0}, al_len(method))) &&
      al_truthy(wire_atom_p(req_path)) &&
      al_truthy(wire_atom_p(host)) &&
      (al_is_null(headers) || al_truthy(hc::pool_headers_safe_p(headers, al_map_keys(headers))))))) {
    return std::nullopt;
  } else {
    const auto wire = hc::format_http_request_wire(host, port, method, req_path, headers, body, true);
    const auto nonce = net::acr_monotonic_ns();
    const auto key = al_cat(host, ":", al_str(port));
    const auto io_ms = [&]() -> AlVal {
      if (timeout_ms < int64_t{0}) {
        return int64_t{15000};
      } else if (timeout_ms > int64_t{86400000}) {
        return int64_t{86400000};
      } else {
        return timeout_ms;
      }
    }();
    const auto deadline = al_fx_add(nonce, int64_t{2000000000});
    (void)(al_send(pool, HttpPoolCheckout{al_self(), nonce, key, deadline}));
    const auto rep = pool_await_reply(pool, nonce, int64_t{25}, int64_t{2000});
    if (al_is_null(rep)) {
      return std::nullopt;
    } else {
      const auto xar_m = rep;
      if (const auto* xar_v = al_get_if<HttpPoolSocket>(xar_m)) {
        const auto claim_nonce = xar_v->claim_nonce;
        const auto fd = xar_v->fd;
        if (net::acr_monotonic_ns() >= al_fx_sub(deadline, int64_t{50000000})) {
          if (!al_is_null(fd)) {
            (void)(al_send(pool, HttpPoolRelease{al_self(), claim_nonce}));
          }
          return std::nullopt;
        } else {
          if (!al_is_null(fd)) {
            (void)(al_send(pool, HttpPoolClaim{al_self(), claim_nonce}));
          }
          return pool_caller_exchange(pool, key, fd, host, port, method, wire, io_ms);
        }
      }
      return std::nullopt;
    }
  }
}

/// Returns the response or nil; rejects caller Transfer-Encoding, Content-Length and Connection headers.
// effects: (!io !actors)
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] std::optional<HttpClientResp> acr_http_pool_request(AlPid<HttpPoolCmd> pool, std::string host, int64_t port, std::string method, std::string path, std::optional<std::unordered_map<K, U>> headers, std::string body, int64_t timeout_ms) {
  return pool_request_impl(pool, host, port, method, path, headers, body, timeout_ms);
}

/// Returns counts of reused, newly opened, and currently cached sockets (zero map if pool is stopped).
// effects: (!io !actors)
[[nodiscard]] std::unordered_map<AlSym, int64_t> acr_http_pool_stats(AlPid<HttpPoolCmd> pool) {
  if (!_x_acr_rt_pid_alive(pool)) {
    return AlMap{
      {al_sym("hits"), int64_t{0}},
      {al_sym("misses"), int64_t{0}},
      {al_sym("idle"), int64_t{0}},
    };
  } else {
    const auto nonce = al_sys_time_ns();
    (void)(al_send(pool, HttpPoolStats{al_self(), nonce}));
    const auto rep = pool_await_reply(pool, nonce, int64_t{25}, int64_t{2000});
    if (al_is_null(rep)) {
      return AlMap{
        {al_sym("hits"), int64_t{0}},
        {al_sym("misses"), int64_t{0}},
        {al_sym("idle"), int64_t{0}},
      };
    } else {
      const auto xar_m = rep;
      if (const auto* xar_v = al_get_if<HttpPoolCounts>(xar_m)) {
        const auto counts = xar_v->counts;
        return counts;
      }
      return AlMap{
        {al_sym("hits"), int64_t{0}},
        {al_sym("misses"), int64_t{0}},
        {al_sym("idle"), int64_t{0}},
      };
    }
  }
}

/// Stops the pool, releasing idle sockets and consuming its DOWN notice before returning (zero stale mail).
// effects: (!io !actors)
[[nodiscard]] bool acr_http_pool_stop(AlPid<HttpPoolCmd> pool) {
  if (!_x_acr_rt_pid_alive(pool)) {
    return false;
  } else {
    const auto nonce = al_sys_time_ns();
    (void)(al_monitor(pool));
    (void)(al_send(pool, HttpPoolStop{al_self(), nonce}));
    const auto xar_msg = al_recv_timeout(int64_t{2000}); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<HttpPoolStopped>(xar_m)) {
        const auto from = xar_v->from;
        const auto tag = xar_v->nonce;
        if (al_equal(from, pool) && (tag == nonce)) {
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
                if (al_equal(p, pool)) {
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
        if (al_equal(p, pool)) {
          return false;
        }
      }
      return false;
    }
  }
}

}  // namespace acr_http

