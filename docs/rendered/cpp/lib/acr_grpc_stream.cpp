// [Alien pure view (cpp) | 125 fns, 22 structs | 74 effectful]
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

namespace acr_grpc_stream {

struct GsAcceptAcked;
using GsAcceptAck = std::variant<GsAcceptAcked>;
struct GsMgrStopped;
using GsMgrReply = std::variant<GsMgrStopped>;

// export: grpctlslink, make-grpctlslink, grpctlslink-transport, grpctlslink-ctl, grpctlslink-cipher, grpctlslink-alpn, grpctlslink-peer-cert, grpcstreamresponse, make-grpcstreamresponse, grpcstreamresponse-status, grpcstreamresponse-message, grpcstreamresponse-messages, grpcstreamresponse-headers, grpcstreamresponse-trailers, grpcrecvitem, grpcrecvmsg, grpcrecveof, grpcrecverr, grpcfeedres, grpcfeedres-buf, grpcfeedres-msgs, grpcfeedres-err, grpcinput, grpc-input-empty, grpc-input-pending-p, grpc-feed-frames, grpc-msgs-bytes, msgqueue, make-msgqueue, msgqueue-front, msgqueue-back, msgqueue-count, msgqueue-bytes, mq-empty, mq-empty-p, mq-push-one, mq-push-list, mq-pop, mq-peek, mq-to-list, mq-pressure-bytes, mq-max-queued-msgs, grpc-max-conn-buf, grpc-in-buffered, grpc-buf-sub, grpc-tls-link, grpc-h2-tls-transport, grpc-h2-start-tls, grpc-h2-connect-tls, grpc-h2-tls-rekey, grpc-status-name-impl, grpc-code-impl, gs-decode-frame-impl, gs-write-loop-impl, tls-opts-ok-impl, gs-hs-ms-impl, gsreadframe, gsrfok, gsrferr, gsrfeof, gs-read-frame-step, grpcresponse, make-grpcresponse, grpcresponse-status, grpcresponse-message, grpcresponse-payload, grpcresponse-headers, grpcresponse-trailers, grpcclient, make-grpcclient, grpcclient-h2, grpcclient-transport, grpcclient-ctl, grpcclient-authority, grpcclient-cipher, grpcclient-alpn, grpcclient-peer-cert, grpc-connect-impl, grpc-connect-tls-impl, grpc-call-raw-impl, grpc-call-stream-impl, grpc-call-impl, grpc-rekey-impl, grpc-close-impl, grpcstreamconn, grpcstreamconn-transport, grpcstreamconn-ctl, grpcstreamconn-authority, grpcstreamconn-cipher, grpcstreamconn-alpn, grpcstreamconn-peer-cert, grpcclientstream, grpcclientstream-sid, grpc-stream-connect, grpc-stream-connect-opts, grpc-stream-connect-tls, grpc-stream-connect-tls-opts, grpc-open-bidi, grpc-open-client-stream, grpc-client-send, grpc-client-close-send, grpc-client-recv, grpc-client-recv-timeout, grpc-client-cancel, grpc-client-finish, grpc-stream-rekey, grpc-stream-close, gsmgrmsg, gsmgraccept, gsmgracceptordone, gsmgrstop, gspoolmsg, gshsdone, gsacceptack, gsacceptacked, gsmgrreply, gsmgrstopped, gs-tcp-accept-loop, gs-tls-accept-loop

// namespace net = acr_net  (import acr_net)
// namespace h2 = acr_h2  (import acr_h2)
// namespace hp = acr_h2_hpack  (import acr_h2_hpack)
// namespace h2c = acr_h2_conn  (import acr_h2_conn)
// namespace tls = acr_tls  (import acr_tls)
// namespace pb = acr_proto  (import acr_proto)
// namespace sup = acr_supervisor  (import acr_supervisor)
// using namespace result  (import result)
// namespace gc = acr_grpc_codec  (import acr_grpc_codec)
// namespace gt = acr_grpc_tls  (import acr_grpc_tls)

/// An established TLS 1.3 ALPN h2 link: actor-backed H2 transport, writer control handle,
/// and negotiated cipher suite, ALPN protocol and peer certificate (DER, "" when none).
struct GrpcTlsLink {
  h2::H2transport transport;
  AlPid<gt::Grpctlsctl> ctl;
  int64_t cipher;
  std::string alpn;
  std::string peer_cert;
};

[[nodiscard]] inline GrpcTlsLink make_grpctlslink(h2::H2transport transport, AlPid<gt::Grpctlsctl> ctl, int64_t cipher, std::string alpn, std::string peer_cert) {
  return GrpcTlsLink{std::move(transport), std::move(ctl), std::move(cipher), std::move(alpn), std::move(peer_cert)};
}

/// Outcome of a unary call: status code, decoded grpc-message, response payload ("" unless OK),
/// initial response headers, and trailers.
struct GrpcResponse {
  int64_t status;
  std::string message;
  std::string payload;
  std::unordered_map<std::string, std::string> headers;
  std::unordered_map<std::string, std::string> trailers;
};

[[nodiscard]] inline GrpcResponse make_grpcresponse(int64_t status, std::string message, std::string payload, std::unordered_map<std::string, std::string> headers, std::unordered_map<std::string, std::string> trailers) {
  return GrpcResponse{std::move(status), std::move(message), std::move(payload), std::move(headers), std::move(trailers)};
}

/// A connected unary/server-streaming gRPC client over h2c or TLS 1.3 ALPN h2.
struct GrpcClient {
  h2::H2client h2;
  h2::H2transport transport;
  std::optional<AlPid<gt::Grpctlsctl>> ctl;
  std::string authority;
  int64_t cipher;
  std::string alpn;
  std::string peer_cert;
};

[[nodiscard]] inline GrpcClient make_grpcclient(h2::H2client h2, h2::H2transport transport, std::optional<AlPid<gt::Grpctlsctl>> ctl, std::string authority, int64_t cipher, std::string alpn, std::string peer_cert) {
  return GrpcClient{std::move(h2), std::move(transport), std::move(ctl), std::move(authority), std::move(cipher), std::move(alpn), std::move(peer_cert)};
}

/// Result of one O(N) cursor-based HTTP/2 frame read on a gRPC transport (zero per-read or per-frame O(N^2) copy).
struct GsRfOk {
  h2::H2frame frame;
  std::string buf;
  int64_t off;
};

struct GsRfErr {
  int64_t code;
  std::string detail;
};

struct GsRfEof {};

using GsReadFrame = std::variant<GsRfOk, GsRfErr, GsRfEof>;

/// Outcome of a streaming or client-streaming call: status code, decoded grpc-message,
/// received messages in order, initial response headers, and trailers.
struct GrpcStreamResponse {
  int64_t status;
  std::string message;
  std::vector<std::string> messages;
  std::unordered_map<std::string, std::string> headers;
  std::unordered_map<std::string, std::string> trailers;
};

[[nodiscard]] inline GrpcStreamResponse make_grpcstreamresponse(int64_t status, std::string message, std::vector<std::string> messages, std::unordered_map<std::string, std::string> headers, std::unordered_map<std::string, std::string> trailers) {
  return GrpcStreamResponse{std::move(status), std::move(message), std::move(messages), std::move(headers), std::move(trailers)};
}

/// One item received incrementally from a server or client gRPC stream.
struct GrpcRecvMsg {
  std::string payload;
};

struct GrpcRecvEof {};

struct GrpcRecvErr {
  int64_t code;
  std::string detail;
};

using GrpcRecvItem = std::variant<GrpcRecvMsg, GrpcRecvEof, GrpcRecvErr>;

/// Unfinished gRPC message. The prefix is at most four bytes; payload fragments are compacted in batches.
struct GrpcInput {
  std::string prefix;
  int64_t size;
  int64_t buffered;
  std::vector<std::string> blocks;
  std::vector<std::string> tail;
  int64_t tail_bytes;
};

[[nodiscard]] inline GrpcInput make_grpcinput(std::string prefix, int64_t size, int64_t buffered, std::vector<std::string> blocks, std::vector<std::string> tail, int64_t tail_bytes) {
  return GrpcInput{std::move(prefix), std::move(size), std::move(buffered), std::move(blocks), std::move(tail), std::move(tail_bytes)};
}

/// Result of feeding one DATA chunk into an incremental 5-byte gRPC frame decoder.
struct GrpcFeedRes {
  GrpcInput buf;
  std::vector<std::string> msgs;
  std::optional<std::pair<int64_t, std::string>> err;
};

[[nodiscard]] inline GrpcFeedRes make_grpcfeedres(GrpcInput buf, std::vector<std::string> msgs, std::optional<std::pair<int64_t, std::string>> err) {
  return GrpcFeedRes{std::move(buf), std::move(msgs), std::move(err)};
}

/// O(1) amortized two-list FIFO queue (front . rev-back) tracking message count and payload bytes.
struct MsgQueue {
  std::vector<std::string> front;
  std::vector<std::string> back;
  int64_t count;
  int64_t bytes;
};

[[nodiscard]] inline MsgQueue make_msgqueue(std::vector<std::string> front, std::vector<std::string> back, int64_t count, int64_t bytes) {
  return MsgQueue{std::move(front), std::move(back), std::move(count), std::move(bytes)};
}

/// One-shot replies isolate late admission, completion and reset messages from the next call.
struct GrpcCallDone {
  AlPid<AlBox<GrpcCallReply>> from;
  h2::H2result res;
};

using GrpcCallReply = std::variant<GrpcCallDone>;

/// Replies sent from the streaming client coordinator back to caller actors.
struct GcOpenRes {
  int64_t tok;
  int64_t sid;
};

struct GcBoolRes {
  int64_t tok;
  bool ok;
};

struct GcRecvRes {
  int64_t tok;
  GrpcRecvItem item;
};

struct GcFinishRes {
  int64_t tok;
  GrpcStreamResponse resp;
};

using GcReply = std::variant<GcOpenRes, GcBoolRes, GcRecvRes, GcFinishRes>;

/// Reader flow-control acknowledgement so the client frame reader delivers one frame at a time.
struct GcReadNext {};

using GcReadAck = std::variant<GcReadNext>;

/// Commands accepted by the streaming client connection coordinator actor.
struct GcInFrame {
  h2::H2frame frame;
};

struct GcInEnd {
  int64_t code;
  std::string detail;
};

struct GcOpen {
  std::string path;
  std::unordered_map<std::string, std::string> md;
  int64_t timeout_ms;
  AlPid<GcReply> reply_to;
  int64_t tok;
};

struct GcSend {
  int64_t sid;
  std::string payload;
  AlPid<GcReply> reply_to;
  int64_t tok;
};

struct GcSendCancel {
  int64_t sid;
  int64_t tok;
};

struct GcCloseSend {
  int64_t sid;
  AlPid<GcReply> reply_to;
  int64_t tok;
};

struct GcCloseSendCancel {
  int64_t sid;
  int64_t tok;
};

struct GcRecv {
  int64_t sid;
  AlPid<GcReply> reply_to;
  int64_t tok;
};

struct GcRecvCancel {
  int64_t sid;
  int64_t tok;
};

struct GcCancel {
  int64_t sid;
};

struct GcFinish {
  int64_t sid;
  AlPid<GcReply> reply_to;
  int64_t tok;
};

struct GcClose {
  AlPid<GcReply> reply_to;
  int64_t tok;
};

using GcMsg = std::variant<GcInFrame, GcInEnd, GcOpen, GcSend, GcSendCancel, GcCloseSend, GcCloseSendCancel, GcRecv, GcRecvCancel, GcCancel, GcFinish, GcClose>;

/// Multiplexed streaming gRPC client connection handle (supports concurrent bidi & client streams).
struct GrpcStreamConn {
  AlPid<GcMsg> coord;
  h2::H2transport transport;
  std::optional<AlPid<gt::Grpctlsctl>> ctl;
  std::string authority;
  int64_t cipher;
  std::string alpn;
  std::string peer_cert;
};

[[nodiscard]] inline GrpcStreamConn make_grpcstreamconn(AlPid<GcMsg> coord, h2::H2transport transport, std::optional<AlPid<gt::Grpctlsctl>> ctl, std::string authority, int64_t cipher, std::string alpn, std::string peer_cert) {
  return GrpcStreamConn{std::move(coord), std::move(transport), std::move(ctl), std::move(authority), std::move(cipher), std::move(alpn), std::move(peer_cert)};
}

/// Handle to one open client-streaming or bidirectional gRPC stream on a GrpcStreamConn.
struct GrpcClientStream {
  AlPid<GcMsg> coord;
  int64_t sid;
  int64_t deadline;
};

[[nodiscard]] inline GrpcClientStream make_grpcclientstream(AlPid<GcMsg> coord, int64_t sid, int64_t deadline) {
  return GrpcClientStream{std::move(coord), std::move(sid), std::move(deadline)};
}

/// Per-stream state tracked inside the streaming client connection coordinator.
struct GcStream {
  int64_t send_win;
  MsgQueue out;
  int64_t out_off;
  int64_t out_bytes;
  bool local_closing;
  bool local_closed;
  int64_t recv_win;
  int64_t unacked;
  bool headers_done;
  int64_t http_status;
  int64_t interim;
  int64_t clen;
  int64_t recv_bytes;
  std::unordered_map<std::string, std::string> headers;
  std::unordered_map<std::string, std::string> trailers;
  GrpcInput in_buf;
  MsgQueue in_msgs;
  bool done;
  int64_t status;
  std::string message;
  int64_t deadline;
  std::optional<std::pair<AlPid<GcReply>, int64_t>> send_waiter;
  std::optional<std::pair<AlPid<GcReply>, int64_t>> close_waiter;
  std::optional<std::pair<AlPid<GcReply>, int64_t>> recv_waiter;
  std::optional<std::pair<AlPid<GcReply>, int64_t>> finish_waiter;
};

[[nodiscard]] inline GcStream make_gcstream(int64_t send_win, MsgQueue out, int64_t out_off, int64_t out_bytes, bool local_closing, bool local_closed, int64_t recv_win, int64_t unacked, bool headers_done, int64_t http_status, int64_t interim, int64_t clen, int64_t recv_bytes, std::unordered_map<std::string, std::string> headers, std::unordered_map<std::string, std::string> trailers, GrpcInput in_buf, MsgQueue in_msgs, bool done, int64_t status, std::string message, int64_t deadline, std::optional<std::pair<AlPid<GcReply>, int64_t>> send_waiter, std::optional<std::pair<AlPid<GcReply>, int64_t>> close_waiter, std::optional<std::pair<AlPid<GcReply>, int64_t>> recv_waiter, std::optional<std::pair<AlPid<GcReply>, int64_t>> finish_waiter) {
  return GcStream{std::move(send_win), std::move(out), std::move(out_off), std::move(out_bytes), std::move(local_closing), std::move(local_closed), std::move(recv_win), std::move(unacked), std::move(headers_done), std::move(http_status), std::move(interim), std::move(clen), std::move(recv_bytes), std::move(headers), std::move(trailers), std::move(in_buf), std::move(in_msgs), std::move(done), std::move(status), std::move(message), std::move(deadline), std::move(send_waiter), std::move(close_waiter), std::move(recv_waiter), std::move(finish_waiter)};
}

/// Complete state of a streaming client connection coordinator.
struct GcConn {
  h2::H2transport tr;
  std::string scheme;
  std::string authority;
  h2::Hpackctx dec;
  h2::Hpackctx enc;
  std::unordered_map<int64_t, GcStream> streams;
  int64_t next_sid;
  int64_t cont_sid;
  std::vector<std::string> cont_chunks;
  bool cont_es;
  int64_t conn_recv_win;
  int64_t conn_unacked;
  int64_t conn_send_win;
  int64_t peer_init_win;
  int64_t peer_max_frame;
  int64_t peer_max_streams;
  bool goaway_in;
  bool got_settings;
  int64_t ctl_recv;
  int64_t max_recv;
  int64_t max_send;
  std::vector<std::string> wbuf;
};

[[nodiscard]] inline GcConn make_gcconn(h2::H2transport tr, std::string scheme, std::string authority, h2::Hpackctx dec, h2::Hpackctx enc, std::unordered_map<int64_t, GcStream> streams, int64_t next_sid, int64_t cont_sid, std::vector<std::string> cont_chunks, bool cont_es, int64_t conn_recv_win, int64_t conn_unacked, int64_t conn_send_win, int64_t peer_init_win, int64_t peer_max_frame, int64_t peer_max_streams, bool goaway_in, bool got_settings, int64_t ctl_recv, int64_t max_recv, int64_t max_send, std::vector<std::string> wbuf) {
  return GcConn{std::move(tr), std::move(scheme), std::move(authority), std::move(dec), std::move(enc), std::move(streams), std::move(next_sid), std::move(cont_sid), std::move(cont_chunks), std::move(cont_es), std::move(conn_recv_win), std::move(conn_unacked), std::move(conn_send_win), std::move(peer_init_win), std::move(peer_max_frame), std::move(peer_max_streams), std::move(goaway_in), std::move(got_settings), std::move(ctl_recv), std::move(max_recv), std::move(max_send), std::move(wbuf)};
}

/// Result of one outbound DATA drain pass on the streaming client.
struct GcPass {
  GcConn st;
  bool progressed;
};

[[nodiscard]] inline GcPass make_gcpass(GcConn st, bool progressed) {
  return GcPass{std::move(st), std::move(progressed)};
}

/// Messages handled by the server manager actor that owns every live connection.
struct GsMgrAccept {
  h2::H2transport tr;
  std::string peer_cert;
  AlPid<AlBox<GsAcceptAck>> acceptor;
  int64_t deadline;
};

struct GsMgrAcceptorDone {};

struct GsMgrStop {
  AlPid<AlBox<GsMgrReply>> reply_to;
};

using GsMgrMsg = std::variant<GsMgrAccept, GsMgrAcceptorDone, GsMgrStop>;

/// Report from a TLS handshake actor to its accept loop: its socket is no longer the loop's to close.
struct GsHsDone {
  AlPid<AlBox<GsAcceptAck>> acceptor;
};

using GsPoolMsg = std::variant<GsHsDone>;

/// Acknowledgement transfers transport ownership; the acceptor closes on refusal or timeout.
struct GsAcceptAcked {
  int64_t deadline;
  bool owned;
};

/// Reply from the server manager once shutdown completed.
struct GsMgrStopped {
  bool ok;
};

/// In-flight TLS handshakes: handshake actor to the accepted socket the loop still owns.
using GsHs = std::unordered_map<AlPid<GsAcceptAck>, int64_t>;

struct GrpcTlsLink;
struct GrpcResponse;
struct GrpcClient;
struct GrpcStreamResponse;
struct GrpcInput;
struct GrpcFeedRes;
struct MsgQueue;
struct GrpcStreamConn;
struct GrpcClientStream;
struct GcStream;
struct GcConn;
struct GcPass;
[[nodiscard]] std::vector<std::pair<std::string, std::string>> gc_map_pairs(std::unordered_map<std::string, std::string> m, std::vector<std::string> ks, std::vector<std::pair<std::string, std::string>> acc);
[[nodiscard]] bool gc_flush(GcConn st);
[[nodiscard]] GcConn gc_shutdown(GcConn st, std::string detail);
[[nodiscard]] AlSym gc_closed_loop(GcConn st);

/// Canonical upper-case name of a gRPC status code, or "CODE_<n>" for codes outside 0..16.
[[nodiscard]] std::string grpc_status_name_impl(int64_t code) {
  const auto names = al_list(
    "OK",
    "CANCELLED",
    "UNKNOWN",
    "INVALID_ARGUMENT",
    "DEADLINE_EXCEEDED",
    "NOT_FOUND",
    "ALREADY_EXISTS",
    "PERMISSION_DENIED",
    "RESOURCE_EXHAUSTED",
    "FAILED_PRECONDITION",
    "ABORTED",
    "OUT_OF_RANGE",
    "UNIMPLEMENTED",
    "INTERNAL",
    "UNAVAILABLE",
    "DATA_LOSS",
    "UNAUTHENTICATED"
  );
  if ((code >= int64_t{0}) && (code <= int64_t{16})) {
    return al_nth(code, names);
  } else {
    return al_cat("CODE_", al_str(code));
  }
}

/// Position of name in names from i, or -1.
// local
[[nodiscard]] int64_t code_index(std::vector<AlSym> names, AlSym name, int64_t i) {
  if (al_list_empty(names)) {
    return int64_t{-1};
  } else if (al_eq(al_head(names), name)) {
    return i;
  } else {
    return code_index(al_tail(names), name, al_fx_add(i, int64_t{1}));
  }
}

/// Status code for a lowercase symbol name ('ok .. 'unauthenticated), or -1 for unknown.
[[nodiscard]] int64_t grpc_code_impl(AlSym name) {
  return code_index(
    std::vector<AlSym>{
      al_sym("ok"),
      al_sym("cancelled"),
      al_sym("unknown"),
      al_sym("invalid-argument"),
      al_sym("deadline-exceeded"),
      al_sym("not-found"),
      al_sym("already-exists"),
      al_sym("permission-denied"),
      al_sym("resource-exhausted"),
      al_sym("failed-precondition"),
      al_sym("aborted"),
      al_sym("out-of-range"),
      al_sym("unimplemented"),
      al_sym("internal"),
      al_sym("unavailable"),
      al_sym("data-loss"),
      al_sym("unauthenticated"),
    },
    name,
    int64_t{0}
  );
}

/// Decode frames, preserving the stream ID of a zero WINDOW_UPDATE for scoped validation.
[[nodiscard]] h2::H2framedecoderes gs_decode_frame_impl(std::string buf) {
  if ((al_len(buf) >= int64_t{13}) &&
    (al_at_c<0>(buf) == int64_t{0}) &&
    (gc::rd_u16(buf, int64_t{1}) == int64_t{4}) &&
    (al_at_c<3>(buf) == int64_t{8}) &&
    ((gc::rd_u32(buf, int64_t{9}) & int64_t{2147483647}) == int64_t{0})) {
    return h2::h2frameok(
      h2::make_h2frame(
        int64_t{8},
        al_at_c<4>(buf),
        (gc::rd_u32(buf, int64_t{5}) & int64_t{2147483647}),
        al_sub(buf, int64_t{9}, int64_t{13})
      ),
      al_sub(buf, int64_t{13}, al_len(buf))
    );
  } else {
    return h2::acr_h2_decode_frame(buf, int64_t{16384});
  }
}

/// Gather transport chunks in O(N) until at least need bytes are collected, joining once; returns nil on EOF.
// local
// effects: (!io !actors !try)
[[nodiscard]] std::optional<std::string> gs_gather_at_least(h2::H2transport tr, std::vector<std::string> chunks, int64_t got, int64_t need) {
  if (got >= need) {
    if (al_list_empty(al_tail(chunks))) {
      return al_head(chunks);
    } else {
      return al_bytes_concat(al_reverse(chunks));
    }
  } else {
    const auto chunk = gt::tr_read(tr, int64_t{65536});
    if (al_is_null(chunk) || (al_len(chunk) == int64_t{0})) {
      return std::nullopt;
    } else {
      return gs_gather_at_least(tr, al_cons(chunk, chunks), al_fx_add(got, al_len(chunk)), need);
    }
  }
}

/// Read and validate one HTTP/2 frame from tr + buf[off..) in strictly O(wire) time, advancing off in place and
/// compacting only when more bytes must be read from tr (preserving zero WINDOW_UPDATE stream IDs for scoped checks).
// effects: (!io !actors !try)
[[nodiscard]] GsReadFrame gs_read_frame_step(h2::H2transport tr, std::string buf, int64_t off) {
  const auto blen = al_len(buf);
  const auto avail = al_fx_sub(blen, off);
  if (avail < int64_t{9}) {
    const auto nb = gs_gather_at_least(
      tr,
      al_if((avail == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(al_if((off == int64_t{0}), [&]() { return buf; }, [&]() { return al_sub(buf, off, blen); })); }),
      avail,
      int64_t{9}
    );
    if (al_is_null(nb)) {
      return GsRfEof{};
    } else {
      return gs_read_frame_step(tr, (*nb), int64_t{0});
    }
  } else {
    const auto plen = hp::read_u24_be(buf, off);
    const auto ftype = al_at(buf, al_fx_add(off, int64_t{3}));
    const auto flags = al_at(buf, al_fx_add(off, int64_t{4}));
    const auto sid = hp::read_u31_be(buf, al_fx_add(off, int64_t{5}));
    if (plen > int64_t{16384}) {
      return GsRfErr{int64_t{6}, "frame length exceeds SETTINGS_MAX_FRAME_SIZE"};
    } else {
      const auto need = al_fx_add(int64_t{9}, plen);
      if (avail < need) {
        const auto nb = gs_gather_at_least(
          tr,
          std::vector<std::string>{al_if((off == int64_t{0}), [&]() { return buf; }, [&]() { return al_sub(buf, off, blen); })},
          avail,
          need
        );
        if (al_is_null(nb)) {
          return GsRfEof{};
        } else {
          return gs_read_frame_step(tr, (*nb), int64_t{0});
        }
      } else {
        const auto pstart = al_fx_add(off, int64_t{9});
        const auto next = al_fx_add(off, need);
        const auto payload = al_if((plen == int64_t{0}), [&]() { return ""; }, [&]() { return al_sub(buf, pstart, next); });
        const auto nbuf = al_if((next == blen), [&]() { return ""; }, [&]() { return buf; });
        const auto noff = al_if((next == blen), [&]() { return int64_t{0}; }, [&]() { return next; });
        const auto frame = h2::make_h2frame(ftype, flags, sid, payload);
        if ((ftype == int64_t{8}) &&
          (plen == int64_t{4}) &&
          (hp::read_u31_be(payload, int64_t{0}) == int64_t{0})) {
          return GsRfOk{frame, nbuf, noff};
        } else {
          [[maybe_unused]] const auto _x_xar_t18_tmp807 = hp::validate_h2_frame(frame);
          if (al_is_null(_x_xar_t18_tmp807)) {
            return GsRfOk{frame, nbuf, noff};
          } else {
            const auto verr = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp807);
            return GsRfErr{al_head(verr), al_tail(verr)};
          }
        }
      }
    }
  }
}

/// Write data from off in 256 KiB chunks, each under its own ms budget.
// effects: (!io !actors !try)
[[nodiscard]] bool gs_write_loop_impl(h2::H2transport tr, std::string data, int64_t off, int64_t ms) {
  if (off >= al_len(data)) {
    return true;
  } else {
    const auto end = gc::imin(al_len(data), al_fx_add(off, int64_t{262144}));
    return (al_truthy(gt::tr_write_all(tr, al_sub(data, off, end), ms)) &&
      gs_write_loop_impl(tr, data, end, ms));
  }
}

/// True for a TLS option value naming a supported key kind and cipher preference.
[[nodiscard]] bool tls_opts_ok_impl(std::string key, std::string cert_der, std::unordered_map<AlSym, std::string> topts) {
  const auto kk = al_map_get_or(topts, al_sym("key-kind"), "ed25519");
  const auto cp = al_map_get_or(topts, al_sym("cipher-pref"), "");
  return ((al_len(key) == int64_t{32}) &&
    (al_len(cert_der) > int64_t{0}) &&
    (al_equal(kk, "ed25519") || al_equal(kk, "p256")) &&
    (al_equal(cp, "") || al_equal(cp, "aes128gcm") || al_equal(cp, "chacha20")));
}

/// Handshake budget from 'timeout-ms option (1..9 digits) or dflt; -1 if malformed.
[[nodiscard]] int64_t gs_hs_ms_impl(std::unordered_map<AlSym, std::string> topts, int64_t dflt) {
  const auto s = al_map_get_or(topts, al_sym("timeout-ms"), "");
  if (!(al_has(topts, al_sym("timeout-ms")))) {
    return dflt;
  } else if ((al_len(s) == int64_t{0}) || (al_len(s) > int64_t{9})) {
    return int64_t{-1};
  } else {
    return gc::parse_digits(s, int64_t{0}, al_len(s), int64_t{0});
  }
}

/// Sum of byte lengths across a list of decoded messages.
[[nodiscard]] int64_t grpc_msgs_bytes(std::vector<std::string> msgs, int64_t acc) {
  if (al_list_empty(msgs)) {
    return acc;
  } else {
    return grpc_msgs_bytes(al_tail(msgs), al_fx_add(acc, al_len(al_head(msgs))));
  }
}

/// Construct an empty MsgQueue.
[[nodiscard]] MsgQueue mq_empty() {
  return make_msgqueue(nullptr, nullptr, int64_t{0}, int64_t{0});
}

/// True when MsgQueue q holds no messages.
[[nodiscard]] bool mq_empty_p(MsgQueue q) {
  return (q.count == int64_t{0});
}

/// Push one message onto the back of q in O(1).
[[nodiscard]] MsgQueue mq_push_one(MsgQueue q, std::string m) {
  return make_msgqueue(
    q.front,
    al_cons(m, q.back),
    al_fx_add(q.count, int64_t{1}),
    al_fx_add(q.bytes, al_len(m))
  );
}

/// Push a list of newly decoded messages (in chronological order) onto q in O(k).
[[nodiscard]] MsgQueue mq_push_list(MsgQueue q, std::vector<std::string> ms) {
  if (al_list_empty(ms)) {
    return q;
  } else {
    return mq_push_list(mq_push_one(q, al_head(ms)), al_tail(ms));
  }
}

/// Pop the oldest message from q in O(1) amortized time, returning (cons msg-or-nil updated-q).
[[nodiscard]] std::pair<std::optional<std::string>, MsgQueue> mq_pop(MsgQueue q) {
  const auto fr = q.front;
  const auto bk = q.back;
  if (!al_is_null(fr)) {
    const auto m = al_head(fr);
    return std::pair<std::optional<std::string>, MsgQueue>{m, make_msgqueue(
      al_tail(fr),
      bk,
      al_fx_sub(q.count, int64_t{1}),
      al_fx_sub(q.bytes, al_len(m))
    )};
  } else if (!al_is_null(bk)) {
    const auto rev = al_reverse(bk);
    const auto m = al_head(rev);
    return std::pair<std::optional<std::string>, MsgQueue>{m, make_msgqueue(
      al_tail(rev),
      nullptr,
      al_fx_sub(q.count, int64_t{1}),
      al_fx_sub(q.bytes, al_len(m))
    )};
  } else {
    return std::pair<std::optional<std::string>, MsgQueue>{nullptr, q};
  }
}

/// Peek at the oldest message in q (normalizing front if needed), returning (cons msg-or-nil normalized-q).
[[nodiscard]] std::pair<std::optional<std::string>, MsgQueue> mq_peek(MsgQueue q) {
  const auto fr = q.front;
  const auto bk = q.back;
  if (!al_is_null(fr)) {
    return std::pair<std::optional<std::string>, MsgQueue>{al_head(fr), q};
  } else if (!al_is_null(bk)) {
    const auto rev = al_reverse(bk);
    return std::pair<std::optional<std::string>, MsgQueue>{al_head(rev), make_msgqueue(rev, nullptr, q.count, q.bytes)};
  } else {
    return std::pair<std::optional<std::string>, MsgQueue>{nullptr, q};
  }
}

/// Materialize all queued messages in FIFO order.
[[nodiscard]] std::vector<std::string> mq_to_list(MsgQueue q) {
  return al_append(q.front, al_reverse(q.back));
}

/// Backpressure byte accounting for complete queued messages: payload bytes + 64 bytes per message overhead.
[[nodiscard]] int64_t mq_pressure_bytes(MsgQueue q) {
  return al_fx_add(q.bytes, al_fx_mul(q.count, int64_t{64}));
}

/// Hard per-stream queued complete-message count cap above which WINDOW_UPDATE credit is withheld.
[[nodiscard]] int64_t mq_max_queued_msgs() {
  return int64_t{4096};
}

/// Per-connection buffered request-body byte cap across all open server streams (16 MiB, matching acr_h2).
[[nodiscard]] int64_t grpc_max_conn_buf() {
  return int64_t{16777216};
}

/// Total unread request bytes held in a streaming input buffer and its decoded message queue (including 64 B/msg overhead).
[[nodiscard]] int64_t grpc_in_buffered(GrpcInput buf, MsgQueue mq) {
  return al_fx_add(al_fx_add(al_len(buf.prefix), buf.buffered), al_fx_add(mq.bytes, al_fx_mul(mq.count, int64_t{64})));
}

/// Subtract released bytes from a connection buffer counter, clamping at zero.
[[nodiscard]] int64_t grpc_buf_sub(int64_t cur, int64_t delta) {
  const auto n = al_fx_sub(cur, delta);
  if (n > int64_t{0}) {
    return n;
  } else {
    return int64_t{0};
  }
}

/// Start at a message boundary with no retained bytes.
[[nodiscard]] GrpcInput grpc_input_empty() {
  return make_grpcinput("", int64_t{-1}, int64_t{0}, nullptr, nullptr, int64_t{0});
}

/// True for an unfinished prefix or payload (including a parsed prefix with no payload yet).
[[nodiscard]] bool grpc_input_pending_p(GrpcInput in) {
  return ((in.size >= int64_t{0}) || (al_len(in.prefix) > int64_t{0}));
}

/// Keep small fragments until 4 KiB is available, then compact once. Each stored block is at least
/// 4 KiB and each unmerged fragment is nonempty, bounding list overhead even on one-byte DATA.
// local
[[nodiscard]] GrpcInput input_push(GrpcInput in, std::string piece) {
  const auto tail = in.tail;
  const auto blocks = in.blocks;
  const auto pending = al_fx_add(in.tail_bytes, al_len(piece));
  const auto total = al_fx_add(in.buffered, al_len(piece));
  const auto size = in.size;
  if (pending < int64_t{4096}) {
    return make_grpcinput("", size, total, blocks, al_cons(piece, tail), pending);
  } else {
    const auto block = al_if(al_is_null(tail), [&]() { return piece; }, [&]() { return al_bytes_concat(al_reverse(al_cons(piece, tail))); });
    return make_grpcinput("", size, total, al_cons(block, blocks), nullptr, int64_t{0});
  }
}

/// Flatten an entire payload once. Unfragmented messages need only the final slice.
// local
[[nodiscard]] std::string input_finish(GrpcInput in, std::string last) {
  const auto blocks = in.blocks;
  const auto tail = in.tail;
  if (al_is_null(blocks) && al_is_null(tail)) {
    return last;
  } else {
    return al_bytes_concat(al_append(al_reverse(blocks), al_reverse(al_cons(last, tail))));
  }
}

/// Parse each five-byte prefix once and walk new DATA by offset, retaining only unfinished payload segments.
// local
[[nodiscard]] GrpcFeedRes feed_loop(GrpcInput in, std::string chunk, int64_t off, int64_t max_recv, std::vector<std::string> acc) {
  const auto size = in.size;
  const auto avail = al_fx_sub(al_len(chunk), off);
  if (avail == int64_t{0}) {
    return make_grpcfeedres(in, al_reverse(acc), nullptr);
  } else if (size < int64_t{0}) {
    const auto prefix = in.prefix;
    const auto need = al_fx_sub(int64_t{5}, al_len(prefix));
    if (avail < need) {
      return make_grpcfeedres(
        make_grpcinput(
          al_cat(prefix, al_sub(chunk, off, al_len(chunk))),
          int64_t{-1},
          int64_t{0},
          nullptr,
          nullptr,
          int64_t{0}
        ),
        al_reverse(acc),
        nullptr
      );
    } else {
      const auto end = al_fx_add(off, need);
      const auto buf = al_if((need == int64_t{5}), [&]() { return chunk; }, [&]() { return al_cat(prefix, al_sub(chunk, off, end)); });
      const auto start = ((need == int64_t{5}) ? off : int64_t{0});
      const auto mlen = gc::rd_u32(buf, al_fx_add(start, int64_t{1}));
      if (!(al_at(buf, start) == int64_t{0})) {
        return make_grpcfeedres(
          grpc_input_empty(),
          al_reverse(acc),
          al_cons(int64_t{13}, "compressed message without grpc-encoding")
        );
      } else if (mlen > max_recv) {
        return make_grpcfeedres(
          grpc_input_empty(),
          al_reverse(acc),
          al_cons(int64_t{8}, "message exceeds max receive message size")
        );
      } else if (mlen == int64_t{0}) {
        return feed_loop(grpc_input_empty(), chunk, end, max_recv, al_cons("", acc));
      } else {
        return feed_loop(
          make_grpcinput("", mlen, int64_t{0}, nullptr, nullptr, int64_t{0}),
          chunk,
          end,
          max_recv,
          acc
        );
      }
    }
  } else {
    const auto need = al_fx_sub(size, in.buffered);
    if (avail < need) {
      return make_grpcfeedres(
        input_push(in, al_sub(chunk, off, al_len(chunk))),
        al_reverse(acc),
        nullptr
      );
    } else {
      const auto end = al_fx_add(off, need);
      return feed_loop(
        grpc_input_empty(),
        chunk,
        end,
        max_recv,
        al_cons(input_finish(in, al_sub(chunk, off, end)), acc)
      );
    }
  }
}

/// Decode all complete messages and reject an unfinished prefix or payload on END_STREAM.
[[nodiscard]] GrpcFeedRes grpc_feed_frames(GrpcInput buf, std::string chunk, int64_t max_recv, bool es) {
  const auto r = feed_loop(buf, chunk, int64_t{0}, max_recv, {});
  if (al_is_null(r.err) && es && grpc_input_pending_p(r.buf)) {
    return make_grpcfeedres(
      grpc_input_empty(),
      r.msgs,
      al_cons(int64_t{13}, "truncated grpc message frame")
    );
  } else {
    return r;
  }
}

/// Consume an h2 TLS state through the one-shot handoff. On ALPN mismatch, close only if still live.
// effects: (!io !actors !try)
[[nodiscard]] std::optional<h2::H2transport> grpc_h2_tls_transport(tls::Tlsconnection conn) {
  if (al_equal(tls::acr_tls_alpn(conn), "h2")) {
    const auto sp = gt::tls_split(conn);
    if (al_is_null(sp)) {
      return std::nullopt;
    } else {
      return al_head(sp);
    }
  } else {
    (void)(tls::acr_tls_close(conn));
    return std::nullopt;
  }
}

/// Build a GrpcTlsLink from a handshaken connection, failing closed unless negotiated ALPN is "h2".
// effects: (!io !actors !try)
[[nodiscard]] std::optional<GrpcTlsLink> grpc_tls_link(std::optional<tls::Tlsconnection> conn) {
  if (al_is_null(conn)) {
    return std::nullopt;
  } else if (!(al_equal(tls::acr_tls_alpn(conn), "h2"))) {
    (void)(tls::acr_tls_close(conn));
    return std::nullopt;
  } else {
    const auto sp = gt::tls_split(conn);
    if (al_is_null(sp)) {
      return std::nullopt;
    } else {
      return make_grpctlslink(
        al_head(sp),
        al_tail(sp),
        tls::acr_tls_cipher(conn),
        tls::acr_tls_alpn(conn),
        tls::acr_tls_peer_cert(conn)
      );
    }
  }
}

/// Accept one TLS 1.3 connection on listener lfd with ALPN forced to "h2".
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<GrpcTlsLink> grpc_h2_start_tls(int64_t lfd, std::string cert_der, std::string key, std::unordered_map<AlSym, std::string> opts) {
  return grpc_tls_link(tls::acr_tls_accept_opts(lfd, cert_der, key, al_put(opts, al_sym("alpn"), "h2")));
}

/// Connect TLS 1.3 to host:port offering only ALPN "h2"; nil unless "h2" was negotiated.
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<GrpcTlsLink> grpc_h2_connect_tls(std::string host, int64_t port, std::string sni, std::unordered_map<AlSym, std::string> opts) {
  return grpc_tls_link(tls::acr_tls_connect_opts(host, port, sni, al_put(opts, al_sym("alpn"), "h2")));
}

/// Ask a TLS link's writer to send a KeyUpdate (request-peer also asks the peer to rotate its keys).
// effects: !actors
[[nodiscard]] bool grpc_h2_tls_rekey(AlPid<gt::Grpctlsctl> ctl, bool request_peer) {
  (void)(al_send(ctl, gt::grpctlskeyupdate(request_peer)));
  return true;
}

/// Build a failed GrpcStreamResponse for paths with neither messages nor metadata.
// local
[[nodiscard]] GrpcStreamResponse stream_err(int64_t code, std::string detail) {
  return make_grpcstreamresponse(code, detail, nullptr, AlMap{}, AlMap{});
}

/// True when any decoded frame sets the compressed flag.
// local
[[nodiscard]] bool frames_compressed(std::vector<pb::Grpcframe> fs) {
  if (al_list_empty(fs)) {
    return false;
  } else if (al_truthy(pb::grpcframe_compressed(al_head(fs)))) {
    return true;
  } else {
    return frames_compressed(al_tail(fs));
  }
}

/// Payloads of decoded frames in order.
// local
[[nodiscard]] std::vector<std::string> frame_payloads(std::vector<pb::Grpcframe> fs, std::vector<std::string> acc) {
  if (al_list_empty(fs)) {
    return al_reverse(acc);
  } else {
    return frame_payloads(al_tail(fs), al_cons(pb::grpcframe_payload(al_head(fs)), acc));
  }
}

/// Interpret gRPC status and message framing from an H2Result.
// local
[[nodiscard]] GrpcStreamResponse interpret_h2(h2::H2result res) {
  (void)(res);
  if (false) {
    const auto headers = gc::md_decode(hdrs);
    const auto trailers = gc::md_decode(trl);
    const auto src = al_if(((al_len(trl) == int64_t{0}) && (al_len(body) == int64_t{0})), [&]() { return hdrs; }, [&]() { return trl; });
    const auto code = gc::parse_status(al_map_get_or(src, "grpc-status", ""));
    const auto msg = gc::grpc_pct_decode(al_map_get_or(src, "grpc-message", ""));
    if ((!(status == int64_t{200})) && ((code < int64_t{0}) || (code == int64_t{0}))) {
      return make_grpcstreamresponse(
        gc::grpc_http_status_to_code(status),
        al_cat("HTTP status ", al_str(status)),
        nullptr,
        headers,
        trailers
      );
    } else if ((!(al_truthy(gc::grpc_content_type_p(al_map_get_or(hdrs, "content-type", ""))))) &&
      ((code < int64_t{0}) || (code == int64_t{0}))) {
      return make_grpcstreamresponse(
        int64_t{2},
        "invalid response content-type",
        nullptr,
        headers,
        trailers
      );
    } else if (code < int64_t{0}) {
      return make_grpcstreamresponse(
        int64_t{13},
        "missing or malformed grpc-status",
        nullptr,
        headers,
        trailers
      );
    } else {
      (void)(pb::grpc_decode_stream(body));
      if (false) {
        return make_grpcstreamresponse(
          int64_t{13},
          al_cat("malformed grpc response frame: ", e),
          nullptr,
          headers,
          trailers
        );
      }
      if (false) {
        if (frames_compressed(frames)) {
          return make_grpcstreamresponse(
            int64_t{13},
            "compressed message without grpc-encoding",
            nullptr,
            headers,
            trailers
          );
        } else {
          return make_grpcstreamresponse(code, msg, frame_payloads(frames, {}), headers, trailers);
        }
      }
      return {};
    }
  }
  if (false) {
    return stream_err(
      [&]() -> AlVal {
        if (code == int64_t{8}) {
          return int64_t{1};
        } else if (code == int64_t{7}) {
          return int64_t{14};
        } else {
          return int64_t{13};
        }
      }(),
      al_cat("stream reset (HTTP/2 error ", al_str(code), ")")
    );
  }
  if (false) {
    return stream_err(int64_t{14}, al_cat("connection GOAWAY (HTTP/2 error ", al_str(code), ")"));
  }
  if (false) {
    if (al_equal(detail, "request timeout")) {
      return stream_err(int64_t{4}, "deadline exceeded");
    } else {
      return stream_err(int64_t{14}, detail);
    }
  }
  return {};
}

/// Perform one H2 request bounded by monotonic deadline until, cancelling on timeout.
// local
// effects: (!io !actors)
[[nodiscard]] h2::H2result call_h2(h2::H2client client, std::string path, std::string body, std::unordered_map<std::string, std::string> md, bool timeout_p, int64_t until) {
  const auto left = gc::ms_until(until, net::acr_monotonic_ns());
  if (left == int64_t{0}) {
    return h2::h2err("request timeout");
  } else {
    const auto handle = h2::acr_h2_request_async_within(
      client,
      "POST",
      path,
      gc::call_headers(
        md,
        al_if(timeout_p, [&]() { return left; }, [&]() { return int64_t{0}; })
      ),
      body,
      left
    );
    const auto remaining = gc::ms_until(until, net::acr_monotonic_ns());
    const auto r = al_if((remaining == int64_t{0}), [&]() { return h2::h2err("request timeout"); }, [&]() { return h2::acr_h2_await(handle, remaining); });
    const auto sid = h2::h2streamhandle_stream_id(handle);
    {
      const auto xar_m = r;
      bool xar_mdone = false;
      if (!xar_mdone && (false)) {
        xar_mdone = true;
        if (al_equal(detail, "request timeout") && (sid >= int64_t{0})) {
          (void)(h2::acr_h2_cancel_stream(client, sid));
        }
      }
      if (!xar_mdone) {
        xar_mdone = true;
        (void)(nullptr);
      }
    }
    return r;
  }
}

/// Consume the down notice of a proxy that is exiting so no monitor message outlives the call.
// local
// effects: !actors
[[nodiscard]] bool call_reap(AlPid<GrpcCallReply> proxy) {
  const auto xar_msg = al_recv_timeout(int64_t{2000}); // recv-match
  if (al_is_null(xar_msg)) {
    return false;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (al_is_pair(xar_m) &&
      al_eq(al_head(xar_m), al_sym("down")) &&
      (al_is_pair(al_tail(xar_m)) &&
        (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
      const auto p = al_head(al_tail(xar_m));
      if (al_equal(p, proxy)) {
        return true;
      }
    }
    return false;
  }
}

/// After the caller's deadline, collect the proxy's final reply or normal exit.
// local
// effects: !actors
[[nodiscard]] h2::H2result call_wind_down(AlPid<GrpcCallReply> proxy) {
  const auto xar_msg = al_recv_timeout(int64_t{2000}); // recv-match
  if (al_is_null(xar_msg)) {
    return h2::h2err("request timeout");
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<GrpcCallDone>(xar_m)) {
      const auto from = xar_v->from;
      const auto r = xar_v->res;
      if (al_equal(from, proxy)) {
        (void)(call_reap(proxy));
        return r;
      }
    }
    if (al_is_pair(xar_m) &&
      al_eq(al_head(xar_m), al_sym("down")) &&
      (al_is_pair(al_tail(xar_m)) &&
        (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
      const auto p = al_head(al_tail(xar_m));
      if (al_equal(p, proxy)) {
        return h2::h2err("request timeout");
      }
    }
    return {};
  }
}

/// Wait for the proxy's reply until the deadline, consuming its down notice on every path.
// local
// effects: (!io !actors)
[[nodiscard]] h2::H2result call_await(AlPid<GrpcCallReply> proxy, int64_t until) {
  const auto xar_msg = al_recv_timeout(gc::ms_until(until, net::acr_monotonic_ns())); // recv-match
  if (al_is_null(xar_msg)) {
    return call_wind_down(proxy);
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<GrpcCallDone>(xar_m)) {
      const auto from = xar_v->from;
      const auto r = xar_v->res;
      if (al_equal(from, proxy)) {
        (void)(call_reap(proxy));
        return r;
      }
    }
    if (al_is_pair(xar_m) &&
      al_eq(al_head(xar_m), al_sym("down")) &&
      (al_is_pair(al_tail(xar_m)) &&
        (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
      const auto p = al_head(al_tail(xar_m));
      const auto reason = al_head(al_tail(al_tail(xar_m)));
      if (al_equal(p, proxy)) {
        if (al_eq(reason, al_sym("normal"))) {
          return h2::h2err("request timeout");
        } else {
          return h2::h2err("request proxy failed");
        }
      }
    }
    return {};
  }
}

/// Proxy body of one unary/server-stream call, spawned with plain arguments.
// local
// effects: (!io !actors)
[[nodiscard]] AlSym call_proxy(AlPid<GrpcCallReply> me, h2::H2client client, std::string path, std::string body, std::unordered_map<std::string, std::string> md, bool timeout_p, int64_t until) {
  const auto r = call_h2(client, path, body, md, timeout_p, until);
  if (gc::ms_until(until, net::acr_monotonic_ns()) > int64_t{0}) {
    (void)(al_send(me, GrpcCallDone{al_self(), r}));
  }
  return al_sym("done");
}

/// Execute a raw gRPC call over an H2Client under one deadline in a monitored proxy actor.
// effects: (!io !actors)
[[nodiscard]] GrpcStreamResponse grpc_call_raw_impl(h2::H2client client, std::string path, std::string body, std::unordered_map<std::string, std::string> md, int64_t timeout_ms) {
  if (!al_truthy(gc::grpc_path_ok(path))) {
    return stream_err(int64_t{3}, "invalid grpc request path");
  } else {
    const auto wait = al_if((timeout_ms > int64_t{0}), [&]() { return gc::imin(timeout_ms, int64_t{86400000}); }, [&]() { return int64_t{3600000}; });
    const auto until = al_fx_add(net::acr_monotonic_ns(), al_fx_mul(wait, int64_t{1000000}));
    const AlPid<GrpcCallReply> me = al_self();
    const AlPid<GrpcCallReply> proxy = al_spawn(call_proxy, al_list(me, client, path, body, md, (timeout_ms > int64_t{0}), until));
    (void)(al_monitor(proxy));
    return interpret_h2(call_await(proxy, until));
  }
}

/// Connect a cleartext h2c unary/server-streaming gRPC client to host:port; nil on failure.
// effects: (!io !actors)
[[nodiscard]] std::optional<GrpcClient> grpc_connect_impl(std::string host, int64_t port) {
  const auto fd = net::acr_tcp_connect_opt(host, port, int64_t{10000});
  if (al_is_null(fd)) {
    return std::nullopt;
  } else {
    const auto tr = h2::h2tcptransport(fd);
    const auto auth = al_cat(host, ":", al_str(port));
    const auto c = h2::acr_h2_connect_transport_opts(tr, auth, "http", int64_t{16777221});
    if (al_is_null(c)) {
      return std::nullopt;
    } else {
      return make_grpcclient(c, tr, nullptr, auth, int64_t{0}, "", "");
    }
  }
}

/// Connect a TLS 1.3 ALPN h2 unary/server-streaming gRPC client; nil on failure or ALPN mismatch.
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<GrpcClient> grpc_connect_tls_impl(std::string host, int64_t port, std::string sni, std::unordered_map<AlSym, std::string> opts) {
  const auto link = grpc_h2_connect_tls(host, port, sni, opts);
  if (al_is_null(link)) {
    return std::nullopt;
  } else {
    const auto tr = link.transport;
    const auto auth = al_cat(((al_len(sni) > int64_t{0}) ? sni : host), ":", al_str(port));
    const auto c = h2::acr_h2_connect_transport_opts(tr, auth, "https", int64_t{16777221});
    if (al_is_null(c)) {
      return std::nullopt;
    } else {
      return make_grpcclient(c, tr, link.ctl, auth, link.cipher, link.alpn, link.peer_cert);
    }
  }
}

/// Perform a server-streaming call returning every response message.
// effects: (!io !actors)
[[nodiscard]] GrpcStreamResponse grpc_call_stream_impl(GrpcClient c, std::string service, std::string method, std::string req, std::unordered_map<std::string, std::string> md, int64_t timeout_ms) {
  (void)(pb::grpc_encode_frame(nullptr, req));
  if (false) {
    return stream_err(int64_t{8}, e);
  }
  if (false) {
    return grpc_call_raw_impl(c.h2, al_cat("/", service, "/", method), wire, md, timeout_ms);
  }
  return {};
}

/// Perform a unary call: a successful response must carry exactly one message.
// effects: (!io !actors)
[[nodiscard]] GrpcResponse grpc_call_impl(GrpcClient c, std::string service, std::string method, std::string req, std::unordered_map<std::string, std::string> md, int64_t timeout_ms) {
  const auto r = grpc_call_stream_impl(c, service, method, req, md, timeout_ms);
  const auto msgs = r.messages;
  const auto hs = r.headers;
  const auto ts = r.trailers;
  if (!(r.status == int64_t{0})) {
    return make_grpcresponse(r.status, r.message, "", hs, ts);
  } else if (!(al_len(msgs) == int64_t{1})) {
    return make_grpcresponse(
      int64_t{13},
      al_cat("unary response must carry exactly one message, got ", al_str(al_len(msgs))),
      "",
      hs,
      ts
    );
  } else {
    return make_grpcresponse(int64_t{0}, r.message, al_head(msgs), hs, ts);
  }
}

/// Rotate a GrpcClient's TLS sending keys; nil on h2c.
// effects: !actors
[[nodiscard]] bool grpc_rekey_impl(GrpcClient c, bool request_peer) {
  const auto ctl = c.ctl;
  if (al_is_null(ctl)) {
    return false;
  } else {
    return grpc_h2_tls_rekey(ctl, request_peer);
  }
}

/// Close a GrpcClient and confirm transport closure within 5 s.
// effects: (!io !actors)
[[nodiscard]] bool grpc_close_impl(GrpcClient c) {
  const auto xar_m = c.transport;
  if (false) {
    return al_truthy(h2::acr_h2_close(c.h2));
  }
  if (false) {
    const auto until = gt::tls_until(int64_t{5000});
    (void)(al_monitor(writer));
    const auto ok = h2::acr_h2_close(c.h2);
    const auto xar_msg = al_recv_timeout(gt::tls_left(until)); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m_2 = al_at_c<1>(xar_msg);
      if (al_is_pair(xar_m_2) &&
        al_eq(al_head(xar_m_2), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m_2)) &&
          (al_is_pair(al_tail(al_tail(xar_m_2))) && al_is_null(al_tail(al_tail(al_tail(xar_m_2))))))) {
        const auto p = al_head(al_tail(xar_m_2));
        const auto reason = al_head(al_tail(al_tail(xar_m_2)));
        if (al_equal(p, writer)) {
          return (al_truthy(ok) && al_eq(reason, al_sym("normal")));
        }
      }
      return false;
    }
  }
  return false;
}

/// Per-stream initial receive window advertised by the streaming client (1 MiB).
// local
[[nodiscard]] int64_t gc_stream_win() {
  return int64_t{1048576};
}

/// Connection receive window advertised by the streaming client (16 MiB).
// local
[[nodiscard]] int64_t gc_conn_win() {
  return int64_t{16777216};
}

/// Queued outbound bytes per stream above which grpc-client-send blocks for backpressure.
// local
[[nodiscard]] int64_t gc_send_bound() {
  return int64_t{1048576};
}

/// Append wire bytes to the coordinator's outbound buffer.
// local
[[nodiscard]] GcConn gc_push(GcConn st, std::string wire) {
  return gcconn_with_wbuf(st, al_cons(wire, st.wbuf));
}

/// Store an updated per-stream record.
// local
[[nodiscard]] GcConn gc_put(GcConn st, int64_t sid, GcStream s) {
  return gcconn_with_streams(st, al_put(st.streams, sid, s));
}

/// HPACK-encode header pairs and queue HEADERS/CONTINUATION frames.
// local
[[nodiscard]] GcConn gc_emit_headers(GcConn st, int64_t sid, std::vector<std::pair<std::string, std::string>> pairs, bool es) {
  const auto enc = h2::acr_h2_hpack_encode(st.enc, pairs, true);
  return gc_push(
    gcconn_with_enc(st, al_tail(enc)),
    gc::header_frames(sid, al_head(enc), int64_t{0}, st.peer_max_frame, es, true, nullptr)
  );
}

/// Reply with a boolean result to an optional waiter.
// local
// effects: (!actors !try)
[[nodiscard]] bool gc_ack_bool(std::optional<std::pair<AlPid<GcReply>, int64_t>> w, bool ok) {
  if (al_is_null(w)) {
    (void)(nullptr);
  } else {
    (void)(gt::grpc_send(al_head(w), GcBoolRes{al_tail(w), ok}));
  }
  return true;
}

/// Reply with a received item to an optional waiter.
// local
// effects: (!actors !try)
[[nodiscard]] bool gc_ack_recv(std::optional<std::pair<AlPid<GcReply>, int64_t>> w, GrpcRecvItem item) {
  if (al_is_null(w)) {
    (void)(nullptr);
  } else {
    (void)(gt::grpc_send(al_head(w), GcRecvRes{al_tail(w), item}));
  }
  return true;
}

/// Reply with a final GrpcStreamResponse to an optional finish waiter.
// local
// effects: (!actors !try)
[[nodiscard]] bool gc_ack_finish(std::optional<std::pair<AlPid<GcReply>, int64_t>> w, GrpcStreamResponse resp) {
  if (al_is_null(w)) {
    (void)(nullptr);
  } else {
    (void)(gt::grpc_send(al_head(w), GcFinishRes{al_tail(w), resp}));
  }
  return true;
}

/// Convert a completed GcStream into its GrpcStreamResponse.
// local
[[nodiscard]] GrpcStreamResponse gc_stream_resp(GcStream s) {
  return make_grpcstreamresponse(
    s.status,
    s.message,
    mq_to_list(s.in_msgs),
    s.headers,
    s.trailers
  );
}

/// Mark stream sid completed with status/message, waking pending send/close/recv/finish waiters.
// local
// effects: (!actors !try)
[[nodiscard]] GcConn gc_complete_stream(GcConn st, int64_t sid, int64_t status, std::string message, std::unordered_map<std::string, std::string> trailers) {
  const auto ss = st.streams;
  if ((!(al_has(ss, sid))) || al_truthy((al_get(ss, sid)).done)) {
    return st;
  } else {
    const auto s = al_get(ss, sid);
    const auto s1 = gcstream_with_trailers(
      gcstream_with_message(
        gcstream_with_status(gcstream_with_done(s, true), status),
        message
      ),
      trailers
    );
    (void)(gc_ack_bool(s1.send_waiter, false));
    (void)(gc_ack_bool(s1.close_waiter, false));
    const auto rw = s1.recv_waiter;
    const auto mq = s1.in_msgs;
    const auto s2 = [&]() -> AlVal {
      if (al_is_null(rw)) {
        return s1;
      } else if (!mq_empty_p(mq)) {
        const auto pr = mq_pop(mq);
        const auto m = al_head(pr);
        if (!al_is_null(m)) {
          (void)(gc_ack_recv(rw, GrpcRecvMsg{m}));
        }
        return gcstream_with_recv_waiter(gcstream_with_in_msgs(s1, al_tail(pr)), nullptr);
      } else if (status == int64_t{0}) {
        (void)(gc_ack_recv(rw, GrpcRecvEof{}));
        return gcstream_with_recv_waiter(s1, nullptr);
      } else {
        (void)(gc_ack_recv(rw, GrpcRecvErr{status, message}));
        return gcstream_with_recv_waiter(s1, nullptr);
      }
    }();
    const auto fw = s2.finish_waiter;
    const auto s3 = gcstream_with_close_waiter(gcstream_with_send_waiter(s2, nullptr), nullptr);
    if (!al_is_null(fw)) {
      (void)(gc_ack_finish(fw, gc_stream_resp(s3)));
      return gcconn_with_streams(st, al_del(ss, sid));
    } else {
      return gc_put(st, sid, s3);
    }
  }
}

/// Send one outbound DATA frame for stream s when windows permit.
// local
[[nodiscard]] GcPass gc_send_one(GcConn st, int64_t sid, GcStream s) {
  const auto out = s.out;
  if (mq_empty_p(out) || al_truthy(s.done) || al_truthy(s.local_closed)) {
    return make_gcpass(st, nullptr);
  } else {
    const auto pk = mq_peek(out);
    const auto head = al_head(pk);
    const auto out0 = al_tail(pk);
    const auto off = s.out_off;
    const auto rem = al_if(al_is_null(head), [&]() { return int64_t{0}; }, [&]() { return al_fx_sub(al_len(head), off); });
    const auto avail = gc::imin(
      gc::imin(st.conn_send_win, s.send_win),
      gc::imin(gc::imin(st.peer_max_frame, int64_t{16384}), rem)
    );
    if (al_is_null(head) || (avail <= int64_t{0})) {
      return make_gcpass(st, nullptr);
    } else {
      const auto noff = al_fx_add(off, avail);
      const auto done = (noff >= al_len(head));
      const auto rest_out = al_if(al_truthy(done), [&]() { return al_tail(mq_pop(out0)); }, [&]() { return out0; });
      const auto close_now = al_and(mq_empty_p(rest_out), [&]() -> AlVal { return s.local_closing; });
      const auto s1 = gcstream_with_local_closed(
        gcstream_with_out_bytes(
          gcstream_with_out_off(
            gcstream_with_out(gcstream_with_send_win(s, al_fx_sub(s.send_win, avail)), rest_out),
            al_if(al_truthy(done), [&]() { return int64_t{0}; }, [&]() { return noff; })
          ),
          al_fx_sub(s.out_bytes, avail)
        ),
        close_now
      );
      const auto frame = h2::acr_h2_encode_frame(
        int64_t{0},
        (al_truthy(close_now) ? int64_t{1} : int64_t{0}),
        sid,
        al_sub(head, off, noff)
      );
      const auto st1 = gc_push(gcconn_with_conn_send_win(st, al_fx_sub(st.conn_send_win, avail)), frame);
      return make_gcpass(gc_put(st1, sid, s1), true);
    }
  }
}

/// Release send/close waiters on stream sid once buffered outbound bytes/count drop below bounds or finish.
// local
// effects: (!actors !try)
[[nodiscard]] GcConn gc_stream_tail(GcConn st, int64_t sid) {
  const auto ss = st.streams;
  if (!(al_has(ss, sid))) {
    return st;
  } else {
    const auto s = al_get(ss, sid);
    const auto sw = s.send_waiter;
    const auto out = s.out;
    const auto under_bound = ((mq_pressure_bytes(out) < gc_send_bound()) && (out.count < mq_max_queued_msgs()));
    const auto s1 = [&]() -> AlVal {
      if ((!al_is_null(sw)) && al_truthy(under_bound)) {
        (void)(gc_ack_bool(sw, true));
        return gcstream_with_send_waiter(s, nullptr);
      } else {
        return s;
      }
    }();
    const auto emit_es = al_and(
      s1.local_closing,
      [&]() -> AlVal {
        return ((!al_truthy(s1.local_closed)) && mq_empty_p(s1.out));
      }
    );
    const auto st1 = al_if(al_truthy(emit_es), [&]() { return gc_push(st, h2::acr_h2_encode_frame(int64_t{0}, int64_t{1}, sid, "")); }, [&]() { return st; });
    const auto s2 = al_if(al_truthy(emit_es), [&]() { return gcstream_with_local_closed(s1, true); }, [&]() { return s1; });
    const auto cw = s2.close_waiter;
    const auto s3 = [&]() -> AlVal {
      if ((!al_is_null(cw)) && al_truthy(s2.local_closed)) {
        (void)(gc_ack_bool(cw, true));
        return gcstream_with_close_waiter(s2, nullptr);
      } else {
        return s2;
      }
    }();
    return gc_put(st1, sid, s3);
  }
}

/// One round-robin pass draining outbound DATA across all streams.
// local
// effects: (!actors !try)
[[nodiscard]] GcPass gc_drain_pass(GcConn st, std::vector<int64_t> sids, bool progressed) {
  if (al_list_empty(sids)) {
    return make_gcpass(st, progressed);
  } else {
    const auto sid = al_head(sids);
    const auto ss = st.streams;
    if (!(al_has(ss, sid))) {
      return gc_drain_pass(st, al_tail(sids), progressed);
    } else {
      const auto r = gc_send_one(st, sid, al_narrow<GcStream>(al_get(ss, sid)));
      const auto st1 = gc_stream_tail(r.st, sid);
      return gc_drain_pass(st1, al_tail(sids), (progressed || al_truthy(r.progressed)));
    }
  }
}

/// Drain outbound DATA until blocked by flow control or 1 MiB leaves the connection window.
// local
// effects: (!actors !try)
[[nodiscard]] GcConn gc_drain_from(GcConn st, int64_t win0) {
  const auto r = gc_drain_pass(st, al_map_keys(st.streams), false);
  if (al_truthy(r.progressed) && (al_fx_sub(win0, r.st.conn_send_win) < int64_t{1048576})) {
    return gc_drain_from(r.st, win0);
  } else {
    return r.st;
  }
}

/// Drain all sendable outbound DATA frames.
// local
// effects: (!actors !try)
[[nodiscard]] GcConn gc_drain(GcConn st) {
  return gc_drain_from(st, st.conn_send_win);
}

/// Build ordered HTTP/2 request header pairs for opening a client gRPC stream.
// local
[[nodiscard]] std::vector<std::pair<std::string, std::string>> gc_req_pairs(std::string scheme, std::string auth, std::string path, std::unordered_map<std::string, std::string> md, int64_t timeout_ms) {
  const auto hdrs = gc::call_headers(md, timeout_ms);
  const auto ks = al_map_keys(hdrs);
  return al_append(al_list(
    al_cons(":method", "POST"),
    al_cons(":scheme", scheme),
    al_cons(":path", path),
    al_cons(":authority", auth)
  ), gc_map_pairs(hdrs, ks, {}));
}

/// Convert a string map to a list of header pairs.
// local
[[nodiscard]] std::vector<std::pair<std::string, std::string>> gc_map_pairs(std::unordered_map<std::string, std::string> m, std::vector<std::string> ks, std::vector<std::pair<std::string, std::string>> acc) {
  if (al_list_empty(ks)) {
    return al_reverse(acc);
  } else {
    return gc_map_pairs(m, al_tail(ks), al_cons(al_cons(al_head(ks), al_get(m, al_head(ks))), acc));
  }
}

/// Count active (non-completed) streams on the connection.
// local
[[nodiscard]] int64_t gc_active_count(std::unordered_map<int64_t, GcStream> ss, std::vector<int64_t> ks, int64_t acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    return gc_active_count(
      ss,
      al_tail(ks),
      al_if(al_truthy((al_get(ss, al_head(ks))).done), [&]() { return acc; }, [&]() { return al_fx_add(acc, int64_t{1}); })
    );
  }
}

/// Handle GcOpen: validate path and limits, assign odd stream ID, send HEADERS without END_STREAM.
// local
// effects: (!io !actors !try)
[[nodiscard]] GcConn gc_on_open(GcConn st, std::string path, std::unordered_map<std::string, std::string> md, int64_t timeout_ms, AlPid<GcReply> reply_to, int64_t tok) {
  const auto sid = st.next_sid;
  if (al_truthy(st.goaway_in) ||
    (!al_truthy(gc::grpc_path_ok(path))) ||
    (sid > int64_t{2147483647}) ||
    (gc_active_count(st.streams, al_map_keys(st.streams), int64_t{0}) >= st.peer_max_streams)) {
    (void)(gt::grpc_send(reply_to, GcOpenRes{tok, int64_t{-1}}));
    return st;
  } else {
    const auto deadline = al_if((timeout_ms > int64_t{0}), [&]() { return al_fx_add(net::acr_monotonic_ns(), al_fx_mul(gc::imin(timeout_ms, int64_t{86400000}), int64_t{1000000})); }, [&]() { return int64_t{0}; });
    const auto pairs = gc_req_pairs(st.scheme, st.authority, path, md, timeout_ms);
    const auto s = make_gcstream(
      st.peer_init_win,
      mq_empty(),
      int64_t{0},
      int64_t{0},
      nullptr,
      nullptr,
      gc_stream_win(),
      int64_t{0},
      nullptr,
      int64_t{0},
      int64_t{0},
      int64_t{-1},
      int64_t{0},
      AlMap{},
      AlMap{},
      grpc_input_empty(),
      mq_empty(),
      nullptr,
      int64_t{0},
      "",
      deadline,
      nullptr,
      nullptr,
      nullptr,
      nullptr
    );
    const auto st1 = gc_emit_headers(
      gc_put(gcconn_with_next_sid(st, al_fx_add(sid, int64_t{2})), sid, s),
      sid,
      pairs,
      false
    );
    (void)(gt::grpc_send(reply_to, GcOpenRes{tok, sid}));
    return st1;
  }
}

/// Handle GcSend: frame payload, enforce max-send, queue outbound DATA in O(1), and drain.
// local
// effects: (!actors !try)
[[nodiscard]] GcConn gc_on_send(GcConn st, int64_t sid, std::string payload, AlPid<GcReply> reply_to, int64_t tok) {
  const auto ss = st.streams;
  const auto w = al_cons(reply_to, tok);
  if ((!(al_has(ss, sid))) ||
    al_truthy((al_get(ss, sid)).done) ||
    al_truthy((al_get(ss, sid)).local_closing) ||
    al_truthy((al_get(ss, sid)).local_closed) ||
    (!(al_is_null((al_get(ss, sid)).send_waiter)))) {
    (void)(gc_ack_bool(w, false));
    return st;
  } else if (al_len(payload) > st.max_send) {
    (void)(gc_ack_bool(w, false));
    return st;
  } else {
    (void)(pb::grpc_encode_frame(nullptr, payload));
    if (false) {
      (void)(gc_ack_bool(w, false));
      return st;
    }
    if (false) {
      const auto s = al_get(ss, sid);
      const auto s1 = gcstream_with_send_waiter(
        gcstream_with_out_bytes(
          gcstream_with_out(s, mq_push_one(s.out, wire)),
          al_fx_add(s.out_bytes, al_len(wire))
        ),
        w
      );
      return gc_drain(gc_put(st, sid, s1));
    }
    return {};
  }
}

/// Handle GcCloseSend: mark stream half-closing and emit END_STREAM once queued DATA is flushed.
// local
// effects: (!actors !try)
[[nodiscard]] GcConn gc_on_close_send(GcConn st, int64_t sid, AlPid<GcReply> reply_to, int64_t tok) {
  const auto ss = st.streams;
  const auto w = al_cons(reply_to, tok);
  if ((!(al_has(ss, sid))) || al_truthy((al_get(ss, sid)).done)) {
    (void)(gc_ack_bool(w, false));
    return st;
  } else if (al_truthy((al_get(ss, sid)).local_closed)) {
    (void)(gc_ack_bool(w, true));
    return st;
  } else {
    const auto s = al_get(ss, sid);
    const auto s1 = gcstream_with_close_waiter(gcstream_with_local_closing(s, true), w);
    return gc_stream_tail(gc_drain(gc_put(st, sid, s1)), sid);
  }
}

/// Credit stream receive window based solely on complete unconsumed queued messages (excluding the
/// in-progress frame in in-buf so large single messages up to max-recv never deadlock), charging
/// 64 B per-message overhead and enforcing mq-max-queued-msgs to prevent zero-length message DoS.
// local
[[nodiscard]] GcConn gc_credit_stream(GcConn st, int64_t sid) {
  const auto ss = st.streams;
  if (!(al_has(ss, sid))) {
    return st;
  } else {
    const auto s = al_get(ss, sid);
    const auto un = s.unacked;
    const auto mq = s.in_msgs;
    if ((!al_truthy(s.done)) &&
      (un >= al_fx_div(gc_stream_win(), int64_t{4})) &&
      (mq_pressure_bytes(mq) < al_fx_div(gc_stream_win(), int64_t{2})) &&
      (mq.count < mq_max_queued_msgs())) {
      const auto s1 = gcstream_with_unacked(gcstream_with_recv_win(s, al_fx_add(s.recv_win, un)), int64_t{0});
      return gc_push(gc_put(st, sid, s1), h2::acr_h2_frame_window_update(sid, un));
    } else {
      return st;
    }
  }
}

/// Handle GcRecv: deliver next queued message in O(1), EOF/error if done, or park waiter until data arrives.
// local
// effects: (!actors !try)
[[nodiscard]] GcConn gc_on_recv(GcConn st, int64_t sid, AlPid<GcReply> reply_to, int64_t tok) {
  const auto ss = st.streams;
  const auto w = al_cons(reply_to, tok);
  if (!(al_has(ss, sid))) {
    (void)(gc_ack_recv(w, GrpcRecvErr{int64_t{1}, "stream closed"}));
    return st;
  } else {
    const auto s = al_get(ss, sid);
    const auto mq = s.in_msgs;
    if (!mq_empty_p(mq)) {
      const auto pr = mq_pop(mq);
      const auto m = al_head(pr);
      if (!al_is_null(m)) {
        (void)(gc_ack_recv(w, GrpcRecvMsg{m}));
      }
      return gc_credit_stream(gc_put(st, sid, gcstream_with_in_msgs(s, al_tail(pr))), sid);
    } else if (al_truthy(s.done)) {
      if (s.status == int64_t{0}) {
        (void)(gc_ack_recv(w, GrpcRecvEof{}));
      } else {
        (void)(gc_ack_recv(w, GrpcRecvErr{s.status, s.message}));
      }
      return st;
    } else {
      if (!al_is_null(s.recv_waiter)) {
        (void)(gc_ack_recv(s.recv_waiter, GrpcRecvErr{int64_t{1}, "superseded recv"}));
      }
      return gc_put(st, sid, gcstream_with_recv_waiter(s, w));
    }
  }
}

/// Retract a timed-out recv waiter without cancelling the stream.
// local
[[nodiscard]] GcConn gc_on_recv_cancel(GcConn st, int64_t sid, int64_t tok) {
  const auto ss = st.streams;
  if (!(al_has(ss, sid))) {
    return st;
  } else {
    const auto s = al_get(ss, sid);
    const auto rw = s.recv_waiter;
    if ((!al_is_null(rw)) && (al_tail(rw) == tok)) {
      return gc_put(st, sid, gcstream_with_recv_waiter(s, nullptr));
    } else {
      return st;
    }
  }
}

/// Retract a timed-out send waiter so subsequent sends are not wedged.
// local
[[nodiscard]] GcConn gc_on_send_cancel(GcConn st, int64_t sid, int64_t tok) {
  const auto ss = st.streams;
  if (!(al_has(ss, sid))) {
    return st;
  } else {
    const auto s = al_get(ss, sid);
    const auto sw = s.send_waiter;
    if ((!al_is_null(sw)) && (al_tail(sw) == tok)) {
      return gc_put(st, sid, gcstream_with_send_waiter(s, nullptr));
    } else {
      return st;
    }
  }
}

/// Retract a timed-out close-send waiter without wedging the stream.
// local
[[nodiscard]] GcConn gc_on_close_send_cancel(GcConn st, int64_t sid, int64_t tok) {
  const auto ss = st.streams;
  if (!(al_has(ss, sid))) {
    return st;
  } else {
    const auto s = al_get(ss, sid);
    const auto cw = s.close_waiter;
    if ((!al_is_null(cw)) && (al_tail(cw) == tok)) {
      return gc_put(st, sid, gcstream_with_close_waiter(s, nullptr));
    } else {
      return st;
    }
  }
}

/// Handle GcCancel: send RST_STREAM(CANCEL) if still active and delete stream state immediately.
// local
// effects: (!actors !try)
[[nodiscard]] GcConn gc_on_cancel(GcConn st, int64_t sid) {
  const auto ss = st.streams;
  if (!(al_has(ss, sid))) {
    return st;
  } else {
    const auto s = al_get(ss, sid);
    const auto st1 = al_if(al_truthy(s.done), [&]() { return st; }, [&]() { return gc_push(st, h2::acr_h2_frame_rst_stream(sid, int64_t{8})); });
    (void)(gc_ack_bool(s.send_waiter, false));
    (void)(gc_ack_bool(s.close_waiter, false));
    (void)(gc_ack_recv(s.recv_waiter, GrpcRecvErr{int64_t{1}, "cancelled"}));
    (void)(gc_ack_finish(s.finish_waiter, stream_err(int64_t{1}, "cancelled")));
    return gcconn_with_streams(st1, al_del(st1.streams, sid));
  }
}

/// Handle GcFinish: return final status/trailers/remaining-messages immediately if done, else wait.
// local
// effects: (!actors !try)
[[nodiscard]] GcConn gc_on_finish(GcConn st, int64_t sid, AlPid<GcReply> reply_to, int64_t tok) {
  const auto ss = st.streams;
  const auto w = al_cons(reply_to, tok);
  if (!(al_has(ss, sid))) {
    (void)(gc_ack_finish(w, stream_err(int64_t{1}, "stream closed")));
    return st;
  } else {
    const auto s = al_get(ss, sid);
    if (al_truthy(s.done)) {
      (void)(gc_ack_finish(w, gc_stream_resp(s)));
      return gcconn_with_streams(st, al_del(ss, sid));
    } else {
      return gc_put(st, sid, gcstream_with_finish_waiter(s, w));
    }
  }
}

/// True when stream id sid is invalid or still idle on this client connection (even or >= next-sid).
// local
[[nodiscard]] bool gc_idle_or_bad_sid_p(GcConn st, int64_t sid) {
  return ((sid <= int64_t{0}) || ((sid & int64_t{1}) == int64_t{0}) || (sid >= st.next_sid));
}

/// Interpret terminal gRPC status from response headers or trailers.
// local
[[nodiscard]] std::pair<int64_t, std::string> gc_resolve_status(int64_t http_status, std::unordered_map<std::string, std::string> hdrs, std::unordered_map<std::string, std::string> trl, bool trailers_only) {
  const auto src = (trailers_only ? hdrs : trl);
  const auto code = gc::parse_status(al_map_get_or(src, "grpc-status", ""));
  const auto msg = gc::grpc_pct_decode(al_map_get_or(src, "grpc-message", ""));
  if ((!(http_status == int64_t{200})) && ((code < int64_t{0}) || (code == int64_t{0}))) {
    return std::pair<int64_t, std::string>{gc::grpc_http_status_to_code(http_status), al_cat("HTTP status ", al_str(http_status))};
  } else if ((!(al_truthy(gc::grpc_content_type_p(al_map_get_or(hdrs, "content-type", ""))))) &&
    ((code < int64_t{0}) || (code == int64_t{0}))) {
    return std::pair<int64_t, std::string>{int64_t{2}, "invalid response content-type"};
  } else if (code < int64_t{0}) {
    return std::pair<int64_t, std::string>{int64_t{13}, "missing or malformed grpc-status"};
  } else {
    return std::pair<int64_t, std::string>{code, msg};
  }
}

/// Send GOAWAY with exact RFC 9113 error code, flush, close transport, fail unfinished streams,
/// and serve pending GcRecv/GcFinish/GcClose calls until all streams are collected.
// local
// effects: (!io !actors !try)
[[nodiscard]] std::optional<GcConn> gc_fatal(GcConn st, int64_t code, std::string detail) {
  const auto st1 = gc_push(st, h2::acr_h2_frame_goaway(int64_t{0}, code, detail));
  (void)(gc_flush(st1));
  (void)(gc_closed_loop(gc_shutdown(st1, detail)));
  return std::nullopt;
}

/// Enforce the RFC 9113 control-frame ACK budget for server PING and SETTINGS frames.
// local
// effects: (!io !actors !try)
[[nodiscard]] std::optional<GcConn> gc_ctl_reserve(GcConn st) {
  const auto nrecv = al_fx_add(st.ctl_recv, int64_t{1});
  if (nrecv > h2::acr_h2_max_ctl_frames()) {
    return gc_fatal(st, int64_t{11}, "control frame flood");
  } else {
    return gcconn_with_ctl_recv(st, nrecv);
  }
}

/// Process a complete decoded HEADERS/CONTINUATION block for client stream sid.
// local
// effects: (!io !actors !try)
[[nodiscard]] std::optional<GcConn> gc_finish_headers(GcConn st, int64_t sid, std::string block, bool es) {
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
    return gc_fatal(st, int64_t{9}, detail);
  }
  if (false) {
    const auto st1 = gcconn_with_dec(st, dec1);
    const auto ss = st1.streams;
    if ((!(al_has(ss, sid))) || al_truthy((al_get(ss, sid)).done)) {
      return st1;
    } else {
      const auto s = al_get(ss, sid);
      if (!al_truthy(s.headers_done)) {
        const auto ph = h2c::parse_header_block(pairs, int64_t{1});
        const auto perr = h2c::h2parsedheaders_err(ph);
        const auto hst = h2c::h2parsedheaders_status(ph);
        const auto clen = h2c::h2parsedheaders_clen(ph);
        const auto hdrs = gc::md_decode(h2c::h2parsedheaders_headers(ph));
        if (!(al_equal(perr, ""))) {
          return gc_complete_stream(
            gc_push(st1, h2::acr_h2_frame_rst_stream(sid, int64_t{1})),
            sid,
            int64_t{13},
            al_cat("malformed response headers: ", perr),
            {}
          );
        } else if ((hst >= int64_t{100}) && (hst < int64_t{200})) {
          if (es || (hst == int64_t{101})) {
            return gc_complete_stream(
              gc_push(st1, h2::acr_h2_frame_rst_stream(sid, int64_t{1})),
              sid,
              int64_t{13},
              "invalid informational response",
              {}
            );
          } else if (s.interim >= int64_t{8}) {
            return gc_complete_stream(
              gc_push(st1, h2::acr_h2_frame_rst_stream(sid, int64_t{11})),
              sid,
              int64_t{13},
              "too many interim responses",
              {}
            );
          } else {
            return gc_put(st1, sid, gcstream_with_interim(s, al_fx_add(s.interim, int64_t{1})));
          }
        } else if (es && (clen > int64_t{0})) {
          return gc_complete_stream(
            gc_push(st1, h2::acr_h2_frame_rst_stream(sid, int64_t{1})),
            sid,
            int64_t{13},
            "content-length mismatch",
            {}
          );
        } else if (es) {
          const auto st_msg = gc_resolve_status(hst, hdrs, {}, true);
          const auto s1 = gcstream_with_clen(
            gcstream_with_headers(
              gcstream_with_http_status(gcstream_with_headers_done(s, true), hst),
              hdrs
            ),
            clen
          );
          return gc_complete_stream(gc_put(st1, sid, s1), sid, al_head(st_msg), al_tail(st_msg), {});
        } else {
          return gc_put(
            st1,
            sid,
            gcstream_with_clen(
              gcstream_with_headers(
                gcstream_with_http_status(gcstream_with_headers_done(s, true), hst),
                hdrs
              ),
              clen
            )
          );
        }
      } else if (!es) {
        return gc_complete_stream(
          gc_push(st1, h2::acr_h2_frame_rst_stream(sid, int64_t{1})),
          sid,
          int64_t{13},
          "trailers without END_STREAM",
          {}
        );
      } else if ((s.clen >= int64_t{0}) && (!(s.recv_bytes == s.clen))) {
        return gc_complete_stream(
          gc_push(st1, h2::acr_h2_frame_rst_stream(sid, int64_t{1})),
          sid,
          int64_t{13},
          "content-length mismatch",
          {}
        );
      } else {
        const auto ph = h2c::parse_header_block(pairs, int64_t{2});
        const auto perr = h2c::h2parsedheaders_err(ph);
        if (!(al_equal(perr, ""))) {
          return gc_complete_stream(
            gc_push(st1, h2::acr_h2_frame_rst_stream(sid, int64_t{1})),
            sid,
            int64_t{13},
            al_cat("malformed trailers: ", perr),
            {}
          );
        } else {
          const auto trl = gc::md_decode(h2c::h2parsedheaders_headers(ph));
          const auto fr = al_if(grpc_input_pending_p(s.in_buf), [&]() { return al_cons(int64_t{13}, "truncated grpc response frame"); }, [&]() { return nullptr; });
          const auto st_msg = al_if((!al_is_null(fr)), [&]() { return fr; }, [&]() { return gc_resolve_status(s.http_status, s.headers, trl, false); });
          return gc_complete_stream(st1, sid, al_head(st_msg), al_tail(st_msg), trl);
        }
      }
    }
  }
  return std::nullopt;
}

/// Credit the connection receive window once a quarter of it is consumed.
// local
[[nodiscard]] GcConn gc_credit_conn(GcConn st, int64_t n) {
  const auto un = al_fx_add(st.conn_unacked, n);
  if (un >= al_fx_div(gc_conn_win(), int64_t{4})) {
    return gc_push(
      gcconn_with_conn_unacked(
        gcconn_with_conn_recv_win(st, al_fx_add(st.conn_recv_win, un)),
        int64_t{0}
      ),
      h2::acr_h2_frame_window_update(int64_t{0}, un)
    );
  } else {
    return gcconn_with_conn_unacked(st, un);
  }
}

/// Handle an incoming DATA frame on client stream sid.
// local
// effects: (!io !actors !try)
[[nodiscard]] std::optional<GcConn> gc_on_data(GcConn st, h2::H2frame frame) {
  const auto sid = h2::h2frame_stream_id(frame);
  const auto flags = h2::h2frame_flags(frame);
  const auto payload = h2::h2frame_payload(frame);
  const auto n = al_len(payload);
  const auto es = (!((flags & int64_t{1}) == int64_t{0}));
  const auto cwin = al_fx_sub(st.conn_recv_win, n);
  if (gc_idle_or_bad_sid_p(st, sid)) {
    return gc_fatal(st, int64_t{1}, "DATA on idle or invalid stream");
  } else if (cwin < int64_t{0}) {
    return gc_fatal(st, int64_t{3}, "connection receive window exceeded");
  } else {
    const auto st0 = gc_credit_conn(gcconn_with_conn_recv_win(st, cwin), n);
    const auto ss = st0.streams;
    if ((!(al_has(ss, sid))) || al_truthy((al_get(ss, sid)).done)) {
      return st0;
    } else {
      const auto s = al_get(ss, sid);
      const auto swin = al_fx_sub(s.recv_win, n);
      if (!al_truthy(s.headers_done)) {
        return gc_complete_stream(
          gc_push(st0, h2::acr_h2_frame_rst_stream(sid, int64_t{1})),
          sid,
          int64_t{13},
          "DATA before response HEADERS",
          {}
        );
      } else if (swin < int64_t{0}) {
        return gc_complete_stream(
          gc_push(st0, h2::acr_h2_frame_rst_stream(sid, int64_t{3})),
          sid,
          int64_t{13},
          "stream flow control error",
          {}
        );
      } else {
        const auto data = gc::strip_data(flags, payload);
        const auto nbytes = al_fx_add(s.recv_bytes, al_len(data));
        const auto clen = s.clen;
        if ((clen >= int64_t{0}) && ((nbytes > clen) || (al_truthy(es) && (!(nbytes == clen))))) {
          return gc_complete_stream(
            gc_push(st0, h2::acr_h2_frame_rst_stream(sid, int64_t{1})),
            sid,
            int64_t{13},
            "content-length mismatch",
            {}
          );
        } else {
          const auto fr = grpc_feed_frames(s.in_buf, data, st0.max_recv, al_truthy(es));
          const auto ferr = fr.err;
          const auto mq1 = mq_push_list(s.in_msgs, fr.msgs);
          const auto rw = s.recv_waiter;
          const auto deliver = ((!al_is_null(rw)) && (!mq_empty_p(mq1)));
          const auto pop_res = al_if(al_truthy(deliver), [&]() { return mq_pop(mq1); }, [&]() { return al_cons(nullptr, mq1); });
          const auto pop_m = al_head(pop_res);
          const auto rem_mq = al_tail(pop_res);
          const auto s1 = gcstream_with_recv_bytes(
            gcstream_with_recv_waiter(
              gcstream_with_in_msgs(
                gcstream_with_in_buf(
                  gcstream_with_unacked(gcstream_with_recv_win(s, swin), al_fx_add(s.unacked, n)),
                  fr.buf
                ),
                rem_mq
              ),
              al_if(al_truthy(deliver), [&]() { return nullptr; }, [&]() { return rw; })
            ),
            nbytes
          );
          const auto st1 = gc_credit_stream(gc_put(st0, sid, s1), sid);
          if (al_truthy(deliver) && (!al_is_null(pop_m))) {
            (void)(gc_ack_recv(rw, GrpcRecvMsg{pop_m}));
          }
          if (!al_is_null(ferr)) {
            return gc_complete_stream(
              gc_push(st1, h2::acr_h2_frame_rst_stream(sid, int64_t{8})),
              sid,
              al_head(ferr),
              al_tail(ferr),
              {}
            );
          } else if (al_truthy(es)) {
            const auto st_msg = gc_resolve_status(s1.http_status, s1.headers, {}, (nbytes == int64_t{0}));
            return gc_complete_stream(st1, sid, al_head(st_msg), al_tail(st_msg), {});
          } else {
            return st1;
          }
        }
      }
    }
  }
}

/// Maximum send window across active (non-done) client streams (or -2^32 when none are active).
// local
[[nodiscard]] int64_t gc_max_win(std::unordered_map<int64_t, GcStream> ss, std::vector<int64_t> ks, int64_t best) {
  if (al_list_empty(ks)) {
    return best;
  } else {
    const auto s = al_get(ss, al_head(ks));
    if (al_truthy(s.done)) {
      return gc_max_win(ss, al_tail(ks), best);
    } else {
      const auto w = s.send_win;
      return gc_max_win(
        ss,
        al_tail(ks),
        al_if((w > best), [&]() { return w; }, [&]() { return best; })
      );
    }
  }
}

/// Adjust every active stream send window by delta in one linear pass (overflow already checked against peak).
// local
[[nodiscard]] std::unordered_map<int64_t, GcStream> gc_adjust_wins(std::unordered_map<int64_t, GcStream> ss, std::vector<int64_t> ks, int64_t delta) {
  if (al_list_empty(ks)) {
    return ss;
  } else {
    const auto sid = al_head(ks);
    const auto s = al_get(ss, sid);
    if (al_truthy(s.done)) {
      return gc_adjust_wins(ss, al_tail(ks), delta);
    } else {
      return gc_adjust_wins(
        al_put(ss, sid, gcstream_with_send_win(s, al_fx_add(s.send_win, delta))),
        al_tail(ks),
        delta
      );
    }
  }
}

/// Apply and validate peer SETTINGS in O(K + M) (RFC 9113 Section 6.5.2/6.5.3), returning (cons err-code st).
// local
[[nodiscard]] std::pair<int64_t, GcConn> gc_settings_loop(GcConn st, std::string p, [[maybe_unused]] int64_t _off) {
  const auto ss = st.streams;
  const auto old_iw = st.peer_init_win;
  const auto mw = al_if(al_truthy(gc::grpc_settings_has_iws_p(p, int64_t{0}, al_len(p))), [&]() { return gc_max_win(ss, al_map_keys(ss), int64_t{-4294967296LL}); }, [&]() { return int64_t{-4294967296LL}; });
  const auto res = gc::grpc_parse_settings(p, old_iw, mw, st.peer_max_frame, st.peer_max_streams, true);
  const auto err = gc::grpcsettings_err(res);
  if (!(err == int64_t{0})) {
    return std::pair<int64_t, GcConn>{err, st};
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
    const auto ss1 = al_if((delta == int64_t{0}), [&]() { return ss; }, [&]() { return gc_adjust_wins(ss, al_map_keys(ss), delta); });
    return std::pair<int64_t, GcConn>{int64_t{0}, gcconn_with_peer_max_streams(
      gcconn_with_peer_max_frame(
        gcconn_with_peer_init_win(gcconn_with_streams(gcconn_with_enc(st, enc1), ss1), iw),
        gc::grpcsettings_mf(res)
      ),
      gc::grpcsettings_ms(res)
    )};
  }
}

/// Handle WINDOW_UPDATE enforcing RFC 9113 Section 6.9.1 zero-increment and 2^31 - 1 overflow rules.
// local
// effects: (!io !actors !try)
[[nodiscard]] std::optional<GcConn> gc_on_window_update(GcConn st, int64_t sid, int64_t inc) {
  if ((inc == int64_t{0}) && (sid == int64_t{0})) {
    return gc_fatal(st, int64_t{1}, "zero connection WINDOW_UPDATE");
  } else if (inc == int64_t{0}) {
    if (al_has(st.streams, sid)) {
      return gc_complete_stream(
        gc_push(st, h2::acr_h2_frame_rst_stream(sid, int64_t{1})),
        sid,
        int64_t{13},
        "zero stream WINDOW_UPDATE",
        {}
      );
    } else if ((sid >= st.next_sid) || ((sid & int64_t{1}) == int64_t{0})) {
      return gc_fatal(st, int64_t{1}, "zero WINDOW_UPDATE on idle stream");
    } else {
      return gc_push(st, h2::acr_h2_frame_rst_stream(sid, int64_t{1}));
    }
  } else if (sid == int64_t{0}) {
    const auto nw = al_fx_add(st.conn_send_win, inc);
    if (nw > int64_t{2147483647}) {
      return gc_fatal(st, int64_t{3}, "connection window overflow");
    } else {
      return gc_drain(gcconn_with_conn_send_win(st, nw));
    }
  } else if (al_has(st.streams, sid)) {
    const auto s = al_get(st.streams, sid);
    const auto nw = al_fx_add(s.send_win, inc);
    if (nw > int64_t{2147483647}) {
      return gc_complete_stream(
        gc_push(st, h2::acr_h2_frame_rst_stream(sid, int64_t{3})),
        sid,
        int64_t{13},
        "stream send window overflow",
        {}
      );
    } else {
      return gc_drain(gc_put(st, sid, gcstream_with_send_win(s, nw)));
    }
  } else if (gc_idle_or_bad_sid_p(st, sid)) {
    return gc_fatal(st, int64_t{1}, "WINDOW_UPDATE on idle or invalid stream");
  } else {
    return st;
  }
}

/// Fail all streams above last-sid when GOAWAY arrives or all streams when connection closes.
// local
// effects: (!actors !try)
[[nodiscard]] GcConn gc_fail_streams(GcConn st, std::vector<int64_t> ks, int64_t last_sid, int64_t code, std::string detail) {
  if (al_list_empty(ks)) {
    return st;
  } else {
    const auto sid = al_head(ks);
    return gc_fail_streams(
      al_if((sid > last_sid), [&]() { return gc_complete_stream(st, sid, code, detail, {}); }, [&]() { return st; }),
      al_tail(ks),
      last_sid,
      code,
      detail
    );
  }
}

/// Dispatch one incoming HTTP/2 frame on the streaming client connection.
// local
// effects: (!io !actors !try)
[[nodiscard]] std::optional<GcConn> gc_on_frame(GcConn st, h2::H2frame frame) {
  const auto ftype = h2::h2frame_ftype(frame);
  const auto flags = h2::h2frame_flags(frame);
  const auto sid = h2::h2frame_stream_id(frame);
  const auto payload = h2::h2frame_payload(frame);
  if (!(st.cont_sid == int64_t{0})) {
    if ((!(ftype == int64_t{9})) || (!(sid == st.cont_sid))) {
      return gc_fatal(st, int64_t{1}, "expected CONTINUATION");
    } else {
      const auto chunks = al_cons(payload, st.cont_chunks);
      if ((al_len(chunks) > int64_t{64}) || (gc::chunks_len(chunks, int64_t{0}) > int64_t{262144})) {
        return gc_fatal(st, int64_t{11}, "header block too large");
      } else if ((flags & int64_t{4}) == int64_t{0}) {
        return gcconn_with_cont_chunks(st, chunks);
      } else {
        return gc_finish_headers(
          gcconn_with_cont_es(
            gcconn_with_cont_chunks(gcconn_with_cont_sid(st, int64_t{0}), nullptr),
            nullptr
          ),
          sid,
          al_bytes_concat(al_reverse(chunks)),
          al_truthy(st.cont_es)
        );
      }
    }
  } else if ((!al_truthy(st.got_settings)) &&
    (!((ftype == int64_t{4}) && ((flags & int64_t{1}) == int64_t{0})))) {
    return gc_fatal(st, int64_t{1}, "first server frame must be SETTINGS");
  } else if (ftype == int64_t{0}) {
    return gc_on_data(st, frame);
  } else if (ftype == int64_t{1}) {
    if (gc_idle_or_bad_sid_p(st, sid)) {
      return gc_fatal(st, int64_t{1}, "HEADERS on idle or invalid stream");
    } else {
      const auto es = (!((flags & int64_t{1}) == int64_t{0}));
      const auto eh = (!((flags & int64_t{4}) == int64_t{0}));
      const auto block = gc::strip_headers(flags, payload);
      if (al_truthy(eh)) {
        return gc_finish_headers(st, sid, block, al_truthy(es));
      } else {
        return gcconn_with_cont_es(
          gcconn_with_cont_chunks(gcconn_with_cont_sid(st, sid), al_list(block)),
          es
        );
      }
    }
  } else if (ftype == int64_t{3}) {
    if (gc_idle_or_bad_sid_p(st, sid)) {
      return gc_fatal(st, int64_t{1}, "RST_STREAM on idle or invalid stream");
    } else {
      const auto ecode = gc::rd_u32(payload, int64_t{0});
      return gc_complete_stream(
        st,
        sid,
        [&]() -> AlVal {
          if (ecode == int64_t{8}) {
            return int64_t{1};
          } else if (ecode == int64_t{7}) {
            return int64_t{14};
          } else if (ecode == int64_t{11}) {
            return int64_t{8};
          } else {
            return int64_t{13};
          }
        }(),
        al_cat("stream reset (HTTP/2 error ", al_str(ecode), ")"),
        {}
      );
    }
  } else if (ftype == int64_t{4}) {
    if (!((flags & int64_t{1}) == int64_t{0})) {
      return st;
    } else {
      const auto r = gc_settings_loop(st, payload, int64_t{0});
      if (!(al_head(r) == int64_t{0})) {
        return gc_fatal(st, al_head(r), "invalid SETTINGS");
      } else {
        const auto st1 = gc_ctl_reserve(gcconn_with_got_settings(al_tail(r), true));
        if (al_is_null(st1)) {
          return std::nullopt;
        } else {
          return gc_drain(gc_push((*st1), h2::acr_h2_frame_settings_ack()));
        }
      }
    }
  } else if (ftype == int64_t{5}) {
    return gc_fatal(st, int64_t{1}, "PUSH_PROMISE received with ENABLE_PUSH=0");
  } else if (ftype == int64_t{6}) {
    if (!((flags & int64_t{1}) == int64_t{0})) {
      return st;
    } else {
      const auto st1 = gc_ctl_reserve(st);
      if (al_is_null(st1)) {
        return std::nullopt;
      } else {
        return gc_push((*st1), h2::acr_h2_frame_ping(payload, true));
      }
    }
  } else if (ftype == int64_t{7}) {
    const auto lsid = (gc::rd_u32(payload, int64_t{0}) & int64_t{2147483647});
    const auto ecode = gc::rd_u32(payload, int64_t{4});
    return gc_fail_streams(
      gcconn_with_goaway_in(st, true),
      al_map_keys(st.streams),
      lsid,
      int64_t{14},
      al_cat("connection GOAWAY (HTTP/2 error ", al_str(ecode), ")")
    );
  } else if (ftype == int64_t{8}) {
    return gc_on_window_update(st, sid, (gc::rd_u32(payload, int64_t{0}) & int64_t{2147483647}));
  } else if (ftype == int64_t{9}) {
    return gc_fatal(st, int64_t{1}, "unexpected CONTINUATION");
  } else {
    return st;
  }
}

/// Expire active streams whose per-RPC deadline elapsed, sending RST_STREAM(CANCEL).
// local
// effects: (!actors !try)
[[nodiscard]] GcConn gc_expire_due(GcConn st, std::vector<int64_t> ks, int64_t now) {
  if (al_list_empty(ks)) {
    return st;
  } else {
    const auto sid = al_head(ks);
    const auto s = al_get(st.streams, sid);
    const auto d = s.deadline;
    return gc_expire_due(
      [&]() -> AlVal {
        if ((!al_truthy(s.done)) && (d > int64_t{0}) && (d <= now)) {
          return gc_complete_stream(
            gc_push(st, h2::acr_h2_frame_rst_stream(sid, int64_t{8})),
            sid,
            int64_t{4},
            "deadline exceeded",
            {}
          );
        } else {
          return st;
        }
      }(),
      al_tail(ks),
      now
    );
  }
}

/// Earliest active stream deadline in ns, or 0 when no active stream has a deadline.
// local
[[nodiscard]] int64_t gc_next_deadline(std::unordered_map<int64_t, GcStream> ss, std::vector<int64_t> ks, int64_t best) {
  if (al_list_empty(ks)) {
    return best;
  } else {
    const auto s = al_get(ss, al_head(ks));
    const auto d = s.deadline;
    const auto next = al_if(((!al_truthy(s.done)) && (d > int64_t{0}) && ((best == int64_t{0}) || (d < best))), [&]() { return d; }, [&]() { return best; });
    return gc_next_deadline(ss, al_tail(ks), next);
  }
}

/// Flush buffered outbound frames to the transport.
// local
// effects: (!io !actors !try)
[[nodiscard]] bool gc_flush(GcConn st) {
  const auto wb = st.wbuf;
  if (al_is_null(wb)) {
    return true;
  } else {
    return al_truthy(gt::tr_write_all(st.tr, al_bytes_concat(al_reverse(wb)), int64_t{10000}));
  }
}

/// Shutdown transport and mark every unfinished stream failed with UNAVAILABLE.
// local
// effects: (!io !actors !try)
[[nodiscard]] GcConn gc_shutdown(GcConn st, std::string detail) {
  (void)(gt::tr_close(st.tr));
  return gc_fail_streams(st, al_map_keys(st.streams), int64_t{0}, int64_t{14}, detail);
}

/// Serve remaining buffered messages and final responses after transport EOF until closed or empty.
// local
// effects: (!actors !try)
[[nodiscard]] AlSym gc_closed_loop(GcConn st) {
  if (al_len(st.streams) == int64_t{0}) {
    return al_sym("closed");
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
    if (al_is_null(xar_msg)) {
      return al_sym("closed");
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<GcRecv>(xar_m)) {
        const auto sid = xar_v->sid;
        const auto reply_to = xar_v->reply_to;
        const auto tok = xar_v->tok;
        return gc_closed_loop(gc_on_recv(st, sid, reply_to, tok));
      }
      if (const auto* xar_v = al_get_if<GcFinish>(xar_m)) {
        const auto sid = xar_v->sid;
        const auto reply_to = xar_v->reply_to;
        const auto tok = xar_v->tok;
        return gc_closed_loop(gc_on_finish(st, sid, reply_to, tok));
      }
      if (const auto* xar_v = al_get_if<GcSend>(xar_m)) {
        [[maybe_unused]] const auto _sid = xar_v->sid;
        [[maybe_unused]] const auto _p_2 = xar_v->payload;
        const auto reply_to = xar_v->reply_to;
        const auto tok = xar_v->tok;
        (void)(gt::grpc_send(reply_to, GcBoolRes{tok, false}));
        return gc_closed_loop(st);
      }
      if (const auto* xar_v = al_get_if<GcCloseSend>(xar_m)) {
        [[maybe_unused]] const auto _sid = xar_v->sid;
        const auto reply_to = xar_v->reply_to;
        const auto tok = xar_v->tok;
        (void)(gt::grpc_send(reply_to, GcBoolRes{tok, false}));
        return gc_closed_loop(st);
      }
      if (const auto* xar_v = al_get_if<GcOpen>(xar_m)) {
        [[maybe_unused]] const auto _p_2 = xar_v->path;
        [[maybe_unused]] const auto _m = xar_v->md;
        [[maybe_unused]] const auto _t = xar_v->timeout_ms;
        const auto reply_to = xar_v->reply_to;
        const auto tok = xar_v->tok;
        (void)(gt::grpc_send(reply_to, GcOpenRes{tok, int64_t{-1}}));
        return gc_closed_loop(st);
      }
      if (const auto* xar_v = al_get_if<GcCancel>(xar_m)) {
        const auto sid = xar_v->sid;
        return gc_closed_loop(gc_on_cancel(st, sid));
      }
      if (const auto* xar_v = al_get_if<GcClose>(xar_m)) {
        const auto reply_to = xar_v->reply_to;
        const auto tok = xar_v->tok;
        (void)(gt::grpc_send(reply_to, GcBoolRes{tok, true}));
        return al_sym("closed");
      }
      return {};
    }
  }
}

/// Frame reader actor for a streaming client connection (O(wire) cursor + chunk-gather framing).
// local
// effects: (!io !actors !try)
[[nodiscard]] AlSym gc_reader_loop(h2::H2transport tr, std::string buf, int64_t off, AlPid<GcMsg> coord) {
  const auto xar_m = gs_read_frame_step(tr, buf, off);
  if (const auto* xar_v = al_get_if<GsRfOk>(xar_m)) {
    const auto frame = xar_v->frame;
    const auto nbuf = xar_v->buf;
    const auto noff = xar_v->off;
    if (!(al_truthy(gt::grpc_send(coord, GcInFrame{frame})))) {
      return al_sym("coord-gone");
    } else {
      const auto xar_msg = al_recv_timeout(int64_t{20000}); // recv-match
      if (al_is_null(xar_msg)) {
        return al_sym("coord-timeout");
      } else {
        const auto xar_m_2 = al_at_c<1>(xar_msg);
        if (const auto* xar_v_2 = al_get_if<GcReadNext>(xar_m_2)) {
          (void)xar_v_2;
          return gc_reader_loop(tr, nbuf, noff, coord);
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
  if (const auto* xar_v = al_get_if<GsRfErr>(xar_m)) {
    const auto code = xar_v->code;
    const auto detail = xar_v->detail;
    (void)(gt::grpc_send(coord, GcInEnd{code, detail}));
    return al_sym("proto-err");
  }
  if (const auto* xar_v = al_get_if<GsRfEof>(xar_m)) {
    (void)xar_v;
    (void)(gt::grpc_send(coord, GcInEnd{int64_t{0}, "eof"}));
    return al_sym("eof");
  }
  return {};
}

/// Handle one coordinator message, returning updated state or nil when connection closed.
// local
// effects: (!io !actors !try)
[[nodiscard]] std::optional<GcConn> gc_handle_msg(GcConn st, AlPid<GcReadAck> reader, int64_t until) {
  const auto wait_ms = al_if((until > int64_t{0}), [&]() { return gc::ms_until(until, net::acr_monotonic_ns()); }, [&]() { return int64_t{60000}; });
  const auto xar_msg = al_recv_timeout(wait_ms); // recv-match
  if (al_is_null(xar_msg)) {
    return st;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<GcInFrame>(xar_m)) {
      const auto frame = xar_v->frame;
      if (al_truthy(gt::grpc_send(reader, GcReadNext{}))) {
        return gc_on_frame(st, frame);
      } else {
        (void)(gc_shutdown(st, "reader unavailable"));
        return std::nullopt;
      }
    }
    if (const auto* xar_v = al_get_if<GcInEnd>(xar_m)) {
      const auto code = xar_v->code;
      const auto detail = xar_v->detail;
      if (code == int64_t{0}) {
        const auto st1 = gc_shutdown(st, detail);
        (void)(gc_closed_loop(st1));
        return std::nullopt;
      } else {
        return gc_fatal(st, code, detail);
      }
    }
    if (al_is_pair(xar_m) &&
      al_eq(al_head(xar_m), al_sym("down")) &&
      (al_is_pair(al_tail(xar_m)) &&
        (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
      const auto p = al_head(al_tail(xar_m));
      if (al_equal(p, reader)) {
        const auto st1 = gc_shutdown(st, "connection closed");
        (void)(gc_closed_loop(st1));
        return std::nullopt;
      }
    }
    if (const auto* xar_v = al_get_if<GcOpen>(xar_m)) {
      const auto path = xar_v->path;
      const auto md = xar_v->md;
      const auto tmo = xar_v->timeout_ms;
      const auto reply_to = xar_v->reply_to;
      const auto tok = xar_v->tok;
      return gc_on_open(st, path, md, tmo, reply_to, tok);
    }
    if (const auto* xar_v = al_get_if<GcSend>(xar_m)) {
      const auto sid = xar_v->sid;
      const auto payload = xar_v->payload;
      const auto reply_to = xar_v->reply_to;
      const auto tok = xar_v->tok;
      return gc_on_send(st, sid, payload, reply_to, tok);
    }
    if (const auto* xar_v = al_get_if<GcSendCancel>(xar_m)) {
      const auto sid = xar_v->sid;
      const auto tok = xar_v->tok;
      return gc_on_send_cancel(st, sid, tok);
    }
    if (const auto* xar_v = al_get_if<GcCloseSend>(xar_m)) {
      const auto sid = xar_v->sid;
      const auto reply_to = xar_v->reply_to;
      const auto tok = xar_v->tok;
      return gc_on_close_send(st, sid, reply_to, tok);
    }
    if (const auto* xar_v = al_get_if<GcCloseSendCancel>(xar_m)) {
      const auto sid = xar_v->sid;
      const auto tok = xar_v->tok;
      return gc_on_close_send_cancel(st, sid, tok);
    }
    if (const auto* xar_v = al_get_if<GcRecv>(xar_m)) {
      const auto sid = xar_v->sid;
      const auto reply_to = xar_v->reply_to;
      const auto tok = xar_v->tok;
      return gc_on_recv(st, sid, reply_to, tok);
    }
    if (const auto* xar_v = al_get_if<GcRecvCancel>(xar_m)) {
      const auto sid = xar_v->sid;
      const auto tok = xar_v->tok;
      return gc_on_recv_cancel(st, sid, tok);
    }
    if (const auto* xar_v = al_get_if<GcCancel>(xar_m)) {
      const auto sid = xar_v->sid;
      return gc_on_cancel(st, sid);
    }
    if (const auto* xar_v = al_get_if<GcFinish>(xar_m)) {
      const auto sid = xar_v->sid;
      const auto reply_to = xar_v->reply_to;
      const auto tok = xar_v->tok;
      return gc_on_finish(st, sid, reply_to, tok);
    }
    if (const auto* xar_v = al_get_if<GcClose>(xar_m)) {
      const auto reply_to = xar_v->reply_to;
      const auto tok = xar_v->tok;
      const auto st1 = gc_push(st, h2::acr_h2_frame_goaway(int64_t{0}, int64_t{0}, "client close"));
      (void)(gc_flush(st1));
      const auto ok = gt::tr_close(st1.tr);
      (void)(gc_fail_streams(st1, al_map_keys(st1.streams), int64_t{0}, int64_t{14}, "client closed"));
      (void)(gt::grpc_send(reply_to, GcBoolRes{tok, al_truthy(ok)}));
      return std::nullopt;
    }
    return std::nullopt;
  }
}

/// Main coordinator loop for a streaming gRPC client connection.
// local
// effects: (!io !actors !try)
[[nodiscard]] AlSym gc_loop(GcConn st, AlPid<GcReadAck> reader) {
  const auto now = net::acr_monotonic_ns();
  const auto s0 = gc_drain(gc_expire_due(st, al_map_keys(st.streams), now));
  if (!gc_flush(s0)) {
    (void)(gc_shutdown(s0, "write failed"));
    return al_sym("write-failed");
  } else {
    const auto s1 = gcconn_with_wbuf(s0, nullptr);
    const auto until = gc_next_deadline(s1.streams, al_map_keys(s1.streams), int64_t{0});
    const auto r = gc_handle_msg(s1, reader, until);
    if (al_is_null(r)) {
      return al_sym("closed");
    } else {
      return gc_loop((*r), reader);
    }
  }
}

/// Start a streaming client coordinator over transport tr.
// local
// effects: (!io !actors !try)
[[nodiscard]] std::optional<GrpcStreamConn> gc_start_conn(h2::H2transport tr, std::optional<AlPid<gt::Grpctlsctl>> ctl, std::string scheme, std::string auth, int64_t cipher, std::string alpn, std::string peer_cert, int64_t max_recv, int64_t max_send) {
  const auto init_wire = al_cat(h2::acr_h2_preface(), h2::acr_h2_frame_settings(
    al_list(
      al_cons(int64_t{2}, int64_t{0}),
      al_cons(int64_t{4}, gc_stream_win()),
      al_cons(int64_t{5}, int64_t{16384}),
      al_cons(int64_t{6}, int64_t{65536})
    )
  ), h2::acr_h2_frame_window_update(int64_t{0}, al_fx_sub(gc_conn_win(), int64_t{65535})));
  const auto mr = al_if((max_recv > int64_t{0}), [&]() { return gc::imin(max_recv, int64_t{16777216}); }, [&]() { return int64_t{4194304}; });
  const auto ms = al_if((max_send > int64_t{0}), [&]() { return gc::imin(max_send, int64_t{16777216}); }, [&]() { return int64_t{4194304}; });
  if (!(al_truthy(gt::tr_write_all(tr, init_wire, int64_t{10000})))) {
    (void)(gt::tr_close(tr));
    return std::nullopt;
  } else {
    const auto coord = al_spawn([=]() -> AlVal {
      const AlPid<GcMsg> me = al_self();
      const AlPid<GcReadAck> reader = al_spawn([=]() -> AlVal {
        (void)(al_monitor(me));
        (void)(gt::tr_watch(tr));
        return gc_reader_loop(tr, "", int64_t{0}, me);
      }, nullptr);
      const auto st = make_gcconn(
        tr,
        scheme,
        auth,
        h2::acr_h2_hpack_new(int64_t{4096}),
        h2::acr_h2_hpack_new(int64_t{4096}),
        AlMap{},
        int64_t{1},
        int64_t{0},
        nullptr,
        nullptr,
        gc_conn_win(),
        int64_t{0},
        int64_t{65535},
        int64_t{65535},
        int64_t{16384},
        int64_t{100},
        nullptr,
        nullptr,
        int64_t{0},
        mr,
        ms,
        nullptr
      );
      (void)(al_monitor(reader));
      return gc_loop(st, reader);
    }, nullptr);
    return make_grpcstreamconn(coord, tr, ctl, auth, cipher, alpn, peer_cert);
  }
}

/// Connect a cleartext h2c streaming gRPC client with explicit message size bounds.
// effects: (!io !actors !try)
[[nodiscard]] std::optional<GrpcStreamConn> grpc_stream_connect_opts(std::string host, int64_t port, int64_t max_recv, int64_t max_send) {
  const auto fd = net::acr_tcp_connect_opt(host, port, int64_t{10000});
  if (al_is_null(fd)) {
    return std::nullopt;
  } else {
    return gc_start_conn(
      h2::h2tcptransport(fd),
      std::nullopt,
      "http",
      al_cat(host, ":", al_str(port)),
      int64_t{0},
      "",
      "",
      max_recv,
      max_send
    );
  }
}

/// Connect a cleartext h2c streaming gRPC client with default 4 MiB message bounds.
// effects: (!io !actors !try)
[[nodiscard]] std::optional<GrpcStreamConn> grpc_stream_connect(std::string host, int64_t port) {
  return grpc_stream_connect_opts(host, port, int64_t{4194304}, int64_t{4194304});
}

/// Connect a TLS 1.3 ALPN h2 streaming gRPC client with explicit message size bounds.
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<GrpcStreamConn> grpc_stream_connect_tls_opts(std::string host, int64_t port, std::string sni, std::unordered_map<AlSym, std::string> opts, int64_t max_recv, int64_t max_send) {
  const auto link = grpc_h2_connect_tls(host, port, sni, opts);
  if (al_is_null(link)) {
    return std::nullopt;
  } else {
    const auto auth = al_cat(((al_len(sni) > int64_t{0}) ? sni : host), ":", al_str(port));
    return gc_start_conn(
      link.transport,
      link.ctl,
      "https",
      auth,
      link.cipher,
      link.alpn,
      link.peer_cert,
      max_recv,
      max_send
    );
  }
}

/// Connect a TLS 1.3 ALPN h2 streaming gRPC client with default 4 MiB message bounds.
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] std::optional<GrpcStreamConn> grpc_stream_connect_tls(std::string host, int64_t port, std::string sni, std::unordered_map<AlSym, std::string> opts) {
  return grpc_stream_connect_tls_opts(host, port, sni, opts, int64_t{4194304}, int64_t{4194304});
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

/// Await any GcReply matching tok from coord up to rem ms, fast-failing if coord exits (zero leaked monitors).
// local
// effects: !actors
[[nodiscard]] std::optional<GcReply> await_gc_reply(AlPid<GcMsg> coord, int64_t tok, int64_t slice, int64_t rem) {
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
      if (const auto* xar_v = al_get_if<GcOpenRes>(xar_m)) {
        const auto t0 = xar_v->tok;
        const auto s = xar_v->sid;
        if (t0 == tok) {
          return GcOpenRes{t0, s};
        }
      }
      if (const auto* xar_v = al_get_if<GcBoolRes>(xar_m)) {
        const auto t0 = xar_v->tok;
        const auto ok = xar_v->ok;
        if (t0 == tok) {
          return GcBoolRes{t0, al_truthy(ok)};
        }
      }
      if (const auto* xar_v = al_get_if<GcRecvRes>(xar_m)) {
        const auto t0 = xar_v->tok;
        const auto item = xar_v->item;
        if (t0 == tok) {
          return GcRecvRes{t0, item};
        }
      }
      if (const auto* xar_v = al_get_if<GcFinishRes>(xar_m)) {
        const auto t0 = xar_v->tok;
        const auto resp = xar_v->resp;
        if (t0 == tok) {
          return GcFinishRes{t0, resp};
        }
      }
      return nullptr;
    }
  }();
  if (!al_is_null(got)) {
    return got;
  } else if (al_fx_sub(rem, w) <= int64_t{0}) {
    return std::nullopt;
  } else if (_x_acr_rt_pid_alive(coord)) {
    return await_gc_reply(
      coord,
      tok,
      al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{250}; }),
      al_fx_sub(rem, w)
    );
  } else {
    return await_gc_reply(coord, tok, int64_t{0}, int64_t{0});
  }
}

/// Open a streaming gRPC RPC (bidi or client-stream) on conn; returns nil when refused, closed, or invalid.
// local
// effects: (!io !actors)
[[nodiscard]] std::optional<GrpcClientStream> open_stream_impl(GrpcStreamConn conn, std::string service, std::string method, std::unordered_map<std::string, std::string> md, int64_t timeout_ms) {
  const auto coord = conn.coord;
  if (!_x_acr_rt_pid_alive(coord)) {
    return std::nullopt;
  } else {
    const auto path = al_cat("/", service, "/", method);
    const auto tok = net::acr_monotonic_ns();
    const auto deadline = al_if((timeout_ms > int64_t{0}), [&]() { return al_fx_add(tok, al_fx_mul(gc::imin(timeout_ms, int64_t{86400000}), int64_t{1000000})); }, [&]() { return int64_t{0}; });
    const AlPid<GcReply> me = al_self();
    (void)(al_send(coord, GcOpen{path, md, timeout_ms, me, tok}));
    const auto sid = [&]() -> AlVal {
      const auto xar_m = await_gc_reply(coord, tok, int64_t{25}, int64_t{10000});
      if (const auto* xar_v = al_get_if<GcOpenRes>(xar_m)) {
        const auto s = xar_v->sid;
        return s;
      }
      return int64_t{-1};
    }();
    if (sid < int64_t{0}) {
      return std::nullopt;
    } else {
      return make_grpcclientstream(coord, sid, deadline);
    }
  }
}

/// Open a bidirectional streaming RPC on conn; returns nil if the stream cannot be opened.
// effects: (!io !actors)
[[nodiscard]] std::optional<GrpcClientStream> grpc_open_bidi(GrpcStreamConn conn, std::string service, std::string method, std::unordered_map<std::string, std::string> md, int64_t timeout_ms) {
  return open_stream_impl(conn, service, method, md, timeout_ms);
}

/// Open a client-streaming RPC on conn; returns nil if the stream cannot be opened.
// effects: (!io !actors)
[[nodiscard]] std::optional<GrpcClientStream> grpc_open_client_stream(GrpcStreamConn conn, std::string service, std::string method, std::unordered_map<std::string, std::string> md, int64_t timeout_ms) {
  return open_stream_impl(conn, service, method, md, timeout_ms);
}

/// Remaining wait budget in ms for a client stream operation (clamped to cap-ms).
// local
// effects: !io
[[nodiscard]] int64_t stream_wait_ms(GrpcClientStream cs, int64_t cap_ms) {
  const auto d = cs.deadline;
  if (d > int64_t{0}) {
    return gc::imin(cap_ms, al_fx_add(gc::ms_until(d, net::acr_monotonic_ns()), int64_t{2000}));
  } else {
    return cap_ms;
  }
}

/// Send one framed protobuf payload message on an open client/bidi stream; nil if closed/failed.
// effects: (!io !actors)
[[nodiscard]] bool grpc_client_send(GrpcClientStream cs, std::string payload) {
  const auto coord = cs.coord;
  if (!_x_acr_rt_pid_alive(coord)) {
    return false;
  } else {
    const auto sid = cs.sid;
    const auto tok = net::acr_monotonic_ns();
    const AlPid<GcReply> me = al_self();
    const auto wait = stream_wait_ms(cs, int64_t{60000});
    (void)(al_send(coord, GcSend{sid, payload, me, tok}));
    const auto xar_m = await_gc_reply(coord, tok, int64_t{25}, wait);
    if (const auto* xar_v = al_get_if<GcBoolRes>(xar_m)) {
      const auto ok = xar_v->ok;
      return al_truthy(ok);
    }
    if (_x_acr_rt_pid_alive(coord)) {
      (void)(al_send(coord, GcSendCancel{sid, tok}));
    }
    return false;
  }
}

/// Half-close the client send side (HTTP/2 END_STREAM on DATA) after flushing queued messages.
// effects: (!io !actors)
[[nodiscard]] bool grpc_client_close_send(GrpcClientStream cs) {
  const auto coord = cs.coord;
  if (!_x_acr_rt_pid_alive(coord)) {
    return false;
  } else {
    const auto sid = cs.sid;
    const auto tok = net::acr_monotonic_ns();
    const AlPid<GcReply> me = al_self();
    const auto wait = stream_wait_ms(cs, int64_t{30000});
    (void)(al_send(coord, GcCloseSend{sid, me, tok}));
    const auto xar_m = await_gc_reply(coord, tok, int64_t{25}, wait);
    if (const auto* xar_v = al_get_if<GcBoolRes>(xar_m)) {
      const auto ok = xar_v->ok;
      return al_truthy(ok);
    }
    if (_x_acr_rt_pid_alive(coord)) {
      (void)(al_send(coord, GcCloseSendCancel{sid, tok}));
    }
    return false;
  }
}

/// Receive the next framed message (or EOF/error) from the server, waiting at most timeout-ms.
// effects: (!io !actors)
[[nodiscard]] GrpcRecvItem grpc_client_recv_timeout(GrpcClientStream cs, int64_t timeout_ms) {
  const auto coord = cs.coord;
  if (!_x_acr_rt_pid_alive(coord)) {
    return GrpcRecvErr{int64_t{14}, "connection closed"};
  } else {
    const auto sid = cs.sid;
    const auto tok = net::acr_monotonic_ns();
    const AlPid<GcReply> me = al_self();
    const auto wait = al_if((timeout_ms > int64_t{0}), [&]() { return timeout_ms; }, [&]() { return stream_wait_ms(cs, int64_t{60000}); });
    (void)(al_send(coord, GcRecv{sid, me, tok}));
    const auto xar_m = await_gc_reply(coord, tok, int64_t{25}, wait);
    if (const auto* xar_v = al_get_if<GcRecvRes>(xar_m)) {
      const auto item = xar_v->item;
      return item;
    }
    if (_x_acr_rt_pid_alive(coord)) {
      (void)(al_send(coord, GcRecvCancel{sid, tok}));
      return GrpcRecvErr{int64_t{4}, "recv timeout"};
    } else {
      return GrpcRecvErr{int64_t{14}, "connection closed"};
    }
  }
}

/// Receive the next framed message (or EOF/error) from the server, bounded by the RPC deadline.
// effects: (!io !actors)
[[nodiscard]] GrpcRecvItem grpc_client_recv(GrpcClientStream cs) {
  return grpc_client_recv_timeout(cs, int64_t{0});
}

/// Cancel an active client/bidi stream immediately with HTTP/2 RST_STREAM(CANCEL).
// effects: !actors
[[nodiscard]] bool grpc_client_cancel(GrpcClientStream cs) {
  (void)(al_send(cs.coord, GcCancel{cs.sid}));
  return true;
}

/// Await stream completion and return final gRPC status, message, headers, trailers, and any unread messages.
// effects: (!io !actors)
[[nodiscard]] GrpcStreamResponse grpc_client_finish(GrpcClientStream cs) {
  const auto coord = cs.coord;
  if (!_x_acr_rt_pid_alive(coord)) {
    return stream_err(int64_t{14}, "connection closed");
  } else {
    const auto tok = net::acr_monotonic_ns();
    const AlPid<GcReply> me = al_self();
    const auto wait = stream_wait_ms(cs, int64_t{60000});
    (void)(al_send(coord, GcFinish{cs.sid, me, tok}));
    const auto xar_m = await_gc_reply(coord, tok, int64_t{25}, wait);
    if (const auto* xar_v = al_get_if<GcFinishRes>(xar_m)) {
      const auto resp = xar_v->resp;
      return resp;
    }
    if (_x_acr_rt_pid_alive(coord)) {
      return stream_err(int64_t{4}, "deadline exceeded");
    } else {
      return stream_err(int64_t{14}, "connection closed");
    }
  }
}

/// Rotate TLS sending keys on a streaming client connection; nil on h2c.
// effects: !actors
[[nodiscard]] bool grpc_stream_rekey(GrpcStreamConn conn, bool request_peer) {
  const auto ctl = conn.ctl;
  if (al_is_null(ctl)) {
    return false;
  } else {
    return grpc_h2_tls_rekey(ctl, request_peer);
  }
}

/// Gracefully close a streaming client connection with GOAWAY(NO_ERROR) and wait for closure.
// effects: (!io !actors !try)
[[nodiscard]] bool grpc_stream_close(GrpcStreamConn conn) {
  const auto coord = conn.coord;
  const auto tok = net::acr_monotonic_ns();
  const AlPid<GcReply> me = al_self();
  (void)(al_monitor(coord));
  {
    const auto xar_m = conn.transport;
    bool xar_mdone = false;
    if (!xar_mdone && (false)) {
      xar_mdone = true;
      (void)(nullptr);
    }
    if (!xar_mdone && (false)) {
      xar_mdone = true;
      (void)(al_monitor(writer));
    }
  }
  (void)(al_send(coord, GcClose{me, tok}));
  const auto ok = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<GcBoolRes>(xar_m)) {
        const auto t0 = xar_v->tok;
        const auto r = xar_v->ok;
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
          return r;
        }
      }
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        if (al_equal(p, coord)) {
          return nullptr;
        }
      }
      return nullptr;
    }
  }();
  const auto xar_m = conn.transport;
  if (false) {
    return al_truthy(ok);
  }
  if (false) {
    const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m_2 = al_at_c<1>(xar_msg);
      if (al_is_pair(xar_m_2) &&
        al_eq(al_head(xar_m_2), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m_2)) &&
          (al_is_pair(al_tail(al_tail(xar_m_2))) && al_is_null(al_tail(al_tail(al_tail(xar_m_2))))))) {
        const auto p = al_head(al_tail(xar_m_2));
        const auto reason = al_head(al_tail(al_tail(xar_m_2)));
        if (al_equal(p, writer)) {
          return (al_truthy(ok) && (al_eq(reason, al_sym("normal")) || al_eq(reason, al_sym("noproc"))));
        }
      }
      return false;
    }
  }
  return false;
}

/// Transfer a transport only after acknowledged admission; otherwise close it here.
// local
// effects: (!io !actors !try)
[[nodiscard]] bool gs_handoff(AlPid<GsMgrMsg> mgr, h2::H2transport tr, std::string pc) {
  const auto deadline = al_fx_add(net::acr_monotonic_ns(), int64_t{1000000000});
  if (al_truthy(gt::grpc_send(mgr, GsMgrAccept{tr, pc, al_self(), deadline})) &&
    al_truthy([&]() -> AlVal {
      const auto xar_msg = al_recv(); // recv-match
      if (const auto* xar_v = al_get_if<GsAcceptAcked>(xar_msg)) {
        const auto d = xar_v->deadline;
        const auto owned = xar_v->owned;
        if (d == deadline) {
          return owned;
        }
      }
      if (al_is_pair(xar_msg) &&
        al_eq(al_head(xar_msg), al_sym("down")) &&
        (al_is_pair(al_tail(xar_msg)) &&
          (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
        const auto p = al_head(al_tail(xar_msg));
        if (al_equal(p, mgr)) {
          return nullptr;
        }
      }
      return nullptr;
    }())) {
    return true;
  } else {
    (void)(gt::tr_close(tr));
    return false;
  }
}

/// One TLS handshake actor: run the parsed server profile (ALPN h2 enforced) on one accepted socket.
// local
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] AlSym gs_tls_hs_one(int64_t fd, tls::Tlsservercfg cfg, int64_t tmo, AlPid<GsMgrMsg> mgr, AlPid<GsPoolMsg> lp) {
  const auto link = grpc_tls_link(tls::acr_tls_accept_fd_opts(fd, cfg, tmo));
  const AlPid<GsAcceptAck> me = al_self();
  (void)(gt::grpc_send(lp, GsHsDone{me}));
  if (al_is_null(link)) {
    return al_sym("failed");
  } else {
    (void)(gs_handoff(mgr, link.transport, link.peer_cert));
    return al_sym("accepted");
  }
}

/// Forget finished handshakes whose reports already arrived, closing sockets of crashed handshake actors.
// local
// effects: (!io !actors)
[[nodiscard]] GsHs gs_hs_reap(GsHs hs) {
  const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
  if (al_is_null(xar_msg)) {
    return hs;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<GsHsDone>(xar_m)) {
      const auto a = xar_v->acceptor;
      return gs_hs_reap(al_del(hs, a));
    }
    if (al_is_pair(xar_m) &&
      al_eq(al_head(xar_m), al_sym("down")) &&
      (al_is_pair(al_tail(xar_m)) &&
        (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
      const auto a = al_head(al_tail(xar_m));
      if (al_has(hs, a)) {
        (void)(net::acr_tcp_close(al_get(hs, a)));
      }
      return gs_hs_reap(al_del(hs, a));
    }
    return {};
  }
}

/// Close every in-flight handshake socket so a stopping server never waits for slow clients.
// local
// effects: !io
[[nodiscard]] bool gs_hs_cancel(GsHs hs, std::vector<AlPid<GsAcceptAck>> ks) {
  if (al_list_empty(ks)) {
    return true;
  } else {
    (void)(net::acr_tcp_close(al_get(hs, al_head(ks))));
    return gs_hs_cancel(hs, al_tail(ks));
  }
}

/// Wait (bounded by until) for cancelled handshake actors to report or exit.
// local
// effects: (!io !actors)
[[nodiscard]] bool gs_hs_drain(GsHs hs, int64_t until) {
  const auto left = gc::ms_until(until, net::acr_monotonic_ns());
  if ((al_len(hs) == int64_t{0}) || (left == int64_t{0})) {
    return (al_len(hs) == int64_t{0});
  } else {
    const auto xar_msg = al_recv_timeout(left); // recv-match
    if (al_is_null(xar_msg)) {
      return gs_hs_drain(hs, until);
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<GsHsDone>(xar_m)) {
        const auto a = xar_v->acceptor;
        return gs_hs_drain(al_del(hs, a), until);
      }
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto a = al_head(al_tail(xar_m));
        return gs_hs_drain(al_del(hs, a), until);
      }
      return false;
    }
  }
}

/// TLS accept loop: accept TCP sockets and spawn one bounded handshake actor per socket (max 256).
// effects: (!io !fs-ro !actors !try)
[[nodiscard]] AlSym gs_tls_accept_loop(int64_t lfd, tls::Tlsservercfg cfg, int64_t tmo, AlPid<GsMgrMsg> mgr, GsHs hs) {
  const auto fd = net::acr_tcp_accept_opt(lfd, int64_t{-1});
  const auto hs1 = gs_hs_reap(hs);
  if (!al_is_null(fd)) {
    if (al_len(hs1) >= int64_t{256}) {
      (void)(net::acr_tcp_close(fd));
      return gs_tls_accept_loop(lfd, cfg, tmo, mgr, hs1);
    } else {
      const AlPid<GsPoolMsg> lp = al_self();
      const AlPid<GsAcceptAck> a = al_spawn([=]() -> AlVal {
        (void)(al_monitor(mgr));
        return gs_tls_hs_one(fd, cfg, tmo, mgr, lp);
      }, nullptr);
      (void)(al_monitor(a));
      return gs_tls_accept_loop(lfd, cfg, tmo, mgr, al_put(hs1, a, fd));
    }
  } else if (al_is_null(net::acr_tcp_read_opt(lfd, int64_t{0}, int64_t{0}))) {
    (void)(gs_hs_cancel(hs1, al_map_keys(hs1)));
    (void)(gs_hs_drain(hs1, al_fx_add(net::acr_monotonic_ns(), int64_t{2000000000})));
    (void)(gt::grpc_send(mgr, GsMgrAcceptorDone{}));
    return al_sym("stopped");
  } else {
    {
      const auto xar_msg = al_recv_timeout(int64_t{20}); // recv-match
      if (al_is_null(xar_msg)) {
        (void)(nullptr);
      } else {
      }
    }
    return gs_tls_accept_loop(lfd, cfg, tmo, mgr, hs1);
  }
}

/// Cleartext h2c accept loop: hand each accepted socket to the manager until the listener closes.
// effects: (!io !actors !try)
[[nodiscard]] AlSym gs_tcp_accept_loop(int64_t lfd, AlPid<GsMgrMsg> mgr) {
  const auto fd = net::acr_tcp_accept_opt(lfd, int64_t{-1});
  if (!al_is_null(fd)) {
    (void)(gs_handoff(mgr, h2::h2tcptransport(fd), ""));
    return gs_tcp_accept_loop(lfd, mgr);
  } else if (al_is_null(net::acr_tcp_read_opt(lfd, int64_t{0}, int64_t{0}))) {
    (void)(gt::grpc_send(mgr, GsMgrAcceptorDone{}));
    return al_sym("stopped");
  } else {
    {
      const auto xar_msg = al_recv_timeout(int64_t{20}); // recv-match
      if (al_is_null(xar_msg)) {
        (void)(nullptr);
      } else {
      }
    }
    return gs_tcp_accept_loop(lfd, mgr);
  }
}

}  // namespace acr_grpc_stream

