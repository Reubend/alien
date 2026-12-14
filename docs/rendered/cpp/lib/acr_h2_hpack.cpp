// [Alien pure view (cpp) | 75 fns, 8 structs | 0 effectful]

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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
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
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
}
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
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline int64_t al_bytes_u32_at(const std::string& s, int64_t i) {
  if (i < 0 || static_cast<std::size_t>(i) + 4 > s.size()) return 0;
  const auto k = static_cast<std::size_t>(i);
  return static_cast<int64_t>(static_cast<uint32_t>(static_cast<unsigned char>(s[k])) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 1])) << 8) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 2])) << 16) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 3])) << 24));
}
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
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

namespace acr_h2_hpack {

struct H2HuffTable;

// export: h2frame, make-h2frame, h2frame-ftype, h2frame-flags, h2frame-stream-id, h2frame-payload, hpintok, hpinterr, hpackctx, hpdecok, hpdecerr, h2settingsvals, make-h2settingsvals, h2settingsvals-ok, h2settingsvals-err-code, h2settingsvals-hdr-tbl, h2settingsvals-init-win, h2settingsvals-max-frame, h2settingsvals-max-streams, h2settingsvals-min-hdr-tbl, h2settingsvals-peak-init-win, acr-h2-preface, read-u24-be, read-u32-be, read-u31-be, parse-dec, fx-min, fx-max, acr-h2-encode-frame, validate-h2-frame, acr-h2-frame-settings, acr-h2-frame-settings-ack, acr-h2-frame-ping, acr-h2-frame-goaway, acr-h2-frame-rst-stream, acr-h2-frame-window-update, strip-data-padding, strip-headers-envelope, parse-settings-loop, parse-settings-for-role, acr-h2-hpack-int-encode, hpack-int-decode, acr-h2-huffman-encode, acr-h2-huffman-decode, acr-h2-hpack-new, acr-h2-hpack-set-max-size, acr-h2-hpack-set-proto-max, acr-h2-hpack-encode, acr-h2-max-header-list, hpack-decode-block, acr-h2-default-max-body, acr-h2-max-conn-buffer, acr-h2-max-pending-ctl, acr-h2-max-ctl-frames, acr-h2-reader-window, hpackctx-entries, hpackctx-size, hpackctx-max-size, hpintres, hpackstrres, hpdecres, h2hufftable, hufftrieacc

/// Decoded RFC 9113 HTTP/2 frame header and payload bytes.
struct H2Frame {
  int64_t ftype;
  int64_t flags;
  int64_t stream_id;
  std::string payload;
};

[[nodiscard]] inline H2Frame make_h2frame(int64_t ftype, int64_t flags, int64_t stream_id, std::string payload) {
  return H2Frame{std::move(ftype), std::move(flags), std::move(stream_id), std::move(payload)};
}

/// Internal result of decoding an HPACK prefix-coded integer (mirrors HpackIntRes).
struct HpIntOk {
  int64_t val;
  int64_t next_pos;
};

struct HpIntErr {
  std::string detail;
};

using HpIntRes = std::variant<HpIntOk, HpIntErr>;

/// Result of decoding an HPACK string literal (value and next byte offset).
struct HpackStrOk {
  std::string val;
  int64_t next_pos;
};

struct HpackStrErr {
  std::string detail;
};

using HpackStrRes = std::variant<HpackStrOk, HpackStrErr>;

/// RFC 7541 HPACK dynamic table state stored as an O(1)-indexed sequence map [tail..head) (head - 1 is newest).
struct HpackCtx {
  std::unordered_map<int64_t, std::pair<std::string, std::string>> table;
  int64_t tail;
  int64_t head;
  int64_t size;
  int64_t max_size;
  int64_t proto_max_size;
  AlBox<H2HuffTable> huff;
  int64_t pending_upd;
  std::unordered_map<std::string, int64_t> static_names;
};

[[nodiscard]] inline HpackCtx make_hpackctx(std::unordered_map<int64_t, std::pair<std::string, std::string>> table, int64_t tail, int64_t head, int64_t size, int64_t max_size, int64_t proto_max_size, AlBox<H2HuffTable> huff, int64_t pending_upd, std::unordered_map<std::string, int64_t> static_names) {
  return HpackCtx{std::move(table), std::move(tail), std::move(head), std::move(size), std::move(max_size), std::move(proto_max_size), std::move(huff), std::move(pending_upd), std::move(static_names)};
}

/// Internal result of decoding an HPACK header block (mirrors HpackDecodeRes).
struct HpDecOk {
  std::vector<std::pair<std::string, std::string>> headers;
  HpackCtx ctx;
};

struct HpDecErr {
  std::string detail;
};

using HpDecRes = std::variant<HpDecOk, HpDecErr>;

/// Parsed SETTINGS frame values threaded across updates, tracking minimum HEADER_TABLE_SIZE and
/// peak INITIAL_WINDOW_SIZE across duplicate entries in one frame (RFC 9113 Section 6.5.3).
struct H2SettingsVals {
  bool ok;
  int64_t err_code;
  int64_t hdr_tbl;
  int64_t init_win;
  int64_t max_frame;
  int64_t max_streams;
  int64_t min_hdr_tbl;
  int64_t peak_init_win;
};

[[nodiscard]] inline H2SettingsVals make_h2settingsvals(bool ok, int64_t err_code, int64_t hdr_tbl, int64_t init_win, int64_t max_frame, int64_t max_streams, int64_t min_hdr_tbl, int64_t peak_init_win) {
  return H2SettingsVals{std::move(ok), std::move(err_code), std::move(hdr_tbl), std::move(init_win), std::move(max_frame), std::move(max_streams), std::move(min_hdr_tbl), std::move(peak_init_win)};
}

/// Precomputed RFC 7541 Appendix B Huffman encode/decode tables.
struct H2HuffTable {
  std::vector<int64_t> codes;
  std::vector<int64_t> lens;
  std::vector<int64_t> trie_left;
  std::vector<int64_t> trie_right;
  std::vector<int64_t> trie_sym;
};

[[nodiscard]] inline H2HuffTable make_h2hufftable(std::vector<int64_t> codes, std::vector<int64_t> lens, std::vector<int64_t> trie_left, std::vector<int64_t> trie_right, std::vector<int64_t> trie_sym) {
  return H2HuffTable{std::move(codes), std::move(lens), std::move(trie_left), std::move(trie_right), std::move(trie_sym)};
}

/// State threaded while inserting symbols into the Huffman binary decode trie.
struct HuffTrieAcc {
  std::vector<int64_t> left;
  std::vector<int64_t> right;
  std::vector<int64_t> syms;
  int64_t alloc;
};

[[nodiscard]] inline HuffTrieAcc make_hufftrieacc(std::vector<int64_t> left, std::vector<int64_t> right, std::vector<int64_t> syms, int64_t alloc) {
  return HuffTrieAcc{std::move(left), std::move(right), std::move(syms), std::move(alloc)};
}

struct H2Frame;
struct HpackCtx;
struct H2SettingsVals;
struct H2HuffTable;
struct HuffTrieAcc;
[[nodiscard]] std::string hpack_list_err();
[[nodiscard]] int64_t acr_h2_max_header_list();

/// Return the 24-byte RFC 9113 client connection preface.
[[nodiscard]] std::string acr_h2_preface() {
  return "PRI * HTTP/2.0\r\n\r\nSM\r\n\r\n";
}

/// Encode an unsigned 16-bit integer as 2 big-endian bytes.
// local
[[nodiscard]] std::string u16_be(int64_t v) {
  return al_bytes_concat(al_list(
    al_bytes_byte((al_shr(v, int64_t{8}) & int64_t{255})),
    al_bytes_byte((v & int64_t{255}))
  ));
}

/// Reverse an unsigned 32-bit word for network-order reads and writes.
// local
[[nodiscard]] int64_t swap_u32(int64_t v) {
  return (al_shl((v & int64_t{255}), int64_t{24}) | (al_shl((v & int64_t{65280}), int64_t{8}) | ((al_shr(v, int64_t{8}) & int64_t{65280}) | (al_shr(v, int64_t{24}) & int64_t{255}))));
}

/// Encode an unsigned 32-bit integer as 4 big-endian bytes.
// local
[[nodiscard]] std::string u32_be(int64_t v) {
  return al_bytes_u32(swap_u32(v));
}

/// Read an unsigned 16-bit big-endian integer from s at offset off.
// local
[[nodiscard]] int64_t read_u16_be(std::string s, int64_t off) {
  return (al_shl(al_at(s, off), int64_t{8}) | al_at(s, al_fx_add(off, int64_t{1})));
}

/// Read an unsigned 24-bit big-endian integer from s at offset off.
[[nodiscard]] int64_t read_u24_be(std::string s, int64_t off) {
  return (al_shl(al_at(s, off), int64_t{16}) | (al_shl(al_at(s, al_fx_add(off, int64_t{1})), int64_t{8}) | al_at(s, al_fx_add(off, int64_t{2}))));
}

/// Read an unsigned 32-bit big-endian integer from s at offset off.
[[nodiscard]] int64_t read_u32_be(std::string s, int64_t off) {
  return swap_u32(al_bytes_u32_at(s, off));
}

/// Read a 31-bit big-endian integer (masking the reserved MSB) from s at offset off.
[[nodiscard]] int64_t read_u31_be(std::string s, int64_t off) {
  return (read_u32_be(s, off) & int64_t{2147483647});
}

/// Parse a non-negative ASCII decimal integer string, returning -1 on invalid input.
// local
[[nodiscard]] int64_t parse_dec_loop(std::string s, int64_t i, int64_t n, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(s, i);
    if ((c < int64_t{48}) || (c > int64_t{57})) {
      return int64_t{-1};
    } else {
      return parse_dec_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(al_fx_mul(acc, int64_t{10}), al_fx_sub(c, int64_t{48}))
      );
    }
  }
}

/// Parse a non-empty ASCII decimal string into an integer, or -1 if malformed.
[[nodiscard]] int64_t parse_dec(std::string s) {
  const auto n = al_len(s);
  if ((n <= int64_t{0}) || (n > int64_t{12})) {
    return int64_t{-1};
  } else {
    return parse_dec_loop(s, int64_t{0}, n, int64_t{0});
  }
}

/// Return the smaller of two fixnums.
[[nodiscard]] int64_t fx_min(int64_t a, int64_t b) {
  if (a < b) {
    return a;
  } else {
    return b;
  }
}

/// Return the larger of two fixnums.
[[nodiscard]] int64_t fx_max(int64_t a, int64_t b) {
  if (a > b) {
    return a;
  } else {
    return b;
  }
}

/// Encode one RFC 9113 frame with 9-byte header (24-bit len, 8-bit type, 8-bit flags, 31-bit stream ID).
[[nodiscard]] std::string acr_h2_encode_frame(int64_t ftype, int64_t flags, int64_t stream_id, std::string payload) {
  const auto plen = al_len(payload);
  const auto sid = (stream_id & int64_t{2147483647});
  return al_cat(u32_be((al_shl((plen & int64_t{16777215}), int64_t{8}) | (ftype & int64_t{255}))), al_bytes_byte((flags & int64_t{255})), u32_be(sid), payload);
}

/// Validate padding length inside a PADDED DATA or HEADERS payload, returning t if valid.
// local
[[nodiscard]] bool validate_padded_payload(int64_t ftype, int64_t flags, std::string payload) {
  const auto plen = al_len(payload);
  const auto is_padded = (!((flags & int64_t{8}) == int64_t{0}));
  const auto is_prio = ((ftype == int64_t{1}) && (!((flags & int64_t{32}) == int64_t{0})));
  const auto prio_bytes = (al_truthy(is_prio) ? int64_t{5} : int64_t{0});
  if (!al_truthy(is_padded)) {
    return (plen >= prio_bytes);
  } else if (plen < al_fx_add(int64_t{1}, prio_bytes)) {
    return false;
  } else {
    const auto pad_len = al_at_c<0>(payload);
    return (al_fx_add(int64_t{1}, al_fx_add(prio_bytes, pad_len)) <= plen);
  }
}

/// Validate RFC 9113 stream ID, length, and flag constraints for one decoded frame.
[[nodiscard]] std::optional<std::pair<int64_t, std::string>> validate_h2_frame(H2Frame frame) {
  const auto ftype = frame.ftype;
  const auto flags = frame.flags;
  const auto sid = frame.stream_id;
  const auto payload = frame.payload;
  const auto plen = al_len(frame.payload);
  if (ftype == int64_t{0}) {
    if (sid == int64_t{0}) {
      return al_cons(int64_t{1}, "DATA frame on stream 0");
    } else if (!(validate_padded_payload(int64_t{0}, flags, payload))) {
      return al_cons(int64_t{1}, "DATA pad length exceeds payload");
    } else {
      return std::nullopt;
    }
  } else if (ftype == int64_t{1}) {
    if (sid == int64_t{0}) {
      return al_cons(int64_t{1}, "HEADERS frame on stream 0");
    } else if (!(validate_padded_payload(int64_t{1}, flags, payload))) {
      return al_cons(int64_t{1}, "HEADERS pad/priority exceeds payload");
    } else if ((!((flags & int64_t{32}) == int64_t{0})) &&
      (read_u31_be(
        payload,
        ((!((flags & int64_t{8}) == int64_t{0})) ? int64_t{1} : int64_t{0})
      ) == sid)) {
      return al_cons(int64_t{1}, "HEADERS stream cannot depend on itself");
    } else {
      return std::nullopt;
    }
  } else if (ftype == int64_t{2}) {
    if (sid == int64_t{0}) {
      return al_cons(int64_t{1}, "PRIORITY frame on stream 0");
    } else if (!(plen == int64_t{5})) {
      return al_cons(int64_t{6}, "PRIORITY frame length must be 5");
    } else if (read_u31_be(payload, int64_t{0}) == sid) {
      return al_cons(int64_t{1}, "PRIORITY stream cannot depend on itself");
    } else {
      return std::nullopt;
    }
  } else if (ftype == int64_t{3}) {
    if (sid == int64_t{0}) {
      return al_cons(int64_t{1}, "RST_STREAM frame on stream 0");
    } else if (!(plen == int64_t{4})) {
      return al_cons(int64_t{6}, "RST_STREAM frame length must be 4");
    } else {
      return std::nullopt;
    }
  } else if (ftype == int64_t{4}) {
    const auto ack = (!((flags & int64_t{1}) == int64_t{0}));
    if (!(sid == int64_t{0})) {
      return al_cons(int64_t{1}, "SETTINGS frame on non-zero stream");
    } else if (al_truthy(ack) && (!(plen == int64_t{0}))) {
      return al_cons(int64_t{6}, "SETTINGS ACK must have zero length");
    } else if (!(al_mod(plen, int64_t{6}) == int64_t{0})) {
      return al_cons(int64_t{6}, "SETTINGS length must be a multiple of 6");
    } else {
      return std::nullopt;
    }
  } else if (ftype == int64_t{5}) {
    const auto padded = (!((flags & int64_t{8}) == int64_t{0}));
    const auto hdr = (al_truthy(padded) ? int64_t{5} : int64_t{4});
    if (sid == int64_t{0}) {
      return al_cons(int64_t{1}, "PUSH_PROMISE frame on stream 0");
    } else if (plen < hdr) {
      return al_cons(int64_t{6}, "PUSH_PROMISE frame too short");
    } else if (al_truthy(padded) && (al_fx_add(hdr, al_at_c<0>(payload)) > plen)) {
      return al_cons(int64_t{1}, "PUSH_PROMISE padding exceeds payload");
    } else if (read_u31_be(payload, (al_truthy(padded) ? int64_t{1} : int64_t{0})) == int64_t{0}) {
      return al_cons(int64_t{1}, "PUSH_PROMISE promised stream ID is 0");
    } else {
      return std::nullopt;
    }
  } else if (ftype == int64_t{6}) {
    if (!(sid == int64_t{0})) {
      return al_cons(int64_t{1}, "PING frame on non-zero stream");
    } else if (!(plen == int64_t{8})) {
      return al_cons(int64_t{6}, "PING frame length must be 8");
    } else {
      return std::nullopt;
    }
  } else if (ftype == int64_t{7}) {
    if (!(sid == int64_t{0})) {
      return al_cons(int64_t{1}, "GOAWAY frame on non-zero stream");
    } else if (plen < int64_t{8}) {
      return al_cons(int64_t{6}, "GOAWAY frame length must be >= 8");
    } else {
      return std::nullopt;
    }
  } else if (ftype == int64_t{8}) {
    if (!(plen == int64_t{4})) {
      return al_cons(int64_t{6}, "WINDOW_UPDATE frame length must be 4");
    } else if (read_u31_be(payload, int64_t{0}) == int64_t{0}) {
      return al_cons(int64_t{1}, "WINDOW_UPDATE increment must be > 0");
    } else {
      return std::nullopt;
    }
  } else if (ftype == int64_t{9}) {
    if (sid == int64_t{0}) {
      return al_cons(int64_t{1}, "CONTINUATION frame on stream 0");
    } else {
      return std::nullopt;
    }
  } else {
    return std::nullopt;
  }
}

/// Encode a list of (id . value) settings pairs into a SETTINGS frame payload.
// local
[[nodiscard]] std::string encode_settings_loop(std::vector<std::pair<int64_t, int64_t>> pairs, std::vector<std::string> acc) {
  if (al_list_empty(pairs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto p = al_head(pairs);
    const auto chunk = al_cat(u16_be(al_head(p)), u32_be(al_tail(p)));
    return encode_settings_loop(al_tail(pairs), al_cons(chunk, acc));
  }
}

/// Build a SETTINGS frame from a list of (setting-id . value) pairs.
[[nodiscard]] std::string acr_h2_frame_settings(std::vector<std::pair<int64_t, int64_t>> pairs) {
  return acr_h2_encode_frame(int64_t{4}, int64_t{0}, int64_t{0}, encode_settings_loop(pairs, {}));
}

/// Build an empty SETTINGS ACK frame.
[[nodiscard]] std::string acr_h2_frame_settings_ack() {
  return acr_h2_encode_frame(int64_t{4}, int64_t{1}, int64_t{0}, "");
}

/// Build a PING (ack=nil) or PING ACK (ack=t) frame with an 8-byte opaque payload.
[[nodiscard]] std::string acr_h2_frame_ping(std::string opaque8, bool ack) {
  const auto n = al_len(opaque8);
  const auto p8 = [&]() -> AlVal {
    if (n == int64_t{8}) {
      return opaque8;
    } else if (n > int64_t{8}) {
      return al_sub(opaque8, int64_t{0}, int64_t{8});
    } else {
      return al_cat(opaque8, al_sub(al_cat(al_bytes_u32(int64_t{0}), al_bytes_u32(int64_t{0})), int64_t{0}, al_fx_sub(int64_t{8}, n)));
    }
  }();
  return acr_h2_encode_frame(int64_t{6}, (ack ? int64_t{1} : int64_t{0}), int64_t{0}, p8);
}

/// Build a GOAWAY frame carrying last-stream-id, error-code, and optional debug bytes.
[[nodiscard]] std::string acr_h2_frame_goaway(int64_t last_sid, int64_t err_code, std::string debug) {
  const auto payload = al_cat(u32_be((last_sid & int64_t{2147483647})), u32_be(err_code), debug);
  return acr_h2_encode_frame(int64_t{7}, int64_t{0}, int64_t{0}, payload);
}

/// Build a RST_STREAM frame for stream-id with a 32-bit error code.
[[nodiscard]] std::string acr_h2_frame_rst_stream(int64_t sid, int64_t err_code) {
  return acr_h2_encode_frame(int64_t{3}, int64_t{0}, sid, u32_be(err_code));
}

/// Build a WINDOW_UPDATE frame for stream-id (0 for connection) with a 31-bit increment.
[[nodiscard]] std::string acr_h2_frame_window_update(int64_t sid, int64_t inc) {
  return acr_h2_encode_frame(int64_t{8}, int64_t{0}, sid, u32_be((inc & int64_t{2147483647})));
}

/// Strip optional PADDED bytes from a DATA frame payload, failing closed to "" on malformed bounds.
[[nodiscard]] std::string strip_data_padding(int64_t flags, std::string payload) {
  if ((flags & int64_t{8}) == int64_t{0}) {
    return payload;
  } else {
    const auto plen = al_len(payload);
    if (plen < int64_t{1}) {
      return "";
    } else {
      const auto end = al_fx_sub(plen, al_at_c<0>(payload));
      if (end <= int64_t{1}) {
        return "";
      } else {
        return al_sub(payload, int64_t{1}, end);
      }
    }
  }
}

/// Strip optional PADDED and PRIORITY fields from a HEADERS frame payload, failing closed to "" on bad bounds.
[[nodiscard]] std::string strip_headers_envelope(int64_t flags, std::string payload) {
  const auto plen = al_len(payload);
  const auto is_padded = (!((flags & int64_t{8}) == int64_t{0}));
  const auto is_prio = (!((flags & int64_t{32}) == int64_t{0}));
  const auto start = al_fx_add((al_truthy(is_padded) ? int64_t{1} : int64_t{0}), (al_truthy(is_prio) ? int64_t{5} : int64_t{0}));
  if (plen < start) {
    return "";
  } else {
    const auto end = al_fx_sub(plen, al_if(al_truthy(is_padded), [&]() { return al_at_c<0>(payload); }, [&]() { return int64_t{0}; }));
    if (end <= start) {
      return "";
    } else {
      return al_sub(payload, start, end);
    }
  }
}

/// Inner loop parsing validated 6-byte SETTINGS entries from payload[off..plen).
// local
[[nodiscard]] H2SettingsVals parse_settings_for_role_loop(std::string payload, int64_t off, int64_t plen, H2SettingsVals st, bool from_server) {
  if (off >= plen) {
    return st;
  } else {
    const auto id = read_u16_be(payload, off);
    const auto val = read_u32_be(payload, al_fx_add(off, int64_t{2}));
    const auto next = al_fx_add(off, int64_t{6});
    if (id == int64_t{1}) {
      return parse_settings_for_role_loop(
        payload,
        next,
        plen,
        h2settingsvals_with_min_hdr_tbl(
          h2settingsvals_with_hdr_tbl(st, val),
          fx_min(st.min_hdr_tbl, val)
        ),
        from_server
      );
    } else if (id == int64_t{2}) {
      if ((val == int64_t{0}) || ((!from_server) && (val == int64_t{1}))) {
        return parse_settings_for_role_loop(payload, next, plen, st, from_server);
      } else {
        return make_h2settingsvals(
          nullptr,
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        );
      }
    } else if (id == int64_t{3}) {
      return parse_settings_for_role_loop(
        payload,
        next,
        plen,
        h2settingsvals_with_max_streams(st, val),
        from_server
      );
    } else if (id == int64_t{4}) {
      if (val > int64_t{2147483647}) {
        return make_h2settingsvals(
          nullptr,
          int64_t{3},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        );
      } else {
        return parse_settings_for_role_loop(
          payload,
          next,
          plen,
          h2settingsvals_with_peak_init_win(
            h2settingsvals_with_init_win(st, val),
            fx_max(st.peak_init_win, val)
          ),
          from_server
        );
      }
    } else if (id == int64_t{5}) {
      if ((val < int64_t{16384}) || (val > int64_t{16777215})) {
        return make_h2settingsvals(
          nullptr,
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        );
      } else {
        return parse_settings_for_role_loop(
          payload,
          next,
          plen,
          h2settingsvals_with_max_frame(st, val),
          from_server
        );
      }
    } else {
      return parse_settings_for_role_loop(payload, next, plen, st, from_server);
    }
  }
}

/// Parse and validate a SETTINGS payload into H2SettingsVals (RFC 9113 Section 6.5.2 and 6.5.3).
/// When from-server is t, SETTINGS_ENABLE_PUSH must be 0 per Section 6.5.2.
[[nodiscard]] H2SettingsVals parse_settings_for_role(std::string payload, int64_t off, int64_t plen, H2SettingsVals st, bool from_server) {
  if ((off < int64_t{0}) ||
    (plen < off) ||
    (plen > al_len(payload)) ||
    (!(al_mod(al_fx_sub(plen, off), int64_t{6}) == int64_t{0}))) {
    return make_h2settingsvals(
      nullptr,
      int64_t{6},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0}
    );
  } else {
    return parse_settings_for_role_loop(payload, off, plen, st, from_server);
  }
}

/// Parse and validate a client SETTINGS payload into H2SettingsVals (RFC 9113 Section 6.5.2).
[[nodiscard]] H2SettingsVals parse_settings_loop(std::string payload, int64_t off, int64_t plen, H2SettingsVals st) {
  return parse_settings_for_role(payload, off, plen, st, false);
}

/// Encode continuation octets of a multi-byte HPACK integer after the prefix byte.
// local
[[nodiscard]] std::string hpack_int_cont_loop(int64_t rem, std::vector<std::string> acc) {
  if (rem < int64_t{128}) {
    return al_bytes_concat(al_reverse(al_cons(al_bytes_byte(rem), acc)));
  } else {
    return hpack_int_cont_loop(
      al_shr(rem, int64_t{7}),
      al_cons(al_bytes_byte(((rem & int64_t{127}) | int64_t{128})), acc)
    );
  }
}

/// Encode non-negative integer val using RFC 7541 N-bit prefix coding ORed with prefix-bits.
[[nodiscard]] std::string acr_h2_hpack_int_encode(int64_t val, int64_t prefix_bits, int64_t n) {
  const auto v = ((val < int64_t{0}) ? int64_t{0} : val);
  const auto nb = [&]() -> AlVal {
    if (n < int64_t{1}) {
      return int64_t{1};
    } else if (n > int64_t{8}) {
      return int64_t{8};
    } else {
      return n;
    }
  }();
  const auto max_p = al_fx_sub(al_shl(int64_t{1}, nb), int64_t{1});
  if (v < max_p) {
    return al_bytes_byte((prefix_bits | v));
  } else {
    return hpack_int_cont_loop(
      al_fx_sub(v, max_p),
      std::vector<std::string>{al_bytes_byte((prefix_bits | max_p))}
    );
  }
}

/// Decode continuation octets of a multi-byte HPACK integer with 31-bit overflow protection.
// local
[[nodiscard]] HpIntRes hpack_int_dec_loop(std::string s, int64_t pos, int64_t end, int64_t acc, int64_t shift) {
  if (pos >= end) {
    return HpIntErr{"truncated HPACK integer"};
  } else {
    const auto b = al_at(s, pos);
    const auto low7 = (b & int64_t{127});
    if ((shift > int64_t{28}) || ((shift == int64_t{28}) && (low7 > int64_t{7}))) {
      return HpIntErr{"HPACK integer overflow"};
    } else {
      const auto nacc = al_fx_add(acc, al_shl(low7, shift));
      if (nacc > int64_t{2147483647}) {
        return HpIntErr{"HPACK integer exceeds 31-bit limit"};
      } else if ((b & int64_t{128}) == int64_t{0}) {
        return HpIntOk{nacc, al_fx_add(pos, int64_t{1})};
      } else {
        return hpack_int_dec_loop(
          s,
          al_fx_add(pos, int64_t{1}),
          end,
          nacc,
          al_fx_add(shift, int64_t{7})
        );
      }
    }
  }
}

/// Decode an RFC 7541 N-bit prefix-coded integer from s starting at pos (1 <= n <= 8, 0 <= pos < len s).
[[nodiscard]] HpIntRes hpack_int_decode(std::string s, int64_t pos, int64_t n) {
  const auto end = al_len(s);
  if ((pos < int64_t{0}) || (pos >= end)) {
    return HpIntErr{"empty input for HPACK integer"};
  } else if ((n < int64_t{1}) || (n > int64_t{8})) {
    return HpIntErr{"invalid HPACK integer prefix bits"};
  } else {
    const auto max_p = al_fx_sub(al_shl(int64_t{1}, n), int64_t{1});
    const auto val = (al_at(s, pos) & max_p);
    if (val < max_p) {
      return HpIntOk{val, al_fx_add(pos, int64_t{1})};
    } else {
      return hpack_int_dec_loop(s, al_fx_add(pos, int64_t{1}), end, val, int64_t{0});
    }
  }
}

/// Return the 257-element RFC 7541 Appendix B Huffman code bit-length vector (0..255 + EOS=256).
// local
[[nodiscard]] std::vector<int64_t> huff_bitlens_vec() {
  return std::vector<int64_t>{
    int64_t{13},
    int64_t{23},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{24},
    int64_t{30},
    int64_t{28},
    int64_t{28},
    int64_t{30},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{30},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{6},
    int64_t{10},
    int64_t{10},
    int64_t{12},
    int64_t{13},
    int64_t{6},
    int64_t{8},
    int64_t{11},
    int64_t{10},
    int64_t{10},
    int64_t{8},
    int64_t{11},
    int64_t{8},
    int64_t{6},
    int64_t{6},
    int64_t{6},
    int64_t{5},
    int64_t{5},
    int64_t{5},
    int64_t{6},
    int64_t{6},
    int64_t{6},
    int64_t{6},
    int64_t{6},
    int64_t{6},
    int64_t{6},
    int64_t{7},
    int64_t{8},
    int64_t{15},
    int64_t{6},
    int64_t{12},
    int64_t{10},
    int64_t{13},
    int64_t{6},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{8},
    int64_t{7},
    int64_t{8},
    int64_t{13},
    int64_t{19},
    int64_t{13},
    int64_t{14},
    int64_t{6},
    int64_t{15},
    int64_t{5},
    int64_t{6},
    int64_t{5},
    int64_t{6},
    int64_t{5},
    int64_t{6},
    int64_t{6},
    int64_t{6},
    int64_t{5},
    int64_t{7},
    int64_t{7},
    int64_t{6},
    int64_t{6},
    int64_t{6},
    int64_t{5},
    int64_t{6},
    int64_t{7},
    int64_t{6},
    int64_t{5},
    int64_t{5},
    int64_t{6},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{15},
    int64_t{11},
    int64_t{14},
    int64_t{13},
    int64_t{28},
    int64_t{20},
    int64_t{22},
    int64_t{20},
    int64_t{20},
    int64_t{22},
    int64_t{22},
    int64_t{22},
    int64_t{23},
    int64_t{22},
    int64_t{23},
    int64_t{23},
    int64_t{23},
    int64_t{23},
    int64_t{23},
    int64_t{24},
    int64_t{23},
    int64_t{24},
    int64_t{24},
    int64_t{22},
    int64_t{23},
    int64_t{24},
    int64_t{23},
    int64_t{23},
    int64_t{23},
    int64_t{23},
    int64_t{21},
    int64_t{22},
    int64_t{23},
    int64_t{22},
    int64_t{23},
    int64_t{23},
    int64_t{24},
    int64_t{22},
    int64_t{21},
    int64_t{20},
    int64_t{22},
    int64_t{22},
    int64_t{23},
    int64_t{23},
    int64_t{21},
    int64_t{23},
    int64_t{22},
    int64_t{22},
    int64_t{24},
    int64_t{21},
    int64_t{22},
    int64_t{23},
    int64_t{23},
    int64_t{21},
    int64_t{21},
    int64_t{22},
    int64_t{21},
    int64_t{23},
    int64_t{22},
    int64_t{23},
    int64_t{23},
    int64_t{20},
    int64_t{22},
    int64_t{22},
    int64_t{22},
    int64_t{23},
    int64_t{22},
    int64_t{22},
    int64_t{23},
    int64_t{26},
    int64_t{26},
    int64_t{20},
    int64_t{19},
    int64_t{22},
    int64_t{23},
    int64_t{22},
    int64_t{25},
    int64_t{26},
    int64_t{26},
    int64_t{26},
    int64_t{27},
    int64_t{27},
    int64_t{26},
    int64_t{24},
    int64_t{25},
    int64_t{19},
    int64_t{21},
    int64_t{26},
    int64_t{27},
    int64_t{27},
    int64_t{26},
    int64_t{27},
    int64_t{24},
    int64_t{21},
    int64_t{21},
    int64_t{26},
    int64_t{26},
    int64_t{28},
    int64_t{27},
    int64_t{27},
    int64_t{27},
    int64_t{20},
    int64_t{24},
    int64_t{20},
    int64_t{21},
    int64_t{22},
    int64_t{21},
    int64_t{21},
    int64_t{23},
    int64_t{22},
    int64_t{22},
    int64_t{25},
    int64_t{25},
    int64_t{24},
    int64_t{24},
    int64_t{26},
    int64_t{23},
    int64_t{26},
    int64_t{27},
    int64_t{26},
    int64_t{26},
    int64_t{27},
    int64_t{27},
    int64_t{27},
    int64_t{27},
    int64_t{27},
    int64_t{28},
    int64_t{27},
    int64_t{27},
    int64_t{27},
    int64_t{27},
    int64_t{27},
    int64_t{26},
    int64_t{30},
  };
}

/// Count how many Huffman symbols have each bit length 1..30.
// local
[[nodiscard]] std::vector<int64_t> huff_count_lens(std::vector<int64_t> lens, int64_t i, std::vector<int64_t> counts) {
  if (i >= int64_t{257}) {
    return counts;
  } else {
    const auto bl = al_at(lens, i);
    const auto c1 = al_vec_set(counts, bl, al_fx_add(al_vec_ref(counts, bl), int64_t{1}));
    return huff_count_lens(lens, al_fx_add(i, int64_t{1}), c1);
  }
}

/// Compute the starting canonical Huffman code for each bit length 1..30.
// local
[[nodiscard]] std::vector<int64_t> huff_next_codes(std::vector<int64_t> counts, int64_t bl, int64_t code, std::vector<int64_t> next_c) {
  if (bl > int64_t{30}) {
    return next_c;
  } else {
    const auto nc = al_shl(al_fx_add(code, al_vec_ref(counts, al_fx_sub(bl, int64_t{1}))), int64_t{1});
    const auto next_c1 = al_vec_set(next_c, bl, nc);
    return huff_next_codes(counts, al_fx_add(bl, int64_t{1}), nc, next_c1);
  }
}

/// Assign canonical Huffman codewords for symbols 0..256 in ascending symbol order.
// local
[[nodiscard]] std::vector<int64_t> huff_assign_codes(std::vector<int64_t> lens, std::vector<int64_t> next_c, int64_t i, std::vector<int64_t> codes) {
  if (i >= int64_t{257}) {
    return codes;
  } else {
    const auto bl = al_at(lens, i);
    const auto c = al_vec_ref(next_c, bl);
    const auto codes1 = al_vec_set(codes, i, c);
    const auto next_c1 = al_vec_set(next_c, bl, al_fx_add(c, int64_t{1}));
    return huff_assign_codes(lens, next_c1, al_fx_add(i, int64_t{1}), codes1);
  }
}

/// Insert one Huffman symbol codeword into the binary decode trie, returning updated HuffTrieAcc.
// local
[[nodiscard]] HuffTrieAcc huff_trie_insert_bits(std::vector<int64_t> left, std::vector<int64_t> right, std::vector<int64_t> syms, int64_t node, int64_t code, int64_t bit_idx, int64_t sym, int64_t alloc) {
  if (bit_idx < int64_t{0}) {
    return make_hufftrieacc(left, right, al_vec_set(syms, node, sym), alloc);
  } else {
    const auto b = (al_shr(code, bit_idx) & int64_t{1});
    const auto child = al_if((b == int64_t{0}), [&]() { return al_vec_ref(left, node); }, [&]() { return al_vec_ref(right, node); });
    if (child >= int64_t{0}) {
      return huff_trie_insert_bits(
        left,
        right,
        syms,
        child,
        code,
        al_fx_sub(bit_idx, int64_t{1}),
        sym,
        alloc
      );
    } else {
      const auto nn = alloc;
      if (b == int64_t{0}) {
        return huff_trie_insert_bits(
          al_vec_set(left, node, nn),
          right,
          syms,
          nn,
          code,
          al_fx_sub(bit_idx, int64_t{1}),
          sym,
          al_fx_add(alloc, int64_t{1})
        );
      } else {
        return huff_trie_insert_bits(
          left,
          al_vec_set(right, node, nn),
          syms,
          nn,
          code,
          al_fx_sub(bit_idx, int64_t{1}),
          sym,
          al_fx_add(alloc, int64_t{1})
        );
      }
    }
  }
}

/// Populate the Huffman decode trie for all 257 symbols (0..255 + EOS=256).
// local
[[nodiscard]] HuffTrieAcc huff_trie_build(std::vector<int64_t> codes, std::vector<int64_t> lens, std::vector<int64_t> left, std::vector<int64_t> right, std::vector<int64_t> syms, int64_t i, int64_t alloc) {
  if (i >= int64_t{257}) {
    return make_hufftrieacc(left, right, syms, alloc);
  } else {
    const auto acc1 = huff_trie_insert_bits(
      left,
      right,
      syms,
      int64_t{0},
      al_vec_ref(codes, i),
      al_fx_sub(al_at(lens, i), int64_t{1}),
      i,
      alloc
    );
    return huff_trie_build(
      codes,
      lens,
      acc1.left,
      acc1.right,
      acc1.syms,
      al_fx_add(i, int64_t{1}),
      acc1.alloc
    );
  }
}

/// Construct the complete RFC 7541 Appendix B Huffman encode and decode tables.
// local
[[nodiscard]] H2HuffTable build_huff_table() {
  const auto lens = huff_bitlens_vec();
  const auto counts = huff_count_lens(lens, int64_t{0}, al_i64_vec_make(int64_t{32}, int64_t{0}));
  const auto next_c = huff_next_codes(
    counts,
    int64_t{1},
    int64_t{0},
    al_i64_vec_make(int64_t{32}, int64_t{0})
  );
  const auto codes = huff_assign_codes(lens, next_c, int64_t{0}, al_i64_vec_make(int64_t{257}, int64_t{0}));
  const auto tacc = huff_trie_build(
    codes,
    lens,
    al_i64_vec_make(int64_t{520}, int64_t{-1}),
    al_i64_vec_make(int64_t{520}, int64_t{-1}),
    al_i64_vec_make(int64_t{520}, int64_t{-1}),
    int64_t{0},
    int64_t{1}
  );
  return make_h2hufftable(codes, lens, tacc.left, tacc.right, tacc.syms);
}

/// Drain the up-to-four trailing bytes (lowest byte first) and join output once.
// local
[[nodiscard]] std::string huff_finish(int64_t word, int64_t n, std::vector<std::string> out) {
  if (n == int64_t{0}) {
    return al_bytes_concat(al_reverse(out));
  } else {
    return huff_finish(
      al_shr(word, int64_t{8}),
      al_fx_sub(n, int64_t{1}),
      al_cons(al_bytes_byte(word), out)
    );
  }
}

/// Encode full words without a temporary per input byte; keeps nbits <= 23 so nb1 <= 53 << 60 (never touches bit 60).
// local
[[nodiscard]] std::string huff_encode_loop(std::string s, int64_t i, int64_t n, std::vector<int64_t> codes, std::vector<int64_t> lens, int64_t acc, int64_t nbits, std::vector<std::string> out) {
  if (i >= n) {
    const auto pad = (al_fx_sub(int64_t{0}, nbits) & int64_t{7});
    const auto tail = (al_shl(acc, pad) | al_fx_sub(al_shl(int64_t{1}, pad), int64_t{1}));
    const auto bits = al_fx_add(nbits, pad);
    if (bits == int64_t{0}) {
      return huff_finish(int64_t{0}, int64_t{0}, out);
    } else {
      return huff_finish(
        swap_u32(al_shl(tail, al_fx_sub(int64_t{32}, bits))),
        al_shr(bits, int64_t{3}),
        out
      );
    }
  } else {
    const auto b = al_at(s, i);
    const auto bl = al_at(lens, b);
    const auto acc1 = (al_shl(acc, bl) | al_vec_ref(codes, b));
    const auto nb1 = al_fx_add(nbits, bl);
    if (nb1 >= int64_t{32}) {
      const auto rem = al_fx_sub(nb1, int64_t{32});
      const auto word = (al_shr(acc1, rem) & int64_t{4294967295LL});
      return huff_encode_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        codes,
        lens,
        al_if((rem == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return (acc1 & al_fx_sub(al_shl(int64_t{1}, rem), int64_t{1})); }),
        rem,
        al_cons(u32_be(word), out)
      );
    } else if (nb1 >= int64_t{24}) {
      const auto rem = al_fx_sub(nb1, int64_t{16});
      const auto w16 = (al_shr(acc1, rem) & int64_t{65535});
      return huff_encode_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        codes,
        lens,
        (acc1 & al_fx_sub(al_shl(int64_t{1}, rem), int64_t{1})),
        rem,
        al_cons(al_cat(al_bytes_byte(al_shr(w16, int64_t{8})), al_bytes_byte((w16 & int64_t{255}))), out)
      );
    } else {
      return huff_encode_loop(s, al_fx_add(i, int64_t{1}), n, codes, lens, acc1, nb1, out);
    }
  }
}

/// Encode s using a prebuilt RFC 7541 Appendix B Huffman table.
// local
[[nodiscard]] std::string huff_encode_with_table(H2HuffTable ht, std::string s) {
  return huff_encode_loop(
    s,
    int64_t{0},
    al_len(s),
    ht.codes,
    ht.lens,
    int64_t{0},
    int64_t{0},
    {}
  );
}

/// Encode s using RFC 7541 Appendix B Huffman coding.
[[nodiscard]] std::string acr_h2_huffman_encode(std::string s) {
  return huff_encode_with_table(build_huff_table(), s);
}

/// Traverse the trie within each input byte, carrying scalar state across byte boundaries.
/// Check the output limit before accepting each symbol, even when the word is not yet flushed.
// local
[[nodiscard]] HpackStrRes huff_decode_loop(std::string s, int64_t i, int64_t n, int64_t oct, int64_t bit_idx, int64_t node, int64_t bits_in_sym, bool all_ones, std::vector<int64_t> left, std::vector<int64_t> right, std::vector<int64_t> syms, int64_t word, std::vector<std::string> out, int64_t count, int64_t limit) {
  if (bit_idx < int64_t{0}) {
    if (i >= n) {
      if ((bits_in_sym <= int64_t{7}) && ((bits_in_sym == int64_t{0}) || all_ones)) {
        return HpackStrOk{huff_finish(word, (count & int64_t{3}), out), n};
      } else {
        return HpackStrErr{"invalid HPACK Huffman string"};
      }
    } else {
      return huff_decode_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_at(s, i),
        int64_t{7},
        node,
        bits_in_sym,
        all_ones,
        left,
        right,
        syms,
        word,
        out,
        count,
        limit
      );
    }
  } else {
    const auto b = (al_shr(oct, bit_idx) & int64_t{1});
    const auto next = al_if((b == int64_t{0}), [&]() { return al_vec_ref(left, node); }, [&]() { return al_vec_ref(right, node); });
    const auto bit1 = al_fx_sub(bit_idx, int64_t{1});
    if (next < int64_t{0}) {
      return HpackStrErr{"invalid HPACK Huffman string"};
    } else {
      const auto symbol = al_vec_ref(syms, next);
      if (symbol == int64_t{256}) {
        return HpackStrErr{"invalid HPACK Huffman string"};
      } else if (symbol < int64_t{0}) {
        return huff_decode_loop(
          s,
          i,
          n,
          oct,
          bit1,
          next,
          al_fx_add(bits_in_sym, int64_t{1}),
          (all_ones && (b == int64_t{1})),
          left,
          right,
          syms,
          word,
          out,
          count,
          limit
        );
      } else if (count >= limit) {
        return HpackStrErr{hpack_list_err()};
      } else {
        const auto slot = (count & int64_t{3});
        const auto word1 = (word | al_shl(symbol, al_shl(slot, int64_t{3})));
        if (slot == int64_t{3}) {
          return huff_decode_loop(
            s,
            i,
            n,
            oct,
            bit1,
            int64_t{0},
            int64_t{0},
            true,
            left,
            right,
            syms,
            int64_t{0},
            al_cons(al_bytes_u32(word1), out),
            al_fx_add(count, int64_t{1}),
            limit
          );
        } else {
          return huff_decode_loop(
            s,
            i,
            n,
            oct,
            bit1,
            int64_t{0},
            int64_t{0},
            true,
            left,
            right,
            syms,
            word1,
            out,
            al_fx_add(count, int64_t{1}),
            limit
          );
        }
      }
    }
  }
}

/// Decode directly from a checked input range, allowing at most limit decoded bytes.
// local
[[nodiscard]] HpackStrRes huff_decode_bounded(H2HuffTable ht, std::string s, int64_t start, int64_t end, int64_t limit) {
  return huff_decode_loop(
    s,
    start,
    end,
    int64_t{0},
    int64_t{-1},
    int64_t{0},
    int64_t{0},
    true,
    ht.trie_left,
    ht.trie_right,
    ht.trie_sym,
    int64_t{0},
    {},
    int64_t{0},
    limit
  );
}

/// Decode a Huffman-encoded string using a prebuilt RFC 7541 Appendix B Huffman table.
// local
[[nodiscard]] std::optional<std::string> huff_decode_with_table(H2HuffTable ht, std::string s) {
  const auto xar_m = huff_decode_bounded(ht, s, int64_t{0}, al_len(s), al_fx_mul(al_len(s), int64_t{2}));
  if (const auto* xar_v = al_get_if<HpackStrOk>(xar_m)) {
    const auto v = xar_v->val;
    [[maybe_unused]] const auto np = xar_v->next_pos;
    return v;
  }
  if (const auto* xar_v = al_get_if<HpackStrErr>(xar_m)) {
    [[maybe_unused]] const auto detail = xar_v->detail;
    return std::nullopt;
  }
  return std::nullopt;
}

/// Decode an RFC 7541 Appendix B Huffman-encoded byte string, returning nil on invalid code or padding.
[[nodiscard]] std::optional<std::string> acr_h2_huffman_decode(std::string s) {
  return huff_decode_with_table(build_huff_table(), s);
}

/// RFC 7541 Appendix A in wire-index order; slot zero is not a valid index.
// local
[[nodiscard]] std::vector<std::pair<std::string, std::string>> hpack_static_entries() {
  return std::vector<std::pair<std::string, std::string>>{
    ""(""),
    ":authority"(""),
    ":method"("GET"),
    ":method"("POST"),
    ":path"("/"),
    ":path"("/index.html"),
    ":scheme"("http"),
    ":scheme"("https"),
    ":status"("200"),
    ":status"("204"),
    ":status"("206"),
    ":status"("304"),
    ":status"("400"),
    ":status"("404"),
    ":status"("500"),
    "accept-charset"(""),
    "accept-encoding"("gzip, deflate"),
    "accept-language"(""),
    "accept-ranges"(""),
    "accept"(""),
    "access-control-allow-origin"(""),
    "age"(""),
    "allow"(""),
    "authorization"(""),
    "cache-control"(""),
    "content-disposition"(""),
    "content-encoding"(""),
    "content-language"(""),
    "content-length"(""),
    "content-location"(""),
    "content-range"(""),
    "content-type"(""),
    "cookie"(""),
    "date"(""),
    "etag"(""),
    "expect"(""),
    "expires"(""),
    "from"(""),
    "host"(""),
    "if-match"(""),
    "if-modified-since"(""),
    "if-none-match"(""),
    "if-range"(""),
    "if-unmodified-since"(""),
    "last-modified"(""),
    "link"(""),
    "location"(""),
    "max-forwards"(""),
    "proxy-authenticate"(""),
    "proxy-authorization"(""),
    "range"(""),
    "referer"(""),
    "refresh"(""),
    "retry-after"(""),
    "server"(""),
    "set-cookie"(""),
    "strict-transport-security"(""),
    "transfer-encoding"(""),
    "user-agent"(""),
    "vary"(""),
    "via"(""),
    "www-authenticate"(""),
  };
}

/// Build the name-to-first-index lookup once when creating a context, from the wire table.
// local
[[nodiscard]] std::unordered_map<std::string, int64_t> hpack_index_names(int64_t idx, std::unordered_map<std::string, int64_t> names) {
  if (idx == int64_t{0}) {
    return names;
  } else {
    return hpack_index_names(
      al_fx_sub(idx, int64_t{1}),
      al_put(names, al_head(al_at(hpack_static_entries(), idx)), idx)
    );
  }
}

/// Compute the RFC 7541 Section 4.1 size of a dynamic table entry (name + value + 32).
// local
[[nodiscard]] int64_t hpack_entry_size(std::string name, std::string val) {
  return al_fx_add(al_fx_add(al_len(name), al_len(val)), int64_t{32});
}

/// Collect dynamic table entries from seq up to head - 1 into newest-first list acc.
// local
[[nodiscard]] std::vector<std::pair<std::string, std::string>> hpack_entries_loop(std::unordered_map<int64_t, std::pair<std::string, std::string>> tbl, int64_t seq, int64_t head, std::vector<std::pair<std::string, std::string>> acc) {
  if (seq >= head) {
    return acc;
  } else {
    return hpack_entries_loop(
      tbl,
      al_fx_add(seq, int64_t{1}),
      head,
      al_cons(al_get(tbl, seq), acc)
    );
  }
}

/// Return dynamic table entries in newest-first RFC 7541 order.
[[nodiscard]] std::vector<std::pair<std::string, std::string>> hpackctx_entries(HpackCtx ctx) {
  return hpack_entries_loop(ctx.table, ctx.tail, ctx.head, {});
}

/// Construct a fresh HPACK context with the given initial and protocol max dynamic table size (clamped >= 0).
[[nodiscard]] HpackCtx acr_h2_hpack_new(int64_t max_table_size) {
  const auto msz = ((max_table_size < int64_t{0}) ? int64_t{0} : max_table_size);
  return make_hpackctx(
    AlMap{},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    msz,
    msz,
    build_huff_table(),
    int64_t{-1},
    hpack_index_names(int64_t{61}, {})
  );
}

/// Evict oldest entries in O(1) per evicted entry until dynamic table size fits within target-max;
/// emptying the table resets sequence indices to 0 in O(1) to prevent O(N^2) churn and 61-bit growth.
// local
[[nodiscard]] std::tuple<std::unordered_map<int64_t, std::pair<std::string, std::string>>, int64_t, int64_t, int64_t> hpack_evict(std::unordered_map<int64_t, std::pair<std::string, std::string>> tbl, int64_t tail, int64_t head, int64_t sz, int64_t target_max) {
  if ((target_max <= int64_t{0}) || (tail >= head)) {
    return std::make_tuple({}, int64_t{0}, int64_t{0}, int64_t{0});
  } else if (sz <= target_max) {
    return std::make_tuple(tbl, tail, head, sz);
  } else {
    const auto old = al_get(tbl, tail);
    const auto esz = hpack_entry_size(al_head(old), al_tail(old));
    const auto ntail = al_fx_add(tail, int64_t{1});
    if (ntail >= head) {
      return std::make_tuple({}, int64_t{0}, int64_t{0}, int64_t{0});
    } else {
      return hpack_evict(al_del(tbl, tail), ntail, head, al_fx_sub(sz, esz), target_max);
    }
  }
}

/// Update the HPACK context's active max dynamic table size (clamped >= 0), evicting entries as needed.
[[nodiscard]] HpackCtx acr_h2_hpack_set_max_size(HpackCtx ctx, int64_t new_max) {
  const auto nm = ((new_max < int64_t{0}) ? int64_t{0} : new_max);
  const auto [tbl, tail, head, sz] = hpack_evict(ctx.table, ctx.tail, ctx.head, ctx.size, nm);
  return make_hpackctx(
    tbl,
    tail,
    head,
    sz,
    nm,
    ctx.proto_max_size,
    ctx.huff,
    ctx.pending_upd,
    ctx.static_names
  );
}

/// Apply a peer SETTINGS_HEADER_TABLE_SIZE to an encoder context (clamped >= 0); a shrink evicts entries and
/// queues the RFC 7541 Section 4.2 dynamic table size update for the next header block.
[[nodiscard]] HpackCtx acr_h2_hpack_set_proto_max(HpackCtx ctx, int64_t proto_max) {
  const auto pm = ((proto_max < int64_t{0}) ? int64_t{0} : proto_max);
  const auto old_max = ctx.max_size;
  const auto eff_max = fx_min(old_max, pm);
  const auto pend = al_if((eff_max == old_max), [&]() { return ctx.pending_upd; }, [&]() { return eff_max; });
  const auto [tbl, tail, head, sz] = hpack_evict(ctx.table, ctx.tail, ctx.head, ctx.size, eff_max);
  return make_hpackctx(tbl, tail, head, sz, eff_max, pm, ctx.huff, pend, ctx.static_names);
}

/// Insert (name . val) at the front of the HPACK dynamic table per RFC 7541 Section 4.4 in amortized O(1).
// local
[[nodiscard]] HpackCtx hpack_insert(HpackCtx ctx, std::string name, std::string val) {
  const auto esz = hpack_entry_size(name, val);
  const auto msz = ctx.max_size;
  const auto pmsz = ctx.proto_max_size;
  const auto ht = ctx.huff;
  if (esz > msz) {
    return make_hpackctx(
      AlMap{},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      msz,
      pmsz,
      ht,
      ctx.pending_upd,
      ctx.static_names
    );
  } else {
    const auto [tbl, tail, head, sz] = hpack_evict(ctx.table, ctx.tail, ctx.head, ctx.size, al_fx_sub(msz, esz));
    return make_hpackctx(
      al_put(tbl, head, al_cons(name, val)),
      tail,
      al_fx_add(head, int64_t{1}),
      al_fx_add(sz, esz),
      msz,
      pmsz,
      ht,
      ctx.pending_upd,
      ctx.static_names
    );
  }
}

/// Look up 1-based HPACK index across static (1..61) and dynamic (62..) tables in O(1).
// local
[[nodiscard]] std::optional<std::pair<std::string, std::string>> hpack_table_get(HpackCtx ctx, int64_t idx) {
  if (idx <= int64_t{0}) {
    return std::nullopt;
  } else if (idx <= int64_t{61}) {
    return al_at(hpack_static_entries(), idx);
  } else {
    const auto rel = al_fx_sub(idx, int64_t{62});
    const auto head = ctx.head;
    const auto tail = ctx.tail;
    if (rel >= al_fx_sub(head, tail)) {
      return std::nullopt;
    } else {
      return al_narrow<std::optional<std::pair<std::string, std::string>>>(al_get(ctx.table, al_fx_sub(al_fx_sub(head, int64_t{1}), rel)));
    }
  }
}

/// Check only the selected name's contiguous entries (at most seven, for :status).
// local
[[nodiscard]] int64_t hpack_static_exact(std::string name, std::string val, int64_t idx) {
  if (idx > int64_t{61}) {
    return int64_t{0};
  } else {
    const auto entry = al_at(hpack_static_entries(), idx);
    if (!(al_equal(al_head(entry), name))) {
      return int64_t{0};
    } else if (al_equal(al_tail(entry), val)) {
      return idx;
    } else {
      return hpack_static_exact(name, val, al_fx_add(idx, int64_t{1}));
    }
  }
}

/// Search dynamic table entries from seq down to tail (newest first) for exact or name-only match.
// local
[[nodiscard]] std::pair<int64_t, bool> hpack_find_dynamic(std::unordered_map<int64_t, std::pair<std::string, std::string>> tbl, int64_t seq, int64_t tail, std::string name, std::string val, int64_t idx, int64_t name_idx) {
  if (seq < tail) {
    return std::pair<int64_t, bool>{name_idx, nullptr};
  } else {
    const auto e = al_get(tbl, seq);
    if (al_equal(al_head(e), name)) {
      if (al_equal(al_tail(e), val)) {
        return std::pair<int64_t, bool>{idx, true};
      } else {
        return hpack_find_dynamic(
          tbl,
          al_fx_sub(seq, int64_t{1}),
          tail,
          name,
          val,
          al_fx_add(idx, int64_t{1}),
          ((name_idx == int64_t{0}) ? idx : name_idx)
        );
      }
    } else {
      return hpack_find_dynamic(
        tbl,
        al_fx_sub(seq, int64_t{1}),
        tail,
        name,
        val,
        al_fx_add(idx, int64_t{1}),
        name_idx
      );
    }
  }
}

/// Search static then dynamic table for (name . val), returning (cons index exact-match-p).
// local
[[nodiscard]] std::pair<int64_t, bool> hpack_find(HpackCtx ctx, std::string name, std::string val) {
  const auto first = al_map_get_or(ctx.static_names, name, int64_t{0});
  const auto exact = al_if((first == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return hpack_static_exact(name, val, first); });
  if (exact > int64_t{0}) {
    return std::pair<int64_t, bool>{exact, true};
  } else {
    return hpack_find_dynamic(
      ctx.table,
      al_fx_sub(ctx.head, int64_t{1}),
      ctx.tail,
      name,
      val,
      int64_t{62},
      first
    );
  }
}

/// Add the HPACK literal's prefix and body to the reverse wire list without copying the body.
// local
[[nodiscard]] std::vector<std::string> hpack_encode_str(H2HuffTable ht, std::string s, bool use_huffman, std::vector<std::string> acc) {
  const auto hs = al_if(use_huffman, [&]() { return huff_encode_with_table(ht, s); }, [&]() { return s; });
  if (al_len(hs) < al_len(s)) {
    return al_cons(hs, al_cons(acr_h2_hpack_int_encode(al_len(hs), int64_t{128}, int64_t{7}), acc));
  } else {
    return al_cons(s, al_cons(acr_h2_hpack_int_encode(al_len(s), int64_t{0}, int64_t{7}), acc));
  }
}

/// Encode header list sequentially, threading updated HpackCtx.
// local
[[nodiscard]] std::pair<std::string, HpackCtx> hpack_encode_loop(HpackCtx ctx, std::vector<std::pair<std::string, std::string>> hdrs, bool use_huffman, std::vector<std::string> acc) {
  if (al_list_empty(hdrs)) {
    return std::pair<std::string, HpackCtx>{al_bytes_concat(al_reverse(acc)), ctx};
  } else {
    const auto h = al_head(hdrs);
    const auto name = al_head(h);
    const auto val = al_tail(h);
    const auto found = hpack_find(ctx, name, val);
    const auto idx = al_head(found);
    const auto exact = al_tail(found);
    const auto ht = ctx.huff;
    if (al_truthy(exact)) {
      const auto wire = acr_h2_hpack_int_encode(idx, int64_t{128}, int64_t{7});
      return hpack_encode_loop(ctx, al_tail(hdrs), use_huffman, al_cons(wire, acc));
    } else if (idx > int64_t{0}) {
      const auto chunks = hpack_encode_str(
        ht,
        val,
        use_huffman,
        al_cons(acr_h2_hpack_int_encode(idx, int64_t{64}, int64_t{6}), acc)
      );
      const auto ctx1 = hpack_insert(ctx, name, val);
      return hpack_encode_loop(ctx1, al_tail(hdrs), use_huffman, chunks);
    } else {
      const auto name_chunks = hpack_encode_str(ht, name, use_huffman, al_cons(al_bytes_byte(int64_t{64}), acc));
      const auto chunks = hpack_encode_str(ht, val, use_huffman, name_chunks);
      const auto ctx1 = hpack_insert(ctx, name, val);
      return hpack_encode_loop(ctx1, al_tail(hdrs), use_huffman, chunks);
    }
  }
}

/// Encode a list of (name . value) header pairs into an HPACK header block, returning (cons wire ctx).
[[nodiscard]] std::pair<std::string, HpackCtx> acr_h2_hpack_encode(HpackCtx ctx, std::vector<std::pair<std::string, std::string>> headers, bool use_huffman) {
  const auto pend = ctx.pending_upd;
  if (pend < int64_t{0}) {
    return hpack_encode_loop(ctx, headers, use_huffman, {});
  } else {
    const auto ctx1 = make_hpackctx(
      ctx.table,
      ctx.tail,
      ctx.head,
      ctx.size,
      ctx.max_size,
      ctx.proto_max_size,
      ctx.huff,
      int64_t{-1},
      ctx.static_names
    );
    return hpack_encode_loop(
      ctx1,
      headers,
      use_huffman,
      std::vector<std::string>{acr_h2_hpack_int_encode(pend, int64_t{32}, int64_t{5})}
    );
  }
}

/// Error detail for a decoded header list past acr-h2-max-header-list.
// local
[[nodiscard]] std::string hpack_list_err() {
  return "HPACK decoded header list exceeds acr-h2-max-header-list";
}

/// Decode an HPACK string literal (raw or Huffman-coded) starting at pos in block, failing closed
/// before slicing or decoding once its decoded length would exceed budget bytes.
// local
[[nodiscard]] HpackStrRes hpack_decode_str(H2HuffTable ht, std::string block, int64_t pos, int64_t budget) {
  const auto blen = al_len(block);
  if (pos >= blen) {
    return HpackStrErr{"truncated HPACK string"};
  } else if (budget < int64_t{0}) {
    return HpackStrErr{hpack_list_err()};
  } else {
    const auto is_huff = (!((al_at(block, pos) & int64_t{128}) == int64_t{0}));
    const auto xar_m = hpack_int_decode(block, pos, int64_t{7});
    if (const auto* xar_v = al_get_if<HpIntErr>(xar_m)) {
      const auto detail = xar_v->detail;
      return HpackStrErr{detail};
    }
    if (const auto* xar_v = al_get_if<HpIntOk>(xar_m)) {
      const auto slen = xar_v->val;
      const auto p1 = xar_v->next_pos;
      if (al_fx_add(p1, slen) > blen) {
        return HpackStrErr{"HPACK string exceeds header block"};
      } else if (!al_truthy(is_huff)) {
        if (slen > budget) {
          return HpackStrErr{hpack_list_err()};
        } else {
          return HpackStrOk{al_sub(block, p1, al_fx_add(p1, slen)), al_fx_add(p1, slen)};
        }
      } else if (al_fx_mul(slen, int64_t{8}) > al_fx_add(al_fx_mul(budget, int64_t{30}), int64_t{7})) {
        return HpackStrErr{hpack_list_err()};
      } else {
        return huff_decode_bounded(ht, block, p1, al_fx_add(p1, slen), budget);
      }
    }
    return {};
  }
}

/// Remaining decoded bytes available to the next field's name and value under the list bound.
// local
[[nodiscard]] int64_t hpack_field_budget(int64_t used) {
  return al_fx_sub(al_fx_sub(acr_h2_max_header_list(), used), int64_t{32});
}

/// Decode one literal header field name+value step without recursing back into hpack-decode-loop.
/// Returns (values err-or-nil name val next-pos).
// local
[[nodiscard]] std::tuple<std::optional<std::string>, std::string, std::string, int64_t> hpack_decode_literal_step(HpackCtx ctx, std::string block, int64_t pos, int64_t prefix_bits, int64_t used) {
  const auto ht = ctx.huff;
  const auto xar_m = hpack_int_decode(block, pos, prefix_bits);
  if (const auto* xar_v = al_get_if<HpIntErr>(xar_m)) {
    const auto detail = xar_v->detail;
    return std::make_tuple(detail, "", "", pos);
  }
  if (const auto* xar_v = al_get_if<HpIntOk>(xar_m)) {
    const auto name_idx = xar_v->val;
    const auto p1 = xar_v->next_pos;
    if (name_idx > int64_t{0}) {
      const auto entry = hpack_table_get(ctx, name_idx);
      if (al_is_null(entry)) {
        return std::make_tuple("HPACK literal name index out of bounds", "", "", p1);
      } else {
        const auto xar_m_2 = hpack_decode_str(
          ht,
          block,
          p1,
          al_fx_sub(hpack_field_budget(used), al_len(al_head(entry)))
        );
        if (const auto* xar_v_2 = al_get_if<HpackStrErr>(xar_m_2)) {
          const auto detail = xar_v_2->detail;
          return std::make_tuple(detail, "", "", p1);
        }
        if (const auto* xar_v_2 = al_get_if<HpackStrOk>(xar_m_2)) {
          const auto val = xar_v_2->val;
          const auto p2 = xar_v_2->next_pos;
          return std::make_tuple(std::nullopt, al_head(entry), val, p2);
        }
        return {};
      }
    } else {
      const auto xar_m_2 = hpack_decode_str(ht, block, p1, hpack_field_budget(used));
      if (const auto* xar_v_2 = al_get_if<HpackStrErr>(xar_m_2)) {
        const auto detail = xar_v_2->detail;
        return std::make_tuple(detail, "", "", p1);
      }
      if (const auto* xar_v_2 = al_get_if<HpackStrOk>(xar_m_2)) {
        const auto name = xar_v_2->val;
        const auto p2 = xar_v_2->next_pos;
        const auto xar_m_3 = hpack_decode_str(ht, block, p2, al_fx_sub(hpack_field_budget(used), al_len(name)));
        if (const auto* xar_v_3 = al_get_if<HpackStrErr>(xar_m_3)) {
          const auto detail = xar_v_3->detail;
          return std::make_tuple(detail, "", "", p2);
        }
        if (const auto* xar_v_3 = al_get_if<HpackStrOk>(xar_m_3)) {
          const auto val = xar_v_3->val;
          const auto p3 = xar_v_3->next_pos;
          return std::make_tuple(std::nullopt, name, val, p3);
        }
        return {};
      }
      return {};
    }
  }
  return {};
}

/// Decoded header list bound (RFC 7541 Section 4.1 sizes: name + value + 32 per field). Indexed
/// references to one large dynamic entry would otherwise expand a 256 KiB block into gigabytes of
/// repeated fields (an HPACK bomb), so decoding fails closed past this many bytes.
[[nodiscard]] int64_t acr_h2_max_header_list() {
  return int64_t{65536};
}

/// Decode an HPACK header block byte-by-byte in a single self-tail-recursive loop (O(1) Wasm32 stack), enforcing
/// RFC 7541 rules, size update placement, a bound on consecutive leading dynamic table size updates (upds-left: -1
/// after any field), and the acr-h2-max-header-list budget (used) that bounds dynamic-table bombs before they allocate.
// local
[[nodiscard]] HpDecRes hpack_decode_loop(HpackCtx ctx, std::string block, int64_t pos, int64_t blen, int64_t upds_left, std::vector<std::pair<std::string, std::string>> acc, int64_t used) {
  if (pos >= blen) {
    return HpDecOk{al_reverse(acc), ctx};
  } else {
    const auto b = al_at(block, pos);
    if (!((b & int64_t{128}) == int64_t{0})) {
      const auto xar_m = hpack_int_decode(block, pos, int64_t{7});
      if (const auto* xar_v = al_get_if<HpIntErr>(xar_m)) {
        const auto detail = xar_v->detail;
        return HpDecErr{detail};
      }
      if (const auto* xar_v = al_get_if<HpIntOk>(xar_m)) {
        const auto idx = xar_v->val;
        const auto p1 = xar_v->next_pos;
        const auto entry = hpack_table_get(ctx, idx);
        if (al_is_null(entry)) {
          return HpDecErr{"HPACK indexed field out of bounds"};
        } else {
          const auto used1 = al_fx_add(used, hpack_entry_size(al_head(entry), al_tail(entry)));
          if (used1 > acr_h2_max_header_list()) {
            return HpDecErr{hpack_list_err()};
          } else {
            return hpack_decode_loop(ctx, block, p1, blen, int64_t{-1}, al_cons(entry, acc), used1);
          }
        }
      }
      return {};
    } else if (((b & int64_t{64}) == int64_t{0}) && (!((b & int64_t{32}) == int64_t{0}))) {
      if (upds_left < int64_t{0}) {
        return HpDecErr{"HPACK dynamic table size update after header field"};
      } else if (upds_left == int64_t{0}) {
        return HpDecErr{"too many HPACK dynamic table size updates"};
      } else {
        const auto xar_m = hpack_int_decode(block, pos, int64_t{5});
        if (const auto* xar_v = al_get_if<HpIntErr>(xar_m)) {
          const auto detail = xar_v->detail;
          return HpDecErr{detail};
        }
        if (const auto* xar_v = al_get_if<HpIntOk>(xar_m)) {
          const auto nsz = xar_v->val;
          const auto p1 = xar_v->next_pos;
          if (nsz > ctx.proto_max_size) {
            return HpDecErr{"HPACK dynamic table size update exceeds protocol max"};
          } else {
            return hpack_decode_loop(
              acr_h2_hpack_set_max_size(ctx, nsz),
              block,
              p1,
              blen,
              al_fx_sub(upds_left, int64_t{1}),
              acc,
              used
            );
          }
        }
        return {};
      }
    } else {
      const auto do_index = (!((b & int64_t{64}) == int64_t{0}));
      const auto pbits = ((!((b & int64_t{64}) == int64_t{0})) ? int64_t{6} : int64_t{4});
      const auto [err, name, val, p2] = hpack_decode_literal_step(ctx, block, pos, pbits, used);
      if (!al_is_null(err)) {
        return HpDecErr{err};
      } else {
        const auto used1 = al_fx_add(used, hpack_entry_size(name, val));
        if (used1 > acr_h2_max_header_list()) {
          return HpDecErr{hpack_list_err()};
        } else {
          return hpack_decode_loop(
            al_if(al_truthy(do_index), [&]() { return hpack_insert(ctx, name, val); }, [&]() { return ctx; }),
            block,
            p2,
            blen,
            int64_t{-1},
            al_cons(al_cons(name, val), acc),
            used1
          );
        }
      }
    }
  }
}

/// Decode an HPACK header block with the internal result type used by the decoder loop.
[[nodiscard]] HpDecRes hpack_decode_block(HpackCtx ctx, std::string block) {
  return hpack_decode_loop(ctx, block, int64_t{0}, al_len(block), int64_t{32}, {}, int64_t{0});
}

/// Return the default receive body bound (16 MiB) applied by servers and clients.
[[nodiscard]] int64_t acr_h2_default_max_body() {
  return int64_t{16777216};
}

/// Aggregate request-body bytes one connection may buffer across all of its streams before the server
/// withholds connection-level WINDOW_UPDATE credit (16 MiB), so unread uploads cannot grow unbounded.
[[nodiscard]] int64_t acr_h2_max_conn_buffer() {
  return int64_t{16777216};
}

/// Control replies (PING ACK / SETTINGS ACK) a coordinator may hand to its writer before the writer
/// has flushed them. Past this the peer is flooding faster than the socket drains: GOAWAY
/// ENHANCE_YOUR_CALM (0x0b) and close instead of queueing without bound.
[[nodiscard]] int64_t acr_h2_max_pending_ctl() {
  return int64_t{128};
}

/// PING and SETTINGS frames one connection may send in total; a keep-alive peer needs a handful, so a
/// flood past this earns GOAWAY ENHANCE_YOUR_CALM even when it drains every answer.
[[nodiscard]] int64_t acr_h2_max_ctl_frames() {
  return int64_t{1024};
}

/// Frames a reader actor may push to its coordinator before waiting for credit, and the batch size the
/// coordinator refills after consuming. The window bounds the coordinator's mailbox under any flood.
[[nodiscard]] int64_t acr_h2_reader_window() {
  return int64_t{64};
}

}  // namespace acr_h2_hpack

