// [Alien pure view (cpp) | 96 fns, 16 structs | 31 effectful]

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
inline AlVal al_recv_timeout(const AlVal&) { return nullptr; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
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
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }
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

namespace acr_h2_conn {

struct H2WDone;
struct H2WCloseResult;
using H2WriterAck = std::variant<H2WDone, H2WCloseResult>;
struct H2MgrStopped;
using H2SrvMgrReply = std::variant<H2MgrStopped>;

// export: h2pendingdata, make-h2pendingdata, h2pendingdata-sid, h2pendingdata-data, h2pendingdata-off, h2pendingdata-end-stream, h2writercmd, h2wsendraw, h2wsendctl, h2wopenstream, h2wsendreq, h2wsendresp, h2wwindowupdate, h2wpeersettings, h2wcancelstream, h2wcancelandreset, h2wresetifopen, h2wgoaway, h2wgoawayandclose, h2wstop, h2srvstream, make-h2srvstream, h2srvstream-method, h2srvstream-path, h2srvstream-scheme, h2srvstream-authority, h2srvstream-headers, h2srvstream-body-chunks, h2srvstream-recv-bytes, h2srvstream-clen, h2srvstream-recv-win, h2srvstream-recv-consumed, h2srvcoordmsg, h2srvinframe, h2srvinerr, h2srvineof, h2srvwriterev, h2srvwriterevs, h2srvctlack, h2srvworkerdone, h2srvworkeridleexit, h2srvstopconn, h2readermsg, h2rdcredit, h2rdstop, h2srvstate, make-h2srvstate, h2srvstate-writer, h2srvstate-hpack, h2srvstate-streams, h2srvstate-active, h2srvstate-cont-sid, h2srvstate-cont-chunks, h2srvstate-cont-es, h2srvstate-conn-win, h2srvstate-conn-consumed, h2srvstate-last-sid, h2srvstate-got-settings, h2srvstate-max-body, h2srvstate-max-streams, h2srvstate-buffered, h2srvstate-buf-max, h2srvstate-ctl-pending, h2srvstate-with-hpack, h2srvstate-with-streams, h2srvstate-with-active, h2srvstate-with-cont-sid, h2srvstate-with-cont-chunks, h2srvstate-with-cont-es, h2srvstate-with-conn-win, h2srvstate-with-conn-consumed, h2srvstate-with-last-sid, h2srvstate-with-buffered, h2srvstate-with-ctl-pending, h2srvstate-workers, h2srvstate-idle, h2srvstate-wsid, h2workermsg, h2wkrun, h2wkpooled, h2wkstop, h2srvmgrmsg, h2mgraccept, h2mgraccepterdone, h2mgrconndone, h2mgrstop, h2mgrstopped, h2acceptmsg, h2acceptstop, h2exactres, h2exactok, h2exacteof, h2parsedheaders, h2parsedheaders-err, h2parsedheaders-method, h2parsedheaders-path, h2parsedheaders-scheme, h2parsedheaders-authority, h2parsedheaders-status, h2parsedheaders-headers, h2parsedheaders-clen, readframeres, make-readframeres, readframeres-tag, readframeres-frame, readframeres-err-code, readframeres-err-detail, readframeres-rest, readframeres-off, reader-refill, parse-header-block, map-to-header-pairs, drop-pending-stream, adjust-stream-wins, stream-wins-overflow-p, writer-ack, writer-ack-close, reader-await-credit, header-block-too-big, active-set, active-clear, srv-idle-p, srv-wake-reader, srv-goaway, srv-drop-stream, srv-send-ctl, srv-grant-credit, srv-reset-stream, srv-reset-stream-checked, srv-check-writer-flood, srv-apply-writer-ev, srv-apply-writer-evs, srv-await-slot, srv-clear-cont, srv-on-settings, stop-all-srv-conns, h2-srv-mgr-drain, h2-accept-loop, h2writerack, h2wdone, h2wcloseresult, srv-pool-cap, srv-worker-take, srv-worker-assign, srv-worker-cancel, srv-worker-done, srv-worker-down, srv-worker-idle-exit, srv-stop-workers, srv-worker-verdict, srv-small-job-p, h2srvmgrreply, h2outbuf, h2outbuf-bytes, h2outbuf-evs, outbuf-new, outbuf-push, outbuf-defer, outbuf-drop-bytes, outbuf-wire, outbuf-fits-p, outbuf-full-p, outbuf-idle-p, outbuf-data-limit, h2resphpcache, resp-hpack-encode, h2wsendinfo, srv-send-resp, srv-note-open, srv-on-rst

// namespace net = acr_net  (import acr_net)
// using namespace acr_h2_hpack  (import acr_h2_hpack)
// namespace h1x = http1_lex  (import http1_lex)

/// Cached HPACK response header block when a response's headers are already indexed without mutating HpackCtx.
struct H2RespHpCache {
  int64_t st;
  std::unordered_map<std::string, std::string> hdrs;
  Hpackctx hp;
  std::string blk;
};

[[nodiscard]] inline H2RespHpCache make_h2resphpcache(int64_t st, std::unordered_map<std::string, std::string> hdrs, Hpackctx hp, std::string blk) {
  return H2RespHpCache{std::move(st), std::move(hdrs), std::move(hp), std::move(blk)};
}

/// Pending outbound DATA buffer for one stream awaiting connection or stream flow-control window.
struct H2PendingData {
  int64_t sid;
  std::string data;
  int64_t off;
  bool end_stream;
};

[[nodiscard]] inline H2PendingData make_h2pendingdata(int64_t sid, std::string data, int64_t off, bool end_stream) {
  return H2PendingData{std::move(sid), std::move(data), std::move(off), std::move(end_stream)};
}

/// Frames the writer encoded but has not yet handed to the transport (newest first), flushed as one
/// write; evs holds coordinator events (-1 = control-reply ack, else sid*2+kind) released after it.
struct H2OutBuf {
  std::vector<std::string> chunks;
  int64_t bytes;
  int64_t frames;
  std::vector<int64_t> evs;
};

[[nodiscard]] inline H2OutBuf make_h2outbuf(std::vector<std::string> chunks, int64_t bytes, int64_t frames, std::vector<int64_t> evs) {
  return H2OutBuf{std::move(chunks), std::move(bytes), std::move(frames), std::move(evs)};
}

/// Commands accepted by a connection's dedicated writer actor.
struct H2WSendRaw {
  std::string wire;
};

struct H2WSendCtl {
  std::string wire;
};

struct H2WOpenStream {
  int64_t sid;
};

struct H2WSendReq {
  int64_t sid;
  std::string method;
  std::string path;
  std::string scheme;
  std::string authority;
  std::unordered_map<std::string, std::string> headers;
  std::string body;
};

struct H2WSendResp {
  int64_t sid;
  int64_t status;
  std::unordered_map<std::string, std::string> headers;
  std::string body;
};

struct H2WSendInfo {
  int64_t sid;
  std::unordered_map<std::string, std::string> headers;
};

struct H2WWindowUpdate {
  int64_t sid;
  int64_t inc;
};

struct H2WPeerSettings {
  int64_t max_frame;
  int64_t init_win;
  int64_t hdr_tbl;
  int64_t min_hdr_tbl;
  int64_t peak_init_win;
};

struct H2WCancelStream {
  int64_t sid;
};

struct H2WCancelAndReset {
  int64_t sid;
  int64_t err_code;
};

struct H2WResetIfOpen {
  int64_t sid;
  int64_t err_code;
};

struct H2WGoAway {
  int64_t last_sid;
  int64_t err_code;
  std::string debug;
};

struct H2WGoAwayAndClose {
  int64_t last_sid;
  int64_t err_code;
  std::string debug;
  std::optional<AlPid<AlBox<H2WriterAck>>> reply_to;
};

struct H2WStop {
  std::optional<AlPid<AlBox<H2WriterAck>>> reply_to;
};

using H2WriterCmd = std::variant<H2WSendRaw, H2WSendCtl, H2WOpenStream, H2WSendReq, H2WSendResp, H2WSendInfo, H2WWindowUpdate, H2WPeerSettings, H2WCancelStream, H2WCancelAndReset, H2WResetIfOpen, H2WGoAway, H2WGoAwayAndClose, H2WStop>;

/// Synchronous completion acknowledgement from the writer actor on shutdown.
struct H2WDone {
  AlPid<H2WriterCmd> from;
};

struct H2WCloseResult {
  AlPid<H2WriterCmd> from;
  bool ok;
};

/// Per-stream server receive assembly state (clen is -1 when no content-length was received).
struct H2SrvStream {
  std::string method;
  std::string path;
  std::string scheme;
  std::string authority;
  std::unordered_map<std::string, std::string> headers;
  std::vector<std::string> body_chunks;
  int64_t recv_bytes;
  int64_t clen;
  int64_t recv_win;
  int64_t recv_consumed;
};

[[nodiscard]] inline H2SrvStream make_h2srvstream(std::string method, std::string path, std::string scheme, std::string authority, std::unordered_map<std::string, std::string> headers, std::vector<std::string> body_chunks, int64_t recv_bytes, int64_t clen, int64_t recv_win, int64_t recv_consumed) {
  return H2SrvStream{std::move(method), std::move(path), std::move(scheme), std::move(authority), std::move(headers), std::move(body_chunks), std::move(recv_bytes), std::move(clen), std::move(recv_win), std::move(recv_consumed)};
}

/// Messages to a pooled per-connection handler worker: run one complete request of stream sid, the
/// coordinator's verdict on a finished job (pooled for reuse), or exit.
struct H2WkRun {
  int64_t sid;
  std::string method;
  std::string path;
  std::string scheme;
  std::string authority;
  std::unordered_map<std::string, std::string> headers;
  std::unordered_map<std::string, std::string> trailers;
  std::string body;
};

struct H2WkPooled {};

struct H2WkStop {};

using H2WorkerMsg = std::variant<H2WkRun, H2WkPooled, H2WkStop>;

/// Incoming frame events, writer/worker lifecycle events, and control signals for a server connection.
/// H2SrvWorkerDone reports a clean handler completion (reuse nil after a large body: retire, do not pool the
/// worker); H2SrvWorkerIdleExit asks to retire an idle worker.
struct H2SrvInFrame {
  H2frame frame;
};

struct H2SrvInErr {
  int64_t code;
  std::string detail;
};

struct H2SrvInEof {};

struct H2SrvWriterEv {
  int64_t sid;
  int64_t kind;
};

struct H2SrvWriterEvs {
  std::vector<int64_t> evs;
};

struct H2SrvCtlAck {};

struct H2SrvWorkerDone {
  int64_t sid;
  AlPid<H2WorkerMsg> w;
  bool reuse;
};

struct H2SrvWorkerIdleExit {
  AlPid<H2WorkerMsg> w;
};

struct H2SrvStopConn {};

using H2SrvCoordMsg = std::variant<H2SrvInFrame, H2SrvInErr, H2SrvInEof, H2SrvWriterEv, H2SrvWriterEvs, H2SrvCtlAck, H2SrvWorkerDone, H2SrvWorkerIdleExit, H2SrvStopConn>;

/// Receive credit a coordinator grants its frame reader actor, bounding frames in flight between them
/// so a flood cannot grow the coordinator mailbox without limit.
struct H2RdCredit {
  int64_t n;
};

struct H2RdStop {};

using H2ReaderMsg = std::variant<H2RdCredit, H2RdStop>;

/// Complete server connection coordinator state; active maps a stream ID to a bit set
/// (1 = stream open until its response ends or it is reset, 2 = handler still running). buffered is
/// the total request-body bytes held across live streams (bounded by buf-max), ctl-pending counts
/// control replies handed to the writer but not yet flushed, ctl-recv counts PING/SETTINGS frames
/// received on this connection, and rd-consumed counts frames awaiting a reader credit refill.
/// workers maps each live monitored handler worker to its state (0 idle, sid > 0 running stream sid,
/// -sid still running stream sid after the client reset it, srv-retired-tag stopping), idle lists
/// the pooled idle workers, and wsid maps a running stream to its worker.
struct H2SrvState {
  AlPid<H2WriterCmd> writer;
  AlPid<H2ReaderMsg> reader;
  Hpackctx hpack;
  std::unordered_map<int64_t, H2SrvStream> streams;
  std::unordered_map<int64_t, int64_t> active;
  int64_t cont_sid;
  std::vector<std::string> cont_chunks;
  bool cont_es;
  int64_t conn_win;
  int64_t conn_consumed;
  int64_t last_sid;
  int64_t peer_init_win;
  int64_t peer_max_frame;
  int64_t peer_hdr_tbl;
  bool got_settings;
  int64_t max_body;
  int64_t max_streams;
  int64_t buffered;
  int64_t buf_max;
  int64_t ctl_pending;
  int64_t ctl_recv;
  int64_t rd_consumed;
  std::unordered_map<AlPid<H2WorkerMsg>, int64_t> workers;
  std::vector<AlPid<H2WorkerMsg>> idle;
  std::unordered_map<int64_t, AlPid<H2WorkerMsg>> wsid;
  int64_t streams_opened;
  int64_t rst_recv;
};

[[nodiscard]] inline H2SrvState make_h2srvstate(AlPid<H2WriterCmd> writer, AlPid<H2ReaderMsg> reader, Hpackctx hpack, std::unordered_map<int64_t, H2SrvStream> streams, std::unordered_map<int64_t, int64_t> active, int64_t cont_sid, std::vector<std::string> cont_chunks, bool cont_es, int64_t conn_win, int64_t conn_consumed, int64_t last_sid, int64_t peer_init_win, int64_t peer_max_frame, int64_t peer_hdr_tbl, bool got_settings, int64_t max_body, int64_t max_streams, int64_t buffered, int64_t buf_max, int64_t ctl_pending, int64_t ctl_recv, int64_t rd_consumed, std::unordered_map<AlPid<H2WorkerMsg>, int64_t> workers, std::vector<AlPid<H2WorkerMsg>> idle, std::unordered_map<int64_t, AlPid<H2WorkerMsg>> wsid, int64_t streams_opened, int64_t rst_recv) {
  return H2SrvState{std::move(writer), std::move(reader), std::move(hpack), std::move(streams), std::move(active), std::move(cont_sid), std::move(cont_chunks), std::move(cont_es), std::move(conn_win), std::move(conn_consumed), std::move(last_sid), std::move(peer_init_win), std::move(peer_max_frame), std::move(peer_hdr_tbl), std::move(got_settings), std::move(max_body), std::move(max_streams), std::move(buffered), std::move(buf_max), std::move(ctl_pending), std::move(ctl_recv), std::move(rd_consumed), std::move(workers), std::move(idle), std::move(wsid), std::move(streams_opened), std::move(rst_recv)};
}

/// Messages handled by the server manager / connection tracker actor.
struct H2MgrAccept {
  int64_t cfd;
};

struct H2MgrAccepterDone {};

struct H2MgrConnDone {
  AlPid<H2SrvCoordMsg> cpid;
};

struct H2MgrStop {
  AlPid<AlBox<H2SrvMgrReply>> reply_to;
};

using H2SrvMgrMsg = std::variant<H2MgrAccept, H2MgrAccepterDone, H2MgrConnDone, H2MgrStop>;

/// Reply from the server manager confirming shutdown.
struct H2MgrStopped {
  AlPid<H2SrvMgrMsg> from;
};

/// Stop request for the server accept loop actor.
struct H2AcceptStop {};

using H2AcceptMsg = std::variant<H2AcceptStop>;

/// Result of reading exact byte count from a transport with leftover cursor (rest, off).
struct H2ExactOk {
  std::string data;
  std::string rest;
  int64_t off;
};

struct H2ExactEof {};

using H2ExactRes = std::variant<H2ExactOk, H2ExactEof>;

/// Validated RFC 9113 header block: err is "" when well-formed, status is -1 when absent,
/// and clen is the declared content-length or -1.
struct H2ParsedHeaders {
  std::string err;
  std::string method;
  std::string path;
  std::string scheme;
  std::string authority;
  int64_t status;
  std::unordered_map<std::string, std::string> headers;
  int64_t clen;
};

[[nodiscard]] inline H2ParsedHeaders make_h2parsedheaders(std::string err, std::string method, std::string path, std::string scheme, std::string authority, int64_t status, std::unordered_map<std::string, std::string> headers, int64_t clen) {
  return H2ParsedHeaders{std::move(err), std::move(method), std::move(path), std::move(scheme), std::move(authority), std::move(status), std::move(headers), std::move(clen)};
}

/// Result of reading one full validated frame from a transport with leftover cursor (rest, off).
struct ReadFrameRes {
  AlSym tag;
  std::optional<H2frame> frame;
  int64_t err_code;
  std::string err_detail;
  std::string rest;
  int64_t off;
};

[[nodiscard]] inline ReadFrameRes make_readframeres(AlSym tag, std::optional<H2frame> frame, int64_t err_code, std::string err_detail, std::string rest, int64_t off) {
  return ReadFrameRes{std::move(tag), std::move(frame), std::move(err_code), std::move(err_detail), std::move(rest), std::move(off)};
}

struct H2RespHpCache;
struct H2PendingData;
struct H2OutBuf;
struct H2SrvStream;
struct H2SrvState;
struct H2ParsedHeaders;
struct ReadFrameRes;
[[nodiscard]] H2ParsedHeaders finish_parsed_headers(H2ParsedHeaders ph, int64_t mode, std::unordered_map<std::string, bool> seen);
[[nodiscard]] H2SrvState srv_worker_cancel(H2SrvState ss, int64_t sid);
[[nodiscard]] H2SrvState srv_worker_done(H2SrvState ss, int64_t sid, AlPid<H2WorkerMsg> w, bool reuse);
[[nodiscard]] H2SrvState srv_worker_down(H2SrvState ss, AlPid<H2WorkerMsg> p);

/// Frames a coordinator consumes before granting the reader another batch of credit.
[[nodiscard]] int64_t reader_refill() {
  return int64_t{32};
}

/// Return t when c is an RFC 9110 tchar byte valid in lowercase HTTP/2 field names.
// local
[[nodiscard]] bool lower_tchar_p(int64_t c) {
  return (((c >= int64_t{97}) && (c <= int64_t{122})) ||
    ((c >= int64_t{48}) && (c <= int64_t{57})) ||
    (c == int64_t{45}) ||
    (c == int64_t{95}) ||
    (c == int64_t{46}) ||
    (c == int64_t{33}) ||
    (c == int64_t{35}) ||
    (c == int64_t{36}) ||
    (c == int64_t{37}) ||
    (c == int64_t{38}) ||
    (c == int64_t{39}) ||
    (c == int64_t{42}) ||
    (c == int64_t{43}) ||
    (c == int64_t{94}) ||
    (c == int64_t{96}) ||
    (c == int64_t{124}) ||
    (c == int64_t{126}));
}

/// Return t when c is any RFC 9110 tchar byte (including uppercase ASCII letters for :method).
// local
[[nodiscard]] bool token_byte_p(int64_t c) {
  return (((c >= int64_t{65}) && (c <= int64_t{90})) || lower_tchar_p(c));
}

/// Check field-name bytes from i against strict lowercase RFC 9110 tchar (RFC 9113 Section 8.2.1).
// local
[[nodiscard]] bool hdr_name_ok_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (lower_tchar_p(al_at(s, i))) {
    return hdr_name_ok_loop(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return false;
  }
}

/// Return t when name is a valid lowercase field name, or a pseudo-header with a valid suffix.
// local
[[nodiscard]] bool hdr_name_ok(std::string name) {
  const auto n = al_len(name);
  if (n == int64_t{0}) {
    return false;
  } else if (al_at_c<0>(name) == int64_t{58}) {
    return ((n > int64_t{1}) && hdr_name_ok_loop(name, int64_t{1}, n));
  } else {
    return hdr_name_ok_loop(name, int64_t{0}, n);
  }
}

/// Check field-value bytes from i: HTAB (9), visible ASCII (32..126), or obs-text (>= 128) only.
// local
[[nodiscard]] bool hdr_value_ok_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{9}) || ((c >= int64_t{32}) && (c <= int64_t{126})) || (c >= int64_t{128})) {
      return hdr_value_ok_loop(s, al_fx_add(i, int64_t{1}), n);
    } else {
      return false;
    }
  }
}

/// Return t when s[i..n) consists solely of RFC 9110 token bytes.
// local
[[nodiscard]] bool token_ok_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    return (token_byte_p(al_at(s, i)) && token_ok_loop(s, al_fx_add(i, int64_t{1}), n));
  }
}

/// Return t when s is a non-empty RFC 9110 token (for :method).
// local
[[nodiscard]] bool token_ok(std::string s) {
  return ((al_len(s) > int64_t{0}) && token_ok_loop(s, int64_t{0}, al_len(s)));
}

/// Return t when s[i..n) holds valid RFC 3986 scheme continuation bytes.
// local
[[nodiscard]] bool scheme_tail_ok(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto c = al_at(s, i);
    if (((c >= int64_t{65}) && (c <= int64_t{90})) ||
      ((c >= int64_t{97}) && (c <= int64_t{122})) ||
      ((c >= int64_t{48}) && (c <= int64_t{57})) ||
      (c == int64_t{43}) ||
      (c == int64_t{45}) ||
      (c == int64_t{46})) {
      return scheme_tail_ok(s, al_fx_add(i, int64_t{1}), n);
    } else {
      return false;
    }
  }
}

/// Return t when s is a valid RFC 3986 scheme (ALPHA *( ALPHA / DIGIT / "+" / "-" / "." )).
// local
[[nodiscard]] bool scheme_ok(std::string s) {
  const auto n = al_len(s);
  return ((n > int64_t{0}) &&
    al_truthy([&]() -> AlVal {
      const auto c0 = al_at_c<0>(s);
      return (((c0 >= int64_t{65}) && (c0 <= int64_t{90})) ||
        ((c0 >= int64_t{97}) && (c0 <= int64_t{122})));
    }()) &&
    scheme_tail_ok(s, int64_t{1}, n));
}

/// Return t when s[i..n) contains no SP or HTAB bytes.
// local
[[nodiscard]] bool no_ws_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{32}) || (c == int64_t{9})) {
      return false;
    } else {
      return no_ws_loop(s, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Return t when s is a valid RFC 9113 Section 8.3.1 :authority or Host value (non-empty host[:port]).
// local
[[nodiscard]] bool authority_ok(std::string s) {
  return ((al_len(s) > int64_t{0}) && al_truthy(h1x::valid_host_value_p(s)));
}

/// Return t when validated authority a carries an explicit ":port" suffix (RFC 9113 Section 8.5 CONNECT).
// local
[[nodiscard]] bool has_port_p(std::string a) {
  const auto n = al_len(a);
  if (n == int64_t{0}) {
    return false;
  } else if (al_at_c<0>(a) == int64_t{91}) {
    const auto rb = al_bytes_find_byte(a, int64_t{1}, int64_t{93});
    return ((rb > int64_t{1}) &&
      (al_fx_add(rb, int64_t{2}) < n) &&
      (al_at(a, al_fx_add(rb, int64_t{1})) == int64_t{58}));
  } else {
    return (al_bytes_find_byte(a, int64_t{0}, int64_t{58}) > int64_t{0});
  }
}

/// Return t for message-framing/routing fields forbidden in trailers (RFC 9110 Section 6.5.1).
// local
[[nodiscard]] bool forbidden_trailer_p(std::string k) {
  return (al_equal(k, "content-length") || al_equal(k, "host") || al_equal(k, "te"));
}

/// Case-insensitive ASCII byte equality over equal-length strings a and b from index i.
// local
[[nodiscard]] bool ascii_ci_eq_loop(std::string a, std::string b, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto ca = al_at(a, i);
    const auto cb = al_at(b, i);
    const auto la = al_if(((ca >= int64_t{65}) && (ca <= int64_t{90})), [&]() { return al_fx_add(ca, int64_t{32}); }, [&]() { return ca; });
    const auto lb = al_if(((cb >= int64_t{65}) && (cb <= int64_t{90})), [&]() { return al_fx_add(cb, int64_t{32}); }, [&]() { return cb; });
    if (la == lb) {
      return ascii_ci_eq_loop(a, b, al_fx_add(i, int64_t{1}), n);
    } else {
      return false;
    }
  }
}

/// Return t when a and b match under ASCII case-insensitive equality.
// local
[[nodiscard]] bool ascii_ci_eq(std::string a, std::string b) {
  return ((al_len(a) == al_len(b)) && ascii_ci_eq_loop(a, b, int64_t{0}, al_len(a)));
}

/// Return t when scheme is "http" or "https" (ASCII case-insensitive).
// local
[[nodiscard]] bool http_scheme_p(std::string scheme) {
  return (ascii_ci_eq(scheme, "http") || ascii_ci_eq(scheme, "https"));
}

/// Return t for space or horizontal tab.
// local
[[nodiscard]] bool hdr_ws_p(int64_t c) {
  return ((c == int64_t{32}) || (c == int64_t{9}));
}

/// Return t when a field value has only valid RFC 9110 bytes and no leading or trailing whitespace.
// local
[[nodiscard]] bool hdr_value_ok(std::string v) {
  const auto n = al_len(v);
  if (n == int64_t{0}) {
    return true;
  } else {
    return ((!hdr_ws_p(al_at_c<0>(v))) &&
      (!(hdr_ws_p(al_at(v, al_fx_sub(n, int64_t{1}))))) &&
      hdr_value_ok_loop(v, int64_t{0}, n));
  }
}

/// Return t for connection-specific fields that RFC 9113 Section 8.2.2 forbids in HTTP/2.
// local
[[nodiscard]] bool conn_specific_hdr_p(std::string k) {
  return (al_equal(k, "connection") ||
    al_equal(k, "transfer-encoding") ||
    al_equal(k, "keep-alive") ||
    al_equal(k, "proxy-connection") ||
    al_equal(k, "upgrade"));
}

/// Parse a 3-digit :status value into 100..599, or -1 when malformed.
// local
[[nodiscard]] int64_t parse_status(std::string v) {
  if (!(al_len(v) == int64_t{3})) {
    return int64_t{-1};
  } else {
    const auto n = parse_dec(v);
    if ((n >= int64_t{100}) && (n <= int64_t{599})) {
      return n;
    } else {
      return int64_t{-1};
    }
  }
}

/// Separator for a repeated regular field: cookie joins with "; " (RFC 9113 Section 8.2.3), set-cookie
/// joins with LF (never valid inside a value, so the split is lossless), and others join with ", ".
// local
[[nodiscard]] std::string hdr_join_sep(std::string k) {
  if (al_equal(k, "cookie")) {
    return "; ";
  } else if (al_equal(k, "set-cookie")) {
    return "\n";
  } else {
    return ", ";
  }
}

/// Record one regular field value, newest first, so repeated fields are joined once (linear time).
// local
[[nodiscard]] std::unordered_map<std::string, std::vector<std::string>> hdr_frag_add(std::unordered_map<std::string, std::vector<std::string>> frags, std::string k, std::string v) {
  return al_put(frags, k, al_cons(v, al_if(al_has(frags, k), [&]() { return al_get(frags, k); }, [&]() { return nullptr; })));
}

/// Join each field's collected values once with its separator into the regular header map.
// local
[[nodiscard]] std::unordered_map<std::string, std::string> hdr_join_frags(std::unordered_map<std::string, std::vector<std::string>> frags, std::vector<std::string> keys, std::unordered_map<std::string, std::string> hdrs) {
  if (al_list_empty(keys)) {
    return hdrs;
  } else {
    const auto k = al_head(keys);
    return hdr_join_frags(
      frags,
      al_tail(keys),
      al_put(hdrs, k, al_string_join(al_reverse(al_get(frags, k)), hdr_join_sep(k)))
    );
  }
}

/// Return ph marked malformed with detail.
// local
[[nodiscard]] H2ParsedHeaders ph_fail(H2ParsedHeaders ph, std::string detail) {
  return h2parsedheaders_with_err(ph, detail);
}

/// Record one request pseudo-header, validating its syntax and rejecting unknown names (mode 0 only).
// local
[[nodiscard]] H2ParsedHeaders ph_set_req_pseudo(H2ParsedHeaders ph, std::string k, std::string v) {
  if (al_equal(k, ":method")) {
    if (token_ok(v)) {
      return h2parsedheaders_with_method(ph, v);
    } else {
      return ph_fail(ph, "invalid :method");
    }
  } else if (al_equal(k, ":path")) {
    if ((al_len(v) > int64_t{0}) && no_ws_loop(v, int64_t{0}, al_len(v))) {
      return h2parsedheaders_with_path(ph, v);
    } else {
      return ph_fail(ph, "invalid :path");
    }
  } else if (al_equal(k, ":scheme")) {
    if (scheme_ok(v)) {
      return h2parsedheaders_with_scheme(ph, v);
    } else {
      return ph_fail(ph, "invalid :scheme");
    }
  } else if (al_equal(k, ":authority")) {
    if (authority_ok(v)) {
      return h2parsedheaders_with_authority(ph, v);
    } else {
      return ph_fail(ph, "invalid :authority");
    }
  } else {
    return ph_fail(ph, al_cat("unknown request pseudo-header ", k));
  }
}

/// Record one content-length field, rejecting malformed or conflicting duplicates.
// local
[[nodiscard]] H2ParsedHeaders ph_add_clen(H2ParsedHeaders ph, std::string v) {
  const auto n = parse_dec(v);
  const auto old = ph.clen;
  if (n < int64_t{0}) {
    return ph_fail(ph, "invalid content-length");
  } else if ((old >= int64_t{0}) && (!(old == n))) {
    return ph_fail(ph, "conflicting content-length");
  } else if (old >= int64_t{0}) {
    return ph;
  } else {
    return h2parsedheaders_with_headers(
      h2parsedheaders_with_clen(ph, n),
      al_put(ph.headers, "content-length", v)
    );
  }
}

/// Validate header pairs in order for mode 0 (request), 1 (response), or 2 (trailers).
// local
[[nodiscard]] H2ParsedHeaders parse_hdr_loop(std::vector<std::pair<std::string, std::string>> pairs, int64_t mode, bool seen_reg, std::unordered_map<std::string, bool> seen, H2ParsedHeaders ph, std::unordered_map<std::string, std::vector<std::string>> frags) {
  if (!(al_equal(ph.err, ""))) {
    return ph;
  } else if (al_list_empty(pairs)) {
    return finish_parsed_headers(
      h2parsedheaders_with_headers(ph, hdr_join_frags(frags, al_map_keys(frags), ph.headers)),
      mode,
      seen
    );
  } else {
    const auto k = al_head(al_head(pairs));
    const auto v = al_tail(al_head(pairs));
    const auto rest = al_tail(pairs);
    if (!hdr_name_ok(k)) {
      return ph_fail(ph, "invalid header field name");
    } else if (!hdr_value_ok(v)) {
      return ph_fail(ph, al_cat("invalid header field value for ", k));
    } else if (al_at_c<0>(k) == int64_t{58}) {
      if (seen_reg) {
        return ph_fail(ph, "pseudo-header after regular header");
      } else if (mode == int64_t{2}) {
        return ph_fail(ph, "pseudo-header in trailers");
      } else if (al_has(seen, k)) {
        return ph_fail(ph, al_cat("duplicate pseudo-header ", k));
      } else if (mode == int64_t{1}) {
        if (al_equal(k, ":status")) {
          return parse_hdr_loop(
            rest,
            mode,
            false,
            al_put(seen, k, true),
            h2parsedheaders_with_status(ph, parse_status(v)),
            frags
          );
        } else {
          return ph_fail(ph, al_cat("unknown response pseudo-header ", k));
        }
      } else {
        return parse_hdr_loop(
          rest,
          mode,
          false,
          al_put(seen, k, true),
          ph_set_req_pseudo(ph, k, v),
          frags
        );
      }
    } else if (conn_specific_hdr_p(k)) {
      return ph_fail(ph, al_cat("connection-specific header ", k));
    } else if ((mode == int64_t{2}) && forbidden_trailer_p(k)) {
      return ph_fail(ph, al_cat("forbidden trailer header ", k));
    } else if (al_equal(k, "te")) {
      if ((!(al_equal(v, "trailers"))) || al_has(frags, "te")) {
        return ph_fail(ph, "TE other than single trailers");
      } else {
        return parse_hdr_loop(rest, mode, true, seen, ph, hdr_frag_add(frags, k, v));
      }
    } else if ((mode == int64_t{0}) && al_equal(k, "host")) {
      if (al_has(frags, "host") || (!authority_ok(v))) {
        return ph_fail(ph, "duplicate or invalid host header");
      } else {
        return parse_hdr_loop(rest, mode, true, seen, ph, hdr_frag_add(frags, k, v));
      }
    } else if (al_equal(k, "content-length")) {
      return parse_hdr_loop(rest, mode, true, seen, ph_add_clen(ph, v), frags);
    } else {
      return parse_hdr_loop(rest, mode, true, seen, ph, hdr_frag_add(frags, k, v));
    }
  }
}

/// Apply the required pseudo-header and host/:authority consistency rules once all fields are parsed.
// local
[[nodiscard]] H2ParsedHeaders finish_parsed_headers(H2ParsedHeaders ph, int64_t mode, std::unordered_map<std::string, bool> seen) {
  const auto method = ph.method;
  const auto path = ph.path;
  const auto scheme = ph.scheme;
  const auto auth = ph.authority;
  const auto hdrs = ph.headers;
  const auto host_v = al_if(al_has(hdrs, "host"), [&]() { return al_get(hdrs, "host"); }, [&]() { return ""; });
  if (mode == int64_t{1}) {
    const auto st = ph.status;
    if (st < int64_t{100}) {
      return ph_fail(ph, "missing or invalid :status");
    } else if (st == int64_t{101}) {
      return ph_fail(ph, ":status 101 is not allowed in HTTP/2");
    } else if ((ph.clen >= int64_t{0}) && ((st < int64_t{200}) || (st == int64_t{204}))) {
      return ph_fail(ph, "content-length forbidden on 1xx/204 response");
    } else {
      return ph;
    }
  } else if (mode == int64_t{2}) {
    return ph;
  } else if ((!(al_has(seen, ":method"))) || (al_len(method) == int64_t{0})) {
    return ph_fail(ph, "missing :method");
  } else if (al_has(seen, ":authority") && al_has(hdrs, "host") && (!(ascii_ci_eq(auth, host_v)))) {
    return ph_fail(ph, "conflicting :authority and host");
  } else if (al_equal(method, "CONNECT")) {
    if (al_has(seen, ":scheme") || al_has(seen, ":path") || (!has_port_p(auth))) {
      return ph_fail(ph, "malformed CONNECT request");
    } else {
      return ph;
    }
  } else if ((!(al_has(seen, ":scheme"))) || (!(al_has(seen, ":path")))) {
    return ph_fail(ph, "missing :scheme or :path");
  } else if ((al_len(path) == int64_t{0}) || (al_len(scheme) == int64_t{0})) {
    return ph_fail(ph, "empty :path or :scheme");
  } else if (http_scheme_p(scheme) &&
    (!((al_at_c<0>(path) == int64_t{47}) || (al_equal(method, "OPTIONS") && al_equal(path, "*"))))) {
    return ph_fail(ph, "invalid :path form for http/https");
  } else {
    return ph;
  }
}

/// Validate a decoded header block for mode 0 (request), 1 (response), or 2 (trailers).
[[nodiscard]] H2ParsedHeaders parse_header_block(std::vector<std::pair<std::string, std::string>> pairs, int64_t mode) {
  return parse_hdr_loop(
    pairs,
    mode,
    false,
    {},
    make_h2parsedheaders("", "", "", "", "", int64_t{-1}, AlMap{}, int64_t{-1}),
    {}
  );
}

/// Split s on LF bytes from i into a reversed list of pieces.
// local
[[nodiscard]] std::vector<std::string> split_lf_loop(std::string s, int64_t i, int64_t start, int64_t n, std::vector<std::string> acc) {
  if (i >= n) {
    return al_cons(al_sub(s, start, n), acc);
  } else if (al_at(s, i) == int64_t{10}) {
    return split_lf_loop(
      s,
      al_fx_add(i, int64_t{1}),
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_sub(s, start, i), acc)
    );
  } else {
    return split_lf_loop(s, al_fx_add(i, int64_t{1}), start, n, acc);
  }
}

/// Append (name . value) pairs for each valid value piece onto acc (reversed order).
// local
[[nodiscard]] std::vector<std::pair<std::string, std::string>> push_hdr_values(std::string name, std::vector<std::string> vals, std::vector<std::pair<std::string, std::string>> acc) {
  if (al_list_empty(vals)) {
    return acc;
  } else {
    return push_hdr_values(
      name,
      al_tail(vals),
      al_if(hdr_value_ok(al_head(vals)), [&]() { return al_cons(al_cons(name, al_head(vals)), acc); }, [&]() { return acc; })
    );
  }
}

/// Convert a regular header map into lowercased HPACK (name . value) pairs: connection-specific,
/// pseudo, and malformed names are dropped, set-cookie is split on LF into separate fields, and
/// values containing NUL/CR/LF are dropped so handlers can never inject header lines.
[[nodiscard]] std::vector<std::pair<std::string, std::string>> map_to_header_pairs(std::unordered_map<std::string, std::string> m, std::vector<std::string> keys, std::vector<std::pair<std::string, std::string>> acc) {
  if (al_list_empty(keys)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(keys);
    const auto kl = al_string_downcase(k);
    const auto v = al_get(m, k);
    if ((!hdr_name_ok(kl)) ||
      (al_at_c<0>(kl) == int64_t{58}) ||
      conn_specific_hdr_p(kl) ||
      (al_equal(kl, "te") && (!(al_equal(v, "trailers"))))) {
      return map_to_header_pairs(m, al_tail(keys), acc);
    } else if (al_equal(kl, "set-cookie")) {
      return map_to_header_pairs(
        m,
        al_tail(keys),
        push_hdr_values(
          kl,
          al_reverse(split_lf_loop(v, int64_t{0}, int64_t{0}, al_len(v), {})),
          acc
        )
      );
    } else {
      return map_to_header_pairs(
        m,
        al_tail(keys),
        push_hdr_values(kl, std::vector<std::string>{v}, acc)
      );
    }
  }
}

/// Remove all pending outbound DATA entries belonging to stream sid.
[[nodiscard]] std::vector<H2PendingData> drop_pending_stream(std::vector<H2PendingData> xs, int64_t sid, std::vector<H2PendingData> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(xs);
    if (p.sid == sid) {
      return drop_pending_stream(al_tail(xs), sid, acc);
    } else {
      return drop_pending_stream(al_tail(xs), sid, al_cons(p, acc));
    }
  }
}

/// Adjust every open per-stream send window by delta when peer SETTINGS_INITIAL_WINDOW_SIZE changes.
[[nodiscard]] std::unordered_map<int64_t, int64_t> adjust_stream_wins(std::unordered_map<int64_t, int64_t> swins, std::vector<int64_t> ks, int64_t delta) {
  if (al_list_empty(ks)) {
    return swins;
  } else {
    const auto sid = al_head(ks);
    return adjust_stream_wins(
      al_put(swins, sid, al_fx_add(al_get(swins, sid), delta)),
      al_tail(ks),
      delta
    );
  }
}

/// Return t when any stream send window exceeds the 2^31 - 1 maximum (RFC 9113 Section 6.9.2).
[[nodiscard]] bool stream_wins_overflow_p(std::unordered_map<int64_t, int64_t> swins, std::vector<int64_t> ks) {
  if (al_list_empty(ks)) {
    return false;
  } else if (al_get(swins, al_head(ks)) > int64_t{2147483647}) {
    return true;
  } else {
    return stream_wins_overflow_p(swins, al_tail(ks));
  }
}

/// Reply to an optional shutdown waiter.
// effects: !actors
[[nodiscard]] bool writer_ack(std::optional<AlPid<H2WriterAck>> reply_to) {
  if (!al_is_null(reply_to)) {
    (void)(al_send(reply_to, H2WDone{al_self()}));
  }
  return true;
}

/// Reply with confirmed GOAWAY flush and transport close status to an optional waiter.
// effects: !actors
[[nodiscard]] bool writer_ack_close(std::optional<AlPid<H2WriterAck>> reply_to, bool ok) {
  if (!al_is_null(reply_to)) {
    (void)(al_send(reply_to, H2WCloseResult{al_self(), ok}));
  }
  return true;
}

/// Fresh empty writer output batch.
[[nodiscard]] H2OutBuf outbuf_new() {
  return make_h2outbuf(nullptr, int64_t{0}, int64_t{0}, nullptr);
}

/// Append one encoded frame to the batch, keeping wire order.
[[nodiscard]] H2OutBuf outbuf_push(H2OutBuf ob, std::string wire) {
  return make_h2outbuf(
    al_cons(wire, ob.chunks),
    al_fx_add(ob.bytes, al_len(wire)),
    al_fx_add(ob.frames, int64_t{1}),
    ob.evs
  );
}

/// Defer one coordinator event until the bytes buffered so far have been flushed.
[[nodiscard]] H2OutBuf outbuf_defer(H2OutBuf ob, int64_t ev) {
  return h2outbuf_with_evs(ob, al_cons(ev, ob.evs));
}

/// Drop the buffered bytes (the transport failed) while keeping the deferred events to deliver.
[[nodiscard]] H2OutBuf outbuf_drop_bytes(H2OutBuf ob) {
  return make_h2outbuf(nullptr, int64_t{0}, int64_t{0}, ob.evs);
}

/// Concatenate the batch into the single byte string handed to one transport write.
[[nodiscard]] std::string outbuf_wire(H2OutBuf ob) {
  const auto cs = ob.chunks;
  if ((!al_is_null(cs)) && al_is_null(al_tail(cs))) {
    return al_head(cs);
  } else {
    return al_bytes_concat(al_reverse(cs));
  }
}

/// Return t when n more bytes still fit the batch cap (an empty batch always accepts a frame).
[[nodiscard]] bool outbuf_fits_p(H2OutBuf ob, int64_t n, int64_t cap) {
  const auto cur = ob.bytes;
  return ((cur == int64_t{0}) || ((n >= int64_t{0}) && (cur <= cap) && (n <= al_fx_sub(cap, cur))));
}

/// Return t when the batch reached its byte cap or 64 frames and must be flushed now.
[[nodiscard]] bool outbuf_full_p(H2OutBuf ob, int64_t cap) {
  return ((ob.bytes >= cap) || (ob.frames >= int64_t{64}));
}

/// Largest DATA payload to encode next: fill the rest of the batch when the remaining body fits or at
/// least 1 KiB of room is left (so a TLS record is never split into a full record plus a 9-byte tail),
/// otherwise size a fresh cap-sized frame that flushes the batch first.
[[nodiscard]] int64_t outbuf_data_limit(H2OutBuf ob, int64_t cap, int64_t rem) {
  const auto fill = al_fx_sub(al_fx_sub(cap, ob.bytes), int64_t{9});
  if ((fill >= rem) || (fill >= int64_t{1024})) {
    return fill;
  } else {
    return al_fx_sub(cap, int64_t{9});
  }
}

/// Return t when nothing is buffered and no event awaits a flush.
[[nodiscard]] bool outbuf_idle_p(H2OutBuf ob) {
  return (al_is_null(ob.chunks) && al_is_null(ob.evs));
}

/// Block until the coordinator grants more read credit, returning -1 once it tells this reader to
/// stop. Every coordinator exit path sends that stop, so a parked reader never outlives its
/// connection; the timeout is only a last resort for a coordinator that died without one.
// effects: !actors
[[nodiscard]] int64_t reader_await_credit(int64_t credits) {
  if (credits > int64_t{0}) {
    return credits;
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{30000}); // recv-match
    if (al_is_null(xar_msg)) {
      return int64_t{1};
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<H2RdCredit>(xar_m)) {
        const auto n = xar_v->n;
        return al_fx_add(credits, n);
      }
      if (const auto* xar_v = al_get_if<H2RdStop>(xar_m)) {
        (void)xar_v;
        return int64_t{-1};
      }
      return {};
    }
  }
}

/// Sum the byte lengths of a list of header block fragments.
// local
[[nodiscard]] int64_t chunks_total_len(std::vector<std::string> xs, int64_t acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return chunks_total_len(al_tail(xs), al_fx_add(acc, al_len(al_head(xs))));
  }
}

/// Return t when an accumulating HEADERS+CONTINUATION block exceeds 64 frames or 256 KiB, the
/// bound that stops CONTINUATION floods from growing memory without limit.
[[nodiscard]] bool header_block_too_big(std::vector<std::string> chunks) {
  return ((al_len(chunks) > int64_t{64}) || (chunks_total_len(chunks, int64_t{0}) > int64_t{262144}));
}

/// Set bit in the active-stream bit set for sid.
[[nodiscard]] std::unordered_map<int64_t, int64_t> active_set(std::unordered_map<int64_t, int64_t> act, int64_t sid, int64_t bit) {
  return al_put(act, sid, (al_map_get_or(act, sid, int64_t{0}) | bit));
}

/// Clear bit for sid, dropping the entry once neither the stream nor its handler is live.
[[nodiscard]] std::unordered_map<int64_t, int64_t> active_clear(std::unordered_map<int64_t, int64_t> act, int64_t sid, int64_t bit) {
  if (!(al_has(act, sid))) {
    return act;
  } else {
    const auto nv = (al_get(act, sid) & al_fx_sub(int64_t{3}, bit));
    if (nv == int64_t{0}) {
      return al_del(act, sid);
    } else {
      return al_put(act, sid, nv);
    }
  }
}

/// Return t when sid names a stream the client has not opened yet (or an even server-push ID).
[[nodiscard]] bool srv_idle_p(H2SrvState ss, int64_t sid) {
  return (((sid & int64_t{1}) == int64_t{0}) || (sid > ss.last_sid));
}

/// Tell this connection's reader to exit, so a reader parked on credit never outlives its
/// coordinator. Harmless when the reader already exited: a send to a dead actor is dropped.
// effects: !actors
[[nodiscard]] bool srv_wake_reader(H2SrvState ss) {
  (void)(al_send(ss.reader, H2RdStop{}));
  return true;
}

/// Send a connection error GOAWAY and end the coordinator (nil result).
// effects: !actors
[[nodiscard]] std::optional<H2SrvState> srv_goaway(H2SrvState ss, int64_t code, std::string detail) {
  (void)(al_send(ss.writer, H2WGoAwayAndClose{ss.last_sid, code, detail, std::nullopt}));
  (void)(srv_wake_reader(ss));
  return std::nullopt;
}

/// Drop stream sid's receive state, returning its buffered request-body bytes to the connection budget.
[[nodiscard]] H2SrvState srv_drop_stream(H2SrvState ss, int64_t sid) {
  const auto streams = ss.streams;
  if (!(al_has(streams, sid))) {
    return ss;
  } else {
    return h2srvstate_with_streams(
      h2srvstate_with_buffered(
        ss,
        fx_max(int64_t{0}, al_fx_sub(ss.buffered, (al_get(streams, sid)).recv_bytes))
      ),
      al_del(streams, sid)
    );
  }
}

/// Discard incoming frames, keeping the reader credited, until deadline-ns. A socket closed while the
/// peer still has frames in flight is reset, which would discard the GOAWAY the peer must read, so a
/// flooding peer is drained briefly (and its frames thrown away) before the connection goes down.
// local
// effects: (!io !actors)
[[nodiscard]] bool srv_linger_drain(H2SrvState ss, int64_t deadline_ns) {
  const auto rem = al_fx_div(al_fx_sub(deadline_ns, al_sys_time_ns()), int64_t{1000000});
  if (rem <= int64_t{0}) {
    return true;
  } else {
    const auto xar_msg = al_recv_timeout(rem); // recv-match
    if (al_is_null(xar_msg)) {
      return true;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<H2SrvInFrame>(xar_m)) {
        [[maybe_unused]] const auto _f = xar_v->frame;
        (void)(al_send(ss.reader, H2RdCredit{int64_t{1}}));
        return srv_linger_drain(ss, deadline_ns);
      }
      if (const auto* xar_v = al_get_if<H2SrvInEof>(xar_m)) {
        (void)xar_v;
        return true;
      }
      if (const auto* xar_v = al_get_if<H2SrvInErr>(xar_m)) {
        [[maybe_unused]] const auto _code = xar_v->code;
        [[maybe_unused]] const auto _detail = xar_v->detail;
        return true;
      }
      return false;
    }
  }
}

/// Answer an excessive-load peer with GOAWAY ENHANCE_YOUR_CALM, let it drain for a grace period so it
/// actually receives that frame, then close. Ends the coordinator (nil result).
// local
// effects: (!io !actors)
[[nodiscard]] std::optional<H2SrvState> srv_goaway_calm(H2SrvState ss, std::string detail) {
  (void)(al_send(ss.writer, H2WGoAway{ss.last_sid, int64_t{11}, detail}));
  (void)(srv_linger_drain(ss, al_fx_add(al_sys_time_ns(), int64_t{300000000})));
  (void)(al_send(ss.writer, H2WStop{std::nullopt}));
  (void)(srv_wake_reader(ss));
  return std::nullopt;
}

/// Reserve credit for one control reply (PING ACK / SETTINGS ACK): past acr-h2-max-pending-ctl
/// replies the writer has not flushed, or acr-h2-max-ctl-frames control frames on this connection,
/// the peer is generating excessive load, so answer GOAWAY ENHANCE_YOUR_CALM (0x0b) and end the
/// connection instead of queueing replies without bound.
// local
// effects: (!io !actors)
[[nodiscard]] std::optional<H2SrvState> srv_ctl_reserve(H2SrvState ss) {
  const auto nrecv = al_fx_add(ss.ctl_recv, int64_t{1});
  if ((ss.ctl_pending >= acr_h2_max_pending_ctl()) || (nrecv > acr_h2_max_ctl_frames())) {
    return srv_goaway_calm(ss, "control frame flood");
  } else {
    return h2srvstate_with_ctl_recv(
      h2srvstate_with_ctl_pending(ss, al_fx_add(ss.ctl_pending, int64_t{1})),
      nrecv
    );
  }
}

/// Queue one reserved control reply for the writer.
// local
// effects: !actors
[[nodiscard]] H2SrvState srv_ctl_emit(H2SrvState ss, std::string wire) {
  (void)(al_send(ss.writer, H2WSendCtl{wire}));
  return ss;
}

/// Reserve credit for one control reply and queue it.
// effects: (!io !actors)
[[nodiscard]] std::optional<H2SrvState> srv_send_ctl(H2SrvState ss, std::string wire) {
  const auto res = srv_ctl_reserve(ss);
  if (al_is_null(res)) {
    return std::nullopt;
  } else {
    return srv_ctl_emit((*res), wire);
  }
}

/// Count one consumed frame and refill the reader's credit window in batches, bounding how far the
/// reader may run ahead of this coordinator.
// effects: !actors
[[nodiscard]] H2SrvState srv_grant_credit(H2SrvState ss) {
  const auto n = al_fx_add(ss.rd_consumed, int64_t{1});
  if (n < reader_refill()) {
    return h2srvstate_with_rd_consumed(ss, n);
  } else {
    (void)(al_send(ss.reader, H2RdCredit{n}));
    return h2srvstate_with_rd_consumed(ss, int64_t{0});
  }
}

/// Reset stream sid with err-code and drop its receive state and open bit.
// effects: !actors
[[nodiscard]] H2SrvState srv_reset_stream(H2SrvState ss, int64_t sid, int64_t err_code) {
  (void)(al_send(ss.writer, H2WCancelAndReset{sid, err_code}));
  return h2srvstate_with_active(
    srv_drop_stream(ss, sid),
    active_clear(ss.active, sid, int64_t{1})
  );
}

/// True when cumulative client/server stream resets exceed the rapid-reset budget (streams-opened/2 + 1000).
// local
[[nodiscard]] bool srv_rst_flooded_p(H2SrvState ss) {
  return (ss.rst_recv > al_fx_add(al_shr(ss.streams_opened, int64_t{1}), int64_t{1000}));
}

/// Account for one client-triggered or server-emitted error RST_STREAM (CVE-2023-44487 / CVE-2025-8671);
/// terminates with GOAWAY(ENHANCE_YOUR_CALM) once the rapid-reset budget is exceeded.
// local
// effects: (!io !actors)
[[nodiscard]] std::optional<H2SrvState> srv_count_rst(H2SrvState ss) {
  const auto ss1 = h2srvstate_with_rst_recv(ss, al_fx_add(ss.rst_recv, int64_t{1}));
  if (srv_rst_flooded_p(ss1)) {
    return srv_goaway_calm(ss, "rapid reset flood");
  } else {
    return ss1;
  }
}

/// Reset stream sid with err-code and enforce the rapid-reset / MadeYouReset flood cap.
// effects: (!io !actors)
[[nodiscard]] std::optional<H2SrvState> srv_reset_stream_checked(H2SrvState ss, int64_t sid, int64_t err_code) {
  [[maybe_unused]] const auto _x_xar_t18_tmp502 = srv_count_rst(ss);
  if (al_is_null(_x_xar_t18_tmp502)) {
    return std::nullopt;
  } else {
    const auto ss1 = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp502);
    return srv_reset_stream(ss1, sid, err_code);
  }
}

/// Check whether writer-triggered stream resets (e.g. WINDOW_UPDATE overflow) pushed past the flood cap.
// effects: (!io !actors)
[[nodiscard]] std::optional<H2SrvState> srv_check_writer_flood(H2SrvState ss) {
  if (srv_rst_flooded_p(ss)) {
    return srv_goaway_calm(ss, "rapid reset flood");
  } else {
    return ss;
  }
}

/// Apply a writer lifecycle event: the stream is no longer open (kind 1 also drops receive state and counts reset).
// effects: !actors
[[nodiscard]] H2SrvState srv_apply_writer_ev(H2SrvState ss, int64_t sid, int64_t kind) {
  const auto ss1 = h2srvstate_with_active(ss, active_clear(ss.active, sid, int64_t{1}));
  if (kind == int64_t{1}) {
    return h2srvstate_with_rst_recv(srv_drop_stream(ss1, sid), al_fx_add(ss1.rst_recv, int64_t{1}));
  } else {
    return ss1;
  }
}

/// Apply a batch of deferred writer events (control acks and stream completions/resets) in wire order.
// effects: !actors
[[nodiscard]] H2SrvState srv_apply_writer_evs(H2SrvState ss, std::vector<int64_t> evs) {
  if (al_list_empty(evs)) {
    return ss;
  } else {
    const auto ev = al_head(evs);
    if (ev < int64_t{0}) {
      return srv_apply_writer_evs(
        h2srvstate_with_ctl_pending(
          ss,
          fx_max(int64_t{0}, al_fx_sub(ss.ctl_pending, int64_t{1}))
        ),
        al_tail(evs)
      );
    } else {
      return srv_apply_writer_evs(
        srv_apply_writer_ev(ss, al_fx_div(ev, int64_t{2}), (ev & int64_t{1})),
        al_tail(evs)
      );
    }
  }
}

/// At the concurrency limit, absorb already-sent writer/handler completion events for up to ms so
/// a stream whose END_STREAM was just written is not miscounted (the peer may legally reuse its slot).
// effects: !actors
[[nodiscard]] H2SrvState srv_await_slot(H2SrvState ss, int64_t ms) {
  if ((al_len(ss.active) < ss.max_streams) || (ms <= int64_t{0})) {
    return ss;
  } else {
    const auto xar_msg = al_recv_timeout(ms); // recv-match
    if (al_is_null(xar_msg)) {
      return ss;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<H2SrvWriterEv>(xar_m)) {
        const auto sid = xar_v->sid;
        const auto kind = xar_v->kind;
        return srv_await_slot(srv_apply_writer_ev(ss, sid, kind), ms);
      }
      if (const auto* xar_v = al_get_if<H2SrvWriterEvs>(xar_m)) {
        const auto evs = xar_v->evs;
        return srv_await_slot(srv_apply_writer_evs(ss, evs), ms);
      }
      if (const auto* xar_v = al_get_if<H2SrvWorkerDone>(xar_m)) {
        const auto sid = xar_v->sid;
        const auto w = xar_v->w;
        const auto reuse = xar_v->reuse;
        return srv_await_slot(srv_worker_done(ss, sid, w, al_truthy(reuse)), ms);
      }
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        if (al_has(ss.workers, p)) {
          return srv_await_slot(srv_worker_down(ss, p), ms);
        }
      }
      return {};
    }
  }
}

/// Clear any pending CONTINUATION accumulation.
[[nodiscard]] H2SrvState srv_clear_cont(H2SrvState ss) {
  return h2srvstate_with_cont_es(
    h2srvstate_with_cont_chunks(h2srvstate_with_cont_sid(ss, int64_t{0}), nullptr),
    nullptr
  );
}

/// Record a newly opened client stream for CVE-2023-44487 rapid-reset rate accounting.
[[nodiscard]] H2SrvState srv_note_open(H2SrvState ss) {
  return h2srvstate_with_streams_opened(ss, al_fx_add(ss.streams_opened, int64_t{1}));
}

/// Handle a client RST_STREAM on non-idle sid; terminate with GOAWAY(ENHANCE_YOUR_CALM) on rapid-reset floods
/// (allows up to streams-opened/2 + 1000 resets per connection, matching H7 burst headroom while stopping CVE-2023-44487).
// effects: (!io !actors)
[[nodiscard]] std::optional<H2SrvState> srv_on_rst(H2SrvState ss, int64_t sid) {
  [[maybe_unused]] const auto _x_xar_t18_tmp502 = srv_count_rst(ss);
  if (al_is_null(_x_xar_t18_tmp502)) {
    return std::nullopt;
  } else {
    const auto ss1 = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp502);
    (void)(al_send(ss1.writer, H2WCancelStream{sid}));
    return srv_worker_cancel(
      h2srvstate_with_active(
        srv_drop_stream(ss1, sid),
        active_clear(ss1.active, sid, int64_t{1})
      ),
      sid
    );
  }
}

/// Handle a non-ACK SETTINGS frame from the client.
// effects: (!io !actors)
[[nodiscard]] std::optional<H2SrvState> srv_on_settings(H2SrvState ss, std::string payload) {
  const auto ht0 = ss.peer_hdr_tbl;
  const auto iw0 = ss.peer_init_win;
  const auto sv = parse_settings_for_role(
    payload,
    int64_t{0},
    al_len(payload),
    make_h2settingsvals(true, int64_t{0}, ht0, iw0, ss.peer_max_frame, int64_t{0}, ht0, iw0),
    nullptr
  );
  if (!al_truthy(h2settingsvals_ok(sv))) {
    return srv_goaway(ss, h2settingsvals_err_code(sv), "invalid SETTINGS");
  } else {
    const auto acked = srv_ctl_reserve(ss);
    if (al_is_null(acked)) {
      return std::nullopt;
    } else {
      const auto writer = acked.writer;
      (void)(al_send(writer, H2WPeerSettings{h2settingsvals_max_frame(sv), h2settingsvals_init_win(sv), h2settingsvals_hdr_tbl(sv), h2settingsvals_min_hdr_tbl(sv), h2settingsvals_peak_init_win(sv)}));
      (void)(srv_ctl_emit((*acked), acr_h2_frame_settings_ack()));
      return h2srvstate_with_got_settings(
        h2srvstate_with_peer_hdr_tbl(
          h2srvstate_with_peer_init_win(
            h2srvstate_with_peer_max_frame(acked, h2settingsvals_max_frame(sv)),
            h2settingsvals_init_win(sv)
          ),
          h2settingsvals_hdr_tbl(sv)
        ),
        true
      );
    }
  }
}

/// Notify all active server connection coordinators to stop gracefully.
// effects: !actors
[[nodiscard]] bool stop_all_srv_conns(std::vector<AlPid<H2SrvCoordMsg>> conns) {
  if (al_list_empty(conns)) {
    return true;
  } else {
    (void)(al_send(al_head(conns), H2SrvStopConn{}));
    return stop_all_srv_conns(al_tail(conns));
  }
}

/// After asking the accepter to stop, close every descriptor it still hands over until it confirms exit.
// effects: (!io !actors)
[[nodiscard]] bool h2_srv_mgr_drain() {
  const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
  if (al_is_null(xar_msg)) {
    return false;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<H2MgrAccept>(xar_m)) {
      const auto cfd = xar_v->cfd;
      (void)(net::acr_tcp_close(cfd));
      return h2_srv_mgr_drain();
    }
    if (const auto* xar_v = al_get_if<H2MgrAccepterDone>(xar_m)) {
      (void)xar_v;
      return true;
    }
    return false;
  }
}

/// TCP accept loop forwarding accepted fds to the manager; the stop request is checked before every
/// accept, and the manager is told when the loop has exited.
// effects: (!io !actors)
[[nodiscard]] AlSym h2_accept_loop(int64_t lfd, AlPid<H2SrvMgrMsg> mgr) {
  const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
  if (al_is_null(xar_msg)) {
    const auto cfd = net::acr_tcp_accept_opt(lfd, int64_t{200});
    if (!al_is_null(cfd)) {
      (void)(al_send(mgr, H2MgrAccept{cfd}));
    }
    return h2_accept_loop(lfd, mgr);
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<H2AcceptStop>(xar_m)) {
      (void)xar_v;
      (void)(al_send(mgr, H2MgrAccepterDone{}));
      return al_sym("stopped");
    }
    return {};
  }
}

/// Worker state of a worker told to stop (pool full or idle retirement) whose down notice is pending.
// local
[[nodiscard]] int64_t srv_retired_tag() {
  return int64_t{-1152921504606846976LL};
}

/// Idle workers a connection keeps for reuse: at most 32 and never more than max-streams.
[[nodiscard]] int64_t srv_pool_cap(H2SrvState ss) {
  return fx_min(int64_t{32}, ss.max_streams);
}

/// Largest request or response body (bytes) a job may carry and still return its worker to the pool. An idle
/// pooled worker keeps its whole heap until it next runs, so a larger body would stay resident for up to its
/// minute of idleness on each of up to 32 idle workers per connection; such a worker is retired instead.
// local
[[nodiscard]] int64_t srv_reuse_max_body() {
  return int64_t{65535};
}

/// True when neither the request body nor the response body of a finished job exceeds srv-reuse-max-body,
/// so its worker may be pooled.
[[nodiscard]] bool srv_small_job_p(std::string req_body, std::string resp_body) {
  return ((al_len(req_body) <= srv_reuse_max_body()) && (al_len(resp_body) <= srv_reuse_max_body()));
}

/// Most recently pooled idle worker, or nil when none is idle (the caller then spawns a fresh one).
[[nodiscard]] std::optional<AlPid<H2WorkerMsg>> srv_worker_take(H2SrvState ss) {
  const auto idle = ss.idle;
  if (al_is_null(idle)) {
    return std::nullopt;
  } else {
    return al_head(idle);
  }
}

/// Record worker w (the pooled head or a freshly spawned one) as running stream sid.
[[nodiscard]] H2SrvState srv_worker_assign(H2SrvState ss, AlPid<H2WorkerMsg> w, int64_t sid) {
  const auto idle = ss.idle;
  return h2srvstate_with_wsid(
    h2srvstate_with_workers(
      h2srvstate_with_idle(
        ss,
        al_if(((!al_is_null(idle)) && al_equal(al_head(idle), w)), [&]() { return al_tail(idle); }, [&]() { return idle; })
      ),
      al_put(ss.workers, w, sid)
    ),
    al_put(ss.wsid, sid, w)
  );
}

/// After a client reset of stream sid, mark its running worker cancelled. As before pooling, the handler
/// runs to completion and keeps its slot (the writer drops its response), but the worker is never reused.
[[nodiscard]] H2SrvState srv_worker_cancel(H2SrvState ss, int64_t sid) {
  const auto m = ss.wsid;
  if (!(al_has(m, sid))) {
    return ss;
  } else {
    return h2srvstate_with_wsid(
      h2srvstate_with_workers(
        ss,
        al_put(ss.workers, al_get(m, sid), al_fx_sub(int64_t{0}, sid))
      ),
      al_del(m, sid)
    );
  }
}

/// Tell worker w to exit, keeping it tracked until its down notice arrives.
// local
// effects: !actors
[[nodiscard]] H2SrvState srv_retire_worker(H2SrvState ss, AlPid<H2WorkerMsg> w) {
  (void)(al_send(w, H2WkStop{}));
  return h2srvstate_with_workers(ss, al_put(ss.workers, w, srv_retired_tag()));
}

/// Remove pid p from a worker list.
// local
[[nodiscard]] std::vector<AlPid<H2WorkerMsg>> remove_pid(std::vector<AlPid<H2WorkerMsg>> xs, AlPid<H2WorkerMsg> p, std::vector<AlPid<H2WorkerMsg>> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(xs), p)) {
    return remove_pid(al_tail(xs), p, acc);
  } else {
    return remove_pid(al_tail(xs), p, al_cons(al_head(xs), acc));
  }
}

/// A worker finished stream sid cleanly (response queueing follows on the writer): release the handler
/// bit (bit 1 remains held until writer completion) and pool the worker, or stop it past the pool bound,
/// when the stream was reset, or when the job carried a large body (reuse nil).
// effects: !actors
[[nodiscard]] H2SrvState srv_worker_done(H2SrvState ss, int64_t sid, AlPid<H2WorkerMsg> w, bool reuse) {
  const auto workers = ss.workers;
  const auto st = al_map_get_or(workers, w, int64_t{0});
  if (!((st == sid) || (st == al_fx_sub(int64_t{0}, sid)))) {
    return ss;
  } else {
    const auto ss1 = h2srvstate_with_wsid(
      h2srvstate_with_active(ss, active_clear(ss.active, sid, int64_t{2})),
      al_del(ss.wsid, sid)
    );
    if (reuse && (st == sid) && (al_len(ss1.idle) < srv_pool_cap(ss1))) {
      (void)(al_send(w, H2WkPooled{}));
      return h2srvstate_with_idle(
        h2srvstate_with_workers(ss1, al_put(workers, w, int64_t{0})),
        al_cons(w, ss1.idle)
      );
    } else {
      return srv_retire_worker(ss1, w);
    }
  }
}

/// A monitored worker exited. One still running a stream crashed, so that stream is reset with INTERNAL_ERROR
/// (when still open) and both its open and handler bits are cleared (the writer reports no end for a reset);
/// a cancelled one releases the handler slot of its reset stream; an idle one leaves the pool.
// effects: !actors
[[nodiscard]] H2SrvState srv_worker_down(H2SrvState ss, AlPid<H2WorkerMsg> p) {
  const auto st = al_get(ss.workers, p);
  const auto ss1 = h2srvstate_with_workers(ss, al_del(ss.workers, p));
  if (st == srv_retired_tag()) {
    return ss1;
  } else if (st == int64_t{0}) {
    return h2srvstate_with_idle(ss1, remove_pid(ss1.idle, p, {}));
  } else if (st > int64_t{0}) {
    (void)(al_send(ss1.writer, H2WResetIfOpen{st, int64_t{2}}));
    return h2srvstate_with_wsid(
      h2srvstate_with_active(ss1, active_clear(ss1.active, st, int64_t{3})),
      al_del(ss1.wsid, st)
    );
  } else {
    return h2srvstate_with_active(
      ss1,
      active_clear(ss1.active, al_fx_sub(int64_t{0}, st), int64_t{2})
    );
  }
}

/// An idle worker asked to retire after a long idle spell: stop it while it is still idle (a job
/// already sent to it wins, and the worker serves that job instead).
// effects: !actors
[[nodiscard]] H2SrvState srv_worker_idle_exit(H2SrvState ss, AlPid<H2WorkerMsg> w) {
  const auto workers = ss.workers;
  if (al_has(workers, w) && (al_get(workers, w) == int64_t{0})) {
    return srv_retire_worker(h2srvstate_with_idle(ss, remove_pid(ss.idle, w, {})), w);
  } else {
    return ss;
  }
}

/// After reporting a finished job, wait for the coordinator's verdict: t once pooled, nil to exit (told to
/// stop, coordinator gone, or no verdict by deadline-ns because the coordinator loop ended while the handler
/// swallowed its stop). Stray messages, such as a handler's leftovers, are dropped so no job inherits them.
/// rem-ms is the wait left until deadline-ns, which the caller derives on entry, so stray messages never
/// extend the deadline.
// effects: (!io !actors)
[[nodiscard]] bool srv_worker_verdict(AlPid<H2SrvCoordMsg> coord, int64_t deadline_ns, int64_t rem_ms) {
  if (rem_ms <= int64_t{0}) {
    return false;
  } else {
    const auto xar_msg = al_recv_timeout(rem_ms); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<H2WkPooled>(xar_m)) {
        (void)xar_v;
        return true;
      }
      if (const auto* xar_v = al_get_if<H2WkStop>(xar_m)) {
        (void)xar_v;
        return false;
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
      return srv_worker_verdict(
        coord,
        deadline_ns,
        al_fx_div(al_fx_sub(deadline_ns, al_sys_time_ns()), int64_t{1000000})
      );
    }
  }
}

/// Send a stop to each worker in ws.
// local
// effects: !actors
[[nodiscard]] bool stop_worker_list(std::vector<AlPid<H2WorkerMsg>> ws) {
  if (al_list_empty(ws)) {
    return true;
  } else {
    (void)(al_send(al_head(ws), H2WkStop{}));
    return stop_worker_list(al_tail(ws));
  }
}

/// Tell every live worker to exit as the connection ends: idle ones exit at once and running ones as soon
/// as their handler returns (the closed writer drops their responses).
// effects: !actors
[[nodiscard]] bool srv_stop_workers(H2SrvState ss) {
  return stop_worker_list(al_map_keys(ss.workers));
}

/// Encode response status + headers with a single-slot HPACK cache (reused when status, headers and HpackCtx match).
/// Returns #(hblock new-hpack new-rcache).
[[nodiscard]] std::tuple<std::string, Hpackctx, std::optional<H2RespHpCache>> resp_hpack_encode(Hpackctx hp, std::optional<H2RespHpCache> rc, int64_t st, std::unordered_map<std::string, std::string> headers) {
  if ((!al_is_null(rc)) &&
    (rc.st == st) &&
    al_eq(rc.hp, hp) &&
    (al_len(headers) == al_len(rc.hdrs)) &&
    al_equal(rc.hdrs, headers)) {
    return std::make_tuple(rc.blk, hp, rc);
  } else {
    const auto sts = al_if((st == int64_t{200}), [&]() { return "200"; }, [&]() { return al_str(st); });
    const auto reg = map_to_header_pairs(headers, al_map_keys(headers), {});
    const auto enc = acr_h2_hpack_encode(hp, al_cons(al_cons(":status", sts), reg), true);
    const auto hp1 = al_tail(enc);
    return std::make_tuple(
      al_head(enc),
      hp1,
      al_if(al_eq(hp1, hp), [&]() { return make_h2resphpcache(st, headers, hp1, al_head(enc)); }, [&]() { return rc; })
    );
  }
}

/// Fields of the interim RFC 8297 103 Early Hints HEADERS frame a handler requested through the reserved
/// :early-hints key (comma-joined Link values), or nil when absent, empty, or the final status is 304, 4xx or 5xx.
// local
[[nodiscard]] std::optional<std::unordered_map<std::string, std::string>> resp_early_hints_info(int64_t st, std::unordered_map<std::string, std::string> headers) {
  const auto v = al_get(headers, ":early-hints");
  if (al_is_str(v) &&
    (al_len(v) > int64_t{0}) &&
    (st >= int64_t{200}) &&
    (st <= int64_t{399}) &&
    (!(st == int64_t{304}))) {
    return AlMap{{"link", v}};
  } else {
    return std::nullopt;
  }
}

/// The final response fields without the reserved :early-hints key (zero copy when it is absent).
// local
[[nodiscard]] std::unordered_map<std::string, std::string> resp_strip_early_hints(std::unordered_map<std::string, std::string> headers) {
  if (al_has(headers, ":early-hints")) {
    return al_del(headers, ":early-hints");
  } else {
    return headers;
  }
}

/// Queue a handler response on the writer: the interim 103 Early Hints HEADERS frame first when requested
/// (no END_STREAM), then the final HEADERS and DATA.
// effects: !actors
[[nodiscard]] bool srv_send_resp(AlPid<H2WriterCmd> writer, int64_t sid, int64_t status, std::unordered_map<std::string, std::string> headers, std::string body) {
  {
    [[maybe_unused]] const auto _x_xar_t18_tmp502 = resp_early_hints_info(status, headers);
    if (al_is_null(_x_xar_t18_tmp502)) {
      (void)(nullptr);
    } else {
      const auto info = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp502);
      (void)(al_send(writer, H2WSendInfo{sid, info}));
    }
  }
  (void)(al_send(writer, H2WSendResp{sid, status, resp_strip_early_hints(headers), body}));
  return true;
}

}  // namespace acr_h2_conn

