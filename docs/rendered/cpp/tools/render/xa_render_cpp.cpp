// [Alien pure view (cpp) | 152 fns, 0 structs | 0 effectful]

#include <any>
#include <concepts>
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
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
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
template <typename M> inline auto al_map_keys(const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; }) {
    std::vector<typename DM::key_type> out; out.reserve(m.size());
    for (const auto& kv : m) out.push_back(kv.first);
    return out;
  } else { (void)m; return std::vector<AlVal>{}; }
}
inline AlVal al_apply(const AlVal&, const AlVal&) { return {}; }
[[noreturn]] inline AlVal al_error(const AlVal& msg) { throw std::runtime_error(al_str(msg)); }
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
template <typename F> inline AlVal al_catch_return(F&& fn) { try { return fn(); } catch (const AlVal& v) { return v; } }
[[noreturn]] inline AlVal al_return_val(AlVal v) { throw v; }
template <typename F> inline AlVal al_future(F&& fn) { return fn(); }
inline AlVal al_quasiquote(AlVal x) { return x; }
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

[[nodiscard]] AlVal xar_cpp_render_ret_type_tp(auto ty, auto kw, auto env, auto stbl, auto tpset);
[[nodiscard]] std::string xar_cpp_trait_name_in(std::string traw, auto env, auto stbl, auto kw);
[[nodiscard]] std::string xar_cpp_concept_args(auto params, std::string mraw, auto kw, XarStrlist acc);
[[nodiscard]] std::string xar_cpp_render_impl_defs(auto ds, auto env, auto stbl, XarStrlist acc);
[[nodiscard]] bool xar_cpp_bounds_outside_p(auto bounds, std::string cm, auto env, auto stbl);
[[nodiscard]] bool xar_cpp_cs_outside_p(auto cs, std::string cm, auto env, auto stbl);
[[nodiscard]] XarStrlist xar_cpp_tparam_entries(auto tvars, auto bounds, auto env, auto stbl, auto kw, auto with_defaults, auto multi, XarStrlist acc);
[[nodiscard]] AlVal xar_cpp_trim_spaces(auto s);
[[nodiscard]] AlVal xar_cpp_last_colons(auto s, auto i, auto n, auto last);
[[nodiscard]] AlVal xar_cpp_render_typed_expr(auto expr, auto rty, auto env, auto stbl);
[[nodiscard]] AlVal xar_cpp_binding_ty(auto nm, auto stbl);
[[nodiscard]] AlVal xar_cpp_ret_needs_narrow_p(auto expr, auto rty, auto s, auto env, auto stbl);
[[nodiscard]] std::string xar_cpp_render_compound_call(auto expr, std::string hn, auto args, int64_t n, auto env, auto stbl);
[[nodiscard]] AlVal xar_cpp_render_expr(auto expr, auto env, auto stbl);

/// Build 2-space indentation strings in 8-space chunks for C++20 nesting depths beyond the fast-path cache.
[[nodiscard]] AlVal xar_cpp_spaces_loop(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return al_bytes_concat(acc);
  } else if (n >= int64_t{4}) {
    return xar_cpp_spaces_loop(al_fx_sub(n, int64_t{4}), al_cons("        ", acc));
  } else {
    return xar_cpp_spaces_loop(al_fx_sub(n, int64_t{1}), al_cons("  ", acc));
  }
}

/// Return 2-space indentation for a C++20 nesting level, fast-pathing depths 0..8 and capping at 256 levels.
[[nodiscard]] AlVal xar_cpp_indent(auto lvl) {
  const auto clvl = al_if((lvl > int64_t{256}), [&]() { return int64_t{256}; }, [&]() { return lvl; });
  const auto xar_case_k = clvl;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return "";
      }
      case int64_t{1}:
      {
        return "  ";
      }
      case int64_t{2}:
      {
        return "    ";
      }
      case int64_t{3}:
      {
        return "      ";
      }
      case int64_t{4}:
      {
        return "        ";
      }
      case int64_t{5}:
      {
        return "          ";
      }
      case int64_t{6}:
      {
        return "            ";
      }
      case int64_t{7}:
      {
        return "              ";
      }
      case int64_t{8}:
      {
        return "                ";
      }
      default: break;
    }
  }
  return xar_cpp_spaces_loop(clvl, nullptr);
}

/// Format a byte as a 3-digit C++ octal escape `\NNN` (immune to greedy hex-escape continuation).
[[nodiscard]] AlVal xar_cpp_oct_byte(auto cc) {
  return al_cat("\\", al_bytes_byte(al_fx_add(int64_t{48}, (al_shr(cc, int64_t{6}) & int64_t{7}))), al_bytes_byte(al_fx_add(int64_t{48}, (al_shr(cc, int64_t{3}) & int64_t{7}))), al_bytes_byte(al_fx_add(int64_t{48}, (cc & int64_t{7}))));
}

/// Check whether byte sequence at `i` in `s` is a UTF-8 bidirectional control character (`-Wbidi-chars`).
[[nodiscard]] AlVal xar_cpp_bidi_len(auto s, auto i, auto n) {
  const auto c0 = al_at(s, i);
  if ((c0 == int64_t{216}) &&
    (al_fx_add(i, int64_t{1}) < n) &&
    (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{156})) {
    return int64_t{2};
  } else if ((c0 == int64_t{226}) && (al_fx_add(i, int64_t{2}) < n)) {
    const auto c1 = al_at(s, al_fx_add(i, int64_t{1}));
    const auto c2 = al_at(s, al_fx_add(i, int64_t{2}));
    if ((c1 == int64_t{128}) &&
      ((c2 == int64_t{142}) ||
        (c2 == int64_t{143}) ||
        ((c2 >= int64_t{170}) && (c2 <= int64_t{174})))) {
      return int64_t{3};
    } else if ((c1 == int64_t{129}) && (c2 >= int64_t{166}) && (c2 <= int64_t{169})) {
      return int64_t{3};
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// Format `k` consecutive raw bytes starting at `i` as 3-digit C++ octal escapes (used for UTF-8 bidi chars).
[[nodiscard]] AlVal xar_cpp_oct_span(auto s, auto i, auto k, auto acc) {
  if (k <= int64_t{0}) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_cpp_oct_span(
      s,
      al_fx_add(i, int64_t{1}),
      al_fx_sub(k, int64_t{1}),
      al_cons(xar_cpp_oct_byte(al_at(s, i)), acc)
    );
  }
}

/// Tail-recursively escape a byte string into a lossless C++20 double-quoted literal, escaping `? ?` and bidi chars and tracking embedded NUL bytes.
[[nodiscard]] AlVal xar_cpp_escape_str_loop(auto s, auto i, auto n, auto seg, auto acc, auto has_nul) {
  if (i >= n) {
    const auto acc2 = xar_cge_flush(s, seg, i, acc);
    const auto lit = al_bytes_concat(al_cons("\"", al_reverse(al_cons("\"", acc2))));
    if (al_truthy(has_nul)) {
      return al_cat("std::string(", lit, ", ", al_str(n), ")");
    } else {
      return lit;
    }
  } else {
    const auto cc = al_at(s, i);
    if (cc < int64_t{128}) {
      if ((cc == int64_t{34}) || (cc == int64_t{92}) || (cc < int64_t{32}) || (cc == int64_t{127})) {
        return xar_cpp_escape_str_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(i, int64_t{1}),
          al_cons(xar_cpp_esc_ascii(cc), xar_cge_flush(s, seg, i, acc)),
          al_or(has_nul, [&]() -> AlVal { return (cc == int64_t{0}); })
        );
      } else if ((cc == int64_t{63}) &&
        (i > int64_t{0}) &&
        (al_at(s, al_fx_sub(i, int64_t{1})) == int64_t{63})) {
        return xar_cpp_escape_str_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(i, int64_t{1}),
          al_cons("\\?", xar_cge_flush(s, seg, i, acc)),
          has_nul
        );
      } else {
        return xar_cpp_escape_str_loop(s, al_fx_add(i, int64_t{1}), n, seg, acc, has_nul);
      }
    } else {
      const auto bk = xar_cpp_bidi_len(s, i, n);
      if (bk > int64_t{0}) {
        return xar_cpp_escape_str_loop(
          s,
          al_fx_add(i, bk),
          n,
          al_fx_add(i, bk),
          al_cons(xar_cpp_oct_span(s, i, bk, nullptr), xar_cge_flush(s, seg, i, acc)),
          has_nul
        );
      } else {
        const auto k = xar_utf8_seq_len(s, i, n);
        if (k > int64_t{0}) {
          return xar_cpp_escape_str_loop(s, al_fx_add(i, k), n, seg, acc, has_nul);
        } else {
          return xar_cpp_escape_str_loop(
            s,
            al_fx_add(i, int64_t{1}),
            n,
            al_fx_add(i, int64_t{1}),
            al_cons(xar_cpp_oct_byte(cc), xar_cge_flush(s, seg, i, acc)),
            has_nul
          );
        }
      }
    }
  }
}

/// Wrap a byte string in a lossless C++20 string literal (`std::string("...", len)` when NUL is present).
[[nodiscard]] AlVal xar_cpp_escape_str(auto s) {
  return xar_cpp_escape_str_loop(s, int64_t{0}, al_len(s), int64_t{0}, nullptr, nullptr);
}

/// Test whether `s` ends with `\` optionally followed by horizontal spaces/tabs (C++20 Phase-2 line splice trigger).
[[nodiscard]] AlVal xar_cpp_ends_with_bs_p(auto s, auto i) {
  if (i < int64_t{0}) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_at(s, i);
    return ((c == int64_t{32}) || (c == int64_t{9}) || (c == int64_t{11}) || (c == int64_t{12}));
  }())) {
    return xar_cpp_ends_with_bs_p(s, al_fx_sub(i, int64_t{1}));
  } else {
    return (al_at(s, i) == int64_t{92});
  }
}

/// Sanitize C++20 comment text: strip line breaks/NUL/bad UTF-8/bidi chars, break `? ?` trigraphs and block delimiters.
[[nodiscard]] AlVal xar_cpp_sanitize_comment_loop(auto s, auto i, auto n, auto seg, auto is_block, auto acc) {
  if (i >= n) {
    const auto out = al_if((al_is_null(acc) && (seg == int64_t{0})), [&]() { return s; }, [&]() { return al_bytes_concat(al_reverse(xar_cge_flush(s, seg, i, acc))); });
    if ((!al_truthy(is_block)) &&
      al_truthy(xar_cpp_ends_with_bs_p(out, al_fx_sub(al_len(out), int64_t{1})))) {
      return al_cat(out, " //");
    } else {
      return out;
    }
  } else {
    const auto cc = al_at(s, i);
    if (cc == int64_t{0}) {
      return xar_cpp_sanitize_comment_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        is_block,
        al_cons("?", xar_cge_flush(s, seg, i, acc))
      );
    } else if ((cc == int64_t{10}) || (cc == int64_t{13})) {
      return xar_cpp_sanitize_comment_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        is_block,
        al_cons(" ", xar_cge_flush(s, seg, i, acc))
      );
    } else if ((cc == int64_t{63}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{63})) {
      return xar_cpp_sanitize_comment_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        is_block,
        al_cons("? ", xar_cge_flush(s, seg, i, acc))
      );
    } else if (al_truthy(is_block) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      al_truthy([&]() -> AlVal {
        const auto d = al_at(s, al_fx_add(i, int64_t{1}));
        return (((cc == int64_t{42}) && (d == int64_t{47})) || ((cc == int64_t{47}) && (d == int64_t{42})));
      }())) {
      return xar_cpp_sanitize_comment_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        is_block,
        al_cons(" ", xar_cge_flush(s, seg, al_fx_add(i, int64_t{1}), acc))
      );
    } else if ((cc == int64_t{226}) &&
      (al_fx_add(i, int64_t{2}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{128}) &&
      ((al_at(s, al_fx_add(i, int64_t{2})) == int64_t{168}) ||
        (al_at(s, al_fx_add(i, int64_t{2})) == int64_t{169}))) {
      return xar_cpp_sanitize_comment_loop(
        s,
        al_fx_add(i, int64_t{3}),
        n,
        al_fx_add(i, int64_t{3}),
        is_block,
        al_cons(" ", xar_cge_flush(s, seg, i, acc))
      );
    } else if (cc >= int64_t{128}) {
      const auto bk = xar_cpp_bidi_len(s, i, n);
      if (bk > int64_t{0}) {
        return xar_cpp_sanitize_comment_loop(
          s,
          al_fx_add(i, bk),
          n,
          al_fx_add(i, bk),
          is_block,
          al_cons("?", xar_cge_flush(s, seg, i, acc))
        );
      } else {
        const auto k = xar_utf8_seq_len(s, i, n);
        if (k > int64_t{0}) {
          return xar_cpp_sanitize_comment_loop(s, al_fx_add(i, k), n, seg, is_block, acc);
        } else {
          return xar_cpp_sanitize_comment_loop(
            s,
            al_fx_add(i, int64_t{1}),
            n,
            al_fx_add(i, int64_t{1}),
            is_block,
            al_cons("?", xar_cge_flush(s, seg, i, acc))
          );
        }
      }
    } else {
      return xar_cpp_sanitize_comment_loop(s, al_fx_add(i, int64_t{1}), n, seg, is_block, acc);
    }
  }
}

/// Make arbitrary text safe inside a C++20 single-line or block comment, preventing Phase-2 `\` line splicing and `-Werror` warnings.
[[nodiscard]] AlVal xar_cpp_sanitize_comment(auto s, auto is_block) {
  return xar_cpp_sanitize_comment_loop(s, int64_t{0}, al_len(s), int64_t{0}, is_block, nullptr);
}

/// Format sanitized docblock lines with `/// ` prefixes for C++20 while neutralizing trailing `\` splices, trigraphs, and bidi chars.
[[nodiscard]] AlVal xar_cpp_render_doc_prefix_loop(auto lines, auto acc) {
  if (al_is_null(lines)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto clean = xar_cpp_sanitize_comment(al_head(lines), nullptr);
    const auto ln = al_if(al_truthy(xar_doc_blank_line_p(clean)), [&]() { return "///\n"; }, [&]() { return al_cat("/// ", clean, "\n"); });
    return xar_cpp_render_doc_prefix_loop(al_tail(lines), al_cons(ln, acc));
  }
}

/// Look up and render the scanned C++20 `///` docblock for an indexed declaration when present.
[[nodiscard]] AlVal xar_cpp_render_docblock_for(auto f, auto docmap, auto doc_pfx, auto idx) {
  if (al_is_null(docmap) ||
    (al_len(doc_pfx) == int64_t{0}) ||
    (!al_truthy(xar_docblock_form_p(f)))) {
    return "";
  } else {
    const auto lines = al_get(docmap, al_cat(doc_pfx, al_str(idx)));
    if (al_is_null(lines)) {
      return "";
    } else {
      return xar_cpp_render_doc_prefix_loop(lines, nullptr);
    }
  }
}

/// Format a C++20 `--annotate` line comment safely neutralized against Phase-2 `\` line splicing and `-Werror` warnings.
[[nodiscard]] AlVal xar_cpp_annotate_line(auto form) {
  if (al_truthy(xar_t11_synth_def_p(form))) {
    return "";
  } else {
    const auto raw = al_format_sexp(xar_t11_src_view(form));
    const auto cmp = xar_compact_str_loop(raw, int64_t{0}, al_len(raw), int64_t{0}, nullptr, nullptr);
    return al_cat("// Alien: ", xar_cpp_sanitize_comment(cmp, nullptr), "\n");
  }
}

/// Replace raw NUL and invalid UTF-8 bytes outside string literals with `?` so g++ accepts all comments cleanly.
[[nodiscard]] AlVal xar_cpp_fix_utf8(auto s) {
  return xar_go_fix_utf8(s);
}

/// Return the set of C++20 reserved keywords, alternative operator tokens, prelude/std names, and standard C macros that identifiers must avoid.
[[nodiscard]] AlMap xar_cpp_kw_map() {
  return xar_list_to_set(
    al_list(
      "alignas",
      "alignof",
      "and",
      "and_eq",
      "asm",
      "auto",
      "bitand",
      "bitor",
      "bool",
      "break",
      "case",
      "catch",
      "char",
      "char8_t",
      "char16_t",
      "char32_t",
      "class",
      "compl",
      "concept",
      "const",
      "consteval",
      "constexpr",
      "constinit",
      "const_cast",
      "continue",
      "co_await",
      "co_return",
      "co_yield",
      "decltype",
      "default",
      "delete",
      "do",
      "double",
      "dynamic_cast",
      "else",
      "enum",
      "explicit",
      "export",
      "extern",
      "false",
      "final",
      "float",
      "for",
      "friend",
      "goto",
      "if",
      "import",
      "inline",
      "int",
      "long",
      "module",
      "mutable",
      "namespace",
      "new",
      "noexcept",
      "not",
      "not_eq",
      "nullptr",
      "operator",
      "or",
      "or_eq",
      "override",
      "private",
      "protected",
      "public",
      "register",
      "reinterpret_cast",
      "requires",
      "return",
      "short",
      "signed",
      "sizeof",
      "static",
      "static_assert",
      "static_cast",
      "struct",
      "switch",
      "template",
      "this",
      "thread_local",
      "throw",
      "true",
      "try",
      "typedef",
      "typeid",
      "typename",
      "union",
      "unsigned",
      "using",
      "virtual",
      "void",
      "volatile",
      "wchar_t",
      "while",
      "xor",
      "xor_eq",
      "main",
      "std",
      "AlVal",
      "AlSym",
      "AlPid",
      "AlPair",
      "AlMap",
      "AlBox",
      "errno",
      "NULL",
      "EOF",
      "stdin",
      "stdout",
      "stderr",
      "INT8_MIN",
      "INT8_MAX",
      "UINT8_MAX",
      "INT16_MIN",
      "INT16_MAX",
      "UINT16_MAX",
      "INT32_MIN",
      "INT32_MAX",
      "UINT32_MAX",
      "INT64_MIN",
      "INT64_MAX",
      "UINT64_MAX",
      "INT64_C",
      "UINT64_C",
      "SIZE_MAX",
      "PTRDIFF_MIN",
      "PTRDIFF_MAX",
      "INTPTR_MIN",
      "INTPTR_MAX",
      "UINTPTR_MAX",
      "NAN",
      "INFINITY",
      "HUGE_VAL",
      "linux",
      "unix",
      "major",
      "minor",
      "assert",
      "offsetof",
      "exp"
    )
  );
}

/// List all `al_*` and `sexp` C++20 runtime helper functions emitted selectively on demand.
[[nodiscard]] XarStrlist xar_cpp_helper_names() {
  return al_list(
    "sexp",
    "al_sym",
    "al_list",
    "al_is_null",
    "al_list_empty",
    "al_truthy",
    "al_and",
    "al_or",
    "al_if",
    "al_first_val",
    "al_unbox",
    "al_div",
    "al_mod",
    "al_shl",
    "al_shr",
    "al_f64_fma",
    "al_f32_fma",
    "al_f64_floor",
    "al_f64_ceil",
    "al_f64_trunc",
    "al_f16_widen",
    "al_f16_narrow",
    "al_fx_add",
    "al_fx_sub",
    "al_fx_mul",
    "al_fx_div",
    "al_fx_neg",
    "al_neg",
    "al_eq",
    "al_equal",
    "al_cons",
    "al_head",
    "al_tail",
    "al_list_head_or",
    "al_is_pair",
    "al_is_vec",
    "al_is_sym",
    "al_is_str",
    "al_is_int",
    "al_is_f64",
    "al_is_map",
    "al_is_list",
    "al_is_future",
    "al_is_pid",
    "al_is_fn",
    "al_at",
    "al_at_c",
    "al_nth",
    "al_vec_ref",
    "al_vec_get_or",
    "al_vec_from_list",
    "al_vec_sum",
    "al_i64_vec_from_list",
    "al_f64_vec_from_list",
    "al_f32_vec_from_list",
    "al_i32_vec_from_list",
    "al_u8_vec_from_list",
    "al_vec_set",
    "al_vec_push",
    "al_vec_dot",
    "al_vec_make",
    "al_i32_vec_make",
    "al_i64_vec_make",
    "al_f64_vec_make",
    "al_f32_vec_make",
    "al_u8_vec_make",
    "al_u8_vec_find",
    "al_append",
    "al_member",
    "al_assoc",
    "al_len",
    "al_sub",
    "al_int",
    "al_f64",
    "al_str",
    "al_cat",
    "al_get",
    "al_map_get_or",
    "al_map_fold",
    "al_put",
    "al_has",
    "al_del",
    "al_map_keys",
    "al_map_vals",
    "al_apply",
    "al_assert",
    "al_error",
    "al_big_int",
    "al_nan",
    "al_inf",
    "al_catch_return",
    "al_return_val",
    "al_future",
    "al_force",
    "al_recv",
    "al_recv_timeout",
    "al_quasiquote",
    "al_unquote",
    "al_unquote_splice",
    "al_values",
    "al_reverse",
    "al_format_sexp",
    "al_string_join",
    "al_string_downcase",
    "al_string_find",
    "al_string_eq_at",
    "al_string_ref",
    "al_print",
    "al_get_if",
    "al_is",
    "al_narrow",
    "al_sha256",
    "al_hmac_sha256",
    "al_bytes_concat",
    "al_bytes_byte",
    "al_bytes_find_byte",
    "al_bytes_skip_ws",
    "al_bytes_scan_atom",
    "al_bytes_u32_at",
    "al_bytes_u32",
    "al_bytes_u64",
    "al_bytes_u16",
    "al_bytes_i64",
    "al_bytes_write_file",
    "al_bytes_read_file",
    "al_try",
    "al_parse_lisp",
    "al_try_parse_lisp",
    "al_read_file",
    "al_write_file",
    "al_write_stdout",
    "al_write_stderr",
    "al_print_err",
    "al_sys_exec",
    "al_sys_time_ns",
    "al_sys_wall_seconds",
    "al_sys_stat",
    "al_sys_argv",
    "al_sys_env",
    "al_sys_mkdir",
    "al_sys_unlink",
    "al_sys_rmdir",
    "al_sys_exit",
    "al_sys_getpid",
    "al_sys_sleep_ms",
    "al_self",
    "al_make_pid",
    "al_spawn",
    "al_send",
    "al_monitor",
    "al_node_listen",
    "al_node_connect",
    "al_node_send",
    "al_pmap",
    "al_pfold",
    "al_abs",
    "al_min",
    "al_max",
    "al_sqrt",
    "al_floor",
    "al_ceil",
    "al_round",
    "al_jit_call"
  );
}

/// Return C++20 standard types, prelude types, and runtime helper names that user definitions must not shadow.
[[nodiscard]] XarStrset xar_cpp_internal_names() {
  return xar_list_to_set(
    xar_append_fast(
      al_list(
        "AlVal",
        "AlSym",
        "AlPid",
        "AlPair",
        "AlMap",
        "AlBox",
        "std",
        "main",
        "int8_t",
        "int16_t",
        "int32_t",
        "int64_t",
        "uint8_t",
        "uint16_t",
        "uint32_t",
        "uint64_t",
        "size_t",
        "ptrdiff_t",
        "nullptr_t"
      ),
      xar_cpp_helper_names()
    )
  );
}

/// Eliminate reserved `__` double-underscore sequences inside a C++20 identifier candidate (`[lex.name]`).
[[nodiscard]] AlVal xar_cpp_no_dunder_loop(auto s, auto i, auto n, auto seg, auto acc) {
  if (i >= n) {
    if (al_is_null(acc) && (seg == int64_t{0})) {
      return s;
    } else {
      return al_bytes_concat(al_reverse(xar_cge_flush(s, seg, i, acc)));
    }
  } else if ((al_at(s, i) == int64_t{95}) &&
    (al_fx_add(i, int64_t{1}) < n) &&
    (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{95})) {
    return xar_cpp_no_dunder_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(i, int64_t{1}),
      al_cons("_x", xar_cge_flush(s, seg, i, acc))
    );
  } else {
    return xar_cpp_no_dunder_loop(s, al_fx_add(i, int64_t{1}), n, seg, acc);
  }
}

/// Ensure a C++ identifier is non-empty, avoids reserved `__` / `_[A-Z]` / leading digits, and avoids C++ keywords and C macros.
[[nodiscard]] AlVal xar_cpp_fix_head(auto s, auto kw) {
  const auto s0 = al_if(((al_len(s) == int64_t{0}) || al_truthy(xar_cpp_all_under_p(s, int64_t{0}, al_len(s)))), [&]() { return "v_"; }, [&]() { return s; });
  const auto s1 = al_if((al_string_find(s0, "__", int64_t{0}) >= int64_t{0}), [&]() { return xar_cpp_no_dunder_loop(s0, int64_t{0}, al_len(s0), int64_t{0}, nullptr); }, [&]() { return s0; });
  const auto c0 = al_at_c<0>(s1);
  const auto s2 = [&]() -> AlVal {
    if ((c0 >= int64_t{48}) && (c0 <= int64_t{57})) {
      return al_cat("v_", s1);
    } else if ((c0 == int64_t{95}) &&
      (al_len(s1) > int64_t{1}) &&
      al_truthy([&]() -> AlVal {
        const auto c1 = al_at_c<1>(s1);
        return ((c1 >= int64_t{65}) && (c1 <= int64_t{90}));
      }())) {
      return al_cat("v", s1);
    } else {
      return s1;
    }
  }();
  if (al_has(kw, s2)) {
    return al_cat(s2, "_");
  } else {
    return s2;
  }
}

/// Compute the base snake_case C++ identifier for a raw symbol, preserving qualified `mod/member` as `mod::member`.
[[nodiscard]] AlVal xar_cpp_sanitize_ident_base(auto raw, auto kw) {
  if (al_equal(raw, "_")) {
    return "_";
  } else {
    const auto n = al_len(raw);
    const auto sl = [&]() -> AlVal {
      if (al_equal(raw, "/") ||
        al_equal(raw, "fx/") ||
        al_equal(raw, "f64/") ||
        al_equal(raw, "/=") ||
        (al_bytes_find_byte(raw, int64_t{0}, int64_t{47}) < int64_t{0})) {
        return int64_t{-1};
      } else {
        return xar_last_slash_loop(raw, int64_t{0}, n, int64_t{-1});
      }
    }();
    if ((sl > int64_t{0}) &&
      (al_fx_add(sl, int64_t{1}) < n) &&
      al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, int64_t{0}, sl), kw))) {
      const auto pfx = al_sub(raw, int64_t{0}, sl);
      const auto mem = al_sub(raw, al_fx_add(sl, int64_t{1}), n);
      return al_cat(xar_cpp_fmt_mod_path(pfx, kw), "::", xar_cpp_sanitize_ident(mem, kw));
    } else {
      return xar_cpp_fix_head(
        xar_san_loop(raw, int64_t{0}, n, int64_t{0}, nullptr, nullptr, nullptr),
        kw
      );
    }
  }
}

/// Look up the scanned original PascalCase declaration name for `raw` in `curmod` (preserving `IntList`, `GirKernel`, etc.).
[[nodiscard]] AlVal xar_cpp_decl_pascal(auto raw, auto curmod, auto stbl, auto kw) {
  const auto low = al_string_downcase(raw);
  const auto qkey = al_if(al_is_null(curmod), [&]() { return low; }, [&]() { return al_cat(curmod, "/", low); });
  const auto hit = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__pascal_", qkey)); });
  const auto hit2 = al_if((al_is_null(hit) && (!al_is_null(stbl))), [&]() { return al_get(stbl, al_cat("__pascal_", low)); }, [&]() { return hit; });
  const auto base = al_if(al_is_str(hit2), [&]() { return hit2; }, [&]() { return xar_pascal_loop(raw, int64_t{0}, al_len(raw), true, nullptr); });
  return xar_cpp_fix_head(base, kw);
}

/// Collect user-defined function, macro, and `defvar` names across top-level and module forms to guard C++ prelude names.
[[nodiscard]] AlVal xar_cpp_user_defs_loop(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto f = al_head(stk);
    const auto rest = al_tail(stk);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xar_cpp_user_defs_loop(rest, acc);
    } else if ((al_eq(al_head(f), al_sym("def")) ||
        al_eq(al_head(f), al_sym("defun")) ||
        al_eq(al_head(f), al_sym("def-")) ||
        al_eq(al_head(f), al_sym("defun-local"))) &&
      al_is_pair(al_tail(f)) &&
      al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
      const auto [_fsym, fraw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
      return xar_cpp_user_defs_loop(rest, al_put(acc, fraw, true));
    } else if ((al_eq(al_head(f), al_sym("defmacro")) || al_eq(al_head(f), al_sym("defvar"))) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f)))) {
      return xar_cpp_user_defs_loop(rest, al_put(acc, al_str(al_head(al_tail(f))), true));
    } else if (al_eq(al_head(f), al_sym("module")) && al_is_pair(al_tail(f))) {
      return xar_cpp_user_defs_loop(xar_append_fast(al_tail(al_tail(f)), rest), acc);
    } else {
      return xar_cpp_user_defs_loop(rest, acc);
    }
  }
}

/// Mark slash-bearing top-level `def`/`defmacro`/`defvar` declarations with `tl:` so they never split as `mod::member`.
[[nodiscard]] AlVal xar_cpp_top_slash_defs_loop(auto forms, auto stbl, auto kw) {
  if (al_is_null(forms)) {
    return kw;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f)))) {
      return xar_cpp_top_slash_defs_loop(rem, stbl, kw);
    } else if ((al_eq(al_head(f), al_sym("def")) ||
        al_eq(al_head(f), al_sym("defun")) ||
        al_eq(al_head(f), al_sym("def-")) ||
        al_eq(al_head(f), al_sym("defun-local"))) &&
      al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
      const auto [_fsym, fraw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
      return xar_cpp_top_slash_defs_loop(
        rem,
        stbl,
        al_if((al_bytes_find_byte(fraw, int64_t{0}, int64_t{47}) >= int64_t{0}), [&]() { return xar_top_slash_mark_one(fraw, stbl, kw); }, [&]() { return kw; })
      );
    } else if ((al_eq(al_head(f), al_sym("defmacro")) || al_eq(al_head(f), al_sym("defvar"))) &&
      al_is_sym(al_head(al_tail(f)))) {
      const auto raw = al_str(al_head(al_tail(f)));
      return xar_cpp_top_slash_defs_loop(
        rem,
        stbl,
        al_if((al_bytes_find_byte(raw, int64_t{0}, int64_t{47}) >= int64_t{0}), [&]() { return xar_top_slash_mark_one(raw, stbl, kw); }, [&]() { return kw; })
      );
    } else {
      return xar_cpp_top_slash_defs_loop(rem, stbl, kw);
    }
  }
}

/// Build the per-program C++20 keyword, `tl:` slash-def, `scache`, and injective mangling table.
[[nodiscard]] AlVal xar_cpp_build_mangle(auto forms, auto stbl) {
  const auto kw00 = al_put(xar_cpp_kw_map(), "qm-on", true);
  const auto kw01 = xar_top_slash_marks(stbl, xar_merge_map(kw00, xar_qual_mods_loop(forms, AlMap{})));
  const auto kw0 = xar_cpp_top_slash_defs_loop(forms, stbl, kw01);
  const auto names0 = xar_collect_syms(forms, nullptr, AlMap{}, nullptr);
  const auto names = xar_append_fast(
    names0,
    xar_synth_ctor_names(forms, xar_name_set(names0, AlMap{}), nullptr)
  );
  const auto udefs = xar_cpp_user_defs_loop(forms, AlMap{});
  const auto inames = xar_cpp_internal_names();
  const auto res0 = al_put(xar_list_to_set(xar_cpp_helper_names()), "_", true);
  const auto taken0 = xar_mark_internal(al_map_keys(inames), res0);
  const auto kw1 = xar_mangle_marks_pfx(al_map_keys(inames), "int: ", kw0);
  const auto [bases, bmap] = xar_cpp_mangle_bases_and_map(names, kw0, AlMap{}, AlMap{});
  const auto [taken, ov, scache] = xar_cpp_mangle_assign2(names, kw0, bases, bmap, taken0, AlMap{}, AlMap{}, udefs);
  return al_put(xar_mangle_marks(al_map_keys(taken), xar_merge_map(kw1, ov)), al_sym("scache"), scache);
}

/// Format a top-level function name for C++20 (`main` is already reserved to `main_` via `xar-cpp-kw-map`).
[[nodiscard]] AlVal xar_cpp_fn_name_for(auto raw, [[maybe_unused]] auto _curmod, auto kw) {
  return xar_cpp_sanitize_ident(raw, kw);
}

/// Resolve a type or ADT variant name to its C++20 PascalCase identifier, qualifying cross-namespace inline modules with `::`.
[[nodiscard]] AlVal xar_cpp_lookup_pascal(auto raw, auto env, auto stbl, auto kw) {
  const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
  const auto [tmod, mem] = xar_resolve_mod_sym(raw, true, env, stbl);
  if (!al_is_null(tmod)) {
    const auto qlow = al_cat(tmod, "/", al_string_downcase(mem));
    const auto hit = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__pascal_", qlow)); });
    const auto mbase = xar_cpp_fix_head(
      al_if(al_is_null(hit), [&]() { return xar_pascal_loop(mem, int64_t{0}, al_len(mem), true, nullptr); }, [&]() { return hit; }),
      kw
    );
    if (al_equal(cm, tmod) && (!(al_truthy(al_get(stbl, "__cpp_erasure"))))) {
      return mbase;
    } else {
      return al_cat(xar_cpp_fmt_mod_path(tmod, kw), "::", mbase);
    }
  } else {
    const auto n = al_len(raw);
    const auto sl = [&]() -> AlVal {
      if (al_equal(raw, "/") ||
        al_equal(raw, "fx/") ||
        al_equal(raw, "f64/") ||
        al_equal(raw, "/=") ||
        (al_bytes_find_byte(raw, int64_t{0}, int64_t{47}) < int64_t{0})) {
        return int64_t{-1};
      } else {
        return xar_last_slash_loop(raw, int64_t{0}, n, int64_t{-1});
      }
    }();
    if ((sl > int64_t{0}) &&
      (al_fx_add(sl, int64_t{1}) < n) &&
      al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, int64_t{0}, sl), kw))) {
      const auto pfx = al_sub(raw, int64_t{0}, sl);
      const auto mem_2 = al_sub(raw, al_fx_add(sl, int64_t{1}), n);
      const auto low = al_string_downcase(raw);
      const auto hit = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__pascal_", low)); });
      const auto mbase = al_if(al_is_null(hit), [&]() { return xar_pascal_loop(mem_2, int64_t{0}, al_len(mem_2), true, nullptr); }, [&]() { return hit; });
      return al_cat(xar_cpp_fmt_mod_path(pfx, kw), "::", xar_cpp_fix_head(mbase, kw));
    } else {
      const auto low = al_string_downcase(raw);
      const auto hit = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__pascal_", low)); });
      const auto base = al_if(al_is_null(hit), [&]() { return xar_pascal_loop(raw, int64_t{0}, al_len(raw), true, nullptr); }, [&]() { return hit; });
      return xar_cpp_fix_head(base, kw);
    }
  }
}

/// Resolve a symbol reference in C++20 by checking local bindings, inline namespaces (`mod::fn`), and injective mangling.
[[nodiscard]] AlVal xar_cpp_env_lookup(auto raw, auto env, auto stbl) {
  const auto hit = al_get(xar_env_rmap(env), raw);
  if (al_truthy(hit)) {
    return hit;
  } else {
    const auto kw = xar_env_kw(env);
    const auto cm = xar_env_curmod(env);
    if ((al_bytes_find_byte(raw, int64_t{0}, int64_t{47}) < int64_t{0}) &&
      al_truthy([&]() -> AlVal {
        const auto uq = xar_env_unqual(env);
        return (al_is_null(uq) || (!(al_has(uq, al_string_downcase(raw)))));
      }())) {
      return xar_cpp_sanitize_ident(raw, kw);
    } else {
      const auto [tmod, mem] = xar_resolve_mod_sym(raw, nullptr, env, stbl);
      if (!al_is_null(tmod)) {
        const auto mfn = xar_cpp_sanitize_ident(mem, kw);
        if ((!al_is_null(cm)) && al_equal(cm, tmod)) {
          return mfn;
        } else {
          return al_cat(xar_cpp_fmt_mod_path(tmod, kw), "::", mfn);
        }
      } else {
        return xar_cpp_sanitize_ident(raw, kw);
      }
    }
  }
}

/// Pre-register top-level or module function names in the C++20 used-identifier set before rendering bodies.
[[nodiscard]] AlVal xar_cpp_collect_top_defs(auto forms, auto kw, auto curmod, auto used) {
  if (al_is_null(forms)) {
    return used;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (xar_proper_list_len(f) >= int64_t{3}) &&
      (((al_eq(al_head(f), al_sym("defun")) ||
            al_eq(al_head(f), al_sym("defun-local")) ||
            al_eq(al_head(f), al_sym("def")) ||
            al_eq(al_head(f), al_sym("def-"))) &&
          al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) ||
        (al_eq(al_head(f), al_sym("defmacro")) && al_is_sym(al_head(al_tail(f)))))) {
      const auto [_fsym, fraw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
      return xar_cpp_collect_top_defs(
        rem,
        kw,
        curmod,
        al_put(used, xar_cpp_fn_name_for(fraw, curmod, kw), true)
      );
    } else {
      return xar_cpp_collect_top_defs(rem, kw, curmod, used);
    }
  }
}

/// Populate the C++20 lexical rename map with top-level/module function and macro bindings.
[[nodiscard]] AlVal xar_cpp_seed_def_names(auto forms, auto rmap, auto kw, auto curmod) {
  if (al_is_null(forms)) {
    return rmap;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (xar_proper_list_len(f) >= int64_t{3}) &&
      (((al_eq(al_head(f), al_sym("def")) ||
            al_eq(al_head(f), al_sym("defun")) ||
            al_eq(al_head(f), al_sym("def-")) ||
            al_eq(al_head(f), al_sym("defun-local"))) &&
          al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) ||
        (al_eq(al_head(f), al_sym("defmacro")) && al_is_sym(al_head(al_tail(f)))))) {
      const auto [_fsym, raw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
      return xar_cpp_seed_def_names(
        al_tail(forms),
        al_put(rmap, raw, xar_cpp_fn_name_for(raw, curmod, kw)),
        kw,
        curmod
      );
    } else {
      return xar_cpp_seed_def_names(al_tail(forms), rmap, kw, curmod);
    }
  }
}

/// Seed a C++20 scope environment with top-level or namespace definition names and used-identifier reservations.
[[nodiscard]] AlVal xar_cpp_env_seed_top_defs(auto forms, auto env) {
  const auto kw = xar_env_kw(env);
  const auto cm = xar_env_curmod(env);
  const auto u1 = xar_cpp_collect_top_defs(forms, kw, cm, xar_env_used(env));
  const auto rm = xar_cpp_seed_def_names(forms, xar_env_rmap(env), kw, cm);
  return std::vector<AlVal>{rm, u1, kw, cm, xar_env_aliases(env), xar_env_unqual(env)};
}

/// Pick a collision-free C++20 template parameter name, preferring `<Base>T` (e.g. `OkT`, `ErrT`) before numeric suffixes.
[[nodiscard]] AlVal xar_cpp_tparam_fresh(auto base, auto taken) {
  const auto cand_t = al_cat(base, "T");
  if (!(al_has(taken, cand_t))) {
    return cand_t;
  } else {
    return xar_tparam_fresh(base, int64_t{2}, taken);
  }
}

/// Insert a list of string names into a `taken` set map.
[[nodiscard]] AlVal xar_cpp_add_str_set(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    return xar_cpp_add_str_set(al_tail(xs), al_put(m, al_head(xs), true));
  }
}

/// Disambiguate C++20 template type parameters against prelude types, scope type declarations, and declaring struct/variant names.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_cpp_disambig_tparams_loop(auto tps, auto kw, auto taken, auto acc_vs, auto tpmap) {
  if (al_is_null(tps)) {
    return std::make_tuple(al_reverse(acc_vs), tpmap);
  } else {
    const auto tp = al_head(tps);
    const auto base = xar_cpp_pascal_ident(tp, kw);
    const auto chosen = al_if(al_has(taken, base), [&]() { return xar_cpp_tparam_fresh(base, taken); }, [&]() { return base; });
    const auto ntaken = al_put(taken, chosen, true);
    const auto ntpmap = al_if(al_has(tpmap, tp), [&]() { return tpmap; }, [&]() { return al_put(tpmap, tp, chosen); });
    return xar_cpp_disambig_tparams_loop(al_tail(tps), kw, ntaken, al_cons(chosen, acc_vs), ntpmap);
  }
}

/// Convert C++20 generic header parameters into distinct `typename` names that never shadow declared structs, ADTs, or variants.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_cpp_disambig_tparams(auto tps, auto kw, auto env, auto stbl, auto extra_names) {
  const auto [vtps, _evs] = xar_partition_tparams(tps);
  if (al_is_null(vtps)) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
    const auto top_ts = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__cpp_decl_types_top"); });
    const auto mod_ts = al_if((al_is_null(stbl) || al_is_null(cm)), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__cpp_decl_types_", cm)); });
    const auto t0 = al_if(al_is_null(top_ts), [&]() { return AlMap{}; }, [&]() { return top_ts; });
    const auto t1 = al_if(al_is_null(mod_ts), [&]() { return t0; }, [&]() { return xar_merge_map(t0, mod_ts); });
    const auto t2 = xar_cpp_add_str_set(
      al_list("AlVal", "AlSym", "AlPid", "AlPair", "AlMap", "AlBox", "Std"),
      t1
    );
    const auto taken = xar_cpp_add_str_set(extra_names, t2);
    return xar_cpp_disambig_tparams_loop(vtps, kw, taken, nullptr, AlMap{});
  }
}

/// Resolve explicitly qualified projection owners through module import aliases.
// local
[[nodiscard]] AlVal xar_cpp_projection_owner(auto ty, auto env, auto stbl) {
  if (al_truthy(stbl) && al_is_pair(ty) && al_is_sym(al_head(ty))) {
    const auto raw = al_string_downcase(al_str(al_head(ty)));
    const auto home = xar_key_mod(raw);
    if (al_truthy(home)) {
      const auto aliases = al_if(al_truthy(env), [&]() { return xar_env_aliases(env); }, [&]() { return nullptr; });
      return al_get(stbl, al_cat("__t15_assoc_", al_if(al_truthy(aliases), [&]() { return al_map_get_or(aliases, home, home); }, [&]() { return home; }), "/", xar_key_base(raw)));
    } else {
      return xar_t15_projection_trait(ty, stbl);
    }
  } else {
    return nullptr;
  }
}

/// Spell a projection as a member of its owning trait specialization.
// local
[[nodiscard]] std::string xar_cpp_render_projection(auto ty, auto owner, auto kw, auto env, auto stbl, auto tpset) {
  const auto tname = xar_cpp_trait_name_in(al_str(owner), env, stbl, kw);
  const auto aname = xar_cpp_pascal_ident(xar_key_base(al_str(al_head(ty))), kw);
  const auto targs = xar_strip_blk_cmts_list(
    xar_cpp_render_type_list(al_tail(ty), kw, env, stbl, tpset, nullptr),
    nullptr
  );
  return al_cat("typename ", tname, "<", al_string_join(targs, ", "), ">::", aname);
}

/// Compare specialization arguments after resolving source aliases in the impl's scope.
[[nodiscard]] std::string xar_cpp_erased_t15_impl_key(auto rec, std::string owner, auto st) {
  const auto f = xar_impl_rec_form(rec);
  const auto kw = xar_cpp_kw_map();
  const auto env = xar_impl_rec_env(rec, std::vector<AlVal>{AlMap{}, AlMap{}, kw});
  const auto inner = al_put(al_put(al_put(st, "scope", al_or(xar_impl_rec_mod(rec), [&]() -> AlVal { return ""; })), "imports", xar_env_to_mod_ctx(env)), "match-impl", true);
  const auto stbl = al_put(al_put(al_get(st, "renderer-stbl"), "__cpp_erasure", true), "__t11_int_name", "int64_t");
  const auto vars = xar_t15_binding_set(xar_impl_cons(f));
  const auto types = xar_map_list(
    xar_t15_impl_types(f),
    [=](auto ty) -> AlVal {
      return xar_t15_resolve_type(ty, inner, int64_t{0});
    }
  );
  return al_cat(owner, "/", al_string_join(xar_strip_blk_cmts_list(
    xar_cpp_render_type_list(types, kw, env, stbl, vars, nullptr),
    nullptr
  ), ","));
}

/// Compare unjoined constructor names to distinguish a label clash from shared generic heads.
// local
[[nodiscard]] AlVal xar_cpp_t15_label_heads(auto types) {
  return xar_map_list(
    types,
    [=](auto ty) -> AlVal {
      return al_string_downcase(al_str(al_if(al_is_pair(ty), [&]() { return al_head(ty); }, [&]() { return ty; })));
    }
  );
}

/// Reject different impl labels that collapse to the same shared witness name.
[[nodiscard]] AlVal xar_cpp_check_t15_labels(auto f, std::string owner, auto st, auto seen) {
  const auto types = xar_t15_impl_types(f);
  const auto key = al_cat("witness/", owner, "/", xar_t15_witness_raw(owner, types));
  const auto old = al_get(seen, key);
  if (al_truthy(old) &&
    (!(al_equal(xar_cpp_t15_label_heads(types), xar_cpp_t15_label_heads(xar_t15_impl_types(old)))))) {
    return xar_t15_erasure_error(f, old, owner, st);
  } else {
    return al_put(seen, key, f);
  }
}

/// Translate an Alien gradual type into idiomatic C++20 type syntax (`int64_t`, `double`, `std::vector`, `std::optional`, `AlBox`, etc.).
[[nodiscard]] AlVal xar_cpp_render_type_tp(auto ty0, auto kw, auto env, auto stbl, auto tpset) {
  const auto ty = xar_canon_or_nil_ty(ty0);
  const auto owner = xar_cpp_projection_owner(ty, env, stbl);
  const auto eff_tp = xar_eff_tpset(tpset, stbl);
  const auto box_set = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__cpp_box_types"); });
  if (al_truthy(xar_t12_sym_lit_p(ty))) {
    return xar_t12_sym_union_alsym(al_list(xar_t12_sym_lit_name(ty)));
  } else if (al_truthy(xar_t12_refine_p(ty, stbl, xar_env_to_mod_ctx(env)))) {
    return xar_t12_refine_decorate(
      xar_cpp_render_type_tp(xar_t12_refine_base(ty), kw, env, stbl, tpset),
      xar_t12_refine_note(ty),
      "cpp"
    );
  } else if (al_truthy(xar_t15_record_p(ty))) {
    return xar_t15_render_record(ty, "cpp", kw, env, stbl, eff_tp);
  } else if (al_truthy(xar_t18b_dyn_type_p(ty))) {
    return xar_t18b_render_dyn_type(ty, "cpp", kw, env, stbl, eff_tp);
  } else if (al_truthy(owner)) {
    return xar_cpp_render_projection(ty, owner, kw, env, stbl, eff_tp);
  } else if (al_is_sym(ty)) {
    const auto [isb, nm] = xar_strip_bang(al_string_downcase(al_str(ty)));
    const auto raw_sym = al_if(al_truthy(isb), [&]() { return al_sub(al_str(ty), int64_t{1}, al_len(al_str(ty))); }, [&]() { return al_str(ty); });
    if ((!al_is_null(eff_tp)) && al_has(eff_tp, nm)) {
      const auto hit = al_get(eff_tp, nm);
      if (al_is_str(hit)) {
        return hit;
      } else {
        return xar_cpp_pascal_ident(nm, kw);
      }
    } else if (al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
      return "int64_t";
    } else if (al_equal(nm, "int")) {
      return xar_t11_int_name(stbl, "cpp");
    } else if (al_truthy(xar_str_eq2(nm, "num", "number"))) {
      return "AlVal";
    } else if (al_equal(nm, "i32")) {
      return "int32_t";
    } else if (al_equal(nm, "u32")) {
      return "uint32_t";
    } else if (al_equal(nm, "u64")) {
      return "uint64_t";
    } else if (al_equal(nm, "u8")) {
      return "uint8_t";
    } else if (al_truthy(xar_str_eq2(nm, "f64", "float"))) {
      return "double";
    } else if (al_equal(nm, "f32")) {
      return "float";
    } else if (al_truthy(xar_str_eq2(nm, "bool", "boolean"))) {
      return "bool";
    } else if (al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice")) {
      return "std::string";
    } else if (al_truthy(xar_str_eq2(nm, "sym", "symbol"))) {
      return "AlSym";
    } else if (al_equal(nm, "f64-vec")) {
      return "std::vector<double>";
    } else if (al_equal(nm, "i64-vec")) {
      return "std::vector<int64_t>";
    } else if (al_equal(nm, "f32-vec")) {
      return "std::vector<float>";
    } else if (al_equal(nm, "i32-vec")) {
      return "std::vector<int32_t>";
    } else if (al_equal(nm, "u8-vec")) {
      return "std::vector<uint8_t>";
    } else if (al_equal(nm, "pid")) {
      return "AlPid<>";
    } else if (al_equal(nm, "any") || al_equal(nm, "val") || al_equal(nm, "t")) {
      return "AlVal";
    } else if (al_equal(nm, "list") ||
      al_equal(nm, "vec") ||
      al_equal(nm, "vector") ||
      al_equal(nm, "pvec")) {
      return "std::vector<AlVal>";
    } else if (al_equal(nm, "map")) {
      return "AlMap";
    } else if (al_equal(nm, "pair")) {
      return "AlPair";
    } else if (al_equal(nm, "tuple")) {
      return "std::vector<AlVal>";
    } else if (al_equal(nm, "future")) {
      return "AlVal";
    } else {
      const auto res = xar_cpp_lookup_pascal(raw_sym, env, stbl, kw);
      if ((!al_is_null(box_set)) && al_has(box_set, nm)) {
        return al_cat("AlBox<", res, ">");
      } else {
        return res;
      }
    }
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    const auto [_isb, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
    const auto args = xar_strip_eff_type_args(al_tail(ty), hn, stbl, xar_env_to_mod_ctx(env));
    const auto stbl_nobox = al_if(al_is_null(box_set), [&]() { return stbl; }, [&]() { return al_put(stbl, "__cpp_box_types", nullptr); });
    if (al_equal(hn, "?")) {
      const auto inner = al_if(al_is_pair(args), [&]() { return xar_cpp_render_type_tp(al_head(args), kw, env, stbl, tpset); }, [&]() { return "AlVal"; });
      return al_cat("std::optional<", inner, ">");
    } else if (al_equal(hn, "tuple")) {
      const auto ts = xar_cpp_render_type_list(args, kw, env, stbl, tpset, nullptr);
      if (al_is_null(ts)) {
        return "std::vector<AlVal>";
      } else {
        return al_cat("std::tuple<", al_string_join(ts, ", "), ">");
      }
    } else if (al_equal(hn, "future")) {
      return "AlVal";
    } else if (al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "pvec")) {
      const auto elem = al_if(al_is_pair(args), [&]() { return xar_cpp_render_type_tp(al_head(args), kw, env, stbl_nobox, tpset); }, [&]() { return "AlVal"; });
      const auto vlen = al_if(al_equal(hn, "list"), [&]() { return int64_t{-1}; }, [&]() { return xar_vec_tail_len(args); });
      const auto slen = xar_t12_len_ident(
        al_if(al_equal(hn, "list"), [&]() { return ""; }, [&]() { return xar_t12_vec_tail_len_sym(args, stbl, eff_tp); }),
        kw
      );
      if (al_len(slen) > int64_t{0}) {
        return al_cat("std::vector<", elem, ">", xar_t12_len_cmt_s(slen));
      } else if (vlen < int64_t{0}) {
        return al_cat("std::vector<", elem, ">");
      } else {
        return al_cat("std::vector<", elem, ">", xar_len_cmt(vlen));
      }
    } else if (al_truthy(xar_prim_vec_head_p(hn))) {
      const auto vlen = xar_prim_vec_len(args);
      const auto slen = xar_t12_len_ident(xar_t12_prim_vec_len_sym(args, stbl, eff_tp), kw);
      if (al_len(slen) > int64_t{0}) {
        return al_cat("std::vector<", xar_cpp_prim_vec_elem(hn), ">", xar_t12_len_cmt_s(slen));
      } else if (vlen < int64_t{0}) {
        return xar_cpp_render_type_tp(al_head(ty), kw, env, stbl, tpset);
      } else {
        return al_cat("std::vector<", xar_cpp_prim_vec_elem(hn), ">", xar_len_cmt(vlen));
      }
    } else if (al_equal(hn, "map")) {
      const auto kt = al_if(al_is_pair(args), [&]() { return xar_cpp_render_type_tp(al_head(args), kw, env, stbl_nobox, tpset); }, [&]() { return "AlVal"; });
      const auto vt = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xar_cpp_render_type_tp(al_head(al_tail(args)), kw, env, stbl_nobox, tpset); }, [&]() { return "AlVal"; });
      return al_cat("std::unordered_map<", kt, ", ", vt, ">");
    } else if (al_equal(hn, "pair")) {
      const auto at = al_if(al_is_pair(args), [&]() { return xar_cpp_render_type_tp(al_head(args), kw, env, stbl, tpset); }, [&]() { return "AlVal"; });
      const auto bt = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xar_cpp_render_type_tp(al_head(al_tail(args)), kw, env, stbl, tpset); }, [&]() { return "AlVal"; });
      return al_cat("std::pair<", at, ", ", bt, ">");
    } else if (al_equal(hn, "values")) {
      const auto ts = xar_cpp_render_type_list(args, kw, env, stbl, tpset, nullptr);
      if (al_is_null(ts)) {
        return "AlVal";
      } else if (al_is_null(al_tail(ts))) {
        return al_head(ts);
      } else {
        return al_cat("std::tuple<", al_string_join(ts, ", "), ">");
      }
    } else if (al_truthy(xar_str_eq2(hn, "fn", "function"))) {
      const auto ps = al_if((al_is_pair(args) && al_truthy(xar_proper_list_p(al_head(args)))), [&]() { return xar_cpp_render_type_list(al_head(args), kw, env, stbl_nobox, tpset, nullptr); }, [&]() { return nullptr; });
      const auto rt = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xar_cpp_render_ret_type_tp(al_head(al_tail(args)), kw, env, stbl_nobox, tpset); }, [&]() { return "AlVal"; });
      return al_cat("std::function<", rt, "(", al_string_join(ps, ", "), ")>");
    } else if (al_equal(hn, "struct")) {
      if (al_is_pair(args) && al_is_null(al_tail(args))) {
        return xar_cpp_render_type_tp(al_head(args), kw, env, stbl, tpset);
      } else {
        return "AlVal";
      }
    } else if (al_equal(hn, "or")) {
      const auto sn = xar_t12_sym_union_names(xar_flatten_or_args(args));
      if (!al_is_null(sn)) {
        return xar_t12_sym_union_alsym(sn);
      } else {
        const auto ts = xar_dedup_strs(
          xar_strip_blk_cmts_list(
            xar_cpp_render_type_list(xar_flatten_or_args(args), kw, env, stbl, tpset, nullptr),
            nullptr
          )
        );
        if (al_is_null(ts)) {
          return "AlVal";
        } else if (al_is_null(al_tail(ts))) {
          return al_head(ts);
        } else {
          return al_cat("AlVal /* ", al_string_join(ts, " | "), " */");
        }
      }
    } else if (al_equal(hn, "pid")) {
      if (al_is_pair(args)) {
        return al_cat("AlPid<", xar_cpp_render_type_tp(al_head(args), kw, env, stbl, tpset), ">");
      } else {
        return "AlPid<>";
      }
    } else {
      const auto cname = xar_cpp_lookup_pascal(al_str(al_head(ty)), env, stbl, kw);
      const auto ts = xar_cpp_render_type_list(args, kw, env, stbl_nobox, eff_tp, nullptr);
      const auto res = al_if(al_is_null(ts), [&]() { return cname; }, [&]() { return al_cat(cname, "<", al_string_join(ts, ", "), ">"); });
      if ((!al_is_null(box_set)) && al_has(box_set, hn)) {
        return al_cat("AlBox<", res, ">");
      } else {
        return res;
      }
    }
  } else {
    return "AlVal";
  }
}

/// Format a C++20 function return type, mapping `(values ...)` annotations to `std::tuple<...>`.
[[nodiscard]] AlVal xar_cpp_render_ret_type_tp(auto ty, auto kw, auto env, auto stbl, auto tpset) {
  return xar_cpp_render_type_tp(ty, kw, env, stbl, tpset);
}

/// Build a concrete `std::tuple<AlVal, ...>` return type of arity `n` so inferred multi-return functions never emit deduced `auto` prototypes.
[[nodiscard]] AlVal xar_cpp_tuple_alval_loop(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return al_cat("std::tuple<", al_string_join(acc, ", "), ">");
  } else {
    return xar_cpp_tuple_alval_loop(al_fx_sub(n, int64_t{1}), al_cons("AlVal", acc));
  }
}

/// C++ name of a trait concept resolved in `env`, qualifying cross-namespace traits as `m::Ord`.
[[nodiscard]] std::string xar_cpp_trait_name_in(std::string traw, auto env, auto stbl, auto kw) {
  const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
  const auto tmod = xar_trait_key_mod(tkey, stbl);
  const auto tbase = xar_trait_key_base(tkey, stbl);
  const auto pbase = xar_pascal_ident(al_map_get_or(stbl, al_cat("__trait_pascal_", tkey), tbase), kw);
  const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
  if ((!al_is_null(tmod)) && (!(al_equal(cm, tmod)))) {
    return al_cat(xar_cpp_fmt_mod_path(tmod, kw), "::", pbase);
  } else {
    return pbase;
  }
}

/// C++ name of a trait concept without module scope.
[[nodiscard]] std::string xar_cpp_trait_name(std::string traw, auto stbl, auto kw) {
  return xar_cpp_trait_name_in(traw, nullptr, stbl, kw);
}

/// Per-method parameter name of a concept requirement (`m2_y`), so two methods declaring the same
/// parameter name with different types never collapse into one unsatisfiable requirement.
[[nodiscard]] std::string xar_cpp_concept_pname(std::string mraw, std::string pname, auto kw) {
  return xar_cpp_sanitize_ident(al_cat(al_string_downcase(mraw), "-", pname), kw);
}

/// Collect the `Type name` parameters one trait method contributes to a concept's `requires` clause.
[[nodiscard]] AlVal xar_cpp_concept_params_one(auto params, std::string mraw, auto env, auto stbl, auto kw, auto tpset, auto acc) {
  if (!al_is_pair(params)) {
    return acc;
  } else {
    const auto [psym, has_ty, ty] = xar_split_typed_item(al_head(params));
    return xar_cpp_concept_params_one(
      al_tail(params),
      mraw,
      env,
      stbl,
      kw,
      tpset,
      al_cons(al_cat(al_if(al_truthy(has_ty), [&]() { return xar_cpp_render_type_tp(ty, kw, env, stbl, tpset); }, [&]() { return "AlVal"; }), " ", xar_cpp_concept_pname(mraw, al_str(psym), kw)), acc)
    );
  }
}

/// Walk every trait method, gathering the `requires` parameter list of the generated concept.
[[nodiscard]] AlVal xar_cpp_concept_params(auto ms, auto env, auto stbl, auto kw, auto tpset, auto seen, auto acc) {
  if (al_is_null(ms)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto [mraw, params, _hr, _rt] = xar_trait_method_parts(al_head(ms));
    return xar_cpp_concept_params(
      al_tail(ms),
      env,
      stbl,
      kw,
      tpset,
      seen,
      xar_cpp_concept_params_one(params, mraw, env, stbl, kw, tpset, acc)
    );
  }
}

/// Alien name a C++ impl method is rendered under: its own name, which the overload set keys on, or
/// a trait-qualified name when an ordinary function in that module already owns that name.
[[nodiscard]] std::string xar_cpp_method_raw(std::string tkey, std::string mraw, auto stbl) {
  const auto mlow = al_string_downcase(mraw);
  if (al_truthy(xar_trait_owns_method_p(tkey, mlow, stbl))) {
    return mraw;
  } else {
    return al_cat(xar_slash_to_dash(tkey), "-", mlow);
  }
}

/// Render one C++20 impl member's comment-stripped parameter-type list so overloads whose C++ types
/// collapse (zero-arg methods, different-length `std::vector<T>` impls, or `int` beside `i64`, both
/// `int64_t`) can be detected.
[[nodiscard]] std::string xar_cpp_member_ptys_loop(auto params, auto kw, auto env, auto stbl, XarStrlist acc) {
  if (!al_is_pair(params)) {
    return al_string_join(al_reverse(acc), ",");
  } else {
    const auto [_ps, has_ty, ty] = xar_split_typed_item(al_head(params));
    const auto ts0 = al_if(al_truthy(has_ty), [&]() { return xar_strip_blk_cmts(xar_cpp_render_type(ty, kw, env, stbl)); }, [&]() { return "auto"; });
    const auto ts = al_if(al_equal(ts0, xar_t11_int_name(stbl, "cpp")), [&]() { return "int64_t"; }, [&]() { return ts0; });
    return xar_cpp_member_ptys_loop(al_tail(params), kw, env, stbl, al_cons(ts, acc));
  }
}

/// Canonical C++ overload signature key of an impl member (`name(T1,T2)` with `/* len=N */` stripped).
[[nodiscard]] std::string xar_cpp_member_sig_key(auto d, std::string tkey, auto env, auto stbl) {
  const auto base = xar_cpp_method_raw(tkey, xar_impl_member_name(d), stbl);
  const auto kw = xar_env_kw(env);
  const auto [params, _hr, _rt] = xar_def_sig_parts(d);
  return al_cat(al_string_downcase(base), "(", xar_cpp_member_ptys_loop(params, kw, env, stbl, nullptr), ")");
}

/// Check whether any member of one impl shares the given C++ overload signature key.
[[nodiscard]] bool xar_cpp_impl_has_sig_p(auto ds, std::string sig, std::string tkey, auto env, auto stbl) {
  if (al_is_null(ds)) {
    return false;
  } else if (al_equal(xar_cpp_member_sig_key(al_head(ds), tkey, env, stbl), sig)) {
    return true;
  } else {
    return xar_cpp_impl_has_sig_p(al_tail(ds), sig, tkey, env, stbl);
  }
}

/// Effective C++ namespace module for an impl written in `imod` for trait `tkey`: top-level caller
/// impls reopen the trait's module namespace so they share overload resolution with its own impls.
[[nodiscard]] AlVal xar_cpp_eff_impl_mod(auto imod, std::string tkey, auto stbl) {
  const auto tmod = xar_trait_key_mod(tkey, stbl);
  if (al_is_null(imod) && (!al_is_null(tmod))) {
    return tmod;
  } else {
    return imod;
  }
}

/// True when an earlier impl record of trait `tkey` in the same effective C++ namespace (before
/// `(target, target-mod)`) already defines an overload with the same C++ parameter signature `sig`.
[[nodiscard]] bool xar_cpp_earlier_has_sig_p(auto recs, auto target, auto target_mod, std::string sig, std::string tkey, auto env, auto stbl) {
  if (al_is_null(recs)) {
    return false;
  } else {
    const auto rec = al_head(recs);
    const auto rf = xar_impl_rec_form(rec);
    const auto rm = xar_impl_rec_mod(rec);
    const auto renv = xar_impl_rec_env(rec, env);
    const auto same_ns = al_equal(xar_cpp_eff_impl_mod(rm, tkey, stbl), xar_cpp_eff_impl_mod(target_mod, tkey, stbl));
    if (al_equal(rf, target) && al_equal(rm, target_mod)) {
      return false;
    } else if (al_truthy(same_ns) && xar_cpp_impl_has_sig_p(xar_impl_members(rf), sig, tkey, renv, stbl)) {
      return true;
    } else {
      return xar_cpp_earlier_has_sig_p(al_tail(recs), target, target_mod, sig, tkey, env, stbl);
    }
  }
}

/// Test whether a C++20 parameter-type list contains at least one plain `bool` parameter.
[[nodiscard]] bool xar_cpp_has_bool_pty_p(auto ptypes) {
  if (!al_is_pair(ptypes)) {
    return false;
  } else if (al_equal(xar_strip_blk_cmts(al_head(ptypes)), "bool")) {
    return true;
  } else {
    return xar_cpp_has_bool_pty_p(al_tail(ptypes));
  }
}

/// True when a `bool` impl member should render its body under a per-impl helper and expose a
/// C++20 `std::same_as<bool> || std::same_as<std::nullptr_t>` forwarding template on the trait
/// method name, so string literals (`const char*`) bind to `std::string` instead of `bool` and
/// `nullptr` (`nil`) binds to `bool` instead of `std::string(nullptr)`.
[[nodiscard]] bool xar_cpp_bool_wrap_p(auto f, auto d, std::string tkey, auto env, auto stbl) {
  const auto [_traw, ty] = xar_impl_hdr(f);
  if (!(al_equal(xar_ty_head_label(ty), "bool"))) {
    return false;
  } else {
    const auto cm = xar_env_curmod(env);
    const auto sig = xar_cpp_member_sig_key(d, tkey, env, stbl);
    const auto collides = xar_cpp_earlier_has_sig_p(xar_trait_impl_recs(tkey, stbl), f, cm, sig, tkey, env, stbl);
    if (al_truthy(collides)) {
      return false;
    } else {
      const auto params = al_head(al_tail(al_tail(d)));
      if (!(al_is_null(params) || al_is_pair(params))) {
        return false;
      } else {
        const auto [_pns, ptypes, has_rest, _pr, _up, _e1] = xar_cpp_bind_params(params, nullptr, env, stbl);
        return ((!al_truthy(has_rest)) && xar_cpp_has_bool_pty_p(ptypes));
      }
    }
  }
}

/// Assemble template parameters, `requires` clauses, wrapper parameters, and forwarding arguments
/// for a C++20 constrained `bool` trait overload.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xar_cpp_bool_wrap_parts(auto pnames, auto ptypes, int64_t idx, auto acc_tp, auto acc_req, auto acc_p, auto acc_arg) {
  if ((!al_is_pair(pnames)) || (!al_is_pair(ptypes))) {
    return std::make_tuple(al_reverse(acc_tp), al_reverse(acc_req), al_reverse(acc_p), al_reverse(acc_arg));
  } else {
    const auto pn = al_head(pnames);
    const auto pt = al_head(ptypes);
    const auto is_bool = al_equal(xar_strip_blk_cmts(pt), "bool");
    if (al_truthy(is_bool)) {
      const auto tv = al_cat("XarB", al_str(idx));
      return xar_cpp_bool_wrap_parts(
        al_tail(pnames),
        al_tail(ptypes),
        al_fx_add(idx, int64_t{1}),
        al_cons(al_cat("typename ", tv), acc_tp),
        al_cons(al_cat("(std::same_as<std::decay_t<", tv, ">, bool> || std::same_as<std::decay_t<", tv, ">, std::nullptr_t>)"), acc_req),
        al_cons(al_cat(tv, " ", pn), acc_p),
        al_cons(al_cat("static_cast<bool>(", pn, ")"), acc_arg)
      );
    } else {
      return xar_cpp_bool_wrap_parts(
        al_tail(pnames),
        al_tail(ptypes),
        al_fx_add(idx, int64_t{1}),
        acc_tp,
        acc_req,
        al_cons(al_cat(pt, " ", pn), acc_p),
        al_cons(al_cat("std::move(", pn, ")"), acc_arg)
      );
    }
  }
}

/// Emit the constrained inline forwarding template overload of one `bool` impl member so `const char*`
/// never beats `std::string` via pointer-to-bool conversion and `nullptr` dispatches to `bool`.
[[nodiscard]] std::string xar_cpp_bool_wrap_decl(auto f, auto d, std::string tkey, auto env, auto stbl) {
  const auto [_traw, ty] = xar_impl_hdr(f);
  const auto kw = xar_env_kw(env);
  const auto cm = xar_env_curmod(env);
  const auto mraw = xar_impl_member_name(d);
  const auto ov_name = xar_cpp_fn_name_for(xar_cpp_method_raw(tkey, mraw, stbl), cm, kw);
  const auto helper_name = xar_cpp_fn_name_for(
    al_cat(xar_impl_base_raw_in(tkey, cm, ty), "-", al_string_downcase(mraw)),
    cm,
    kw
  );
  const auto params = al_head(al_tail(al_tail(d)));
  const auto rest = al_tail(al_tail(al_tail(d)));
  const auto mod_ctx = xar_env_to_mod_ctx(env);
  const auto [has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, body] = xar_split_defun_parts_ev(rest, nullptr);
  const auto [ret_ty_expr, _hrp, _rpred] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
    if (al_truthy(has_ret)) {
      return xar_split_ret_refinement_tp(raw_ret, stbl, nullptr, mod_ctx);
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr);
    }
  }();
  const auto [pnames, ptypes, _has_rest, _pr, _up, env1] = xar_cpp_bind_params(params, nullptr, env, stbl);
  const auto inferred_mv = al_if(al_truthy(has_ret), [&]() { return int64_t{0}; }, [&]() { return xar_cpp_body_values_arity(body); });
  const auto ret_ann = [&]() -> AlVal {
    if (al_truthy(has_ret)) {
      return xar_cpp_render_ret_type_tp(ret_ty_expr, kw, env1, stbl, nullptr);
    } else if (inferred_mv >= int64_t{2}) {
      return xar_cpp_tuple_alval_loop(inferred_mv, nullptr);
    } else {
      return "AlVal";
    }
  }();
  const auto [tps, reqs, wps, wargs] = xar_cpp_bool_wrap_parts(pnames, ptypes, int64_t{0}, nullptr, nullptr, nullptr, nullptr);
  return al_cat("template <", al_string_join(tps, ", "), ">\n", "requires (", al_string_join(reqs, " && "), ")\n", "[[nodiscard]] inline ", ret_ann, " ", ov_name, "(", al_string_join(wps, ", "), ") {\n", "  return ", helper_name, "(", al_string_join(wargs, ", "), ");\n", "}\n");
}

/// Rename one C++20 impl member when its trait does not own the bare method name, when an earlier
/// impl in the same namespace claims the same overload signature, when a cross-namespace impl lives
/// in another module's namespace, or when a `bool` impl member is fronted by a forwarding template;
/// a parameterized impl's own type variables ride along on every shape.
[[nodiscard]] AlVal xar_cpp_impl_member_for(auto f, auto d, std::string tkey, auto env, auto stbl) {
  const auto cm = xar_env_curmod(env);
  const auto tmod = xar_trait_key_mod(tkey, stbl);
  const auto cross_ns = ((!al_is_null(cm)) && (!al_is_null(tmod)) && (!(al_equal(cm, tmod))));
  const auto mraw = xar_impl_member_name(d);
  const auto cs = xar_map_list(
    xar_impl_cons(f),
    [=](auto c) -> AlVal {
      return al_head(c);
    }
  );
  const auto sig = xar_cpp_member_sig_key(d, tkey, env, stbl);
  const auto collides = xar_cpp_earlier_has_sig_p(xar_trait_impl_recs(tkey, stbl), f, cm, sig, tkey, env, stbl);
  if (al_truthy(cross_ns) || al_truthy(collides) || xar_cpp_bool_wrap_p(f, d, tkey, env, stbl)) {
    const auto [_traw, ty] = xar_impl_hdr(f);
    return xar_impl_member_rename(xar_impl_base_raw_in(tkey, cm, ty), d, cs);
  } else if (al_truthy(xar_trait_owns_method_p(tkey, al_string_downcase(mraw), stbl))) {
    return xar_impl_member_generic(d, cs);
  } else {
    return xar_impl_member_generic(
      al_cons(al_head(d), al_cons(al_sym(xar_cpp_method_raw(tkey, mraw, stbl)), al_tail(al_tail(d)))),
      cs
    );
  }
}

/// Rename every member of an impl that needs a trait-qualified or collision-disambiguated C++ name.
[[nodiscard]] AlVal xar_cpp_impl_members_named(auto f, std::string tkey, auto env, auto stbl) {
  return xar_map_list(
    xar_impl_members(f),
    [=](auto d) -> AlVal {
      return xar_cpp_impl_member_for(f, d, tkey, env, stbl);
    }
  );
}

/// Emit one `{ m(x, y) } -> std::convertible_to<R>;` requirement per trait method.
[[nodiscard]] std::string xar_cpp_concept_reqs(auto ms, std::string tkey, auto env, auto stbl, auto kw, auto tpset, XarStrlist acc) {
  if (al_is_null(ms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto [mraw, params, has_ret, ret] = xar_trait_method_parts(al_head(ms));
    const auto call = al_cat(xar_cpp_fn_name_for(xar_cpp_method_raw(tkey, mraw, stbl), xar_env_curmod(env), kw), "(", xar_cpp_concept_args(params, mraw, kw, nullptr), ")");
    return xar_cpp_concept_reqs(
      al_tail(ms),
      tkey,
      env,
      stbl,
      kw,
      tpset,
      al_cons(al_if(al_truthy(has_ret), [&]() { return al_cat("  { ", call, " } -> std::convertible_to<", xar_cpp_render_ret_type_tp(ret, kw, env, stbl, tpset), ">;\n"); }, [&]() { return al_cat("  { ", call, " };\n"); }), acc)
    );
  }
}

/// Argument names of one trait method, as the concept's requirement spells them.
[[nodiscard]] std::string xar_cpp_concept_args(auto params, std::string mraw, auto kw, XarStrlist acc) {
  if (!al_is_pair(params)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto [psym, _ht, _ty] = xar_split_typed_item(al_head(params));
    return xar_cpp_concept_args(
      al_tail(params),
      mraw,
      kw,
      al_cons(xar_cpp_concept_pname(mraw, al_str(psym), kw), acc)
    );
  }
}

/// Emit prototypes (and constrained `bool` forwarding templates) for every member of one impl.
[[nodiscard]] std::string xar_cpp_impl_protos_for(auto f, auto ds, std::string tkey, auto env, auto stbl, XarStrlist acc) {
  if (al_is_null(ds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto d = al_head(ds);
    const auto named = xar_cpp_impl_member_for(f, d, tkey, env, stbl);
    const auto proto = xar_cpp_render_defun_proto(named, "pub", env, stbl);
    const auto wrap = al_if(xar_cpp_bool_wrap_p(f, d, tkey, env, stbl), [&]() { return xar_cpp_bool_wrap_decl(f, d, tkey, env, stbl); }, [&]() { return ""; });
    return xar_cpp_impl_protos_for(
      f,
      al_tail(ds),
      tkey,
      env,
      stbl,
      al_cons(al_cat(proto, wrap), acc)
    );
  }
}

/// Emit constrained `bool` forwarding templates for an orphan impl whose trait was not declared here.
[[nodiscard]] std::string xar_cpp_impl_bool_wraps(auto f, auto ds, std::string tkey, auto env, auto stbl, XarStrlist acc) {
  if (al_is_null(ds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto d = al_head(ds);
    const auto wrap = al_if(xar_cpp_bool_wrap_p(f, d, tkey, env, stbl), [&]() { return al_cat(xar_cpp_bool_wrap_decl(f, d, tkey, env, stbl), "\n"); }, [&]() { return ""; });
    return xar_cpp_impl_bool_wraps(
      f,
      al_tail(ds),
      tkey,
      env,
      stbl,
      al_if((al_len(wrap) == int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(wrap, acc); })
    );
  }
}

/// Hoist prototypes of every impl record of a trait that lives in `want-mod` (including top-level
/// caller-side impls that reopen `namespace want-mod`) above its concept so constrained generics
/// inside the module see caller-side overloads during phase-1 lookup.
[[nodiscard]] std::string xar_cpp_trait_impl_protos(auto recs, std::string tkey, auto want_mod, auto env, auto stbl, XarStrlist acc) {
  if (al_is_null(recs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto rec = al_head(recs);
    const auto rf = xar_impl_rec_form(rec);
    const auto rm = xar_impl_rec_mod(rec);
    const auto renv = xar_impl_rec_env(rec, env);
    return xar_cpp_trait_impl_protos(
      al_tail(recs),
      tkey,
      want_mod,
      env,
      stbl,
      al_if((al_equal(rm, want_mod) || (al_is_null(rm) && (!al_is_null(want_mod)))), [&]() { return al_cons(xar_cpp_impl_protos_for(rf, xar_impl_members(rf), tkey, renv, stbl, nullptr), acc); }, [&]() { return acc; })
    );
  }
}

/// Prototypes of one impl's members.
[[nodiscard]] std::string xar_cpp_impl_protos(auto ds, auto env, auto stbl, XarStrlist acc) {
  if (al_is_null(ds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_cpp_impl_protos(
      al_tail(ds),
      env,
      stbl,
      al_cons(xar_cpp_render_defun_proto(al_head(ds), "pub", env, stbl), acc)
    );
  }
}

/// Render a Wave-T9C trait as a C++20 concept conjoined with its `:super` concepts: the impls provide
/// plain overloads, so the concept states exactly the call expressions a conforming type must support.
[[nodiscard]] AlVal xar_cpp_render_trait_env(auto f, auto env, auto stbl) {
  if (al_truthy(xar_t15_trait_p(f))) {
    return al_cat(xar_t18b_trait_eff_comment(f, "// "), xar_t15_cpp_render_trait(f, env, stbl), xar_t18b_cpp_dyn_companion(f, env, stbl));
  } else {
    const auto [traw, tyvar] = xar_trait_hdr(f);
    const auto kw = xar_env_kw(env);
    const auto cm = xar_env_curmod(env);
    const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
    const auto cname = xar_cpp_trait_name_in(traw, env, stbl, kw);
    const auto tvlow = al_if(al_equal(tyvar, ""), [&]() { return "a"; }, [&]() { return tyvar; });
    const auto tv = xar_pascal_ident(tvlow, kw);
    const auto tpset = al_put(AlMap{}, tvlow, tv);
    const auto stbl_tp = xar_stbl_with_tpset(stbl, tpset);
    const auto ms = xar_trait_methods(f);
    const auto protos = xar_cpp_trait_impl_protos(xar_trait_impl_recs(tkey, stbl), tkey, cm, env, stbl, nullptr);
    const auto ps = xar_cpp_concept_params(ms, env, stbl_tp, kw, tpset, AlMap{}, nullptr);
    const auto reqs = xar_cpp_concept_reqs(ms, tkey, env, stbl_tp, kw, tpset, nullptr);
    const auto sups = xar_map_list(
      xar_trait_super_raws(f),
      [=](auto r) -> AlVal {
        return al_cat(xar_cpp_trait_name_in(al_narrow<std::string>(r), env, stbl, kw), "<", tv, ">");
      }
    );
    const auto sup_pfx = al_if(al_is_null(sups), [&]() { return ""; }, [&]() { return al_cat(al_string_join(sups, " && "), ((al_len(reqs) == int64_t{0}) ? "" : " && ")); });
    return al_cat(al_if((al_len(protos) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(protos, "\n"); }), "// ", xar_cpp_sanitize_comment(xar_trait_note(cname), nullptr), "\n", xar_t18b_trait_eff_comment(f, "// "), al_if(al_is_null(sups), [&]() { return ""; }, [&]() { return al_cat("// Supertraits: every ", cname, " type also satisfies ", al_string_join(sups, ", "), ".\n"); }), "template <typename ", tv, ">\n", [&]() -> AlVal {
      if ((al_len(reqs) == int64_t{0}) && al_is_null(sups)) {
        return al_cat("concept ", cname, " = true;\n\n");
      } else if (al_len(reqs) == int64_t{0}) {
        return al_cat("concept ", cname, " = ", sup_pfx, ";\n\n");
      } else {
        return al_cat("concept ", cname, " = ", sup_pfx, "requires", al_if((al_len(ps) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat("(", ps, ")"); }), " {\n", reqs, "};\n\n");
      }
    }(), al_if(al_is_null(xar_trait_defaults(f)), [&]() { return ""; }, [&]() { return al_cat("// Default methods ", al_string_join(xar_trait_default_lows(f), ", "), ": an impl omitting one forwards to its shared constrained template.\n\n"); }), xar_t18b_cpp_dyn_companion(f, env, stbl));
  }
}

/// Spell a parameterized impl's constraints as `Eq<A> && Show<B>` for its requires note.
[[nodiscard]] std::string xar_cpp_cons_note(auto cs, auto stbl, auto kw) {
  return al_string_join(xar_filter(
    xar_map_list(
      cs,
      [=](auto c) -> AlVal {
        const auto tv = xar_pascal_ident(al_string_downcase(al_str(al_head(c))), kw);
        return al_string_join(xar_map_list(
          al_tail(c),
          [=](auto b) -> AlVal {
            return al_cat(xar_cpp_trait_name(al_str(b), stbl, kw), "<", tv, ">");
          }
        ), " && ");
      }
    ),
    [=](auto x) -> AlVal {
      return (al_len(x) > int64_t{0});
    }
  ), " && ");
}

/// Render a Wave-T9C impl in C++20: each member becomes a plain overload of the trait method; a
/// top-level impl for an inline module's trait reopens that namespace so `m::cmp` finds the overload.
[[nodiscard]] AlVal xar_cpp_render_impl_env(auto f, auto env, auto stbl) {
  if (al_truthy(xar_t15_impl_p(f, env, stbl))) {
    return xar_t15_cpp_render_impl(f, env, stbl);
  } else {
    const auto [traw, ty] = xar_impl_hdr(f);
    const auto kw = xar_env_kw(env);
    const auto cm = xar_env_curmod(env);
    const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
    const auto tmod = xar_trait_key_mod(tkey, stbl);
    const auto cname = xar_cpp_trait_name_in(traw, env, stbl, kw);
    const auto wraps = al_if(al_is_null(xar_trait_form_of(tkey, stbl)), [&]() { return xar_cpp_impl_bool_wraps(f, xar_impl_members(f), tkey, env, stbl, nullptr); }, [&]() { return ""; });
    const auto defs = xar_cpp_render_impl_defs(
      xar_cpp_impl_members_named(f, tkey, env, stbl),
      env,
      stbl,
      nullptr
    );
    const auto body = al_cat("// ", xar_cpp_sanitize_comment(
      al_cat("Alien impl (", cname, " ", xar_ty_expr_label(ty), ")"),
      nullptr
    ), "\n", al_if(al_truthy(xar_impl_param_p(f)), [&]() { return al_cat("// requires: ", xar_cpp_sanitize_comment(xar_cpp_cons_note(xar_impl_cons(f), stbl, kw), nullptr), " (checked by Alien; these overloads are declared unconstrained above the concept so it can see them)\n"); }, [&]() { return ""; }), defs, wraps);
    if (al_is_null(cm) && (!al_is_null(tmod))) {
      const auto ns = xar_cpp_fmt_mod_path(tmod, kw);
      return al_cat("namespace ", ns, " {\n\n", body, "}  // namespace ", ns, "\n\n");
    } else {
      return body;
    }
  }
}

/// Render the member definitions of a C++20 impl as overloads of the trait method name.
[[nodiscard]] std::string xar_cpp_render_impl_defs(auto ds, auto env, auto stbl, XarStrlist acc) {
  if (al_is_null(ds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_cpp_render_impl_defs(
      al_tail(ds),
      env,
      stbl,
      al_cons(xar_cpp_render_defun_env(al_head(ds), "pub", env, stbl), acc)
    );
  }
}

/// Format C++20 template header `template <typename A, typename B>\n` (or with `= AlVal` defaults on class/alias templates).
[[nodiscard]] AlVal xar_cpp_fmt_tparams_decl_opts(auto tvars, auto with_defaults, auto acc) {
  if (al_is_null(tvars)) {
    if (al_is_null(acc)) {
      return "";
    } else {
      return al_cat("template <", al_string_join(al_reverse(acc), ", "), ">\n");
    }
  } else {
    const auto entry = al_if(al_truthy(with_defaults), [&]() { return al_cat("typename ", al_head(tvars), " = AlVal"); }, [&]() { return al_cat("typename ", al_head(tvars)); });
    return xar_cpp_fmt_tparams_decl_opts(al_tail(tvars), with_defaults, al_cons(entry, acc));
  }
}

/// Format C++20 template header `template <typename A, typename B>\n` without default template arguments.
[[nodiscard]] AlVal xar_cpp_fmt_tparams_decl(auto tvars, auto acc) {
  return xar_cpp_fmt_tparams_decl_opts(tvars, nullptr, acc);
}

/// Format one constrained C++20 template parameter: the terse `Ord A` form for a single constraint,
/// plain `typename A` when several constraints move to the trailing `requires` clause.
[[nodiscard]] std::string xar_cpp_tparam_entry(auto tv, auto cs, auto env, auto stbl, auto kw, auto with_defaults, auto multi) {
  const auto head = al_if((al_truthy(multi) || al_is_null(cs)), [&]() { return al_cat("typename ", tv); }, [&]() { return al_cat(xar_cpp_trait_name_in(al_head(cs), env, stbl, kw), " ", tv); });
  if (al_truthy(with_defaults)) {
    return al_cat(head, " = AlVal");
  } else {
    return head;
  }
}

/// Build the trailing `requires (Ord<A> && Eq<A>)` clause for parameters carrying several constraints.
[[nodiscard]] XarStrlist xar_cpp_requires_terms(auto tvars, auto bounds, auto env, auto stbl, auto kw, XarStrlist acc) {
  if (al_is_null(tvars)) {
    return al_reverse(acc);
  } else {
    const auto cs = al_if(al_is_null(bounds), [&]() { return nullptr; }, [&]() { return al_head(bounds); });
    return xar_cpp_requires_terms(
      al_tail(tvars),
      al_if(al_is_null(bounds), [&]() { return nullptr; }, [&]() { return al_tail(bounds); }),
      env,
      stbl,
      kw,
      xar_rev_append(
        xar_map_list(
          cs,
          [=](auto c) -> AlVal {
            return al_cat(xar_cpp_trait_name_in(al_narrow<std::string>(c), env, stbl, kw), "<", al_head(tvars), ">");
          }
        ),
        acc
      )
    );
  }
}

/// True when some bound names a trait declared outside the namespace this declaration is emitted in.
/// A concept is checked by unqualified lookup at its own definition context, which cannot see a
/// namespace's impl overloads (and a fundamental type such as `int64_t` brings no ADL), so such a
/// bound is kept as a comment instead of a constraint that can never be satisfied.
[[nodiscard]] bool xar_cpp_bound_out_of_ns_p(auto bounds, auto env, auto stbl) {
  const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
  return ((!al_is_null(cm)) && xar_cpp_bounds_outside_p(bounds, cm, env, stbl));
}

/// True when any parameter's constraint list names a trait homed outside `cm`.
// local
[[nodiscard]] bool xar_cpp_bounds_outside_p(auto bounds, std::string cm, auto env, auto stbl) {
  if (al_is_null(bounds)) {
    return false;
  } else if (xar_cpp_cs_outside_p(al_head(bounds), cm, env, stbl)) {
    return true;
  } else {
    return xar_cpp_bounds_outside_p(al_tail(bounds), cm, env, stbl);
  }
}

/// True when any trait of one constraint list is homed outside `cm`.
// local
[[nodiscard]] bool xar_cpp_cs_outside_p(auto cs, std::string cm, auto env, auto stbl) {
  if (al_is_null(cs)) {
    return false;
  } else if (!(al_equal(xar_trait_key_mod(xar_resolve_trait_key_env(al_head(cs), env, stbl), stbl), cm))) {
    return true;
  } else {
    return xar_cpp_cs_outside_p(al_tail(cs), cm, env, stbl);
  }
}

/// Format the C++20 template header of a Wave-T9C constrained declaration, keeping declaration and
/// definition textually identical so the two agree on their constraints.
[[nodiscard]] std::string xar_cpp_tparams_decl_b(auto tvars, auto bounds, auto env, auto stbl, auto kw, auto with_defaults, [[maybe_unused]] XarStrlist acc) {
  const auto multi = xar_multi_bound_p(bounds);
  if (al_is_null(tvars)) {
    return "";
  } else if (xar_cpp_bound_out_of_ns_p(bounds, env, stbl)) {
    return al_cat("// requires: ", al_string_join(xar_cpp_requires_terms(tvars, bounds, env, stbl, kw, nullptr), " && "), " (checked by Alien; a concept declared outside this namespace cannot see its impl overloads)\n", xar_cpp_fmt_tparams_decl_opts(tvars, with_defaults, nullptr));
  } else {
    return al_cat("template <", al_string_join(xar_cpp_tparam_entries(tvars, bounds, env, stbl, kw, with_defaults, multi, nullptr), ", "), ">\n", al_if(al_truthy(multi), [&]() { return al_cat("requires (", al_string_join(xar_cpp_requires_terms(tvars, bounds, env, stbl, kw, nullptr), " && "), ")\n"); }, [&]() { return ""; }));
  }
}

/// Format every constrained template parameter of a declaration in order.
[[nodiscard]] XarStrlist xar_cpp_tparam_entries(auto tvars, auto bounds, auto env, auto stbl, auto kw, auto with_defaults, auto multi, XarStrlist acc) {
  if (al_is_null(tvars)) {
    return al_reverse(acc);
  } else {
    return xar_cpp_tparam_entries(
      al_tail(tvars),
      al_if(al_is_null(bounds), [&]() { return nullptr; }, [&]() { return al_tail(bounds); }),
      env,
      stbl,
      kw,
      with_defaults,
      multi,
      al_cons(xar_cpp_tparam_entry(
        al_head(tvars),
        al_if(al_is_null(bounds), [&]() { return nullptr; }, [&]() { return al_head(bounds); }),
        env,
        stbl,
        kw,
        with_defaults,
        multi
      ), acc)
    );
  }
}

/// Format C++20 template argument list `<A, B>` when type params are non-empty.
[[nodiscard]] AlVal xar_cpp_fmt_tparams_use(auto tvars) {
  if (al_is_null(tvars)) {
    return "";
  } else {
    return al_cat("<", al_string_join(tvars, ", "), ">");
  }
}

/// Follow prescanned C++20 `type` alias expansions up to 8 hops so `OptScore`/`StrList`/`ScoreCard` resolve to `std::optional`/`std::vector`/`std::tuple`.
[[nodiscard]] AlVal xar_cpp_resolve_alias_loop(auto ty, auto cm, auto aliases, auto depth) {
  if ((!al_is_str(ty)) || al_is_null(aliases) || (depth <= int64_t{0})) {
    return ty;
  } else {
    const auto q = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_get(aliases, al_cat(cm, "::", ty)); });
    const auto hit = al_if(al_is_str(q), [&]() { return q; }, [&]() { return al_get(aliases, ty); });
    if (al_is_str(hit) && (!(al_equal(hit, ty)))) {
      return xar_cpp_resolve_alias_loop(hit, cm, aliases, al_fx_sub(depth, int64_t{1}));
    } else {
      return ty;
    }
  }
}

/// Resolve a rendered C++20 type string through any prescanned `type` aliases in scope.
[[nodiscard]] AlVal xar_cpp_resolve_alias(auto ty, auto env, auto stbl) {
  if ((!al_is_str(ty)) || al_is_null(stbl)) {
    return ty;
  } else {
    const auto aliases = al_get(stbl, "__cpp_aliases");
    const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
    if (al_is_null(aliases)) {
      return ty;
    } else {
      return xar_cpp_resolve_alias_loop(ty, cm, aliases, int64_t{8});
    }
  }
}

/// Split top-level comma-separated template arguments inside `<...>` respecting nested angle brackets.
[[nodiscard]] AlVal xar_cpp_split_targs_loop(auto s, auto i, auto n, auto start, auto depth, auto acc) {
  if (i >= n) {
    const auto part = xar_cpp_trim_spaces(al_sub(s, start, n));
    return al_reverse(al_if((al_len(part) > int64_t{0}), [&]() { return al_cons(part, acc); }, [&]() { return acc; }));
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{60}) {
      return xar_cpp_split_targs_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        start,
        al_fx_add(depth, int64_t{1}),
        acc
      );
    } else if (c == int64_t{62}) {
      return xar_cpp_split_targs_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        start,
        al_if((depth > int64_t{0}), [&]() { return al_fx_sub(depth, int64_t{1}); }, [&]() { return int64_t{0}; }),
        acc
      );
    } else if ((c == int64_t{44}) && (depth == int64_t{0})) {
      const auto part = xar_cpp_trim_spaces(al_sub(s, start, i));
      return xar_cpp_split_targs_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        int64_t{0},
        al_cons(part, acc)
      );
    } else {
      return xar_cpp_split_targs_loop(s, al_fx_add(i, int64_t{1}), n, start, depth, acc);
    }
  }
}

/// Strip leading and trailing ASCII spaces from a template argument slice.
[[nodiscard]] AlVal xar_cpp_trim_spaces_l(auto s, auto i, auto n) {
  if ((i < n) && (al_at(s, i) == int64_t{32})) {
    return xar_cpp_trim_spaces_l(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Strip trailing ASCII spaces from a template argument slice.
[[nodiscard]] AlVal xar_cpp_trim_spaces_r(auto s, auto i, auto lo) {
  if ((i > lo) && (al_at(s, al_fx_sub(i, int64_t{1})) == int64_t{32})) {
    return xar_cpp_trim_spaces_r(s, al_fx_sub(i, int64_t{1}), lo);
  } else {
    return i;
  }
}

/// Trim ASCII spaces around a C++20 type argument string.
[[nodiscard]] AlVal xar_cpp_trim_spaces(auto s) {
  const auto n = al_len(s);
  const auto lo = xar_cpp_trim_spaces_l(s, int64_t{0}, n);
  const auto hi = xar_cpp_trim_spaces_r(s, n, lo);
  if ((lo == int64_t{0}) && (hi == n)) {
    return s;
  } else {
    return al_sub(s, lo, hi);
  }
}

/// Extract the list of top-level template argument strings from `"<T1, T2>"`.
[[nodiscard]] AlVal xar_cpp_split_targs(auto targs_str) {
  const auto n = al_len(targs_str);
  if ((n >= int64_t{2}) &&
    (al_at_c<0>(targs_str) == int64_t{60}) &&
    (al_at(targs_str, al_fx_sub(n, int64_t{1})) == int64_t{62})) {
    return xar_cpp_split_targs_loop(
      targs_str,
      int64_t{1},
      al_fx_sub(n, int64_t{1}),
      int64_t{1},
      int64_t{0},
      nullptr
    );
  } else {
    return nullptr;
  }
}

/// Extract element type strings from a `std::tuple<T1, T2, ...>` string, or `nil` if not a tuple.
[[nodiscard]] AlVal xar_cpp_tuple_elem_tys(auto ty_res) {
  if (al_is_str(ty_res) &&
    (al_len(ty_res) > int64_t{12}) &&
    al_string_eq_at(ty_res, int64_t{0}, "std::tuple<")) {
    return xar_cpp_split_targs(al_sub(ty_res, int64_t{10}, al_len(ty_res)));
  } else {
    return nullptr;
  }
}

/// Return true when `stbl` indicates we are currently emitting inside a function or lambda body (so local captures are legal).
[[nodiscard]] AlVal xar_cpp_in_fn_p(auto stbl) {
  return ((!al_is_null(stbl)) && (!(al_is_null(al_get(stbl, "__cpp_in_fn")))));
}

/// Return `"[&]"` inside a function/lambda body and `"[]"` at namespace scope (C++20 forbids capture-defaults on non-local lambdas).
[[nodiscard]] AlVal xar_cpp_cap_ref(auto stbl) {
  if (al_truthy(xar_cpp_in_fn_p(stbl))) {
    return "[&]";
  } else {
    return "[]";
  }
}

/// Return `"[=]"` inside a function/lambda body and `"[]"` at namespace scope for escaping closures and futures.
[[nodiscard]] AlVal xar_cpp_cap_val(auto stbl) {
  if (al_truthy(xar_cpp_in_fn_p(stbl))) {
    return "[=]";
  } else {
    return "[]";
  }
}

/// Return `stbl` marked with `__cpp_in_fn = t` for rendering inside a function or lambda body.
[[nodiscard]] AlVal xar_cpp_stbl_in_fn(auto stbl) {
  return al_put(al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return stbl; }), "__cpp_in_fn", true);
}

/// Test whether raw symbol string `s` is a self-evaluating Alien keyword symbol (`:code`, `:ok`, etc.).
[[nodiscard]] AlVal xar_cpp_keyword_sym_p(auto s) {
  return (al_is_str(s) && (al_len(s) >= int64_t{2}) && (al_at_c<0>(s) == int64_t{58}));
}

/// Render an integer literal for C++20 as exact `int64_t{...}` (never 32-bit `int`), wrapping values outside 64-bit range in `al_big_int("...")`.
[[nodiscard]] AlVal xar_cpp_int_lit(auto q) {
  if ((q > int64_t{9223372036854775807LL}) || (q < int64_t{-9223372036854775807LL-1})) {
    return al_cat("al_big_int(\"", al_str(q), "\")");
  } else if (q == int64_t{-9223372036854775807LL-1}) {
    return "int64_t{-9223372036854775807LL-1}";
  } else if ((q > int64_t{2147483647}) || (q < int64_t{-2147483648})) {
    return al_cat("int64_t{", al_str(q), "LL}");
  } else {
    return al_cat("int64_t{", al_str(q), "}");
  }
}

/// Render a quoted list as a readable C++20 `sexp(...)` AST builder expression, or `al_cons` for dotted tails.
[[nodiscard]] AlVal xar_cpp_render_quote_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xar_fmt_delim("sexp(", ")", al_reverse(acc), "  ", nullptr, int64_t{88});
  } else if (al_is_pair(xs) &&
    (!(al_is_sym(al_head(xs)) && al_eq(al_head(xs), al_sym("__xa_vec_lit"))))) {
    return xar_cpp_render_quote_list(al_tail(xs), al_cons(xar_cpp_render_quote(al_head(xs)), acc));
  } else {
    return xar_cpp_fold_cons(acc, xar_cpp_render_quote(xs));
  }
}

/// Render a quasiquoted list via `sexp(...)` or `al_cons` chains while threading quasiquote nesting depth.
[[nodiscard]] AlVal xar_cpp_render_qq_list(auto xs, auto env, auto stbl, auto depth, auto acc) {
  if (al_is_null(xs)) {
    return xar_fmt_delim("sexp(", ")", al_reverse(acc), "  ", nullptr, int64_t{88});
  } else if (al_is_pair(xs)) {
    return xar_cpp_render_qq_list(
      al_tail(xs),
      env,
      stbl,
      depth,
      al_cons(xar_cpp_render_qq(al_head(xs), env, stbl, depth), acc)
    );
  } else {
    return xar_cpp_fold_cons(acc, xar_cpp_render_qq(xs, env, stbl, depth));
  }
}

/// Parenthesize a C++20 subexpression when needed so unary operators, member access, or calls bind safely.
[[nodiscard]] AlVal xar_cpp_wrap_recv(auto s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return "nullptr";
  } else {
    const auto c0 = al_at_c<0>(s);
    if ((c0 == int64_t{45}) ||
      (c0 == int64_t{33}) ||
      (c0 == int64_t{126}) ||
      (al_truthy(xar_str_contains_p(s, " ")) &&
        (!(al_truthy(xar_balanced_wrap_p(s, int64_t{40}, int64_t{41})))) &&
        (!(al_truthy(xar_balanced_wrap_p(s, int64_t{91}, int64_t{93})))))) {
      return al_cat("(", s, ")");
    } else {
      return s;
    }
  }
}

/// Check whether an expression statically yields C++20 `bool` (including `string-eq-at`, `mapp`, `futurep`, and prescanned `-> bool` calls).
[[nodiscard]] AlVal xar_cpp_static_bool_p(auto expr, auto env, auto stbl) {
  if (al_truthy(xar_static_bool_p(expr, env))) {
    return (!(al_is_pair(expr) &&
      al_is_sym(al_head(expr)) &&
      al_equal(al_str(al_head(expr)), "or") &&
      al_is_null(al_tail(expr))));
  } else if (!(al_is_pair(expr) && al_is_sym(al_head(expr)))) {
    return nullptr;
  } else {
    const auto hn = al_str(al_head(expr));
    const auto local = (!(al_is_null(al_get(xar_env_rmap(env), hn))));
    if ((!al_truthy(local)) &&
      (al_equal(hn, "string-eq-at") ||
        al_equal(hn, "mapp") ||
        al_equal(hn, "listp") ||
        al_equal(hn, "futurep") ||
        al_equal(hn, "pidp") ||
        al_equal(hn, "fnp") ||
        al_equal(hn, "!=") ||
        al_equal(hn, "fx!=") ||
        al_equal(hn, "f64!=") ||
        al_equal(hn, "/="))) {
      return true;
    } else if ((!al_is_null(stbl)) && (!(al_is_null(al_get(stbl, "__cpp_fn_bool"))))) {
      const auto bfns = al_get(stbl, "__cpp_fn_bool");
      const auto cm = xar_env_curmod(env);
      const auto low = al_string_downcase(hn);
      return (((!al_is_null(cm)) && al_has(bfns, al_cat(cm, "/", low))) || al_has(bfns, low));
    } else {
      return nullptr;
    }
  }
}

/// Check whether every expression in a list statically yields C++20 `bool`.
[[nodiscard]] AlVal xar_cpp_all_static_bool_p(auto xs, auto env, auto stbl) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_truthy(xar_cpp_static_bool_p(al_head(xs), env, stbl))) {
    return xar_cpp_all_static_bool_p(al_tail(xs), env, stbl);
  } else {
    return nullptr;
  }
}

/// Return true iff an Alien type expression resolves through aliases and optional `?` to a `list` type.
[[nodiscard]] AlVal xar_cpp_alien_ty_is_list_p(auto ty, auto env, auto stbl) {
  const auto t1 = xar_canon_or_nil_ty(xar_expand_ty_alias(ty, env, stbl, int64_t{8}));
  if (al_is_sym(t1)) {
    const auto [_b, nm] = xar_strip_bang(al_string_downcase(al_str(t1)));
    return al_equal(nm, "list");
  } else if (al_is_pair(t1) && al_is_sym(al_head(t1))) {
    const auto [_b, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(t1))));
    if (al_equal(hn, "list")) {
      return true;
    } else if (al_equal(hn, "?") && al_is_pair(al_tail(t1))) {
      return xar_cpp_alien_ty_is_list_p(al_head(al_tail(t1)), env, stbl);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Return true iff an Alien expression statically yields a `list`-typed value (distinct from `vec`/`pvec`).
[[nodiscard]] AlVal xar_cpp_expr_is_list_p(auto expr, auto env, auto stbl) {
  if (al_is_null(stbl)) {
    return nullptr;
  } else if (al_is_null(expr)) {
    return nullptr;
  } else if (al_is_sym(expr)) {
    const auto nm = xar_cpp_env_lookup(al_str(expr), env, stbl);
    return (!(al_is_null(al_get(stbl, al_cat("__cpp_is_list_", nm)))));
  } else if (al_is_pair(expr) && al_is_sym(al_head(expr))) {
    const auto hn = al_str(al_head(expr));
    const auto args = al_tail(expr);
    const auto n = xar_proper_list_len(args);
    const auto local = (!(al_is_null(al_get(xar_env_rmap(env), hn))));
    if ((!al_truthy(local)) && al_equal(hn, "list")) {
      return true;
    } else if ((!al_truthy(local)) &&
      (al_equal(hn, "map-keys") || al_equal(hn, "map-vals")) &&
      (n == int64_t{1})) {
      return true;
    } else if ((!al_truthy(local)) &&
      (al_equal(hn, "cdr") ||
        al_equal(hn, "cddr") ||
        al_equal(hn, "cdar") ||
        al_equal(hn, "reverse")) &&
      (n == int64_t{1})) {
      return xar_cpp_expr_is_list_p(al_head(args), env, stbl);
    } else if ((!al_truthy(local)) && al_equal(hn, "cons") && (n == int64_t{2})) {
      return xar_cpp_expr_is_list_p(al_head(al_tail(args)), env, stbl);
    } else if ((!al_truthy(local)) && al_equal(hn, "append") && (n >= int64_t{2})) {
      return xar_cpp_expr_is_list_p(al_head(args), env, stbl);
    } else if ((!al_truthy(local)) && al_equal(hn, "if") && (n >= int64_t{2})) {
      const auto th = al_head(al_tail(args));
      const auto el = al_if((n >= int64_t{3}), [&]() { return al_head(al_tail(al_tail(args))); }, [&]() { return nullptr; });
      return al_or(
        al_and(
          xar_cpp_expr_is_list_p(th, env, stbl),
          [&]() -> AlVal {
            return al_or(al_is_null(el), [&]() -> AlVal { return xar_cpp_expr_is_list_p(el, env, stbl); });
          }
        ),
        [&]() -> AlVal {
          return al_and(al_is_null(th), [&]() -> AlVal { return xar_cpp_expr_is_list_p(el, env, stbl); });
        }
      );
    } else {
      const auto lfns = al_get(stbl, "__cpp_fn_list");
      if (al_is_null(lfns)) {
        return nullptr;
      } else {
        const auto cm = xar_env_curmod(env);
        const auto low = al_string_downcase(hn);
        return (((!al_is_null(cm)) && al_has(lfns, al_cat(cm, "/", low))) || al_has(lfns, low));
      }
    }
  } else {
    return nullptr;
  }
}

/// Render an expression in C++20 boolean context using native `!`/`&&`/`||` and `al_truthy(...)` when non-boolean.
[[nodiscard]] AlVal xar_cpp_render_cond(auto expr, auto env, auto stbl) {
  const auto hn = al_if((al_is_pair(expr) && al_is_sym(al_head(expr))), [&]() { return al_str(al_head(expr)); }, [&]() { return ""; });
  const auto local = (!(al_is_null(al_get(xar_env_rmap(env), hn))));
  const auto args = al_if(al_is_pair(expr), [&]() { return al_tail(expr); }, [&]() { return nullptr; });
  const auto n = xar_proper_list_len(args);
  if (al_truthy(xar_t18_predicate_p(expr))) {
    return xar_t18_expr(expr, env, stbl, "cpp");
  } else if (al_is_null(expr)) {
    return "false";
  } else if ((!al_truthy(local)) && al_equal(hn, "not") && (n == int64_t{1})) {
    return al_cat("(!", xar_cpp_wrap_recv(xar_cpp_render_cond(al_head(args), env, stbl)), ")");
  } else if ((!al_truthy(local)) && al_equal(hn, "and") && (n == int64_t{0})) {
    return "true";
  } else if ((!al_truthy(local)) && al_equal(hn, "or") && (n == int64_t{0})) {
    return "false";
  } else if ((!al_truthy(local)) && al_truthy(xar_str_eq2(hn, "and", "or")) && (n == int64_t{1})) {
    return xar_cpp_render_cond(al_head(args), env, stbl);
  } else if ((!al_truthy(local)) && al_truthy(xar_str_eq2(hn, "and", "or")) && (n >= int64_t{2})) {
    return xar_fmt_bin_chain(
      xar_cpp_render_cond_list(args, env, stbl, nullptr),
      (al_equal(hn, "and") ? "&&" : "||"),
      "  ",
      int64_t{92}
    );
  } else {
    const auto s = xar_cpp_render_expr(expr, env, stbl);
    if (al_truthy(xar_cpp_static_bool_p(expr, env, stbl)) ||
      (al_is_sym(expr) &&
        (!al_is_null(stbl)) &&
        al_equal(al_get(stbl, al_cat("__cpp_ltype_", s)), "bool"))) {
      return s;
    } else if (al_truthy(xar_cpp_expr_is_list_p(expr, env, stbl))) {
      return al_cat("(!al_list_empty(", s, "))");
    } else {
      return al_cat("al_truthy(", s, ")");
    }
  }
}

/// Return capped C++20 2-space indentation (<= 200 levels) for chained `al_and`/`al_or` assembly.
// local
[[nodiscard]] std::string xar_cpp_andor_pad(int64_t depth) {
  return xar_cpp_indent(((depth > int64_t{200}) ? int64_t{200} : depth));
}

/// Find the index right after the last non-static-bool operand for C++20 `and`/`or` (O(N), tail-recursive).
// local
[[nodiscard]] int64_t xar_cpp_andor_bt_start(auto xs, auto env, auto stbl, int64_t idx, int64_t last_nb) {
  if (!al_is_pair(xs)) {
    return al_fx_add(last_nb, int64_t{1});
  } else {
    const auto nxt = (al_truthy(xar_cpp_static_bool_p(al_head(xs), env, stbl)) ? last_nb : idx);
    return xar_cpp_andor_bt_start(al_tail(xs), env, stbl, al_fx_add(idx, int64_t{1}), nxt);
  }
}

/// Assemble outer multiline C++20 `al_and`/`al_or` frames in O(N) with a single `bytes-concat`.
// local
[[nodiscard]] std::string xar_cpp_andor_ml(std::string fn, auto frames, std::string acc, int64_t depth, XarStrlist rev_pfxs, XarStrlist sfxs) {
  if (al_is_null(frames)) {
    const auto mid = xar_indent_cont(acc, xar_cpp_andor_pad(depth));
    return al_bytes_concat(xar_chain_rev_append(rev_pfxs, al_cons(mid, sfxs)));
  } else {
    const auto fr = al_head(frames);
    const auto first_s = al_at_c<0>(fr);
    const auto cap = al_at_c<1>(fr);
    const auto p0 = xar_cpp_andor_pad(depth);
    const auto p1 = xar_cpp_andor_pad(al_fx_add(depth, int64_t{1}));
    const auto p2 = xar_cpp_andor_pad(al_fx_add(depth, int64_t{2}));
    const auto pfx = al_cat(fn, "(\n", p1, xar_indent_cont(first_s, p1), ",\n", p1, cap, "() -> AlVal {\n", p2, "return ");
    const auto sfx = al_cat(";\n", p1, "}\n", p0, ")");
    return xar_cpp_andor_ml(
      fn,
      al_tail(frames),
      acc,
      al_fx_add(depth, int64_t{2}),
      al_cons(pfx, rev_pfxs),
      al_cons(sfx, sfxs)
    );
  }
}

/// Fold inner C++20 `al_and`/`al_or` frames inline while <= 92 chars with no newline, then assemble in O(N).
// local
[[nodiscard]] std::string xar_cpp_andor_fold(std::string fn, auto frames, std::string acc) {
  if (al_is_null(frames)) {
    return acc;
  } else {
    const auto fr = al_head(frames);
    const auto first_s = al_at_c<0>(fr);
    const auto cap = al_at_c<1>(fr);
    const auto can_in = ((al_len(acc) <= int64_t{92}) && (al_string_find(acc, "\n", int64_t{0}) < int64_t{0}));
    const auto inline_ = al_if(al_truthy(can_in), [&]() { return al_cat(fn, "(", first_s, ", ", cap, "() -> AlVal { return ", acc, "; })"); }, [&]() { return ""; });
    if (al_truthy(can_in) &&
      (al_len(inline_) <= int64_t{92}) &&
      (al_string_find(inline_, "\n", int64_t{0}) < int64_t{0})) {
      return xar_cpp_andor_fold(fn, al_tail(frames), inline_);
    } else {
      return xar_cpp_andor_ml(fn, al_reverse(frames), acc, int64_t{0}, nullptr, nullptr);
    }
  }
}

/// Tail-recursively collect C++20 `al_and`/`al_or` operand frames left-to-right up to any static-bool suffix.
// local
[[nodiscard]] std::string xar_cpp_andor_collect(auto hn, std::string fn, auto args, auto env, auto stbl, int64_t idx, int64_t bt_start, auto frames) {
  if (!al_is_pair(al_tail(args))) {
    return xar_cpp_andor_fold(fn, frames, xar_cpp_render_expr(al_head(args), env, stbl));
  } else if (idx >= bt_start) {
    const auto vals = xar_cpp_render_expr_list(args, env, stbl, nullptr);
    const auto tail_s = xar_fmt_bin_chain(vals, (al_equal(hn, "and") ? "&&" : "||"), "  ", int64_t{92});
    return xar_cpp_andor_fold(fn, frames, tail_s);
  } else {
    const auto cap = xar_cpp_cap_ref(stbl);
    const auto stbl_in = xar_cpp_stbl_in_fn(stbl);
    const auto first_s = xar_cpp_render_expr(al_head(args), env, stbl);
    return xar_cpp_andor_collect(
      hn,
      fn,
      al_tail(args),
      env,
      stbl_in,
      al_fx_add(idx, int64_t{1}),
      bt_start,
      al_cons(std::vector<AlVal>{first_s, cap}, frames)
    );
  }
}

/// Render value-producing `and`/`or` in C++20, using native `&&`/`||` when statically boolean and lazy `al_and`/`al_or` otherwise.
[[nodiscard]] AlVal xar_cpp_render_andor(auto hn, auto args, auto env, auto stbl) {
  if (!al_is_pair(args)) {
    if (al_equal(hn, "and")) {
      return "true";
    } else {
      return "nullptr";
    }
  } else if (!al_is_pair(al_tail(args))) {
    return xar_cpp_render_expr(al_head(args), env, stbl);
  } else {
    const auto stbl_in = xar_cpp_stbl_in_fn(stbl);
    const auto bt_in = xar_cpp_andor_bt_start(al_tail(args), env, stbl_in, int64_t{1}, int64_t{0});
    const auto bt_start = al_if(((bt_in == int64_t{1}) && al_truthy(xar_cpp_static_bool_p(al_head(args), env, stbl))), [&]() { return int64_t{0}; }, [&]() { return bt_in; });
    return xar_cpp_andor_collect(
      hn,
      (al_equal(hn, "and") ? al_str("al_and") : al_str("al_or")),
      args,
      env,
      stbl,
      int64_t{0},
      bt_start,
      nullptr
    );
  }
}

/// Map Alien arithmetic, bitwise, and comparison primitives to their corresponding C++20 infix operator tokens.
[[nodiscard]] AlVal xar_cpp_infix_op(auto hn) {
  if (al_equal(hn, "+") || al_equal(hn, "fx+") || al_equal(hn, "f64+")) {
    return "+";
  } else if (al_equal(hn, "-") || al_equal(hn, "fx-") || al_equal(hn, "f64-")) {
    return "-";
  } else if (al_equal(hn, "*") || al_equal(hn, "fx*") || al_equal(hn, "f64*")) {
    return "*";
  } else if (al_equal(hn, "/") || al_equal(hn, "fx/") || al_equal(hn, "f64/")) {
    return "/";
  } else if (al_equal(hn, "mod") || al_equal(hn, "fxmod") || al_equal(hn, "rem") || al_equal(hn, "%")) {
    return "%";
  } else if (al_equal(hn, "fxand") || al_equal(hn, "bit-and")) {
    return "&";
  } else if (al_equal(hn, "fxor") || al_equal(hn, "bit-or")) {
    return "|";
  } else if (al_equal(hn, "fxxor") || al_equal(hn, "bit-xor")) {
    return "^";
  } else if (al_equal(hn, "fxshl") || al_equal(hn, "shl") || al_equal(hn, "bit-shl")) {
    return "<<";
  } else if (al_equal(hn, "fxshr") || al_equal(hn, "shr") || al_equal(hn, "bit-shr")) {
    return ">>";
  } else if (al_equal(hn, "<") || al_equal(hn, "fx<") || al_equal(hn, "f64<")) {
    return "<";
  } else if (al_equal(hn, "<=") || al_equal(hn, "fx<=") || al_equal(hn, "f64<=")) {
    return "<=";
  } else if (al_equal(hn, ">") || al_equal(hn, "fx>") || al_equal(hn, "f64>")) {
    return ">";
  } else if (al_equal(hn, ">=") || al_equal(hn, "fx>=") || al_equal(hn, "f64>=")) {
    return ">=";
  } else if (al_equal(hn, "=") || al_equal(hn, "fx=") || al_equal(hn, "f64=")) {
    return "==";
  } else if (al_equal(hn, "!=") || al_equal(hn, "fx!=") || al_equal(hn, "f64!=") || al_equal(hn, "/=")) {
    return "!=";
  } else {
    return nullptr;
  }
}

/// Check whether a C++20 infix operator is a comparison requiring chained `&&` expansion for 3+ operands.
[[nodiscard]] AlVal xar_cpp_cmp_op_p(auto op) {
  return (al_equal(op, "<") ||
    al_equal(op, "<=") ||
    al_equal(op, ">") ||
    al_equal(op, ">=") ||
    al_equal(op, "==") ||
    al_equal(op, "!="));
}

/// Check whether every AST argument in a list is a side-effect-free atom (literal or symbol).
[[nodiscard]] AlVal xar_cpp_all_atoms_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto a = al_head(xs);
    return (al_is_null(a) ||
      al_eq(a, true) ||
      al_is_int(a) ||
      al_is_f64(a) ||
      al_is_str(a) ||
      al_is_sym(a));
  }())) {
    return xar_cpp_all_atoms_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Bind each operand of a 3+ arg comparison once into `xar_cN` temporaries so non-trivial operands are never evaluated twice.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_cpp_cmp_bind_loop(auto vals, auto idx, auto env, auto acc_decls, auto acc_nms) {
  if (al_is_null(vals)) {
    return std::make_tuple(al_bytes_concat(al_reverse(acc_decls)), al_reverse(acc_nms));
  } else {
    const auto [nm, env2] = xar_cpp_env_alloc(al_sym(al_cat("xar_c", al_str(idx))), env);
    return xar_cpp_cmp_bind_loop(
      al_tail(vals),
      al_fx_add(idx, int64_t{1}),
      env2,
      al_cons(al_cat("const auto ", nm, " = ", al_head(vals), "; "), acc_decls),
      al_cons(nm, acc_nms)
    );
  }
}

/// Render a 3+ operand comparison, evaluating non-trivial operands once inside a single-eval IIFE.
[[nodiscard]] AlVal xar_cpp_render_cmp_chain_safe(auto op, auto args, auto vals, auto env, auto stbl) {
  if (al_truthy(xar_cpp_all_atoms_p(args))) {
    return xar_cpp_render_cmp_chain(op, vals, nullptr);
  } else {
    const auto [decls, nms] = xar_cpp_cmp_bind_loop(vals, int64_t{0}, env, nullptr, nullptr);
    return al_cat(xar_cpp_cap_ref(stbl), "() -> bool { ", decls, "return ", xar_cpp_render_cmp_chain(op, nms, nullptr), "; }()");
  }
}

/// Render an Alien infix call in C++20 with UB-free floored `al_div`/`al_mod`, masked `al_shl`/`al_shr`, unsigned-wrapping `fx*`, and single-eval comparisons.
[[nodiscard]] AlVal xar_cpp_render_infix(auto hn, auto args, auto env, auto stbl) {
  const auto op = xar_cpp_infix_op(hn);
  const auto n = xar_proper_list_len(args);
  if (n == int64_t{0}) {
    if (al_equal(hn, "+") || al_equal(hn, "fx+")) {
      return "int64_t{0}";
    } else if (al_equal(hn, "f64+")) {
      return "0.0";
    } else if (al_equal(hn, "*") || al_equal(hn, "fx*")) {
      return "int64_t{1}";
    } else if (al_equal(hn, "f64*")) {
      return "1.0";
    } else {
      return al_cat(xar_cpp_sanitize_ident(hn, xar_env_kw(env)), "()");
    }
  } else if (n == int64_t{1}) {
    const auto a0 = xar_cpp_render_expr(al_head(args), env, stbl);
    if (al_equal(hn, "f64-")) {
      return al_cat("(-", xar_cpp_wrap_recv(a0), ")");
    } else if (al_equal(hn, "fx-")) {
      return al_cat("al_fx_neg(", a0, ")");
    } else if (al_equal(hn, "-")) {
      return al_cat("al_neg(", a0, ")");
    } else if (al_equal(hn, "+") ||
      al_equal(hn, "fx+") ||
      al_equal(hn, "f64+") ||
      al_equal(hn, "*") ||
      al_equal(hn, "fx*") ||
      al_equal(hn, "f64*")) {
      return a0;
    } else {
      return al_cat(xar_cpp_sanitize_ident(hn, xar_env_kw(env)), "(", a0, ")");
    }
  } else if (al_equal(hn, "/")) {
    const auto vals = xar_cpp_render_expr_list(args, env, stbl, nullptr);
    return xar_render_helper_fold("al_div", al_tail(vals), al_head(vals));
  } else if (al_equal(hn, "fx/")) {
    const auto vals = xar_cpp_render_expr_list(args, env, stbl, nullptr);
    return xar_render_helper_fold("al_fx_div", al_tail(vals), al_head(vals));
  } else if (al_equal(hn, "mod") || al_equal(hn, "fxmod") || al_equal(hn, "%")) {
    const auto vals = xar_cpp_render_expr_list(args, env, stbl, nullptr);
    return xar_render_helper_fold("al_mod", al_tail(vals), al_head(vals));
  } else if (al_equal(hn, "fxshl") || al_equal(hn, "shl") || al_equal(hn, "bit-shl")) {
    const auto vals = xar_cpp_render_expr_list(args, env, stbl, nullptr);
    return xar_render_helper_fold("al_shl", al_tail(vals), al_head(vals));
  } else if (al_equal(hn, "fxshr") || al_equal(hn, "shr") || al_equal(hn, "bit-shr")) {
    const auto vals = xar_cpp_render_expr_list(args, env, stbl, nullptr);
    return xar_render_helper_fold("al_shr", al_tail(vals), al_head(vals));
  } else if (al_equal(hn, "fx+")) {
    const auto vals = xar_cpp_render_expr_list(args, env, stbl, nullptr);
    return xar_render_helper_fold("al_fx_add", al_tail(vals), al_head(vals));
  } else if (al_equal(hn, "fx-")) {
    const auto vals = xar_cpp_render_expr_list(args, env, stbl, nullptr);
    return xar_render_helper_fold("al_fx_sub", al_tail(vals), al_head(vals));
  } else if (al_equal(hn, "fx*")) {
    const auto vals = xar_cpp_render_expr_list(args, env, stbl, nullptr);
    return xar_render_helper_fold("al_fx_mul", al_tail(vals), al_head(vals));
  } else if (al_truthy(xar_cpp_cmp_op_p(op)) && (n >= int64_t{3})) {
    return xar_cpp_render_cmp_chain_safe(
      op,
      args,
      xar_cpp_render_expr_list(args, env, stbl, nullptr),
      env,
      stbl
    );
  } else {
    const auto vals = xar_cpp_render_expr_list(args, env, stbl, nullptr);
    return al_cat("(", al_string_join(vals, al_cat(" ", op, " ")), ")");
  }
}

/// Pair alternating key/value C++20 expressions into `{k, v}` entries for a map initializer list.
[[nodiscard]] XarStrlist xar_cpp_render_map_pairs(XarStrlist vals, XarStrlist acc) {
  if (al_is_null(vals)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(vals);
    const auto v = al_list_head_or(al_tail(vals), "nullptr");
    const auto rem = al_if(al_is_pair(al_tail(vals)), [&]() { return al_tail(al_tail(vals)); }, [&]() { return nullptr; });
    return xar_cpp_render_map_pairs(rem, al_cons(al_cat("{", k, ", ", v, "}"), acc));
  }
}

/// Render `(map k1 v1 ...)` as a C++20 `AlMap{{k1, v1}, ...}` initializer expression.
[[nodiscard]] AlVal xar_cpp_render_map_expr(auto args, auto env, auto stbl) {
  if (al_is_null(args)) {
    return "AlMap{}";
  } else {
    const auto vals = xar_cpp_render_expr_list(args, env, stbl, nullptr);
    const auto pairs = xar_cpp_render_map_pairs(vals, nullptr);
    return xar_fmt_delim("AlMap{", "}", pairs, "  ", true, int64_t{88});
  }
}

/// Return the unqualified trailing identifier after the last `::` in a C++20 qualified name.
[[nodiscard]] AlVal xar_cpp_short_type_name(auto s) {
  if (!al_is_str(s)) {
    return "";
  } else {
    const auto pos = xar_cpp_last_colons(s, int64_t{0}, al_len(s), int64_t{-1});
    if (pos < int64_t{0}) {
      return s;
    } else {
      return al_sub(s, al_fx_add(pos, int64_t{2}), al_len(s));
    }
  }
}

/// Find the last `::` offset in string `s`, or -1 if absent.
[[nodiscard]] AlVal xar_cpp_last_colons(auto s, auto i, auto n, auto last) {
  if (al_fx_add(i, int64_t{1}) >= n) {
    return last;
  } else if ((al_at(s, i) == int64_t{58}) && (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{58})) {
    return xar_cpp_last_colons(s, al_fx_add(i, int64_t{2}), n, i);
  } else {
    return xar_cpp_last_colons(s, al_fx_add(i, int64_t{1}), n, last);
  }
}

/// Test whether C++20 type string `lt` matches `tname` (qualified or unqualified, optionally instantiated with `<...>`).
[[nodiscard]] AlVal xar_cpp_type_matches_p(auto lt, auto tname) {
  if (!(al_is_str(lt) && al_is_str(tname))) {
    return nullptr;
  } else {
    const auto short_ = xar_cpp_short_type_name(tname);
    return al_or(
      al_equal(lt, tname),
      [&]() -> AlVal {
        return al_or(
          ((al_len(lt) > al_len(tname)) && al_string_eq_at(lt, int64_t{0}, al_cat(tname, "<"))),
          [&]() -> AlVal {
            return al_or(
              al_equal(lt, short_),
              [&]() -> AlVal {
                return ((al_len(lt) > al_len(short_)) && al_string_eq_at(lt, int64_t{0}, al_cat(short_, "<")));
              }
            );
          }
        );
      }
    );
  }
}

/// Extract `<T1, ...>` from `lt` against either qualified `tname` or its unqualified short name.
[[nodiscard]] AlVal xar_cpp_extract_targs_any(auto lt, auto tname) {
  const auto t1 = xar_cpp_extract_targs(lt, tname);
  if (al_len(t1) > int64_t{0}) {
    return t1;
  } else {
    return xar_cpp_extract_targs(lt, xar_cpp_short_type_name(tname));
  }
}

/// Build a default `<AlVal, ...>` template argument list of arity `n` for uninstantiated zero-field generic variants.
[[nodiscard]] AlVal xar_cpp_default_targs_loop(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return al_cat("<", al_string_join(acc, ", "), ">");
  } else {
    return xar_cpp_default_targs_loop(al_fx_sub(n, int64_t{1}), al_cons("AlVal", acc));
  }
}

/// Map generic ADT type parameter names (`tps`) to concrete C++20 type argument strings (`targs`).
[[nodiscard]] AlVal xar_cpp_zip_tmap(auto tps, auto targs, auto acc) {
  if (al_is_null(tps) || al_is_null(targs)) {
    return acc;
  } else {
    return xar_cpp_zip_tmap(
      al_tail(tps),
      al_tail(targs),
      al_put(acc, al_head(tps), al_head(targs))
    );
  }
}

/// Render ADT constructor field expressions while propagating substituted concrete field types into nested constructors and `if`s, preventing move-ctor hijacking on 1-field self-nested variants.
[[nodiscard]] AlVal xar_cpp_render_adt_fields(auto ctor_hn, auto is_unary, auto args, auto ftys, auto tmap, auto env, auto stbl, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else if (al_is_pair(args)) {
    const auto a = al_head(args);
    const auto ft = al_if(al_is_pair(ftys), [&]() { return al_head(ftys); }, [&]() { return nullptr; });
    const auto rem_ft = al_if(al_is_pair(ftys), [&]() { return al_tail(ftys); }, [&]() { return nullptr; });
    const auto exp_f = [&]() -> AlVal {
      if (al_is_null(ft)) {
        return nullptr;
      } else if (al_is_sym(ft) && (!al_is_null(tmap)) && al_has(tmap, al_string_downcase(al_str(ft)))) {
        return al_get(tmap, al_string_downcase(al_str(ft)));
      } else if (!al_is_null(tmap)) {
        return xar_cpp_render_type_tp(ft, xar_env_kw(env), env, stbl, tmap);
      } else {
        return xar_cpp_render_type(ft, xar_env_kw(env), env, stbl);
      }
    }();
    const auto s0 = al_if((al_is_str(exp_f) && (al_len(exp_f) > int64_t{0})), [&]() { return xar_cpp_render_typed_expr(a, exp_f, env, stbl); }, [&]() { return xar_cpp_render_expr(a, env, stbl); });
    const auto s = [&]() -> AlVal {
      if (al_truthy(is_unary) &&
        al_is_str(exp_f) &&
        (al_len(exp_f) > int64_t{0}) &&
        al_is_pair(a) &&
        al_is_sym(al_head(a)) &&
        al_equal(al_str(al_head(a)), ctor_hn)) {
        return al_cat(exp_f, "(", s0, ")");
      } else {
        return s0;
      }
    }();
    return xar_cpp_render_adt_fields(
      ctor_hn,
      nullptr,
      al_tail(args),
      rem_ft,
      tmap,
      env,
      stbl,
      al_cons(s, acc)
    );
  } else {
    return al_reverse(al_cons(xar_cpp_render_expr(args, env, stbl), acc));
  }
}

/// Render an ADT variant constructor call as a C++20 aggregate brace initialization `Variant<T>{args...}`.
[[nodiscard]] AlVal xar_cpp_render_adt_lit_ty(auto hn, auto args, auto env, auto stbl, auto exp_ty) {
  const auto [ak, _bk, _m, _tm] = xar_resolve_adt_var(hn, env, stbl);
  const auto kw = xar_env_kw(env);
  const auto vname0 = xar_cpp_adt_vname(hn, env, stbl, kw);
  const auto adt_tname = al_if(((!al_is_null(ak)) && (!al_is_null(stbl))), [&]() { return al_get(stbl, al_cat("__cpp_vgeneric_", ak)); }, [&]() { return nullptr; });
  const auto tarity = al_if(((!al_is_null(ak)) && (!al_is_null(stbl))), [&]() { return al_get(stbl, al_cat("__cpp_vtarity_", ak)); }, [&]() { return nullptr; });
  const auto targs0 = al_if((!al_is_null(adt_tname)), [&]() { return xar_cpp_extract_targs_any(exp_ty, adt_tname); }, [&]() { return xar_cpp_extract_targs_any(exp_ty, vname0); });
  const auto vinfo = al_if(((!al_is_null(ak)) && (!al_is_null(stbl))), [&]() { return al_get(stbl, al_cat("__cpp_vinfo_", ak)); }, [&]() { return nullptr; });
  const auto tmap = al_if(((!al_is_null(vinfo)) && (al_len(targs0) > int64_t{0})), [&]() { return xar_cpp_zip_tmap(al_head(vinfo), xar_cpp_split_targs(targs0), AlMap{}); }, [&]() { return nullptr; });
  const auto ftys = al_if(al_is_null(vinfo), [&]() { return nullptr; }, [&]() { return al_tail(vinfo); });
  const auto is_u = (al_is_pair(args) && al_is_null(al_tail(args)));
  const auto vals = al_if(((!al_is_null(ftys)) && (!al_is_null(args))), [&]() { return xar_cpp_render_adt_fields(hn, is_u, args, ftys, tmap, env, stbl, nullptr); }, [&]() { return xar_cpp_render_expr_list(args, env, stbl, nullptr); });
  const auto targs = [&]() -> AlVal {
    if ((al_len(targs0) == int64_t{0}) &&
      al_is_null(vals) &&
      al_is_int(tarity) &&
      (tarity > int64_t{0})) {
      return xar_cpp_default_targs_loop(tarity, nullptr);
    } else {
      return targs0;
    }
  }();
  const auto vname = al_cat(vname0, targs);
  if (al_is_null(vals)) {
    return al_cat(vname, "{}");
  } else {
    return al_cat(vname, "{", al_string_join(vals, ", "), "}");
  }
}

/// Overlay a callee module's declared names into `env`'s unqualified import map so cross-module parameter types qualify properly.
[[nodiscard]] AlVal xar_cpp_env_for_callee_mod(auto env, auto callee_mod, auto stbl) {
  if (al_is_null(callee_mod) || al_is_null(stbl) || al_equal(callee_mod, xar_env_curmod(env))) {
    return env;
  } else {
    const auto mdefs = al_get(stbl, al_cat("__mod_defs_", callee_mod));
    if (al_is_null(mdefs)) {
      return env;
    } else {
      const auto uq0 = [&]() -> AlVal {
        const auto m = xar_env_unqual(env);
        if (al_is_null(m)) {
          return AlMap{};
        } else {
          return m;
        }
      }();
      const auto uq1 = xar_env_add_keys(uq0, callee_mod, al_map_keys(mdefs));
      return xar_env_with_mod(env, xar_env_curmod(env), xar_env_aliases(env), uq1);
    }
  }
}

/// Test whether a type AST expression mentions any generic type parameter in `tpset` (so call sites never emit unbound callee type params).
[[nodiscard]] AlVal xar_cpp_ty_mentions_tpset_p(auto ty, auto tpset) {
  if (al_is_null(tpset)) {
    return nullptr;
  } else if (al_is_sym(ty)) {
    const auto [_b, nm] = xar_strip_bang(al_string_downcase(al_str(ty)));
    return al_has(tpset, nm);
  } else if (al_is_pair(ty)) {
    return al_or(
      xar_cpp_ty_mentions_tpset_p(al_head(ty), tpset),
      [&]() -> AlVal {
        return xar_cpp_ty_mentions_tpset_p(al_tail(ty), tpset);
      }
    );
  } else {
    return nullptr;
  }
}

/// Render function call arguments in C++20 while propagating expected parameter types into `nil`, tuples, lists, and generic ADT constructors.
[[nodiscard]] AlVal xar_cpp_render_call_args(auto xs, auto ptys, auto callee_tpset, auto env, auto ty_env, auto stbl, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(xs)) {
    const auto a = al_head(xs);
    const auto et0 = al_if(al_is_pair(ptys), [&]() { return al_head(ptys); }, [&]() { return nullptr; });
    const auto rem_pt = al_if(al_is_pair(ptys), [&]() { return al_tail(ptys); }, [&]() { return nullptr; });
    const auto et_head = al_if((al_is_pair(et0) && al_is_sym(al_head(et0))), [&]() { return al_string_downcase(al_str(al_head(et0))); }, [&]() { return ""; });
    const auto et_is_tup = al_equal(et_head, "tuple");
    const auto nil_generic = al_and(
      al_is_null(a),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(et0)),
          [&]() -> AlVal {
            return al_and(
              xar_cpp_ty_mentions_tpset_p(et0, callee_tpset),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  if (al_equal(et_head, "list") ||
                    al_equal(et_head, "vec") ||
                    al_equal(et_head, "pvec") ||
                    al_equal(et_head, "map")) {
                    return "{}";
                  } else if (al_equal(et_head, "?")) {
                    return "std::nullopt";
                  } else {
                    return nullptr;
                  }
                }();
              }
            );
          }
        );
      }
    );
    const auto str_to_tparam = al_and(
      al_is_str(a),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(et0)),
          [&]() -> AlVal {
            return xar_cpp_ty_mentions_tpset_p(et0, callee_tpset);
          }
        );
      }
    );
    const auto et = [&]() -> AlVal {
      if ((!al_is_null(et0)) &&
        (!al_truthy(et_is_tup)) &&
        al_truthy(xar_cpp_ty_mentions_tpset_p(et0, callee_tpset))) {
        return nullptr;
      } else {
        return et0;
      }
    }();
    const auto et_str = al_if(al_is_null(et), [&]() { return nullptr; }, [&]() { return xar_cpp_render_type(et, xar_env_kw(env), ty_env, stbl); });
    const auto s = [&]() -> AlVal {
      if (al_is_str(nil_generic)) {
        return nil_generic;
      } else if (al_truthy(str_to_tparam)) {
        return al_cat("std::string(", xar_cpp_escape_str(a), ")");
      } else if (al_is_str(et_str) && (al_len(et_str) > int64_t{0})) {
        return xar_cpp_render_typed_expr(a, et_str, env, stbl);
      } else {
        return xar_cpp_render_expr(a, env, stbl);
      }
    }();
    return xar_cpp_render_call_args(
      al_tail(xs),
      rem_pt,
      callee_tpset,
      env,
      ty_env,
      stbl,
      al_cons(s, acc)
    );
  } else {
    return al_reverse(al_cons(xar_cpp_render_expr(xs, env, stbl), acc));
  }
}

/// Check whether an expression produces a boxed `AlBox<T>` value (either a boxed struct accessor call or a local var with `AlBox<` type).
[[nodiscard]] AlVal xar_cpp_expr_is_boxed_p(auto arg, auto env, auto stbl) {
  if (al_is_null(stbl)) {
    return nullptr;
  } else if (al_is_sym(arg)) {
    const auto s = xar_cpp_env_lookup(al_str(arg), env, stbl);
    const auto lt = al_get(stbl, al_cat("__cpp_ltype_", s));
    return al_and(
      al_is_str(lt),
      [&]() -> AlVal {
        return (al_string_eq_at(lt, int64_t{0}, "AlBox<") ||
          al_string_eq_at(lt, int64_t{0}, "std::shared_ptr<"));
      }
    );
  } else if (al_is_pair(arg) &&
    al_is_sym(al_head(arg)) &&
    (xar_proper_list_len(al_tail(arg)) == int64_t{1})) {
    const auto bx = al_get(stbl, "__cpp_acc_boxed");
    const auto hn = al_str(al_head(arg));
    if (al_is_null(bx) || (!(al_is_null(al_get(xar_env_rmap(env), hn))))) {
      return nullptr;
    } else {
      const auto [tmod, mem] = xar_resolve_mod_sym(hn, nullptr, env, stbl);
      const auto low = [&]() -> AlVal {
        if (!al_is_null(tmod)) {
          return al_cat(tmod, "/", al_string_downcase(mem));
        } else {
          const auto cm = xar_env_curmod(env);
          const auto l0 = al_string_downcase(hn);
          if ((!al_is_null(cm)) && al_has(bx, al_cat(cm, "/", l0))) {
            return al_cat(cm, "/", l0);
          } else {
            return l0;
          }
        }
      }();
      return al_has(bx, low);
    }
  } else {
    return nullptr;
  }
}

/// Try to resolve a 1-arg `(struct-field x)` call into idiomatic C++20 member access `x.field` (or `x->field` for `AlBox<T>`).
[[nodiscard]] AlVal xar_cpp_try_struct_acc(auto hn, auto arg, auto env, auto stbl) {
  if (al_is_null(stbl) || (!(al_is_null(al_get(xar_env_rmap(env), hn))))) {
    return nullptr;
  } else {
    const auto accs = al_get(stbl, "__cpp_accs");
    if (al_is_null(accs)) {
      return nullptr;
    } else {
      const auto [tmod, mem] = xar_resolve_mod_sym(hn, nullptr, env, stbl);
      const auto low = [&]() -> AlVal {
        if (!al_is_null(tmod)) {
          return al_cat(tmod, "/", al_string_downcase(mem));
        } else {
          const auto cm = xar_env_curmod(env);
          const auto l0 = al_string_downcase(hn);
          if ((!al_is_null(cm)) && al_has(accs, al_cat(cm, "/", l0))) {
            return al_cat(cm, "/", l0);
          } else {
            return l0;
          }
        }
      }();
      const auto fld = al_get(accs, low);
      if (al_is_str(fld)) {
        const auto op = (al_truthy(xar_cpp_expr_is_boxed_p(arg, env, stbl)) ? "->" : ".");
        return al_cat(xar_cpp_wrap_recv(xar_cpp_render_expr(arg, env, stbl)), op, fld);
      } else {
        return nullptr;
      }
    }
  }
}

/// Try to resolve a 1-arg `(struct-p x)` or `(variant-p x)` predicate call into `al_is<Type>(x)` with proper namespace qualification.
[[nodiscard]] AlVal xar_cpp_try_type_pred(auto hn, auto arg, auto env, auto stbl) {
  if (al_is_null(stbl) || (!(al_is_null(al_get(xar_env_rmap(env), hn))))) {
    return nullptr;
  } else {
    const auto preds = al_get(stbl, "__cpp_preds");
    if (al_is_null(preds)) {
      return nullptr;
    } else {
      const auto [tmod, mem] = xar_resolve_mod_sym(hn, nullptr, env, stbl);
      const auto cm = xar_env_curmod(env);
      const auto low = [&]() -> AlVal {
        if (!al_is_null(tmod)) {
          return al_cat(tmod, "/", al_string_downcase(mem));
        } else {
          const auto l0 = al_string_downcase(hn);
          if ((!al_is_null(cm)) && al_has(preds, al_cat(cm, "/", l0))) {
            return al_cat(cm, "/", l0);
          } else {
            return l0;
          }
        }
      }();
      const auto entry = al_get(preds, low);
      if (al_is_pair(entry)) {
        const auto pm = al_head(entry);
        const auto pshort = al_tail(entry);
        const auto tname = al_if((al_is_null(pm) || ((!al_is_null(cm)) && al_equal(cm, pm))), [&]() { return pshort; }, [&]() { return al_cat(xar_cpp_fmt_mod_path(pm, xar_env_kw(env)), "::", pshort); });
        return al_cat("al_is<", tname, ">(", xar_cpp_render_expr(arg, env, stbl), ")");
      } else {
        return nullptr;
      }
    }
  }
}

/// Wrap a statement-oriented Alien form in an immediately invoked C++20 lambda returning `ret-ty` (`AlVal` or `std::tuple<AlVal, ...>`).
[[nodiscard]] AlVal xar_cpp_render_iife_ret(auto expr, auto ret_ty, auto multi_ret, auto env, auto stbl) {
  const auto cap = xar_cpp_cap_ref(stbl);
  const auto rmode = (al_truthy(multi_ret) ? "ret-typed" : "ret");
  const auto stbl_any = al_put(xar_cpp_stbl_in_fn(stbl), "__cpp_cur_ret_ty", al_if(al_truthy(multi_ret), [&]() { return ret_ty; }, [&]() { return nullptr; }));
  const auto bstr = xar_cpp_render_stmts(
    al_list(expr),
    rmode,
    int64_t{1},
    env,
    stbl_any,
    multi_ret,
    nullptr
  );
  return al_cat(cap, "() -> ", ret_ty, " {\n", bstr, "}()");
}

/// Wrap a statement-oriented Alien form in an immediately invoked C++20 lambda (`[&]` locally, `[]` at namespace scope).
[[nodiscard]] AlVal xar_cpp_render_iife(auto expr, auto env, auto stbl) {
  return xar_cpp_render_iife_ret(expr, "AlVal", nullptr, env, stbl);
}

/// Check whether any `setq` inside `forms` mutates a symbol in `outer-rmap` that is not shadowed by `local-set`.
[[nodiscard]] AlVal xar_cpp_mutates_outer_p(auto forms, auto outer_rmap, auto local_set) {
  if (!al_is_pair(forms)) {
    return nullptr;
  } else if (al_is_sym(al_head(forms)) &&
    (al_eq(al_head(forms), al_sym("quote")) || al_eq(al_head(forms), al_sym("quasiquote")))) {
    return nullptr;
  } else if (al_is_sym(al_head(forms)) &&
    al_eq(al_head(forms), al_sym("setq")) &&
    al_is_pair(al_tail(forms)) &&
    al_is_sym(al_head(al_tail(forms)))) {
    const auto nm = al_str(al_head(al_tail(forms)));
    if (al_has(outer_rmap, nm) && (!(al_has(local_set, nm)))) {
      return true;
    } else {
      return xar_cpp_mutates_outer_p(al_tail(al_tail(forms)), outer_rmap, local_set);
    }
  } else {
    return al_or(
      xar_cpp_mutates_outer_p(al_head(forms), outer_rmap, local_set),
      [&]() -> AlVal {
        return xar_cpp_mutates_outer_p(al_tail(forms), outer_rmap, local_set);
      }
    );
  }
}

/// Extract raw parameter name strings into a set for checking whether a lambda mutates outer captured variables.
[[nodiscard]] AlVal xar_cpp_param_raw_set(auto ps, auto is_macro, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else if (al_is_pair(ps) &&
    al_is_sym(al_head(ps)) &&
    al_equal(al_string_downcase(al_str(al_head(ps))), "&rest")) {
    if (al_is_pair(al_tail(ps))) {
      const auto [sym, _ht, _ty, _hp, _pr] = xar_split_typed_param(al_head(al_tail(ps)));
      if (al_is_sym(sym)) {
        return al_put(acc, al_str(sym), true);
      } else {
        return acc;
      }
    } else {
      return acc;
    }
  } else if (al_is_pair(ps)) {
    const auto [sym, _ht, _ty, _hp, _pr] = xar_split_typed_param(al_head(ps));
    return xar_cpp_param_raw_set(
      al_tail(ps),
      is_macro,
      al_if(al_is_sym(sym), [&]() { return al_put(acc, al_str(sym), true); }, [&]() { return acc; })
    );
  } else if (al_is_sym(ps)) {
    return al_put(acc, al_str(ps), true);
  } else {
    return acc;
  }
}

/// Render a `(lambda ((x T) y) [-> RetType] body...)` form as a C++20 `[=](...)` lambda (`[]` at namespace scope, `[&]` only when mutating outer vars via `setq`).
[[nodiscard]] AlVal xar_cpp_render_lambda_expr(auto params, auto rest, auto env, auto stbl) {
  const auto [has_ret, raw_ret, body] = xar_split_defun_body(rest);
  const auto [pnames, ptypes, has_rest, _preqs, _uniqs, env2] = xar_cpp_bind_params(params, nullptr, env, stbl);
  const auto [ret_ty_expr, _hrp, _rpred] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
    if (al_truthy(has_ret)) {
      return xar_split_ret_refinement_tp(
        raw_ret,
        stbl,
        xar_eff_tpset(nullptr, stbl),
        xar_env_to_mod_ctx(env)
      );
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr);
    }
  }();
  const auto kw = xar_env_kw(env);
  const auto b1 = al_if(al_is_null(body), [&]() { return al_list(nullptr); }, [&]() { return body; });
  const auto muts0 = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__cpp_muts"); });
  const auto lam_muts = al_if(al_is_null(muts0), [&]() { return xar_cpp_collect_muts(b1, AlMap{}); }, [&]() { return muts0; });
  const auto pm_set = al_if(al_is_null(params), [&]() { return nullptr; }, [&]() { return xar_cpp_param_raw_set(params, nullptr, AlMap{}); });
  const auto need_ref = al_and(
    xar_cpp_in_fn_p(stbl),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(lam_muts)),
        [&]() -> AlVal {
          return al_and(
            (al_len(al_map_keys(lam_muts)) > int64_t{0}),
            [&]() -> AlVal {
              return xar_cpp_mutates_outer_p(
                b1,
                xar_env_rmap(env),
                al_if(al_is_null(pm_set), [&]() { return AlMap{}; }, [&]() { return pm_set; })
              );
            }
          );
        }
      );
    }
  );
  const auto cap = [&]() -> AlVal {
    if (!al_truthy(xar_cpp_in_fn_p(stbl))) {
      return "[]";
    } else if (al_truthy(need_ref)) {
      return "[&]";
    } else {
      return "[=]";
    }
  }();
  const auto used_syms = al_if(al_is_null(pm_set), [&]() { return AlMap{}; }, [&]() { return xar_cpp_collect_form_refs_in(b1, pm_set, AlMap{}); });
  const auto pstr = xar_cpp_fmt_params_def(pnames, ptypes, params, has_rest, used_syms, nullptr);
  const auto multi_ret = al_and(has_ret, [&]() -> AlVal { return xar_cpp_multi_ret_ty_p(ret_ty_expr); });
  const auto ret_ann = al_if(al_truthy(has_ret), [&]() { return xar_cpp_render_ret_type_tp(ret_ty_expr, kw, env2, stbl, nullptr); }, [&]() { return "AlVal"; });
  const auto ret_mode = ((al_equal(ret_ann, "AlVal") || (al_len(ret_ann) == int64_t{0})) ? "ret" : "ret-typed");
  const auto stbl_fn0 = xar_cpp_record_param_types(pnames, ptypes, xar_cpp_stbl_in_fn(stbl));
  const auto stbl_fn = xar_cpp_record_param_lists(pnames, params, nullptr, env2, stbl_fn0);
  const auto stbl_m = al_put(stbl_fn, "__cpp_muts", al_if((al_len(al_map_keys(lam_muts)) == int64_t{0}), [&]() { return nullptr; }, [&]() { return lam_muts; }));
  const auto stbl_body = al_if((al_equal(ret_mode, "ret-typed") && (!al_truthy(multi_ret))), [&]() { return al_put(stbl_m, "__cpp_cur_ret_ty", ret_ann); }, [&]() { return al_put(stbl_m, "__cpp_cur_ret_ty", nullptr); });
  const auto bstr = xar_cpp_render_stmts(b1, ret_mode, int64_t{1}, env2, stbl_body, multi_ret, nullptr);
  return al_cat(cap, "(", pstr, ") -> ", ret_ann, " {\n", bstr, "}");
}

/// Check whether an expression unconditionally yields `int64_t` regardless of operand types so matching `if` branches can emit bare `?:`.
[[nodiscard]] AlVal xar_cpp_static_int_expr_p(auto e, auto env) {
  if (al_is_int(e)) {
    return ((e <= int64_t{9223372036854775807LL}) && (e >= int64_t{-9223372036854775807LL-1}));
  } else if (al_is_pair(e) && al_is_sym(al_head(e))) {
    const auto hn = al_str(al_head(e));
    return (al_is_null(al_get(xar_env_rmap(env), hn)) &&
      (al_equal(hn, "len") ||
        al_equal(hn, "string-length") ||
        al_equal(hn, "vec-len") ||
        al_equal(hn, "i64-vec-len") ||
        al_equal(hn, "i32-vec-len") ||
        al_equal(hn, "u8-vec-len") ||
        al_equal(hn, "string-find") ||
        al_equal(hn, "bytes-find-byte") ||
        al_equal(hn, "bytes-skip-ws") ||
        al_equal(hn, "bytes-u32-at") ||
        al_equal(hn, "int") ||
        al_equal(hn, "f64->int")));
  } else {
    return nullptr;
  }
}

/// Infer a statically known non-`AlVal` C++20 type for `e` when guaranteed identical across branches (preventing `AlVal` ternary ambiguity).
[[nodiscard]] AlVal xar_cpp_static_ty(auto e, auto env, auto stbl) {
  if (al_truthy(xar_cpp_static_int_expr_p(e, env))) {
    return "int64_t";
  } else if (al_truthy(xar_cpp_static_bool_p(e, env, stbl))) {
    return "bool";
  } else if (al_is_f64(e)) {
    return "double";
  } else if (al_is_pair(e) && al_eq(al_head(e), al_sym("quote")) && al_is_sym(al_head(al_tail(e)))) {
    return "AlSym";
  } else if (al_is_sym(e) && (!al_is_null(e)) && (!(al_eq(e, true))) && (!al_is_null(stbl))) {
    const auto lt = xar_cpp_resolve_alias(
      al_get(stbl, al_cat("__cpp_ltype_", xar_cpp_env_lookup(al_str(e), env, stbl))),
      env,
      stbl
    );
    if (al_is_str(lt) &&
      (!(al_equal(lt, "AlVal"))) &&
      (!(al_equal(lt, "auto"))) &&
      (!(al_string_eq_at(lt, int64_t{0}, "AlBox<")))) {
      return lt;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Check whether two simple inline `if` branches have guaranteed-identical non-`AlVal` C++20 types safe for bare `?:`.
[[nodiscard]] AlVal xar_cpp_ternary_same_kind_p(auto a, auto b, auto env, auto stbl) {
  return al_or(
    (al_is_str(a) && al_is_str(b)),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto ta = xar_cpp_static_ty(a, env, stbl);
        const auto tb = xar_cpp_static_ty(b, env, stbl);
        return (al_is_str(ta) && al_is_str(tb) && al_equal(ta, tb));
      }();
    }
  );
}

/// Render each element of a `(vec ...)` expression using matching tuple element types when known.
[[nodiscard]] AlVal xar_cpp_render_tuple_args(auto xs, auto etys, auto env, auto stbl, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(xs)) {
    const auto et = al_if(al_is_pair(etys), [&]() { return al_head(etys); }, [&]() { return nullptr; });
    const auto rem_et = al_if(al_is_pair(etys), [&]() { return al_tail(etys); }, [&]() { return nullptr; });
    const auto s = al_if((al_is_str(et) && (al_len(et) > int64_t{0})), [&]() { return xar_cpp_render_typed_expr(al_head(xs), et, env, stbl); }, [&]() { return xar_cpp_render_expr(al_head(xs), env, stbl); });
    return xar_cpp_render_tuple_args(al_tail(xs), rem_et, env, stbl, al_cons(s, acc));
  } else {
    return al_reverse(al_cons(xar_cpp_render_expr(xs, env, stbl), acc));
  }
}

/// Render a C++20 expression in typed value/return position, adapting `nil`, `bool`, strings, lists, tuples, pairs, optional narrowing, and generic ADT constructors.
[[nodiscard]] AlVal xar_cpp_render_typed_expr(auto expr, auto rty, auto env, auto stbl) {
  const auto rty_res = xar_cpp_resolve_alias(rty, env, stbl);
  const auto is_opt = (al_is_str(rty_res) && al_string_eq_at(rty_res, int64_t{0}, "std::optional<"));
  const auto is_vec = (al_is_str(rty_res) && al_string_eq_at(rty_res, int64_t{0}, "std::vector<"));
  const auto is_map = al_and(
    al_is_str(rty_res),
    [&]() -> AlVal {
      return (al_equal(rty_res, "AlMap") || al_string_eq_at(rty_res, int64_t{0}, "std::unordered_map<"));
    }
  );
  const auto is_pair = (al_is_str(rty_res) && al_string_eq_at(rty_res, int64_t{0}, "std::pair<"));
  const auto tup_ets = xar_cpp_tuple_elem_tys(rty_res);
  if (al_is_null(expr) && al_truthy(is_opt)) {
    return "std::nullopt";
  } else if (al_is_null(expr) && al_equal(rty_res, "bool")) {
    return "false";
  } else if (al_is_null(expr) && (al_truthy(is_vec) || al_truthy(is_map))) {
    return "{}";
  } else if (al_truthy(is_map) &&
    al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    ((al_equal(al_str(al_head(expr)), "make-map") && al_is_null(al_tail(expr))) ||
      (al_equal(al_str(al_head(expr)), "map") && al_is_null(al_tail(expr))))) {
    return "{}";
  } else if (al_equal(rty_res, "bool") &&
    (!(al_is_pair(expr) && al_is_sym(al_head(expr)) && al_truthy(xar_cpp_compound_form_p(expr))))) {
    return xar_cpp_render_cond(expr, env, stbl);
  } else if ((!al_is_null(tup_ets)) &&
    al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_truthy(xar_str_eq2(al_str(al_head(expr)), "vec", "__xa_vec_lit"))) {
    const auto vals = xar_cpp_render_tuple_args(al_tail(expr), tup_ets, env, stbl, nullptr);
    return xar_fmt_delim("std::make_tuple(", ")", vals, "  ", nullptr, int64_t{88});
  } else if (al_truthy(is_pair) &&
    al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_equal(al_str(al_head(expr)), "cons") &&
    (xar_proper_list_len(al_tail(expr)) == int64_t{2})) {
    return al_cat(rty, "{", xar_cpp_render_expr(al_head(al_tail(expr)), env, stbl), ", ", xar_cpp_render_expr(al_head(al_tail(al_tail(expr))), env, stbl), "}");
  } else if (al_truthy(is_vec) &&
    al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    (al_equal(al_str(al_head(expr)), "list") ||
      al_equal(al_str(al_head(expr)), "vec") ||
      al_equal(al_str(al_head(expr)), "__xa_vec_lit"))) {
    const auto vals = xar_cpp_render_expr_list(al_tail(expr), env, stbl, nullptr);
    if (al_is_null(vals)) {
      return al_cat(rty, "{}");
    } else {
      return xar_fmt_delim(al_cat(rty, "{"), "}", vals, "  ", true, int64_t{88});
    }
  } else if (al_equal(rty_res, "std::string") &&
    al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_equal(al_str(al_head(expr)), "if") &&
    (xar_proper_list_len(al_tail(expr)) >= int64_t{2})) {
    const auto args = al_tail(expr);
    const auto a_th = al_head(al_tail(args));
    const auto a_el = al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return al_head(al_tail(al_tail(args))); }, [&]() { return nullptr; });
    const auto c = xar_cpp_render_cond(al_head(args), env, stbl);
    const auto th = xar_cpp_render_expr(a_th, env, stbl);
    const auto el = al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return xar_cpp_render_expr(a_el, env, stbl); }, [&]() { return "\"\""; });
    if (al_truthy(xar_str_contains_p(c, "\n")) ||
      al_truthy(xar_str_contains_p(th, "\n")) ||
      al_truthy(xar_str_contains_p(el, "\n")) ||
      al_truthy(xar_cpp_compound_form_p(a_th)) ||
      al_truthy(xar_cpp_compound_form_p(a_el))) {
      return xar_cpp_render_expr(expr, env, stbl);
    } else {
      return al_cat("(", c, " ? al_str(", th, ") : al_str(", el, "))");
    }
  } else if (al_is_str(rty_res) &&
    (al_len(rty_res) > int64_t{0}) &&
    al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_truthy(xar_adt_ctor_head_p(al_str(al_head(expr)), env, stbl))) {
    return xar_cpp_render_adt_lit_ty(al_str(al_head(expr)), al_tail(expr), env, stbl, rty_res);
  } else if (al_is_str(rty_res) &&
    (al_len(rty_res) > int64_t{0}) &&
    al_is_sym(expr) &&
    al_is_null(al_get(xar_env_rmap(env), al_str(expr))) &&
    al_truthy(xar_adt_zero_field_in_p(expr, env, stbl))) {
    return xar_cpp_render_adt_lit_ty(al_str(expr), nullptr, env, stbl, rty_res);
  } else if (al_is_str(rty_res) &&
    (al_len(rty_res) > int64_t{0}) &&
    al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    (!(al_is_null(xar_t15_cpp_generic_targs(al_str(al_head(expr)), rty_res, env, stbl))))) {
    const auto hn = al_str(al_head(expr));
    const auto targs = xar_t15_cpp_generic_targs(hn, rty_res, env, stbl);
    const auto fn = xar_cpp_env_lookup(hn, env, stbl);
    const auto vals = xar_cpp_render_expr_list(al_tail(expr), env, stbl, nullptr);
    return xar_fmt_delim(al_cat(fn, targs, "("), ")", vals, "  ", nullptr, int64_t{88});
  } else if (al_is_str(rty_res) &&
    (al_len(rty_res) > int64_t{0}) &&
    al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_truthy([&]() -> AlVal {
      const auto hn = al_str(al_head(expr));
      const auto rc = xar_strip_blk_cmts(rty_res);
      return al_and(
        al_or(
          xar_str_eq2(hn, "get", "map-get"),
          [&]() -> AlVal {
            return xar_str_eq2(hn, "get-or", "map-get-or");
          }
        ),
        [&]() -> AlVal {
          return ((!(al_equal(rc, "AlVal"))) && (!(al_equal(rc, "auto"))) && (!(al_equal(rc, "void"))));
        }
      );
    }())) {
    return al_cat("al_narrow<", xar_strip_blk_cmts(rty_res), ">(", xar_cpp_render_expr(expr, env, stbl), ")");
  } else if (al_is_sym(expr) &&
    al_is_str(rty_res) &&
    (al_len(rty_res) > int64_t{0}) &&
    (!al_is_null(stbl))) {
    const auto v = xar_cpp_render_expr(expr, env, stbl);
    const auto lt0 = xar_cpp_binding_ty(v, stbl);
    const auto lt = xar_cpp_resolve_alias(lt0, env, stbl);
    const auto rty_c = xar_strip_blk_cmts(rty_res);
    const auto lt_c = al_if(al_is_str(lt), [&]() { return xar_strip_blk_cmts(lt); }, [&]() { return nullptr; });
    if ((!al_truthy(is_opt)) &&
      (!(al_equal(rty_c, "AlVal"))) &&
      al_is_str(lt_c) &&
      al_string_eq_at(lt_c, int64_t{0}, "std::optional<")) {
      if (al_equal(lt_c, "std::optional<>") || al_equal(lt_c, al_cat("std::optional<", rty_c, ">"))) {
        return al_cat("(*", v, ")");
      } else {
        return al_cat("al_narrow<", rty, ">(", v, ")");
      }
    } else if (al_truthy(is_vec) &&
      al_is_str(lt_c) &&
      al_string_eq_at(lt_c, int64_t{0}, "std::vector<") &&
      (!(al_equal(lt_c, rty_c)))) {
      return al_cat("al_narrow<", rty, ">(", v, ")");
    } else if (al_truthy(is_opt) &&
      al_is_str(lt_c) &&
      ((al_string_eq_at(lt_c, int64_t{0}, "std::optional<") &&
          (!(al_equal(lt_c, "std::optional<>"))) &&
          (!(al_equal(lt_c, rty_c)))) ||
        al_equal(lt_c, "AlVal") ||
        al_equal(lt_c, "auto"))) {
      return al_cat("al_narrow<", rty, ">(", v, ")");
    } else if (al_equal(lt_c, "auto") &&
      (!(al_equal(rty_c, "auto"))) &&
      (!(al_equal(rty_c, "void"))) &&
      (!(al_equal(rty_c, "AlVal")))) {
      return al_cat("al_narrow<", rty, ">(", v, ")");
    } else {
      return v;
    }
  } else {
    return xar_cpp_render_expr(expr, env, stbl);
  }
}

/// Render a C++20 expression in tail return position, propagating the enclosing function's concrete return type.
[[nodiscard]] AlVal xar_cpp_render_ret_expr(auto expr, auto env, auto stbl) {
  const auto rty = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__cpp_cur_ret_ty"); });
  const auto s = xar_cpp_render_typed_expr(expr, rty, env, stbl);
  if (al_truthy(xar_cpp_ret_needs_narrow_p(expr, rty, s, env, stbl))) {
    return al_cat("al_narrow<", rty, ">(", s, ")");
  } else {
    return s;
  }
}

/// Declared C++20 type of a bound name, preferring the `match`-visible local type and falling back to
/// the parameter type recorded for the dynamic `AlVal` bindings `match` deliberately skips.
[[nodiscard]] AlVal xar_cpp_binding_ty(auto nm, auto stbl) {
  if (al_is_null(stbl) || (!al_is_str(nm))) {
    return nullptr;
  } else {
    const auto lt = al_get(stbl, al_cat("__cpp_ltype_", nm));
    if (al_is_str(lt)) {
      return lt;
    } else {
      return al_get(stbl, al_cat("__cpp_vty_", nm));
    }
  }
}

/// True when a rendered C++20 type name is a declared alias of a closed union, so its spelling is an
/// `AlVal` whose scalar conversions are `explicit` even though the alias name hides that.
[[nodiscard]] AlVal xar_cpp_dyn_alias_p(auto lt, auto stbl) {
  return al_and(
    al_is_str(lt),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(stbl)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto tgt = al_get(stbl, al_cat("__type_target_", al_string_downcase(lt)));
            return al_and(
              (!al_is_null(tgt)),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto c = xar_canon_or_nil_ty(tgt);
                  return al_or(
                    xar_ty_opt_p(c),
                    [&]() -> AlVal {
                      return (al_is_pair(c) &&
                        al_is_sym(al_head(c)) &&
                        (!al_is_null(al_head(c))) &&
                        al_equal(al_string_downcase(al_str(al_head(c))), "or"));
                    }
                  );
                }();
              }
            );
          }();
        }
      );
    }
  );
}

/// True when a tail `return <name>;` needs an explicit `al_narrow<R>` conversion: C++20 declares the
/// `AlVal` scalar conversions `explicit` and `std::optional<T>` never converts to `T` at all, so a
/// union or nullable binding that a preceding predicate test narrowed would not compile bare.
[[nodiscard]] AlVal xar_cpp_ret_needs_narrow_p(auto expr, auto rty, auto s, auto env, auto stbl) {
  return al_and(
    al_is_str(rty),
    [&]() -> AlVal {
      return al_and(
        (al_len(rty) > int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            (!(al_equal(rty, "auto"))),
            [&]() -> AlVal {
              return al_and(
                (!(al_equal(rty, "void"))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_string_eq_at(rty, int64_t{0}, "AlVal"))),
                    [&]() -> AlVal {
                      return al_and(
                        (!al_is_null(expr)),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_sym(expr),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(s, xar_cpp_env_lookup(al_str(expr), env, stbl)),
                                [&]() -> AlVal {
                                  return [&]() -> AlVal {
                                    const auto lt = xar_cpp_binding_ty(s, stbl);
                                    return al_and(
                                      al_is_str(lt),
                                      [&]() -> AlVal {
                                        return al_and(
                                          (!(al_equal(lt, rty))),
                                          [&]() -> AlVal {
                                            return al_or(
                                              al_equal(lt, "auto"),
                                              [&]() -> AlVal {
                                                return al_or(
                                                  al_string_eq_at(lt, int64_t{0}, "AlVal"),
                                                  [&]() -> AlVal {
                                                    return al_or(
                                                      al_string_eq_at(lt, int64_t{0}, "std::optional<"),
                                                      [&]() -> AlVal {
                                                        return xar_cpp_dyn_alias_p(lt, stbl);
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
            }
          );
        }
      );
    }
  );
}

/// Split rendered C++20 call arguments into `k` fixed leading arguments plus one braced
/// `{...}` tail, so a call to a variadic `&rest` function matches the single
/// `const std::vector<T>&` parameter its rendered signature declares.
[[nodiscard]] AlVal xar_cpp_pack_args_loop(auto vals, auto k, auto acc) {
  if (k <= int64_t{0}) {
    return al_reverse(al_cons(al_cat("{", al_string_join(vals, ", "), "}"), acc));
  } else {
    return xar_cpp_pack_args_loop(
      al_tail(vals),
      al_fx_sub(k, int64_t{1}),
      al_cons(al_head(vals), acc)
    );
  }
}

/// Pack a C++20 call's variadic tail, leaving the arguments untouched for fixed-arity callees and for
/// calls that supply fewer arguments than the callee's fixed parameters.
[[nodiscard]] AlVal xar_cpp_pack_args(auto vals, auto k) {
  if ((k < int64_t{0}) || (xar_proper_list_len(vals) < k)) {
    return vals;
  } else {
    return xar_cpp_pack_args_loop(vals, k, nullptr);
  }
}

/// Render a call to a user-defined function, resolving the callee's prescanned parameter types (in
/// callee module scope) so bare ADT variant arguments and variadic `&rest` tails render against the
/// signature they target.
[[nodiscard]] AlVal xar_cpp_render_user_call(auto hn, auto args, auto env, auto stbl) {
  const auto fn = xar_cpp_env_lookup(hn, env, stbl);
  const auto ptmap = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__cpp_fn_ptys"); });
  const auto entry = [&]() -> AlVal {
    if (al_is_null(ptmap)) {
      return nullptr;
    } else {
      const auto cm = xar_env_curmod(env);
      if ((al_bytes_find_byte(hn, int64_t{0}, int64_t{47}) < int64_t{0}) &&
        al_truthy([&]() -> AlVal {
          const auto uq = xar_env_unqual(env);
          return (al_is_null(uq) || (!(al_has(uq, al_string_downcase(hn)))));
        }())) {
        const auto low = al_string_downcase(hn);
        const auto h1 = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_get(ptmap, al_cat(cm, "/", low)); });
        if (!al_is_null(h1)) {
          return h1;
        } else {
          return al_get(ptmap, low);
        }
      } else {
        const auto [tmod, mem] = xar_resolve_mod_sym(hn, nullptr, env, stbl);
        if (!al_is_null(tmod)) {
          return al_get(ptmap, al_cat(tmod, "/", al_string_downcase(mem)));
        } else {
          const auto low = al_string_downcase(hn);
          const auto h1 = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_get(ptmap, al_cat(cm, "/", low)); });
          if (!al_is_null(h1)) {
            return h1;
          } else {
            return al_get(ptmap, low);
          }
        }
      }
    }
  }();
  const auto vals0 = [&]() -> AlVal {
    if (al_is_null(entry)) {
      return xar_cpp_render_expr_list(args, env, stbl, nullptr);
    } else {
      const auto ty_env = xar_cpp_env_for_callee_mod(env, al_at_c<0>(entry), stbl);
      return xar_cpp_render_call_args(
        args,
        al_at_c<2>(entry),
        al_at_c<1>(entry),
        env,
        ty_env,
        stbl,
        nullptr
      );
    }
  }();
  const auto vals = xar_cpp_pack_args(vals0, xar_varfn_call_k(hn, env, stbl, "cpp"));
  return xar_fmt_delim(al_cat(fn, "("), ")", vals, "  ", nullptr, int64_t{88});
}

/// Render an indexed lookup (`at`/`vec-ref`/`nth`), emitting compile-time `al_at_c<K>(c)` for non-negative integer literals (supporting `std::tuple`).
[[nodiscard]] AlVal xar_cpp_render_index_call(auto fn_dyn, auto c_ast, auto i_ast, auto env, auto stbl) {
  const auto cs = xar_cpp_render_expr(c_ast, env, stbl);
  if (al_is_int(i_ast) && (i_ast >= int64_t{0}) && (i_ast <= int64_t{64})) {
    return al_cat("al_at_c<", al_str(i_ast), ">(", cs, ")");
  } else {
    return al_cat(fn_dyn, "(", cs, ", ", xar_cpp_render_expr(i_ast, env, stbl), ")");
  }
}

/// Render indexed access and primitive runtime calls before compound expressions.
// local
[[nodiscard]] std::string xar_cpp_render_primitive_call(auto expr, std::string hn, auto args, int64_t n, auto env, auto stbl) {
  return xar_cge_m_cond(
    hn,
    n,
    xar_cpp_m_call(args, env, stbl),
    ((al_equal(hn, "at") ||
        al_equal(hn, "char-code-at") ||
        al_equal(hn, "byte") ||
        al_equal(hn, "elt")) &&
      (n == int64_t{2}))(xar_cpp_render_index_call("al_at", al_head(args), al_head(al_tail(args)), env, stbl)),
    "al_at_c<0>"(int64_t{1}, "char-code"),
    "al_string_ref"(int64_t{2}, "string-ref"),
    (al_equal(hn, "nth") && (n == int64_t{2}))(xar_cpp_render_index_call("al_nth", al_head(args), al_head(al_tail(args)), env, stbl)),
    ((al_equal(hn, "vec-ref") ||
        al_equal(hn, "pvec-ref") ||
        al_equal(hn, "xa-pvec-ref") ||
        al_equal(hn, "i64-vec-ref") ||
        al_equal(hn, "f64-vec-ref") ||
        al_equal(hn, "f32-vec-ref") ||
        al_equal(hn, "i32-vec-ref") ||
        al_equal(hn, "u8-vec-ref")) &&
      (n == int64_t{2}))(xar_cpp_render_index_call(
      "al_vec_ref",
      al_head(args),
      al_head(al_tail(args)),
      env,
      stbl
    )),
    "al_i64_vec_from_list"(int64_t{1}, "i64-vec-from-list"),
    "al_f64_vec_from_list"(int64_t{1}, "f64-vec-from-list"),
    "al_f32_vec_from_list"(int64_t{1}, "f32-vec-from-list"),
    "al_i32_vec_from_list"(int64_t{1}, "i32-vec-from-list"),
    "al_u8_vec_from_list"(int64_t{1}, "u8-vec-from-list"),
    "al_vec_sum"(int64_t{1}, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum"),
    "al_i32_vec_make"(int64_t{2}, "i32-vec-make"),
    "al_i64_vec_make"(int64_t{2}, "i64-vec-make"),
    "al_f64_vec_make"(int64_t{2}, "f64-vec-make"),
    "al_f32_vec_make"(int64_t{2}, "f32-vec-make"),
    "al_u8_vec_make"(int64_t{2}, "u8-vec-make"),
    "al_vec_make"(int64_t{2}, "vec-make"),
    "al_vec_set"(int64_t{3}, "vec-set", "pvec-set", "i32-vec-set", "i64-vec-set", "f64-vec-set", "f32-vec-set", "u8-vec-set"),
    "al_vec_push"(int64_t{2}, "vec-push", "pvec-push"),
    "al_vec_dot"(int64_t{2}, "i32-vec-dot", "i64-vec-dot", "f64-vec-dot", "f32-vec-dot"),
    "al_u8_vec_find"(int64_t{3}, "u8-vec-find"),
    "al_get"(int64_t{2}, "map-get", "get"),
    "al_map_get_or"(int64_t{3}, "map-get-or", "get-or"),
    "al_map_fold"(int64_t{3}, "map-fold"),
    "al_vec_get_or"(int64_t{3}, "vec-get-or", "pvec-get-or"),
    "al_list_head_or"(int64_t{2}, "list-head-or"),
    "al_has"(int64_t{2}, "map-has", "has"),
    "al_put"(int64_t{3}, "map-put", "put"),
    "al_del"(int64_t{2}, "map-del", "del"),
    "al_map_keys"(int64_t{1}, "map-keys"),
    "al_map_vals"(int64_t{1}, "map-vals"),
    "al_sub"(int64_t{3}, "slice", "substring", "sub", "vec-slice"),
    "al_len"(int64_t{1}, "string-length", "vec-len", "pvec-len", "xa-pvec-len", "map-len", "length", "slice-len", "bytes-len", "i64-vec-len", "f64-vec-len", "f32-vec-len", "i32-vec-len", "u8-vec-len", "len"),
    (xar_str_eq2(hn, "string-append", "cat"))([&]() -> AlVal {
      const auto vals = xar_cpp_render_expr_list(args, env, stbl, nullptr);
      if (al_is_null(vals)) {
        return "std::string{}";
      } else if (al_is_null(al_tail(vals))) {
        return al_head(vals);
      } else {
        return al_cat("al_cat(", al_string_join(vals, ", "), ")");
      }
    }()),
    "al_str"(int64_t{1}, "str", "number-to-string", "symbol-to-string", "f64->str", "f64-to-str"),
    "al_sym"(int64_t{1}, "string-to-symbol", "sym"),
    "al_int"(int64_t{1}, "int", "string-to-number", "f64->int", "f64-to-int"),
    "al_f64"(int64_t{1}, "f64", "int->f64", "int-to-f64"),
    "al_is_pair"(int64_t{1}, "pairp"),
    "al_is_vec"(int64_t{1}, "vecp", "pvecp", "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"),
    "al_is_sym"(int64_t{1}, "symbolp"),
    "al_is_str"(int64_t{1}, "stringp"),
    "al_is_int"(int64_t{1}, "numberp"),
    "al_is_f64"(int64_t{1}, "f64p"),
    "al_is_map"(int64_t{1}, "mapp"),
    "al_is_list"(int64_t{1}, "listp"),
    "al_is_future"(int64_t{1}, "futurep"),
    "al_is_pid"(int64_t{1}, "pidp"),
    "al_is_fn"(int64_t{1}, "fnp"),
    "al_reverse"(int64_t{1}, "reverse"),
    (al_equal(hn, "append") && (n >= int64_t{2}))([&]() -> AlVal {
      const auto vals = xar_cpp_render_expr_list(args, env, stbl, nullptr);
      return xar_render_helper_fold("al_append", al_tail(vals), al_head(vals));
    }()),
    "al_sha256"(int64_t{1}, "sha256"),
    "al_hmac_sha256"(int64_t{2}, "hmac-sha256"),
    "al_member"(int64_t{2}, "member"),
    "al_assoc"(int64_t{2}, "assoc"),
    "al_format_sexp"(int64_t{1}, "format-sexp"),
    "al_string_join"(int64_t{2}, "string-join"),
    "al_string_downcase"(int64_t{1}, "string-downcase"),
    "al_string_find"(int64_t{3}, "string-find"),
    "al_string_eq_at"(int64_t{3}, "string-eq-at"),
    "al_bytes_concat"(int64_t{1}, "bytes-concat"),
    "al_bytes_byte"(int64_t{1}, "bytes-byte"),
    "al_bytes_find_byte"(int64_t{3}, "bytes-find-byte"),
    "al_bytes_skip_ws"(int64_t{2}, "bytes-skip-ws"),
    "al_bytes_scan_atom"(int64_t{2}, "bytes-scan-atom"),
    "al_bytes_u32_at"(int64_t{2}, "bytes-u32-at"),
    "al_bytes_u32"(int64_t{1}, "bytes-u32"),
    "al_bytes_u64"(int64_t{1}, "bytes-u64"),
    "al_bytes_u16"(int64_t{1}, "bytes-u16"),
    "al_bytes_i64"(int64_t{1}, "bytes-i64"),
    "al_bytes_write_file"(int64_t{2}, "bytes-write-file"),
    "al_bytes_read_file"(int64_t{1}, "bytes-read-file"),
    "al_try"(int64_t{1}, "xa-try"),
    "al_parse_lisp"(int64_t{1}, "parse-lisp"),
    "al_try_parse_lisp"(int64_t{1}, "try-parse-lisp", "xa-std-parse-lisp-try"),
    "al_read_file"(int64_t{1}, "read-file", "mmap-file"),
    "al_jit_call"(_gt_x_eq_(int64_t{2}), "xa-jit-call"),
    "al_write_file"(int64_t{2}, "write-file"),
    "al_write_stdout"(int64_t{1}, "write-stdout"),
    "al_write_stderr"(int64_t{1}, "write-stderr"),
    "al_print_err"(int64_t{1}, "print-err"),
    "al_sys_exec"(int64_t{2}, "sys-exec"),
    "al_sys_time_ns"(int64_t{0}, "sys-time-ns"),
    "al_sys_wall_seconds"(int64_t{0}, "sys-wall-seconds"),
    "al_sys_stat"(int64_t{1}, "sys-stat"),
    "al_sys_argv"(int64_t{0}, "sys-argv"),
    "al_sys_env"(int64_t{1}, "sys-env"),
    "al_sys_mkdir"(int64_t{1}, "sys-mkdir"),
    "al_sys_unlink"(int64_t{1}, "sys-unlink"),
    "al_sys_rmdir"(int64_t{1}, "sys-rmdir"),
    "al_sys_exit"(int64_t{1}, "sys-exit"),
    "al_sys_getpid"(int64_t{0}, "sys-getpid"),
    "al_sys_sleep_ms"(int64_t{1}, "sys-sleep-ms"),
    "al_self"(int64_t{0}, "self"),
    "al_make_pid"(int64_t{2}, "make-pid"),
    "al_spawn"(_gt_x_eq_(int64_t{1}), "spawn"),
    "al_send"(int64_t{2}, "send"),
    "al_recv"(int64_t{0}, "recv"),
    "al_monitor"(int64_t{1}, "monitor"),
    "al_node_listen"(_gt_x_eq_(int64_t{1}), "node-listen"),
    "al_node_connect"(_gt_x_eq_(int64_t{1}), "node-connect"),
    "al_node_send"(_gt_x_eq_(int64_t{2}), "node-send"),
    "al_pmap"(int64_t{2}, "pmap", "pmap-vec"),
    "al_pfold"(int64_t{3}, "pfold"),
    "al_abs"(int64_t{1}, "abs"),
    "al_min"(int64_t{2}, "min"),
    "al_max"(int64_t{2}, "max"),
    "al_sqrt"(int64_t{1}, "sqrt"),
    "al_floor"(int64_t{1}, "floor"),
    "al_ceil"(int64_t{1}, "ceil"),
    "al_round"(int64_t{1}, "round"),
    "al_print"(int64_t{1}, "print"),
    t(xar_cpp_render_compound_call(expr, hn, args, n, env, stbl))
  );
}

/// Render constructors and compound expressions, falling back to scoped user calls.
// local
[[nodiscard]] std::string xar_cpp_render_compound_call(auto expr, std::string hn, auto args, int64_t n, auto env, auto stbl) {
  return xar_cge_m_cond(
    hn,
    n,
    xar_cpp_m_call(args, env, stbl),
    "al_cons"(int64_t{2}, "cons"),
    "al_head"(int64_t{1}, "car"),
    "al_tail"(int64_t{1}, "cdr"),
    "al_head(al_tail("("))")(int64_t{1}, "cadr"),
    "al_tail(al_tail("("))")(int64_t{1}, "cddr"),
    "al_head(al_head("("))")(int64_t{1}, "caar"),
    "al_tail(al_head("("))")(int64_t{1}, "cdar"),
    "al_head(al_tail(al_tail("(")))")(int64_t{1}, "caddr"),
    (al_equal(hn, "list") && (n == int64_t{0}))("nullptr"),
    (al_equal(hn, "list"))([&]() -> AlVal {
      const auto de = xar_t18b_cpp_dyn_list_elem(args, env, stbl);
      if (!al_is_null(de)) {
        return xar_fmt_delim(
          al_cat("std::vector<", de, ">{"),
          "}",
          xar_cpp_render_expr_list(args, env, stbl, nullptr),
          "  ",
          true,
          int64_t{88}
        );
      } else {
        return xar_fmt_delim(
          "al_list(",
          ")",
          xar_cpp_render_expr_list(args, env, stbl, nullptr),
          "  ",
          nullptr,
          int64_t{88}
        );
      }
    }()),
    (al_equal(hn, "vec") || al_equal(hn, "pvec"))([&]() -> AlVal {
      const auto de = xar_t18b_cpp_dyn_list_elem(args, env, stbl);
      return xar_fmt_delim(
        al_cat("std::vector<", al_if(al_is_null(de), [&]() { return "AlVal"; }, [&]() { return de; }), ">{"),
        "}",
        xar_cpp_render_expr_list(args, env, stbl, nullptr),
        "  ",
        true,
        int64_t{88}
      );
    }()),
    (al_equal(hn, "make-map") && (n == int64_t{0}))("AlMap{}"),
    (al_equal(hn, "map"))(xar_cpp_render_map_expr(args, env, stbl)),
    (al_equal(hn, "funcall") && (n >= int64_t{1}))([&]() -> AlVal {
      const auto f = xar_cpp_wrap_recv(xar_cpp_render_expr(al_head(args), env, stbl));
      const auto vals0 = xar_cpp_render_expr_list(al_tail(args), env, stbl, nullptr);
      const auto rest_vals = xar_cpp_pack_args(vals0, xar_lamvar_call_k(al_head(args), stbl));
      return al_cat(f, "(", al_string_join(rest_vals, ", "), ")");
    }()),
    (al_equal(hn, "apply") && (n == int64_t{2}))([&]() -> AlVal {
      if (al_is_sym(al_head(args)) &&
        al_equal(al_str(al_head(args)), "vec") &&
        al_is_null(al_get(xar_env_rmap(env), "vec"))) {
        return al_cat("al_vec_from_list(", xar_cpp_render_expr(al_head(al_tail(args)), env, stbl), ")");
      } else {
        return al_cat("al_apply(", xar_cpp_render_expr(al_head(args), env, stbl), ", ", xar_cpp_render_expr(al_head(al_tail(args)), env, stbl), ")");
      }
    }()),
    (al_equal(hn, "future") && (n >= int64_t{1}))([&]() -> AlVal {
      const auto cap = xar_cpp_cap_val(stbl);
      const auto stbl_in = al_put(xar_cpp_stbl_in_fn(stbl), "__cpp_cur_ret_ty", nullptr);
      const auto bstr = xar_cpp_render_stmts(args, "ret", int64_t{1}, env, stbl_in, nullptr, nullptr);
      return al_cat("al_future(", cap, "() -> AlVal {\n", bstr, "})");
    }()),
    "al_force"(int64_t{1}, "force"),
    (al_equal(hn, "values"))([&]() -> AlVal {
      const auto vals = xar_cpp_render_expr_list(args, env, stbl, nullptr);
      if (al_is_null(vals)) {
        return "nullptr";
      } else if (al_is_null(al_tail(vals))) {
        return al_head(vals);
      } else {
        return al_cat("al_values(", al_string_join(vals, ", "), ")");
      }
    }()),
    (al_equal(hn, "lambda"))(al_if(al_is_pair(args), [&]() { return xar_cpp_render_lambda_expr(al_head(args), al_tail(args), env, stbl); }, [&]() { return xar_cpp_render_lambda_expr(nullptr, nullptr, env, stbl); })),
    (al_equal(hn, "catch-return"))([&]() -> AlVal {
      const auto cap = xar_cpp_cap_ref(stbl);
      const auto stbl_in = al_put(xar_cpp_stbl_in_fn(stbl), "__cpp_cur_ret_ty", nullptr);
      const auto bstr = xar_cpp_render_stmts(
        al_if(al_is_null(args), [&]() { return al_list(nullptr); }, [&]() { return args; }),
        "ret",
        int64_t{1},
        env,
        stbl_in,
        nullptr,
        nullptr
      );
      return al_cat("al_catch_return(", cap, "() -> AlVal {\n", bstr, "})");
    }()),
    (al_equal(hn, "return-val"))(al_cat("al_return_val(", al_if(al_is_null(args), [&]() { return "nullptr"; }, [&]() { return xar_cpp_render_expr(al_head(args), env, stbl); }), ")")),
    (al_equal(hn, "error"))([&]() -> AlVal {
      const auto vals = xar_cpp_render_expr_list(args, env, stbl, nullptr);
      return al_cat("al_error(", al_list_head_or(vals, "\"error\""), ")");
    }()),
    (al_equal(hn, "let") ||
      al_equal(hn, "par-let") ||
      al_equal(hn, "let*") ||
      al_equal(hn, "mv-let") ||
      al_equal(hn, "bind") ||
      al_equal(hn, "progn") ||
      al_equal(hn, "with-arena") ||
      al_equal(hn, "cond") ||
      al_equal(hn, "case") ||
      al_equal(hn, "match") ||
      al_equal(hn, "recv-match") ||
      al_equal(hn, "setq") ||
      al_equal(hn, "while"))([&]() -> AlVal {
      if (al_equal(hn, "setq") &&
        (!((xar_proper_list_len(args) == int64_t{2}) && al_is_sym(al_head(args))))) {
        return "nullptr";
      } else if (al_truthy(xar_str_eq2(hn, "mv-let", "bind")) &&
        (!(al_is_pair(args) && al_is_pair(al_tail(args))))) {
        return "nullptr";
      } else if ((al_equal(hn, "let") ||
          al_equal(hn, "par-let") ||
          al_equal(hn, "let*") ||
          al_equal(hn, "case") ||
          al_equal(hn, "match") ||
          al_equal(hn, "recv-match") ||
          al_equal(hn, "while")) &&
        (!al_is_pair(args))) {
        return "nullptr";
      } else {
        return xar_cpp_render_iife(expr, env, stbl);
      }
    }()),
    (xar_t21a_call_p(hn, env, stbl))(xar_t21a_cpp_call(hn, args, env, stbl)),
    (xar_adt_ctor_head_p(hn, env, stbl))(xar_cpp_render_adt_lit(hn, args, env, stbl)),
    t(
      [&]() -> AlVal {
        const auto acc_hit = al_if((n == int64_t{1}), [&]() { return xar_cpp_try_struct_acc(hn, al_head(args), env, stbl); }, [&]() { return nullptr; });
        if (!al_is_null(acc_hit)) {
          return acc_hit;
        } else {
          const auto pred_hit = al_if((n == int64_t{1}), [&]() { return xar_cpp_try_type_pred(hn, al_head(args), env, stbl); }, [&]() { return nullptr; });
          if (!al_is_null(pred_hit)) {
            return pred_hit;
          } else {
            return xar_cpp_render_user_call(hn, args, env, stbl);
          }
        }
      }()
    )
  );
}

/// Resolve shadowed calls, quotation, and operators before dispatching other C++20 calls.
[[nodiscard]] AlVal xar_cpp_render_builtin_expr(auto expr, auto env, auto stbl) {
  const auto hd = al_head(expr);
  const auto args = al_tail(expr);
  const auto hn = al_str(hd);
  const auto n = xar_proper_list_len(args);
  return xar_cge_m_cond(
    hn,
    n,
    xar_cpp_m_call(args, env, stbl),
    (al_equal(hn, "__xar_t15_call"))(xar_t15_cpp_render_call(args, env, stbl)),
    (al_equal(hn, "__xar_t18b_dyn_pack"))(xar_t18b_cpp_dyn_pack(args, env, stbl)),
    (al_equal(hn, "__xar_t18b_dyn_call"))(xar_t18b_cpp_dyn_call(args, env, stbl)),
    (al_equal(hn, "__xar_t21_vecop"))(xar_t21_render_cpp(args, env, stbl)),
    ((!al_truthy(xar_cpp_special_head_p(hn))) && (!(al_is_null(al_get(xar_env_rmap(env), hn)))))(xar_cpp_render_user_call(hn, args, env, stbl)),
    xar_fpx_builtin_p(hn)(xar_cpp_m_call(al_cat(xar_fpx_helper(hn, n, "cpp"), "("), ")", args, env, stbl)),
    (al_equal(hn, "quote"))(al_if(al_is_pair(args), [&]() { return xar_cpp_render_quote(al_head(args)); }, [&]() { return "nullptr"; })),
    (al_equal(hn, "quasiquote"))(al_if(al_is_pair(args), [&]() { return al_cat("al_quasiquote(", xar_cpp_render_qq(al_head(args), env, stbl, int64_t{1}), ")"); }, [&]() { return "nullptr"; })),
    "al_unquote"(int64_t{1}, "unquote"),
    "al_unquote_splice"(int64_t{1}, "unquote-splicing"),
    (al_equal(hn, "->>"))(xar_cpp_render_expr(xar_desugar_thread(args, env), env, stbl)),
    (al_equal(hn, "__xa_vec_lit"))(xar_fmt_delim(
      "std::vector<AlVal>{",
      "}",
      xar_cpp_render_expr_list(args, env, stbl, nullptr),
      "  ",
      true,
      int64_t{88}
    )),
    (xar_str_eq2(hn, "and", "or"))(xar_cpp_render_andor(hn, args, env, stbl)),
    "al_eq"(int64_t{2}, "eq"),
    "al_equal"(int64_t{2}, "equal"),
    (al_and(xar_str_eq2(hn, "fxnot", "bit-not"), [&]() -> AlVal { return (n == int64_t{1}); }))(al_cat("(~", xar_cpp_wrap_recv(xar_cpp_render_expr(al_head(args), env, stbl)), ")")),
    xar_cpp_infix_op(hn)(xar_cpp_render_infix(hn, args, env, stbl)),
    (al_equal(hn, "not") && (n == int64_t{1}))(xar_cpp_render_cond(expr, env, stbl)),
    (al_equal(hn, "null") && (n == int64_t{1}))([&]() -> AlVal {
      const auto arg = al_head(args);
      return al_cat((al_truthy(xar_cpp_expr_is_list_p(arg, env, stbl)) ? "al_list_empty(" : "al_is_null("), xar_cpp_render_expr(arg, env, stbl), ")");
    }()),
    (al_equal(hn, "if") && (n >= int64_t{2}))([&]() -> AlVal {
      const auto a_th = al_head(al_tail(args));
      const auto a_el = al_if((n >= int64_t{3}), [&]() { return al_head(al_tail(al_tail(args))); }, [&]() { return nullptr; });
      const auto c = xar_cpp_render_cond(al_head(args), env, stbl);
      const auto th = xar_cpp_render_expr(a_th, env, stbl);
      const auto el = al_if((n >= int64_t{3}), [&]() { return xar_cpp_render_expr(a_el, env, stbl); }, [&]() { return "nullptr"; });
      if (al_truthy(xar_str_contains_p(c, "\n")) ||
        al_truthy(xar_str_contains_p(th, "\n")) ||
        al_truthy(xar_str_contains_p(el, "\n")) ||
        al_truthy(xar_cpp_compound_form_p(a_th)) ||
        al_truthy(xar_cpp_compound_form_p(a_el))) {
        return xar_cpp_render_iife(expr, env, stbl);
      } else if ((n >= int64_t{3}) && al_truthy(xar_cpp_ternary_same_kind_p(a_th, a_el, env, stbl))) {
        return al_cat("(", c, " ? ", th, " : ", el, ")");
      } else {
        const auto cap = xar_cpp_cap_ref(stbl);
        return al_cat("al_if(", c, ", ", cap, "() { return ", th, "; }, ", cap, "() { return ", el, "; })");
      }
    }()),
    t(xar_cpp_render_primitive_call(expr, hn, args, n, env, stbl))
  );
}

/// Render any Alien expression in value position to a C++20 expression string.
[[nodiscard]] AlVal xar_cpp_render_expr(auto expr, auto env, auto stbl) {
  if (al_truthy(xar_t18_marker_p(expr))) {
    return xar_t18_expr(expr, env, stbl, "cpp");
  } else if (al_is_null(expr)) {
    return "nullptr";
  } else if (al_eq(expr, true) && al_is_null(al_get(xar_env_rmap(env), "t"))) {
    return "true";
  } else if (al_is_int(expr)) {
    return xar_cpp_int_lit(expr);
  } else if (al_is_f64(expr)) {
    return xar_cpp_f64_lit(expr);
  } else if (al_is_str(expr)) {
    return xar_cpp_escape_str(expr);
  } else if (al_is_sym(expr)) {
    const auto raw = al_str(expr);
    if (al_truthy(xar_cpp_keyword_sym_p(raw)) && al_is_null(al_get(xar_env_rmap(env), raw))) {
      return al_cat("al_sym(", xar_cpp_escape_str(raw), ")");
    } else if (al_is_null(al_get(xar_env_rmap(env), raw)) &&
      al_truthy(xar_adt_zero_field_in_p(expr, env, stbl))) {
      return xar_cpp_render_adt_lit(raw, nullptr, env, stbl);
    } else {
      return xar_cpp_env_lookup(raw, env, stbl);
    }
  } else if (al_is_vec(expr)) {
    return xar_fmt_delim(
      "std::vector<AlVal>{",
      "}",
      xar_cpp_render_expr_list(xar_vec_to_list(expr), env, stbl, nullptr),
      "  ",
      true,
      int64_t{88}
    );
  } else if (al_is_pair(expr)) {
    const auto hd = al_head(expr);
    if (al_is_sym(hd)) {
      return xar_cpp_render_builtin_expr(expr, env, stbl);
    } else {
      const auto f = xar_cpp_wrap_recv(xar_cpp_render_expr(hd, env, stbl));
      const auto vals = xar_cpp_render_expr_list(al_tail(expr), env, stbl, nullptr);
      return al_cat(f, "(", al_string_join(vals, ", "), ")");
    }
  } else {
    return xar_cpp_escape_str(al_format_sexp(expr));
  }
}

/// Compile a fixed-length `(list ...)` match pattern into nested C++20 `al_is_pair`/`al_head`/`al_tail` checks.
[[nodiscard]] AlVal xar_cpp_pat_list(auto pats, auto scrut, auto env, auto stbl) {
  if (!al_is_pair(pats)) {
    return al_cat("al_is_null(", scrut, ")");
  } else {
    const auto c0 = xar_cpp_pat_cond(al_head(pats), al_cat("al_head(", scrut, ")"), env, stbl);
    const auto c1 = xar_cpp_pat_list(al_tail(pats), al_cat("al_tail(", scrut, ")"), env, stbl);
    const auto parts = al_if(al_equal(c0, "true"), [&]() { return al_list(al_cat("al_is_pair(", scrut, ")"), c1); }, [&]() { return al_list(al_cat("al_is_pair(", scrut, ")"), c0, c1); });
    return xar_fmt_bin_chain(parts, "&&", "  ", int64_t{92});
  }
}

