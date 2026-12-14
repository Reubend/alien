// [Alien pure view (cpp) | 232 fns, 26 structs | 134 effectful]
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

namespace acr_grpc {

struct GsInFrame;
struct GsInEnd;
struct GsEmit;
struct GsEmitCancel;
struct GsPull;
struct GsPullCancel;
struct GsFinish;
struct GsWatchIdle;
struct GsStop;
using GsMsg = std::variant<GsInFrame, GsInEnd, GsEmit, GsEmitCancel, GsPull, GsPullCancel, GsFinish, GsWatchIdle, GsStop>;
struct GsAckOk;
struct GsPullRes;
using GsAck = std::variant<GsAckOk, GsPullRes>;

// export: grpc-ok, grpc-cancelled, grpc-unknown, grpc-invalid-argument, grpc-deadline-exceeded, grpc-not-found, grpc-already-exists, grpc-permission-denied, grpc-resource-exhausted, grpc-failed-precondition, grpc-aborted, grpc-out-of-range, grpc-unimplemented, grpc-internal, grpc-unavailable, grpc-data-loss, grpc-unauthenticated, grpc-status-name, grpc-code, grpctlsctl, grpctlskeyupdate, grpctlslink, make-grpctlslink, grpctlslink-transport, grpctlslink-ctl, grpctlslink-cipher, grpctlslink-alpn, grpctlslink-peer-cert, grpcreply, make-grpcreply, grpcreply-payload, grpcreply-status, grpcreply-message, grpcreply-trailers, grpcstatus, make-grpcstatus, grpcstatus-status, grpcstatus-message, grpcstatus-trailers, grpcunaryfn, grpcstreamfn, grpcemitter, grpc-emit, grpcroutes, make-grpcroutes, grpcroutes-unary, grpcroutes-stream, grpcunaryfnof, grpcstreamfnof, grpcroutesof, make-grpcroutesof, grpcroutesof-unary, grpcroutesof-stream, grpcroutesof-client-stream, grpcroutesof-bidi, grpcunarym, make-grpcunarym, grpcunarym-f, grpcstreamm, make-grpcstreamm, grpcstreamm-f, grpcstream, grpcstream-sid, grpc-stream-recv, grpc-stream-recv-timeout, grpc-stream-send, grpcclientstreamfn, grpcclientstreamfnof, grpcclientstreamm, make-grpcclientstreamm, grpcclientstreamm-f, grpcbidifn, grpcbidifnof, grpcbidim, make-grpcbidim, grpcbidim-f, grpccallinfo, make-grpccallinfo, grpccallinfo-path, grpccallinfo-metadata, grpccallinfo-deadline-ns, grpccallinfo-kind, grpcinterceptres, grpcinterceptallow, grpcinterceptdeny, grpcinterceptorof, grpcinterceptorm, make-grpcinterceptorm, grpcinterceptorm-f, grpcpostinterceptorof, grpcpostinterceptorm, make-grpcpostinterceptorm, grpcpostinterceptorm-f, grpc-route-client-stream, grpc-route-bidi, grpc-with-interceptor, grpc-with-post-interceptor, grpcrecvitem, grpcrecvmsg, grpcrecveof, grpcrecverr, grpcstreamconn, grpcstreamconn-transport, grpcstreamconn-ctl, grpcstreamconn-authority, grpcstreamconn-cipher, grpcstreamconn-alpn, grpcstreamconn-peer-cert, grpcclientstream, grpcclientstream-sid, grpc-stream-connect, grpc-stream-connect-opts, grpc-stream-connect-tls, grpc-stream-connect-tls-opts, grpc-open-bidi, grpc-open-client-stream, grpc-client-send, grpc-client-close-send, grpc-client-recv, grpc-client-recv-timeout, grpc-client-cancel, grpc-client-finish, grpc-stream-rekey, grpc-stream-close, grpcresponse, make-grpcresponse, grpcresponse-status, grpcresponse-message, grpcresponse-payload, grpcresponse-headers, grpcresponse-trailers, grpcstreamresponse, make-grpcstreamresponse, grpcstreamresponse-status, grpcstreamresponse-message, grpcstreamresponse-messages, grpcstreamresponse-headers, grpcstreamresponse-trailers, grpcserveropts, make-grpcserveropts, grpcserveropts-max-recv, grpcserveropts-max-send, grpcserveropts-max-streams, grpcserveropts-max-handler-ms, grpcserveropts-acceptors, grpcserveropts-handshake-ms, grpcserveropts-idle-ms, grpc-max-message, grpcclient, grpcclient-h2, grpcclient-transport, grpcclient-ctl, grpcclient-authority, grpcclient-cipher, grpcclient-alpn, grpcclient-peer-cert, grpcserver, grpcserver-port, grpc-reply-full, grpc-ok, grpc-error, grpc-status-ok, grpc-status-error, grpc-new-routes, grpc-route-unary, grpc-route-stream, grpc-default-server-opts, grpc-pct-encode, grpc-pct-decode, grpc-base64-encode, grpc-base64-decode, grpc-binary-metadata-values, grpc-parse-timeout, grpc-format-timeout, grpc-http-status-to-code, grpc-h2-tls-transport, grpc-h2-start-tls, grpc-h2-connect-tls, grpc-h2-tls-rekey, grpc-server-start, grpc-server-start-opts, grpc-server-start-tls, grpc-server-start-tls-opts, gsmsg, gsdispatchof, grpc-dispatch-unary, grpc-dispatch-stream, grpc-server-start-dispatch-opts, grpc-server-start-dispatch-tls-opts, grpc-server-port, grpc-server-stop, grpc-connect, grpc-connect-tls, grpc-call, grpc-call-stream, grpc-call-raw, grpc-rekey, grpc-close

// namespace net = acr_net  (import acr_net)
// namespace h2 = acr_h2  (import acr_h2)
// namespace tls = acr_tls  (import acr_tls)
// namespace pb = acr_proto  (import acr_proto)
// namespace sup = acr_supervisor  (import acr_supervisor)
// using namespace result  (import result)
// namespace gc = acr_grpc_codec  (import acr_grpc_codec)
// namespace gt = acr_grpc_tls  (import acr_grpc_tls)
// namespace gs = acr_grpc_stream  (import acr_grpc_stream)

/// Control messages accepted by a TLS transport writer actor (defined in lib/acr_grpc_tls.aln).
using GrpcTlsCtl = gt::Grpctlsctl;

/// Established TLS 1.3 ALPN h2 link (defined in lib/acr_grpc_stream.aln).
using GrpcTlsLink = gs::Grpctlslink;

/// Incremental receive item for server/client gRPC streams (defined in lib/acr_grpc_stream.aln).
using GrpcRecvItem = gs::Grpcrecvitem;

/// Multiplexed streaming gRPC client connection (defined in lib/acr_grpc_stream.aln).
using GrpcStreamConn = gs::Grpcstreamconn;

/// Open client/bidi stream handle on a GrpcStreamConn.
using GrpcClientStream = gs::Grpcclientstream;

/// Unary handler result: response message bytes (sent only when status is GRPC-OK), status code,
/// status message, and custom trailing metadata.
struct GrpcReply {
  std::string payload;
  int64_t status;
  std::string message;
  std::unordered_map<std::string, std::string> trailers;
};

[[nodiscard]] inline GrpcReply make_grpcreply(std::string payload, int64_t status, std::string message, std::unordered_map<std::string, std::string> trailers) {
  return GrpcReply{std::move(payload), std::move(status), std::move(message), std::move(trailers)};
}

/// Final status of a server-streaming handler (its messages were already sent by emit).
struct GrpcStatus {
  int64_t status;
  std::string message;
  std::unordered_map<std::string, std::string> trailers;
};

[[nodiscard]] inline GrpcStatus make_grpcstatus(int64_t status, std::string message, std::unordered_map<std::string, std::string> trailers) {
  return GrpcStatus{std::move(status), std::move(message), std::move(trailers)};
}

/// Unary method implementation: (request bytes, metadata) -> GrpcReply, publishing its own effects !e.
using GrpcUnaryFnOf = std::function<GrpcReply(std::string, std::unordered_map<std::string, std::string>)>;

/// Unary handler at the default ACR handler effects, for callers naming the type without an !e.
using GrpcUnaryFn = GrpcUnaryFnOf;

/// One registered unary method; the nominal wrapper keeps route maps free of raw callback containers.
struct GrpcUnaryM {
  GrpcUnaryFnOf f;
};

[[nodiscard]] inline GrpcUnaryM make_grpcunarym(GrpcUnaryFnOf f) {
  return GrpcUnaryM{std::move(f)};
}

/// Handle given to a server-streaming handler for sending response messages with grpc-emit.
struct GrpcEmitter {
  AlPid<AlBox<GsMsg>> coord;
  int64_t sid;
  AlPid<AlBox<GsAck>> me;
};

[[nodiscard]] inline GrpcEmitter make_grpcemitter(AlPid<AlBox<GsMsg>> coord, int64_t sid, AlPid<AlBox<GsAck>> me) {
  return GrpcEmitter{std::move(coord), std::move(sid), std::move(me)};
}

/// Server-streaming method implementation: (request, metadata, emitter) -> GrpcStatus, effects !e.
using GrpcStreamFnOf = std::function<GrpcStatus(std::string, std::unordered_map<std::string, std::string>, GrpcEmitter)>;

/// Server-streaming handler at the default ACR handler effects.
using GrpcStreamFn = GrpcStreamFnOf;

/// One registered server-streaming method, wrapped like GrpcUnaryM.
struct GrpcStreamM {
  GrpcStreamFnOf f;
};

[[nodiscard]] inline GrpcStreamM make_grpcstreamm(GrpcStreamFnOf f) {
  return GrpcStreamM{std::move(f)};
}

/// Handle given to a client-streaming or bidirectional handler for incremental recv and optional send.
struct GrpcStream {
  AlPid<AlBox<GsMsg>> coord;
  int64_t sid;
  bool can_send;
};

[[nodiscard]] inline GrpcStream make_grpcstream(AlPid<AlBox<GsMsg>> coord, int64_t sid, bool can_send) {
  return GrpcStream{std::move(coord), std::move(sid), std::move(can_send)};
}

/// Client-streaming method implementation: (metadata, stream) -> GrpcReply, effects !e.
using GrpcClientStreamFnOf = std::function<GrpcReply(std::unordered_map<std::string, std::string>, GrpcStream)>;

/// Client-streaming handler at the default ACR handler effects.
using GrpcClientStreamFn = GrpcClientStreamFnOf;

/// One registered client-streaming method wrapper.
struct GrpcClientStreamM {
  GrpcClientStreamFnOf f;
};

[[nodiscard]] inline GrpcClientStreamM make_grpcclientstreamm(GrpcClientStreamFnOf f) {
  return GrpcClientStreamM{std::move(f)};
}

/// Bidirectional streaming method implementation: (metadata, stream) -> GrpcStatus, effects !e.
using GrpcBidiFnOf = std::function<GrpcStatus(std::unordered_map<std::string, std::string>, GrpcStream)>;

/// Bidirectional streaming handler at the default ACR handler effects.
using GrpcBidiFn = GrpcBidiFnOf;

/// One registered bidirectional streaming method wrapper.
struct GrpcBidiM {
  GrpcBidiFnOf f;
};

[[nodiscard]] inline GrpcBidiM make_grpcbidim(GrpcBidiFnOf f) {
  return GrpcBidiM{std::move(f)};
}

/// Call context passed to server interceptors: method path, decoded metadata, monotonic deadline ns (0 = none),
/// and RPC kind ('unary, 'server-stream, 'client-stream, 'bidi).
struct GrpcCallInfo {
  std::string path;
  std::unordered_map<std::string, std::string> metadata;
  int64_t deadline_ns;
  AlSym kind;
};

[[nodiscard]] inline GrpcCallInfo make_grpccallinfo(std::string path, std::unordered_map<std::string, std::string> metadata, int64_t deadline_ns, AlSym kind) {
  return GrpcCallInfo{std::move(path), std::move(metadata), std::move(deadline_ns), std::move(kind)};
}

/// Result of a pre-call server interceptor: allow with updated metadata or reject immediately with status.
struct GrpcInterceptAllow {
  std::unordered_map<std::string, std::string> md;
};

struct GrpcInterceptDeny {
  int64_t status;
  std::string message;
  std::unordered_map<std::string, std::string> trailers;
};

using GrpcInterceptRes = std::variant<GrpcInterceptAllow, GrpcInterceptDeny>;

/// Pre-call server interceptor function with covariant effect variable !e.
using GrpcInterceptorOf = std::function<GrpcInterceptRes(GrpcCallInfo)>;

/// Nominal wrapper for one pre-call interceptor.
struct GrpcInterceptorM {
  GrpcInterceptorOf f;
};

[[nodiscard]] inline GrpcInterceptorM make_grpcinterceptorm(GrpcInterceptorOf f) {
  return GrpcInterceptorM{std::move(f)};
}

/// Post-call server interceptor receiving (info, status, message, trailers) and returning updated trailers.
using GrpcPostInterceptorOf = std::function<std::unordered_map<std::string, std::string>(GrpcCallInfo, int64_t, std::string, std::unordered_map<std::string, std::string>)>;

/// Nominal wrapper for one post-call interceptor.
struct GrpcPostInterceptorM {
  GrpcPostInterceptorOf f;
};

[[nodiscard]] inline GrpcPostInterceptorM make_grpcpostinterceptorm(GrpcPostInterceptorOf f) {
  return GrpcPostInterceptorM{std::move(f)};
}

/// Route tables keyed by "/<service>/<method>" plus ordered pre/post interceptor chains; covariant !e
/// publishes every handler and interceptor capability statically.
struct GrpcRoutesOf {
  std::unordered_map<std::string, GrpcUnaryM> unary;
  std::unordered_map<std::string, GrpcStreamM> stream;
  std::unordered_map<std::string, GrpcClientStreamM> client_stream;
  std::unordered_map<std::string, GrpcBidiM> bidi;
  std::vector<GrpcInterceptorM> interceptors;
  std::vector<GrpcPostInterceptorM> post_interceptors;
};

[[nodiscard]] inline GrpcRoutesOf make_grpcroutesof(std::unordered_map<std::string, GrpcUnaryM> unary, std::unordered_map<std::string, GrpcStreamM> stream, std::unordered_map<std::string, GrpcClientStreamM> client_stream, std::unordered_map<std::string, GrpcBidiM> bidi, std::vector<GrpcInterceptorM> interceptors, std::vector<GrpcPostInterceptorM> post_interceptors) {
  return GrpcRoutesOf{std::move(unary), std::move(stream), std::move(client_stream), std::move(bidi), std::move(interceptors), std::move(post_interceptors)};
}

/// Route table at the default ACR handler effects.
using GrpcRoutes = GrpcRoutesOf;

/// Outcome of a unary call (defined in lib/acr_grpc_stream.aln).
using GrpcResponse = gs::Grpcresponse;

/// Outcome of a streaming call (defined in lib/acr_grpc_stream.aln).
using GrpcStreamResponse = gs::Grpcstreamresponse;

/// Server bounds: message sizes (clamped to the 16 MiB framing limit), streams per connection, RPC
/// lifetime (0 = only grpc-timeout), acceptors (compatibility only), handshake timeout, and the idle
/// budget after which a connection with no progress is closed with GOAWAY. 256 connections per server.
struct GrpcServerOpts {
  int64_t max_recv;
  int64_t max_send;
  int64_t max_streams;
  int64_t max_handler_ms;
  int64_t acceptors;
  int64_t handshake_ms;
  int64_t idle_ms;
};

[[nodiscard]] inline GrpcServerOpts make_grpcserveropts(int64_t max_recv, int64_t max_send, int64_t max_streams, int64_t max_handler_ms, int64_t acceptors, int64_t handshake_ms, int64_t idle_ms) {
  return GrpcServerOpts{std::move(max_recv), std::move(max_send), std::move(max_streams), std::move(max_handler_ms), std::move(acceptors), std::move(handshake_ms), std::move(idle_ms)};
}

/// Connected gRPC client handle (defined in lib/acr_grpc_stream.aln).
using GrpcClient = gs::Grpcclient;

/// Running gRPC server handle.
struct GrpcServer {
  int64_t lfd;
  int64_t port;
  AlPid<gs::Gsmgrmsg> mgr;
};

[[nodiscard]] inline GrpcServer make_grpcserver(int64_t lfd, int64_t port, AlPid<gs::Gsmgrmsg> mgr) {
  return GrpcServer{std::move(lfd), std::move(port), std::move(mgr)};
}

/// Messages to a pooled handler watcher: run stream sid in a fresh handler actor, or cancel stream sid (0 stops
/// the watcher; a stale id is ignored).
struct GsWatchRun {
  int64_t sid;
  std::string path;
  std::string req;
  std::unordered_map<std::string, std::string> md;
  int64_t deadline;
};

struct GsWatchCancel {
  int64_t sid;
};

using GsWatchMsg = std::variant<GsWatchRun, GsWatchCancel>;

/// Messages handled by a server connection coordinator: frames and end-of-input from its reader,
/// streamed messages, client-stream pulls and final statuses from handler actors, idle reports, and stop.
struct GsInFrame {
  h2::H2frame frame;
  int64_t at_ns;
};

struct GsInEnd {
  int64_t code;
  std::string detail;
};

struct GsEmit {
  int64_t sid;
  std::string data;
  AlPid<AlBox<GsAck>> reply_to;
  int64_t token;
};

struct GsEmitCancel {
  int64_t sid;
  int64_t token;
};

struct GsPull {
  int64_t sid;
  AlPid<AlBox<GsAck>> reply_to;
  int64_t token;
};

struct GsPullCancel {
  int64_t sid;
  int64_t token;
};

struct GsFinish {
  int64_t sid;
  int64_t status;
  std::string message;
  std::string payload;
  bool unary;
  std::unordered_map<std::string, std::string> trailers;
};

struct GsWatchIdle {
  AlPid<GsWatchMsg> w;
};

struct GsStop {};

/// Acknowledgements to streaming handler emit and pull operations.
struct GsAckOk {
  int64_t token;
  bool ok;
};

struct GsPullRes {
  int64_t token;
  GrpcRecvItem item;
};

/// The coordinator admits just one frame at a time from the reader.
struct GsReadNext {};

using GsReadAck = std::variant<GsReadNext>;

/// Incremental segmented input, O(1) FIFO message queue, and pull waiter state for one stream.
struct GsInState {
  bool active;
  gs::Grpcinput buf;
  gs::Msgqueue msgs;
  std::optional<std::pair<int64_t, std::string>> err;
  std::optional<std::pair<AlPid<GsAck>, int64_t>> waiter;
};

[[nodiscard]] inline GsInState make_gsinstate(bool active, gs::Grpcinput buf, gs::Msgqueue msgs, std::optional<std::pair<int64_t, std::string>> err, std::optional<std::pair<AlPid<GsAck>, int64_t>> waiter) {
  return GsInState{std::move(active), std::move(buf), std::move(msgs), std::move(err), std::move(waiter)};
}

/// Per-stream server state: path, headers, chunks, windows, response queue, trailers, deadline, clen, and input.
struct GsStream {
  std::string path;
  std::unordered_map<std::string, std::string> headers;
  std::vector<std::string> chunks;
  int64_t recv_bytes;
  int64_t recv_win;
  int64_t unacked;
  bool remote_closed;
  std::optional<AlPid<GsWatchMsg>> watcher;
  int64_t send_win;
  bool resp_started;
  std::vector<std::string> out;
  int64_t out_off;
  int64_t out_bytes;
  std::optional<std::vector<std::pair<std::string, std::string>>> trailers;
  bool finished;
  std::optional<std::pair<AlPid<GsAck>, int64_t>> waiter;
  int64_t deadline;
  int64_t rx_at;
  int64_t clen;
  int64_t data_bytes;
  GsInState in;
};

[[nodiscard]] inline GsStream make_gsstream(std::string path, std::unordered_map<std::string, std::string> headers, std::vector<std::string> chunks, int64_t recv_bytes, int64_t recv_win, int64_t unacked, bool remote_closed, std::optional<AlPid<GsWatchMsg>> watcher, int64_t send_win, bool resp_started, std::vector<std::string> out, int64_t out_off, int64_t out_bytes, std::optional<std::vector<std::pair<std::string, std::string>>> trailers, bool finished, std::optional<std::pair<AlPid<GsAck>, int64_t>> waiter, int64_t deadline, int64_t rx_at, int64_t clen, int64_t data_bytes, GsInState in) {
  return GsStream{std::move(path), std::move(headers), std::move(chunks), std::move(recv_bytes), std::move(recv_win), std::move(unacked), std::move(remote_closed), std::move(watcher), std::move(send_win), std::move(resp_started), std::move(out), std::move(out_off), std::move(out_bytes), std::move(trailers), std::move(finished), std::move(waiter), std::move(deadline), std::move(rx_at), std::move(clen), std::move(data_bytes), std::move(in)};
}

/// Dispatch thunk of a running server: starts the method registered at path for one stream, as the entry of that
/// stream's fresh handler actor. Its !e publishes the handler capabilities, so no dispatch here is dynamic. It should
/// end by tail-calling grpc-dispatch-unary or grpc-dispatch-stream: work after the final status still holds an
/// in-flight handler slot, with no stream deadline left to cancel it. A top-level function is spawned directly, so no
/// closure is copied per call.
using GsDispatchOf = std::function<bool(AlPid<GsMsg>, int64_t, std::string, std::string, std::unordered_map<std::string, std::string>)>;

/// What a running server dispatches through: a caller-supplied thunk or a route table (use-routes
/// selects). Both publish their handlers' effects as the covariant !e, so no call here is dynamic.
struct GsDisp {
  GsDispatchOf thunk;
  GrpcRoutesOf routes;
  bool use_routes;
};

[[nodiscard]] inline GsDisp make_gsdisp(GsDispatchOf thunk, GrpcRoutesOf routes, bool use_routes) {
  return GsDisp{std::move(thunk), std::move(routes), std::move(use_routes)};
}

/// Server connection coordinator state threaded through its actor loop; wbuf holds wire bytes (newest
/// first), progress-at the last progress event, activity its count, rx-progress the body bytes since
/// the last unit, and watchers every live handler watcher (cancelled ones included) with the stream it runs (0 once
/// its stream finished); idle holds the watchers that reported their handler gone and may take a new stream.
struct GsConn {
  h2::H2transport tr;
  h2::Hpackctx dec;
  h2::Hpackctx enc;
  std::unordered_map<int64_t, GsStream> streams;
  int64_t last_sid;
  int64_t cont_sid;
  std::vector<std::string> cont_chunks;
  bool cont_es;
  int64_t conn_recv_win;
  int64_t conn_unacked;
  int64_t conn_send_win;
  int64_t peer_init_win;
  int64_t peer_max_frame;
  bool got_settings;
  bool goaway_in;
  std::vector<std::string> wbuf;
  int64_t wbytes;
  GsDisp routes_dispatch;
  std::unordered_map<std::string, int64_t> routes_paths;
  GrpcServerOpts opts;
  std::string peer_cert;
  int64_t preface_until;
  int64_t cont_at;
  int64_t progress_at;
  int64_t activity;
  int64_t rx_progress;
  int64_t buf_bytes;
  std::unordered_map<AlPid<GsWatchMsg>, int64_t> watchers;
  std::vector<AlPid<GsWatchMsg>> idle;
  gc::Gsflood flood;
};

[[nodiscard]] inline GsConn make_gsconn(h2::H2transport tr, h2::Hpackctx dec, h2::Hpackctx enc, std::unordered_map<int64_t, GsStream> streams, int64_t last_sid, int64_t cont_sid, std::vector<std::string> cont_chunks, bool cont_es, int64_t conn_recv_win, int64_t conn_unacked, int64_t conn_send_win, int64_t peer_init_win, int64_t peer_max_frame, bool got_settings, bool goaway_in, std::vector<std::string> wbuf, int64_t wbytes, GsDisp routes_dispatch, std::unordered_map<std::string, int64_t> routes_paths, GrpcServerOpts opts, std::string peer_cert, int64_t preface_until, int64_t cont_at, int64_t progress_at, int64_t activity, int64_t rx_progress, int64_t buf_bytes, std::unordered_map<AlPid<GsWatchMsg>, int64_t> watchers, std::vector<AlPid<GsWatchMsg>> idle, gc::Gsflood flood) {
  return GsConn{std::move(tr), std::move(dec), std::move(enc), std::move(streams), std::move(last_sid), std::move(cont_sid), std::move(cont_chunks), std::move(cont_es), std::move(conn_recv_win), std::move(conn_unacked), std::move(conn_send_win), std::move(peer_init_win), std::move(peer_max_frame), std::move(got_settings), std::move(goaway_in), std::move(wbuf), std::move(wbytes), std::move(routes_dispatch), std::move(routes_paths), std::move(opts), std::move(peer_cert), std::move(preface_until), std::move(cont_at), std::move(progress_at), std::move(activity), std::move(rx_progress), std::move(buf_bytes), std::move(watchers), std::move(idle), std::move(flood)};
}

/// Result of applying a SETTINGS payload: err is 0 or an HTTP/2 error code.
struct GsSet {
  int64_t err;
  GsConn st;
};

[[nodiscard]] inline GsSet make_gsset(int64_t err, GsConn st) {
  return GsSet{std::move(err), std::move(st)};
}

/// Result of one round-robin DATA drain pass.
struct GsPass {
  GsConn st;
  bool progressed;
};

[[nodiscard]] inline GsPass make_gspass(GsConn st, bool progressed) {
  return GsPass{std::move(st), std::move(progressed)};
}

/// Live connections: coordinator pid to its transport (closed by the manager if the coordinator crashes).
using GsConns = std::unordered_map<AlPid<GsMsg>, h2::H2transport>;

/// Server manager state: routes, bounds, live connections, and the count of acceptor loops (the h2c
/// accept loop or the TLS handshake pool) that have not reported done.
struct GsMgr {
  GsDisp routes_dispatch;
  std::unordered_map<std::string, int64_t> routes_paths;
  GrpcServerOpts opts;
  GsConns conns;
  int64_t loops;
};

[[nodiscard]] inline GsMgr make_gsmgr(GsDisp routes_dispatch, std::unordered_map<std::string, int64_t> routes_paths, GrpcServerOpts opts, GsConns conns, int64_t loops) {
  return GsMgr{std::move(routes_dispatch), std::move(routes_paths), std::move(opts), std::move(conns), std::move(loops)};
}

struct GrpcReply;
struct GrpcStatus;
struct GrpcUnaryM;
struct GrpcEmitter;
struct GrpcStreamM;
struct GrpcStream;
struct GrpcClientStreamM;
struct GrpcBidiM;
struct GrpcCallInfo;
struct GrpcInterceptorM;
struct GrpcPostInterceptorM;
struct GrpcRoutesOf;
struct GrpcServerOpts;
struct GrpcServer;
struct GsInState;
struct GsStream;
struct GsDisp;
struct GsConn;
struct GsSet;
struct GsPass;
struct GsMgr;
[[nodiscard]] GsConn gs_on_finish(GsConn st, int64_t sid, int64_t status, std::string message, std::string payload, bool unary, std::unordered_map<std::string, std::string> md);
[[nodiscard]] AlSym gs_watch_idle(AlPid<GsMsg> coord, GsDisp dispatch);
[[nodiscard]] AlPid<GsAck> gs_spawn_handler(AlPid<GsMsg> coord, GsDisp disp, int64_t sid, std::string path, std::string req, std::unordered_map<std::string, std::string> md, int64_t deadline);
[[nodiscard]] GsConn gs_bump(GsConn st);
[[nodiscard]] std::optional<GsConn> gs_on_data_stream(GsConn st, int64_t sid, GsStream s, std::string data, int64_t n, bool es, int64_t at_ns);
[[nodiscard]] bool gs_idle_sid_p(GsConn st, int64_t sid);
[[nodiscard]] bool gs_shutdown(GsConn st);
[[nodiscard]] bool gs_stop_idle(std::vector<AlPid<GsWatchMsg>> ws);
[[nodiscard]] std::optional<GsConn> gs_fatal(GsConn st, int64_t code, std::string detail);
[[nodiscard]] std::vector<AlPid<GsWatchMsg>> gs_without(std::vector<AlPid<GsWatchMsg>> ws, AlPid<GsWatchMsg> w, std::vector<AlPid<GsWatchMsg>> acc);

/// gRPC status 1: the call was cancelled (typically by the caller).
[[nodiscard]] int64_t grpc_cancelled() {
  return int64_t{1};
}

/// gRPC status 2: unknown error (also used for unmapped HTTP statuses and crashed handlers).
[[nodiscard]] int64_t grpc_unknown() {
  return int64_t{2};
}

/// gRPC status 3: the client supplied an invalid argument.
[[nodiscard]] int64_t grpc_invalid_argument() {
  return int64_t{3};
}

/// gRPC status 4: the deadline expired before the call completed.
[[nodiscard]] int64_t grpc_deadline_exceeded() {
  return int64_t{4};
}

/// gRPC status 5: a requested entity was not found.
[[nodiscard]] int64_t grpc_not_found() {
  return int64_t{5};
}

/// gRPC status 6: the entity the client tried to create already exists.
[[nodiscard]] int64_t grpc_already_exists() {
  return int64_t{6};
}

/// gRPC status 7: the caller lacks permission for the operation.
[[nodiscard]] int64_t grpc_permission_denied() {
  return int64_t{7};
}

/// gRPC status 8: a resource (such as the message size bound) was exhausted.
[[nodiscard]] int64_t grpc_resource_exhausted() {
  return int64_t{8};
}

/// gRPC status 9: the system is not in a state required for the operation.
[[nodiscard]] int64_t grpc_failed_precondition() {
  return int64_t{9};
}

/// gRPC status 10: the operation was aborted (concurrency conflict).
[[nodiscard]] int64_t grpc_aborted() {
  return int64_t{10};
}

/// gRPC status 11: the operation was attempted past the valid range.
[[nodiscard]] int64_t grpc_out_of_range() {
  return int64_t{11};
}

/// gRPC status 12: the method is not implemented or not registered.
[[nodiscard]] int64_t grpc_unimplemented() {
  return int64_t{12};
}

/// gRPC status 13: an internal invariant (including wire framing) was broken.
[[nodiscard]] int64_t grpc_internal() {
  return int64_t{13};
}

/// gRPC status 14: the service is unavailable (transport failure, refused stream, GOAWAY).
[[nodiscard]] int64_t grpc_unavailable() {
  return int64_t{14};
}

/// gRPC status 15: unrecoverable data loss or corruption.
[[nodiscard]] int64_t grpc_data_loss() {
  return int64_t{15};
}

/// gRPC status 16: the request lacks valid authentication credentials.
[[nodiscard]] int64_t grpc_unauthenticated() {
  return int64_t{16};
}

/// Canonical upper-case name of a gRPC status code, or "CODE_<n>" for codes outside 0..16.
[[nodiscard]] std::string grpc_status_name(int64_t code) {
  return gs::grpc_status_name_impl(code);
}

/// Status code for a lowercase symbol name ('ok .. 'unauthenticated), or -1 for unknown.
[[nodiscard]] int64_t grpc_code(AlSym name) {
  return gs::grpc_code_impl(name);
}

/// Ask a TLS transport writer to send a KeyUpdate (request-peer also asks the peer to rotate its keys).
[[nodiscard]] GrpcTlsCtl grpctlskeyupdate(bool request_peer) {
  return gt::grpctlskeyupdate(request_peer);
}

/// Construct a GrpcTlsLink (re-export wrapper).
[[nodiscard]] GrpcTlsLink make_grpctlslink(h2::H2transport tr, AlPid<GrpcTlsCtl> ctl, int64_t cipher, std::string alpn, std::string pc) {
  return gs::make_grpctlslink(tr, ctl, cipher, alpn, pc);
}

/// Transport of a GrpcTlsLink.
[[nodiscard]] h2::H2transport grpctlslink_transport(GrpcTlsLink l) {
  return gs::grpctlslink_transport(l);
}

/// Control pid of a GrpcTlsLink.
[[nodiscard]] AlPid<GrpcTlsCtl> grpctlslink_ctl(GrpcTlsLink l) {
  return gs::grpctlslink_ctl(l);
}

/// Negotiated TLS cipher suite of a GrpcTlsLink.
[[nodiscard]] int64_t grpctlslink_cipher(GrpcTlsLink l) {
  return gs::grpctlslink_cipher(l);
}

/// Negotiated ALPN protocol of a GrpcTlsLink.
[[nodiscard]] std::string grpctlslink_alpn(GrpcTlsLink l) {
  return gs::grpctlslink_alpn(l);
}

/// Peer DER certificate of a GrpcTlsLink.
[[nodiscard]] std::string grpctlslink_peer_cert(GrpcTlsLink l) {
  return gs::grpctlslink_peer_cert(l);
}

/// Construct a received message item.
[[nodiscard]] GrpcRecvItem grpcrecvmsg(std::string payload) {
  return gs::grpcrecvmsg(payload);
}

/// Construct an end-of-stream item.
[[nodiscard]] GrpcRecvItem grpcrecveof() {
  return gs::grpcrecveof();
}

/// Construct a stream receive error item.
[[nodiscard]] GrpcRecvItem grpcrecverr(int64_t code, std::string detail) {
  return gs::grpcrecverr(code, detail);
}

/// Transport of a GrpcStreamConn.
[[nodiscard]] h2::H2transport grpcstreamconn_transport(GrpcStreamConn c) {
  return gs::grpcstreamconn_transport(c);
}

/// TLS control handle of a GrpcStreamConn.
[[nodiscard]] std::optional<AlPid<GrpcTlsCtl>> grpcstreamconn_ctl(GrpcStreamConn c) {
  return gs::grpcstreamconn_ctl(c);
}

/// Authority string of a GrpcStreamConn.
[[nodiscard]] std::string grpcstreamconn_authority(GrpcStreamConn c) {
  return gs::grpcstreamconn_authority(c);
}

/// Negotiated TLS cipher of a GrpcStreamConn.
[[nodiscard]] int64_t grpcstreamconn_cipher(GrpcStreamConn c) {
  return gs::grpcstreamconn_cipher(c);
}

/// Negotiated ALPN protocol of a GrpcStreamConn.
[[nodiscard]] std::string grpcstreamconn_alpn(GrpcStreamConn c) {
  return gs::grpcstreamconn_alpn(c);
}

/// Peer DER certificate of a GrpcStreamConn.
[[nodiscard]] std::string grpcstreamconn_peer_cert(GrpcStreamConn c) {
  return gs::grpcstreamconn_peer_cert(c);
}

/// HTTP/2 stream ID of an open GrpcClientStream.
[[nodiscard]] int64_t grpcclientstream_sid(GrpcClientStream cs) {
  return gs::grpcclientstream_sid(cs);
}

/// Construct a GrpcResponse.
[[nodiscard]] GrpcResponse make_grpcresponse(int64_t status, std::string msg, std::string payload, std::unordered_map<std::string, std::string> hdrs, std::unordered_map<std::string, std::string> trl) {
  return gs::make_grpcresponse(status, msg, payload, hdrs, trl);
}

/// Status code of a GrpcResponse.
[[nodiscard]] int64_t grpcresponse_status(GrpcResponse r) {
  return gs::grpcresponse_status(r);
}

/// Decoded status message of a GrpcResponse.
[[nodiscard]] std::string grpcresponse_message(GrpcResponse r) {
  return gs::grpcresponse_message(r);
}

/// Payload bytes of a GrpcResponse.
[[nodiscard]] std::string grpcresponse_payload(GrpcResponse r) {
  return gs::grpcresponse_payload(r);
}

/// Response headers of a GrpcResponse.
[[nodiscard]] std::unordered_map<std::string, std::string> grpcresponse_headers(GrpcResponse r) {
  return gs::grpcresponse_headers(r);
}

/// Response trailers of a GrpcResponse.
[[nodiscard]] std::unordered_map<std::string, std::string> grpcresponse_trailers(GrpcResponse r) {
  return gs::grpcresponse_trailers(r);
}

/// Construct a GrpcStreamResponse.
[[nodiscard]] GrpcStreamResponse make_grpcstreamresponse(int64_t status, std::string msg, std::vector<std::string> msgs, std::unordered_map<std::string, std::string> hdrs, std::unordered_map<std::string, std::string> trl) {
  return gs::make_grpcstreamresponse(status, msg, msgs, hdrs, trl);
}

/// Status code of a GrpcStreamResponse.
[[nodiscard]] int64_t grpcstreamresponse_status(GrpcStreamResponse r) {
  return gs::grpcstreamresponse_status(r);
}

/// Decoded status message of a GrpcStreamResponse.
[[nodiscard]] std::string grpcstreamresponse_message(GrpcStreamResponse r) {
  return gs::grpcstreamresponse_message(r);
}

/// Received message payloads of a GrpcStreamResponse.
[[nodiscard]] std::vector<std::string> grpcstreamresponse_messages(GrpcStreamResponse r) {
  return gs::grpcstreamresponse_messages(r);
}

/// Response headers of a GrpcStreamResponse.
[[nodiscard]] std::unordered_map<std::string, std::string> grpcstreamresponse_headers(GrpcStreamResponse r) {
  return gs::grpcstreamresponse_headers(r);
}

/// Response trailers of a GrpcStreamResponse.
[[nodiscard]] std::unordered_map<std::string, std::string> grpcstreamresponse_trailers(GrpcStreamResponse r) {
  return gs::grpcstreamresponse_trailers(r);
}

/// Underlying H2Client of a GrpcClient.
[[nodiscard]] h2::H2client grpcclient_h2(GrpcClient c) {
  return gs::grpcclient_h2(c);
}

/// Underlying H2Transport of a GrpcClient.
[[nodiscard]] h2::H2transport grpcclient_transport(GrpcClient c) {
  return gs::grpcclient_transport(c);
}

/// TLS control handle of a GrpcClient.
[[nodiscard]] std::optional<AlPid<GrpcTlsCtl>> grpcclient_ctl(GrpcClient c) {
  return gs::grpcclient_ctl(c);
}

/// Authority string of a GrpcClient.
[[nodiscard]] std::string grpcclient_authority(GrpcClient c) {
  return gs::grpcclient_authority(c);
}

/// Negotiated TLS cipher of a GrpcClient.
[[nodiscard]] int64_t grpcclient_cipher(GrpcClient c) {
  return gs::grpcclient_cipher(c);
}

/// Negotiated ALPN protocol of a GrpcClient.
[[nodiscard]] std::string grpcclient_alpn(GrpcClient c) {
  return gs::grpcclient_alpn(c);
}

/// Peer DER certificate of a GrpcClient.
[[nodiscard]] std::string grpcclient_peer_cert(GrpcClient c) {
  return gs::grpcclient_peer_cert(c);
}

/// Percent-encode a status message for the grpc-message header.
[[nodiscard]] std::string grpc_pct_encode(std::string s) {
  return gc::grpc_pct_encode(s);
}

/// Decode a percent-encoded grpc-message value.
[[nodiscard]] std::string grpc_pct_decode(std::string s) {
  return gc::grpc_pct_decode(s);
}

/// Base64-encode binary metadata ("-bin" header values).
[[nodiscard]] std::string grpc_base64_encode(std::string s) {
  return gc::grpc_base64_encode(s);
}

/// Decode padded or unpadded Base64 (gRPC binary metadata); nil when malformed.
[[nodiscard]] std::optional<std::string> grpc_base64_decode(std::string s) {
  return gc::grpc_base64_decode(s);
}

/// Read all decoded occurrences of a binary metadata key, in wire order.
[[nodiscard]] std::vector<std::string> grpc_binary_metadata_values(std::unordered_map<std::string, std::string> md, std::string k) {
  return gc::grpc_binary_metadata_values(md, k);
}

/// Parse a grpc-timeout value into milliseconds; -1 when malformed.
[[nodiscard]] int64_t grpc_parse_timeout(std::string s) {
  return gc::grpc_parse_timeout(s);
}

/// Format a millisecond deadline as grpc-timeout ("250m", or whole seconds when too large).
[[nodiscard]] std::string grpc_format_timeout(int64_t ms) {
  return gc::grpc_format_timeout(ms);
}

/// Map a non-200 HTTP status to a gRPC code (gRPC HTTP-to-gRPC status mapping).
[[nodiscard]] int64_t grpc_http_status_to_code(int64_t status) {
  return gc::grpc_http_status_to_code(status);
}

/// Build a unary handler reply.
[[nodiscard]] GrpcReply grpc_reply_full(std::string payload, int64_t status, std::string message, std::unordered_map<std::string, std::string> trailers) {
  return make_grpcreply(payload, status, message, trailers);
}

/// Successful unary reply carrying payload and no custom trailers.
[[nodiscard]] GrpcReply grpc_ok(std::string payload) {
  return make_grpcreply(payload, int64_t{0}, "", AlMap{});
}

/// Failed unary reply (sent as a trailers-only response).
[[nodiscard]] GrpcReply grpc_error(int64_t status, std::string message) {
  return make_grpcreply("", status, message, AlMap{});
}

/// Successful final status for a server-streaming handler.
[[nodiscard]] GrpcStatus grpc_status_ok() {
  return make_grpcstatus(int64_t{0}, "", AlMap{});
}

/// Failed final status for a server-streaming handler.
[[nodiscard]] GrpcStatus grpc_status_error(int64_t status, std::string message) {
  return make_grpcstatus(status, message, AlMap{});
}

/// An empty route table. It is pure, so covariance widens it into whatever effects its methods use.
[[nodiscard]] GrpcRoutesOf grpc_new_routes() {
  const std::unordered_map<std::string, GrpcUnaryM> u = {};
  const std::unordered_map<std::string, GrpcStreamM> s = {};
  const std::unordered_map<std::string, GrpcClientStreamM> c = {};
  const std::unordered_map<std::string, GrpcBidiM> b = {};
  return make_grpcroutesof(u, s, c, b, nullptr, nullptr);
}

/// Build a route table from its unary and server-streaming method maps (back-compat constructor).
// effects: !e
[[nodiscard]] GrpcRoutesOf make_grpcroutes(std::unordered_map<std::string, GrpcUnaryM> unary, std::unordered_map<std::string, GrpcStreamM> stream) {
  const std::unordered_map<std::string, GrpcClientStreamM> c = {};
  const std::unordered_map<std::string, GrpcBidiM> b = {};
  return make_grpcroutesof(unary, stream, c, b, nullptr, nullptr);
}

/// Unary method map of a route table (back-compat accessor).
// effects: !e
[[nodiscard]] std::unordered_map<std::string, GrpcUnaryM> grpcroutes_unary(GrpcRoutesOf routes) {
  return routes.unary;
}

/// Server-streaming method map of a route table (back-compat accessor).
// effects: !e
[[nodiscard]] std::unordered_map<std::string, GrpcStreamM> grpcroutes_stream(GrpcRoutesOf routes) {
  return routes.stream;
}

/// Register a unary method under /<service>/<method> (replacing any method at that path).
// effects: !e
[[nodiscard]] GrpcRoutesOf grpc_route_unary(GrpcRoutesOf routes, std::string service, std::string method, GrpcUnaryFnOf f) {
  const auto path = al_cat("/", service, "/", method);
  return make_grpcroutesof(
    al_put(routes.unary, path, make_grpcunarym(f)),
    al_del(routes.stream, path),
    al_del(routes.client_stream, path),
    al_del(routes.bidi, path),
    routes.interceptors,
    routes.post_interceptors
  );
}

/// Register a server-streaming method under /<service>/<method> (replacing any method at that path).
// effects: !e
[[nodiscard]] GrpcRoutesOf grpc_route_stream(GrpcRoutesOf routes, std::string service, std::string method, GrpcStreamFnOf f) {
  const auto path = al_cat("/", service, "/", method);
  return make_grpcroutesof(
    al_del(routes.unary, path),
    al_put(routes.stream, path, make_grpcstreamm(f)),
    al_del(routes.client_stream, path),
    al_del(routes.bidi, path),
    routes.interceptors,
    routes.post_interceptors
  );
}

/// Register a client-streaming method under /<service>/<method> (replacing any method at that path).
// effects: !e
[[nodiscard]] GrpcRoutesOf grpc_route_client_stream(GrpcRoutesOf routes, std::string service, std::string method, GrpcClientStreamFnOf f) {
  const auto path = al_cat("/", service, "/", method);
  return make_grpcroutesof(
    al_del(routes.unary, path),
    al_del(routes.stream, path),
    al_put(routes.client_stream, path, make_grpcclientstreamm(f)),
    al_del(routes.bidi, path),
    routes.interceptors,
    routes.post_interceptors
  );
}

/// Register a bidirectional streaming method under /<service>/<method> (replacing any method at that path).
// effects: !e
[[nodiscard]] GrpcRoutesOf grpc_route_bidi(GrpcRoutesOf routes, std::string service, std::string method, GrpcBidiFnOf f) {
  const auto path = al_cat("/", service, "/", method);
  return make_grpcroutesof(
    al_del(routes.unary, path),
    al_del(routes.stream, path),
    al_del(routes.client_stream, path),
    al_put(routes.bidi, path, make_grpcbidim(f)),
    routes.interceptors,
    routes.post_interceptors
  );
}

/// Prepend a pre-call server interceptor to routes (outermost added runs first for all RPC kinds).
// effects: !e
[[nodiscard]] GrpcRoutesOf grpc_with_interceptor(GrpcRoutesOf routes, GrpcInterceptorOf ic) {
  return grpcroutesof_with_interceptors(
    routes,
    al_cons(make_grpcinterceptorm(ic), routes.interceptors)
  );
}

/// Prepend a post-call server interceptor to routes (runs after handler or denial for logging/trailers).
// effects: !e
[[nodiscard]] GrpcRoutesOf grpc_with_post_interceptor(GrpcRoutesOf routes, GrpcPostInterceptorOf ic) {
  return grpcroutesof_with_post_interceptors(
    routes,
    al_cons(make_grpcpostinterceptorm(ic), routes.post_interceptors)
  );
}

/// Add every key of a method map to a path-mode map (1 = buffered request, 2 = streaming input).
// local
[[nodiscard]] std::unordered_map<std::string, int64_t> path_set_add(std::vector<std::string> ks, int64_t mode, std::unordered_map<std::string, int64_t> acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    return path_set_add(al_tail(ks), mode, al_put(acc, al_head(ks), mode));
  }
}

/// Registered method paths of a route table with dispatch mode (1 = unary/server-stream, 2 = client-stream/bidi).
// local
// effects: !e
[[nodiscard]] std::unordered_map<std::string, int64_t> route_paths(GrpcRoutesOf routes) {
  return path_set_add(
    al_map_keys(routes.unary),
    int64_t{1},
    path_set_add(
      al_map_keys(routes.stream),
      int64_t{1},
      path_set_add(
        al_map_keys(routes.client_stream),
        int64_t{2},
        path_set_add(al_map_keys(routes.bidi), int64_t{2}, {})
      )
    )
  );
}

/// Convert a legacy bool path set to buffered-request mode entries.
// local
[[nodiscard]] std::unordered_map<std::string, int64_t> bool_paths_to_modes(std::unordered_map<std::string, bool> ps) {
  return path_set_add(al_map_keys(ps), int64_t{1}, {});
}

/// Default server bounds: 4 MiB messages, 100 streams, no extra handler limit, acceptors 4 (unused),
/// 10 s TLS handshakes, 15 s idle budget.
[[nodiscard]] GrpcServerOpts grpc_default_server_opts() {
  return make_grpcserveropts(
    int64_t{4194304},
    int64_t{4194304},
    int64_t{100},
    int64_t{0},
    int64_t{4},
    int64_t{10000},
    int64_t{15000}
  );
}

/// Largest gRPC message the 5-byte framing carries (16 MiB); max-recv and max-send are clamped to it.
[[nodiscard]] int64_t grpc_max_message() {
  return int64_t{16777216};
}

/// Clamp v into [lo, hi], replacing a non-positive value with dflt first.
// local
[[nodiscard]] int64_t clamp_opt(int64_t v, int64_t dflt, int64_t lo, int64_t hi) {
  const auto x = ((v > int64_t{0}) ? v : dflt);
  if (x < lo) {
    return lo;
  } else if (x > hi) {
    return hi;
  } else {
    return x;
  }
}

/// Normalize server bounds once at start: message limits within the framing limit, at least one
/// stream, acceptors within 1..256, and positive handshake and idle budgets.
// local
[[nodiscard]] GrpcServerOpts gs_norm_opts(GrpcServerOpts o) {
  return make_grpcserveropts(
    clamp_opt(o.max_recv, int64_t{4194304}, int64_t{1}, grpc_max_message()),
    clamp_opt(o.max_send, int64_t{4194304}, int64_t{1}, grpc_max_message()),
    clamp_opt(o.max_streams, int64_t{100}, int64_t{1}, int64_t{2147483647}),
    al_if((o.max_handler_ms > int64_t{0}), [&]() { return gc::imin(o.max_handler_ms, int64_t{1000000000}); }, [&]() { return int64_t{0}; }),
    clamp_opt(o.acceptors, int64_t{4}, int64_t{1}, int64_t{256}),
    clamp_opt(o.handshake_ms, int64_t{10000}, int64_t{1}, int64_t{86400000}),
    clamp_opt(o.idle_ms, int64_t{15000}, int64_t{1}, int64_t{86400000})
  );
}

/// Consume an h2 TLS state through the one-shot handoff; nil on ALPN mismatch.
// effects: (!io !actors !try)
[[nodiscard]] std::optional<h2::H2transport> grpc_h2_tls_transport(tls::Tlsconnection conn) {
  return gs::grpc_h2_tls_transport(conn);
}

/// Accept one TLS 1.3 connection on listener lfd with ALPN forced to "h2".
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<GrpcTlsLink> grpc_h2_start_tls(int64_t lfd, std::string cert_der, std::string key, std::unordered_map<AlSym, std::string> opts) {
  return gs::grpc_h2_start_tls(lfd, cert_der, key, opts);
}

/// Connect TLS 1.3 to host:port offering only ALPN "h2".
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<GrpcTlsLink> grpc_h2_connect_tls(std::string host, int64_t port, std::string sni, std::unordered_map<AlSym, std::string> opts) {
  return gs::grpc_h2_connect_tls(host, port, sni, opts);
}

/// Ask a TLS link's writer to send a KeyUpdate.
// effects: !actors
[[nodiscard]] bool grpc_h2_tls_rekey(AlPid<GrpcTlsCtl> ctl, bool request_peer) {
  return al_truthy(gs::grpc_h2_tls_rekey(ctl, request_peer));
}

/// Decode frames, preserving the stream ID of a zero WINDOW_UPDATE for scoped validation.
// local
[[nodiscard]] h2::H2framedecoderes gs_decode_frame(std::string buf) {
  return gs::gs_decode_frame_impl(buf);
}

/// If a mailbox cannot take the terminal message, kill the coordinator so the manager's monitor closes
/// the transport exactly once (avoiding double-close on raw TCP fds).
// local
// effects: (!actors !try)
[[nodiscard]] AlSym gs_reader_abort(AlPid<GsMsg> coord) {
  (void)(sup::exit_actor(coord, al_sym("kill")));
  return al_sym("coord-unavailable");
}

/// Forward EOF or a protocol error, with an out-of-band teardown on mailbox failure.
// local
// effects: (!actors !try)
[[nodiscard]] AlSym gs_reader_end(AlPid<GsMsg> coord, int64_t code, std::string detail) {
  if (al_truthy(gt::grpc_send(coord, GsInEnd{code, detail}))) {
    return al_sym("input-ended");
  } else {
    return gs_reader_abort(coord);
  }
}

/// Deliver one frame at a time, aborting when the coordinator cannot keep up.
// local
// effects: (!io !actors !try)
[[nodiscard]] AlSym gs_reader_loop(h2::H2transport tr, std::string buf, AlPid<GsMsg> coord) {
  const auto xar_m = gs_decode_frame(buf);
  if (false) {
    if (!(al_truthy(gt::grpc_send(coord, GsInFrame{frame, net::acr_monotonic_ns()})))) {
      return gs_reader_abort(coord);
    } else {
      const auto xar_msg = al_recv_timeout(int64_t{20000}); // recv-match
      if (al_is_null(xar_msg)) {
        return gs_reader_abort(coord);
      } else {
        const auto xar_m_2 = al_at_c<1>(xar_msg);
        if (const auto* xar_v = al_get_if<GsReadNext>(xar_m_2)) {
          (void)xar_v;
          return gs_reader_loop(tr, rest, coord);
        }
        if (al_is_pair(xar_m_2) &&
          al_eq(al_head(xar_m_2), al_sym("down")) &&
          (al_is_pair(al_tail(xar_m_2)) &&
            (al_is_pair(al_tail(al_tail(xar_m_2))) && al_is_null(al_tail(al_tail(al_tail(xar_m_2))))))) {
          const auto p = al_head(al_tail(xar_m_2));
          if (al_equal(p, coord)) {
            return al_sym("coord-down");
          }
        }
        return {};
      }
    }
  }
  if (false) {
    return gs_reader_end(coord, code, detail);
  }
  if (false) {
    const auto chunk = gt::tr_read(tr, int64_t{65536});
    if (al_is_null(chunk) || (al_len(chunk) == int64_t{0})) {
      return gs_reader_end(coord, int64_t{0}, "eof");
    } else {
      return gs_reader_loop(tr, al_cat(buf, chunk), coord);
    }
  }
  return {};
}

/// Read and verify the 24-byte client connection preface, failing fast on the first mismatching byte.
// local
// effects: (!io !actors !try)
[[nodiscard]] AlSym gs_reader_preface(h2::H2transport tr, std::string buf, AlPid<GsMsg> coord) {
  const auto pre = h2::acr_h2_preface();
  const auto n = gc::imin(al_len(buf), int64_t{24});
  if (!(al_equal(al_sub(buf, int64_t{0}, n), al_sub(pre, int64_t{0}, n)))) {
    return gs_reader_end(coord, int64_t{1}, "invalid connection preface");
  } else if (al_len(buf) >= int64_t{24}) {
    return gs_reader_loop(tr, al_sub(buf, int64_t{24}, al_len(buf)), coord);
  } else {
    const auto chunk = gt::tr_read(tr, int64_t{65536});
    if (al_is_null(chunk) || (al_len(chunk) == int64_t{0})) {
      return gs_reader_end(coord, int64_t{0}, "eof");
    } else {
      return gs_reader_preface(tr, al_cat(buf, chunk), coord);
    }
  }
}

/// Per-stream initial receive window advertised in our SETTINGS.
// local
[[nodiscard]] int64_t gs_stream_window() {
  return int64_t{1048576};
}

/// Connection receive window after our initial WINDOW_UPDATE.
// local
[[nodiscard]] int64_t gs_conn_window() {
  return int64_t{16777216};
}

/// Queued response bytes above which a streaming handler's emit waits for the peer.
// local
[[nodiscard]] int64_t gs_emit_bound() {
  return int64_t{1048576};
}

/// Append wire bytes to the connection's output buffer.
// local
// effects: !e
[[nodiscard]] GsConn gs_push(GsConn st, std::string wire) {
  return gsconn_with_wbytes(
    gsconn_with_wbuf(st, al_cons(wire, st.wbuf)),
    al_fx_add(st.wbytes, al_len(wire))
  );
}

/// HPACK-encode pairs (advancing the encoder state in wire order) and queue the header frames.
// local
// effects: !e
[[nodiscard]] GsConn gs_emit_headers(GsConn st, int64_t sid, std::vector<std::pair<std::string, std::string>> pairs, bool es) {
  const auto enc = h2::acr_h2_hpack_encode(st.enc, pairs, true);
  return gs_push(
    gsconn_with_enc(st, al_tail(enc)),
    gc::header_frames(sid, al_head(enc), int64_t{0}, st.peer_max_frame, es, true, nullptr)
  );
}

/// Tell a waiting streaming handler whether its emit succeeded.
// local
// effects: !actors
[[nodiscard]] bool gs_ack(std::optional<std::pair<AlPid<GsAck>, int64_t>> w, bool ok) {
  if (al_is_null(w)) {
    (void)(nullptr);
  } else {
    (void)(al_send(al_head(w), GsAckOk{al_tail(w), ok}));
  }
  return true;
}

/// Reply to a waiting streaming-input pull waiter.
// local
// effects: !actors
[[nodiscard]] bool gs_ack_pull(std::optional<std::pair<AlPid<GsAck>, int64_t>> w, GrpcRecvItem item) {
  if (al_is_null(w)) {
    (void)(nullptr);
  } else {
    (void)(al_send(al_head(w), GsPullRes{al_tail(w), item}));
  }
  return true;
}

/// Forget stream sid: cancel its handler watcher, release buffered request bytes, and wake waiters.
// local
// effects: (!actors !e)
[[nodiscard]] GsConn gs_drop(GsConn st, int64_t sid) {
  const auto ss = st.streams;
  if (!(al_has(ss, sid))) {
    return st;
  } else {
    const auto s = al_get(ss, sid);
    const auto w = s.watcher;
    const auto nbuf = gs::grpc_buf_sub(st.buf_bytes, s.recv_bytes);
    if (al_is_null(w)) {
      (void)(nullptr);
    } else {
      (void)(al_send(w, GsWatchCancel{sid}));
    }
    (void)(gs_ack(s.waiter, false));
    (void)(gs_ack_pull(s.in.waiter, gs::grpcrecverr(int64_t{1}, "stream cancelled")));
    return gsconn_with_buf_bytes(gsconn_with_streams(st, al_del(ss, sid)), nbuf);
  }
}

/// Reset stream sid with err-code and forget it.
// local
// effects: (!actors !e)
[[nodiscard]] GsConn gs_reset(GsConn st, int64_t sid, int64_t err_code) {
  return gs_drop(gs_push(st, h2::acr_h2_frame_rst_stream(sid, err_code)), sid);
}

/// Reset stream sid while counting against the rapid-reset / MadeYouReset flood budget (GOAWAY ENHANCE_YOUR_CALM).
// local
// effects: (!io !actors !try !e)
[[nodiscard]] std::optional<GsConn> gs_reset_checked(GsConn st, int64_t sid, int64_t err_code) {
  const auto fl = gc::gs_flood_reset(st.flood);
  if (al_is_null(fl)) {
    return gs_fatal(st, int64_t{11}, "rapid reset flood");
  } else {
    return gs_reset(gsconn_with_flood(st, fl), sid, err_code);
  }
}

/// Send an HTTP-level error response (no gRPC status) and end the stream.
// local
// effects: !e
[[nodiscard]] GsConn gs_http_error(GsConn st, int64_t sid, int64_t status) {
  return gs_emit_headers(
    st,
    sid,
    std::vector<std::pair<std::string, std::string>>{
      al_cons(":status", al_str(status)),
      al_cons("content-type", "text/plain"),
    },
    true
  );
}

/// Send a trailers-only gRPC response (HEADERS with :status 200, grpc-status and END_STREAM).
// local
// effects: !e
[[nodiscard]] GsConn gs_trailers_only(GsConn st, int64_t sid, int64_t status, std::string message, std::unordered_map<std::string, std::string> md) {
  return gs_emit_headers(
    st,
    sid,
    al_append(gc::resp_pairs(), gc::status_pairs(status, message, md)),
    true
  );
}

/// Reject a new stream before its body: answer with a trailers-only status, and when the client is
/// still sending, reset with NO_ERROR so it stops (the stream is then forgotten).
// local
// effects: (!actors !e)
[[nodiscard]] GsConn gs_reject(GsConn st, int64_t sid, bool es, int64_t status, std::string message) {
  const auto st1 = gs_trailers_only(st, sid, status, message, {});
  return gs_drop(
    al_if(es, [&]() { return st1; }, [&]() { return gs_push(st1, h2::acr_h2_frame_rst_stream(sid, int64_t{0})); }),
    sid
  );
}

/// Reject with an HTTP status (405, 415) in the same way.
// local
// effects: (!actors !e)
[[nodiscard]] GsConn gs_reject_http(GsConn st, int64_t sid, bool es, int64_t status) {
  const auto st1 = gs_http_error(st, sid, status);
  return gs_drop(
    al_if(es, [&]() { return st1; }, [&]() { return gs_push(st1, h2::acr_h2_frame_rst_stream(sid, int64_t{0})); }),
    sid
  );
}

/// Store an updated stream record.
// local
// effects: !e
[[nodiscard]] GsConn gs_put(GsConn st, int64_t sid, GsStream s) {
  return gsconn_with_streams(st, al_put(st.streams, sid, s));
}

/// Largest DATA payload sent per frame, whatever SETTINGS_MAX_FRAME_SIZE the peer allows, so one frame
/// can never overshoot the per-iteration drain cap.
// local
[[nodiscard]] int64_t gs_data_frame_max() {
  return int64_t{16384};
}

/// Send one DATA frame for stream s when windows allow, returning the updated connection and stream.
// local
// effects: !e
[[nodiscard]] GsPass gs_send_one(GsConn st, int64_t sid, GsStream s) {
  const auto out = s.out;
  if (al_is_null(out)) {
    return make_gspass(st, nullptr);
  } else {
    const auto head = al_head(out);
    const auto off = s.out_off;
    const auto rem = al_fx_sub(al_len(head), off);
    const auto avail = gc::imin(
      gc::imin(st.conn_send_win, s.send_win),
      gc::imin(gc::imin(st.peer_max_frame, gs_data_frame_max()), rem)
    );
    if (avail <= int64_t{0}) {
      return make_gspass(st, nullptr);
    } else {
      const auto noff = al_fx_add(off, avail);
      const auto done = (noff >= al_len(head));
      const auto s1 = gsstream_with_out_bytes(
        gsstream_with_out_off(
          gsstream_with_out(
            gsstream_with_send_win(s, al_fx_sub(s.send_win, avail)),
            al_if(al_truthy(done), [&]() { return al_tail(out); }, [&]() { return out; })
          ),
          al_if(al_truthy(done), [&]() { return int64_t{0}; }, [&]() { return noff; })
        ),
        al_fx_sub(s.out_bytes, avail)
      );
      const auto st1 = gs_push(
        gs_bump(gsconn_with_conn_send_win(st, al_fx_sub(st.conn_send_win, avail))),
        h2::acr_h2_encode_frame(int64_t{0}, int64_t{0}, sid, al_sub(head, off, noff))
      );
      return make_gspass(gs_put(st1, sid, s1), true);
    }
  }
}

/// After DATA progress: release an emit waiter below the bound, and once all bytes are out send
/// the pending trailers with END_STREAM (plus RST_STREAM NO_ERROR if client still sending) and drop.
// local
// effects: (!actors !e)
[[nodiscard]] GsConn gs_stream_tail(GsConn st, int64_t sid) {
  const auto ss = st.streams;
  if (!(al_has(ss, sid))) {
    return st;
  } else {
    const auto s = al_get(ss, sid);
    const auto w = s.waiter;
    const auto trl = s.trailers;
    if (al_is_null(s.out) && (!al_is_null(trl))) {
      (void)(gs_ack(w, true));
      const auto st1 = al_if(al_is_null(w), [&]() { return st; }, [&]() { return gs_put(st, sid, gsstream_with_waiter(s, nullptr)); });
      const auto st2 = gs_emit_headers(st1, sid, trl, true);
      return gs_drop(
        al_if(al_truthy(s.remote_closed), [&]() { return st2; }, [&]() { return gs_push(st2, h2::acr_h2_frame_rst_stream(sid, int64_t{0})); }),
        sid
      );
    } else if ((!al_is_null(w)) && (s.out_bytes < gs_emit_bound())) {
      (void)(gs_ack(w, true));
      return gs_put(st, sid, gsstream_with_waiter(s, nullptr));
    } else {
      return st;
    }
  }
}

/// One round-robin pass sending at most one DATA frame per stream in sids.
// local
// effects: (!actors !e)
[[nodiscard]] GsPass gs_drain_pass(GsConn st, std::vector<int64_t> sids, bool progressed) {
  if (al_list_empty(sids)) {
    return make_gspass(st, progressed);
  } else {
    const auto sid = al_head(sids);
    const auto s = al_map_get_or(st.streams, sid, nullptr);
    if (al_is_null(s) || (al_is_null(s.out) && al_is_null(s.trailers) && al_is_null(s.waiter))) {
      return gs_drain_pass(st, al_tail(sids), progressed);
    } else {
      const auto r = gs_send_one(st, sid, s);
      const auto st1 = gs_stream_tail(r.st, sid);
      return gs_drain_pass(st1, al_tail(sids), (progressed || al_truthy(r.progressed)));
    }
  }
}

/// Most response DATA bytes queued by one drain, so the coordinator returns to its loop (deadlines,
/// resets, window updates) between socket writes to a slow reader.
// local
[[nodiscard]] int64_t gs_drain_cap() {
  return int64_t{1048576};
}

/// Drain passes until nothing progresses or gs-drain-cap bytes left the connection window since win0.
// local
// effects: (!actors !e)
[[nodiscard]] GsConn gs_drain_from(GsConn st, int64_t win0) {
  const auto r = gs_drain_pass(st, al_map_keys(st.streams), false);
  if (al_truthy(r.progressed) && (al_fx_sub(win0, r.st.conn_send_win) < gs_drain_cap())) {
    return gs_drain_from(r.st, win0);
  } else {
    return r.st;
  }
}

/// Send queued DATA round-robin until everything is out, the windows block, or the drain cap is hit.
// local
// effects: (!actors !e)
[[nodiscard]] GsConn gs_drain(GsConn st) {
  return gs_drain_from(st, st.conn_send_win);
}

/// True when some stream still has queued DATA the current windows allow sending.
// local
// effects: !e
[[nodiscard]] bool gs_sendable_p(GsConn st, std::vector<int64_t> ks) {
  if (al_list_empty(ks) || (st.conn_send_win <= int64_t{0})) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto s = al_get(st.streams, al_head(ks));
    return ((!al_is_null(s.out)) && (s.send_win > int64_t{0}));
  }())) {
    return true;
  } else {
    return gs_sendable_p(st, al_tail(ks));
  }
}

/// Queue one encoded gRPC message on stream sid, sending the response HEADERS first if needed.
// local
// effects: !e
[[nodiscard]] GsConn gs_queue_msg(GsConn st, int64_t sid, GsStream s, std::string wire) {
  const auto st1 = al_if(al_truthy(s.resp_started), [&]() { return st; }, [&]() { return gs_emit_headers(st, sid, gc::resp_pairs(), false); });
  const auto s1 = gsstream_with_out_bytes(
    gsstream_with_out(gsstream_with_resp_started(s, true), al_append(s.out, al_list(wire))),
    al_fx_add(s.out_bytes, al_len(wire))
  );
  return gs_put(st1, sid, s1);
}

/// Handle a streamed message from a server-streaming handler.
// local
// effects: (!actors !e)
[[nodiscard]] GsConn gs_on_emit(GsConn st, int64_t sid, std::string data, AlPid<GsAck> reply_to, int64_t token) {
  const auto ss = st.streams;
  const auto waiter = al_cons(reply_to, token);
  if ((!(al_has(ss, sid))) ||
    al_truthy((al_get(ss, sid)).finished) ||
    (!(al_is_null((al_get(ss, sid)).waiter)))) {
    (void)(gs_ack(waiter, false));
    return st;
  } else if (al_len(data) > st.opts.max_send) {
    (void)(gs_ack(waiter, false));
    return gs_on_finish(
      st,
      sid,
      int64_t{8},
      "response message exceeds max send message size",
      "",
      false,
      {}
    );
  } else {
    (void)(pb::grpc_encode_frame(nullptr, data));
    if (false) {
      (void)(gs_ack(waiter, false));
      return gs_on_finish(
        st,
        sid,
        int64_t{8},
        "response message exceeds gRPC framing limit",
        "",
        false,
        {}
      );
    }
    if (false) {
      const auto st1 = gs_queue_msg(st, sid, al_narrow<GsStream>(al_get(ss, sid)), wire);
      const auto s1 = al_get(st1.streams, sid);
      const auto st2 = gs_put(st1, sid, gsstream_with_waiter(s1, waiter));
      return gs_drain(st2);
    }
    return {};
  }
}

/// Handle a handler's final status: the first one wins; unary success sends HEADERS + DATA + trailers,
/// and any status before response headers becomes a trailers-only response.
// local
// effects: (!actors !e)
[[nodiscard]] GsConn gs_on_finish(GsConn st, int64_t sid, int64_t status, std::string message, std::string payload, bool unary, std::unordered_map<std::string, std::string> md) {
  const auto ss = st.streams;
  if ((!(al_has(ss, sid))) || al_truthy((al_get(ss, sid)).finished)) {
    return st;
  } else {
    const auto too_big = al_and(
      unary,
      [&]() -> AlVal {
        return ((status == int64_t{0}) && (al_len(payload) > st.opts.max_send));
      }
    );
    const auto framed = [&]() -> AlVal {
      if (unary && (status == int64_t{0}) && (!al_truthy(too_big))) {
        (void)(pb::grpc_encode_frame(nullptr, payload));
        if (false) {
          return w;
        }
        if (false) {
          return nullptr;
        }
        return nullptr;
      } else {
        return "";
      }
    }();
    const auto status1 = ((al_truthy(too_big) || al_is_null(framed)) ? int64_t{8} : status);
    const auto message1 = [&]() -> AlVal {
      if (al_truthy(too_big)) {
        return "response exceeds max send message size";
      } else if (al_is_null(framed)) {
        return "response exceeds gRPC framing limit";
      } else {
        return message;
      }
    }();
    const auto wire = al_if(al_is_null(framed), [&]() { return ""; }, [&]() { return framed; });
    const auto st1 = gs_bump(al_if((al_len(wire) > int64_t{0}), [&]() { return gs_queue_msg(st, sid, al_narrow<GsStream>(al_get(ss, sid)), wire); }, [&]() { return st; }));
    const auto s1 = al_get(st1.streams, sid);
    if ((!al_truthy(s1.resp_started)) && al_is_null(s1.out)) {
      const auto st2 = gs_trailers_only(st1, sid, status1, message1, md);
      return gs_drop(
        al_if(al_truthy(s1.remote_closed), [&]() { return st2; }, [&]() { return gs_push(st2, h2::acr_h2_frame_rst_stream(sid, int64_t{0})); }),
        sid
      );
    } else {
      const auto in1 = s1.in;
      const auto nbuf = gs::grpc_buf_sub(st1.buf_bytes, s1.recv_bytes);
      const auto s2 = gsstream_with_recv_bytes(
        gsstream_with_in(
          gsstream_with_finished(
            gsstream_with_trailers(s1, gc::status_pairs(status1, message1, md)),
            true
          ),
          make_gsinstate(in1.active, gs::grpc_input_empty(), gs::mq_empty(), nullptr, nullptr)
        ),
        int64_t{0}
      );
      (void)(gs_ack_pull(in1.waiter, gs::grpcrecverr(int64_t{1}, "stream closed")));
      return gs_drain(gs_put(gsconn_with_buf_bytes(st1, nbuf), sid, s2));
    }
  }
}

/// Credit stream receive window based solely on complete unconsumed queued messages (excluding the
/// in-progress frame in buf so large single messages up to max-recv never deadlock), charging
/// 64 B per-message overhead and enforcing mq-max-queued-msgs against zero-length message DoS.
// local
// effects: !e
[[nodiscard]] GsConn gs_credit_stream_in(GsConn st, int64_t sid) {
  const auto ss = st.streams;
  if (!(al_has(ss, sid))) {
    return st;
  } else {
    const auto s = al_get(ss, sid);
    const auto in = s.in;
    const auto un = s.unacked;
    const auto mq = in.msgs;
    if ((!al_truthy(s.remote_closed)) &&
      (un >= al_fx_div(gs_stream_window(), int64_t{4})) &&
      (gs::mq_pressure_bytes(mq) < al_fx_div(gs_stream_window(), int64_t{2})) &&
      (gs::msgqueue_count(mq) < gs::mq_max_queued_msgs())) {
      const auto s1 = gsstream_with_unacked(gsstream_with_recv_win(s, al_fx_add(s.recv_win, un)), int64_t{0});
      return gs_push(gs_put(st, sid, s1), h2::acr_h2_frame_window_update(sid, un));
    } else {
      return st;
    }
  }
}

/// Handle GsPull from a client-streaming or bidi handler: pop buffered message in O(1), return EOF/error, or park.
// local
// effects: (!actors !e)
[[nodiscard]] GsConn gs_on_pull(GsConn st, int64_t sid, AlPid<GsAck> reply_to, int64_t token) {
  const auto ss = st.streams;
  const auto w = al_cons(reply_to, token);
  if ((!(al_has(ss, sid))) || al_truthy((al_get(ss, sid)).finished)) {
    (void)(gs_ack_pull(w, gs::grpcrecverr(int64_t{1}, "stream closed")));
    return st;
  } else {
    const auto s = al_get(ss, sid);
    const auto in = s.in;
    const auto mq = in.msgs;
    const auto err = in.err;
    if (!al_truthy(gs::mq_empty_p(mq))) {
      const auto pr = gs::mq_pop(mq);
      const auto m = al_head(pr);
      const auto new_held = gs::grpc_in_buffered(in.buf, al_tail(pr));
      const auto nbuf = al_fx_add(gs::grpc_buf_sub(st.buf_bytes, s.recv_bytes), new_held);
      if (!al_is_null(m)) {
        (void)(gs_ack_pull(w, gs::grpcrecvmsg(m)));
      }
      return gs_credit_stream_in(
        gs_put(
          gsconn_with_buf_bytes(st, nbuf),
          sid,
          gsstream_with_recv_bytes(
            gsstream_with_in(s, gsinstate_with_msgs(in, al_tail(pr))),
            new_held
          )
        ),
        sid
      );
    } else if (!al_is_null(err)) {
      (void)(gs_ack_pull(w, gs::grpcrecverr(al_head(err), al_tail(err))));
      return st;
    } else if (al_truthy(s.remote_closed)) {
      (void)(gs_ack_pull(w, gs::grpcrecveof()));
      return st;
    } else {
      if (!al_is_null(in.waiter)) {
        (void)(gs_ack_pull(in.waiter, gs::grpcrecverr(int64_t{1}, "superseded recv")));
      }
      return gs_put(st, sid, gsstream_with_in(s, gsinstate_with_waiter(in, w)));
    }
  }
}

/// Retract a timed-out pull waiter on stream sid without closing the stream.
// local
// effects: !e
[[nodiscard]] GsConn gs_cancel_pull(GsConn st, int64_t sid, int64_t token) {
  const auto s = al_map_get_or(st.streams, sid, nullptr);
  if (al_is_null(s)) {
    return st;
  } else {
    const auto in = s.in;
    const auto w = in.waiter;
    if ((!al_is_null(w)) && (al_tail(w) == token)) {
      return gs_put(st, sid, gsstream_with_in(s, gsinstate_with_waiter(in, nullptr)));
    } else {
      return st;
    }
  }
}

/// Run a unary handler in its actor and report its final status and payload.
// local
// effects: (!io !actors !e)
[[nodiscard]] bool gs_run_unary(AlPid<GsMsg> coord, int64_t sid, std::function<GrpcReply(std::string, std::unordered_map<std::string, std::string>)> f, std::string req, std::unordered_map<std::string, std::string> md) {
  const auto r = f(req, md);
  (void)(al_send(coord, GsFinish{sid, r.status, r.message, r.payload, true, r.trailers}));
  return true;
}

/// Run a server-streaming handler in its actor with a synchronous emit, then report its final status.
// local
// effects: (!io !actors !e)
[[nodiscard]] bool gs_run_stream(AlPid<GsMsg> coord, int64_t sid, std::function<GrpcStatus(std::string, std::unordered_map<std::string, std::string>, GrpcEmitter)> f, std::string req, std::unordered_map<std::string, std::string> md) {
  const AlPid<GsAck> me = al_self();
  const auto r = f(req, md, make_grpcemitter(coord, sid, me));
  (void)(al_send(coord, GsFinish{sid, r.status, r.message, "", false, r.trailers}));
  return true;
}

/// Run a typed unary handler for stream sid, for a GsDispatchOf thunk: !e publishes the handler's
/// capabilities, so a typed server dispatches its methods with no dynamic call at all.
// effects: (!io !actors !e)
[[nodiscard]] bool grpc_dispatch_unary(AlPid<GsMsg> coord, int64_t sid, std::function<GrpcReply(std::string, std::unordered_map<std::string, std::string>)> f, std::string req, std::unordered_map<std::string, std::string> md) {
  return gs_run_unary(coord, sid, f, req, md);
}

/// Run a typed server-streaming handler for stream sid, for a GsDispatchOf thunk.
// effects: (!io !actors !e)
[[nodiscard]] bool grpc_dispatch_stream(AlPid<GsMsg> coord, int64_t sid, std::function<GrpcStatus(std::string, std::unordered_map<std::string, std::string>, GrpcEmitter)> f, std::string req, std::unordered_map<std::string, std::string> md) {
  return gs_run_stream(coord, sid, f, req, md);
}

/// Discard acknowledgements from earlier emits without extending the current wait.
// local
// effects: (!io !actors)
[[nodiscard]] bool gs_await_emit(AlPid<GsMsg> coord, int64_t sid, int64_t token, int64_t until) {
  const auto left = gc::ms_until(until, net::acr_monotonic_ns());
  if (left == int64_t{0}) {
    (void)(al_send(coord, GsEmitCancel{sid, token}));
    return false;
  } else {
    const auto xar_msg = al_recv_timeout(left); // recv-match
    if (al_is_null(xar_msg)) {
      (void)(al_send(coord, GsEmitCancel{sid, token}));
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<GsAckOk>(xar_m)) {
        const auto tok = xar_v->token;
        const auto ok = xar_v->ok;
        if (tok == token) {
          return al_truthy(ok);
        }
      }
      if (const auto* xar_v = al_get_if<GsAckOk>(xar_m)) {
        (void)xar_v;
        return gs_await_emit(coord, sid, token, until);
      }
      return false;
    }
  }
}

/// Wait for this emit only. Timeout retracts its waiter by terminating the stream if still pending.
// effects: (!io !actors)
[[nodiscard]] bool grpc_emit(GrpcEmitter em, std::string msg) {
  const auto coord = em.coord;
  const auto sid = em.sid;
  const auto token = net::acr_monotonic_ns();
  (void)(al_send(coord, GsEmit{sid, msg, em.me, token}));
  return gs_await_emit(coord, sid, token, al_fx_add(token, int64_t{60000000000LL}));
}

/// Send one framed response message from a bidirectional streaming handler; nil on client-stream or failure.
// effects: (!io !actors)
[[nodiscard]] bool grpc_stream_send(GrpcStream strm, std::string msg) {
  if (!al_truthy(strm.can_send)) {
    return false;
  } else {
    const AlPid<GsAck> me = al_self();
    const auto coord = strm.coord;
    const auto sid = strm.sid;
    const auto token = net::acr_monotonic_ns();
    (void)(al_send(coord, GsEmit{sid, msg, me, token}));
    return gs_await_emit(coord, sid, token, al_fx_add(token, int64_t{60000000000LL}));
  }
}

/// Discard stale pull replies and wait up to until for token's GrpcRecvItem.
// local
// effects: (!io !actors)
[[nodiscard]] GrpcRecvItem gs_await_pull(AlPid<GsMsg> coord, int64_t sid, int64_t token, int64_t until) {
  const auto left = gc::ms_until(until, net::acr_monotonic_ns());
  if (left == int64_t{0}) {
    (void)(al_send(coord, GsPullCancel{sid, token}));
    return gs::grpcrecverr(int64_t{4}, "recv timeout");
  } else {
    const auto xar_msg = al_recv_timeout(left); // recv-match
    if (al_is_null(xar_msg)) {
      (void)(al_send(coord, GsPullCancel{sid, token}));
      return gs::grpcrecverr(int64_t{4}, "recv timeout");
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<GsPullRes>(xar_m)) {
        const auto tok = xar_v->token;
        const auto item = xar_v->item;
        if (tok == token) {
          return item;
        }
      }
      if (const auto* xar_v = al_get_if<GsPullRes>(xar_m)) {
        (void)xar_v;
        return gs_await_pull(coord, sid, token, until);
      }
      return {};
    }
  }
}

/// Receive the next client message (or EOF/error) on a client-stream or bidi handler within timeout-ms.
// effects: (!io !actors)
[[nodiscard]] GrpcRecvItem grpc_stream_recv_timeout(GrpcStream strm, int64_t timeout_ms) {
  const AlPid<GsAck> me = al_self();
  const auto coord = strm.coord;
  const auto sid = strm.sid;
  const auto token = net::acr_monotonic_ns();
  const auto ms = al_if((timeout_ms > int64_t{0}), [&]() { return gc::imin(timeout_ms, int64_t{86400000}); }, [&]() { return int64_t{60000}; });
  (void)(al_send(coord, GsPull{sid, me, token}));
  return gs_await_pull(coord, sid, token, al_fx_add(token, al_fx_mul(ms, int64_t{1000000})));
}

/// Receive the next client message (or EOF/error) on a client-stream or bidi handler.
// effects: (!io !actors)
[[nodiscard]] GrpcRecvItem grpc_stream_recv(GrpcStream strm) {
  return grpc_stream_recv_timeout(strm, int64_t{60000});
}

/// Run pre-call interceptors in order, threading modified metadata or short-circuiting on denial.
// local
// effects: !e
[[nodiscard]] GrpcInterceptRes gs_run_pre(std::vector<GrpcInterceptorM> ics, GrpcCallInfo info) {
  if (al_list_empty(ics)) {
    return GrpcInterceptAllow{info.metadata};
  } else {
    const auto xar_m = al_head(ics).f(info);
    if (const auto* xar_v = al_get_if<GrpcInterceptAllow>(xar_m)) {
      const auto md1 = xar_v->md;
      return gs_run_pre(al_tail(ics), grpccallinfo_with_metadata(info, md1));
    }
    if (const auto* xar_v = al_get_if<GrpcInterceptDeny>(xar_m)) {
      const auto code = xar_v->status;
      const auto msg = xar_v->message;
      const auto trl = xar_v->trailers;
      return GrpcInterceptDeny{code, msg, trl};
    }
    return {};
  }
}

/// Run post-call interceptors in order, threading response trailers.
// local
// effects: !e
[[nodiscard]] std::unordered_map<std::string, std::string> gs_run_post(std::vector<GrpcPostInterceptorM> pics, GrpcCallInfo info, int64_t status, std::string msg, std::unordered_map<std::string, std::string> trl) {
  if (al_list_empty(pics)) {
    return trl;
  } else {
    return gs_run_post(al_tail(pics), info, status, msg, al_head(pics).f(info, status, msg, trl));
  }
}

/// Identify the RPC kind registered for path in routes.
// local
// effects: !e
[[nodiscard]] AlSym gs_route_kind(GrpcRoutesOf routes, std::string path) {
  if (al_has(routes.unary, path)) {
    return al_sym("unary");
  } else if (al_has(routes.stream, path)) {
    return al_sym("server-stream");
  } else if (al_has(routes.client_stream, path)) {
    return al_sym("client-stream");
  } else {
    return al_sym("bidi");
  }
}

/// Run post-call interceptors and send GsFinish to the connection coordinator.
// local
// effects: (!actors !e)
[[nodiscard]] bool gs_finish_send(AlPid<GsMsg> coord, int64_t sid, std::vector<GrpcPostInterceptorM> pics, GrpcCallInfo info, int64_t status, std::string msg, std::string payload, bool unary, std::unordered_map<std::string, std::string> trl) {
  const auto trl1 = gs_run_post(pics, info, status, msg, trl);
  (void)(al_send(coord, GsFinish{sid, status, msg, payload, unary, trl1}));
  return true;
}

/// Run the method registered at path (unary, server-stream, client-stream, or bidi) wrapped by any
/// configured pre/post interceptors.
// local
// effects: (!io !actors !e)
[[nodiscard]] bool gs_run_handler(AlPid<GsMsg> coord, int64_t sid, GrpcRoutesOf routes, std::string path, std::string req, std::unordered_map<std::string, std::string> md, int64_t deadline) {
  const auto kind = gs_route_kind(routes, path);
  const auto info0 = make_grpccallinfo(path, md, deadline, kind);
  const auto pics = routes.post_interceptors;
  const auto xar_m = gs_run_pre(routes.interceptors, info0);
  if (const auto* xar_v = al_get_if<GrpcInterceptDeny>(xar_m)) {
    const auto code = xar_v->status;
    const auto msg = xar_v->message;
    const auto trl = xar_v->trailers;
    return gs_finish_send(coord, sid, pics, info0, code, msg, "", false, trl);
  }
  if (const auto* xar_v = al_get_if<GrpcInterceptAllow>(xar_m)) {
    const auto md1 = xar_v->md;
    const auto info1 = grpccallinfo_with_metadata(info0, md1);
    if (al_eq(kind, al_sym("unary"))) {
      const auto r = ((al_get(routes.unary, path)).f)(req, md1);
      return gs_finish_send(
        coord,
        sid,
        pics,
        info1,
        r.status,
        r.message,
        r.payload,
        true,
        r.trailers
      );
    } else if (al_eq(kind, al_sym("server-stream"))) {
      const AlPid<GsAck> me = al_self();
      const auto r = ((al_get(routes.stream, path)).f)(req, md1, make_grpcemitter(coord, sid, me));
      return gs_finish_send(coord, sid, pics, info1, r.status, r.message, "", false, r.trailers);
    } else if (al_eq(kind, al_sym("client-stream"))) {
      const auto r = ((al_get(routes.client_stream, path)).f)(md1, make_grpcstream(coord, sid, nullptr));
      return gs_finish_send(
        coord,
        sid,
        pics,
        info1,
        r.status,
        r.message,
        r.payload,
        true,
        r.trailers
      );
    } else {
      const auto r = ((al_get(routes.bidi, path)).f)(md1, make_grpcstream(coord, sid, true));
      return gs_finish_send(coord, sid, pics, info1, r.status, r.message, "", false, r.trailers);
    }
  }
  return false;
}

/// Placeholder thunk stored by a route-table dispatch source; it is never called.
// local
// effects: !e
[[nodiscard]] bool gs_no_dispatch([[maybe_unused]] AlPid<GsMsg> coord, [[maybe_unused]] int64_t sid, [[maybe_unused]] std::string path, [[maybe_unused]] std::string req, [[maybe_unused]] std::unordered_map<std::string, std::string> md) {
  return false;
}

/// Kill the handler and exit only once it is really gone (a handler in dirty I/O dies late), so the
/// watcher's exit, which frees the coordinator's in-flight slot, never precedes the handler's.
// local
// effects: (!actors !try)
[[nodiscard]] AlSym gs_kill_handler(AlPid<GsAck> hp) {
  (void)(sup::exit_actor(hp, al_sym("kill")));
  const auto xar_msg = al_recv(); // recv-match
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    if (al_equal(p, hp)) {
      return al_sym("cancelled");
    }
  }
  return {};
}

/// Run post-call interceptors on handler crash safely inside xa-try, returning updated trailers.
// local
// effects: (!e !try)
[[nodiscard]] std::unordered_map<std::string, std::string> gs_crash_trailers(GsDisp dispatch, GrpcCallInfo info) {
  if (!al_truthy(dispatch.use_routes)) {
    return {};
  } else {
    const auto pics = dispatch.routes.post_interceptors;
    const auto r = [&]() -> AlVal {
      if (al_is_null(pics)) {
        return nullptr;
      } else {
        return al_try([=]() -> std::unordered_map<std::string, std::string> {
          return gs_run_post(pics, info, int64_t{2}, "handler crashed", {});
        });
      }
    }();
    if (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok"))) {
      return al_at_c<1>(r);
    } else {
      return {};
    }
  }
}

/// Supervise the fresh handler of stream sid: kill it when the stream is cancelled or the coordinator exits.
/// Once it is gone, report the watcher idle after a normal exit (its final status was sent first), or run
/// post-interceptors and report any other exit as a crash.
// local
// effects: (!io !actors !e !try)
[[nodiscard]] AlSym gs_watch(AlPid<GsMsg> coord, GsDisp dispatch, int64_t sid, AlPid<GsAck> hp, GrpcCallInfo info) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<GsWatchCancel>(xar_msg)) {
    const auto c = xar_v->sid;
    if ((c == sid) || (c == int64_t{0})) {
      return gs_kill_handler(hp);
    }
  }
  if (const auto* xar_v = al_get_if<GsWatchCancel>(xar_msg)) {
    (void)xar_v;
    return gs_watch(coord, dispatch, sid, hp, info);
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    if (al_equal(p, coord)) {
      return gs_kill_handler(hp);
    }
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    const auto reason = al_head(al_tail(al_tail(xar_msg)));
    if (al_equal(p, hp)) {
      if (!(al_eq(reason, al_sym("normal")))) {
        {
          const auto trl = gs_crash_trailers(dispatch, info);
          if (al_truthy(gt::grpc_send(coord, GsFinish{sid, int64_t{2}, "handler crashed", "", false, trl}))) {
            (void)(nullptr);
          } else {
            (void)(sup::exit_actor(coord, al_sym("kill")));
          }
        }
        return al_sym("crashed");
      } else if (al_truthy(gt::grpc_send(coord, GsWatchIdle{al_self()}))) {
        return gs_watch_idle(coord, dispatch);
      } else {
        (void)(sup::exit_actor(coord, al_sym("kill")));
        return al_sym("crashed");
      }
    }
  }
  return {};
}

/// An idle pooled watcher: run the next stream in a fresh handler actor (so no mailbox, link or monitor of one
/// call reaches the next), or exit when stopped or when the coordinator exits.
// local
// effects: (!io !actors !e !try)
[[nodiscard]] AlSym gs_watch_idle(AlPid<GsMsg> coord, GsDisp dispatch) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<GsWatchRun>(xar_msg)) {
    const auto sid = xar_v->sid;
    const auto path = xar_v->path;
    const auto req = xar_v->req;
    const auto md = xar_v->md;
    const auto deadline = xar_v->deadline;
    const auto kind = al_if(al_truthy(dispatch.use_routes), [&]() { return gs_route_kind(dispatch.routes, path); }, [&]() { return al_sym("unary"); });
    const auto info = make_grpccallinfo(path, md, deadline, kind);
    const auto hp = gs_spawn_handler(coord, dispatch, sid, path, req, md, deadline);
    (void)(al_monitor(hp));
    return gs_watch(coord, dispatch, sid, hp, info);
  }
  if (const auto* xar_v = al_get_if<GsWatchCancel>(xar_msg)) {
    const auto c = xar_v->sid;
    if (c == int64_t{0}) {
      return al_sym("stopped");
    }
  }
  if (const auto* xar_v = al_get_if<GsWatchCancel>(xar_msg)) {
    (void)xar_v;
    return gs_watch_idle(coord, dispatch);
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    if (al_equal(p, coord)) {
      return al_sym("coordinator-down");
    }
  }
  return {};
}

/// Spawn a dispatch thunk as the entry of a fresh handler actor with plain arguments: a top-level function is
/// spawned without copying any closure (a capturing lambda still has its captures copied).
// local
// effects: (!io !actors !e)
[[nodiscard]] AlPid<GsAck> gs_spawn_thunk(GsDispatchOf thunk, AlPid<GsMsg> coord, int64_t sid, std::string path, std::string req, std::unordered_map<std::string, std::string> md) {
  return al_spawn(thunk, al_list(coord, sid, path, req, md));
}

/// Spawn the fresh handler actor of one stream: the server's dispatch thunk itself, or a closure over its route
/// table (spawning a closure copies what it captures). Watchers run no user code.
// local
// effects: (!io !actors !e !try)
[[nodiscard]] AlPid<GsAck> gs_spawn_handler(AlPid<GsMsg> coord, GsDisp disp, int64_t sid, std::string path, std::string req, std::unordered_map<std::string, std::string> md, int64_t deadline) {
  if (al_truthy(disp.use_routes)) {
    const auto routes = disp.routes;
    return al_spawn([=]() -> AlVal {
      return gs_run_handler(coord, sid, routes, path, req, md, deadline);
    }, nullptr);
  } else {
    return gs_spawn_thunk(disp.thunk, coord, sid, path, req, md);
  }
}

/// Spawn a pooled watcher. Watchers outlive their streams (only their handlers are per call), so a busy
/// connection spawns one actor per RPC rather than two.
// local
// effects: (!io !actors !e !try)
[[nodiscard]] AlPid<GsWatchMsg> gs_spawn_watcher(AlPid<GsMsg> coord, GsDisp dispatch) {
  return al_spawn([=]() -> AlVal {
    (void)(al_monitor(coord));
    return gs_watch_idle(coord, dispatch);
  }, nullptr);
}

/// Idle watchers a connection keeps for reuse (never more than max-streams); a watcher reporting idle past this
/// bound is stopped.
// local
[[nodiscard]] int64_t gs_pool_cap() {
  return int64_t{64};
}

/// Live watchers that are not idle: running a handler, finishing one, or being cancelled.
// local
// effects: !e
[[nodiscard]] int64_t gs_busy_handlers(GsConn st) {
  return al_fx_sub(al_len(st.watchers), al_len(st.idle));
}

/// Run stream sid through an idle watcher, or a new monitored one, and record it on the stream.
// local
// effects: (!io !actors !e !try)
[[nodiscard]] GsConn gs_start_handler(GsConn st, int64_t sid, GsStream s0, std::string req, std::unordered_map<std::string, std::string> md) {
  const auto idle = st.idle;
  const AlPid<GsWatchMsg> w = al_if(al_is_null(idle), [&]() { return gs_spawn_watcher(al_self(), st.routes_dispatch); }, [&]() { return al_head(idle); });
  if (al_is_null(idle)) {
    (void)(al_monitor(w));
  }
  (void)(al_send(w, GsWatchRun{sid, s0.path, req, md, s0.deadline}));
  return gs_put(
    gs_bump(
      gsconn_with_watchers(
        gsconn_with_idle(
          st,
          al_if(al_is_null(idle), [&]() { return idle; }, [&]() { return al_tail(idle); })
        ),
        al_put(st.watchers, w, sid)
      )
    ),
    sid,
    gsstream_with_watcher(s0, w)
  );
}

/// Unlink watcher w from stream sid, if the stream still names it, so completing or dropping the stream no
/// longer cancels a watcher whose handler already finished.
// local
// effects: !e
[[nodiscard]] GsConn gs_detach(GsConn st, int64_t sid, AlPid<GsWatchMsg> w) {
  const auto s = al_map_get_or(st.streams, sid, nullptr);
  if (al_is_null(s) || (!(al_equal(s.watcher, w)))) {
    return st;
  } else {
    return gs_put(st, sid, gsstream_with_watcher(s, nullptr));
  }
}

/// A handler reported stream sid's final status: unlink the stream's watcher first (it reports idle once the
/// handler is gone).
// local
// effects: !e
[[nodiscard]] GsConn gs_finished_by(GsConn st, int64_t sid) {
  const auto s = al_map_get_or(st.streams, sid, nullptr);
  const auto w = al_if(al_is_null(s), [&]() { return nullptr; }, [&]() { return s.watcher; });
  if (al_is_null(w) || (!(al_equal(al_map_get_or(st.watchers, w, int64_t{0}), sid)))) {
    return st;
  } else {
    return gs_detach(gsconn_with_watchers(st, al_put(st.watchers, w, int64_t{0})), sid, w);
  }
}

/// A watcher's handler exited normally: fail its stream if no final status arrived first (a handler that ended
/// itself early), then pool the watcher, or stop it past the pool bound.
// local
// effects: (!actors !e)
[[nodiscard]] GsConn gs_watcher_idle(GsConn st, AlPid<GsWatchMsg> w) {
  const auto sid = al_map_get_or(st.watchers, w, int64_t{-1});
  if (sid < int64_t{0}) {
    return st;
  } else {
    const auto s = al_map_get_or(st.streams, sid, nullptr);
    const auto st0 = gsconn_with_watchers(st, al_put(st.watchers, w, int64_t{0}));
    const auto st1 = [&]() -> AlVal {
      if (al_is_null(s) || (!(al_equal(s.watcher, w)))) {
        return st0;
      } else {
        return gs_on_finish(
          gs_detach(st0, sid, w),
          sid,
          int64_t{2},
          "handler exited without a status",
          "",
          false,
          {}
        );
      }
    }();
    if (al_len(st1.idle) >= gc::imin(gs_pool_cap(), st1.opts.max_streams)) {
      (void)(al_send(w, GsWatchCancel{int64_t{0}}));
      return st1;
    } else {
      return gsconn_with_idle(st1, al_cons(w, st1.idle));
    }
  }
}

/// Handler metadata: request headers with "-bin" values decoded, client-sent grpc-peer-cert-bin
/// removed, and the verified mTLS client certificate (DER) added under grpc-peer-cert-bin.
// local
// effects: !e
[[nodiscard]] std::unordered_map<std::string, std::string> gs_handler_md(GsConn st, std::unordered_map<std::string, std::string> hdrs) {
  const auto md = gc::md_decode(al_del(al_del(hdrs, "grpc-peer-cert-bin"), "grpc-peer-cert"));
  if (al_len(st.peer_cert) == int64_t{0}) {
    return md;
  } else {
    return al_put(md, "grpc-peer-cert-bin", st.peer_cert);
  }
}

/// Calculate one RPC deadline from the first HEADERS, including the configured server cap.
/// Clamps effective duration to 1_000_000_000 ms (~11.5 days) so ns conversion never wraps i64.
// local
// effects: !e
[[nodiscard]] int64_t gs_deadline(GsConn st, std::unordered_map<std::string, std::string> hdrs, int64_t at_ns) {
  const auto cap = st.opts.max_handler_ms;
  const auto tmo = al_if(al_has(hdrs, "grpc-timeout"), [&]() { return grpc_parse_timeout(al_narrow<std::string>(al_get(hdrs, "grpc-timeout"))); }, [&]() { return int64_t{-1}; });
  const auto eff0 = [&]() -> AlVal {
    if (tmo < int64_t{0}) {
      if (cap > int64_t{0}) {
        return cap;
      } else {
        return int64_t{-1};
      }
    } else if (cap > int64_t{0}) {
      return gc::imin(cap, tmo);
    } else {
      return tmo;
    }
  }();
  const auto eff = al_if((eff0 > int64_t{1000000000}), [&]() { return int64_t{1000000000}; }, [&]() { return eff0; });
  if (eff < int64_t{0}) {
    return int64_t{0};
  } else {
    return al_fx_add(at_ns, al_fx_mul(eff, int64_t{1000000}));
  }
}

/// Detect expiration without treating the zero sentinel as an elapsed deadline.
// local
[[nodiscard]] bool gs_expired_p(GsStream s, int64_t now) {
  return ((s.deadline > int64_t{0}) && (s.deadline <= now));
}

/// Drop unsent DATA at expiration. Reset if sending trailers would leave a partial gRPC message.
// local
// effects: (!actors !e)
[[nodiscard]] GsConn gs_expire(GsConn st, int64_t sid, GsStream s) {
  if (!al_truthy(s.resp_started)) {
    return gs_reject(st, sid, al_truthy(s.remote_closed), int64_t{4}, "deadline exceeded");
  } else if (s.out_off > int64_t{0}) {
    return gs_reset(st, sid, int64_t{8});
  } else {
    return gs_drop(
      gs_emit_headers(
        st,
        sid,
        gc::status_pairs(int64_t{4}, "deadline exceeded", AlMap{}),
        true
      ),
      sid
    );
  }
}

/// Validate a complete request body (exactly one uncompressed message within max-recv, else INTERNAL or
/// RESOURCE_EXHAUSTED), then start the handler actor unless max-streams handlers are already live.
// local
// effects: (!io !actors !e !try)
[[nodiscard]] GsConn gs_dispatch_body(GsConn st, int64_t sid, GsStream s0, std::string body) {
  (void)(pb::grpc_decode_stream(body));
  if (false) {
    return gs_drop(
      gs_trailers_only(st, sid, int64_t{13}, al_cat("malformed grpc request frame: ", e), {}),
      sid
    );
  }
  if (false) {
    if (!(al_len(frames) == int64_t{1})) {
      return gs_drop(
        gs_trailers_only(
          st,
          sid,
          int64_t{13},
          al_cat("unary request must carry exactly one message, got ", al_str(al_len(frames))),
          {}
        ),
        sid
      );
    } else if (al_truthy(pb::grpcframe_compressed(al_head(frames)))) {
      return gs_drop(
        gs_trailers_only(st, sid, int64_t{13}, "compressed message without grpc-encoding", {}),
        sid
      );
    } else if (al_len(pb::grpcframe_payload(al_head(frames))) > st.opts.max_recv) {
      return gs_drop(
        gs_trailers_only(st, sid, int64_t{8}, "request exceeds max receive message size", {}),
        sid
      );
    } else if (gs_busy_handlers(st) >= st.opts.max_streams) {
      return gs_drop(gs_trailers_only(st, sid, int64_t{14}, "too many in-flight handlers", {}), sid);
    } else {
      const auto md = gs_handler_md(st, s0.headers);
      if (gs_expired_p(s0, net::acr_monotonic_ns())) {
        return gs_expire(st, sid, s0);
      } else {
        return gs_start_handler(st, sid, s0, pb::grpcframe_payload(al_head(frames)), md);
      }
    }
  }
  return {};
}

/// Dispatch a stream whose request is complete; releases buffered request bytes before running the
/// handler. Only a started handler counts as idle-budget progress.
// local
// effects: (!io !actors !e !try)
[[nodiscard]] GsConn gs_dispatch(GsConn st, int64_t sid, GsStream s) {
  const auto nbuf = gs::grpc_buf_sub(st.buf_bytes, s.recv_bytes);
  const auto s0 = gsstream_with_recv_bytes(gsstream_with_chunks(s, nullptr), int64_t{0});
  const auto st0 = gs_put(gsconn_with_buf_bytes(st, nbuf), sid, s0);
  if (gs_expired_p(s0, net::acr_monotonic_ns())) {
    return gs_expire(st0, sid, s0);
  } else {
    return gs_dispatch_body(st0, sid, s0, al_bytes_concat(al_reverse(s.chunks)));
  }
}

/// Open a validated new stream: answer HTTP and gRPC protocol errors at once, otherwise record it
/// (dispatching immediately when the HEADERS already ended the stream).
// local
// effects: (!io !actors !e !try)
[[nodiscard]] std::optional<GsConn> gs_open_stream(GsConn st, int64_t sid, std::vector<std::pair<std::string, std::string>> pairs, bool es, int64_t at_ns) {
  const auto r = gc::gs_req_hdrs(pairs);
  const auto ps = gc::gsreqhdrs_pseudo(r);
  const auto hs = gc::gsreqhdrs_headers(r);
  const auto path = al_map_get_or(ps, ":path", "");
  const auto tmo_s = al_map_get_or(hs, "grpc-timeout", "");
  const auto enc = al_map_get_or(hs, "grpc-encoding", "identity");
  const auto clen = gc::gs_hdr_clen(hs);
  if (!(al_equal(gc::gsreqhdrs_err(r), ""))) {
    return gs_reset_checked(st, sid, int64_t{1});
  } else if (es && (clen > int64_t{0})) {
    return gs_reset_checked(st, sid, int64_t{1});
  } else if (!(al_equal(al_get(ps, ":method"), "POST"))) {
    return gs_reject_http(st, sid, es, int64_t{405});
  } else if (!(al_truthy(gc::grpc_content_type_p(al_map_get_or(hs, "content-type", ""))))) {
    return gs_reject_http(st, sid, es, int64_t{415});
  } else if (!(al_equal(al_map_get_or(hs, "te", ""), "trailers"))) {
    return gs_reject(st, sid, es, int64_t{13}, "te: trailers required");
  } else if (!(al_equal(enc, "identity"))) {
    return gs_reject(st, sid, es, int64_t{12}, al_cat("unsupported grpc-encoding ", enc));
  } else if (al_has(hs, "grpc-timeout") && (grpc_parse_timeout(tmo_s) < int64_t{0})) {
    return gs_reject(st, sid, es, int64_t{13}, "malformed grpc-timeout");
  } else if (!(al_has(st.routes_paths, path))) {
    return gs_reject(st, sid, es, int64_t{12}, al_cat("unknown method ", path));
  } else {
    const auto stream_in = (al_get(st.routes_paths, path) == int64_t{2});
    const auto s = make_gsstream(
      path,
      hs,
      nullptr,
      int64_t{0},
      gs_stream_window(),
      int64_t{0},
      es,
      nullptr,
      st.peer_init_win,
      nullptr,
      nullptr,
      int64_t{0},
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      gs_deadline(st, hs, at_ns),
      at_ns,
      clen,
      int64_t{0},
      make_gsinstate(stream_in, gs::grpc_input_empty(), gs::mq_empty(), nullptr, nullptr)
    );
    const auto st1 = gs_put(st, sid, s);
    if ((!al_truthy(stream_in)) && (clen > al_fx_add(st.opts.max_recv, int64_t{5}))) {
      return gs_reject(st1, sid, es, int64_t{8}, "request exceeds max receive message size");
    } else if (gs_expired_p(s, net::acr_monotonic_ns())) {
      return gs_expire(st1, sid, s);
    } else if (al_truthy(stream_in)) {
      if (gs_busy_handlers(st1) >= st1.opts.max_streams) {
        return gs_reject(st1, sid, es, int64_t{14}, "too many in-flight handlers");
      } else {
        return gs_start_handler(st1, sid, s, "", gs_handler_md(st1, hs));
      }
    } else if (es) {
      return gs_dispatch(st1, sid, s);
    } else {
      return st1;
    }
  }
}

/// Decode before admitting the stream, since all header blocks share a dynamic table.
// local
// effects: (!io !actors !e !try)
[[nodiscard]] std::optional<GsConn> gs_finish_headers(GsConn st, int64_t sid, std::string block, bool es, int64_t at_ns) {
  (void)(gc::gs_hpack_decode(
    st.dec,
    block,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    nullptr
  ));
  if (false) {
    return gs_fatal(st, int64_t{9}, detail);
  }
  if (false) {
    const auto st1 = gsconn_with_dec(st, dec1);
    const auto ss = st1.streams;
    if (al_has(ss, sid)) {
      const auto s = al_get(ss, sid);
      if (al_truthy(s.remote_closed)) {
        return gs_reset_checked(st1, sid, int64_t{5});
      } else if (!es) {
        return gs_reset_checked(st1, sid, int64_t{1});
      } else if (!(al_equal(gc::gsreqhdrs_err(
        gc::gs_parse_hdrs(
          pairs,
          true,
          nullptr,
          gc::make_gsreqhdrs("", AlMap{}, AlMap{}),
          AlMap{}
        )
      ), ""))) {
        return gs_reset_checked(st1, sid, int64_t{1});
      } else if ((s.clen >= int64_t{0}) && (!(s.data_bytes == s.clen))) {
        return gs_reset_checked(st1, sid, int64_t{1});
      } else if (al_truthy(s.finished)) {
        return gs_put(st1, sid, gsstream_with_remote_closed(s, true));
      } else if (al_truthy(s.in.active)) {
        return gs_on_data_stream(st1, sid, s, "", int64_t{0}, true, at_ns);
      } else {
        const auto s1 = gsstream_with_remote_closed(s, true);
        return gs_dispatch(gs_put(st1, sid, s1), sid, s1);
      }
    } else if ((sid & int64_t{1}) == int64_t{0}) {
      return gs_fatal(st1, int64_t{1}, "even stream id from client");
    } else if (sid <= st1.last_sid) {
      return gs_fatal(st1, int64_t{1}, "HEADERS on closed or non-increasing stream ID");
    } else {
      const auto st2 = gsconn_with_flood(gsconn_with_last_sid(st1, sid), gc::gs_flood_open(st1.flood));
      if (al_truthy(st2.goaway_in)) {
        return gs_reset_checked(st2, sid, int64_t{7});
      } else if ((al_len(st2.streams) >= st2.opts.max_streams) ||
        (gs_busy_handlers(st2) >= st2.opts.max_streams)) {
        return gs_reset_checked(st2, sid, int64_t{7});
      } else {
        return gs_open_stream(st2, sid, pairs, es, at_ns);
      }
    }
  }
  return std::nullopt;
}

/// Handle HEADERS: start a CONTINUATION sequence or finish the block now.
// local
// effects: (!io !actors !e !try)
[[nodiscard]] std::optional<GsConn> gs_on_headers(GsConn st, h2::H2frame frame, int64_t at_ns) {
  const auto flags = h2::h2frame_flags(frame);
  const auto sid = h2::h2frame_stream_id(frame);
  const auto es = (!((flags & int64_t{1}) == int64_t{0}));
  const auto block = gc::strip_headers(flags, h2::h2frame_payload(frame));
  if ((flags & int64_t{4}) == int64_t{0}) {
    return gsconn_with_cont_at(
      gsconn_with_cont_es(
        gsconn_with_cont_chunks(gsconn_with_cont_sid(st, sid), al_list(block)),
        es
      ),
      at_ns
    );
  } else {
    return gs_finish_headers(st, sid, block, al_truthy(es), at_ns);
  }
}

/// Handle a frame while a header block is open: only CONTINUATION on the same stream is legal, and
/// blocks over 64 frames or 256 KiB are refused (ENHANCE_YOUR_CALM).
// local
// effects: (!io !actors !e !try)
[[nodiscard]] std::optional<GsConn> gs_on_continuation(GsConn st, h2::H2frame frame) {
  const auto sid = st.cont_sid;
  if ((!(h2::h2frame_ftype(frame) == int64_t{9})) || (!(h2::h2frame_stream_id(frame) == sid))) {
    return gs_fatal(st, int64_t{1}, "expected CONTINUATION");
  } else {
    const auto chunks = al_cons(h2::h2frame_payload(frame), st.cont_chunks);
    if ((al_len(chunks) > int64_t{64}) || (gc::chunks_len(chunks, int64_t{0}) > int64_t{262144})) {
      return gs_fatal(st, int64_t{11}, "header block too large");
    } else if ((h2::h2frame_flags(frame) & int64_t{4}) == int64_t{0}) {
      return gsconn_with_cont_chunks(st, chunks);
    } else {
      const auto es = st.cont_es;
      return gs_finish_headers(
        gsconn_with_cont_es(
          gsconn_with_cont_chunks(gsconn_with_cont_sid(st, int64_t{0}), nullptr),
          nullptr
        ),
        sid,
        al_bytes_concat(al_reverse(chunks)),
        al_truthy(es),
        st.cont_at
      );
    }
  }
}

/// Credit the connection receive window once a quarter of it has been consumed.
// local
// effects: !e
[[nodiscard]] GsConn gs_credit_conn(GsConn st, int64_t n) {
  const auto un = al_fx_add(st.conn_unacked, n);
  if (un >= al_fx_div(gs_conn_window(), int64_t{4})) {
    return gs_push(
      gsconn_with_conn_unacked(
        gsconn_with_conn_recv_win(st, al_fx_add(st.conn_recv_win, un)),
        int64_t{0}
      ),
      h2::acr_h2_frame_window_update(int64_t{0}, un)
    );
  } else {
    return gsconn_with_conn_unacked(st, un);
  }
}

/// Request body bytes that count as one unit of idle-budget progress, so a 1-byte trickle cannot
/// keep an otherwise idle connection alive.
// local
[[nodiscard]] int64_t gs_rx_unit() {
  return int64_t{16384};
}

/// Record one progress event (first SETTINGS, handler start or finish, response DATA, request body).
// local
// effects: !e
[[nodiscard]] GsConn gs_bump(GsConn st) {
  return gsconn_with_activity(st, al_fx_add(st.activity, int64_t{1}));
}

/// Count accepted request body bytes, recording progress once per gs-rx-unit bytes.
// local
// effects: !e
[[nodiscard]] GsConn gs_rx_credit(GsConn st, int64_t n) {
  const auto total = al_fx_add(st.rx_progress, n);
  if (total >= gs_rx_unit()) {
    return gs_bump(gsconn_with_rx_progress(st, int64_t{0}));
  } else {
    return gsconn_with_rx_progress(st, total);
  }
}

/// Feed DATA bytes into a streaming-input (client-stream or bidi) stream in O(1) amortized queue time,
/// enforcing the per-connection buffered request cap and waking a pull waiter or failing on framing error.
// local
// effects: (!io !actors !try !e)
[[nodiscard]] std::optional<GsConn> gs_on_data_stream(GsConn st, int64_t sid, GsStream s, std::string data, int64_t n, bool es, int64_t at_ns) {
  const auto in = s.in;
  const auto pw = in.waiter;
  const auto base_buf = gs::grpc_buf_sub(st.buf_bytes, s.recv_bytes);
  if (al_is_null(pw) && (al_fx_add(st.buf_bytes, al_len(data)) > gs::grpc_max_conn_buf())) {
    return gs_reset_checked(st, sid, int64_t{11});
  } else {
    const auto fr = gs::grpc_feed_frames(in.buf, data, st.opts.max_recv, es);
    const auto ferr = gs::grpcfeedres_err(fr);
    const auto mq1 = gs::mq_push_list(in.msgs, gs::grpcfeedres_msgs(fr));
    const auto deliver_msg = ((!al_is_null(pw)) && (!al_truthy(gs::mq_empty_p(mq1))));
    const auto deliver_err = ((!al_truthy(deliver_msg)) && (!al_is_null(pw)) && (!al_is_null(ferr)));
    const auto deliver_eof = al_and(
      (!al_truthy(deliver_msg)),
      [&]() -> AlVal {
        return al_and(
          (!al_truthy(deliver_err)),
          [&]() -> AlVal {
            return al_and((!al_is_null(pw)), [&]() -> AlVal { return es; });
          }
        );
      }
    );
    const auto pop_res = al_if(al_truthy(deliver_msg), [&]() { return gs::mq_pop(mq1); }, [&]() { return al_cons(nullptr, mq1); });
    const auto pop_m = al_head(pop_res);
    const auto new_held = gs::grpc_in_buffered(gs::grpcfeedres_buf(fr), al_tail(pop_res));
    const auto nbuf = al_fx_add(base_buf, new_held);
    if (nbuf > gs::grpc_max_conn_buf()) {
      return gs_reset_checked(st, sid, int64_t{11});
    } else {
      const auto in1 = make_gsinstate(
        true,
        gs::grpcfeedres_buf(fr),
        al_tail(pop_res),
        al_if(al_is_null(in.err), [&]() { return ferr; }, [&]() { return in.err; }),
        al_if((al_truthy(deliver_msg) || al_truthy(deliver_err) || al_truthy(deliver_eof)), [&]() { return nullptr; }, [&]() { return pw; })
      );
      const auto s1 = gsstream_with_in(
        gsstream_with_rx_at(
          gsstream_with_remote_closed(
            gsstream_with_unacked(
              gsstream_with_recv_win(gsstream_with_recv_bytes(s, new_held), al_fx_sub(s.recv_win, n)),
              al_fx_add(s.unacked, n)
            ),
            es
          ),
          al_if((al_len(data) > int64_t{0}), [&]() { return at_ns; }, [&]() { return s.rx_at; })
        ),
        in1
      );
      const auto st1 = gs_credit_stream_in(
        gs_put(gs_rx_credit(gsconn_with_buf_bytes(st, nbuf), al_len(data)), sid, s1),
        sid
      );
      if (al_truthy(deliver_msg) && (!al_is_null(pw)) && (!al_is_null(pop_m))) {
        (void)(gs_ack_pull(pw, gs::grpcrecvmsg(pop_m)));
      } else if (al_truthy(deliver_err) && (!al_is_null(pw)) && (!al_is_null(ferr))) {
        (void)(gs_ack_pull(pw, gs::grpcrecverr(al_head(ferr), al_tail(ferr))));
      } else if (al_truthy(deliver_eof) && (!al_is_null(pw))) {
        (void)(gs_ack_pull(pw, gs::grpcrecveof()));
      } else {
        (void)(nullptr);
      }
      if (!al_is_null(ferr)) {
        return gs_on_finish(st1, sid, al_head(ferr), al_tail(ferr), "", false, {});
      } else {
        return st1;
      }
    }
  }
}

/// Handle DATA: enforce connection and stream receive windows, per-stream and per-connection request
/// buffer caps, content-length, and stream state; buffer the body (or decode incrementally) and dispatch on END_STREAM.
// local
// effects: (!io !actors !e !try)
[[nodiscard]] std::optional<GsConn> gs_on_data(GsConn st, h2::H2frame frame, int64_t at_ns) {
  const auto sid = h2::h2frame_stream_id(frame);
  const auto flags = h2::h2frame_flags(frame);
  const auto payload = h2::h2frame_payload(frame);
  const auto n = al_len(payload);
  const auto es = (!((flags & int64_t{1}) == int64_t{0}));
  const auto cwin = al_fx_sub(st.conn_recv_win, n);
  if (cwin < int64_t{0}) {
    return gs_fatal(st, int64_t{3}, "connection receive window exceeded");
  } else {
    const auto st0 = gs_credit_conn(gsconn_with_conn_recv_win(st, cwin), n);
    const auto ss = st0.streams;
    const auto s0 = al_map_get_or(ss, sid, nullptr);
    if (al_is_null(s0) && gs_idle_sid_p(st0, sid)) {
      return gs_fatal(st0, int64_t{1}, "DATA on idle stream");
    } else if (al_is_null(s0)) {
      return st0;
    } else if (al_truthy(s0.remote_closed)) {
      return gs_reset_checked(st0, sid, int64_t{5});
    } else if (al_fx_sub(s0.recv_win, n) < int64_t{0}) {
      return gs_reset_checked(st0, sid, int64_t{3});
    } else if (al_truthy(s0.finished)) {
      return gs_put(
        st0,
        sid,
        gsstream_with_remote_closed(gsstream_with_recv_win(s0, al_fx_sub(s0.recv_win, n)), es)
      );
    } else {
      const auto data = gc::strip_data(flags, payload);
      const auto dlen = al_len(data);
      const auto dtot = al_fx_add(s0.data_bytes, dlen);
      const auto clen = s0.clen;
      const auto s = gsstream_with_data_bytes(s0, dtot);
      if ((clen >= int64_t{0}) && ((dtot > clen) || (al_truthy(es) && (!(dtot == clen))))) {
        return gs_reset_checked(st0, sid, int64_t{1});
      } else if (al_truthy(s.in.active)) {
        return gs_on_data_stream(st0, sid, s, data, n, al_truthy(es), at_ns);
      } else {
        const auto total = al_fx_add(s.recv_bytes, dlen);
        const auto nbuf = al_fx_add(st0.buf_bytes, dlen);
        if (total > al_fx_add(st0.opts.max_recv, int64_t{5})) {
          return gs_reject(
            st0,
            sid,
            al_truthy(es),
            int64_t{8},
            "request exceeds max receive message size"
          );
        } else if (nbuf > gs::grpc_max_conn_buf()) {
          return gs_reset_checked(st0, sid, int64_t{11});
        } else {
          const auto un = al_fx_add(s.unacked, n);
          const auto credit = ((!al_truthy(es)) && (un >= al_fx_div(gs_stream_window(), int64_t{4})));
          const auto s1 = gsstream_with_rx_at(
            gsstream_with_remote_closed(
              gsstream_with_unacked(
                gsstream_with_recv_win(
                  gsstream_with_recv_bytes(
                    gsstream_with_chunks(
                      s,
                      al_if((dlen > int64_t{0}), [&]() { return al_cons(data, s.chunks); }, [&]() { return s.chunks; })
                    ),
                    total
                  ),
                  al_fx_add(al_fx_sub(s.recv_win, n), al_if(al_truthy(credit), [&]() { return un; }, [&]() { return int64_t{0}; }))
                ),
                al_if(al_truthy(credit), [&]() { return int64_t{0}; }, [&]() { return un; })
              ),
              es
            ),
            al_if((dlen > int64_t{0}), [&]() { return at_ns; }, [&]() { return s.rx_at; })
          );
          const auto st1 = gs_put(
            gs_rx_credit(
              gsconn_with_buf_bytes(
                al_if(al_truthy(credit), [&]() { return gs_push(st0, h2::acr_h2_frame_window_update(sid, un)); }, [&]() { return st0; }),
                nbuf
              ),
              dlen
            ),
            sid,
            s1
          );
          if (al_truthy(es)) {
            return gs_dispatch(st1, sid, s1);
          } else {
            return st1;
          }
        }
      }
    }
  }
}

/// Maximum send window across active server streams (or -2^32 when none are open).
// local
[[nodiscard]] int64_t gs_max_win(std::unordered_map<int64_t, GsStream> ss, std::vector<int64_t> ks, int64_t best) {
  if (al_list_empty(ks)) {
    return best;
  } else {
    const auto w = (al_get(ss, al_head(ks))).send_win;
    return gs_max_win(
      ss,
      al_tail(ks),
      al_if((w > best), [&]() { return w; }, [&]() { return best; })
    );
  }
}

/// Add delta to every stream send window in one linear pass (overflow already checked against peak).
// local
[[nodiscard]] std::unordered_map<int64_t, GsStream> gs_adjust_wins(std::unordered_map<int64_t, GsStream> ss, std::vector<int64_t> ks, int64_t delta) {
  if (al_list_empty(ks)) {
    return ss;
  } else {
    const auto s = al_get(ss, al_head(ks));
    const auto nw = al_fx_add(s.send_win, delta);
    return gs_adjust_wins(
      al_put(ss, al_head(ks), gsstream_with_send_win(s, nw)),
      al_tail(ks),
      delta
    );
  }
}

/// Apply peer SETTINGS in O(K + M) (RFC 9113 Section 6.5.2/6.5.3), returning the first error code or 0.
// local
// effects: !e
[[nodiscard]] GsSet gs_settings_loop(GsConn st, std::string p, [[maybe_unused]] int64_t _off) {
  const auto ss = st.streams;
  const auto old_iw = st.peer_init_win;
  const auto mw = al_if(al_truthy(gc::grpc_settings_has_iws_p(p, int64_t{0}, al_len(p))), [&]() { return gs_max_win(ss, al_map_keys(ss), int64_t{-4294967296LL}); }, [&]() { return int64_t{-4294967296LL}; });
  const auto res = gc::grpc_parse_settings(p, old_iw, mw, st.peer_max_frame, int64_t{0}, nullptr);
  const auto err = gc::grpcsettings_err(res);
  if (!(err == int64_t{0})) {
    return make_gsset(err, st);
  } else {
    const auto enc0 = st.enc;
    const auto enc1 = [&]() -> AlVal {
      if (al_truthy(gc::grpcsettings_has_ht(res))) {
        return h2::acr_h2_hpack_set_proto_max(
          h2::acr_h2_hpack_set_proto_max(enc0, gc::grpcsettings_min_ht(res)),
          gc::grpcsettings_ht(res)
        );
      } else {
        return enc0;
      }
    }();
    const auto iw = gc::grpcsettings_iw(res);
    const auto delta = al_fx_sub(iw, old_iw);
    const auto ss1 = al_if((delta == int64_t{0}), [&]() { return ss; }, [&]() { return gs_adjust_wins(ss, al_map_keys(ss), delta); });
    return make_gsset(
      int64_t{0},
      gsconn_with_peer_max_frame(
        gsconn_with_peer_init_win(gsconn_with_streams(gsconn_with_enc(st, enc1), ss1), iw),
        gc::grpcsettings_mf(res)
      )
    );
  }
}

/// True for a stream ID that is still idle: every even ID (the server never pushes) and every odd ID
/// above the highest one the client opened (RFC 9113 Sections 5.1 and 5.1.1).
// local
// effects: !e
[[nodiscard]] bool gs_idle_sid_p(GsConn st, int64_t sid) {
  return (((sid & int64_t{1}) == int64_t{0}) || (sid > st.last_sid));
}

/// Handle WINDOW_UPDATE for the connection or one stream, then send any DATA it unblocked.
// local
// effects: (!io !actors !try !e)
[[nodiscard]] std::optional<GsConn> gs_on_window_update(GsConn st, int64_t sid, int64_t inc) {
  const auto ss = st.streams;
  if ((inc == int64_t{0}) && (sid == int64_t{0})) {
    return gs_fatal(st, int64_t{1}, "zero connection WINDOW_UPDATE");
  } else if ((inc == int64_t{0}) && (!(al_has(ss, sid))) && gs_idle_sid_p(st, sid)) {
    return gs_fatal(st, int64_t{1}, "WINDOW_UPDATE on idle stream");
  } else if (inc == int64_t{0}) {
    return gs_reset_checked(st, sid, int64_t{1});
  } else if (sid == int64_t{0}) {
    const auto nw = al_fx_add(st.conn_send_win, inc);
    if (nw > int64_t{2147483647}) {
      return gs_fatal(st, int64_t{3}, "connection window overflow");
    } else {
      return gs_drain(gsconn_with_conn_send_win(st, nw));
    }
  } else if (al_has(ss, sid)) {
    const auto nw = al_fx_add((al_get(ss, sid)).send_win, inc);
    if (nw > int64_t{2147483647}) {
      return gs_reset_checked(st, sid, int64_t{3});
    } else {
      return gs_drain(gs_put(st, sid, gsstream_with_send_win(al_get(ss, sid), nw)));
    }
  } else if (gs_idle_sid_p(st, sid)) {
    return gs_fatal(st, int64_t{1}, "WINDOW_UPDATE on idle stream");
  } else {
    return st;
  }
}

/// Dispatch one validated frame by type; nil means the connection was torn down.
// local
// effects: (!io !actors !e !try)
[[nodiscard]] std::optional<GsConn> gs_on_frame(GsConn st, h2::H2frame frame, int64_t at_ns) {
  const auto ftype = h2::h2frame_ftype(frame);
  const auto flags = h2::h2frame_flags(frame);
  const auto sid = h2::h2frame_stream_id(frame);
  const auto payload = h2::h2frame_payload(frame);
  if (!(st.cont_sid == int64_t{0})) {
    return gs_on_continuation(st, frame);
  } else if ((!al_truthy(st.got_settings)) &&
    (!((ftype == int64_t{4}) && ((flags & int64_t{1}) == int64_t{0})))) {
    return gs_fatal(st, int64_t{1}, "first frame must be SETTINGS");
  } else if (ftype == int64_t{0}) {
    return gs_on_data(st, frame, at_ns);
  } else if (ftype == int64_t{1}) {
    return gs_on_headers(st, frame, at_ns);
  } else if (ftype == int64_t{3}) {
    if ((!(al_has(st.streams, sid))) && gs_idle_sid_p(st, sid)) {
      return gs_fatal(st, int64_t{1}, "RST_STREAM on idle stream");
    } else {
      const auto fl = gc::gs_flood_reset(st.flood);
      if (al_is_null(fl)) {
        return gs_fatal(st, int64_t{11}, "rapid reset flood");
      } else {
        return gs_drop(gsconn_with_flood(st, fl), sid);
      }
    }
  } else if (ftype == int64_t{4}) {
    if (!((flags & int64_t{1}) == int64_t{0})) {
      return st;
    } else {
      const auto fl = gc::gs_flood_ctl(st.flood);
      if (al_is_null(fl)) {
        return gs_fatal(st, int64_t{11}, "control frame flood");
      } else {
        const auto r = gs_settings_loop(
          gsconn_with_flood(
            al_if(al_truthy(st.got_settings), [&]() { return st; }, [&]() { return gs_bump(gsconn_with_got_settings(st, true)); }),
            fl
          ),
          payload,
          int64_t{0}
        );
        if (r.err == int64_t{0}) {
          return gs_drain(gs_push(r.st, h2::acr_h2_frame_settings_ack()));
        } else {
          return gs_fatal(st, r.err, "invalid SETTINGS");
        }
      }
    }
  } else if (ftype == int64_t{5}) {
    return gs_fatal(st, int64_t{1}, "PUSH_PROMISE from client");
  } else if (ftype == int64_t{6}) {
    if (!((flags & int64_t{1}) == int64_t{0})) {
      return st;
    } else {
      const auto fl = gc::gs_flood_ctl(st.flood);
      if (al_is_null(fl)) {
        return gs_fatal(st, int64_t{11}, "control frame flood");
      } else {
        return gs_push(gsconn_with_flood(st, fl), h2::acr_h2_frame_ping(payload, true));
      }
    }
  } else if (ftype == int64_t{7}) {
    return gsconn_with_goaway_in(st, true);
  } else if (ftype == int64_t{8}) {
    return gs_on_window_update(st, sid, (gc::rd_u32(payload, int64_t{0}) & int64_t{2147483647}));
  } else if (ftype == int64_t{9}) {
    return gs_fatal(st, int64_t{1}, "unexpected CONTINUATION");
  } else {
    return st;
  }
}

/// Cancel every live handler watcher and release every waiting emit.
// local
// effects: (!actors !e)
[[nodiscard]] bool gs_cancel_all(GsConn st, std::vector<int64_t> ks) {
  if (al_list_empty(ks)) {
    return true;
  } else {
    (void)(gs_drop(st, al_head(ks)));
    return gs_cancel_all(st, al_tail(ks));
  }
}

/// Reset the wire batch after a successful write without copying an already-empty state.
// local
// effects: !e
[[nodiscard]] GsConn gs_clear_out(GsConn st) {
  if (al_is_null(st.wbuf)) {
    return st;
  } else {
    return gsconn_with_wbytes(gsconn_with_wbuf(st, nullptr), int64_t{0});
  }
}

/// Flush the output buffer under budget ms (at least 1).
// local
// effects: (!io !actors !try !e)
[[nodiscard]] bool gs_write_out_ms(GsConn st, int64_t ms) {
  const auto wb = st.wbuf;
  if (al_is_null(wb)) {
    return true;
  } else {
    return al_truthy(gs::gs_write_loop_impl(
      st.tr,
      al_bytes_concat(al_reverse(wb)),
      int64_t{0},
      ((ms < int64_t{1}) ? int64_t{1} : ms)
    ));
  }
}

/// Try to deliver already queued frames on input failure without holding teardown behind a slow peer.
// local
// effects: (!io !actors !try !e)
[[nodiscard]] std::optional<GsConn> gs_input_closed(GsConn st) {
  (void)(gs_write_out_ms(st, int64_t{1000}));
  (void)(gs_shutdown(st));
  return std::nullopt;
}

/// Flush the output buffer: bounded by the preface deadline until SETTINGS arrived, then 10 s per chunk.
// local
// effects: (!io !actors !try !e)
[[nodiscard]] bool gs_write_out(GsConn st) {
  return gs_write_out_ms(
    st,
    al_if(al_truthy(st.got_settings), [&]() { return int64_t{10000}; }, [&]() { return gc::ms_until(st.preface_until, net::acr_monotonic_ns()); })
  );
}

/// Tear the connection down: cancel handlers, stop idle watchers and close the transport exactly once.
// local
// effects: (!io !actors !try !e)
[[nodiscard]] bool gs_shutdown(GsConn st) {
  (void)(gs_cancel_all(st, al_map_keys(st.streams)));
  (void)(gs_stop_idle(st.idle));
  return al_truthy(gt::tr_close(st.tr));
}

/// Stop every idle pooled watcher.
// local
// effects: !actors
[[nodiscard]] bool gs_stop_idle(std::vector<AlPid<GsWatchMsg>> ws) {
  if (al_list_empty(ws)) {
    return true;
  } else {
    (void)(al_send(al_head(ws), GsWatchCancel{int64_t{0}}));
    return gs_stop_idle(al_tail(ws));
  }
}

/// Connection error: queue GOAWAY with code and detail, write it (1 s budget: the peer may be the
/// reason the connection is going away), and tear down (always nil).
// local
// effects: (!io !actors !try !e)
[[nodiscard]] std::optional<GsConn> gs_fatal(GsConn st, int64_t code, std::string detail) {
  const auto st1 = gs_push(st, h2::acr_h2_frame_goaway(st.last_sid, code, detail));
  (void)(gs_write_out_ms(st1, int64_t{1000}));
  (void)(gs_shutdown(st1));
  return std::nullopt;
}

/// Idle budget of a connection in nanoseconds.
// local
// effects: !e
[[nodiscard]] int64_t gs_idle_ns(GsConn st) {
  return al_fx_mul(st.opts.idle_ms, int64_t{1000000});
}

/// True for a stream still waiting for its request (no END_STREAM yet, so no handler).
// local
[[nodiscard]] bool gs_awaiting_p(GsStream s) {
  return ((!al_truthy(s.remote_closed)) && al_is_null(s.watcher));
}

/// True for an incomplete request that received no bytes for the idle budget.
// local
[[nodiscard]] bool gs_stalled_p(GsStream s, int64_t now, int64_t idle_ns) {
  return (gs_awaiting_p(s) && (al_fx_add(s.rx_at, idle_ns) <= now));
}

/// Expire all due RPCs and cancel stalled requests before processing another frame or handler output.
// local
// effects: (!actors !e)
[[nodiscard]] GsConn gs_expire_due(GsConn st, std::vector<int64_t> keys, int64_t now) {
  if (al_list_empty(keys)) {
    return st;
  } else {
    const auto sid = al_head(keys);
    const auto s = al_get(st.streams, sid);
    return gs_expire_due(
      [&]() -> AlVal {
        if (gs_expired_p(s, now)) {
          return gs_expire(st, sid, s);
        } else if (gs_stalled_p(s, now, gs_idle_ns(st))) {
          if (al_truthy(s.resp_started)) {
            return gs_reset(st, sid, int64_t{8});
          } else {
            return gs_reject(st, sid, false, int64_t{1}, "request idle timeout");
          }
        } else {
          return st;
        }
      }(),
      al_tail(keys),
      now
    );
  }
}

/// Recheck expiry after a blocking receive, before accepting new work for any stream.
// local
// effects: (!io !actors !e)
[[nodiscard]] GsConn gs_check_deadlines(GsConn st) {
  return gs_expire_due(st, al_map_keys(st.streams), net::acr_monotonic_ns());
}

/// Bound the next blocking operation by the earliest RPC deadline or stalled-request cutoff.
// local
[[nodiscard]] int64_t gs_next_deadline(std::unordered_map<int64_t, GsStream> streams, std::vector<int64_t> keys, int64_t until, int64_t idle_ns) {
  if (al_list_empty(keys)) {
    return until;
  } else {
    const auto s = al_get(streams, al_head(keys));
    const auto d = s.deadline;
    const auto u1 = al_if((d > int64_t{0}), [&]() { return gc::imin(until, d); }, [&]() { return until; });
    const auto u2 = al_if(gs_awaiting_p(s), [&]() { return gc::imin(u1, al_fx_add(s.rx_at, idle_ns)); }, [&]() { return u1; });
    return gs_next_deadline(streams, al_tail(keys), u2, idle_ns);
  }
}

/// True when some stream's handler is still running: the connection then never counts as idle.
// local
[[nodiscard]] bool gs_busy_p(std::unordered_map<int64_t, GsStream> streams, std::vector<int64_t> keys) {
  if (al_list_empty(keys)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto s = al_get(streams, al_head(keys));
    return ((!al_is_null(s.watcher)) && (!al_truthy(s.finished)));
  }())) {
    return true;
  } else {
    return gs_busy_p(streams, al_tail(keys));
  }
}

/// Retract a timed-out emit, leaving a later emit's waiter untouched.
// local
// effects: (!actors !e)
[[nodiscard]] GsConn gs_cancel_emit(GsConn st, int64_t sid, int64_t token) {
  const auto s = al_map_get_or(st.streams, sid, nullptr);
  if (al_is_null(s)) {
    return st;
  } else {
    const auto w = s.waiter;
    if ((!al_is_null(w)) && (al_tail(w) == token)) {
      return gs_reset(st, sid, int64_t{8});
    } else {
      return st;
    }
  }
}

/// Forget a watcher that exited, freeing its in-flight slot. A stream it was still running fails with UNKNOWN,
/// so a stream handed to a watcher that died first never waits for its deadline.
// local
// effects: (!actors !e)
[[nodiscard]] GsConn gs_watcher_down(GsConn st, AlPid<GsWatchMsg> w) {
  if (!(al_has(st.watchers, w))) {
    return st;
  } else {
    const auto sid = al_get(st.watchers, w);
    const auto st1 = gsconn_with_idle(
      gsconn_with_watchers(st, al_del(st.watchers, w)),
      gs_without(st.idle, w, {})
    );
    const auto s = al_map_get_or(st1.streams, sid, nullptr);
    if (al_is_null(s) || (!(al_equal(s.watcher, w)))) {
      return st1;
    } else {
      return gs_on_finish(gs_detach(st1, sid, w), sid, int64_t{2}, "handler crashed", "", false, {});
    }
  }
}

/// ws without w.
// local
[[nodiscard]] std::vector<AlPid<GsWatchMsg>> gs_without(std::vector<AlPid<GsWatchMsg>> ws, AlPid<GsWatchMsg> w, std::vector<AlPid<GsWatchMsg>> acc) {
  if (al_list_empty(ws)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(ws), w)) {
    return gs_without(al_tail(ws), w, acc);
  } else {
    return gs_without(al_tail(ws), w, al_cons(al_head(ws), acc));
  }
}

/// Coalesce small writes across ready events in FIFO order, without waiting for more work. The
/// turn and byte caps bound control-frame delay; a full TLS plaintext record flushes immediately.
// local
// effects: (!io !actors !e !try)
[[nodiscard]] AlSym gs_loop(GsConn st, AlPid<GsReadAck> reader, int64_t seen, int64_t turn) {
  const auto now = net::acr_monotonic_ns();
  const auto init = (!al_truthy(st.got_settings));
  const auto in_cont = (!(st.cont_sid == int64_t{0}));
  const auto cont_until = al_if(al_truthy(in_cont), [&]() { return al_fx_add(st.cont_at, int64_t{2000000000}); }, [&]() { return int64_t{0}; });
  const auto s0 = gs_expire_due(st, al_map_keys(st.streams), now);
  const auto sendable = gs_sendable_p(s0, al_map_keys(s0.streams));
  const auto s1 = al_if(al_truthy(sendable), [&]() { return gs_drain(s0); }, [&]() { return s0; });
  const auto ss = s1.streams;
  const auto keys = al_map_keys(ss);
  const auto busy = gs_busy_p(ss, keys);
  const auto s = al_if((al_truthy(busy) || (!(s1.activity == seen))), [&]() { return gsconn_with_progress_at(s1, now); }, [&]() { return s1; });
  const auto idle_ns = gs_idle_ns(s);
  const auto idle_at = al_fx_add(s.progress_at, idle_ns);
  const auto base_until = al_if(al_truthy(init), [&]() { return s.preface_until; }, [&]() { return idle_at; });
  const auto batch = ((turn > int64_t{0}) && (s.wbytes > int64_t{0}) && (s.wbytes < int64_t{16384}));
  const auto until = [&]() -> AlVal {
    if (al_truthy(batch) || (al_truthy(sendable) && gs_sendable_p(s, keys))) {
      return now;
    } else {
      return gs_next_deadline(
        ss,
        keys,
        al_if(al_truthy(in_cont), [&]() { return gc::imin(base_until, cont_until); }, [&]() { return base_until; }),
        idle_ns
      );
    }
  }();
  if (al_truthy(init) && (now >= s.preface_until)) {
    (void)(gs_shutdown(s));
    return al_sym("preface-timeout");
  } else if (al_truthy(in_cont) && (now >= cont_until)) {
    (void)(gs_fatal(s, int64_t{1}, "header block timeout"));
    return al_sym("header-timeout");
  } else if ((!al_truthy(init)) && (!al_truthy(busy)) && (now >= idle_at)) {
    (void)(gs_fatal(s, int64_t{0}, "idle timeout"));
    return al_sym("idle-timeout");
  } else if ((!al_truthy(batch)) && (!gs_write_out(s))) {
    (void)(gs_shutdown(s));
    return al_sym("write-failed");
  } else {
    const GsConn s2 = al_if(al_truthy(batch), [&]() { return s; }, [&]() { return gs_clear_out(s); });
    const std::optional<GsConn> r = [&]() -> AlVal {
      const auto xar_msg = al_recv_timeout(gc::ms_until(until, net::acr_monotonic_ns())); // recv-match
      if (al_is_null(xar_msg)) {
        if (!al_truthy(batch)) {
          return s2;
        } else if (gs_write_out(s2)) {
          return gs_clear_out(s2);
        } else {
          (void)(gs_shutdown(s2));
          return nullptr;
        }
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (const auto* xar_v = al_get_if<GsInFrame>(xar_m)) {
          const auto frame = xar_v->frame;
          const auto at_ns = xar_v->at_ns;
          if (al_truthy(gt::grpc_send(reader, GsReadNext{}))) {
            return gs_on_frame(gs_check_deadlines(s2), frame, at_ns);
          } else {
            return gs_input_closed(s2);
          }
        }
        if (const auto* xar_v = al_get_if<GsInEnd>(xar_m)) {
          const auto code = xar_v->code;
          const auto detail = xar_v->detail;
          if (code == int64_t{0}) {
            return gs_input_closed(s2);
          } else {
            return gs_fatal(s2, code, detail);
          }
        }
        if (al_is_pair(xar_m) &&
          al_eq(al_head(xar_m), al_sym("down")) &&
          (al_is_pair(al_tail(xar_m)) &&
            (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
          const auto p = al_head(al_tail(xar_m));
          if (al_equal(p, reader)) {
            return gs_input_closed(s2);
          }
        }
        if (al_is_pair(xar_m) &&
          al_eq(al_head(xar_m), al_sym("down")) &&
          (al_is_pair(al_tail(xar_m)) &&
            (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
          const auto p = al_head(al_tail(xar_m));
          return gs_watcher_down(s2, p);
        }
        if (const auto* xar_v = al_get_if<GsEmit>(xar_m)) {
          const auto sid = xar_v->sid;
          const auto data = xar_v->data;
          const auto reply_to = xar_v->reply_to;
          const auto token = xar_v->token;
          return gs_on_emit(gs_check_deadlines(s2), sid, data, reply_to, token);
        }
        if (const auto* xar_v = al_get_if<GsEmitCancel>(xar_m)) {
          const auto sid = xar_v->sid;
          const auto token = xar_v->token;
          return gs_cancel_emit(s2, sid, token);
        }
        if (const auto* xar_v = al_get_if<GsPull>(xar_m)) {
          const auto sid = xar_v->sid;
          const auto reply_to = xar_v->reply_to;
          const auto token = xar_v->token;
          return gs_on_pull(gs_check_deadlines(s2), sid, reply_to, token);
        }
        if (const auto* xar_v = al_get_if<GsPullCancel>(xar_m)) {
          const auto sid = xar_v->sid;
          const auto token = xar_v->token;
          return gs_cancel_pull(s2, sid, token);
        }
        if (const auto* xar_v = al_get_if<GsFinish>(xar_m)) {
          const auto sid = xar_v->sid;
          const auto status = xar_v->status;
          const auto message = xar_v->message;
          const auto payload = xar_v->payload;
          const auto unary = xar_v->unary;
          const auto md = xar_v->trailers;
          return gs_on_finish(
            gs_finished_by(gs_check_deadlines(s2), sid),
            sid,
            status,
            message,
            payload,
            al_truthy(unary),
            md
          );
        }
        if (const auto* xar_v = al_get_if<GsWatchIdle>(xar_m)) {
          const auto w = xar_v->w;
          return gs_watcher_idle(s2, w);
        }
        if (const auto* xar_v = al_get_if<GsStop>(xar_m)) {
          (void)xar_v;
          return gs_fatal(s2, int64_t{0}, "server shutdown");
        }
        return nullptr;
      }
    }();
    if (al_is_null(r)) {
      return al_sym("closed");
    } else if (al_truthy(r.goaway_in) && (al_len(r.streams) == int64_t{0})) {
      (void)(gs_write_out_ms((*r), int64_t{1000}));
      (void)(gs_shutdown((*r)));
      return al_sym("goaway");
    } else {
      return gs_loop(
        (*r),
        reader,
        s.activity,
        al_if(al_truthy(batch), [&]() { return al_fx_sub(turn, int64_t{1}); }, [&]() { return int64_t{8}; })
      );
    }
  }
}

/// Run one server connection: spawn its frame reader, send SETTINGS and the connection window
/// increment, then enter the coordinator loop.
// local
// effects: (!io !actors !e !try)
[[nodiscard]] AlSym gs_conn_run(h2::H2transport tr, GsDisp dispatch, std::unordered_map<std::string, int64_t> paths, GrpcServerOpts opts, std::string peer_cert) {
  const AlPid<GsMsg> me = al_self();
  const auto now = net::acr_monotonic_ns();
  const auto until = al_fx_add(now, int64_t{2000000000});
  const AlPid<GsReadAck> reader = al_spawn([=]() -> AlVal {
    (void)(al_monitor(me));
    (void)(gt::tr_watch(tr));
    return gs_reader_preface(tr, "", me);
  }, nullptr);
  const auto init = al_cat(h2::acr_h2_frame_settings(
    al_list(
      al_cons(int64_t{3}, opts.max_streams),
      al_cons(int64_t{4}, gs_stream_window()),
      al_cons(int64_t{6}, int64_t{65536})
    )
  ), h2::acr_h2_frame_window_update(int64_t{0}, al_fx_sub(gs_conn_window(), int64_t{65535})));
  const auto st = make_gsconn(
    tr,
    h2::acr_h2_hpack_new(int64_t{4096}),
    h2::acr_h2_hpack_new(int64_t{4096}),
    AlMap{},
    int64_t{0},
    int64_t{0},
    nullptr,
    nullptr,
    gs_conn_window(),
    int64_t{0},
    int64_t{65535},
    int64_t{65535},
    int64_t{16384},
    nullptr,
    nullptr,
    al_list(init),
    al_len(init),
    dispatch,
    paths,
    opts,
    peer_cert,
    until,
    int64_t{0},
    now,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    AlMap{},
    nullptr,
    gc::gs_flood_new()
  );
  (void)(al_monitor(reader));
  return gs_loop(st, reader, int64_t{0}, int64_t{0});
}

/// Live connections per server.
// local
[[nodiscard]] int64_t gs_conn_cap() {
  return int64_t{256};
}

/// Ask every connection coordinator to stop.
// local
// effects: (!actors !try)
[[nodiscard]] bool gs_stop_conns(std::vector<AlPid<GsMsg>> ks) {
  if (al_list_empty(ks)) {
    return true;
  } else {
    if (al_truthy(gt::grpc_send(al_head(ks), GsStop{}))) {
      (void)(nullptr);
    } else {
      (void)(sup::exit_actor(al_head(ks), al_sym("kill")));
    }
    return gs_stop_conns(al_tail(ks));
  }
}

/// Forget a coordinator that went down; one that did not exit normally may not have closed its
/// transport, so a helper actor closes it (without blocking the manager on an unresponsive transport).
// local
// effects: (!io !actors !try)
[[nodiscard]] GsConns gs_conn_down(GsConns conns, AlPid<GsMsg> p, AlSym reason) {
  if (!(al_has(conns, p))) {
    return conns;
  } else {
    const auto tr = al_get(conns, p);
    if (al_eq(reason, al_sym("normal"))) {
      (void)(nullptr);
    } else {
      (void)(al_spawn([=]() -> AlVal {
        return gt::tr_close(tr);
      }, nullptr));
    }
    return al_del(conns, p);
  }
}

/// Drain after stop: refuse late-accepted transports and wait (bounded by deadline-ns) until every
/// acceptor loop reported done and every connection is down.
// local
// effects: (!io !actors !try !e)
[[nodiscard]] bool gs_mgr_drain(GsMgr m, int64_t deadline_ns) {
  const auto left = al_fx_div(al_fx_sub(deadline_ns, net::acr_monotonic_ns()), int64_t{1000000});
  const auto done = ((al_len(m.conns) == int64_t{0}) && (m.loops <= int64_t{0}));
  if (al_truthy(done) || (left <= int64_t{0})) {
    return al_truthy(done);
  } else {
    const auto xar_msg = al_recv_timeout(left); // recv-match
    if (al_is_null(xar_msg)) {
      return gs_mgr_drain(m, deadline_ns);
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (false) {
        (void)(gt::grpc_send(acceptor, gs::gsacceptacked(deadline, nullptr)));
        return gs_mgr_drain(m, deadline_ns);
      }
      if (false) {
        return gs_mgr_drain(gsmgr_with_loops(m, al_fx_sub(m.loops, int64_t{1})), deadline_ns);
      }
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        const auto reason = al_head(al_tail(al_tail(xar_m)));
        return gs_mgr_drain(gsmgr_with_conns(m, gs_conn_down(m.conns, p, reason)), deadline_ns);
      }
      return false;
    }
  }
}

/// Admit one handed-off transport: spawn and monitor its coordinator unless the server is at its
/// connection cap or the offer already expired; the acceptor closes the transport when not owned.
// local
// effects: (!io !actors !e !try)
[[nodiscard]] GsMgr gs_mgr_admit(GsMgr m, h2::H2transport tr, std::string pc, AlPid<gs::Gsacceptack> acceptor, int64_t deadline) {
  if ((!(net::acr_monotonic_ns() < deadline)) || (al_len(m.conns) >= gs_conn_cap())) {
    (void)(gt::grpc_send(acceptor, gs::gsacceptacked(deadline, nullptr)));
    return m;
  } else {
    const auto dispatch = m.routes_dispatch;
    const auto paths = m.routes_paths;
    const auto opts = m.opts;
    const AlPid<GsMsg> c = al_spawn([=]() -> AlVal {
      return gs_conn_run(tr, dispatch, paths, opts, pc);
    }, nullptr);
    (void)(al_monitor(c));
    if (al_truthy(gt::grpc_send(acceptor, gs::gsacceptacked(deadline, true)))) {
      (void)(nullptr);
    } else if (al_truthy(gt::grpc_send(c, GsStop{}))) {
      (void)(nullptr);
    } else {
      (void)(sup::exit_actor(c, al_sym("kill")));
    }
    return gsmgr_with_conns(m, al_put(m.conns, c, tr));
  }
}

/// Manager loop: spawns and monitors one coordinator per accepted transport and stops them all on
/// GsMgrStop, replying once draining completes.
// local
// effects: (!io !actors !e !try)
[[nodiscard]] AlSym gs_mgr_loop(GsMgr m) {
  const auto xar_msg = al_recv(); // recv-match
  if (false) {
    return gs_mgr_loop(gs_mgr_admit(m, tr, pc, acceptor, deadline));
  }
  if (false) {
    return gs_mgr_loop(gsmgr_with_loops(m, al_fx_sub(m.loops, int64_t{1})));
  }
  if (al_is_pair(xar_msg) &&
    al_eq(al_head(xar_msg), al_sym("down")) &&
    (al_is_pair(al_tail(xar_msg)) &&
      (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
    const auto p = al_head(al_tail(xar_msg));
    const auto reason = al_head(al_tail(al_tail(xar_msg)));
    return gs_mgr_loop(gsmgr_with_conns(m, gs_conn_down(m.conns, p, reason)));
  }
  if (false) {
    (void)(gs_stop_conns(al_map_keys(m.conns)));
    const auto ok = gs_mgr_drain(
      m,
      al_fx_add(net::acr_monotonic_ns(), al_fx_mul(al_fx_add(m.opts.handshake_ms, int64_t{3000}), int64_t{1000000}))
    );
    (void)(gt::grpc_send(reply_to, gs::gsmgrstopped(ok)));
    return al_sym("stopped");
  }
  return {};
}

/// Spawn the server manager actor expecting loops acceptor-loop done reports.
// local
// effects: (!io !actors !e !try)
[[nodiscard]] AlPid<gs::Gsmgrmsg> gs_spawn_mgr(GsDisp dispatch, std::unordered_map<std::string, int64_t> paths, GrpcServerOpts opts, int64_t loops) {
  return al_spawn([=]() -> AlVal {
    return gs_mgr_loop(make_gsmgr(dispatch, paths, opts, AlMap{}, loops));
  }, nullptr);
}

/// Bind port (0 picks an ephemeral one) and run an h2c server over a dispatch source; nil when the
/// port cannot be bound.
// local
// effects: (!io !actors !e !try)
[[nodiscard]] std::optional<GrpcServer> gs_start_h2c(int64_t port, GsDisp disp, std::unordered_map<std::string, int64_t> paths, GrpcServerOpts opts) {
  const auto lr = net::acr_tcp_listen_opt(port);
  if (al_is_null(lr)) {
    return std::nullopt;
  } else {
    const auto lfd = al_head(lr);
    const auto mgr = gs_spawn_mgr(disp, paths, gs_norm_opts(opts), int64_t{1});
    (void)(al_spawn([=]() -> AlVal {
      (void)(al_monitor(mgr));
      return gs::gs_tcp_accept_loop(lfd, mgr);
    }, nullptr));
    return make_grpcserver(lfd, al_tail(lr), mgr);
  }
}

/// Start a cleartext h2c gRPC server dispatching through a statically effect-checked thunk: paths
/// names every method the server answers (anything else is UNIMPLEMENTED) and dispatch starts the
/// method at path in its handler actor. No dynamic dispatch, whatever capabilities the handlers use.
// effects: (!io !actors !e !try)
[[nodiscard]] std::optional<GrpcServer> grpc_server_start_dispatch_opts(int64_t port, GsDispatchOf dispatch, std::unordered_map<std::string, bool> paths, GrpcServerOpts opts) {
  return gs_start_h2c(
    port,
    make_gsdisp(dispatch, grpc_new_routes(), nullptr),
    bool_paths_to_modes(paths),
    opts
  );
}

/// Start a cleartext h2c gRPC server on port (0 picks an ephemeral port) with explicit bounds.
// effects: (!io !actors !e !try)
[[nodiscard]] std::optional<GrpcServer> grpc_server_start_opts(int64_t port, GrpcRoutesOf routes, GrpcServerOpts opts) {
  return gs_start_h2c(port, make_gsdisp(gs_no_dispatch, routes, true), route_paths(routes), opts);
}

/// Start a cleartext h2c gRPC server with default bounds.
// effects: (!io !actors !e !try)
[[nodiscard]] std::optional<GrpcServer> grpc_server_start(int64_t port, GrpcRoutesOf routes) {
  return grpc_server_start_opts(port, routes, grpc_default_server_opts());
}

/// Bind port and run a TLS 1.3 ALPN h2 server over a dispatch source: the options are parsed once and
/// one accept loop hands every socket to its own handshake actor. nil on invalid options or bind failure.
// local
// effects: (!io !fs-ro !actors !e !try)
[[nodiscard]] std::optional<GrpcServer> gs_start_tls(int64_t port, GsDisp disp, std::unordered_map<std::string, int64_t> paths, std::string cert_der, std::string key, std::unordered_map<AlSym, std::string> topts, GrpcServerOpts opts) {
  const auto o = gs_norm_opts(opts);
  const auto tmo = gs::gs_hs_ms_impl(topts, o.handshake_ms);
  const auto cfg = [&]() -> AlVal {
    if (al_truthy(gs::tls_opts_ok_impl(key, cert_der, topts)) && (tmo > int64_t{0})) {
      const auto r = al_try([=]() -> std::optional<tls::Tlsservercfg> {
        return tls::acr_tls_server_cfg_opts(cert_der, key, al_put(topts, al_sym("alpn"), "h2"));
      });
      if (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok"))) {
        return al_at_c<1>(r);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(cfg)) {
    return std::nullopt;
  } else {
    const auto lr = net::acr_tcp_listen_opt(port);
    if (al_is_null(lr)) {
      return std::nullopt;
    } else {
      const auto lfd = al_head(lr);
      const auto mgr = gs_spawn_mgr(disp, paths, o, int64_t{1});
      (void)(al_spawn([=]() -> AlVal {
        (void)(al_monitor(mgr));
        return gs::gs_tls_accept_loop(lfd, cfg, tmo, mgr, AlMap{});
      }, nullptr));
      return make_grpcserver(lfd, al_tail(lr), mgr);
    }
  }
}

/// Start a TLS 1.3 ALPN h2 gRPC server dispatching through a statically effect-checked thunk: cert-der
/// and key (32-byte Ed25519 seed or P-256 scalar per 'key-kind) plus acr-tls-accept-opts options
/// ('cipher-pref, 'client-ca-pem, 'require-client-cert for mTLS, 'timeout-ms); ALPN is always "h2".
// effects: (!io !fs-ro !actors !e !try)
[[nodiscard]] std::optional<GrpcServer> grpc_server_start_dispatch_tls_opts(int64_t port, GsDispatchOf dispatch, std::unordered_map<std::string, bool> paths, std::string cert_der, std::string key, std::unordered_map<AlSym, std::string> topts, GrpcServerOpts opts) {
  return gs_start_tls(
    port,
    make_gsdisp(dispatch, grpc_new_routes(), nullptr),
    bool_paths_to_modes(paths),
    cert_der,
    key,
    topts,
    opts
  );
}

/// Start a TLS 1.3 ALPN h2 gRPC server from a route table, with explicit bounds.
// effects: (!io !fs-ro !actors !e !try)
[[nodiscard]] std::optional<GrpcServer> grpc_server_start_tls_opts(int64_t port, GrpcRoutesOf routes, std::string cert_der, std::string key, std::unordered_map<AlSym, std::string> topts, GrpcServerOpts opts) {
  return gs_start_tls(
    port,
    make_gsdisp(gs_no_dispatch, routes, true),
    route_paths(routes),
    cert_der,
    key,
    topts,
    opts
  );
}

/// Start a TLS 1.3 ALPN h2 gRPC server with default bounds.
// effects: (!io !fs-ro !actors !e !try)
[[nodiscard]] std::optional<GrpcServer> grpc_server_start_tls(int64_t port, GrpcRoutesOf routes, std::string cert_der, std::string key, std::unordered_map<AlSym, std::string> topts) {
  return grpc_server_start_tls_opts(
    port,
    routes,
    cert_der,
    key,
    topts,
    grpc_default_server_opts()
  );
}

/// Bound port of a running server.
[[nodiscard]] int64_t grpc_server_port(GrpcServer srv) {
  return srv.port;
}

/// Stop a server: close the listener, GOAWAY and close every connection, and wait until acceptors and
/// connections are gone; t on a timely shutdown. The caller's mailbox is left exactly as it was.
// effects: (!io !actors)
[[nodiscard]] bool grpc_server_stop(GrpcServer srv) {
  const AlPid<gs::Gsmgrreply> me = al_self();
  const auto mgr = srv.mgr;
  (void)(net::acr_tcp_close(srv.lfd));
  (void)(al_monitor(mgr));
  (void)(al_send(mgr, gs::gsmgrstop(me)));
  const auto xar_msg = al_recv_timeout(int64_t{30000}); // recv-match
  if (al_is_null(xar_msg)) {
    return false;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (false) {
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
            if (al_equal(p, mgr)) {
              xar_mdone = true;
              (void)(true);
            }
          }
        }
      }
      return al_truthy(ok);
    }
    if (al_is_pair(xar_m) &&
      al_eq(al_head(xar_m), al_sym("down")) &&
      (al_is_pair(al_tail(xar_m)) &&
        (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
      const auto p = al_head(al_tail(xar_m));
      if (al_equal(p, mgr)) {
        return false;
      }
    }
    return false;
  }
}

/// Connect a cleartext h2c gRPC client to host:port; nil on failure.
// effects: (!io !actors)
[[nodiscard]] std::optional<GrpcClient> grpc_connect(std::string host, int64_t port) {
  return gs::grpc_connect_impl(host, port);
}

/// Connect a gRPC client over TLS 1.3 offering only ALPN "h2".
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<GrpcClient> grpc_connect_tls(std::string host, int64_t port, std::string sni, std::unordered_map<AlSym, std::string> opts) {
  return gs::grpc_connect_tls_impl(host, port, sni, opts);
}

/// Execute a raw gRPC call under one deadline.
// effects: (!io !actors)
[[nodiscard]] GrpcStreamResponse grpc_call_raw(GrpcClient c, std::string path, std::string body, std::unordered_map<std::string, std::string> md, int64_t timeout_ms) {
  return gs::grpc_call_raw_impl(grpcclient_h2(c), path, body, md, timeout_ms);
}

/// Perform a server-streaming call returning every response message.
// effects: (!io !actors)
[[nodiscard]] GrpcStreamResponse grpc_call_stream(GrpcClient c, std::string service, std::string method, std::string req, std::unordered_map<std::string, std::string> md, int64_t timeout_ms) {
  return gs::grpc_call_stream_impl(c, service, method, req, md, timeout_ms);
}

/// Perform a unary call: a successful response must carry exactly one message.
// effects: (!io !actors)
[[nodiscard]] GrpcResponse grpc_call(GrpcClient c, std::string service, std::string method, std::string req, std::unordered_map<std::string, std::string> md, int64_t timeout_ms) {
  return gs::grpc_call_impl(c, service, method, req, md, timeout_ms);
}

/// Rotate the client's TLS sending keys; nil on h2c.
// effects: !actors
[[nodiscard]] bool grpc_rekey(GrpcClient c, bool request_peer) {
  return al_truthy(gs::grpc_rekey_impl(c, request_peer));
}

/// Close a client and confirm transport closure.
// effects: (!io !actors)
[[nodiscard]] bool grpc_close(GrpcClient c) {
  return al_truthy(gs::grpc_close_impl(c));
}

/// Connect a cleartext h2c multiplexed streaming gRPC client.
// effects: (!io !actors !try)
[[nodiscard]] std::optional<GrpcStreamConn> grpc_stream_connect(std::string host, int64_t port) {
  return gs::grpc_stream_connect(host, port);
}

/// Connect a cleartext h2c multiplexed streaming gRPC client with explicit message size bounds.
// effects: (!io !actors !try)
[[nodiscard]] std::optional<GrpcStreamConn> grpc_stream_connect_opts(std::string host, int64_t port, int64_t max_recv, int64_t max_send) {
  return gs::grpc_stream_connect_opts(host, port, max_recv, max_send);
}

/// Connect a TLS 1.3 ALPN h2 multiplexed streaming gRPC client.
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<GrpcStreamConn> grpc_stream_connect_tls(std::string host, int64_t port, std::string sni, std::unordered_map<AlSym, std::string> opts) {
  return gs::grpc_stream_connect_tls(host, port, sni, opts);
}

/// Connect a TLS 1.3 ALPN h2 multiplexed streaming gRPC client with explicit message size bounds.
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<GrpcStreamConn> grpc_stream_connect_tls_opts(std::string host, int64_t port, std::string sni, std::unordered_map<AlSym, std::string> opts, int64_t max_recv, int64_t max_send) {
  return gs::grpc_stream_connect_tls_opts(host, port, sni, opts, max_recv, max_send);
}

/// Open a bidirectional streaming RPC on conn.
// effects: (!io !actors)
[[nodiscard]] std::optional<GrpcClientStream> grpc_open_bidi(GrpcStreamConn conn, std::string service, std::string method, std::unordered_map<std::string, std::string> md, int64_t timeout_ms) {
  return gs::grpc_open_bidi(conn, service, method, md, timeout_ms);
}

/// Open a client-streaming RPC on conn.
// effects: (!io !actors)
[[nodiscard]] std::optional<GrpcClientStream> grpc_open_client_stream(GrpcStreamConn conn, std::string service, std::string method, std::unordered_map<std::string, std::string> md, int64_t timeout_ms) {
  return gs::grpc_open_client_stream(conn, service, method, md, timeout_ms);
}

/// Send one framed payload message on an open client/bidi stream.
// effects: (!io !actors)
[[nodiscard]] bool grpc_client_send(GrpcClientStream cs, std::string payload) {
  return al_truthy(gs::grpc_client_send(cs, payload));
}

/// Half-close the client send side (END_STREAM) on an open client/bidi stream.
// effects: (!io !actors)
[[nodiscard]] bool grpc_client_close_send(GrpcClientStream cs) {
  return al_truthy(gs::grpc_client_close_send(cs));
}

/// Receive the next framed server message (or EOF/error) on an open client/bidi stream.
// effects: (!io !actors)
[[nodiscard]] GrpcRecvItem grpc_client_recv(GrpcClientStream cs) {
  return gs::grpc_client_recv(cs);
}

/// Receive the next framed server message (or EOF/error) within timeout-ms.
// effects: (!io !actors)
[[nodiscard]] GrpcRecvItem grpc_client_recv_timeout(GrpcClientStream cs, int64_t timeout_ms) {
  return gs::grpc_client_recv_timeout(cs, timeout_ms);
}

/// Cancel an active client/bidi stream with HTTP/2 RST_STREAM(CANCEL).
// effects: !actors
[[nodiscard]] bool grpc_client_cancel(GrpcClientStream cs) {
  return al_truthy(gs::grpc_client_cancel(cs));
}

/// Await stream completion and return final gRPC status, message, trailers, and any unread messages.
// effects: (!io !actors)
[[nodiscard]] GrpcStreamResponse grpc_client_finish(GrpcClientStream cs) {
  return gs::grpc_client_finish(cs);
}

/// Rotate TLS sending keys on a streaming client connection.
// effects: !actors
[[nodiscard]] bool grpc_stream_rekey(GrpcStreamConn conn, bool request_peer) {
  return al_truthy(gs::grpc_stream_rekey(conn, request_peer));
}

/// Gracefully close a streaming client connection.
// effects: (!io !actors !try)
[[nodiscard]] bool grpc_stream_close(GrpcStreamConn conn) {
  return al_truthy(gs::grpc_stream_close(conn));
}

}  // namespace acr_grpc

