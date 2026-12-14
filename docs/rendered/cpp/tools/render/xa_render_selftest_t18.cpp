// [Alien pure view (cpp) | 54 fns, 0 structs | 27 effectful]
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
template <typename T> inline bool al_truthy(const T& x) { return !al_is_null(x); }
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
template <typename A, typename B> inline auto al_fx_add(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) + static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) + AlVal(b); }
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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_mkdir(const std::string&) { return 0; }

[[nodiscard]] bool xar_t18_st_diag_all(std::string src, auto langs, std::string needle);

/// Render Alien source inside `xa-try`, returning `(values ok output-or-error)`.
// local
// effects: !try
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18_st_try_render(std::string src, std::string lang) {
  const auto pres = xar_parse_lisp(src);
  if (al_is_null(al_head(pres))) {
    return std::make_tuple(nullptr, al_tail(pres));
  } else {
    const auto forms = al_tail(pres);
    const auto tr = al_try([=]() -> AlVal {
      if (al_equal(lang, "compact-src")) {
        return xar_st_m_rcmp_src(src, forms, AlMap{});
      } else if (al_equal(lang, "compact-ast")) {
        return xar_st_m_rcmp(forms, "", AlMap{});
      } else {
        return xar_st_m_rs(src, forms, lang, nullptr);
      }
    });
    if (al_is_vec(tr) && al_eq(al_at_c<0>(tr), al_sym("ok"))) {
      return std::make_tuple(true, al_str(al_at_c<1>(tr)));
    } else {
      return std::make_tuple(nullptr, al_str(al_if(al_is_vec(tr), [&]() { return al_at_c<1>(tr); }, [&]() { return tr; })));
    }
  }
}

/// Confirm rendered output is non-empty and leaks zero internal Wave-T18 or Wave-T15 markers.
// local
[[nodiscard]] bool xar_t18_st_no_markers_p(std::string out) {
  return ((al_len(out) > int64_t{0}) &&
    al_truthy(xar_st_m_has_none(
      out,
      "__xar_t18_kind",
      "__xar_t18_as",
      "__xar_t18_sym_kind",
      "__xar_t18_sym_as",
      "__xar_t18_map_has",
      "__xar_t18_map_get",
      "__xar_t18_map_size",
      "__xar_t18_failure",
      "__xar_t18_nominal",
      "__xar_t18_field",
      "__xar_t18_nonnil",
      "__xar_t18_equal",
      "__xar_t18_exact",
      "__xar_t18_rs_some",
      "__xar_t15_call",
      "__xar_t15_generic"
    )));
}

/// Verify a fail-closed diagnostic uses the exact Section 10.2 unsupported-construct format for `lang`.
// local
[[nodiscard]] bool xar_t18_st_unsupported_p(std::string msg, std::string lang) {
  return (al_truthy(xar_str_contains_p(msg, "render: ")) &&
    al_truthy(xar_str_contains_p(msg, al_cat(" is not supported in ", lang))));
}

/// Probe whether the resolved `python3` binary is Python 3.12+ (supporting PEP 695 `type X = ...`).
// local
// effects: !exec
[[nodiscard]] bool xar_t18_st_py312_p(std::string pyb) {
  if (al_equal(pyb, "")) {
    return false;
  } else {
    const auto r = al_sys_exec(al_list(pyb, "-c", "import sys; sys.exit(0 if sys.version_info >= (3, 12) else 1)"), "");
    return (al_head(r) == int64_t{0});
  }
}

/// Rewrite top-level PEP 695 `type Name = ...` lines to `Name = ...` for Python < 3.12 live execution.
// local
[[nodiscard]] std::string xar_t18_st_py_compat_loop(std::string s, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto nl = al_string_find(s, "\n", i);
    const auto end = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return al_fx_add(nl, int64_t{1}); });
    const auto ln = al_sub(s, i, end);
    const auto ln2 = [&]() -> AlVal {
      if ((al_len(ln) > int64_t{5}) &&
        al_string_eq_at(ln, int64_t{0}, "type ") &&
        (al_string_find(ln, " = ", int64_t{5}) >= int64_t{0})) {
        return al_sub(ln, int64_t{5}, al_len(ln));
      } else {
        return ln;
      }
    }();
    return xar_t18_st_py_compat_loop(s, end, n, al_cons(ln2, acc));
  }
}

/// Adapt rendered Python for live execution on Python < 3.12 while keeping Python 3.12+ input unmodified.
// local
[[nodiscard]] std::string xar_t18_st_py_compat(std::string py, bool is312) {
  if (is312) {
    return py;
  } else {
    return xar_t18_st_py_compat_loop(py, int64_t{0}, al_len(py), nullptr);
  }
}

/// Prefer `/usr/bin/python3` when executable to avoid wrapper overhead, else fall back to cached `python3`.
// local
// effects: (!fs !exec)
[[nodiscard]] std::string xar_t18_st_py_bin(auto td) {
  if (al_truthy(xar_exec_file_p("/usr/bin/python3"))) {
    return "/usr/bin/python3";
  } else {
    return xar_which_cached("python3", td);
  }
}

/// Syntax-check and execute rendered Python with `tail`, adapting PEP 695 aliases only on Python < 3.12.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t18_st_run_py(auto td, std::string label, std::string py, std::string tail, std::string want, bool is312) {
  const auto pyb = xar_t18_st_py_bin(td);
  if (al_equal(pyb, "")) {
    (void)(xar_skip("python3", label, al_cat(td, "/x")));
    return true;
  } else {
    const auto code = xar_t18_st_py_compat(py, is312);
    const auto r = al_sys_exec(al_list(pyb, "-"), al_cat(code, "\n", tail, "\n"));
    const auto got = xar_trim(al_head(al_tail(r)));
    if ((al_head(r) == int64_t{0}) && al_equal(got, want)) {
      return true;
    } else {
      (void)(al_print(al_cat("  ", label, " py: rc=", al_str(al_head(r)), " got=", got, " want=", want, " err=", xar_trim(al_nth(int64_t{2}, r)))));
      return false;
    }
  }
}

/// Compile and execute the typed Swift view, or report the underlying tool is absent.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t18_st_check_swift(auto td, std::string stem, std::string code) {
  const auto swb = xar_which_cached("swiftc", td);
  if (al_equal(swb, "")) {
    (void)(xar_skip("swiftc", al_cat(stem, " swift build+run"), al_cat(td, "/x")));
    return true;
  } else {
    const auto p = xar_path_join(td, al_cat(stem, ".swift"));
    const auto bin = xar_path_join(td, stem);
    const auto tail = al_cat("\nprint([classify(1), classify(2), opt(nil), opt(3), ", "closed([\":a\": 7]), closed([\":a\": 7, \":b\": 8]), closed([\":b\": 8])].map { String($0) }.joined(separator: \"|\"))\n");
    [[maybe_unused]] const auto _w = al_write_file(p, al_cat(code, tail));
    const auto r = al_sys_exec(al_list(swb, p, "-o", bin), "");
    const auto run = al_if((al_head(r) == int64_t{0}), [&]() { return al_sys_exec(al_list(bin), ""); }, [&]() { return r; });
    (void)(xar_safe_unlink(p));
    (void)(xar_safe_unlink(bin));
    return ((al_head(run) == int64_t{0}) && al_equal(xar_trim(al_head(al_tail(run))), "7|8|0|3|1|1|0"));
  }
}

/// Compile and execute the typed Kotlin view, checking both the compiler and Java launcher.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t18_st_check_kotlin(auto td, std::string stem, std::string code) {
  const auto ktb = xar_which_cached("kotlinc", td);
  const auto java = xar_which_cached("java", td);
  if (al_equal(ktb, "")) {
    (void)(xar_skip("kotlinc", al_cat(stem, " kotlin build+run"), al_cat(td, "/x")));
    return true;
  } else if (al_equal(java, "")) {
    (void)(xar_skip("java", al_cat(stem, " kotlin build+run"), al_cat(td, "/x")));
    return true;
  } else {
    const auto p = xar_path_join(td, al_cat(stem, ".kt"));
    const auto jar = xar_path_join(td, al_cat(stem, ".jar"));
    const auto tail = al_cat("\nfun main() { println(listOf(classify(1L), classify(2L), opt(null), opt(3L), ", "closed(mapOf(\":a\" to 7L)), closed(mapOf(\":a\" to 7L, \":b\" to 8L)), ", "closed(mapOf(\":b\" to 8L))).joinToString(\"|\")) }\n");
    [[maybe_unused]] const auto _w = al_write_file(p, al_cat(code, tail));
    const auto r = al_sys_exec(al_list(ktb, p, "-include-runtime", "-d", jar), "");
    const auto run = al_if((al_head(r) == int64_t{0}), [&]() { return al_sys_exec(al_list(java, "-jar", jar), ""); }, [&]() { return r; });
    (void)(xar_safe_unlink(p));
    (void)(xar_safe_unlink(jar));
    return ((al_head(run) == int64_t{0}) && al_equal(xar_trim(al_head(al_tail(run))), "7|8|0|3|1|1|0"));
  }
}

/// Build, vet, and execute a rendered Go view with a `main` driver in an offline temporary Go module.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t18_st_run_go(auto td, std::string tag, std::string go_src, std::string driver_body, std::string want) {
  const auto gob = xar_which_cached("go", al_cat(td, "/x"));
  if (al_equal(gob, "")) {
    (void)(xar_skip("go", al_cat(tag, " go build+run"), al_cat(td, "/x")));
    return true;
  } else {
    const auto dir = xar_path_join(td, al_cat(tag, "_go"));
    [[maybe_unused]] const auto _mk = al_sys_mkdir(dir);
    const auto pkg_line = "package alien\n";
    const auto pos = al_string_find(go_src, pkg_line, int64_t{0});
    const auto view = al_if((pos >= int64_t{0}), [&]() { return al_cat(al_sub(go_src, int64_t{0}, pos), "package main\n", al_sub(go_src, al_fx_add(pos, al_len(pkg_line)), al_len(go_src))); }, [&]() { return go_src; });
    const auto drv = al_cat("package main\nimport \"fmt\"\nfunc main() {\n", driver_body, "\n}\n");
    [[maybe_unused]] const auto _m = al_write_file(xar_path_join(dir, "go.mod"), al_cat("module ", tag, "\n\ngo 1.21\n"));
    [[maybe_unused]] const auto _v = al_write_file(xar_path_join(dir, "view.go"), view);
    [[maybe_unused]] const auto _d = al_write_file(xar_path_join(dir, "driver_main.go"), drv);
    const auto sh = "cd \"$2\" && export GOFLAGS=-mod=mod GOTOOLCHAIN=local GOPROXY=off && \"$1\" vet ./... && \"$1\" build -o run_bin ./... && ./run_bin";
    const auto r = al_sys_exec(al_list("/bin/sh", "-c", sh, "_", gob, dir), "");
    (void)(al_sys_exec(al_list("/bin/rm", "-rf", "--", dir), ""));
    if ((al_head(r) == int64_t{0}) && al_equal(xar_trim(al_head(al_tail(r))), want)) {
      return true;
    } else {
      (void)(al_print(al_cat("  ", tag, " go: rc=", al_str(al_head(r)), " out=", xar_trim(al_head(al_tail(r))), " err=", xar_trim(al_nth(int64_t{2}, r)))));
      return false;
    }
  }
}

/// Compile and execute a rendered Rust program with optional prelude and `main` tail under `rustc`.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t18_st_run_rust(auto td, std::string stem, std::string hdr, std::string rs, std::string tail, std::string want) {
  const auto rc = xar_which_cached("rustc", td);
  if (al_equal(rc, "")) {
    (void)(xar_skip("rustc", al_cat(stem, " rust run"), al_cat(td, "/x")));
    return true;
  } else {
    const auto src = xar_path_join(td, al_cat(stem, ".rs"));
    const auto exe = xar_path_join(td, al_cat(stem, "_bin"));
    const auto full = al_cat(al_if((al_len(hdr) > int64_t{0}), [&]() { return al_cat(hdr, "\n"); }, [&]() { return ""; }), rs, "\n", tail, "\n");
    [[maybe_unused]] const auto _w = al_write_file(src, full);
    const auto cr = al_sys_exec(al_list(rc, "--edition=2021", "-o", exe, src), "");
    (void)(xar_safe_unlink(src));
    if (!(al_head(cr) == int64_t{0})) {
      (void)(al_print(al_cat("  ", stem, " rustc: ", xar_trim(al_nth(int64_t{2}, cr)))));
      return false;
    } else {
      const auto rr = al_sys_exec(al_list(exe), "");
      (void)(xar_safe_unlink(exe));
      if ((al_head(rr) == int64_t{0}) && al_equal(xar_trim(al_head(al_tail(rr))), want)) {
        return true;
      } else {
        (void)(al_print(al_cat("  ", stem, " rust run: rc=", al_str(al_head(rr)), " out=", xar_trim(al_head(al_tail(rr))), " err=", xar_trim(al_nth(int64_t{2}, rr)))));
        return false;
      }
    }
  }
}

/// Verbatim Contract Section 7 worked examples fixture (`route`, `describe`, `f`, `g`, `h`).
// local
[[nodiscard]] std::string xar_t18_st_sec7_src() {
  return al_cat("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n", "(def route ((q Req)) -> i64\n", "  (match q\n", "    ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n", "    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n", "(def describe (v)\n", "  (match v\n", "    (nil 0)\n", "    ((: n i64) n)\n", "    ((: s str) (len s))\n", "    ((record (:path p) &open) (len p))))\n", "(def f (v) (match v ((record (:a x)) x) (_ 'no)))\n", "(def g (v) (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n", "(def h (a b) (if-some ((x a) (y (+ x b))) (list x y) 'none))\n");
}

/// Reduced Erlang Section 7 fixture omitting only `(: s str)` (which BEAM erases with integer lists).
// local
[[nodiscard]] std::string xar_t18_st_sec7_erl_src() {
  return al_cat("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n", "(def route ((q Req)) -> i64\n", "  (match q\n", "    ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n", "    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n", "(def describe (v)\n", "  (match v\n", "    (nil 0)\n", "    ((: n i64) n)\n", "    ((record (:path p) &open) (len p))))\n", "(def f (v) (match v ((record (:a x)) x) (_ 'no)))\n", "(def g (v) (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n", "(def h (a b) (if-some ((x a) (y (+ x b))) (list x y) 'none))\n");
}

/// Python driver exercising all 17 Contract Section 7 assertions including Match failure and BigInt rejection.
// local
[[nodiscard]] std::string xar_t18_st_sec7_py_drv() {
  return al_cat("def _mf(fn):\n", "    try:\n", "        fn()\n", "        return 'noerr'\n", "    except Exception as e:\n", "        return 'mf' if 'Match failure' in str(e) else 'other:' + str(e)\n", "out = [\n", "    str(route({sym(':method'): 'GET', sym(':path'): '/ab'})),\n", "    str(route({sym(':method'): 'GET', sym(':path'): '/ab', sym(':timeout'): 7})),\n", "    str(route({sym(':method'): 'POST', sym(':path'): '/'})),\n", "    str(describe(None)), str(describe(7)), str(describe('abc')),\n", "    str(describe({sym(':path'): 'xy', sym(':z'): 1})),\n", "    _mf(lambda: describe(sym('q'))),\n", "    _mf(lambda: describe(1152921504606846976 * 4)),\n", "    str(f({sym(':a'): 1})), str(f({sym(':a'): 1, sym(':b'): 2}) == sym('no')),\n", "    str(f({sym(':a'): None}) is None), str(f({}) == sym('no')),\n", "    str(g({sym(':a'): 4, sym(':q'): 0})), str(g({sym(':a'): 's'})),\n", "    str(h(1, 2)), str(h(None, 2) == sym('none')),\n", "]\n", "print('|'.join(out))\n");
}

/// JavaScript/TypeScript driver exercising all 17 Contract Section 7 assertions.
// local
[[nodiscard]] std::string xar_t18_st_sec7_js_drv(bool is_ts) {
  const auto ta = (is_ts ? ": () => unknown" : "");
  const auto tr = (is_ts ? ": string" : "");
  const auto ea = (is_ts ? ": any" : "");
  const auto ma = (is_ts ? "<any, any>" : "");
  return al_cat("function _mf(fn", ta, ")", tr, " {\n", "  try { fn(); return 'noerr'; }\n", "  catch (e", ea, ") { return String(e && e.message || e).includes('Match failure') ? 'mf' : 'other'; }\n", "}\n", "const out = [\n", "  String(route(new Map", ma, "([[sym(':method'), 'GET'], [sym(':path'), '/ab']]))),\n", "  String(route(new Map", ma, "([[sym(':method'), 'GET'], [sym(':path'), '/ab'], [sym(':timeout'), 7n]]))),\n", "  String(route(new Map", ma, "([[sym(':method'), 'POST'], [sym(':path'), '/']]))),\n", "  String(describe(null)), String(describe(7n)), String(describe('abc')),\n", "  String(describe(new Map", ma, "([[sym(':path'), 'xy'], [sym(':z'), 1n]]))),\n", "  _mf(() => describe(sym('q'))),\n", "  _mf(() => describe(1152921504606846976n * 4n)),\n", "  String(f(new Map", ma, "([[sym(':a'), 1n]]))),\n", "  String(f(new Map", ma, "([[sym(':a'), 1n], [sym(':b'), 2n]])) === sym('no')),\n", "  String(f(new Map", ma, "([[sym(':a'), null]])) === null),\n", "  String(f(new Map", ma, "()) === sym('no')),\n", "  String(g(new Map", ma, "([[sym(':a'), 4n], [sym(':q'), 0n]]))),\n", "  String(g(new Map", ma, "([[sym(':a'), 's']]))),\n", "  (h(1n, 2n)", (is_ts ? " as any" : ""), ").map(String).join(','),\n", "  String(h(null, 2n) === sym('none')),\n", "];\n", "console.log(out.join('|'));\n");
}

/// Erlang eval expression checking all 16 reduced Contract Section 7 assertions.
// local
[[nodiscard]] std::string xar_t18_st_sec7_erl_expr() {
  return al_cat("begin MF = fun(Fn) -> try Fn(), noerr catch error:match_failure -> mf end end, ", "{alien_mod:route(#{':method' => \"GET\", ':path' => \"/ab\"}), ", "alien_mod:route(#{':method' => \"GET\", ':path' => \"/ab\", ':timeout' => 7}), ", "alien_mod:route(#{':method' => \"POST\", ':path' => \"/\"}), ", "alien_mod:describe(nil), alien_mod:describe(7), ", "alien_mod:describe(#{':path' => \"xy\", ':z' => 1}), ", "MF(fun() -> alien_mod:describe(q) end), ", "MF(fun() -> alien_mod:describe(1152921504606846976 * 4) end), ", "alien_mod:f(#{':a' => 1}), alien_mod:f(#{':a' => 1, ':b' => 2}), ", "alien_mod:f(#{':a' => nil}), alien_mod:f(#{}), ", "alien_mod:g(#{':a' => 4, ':q' => 0}), alien_mod:g(#{':a' => \"s\"}), ", "alien_mod:h(1, 2), alien_mod:h(nil, 2)} end");
}

/// Self-test 1: Contract Section 7 worked examples across Py/JS/TS/Erlang plus Erlang fail-closed str check.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] bool xar_t18_st_sec7_dyn(auto td, bool is312) {
  const auto src = xar_t18_st_sec7_src();
  const auto esrc = xar_t18_st_sec7_erl_src();
  const auto py = xar_t15_test_render(src, "py");
  const auto js = xar_t15_test_render(src, "js");
  const auto ts = xar_t15_test_render(src, "ts");
  const auto erl = xar_t15_test_render(esrc, "erl");
  const auto py_want = "5003|10|4|0|7|3|2|mf|mf|1|True|True|True|8|-1|[1, 3]|True";
  const auto js_want = "5003|10|4|0|7|3|2|mf|mf|1|true|true|true|8|-1|1,3|true";
  const auto erl_want = "{5003,10,4,0,7,2,mf,mf,1,no,nil,no,8,-1,[1,3],none}";
  const auto nom = (xar_t18_st_no_markers_p(py) &&
    xar_t18_st_no_markers_p(js) &&
    xar_t18_st_no_markers_p(ts) &&
    xar_t18_st_no_markers_p(erl));
  const auto ok_py = xar_t18_st_run_py(td, "t18-sec7-py", py, xar_t18_st_sec7_py_drv(), py_want, is312);
  const auto ok_js = xar_st_run_js(td, "t18-sec7-js", js, xar_t18_st_sec7_js_drv(false), js_want);
  const auto ok_ts = xar_st_run_ts(td, "t18_sec7_ts", ts, xar_t18_st_sec7_js_drv(true), js_want);
  const auto ok_erl = xar_st_run_erl(td, "t18-sec7-erl", erl, xar_t18_st_sec7_erl_expr(), erl_want);
  const auto [ef_ok, ef_msg] = xar_t18_st_try_render(src, "erl");
  const auto [tsc_ok, tsc_err] = xar_t15_test_check_tsc(td, "t18_sec7", ts);
  const auto erl_fc = al_and(
    (!al_truthy(ef_ok)),
    [&]() -> AlVal {
      return xar_str_contains_p(ef_msg, "render: type pattern str is not supported in erl");
    }
  );
  const auto ok = al_and(
    nom,
    [&]() -> AlVal {
      return al_and(
        ok_py,
        [&]() -> AlVal {
          return al_and(
            ok_js,
            [&]() -> AlVal {
              return al_and(
                ok_ts,
                [&]() -> AlVal {
                  return al_and(tsc_ok, [&]() -> AlVal { return al_and(ok_erl, [&]() -> AlVal { return erl_fc; }); });
                }
              );
            }
          );
        }
      );
    }
  );
  return al_truthy(xar_st_report(
    "t18-sec7-dynamic",
    ok,
    [&]() -> AlVal {
      if (al_truthy(ok)) {
        return "Contract sec 7 (route/describe/f/g/h) live parity on py/js/ts/erl + erl fail-closed (: s str) ok";
      } else {
        return al_cat(xar_st_m_flags(
          "nom"(nom),
          "py"(ok_py),
          "js"(ok_js),
          "ts"(ok_ts),
          "erl"(ok_erl),
          "erl-fc"(erl_fc)
        ), " tsc=", xar_okstr(tsc_ok, tsc_err), al_if(al_truthy(erl_fc), [&]() { return ""; }, [&]() { return al_cat(" erl-msg=", ef_msg); }));
      }
    }()
  ));
}

/// Shared edge-case fixture avoiding `(: s str)` and PEP 634 ADT match so it executes on `/usr/bin/python3`, js, ts, and erl.
// local
[[nodiscard]] std::string xar_t18_st_sem_src() {
  return al_cat("(def phase-order (v)\n", "  (match v\n", "    ((record (:a :opt x (error \"d1\")) (:b 1)) x)\n", "    (_ 42)))\n", "(def nested-phase (v)\n", "  (match v\n", "    ((record (:left (record (:x :opt xv (error \"ld\")))) (:right (record (:ok 1)))) xv)\n", "    (_ 99)))\n", "(def dflt-order (v)\n", "  (match v\n", "    ((record (:a :opt x (error \"first\")) (:b :opt y (error \"second\"))) (list x y))\n", "    (_ 'miss)))\n", "(def dflt-scope (v)\n", "  (let ((x 100))\n", "    (match v\n", "      ((record (:x x) (:y :opt y (+ x 1))) (list x y))\n", "      (_ 'miss))))\n", "(def dflt-guard-trap (v)\n", "  (match v\n", "    ((record (:a :opt x (error \"boom\"))) :when nil x)\n", "    (_ 55)))\n", "(def dflt-once (v bump)\n", "  (match v\n", "    ((record (:a :opt x (funcall bump))) :when (> x 0) (+ x x))\n", "    (_ -1)))\n", "(def nil-cases (v)\n", "  (match v\n", "    ((record (:a nil)) 'req-nil)\n", "    ((record (:a x)) (list 'req-val x))\n", "    ((record (:b :opt nil)) 'opt-nil)\n", "    ((record (:b :opt x)) (list 'opt-val x))\n", "    (_ 'other)))\n", "(def dflt-nil (v)\n", "  (match v\n", "    ((record (:a :opt x 99)) (if (null x) -1 x))\n", "    (_ -2)))\n", "(def strict-bool (v)\n", "  (match v\n", "    ((: b bool) (if b 'bt 'bf))\n", "    ((: n i64) 'int)\n", "    (_ 'other)))\n", "(def strict-bool-rec (v)\n", "  (match v\n", "    ((: r (record (:b bool))) 'ok)\n", "    (_ 'bad)))\n", "(def bool-or-sym (v)\n", "  (match v\n", "    ((: x (or bool sym)) 'bs)\n", "    (_ 'no)))\n", "(def sym-only (v)\n", "  (match v\n", "    ((: s sym) 'sym)\n", "    (nil 'was-nil)\n", "    (_ 'other)))\n", "(def fix61-kind (v)\n", "  (match v\n", "    ((: n i64) 'fix61)\n", "    ((: b int) 'bigint)\n", "    ((: f f64) 'float)\n", "    (_ 'other)))\n", "(def fixnum-test (v) (match v ((: n fixnum) 1) ((: _ int) 2) (_ 0)))\n", "(def pun-demo (v) (match v ((record (:host) (:port p) &open) (list host p)) (_ 'no)))\n", "(def when-some-demo (a b) (when-some ((x a) ((y i64) (+ x b))) (+ x y)))\n", "(def when-match-demo (v) (when-match (record (:k (: n i64)) &open) v (+ n 1)))\n", "(def if-some-short (a) (if-some ((x a) (y (error \"second-ran\"))) (+ x y) 'short))\n");
}

/// Mixed ADT + nil typed-match fixture, a parameterized `data` included (separated so Python 3.9 runs the core
/// semantics without PEP 634 `match`).
// local
[[nodiscard]] std::string xar_t18_st_adt_mix_src() {
  return al_cat("(data BoxA (Aa (v i64)))\n", "(data BoxB (Bb (v i64)))\n", "(def mk-aa ((v i64)) -> BoxA (Aa v))\n", "(def mk-bb ((v i64)) -> BoxB (Bb v))\n", "(def adt-mix (x) (match x (nil 0) ((Aa n) n) ((Bb n) (+ n 10))))\n", "(data (BoxP a) (Pp (v a)) (Pe))\n", "(def mk-pp ((v i64)) -> (BoxP i64) (Pp v))\n", "(def adt-mix-p (x) (match x (nil 0) ((Pp n) (+ n 100)) (Pe 1)))\n");
}

/// Python driver for Section 3 verifying phases, nil, strict bool, fix61, puns, binding forms, and mixed ADTs.
// local
[[nodiscard]] std::string xar_t18_st_sem_py_drv() {
  return al_cat("def _err(fn):\n", "    try: fn(); return 'noerr'\n", "    except Exception as e: return str(e)\n", "c = [0]\n", "def _b(v):\n", "    def _f(): c[0] += 1; return v\n", "    return _f\n", "c[0] = 0; o1 = dflt_once({}, _b(5)); c1 = c[0]\n", "c[0] = 0; o2 = dflt_once({}, _b(0)); c2 = c[0]\n", "c[0] = 0; o3 = dflt_once({sym(':a'): 3}, _b(5)); c3 = c[0]\n", "c[0] = 0; o4 = dflt_once({sym(':a'): 3, sym(':z'): 1}, _b(5)); c4 = c[0]\n", "MN, MX = -1152921504606846976, 1152921504606846975\n", "res = [\n", "    phase_order({sym(':b'): 2}), phase_order({sym(':a'): 10, sym(':b'): 1}),\n", "    phase_order({sym(':a'): None, sym(':b'): 1}) is None, _err(lambda: phase_order({sym(':b'): 1})),\n", "    nested_phase({sym(':left'): {}, sym(':right'): {sym(':ok'): 2}}),\n", "    _err(lambda: dflt_order({})), _err(lambda: dflt_order({sym(':a'): 1})), dflt_order({sym(':a'): 1, sym(':b'): 2}),\n", "    dflt_scope({sym(':x'): 7}), dflt_scope({sym(':x'): 7, sym(':y'): 20}),\n", "    _err(lambda: dflt_guard_trap({})), dflt_guard_trap({sym(':a'): 9}),\n", "    (o1, c1, o2, c2, o3, c3, o4, c4),\n", "    nil_cases({sym(':a'): None}), nil_cases({sym(':a'): 7}), nil_cases({}),\n", "    nil_cases({sym(':b'): None}), nil_cases({sym(':b'): 9}), nil_cases({sym(':c'): 1}),\n", "    (dflt_nil({}), dflt_nil({sym(':a'): None}), dflt_nil({sym(':a'): 5}), dflt_nil({sym(':a'): 5, sym(':b'): 1})),\n", "    [strict_bool(v) for v in (True, None, 0, 1, sym('yes'), 'true')],\n", "    [strict_bool_rec(v) for v in ({sym(':b'): True}, {sym(':b'): None}, {sym(':b'): 1}, {sym(':b'): 0}, {sym(':b'): sym('yes')}, {}, {sym(':b'): True, sym(':x'): 1})],\n", "    [bool_or_sym(v) for v in (True, None, sym('a'), 0, 1, 'a')],\n", "    [sym_only(v) for v in (sym('a'), sym(':k'), True, None, 1)],\n", "    [fix61_kind(v) for v in (0, MN, MX, MN - 1, MX + 1, 1152921504606846976 * 4, 1.5, True, None)],\n", "    [fixnum_test(v) for v in (MN, MX, MN - 1, MX + 1, True)],\n", "    pun_demo({sym(':host'): 'srv', sym(':port'): 80, sym(':x'): 1}),\n", "    (when_some_demo(3, 4), when_some_demo(None, 4) is None),\n", "    (when_match_demo({sym(':k'): 5, sym(':z'): 0}), when_match_demo({sym(':k'): 'no'}) is None),\n", "    if_some_short(None),\n", "]\n", "print('|'.join(str(x) for x in res))\n");
}

/// Expected Python output string for the Section 3 semantics edge battery.
// local
[[nodiscard]] std::string xar_t18_st_sem_py_want() {
  return al_cat("42|10|True|d1|99|first|second|[1, 2]|[7, 101]|[7, 20]|boom|55|", "(10, 1, -1, 1, 6, 0, -1, 0)|", "req-nil|[req-val, 7]|opt-nil|opt-nil|[opt-val, 9]|other|", "(99, -1, 5, -2)|", "[bt, bf, int, int, other, other]|", "[ok, ok, bad, bad, bad, bad, bad]|", "[bs, bs, bs, no, no, no]|", "[sym, sym, sym, was-nil, other]|", "[fix61, fix61, fix61, bigint, bigint, bigint, float, other, other]|", "[1, 1, 2, 2, 0]|", "['srv', 80]|(10, True)|(6, True)|short");
}

/// JS/TS driver for Section 3 verifying phases, nil, strict bool, fix61, puns, binding forms, and mixed ADTs.
// local
[[nodiscard]] std::string xar_t18_st_sem_js_drv(bool is_ts) {
  const auto ta = (is_ts ? ": () => unknown" : "");
  const auto ea = (is_ts ? ": any" : "");
  const auto va = (is_ts ? ": any" : "");
  const auto ma = (is_ts ? "<any, any>" : "");
  return al_cat("const _err = (fn", ta, ") => { try { fn(); return 'noerr'; } catch (e", ea, ") { return String(e && e.message || e); } };\n", "const _s = (x", va, ")", (is_ts ? ": string" : ""), " => typeof x === 'symbol' ? (Symbol.keyFor(x) ?\? '') : (x === null ? 'nil' : (Array.isArray(x) ? '[' + x.map(_s).join(',') + ']' : String(x)));\n", "const _m = (ps", (is_ts ? ": [any, any][]" : ""), ") => new Map", ma, "(ps);\n", "let cnt = 0;\n", "const _b = (v", (is_ts ? ": bigint" : ""), ") => () => { cnt++; return v; };\n", "cnt = 0; const o1 = dfltOnce(_m([]), _b(5n)), c1 = cnt;\n", "cnt = 0; const o2 = dfltOnce(_m([]), _b(0n)), c2 = cnt;\n", "cnt = 0; const o3 = dfltOnce(_m([[sym(':a'), 3n]]), _b(5n)), c3 = cnt;\n", "cnt = 0; const o4 = dfltOnce(_m([[sym(':a'), 3n], [sym(':z'), 1n]]), _b(5n)), c4 = cnt;\n", "const MN = -1152921504606846976n, MX = 1152921504606846975n;\n", "const out = [\n", "  _s(phaseOrder(_m([[sym(':b'), 2n]]))), _s(phaseOrder(_m([[sym(':a'), 10n], [sym(':b'), 1n]]))),\n", "  _s(phaseOrder(_m([[sym(':a'), null], [sym(':b'), 1n]]))), _err(() => phaseOrder(_m([[sym(':b'), 1n]]))),\n", "  _s(nestedPhase(_m([[sym(':left'), _m([])], [sym(':right'), _m([[sym(':ok'), 2n]])]]))),\n", "  _err(() => dfltOrder(_m([]))), _err(() => dfltOrder(_m([[sym(':a'), 1n]]))), _s(dfltOrder(_m([[sym(':a'), 1n], [sym(':b'), 2n]]))),\n", "  _s(dfltScope(_m([[sym(':x'), 7n]]))), _s(dfltScope(_m([[sym(':x'), 7n], [sym(':y'), 20n]]))),\n", "  _err(() => dfltGuardTrap(_m([]))), _s(dfltGuardTrap(_m([[sym(':a'), 9n]]))),\n", "  [o1, c1, o2, c2, o3, c3, o4, c4].map(String).join(','),\n", "  _s(nilCases(_m([[sym(':a'), null]]))), _s(nilCases(_m([[sym(':a'), 7n]]))), _s(nilCases(_m([]))),\n", "  _s(nilCases(_m([[sym(':b'), null]]))), _s(nilCases(_m([[sym(':b'), 9n]]))), _s(nilCases(_m([[sym(':c'), 1n]]))),\n", "  [dfltNil(_m([])), dfltNil(_m([[sym(':a'), null]])), dfltNil(_m([[sym(':a'), 5n]])), dfltNil(_m([[sym(':a'), 5n], [sym(':b'), 1n]]))].map(String).join(','),\n", "  [true, null, 0n, 1n, sym('yes'), 'true'].map((v) => _s(strictBool(v))).join(','),\n", "  [_m([[sym(':b'), true]]), _m([[sym(':b'), null]]), _m([[sym(':b'), 1n]]), _m([[sym(':b'), 0n]]), _m([[sym(':b'), sym('yes')]]), _m([]), _m([[sym(':b'), true], [sym(':x'), 1n]])].map((v) => _s(strictBoolRec(v))).join(','),\n", "  [true, null, sym('a'), 0n, 1n, 'a'].map((v) => _s(boolOrSym(v))).join(','),\n", "  [sym('a'), sym(':k'), true, null, 1n].map((v) => _s(symOnly(v))).join(','),\n", "  [0n, MN, MX, MN - 1n, MX + 1n, 1152921504606846976n * 4n, 1.5, true, null].map((v) => _s(fix61Kind(v))).join(','),\n", "  [MN, MX, MN - 1n, MX + 1n, true].map((v) => String(fixnumTest(v))).join(','),\n", "  _s(punDemo(_m([[sym(':host'), 'srv'], [sym(':port'), 80n], [sym(':x'), 1n]]))),\n", "  _s(whenSomeDemo(3n, 4n)) + ',' + _s(whenSomeDemo(null, 4n)),\n", "  _s(whenMatchDemo(_m([[sym(':k'), 5n], [sym(':z'), 0n]]))) + ',' + _s(whenMatchDemo(_m([[sym(':k'), 'no']]))),\n", "  _s(ifSomeShort(null)),\n", "];\n", "console.log(out.join('|'));\n");
}

/// Expected JS/TS output string for the Section 3 semantics edge battery.
// local
[[nodiscard]] std::string xar_t18_st_sem_js_want() {
  return al_cat("42|10|nil|d1|99|first|second|[1,2]|[7,101]|[7,20]|boom|55|", "10,1,-1,1,6,0,-1,0|", "req-nil|[req-val,7]|opt-nil|opt-nil|[opt-val,9]|other|", "99,-1,5,-2|", "bt,bf,int,int,other,other|", "ok,ok,bad,bad,bad,bad,bad|", "bs,bs,bs,no,no,no|", "sym,sym,sym,was-nil,other|", "fix61,fix61,fix61,bigint,bigint,bigint,float,other,other|", "1,1,2,2,0|", "[srv,80]|10,nil|6,nil|short");
}

/// Erlang eval expression for Section 3 comparing the full result tuple directly to avoid ~p line wrapping.
// local
[[nodiscard]] std::string xar_t18_st_sem_erl_expr() {
  return al_cat("begin Err = fun(Fn) -> try Fn(), noerr catch error:R -> R end end, ", "MkB = fun(V) -> fun() -> put(c, get(c) + 1), V end end, ", "put(c, 0), O1 = alien_mod:dflt_once(#{}, MkB(5)), C1 = get(c), ", "put(c, 0), O2 = alien_mod:dflt_once(#{}, MkB(0)), C2 = get(c), ", "put(c, 0), O3 = alien_mod:dflt_once(#{':a' => 3}, MkB(5)), C3 = get(c), ", "put(c, 0), O4 = alien_mod:dflt_once(#{':a' => 3, ':z' => 1}, MkB(5)), C4 = get(c), ", "MN = -1152921504606846976, MX = 1152921504606846975, ", "Got = {alien_mod:phase_order(#{':b' => 2}), alien_mod:phase_order(#{':a' => 10, ':b' => 1}), ", "alien_mod:phase_order(#{':a' => nil, ':b' => 1}), Err(fun() -> alien_mod:phase_order(#{':b' => 1}) end), ", "alien_mod:nested_phase(#{':left' => #{}, ':right' => #{':ok' => 2}}), ", "Err(fun() -> alien_mod:dflt_order(#{}) end), Err(fun() -> alien_mod:dflt_order(#{':a' => 1}) end), ", "alien_mod:dflt_order(#{':a' => 1, ':b' => 2}), ", "alien_mod:dflt_scope(#{':x' => 7}), alien_mod:dflt_scope(#{':x' => 7, ':y' => 20}), ", "Err(fun() -> alien_mod:dflt_guard_trap(#{}) end), alien_mod:dflt_guard_trap(#{':a' => 9}), ", "{O1, C1, O2, C2, O3, C3, O4, C4}, ", "alien_mod:nil_cases(#{':a' => nil}), alien_mod:nil_cases(#{':a' => 7}), alien_mod:nil_cases(#{}), ", "alien_mod:nil_cases(#{':b' => nil}), alien_mod:nil_cases(#{':b' => 9}), alien_mod:nil_cases(#{':c' => 1}), ", "{alien_mod:dflt_nil(#{}), alien_mod:dflt_nil(#{':a' => nil}), alien_mod:dflt_nil(#{':a' => 5}), alien_mod:dflt_nil(#{':a' => 5, ':b' => 1})}, ", "[alien_mod:strict_bool(V) || V <- [true, nil, 0, 1, yes, \"true\"]], ", "[alien_mod:strict_bool_rec(V) || V <- [#{':b' => true}, #{':b' => nil}, #{':b' => 1}, #{':b' => 0}, #{':b' => yes}, #{}, #{':b' => true, ':x' => 1}]], ", "[alien_mod:bool_or_sym(V) || V <- [true, nil, a, 0, 1, \"a\"]], ", "[alien_mod:sym_only(V) || V <- [a, ':k', true, nil, 1]], ", "[alien_mod:fix61_kind(V) || V <- [0, MN, MX, MN - 1, MX + 1, 1152921504606846976 * 4, 1.5, true, nil]], ", "[alien_mod:fixnum_test(V) || V <- [MN, MX, MN - 1, MX + 1, true]], ", "alien_mod:pun_demo(#{':host' => \"srv\", ':port' => 80, ':x' => 1}), ", "{alien_mod:when_some_demo(3, 4), alien_mod:when_some_demo(nil, 4)}, ", "{alien_mod:when_match_demo(#{':k' => 5, ':z' => 0}), alien_mod:when_match_demo(#{':k' => \"no\"})}, ", "alien_mod:if_some_short(nil)}, ", "Want = {42,10,nil,\"d1\",99,\"first\",\"second\",[1,2],[7,101],[7,20],\"boom\",55,", "{10,1,-1,1,6,0,-1,0},'req-nil',['req-val',7],'opt-nil','opt-nil',['opt-val',9],other,", "{99,-1,5,-2},[bt,bf,int,int,other,other],[ok,ok,bad,bad,bad,bad,bad],[bs,bs,bs,no,no,no],", "[sym,sym,sym,'was-nil',other],[fix61,fix61,fix61,bigint,bigint,bigint,float,other,other],", "[1,1,2,2,0],[\"srv\",80],{10,nil},{6,nil},short}, ", "case Got =:= Want of true -> ok; false -> Got end end");
}

/// Execute the mixed ADT + nil typed-match fixture across py (>=3.10 for PEP 634), js, ts, and erl.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t18_st_adt_mix_dyn(auto td) {
  const auto src = xar_t18_st_adt_mix_src();
  const auto py = xar_t15_test_render(src, "py");
  const auto js = xar_t15_test_render(src, "js");
  const auto ts = xar_t15_test_render(src, "ts");
  const auto erl = xar_t15_test_render(src, "erl");
  const auto py_drv = al_cat("def _mf(fn):\n", "    try: fn(); return 'noerr'\n", "    except Exception as e: return 'mf' if 'Match failure' in str(e) else str(e)\n", "print(f'{adt_mix(None)}|{adt_mix(mk_aa(5))}|{adt_mix(mk_bb(7))}|{_mf(lambda: adt_mix(99))}|'", "f'{adt_mix_p(None)}|{adt_mix_p(mk_pp(5))}|{_mf(lambda: adt_mix_p(99))}')\n");
  const auto js_drv = al_cat("function _mf(fn) { try { fn(); return 'noerr'; } catch (e) { return String(e && e.message || e).includes('Match failure') ? 'mf' : 'other'; } }\n", "console.log([adtMix(null), adtMix(mkAa(5n)), adtMix(mkBb(7n)), _mf(() => adtMix(99n)),", " adtMixP(null), adtMixP(mkPp(5n)), _mf(() => adtMixP(99n))].map(String).join('|'));\n");
  const auto ts_drv = al_cat("function _mf(fn: () => unknown): string { try { fn(); return 'noerr'; } catch (e: any) { return String(e && e.message || e).includes('Match failure') ? 'mf' : 'other'; } }\n", "console.log([adtMix(null), adtMix(mkAa(5n)), adtMix(mkBb(7n)), _mf(() => adtMix(99n)),", " adtMixP(null), adtMixP(mkPp(5n)), _mf(() => adtMixP(99n))].map(String).join('|'));\n");
  const auto erl_expr = al_cat("begin MF = fun(Fn) -> try Fn(), noerr catch error:match_failure -> mf end end, {alien_mod:adt_mix(nil), alien_mod:adt_mix(alien_mod:mk_aa(5)), alien_mod:adt_mix(alien_mod:mk_bb(7)), MF(fun() -> alien_mod:adt_mix(99) end), ", "alien_mod:adt_mix_p(nil), alien_mod:adt_mix_p(alien_mod:mk_pp(5)), MF(fun() -> alien_mod:adt_mix_p(99) end)} end");
  return (xar_t18_st_no_markers_p(py) &&
    xar_t18_st_no_markers_p(js) &&
    xar_t18_st_no_markers_p(ts) &&
    xar_t18_st_no_markers_p(erl) &&
    al_truthy(xar_st_run_py(td, "t18-adt-mix-py", py, py_drv, "0|5|17|mf|0|105|mf")) &&
    al_truthy(xar_st_run_js(td, "t18-adt-mix-js", js, js_drv, "0|5|17|mf|0|105|mf")) &&
    al_truthy(xar_st_run_ts(td, "t18_adt_mix_ts", ts, ts_drv, "0|5|17|mf|0|105|mf")) &&
    al_truthy(xar_st_run_erl(td, "t18-adt-mix-erl", erl, erl_expr, "{0,5,17,mf,0,105,mf}")));
}

/// Self-test 2: defaults-phase ordering, absent/present nil, strict bool, fix61, binding forms across py/js/ts/erl.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t18_st_sem_dyn(auto td, bool is312) {
  const auto src = xar_t18_st_sem_src();
  const auto py = xar_t15_test_render(src, "py");
  const auto js = xar_t15_test_render(src, "js");
  const auto ts = xar_t15_test_render(src, "ts");
  const auto erl = xar_t15_test_render(src, "erl");
  const auto nom = (xar_t18_st_no_markers_p(py) &&
    xar_t18_st_no_markers_p(js) &&
    xar_t18_st_no_markers_p(ts) &&
    xar_t18_st_no_markers_p(erl));
  const auto ok_py = xar_t18_st_run_py(
    td,
    "t18-sem-py",
    py,
    xar_t18_st_sem_py_drv(),
    xar_t18_st_sem_py_want(),
    is312
  );
  const auto ok_js = xar_st_run_js(
    td,
    "t18-sem-js",
    js,
    xar_t18_st_sem_js_drv(false),
    xar_t18_st_sem_js_want()
  );
  const auto ok_ts = xar_st_run_ts(
    td,
    "t18_sem_ts",
    ts,
    xar_t18_st_sem_js_drv(true),
    xar_t18_st_sem_js_want()
  );
  const auto ok_erl = xar_st_run_erl(td, "t18-sem-erl", erl, xar_t18_st_sem_erl_expr(), "ok");
  const auto ok_adt = xar_t18_st_adt_mix_dyn(td);
  const auto ok = al_and(
    nom,
    [&]() -> AlVal {
      return al_and(
        ok_py,
        [&]() -> AlVal {
          return al_and(
            ok_js,
            [&]() -> AlVal {
              return al_and(ok_ts, [&]() -> AlVal { return al_and(ok_erl, [&]() -> AlVal { return ok_adt; }); });
            }
          );
        }
      );
    }
  );
  return al_truthy(xar_st_report(
    "t18-semantics-edge",
    ok,
    [&]() -> AlVal {
      if (al_truthy(ok)) {
        return "defaults-phase ordering (2-phase, nested, scope, guard, once), absent/present nil, strict bool, fix61, puns, when-*/if-*, mixed ADT live across py/js/ts/erl ok";
      } else {
        return xar_st_m_flags(
          "nom"(nom),
          "py"(ok_py),
          "js"(ok_js),
          "ts"(ok_ts),
          "erl"(ok_erl),
          "adt"(ok_adt)
        );
      }
    }()
  ));
}

/// Go-compilable T18 fixture using typed arithmetic operands (Go `+` does not accept `any` operands).
// local
[[nodiscard]] std::string xar_t18_st_go_src() {
  return al_cat("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n", "(def route ((q Req)) -> i64\n", "  (match q\n", "    ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) (int tmo)))\n", "    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n", "(def describe (v) -> i64\n", "  (match v\n", "    (nil 0)\n", "    ((: n i64) n)\n", "    ((: s str) (len s))\n", "    ((record (:path p) &open) (len p))))\n", "(def f (v) (match v ((record (:a x)) x) (_ 'no)))\n", "(def g (v) -> i64 (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n", "(def h ((a (? i64)) (b i64)) -> any (if-some (((x i64) a) ((y i64) (+ x b))) (list x y) 'none))\n", "(def phase-order (v)\n", "  (match v ((record (:a :opt x (error \"d1\")) (:b 1)) x) (_ 42)))\n", "(def dflt-nil (v) -> i64\n", "  (match v ((record (:a :opt x 99)) (if (null x) -1 (int x))) (_ -2)))\n", "(def strict-bool (v) -> i64\n", "  (match v ((: b bool) (if b 1 2)) ((: n i64) 3) (_ 4)))\n", "(def strict-bool-rec (v) -> i64\n", "  (match v ((: r (record (:b bool))) 1) (_ 0)))\n", "(def fix61-kind (v) -> i64\n", "  (match v ((: n i64) 1) ((: b int) 2) ((: f f64) 3) (_ 4)))\n", "(def if-some-short ((a (? i64))) -> i64\n", "  (if-some (((x i64) a) ((y i64) (error \"second-ran\"))) (+ x y) 77))\n");
}

/// Go `main` driver body executing Section 7, phases, nil, strict bool, and fix61 boundaries live.
// local
[[nodiscard]] std::string xar_t18_st_go_drv() {
  return al_cat("catchP := func(fn func()) (msg string) {\n", "\tdefer func() { if r := recover(); r != nil { msg = fmt.Sprint(r) } }()\n", "\tfn(); return \"noerr\"\n", "}\n", "var a1 int64 = 1\n", "const mn int64 = -1152921504606846976\n", "const mx int64 = 1152921504606846975\n", "r1 := route(map[any]any{alSym(\":method\"): \"GET\", alSym(\":path\"): \"/ab\"})\n", "r2 := route(map[any]any{alSym(\":method\"): \"GET\", alSym(\":path\"): \"/ab\", alSym(\":timeout\"): int64(7)})\n", "r3 := route(map[any]any{alSym(\":method\"): \"POST\", alSym(\":path\"): \"/\"})\n", "d1 := describe(nil); d2 := describe(int64(7)); d3 := describe(\"abc\")\n", "d4 := describe(map[any]any{alSym(\":path\"): \"xy\", alSym(\":z\"): int64(1)})\n", "d5 := catchP(func() { _ = describe(alSym(\"q\")) })\n", "d6 := catchP(func() { _ = describe(int64(1152921504606846976) * 4) })\n", "f1 := f(map[any]any{alSym(\":a\"): int64(1)})\n", "f2 := f(map[any]any{alSym(\":a\"): int64(1), alSym(\":b\"): int64(2)}) == alSym(\"no\")\n", "f3 := f(map[any]any{alSym(\":a\"): nil}) == nil\n", "f4 := f(map[any]any{}) == alSym(\"no\")\n", "g1 := g(map[any]any{alSym(\":a\"): int64(4), alSym(\":q\"): int64(0)})\n", "g2 := g(map[any]any{alSym(\":a\"): \"s\"})\n", "h1 := fmt.Sprint(h(&a1, 2)); h2 := h(nil, 2) == alSym(\"none\")\n", "p1 := phaseOrder(map[any]any{alSym(\":b\"): int64(2)})\n", "p2 := catchP(func() { _ = phaseOrder(map[any]any{alSym(\":b\"): int64(1)}) })\n", "n1 := dfltNil(map[any]any{}); n2 := dfltNil(map[any]any{alSym(\":a\"): nil}); n3 := dfltNil(map[any]any{alSym(\":a\"): int64(5)})\n", "sb := fmt.Sprintf(\"%d,%d,%d,%d,%d\", strictBool(true), strictBool(nil), strictBool(int64(0)), strictBool(int64(1)), strictBool(alSym(\"yes\")))\n", "sr := fmt.Sprintf(\"%d,%d,%d,%d\", strictBoolRec(map[any]any{alSym(\":b\"): true}), strictBoolRec(map[any]any{alSym(\":b\"): nil}), strictBoolRec(map[any]any{alSym(\":b\"): int64(1)}), strictBoolRec(map[any]any{}))\n", "fx := fmt.Sprintf(\"%d,%d,%d,%d,%d,%d,%d\", fix61Kind(mn), fix61Kind(mx), fix61Kind(mn-1), fix61Kind(mx+1), fix61Kind(1.5), fix61Kind(true), fix61Kind(nil))\n", "sh := ifSomeShort(nil)\n", "fmt.Printf(\"%d|%d|%d|%d|%d|%d|%d|%s|%s|%v|%v|%v|%v|%d|%d|%s|%v|%v|%s|%d,%d,%d|%s|%s|%s|%d\\n\", r1, r2, r3, d1, d2, d3, d4, d5, d6, f1, f2, f3, f4, g1, g2, h1, h2, p1, p2, n1, n2, n3, sb, sr, fx, sh)");
}

/// Self-test 3: Go builds the native-typed fixture and declines erased arithmetic in verbatim Section 7.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] bool xar_t18_st_static_go(auto td) {
  const auto s7 = xar_t18_st_sec7_src();
  const auto gs = xar_t18_st_go_src();
  const auto want = "5003|10|4|0|7|3|2|Match failure|Match failure|1|true|true|true|8|-1|[1 3]|true|42|d1|99,-1,5|1,2,3,3,4|1,1,0,0|1,1,2,2,3,4,4|77";
  const auto [ok7, g7] = xar_t18_st_try_render(s7, "go");
  const auto [okg, go_out] = xar_t18_st_try_render(gs, "go");
  const auto diag = al_and(
    (!al_truthy(ok7)),
    [&]() -> AlVal {
      return xar_str_contains_p(
        g7,
        "render: optional binding with erased numeric operands is not supported in go"
      );
    }
  );
  if (!al_truthy(okg)) {
    return al_truthy(xar_st_report("t18-static-go", nullptr, al_cat("render err: ", go_out)));
  } else {
    return al_truthy(xar_st_m_with_val(
      td,
      (gf_ok(gf_err, "t18_sec7.go", go_out, "go"))(),
      [&]() -> AlVal {
        const auto nom = xar_t18_st_no_markers_p(go_out);
        const auto run_ok = xar_t18_st_run_go(td, "t18go", go_out, xar_t18_st_go_drv(), want);
        const auto ok = al_and(
          diag,
          [&]() -> AlVal {
            return al_and(nom, [&]() -> AlVal { return al_and(gf_ok, [&]() -> AlVal { return run_ok; }); });
          }
        );
        return xar_st_report(
          "t18-static-go",
          ok,
          al_if(al_truthy(ok), [&]() { return "Go compiles and runs the typed sec 7 and edge fixtures; erased arithmetic fails closed"; }, [&]() { return al_cat(xar_st_m_flags("diag"(diag), "nom"(nom), "run"(run_ok)), " gofmt=", xar_okstr(gf_ok, gf_err)); })
        );
      }()
    ));
  }
}

/// C++20 `main` driver executing all 17 verbatim Contract Section 7 assertions under `g++ -std=c++20 -Werror`.
// local
[[nodiscard]] std::string xar_t18_st_cpp_sec7_tail() {
  return al_cat("#include <iostream>\n", "int main() {\n", "  auto mf = [](auto fn) -> std::string {\n", "    try { (void)fn(); return \"noerr\"; }\n", "    catch (const std::exception& e) { return std::string(e.what()).find(\"Match failure\") != std::string::npos ? \"mf\" : e.what(); }\n", "  };\n", "  auto r1 = route(AlMap{{al_sym(\":method\"), \"GET\"}, {al_sym(\":path\"), \"/ab\"}});\n", "  auto r2 = route(AlMap{{al_sym(\":method\"), \"GET\"}, {al_sym(\":path\"), \"/ab\"}, {al_sym(\":timeout\"), int64_t{7}}});\n", "  auto r3 = route(AlMap{{al_sym(\":method\"), \"POST\"}, {al_sym(\":path\"), \"/\"}});\n", "  auto d1 = static_cast<int64_t>(describe(AlVal(nullptr)));\n", "  auto d2 = static_cast<int64_t>(describe(AlVal(int64_t{7})));\n", "  auto d3 = static_cast<int64_t>(describe(AlVal(std::string(\"abc\"))));\n", "  auto d4 = static_cast<int64_t>(describe(AlVal(AlMap{{al_sym(\":path\"), \"xy\"}, {al_sym(\":z\"), int64_t{1}}})));\n", "  auto d5 = mf([&]() { return describe(AlVal(al_sym(\"q\"))); });\n", "  auto d6 = mf([&]() { return describe(AlVal(int64_t{1152921504606846976LL} * 4)); });\n", "  auto f1 = static_cast<int64_t>(f(AlVal(AlMap{{al_sym(\":a\"), int64_t{1}}})));\n", "  auto f2 = (f(AlVal(AlMap{{al_sym(\":a\"), int64_t{1}}, {al_sym(\":b\"), int64_t{2}}})) == AlVal(al_sym(\"no\"))) ? 1 : 0;\n", "  auto f3 = f(AlVal(AlMap{{al_sym(\":a\"), nullptr}})).is_null() ? 1 : 0;\n", "  auto f4 = (f(AlVal(AlMap{})) == AlVal(al_sym(\"no\"))) ? 1 : 0;\n", "  auto g1 = static_cast<int64_t>(g(AlVal(AlMap{{al_sym(\":a\"), int64_t{4}}, {al_sym(\":q\"), int64_t{0}}})));\n", "  auto g2 = static_cast<int64_t>(g(AlVal(AlMap{{al_sym(\":a\"), \"s\"}})));\n", "  auto hv = static_cast<std::vector<AlVal>>(h(AlVal(int64_t{1}), AlVal(int64_t{2})));\n", "  auto h1 = (hv.size() == 2 && static_cast<int64_t>(hv[0]) == 1 && static_cast<int64_t>(hv[1]) == 3) ? 1 : 0;\n", "  auto h2 = (h(AlVal(nullptr), AlVal(int64_t{2})) == AlVal(al_sym(\"none\"))) ? 1 : 0;\n", "  std::cout << r1 << \"|\" << r2 << \"|\" << r3 << \"|\" << d1 << \"|\" << d2 << \"|\" << d3 << \"|\" << d4 << \"|\"\n", "            << d5 << \"|\" << d6 << \"|\" << f1 << \"|\" << f2 << \"|\" << f3 << \"|\" << f4 << \"|\"\n", "            << g1 << \"|\" << g2 << \"|\" << h1 << \"|\" << h2 << \"\\n\";\n", "  return 0;\n", "}\n");
}

/// C++20 semantics fixture exercising phases, absent/present nil, strict bool, fix61, puns, and when-*/if-*.
// local
[[nodiscard]] std::string xar_t18_st_cpp_sem_src() {
  return al_cat("(def phase-order (v) (match v ((record (:a :opt x (error \"d1\")) (:b 1)) x) (_ 42)))\n", "(def nested-phase (v)\n", "  (match v ((record (:left (record (:x :opt xv (error \"ld\")))) (:right (record (:ok 1)))) xv) (_ 99)))\n", "(def dflt-scope (v)\n", "  (let ((x 100)) (match v ((record (:x x) (:y :opt y (+ x 1))) (+ (* x 1000) y)) (_ -1))))\n", "(def dflt-nil (v) (match v ((record (:a :opt x 99)) (if (null x) -1 x)) (_ -2)))\n", "(def strict-bool (v) (match v ((: b bool) (if b 1 2)) ((: n i64) 3) (_ 4)))\n", "(def strict-bool-rec (v) (match v ((: r (record (:b bool))) 1) (_ 0)))\n", "(def fix61-kind (v) (match v ((: n i64) 1) ((: b int) 2) ((: f f64) 3) (_ 4)))\n", "(def when-some-demo (a b) (when-some ((x a) ((y i64) (+ x b))) (+ x y)))\n", "(def if-some-short (a) (if-some ((x a) (y (error \"second-ran\"))) (+ x y) 77))\n");
}

/// C++20 `main` driver for the semantics edge fixture.
// local
[[nodiscard]] std::string xar_t18_st_cpp_sem_tail() {
  return al_cat("#include <iostream>\n", "int main() {\n", "  auto em = [](auto fn) -> std::string {\n", "    try { (void)fn(); return \"noerr\"; }\n", "    catch (const std::exception& e) { return e.what(); }\n", "  };\n", "  const int64_t mn = -1152921504606846976LL, mx = 1152921504606846975LL;\n", "  std::cout << static_cast<int64_t>(phase_order(AlVal(AlMap{{al_sym(\":b\"), int64_t{2}}}))) << \"|\"\n", "            << em([&]() { return phase_order(AlVal(AlMap{{al_sym(\":b\"), int64_t{1}}})); }) << \"|\"\n", "            << static_cast<int64_t>(nested_phase(AlVal(AlMap{{al_sym(\":left\"), AlMap{}}, {al_sym(\":right\"), AlMap{{al_sym(\":ok\"), int64_t{2}}}}}))) << \"|\"\n", "            << static_cast<int64_t>(dflt_scope(AlVal(AlMap{{al_sym(\":x\"), int64_t{7}}}))) << \"|\"\n", "            << static_cast<int64_t>(dflt_nil(AlVal(AlMap{}))) << \",\"\n", "            << static_cast<int64_t>(dflt_nil(AlVal(AlMap{{al_sym(\":a\"), nullptr}}))) << \",\"\n", "            << static_cast<int64_t>(dflt_nil(AlVal(AlMap{{al_sym(\":a\"), int64_t{5}}}))) << \"|\"\n", "            << static_cast<int64_t>(strict_bool(AlVal(true))) << \",\"\n", "            << static_cast<int64_t>(strict_bool(AlVal(nullptr))) << \",\"\n", "            << static_cast<int64_t>(strict_bool(AlVal(int64_t{0}))) << \",\"\n", "            << static_cast<int64_t>(strict_bool(AlVal(int64_t{1}))) << \",\"\n", "            << static_cast<int64_t>(strict_bool(AlVal(al_sym(\"yes\")))) << \"|\"\n", "            << static_cast<int64_t>(strict_bool_rec(AlVal(AlMap{{al_sym(\":b\"), true}}))) << \",\"\n", "            << static_cast<int64_t>(strict_bool_rec(AlVal(AlMap{{al_sym(\":b\"), nullptr}}))) << \",\"\n", "            << static_cast<int64_t>(strict_bool_rec(AlVal(AlMap{{al_sym(\":b\"), int64_t{1}}}))) << \",\"\n", "            << static_cast<int64_t>(strict_bool_rec(AlVal(AlMap{}))) << \"|\"\n", "            << static_cast<int64_t>(fix61_kind(AlVal(mn))) << \",\"\n", "            << static_cast<int64_t>(fix61_kind(AlVal(mx))) << \",\"\n", "            << static_cast<int64_t>(fix61_kind(AlVal(mn - 1))) << \",\"\n", "            << static_cast<int64_t>(fix61_kind(AlVal(mx + 1))) << \",\"\n", "            << static_cast<int64_t>(fix61_kind(AlVal(1.5))) << \",\"\n", "            << static_cast<int64_t>(fix61_kind(AlVal(true))) << \",\"\n", "            << static_cast<int64_t>(fix61_kind(AlVal(nullptr))) << \"|\"\n", "            << static_cast<int64_t>(when_some_demo(AlVal(int64_t{3}), AlVal(int64_t{4}))) << \",\"\n", "            << (when_some_demo(AlVal(nullptr), AlVal(int64_t{4})).is_null() ? 1 : 0) << \"|\"\n", "            << static_cast<int64_t>(if_some_short(AlVal(nullptr))) << \"\\n\";\n", "  return 0;\n", "}\n");
}

/// Self-test 4: C++20 renderer compiles and executes verbatim Section 7 and semantics edge battery under g++ -std=c++20 -Werror.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] bool xar_t18_st_static_cpp(auto td) {
  const auto s7 = xar_t18_st_sec7_src();
  const auto ss = xar_t18_st_cpp_sem_src();
  const auto w7 = "5003|10|4|0|7|3|2|mf|mf|1|1|1|1|8|-1|1|1";
  const auto ws = "42|d1|99|7101|99,-1,5|1,2,3,3,4|1,1,0,0|1,1,2,2,3,4,4|10,1|77";
  const auto [ok7, c7] = xar_t18_st_try_render(s7, "cpp");
  const auto [oks, cs] = xar_t18_st_try_render(ss, "cpp");
  if ((!al_truthy(ok7)) || (!al_truthy(oks))) {
    return al_truthy(xar_st_report(
      "t18-static-cpp",
      nullptr,
      al_cat("render err: s7=", al_if(al_truthy(ok7), [&]() { return "ok"; }, [&]() { return c7; }), " sem=", al_if(al_truthy(oks), [&]() { return "ok"; }, [&]() { return cs; }))
    ));
  } else {
    const auto nom = (xar_t18_st_no_markers_p(c7) && xar_t18_st_no_markers_p(cs));
    const auto r7 = xar_st_run_cpp_one(td, "t18_sec7_cpp", c7, xar_t18_st_cpp_sec7_tail(), w7);
    const auto rs = xar_st_run_cpp_one(td, "t18_sem_cpp", cs, xar_t18_st_cpp_sem_tail(), ws);
    const auto ok = al_and(nom, [&]() -> AlVal { return al_and(r7, [&]() -> AlVal { return rs; }); });
    return al_truthy(xar_st_report(
      "t18-static-cpp",
      ok,
      al_if(al_truthy(ok), [&]() { return "C++20 compiles (-std=c++20 -Werror) and executes verbatim sec 7 (17 checks) + phases/nil/strict-bool/fix61 ok"; }, [&]() { return xar_st_m_flags("nom"(nom), "sec7-run"(r7), "sem-run"(rs)); })
    ));
  }
}

/// Self-contained Rust fixture exercising typed `if-match` / `when-match` over ADTs (always natively compilable in Rust).
// local
[[nodiscard]] std::string xar_t18_st_rust_typed_src() {
  return al_cat("(data OptI64 (OptNone) (OptSome (v i64)))\n", "(def opt-double ((o OptI64)) -> i64 (if-match (OptSome x) o (* x 2) -1))\n", "(def opt-or-zero ((o OptI64)) -> i64 (if-match (OptSome x) o x 0))\n");
}

/// Check Swift or Kotlin target on `src`: deterministic, balanced delimiters, zero markers, plus optional compiler.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xar_t18_st_check_sk_lang(auto td, std::string stem, std::string src, std::string lang) {
  const auto [ok1, o1] = xar_t18_st_try_render(src, lang);
  const auto [ok2, o2] = xar_t18_st_try_render(src, lang);
  if (al_truthy(ok1) && al_truthy(ok2)) {
    const auto det = al_equal(o1, o2);
    const auto bal = xar_st_sk_balanced_p(o1);
    const auto nom = xar_t18_st_no_markers_p(o1);
    const auto tool = (al_equal(lang, "swift") ? xar_t18_st_check_swift(td, stem, o1) : xar_t18_st_check_kotlin(td, stem, o1));
    const auto ok = al_and(
      det,
      [&]() -> AlVal {
        return al_and(bal, [&]() -> AlVal { return al_and(nom, [&]() -> AlVal { return tool; }); });
      }
    );
    return std::vector<AlVal>{
      ok,
      al_cat(lang, ":", xar_st_m_flags("det"(det), "bal"(bal), "nom"(nom), "tool"(tool))),
    };
  } else {
    const auto fc = ((!al_truthy(ok1)) && xar_t18_st_unsupported_p(o1, lang));
    return std::vector<AlVal>{
      fc,
      al_cat(lang, ":", al_if(al_truthy(fc), [&]() { return "unsupported-ok"; }, [&]() { return al_cat("err=", o1); })),
    };
  }
}

/// A reduced Swift/Kotlin fixture keeps native arithmetic typed where the verbatim union fixture cannot.
// local
[[nodiscard]] std::string xar_t18_st_sk_typed_src() {
  return al_cat("(def classify ((x i64)) -> i64 (match x (1 7) ((: _ i64) 8) (_ 9)))\n", "(def opt ((x (? i64))) -> i64 (if-some (y x) y 0))\n", "(def closed ((x (record (:a i64) (:b :opt i64)))) -> i64\n", "  (if-match (record (:a _) (:b :opt _)) x 1 0))\n");
}

/// Run the native-review reproducers for homogeneous maps, optionals, and literal precedence.
// local
[[nodiscard]] std::string xar_t18_st_native_review_src() {
  return al_cat("(def test-map ((x (map sym i64))) -> i64 (if-match (record (:a :opt a 4)) x a 0))\n", "(def test-opt-map ((x (map sym (? i64)))) -> i64 (if-match (record (:a (: a i64)) &open) x a 0))\n", "(def test-multi ((a (? i64)) (b i64)) -> i64 (if-some ((x a) (y (+ x b))) y 0))\n", "(def test-literal ((x (? i64))) -> i64 (match x (1 7) ((: _ i64) 8) (nil 9)))\n");
}

/// Run the same typed cases through native Go and Rust compilers and compare their outputs.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t18_st_native_review(auto td) {
  const auto src = xar_t18_st_native_review_src();
  const auto go_out = xar_t15_test_render(src, "go");
  const auto rs_out = xar_t15_test_render(src, "rust");
  const auto header = "use std::collections::HashMap;\npub type Symbol = &'static str;\nfn sym(s: &'static str) -> Symbol { s }\n";
  const auto tail = al_cat("fn main() { println!(\"{}|{}|{}|{}|{}|{}|{}|{}\", ", "test_map(HashMap::new()), test_map(HashMap::from([(\":a\", 7)])), ", "test_opt_map(HashMap::from([(\":a\", None)])), test_opt_map(HashMap::from([(\":a\", Some(7))])), ", "test_multi(Some(1), 2), test_multi(None, 2), test_literal(Some(1)), test_literal(None)); }");
  const auto driver = al_cat("one, seven := int64(1), int64(7)\n", "fmt.Printf(\"%d|%d|%d|%d|%d|%d|%d|%d\\n\", ", "testMap(map[AlSym]int64{}), testMap(map[AlSym]int64{alSym(\":a\"): 7}), ", "testOptMap(map[AlSym]*int64{alSym(\":a\"): nil}), testOptMap(map[AlSym]*int64{alSym(\":a\"): &seven}), ", "testMulti(&one, 2), testMulti(nil, 2), testLiteral(&one), testLiteral(nil))");
  const auto want = "4|7|0|7|3|0|7|9";
  const auto go_ok = xar_t18_st_run_go(td, "t18gonative", go_out, driver, want);
  const auto rs_ok = xar_t18_st_run_rust(td, "t18_rust_native", header, rs_out, tail, want);
  return al_truthy(xar_st_report(
    "t18-native-review-regressions",
    al_and(go_ok, [&]() -> AlVal { return rs_ok; }),
    xar_st_m_flags("go"(go_ok), "rust"(rs_ok))
  ));
}

/// Self-test 5: Rust live execution + fail-closed mixed nominal check, plus Swift and Kotlin views (with explicit [SKIP]).
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] bool xar_t18_st_static_rust_sk(auto td) {
  const auto s7 = xar_t18_st_sec7_src();
  const auto rsrc = xar_t18_st_rust_typed_src();
  const auto mix_src = "(data A (Aa (v i64)))\n(def m (x) (match x (nil 0) ((Aa n) n)))\n";
  const auto rs_tail = "fn main() { println!(\"{}|{}|{}\", opt_double(OptI64::OptSome(4)), opt_double(OptI64::OptNone), opt_or_zero(OptI64::OptSome(9))); }\n";
  const auto [ok_r, rs_out] = xar_t18_st_try_render(rsrc, "rust");
  const auto [ok_r7, rs7] = xar_t18_st_try_render(s7, "rust");
  const auto [ok_rm, rsm] = xar_t18_st_try_render(mix_src, "rust");
  const auto r_run = al_and(
    ok_r,
    [&]() -> AlVal {
      return (xar_t18_st_no_markers_p(rs_out) &&
        xar_t18_st_run_rust(td, "t18_rust_typed", "", rs_out, rs_tail, "8|-1|9"));
    }
  );
  const auto r7_ok = al_if(al_truthy(ok_r7), [&]() { return al_and(xar_t18_st_no_markers_p(rs7), [&]() -> AlVal { return xar_st_sk_balanced_p(rs7); }); }, [&]() { return xar_t18_st_unsupported_p(rs7, "rust"); });
  const auto rm_fc = al_and(
    (!al_truthy(ok_rm)),
    [&]() -> AlVal {
      return xar_str_contains_p(rsm, "render: mixed nominal match is not supported in rust");
    }
  );
  const auto sw = xar_t18_st_check_sk_lang(td, "t18_swift_typed", xar_t18_st_sk_typed_src(), "swift");
  const auto kt = xar_t18_st_check_sk_lang(td, "t18_kotlin_typed", xar_t18_st_sk_typed_src(), "kotlin");
  const auto sw_fc = xar_t18_st_diag_all(
    s7,
    al_list("swift"),
    "render: optional binding with erased numeric operands is not supported in swift"
  );
  const auto kt_fc = xar_t18_st_diag_all(
    s7,
    al_list("kotlin"),
    "render: optional binding with erased numeric operands is not supported in kotlin"
  );
  const auto ok = al_and(
    r_run,
    [&]() -> AlVal {
      return al_and(
        r7_ok,
        [&]() -> AlVal {
          return al_and(
            rm_fc,
            [&]() -> AlVal {
              return al_and(
                al_at_c<0>(sw),
                [&]() -> AlVal {
                  return al_and(
                    al_at_c<0>(kt),
                    [&]() -> AlVal {
                      return al_and(sw_fc, [&]() -> AlVal { return kt_fc; });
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
  return al_truthy(xar_st_report(
    "t18-static-rust-swift-kotlin",
    ok,
    al_if(al_truthy(ok), [&]() { return "Rust live ADT if-match + sec 7 render/fail-closed + mixed-nominal fail-closed + Swift/Kotlin balanced/deterministic (optional swiftc/kotlinc [SKIP]) ok"; }, [&]() { return al_cat(xar_st_m_flags("rs-run"(r_run), "rs7"(r7_ok), "rs-mix-fc"(rm_fc)), " ", al_at_c<1>(sw), " ", al_at_c<1>(kt)); })
  ));
}

/// Assert that rendering `src` fails closed with `needle` for every language in `langs`.
// local
// effects: !try
[[nodiscard]] bool xar_t18_st_diag_all(std::string src, auto langs, std::string needle) {
  if (al_is_null(langs)) {
    return true;
  } else {
    const auto [ok, msg] = xar_t18_st_try_render(src, al_head(langs));
    if ((!al_truthy(ok)) && al_truthy(xar_str_contains_p(msg, needle))) {
      return xar_t18_st_diag_all(src, al_tail(langs), needle);
    } else {
      return false;
    }
  }
}

/// Verify source-preserving and AST compact views preserve all Wave-T18 forms, re-parse, and are idempotent.
// local
[[nodiscard]] bool xar_t18_st_check_compact() {
  const auto s7 = xar_t18_st_sec7_src();
  const auto ss = xar_t18_st_sem_src();
  const auto c7s = xar_t15_test_render(s7, "compact-src");
  const auto c7a = xar_t15_test_render(s7, "compact-ast");
  const auto c7s2 = xar_t15_test_render(c7s, "compact-src");
  const auto css = xar_t15_test_render(ss, "compact-src");
  const auto csa = xar_t15_test_render(ss, "compact-ast");
  const auto p7s = xar_parse_lisp(c7s);
  const auto p7a = xar_parse_lisp(c7a);
  const auto p7std = xa_std_parse_lisp(c7s);
  const auto pss = xar_parse_lisp(css);
  const auto psa = xar_parse_lisp(csa);
  return (xar_t18_st_no_markers_p(c7s) &&
    xar_t18_st_no_markers_p(c7a) &&
    xar_t18_st_no_markers_p(css) &&
    xar_t18_st_no_markers_p(csa) &&
    al_equal(c7s, c7s2) &&
    (!al_is_null(al_head(p7s))) &&
    (!al_is_null(al_head(p7a))) &&
    (xar_proper_list_len(p7std) == int64_t{6}) &&
    (xar_proper_list_len(al_tail(p7s)) == int64_t{6}) &&
    (!al_is_null(al_head(pss))) &&
    (!al_is_null(al_head(psa))) &&
    al_truthy(xar_t15_test_has_list(
      c7s,
      al_list(
        "(record (:method \"GET\") (:path p) (:timeout :opt tmo 5000))",
        "(: n i64)",
        "(: s str)",
        "(record (:path p) &open)",
        "(if-match (record (:a (: x i64)) &open) v (* x 2) -1)",
        "(if-some ((x a) (y (+ x b))) (list x y) 'none)"
      )
    )) &&
    al_truthy(xar_t15_test_has_list(
      css,
      al_list(
        "(record (:host) (:port p) &open)",
        "(when-some ((x a) ((y i64) (+ x b))) (+ x y))",
        "(when-match (record (:k (: n i64)) &open) v (+ n 1))"
      )
    )) &&
    al_truthy(xar_t15_test_has_list(
      c7a,
      al_list("(record", "(: n i64)", "(: s str)", "(if-match", "(if-some")
    )) &&
    al_truthy(xar_t15_test_has_list(csa, al_list("(when-some", "(when-match"))));
}

/// Verify Contract Section 6 pattern/binding diagnostics and Section 10.2 unsupported-construct diagnostics.
// local
// effects: !try
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18_st_check_diags() {
  const auto dyn4 = al_list("py", "js", "ts", "erl");
  const auto d1 = xar_t18_st_diag_all(
    "(def b (v) (match v ((record (a 1)) 1)))",
    dyn4,
    "Match error: record pattern key must be a keyword symbol, got a"
  );
  const auto d2 = xar_t18_st_diag_all(
    "(def b (v) (match v ((record (:a x) (:a y)) x)))",
    dyn4,
    "Match error: duplicate record pattern key :a"
  );
  const auto d3 = xar_t18_st_diag_all(
    "(def b (v) (match v ((record (:a 1 2)) 1)))",
    dyn4,
    "Match error: malformed record field pattern (:a 1 2), expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"
  );
  const auto d4 = xar_t18_st_diag_all(
    "(def b (v) (match v ((record (:a :opt (cons x y) 1)) x)))",
    dyn4,
    "Match error: record pattern default for :a needs a binder or _ (a refutable pattern cannot follow a default)"
  );
  const auto d5 = xar_t18_st_diag_all(
    "(def b (v) (match v ((record (:t)) 1)))",
    dyn4,
    "Match error: record pattern pun (:t) cannot bind t; write (:t name)"
  );
  const auto d6 = xar_t18_st_diag_all(
    "(def b (v) (match v ((record (:nil)) 1)))",
    dyn4,
    "Match error: record pattern pun (:nil) cannot bind nil; write (:nil name)"
  );
  const auto d7 = xar_t18_st_diag_all(
    "(def b (v) (match v ((record (:a :opt t 1)) 1)))",
    dyn4,
    "Match error: record pattern pun (:a :opt t 1) cannot bind t; write (:a name)"
  );
  const auto d8 = xar_t18_st_diag_all(
    "(def b (v) (match v ((record &open (:a x)) x)))",
    dyn4,
    "Match error: &open must end a record pattern"
  );
  const auto d9 = xar_t18_st_diag_all(
    "(def b (v) (match v ((: x) 1)))",
    dyn4,
    "Match error: type pattern expects (: pattern type), got (: x)"
  );
  const auto d10 = xar_t18_st_diag_all(
    "(def b (v) (if-some (1 v) 1 2))",
    dyn4,
    "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols"
  );
  const auto d11 = xar_t18_st_diag_all(
    "(def b (v) (if-some (x v) 1 2 3))",
    dyn4,
    "if-some: expected at most 1 else expression"
  );
  const auto d12 = xar_t18_st_diag_all(
    "(def b (v) (when-some (t v) 1))",
    dyn4,
    "when-some: expected (var expr) or ((var expr) ...) with valid variable symbols"
  );
  const auto d13 = xar_t18_st_diag_all(
    "(def b (v) (if-match x v))",
    dyn4,
    "if-match: expected (if-match pattern expr then [else])"
  );
  const auto d14 = xar_t18_st_diag_all(
    "(def b (v) (when-match x v))",
    dyn4,
    "when-match: expected (when-match pattern expr body ...)"
  );
  const auto d15 = xar_t18_st_diag_all(
    "(def b (v) (->> v (if-some (x 1) x)))",
    al_list("py", "js", "ts"),
    "Invalid ->> step"
  );
  const auto d16 = xar_t18_st_diag_all(
    "(def b () (recv-match ((record (:a x)) x)))",
    al_list("py", "js", "erl"),
    "render: Wave-T18 recv-match pattern is not supported in "
  );
  const auto ok = al_and(
    d1,
    [&]() -> AlVal {
      return al_and(
        d2,
        [&]() -> AlVal {
          return al_and(
            d3,
            [&]() -> AlVal {
              return al_and(
                d4,
                [&]() -> AlVal {
                  return al_and(
                    d5,
                    [&]() -> AlVal {
                      return al_and(
                        d6,
                        [&]() -> AlVal {
                          return al_and(
                            d7,
                            [&]() -> AlVal {
                              return al_and(
                                d8,
                                [&]() -> AlVal {
                                  return al_and(
                                    d9,
                                    [&]() -> AlVal {
                                      return al_and(
                                        d10,
                                        [&]() -> AlVal {
                                          return al_and(
                                            d11,
                                            [&]() -> AlVal {
                                              return al_and(
                                                d12,
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    d13,
                                                    [&]() -> AlVal {
                                                      return al_and(d14, [&]() -> AlVal { return al_and(d15, [&]() -> AlVal { return d16; }); });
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
  return std::make_tuple(ok, [&]() -> AlVal {
    if (al_truthy(ok)) {
      return "";
    } else {
      return al_cat(xar_st_m_flags(
        "d1"(d1),
        "d2"(d2),
        "d3"(d3),
        "d4"(d4),
        "d5"(d5),
        "d6"(d6),
        "d7"(d7),
        "d8"(d8)
      ), xar_st_m_flags(
        "d9"(d9),
        "d10"(d10),
        "d11"(d11),
        "d12"(d12),
        "d13"(d13),
        "d14"(d14),
        "d15"(d15),
        "d16"(d16)
      ));
    }
  }());
}

/// Self-test 6: compact round-trip (src + ast, re-parse, idempotent) and all Contract Section 6/10.2 diagnostics.
// local
// effects: (!io !try)
[[nodiscard]] bool xar_t18_st_compact_diags() {
  const auto cmp_ok = xar_t18_st_check_compact();
  const auto [diag_ok, diag_detail] = xar_t18_st_check_diags();
  const auto ok = al_and(cmp_ok, [&]() -> AlVal { return diag_ok; });
  return al_truthy(xar_st_report(
    "t18-compact-and-diagnostics",
    ok,
    al_if(al_truthy(ok), [&]() { return "compact src/ast round-trip + idempotence + all Contract sec 6 and sec 10.2 fail-closed diagnostics ok"; }, [&]() { return al_cat(xar_st_m_flags("compact"(cmp_ok), "diagnostics"(diag_ok)), diag_detail); })
  ));
}

/// Exercise review regressions: lexical alias scopes, nested ADT projections, and escaped BEAM symbols.
// local
[[nodiscard]] std::string xar_t18_st_review_src() {
  return al_cat("(def __xar_t18_kind (a b) 9)\n", "(def marker () (__xar_t18_kind 'i64 1))\n", "(def identity (if-some) if-some)\n", "(module One (export test) (type R (record (:a i64)))\n", "  (def test (v) (if-match (: _ R) v 11 12)))\n", "(module Two (export test) (type R (record (:b i64)))\n", "  (def test (v) (if-match (: _ R) v 21 22)))\n", "(data Box (Wrap (x any)))\n", "(def extract (v) (if-match (Wrap (: n i64)) v n 0))\n", "(def nested (v) (if-match (Wrap (record (:x :opt n 42))) v n 0))\n", "(def driver ()\n", "  (list (marker) (identity 7) (one/test (map ':a 4)) (two/test (map ':a 4))\n", "        (extract nil) (extract (Wrap 7)) (nested nil) (nested (Wrap (map)))\n", "        (if-match (: _ bool) 'true 1 0) (if-match (: _ bool) 'false 1 0)\n", "        (if-match (: _ bool) t 1 0)))\n");
}

/// Verify scope and nesting regressions against Python, JS, and Erlang, not only emitted text.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t18_st_review_run(auto td, bool is312) {
  const auto src = xar_t18_st_review_src();
  const auto py = xar_t15_test_render(src, "py");
  const auto js = xar_t15_test_render(src, "js");
  const auto erl = xar_t15_test_render(src, "erl");
  const auto p = xar_t18_st_run_py(
    td,
    "t18-review-py",
    py,
    "print(driver())",
    "[9, 7, 11, 22, 0, 7, 0, 42, 0, 0, 1]",
    is312
  );
  const auto j = xar_st_run_js(
    td,
    "t18-review-js",
    js,
    "console.log(driver().map(String).join(','));",
    "9,7,11,22,0,7,0,42,0,0,1"
  );
  const auto e = xar_st_run_erl(
    td,
    "t18-review-erl",
    erl,
    "alien_mod:driver()",
    "[9,7,11,22,0,7,0,42,0,0,1]"
  );
  return al_truthy(xar_st_report(
    "t18-review-regressions",
    al_and(p, [&]() -> AlVal { return al_and(j, [&]() -> AlVal { return e; }); }),
    xar_st_m_flags("py"(p), "js"(j), "erl"(e))
  ));
}

/// Positive fixture exercising str-disjoint `sym` type patterns across unions, i64 newtypes, and non-binder patterns.
// local
[[nodiscard]] std::string xar_t18_st_sk_sym_src() {
  return al_cat("(type JobReq (record (:kind str) (:path str) (:timeout :opt i64)))\n", "(type EventPayload (or i64 sym (? JobReq)))\n", "(newtype Score i64)\n", "(type ScoreOrSym (or Score sym))\n", "(def describe-payload ((v EventPayload)) -> i64\n", "  (match v (nil 0) ((: n i64) n) ((: tag sym) (len (str tag))) ((record (:path p) &open) 99)))\n", "(def score-or-sym ((v ScoreOrSym)) -> i64\n", "  (match v ((: tag sym) (len (str tag))) (_ 0)))\n", "(def match-sym-t ((v (or i64 sym))) -> i64\n", "  (match v ((: 't sym) 1) (_ 0)))\n", "(def match-sym-or ((v (or i64 sym))) -> i64\n", "  (match v ((: (or t 'hello) sym) 1) (_ 0)))\n");
}

/// Compile and execute the str-disjoint `sym` Swift fixture when `swiftc` is present, else emit `[SKIP]`.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t18_st_run_swift_sym(auto td, std::string code) {
  const auto swb = xar_which_cached("swiftc", td);
  if (al_equal(swb, "")) {
    (void)(xar_skip("swiftc", "t18_swift_sym swift build+run", al_cat(td, "/x")));
    return true;
  } else {
    const auto p = xar_path_join(td, "t18_swift_sym.swift");
    const auto bin = xar_path_join(td, "t18_swift_sym");
    const auto tail = al_cat("\nprint([describePayload(nil), describePayload(Int64(17)), describePayload(\"hello\"), ", "describePayload(true), describePayload([\":path\": \"/jobs\"]), scoreOrSym(\"xy\"), ", "scoreOrSym(Score(val: 7)), matchSymT(true), matchSymT(\"hello\"), matchSymT(Int64(5)), ", "matchSymOr(true), matchSymOr(\"hello\"), matchSymOr(\"other\"), matchSymOr(Int64(5))]", ".map { String($0) }.joined(separator: \"|\"))\n");
    [[maybe_unused]] const auto _w = al_write_file(p, al_cat(code, tail));
    const auto r = al_sys_exec(al_list(swb, p, "-o", bin), "");
    const auto run = al_if((al_head(r) == int64_t{0}), [&]() { return al_sys_exec(al_list(bin), ""); }, [&]() { return r; });
    (void)(xar_safe_unlink(p));
    (void)(xar_safe_unlink(bin));
    return ((al_head(run) == int64_t{0}) &&
      al_equal(xar_trim(al_head(al_tail(run))), "0|17|5|1|99|2|0|1|0|0|1|1|0|0"));
  }
}

/// Compile and execute the str-disjoint `sym` Kotlin fixture when `kotlinc` and `java` are present, else `[SKIP]`.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t18_st_run_kotlin_sym(auto td, std::string code) {
  const auto ktb = xar_which_cached("kotlinc", td);
  const auto java = xar_which_cached("java", td);
  if (al_equal(ktb, "")) {
    (void)(xar_skip("kotlinc", "t18_kotlin_sym kotlin build+run", al_cat(td, "/x")));
    return true;
  } else if (al_equal(java, "")) {
    (void)(xar_skip("java", "t18_kotlin_sym kotlin build+run", al_cat(td, "/x")));
    return true;
  } else {
    const auto p = xar_path_join(td, "t18_kotlin_sym.kt");
    const auto jar = xar_path_join(td, "t18_kotlin_sym.jar");
    const auto tail = al_cat("\nfun main() { println(listOf(describePayload(null), describePayload(17L), ", "describePayload(\"hello\"), describePayload(true), describePayload(mapOf(\":path\" to \"/jobs\")), ", "scoreOrSym(\"xy\"), scoreOrSym(Score(7L)), matchSymT(true), matchSymT(\"hello\"), matchSymT(5L), ", "matchSymOr(true), matchSymOr(\"hello\"), matchSymOr(\"other\"), matchSymOr(5L))", ".joinToString(\"|\")) }\n");
    [[maybe_unused]] const auto _w = al_write_file(p, al_cat(code, tail));
    const auto r = al_sys_exec(al_list(ktb, p, "-include-runtime", "-d", jar), "");
    const auto run = al_if((al_head(r) == int64_t{0}), [&]() { return al_sys_exec(al_list(java, "-jar", jar), ""); }, [&]() { return r; });
    (void)(xar_safe_unlink(p));
    (void)(xar_safe_unlink(jar));
    return ((al_head(run) == int64_t{0}) &&
      al_equal(xar_trim(al_head(al_tail(run))), "0|17|5|1|99|2|0|1|0|0|1|1|0|0"));
  }
}

/// Verify non-binder `(: 't sym)` and `(: (or t 'hello) sym)` compare `v` directly without `__xar_t18_sym_as` narrowing.
// local
// effects: !try
[[nodiscard]] bool xar_t18_st_sk_sym_lit_no_narrow() {
  const auto src = al_cat("(def match-sym-t ((v (or i64 sym))) -> i64 (match v ((: 't sym) 1) (_ 0)))\n", "(def match-sym-or ((v (or i64 sym))) -> i64 (match v ((: (or t 'hello) sym) 1) (_ 0)))\n");
  const auto [sw_ok, sw_out] = xar_t18_st_try_render(src, "swift");
  const auto [kt_ok, kt_out] = xar_t18_st_try_render(src, "kotlin");
  return (al_truthy(sw_ok) &&
    al_truthy(kt_ok) &&
    xar_t18_st_no_markers_p(sw_out) &&
    xar_t18_st_no_markers_p(kt_out) &&
    al_truthy(xar_st_sk_balanced_p(sw_out)) &&
    al_truthy(xar_st_sk_balanced_p(kt_out)) &&
    (!(al_truthy(xar_str_contains_p(sw_out, "if let b = x as? Bool, b { return \"t\" }")))) &&
    (!(al_truthy(xar_str_contains_p(kt_out, "is String -> _x; true -> \"t\"")))) &&
    al_truthy(xar_str_contains_p(sw_out, ", true)")) &&
    al_truthy(xar_str_contains_p(sw_out, ", \"hello\")")) &&
    al_truthy(xar_str_contains_p(kt_out, "== (true as Any?)")) &&
    al_truthy(xar_str_contains_p(kt_out, "== (\"hello\" as Any?)")));
}

/// Assert that every fixture in `srcs` fails closed on `sym` in both Swift and Kotlin.
// local
// effects: !try
[[nodiscard]] bool xar_t18_st_sk_sym_fail_all(auto srcs) {
  if (al_is_null(srcs)) {
    return true;
  } else {
    return (xar_t18_st_diag_all(
        al_head(srcs),
        al_list("swift"),
        "render: type pattern sym is not supported in swift"
      ) &&
      xar_t18_st_diag_all(
        al_head(srcs),
        al_list("kotlin"),
        "render: type pattern sym is not supported in kotlin"
      ) &&
      xar_t18_st_sk_sym_fail_all(al_tail(srcs)));
  }
}

/// Verify fail-closed rejection of `sym` patterns whenever `str`, `bool`, shadowing binders, or type params are possible.
// local
// effects: !try
[[nodiscard]] bool xar_t18_st_sk_sym_fail_closed() {
  return xar_t18_st_sk_sym_fail_all(
    al_list(
      "(def f ((v (or str sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0)))\n",
      "(def f ((v (or bool sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0)))\n",
      "(def f (v) (match v ((: tag sym) (len (str tag))) (_ 0)))\n",
      "(newtype S str)\n(def f ((v (or S sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0)))\n",
      "(def f ((v any)) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0)))\n",
      "(struct T (x i64))\n(def (f T) ((v (or T sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0)))\n",
      "(struct S (x i64))\n(module M (newtype S str) (def f ((v (or S sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0))))\n",
      "(def f ((v (or i64 sym)) (s any)) -> i64 (match s (v (match v ((: tag sym) (len (str tag))) (_ 0)))))\n",
      "(data Box (Box (x any)))\n(def f ((v (or i64 sym)) (b any)) -> i64 (match b ((Box v) (match v ((: tag sym) (len (str tag))) (_ 0))) (_ 0)))\n",
      "(def f ((v (or i64 sym)) (s any)) -> i64 (if-match v s (match v ((: tag sym) (len (str tag))) (_ 0)) 0))\n",
      "(def f ((v (or i64 sym)) (s any)) (when-match v s (match v ((: tag sym) (len (str tag))) (_ 0))))\n",
      "(data Box (Box (x any)))\n(def f ((v (or i64 sym)) (b (or Box sym))) -> i64 (match b ((Box v) (match v ((: tag sym) (len (str tag))) (_ 0))) ((: tag sym) (len (str tag))) (_ 0)))\n",
      "(struct A (x i64))\n(struct (Wrap t) (val t))\n(trait (Show x) (show ((self x) (v (or x sym))) -> i64))\n(impl ((A Show)) (Show (Wrap A)) (def show ((self (Wrap A)) (v (or A sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0))))\n",
      "(struct A (x i64))\n(impl (Show A) (Wrap A) (def show ((self (Wrap A)) (v (or A sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0))))\n",
      "(struct a (x i64))\n(newtype (Wrap a) a)\n(def f ((v (or (Wrap str) sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0)))\n"
    )
  );
}

/// Self-test 9: Swift/Kotlin str-disjoint `sym` patterns render cleanly and fail closed whenever `str` or `bool` is possible.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] bool xar_t18_st_sk_sym_disjoint(auto td) {
  const auto src = xar_t18_st_sk_sym_src();
  const auto [sw_ok, sw_out] = xar_t18_st_try_render(src, "swift");
  const auto [kt_ok, kt_out] = xar_t18_st_try_render(src, "kotlin");
  const auto sw_shape = al_and(
    sw_ok,
    [&]() -> AlVal {
      return al_and(
        xar_t18_st_no_markers_p(sw_out),
        [&]() -> AlVal {
          return al_and(
            xar_st_sk_balanced_p(sw_out),
            [&]() -> AlVal {
              return al_and(
                xar_str_contains_p(
                  sw_out,
                  "if v is String { return true }; if let b = v as? Bool { return b }"
                ),
                [&]() -> AlVal {
                  return xar_str_contains_p(sw_out, "if let b = x as? Bool, b { return \"t\" }");
                }
              );
            }
          );
        }
      );
    }
  );
  const auto kt_shape = al_and(
    kt_ok,
    [&]() -> AlVal {
      return al_and(
        xar_t18_st_no_markers_p(kt_out),
        [&]() -> AlVal {
          return al_and(
            xar_st_sk_balanced_p(kt_out),
            [&]() -> AlVal {
              return al_and(
                xar_str_contains_p(kt_out, "_x is String || _x == true"),
                [&]() -> AlVal {
                  return xar_str_contains_p(kt_out, "is String -> _x; true -> \"t\"");
                }
              );
            }
          );
        }
      );
    }
  );
  const auto lit_ok = xar_t18_st_sk_sym_lit_no_narrow();
  const auto sw_run = al_if(al_truthy(sw_shape), [&]() { return xar_t18_st_run_swift_sym(td, sw_out); }, [&]() { return nullptr; });
  const auto kt_run = al_if(al_truthy(kt_shape), [&]() { return xar_t18_st_run_kotlin_sym(td, kt_out); }, [&]() { return nullptr; });
  const auto fc_ok = xar_t18_st_sk_sym_fail_closed();
  const auto ok = al_and(
    sw_shape,
    [&]() -> AlVal {
      return al_and(
        kt_shape,
        [&]() -> AlVal {
          return al_and(
            lit_ok,
            [&]() -> AlVal {
              return al_and(sw_run, [&]() -> AlVal { return al_and(kt_run, [&]() -> AlVal { return fc_ok; }); });
            }
          );
        }
      );
    }
  );
  return al_truthy(xar_st_report(
    "t18-sk-sym-disjoint",
    ok,
    [&]() -> AlVal {
      if (al_truthy(ok)) {
        return "Swift/Kotlin str-disjoint sym pattern (EventPayload, i64 newtype, non-binder 't/or) renders cleanly; str/bool/shadowed/tvar/impl fail closed";
      } else {
        return xar_st_m_flags(
          "sw"(sw_shape),
          "kt"(kt_shape),
          "lit"(lit_ok),
          "sw-run"(sw_run),
          "kt-run"(kt_run),
          "fc"(fc_ok)
        );
      }
    }()
  ));
}

/// Run all Wave-T18 Pillar A renderer self-tests across all 10 targets (hook into `xar-st-run-one`).
// effects: (!io !fs !exec !try)
[[nodiscard]] bool xar_st_t18(auto td) {
  const auto pyb = xar_t18_st_py_bin(td);
  const auto is312 = xar_t18_st_py312_p(pyb);
  const auto ok1 = xar_t18_st_sec7_dyn(td, al_truthy(is312));
  const auto ok2 = xar_t18_st_sem_dyn(td, al_truthy(is312));
  const auto ok3 = xar_t18_st_static_go(td);
  const auto ok4 = xar_t18_st_static_cpp(td);
  const auto ok5 = xar_t18_st_static_rust_sk(td);
  const auto ok6 = xar_t18_st_compact_diags();
  const auto ok7 = xar_t18_st_review_run(td, al_truthy(is312));
  const auto ok8 = xar_t18_st_native_review(td);
  const auto ok9 = xar_t18_st_sk_sym_disjoint(td);
  return (al_truthy(ok1) &&
    al_truthy(ok2) &&
    al_truthy(ok3) &&
    al_truthy(ok4) &&
    al_truthy(ok5) &&
    al_truthy(ok6) &&
    al_truthy(ok7) &&
    al_truthy(ok8) &&
    al_truthy(ok9));
}

