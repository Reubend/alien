// [Alien pure view (cpp) | 111 fns, 0 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_shr(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a))) >> (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL);
  } else { (void)a; (void)b; return AlVal{}; }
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
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }

[[nodiscard]] AlVal xa_r5x_vex(auto acc, auto mmmmm, auto w, auto l, auto vvvv, auto opc, auto reg, auto rm, auto imm);
[[nodiscard]] AlVal xa_r5x_st32s(auto acc, auto tmp, auto off, auto ws);
[[nodiscard]] AlVal xa_r5x_tr8x8_reg(auto acc);
[[nodiscard]] AlVal xa_r5x_p16(auto a, auto b);
[[nodiscard]] AlVal xa_r5x_vsplat32(auto acc, auto ymm, auto tmp, auto imm);
[[nodiscard]] AlVal xa_r5x_vpair8(auto acc, auto dst, auto a, auto b, auto tmp);
[[nodiscard]] AlVal xa_r5x_vdot8(auto acc, auto dst, auto pa, auto ca, auto pb, auto cb);
[[nodiscard]] AlVal xa_r5x_lpf_vstore_mb(auto acc, auto r);

/// Pack a list of byte integers into a raw byte string.
// local
[[nodiscard]] AlVal xa_r5x_bytes(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xa_r5x_bytes(al_tail(bs), al_cons(al_bytes_byte(al_head(bs)), acc));
  }
}

/// Emit raw x86-64 machine-code bytes onto an xa-asm accumulator.
// local
[[nodiscard]] AlVal xa_r5x_raw(auto acc, auto bs) {
  return xa_asm(acc, ascii(xa_r5x_bytes(bs, nullptr)));
}

/// Compute optional REX prefix (0 if unneeded) for (reg, rm).
// local
[[nodiscard]] AlVal xa_r5x_rex(auto reg, auto rm) {
  const auto r = ((reg >= int64_t{8}) ? int64_t{4} : int64_t{0});
  const auto b = ((rm >= int64_t{8}) ? int64_t{1} : int64_t{0});
  if ((r == int64_t{0}) && (b == int64_t{0})) {
    return int64_t{0};
  } else {
    return (int64_t{64} + r + b);
  }
}

/// Compute reg-reg ModRM byte.
// local
[[nodiscard]] AlVal xa_r5x_mrm(auto reg, auto rm) {
  return (int64_t{192} + (al_mod(reg, int64_t{8}) * int64_t{8}) + al_mod(rm, int64_t{8}));
}

/// Emit legacy `66 [REX] 0F opc dst, src` (reg-reg).
[[nodiscard]] AlVal xa_r5x_sse2(auto acc, auto opc, auto dst, auto src) {
  const auto rex = xa_r5x_rex(dst, src);
  const auto m = xa_r5x_mrm(dst, src);
  return xa_r5x_raw(
    acc,
    al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{102}, int64_t{15}, opc, m); }, [&]() { return al_list(int64_t{102}, rex, int64_t{15}, opc, m); })
  );
}

/// Emit legacy `66 [REX] 0F 38 opc dst, src` (SSSE3 reg-reg, e.g. pshufb=0, pabsw=29).
// local
[[nodiscard]] AlVal xa_r5x_sse38(auto acc, auto opc, auto dst, auto src) {
  const auto rex = xa_r5x_rex(dst, src);
  const auto m = xa_r5x_mrm(dst, src);
  return xa_r5x_raw(
    acc,
    al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{102}, int64_t{15}, int64_t{56}, opc, m); }, [&]() { return al_list(int64_t{102}, rex, int64_t{15}, int64_t{56}, opc, m); })
  );
}

/// Emit legacy `66 [REX.B] 0F opc /ext dst, imm8` (e.g. psrlw=113/2, psraw=113/4, psrad=114/4).
// local
[[nodiscard]] AlVal xa_r5x_sse_imm(auto acc, auto opc, auto ext, auto dst, auto imm) {
  const auto rex = xa_r5x_rex(int64_t{0}, dst);
  const auto m = xa_r5x_mrm(ext, dst);
  return xa_r5x_raw(
    acc,
    al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{102}, int64_t{15}, opc, m, imm); }, [&]() { return al_list(int64_t{102}, rex, int64_t{15}, opc, m, imm); })
  );
}

/// Emit legacy `pfx [REX] 0F opc xmm/[base + disp8]` (base != rsp/rbp/r12/r13; disp=0 uses mod=0).
// local
[[nodiscard]] AlVal xa_r5x_xmm_mem(auto acc, auto pfx, auto opc, auto xmm, auto base, auto disp) {
  const auto rex = xa_r5x_rex(xmm, base);
  const auto m0 = ((al_mod(xmm, int64_t{8}) * int64_t{8}) + al_mod(base, int64_t{8}));
  const auto d = al_mod((disp + int64_t{256}), int64_t{256});
  const auto m = al_if((disp == int64_t{0}), [&]() { return m0; }, [&]() { return (int64_t{64} + m0); });
  const auto tail = al_if((disp == int64_t{0}), [&]() { return al_list(m); }, [&]() { return al_list(m, d); });
  return xa_r5x_raw(
    acc,
    al_if((rex == int64_t{0}), [&]() { return al_cons(pfx, al_cons(int64_t{15}, al_cons(opc, tail))); }, [&]() { return al_cons(pfx, al_cons(rex, al_cons(int64_t{15}, al_cons(opc, tail)))); })
  );
}

/// Emit legacy `movd xmm, [base + disp8]` (base != rsp/rbp/r12/r13; disp=0 uses mod=0).
// local
[[nodiscard]] AlVal xa_r5x_movd_xm(auto acc, auto xmm, auto base, auto disp) {
  return xa_r5x_xmm_mem(acc, int64_t{102}, int64_t{110}, xmm, base, disp);
}

/// Emit legacy `movd [base + disp8], xmm` (base != rsp/rbp/r12/r13).
// local
[[nodiscard]] AlVal xa_r5x_movd_mx(auto acc, auto base, auto disp, auto xmm) {
  return xa_r5x_xmm_mem(acc, int64_t{102}, int64_t{126}, xmm, base, disp);
}

/// Emit legacy `movq xmm, [base + disp8]` (`F3 [REX] 0F 7E`, base != rsp/rbp/r12/r13).
// local
[[nodiscard]] AlVal xa_r5x_movq_xm(auto acc, auto xmm, auto base, auto disp) {
  return xa_r5x_xmm_mem(acc, int64_t{243}, int64_t{126}, xmm, base, disp);
}

/// Emit legacy `movq [base + disp8], xmm` (`66 [REX] 0F D6`, base != rsp/rbp/r12/r13).
[[nodiscard]] AlVal xa_r5x_movq_mx(auto acc, auto base, auto disp, auto xmm) {
  return xa_r5x_xmm_mem(acc, int64_t{102}, int64_t{214}, xmm, base, disp);
}

/// Emit exact 16-bit store `mov [base + disp8], r16` (r < 8, base != rsp/rbp/r12/r13).
// local
[[nodiscard]] AlVal xa_r5x_st16(auto acc, auto base, auto disp, auto r) {
  const auto rex = xa_r5x_rex(r, base);
  const auto m0 = ((al_mod(r, int64_t{8}) * int64_t{8}) + al_mod(base, int64_t{8}));
  const auto d = al_mod((disp + int64_t{256}), int64_t{256});
  if (disp == int64_t{0}) {
    return xa_r5x_raw(
      acc,
      al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{102}, int64_t{137}, m0); }, [&]() { return al_list(int64_t{102}, rex, int64_t{137}, m0); })
    );
  } else {
    return xa_r5x_raw(
      acc,
      al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{102}, int64_t{137}, (int64_t{64} + m0), d); }, [&]() { return al_list(int64_t{102}, rex, int64_t{137}, (int64_t{64} + m0), d); })
    );
  }
}

/// Emit exact 3-byte store of low 24 bits of eax into [base + 0..2] (base != rsp/rbp/r12/r13).
// local
[[nodiscard]] AlVal xa_r5x_st3_eax(auto acc, auto base) {
  return xa_asm(
    xa_r5x_st16(acc, base, int64_t{0}, int64_t{0}),
    shr_ri(int64_t{0}, int64_t{16}),
    mov_mr8(base, int64_t{2}, int64_t{0})
  );
}

/// Emit 3-byte VEX memory instruction (`[base + disp]`, handles all 16 GPRs including rsp/rbp/r12/r13).
// local
[[nodiscard]] AlVal xa_r5x_vmem(auto acc, auto mmmmm, auto l, auto pp, auto opc, auto reg, auto base, auto disp) {
  const auto r_inv = ((reg >= int64_t{8}) ? int64_t{0} : int64_t{128});
  const auto b_inv = ((base >= int64_t{8}) ? int64_t{0} : int64_t{32});
  const auto b1 = (r_inv + int64_t{64} + b_inv + mmmmm);
  const auto b2 = (int64_t{120} + (l * int64_t{4}) + pp);
  const auto b3 = al_mod(base, int64_t{8});
  const auto sib = (b3 == int64_t{4});
  const auto d0 = ((disp == int64_t{0}) && (!(b3 == int64_t{5})));
  const auto d8 = ((!al_truthy(d0)) && (disp >= int64_t{-128}) && (disp <= int64_t{127}));
  const auto modb = [&]() -> AlVal {
    if (al_truthy(d0)) {
      return int64_t{0};
    } else if (al_truthy(d8)) {
      return int64_t{64};
    } else {
      return int64_t{128};
    }
  }();
  const auto mrm = (modb + (al_mod(reg, int64_t{8}) * int64_t{8}) + b3);
  const auto u32 = al_if((disp < int64_t{0}), [&]() { return (disp + int64_t{4294967296LL}); }, [&]() { return disp; });
  const auto tail = [&]() -> AlVal {
    if (al_truthy(d0)) {
      return nullptr;
    } else if (al_truthy(d8)) {
      return al_list(al_mod((disp + int64_t{256}), int64_t{256}));
    } else {
      return al_list(
        al_mod(u32, int64_t{256}),
        al_mod(al_div(u32, int64_t{256}), int64_t{256}),
        al_mod(al_div(u32, int64_t{65536}), int64_t{256}),
        al_mod(al_div(u32, int64_t{16777216}), int64_t{256})
      );
    }
  }();
  const auto ms = al_if(al_truthy(sib), [&]() { return al_cons(mrm, al_cons(int64_t{36}, tail)); }, [&]() { return al_cons(mrm, tail); });
  return xa_r5x_raw(acc, al_cons(int64_t{196}, al_cons(b1, al_cons(b2, al_cons(opc, ms)))));
}

/// Emit 8-pixel IJG YCbCr->RGB24/RGBA32 AVX2 body (ymm0=Y, ymm1=Cb, ymm2=Cr, r9=bpp, rsi=dp; advances rsi).
// local
[[nodiscard]] AlVal xa_r5x_ijg_ycc_body(auto acc, auto lbl_a, auto lbl_d) {
  const auto a0 = xa_r5x_vex(
    xa_r5x_vex(
      acc,
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{250},
      int64_t{1},
      int64_t{8},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{2},
    int64_t{250},
    int64_t{2},
    int64_t{8},
    int64_t{-1}
  );
  const auto a1 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a0,
          int64_t{2},
          int64_t{0},
          int64_t{1},
          int64_t{2},
          int64_t{64},
          int64_t{3},
          int64_t{10},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{3},
        int64_t{254},
        int64_t{3},
        int64_t{9},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{114},
      int64_t{4},
      int64_t{3},
      int64_t{16}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{254},
    int64_t{3},
    int64_t{0},
    int64_t{-1}
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              a1,
              int64_t{2},
              int64_t{0},
              int64_t{1},
              int64_t{1},
              int64_t{64},
              int64_t{4},
              int64_t{11},
              int64_t{-1}
            ),
            int64_t{2},
            int64_t{0},
            int64_t{1},
            int64_t{2},
            int64_t{64},
            int64_t{5},
            int64_t{12},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{4},
          int64_t{254},
          int64_t{4},
          int64_t{5},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{4},
        int64_t{254},
        int64_t{4},
        int64_t{9},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{4},
      int64_t{114},
      int64_t{4},
      int64_t{4},
      int64_t{16}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{254},
    int64_t{4},
    int64_t{0},
    int64_t{-1}
  );
  const auto a3 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a2,
          int64_t{2},
          int64_t{0},
          int64_t{1},
          int64_t{1},
          int64_t{64},
          int64_t{5},
          int64_t{13},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{5},
        int64_t{254},
        int64_t{5},
        int64_t{9},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{114},
      int64_t{4},
      int64_t{5},
      int64_t{16}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{254},
    int64_t{5},
    int64_t{0},
    int64_t{-1}
  );
  const auto a4 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                a3,
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{6},
                int64_t{239},
                int64_t{6},
                int64_t{6},
                int64_t{-1}
              ),
              int64_t{2},
              int64_t{0},
              int64_t{1},
              int64_t{3},
              int64_t{61},
              int64_t{3},
              int64_t{6},
              int64_t{-1}
            ),
            int64_t{2},
            int64_t{0},
            int64_t{1},
            int64_t{3},
            int64_t{57},
            int64_t{3},
            int64_t{14},
            int64_t{-1}
          ),
          int64_t{2},
          int64_t{0},
          int64_t{1},
          int64_t{4},
          int64_t{61},
          int64_t{4},
          int64_t{6},
          int64_t{-1}
        ),
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{4},
        int64_t{57},
        int64_t{4},
        int64_t{14},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{61},
      int64_t{5},
      int64_t{6},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{57},
    int64_t{5},
    int64_t{14},
    int64_t{-1}
  );
  const auto a5 = xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            a4,
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{4},
            int64_t{114},
            int64_t{6},
            int64_t{4},
            int64_t{8}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{5},
          int64_t{114},
          int64_t{6},
          int64_t{5},
          int64_t{16}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{3},
        int64_t{235},
        int64_t{3},
        int64_t{4},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{235},
      int64_t{3},
      int64_t{5},
      int64_t{-1}
    ),
    cmp_ri(int64_t{9}, int64_t{4}),
    jcc("e", lbl_a)
  );
  const auto a6 = xa_r5x_vmem(
    xa_r5x_vex(
      xa_r5x_vmem(
        xa_r5x_vex(
          a5,
          int64_t{2},
          int64_t{0},
          int64_t{1},
          int64_t{3},
          int64_t{0},
          int64_t{3},
          int64_t{15},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{127},
        int64_t{3},
        int64_t{6},
        int64_t{0}
      ),
      int64_t{3},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{57},
      int64_t{3},
      int64_t{4},
      int64_t{1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{2},
    int64_t{127},
    int64_t{4},
    int64_t{6},
    int64_t{12}
  );
  const auto a7 = xa_asm(a6, add_ri(int64_t{6}, int64_t{24}), jmp(lbl_d), label(lbl_a));
  const auto a8 = xa_r5x_vex(
    a7,
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{235},
    int64_t{3},
    int64_t{15},
    int64_t{-1}
  );
  return xa_asm(
    a8,
    vmovdqu_my(int64_t{6}, int64_t{0}, int64_t{3}),
    add_ri(int64_t{6}, int64_t{32}),
    label(lbl_d)
  );
}

/// Emit 8-pair (16-pixel) fancy h2v2 (9:3:3:1) chroma upsample from [b0-1..b0+8] & [b1-1..b1+8] into 16x i16 in `ymm dst`.
/// Uses 4 loads + vpslldq/vpalignr to derive s_cur from s_prev/s_next (0 mid loads!), only xmm3..xmm7 scratch.
// local
[[nodiscard]] AlVal xa_r5x_up420_16(auto acc, auto dst, auto b0, auto b1) {
  const auto a0 = xa_r5x_vmem(
    xa_r5x_vmem(
      acc,
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{48},
      int64_t{3},
      b0,
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{48},
    int64_t{6},
    b1,
    int64_t{-1}
  );
  const auto a1 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        a0,
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{3},
        int64_t{253},
        int64_t{7},
        int64_t{3},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{7},
      int64_t{253},
      int64_t{7},
      int64_t{3},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{7},
    int64_t{253},
    int64_t{3},
    int64_t{6},
    int64_t{-1}
  );
  const auto a4 = xa_r5x_vmem(
    xa_r5x_vmem(
      a1,
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{48},
      int64_t{5},
      b0,
      int64_t{1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{48},
    int64_t{6},
    b1,
    int64_t{1}
  );
  const auto a5 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            a4,
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{5},
            int64_t{253},
            int64_t{7},
            int64_t{5},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{7},
          int64_t{253},
          int64_t{7},
          int64_t{5},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{7},
        int64_t{253},
        int64_t{5},
        int64_t{6},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{4},
      int64_t{115},
      int64_t{7},
      int64_t{3},
      int64_t{12}
    ),
    int64_t{3},
    int64_t{0},
    int64_t{0},
    int64_t{5},
    int64_t{15},
    int64_t{4},
    int64_t{4},
    int64_t{14}
  );
  const auto a6 = xa_r5x_vex(
    xa_r5x_vex(
      a5,
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{4},
      int64_t{253},
      int64_t{6},
      int64_t{4},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{6},
    int64_t{253},
    int64_t{6},
    int64_t{4},
    int64_t{-1}
  );
  const auto a7 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vmem(
        xa_r5x_vex(
          a6,
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{6},
          int64_t{253},
          int64_t{7},
          int64_t{3},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{4},
        int64_t{4},
        int64_t{0}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{7},
      int64_t{253},
      int64_t{7},
      int64_t{4},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{7},
    int64_t{113},
    int64_t{2},
    int64_t{7},
    int64_t{4}
  );
  const auto a8 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vmem(
        xa_r5x_vex(
          a7,
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{6},
          int64_t{253},
          int64_t{6},
          int64_t{5},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{4},
        int64_t{4},
        int64_t{16}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{6},
      int64_t{253},
      int64_t{6},
      int64_t{4},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{6},
    int64_t{113},
    int64_t{2},
    int64_t{6},
    int64_t{4}
  );
  return xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        a8,
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{7},
        int64_t{97},
        int64_t{3},
        int64_t{6},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{7},
      int64_t{105},
      int64_t{4},
      int64_t{6},
      int64_t{-1}
    ),
    int64_t{3},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{56},
    dst,
    int64_t{4},
    int64_t{1}
  );
}

/// Emit 16-pixel 16-bit AVX2 IJG YCbCr->RGB24 body (ymm0=Y u16[16], ymm1=Cb u16[16], ymm2=Cr u16[16], rsi=dp; advances rsi+=48).
/// Constants: ymm8=128 (i16), ymm9=16384 (i32), ymm10=13173 (i16), ymm11=25297 (i16), ymm12=(-11277,-23401) (i16 pairs),
/// ymm13=rg0, ymm14=b0, [rsp+64]=rg1(32B), [rsp+96]=b1(32B). Exact bit-for-bit IJG parity!
// local
[[nodiscard]] AlVal xa_r5x_ijg_ycc16_rgb24(auto acc) {
  const auto a0 = xa_r5x_vex(
    xa_r5x_vex(
      acc,
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{249},
      int64_t{1},
      int64_t{8},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{2},
    int64_t{249},
    int64_t{2},
    int64_t{8},
    int64_t{-1}
  );
  const auto a1 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        a0,
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{11},
        int64_t{3},
        int64_t{10},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{253},
      int64_t{3},
      int64_t{2},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{253},
    int64_t{3},
    int64_t{0},
    int64_t{-1}
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        a1,
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{11},
        int64_t{5},
        int64_t{11},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{253},
      int64_t{5},
      int64_t{1},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{253},
    int64_t{5},
    int64_t{0},
    int64_t{-1}
  );
  const auto a3 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a2,
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{1},
          int64_t{97},
          int64_t{6},
          int64_t{2},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{105},
        int64_t{7},
        int64_t{2},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{6},
      int64_t{245},
      int64_t{6},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{7},
    int64_t{245},
    int64_t{7},
    int64_t{12},
    int64_t{-1}
  );
  const auto a4 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              a3,
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{6},
              int64_t{254},
              int64_t{6},
              int64_t{9},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{7},
            int64_t{254},
            int64_t{7},
            int64_t{9},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{6},
          int64_t{114},
          int64_t{4},
          int64_t{6},
          int64_t{15}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{7},
        int64_t{114},
        int64_t{4},
        int64_t{7},
        int64_t{15}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{6},
      int64_t{107},
      int64_t{4},
      int64_t{7},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{253},
    int64_t{4},
    int64_t{0},
    int64_t{-1}
  );
  const auto a5 = xa_r5x_vex(
    xa_r5x_vex(
      a4,
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{103},
      int64_t{3},
      int64_t{4},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{103},
    int64_t{5},
    int64_t{5},
    int64_t{-1}
  );
  const auto a6 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        a5,
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{3},
        int64_t{0},
        int64_t{6},
        int64_t{13},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{0},
      int64_t{7},
      int64_t{14},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{6},
    int64_t{235},
    int64_t{6},
    int64_t{7},
    int64_t{-1}
  );
  const auto a7 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_asm(
          a6,
          vmovdqu_ym(int64_t{4}, int64_t{4}, int64_t{64}),
          vmovdqu_ym(int64_t{7}, int64_t{4}, int64_t{96})
        ),
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{3},
        int64_t{0},
        int64_t{3},
        int64_t{4},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{0},
      int64_t{5},
      int64_t{7},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{235},
    int64_t{3},
    int64_t{5},
    int64_t{-1}
  );
  const auto a8 = xa_r5x_vmem(
    xa_r5x_vex(
      xa_r5x_vmem(
        xa_r5x_vex(
          xa_r5x_vmem(
            xa_r5x_vmem(
              a7,
              int64_t{1},
              int64_t{0},
              int64_t{2},
              int64_t{127},
              int64_t{6},
              int64_t{6},
              int64_t{0}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{214},
            int64_t{3},
            int64_t{6},
            int64_t{16}
          ),
          int64_t{3},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{57},
          int64_t{6},
          int64_t{4},
          int64_t{1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{127},
        int64_t{4},
        int64_t{6},
        int64_t{24}
      ),
      int64_t{3},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{57},
      int64_t{3},
      int64_t{7},
      int64_t{1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{214},
    int64_t{7},
    int64_t{6},
    int64_t{40}
  );
  return xa_asm(a8, add_ri(int64_t{6}, int64_t{48}));
}

/// Emit 4-pair fancy h2v2 (9:3:3:1) chroma upsample from [b0-1] and [b1-1] into 8x i32 in `ymm dst`.
// local
[[nodiscard]] AlVal xa_r5x_up420_8(auto acc, auto dst, auto b0, auto b1) {
  const auto a0 = xa_r5x_vmem(
    xa_r5x_vmem(
      acc,
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{48},
      int64_t{3},
      b0,
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{48},
    int64_t{4},
    b1,
    int64_t{-1}
  );
  const auto a1 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                a0,
                int64_t{1},
                int64_t{0},
                int64_t{0},
                int64_t{3},
                int64_t{253},
                int64_t{5},
                int64_t{3},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{0},
              int64_t{5},
              int64_t{253},
              int64_t{5},
              int64_t{3},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{5},
            int64_t{253},
            int64_t{3},
            int64_t{4},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{4},
          int64_t{115},
          int64_t{3},
          int64_t{3},
          int64_t{2}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{5},
        int64_t{115},
        int64_t{3},
        int64_t{3},
        int64_t{4}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{4},
      int64_t{253},
      int64_t{6},
      int64_t{4},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{6},
    int64_t{253},
    int64_t{6},
    int64_t{4},
    int64_t{-1}
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vmem(
        xa_r5x_vex(
          a1,
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{6},
          int64_t{253},
          int64_t{7},
          int64_t{3},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{4},
        int64_t{4},
        int64_t{0}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{7},
      int64_t{253},
      int64_t{7},
      int64_t{4},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{7},
    int64_t{113},
    int64_t{2},
    int64_t{7},
    int64_t{4}
  );
  const auto a3 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vmem(
        xa_r5x_vex(
          a2,
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{6},
          int64_t{253},
          int64_t{6},
          int64_t{5},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{4},
        int64_t{4},
        int64_t{16}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{6},
      int64_t{253},
      int64_t{6},
      int64_t{4},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{6},
    int64_t{113},
    int64_t{2},
    int64_t{6},
    int64_t{4}
  );
  return xa_r5x_vex(
    xa_r5x_vex(
      a3,
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{7},
      int64_t{97},
      int64_t{7},
      int64_t{6},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{51},
    dst,
    int64_t{7},
    int64_t{-1}
  );
}

/// Emit simultaneous 256-bit AVX2 fancy 4:2:0 upsample for BOTH U (r1,r10 -> ymm1) and V (r12,r13 -> ymm2) in 1 pass!
// local
[[nodiscard]] AlVal xa_r5x_up420_uv16(auto acc) {
  const auto a0 = xa_r5x_vex(
    xa_r5x_vmem(
      xa_r5x_vmem(
        acc,
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{48},
        int64_t{3},
        int64_t{1},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{48},
      int64_t{6},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{3},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{56},
    int64_t{3},
    int64_t{6},
    int64_t{1}
  );
  const auto a1 = xa_r5x_vex(
    xa_r5x_vmem(
      xa_r5x_vmem(
        a0,
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{48},
        int64_t{4},
        int64_t{10},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{48},
      int64_t{6},
      int64_t{13},
      int64_t{-1}
    ),
    int64_t{3},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{56},
    int64_t{4},
    int64_t{6},
    int64_t{1}
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        a1,
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{3},
        int64_t{253},
        int64_t{7},
        int64_t{3},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{7},
      int64_t{253},
      int64_t{7},
      int64_t{3},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{7},
    int64_t{253},
    int64_t{3},
    int64_t{4},
    int64_t{-1}
  );
  const auto a3 = xa_r5x_vex(
    xa_r5x_vmem(
      xa_r5x_vmem(
        a2,
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{48},
        int64_t{5},
        int64_t{1},
        int64_t{1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{48},
      int64_t{6},
      int64_t{12},
      int64_t{1}
    ),
    int64_t{3},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{56},
    int64_t{5},
    int64_t{6},
    int64_t{1}
  );
  const auto a4 = xa_r5x_vex(
    xa_r5x_vmem(
      xa_r5x_vmem(
        a3,
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{48},
        int64_t{4},
        int64_t{10},
        int64_t{1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{48},
      int64_t{6},
      int64_t{13},
      int64_t{1}
    ),
    int64_t{3},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{56},
    int64_t{4},
    int64_t{6},
    int64_t{1}
  );
  const auto a5 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            a4,
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{5},
            int64_t{253},
            int64_t{7},
            int64_t{5},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{7},
          int64_t{253},
          int64_t{7},
          int64_t{5},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{7},
        int64_t{253},
        int64_t{5},
        int64_t{4},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{4},
      int64_t{115},
      int64_t{7},
      int64_t{3},
      int64_t{12}
    ),
    int64_t{3},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{15},
    int64_t{4},
    int64_t{4},
    int64_t{14}
  );
  const auto a6 = xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        a5,
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{4},
        int64_t{253},
        int64_t{6},
        int64_t{4},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{6},
      int64_t{253},
      int64_t{6},
      int64_t{4},
      int64_t{-1}
    ),
    vmovdqu_ym(int64_t{4}, int64_t{4}, int64_t{0})
  );
  const auto a7 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        a6,
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{6},
        int64_t{253},
        int64_t{7},
        int64_t{3},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{7},
      int64_t{253},
      int64_t{7},
      int64_t{4},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{7},
    int64_t{113},
    int64_t{2},
    int64_t{7},
    int64_t{4}
  );
  const auto a8 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        a7,
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{6},
        int64_t{253},
        int64_t{6},
        int64_t{5},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{6},
      int64_t{253},
      int64_t{6},
      int64_t{4},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{6},
    int64_t{113},
    int64_t{2},
    int64_t{6},
    int64_t{4}
  );
  return xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a8,
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{7},
          int64_t{97},
          int64_t{3},
          int64_t{6},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{7},
        int64_t{105},
        int64_t{4},
        int64_t{6},
        int64_t{-1}
      ),
      int64_t{3},
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{70},
      int64_t{1},
      int64_t{4},
      int64_t{32}
    ),
    int64_t{3},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{70},
    int64_t{2},
    int64_t{4},
    int64_t{49}
  );
}

/// Emit flt 10 bpp=5 (Fused 1-pass 16-pixel 16-bit AVX2 vpmulhuw VP8 Fancy 4:2:0 Upsampling + exact libwebp VP8YuvToRgb_C -> RGBA8!).
// local
[[nodiscard]] AlVal xa_r5x_vp8_fancy_onto(auto acc) {
  const auto vf0 = xa_asm(
    acc,
    label("Lr5c_vp8_fancy"),
    push(int64_t{3}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    sub_ri(int64_t{4}, int64_t{136}),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{11}),
    mov_rr(int64_t{3}, int64_t{8}),
    add_ri(int64_t{3}, int64_t{1}),
    shr_ri(int64_t{3}, int64_t{1}),
    mov_rr(int64_t{11}, int64_t{3}),
    sub_ri(int64_t{11}, int64_t{2}),
    cmp_ri(int64_t{11}, int64_t{8}),
    jcc("l", "Lr5c_vf_z"),
    and_ri(int64_t{11}, int64_t{-8}),
    shl_ri(int64_t{11}, int64_t{1}),
    mov_rr(int64_t{0}, int64_t{8}),
    sub_ri(int64_t{0}, int64_t{2}),
    cmp_ri(int64_t{0}, int64_t{16}),
    jcc("l", "Lr5c_vf_z"),
    and_ri(int64_t{0}, int64_t{-16}),
    cmp_rr(int64_t{0}, int64_t{11}),
    cmovcc("l", int64_t{11}, int64_t{0}),
    mov_rr(int64_t{14}, int64_t{11})
  );
  const auto vf1 = xa_r5x_vsplat32(
    xa_r5x_vsplat32(
      xa_r5x_vsplat32(
        xa_r5x_vsplat32(
          xa_r5x_vsplat32(
            xa_r5x_vsplat32(
              xa_r5x_vsplat32(
                xa_r5x_vsplat32(
                  xa_asm(
                    xa_r5x_vsplat32(
                      xa_r5x_st32s(
                        xa_r5x_st32s(
                          vf0,
                          int64_t{0},
                          int64_t{0},
                          sexp(int64_t{524296}, int64_t{524296}, int64_t{524296}, int64_t{524296})
                        ),
                        int64_t{0},
                        int64_t{16},
                        sexp(int64_t{524296}, int64_t{524296}, int64_t{524296}, int64_t{524296})
                      ),
                      int64_t{7},
                      int64_t{0},
                      xa_r5x_p16(int64_t{17685}, int64_t{17685})
                    ),
                    vmovdqu_my(int64_t{4}, int64_t{64}, int64_t{7})
                  ),
                  int64_t{8},
                  int64_t{0},
                  xa_r5x_p16(int64_t{19077}, int64_t{19077})
                ),
                int64_t{9},
                int64_t{0},
                xa_r5x_p16(int64_t{26149}, int64_t{26149})
              ),
              int64_t{10},
              int64_t{0},
              xa_r5x_p16(int64_t{-14234}, int64_t{-14234})
            ),
            int64_t{11},
            int64_t{0},
            xa_r5x_p16(int64_t{6419}, int64_t{6419})
          ),
          int64_t{12},
          int64_t{0},
          xa_r5x_p16(int64_t{13320}, int64_t{13320})
        ),
        int64_t{13},
        int64_t{0},
        xa_r5x_p16(int64_t{8708}, int64_t{8708})
      ),
      int64_t{14},
      int64_t{0},
      xa_r5x_p16(int64_t{255}, int64_t{255})
    ),
    int64_t{15},
    int64_t{0},
    xa_r5x_p16(int64_t{33050}, int64_t{33050})
  );
  const auto vf2 = xa_asm(
    vf1,
    add_ri(int64_t{2}, int64_t{2}),
    add_ri(int64_t{6}, int64_t{8}),
    xor_rr(int64_t{7}, int64_t{7}),
    cmp_ri(int64_t{9}, int64_t{14}),
    jcc("ne", "Lr5c_vf_npl"),
    mov_rm(int64_t{10}, int64_t{1}, int64_t{8}),
    mov_rm(int64_t{12}, int64_t{1}, int64_t{16}),
    mov_rm(int64_t{13}, int64_t{1}, int64_t{24}),
    mov_rm(int64_t{1}, int64_t{1}, int64_t{0}),
    add_ri(int64_t{1}, int64_t{1}),
    add_ri(int64_t{10}, int64_t{1}),
    add_ri(int64_t{12}, int64_t{1}),
    add_ri(int64_t{13}, int64_t{1}),
    jmp("Lr5c_vf_lp"),
    label("Lr5c_vf_npl"),
    add_ri(int64_t{1}, int64_t{1}),
    cmp_ri(int64_t{9}, int64_t{15}),
    jcc("e", "Lr5c_vf_dir"),
    mov_rr(int64_t{10}, int64_t{1}),
    add_rr(int64_t{10}, int64_t{3}),
    mov_rr(int64_t{12}, int64_t{10}),
    add_rr(int64_t{12}, int64_t{3}),
    mov_rr(int64_t{13}, int64_t{12}),
    add_rr(int64_t{13}, int64_t{3}),
    jmp("Lr5c_vf_lp"),
    label("Lr5c_vf_dir"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{96}),
    mov_rr(int64_t{7}, int64_t{0}),
    shr_ri(int64_t{7}, int64_t{4}),
    and_ri(int64_t{7}, int64_t{3}),
    shr_ri(int64_t{0}, int64_t{8}),
    mov_rr(int64_t{10}, int64_t{1}),
    cmp_ri(int64_t{7}, int64_t{1}),
    jcc("ne", "Lr5c_vf_dm"),
    add_rr(int64_t{10}, int64_t{0}),
    jmp("Lr5c_vf_dv"),
    label("Lr5c_vf_dm"),
    cmp_ri(int64_t{7}, int64_t{2}),
    jcc("ne", "Lr5c_vf_dv"),
    sub_rr(int64_t{10}, int64_t{0}),
    label("Lr5c_vf_dv"),
    mov_rr(int64_t{3}, int64_t{0}),
    shl_ri(int64_t{3}, int64_t{3}),
    shl_ri(int64_t{0}, int64_t{1}),
    add_rr(int64_t{3}, int64_t{0}),
    mov_rr(int64_t{12}, int64_t{1}),
    add_rr(int64_t{12}, int64_t{3}),
    mov_rr(int64_t{13}, int64_t{10}),
    add_rr(int64_t{13}, int64_t{3}),
    cmp_ri(int64_t{7}, int64_t{3}),
    jcc("e", "Lr5c_vf_nr"),
    label("Lr5c_vf_lp")
  );
  const auto vf2b = xa_asm(xa_r5x_up420_uv16(vf2), jmp("Lr5c_vf_cv"), label("Lr5c_vf_nr"));
  const auto vf2n = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vmem(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vmem(
                  vf2b,
                  int64_t{2},
                  int64_t{0},
                  int64_t{1},
                  int64_t{48},
                  int64_t{3},
                  int64_t{1},
                  int64_t{0}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{0},
                int64_t{3},
                int64_t{105},
                int64_t{4},
                int64_t{3},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{0},
              int64_t{3},
              int64_t{97},
              int64_t{3},
              int64_t{3},
              int64_t{-1}
            ),
            int64_t{3},
            int64_t{0},
            int64_t{1},
            int64_t{3},
            int64_t{56},
            int64_t{1},
            int64_t{4},
            int64_t{1}
          ),
          int64_t{2},
          int64_t{0},
          int64_t{1},
          int64_t{48},
          int64_t{3},
          int64_t{12},
          int64_t{0}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{3},
        int64_t{105},
        int64_t{4},
        int64_t{3},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{3},
      int64_t{97},
      int64_t{3},
      int64_t{3},
      int64_t{-1}
    ),
    int64_t{3},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{56},
    int64_t{2},
    int64_t{4},
    int64_t{1}
  );
  const auto vf3 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vmem(
          xa_asm(vf2n, label("Lr5c_vf_cv")),
          int64_t{2},
          int64_t{1},
          int64_t{1},
          int64_t{48},
          int64_t{0},
          int64_t{2},
          int64_t{0}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{113},
        int64_t{6},
        int64_t{0},
        int64_t{8}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{113},
      int64_t{6},
      int64_t{1},
      int64_t{8}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{2},
    int64_t{113},
    int64_t{6},
    int64_t{2},
    int64_t{8}
  );
  const auto vf4 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            vf3,
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{0},
            int64_t{228},
            int64_t{0},
            int64_t{8},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{2},
          int64_t{228},
          int64_t{3},
          int64_t{9},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{253},
        int64_t{4},
        int64_t{10},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{253},
      int64_t{3},
      int64_t{4},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{113},
    int64_t{4},
    int64_t{3},
    int64_t{6}
  );
  const auto vf5 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              vf4,
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{1},
              int64_t{228},
              int64_t{4},
              int64_t{11},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{2},
            int64_t{228},
            int64_t{5},
            int64_t{12},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{253},
          int64_t{6},
          int64_t{13},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{6},
        int64_t{249},
        int64_t{6},
        int64_t{4},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{6},
      int64_t{249},
      int64_t{4},
      int64_t{5},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{113},
    int64_t{4},
    int64_t{4},
    int64_t{6}
  );
  const auto vf6 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_asm(vf5, vmovdqu_ym(int64_t{7}, int64_t{4}, int64_t{64})),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{1},
          int64_t{228},
          int64_t{5},
          int64_t{15},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{5},
        int64_t{249},
        int64_t{5},
        int64_t{7},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{237},
      int64_t{5},
      int64_t{5},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{113},
    int64_t{4},
    int64_t{5},
    int64_t{6}
  );
  const auto vf7 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  vf6,
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  int64_t{3},
                  int64_t{103},
                  int64_t{3},
                  int64_t{5},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{4},
                int64_t{103},
                int64_t{4},
                int64_t{14},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{3},
              int64_t{96},
              int64_t{6},
              int64_t{4},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{3},
            int64_t{104},
            int64_t{7},
            int64_t{4},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{6},
          int64_t{97},
          int64_t{1},
          int64_t{7},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{6},
        int64_t{105},
        int64_t{2},
        int64_t{7},
        int64_t{-1}
      ),
      int64_t{3},
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{70},
      int64_t{3},
      int64_t{2},
      int64_t{32}
    ),
    int64_t{3},
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{70},
    int64_t{4},
    int64_t{2},
    int64_t{49}
  );
  return xa_asm(
    vf7,
    vmovdqu_my(int64_t{6}, int64_t{0}, int64_t{3}),
    vmovdqu_my(int64_t{6}, int64_t{32}, int64_t{4}),
    add_ri(int64_t{2}, int64_t{16}),
    add_ri(int64_t{1}, int64_t{8}),
    add_ri(int64_t{10}, int64_t{8}),
    add_ri(int64_t{12}, int64_t{8}),
    add_ri(int64_t{13}, int64_t{8}),
    add_ri(int64_t{6}, int64_t{64}),
    sub_ri(int64_t{11}, int64_t{16}),
    jcc("e", "Lr5c_vf_ok"),
    cmp_ri(int64_t{7}, int64_t{3}),
    jcc("ne", "Lr5c_vf_lp"),
    jmp("Lr5c_vf_nr"),
    label("Lr5c_vf_ok"),
    test_ri(int64_t{8}, int64_t{1}),
    jcc("ne", "Lr5c_vf_ret"),
    cmp_ri(int64_t{8}, int64_t{20}),
    jcc("b", "Lr5c_vf_ret"),
    mov_rr(int64_t{0}, int64_t{8}),
    sub_ri(int64_t{0}, int64_t{4}),
    cmp_rr(int64_t{14}, int64_t{0}),
    jcc("ae", "Lr5c_vf_ret"),
    mov_rr(int64_t{3}, int64_t{14}),
    add_ri(int64_t{3}, int64_t{20}),
    sub_rr(int64_t{3}, int64_t{8}),
    cmp_ri(int64_t{3}, int64_t{0}),
    jcc("le", "Lr5c_vf_ret"),
    sub_rr(int64_t{2}, int64_t{3}),
    mov_rr(int64_t{11}, int64_t{3}),
    shl_ri(int64_t{11}, int64_t{2}),
    sub_rr(int64_t{6}, int64_t{11}),
    shr_ri(int64_t{3}, int64_t{1}),
    sub_rr(int64_t{1}, int64_t{3}),
    sub_rr(int64_t{10}, int64_t{3}),
    sub_rr(int64_t{12}, int64_t{3}),
    sub_rr(int64_t{13}, int64_t{3}),
    mov_rr(int64_t{14}, int64_t{0}),
    mov_ri(int64_t{11}, int64_t{16}),
    cmp_ri(int64_t{7}, int64_t{3}),
    jcc("ne", "Lr5c_vf_lp"),
    jmp("Lr5c_vf_nr"),
    label("Lr5c_vf_ret"),
    mov_rr(int64_t{0}, int64_t{14}),
    jmp("Lr5c_vf_dn"),
    label("Lr5c_vf_z"),
    xor_rr(int64_t{0}, int64_t{0}),
    label("Lr5c_vf_dn"),
    vzeroupper(),
    add_ri(int64_t{4}, int64_t{136}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    jmp(int64_t{29})
  );
}

// local
[[nodiscard]] AlVal xa_r5x_color_ycc_onto(auto acc) {
  const auto v0 = xa_asm(
    acc,
    label("Lr5c_vp8_yuv"),
    cmp_ri(int64_t{8}, int64_t{8}),
    jcc("b", int64_t{28}),
    sub_ri(int64_t{4}, int64_t{72}),
    mov_rr(int64_t{11}, int64_t{8}),
    and_ri(int64_t{11}, int64_t{-8}),
    mov_mr(int64_t{4}, int64_t{64}, int64_t{11}),
    mov_rr(int64_t{10}, int64_t{1}),
    add_rr(int64_t{10}, int64_t{8})
  );
  const auto v1 = xa_r5x_vsplat32(
    xa_r5x_vsplat32(
      xa_r5x_vsplat32(
        xa_r5x_vsplat32(
          xa_r5x_vsplat32(
            xa_r5x_vsplat32(
              xa_r5x_vsplat32(
                xa_r5x_vsplat32(v0, int64_t{8}, int64_t{0}, int64_t{19077}),
                int64_t{9},
                int64_t{0},
                int64_t{26149}
              ),
              int64_t{10},
              int64_t{0},
              int64_t{-14234}
            ),
            int64_t{11},
            int64_t{0},
            int64_t{6419}
          ),
          int64_t{12},
          int64_t{0},
          int64_t{13320}
        ),
        int64_t{13},
        int64_t{0},
        int64_t{8708}
      ),
      int64_t{14},
      int64_t{0},
      int64_t{33050}
    ),
    int64_t{15},
    int64_t{0},
    int64_t{-17685}
  );
  const auto v2 = xa_asm(
    xa_r5x_vsplat32(
      xa_asm(
        xa_r5x_vsplat32(v1, int64_t{7}, int64_t{0}, int64_t{255}),
        vmovdqu_my(int64_t{4}, int64_t{0}, int64_t{7})
      ),
      int64_t{7},
      int64_t{0},
      int64_t{-16777216}
    ),
    vmovdqu_my(int64_t{4}, int64_t{32}, int64_t{7}),
    label("Lr5c_vp8_lp")
  );
  const auto v3 = xa_r5x_vmem(
    xa_r5x_vmem(
      xa_r5x_vmem(
        v2,
        int64_t{2},
        int64_t{1},
        int64_t{1},
        int64_t{49},
        int64_t{0},
        int64_t{2},
        int64_t{0}
      ),
      int64_t{2},
      int64_t{1},
      int64_t{1},
      int64_t{49},
      int64_t{1},
      int64_t{1},
      int64_t{0}
    ),
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{49},
    int64_t{2},
    int64_t{10},
    int64_t{0}
  );
  const auto v4 = xa_r5x_vex(
    xa_r5x_vex(
      v3,
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{64},
      int64_t{0},
      int64_t{8},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{114},
    int64_t{2},
    int64_t{0},
    int64_t{8}
  );
  const auto v5 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            v4,
            int64_t{2},
            int64_t{0},
            int64_t{1},
            int64_t{2},
            int64_t{64},
            int64_t{3},
            int64_t{9},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{3},
          int64_t{114},
          int64_t{2},
          int64_t{3},
          int64_t{8}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{3},
        int64_t{254},
        int64_t{3},
        int64_t{0},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{254},
      int64_t{3},
      int64_t{10},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{114},
    int64_t{4},
    int64_t{3},
    int64_t{6}
  );
  const auto v6 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  v5,
                  int64_t{2},
                  int64_t{0},
                  int64_t{1},
                  int64_t{1},
                  int64_t{64},
                  int64_t{4},
                  int64_t{11},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{4},
                int64_t{114},
                int64_t{2},
                int64_t{4},
                int64_t{8}
              ),
              int64_t{2},
              int64_t{0},
              int64_t{1},
              int64_t{2},
              int64_t{64},
              int64_t{5},
              int64_t{12},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{5},
            int64_t{114},
            int64_t{2},
            int64_t{5},
            int64_t{8}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{250},
          int64_t{4},
          int64_t{4},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{4},
        int64_t{250},
        int64_t{4},
        int64_t{5},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{4},
      int64_t{254},
      int64_t{4},
      int64_t{13},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{114},
    int64_t{4},
    int64_t{4},
    int64_t{6}
  );
  const auto v7 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            v6,
            int64_t{2},
            int64_t{0},
            int64_t{1},
            int64_t{1},
            int64_t{64},
            int64_t{5},
            int64_t{14},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{5},
          int64_t{114},
          int64_t{2},
          int64_t{5},
          int64_t{8}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{5},
        int64_t{254},
        int64_t{5},
        int64_t{0},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{254},
      int64_t{5},
      int64_t{15},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{114},
    int64_t{4},
    int64_t{5},
    int64_t{6}
  );
  const auto v8 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_asm(
                xa_r5x_vex(
                  v7,
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  int64_t{6},
                  int64_t{239},
                  int64_t{6},
                  int64_t{6},
                  int64_t{-1}
                ),
                vmovdqu_ym(int64_t{7}, int64_t{4}, int64_t{0})
              ),
              int64_t{2},
              int64_t{0},
              int64_t{1},
              int64_t{3},
              int64_t{61},
              int64_t{3},
              int64_t{6},
              int64_t{-1}
            ),
            int64_t{2},
            int64_t{0},
            int64_t{1},
            int64_t{3},
            int64_t{57},
            int64_t{3},
            int64_t{7},
            int64_t{-1}
          ),
          int64_t{2},
          int64_t{0},
          int64_t{1},
          int64_t{4},
          int64_t{61},
          int64_t{4},
          int64_t{6},
          int64_t{-1}
        ),
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{4},
        int64_t{57},
        int64_t{4},
        int64_t{7},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{61},
      int64_t{5},
      int64_t{6},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{57},
    int64_t{5},
    int64_t{7},
    int64_t{-1}
  );
  const auto v9 = xa_r5x_vex(
    xa_asm(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              v8,
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{4},
              int64_t{114},
              int64_t{6},
              int64_t{4},
              int64_t{8}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{5},
            int64_t{114},
            int64_t{6},
            int64_t{5},
            int64_t{16}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{3},
          int64_t{235},
          int64_t{3},
          int64_t{4},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{3},
        int64_t{235},
        int64_t{3},
        int64_t{5},
        int64_t{-1}
      ),
      vmovdqu_ym(int64_t{7}, int64_t{4}, int64_t{32})
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{235},
    int64_t{3},
    int64_t{7},
    int64_t{-1}
  );
  const auto v10 = xa_asm(
    v9,
    vmovdqu_my(int64_t{6}, int64_t{0}, int64_t{3}),
    add_ri(int64_t{2}, int64_t{8}),
    add_ri(int64_t{1}, int64_t{8}),
    add_ri(int64_t{10}, int64_t{8}),
    add_ri(int64_t{6}, int64_t{32}),
    sub_ri(int64_t{11}, int64_t{8}),
    jcc("ne", "Lr5c_vp8_lp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{64}),
    add_ri(int64_t{4}, int64_t{72}),
    vzeroupper(),
    jmp(int64_t{29})
  );
  const auto vf7 = xa_r5x_vp8_fancy_onto(v10);
  const auto c0 = xa_asm(
    vf7,
    label("Lr5c_ycc"),
    mov_rr(int64_t{0}, int64_t{11}),
    and_ri(int64_t{0}, int64_t{15}),
    cmp_ri(int64_t{0}, int64_t{2}),
    jcc("ne", int64_t{28}),
    cmp_ri(int64_t{7}, int64_t{9}),
    jcc("ne", "Lr5c_ycc_chk"),
    cmp_ri(int64_t{9}, int64_t{5}),
    jcc("e", "Lr5c_vp8_yuv"),
    label("Lr5c_ycc_chk"),
    cmp_ri(int64_t{9}, int64_t{5}),
    jcc("e", "Lr5c_vp8_fancy"),
    cmp_ri(int64_t{9}, int64_t{14}),
    jcc("e", "Lr5c_vp8_fancy"),
    cmp_ri(int64_t{9}, int64_t{15}),
    jcc("e", "Lr5c_vp8_fancy"),
    cmp_ri(int64_t{9}, int64_t{3}),
    jcc("e", "Lr5c_ycc_ok"),
    cmp_ri(int64_t{9}, int64_t{4}),
    jcc("e", "Lr5c_ycc_ok"),
    cmp_ri(int64_t{9}, int64_t{11}),
    jcc("e", "Lr5c_ycc_ok"),
    cmp_ri(int64_t{9}, int64_t{12}),
    jcc("ne", int64_t{28}),
    label("Lr5c_ycc_ok"),
    push(int64_t{3}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    sub_ri(int64_t{4}, int64_t{136}),
    mov_rr(int64_t{0}, int64_t{11}),
    shl_ri(int64_t{0}, int64_t{8}),
    mov_mr(int64_t{4}, int64_t{128}, int64_t{0})
  );
  const auto c0b = xa_asm(
    c0,
    cmp_ri(int64_t{7}, int64_t{10}),
    jcc("ne", "Lr5c_8px_init"),
    cmp_ri(int64_t{9}, int64_t{3}),
    jcc("e", "Lr5c_16_ok"),
    cmp_ri(int64_t{9}, int64_t{11}),
    jcc("e", "Lr5c_16_ok"),
    cmp_ri(int64_t{9}, int64_t{12}),
    jcc("ne", "Lr5c_8px_init"),
    label("Lr5c_16_ok"),
    mov_rr(int64_t{3}, int64_t{8}),
    add_ri(int64_t{3}, int64_t{1}),
    shr_ri(int64_t{3}, int64_t{1}),
    mov_rr(int64_t{11}, int64_t{3}),
    sub_ri(int64_t{11}, int64_t{2}),
    cmp_ri(int64_t{11}, int64_t{8}),
    jcc("l", "Lr5c_8px_init"),
    and_ri(int64_t{11}, int64_t{-8}),
    shl_ri(int64_t{11}, int64_t{1}),
    mov_rr(int64_t{0}, int64_t{8}),
    sub_ri(int64_t{0}, int64_t{4}),
    cmp_ri(int64_t{0}, int64_t{16}),
    jcc("l", "Lr5c_8px_init"),
    and_ri(int64_t{0}, int64_t{-16}),
    cmp_rr(int64_t{0}, int64_t{11}),
    cmovcc("l", int64_t{11}, int64_t{0}),
    mov_rr(int64_t{14}, int64_t{11})
  );
  const auto c0c = xa_r5x_vsplat32(
    xa_r5x_vsplat32(
      xa_r5x_vsplat32(
        xa_r5x_vsplat32(
          xa_r5x_vsplat32(
            xa_r5x_st32s(
              xa_r5x_st32s(
                c0b,
                int64_t{0},
                int64_t{0},
                sexp(int64_t{524296}, int64_t{524296}, int64_t{524296}, int64_t{524296})
              ),
              int64_t{0},
              int64_t{16},
              sexp(int64_t{458759}, int64_t{458759}, int64_t{458759}, int64_t{458759})
            ),
            int64_t{8},
            int64_t{0},
            xa_r5x_p16(int64_t{128}, int64_t{128})
          ),
          int64_t{9},
          int64_t{0},
          int64_t{16384}
        ),
        int64_t{10},
        int64_t{0},
        xa_r5x_p16(int64_t{13173}, int64_t{13173})
      ),
      int64_t{11},
      int64_t{0},
      xa_r5x_p16(int64_t{25297}, int64_t{25297})
    ),
    int64_t{12},
    int64_t{0},
    xa_r5x_p16(int64_t{-11277}, int64_t{-23401})
  );
  const auto c0d = xa_r5x_vex(
    xa_r5x_vmem(
      xa_r5x_st32s(
        c0c,
        int64_t{0},
        int64_t{32},
        sexp(int64_t{25167872}, int64_t{167936009}, int64_t{-2146761856}, int64_t{92277764})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{111},
      int64_t{13},
      int64_t{4},
      int64_t{32}
    ),
    int64_t{3},
    int64_t{0},
    int64_t{1},
    int64_t{13},
    int64_t{56},
    int64_t{13},
    int64_t{13},
    int64_t{1}
  );
  const auto c0e = xa_r5x_vex(
    xa_r5x_vmem(
      xa_r5x_st32s(
        c0d,
        int64_t{0},
        int64_t{32},
        sexp(
          int64_t{-2147450752},
          int64_t{-2139094656},
          int64_t{58753026},
          int64_t{-2147188608}
        )
      ),
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{111},
      int64_t{14},
      int64_t{4},
      int64_t{32}
    ),
    int64_t{3},
    int64_t{0},
    int64_t{1},
    int64_t{14},
    int64_t{56},
    int64_t{14},
    int64_t{14},
    int64_t{1}
  );
  const auto c0f = xa_asm(
    xa_r5x_vex(
      xa_r5x_vmem(
        xa_r5x_st32s(
          c0e,
          int64_t{0},
          int64_t{64},
          sexp(
            int64_t{235307021},
            int64_t{-2146498688},
            int64_t{-2139062144},
            int64_t{-2139062144}
          )
        ),
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{0},
        int64_t{4},
        int64_t{64}
      ),
      int64_t{3},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{56},
      int64_t{0},
      int64_t{0},
      int64_t{1}
    ),
    vmovdqu_my(int64_t{4}, int64_t{64}, int64_t{0})
  );
  const auto c0g = xa_asm(
    xa_r5x_vex(
      xa_r5x_vmem(
        xa_r5x_st32s(
          c0f,
          int64_t{0},
          int64_t{96},
          sexp(
            int64_t{-2139093632},
            int64_t{125861894},
            int64_t{-2139062144},
            int64_t{-2139062144}
          )
        ),
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{0},
        int64_t{4},
        int64_t{96}
      ),
      int64_t{3},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{56},
      int64_t{0},
      int64_t{0},
      int64_t{1}
    ),
    vmovdqu_my(int64_t{4}, int64_t{96}, int64_t{0}),
    add_ri(int64_t{2}, int64_t{2}),
    add_ri(int64_t{6}, int64_t{6}),
    cmp_ri(int64_t{9}, int64_t{12}),
    jcc("ne", "Lr5c_16_npl"),
    mov_rm(int64_t{10}, int64_t{1}, int64_t{8}),
    mov_rm(int64_t{12}, int64_t{1}, int64_t{16}),
    mov_rm(int64_t{13}, int64_t{1}, int64_t{24}),
    mov_rm(int64_t{1}, int64_t{1}, int64_t{0}),
    add_ri(int64_t{1}, int64_t{1}),
    add_ri(int64_t{10}, int64_t{1}),
    add_ri(int64_t{12}, int64_t{1}),
    add_ri(int64_t{13}, int64_t{1}),
    jmp("Lr5c_420_16lp"),
    label("Lr5c_16_npl"),
    add_ri(int64_t{1}, int64_t{1}),
    cmp_ri(int64_t{9}, int64_t{11}),
    jcc("e", "Lr5c_16_dir"),
    mov_rr(int64_t{10}, int64_t{1}),
    add_rr(int64_t{10}, int64_t{3}),
    mov_rr(int64_t{12}, int64_t{10}),
    add_rr(int64_t{12}, int64_t{3}),
    mov_rr(int64_t{13}, int64_t{12}),
    add_rr(int64_t{13}, int64_t{3}),
    jmp("Lr5c_420_16lp"),
    label("Lr5c_16_dir"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{128}),
    mov_rr(int64_t{3}, int64_t{0}),
    shr_ri(int64_t{3}, int64_t{16}),
    mov_rr(int64_t{12}, int64_t{3}),
    shl_ri(int64_t{12}, int64_t{3}),
    add_rr(int64_t{12}, int64_t{1}),
    shr_ri(int64_t{0}, int64_t{12}),
    and_ri(int64_t{0}, int64_t{3}),
    mov_rr(int64_t{10}, int64_t{1}),
    mov_rr(int64_t{13}, int64_t{12}),
    cmp_ri(int64_t{0}, int64_t{1}),
    jcc("ne", "Lr5c_16_dm2"),
    add_rr(int64_t{10}, int64_t{3}),
    add_rr(int64_t{13}, int64_t{3}),
    jmp("Lr5c_420_16lp"),
    label("Lr5c_16_dm2"),
    cmp_ri(int64_t{0}, int64_t{2}),
    jcc("ne", "Lr5c_420_16lp"),
    sub_rr(int64_t{10}, int64_t{3}),
    sub_rr(int64_t{13}, int64_t{3}),
    label("Lr5c_420_16lp")
  );
  const auto c0h = xa_asm(
    xa_r5x_ijg_ycc16_rgb24(
      xa_r5x_vmem(
        xa_r5x_up420_16(
          xa_r5x_up420_16(c0g, int64_t{1}, int64_t{1}, int64_t{10}),
          int64_t{2},
          int64_t{12},
          int64_t{13}
        ),
        int64_t{2},
        int64_t{1},
        int64_t{1},
        int64_t{48},
        int64_t{0},
        int64_t{2},
        int64_t{0}
      )
    ),
    add_ri(int64_t{2}, int64_t{16}),
    add_ri(int64_t{1}, int64_t{8}),
    add_ri(int64_t{10}, int64_t{8}),
    add_ri(int64_t{12}, int64_t{8}),
    add_ri(int64_t{13}, int64_t{8}),
    sub_ri(int64_t{11}, int64_t{16}),
    jcc("ne", "Lr5c_420_16lp"),
    mov_rr(int64_t{0}, int64_t{14}),
    jmp("Lr5c_done"),
    label("Lr5c_8px_init"),
    cmp_ri(int64_t{9}, int64_t{11}),
    jcc("e", "Lr5c_zero"),
    cmp_ri(int64_t{9}, int64_t{12}),
    jcc("e", "Lr5c_zero")
  );
  const auto c1 = xa_r5x_vsplat32(
    xa_r5x_vsplat32(
      xa_r5x_vsplat32(
        xa_r5x_vsplat32(
          xa_r5x_vsplat32(
            xa_r5x_vsplat32(
              xa_r5x_vsplat32(c0h, int64_t{8}, int64_t{0}, int64_t{128}),
              int64_t{9},
              int64_t{0},
              int64_t{32768}
            ),
            int64_t{10},
            int64_t{0},
            int64_t{91881}
          ),
          int64_t{11},
          int64_t{0},
          int64_t{-22554}
        ),
        int64_t{12},
        int64_t{0},
        int64_t{-46802}
      ),
      int64_t{13},
      int64_t{0},
      int64_t{116130}
    ),
    int64_t{14},
    int64_t{0},
    int64_t{255}
  );
  const auto c2 = xa_asm(c1, cmp_ri(int64_t{9}, int64_t{4}), jcc("e", "Lr5c_mka"));
  const auto c3 = xa_asm(
    xa_r5x_vex(
      xa_r5x_vmem(
        xa_r5x_st32s(
          c2,
          int64_t{0},
          int64_t{32},
          sexp(int64_t{67240192}, int64_t{151520773}, int64_t{235736074}, int64_t{2155905152LL})
        ),
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{15},
        int64_t{4},
        int64_t{32}
      ),
      int64_t{3},
      int64_t{0},
      int64_t{1},
      int64_t{15},
      int64_t{56},
      int64_t{15},
      int64_t{15},
      int64_t{1}
    ),
    jmp("Lr5c_mkd"),
    label("Lr5c_mka")
  );
  const auto c4 = xa_asm(
    xa_r5x_vsplat32(c3, int64_t{15}, int64_t{0}, int64_t{-16777216}),
    label("Lr5c_mkd"),
    cmp_ri(int64_t{7}, int64_t{10}),
    jcc("e", "Lr5c_420_init"),
    mov_rr(int64_t{11}, int64_t{8}),
    cmp_ri(int64_t{9}, int64_t{3}),
    jcc("ne", "Lr5c_444_c"),
    sub_ri(int64_t{11}, int64_t{2}),
    label("Lr5c_444_c"),
    cmp_ri(int64_t{11}, int64_t{8}),
    jcc("l", "Lr5c_zero"),
    and_ri(int64_t{11}, int64_t{-8}),
    mov_rr(int64_t{14}, int64_t{11}),
    mov_rr(int64_t{10}, int64_t{1}),
    add_rr(int64_t{10}, int64_t{8}),
    label("Lr5c_444_lp")
  );
  const auto c5 = xa_r5x_ijg_ycc_body(
    xa_r5x_vmem(
      xa_r5x_vmem(
        xa_r5x_vmem(
          c4,
          int64_t{2},
          int64_t{1},
          int64_t{1},
          int64_t{49},
          int64_t{0},
          int64_t{2},
          int64_t{0}
        ),
        int64_t{2},
        int64_t{1},
        int64_t{1},
        int64_t{49},
        int64_t{1},
        int64_t{1},
        int64_t{0}
      ),
      int64_t{2},
      int64_t{1},
      int64_t{1},
      int64_t{49},
      int64_t{2},
      int64_t{10},
      int64_t{0}
    ),
    "Lr5c_444_a",
    "Lr5c_444_d"
  );
  const auto c6 = xa_asm(
    c5,
    add_ri(int64_t{2}, int64_t{8}),
    add_ri(int64_t{1}, int64_t{8}),
    add_ri(int64_t{10}, int64_t{8}),
    sub_ri(int64_t{11}, int64_t{8}),
    jcc("ne", "Lr5c_444_lp"),
    mov_rr(int64_t{0}, int64_t{14}),
    jmp("Lr5c_done"),
    label("Lr5c_420_init"),
    mov_rr(int64_t{3}, int64_t{8}),
    add_ri(int64_t{3}, int64_t{1}),
    shr_ri(int64_t{3}, int64_t{1}),
    mov_rr(int64_t{11}, int64_t{3}),
    sub_ri(int64_t{11}, int64_t{4}),
    cmp_ri(int64_t{11}, int64_t{4}),
    jcc("l", "Lr5c_zero"),
    and_ri(int64_t{11}, int64_t{-4}),
    shl_ri(int64_t{11}, int64_t{1}),
    mov_rr(int64_t{0}, int64_t{8}),
    sub_ri(int64_t{0}, int64_t{2}),
    cmp_ri(int64_t{9}, int64_t{3}),
    jcc("ne", "Lr5c_420_m"),
    sub_ri(int64_t{0}, int64_t{2}),
    label("Lr5c_420_m"),
    cmp_ri(int64_t{0}, int64_t{8}),
    jcc("l", "Lr5c_zero"),
    and_ri(int64_t{0}, int64_t{-8}),
    cmp_rr(int64_t{0}, int64_t{11}),
    cmovcc("l", int64_t{11}, int64_t{0}),
    mov_rr(int64_t{14}, int64_t{11})
  );
  const auto c7 = xa_asm(
    xa_r5x_st32s(
      xa_r5x_st32s(
        c6,
        int64_t{0},
        int64_t{0},
        sexp(int64_t{524296}, int64_t{524296}, int64_t{524296}, int64_t{524296})
      ),
      int64_t{0},
      int64_t{16},
      sexp(int64_t{458759}, int64_t{458759}, int64_t{458759}, int64_t{458759})
    ),
    add_ri(int64_t{2}, int64_t{2}),
    add_rr(int64_t{6}, int64_t{9}),
    add_rr(int64_t{6}, int64_t{9}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rr(int64_t{10}, int64_t{1}),
    add_rr(int64_t{10}, int64_t{3}),
    mov_rr(int64_t{12}, int64_t{10}),
    add_rr(int64_t{12}, int64_t{3}),
    mov_rr(int64_t{13}, int64_t{12}),
    add_rr(int64_t{13}, int64_t{3}),
    label("Lr5c_420_lp")
  );
  const auto c8 = xa_r5x_ijg_ycc_body(
    xa_r5x_vmem(
      xa_r5x_up420_8(
        xa_r5x_up420_8(c7, int64_t{1}, int64_t{1}, int64_t{10}),
        int64_t{2},
        int64_t{12},
        int64_t{13}
      ),
      int64_t{2},
      int64_t{1},
      int64_t{1},
      int64_t{49},
      int64_t{0},
      int64_t{2},
      int64_t{0}
    ),
    "Lr5c_420_a",
    "Lr5c_420_d"
  );
  const auto c9 = xa_asm(
    c8,
    add_ri(int64_t{2}, int64_t{8}),
    add_ri(int64_t{1}, int64_t{4}),
    add_ri(int64_t{10}, int64_t{4}),
    add_ri(int64_t{12}, int64_t{4}),
    add_ri(int64_t{13}, int64_t{4}),
    sub_ri(int64_t{11}, int64_t{8}),
    jcc("ne", "Lr5c_420_lp"),
    mov_rr(int64_t{0}, int64_t{14}),
    jmp("Lr5c_done"),
    label("Lr5c_zero"),
    xor_rr(int64_t{0}, int64_t{0}),
    label("Lr5c_done"),
    vzeroupper(),
    add_ri(int64_t{4}, int64_t{136}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    jmp(int64_t{29})
  );
  return c9;
}

/// Emit 8-pixel RGB24 -> (Y in [ydst], Cb in ymm6, Cr in ymm7) using 4x 16-bit AVX2 vpmaddwd (masks at [rsp+mbase..mbase+95]).
// local
[[nodiscard]] AlVal xa_r5x_rgb8_to_ycc(auto acc, auto src, auto ydst, auto mbase) {
  const auto a0 = xa_r5x_vmem(
    xa_r5x_vmem(
      acc,
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{111},
      int64_t{0},
      src,
      int64_t{0}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{2},
    int64_t{126},
    int64_t{1},
    src,
    int64_t{16}
  );
  const auto a1 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vmem(
          xa_r5x_vex(
            xa_r5x_vmem(
              a0,
              int64_t{1},
              int64_t{0},
              int64_t{2},
              int64_t{111},
              int64_t{2},
              int64_t{4},
              mbase
            ),
            int64_t{2},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{3},
            int64_t{2},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{2},
          int64_t{111},
          int64_t{2},
          int64_t{4},
          (mbase + int64_t{16})
        ),
        int64_t{2},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{4},
        int64_t{2},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{3},
      int64_t{235},
      int64_t{3},
      int64_t{4},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{48},
    int64_t{3},
    int64_t{3},
    int64_t{-1}
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vmem(
          xa_r5x_vex(
            xa_r5x_vmem(
              a1,
              int64_t{1},
              int64_t{0},
              int64_t{2},
              int64_t{111},
              int64_t{2},
              int64_t{4},
              (mbase + int64_t{32})
            ),
            int64_t{2},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{4},
            int64_t{2},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{2},
          int64_t{111},
          int64_t{2},
          int64_t{4},
          (mbase + int64_t{48})
        ),
        int64_t{2},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{5},
        int64_t{2},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{4},
      int64_t{235},
      int64_t{4},
      int64_t{5},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{48},
    int64_t{4},
    int64_t{4},
    int64_t{-1}
  );
  const auto a3 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vmem(
          xa_r5x_vex(
            xa_r5x_vmem(
              a2,
              int64_t{1},
              int64_t{0},
              int64_t{2},
              int64_t{111},
              int64_t{2},
              int64_t{4},
              (mbase + int64_t{64})
            ),
            int64_t{2},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{5},
            int64_t{2},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{2},
          int64_t{111},
          int64_t{2},
          int64_t{4},
          (mbase + int64_t{80})
        ),
        int64_t{2},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{6},
        int64_t{2},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{5},
      int64_t{235},
      int64_t{5},
      int64_t{6},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{48},
    int64_t{5},
    int64_t{5},
    int64_t{-1}
  );
  const auto ap = xa_r5x_vpair8(
    xa_r5x_vpair8(
      xa_r5x_vpair8(a3, int64_t{14}, int64_t{3}, int64_t{4}, int64_t{0}),
      int64_t{6},
      int64_t{5},
      int64_t{4},
      int64_t{0}
    ),
    int64_t{2},
    int64_t{4},
    int64_t{5},
    int64_t{0}
  );
  const auto a4 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            ap,
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{14},
            int64_t{245},
            int64_t{0},
            int64_t{8},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{6},
          int64_t{245},
          int64_t{1},
          int64_t{9},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{254},
        int64_t{0},
        int64_t{1},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{254},
      int64_t{0},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{114},
    int64_t{2},
    int64_t{0},
    int64_t{16}
  );
  const auto a5 = xa_r5x_vmem(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a4,
          int64_t{2},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{43},
          int64_t{0},
          int64_t{0},
          int64_t{-1}
        ),
        int64_t{3},
        int64_t{1},
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{216}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{103},
      int64_t{0},
      int64_t{0},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{214},
    int64_t{0},
    ydst,
    int64_t{0}
  );
  const auto a6 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              a5,
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{14},
              int64_t{245},
              int64_t{6},
              int64_t{10},
              int64_t{-1}
            ),
            int64_t{2},
            int64_t{0},
            int64_t{1},
            int64_t{0},
            int64_t{51},
            int64_t{1},
            int64_t{5},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{1},
          int64_t{114},
          int64_t{6},
          int64_t{1},
          int64_t{15}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{6},
        int64_t{254},
        int64_t{6},
        int64_t{1},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{6},
      int64_t{254},
      int64_t{6},
      int64_t{13},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{6},
    int64_t{114},
    int64_t{2},
    int64_t{6},
    int64_t{16}
  );
  const auto a7 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              a6,
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{2},
              int64_t{245},
              int64_t{7},
              int64_t{11},
              int64_t{-1}
            ),
            int64_t{2},
            int64_t{0},
            int64_t{1},
            int64_t{0},
            int64_t{51},
            int64_t{1},
            int64_t{3},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{1},
          int64_t{114},
          int64_t{6},
          int64_t{1},
          int64_t{15}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{7},
        int64_t{254},
        int64_t{7},
        int64_t{1},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{7},
      int64_t{254},
      int64_t{7},
      int64_t{13},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{7},
    int64_t{114},
    int64_t{2},
    int64_t{7},
    int64_t{16}
  );
  return a7;
}

/// Emit fused AVX2 flt 11 (RGB24 pair -> Y0, Y1, h2v2 Cb, h2v2 Cr with IJG +1/+2 bias).
// local
[[nodiscard]] AlVal xa_r5x_color_rgb420_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("Lr5c_rgb420"),
    mov_rr(int64_t{0}, int64_t{11}),
    and_ri(int64_t{0}, int64_t{15}),
    cmp_ri(int64_t{0}, int64_t{2}),
    jcc("ne", int64_t{28}),
    cmp_ri(int64_t{9}, int64_t{3}),
    jcc("e", "Lr5c_rgb420_ok"),
    cmp_ri(int64_t{9}, int64_t{11}),
    jcc("ne", int64_t{28}),
    label("Lr5c_rgb420_ok"),
    cmp_ri(int64_t{8}, int64_t{8}),
    jcc("b", int64_t{28}),
    push(int64_t{3}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    sub_ri(int64_t{4}, int64_t{216}),
    mov_rr(int64_t{14}, int64_t{8}),
    and_ri(int64_t{14}, int64_t{-8}),
    cmp_ri(int64_t{9}, int64_t{11}),
    jcc("e", "Lr5c_rgb420_dir"),
    mov_rr(int64_t{11}, int64_t{14}),
    mov_rr(int64_t{10}, int64_t{6}),
    add_rr(int64_t{10}, int64_t{8}),
    mov_rr(int64_t{12}, int64_t{10}),
    add_rr(int64_t{12}, int64_t{8}),
    mov_rr(int64_t{0}, int64_t{8}),
    shr_ri(int64_t{0}, int64_t{1}),
    mov_rr(int64_t{13}, int64_t{12}),
    add_rr(int64_t{13}, int64_t{0}),
    jmp("Lr5c_rgb420_c"),
    label("Lr5c_rgb420_dir"),
    mov_rr(int64_t{3}, int64_t{11}),
    shr_ri(int64_t{3}, int64_t{8}),
    mov_rr(int64_t{0}, int64_t{11}),
    shr_ri(int64_t{0}, int64_t{4}),
    and_ri(int64_t{0}, int64_t{7}),
    mov_rr(int64_t{10}, int64_t{6}),
    add_rr(int64_t{10}, int64_t{3}),
    mov_ri(int64_t{12}, int64_t{16}),
    sub_rr(int64_t{12}, int64_t{0}),
    sub_rr(int64_t{12}, int64_t{0}),
    imul_rr(int64_t{12}, int64_t{3}),
    add_rr(int64_t{12}, int64_t{6}),
    mov_rr(int64_t{13}, int64_t{3}),
    shr_ri(int64_t{13}, int64_t{1}),
    imul_rr(int64_t{13}, int64_t{0}),
    add_rr(int64_t{12}, int64_t{13}),
    mov_rr(int64_t{13}, int64_t{3}),
    shl_ri(int64_t{13}, int64_t{2}),
    add_rr(int64_t{13}, int64_t{12}),
    mov_rr(int64_t{11}, int64_t{14}),
    label("Lr5c_rgb420_c")
  );
  const auto a1 = xa_r5x_st32s(
    xa_r5x_st32s(
      xa_r5x_st32s(
        xa_r5x_st32s(
          xa_r5x_st32s(
            xa_r5x_st32s(
              xa_r5x_st32s(
                a0,
                int64_t{0},
                int64_t{0},
                sexp(
                  int64_t{151388928},
                  int64_t{2155876108LL},
                  int64_t{2155905152LL},
                  int64_t{2155905152LL}
                )
              ),
              int64_t{0},
              int64_t{16},
              sexp(
                int64_t{2155905152LL},
                int64_t{84050048},
                int64_t{2155905152LL},
                int64_t{2155905152LL}
              )
            ),
            int64_t{0},
            int64_t{32},
            sexp(
              int64_t{168231937},
              int64_t{2155905037LL},
              int64_t{2155905152LL},
              int64_t{2155905152LL}
            )
          ),
          int64_t{0},
          int64_t{48},
          sexp(
            int64_t{2155905152LL},
            int64_t{100860032},
            int64_t{2155905152LL},
            int64_t{2155905152LL}
          )
        ),
        int64_t{0},
        int64_t{64},
        sexp(
          int64_t{185074946},
          int64_t{2155905038LL},
          int64_t{2155905152LL},
          int64_t{2155905152LL}
        )
      ),
      int64_t{0},
      int64_t{80},
      sexp(
        int64_t{2155905152LL},
        int64_t{117703040},
        int64_t{2155905152LL},
        int64_t{2155905152LL}
      )
    ),
    int64_t{0},
    int64_t{96},
    sexp(int64_t{1}, int64_t{2}, int64_t{1}, int64_t{2})
  );
  const auto a2 = xa_r5x_vsplat32(
    xa_r5x_vsplat32(
      xa_r5x_vsplat32(
        xa_r5x_vsplat32(
          xa_r5x_vsplat32(
            xa_r5x_vsplat32(a1, int64_t{8}, int64_t{0}, xa_r5x_p16(int64_t{19595}, int64_t{5703})),
            int64_t{9},
            int64_t{0},
            xa_r5x_p16(int64_t{7471}, int64_t{32767})
          ),
          int64_t{10},
          int64_t{0},
          xa_r5x_p16(int64_t{-11059}, int64_t{-21709})
        ),
        int64_t{11},
        int64_t{0},
        xa_r5x_p16(int64_t{-27439}, int64_t{-5329})
      ),
      int64_t{12},
      int64_t{0},
      int64_t{32768}
    ),
    int64_t{13},
    int64_t{0},
    int64_t{8421375}
  );
  const auto a3 = xa_asm(a2, label("Lr5c_rgb420_lp"));
  const auto a4 = xa_asm(
    xa_r5x_rgb8_to_ycc(a3, int64_t{2}, int64_t{6}, int64_t{0}),
    vmovdqu_my(int64_t{4}, int64_t{112}, int64_t{6}),
    vmovdqu_my(int64_t{4}, int64_t{144}, int64_t{7})
  );
  const auto a5 = xa_asm(
    xa_r5x_rgb8_to_ycc(a4, int64_t{1}, int64_t{10}, int64_t{0}),
    vmovdqu_ym(int64_t{0}, int64_t{4}, int64_t{112}),
    vmovdqu_ym(int64_t{1}, int64_t{4}, int64_t{144})
  );
  const auto a6 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              a5,
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{0},
              int64_t{254},
              int64_t{0},
              int64_t{6},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{1},
            int64_t{254},
            int64_t{1},
            int64_t{7},
            int64_t{-1}
          ),
          int64_t{2},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{2},
          int64_t{0},
          int64_t{0},
          int64_t{-1}
        ),
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{2},
        int64_t{1},
        int64_t{1},
        int64_t{-1}
      ),
      int64_t{3},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{216}
    ),
    int64_t{3},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{216}
  );
  const auto a7 = xa_r5x_vmem(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vmem(
              a6,
              int64_t{1},
              int64_t{0},
              int64_t{2},
              int64_t{111},
              int64_t{2},
              int64_t{4},
              int64_t{96}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{254},
            int64_t{0},
            int64_t{2},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{114},
          int64_t{2},
          int64_t{0},
          int64_t{2}
        ),
        int64_t{2},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{43},
        int64_t{0},
        int64_t{0},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{103},
      int64_t{0},
      int64_t{0},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{126},
    int64_t{0},
    int64_t{12},
    int64_t{0}
  );
  const auto a8 = xa_r5x_vmem(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            a7,
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{1},
            int64_t{254},
            int64_t{1},
            int64_t{2},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{1},
          int64_t{114},
          int64_t{2},
          int64_t{1},
          int64_t{2}
        ),
        int64_t{2},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{43},
        int64_t{1},
        int64_t{1},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{103},
      int64_t{1},
      int64_t{1},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{126},
    int64_t{1},
    int64_t{13},
    int64_t{0}
  );
  return xa_asm(
    a8,
    add_ri(int64_t{2}, int64_t{24}),
    add_ri(int64_t{1}, int64_t{24}),
    add_ri(int64_t{6}, int64_t{8}),
    add_ri(int64_t{10}, int64_t{8}),
    add_ri(int64_t{12}, int64_t{4}),
    add_ri(int64_t{13}, int64_t{4}),
    sub_ri(int64_t{11}, int64_t{8}),
    jcc("ne", "Lr5c_rgb420_lp"),
    mov_rr(int64_t{0}, int64_t{14}),
    vzeroupper(),
    add_ri(int64_t{4}, int64_t{216}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    jmp(int64_t{29})
  );
}

/// Emit 3-byte VEX reg-reg instruction (`pp=66`, `imm < 0` omits imm8).
// local
[[nodiscard]] AlVal xa_r5x_vex(auto acc, auto mmmmm, auto w, auto l, auto vvvv, auto opc, auto reg, auto rm, auto imm) {
  const auto r_inv = ((reg >= int64_t{8}) ? int64_t{0} : int64_t{128});
  const auto b_inv = ((rm >= int64_t{8}) ? int64_t{0} : int64_t{32});
  const auto b1 = (r_inv + int64_t{64} + b_inv + mmmmm);
  const auto b2 = ((w * int64_t{128}) + ((int64_t{15} - vvvv) * int64_t{8}) + (l * int64_t{4}) + int64_t{1});
  const auto m = xa_r5x_mrm(reg, rm);
  return xa_r5x_raw(
    acc,
    al_if((imm < int64_t{0}), [&]() { return al_list(int64_t{196}, b1, b2, opc, m); }, [&]() { return al_list(int64_t{196}, b1, b2, opc, m, imm); })
  );
}

/// Store a list of 32-bit words to [rsp + off] using scratch GPR tmp and load into xmm.
// local
[[nodiscard]] AlVal xa_r5x_st32s(auto acc, auto tmp, auto off, auto ws) {
  if (al_is_null(ws)) {
    return acc;
  } else {
    return xa_r5x_st32s(
      xa_asm(acc, mov_ri(tmp, al_head(ws)), mov_mr32(int64_t{4}, off, tmp)),
      tmp,
      (off + int64_t{4}),
      al_tail(ws)
    );
  }
}

/// Materialize a 128-bit constant on [rsp + off] and load into xmm.
// local
[[nodiscard]] AlVal xa_r5x_ld128(auto acc, auto xmm, auto tmp, auto off, auto ws) {
  return xa_asm(xa_r5x_st32s(acc, tmp, off, ws), movdqu_xm(xmm, int64_t{4}, off));
}

/// Emit 4x i32 splat of 32-bit immediate into xmm using scratch GPR tmp and [rsp + off].
// local
[[nodiscard]] AlVal xa_r5x_splat32(auto acc, auto xmm, auto tmp, auto imm) {
  return xa_asm(
    xa_r5x_sse2(xa_asm(acc, mov_ri(tmp, imm)), int64_t{110}, xmm, tmp),
    pshufd_xxi(xmm, xmm, int64_t{0})
  );
}

/// Emit fast 4-byte `movd [rsi], xmm` store + pointer advance by bpp (r9) when disjoint==1 or bpp==4.
// local
[[nodiscard]] AlVal xa_r5x_png_store_d4(auto acc, auto src) {
  return xa_asm(
    xa_r5x_movd_mx(acc, int64_t{6}, int64_t{0}, src),
    add_rr(int64_t{6}, int64_t{9}),
    add_rr(int64_t{2}, int64_t{9}),
    add_rr(int64_t{1}, int64_t{9}),
    add_rr(int64_t{10}, int64_t{9}),
    mov_rr(int64_t{11}, int64_t{10}),
    add_ri(int64_t{11}, int64_t{4}),
    cmp_rr(int64_t{11}, int64_t{8})
  );
}

/// Emit PNG Up filter (AVX2 32B/iter or SSE2 16B/iter) at label 1.
// local
[[nodiscard]] AlVal xa_r5x_png_up_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label(int64_t{1}),
    and_ri(int64_t{11}, int64_t{15}),
    cmp_ri(int64_t{11}, int64_t{2}),
    jcc("ne", int64_t{3}),
    cmp_ri(int64_t{8}, int64_t{32}),
    jcc("b", int64_t{3}),
    mov_rr(int64_t{10}, int64_t{8}),
    and_ri(int64_t{10}, int64_t{-32}),
    mov_rr(int64_t{0}, int64_t{10}),
    label(int64_t{2}),
    vmovdqu_ym(int64_t{0}, int64_t{2}, int64_t{0}),
    vmovdqu_ym(int64_t{1}, int64_t{1}, int64_t{0})
  );
  const auto a1 = xa_r5x_vex(
    a0,
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{252},
    int64_t{0},
    int64_t{1},
    int64_t{-1}
  );
  const auto a2 = xa_asm(
    a1,
    vmovdqu_my(int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{32}),
    add_ri(int64_t{2}, int64_t{32}),
    add_ri(int64_t{1}, int64_t{32}),
    sub_ri(int64_t{10}, int64_t{32}),
    jcc("ne", int64_t{2}),
    vzeroupper(),
    jmp(int64_t{29}),
    label(int64_t{3}),
    cmp_ri(int64_t{8}, int64_t{16}),
    jcc("b", int64_t{28}),
    mov_rr(int64_t{10}, int64_t{8}),
    and_ri(int64_t{10}, int64_t{-16}),
    mov_rr(int64_t{0}, int64_t{10}),
    label(int64_t{4}),
    movdqu_xm(int64_t{0}, int64_t{2}, int64_t{0}),
    movdqu_xm(int64_t{1}, int64_t{1}, int64_t{0})
  );
  const auto a3 = xa_r5x_sse2(a2, int64_t{252}, int64_t{0}, int64_t{1});
  return xa_asm(
    a3,
    movdqu_mx(int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{16}),
    add_ri(int64_t{2}, int64_t{16}),
    add_ri(int64_t{1}, int64_t{16}),
    sub_ri(int64_t{10}, int64_t{16}),
    jcc("ne", int64_t{4}),
    jmp(int64_t{29})
  );
}

/// Emit PNG Sub (bpp=3 12B Hillis-Steele, bpp=4 16B Hillis-Steele, 1px fallback) and byte-domain Avg/FirstRowAvg.
// local
[[nodiscard]] AlVal xa_r5x_png_sub_avg_onto(auto acc) {
  const auto a0 = xa_asm(
    xa_r5x_ld128(
      xa_asm(
        acc,
        label(int64_t{5}),
        cmp_ri(int64_t{8}, int64_t{16}),
        jcc("b", int64_t{11}),
        sub_ri(int64_t{4}, int64_t{16})
      ),
      int64_t{3},
      int64_t{11},
      int64_t{0},
      sexp(int64_t{151718409}, int64_t{168364810}, int64_t{185207051}, int64_t{0})
    ),
    add_ri(int64_t{4}, int64_t{16}),
    pxor_xx(int64_t{2}, int64_t{2}),
    xor_rr(int64_t{10}, int64_t{10}),
    label(int64_t{6}),
    movdqu_xm(int64_t{0}, int64_t{2}, int64_t{0}),
    movdqa_xx(int64_t{1}, int64_t{0})
  );
  const auto a1 = xa_r5x_sse2(
    xa_r5x_sse_imm(a0, int64_t{115}, int64_t{7}, int64_t{1}, int64_t{3}),
    int64_t{252},
    int64_t{0},
    int64_t{1}
  );
  const auto a2 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse_imm(
        xa_asm(a1, movdqa_xx(int64_t{1}, int64_t{0})),
        int64_t{115},
        int64_t{7},
        int64_t{1},
        int64_t{6}
      ),
      int64_t{252},
      int64_t{0},
      int64_t{1}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{2}
  );
  const auto a3 = xa_asm(
    xa_r5x_sse38(
      xa_asm(
        a2,
        movdqu_mx(int64_t{6}, int64_t{0}, int64_t{0}),
        movdqa_xx(int64_t{2}, int64_t{0})
      ),
      int64_t{0},
      int64_t{2},
      int64_t{3}
    ),
    add_ri(int64_t{6}, int64_t{12}),
    add_ri(int64_t{2}, int64_t{12}),
    add_ri(int64_t{10}, int64_t{12}),
    mov_rr(int64_t{11}, int64_t{10}),
    add_ri(int64_t{11}, int64_t{16}),
    cmp_rr(int64_t{11}, int64_t{8}),
    jcc("be", int64_t{6}),
    mov_rr(int64_t{0}, int64_t{10}),
    jmp(int64_t{29})
  );
  const auto a4 = xa_r5x_splat32(
    xa_asm(
      a3,
      label(int64_t{7}),
      cmp_ri(int64_t{8}, int64_t{16}),
      jcc("b", int64_t{11}),
      mov_rr(int64_t{10}, int64_t{8}),
      and_ri(int64_t{10}, int64_t{-16}),
      mov_rr(int64_t{0}, int64_t{10}),
      pxor_xx(int64_t{2}, int64_t{2})
    ),
    int64_t{3},
    int64_t{11},
    int64_t{252579084}
  );
  const auto a5 = xa_r5x_sse2(
    xa_r5x_sse_imm(
      xa_asm(
        a4,
        label(int64_t{8}),
        movdqu_xm(int64_t{0}, int64_t{2}, int64_t{0}),
        movdqa_xx(int64_t{1}, int64_t{0})
      ),
      int64_t{115},
      int64_t{7},
      int64_t{1},
      int64_t{4}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{1}
  );
  const auto a6 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse_imm(
        xa_asm(a5, movdqa_xx(int64_t{1}, int64_t{0})),
        int64_t{115},
        int64_t{7},
        int64_t{1},
        int64_t{8}
      ),
      int64_t{252},
      int64_t{0},
      int64_t{1}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{2}
  );
  const auto a7 = xa_asm(
    xa_r5x_sse38(
      xa_asm(
        a6,
        movdqu_mx(int64_t{6}, int64_t{0}, int64_t{0}),
        movdqa_xx(int64_t{2}, int64_t{0})
      ),
      int64_t{0},
      int64_t{2},
      int64_t{3}
    ),
    add_ri(int64_t{6}, int64_t{16}),
    add_ri(int64_t{2}, int64_t{16}),
    sub_ri(int64_t{10}, int64_t{16}),
    jcc("ne", int64_t{8}),
    jmp(int64_t{29})
  );
  const auto a8 = xa_r5x_sse2(
    xa_r5x_movd_xm(
      xa_asm(
        a7,
        label(int64_t{11}),
        pxor_xx(int64_t{0}, int64_t{0}),
        xor_rr(int64_t{10}, int64_t{10}),
        label(int64_t{12})
      ),
      int64_t{1},
      int64_t{2},
      int64_t{0}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{1}
  );
  const auto a9 = xa_asm(
    xa_r5x_png_store_d4(a8, int64_t{0}),
    jcc("be", int64_t{12}),
    mov_rr(int64_t{0}, int64_t{10}),
    jmp(int64_t{29})
  );
  const auto a10 = xa_asm(
    xa_r5x_sse2(xa_asm(a9, label(int64_t{9})), int64_t{118}, int64_t{6}, int64_t{6}),
    movdqa_xx(int64_t{0}, int64_t{6}),
    xor_rr(int64_t{10}, int64_t{10}),
    label(int64_t{10})
  );
  const auto a11 = xa_r5x_sse2(
    xa_asm(
      xa_r5x_movd_xm(a10, int64_t{2}, int64_t{1}, int64_t{0}),
      pxor_xx(int64_t{2}, int64_t{6})
    ),
    int64_t{224},
    int64_t{0},
    int64_t{2}
  );
  const auto a12 = xa_r5x_sse2(
    xa_asm(
      xa_r5x_movd_xm(a11, int64_t{1}, int64_t{2}, int64_t{0}),
      pxor_xx(int64_t{0}, int64_t{6})
    ),
    int64_t{252},
    int64_t{0},
    int64_t{1}
  );
  const auto a13 = xa_asm(
    xa_r5x_png_store_d4(a12, int64_t{0}),
    pxor_xx(int64_t{0}, int64_t{6}),
    jcc("be", int64_t{10}),
    mov_rr(int64_t{0}, int64_t{10}),
    jmp(int64_t{29})
  );
  const auto a14 = xa_r5x_splat32(
    xa_asm(
      a13,
      label(int64_t{13}),
      pxor_xx(int64_t{0}, int64_t{0}),
      xor_rr(int64_t{10}, int64_t{10})
    ),
    int64_t{6},
    int64_t{0},
    int64_t{2139062143}
  );
  const auto a15 = xa_r5x_sse2(
    xa_r5x_movd_xm(
      xa_r5x_sse2(
        xa_r5x_sse_imm(
          xa_asm(a14, label(int64_t{14})),
          int64_t{113},
          int64_t{2},
          int64_t{0},
          int64_t{1}
        ),
        int64_t{219},
        int64_t{0},
        int64_t{6}
      ),
      int64_t{1},
      int64_t{2},
      int64_t{0}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{1}
  );
  return xa_asm(
    xa_r5x_png_store_d4(a15, int64_t{0}),
    jcc("be", int64_t{14}),
    mov_rr(int64_t{0}, int64_t{10}),
    jmp(int64_t{29})
  );
}

/// Emit PNG Paeth (flt=4): VEX AVX2 18-op vpblendvb loop (6-cycle critical path) + SSSE3 fallback at label 17.
// local
[[nodiscard]] AlVal xa_r5x_png_paeth_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label(int64_t{17}),
    mov_rr(int64_t{0}, int64_t{11}),
    and_ri(int64_t{0}, int64_t{15}),
    cmp_ri(int64_t{0}, int64_t{2}),
    jcc("e", "Lr5p_paeth_avx"),
    pxor_xx(int64_t{0}, int64_t{0}),
    pxor_xx(int64_t{1}, int64_t{1}),
    pxor_xx(int64_t{7}, int64_t{7}),
    xor_rr(int64_t{10}, int64_t{10})
  );
  const auto a1 = xa_r5x_sse2(
    xa_r5x_movd_xm(
      xa_r5x_sse2(
        xa_r5x_movd_xm(xa_asm(a0, label(int64_t{18})), int64_t{2}, int64_t{2}, int64_t{0}),
        int64_t{96},
        int64_t{2},
        int64_t{7}
      ),
      int64_t{3},
      int64_t{1},
      int64_t{0}
    ),
    int64_t{96},
    int64_t{3},
    int64_t{7}
  );
  const auto a2 = xa_r5x_sse2(
    xa_asm(
      xa_r5x_sse2(
        xa_asm(a1, movdqa_xx(int64_t{4}, int64_t{3})),
        int64_t{249},
        int64_t{4},
        int64_t{1}
      ),
      movdqa_xx(int64_t{5}, int64_t{0})
    ),
    int64_t{249},
    int64_t{5},
    int64_t{1}
  );
  const auto a3 = xa_r5x_sse38(
    xa_r5x_sse38(
      xa_r5x_sse38(
        xa_r5x_sse2(
          xa_asm(a2, movdqa_xx(int64_t{6}, int64_t{4})),
          int64_t{253},
          int64_t{6},
          int64_t{5}
        ),
        int64_t{29},
        int64_t{4},
        int64_t{4}
      ),
      int64_t{29},
      int64_t{5},
      int64_t{5}
    ),
    int64_t{29},
    int64_t{6},
    int64_t{6}
  );
  const auto a4 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_asm(a3, movdqa_xx(int64_t{8}, int64_t{4})),
        int64_t{234},
        int64_t{8},
        int64_t{5}
      ),
      int64_t{101},
      int64_t{4},
      int64_t{5}
    ),
    int64_t{101},
    int64_t{8},
    int64_t{6}
  );
  const auto a5 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_asm(a4, movdqa_xx(int64_t{9}, int64_t{3})),
        int64_t{219},
        int64_t{9},
        int64_t{4}
      ),
      int64_t{223},
      int64_t{4},
      int64_t{0}
    ),
    int64_t{235},
    int64_t{9},
    int64_t{4}
  );
  const auto a6 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_asm(a5, movdqa_xx(int64_t{6}, int64_t{1})),
        int64_t{219},
        int64_t{6},
        int64_t{8}
      ),
      int64_t{223},
      int64_t{8},
      int64_t{9}
    ),
    int64_t{235},
    int64_t{6},
    int64_t{8}
  );
  const auto a7 = xa_r5x_sse2(
    xa_asm(
      xa_r5x_sse2(a6, int64_t{252}, int64_t{2}, int64_t{6}),
      movdqa_xx(int64_t{0}, int64_t{2}),
      movdqa_xx(int64_t{1}, int64_t{3})
    ),
    int64_t{103},
    int64_t{2},
    int64_t{2}
  );
  const auto a8 = xa_asm(
    xa_r5x_png_store_d4(a7, int64_t{2}),
    jcc("be", int64_t{18}),
    mov_rr(int64_t{0}, int64_t{10}),
    jmp(int64_t{29})
  );
  const auto v0 = xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_asm(a8, label("Lr5p_paeth_avx")),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{239},
          int64_t{0},
          int64_t{0},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{239},
        int64_t{1},
        int64_t{1},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{7},
      int64_t{239},
      int64_t{7},
      int64_t{7},
      int64_t{-1}
    ),
    xor_rr(int64_t{10}, int64_t{10}),
    label("Lr5p_paeth_avx_lp")
  );
  const auto v1 = xa_r5x_vex(
    xa_r5x_raw(
      xa_r5x_vex(
        xa_r5x_raw(v0, sexp(int64_t{197}, int64_t{249}, int64_t{110}, int64_t{18})),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{2},
        int64_t{96},
        int64_t{2},
        int64_t{7},
        int64_t{-1}
      ),
      sexp(int64_t{197}, int64_t{249}, int64_t{110}, int64_t{25})
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{96},
    int64_t{3},
    int64_t{7},
    int64_t{-1}
  );
  const auto v2 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              v1,
              int64_t{1},
              int64_t{0},
              int64_t{0},
              int64_t{3},
              int64_t{249},
              int64_t{4},
              int64_t{1},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{249},
            int64_t{5},
            int64_t{1},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{4},
          int64_t{253},
          int64_t{6},
          int64_t{5},
          int64_t{-1}
        ),
        int64_t{2},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{29},
        int64_t{4},
        int64_t{4},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{29},
      int64_t{5},
      int64_t{5},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{29},
    int64_t{6},
    int64_t{6},
    int64_t{-1}
  );
  const auto v3 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        v2,
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{4},
        int64_t{234},
        int64_t{8},
        int64_t{5},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{4},
      int64_t{101},
      int64_t{4},
      int64_t{5},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{8},
    int64_t{101},
    int64_t{8},
    int64_t{6},
    int64_t{-1}
  );
  const auto v4 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          v3,
          int64_t{3},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{76},
          int64_t{9},
          int64_t{3},
          int64_t{64}
        ),
        int64_t{3},
        int64_t{0},
        int64_t{0},
        int64_t{9},
        int64_t{76},
        int64_t{6},
        int64_t{1},
        int64_t{128}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{2},
      int64_t{252},
      int64_t{0},
      int64_t{6},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{111},
    int64_t{1},
    int64_t{3},
    int64_t{-1}
  );
  const auto v5 = xa_r5x_raw(
    xa_r5x_vex(
      v4,
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{103},
      int64_t{2},
      int64_t{0},
      int64_t{-1}
    ),
    sexp(int64_t{197}, int64_t{249}, int64_t{126}, int64_t{22})
  );
  return xa_asm(
    v5,
    add_rr(int64_t{6}, int64_t{9}),
    add_rr(int64_t{2}, int64_t{9}),
    add_rr(int64_t{1}, int64_t{9}),
    add_rr(int64_t{10}, int64_t{9}),
    mov_rr(int64_t{11}, int64_t{10}),
    add_ri(int64_t{11}, int64_t{4}),
    cmp_rr(int64_t{11}, int64_t{8}),
    jcc("be", "Lr5p_paeth_avx_lp"),
    mov_rr(int64_t{0}, int64_t{10}),
    jmp(int64_t{29})
  );
}

/// Emit extended media-pack kernels on rt_r5_png_unfilter_hw:
///   flt 7: pal8 RGB24 expand (returns -1 if any LUT entry < 0, else rb);
///   flt 8: pal8 RGBA32 expand (returns rb);
///   flt 12: i32-vec -> u8-vec (bpp 0=raw copy, 1=BGRA->RGBA, 2=SubtractGreen+BGRA->RGBA; returns rb).
/// Emit 8 pal8 RGB24 pixels (24B): 7 overlapping 32b stores + 1 exact 3B store, dual r10/r0 OOB OR-chains (4-cyc latency!).
// local
[[nodiscard]] AlVal xa_r5x_pal8_rgb_8px(auto acc, auto k) {
  const auto a0 = xa_r5x_raw(
    xa_asm(acc, movzx_rm8(int64_t{11}, int64_t{2}, k)),
    sexp(int64_t{66}, int64_t{139}, int64_t{60}, int64_t{153})
  );
  const auto a1 = [&]() -> AlVal {
    if (k == int64_t{1}) {
      return xa_asm(a0, mov_rr(int64_t{0}, int64_t{7}));
    } else if (al_mod(k, int64_t{2}) == int64_t{1}) {
      return xa_asm(a0, or_rr(int64_t{0}, int64_t{7}));
    } else {
      return xa_asm(a0, or_rr(int64_t{10}, int64_t{7}));
    }
  }();
  if (k == int64_t{7}) {
    return xa_asm(
      xa_r5x_st16(a1, int64_t{6}, int64_t{21}, int64_t{7}),
      shr_ri(int64_t{7}, int64_t{16}),
      mov_mr8(int64_t{6}, int64_t{23}, int64_t{7}),
      or_rr(int64_t{10}, int64_t{0})
    );
  } else {
    return xa_r5x_pal8_rgb_8px(
      xa_asm(a1, mov_mr32(int64_t{6}, (k * int64_t{3}), int64_t{7})),
      (k + int64_t{1})
    );
  }
}

/// Emit flt 7/8 (1-pass pal8 RGB24/RGBA32 LUT expand) and flt 12 (i32-vec -> u8-vec copy/BGRA->RGBA/Green+BGRA->RGBA).
// local
[[nodiscard]] AlVal xa_r5x_png_ext_onto(auto acc) {
  const auto p00 = xa_asm(
    acc,
    label("Lr5p_pal8_rgb"),
    xor_rr(int64_t{10}, int64_t{10}),
    shr_ri(int64_t{11}, int64_t{4}),
    push(int64_t{3}),
    mov_rr(int64_t{3}, int64_t{11}),
    label("Lr5p_pal8_row"),
    cmp_ri(int64_t{3}, int64_t{0}),
    jcc("e", "Lr5p_pal8_go"),
    movzx_rm8(int64_t{0}, int64_t{2}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5p_pal8_oob"),
    add_ri(int64_t{2}, int64_t{1}),
    label("Lr5p_pal8_go"),
    mov_rr(int64_t{9}, int64_t{8}),
    label("Lr5p_pal8_rgb_lp"),
    cmp_ri(int64_t{9}, int64_t{8}),
    jcc("b", "Lr5p_pal8_rgb_t"),
    mov_rm(int64_t{0}, int64_t{2}, int64_t{0}),
    mov_rr(int64_t{11}, int64_t{0})
  );
  const auto p0r = xa_asm(
    xa_r5x_raw(p00, sexp(int64_t{73}, int64_t{193}, int64_t{203}, int64_t{8})),
    cmp_rr(int64_t{0}, int64_t{11}),
    jcc("ne", "Lr5p_pal8_mix"),
    label("Lr5p_pal8_rep_ld"),
    mov_rr(int64_t{11}, int64_t{0}),
    and_ri(int64_t{11}, int64_t{255})
  );
  const auto p0r2 = xa_asm(
    xa_r5x_raw(p0r, sexp(int64_t{66}, int64_t{139}, int64_t{60}, int64_t{153})),
    or_rr(int64_t{10}, int64_t{7}),
    and_ri(int64_t{7}, int64_t{16777215}),
    mov_rr(int64_t{11}, int64_t{7}),
    shl_ri(int64_t{11}, int64_t{24}),
    or_rr(int64_t{11}, int64_t{7}),
    shl_ri(int64_t{7}, int64_t{48}),
    or_rr(int64_t{11}, int64_t{7}),
    movq_xr(int64_t{0}, int64_t{11}),
    movdqa_xx(int64_t{3}, int64_t{0}),
    mov_rr(int64_t{7}, int64_t{11}),
    shl_ri(int64_t{7}, int64_t{8}),
    and_ri(int64_t{11}, int64_t{16777215}),
    shr_ri(int64_t{11}, int64_t{16}),
    or_rr(int64_t{7}, int64_t{11}),
    movq_xr(int64_t{2}, int64_t{7}),
    movq_rx(int64_t{11}, int64_t{0}),
    mov_rr(int64_t{7}, int64_t{11}),
    shl_ri(int64_t{7}, int64_t{16}),
    and_ri(int64_t{11}, int64_t{16777215}),
    shr_ri(int64_t{11}, int64_t{8}),
    or_rr(int64_t{7}, int64_t{11}),
    movq_xr(int64_t{1}, int64_t{7})
  );
  const auto p0r2b = xa_r5x_movq_mx(
    xa_asm(
      xa_r5x_raw(
        p0r2,
        sexp(
          int64_t{102},
          int64_t{15},
          int64_t{108},
          int64_t{194},
          int64_t{102},
          int64_t{15},
          int64_t{108},
          int64_t{209},
          int64_t{102},
          int64_t{15},
          int64_t{108},
          int64_t{203}
        )
      ),
      label("Lr5p_pal8_rep"),
      cmp_ri(int64_t{9}, int64_t{16}),
      jcc("b", "Lr5p_pal8_rep8"),
      mov_rm(int64_t{11}, int64_t{2}, int64_t{8}),
      cmp_rr(int64_t{0}, int64_t{11}),
      jcc("ne", "Lr5p_pal8_rep8"),
      label("Lr5p_pal8_rep16"),
      movdqu_mx(int64_t{6}, int64_t{0}, int64_t{0}),
      movdqu_mx(int64_t{6}, int64_t{16}, int64_t{1}),
      movdqu_mx(int64_t{6}, int64_t{32}, int64_t{2}),
      add_ri(int64_t{2}, int64_t{16}),
      add_ri(int64_t{6}, int64_t{48}),
      sub_ri(int64_t{9}, int64_t{16}),
      cmp_ri(int64_t{9}, int64_t{16}),
      jcc("b", "Lr5p_pal8_r8c"),
      mov_rm(int64_t{11}, int64_t{2}, int64_t{0}),
      cmp_rr(int64_t{0}, int64_t{11}),
      jcc("ne", "Lr5p_pal8_rnw"),
      mov_rm(int64_t{11}, int64_t{2}, int64_t{8}),
      cmp_rr(int64_t{0}, int64_t{11}),
      jcc("e", "Lr5p_pal8_rep16"),
      label("Lr5p_pal8_rep8"),
      movdqu_mx(int64_t{6}, int64_t{0}, int64_t{0})
    ),
    int64_t{6},
    int64_t{16},
    int64_t{1}
  );
  const auto p0r3 = xa_asm(
    xa_r5x_raw(
      xa_asm(
        p0r2b,
        add_ri(int64_t{2}, int64_t{8}),
        add_ri(int64_t{6}, int64_t{24}),
        sub_ri(int64_t{9}, int64_t{8}),
        label("Lr5p_pal8_r8c"),
        cmp_ri(int64_t{9}, int64_t{8}),
        jcc("b", "Lr5p_pal8_rgb_t"),
        mov_rm(int64_t{11}, int64_t{2}, int64_t{0}),
        cmp_rr(int64_t{0}, int64_t{11}),
        jcc("e", "Lr5p_pal8_rep"),
        label("Lr5p_pal8_rnw"),
        mov_rr(int64_t{0}, int64_t{11}),
        mov_rr(int64_t{11}, int64_t{0})
      ),
      sexp(int64_t{73}, int64_t{193}, int64_t{203}, int64_t{8})
    ),
    cmp_rr(int64_t{0}, int64_t{11}),
    jcc("e", "Lr5p_pal8_rep_ld"),
    label("Lr5p_pal8_mix")
  );
  const auto p02 = xa_r5x_pal8_rgb_8px(p0r3, int64_t{0});
  const auto p0 = xa_asm(
    p02,
    add_ri(int64_t{2}, int64_t{8}),
    add_ri(int64_t{6}, int64_t{24}),
    sub_ri(int64_t{9}, int64_t{8}),
    jmp("Lr5p_pal8_rgb_lp"),
    label("Lr5p_pal8_rgb_t"),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", "Lr5p_pal8_row_dn"),
    movzx_rm8(int64_t{11}, int64_t{2}, int64_t{0}),
    shl_ri(int64_t{11}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{1}),
    mov_rm32(int64_t{0}, int64_t{11}, int64_t{0}),
    or_rr(int64_t{10}, int64_t{0})
  );
  const auto p1 = xa_asm(
    xa_r5x_st3_eax(p0, int64_t{6}),
    add_ri(int64_t{2}, int64_t{1}),
    add_ri(int64_t{6}, int64_t{3}),
    sub_ri(int64_t{9}, int64_t{1}),
    jmp("Lr5p_pal8_rgb_t"),
    label("Lr5p_pal8_row_dn"),
    cmp_ri(int64_t{3}, int64_t{1}),
    jcc("le", "Lr5p_pal8_rgb_end"),
    sub_ri(int64_t{3}, int64_t{1}),
    jmp("Lr5p_pal8_row"),
    label("Lr5p_pal8_rgb_end"),
    pop(int64_t{3}),
    movsx_rr(int64_t{32}, int64_t{10}, int64_t{10}),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("l", "Lr5p_pal8_oob_p"),
    mov_rr(int64_t{0}, int64_t{8}),
    jmp(int64_t{29}),
    label("Lr5p_pal8_oob"),
    pop(int64_t{3}),
    label("Lr5p_pal8_oob_p"),
    mov_ri(int64_t{0}, int64_t{-1}),
    jmp(int64_t{29}),
    label("Lr5p_pal8_rgba"),
    mov_rr(int64_t{9}, int64_t{8}),
    label("Lr5p_pal8_rgba_q"),
    cmp_ri(int64_t{9}, int64_t{4}),
    jcc("b", "Lr5p_pal8_rgba_t"),
    movzx_rm8(int64_t{11}, int64_t{2}, int64_t{0}),
    shl_ri(int64_t{11}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{1}),
    mov_rm32(int64_t{0}, int64_t{11}, int64_t{0}),
    mov_mr32(int64_t{6}, int64_t{0}, int64_t{0}),
    movzx_rm8(int64_t{11}, int64_t{2}, int64_t{1}),
    shl_ri(int64_t{11}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{1}),
    mov_rm32(int64_t{0}, int64_t{11}, int64_t{0}),
    mov_mr32(int64_t{6}, int64_t{4}, int64_t{0}),
    movzx_rm8(int64_t{11}, int64_t{2}, int64_t{2}),
    shl_ri(int64_t{11}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{1}),
    mov_rm32(int64_t{0}, int64_t{11}, int64_t{0}),
    mov_mr32(int64_t{6}, int64_t{8}, int64_t{0}),
    movzx_rm8(int64_t{11}, int64_t{2}, int64_t{3}),
    shl_ri(int64_t{11}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{1}),
    mov_rm32(int64_t{0}, int64_t{11}, int64_t{0}),
    mov_mr32(int64_t{6}, int64_t{12}, int64_t{0}),
    add_ri(int64_t{2}, int64_t{4}),
    add_ri(int64_t{6}, int64_t{16}),
    sub_ri(int64_t{9}, int64_t{4}),
    jmp("Lr5p_pal8_rgba_q"),
    label("Lr5p_pal8_rgba_t"),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", "Lr5p_pal8_rgba_end"),
    movzx_rm8(int64_t{11}, int64_t{2}, int64_t{0}),
    shl_ri(int64_t{11}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{1}),
    mov_rm32(int64_t{0}, int64_t{11}, int64_t{0}),
    mov_mr32(int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{2}, int64_t{1}),
    add_ri(int64_t{6}, int64_t{4}),
    sub_ri(int64_t{9}, int64_t{1}),
    jmp("Lr5p_pal8_rgba_t"),
    label("Lr5p_pal8_rgba_end"),
    mov_rr(int64_t{0}, int64_t{8}),
    jmp(int64_t{29})
  );
  const auto u0 = xa_asm(
    p1,
    label("Lr5p_i32u8"),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", "Lr5p_i32c_go"),
    cmp_ri(int64_t{9}, int64_t{3}),
    jcc("ne", "Lr5p_i32u8_swz"),
    label("Lr5p_i32c_go"),
    mov_rr(int64_t{7}, int64_t{6}),
    mov_rr(int64_t{10}, int64_t{8}),
    and_ri(int64_t{11}, int64_t{15}),
    cmp_ri(int64_t{11}, int64_t{2}),
    jcc("ne", "Lr5p_i32c_sse"),
    label("Lr5p_i32c_avx"),
    cmp_ri(int64_t{10}, int64_t{8}),
    jcc("b", "Lr5p_i32c_avxd"),
    vmovdqu_ym(int64_t{0}, int64_t{2}, int64_t{0}),
    vmovdqu_my(int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{2}, int64_t{32}),
    add_ri(int64_t{6}, int64_t{32}),
    sub_ri(int64_t{10}, int64_t{8}),
    jmp("Lr5p_i32c_avx"),
    label("Lr5p_i32c_avxd"),
    vzeroupper(),
    label("Lr5p_i32c_sse"),
    cmp_ri(int64_t{10}, int64_t{4}),
    jcc("b", "Lr5p_i32c_s"),
    movdqu_xm(int64_t{0}, int64_t{2}, int64_t{0}),
    movdqu_mx(int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{2}, int64_t{16}),
    add_ri(int64_t{6}, int64_t{16}),
    sub_ri(int64_t{10}, int64_t{4}),
    jmp("Lr5p_i32c_sse"),
    label("Lr5p_i32c_s"),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("e", "Lr5p_i32c_p2"),
    mov_rm32(int64_t{0}, int64_t{2}, int64_t{0}),
    mov_mr32(int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{2}, int64_t{4}),
    add_ri(int64_t{6}, int64_t{4}),
    sub_ri(int64_t{10}, int64_t{1}),
    jmp("Lr5p_i32c_s"),
    label("Lr5p_i32c_p2"),
    cmp_ri(int64_t{9}, int64_t{3}),
    jcc("ne", "Lr5p_i32c_end"),
    mov_ri(int64_t{10}, int64_t{2047}),
    label("Lr5p_p2_lp"),
    mov_rr(int64_t{2}, int64_t{10}),
    shl_ri(int64_t{2}, int64_t{2}),
    add_rr(int64_t{2}, int64_t{7}),
    mov_rm32(int64_t{0}, int64_t{2}, int64_t{0}),
    mov_rr(int64_t{6}, int64_t{0}),
    sub_ri(int64_t{6}, int64_t{16777216}),
    cmp_ri(int64_t{6}, int64_t{16777216}),
    jcc("ae", "Lr5p_p2_nx"),
    mov_rr(int64_t{1}, int64_t{0}),
    and_ri(int64_t{1}, int64_t{15}),
    cmp_ri(int64_t{1}, int64_t{10}),
    jcc("a", "Lr5p_p2_nx"),
    mov_rr(int64_t{11}, int64_t{10}),
    shr_rcl(int64_t{11}),
    shl_ri(int64_t{11}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{7}),
    mov_rm32(int64_t{11}, int64_t{11}, int64_t{0}),
    mov_rr(int64_t{6}, int64_t{11}),
    sub_ri(int64_t{6}, int64_t{16777216}),
    cmp_ri(int64_t{6}, int64_t{16777216}),
    jcc("ae", "Lr5p_p2_nx"),
    mov_rr(int64_t{6}, int64_t{11}),
    and_ri(int64_t{6}, int64_t{15}),
    add_rr(int64_t{6}, int64_t{1}),
    cmp_ri(int64_t{6}, int64_t{11}),
    jcc("a", "Lr5p_p2_nx"),
    and_ri(int64_t{0}, int64_t{65280}),
    and_ri(int64_t{11}, int64_t{65280}),
    shl_ri(int64_t{11}, int64_t{8}),
    or_rr(int64_t{0}, int64_t{11}),
    or_rr(int64_t{0}, int64_t{6}),
    or_ri(int64_t{0}, int64_t{33554432}),
    mov_mr32(int64_t{2}, int64_t{0}, int64_t{0}),
    label("Lr5p_p2_nx"),
    sub_ri(int64_t{10}, int64_t{1}),
    jcc("ge", "Lr5p_p2_lp"),
    label("Lr5p_i32c_end"),
    mov_rr(int64_t{0}, int64_t{8}),
    jmp(int64_t{29})
  );
  const auto u1 = xa_r5x_ld128(
    xa_r5x_ld128(
      xa_asm(u0, label("Lr5p_i32u8_swz"), sub_ri(int64_t{4}, int64_t{32})),
      int64_t{2},
      int64_t{0},
      int64_t{0},
      sexp(int64_t{50331906}, int64_t{117703942}, int64_t{185075978}, int64_t{252448014})
    ),
    int64_t{3},
    int64_t{0},
    int64_t{16},
    sexp(
      int64_t{2147581953LL},
      int64_t{2147844101LL},
      int64_t{2148106249LL},
      int64_t{2148368397LL}
    )
  );
  const auto u2 = xa_asm(
    u1,
    add_ri(int64_t{4}, int64_t{32}),
    mov_rr(int64_t{10}, int64_t{8}),
    and_ri(int64_t{11}, int64_t{15}),
    cmp_ri(int64_t{11}, int64_t{2}),
    jcc("ne", "Lr5p_i32s_sse")
  );
  const auto u3 = xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        u2,
        int64_t{3},
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{56},
        int64_t{2},
        int64_t{2},
        int64_t{1}
      ),
      int64_t{3},
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{56},
      int64_t{3},
      int64_t{3},
      int64_t{1}
    ),
    cmp_ri(int64_t{9}, int64_t{2}),
    jcc("e", "Lr5p_i32g_avx"),
    label("Lr5p_i32s_avx"),
    cmp_ri(int64_t{10}, int64_t{8}),
    jcc("b", "Lr5p_i32s_avxd"),
    vmovdqu_ym(int64_t{0}, int64_t{2}, int64_t{0})
  );
  const auto u4 = xa_asm(
    xa_r5x_vex(
      u3,
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{2},
      int64_t{-1}
    ),
    vmovdqu_my(int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{2}, int64_t{32}),
    add_ri(int64_t{6}, int64_t{32}),
    sub_ri(int64_t{10}, int64_t{8}),
    jmp("Lr5p_i32s_avx"),
    label("Lr5p_i32g_avx"),
    cmp_ri(int64_t{10}, int64_t{8}),
    jcc("b", "Lr5p_i32s_avxd"),
    vmovdqu_ym(int64_t{0}, int64_t{2}, int64_t{0})
  );
  const auto u5 = xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          u4,
          int64_t{2},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{1},
          int64_t{3},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{252},
        int64_t{0},
        int64_t{1},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{2},
      int64_t{-1}
    ),
    vmovdqu_my(int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{2}, int64_t{32}),
    add_ri(int64_t{6}, int64_t{32}),
    sub_ri(int64_t{10}, int64_t{8}),
    jmp("Lr5p_i32g_avx"),
    label("Lr5p_i32s_avxd"),
    vzeroupper(),
    label("Lr5p_i32s_sse"),
    cmp_ri(int64_t{10}, int64_t{4}),
    jcc("b", "Lr5p_i32s_tail"),
    movdqu_xm(int64_t{0}, int64_t{2}, int64_t{0}),
    cmp_ri(int64_t{9}, int64_t{2}),
    jcc("ne", "Lr5p_i32s_sse1"),
    movdqa_xx(int64_t{1}, int64_t{0})
  );
  const auto u6 = xa_asm(
    xa_r5x_sse2(
      xa_r5x_sse38(u5, int64_t{0}, int64_t{1}, int64_t{3}),
      int64_t{252},
      int64_t{0},
      int64_t{1}
    ),
    label("Lr5p_i32s_sse1")
  );
  const auto u7 = xa_asm(
    xa_r5x_sse38(u6, int64_t{0}, int64_t{0}, int64_t{2}),
    movdqu_mx(int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{2}, int64_t{16}),
    add_ri(int64_t{6}, int64_t{16}),
    sub_ri(int64_t{10}, int64_t{4}),
    jmp("Lr5p_i32s_sse"),
    label("Lr5p_i32s_tail"),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("e", "Lr5p_i32c_end")
  );
  const auto u8 = xa_asm(
    xa_r5x_movd_xm(u7, int64_t{0}, int64_t{2}, int64_t{0}),
    cmp_ri(int64_t{9}, int64_t{2}),
    jcc("ne", "Lr5p_i32s_t1"),
    movdqa_xx(int64_t{1}, int64_t{0})
  );
  const auto u9 = xa_r5x_movd_mx(
    xa_r5x_sse38(
      xa_asm(
        xa_r5x_sse2(
          xa_r5x_sse38(u8, int64_t{0}, int64_t{1}, int64_t{3}),
          int64_t{252},
          int64_t{0},
          int64_t{1}
        ),
        label("Lr5p_i32s_t1")
      ),
      int64_t{0},
      int64_t{0},
      int64_t{2}
    ),
    int64_t{6},
    int64_t{0},
    int64_t{0}
  );
  return xa_asm(
    u9,
    add_ri(int64_t{2}, int64_t{4}),
    add_ri(int64_t{6}, int64_t{4}),
    sub_ri(int64_t{10}, int64_t{1}),
    jmp("Lr5p_i32s_tail")
  );
}

/// Emit PNG bpp=1 (Sub 16B Hillis-Steele, Avg, FirstRowAvg, branchless Paeth) and bpp=2 Sub 16B Hillis-Steele.
// local
[[nodiscard]] AlVal xa_r5x_png_bpp12_onto(auto acc) {
  const auto a0 = xa_r5x_splat32(
    xa_asm(
      acc,
      label(int64_t{23}),
      cmp_ri(int64_t{8}, int64_t{16}),
      jcc("b", int64_t{28}),
      mov_rr(int64_t{10}, int64_t{8}),
      and_ri(int64_t{10}, int64_t{-16}),
      mov_rr(int64_t{0}, int64_t{10}),
      pxor_xx(int64_t{2}, int64_t{2})
    ),
    int64_t{3},
    int64_t{11},
    int64_t{252645135}
  );
  const auto a1 = xa_r5x_sse2(
    xa_r5x_sse_imm(
      xa_asm(
        a0,
        label(int64_t{24}),
        movdqu_xm(int64_t{0}, int64_t{2}, int64_t{0}),
        movdqa_xx(int64_t{1}, int64_t{0})
      ),
      int64_t{115},
      int64_t{7},
      int64_t{1},
      int64_t{1}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{1}
  );
  const auto a2 = xa_r5x_sse2(
    xa_r5x_sse_imm(
      xa_asm(a1, movdqa_xx(int64_t{1}, int64_t{0})),
      int64_t{115},
      int64_t{7},
      int64_t{1},
      int64_t{2}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{1}
  );
  const auto a3 = xa_r5x_sse2(
    xa_r5x_sse_imm(
      xa_asm(a2, movdqa_xx(int64_t{1}, int64_t{0})),
      int64_t{115},
      int64_t{7},
      int64_t{1},
      int64_t{4}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{1}
  );
  const auto a4 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse_imm(
        xa_asm(a3, movdqa_xx(int64_t{1}, int64_t{0})),
        int64_t{115},
        int64_t{7},
        int64_t{1},
        int64_t{8}
      ),
      int64_t{252},
      int64_t{0},
      int64_t{1}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{2}
  );
  const auto a5 = xa_asm(
    xa_r5x_sse38(
      xa_asm(
        a4,
        movdqu_mx(int64_t{6}, int64_t{0}, int64_t{0}),
        movdqa_xx(int64_t{2}, int64_t{0})
      ),
      int64_t{0},
      int64_t{2},
      int64_t{3}
    ),
    add_ri(int64_t{6}, int64_t{16}),
    add_ri(int64_t{2}, int64_t{16}),
    sub_ri(int64_t{10}, int64_t{16}),
    jcc("ne", int64_t{24}),
    jmp(int64_t{29})
  );
  const auto a6 = xa_r5x_splat32(
    xa_asm(
      a5,
      label(int64_t{25}),
      cmp_ri(int64_t{8}, int64_t{16}),
      jcc("b", int64_t{15}),
      mov_rr(int64_t{10}, int64_t{8}),
      and_ri(int64_t{10}, int64_t{-16}),
      mov_rr(int64_t{0}, int64_t{10}),
      pxor_xx(int64_t{2}, int64_t{2})
    ),
    int64_t{3},
    int64_t{11},
    int64_t{252579598}
  );
  const auto a7 = xa_r5x_sse2(
    xa_r5x_sse_imm(
      xa_asm(
        a6,
        label(int64_t{26}),
        movdqu_xm(int64_t{0}, int64_t{2}, int64_t{0}),
        movdqa_xx(int64_t{1}, int64_t{0})
      ),
      int64_t{115},
      int64_t{7},
      int64_t{1},
      int64_t{2}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{1}
  );
  const auto a8 = xa_r5x_sse2(
    xa_r5x_sse_imm(
      xa_asm(a7, movdqa_xx(int64_t{1}, int64_t{0})),
      int64_t{115},
      int64_t{7},
      int64_t{1},
      int64_t{4}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{1}
  );
  const auto a9 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse_imm(
        xa_asm(a8, movdqa_xx(int64_t{1}, int64_t{0})),
        int64_t{115},
        int64_t{7},
        int64_t{1},
        int64_t{8}
      ),
      int64_t{252},
      int64_t{0},
      int64_t{1}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{2}
  );
  const auto a10 = xa_asm(
    xa_r5x_sse38(
      xa_asm(
        a9,
        movdqu_mx(int64_t{6}, int64_t{0}, int64_t{0}),
        movdqa_xx(int64_t{2}, int64_t{0})
      ),
      int64_t{0},
      int64_t{2},
      int64_t{3}
    ),
    add_ri(int64_t{6}, int64_t{16}),
    add_ri(int64_t{2}, int64_t{16}),
    sub_ri(int64_t{10}, int64_t{16}),
    jcc("ne", int64_t{26}),
    jmp(int64_t{29}),
    label(int64_t{15}),
    and_ri(int64_t{11}, int64_t{16}),
    cmp_ri(int64_t{11}, int64_t{0}),
    jcc("e", int64_t{28}),
    jmp(int64_t{11})
  );
  const auto a11 = xa_asm(
    a10,
    label(int64_t{27}),
    movzx_rm8(int64_t{0}, int64_t{2}, int64_t{0}),
    movzx_rm8(int64_t{7}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{9}, int64_t{7}),
    shr_ri(int64_t{9}, int64_t{1}),
    add_rr(int64_t{9}, int64_t{0}),
    and_ri(int64_t{9}, int64_t{255}),
    mov_mr8(int64_t{6}, int64_t{0}, int64_t{9}),
    add_ri(int64_t{6}, int64_t{1}),
    add_ri(int64_t{2}, int64_t{1}),
    add_ri(int64_t{1}, int64_t{1}),
    sub_ri(int64_t{10}, int64_t{1}),
    jcc("ne", int64_t{27}),
    mov_rr(int64_t{0}, int64_t{8}),
    jmp(int64_t{29}),
    label(int64_t{30}),
    movzx_rm8(int64_t{0}, int64_t{2}, int64_t{0}),
    shr_ri(int64_t{9}, int64_t{1}),
    add_rr(int64_t{9}, int64_t{0}),
    and_ri(int64_t{9}, int64_t{255}),
    mov_mr8(int64_t{6}, int64_t{0}, int64_t{9}),
    add_ri(int64_t{6}, int64_t{1}),
    add_ri(int64_t{2}, int64_t{1}),
    sub_ri(int64_t{10}, int64_t{1}),
    jcc("ne", int64_t{30}),
    mov_rr(int64_t{0}, int64_t{8}),
    jmp(int64_t{29}),
    label(int64_t{22}),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", int64_t{28}),
    cmp_ri(int64_t{7}, int64_t{1}),
    jcc("e", int64_t{23}),
    cmp_ri(int64_t{7}, int64_t{6}),
    jcc("e", int64_t{23}),
    xor_rr(int64_t{9}, int64_t{9}),
    mov_rr(int64_t{10}, int64_t{8}),
    cmp_ri(int64_t{7}, int64_t{3}),
    jcc("e", int64_t{27}),
    cmp_ri(int64_t{7}, int64_t{5}),
    jcc("e", int64_t{30}),
    cmp_ri(int64_t{7}, int64_t{4}),
    jcc("ne", int64_t{28}),
    push(int64_t{3}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    xor_rr(int64_t{9}, int64_t{9}),
    xor_rr(int64_t{10}, int64_t{10}),
    mov_rr(int64_t{14}, int64_t{8}),
    label(int64_t{31}),
    movzx_rm8(int64_t{11}, int64_t{1}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{11}),
    sub_rr(int64_t{0}, int64_t{10}),
    mov_rr(int64_t{7}, int64_t{9}),
    sub_rr(int64_t{7}, int64_t{10}),
    mov_rr(int64_t{3}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{7}),
    mov_rr(int64_t{13}, int64_t{0}),
    neg_r(int64_t{13}),
    cmovcc("g", int64_t{0}, int64_t{13}),
    mov_rr(int64_t{13}, int64_t{7}),
    neg_r(int64_t{13}),
    cmovcc("g", int64_t{7}, int64_t{13}),
    mov_rr(int64_t{13}, int64_t{3}),
    neg_r(int64_t{13}),
    cmovcc("g", int64_t{3}, int64_t{13}),
    mov_rr(int64_t{12}, int64_t{9}),
    cmp_rr(int64_t{7}, int64_t{0}),
    cmovcc("l", int64_t{0}, int64_t{7}),
    cmovcc("l", int64_t{12}, int64_t{11}),
    cmp_rr(int64_t{3}, int64_t{0}),
    cmovcc("l", int64_t{12}, int64_t{10}),
    movzx_rm8(int64_t{0}, int64_t{2}, int64_t{0}),
    add_rr(int64_t{12}, int64_t{0}),
    and_ri(int64_t{12}, int64_t{255}),
    mov_mr8(int64_t{6}, int64_t{0}, int64_t{12}),
    mov_rr(int64_t{9}, int64_t{12}),
    mov_rr(int64_t{10}, int64_t{11}),
    add_ri(int64_t{6}, int64_t{1}),
    add_ri(int64_t{2}, int64_t{1}),
    add_ri(int64_t{1}, int64_t{1}),
    sub_ri(int64_t{14}, int64_t{1}),
    jcc("ne", int64_t{31}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    mov_rr(int64_t{0}, int64_t{8}),
    jmp(int64_t{29})
  );
  return a11;
}

/// Emit one unrolled branchless 1-lit/2-lit lookup+store step for flt 13 (single branch, zero 1-vs-2 mispredict).
/// Entry encoding (u32): [0x01000000..0x02FFFFFF] = valid 1-lit/2-lit ((cnt<<24)|(sym1<<16)|(sym0<<8)|len);
/// >= 0x04000000 = empty/EOB/match/secondary. Zero-extended 32-bit SIB load: mov edx, [r15 + rdx*4].
// local
[[nodiscard]] AlVal xa_r5x_inflate_lit_step(auto acc, auto mlbl) {
  return xa_asm(
    xa_r5x_raw(
      xa_asm(acc, mov_rr(int64_t{2}, int64_t{0}), and_ri(int64_t{2}, int64_t{2047})),
      sexp(int64_t{65}, int64_t{139}, int64_t{20}, int64_t{151})
    ),
    mov_rr(int64_t{6}, int64_t{2}),
    sub_ri(int64_t{6}, int64_t{16777216}),
    cmp_ri(int64_t{6}, int64_t{33554432}),
    jcc("ae", mlbl),
    mov_rr(int64_t{1}, int64_t{2}),
    and_ri(int64_t{1}, int64_t{15}),
    shr_rcl(int64_t{0}),
    sub_rr(int64_t{9}, int64_t{1}),
    shr_ri(int64_t{2}, int64_t{8}),
    mov_mr16(int64_t{14}, int64_t{0}, int64_t{2}),
    shr_ri(int64_t{2}, int64_t{16}),
    add_rr(int64_t{14}, int64_t{2})
  );
}

/// Emit flt 13 (R5 DEFLATE fast inflate): branchless 64-bit refill, branchless 1/2-lit 11-bit lt, 2-level sec, 10-bit dt, dist=1/2/3/4 RLE.
/// Table layout (16384B): [0..2047]=11-bit primary lt, [2048..3071]=secondary lt, [3072..4095]=10-bit primary dt (+12288B).
// local
[[nodiscard]] AlVal xa_r5x_inflate_onto(auto acc) {
  const auto a0 = xa_asm(
    xa_r5x_st32s(
      xa_asm(
        acc,
        label("Lr5p_inf"),
        push(int64_t{5}),
        push(int64_t{3}),
        push(int64_t{12}),
        push(int64_t{13}),
        push(int64_t{14}),
        push(int64_t{15}),
        sub_ri(int64_t{4}, int64_t{56}),
        mov_mr(int64_t{4}, int64_t{0}, int64_t{6}),
        mov_rr(int64_t{5}, int64_t{2}),
        mov_rr(int64_t{15}, int64_t{1}),
        add_rr(int64_t{8}, int64_t{6}),
        mov_mr(int64_t{4}, int64_t{8}, int64_t{8})
      ),
      int64_t{0},
      int64_t{16},
      sexp(
        int64_t{65536},
        int64_t{458755},
        int64_t{2031631},
        int64_t{8323135},
        int64_t{33489151},
        int64_t{134153215},
        int64_t{536809471},
        int64_t{2147450879}
      )
    ),
    mov_rm(int64_t{10}, int64_t{8}, int64_t{0}),
    mov_rm(int64_t{14}, int64_t{8}, int64_t{8}),
    mov_rm(int64_t{12}, int64_t{8}, int64_t{16}),
    mov_rm(int64_t{13}, int64_t{8}, int64_t{24}),
    add_rr(int64_t{14}, int64_t{6}),
    add_rr(int64_t{13}, int64_t{6}),
    shr_ri(int64_t{12}, int64_t{3}),
    add_rr(int64_t{12}, int64_t{5}),
    mov_rr(int64_t{3}, int64_t{10}),
    shr_ri(int64_t{3}, int64_t{3}),
    add_rr(int64_t{3}, int64_t{5}),
    xor_rr(int64_t{0}, int64_t{0}),
    xor_rr(int64_t{9}, int64_t{9}),
    mov_rr(int64_t{1}, int64_t{10}),
    and_ri(int64_t{1}, int64_t{7}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", "Lr5p_inf_lp"),
    movzx_rm8(int64_t{0}, int64_t{3}, int64_t{0}),
    shr_rcl(int64_t{0}),
    mov_ri(int64_t{9}, int64_t{8}),
    sub_rr(int64_t{9}, int64_t{1}),
    add_ri(int64_t{3}, int64_t{1}),
    label("Lr5p_inf_lp"),
    cmp_rr(int64_t{3}, int64_t{12}),
    jcc("a", "Lr5p_inf_done"),
    cmp_rr(int64_t{14}, int64_t{13}),
    jcc("a", "Lr5p_inf_done"),
    mov_rm(int64_t{6}, int64_t{3}, int64_t{0}),
    mov_rr(int64_t{1}, int64_t{9}),
    shl_rcl(int64_t{6}),
    or_rr(int64_t{0}, int64_t{6}),
    mov_ri(int64_t{1}, int64_t{63}),
    sub_rr(int64_t{1}, int64_t{9}),
    shr_ri(int64_t{1}, int64_t{3}),
    add_rr(int64_t{3}, int64_t{1}),
    or_ri(int64_t{9}, int64_t{56})
  );
  const auto a1 = xa_r5x_inflate_lit_step(
    xa_r5x_inflate_lit_step(
      xa_r5x_inflate_lit_step(xa_r5x_inflate_lit_step(a0, "Lr5p_inf_m0"), "Lr5p_inf_m0"),
      "Lr5p_inf_m"
    ),
    "Lr5p_inf_m"
  );
  const auto a5a = xa_asm(
    a1,
    jmp("Lr5p_inf_lp"),
    label("Lr5p_inf_m"),
    cmp_ri(int64_t{2}, int64_t{134217728}),
    jcc("b", "Lr5p_inf_done"),
    cmp_ri(int64_t{9}, int64_t{44}),
    jcc("ae", "Lr5p_inf_mr"),
    cmp_rr(int64_t{3}, int64_t{12}),
    jcc("a", "Lr5p_inf_done"),
    mov_rm(int64_t{6}, int64_t{3}, int64_t{0}),
    mov_rr(int64_t{1}, int64_t{9}),
    shl_rcl(int64_t{6}),
    or_rr(int64_t{0}, int64_t{6}),
    mov_ri(int64_t{1}, int64_t{63}),
    sub_rr(int64_t{1}, int64_t{9}),
    shr_ri(int64_t{1}, int64_t{3}),
    add_rr(int64_t{3}, int64_t{1}),
    or_ri(int64_t{9}, int64_t{56}),
    jmp("Lr5p_inf_mr"),
    label("Lr5p_inf_m0"),
    cmp_ri(int64_t{2}, int64_t{134217728}),
    jcc("b", "Lr5p_inf_done"),
    label("Lr5p_inf_mr"),
    cmp_ri(int64_t{2}, int64_t{536870912}),
    jcc("b", "Lr5p_inf_mgo"),
    mov_rr(int64_t{1}, int64_t{2}),
    and_ri(int64_t{1}, int64_t{15}),
    cmp_ri(int64_t{1}, int64_t{1}),
    jcc("b", "Lr5p_inf_done"),
    cmp_ri(int64_t{1}, int64_t{4}),
    jcc("a", "Lr5p_inf_done"),
    mov_rr(int64_t{6}, int64_t{2}),
    shr_ri(int64_t{6}, int64_t{4}),
    and_ri(int64_t{6}, int64_t{4095}),
    mov_ri(int64_t{7}, int64_t{1}),
    shl_rcl(int64_t{7}),
    sub_ri(int64_t{7}, int64_t{1}),
    mov_rr(int64_t{11}, int64_t{0}),
    shr_ri(int64_t{11}, int64_t{11}),
    and_rr(int64_t{11}, int64_t{7}),
    add_rr(int64_t{6}, int64_t{11}),
    cmp_ri(int64_t{6}, int64_t{3072}),
    jcc("ae", "Lr5p_inf_done"),
    shl_ri(int64_t{6}, int64_t{2}),
    add_rr(int64_t{6}, int64_t{15}),
    mov_rm32(int64_t{2}, int64_t{6}, int64_t{0}),
    cmp_ri(int64_t{2}, int64_t{134217728}),
    jcc("ae", "Lr5p_inf_mgo"),
    mov_rr(int64_t{6}, int64_t{2}),
    sub_ri(int64_t{6}, int64_t{16777216}),
    cmp_ri(int64_t{6}, int64_t{16777216}),
    jcc("ae", "Lr5p_inf_done"),
    mov_rr(int64_t{1}, int64_t{2}),
    and_ri(int64_t{1}, int64_t{15}),
    cmp_ri(int64_t{1}, int64_t{12}),
    jcc("b", "Lr5p_inf_done"),
    mov_rr(int64_t{6}, int64_t{2}),
    shr_ri(int64_t{6}, int64_t{8}),
    mov_mr8(int64_t{14}, int64_t{0}, int64_t{6}),
    add_ri(int64_t{14}, int64_t{1}),
    shr_rcl(int64_t{0}),
    sub_rr(int64_t{9}, int64_t{1}),
    jmp("Lr5p_inf_lp"),
    label("Lr5p_inf_mgo"),
    cmp_ri(int64_t{2}, int64_t{268435456}),
    jcc("ae", "Lr5p_inf_done"),
    mov_rr(int64_t{1}, int64_t{2}),
    and_ri(int64_t{1}, int64_t{15}),
    jcc("e", "Lr5p_inf_done"),
    mov_rr(int64_t{6}, int64_t{2}),
    shr_ri(int64_t{6}, int64_t{22}),
    and_ri(int64_t{6}, int64_t{7}),
    mov_rr(int64_t{11}, int64_t{0}),
    shr_rcl(int64_t{11}),
    mov_rr(int64_t{7}, int64_t{1}),
    add_rr(int64_t{7}, int64_t{6})
  );
  const auto a5b = xa_asm(
    xa_r5x_raw(
      a5a,
      sexp(int64_t{15}, int64_t{183}, int64_t{116}, int64_t{116}, int64_t{16})
    ),
    and_rr(int64_t{11}, int64_t{6}),
    shr_ri(int64_t{2}, int64_t{13}),
    and_ri(int64_t{2}, int64_t{511}),
    add_rr(int64_t{2}, int64_t{11}),
    mov_rr(int64_t{6}, int64_t{2}),
    sub_ri(int64_t{6}, int64_t{1}),
    cmp_ri(int64_t{6}, int64_t{257}),
    jcc("a", "Lr5p_inf_done"),
    mov_rr(int64_t{10}, int64_t{0}),
    mov_rr(int64_t{1}, int64_t{7}),
    shr_rcl(int64_t{10}),
    mov_rr(int64_t{6}, int64_t{10}),
    and_ri(int64_t{6}, int64_t{1023})
  );
  const auto a5c = xa_asm(
    xa_r5x_raw(
      a5b,
      sexp(
        int64_t{65},
        int64_t{139},
        int64_t{180},
        int64_t{183},
        int64_t{0},
        int64_t{48},
        int64_t{0},
        int64_t{0}
      )
    ),
    cmp_ri(int64_t{6}, int64_t{268435456}),
    jcc("ae", "Lr5p_inf_done"),
    mov_rr(int64_t{1}, int64_t{6}),
    and_ri(int64_t{1}, int64_t{15}),
    jcc("e", "Lr5p_inf_done"),
    mov_rr(int64_t{11}, int64_t{10}),
    shr_rcl(int64_t{11}),
    mov_rr(int64_t{10}, int64_t{6}),
    shr_ri(int64_t{10}, int64_t{24}),
    and_ri(int64_t{10}, int64_t{15}),
    add_rr(int64_t{7}, int64_t{1}),
    add_rr(int64_t{7}, int64_t{10}),
    cmp_rr(int64_t{7}, int64_t{9}),
    jcc("a", "Lr5p_inf_done")
  );
  const auto a5d = xa_asm(
    xa_r5x_raw(
      a5c,
      sexp(int64_t{70}, int64_t{15}, int64_t{183}, int64_t{84}, int64_t{84}, int64_t{16})
    ),
    and_rr(int64_t{11}, int64_t{10}),
    shr_ri(int64_t{6}, int64_t{9}),
    and_ri(int64_t{6}, int64_t{32767}),
    add_rr(int64_t{6}, int64_t{11}),
    mov_rm(int64_t{10}, int64_t{4}, int64_t{0}),
    mov_rr(int64_t{11}, int64_t{14}),
    sub_rr(int64_t{11}, int64_t{10}),
    sub_ri(int64_t{6}, int64_t{1}),
    cmp_rr(int64_t{6}, int64_t{11}),
    jcc("ae", "Lr5p_inf_done"),
    add_ri(int64_t{6}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{7}),
    shr_rcl(int64_t{0}),
    sub_rr(int64_t{9}, int64_t{7}),
    mov_rr(int64_t{7}, int64_t{14}),
    add_rr(int64_t{14}, int64_t{2}),
    mov_rr(int64_t{10}, int64_t{7}),
    sub_rr(int64_t{10}, int64_t{6}),
    cmp_ri(int64_t{6}, int64_t{16}),
    jcc("b", "Lr5p_inf_csmall"),
    movdqu_xm(int64_t{0}, int64_t{10}, int64_t{0}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{0}),
    movdqu_xm(int64_t{0}, int64_t{10}, int64_t{16}),
    movdqu_mx(int64_t{7}, int64_t{16}, int64_t{0}),
    cmp_ri(int64_t{2}, int64_t{32}),
    jcc("le", "Lr5p_inf_lp"),
    add_ri(int64_t{10}, int64_t{32}),
    add_ri(int64_t{7}, int64_t{32}),
    sub_ri(int64_t{2}, int64_t{32}),
    label("Lr5p_inf_csixteen"),
    movdqu_xm(int64_t{0}, int64_t{10}, int64_t{0}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{10}, int64_t{16}),
    add_ri(int64_t{7}, int64_t{16}),
    sub_ri(int64_t{2}, int64_t{16}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("g", "Lr5p_inf_csixteen"),
    jmp("Lr5p_inf_lp"),
    label("Lr5p_inf_csmall"),
    cmp_ri(int64_t{6}, int64_t{1}),
    jcc("ne", "Lr5p_inf_cd2"),
    movzx_rm8(int64_t{11}, int64_t{10}, int64_t{0}),
    mov_ri(int64_t{1}, int64_t{72340172838076673LL}),
    imul_rr(int64_t{11}, int64_t{1}),
    label("Lr5p_inf_rle"),
    movq_xr(int64_t{0}, int64_t{11})
  );
  const auto a5e = xa_asm(
    xa_r5x_raw(a5d, sexp(int64_t{102}, int64_t{15}, int64_t{108}, int64_t{192})),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{0}),
    movdqu_mx(int64_t{7}, int64_t{16}, int64_t{0}),
    cmp_ri(int64_t{2}, int64_t{32}),
    jcc("le", "Lr5p_inf_lp"),
    add_ri(int64_t{7}, int64_t{32}),
    sub_ri(int64_t{2}, int64_t{32}),
    label("Lr5p_inf_rle16_lp"),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{7}, int64_t{16}),
    sub_ri(int64_t{2}, int64_t{16}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("g", "Lr5p_inf_rle16_lp"),
    jmp("Lr5p_inf_lp"),
    label("Lr5p_inf_cd2"),
    cmp_ri(int64_t{6}, int64_t{2}),
    jcc("ne", "Lr5p_inf_cd34"),
    movzx_rm16(int64_t{11}, int64_t{10}, int64_t{0}),
    mov_rr(int64_t{1}, int64_t{11}),
    shl_ri(int64_t{1}, int64_t{16}),
    or_rr(int64_t{11}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{11}),
    shl_ri(int64_t{1}, int64_t{32}),
    or_rr(int64_t{11}, int64_t{1}),
    jmp("Lr5p_inf_rle"),
    label("Lr5p_inf_cd34"),
    cmp_ri(int64_t{6}, int64_t{4}),
    jcc("ne", "Lr5p_inf_cd3"),
    mov_rm32(int64_t{11}, int64_t{10}, int64_t{0}),
    mov_rr(int64_t{1}, int64_t{11}),
    shl_ri(int64_t{1}, int64_t{32}),
    or_rr(int64_t{11}, int64_t{1}),
    jmp("Lr5p_inf_rle"),
    label("Lr5p_inf_cd3"),
    cmp_ri(int64_t{6}, int64_t{3}),
    jcc("ne", "Lr5p_inf_ceight"),
    mov_rm32(int64_t{11}, int64_t{10}, int64_t{0}),
    and_ri(int64_t{11}, int64_t{16777215}),
    mov_rr(int64_t{1}, int64_t{11}),
    shl_ri(int64_t{1}, int64_t{24}),
    or_rr(int64_t{11}, int64_t{1}),
    label("Lr5p_inf_rle3"),
    mov_mr(int64_t{7}, int64_t{0}, int64_t{11}),
    add_ri(int64_t{7}, int64_t{6}),
    sub_ri(int64_t{2}, int64_t{6}),
    jcc("g", "Lr5p_inf_rle3"),
    jmp("Lr5p_inf_lp"),
    label("Lr5p_inf_ceight"),
    cmp_ri(int64_t{6}, int64_t{8}),
    jcc("b", "Lr5p_inf_cone"),
    label("Lr5p_inf_ceight_lp"),
    mov_rm(int64_t{11}, int64_t{10}, int64_t{0}),
    mov_mr(int64_t{7}, int64_t{0}, int64_t{11}),
    add_ri(int64_t{10}, int64_t{8}),
    add_ri(int64_t{7}, int64_t{8}),
    sub_ri(int64_t{2}, int64_t{8}),
    jcc("g", "Lr5p_inf_ceight_lp"),
    jmp("Lr5p_inf_lp"),
    label("Lr5p_inf_cone"),
    movzx_rm8(int64_t{11}, int64_t{10}, int64_t{0}),
    mov_mr8(int64_t{7}, int64_t{0}, int64_t{11}),
    add_ri(int64_t{10}, int64_t{1}),
    add_ri(int64_t{7}, int64_t{1}),
    sub_ri(int64_t{2}, int64_t{1}),
    jcc("g", "Lr5p_inf_cone"),
    jmp("Lr5p_inf_lp"),
    label("Lr5p_inf_done"),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{8}),
    mov_rm(int64_t{10}, int64_t{4}, int64_t{0}),
    sub_rr(int64_t{3}, int64_t{5}),
    shl_ri(int64_t{3}, int64_t{3}),
    sub_rr(int64_t{3}, int64_t{9}),
    mov_mr(int64_t{8}, int64_t{0}, int64_t{3}),
    sub_rr(int64_t{14}, int64_t{10}),
    mov_mr(int64_t{8}, int64_t{8}, int64_t{14}),
    add_ri(int64_t{4}, int64_t{56}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    pop(int64_t{5}),
    mov_ri(int64_t{0}, int64_t{1}),
    jmp(int64_t{29})
  );
  return a5e;
}

/// Emit 15-diagonal pure-VEX in-register 8x8 i16 Zigzag from xmm0..xmm7 (rows 0..7) -> [rsp+0..127]
/// AND builds the exact 64-bit zigzag nonzero bitmask directly into r5(rbp) IN REGISTERS (ZERO [rsp] readback = ZERO store-forwarding stall!).
/// Expects rev16 vpshufb mask [14,15,12,13,...,0,1] at [rsp+rev-off] (16B). Clobbers xmm0..xmm15, rax(0), rcx(1), rdx(2), r5(rbp).
// local
[[nodiscard]] AlVal xa_r5x_zz16_store(auto acc, auto rev_off) {
  const auto a0 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                acc,
                int64_t{3},
                int64_t{0},
                int64_t{0},
                int64_t{1},
                int64_t{15},
                int64_t{1},
                int64_t{1},
                int64_t{14}
              ),
              int64_t{3},
              int64_t{0},
              int64_t{0},
              int64_t{2},
              int64_t{15},
              int64_t{2},
              int64_t{2},
              int64_t{12}
            ),
            int64_t{3},
            int64_t{0},
            int64_t{0},
            int64_t{3},
            int64_t{15},
            int64_t{3},
            int64_t{3},
            int64_t{10}
          ),
          int64_t{3},
          int64_t{0},
          int64_t{0},
          int64_t{4},
          int64_t{15},
          int64_t{4},
          int64_t{4},
          int64_t{8}
        ),
        int64_t{3},
        int64_t{0},
        int64_t{0},
        int64_t{5},
        int64_t{15},
        int64_t{5},
        int64_t{5},
        int64_t{6}
      ),
      int64_t{3},
      int64_t{0},
      int64_t{0},
      int64_t{6},
      int64_t{15},
      int64_t{6},
      int64_t{6},
      int64_t{4}
    ),
    int64_t{3},
    int64_t{0},
    int64_t{0},
    int64_t{7},
    int64_t{15},
    int64_t{7},
    int64_t{7},
    int64_t{2}
  );
  const auto a1 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vmem(
            xa_r5x_tr8x8_reg(a0),
            int64_t{1},
            int64_t{0},
            int64_t{2},
            int64_t{111},
            int64_t{15},
            int64_t{4},
            rev_off
          ),
          int64_t{2},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{15},
          int64_t{-1}
        ),
        int64_t{2},
        int64_t{0},
        int64_t{0},
        int64_t{4},
        int64_t{0},
        int64_t{4},
        int64_t{15},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{0},
      int64_t{8},
      int64_t{0},
      int64_t{8},
      int64_t{15},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{10},
    int64_t{0},
    int64_t{10},
    int64_t{15},
    int64_t{-1}
  );
  const auto m0 = xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              a1,
              int64_t{1},
              int64_t{0},
              int64_t{0},
              int64_t{15},
              int64_t{239},
              int64_t{15},
              int64_t{15},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{117},
            int64_t{12},
            int64_t{15},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{2},
          int64_t{117},
          int64_t{13},
          int64_t{15},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{12},
        int64_t{99},
        int64_t{12},
        int64_t{13},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{215},
      int64_t{0},
      int64_t{12},
      int64_t{-1}
    ),
    xor_ri(int64_t{0}, int64_t{65535}),
    mov_rr(int64_t{5}, int64_t{0}),
    shr_ri(int64_t{5}, int64_t{7}),
    and_ri(int64_t{5}, int64_t{7}),
    mov_rr(int64_t{2}, int64_t{0}),
    and_ri(int64_t{2}, int64_t{127}),
    shl_ri(int64_t{2}, int64_t{36}),
    or_rr(int64_t{5}, int64_t{2}),
    shr_ri(int64_t{0}, int64_t{10}),
    shl_ri(int64_t{0}, int64_t{43}),
    or_rr(int64_t{5}, int64_t{0})
  );
  const auto m1 = xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            m0,
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{4},
            int64_t{117},
            int64_t{12},
            int64_t{15},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{6},
          int64_t{117},
          int64_t{13},
          int64_t{15},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{12},
        int64_t{99},
        int64_t{12},
        int64_t{13},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{215},
      int64_t{0},
      int64_t{12},
      int64_t{-1}
    ),
    xor_ri(int64_t{0}, int64_t{65535}),
    mov_rr(int64_t{2}, int64_t{0}),
    shr_ri(int64_t{2}, int64_t{5}),
    and_ri(int64_t{2}, int64_t{127}),
    shl_ri(int64_t{2}, int64_t{3}),
    or_rr(int64_t{5}, int64_t{2}),
    mov_rr(int64_t{2}, int64_t{0}),
    and_ri(int64_t{2}, int64_t{31}),
    shl_ri(int64_t{2}, int64_t{49}),
    or_rr(int64_t{5}, int64_t{2}),
    shr_ri(int64_t{0}, int64_t{12}),
    shl_ri(int64_t{0}, int64_t{54}),
    or_rr(int64_t{5}, int64_t{0})
  );
  const auto m2 = xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            m1,
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{8},
            int64_t{117},
            int64_t{12},
            int64_t{15},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{9},
          int64_t{117},
          int64_t{13},
          int64_t{15},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{12},
        int64_t{99},
        int64_t{12},
        int64_t{13},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{215},
      int64_t{0},
      int64_t{12},
      int64_t{-1}
    ),
    xor_ri(int64_t{0}, int64_t{65535}),
    mov_rr(int64_t{2}, int64_t{0}),
    shr_ri(int64_t{2}, int64_t{3}),
    and_ri(int64_t{2}, int64_t{2047}),
    shl_ri(int64_t{2}, int64_t{10}),
    or_rr(int64_t{5}, int64_t{2}),
    mov_rr(int64_t{2}, int64_t{0}),
    and_ri(int64_t{2}, int64_t{7}),
    shl_ri(int64_t{2}, int64_t{58}),
    or_rr(int64_t{5}, int64_t{2}),
    shr_ri(int64_t{0}, int64_t{14}),
    shl_ri(int64_t{0}, int64_t{61}),
    or_rr(int64_t{5}, int64_t{0})
  );
  const auto m3 = xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            m2,
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{10},
            int64_t{117},
            int64_t{12},
            int64_t{15},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{11},
          int64_t{117},
          int64_t{13},
          int64_t{15},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{12},
        int64_t{99},
        int64_t{12},
        int64_t{13},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{215},
      int64_t{0},
      int64_t{12},
      int64_t{-1}
    ),
    xor_ri(int64_t{0}, int64_t{65535}),
    mov_rr(int64_t{2}, int64_t{0}),
    shr_ri(int64_t{2}, int64_t{1}),
    shl_ri(int64_t{2}, int64_t{21}),
    or_rr(int64_t{5}, int64_t{2}),
    and_ri(int64_t{0}, int64_t{1}),
    shl_ri(int64_t{0}, int64_t{63}),
    or_rr(int64_t{5}, int64_t{0})
  );
  const auto a2 = xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        m3,
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{12},
        int64_t{115},
        int64_t{3},
        int64_t{0},
        int64_t{14}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{126},
      int64_t{12},
      int64_t{0},
      int64_t{-1}
    ),
    mov_mr16(int64_t{4}, int64_t{0}, int64_t{0})
  );
  const auto a3 = xa_r5x_vmem(
    xa_r5x_vmem(
      xa_r5x_vex(
        xa_r5x_vmem(
          a2,
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{126},
          int64_t{2},
          int64_t{4},
          int64_t{2}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{12},
        int64_t{115},
        int64_t{3},
        int64_t{4},
        int64_t{10}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{214},
      int64_t{12},
      int64_t{4},
      int64_t{6}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{214},
    int64_t{6},
    int64_t{4},
    int64_t{12}
  );
  const auto a4 = xa_r5x_vmem(
    xa_r5x_vmem(
      xa_r5x_vex(
        xa_r5x_vmem(
          xa_r5x_vmem(
            xa_r5x_vex(
              a3,
              int64_t{1},
              int64_t{0},
              int64_t{0},
              int64_t{12},
              int64_t{115},
              int64_t{3},
              int64_t{8},
              int64_t{6}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{2},
            int64_t{127},
            int64_t{12},
            int64_t{4},
            int64_t{20}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{2},
          int64_t{127},
          int64_t{9},
          int64_t{4},
          int64_t{30}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{12},
        int64_t{115},
        int64_t{3},
        int64_t{10},
        int64_t{2}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{127},
      int64_t{12},
      int64_t{4},
      int64_t{42}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{2},
    int64_t{127},
    int64_t{11},
    int64_t{4},
    int64_t{56}
  );
  const auto a5 = xa_r5x_vmem(
    xa_r5x_vmem(
      xa_r5x_vex(
        xa_r5x_vmem(
          xa_r5x_vmem(
            xa_r5x_vex(
              xa_r5x_vmem(
                a4,
                int64_t{1},
                int64_t{0},
                int64_t{2},
                int64_t{127},
                int64_t{0},
                int64_t{4},
                int64_t{72}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{0},
              int64_t{12},
              int64_t{115},
              int64_t{3},
              int64_t{2},
              int64_t{4}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{2},
            int64_t{127},
            int64_t{12},
            int64_t{4},
            int64_t{86}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{2},
          int64_t{127},
          int64_t{4},
          int64_t{4},
          int64_t{98}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{12},
        int64_t{115},
        int64_t{3},
        int64_t{6},
        int64_t{8}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{214},
      int64_t{12},
      int64_t{4},
      int64_t{108}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{214},
    int64_t{8},
    int64_t{4},
    int64_t{116}
  );
  return xa_asm(
    xa_r5x_vex(
      xa_r5x_vmem(
        xa_r5x_vex(
          a5,
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{12},
          int64_t{115},
          int64_t{3},
          int64_t{9},
          int64_t{12}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{126},
        int64_t{12},
        int64_t{4},
        int64_t{122}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{126},
      int64_t{10},
      int64_t{0},
      int64_t{-1}
    ),
    mov_mr16(int64_t{4}, int64_t{126}, int64_t{0})
  );
}

/// Emit inline 64-bit bit-buffer append (`rax=bits, rcx=nb, r12=bb, r13=bc-64 in [-64..-1], r14=out`).
/// Calls Lr5j_fl64_sub when bc+nb >= 64 (r13 >= 0, SF=0). Fast path is 4 instructions (zero r11/cmp-64!).
// local
[[nodiscard]] AlVal xa_r5x_jpeg_put64(auto acc, auto lbl_ok, auto lbl_fl) {
  return xa_asm(
    acc,
    add_rr(int64_t{13}, int64_t{1}),
    jcc("ns", lbl_fl),
    shl_rcl(int64_t{12}),
    or_rr(int64_t{12}, int64_t{0}),
    jmp(lbl_ok),
    label(lbl_fl),
    call("Lr5j_fl64_sub"),
    label(lbl_ok)
  );
}

/// Shared callable 64-bit flush + 8-byte SWAR 0xFF check subroutine (`rax=bits, rcx=nb, r12=bb, r13=rem>=0, r14=out`).
/// On entry: r13 = old_bc + nb - 64 = rem in [0..26], so 64 - old_bc = rcx - r13! On exit: r13 = rem - 64 in [-64..-38].
/// Note: `call` pushes 8B, so caller's [rsp+624]/[rsp+632] sit at [rsp+632]/[rsp+640]!
// local
[[nodiscard]] AlVal xa_r5x_jpeg_fl64_sub_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("Lr5j_fl64_sub"),
    sub_rr(int64_t{1}, int64_t{13}),
    shl_rcl(int64_t{12}),
    mov_rr(int64_t{2}, int64_t{0}),
    mov_rr(int64_t{1}, int64_t{13}),
    shr_rcl(int64_t{2}),
    or_rr(int64_t{12}, int64_t{2}),
    mov_rr(int64_t{6}, int64_t{12}),
    xor_ri(int64_t{6}, int64_t{-1}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{632}),
    sub_rr(int64_t{6}, int64_t{2}),
    and_rr(int64_t{6}, int64_t{12}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{640}),
    and_rr(int64_t{6}, int64_t{2}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("ne", "Lr5j_fl64_ff")
  );
  const auto a1 = xa_asm(
    xa_r5x_raw(a0, sexp(int64_t{73}, int64_t{15}, int64_t{204})),
    mov_mr(int64_t{14}, int64_t{0}, int64_t{12}),
    add_ri(int64_t{14}, int64_t{8}),
    mov_rr(int64_t{12}, int64_t{0}),
    sub_ri(int64_t{13}, int64_t{64}),
    ret(),
    label("Lr5j_fl64_ff"),
    mov_ri(int64_t{1}, int64_t{56}),
    label("Lr5j_fl64_lp"),
    mov_rr(int64_t{6}, int64_t{12}),
    shr_rcl(int64_t{6}),
    and_ri(int64_t{6}, int64_t{255}),
    mov_mr8(int64_t{14}, int64_t{0}, int64_t{6}),
    add_ri(int64_t{14}, int64_t{1}),
    cmp_ri(int64_t{6}, int64_t{255}),
    jcc("ne", "Lr5j_fl64_nz"),
    xor_rr(int64_t{6}, int64_t{6}),
    mov_mr8(int64_t{14}, int64_t{0}, int64_t{6}),
    add_ri(int64_t{14}, int64_t{1}),
    label("Lr5j_fl64_nz"),
    sub_ri(int64_t{1}, int64_t{8}),
    jcc("ge", "Lr5j_fl64_lp"),
    mov_rr(int64_t{12}, int64_t{0}),
    sub_ri(int64_t{13}, int64_t{64}),
    ret()
  );
  return a1;
}

/// Emit ONE full 16-pixel row of RGB24 -> 16B Y at [ydst] + 8 horizontal Cb pairs in `cdst` (14 or 6) + 8 Cr pairs in `rdst` (15 or 7).
/// Reuses RG_lo & RG_hi across Y and Cb (-64 VEX ops/MCU!). When add-cb!=0, accumulates Cb directly into ymm14 (freeing ymm6!).
// local
[[nodiscard]] AlVal xa_r5x_rgb16_row(auto acc, auto src, auto ydst, auto cdst, auto rdst) {
  const auto a0 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vmem(
        xa_r5x_vmem(
          xa_r5x_vex(
            xa_r5x_vmem(
              xa_r5x_vmem(
                acc,
                int64_t{1},
                int64_t{0},
                int64_t{2},
                int64_t{111},
                int64_t{0},
                src,
                int64_t{0}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{2},
              int64_t{111},
              int64_t{2},
              src,
              int64_t{24}
            ),
            int64_t{3},
            int64_t{0},
            int64_t{1},
            int64_t{0},
            int64_t{56},
            int64_t{0},
            int64_t{2},
            int64_t{1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{2},
          int64_t{126},
          int64_t{1},
          src,
          int64_t{16}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{126},
        int64_t{2},
        src,
        int64_t{40}
      ),
      int64_t{3},
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{56},
      int64_t{1},
      int64_t{2},
      int64_t{1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{7},
    int64_t{239},
    int64_t{7},
    int64_t{7},
    int64_t{-1}
  );
  const auto a1 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vmem(
          xa_r5x_vex(
            xa_r5x_vmem(
              a0,
              int64_t{2},
              int64_t{1},
              int64_t{1},
              int64_t{90},
              int64_t{2},
              int64_t{4},
              int64_t{1024}
            ),
            int64_t{2},
            int64_t{0},
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{3},
            int64_t{2},
            int64_t{-1}
          ),
          int64_t{2},
          int64_t{1},
          int64_t{1},
          int64_t{90},
          int64_t{2},
          int64_t{4},
          int64_t{1040}
        ),
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{0},
        int64_t{4},
        int64_t{2},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{235},
      int64_t{3},
      int64_t{4},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{96},
    int64_t{3},
    int64_t{7},
    int64_t{-1}
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vmem(
          xa_r5x_vex(
            xa_r5x_vmem(
              a1,
              int64_t{2},
              int64_t{1},
              int64_t{1},
              int64_t{90},
              int64_t{2},
              int64_t{4},
              int64_t{1056}
            ),
            int64_t{2},
            int64_t{0},
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{4},
            int64_t{2},
            int64_t{-1}
          ),
          int64_t{2},
          int64_t{1},
          int64_t{1},
          int64_t{90},
          int64_t{2},
          int64_t{4},
          int64_t{1072}
        ),
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{0},
        int64_t{5},
        int64_t{2},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{4},
      int64_t{235},
      int64_t{4},
      int64_t{5},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{96},
    int64_t{4},
    int64_t{7},
    int64_t{-1}
  );
  const auto a3 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vmem(
          xa_r5x_vex(
            xa_r5x_vmem(
              a2,
              int64_t{2},
              int64_t{1},
              int64_t{1},
              int64_t{90},
              int64_t{2},
              int64_t{4},
              int64_t{1088}
            ),
            int64_t{2},
            int64_t{0},
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{5},
            int64_t{2},
            int64_t{-1}
          ),
          int64_t{2},
          int64_t{1},
          int64_t{1},
          int64_t{90},
          int64_t{2},
          int64_t{4},
          int64_t{1104}
        ),
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{0},
        int64_t{6},
        int64_t{2},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{235},
      int64_t{5},
      int64_t{6},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{96},
    int64_t{5},
    int64_t{7},
    int64_t{-1}
  );
  const auto ay0 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a3,
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  int64_t{3},
                  int64_t{97},
                  int64_t{0},
                  int64_t{4},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{0},
                int64_t{245},
                int64_t{1},
                int64_t{10},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{5},
              int64_t{97},
              int64_t{2},
              int64_t{7},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{2},
            int64_t{114},
            int64_t{6},
            int64_t{2},
            int64_t{15}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{1},
          int64_t{254},
          int64_t{1},
          int64_t{2},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{254},
        int64_t{1},
        int64_t{13},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{114},
      int64_t{2},
      int64_t{1},
      int64_t{16}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{97},
    int64_t{2},
    int64_t{4},
    int64_t{-1}
  );
  const auto ay1 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            ay0,
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{0},
            int64_t{245},
            int64_t{0},
            int64_t{8},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{2},
          int64_t{245},
          int64_t{2},
          int64_t{9},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{254},
        int64_t{0},
        int64_t{2},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{254},
      int64_t{0},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{114},
    int64_t{2},
    int64_t{0},
    int64_t{16}
  );
  const auto ay2 = xa_r5x_vmem(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  xa_r5x_vex(
                    xa_r5x_vex(
                      xa_r5x_vex(
                        ay1,
                        int64_t{1},
                        int64_t{0},
                        int64_t{1},
                        int64_t{3},
                        int64_t{105},
                        int64_t{2},
                        int64_t{4},
                        int64_t{-1}
                      ),
                      int64_t{1},
                      int64_t{0},
                      int64_t{1},
                      int64_t{5},
                      int64_t{105},
                      int64_t{6},
                      int64_t{4},
                      int64_t{-1}
                    ),
                    int64_t{1},
                    int64_t{0},
                    int64_t{1},
                    int64_t{2},
                    int64_t{245},
                    int64_t{2},
                    int64_t{8},
                    int64_t{-1}
                  ),
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  int64_t{6},
                  int64_t{245},
                  int64_t{6},
                  int64_t{9},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{2},
                int64_t{254},
                int64_t{2},
                int64_t{6},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{2},
              int64_t{254},
              int64_t{2},
              int64_t{12},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{2},
            int64_t{114},
            int64_t{2},
            int64_t{2},
            int64_t{16}
          ),
          int64_t{2},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{43},
          int64_t{0},
          int64_t{2},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{103},
        int64_t{0},
        int64_t{0},
        int64_t{-1}
      ),
      int64_t{3},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{216}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{2},
    int64_t{127},
    int64_t{0},
    ydst,
    int64_t{0}
  );
  const auto ac1 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  ay2,
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  int64_t{3},
                  int64_t{105},
                  int64_t{0},
                  int64_t{4},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{0},
                int64_t{245},
                int64_t{0},
                int64_t{10},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{5},
              int64_t{105},
              int64_t{2},
              int64_t{7},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{2},
            int64_t{114},
            int64_t{6},
            int64_t{2},
            int64_t{15}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{254},
          int64_t{0},
          int64_t{2},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{254},
        int64_t{0},
        int64_t{13},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{114},
      int64_t{2},
      int64_t{0},
      int64_t{16}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{2},
    cdst,
    int64_t{0},
    int64_t{-1}
  );
  const auto ar0 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                ac1,
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{4},
                int64_t{97},
                int64_t{0},
                int64_t{5},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{0},
              int64_t{245},
              int64_t{0},
              int64_t{11},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{3},
            int64_t{97},
            int64_t{2},
            int64_t{7},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{2},
          int64_t{114},
          int64_t{6},
          int64_t{2},
          int64_t{15}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{254},
        int64_t{0},
        int64_t{2},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{254},
      int64_t{0},
      int64_t{13},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{114},
    int64_t{2},
    int64_t{0},
    int64_t{16}
  );
  return xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  ar0,
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  int64_t{4},
                  int64_t{105},
                  int64_t{1},
                  int64_t{5},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{1},
                int64_t{245},
                int64_t{1},
                int64_t{11},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{3},
              int64_t{105},
              int64_t{2},
              int64_t{7},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{2},
            int64_t{114},
            int64_t{6},
            int64_t{2},
            int64_t{15}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{1},
          int64_t{254},
          int64_t{1},
          int64_t{2},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{254},
        int64_t{1},
        int64_t{13},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{114},
      int64_t{2},
      int64_t{1},
      int64_t{16}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{2},
    rdst,
    int64_t{1},
    int64_t{-1}
  );
}

/// Inline 16x16 RGB24 -> 384B L1-hot stack [rsp+640..1023] converter via true 16-px 256-bit AVX2!
/// 8 iterations (32 px/iter), 0 stack spills, 16B Y stores, 8B Cb/Cr stores!
// local
[[nodiscard]] AlVal xa_r5x_rgb16_l1_onto(auto acc) {
  const auto a0 = xa_r5x_vsplat32(
    xa_r5x_vsplat32(
      xa_r5x_vsplat32(
        xa_r5x_vsplat32(
          xa_r5x_vsplat32(
            xa_r5x_vsplat32(
              xa_asm(
                acc,
                label("Lr5j_rgb16_l1"),
                mov_rm(int64_t{0}, int64_t{4}, int64_t{432}),
                mov_rr(int64_t{2}, int64_t{0}),
                shl_ri(int64_t{2}, int64_t{5}),
                shl_ri(int64_t{0}, int64_t{4}),
                add_rr(int64_t{2}, int64_t{0}),
                mov_rm(int64_t{0}, int64_t{4}, int64_t{392}),
                add_rr(int64_t{2}, int64_t{0}),
                mov_rm(int64_t{11}, int64_t{4}, int64_t{400}),
                mov_rr(int64_t{1}, int64_t{2}),
                add_rr(int64_t{1}, int64_t{11}),
                mov_rr(int64_t{6}, int64_t{4}),
                add_ri(int64_t{6}, int64_t{640}),
                mov_rr(int64_t{10}, int64_t{6}),
                add_ri(int64_t{10}, int64_t{16}),
                mov_rr(int64_t{7}, int64_t{4}),
                add_ri(int64_t{7}, int64_t{896}),
                mov_rr(int64_t{9}, int64_t{4}),
                add_ri(int64_t{9}, int64_t{960}),
                mov_ri(int64_t{3}, int64_t{8})
              ),
              int64_t{8},
              int64_t{0},
              xa_r5x_p16(int64_t{19595}, int64_t{5703})
            ),
            int64_t{9},
            int64_t{0},
            xa_r5x_p16(int64_t{7471}, int64_t{32767})
          ),
          int64_t{10},
          int64_t{0},
          xa_r5x_p16(int64_t{-11059}, int64_t{-21709})
        ),
        int64_t{11},
        int64_t{0},
        xa_r5x_p16(int64_t{-27439}, int64_t{-5329})
      ),
      int64_t{12},
      int64_t{0},
      int64_t{32768}
    ),
    int64_t{13},
    int64_t{0},
    int64_t{8421375}
  );
  const auto a1 = xa_r5x_rgb16_row(
    xa_r5x_rgb16_row(
      xa_asm(a0, label("Lr5j_r16_lp")),
      int64_t{2},
      int64_t{6},
      int64_t{14},
      int64_t{15}
    ),
    int64_t{1},
    int64_t{10},
    int64_t{6},
    int64_t{7}
  );
  const auto a2 = xa_r5x_vmem(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vmem(
                  a1,
                  int64_t{2},
                  int64_t{1},
                  int64_t{1},
                  int64_t{90},
                  int64_t{2},
                  int64_t{4},
                  int64_t{1120}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{6},
                int64_t{254},
                int64_t{6},
                int64_t{14},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{6},
              int64_t{254},
              int64_t{6},
              int64_t{2},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{6},
            int64_t{114},
            int64_t{2},
            int64_t{6},
            int64_t{2}
          ),
          int64_t{2},
          int64_t{0},
          int64_t{1},
          int64_t{6},
          int64_t{43},
          int64_t{6},
          int64_t{6},
          int64_t{-1}
        ),
        int64_t{3},
        int64_t{1},
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{6},
        int64_t{6},
        int64_t{216}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{6},
      int64_t{103},
      int64_t{6},
      int64_t{6},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{214},
    int64_t{6},
    int64_t{7},
    int64_t{0}
  );
  const auto a3 = xa_r5x_vmem(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                a2,
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{7},
                int64_t{254},
                int64_t{7},
                int64_t{15},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{7},
              int64_t{254},
              int64_t{7},
              int64_t{2},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{7},
            int64_t{114},
            int64_t{2},
            int64_t{7},
            int64_t{2}
          ),
          int64_t{2},
          int64_t{0},
          int64_t{1},
          int64_t{7},
          int64_t{43},
          int64_t{7},
          int64_t{7},
          int64_t{-1}
        ),
        int64_t{3},
        int64_t{1},
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{7},
        int64_t{7},
        int64_t{216}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{7},
      int64_t{103},
      int64_t{7},
      int64_t{7},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{214},
    int64_t{7},
    int64_t{9},
    int64_t{0}
  );
  return xa_asm(
    a3,
    mov_rm(int64_t{11}, int64_t{4}, int64_t{400}),
    shl_ri(int64_t{11}, int64_t{1}),
    add_rr(int64_t{2}, int64_t{11}),
    add_rr(int64_t{1}, int64_t{11}),
    add_ri(int64_t{6}, int64_t{32}),
    add_ri(int64_t{10}, int64_t{32}),
    add_ri(int64_t{7}, int64_t{8}),
    add_ri(int64_t{9}, int64_t{8}),
    sub_ri(int64_t{3}, int64_t{1}),
    jcc("ne", "Lr5j_r16_lp"),
    jmp("Lr5j_r16_dn")
  );
}

/// Emit inline 32-bit JPEG SWAR flush (used by flt 14 Lr5j_emit).
/// Zero r12 masking needed: bits above bc in r12 are shifted past bit 31 by `shr cl` + ignored by 32-bit bswap32/mov-mr32!
// local
[[nodiscard]] AlVal xa_r5x_jpeg_flush32(auto acc, auto lbl_skip, auto lbl_ff, auto lbl_fflp, auto lbl_ffnz) {
  return xa_asm(
    acc,
    cmp_ri(int64_t{13}, int64_t{32}),
    jcc("b", lbl_skip),
    sub_ri(int64_t{13}, int64_t{32}),
    mov_rr(int64_t{0}, int64_t{12}),
    mov_rr(int64_t{1}, int64_t{13}),
    shr_rcl(int64_t{0}),
    shl_ri(int64_t{0}, int64_t{32}),
    shr_ri(int64_t{0}, int64_t{32}),
    mov_rr(int64_t{6}, int64_t{0}),
    xor_ri(int64_t{6}, int64_t{-1}),
    sub_ri(int64_t{6}, int64_t{16843009}),
    and_rr(int64_t{6}, int64_t{0}),
    and_ri(int64_t{6}, int64_t{-2139062144}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("ne", lbl_ff),
    bswap32(int64_t{0}),
    mov_mr32(int64_t{14}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{14}, int64_t{4}),
    jmp(lbl_skip),
    label(lbl_ff),
    mov_ri(int64_t{1}, int64_t{24}),
    label(lbl_fflp),
    mov_rr(int64_t{6}, int64_t{0}),
    shr_rcl(int64_t{6}),
    and_ri(int64_t{6}, int64_t{255}),
    mov_mr8(int64_t{14}, int64_t{0}, int64_t{6}),
    add_ri(int64_t{14}, int64_t{1}),
    cmp_ri(int64_t{6}, int64_t{255}),
    jcc("ne", lbl_ffnz),
    xor_rr(int64_t{6}, int64_t{6}),
    mov_mr8(int64_t{14}, int64_t{0}, int64_t{6}),
    add_ri(int64_t{14}, int64_t{1}),
    label(lbl_ffnz),
    sub_ri(int64_t{1}, int64_t{8}),
    jcc("ge", lbl_fflp),
    label(lbl_skip)
  );
}

/// Emit flt 14 (R5 JPEG SWAR token bitstream emitter): rdi=14, rsi=dp(out), rdx=rp(toks), rcx=pp(htab), r8=cnt.
// local
[[nodiscard]] AlVal xa_r5x_jpeg_emit_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("Lr5j_emit"),
    push(int64_t{5}),
    push(int64_t{3}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    mov_rr(int64_t{5}, int64_t{6}),
    mov_rr(int64_t{3}, int64_t{2}),
    mov_rr(int64_t{15}, int64_t{1}),
    mov_rr(int64_t{7}, int64_t{8}),
    mov_rm32(int64_t{14}, int64_t{5}, int64_t{0}),
    add_rr(int64_t{14}, int64_t{5}),
    mov_rm32(int64_t{8}, int64_t{5}, int64_t{4}),
    sub_ri(int64_t{8}, int64_t{16}),
    add_rr(int64_t{8}, int64_t{5}),
    mov_rm(int64_t{12}, int64_t{5}, int64_t{12}),
    mov_rm32(int64_t{13}, int64_t{5}, int64_t{20}),
    xor_rr(int64_t{9}, int64_t{9}),
    label("Lr5j_emit_lp"),
    cmp_rr(int64_t{9}, int64_t{7}),
    jcc("ae", "Lr5j_emit_done"),
    cmp_rr(int64_t{14}, int64_t{8}),
    jcc("a", "Lr5j_emit_done"),
    mov_rr(int64_t{11}, int64_t{9}),
    shl_ri(int64_t{11}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{3}),
    mov_rm32(int64_t{2}, int64_t{11}, int64_t{0}),
    movsx_rr(int64_t{32}, int64_t{2}, int64_t{2}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("l", "Lr5j_emit_done"),
    cmp_ri(int64_t{2}, int64_t{67108864}),
    jcc("ge", "Lr5j_emit_done"),
    mov_rr(int64_t{11}, int64_t{2}),
    shr_ri(int64_t{11}, int64_t{16}),
    and_ri(int64_t{11}, int64_t{1023}),
    shl_ri(int64_t{11}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{15}),
    mov_rm32(int64_t{0}, int64_t{11}, int64_t{0}),
    mov_rr(int64_t{6}, int64_t{0}),
    shr_ri(int64_t{6}, int64_t{16}),
    and_ri(int64_t{0}, int64_t{65535}),
    mov_rr(int64_t{1}, int64_t{2}),
    shr_ri(int64_t{1}, int64_t{12}),
    and_ri(int64_t{1}, int64_t{15}),
    mov_rr(int64_t{10}, int64_t{6}),
    add_rr(int64_t{10}, int64_t{1}),
    cmp_ri(int64_t{10}, int64_t{32}),
    jcc("a", "Lr5j_emit_done"),
    shl_rcl(int64_t{0}),
    and_ri(int64_t{2}, int64_t{4095}),
    or_rr(int64_t{0}, int64_t{2}),
    mov_rr(int64_t{1}, int64_t{10}),
    shl_rcl(int64_t{12}),
    or_rr(int64_t{12}, int64_t{0}),
    add_rr(int64_t{13}, int64_t{10})
  );
  const auto a1 = xa_r5x_jpeg_flush32(a0, "Lr5j_emit_nf", "Lr5j_emit_ff", "Lr5j_emit_fl", "Lr5j_emit_fn");
  return xa_asm(
    a1,
    add_ri(int64_t{9}, int64_t{1}),
    jmp("Lr5j_emit_lp"),
    label("Lr5j_emit_done"),
    label("Lr5j_emit_dr"),
    cmp_ri(int64_t{13}, int64_t{8}),
    jcc("b", "Lr5j_emit_st"),
    sub_ri(int64_t{13}, int64_t{8}),
    mov_rr(int64_t{6}, int64_t{12}),
    mov_rr(int64_t{1}, int64_t{13}),
    shr_rcl(int64_t{6}),
    and_ri(int64_t{6}, int64_t{255}),
    mov_mr8(int64_t{14}, int64_t{0}, int64_t{6}),
    add_ri(int64_t{14}, int64_t{1}),
    cmp_ri(int64_t{6}, int64_t{255}),
    jcc("ne", "Lr5j_emit_dnz"),
    xor_rr(int64_t{6}, int64_t{6}),
    mov_mr8(int64_t{14}, int64_t{0}, int64_t{6}),
    add_ri(int64_t{14}, int64_t{1}),
    label("Lr5j_emit_dnz"),
    mov_ri(int64_t{11}, int64_t{1}),
    shl_rcl(int64_t{11}),
    sub_ri(int64_t{11}, int64_t{1}),
    and_rr(int64_t{12}, int64_t{11}),
    jmp("Lr5j_emit_dr"),
    label("Lr5j_emit_st"),
    sub_rr(int64_t{14}, int64_t{5}),
    mov_mr32(int64_t{5}, int64_t{0}, int64_t{14}),
    mov_mr(int64_t{5}, int64_t{12}, int64_t{12}),
    mov_mr32(int64_t{5}, int64_t{20}, int64_t{13}),
    mov_mr32(int64_t{5}, int64_t{56}, int64_t{9}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    pop(int64_t{5}),
    mov_ri(int64_t{0}, int64_t{1}),
    jmp(int64_t{29})
  );
}

/// Pure-VEX 128-bit AVX2 8x8 i16 transpose IN REGISTERS: xmm0..7 -> transposed rows in xmm0,2,4,6,8,9,10,11 (zero stack!).
// local
[[nodiscard]] AlVal xa_r5x_tr8x8_reg(auto acc) {
  const auto a1 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  acc,
                  int64_t{1},
                  int64_t{0},
                  int64_t{0},
                  int64_t{0},
                  int64_t{105},
                  int64_t{8},
                  int64_t{1},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{97},
                int64_t{0},
                int64_t{1},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{0},
              int64_t{2},
              int64_t{105},
              int64_t{9},
              int64_t{3},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{2},
            int64_t{97},
            int64_t{2},
            int64_t{3},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{4},
          int64_t{105},
          int64_t{10},
          int64_t{5},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{4},
        int64_t{97},
        int64_t{4},
        int64_t{5},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{6},
      int64_t{105},
      int64_t{11},
      int64_t{7},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{6},
    int64_t{97},
    int64_t{6},
    int64_t{7},
    int64_t{-1}
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a1,
                  int64_t{1},
                  int64_t{0},
                  int64_t{0},
                  int64_t{0},
                  int64_t{98},
                  int64_t{1},
                  int64_t{2},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{106},
                int64_t{3},
                int64_t{2},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{0},
              int64_t{8},
              int64_t{98},
              int64_t{5},
              int64_t{9},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{8},
            int64_t{106},
            int64_t{7},
            int64_t{9},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{4},
          int64_t{98},
          int64_t{12},
          int64_t{6},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{4},
        int64_t{106},
        int64_t{13},
        int64_t{6},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{10},
      int64_t{98},
      int64_t{14},
      int64_t{11},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{10},
    int64_t{106},
    int64_t{15},
    int64_t{11},
    int64_t{-1}
  );
  return xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a2,
                  int64_t{1},
                  int64_t{0},
                  int64_t{0},
                  int64_t{1},
                  int64_t{108},
                  int64_t{0},
                  int64_t{12},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{0},
                int64_t{1},
                int64_t{109},
                int64_t{2},
                int64_t{12},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{0},
              int64_t{3},
              int64_t{108},
              int64_t{4},
              int64_t{13},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{3},
            int64_t{109},
            int64_t{6},
            int64_t{13},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{5},
          int64_t{108},
          int64_t{8},
          int64_t{14},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{5},
        int64_t{109},
        int64_t{9},
        int64_t{14},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{7},
      int64_t{108},
      int64_t{10},
      int64_t{15},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{7},
    int64_t{109},
    int64_t{11},
    int64_t{15},
    int64_t{-1}
  );
}

/// Pack 8x i32 in ymm `src` into 8x i16 in low 128b of ymm `dst` (`vpackssdw` + `vpermq 0xD8`, zero stack!).
// local
[[nodiscard]] AlVal xa_r5x_pack1_i16(auto acc, auto dst, auto src) {
  return xa_r5x_vex(
    xa_r5x_vex(
      acc,
      int64_t{1},
      int64_t{0},
      int64_t{1},
      src,
      int64_t{107},
      dst,
      src,
      int64_t{-1}
    ),
    int64_t{3},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    dst,
    dst,
    int64_t{216}
  );
}

/// Pack 8x i32 in ymm `src` -> i16 + 128 (in xmm `c128`) -> u8 in low 64b of xmm `dst`, and store `vmovq [base + disp], dst`.
// local
[[nodiscard]] AlVal xa_r5x_idct_store_row(auto acc, auto src, auto c128, auto base) {
  return xa_r5x_vmem(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_pack1_i16(acc, src, src),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        src,
        int64_t{253},
        src,
        c128,
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      src,
      int64_t{103},
      src,
      src,
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{214},
    src,
    base,
    int64_t{0}
  );
}

/// Pure-VEX 128-bit AVX2 8x8 i16 transpose [rsp + src-off] -> [rsp + dst-off] (zero legacy SSE2 transitions).
// local
[[nodiscard]] AlVal xa_r5x_tr8x8_i16_vex(auto acc, auto src_off, auto dst_off) {
  const auto a0 = xa_r5x_vmem(
    xa_r5x_vmem(
      xa_r5x_vmem(
        xa_r5x_vmem(
          xa_r5x_vmem(
            xa_r5x_vmem(
              xa_r5x_vmem(
                xa_r5x_vmem(
                  acc,
                  int64_t{1},
                  int64_t{0},
                  int64_t{2},
                  int64_t{111},
                  int64_t{0},
                  int64_t{4},
                  src_off
                ),
                int64_t{1},
                int64_t{0},
                int64_t{2},
                int64_t{111},
                int64_t{1},
                int64_t{4},
                (src_off + int64_t{16})
              ),
              int64_t{1},
              int64_t{0},
              int64_t{2},
              int64_t{111},
              int64_t{2},
              int64_t{4},
              (src_off + int64_t{32})
            ),
            int64_t{1},
            int64_t{0},
            int64_t{2},
            int64_t{111},
            int64_t{3},
            int64_t{4},
            (src_off + int64_t{48})
          ),
          int64_t{1},
          int64_t{0},
          int64_t{2},
          int64_t{111},
          int64_t{4},
          int64_t{4},
          (src_off + int64_t{64})
        ),
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{5},
        int64_t{4},
        (src_off + int64_t{80})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{111},
      int64_t{6},
      int64_t{4},
      (src_off + int64_t{96})
    ),
    int64_t{1},
    int64_t{0},
    int64_t{2},
    int64_t{111},
    int64_t{7},
    int64_t{4},
    (src_off + int64_t{112})
  );
  const auto a1 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a0,
                  int64_t{1},
                  int64_t{0},
                  int64_t{0},
                  int64_t{0},
                  int64_t{105},
                  int64_t{8},
                  int64_t{1},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{97},
                int64_t{0},
                int64_t{1},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{0},
              int64_t{2},
              int64_t{105},
              int64_t{9},
              int64_t{3},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{2},
            int64_t{97},
            int64_t{2},
            int64_t{3},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{4},
          int64_t{105},
          int64_t{10},
          int64_t{5},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{4},
        int64_t{97},
        int64_t{4},
        int64_t{5},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{6},
      int64_t{105},
      int64_t{11},
      int64_t{7},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{6},
    int64_t{97},
    int64_t{6},
    int64_t{7},
    int64_t{-1}
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a1,
                  int64_t{1},
                  int64_t{0},
                  int64_t{0},
                  int64_t{0},
                  int64_t{98},
                  int64_t{1},
                  int64_t{2},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{106},
                int64_t{3},
                int64_t{2},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{0},
              int64_t{8},
              int64_t{98},
              int64_t{5},
              int64_t{9},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{8},
            int64_t{106},
            int64_t{7},
            int64_t{9},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{4},
          int64_t{98},
          int64_t{12},
          int64_t{6},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{4},
        int64_t{106},
        int64_t{13},
        int64_t{6},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{10},
      int64_t{98},
      int64_t{14},
      int64_t{11},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{10},
    int64_t{106},
    int64_t{15},
    int64_t{11},
    int64_t{-1}
  );
  const auto a3 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a2,
                  int64_t{1},
                  int64_t{0},
                  int64_t{0},
                  int64_t{1},
                  int64_t{108},
                  int64_t{0},
                  int64_t{12},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{0},
                int64_t{1},
                int64_t{109},
                int64_t{2},
                int64_t{12},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{0},
              int64_t{3},
              int64_t{108},
              int64_t{4},
              int64_t{13},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{3},
            int64_t{109},
            int64_t{6},
            int64_t{13},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{5},
          int64_t{108},
          int64_t{8},
          int64_t{14},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{5},
        int64_t{109},
        int64_t{9},
        int64_t{14},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{7},
      int64_t{108},
      int64_t{10},
      int64_t{15},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{7},
    int64_t{109},
    int64_t{11},
    int64_t{15},
    int64_t{-1}
  );
  return xa_r5x_vmem(
    xa_r5x_vmem(
      xa_r5x_vmem(
        xa_r5x_vmem(
          xa_r5x_vmem(
            xa_r5x_vmem(
              xa_r5x_vmem(
                xa_r5x_vmem(
                  a3,
                  int64_t{1},
                  int64_t{0},
                  int64_t{2},
                  int64_t{127},
                  int64_t{0},
                  int64_t{4},
                  dst_off
                ),
                int64_t{1},
                int64_t{0},
                int64_t{2},
                int64_t{127},
                int64_t{2},
                int64_t{4},
                (dst_off + int64_t{16})
              ),
              int64_t{1},
              int64_t{0},
              int64_t{2},
              int64_t{127},
              int64_t{4},
              int64_t{4},
              (dst_off + int64_t{32})
            ),
            int64_t{1},
            int64_t{0},
            int64_t{2},
            int64_t{127},
            int64_t{6},
            int64_t{4},
            (dst_off + int64_t{48})
          ),
          int64_t{1},
          int64_t{0},
          int64_t{2},
          int64_t{127},
          int64_t{8},
          int64_t{4},
          (dst_off + int64_t{64})
        ),
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{127},
        int64_t{9},
        int64_t{4},
        (dst_off + int64_t{80})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{127},
      int64_t{10},
      int64_t{4},
      (dst_off + int64_t{96})
    ),
    int64_t{1},
    int64_t{0},
    int64_t{2},
    int64_t{127},
    int64_t{11},
    int64_t{4},
    (dst_off + int64_t{112})
  );
}

/// Pure-VEX 128-bit AVX2 pack of 8x8 i32 at [rsp + src-off] into 8x8 i16 at [rsp + dst-off] (zero legacy SSE2).
// local
[[nodiscard]] AlVal xa_r5x_pack_i32_i16_vex(auto acc, auto src_off, auto dst_off, auto r) {
  if (r >= int64_t{8}) {
    return acc;
  } else {
    const auto so = (src_off + (r * int64_t{32}));
    const auto do_ = (dst_off + (r * int64_t{16}));
    const auto a0 = xa_r5x_vmem(
      xa_r5x_vmem(
        acc,
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{0},
        int64_t{4},
        so
      ),
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{111},
      int64_t{1},
      int64_t{4},
      (so + int64_t{16})
    );
    const auto a1 = xa_r5x_vmem(
      xa_r5x_vex(
        a0,
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{107},
        int64_t{0},
        int64_t{1},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{127},
      int64_t{0},
      int64_t{4},
      do_
    );
    return xa_r5x_pack_i32_i16_vex(a1, src_off, dst_off, (r + int64_t{1}));
  }
}

/// Emit 8-column AVX2 FDCT 1D core (pure-VEX, NO vzeroupper; caller executes one vzeroupper at end of block/row).
// local
[[nodiscard]] AlVal xa_r5x_fdct_8col_avx_novzu(auto acc, auto in_off, auto out_off, auto p2) {
  const auto bias = (al_truthy(p2) ? int64_t{16384} : int64_t{1024});
  const auto sh = (al_truthy(p2) ? int64_t{15} : int64_t{11});
  const auto a0 = xa_r5x_vmem(
    xa_r5x_vmem(
      xa_r5x_vmem(
        xa_r5x_vmem(
          xa_r5x_vmem(
            xa_r5x_vmem(
              xa_r5x_vmem(
                xa_r5x_vmem(
                  acc,
                  int64_t{1},
                  int64_t{0},
                  int64_t{2},
                  int64_t{111},
                  int64_t{0},
                  int64_t{4},
                  in_off
                ),
                int64_t{1},
                int64_t{0},
                int64_t{2},
                int64_t{111},
                int64_t{1},
                int64_t{4},
                (in_off + int64_t{16})
              ),
              int64_t{1},
              int64_t{0},
              int64_t{2},
              int64_t{111},
              int64_t{2},
              int64_t{4},
              (in_off + int64_t{32})
            ),
            int64_t{1},
            int64_t{0},
            int64_t{2},
            int64_t{111},
            int64_t{3},
            int64_t{4},
            (in_off + int64_t{48})
          ),
          int64_t{1},
          int64_t{0},
          int64_t{2},
          int64_t{111},
          int64_t{4},
          int64_t{4},
          (in_off + int64_t{64})
        ),
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{5},
        int64_t{4},
        (in_off + int64_t{80})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{111},
      int64_t{6},
      int64_t{4},
      (in_off + int64_t{96})
    ),
    int64_t{1},
    int64_t{0},
    int64_t{2},
    int64_t{111},
    int64_t{7},
    int64_t{4},
    (in_off + int64_t{112})
  );
  const auto a1 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a0,
                  int64_t{1},
                  int64_t{0},
                  int64_t{0},
                  int64_t{0},
                  int64_t{253},
                  int64_t{8},
                  int64_t{7},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{0},
                int64_t{1},
                int64_t{253},
                int64_t{9},
                int64_t{6},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{0},
              int64_t{2},
              int64_t{253},
              int64_t{10},
              int64_t{5},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{3},
            int64_t{253},
            int64_t{11},
            int64_t{4},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{249},
          int64_t{0},
          int64_t{7},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{249},
        int64_t{1},
        int64_t{6},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{2},
      int64_t{249},
      int64_t{2},
      int64_t{5},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{249},
    int64_t{3},
    int64_t{4},
    int64_t{-1}
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a1,
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{8},
          int64_t{253},
          int64_t{4},
          int64_t{11},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{8},
        int64_t{249},
        int64_t{5},
        int64_t{11},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{9},
      int64_t{253},
      int64_t{6},
      int64_t{10},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{9},
    int64_t{249},
    int64_t{7},
    int64_t{10},
    int64_t{-1}
  );
  const auto a3 = xa_r5x_vpair8(
    xa_r5x_vpair8(
      xa_r5x_vpair8(
        xa_r5x_vpair8(a2, int64_t{8}, int64_t{4}, int64_t{6}, int64_t{15}),
        int64_t{9},
        int64_t{7},
        int64_t{5},
        int64_t{15}
      ),
      int64_t{10},
      int64_t{3},
      int64_t{2},
      int64_t{15}
    ),
    int64_t{11},
    int64_t{1},
    int64_t{0},
    int64_t{15}
  );
  const auto a4 = xa_r5x_vex(
    xa_r5x_vsplat32(a3, int64_t{0}, int64_t{0}, xa_r5x_p16(int64_t{1}, int64_t{1})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{8},
    int64_t{245},
    int64_t{0},
    int64_t{0},
    int64_t{-1}
  );
  const auto a5 = xa_r5x_vex(
    xa_r5x_vsplat32(a4, int64_t{1}, int64_t{0}, xa_r5x_p16(int64_t{1}, int64_t{-1})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{8},
    int64_t{245},
    int64_t{1},
    int64_t{1},
    int64_t{-1}
  );
  const auto a6 = [&]() -> AlVal {
    if (al_truthy(p2)) {
      const auto b0 = xa_r5x_vsplat32(a5, int64_t{12}, int64_t{0}, int64_t{2});
      return xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              b0,
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{0},
              int64_t{254},
              int64_t{0},
              int64_t{12},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{1},
            int64_t{254},
            int64_t{1},
            int64_t{12},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{114},
          int64_t{4},
          int64_t{0},
          int64_t{2}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{114},
        int64_t{4},
        int64_t{1},
        int64_t{2}
      );
    } else {
      return xa_r5x_vex(
        xa_r5x_vex(
          a5,
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{114},
          int64_t{6},
          int64_t{0},
          int64_t{2}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{114},
        int64_t{6},
        int64_t{1},
        int64_t{2}
      );
    }
  }();
  const auto a7 = xa_r5x_vsplat32(
    xa_asm(
      a6,
      vmovdqu_my(int64_t{4}, out_off, int64_t{0}),
      vmovdqu_my(int64_t{4}, (out_off + int64_t{128}), int64_t{1})
    ),
    int64_t{12},
    int64_t{0},
    bias
  );
  const auto a8 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vsplat32(a7, int64_t{2}, int64_t{0}, xa_r5x_p16(int64_t{4433}, int64_t{10703})),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{9},
        int64_t{245},
        int64_t{2},
        int64_t{2},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{254},
      int64_t{2},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{2},
    int64_t{114},
    int64_t{4},
    int64_t{2},
    sh
  );
  const auto a9 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vsplat32(a8, int64_t{3}, int64_t{0}, xa_r5x_p16(int64_t{-10704}, int64_t{4433})),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{9},
        int64_t{245},
        int64_t{3},
        int64_t{3},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{254},
      int64_t{3},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{114},
    int64_t{4},
    int64_t{3},
    sh
  );
  const auto a10 = xa_asm(
    a9,
    vmovdqu_my(int64_t{4}, (out_off + int64_t{64}), int64_t{2}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{192}), int64_t{3})
  );
  const auto a11 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vdot8(
        a10,
        int64_t{4},
        int64_t{10},
        xa_r5x_p16(int64_t{-11363}, int64_t{9633}),
        int64_t{11},
        xa_r5x_p16(int64_t{-6436}, int64_t{2260})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{4},
      int64_t{254},
      int64_t{4},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{114},
    int64_t{4},
    int64_t{4},
    sh
  );
  const auto a12 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vdot8(
        a11,
        int64_t{5},
        int64_t{10},
        xa_r5x_p16(int64_t{9633}, int64_t{2261}),
        int64_t{11},
        xa_r5x_p16(int64_t{-11362}, int64_t{6437})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{254},
      int64_t{5},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{114},
    int64_t{4},
    int64_t{5},
    sh
  );
  const auto a13 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vdot8(
        a12,
        int64_t{6},
        int64_t{10},
        xa_r5x_p16(int64_t{-6436}, int64_t{-11362}),
        int64_t{11},
        xa_r5x_p16(int64_t{-2259}, int64_t{9633})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{6},
      int64_t{254},
      int64_t{6},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{6},
    int64_t{114},
    int64_t{4},
    int64_t{6},
    sh
  );
  const auto a14 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vdot8(
        a13,
        int64_t{7},
        int64_t{10},
        xa_r5x_p16(int64_t{2260}, int64_t{6437}),
        int64_t{11},
        xa_r5x_p16(int64_t{9633}, int64_t{11363})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{7},
      int64_t{254},
      int64_t{7},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{7},
    int64_t{114},
    int64_t{4},
    int64_t{7},
    sh
  );
  return xa_asm(
    a14,
    vmovdqu_my(int64_t{4}, (out_off + int64_t{224}), int64_t{4}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{160}), int64_t{5}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{96}), int64_t{6}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{32}), int64_t{7})
  );
}

/// Emit 1-instruction `vpbroadcastd disp32(%rsp), %ymmN` (zero GPR clobber, zero GPR->XMM cross-domain stall).
// local
[[nodiscard]] AlVal xa_r5x_vbcast_rsp(auto acc, auto ymm, auto disp) {
  const auto b1 = (((ymm >= int64_t{8}) ? int64_t{0} : int64_t{128}) + int64_t{64} + int64_t{32} + int64_t{2});
  const auto mrm = (int64_t{128} + ((ymm & int64_t{7}) * int64_t{8}) + int64_t{4});
  const auto d0 = (disp & int64_t{255});
  const auto d1 = (al_shr(disp, int64_t{8}) & int64_t{255});
  const auto d2 = (al_shr(disp, int64_t{16}) & int64_t{255});
  const auto d3 = (al_shr(disp, int64_t{24}) & int64_t{255});
  return xa_r5x_raw(
    acc,
    al_list(int64_t{196}, b1, int64_t{125}, int64_t{88}, mrm, int64_t{36}, d0, d1, d2, d3)
  );
}

/// Emit `vpmaddwd` 2-pair dot using pre-stored 32-bit constants at [rsp+off1] and [rsp+off2] (zero cross-domain stalls!).
// local
[[nodiscard]] AlVal xa_r5x_vdot8_rsp(auto acc, auto dst, auto p1, auto off1, auto p2, auto off2) {
  return xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vbcast_rsp(
        xa_r5x_vex(
          xa_r5x_vbcast_rsp(acc, int64_t{14}, off1),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          p1,
          int64_t{245},
          int64_t{14},
          int64_t{14},
          int64_t{-1}
        ),
        int64_t{15},
        off2
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      p2,
      int64_t{245},
      int64_t{15},
      int64_t{15},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{14},
    int64_t{254},
    dst,
    int64_t{15},
    int64_t{-1}
  );
}

/// Emit pure-VEX 8-column AVX2 FDCT 1D core loading constants via 1-cycle vpbroadcastd [rsp+cbase] (zero cross-domain stalls).
/// cbase holds 14x u32 constants: +0:(1,1), +4:(1,-1), +8:(4433,10703), +12:(-10704,4433), +16..44: 8 odd pairs,
/// +48: bias_p1 (2048), +52: bias_p2 (16384), +56: 2.
// local
[[nodiscard]] AlVal xa_r5x_fdct_8col_avx_fast(auto acc, auto in_off, auto out_off, auto p2, auto cbase) {
  const auto sh = (al_truthy(p2) ? int64_t{15} : int64_t{11});
  const auto boff = (cbase + (al_truthy(p2) ? int64_t{52} : int64_t{48}));
  const auto a0 = xa_r5x_vmem(
    xa_r5x_vmem(
      xa_r5x_vmem(
        xa_r5x_vmem(
          xa_r5x_vmem(
            xa_r5x_vmem(
              xa_r5x_vmem(
                xa_r5x_vmem(
                  acc,
                  int64_t{1},
                  int64_t{0},
                  int64_t{2},
                  int64_t{111},
                  int64_t{0},
                  int64_t{4},
                  in_off
                ),
                int64_t{1},
                int64_t{0},
                int64_t{2},
                int64_t{111},
                int64_t{1},
                int64_t{4},
                (in_off + int64_t{16})
              ),
              int64_t{1},
              int64_t{0},
              int64_t{2},
              int64_t{111},
              int64_t{2},
              int64_t{4},
              (in_off + int64_t{32})
            ),
            int64_t{1},
            int64_t{0},
            int64_t{2},
            int64_t{111},
            int64_t{3},
            int64_t{4},
            (in_off + int64_t{48})
          ),
          int64_t{1},
          int64_t{0},
          int64_t{2},
          int64_t{111},
          int64_t{4},
          int64_t{4},
          (in_off + int64_t{64})
        ),
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{5},
        int64_t{4},
        (in_off + int64_t{80})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{111},
      int64_t{6},
      int64_t{4},
      (in_off + int64_t{96})
    ),
    int64_t{1},
    int64_t{0},
    int64_t{2},
    int64_t{111},
    int64_t{7},
    int64_t{4},
    (in_off + int64_t{112})
  );
  const auto a1 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a0,
                  int64_t{1},
                  int64_t{0},
                  int64_t{0},
                  int64_t{0},
                  int64_t{253},
                  int64_t{8},
                  int64_t{7},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{0},
                int64_t{1},
                int64_t{253},
                int64_t{9},
                int64_t{6},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{0},
              int64_t{2},
              int64_t{253},
              int64_t{10},
              int64_t{5},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{3},
            int64_t{253},
            int64_t{11},
            int64_t{4},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{249},
          int64_t{0},
          int64_t{7},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{249},
        int64_t{1},
        int64_t{6},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{2},
      int64_t{249},
      int64_t{2},
      int64_t{5},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{249},
    int64_t{3},
    int64_t{4},
    int64_t{-1}
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a1,
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{8},
          int64_t{253},
          int64_t{4},
          int64_t{11},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{8},
        int64_t{249},
        int64_t{5},
        int64_t{11},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{9},
      int64_t{253},
      int64_t{6},
      int64_t{10},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{9},
    int64_t{249},
    int64_t{7},
    int64_t{10},
    int64_t{-1}
  );
  const auto a3 = xa_r5x_vpair8(
    xa_r5x_vpair8(
      xa_r5x_vpair8(
        xa_r5x_vpair8(a2, int64_t{8}, int64_t{4}, int64_t{6}, int64_t{15}),
        int64_t{9},
        int64_t{7},
        int64_t{5},
        int64_t{15}
      ),
      int64_t{10},
      int64_t{3},
      int64_t{2},
      int64_t{15}
    ),
    int64_t{11},
    int64_t{1},
    int64_t{0},
    int64_t{15}
  );
  const auto a4 = xa_r5x_vex(
    xa_r5x_vbcast_rsp(a3, int64_t{0}, cbase),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{8},
    int64_t{245},
    int64_t{0},
    int64_t{0},
    int64_t{-1}
  );
  const auto a5 = xa_r5x_vex(
    xa_r5x_vbcast_rsp(a4, int64_t{1}, (cbase + int64_t{4})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{8},
    int64_t{245},
    int64_t{1},
    int64_t{1},
    int64_t{-1}
  );
  const auto a6 = [&]() -> AlVal {
    if (al_truthy(p2)) {
      const auto b0 = xa_r5x_vbcast_rsp(a5, int64_t{12}, (cbase + int64_t{56}));
      return xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              b0,
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{0},
              int64_t{254},
              int64_t{0},
              int64_t{12},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{1},
            int64_t{254},
            int64_t{1},
            int64_t{12},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{114},
          int64_t{4},
          int64_t{0},
          int64_t{2}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{114},
        int64_t{4},
        int64_t{1},
        int64_t{2}
      );
    } else {
      return xa_r5x_vex(
        xa_r5x_vex(
          a5,
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{114},
          int64_t{6},
          int64_t{0},
          int64_t{2}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{114},
        int64_t{6},
        int64_t{1},
        int64_t{2}
      );
    }
  }();
  const auto a7 = xa_r5x_vbcast_rsp(
    xa_asm(
      a6,
      vmovdqu_my(int64_t{4}, out_off, int64_t{0}),
      vmovdqu_my(int64_t{4}, (out_off + int64_t{128}), int64_t{1})
    ),
    int64_t{12},
    boff
  );
  const auto a8 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vbcast_rsp(a7, int64_t{2}, (cbase + int64_t{8})),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{9},
        int64_t{245},
        int64_t{2},
        int64_t{2},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{254},
      int64_t{2},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{2},
    int64_t{114},
    int64_t{4},
    int64_t{2},
    sh
  );
  const auto a9 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vbcast_rsp(a8, int64_t{3}, (cbase + int64_t{12})),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{9},
        int64_t{245},
        int64_t{3},
        int64_t{3},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{254},
      int64_t{3},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{114},
    int64_t{4},
    int64_t{3},
    sh
  );
  const auto a10 = xa_asm(
    a9,
    vmovdqu_my(int64_t{4}, (out_off + int64_t{64}), int64_t{2}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{192}), int64_t{3})
  );
  const auto a11 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vdot8_rsp(
        a10,
        int64_t{4},
        int64_t{10},
        (cbase + int64_t{16}),
        int64_t{11},
        (cbase + int64_t{20})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{4},
      int64_t{254},
      int64_t{4},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{114},
    int64_t{4},
    int64_t{4},
    sh
  );
  const auto a12 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vdot8_rsp(
        a11,
        int64_t{5},
        int64_t{10},
        (cbase + int64_t{24}),
        int64_t{11},
        (cbase + int64_t{28})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{254},
      int64_t{5},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{114},
    int64_t{4},
    int64_t{5},
    sh
  );
  const auto a13 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vdot8_rsp(
        a12,
        int64_t{6},
        int64_t{10},
        (cbase + int64_t{32}),
        int64_t{11},
        (cbase + int64_t{36})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{6},
      int64_t{254},
      int64_t{6},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{6},
    int64_t{114},
    int64_t{4},
    int64_t{6},
    sh
  );
  const auto a14 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vdot8_rsp(
        a13,
        int64_t{7},
        int64_t{10},
        (cbase + int64_t{40}),
        int64_t{11},
        (cbase + int64_t{44})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{7},
      int64_t{254},
      int64_t{7},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{7},
    int64_t{114},
    int64_t{4},
    int64_t{7},
    sh
  );
  return xa_asm(
    a14,
    vmovdqu_my(int64_t{4}, (out_off + int64_t{224}), int64_t{4}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{160}), int64_t{5}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{96}), int64_t{6}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{32}), int64_t{7})
  );
}

/// Emit IN-REGISTER 1D AVX2 FDCT core from transposed xmm0,2,4,6,8,9,10,11 (zero stack loads/stores!).
/// Outputs 8x i32 rows in ymm0(r0), ymm7(r1), ymm2(r2), ymm6(r3), ymm1(r4), ymm5(r5), ymm3(r6), ymm4(r7).
// local
[[nodiscard]] AlVal xa_r5x_fdct_1d_reg(auto acc, auto p2, auto cbase) {
  const auto sh = (al_truthy(p2) ? int64_t{15} : int64_t{11});
  const auto boff = (cbase + (al_truthy(p2) ? int64_t{52} : int64_t{48}));
  const auto a1 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  acc,
                  int64_t{1},
                  int64_t{0},
                  int64_t{0},
                  int64_t{0},
                  int64_t{253},
                  int64_t{12},
                  int64_t{11},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{0},
                int64_t{2},
                int64_t{253},
                int64_t{13},
                int64_t{10},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{0},
              int64_t{4},
              int64_t{253},
              int64_t{14},
              int64_t{9},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{6},
            int64_t{253},
            int64_t{15},
            int64_t{8},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{249},
          int64_t{0},
          int64_t{11},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{2},
        int64_t{249},
        int64_t{2},
        int64_t{10},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{4},
      int64_t{249},
      int64_t{4},
      int64_t{9},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{6},
    int64_t{249},
    int64_t{6},
    int64_t{8},
    int64_t{-1}
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a1,
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{12},
          int64_t{253},
          int64_t{8},
          int64_t{15},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{12},
        int64_t{249},
        int64_t{9},
        int64_t{15},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{13},
      int64_t{253},
      int64_t{10},
      int64_t{14},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{13},
    int64_t{249},
    int64_t{11},
    int64_t{14},
    int64_t{-1}
  );
  const auto a2b = xa_r5x_vpair8(
    xa_r5x_vpair8(a2, int64_t{9}, int64_t{11}, int64_t{9}, int64_t{15}),
    int64_t{11},
    int64_t{2},
    int64_t{0},
    int64_t{15}
  );
  const auto a5 = xa_r5x_vpair8(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            a2b,
            int64_t{2},
            int64_t{0},
            int64_t{1},
            int64_t{0},
            int64_t{35},
            int64_t{12},
            int64_t{8},
            int64_t{-1}
          ),
          int64_t{2},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{35},
          int64_t{13},
          int64_t{10},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{12},
        int64_t{254},
        int64_t{0},
        int64_t{13},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{12},
      int64_t{250},
      int64_t{1},
      int64_t{13},
      int64_t{-1}
    ),
    int64_t{10},
    int64_t{6},
    int64_t{4},
    int64_t{15}
  );
  const auto a6 = [&]() -> AlVal {
    if (al_truthy(p2)) {
      const auto b0 = xa_r5x_vbcast_rsp(a5, int64_t{12}, (cbase + int64_t{56}));
      return xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              b0,
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{0},
              int64_t{254},
              int64_t{0},
              int64_t{12},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{1},
            int64_t{254},
            int64_t{1},
            int64_t{12},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{114},
          int64_t{4},
          int64_t{0},
          int64_t{2}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{114},
        int64_t{4},
        int64_t{1},
        int64_t{2}
      );
    } else {
      return xa_r5x_vex(
        xa_r5x_vex(
          a5,
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{114},
          int64_t{6},
          int64_t{0},
          int64_t{2}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{114},
        int64_t{6},
        int64_t{1},
        int64_t{2}
      );
    }
  }();
  const auto a7 = xa_r5x_vbcast_rsp(a6, int64_t{12}, boff);
  const auto a8 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vbcast_rsp(a7, int64_t{2}, (cbase + int64_t{8})),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{9},
        int64_t{245},
        int64_t{2},
        int64_t{2},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{254},
      int64_t{2},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{2},
    int64_t{114},
    int64_t{4},
    int64_t{2},
    sh
  );
  const auto a9 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vbcast_rsp(a8, int64_t{3}, (cbase + int64_t{12})),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{9},
        int64_t{245},
        int64_t{3},
        int64_t{3},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{254},
      int64_t{3},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{114},
    int64_t{4},
    int64_t{3},
    sh
  );
  const auto a11 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vdot8_rsp(
        a9,
        int64_t{4},
        int64_t{10},
        (cbase + int64_t{16}),
        int64_t{11},
        (cbase + int64_t{20})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{4},
      int64_t{254},
      int64_t{4},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{114},
    int64_t{4},
    int64_t{4},
    sh
  );
  const auto a12 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vdot8_rsp(
        a11,
        int64_t{5},
        int64_t{10},
        (cbase + int64_t{24}),
        int64_t{11},
        (cbase + int64_t{28})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{254},
      int64_t{5},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{114},
    int64_t{4},
    int64_t{5},
    sh
  );
  const auto a13 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vdot8_rsp(
        a12,
        int64_t{6},
        int64_t{10},
        (cbase + int64_t{32}),
        int64_t{11},
        (cbase + int64_t{36})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{6},
      int64_t{254},
      int64_t{6},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{6},
    int64_t{114},
    int64_t{4},
    int64_t{6},
    sh
  );
  return xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vdot8_rsp(
        a13,
        int64_t{7},
        int64_t{10},
        (cbase + int64_t{40}),
        int64_t{11},
        (cbase + int64_t{44})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{7},
      int64_t{254},
      int64_t{7},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{7},
    int64_t{114},
    int64_t{4},
    int64_t{7},
    sh
  );
}

/// Quantize 2 i32 rows (ra, rb) directly in registers via 2-op vpmulhuw -> packed signed i16[16] in ymm `dreg` (ZERO stack!).
// local
[[nodiscard]] AlVal xa_r5x_q16_reg(auto acc, auto ra, auto rb, auto c, auto dreg) {
  const auto qo = (c * int64_t{32});
  const auto a0 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        acc,
        int64_t{1},
        int64_t{0},
        int64_t{1},
        ra,
        int64_t{107},
        int64_t{12},
        rb,
        int64_t{-1}
      ),
      int64_t{3},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{12},
      int64_t{12},
      int64_t{216}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{29},
    int64_t{13},
    int64_t{12},
    int64_t{-1}
  );
  const auto a1 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_asm(a0, vmovdqu_ym(int64_t{14}, int64_t{8}, qo)),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{13},
        int64_t{253},
        int64_t{13},
        int64_t{14},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{13},
      int64_t{113},
      int64_t{2},
      int64_t{13},
      int64_t{3}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{13},
    int64_t{113},
    int64_t{6},
    int64_t{13},
    int64_t{2}
  );
  const auto a2 = xa_r5x_vex(
    xa_asm(
      xa_r5x_vex(
        xa_asm(a1, vmovdqu_ym(int64_t{14}, int64_t{8}, (qo + int64_t{128}))),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{13},
        int64_t{228},
        int64_t{13},
        int64_t{14},
        int64_t{-1}
      ),
      vmovdqu_ym(int64_t{14}, int64_t{8}, (qo + int64_t{256}))
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{13},
    int64_t{228},
    int64_t{13},
    int64_t{14},
    int64_t{-1}
  );
  return xa_r5x_vex(
    a2,
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{13},
    int64_t{9},
    dreg,
    int64_t{12},
    int64_t{-1}
  );
}

/// Load 1 row of 8 u8 from [r2] -> i16 - 128 (in xmm14) into xmm `dst` via 1-op vpmovzxbw (`0F 38 30`), advance r2 += r1.
// local
[[nodiscard]] AlVal xa_r5x_ld_u8_row(auto acc, auto dst) {
  return xa_asm(
    xa_r5x_vex(
      xa_r5x_vmem(
        acc,
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{48},
        dst,
        int64_t{2},
        int64_t{0}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      dst,
      int64_t{249},
      dst,
      int64_t{14},
      int64_t{-1}
    ),
    add_rr(int64_t{2}, int64_t{1})
  );
}

/// Emit ZERO-LOOP IN-REGISTER 8x8 load + 2D FDCT + 4x16-wide vpmulhuw quantize + 15-diag AVX2 Zigzag + 64-bit rbp mask!
// local
[[nodiscard]] AlVal xa_r5x_jpeg_enc_fdct_q(auto acc) {
  const auto a0 = xa_r5x_vex(
    xa_r5x_vex(
      xa_asm(acc, mov_ri(int64_t{0}, int64_t{8388736})),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{110},
      int64_t{14},
      int64_t{0},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{112},
    int64_t{14},
    int64_t{14},
    int64_t{0}
  );
  const auto a1 = xa_r5x_ld_u8_row(
    xa_r5x_ld_u8_row(
      xa_r5x_ld_u8_row(
        xa_r5x_ld_u8_row(
          xa_r5x_ld_u8_row(
            xa_r5x_ld_u8_row(
              xa_r5x_ld_u8_row(xa_r5x_ld_u8_row(a0, int64_t{0}), int64_t{1}),
              int64_t{2}
            ),
            int64_t{3}
          ),
          int64_t{4}
        ),
        int64_t{5}
      ),
      int64_t{6}
    ),
    int64_t{7}
  );
  const auto a2 = xa_r5x_fdct_1d_reg(xa_r5x_tr8x8_reg(a1), nullptr, int64_t{512});
  const auto a2p = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a2,
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  int64_t{0},
                  int64_t{107},
                  int64_t{12},
                  int64_t{7},
                  int64_t{-1}
                ),
                int64_t{3},
                int64_t{1},
                int64_t{1},
                int64_t{0},
                int64_t{0},
                int64_t{12},
                int64_t{12},
                int64_t{216}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{2},
              int64_t{107},
              int64_t{13},
              int64_t{6},
              int64_t{-1}
            ),
            int64_t{3},
            int64_t{1},
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{13},
            int64_t{13},
            int64_t{216}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{1},
          int64_t{107},
          int64_t{14},
          int64_t{5},
          int64_t{-1}
        ),
        int64_t{3},
        int64_t{1},
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{14},
        int64_t{14},
        int64_t{216}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{107},
      int64_t{15},
      int64_t{4},
      int64_t{-1}
    ),
    int64_t{3},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{15},
    int64_t{15},
    int64_t{216}
  );
  const auto a2q = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a2p,
                  int64_t{1},
                  int64_t{0},
                  int64_t{0},
                  int64_t{0},
                  int64_t{111},
                  int64_t{0},
                  int64_t{12},
                  int64_t{-1}
                ),
                int64_t{3},
                int64_t{0},
                int64_t{1},
                int64_t{0},
                int64_t{57},
                int64_t{12},
                int64_t{1},
                int64_t{1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{111},
              int64_t{2},
              int64_t{13},
              int64_t{-1}
            ),
            int64_t{3},
            int64_t{0},
            int64_t{1},
            int64_t{0},
            int64_t{57},
            int64_t{13},
            int64_t{3},
            int64_t{1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{111},
          int64_t{4},
          int64_t{14},
          int64_t{-1}
        ),
        int64_t{3},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{57},
        int64_t{14},
        int64_t{5},
        int64_t{1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{111},
      int64_t{6},
      int64_t{15},
      int64_t{-1}
    ),
    int64_t{3},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{57},
    int64_t{15},
    int64_t{7},
    int64_t{1}
  );
  const auto a3 = xa_r5x_fdct_1d_reg(xa_r5x_tr8x8_reg(a2q), true, int64_t{512});
  const auto a3q = xa_r5x_q16_reg(
    xa_r5x_q16_reg(
      xa_r5x_q16_reg(
        xa_r5x_q16_reg(a3, int64_t{0}, int64_t{7}, int64_t{0}, int64_t{8}),
        int64_t{2},
        int64_t{6},
        int64_t{1},
        int64_t{9}
      ),
      int64_t{1},
      int64_t{5},
      int64_t{2},
      int64_t{10}
    ),
    int64_t{3},
    int64_t{4},
    int64_t{3},
    int64_t{11}
  );
  const auto a3d = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                a3q,
                int64_t{2},
                int64_t{0},
                int64_t{1},
                int64_t{0},
                int64_t{29},
                int64_t{0},
                int64_t{8},
                int64_t{-1}
              ),
              int64_t{2},
              int64_t{0},
              int64_t{1},
              int64_t{0},
              int64_t{29},
              int64_t{2},
              int64_t{9},
              int64_t{-1}
            ),
            int64_t{2},
            int64_t{0},
            int64_t{1},
            int64_t{0},
            int64_t{29},
            int64_t{1},
            int64_t{10},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{2},
          int64_t{238},
          int64_t{2},
          int64_t{1},
          int64_t{-1}
        ),
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{29},
        int64_t{1},
        int64_t{11},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{238},
      int64_t{2},
      int64_t{1},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{238},
    int64_t{3},
    int64_t{2},
    int64_t{-1}
  );
  const auto a4 = xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vbcast_rsp(a3d, int64_t{1}, int64_t{596}),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{3},
        int64_t{101},
        int64_t{4},
        int64_t{1},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{215},
      int64_t{0},
      int64_t{4},
      int64_t{-1}
    ),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5j_rng_ok")
  );
  const auto a4b = xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        a4,
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{101},
        int64_t{2},
        int64_t{1},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{215},
      int64_t{0},
      int64_t{2},
      int64_t{-1}
    ),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5j_enc_err")
  );
  const auto a4c = xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        a4b,
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{101},
        int64_t{0},
        int64_t{1},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{215},
      int64_t{0},
      int64_t{0},
      int64_t{-1}
    ),
    and_ri(int64_t{0}, int64_t{-4}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5j_enc_err")
  );
  const auto a4d = xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vbcast_rsp(a4c, int64_t{1}, int64_t{592}),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{3},
        int64_t{101},
        int64_t{3},
        int64_t{1},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{215},
      int64_t{0},
      int64_t{3},
      int64_t{-1}
    ),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5j_enc_err"),
    label("Lr5j_rng_ok")
  );
  const auto a5 = xa_asm(
    xa_r5x_zz16_store(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  xa_r5x_vex(
                    xa_r5x_vex(
                      a4d,
                      int64_t{1},
                      int64_t{0},
                      int64_t{0},
                      int64_t{0},
                      int64_t{111},
                      int64_t{0},
                      int64_t{8},
                      int64_t{-1}
                    ),
                    int64_t{3},
                    int64_t{0},
                    int64_t{1},
                    int64_t{0},
                    int64_t{57},
                    int64_t{8},
                    int64_t{1},
                    int64_t{1}
                  ),
                  int64_t{1},
                  int64_t{0},
                  int64_t{0},
                  int64_t{0},
                  int64_t{111},
                  int64_t{2},
                  int64_t{9},
                  int64_t{-1}
                ),
                int64_t{3},
                int64_t{0},
                int64_t{1},
                int64_t{0},
                int64_t{57},
                int64_t{9},
                int64_t{3},
                int64_t{1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{111},
              int64_t{4},
              int64_t{10},
              int64_t{-1}
            ),
            int64_t{3},
            int64_t{0},
            int64_t{1},
            int64_t{0},
            int64_t{57},
            int64_t{10},
            int64_t{5},
            int64_t{1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{111},
          int64_t{6},
          int64_t{11},
          int64_t{-1}
        ),
        int64_t{3},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{57},
        int64_t{11},
        int64_t{7},
        int64_t{1}
      ),
      int64_t{576}
    ),
    label("Lr5j_zz_dn")
  );
  return a5;
}

/// Emit Pass-1 Opt-Huffman u32 tokens + histogram increments (mode 4=Gray8, 5=Y420) with branchless sign-magnitude.
// local
[[nodiscard]] AlVal xa_r5x_jpeg_enc_tok_blk(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("Lr5j_tok_blk"),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_rr(int64_t{11}, int64_t{5}),
    and_ri(int64_t{11}, int64_t{1}),
    cmp_ri(int64_t{11}, int64_t{0}),
    jcc("e", "Lr5j_tdc_z"),
    mov_rr(int64_t{11}, int64_t{4})
  );
  const auto a0b = xa_asm(
    xa_r5x_raw(a0, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{3})),
    label("Lr5j_tdc_z"),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{448}),
    mov_rr(int64_t{11}, int64_t{7}),
    shl_ri(int64_t{11}, int64_t{3}),
    add_rr(int64_t{11}, int64_t{4}),
    mov_rm(int64_t{2}, int64_t{11}, int64_t{464}),
    mov_mr(int64_t{11}, int64_t{464}, int64_t{0}),
    sub_rr(int64_t{0}, int64_t{2}),
    mov_rr(int64_t{6}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{2047}),
    cmp_ri(int64_t{6}, int64_t{4094}),
    jcc("a", "Lr5j_enc_err"),
    xor_rr(int64_t{1}, int64_t{1}),
    xor_rr(int64_t{2}, int64_t{2}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5j_tdc_em"),
    mov_rr(int64_t{6}, int64_t{0}),
    sar_ri(int64_t{6}, int64_t{63}),
    mov_rr(int64_t{2}, int64_t{0}),
    xor_rr(int64_t{2}, int64_t{6}),
    sub_rr(int64_t{2}, int64_t{6}),
    bsr_rr(int64_t{1}, int64_t{2}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rr(int64_t{2}, int64_t{0}),
    add_rr(int64_t{2}, int64_t{6}),
    mov_ri(int64_t{11}, int64_t{1}),
    shl_rcl(int64_t{11}),
    sub_ri(int64_t{11}, int64_t{1}),
    and_rr(int64_t{2}, int64_t{11}),
    label("Lr5j_tdc_em"),
    xor_rr(int64_t{11}, int64_t{11}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", "Lr5j_tdc_b0"),
    mov_ri(int64_t{11}, int64_t{256}),
    label("Lr5j_tdc_b0"),
    add_rr(int64_t{11}, int64_t{1}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{384}),
    mov_rr(int64_t{0}, int64_t{11}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{6}, int64_t{0}),
    mov_rm32(int64_t{0}, int64_t{6}, int64_t{64}),
    add_ri(int64_t{0}, int64_t{1}),
    mov_mr32(int64_t{6}, int64_t{64}, int64_t{0}),
    shl_ri(int64_t{11}, int64_t{16}),
    shl_ri(int64_t{1}, int64_t{12}),
    or_rr(int64_t{11}, int64_t{1}),
    or_rr(int64_t{11}, int64_t{2}),
    mov_mr32(int64_t{14}, int64_t{0}, int64_t{11}),
    add_ri(int64_t{14}, int64_t{4}),
    mov_ri(int64_t{10}, int64_t{512}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", "Lr5j_tac_b0"),
    mov_ri(int64_t{10}, int64_t{768}),
    label("Lr5j_tac_b0"),
    shr_ri(int64_t{5}, int64_t{1}),
    mov_ri(int64_t{3}, int64_t{-1}),
    label("Lr5j_tac_lp"),
    cmp_ri(int64_t{5}, int64_t{0}),
    jcc("e", "Lr5j_tac_end")
  );
  const auto a1 = xa_asm(
    xa_r5x_raw(a0b, sexp(int64_t{76}, int64_t{15}, int64_t{188}, int64_t{197})),
    mov_rr(int64_t{11}, int64_t{5}),
    sub_ri(int64_t{11}, int64_t{1}),
    and_rr(int64_t{5}, int64_t{11}),
    mov_rr(int64_t{9}, int64_t{8}),
    sub_rr(int64_t{9}, int64_t{3}),
    sub_ri(int64_t{9}, int64_t{1}),
    mov_rr(int64_t{3}, int64_t{8}),
    mov_rr(int64_t{11}, int64_t{8}),
    shl_ri(int64_t{11}, int64_t{1}),
    add_ri(int64_t{11}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{4})
  );
  const auto a2 = xa_asm(
    xa_r5x_raw(a1, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{3})),
    mov_rr(int64_t{6}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{1023}),
    cmp_ri(int64_t{6}, int64_t{2046}),
    jcc("a", "Lr5j_enc_err"),
    label("Lr5j_tzrl_lp"),
    cmp_ri(int64_t{9}, int64_t{16}),
    jcc("b", "Lr5j_tac_sym"),
    sub_ri(int64_t{9}, int64_t{16}),
    mov_rr(int64_t{11}, int64_t{10}),
    add_ri(int64_t{11}, int64_t{240}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{384}),
    mov_rr(int64_t{2}, int64_t{11}),
    shl_ri(int64_t{2}, int64_t{2}),
    add_rr(int64_t{6}, int64_t{2}),
    mov_rm32(int64_t{2}, int64_t{6}, int64_t{64}),
    add_ri(int64_t{2}, int64_t{1}),
    mov_mr32(int64_t{6}, int64_t{64}, int64_t{2}),
    shl_ri(int64_t{11}, int64_t{16}),
    mov_mr32(int64_t{14}, int64_t{0}, int64_t{11}),
    add_ri(int64_t{14}, int64_t{4}),
    jmp("Lr5j_tzrl_lp"),
    label("Lr5j_tac_sym"),
    mov_rr(int64_t{6}, int64_t{0}),
    sar_ri(int64_t{6}, int64_t{63}),
    mov_rr(int64_t{2}, int64_t{0}),
    xor_rr(int64_t{2}, int64_t{6}),
    sub_rr(int64_t{2}, int64_t{6}),
    bsr_rr(int64_t{1}, int64_t{2}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_rr(int64_t{2}, int64_t{0}),
    add_rr(int64_t{2}, int64_t{6}),
    mov_ri(int64_t{11}, int64_t{1}),
    shl_rcl(int64_t{11}),
    sub_ri(int64_t{11}, int64_t{1}),
    and_rr(int64_t{2}, int64_t{11}),
    mov_rr(int64_t{11}, int64_t{9}),
    shl_ri(int64_t{11}, int64_t{4}),
    or_rr(int64_t{11}, int64_t{1}),
    add_rr(int64_t{11}, int64_t{10}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{384}),
    mov_rr(int64_t{0}, int64_t{11}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{6}, int64_t{0}),
    mov_rm32(int64_t{0}, int64_t{6}, int64_t{64}),
    add_ri(int64_t{0}, int64_t{1}),
    mov_mr32(int64_t{6}, int64_t{64}, int64_t{0}),
    shl_ri(int64_t{11}, int64_t{16}),
    shl_ri(int64_t{1}, int64_t{12}),
    or_rr(int64_t{11}, int64_t{1}),
    or_rr(int64_t{11}, int64_t{2}),
    mov_mr32(int64_t{14}, int64_t{0}, int64_t{11}),
    add_ri(int64_t{14}, int64_t{4}),
    jmp("Lr5j_tac_lp"),
    label("Lr5j_tac_end"),
    cmp_ri(int64_t{3}, int64_t{62}),
    jcc("ge", "Lr5j_blk_done"),
    mov_rr(int64_t{11}, int64_t{10}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{384}),
    mov_rr(int64_t{0}, int64_t{11}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{6}, int64_t{0}),
    mov_rm32(int64_t{0}, int64_t{6}, int64_t{64}),
    add_ri(int64_t{0}, int64_t{1}),
    mov_mr32(int64_t{6}, int64_t{64}, int64_t{0}),
    shl_ri(int64_t{11}, int64_t{16}),
    mov_mr32(int64_t{14}, int64_t{0}, int64_t{11}),
    add_ri(int64_t{14}, int64_t{4}),
    jmp("Lr5j_blk_done")
  );
  return a2;
}

/// Emit direct DC+AC Huffman encoding from zigzag i16[64] at [rsp+0..127] + 64-bit nz_mask in rbp(5) (zero-skip bsf!).
// local
[[nodiscard]] AlVal xa_r5x_jpeg_enc_huff_blk(auto acc) {
  const auto a0 = xa_asm(
    acc,
    xor_rr(int64_t{0}, int64_t{0}),
    mov_rr(int64_t{11}, int64_t{5}),
    and_ri(int64_t{11}, int64_t{1}),
    cmp_ri(int64_t{11}, int64_t{0}),
    jcc("e", "Lr5j_dc_z"),
    mov_rr(int64_t{11}, int64_t{4})
  );
  const auto a0b = xa_asm(
    xa_r5x_raw(a0, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{3})),
    label("Lr5j_dc_z"),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{448}),
    mov_rr(int64_t{11}, int64_t{7}),
    shl_ri(int64_t{11}, int64_t{3}),
    add_rr(int64_t{11}, int64_t{4}),
    mov_rm(int64_t{2}, int64_t{11}, int64_t{464}),
    mov_mr(int64_t{11}, int64_t{464}, int64_t{0}),
    sub_rr(int64_t{0}, int64_t{2}),
    mov_rr(int64_t{6}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{1023}),
    cmp_ri(int64_t{6}, int64_t{2046}),
    jcc("a", "Lr5j_dc_big"),
    shl_ri(int64_t{6}, int64_t{2}),
    add_rr(int64_t{6}, int64_t{15}),
    mov_rm32(int64_t{2}, int64_t{6}, int64_t{6148}),
    mov_rr(int64_t{1}, int64_t{2}),
    shr_ri(int64_t{1}, int64_t{16}),
    and_ri(int64_t{2}, int64_t{65535}),
    jmp("Lr5j_dc_emit"),
    label("Lr5j_dc_big"),
    cmp_ri(int64_t{0}, int64_t{-2047}),
    jcc("l", "Lr5j_enc_err"),
    cmp_ri(int64_t{0}, int64_t{2047}),
    jcc("g", "Lr5j_enc_err"),
    mov_ri(int64_t{1}, int64_t{11}),
    mov_rr(int64_t{6}, int64_t{0}),
    sar_ri(int64_t{6}, int64_t{63}),
    mov_rr(int64_t{2}, int64_t{0}),
    add_rr(int64_t{2}, int64_t{6}),
    and_ri(int64_t{2}, int64_t{2047}),
    label("Lr5j_dc_emit"),
    xor_rr(int64_t{11}, int64_t{11}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", "Lr5j_dc_b0"),
    mov_ri(int64_t{11}, int64_t{16}),
    label("Lr5j_dc_b0"),
    add_rr(int64_t{11}, int64_t{1}),
    shl_ri(int64_t{11}, int64_t{3}),
    add_rr(int64_t{11}, int64_t{15}),
    mov_rm32(int64_t{0}, int64_t{11}, int64_t{1792}),
    mov_rm32(int64_t{1}, int64_t{11}, int64_t{1796}),
    or_rr(int64_t{0}, int64_t{2})
  );
  const auto a1 = xa_r5x_jpeg_put64(a0b, "Lr5j_dc_nf", "Lr5j_dc_fl");
  const auto a2 = xa_asm(
    a1,
    mov_rr(int64_t{10}, int64_t{15}),
    add_ri(int64_t{10}, int64_t{14336}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", "Lr5j_ac_b0"),
    add_ri(int64_t{10}, int64_t{2048}),
    label("Lr5j_ac_b0"),
    mov_rr(int64_t{7}, int64_t{15}),
    add_ri(int64_t{7}, int64_t{10240}),
    shr_ri(int64_t{5}, int64_t{1}),
    xor_rr(int64_t{3}, int64_t{3}),
    cmp_ri(int64_t{5}, int64_t{0}),
    jcc("e", "Lr5j_ac_end"),
    label("Lr5j_ac_lp")
  );
  const auto a2b = xa_asm(
    xa_r5x_raw(a2, sexp(int64_t{76}, int64_t{15}, int64_t{188}, int64_t{197})),
    mov_rr(int64_t{11}, int64_t{5}),
    sub_ri(int64_t{11}, int64_t{1}),
    and_rr(int64_t{5}, int64_t{11}),
    mov_rr(int64_t{9}, int64_t{8}),
    sub_rr(int64_t{9}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{8}),
    add_ri(int64_t{3}, int64_t{1})
  );
  const auto a2c = xa_asm(
    xa_r5x_raw(
      a2b,
      sexp(int64_t{74}, int64_t{15}, int64_t{191}, int64_t{68}, int64_t{68}, int64_t{2})
    ),
    cmp_ri(int64_t{9}, int64_t{16}),
    jcc("ae", "Lr5j_zrl_lp"),
    label("Lr5j_ac_sym")
  );
  const auto a4b = xa_asm(
    xa_r5x_raw(
      a2c,
      sexp(
        int64_t{15},
        int64_t{183},
        int64_t{20},
        int64_t{135},
        int64_t{15},
        int64_t{183},
        int64_t{76},
        int64_t{135},
        int64_t{2}
      )
    ),
    shl_ri(int64_t{9}, int64_t{4}),
    or_rr(int64_t{9}, int64_t{1})
  );
  const auto a5 = xa_asm(
    xa_r5x_raw(
      a4b,
      sexp(
        int64_t{67},
        int64_t{139},
        int64_t{4},
        int64_t{202},
        int64_t{67},
        int64_t{139},
        int64_t{76},
        int64_t{202},
        int64_t{4}
      )
    ),
    or_rr(int64_t{0}, int64_t{2}),
    add_rr(int64_t{13}, int64_t{1}),
    jcc("ns", "Lr5j_ac_fl"),
    shl_rcl(int64_t{12}),
    or_rr(int64_t{12}, int64_t{0}),
    label("Lr5j_ac_nf"),
    cmp_ri(int64_t{5}, int64_t{0}),
    jcc("ne", "Lr5j_ac_lp"),
    label("Lr5j_ac_end"),
    cmp_ri(int64_t{3}, int64_t{63}),
    jcc("ge", "Lr5j_blk_done"),
    mov_rm32(int64_t{0}, int64_t{10}, int64_t{0}),
    mov_rm32(int64_t{1}, int64_t{10}, int64_t{4})
  );
  const auto a6 = xa_r5x_jpeg_put64(a5, "Lr5j_eb_nf", "Lr5j_eb_fl");
  const auto a7 = xa_asm(
    xa_r5x_jpeg_put64(
      xa_asm(
        a6,
        jmp("Lr5j_blk_done"),
        label("Lr5j_ac_fl"),
        call("Lr5j_fl64_sub"),
        jmp("Lr5j_ac_nf"),
        label("Lr5j_zrl_lp"),
        sub_ri(int64_t{9}, int64_t{16}),
        mov_mr(int64_t{4}, int64_t{504}, int64_t{0}),
        mov_rm32(int64_t{0}, int64_t{10}, int64_t{1920}),
        mov_rm32(int64_t{1}, int64_t{10}, int64_t{1924})
      ),
      "Lr5j_zr_nf",
      "Lr5j_zr_fl"
    ),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{504}),
    cmp_ri(int64_t{9}, int64_t{16}),
    jcc("ae", "Lr5j_zrl_lp"),
    jmp("Lr5j_ac_sym")
  );
  return a7;
}

/// Emit flt 15 (fused MCU-row pure-VEX AVX2 FDCT + 16-bit vpmulhuw quant + 64-bit Huffman/Token encoder).
/// Modes: 0=Gray8 fast, 1=Y420 fast, 4=Gray8 opt, 5=Y420 opt, 11=Fused RGB24->L1-Y420 fast, 15=Fused RGB24->L1-Y420 opt!
// local
[[nodiscard]] AlVal xa_r5x_jpeg_enc_row_onto(auto acc) {
  const auto a0 = xa_r5x_st32s(
    xa_asm(
      acc,
      label("Lr5j_enc_row"),
      push(int64_t{5}),
      push(int64_t{3}),
      push(int64_t{12}),
      push(int64_t{13}),
      push(int64_t{14}),
      push(int64_t{15}),
      sub_ri(int64_t{4}, int64_t{1216}),
      mov_mr(int64_t{4}, int64_t{384}, int64_t{6}),
      mov_mr(int64_t{4}, int64_t{392}, int64_t{2}),
      shr_ri(int64_t{11}, int64_t{8}),
      mov_mr(int64_t{4}, int64_t{400}, int64_t{11}),
      mov_mr(int64_t{4}, int64_t{408}, int64_t{8}),
      mov_mr(int64_t{4}, int64_t{416}, int64_t{9}),
      mov_rr(int64_t{15}, int64_t{1})
    ),
    int64_t{0},
    int64_t{512},
    al_list(
      xa_r5x_p16(int64_t{1}, int64_t{1}),
      xa_r5x_p16(int64_t{1}, int64_t{-1}),
      xa_r5x_p16(int64_t{4433}, int64_t{10703}),
      xa_r5x_p16(int64_t{-10704}, int64_t{4433}),
      xa_r5x_p16(int64_t{-11363}, int64_t{9633}),
      xa_r5x_p16(int64_t{-6436}, int64_t{2260}),
      xa_r5x_p16(int64_t{9633}, int64_t{2261}),
      xa_r5x_p16(int64_t{-11362}, int64_t{6437}),
      xa_r5x_p16(int64_t{-6436}, int64_t{-11362}),
      xa_r5x_p16(int64_t{-2259}, int64_t{9633}),
      xa_r5x_p16(int64_t{2260}, int64_t{6437}),
      xa_r5x_p16(int64_t{9633}, int64_t{11363}),
      int64_t{1024},
      int64_t{16384},
      int64_t{2},
      int64_t{0},
      int64_t{218894094},
      int64_t{151522058},
      int64_t{84150022},
      int64_t{16777986},
      int64_t{134154239},
      int64_t{67044351},
      int64_t{65536},
      int64_t{458755},
      int64_t{2031631},
      int64_t{8323135},
      int64_t{33489151},
      int64_t{134153215},
      int64_t{16843009},
      int64_t{16843009},
      int64_t{-2139062144},
      int64_t{-2139062144}
    )
  );
  const auto a0m = xa_asm(
    xa_r5x_st32s(
      xa_r5x_st32s(
        xa_r5x_st32s(
          xa_r5x_st32s(
            xa_r5x_st32s(
              xa_r5x_st32s(
                xa_r5x_st32s(
                  xa_asm(
                    a0,
                    mov_rr(int64_t{0}, int64_t{9}),
                    and_ri(int64_t{0}, int64_t{8}),
                    cmp_ri(int64_t{0}, int64_t{0}),
                    jcc("e", "Lr5j_nomsk")
                  ),
                  int64_t{0},
                  int64_t{1024},
                  sexp(
                    int64_t{151388928},
                    int64_t{2155876108LL},
                    int64_t{2155905152LL},
                    int64_t{2155905152LL}
                  )
                ),
                int64_t{0},
                int64_t{1040},
                sexp(
                  int64_t{2155905152LL},
                  int64_t{84050048},
                  int64_t{2155905152LL},
                  int64_t{2155905152LL}
                )
              ),
              int64_t{0},
              int64_t{1056},
              sexp(
                int64_t{168231937},
                int64_t{2155905037LL},
                int64_t{2155905152LL},
                int64_t{2155905152LL}
              )
            ),
            int64_t{0},
            int64_t{1072},
            sexp(
              int64_t{2155905152LL},
              int64_t{100860032},
              int64_t{2155905152LL},
              int64_t{2155905152LL}
            )
          ),
          int64_t{0},
          int64_t{1088},
          sexp(
            int64_t{185074946},
            int64_t{2155905038LL},
            int64_t{2155905152LL},
            int64_t{2155905152LL}
          )
        ),
        int64_t{0},
        int64_t{1104},
        sexp(
          int64_t{2155905152LL},
          int64_t{117703040},
          int64_t{2155905152LL},
          int64_t{2155905152LL}
        )
      ),
      int64_t{0},
      int64_t{1120},
      sexp(int64_t{1}, int64_t{2}, int64_t{1}, int64_t{2})
    ),
    label("Lr5j_nomsk")
  );
  const auto a0b = xa_asm(
    a0m,
    mov_rm32(int64_t{14}, int64_t{6}, int64_t{0}),
    add_rr(int64_t{14}, int64_t{6}),
    mov_rm32(int64_t{0}, int64_t{6}, int64_t{4}),
    sub_ri(int64_t{0}, int64_t{3072}),
    mov_rr(int64_t{1}, int64_t{9}),
    and_ri(int64_t{1}, int64_t{4}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", "Lr5j_rsv"),
    add_ri(int64_t{0}, int64_t{1472}),
    label("Lr5j_rsv"),
    add_rr(int64_t{0}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{424}, int64_t{0}),
    mov_rm(int64_t{12}, int64_t{6}, int64_t{12}),
    mov_rm32(int64_t{13}, int64_t{6}, int64_t{20}),
    sub_ri(int64_t{13}, int64_t{64}),
    mov_rm32(int64_t{0}, int64_t{6}, int64_t{28}),
    sub_ri(int64_t{0}, int64_t{2048}),
    mov_mr(int64_t{4}, int64_t{464}, int64_t{0}),
    mov_rm32(int64_t{0}, int64_t{6}, int64_t{32}),
    sub_ri(int64_t{0}, int64_t{2048}),
    mov_mr(int64_t{4}, int64_t{472}, int64_t{0}),
    mov_rm32(int64_t{0}, int64_t{6}, int64_t{36}),
    sub_ri(int64_t{0}, int64_t{2048}),
    mov_mr(int64_t{4}, int64_t{480}, int64_t{0}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{432}, int64_t{0}),
    label("Lr5j_mcu_lp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{432}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{408}),
    cmp_rr(int64_t{0}, int64_t{1}),
    jcc("ae", "Lr5j_enc_done"),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{424}),
    cmp_rr(int64_t{14}, int64_t{1}),
    jcc("a", "Lr5j_enc_done"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{416}),
    and_ri(int64_t{0}, int64_t{8}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5j_rgb16_l1"),
    label("Lr5j_r16_dn"),
    xor_rr(int64_t{1}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{440}, int64_t{1}),
    label("Lr5j_blk_lp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{432}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{400}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{392}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{416}),
    and_ri(int64_t{6}, int64_t{1}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("ne", "Lr5j_y420_blk"),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{2}, int64_t{0}),
    xor_rr(int64_t{6}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{448}, int64_t{6}),
    mov_rr(int64_t{8}, int64_t{15}),
    jmp("Lr5j_blk_go"),
    label("Lr5j_y420_blk"),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{416}),
    and_ri(int64_t{6}, int64_t{8}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", "Lr5j_y420_s"),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_ri(int64_t{1}, int64_t{16}),
    mov_rr(int64_t{2}, int64_t{4}),
    add_ri(int64_t{2}, int64_t{640}),
    label("Lr5j_y420_s"),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{440}),
    cmp_ri(int64_t{7}, int64_t{4}),
    jcc("ae", "Lr5j_y420_c"),
    shl_ri(int64_t{0}, int64_t{4}),
    add_rr(int64_t{2}, int64_t{0}),
    mov_rr(int64_t{6}, int64_t{7}),
    and_ri(int64_t{6}, int64_t{1}),
    shl_ri(int64_t{6}, int64_t{3}),
    add_rr(int64_t{2}, int64_t{6}),
    cmp_ri(int64_t{7}, int64_t{2}),
    jcc("b", "Lr5j_y420_y0"),
    mov_rr(int64_t{6}, int64_t{1}),
    shl_ri(int64_t{6}, int64_t{3}),
    add_rr(int64_t{2}, int64_t{6}),
    label("Lr5j_y420_y0"),
    xor_rr(int64_t{6}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{448}, int64_t{6}),
    mov_rr(int64_t{8}, int64_t{15}),
    jmp("Lr5j_blk_go"),
    label("Lr5j_y420_c"),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{2}, int64_t{0}),
    mov_rr(int64_t{6}, int64_t{1}),
    shl_ri(int64_t{6}, int64_t{4}),
    add_rr(int64_t{2}, int64_t{6}),
    cmp_ri(int64_t{7}, int64_t{4}),
    jcc("e", "Lr5j_y420_cb"),
    mov_rr(int64_t{6}, int64_t{1}),
    shl_ri(int64_t{6}, int64_t{2}),
    add_rr(int64_t{2}, int64_t{6}),
    label("Lr5j_y420_cb"),
    shr_ri(int64_t{1}, int64_t{1}),
    sub_ri(int64_t{7}, int64_t{3}),
    mov_mr(int64_t{4}, int64_t{448}, int64_t{7}),
    mov_rr(int64_t{8}, int64_t{15}),
    add_ri(int64_t{8}, int64_t{384}),
    label("Lr5j_blk_go")
  );
  const auto a0q = xa_asm(
    xa_r5x_jpeg_enc_fdct_q(a0b),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{416}),
    and_ri(int64_t{6}, int64_t{4}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("ne", "Lr5j_tok_blk")
  );
  const auto a1 = xa_r5x_jpeg_enc_tok_blk(xa_asm(xa_r5x_jpeg_enc_huff_blk(a0q), jmp("Lr5j_blk_done")));
  return xa_r5x_rgb16_l1_onto(
    xa_r5x_jpeg_fl64_sub_onto(
      xa_asm(
        a1,
        label("Lr5j_blk_done"),
        mov_rm(int64_t{6}, int64_t{4}, int64_t{416}),
        and_ri(int64_t{6}, int64_t{1}),
        cmp_ri(int64_t{6}, int64_t{0}),
        jcc("e", "Lr5j_mcu_next"),
        mov_rm(int64_t{7}, int64_t{4}, int64_t{440}),
        add_ri(int64_t{7}, int64_t{1}),
        mov_mr(int64_t{4}, int64_t{440}, int64_t{7}),
        cmp_ri(int64_t{7}, int64_t{6}),
        jcc("b", "Lr5j_blk_lp"),
        label("Lr5j_mcu_next"),
        mov_rm(int64_t{0}, int64_t{4}, int64_t{432}),
        add_ri(int64_t{0}, int64_t{1}),
        mov_mr(int64_t{4}, int64_t{432}, int64_t{0}),
        jmp("Lr5j_mcu_lp"),
        label("Lr5j_enc_err"),
        mov_rm(int64_t{6}, int64_t{4}, int64_t{384}),
        mov_ri(int64_t{0}, int64_t{2}),
        mov_mr32(int64_t{6}, int64_t{24}, int64_t{0}),
        label("Lr5j_enc_done"),
        add_ri(int64_t{13}, int64_t{64}),
        mov_rm(int64_t{6}, int64_t{4}, int64_t{416}),
        and_ri(int64_t{6}, int64_t{4}),
        cmp_ri(int64_t{6}, int64_t{0}),
        jcc("ne", "Lr5j_enc_st"),
        label("Lr5j_enc_dr"),
        cmp_ri(int64_t{13}, int64_t{8}),
        jcc("b", "Lr5j_enc_st"),
        sub_ri(int64_t{13}, int64_t{8}),
        mov_rr(int64_t{6}, int64_t{12}),
        mov_rr(int64_t{1}, int64_t{13}),
        shr_rcl(int64_t{6}),
        and_ri(int64_t{6}, int64_t{255}),
        mov_mr8(int64_t{14}, int64_t{0}, int64_t{6}),
        add_ri(int64_t{14}, int64_t{1}),
        cmp_ri(int64_t{6}, int64_t{255}),
        jcc("ne", "Lr5j_enc_dnz"),
        xor_rr(int64_t{6}, int64_t{6}),
        mov_mr8(int64_t{14}, int64_t{0}, int64_t{6}),
        add_ri(int64_t{14}, int64_t{1}),
        label("Lr5j_enc_dnz"),
        mov_ri(int64_t{11}, int64_t{1}),
        shl_rcl(int64_t{11}),
        sub_ri(int64_t{11}, int64_t{1}),
        and_rr(int64_t{12}, int64_t{11}),
        jmp("Lr5j_enc_dr"),
        label("Lr5j_enc_st"),
        mov_rm(int64_t{6}, int64_t{4}, int64_t{384}),
        sub_rr(int64_t{14}, int64_t{6}),
        mov_mr32(int64_t{6}, int64_t{0}, int64_t{14}),
        mov_mr(int64_t{6}, int64_t{12}, int64_t{12}),
        mov_mr32(int64_t{6}, int64_t{20}, int64_t{13}),
        mov_rm(int64_t{0}, int64_t{4}, int64_t{464}),
        add_ri(int64_t{0}, int64_t{2048}),
        mov_mr32(int64_t{6}, int64_t{28}, int64_t{0}),
        mov_rm(int64_t{0}, int64_t{4}, int64_t{472}),
        add_ri(int64_t{0}, int64_t{2048}),
        mov_mr32(int64_t{6}, int64_t{32}, int64_t{0}),
        mov_rm(int64_t{0}, int64_t{4}, int64_t{480}),
        add_ri(int64_t{0}, int64_t{2048}),
        mov_mr32(int64_t{6}, int64_t{36}, int64_t{0}),
        mov_rm(int64_t{0}, int64_t{4}, int64_t{432}),
        mov_mr32(int64_t{6}, int64_t{56}, int64_t{0}),
        vzeroupper(),
        add_ri(int64_t{4}, int64_t{1216}),
        pop(int64_t{15}),
        pop(int64_t{14}),
        pop(int64_t{13}),
        pop(int64_t{12}),
        pop(int64_t{3}),
        pop(int64_t{5}),
        mov_ri(int64_t{0}, int64_t{1}),
        jmp(int64_t{29})
      )
    )
  );
}

/// Emit pure-VEX 8-column AVX2 IDCT 1D core loading constants via 1-cycle vpbroadcastd [rsp+cbase] (zero cross-domain stalls).
/// cbase holds 14x u32 constants: +0..44: 12 IDCT pairs, +48: bias_p1 (1024), +52: bias_p2 (131072).
// local
[[nodiscard]] AlVal xa_r5x_idct_8col_avx_fast(auto acc, auto in_off, auto out_off, auto p2, auto cbase) {
  const auto shift = (al_truthy(p2) ? int64_t{18} : int64_t{11});
  const auto boff = (cbase + (al_truthy(p2) ? int64_t{52} : int64_t{48}));
  const auto a0 = xa_r5x_vmem(
    xa_r5x_vmem(
      xa_r5x_vmem(
        xa_r5x_vmem(
          xa_r5x_vmem(
            xa_r5x_vmem(
              xa_r5x_vmem(
                xa_r5x_vmem(
                  acc,
                  int64_t{1},
                  int64_t{0},
                  int64_t{2},
                  int64_t{111},
                  int64_t{0},
                  int64_t{4},
                  in_off
                ),
                int64_t{1},
                int64_t{0},
                int64_t{2},
                int64_t{111},
                int64_t{4},
                int64_t{4},
                (in_off + int64_t{64})
              ),
              int64_t{1},
              int64_t{0},
              int64_t{2},
              int64_t{111},
              int64_t{1},
              int64_t{4},
              (in_off + int64_t{32})
            ),
            int64_t{1},
            int64_t{0},
            int64_t{2},
            int64_t{111},
            int64_t{5},
            int64_t{4},
            (in_off + int64_t{96})
          ),
          int64_t{1},
          int64_t{0},
          int64_t{2},
          int64_t{111},
          int64_t{2},
          int64_t{4},
          (in_off + int64_t{112})
        ),
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{6},
        int64_t{4},
        (in_off + int64_t{80})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{111},
      int64_t{3},
      int64_t{4},
      (in_off + int64_t{48})
    ),
    int64_t{1},
    int64_t{0},
    int64_t{2},
    int64_t{111},
    int64_t{7},
    int64_t{4},
    (in_off + int64_t{16})
  );
  const auto a1 = xa_r5x_vpair8(
    xa_r5x_vpair8(
      xa_r5x_vpair8(
        xa_r5x_vpair8(a0, int64_t{0}, int64_t{0}, int64_t{4}, int64_t{15}),
        int64_t{1},
        int64_t{1},
        int64_t{5},
        int64_t{15}
      ),
      int64_t{2},
      int64_t{2},
      int64_t{6},
      int64_t{15}
    ),
    int64_t{3},
    int64_t{3},
    int64_t{7},
    int64_t{15}
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vbcast_rsp(a1, int64_t{4}, cbase),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{245},
    int64_t{4},
    int64_t{4},
    int64_t{-1}
  );
  const auto a3 = xa_r5x_vex(
    xa_r5x_vbcast_rsp(a2, int64_t{5}, (cbase + int64_t{4})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{245},
    int64_t{5},
    int64_t{5},
    int64_t{-1}
  );
  const auto a4 = xa_r5x_vex(
    xa_r5x_vbcast_rsp(a3, int64_t{6}, (cbase + int64_t{8})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{245},
    int64_t{6},
    int64_t{6},
    int64_t{-1}
  );
  const auto a5 = xa_r5x_vex(
    xa_r5x_vbcast_rsp(a4, int64_t{7}, (cbase + int64_t{12})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{245},
    int64_t{7},
    int64_t{7},
    int64_t{-1}
  );
  const auto a6 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a5,
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{4},
          int64_t{254},
          int64_t{8},
          int64_t{7},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{4},
        int64_t{250},
        int64_t{9},
        int64_t{7},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{254},
      int64_t{10},
      int64_t{6},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{250},
    int64_t{11},
    int64_t{6},
    int64_t{-1}
  );
  const auto a7 = xa_r5x_vdot8_rsp(
    a6,
    int64_t{4},
    int64_t{2},
    (cbase + int64_t{16}),
    int64_t{3},
    (cbase + int64_t{20})
  );
  const auto a8 = xa_r5x_vdot8_rsp(
    a7,
    int64_t{5},
    int64_t{2},
    (cbase + int64_t{24}),
    int64_t{3},
    (cbase + int64_t{28})
  );
  const auto a9 = xa_r5x_vdot8_rsp(
    a8,
    int64_t{6},
    int64_t{2},
    (cbase + int64_t{32}),
    int64_t{3},
    (cbase + int64_t{36})
  );
  const auto a10 = xa_r5x_vdot8_rsp(
    a9,
    int64_t{7},
    int64_t{2},
    (cbase + int64_t{40}),
    int64_t{3},
    (cbase + int64_t{44})
  );
  const auto a11 = xa_r5x_vbcast_rsp(a10, int64_t{12}, boff);
  const auto a12 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a11,
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{8},
          int64_t{254},
          int64_t{8},
          int64_t{12},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{9},
        int64_t{254},
        int64_t{9},
        int64_t{12},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{10},
      int64_t{254},
      int64_t{10},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{11},
    int64_t{254},
    int64_t{11},
    int64_t{12},
    int64_t{-1}
  );
  const auto a13 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a12,
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  int64_t{8},
                  int64_t{254},
                  int64_t{0},
                  int64_t{7},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{8},
                int64_t{250},
                int64_t{1},
                int64_t{7},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{10},
              int64_t{254},
              int64_t{2},
              int64_t{6},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{10},
            int64_t{250},
            int64_t{3},
            int64_t{6},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{114},
          int64_t{4},
          int64_t{0},
          shift
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{114},
        int64_t{4},
        int64_t{1},
        shift
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{114},
      int64_t{4},
      int64_t{2},
      shift
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{114},
    int64_t{4},
    int64_t{3},
    shift
  );
  const auto a14 = xa_asm(
    a13,
    vmovdqu_my(int64_t{4}, out_off, int64_t{0}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{224}), int64_t{1}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{32}), int64_t{2}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{192}), int64_t{3})
  );
  const auto a15 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a14,
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  int64_t{11},
                  int64_t{254},
                  int64_t{0},
                  int64_t{5},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{11},
                int64_t{250},
                int64_t{1},
                int64_t{5},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{9},
              int64_t{254},
              int64_t{2},
              int64_t{4},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{9},
            int64_t{250},
            int64_t{3},
            int64_t{4},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{114},
          int64_t{4},
          int64_t{0},
          shift
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{114},
        int64_t{4},
        int64_t{1},
        shift
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{114},
      int64_t{4},
      int64_t{2},
      shift
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{114},
    int64_t{4},
    int64_t{3},
    shift
  );
  return xa_asm(
    a15,
    vmovdqu_my(int64_t{4}, (out_off + int64_t{64}), int64_t{0}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{160}), int64_t{1}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{96}), int64_t{2}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{128}), int64_t{3})
  );
}

/// Emit IN-REGISTER 1D AVX2 IDCT core from 8 xmm inputs (i0..i7) -> packed i16 output rows in xmm0..xmm7 (zero stack!).
// local
[[nodiscard]] AlVal xa_r5x_idct_1d_i16(auto acc, auto p2, auto cbase, auto i0, auto i1, auto i2, auto i3, auto i4, auto i5, auto i6, auto i7) {
  const auto shift = (al_truthy(p2) ? int64_t{18} : int64_t{11});
  const auto boff = (cbase + (al_truthy(p2) ? int64_t{52} : int64_t{48}));
  const auto a1 = [&]() -> AlVal {
    if (i1 == int64_t{1}) {
      return xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vpair8(
              xa_r5x_vpair8(
                xa_r5x_vpair8(
                  xa_r5x_vpair8(acc, int64_t{12}, i3, i1, int64_t{15}),
                  int64_t{13},
                  i7,
                  i5,
                  int64_t{15}
                ),
                int64_t{14},
                i2,
                i6,
                int64_t{15}
              ),
              int64_t{0},
              i0,
              i4,
              int64_t{15}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{0},
            int64_t{111},
            int64_t{1},
            int64_t{14},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{111},
          int64_t{2},
          int64_t{13},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{111},
        int64_t{3},
        int64_t{12},
        int64_t{-1}
      );
    } else {
      return xa_r5x_vpair8(
        xa_r5x_vpair8(
          xa_r5x_vpair8(
            xa_r5x_vpair8(acc, int64_t{3}, i3, i1, int64_t{15}),
            int64_t{2},
            i7,
            i5,
            int64_t{15}
          ),
          int64_t{1},
          i2,
          i6,
          int64_t{15}
        ),
        int64_t{0},
        i0,
        i4,
        int64_t{15}
      );
    }
  }();
  const auto a2 = xa_r5x_vex(
    xa_r5x_vbcast_rsp(a1, int64_t{4}, cbase),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{245},
    int64_t{4},
    int64_t{4},
    int64_t{-1}
  );
  const auto a3 = xa_r5x_vex(
    xa_r5x_vbcast_rsp(a2, int64_t{5}, (cbase + int64_t{4})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{245},
    int64_t{5},
    int64_t{5},
    int64_t{-1}
  );
  const auto a4 = xa_r5x_vex(
    xa_r5x_vbcast_rsp(a3, int64_t{6}, (cbase + int64_t{8})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{245},
    int64_t{6},
    int64_t{6},
    int64_t{-1}
  );
  const auto a5 = xa_r5x_vex(
    xa_r5x_vbcast_rsp(a4, int64_t{7}, (cbase + int64_t{12})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{245},
    int64_t{7},
    int64_t{7},
    int64_t{-1}
  );
  const auto a6 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a5,
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{4},
          int64_t{254},
          int64_t{8},
          int64_t{7},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{4},
        int64_t{250},
        int64_t{9},
        int64_t{7},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{254},
      int64_t{10},
      int64_t{6},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{250},
    int64_t{11},
    int64_t{6},
    int64_t{-1}
  );
  const auto a7 = xa_r5x_vdot8_rsp(
    a6,
    int64_t{4},
    int64_t{2},
    (cbase + int64_t{16}),
    int64_t{3},
    (cbase + int64_t{20})
  );
  const auto a8 = xa_r5x_vdot8_rsp(
    a7,
    int64_t{5},
    int64_t{2},
    (cbase + int64_t{24}),
    int64_t{3},
    (cbase + int64_t{28})
  );
  const auto a9 = xa_r5x_vdot8_rsp(
    a8,
    int64_t{6},
    int64_t{2},
    (cbase + int64_t{32}),
    int64_t{3},
    (cbase + int64_t{36})
  );
  const auto a10 = xa_r5x_vdot8_rsp(
    a9,
    int64_t{7},
    int64_t{2},
    (cbase + int64_t{40}),
    int64_t{3},
    (cbase + int64_t{44})
  );
  const auto a11 = xa_r5x_vbcast_rsp(a10, int64_t{12}, boff);
  const auto a12 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a11,
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{8},
          int64_t{254},
          int64_t{8},
          int64_t{12},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{9},
        int64_t{254},
        int64_t{9},
        int64_t{12},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{10},
      int64_t{254},
      int64_t{10},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{11},
    int64_t{254},
    int64_t{11},
    int64_t{12},
    int64_t{-1}
  );
  const auto a13 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a12,
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  int64_t{8},
                  int64_t{254},
                  int64_t{0},
                  int64_t{7},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{8},
                int64_t{250},
                int64_t{1},
                int64_t{7},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{10},
              int64_t{254},
              int64_t{2},
              int64_t{6},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{10},
            int64_t{250},
            int64_t{3},
            int64_t{6},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{114},
          int64_t{4},
          int64_t{0},
          shift
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{114},
        int64_t{4},
        int64_t{1},
        shift
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{114},
      int64_t{4},
      int64_t{2},
      shift
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{114},
    int64_t{4},
    int64_t{3},
    shift
  );
  const auto c0 = xa_r5x_pack1_i16(
    xa_r5x_pack1_i16(
      xa_r5x_pack1_i16(
        xa_r5x_pack1_i16(a13, int64_t{12}, int64_t{0}),
        int64_t{13},
        int64_t{2}
      ),
      int64_t{14},
      int64_t{3}
    ),
    int64_t{15},
    int64_t{1}
  );
  const auto c1 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  c0,
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  int64_t{11},
                  int64_t{254},
                  int64_t{0},
                  int64_t{5},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{11},
                int64_t{250},
                int64_t{1},
                int64_t{5},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{9},
              int64_t{254},
              int64_t{2},
              int64_t{4},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{9},
            int64_t{250},
            int64_t{3},
            int64_t{4},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{114},
          int64_t{4},
          int64_t{0},
          shift
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{114},
        int64_t{4},
        int64_t{1},
        shift
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{114},
      int64_t{4},
      int64_t{2},
      shift
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{114},
    int64_t{4},
    int64_t{3},
    shift
  );
  const auto c2 = xa_r5x_pack1_i16(
    xa_r5x_pack1_i16(
      xa_r5x_pack1_i16(xa_r5x_pack1_i16(c1, int64_t{5}, int64_t{1}), int64_t{4}, int64_t{3}),
      int64_t{3},
      int64_t{2}
    ),
    int64_t{2},
    int64_t{0}
  );
  return xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          c2,
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{111},
          int64_t{0},
          int64_t{12},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{111},
        int64_t{1},
        int64_t{13},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{111},
      int64_t{6},
      int64_t{14},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{111},
    int64_t{7},
    int64_t{15},
    int64_t{-1}
  );
}

/// Emit +128, vpackuswb, vmovq [base], xmm_src and advance base += st_reg.
// local
[[nodiscard]] AlVal xa_r5x_idct_st_u8(auto acc, auto src, auto c128, auto base, auto st_reg, auto advance) {
  const auto a0 = xa_r5x_vmem(
    xa_r5x_vex(
      xa_r5x_vex(
        acc,
        int64_t{1},
        int64_t{0},
        int64_t{0},
        src,
        int64_t{253},
        src,
        c128,
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      src,
      int64_t{103},
      src,
      src,
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{214},
    src,
    base,
    int64_t{0}
  );
  if (al_truthy(advance)) {
    return xa_asm(a0, add_rr(base, st_reg));
  } else {
    return a0;
  }
}

/// Emit complete ZERO-INTERMEDIATE-STACK BIT-EXACT IJG 2D AVX2 IDCT directly from xmm0..xmm7!
// local
[[nodiscard]] AlVal xa_r5x_idct_2d_inreg_regs(auto acc, auto cbase, auto dst_reg, auto st_reg) {
  const auto a1 = xa_r5x_tr8x8_reg(
    xa_r5x_idct_1d_i16(
      xa_r5x_tr8x8_reg(
        xa_r5x_idct_1d_i16(
          acc,
          nullptr,
          cbase,
          int64_t{0},
          int64_t{1},
          int64_t{2},
          int64_t{3},
          int64_t{4},
          int64_t{5},
          int64_t{6},
          int64_t{7}
        )
      ),
      true,
      cbase,
      int64_t{0},
      int64_t{2},
      int64_t{4},
      int64_t{6},
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{11}
    )
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vex(
      xa_asm(a1, mov_ri(int64_t{0}, int64_t{8388736})),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{110},
      int64_t{12},
      int64_t{0},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{112},
    int64_t{12},
    int64_t{12},
    int64_t{0}
  );
  return xa_r5x_idct_st_u8(
    xa_r5x_idct_st_u8(
      xa_r5x_idct_st_u8(
        xa_r5x_idct_st_u8(
          xa_r5x_idct_st_u8(
            xa_r5x_idct_st_u8(
              xa_r5x_idct_st_u8(
                xa_r5x_idct_st_u8(a2, int64_t{0}, int64_t{12}, dst_reg, st_reg, true),
                int64_t{2},
                int64_t{12},
                dst_reg,
                st_reg,
                true
              ),
              int64_t{4},
              int64_t{12},
              dst_reg,
              st_reg,
              true
            ),
            int64_t{6},
            int64_t{12},
            dst_reg,
            st_reg,
            true
          ),
          int64_t{8},
          int64_t{12},
          dst_reg,
          st_reg,
          true
        ),
        int64_t{9},
        int64_t{12},
        dst_reg,
        st_reg,
        true
      ),
      int64_t{10},
      int64_t{12},
      dst_reg,
      st_reg,
      true
    ),
    int64_t{11},
    int64_t{12},
    dst_reg,
    st_reg,
    nullptr
  );
}

/// Emit complete ZERO-INTERMEDIATE-STACK BIT-EXACT IJG 2D AVX2 IDCT loading [rsp+0..127] -> xmm0..xmm7!
// local
[[nodiscard]] AlVal xa_r5x_idct_2d_inreg(auto acc, auto cbase, auto dst_reg, auto st_reg) {
  const auto a0 = xa_r5x_vmem(
    xa_r5x_vmem(
      xa_r5x_vmem(
        xa_r5x_vmem(
          xa_r5x_vmem(
            xa_r5x_vmem(
              xa_r5x_vmem(
                xa_r5x_vmem(
                  acc,
                  int64_t{1},
                  int64_t{0},
                  int64_t{2},
                  int64_t{111},
                  int64_t{0},
                  int64_t{4},
                  int64_t{0}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{2},
                int64_t{111},
                int64_t{1},
                int64_t{4},
                int64_t{16}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{2},
              int64_t{111},
              int64_t{2},
              int64_t{4},
              int64_t{32}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{2},
            int64_t{111},
            int64_t{3},
            int64_t{4},
            int64_t{48}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{2},
          int64_t{111},
          int64_t{4},
          int64_t{4},
          int64_t{64}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{5},
        int64_t{4},
        int64_t{80}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{111},
      int64_t{6},
      int64_t{4},
      int64_t{96}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{2},
    int64_t{111},
    int64_t{7},
    int64_t{4},
    int64_t{112}
  );
  return xa_r5x_idct_2d_inreg_regs(a0, cbase, dst_reg, st_reg);
}

/// Emit pure-VEX 8-column AVX2 IDCT 1D core (NO vzeroupper; caller executes vzeroupper once at end of block/row).
// local
[[nodiscard]] AlVal xa_r5x_idct_8col_avx_novzu(auto acc, auto in_off, auto out_off, auto bias, auto shift) {
  const auto a0 = xa_r5x_vmem(
    xa_r5x_vmem(
      xa_r5x_vmem(
        xa_r5x_vmem(
          xa_r5x_vmem(
            xa_r5x_vmem(
              xa_r5x_vmem(
                xa_r5x_vmem(
                  acc,
                  int64_t{1},
                  int64_t{0},
                  int64_t{2},
                  int64_t{111},
                  int64_t{0},
                  int64_t{4},
                  in_off
                ),
                int64_t{1},
                int64_t{0},
                int64_t{2},
                int64_t{111},
                int64_t{4},
                int64_t{4},
                (in_off + int64_t{64})
              ),
              int64_t{1},
              int64_t{0},
              int64_t{2},
              int64_t{111},
              int64_t{1},
              int64_t{4},
              (in_off + int64_t{32})
            ),
            int64_t{1},
            int64_t{0},
            int64_t{2},
            int64_t{111},
            int64_t{5},
            int64_t{4},
            (in_off + int64_t{96})
          ),
          int64_t{1},
          int64_t{0},
          int64_t{2},
          int64_t{111},
          int64_t{2},
          int64_t{4},
          (in_off + int64_t{112})
        ),
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{6},
        int64_t{4},
        (in_off + int64_t{80})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{111},
      int64_t{3},
      int64_t{4},
      (in_off + int64_t{48})
    ),
    int64_t{1},
    int64_t{0},
    int64_t{2},
    int64_t{111},
    int64_t{7},
    int64_t{4},
    (in_off + int64_t{16})
  );
  const auto a1 = xa_r5x_vpair8(
    xa_r5x_vpair8(
      xa_r5x_vpair8(
        xa_r5x_vpair8(a0, int64_t{0}, int64_t{0}, int64_t{4}, int64_t{15}),
        int64_t{1},
        int64_t{1},
        int64_t{5},
        int64_t{15}
      ),
      int64_t{2},
      int64_t{2},
      int64_t{6},
      int64_t{15}
    ),
    int64_t{3},
    int64_t{3},
    int64_t{7},
    int64_t{15}
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vsplat32(a1, int64_t{4}, int64_t{0}, xa_r5x_p16(int64_t{8192}, int64_t{8192})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{245},
    int64_t{4},
    int64_t{4},
    int64_t{-1}
  );
  const auto a3 = xa_r5x_vex(
    xa_r5x_vsplat32(a2, int64_t{5}, int64_t{0}, xa_r5x_p16(int64_t{8192}, int64_t{-8192})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{245},
    int64_t{5},
    int64_t{5},
    int64_t{-1}
  );
  const auto a4 = xa_r5x_vex(
    xa_r5x_vsplat32(a3, int64_t{6}, int64_t{0}, xa_r5x_p16(int64_t{4433}, int64_t{-10704})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{245},
    int64_t{6},
    int64_t{6},
    int64_t{-1}
  );
  const auto a5 = xa_r5x_vex(
    xa_r5x_vsplat32(a4, int64_t{7}, int64_t{0}, xa_r5x_p16(int64_t{10703}, int64_t{4433})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{245},
    int64_t{7},
    int64_t{7},
    int64_t{-1}
  );
  const auto a6 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a5,
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{4},
          int64_t{254},
          int64_t{8},
          int64_t{7},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{4},
        int64_t{250},
        int64_t{9},
        int64_t{7},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{254},
      int64_t{10},
      int64_t{6},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{250},
    int64_t{11},
    int64_t{6},
    int64_t{-1}
  );
  const auto a7 = xa_r5x_vdot8(
    a6,
    int64_t{4},
    int64_t{2},
    xa_r5x_p16(int64_t{-11363}, int64_t{9633}),
    int64_t{3},
    xa_r5x_p16(int64_t{-6436}, int64_t{2260})
  );
  const auto a8 = xa_r5x_vdot8(
    a7,
    int64_t{5},
    int64_t{2},
    xa_r5x_p16(int64_t{9633}, int64_t{2261}),
    int64_t{3},
    xa_r5x_p16(int64_t{-11362}, int64_t{6437})
  );
  const auto a9 = xa_r5x_vdot8(
    a8,
    int64_t{6},
    int64_t{2},
    xa_r5x_p16(int64_t{-6436}, int64_t{-11362}),
    int64_t{3},
    xa_r5x_p16(int64_t{-2259}, int64_t{9633})
  );
  const auto a10 = xa_r5x_vdot8(
    a9,
    int64_t{7},
    int64_t{2},
    xa_r5x_p16(int64_t{2260}, int64_t{6437}),
    int64_t{3},
    xa_r5x_p16(int64_t{9633}, int64_t{11363})
  );
  const auto a11 = xa_r5x_vsplat32(a10, int64_t{12}, int64_t{0}, bias);
  const auto a12 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a11,
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{8},
          int64_t{254},
          int64_t{8},
          int64_t{12},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{9},
        int64_t{254},
        int64_t{9},
        int64_t{12},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{10},
      int64_t{254},
      int64_t{10},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{11},
    int64_t{254},
    int64_t{11},
    int64_t{12},
    int64_t{-1}
  );
  const auto a13 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a12,
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  int64_t{8},
                  int64_t{254},
                  int64_t{0},
                  int64_t{7},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{8},
                int64_t{250},
                int64_t{1},
                int64_t{7},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{10},
              int64_t{254},
              int64_t{2},
              int64_t{6},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{10},
            int64_t{250},
            int64_t{3},
            int64_t{6},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{114},
          int64_t{4},
          int64_t{0},
          shift
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{114},
        int64_t{4},
        int64_t{1},
        shift
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{114},
      int64_t{4},
      int64_t{2},
      shift
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{114},
    int64_t{4},
    int64_t{3},
    shift
  );
  const auto a14 = xa_asm(
    a13,
    vmovdqu_my(int64_t{4}, out_off, int64_t{0}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{224}), int64_t{1}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{32}), int64_t{2}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{192}), int64_t{3})
  );
  const auto a15 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a14,
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  int64_t{11},
                  int64_t{254},
                  int64_t{0},
                  int64_t{5},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{11},
                int64_t{250},
                int64_t{1},
                int64_t{5},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{9},
              int64_t{254},
              int64_t{2},
              int64_t{4},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{9},
            int64_t{250},
            int64_t{3},
            int64_t{4},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{114},
          int64_t{4},
          int64_t{0},
          shift
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{114},
        int64_t{4},
        int64_t{1},
        shift
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{114},
      int64_t{4},
      int64_t{2},
      shift
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{114},
    int64_t{4},
    int64_t{3},
    shift
  );
  return xa_asm(
    a15,
    vmovdqu_my(int64_t{4}, (out_off + int64_t{64}), int64_t{0}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{160}), int64_t{1}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{96}), int64_t{2}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{128}), int64_t{3})
  );
}

/// Emit inline MSB-aligned SWAR big-endian 32-bit JPEG refill into (r12=bb_msb, r13=bc) from rbx=src_ptr (rbp=src_safe_end).
/// Invariant: valid r13 bits occupy bits [64-r13 .. 63] of r12; bits [0 .. 63-r13] are ALWAYS 0!
// local
[[nodiscard]] AlVal xa_r5x_jdec_refill(auto acc, auto lbl_ok, auto lbl_slow, auto lbl_slp, auto lbl_sff, auto lbl_sdone) {
  return xa_asm(
    acc,
    cmp_ri(int64_t{13}, int64_t{29}),
    jcc("ae", lbl_ok),
    cmp_rr(int64_t{3}, int64_t{5}),
    jcc("a", lbl_slow),
    mov_rm32(int64_t{0}, int64_t{3}, int64_t{0}),
    bswap32(int64_t{0}),
    mov_rr(int64_t{6}, int64_t{0}),
    mov_ri(int64_t{11}, int64_t{-1}),
    shl_ri(int64_t{11}, int64_t{32}),
    shr_ri(int64_t{11}, int64_t{32}),
    xor_rr(int64_t{6}, int64_t{11}),
    sub_ri(int64_t{6}, int64_t{16843009}),
    and_rr(int64_t{6}, int64_t{0}),
    and_ri(int64_t{6}, int64_t{-2139062144}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("ne", lbl_slow),
    mov_ri(int64_t{1}, int64_t{32}),
    sub_rr(int64_t{1}, int64_t{13}),
    shl_rcl(int64_t{0}),
    or_rr(int64_t{12}, int64_t{0}),
    add_ri(int64_t{13}, int64_t{32}),
    add_ri(int64_t{3}, int64_t{4}),
    jmp(lbl_ok),
    label(lbl_slow),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{424}),
    label(lbl_slp),
    cmp_ri(int64_t{13}, int64_t{52}),
    jcc("a", lbl_sdone),
    cmp_rr(int64_t{3}, int64_t{2}),
    jcc("ae", lbl_sdone),
    movzx_rm8(int64_t{0}, int64_t{3}, int64_t{0}),
    add_ri(int64_t{3}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{255}),
    jcc("ne", lbl_sff),
    cmp_rr(int64_t{3}, int64_t{2}),
    jcc("ae", al_cat(lbl_sdone, "_b")),
    movzx_rm8(int64_t{6}, int64_t{3}, int64_t{0}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("ne", al_cat(lbl_sdone, "_b")),
    add_ri(int64_t{3}, int64_t{1}),
    label(lbl_sff),
    mov_ri(int64_t{1}, int64_t{56}),
    sub_rr(int64_t{1}, int64_t{13}),
    shl_rcl(int64_t{0}),
    or_rr(int64_t{12}, int64_t{0}),
    add_ri(int64_t{13}, int64_t{8}),
    jmp(lbl_slp),
    label(al_cat(lbl_sdone, "_b")),
    sub_ri(int64_t{3}, int64_t{1}),
    label(lbl_sdone),
    label(lbl_ok)
  );
}

/// Emit inline 1..16-bit canonical JPEG Huffman slow decode from MSB-aligned r12 (zero mask shift!).
// local
[[nodiscard]] AlVal xa_r5x_jdec_slow(auto acc, auto tbl_off, auto lbl_lp, auto lbl_nxt, auto lbl_got) {
  const auto a0 = xa_r5x_jdec_refill(
    acc,
    al_cat(lbl_lp, "_rok"),
    al_cat(lbl_lp, "_rsl"),
    al_cat(lbl_lp, "_rlp"),
    al_cat(lbl_lp, "_rff"),
    al_cat(lbl_lp, "_rdn")
  );
  return xa_asm(
    a0,
    mov_rm(int64_t{11}, int64_t{4}, int64_t{560}),
    add_ri(int64_t{11}, tbl_off),
    mov_ri(int64_t{6}, int64_t{1}),
    label(lbl_lp),
    cmp_ri(int64_t{6}, int64_t{16}),
    jcc("a", "Lr5j_dec_rb"),
    cmp_rr(int64_t{6}, int64_t{13}),
    jcc("a", "Lr5j_dec_rb"),
    mov_rr(int64_t{2}, int64_t{6}),
    sub_ri(int64_t{2}, int64_t{1}),
    shl_ri(int64_t{2}, int64_t{2}),
    add_rr(int64_t{2}, int64_t{11}),
    mov_rm32(int64_t{9}, int64_t{2}, int64_t{0}),
    movsx_rr(int64_t{32}, int64_t{9}, int64_t{9}),
    mov_ri(int64_t{1}, int64_t{64}),
    sub_rr(int64_t{1}, int64_t{6}),
    mov_rr(int64_t{0}, int64_t{12}),
    shr_rcl(int64_t{0}),
    cmp_rr(int64_t{0}, int64_t{9}),
    jcc("ge", lbl_nxt),
    mov_rr(int64_t{1}, int64_t{6}),
    shl_rcl(int64_t{12}),
    sub_rr(int64_t{13}, int64_t{6}),
    mov_rm32(int64_t{9}, int64_t{2}, int64_t{64}),
    movsx_rr(int64_t{32}, int64_t{9}, int64_t{9}),
    add_rr(int64_t{0}, int64_t{9}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("l", "Lr5j_dec_rb"),
    cmp_ri(int64_t{0}, int64_t{255}),
    jcc("a", "Lr5j_dec_rb"),
    add_rr(int64_t{0}, int64_t{11}),
    movzx_rm8(int64_t{0}, int64_t{0}, int64_t{128}),
    jmp(lbl_got),
    label(lbl_nxt),
    add_ri(int64_t{6}, int64_t{1}),
    jmp(lbl_lp)
  );
}

/// Emit Baseline JPEG DC + AC Huffman decode from MSB-aligned r12 (2-instr shr-54 peek, ~r12 sign-extend, 1-load qzz!).
// local
[[nodiscard]] AlVal xa_r5x_jdec_blk_huff(auto acc) {
  const auto a0 = xa_asm(
    xa_r5x_vex(
      acc,
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{239},
      int64_t{0},
      int64_t{0},
      int64_t{-1}
    ),
    vmovdqu_my(int64_t{4}, int64_t{0}, int64_t{0}),
    vmovdqu_my(int64_t{4}, int64_t{32}, int64_t{0}),
    vmovdqu_my(int64_t{4}, int64_t{64}, int64_t{0}),
    vmovdqu_my(int64_t{4}, int64_t{96}, int64_t{0}),
    xor_rr(int64_t{14}, int64_t{14})
  );
  const auto a1 = xa_r5x_jdec_refill(
    a0,
    "Lr5j_dr_ok",
    "Lr5j_dr_sl",
    "Lr5j_dr_lp",
    "Lr5j_dr_ff",
    "Lr5j_dr_dn"
  );
  const auto a2 = xa_asm(
    a1,
    cmp_ri(int64_t{13}, int64_t{10}),
    jcc("b", "Lr5j_dc_slow"),
    mov_rr(int64_t{0}, int64_t{12}),
    shr_ri(int64_t{0}, int64_t{54}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{552}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{0}),
    mov_rm32(int64_t{0}, int64_t{11}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5j_dc_slow"),
    mov_rr(int64_t{1}, int64_t{0}),
    and_ri(int64_t{1}, int64_t{31}),
    cmp_rr(int64_t{1}, int64_t{13}),
    jcc("a", "Lr5j_dec_rb"),
    shl_rcl(int64_t{12}),
    sub_rr(int64_t{13}, int64_t{1}),
    mov_rr(int64_t{6}, int64_t{0}),
    and_ri(int64_t{6}, int64_t{32}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", "Lr5j_dc_unf"),
    shr_ri(int64_t{0}, int64_t{10}),
    sub_ri(int64_t{0}, int64_t{2048}),
    jmp("Lr5j_dc_have"),
    label("Lr5j_dc_slow")
  );
  const auto a2s = xa_r5x_jdec_slow(a2, int64_t{0}, "Lr5j_dcs_lp", "Lr5j_dcs_nx", "Lr5j_dc_sym");
  const auto a2u = xa_asm(
    a2s,
    label("Lr5j_dc_unf"),
    shr_ri(int64_t{0}, int64_t{6}),
    label("Lr5j_dc_sym"),
    cmp_ri(int64_t{0}, int64_t{11}),
    jcc("a", "Lr5j_dec_rb"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5j_dc_have"),
    mov_rr(int64_t{9}, int64_t{0})
  );
  const auto a3 = xa_r5x_jdec_refill(
    a2u,
    "Lr5j_d2_ok",
    "Lr5j_d2_sl",
    "Lr5j_d2_lp",
    "Lr5j_d2_ff",
    "Lr5j_d2_dn"
  );
  const auto a4 = xa_asm(
    a3,
    cmp_rr(int64_t{9}, int64_t{13}),
    jcc("a", "Lr5j_dec_rb"),
    mov_ri(int64_t{1}, int64_t{64}),
    sub_rr(int64_t{1}, int64_t{9}),
    mov_rr(int64_t{0}, int64_t{12}),
    shr_rcl(int64_t{0}),
    mov_rr(int64_t{2}, int64_t{12}),
    xor_ri(int64_t{2}, int64_t{-1}),
    shr_rcl(int64_t{2}),
    neg_r(int64_t{2}),
    cmp_ri(int64_t{12}, int64_t{0}),
    cmovcc("ge", int64_t{0}, int64_t{2}),
    mov_rr(int64_t{1}, int64_t{9}),
    shl_rcl(int64_t{12}),
    sub_rr(int64_t{13}, int64_t{9}),
    label("Lr5j_dc_have"),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{520}),
    mov_rr(int64_t{11}, int64_t{7}),
    shl_ri(int64_t{11}, int64_t{3}),
    add_rr(int64_t{11}, int64_t{4}),
    mov_rm(int64_t{2}, int64_t{11}, int64_t{496}),
    add_rr(int64_t{0}, int64_t{2}),
    mov_mr(int64_t{11}, int64_t{496}, int64_t{0}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{544})
  );
  const auto a5 = xa_asm(
    xa_r5x_raw(a4, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{83}, int64_t{2})),
    imul_rr(int64_t{0}, int64_t{2}),
    mov_mr(int64_t{4}, int64_t{568}, int64_t{0}),
    mov_mr16(int64_t{4}, int64_t{0}, int64_t{0}),
    mov_rr(int64_t{7}, int64_t{11}),
    mov_ri(int64_t{8}, int64_t{1}),
    mov_rm(int64_t{10}, int64_t{4}, int64_t{552}),
    add_ri(int64_t{10}, int64_t{4096}),
    label("Lr5j_da_lp"),
    cmp_ri(int64_t{8}, int64_t{64}),
    jcc("ae", "Lr5j_da_end")
  );
  const auto a6 = xa_r5x_jdec_refill(
    a5,
    "Lr5j_a1_ok",
    "Lr5j_a1_sl",
    "Lr5j_a1_lp",
    "Lr5j_a1_ff",
    "Lr5j_a1_dn"
  );
  const auto a7 = xa_asm(
    a6,
    cmp_ri(int64_t{13}, int64_t{10}),
    jcc("b", "Lr5j_da_slow"),
    mov_rr(int64_t{0}, int64_t{12}),
    shr_ri(int64_t{0}, int64_t{54}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{10}),
    mov_rm32(int64_t{0}, int64_t{0}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5j_da_slow"),
    mov_rr(int64_t{1}, int64_t{0}),
    and_ri(int64_t{1}, int64_t{31}),
    cmp_rr(int64_t{1}, int64_t{13}),
    jcc("a", "Lr5j_dec_rb"),
    shl_rcl(int64_t{12}),
    sub_rr(int64_t{13}, int64_t{1}),
    mov_rr(int64_t{6}, int64_t{0}),
    and_ri(int64_t{6}, int64_t{32}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", "Lr5j_da_unf"),
    mov_rr(int64_t{6}, int64_t{0}),
    shr_ri(int64_t{6}, int64_t{6}),
    and_ri(int64_t{6}, int64_t{15}),
    add_rr(int64_t{8}, int64_t{6}),
    cmp_ri(int64_t{8}, int64_t{64}),
    jcc("ae", "Lr5j_dec_rb"),
    shr_ri(int64_t{0}, int64_t{10}),
    sub_ri(int64_t{0}, int64_t{2048}),
    jmp("Lr5j_da_st"),
    label("Lr5j_da_slow")
  );
  const auto a7s = xa_r5x_jdec_slow(a7, int64_t{512}, "Lr5j_acs_lp", "Lr5j_acs_nx", "Lr5j_da_sym");
  const auto a7u = xa_asm(
    a7s,
    label("Lr5j_da_unf"),
    shr_ri(int64_t{0}, int64_t{6}),
    label("Lr5j_da_sym"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5j_da_end"),
    cmp_ri(int64_t{0}, int64_t{240}),
    jcc("ne", "Lr5j_da_rs"),
    add_ri(int64_t{8}, int64_t{16}),
    cmp_ri(int64_t{8}, int64_t{64}),
    jcc("a", "Lr5j_dec_rb"),
    jcc("e", "Lr5j_da_end"),
    jmp("Lr5j_da_lp"),
    label("Lr5j_da_rs"),
    mov_rr(int64_t{9}, int64_t{0}),
    and_ri(int64_t{9}, int64_t{15}),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", "Lr5j_dec_rb"),
    cmp_ri(int64_t{9}, int64_t{11}),
    jcc("a", "Lr5j_dec_rb"),
    shr_ri(int64_t{0}, int64_t{4}),
    add_rr(int64_t{8}, int64_t{0}),
    cmp_ri(int64_t{8}, int64_t{64}),
    jcc("ae", "Lr5j_dec_rb")
  );
  const auto a8 = xa_r5x_jdec_refill(
    a7u,
    "Lr5j_a2_ok",
    "Lr5j_a2_sl",
    "Lr5j_a2_lp",
    "Lr5j_a2_ff",
    "Lr5j_a2_dn"
  );
  const auto a9 = xa_asm(
    a8,
    cmp_rr(int64_t{9}, int64_t{13}),
    jcc("a", "Lr5j_dec_rb"),
    mov_ri(int64_t{1}, int64_t{64}),
    sub_rr(int64_t{1}, int64_t{9}),
    mov_rr(int64_t{0}, int64_t{12}),
    shr_rcl(int64_t{0}),
    mov_rr(int64_t{2}, int64_t{12}),
    xor_ri(int64_t{2}, int64_t{-1}),
    shr_rcl(int64_t{2}),
    neg_r(int64_t{2}),
    cmp_ri(int64_t{12}, int64_t{0}),
    cmovcc("ge", int64_t{0}, int64_t{2}),
    mov_rr(int64_t{1}, int64_t{9}),
    shl_rcl(int64_t{12}),
    sub_rr(int64_t{13}, int64_t{9}),
    label("Lr5j_da_st"),
    mov_rr(int64_t{11}, int64_t{8}),
    shl_ri(int64_t{11}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{7}),
    mov_rm32(int64_t{2}, int64_t{11}, int64_t{0}),
    mov_rr(int64_t{6}, int64_t{2}),
    and_ri(int64_t{6}, int64_t{65535}),
    movsx_rr(int64_t{32}, int64_t{2}, int64_t{2}),
    sar_ri(int64_t{2}, int64_t{16}),
    imul_rr(int64_t{0}, int64_t{2}),
    mov_rr(int64_t{11}, int64_t{0}),
    add_ri(int64_t{11}, int64_t{1024}),
    cmp_ri(int64_t{11}, int64_t{2047}),
    jcc("a", "Lr5j_dec_rb"),
    add_rr(int64_t{6}, int64_t{4}),
    mov_mr16(int64_t{6}, int64_t{0}, int64_t{0}),
    mov_ri(int64_t{14}, int64_t{1}),
    add_ri(int64_t{8}, int64_t{1}),
    jmp("Lr5j_da_lp"),
    label("Lr5j_da_end")
  );
  return a9;
}

/// Emit flt 15 mode=2 (Baseline 4:2:0 JPEG MCU-row decoder: fused Huffman + DC-only fast path + pure-VEX AVX2 IDCT).
// local
[[nodiscard]] AlVal xa_r5x_jpeg_dec_row_onto(auto acc) {
  const auto a0 = xa_r5x_st32s(
    xa_asm(
      acc,
      label("Lr5j_dec_row"),
      push(int64_t{5}),
      push(int64_t{3}),
      push(int64_t{12}),
      push(int64_t{13}),
      push(int64_t{14}),
      push(int64_t{15}),
      sub_ri(int64_t{4}, int64_t{640}),
      mov_mr(int64_t{4}, int64_t{384}, int64_t{6}),
      mov_mr(int64_t{4}, int64_t{392}, int64_t{2}),
      mov_rr(int64_t{15}, int64_t{1})
    ),
    int64_t{0},
    int64_t{576},
    al_list(
      xa_r5x_p16(int64_t{8192}, int64_t{8192}),
      xa_r5x_p16(int64_t{8192}, int64_t{-8192}),
      xa_r5x_p16(int64_t{4433}, int64_t{-10704}),
      xa_r5x_p16(int64_t{10703}, int64_t{4433}),
      xa_r5x_p16(int64_t{-11363}, int64_t{9633}),
      xa_r5x_p16(int64_t{-6436}, int64_t{2260}),
      xa_r5x_p16(int64_t{9633}, int64_t{2261}),
      xa_r5x_p16(int64_t{-11362}, int64_t{6437}),
      xa_r5x_p16(int64_t{-6436}, int64_t{-11362}),
      xa_r5x_p16(int64_t{-2259}, int64_t{9633}),
      xa_r5x_p16(int64_t{2260}, int64_t{6437}),
      xa_r5x_p16(int64_t{9633}, int64_t{11363}),
      int64_t{1024},
      int64_t{131072}
    )
  );
  const auto a0b = xa_asm(
    a0,
    mov_rr(int64_t{0}, int64_t{11}),
    shr_ri(int64_t{0}, int64_t{8}),
    and_ri(int64_t{0}, int64_t{16777215}),
    mov_mr(int64_t{4}, int64_t{400}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{11}),
    shr_ri(int64_t{0}, int64_t{32}),
    mov_mr(int64_t{4}, int64_t{408}, int64_t{0}),
    add_rr(int64_t{8}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{416}, int64_t{8}),
    mov_rm(int64_t{3}, int64_t{8}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{2}),
    mov_rm(int64_t{12}, int64_t{8}, int64_t{8}),
    mov_rm(int64_t{13}, int64_t{8}, int64_t{16}),
    cmp_ri(int64_t{13}, int64_t{0}),
    jcc("ne", "Lr5j_in_sh"),
    xor_rr(int64_t{12}, int64_t{12}),
    jmp("Lr5j_in_dn"),
    label("Lr5j_in_sh"),
    mov_ri(int64_t{1}, int64_t{64}),
    sub_rr(int64_t{1}, int64_t{13}),
    shl_rcl(int64_t{12}),
    label("Lr5j_in_dn"),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{24}),
    mov_mr(int64_t{4}, int64_t{496}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{32}),
    mov_mr(int64_t{4}, int64_t{504}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{40}),
    mov_mr(int64_t{4}, int64_t{512}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{56}),
    add_rr(int64_t{0}, int64_t{2}),
    mov_mr(int64_t{4}, int64_t{424}, int64_t{0}),
    mov_rr(int64_t{5}, int64_t{0}),
    sub_ri(int64_t{5}, int64_t{4}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{432}, int64_t{0}),
    label("Lr5j_dm_lp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{432}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{408}),
    cmp_rr(int64_t{0}, int64_t{1}),
    jcc("ae", "Lr5j_dec_ok"),
    mov_mr(int64_t{4}, int64_t{448}, int64_t{3}),
    mov_mr(int64_t{4}, int64_t{456}, int64_t{12}),
    mov_mr(int64_t{4}, int64_t{464}, int64_t{13}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{496}),
    mov_mr(int64_t{4}, int64_t{472}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{504}),
    mov_mr(int64_t{4}, int64_t{480}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{512}),
    mov_mr(int64_t{4}, int64_t{488}, int64_t{0}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{440}, int64_t{0}),
    label("Lr5j_db_lp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{432}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{400}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{384}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{440}),
    cmp_ri(int64_t{7}, int64_t{4}),
    jcc("ae", "Lr5j_db_c"),
    shl_ri(int64_t{0}, int64_t{4}),
    add_rr(int64_t{6}, int64_t{0}),
    mov_rr(int64_t{2}, int64_t{7}),
    and_ri(int64_t{2}, int64_t{1}),
    shl_ri(int64_t{2}, int64_t{3}),
    add_rr(int64_t{6}, int64_t{2}),
    cmp_ri(int64_t{7}, int64_t{2}),
    jcc("b", "Lr5j_db_y0"),
    mov_rr(int64_t{2}, int64_t{1}),
    shl_ri(int64_t{2}, int64_t{3}),
    add_rr(int64_t{6}, int64_t{2}),
    label("Lr5j_db_y0"),
    mov_mr(int64_t{4}, int64_t{528}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{536}, int64_t{1}),
    xor_rr(int64_t{2}, int64_t{2}),
    mov_mr(int64_t{4}, int64_t{520}, int64_t{2}),
    mov_rr(int64_t{2}, int64_t{15}),
    add_ri(int64_t{2}, int64_t{16384}),
    mov_mr(int64_t{4}, int64_t{544}, int64_t{2}),
    mov_mr(int64_t{4}, int64_t{552}, int64_t{15}),
    mov_rr(int64_t{2}, int64_t{15}),
    add_ri(int64_t{2}, int64_t{16896}),
    mov_mr(int64_t{4}, int64_t{560}, int64_t{2}),
    jmp("Lr5j_db_go"),
    label("Lr5j_db_c"),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{6}, int64_t{0}),
    mov_rr(int64_t{2}, int64_t{1}),
    shl_ri(int64_t{2}, int64_t{4}),
    add_rr(int64_t{6}, int64_t{2}),
    cmp_ri(int64_t{7}, int64_t{4}),
    jcc("e", "Lr5j_db_cb"),
    mov_rr(int64_t{2}, int64_t{1}),
    shl_ri(int64_t{2}, int64_t{2}),
    add_rr(int64_t{6}, int64_t{2}),
    label("Lr5j_db_cb"),
    shr_ri(int64_t{1}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{528}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{536}, int64_t{1}),
    sub_ri(int64_t{7}, int64_t{3}),
    mov_mr(int64_t{4}, int64_t{520}, int64_t{7}),
    mov_rr(int64_t{2}, int64_t{15}),
    add_ri(int64_t{2}, int64_t{16640}),
    mov_mr(int64_t{4}, int64_t{544}, int64_t{2}),
    mov_rr(int64_t{2}, int64_t{15}),
    add_ri(int64_t{2}, int64_t{8192}),
    mov_mr(int64_t{4}, int64_t{552}, int64_t{2}),
    mov_rr(int64_t{2}, int64_t{15}),
    add_ri(int64_t{2}, int64_t{17920}),
    mov_mr(int64_t{4}, int64_t{560}, int64_t{2}),
    label("Lr5j_db_go")
  );
  const auto a1 = xa_r5x_jdec_blk_huff(a0b);
  const auto a2 = xa_asm(
    a1,
    cmp_ri(int64_t{14}, int64_t{0}),
    jcc("ne", "Lr5j_di_full"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{568}),
    add_ri(int64_t{0}, int64_t{4}),
    sar_ri(int64_t{0}, int64_t{3}),
    add_ri(int64_t{0}, int64_t{128}),
    xor_rr(int64_t{2}, int64_t{2}),
    cmp_ri(int64_t{0}, int64_t{0}),
    cmovcc("l", int64_t{0}, int64_t{2}),
    mov_ri(int64_t{2}, int64_t{255}),
    cmp_ri(int64_t{0}, int64_t{255}),
    cmovcc("g", int64_t{0}, int64_t{2}),
    mov_rr(int64_t{1}, int64_t{0}),
    shl_ri(int64_t{1}, int64_t{8}),
    or_rr(int64_t{0}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{0}),
    shl_ri(int64_t{1}, int64_t{16}),
    or_rr(int64_t{0}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{0}),
    shl_ri(int64_t{1}, int64_t{32}),
    or_rr(int64_t{0}, int64_t{1}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{528}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{536}),
    mov_ri(int64_t{9}, int64_t{8}),
    label("Lr5j_di_dclp"),
    mov_mr(int64_t{7}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{7}, int64_t{6}),
    sub_ri(int64_t{9}, int64_t{1}),
    jcc("ne", "Lr5j_di_dclp"),
    jmp("Lr5j_db_next"),
    label("Lr5j_di_full"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{568}),
    cmp_ri(int64_t{0}, int64_t{-1024}),
    jcc("l", "Lr5j_dec_rb"),
    cmp_ri(int64_t{0}, int64_t{1023}),
    jcc("g", "Lr5j_dec_rb")
  );
  const auto a3 = xa_r5x_idct_2d_inreg(
    xa_asm(
      a2,
      mov_rm(int64_t{7}, int64_t{4}, int64_t{528}),
      mov_rm(int64_t{6}, int64_t{4}, int64_t{536})
    ),
    int64_t{576},
    int64_t{7},
    int64_t{6}
  );
  const auto a5 = xa_asm(
    a3,
    label("Lr5j_db_next"),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{440}),
    add_ri(int64_t{7}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{440}, int64_t{7}),
    cmp_ri(int64_t{7}, int64_t{6}),
    jcc("b", "Lr5j_db_lp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{432}),
    add_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{432}, int64_t{0}),
    jmp("Lr5j_dm_lp"),
    label("Lr5j_dec_rb"),
    mov_rm(int64_t{3}, int64_t{4}, int64_t{448}),
    mov_rm(int64_t{12}, int64_t{4}, int64_t{456}),
    mov_rm(int64_t{13}, int64_t{4}, int64_t{464}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{472}),
    mov_mr(int64_t{4}, int64_t{496}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{480}),
    mov_mr(int64_t{4}, int64_t{504}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{488}),
    mov_mr(int64_t{4}, int64_t{512}, int64_t{0}),
    mov_ri(int64_t{7}, int64_t{1}),
    jmp("Lr5j_dec_fin"),
    label("Lr5j_dec_ok"),
    xor_rr(int64_t{7}, int64_t{7}),
    label("Lr5j_dec_fin"),
    cmp_ri(int64_t{13}, int64_t{0}),
    jcc("ne", "Lr5j_ou_sh"),
    xor_rr(int64_t{12}, int64_t{12}),
    jmp("Lr5j_ou_dn"),
    label("Lr5j_ou_sh"),
    mov_ri(int64_t{1}, int64_t{64}),
    sub_rr(int64_t{1}, int64_t{13}),
    shr_rcl(int64_t{12}),
    label("Lr5j_ou_dn"),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{416}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{392}),
    sub_rr(int64_t{3}, int64_t{2}),
    mov_mr(int64_t{8}, int64_t{0}, int64_t{3}),
    mov_mr(int64_t{8}, int64_t{8}, int64_t{12}),
    mov_mr(int64_t{8}, int64_t{16}, int64_t{13}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{496}),
    mov_mr(int64_t{8}, int64_t{24}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{504}),
    mov_mr(int64_t{8}, int64_t{32}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{512}),
    mov_mr(int64_t{8}, int64_t{40}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{432}),
    mov_mr(int64_t{8}, int64_t{48}, int64_t{0}),
    mov_mr(int64_t{8}, int64_t{56}, int64_t{7}),
    vzeroupper(),
    add_ri(int64_t{4}, int64_t{640}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    pop(int64_t{5}),
    mov_ri(int64_t{0}, int64_t{1}),
    jmp(int64_t{29})
  );
  return a5;
}

/// Emit 15-diagonal pure-VEX in-register 8x8 i16 INVERSE Zigzag: loads dq_zz[0..63] from [rsp+base .. base+127]
/// (requires 16B readable padding before base and after base+127) -> natural 8x8 rows in xmm0..xmm7!
/// Zero scalar scatter loop, zero [rsp+0..127] writes, zero store-forwarding stall!
// local
[[nodiscard]] AlVal xa_r5x_izz16_load(auto acc, auto base, auto rev_off) {
  const auto a0 = xa_r5x_vex(
    xa_r5x_vmem(
      xa_r5x_vmem(
        acc,
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{0},
        int64_t{4},
        base
      ),
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{111},
      int64_t{8},
      int64_t{4},
      (base + int64_t{70})
    ),
    int64_t{3},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{15},
    int64_t{0},
    int64_t{8},
    int64_t{2}
  );
  const auto a1 = xa_r5x_vex(
    xa_r5x_vmem(
      xa_r5x_vmem(
        a0,
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{1},
        int64_t{4},
        (base + int64_t{86})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{111},
      int64_t{8},
      int64_t{4},
      (base - int64_t{10})
    ),
    int64_t{3},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{15},
    int64_t{1},
    int64_t{8},
    int64_t{12}
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vmem(
      xa_r5x_vmem(
        a1,
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{2},
        int64_t{4},
        (base + int64_t{6})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{111},
      int64_t{8},
      int64_t{4},
      (base + int64_t{92})
    ),
    int64_t{3},
    int64_t{0},
    int64_t{0},
    int64_t{2},
    int64_t{15},
    int64_t{2},
    int64_t{8},
    int64_t{6}
  );
  const auto a3 = xa_r5x_vex(
    xa_r5x_vmem(
      xa_r5x_vmem(
        a2,
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{3},
        int64_t{4},
        (base + int64_t{108})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{111},
      int64_t{8},
      int64_t{4},
      (base + int64_t{4})
    ),
    int64_t{3},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{15},
    int64_t{3},
    int64_t{8},
    int64_t{8}
  );
  const auto a4 = xa_r5x_vex(
    xa_r5x_vmem(
      xa_r5x_vmem(
        a3,
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{4},
        int64_t{4},
        (base + int64_t{20})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{111},
      int64_t{8},
      int64_t{4},
      (base + int64_t{106})
    ),
    int64_t{3},
    int64_t{0},
    int64_t{0},
    int64_t{4},
    int64_t{15},
    int64_t{4},
    int64_t{8},
    int64_t{10}
  );
  const auto a5 = xa_r5x_vex(
    xa_r5x_vmem(
      xa_r5x_vmem(
        a4,
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{5},
        int64_t{4},
        (base + int64_t{122})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{111},
      int64_t{8},
      int64_t{4},
      (base + int64_t{26})
    ),
    int64_t{3},
    int64_t{0},
    int64_t{0},
    int64_t{5},
    int64_t{15},
    int64_t{5},
    int64_t{8},
    int64_t{4}
  );
  const auto a6 = xa_r5x_vmem(
    xa_r5x_vex(
      xa_r5x_vmem(
        xa_r5x_vmem(
          a5,
          int64_t{1},
          int64_t{0},
          int64_t{2},
          int64_t{111},
          int64_t{6},
          int64_t{4},
          (base + int64_t{42})
        ),
        int64_t{1},
        int64_t{0},
        int64_t{2},
        int64_t{111},
        int64_t{8},
        int64_t{4},
        (base + int64_t{112})
      ),
      int64_t{3},
      int64_t{0},
      int64_t{0},
      int64_t{6},
      int64_t{15},
      int64_t{6},
      int64_t{8},
      int64_t{14}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{2},
    int64_t{111},
    int64_t{7},
    int64_t{4},
    (base + int64_t{56})
  );
  const auto a7 = xa_r5x_tr8x8_reg(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vmem(
              a6,
              int64_t{1},
              int64_t{0},
              int64_t{2},
              int64_t{111},
              int64_t{15},
              int64_t{4},
              rev_off
            ),
            int64_t{2},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{15},
            int64_t{-1}
          ),
          int64_t{2},
          int64_t{0},
          int64_t{0},
          int64_t{2},
          int64_t{0},
          int64_t{2},
          int64_t{15},
          int64_t{-1}
        ),
        int64_t{2},
        int64_t{0},
        int64_t{0},
        int64_t{4},
        int64_t{0},
        int64_t{4},
        int64_t{15},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{0},
      int64_t{6},
      int64_t{0},
      int64_t{6},
      int64_t{15},
      int64_t{-1}
    )
  );
  return xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                a7,
                int64_t{3},
                int64_t{0},
                int64_t{0},
                int64_t{2},
                int64_t{15},
                int64_t{1},
                int64_t{2},
                int64_t{2}
              ),
              int64_t{3},
              int64_t{0},
              int64_t{0},
              int64_t{4},
              int64_t{15},
              int64_t{2},
              int64_t{4},
              int64_t{4}
            ),
            int64_t{3},
            int64_t{0},
            int64_t{0},
            int64_t{6},
            int64_t{15},
            int64_t{3},
            int64_t{6},
            int64_t{6}
          ),
          int64_t{3},
          int64_t{0},
          int64_t{0},
          int64_t{8},
          int64_t{15},
          int64_t{4},
          int64_t{8},
          int64_t{8}
        ),
        int64_t{3},
        int64_t{0},
        int64_t{0},
        int64_t{9},
        int64_t{15},
        int64_t{5},
        int64_t{9},
        int64_t{10}
      ),
      int64_t{3},
      int64_t{0},
      int64_t{0},
      int64_t{10},
      int64_t{15},
      int64_t{6},
      int64_t{10},
      int64_t{12}
    ),
    int64_t{3},
    int64_t{0},
    int64_t{0},
    int64_t{11},
    int64_t{15},
    int64_t{7},
    int64_t{11},
    int64_t{14}
  );
}

/// Emit flt 15 bpp=8 (Batched Progressive Strip Dequant + 15-diag In-Reg Inverse Zigzag + Pure-VEX AVX2 IDCT).
/// Entry: r11=bw, rsi=dp(strip u8), rdx=rp(coef u8 at by0), rcx=pp(qzz: [0..127]=s16 q[64], [128..191]=u8 zz[64]), r8=nblk_rows.
// local
[[nodiscard]] AlVal xa_r5x_jpeg_prog_idct_onto(auto acc) {
  const auto a0 = xa_r5x_st32s(
    xa_asm(
      acc,
      label("Lr5j_prog_idct"),
      push(int64_t{5}),
      push(int64_t{3}),
      push(int64_t{12}),
      push(int64_t{13}),
      push(int64_t{14}),
      push(int64_t{15}),
      sub_ri(int64_t{4}, int64_t{640}),
      mov_mr(int64_t{4}, int64_t{384}, int64_t{6}),
      mov_mr(int64_t{4}, int64_t{392}, int64_t{2}),
      mov_rr(int64_t{15}, int64_t{1}),
      mov_mr(int64_t{4}, int64_t{400}, int64_t{11}),
      mov_mr(int64_t{4}, int64_t{408}, int64_t{8}),
      shl_ri(int64_t{11}, int64_t{3}),
      mov_mr(int64_t{4}, int64_t{416}, int64_t{11})
    ),
    int64_t{0},
    int64_t{544},
    al_list(
      int64_t{218894094},
      int64_t{151522058},
      int64_t{84150022},
      int64_t{16777986},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      xa_r5x_p16(int64_t{8192}, int64_t{8192}),
      xa_r5x_p16(int64_t{8192}, int64_t{-8192}),
      xa_r5x_p16(int64_t{4433}, int64_t{-10704}),
      xa_r5x_p16(int64_t{10703}, int64_t{4433}),
      xa_r5x_p16(int64_t{-11363}, int64_t{9633}),
      xa_r5x_p16(int64_t{-6436}, int64_t{2260}),
      xa_r5x_p16(int64_t{9633}, int64_t{2261}),
      xa_r5x_p16(int64_t{-11362}, int64_t{6437}),
      xa_r5x_p16(int64_t{-6436}, int64_t{-11362}),
      xa_r5x_p16(int64_t{-2259}, int64_t{9633}),
      xa_r5x_p16(int64_t{2260}, int64_t{6437}),
      xa_r5x_p16(int64_t{9633}, int64_t{11363}),
      int64_t{1024},
      int64_t{131072}
    )
  );
  const auto a1 = xa_asm(
    a0,
    xor_rr(int64_t{12}, int64_t{12}),
    label("Lr5jpi_by"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{408}),
    cmp_rr(int64_t{12}, int64_t{0}),
    jcc("ae", "Lr5jpi_done"),
    xor_rr(int64_t{13}, int64_t{13}),
    label("Lr5jpi_bx"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{400}),
    cmp_rr(int64_t{13}, int64_t{0}),
    jcc("ae", "Lr5jpi_by_nx"),
    mov_rr(int64_t{3}, int64_t{12}),
    imul_rr(int64_t{3}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{13}),
    shl_ri(int64_t{3}, int64_t{7}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{392}),
    add_rr(int64_t{3}, int64_t{6}),
    mov_rr(int64_t{14}, int64_t{12}),
    shl_ri(int64_t{14}, int64_t{3}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{416}),
    imul_rr(int64_t{14}, int64_t{6}),
    mov_rr(int64_t{6}, int64_t{13}),
    shl_ri(int64_t{6}, int64_t{3}),
    add_rr(int64_t{14}, int64_t{6}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{384}),
    add_rr(int64_t{14}, int64_t{6}),
    vmovdqu_ym(int64_t{0}, int64_t{3}, int64_t{0}),
    vmovdqu_ym(int64_t{1}, int64_t{3}, int64_t{32}),
    vmovdqu_ym(int64_t{2}, int64_t{3}, int64_t{64}),
    vmovdqu_ym(int64_t{3}, int64_t{3}, int64_t{96})
  );
  const auto a2 = xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                a1,
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{1},
                int64_t{235},
                int64_t{4},
                int64_t{2},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{4},
              int64_t{235},
              int64_t{4},
              int64_t{3},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{5},
            int64_t{239},
            int64_t{5},
            int64_t{5},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{4},
          int64_t{117},
          int64_t{4},
          int64_t{5},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{215},
        int64_t{0},
        int64_t{4},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{117},
      int64_t{6},
      int64_t{5},
      int64_t{-1}
    ),
    movsx_rr(int64_t{32}, int64_t{0}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{-1}),
    jcc("ne", "Lr5jpi_full")
  );
  const auto a3 = xa_asm(
    xa_r5x_vex(
      a2,
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{215},
      int64_t{0},
      int64_t{6},
      int64_t{-1}
    ),
    or_ri(int64_t{0}, int64_t{3}),
    movsx_rr(int64_t{32}, int64_t{0}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{-1}),
    jcc("ne", "Lr5jpi_full"),
    mov_rr(int64_t{11}, int64_t{3})
  );
  const auto a4 = xa_asm(
    xa_r5x_raw(a3, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{3})),
    mov_rr(int64_t{11}, int64_t{15})
  );
  const auto a5 = xa_asm(
    xa_r5x_raw(a4, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{19})),
    imul_rr(int64_t{0}, int64_t{2}),
    add_ri(int64_t{0}, int64_t{4}),
    sar_ri(int64_t{0}, int64_t{3}),
    add_ri(int64_t{0}, int64_t{128}),
    xor_rr(int64_t{2}, int64_t{2}),
    cmp_ri(int64_t{0}, int64_t{0}),
    cmovcc("l", int64_t{0}, int64_t{2}),
    mov_ri(int64_t{2}, int64_t{255}),
    cmp_ri(int64_t{0}, int64_t{255}),
    cmovcc("g", int64_t{0}, int64_t{2}),
    mov_rr(int64_t{1}, int64_t{0}),
    shl_ri(int64_t{1}, int64_t{8}),
    or_rr(int64_t{0}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{0}),
    shl_ri(int64_t{1}, int64_t{16}),
    or_rr(int64_t{0}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{0}),
    shl_ri(int64_t{1}, int64_t{32}),
    or_rr(int64_t{0}, int64_t{1}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{416}),
    mov_ri(int64_t{9}, int64_t{8}),
    label("Lr5jpi_dclp"),
    mov_mr(int64_t{14}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{14}, int64_t{6}),
    sub_ri(int64_t{9}, int64_t{1}),
    jcc("ne", "Lr5jpi_dclp"),
    jmp("Lr5jpi_bx_nx"),
    label("Lr5jpi_full"),
    vmovdqu_ym(int64_t{4}, int64_t{15}, int64_t{0}),
    vmovdqu_ym(int64_t{5}, int64_t{15}, int64_t{32}),
    vmovdqu_ym(int64_t{6}, int64_t{15}, int64_t{64}),
    vmovdqu_ym(int64_t{7}, int64_t{15}, int64_t{96})
  );
  const auto a6 = xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            a5,
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{0},
            int64_t{213},
            int64_t{0},
            int64_t{4},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{1},
          int64_t{213},
          int64_t{1},
          int64_t{5},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{213},
        int64_t{2},
        int64_t{6},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{213},
      int64_t{3},
      int64_t{7},
      int64_t{-1}
    ),
    vmovdqu_my(int64_t{4}, int64_t{128}, int64_t{0}),
    vmovdqu_my(int64_t{4}, int64_t{160}, int64_t{1}),
    vmovdqu_my(int64_t{4}, int64_t{192}, int64_t{2}),
    vmovdqu_my(int64_t{4}, int64_t{224}, int64_t{3})
  );
  const auto a14 = xa_asm(
    xa_r5x_idct_2d_inreg_regs(
      xa_asm(
        xa_r5x_izz16_load(a6, int64_t{128}, int64_t{544}),
        mov_rm(int64_t{6}, int64_t{4}, int64_t{416})
      ),
      int64_t{576},
      int64_t{14},
      int64_t{6}
    ),
    label("Lr5jpi_bx_nx"),
    add_ri(int64_t{13}, int64_t{1}),
    jmp("Lr5jpi_bx"),
    label("Lr5jpi_by_nx"),
    add_ri(int64_t{12}, int64_t{1}),
    jmp("Lr5jpi_by"),
    label("Lr5jpi_done"),
    vzeroupper(),
    add_ri(int64_t{4}, int64_t{640}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    pop(int64_t{5}),
    mov_ri(int64_t{0}, int64_t{1}),
    jmp(int64_t{29})
  );
  return a14;
}

/// Emit `rt_r5_png_unfilter_hw(rdi=fbm, rsi=dp, rdx=rp, rcx=pp, r8=rb) -> rax=done`.
// local
[[nodiscard]] AlVal xa_r5x_png_unfilter_ir() {
  const auto a0 = xa_asm(
    nullptr,
    label("rt_r5_png_unfilter_hw"),
    mov_rr(int64_t{11}, int64_t{7}),
    shr_ri(int64_t{11}, int64_t{8}),
    mov_rr(int64_t{9}, int64_t{7}),
    shr_ri(int64_t{9}, int64_t{4}),
    and_ri(int64_t{9}, int64_t{15}),
    and_ri(int64_t{7}, int64_t{15}),
    cmp_ri(int64_t{7}, int64_t{13}),
    jcc("e", "Lr5p_inf"),
    cmp_ri(int64_t{7}, int64_t{14}),
    jcc("e", "Lr5j_emit"),
    cmp_ri(int64_t{7}, int64_t{15}),
    jcc("ne", "Lr5p_nf15"),
    cmp_ri(int64_t{9}, int64_t{3}),
    jcc("e", "Lr5w_vp8l_dec"),
    cmp_ri(int64_t{9}, int64_t{6}),
    jcc("e", "Lr5j_prog_ac"),
    cmp_ri(int64_t{9}, int64_t{7}),
    jcc("e", "Lr5j_prog_ac"),
    cmp_ri(int64_t{9}, int64_t{8}),
    jcc("e", "Lr5j_prog_idct"),
    cmp_ri(int64_t{9}, int64_t{9}),
    jcc("e", "Lr5j_prog_dc"),
    cmp_ri(int64_t{9}, int64_t{10}),
    jcc("e", "Lr5j_prog_safe"),
    cmp_ri(int64_t{9}, int64_t{2}),
    jcc("e", "Lr5j_dec_row"),
    jmp("Lr5j_enc_row"),
    label("Lr5p_nf15"),
    cmp_ri(int64_t{7}, int64_t{7}),
    jcc("e", "Lr5p_pal8_rgb"),
    cmp_ri(int64_t{7}, int64_t{8}),
    jcc("e", "Lr5p_pal8_rgba"),
    cmp_ri(int64_t{7}, int64_t{9}),
    jcc("e", "Lr5c_ycc"),
    cmp_ri(int64_t{7}, int64_t{10}),
    jcc("e", "Lr5c_ycc"),
    cmp_ri(int64_t{7}, int64_t{11}),
    jcc("e", "Lr5c_rgb420"),
    cmp_ri(int64_t{7}, int64_t{12}),
    jcc("e", "Lr5p_i32u8"),
    cmp_ri(int64_t{7}, int64_t{2}),
    jcc("e", int64_t{1}),
    cmp_ri(int64_t{9}, int64_t{1}),
    jcc("e", int64_t{22}),
    cmp_ri(int64_t{8}, int64_t{4}),
    jcc("b", int64_t{28}),
    cmp_ri(int64_t{9}, int64_t{2}),
    jcc("e", int64_t{21}),
    cmp_ri(int64_t{9}, int64_t{3}),
    jcc("e", int64_t{21}),
    cmp_ri(int64_t{9}, int64_t{4}),
    jcc("ne", int64_t{28}),
    label(int64_t{21}),
    cmp_ri(int64_t{7}, int64_t{1}),
    jcc("e", int64_t{16}),
    cmp_ri(int64_t{7}, int64_t{6}),
    jcc("e", int64_t{16}),
    cmp_ri(int64_t{9}, int64_t{4}),
    jcc("e", int64_t{19}),
    mov_rr(int64_t{0}, int64_t{11}),
    and_ri(int64_t{0}, int64_t{16}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", int64_t{28}),
    label(int64_t{19}),
    cmp_ri(int64_t{7}, int64_t{4}),
    jcc("e", int64_t{17}),
    cmp_ri(int64_t{7}, int64_t{3}),
    jcc("e", int64_t{9}),
    cmp_ri(int64_t{7}, int64_t{5}),
    jcc("e", int64_t{13}),
    jmp(int64_t{28}),
    label(int64_t{16}),
    cmp_ri(int64_t{9}, int64_t{2}),
    jcc("e", int64_t{25}),
    cmp_ri(int64_t{9}, int64_t{4}),
    jcc("e", int64_t{7}),
    mov_rr(int64_t{0}, int64_t{11}),
    and_ri(int64_t{0}, int64_t{16}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", int64_t{28}),
    jmp(int64_t{5})
  );
  const auto a1 = xa_r5x_jpeg_prog_safe_onto(xa_r5x_jpeg_prog_idct_onto(xa_r5x_jpeg_prog_dc_onto(xa_r5x_jpeg_prog_ac_onto(xa_r5x_vp8l_dec_onto(xa_r5x_jpeg_dec_row_onto(xa_r5x_jpeg_enc_row_onto(xa_r5x_jpeg_emit_onto(xa_r5x_inflate_onto(xa_r5x_color_rgb420_onto(xa_r5x_color_ycc_onto(xa_r5x_png_ext_onto(xa_r5x_png_bpp12_onto(xa_r5x_png_paeth_onto(xa_r5x_png_sub_avg_onto(xa_r5x_png_up_onto(a0))))))))))))))));
  return al_reverse(xa_asm(
    a1,
    label(int64_t{28}),
    xor_rr(int64_t{0}, int64_t{0}),
    label(int64_t{29}),
    ret()
  ));
}

/// Emit VP8L op 0 (SubtractGreen): AVX2 8px/iter (label 2) or SSSE3 4px/iter (label 3).
// local
[[nodiscard]] AlVal xa_r5x_vp8l_green_onto(auto acc) {
  const auto a0 = xa_r5x_ld128(
    xa_asm(acc, label(int64_t{1})),
    int64_t{2},
    int64_t{0},
    int64_t{0},
    sexp(
      int64_t{2147581953LL},
      int64_t{2147844101LL},
      int64_t{2148106249LL},
      int64_t{2148368397LL}
    )
  );
  const auto a1 = xa_asm(
    a0,
    cmp_ri(int64_t{8}, int64_t{2}),
    jcc("ne", int64_t{3}),
    cmp_ri(int64_t{1}, int64_t{8}),
    jcc("b", int64_t{3}),
    mov_rr(int64_t{9}, int64_t{1}),
    and_ri(int64_t{9}, int64_t{-8}),
    mov_rr(int64_t{0}, int64_t{9})
  );
  const auto a2 = xa_asm(
    xa_r5x_vex(
      a1,
      int64_t{3},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{56},
      int64_t{2},
      int64_t{2},
      int64_t{1}
    ),
    label(int64_t{2}),
    vmovdqu_ym(int64_t{0}, int64_t{6}, int64_t{0})
  );
  const auto a3 = xa_r5x_vex(
    xa_r5x_vex(
      a2,
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{252},
    int64_t{0},
    int64_t{1},
    int64_t{-1}
  );
  const auto a4 = xa_asm(
    a3,
    vmovdqu_my(int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{32}),
    sub_ri(int64_t{9}, int64_t{8}),
    jcc("ne", int64_t{2}),
    vzeroupper(),
    jmp(int64_t{29}),
    label(int64_t{3}),
    cmp_ri(int64_t{1}, int64_t{4}),
    jcc("b", int64_t{28}),
    mov_rr(int64_t{9}, int64_t{1}),
    and_ri(int64_t{9}, int64_t{-4}),
    mov_rr(int64_t{0}, int64_t{9}),
    label(int64_t{4}),
    movdqu_xm(int64_t{0}, int64_t{6}, int64_t{0}),
    movdqa_xx(int64_t{1}, int64_t{0})
  );
  const auto a5 = xa_r5x_sse2(
    xa_r5x_sse38(a4, int64_t{0}, int64_t{1}, int64_t{2}),
    int64_t{252},
    int64_t{0},
    int64_t{1}
  );
  return xa_asm(
    a5,
    movdqu_mx(int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{16}),
    sub_ri(int64_t{9}, int64_t{4}),
    jcc("ne", int64_t{4}),
    jmp(int64_t{29})
  );
}

/// Emit VP8L parallel vector ops {2, 3, 4} (direct paddb) and {8, 9} (floor avg + paddb) at 4px/iter SSE2.
// local
[[nodiscard]] AlVal xa_r5x_vp8l_vec_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label(int64_t{5}),
    cmp_ri(int64_t{1}, int64_t{4}),
    jcc("b", int64_t{28}),
    mov_rr(int64_t{9}, int64_t{1}),
    and_ri(int64_t{9}, int64_t{-4}),
    mov_rr(int64_t{0}, int64_t{9}),
    label(int64_t{6}),
    movdqu_xm(int64_t{0}, int64_t{6}, int64_t{0}),
    movdqu_xm(int64_t{1}, int64_t{2}, int64_t{0})
  );
  const auto a1 = xa_asm(
    xa_r5x_sse2(a0, int64_t{252}, int64_t{0}, int64_t{1}),
    movdqu_mx(int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{16}),
    add_ri(int64_t{2}, int64_t{16}),
    sub_ri(int64_t{9}, int64_t{4}),
    jcc("ne", int64_t{6}),
    jmp(int64_t{29})
  );
  const auto a2 = xa_r5x_splat32(
    xa_asm(
      a1,
      label(int64_t{7}),
      cmp_ri(int64_t{1}, int64_t{4}),
      jcc("b", int64_t{28}),
      mov_rr(int64_t{9}, int64_t{1}),
      and_ri(int64_t{9}, int64_t{-4}),
      mov_rr(int64_t{0}, int64_t{9})
    ),
    int64_t{3},
    int64_t{10},
    int64_t{16843009}
  );
  const auto a3 = xa_asm(
    a2,
    label(int64_t{8}),
    movdqu_xm(int64_t{0}, int64_t{2}, int64_t{0}),
    movdqu_xm(int64_t{1}, int64_t{2}, int64_t{4}),
    movdqa_xx(int64_t{2}, int64_t{0})
  );
  const auto a4 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(a3, int64_t{224}, int64_t{2}, int64_t{1}),
        int64_t{239},
        int64_t{0},
        int64_t{1}
      ),
      int64_t{219},
      int64_t{0},
      int64_t{3}
    ),
    int64_t{248},
    int64_t{2},
    int64_t{0}
  );
  const auto a5 = xa_r5x_sse2(
    xa_asm(a4, movdqu_xm(int64_t{4}, int64_t{6}, int64_t{0})),
    int64_t{252},
    int64_t{4},
    int64_t{2}
  );
  return xa_asm(
    a5,
    movdqu_mx(int64_t{6}, int64_t{0}, int64_t{4}),
    add_ri(int64_t{6}, int64_t{16}),
    add_ri(int64_t{2}, int64_t{16}),
    sub_ri(int64_t{9}, int64_t{4}),
    jcc("ne", int64_t{8}),
    jmp(int64_t{29})
  );
}

/// Emit VP8L serial Mode 11 (Select, psadbw + cmovge, ties -> T), Mode 1 (L), and Mode 7 (avg(L, T)).
// local
[[nodiscard]] AlVal xa_r5x_vp8l_serial_onto(auto acc) {
  const auto a0 = xa_r5x_movd_xm(
    xa_asm(acc, label(int64_t{11}), mov_rr(int64_t{0}, int64_t{1})),
    int64_t{0},
    int64_t{6},
    int64_t{-4}
  );
  const auto a1 = xa_r5x_movd_xm(
    xa_r5x_movd_xm(
      xa_r5x_movd_xm(xa_asm(a0, label(int64_t{12})), int64_t{1}, int64_t{2}, int64_t{0}),
      int64_t{2},
      int64_t{2},
      int64_t{4}
    ),
    int64_t{3},
    int64_t{6},
    int64_t{0}
  );
  const auto a2 = xa_r5x_sse2(
    xa_asm(
      xa_r5x_sse2(
        xa_asm(a1, movdqa_xx(int64_t{4}, int64_t{2})),
        int64_t{246},
        int64_t{4},
        int64_t{1}
      ),
      movdqa_xx(int64_t{5}, int64_t{0})
    ),
    int64_t{246},
    int64_t{5},
    int64_t{1}
  );
  const auto a3 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(a2, int64_t{126}, int64_t{4}, int64_t{9}),
        int64_t{126},
        int64_t{5},
        int64_t{10}
      ),
      int64_t{126},
      int64_t{0},
      int64_t{11}
    ),
    int64_t{126},
    int64_t{2},
    int64_t{8}
  );
  const auto a4 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_asm(a3, cmp_rr(int64_t{9}, int64_t{10}), cmovcc("ge", int64_t{11}, int64_t{8})),
      int64_t{110},
      int64_t{0},
      int64_t{11}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{3}
  );
  const auto a5 = xa_asm(
    xa_r5x_movd_mx(a4, int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{4}),
    add_ri(int64_t{2}, int64_t{4}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", int64_t{12}),
    jmp(int64_t{29})
  );
  const auto a6 = xa_r5x_movd_xm(
    xa_asm(a5, label(int64_t{13}), mov_rr(int64_t{0}, int64_t{1})),
    int64_t{0},
    int64_t{6},
    int64_t{-4}
  );
  const auto a7 = xa_r5x_movd_mx(
    xa_r5x_sse2(
      xa_r5x_movd_xm(xa_asm(a6, label(int64_t{14})), int64_t{1}, int64_t{6}, int64_t{0}),
      int64_t{252},
      int64_t{0},
      int64_t{1}
    ),
    int64_t{6},
    int64_t{0},
    int64_t{0}
  );
  const auto a8 = xa_asm(
    a7,
    add_ri(int64_t{6}, int64_t{4}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", int64_t{14}),
    jmp(int64_t{29})
  );
  const auto a9 = xa_r5x_movd_xm(
    xa_r5x_splat32(
      xa_asm(a8, label(int64_t{15}), mov_rr(int64_t{0}, int64_t{1})),
      int64_t{3},
      int64_t{9},
      int64_t{16843009}
    ),
    int64_t{0},
    int64_t{6},
    int64_t{-4}
  );
  const auto a10 = xa_r5x_movd_xm(
    xa_r5x_movd_xm(xa_asm(a9, label(int64_t{16})), int64_t{1}, int64_t{2}, int64_t{4}),
    int64_t{4},
    int64_t{6},
    int64_t{0}
  );
  const auto a11 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_asm(a10, movdqa_xx(int64_t{2}, int64_t{0})),
          int64_t{224},
          int64_t{2},
          int64_t{1}
        ),
        int64_t{239},
        int64_t{0},
        int64_t{1}
      ),
      int64_t{219},
      int64_t{0},
      int64_t{3}
    ),
    int64_t{248},
    int64_t{2},
    int64_t{0}
  );
  const auto a12 = xa_r5x_movd_mx(
    xa_r5x_sse2(
      xa_asm(a11, movdqa_xx(int64_t{0}, int64_t{2})),
      int64_t{252},
      int64_t{0},
      int64_t{4}
    ),
    int64_t{6},
    int64_t{0},
    int64_t{0}
  );
  return xa_asm(
    a12,
    add_ri(int64_t{6}, int64_t{4}),
    add_ri(int64_t{2}, int64_t{4}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", int64_t{16}),
    jmp(int64_t{29})
  );
}

/// Emit VP8L remaining serial modes 5, 6, 10 (exact floor ~pavgb(~a,~b)) and 12, 13 (exact ClampAddSubtract Full/Half).
// local
[[nodiscard]] AlVal xa_r5x_vp8l_ext_onto(auto acc) {
  const auto a0 = xa_r5x_movd_xm(
    xa_r5x_sse2(
      xa_asm(acc, label(int64_t{9}), mov_rr(int64_t{0}, int64_t{1})),
      int64_t{116},
      int64_t{7},
      int64_t{7}
    ),
    int64_t{0},
    int64_t{6},
    int64_t{-4}
  );
  const auto a1 = xa_r5x_movd_xm(
    xa_r5x_movd_xm(
      xa_r5x_movd_xm(xa_asm(a0, label(int64_t{10})), int64_t{1}, int64_t{2}, int64_t{8}),
      int64_t{2},
      int64_t{2},
      int64_t{4}
    ),
    int64_t{3},
    int64_t{6},
    int64_t{0}
  );
  const auto a2 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_r5x_sse2(
            xa_r5x_sse2(
              xa_r5x_sse2(a1, int64_t{239}, int64_t{0}, int64_t{7}),
              int64_t{239},
              int64_t{1},
              int64_t{7}
            ),
            int64_t{239},
            int64_t{2},
            int64_t{7}
          ),
          int64_t{224},
          int64_t{0},
          int64_t{1}
        ),
        int64_t{224},
        int64_t{0},
        int64_t{2}
      ),
      int64_t{239},
      int64_t{0},
      int64_t{7}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{3}
  );
  const auto a3 = xa_asm(
    xa_r5x_movd_mx(a2, int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{4}),
    add_ri(int64_t{2}, int64_t{4}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", int64_t{10}),
    jmp(int64_t{29})
  );
  const auto a4 = xa_r5x_movd_xm(
    xa_r5x_sse2(
      xa_asm(a3, label(int64_t{17}), mov_rr(int64_t{0}, int64_t{1})),
      int64_t{116},
      int64_t{7},
      int64_t{7}
    ),
    int64_t{0},
    int64_t{6},
    int64_t{-4}
  );
  const auto a5 = xa_r5x_movd_xm(
    xa_r5x_movd_xm(xa_asm(a4, label(int64_t{18})), int64_t{1}, int64_t{2}, int64_t{0}),
    int64_t{3},
    int64_t{6},
    int64_t{0}
  );
  const auto a6 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_r5x_sse2(a5, int64_t{239}, int64_t{0}, int64_t{7}),
          int64_t{239},
          int64_t{1},
          int64_t{7}
        ),
        int64_t{224},
        int64_t{0},
        int64_t{1}
      ),
      int64_t{239},
      int64_t{0},
      int64_t{7}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{3}
  );
  const auto a7 = xa_asm(
    xa_r5x_movd_mx(a6, int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{4}),
    add_ri(int64_t{2}, int64_t{4}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", int64_t{18}),
    jmp(int64_t{29})
  );
  const auto a8 = xa_r5x_movd_xm(
    xa_r5x_sse2(
      xa_asm(a7, label(int64_t{19}), mov_rr(int64_t{0}, int64_t{1})),
      int64_t{116},
      int64_t{7},
      int64_t{7}
    ),
    int64_t{0},
    int64_t{6},
    int64_t{-4}
  );
  const auto a9 = xa_r5x_movd_xm(
    xa_r5x_movd_xm(
      xa_r5x_movd_xm(
        xa_r5x_movd_xm(xa_asm(a8, label(int64_t{23})), int64_t{1}, int64_t{2}, int64_t{0}),
        int64_t{2},
        int64_t{2},
        int64_t{4}
      ),
      int64_t{4},
      int64_t{2},
      int64_t{8}
    ),
    int64_t{3},
    int64_t{6},
    int64_t{0}
  );
  const auto a10 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_r5x_sse2(
            xa_r5x_sse2(
              xa_r5x_sse2(
                xa_r5x_sse2(
                  xa_r5x_sse2(a9, int64_t{239}, int64_t{0}, int64_t{7}),
                  int64_t{239},
                  int64_t{1},
                  int64_t{7}
                ),
                int64_t{239},
                int64_t{2},
                int64_t{7}
              ),
              int64_t{239},
              int64_t{4},
              int64_t{7}
            ),
            int64_t{224},
            int64_t{0},
            int64_t{1}
          ),
          int64_t{224},
          int64_t{2},
          int64_t{4}
        ),
        int64_t{224},
        int64_t{0},
        int64_t{2}
      ),
      int64_t{239},
      int64_t{0},
      int64_t{7}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{3}
  );
  const auto a11 = xa_asm(
    xa_r5x_movd_mx(a10, int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{4}),
    add_ri(int64_t{2}, int64_t{4}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", int64_t{23}),
    jmp(int64_t{29})
  );
  const auto a12 = xa_r5x_movd_xm(
    xa_asm(
      a11,
      label(int64_t{24}),
      mov_rr(int64_t{0}, int64_t{1}),
      pxor_xx(int64_t{7}, int64_t{7})
    ),
    int64_t{0},
    int64_t{6},
    int64_t{-4}
  );
  const auto a13 = xa_r5x_movd_xm(
    xa_r5x_movd_xm(
      xa_r5x_movd_xm(xa_asm(a12, label(int64_t{25})), int64_t{1}, int64_t{2}, int64_t{0}),
      int64_t{2},
      int64_t{2},
      int64_t{4}
    ),
    int64_t{3},
    int64_t{6},
    int64_t{0}
  );
  const auto a14 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_r5x_sse2(
            xa_r5x_sse2(
              xa_r5x_sse2(a13, int64_t{96}, int64_t{0}, int64_t{7}),
              int64_t{96},
              int64_t{1},
              int64_t{7}
            ),
            int64_t{96},
            int64_t{2},
            int64_t{7}
          ),
          int64_t{253},
          int64_t{0},
          int64_t{2}
        ),
        int64_t{249},
        int64_t{0},
        int64_t{1}
      ),
      int64_t{103},
      int64_t{0},
      int64_t{0}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{3}
  );
  const auto a15 = xa_asm(
    xa_r5x_movd_mx(a14, int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{4}),
    add_ri(int64_t{2}, int64_t{4}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", int64_t{25}),
    jmp(int64_t{29})
  );
  const auto a16 = xa_r5x_movd_xm(
    xa_asm(
      a15,
      label(int64_t{26}),
      mov_rr(int64_t{0}, int64_t{1}),
      pxor_xx(int64_t{7}, int64_t{7})
    ),
    int64_t{0},
    int64_t{6},
    int64_t{-4}
  );
  const auto a17 = xa_r5x_movd_xm(
    xa_r5x_movd_xm(
      xa_r5x_movd_xm(xa_asm(a16, label(int64_t{27})), int64_t{1}, int64_t{2}, int64_t{0}),
      int64_t{2},
      int64_t{2},
      int64_t{4}
    ),
    int64_t{3},
    int64_t{6},
    int64_t{0}
  );
  const auto a18 = xa_r5x_sse_imm(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_r5x_sse2(a17, int64_t{96}, int64_t{0}, int64_t{7}),
          int64_t{96},
          int64_t{1},
          int64_t{7}
        ),
        int64_t{96},
        int64_t{2},
        int64_t{7}
      ),
      int64_t{253},
      int64_t{0},
      int64_t{2}
    ),
    int64_t{113},
    int64_t{2},
    int64_t{0},
    int64_t{1}
  );
  const auto a19 = xa_r5x_sse_imm(
    xa_asm(
      xa_r5x_sse2(
        xa_asm(a18, movdqa_xx(int64_t{4}, int64_t{0})),
        int64_t{249},
        int64_t{4},
        int64_t{1}
      ),
      movdqa_xx(int64_t{5}, int64_t{4})
    ),
    int64_t{113},
    int64_t{2},
    int64_t{5},
    int64_t{15}
  );
  const auto a20 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse_imm(
          xa_r5x_sse2(a19, int64_t{253}, int64_t{4}, int64_t{5}),
          int64_t{113},
          int64_t{4},
          int64_t{4},
          int64_t{1}
        ),
        int64_t{253},
        int64_t{0},
        int64_t{4}
      ),
      int64_t{103},
      int64_t{0},
      int64_t{0}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{3}
  );
  return xa_asm(
    xa_r5x_movd_mx(a20, int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{4}),
    add_ri(int64_t{2}, int64_t{4}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", int64_t{27}),
    jmp(int64_t{29})
  );
}

/// Splat signed byte [rdx + disp] into even 16-bit lanes of xmm (odd 16-bit lanes = 0).
// local
[[nodiscard]] AlVal xa_r5x_splat_s8e(auto acc, auto xmm, auto disp) {
  return xa_asm(
    xa_r5x_sse2(
      xa_asm(
        acc,
        movzx_rm8(int64_t{0}, int64_t{2}, disp),
        shl_ri(int64_t{0}, int64_t{56}),
        sar_ri(int64_t{0}, int64_t{56}),
        and_ri(int64_t{0}, int64_t{65535})
      ),
      int64_t{110},
      xmm,
      int64_t{0}
    ),
    pshufd_xxi(xmm, xmm, int64_t{0})
  );
}

/// Emit VP8L op 14 (Cross-Color Transform): AVX2 8px/iter or SSE2 4px/iter on LE 0xAARRGGBB i32-vec.
// local
[[nodiscard]] AlVal xa_r5x_vp8l_cc_onto(auto acc) {
  const auto a0 = xa_r5x_splat32(
    xa_r5x_splat32(
      xa_r5x_splat_s8e(
        xa_r5x_splat_s8e(
          xa_r5x_splat_s8e(
            xa_asm(acc, label("Lr5v_cc"), cmp_ri(int64_t{1}, int64_t{4}), jcc("b", int64_t{28})),
            int64_t{3},
            int64_t{0}
          ),
          int64_t{4},
          int64_t{1}
        ),
        int64_t{5},
        int64_t{2}
      ),
      int64_t{6},
      int64_t{0},
      int64_t{16711680}
    ),
    int64_t{7},
    int64_t{0},
    int64_t{255}
  );
  const auto a1 = xa_asm(
    a0,
    cmp_ri(int64_t{8}, int64_t{2}),
    jcc("ne", "Lr5v_cc_sse"),
    cmp_ri(int64_t{1}, int64_t{8}),
    jcc("b", "Lr5v_cc_sse"),
    mov_rr(int64_t{9}, int64_t{1}),
    and_ri(int64_t{9}, int64_t{-8}),
    mov_rr(int64_t{0}, int64_t{9})
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            a1,
            int64_t{3},
            int64_t{0},
            int64_t{1},
            int64_t{3},
            int64_t{56},
            int64_t{3},
            int64_t{3},
            int64_t{1}
          ),
          int64_t{3},
          int64_t{0},
          int64_t{1},
          int64_t{4},
          int64_t{56},
          int64_t{4},
          int64_t{4},
          int64_t{1}
        ),
        int64_t{3},
        int64_t{0},
        int64_t{1},
        int64_t{5},
        int64_t{56},
        int64_t{5},
        int64_t{5},
        int64_t{1}
      ),
      int64_t{3},
      int64_t{0},
      int64_t{1},
      int64_t{6},
      int64_t{56},
      int64_t{6},
      int64_t{6},
      int64_t{1}
    ),
    int64_t{3},
    int64_t{0},
    int64_t{1},
    int64_t{7},
    int64_t{56},
    int64_t{7},
    int64_t{7},
    int64_t{1}
  );
  const auto a3 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_asm(a2, label("Lr5v_cc_avx"), vmovdqu_ym(int64_t{0}, int64_t{6}, int64_t{0})),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{1},
              int64_t{113},
              int64_t{4},
              int64_t{0},
              int64_t{8}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{1},
            int64_t{213},
            int64_t{2},
            int64_t{3},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{2},
          int64_t{113},
          int64_t{4},
          int64_t{2},
          int64_t{5}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{114},
        int64_t{6},
        int64_t{2},
        int64_t{16}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{219},
      int64_t{2},
      int64_t{6},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{252},
    int64_t{0},
    int64_t{2},
    int64_t{-1}
  );
  const auto a4 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  xa_r5x_vex(
                    xa_r5x_vex(
                      a3,
                      int64_t{1},
                      int64_t{0},
                      int64_t{1},
                      int64_t{1},
                      int64_t{213},
                      int64_t{1},
                      int64_t{4},
                      int64_t{-1}
                    ),
                    int64_t{1},
                    int64_t{0},
                    int64_t{1},
                    int64_t{1},
                    int64_t{113},
                    int64_t{4},
                    int64_t{1},
                    int64_t{5}
                  ),
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  int64_t{2},
                  int64_t{113},
                  int64_t{6},
                  int64_t{0},
                  int64_t{8}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{2},
                int64_t{113},
                int64_t{4},
                int64_t{2},
                int64_t{8}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{2},
              int64_t{114},
              int64_t{2},
              int64_t{2},
              int64_t{16}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{2},
            int64_t{213},
            int64_t{2},
            int64_t{5},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{2},
          int64_t{113},
          int64_t{4},
          int64_t{2},
          int64_t{5}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{253},
        int64_t{1},
        int64_t{2},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{219},
      int64_t{1},
      int64_t{7},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{252},
    int64_t{0},
    int64_t{1},
    int64_t{-1}
  );
  const auto a5 = xa_asm(
    a4,
    vmovdqu_my(int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{32}),
    sub_ri(int64_t{9}, int64_t{8}),
    jcc("ne", "Lr5v_cc_avx"),
    vzeroupper(),
    jmp(int64_t{29}),
    label("Lr5v_cc_sse"),
    mov_rr(int64_t{9}, int64_t{1}),
    and_ri(int64_t{9}, int64_t{-4}),
    mov_rr(int64_t{0}, int64_t{9}),
    label("Lr5v_cc_slp"),
    movdqu_xm(int64_t{0}, int64_t{6}, int64_t{0}),
    movdqa_xx(int64_t{1}, int64_t{0})
  );
  const auto a6 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse_imm(
        xa_r5x_sse_imm(
          xa_r5x_sse2(
            xa_asm(
              xa_r5x_sse_imm(a5, int64_t{113}, int64_t{4}, int64_t{1}, int64_t{8}),
              movdqa_xx(int64_t{2}, int64_t{1})
            ),
            int64_t{213},
            int64_t{2},
            int64_t{3}
          ),
          int64_t{113},
          int64_t{4},
          int64_t{2},
          int64_t{5}
        ),
        int64_t{114},
        int64_t{6},
        int64_t{2},
        int64_t{16}
      ),
      int64_t{219},
      int64_t{2},
      int64_t{6}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{2}
  );
  const auto a7 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse_imm(
          xa_r5x_sse2(
            xa_r5x_sse_imm(
              xa_r5x_sse_imm(
                xa_r5x_sse_imm(
                  xa_asm(
                    xa_r5x_sse_imm(
                      xa_r5x_sse2(a6, int64_t{213}, int64_t{1}, int64_t{4}),
                      int64_t{113},
                      int64_t{4},
                      int64_t{1},
                      int64_t{5}
                    ),
                    movdqa_xx(int64_t{2}, int64_t{0})
                  ),
                  int64_t{113},
                  int64_t{6},
                  int64_t{2},
                  int64_t{8}
                ),
                int64_t{113},
                int64_t{4},
                int64_t{2},
                int64_t{8}
              ),
              int64_t{114},
              int64_t{2},
              int64_t{2},
              int64_t{16}
            ),
            int64_t{213},
            int64_t{2},
            int64_t{5}
          ),
          int64_t{113},
          int64_t{4},
          int64_t{2},
          int64_t{5}
        ),
        int64_t{253},
        int64_t{1},
        int64_t{2}
      ),
      int64_t{219},
      int64_t{1},
      int64_t{7}
    ),
    int64_t{252},
    int64_t{0},
    int64_t{1}
  );
  return xa_asm(
    a7,
    movdqu_mx(int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{16}),
    sub_ri(int64_t{9}, int64_t{4}),
    jcc("ne", "Lr5v_cc_slp"),
    jmp(int64_t{29})
  );
}

/// Emit `rt_r5_vp8l_xform_hw(rdi=opm, rsi=dp, rdx=pp, rcx=px) -> rax=done`.
// local
[[nodiscard]] AlVal xa_r5x_vp8l_xform_ir() {
  const auto a0 = xa_asm(
    nullptr,
    label("rt_r5_vp8l_xform_hw"),
    sub_ri(int64_t{4}, int64_t{24}),
    mov_rr(int64_t{8}, int64_t{7}),
    shr_ri(int64_t{8}, int64_t{8}),
    and_ri(int64_t{7}, int64_t{255}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", int64_t{1}),
    cmp_ri(int64_t{7}, int64_t{14}),
    jcc("e", "Lr5v_cc"),
    cmp_ri(int64_t{7}, int64_t{11}),
    jcc("e", int64_t{11}),
    cmp_ri(int64_t{7}, int64_t{1}),
    jcc("e", int64_t{13}),
    cmp_ri(int64_t{7}, int64_t{7}),
    jcc("e", int64_t{15}),
    cmp_ri(int64_t{7}, int64_t{5}),
    jcc("e", int64_t{9}),
    cmp_ri(int64_t{7}, int64_t{6}),
    jcc("e", int64_t{17}),
    cmp_ri(int64_t{7}, int64_t{10}),
    jcc("e", int64_t{19}),
    cmp_ri(int64_t{7}, int64_t{12}),
    jcc("e", int64_t{24}),
    cmp_ri(int64_t{7}, int64_t{13}),
    jcc("e", int64_t{26}),
    cmp_ri(int64_t{7}, int64_t{2}),
    jcc("e", int64_t{20}),
    cmp_ri(int64_t{7}, int64_t{3}),
    jcc("e", int64_t{21}),
    cmp_ri(int64_t{7}, int64_t{4}),
    jcc("e", int64_t{5}),
    cmp_ri(int64_t{7}, int64_t{8}),
    jcc("e", int64_t{7}),
    cmp_ri(int64_t{7}, int64_t{9}),
    jcc("e", int64_t{22}),
    jmp(int64_t{28}),
    label(int64_t{20}),
    add_ri(int64_t{2}, int64_t{4}),
    jmp(int64_t{5}),
    label(int64_t{21}),
    add_ri(int64_t{2}, int64_t{8}),
    jmp(int64_t{5}),
    label(int64_t{22}),
    add_ri(int64_t{2}, int64_t{4}),
    jmp(int64_t{7})
  );
  const auto a1 = xa_r5x_vp8l_cc_onto(xa_r5x_vp8l_ext_onto(xa_r5x_vp8l_serial_onto(xa_r5x_vp8l_vec_onto(xa_r5x_vp8l_green_onto(a0)))));
  return al_reverse(xa_asm(
    a1,
    label(int64_t{28}),
    xor_rr(int64_t{0}, int64_t{0}),
    label(int64_t{29}),
    add_ri(int64_t{4}, int64_t{24}),
    ret()
  ));
}

/// Transpose 8x8 i16 in memory [rsp + src_off .. +127] into [rsp + dst_off .. +127] (clobbers xmm0..xmm15).
/// Loads rows 0..7 -> xmm0..7, runs 3-stage punpck{l,h}{wd,dq,qdq}, stores cols 0..7.
// local
[[nodiscard]] AlVal xa_r5x_tr8x8_i16(auto acc, auto src_off, auto dst_off) {
  const auto a0 = xa_asm(
    acc,
    movdqu_xm(int64_t{0}, int64_t{4}, src_off),
    movdqu_xm(int64_t{1}, int64_t{4}, (src_off + int64_t{16})),
    movdqu_xm(int64_t{2}, int64_t{4}, (src_off + int64_t{32})),
    movdqu_xm(int64_t{3}, int64_t{4}, (src_off + int64_t{48})),
    movdqu_xm(int64_t{4}, int64_t{4}, (src_off + int64_t{64})),
    movdqu_xm(int64_t{5}, int64_t{4}, (src_off + int64_t{80})),
    movdqu_xm(int64_t{6}, int64_t{4}, (src_off + int64_t{96})),
    movdqu_xm(int64_t{7}, int64_t{4}, (src_off + int64_t{112})),
    movdqa_xx(int64_t{8}, int64_t{0}),
    movdqa_xx(int64_t{9}, int64_t{2}),
    movdqa_xx(int64_t{10}, int64_t{4}),
    movdqa_xx(int64_t{11}, int64_t{6})
  );
  const auto a1 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_r5x_sse2(
            xa_r5x_sse2(
              xa_r5x_sse2(
                xa_r5x_sse2(a0, int64_t{97}, int64_t{0}, int64_t{1}),
                int64_t{105},
                int64_t{8},
                int64_t{1}
              ),
              int64_t{97},
              int64_t{2},
              int64_t{3}
            ),
            int64_t{105},
            int64_t{9},
            int64_t{3}
          ),
          int64_t{97},
          int64_t{4},
          int64_t{5}
        ),
        int64_t{105},
        int64_t{10},
        int64_t{5}
      ),
      int64_t{97},
      int64_t{6},
      int64_t{7}
    ),
    int64_t{105},
    int64_t{11},
    int64_t{7}
  );
  const auto a2 = xa_asm(
    a1,
    movdqa_xx(int64_t{1}, int64_t{0}),
    movdqa_xx(int64_t{3}, int64_t{0}),
    movdqa_xx(int64_t{5}, int64_t{8}),
    movdqa_xx(int64_t{7}, int64_t{8}),
    movdqa_xx(int64_t{12}, int64_t{4}),
    movdqa_xx(int64_t{13}, int64_t{4}),
    movdqa_xx(int64_t{14}, int64_t{10}),
    movdqa_xx(int64_t{15}, int64_t{10})
  );
  const auto a3 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_r5x_sse2(
            xa_r5x_sse2(
              xa_r5x_sse2(
                xa_r5x_sse2(a2, int64_t{98}, int64_t{1}, int64_t{2}),
                int64_t{106},
                int64_t{3},
                int64_t{2}
              ),
              int64_t{98},
              int64_t{5},
              int64_t{9}
            ),
            int64_t{106},
            int64_t{7},
            int64_t{9}
          ),
          int64_t{98},
          int64_t{12},
          int64_t{6}
        ),
        int64_t{106},
        int64_t{13},
        int64_t{6}
      ),
      int64_t{98},
      int64_t{14},
      int64_t{11}
    ),
    int64_t{106},
    int64_t{15},
    int64_t{11}
  );
  const auto a4 = xa_asm(
    a3,
    movdqa_xx(int64_t{0}, int64_t{1}),
    movdqa_xx(int64_t{2}, int64_t{1}),
    movdqa_xx(int64_t{4}, int64_t{3}),
    movdqa_xx(int64_t{6}, int64_t{3}),
    movdqa_xx(int64_t{8}, int64_t{5}),
    movdqa_xx(int64_t{9}, int64_t{5}),
    movdqa_xx(int64_t{10}, int64_t{7}),
    movdqa_xx(int64_t{11}, int64_t{7})
  );
  const auto a5 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_r5x_sse2(
            xa_r5x_sse2(
              xa_r5x_sse2(
                xa_r5x_sse2(a4, int64_t{108}, int64_t{0}, int64_t{12}),
                int64_t{109},
                int64_t{2},
                int64_t{12}
              ),
              int64_t{108},
              int64_t{4},
              int64_t{13}
            ),
            int64_t{109},
            int64_t{6},
            int64_t{13}
          ),
          int64_t{108},
          int64_t{8},
          int64_t{14}
        ),
        int64_t{109},
        int64_t{9},
        int64_t{14}
      ),
      int64_t{108},
      int64_t{10},
      int64_t{15}
    ),
    int64_t{109},
    int64_t{11},
    int64_t{15}
  );
  return xa_asm(
    a5,
    movdqu_mx(int64_t{4}, dst_off, int64_t{0}),
    movdqu_mx(int64_t{4}, (dst_off + int64_t{16}), int64_t{2}),
    movdqu_mx(int64_t{4}, (dst_off + int64_t{32}), int64_t{4}),
    movdqu_mx(int64_t{4}, (dst_off + int64_t{48}), int64_t{6}),
    movdqu_mx(int64_t{4}, (dst_off + int64_t{64}), int64_t{8}),
    movdqu_mx(int64_t{4}, (dst_off + int64_t{80}), int64_t{9}),
    movdqu_mx(int64_t{4}, (dst_off + int64_t{96}), int64_t{10}),
    movdqu_mx(int64_t{4}, (dst_off + int64_t{112}), int64_t{11})
  );
}

/// Pack two signed 16-bit constants (a, b) into one 32-bit word for pmaddwd splat.
// local
[[nodiscard]] AlVal xa_r5x_p16(auto a, auto b) {
  return (al_mod((a + int64_t{65536}), int64_t{65536}) + (al_mod((b + int64_t{65536}), int64_t{65536}) * int64_t{65536}));
}

/// Compute one 4-col pmaddwd pair: dst = pmaddwd(pA, splat(cA)) + pmaddwd(pB, splat(cB)) (uses xmm14, xmm15).
// local
[[nodiscard]] AlVal xa_r5x_dot4(auto acc, auto dst, auto pa, auto ca, auto pb, auto cb) {
  const auto a0 = xa_r5x_splat32(acc, int64_t{14}, int64_t{0}, ca);
  const auto a1 = xa_r5x_sse2(a0, int64_t{245}, int64_t{14}, pa);
  const auto a2 = xa_r5x_splat32(a1, int64_t{15}, int64_t{0}, cb);
  const auto a3 = xa_r5x_sse2(a2, int64_t{245}, int64_t{15}, pb);
  return xa_r5x_sse2(xa_asm(a3, movdqa_xx(dst, int64_t{14})), int64_t{254}, dst, int64_t{15});
}

/// Emit one 4-column IDCT 1D core (Pass 1 when pass2-p=nil, Pass 2 when pass2-p=t) on 4 cols (lo or hi).
/// Reads 8 rows from [rsp + in-off + r*16]; writes 8 rows of 4 i32s to [rsp + out-off + r*32 + half*16].
/// ZERO 16-bit pre-adds: every pmaddwd uses raw i16 inputs (provably overflow-free for |c|<=1024 and |w_r|<=30607).
// local
[[nodiscard]] AlVal xa_r5x_idct_4col(auto acc, auto in_off, auto out_off, auto hi_p, auto bias, auto shift) {
  const auto upk = (al_truthy(hi_p) ? int64_t{105} : int64_t{97});
  const auto hoff = (al_truthy(hi_p) ? int64_t{16} : int64_t{0});
  const auto a0 = xa_asm(
    acc,
    movdqu_xm(int64_t{0}, int64_t{4}, in_off),
    movdqu_xm(int64_t{4}, int64_t{4}, (in_off + int64_t{64})),
    movdqu_xm(int64_t{1}, int64_t{4}, (in_off + int64_t{32})),
    movdqu_xm(int64_t{5}, int64_t{4}, (in_off + int64_t{96})),
    movdqu_xm(int64_t{2}, int64_t{4}, (in_off + int64_t{112})),
    movdqu_xm(int64_t{6}, int64_t{4}, (in_off + int64_t{80})),
    movdqu_xm(int64_t{3}, int64_t{4}, (in_off + int64_t{48})),
    movdqu_xm(int64_t{7}, int64_t{4}, (in_off + int64_t{16}))
  );
  const auto a1 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(xa_r5x_sse2(a0, upk, int64_t{0}, int64_t{4}), upk, int64_t{1}, int64_t{5}),
      upk,
      int64_t{2},
      int64_t{6}
    ),
    upk,
    int64_t{3},
    int64_t{7}
  );
  const auto a2 = xa_r5x_sse2(
    xa_r5x_splat32(a1, int64_t{4}, int64_t{0}, xa_r5x_p16(int64_t{8192}, int64_t{8192})),
    int64_t{245},
    int64_t{4},
    int64_t{0}
  );
  const auto a3 = xa_r5x_sse2(
    xa_r5x_splat32(a2, int64_t{5}, int64_t{0}, xa_r5x_p16(int64_t{8192}, int64_t{-8192})),
    int64_t{245},
    int64_t{5},
    int64_t{0}
  );
  const auto a4 = xa_r5x_sse2(
    xa_r5x_splat32(a3, int64_t{6}, int64_t{0}, xa_r5x_p16(int64_t{4433}, int64_t{-10704})),
    int64_t{245},
    int64_t{6},
    int64_t{1}
  );
  const auto a5 = xa_r5x_sse2(
    xa_r5x_splat32(a4, int64_t{7}, int64_t{0}, xa_r5x_p16(int64_t{10703}, int64_t{4433})),
    int64_t{245},
    int64_t{7},
    int64_t{1}
  );
  const auto a6 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_asm(
            a5,
            movdqa_xx(int64_t{8}, int64_t{4}),
            movdqa_xx(int64_t{9}, int64_t{4}),
            movdqa_xx(int64_t{10}, int64_t{5}),
            movdqa_xx(int64_t{11}, int64_t{5})
          ),
          int64_t{254},
          int64_t{8},
          int64_t{7}
        ),
        int64_t{250},
        int64_t{9},
        int64_t{7}
      ),
      int64_t{254},
      int64_t{10},
      int64_t{6}
    ),
    int64_t{250},
    int64_t{11},
    int64_t{6}
  );
  const auto a7 = xa_r5x_dot4(
    a6,
    int64_t{4},
    int64_t{2},
    xa_r5x_p16(int64_t{-11363}, int64_t{9633}),
    int64_t{3},
    xa_r5x_p16(int64_t{-6436}, int64_t{2260})
  );
  const auto a8 = xa_r5x_dot4(
    a7,
    int64_t{5},
    int64_t{2},
    xa_r5x_p16(int64_t{9633}, int64_t{2261}),
    int64_t{3},
    xa_r5x_p16(int64_t{-11362}, int64_t{6437})
  );
  const auto a9 = xa_r5x_dot4(
    a8,
    int64_t{6},
    int64_t{2},
    xa_r5x_p16(int64_t{-6436}, int64_t{-11362}),
    int64_t{3},
    xa_r5x_p16(int64_t{-2259}, int64_t{9633})
  );
  const auto a10 = xa_r5x_dot4(
    a9,
    int64_t{7},
    int64_t{2},
    xa_r5x_p16(int64_t{2260}, int64_t{6437}),
    int64_t{3},
    xa_r5x_p16(int64_t{9633}, int64_t{11363})
  );
  const auto a11 = xa_r5x_splat32(a10, int64_t{12}, int64_t{0}, bias);
  const auto a12 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(a11, int64_t{254}, int64_t{8}, int64_t{12}),
        int64_t{254},
        int64_t{9},
        int64_t{12}
      ),
      int64_t{254},
      int64_t{10},
      int64_t{12}
    ),
    int64_t{254},
    int64_t{11},
    int64_t{12}
  );
  const auto a13 = xa_asm(
    a12,
    movdqa_xx(int64_t{0}, int64_t{8}),
    movdqa_xx(int64_t{1}, int64_t{8}),
    movdqa_xx(int64_t{2}, int64_t{10}),
    movdqa_xx(int64_t{3}, int64_t{10})
  );
  const auto a14 = xa_r5x_sse_imm(
    xa_r5x_sse_imm(
      xa_r5x_sse_imm(
        xa_r5x_sse_imm(
          xa_r5x_sse2(
            xa_r5x_sse2(
              xa_r5x_sse2(
                xa_r5x_sse2(a13, int64_t{254}, int64_t{0}, int64_t{7}),
                int64_t{250},
                int64_t{1},
                int64_t{7}
              ),
              int64_t{254},
              int64_t{2},
              int64_t{6}
            ),
            int64_t{250},
            int64_t{3},
            int64_t{6}
          ),
          int64_t{114},
          int64_t{4},
          int64_t{0},
          shift
        ),
        int64_t{114},
        int64_t{4},
        int64_t{1},
        shift
      ),
      int64_t{114},
      int64_t{4},
      int64_t{2},
      shift
    ),
    int64_t{114},
    int64_t{4},
    int64_t{3},
    shift
  );
  const auto a15 = xa_asm(
    a14,
    movdqu_mx(int64_t{4}, (out_off + hoff), int64_t{0}),
    movdqu_mx(int64_t{4}, (out_off + int64_t{224} + hoff), int64_t{1}),
    movdqu_mx(int64_t{4}, (out_off + int64_t{32} + hoff), int64_t{2}),
    movdqu_mx(int64_t{4}, (out_off + int64_t{192} + hoff), int64_t{3}),
    movdqa_xx(int64_t{0}, int64_t{11}),
    movdqa_xx(int64_t{1}, int64_t{11}),
    movdqa_xx(int64_t{2}, int64_t{9}),
    movdqa_xx(int64_t{3}, int64_t{9})
  );
  const auto a16 = xa_r5x_sse_imm(
    xa_r5x_sse_imm(
      xa_r5x_sse_imm(
        xa_r5x_sse_imm(
          xa_r5x_sse2(
            xa_r5x_sse2(
              xa_r5x_sse2(
                xa_r5x_sse2(a15, int64_t{254}, int64_t{0}, int64_t{5}),
                int64_t{250},
                int64_t{1},
                int64_t{5}
              ),
              int64_t{254},
              int64_t{2},
              int64_t{4}
            ),
            int64_t{250},
            int64_t{3},
            int64_t{4}
          ),
          int64_t{114},
          int64_t{4},
          int64_t{0},
          shift
        ),
        int64_t{114},
        int64_t{4},
        int64_t{1},
        shift
      ),
      int64_t{114},
      int64_t{4},
      int64_t{2},
      shift
    ),
    int64_t{114},
    int64_t{4},
    int64_t{3},
    shift
  );
  return xa_asm(
    a16,
    movdqu_mx(int64_t{4}, (out_off + int64_t{64} + hoff), int64_t{0}),
    movdqu_mx(int64_t{4}, (out_off + int64_t{160} + hoff), int64_t{1}),
    movdqu_mx(int64_t{4}, (out_off + int64_t{96} + hoff), int64_t{2}),
    movdqu_mx(int64_t{4}, (out_off + int64_t{128} + hoff), int64_t{3})
  );
}

/// Pack 8 rows of 8 i32s at [rsp + src-off] into 8 rows of 8 i16s at [rsp + dst-off] via packssdw.
// local
[[nodiscard]] AlVal xa_r5x_pack_i32_i16(auto acc, auto src_off, auto dst_off, auto r) {
  if (r >= int64_t{8}) {
    return acc;
  } else {
    const auto so = (src_off + (r * int64_t{32}));
    const auto do_ = (dst_off + (r * int64_t{16}));
    const auto a0 = xa_asm(
      acc,
      movdqu_xm(int64_t{0}, int64_t{4}, so),
      movdqu_xm(int64_t{1}, int64_t{4}, (so + int64_t{16}))
    );
    return xa_r5x_pack_i32_i16(
      xa_asm(
        xa_r5x_sse2(a0, int64_t{107}, int64_t{0}, int64_t{1}),
        movdqu_mx(int64_t{4}, do_, int64_t{0})
      ),
      src_off,
      dst_off,
      (r + int64_t{1})
    );
  }
}

/// Broadcast 32-bit immediate into all 8 i32 lanes of `ymm` using scratch GPR `tmp`.
// local
[[nodiscard]] AlVal xa_r5x_vsplat32(auto acc, auto ymm, auto tmp, auto imm) {
  const auto a0 = xa_asm(acc, mov_ri(tmp, imm));
  const auto a1 = xa_r5x_vex(
    a0,
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{110},
    ymm,
    tmp,
    int64_t{-1}
  );
  return xa_r5x_vex(
    a1,
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{88},
    ymm,
    ymm,
    int64_t{-1}
  );
}

/// Pack two 8x i16 rows (xmm `a`, xmm `b`) into 8 interleaved (a_k, b_k) pairs in `ymm dst` (clobbers xmm `tmp`).
// local
[[nodiscard]] AlVal xa_r5x_vpair8(auto acc, auto dst, auto a, auto b, auto tmp) {
  const auto a0 = xa_r5x_vex(acc, int64_t{1}, int64_t{0}, int64_t{0}, a, int64_t{97}, tmp, b, int64_t{-1});
  const auto a1 = xa_r5x_vex(a0, int64_t{1}, int64_t{0}, int64_t{0}, a, int64_t{105}, dst, b, int64_t{-1});
  return xa_r5x_vex(
    a1,
    int64_t{3},
    int64_t{0},
    int64_t{1},
    tmp,
    int64_t{56},
    dst,
    dst,
    int64_t{1}
  );
}

/// Compute 8-column AVX2 pmaddwd pair: ymm `dst` = vpmaddwd(pA, cA) + vpmaddwd(pB, cB) (clobbers ymm14, ymm15, rax).
// local
[[nodiscard]] AlVal xa_r5x_vdot8(auto acc, auto dst, auto pa, auto ca, auto pb, auto cb) {
  const auto a0 = xa_r5x_vex(
    xa_r5x_vsplat32(acc, int64_t{14}, int64_t{0}, ca),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    pa,
    int64_t{245},
    int64_t{14},
    int64_t{14},
    int64_t{-1}
  );
  const auto a1 = xa_r5x_vex(
    xa_r5x_vsplat32(a0, int64_t{15}, int64_t{0}, cb),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    pb,
    int64_t{245},
    int64_t{15},
    int64_t{15},
    int64_t{-1}
  );
  return xa_r5x_vex(
    a1,
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{14},
    int64_t{254},
    dst,
    int64_t{15},
    int64_t{-1}
  );
}

/// Emit 8-column AVX2 IDCT 1D core (all 8 columns simultaneously in ymm; executes vzeroupper before returning).
// local
[[nodiscard]] AlVal xa_r5x_idct_8col_avx(auto acc, auto in_off, auto out_off, auto bias, auto shift) {
  const auto a0 = xa_asm(
    acc,
    movdqu_xm(int64_t{0}, int64_t{4}, in_off),
    movdqu_xm(int64_t{4}, int64_t{4}, (in_off + int64_t{64})),
    movdqu_xm(int64_t{1}, int64_t{4}, (in_off + int64_t{32})),
    movdqu_xm(int64_t{5}, int64_t{4}, (in_off + int64_t{96})),
    movdqu_xm(int64_t{2}, int64_t{4}, (in_off + int64_t{112})),
    movdqu_xm(int64_t{6}, int64_t{4}, (in_off + int64_t{80})),
    movdqu_xm(int64_t{3}, int64_t{4}, (in_off + int64_t{48})),
    movdqu_xm(int64_t{7}, int64_t{4}, (in_off + int64_t{16}))
  );
  const auto a1 = xa_r5x_vpair8(
    xa_r5x_vpair8(
      xa_r5x_vpair8(
        xa_r5x_vpair8(a0, int64_t{0}, int64_t{0}, int64_t{4}, int64_t{15}),
        int64_t{1},
        int64_t{1},
        int64_t{5},
        int64_t{15}
      ),
      int64_t{2},
      int64_t{2},
      int64_t{6},
      int64_t{15}
    ),
    int64_t{3},
    int64_t{3},
    int64_t{7},
    int64_t{15}
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vsplat32(a1, int64_t{4}, int64_t{0}, xa_r5x_p16(int64_t{8192}, int64_t{8192})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{245},
    int64_t{4},
    int64_t{4},
    int64_t{-1}
  );
  const auto a3 = xa_r5x_vex(
    xa_r5x_vsplat32(a2, int64_t{5}, int64_t{0}, xa_r5x_p16(int64_t{8192}, int64_t{-8192})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{245},
    int64_t{5},
    int64_t{5},
    int64_t{-1}
  );
  const auto a4 = xa_r5x_vex(
    xa_r5x_vsplat32(a3, int64_t{6}, int64_t{0}, xa_r5x_p16(int64_t{4433}, int64_t{-10704})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{245},
    int64_t{6},
    int64_t{6},
    int64_t{-1}
  );
  const auto a5 = xa_r5x_vex(
    xa_r5x_vsplat32(a4, int64_t{7}, int64_t{0}, xa_r5x_p16(int64_t{10703}, int64_t{4433})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{245},
    int64_t{7},
    int64_t{7},
    int64_t{-1}
  );
  const auto a6 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a5,
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{4},
          int64_t{254},
          int64_t{8},
          int64_t{7},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{4},
        int64_t{250},
        int64_t{9},
        int64_t{7},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{254},
      int64_t{10},
      int64_t{6},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{250},
    int64_t{11},
    int64_t{6},
    int64_t{-1}
  );
  const auto a7 = xa_r5x_vdot8(
    a6,
    int64_t{4},
    int64_t{2},
    xa_r5x_p16(int64_t{-11363}, int64_t{9633}),
    int64_t{3},
    xa_r5x_p16(int64_t{-6436}, int64_t{2260})
  );
  const auto a8 = xa_r5x_vdot8(
    a7,
    int64_t{5},
    int64_t{2},
    xa_r5x_p16(int64_t{9633}, int64_t{2261}),
    int64_t{3},
    xa_r5x_p16(int64_t{-11362}, int64_t{6437})
  );
  const auto a9 = xa_r5x_vdot8(
    a8,
    int64_t{6},
    int64_t{2},
    xa_r5x_p16(int64_t{-6436}, int64_t{-11362}),
    int64_t{3},
    xa_r5x_p16(int64_t{-2259}, int64_t{9633})
  );
  const auto a10 = xa_r5x_vdot8(
    a9,
    int64_t{7},
    int64_t{2},
    xa_r5x_p16(int64_t{2260}, int64_t{6437}),
    int64_t{3},
    xa_r5x_p16(int64_t{9633}, int64_t{11363})
  );
  const auto a11 = xa_r5x_vsplat32(a10, int64_t{12}, int64_t{0}, bias);
  const auto a12 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a11,
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{8},
          int64_t{254},
          int64_t{8},
          int64_t{12},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{9},
        int64_t{254},
        int64_t{9},
        int64_t{12},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{10},
      int64_t{254},
      int64_t{10},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{11},
    int64_t{254},
    int64_t{11},
    int64_t{12},
    int64_t{-1}
  );
  const auto a13 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a12,
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  int64_t{8},
                  int64_t{254},
                  int64_t{0},
                  int64_t{7},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{8},
                int64_t{250},
                int64_t{1},
                int64_t{7},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{10},
              int64_t{254},
              int64_t{2},
              int64_t{6},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{10},
            int64_t{250},
            int64_t{3},
            int64_t{6},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{114},
          int64_t{4},
          int64_t{0},
          shift
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{114},
        int64_t{4},
        int64_t{1},
        shift
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{114},
      int64_t{4},
      int64_t{2},
      shift
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{114},
    int64_t{4},
    int64_t{3},
    shift
  );
  const auto a14 = xa_asm(
    a13,
    vmovdqu_my(int64_t{4}, out_off, int64_t{0}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{224}), int64_t{1}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{32}), int64_t{2}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{192}), int64_t{3})
  );
  const auto a15 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a14,
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  int64_t{11},
                  int64_t{254},
                  int64_t{0},
                  int64_t{5},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{11},
                int64_t{250},
                int64_t{1},
                int64_t{5},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{9},
              int64_t{254},
              int64_t{2},
              int64_t{4},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{9},
            int64_t{250},
            int64_t{3},
            int64_t{4},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{114},
          int64_t{4},
          int64_t{0},
          shift
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{114},
        int64_t{4},
        int64_t{1},
        shift
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{114},
      int64_t{4},
      int64_t{2},
      shift
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{114},
    int64_t{4},
    int64_t{3},
    shift
  );
  return xa_asm(
    a15,
    vmovdqu_my(int64_t{4}, (out_off + int64_t{64}), int64_t{0}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{160}), int64_t{1}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{96}), int64_t{2}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{128}), int64_t{3}),
    vzeroupper()
  );
}

/// Emit `rt_r5_idct8x8_hw(rdi=dp, rsi=stride4, rdx=cp, rcx=mode) -> rax=1` (or `rax=0` if any |c| > 1023).
/// Stack layout (408B = 8 mod 16): [rsp+0..127]=bufA (8x8 i16), [rsp+128..383]=buf32 (8x8 i32).
// local
[[nodiscard]] AlVal xa_r5x_idct8x8_ir() {
  const auto a0 = xa_r5x_sse2(
    xa_asm(
      xa_r5x_sse2(
        xa_asm(
          nullptr,
          label("rt_r5_idct8x8_hw"),
          sub_ri(int64_t{4}, int64_t{408}),
          mov_ri(int64_t{0}, int64_t{1024}),
          movq_xr(int64_t{6}, int64_t{0})
        ),
        int64_t{108},
        int64_t{6},
        int64_t{6}
      ),
      mov_ri(int64_t{0}, int64_t{-2048}),
      movq_xr(int64_t{5}, int64_t{0})
    ),
    int64_t{108},
    int64_t{5},
    int64_t{5}
  );
  const auto a1 = xa_asm(
    a0,
    pxor_xx(int64_t{7}, int64_t{7}),
    pxor_xx(int64_t{4}, int64_t{4}),
    xor_rr(int64_t{8}, int64_t{8}),
    mov_rr(int64_t{9}, int64_t{4}),
    mov_rr(int64_t{10}, int64_t{2}),
    label(int64_t{1}),
    movdqu_xm(int64_t{0}, int64_t{10}, int64_t{0}),
    movdqu_xm(int64_t{1}, int64_t{10}, int64_t{16}),
    movdqu_xm(int64_t{2}, int64_t{10}, int64_t{32}),
    movdqu_xm(int64_t{3}, int64_t{10}, int64_t{48}),
    movdqa_xx(int64_t{8}, int64_t{0}),
    movdqa_xx(int64_t{9}, int64_t{1}),
    movdqa_xx(int64_t{10}, int64_t{2}),
    movdqa_xx(int64_t{11}, int64_t{3})
  );
  const auto a2 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_r5x_sse2(
            xa_r5x_sse2(
              xa_r5x_sse2(
                xa_r5x_sse2(a1, int64_t{212}, int64_t{8}, int64_t{6}),
                int64_t{235},
                int64_t{7},
                int64_t{8}
              ),
              int64_t{212},
              int64_t{9},
              int64_t{6}
            ),
            int64_t{235},
            int64_t{7},
            int64_t{9}
          ),
          int64_t{212},
          int64_t{10},
          int64_t{6}
        ),
        int64_t{235},
        int64_t{7},
        int64_t{10}
      ),
      int64_t{212},
      int64_t{11},
      int64_t{6}
    ),
    int64_t{235},
    int64_t{7},
    int64_t{11}
  );
  const auto a3 = xa_asm(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_asm(
            a2,
            pshufd_xxi(int64_t{0}, int64_t{0}, int64_t{8}),
            pshufd_xxi(int64_t{1}, int64_t{1}, int64_t{8}),
            pshufd_xxi(int64_t{2}, int64_t{2}, int64_t{8}),
            pshufd_xxi(int64_t{3}, int64_t{3}, int64_t{8})
          ),
          int64_t{108},
          int64_t{0},
          int64_t{1}
        ),
        int64_t{108},
        int64_t{2},
        int64_t{3}
      ),
      int64_t{107},
      int64_t{0},
      int64_t{2}
    ),
    movdqu_mx(int64_t{9}, int64_t{0}, int64_t{0})
  );
  const auto a4 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_asm(
          a3,
          add_ri(int64_t{10}, int64_t{64}),
          add_ri(int64_t{9}, int64_t{16}),
          add_ri(int64_t{8}, int64_t{1}),
          cmp_ri(int64_t{8}, int64_t{8}),
          jcc("b", int64_t{1})
        ),
        int64_t{219},
        int64_t{7},
        int64_t{5}
      ),
      int64_t{118},
      int64_t{7},
      int64_t{4}
    ),
    int64_t{215},
    int64_t{0},
    int64_t{7}
  );
  const auto a5 = xa_asm(
    a4,
    cmp_ri(int64_t{0}, int64_t{65535}),
    jcc("ne", int64_t{3}),
    cmp_ri(int64_t{1}, int64_t{2}),
    jcc("e", int64_t{4})
  );
  const auto a6 = xa_r5x_idct_4col(
    xa_r5x_idct_4col(a5, int64_t{0}, int64_t{128}, nullptr, int64_t{1024}, int64_t{11}),
    int64_t{0},
    int64_t{128},
    true,
    int64_t{1024},
    int64_t{11}
  );
  const auto a7 = xa_r5x_tr8x8_i16(
    xa_r5x_pack_i32_i16(a6, int64_t{128}, int64_t{0}, int64_t{0}),
    int64_t{0},
    int64_t{0}
  );
  const auto a8 = xa_asm(
    xa_r5x_idct_4col(
      xa_r5x_idct_4col(a7, int64_t{0}, int64_t{128}, nullptr, int64_t{131072}, int64_t{18}),
      int64_t{0},
      int64_t{128},
      true,
      int64_t{131072},
      int64_t{18}
    ),
    jmp(int64_t{5})
  );
  const auto av1 = xa_r5x_idct_8col_avx_novzu(
    xa_asm(a8, label(int64_t{4})),
    int64_t{0},
    int64_t{128},
    int64_t{1024},
    int64_t{11}
  );
  const auto av2 = xa_r5x_tr8x8_i16_vex(
    xa_r5x_pack_i32_i16_vex(av1, int64_t{128}, int64_t{0}, int64_t{0}),
    int64_t{0},
    int64_t{0}
  );
  const auto av3 = xa_r5x_idct_8col_avx_novzu(av2, int64_t{0}, int64_t{128}, int64_t{131072}, int64_t{18});
  const auto av4 = xa_asm(
    xa_r5x_tr8x8_i16_vex(
      xa_r5x_pack_i32_i16_vex(av3, int64_t{128}, int64_t{0}, int64_t{0}),
      int64_t{0},
      int64_t{0}
    ),
    vzeroupper(),
    jmp(int64_t{6})
  );
  const auto a9 = xa_asm(
    xa_r5x_tr8x8_i16(
      xa_r5x_pack_i32_i16(
        xa_asm(av4, label(int64_t{5})),
        int64_t{128},
        int64_t{0},
        int64_t{0}
      ),
      int64_t{0},
      int64_t{0}
    ),
    label(int64_t{6})
  );
  const auto a10 = xa_r5x_splat32(
    xa_asm(
      a9,
      shl_ri(int64_t{6}, int64_t{2}),
      xor_rr(int64_t{8}, int64_t{8}),
      mov_rr(int64_t{9}, int64_t{4})
    ),
    int64_t{5},
    int64_t{0},
    int64_t{8388736}
  );
  const auto a11 = xa_asm(a10, label(int64_t{2}), movdqu_xm(int64_t{0}, int64_t{9}, int64_t{0}));
  const auto a12 = xa_r5x_movq_mx(
    xa_r5x_sse2(
      xa_r5x_sse2(a11, int64_t{253}, int64_t{0}, int64_t{5}),
      int64_t{103},
      int64_t{0},
      int64_t{0}
    ),
    int64_t{7},
    int64_t{0},
    int64_t{0}
  );
  return al_reverse(xa_asm(
    a12,
    add_rr(int64_t{7}, int64_t{6}),
    add_ri(int64_t{9}, int64_t{16}),
    add_ri(int64_t{8}, int64_t{1}),
    cmp_ri(int64_t{8}, int64_t{8}),
    jcc("b", int64_t{2}),
    mov_ri(int64_t{0}, int64_t{1}),
    add_ri(int64_t{4}, int64_t{408}),
    ret(),
    label(int64_t{3}),
    xor_rr(int64_t{0}, int64_t{0}),
    add_ri(int64_t{4}, int64_t{408}),
    ret()
  ));
}

/// Emit one 4-column FDCT 1D core (Pass 1 when p2=nil, Pass 2 when p2=t) on 4 cols (lo or hi).
/// Reads 8 rows from [rsp+in-off]; writes 8 rows of 4 i32s to [rsp+out-off+r*32+half*16].
// local
[[nodiscard]] AlVal xa_r5x_fdct_4col(auto acc, auto in_off, auto out_off, auto hi_p, auto p2) {
  const auto upk = (al_truthy(hi_p) ? int64_t{105} : int64_t{97});
  const auto hoff = (al_truthy(hi_p) ? int64_t{16} : int64_t{0});
  const auto bias = (al_truthy(p2) ? int64_t{16384} : int64_t{1024});
  const auto sh = (al_truthy(p2) ? int64_t{15} : int64_t{11});
  const auto a0 = xa_asm(
    acc,
    movdqu_xm(int64_t{0}, int64_t{4}, in_off),
    movdqu_xm(int64_t{1}, int64_t{4}, (in_off + int64_t{16})),
    movdqu_xm(int64_t{2}, int64_t{4}, (in_off + int64_t{32})),
    movdqu_xm(int64_t{3}, int64_t{4}, (in_off + int64_t{48})),
    movdqu_xm(int64_t{4}, int64_t{4}, (in_off + int64_t{64})),
    movdqu_xm(int64_t{5}, int64_t{4}, (in_off + int64_t{80})),
    movdqu_xm(int64_t{6}, int64_t{4}, (in_off + int64_t{96})),
    movdqu_xm(int64_t{7}, int64_t{4}, (in_off + int64_t{112})),
    movdqa_xx(int64_t{8}, int64_t{0}),
    movdqa_xx(int64_t{9}, int64_t{1}),
    movdqa_xx(int64_t{10}, int64_t{2}),
    movdqa_xx(int64_t{11}, int64_t{3})
  );
  const auto a1 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_r5x_sse2(
            xa_r5x_sse2(
              xa_r5x_sse2(
                xa_r5x_sse2(a0, int64_t{253}, int64_t{8}, int64_t{7}),
                int64_t{253},
                int64_t{9},
                int64_t{6}
              ),
              int64_t{253},
              int64_t{10},
              int64_t{5}
            ),
            int64_t{253},
            int64_t{11},
            int64_t{4}
          ),
          int64_t{249},
          int64_t{0},
          int64_t{7}
        ),
        int64_t{249},
        int64_t{1},
        int64_t{6}
      ),
      int64_t{249},
      int64_t{2},
      int64_t{5}
    ),
    int64_t{249},
    int64_t{3},
    int64_t{4}
  );
  const auto a2 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_asm(
            a1,
            movdqa_xx(int64_t{4}, int64_t{8}),
            movdqa_xx(int64_t{5}, int64_t{8}),
            movdqa_xx(int64_t{6}, int64_t{9}),
            movdqa_xx(int64_t{7}, int64_t{9})
          ),
          int64_t{253},
          int64_t{4},
          int64_t{11}
        ),
        int64_t{249},
        int64_t{5},
        int64_t{11}
      ),
      int64_t{253},
      int64_t{6},
      int64_t{10}
    ),
    int64_t{249},
    int64_t{7},
    int64_t{10}
  );
  const auto a3 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_asm(
            a2,
            movdqa_xx(int64_t{8}, int64_t{4}),
            movdqa_xx(int64_t{9}, int64_t{7}),
            movdqa_xx(int64_t{10}, int64_t{3}),
            movdqa_xx(int64_t{11}, int64_t{1})
          ),
          upk,
          int64_t{8},
          int64_t{6}
        ),
        upk,
        int64_t{9},
        int64_t{5}
      ),
      upk,
      int64_t{10},
      int64_t{2}
    ),
    upk,
    int64_t{11},
    int64_t{0}
  );
  const auto a4 = xa_r5x_sse2(
    xa_r5x_splat32(a3, int64_t{0}, int64_t{0}, xa_r5x_p16(int64_t{1}, int64_t{1})),
    int64_t{245},
    int64_t{0},
    int64_t{8}
  );
  const auto a5 = xa_r5x_sse2(
    xa_r5x_splat32(a4, int64_t{1}, int64_t{0}, xa_r5x_p16(int64_t{1}, int64_t{-1})),
    int64_t{245},
    int64_t{1},
    int64_t{8}
  );
  const auto a6 = [&]() -> AlVal {
    if (al_truthy(p2)) {
      const auto b0 = xa_r5x_splat32(a5, int64_t{12}, int64_t{0}, int64_t{2});
      return xa_r5x_sse_imm(
        xa_r5x_sse_imm(
          xa_r5x_sse2(
            xa_r5x_sse2(b0, int64_t{254}, int64_t{0}, int64_t{12}),
            int64_t{254},
            int64_t{1},
            int64_t{12}
          ),
          int64_t{114},
          int64_t{4},
          int64_t{0},
          int64_t{2}
        ),
        int64_t{114},
        int64_t{4},
        int64_t{1},
        int64_t{2}
      );
    } else {
      return xa_r5x_sse_imm(
        xa_r5x_sse_imm(a5, int64_t{114}, int64_t{6}, int64_t{0}, int64_t{2}),
        int64_t{114},
        int64_t{6},
        int64_t{1},
        int64_t{2}
      );
    }
  }();
  const auto a7 = xa_r5x_splat32(
    xa_asm(
      a6,
      movdqu_mx(int64_t{4}, (out_off + hoff), int64_t{0}),
      movdqu_mx(int64_t{4}, (out_off + int64_t{128} + hoff), int64_t{1})
    ),
    int64_t{12},
    int64_t{0},
    bias
  );
  const auto a8 = xa_r5x_sse_imm(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_splat32(a7, int64_t{2}, int64_t{0}, xa_r5x_p16(int64_t{4433}, int64_t{10703})),
        int64_t{245},
        int64_t{2},
        int64_t{9}
      ),
      int64_t{254},
      int64_t{2},
      int64_t{12}
    ),
    int64_t{114},
    int64_t{4},
    int64_t{2},
    sh
  );
  const auto a9 = xa_r5x_sse_imm(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_splat32(a8, int64_t{3}, int64_t{0}, xa_r5x_p16(int64_t{-10704}, int64_t{4433})),
        int64_t{245},
        int64_t{3},
        int64_t{9}
      ),
      int64_t{254},
      int64_t{3},
      int64_t{12}
    ),
    int64_t{114},
    int64_t{4},
    int64_t{3},
    sh
  );
  const auto a10 = xa_asm(
    a9,
    movdqu_mx(int64_t{4}, (out_off + int64_t{64} + hoff), int64_t{2}),
    movdqu_mx(int64_t{4}, (out_off + int64_t{192} + hoff), int64_t{3})
  );
  const auto a11 = xa_r5x_sse_imm(
    xa_r5x_sse2(
      xa_r5x_dot4(
        a10,
        int64_t{4},
        int64_t{10},
        xa_r5x_p16(int64_t{-11363}, int64_t{9633}),
        int64_t{11},
        xa_r5x_p16(int64_t{-6436}, int64_t{2260})
      ),
      int64_t{254},
      int64_t{4},
      int64_t{12}
    ),
    int64_t{114},
    int64_t{4},
    int64_t{4},
    sh
  );
  const auto a12 = xa_r5x_sse_imm(
    xa_r5x_sse2(
      xa_r5x_dot4(
        a11,
        int64_t{5},
        int64_t{10},
        xa_r5x_p16(int64_t{9633}, int64_t{2261}),
        int64_t{11},
        xa_r5x_p16(int64_t{-11362}, int64_t{6437})
      ),
      int64_t{254},
      int64_t{5},
      int64_t{12}
    ),
    int64_t{114},
    int64_t{4},
    int64_t{5},
    sh
  );
  const auto a13 = xa_r5x_sse_imm(
    xa_r5x_sse2(
      xa_r5x_dot4(
        a12,
        int64_t{6},
        int64_t{10},
        xa_r5x_p16(int64_t{-6436}, int64_t{-11362}),
        int64_t{11},
        xa_r5x_p16(int64_t{-2259}, int64_t{9633})
      ),
      int64_t{254},
      int64_t{6},
      int64_t{12}
    ),
    int64_t{114},
    int64_t{4},
    int64_t{6},
    sh
  );
  const auto a14 = xa_r5x_sse_imm(
    xa_r5x_sse2(
      xa_r5x_dot4(
        a13,
        int64_t{7},
        int64_t{10},
        xa_r5x_p16(int64_t{2260}, int64_t{6437}),
        int64_t{11},
        xa_r5x_p16(int64_t{9633}, int64_t{11363})
      ),
      int64_t{254},
      int64_t{7},
      int64_t{12}
    ),
    int64_t{114},
    int64_t{4},
    int64_t{7},
    sh
  );
  return xa_asm(
    a14,
    movdqu_mx(int64_t{4}, (out_off + int64_t{224} + hoff), int64_t{4}),
    movdqu_mx(int64_t{4}, (out_off + int64_t{160} + hoff), int64_t{5}),
    movdqu_mx(int64_t{4}, (out_off + int64_t{96} + hoff), int64_t{6}),
    movdqu_mx(int64_t{4}, (out_off + int64_t{32} + hoff), int64_t{7})
  );
}

/// Emit 8-column AVX2 FDCT 1D core (butterflies computed once across all 8 cols, executes vzeroupper before returning).
// local
[[nodiscard]] AlVal xa_r5x_fdct_8col_avx(auto acc, auto in_off, auto out_off, auto p2) {
  const auto bias = (al_truthy(p2) ? int64_t{16384} : int64_t{1024});
  const auto sh = (al_truthy(p2) ? int64_t{15} : int64_t{11});
  const auto a0 = xa_asm(
    acc,
    movdqu_xm(int64_t{0}, int64_t{4}, in_off),
    movdqu_xm(int64_t{1}, int64_t{4}, (in_off + int64_t{16})),
    movdqu_xm(int64_t{2}, int64_t{4}, (in_off + int64_t{32})),
    movdqu_xm(int64_t{3}, int64_t{4}, (in_off + int64_t{48})),
    movdqu_xm(int64_t{4}, int64_t{4}, (in_off + int64_t{64})),
    movdqu_xm(int64_t{5}, int64_t{4}, (in_off + int64_t{80})),
    movdqu_xm(int64_t{6}, int64_t{4}, (in_off + int64_t{96})),
    movdqu_xm(int64_t{7}, int64_t{4}, (in_off + int64_t{112}))
  );
  const auto a1 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a0,
                  int64_t{1},
                  int64_t{0},
                  int64_t{0},
                  int64_t{0},
                  int64_t{253},
                  int64_t{8},
                  int64_t{7},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{0},
                int64_t{1},
                int64_t{253},
                int64_t{9},
                int64_t{6},
                int64_t{-1}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{0},
              int64_t{2},
              int64_t{253},
              int64_t{10},
              int64_t{5},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{3},
            int64_t{253},
            int64_t{11},
            int64_t{4},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{249},
          int64_t{0},
          int64_t{7},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{249},
        int64_t{1},
        int64_t{6},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{2},
      int64_t{249},
      int64_t{2},
      int64_t{5},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{249},
    int64_t{3},
    int64_t{4},
    int64_t{-1}
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a1,
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{8},
          int64_t{253},
          int64_t{4},
          int64_t{11},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{8},
        int64_t{249},
        int64_t{5},
        int64_t{11},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{9},
      int64_t{253},
      int64_t{6},
      int64_t{10},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{9},
    int64_t{249},
    int64_t{7},
    int64_t{10},
    int64_t{-1}
  );
  const auto a3 = xa_r5x_vpair8(
    xa_r5x_vpair8(
      xa_r5x_vpair8(
        xa_r5x_vpair8(a2, int64_t{8}, int64_t{4}, int64_t{6}, int64_t{15}),
        int64_t{9},
        int64_t{7},
        int64_t{5},
        int64_t{15}
      ),
      int64_t{10},
      int64_t{3},
      int64_t{2},
      int64_t{15}
    ),
    int64_t{11},
    int64_t{1},
    int64_t{0},
    int64_t{15}
  );
  const auto a4 = xa_r5x_vex(
    xa_r5x_vsplat32(a3, int64_t{0}, int64_t{0}, xa_r5x_p16(int64_t{1}, int64_t{1})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{8},
    int64_t{245},
    int64_t{0},
    int64_t{0},
    int64_t{-1}
  );
  const auto a5 = xa_r5x_vex(
    xa_r5x_vsplat32(a4, int64_t{1}, int64_t{0}, xa_r5x_p16(int64_t{1}, int64_t{-1})),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{8},
    int64_t{245},
    int64_t{1},
    int64_t{1},
    int64_t{-1}
  );
  const auto a6 = [&]() -> AlVal {
    if (al_truthy(p2)) {
      const auto b0 = xa_r5x_vsplat32(a5, int64_t{12}, int64_t{0}, int64_t{2});
      return xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              b0,
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{0},
              int64_t{254},
              int64_t{0},
              int64_t{12},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{1},
            int64_t{254},
            int64_t{1},
            int64_t{12},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{114},
          int64_t{4},
          int64_t{0},
          int64_t{2}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{114},
        int64_t{4},
        int64_t{1},
        int64_t{2}
      );
    } else {
      return xa_r5x_vex(
        xa_r5x_vex(
          a5,
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{114},
          int64_t{6},
          int64_t{0},
          int64_t{2}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{114},
        int64_t{6},
        int64_t{1},
        int64_t{2}
      );
    }
  }();
  const auto a7 = xa_r5x_vsplat32(
    xa_asm(
      a6,
      vmovdqu_my(int64_t{4}, out_off, int64_t{0}),
      vmovdqu_my(int64_t{4}, (out_off + int64_t{128}), int64_t{1})
    ),
    int64_t{12},
    int64_t{0},
    bias
  );
  const auto a8 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vsplat32(a7, int64_t{2}, int64_t{0}, xa_r5x_p16(int64_t{4433}, int64_t{10703})),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{9},
        int64_t{245},
        int64_t{2},
        int64_t{2},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{254},
      int64_t{2},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{2},
    int64_t{114},
    int64_t{4},
    int64_t{2},
    sh
  );
  const auto a9 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vsplat32(a8, int64_t{3}, int64_t{0}, xa_r5x_p16(int64_t{-10704}, int64_t{4433})),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{9},
        int64_t{245},
        int64_t{3},
        int64_t{3},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{254},
      int64_t{3},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{114},
    int64_t{4},
    int64_t{3},
    sh
  );
  const auto a10 = xa_asm(
    a9,
    vmovdqu_my(int64_t{4}, (out_off + int64_t{64}), int64_t{2}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{192}), int64_t{3})
  );
  const auto a11 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vdot8(
        a10,
        int64_t{4},
        int64_t{10},
        xa_r5x_p16(int64_t{-11363}, int64_t{9633}),
        int64_t{11},
        xa_r5x_p16(int64_t{-6436}, int64_t{2260})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{4},
      int64_t{254},
      int64_t{4},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{114},
    int64_t{4},
    int64_t{4},
    sh
  );
  const auto a12 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vdot8(
        a11,
        int64_t{5},
        int64_t{10},
        xa_r5x_p16(int64_t{9633}, int64_t{2261}),
        int64_t{11},
        xa_r5x_p16(int64_t{-11362}, int64_t{6437})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{254},
      int64_t{5},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{114},
    int64_t{4},
    int64_t{5},
    sh
  );
  const auto a13 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vdot8(
        a12,
        int64_t{6},
        int64_t{10},
        xa_r5x_p16(int64_t{-6436}, int64_t{-11362}),
        int64_t{11},
        xa_r5x_p16(int64_t{-2259}, int64_t{9633})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{6},
      int64_t{254},
      int64_t{6},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{6},
    int64_t{114},
    int64_t{4},
    int64_t{6},
    sh
  );
  const auto a14 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vdot8(
        a13,
        int64_t{7},
        int64_t{10},
        xa_r5x_p16(int64_t{2260}, int64_t{6437}),
        int64_t{11},
        xa_r5x_p16(int64_t{9633}, int64_t{11363})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{7},
      int64_t{254},
      int64_t{7},
      int64_t{12},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{7},
    int64_t{114},
    int64_t{4},
    int64_t{7},
    sh
  );
  return xa_asm(
    a14,
    vmovdqu_my(int64_t{4}, (out_off + int64_t{224}), int64_t{4}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{160}), int64_t{5}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{96}), int64_t{6}),
    vmovdqu_my(int64_t{4}, (out_off + int64_t{32}), int64_t{7}),
    vzeroupper()
  );
}

/// Emit exact 100%-branchless, divide-free quantize+zigzag loop onto acc (rbx=rtab, [rbx+1024]=n2z, r12=buf32).
// local
[[nodiscard]] AlVal xa_r5x_fdct_quant_exact(auto acc) {
  return xa_asm(
    acc,
    shl_ri(int64_t{6}, int64_t{3}),
    add_rr(int64_t{6}, int64_t{7}),
    mov_rr(int64_t{12}, int64_t{4}),
    add_ri(int64_t{12}, int64_t{128}),
    xor_rr(int64_t{9}, int64_t{9}),
    xor_rr(int64_t{10}, int64_t{10}),
    label(int64_t{2}),
    mov_rm32(int64_t{0}, int64_t{12}, int64_t{0}),
    movsx_rr(int64_t{32}, int64_t{0}, int64_t{0}),
    mov_rm(int64_t{1}, int64_t{8}, int64_t{0}),
    mov_rr(int64_t{2}, int64_t{0}),
    sar_ri(int64_t{2}, int64_t{63}),
    xor_rr(int64_t{0}, int64_t{2}),
    sub_rr(int64_t{0}, int64_t{2}),
    mov_rr(int64_t{11}, int64_t{1}),
    shl_ri(int64_t{11}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{11}),
    shr_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{11}, int64_t{3}),
    mov_rm32(int64_t{1}, int64_t{11}, int64_t{0}),
    imul_rr(int64_t{0}, int64_t{1}),
    shr_ri(int64_t{0}, int64_t{24}),
    xor_rr(int64_t{0}, int64_t{2}),
    sub_rr(int64_t{0}, int64_t{2}),
    mov_rr(int64_t{11}, int64_t{3}),
    add_rr(int64_t{11}, int64_t{9}),
    movzx_rm8(int64_t{2}, int64_t{11}, int64_t{1024}),
    mov_rr(int64_t{11}, int64_t{2}),
    shl_ri(int64_t{11}, int64_t{3}),
    add_rr(int64_t{11}, int64_t{6}),
    mov_mr(int64_t{11}, int64_t{0}, int64_t{0}),
    mov_rr(int64_t{11}, int64_t{10}),
    cmp_rr(int64_t{2}, int64_t{10}),
    cmovcc("g", int64_t{11}, int64_t{2}),
    cmp_ri(int64_t{0}, int64_t{0}),
    cmovcc("ne", int64_t{10}, int64_t{11}),
    add_ri(int64_t{12}, int64_t{4}),
    add_ri(int64_t{8}, int64_t{8}),
    add_ri(int64_t{9}, int64_t{1}),
    cmp_ri(int64_t{9}, int64_t{64}),
    jcc("b", int64_t{2}),
    mov_mr(int64_t{7}, int64_t{0}, int64_t{10})
  );
}

/// Emit 16-store zeroing of 64 i64s at [r6 + 0..511] using zeroed ymm0.
// local
[[nodiscard]] AlVal xa_r5x_zero_64q_avx(auto acc, auto k) {
  if (k >= int64_t{16}) {
    return acc;
  } else {
    return xa_r5x_zero_64q_avx(
      xa_asm(acc, vmovdqu_my(int64_t{6}, (k * int64_t{32}), int64_t{0})),
      (k + int64_t{1})
    );
  }
}

/// Emit AVX2 64-entry i64 range check (1 <= qp[0..63] <= 255) before mutating wsp; jumps to label 11 on OOB.
// local
[[nodiscard]] AlVal xa_r5x_fdct_chkq_avx(auto acc) {
  const auto a0 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_asm(acc, mov_ri(int64_t{0}, int64_t{1})),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{110},
        int64_t{1},
        int64_t{0},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{89},
      int64_t{1},
      int64_t{1},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{239},
    int64_t{0},
    int64_t{0},
    int64_t{-1}
  );
  const auto a1 = xa_r5x_vex(
    xa_r5x_vex(
      xa_asm(a0, mov_ri(int64_t{0}, int64_t{255})),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{110},
      int64_t{2},
      int64_t{0},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{89},
    int64_t{2},
    int64_t{2},
    int64_t{-1}
  );
  const auto a2 = xa_asm(
    a1,
    mov_rr(int64_t{10}, int64_t{8}),
    mov_ri(int64_t{9}, int64_t{16}),
    label("Lr5f_chkq_lp"),
    vmovdqu_ym(int64_t{3}, int64_t{10}, int64_t{0})
  );
  const auto a3 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a2,
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{3},
          int64_t{251},
          int64_t{4},
          int64_t{1},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{251},
        int64_t{5},
        int64_t{3},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{4},
      int64_t{235},
      int64_t{4},
      int64_t{5},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{235},
    int64_t{0},
    int64_t{4},
    int64_t{-1}
  );
  const auto a4 = xa_asm(
    a3,
    add_ri(int64_t{10}, int64_t{32}),
    sub_ri(int64_t{9}, int64_t{1}),
    jcc("ne", "Lr5f_chkq_lp")
  );
  return xa_asm(
    xa_r5x_raw(a4, sexp(int64_t{197}, int64_t{253}, int64_t{80}, int64_t{192})),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", int64_t{11})
  );
}

/// Emit AVX2 8-wide zero-skip + vectorized vpgatherdd/vpmuludq exact quantize+zigzag.
/// Expects rdi=wsp, rsi=coff, r8=qp, rbx=rtab, [rsp+128..383]=buf32; executes vzeroupper.
// local
[[nodiscard]] AlVal xa_r5x_fdct_quant_avx(auto acc) {
  const auto a0 = xa_r5x_vex(
    xa_asm(
      acc,
      shl_ri(int64_t{6}, int64_t{3}),
      add_rr(int64_t{6}, int64_t{7}),
      mov_rr(int64_t{12}, int64_t{4}),
      add_ri(int64_t{12}, int64_t{128}),
      xor_rr(int64_t{9}, int64_t{9}),
      xor_rr(int64_t{10}, int64_t{10})
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{239},
    int64_t{0},
    int64_t{0},
    int64_t{-1}
  );
  const auto a1 = xa_asm(
    xa_r5x_zero_64q_avx(a0, int64_t{0}),
    label(int64_t{8}),
    vmovdqu_ym(int64_t{1}, int64_t{12}, int64_t{0}),
    vmovdqu_ym(int64_t{3}, int64_t{8}, int64_t{0}),
    vmovdqu_ym(int64_t{4}, int64_t{8}, int64_t{32})
  );
  const auto a2 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  a1,
                  int64_t{2},
                  int64_t{0},
                  int64_t{1},
                  int64_t{0},
                  int64_t{30},
                  int64_t{2},
                  int64_t{1},
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{0},
                int64_t{112},
                int64_t{3},
                int64_t{3},
                int64_t{8}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{0},
              int64_t{112},
              int64_t{4},
              int64_t{4},
              int64_t{8}
            ),
            int64_t{3},
            int64_t{1},
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{3},
            int64_t{3},
            int64_t{216}
          ),
          int64_t{3},
          int64_t{1},
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{4},
          int64_t{4},
          int64_t{216}
        ),
        int64_t{3},
        int64_t{0},
        int64_t{1},
        int64_t{3},
        int64_t{56},
        int64_t{3},
        int64_t{4},
        int64_t{1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{114},
      int64_t{6},
      int64_t{3},
      int64_t{2}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{102},
    int64_t{4},
    int64_t{2},
    int64_t{-1}
  );
  const auto a3 = xa_asm(
    xa_r5x_raw(a2, sexp(int64_t{197}, int64_t{252}, int64_t{80}, int64_t{196})),
    xor_ri(int64_t{0}, int64_t{255}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", int64_t{10})
  );
  const auto a4 = xa_r5x_raw(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          a3,
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{2},
          int64_t{254},
          int64_t{2},
          int64_t{5},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{114},
        int64_t{2},
        int64_t{2},
        int64_t{3}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{7},
      int64_t{118},
      int64_t{7},
      int64_t{7},
      int64_t{-1}
    ),
    sexp(int64_t{196}, int64_t{226}, int64_t{69}, int64_t{144}, int64_t{52}, int64_t{155})
  );
  const auto a5 = xa_r5x_vex(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  xa_r5x_vex(
                    a4,
                    int64_t{1},
                    int64_t{0},
                    int64_t{1},
                    int64_t{2},
                    int64_t{244},
                    int64_t{5},
                    int64_t{6},
                    int64_t{-1}
                  ),
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  int64_t{5},
                  int64_t{115},
                  int64_t{2},
                  int64_t{5},
                  int64_t{24}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{2},
                int64_t{115},
                int64_t{3},
                int64_t{2},
                int64_t{4}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{6},
              int64_t{115},
              int64_t{3},
              int64_t{6},
              int64_t{4}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{2},
            int64_t{244},
            int64_t{2},
            int64_t{6},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{2},
          int64_t{115},
          int64_t{2},
          int64_t{2},
          int64_t{24}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{115},
        int64_t{7},
        int64_t{2},
        int64_t{4}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{5},
      int64_t{235},
      int64_t{2},
      int64_t{2},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{2},
    int64_t{10},
    int64_t{2},
    int64_t{1},
    int64_t{-1}
  );
  const auto a6 = xa_asm(a5, vmovdqu_my(int64_t{4}, int64_t{16}, int64_t{2}), label(int64_t{9}));
  const auto a7 = xa_asm(
    xa_r5x_raw(a6, sexp(int64_t{72}, int64_t{15}, int64_t{188}, int64_t{208})),
    mov_rr(int64_t{11}, int64_t{0}),
    sub_ri(int64_t{11}, int64_t{1}),
    and_rr(int64_t{0}, int64_t{11}),
    mov_rr(int64_t{11}, int64_t{2}),
    shl_ri(int64_t{11}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{4}),
    mov_rm32(int64_t{1}, int64_t{11}, int64_t{16}),
    movsx_rr(int64_t{32}, int64_t{1}, int64_t{1}),
    mov_rr(int64_t{11}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{9}),
    add_rr(int64_t{11}, int64_t{3}),
    movzx_rm8(int64_t{2}, int64_t{11}, int64_t{1024}),
    mov_rr(int64_t{11}, int64_t{2}),
    shl_ri(int64_t{11}, int64_t{3}),
    add_rr(int64_t{11}, int64_t{6}),
    mov_mr(int64_t{11}, int64_t{0}, int64_t{1}),
    mov_rr(int64_t{11}, int64_t{10}),
    cmp_rr(int64_t{2}, int64_t{10}),
    cmovcc("g", int64_t{11}, int64_t{2}),
    cmp_ri(int64_t{1}, int64_t{0}),
    cmovcc("ne", int64_t{10}, int64_t{11}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", int64_t{9}),
    label(int64_t{10}),
    add_ri(int64_t{12}, int64_t{32}),
    add_ri(int64_t{8}, int64_t{64}),
    add_ri(int64_t{9}, int64_t{8}),
    cmp_ri(int64_t{9}, int64_t{64}),
    jcc("b", int64_t{8}),
    mov_mr(int64_t{7}, int64_t{0}, int64_t{10}),
    vzeroupper()
  );
  return a7;
}

/// Emit `rt_r5_fdct8x8_hw(rdi=wsp, rsi=coff|(avx2<<32), rdx=sp, rcx=stride, r8=qp, r9=rtab) -> rax=1/-1`.
/// Stack layout (2 pushes + 392B = 408B = 8 mod 16): [rsp+0..127]=bufA (8x8 i16), [rsp+128..383]=buf32 (8x8 i32).
// local
[[nodiscard]] AlVal xa_r5x_fdct8x8_ir() {
  const auto a00 = xa_asm(
    nullptr,
    label("rt_r5_fdct8x8_hw"),
    push(int64_t{3}),
    push(int64_t{12}),
    sub_ri(int64_t{4}, int64_t{392}),
    mov_rr(int64_t{3}, int64_t{9}),
    mov_rr(int64_t{12}, int64_t{6}),
    shr_ri(int64_t{12}, int64_t{32}),
    mov_ri(int64_t{0}, int64_t{4294967295LL}),
    and_rr(int64_t{6}, int64_t{0}),
    cmp_ri(int64_t{12}, int64_t{0}),
    jcc("e", "Lr5f_load")
  );
  const auto a0 = xa_r5x_splat32(
    xa_asm(
      xa_r5x_fdct_chkq_avx(a00),
      vzeroupper(),
      label("Lr5f_load"),
      pxor_xx(int64_t{7}, int64_t{7}),
      xor_rr(int64_t{9}, int64_t{9}),
      mov_rr(int64_t{10}, int64_t{4})
    ),
    int64_t{6},
    int64_t{0},
    int64_t{8388736}
  );
  const auto a1 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_movq_xm(xa_asm(a0, label(int64_t{1})), int64_t{0}, int64_t{2}, int64_t{0}),
      int64_t{96},
      int64_t{0},
      int64_t{7}
    ),
    int64_t{249},
    int64_t{0},
    int64_t{6}
  );
  const auto a2 = xa_asm(
    a1,
    movdqu_mx(int64_t{10}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{2}, int64_t{1}),
    add_ri(int64_t{10}, int64_t{16}),
    add_ri(int64_t{9}, int64_t{1}),
    cmp_ri(int64_t{9}, int64_t{8}),
    jcc("b", int64_t{1})
  );
  const auto a3 = xa_asm(
    xa_r5x_tr8x8_i16(a2, int64_t{0}, int64_t{0}),
    cmp_ri(int64_t{12}, int64_t{0}),
    jcc("ne", int64_t{6})
  );
  const auto a4 = xa_r5x_fdct_4col(
    xa_r5x_fdct_4col(a3, int64_t{0}, int64_t{128}, nullptr, nullptr),
    int64_t{0},
    int64_t{128},
    true,
    nullptr
  );
  const auto a5 = xa_r5x_tr8x8_i16(
    xa_r5x_pack_i32_i16(a4, int64_t{128}, int64_t{0}, int64_t{0}),
    int64_t{0},
    int64_t{0}
  );
  const auto a6 = xa_r5x_fdct_4col(
    xa_r5x_fdct_4col(a5, int64_t{0}, int64_t{128}, nullptr, true),
    int64_t{0},
    int64_t{128},
    true,
    true
  );
  const auto a7 = xa_asm(xa_r5x_fdct_quant_exact(a6), jmp(int64_t{7}));
  const auto av1 = xa_r5x_fdct_8col_avx(xa_asm(a7, label(int64_t{6})), int64_t{0}, int64_t{128}, nullptr);
  const auto av2 = xa_r5x_tr8x8_i16(
    xa_r5x_pack_i32_i16(av1, int64_t{128}, int64_t{0}, int64_t{0}),
    int64_t{0},
    int64_t{0}
  );
  const auto av3 = xa_r5x_fdct_8col_avx(av2, int64_t{0}, int64_t{128}, true);
  const auto av4 = xa_r5x_fdct_quant_avx(av3);
  return al_reverse(xa_asm(
    av4,
    label(int64_t{7}),
    mov_ri(int64_t{0}, int64_t{1}),
    add_ri(int64_t{4}, int64_t{392}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    ret(),
    label(int64_t{11}),
    vzeroupper(),
    mov_ri(int64_t{0}, int64_t{-1}),
    add_ri(int64_t{4}, int64_t{392}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    ret()
  ));
}

/// Compute unsigned byte |a - b| into `dst` using scratch `tmp` (clobbers dst, tmp).
// local
[[nodiscard]] AlVal xa_r5x_lpf_adiff(auto acc, auto dst, auto a, auto b, auto tmp) {
  return xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(xa_asm(acc, movdqa_xx(dst, a), movdqa_xx(tmp, b)), int64_t{216}, dst, b),
      int64_t{216},
      tmp,
      a
    ),
    int64_t{235},
    dst,
    tmp
  );
}

/// Compute `s8_to_u8` / `u8_to_s8` XOR 0x80 on xmm `r` with `xmm15 = 0x80..80`.
// local
[[nodiscard]] AlVal xa_r5x_lpf_xor80(auto acc, auto r) {
  return xa_r5x_sse2(acc, int64_t{239}, r, int64_t{15});
}

/// Emit core VP8 normal filter on 16 (or 8) parallel lanes in xmm0..xmm7 (p3,p2,p1,p0,q0,q1,q2,q3).
/// Expects r10=is_mb, r8=thresh2, r9=lim, r11=hev; writes nonhev_mask_bits to [rsp+80]; jumps to lskip if mask==0.
/// Clobbers xmm8..xmm15, rax.
[[nodiscard]] AlVal xa_r5x_lpf_core(auto acc, auto lskip, auto linner, auto eight_only) {
  const auto a0 = xa_asm(
    acc,
    pxor_xx(int64_t{14}, int64_t{14}),
    lea_rip(int64_t{0}, "Lr5v_lpf_consts"),
    movdqu_xm(int64_t{15}, int64_t{0}, int64_t{0})
  );
  const auto a1 = xa_r5x_lpf_adiff(
    xa_r5x_lpf_adiff(a0, int64_t{8}, int64_t{2}, int64_t{3}, int64_t{13}),
    int64_t{9},
    int64_t{4},
    int64_t{5},
    int64_t{13}
  );
  const auto a2 = xa_r5x_sse2(
    xa_asm(a1, movdqa_xx(int64_t{10}, int64_t{8})),
    int64_t{222},
    int64_t{10},
    int64_t{9}
  );
  const auto a4 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse38(
        xa_r5x_sse2(
          xa_asm(a2, movdqa_xx(int64_t{11}, int64_t{10})),
          int64_t{110},
          int64_t{12},
          int64_t{11}
        ),
        int64_t{0},
        int64_t{12},
        int64_t{14}
      ),
      int64_t{216},
      int64_t{11},
      int64_t{12}
    ),
    int64_t{116},
    int64_t{11},
    int64_t{14}
  );
  const auto a5 = xa_asm(
    xa_r5x_sse2(
      xa_r5x_sse2(a4, int64_t{116}, int64_t{12}, int64_t{12}),
      int64_t{239},
      int64_t{11},
      int64_t{12}
    ),
    movdqu_mx(int64_t{4}, int64_t{0}, int64_t{11})
  );
  const auto a6 = xa_r5x_sse2(
    xa_r5x_lpf_adiff(a5, int64_t{8}, int64_t{1}, int64_t{2}, int64_t{13}),
    int64_t{222},
    int64_t{10},
    int64_t{8}
  );
  const auto a7 = xa_r5x_sse2(
    xa_r5x_lpf_adiff(a6, int64_t{8}, int64_t{5}, int64_t{6}, int64_t{13}),
    int64_t{222},
    int64_t{10},
    int64_t{8}
  );
  const auto a8 = xa_r5x_sse2(
    xa_r5x_lpf_adiff(a7, int64_t{8}, int64_t{0}, int64_t{1}, int64_t{13}),
    int64_t{222},
    int64_t{10},
    int64_t{8}
  );
  const auto a9 = xa_r5x_sse2(
    xa_r5x_lpf_adiff(a8, int64_t{8}, int64_t{6}, int64_t{7}, int64_t{13}),
    int64_t{222},
    int64_t{10},
    int64_t{8}
  );
  const auto a10 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse38(
        xa_r5x_sse2(a9, int64_t{110}, int64_t{12}, int64_t{9}),
        int64_t{0},
        int64_t{12},
        int64_t{14}
      ),
      int64_t{216},
      int64_t{10},
      int64_t{12}
    ),
    int64_t{116},
    int64_t{10},
    int64_t{14}
  );
  const auto a11 = xa_r5x_lpf_adiff(
    xa_r5x_lpf_adiff(a10, int64_t{8}, int64_t{3}, int64_t{4}, int64_t{13}),
    int64_t{9},
    int64_t{2},
    int64_t{5},
    int64_t{13}
  );
  const auto a16 = [&]() -> AlVal {
    const auto f0 = xa_asm(
      a11,
      cmp_ri(int64_t{8}, int64_t{509}),
      jcc("a", (linner + int64_t{10})),
      movdqu_xm(int64_t{13}, int64_t{0}, int64_t{16})
    );
    const auto f1 = xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_r5x_sse_imm(f0, int64_t{113}, int64_t{2}, int64_t{9}, int64_t{1}),
          int64_t{219},
          int64_t{9},
          int64_t{13}
        ),
        int64_t{220},
        int64_t{8},
        int64_t{8}
      ),
      int64_t{220},
      int64_t{8},
      int64_t{9}
    );
    const auto f2 = xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse38(
          xa_r5x_sse2(
            xa_asm(f1, mov_rr(int64_t{0}, int64_t{8}), shr_ri(int64_t{0}, int64_t{1})),
            int64_t{110},
            int64_t{12},
            int64_t{0}
          ),
          int64_t{0},
          int64_t{12},
          int64_t{14}
        ),
        int64_t{216},
        int64_t{8},
        int64_t{12}
      ),
      int64_t{116},
      int64_t{8},
      int64_t{14}
    );
    const auto f3 = xa_asm(
      f2,
      movdqa_xx(int64_t{11}, int64_t{8}),
      jmp((linner + int64_t{11})),
      label((linner + int64_t{10})),
      mov_rr(int64_t{0}, int64_t{8}),
      add_ri(int64_t{0}, int64_t{1}),
      imul_rri(int64_t{0}, int64_t{0}, int64_t{65537})
    );
    const auto s1 = xa_asm(
      xa_r5x_sse2(f3, int64_t{110}, int64_t{12}, int64_t{0}),
      pshufd_xxi(int64_t{12}, int64_t{12}, int64_t{0}),
      movdqa_xx(int64_t{11}, int64_t{8}),
      movdqa_xx(int64_t{13}, int64_t{9})
    );
    const auto s2 = xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse_imm(
          xa_r5x_sse2(
            xa_r5x_sse2(s1, int64_t{96}, int64_t{11}, int64_t{14}),
            int64_t{96},
            int64_t{13},
            int64_t{14}
          ),
          int64_t{113},
          int64_t{6},
          int64_t{11},
          int64_t{2}
        ),
        int64_t{253},
        int64_t{11},
        int64_t{13}
      ),
      int64_t{101},
      int64_t{12},
      int64_t{11}
    );
    const auto s3 = xa_r5x_sse2(
      xa_asm(
        s2,
        movdqa_xx(int64_t{11}, int64_t{12}),
        mov_rr(int64_t{0}, int64_t{8}),
        add_ri(int64_t{0}, int64_t{1}),
        imul_rri(int64_t{0}, int64_t{0}, int64_t{65537})
      ),
      int64_t{110},
      int64_t{13},
      int64_t{0}
    );
    const auto s4 = xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse_imm(
          xa_r5x_sse2(
            xa_r5x_sse2(
              xa_asm(s3, pshufd_xxi(int64_t{13}, int64_t{13}, int64_t{0})),
              int64_t{104},
              int64_t{8},
              int64_t{14}
            ),
            int64_t{104},
            int64_t{9},
            int64_t{14}
          ),
          int64_t{113},
          int64_t{6},
          int64_t{8},
          int64_t{2}
        ),
        int64_t{253},
        int64_t{8},
        int64_t{9}
      ),
      int64_t{101},
      int64_t{13},
      int64_t{8}
    );
    return xa_asm(
      xa_r5x_sse2(s4, int64_t{99}, int64_t{11}, int64_t{13}),
      label((linner + int64_t{11}))
    );
  }();
  const auto a17a = xa_r5x_sse2(a16, int64_t{219}, int64_t{10}, int64_t{11});
  const auto a17b = [&]() -> AlVal {
    if (al_truthy(eight_only)) {
      return xa_r5x_raw(
        a17a,
        sexp(int64_t{243}, int64_t{69}, int64_t{15}, int64_t{126}, int64_t{210})
      );
    } else {
      return xa_asm(
        xa_r5x_raw(
          xa_asm(
            a17a,
            mov_rm(int64_t{0}, int64_t{4}, int64_t{64}),
            cmp_ri(int64_t{0}, int64_t{8}),
            jcc("ne", (linner + int64_t{2}))
          ),
          sexp(int64_t{243}, int64_t{69}, int64_t{15}, int64_t{126}, int64_t{210})
        ),
        label((linner + int64_t{2}))
      );
    }
  }();
  const auto a17 = xa_r5x_sse2(
    xa_asm(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_asm(a17b, movdqu_xm(int64_t{12}, int64_t{4}, int64_t{0})),
          int64_t{223},
          int64_t{12},
          int64_t{10}
        ),
        int64_t{215},
        int64_t{0},
        int64_t{12}
      ),
      mov_mr(int64_t{4}, int64_t{80}, int64_t{0})
    ),
    int64_t{215},
    int64_t{0},
    int64_t{10}
  );
  const auto a18 = xa_asm(
    a17,
    movdqu_mx(int64_t{4}, int64_t{16}, int64_t{10}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", lskip)
  );
  const auto a19a = xa_r5x_sse2(
    xa_r5x_lpf_xor80(
      xa_r5x_lpf_xor80(
        xa_asm(a18, movdqa_xx(int64_t{8}, int64_t{2}), movdqa_xx(int64_t{9}, int64_t{5})),
        int64_t{8}
      ),
      int64_t{9}
    ),
    int64_t{232},
    int64_t{8},
    int64_t{9}
  );
  const auto a19 = xa_asm(
    xa_r5x_sse2(
      xa_asm(
        a19a,
        cmp_ri(int64_t{10}, int64_t{0}),
        jcc("ne", (linner + int64_t{20})),
        movdqu_xm(int64_t{12}, int64_t{4}, int64_t{0})
      ),
      int64_t{219},
      int64_t{8},
      int64_t{12}
    ),
    label((linner + int64_t{20}))
  );
  const auto a21b = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_r5x_sse2(
            xa_r5x_lpf_xor80(
              xa_r5x_lpf_xor80(
                xa_asm(a19, movdqa_xx(int64_t{11}, int64_t{4}), movdqa_xx(int64_t{13}, int64_t{3})),
                int64_t{11}
              ),
              int64_t{13}
            ),
            int64_t{232},
            int64_t{11},
            int64_t{13}
          ),
          int64_t{236},
          int64_t{8},
          int64_t{11}
        ),
        int64_t{236},
        int64_t{8},
        int64_t{11}
      ),
      int64_t{236},
      int64_t{8},
      int64_t{11}
    ),
    int64_t{219},
    int64_t{8},
    int64_t{10}
  );
  const auto a23 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_asm(
        a21b,
        lea_rip(int64_t{0}, "Lr5v_lpf_consts"),
        movdqu_xm(int64_t{12}, int64_t{0}, int64_t{32}),
        movdqu_xm(int64_t{13}, int64_t{0}, int64_t{48}),
        movdqa_xx(int64_t{11}, int64_t{8}),
        movdqa_xx(int64_t{10}, int64_t{8})
      ),
      int64_t{236},
      int64_t{11},
      int64_t{12}
    ),
    int64_t{236},
    int64_t{10},
    int64_t{13}
  );
  const auto a25 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_r5x_sse_imm(
            xa_r5x_sse_imm(
              xa_r5x_lpf_xor80(
                xa_r5x_lpf_xor80(
                  xa_asm(
                    a23,
                    movdqu_xm(int64_t{12}, int64_t{0}, int64_t{64}),
                    movdqu_xm(int64_t{13}, int64_t{0}, int64_t{80})
                  ),
                  int64_t{11}
                ),
                int64_t{10}
              ),
              int64_t{113},
              int64_t{2},
              int64_t{11},
              int64_t{3}
            ),
            int64_t{113},
            int64_t{2},
            int64_t{10},
            int64_t{3}
          ),
          int64_t{219},
          int64_t{11},
          int64_t{12}
        ),
        int64_t{219},
        int64_t{10},
        int64_t{12}
      ),
      int64_t{248},
      int64_t{11},
      int64_t{13}
    ),
    int64_t{248},
    int64_t{10},
    int64_t{13}
  );
  const auto a26 = xa_asm(
    a25,
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("e", linner),
    movdqu_mx(int64_t{4}, int64_t{32}, int64_t{11}),
    movdqu_mx(int64_t{4}, int64_t{48}, int64_t{10})
  );
  const auto a28 = xa_r5x_sse_imm(
    xa_r5x_sse_imm(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_asm(
            xa_r5x_sse2(
              xa_asm(a26, movdqu_xm(int64_t{12}, int64_t{4}, int64_t{0})),
              int64_t{223},
              int64_t{12},
              int64_t{8}
            ),
            movdqa_xx(int64_t{10}, int64_t{12}),
            movdqa_xx(int64_t{11}, int64_t{12})
          ),
          int64_t{96},
          int64_t{10},
          int64_t{10}
        ),
        int64_t{104},
        int64_t{11},
        int64_t{11}
      ),
      int64_t{113},
      int64_t{4},
      int64_t{10},
      int64_t{8}
    ),
    int64_t{113},
    int64_t{4},
    int64_t{11},
    int64_t{8}
  );
  const auto a29 = xa_r5x_splat32(
    xa_r5x_splat32(a28, int64_t{14}, int64_t{0}, int64_t{4128831}),
    int64_t{13},
    int64_t{0},
    int64_t{1769499}
  );
  const auto a30 = xa_r5x_sse2(
    xa_r5x_sse_imm(
      xa_r5x_sse_imm(
        xa_r5x_sse2(
          xa_r5x_sse2(
            xa_r5x_sse2(
              xa_r5x_sse2(
                xa_asm(a29, movdqa_xx(int64_t{8}, int64_t{10}), movdqa_xx(int64_t{9}, int64_t{11})),
                int64_t{213},
                int64_t{8},
                int64_t{13}
              ),
              int64_t{213},
              int64_t{9},
              int64_t{13}
            ),
            int64_t{253},
            int64_t{8},
            int64_t{14}
          ),
          int64_t{253},
          int64_t{9},
          int64_t{14}
        ),
        int64_t{113},
        int64_t{4},
        int64_t{8},
        int64_t{7}
      ),
      int64_t{113},
      int64_t{4},
      int64_t{9},
      int64_t{7}
    ),
    int64_t{99},
    int64_t{8},
    int64_t{9}
  );
  const auto a31 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_asm(
        a30,
        movdqu_xm(int64_t{12}, int64_t{4}, int64_t{0}),
        movdqu_xm(int64_t{13}, int64_t{4}, int64_t{48})
      ),
      int64_t{219},
      int64_t{13},
      int64_t{12}
    ),
    int64_t{235},
    int64_t{13},
    int64_t{8}
  );
  const auto a32 = xa_r5x_lpf_xor80(
    xa_r5x_sse2(xa_r5x_lpf_xor80(a31, int64_t{3}), int64_t{236}, int64_t{3}, int64_t{13}),
    int64_t{3}
  );
  const auto a33 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_asm(a32, movdqu_xm(int64_t{13}, int64_t{4}, int64_t{32})),
      int64_t{219},
      int64_t{13},
      int64_t{12}
    ),
    int64_t{235},
    int64_t{13},
    int64_t{8}
  );
  const auto a34 = xa_r5x_lpf_xor80(
    xa_r5x_sse2(xa_r5x_lpf_xor80(a33, int64_t{4}), int64_t{232}, int64_t{4}, int64_t{13}),
    int64_t{4}
  );
  const auto a35 = xa_r5x_splat32(a34, int64_t{13}, int64_t{0}, int64_t{1179666});
  const auto a36 = xa_r5x_sse2(
    xa_r5x_sse_imm(
      xa_r5x_sse_imm(
        xa_r5x_sse2(
          xa_r5x_sse2(
            xa_r5x_sse2(
              xa_r5x_sse2(
                xa_asm(a35, movdqa_xx(int64_t{8}, int64_t{10}), movdqa_xx(int64_t{9}, int64_t{11})),
                int64_t{213},
                int64_t{8},
                int64_t{13}
              ),
              int64_t{213},
              int64_t{9},
              int64_t{13}
            ),
            int64_t{253},
            int64_t{8},
            int64_t{14}
          ),
          int64_t{253},
          int64_t{9},
          int64_t{14}
        ),
        int64_t{113},
        int64_t{4},
        int64_t{8},
        int64_t{7}
      ),
      int64_t{113},
      int64_t{4},
      int64_t{9},
      int64_t{7}
    ),
    int64_t{99},
    int64_t{8},
    int64_t{9}
  );
  const auto a37 = xa_r5x_lpf_xor80(
    xa_r5x_sse2(
      xa_r5x_lpf_xor80(
        xa_r5x_lpf_xor80(
          xa_r5x_sse2(xa_r5x_lpf_xor80(a36, int64_t{2}), int64_t{236}, int64_t{2}, int64_t{8}),
          int64_t{2}
        ),
        int64_t{5}
      ),
      int64_t{232},
      int64_t{5},
      int64_t{8}
    ),
    int64_t{5}
  );
  const auto a38 = xa_r5x_splat32(a37, int64_t{13}, int64_t{0}, int64_t{589833});
  const auto a39 = xa_r5x_sse2(
    xa_r5x_sse_imm(
      xa_r5x_sse_imm(
        xa_r5x_sse2(
          xa_r5x_sse2(
            xa_r5x_sse2(
              xa_r5x_sse2(
                xa_asm(a38, movdqa_xx(int64_t{8}, int64_t{10}), movdqa_xx(int64_t{9}, int64_t{11})),
                int64_t{213},
                int64_t{8},
                int64_t{13}
              ),
              int64_t{213},
              int64_t{9},
              int64_t{13}
            ),
            int64_t{253},
            int64_t{8},
            int64_t{14}
          ),
          int64_t{253},
          int64_t{9},
          int64_t{14}
        ),
        int64_t{113},
        int64_t{4},
        int64_t{8},
        int64_t{7}
      ),
      int64_t{113},
      int64_t{4},
      int64_t{9},
      int64_t{7}
    ),
    int64_t{99},
    int64_t{8},
    int64_t{9}
  );
  const auto a40 = xa_r5x_lpf_xor80(
    xa_r5x_sse2(
      xa_r5x_lpf_xor80(
        xa_r5x_lpf_xor80(
          xa_r5x_sse2(xa_r5x_lpf_xor80(a39, int64_t{1}), int64_t{236}, int64_t{1}, int64_t{8}),
          int64_t{1}
        ),
        int64_t{6}
      ),
      int64_t{232},
      int64_t{6},
      int64_t{8}
    ),
    int64_t{6}
  );
  const auto a41 = xa_asm(a40, jmp((linner + int64_t{1})), label(linner));
  const auto a42 = xa_r5x_lpf_xor80(
    xa_r5x_sse2(
      xa_r5x_lpf_xor80(
        xa_r5x_lpf_xor80(
          xa_r5x_sse2(xa_r5x_lpf_xor80(a41, int64_t{3}), int64_t{236}, int64_t{3}, int64_t{10}),
          int64_t{3}
        ),
        int64_t{4}
      ),
      int64_t{232},
      int64_t{4},
      int64_t{11}
    ),
    int64_t{4}
  );
  const auto a49 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse_imm(
        xa_r5x_sse2(
          xa_r5x_lpf_xor80(
            xa_asm(
              xa_r5x_sse2(
                xa_asm(a42, movdqu_xm(int64_t{10}, int64_t{4}, int64_t{0})),
                int64_t{223},
                int64_t{10},
                int64_t{11}
              ),
              movdqu_xm(int64_t{12}, int64_t{0}, int64_t{96}),
              movdqu_xm(int64_t{13}, int64_t{0}, int64_t{16}),
              movdqu_xm(int64_t{14}, int64_t{0}, int64_t{112})
            ),
            int64_t{10}
          ),
          int64_t{252},
          int64_t{10},
          int64_t{12}
        ),
        int64_t{113},
        int64_t{2},
        int64_t{10},
        int64_t{1}
      ),
      int64_t{219},
      int64_t{10},
      int64_t{13}
    ),
    int64_t{248},
    int64_t{10},
    int64_t{14}
  );
  const auto a54 = xa_r5x_lpf_xor80(
    xa_r5x_sse2(
      xa_r5x_lpf_xor80(
        xa_r5x_lpf_xor80(
          xa_r5x_sse2(xa_r5x_lpf_xor80(a49, int64_t{2}), int64_t{236}, int64_t{2}, int64_t{10}),
          int64_t{2}
        ),
        int64_t{5}
      ),
      int64_t{232},
      int64_t{5},
      int64_t{10}
    ),
    int64_t{5}
  );
  return xa_asm(a54, label((linner + int64_t{1})));
}

/// Transpose 8x8 u8 in xmm0..xmm7 in-place (clobbers xmm8..xmm15).
[[nodiscard]] AlVal xa_r5x_tr8x8_u8(auto acc) {
  const auto a0 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(acc, int64_t{96}, int64_t{0}, int64_t{1}),
        int64_t{96},
        int64_t{2},
        int64_t{3}
      ),
      int64_t{96},
      int64_t{4},
      int64_t{5}
    ),
    int64_t{96},
    int64_t{6},
    int64_t{7}
  );
  const auto a1 = xa_asm(a0, movdqa_xx(int64_t{8}, int64_t{0}), movdqa_xx(int64_t{9}, int64_t{4}));
  const auto a2 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(a1, int64_t{97}, int64_t{0}, int64_t{2}),
        int64_t{105},
        int64_t{8},
        int64_t{2}
      ),
      int64_t{97},
      int64_t{4},
      int64_t{6}
    ),
    int64_t{105},
    int64_t{9},
    int64_t{6}
  );
  const auto a3 = xa_asm(
    a2,
    movdqa_xx(int64_t{1}, int64_t{0}),
    movdqa_xx(int64_t{2}, int64_t{8}),
    movdqa_xx(int64_t{3}, int64_t{8})
  );
  const auto a4 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(a3, int64_t{98}, int64_t{0}, int64_t{4}),
        int64_t{106},
        int64_t{1},
        int64_t{4}
      ),
      int64_t{98},
      int64_t{2},
      int64_t{9}
    ),
    int64_t{106},
    int64_t{3},
    int64_t{9}
  );
  return xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_asm(
            a4,
            movdqa_xx(int64_t{4}, int64_t{2}),
            movdqa_xx(int64_t{6}, int64_t{3}),
            movdqa_xx(int64_t{2}, int64_t{1}),
            movdqa_xx(int64_t{1}, int64_t{0}),
            movdqa_xx(int64_t{3}, int64_t{2}),
            movdqa_xx(int64_t{5}, int64_t{4}),
            movdqa_xx(int64_t{7}, int64_t{6})
          ),
          int64_t{109},
          int64_t{1},
          int64_t{0}
        ),
        int64_t{109},
        int64_t{3},
        int64_t{2}
      ),
      int64_t{109},
      int64_t{5},
      int64_t{4}
    ),
    int64_t{109},
    int64_t{7},
    int64_t{6}
  );
}

/// Load 8 qwords from [rcx + r*rdx] into lo64 (`hi=nil`) or hi64 (`hi=t`, movhpd `66 0F 16 /r`) of xmm0..xmm7.
[[nodiscard]] AlVal xa_r5x_lpf_ld8(auto acc, auto r, auto hi) {
  if (r >= int64_t{8}) {
    return acc;
  } else {
    const auto a0 = [&]() -> AlVal {
      if (al_truthy(hi)) {
        return xa_r5x_raw(
          acc,
          al_list(int64_t{102}, int64_t{15}, int64_t{22}, ((r * int64_t{8}) + int64_t{1}))
        );
      } else {
        return xa_r5x_movq_xm(acc, r, int64_t{1}, int64_t{0});
      }
    }();
    return xa_r5x_lpf_ld8(xa_asm(a0, add_rr(int64_t{1}, int64_t{2})), (r + int64_t{1}), hi);
  }
}

/// Emit `movhpd [rcx], xmm_r` (`66 0F 17 /r`, stores hi64 of xmm0..7 directly to [rcx]).
[[nodiscard]] AlVal xa_r5x_movhpd_mx(auto acc, auto r) {
  return xa_r5x_raw(
    acc,
    al_list(int64_t{102}, int64_t{15}, int64_t{23}, ((r * int64_t{8}) + int64_t{1}))
  );
}

/// Save/load/merge 8 qwords between xmm0..xmm7 and [rcx+0..56] (rcx = rsp+104, disp8 <= 56, base!=rsp!) for 1-pass V-16 LPF.
[[nodiscard]] AlVal xa_r5x_lpf_q8(auto acc, auto op, auto r) {
  if (r >= int64_t{8}) {
    return acc;
  } else {
    const auto off = (r * int64_t{8});
    return xa_r5x_lpf_q8(
      [&]() -> AlVal {
        if (op == int64_t{0}) {
          return xa_r5x_movq_mx(acc, int64_t{1}, off, r);
        } else if (op == int64_t{1}) {
          return xa_asm(
            xa_r5x_sse2(
              xa_r5x_movq_xm(acc, int64_t{8}, int64_t{1}, off),
              int64_t{108},
              int64_t{8},
              r
            ),
            movdqa_xx(r, int64_t{8})
          );
        } else if (op == int64_t{2}) {
          return xa_r5x_movq_mx(
            xa_asm(acc, pshufd_xxi(int64_t{8}, r, int64_t{78})),
            int64_t{1},
            off,
            int64_t{8}
          );
        } else {
          return xa_r5x_movq_xm(acc, r, int64_t{1}, off);
        }
      }(),
      op,
      (r + int64_t{1})
    );
  }
}

/// Emit `rt_r5_vp8_lpf_hw(rdi=mcm, rsi=dp, rdx=stride, rcx=blh) -> rax=cnt`.
/// Unified 1-pass 16-lane SSE2 lpf-core shared by H-16, H-8, V-16 (all 16 rows in 1 core pass!), and V-8!
/// Stack (168B = 8 mod 16): [0]=hev, [16]=fmask, [32]=a1_h, [48]=a2_h, [64]=cnt, [72]=v_rem, [80]=nonhev, [104..167]=v16_q8.
// local
[[nodiscard]] AlVal xa_r5x_vp8_lpf_ir() {
  const auto a0 = xa_asm(
    nullptr,
    label("rt_r5_vp8_lpf_hw"),
    mov_rr(int64_t{0}, int64_t{7}),
    and_ri(int64_t{0}, int64_t{65536}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5v_lpf_go"),
    mov_rr(int64_t{0}, int64_t{7}),
    and_ri(int64_t{0}, int64_t{131072}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5v_dis_res"),
    mov_rr(int64_t{0}, int64_t{7}),
    and_ri(int64_t{0}, int64_t{262144}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5v_dis_idct"),
    mov_rr(int64_t{11}, int64_t{7}),
    shr_ri(int64_t{11}, int64_t{19}),
    jmp("Lr5v_vp8_row_recon"),
    label("Lr5v_dis_idct"),
    mov_rr(int64_t{0}, int64_t{7}),
    and_ri(int64_t{0}, int64_t{524288}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5v_dis_idct_go"),
    mov_rr(int64_t{11}, int64_t{7}),
    shr_ri(int64_t{11}, int64_t{20}),
    jmp("Lr5v_lpf_plane"),
    label("Lr5v_dis_idct_go"),
    mov_rr(int64_t{11}, int64_t{7}),
    shr_ri(int64_t{11}, int64_t{20}),
    jmp("Lr5v_vp8_idct"),
    label("Lr5v_dis_res"),
    mov_rr(int64_t{0}, int64_t{7}),
    and_ri(int64_t{0}, int64_t{262144}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5v_dis_one"),
    mov_rr(int64_t{11}, int64_t{7}),
    shr_ri(int64_t{11}, int64_t{19}),
    jmp("Lr5v_vp8_row_res"),
    label("Lr5v_dis_one"),
    mov_rr(int64_t{0}, int64_t{7}),
    and_ri(int64_t{0}, int64_t{524288}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5v_dis_mb"),
    mov_rr(int64_t{11}, int64_t{7}),
    shr_ri(int64_t{11}, int64_t{20}),
    jmp("Lr5v_vp8_p0_row"),
    label("Lr5v_dis_mb"),
    mov_rr(int64_t{11}, int64_t{7}),
    shr_ri(int64_t{11}, int64_t{20}),
    jmp("Lr5v_vp8_res"),
    label("Lr5v_lpf_go"),
    sub_ri(int64_t{4}, int64_t{168}),
    mov_rr(int64_t{10}, int64_t{7}),
    shr_ri(int64_t{10}, int64_t{4}),
    and_ri(int64_t{10}, int64_t{255}),
    mov_mr(int64_t{4}, int64_t{64}, int64_t{10}),
    mov_rr(int64_t{8}, int64_t{1}),
    shr_ri(int64_t{8}, int64_t{16}),
    and_ri(int64_t{8}, int64_t{255}),
    shl_ri(int64_t{8}, int64_t{1}),
    add_ri(int64_t{8}, int64_t{1}),
    mov_rr(int64_t{9}, int64_t{1}),
    shr_ri(int64_t{9}, int64_t{8}),
    and_ri(int64_t{9}, int64_t{255}),
    mov_rr(int64_t{11}, int64_t{1}),
    and_ri(int64_t{11}, int64_t{255}),
    and_ri(int64_t{7}, int64_t{15}),
    mov_rr(int64_t{10}, int64_t{7}),
    cmp_ri(int64_t{10}, int64_t{2}),
    mov_ri(int64_t{0}, int64_t{0}),
    mov_ri(int64_t{1}, int64_t{1}),
    cmovcc("b", int64_t{0}, int64_t{1}),
    mov_rr(int64_t{10}, int64_t{0}),
    test_ri(int64_t{7}, int64_t{1}),
    jcc("ne", int64_t{10}),
    mov_rr(int64_t{1}, int64_t{6}),
    sub_rr(int64_t{1}, int64_t{2}),
    sub_rr(int64_t{1}, int64_t{2}),
    sub_rr(int64_t{1}, int64_t{2}),
    sub_rr(int64_t{1}, int64_t{2}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{64}),
    cmp_ri(int64_t{0}, int64_t{16}),
    jcc("ne", int64_t{2}),
    movdqu_xm(int64_t{0}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{1}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{2}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{3}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{4}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{5}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{6}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{7}, int64_t{1}, int64_t{0}),
    jmp(int64_t{3}),
    label(int64_t{2})
  );
  const auto a0h = xa_r5x_lpf_ld8(
    xa_asm(
      xa_r5x_lpf_ld8(a0, int64_t{0}, nullptr),
      mov_rm(int64_t{0}, int64_t{4}, int64_t{64}),
      cmp_ri(int64_t{0}, int64_t{17}),
      jcc("ne", int64_t{3}),
      mov_rr(int64_t{1}, int64_t{2}),
      shl_ri(int64_t{1}, int64_t{4}),
      mov_rr(int64_t{0}, int64_t{2}),
      shl_ri(int64_t{0}, int64_t{2}),
      add_rr(int64_t{1}, int64_t{0}),
      add_rr(int64_t{1}, int64_t{6})
    ),
    int64_t{0},
    true
  );
  const auto a2 = xa_r5x_lpf_core(xa_asm(a0h, label(int64_t{3})), int64_t{29}, int64_t{4}, nullptr);
  const auto a3 = xa_asm(
    a2,
    test_ri(int64_t{7}, int64_t{1}),
    jcc("ne", int64_t{22}),
    mov_rr(int64_t{1}, int64_t{6}),
    sub_rr(int64_t{1}, int64_t{2}),
    sub_rr(int64_t{1}, int64_t{2}),
    sub_rr(int64_t{1}, int64_t{2}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{64}),
    cmp_ri(int64_t{0}, int64_t{16}),
    jcc("ne", int64_t{19}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{80}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", int64_t{20}),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("e", int64_t{7}),
    movdqu_mx(int64_t{1}, int64_t{0}, int64_t{1}),
    label(int64_t{7}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_mx(int64_t{1}, int64_t{0}, int64_t{2}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_mx(int64_t{1}, int64_t{0}, int64_t{3}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_mx(int64_t{1}, int64_t{0}, int64_t{4}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_mx(int64_t{1}, int64_t{0}, int64_t{5}),
    add_rr(int64_t{1}, int64_t{2}),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("e", int64_t{29}),
    movdqu_mx(int64_t{1}, int64_t{0}, int64_t{6}),
    jmp(int64_t{29}),
    label(int64_t{20}),
    add_rr(int64_t{1}, int64_t{2}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_mx(int64_t{1}, int64_t{0}, int64_t{3}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_mx(int64_t{1}, int64_t{0}, int64_t{4}),
    jmp(int64_t{29}),
    label(int64_t{19}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{80}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", int64_t{21}),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("e", int64_t{8})
  );
  const auto a4a = xa_r5x_movq_mx(
    xa_asm(
      xa_r5x_movq_mx(
        xa_asm(
          xa_r5x_movq_mx(
            xa_asm(
              xa_r5x_movq_mx(
                xa_asm(
                  xa_r5x_movq_mx(
                    xa_asm(
                      xa_r5x_movq_mx(a3, int64_t{1}, int64_t{0}, int64_t{1}),
                      label(int64_t{8}),
                      add_rr(int64_t{1}, int64_t{2})
                    ),
                    int64_t{1},
                    int64_t{0},
                    int64_t{2}
                  ),
                  add_rr(int64_t{1}, int64_t{2})
                ),
                int64_t{1},
                int64_t{0},
                int64_t{3}
              ),
              add_rr(int64_t{1}, int64_t{2})
            ),
            int64_t{1},
            int64_t{0},
            int64_t{4}
          ),
          add_rr(int64_t{1}, int64_t{2})
        ),
        int64_t{1},
        int64_t{0},
        int64_t{5}
      ),
      add_rr(int64_t{1}, int64_t{2}),
      cmp_ri(int64_t{10}, int64_t{0}),
      jcc("e", int64_t{11})
    ),
    int64_t{1},
    int64_t{0},
    int64_t{6}
  );
  const auto a4b = xa_r5x_movq_mx(
    xa_asm(
      xa_r5x_movq_mx(
        xa_asm(
          a4a,
          jmp(int64_t{11}),
          label(int64_t{21}),
          add_rr(int64_t{1}, int64_t{2}),
          add_rr(int64_t{1}, int64_t{2})
        ),
        int64_t{1},
        int64_t{0},
        int64_t{3}
      ),
      add_rr(int64_t{1}, int64_t{2})
    ),
    int64_t{1},
    int64_t{0},
    int64_t{4}
  );
  const auto a4c = xa_r5x_movhpd_mx(
    xa_asm(
      xa_r5x_movhpd_mx(
        xa_asm(
          xa_r5x_movhpd_mx(
            xa_asm(
              xa_r5x_movhpd_mx(
                xa_asm(
                  xa_r5x_movhpd_mx(
                    xa_asm(
                      xa_r5x_movhpd_mx(
                        xa_asm(
                          a4b,
                          label(int64_t{11}),
                          mov_rm(int64_t{0}, int64_t{4}, int64_t{64}),
                          cmp_ri(int64_t{0}, int64_t{17}),
                          jcc("ne", int64_t{29}),
                          mov_rr(int64_t{1}, int64_t{2}),
                          shl_ri(int64_t{1}, int64_t{4}),
                          mov_rr(int64_t{0}, int64_t{2}),
                          shl_ri(int64_t{0}, int64_t{2}),
                          add_rr(int64_t{1}, int64_t{0}),
                          add_rr(int64_t{1}, int64_t{2}),
                          add_rr(int64_t{1}, int64_t{6}),
                          mov_rm(int64_t{0}, int64_t{4}, int64_t{80}),
                          cmp_ri(int64_t{0}, int64_t{0}),
                          jcc("e", int64_t{13}),
                          cmp_ri(int64_t{10}, int64_t{0}),
                          jcc("e", int64_t{12})
                        ),
                        int64_t{1}
                      ),
                      label(int64_t{12}),
                      add_rr(int64_t{1}, int64_t{2})
                    ),
                    int64_t{2}
                  ),
                  add_rr(int64_t{1}, int64_t{2})
                ),
                int64_t{3}
              ),
              add_rr(int64_t{1}, int64_t{2})
            ),
            int64_t{4}
          ),
          add_rr(int64_t{1}, int64_t{2})
        ),
        int64_t{5}
      ),
      add_rr(int64_t{1}, int64_t{2}),
      cmp_ri(int64_t{10}, int64_t{0}),
      jcc("e", int64_t{29})
    ),
    int64_t{6}
  );
  const auto a4 = xa_r5x_movhpd_mx(
    xa_asm(
      xa_r5x_movhpd_mx(
        xa_asm(
          a4c,
          jmp(int64_t{29}),
          label(int64_t{13}),
          add_rr(int64_t{1}, int64_t{2}),
          add_rr(int64_t{1}, int64_t{2})
        ),
        int64_t{3}
      ),
      add_rr(int64_t{1}, int64_t{2})
    ),
    int64_t{4}
  );
  const auto a5 = xa_asm(
    xa_r5x_tr8x8_u8(
      xa_r5x_lpf_ld8(
        xa_asm(
          a4,
          jmp(int64_t{29}),
          label(int64_t{10}),
          mov_rr(int64_t{1}, int64_t{6}),
          sub_ri(int64_t{1}, int64_t{4})
        ),
        int64_t{0},
        nullptr
      )
    ),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{64}),
    cmp_ri(int64_t{0}, int64_t{8}),
    jcc("e", int64_t{3}),
    mov_rr(int64_t{1}, int64_t{4}),
    add_ri(int64_t{1}, int64_t{104})
  );
  const auto a6 = xa_asm(
    xa_r5x_lpf_q8(
      xa_asm(
        xa_r5x_tr8x8_u8(
          xa_r5x_lpf_ld8(
            xa_asm(
              xa_r5x_lpf_q8(a5, int64_t{0}, int64_t{0}),
              mov_rr(int64_t{1}, int64_t{2}),
              shl_ri(int64_t{1}, int64_t{3}),
              mov_rm(int64_t{0}, int64_t{4}, int64_t{64}),
              cmp_ri(int64_t{0}, int64_t{17}),
              jcc("ne", int64_t{16}),
              mov_rr(int64_t{0}, int64_t{1}),
              add_rr(int64_t{1}, int64_t{0}),
              add_rr(int64_t{1}, int64_t{0}),
              label(int64_t{16}),
              add_rr(int64_t{1}, int64_t{6}),
              sub_ri(int64_t{1}, int64_t{4})
            ),
            int64_t{0},
            nullptr
          )
        ),
        mov_rr(int64_t{1}, int64_t{4}),
        add_ri(int64_t{1}, int64_t{104})
      ),
      int64_t{1},
      int64_t{0}
    ),
    jmp(int64_t{3})
  );
  const auto a7mb = xa_asm(
    xa_r5x_lpf_q8(
      xa_asm(
        a6,
        label(int64_t{22}),
        mov_rm(int64_t{0}, int64_t{4}, int64_t{64}),
        cmp_ri(int64_t{0}, int64_t{8}),
        jcc("e", int64_t{23}),
        mov_rr(int64_t{1}, int64_t{4}),
        add_ri(int64_t{1}, int64_t{104})
      ),
      int64_t{2},
      int64_t{0}
    ),
    mov_ri(int64_t{0}, int64_t{2}),
    mov_mr(int64_t{4}, int64_t{72}, int64_t{0}),
    jmp(int64_t{25}),
    label(int64_t{23}),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{72}, int64_t{0}),
    label(int64_t{25})
  );
  const auto a8 = xa_r5x_lpf_vstore_mb(
    xa_asm(
      xa_r5x_tr8x8_u8(a7mb),
      mov_rr(int64_t{1}, int64_t{6}),
      sub_ri(int64_t{1}, int64_t{4})
    ),
    int64_t{0}
  );
  const auto a9 = xa_asm(
    xa_r5x_lpf_q8(
      xa_asm(
        a8,
        mov_rm(int64_t{0}, int64_t{4}, int64_t{72}),
        sub_ri(int64_t{0}, int64_t{1}),
        mov_mr(int64_t{4}, int64_t{72}, int64_t{0}),
        jcc("e", int64_t{29}),
        mov_rr(int64_t{0}, int64_t{2}),
        shl_ri(int64_t{0}, int64_t{3}),
        mov_rm(int64_t{1}, int64_t{4}, int64_t{64}),
        cmp_ri(int64_t{1}, int64_t{17}),
        jcc("ne", int64_t{28}),
        mov_rr(int64_t{1}, int64_t{0}),
        add_rr(int64_t{0}, int64_t{1}),
        add_rr(int64_t{0}, int64_t{1}),
        label(int64_t{28}),
        add_rr(int64_t{6}, int64_t{0}),
        mov_rr(int64_t{1}, int64_t{4}),
        add_ri(int64_t{1}, int64_t{104})
      ),
      int64_t{3},
      int64_t{0}
    ),
    jmp(int64_t{25})
  );
  return al_reverse(xa_r5x_vp8_lpf_plane_onto(
    xa_r5x_vp8_p0_row_onto(
      xa_r5x_vp8_row_recon_onto(
        xa_r5x_vp8_row_res_onto(
          xa_r5x_vp8_idct_onto(
            xa_r5x_vp8_res_onto(
              xa_asm(
                a9,
                label(int64_t{29}),
                mov_rm(int64_t{0}, int64_t{4}, int64_t{64}),
                add_ri(int64_t{4}, int64_t{168}),
                ret()
              )
            )
          )
        )
      )
    )
  ));
}

/// Store 8 transposed V-chunk rows from xmm0..xmm7 as 8-byte movq at [rcx] (rcx = edge - 4; p3/q3 untouched -> 0 STLF!).
[[nodiscard]] AlVal xa_r5x_lpf_vstore_mb(auto acc, auto r) {
  if (r >= int64_t{8}) {
    return acc;
  } else {
    return xa_r5x_lpf_vstore_mb(
      xa_asm(xa_r5x_movq_mx(acc, int64_t{1}, int64_t{0}, r), add_rr(int64_t{1}, int64_t{2})),
      (r + int64_t{1})
    );
  }
}

/// Convert a list of byte integers (0..255) into a packed byte string for static data emission.
// local
[[nodiscard]] AlVal xa_r5x_bytes_str(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xa_r5x_bytes_str(al_tail(bs), al_cons(al_bytes_byte(al_head(bs)), acc));
  }
}

/// Repeat byte `b` 16 times onto `acc` for static 128-bit SIMD constant tables.
// local
[[nodiscard]] AlVal xa_r5v_rep16(auto b, auto k, auto acc) {
  if (k >= int64_t{16}) {
    return acc;
  } else {
    return xa_r5v_rep16(b, (k + int64_t{1}), al_cons(b, acc));
  }
}

/// Build packed 128-bit-per-entry constant block from byte list `bs`.
// local
[[nodiscard]] AlVal xa_r5v_lpf_consts_str(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return xa_r5x_bytes_str(al_reverse(acc), nullptr);
  } else {
    return xa_r5v_lpf_consts_str(al_tail(bs), xa_r5v_rep16(al_head(bs), int64_t{0}, acc));
  }
}

/// Emit 256-byte SSSE3 `pshufb` mask table `Lr5pf_shuf`, 128-byte `Lr5v_lpf_consts`, and 16-byte `Lr5vf_fl16` into static data.
[[nodiscard]] AlVal xa_r5x_vp8_p4_shuf_data(auto cmod) {
  [[maybe_unused]] const auto _x_th_1 = cmod;
  [[maybe_unused]] const auto _x_th_2 = xa_cmod_emit_data(al_list(int64_t{50}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_cmod_emit_data(al_list(int64_t{0}, "Lr5pf_shuf"), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_cmod_emit_data(
    al_list(
      int64_t{48},
      xa_r5x_bytes_str(
        sexp(
          int64_t{5},
          int64_t{6},
          int64_t{7},
          int64_t{8},
          int64_t{5},
          int64_t{6},
          int64_t{7},
          int64_t{8},
          int64_t{5},
          int64_t{6},
          int64_t{7},
          int64_t{8},
          int64_t{5},
          int64_t{6},
          int64_t{7},
          int64_t{8},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{3},
          int64_t{3},
          int64_t{3},
          int64_t{3},
          int64_t{2},
          int64_t{2},
          int64_t{2},
          int64_t{2},
          int64_t{1},
          int64_t{1},
          int64_t{1},
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{4},
          int64_t{5},
          int64_t{6},
          int64_t{7},
          int64_t{3},
          int64_t{4},
          int64_t{5},
          int64_t{6},
          int64_t{2},
          int64_t{3},
          int64_t{4},
          int64_t{5},
          int64_t{1},
          int64_t{2},
          int64_t{3},
          int64_t{4},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{4},
          int64_t{5},
          int64_t{6},
          int64_t{7},
          int64_t{3},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{2},
          int64_t{4},
          int64_t{5},
          int64_t{6},
          int64_t{5},
          int64_t{6},
          int64_t{7},
          int64_t{8},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{5},
          int64_t{6},
          int64_t{7},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{6},
          int64_t{7},
          int64_t{8},
          int64_t{9},
          int64_t{7},
          int64_t{8},
          int64_t{9},
          int64_t{10},
          int64_t{8},
          int64_t{9},
          int64_t{10},
          int64_t{11},
          int64_t{9},
          int64_t{10},
          int64_t{11},
          int64_t{12},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{6},
          int64_t{7},
          int64_t{8},
          int64_t{9},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{10},
          int64_t{7},
          int64_t{8},
          int64_t{9},
          int64_t{11},
          int64_t{6},
          int64_t{7},
          int64_t{8},
          int64_t{9},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{7},
          int64_t{8},
          int64_t{9},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{4},
          int64_t{5},
          int64_t{6},
          int64_t{128},
          int64_t{3},
          int64_t{128},
          int64_t{4},
          int64_t{128},
          int64_t{2},
          int64_t{128},
          int64_t{3},
          int64_t{128},
          int64_t{1},
          int64_t{128},
          int64_t{2},
          int64_t{4},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{3},
          int64_t{128},
          int64_t{4},
          int64_t{128},
          int64_t{2},
          int64_t{128},
          int64_t{3},
          int64_t{128},
          int64_t{1},
          int64_t{128},
          int64_t{2},
          int64_t{128},
          int64_t{128},
          int64_t{2},
          int64_t{128},
          int64_t{1},
          int64_t{128},
          int64_t{1},
          int64_t{128},
          int64_t{0},
          int64_t{128},
          int64_t{0},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{3},
          int64_t{128},
          int64_t{2},
          int64_t{128},
          int64_t{2},
          int64_t{128},
          int64_t{1},
          int64_t{128},
          int64_t{1},
          int64_t{128},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        ),
        nullptr
      )
    ),
    _x_th_3
  );
  [[maybe_unused]] const auto _x_th_5 = xa_cmod_emit_data(al_list(int64_t{0}, "Lr5v_lpf_consts"), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_cmod_emit_data(
    al_list(
      int64_t{48},
      xa_r5v_lpf_consts_str(
        sexp(
          int64_t{128},
          int64_t{127},
          int64_t{4},
          int64_t{3},
          int64_t{31},
          int64_t{16},
          int64_t{1},
          int64_t{64}
        ),
        nullptr
      )
    ),
    _x_th_5
  );
  [[maybe_unused]] const auto _x_th_7 = xa_cmod_emit_data(al_list(int64_t{0}, "Lr5vf_fl16"), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_cmod_emit_data(
    al_list(
      int64_t{48},
      xa_r5x_bytes_str(
        sexp(
          int64_t{4},
          int64_t{6},
          int64_t{6},
          int64_t{2},
          int64_t{37},
          int64_t{39},
          int64_t{39},
          int64_t{35},
          int64_t{69},
          int64_t{71},
          int64_t{71},
          int64_t{67},
          int64_t{101},
          int64_t{103},
          int64_t{103},
          int64_t{99}
        ),
        nullptr
      )
    ),
    _x_th_7
  );
  [[maybe_unused]] const auto _x_th_9 = xa_cmod_emit_data(al_list(int64_t{0}, "Lr5v_ntu_tab"), _x_th_8);
  return xa_cmod_emit_data(
    al_list(
      int64_t{48},
      xa_r5x_bytes_str(
        sexp(
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{1},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{128},
          int64_t{1},
          int64_t{2},
          int64_t{4},
          int64_t{8},
          int64_t{16},
          int64_t{32},
          int64_t{64},
          int64_t{128},
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{11},
          int64_t{11},
          int64_t{11},
          int64_t{11},
          int64_t{11},
          int64_t{11},
          int64_t{11},
          int64_t{11},
          int64_t{11},
          int64_t{11},
          int64_t{11},
          int64_t{11},
          int64_t{11},
          int64_t{11},
          int64_t{11},
          int64_t{11},
          int64_t{4},
          int64_t{0},
          int64_t{4},
          int64_t{0},
          int64_t{4},
          int64_t{0},
          int64_t{4},
          int64_t{0},
          int64_t{4},
          int64_t{0},
          int64_t{4},
          int64_t{0},
          int64_t{4},
          int64_t{0},
          int64_t{4},
          int64_t{0}
        ),
        nullptr
      )
    ),
    _x_th_9
  );
}

/// Dispatch R5 hand-assembled x86-64 SysV `x64-hw-leaf` routines by name (returns nil if not an R5 leaf).
[[nodiscard]] AlVal xa_x64_r5_media_leaf_ir(auto fname) {
  if (al_equal(fname, "rt_r5_png_unfilter_hw")) {
    return xa_r5x_png_unfilter_ir();
  } else if (al_equal(fname, "rt_r5_vp8l_xform_hw")) {
    return xa_r5x_vp8l_xform_ir();
  } else if (al_equal(fname, "rt_r5_idct8x8_hw")) {
    return xa_r5x_idct8x8_ir();
  } else if (al_equal(fname, "rt_r5_fdct8x8_hw")) {
    return xa_r5x_fdct8x8_ir();
  } else if (al_equal(fname, "rt_r5_vp8_lpf_hw")) {
    return xa_r5x_vp8_lpf_ir();
  } else {
    return nullptr;
  }
}

