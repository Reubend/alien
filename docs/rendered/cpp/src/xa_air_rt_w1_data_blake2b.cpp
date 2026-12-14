// [Alien pure view (cpp) | 15 fns, 0 structs | 0 effectful]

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

/// Serialize a list of (low32 high32) 64-bit word pairs into little-endian bytes for static .rodata.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_b2b_u64_bytes(auto hs, auto acc) {
  if (al_is_null(hs)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(hs);
    const auto lo = al_head(p);
    const auto hi = al_head(al_tail(p));
    return xa_air_rt_w1d_b2b_u64_bytes(
      al_tail(hs),
      al_cons((al_shr(hi, int64_t{24}) & int64_t{255}), al_cons((al_shr(hi, int64_t{16}) & int64_t{255}), al_cons((al_shr(hi, int64_t{8}) & int64_t{255}), al_cons((hi & int64_t{255}), al_cons((al_shr(lo, int64_t{24}) & int64_t{255}), al_cons((al_shr(lo, int64_t{16}) & int64_t{255}), al_cons((al_shr(lo, int64_t{8}) & int64_t{255}), al_cons((lo & int64_t{255}), acc))))))))
    );
  }
}

/// Static BLAKE2b and Argon2 data: 64-byte little-endian IV table and parameter validation error messages.
[[nodiscard]] AlVal xa_air_rt_w1d_blake2b_data() {
  return al_list(
    al_list(
      al_sym("data"),
      "rt_d_blake2b_iv",
      "raw",
      xa_air_rt_w1d_b2b_u64_bytes(xa_air_rt_w1d_sha512_iv_halves(), nullptr)
    ),
    sexp(
      al_sym("data"),
      "rt_d_blake2b_bad",
      "string",
      "bytes-blake2b: invalid out-len (1..64), key (0..64), salt (0..16), or personal (0..16)\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_argon2_bad",
      "string",
      "i32-vec-argon2-fill-block: invalid block vector, offset, or xor flag\n"
    )
  );
}

/// RFC 7693 Section 2.7 message-word permutation rows for rounds 0..11 (rows 10 and 11 repeat 0 and 1).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_b2b_sigma() {
  return sexp(
    sexp(
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{3},
      int64_t{4},
      int64_t{5},
      int64_t{6},
      int64_t{7},
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{11},
      int64_t{12},
      int64_t{13},
      int64_t{14},
      int64_t{15}
    ),
    sexp(
      int64_t{14},
      int64_t{10},
      int64_t{4},
      int64_t{8},
      int64_t{9},
      int64_t{15},
      int64_t{13},
      int64_t{6},
      int64_t{1},
      int64_t{12},
      int64_t{0},
      int64_t{2},
      int64_t{11},
      int64_t{7},
      int64_t{5},
      int64_t{3}
    ),
    sexp(
      int64_t{11},
      int64_t{8},
      int64_t{12},
      int64_t{0},
      int64_t{5},
      int64_t{2},
      int64_t{15},
      int64_t{13},
      int64_t{10},
      int64_t{14},
      int64_t{3},
      int64_t{6},
      int64_t{7},
      int64_t{1},
      int64_t{9},
      int64_t{4}
    ),
    sexp(
      int64_t{7},
      int64_t{9},
      int64_t{3},
      int64_t{1},
      int64_t{13},
      int64_t{12},
      int64_t{11},
      int64_t{14},
      int64_t{2},
      int64_t{6},
      int64_t{5},
      int64_t{10},
      int64_t{4},
      int64_t{0},
      int64_t{15},
      int64_t{8}
    ),
    sexp(
      int64_t{9},
      int64_t{0},
      int64_t{5},
      int64_t{7},
      int64_t{2},
      int64_t{4},
      int64_t{10},
      int64_t{15},
      int64_t{14},
      int64_t{1},
      int64_t{11},
      int64_t{12},
      int64_t{6},
      int64_t{8},
      int64_t{3},
      int64_t{13}
    ),
    sexp(
      int64_t{2},
      int64_t{12},
      int64_t{6},
      int64_t{10},
      int64_t{0},
      int64_t{11},
      int64_t{8},
      int64_t{3},
      int64_t{4},
      int64_t{13},
      int64_t{7},
      int64_t{5},
      int64_t{15},
      int64_t{14},
      int64_t{1},
      int64_t{9}
    ),
    sexp(
      int64_t{12},
      int64_t{5},
      int64_t{1},
      int64_t{15},
      int64_t{14},
      int64_t{13},
      int64_t{4},
      int64_t{10},
      int64_t{0},
      int64_t{7},
      int64_t{6},
      int64_t{3},
      int64_t{9},
      int64_t{2},
      int64_t{8},
      int64_t{11}
    ),
    sexp(
      int64_t{13},
      int64_t{11},
      int64_t{7},
      int64_t{14},
      int64_t{12},
      int64_t{1},
      int64_t{3},
      int64_t{9},
      int64_t{5},
      int64_t{0},
      int64_t{15},
      int64_t{4},
      int64_t{8},
      int64_t{6},
      int64_t{2},
      int64_t{10}
    ),
    sexp(
      int64_t{6},
      int64_t{15},
      int64_t{14},
      int64_t{9},
      int64_t{11},
      int64_t{3},
      int64_t{0},
      int64_t{8},
      int64_t{12},
      int64_t{2},
      int64_t{13},
      int64_t{7},
      int64_t{1},
      int64_t{4},
      int64_t{10},
      int64_t{5}
    ),
    sexp(
      int64_t{10},
      int64_t{2},
      int64_t{8},
      int64_t{4},
      int64_t{7},
      int64_t{6},
      int64_t{1},
      int64_t{5},
      int64_t{15},
      int64_t{11},
      int64_t{9},
      int64_t{14},
      int64_t{3},
      int64_t{12},
      int64_t{13},
      int64_t{0}
    ),
    sexp(
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{3},
      int64_t{4},
      int64_t{5},
      int64_t{6},
      int64_t{7},
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{11},
      int64_t{12},
      int64_t{13},
      int64_t{14},
      int64_t{15}
    ),
    sexp(
      int64_t{14},
      int64_t{10},
      int64_t{4},
      int64_t{8},
      int64_t{9},
      int64_t{15},
      int64_t{13},
      int64_t{6},
      int64_t{1},
      int64_t{12},
      int64_t{0},
      int64_t{2},
      int64_t{11},
      int64_t{7},
      int64_t{5},
      int64_t{3}
    )
  );
}

/// Emit one RFC 7693 G(v, a, b, c, d, m[mx], m[my]) quarter-round; two-step rotates match xa-air-rotl-match.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_b2b_g(auto va, auto vb, auto vc, auto vd, auto mx, auto my) {
  return al_list(
    al_list(
      al_sym("set!"),
      va,
      al_list(
        al_sym("+"),
        al_list(al_sym("+"), va, vb),
        al_list(al_sym("load"), al_sym("i64"), al_sym("bp"), (mx * int64_t{8}))
      )
    ),
    al_list(al_sym("set!"), vd, al_list(al_sym("xor"), vd, va)),
    al_list(
      al_sym("set!"),
      vd,
      al_list(
        al_sym("or"),
        al_list(al_sym("shr"), vd, int64_t{32}),
        al_list(al_sym("shl"), vd, int64_t{32})
      )
    ),
    al_list(al_sym("set!"), vc, al_list(al_sym("+"), vc, vd)),
    al_list(al_sym("set!"), vb, al_list(al_sym("xor"), vb, vc)),
    al_list(
      al_sym("set!"),
      vb,
      al_list(
        al_sym("or"),
        al_list(al_sym("shr"), vb, int64_t{24}),
        al_list(al_sym("shl"), vb, int64_t{40})
      )
    ),
    al_list(
      al_sym("set!"),
      va,
      al_list(
        al_sym("+"),
        al_list(al_sym("+"), va, vb),
        al_list(al_sym("load"), al_sym("i64"), al_sym("bp"), (my * int64_t{8}))
      )
    ),
    al_list(al_sym("set!"), vd, al_list(al_sym("xor"), vd, va)),
    al_list(
      al_sym("set!"),
      vd,
      al_list(
        al_sym("or"),
        al_list(al_sym("shr"), vd, int64_t{16}),
        al_list(al_sym("shl"), vd, int64_t{48})
      )
    ),
    al_list(al_sym("set!"), vc, al_list(al_sym("+"), vc, vd)),
    al_list(al_sym("set!"), vb, al_list(al_sym("xor"), vb, vc)),
    al_list(
      al_sym("set!"),
      vb,
      al_list(
        al_sym("or"),
        al_list(al_sym("shr"), vb, int64_t{63}),
        al_list(al_sym("shl"), vb, int64_t{1})
      )
    )
  );
}

/// Emit all eight G quarter-rounds (four column, four diagonal) for one SIGMA row.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_b2b_round(auto row) {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_w1d_b2b_g(
    al_sym("v3"),
    al_sym("v4"),
    al_sym("v9"),
    al_sym("v14"),
    al_nth(int64_t{14}, row),
    al_nth(int64_t{15}, row)
  );
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(
    xa_air_rt_w1d_b2b_g(
      al_sym("v2"),
      al_sym("v7"),
      al_sym("v8"),
      al_sym("v13"),
      al_nth(int64_t{12}, row),
      al_nth(int64_t{13}, row)
    ),
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xa_append_fast(
    xa_air_rt_w1d_b2b_g(
      al_sym("v1"),
      al_sym("v6"),
      al_sym("v11"),
      al_sym("v12"),
      al_nth(int64_t{10}, row),
      al_nth(int64_t{11}, row)
    ),
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xa_append_fast(
    xa_air_rt_w1d_b2b_g(
      al_sym("v0"),
      al_sym("v5"),
      al_sym("v10"),
      al_sym("v15"),
      al_nth(int64_t{8}, row),
      al_nth(int64_t{9}, row)
    ),
    _x_th_3
  );
  [[maybe_unused]] const auto _x_th_5 = xa_append_fast(
    xa_air_rt_w1d_b2b_g(
      al_sym("v3"),
      al_sym("v7"),
      al_sym("v11"),
      al_sym("v15"),
      al_nth(int64_t{6}, row),
      al_nth(int64_t{7}, row)
    ),
    _x_th_4
  );
  [[maybe_unused]] const auto _x_th_6 = xa_append_fast(
    xa_air_rt_w1d_b2b_g(
      al_sym("v2"),
      al_sym("v6"),
      al_sym("v10"),
      al_sym("v14"),
      al_nth(int64_t{4}, row),
      al_nth(int64_t{5}, row)
    ),
    _x_th_5
  );
  [[maybe_unused]] const auto _x_th_7 = xa_append_fast(
    xa_air_rt_w1d_b2b_g(
      al_sym("v1"),
      al_sym("v5"),
      al_sym("v9"),
      al_sym("v13"),
      al_nth(int64_t{2}, row),
      al_nth(int64_t{3}, row)
    ),
    _x_th_6
  );
  return xa_append_fast(
    xa_air_rt_w1d_b2b_g(
      al_sym("v0"),
      al_sym("v4"),
      al_sym("v8"),
      al_sym("v12"),
      al_nth(int64_t{0}, row),
      al_nth(int64_t{1}, row)
    ),
    _x_th_7
  );
}

/// Flatten all twelve unrolled BLAKE2b rounds in order with compile-time constant message offsets.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_b2b_rounds(auto rows, auto acc) {
  if (al_is_null(rows)) {
    return acc;
  } else {
    return xa_air_rt_w1d_b2b_rounds(
      al_tail(rows),
      xa_append_fast(acc, xa_air_rt_w1d_b2b_round(al_head(rows)))
    );
  }
}

/// Fully unrolled constant-time 12-round RFC 7693 compression function `rt_w1d_blake2b_compress`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_blake2b_compress_routine() {
  const auto rounds = xa_air_rt_w1d_b2b_rounds(xa_air_rt_w1d_b2b_sigma(), nullptr);
  return al_list(
    al_sym("routine"),
    "rt_w1d_blake2b_compress",
    sexp(
      sexp(al_sym("st"), al_sym("ptr")),
      sexp(al_sym("blk"), al_sym("i64")),
      sexp(al_sym("t0"), al_sym("i64")),
      sexp(al_sym("t1"), al_sym("i64")),
      sexp(al_sym("f0"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let*"),
      sexp(
        sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("blk"))),
        sexp(
          al_sym("iv"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_blake2b_iv"))
          )
        ),
        sexp(
          al_sym("v0"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
        ),
        sexp(
          al_sym("v1"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{8})
        ),
        sexp(
          al_sym("v2"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{16})
        ),
        sexp(
          al_sym("v3"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{24})
        ),
        sexp(
          al_sym("v4"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{32})
        ),
        sexp(
          al_sym("v5"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{40})
        ),
        sexp(
          al_sym("v6"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{48})
        ),
        sexp(
          al_sym("v7"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{56})
        ),
        sexp(
          al_sym("v8"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("iv"), int64_t{0})
        ),
        sexp(
          al_sym("v9"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("iv"), int64_t{8})
        ),
        sexp(
          al_sym("v10"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("iv"), int64_t{16})
        ),
        sexp(
          al_sym("v11"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("iv"), int64_t{24})
        ),
        sexp(
          al_sym("v12"),
          al_sym("i64"),
          sexp(
            al_sym("xor"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("iv"), int64_t{32}),
            al_sym("t0")
          )
        ),
        sexp(
          al_sym("v13"),
          al_sym("i64"),
          sexp(
            al_sym("xor"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("iv"), int64_t{40}),
            al_sym("t1")
          )
        ),
        sexp(
          al_sym("v14"),
          al_sym("i64"),
          sexp(
            al_sym("xor"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("iv"), int64_t{48}),
            al_sym("f0")
          )
        ),
        sexp(
          al_sym("v15"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("iv"), int64_t{56})
        )
      ),
      al_cons(al_sym("progn"), rounds),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("st"),
        int64_t{0},
        sexp(
          al_sym("xor"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0}),
          sexp(al_sym("xor"), al_sym("v0"), al_sym("v8"))
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("st"),
        int64_t{8},
        sexp(
          al_sym("xor"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{8}),
          sexp(al_sym("xor"), al_sym("v1"), al_sym("v9"))
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("st"),
        int64_t{16},
        sexp(
          al_sym("xor"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{16}),
          sexp(al_sym("xor"), al_sym("v2"), al_sym("v10"))
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("st"),
        int64_t{24},
        sexp(
          al_sym("xor"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{24}),
          sexp(al_sym("xor"), al_sym("v3"), al_sym("v11"))
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("st"),
        int64_t{32},
        sexp(
          al_sym("xor"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{32}),
          sexp(al_sym("xor"), al_sym("v4"), al_sym("v12"))
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("st"),
        int64_t{40},
        sexp(
          al_sym("xor"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{40}),
          sexp(al_sym("xor"), al_sym("v5"), al_sym("v13"))
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("st"),
        int64_t{48},
        sexp(
          al_sym("xor"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{48}),
          sexp(al_sym("xor"), al_sym("v6"), al_sym("v14"))
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("st"),
        int64_t{56},
        sexp(
          al_sym("xor"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{56}),
          sexp(al_sym("xor"), al_sym("v7"), al_sym("v15"))
        )
      )
    )
  );
}

/// BLAKE2b multi-block driver and builtin entrypoints (`bytes-blake2b` and `bytes-blake2b-param`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_blake2b_drivers() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_blake2b_zero128",
      sexp(sexp(al_sym("p"), al_sym("ptr"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{8}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{16}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{24}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{32}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{40}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{48}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{56}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{64}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{72}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{80}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{88}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{96}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{104}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{112}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{120}, int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_blake2b_raw",
      sexp(
        sexp(al_sym("od"), al_sym("i64")),
        sexp(al_sym("ok"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("oo"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("od")), int64_t{8})
          ),
          sexp(
            al_sym("klen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ok")), int64_t{8})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os")), int64_t{8})
          ),
          sexp(
            al_sym("plen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("op")), int64_t{8})
          ),
          sexp(
            al_sym("olen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("oo")), int64_t{8})
          ),
          sexp(
            al_sym("iv"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_blake2b_iv"))
            )
          ),
          sexp(al_sym("scr"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{192})),
          sexp(al_sym("st"), al_sym("ptr"), al_sym("scr")),
          sexp(al_sym("blk"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("scr"), int64_t{64})),
          sexp(al_sym("t0"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("t1"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("st"),
          int64_t{0},
          sexp(
            al_sym("xor"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("iv"), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(al_sym("or"), al_sym("olen"), sexp(al_sym("shl"), al_sym("klen"), int64_t{8})),
              int64_t{16842752}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("st"),
          int64_t{8},
          sexp(al_sym("load"), al_sym("i64"), al_sym("iv"), int64_t{8})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("st"),
          int64_t{16},
          sexp(al_sym("load"), al_sym("i64"), al_sym("iv"), int64_t{16})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("st"),
          int64_t{24},
          sexp(al_sym("load"), al_sym("i64"), al_sym("iv"), int64_t{24})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("st"),
          int64_t{32},
          sexp(al_sym("load"), al_sym("i64"), al_sym("iv"), int64_t{32})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("st"),
          int64_t{40},
          sexp(al_sym("load"), al_sym("i64"), al_sym("iv"), int64_t{40})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("st"),
          int64_t{48},
          sexp(al_sym("load"), al_sym("i64"), al_sym("iv"), int64_t{48})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("st"),
          int64_t{56},
          sexp(al_sym("load"), al_sym("i64"), al_sym("iv"), int64_t{56})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("slen"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("store"), al_sym("i64"), al_sym("blk"), int64_t{0}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("blk"), int64_t{8}, int64_t{0}),
            sexp(
              al_sym("memcpy"),
              al_sym("blk"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os"), int64_t{16})),
              al_sym("slen")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("st"),
              int64_t{32},
              sexp(
                al_sym("xor"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{32}),
                sexp(al_sym("load"), al_sym("i64"), al_sym("blk"), int64_t{0})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("st"),
              int64_t{40},
              sexp(
                al_sym("xor"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{40}),
                sexp(al_sym("load"), al_sym("i64"), al_sym("blk"), int64_t{8})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("plen"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("store"), al_sym("i64"), al_sym("blk"), int64_t{0}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("blk"), int64_t{8}, int64_t{0}),
            sexp(
              al_sym("memcpy"),
              al_sym("blk"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("op"), int64_t{16})),
              al_sym("plen")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("st"),
              int64_t{48},
              sexp(
                al_sym("xor"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{48}),
                sexp(al_sym("load"), al_sym("i64"), al_sym("blk"), int64_t{0})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("st"),
              int64_t{56},
              sexp(
                al_sym("xor"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{56}),
                sexp(al_sym("load"), al_sym("i64"), al_sym("blk"), int64_t{8})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("klen"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1d_blake2b_zero128", al_sym("blk")),
            sexp(
              al_sym("memcpy"),
              al_sym("blk"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ok"), int64_t{16})),
              al_sym("klen")
            ),
            sexp(al_sym("set!"), al_sym("t0"), int64_t{128}),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("dlen"), int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_blake2b_compress",
                al_sym("st"),
                sexp(al_sym("ptr->i64"), al_sym("blk")),
                int64_t{128},
                int64_t{0},
                int64_t{-1}
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_blake2b_compress",
                al_sym("st"),
                sexp(al_sym("ptr->i64"), al_sym("blk")),
                int64_t{128},
                int64_t{0},
                int64_t{0}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym(">"), al_sym("dlen"), int64_t{0}),
            sexp(al_sym("=="), al_sym("klen"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("pos"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("dp"), al_sym("i64"), sexp(al_sym("+"), al_sym("od"), int64_t{16}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), sexp(al_sym("-"), al_sym("dlen"), al_sym("pos")), int64_t{128}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("nt0"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{128}))),
                sexp(
                  al_sym("set!"),
                  al_sym("t1"),
                  sexp(
                    al_sym("+"),
                    al_sym("t1"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("nt0"), al_sym("t0")),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("t0"), al_sym("nt0"))
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_blake2b_compress",
                al_sym("st"),
                sexp(al_sym("+"), al_sym("dp"), al_sym("pos")),
                al_sym("t0"),
                al_sym("t1"),
                int64_t{0}
              ),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{128}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("dlen"), al_sym("pos"))),
                sexp(al_sym("nt0"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), al_sym("rem")))
              ),
              sexp(
                al_sym("set!"),
                al_sym("t1"),
                sexp(
                  al_sym("+"),
                  al_sym("t1"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("nt0"), al_sym("t0")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("t0"), al_sym("nt0")),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rem"), int64_t{128}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_blake2b_compress",
                  al_sym("st"),
                  sexp(al_sym("+"), al_sym("dp"), al_sym("pos")),
                  al_sym("t0"),
                  al_sym("t1"),
                  int64_t{-1}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w1d_blake2b_zero128", al_sym("blk")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
                    sexp(
                      al_sym("memcpy"),
                      al_sym("blk"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dp"), al_sym("pos"))),
                      al_sym("rem")
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_blake2b_compress",
                    al_sym("st"),
                    sexp(al_sym("ptr->i64"), al_sym("blk")),
                    al_sym("t0"),
                    al_sym("t1"),
                    int64_t{-1}
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
          al_sym("st"),
          al_sym("olen")
        ),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("scr"), int64_t{192}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_blake2b_compress",
          al_sym("st"),
          sexp(al_sym("ptr->i64"), al_sym("blk")),
          int64_t{0},
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("st"), int64_t{64})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_blake2b_param",
      sexp(
        sexp(al_sym("data"), al_sym("val")),
        sexp(al_sym("olen_v"), al_sym("val")),
        sexp(al_sym("key"), al_sym("val")),
        sexp(al_sym("salt"), al_sym("val")),
        sexp(al_sym("pers"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("data"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("olen_v"))),
          sexp(al_sym("wk"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("key"))),
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("salt"))),
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pers")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wd"), int64_t{7}), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wk"), int64_t{7}), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wp"), int64_t{7}), int64_t{2})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wo"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("olen"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(
              al_sym("dlen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wd"), int64_t{2})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("klen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wk"), int64_t{2})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("plen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("olen"), int64_t{1}), int64_t{63}),
              sexp(al_sym("u>"), al_sym("klen"), int64_t{64}),
              sexp(al_sym("u>"), al_sym("slen"), int64_t{16}),
              sexp(al_sym("u>"), al_sym("plen"), int64_t{16})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_blake2b_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  int64_t{1},
                  sexp(
                    al_sym("select"),
                    sexp(al_sym(">"), al_sym("klen"), int64_t{0}),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(al_sym("shr"), al_sym("dlen"), int64_t{7})
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("olen"))),
              sexp(
                al_sym("od"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("data")), int64_t{2})
              ),
              sexp(
                al_sym("ok"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("key")), int64_t{2})
              ),
              sexp(
                al_sym("os"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("salt")), int64_t{2})
              ),
              sexp(
                al_sym("op"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pers")), int64_t{2})
              ),
              sexp(
                al_sym("oo"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_blake2b_raw",
              al_sym("od"),
              al_sym("ok"),
              al_sym("os"),
              al_sym("op"),
              al_sym("oo")
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_blake2b",
      sexp(
        sexp(al_sym("data"), al_sym("val")),
        sexp(al_sym("olen_v"), al_sym("val")),
        sexp(al_sym("key"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("tailcall"),
        "rt_b_bytes_blake2b_param",
        al_sym("data"),
        al_sym("olen_v"),
        al_sym("key"),
        sexp(al_sym("data"), "rt_d_empty"),
        sexp(al_sym("data"), "rt_d_empty")
      )
    )
  );
}

/// Emit one RFC 9106 Argon2 GB(va, vb, vc, vd) quarter-round in native 64-bit i64 arithmetic.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_a2_gb(auto va, auto vb, auto vc, auto vd) {
  return al_list(
    al_list(
      al_sym("set!"),
      va,
      al_list(
        al_sym("+"),
        al_list(al_sym("+"), va, vb),
        al_list(
          al_sym("shl"),
          al_list(
            al_sym("*"),
            al_list(al_sym("and"), va, int64_t{4294967295LL}),
            al_list(al_sym("and"), vb, int64_t{4294967295LL})
          ),
          int64_t{1}
        )
      )
    ),
    al_list(al_sym("set!"), vd, al_list(al_sym("xor"), vd, va)),
    al_list(
      al_sym("set!"),
      vd,
      al_list(
        al_sym("or"),
        al_list(al_sym("shr"), vd, int64_t{32}),
        al_list(al_sym("shl"), vd, int64_t{32})
      )
    ),
    al_list(
      al_sym("set!"),
      vc,
      al_list(
        al_sym("+"),
        al_list(al_sym("+"), vc, vd),
        al_list(
          al_sym("shl"),
          al_list(
            al_sym("*"),
            al_list(al_sym("and"), vc, int64_t{4294967295LL}),
            al_list(al_sym("and"), vd, int64_t{4294967295LL})
          ),
          int64_t{1}
        )
      )
    ),
    al_list(al_sym("set!"), vb, al_list(al_sym("xor"), vb, vc)),
    al_list(
      al_sym("set!"),
      vb,
      al_list(
        al_sym("or"),
        al_list(al_sym("shr"), vb, int64_t{24}),
        al_list(al_sym("shl"), vb, int64_t{40})
      )
    ),
    al_list(
      al_sym("set!"),
      va,
      al_list(
        al_sym("+"),
        al_list(al_sym("+"), va, vb),
        al_list(
          al_sym("shl"),
          al_list(
            al_sym("*"),
            al_list(al_sym("and"), va, int64_t{4294967295LL}),
            al_list(al_sym("and"), vb, int64_t{4294967295LL})
          ),
          int64_t{1}
        )
      )
    ),
    al_list(al_sym("set!"), vd, al_list(al_sym("xor"), vd, va)),
    al_list(
      al_sym("set!"),
      vd,
      al_list(
        al_sym("or"),
        al_list(al_sym("shr"), vd, int64_t{16}),
        al_list(al_sym("shl"), vd, int64_t{48})
      )
    ),
    al_list(
      al_sym("set!"),
      vc,
      al_list(
        al_sym("+"),
        al_list(al_sym("+"), vc, vd),
        al_list(
          al_sym("shl"),
          al_list(
            al_sym("*"),
            al_list(al_sym("and"), vc, int64_t{4294967295LL}),
            al_list(al_sym("and"), vd, int64_t{4294967295LL})
          ),
          int64_t{1}
        )
      )
    ),
    al_list(al_sym("set!"), vb, al_list(al_sym("xor"), vb, vc)),
    al_list(
      al_sym("set!"),
      vb,
      al_list(
        al_sym("or"),
        al_list(al_sym("shr"), vb, int64_t{63}),
        al_list(al_sym("shl"), vb, int64_t{1})
      )
    )
  );
}

/// Flatten all eight RFC 9106 Argon2 P quarter-rounds (four column, four diagonal) over v0..v15.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_a2_p_ops() {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_w1d_a2_gb(al_sym("v3"), al_sym("v4"), al_sym("v9"), al_sym("v14"));
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(
    xa_air_rt_w1d_a2_gb(al_sym("v2"), al_sym("v7"), al_sym("v8"), al_sym("v13")),
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xa_append_fast(
    xa_air_rt_w1d_a2_gb(al_sym("v1"), al_sym("v6"), al_sym("v11"), al_sym("v12")),
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xa_append_fast(
    xa_air_rt_w1d_a2_gb(al_sym("v0"), al_sym("v5"), al_sym("v10"), al_sym("v15")),
    _x_th_3
  );
  [[maybe_unused]] const auto _x_th_5 = xa_append_fast(
    xa_air_rt_w1d_a2_gb(al_sym("v3"), al_sym("v7"), al_sym("v11"), al_sym("v15")),
    _x_th_4
  );
  [[maybe_unused]] const auto _x_th_6 = xa_append_fast(
    xa_air_rt_w1d_a2_gb(al_sym("v2"), al_sym("v6"), al_sym("v10"), al_sym("v14")),
    _x_th_5
  );
  [[maybe_unused]] const auto _x_th_7 = xa_append_fast(
    xa_air_rt_w1d_a2_gb(al_sym("v1"), al_sym("v5"), al_sym("v9"), al_sym("v13")),
    _x_th_6
  );
  return xa_append_fast(
    xa_air_rt_w1d_a2_gb(al_sym("v0"), al_sym("v4"), al_sym("v8"), al_sym("v12")),
    _x_th_7
  );
}

/// Build `let*` bindings loading v0..v15 from `base` with 128-bit pair stride `pstep` (16 for row, 128 for col).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_a2_loads(auto i, auto pstep, auto acc) {
  if (i == int64_t{16}) {
    return al_reverse(acc);
  } else {
    const auto pair = al_div(i, int64_t{2});
    const auto word = al_mod(i, int64_t{2});
    const auto off = ((pair * pstep) + (word * int64_t{8}));
    const auto nm = al_sym(al_cat("v", al_str(i)));
    return xa_air_rt_w1d_a2_loads(
      (i + int64_t{1}),
      pstep,
      al_cons(al_list(nm, al_sym("i64"), al_list(al_sym("load"), al_sym("i64"), al_sym("base"), off)), acc)
    );
  }
}

/// Build stores writing v0..v15 back to `base` with 128-bit pair stride `pstep` (16 for row, 128 for col).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_a2_stores(auto i, auto pstep, auto acc) {
  if (i == int64_t{16}) {
    return al_reverse(acc);
  } else {
    const auto pair = al_div(i, int64_t{2});
    const auto word = al_mod(i, int64_t{2});
    const auto off = ((pair * pstep) + (word * int64_t{8}));
    const auto nm = al_sym(al_cat("v", al_str(i)));
    return xa_air_rt_w1d_a2_stores(
      (i + int64_t{1}),
      pstep,
      al_cons(al_list(al_sym("store"), al_sym("i64"), al_sym("base"), off, nm), acc)
    );
  }
}

/// Build one portable 64-bit RFC 9106 Argon2 permutation routine (`rt_w1d_argon2_p_row` or `rt_w1d_argon2_p_col`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_a2_p_routine(auto rname, auto pstep) {
  return al_list(
    al_sym("routine"),
    rname,
    sexp(sexp(al_sym("base"), al_sym("ptr"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let*"),
      xa_air_rt_w1d_a2_loads(int64_t{0}, pstep, nullptr),
      al_cons(al_sym("progn"), xa_append_fast(
        xa_air_rt_w1d_a2_p_ops(),
        xa_air_rt_w1d_a2_stores(int64_t{0}, pstep, nullptr)
      ))
    )
  );
}

/// Portable 64-bit Argon2 block compression driver, SIMD dispatch, and pure/FBIP `i32-vec-argon2-fill-block` entries.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_argon2_drivers() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_argon2_fill_block_sw",
      sexp(
        sexp(al_sym("dstp"), al_sym("i64")),
        sexp(al_sym("prevp"), al_sym("i64")),
        sexp(al_sym("refp"), al_sym("i64")),
        sexp(al_sym("xorp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("scr"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{2048})),
          sexp(al_sym("rbuf"), al_sym("ptr"), al_sym("scr")),
          sexp(al_sym("zbuf"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("scr"), int64_t{1024})),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{1024}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("w"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("prevp"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("w"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("prevp"), al_sym("i"))),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("refp"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("w"),
                sexp(
                  al_sym("xor"),
                  al_sym("w"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("refp"), al_sym("i"))),
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("rbuf"), al_sym("i"), al_sym("w")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("zbuf"), al_sym("i"), al_sym("w"))
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("r"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("r"), int64_t{8}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_argon2_p_row",
              sexp(al_sym("ptr+"), al_sym("zbuf"), sexp(al_sym("shl"), al_sym("r"), int64_t{7}))
            ),
            sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("c"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("c"), int64_t{8}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_argon2_p_col",
              sexp(al_sym("ptr+"), al_sym("zbuf"), sexp(al_sym("shl"), al_sym("c"), int64_t{4}))
            ),
            sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1}))
          )
        ),
        sexp(al_sym("set!"), al_sym("i"), int64_t{0}),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{1024}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("o"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("rbuf"), al_sym("i")),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("zbuf"), al_sym("i"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("xorp"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("o"),
                sexp(
                  al_sym("xor"),
                  al_sym("o"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dstp"), al_sym("i"))),
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dstp"), al_sym("i"))),
              int64_t{0},
              al_sym("o")
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
        ),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("scr"), int64_t{2048})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_argon2_fill_block_raw",
      sexp(
        sexp(al_sym("dstp"), al_sym("i64")),
        sexp(al_sym("prevp"), al_sym("i64")),
        sexp(al_sym("refp"), al_sym("i64")),
        sexp(al_sym("xorp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("prevp"), int64_t{0}),
          sexp(al_sym("!="), al_sym("refp"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_aead_hw_flags"))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{16}), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("call"),
                  "rt_argon2_fill_block_avx512",
                  al_sym("dstp"),
                  al_sym("prevp"),
                  al_sym("refp"),
                  al_sym("xorp")
                ),
                int64_t{1}
              ),
              sexp(al_sym("ret"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("call"),
                  "rt_argon2_fill_block_avx2",
                  al_sym("dstp"),
                  al_sym("prevp"),
                  al_sym("refp"),
                  al_sym("xorp")
                ),
                int64_t{1}
              ),
              sexp(al_sym("ret"))
            )
          )
        )
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1d_argon2_fill_block_sw",
        al_sym("dstp"),
        al_sym("prevp"),
        al_sym("refp"),
        al_sym("xorp")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_argon2_fill_block",
      sexp(
        sexp(al_sym("affine"), al_sym("i64")),
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doffv"), al_sym("val")),
        sexp(al_sym("prev"), al_sym("val")),
        sexp(al_sym("poffv"), al_sym("val")),
        sexp(al_sym("ref"), al_sym("val")),
        sexp(al_sym("roffv"), al_sym("val")),
        sexp(al_sym("xorpv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
          sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev"))),
          sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ref"))),
          sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("doffv"))),
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("poffv"))),
          sexp(al_sym("wr"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("roffv"))),
          sexp(al_sym("wx"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("xorpv"))),
          sexp(al_sym("nilw"), al_sym("i64"), sexp(al_sym("val->i64"), sexp(nullptr)))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("dw"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{184}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("dw"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("or"), al_sym("wd"), al_sym("wp")),
                sexp(al_sym("or"), al_sym("wr"), al_sym("wx"))
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("doff"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wd"), int64_t{3})),
            sexp(al_sym("poff"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wp"), int64_t{3})),
            sexp(al_sym("roff"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wr"), int64_t{3})),
            sexp(al_sym("xorp"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wx"), int64_t{3})),
            sexp(
              al_sym("dlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("xorp"), int64_t{0}),
              sexp(al_sym(">"), al_sym("xorp"), int64_t{1})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_argon2_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("doff"), int64_t{0}),
              sexp(al_sym(">"), al_sym("doff"), sexp(al_sym("-"), al_sym("dlen"), int64_t{256}))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("pw"), al_sym("nilw")),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("poff"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_argon2_bad")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{5}),
                sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("pw"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{-5}),
                    int64_t{248}
                  ),
                  int64_t{184}
                ),
                sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("pw"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("plen"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("poff"), int64_t{0}),
                    sexp(al_sym(">"), al_sym("poff"), sexp(al_sym("-"), al_sym("plen"), int64_t{256}))
                  ),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rw"), al_sym("nilw")),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("roff"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_argon2_bad")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rw"), int64_t{7}), int64_t{5}),
                sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("rw"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                    int64_t{248}
                  ),
                  int64_t{184}
                ),
                sexp(al_sym("tailcall"), "rt_w1d_err_not_i32v_val", al_sym("rw"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rlen"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("roff"), int64_t{0}),
                    sexp(al_sym(">"), al_sym("roff"), sexp(al_sym("-"), al_sym("rlen"), int64_t{256}))
                  ),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
              sexp(al_sym("reuse"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("obj"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_vec_writable",
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("dst")), int64_t{5})
                  ),
                  int64_t{1}
                )
              ),
              sexp(al_sym("set!"), al_sym("reuse"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(
                  al_sym("+"),
                  int64_t{16},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("reuse"), int64_t{0}),
                    sexp(
                      al_sym("shr"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("dlen"), int64_t{2}), int64_t{23}),
                        int64_t{-8}
                      ),
                      int64_t{6}
                    ),
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("reuse"), int64_t{1}),
              sexp(
                al_sym("set!"),
                al_sym("obj"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("dst")), int64_t{5})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("total"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("dlen"), int64_t{2}), int64_t{23}),
                      int64_t{-8}
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("obj"), sexp(al_sym("call"), "rt_alloc", al_sym("total"))),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("dsrc"),
                      al_sym("i64"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("dst")), int64_t{5})
                    )
                  ),
                  sexp(
                    al_sym("memcpy"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("obj"), int64_t{8})),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dsrc"), int64_t{8})),
                    sexp(al_sym("-"), al_sym("total"), int64_t{8})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("obj")),
                    int64_t{0},
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("dsrc")),
                        int64_t{0}
                      ),
                      int64_t{-5}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("res"),
                  al_sym("val"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("obj"), int64_t{5}))
                ),
                sexp(
                  al_sym("dstp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("obj"), int64_t{16}),
                    sexp(al_sym("shl"), al_sym("doff"), int64_t{2})
                  )
                ),
                sexp(
                  al_sym("prevp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("prev")), al_sym("nilw")),
                    int64_t{0},
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{5}),
                        int64_t{16}
                      ),
                      sexp(al_sym("shl"), al_sym("poff"), int64_t{2})
                    )
                  )
                ),
                sexp(
                  al_sym("refp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("ref")), al_sym("nilw")),
                    int64_t{0},
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ref")), int64_t{5}),
                        int64_t{16}
                      ),
                      sexp(al_sym("shl"), al_sym("roff"), int64_t{2})
                    )
                  )
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_argon2_fill_block_raw",
                al_sym("dstp"),
                al_sym("prevp"),
                al_sym("refp"),
                al_sym("xorp")
              ),
              sexp(al_sym("ret"), al_sym("res"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i32_vec_argon2_fill_block",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("prev"), al_sym("val")),
        sexp(al_sym("poff"), al_sym("val")),
        sexp(al_sym("ref"), al_sym("val")),
        sexp(al_sym("roff"), al_sym("val")),
        sexp(al_sym("xorp"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_argon2_fill_block",
        int64_t{0},
        al_sym("dst"),
        al_sym("doff"),
        al_sym("prev"),
        al_sym("poff"),
        al_sym("ref"),
        al_sym("roff"),
        al_sym("xorp")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_i32_vec_argon2_fill_block",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("prev"), al_sym("val")),
        sexp(al_sym("poff"), al_sym("val")),
        sexp(al_sym("ref"), al_sym("val")),
        sexp(al_sym("roff"), al_sym("val")),
        sexp(al_sym("xorp"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_argon2_fill_block",
        int64_t{1},
        al_sym("dst"),
        al_sym("doff"),
        al_sym("prev"),
        al_sym("poff"),
        al_sym("ref"),
        al_sym("roff"),
        al_sym("xorp")
      )
    )
  );
}

/// Complete BLAKE2b and Argon2 routine list merged into `xa-air-rt-w1d-routines`.
[[nodiscard]] AlVal xa_air_rt_w1d_blake2b_routines() {
  return al_cons(xa_air_rt_w1d_blake2b_compress_routine(), xa_append_fast(
    xa_air_rt_w1d_blake2b_drivers(),
    al_cons(xa_air_rt_w1d_a2_p_routine("rt_w1d_argon2_p_row", int64_t{16}), al_cons(xa_air_rt_w1d_a2_p_routine("rt_w1d_argon2_p_col", int64_t{128}), xa_air_rt_w1d_argon2_drivers()))
  ));
}

