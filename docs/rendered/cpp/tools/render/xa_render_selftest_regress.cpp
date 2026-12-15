// [Alien pure view (cpp) | 82 fns, 0 structs | 36 effectful]
// effects: sys-exec=14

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
inline AlVal al_values() { return {}; }
template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }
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
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline std::vector<std::string> al_sys_argv() { return {}; }
inline int64_t al_sys_mkdir(const std::string&) { return 0; }

[[nodiscard]] AlVal xar_st_malformed_langs(std::string cname, std::string src, auto forms, auto langs);
[[nodiscard]] bool xar_st_clean_err_loop(std::string src, auto forms, XarStrlist langs, std::string want);
[[nodiscard]] bool xar_st_slash_trait_and_strip_ok();

/// Wave 2 typing parity: explicit fn type params, type aliases (concrete/generic/module-scoped/phantom),
/// and checked `(fn () R)` / `(fn (A B) R)` across all 7 targets with live python3, node, gofmt, and erlc.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_wave2_typing(auto td) {
  const auto src = al_cat(";; Integer score alias.\n", "(type Score i64)\n", ";; String-to-i64 environment map.\n", "(type Env (map str i64))\n", "(type (Table v) (map str v))\n", "(type Thunk (fn () i64))\n", "(type (Mapper a b) (fn ((list a) (fn (a) b)) (list b)))\n", "(type (Phantom v) i64)\n", ";; Swap the two elements of a pair.\n", "(def (swap a b) ((p (pair a b))) -> (pair b a)\n", "  (cons (cdr p) (car p)))\n", "(def- (id t) ((x t)) -> t\n", "  (let (((y t) x)) y))\n", "(defun (apply-fn a b) ((f (fn (a) b)) (x a)) -> b\n", "  (f x))\n", "(defun-local (const-fn a b) ((x a) (y b)) -> a\n", "  x)\n", "(def run-thunk ((f (fn () i64))) -> Score\n", "  (f))\n", "(def combine2 ((f (fn (i64 str) bool)) (n i64) (s str)) -> bool\n", "  (f n s))\n", "(def (map-head a b) ((xs (list a)) (f (fn (a) b))) -> (list b)\n", "  (list (f (car xs))))\n", "(def lookup-score ((e Env) (k str)) -> Score\n", "  (map-get-or e k 0))\n", "(def pvec-erl-ops ((p (pvec i64))) -> i64\n", "  (if (pvecp p) (+ (pvec-len p) (pvec-ref p 0)) 0))\n", "(module PolyMod\n", "  (export mswap mid BoxTable)\n", "  (type (BoxTable v) (map str v))\n", "  ;; Module-scoped generic swap.\n", "  (def (mswap a b) ((p (pair a b))) -> (pair b a)\n", "    (cons (cdr p) (car p)))\n", "  (def (mid a) ((x a)) -> a x))\n", "(def use-mod ()\n", "  (list (apply-fn (lambda (n) (+ n 1)) 41)\n", "        (const-fn 7 \"ok\")\n", "        (run-thunk (lambda () 99))\n", "        (id 5)\n", "        (PolyMod/mid 20)))\n");
  const auto pres = xar_parse_lisp(src);
  if (al_is_null(al_head(pres))) {
    return xar_st_report("wave2-typing-all-langs", nullptr, al_tail(pres));
  } else {
    const auto forms = al_tail(pres);
    return xar_st_m_render_src(
      src,
      forms,
      py("py")(js("js"), ts("ts"), rs("rust"), go_out(al_sym(":go")), erl_out("erl"), cmp_src(al_sym(":cmp-src")), cmp_ast(al_sym(":cmp"))),
      xar_with_py_js_check(
        td,
        "w2ty",
        py,
        js,
        py_syn_ok,
        py_syn_err,
        js_syn_ok,
        js_syn_err,
        xar_st_m_with_val(
          td,
          (go_fmt_ok(go_fmt_err, "w2_typing.go", go_out, "go"))(erlc_ok(erlc_err, "alien_mod.erl", erl_out, "erl")),
          [&]() -> AlVal {
            const auto pyb = xar_which_cached("python3", td);
            const auto nodeb = xar_which_cached("node", td);
            const auto py_want = "[42, 7, 99, 5, 20]";
            const auto js_want = "42,7,99,5,20";
            const auto [py_run, py_det] = xar_exec_expect(
              "python3",
              pyb,
              al_list(pyb, "-"),
              al_cat(py, "\nprint(use_mod())\n"),
              py_want,
              "wave2-typing python",
              al_cat(td, "/x")
            );
            const auto [js_run, js_det] = xar_exec_expect(
              "node",
              nodeb,
              al_list(nodeb, "-"),
              al_cat(js, "\nconsole.log(useMod().map(String).join(','));\n"),
              js_want,
              "wave2-typing node",
              al_cat(td, "/x")
            );
            const auto py_chk = xar_has_all(
              py,
              "# Integer score alias.\ntype Score = int",
              "# String-to-i64 environment map.\ntype Env = dict[str, int]",
              "type Table[V] = dict[str, V]",
              "type Thunk = Callable[[], int]",
              "type Mapper[A, B] = Callable[[list[A], Callable[[A], B]], list[B]]",
              "# Swap the two elements of a pair.\ndef swap[A, B](p: tuple[A, B]) -> tuple[B, A]:",
              "def id[T](x: T) -> T:",
              "y: T = x",
              "def apply_fn[A, B](f: Callable[[A], B], x: A) -> B:",
              "def run_thunk(f: Callable[[], int]) -> Score:",
              "def combine2(f: Callable[[int, str], bool], n: int, s: str) -> bool:",
              "type Polymod__BoxTable[V] = dict[str, V]",
              "def polymod__mswap[A, B](p: tuple[A, B]) -> tuple[B, A]:",
              "polymod__mid("
            );
            const auto js_chk = xar_has_all(
              js,
              "/** @typedef {bigint} Score */",
              "/** @typedef {ReadonlyMap<string, bigint>} Env */",
              "/** @template V @typedef {ReadonlyMap<string, V>} Table */",
              "/** @template A, B @param {[A, B]} p @returns {[B, A]} */\nfunction swap(p)",
              "/** @template T @param {T} x @returns {T} */\nfunction id(x)",
              "/** @template V @typedef {ReadonlyMap<string, V>} Polymod__BoxTable */",
              "/** @template A, B @param {[A, B]} p @returns {[B, A]} */\nfunction polymod__mswap(p)"
            );
            const auto ts_chk = xar_has_all(
              ts,
              "export type Score = bigint;",
              "export type Env = ReadonlyMap<string, bigint>;",
              "export type Table<V> = ReadonlyMap<string, V>;",
              "export type Thunk = (() => bigint);",
              "export type Mapper<A, B> = ((a0: readonly A[], a1: ((a0: A) => B)) => readonly B[]);",
              "export function swap<A, B>(p: [A, B]): [B, A]",
              "function id<T>(x: T): T",
              "const y: T = x;",
              "export function runThunk(f: (() => bigint)): Score",
              "export function combine2(f: ((a0: bigint, a1: string) => boolean), n: bigint, s: string): boolean",
              "export namespace polymod",
              "export type BoxTable<V> = ReadonlyMap<string, V>;",
              "export function mswap<A, B>(p: [A, B]): [B, A]"
            );
            const auto rs_chk = xar_has_all(
              rs,
              "pub type Score = i64;",
              "pub type Env = HashMap<String, i64>;",
              "pub type Table<V> = HashMap<String, V>;",
              "pub type Thunk = Box<dyn Fn() -> i64>;",
              "pub type Mapper<A, B> = Box<dyn Fn(Vec<A>, Box<dyn Fn(A) -> B>) -> Vec<B>>;",
              "pub fn swap<A, B>(p: (A, B)) -> (B, A)",
              "fn id<T>(x: T) -> T",
              "let y: T = x;",
              "pub fn run_thunk(f: impl Fn() -> i64) -> Score",
              "pub fn combine2(f: impl Fn(i64, String) -> bool, n: i64, s: String) -> bool",
              "pub mod polymod",
              "pub type BoxTable<V> = HashMap<String, V>;",
              "pub fn mswap<A, B>(p: (A, B)) -> (B, A)"
            );
            const auto go_chk = xar_has_all(
              go_out,
              "type Score = int64",
              "type Env = map[string]int64",
              "type Table[V any] = map[string]V",
              "type Thunk = func() int64",
              "type Mapper[A any, B any] = func([]A, func(A) B) []B",
              "func swap[A any, B any](p struct{ Head A; Tail B }) struct{ Head B; Tail A }",
              "func id[T any](x T) T",
              "func runThunk(f func() int64) Score",
              "func combine2(f func(int64, string) bool, n int64, s string) bool",
              "type Polymod__BoxTable[V any] = map[string]V",
              "func polymod__mswap[A any, B any](p struct{ Head A; Tail B }) struct{ Head B; Tail A }"
            );
            const auto erl_chk = xar_has_all(
              erl_out,
              "-export_type([score/0, env/0, table/1, thunk/0, mapper/2, phantom/1, polymod__boxtable/1]).",
              "-type score() :: integer().",
              "-type env() :: #{string() => integer()}.",
              "-type table(V) :: #{string() => V}.",
              "-type thunk() :: fun(() -> integer()).",
              "-type mapper(A, B) :: fun((list(A), fun((A) -> B)) -> list(B)).",
              "-type phantom(_V) :: integer().",
              "-type polymod__boxtable(V) :: #{string() => V}.",
              "-spec swap({A, B}) -> {B, A}.",
              "-spec id(T) -> T.",
              "-spec run_thunk(fun(() -> integer())) -> score().",
              "-spec combine2(fun((integer(), string()) -> boolean()), integer(), string()) -> boolean().",
              "polymod__mswap/1",
              "-spec polymod__mswap({A, B}) -> {B, A}.",
              "al_vecp(P)",
              "al_len(P)",
              "al_at(P, 0)"
            );
            const auto cmp_src_ok = al_and(
              (!al_is_null(al_head(xar_parse_lisp(cmp_src)))),
              [&]() -> AlVal {
                return xar_st_m_chk(
                  cmp_src,
                  _has(
                    "(type Score i64)",
                    "(type Env (map str i64))",
                    "(type (Table v) (map str v))",
                    "(type Thunk (fn () i64))",
                    "(def (swap a b) ((p (pair a b))) -> (pair b a)",
                    "(def- (id t) ((x t)) -> t",
                    "(def (apply-fn a b) ((f (fn (a) b)) (x a)) -> b",
                    "(def- (const-fn a b) ((x a) (y b)) -> a"
                  ),
                  _no("(defun ", "(defun-local ")
                );
              }
            );
            const auto cmp_ast_ok = al_and(
              (!al_is_null(al_head(xar_parse_lisp(cmp_ast)))),
              [&]() -> AlVal {
                return xar_st_m_chk(
                  cmp_ast,
                  _has(
                    "(type score i64)",
                    "(type env (map str i64))",
                    "(type (table v) (map str v))",
                    "(type thunk (fn () i64))",
                    "(def (swap a b)",
                    "(def- (id t)",
                    "(def (apply-fn a b)",
                    "(def- (const-fn a b)"
                  ),
                  _no("(fn nil ", "(defun ", "(defun-local ")
                );
              }
            );
            const auto ok = al_and(
              py_syn_ok,
              [&]() -> AlVal {
                return al_and(
                  js_syn_ok,
                  [&]() -> AlVal {
                    return al_and(
                      go_fmt_ok,
                      [&]() -> AlVal {
                        return al_and(
                          erlc_ok,
                          [&]() -> AlVal {
                            return al_and(
                              py_run,
                              [&]() -> AlVal {
                                return al_and(
                                  js_run,
                                  [&]() -> AlVal {
                                    return al_and(
                                      py_chk,
                                      [&]() -> AlVal {
                                        return al_and(
                                          js_chk,
                                          [&]() -> AlVal {
                                            return al_and(
                                              ts_chk,
                                              [&]() -> AlVal {
                                                return al_and(
                                                  rs_chk,
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      go_chk,
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          erl_chk,
                                                          [&]() -> AlVal {
                                                            return al_and(cmp_src_ok, [&]() -> AlVal { return cmp_ast_ok; });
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
            const auto [edge_ok, edge_err] = xar_st_wave2_edge_checks(td);
            const auto all_ok = al_and(ok, [&]() -> AlVal { return edge_ok; });
            return xar_st_report(
              "wave2-typing-all-langs",
              all_ok,
              [&]() -> AlVal {
                if (al_truthy(all_ok)) {
                  return al_cat("fn type params, type aliases (concrete/generic/module/phantom/nested/edge), (fn () R)/(fn (A B) R) across py/js/ts/rust/go/erl/compact + python3/node/gofmt/erlc ok", xar_live_skip_note(py_det, js_det));
                } else {
                  return al_cat(xar_st_m_okstrs(
                    "py_syn"(py_syn_ok, py_syn_err),
                    "js_syn"(js_syn_ok, js_syn_err),
                    "gofmt"(go_fmt_ok, go_fmt_err),
                    "erlc"(erlc_ok, erlc_err)
                  ), " py_run=", al_if(al_truthy(py_run), [&]() { return "t"; }, [&]() { return al_cat("nil:", py_det); }), " js_run=", al_if(al_truthy(js_run), [&]() { return "t"; }, [&]() { return al_cat("nil:", js_det); }), xar_st_m_flags(
                    "py"(py_chk),
                    "js"(js_chk),
                    "ts"(ts_chk),
                    "rs"(rs_chk),
                    "go"(go_chk),
                    "erl"(erl_chk),
                    "cmp_src"(cmp_src_ok),
                    "cmp_ast"(cmp_ast_ok)
                  ), " ", edge_err);
                }
              }()
            );
          }()
        )
      )
    );
  }
}

/// Sol-1 + Rev-H1: CLI compact stdout must preserve EOF-only `#!` (exact bytes 23 21) on pipe, file, compound redirect, unlinked fd (0 files created), and socketpair.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xar_st_sol_1_shebang_eof(auto td) {
  const auto self_r = al_try([=]() -> AlVal {
    return sys_readlink("/proc/self/exe");
  });
  const auto self_exe = [&]() -> AlVal {
    if (al_eq(al_at_c<0>(self_r), al_sym("ok")) &&
      al_is_str(al_at_c<1>(self_r)) &&
      (al_len(al_at_c<1>(self_r)) > int64_t{0})) {
      return al_at_c<1>(self_r);
    } else {
      return al_head(al_sys_argv());
    }
  }();
  const auto f_sb = xar_path_join(td, "shebang.aln");
  const auto f_out = xar_path_join(td, "out.bin");
  const auto f_cmp = xar_path_join(td, "cmp.bin");
  const auto u_dir = xar_path_join(td, "u");
  [[maybe_unused]] const auto _w = al_write_file(f_sb, "#!");
  [[maybe_unused]] const auto _mu = al_sys_mkdir(u_dir);
  const auto r_pipe = al_sys_exec(al_list(self_exe, "--lang", "compact", "--file", f_sb), "");
  const auto r_file = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "\"$1\" --lang compact --file \"$2\" > \"$3\"",
    "_",
    self_exe,
    f_sb,
    f_out
  ), "");
  const auto file_bytes = al_if((al_head(r_file) == int64_t{0}), [&]() { return al_read_file(f_out); }, [&]() { return ""; });
  const auto r_cmp = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "(\"$1\" --lang compact --file \"$2\"; printf 'AFTER\\n') > \"$3\"",
    "_",
    self_exe,
    f_sb,
    f_cmp
  ), "");
  const auto cmp_bytes = al_if((al_head(r_cmp) == int64_t{0}), [&]() { return al_read_file(f_cmp); }, [&]() { return ""; });
  const auto r_unlk = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "exec 3<>\"$3/t\"; rm -f -- \"$3/t\"; \"$1\" --lang compact --file \"$2\" >&3 || exit 1; cat /proc/self/fd/3; exec 3>&-",
    "_",
    self_exe,
    f_sb,
    u_dir
  ), "");
  const auto u_entries = sys_readdir(u_dir);
  const auto r_sock = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "if command -v python3 >/dev/null 2>&1; then python3 -c 'import socket,subprocess,sys; a,b=socket.socketpair(); subprocess.run([sys.argv[1],\"--lang\",\"compact\",\"--file\",sys.argv[2]],stdout=b,check=True); b.close(); data=a.recv(64); a.close(); sys.exit(0 if data==b\"#!\" else 1)' \"$1\" \"$2\"; else exit 0; fi",
    "_",
    self_exe,
    f_sb
  ), "");
  const auto ok = ((al_head(r_pipe) == int64_t{0}) &&
    al_equal(al_head(al_tail(r_pipe)), "#!") &&
    (al_head(r_file) == int64_t{0}) &&
    al_equal(file_bytes, "#!") &&
    (al_head(r_cmp) == int64_t{0}) &&
    al_equal(cmp_bytes, "#!AFTER\n") &&
    (al_head(r_unlk) == int64_t{0}) &&
    al_equal(al_head(al_tail(r_unlk)), "#!") &&
    al_is_null(u_entries) &&
    (al_head(r_sock) == int64_t{0}));
  return xar_st_report(
    "sol-1-shebang-eof-stdout",
    ok,
    al_if(al_truthy(ok), [&]() { return "compact CLI stdout preserves exact EOF-only #! bytes (23 21) on pipe, file, compound redirect, unlinked fd, and socketpair"; }, [&]() { return al_cat("pipe=", al_format_sexp(al_head(al_tail(r_pipe))), " file=", al_format_sexp(file_bytes), " cmp=", al_format_sexp(cmp_bytes), " unlk=", al_format_sexp(al_head(al_tail(r_unlk))), " u-ent=", al_format_sexp(u_entries), " sock-rc=", al_str(al_head(r_sock))); })
  );
}

/// Regression check for N-23 (`defmacro` in Py/JS/TS/Rust), N-24 (TS hoisted ES `import` outside
/// `export namespace` with docblock preservation & dedup), and N-25 (Rust typed `let`/`let*` of `fn`).
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xar_st_neon_n23_n24_n25(auto td) {
  const auto src_mac = al_cat(";; Top-level addition macro.\n", "(defmacro add-mac (a b) `(+ ,a ,b))\n", ";; Module with macros.\n", "(module m_mac\n", "  (import result)\n", "  (export try-it when-mac)\n", "  ;; Captures thunk error.\n", "  (defmacro try-it (thunk) `(from-try (xa-try ,thunk)))\n", "  ;; Conditional sequence macro.\n", "  (defmacro when-mac (c &rest body)\n", "    (cond\n", "      ((null body) `(if ,c nil nil))\n", "      (t `(if ,c (progn ,@body) nil)))))\n");
  const auto src_mac_rs = al_cat(";; Typed top-level macro.\n", "(defmacro id-num ((x i64)) -> i64 x)\n", "(module m_typed\n", "  ;; Typed module macro.\n", "  (defmacro inc-num ((x i64)) -> i64 (+ x 1)))\n");
  const auto src_ts = al_cat(";; First module doc.\n", "(module mod_a\n", "  (import result)\n", "  (import str :as s)\n", "  (import path :only (join))\n", "  ;; Child doc after imports.\n", "  (def fa ((x str)) -> str (join (s/trim x) \"a\")))\n", ";; Second module doc.\n", "(module mod_b\n", "  (import str :as s)\n", "  (module inner_b\n", "    (import json :as j)\n", "    (def fb ((x str)) -> str (j/encode (s/trim x)))))\n");
  const auto src_rs_let = al_cat("(def fa ((g (fn (i64) i64))) -> (fn (i64) i64)\n", "  (let (((h (fn (i64) i64)) g)) h))\n", "(def fb ((g (fn (i64) i64))) -> (fn (i64) i64)\n", "  (let* (((h (fn (i64) i64)) g) ((k (fn (i64) i64)) h)) k))\n", "(def fc () -> i64\n", "  (let (((h (fn (i64) i64)) (lambda (x) (+ x 1)))) (funcall h 41)))\n", "(def fc-ret () -> (fn (i64) i64)\n", "  (let* (((h (fn (i64) i64)) (lambda (x) (+ x 1)))) h))\n", "(def fc-cap ((a i64)) -> i64\n", "  (par-let (((h (fn (i64) i64)) (lambda (x) (+ x a)))) (funcall h 41)))\n", "(type F1 (fn (i64) i64))\n", "(def fc-ho ((cb F1)) -> i64\n", "  (let (((h (fn ((fn (i64) i64) i64) i64)) (lambda (g x) (funcall g x))))\n", "    (funcall h cb 41)))\n", "(def fd1 ((xs (vec (fn (i64) i64)))) -> (vec (fn (i64) i64))\n", "  (let (((ys (vec (fn (i64) i64))) xs)) ys))\n", "(def fd2 ((xs (list (fn (i64) i64)))) -> (list (fn (i64) i64))\n", "  (let* (((ys (list (fn (i64) i64))) xs)) ys))\n", "(def fd3 ((p (pair (fn (i64) i64) i64))) -> (pair (fn (i64) i64) i64)\n", "  (let* (((q (pair (fn (i64) i64) i64)) p)) q))\n");
  const auto p_mac = xar_parse_lisp(src_mac);
  const auto p_mrs = xar_parse_lisp(src_mac_rs);
  const auto p_ts = xar_parse_lisp(src_ts);
  const auto p_let = xar_parse_lisp(src_rs_let);
  if (al_is_null(al_head(p_mac)) ||
    al_is_null(al_head(p_mrs)) ||
    al_is_null(al_head(p_ts)) ||
    al_is_null(al_head(p_let))) {
    return xar_st_report("neon-n23-n24-n25", nullptr, "parse failure in regression test sources");
  } else {
    return xar_st_m_render_src(
      src_mac,
      al_tail(p_mac),
      m_py("py")(m_js("js"), m_ts("ts"), m_rs("rust")),
      [&]() -> AlVal {
        const auto mrs_out = xar_st_m_rs(src_mac_rs, al_tail(p_mrs), "rust", nullptr);
        const auto ts_out = xar_st_m_rs(src_ts, al_tail(p_ts), "ts", nullptr);
        const auto let_rs = xar_st_m_rs(src_rs_let, al_tail(p_let), "rust", nullptr);
        return xar_with_py_js_check(
          td,
          "n23m",
          m_py,
          m_js,
          py_ok,
          py_err,
          js_ok,
          js_err,
          xar_st_m_with_val(
            td,
            (mts_ok(mts_err, "n23_mac.ts", m_ts, "ts"))(ts_ok(ts_err, "n24_hoist.ts", ts_out, "ts"), mrs_ok(mrs_err, "n23_typed_mac.rs", mrs_out, "rust"), lrs_ok(lrs_err, "n25_let_fn.rs", let_rs, "rust")),
            [&]() -> AlVal {
              const auto n23_chk = al_and(
                (!(al_truthy(xar_str_contains_p(m_py, "defmacro(")))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_truthy(xar_str_contains_p(m_js, "defmacro(")))),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xar_str_contains_p(m_ts, "defmacro(")))),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xar_str_contains_p(m_rs, "defmacro(")))),
                            [&]() -> AlVal {
                              return al_and(
                                xar_has_all(
                                  m_py,
                                  "# Top-level addition macro.\n# macro\ndef add_mac(a, b):",
                                  "# macro\ndef m_mac__try_it(thunk):",
                                  "# macro\ndef m_mac__when_mac(c, *body):"
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xar_has_all(
                                      m_js,
                                      "/** Top-level addition macro. */\n// macro\nfunction addMac(a, b)",
                                      "// macro\nfunction m_mac__whenMac(c, ...body)"
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xar_has_all(
                                          m_ts,
                                          "import * as result from \"./result\";",
                                          "// macro\nexport function addMac(a: unknown, b: unknown): unknown",
                                          "  // macro\n  export function whenMac(c: unknown, ...body: readonly unknown[]): unknown"
                                        ),
                                        [&]() -> AlVal {
                                          return xar_has_all(
                                            m_rs,
                                            "/// Top-level addition macro.\n// macro\npub fn add_mac(a: Val, b: Val) -> Val",
                                            "    /// Captures thunk error.\n    // macro\n    pub fn try_it(thunk: Val) -> Val",
                                            "    // macro\n    pub fn when_mac(c: Val, body: Val) -> Val"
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
                }
              );
              const auto imp_s_pos = al_string_find(ts_out, "import * as s from \"./str\";", int64_t{0});
              const auto imp_s_dup = ((imp_s_pos < int64_t{0}) ? int64_t{-1} : al_string_find(ts_out, "import * as s from \"./str\";", al_fx_add(imp_s_pos, int64_t{1})));
              const auto ns_a_pos = al_string_find(ts_out, "/** First module doc. */\nexport namespace mod_a", int64_t{0});
              const auto imp_j_pos = al_string_find(ts_out, "import * as j from \"./json\";", int64_t{0});
              const auto ns_b_pos = al_string_find(ts_out, "/** Second module doc. */\nexport namespace mod_b", int64_t{0});
              const auto n24_chk = al_and(
                (imp_s_pos >= int64_t{0}),
                [&]() -> AlVal {
                  return al_and(
                    (imp_s_dup < int64_t{0}),
                    [&]() -> AlVal {
                      return al_and(
                        (ns_a_pos >= int64_t{0}),
                        [&]() -> AlVal {
                          return al_and(
                            (imp_s_pos < ns_a_pos),
                            [&]() -> AlVal {
                              return al_and(
                                (imp_j_pos >= int64_t{0}),
                                [&]() -> AlVal {
                                  return al_and(
                                    (ns_b_pos >= int64_t{0}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (imp_j_pos < ns_b_pos),
                                        [&]() -> AlVal {
                                          return xar_st_m_chk(
                                            ts_out,
                                            _has(
                                              "import * as result from \"./result\";",
                                              "import { join } from \"./path\";",
                                              "  /** Child doc after imports. */\n  export function fa("
                                            ),
                                            _no("  import ")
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
                }
              );
              const auto n25_chk = xar_st_m_chk(
                let_rs,
                _has(
                  "let h = g;",
                  "let k = h;",
                  "let h = (|x: i64| -> i64 {",
                  "let ys: Vec<Box<dyn Fn(i64) -> i64>> = xs;",
                  "let q: (Box<dyn Fn(i64) -> i64>, i64) = p;"
                ),
                _no("let h: impl Fn", "let k: impl Fn")
              );
              const auto ok = al_and(
                py_ok,
                [&]() -> AlVal {
                  return al_and(
                    js_ok,
                    [&]() -> AlVal {
                      return al_and(
                        mts_ok,
                        [&]() -> AlVal {
                          return al_and(
                            ts_ok,
                            [&]() -> AlVal {
                              return al_and(
                                mrs_ok,
                                [&]() -> AlVal {
                                  return al_and(
                                    lrs_ok,
                                    [&]() -> AlVal {
                                      return al_and(
                                        n23_chk,
                                        [&]() -> AlVal {
                                          return al_and(n24_chk, [&]() -> AlVal { return n25_chk; });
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
              return xar_st_report(
                "neon-n23-n24-n25",
                ok,
                [&]() -> AlVal {
                  if (al_truthy(ok)) {
                    return "N-23 defmacro (Py/JS/TS/Rust), N-24 TS hoisted imports + dedup + docs, N-25 Rust let/let* fn bindings";
                  } else {
                    return al_cat(xar_st_m_okstrs(
                      "py"(py_ok, py_err),
                      "js"(js_ok, js_err),
                      "mts"(mts_ok, mts_err),
                      "ts"(ts_ok, ts_err),
                      "mrs"(mrs_ok, mrs_err),
                      "lrs"(lrs_ok, lrs_err)
                    ), xar_st_m_flags("n23"(n23_chk), "n24"(n24_chk), "n25"(n25_chk)), " errs=", py_err, "|", js_err, "|", mts_err, "|", ts_err, "|", mrs_err, "|", lrs_err);
                  }
                }()
              );
            }()
          )
        );
      }()
    );
  }
}

/// Check Wave-T7 tuple, binding, narrowing, callable and future types across the seven original targets.
/// Exercise effect polymorphism and validate output with the host tools when available.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_t7_types_all_langs(auto td) {
  const auto src = al_cat("(data (Option a) None (Some (val a)))\n", "(type MaybeInt (? i64))\n", "(type MaybeFn (? (fn (i64) i64)))\n", "(type Triple (tuple i64 str bool))\n", "(type Single (tuple i64))\n", "(type IntFut (future i64))\n", "(type AnyFut future)\n", "(type PureThunk (fn () i64 ()))\n", "(type IoCb (fn (i64) str !io))\n", "(type RetOne (values i64))\n", "(type RetTwo (values i64 str))\n", "(type (EffAlias a !e) (fn (a) a !e))\n", "(type LongFnEmptyEff (fn (VeryLongTypeNameOne VeryLongTypeNameTwo VeryLongTypeNameThree) VeryLongReturnTypeName ()))\n", "(def !reset ((b i64)) -> i64 (+ b 1))\n", "(def keep-bang-call ((!buf i64)) -> i64\n", "  (!reset !buf)\n", "  !buf)\n", "(def single-val ((n i64)) -> (values i64)\n", "  (values n))\n", "(def empty-vals () -> (values)\n", "  (values))\n", "(def use-single-bind ((n i64)) -> i64\n", "  (+ 1 (bind ((a i64)) (single-val n) a)))\n", "(def maybe-inc ((x (? i64)) (xs (list (? i64)))) -> (? i64)\n", "  (if (null x) nil (+ x 1)))\n", "(def pair-vals ((n i64)) -> (values i64 str)\n", "  (values (+ n 1) \"ok\"))\n", "(def use-typed-bind ((n i64)) -> i64\n", "  (bind ((a i64) (b str)) (pair-vals n)\n", "    (mv-let ((c i64) d) (values a (len b))\n", "      (+ c d))))\n", "(def use-typed-lambda ((n i64)) -> i64\n", "  (let ((add (lambda ((x i64) y) -> i64 (+ x y)))\n", "        (inc (lambda ((z i64)) (+ z 1))))\n", "    (funcall add (funcall inc n) 10)))\n", "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e\n", "  (match o\n", "    (None None)\n", "    ((Some v) (Some (funcall f v)))))\n", "(def (with-io-eff a !e) ((f (fn (a) a (!io !e))) (x a)) -> a (!io !e)\n", "  (funcall f x))\n", "(def run-pure-cb ((f (fn () i64 ()))) -> i64 (!pure)\n", "  (funcall f))\n", "(def mk-triple () -> (tuple i64 str bool)\n", "  #(1 \"hi\" t))\n", "(def mk-single ((n i64)) -> (tuple i64)\n", "  #(n))\n", "(def fut-pass ((ft (future i64)) (raw future)) -> (future i64)\n", "  (if (null raw) ft ft))\n", "(def t7-demo () -> i64\n", "  (let* ((a (use-typed-bind 10))\n", "         (b (use-typed-lambda 5))\n", "         (c (maybe-inc 3 nil))\n", "         (d (run-pure-cb (lambda () -> i64 7)))\n", "         (e (use-single-bind 2))\n", "         (f (keep-bang-call 4)))\n", "    (+ (+ (+ a b) (+ c d)) (+ e f))))\n");
  const auto pres = xar_parse_lisp(src);
  if (al_is_null(al_head(pres))) {
    return xar_st_report("t7-types-all-langs", nullptr, al_tail(pres));
  } else {
    const auto forms = al_tail(pres);
    return xar_st_m_render_src(
      src,
      forms,
      py("py")(js("js"), ts("ts"), rs("rust"), go_out(al_sym(":go")), erl_out("erl"), cmp_src(al_sym(":cmp-src")), cmp_ast(al_sym(":cmp"))),
      xar_with_py_js_check(
        td,
        "t7ty",
        py,
        js,
        py_syn_ok,
        py_syn_err,
        js_syn_ok,
        js_syn_err,
        xar_st_m_with_val(
          td,
          (ts_ok(ts_err, "t7_typing.ts", ts, "ts"))(go_ok(go_err, "t7_typing.go", go_out, "go"), erl_ok(erl_err, "alien_mod.erl", erl_out, "erl")),
          [&]() -> AlVal {
            const auto pyb = xar_which_cached("python3", td);
            const auto nodeb = xar_which_cached("node", td);
            const auto py_want = "47";
            const auto js_want = "47";
            const auto [py_run0, py_det] = xar_exec_expect(
              "python3",
              pyb,
              al_list(pyb, "-"),
              al_cat(py, "\nprint(t7_demo())\n"),
              py_want,
              "t7-types python",
              al_cat(td, "/x")
            );
            const auto [js_run, js_det] = xar_exec_expect(
              "node",
              nodeb,
              al_list(nodeb, "-"),
              al_cat(js, "\nconsole.log(String(t7Demo()));\n"),
              js_want,
              "t7-types node",
              al_cat(td, "/x")
            );
            const auto py_any_src = "(def any-tup ((x tuple) (y (? any))) -> (? any) (if (null y) nil x))\n";
            const auto py_any_p = xar_parse_lisp(py_any_src);
            const auto py_any_ok = [&]() -> AlVal {
              if (al_is_null(al_head(py_any_p)) || al_equal(pyb, "")) {
                return true;
              } else {
                const auto pya = xar_st_m_rs(py_any_src, al_tail(py_any_p), "py", nullptr);
                const auto rr = al_sys_exec(al_list(pyb, "-"), al_cat(pya, "\nprint(any_tup((1,), 2))\n"));
                return ((al_head(rr) == int64_t{0}) && al_equal(xar_trim(al_head(al_tail(rr))), "(1,)"));
              }
            }();
            const auto py_run = al_and(py_any_ok, [&]() -> AlVal { return py_run0; });
            const auto py_chk = xar_st_m_chk(
              py,
              _has(
                "| 2 effectful]",
                "_bangreset(_bangbuf)",
                "type MaybeInt = int | None",
                "type Triple = tuple[int, str, bool]",
                "type Single = tuple[int]",
                "type IntFut = Future[int]",
                "type AnyFut = Future[Any]",
                "type PureThunk = Callable[[], int]",
                "type IoCb = Callable[[int], str]",
                "type RetOne = int",
                "type RetTwo = tuple[int, str]",
                "def maybe_inc(x: int | None, xs: list[int | None]) -> int | None:",
                "a, b = pair_vals(n)",
                "c, d = (a, al_len(b))",
                "add = (lambda x, y: (x + y))",
                "inc = (lambda z: (z + 1))",
                "# !caps: !e\ndef option_map[A, B](o: Option[A], f: Callable[[A], B]) -> Option[B]:",
                "# !caps: (!io !e)\ndef with_io_eff[A](f: Callable[[A], A], x: A) -> A:",
                "def fut_pass(ft: Future[int], raw: Future[Any]) -> Future[int]:"
              ),
              _no("def option_map[A, B,", "# !caps: (!reset !buf)")
            );
            const auto js_chk = xar_st_m_chk(
              js,
              _has(
                "@typedef {(bigint | null)} MaybeInt",
                "@typedef {[bigint, string, boolean]} Triple",
                "@typedef {Promise<bigint>} IntFut",
                "@typedef {Promise<any>} AnyFut",
                "const [a, b] = pairVals(n);",
                "const [c, d] = [a, al_len(b)];",
                "const a = singleVal(n);",
                "const add = ((x, y) => {",
                "@template A, B",
                "@caps !e",
                "function optionMap(o, f)"
              ),
              _no("@template A, B,", "@caps (!reset !buf)")
            );
            const auto ts_chk = xar_st_m_chk(
              ts,
              _has(
                "export type MaybeInt = bigint | null;",
                "export type MaybeFn = ((a0: bigint) => bigint) | null;",
                "export type Triple = [bigint, string, boolean];",
                "export type Single = [bigint];",
                "export type IntFut = Promise<bigint>;",
                "export type AnyFut = Promise<any>;",
                "export type PureThunk = (() => bigint);",
                "export type IoCb = ((a0: bigint) => string);",
                "export type RetOne = bigint;",
                "export type RetTwo = [bigint, string];",
                "export function singleVal(n: bigint): bigint {\n  return n;",
                "const a: bigint = singleVal(n);",
                "export function maybeInc(x: bigint | null, xs: readonly (bigint | null)[]): bigint | null",
                "const [a, b]: [bigint, string] = pairVals(n);",
                "const [c, d]: [bigint, unknown] = [a, al_len(b)];",
                "const add = ((x: bigint, y: any): bigint => {",
                "const inc = ((z: bigint) => {",
                "/** @caps !e */\nexport function optionMap<A, B>(o: Option<A>, f: ((a0: A) => B)): Option<B>",
                "/** @caps (!io !e) */\nexport function withIoEff<A>(f: ((a0: A) => A), x: A): A"
              ),
              _no("optionMap<A, B,")
            );
            const auto rs_chk = xar_st_m_chk(
              rs,
              _has(
                "pub type MaybeInt = Option<i64>;",
                "pub type Triple = (i64, String, bool);",
                "pub type Single = (i64,);",
                "pub type IntFut = Future<i64>;",
                "pub type AnyFut = Future<Value>;",
                "pub type PureThunk = Box<dyn Fn() -> i64>;",
                "pub type IoCb = Box<dyn Fn(i64) -> String>;",
                "pub type RetOne = i64;",
                "pub type RetTwo = (i64, String);",
                "let (a, b): (i64, String) = pair_vals(n);",
                "let (c, d): (i64, _) = (a, b.len());",
                "let add = (|x: i64, y| -> i64 {",
                "let inc = (|z: i64| {",
                "// !caps: !e\npub fn option_map<A, B>(o: Option<A>, f: impl Fn(A) -> B) -> Option<B>",
                "// !caps: (!io !e)\npub fn with_io_eff<A>(f: impl Fn(A) -> A, x: A) -> A"
              ),
              _no("option_map<A, B,")
            );
            const auto go_chk = xar_st_m_chk(
              go_out,
              _has(
                "type MaybeInt = *int64",
                "type Triple = []any",
                "type Single = []any",
                "type IntFut = any",
                "type AnyFut = any",
                "type PureThunk = func() int64",
                "type IoCb = func(int64) string",
                "type RetOne = int64",
                "func emptyVals() any {",
                "func maybeInc(x *int64, xs []*int64) *int64",
                "func pairVals(n int64) (int64, string)",
                "a, b := pairVals(n)",
                "c, d := a, alLen(b)",
                "add := func(x int64, y any) int64 {",
                "// !caps: !e\nfunc optionMap[A any, B any](o Option[A], f func(A) B) Option[B]",
                "// !caps: (!io !e)\nfunc withIoEff[A any](f func(A) A, x A) A"
              ),
              _no("optionMap[A any, B any,")
            );
            const auto erl_chk = xar_st_m_chk(
              erl_out,
              _has(
                "-type effalias(A) :: fun((A) -> A).",
                "-type maybeint() :: integer() | nil.",
                "-type triple() :: {integer(), string(), boolean()}.",
                "-type single() :: {integer()}.",
                "-type intfut() :: any().",
                "-type anyfut() :: any().",
                "-type purethunk() :: fun(() -> integer()).",
                "-type iocb() :: fun((integer()) -> string()).",
                "-type retone() :: integer().",
                "-type rettwo() :: {integer(), string()}.",
                "% -spec maybe_inc(integer() | nil, list(integer() | nil)) -> integer() | nil.",
                "% -spec pair_vals(integer()) -> {integer(), string()}.",
                "{values, A, B} = pair_vals(N)",
                "Add = fun(X, Y) -> (X + Y) end",
                "% !caps: !e\n% -spec option_map(option(A), fun((A) -> B)) -> option(B).",
                "% !caps: (!io !e)\n% -spec with_io_eff(fun((A) -> A), A) -> A."
              ),
              _no("effalias(A,")
            );
            const auto cmp_ok = al_and(
              (!al_is_null(al_head(xar_parse_lisp(cmp_src)))),
              [&]() -> AlVal {
                return al_and(
                  (!al_is_null(al_head(xar_parse_lisp(cmp_ast)))),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_truthy(xar_str_contains_p(cmp_ast, "verylongreturntypename\n      nil")))),
                      [&]() -> AlVal {
                        return al_and(
                          xar_has_all(
                            cmp_src,
                            "(? i64)",
                            "(tuple i64 str bool)",
                            "(future i64)",
                            "(fn () i64 ())",
                            "(fn (a) b !e)",
                            "(def (option-map a b !e)",
                            "(lambda ((x i64) y) -> i64",
                            "(bind ((a i64) (b str))"
                          ),
                          [&]() -> AlVal {
                            return xar_has_all(
                              cmp_ast,
                              "(? i64)",
                              "(tuple i64 str bool)",
                              "(future i64)",
                              "(fn () i64 ())",
                              "(fn (a) b !e)",
                              "(def (option-map a b !e)",
                              "(lambda ((x i64) y) -> i64",
                              "(bind ((a i64) (b str))"
                            );
                          }
                        );
                      }
                    );
                  }
                );
              }
            );
            const auto ok = al_and(
              py_syn_ok,
              [&]() -> AlVal {
                return al_and(
                  js_syn_ok,
                  [&]() -> AlVal {
                    return al_and(
                      ts_ok,
                      [&]() -> AlVal {
                        return al_and(
                          go_ok,
                          [&]() -> AlVal {
                            return al_and(
                              erl_ok,
                              [&]() -> AlVal {
                                return al_and(
                                  py_run,
                                  [&]() -> AlVal {
                                    return al_and(
                                      js_run,
                                      [&]() -> AlVal {
                                        return al_and(
                                          py_chk,
                                          [&]() -> AlVal {
                                            return al_and(
                                              js_chk,
                                              [&]() -> AlVal {
                                                return al_and(
                                                  ts_chk,
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      rs_chk,
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          go_chk,
                                                          [&]() -> AlVal {
                                                            return al_and(erl_chk, [&]() -> AlVal { return cmp_ok; });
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
            return xar_st_report(
              "t7-types-all-langs",
              ok,
              [&]() -> AlVal {
                if (al_truthy(ok)) {
                  return al_cat("all 7 targets + py/js run=47 + TS/gofmt/erlc + compact ok", xar_live_skip_note(py_det, js_det));
                } else {
                  return al_cat(xar_st_m_okstrs(
                    "py-syn"(py_syn_ok, py_syn_err),
                    "js-syn"(js_syn_ok, js_syn_err),
                    "ts"(ts_ok, ts_err),
                    "go"(go_ok, go_err),
                    "erl"(erl_ok, erl_err)
                  ), " py-run=", al_if(al_truthy(py_run), [&]() { return "t"; }, [&]() { return al_cat("nil(", py_det, ")"); }), " js-run=", al_if(al_truthy(js_run), [&]() { return "t"; }, [&]() { return al_cat("nil(", js_det, ")"); }), xar_st_m_flags(
                    "py"(py_chk),
                    "js"(js_chk),
                    "ts-c"(ts_chk),
                    "rs"(rs_chk),
                    "go-c"(go_chk),
                    "erl-c"(erl_chk),
                    "cmp"(cmp_ok)
                  ));
                }
              }()
            );
          }()
        )
      )
    );
  }
}

/// Compute the longest single line length in a rendered output string for readability checks.
[[nodiscard]] int64_t xar_st_max_line_len_loop(std::string s, int64_t i, int64_t n, int64_t mx) {
  if (i >= n) {
    return mx;
  } else {
    const auto nl = al_string_find(s, "\n", i);
    const auto end = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return nl; });
    const auto ln = al_fx_sub(end, i);
    const auto mx2 = al_if((ln > mx), [&]() { return ln; }, [&]() { return mx; });
    return xar_st_max_line_len_loop(s, al_fx_add(end, int64_t{1}), n, mx2);
  }
}

/// Verify multi-line formatting across Go, JS, TS, Python, Rust, and Erlang avoids giant single-line match/guard/list/and chains.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_readable_multiline(auto td) {
  const auto src = al_cat("(data (Option a) (None) (Some (val a)))\n", "(data Req (JitReq (reply-pid pid) (reply-port i64) (code list) (fn-name str) (payload map)) (Bye))\n", "(def unwrap-pos ((opt (Option i64)) (fallback i64 (>= fallback 0))) -> (i64 (>= result 0))\n", "  (match opt\n", "    (None fallback)\n", "    ((Some v) :when (> v 0) v)\n", "    ((Some _) fallback)))\n", "(def handle-req ((r Req)) -> i64\n", "  (match r\n", "    ((JitReq reply-pid reply-port code fn-name payload) :when (and (>= reply-port 1024) (<= reply-port 65535))\n", "     reply-port)\n", "    (Bye 0)))\n", "(def big-struct (a b c d e f g h)\n", "  (list 'summary (list 'alpha a 'beta b 'gamma c 'delta d) (list 'epsilon e 'zeta f 'eta g 'theta h)))\n", "(def long-and (a b c d e f)\n", "  (and (numberp a) (> a 0) (numberp b) (> b 0) (numberp c) (> c 0) (numberp d) (> d 0) (numberp e) (numberp f)))\n", "(def bad-subpat ((opt (Option any))) -> i64\n", "  (match opt ((Some (cons 1)) 5) (_ 0)))\n", "(def long-py-guard ((opt (Option i64)) (a i64) (b i64) (c i64) (d i64)) -> i64\n", "  (match opt ((Some v) :when (and (> v 0) (> a 0) (> b 0) (> c 0) (> d 0) (< v 100) (< a 100) (< b 100) (< c 100)) v) (_ -1)))\n");
  const auto pres = xar_parse_lisp(src);
  if (al_is_null(al_head(pres))) {
    return xar_st_report("readable-multiline", nullptr, al_tail(pres));
  } else {
    const auto forms = al_tail(pres);
    return xar_st_m_render_src(
      src,
      forms,
      py("py")(js("js"), ts("ts"), rs("rust"), go("go"), er("erl")),
      xar_with_py_js_check(
        td,
        "ml",
        py,
        js,
        py_ok,
        py_err,
        js_ok,
        js_err,
        [&]() -> AlVal {
          const auto [go_ok, go_err] = xar_st_go_check_one(td, "ml", go);
          return xar_st_m_with_val(
            td,
            (er_ok(er_err, "alien_mod.erl", er, "erl"))(),
            [&]() -> AlVal {
              const auto mx_py = xar_st_max_line_len_loop(py, int64_t{0}, al_len(py), int64_t{0});
              const auto mx_js = xar_st_max_line_len_loop(js, int64_t{0}, al_len(js), int64_t{0});
              const auto mx_ts = xar_st_max_line_len_loop(ts, int64_t{0}, al_len(ts), int64_t{0});
              const auto mx_rs = xar_st_max_line_len_loop(rs, int64_t{0}, al_len(rs), int64_t{0});
              const auto mx_go = xar_st_max_line_len_loop(go, int64_t{0}, al_len(go), int64_t{0});
              const auto mx_er = xar_st_max_line_len_loop(er, int64_t{0}, al_len(er), int64_t{0});
              const auto go_clean = xar_st_m_chk(
                go,
                _has(
                  "if __xar_v, ok := __xar_m.(Some[int64]); ok",
                  "if __xar_v, ok := __xar_m.(JitReq); ok",
                  "if _, ok := __xar_m.(Some[any]); ok {\n\t\tif false {"
                ),
                _no("func() bool { _, ok :=", "&& func(")
              );
              const auto js_clean = xar_st_m_chk(js, _has("const replyPid = __xar_m.replyPid;"), _no("&& ((replyPid"));
              const auto py_clean = al_and(
                xar_str_contains_p(py, "\n            (a > 0) and\n"),
                [&]() -> AlVal {
                  return al_equal(xar_wrap_py_cond("(a) and\n(b)"), "(\n    (a) and\n    (b)\n)");
                }
              );
              const auto lens_ok = ((mx_py <= int64_t{125}) &&
                (mx_rs <= int64_t{125}) &&
                (mx_go <= int64_t{105}) &&
                (mx_er <= int64_t{175}));
              const auto ok = al_and(
                py_ok,
                [&]() -> AlVal {
                  return al_and(
                    js_ok,
                    [&]() -> AlVal {
                      return al_and(
                        go_ok,
                        [&]() -> AlVal {
                          return al_and(
                            er_ok,
                            [&]() -> AlVal {
                              return al_and(
                                go_clean,
                                [&]() -> AlVal {
                                  return al_and(
                                    js_clean,
                                    [&]() -> AlVal {
                                      return al_and(py_clean, [&]() -> AlVal { return lens_ok; });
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
              return xar_st_report(
                "readable-multiline",
                ok,
                al_cat("py=", al_str(mx_py), " js=", al_str(mx_js), " ts=", al_str(mx_ts), " rs=", al_str(mx_rs), " go=", al_str(mx_go), " erl=", al_str(mx_er), " syn=", xar_okstr(py_ok, py_err), "/", xar_okstr(js_ok, js_err), "/", xar_okstr(go_ok, go_err), "/", xar_okstr(er_ok, er_err), " clean=", xar_st_m_tf(go_clean), "/", xar_st_m_tf(js_clean), "/", xar_st_m_tf(py_clean))
              );
            }()
          );
        }()
      )
    );
  }
}

/// Verify improper `case` key lists raise a clean error (never uncaught `Expected pair`) across all 6
/// non-compact targets.
// effects: !try
[[nodiscard]] AlVal xar_st_r17_improper_case_ok(auto forms, auto langs) {
  if (al_is_null(langs)) {
    return true;
  } else {
    const auto lg = al_head(langs);
    const auto tr = al_try([=]() -> AlVal {
      return xar_render_program(forms, lg, nullptr);
    });
    if (al_is_vec(tr) &&
      al_eq(al_at_c<0>(tr), al_sym("err")) &&
      al_truthy(xar_str_contains_p(al_str(al_at_c<1>(tr)), "proper list"))) {
      return xar_st_r17_improper_case_ok(forms, al_tail(langs));
    } else {
      return nullptr;
    }
  }
}

/// Validate an Erlang rendered string by writing it to `alien_mod.erl`, running `erlc`, and cleaning up.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_check_erl_str(auto td, auto src_erl) {
  return xar_st_m_with_val(td, (ok(err, "alien_mod.erl", src_erl, "erl"))(), al_values(ok, err));
}

/// Check R1..R9 renderer regressions across Py/JS/TS/Rust/Go/Erlang with live tool validation.
// effects: (!io !fs !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_st_neon_r1_r9(auto td) {
  const auto s_r1 = "(def main () (let ((x 1)) x) (let ((x 2)) x))\n";
  const auto s_r2 = "(defmacro m-qq (x) ``(+ ,,x 1))\n(defmacro m-bad-th () `(->>))\n(def main () 42)\n";
  const auto s_r2_rs = "(newtype Score i64)\n(def main () 42)\n";
  const auto s_r3 = al_cat("(module adt.core\n", "  (export Option None Some unwrap-or)\n", "  (data (Option a) (None) (Some (val a)))\n", "  (def unwrap-or ((o (Option i64)) (d i64)) -> i64 (match o (None d) ((Some v) v))))\n", "(import adt.core :as adt)\n", "(def main () (adt/unwrap-or (adt/Some 7) 0))\n");
  const auto s_r456 = al_cat("(struct ri22b (p i64) (q i64))\n", "(struct Pair2 (a-1 i64) (a1 i64))\n", "(def f (x y) (match (list x y) ((list a b) :when (eq a (not b)) 1) (_ 0)))\n", "(def main () (let ((p (make-pair2 10 20))) (list (f t nil) (ri22b-p (make-ri22b 42 7)) (pair2-a-1 p) (pair2-a1 p))))\n");
  const auto s_r7 = "(def f (x) (match x (_ 2) (\"a\" 1)))\n(def main () (f \"a\"))\n";
  const auto s_r8 = "(def main () (let ((v (f64-vec-from-list (list 1.5 2.5)))) (list (f64-vec-len v) (f64-vec-ref v 1))))\n";
  const auto s_r9 = al_cat("(def sum-all (a &rest xs) (cons a xs))\n", "(defmacro m-var (&rest xs) `(list ,@xs))\n", "(def main () (list (sum-all 1 2 3) (m-var 4 5 6)))\n");
  const auto p1 = xar_parse_lisp(s_r1);
  const auto p2 = xar_parse_lisp(s_r2);
  const auto p2r = xar_parse_lisp(s_r2_rs);
  const auto p3 = xar_parse_lisp(s_r3);
  const auto p456 = xar_parse_lisp(s_r456);
  const auto p7 = xar_parse_lisp(s_r7);
  const auto p8 = xar_parse_lisp(s_r8);
  const auto p9 = xar_parse_lisp(s_r9);
  if (al_is_null(al_head(p1)) ||
    al_is_null(al_head(p2)) ||
    al_is_null(al_head(p2r)) ||
    al_is_null(al_head(p3)) ||
    al_is_null(al_head(p456)) ||
    al_is_null(al_head(p7)) ||
    al_is_null(al_head(p8)) ||
    al_is_null(al_head(p9))) {
    return std::make_tuple(nullptr, "parse error in r1-r9 fixtures");
  } else {
    return xar_st_m_render(
      al_tail(p1),
      r1_js("js")(r1_ts("ts"), r1_go("go")),
      [&]() -> AlVal {
        const auto r2_erl = xar_st_m_r(al_tail(p2), "erl", nullptr);
        const auto r2_rs = xar_st_m_r(al_tail(p2r), "rust", nullptr);
        const auto r2_go = xar_st_m_r(al_tail(p2), "go", nullptr);
        const auto r3_ts = xar_st_m_rs(s_r3, al_tail(p3), "ts", nullptr);
        const auto r456_erl = xar_st_m_rs(s_r456, al_tail(p456), "erl", nullptr);
        const auto r7_py = xar_st_m_r(al_tail(p7), "py", nullptr);
        return xar_st_m_render(
          al_tail(p8),
          r8_py("py")(r8_js("js"), r8_go("go"), r8_erl("erl")),
          xar_st_m_render(
            al_tail(p9),
            r9_py("py")(r9_go("go"), r9_erl("erl")),
            [&]() -> AlVal {
              const auto f_r1js = xar_path_join(td, "r1.js");
              const auto f_r1ts = xar_path_join(td, "r1.ts");
              const auto f_r1go = xar_path_join(td, "r1.go");
              const auto f_r3ts = xar_path_join(td, "r3.ts");
              (void)(al_write_file(f_r1js, r1_js));
              (void)(al_write_file(f_r1ts, r1_ts));
              (void)(al_write_file(f_r1go, r1_go));
              (void)(al_write_file(f_r3ts, r3_ts));
              const auto [ok1j, e1j] = xar_validate_js(f_r1js);
              const auto [ok1t, e1t] = xar_validate_ts(f_r1ts);
              const auto [ok1g, e1g] = xar_validate_go(f_r1go);
              const auto [ok2e, e2e] = xar_st_check_erl_str(td, r2_erl);
              const auto [ok3t, e3t] = xar_validate_ts(f_r3ts);
              const auto [ok456, e456] = xar_st_check_erl_str(td, r456_erl);
              const auto [ok8e, e8e] = xar_st_check_erl_str(td, r8_erl);
              const auto [ok9e, e9e] = xar_st_check_erl_str(td, r9_erl);
              (void)(xar_safe_unlink(f_r1js));
              (void)(xar_safe_unlink(f_r1ts));
              (void)(xar_safe_unlink(f_r1go));
              (void)(xar_safe_unlink(f_r3ts));
              const auto ok7 = xar_st_run_py(td, "r7 wildcard", r7_py, "print(main())", "2");
              const auto ok8p = xar_st_run_py(td, "r8 f64-vec py", r8_py, "print(main())", "[2, 2.5]");
              const auto nodeb = xar_which_cached("node", td);
              const auto ok8j = xar_exec_expect_ok(
                "node",
                nodeb,
                al_list(nodeb, "-"),
                al_cat(r8_js, "\nconsole.log(main().map(String).join(','));\n"),
                "2,2.5",
                "r8 f64-vec js",
                al_cat(td, "/x")
              );
              const auto txt_ok = al_and(
                xar_st_m_chk(
                  r2_rs,
                  _has("#[repr(transparent)]", "pub struct Score(pub i64);"),
                  _no("newtype(", "al_toplevel")
                ),
                [&]() -> AlVal {
                  return al_and(
                    xar_str_contains_p(r2_erl, "[quasiquote, ['+', [unquote, X], 1]]"),
                    [&]() -> AlVal {
                      return al_and(
                        xar_str_contains_p(r2_go, "alList(alSym(\"unquote\"), alUnquote(x))"),
                        [&]() -> AlVal {
                          return al_and(
                            xar_st_m_chk(
                              r3_ts,
                              _has("adt.core.unwrapOr(adt.core.Some(7n), 0n)"),
                              _no("import adt = adt.core;")
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xar_st_m_chk(r456_erl, _has("make_pair2(A1, A1_1)"), _no("ri22b_p(X)")),
                                [&]() -> AlVal {
                                  return al_and(
                                    xar_str_contains_p(r8_go, "alVecFromList("),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xar_has_all(r9_py, "def sum_all(a, *xs):", "def m_var(*xs):"),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xar_has_all(r9_go, "func sumAll(a any, xs ...any) any", "func mVar(xs ...any) any"),
                                            [&]() -> AlVal {
                                              return xar_has_all(r9_erl, "sum_all(1, [2, 3])", "m_var([4, 5, 6])");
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
                }
              );
              const auto all_ok = al_and(
                ok1j,
                [&]() -> AlVal {
                  return al_and(
                    ok1t,
                    [&]() -> AlVal {
                      return al_and(
                        ok1g,
                        [&]() -> AlVal {
                          return al_and(
                            ok2e,
                            [&]() -> AlVal {
                              return al_and(
                                ok3t,
                                [&]() -> AlVal {
                                  return al_and(
                                    ok456,
                                    [&]() -> AlVal {
                                      return al_and(
                                        ok8e,
                                        [&]() -> AlVal {
                                          return al_and(
                                            ok9e,
                                            [&]() -> AlVal {
                                              return al_and(
                                                ok7,
                                                [&]() -> AlVal {
                                                  return al_and(ok8p, [&]() -> AlVal { return al_and(ok8j, [&]() -> AlVal { return txt_ok; }); });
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
                    }
                  );
                }
              );
              return al_values(all_ok, al_if(al_truthy(all_ok), [&]() { return ""; }, [&]() { return al_cat("r1-r9[1j=", xar_okstr(ok1j, e1j), " 1t=", xar_okstr(ok1t, e1t), " 1g=", xar_okstr(ok1g, e1g), " 2e=", xar_okstr(ok2e, e2e), " 3t=", xar_okstr(ok3t, e3t), " 456=", xar_okstr(ok456, e456), " 8e=", xar_okstr(ok8e, e8e), " 9e=", xar_okstr(ok9e, e9e), xar_st_m_flags("7"(ok7), "8p"(ok8p), "8j"(ok8j), "txt"(txt_ok)), "]"); }));
            }()
          )
        );
      }()
    );
  }
}

/// Compile and execute an Erlang rendered module via `erlc` + `erl -noshell`, checking output equals
/// `want` (reporting `[SKIP]` when `erlc` or `erl` is absent).
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_run_erl(auto td, auto label, auto src_erl, auto eval_expr, auto want) {
  const auto erlc = xar_which_cached("erlc", td);
  const auto erl = xar_which("erl");
  if (al_equal(erlc, "")) {
    (void)(xar_skip("erlc", label, al_cat(td, "/x")));
    return true;
  } else if (al_equal(erl, "")) {
    (void)(xar_skip("erl", label, al_cat(td, "/x")));
    return true;
  } else {
    const auto ep = xar_path_join(td, "alien_mod.erl");
    (void)(al_write_file(ep, src_erl));
    const auto cr = al_sys_exec(al_list(erlc, "-o", td, ep), "");
    (void)(xar_safe_unlink(ep));
    if (!(al_head(cr) == int64_t{0})) {
      (void)(xar_safe_unlink(xar_path_join(td, "alien_mod.beam")));
      return nullptr;
    } else {
      const auto rr = al_sys_exec(al_list(
        erl,
        "-noshell",
        "-pa",
        td,
        "-eval",
        al_cat("io:format(\"~p~n\", [", eval_expr, "]), halt(0).")
      ), "");
      (void)(xar_safe_unlink(xar_path_join(td, "alien_mod.beam")));
      return ((al_head(rr) == int64_t{0}) && al_equal(xar_trim(al_head(al_tail(rr))), want));
    }
  }
}

/// Build a repeated ASCII string of length `n` for testing >255-byte Erlang atom truncation.
[[nodiscard]] AlVal xar_st_repeat_a(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return al_bytes_concat(acc);
  } else {
    return xar_st_repeat_a(al_fx_sub(n, int64_t{1}), al_cons("a", acc));
  }
}

/// Check R10..R17 renderer regressions across Py/JS/TS/Go/Erlang/compact with live tool validation.
// effects: (!io !fs !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_st_neon_r10_r17(auto td) {
  const auto long_nm = xar_st_repeat_a(int64_t{300}, nullptr);
  const auto huge_int = "179769313486231580793728971405303415079934132710037826936173778980444968292764750946649017977587207096330286416692887910946555547851940402630657488671505820681908902000708383676273854845817711531764475730270069855571366959622842914819860834936475292719074168444365510704342711559699508093042880177904174497792";
  const auto s_r10 = al_cat("(def ", long_nm, " (x) x)\n", "(def main () (list (f64 ", huge_int, ") (f64 -", huge_int, ") (", long_nm, " 1)))\n");
  const auto s_r11 = "(data Box (Va (v i64)) (Vb (v i64)))\n(def unwrap ((b Box)) -> i64 (match b ((or (Va x) (Vb x)) (+ x 1))))\n";
  const auto s_r12_py = al_cat(";; doc", al_bytes_byte(int64_t{0}), "nul\n(def main () 42)\n");
  const auto s_r12_erl = al_cat(";; bad ", al_bytes_byte(int64_t{255}), al_bytes_byte(int64_t{254}), al_bytes_byte(int64_t{0}), "\n(def main () 42)\n");
  const auto s_r13 = "(data (GBox a) (GBox (v a)))\n(def unwrap ((g (GBox i64))) -> i64 (match g ((GBox x) x)))\n(def main () (unwrap (GBox 9)))\n";
  const auto s_r14 = "(def id-any ((x any)) -> any x)\n(def id-pid ((p pid)) -> pid p)\n(def main () (list (f64/ 1.0 0.0) (id-any 7)))\n";
  const auto s_r15 = "(def f (x) (match x ('(1 2) \"list\") ('#(3 4) \"vec\") (_ \"miss\")))\n(def main () (list (f '(1 2)) (f '#(3 4)) (f '(1 3))))\n";
  const auto s_r16 = "(def mk (t) (cons 1 t))\n(def main () (list (fxshl 1 64) (fxshr 16 66) (match (mk nil) ((list a) a) (_ -1))))\n";
  const auto s_r17_cmp = "(defun f (x) (string-append x \"!\"))\n";
  const auto s_r17_bad = "(def main () (case 1 ((1 . 2) 3)))\n";
  const auto p10 = xar_parse_lisp(s_r10);
  const auto p11 = xar_parse_lisp(s_r11);
  const auto p12p = xar_parse_lisp(s_r12_py);
  const auto p12e = xar_parse_lisp(s_r12_erl);
  const auto p13 = xar_parse_lisp(s_r13);
  const auto p14 = xar_parse_lisp(s_r14);
  const auto p15 = xar_parse_lisp(s_r15);
  const auto p16 = xar_parse_lisp(s_r16);
  const auto p17c = xar_parse_lisp(s_r17_cmp);
  const auto p17b = xar_parse_lisp(s_r17_bad);
  if (al_is_null(al_head(p10)) ||
    al_is_null(al_head(p11)) ||
    al_is_null(al_head(p12p)) ||
    al_is_null(al_head(p12e)) ||
    al_is_null(al_head(p13)) ||
    al_is_null(al_head(p14)) ||
    al_is_null(al_head(p15)) ||
    al_is_null(al_head(p16)) ||
    al_is_null(al_head(p17c)) ||
    al_is_null(al_head(p17b))) {
    return std::make_tuple(nullptr, "parse error in r10-r17 fixtures");
  } else {
    const auto r10_erl = xar_st_m_r(al_tail(p10), "erl", nullptr);
    const auto r11_go = xar_st_m_rgo(s_r11, al_tail(p11), nullptr);
    const auto r12_py = xar_st_m_rs(s_r12_py, al_tail(p12p), "py", nullptr);
    const auto r12_erl = xar_st_m_rs(s_r12_erl, al_tail(p12e), "erl", nullptr);
    return xar_st_m_render_src(
      s_r13,
      al_tail(p13),
      r13_py("py")(r13_go(al_sym(":go"))),
      [&]() -> AlVal {
        const auto r14_py = xar_st_m_r(al_tail(p14), "py", nullptr);
        const auto r15_js = xar_st_m_r(al_tail(p15), "js", nullptr);
        return xar_st_m_render(
          al_tail(p16),
          r16_go("go")(r16_erl("erl")),
          [&]() -> AlVal {
            const auto r17_out = xar_st_m_rcmp_src(s_r17_cmp, al_tail(p17c), al_put(AlMap{}, "annotate", true));
            const auto f11 = xar_path_join(td, "r11.go");
            const auto f12p = xar_path_join(td, "r12.py");
            const auto f13g = xar_path_join(td, "r13.go");
            const auto f16g = xar_path_join(td, "r16.go");
            (void)(al_write_file(f11, r11_go));
            (void)(al_write_file(f12p, r12_py));
            (void)(al_write_file(f13g, r13_go));
            (void)(al_write_file(f16g, r16_go));
            const auto [ok10, e10] = xar_st_check_erl_str(td, r10_erl);
            const auto [ok11, e11] = xar_validate_go(f11);
            const auto [ok12p, e12p] = xar_validate_py(f12p);
            const auto [ok12e, e12e] = xar_st_check_erl_str(td, r12_erl);
            const auto [ok13g, e13g] = xar_validate_go(f13g);
            const auto [ok16g, e16g] = xar_validate_go(f16g);
            const auto [ok16e, e16e] = xar_st_check_erl_str(td, r16_erl);
            (void)(xar_safe_unlink(f11));
            (void)(xar_safe_unlink(f12p));
            (void)(xar_safe_unlink(f13g));
            (void)(xar_safe_unlink(f16g));
            const auto ok10r = xar_st_run_erl(
              td,
              "r10 erl huge f64",
              r10_erl,
              "alien_mod:main()",
              "[al_inf,al_neg_inf,1]"
            );
            const auto ok13p = xar_st_run_py(td, "r13 py gbox", r13_py, "print(main())", "9");
            const auto ok14p = xar_st_run_py(td, "r14 py f64div", r14_py, "print(main())", "[inf, 7]");
            const auto nodeb = xar_which_cached("node", td);
            const auto ok15j = xar_exec_expect_ok(
              "node",
              nodeb,
              al_list(nodeb, "-"),
              al_cat(r15_js, "\nconsole.log(main().join(','));\n"),
              "list,vec,miss",
              "r15 js quote match",
              al_cat(td, "/x")
            );
            const auto ok17b = xar_st_r17_improper_case_ok(
              al_tail(p17b),
              al_list("py", "js", "ts", "rust", "go", "erl")
            );
            const auto txt_ok = al_and(
              xar_has_all(r10_erl, "al_f64(", "error:badarg ->", "_h"),
              [&]() -> AlVal {
                return al_and(
                  xar_has_all(
                    r11_go,
                    "if __xar_v, ok := __xar_m.(Va); ok",
                    "if __xar_v, ok := __xar_m.(Vb); ok",
                    "x := __xar_v.V"
                  ),
                  [&]() -> AlVal {
                    return al_and(
                      (al_bytes_find_byte(r12_py, int64_t{0}, int64_t{0}) < int64_t{0}),
                      [&]() -> AlVal {
                        return al_and(
                          (!(al_truthy(xar_str_contains_p(r13_py, "GBox = GBox[A]")))),
                          [&]() -> AlVal {
                            return al_and(
                              xar_st_m_chk(r13_go, _has("GBox[int64]{V: 9}"), _no("type GBox[A any] interface")),
                              [&]() -> AlVal {
                                return al_and(
                                  xar_has_all(r14_py, "from __future__ import annotations", "al_div(1.0, 0.0)"),
                                  [&]() -> AlVal {
                                    return al_and(
                                      xar_str_contains_p(r15_js, "al_equal("),
                                      [&]() -> AlVal {
                                        return al_and(
                                          xar_str_contains_p(r16_go, "alShl(1, 64)"),
                                          [&]() -> AlVal {
                                            return al_and(
                                              xar_has_all(r16_erl, "(64 band 63)", "al_cons(1, T)"),
                                              [&]() -> AlVal {
                                                return xar_has_all(r17_out, "; Alien: (defun f (x)", "(def f (x) (cat x \"!\"))");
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
                  }
                );
              }
            );
            const auto all_ok = al_and(
              ok10,
              [&]() -> AlVal {
                return al_and(
                  ok10r,
                  [&]() -> AlVal {
                    return al_and(
                      ok11,
                      [&]() -> AlVal {
                        return al_and(
                          ok12p,
                          [&]() -> AlVal {
                            return al_and(
                              ok12e,
                              [&]() -> AlVal {
                                return al_and(
                                  ok13g,
                                  [&]() -> AlVal {
                                    return al_and(
                                      ok16g,
                                      [&]() -> AlVal {
                                        return al_and(
                                          ok16e,
                                          [&]() -> AlVal {
                                            return al_and(
                                              ok13p,
                                              [&]() -> AlVal {
                                                return al_and(
                                                  ok14p,
                                                  [&]() -> AlVal {
                                                    return al_and(ok15j, [&]() -> AlVal { return al_and(ok17b, [&]() -> AlVal { return txt_ok; }); });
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
                      }
                    );
                  }
                );
              }
            );
            return al_values(all_ok, al_if(al_truthy(all_ok), [&]() { return ""; }, [&]() { return al_cat("r10-r17[10=", xar_okstr(ok10, e10), " 10r=", xar_st_m_tf(ok10r), " 11=", xar_okstr(ok11, e11), " 12p=", xar_okstr(ok12p, e12p), " 12e=", xar_okstr(ok12e, e12e), " 13g=", xar_okstr(ok13g, e13g), " 16g=", xar_okstr(ok16g, e16g), " 16e=", xar_okstr(ok16e, e16e), xar_st_m_flags("13p"(ok13p), "14p"(ok14p), "15j"(ok15j), "17b"(ok17b), "txt"(txt_ok)), "]"); }));
          }()
        );
      }()
    );
  }
}

/// Regression suite covering all 17 renderer audit findings (R1 through R17) across Py/JS/TS/Rust/Go/Erlang/compact.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xar_st_neon_r1_r17(auto td) {
  const auto [ok1, err1] = xar_st_neon_r1_r9(td);
  const auto [ok2, err2] = xar_st_neon_r10_r17(td);
  const auto ok = al_and(ok1, [&]() -> AlVal { return ok2; });
  return xar_st_report(
    "neon-r1-r17",
    ok,
    al_if(al_truthy(ok), [&]() { return "R1-R17 block scoping, qq/macros/rust-top, TS ns-alias, Erl guards/structs/atoms/f64/cons, Py wild/f64/ann, f64-vec, &rest, Go or-binds/GBox, NUL/UTF-8, JS quote-match, shift mask, compact --annotate & case error ok"; }, [&]() { return al_cat(err1, " ", err2); })
  );
}

/// Repeat a single-byte string `ch` `n` times for constructing long/non-UTF-8 Erlang atom fixtures.
[[nodiscard]] AlVal xar_st_repeat_byte(auto ch, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return al_bytes_concat(acc);
  } else {
    return xar_st_repeat_byte(ch, al_fx_sub(n, int64_t{1}), al_cons(ch, acc));
  }
}

/// Verify adversarial review findings H1..H6 (bound `t`, TS tags/imports, multi-variant ADTs, Erlang
/// struct raw-field helpers and non-UTF-8 atom cap, Rust `||` -> `_wild`).
// effects: (!io !fs !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_st_neon_adv_h1_h6(auto td) {
  const auto s_h1 = al_cat("(def f1 (t) (if t 1 2))\n", "(def f2 (t) (list (and t 99) (or t 99) (not t)))\n", "(def f3 (t) (cond (nil 1) (t 2)))\n", "(def f4 (t) (match t (x :when t 1) (_ 0)))\n", "(def main () (list (f1 nil) (f1 0) (f1 5) (f2 nil) (f2 0) (f2 5) (f3 nil) (f3 5) (f4 nil) (f4 5)))\n");
  const auto s_h2a = al_cat("(module a.b (export Option None Some) (data (Option u) (None) (Some (val u))))\n", "(import a.b :as a)\n", "(def use-opt ((o (a/Option i64))) -> i64 (match o (a/None 0) ((a/Some v) v)))\n", "(def main () (list (use-opt (a/Some 7)) (use-opt (a/None))))\n");
  const auto s_h2b = "(module a.b (export f) (def f () 1))\n(import ext.pkg :as a)\n(def main () (+ (a.b/f) (a/g)))\n";
  const auto s_h2c = "(module m1 (import ext.foo :as s) (def f () (s/a)))\n(module m2 (import ext.bar :as s) (def g () (s/b)))\n";
  const auto s_h3 = al_cat("(data (GBox a) (GBox (v a)) (GEmpty))\n", "(data Box (Box (v i64)) (Empty))\n", "(def ug ((g (GBox i64))) -> i64 (match g ((GBox x) x) (GEmpty 0)))\n", "(def ub ((b Box)) -> i64 (match b ((Box x) x) (Empty 0)))\n", "(def main () (list (list (ug (GBox 9)) (ug (GEmpty))) (list (ub (Box 9)) (ub (Empty)))))\n");
  const auto long_s = xar_st_repeat_byte("a", int64_t{260}, nullptr);
  const auto s_h4 = al_cat("(struct Pair3 (a-1 i64) (a1 i64) (a_1 i64))\n", "(struct ", long_s, "rec (", long_s, "fld i64))\n", "(def main () (let ((v (make-pair3 1 2 3)) (w (make-", long_s, "rec 7)))", " (list (pair3-a-1 v) (pair3-a1 v) (pair3-a_1 v) (", long_s, "rec-", long_s, "fld w))))\n");
  const auto s_h5 = al_cat("(def main () '|", xar_st_repeat_byte(al_bytes_byte(int64_t{255}), int64_t{130}, nullptr), "|)\n");
  const auto s_h6 = "(def || (x) (+ x 4))\n(def main () (|| 0))\n";
  const auto ph1 = xar_parse_lisp(s_h1);
  const auto ph2a = xar_parse_lisp(s_h2a);
  const auto ph2b = xar_parse_lisp(s_h2b);
  const auto ph2c = xar_parse_lisp(s_h2c);
  const auto ph3 = xar_parse_lisp(s_h3);
  const auto ph4 = xar_parse_lisp(s_h4);
  const auto ph5 = xar_parse_lisp(s_h5);
  const auto ph6 = xar_parse_lisp(s_h6);
  if (al_is_null(al_head(ph1)) ||
    al_is_null(al_head(ph2a)) ||
    al_is_null(al_head(ph2b)) ||
    al_is_null(al_head(ph2c)) ||
    al_is_null(al_head(ph3)) ||
    al_is_null(al_head(ph4)) ||
    al_is_null(al_head(ph5)) ||
    al_is_null(al_head(ph6))) {
    return std::make_tuple(nullptr, "parse error in adv h1-h6");
  } else {
    return xar_st_m_render(
      al_tail(ph1),
      h1_py("py")(h1_js("js"), h1_go("go"), h1_erl("erl")),
      [&]() -> AlVal {
        const auto h2a_ts = xar_st_m_rs(s_h2a, al_tail(ph2a), "ts", nullptr);
        const auto h2b_ts = xar_st_m_rs(s_h2b, al_tail(ph2b), "ts", nullptr);
        const auto h2c_ts = xar_st_m_rs(s_h2c, al_tail(ph2c), "ts", nullptr);
        return xar_st_m_render_src(
          s_h3,
          al_tail(ph3),
          h3_py("py")(h3_go(al_sym(":go"))),
          [&]() -> AlVal {
            const auto h4_erl = xar_st_m_r(al_tail(ph4), "erl", nullptr);
            const auto h5_erl = xar_st_m_r(al_tail(ph5), "erl", nullptr);
            const auto h6_rs = xar_st_m_r(al_tail(ph6), "rust", nullptr);
            const auto f_h1j = xar_path_join(td, "h1.js");
            const auto f_h2a = xar_path_join(td, "h2a.ts");
            const auto f_h2b = xar_path_join(td, "h2b.ts");
            const auto f_h2c = xar_path_join(td, "h2c.ts");
            const auto f_h3g = xar_path_join(td, "h3.go");
            (void)(al_write_file(f_h1j, h1_js));
            (void)(al_write_file(f_h2a, h2a_ts));
            (void)(al_write_file(f_h2b, h2b_ts));
            (void)(al_write_file(f_h2c, h2c_ts));
            (void)(al_write_file(f_h3g, h3_go));
            const auto [ok1j, e1j] = xar_validate_js(f_h1j);
            const auto [ok1e, e1e] = xar_st_check_erl_str(td, h1_erl);
            const auto [ok2a, e2a] = xar_validate_ts(f_h2a);
            const auto [ok2b, e2b] = xar_validate_ts(f_h2b);
            const auto [ok2c, e2c] = xar_validate_ts(f_h2c);
            const auto [ok3g, e3g] = xar_validate_go(f_h3g);
            const auto [ok4e, e4e] = xar_st_check_erl_str(td, h4_erl);
            const auto [ok5e, e5e] = xar_st_check_erl_str(td, h5_erl);
            (void)(xar_safe_unlink(f_h1j));
            (void)(xar_safe_unlink(f_h2a));
            (void)(xar_safe_unlink(f_h2b));
            (void)(xar_safe_unlink(f_h2c));
            (void)(xar_safe_unlink(f_h3g));
            const auto ok1p = xar_st_run_py(
              td,
              "h1 bound t py",
              h1_py,
              "print(main())",
              "[2, 1, 1, [None, 99, True], [99, 0, None], [99, 5, None], None, 2, 0, 1]"
            );
            const auto ok3p = xar_st_run_py(td, "h3 multi-variant py", h3_py, "print(main())", "[[9, 0], [9, 0]]");
            const auto txt_ok = al_and(
              xar_has_all(h1_go, "alTruthy(t)", "alAnd(t,", "alOr(t,"),
              [&]() -> AlVal {
                return al_and(
                  xar_has_all(h1_erl, "al_truthy(T)", "when ((T =/= nil) andalso (T =/= false))"),
                  [&]() -> AlVal {
                    return al_and(
                      xar_st_m_chk(
                        h2a_ts,
                        _has("tag === \"None\"", "tag === \"Some\""),
                        _no("tag === \"a.b.")
                      ),
                      [&]() -> AlVal {
                        return al_and(
                          xar_has_all(h2b_ts, "import * as a_2 from \"./ext/pkg\";", "a_2.g()"),
                          [&]() -> AlVal {
                            return al_and(
                              xar_has_all(
                                h2c_ts,
                                "import * as s from \"./ext/foo\";",
                                "import * as s_2 from \"./ext/bar\";",
                                "s_2.b()"
                              ),
                              [&]() -> AlVal {
                                return al_and(
                                  xar_has_all(
                                    h3_go,
                                    "type GBoxVariant[A any] struct",
                                    "GBoxVariant[int64]{V: 9}",
                                    "GEmpty[int64]{}",
                                    "type BoxVariant struct",
                                    "BoxVariant{V: 9}"
                                  ),
                                  [&]() -> AlVal {
                                    return al_and(
                                      xar_has_all(h4_erl, "pair3_a_1(#pair3{a_1 = Val})", "pair3_a_1_2(#pair3{a_1_2 = Val})"),
                                      [&]() -> AlVal {
                                        return xar_st_m_chk(h6_rs, _has("pub fn _wild(", "_wild(0)"), _no("pub fn _("));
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
            const auto all_ok = al_and(
              ok1j,
              [&]() -> AlVal {
                return al_and(
                  ok1e,
                  [&]() -> AlVal {
                    return al_and(
                      ok2a,
                      [&]() -> AlVal {
                        return al_and(
                          ok2b,
                          [&]() -> AlVal {
                            return al_and(
                              ok2c,
                              [&]() -> AlVal {
                                return al_and(
                                  ok3g,
                                  [&]() -> AlVal {
                                    return al_and(
                                      ok4e,
                                      [&]() -> AlVal {
                                        return al_and(
                                          ok5e,
                                          [&]() -> AlVal {
                                            return al_and(ok1p, [&]() -> AlVal { return al_and(ok3p, [&]() -> AlVal { return txt_ok; }); });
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
              }
            );
            return al_values(all_ok, al_if(al_truthy(all_ok), [&]() { return ""; }, [&]() { return al_cat("h1-h6[1j=", xar_okstr(ok1j, e1j), " 1e=", xar_okstr(ok1e, e1e), " 2a=", xar_okstr(ok2a, e2a), " 2b=", xar_okstr(ok2b, e2b), " 2c=", xar_okstr(ok2c, e2c), " 3g=", xar_okstr(ok3g, e3g), " 4e=", xar_okstr(ok4e, e4e), " 5e=", xar_okstr(ok5e, e5e), xar_st_m_flags("1p"(ok1p), "3p"(ok3p), "txt"(txt_ok)), "]"); }));
          }()
        );
      }()
    );
  }
}

/// Verify adversarial review findings M1..M4 and L1..L2 (top/mod JS/TS let blocks, Python int f64/,
/// Go negative/63 shift helpers, Go typed guard IIFE, Go vec-sum, Python param-only annotations).
// effects: (!io !fs !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_st_neon_adv_m1_l2(auto td) {
  const auto s_m1 = "(let ((a 1)) a)\n(let ((a 2)) a)\n(module foo (let ((a 1)) a) (let ((a 2)) a))\n(def main () 0)\n";
  const auto s_m2 = "(def main () (list (f64/ 7 2) (f64/ 1 0) (f64/ -1 0) (f64/ 0 0)))\n";
  const auto s_m3 = "(def main () (list (fxshl 1 -1) (fxshl 1 63) (fxshl 1 64) (fxshr -16 -62)))\n";
  const auto s_m4 = "(data Box (Va (v i64)) (Vb (v i64)))\n(def unwrap ((b Box)) -> i64 (match b ((or (Va x) (Vb x)) :when (> x 0) (+ x 1)) (_ 0)))\n";
  const auto s_l1 = "(def main () (list (f64-vec-sum (f64-vec-from-list (list 1.5 2.5))) (i64-vec-sum (i64-vec-from-list (list 3 4)))))\n";
  const auto s_l2 = "(def f ((x Foo)) x)\n(def main () (f 7))\n";
  const auto pm1 = xar_parse_lisp(s_m1);
  const auto pm2 = xar_parse_lisp(s_m2);
  const auto pm3 = xar_parse_lisp(s_m3);
  const auto pm4 = xar_parse_lisp(s_m4);
  const auto pl1 = xar_parse_lisp(s_l1);
  const auto pl2 = xar_parse_lisp(s_l2);
  if (al_is_null(al_head(pm1)) ||
    al_is_null(al_head(pm2)) ||
    al_is_null(al_head(pm3)) ||
    al_is_null(al_head(pm4)) ||
    al_is_null(al_head(pl1)) ||
    al_is_null(al_head(pl2))) {
    return std::make_tuple(nullptr, "parse error in adv m1-l2");
  } else {
    return xar_st_m_render(
      al_tail(pm1),
      m1_js("js")(m1_ts("ts")),
      [&]() -> AlVal {
        const auto m2_py = xar_st_m_r(al_tail(pm2), "py", nullptr);
        const auto m3_go = xar_st_m_r(al_tail(pm3), "go", nullptr);
        const auto m4_go = xar_st_m_rgo(s_m4, al_tail(pm4), nullptr);
        const auto l1_go = xar_st_m_r(al_tail(pl1), "go", nullptr);
        const auto l2_py = xar_st_m_r(al_tail(pl2), "py", nullptr);
        return xar_st_m_with_val(
          td,
          (ok1j(e1j, "m1.js", m1_js, "js"))(ok1t(e1t, "m1.ts", m1_ts, "ts"), ok3g(e3g, "m3.go", m3_go, "go"), ok4g(e4g, "m4.go", m4_go, "go"), okl1(el1, "l1.go", l1_go, "go")),
          [&]() -> AlVal {
            const auto okm2 = xar_st_run_py(
              td,
              "m2 py int f64/",
              m2_py,
              "r = main(); print(r[0], r[1], r[2], r[3] != r[3])",
              "3.5 inf -inf True"
            );
            const auto okl2 = xar_st_run_py(td, "l2 py param ann", l2_py, "print(main())", "7");
            const auto txt_ok = al_and(
              xar_has_all(m3_go, "alShl(1, -1)", "alShl(1, 63)", "alShr(-16, -62)"),
              [&]() -> AlVal {
                return al_and(
                  xar_has_all(
                    m4_go,
                    "func() bool { x := __xar_m.(Va).V; _ = x; return (x > 0) }()",
                    "func() bool { x := __xar_m.(Vb).V; _ = x; return (x > 0) }()"
                  ),
                  [&]() -> AlVal {
                    return al_and(
                      xar_str_contains_p(l1_go, "alVecSum("),
                      [&]() -> AlVal {
                        return xar_str_contains_p(l2_py, "from __future__ import annotations");
                      }
                    );
                  }
                );
              }
            );
            const auto all_ok = al_and(
              ok1j,
              [&]() -> AlVal {
                return al_and(
                  ok1t,
                  [&]() -> AlVal {
                    return al_and(
                      ok3g,
                      [&]() -> AlVal {
                        return al_and(
                          ok4g,
                          [&]() -> AlVal {
                            return al_and(
                              okl1,
                              [&]() -> AlVal {
                                return al_and(okm2, [&]() -> AlVal { return al_and(okl2, [&]() -> AlVal { return txt_ok; }); });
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
            return al_values(all_ok, al_if(al_truthy(all_ok), [&]() { return ""; }, [&]() { return al_cat("m1-l2[1j=", xar_okstr(ok1j, e1j), " 1t=", xar_okstr(ok1t, e1t), " 3g=", xar_okstr(ok3g, e3g), " 4g=", xar_okstr(ok4g, e4g), " l1=", xar_okstr(okl1, el1), xar_st_m_flags("m2"(okm2), "l2"(okl2), "txt"(txt_ok)), "]"); }));
          }()
        );
      }()
    );
  }
}

/// Verify extra review regressions: TS overlapping `:only` & inline-vs-external alias collision,
/// Go `ret-typed` 2-arg `if` + return-position generic ADT, and Python top-level annotated `let`.
// effects: (!io !fs !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_st_neon_adv_extra(auto td) {
  const auto s_ts_only = al_cat("(module m1 (import path :only (join dir)) (def f () (join (dir \"a\") \"b\")))\n", "(module m2 (import path :only (join base)) (def g () (join (base \"a\") \"c\")))\n", "(import path :only (join))\n", "(def main () (join \"x\" \"y\"))\n");
  const auto s_ts_inex = al_cat("(module a.b (export f) (def f () 1))\n", "(import a.b :as s)\n", "(module m1 (import ext.foo :as s) (def g () (s/h)))\n", "(def main () (+ (s/f) (m1/g)))\n");
  const auto s_go_ret = al_cat("(data (GBox a) (GBox (v a)) (GEmpty))\n", "(def pos-only ((x i64)) -> i64 (if (> x 0) x))\n", "(def mk ((n i64)) -> (GBox i64) (if (> n 0) (GBox n) (GEmpty)))\n", "(def mk-bare ((n i64)) -> (GBox i64) (if (> n 0) (GBox n) GEmpty))\n");
  const auto s_py_let = "(let (((x Foo) 7)) x)\n";
  const auto pt1 = xar_parse_lisp(s_ts_only);
  const auto pt2 = xar_parse_lisp(s_ts_inex);
  const auto pg = xar_parse_lisp(s_go_ret);
  const auto pp = xar_parse_lisp(s_py_let);
  if (al_is_null(al_head(pt1)) ||
    al_is_null(al_head(pt2)) ||
    al_is_null(al_head(pg)) ||
    al_is_null(al_head(pp))) {
    return std::make_tuple(nullptr, "parse error in adv extra");
  } else {
    const auto t1_ts = xar_st_m_rs(s_ts_only, al_tail(pt1), "ts", nullptr);
    const auto t2_ts = xar_st_m_rs(s_ts_inex, al_tail(pt2), "ts", nullptr);
    const auto g_go = xar_st_m_rs(s_go_ret, al_tail(pg), "go", nullptr);
    const auto p_py = xar_st_m_rs(s_py_let, al_tail(pp), "py", nullptr);
    const auto f_t1 = xar_path_join(td, "ex_t1.ts");
    const auto f_t2 = xar_path_join(td, "ex_t2.ts");
    const auto f_go = xar_path_join(td, "ex_go.go");
    (void)(al_write_file(f_t1, t1_ts));
    (void)(al_write_file(f_t2, t2_ts));
    (void)(al_write_file(f_go, g_go));
    const auto [okt1, et1] = xar_validate_ts(f_t1);
    const auto [okt2, et2] = xar_validate_ts(f_t2);
    const auto [okg, eg] = xar_validate_go(f_go);
    (void)(xar_safe_unlink(f_t1));
    (void)(xar_safe_unlink(f_t2));
    (void)(xar_safe_unlink(f_go));
    const auto okp = xar_st_run_py(td, "py top annotated let", p_py, "print(x)", "7");
    const auto txt_ok = al_and(
      xar_st_m_chk(
        t1_ts,
        _has("import { join, dir } from \"./path\";", "import { base } from \"./path\";"),
        _no("import { join } from")
      ),
      [&]() -> AlVal {
        return al_and(
          xar_has_all(
            t2_ts,
            "import s = a.b;",
            "import * as s_2 from \"./ext/foo\";",
            "s_2.h()",
            "s.f()"
          ),
          [&]() -> AlVal {
            return al_and(
              xar_st_m_chk(
                g_go,
                _has(
                  "panic(\"non-exhaustive\")",
                  "return GBoxVariant[int64]{V: n}",
                  "return GEmpty[int64]{}"
                ),
                _no("return nil")
              ),
              [&]() -> AlVal {
                return xar_str_contains_p(p_py, "from __future__ import annotations");
              }
            );
          }
        );
      }
    );
    const auto all_ok = al_and(
      okt1,
      [&]() -> AlVal {
        return al_and(
          okt2,
          [&]() -> AlVal {
            return al_and(okg, [&]() -> AlVal { return al_and(okp, [&]() -> AlVal { return txt_ok; }); });
          }
        );
      }
    );
    return std::make_tuple(all_ok, al_if(al_truthy(all_ok), [&]() { return ""; }, [&]() { return al_cat("extra[t1=", xar_okstr(okt1, et1), " t2=", xar_okstr(okt2, et2), " go=", xar_okstr(okg, eg), xar_st_m_flags("py"(okp), "txt"(txt_ok)), "]"); }));
  }
}

/// Verify flat statement-level and expression-position rendering for `os-let`, `os-try`, `let-result`, and `let-some`.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_st_monadic_macros(auto td) {
  const auto s_motd = al_cat("(import os :as os)\n", "(import macros :as mac)\n", "(import result :as r)\n", "(def read-motd ((ctx os/AppCtx)) -> os/OsProg\n", "  (let ((root (os/os-bag-dir ctx \"root\"))\n", "        (con (os/os-bag-console ctx \"console\")))\n", "    (cond\n", "      ((null root) (os/os-exit 1 \"missing root DirCap\"))\n", "      ((null con) (os/os-exit 1 \"missing ConsoleCap\"))\n", "      (t (os/os-let ((ro (os/os-attenuate-ro root))\n", "                     (f (os/os-open-at ro \"etc/motd\" 1))\n", "                     (txt (os/os-read f))\n", "                     (_ (os/os-println con txt)))\n", "           (os/os-try (w (os/os-write f \"tamper\"))\n", "             (if (os/osres-ok w)\n", "               (os/os-exit 2 \"unexpected write on RO handle\")\n", "               (os/os-exit 0 (cat \"RO write denied: \" (os/osres-err w))))))))))\n", "(def monadic-more ((a any) (b any) (x i64))\n", "  (progn\n", "    (mac/let-result (r/Ok r/Err) ((u a) (v b)) (r/Ok (+ u v)))\n", "    (let-some ((u a) (_ b)) (r/Some (+ u 1)))\n", "    (let ((e (let-result ((z a)) (+ z 1))))\n", "      (list e (os/os-let x) (os/os-try x) (let-result x) (let-some x)))))\n");
  const auto pm = xar_parse_lisp(s_motd);
  if (al_is_null(al_head(pm))) {
    return std::make_tuple(nullptr, "parse error in monadic macros fixture");
  } else {
    return xar_st_m_render_src(
      s_motd,
      al_tail(pm),
      rs("rust")(py("py"), js("js"), ts("ts")),
      xar_with_py_js_check(
        td,
        "monadic",
        py,
        js,
        py_ok,
        py_err,
        js_ok,
        js_err,
        [&]() -> AlVal {
          const auto f_ts = xar_path_join(td, "monadic.ts");
          (void)(al_write_file(f_ts, ts));
          const auto [ts_ok, ts_err] = xar_validate_ts(f_ts);
          (void)(xar_safe_unlink(f_ts));
          const auto rs_ok = xar_st_m_chk(
            rs,
            _has(
              "// os-let: sequential kernel requests (exits 1 on capability denial)",
              "let ro = os::os_step(os::os_attenuate_ro(root));",
              "let f = os::os_step(os::os_open_at(ro, \"etc/motd\", 1));",
              "let txt = os::os_step(os::os_read(f));",
              "let _ = os::os_step(os::os_println(con, txt));",
              "let w = os::os_try(os::os_write(f, \"tamper\"));",
              "// let-result: short-circuits on Err",
              "let u = a?;",
              "// let-some: short-circuits on None",
              "let _ = b?;",
              "vec![e, os::os_let(x), os::os_try(x), let_result(x), let_some(x)]"
            ),
            _no("os::os_let(ro(", "(|ro|")
          );
          const auto py_txt = xar_has_all(
            py,
            "# os-let: sequential kernel requests (exits 1 on capability denial)",
            "ro = os.os_step(os.os_attenuate_ro(root))",
            "w = os.os_try(os.os_write(f, \"tamper\"))",
            "u = unwrap_ok(a)",
            "_ = unwrap_some(b)"
          );
          const auto js_txt = xar_has_all(
            js,
            "const ro = os.osStep(os.osAttenuateRo(root));",
            "const w = os.osTry(os.osWrite(f, \"tamper\"));",
            "const u = unwrapOk(a);",
            "const _ = unwrapSome(b);"
          );
          const auto all_ok = al_and(
            py_ok,
            [&]() -> AlVal {
              return al_and(
                js_ok,
                [&]() -> AlVal {
                  return al_and(
                    ts_ok,
                    [&]() -> AlVal {
                      return al_and(rs_ok, [&]() -> AlVal { return al_and(py_txt, [&]() -> AlVal { return js_txt; }); });
                    }
                  );
                }
              );
            }
          );
          return al_values(all_ok, al_if(al_truthy(all_ok), [&]() { return ""; }, [&]() { return al_cat("monadic[py=", xar_okstr(py_ok, py_err), " js=", xar_okstr(js_ok, js_err), " ts=", xar_okstr(ts_ok, ts_err), xar_st_m_flags("rs"(rs_ok), "pyt"(py_txt), "jst"(js_txt)), "]"); }));
        }()
      )
    );
  }
}

/// Regression suite covering all adversarial review findings (H1-H6, M1-M4, L1-L2, plus rebase/extra fixes).
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xar_st_neon_adv_12(auto td) {
  const auto [ok1, err1] = xar_st_neon_adv_h1_h6(td);
  const auto [ok2, err2] = xar_st_neon_adv_m1_l2(td);
  const auto [ok3, err3] = xar_st_neon_adv_extra(td);
  const auto [ok4, err4] = xar_st_monadic_macros(td);
  const auto ok = al_and(
    ok1,
    [&]() -> AlVal {
      return al_and(ok2, [&]() -> AlVal { return al_and(ok3, [&]() -> AlVal { return ok4; }); });
    }
  );
  return xar_st_report(
    "neon-adv-12",
    ok,
    al_if(al_truthy(ok), [&]() { return "H1-H6/M1-M4/L1-L2 + TS :only/inline-alias + Go ret-typed if/ADT + Py top-let + monadic macros ok"; }, [&]() { return al_cat(err1, " ", err2, " ", err3, " ", err4); })
  );
}

/// Render one self-test source across all seven targets, returning the views in
/// py/js/ts/rust/go/erl/compact order so one case can assert on every target at once.
[[nodiscard]] AlVal xar_st_render_all7(auto src, auto forms) {
  return xar_st_m_render_src(
    src,
    forms,
    py("py")(js("js"), ts("ts"), rs("rust"), go("go"), er("erl"), cp(al_sym(":cmp-src"), nullptr)),
    std::vector<AlVal>{py, js, ts, rs, go, er, cp}
  );
}

/// Live-validate the rendered views of one self-test source with python3, node, Node TS stripping,
/// rustc, gofmt and erlc, skipping only the Rust check for sources using unmodelled Rust helpers.
// effects: (!io !fs !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_st_validate_all7(auto td, auto tag, auto rv, auto rust_live) {
  const auto f_py = xar_path_join(td, al_cat(tag, ".py"));
  const auto f_js = xar_path_join(td, al_cat(tag, ".js"));
  const auto f_ts = xar_path_join(td, al_cat(tag, ".ts"));
  const auto f_rs = xar_path_join(td, al_cat(tag, ".rs"));
  const auto f_go = xar_path_join(td, al_cat(tag, ".go"));
  (void)(al_write_file(f_py, al_at_c<0>(rv)));
  (void)(al_write_file(f_js, al_at_c<1>(rv)));
  (void)(al_write_file(f_ts, al_at_c<2>(rv)));
  (void)(al_write_file(f_rs, al_at_c<3>(rv)));
  (void)(al_write_file(f_go, al_at_c<4>(rv)));
  const auto [okp, ep] = xar_validate_py(f_py);
  const auto [okj, ej] = xar_validate_js(f_js);
  const auto [okt, et] = xar_validate_ts(f_ts);
  const auto [okr, er] = [&]() -> std::tuple<AlVal, AlVal> {
    if (al_truthy(rust_live)) {
      return xar_validate_rust(f_rs, td);
    } else {
      return std::make_tuple(true, "SKIPPED-BY-CASE");
    }
  }();
  const auto [okg, eg] = xar_validate_go(f_go);
  const auto [oke, ee] = xar_st_check_erl_str(td, al_at_c<5>(rv));
  (void)(xar_safe_unlink(f_py));
  (void)(xar_safe_unlink(f_js));
  (void)(xar_safe_unlink(f_ts));
  (void)(xar_safe_unlink(f_rs));
  (void)(xar_safe_unlink(f_go));
  return std::make_tuple(al_and(
    okp,
    [&]() -> AlVal {
      return al_and(
        okj,
        [&]() -> AlVal {
          return al_and(
            okt,
            [&]() -> AlVal {
              return al_and(okr, [&]() -> AlVal { return al_and(okg, [&]() -> AlVal { return oke; }); });
            }
          );
        }
      );
    }
  ), al_cat(tag, ": py=", xar_okstr(okp, ep), " js=", xar_okstr(okj, ej), " ts=", xar_okstr(okt, et), " rs=", xar_okstr(okr, er), " go=", xar_okstr(okg, eg), " erl=", xar_okstr(oke, ee)));
}

/// Assert that the rendered views of the bar-escaped slash struct/ADT reproducer name the right
/// struct record, enum and variants on every target (AdvRev-B R1 regression).
[[nodiscard]] AlVal xar_st_w8_slash_adt_ok(auto rv) {
  return al_and(
    xar_has_all(
      al_at_c<0>(rv),
      "class SDivA:",
      "class VDivA:",
      "class WDivA:",
      "DDivA = VDivA | WDivA"
    ),
    [&]() -> AlVal {
      return al_and(
        xar_has_all(al_at_c<1>(rv), "class SDivA", "tag: \"VDivA\"", "tag: \"WDivA\""),
        [&]() -> AlVal {
          return al_and(
            xar_has_all(
              al_at_c<2>(rv),
              "export interface SDivA",
              "export type DDivA =",
              "tag: \"WDivA\""
            ),
            [&]() -> AlVal {
              return al_and(
                xar_has_all(
                  al_at_c<3>(rv),
                  "pub struct SDivA",
                  "pub enum DDivA",
                  "pub fn make_s_div_a",
                  "SDivA { x }",
                  "DDivA::VDivA(y)",
                  "DDivA::WDivA(z)"
                ),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_truthy(xar_str_contains_p(al_at_c<3>(rv), "VDivDDivA")))),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xar_str_contains_p(al_at_c<3>(rv), "SDivA(x)")))),
                        [&]() -> AlVal {
                          return al_and(
                            xar_has_all(
                              al_at_c<4>(rv),
                              "type SDivA struct",
                              "type VDivA struct",
                              "type WDivA struct"
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xar_has_all(
                                  al_at_c<5>(rv),
                                  "-record(s_div_a, {x})",
                                  "#s_div_a{x = X}",
                                  "{v_div_a, Y}",
                                  "{w_div_a, Z}",
                                  "make_s_div_a(10)"
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(al_truthy(xar_str_contains_p(al_at_c<5>(rv), "#s__a{")))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!(al_truthy(xar_str_contains_p(al_at_c<5>(rv), "{a, Y}")))),
                                        [&]() -> AlVal {
                                          return xar_has_all(
                                            al_at_c<6>(rv),
                                            "(struct |S/a| (x i64))",
                                            "(data |D/a| (|V/a| (y i64)) (|W/a| (z i64)))",
                                            "(|make-S/a| 10)"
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
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Assert that top-level slash names coexisting with a same-named `(module m ...)` resolve to the
/// top-level entity while genuine module members keep their module qualification (AdvRev-B R1b).
[[nodiscard]] AlVal xar_st_w8_slash_mod_ok(auto rv, auto rva) {
  return al_and(
    xar_has_all(al_at_c<0>(rv), "class M__MyStruct:", "class MDivS:", "m__foo()"),
    [&]() -> AlVal {
      return al_and(
        xar_has_all(al_at_c<3>(rv), "pub struct MDivS", "MDivD::MDivV", "m::foo()"),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xar_str_contains_p(al_at_c<3>(rv), "MDivMDivD")))),
            [&]() -> AlVal {
              return al_and(
                xar_has_all(
                  al_at_c<5>(rv),
                  "-record(m_div_s, {x})",
                  "#m_div_s{x = X}",
                  "{m_div_v, Y}",
                  "m__foo()"
                ),
                [&]() -> AlVal {
                  return al_and(
                    xar_has_all(
                      al_at_c<0>(rva),
                      "m_div_s_p(make_m_div_s(5))",
                      "m_div_s_x(make_m_div_s(6))",
                      "m__foo()"
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xar_str_contains_p(al_at_c<0>(rva), "m__s_x")))),
                        [&]() -> AlVal {
                          return al_and(
                            xar_has_all(al_at_c<3>(rva), "m_div_s_x(make_m_div_s(6))", "m::foo()"),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_truthy(xar_str_contains_p(al_at_c<3>(rva), "m::s_x")))),
                                [&]() -> AlVal {
                                  return al_and(
                                    xar_has_all(
                                      al_at_c<5>(rva),
                                      "m_div_s_x(#m_div_s{x = Val}) -> Val.",
                                      "m_div_s_x(make_m_div_s(6))",
                                      "m__foo()"
                                    ),
                                    [&]() -> AlVal {
                                      return (!(al_truthy(xar_str_contains_p(al_at_c<5>(rva), "m__s_x"))));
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
        }
      );
    }
  );
}

/// Rust `make-<struct>` constructors are synthesized rather than declared, so they must pass through the same
/// injective mangling as source names: two structs differing only in `-` vs `_`, and a user `make_x` def beside
/// `(struct x ...)`, must render as distinct `pub fn`s that `rustc` accepts (W8-Rev-BugTools-Merge R3).
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xar_st_w8_ctor_mangle(auto td) {
  const auto s4 = al_cat("(struct a-b (x i64))\n", "(struct a_b (y i64))\n", "(def main () -> i64 42)\n");
  const auto s5 = al_cat("(struct point (x i64))\n", "(def make_point () -> i64 1)\n", "(def main () -> i64 (make_point))\n");
  const auto p4 = xar_parse_lisp(s4);
  const auto p5 = xar_parse_lisp(s5);
  if (al_is_null(al_head(p4)) || al_is_null(al_head(p5))) {
    return std::vector<AlVal>{nullptr, "parse error in w8 ctor-mangle case"};
  } else {
    const auto r4 = xar_st_m_rs(s4, al_tail(p4), "rust", nullptr);
    const auto r5 = xar_st_m_rs(s5, al_tail(p5), "rust", nullptr);
    const auto f4 = xar_path_join(td, "w8_ctor4.rs");
    const auto f5 = xar_path_join(td, "w8_ctor5.rs");
    (void)(al_write_file(f4, r4));
    (void)(al_write_file(f5, r5));
    const auto [ok4, e4] = xar_validate_rust(f4, td);
    const auto [ok5, e5] = xar_validate_rust(f5, td);
    (void)(xar_safe_unlink(f4));
    (void)(xar_safe_unlink(f5));
    const auto names_ok = al_and(
      xar_has_all(r4, "pub fn make_a_b(x: i64) -> AB", "pub fn make_a_b_2(y: i64) -> AB2"),
      [&]() -> AlVal {
        return xar_has_all(r5, "pub fn make_point_2(x: i64) -> Point", "pub fn make_point() -> i64");
      }
    );
    const auto ok = al_and(ok4, [&]() -> AlVal { return al_and(ok5, [&]() -> AlVal { return names_ok; }); });
    return std::vector<AlVal>{
      ok,
      al_cat(xar_st_m_okstrs("ctor-dash-underscore"(ok4, e4), "ctor-vs-userdef"(ok5, e5)), " distinct_names=", xar_st_m_tf(names_ok)),
    };
  }
}

/// Verify bar-escaped slash type/struct names across all 7 targets plus module-qualified types and compact `|->|` return types.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xar_st_w8_bug_render(auto td) {
  const auto s1 = "(type |T/a| (? i64))\n(struct |S/a| (x i64))\n(def main () -> i64 42)\n";
  const auto s1m = al_cat("(module m\n", "  (export MyStruct)\n", "  (struct MyStruct (v i64)))\n", "(import m)\n", "(type |m/a| (? i64))\n", "(def take-s ((s m/MyStruct)) -> i64 1)\n", "(def main () -> i64 42)\n");
  const auto s2 = al_cat("(type (map-get a) (list a))\n", "(def f ((x (map-get i64))) |->| (map-get i64) x)\n", "(def g () -> (fn ((map-get i64)) (map-get i64))\n", "  (lambda ((x (map-get i64))) |->| (map-get i64) x))\n", "(def main () -> i64 (car (f (list 42))))\n");
  const auto s3 = al_cat("(struct |S/a| (x i64))\n", "(data |D/a| (|V/a| (y i64)) (|W/a| (z i64)))\n", "(def f ((s |S/a|) (d |D/a|)) -> i64\n", "  (+ (match s ((|S/a| x) x))\n", "     (match d ((|V/a| y) y) ((|W/a| z) z))))\n", "(def main () -> i64 (f (|make-S/a| 10) (|W/a| 20)))\n");
  const auto s3m = al_cat("(module m\n", "  (export MyStruct foo)\n", "  (struct MyStruct (v i64))\n", "  (def foo () -> i64 7))\n", "(import m)\n", "(struct |m/s| (x i64))\n", "(data |m/D| (|m/V| (y i64)))\n", "(def use-m ((s |m/s|) (d |m/D|)) -> i64\n", "  (+ (match s ((|m/s| x) x)) (match d ((|m/V| y) y)) (m/foo)))\n", "(def main () -> i64 (use-m (|make-m/s| 1) (|m/V| 3)))\n");
  const auto s3a = al_cat("(struct |m/s| (x i64))\n", "(module m\n", "  (export foo)\n", "  (def foo () -> i64 7))\n", "(import m)\n", "(def g () -> i64 (if (|m/s-p| (|make-m/s| 5)) (|m/s-x| (|make-m/s| 6)) (m/foo)))\n", "(def main () -> i64 (g))\n");
  const auto p1 = xar_parse_lisp(s1);
  const auto p1m = xar_parse_lisp(s1m);
  const auto p2 = xar_parse_lisp(s2);
  const auto p3 = xar_parse_lisp(s3);
  const auto p3m = xar_parse_lisp(s3m);
  const auto p3a = xar_parse_lisp(s3a);
  if (al_is_null(al_head(p1)) ||
    al_is_null(al_head(p1m)) ||
    al_is_null(al_head(p2)) ||
    al_is_null(al_head(p3)) ||
    al_is_null(al_head(p3m)) ||
    al_is_null(al_head(p3a))) {
    return xar_st_report("w8-bug-render", nullptr, "parse error in w8-bug-render self-test");
  } else {
    return xar_st_m_render_src(
      s1,
      al_tail(p1),
      r1_py("py")(r1_js("js"), r1_ts("ts"), r1_rs("rust"), r1_go("go"), r1_er("erl")),
      xar_st_m_render_src(
        s1m,
        al_tail(p1m),
        r1m_py("py")(r1m_ts("ts"), r1m_rs("rust"), r1m_go("go")),
        [&]() -> AlVal {
          const auto r2_cmp = xar_st_m_rcmp_src(s2, al_tail(p2), nullptr);
          const auto f_py = xar_path_join(td, "w8_r1.py");
          const auto f_js = xar_path_join(td, "w8_r1.js");
          const auto f_ts = xar_path_join(td, "w8_r1.ts");
          const auto f_rs = xar_path_join(td, "w8_r1.rs");
          const auto f_go = xar_path_join(td, "w8_r1.go");
          const auto fm_ts = xar_path_join(td, "w8_r1m.ts");
          const auto fm_rs = xar_path_join(td, "w8_r1m.rs");
          const auto fm_go = xar_path_join(td, "w8_r1m.go");
          (void)(al_write_file(f_py, r1_py));
          (void)(al_write_file(f_js, r1_js));
          (void)(al_write_file(f_ts, r1_ts));
          (void)(al_write_file(f_rs, r1_rs));
          (void)(al_write_file(f_go, r1_go));
          (void)(al_write_file(fm_ts, r1m_ts));
          (void)(al_write_file(fm_rs, r1m_rs));
          (void)(al_write_file(fm_go, r1m_go));
          const auto [okp, ep] = xar_validate_py(f_py);
          const auto [okj, ej] = xar_validate_js(f_js);
          const auto [okt, et] = xar_validate_ts(f_ts);
          const auto [okr, er] = xar_validate_rust(f_rs, td);
          const auto [okg, eg] = xar_validate_go(f_go);
          const auto [oke, ee] = xar_st_check_erl_str(td, r1_er);
          const auto [okmt, emt] = xar_validate_ts(fm_ts);
          const auto [okmr, emr] = xar_validate_rust(fm_rs, td);
          const auto [okmg, emg] = xar_validate_go(fm_go);
          (void)(xar_safe_unlink(f_py));
          (void)(xar_safe_unlink(f_js));
          (void)(xar_safe_unlink(f_ts));
          (void)(xar_safe_unlink(f_rs));
          (void)(xar_safe_unlink(f_go));
          (void)(xar_safe_unlink(fm_ts));
          (void)(xar_safe_unlink(fm_rs));
          (void)(xar_safe_unlink(fm_go));
          const auto rv3 = xar_st_render_all7(s3, al_tail(p3));
          const auto rv3m = xar_st_render_all7(s3m, al_tail(p3m));
          const auto rv3a = xar_st_render_all7(s3a, al_tail(p3a));
          const auto [ok3, e3] = xar_st_validate_all7(td, "w8_s3", rv3, true);
          const auto [ok3m, e3m] = xar_st_validate_all7(td, "w8_s3m", rv3m, true);
          const auto [ok3a, e3a] = xar_st_validate_all7(td, "w8_s3a", rv3a, nullptr);
          const auto t1_ok = al_and(
            xar_has_all(r1_py, "type TDivA =", "class SDivA:"),
            [&]() -> AlVal {
              return al_and(
                xar_has_all(r1_js, "TDivA", "class SDivA"),
                [&]() -> AlVal {
                  return al_and(
                    xar_has_all(r1_ts, "export type TDivA =", "export interface SDivA"),
                    [&]() -> AlVal {
                      return al_and(
                        xar_has_all(r1_rs, "pub type TDivA =", "pub struct SDivA"),
                        [&]() -> AlVal {
                          return al_and(
                            xar_has_all(r1_go, "type TDivA =", "type SDivA struct"),
                            [&]() -> AlVal {
                              return ((!(al_truthy(xar_str_contains_p(r1_py, "t.TDivA")))) &&
                                (!(al_truthy(xar_str_contains_p(r1_rs, "t::TDivA")))) &&
                                (!(al_truthy(xar_str_contains_p(r1_go, "t.TDivA")))));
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
          const auto tm_ok = al_and(
            xar_has_all(r1m_py, "type MDivA =", "M__MyStruct"),
            [&]() -> AlVal {
              return al_and(
                xar_has_all(r1m_ts, "export type MDivA =", "m.MyStruct"),
                [&]() -> AlVal {
                  return al_and(
                    xar_has_all(r1m_rs, "pub type MDivA =", "m::MyStruct"),
                    [&]() -> AlVal {
                      return xar_has_all(r1m_go, "type MDivA =", "M__MyStruct");
                    }
                  );
                }
              );
            }
          );
          const auto c2_ok = xar_st_m_chk(
            r2_cmp,
            _has(
              "(def f ((x (map-get i64))) |->| (map-get i64) x)",
              "(lambda ((x (map-get i64))) |->| (map-get i64) x)"
            ),
            _no("(get i64)")
          );
          const auto sa_ok = xar_st_w8_slash_adt_ok(rv3);
          const auto sm_ok = xar_st_w8_slash_mod_ok(rv3m, rv3a);
          const auto cm = xar_st_w8_ctor_mangle(td);
          const auto cm_ok = al_at_c<0>(cm);
          const auto all_ok = al_and(
            okp,
            [&]() -> AlVal {
              return al_and(
                okj,
                [&]() -> AlVal {
                  return al_and(
                    okt,
                    [&]() -> AlVal {
                      return al_and(
                        okr,
                        [&]() -> AlVal {
                          return al_and(
                            okg,
                            [&]() -> AlVal {
                              return al_and(
                                oke,
                                [&]() -> AlVal {
                                  return al_and(
                                    okmt,
                                    [&]() -> AlVal {
                                      return al_and(
                                        okmr,
                                        [&]() -> AlVal {
                                          return al_and(
                                            okmg,
                                            [&]() -> AlVal {
                                              return al_and(
                                                t1_ok,
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    tm_ok,
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        c2_ok,
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            ok3,
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                ok3m,
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    ok3a,
                                                                    [&]() -> AlVal {
                                                                      return al_and(sa_ok, [&]() -> AlVal { return al_and(sm_ok, [&]() -> AlVal { return cm_ok; }); });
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
            }
          );
          return xar_st_report(
            "w8-bug-render",
            all_ok,
            [&]() -> AlVal {
              if (al_truthy(all_ok)) {
                return "bar-escaped slash types, slash struct/ADT match patterns, slash-vs-module names across all 7 targets, compact |->| def/lambda and injectively mangled synthesized Rust make-* constructors ok";
              } else {
                return al_cat(xar_st_m_okstrs(
                  "py"(okp, ep),
                  "js"(okj, ej),
                  "ts"(okt, et),
                  "rs"(okr, er),
                  "go"(okg, eg),
                  "erl"(oke, ee),
                  "mts"(okmt, emt),
                  "mrs"(okmr, emr),
                  "mgo"(okmg, emg)
                ), xar_st_m_flags("t1"(t1_ok), "tm"(tm_ok), "c2"(c2_ok)), " [", e3, "] [", e3m, "] [", e3a, "]", xar_st_m_flags("sa"(sa_ok), "sm"(sm_ok)), " [", al_at_c<1>(cm), "]");
              }
            }()
          );
        }()
      )
    );
  }
}

/// Alien source exercising every Wave-T9A typing form: closed unions `(or T1 T2 ...)` (bare, nested,
/// generic, and inside `list`/`fn`/`pid`), typed actor handles `(pid M)`, and typed plus untyped
/// `&rest` variadics.
[[nodiscard]] AlVal xar_st_t9a_src() {
  return al_cat("(type IntOrStr (or i64 str))\n", "(type IntWorker (pid i64))\n", "(type (OrFirst a) (or a i64))\n", "(type (PidOf a) (pid a))\n", "(type UnionList (list (or i64 str)))\n", "(type UnionFn (fn ((or i64 str)) (or i64 str)))\n", "(type SymOrStr (or sym str))\n", "(def t9a-tag ((x (or i64 str))) -> str\n", "  (if (stringp x) \"str\" \"int\"))\n", "(def t9a-echo-pid ((p (pid i64))) -> (pid i64) p)\n", "(def t9a-pid-ok ((p (pid (or i64 str)))) -> bool\n", "  (pidp p))\n", "(def t9a-union-len ((xs (list (or i64 str)))) -> i64\n", "  (len xs))\n", "(def t9a-count-rest ((a i64) &rest (xs (list i64))) -> i64\n", "  (+ a (len xs)))\n", "(def t9a-str-rest (&rest (ss (list str))) -> i64\n", "  (len ss))\n", "(def t9a-plain-rest ((a i64) &rest xs) -> i64\n", "  (+ a (len xs)))\n", "(def (t9a-first-or a) ((x (or a i64))) -> (or a i64) x)\n", "(def t9a-demo () -> i64\n", "  (+ (+ (t9a-count-rest 1 2 3 4) (t9a-str-rest \"a\" \"b\"))\n", "     (+ (+ (t9a-union-len (list 1 \"x\" 2)) (len (t9a-tag 7)))\n", "        (t9a-plain-rest 5 7 8))))\n");
}

/// Fully typed Wave-T9A source whose Rust view is self-contained, so `rustc` can type-check the
/// rendered `AlienVal` union, `Pid<M>` handle, and `Vec<T>` variadic signatures for real.
[[nodiscard]] AlVal xar_st_t9a_rs_src() {
  return al_cat("(type IntOrStr (or i64 str))\n", "(type IntWorker (pid i64))\n", "(type (PidOf a) (pid a))\n", "(type (OrFirst a) (or a i64))\n", "(type Nested (or i64 (or str bool)))\n", "(def t9a-rs-pid ((p (pid i64))) -> (pid i64) p)\n", "(def t9a-rs-union ((x (or i64 str))) -> (or i64 str) x)\n", "(def t9a-rs-rest ((a i64) &rest (xs (list i64))) -> i64 a)\n", "(def t9a-rs-call () -> i64 (+ (t9a-rs-rest 1 2 3 4) (t9a-rs-rest 5)))\n");
}

/// Host-view shim supplying the ambient `Pid<M>` handle and `AlienVal` closed-union value the Rust
/// view is written against (the Rust target is a view over the host's value type, as `Val` already is).
[[nodiscard]] AlVal xar_st_t9a_rs_shim() {
  return al_cat("use core::marker::PhantomData;\n", "#[derive(Debug, Clone, Copy, PartialEq, Eq)]\n", "pub struct Pid<M>(pub i64, pub PhantomData<M>);\n", "#[derive(Debug, Clone, PartialEq)]\n", "pub struct AlienVal<T>(pub i64, pub PhantomData<T>);\n");
}

/// Python/JavaScript definitions for the Alien predicates the Wave-T9A source narrows unions with, so
/// the rendered views run end to end under python3 and node.
[[nodiscard]] AlVal xar_st_t9a_py_tail() {
  return al_cat("def stringp(x): return isinstance(x, str)\n", "def pidp(x): return isinstance(x, int)\n", "print(t9a_demo())\n");
}

/// Node tail defining the same narrowing predicates before invoking the rendered demo.
[[nodiscard]] AlVal xar_st_t9a_js_tail() {
  return al_cat("const stringp = (x) => typeof x === \"string\";\n", "const pidp = (x) => typeof x === \"bigint\";\n", "console.log(String(t9aDemo()));\n");
}

/// Assert the Python view renders unions as PEP 604 alternatives, typed actors as `Pid[M]`, and typed
/// `&rest` as a per-element `*xs: T` variadic (never the old `_rest` placeholder parameter).
[[nodiscard]] AlVal xar_st_t9a_py_ok(auto py) {
  return xar_st_m_chk(
    py,
    _has(
      "type IntOrStr = int | str",
      "type IntWorker = Pid[int]",
      "type OrFirst[A] = A | int",
      "type PidOf[A] = Pid[A]",
      "type UnionList = list[int | str]",
      "type SymOrStr = str",
      "def t9a_tag(x: int | str) -> str:",
      "def t9a_echo_pid(p: Pid[int]) -> Pid[int]:",
      "def t9a_pid_ok(p: Pid[int | str]) -> bool:",
      "def t9a_count_rest(a: int, *xs: int) -> int:",
      "def t9a_str_rest(*ss: str) -> int:",
      "def t9a_plain_rest(a: int, *xs) -> int:",
      "def t9a_first_or[A](x: A | int) -> A | int:"
    ),
    _no(", _rest", "Or[")
  );
}

/// Assert the JSDoc view spells unions as parenthesized alternatives, typed actors as `Pid<M>`, and
/// variadics with the native `...xs` rest form.
[[nodiscard]] AlVal xar_st_t9a_js_ok(auto js) {
  return xar_st_m_chk(
    js,
    _has(
      "@typedef {(bigint | string)} IntOrStr",
      "@typedef {Pid<bigint>} IntWorker",
      "@typedef {Pid<A>} PidOf",
      "@param {(bigint | string)} x",
      "@param {Pid<bigint>} p",
      "function t9aCountRest(a, ...xs)",
      "@param {...bigint} xs",
      "function t9aStrRest(...ss)",
      "function t9aPlainRest(a, ...xs)"
    ),
    _no(", _rest")
  );
}

/// Assert the TypeScript view renders unions as `T1 | T2` (parenthesized inside array element
/// position), typed actors as `Pid<M>`, and typed `&rest` as `...xs: readonly T[]`.
[[nodiscard]] AlVal xar_st_t9a_ts_ok(auto ts) {
  return xar_st_m_chk(
    ts,
    _has(
      "export type IntOrStr = bigint | string;",
      "export type IntWorker = Pid<bigint>;",
      "export type OrFirst<A> = A | bigint;",
      "export type PidOf<A> = Pid<A>;",
      "export type UnionList = readonly (bigint | string)[];",
      "export type UnionFn = ((a0: bigint | string) => bigint | string);",
      "export type SymOrStr = string;",
      "export function t9aTag(x: bigint | string): string {",
      "export function t9aPidOk(p: Pid<bigint | string>): boolean {",
      "export function t9aCountRest(a: bigint, ...xs: readonly bigint[]): bigint {",
      "export function t9aStrRest(...ss: readonly string[]): bigint {",
      "export function t9aPlainRest(a: bigint, ...xs: readonly unknown[]): bigint {"
    ),
    _no(", _rest")
  );
}

/// Assert the Rust view renders unions as a commented `AlienVal`, typed actors as `Pid<M>`, and typed
/// `&rest` as an owned `Vec<T>` tail.
[[nodiscard]] AlVal xar_st_t9a_rs_ok(auto rs) {
  return xar_has_all(
    rs,
    "pub type IntOrStr = AlienVal<(i64, String)>;",
    "pub type IntWorker = Pid<i64>;",
    "pub type OrFirst<A> = AlienVal<(A, i64)>;",
    "pub type PidOf<A> = Pid<A>;",
    "pub type UnionList = Vec<AlienVal<(i64, String)>>;",
    "pub type SymOrStr = AlienVal<(Symbol, String)>;",
    "pub fn t9a_pid_ok(p: Pid<AlienVal<(i64, String)>>) -> bool {",
    "pub fn t9a_count_rest(a: i64, xs: Vec<i64>) -> i64 {",
    "pub fn t9a_str_rest(ss: Vec<String>) -> i64 {"
  );
}

/// Assert the Go view documents unions in an `any` comment, instantiates the generic `AlPid[M]`
/// handle, and emits native `xs ...T` variadics.
[[nodiscard]] AlVal xar_st_t9a_go_ok(auto go_out) {
  return xar_st_m_chk(
    go_out,
    _has(
      "type AlPid[M any] any",
      "type IntOrStr = any /* int64 | string */",
      "type IntWorker = AlPid[int64]",
      "type OrFirst[A any] = any /* A | int64 */",
      "type PidOf[A any] = AlPid[A]",
      "type UnionList = []any /* int64 | string */",
      "type SymOrStr = any /* AlSym | string */",
      "func t9aPidOk(p AlPid[any /* int64 | string */]) bool {",
      "func t9aCountRest(a int64, xs ...int64) int64 {",
      "func t9aStrRest(ss ...string) int64 {",
      "func t9aPlainRest(a int64, xs ...any) int64 {"
    ),
    _no("type AlPid any")
  );
}

/// Assert the Erlang view emits real `-type` attributes for unions, erases the message type of
/// `(pid M)` to `pid()`, and packs a variadic tail into the single list argument its arity declares.
[[nodiscard]] AlVal xar_st_t9a_erl_ok(auto erl_out) {
  return xar_st_m_chk(
    erl_out,
    _has(
      "-type intorstr() :: integer() | string().",
      "-type intworker() :: pid().",
      "-type orfirst(A) :: A | integer().",
      "-type pidof(_A) :: pid().",
      "-type unionlist() :: list(integer() | string()).",
      "-type unionfn() :: fun((integer() | string()) -> integer() | string()).",
      "-type symorstr() :: atom() | string().",
      "t9a_count_rest/2",
      "t9a_str_rest/1",
      "% -spec t9a_count_rest(integer(), list(integer())) -> integer().",
      "% -spec t9a_echo_pid(pid()) -> pid().",
      "t9a_count_rest(1, [2, 3, 4])",
      "t9a_str_rest([\"a\", \"b\"])",
      "t9a_plain_rest(5, [7, 8])"
    ),
    _no("pid(integer())", "%% -type intorstr")
  );
}

/// Extra Alien source pinning the two Wave-T9A spellings the shared fixture never reaches in the
/// C++20 view: the untyped `pid` handle (`AlPid<>`) and a nested union, which flattens into one
/// comment because C++ block comments do not nest.
[[nodiscard]] AlVal xar_st_t9a_cpp_extra_src() {
  return al_cat("(type AnyWorker pid)\n", "(type Nested (or i64 (or str bool)))\n", "(def t9a-cpp-any-pid ((p pid)) -> pid p)\n", "(def t9a-cpp-nested ((x (or i64 (or str bool)))) -> (or i64 (or str bool)) x)\n");
}

/// Assert the C++20 view spells closed unions as an `AlVal` value plus an alternatives comment,
/// typed actors as the generic `AlPid<M>` handle, and a typed `&rest` tail as one
/// `const std::vector<T>&` parameter the call site fills with a braced list.
[[nodiscard]] AlVal xar_st_t9a_cpp_ok(auto cpp_out, auto cpp_x) {
  return al_and(
    xar_st_m_chk(
      cpp_out,
      _has(
        "template <typename M = void>\nstruct AlPid {",
        "using IntOrStr = AlVal /* int64_t | std::string */;",
        "using IntWorker = AlPid<int64_t>;",
        "template <typename A = AlVal>\nusing OrFirst = AlVal /* A | int64_t */;",
        "template <typename A = AlVal>\nusing PidOf = AlPid<A>;",
        "using UnionList = std::vector<AlVal /* int64_t | std::string */>;",
        "using UnionFn = std::function<AlVal /* int64_t | std::string */(AlVal /* int64_t | std::string */)>;",
        "using SymOrStr = AlVal /* AlSym | std::string */;",
        "[[nodiscard]] std::string t9a_tag(AlVal /* int64_t | std::string */ x) {",
        "[[nodiscard]] AlPid<int64_t> t9a_echo_pid(AlPid<int64_t> p) {",
        "[[nodiscard]] bool t9a_pid_ok(AlPid<AlVal /* int64_t | std::string */> p) {",
        "al_is_pid(p)",
        "[[nodiscard]] int64_t t9a_count_rest(int64_t a, const std::vector<int64_t>& xs) {",
        "[[nodiscard]] int64_t t9a_str_rest(const std::vector<std::string>& ss) {",
        "[[nodiscard]] int64_t t9a_plain_rest(int64_t a, const std::vector<AlVal>& xs) {",
        "t9a_count_rest(int64_t{1}, {int64_t{2}, int64_t{3}, int64_t{4}})",
        "t9a_str_rest({\"a\", \"b\"})",
        "t9a_plain_rest(int64_t{5}, {int64_t{7}, int64_t{8}})"
      ),
      _no("Or<", ", _rest", "using AlPid = int64_t;")
    ),
    [&]() -> AlVal {
      return xar_has_all(
        cpp_x,
        "using AnyWorker = AlPid<>;",
        "using Nested = AlVal /* int64_t | std::string | bool */;",
        "[[nodiscard]] AlPid<> t9a_cpp_any_pid(AlPid<> p) {"
      );
    }
  );
}

/// Assert both compact rewriters round-trip every Wave-T9A form verbatim and still re-read as Alien.
[[nodiscard]] AlVal xar_st_t9a_cmp_ok(auto cmp_src, auto cmp_ast) {
  return al_and(
    (!al_is_null(al_head(xar_parse_lisp(cmp_src)))),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(al_head(xar_parse_lisp(cmp_ast)))),
        [&]() -> AlVal {
          return al_and(
            xar_has_all(
              cmp_src,
              "(type IntOrStr (or i64 str))",
              "(type IntWorker (pid i64))",
              "(type (OrFirst a) (or a i64))",
              "(def t9a-pid-ok ((p (pid (or i64 str)))) -> bool",
              "&rest (xs (list i64))",
              "(def t9a-str-rest (&rest (ss (list str))) -> i64",
              "(def t9a-plain-rest ((a i64) &rest xs) -> i64"
            ),
            [&]() -> AlVal {
              return xar_has_all(
                cmp_ast,
                "(type intorstr (or i64 str))",
                "(type intworker (pid i64))",
                "(type (orfirst a) (or a i64))",
                "&rest (xs (list i64))",
                "(def t9a-str-rest (&rest (ss (list str))) -> i64",
                "(def t9a-plain-rest ((a i64) &rest xs) -> i64"
              );
            }
          );
        }
      );
    }
  );
}

/// Check Wave-T9A closed unions, typed actor handles and variadics across the render targets.
/// Validate with host tools and confirm compact round-trip and Python/JS results.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_t9a_types_all_langs(auto td) {
  const auto src = xar_st_t9a_src();
  const auto rs_src = xar_st_t9a_rs_src();
  const auto cx_src = xar_st_t9a_cpp_extra_src();
  const auto pres = xar_parse_lisp(src);
  const auto rs_pres = xar_parse_lisp(rs_src);
  const auto cx_pres = xar_parse_lisp(cx_src);
  if (al_is_null(al_head(pres)) || al_is_null(al_head(rs_pres)) || al_is_null(al_head(cx_pres))) {
    return xar_st_report(
      "t9a-types-all-langs",
      nullptr,
      "parse error in t9a-types-all-langs fixtures"
    );
  } else {
    const auto forms = al_tail(pres);
    const auto rs_forms = al_tail(rs_pres);
    const auto cx_forms = al_tail(cx_pres);
    return xar_st_m_render_src(
      src,
      forms,
      py("py")(js("js"), ts("ts"), rs("rust"), go_out(al_sym(":go")), erl_out("erl"), cmp_src(al_sym(":cmp-src")), cmp_ast(al_sym(":cmp"))),
      [&]() -> AlVal {
        const auto rs_live = xar_st_m_rs(rs_src, rs_forms, "rust", nullptr);
        const auto cpp_out = xar_st_m_rs(src, forms, "cpp", nullptr);
        const auto cpp_x = xar_st_m_rs(cx_src, cx_forms, "cpp", nullptr);
        return xar_with_py_js_check(
          td,
          "t9aty",
          py,
          js,
          py_syn_ok,
          py_syn_err,
          js_syn_ok,
          js_syn_err,
          xar_st_m_with_val(
            td,
            (ts_ok(ts_err, "t9a_typing.ts", ts, "ts"))(go_ok(go_err, "t9a_typing.go", go_out, "go"), rs_ok(rs_err, "t9a_typing.rs", al_cat(xar_st_t9a_rs_shim(), rs_live), "rust"), erl_ok(erl_err, "alien_mod.erl", erl_out, "erl"), cpp_ok(cpp_err, "t9a_cpp.cpp", cpp_out, "cpp"), cppx_ok(cppx_err, "t9a_cpp_x.cpp", cpp_x, "cpp")),
            [&]() -> AlVal {
              const auto nodeb = xar_which_cached("node", td);
              const auto [js_run, js_det] = xar_exec_expect(
                "node",
                nodeb,
                al_list(nodeb, "-"),
                al_cat(js, "\n", xar_st_t9a_js_tail()),
                "19",
                "t9a-types node",
                al_cat(td, "/x")
              );
              const auto py_run = xar_st_run_py(td, "t9a-types python", py, xar_st_t9a_py_tail(), "19");
              const auto py_chk = xar_st_t9a_py_ok(py);
              const auto js_chk = xar_st_t9a_js_ok(js);
              const auto ts_chk = xar_st_t9a_ts_ok(ts);
              const auto rs_chk = al_and(
                xar_st_t9a_rs_ok(rs),
                [&]() -> AlVal {
                  return xar_has_all(
                    rs_live,
                    "pub type Nested = AlienVal<(i64, String, bool)>;",
                    "pub fn t9a_rs_union(x: AlienVal<(i64, String)>) -> AlienVal<(i64, String)> {",
                    "pub fn t9a_rs_pid(p: Pid<i64>) -> Pid<i64> {",
                    "pub fn t9a_rs_rest(a: i64, xs: Vec<i64>) -> i64 {",
                    "(t9a_rs_rest(1, vec![2, 3, 4]) + t9a_rs_rest(5, vec![]))"
                  );
                }
              );
              const auto go_chk = xar_st_t9a_go_ok(go_out);
              const auto erl_chk = xar_st_t9a_erl_ok(erl_out);
              const auto cmp_ok = xar_st_t9a_cmp_ok(cmp_src, cmp_ast);
              const auto cpp_chk = xar_st_t9a_cpp_ok(cpp_out, cpp_x);
              const auto ok = al_and(
                py_syn_ok,
                [&]() -> AlVal {
                  return al_and(
                    js_syn_ok,
                    [&]() -> AlVal {
                      return al_and(
                        ts_ok,
                        [&]() -> AlVal {
                          return al_and(
                            go_ok,
                            [&]() -> AlVal {
                              return al_and(
                                rs_ok,
                                [&]() -> AlVal {
                                  return al_and(
                                    erl_ok,
                                    [&]() -> AlVal {
                                      return al_and(
                                        cpp_ok,
                                        [&]() -> AlVal {
                                          return al_and(
                                            cppx_ok,
                                            [&]() -> AlVal {
                                              return al_and(
                                                py_run,
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    js_run,
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        py_chk,
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            js_chk,
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                ts_chk,
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    rs_chk,
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        go_chk,
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            erl_chk,
                                                                            [&]() -> AlVal {
                                                                              return al_and(cpp_chk, [&]() -> AlVal { return cmp_ok; });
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
                    }
                  );
                }
              );
              return xar_st_report(
                "t9a-types-all-langs",
                ok,
                [&]() -> AlVal {
                  if (al_truthy(ok)) {
                    return al_cat("closed unions, typed (pid M) actors and typed &rest across all 8 targets + py/js run=19 + TS/rustc/gofmt/erlc/g++ -std=c++20 + compact ok", xar_live_skip_note(js_det, ""));
                  } else {
                    return al_cat(xar_st_m_okstrs(
                      "py-syn"(py_syn_ok, py_syn_err),
                      "js-syn"(js_syn_ok, js_syn_err),
                      "ts"(ts_ok, ts_err),
                      "go"(go_ok, go_err),
                      "rs"(rs_ok, rs_err),
                      "erl"(erl_ok, erl_err),
                      "cpp"(cpp_ok, cpp_err),
                      "cppx"(cppx_ok, cppx_err)
                    ), " py-run=", xar_st_m_tf(py_run), " js-run=", al_if(al_truthy(js_run), [&]() { return "t"; }, [&]() { return al_cat("nil(", js_det, ")"); }), xar_st_m_flags(
                      "py"(py_chk),
                      "js"(js_chk),
                      "ts-c"(ts_chk),
                      "rs-c"(rs_chk),
                      "go-c"(go_chk),
                      "erl-c"(erl_chk),
                      "cpp-c"(cpp_chk),
                      "cmp"(cmp_ok)
                    ));
                  }
                }()
              );
            }()
          )
        );
      }()
    );
  }
}

/// Write one rendered C++20 test program to a temporary `.cpp` file, syntax-check via `g++ -std=c++20 -fsyntax-only`, and unlink it.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_cpp_check_one(auto td, auto stem, auto src_cpp) {
  return xar_st_m_with_val(
    td,
    (ok(err, al_cat(stem, ".cpp"), src_cpp, "cpp"))(),
    al_values(ok, err)
  );
}

/// Self-test verifying the C++20 renderer across `cpp`/`c++`/`cxx` aliases, namespaces, structs, `std::variant` ADTs,
/// `std::optional`, `std::get_if` matching, infix/bitwise ops, `sexp(...)` GPU AST literals, docblocks, and `g++ -std=c++20`.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_cpp(auto td) {
  const auto norm_ok = (al_equal(xar_norm_lang("cpp"), "cpp") &&
    al_equal(xar_norm_lang("c++"), "cpp") &&
    al_equal(xar_norm_lang("cxx"), "cpp") &&
    al_equal(xar_norm_lang("C++"), "cpp"));
  const auto rich_src = al_cat(";;; ============================================================================\n", ";;; Section 1: Banner comment should NOT attach as docblock\n", ";;; ============================================================================\n", "(def no-banner-doc ((x i64)) -> i64 x)\n\n", ";; Detached comment before blank line.\n\n", "(def detached-doc ((x i64)) -> i64 x)\n\n", ";; Core GPU and ADT module.\n", "(module adt.core\n", "  ;; Generic option sum type.\n", "  (data (Option a) (None) (Some (val a)))\n", "  ;; Recursive integer list.\n", "  (data IntList (Nil) (Cons (head i64) (tail IntList)))\n", "  ;; Shape ADT via deftype.\n", "  (deftype Shape (Circle (r f64)) (Rect (w f64) (h f64)))\n", "  ;; Boxed value struct.\n", "  (struct (Box a) (val a))\n", "  ;; Self-recursive node struct.\n", "  (defstruct Node (id i64) (next Node))\n", "  ;; Unwraps positive option values.\n", "  ;; Falls back when None or non-positive.\n", "  (def unwrap-pos ((opt (Option i64)) (fb i64 (>= fb 0))) -> (i64 (>= result 0))\n", "    (decreases fb)\n", "    (match opt\n", "      (None fb)\n", "      ((Some v) :when (> v 0) v)\n", "      ((Some _) fb)))\n", "  ;; Optional lookup returning (? i64).\n", "  (def safe-div ((a i64) (b i64)) -> (? i64)\n", "    (if (= b 0) nil (/ a b)))\n", "  ;; Bitwise and arithmetic helper.\n", "  (def bit-mix ((a i64) (b i64)) -> i64\n", "    (let* ((lo (fxand a 255))\n", "           (hi (fxshl (fxor b 1) 4))\n", "           (sh (fxshr hi 2))\n", "           (xr (fxxor lo sh)))\n", "      (+ (mod xr 97) (- a b))))\n", "  ;; Computes grid dimensions as typed vector.\n", "  (def launch-grid ((n i64) (bs i64)) -> (list i64)\n", "    (list (/ (+ n (- bs 1)) bs) 1 1))\n", "  ;; Pure macro inside module.\n", "  (defmacro when-ok (c &rest body)\n", "    `(if ,c (progn ,@body) nil)))\n\n", "(import adt.core :as adt)\n\n", ";; Mutual recursion forward-declaration test.\n", "(def is-even ((n i64)) -> bool (if (= n 0) t (is-odd (- n 1))))\n", "(def is-odd ((n i64)) -> bool (if (= n 0) nil (is-even (- n 1))))\n\n", ";; Keyword mangling + effects + lambda + quoted GPU kernel AST.\n", "(def foo-bar ((class i64) (template i64) (operator i64) (and i64)) -> i64 !io\n", "  (let ((f (lambda (x) (+ x 1))))\n", "    (progn\n", "      (print (str (funcall f class)))\n", "      (+ class template operator and))))\n", "(def foo_bar (x) x)\n", "(def gpu-kernel-ast () -> any\n", "  '(def-kernel axpy\n", "     ((alpha f32) (x (slice f32 global)) (out (slice f32 global mut)) (n i32))\n", "     (:block (32 1 1))\n", "     (let ((idx i64 (tid-x)))\n", "       (if (< idx (cast i64 n))\n", "         (put! out idx (* alpha (at x idx)))))))\n", ";; Global entrypoint renamed safely away from C++ int ::main.\n", "(def main () -> i64\n", "  (let* (((opt (adt/Option i64)) (adt/Some (adt/box-val (adt/make-box 42))))\n", "         ((v i64) (adt/unwrap-pos opt 0))\n", "         (d (adt/safe-div v 2))\n", "         (raw \"a\\nb\\t\\\"", al_bytes_byte(int64_t{255}), al_bytes_byte(int64_t{128}), "ok\")\n", "         (ast (gpu-kernel-ast)))\n", "    (if (and (is-even 4) (!= v 0) (not (null d)) (not (null raw)) (not (null ast)))\n", "      (+ v (adt/bit-mix 10 3))\n", "      0)))\n");
  const auto pres1 = xar_parse_lisp(xar_st_synthetic_src());
  const auto pres2 = xar_parse_lisp(rich_src);
  if (al_is_null(al_head(pres1)) || al_is_null(al_head(pres2))) {
    return xar_st_report("cpp-renderer", nullptr, "failed to parse cpp self-test sources");
  } else {
    const auto cpp_syn = xar_st_m_r(al_tail(pres1), "cpp", true);
    return xar_st_m_render_src(
      rich_src,
      al_tail(pres2),
      cpp_rich("cpp")(cpp_rich_ann("cpp", true)),
      [&]() -> AlVal {
        const auto [ok1, err1] = xar_st_cpp_check_one(td, "cpp_syn", cpp_syn);
        const auto [ok2, err2] = xar_st_cpp_check_one(td, "cpp_rich", cpp_rich);
        const auto [ok3, err3] = xar_st_cpp_check_one(td, "cpp_rich_ann", cpp_rich_ann);
        const auto syn_chk = xar_has_all(
          cpp_syn,
          "// [Alien pure view (cpp)",
          "#include <cstdint>",
          "#include <variant>",
          "#include <optional>",
          "// Alien: ",
          "struct Pt {",
          "make_pt(",
          "switch (al_int(",
          "al_sym("
        );
        const auto rich_chk = xar_st_m_chk(
          cpp_rich,
          _has(
            "namespace adt::core {",
            "}  // namespace adt::core",
            "template <typename A = AlVal>\nstruct None {};",
            "template <typename A = AlVal>\nstruct Some {",
            "using Option = std::variant<None<A>, Some<A>>;",
            "using IntList = std::variant<Nil, Cons>;",
            "AlBox<IntList> tail;",
            "using Shape = std::variant<Circle, Rect>;",
            "AlBox<Node> next;",
            "std::optional<int64_t> safe_div(",
            "return std::nullopt;",
            "std::vector<int64_t> launch_grid(",
            "std::get_if<None<int64_t>>(&",
            "std::get_if<Some<int64_t>>(&",
            "// effects: !io",
            "[[nodiscard]] bool is_odd(int64_t n);",
            "class_",
            "template_",
            "operator_",
            "and_",
            "foo_bar(",
            "foo_bar_2(",
            "sexp(",
            "al_sym(\"def-kernel\")",
            "[=](auto x)",
            "int64_t main_()",
            "\\377\\200",
            "const auto ",
            "const int64_t "
          ),
          _no("/// Section 1:", "/// Detached comment")
        );
        const auto doc_chk = xar_has_all(
          cpp_rich,
          "/// Core GPU and ADT module.\nnamespace adt::core {",
          "/// Generic option sum type.\ntemplate <typename A = AlVal>\nstruct None",
          "/// Boxed value struct.\ntemplate <typename A = AlVal>\nstruct Box",
          "/// Unwraps positive option values.\n/// Falls back when None or non-positive.\n[[nodiscard]] int64_t unwrap_pos("
        );
        const auto ann_chk = xar_str_contains_p(cpp_rich_ann, "// Alien: ");
        const auto all_ok = al_and(
          norm_ok,
          [&]() -> AlVal {
            return al_and(
              ok1,
              [&]() -> AlVal {
                return al_and(
                  ok2,
                  [&]() -> AlVal {
                    return al_and(
                      ok3,
                      [&]() -> AlVal {
                        return al_and(
                          syn_chk,
                          [&]() -> AlVal {
                            return al_and(
                              rich_chk,
                              [&]() -> AlVal {
                                return al_and(doc_chk, [&]() -> AlVal { return ann_chk; });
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
        return xar_st_report(
          "cpp-renderer",
          all_ok,
          [&]() -> AlVal {
            if (al_truthy(all_ok)) {
              return al_cat("g++ -std=c++20=", xar_st_m_tf(ok1), "/", xar_st_m_tf(ok2), "/", xar_st_m_tf(ok3), ", cpp/c++/cxx norm, namespace/variant/optional/get_if/sexp/docblocks ok");
            } else {
              return al_cat("norm=", xar_st_m_tf(norm_ok), xar_st_m_flags(
                "ok1"(ok1),
                "ok2"(ok2),
                "ok3"(ok3),
                "syn"(syn_chk),
                "rich"(rich_chk),
                "doc"(doc_chk),
                "ann"(ann_chk)
              ), " e1=", err1, " e2=", err2, " e3=", err3);
            }
          }()
        );
      }()
    );
  }
}

/// Alien source pinning the Wave-T9A renderer fixes: a type alias on a `&rest` binder (H14), narrowed
/// closed-union and nullable returns (H15), `&rest` lambdas packed at their call sites (H16), and
/// `(or T nil)` / `(or nil T)` canonicalized to the nullable wrapper (H17).
[[nodiscard]] AlVal xar_st_t9a_fix_src() {
  return al_cat("(type T9afIds (list i64))\n", "(type T9afNullI (or i64 nil))\n", "(type T9afScalar (or i64 str))\n", "(def t9af-head-alias ((a i64) &rest (xs T9afIds)) -> i64 (fx+ a (len xs)))\n", "(def t9af-or-nil ((x (or i64 nil))) -> i64 (if (null x) 0 x))\n", "(def t9af-nil-or ((x (or nil str))) -> i64 (if (null x) 0 (string-length x)))\n", "(def t9af-alias-nil ((x T9afNullI)) -> i64 (if (null x) 7 x))\n", "(def t9af-narrow ((x (or i64 str))) -> i64 (if (stringp x) (string-length x) x))\n", "(def t9af-alias-narrow ((x T9afScalar)) -> i64 (if (numberp x) x 0))\n", "(def t9af-opt-union ((x (? (or i64 str)))) -> i64\n", "  (cond ((null x) -1) ((stringp x) (string-length x)) (t x)))\n", "(def t9af-lam ((n i64)) -> i64\n", "  (let ((f (lambda ((a i64) &rest (zs (list i64))) -> i64 (fx+ a (len zs)))))\n", "    (fx+ (funcall f n 1 2 3)\n", "         (funcall (lambda ((a i64) &rest (ws (list i64))) -> i64 (fx+ a (len ws))) n 4 5))))\n", "(def t9af-demo () -> i64\n", "  (let* ((v1 (t9af-head-alias 1 2 3))\n", "         (v2 (t9af-or-nil 4))\n", "         (v3 (t9af-nil-or \"ab\"))\n", "         (v4 (t9af-alias-nil 7))\n", "         (v5 (t9af-narrow 9))\n", "         (v6 (t9af-alias-narrow 5))\n", "         (v7 (t9af-opt-union 8))\n", "         (v8 (t9af-opt-union nil))\n", "         (v9 (t9af-lam 1)))\n", "    (fx+ v1 (fx+ v2 (fx+ v3 (fx+ v4 (fx+ v5 (fx+ v6 (fx+ v7 (fx+ v8 v9))))))))))\n");
}

/// Self-contained Wave-T9A fix source whose Rust view type-checks under `rustc` on its own: aliased
/// and plain `&rest` tails, nullable unions in both member orders, and packed `&rest` lambda calls.
[[nodiscard]] AlVal xar_st_t9a_fix_rs_src() {
  return al_cat("(type T9afRsIds (list i64))\n", "(def t9af-rs-rest ((a i64) &rest (xs T9afRsIds)) -> i64 a)\n", "(def t9af-rs-null ((x (or i64 nil))) -> (or nil i64) x)\n", "(def t9af-rs-lam ((n i64)) -> i64\n", "  (let ((f (lambda ((a i64) &rest (zs (list i64))) -> i64 a)))\n", "    (fx+ (funcall f n 1 2 3) (t9af-rs-rest n 4 5))))\n");
}

/// Wave-T9A closed-union regression source (`tests/regress/t9a_or_basic_ok.aln`) whose C++20 view must
/// pass `g++ -std=c++20 -fsyntax-only` with zero errors now that narrowed union returns convert.
[[nodiscard]] AlVal xar_st_t9a_fix_or_src() {
  return al_cat("(type Scalar (or i64 str))\n", "(def wrap-i ((n i64)) -> (or i64 str) n)\n", "(def wrap-s ((s str)) -> (or i64 str) s)\n", "(def size ((x (or i64 str))) -> i64\n", "  (if (stringp x) (string-length x) x))\n", "(def nested ((x (or i64 (or str (or i64 sym))))) -> i64\n", "  (cond ((stringp x) 1) ((symbolp x) 2) (t x)))\n", "(def nullable ((x (? (or i64 str)))) -> i64\n", "  (cond ((null x) -1) ((stringp x) (string-length x)) (t x)))\n", "(def via-alias ((x Scalar)) -> i64\n", "  (if (numberp x) x 0))\n", "(def pick ((n i64)) -> (or i64 str)\n", "  (cond ((> n 0) n) ((equal n 0) \"zero\") (t -1)))\n");
}

/// Python tail defining the narrowing predicates the fix fixture uses before printing the demo total.
[[nodiscard]] AlVal xar_st_t9a_fix_py_tail() {
  return al_cat("def stringp(x): return isinstance(x, str)\n", "def numberp(x): return isinstance(x, int) and not isinstance(x, bool)\n", "print(t9af_demo())\n");
}

/// Node tail defining the same predicates over the BigInt integer model before printing the total.
[[nodiscard]] AlVal xar_st_t9a_fix_js_tail() {
  return al_cat("const stringp = (x) => typeof x === \"string\";\n", "const numberp = (x) => typeof x === \"bigint\";\n", "console.log(String(t9afDemo()));\n");
}

/// Assert the Python view unwraps an aliased `&rest` element type and spells both nil-union orders
/// with `| None` instead of the dynamic `Any` fallback.
[[nodiscard]] AlVal xar_st_t9a_fix_py_ok(auto py) {
  return xar_st_m_chk(
    py,
    _has(
      "type T9afIds = list[int]",
      "type T9afNullI = int | None",
      "def t9af_head_alias(a: int, *xs: int) -> int:",
      "def t9af_or_nil(x: int | None) -> int:",
      "def t9af_nil_or(x: str | None) -> int:",
      "def t9af_opt_union(x: int | str | None) -> int:"
    ),
    _no("T9afIds]", "*xs: T9afIds", "| Any")
  );
}

/// Assert the JSDoc view documents the aliased variadic per element and both nil-union orders as
/// `| null`, never the dynamic `*` / `unknown` fallback.
[[nodiscard]] AlVal xar_st_t9a_fix_js_ok(auto js) {
  return xar_st_m_chk(
    js,
    _has(
      "@typedef {(bigint | null)} T9afNullI",
      "@param {bigint} a @param {...bigint} xs",
      "@param {(bigint | null)} x",
      "@param {(string | null)} x",
      "@param {((bigint | string) | null)} x"
    ),
    _no("...T9afIds")
  );
}

/// Assert the TypeScript view spells the aliased variadic as `...xs: readonly bigint[]` and the
/// nil unions as `T | null`.
[[nodiscard]] AlVal xar_st_t9a_fix_ts_ok(auto ts) {
  return xar_st_m_chk(
    ts,
    _has(
      "export type T9afNullI = bigint | null;",
      "export function t9afHeadAlias(a: bigint, ...xs: readonly bigint[]): bigint {",
      "export function t9afOrNil(x: bigint | null): bigint {",
      "export function t9afNilOr(x: string | null): bigint {"
    ),
    _no("readonly T9afIds[]")
  );
}

/// Assert the Rust view owns the aliased `&rest` tail as `Vec<i64>`, renders both nil-union orders as
/// `Option<T>`, and packs every variadic call (top level, let-bound lambda, inline lambda).
[[nodiscard]] AlVal xar_st_t9a_fix_rs_ok(auto rs, auto rs_live) {
  return al_and(
    xar_st_m_chk(
      rs,
      _has(
        "pub type T9afIds = Vec<i64>;",
        "pub type T9afNullI = Option<i64>;",
        "pub fn t9af_head_alias(a: i64, xs: Vec<i64>) -> i64 {",
        "pub fn t9af_or_nil(x: Option<i64>) -> i64 {",
        "pub fn t9af_nil_or(x: Option<String>) -> i64 {",
        "f(n, vec![1, 2, 3])",
        "})(n, vec![4, 5])"
      ),
      _no("Vec<T9afIds>")
    ),
    [&]() -> AlVal {
      return xar_has_all(
        rs_live,
        "pub fn t9af_rs_rest(a: i64, xs: Vec<i64>) -> i64 {",
        "pub fn t9af_rs_null(x: Option<i64>) -> Option<i64> {",
        "t9af_rs_rest(n, vec![4, 5])"
      );
    }
  );
}

/// Assert the Go view keeps the aliased `&rest` tail as a native `...int64` variadic and renders both
/// nil-union orders as pointer nullables.
[[nodiscard]] AlVal xar_st_t9a_fix_go_ok(auto go_out) {
  return xar_st_m_chk(
    go_out,
    _has(
      "type T9afIds = []int64",
      "type T9afNullI = *int64",
      "func t9afHeadAlias(a int64, xs ...int64) int64 {",
      "func t9afOrNil(x *int64) int64 {",
      "func t9afNilOr(x *string) int64 {"
    ),
    _no("...T9afIds")
  );
}

/// Assert the Erlang view declares the nil unions through its `nil` alternative and packs every
/// `&rest` lambda call into the single list argument the rendered `fun` takes.
[[nodiscard]] AlVal xar_st_t9a_fix_erl_ok(auto erl_out) {
  return xar_has_all(
    erl_out,
    "-type t9afnulli() :: integer() | nil.",
    "t9af_head_alias(1, [2, 3])",
    "F(N, [1, 2, 3])",
    "end)(N, [4, 5])"
  );
}

/// Assert the C++20 view unwraps the aliased `&rest` element type, spells both nil-union orders as
/// `std::optional<T>`, narrows every dynamic return through `al_narrow`, and packs `&rest` lambdas.
[[nodiscard]] AlVal xar_st_t9a_fix_cpp_ok(auto cpp_out) {
  return xar_st_m_chk(
    cpp_out,
    _has(
      "using T9afIds = std::vector<int64_t>;",
      "using T9afNullI = std::optional<int64_t>;",
      "template <typename R, typename T> inline R al_narrow(T&& x) {",
      "[[nodiscard]] int64_t t9af_head_alias(int64_t a, const std::vector<int64_t>& xs) {",
      "[[nodiscard]] int64_t t9af_or_nil(std::optional<int64_t> x) {",
      "[[nodiscard]] int64_t t9af_nil_or(std::optional<std::string> x) {",
      "return al_narrow<int64_t>(x);",
      "f(n, {int64_t{1}, int64_t{2}, int64_t{3}})",
      "})(n, {int64_t{4}, int64_t{5}})"
    ),
    _no("std::vector<T9afIds>")
  );
}

/// Check the Wave-T9A rest-argument, union and nullable fixes across all eight targets.
/// Validate with host tools, covering aliases, narrowed C++20 returns and packed variadic lambdas.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_t9a_fixes(auto td) {
  const auto src = xar_st_t9a_fix_src();
  const auto rs_src = xar_st_t9a_fix_rs_src();
  const auto or_src = xar_st_t9a_fix_or_src();
  const auto pres = xar_parse_lisp(src);
  const auto rs_pres = xar_parse_lisp(rs_src);
  const auto or_pres = xar_parse_lisp(or_src);
  if (al_is_null(al_head(pres)) || al_is_null(al_head(rs_pres)) || al_is_null(al_head(or_pres))) {
    return xar_st_report("t9a-fixes", nullptr, "parse error in t9a-fixes fixtures");
  } else {
    const auto forms = al_tail(pres);
    const auto rs_forms = al_tail(rs_pres);
    const auto or_forms = al_tail(or_pres);
    return xar_st_m_render_src(
      src,
      forms,
      py("py")(js("js"), ts("ts"), rs("rust"), go_out(al_sym(":go")), erl_out("erl"), cpp_out("cpp")),
      [&]() -> AlVal {
        const auto rs_live = xar_st_m_rs(rs_src, rs_forms, "rust", nullptr);
        const auto or_cpp = xar_st_m_rs(or_src, or_forms, "cpp", nullptr);
        const auto cmp_src = xar_st_m_rcmp_src(src, forms, AlMap{});
        return xar_with_py_js_check(
          td,
          "t9afix",
          py,
          js,
          py_syn_ok,
          py_syn_err,
          js_syn_ok,
          js_syn_err,
          xar_st_m_with_val(
            td,
            (ts_ok(ts_err, "t9a_fix.ts", ts, "ts"))(go_ok(go_err, "t9a_fix.go", go_out, "go"), rs_ok(rs_err, "t9a_fix.rs", rs_live, "rust"), erl_ok(erl_err, "alien_mod.erl", erl_out, "erl"), cpp_ok(cpp_err, "t9a_fix_cpp.cpp", cpp_out, "cpp"), orc_ok(orc_err, "t9a_fix_or.cpp", or_cpp, "cpp")),
            [&]() -> AlVal {
              const auto nodeb = xar_which_cached("node", td);
              const auto [js_run, js_det] = xar_exec_expect(
                "node",
                nodeb,
                al_list(nodeb, "-"),
                al_cat(js, "\n", xar_st_t9a_fix_js_tail()),
                "44",
                "t9a-fixes node",
                al_cat(td, "/x")
              );
              const auto py_run = xar_st_run_py(td, "t9a-fixes python", py, xar_st_t9a_fix_py_tail(), "44");
              const auto py_chk = xar_st_t9a_fix_py_ok(py);
              const auto js_chk = xar_st_t9a_fix_js_ok(js);
              const auto ts_chk = xar_st_t9a_fix_ts_ok(ts);
              const auto rs_chk = xar_st_t9a_fix_rs_ok(rs, rs_live);
              const auto go_chk = xar_st_t9a_fix_go_ok(go_out);
              const auto erl_chk = xar_st_t9a_fix_erl_ok(erl_out);
              const auto cpp_chk = xar_st_t9a_fix_cpp_ok(cpp_out);
              const auto cmp_chk = xar_has_all(cmp_src, "(type T9afNullI (or i64 nil))", "((a i64) &rest (xs T9afIds))");
              const auto ok = al_and(
                py_syn_ok,
                [&]() -> AlVal {
                  return al_and(
                    js_syn_ok,
                    [&]() -> AlVal {
                      return al_and(
                        ts_ok,
                        [&]() -> AlVal {
                          return al_and(
                            go_ok,
                            [&]() -> AlVal {
                              return al_and(
                                rs_ok,
                                [&]() -> AlVal {
                                  return al_and(
                                    erl_ok,
                                    [&]() -> AlVal {
                                      return al_and(
                                        cpp_ok,
                                        [&]() -> AlVal {
                                          return al_and(
                                            orc_ok,
                                            [&]() -> AlVal {
                                              return al_and(
                                                py_run,
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    js_run,
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        py_chk,
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            js_chk,
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                ts_chk,
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    rs_chk,
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        go_chk,
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            erl_chk,
                                                                            [&]() -> AlVal {
                                                                              return al_and(cpp_chk, [&]() -> AlVal { return cmp_chk; });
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
                    }
                  );
                }
              );
              return xar_st_report(
                "t9a-fixes",
                ok,
                [&]() -> AlVal {
                  if (al_truthy(ok)) {
                    return al_cat("H14 aliased &rest elements, H15 narrowed union/nullable returns, H16 packed &rest lambdas, H17 (or T nil) nullables across all 8 targets + py/js run=44 + TS/gofmt/rustc/erlc/g++ -std=c++20 (t9a_or_basic_ok too)", xar_live_skip_note(js_det, ""));
                  } else {
                    return al_cat(xar_st_m_okstrs(
                      "py-syn"(py_syn_ok, py_syn_err),
                      "js-syn"(js_syn_ok, js_syn_err),
                      "ts"(ts_ok, ts_err),
                      "go"(go_ok, go_err),
                      "rs"(rs_ok, rs_err),
                      "erl"(erl_ok, erl_err),
                      "cpp"(cpp_ok, cpp_err),
                      "or-cpp"(orc_ok, orc_err)
                    ), " py-run=", xar_st_m_tf(py_run), " js-run=", al_if(al_truthy(js_run), [&]() { return "t"; }, [&]() { return al_cat("nil(", js_det, ")"); }), xar_st_m_flags(
                      "py"(py_chk),
                      "js"(js_chk),
                      "ts-c"(ts_chk),
                      "rs-c"(rs_chk),
                      "go-c"(go_chk),
                      "erl-c"(erl_chk),
                      "cpp-c"(cpp_chk),
                      "cmp"(cmp_chk)
                    ));
                  }
                }()
              );
            }()
          )
        );
      }()
    );
  }
}

/// Build a `depth`-deep nested `(pt-x (pt-x ... p))` Alien expression to verify O(N) rendering (C-C7 regression guard).
[[nodiscard]] AlVal xar_st_cpp_nest_acc(auto depth, auto inner) {
  if (depth <= int64_t{0}) {
    return inner;
  } else {
    return xar_st_cpp_nest_acc(al_fx_sub(depth, int64_t{1}), al_cat("(pt-x ", inner, ")"));
  }
}

/// Build the fixture for forward declarations, generic matches and closure captures.
// local
[[nodiscard]] std::string xar_st_cpp_regress_scope() {
  return al_cat(";; Trailing backslash comment should not splice the next line \\\n", ";; Trailing backslash with spaces \\   \n", "(def after-bs-doc ((x i64)) -> i64 (+ x 1))\n\n", ";; C-C6: Forward references to def, defmacro, struct, data, type, and inferred multi-return.\n", "(def call-fwd ((p LatePair)) -> i64\n", "  (bind (a b) (late-mv (latepair-x p))\n", "    (+ a b (late-mac 3))))\n", "(type LateInt i64)\n", "(struct LatePair (x LateInt) (y LateInt))\n", "(def late-mv (n) (if (> n 0) (values n (+ n 1)) (values 0 0)))\n", "(defmacro late-mac (v) (+ v 10))\n\n", ";; C-C3 & C-H6: Generic ADT whose type params match variant names + nested generic ADT match.\n", "(data (Result ok err) (Ok (val ok)) (Err (err err)))\n", "(data (Option a) (None) (Some (val a)))\n", "(def (result-unwrap-or ok err) ((r (Result ok err)) (d ok)) -> ok\n", "  (match r ((Ok v) v) ((Err _) d)))\n", "(def nested-gen-match ((o (Option (Result i64 str)))) -> i64\n", "  (match o (None -1) ((Some r) (match r ((Ok n) n) ((Err _) -2)))))\n\n", ";; C-C1: Guarded or-pattern with 4 bindings (>120 bytes, must not truncate with ...).\n", "(struct Quad (alpha-field i64) (beta-field i64) (gamma-field i64) (delta-field i64))\n", "(def guarded-or-long ((q Quad)) -> i64\n", "  (match q\n", "    ((or (Quad alpha-field beta-field gamma-field delta-field)\n", "         (Quad delta-field gamma-field beta-field alpha-field))\n", "     :when (> (+ alpha-field beta-field gamma-field delta-field) 10)\n", "     (+ alpha-field beta-field gamma-field delta-field))\n", "    (_ 0)))\n\n", ";; C-C4 & C-C5: Top-level init lambda uses [] and escaping closure captures by value [=].\n", "(defvar top-val (let ((a 20)) (+ a 22)))\n", "(def make-adder ((k i64)) -> (fn (i64) i64)\n", "  (lambda ((x i64)) -> i64 (+ x k)))\n", "(def use-future ((k i64)) (force (future (+ k 5))))\n", "(+ 1 2)\n\n");
}

/// Build arithmetic, recursive-type and escaping regressions for the C++20 fixture.
// local
[[nodiscard]] std::string xar_st_cpp_regress_values(std::string nul_str, std::string bidi_rlo) {
  return al_cat(";; C-H1 & C-H2 + MEDIUM-3: 64-bit literals, floored div/mod, 61-bit fixnum wrap, masked shifts.\n", "(def arith-check () -> i64\n", "  (let* ((big (+ 2000000000 2000000000))\n", "         (sh (fxshl 1 40))\n", "         (d1 (/ -7 2))\n", "         (m1 (mod -7 2))\n", "         (d2 (/ 7 -2))\n", "         (m2 (mod 7 -2))\n", "         (ms1 (fxshl 1 65))\n", "         (ms2 (fxshr -16 66))\n", "         (ms3 (fxshl 1 62))\n", "         (ms4 (fxshl 1 -1))\n", "         (ms5 (fxshl 1 60))\n", "         (ms6 (fxshr -16 -62))\n", "         (wrap-add (fx+ 1152921504606846975 1))\n", "         (wrap-neg (fx- -1152921504606846976))\n", "         (wrap-div (fx/ -1152921504606846976 -1))\n", "         (plain-neg (- -1152921504606846976)))\n", "    (if (and (= big 4000000000) (= sh 1099511627776)\n", "             (= d1 -4) (= m1 1) (= d2 -4) (= m2 -1)\n", "             (= ms1 2) (= ms2 -4) (= ms3 0) (= ms4 0)\n", "             (= ms5 -1152921504606846976) (= ms6 -4)\n", "             (= wrap-add -1152921504606846976)\n", "             (= wrap-neg -1152921504606846976)\n", "             (= wrap-div -1152921504606846976)\n", "             (= plain-neg 1152921504606846976))\n", "      1 0)))\n\n", ";; C-H3: Integer switch on static i64 and dynamic AlVal (non-int must NOT hit case 0).\n", "(def case-i64 ((k i64)) -> i64\n", "  (case k (0 100) (2 200) (else 300)))\n", "(def case-dyn (k) -> i64\n", "  (case k (0 100) (2 200) (else 300)))\n\n", ";; C-H4: Empty string and empty map are truthy; only nil/false are falsy.\n", "(def truthy-check () -> i64\n", "  (if (and (not (null \"\")) (not (null (map))) (not (null 0))\n", "           (null nil) (= (if \"\" 1 0) 1) (= (if (map) 1 0) 1))\n", "    1 0))\n\n", ";; C-H5: Recursive struct (AlBox + ->), recursive ADT, and forward sibling struct.\n", "(struct Chain (id i64) (next Chain))\n", "(data IList (INil) (ICons (hd i64) (tl IList)))\n", "(struct Outer (in Inner))\n", "(struct Inner (v i64))\n", "(def sum-ilist ((xs IList)) -> i64\n", "  (match xs (INil 0) ((ICons h tl) (+ h (sum-ilist tl)))))\n", "(def chain-second ((c Chain)) -> i64 (chain-id (chain-next c)))\n", "(def outer-val ((o Outer)) -> i64 (inner-v (outer-in o)))\n\n", ";; C-H7: Keyword symbols in expressions and match arms.\n", "(def kw-check ((k sym)) -> i64\n", "  (match k (:code 10) (:ok 20) (_ 0)))\n", "(def kw-val () -> sym :code)\n\n", ";; C-H8: Slash defs, C macros, qualified preds, shadowed top-level dedup.\n", "(module submod\n", "  (data Leaf (MkLeaf (x i64)))\n", "  (def val () -> i64 5))\n", "(def |submod/extra| () -> i64 9)\n", "(def macro-names ((errno i64) (NULL i64) (EOF i64) (stdin i64) (SIZE_MAX i64)) -> i64\n", "  (+ errno NULL EOF stdin SIZE_MAX))\n", "(def check-sub-pred (x) -> bool (submod/mkleaf-p x))\n", "(def dup-fn () -> i64 1)\n", "(def dup-fn () -> i64 2)\n\n", ";; C-H9 & C-M1..C-M4: Empty data, 1-var bind, mutable nil/bind/match, (or) bool, al_eq match, NUL/?\?/bidi, single-eval cmp.\n", "(data Empty)\n", "(def nil-ens () -> (? i64) (ensures (null result)) nil)\n", "(def noreturn-check ((b bool)) -> i64 !io\n", "  (if b (return-val 1) (if nil (error \"boom\") 42)))\n", "(def mut-checks () -> i64\n", "  (let ((x nil) (calls 0))\n", "    (setq x 7)\n", "    (bind (b1) 35\n", "      (setq b1 (+ b1 1))\n", "      (let* ((mres (let ((orig 10))\n", "                     (match orig (v (setq orig 99) (setq v (+ v 1)) v))))\n", "             (or-res (if (or) 1 2))\n", "             (eq-res (match \"hi\" (0 1) (\"hi\" 2) (_ 3)))\n", "             (cmp-ok (< 0 (progn (setq calls (+ calls 1)) 5) 10))\n", "             (nul-s \"", nul_str, "\")\n", "             (tri-s \"?\?=?\?/\")\n", "             (bidi-s \"x", bidi_rlo, "y\"))\n", "        (if (and (= x 7) (= b1 36) (= mres 11) (= or-res 2) (= eq-res 2)\n", "                 cmp-ok (= calls 1) (= (len nul-s) 3) (= (byte nul-s 2) 98)\n", "                 (= (len tri-s) 6) (> (len bidi-s) 2))\n", "          1 0)))))\n\n");
}

/// Build the remaining C++20 fixture for conversions, recursive variants and mixed returns.
// local
[[nodiscard]] std::string xar_st_cpp_regress_interop() {
  return al_cat(";; Opus audit HIGH-1..2 & MEDIUM-1..4 regressions.\n", ";; HIGH-1: equal/eq with nil and strings must not trigger -Wnonnull or SEGV in string_view(nullptr).\n", "(def nil-eq-check ((s str)) -> i64\n", "  (if (and (equal nil nil) (not (equal s nil)) (not (equal nil s))\n", "           (eq nil nil) (not (eq s nil)) (not (eq nil s)))\n", "    1 0))\n", ";; HIGH-2: ternary with dynamic AlVal vs int64_t must not be ambiguous.\n", "(def dyn-id (x) x)\n", "(def tern-alval ((n i64)) -> i64\n", "  (let* ((y (dyn-id n))\n", "         (z (if (= y 0) 7 y)))\n", "    z))\n", ";; MEDIUM-1: module calling later top-level helper + top-level struct referencing later module type.\n", "(module mod-top-fwd\n", "  (def call-late ((x i64)) -> i64 (late-top-helper x)))\n", "(def pre-mod-fn ((x i64)) -> i64 (+ x 1))\n", "(module mod-mid-ty\n", "  (struct MidInner (v i64))\n", "  (def mk-mid ((x i64)) -> MidInner (make-midinner x)))\n", "(struct UsesMid (in mod-mid-ty/MidInner))\n", "(def late-top-helper ((x i64)) -> i64 (+ x 100))\n", "(def read-uses-mid ((u UsesMid)) -> i64 (mod-mid-ty/midinner-v (usesmid-in u)))\n", ";; MEDIUM-2: 1-var bind from tuple/multi-value extracts std::get<0>.\n", "(def two-vals () (values 1 2))\n", "(def bind-one-mv () -> i64\n", "  (bind (a) (two-vals)\n", "    (bind (b) (values 10 20)\n", "      (+ a b))))\n", ";; MEDIUM-4: concrete & generic recursive binary trees with recursive first field + 1-field nested variant.\n", "(data T2 (L2) (N2 (l T2) (v i64) (r T2)))\n", "(def build2 ((n i64)) -> T2\n", "  (if (<= n 0) (L2) (N2 (build2 (- n 1)) n (L2))))\n", "(def sum2 ((t T2)) -> i64\n", "  (match t ((L2) 0) ((N2 l v r) (+ (sum2 l) v (sum2 r)))))\n", "(data (Tree a) (TLeaf) (TBranch (l (Tree a)) (v a) (r (Tree a))))\n", "(def build-tree ((n i64)) -> (Tree i64)\n", "  (if (<= n 0) (TLeaf) (TBranch (build-tree (- n 1)) n (TLeaf))))\n", "(def (sum-tree a) ((t (Tree a))) -> i64\n", "  (match t ((TLeaf) 0) ((TBranch l v r) (+ (sum-tree l) (int v) (sum-tree r)))))\n", "(data Expr (Lit (n i64)) (Neg (inner Expr)))\n", "(def eval-expr ((e Expr)) -> i64\n", "  (match e ((Lit n) n) ((Neg inner) (- (eval-expr inner)))))\n", "(def double-neg () -> i64 (eval-expr (Neg (Neg (Lit 42)))))\n", ";; R12 AlVal multi-value mixed if + len on AlVal holding std::string.\n", "(def mv-mixed-if ((c bool)) -> i64\n", "  (bind (a) (if c (values 10 20) 30) a))\n", "(def mv-mixed-if-str ((c bool)) -> i64\n", "  (bind (a) (if c (values \"hello\" 20) \"yo\") (len a)))\n", "(def mv-mixed-if-het ((c bool)) -> i64\n", "  (bind (a) (if c (values (dyn-id \"hello\") 20) \"yo\") (len a)))\n", "(def len-alval-str ((s str)) -> i64\n", "  (let ((z (dyn-id s))) (len z)))\n", "(def len-alval-vec () -> i64\n", "  (let ((z (dyn-id (vec 1 2 3)))) (len z)))\n", "(def len-alval-map () -> i64\n", "  (let ((z (dyn-id (map \"a\" 1 \"b\" 2)))) (len z)))\n", "(def equal-nan-f () -> bool\n", "  (let ((n (f64/ 0.0 0.0))) (equal n n)))\n", "(def ret-mv-single () -> i64 (values 77 88))\n", "(def packed-tup () -> (tuple i64 i64) (vec 7 8))\n", "(def hide-val (x) x)\n", "(def check-tup-not-int () -> bool (eq (hide-val (packed-tup)) 7))\n");
}

/// Build the C++20 driver that executes the fixture and checks each expected result.
// local
[[nodiscard]] std::string xar_st_cpp_regress_driver() {
  return al_cat("\n#include <cstdio>\n", "int main() {\n", "  int ok = 1;\n", "  ok &= (after_bs_doc(41) == 42);\n", "  ok &= (call_fwd(make_latepair(5, 0)) == 24);\n", "  ok &= (result_unwrap_or(Result<int64_t, std::string>(Ok<int64_t, std::string>{42}), int64_t{0}) == 42);\n", "  ok &= (nested_gen_match(Option<Result<int64_t, std::string>>(Some<Result<int64_t, std::string>>{Ok<int64_t, std::string>{77}})) == 77);\n", "  ok &= (guarded_or_long(make_quad(1, 2, 3, 5)) == 11);\n", "  ok &= (guarded_or_long(make_quad(1, 1, 1, 1)) == 0);\n", "  ok &= (al_int(top_val) == 42);\n", "  auto add30 = make_adder(30);\n", "  ok &= (add30(12) == 42);\n", "  ok &= (al_int(use_future(37)) == 42);\n", "  ok &= (arith_check() == 1);\n", "  ok &= (case_i64(0) == 100 && case_i64(2) == 200 && case_i64(9) == 300);\n", "  ok &= (case_dyn(int64_t{2}) == 200 && case_dyn(AlVal(int64_t{2})) == 200 && case_dyn(AlVal(\"hi\")) == 300 && case_dyn(AlVal(nullptr)) == 300);\n", "  ok &= (truthy_check() == 1);\n", "  ok &= (chain_second(make_chain(10, make_chain(20, nullptr))) == 20);\n", "  ok &= (sum_ilist(ICons{10, ICons{32, INil{}}}) == 42);\n", "  ok &= (outer_val(make_outer(make_inner(88))) == 88);\n", "  ok &= (kw_check(kw_val()) == 10 && kw_check(al_sym(\":ok\")) == 20);\n", "  ok &= (submod_div_extra() == 9 && submod::val() == 5);\n", "  ok &= (macro_names(1, 2, 3, 4, 5) == 15);\n", "  ok &= (check_sub_pred(submod::MkLeaf{3}) && !check_sub_pred(int64_t{3}));\n", "  ok &= (dup_fn() == 2);\n", "  Empty e_val{}; (void)e_val;\n", "  ok &= (!nil_ens().has_value());\n", "  ok &= (mut_checks() == 1);\n", "  ok &= (nil_eq_check(\"hi\") == 1);\n", "  ok &= (tern_alval(0) == 7 && tern_alval(5) == 5);\n", "  ok &= (mod_top_fwd::call_late(5) == 105 && pre_mod_fn(41) == 42 && read_uses_mid(make_usesmid(mod_mid_ty::mk_mid(33))) == 33);\n", "  ok &= (bind_one_mv() == 11);\n", "  ok &= (sum2(build2(4)) == 10 && sum_tree(build_tree(4)) == 10 && double_neg() == 42);\n", "  ok &= (mv_mixed_if(true) == 10 && mv_mixed_if(false) == 30);\n", "  ok &= (mv_mixed_if_str(true) == 5 && mv_mixed_if_str(false) == 2);\n", "  ok &= (mv_mixed_if_het(true) == 5 && mv_mixed_if_het(false) == 2);\n", "  ok &= (len_alval_str(\"hello!\") == 6 && len_alval_str(std::string(\"a\\0b\", 3)) == 3 && len_alval_str(\"\") == 0);\n", "  ok &= (len_alval_vec() == 3 && len_alval_map() == 2 && !equal_nan_f());\n", "  ok &= (ret_mv_single() == 77);\n", "  ok &= (!check_tup_not_int());\n", "  std::printf(ok ? \"CPP20_REGRESS_OK\\n\" : \"CPP20_REGRESS_FAIL\\n\");\n", "  return ok ? 0 : 1;\n", "}\n");
}

/// Check C++20 regression text, execution under both host compilers, and deep-render time.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_cpp_regress(auto td) {
  const auto bidi_rlo = al_cat(al_bytes_byte(int64_t{226}), al_bytes_byte(int64_t{128}), al_bytes_byte(int64_t{174}));
  const auto nul_str = al_cat("a", al_bytes_byte(int64_t{0}), "b");
  const auto reg_src = al_cat(xar_st_cpp_regress_scope(), xar_st_cpp_regress_values(nul_str, bidi_rlo), xar_st_cpp_regress_interop());
  const auto driver_cpp = xar_st_cpp_regress_driver();
  const auto dos_src = al_cat("(struct Pt (x Pt))\n(def deep ((p Pt)) ", xar_st_cpp_nest_acc(int64_t{24}, "p"), ")\n");
  const auto pres_reg = xar_parse_lisp(reg_src);
  const auto pres_dos = xar_parse_lisp(dos_src);
  if (al_is_null(al_head(pres_reg)) || al_is_null(al_head(pres_dos))) {
    return xar_st_report("cpp-regress", nullptr, "failed to parse cpp-regress sources");
  } else {
    const auto t0 = al_sys_time_ns();
    const auto dos_ok = [&]() -> AlVal {
      const auto dos_cpp = xar_st_m_r(al_tail(pres_dos), "cpp", nullptr);
      const auto ms = xar_ms_since(t0);
      return al_and(
        (ms < int64_t{250}),
        [&]() -> AlVal {
          return xar_str_contains_p(dos_cpp, "p.x->x->x");
        }
      );
    }();
    const auto reg_res = [&]() -> AlVal {
      const auto cpp_code = xar_st_m_rs(reg_src, al_tail(pres_reg), "cpp", true);
      return cpp_code;
    }();
    const auto dunder_kw = xar_cpp_kw_map();
    const auto dunder_ok = (al_equal(xar_cpp_sanitize_ident("a__b", dunder_kw), "a_x_b") &&
      al_equal(xar_cpp_sanitize_ident("a___b", dunder_kw), "a_x_x_b") &&
      al_equal(xar_cpp_sanitize_ident("a____b", dunder_kw), "a_x_x_x_b") &&
      (al_string_find(xar_cpp_sanitize_ident("a_____b", dunder_kw), "__", int64_t{0}) < int64_t{0}));
    const auto txt_ok = al_and(
      dunder_ok,
      [&]() -> AlVal {
        return xar_st_m_chk(
          reg_res,
          _has(
            "OkT",
            "ErrT",
            "AlBox<Chain>",
            "AlBox<IList>",
            "std::monostate",
            "[[noreturn]]",
            "std::string(\"a\\000b\", 3)",
            "?\\?=",
            "\\342\\200\\256",
            "xar_init_",
            "[]() -> int",
            "// effects: !io"
          ),
          _no("... return", "__xar_", "__v")
        );
      }
    );
    const auto cp = xar_path_join(td, "cpp_regress.cpp");
    (void)(al_write_file(cp, al_cat(reg_res, driver_cpp)));
    const auto [g_ok, g_err] = xar_compile_run_cpp("g++", cp, td, "CPP20_REGRESS_OK\n");
    const auto [c_ok, c_err] = xar_compile_run_cpp("clang++", cp, td, "CPP20_REGRESS_OK\n");
    (void)(xar_safe_unlink(cp));
    const auto all_ok = al_and(
      dos_ok,
      [&]() -> AlVal {
        return al_and(txt_ok, [&]() -> AlVal { return al_and(g_ok, [&]() -> AlVal { return c_ok; }); });
      }
    );
    return xar_st_report(
      "cpp-regress",
      all_ok,
      al_if(al_truthy(all_ok), [&]() { return al_cat("g++(-Werror)=", xar_okstr(g_ok, g_err), " clang++(-Werror)=", xar_okstr(c_ok, c_err), ", C-C1..C-C7/C-H1..C-H9/C-M1..C-M4 exec & depth-24 O(N) ok"); }, [&]() { return al_cat("dos=", xar_st_m_tf(dos_ok), " txt=", xar_st_m_tf(txt_ok), " g++=", xar_okstr(g_ok, g_err), " clang++=", xar_okstr(c_ok, c_err), " ge=", g_err, " ce=", c_err); })
    );
  }
}

/// Verify live py/js/go parity for nil-length, IEEE NaN self-equality in scalars and shared containers,
/// and Go AlPair length and structural equality over slice-bearing pairs.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xar_st_audit_len_nan(auto td) {
  const auto src = al_cat("(def sem-len-nan ()\n", "  (let* ((n (f64/ 0.0 0.0))\n", "         (xs (list n)))\n", "    (list (len nil) (len (list 1 2)) (equal n n) (equal xs xs))))\n");
  const auto go_src = al_cat("(def go-pair-chk () -> i64\n", "  (let ((p (cons 1 (cons 2 nil)))\n", "        (q1 (cons (list 1 2) nil))\n", "        (q2 (cons (list 1 2) nil)))\n", "    (if (equal q1 q2) (+ (len p) 10) (len p))))\n");
  const auto p1 = xar_parse_lisp(src);
  const auto p2 = xar_parse_lisp(go_src);
  if (al_is_null(al_head(p1)) || al_is_null(al_head(p2))) {
    return xar_st_report("audit-len-nan", nullptr, "parse error");
  } else {
    return xar_st_m_render(
      al_tail(p1),
      py("py")(js("js")),
      [&]() -> AlVal {
        const auto go_out = xar_st_m_rgo(go_src, al_tail(p2), nullptr);
        const auto pyb = xar_which_cached("python3", td);
        const auto nodeb = xar_which_cached("node", td);
        const auto gob = xar_which_cached("go", td);
        const auto [py_ok, py_det] = xar_exec_expect(
          "python3",
          pyb,
          al_list(pyb, "-"),
          al_cat(py, "\nprint(sem_len_nan())\n"),
          "[0, 2, None, None]",
          "audit-len-nan py",
          al_cat(td, "/aln_py")
        );
        const auto [js_ok, js_det] = xar_exec_expect(
          "node",
          nodeb,
          al_list(nodeb, "-"),
          al_cat(js, "\nconsole.log(semLenNan().map(String).join(\",\"));\n"),
          "0,2,null,null",
          "audit-len-nan js",
          al_cat(td, "/aln_js")
        );
        const auto go_txt = xar_has_all(go_out, "case AlPair:", "alEqual(x.Head, y.Head)");
        const auto [go_ok, go_det] = [&]() -> std::tuple<AlVal, AlVal> {
          if (al_is_null(gob) || (al_len(gob) == int64_t{0})) {
            return std::make_tuple(true, "SKIP go");
          } else {
            const auto gp = xar_path_join(td, "aln_go.go");
            const auto dp = xar_path_join(td, "aln_go_main.go");
            const auto pos = al_string_find(go_out, "package alien\n", int64_t{0});
            const auto view = al_if((pos >= int64_t{0}), [&]() { return al_cat(al_sub(go_out, int64_t{0}, pos), "package main\n", al_sub(go_out, al_fx_add(pos, int64_t{14}), al_len(go_out))); }, [&]() { return go_out; });
            (void)(al_write_file(gp, view));
            (void)(al_write_file(dp, "package main\nimport \"fmt\"\nfunc main() { fmt.Println(goPairChk()) }\n"));
            const auto [gok, gdet] = xar_exec_expect(
              "go",
              gob,
              al_list(gob, "run", gp, dp),
              "",
              "12",
              "audit-len-nan go",
              al_cat(td, "/aln_g")
            );
            (void)(xar_safe_unlink(gp));
            (void)(xar_safe_unlink(dp));
            return std::make_tuple(gok, gdet);
          }
        }();
        const auto ok = al_and(
          py_ok,
          [&]() -> AlVal {
            return al_and(js_ok, [&]() -> AlVal { return al_and(go_txt, [&]() -> AlVal { return go_ok; }); });
          }
        );
        return xar_st_report(
          "audit-len-nan",
          ok,
          al_if(al_truthy(ok), [&]() { return al_cat("py/js al_len(nil) + NaN al_equal + go AlPair len/equal ok", xar_live_skip_note(py_det, js_det)); }, [&]() { return al_cat("py=", py_det, " js=", js_det, " go_txt=", xar_st_m_tf(go_txt), " go=", go_det); })
        );
      }()
    );
  }
}

/// Verify FFI code-injection guards (Rust export-c/extern-c), cross-language comment/JSDoc breakout
/// neutralization (extern-c/export-c, T18B effects, T12/T15 JSDoc), C++20 trigraph/line-splice/bidi safety.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xar_st_render_esc_inject(auto td) {
  const auto rlo = al_cat(al_bytes_byte(int64_t{226}), al_bytes_byte(int64_t{128}), al_bytes_byte(int64_t{174}));
  const auto src = al_cat(";; doc ", rlo, " */\n", "(def my-fn () -> i64 42)\n", "(export-c \"foo() { evil(); } fn bar\" my-fn () -> i64)\n", "(extern-c ext-fn \"ext\\\"fn\" ((x |i64\nEVIL_PARAM|)) -> |void\nEVIL_RET\\\\|)\n", "(def bidi-fn ((x '|a*/b?\?=c", rlo, "d|)) -> '|ok?\?=1| '|ok?\?=1|)\n", "(trait (Store s |!*/ EVIL_EFF /*\nEVIL_EFF2|)\n", "  (def get-v ((x s) (k '|*/ EVIL_SYM /*|)) -> '|*/ EVIL_RET2 /*| |!*/ EVIL_EFF /*\nEVIL_EFF2|))\n", "(impl (Store '|*/ EVIL_IMPL /*|)\n", "  (def get-v ((x '|*/ EVIL_IMPL /*|) (k '|*/ EVIL_SYM /*|)) -> '|*/ EVIL_RET2 /*| '|*/ EVIL_RET2 /*|))\n", "(trait (Conv a b) (:type Elem) (def cvt ((x a)) -> b))\n", "(impl (Conv '|*/ EVIL_T15 /*| i64) (:type Elem '|*/ EVIL_ASSOC /*|)\n", "  (def cvt ((x '|*/ EVIL_T15 /*|)) -> i64 1))\n");
  const auto pres = xar_parse_lisp(src);
  if (al_is_null(al_head(pres))) {
    return xar_st_report("render-esc-inject", nullptr, al_cat("parse error: ", al_tail(pres)));
  } else {
    const auto fs = al_tail(pres);
    const auto rs = xar_st_m_rs(src, fs, "rust", nullptr);
    const auto py = xar_st_m_rs(src, fs, "py", nullptr);
    const auto js = xar_st_m_rs(src, fs, "js", nullptr);
    const auto cpp = xar_st_m_rs(src, fs, "cpp", nullptr);
    const auto go = xar_st_m_rgo(src, fs, nullptr);
    const auto erl = xar_st_m_rs(src, fs, "erl", nullptr);
    const auto sw = xar_st_m_rs(src, fs, "swift", nullptr);
    const auto kt = xar_st_m_rs(src, fs, "kotlin", nullptr);
    const auto rs_ok = xar_st_m_chk(
      rs,
      _has("#[export_name = \"foo() { evil(); } fn bar\"]"),
      _no("fn foo() {", "\nevil_param", "\nevil_eff2", rlo)
    );
    const auto py_ok = xar_st_m_chk(
      py,
      _no("\nevil_param", "\nevil_ret", "\nevil_eff2", al_cat("# doc ", rlo))
    );
    const auto js_ok = xar_st_m_chk(
      js,
      _no(
        "\nevil_param",
        "\nevil_eff2",
        "*/ evil_eff",
        "*/ evil_sym",
        "*/ evil_impl",
        "*/ evil_t15",
        rlo
      )
    );
    const auto cpp_ok = xar_st_m_chk(cpp, _has("\\ //"), _no("\nevil_param", "\nevil_eff2", "?\?=", rlo));
    const auto other_ok = al_and(
      xar_st_m_chk(go, _no("\nevil_param", "\nevil_eff2", rlo)),
      [&]() -> AlVal {
        return al_and(
          xar_st_m_chk(erl, _no("\nevil_param", "\nevil_eff2", rlo)),
          [&]() -> AlVal {
            return al_and(
              xar_st_m_chk(sw, _no("\nevil_param", "\nevil_eff2", rlo)),
              [&]() -> AlVal {
                return xar_st_m_chk(kt, _no("\nevil_param", "\nevil_eff2", rlo));
              }
            );
          }
        );
      }
    );
    const auto pyb = xar_which_cached("python3", td);
    const auto nodeb = xar_which_cached("node", td);
    const auto pyf = xar_path_join(td, "esc_inj.py");
    const auto jsf = xar_path_join(td, "esc_inj.js");
    [[maybe_unused]] const auto _wp = al_write_file(pyf, py);
    [[maybe_unused]] const auto _wj = al_write_file(jsf, js);
    const auto py_syn = ((al_is_null(pyb) || (al_len(pyb) == int64_t{0})) ? true : (al_head(al_sys_exec(al_list(pyb, "-m", "py_compile", pyf), "")) == int64_t{0}));
    const auto js_syn = ((al_is_null(nodeb) || (al_len(nodeb) == int64_t{0})) ? true : (al_head(al_sys_exec(al_list(nodeb, "--check", jsf), "")) == int64_t{0}));
    const auto el_a = xar_path_join(td, "esc_eloop_a.aln");
    const auto el_b = xar_path_join(td, "esc_eloop_b.aln");
    const auto ff = xar_path_join(td, "esc_fifo.aln");
    [[maybe_unused]] const auto _la = al_sys_exec(al_list("/bin/ln", "-s", el_b, el_a), "");
    [[maybe_unused]] const auto _lb = al_sys_exec(al_list("/bin/ln", "-s", el_a, el_b), "");
    const auto mkf = al_sys_exec(al_list("/usr/bin/mkfifo", ff), "");
    const auto fs_ok = al_and(
      xar_try_regular_file_p(pyf),
      [&]() -> AlVal {
        return ((!al_truthy(xar_try_regular_file_p(el_a))) &&
          (!al_truthy(xar_try_regular_file_p("/dev/null"))) &&
          ((!(al_head(mkf) == int64_t{0})) || (!al_truthy(xar_try_regular_file_p(ff)))));
      }
    );
    const auto ok = al_and(
      rs_ok,
      [&]() -> AlVal {
        return al_and(
          py_ok,
          [&]() -> AlVal {
            return al_and(
              js_ok,
              [&]() -> AlVal {
                return al_and(
                  cpp_ok,
                  [&]() -> AlVal {
                    return al_and(
                      other_ok,
                      [&]() -> AlVal {
                        return al_and(py_syn, [&]() -> AlVal { return al_and(js_syn, [&]() -> AlVal { return fs_ok; }); });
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
    (void)(al_sys_exec(al_list("/bin/rm", "-f", "--", el_a, el_b, ff), ""));
    (void)(xar_safe_unlink(pyf));
    (void)(xar_safe_unlink(jsf));
    return xar_st_report(
      "render-esc-inject",
      ok,
      al_if(al_truthy(ok), [&]() { return "FFI/JSDoc/comment injection, bidi, trigraph, C++ splice & ELOOP/FIFO guards ok"; }, [&]() { return al_cat("rs=", xar_st_m_tf(rs_ok), " py=", xar_st_m_tf(py_ok), " js=", xar_st_m_tf(js_ok), " cpp=", xar_st_m_tf(cpp_ok), " other=", xar_st_m_tf(other_ok), " pysyn=", xar_st_m_tf(py_syn), " jssyn=", xar_st_m_tf(js_syn), " fs=", xar_st_m_tf(fs_ok)); })
    );
  }
}

/// Render every malformed/dotted AST probe across `langs` under `xa-try`, returning `""` on full pass or the first failure label.
// local
// effects: (!try)
[[nodiscard]] AlVal xar_st_malformed_loop(auto cases, auto langs) {
  if (al_is_null(cases)) {
    return "";
  } else {
    const auto c = al_head(cases);
    const auto cname = al_head(c);
    const auto src = al_tail(c);
    const auto pres = xar_parse_lisp(src);
    if (al_is_null(al_head(pres))) {
      return al_cat(cname, ": parse failed");
    } else {
      const auto fail = xar_st_malformed_langs(cname, src, al_tail(pres), langs);
      if (al_len(fail) > int64_t{0}) {
        return fail;
      } else {
        return xar_st_malformed_loop(al_tail(cases), langs);
      }
    }
  }
}

/// Render one malformed/dotted probe across all target languages and return `""` when none crash or stack-overflow.
// local
// effects: (!try)
[[nodiscard]] AlVal xar_st_malformed_langs(std::string cname, std::string src, auto forms, auto langs) {
  if (al_is_null(langs)) {
    return "";
  } else {
    const auto lang = al_head(langs);
    const auto tr = al_try([=]() -> AlVal {
      if (al_equal(lang, "compact")) {
        return xar_render_compact_src(src, forms, AlMap{});
      } else {
        return xar_render_program_src(src, forms, lang, nullptr);
      }
    });
    if (al_is_vec(tr) && al_eq(al_at_c<0>(tr), al_sym("ok"))) {
      return xar_st_malformed_langs(cname, src, forms, al_tail(langs));
    } else {
      return al_cat(cname, "[", lang, "]: ", al_str(al_if(al_is_vec(tr), [&]() { return al_at_c<1>(tr); }, [&]() { return tr; })));
    }
  }
}

/// Verify rendering `src` fails with an error message containing `want` (not a raw host exception) across every target in `langs`.
// local
// effects: !try
[[nodiscard]] bool xar_st_clean_err_all(std::string src, XarStrlist langs, std::string want) {
  const auto pres = xar_parse_lisp(src);
  if (al_is_null(al_head(pres))) {
    return false;
  } else {
    return xar_st_clean_err_loop(src, al_tail(pres), langs, want);
  }
}

/// Tail-recursive helper checking clean error message substring across `langs`.
// local
// effects: !try
[[nodiscard]] bool xar_st_clean_err_loop(std::string src, auto forms, XarStrlist langs, std::string want) {
  if (al_is_null(langs)) {
    return true;
  } else {
    const auto r = al_try([=]() -> AlVal {
      return xar_render_program_src(src, forms, al_head(langs), nullptr);
    });
    if (al_is_vec(r) &&
      (!(al_eq(al_at_c<0>(r), al_sym("ok")))) &&
      al_truthy(xar_str_contains_p(al_str(al_at_c<1>(r)), want))) {
      return xar_st_clean_err_loop(src, forms, al_tail(langs), want);
    } else {
      return false;
    }
  }
}

/// Verify `--annotate` succeeds and preserves `needle` across every target language in `langs`.
// local
// effects: !try
[[nodiscard]] bool xar_st_ann_all_ok(std::string src, auto forms, XarStrlist langs, std::string needle) {
  if (al_is_null(langs)) {
    return true;
  } else {
    const auto l = al_head(langs);
    const auto r = al_try([=]() -> AlVal {
      if (al_equal(l, "compact")) {
        const auto [o, _d, _s, _e, _ln] = xar_render_compact_src(src, forms, al_put(AlMap{}, "annotate", true));
        return o;
      } else {
        const auto [o, _d, _s, _e, _ln] = xar_render_program_src(src, forms, l, true);
        return o;
      }
    });
    if (al_eq(al_at_c<0>(r), al_sym("ok")) && al_truthy(xar_str_contains_p(al_at_c<1>(r), needle))) {
      return xar_st_ann_all_ok(src, forms, al_tail(langs), needle);
    } else {
      return false;
    }
  }
}

/// Verify malformed short forms and dotted AST lists never trigger stack overflow, Expected pair, or Runtime type error
/// in any of the 10 renderer targets (`py`, `js`, `ts`, `rust`, `go`, `erl`, `cpp`, `swift`, `kotlin`, `compact`).
/// Repeat a string chunk N times tail-recursively for wide-AST self-test fixtures.
// local
[[nodiscard]] std::string xar_st_rep_str(std::string chunk, int64_t n, XarStrlist acc) {
  if (n <= int64_t{0}) {
    return al_bytes_concat(acc);
  } else {
    return xar_st_rep_str(chunk, al_fx_sub(n, int64_t{1}), al_cons(chunk, acc));
  }
}

/// Verify Erlang renderer handles wide flat cond/and/or forms (2500 arms) in O(1) stack without overflow.
// local
// effects: !try
[[nodiscard]] bool xar_st_erl_wide_ok() {
  const auto cs = al_cat("(def wc (x) (cond ", xar_st_rep_str("((= x 1) 1) ", int64_t{2500}, nullptr), "(t 0)))\n");
  const auto as = al_cat("(def wa (x) (and ", xar_st_rep_str("x ", int64_t{2500}, nullptr), "))\n");
  const auto os = al_cat("(def wo (x) (or ", xar_st_rep_str("x ", int64_t{2500}, nullptr), "))\n");
  const auto rc = al_try([=]() -> AlVal {
    return xar_st_m_rs(cs, al_tail(xar_parse_lisp(cs)), "erl", nullptr);
  });
  const auto ra = al_try([=]() -> AlVal {
    return xar_st_m_rs(as, al_tail(xar_parse_lisp(as)), "erl", nullptr);
  });
  const auto ro = al_try([=]() -> AlVal {
    return xar_st_m_rs(os, al_tail(xar_parse_lisp(os)), "erl", nullptr);
  });
  return (al_eq(al_at_c<0>(rc), al_sym("ok")) &&
    al_truthy(xar_str_contains_p(al_at_c<1>(rc), "wc(X) ->")) &&
    al_eq(al_at_c<0>(ra), al_sym("ok")) &&
    al_truthy(xar_str_contains_p(al_at_c<1>(ra), "wa(X) ->")) &&
    al_eq(al_at_c<0>(ro), al_sym("ok")) &&
    al_truthy(xar_str_contains_p(al_at_c<1>(ro), "wo(X) ->")));
}

/// Build an N-deep nested `(lambda (a) ...)` fixture tail-recursively.
// local
[[nodiscard]] std::string xar_st_nest_lam(int64_t n, std::string acc) {
  if (n <= int64_t{0}) {
    return al_cat("(def nl (x) ", acc, ")\n");
  } else {
    return xar_st_nest_lam(al_fx_sub(n, int64_t{1}), al_cat("(lambda (a) ", acc, ")"));
  }
}

/// Build an N-deep expression-position `if`-`else` chain fixture tail-recursively.
// local
[[nodiscard]] std::string xar_st_nest_if(int64_t n, std::string acc) {
  if (n <= int64_t{0}) {
    return al_cat("(def ni (x) (+ 1 ", acc, "))\n");
  } else {
    return xar_st_nest_if(al_fx_sub(n, int64_t{1}), al_cat("(if (= x 1) 1 ", acc, ")"));
  }
}

/// Build a wide N-arm expression-position `match` fixture tail-recursively.
// local
[[nodiscard]] std::string xar_st_wide_match_arms(int64_t i, int64_t n, XarStrlist acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_st_wide_match_arms(
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_cat("(", al_str(i), " ", al_str(i), ") "), acc)
    );
  }
}

/// Check that wide `and` and `or` sources render cleanly for every language in LANGS.
// local
// effects: !try
[[nodiscard]] bool xar_st_wide_ao_ok(XarStrlist langs, std::string as, auto af, std::string os, auto of) {
  if (al_is_null(langs)) {
    return true;
  } else {
    const auto l = al_head(langs);
    const auto ra = al_try([=]() -> AlVal {
      return xar_st_m_rs(as, af, l, nullptr);
    });
    const auto ro = al_try([=]() -> AlVal {
      return xar_st_m_rs(os, of, l, nullptr);
    });
    if (al_eq(al_at_c<0>(ra), al_sym("ok")) && al_eq(al_at_c<0>(ro), al_sym("ok"))) {
      return xar_st_wide_ao_ok(al_tail(langs), as, af, os, of);
    } else {
      return false;
    }
  }
}

/// Check that deep expression-mode `if` chains render cleanly for every language in LANGS.
// local
// effects: !try
[[nodiscard]] bool xar_st_wide_if_ok(XarStrlist langs, std::string is, auto ifm) {
  if (al_is_null(langs)) {
    return true;
  } else {
    const auto r = al_try([=]() -> AlVal {
      return xar_st_m_rs(is, ifm, al_head(langs), nullptr);
    });
    if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
      return xar_st_wide_if_ok(al_tail(langs), is, ifm);
    } else {
      return false;
    }
  }
}

/// Verify non-Erlang renderers handle deep lambdas (Swift/Kotlin O(N) vs O(2^N)), wide and/or/let*/match,
/// deep expr-mode if-chains in O(1) stack / O(N) time, and C++20 used `_` parameter naming.
// local
// effects: !try
[[nodiscard]] bool xar_st_wide_deep_ok() {
  const auto ls = xar_st_nest_lam(int64_t{100}, "x");
  const auto lf = al_tail(xar_parse_lisp(ls));
  const auto rsw = al_try([=]() -> AlVal {
    return xar_st_m_rs(ls, lf, "swift", nullptr);
  });
  const auto rkt = al_try([=]() -> AlVal {
    return xar_st_m_rs(ls, lf, "kotlin", nullptr);
  });
  const auto as = al_cat("(def wa (x) (and ", xar_st_rep_str("x ", int64_t{2000}, nullptr), "))\n");
  const auto af = al_tail(xar_parse_lisp(as));
  const auto os = al_cat("(def wo (x) (or ", xar_st_rep_str("x ", int64_t{2000}, nullptr), "))\n");
  const auto of = al_tail(xar_parse_lisp(os));
  const auto is = xar_st_nest_if(int64_t{800}, "0");
  const auto ifm = al_tail(xar_parse_lisp(is));
  const auto lts = al_cat("(def wl (x) (+ 1 (let* (", xar_st_rep_str("(v x) ", int64_t{2000}, nullptr), ") v)))\n");
  const auto ms = al_cat("(def wm (x) (+ 1 (match x ", xar_st_wide_match_arms(int64_t{0}, int64_t{2000}, nullptr), "(_ 0))))\n");
  const auto us = "(def f (_) (+ _ 1))\n";
  const auto ru = al_try([=]() -> AlVal {
    return xar_st_m_rs(us, al_tail(xar_parse_lisp(us)), "cpp", nullptr);
  });
  const auto rlt = al_try([=]() -> AlVal {
    return xar_st_m_rs(lts, al_tail(xar_parse_lisp(lts)), "py", nullptr);
  });
  const auto rm = al_try([=]() -> AlVal {
    return xar_st_m_rs(ms, al_tail(xar_parse_lisp(ms)), "py", nullptr);
  });
  const auto ao_ok = xar_st_wide_ao_ok(al_list("py", "js", "ts", "rust", "go", "cpp"), as, af, os, of);
  const auto if_ok = xar_st_wide_if_ok(al_list("py", "js", "ts", "rust"), is, ifm);
  return (al_eq(al_at_c<0>(rsw), al_sym("ok")) &&
    al_truthy(xar_str_contains_p(al_at_c<1>(rsw), "func nl(")) &&
    al_eq(al_at_c<0>(rkt), al_sym("ok")) &&
    al_truthy(xar_str_contains_p(al_at_c<1>(rkt), "fun nl(")) &&
    al_truthy(ao_ok) &&
    al_truthy(if_ok) &&
    al_eq(al_at_c<0>(rlt), al_sym("ok")) &&
    al_truthy(xar_str_contains_p(al_at_c<1>(rlt), "def wl(")) &&
    al_eq(al_at_c<0>(rm), al_sym("ok")) &&
    al_truthy(xar_str_contains_p(al_at_c<1>(rm), "def wm(")) &&
    al_eq(al_at_c<0>(ru), al_sym("ok")) &&
    al_truthy(xar_str_contains_p(al_at_c<1>(ru), "f(auto _)")));
}

// effects: (!io !try)
[[nodiscard]] AlVal xar_st_render_malformed() {
  const auto langs = al_list("py", "js", "ts", "rust", "go", "erl", "cpp", "swift", "kotlin", "compact");
  const auto cases = al_list(
    al_cons("let-empty", "(def f () (let))\n"),
    al_cons("bind-1", "(def f () (bind (a)))\n"),
    al_cons("match-empty", "(def f () (match))\n"),
    al_cons("setq-1", "(def f (x) (setq x))\n"),
    al_cons("while-empty", "(def f () (while))\n"),
    al_cons("data-num", "(data D 123)\n"),
    al_cons("def-bad-ps", "(def f 1 2)\n"),
    al_cons("dot-top", "(1 . 2)\n"),
    al_cons("dot-cond", "(def f () (cond (t . 1)))\n"),
    al_cons("dot-match", "(def f (x) (match x (1 . 2)))\n"),
    al_cons("dot-struct", "(struct S (a . i64))\n"),
    al_cons("dot-data", "(data D (A (x i64)) . b)\n"),
    al_cons("dot-mod", "(module M (def f () 1) . 2)\n"),
    al_cons("dot-import", "(import a . b)\n"),
    al_cons("dot-type", "(type T (a . b))\n"),
    al_cons("dot-call", "(def f (x) (+ 1 . x))\n"),
    al_cons("dot-while", "(def f () (while t . 1))\n"),
    al_cons("dot-progn", "(def f () (progn 1 . 2))\n"),
    al_cons("dot-match-tail", "(def f (x) (match x (1 2) . 3))\n"),
    al_cons("dot-match-pat", "(def f (x) (match x ((Some . a) 1)))\n"),
    al_cons("dot-match-or", "(def f (x) (match x ((or 1 . 2) 3)))\n"),
    al_cons("dot-match-vec", "(def f (x) (match x ((vec a . b) 1)))\n"),
    al_cons("dot-if-match", "(def f (x) (if-match (Some . a) x 1 0))\n"),
    al_cons("dot-cond-tail", "(def f (x) (cond ((= x 1) 2) . 3))\n"),
    al_cons("dot-case-tail", "(def f (x) (case x (1 2) . 3))\n"),
    al_cons("dot-and", "(def f (x) (and x . 1))\n"),
    al_cons("dot-or", "(def f (x) (or x . 1))\n"),
    al_cons("dot-recv-match", "(def f () (recv-match (1 2) . 3))\n"),
    al_cons("dot-req", "(def f (x) (requires (= x 1) . 2) x)\n"),
    al_cons("dot-ens", "(def f (x) (ensures (= result 1) . 2) x)\n"),
    al_cons("dot-dec", "(def f (x) (decreases x . 2) x)\n"),
    al_cons("dot-impl-int", "(impl T int (def m (x) x) . 1)\n")
  );
  const auto fail = xar_st_malformed_loop(cases, langs);
  const auto cf1 = al_list(al_sym("def"), al_sym("a b"), nullptr, al_cat(al_bytes_byte(int64_t{1}), "hi"));
  const auto cf2 = al_list(al_sym("def"), al_sym("x)y;1"), nullptr, al_sym("123"));
  const auto cr1 = al_try_parse_lisp(xar_fmt_compact_flat(cf1));
  const auto cr2 = al_try_parse_lisp(xar_fmt_compact_flat(cf2));
  const auto dp_ast = xar_compact_params_list_ctx(
    al_cons(al_sym("a"), al_cons(al_sym("b"), al_sym("c"))),
    AlMap{},
    AlMap{},
    nullptr,
    nullptr
  );
  const auto dp_ok = (al_is_pair(dp_ast) &&
    al_eq(al_head(dp_ast), al_sym("a")) &&
    al_is_pair(al_tail(dp_ast)) &&
    al_eq(al_head(al_tail(dp_ast)), al_sym("b")) &&
    al_eq(al_tail(al_tail(dp_ast)), al_sym("c")));
  const auto sh_src = al_cat("(def f ((x (? i64))) -> i64 (if-some (string-append x) (+ string-append 1) 0))\n", "(def g ((x (? str))) -> str (if-some (cat x) (string-append cat \"!\") (string-append \"a\" \"b\")))\n", "(def h ((v any)) -> str (if-match (Some cat) v (string-append cat \"!\") (string-append \"a\" \"b\")))\n", "(def r ((m any)) -> str (match m ((record (:cat)) (string-append cat \"!\")) (_ \"\")))\n", "(def m1 ((a (? i64)) (b (? any))) -> i64 (if-some ((x a) (string-append b)) (string-append x 1) 0))\n", "(def m2 ((a (? any))) -> i64 (if-some (((string-append any) a)) (string-append 1 2) 0))\n", "(def m3 ((m any)) -> i64 (match m ((record (:a :opt string-append)) (string-append 1 2)) (_ 0)))\n", "(def m4 ((m any)) -> i64 (if-match (record (:a :opt string-append (lambda (x y) (+ x y)))) m (string-append 1 2) 0))\n");
  const auto sh_forms = al_tail(xar_parse_lisp(sh_src));
  const auto sh_out = xar_compact_src_rewrite(sh_src, sh_forms);
  const auto sh_ast_s = [&]() -> AlVal {
    const auto [o, _d, _s, _e, _ln] = xar_render_compact(sh_forms, nullptr, AlMap{});
    return o;
  }();
  const auto sh_ok = al_and(
    xar_str_contains_p(sh_out, "(if-some (string-append x)"),
    [&]() -> AlVal {
      return al_and(
        xar_str_contains_p(
          sh_out,
          "(if-some (cat x) (string-append cat \"!\") (cat \"a\" \"b\"))"
        ),
        [&]() -> AlVal {
          return al_and(
            xar_str_contains_p(
              sh_out,
              "(if-match (Some cat) v (string-append cat \"!\") (cat \"a\" \"b\"))"
            ),
            [&]() -> AlVal {
              return al_and(
                xar_str_contains_p(sh_out, "((record (:cat)) (string-append cat \"!\"))"),
                [&]() -> AlVal {
                  return al_and(
                    xar_str_contains_p(sh_out, "(if-some ((x a) (string-append b)) (string-append x 1) 0)"),
                    [&]() -> AlVal {
                      return al_and(
                        xar_str_contains_p(sh_out, "(if-some (((string-append any) a)) (string-append 1 2) 0)"),
                        [&]() -> AlVal {
                          return al_and(
                            xar_str_contains_p(sh_out, "((record (:a :opt string-append)) (string-append 1 2))"),
                            [&]() -> AlVal {
                              return al_and(
                                xar_str_contains_p(
                                  sh_out,
                                  "(if-match (record (:a :opt string-append (lambda (x y) (+ x y)))) m (string-append 1 2) 0)"
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xar_str_contains_p(sh_ast_s, "(string-append b)"),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xar_str_contains_p(sh_ast_s, "(string-append x 1)"),
                                        [&]() -> AlVal {
                                          return xar_str_contains_p(sh_ast_s, "(string-append 1 2)");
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
            }
          );
        }
      );
    }
  );
  const auto ann_src = "(def dq () (list '(1 2 . 3) `(1 ,(+ 2 3) . 6)))\n";
  const auto ann_forms = al_tail(xar_parse_lisp(ann_src));
  const auto ann_ok = xar_st_ann_all_ok(ann_src, ann_forms, langs, "(1 2 . 3)");
  const auto vc_src = "(def vc ((a i64) (b i64) (c i64)) -> bool (and (< a b c) (= a b c)))\n";
  const auto vc_forms = al_tail(xar_parse_lisp(vc_src));
  const auto vc_ok = al_and(
    xar_has_all(
      xar_st_m_rs(vc_src, vc_forms, "rust", nullptr),
      "((a < b) && (b < c))",
      "((a == b) && (b == c))"
    ),
    [&]() -> AlVal {
      return al_and(
        xar_has_all(
          xar_st_m_rs(vc_src, vc_forms, "js", nullptr),
          "((a < b) && (b < c))",
          "((a === b) && (b === c))"
        ),
        [&]() -> AlVal {
          return xar_has_all(
            xar_st_m_rs(vc_src, vc_forms, "ts", nullptr),
            "((a < b) && (b < c))",
            "((a === b) && (b === c))"
          );
        }
      );
    }
  );
  const auto bd_src = al_cat("(def bd () -> str \"a", al_bytes_byte(int64_t{226}), al_bytes_byte(int64_t{128}), al_bytes_byte(int64_t{174}), "b", al_bytes_byte(int64_t{226}), al_bytes_byte(int64_t{129}), al_bytes_byte(int64_t{166}), "c", al_bytes_byte(int64_t{216}), al_bytes_byte(int64_t{156}), "d\")\n");
  const auto bd_forms = al_tail(xar_parse_lisp(bd_src));
  const auto bd_ok = al_and(
    xar_has_all(
      xar_st_m_rs(bd_src, bd_forms, "rust", nullptr),
      "\\u{202e}",
      "\\u{2066}",
      "\\u{061c}"
    ),
    [&]() -> AlVal {
      return al_and(
        xar_has_all(
          xar_st_m_rs(bd_src, bd_forms, "py", nullptr),
          "\\u202e",
          "\\u2066",
          "\\u061c"
        ),
        [&]() -> AlVal {
          return xar_has_all(
            xar_st_m_rs(bd_src, bd_forms, "js", nullptr),
            "\\u202e",
            "\\u2066",
            "\\u061c"
          );
        }
      );
    }
  );
  const auto sw_u_src = "(type U (or i64 (? str)))\n";
  const auto sw_u_ok = xar_str_contains_p(
    xar_st_m_rs(sw_u_src, al_tail(xar_parse_lisp(sw_u_src)), "swift", nullptr),
    "typealias U = Any?"
  );
  const auto rec_dot_ok = xar_st_clean_err_all(
    "(def f (x) (match x ((record (:a 1) . 2) 3)))\n",
    al_list("py", "js", "ts", "rust", "go", "erl", "cpp", "swift", "kotlin"),
    "Match error:"
  );
  const auto rec_fld_ok = xar_st_clean_err_all(
    "(def f (x) (match x ((record (:a . 1)) 3)))\n",
    al_list("py", "js", "ts", "rust", "go", "erl", "cpp", "swift", "kotlin"),
    "Match error:"
  );
  const auto erl_wide_ok = xar_st_erl_wide_ok();
  const auto wd_ok = xar_st_wide_deep_ok();
  const auto tr_st_ok = xar_st_slash_trait_and_strip_ok();
  const auto cmp_ok = al_and(
    al_eq(al_at_c<0>(cr1), al_sym("ok")),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_head(al_at_c<1>(cr1)), cf1),
        [&]() -> AlVal {
          return al_and(
            al_eq(al_at_c<0>(cr2), al_sym("ok")),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_head(al_at_c<1>(cr2)), cf2),
                [&]() -> AlVal {
                  return al_and(
                    dp_ok,
                    [&]() -> AlVal {
                      return al_and(
                        sh_ok,
                        [&]() -> AlVal {
                          return al_and(
                            ann_ok,
                            [&]() -> AlVal {
                              return al_and(
                                vc_ok,
                                [&]() -> AlVal {
                                  return al_and(
                                    bd_ok,
                                    [&]() -> AlVal {
                                      return al_and(
                                        sw_u_ok,
                                        [&]() -> AlVal {
                                          return al_and(
                                            rec_dot_ok,
                                            [&]() -> AlVal {
                                              return al_and(
                                                rec_fld_ok,
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    erl_wide_ok,
                                                    [&]() -> AlVal {
                                                      return al_and(wd_ok, [&]() -> AlVal { return tr_st_ok; });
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
  const auto ok = al_and((al_len(fail) == int64_t{0}), [&]() -> AlVal { return cmp_ok; });
  return xar_st_report(
    "render-malformed",
    ok,
    [&]() -> AlVal {
      if (al_truthy(ok)) {
        return "malformed, dotted & compact bar-sym/ctrl-str round-trip clean across all 10 targets";
      } else if (al_len(fail) > int64_t{0}) {
        return fail;
      } else {
        return "compact flat bar-symbol or ctrl-char string round-trip mismatch";
      }
    }()
  );
}

/// Build a D-deep nested form `open...open + leaf + close...close` in O(D) for deep-nesting renderer tests.
// local
[[nodiscard]] std::string xar_st_nest_src(std::string open, int64_t d, std::string leaf, std::string close, XarStrlist pfxs, XarStrlist sfxs) {
  if (d <= int64_t{0}) {
    return al_bytes_concat(xar_chain_rev_append(pfxs, al_cons(leaf, sfxs)));
  } else {
    return xar_st_nest_src(
      open,
      al_fx_sub(d, int64_t{1}),
      leaf,
      close,
      al_cons(open, pfxs),
      al_cons(close, sfxs)
    );
  }
}

/// Render SRC across every language in LANGS and verify each succeeds cleanly with non-empty output.
// local
[[nodiscard]] bool xar_st_deep_all_langs_ok(std::string src, auto forms, XarStrlist langs) {
  if (al_is_null(langs)) {
    return true;
  } else {
    const auto out = xar_st_m_rs(src, forms, al_head(langs), nullptr);
    return (al_is_str(out) &&
      (al_len(out) > int64_t{0}) &&
      xar_st_deep_all_langs_ok(src, forms, al_tail(langs)));
  }
}

/// Verify 4000-deep then-nested `if` and 1500-deep nested `cond` render in O(1) stack & O(N) time across all 9 backends.
// local
[[nodiscard]] bool xar_st_deep_ifcond_ok() {
  const auto langs = sexp("py", "js", "ts", "rust", "go", "cpp", "swift", "kotlin", "erl");
  const auto s_if = al_cat("(def f (x) ", xar_st_nest_src("(if x ", int64_t{4000}, "1", " 0)", nullptr, nullptr), ")\n");
  const auto s_cd = al_cat("(def f (x) ", xar_st_nest_src("(cond (x ", int64_t{1500}, "1", ") (t 0))", nullptr, nullptr), ")\n");
  const auto s_qt = al_cat("(def f () ", xar_st_nest_src("'", int64_t{2000}, "x", "", nullptr, nullptr), ")\n");
  const auto s_vc = al_cat("(def f () ", xar_st_nest_src("#(", int64_t{4000}, "1", ")", nullptr, nullptr), ")\n");
  const auto s_cs = al_cat("(def f () ", xar_st_nest_src("(cons 1 ", int64_t{2000}, "nil", ")", nullptr, nullptr), ")\n");
  const auto s_an = al_cat("(def f (x) ", xar_st_nest_src("(and x ", int64_t{1200}, "x", ")", nullptr, nullptr), ")\n");
  const auto s_or = al_cat("(def f (x) ", xar_st_nest_src("(or x ", int64_t{1200}, "x", ")", nullptr, nullptr), ")\n");
  const auto p_if = xar_parse_lisp(s_if);
  const auto p_cd = xar_parse_lisp(s_cd);
  const auto p_qt = xar_parse_lisp(s_qt);
  const auto p_vc = xar_parse_lisp(s_vc);
  const auto p_cs = xar_parse_lisp(s_cs);
  const auto p_an = xar_parse_lisp(s_an);
  const auto p_or = xar_parse_lisp(s_or);
  return (al_truthy(al_head(p_if)) &&
    al_truthy(al_head(p_cd)) &&
    al_truthy(al_head(p_qt)) &&
    al_truthy(al_head(p_vc)) &&
    al_truthy(al_head(p_cs)) &&
    al_truthy(al_head(p_an)) &&
    al_truthy(al_head(p_or)) &&
    xar_st_deep_all_langs_ok(s_if, al_tail(p_if), langs) &&
    xar_st_deep_all_langs_ok(s_cd, al_tail(p_cd), langs) &&
    xar_st_deep_all_langs_ok(s_qt, al_tail(p_qt), langs) &&
    xar_st_deep_all_langs_ok(s_vc, al_tail(p_vc), langs) &&
    xar_st_deep_all_langs_ok(s_cs, al_tail(p_cs), langs) &&
    xar_st_deep_all_langs_ok(s_an, al_tail(p_an), langs) &&
    xar_st_deep_all_langs_ok(s_or, al_tail(p_or), langs));
}

/// Verify slash-containing trait/method names render cleanly across Py/TS/Rust/Go/C++20 and `xar-strip-blk-cmts` handles edge cases in O(N).
// local
[[nodiscard]] bool xar_st_slash_trait_and_strip_ok() {
  const auto src = al_cat("(module m\n", "  (export |S*/a| |f*/1|)\n", "  (trait (|S*/a| a) (|f*/1| ((x a)) -> i64))\n", "  (struct |B*/a| (|v| i64))\n", "  (impl (|S*/a| |B*/a|) (def |f*/1| ((x |B*/a|)) -> i64 (|B*/a-v| x))))\n", "(trait (|Top*/Tr| a) (|top*/m| ((x a)) -> i64))\n", "(struct |Box*/S| (|val| i64))\n", "(impl (|Top*/Tr| |Box*/S|) (def |top*/m| ((x |Box*/S|)) -> i64 (|Box*/S-val| x)))\n");
  const auto forms = al_tail(xar_parse_lisp(src));
  const auto py = xar_st_m_rs(src, forms, "py", nullptr);
  const auto ts = xar_st_m_rs(src, forms, "ts", nullptr);
  const auto rs = xar_st_m_rs(src, forms, "rust", nullptr);
  const auto go = xar_st_m_rs(src, forms, "go", nullptr);
  const auto cpp = xar_st_m_rs(src, forms, "cpp", nullptr);
  const auto st_ok = (al_equal(xar_strip_blk_cmts("a  /* c1 */  /* c2 */  d"), "a  d") &&
    al_equal(xar_strip_blk_cmts("  /* c1 */  b  /* c2 */  d"), "b  d") &&
    al_equal(xar_strip_blk_cmts("  /* c1 */  b"), "  b") &&
    al_equal(xar_strip_blk_cmts("a /* unclosed"), "a /* unclosed"));
  return (al_truthy(st_ok) &&
    xar_st_deep_ifcond_ok() &&
    al_truthy(xar_has_all(py, "class M__SStarDivA[A](Protocol):", "class TopStarDivTr[A](Protocol):")) &&
    al_truthy(xar_has_all(
      ts,
      "export interface SStarDivA<A = unknown> {",
      "export interface TopStarDivTr<A = unknown> {"
    )) &&
    (!(al_truthy(xar_str_contains_p(ts, "sStar.A")))) &&
    (!(al_truthy(xar_str_contains_p(ts, "topStar.TopStarDivTr")))) &&
    al_truthy(xar_has_all(rs, "pub trait SStarDivA {", "pub trait TopStarDivTr {")) &&
    (!(al_truthy(xar_str_contains_p(rs, "crate::s_star_::")))) &&
    (!(al_truthy(xar_str_contains_p(rs, "crate::top_star_::")))) &&
    al_truthy(xar_has_all(
      go,
      "type M__SStarDivA[A any] interface {",
      "type TopStarDivTr[A any] interface {"
    )) &&
    al_truthy(xar_has_all(
      cpp,
      "struct BStarDivA;",
      "concept SStarDivA =",
      "struct BoxStarDivS;",
      "concept TopStarDivTr ="
    )) &&
    (!(al_truthy(xar_str_contains_p(cpp, "s_star_::")))) &&
    (!(al_truthy(xar_str_contains_p(cpp, "top_star_::")))));
}

/// Alien source exercising every Wave-T9B typing form: effect-parameterized `struct`/`data`/`type`
/// declarations and their `!io` applications, plus all six length-indexed vector annotations.
[[nodiscard]] AlVal xar_st_t9b_src() {
  return al_cat("(struct (Router !e) (id i64))\n", "(struct (Route v w !e) (k v) (val w))\n", "(data (Res a !e) (Ok (v a)) (Err (m str)))\n", "(type RouterIo (Router !io))\n", "(type RouterPure (Router ()))\n", "(type RouteIo (Route str i64 !io))\n", "(type RouteFs (Route str i64 (!io !fs)))\n", "(type ResIo (Res i64 !io))\n", "(type Cells (f64-vec 4))\n", "(type Tags (vec str 3))\n", "(type Mask (u8-vec 8))\n", "(type Counts (i64-vec 5))\n", "(type Mixf (f32-vec 6))\n", "(type Idx (i32-vec 7))\n", "(type Grid (vec (vec i64 2) 3))\n", "(struct Board (cells (f64-vec 4)) (tags (vec str 3)))\n", "(def t9b-router-id ((r (Router !io))) -> i64 (Router-id r))\n", "(def t9b-route-key ((r (Route str i64 !io))) -> str (Route-k r))\n", "(def t9b-board-cells ((b Board)) -> (f64-vec 4) (Board-cells b))\n", "(def t9b-tag-count ((ts (vec str 3))) -> i64 (len ts))\n", "(def t9b-cells-len ((cs (f64-vec 4))) -> i64 (len cs))\n", "(def t9b-mask-len ((m (u8-vec 8))) -> i64 (len m))\n", "(def t9b-grid-rows ((g (vec (vec i64 2) 3))) -> i64 (len g))\n", "(def t9b-demo () -> i64\n", "  (+ (+ (t9b-tag-count (vec \"a\" \"b\" \"c\")) (t9b-cells-len (vec 1.0 2.0 3.0 4.0)))\n", "     (t9b-mask-len (vec 1 2 3 4 5 6 7 8))))\n");
}

