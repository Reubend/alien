// [Alien pure view (cpp) | 14 fns, 0 structs | 7 effectful]
// effects: sys-exec=4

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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
template <typename... Args> inline std::string al_cat(const Args&... args) {
  std::string out;
  (out.append(al_str(args)), ...);
  return out;
}
inline AlVal al_print(const AlVal&) { return nullptr; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }

/// Fixture exercising every Section 3.5 borrow parameter type across all 10 targets.
// local
[[nodiscard]] std::string xar_t21b_all_types_src() {
  return al_cat("(struct Pt (x i64))\n", "(struct Buf (raw i64))\n", "(def- sum-i64 ((p &i64-vec) (i i64)) -> i64 (+ (i64-vec-sum p) (i64-vec-ref p i)))\n", "(def rd ((v (&vec i64)) (pts (&vec Pt)) (m (&map str i64)) (p &i64-vec) (u &u8-vec) (i32v &i32-vec)\n", "         (f64v &f64-vec) (f32v &f32-vec) (s &strbuf) (r (&record (:k i64))) (b &Buf)) -> i64\n", "  (+ (len v) (+ (sum-i64 p 0) (len pts))))\n", "(def caller () -> i64\n", "  (let* (((p !i64-vec) (i64-vec-from-list '(1 2 3))))\n", "    (sum-i64 p 1)))\n");
}

/// Self-contained runnable fixture exercising borrowed `&vec`, `&i64-vec`, re-lending, slice indexing, and `par-let`.
// local
[[nodiscard]] std::string xar_t21b_live_src() {
  return al_cat("(def- pick-i64 ((p &i64-vec) (i i64)) -> i64 (+ (i64-vec-ref p 0) (i64-vec-ref p i)))\n", "(def- relend-slice ((p &i64-vec) (v (&vec i64))) -> i64\n", "  (+ (pick-i64 p 2) (vec-ref v 1)))\n", "(def run-bor () -> i64\n", "  (let* (((p !i64-vec) (i64-vec-make 3 10))\n", "         ((v (!vec i64)) (vec 7 8)))\n", "    (par-let ((a (relend-slice p v)) (c (pick-i64 p 1)))\n", "      (+ a c))))\n");
}

/// Rust-specific live fixture verifying `i64-vec-sum`, negative literal/runtime slice indices, `match` binder
/// shadowing of a borrowed param, `&Buf` lending, re-lending, and `par-let` under `rustc`.
// local
[[nodiscard]] std::string xar_t21b_rust_extra_src() {
  return al_cat("(struct Buf (tag i64))\n", "(data OptVec (NoVec) (OneVec (v i64-vec)))\n", "(def- sum-slice ((p &i64-vec) (i i64)) -> i64 (+ (i64-vec-sum p) (i64-vec-ref p i)))\n", "(def- last-el ((p &i64-vec)) -> i64 (i64-vec-ref p -1))\n", "(def- shadow-match ((p &i64-vec) (o OptVec)) -> i64\n", "  (match o ((OneVec p) (sum-slice p -1)) (NoVec (sum-slice p 0))))\n", "(def- relend-buf ((p &i64-vec) (b &Buf)) -> i64 (+ (sum-slice p -1) (match b ((Buf tag) tag))))\n", "(def run-rs-bor () -> i64\n", "  (let* (((p !i64-vec) (i64-vec-make 3 10))\n", "         (q (i64-vec-make 2 4))\n", "         (b (make-buf 5)))\n", "    (par-let ((a (relend-buf p b))\n", "              (c (last-el p))\n", "              (d (shadow-match p (OneVec q))))\n", "      (+ a (+ c d)))))\n");
}

/// Go-runnable live fixture using `len` / `i64-vec-len` + re-lending + `par-let` (`alLen` returns typed `int64` in Go).
// local
[[nodiscard]] std::string xar_t21b_go_live_src() {
  return al_cat("(def- len-slice ((p &i64-vec)) -> i64 (i64-vec-len p))\n", "(def- relend-go ((p &i64-vec) (v (&vec i64))) -> i64 (+ (len-slice p) (len v)))\n", "(def run-go-bor ((p !i64-vec) (v (!vec i64))) -> i64\n", "  (par-let ((a (relend-go p v)) (c (len-slice p)))\n", "    (+ a c)))\n");
}

/// Check Python, TypeScript, Rust, and C++20 rendered text for every Section 3.5 borrow spelling.
// local
[[nodiscard]] bool xar_t21b_chk_primary(std::string py, std::string ts, std::string rs, std::string cpp) {
  return (al_truthy(xar_has_all(
      py,
      "from collections.abc import Mapping, Sequence",
      "v: Sequence[int]",
      "pts: Sequence[Pt]",
      "m: Mapping[str, int]",
      "p: Sequence[int]",
      "u: Sequence[int]",
      "i32v: Sequence[int]",
      "f64v: Sequence[float]",
      "f32v: Sequence[float]",
      "s: Strbuf",
      "b: Buf"
    )) &&
    al_truthy(xar_has_all(
      ts,
      "v: readonly bigint[]",
      "pts: readonly Pt[]",
      "m: ReadonlyMap<string, bigint>",
      "p: readonly bigint[]",
      "u: Readonly<Uint8Array>",
      "i32v: Readonly<Int32Array>",
      "f64v: Readonly<Float64Array>",
      "f32v: Readonly<Float32Array>",
      "s: Readonly<Strbuf>",
      "Readonly<AlRecord<{ \":k\": bigint }>>",
      "b: Readonly<Buf>"
    )) &&
    al_truthy(xar_has_all(
      rs,
      "v: &[i64]",
      "pts: &[Pt]",
      "m: &HashMap<String, i64>",
      "p: &[i64]",
      "u: &[u8]",
      "i32v: &[i32]",
      "f64v: &[f64]",
      "f32v: &[f32]",
      "s: &Strbuf",
      "r: &HashMap<Val, Val> /* record {",
      "b: &Buf",
      "al_vec_ref(p, i)",
      "fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64)",
      "sum_i64(p, 0)",
      "sum_i64(&p, 1)"
    )) &&
    al_truthy(xar_has_all(
      cpp,
      "const std::vector<int64_t>& v",
      "const std::vector<Pt>& pts",
      "const std::unordered_map<std::string, int64_t>& m",
      "const std::vector<int64_t>& p",
      "const std::vector<uint8_t>& u",
      "const std::vector<int32_t>& i32v",
      "const std::vector<double>& f64v",
      "const std::vector<float>& f32v",
      "const Strbuf& s",
      "const AlMap& /* record {",
      "const Buf& b"
    )));
}

/// Check Go, Swift, Kotlin, Erlang, and compact rendered text for every Section 3.5 borrow spelling.
// local
[[nodiscard]] bool xar_t21b_chk_secondary(std::string go_s, std::string sw, std::string kt, std::string erl, std::string cpt) {
  return (al_truthy(xar_has_all(
      go_s,
      "// &borrow:",
      "v []int64",
      "pts []Pt",
      "m map[string]int64",
      "p []int64",
      "u []uint8",
      "i32v []int32",
      "f64v []float64",
      "f32v []float32",
      "s Strbuf",
      "r map[any]any /* record {",
      "b Buf"
    )) &&
    al_truthy(xar_has_all(
      sw,
      "_ v: [Int64]",
      "_ pts: [Pt]",
      "_ m: [String: Int64]",
      "_ p: [Int64]",
      "_ u: [UInt8]",
      "_ i32v: [Int32]",
      "_ f64v: [Double]",
      "_ f32v: [Float]",
      "_ s: Strbuf",
      "_ b: Buf"
    )) &&
    al_truthy(xar_has_all(
      kt,
      "v: List<Long>",
      "pts: List<Pt>",
      "m: Map<String, Long>",
      "p: LongArray",
      "u: ByteArray",
      "i32v: IntArray",
      "f64v: DoubleArray",
      "f32v: FloatArray",
      "s: Strbuf",
      "b: Buf"
    )) &&
    al_truthy(xar_has_all(
      erl,
      "% &borrow:",
      "list(integer())",
      "list(pt())",
      "#{string() => integer()}",
      "list(float())",
      "strbuf()",
      "buf()"
    )) &&
    al_truthy(xar_has_all(
      cpt,
      "(&vec i64)",
      "(&vec Pt)",
      "(&map str i64)",
      "&i64-vec",
      "&u8-vec",
      "&i32-vec",
      "&f64-vec",
      "&f32-vec",
      "&strbuf",
      "(&record (:k i64))",
      "&Buf"
    )) &&
    (!al_is_null(al_head(xar_parse_lisp(cpt)))));
}

/// Compile and run the live C++20 borrow fixture under `g++ -std=c++20`, or emit `[SKIP]` if absent.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t21b_run_cpp(auto td, std::string cpp, std::string want) {
  const auto gp = xar_which_cached("g++", td);
  if (al_equal(gp, "")) {
    (void)(xar_skip("g++", "t21b-borrows g++ -std=c++20", al_cat(td, "/x")));
    return true;
  } else {
    const auto src = xar_path_join(td, "t21b_bor.cpp");
    const auto exe = xar_path_join(td, "t21b_bor_cpp");
    const auto drv = "\n#include <iostream>\nint main() { std::cout << run_bor() << \"\\n\"; return 0; }\n";
    [[maybe_unused]] const auto _w = al_write_file(src, al_cat(cpp, drv));
    const auto cr = al_sys_exec(al_list(gp, "-std=c++20", "-O1", "-o", exe, src), "");
    (void)(xar_safe_unlink(src));
    if (!(al_head(cr) == int64_t{0})) {
      (void)(al_print(al_cat("  t21b-borrows g++: ", xar_trim(al_nth(int64_t{2}, cr)))));
      return false;
    } else {
      const auto rr = al_sys_exec(al_list(exe), "");
      (void)(xar_safe_unlink(exe));
      if ((al_head(rr) == int64_t{0}) && al_equal(xar_trim(al_head(al_tail(rr))), want)) {
        return true;
      } else {
        (void)(al_print(al_cat("  t21b-borrows cpp run: got=", xar_trim(al_head(al_tail(rr))), " want=", want)));
        return false;
      }
    }
  }
}

/// C++20 fixture whose borrowed element types carry their own record/length comments inside template arguments.
// local
[[nodiscard]] std::string xar_t21b_cpp_nested_src() {
  return al_cat("(def- mk-k ((k i64)) -> (record (:k i64)) (map ':k k))\n", "(def- nrec ((rs (&vec (record (:k i64))))) -> i64 (+ (len rs) (get (vec-ref rs 0) ':k)))\n", "(def- nrec1 ((r (&record (:k i64)))) -> i64 (get r ':k))\n", "(def- nopt ((os (&vec (? (record (:k i64)))))) -> i64 (len os))\n", "(def- nlen ((vv (&vec (vec i64 3)))) -> i64 (len vv))\n", "(def- nkey ((m (&map (record (:k i64)) i64))) -> i64 (len m))\n", "(def- nfns ((fs (&vec (fn ((record (:k i64))) i64)))) -> i64 (len fs))\n", "(def- nfix ((v (&vec i64 3))) -> i64 (len v))\n", "(def run-bor () -> i64\n", "  (let* (((rs (vec (record (:k i64)))) (vec (mk-k 5) (mk-k 6))))\n", "    (+ (nrec rs) (nrec1 (mk-k 3)))))\n");
}

/// A borrowed C++20 parameter is `const T&` around the whole type: the `&` goes before a top-level trailing comment
/// only, never into a nested `std::vector<AlMap /* record */>` argument (which formed `std::vector<AlMap&>`).
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t21b_chk_cpp_nested(auto td) {
  const auto src = xar_t21b_cpp_nested_src();
  const auto cpp = xar_st_m_rs(src, al_tail(xar_parse_lisp(src)), "cpp", nullptr);
  const auto shape_ok = al_and(
    xar_has_all(
      cpp,
      "const std::vector<AlMap /* record {:k: int64_t} */>& rs",
      "const AlMap& /* record {:k: int64_t} */ r",
      "const std::vector<std::optional<AlMap /* record {:k: int64_t} */>>& os",
      "const std::vector<std::vector<int64_t> /* len=3 */>& vv",
      "const std::unordered_map<AlMap /* record {:k: int64_t} */, int64_t>& m",
      "const std::vector<std::function<int64_t(AlMap /* record {:k: int64_t} */)>>& fs",
      "const std::vector<int64_t>& /* len=3 */ v"
    ),
    [&]() -> AlVal {
      return ((!(al_truthy(xar_str_contains_p(cpp, "AlMap& /* record {:k: int64_t} */>")))) &&
        (!(al_truthy(xar_str_contains_p(cpp, "AlMap& /* record {:k: int64_t} */)")))) &&
        (!(al_truthy(xar_str_contains_p(cpp, "int64_t>& /* len=3 */>")))));
    }
  );
  if (!al_truthy(shape_ok)) {
    (void)(al_print("  t21b-borrows cpp nested: a borrow `&` landed inside a template argument"));
  }
  return (al_truthy(shape_ok) && xar_t21b_run_cpp(td, cpp, "10"));
}

/// Verify singleton symbol types and JSDoc docblocks containing `*/`, `/*`, `opt/*/bin`, `/*/*/`, and `/**/*/`
/// are sanitized across Rust, Go, C++20, JS, and TS and pass live toolchains (`rustc`, `gofmt`, `g++`, `node`).
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t21b_chk_sym_cmt(auto td) {
  const auto src = al_cat(";; path opt/*/bin and a/*/ globalThis.pwned = 1; //\n", "(def sym-cmt ((a '|a*/b|) (b '|c/*d|) (c '|opt/*/bin|) (d '|/*/*/|) (e '|/**/*/|) (f '|/*/|) (g '|*/*|)) -> '|opt/*/bin| c)\n", "(def run-bor () -> i64 (if (equal (sym-cmt '|a*/b| '|c/*d| '|opt/*/bin| '|/*/*/| '|/**/*/| '|/*/| '|*/*|) '|opt/*/bin|) 10 0))\n");
  const auto forms = al_tail(xar_parse_lisp(src));
  const auto rs = xar_st_m_rs(src, forms, "rust", nullptr);
  const auto go_s = xar_st_m_rs(src, forms, "go", nullptr);
  const auto cpp = xar_st_m_rs(src, forms, "cpp", nullptr);
  const auto js = xar_st_m_rs(src, forms, "js", nullptr);
  const auto ts = xar_st_m_rs(src, forms, "ts", nullptr);
  const auto txt_ok = al_and(
    xar_has_all(
      rs,
      "Symbol /* 'a* /b */",
      "Symbol /* 'c/ *d */",
      "Symbol /* 'opt/ * /bin */",
      "Symbol /* '/ * / * / */",
      "Symbol /* '/ ** / * / */",
      "Symbol /* '/ * / */",
      "Symbol /* '* / * */"
    ),
    [&]() -> AlVal {
      return al_and(
        xar_has_all(
          go_s,
          "AlSym /* 'opt/ * /bin */",
          "AlSym /* '/ * / * / */",
          "AlSym /* '/ ** / * / */"
        ),
        [&]() -> AlVal {
          return al_and(
            xar_has_all(
              cpp,
              "AlSym /* 'opt/ * /bin */",
              "AlSym /* '/ * / * / */",
              "AlSym /* '/ ** / * / */"
            ),
            [&]() -> AlVal {
              return al_and(
                xar_has_all(js, "opt/ * /bin", "a/ * / globalThis.pwned = 1; //"),
                [&]() -> AlVal {
                  return al_and(
                    xar_has_all(ts, "opt/ * /bin", "a/ * / globalThis.pwned = 1; //"),
                    [&]() -> AlVal {
                      return ((!(al_truthy(xar_str_contains_p(rs, "'a*/b")))) &&
                        (!(al_truthy(xar_str_contains_p(rs, "'c/*d")))) &&
                        (!(al_truthy(xar_str_contains_p(rs, "opt/ */bin")))) &&
                        (!(al_truthy(xar_str_contains_p(js, "opt/ */bin")))) &&
                        (!(al_truthy(xar_str_contains_p(js, "a/ */")))) &&
                        (!(al_truthy(xar_str_contains_p(ts, "opt/ */bin")))));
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
  const auto f_js = xar_path_join(td, "t21b_symcmt.js");
  [[maybe_unused]] const auto _wj = al_write_file(f_js, js);
  const auto js_ok = [&]() -> AlVal {
    const auto [ok, _e] = xar_validate_js(f_js);
    return ok;
  }();
  [[maybe_unused]] const auto _uj = xar_safe_unlink(f_js);
  const auto f_go = xar_path_join(td, "t21b_symcmt.go");
  [[maybe_unused]] const auto _wg = al_write_file(f_go, go_s);
  const auto gf_ok = [&]() -> AlVal {
    const auto [ok, _e] = xar_validate_go(f_go);
    return ok;
  }();
  [[maybe_unused]] const auto _ug = xar_safe_unlink(f_go);
  const auto cpp_ok = xar_t21b_run_cpp(td, cpp, "10");
  const auto rs_pre = "type Symbol = &'static str;\nfn sym(s: &'static str) -> Symbol { s }\n";
  const auto rs_ok = xar_t18_st_run_rust(
    td,
    "t21b_symcmt",
    rs_pre,
    rs,
    "fn main() { println!(\"{}\", run_bor()); }\n",
    "10"
  );
  return (al_truthy(txt_ok) &&
    al_truthy(js_ok) &&
    al_truthy(gf_ok) &&
    al_truthy(cpp_ok) &&
    al_truthy(rs_ok));
}

/// Verify record-field key comments containing overlapping `/*`/`*/` (such as `:p/*/q`, `:/*/*/`, `:/**/*/`, `:*/*`)
/// use the 1-byte advance in `xar-cpp-sanitize-comment` across Rust, Go, C++20, Swift, and Kotlin and pass live toolchains.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t21b_chk_rec_cmt(auto td) {
  const auto src = al_cat("(def rec-cmt ((r (record (|:p/*/q| i64) (|:/*/*/| i64) (|:/**/*/| i64) (|:*/*| i64)))) -> i64 10)\n", "(def run-bor () -> i64 10)\n");
  const auto forms = al_tail(xar_parse_lisp(src));
  const auto rs = xar_st_m_rs(src, forms, "rust", nullptr);
  const auto go_s = xar_st_m_rs(src, forms, "go", nullptr);
  const auto cpp = xar_st_m_rs(src, forms, "cpp", nullptr);
  const auto sw = xar_st_m_rs(src, forms, "swift", nullptr);
  const auto kt = xar_st_m_rs(src, forms, "kotlin", nullptr);
  const auto unit_ok = (al_equal(xar_cpp_sanitize_comment(":p/*/q", true), ":p/ * /q") &&
    al_equal(xar_cpp_sanitize_comment(":/*/*/", true), ":/ * / * /") &&
    al_equal(xar_cpp_sanitize_comment(":/**/*/", true), ":/ ** / * /") &&
    al_equal(xar_cpp_sanitize_comment(":*/*", true), ":* / *"));
  const auto txt_ok = al_and(
    unit_ok,
    [&]() -> AlVal {
      return al_and(
        xar_has_all(rs, ":p/ * /q: i64", ":* / *: i64", ":* /: i64"),
        [&]() -> AlVal {
          return al_and(
            xar_has_all(go_s, ":p/ * /q int64", ":* / * int64", ":* / int64"),
            [&]() -> AlVal {
              return al_and(
                xar_has_all(cpp, ":p/ * /q: int64_t", ":* / *: int64_t", ":* /: int64_t"),
                [&]() -> AlVal {
                  return al_and(
                    xar_has_all(sw, ":p/ * /q: Int64", ":* / *: Int64", ":* /: Int64"),
                    [&]() -> AlVal {
                      return al_and(
                        xar_has_all(kt, ":p/ * /q: Long", ":* / *: Long", ":* /: Long"),
                        [&]() -> AlVal {
                          return ((!(al_truthy(xar_str_contains_p(rs, ":p/ */q")))) &&
                            (!(al_truthy(xar_str_contains_p(go_s, ":p/ */q")))) &&
                            (!(al_truthy(xar_str_contains_p(cpp, ":p/ */q")))) &&
                            (!(al_truthy(xar_str_contains_p(sw, ":p/ */q")))) &&
                            (!(al_truthy(xar_str_contains_p(kt, ":p/ */q")))));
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
  const auto f_go = xar_path_join(td, "t21b_reccmt.go");
  [[maybe_unused]] const auto _wg = al_write_file(f_go, go_s);
  const auto gf_ok = [&]() -> AlVal {
    const auto [ok, _e] = xar_validate_go(f_go);
    return ok;
  }();
  [[maybe_unused]] const auto _ug = xar_safe_unlink(f_go);
  const auto cpp_ok = xar_t21b_run_cpp(td, cpp, "10");
  const auto rs_pre = "use std::collections::HashMap;\n#[derive(Clone, Eq, PartialEq, Hash)] struct Val;\n";
  const auto rs_ok = xar_t18_st_run_rust(
    td,
    "t21b_reccmt",
    rs_pre,
    rs,
    "fn main() { println!(\"{}\", run_bor()); }\n",
    "10"
  );
  return (al_truthy(txt_ok) && al_truthy(gf_ok) && al_truthy(cpp_ok) && al_truthy(rs_ok));
}

/// Syntax/type-check the live Swift and Kotlin borrow views when their optional compilers exist, else emit `[SKIP]`.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t21b_check_swift_kotlin(auto td, std::string sw, std::string kt) {
  const auto swb = xar_which_cached("swiftc", td);
  const auto sw_ok = [&]() -> AlVal {
    if (al_equal(swb, "")) {
      (void)(xar_skip("swiftc", "t21b-borrows swiftc", al_cat(td, "/x")));
      return true;
    } else {
      const auto p = xar_path_join(td, "t21b_bor.swift");
      [[maybe_unused]] const auto _w = al_write_file(p, sw);
      const auto r = al_sys_exec(al_list(swb, "-typecheck", p), "");
      (void)(xar_safe_unlink(p));
      return (al_head(r) == int64_t{0});
    }
  }();
  const auto ktb = xar_which_cached("kotlinc", td);
  const auto kt_ok = [&]() -> AlVal {
    if (al_equal(ktb, "")) {
      (void)(xar_skip("kotlinc", "t21b-borrows kotlinc", al_cat(td, "/x")));
      return true;
    } else {
      const auto p = xar_path_join(td, "t21b_bor.kt");
      const auto jar = xar_path_join(td, "t21b_bor.jar");
      [[maybe_unused]] const auto _w = al_write_file(p, kt);
      const auto r = al_sys_exec(al_list(ktb, p, "-d", jar), "");
      (void)(xar_safe_unlink(p));
      (void)(xar_safe_unlink(jar));
      return (al_head(r) == int64_t{0});
    }
  }();
  return (al_truthy(sw_ok) && al_truthy(kt_ok));
}

/// Run live host toolchain checks on the rendered borrow views (`python3`, `node`, `tsc`, `rustc`, `g++`, `gofmt`/`go`, `erlc`, `swiftc`, `kotlinc`).
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t21b_check_toolchains(auto td, std::string py, std::string js, std::string ts, std::string rs, std::string cpp, std::string go_s, std::string erl, std::string sw, std::string kt) {
  const auto py_ok = xar_t18_st_run_py(td, "t21b-borrows", py, "print(run_bor())", "48", true);
  const auto f_js = xar_path_join(td, "t21b_bor.js");
  [[maybe_unused]] const auto _wj = al_write_file(f_js, js);
  const auto js_ok = [&]() -> AlVal {
    const auto [ok, _e] = xar_validate_js(f_js);
    return ok;
  }();
  [[maybe_unused]] const auto _uj = xar_safe_unlink(f_js);
  const auto ts_ok = [&]() -> AlVal {
    const auto [ok, _e] = xar_t15_test_check_tsc(td, "t21b_bor", ts);
    return ok;
  }();
  const auto rs_tail = "fn main() { println!(\"{}\", run_bor()); }\n";
  const auto rs_ok = xar_t18_st_run_rust(td, "t21b_bor", "", rs, rs_tail, "48");
  const auto rsx_src = xar_t21b_rust_extra_src();
  const auto rsx_out = xar_st_m_rs(rsx_src, al_tail(xar_parse_lisp(rsx_src)), "rust", nullptr);
  const auto rsx_ok = al_and(
    xar_has_all(rsx_out, "sum_slice(&p_2, -1)", "al_vec_ref(p, -1)"),
    [&]() -> AlVal {
      return xar_t18_st_run_rust(
        td,
        "t21b_bor_extra",
        "",
        rsx_out,
        "fn main() { println!(\"{}\", run_rs_bor()); }\n",
        "67"
      );
    }
  );
  const auto cpp_ok = xar_t21b_run_cpp(td, cpp, "48");
  const auto f_go = xar_path_join(td, "t21b_bor.go");
  [[maybe_unused]] const auto _wg = al_write_file(f_go, go_s);
  const auto gf_ok = [&]() -> AlVal {
    const auto [ok, _e] = xar_validate_go(f_go);
    return ok;
  }();
  [[maybe_unused]] const auto _ug = xar_safe_unlink(f_go);
  const auto gox_src = xar_t21b_go_live_src();
  const auto gox_out = xar_st_m_rs(gox_src, al_tail(xar_parse_lisp(gox_src)), "go", nullptr);
  const auto go_ok = al_and(
    gf_ok,
    [&]() -> AlVal {
      return xar_t18_st_run_go(
        td,
        "t21bbor",
        gox_out,
        "fmt.Println(runGoBor([]int64{10, 20, 30}, []int64{7, 8}))",
        "8"
      );
    }
  );
  const auto f_erl = xar_path_join(td, "alien_mod.erl");
  [[maybe_unused]] const auto _we = al_write_file(f_erl, erl);
  const auto erl_ok = [&]() -> AlVal {
    const auto [ok, _e] = xar_validate_erl(f_erl, td);
    return ok;
  }();
  [[maybe_unused]] const auto _ue = xar_safe_unlink(f_erl);
  const auto sk_ok = xar_t21b_check_swift_kotlin(td, sw, kt);
  const auto ok = al_and(
    py_ok,
    [&]() -> AlVal {
      return al_and(
        js_ok,
        [&]() -> AlVal {
          return al_and(
            ts_ok,
            [&]() -> AlVal {
              return al_and(
                rs_ok,
                [&]() -> AlVal {
                  return al_and(
                    rsx_ok,
                    [&]() -> AlVal {
                      return al_and(
                        cpp_ok,
                        [&]() -> AlVal {
                          return al_and(go_ok, [&]() -> AlVal { return al_and(erl_ok, [&]() -> AlVal { return sk_ok; }); });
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
  if (!al_truthy(ok)) {
    (void)(al_print(al_cat("  t21b-borrows tc flags: py=", al_str(py_ok), " js=", al_str(js_ok), " ts=", al_str(ts_ok), " rs=", al_str(rs_ok), " rsx=", al_str(rsx_ok), " cpp=", al_str(cpp_ok), " gf=", al_str(gf_ok), " go=", al_str(go_ok), " erl=", al_str(erl_ok), " sk=", al_str(sk_ok))));
  }
  return al_truthy(ok);
}

/// Wave-T21 Pillar B render check: idiomatic `&T` borrow views across all 9 targets, exact compact round-trip,
/// and live toolchain verification (`rustc`, `g++ -std=c++20`, `tsc`, `python3`, `node`, `gofmt`/`go`, `erlc`, `swiftc`, `kotlinc`).
// effects: (!io !fs !exec !try)
[[nodiscard]] bool xar_st_t18c_borrows(auto td) {
  const auto sa = xar_t21b_all_types_src();
  const auto fa = al_tail(xar_parse_lisp(sa));
  const auto py = xar_st_m_rs(sa, fa, "py", nullptr);
  const auto ts = xar_st_m_rs(sa, fa, "ts", nullptr);
  const auto rs = xar_st_m_rs(sa, fa, "rust", nullptr);
  const auto cpp = xar_st_m_rs(sa, fa, "cpp", nullptr);
  const auto go_s = xar_st_m_rs(sa, fa, "go", nullptr);
  const auto sw = xar_st_m_rs(sa, fa, "swift", nullptr);
  const auto kt = xar_st_m_rs(sa, fa, "kotlin", nullptr);
  const auto erl = xar_st_m_rs(sa, fa, "erl", nullptr);
  const auto cpt = xar_st_m_rcmp_src(sa, fa, AlMap{});
  const auto p_ok = xar_t21b_chk_primary(py, ts, rs, cpp);
  const auto s_ok = xar_t21b_chk_secondary(go_s, sw, kt, erl, cpt);
  const auto sl = xar_t21b_live_src();
  const auto fl = al_tail(xar_parse_lisp(sl));
  const auto tc_ok = xar_t21b_check_toolchains(
    td,
    xar_st_m_rs(sl, fl, "py", nullptr),
    xar_st_m_rs(sl, fl, "js", nullptr),
    xar_st_m_rs(sl, fl, "ts", nullptr),
    xar_st_m_rs(sl, fl, "rust", nullptr),
    xar_st_m_rs(sl, fl, "cpp", nullptr),
    xar_st_m_rs(sl, fl, "go", nullptr),
    xar_st_m_rs(sl, fl, "erl", nullptr),
    xar_st_m_rs(sl, fl, "swift", nullptr),
    xar_st_m_rs(sl, fl, "kotlin", nullptr)
  );
  const auto nest_ok = xar_t21b_chk_cpp_nested(td);
  const auto scmt_ok = xar_t21b_chk_sym_cmt(td);
  const auto rcmt_ok = xar_t21b_chk_rec_cmt(td);
  const auto ok = al_and(
    p_ok,
    [&]() -> AlVal {
      return al_and(
        s_ok,
        [&]() -> AlVal {
          return al_and(
            tc_ok,
            [&]() -> AlVal {
              return al_and(
                nest_ok,
                [&]() -> AlVal {
                  return al_and(scmt_ok, [&]() -> AlVal { return rcmt_ok; });
                }
              );
            }
          );
        }
      );
    }
  );
  return al_truthy(xar_st_report(
    "t21b-borrow-views (9 views + compact + live toolchains)",
    ok,
    al_if(al_truthy(ok), [&]() { return "all 9 idiomatic &T views, compact round-trip, Rust &arg/re-lend/slice-idx, nested C++ const&, sym-cmt/rec-cmt sanitize, and live toolchains OK"; }, [&]() { return al_cat("primary=", al_str(p_ok), " secondary=", al_str(s_ok), " toolchains=", al_str(tc_ok), " cpp-nested=", al_str(nest_ok), " sym-cmt=", al_str(scmt_ok), " rec-cmt=", al_str(rcmt_ok)); })
  ));
}

