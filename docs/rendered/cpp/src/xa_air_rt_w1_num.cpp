// [Alien pure view (cpp) | 56 fns, 0 structs | 0 effectful]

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
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
}
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] AlVal xa_air_rt_w1n_fmx_ret(auto ty, auto from_bits, auto a, auto b, auto c, auto frac, auto neg, auto mode);

/// Stage-0 tail-recursive helper extracting fixed-width little-endian bytes from an integer.
[[nodiscard]] AlVal xa_air_rt_w1n_u64_bytes(auto v, auto k, auto acc) {
  if (k <= int64_t{0}) {
    return al_reverse(acc);
  } else {
    const auto q = al_div(v, int64_t{256});
    return xa_air_rt_w1n_u64_bytes(q, (k - int64_t{1}), al_cons((v - (q * int64_t{256})), acc));
  }
}

/// Flattens a list of 64-bit unsigned table entries into contiguous little-endian raw bytes.
[[nodiscard]] AlVal xa_air_rt_w1n_u64s_bytes(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto bs = xa_air_rt_w1n_u64_bytes(al_head(xs), int64_t{8}, nullptr);
    return xa_air_rt_w1n_u64s_bytes(al_tail(xs), xa_rev_prepend(bs, acc));
  }
}

/// Returns the Ryu compressed 128-bit positive power-of-5 base table (26 u64 words) for f64 formatting.
[[nodiscard]] AlVal xa_air_rt_w1n_ryu_bsp_list() {
  return sexp(
    int64_t{0},
    int64_t{1152921504606846976LL},
    int64_t{0},
    int64_t{1490116119384765625LL},
    int64_t{1032610780636961552LL},
    int64_t{1925929944387235853LL},
    int64_t{7910200175544436838LL},
    int64_t{1244603055572228341LL},
    al_big_int("16941905809032713930"),
    int64_t{1608611746708759036LL},
    al_big_int("13024893955298202172"),
    int64_t{2079081953128979843LL},
    int64_t{6607496772837067824LL},
    int64_t{1343575221513417750LL},
    al_big_int("17332926989895652603"),
    int64_t{1736530273035216783LL},
    al_big_int("13037379183483547984"),
    int64_t{2244412773384604712LL},
    int64_t{1605989338741628675LL},
    int64_t{1450417759929778918LL},
    al_big_int("9630225068416591280"),
    int64_t{1874621017369538693LL},
    int64_t{665883850346957067LL},
    int64_t{1211445438634777304LL},
    al_big_int("14931890668723713708"),
    int64_t{1565756531257009982LL}
  );
}

/// Returns the Ryu compressed 128-bit inverse power-of-5 base table (30 u64 words) for f64 formatting.
[[nodiscard]] AlVal xa_air_rt_w1n_ryu_binv_list() {
  return sexp(
    int64_t{1},
    int64_t{2305843009213693952LL},
    int64_t{5955668970331000884LL},
    int64_t{1784059615882449851LL},
    int64_t{8982663654677661702LL},
    int64_t{1380349269358112757LL},
    int64_t{7286864317269821294LL},
    int64_t{2135987035920910082LL},
    int64_t{7005857020398200553LL},
    int64_t{1652639921975621497LL},
    al_big_int("17965325103354776697"),
    int64_t{1278668206209430417LL},
    int64_t{8928596168509315048LL},
    int64_t{1978643211784836272LL},
    al_big_int("10075671573058298858"),
    int64_t{1530901034580419511LL},
    int64_t{597001226353042382LL},
    int64_t{1184477304306571148LL},
    int64_t{1527430471115325346LL},
    int64_t{1832889850782397517LL},
    al_big_int("12533209867169019542"),
    int64_t{1418129833677084982LL},
    int64_t{5577825024675947042LL},
    int64_t{2194449627517475473LL},
    al_big_int("11006974540203867551"),
    int64_t{1697873161311732311LL},
    al_big_int("10313493231639821582"),
    int64_t{1313665730009899186LL},
    al_big_int("12701016819766672773"),
    int64_t{2032799256770390445LL}
  );
}

/// Returns the Ryu carry/correction words used to reconstruct full-precision positive power-of-5 factors.
[[nodiscard]] AlVal xa_air_rt_w1n_ryu_csp_list() {
  return sexp(
    int64_t{0},
    int64_t{0},
    int64_t{6442779239488946176LL},
    int64_t{6220972010396472661LL},
    int64_t{4635703820235900164LL},
    int64_t{4922510535042617669LL},
    int64_t{4611756388334785872LL},
    int64_t{6149196236022088768LL},
    int64_t{4617668810500292677LL},
    int64_t{5854773340573897045LL},
    int64_t{261}
  );
}

/// Returns the Ryu carry/correction words used to reconstruct full-precision inverse power-of-5 factors.
[[nodiscard]] AlVal xa_air_rt_w1n_ryu_cinv_list() {
  return sexp(
    int64_t{289731507291178324LL},
    int64_t{18018882724040704LL},
    int64_t{4689748411610628096LL},
    int64_t{281767034487892LL},
    int64_t{4899916674825715712LL},
    int64_t{6148821228368249936LL},
    int64_t{4611756388537161044LL},
    int64_t{286972551626753LL},
    int64_t{384307163839943697LL},
    int64_t{4612811919680673024LL},
    int64_t{84148496}
  );
}

/// Generates exact 64-bit powers of 5 (5^0..5^(n-1)) for Ryu scaling and Eisel-Lemire decimal parsing.
[[nodiscard]] AlVal xa_air_rt_w1n_p5_list_loop(auto n, auto cur, auto acc) {
  if (n <= int64_t{0}) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_w1n_p5_list_loop((n - int64_t{1}), (cur * int64_t{5}), al_cons(cur, acc));
  }
}

/// Cache the first 64 exact Ryu factors per direction. e is the leading power of two in 5^q.
/// Larger exponents still use the compact tables; both paths return the same 125-bit factor.
[[nodiscard]] AlVal xa_air_rt_w1n_ryu_hot(auto q, auto p, auto e, auto inv, auto acc) {
  if (q >= int64_t{64}) {
    return al_reverse(acc);
  } else {
    const auto v = al_if(al_truthy(inv), [&]() { return (al_div((e * al_big_int("42535295865117307932921825928971026432")), p) + int64_t{1}); }, [&]() { return al_div((p * al_big_int("21267647932558653966460912964485513216")), e); });
    const auto u = al_big_int("18446744073709551616");
    const auto next = (p * int64_t{5});
    const auto e4 = (e * int64_t{4});
    return xa_air_rt_w1n_ryu_hot(
      (q + int64_t{1}),
      next,
      al_if((next >= (e4 * int64_t{2})), [&]() { return (e4 * int64_t{2}); }, [&]() { return e4; }),
      inv,
      al_cons(al_div(v, u), al_cons(al_mod(v, u), acc))
    );
  }
}

/// Multiplicative-inverse divisibility pairs for 5^p, p = 0..23: (inv(5)^p mod 2^64, floor((2^64 - 1) / 5^p)). A u64 v is
/// a multiple of 5^p exactly when (v * inv) mod 2^64 <= the bound, the O(1) form of Ryu's 5^q trailing-zero loops.
[[nodiscard]] AlVal xa_air_rt_w1n_p5div_list(auto p, auto inv, auto p5, auto acc) {
  if (p > int64_t{23}) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_w1n_p5div_list(
      (p + int64_t{1}),
      al_mod((inv * al_big_int("14757395258967641293")), al_big_int("18446744073709551616")),
      (p5 * int64_t{5}),
      al_cons(al_div(al_big_int("18446744073709551615"), p5), al_cons(inv, acc))
    );
  }
}

/// Returns IEEE-754 bit patterns for exact f64 powers of 10 (10^0..10^22) for fast float conversion.
[[nodiscard]] AlVal xa_air_rt_w1n_f64_pow10_list() {
  return sexp(
    int64_t{4607182418800017408LL},
    int64_t{4621819117588971520LL},
    int64_t{4636737291354636288LL},
    int64_t{4652007308841189376LL},
    int64_t{4666723172467343360LL},
    int64_t{4681608360884174848LL},
    int64_t{4696837146684686336LL},
    int64_t{4711630319722168320LL},
    int64_t{4726483295884279808LL},
    int64_t{4741671816366391296LL},
    int64_t{4756540486875873280LL},
    int64_t{4771362005757984768LL},
    int64_t{4786511204640096256LL},
    int64_t{4801453603149578240LL},
    int64_t{4816244402031689728LL},
    int64_t{4831355200913801216LL},
    int64_t{4846369599423283200LL},
    int64_t{4861130398305394688LL},
    int64_t{4876203697187506176LL},
    int64_t{4891288408196988160LL},
    int64_t{4906019910204099648LL},
    int64_t{4921056587992461136LL},
    int64_t{4936209963552724370LL}
  );
}

/// Returns the 20 unsigned 64-bit powers of ten (10^0..10^19) emitted into `rt_d_ryu_pow10_u64`: Ryu digit counts,
/// fraction splits and the floor(log10) of any u64 interval width index it directly.
[[nodiscard]] AlVal xa_air_rt_w1n_pow10_u64_list() {
  return sexp(
    int64_t{1},
    int64_t{10},
    int64_t{100},
    int64_t{1000},
    int64_t{10000},
    int64_t{100000},
    int64_t{1000000},
    int64_t{10000000},
    int64_t{100000000},
    int64_t{1000000000},
    int64_t{10000000000LL},
    int64_t{100000000000LL},
    int64_t{1000000000000LL},
    int64_t{10000000000000LL},
    int64_t{100000000000000LL},
    int64_t{1000000000000000LL},
    int64_t{10000000000000000LL},
    int64_t{100000000000000000LL},
    int64_t{1000000000000000000LL},
    al_big_int("10000000000000000000")
  );
}

/// Builds the raw byte table of 100 pre-allocated 24-byte Alien string heap objects ("0".."99")
/// so rt_b_number_to_string returns static immutable strings with zero nursery allocation for 0..99.
[[nodiscard]] AlVal xa_air_rt_w1n_i100_strs_rev(auto n, auto acc) {
  if (n < int64_t{0}) {
    return acc;
  } else {
    const auto two = (n >= int64_t{10});
    const auto q = al_if(al_truthy(two), [&]() { return al_div(n, int64_t{10}); }, [&]() { return int64_t{0}; });
    const auto b0 = (al_if(al_truthy(two), [&]() { return q; }, [&]() { return n; }) + int64_t{48});
    const auto b1 = al_if(al_truthy(two), [&]() { return ((n - (q * int64_t{10})) + int64_t{48}); }, [&]() { return int64_t{0}; });
    const auto slen = (al_truthy(two) ? int64_t{2} : int64_t{1});
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(int64_t{0}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(int64_t{0}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(int64_t{0}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(int64_t{0}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(int64_t{0}, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(int64_t{0}, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(b1, _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(b0, _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(int64_t{0}, _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(int64_t{0}, _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(int64_t{0}, _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(int64_t{0}, _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(int64_t{0}, _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(int64_t{0}, _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(int64_t{0}, _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(slen, _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(int64_t{0}, _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(int64_t{0}, _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(int64_t{0}, _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(int64_t{0}, _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(int64_t{0}, _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(int64_t{0}, _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(int64_t{24}, _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(int64_t{16}, _x_th_24);
    return xa_air_rt_w1n_i100_strs_rev((n - int64_t{1}), _x_th_25);
  }
}

/// Public export returning Wave 1 Numerics static (data ...) forms: special-float/error strings,
/// cached 0..99 string table, 2-digit decimal pair table, exact f64 powers of 10, and compressed Ryu tables.
[[nodiscard]] AlVal xa_air_rt_w1n_data() {
  return al_list(
    sexp(
      al_sym("data"),
      "rt_d_msg_f64_int",
      "string",
      "f64->int: value is NaN, infinite, or outside the 64-bit integer range\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_bits_f64",
      "string",
      "bits->f64 expects an integer from 0 to 18446744073709551615\n"
    ),
    sexp(al_sym("data"), "rt_d_nan", "string", "nan"),
    sexp(al_sym("data"), "rt_d_inf", "string", "inf"),
    sexp(al_sym("data"), "rt_d_neg_inf", "string", "-inf"),
    sexp(al_sym("data"), "rt_d_pos_zero", "string", "0.0"),
    sexp(al_sym("data"), "rt_d_neg_zero", "string", "-0.0"),
    sexp(al_sym("data"), "rt_d_zero_str", "string", "0"),
    sexp(al_sym("data"), "rt_d_w1n_sb_mem", "string", "Sandbox memory limit exceeded"),
    sexp(
      al_sym("data"),
      "rt_d_digits100",
      "string",
      "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
    ),
    al_list(
      al_sym("data"),
      "rt_d_w1n_i100_strs",
      "raw",
      xa_air_rt_w1n_i100_strs_rev(int64_t{99}, nullptr)
    ),
    al_list(
      al_sym("data"),
      "rt_d_f64_pow10",
      "raw",
      xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_f64_pow10_list(), nullptr)
    ),
    al_list(
      al_sym("data"),
      "rt_d_w1n_ryu_hot_pos",
      "raw",
      xa_air_rt_w1n_u64s_bytes(
        xa_air_rt_w1n_ryu_hot(int64_t{0}, int64_t{1}, int64_t{1}, nullptr, nullptr),
        nullptr
      )
    ),
    al_list(
      al_sym("data"),
      "rt_d_w1n_ryu_hot_inv",
      "raw",
      xa_air_rt_w1n_u64s_bytes(
        xa_air_rt_w1n_ryu_hot(int64_t{0}, int64_t{1}, int64_t{1}, true, nullptr),
        nullptr
      )
    ),
    al_list(
      al_sym("data"),
      "rt_d_ryu_pow10_u64",
      "raw",
      xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_pow10_u64_list(), nullptr)
    ),
    al_list(
      al_sym("data"),
      "rt_d_w1n_p5div",
      "raw",
      xa_air_rt_w1n_u64s_bytes(
        xa_air_rt_w1n_p5div_list(int64_t{0}, int64_t{1}, int64_t{1}, nullptr),
        nullptr
      )
    ),
    al_list(
      al_sym("data"),
      "rt_d_ryu_p5",
      "raw",
      xa_air_rt_w1n_u64s_bytes(
        xa_air_rt_w1n_p5_list_loop(int64_t{26}, int64_t{1}, nullptr),
        nullptr
      )
    ),
    al_list(
      al_sym("data"),
      "rt_d_ryu_bsp",
      "raw",
      xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_bsp_list(), nullptr)
    ),
    al_list(
      al_sym("data"),
      "rt_d_ryu_binv",
      "raw",
      xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_binv_list(), nullptr)
    ),
    al_list(
      al_sym("data"),
      "rt_d_ryu_csp",
      "raw",
      xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_csp_list(), nullptr)
    ),
    al_list(
      al_sym("data"),
      "rt_d_ryu_cinv",
      "raw",
      xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_cinv_list(), nullptr)
    )
  );
}

/// Scan a bounded byte span once (with 8-byte SWAR chunks for long fixnums). A non-fixnum result encodes the first digit's offset and the minus flag.
[[nodiscard]] AlVal xa_air_rt_w1n_parse_fixnum_fast_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1n_parse_fixnum_fast",
    sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("<="), al_sym("n"), int64_t{0}),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("buf"), al_sym("n"))),
        sexp(al_sym("p"), al_sym("i64"), al_sym("buf")),
        sexp(
          al_sym("c"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
          )
        ),
        sexp(al_sym("mask"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<="), al_sym("c"), int64_t{32}),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("p"), al_sym("end")),
          sexp(
            al_sym("set!"),
            al_sym("c"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
            )
          ),
          sexp(al_sym("if"), sexp(al_sym("u>"), al_sym("c"), int64_t{32}), sexp(al_sym("break"))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("c"), int64_t{32}),
              sexp(al_sym("!="), al_sym("c"), int64_t{10}),
              sexp(al_sym("!="), al_sym("c"), int64_t{9}),
              sexp(al_sym("!="), al_sym("c"), int64_t{13})
            ),
            sexp(al_sym("break"))
          ),
          sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("p"), al_sym("end")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("c"), int64_t{45}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("mask"), int64_t{-1}),
          sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("c"), int64_t{43}),
          sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("end"), al_sym("p")), int64_t{18}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("or"),
            sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("p"), al_sym("buf")), int64_t{2}),
            sexp(
              al_sym("select"),
              sexp(al_sym("=="), al_sym("mask"), int64_t{0}),
              int64_t{1},
              int64_t{3}
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("acc"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("p"), int64_t{8}), al_sym("end")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("v0"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0}),
                  int64_t{3472328296227680304LL}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("or"),
                    al_sym("v0"),
                    sexp(al_sym("+"), al_sym("v0"), int64_t{434041037028460038LL})
                  ),
                  int64_t{-1085102592571150096LL}
                ),
                int64_t{0}
              ),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("v1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v0"), int64_t{2561}), int64_t{8}),
                    int64_t{71777214294589695LL}
                  )
                ),
                sexp(
                  al_sym("v2"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v1"), int64_t{6553601}), int64_t{16}),
                    int64_t{281470681808895LL}
                  )
                ),
                sexp(
                  al_sym("d8"),
                  al_sym("i64"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("*"), al_sym("v2"), int64_t{42949672960001LL}),
                    int64_t{32}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(al_sym("+"), sexp(al_sym("*"), al_sym("acc"), int64_t{100000000}), al_sym("d8"))
              ),
              sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{8}))
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("p"), al_sym("end")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("d"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
                  ),
                  int64_t{48}
                )
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("u>"), al_sym("d"), int64_t{9}), sexp(al_sym("break"))),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(al_sym("+"), sexp(al_sym("*"), al_sym("acc"), int64_t{10}), al_sym("d"))
            ),
            sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("shl"),
            sexp(al_sym("-"), sexp(al_sym("xor"), al_sym("acc"), al_sym("mask")), al_sym("mask")),
            int64_t{3}
          )
        )
      )
    )
  );
}

/// Typed Alien-S decimal exponent scanner leaf (`(slice u8) pos -> i64`, `noguard`, checked `at` proven in bounds).
/// Shared by `rt_el_scan` and `rt_f64_parse_exact`; parses `e`/`E`, optional sign, and digits clamped once `e_val > 10^14`.
[[nodiscard]] AlVal xa_air_rt_w1n_scan_dec_exp_routine() {
  return xa_air_rt_s_expand(
    sexp(
      al_sym("def"),
      al_sym("rt_w1n_scan_dec_exp"),
      sexp(
        sexp(al_sym("s"), sexp(al_sym("slice"), al_sym("u8"))),
        sexp(al_sym("pos"), al_sym("i64"))
      ),
      al_sym("->"),
      al_sym("i64"),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("len"), al_sym("s"))),
          sexp(al_sym("i"), al_sym("i64"), al_sym("pos")),
          sexp(al_sym("e_val"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("e_neg"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("i"), int64_t{0}),
            sexp(al_sym(">="), al_sym("i"), al_sym("n"))
          ),
          sexp(al_sym("return"), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(sexp(al_sym("ce"), al_sym("i64"), sexp(al_sym("at"), al_sym("s"), al_sym("i")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("ce"), int64_t{101}),
              sexp(al_sym("!="), al_sym("ce"), int64_t{69})
            ),
            sexp(al_sym("return"), int64_t{0})
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
            sexp(
              al_sym("let*"),
              sexp(sexp(al_sym("ce1"), al_sym("i64"), sexp(al_sym("at"), al_sym("s"), al_sym("i")))),
              sexp(
                al_sym("if"),
                sexp(al_sym("="), al_sym("ce1"), int64_t{45}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("e_neg"), int64_t{1}),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("="), al_sym("ce1"), int64_t{43}),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                )
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("d"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("at"), al_sym("s"), al_sym("i")), int64_t{48})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("d"), int64_t{9}),
                sexp(
                  al_sym("return"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("e_neg"), int64_t{0}),
                    sexp(al_sym("-"), int64_t{0}, al_sym("e_val")),
                    al_sym("e_val")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("e_val"), int64_t{100000000000000LL}),
                sexp(
                  al_sym("set!"),
                  al_sym("e_val"),
                  sexp(al_sym("+"), sexp(al_sym("*"), al_sym("e_val"), int64_t{10}), al_sym("d"))
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("return"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("e_neg"), int64_t{0}),
              sexp(al_sym("-"), int64_t{0}, al_sym("e_val")),
              al_sym("e_val")
            )
          )
        )
      )
    )
  );
}

/// Alien-S let* bindings converting r (< 10^8) into its eight ASCII digits as the i64 `out`, first digit in the low byte,
/// with no table loads: 4+4 digits into 32-bit lanes, 2+2 into 16-bit lanes, then tens/ones bytes plus '0'. Lane
/// products stay below their lane width, so no carry crosses lanes.
[[nodiscard]] AlVal xa_air_rt_w1n_swar8_binds(auto r, auto out) {
  return al_list(
    al_list(
      al_sym("sw_h"),
      al_sym("i64"),
      al_list(al_sym("shr"), al_list(al_sym("*"), r, int64_t{109951163}), int64_t{40})
    ),
    al_list(
      al_sym("sw_v"),
      al_sym("i64"),
      al_list(
        al_sym("or"),
        al_sym("sw_h"),
        al_list(
          al_sym("shl"),
          al_list(al_sym("-"), r, sexp(al_sym("*"), al_sym("sw_h"), int64_t{10000})),
          int64_t{32}
        )
      )
    ),
    sexp(
      al_sym("sw_t"),
      al_sym("i64"),
      sexp(
        al_sym("and"),
        sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("sw_v"), int64_t{10486}), int64_t{20}),
        int64_t{545460846719LL}
      )
    ),
    sexp(
      al_sym("sw_w"),
      al_sym("i64"),
      sexp(
        al_sym("+"),
        sexp(al_sym("shl"), al_sym("sw_v"), int64_t{16}),
        sexp(al_sym("*"), al_sym("sw_t"), int64_t{-6553599})
      )
    ),
    sexp(
      al_sym("sw_d"),
      al_sym("i64"),
      sexp(
        al_sym("and"),
        sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("sw_w"), int64_t{103}), int64_t{10}),
        int64_t{4222189076152335LL}
      )
    ),
    al_list(
      out,
      al_sym("i64"),
      sexp(
        al_sym("+"),
        sexp(
          al_sym("+"),
          sexp(al_sym("shl"), al_sym("sw_w"), int64_t{8}),
          sexp(al_sym("*"), al_sym("sw_d"), int64_t{-2559})
        ),
        int64_t{3472328296227680304LL}
      )
    )
  );
}

/// Alien-S expression for exact decimal digit count (`1..8`) of `x` (`0 <= x < 10^8`) in 3 comparisons.
[[nodiscard]] AlVal xa_air_rt_w1n_dlen8(auto x) {
  return al_list(
    al_sym("if"),
    al_list(al_sym("u<"), x, int64_t{10000}),
    al_list(
      al_sym("if"),
      al_list(al_sym("u<"), x, int64_t{100}),
      al_list(al_sym("if"), al_list(al_sym("u<"), x, int64_t{10}), int64_t{1}, int64_t{2}),
      al_list(al_sym("if"), al_list(al_sym("u<"), x, int64_t{1000}), int64_t{3}, int64_t{4})
    ),
    al_list(
      al_sym("if"),
      al_list(al_sym("u<"), x, int64_t{1000000}),
      al_list(al_sym("if"), al_list(al_sym("u<"), x, int64_t{100000}), int64_t{5}, int64_t{6}),
      al_list(
        al_sym("if"),
        al_list(al_sym("u<"), x, int64_t{10000000}),
        int64_t{7},
        int64_t{8}
      )
    )
  );
}

/// Alien-S statement storing exact `d` (`1..8`) decimal digits of `x` (`0 <= x < 10^8`) at `dst[0..d)` via SWAR8.
[[nodiscard]] AlVal xa_air_rt_w1n_put_d8(auto dst, auto x, auto d) {
  return al_list(
    al_sym("if"),
    al_list(al_sym("=="), d, int64_t{1}),
    al_list(
      al_sym("store"),
      al_sym("i8"),
      dst,
      int64_t{0},
      al_list(al_sym("trunc"), al_sym("i8"), al_list(al_sym("+"), x, int64_t{48}))
    ),
    al_list(
      al_sym("let*"),
      al_append(xa_air_rt_w1n_swar8_binds(x, al_sym("sw_o")), al_list(
        al_list(
          al_sym("sw_r"),
          al_sym("i64"),
          al_list(
            al_sym("shr"),
            al_sym("sw_o"),
            al_list(al_sym("shl"), al_list(al_sym("-"), int64_t{8}, d), int64_t{3})
          )
        )
      )),
      al_list(
        al_sym("if"),
        al_list(al_sym("=="), d, int64_t{8}),
        al_list(al_sym("store"), al_sym("i64"), dst, int64_t{0}, al_sym("sw_r")),
        al_list(
          al_sym("if"),
          al_list(al_sym("u>="), d, int64_t{4}),
          al_list(
            al_sym("let"),
            al_list(
              al_list(
                al_sym("sh4"),
                al_sym("i64"),
                al_list(al_sym("shl"), al_list(al_sym("-"), d, int64_t{4}), int64_t{3})
              )
            ),
            al_list(
              al_sym("store"),
              al_sym("i32"),
              dst,
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("sw_r"))
            ),
            al_list(
              al_sym("store"),
              al_sym("i32"),
              dst,
              al_list(al_sym("-"), d, int64_t{4}),
              sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("shr"), al_sym("sw_r"), al_sym("sh4")))
            )
          ),
          al_list(
            al_sym("let"),
            al_list(
              al_list(
                al_sym("sh2"),
                al_sym("i64"),
                al_list(al_sym("shl"), al_list(al_sym("-"), d, int64_t{2}), int64_t{3})
              )
            ),
            al_list(
              al_sym("store"),
              al_sym("i16"),
              dst,
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i16"), al_sym("sw_r"))
            ),
            al_list(
              al_sym("store"),
              al_sym("i16"),
              dst,
              al_list(al_sym("-"), d, int64_t{2}),
              sexp(al_sym("trunc"), al_sym("i16"), sexp(al_sym("shr"), al_sym("sw_r"), al_sym("sh2")))
            )
          )
        )
      )
    )
  );
}

/// Returns both `rt_ryu_format` (call-free leaf checking ieee_exp in [872, 1292] upfront to kill abs_bits/sign immediately)
/// and `rt_ryu` (general subnormal/cold-exponent path) as one static quoted bundle (>= 128 cells, zero init-prefix heap).
[[nodiscard]] AlVal xa_air_rt_w1n_ryu_format_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ryu_format",
      sexp(
        sexp(al_sym("abs_bits"), al_sym("i64")),
        sexp(al_sym("sign"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ieee_exp"),
            al_sym("i64"),
            sexp(al_sym("shr"), al_sym("abs_bits"), int64_t{52})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("ieee_exp"), int64_t{872}), int64_t{421}),
          sexp(al_sym("tailcall"), "rt_ryu", al_sym("abs_bits"), al_sym("sign"), al_sym("buf"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("ieee_mant"),
              al_sym("i64"),
              sexp(al_sym("and"), al_sym("abs_bits"), int64_t{4503599627370495LL})
            ),
            sexp(
              al_sym("m2"),
              al_sym("i64"),
              sexp(al_sym("or"), al_sym("ieee_mant"), int64_t{4503599627370496LL})
            ),
            sexp(al_sym("e2"), al_sym("i64"), sexp(al_sym("-"), al_sym("ieee_exp"), int64_t{1077})),
            sexp(
              al_sym("mm_shift"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("!="), al_sym("ieee_mant"), int64_t{0}),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("even"),
              al_sym("i64"),
              sexp(al_sym("xor"), sexp(al_sym("and"), al_sym("ieee_mant"), int64_t{1}), int64_t{1})
            ),
            sexp(al_sym("mv"), al_sym("i64"), sexp(al_sym("shl"), al_sym("m2"), int64_t{2})),
            sexp(al_sym("ix"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("tbl"), al_sym("i64"), int64_t{0}),
            sexp(
              al_sym("jf"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                sexp(al_sym("shl"), al_sym("sign"), int64_t{8}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shl"), al_sym("even"), int64_t{9}),
                  sexp(al_sym("shl"), al_sym("mm_shift"), int64_t{13})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("e2"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("q"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("e2"), int64_t{78913}), int64_t{18}),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym(">"), al_sym("e2"), int64_t{3}),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("ix"), al_sym("q")),
              sexp(
                al_sym("set!"),
                al_sym("tbl"),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1n_ryu_hot_inv"))
              ),
              sexp(
                al_sym("set!"),
                al_sym("jf"),
                sexp(
                  al_sym("or"),
                  al_sym("jf"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("q"), int64_t{1217359}), int64_t{19}),
                          al_sym("q")
                        ),
                        al_sym("e2")
                      ),
                      int64_t{61}
                    ),
                    sexp(al_sym("shl"), al_sym("q"), int64_t{16})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("q"), int64_t{21}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("dp"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("ptr+"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1n_p5div"))
                        ),
                        sexp(al_sym("shl"), al_sym("q"), int64_t{4})
                      )
                    ),
                    sexp(
                      al_sym("inv"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{0})
                    ),
                    sexp(
                      al_sym("lim"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{8})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("u<="),
                      sexp(al_sym("*"), al_sym("mv"), int64_t{-3689348814741910323LL}),
                      int64_t{3689348814741910323LL}
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<="), sexp(al_sym("*"), al_sym("mv"), al_sym("inv")), al_sym("lim")),
                      sexp(al_sym("set!"), al_sym("jf"), sexp(al_sym("or"), al_sym("jf"), int64_t{1024}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("even"), int64_t{0}),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("u<="),
                          sexp(
                            al_sym("*"),
                            sexp(al_sym("-"), al_sym("mv"), sexp(al_sym("+"), int64_t{1}, al_sym("mm_shift"))),
                            al_sym("inv")
                          ),
                          al_sym("lim")
                        ),
                        sexp(al_sym("set!"), al_sym("jf"), sexp(al_sym("or"), al_sym("jf"), int64_t{2048}))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("u<="),
                          sexp(al_sym("*"), sexp(al_sym("+"), al_sym("mv"), int64_t{2}), al_sym("inv")),
                          al_sym("lim")
                        ),
                        sexp(al_sym("set!"), al_sym("jf"), sexp(al_sym("or"), al_sym("jf"), int64_t{4096}))
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("ae2"), al_sym("i64"), sexp(al_sym("-"), int64_t{0}, al_sym("e2"))),
                sexp(
                  al_sym("q"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("ae2"), int64_t{732923}), int64_t{20}),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym(">"), al_sym("ae2"), int64_t{1}),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("ii"), al_sym("i64"), sexp(al_sym("-"), al_sym("ae2"), al_sym("q")))
              ),
              sexp(al_sym("set!"), al_sym("ix"), al_sym("ii")),
              sexp(
                al_sym("set!"),
                al_sym("tbl"),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1n_ryu_hot_pos"))
              ),
              sexp(
                al_sym("set!"),
                al_sym("jf"),
                sexp(
                  al_sym("or"),
                  al_sym("jf"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        al_sym("q"),
                        sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("ii"), int64_t{1217359}), int64_t{19})
                      ),
                      int64_t{60}
                    ),
                    sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("q"), al_sym("e2")), int64_t{16})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("q"), int64_t{1}),
                sexp(
                  al_sym("set!"),
                  al_sym("jf"),
                  sexp(
                    al_sym("or"),
                    al_sym("jf"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("!="), al_sym("even"), int64_t{0}),
                      int64_t{3072},
                      int64_t{5120}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("q"), int64_t{63}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("and"),
                        al_sym("mv"),
                        sexp(al_sym("-"), sexp(al_sym("shl"), int64_t{1}, al_sym("q")), int64_t{1})
                      ),
                      int64_t{0}
                    ),
                    sexp(al_sym("set!"), al_sym("jf"), sexp(al_sym("or"), al_sym("jf"), int64_t{1024}))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ep"),
                al_sym("ptr"),
                sexp(
                  al_sym("ptr+"),
                  sexp(al_sym("i64->ptr"), al_sym("tbl")),
                  sexp(al_sym("shl"), al_sym("ix"), int64_t{4})
                )
              ),
              sexp(
                al_sym("elo"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
              ),
              sexp(
                al_sym("ehi"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
              ),
              sexp(al_sym("jj"), al_sym("i64"), sexp(al_sym("and"), al_sym("jf"), int64_t{63})),
              sexp(al_sym("sh"), al_sym("i64"), sexp(al_sym("-"), int64_t{64}, al_sym("jj"))),
              sexp(al_sym("rl"), al_sym("i64"), sexp(al_sym("*"), al_sym("mv"), al_sym("ehi"))),
              sexp(al_sym("rh"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("mv"), al_sym("ehi"))),
              sexp(
                al_sym("rm"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("rl"), sexp(al_sym("umulh"), al_sym("mv"), al_sym("elo")))
              ),
              sexp(
                al_sym("vr"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shr"), al_sym("rm"), al_sym("jj")),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("+"),
                      al_sym("rh"),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("u<"), al_sym("rm"), al_sym("rl")),
                        int64_t{1},
                        int64_t{0}
                      )
                    ),
                    al_sym("sh")
                  )
                )
              ),
              sexp(al_sym("mp"), al_sym("i64"), sexp(al_sym("+"), al_sym("mv"), int64_t{2})),
              sexp(al_sym("pl"), al_sym("i64"), sexp(al_sym("*"), al_sym("mp"), al_sym("ehi"))),
              sexp(al_sym("ph"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("mp"), al_sym("ehi"))),
              sexp(
                al_sym("pm"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("pl"), sexp(al_sym("umulh"), al_sym("mp"), al_sym("elo")))
              ),
              sexp(
                al_sym("vp"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shr"), al_sym("pm"), al_sym("jj")),
                    sexp(
                      al_sym("shl"),
                      sexp(
                        al_sym("+"),
                        al_sym("ph"),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("u<"), al_sym("pm"), al_sym("pl")),
                          int64_t{1},
                          int64_t{0}
                        )
                      ),
                      al_sym("sh")
                    )
                  ),
                  sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("jf"), int64_t{12}), int64_t{1})
                )
              ),
              sexp(
                al_sym("mn"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  al_sym("mv"),
                  sexp(
                    al_sym("+"),
                    int64_t{1},
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("jf"), int64_t{13}), int64_t{1})
                  )
                )
              ),
              sexp(al_sym("nl"), al_sym("i64"), sexp(al_sym("*"), al_sym("mn"), al_sym("ehi"))),
              sexp(al_sym("nh"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("mn"), al_sym("ehi"))),
              sexp(
                al_sym("nm"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("nl"), sexp(al_sym("umulh"), al_sym("mn"), al_sym("elo")))
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1n_ryu_shorten",
              al_sym("vr"),
              al_sym("vp"),
              sexp(
                al_sym("or"),
                sexp(al_sym("shr"), al_sym("nm"), al_sym("jj")),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("+"),
                    al_sym("nh"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("nm"), al_sym("nl")),
                      int64_t{1},
                      int64_t{0}
                    )
                  ),
                  al_sym("sh")
                )
              ),
              al_sym("jf"),
              al_sym("buf")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ryu",
      sexp(
        sexp(al_sym("abs_bits"), al_sym("i64")),
        sexp(al_sym("sign"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ieee_exp"),
            al_sym("i64"),
            sexp(al_sym("shr"), al_sym("abs_bits"), int64_t{52})
          ),
          sexp(
            al_sym("ieee_mant"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("abs_bits"), int64_t{4503599627370495LL})
          ),
          sexp(
            al_sym("m2"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("=="), al_sym("ieee_exp"), int64_t{0}),
              al_sym("ieee_mant"),
              sexp(al_sym("or"), al_sym("ieee_mant"), int64_t{4503599627370496LL})
            )
          ),
          sexp(
            al_sym("e2"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(
                al_sym("select"),
                sexp(al_sym("=="), al_sym("ieee_exp"), int64_t{0}),
                int64_t{1},
                al_sym("ieee_exp")
              ),
              int64_t{1077}
            )
          ),
          sexp(
            al_sym("mm_shift"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), al_sym("ieee_mant"), int64_t{0}),
                sexp(al_sym("u<="), al_sym("ieee_exp"), int64_t{1})
              ),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("even"),
            al_sym("i64"),
            sexp(al_sym("xor"), sexp(al_sym("and"), al_sym("ieee_mant"), int64_t{1}), int64_t{1})
          ),
          sexp(al_sym("mv"), al_sym("i64"), sexp(al_sym("shl"), al_sym("m2"), int64_t{2})),
          sexp(al_sym("ix"), al_sym("i64"), int64_t{0}),
          sexp(
            al_sym("jf"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shl"), al_sym("sign"), int64_t{8}),
              sexp(
                al_sym("or"),
                sexp(al_sym("shl"), al_sym("even"), int64_t{9}),
                sexp(al_sym("shl"), al_sym("mm_shift"), int64_t{13})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("e2"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("q"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("e2"), int64_t{78913}), int64_t{18}),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym(">"), al_sym("e2"), int64_t{3}),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("ix"), al_sym("q")),
            sexp(
              al_sym("set!"),
              al_sym("jf"),
              sexp(
                al_sym("or"),
                al_sym("jf"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("-"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("q"), int64_t{1217359}), int64_t{19}),
                        al_sym("q")
                      ),
                      al_sym("e2")
                    ),
                    int64_t{61}
                  ),
                  sexp(al_sym("shl"), al_sym("q"), int64_t{16})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("q"), int64_t{21}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("dp"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("ptr+"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1n_p5div"))
                      ),
                      sexp(al_sym("shl"), al_sym("q"), int64_t{4})
                    )
                  ),
                  sexp(
                    al_sym("inv"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{0})
                  ),
                  sexp(
                    al_sym("lim"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("u<="),
                    sexp(al_sym("*"), al_sym("mv"), int64_t{-3689348814741910323LL}),
                    int64_t{3689348814741910323LL}
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<="), sexp(al_sym("*"), al_sym("mv"), al_sym("inv")), al_sym("lim")),
                    sexp(al_sym("set!"), al_sym("jf"), sexp(al_sym("or"), al_sym("jf"), int64_t{1024}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("even"), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("u<="),
                        sexp(
                          al_sym("*"),
                          sexp(al_sym("-"), al_sym("mv"), sexp(al_sym("+"), int64_t{1}, al_sym("mm_shift"))),
                          al_sym("inv")
                        ),
                        al_sym("lim")
                      ),
                      sexp(al_sym("set!"), al_sym("jf"), sexp(al_sym("or"), al_sym("jf"), int64_t{2048}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("u<="),
                        sexp(al_sym("*"), sexp(al_sym("+"), al_sym("mv"), int64_t{2}), al_sym("inv")),
                        al_sym("lim")
                      ),
                      sexp(al_sym("set!"), al_sym("jf"), sexp(al_sym("or"), al_sym("jf"), int64_t{4096}))
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ae2"), al_sym("i64"), sexp(al_sym("-"), int64_t{0}, al_sym("e2"))),
              sexp(
                al_sym("q"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("ae2"), int64_t{732923}), int64_t{20}),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym(">"), al_sym("ae2"), int64_t{1}),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("ii"), al_sym("i64"), sexp(al_sym("-"), al_sym("ae2"), al_sym("q")))
            ),
            sexp(al_sym("set!"), al_sym("ix"), al_sym("ii")),
            sexp(
              al_sym("set!"),
              al_sym("jf"),
              sexp(
                al_sym("or"),
                al_sym("jf"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("-"),
                      al_sym("q"),
                      sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("ii"), int64_t{1217359}), int64_t{19})
                    ),
                    int64_t{60}
                  ),
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("q"), al_sym("e2")), int64_t{16})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("q"), int64_t{1}),
              sexp(
                al_sym("set!"),
                al_sym("jf"),
                sexp(
                  al_sym("or"),
                  al_sym("jf"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("!="), al_sym("even"), int64_t{0}),
                    int64_t{3072},
                    int64_t{5120}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("q"), int64_t{63}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("and"),
                      al_sym("mv"),
                      sexp(al_sym("-"), sexp(al_sym("shl"), int64_t{1}, al_sym("q")), int64_t{1})
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("set!"), al_sym("jf"), sexp(al_sym("or"), al_sym("jf"), int64_t{1024}))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("elo"), al_sym("i64")), sexp(al_sym("ehi"), al_sym("i64"))),
          sexp(
            al_sym("call"),
            "rt_ryu_ent_mv",
            al_sym("ix"),
            sexp(
              al_sym("select"),
              sexp(al_sym(">="), al_sym("e2"), int64_t{0}),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("jj"), al_sym("i64"), sexp(al_sym("and"), al_sym("jf"), int64_t{63})),
              sexp(al_sym("sh"), al_sym("i64"), sexp(al_sym("-"), int64_t{64}, al_sym("jj"))),
              sexp(al_sym("rl"), al_sym("i64"), sexp(al_sym("*"), al_sym("mv"), al_sym("ehi"))),
              sexp(al_sym("rh"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("mv"), al_sym("ehi"))),
              sexp(
                al_sym("rm"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("rl"), sexp(al_sym("umulh"), al_sym("mv"), al_sym("elo")))
              ),
              sexp(
                al_sym("vr"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shr"), al_sym("rm"), al_sym("jj")),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("+"),
                      al_sym("rh"),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("u<"), al_sym("rm"), al_sym("rl")),
                        int64_t{1},
                        int64_t{0}
                      )
                    ),
                    al_sym("sh")
                  )
                )
              ),
              sexp(al_sym("mp"), al_sym("i64"), sexp(al_sym("+"), al_sym("mv"), int64_t{2})),
              sexp(al_sym("pl"), al_sym("i64"), sexp(al_sym("*"), al_sym("mp"), al_sym("ehi"))),
              sexp(al_sym("ph"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("mp"), al_sym("ehi"))),
              sexp(
                al_sym("pm"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("pl"), sexp(al_sym("umulh"), al_sym("mp"), al_sym("elo")))
              ),
              sexp(
                al_sym("vp"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shr"), al_sym("pm"), al_sym("jj")),
                    sexp(
                      al_sym("shl"),
                      sexp(
                        al_sym("+"),
                        al_sym("ph"),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("u<"), al_sym("pm"), al_sym("pl")),
                          int64_t{1},
                          int64_t{0}
                        )
                      ),
                      al_sym("sh")
                    )
                  ),
                  sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("jf"), int64_t{12}), int64_t{1})
                )
              ),
              sexp(
                al_sym("mn"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  al_sym("mv"),
                  sexp(
                    al_sym("+"),
                    int64_t{1},
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("jf"), int64_t{13}), int64_t{1})
                  )
                )
              ),
              sexp(al_sym("nl"), al_sym("i64"), sexp(al_sym("*"), al_sym("mn"), al_sym("ehi"))),
              sexp(al_sym("nh"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("mn"), al_sym("ehi"))),
              sexp(
                al_sym("nm"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("nl"), sexp(al_sym("umulh"), al_sym("mn"), al_sym("elo")))
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1n_ryu_shorten",
              al_sym("vr"),
              al_sym("vp"),
              sexp(
                al_sym("or"),
                sexp(al_sym("shr"), al_sym("nm"), al_sym("jj")),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("+"),
                    al_sym("nh"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("nm"), al_sym("nl")),
                      int64_t{1},
                      int64_t{0}
                    )
                  ),
                  al_sym("sh")
                )
              ),
              al_sym("jf"),
              al_sym("buf")
            )
          )
        )
      )
    )
  );
}

/// Frameless zero-divq Ryu digit emitters (vr < 10^8 positional + scientific) as one static quoted bundle (>= 128 cells).
/// Buffer contract: callers supply at least 7 bytes before `buf` and 28 bytes from `buf` onward (callers give 32) and vr < 10^17.
[[nodiscard]] AlVal xa_air_rt_w1n_ryu_emit_fast_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ryu_emit_digits",
      sexp(
        sexp(al_sym("vr"), al_sym("i64")),
        sexp(al_sym("e10_tot"), al_sym("i64")),
        sexp(al_sym("sign"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("vr"), int64_t{100000000}),
        sexp(
          al_sym("tailcall"),
          "rt_w1n_ryu_emit_long",
          al_sym("vr"),
          al_sym("e10_tot"),
          al_sym("sign"),
          al_sym("buf")
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("olen"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("vr"), int64_t{10000}),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("vr"), int64_t{100}),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("vr"), int64_t{10}),
                  int64_t{1},
                  int64_t{2}
                ),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("vr"), int64_t{1000}),
                  int64_t{3},
                  int64_t{4}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("vr"), int64_t{1000000}),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("vr"), int64_t{100000}),
                  int64_t{5},
                  int64_t{6}
                ),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("vr"), int64_t{10000000}),
                  int64_t{7},
                  int64_t{8}
                )
              )
            )
          ),
          sexp(
            al_sym("exp"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("+"), al_sym("e10_tot"), al_sym("olen")), int64_t{1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), sexp(al_sym("+"), al_sym("exp"), int64_t{4}), int64_t{19}),
          sexp(
            al_sym("tailcall"),
            "rt_w1n_ryu_emit_sci",
            al_sym("vr"),
            al_sym("olen"),
            al_sym("exp"),
            al_sym("sign"),
            al_sym("buf")
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("buf"), al_sym("sign"))),
            sexp(
              al_sym("sw_h"),
              al_sym("i64"),
              sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("vr"), int64_t{109951163}), int64_t{40})
            ),
            sexp(
              al_sym("sw_v"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                al_sym("sw_h"),
                sexp(
                  al_sym("shl"),
                  sexp(al_sym("-"), al_sym("vr"), sexp(al_sym("*"), al_sym("sw_h"), int64_t{10000})),
                  int64_t{32}
                )
              )
            ),
            sexp(
              al_sym("sw_t"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("sw_v"), int64_t{10486}), int64_t{20}),
                int64_t{545460846719LL}
              )
            ),
            sexp(
              al_sym("sw_w"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("shl"), al_sym("sw_v"), int64_t{16}),
                sexp(al_sym("*"), al_sym("sw_t"), int64_t{-6553599})
              )
            ),
            sexp(
              al_sym("sw_d"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("sw_w"), int64_t{103}), int64_t{10}),
                int64_t{4222189076152335LL}
              )
            ),
            sexp(
              al_sym("sw_o"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("shl"), al_sym("sw_w"), int64_t{8}),
                  sexp(al_sym("*"), al_sym("sw_d"), int64_t{-2559})
                ),
                int64_t{3472328296227680304LL}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("exp"), int64_t{15}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("int_d"), al_sym("i64"), sexp(al_sym("+"), al_sym("exp"), int64_t{1}))),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<="), al_sym("olen"), al_sym("int_d")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("p"),
                    sexp(al_sym("-"), al_sym("olen"), int64_t{8}),
                    al_sym("sw_o")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("p"),
                    al_sym("olen"),
                    int64_t{3472328296227680304LL}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("p"),
                    sexp(al_sym("+"), al_sym("olen"), int64_t{8}),
                    int64_t{3472328296227680304LL}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i16"),
                    al_sym("p"),
                    al_sym("int_d"),
                    sexp(al_sym("trunc"), al_sym("i16"), int64_t{12334})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("sign"), int64_t{0}),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      al_sym("buf"),
                      int64_t{0},
                      sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("sign"), al_sym("int_d")), int64_t{2})
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("d0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("shr"),
                        al_sym("sw_o"),
                        sexp(al_sym("shl"), sexp(al_sym("-"), int64_t{8}, al_sym("olen")), int64_t{3})
                      )
                    )
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, al_sym("d0")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("p"),
                    sexp(al_sym("+"), al_sym("int_d"), int64_t{1}),
                    sexp(al_sym("shr"), al_sym("d0"), sexp(al_sym("shl"), al_sym("int_d"), int64_t{3}))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("p"),
                    al_sym("int_d"),
                    sexp(al_sym("trunc"), al_sym("i8"), int64_t{46})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("sign"), int64_t{0}),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      al_sym("buf"),
                      int64_t{0},
                      sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("sign"), al_sym("olen")), int64_t{1})
                  )
                )
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("p"),
                int64_t{0},
                int64_t{3472328296227680304LL}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("p"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("-"), sexp(al_sym("+"), al_sym("olen"), int64_t{1}), al_sym("exp")),
                  int64_t{8}
                ),
                al_sym("sw_o")
              ),
              sexp(
                al_sym("store"),
                al_sym("i16"),
                al_sym("p"),
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i16"), int64_t{11824})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("sign"), int64_t{0}),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("buf"),
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("sign"), al_sym("olen")), int64_t{1}),
                  al_sym("exp")
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_ryu_emit_sci",
      sexp(
        sexp(al_sym("vr"), al_sym("i64")),
        sexp(al_sym("olen"), al_sym("i64")),
        sexp(al_sym("exp"), al_sym("i64")),
        sexp(al_sym("sign"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("buf"), al_sym("sign"))),
          sexp(
            al_sym("kk"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("=="), al_sym("olen"), int64_t{1}),
              int64_t{2},
              al_sym("olen")
            )
          ),
          sexp(
            al_sym("xx"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("=="), al_sym("olen"), int64_t{1}),
              sexp(al_sym("*"), al_sym("vr"), int64_t{10}),
              al_sym("vr")
            )
          ),
          sexp(
            al_sym("aexp"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("<"), al_sym("exp"), int64_t{0}),
              sexp(al_sym("-"), int64_t{0}, al_sym("exp")),
              al_sym("exp")
            )
          ),
          sexp(
            al_sym("ew"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              int64_t{101},
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("<"), al_sym("exp"), int64_t{0}),
                  int64_t{45},
                  int64_t{43}
                ),
                int64_t{8}
              )
            )
          ),
          sexp(al_sym("el"), al_sym("i64"), int64_t{3})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("aexp"), int64_t{10}),
          sexp(
            al_sym("set!"),
            al_sym("ew"),
            sexp(
              al_sym("or"),
              al_sym("ew"),
              sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("aexp"), int64_t{48}), int64_t{16})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("aexp"), int64_t{100}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  true,
                  al_sym("i64"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("aexp"), int64_t{103}), int64_t{10})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("ew"),
                sexp(
                  al_sym("or"),
                  al_sym("ew"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), sexp(al_sym("+"), true, int64_t{48}), int64_t{16}),
                    sexp(
                      al_sym("shl"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), al_sym("aexp"), sexp(al_sym("*"), true, int64_t{10})),
                        int64_t{48}
                      ),
                      int64_t{24}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("el"), int64_t{4})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("h"),
                  al_sym("i64"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("aexp"), int64_t{5243}), int64_t{19})
                ),
                sexp(
                  al_sym("r"),
                  al_sym("i64"),
                  sexp(al_sym("-"), al_sym("aexp"), sexp(al_sym("*"), al_sym("h"), int64_t{100}))
                ),
                sexp(
                  true,
                  al_sym("i64"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("r"), int64_t{103}), int64_t{10})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("ew"),
                sexp(
                  al_sym("or"),
                  al_sym("ew"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("h"), int64_t{48}), int64_t{16}),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("shl"), sexp(al_sym("+"), true, int64_t{48}), int64_t{24}),
                      sexp(
                        al_sym("shl"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("-"), al_sym("r"), sexp(al_sym("*"), true, int64_t{10})),
                          int64_t{48}
                        ),
                        int64_t{32}
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("el"), int64_t{5})
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("rx"), al_sym("i64"), al_sym("xx")),
            sexp(al_sym("rk"), al_sym("i64"), al_sym("kk")),
            sexp(
              al_sym("re"),
              al_sym("ptr"),
              sexp(al_sym("ptr+"), al_sym("p"), sexp(al_sym("+"), al_sym("kk"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("rk"), int64_t{0}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("q"),
                  al_sym("i64"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("umulh"), al_sym("rx"), int64_t{-6067343680855748867LL}),
                    int64_t{26}
                  )
                ),
                sexp(
                  al_sym("rr"),
                  al_sym("i64"),
                  sexp(al_sym("-"), al_sym("rx"), sexp(al_sym("*"), al_sym("q"), int64_t{100000000}))
                ),
                sexp(
                  al_sym("sw_h"),
                  al_sym("i64"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("rr"), int64_t{109951163}), int64_t{40})
                ),
                sexp(
                  al_sym("sw_v"),
                  al_sym("i64"),
                  sexp(
                    al_sym("or"),
                    al_sym("sw_h"),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("-"), al_sym("rr"), sexp(al_sym("*"), al_sym("sw_h"), int64_t{10000})),
                      int64_t{32}
                    )
                  )
                ),
                sexp(
                  al_sym("sw_t"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("sw_v"), int64_t{10486}), int64_t{20}),
                    int64_t{545460846719LL}
                  )
                ),
                sexp(
                  al_sym("sw_w"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("shl"), al_sym("sw_v"), int64_t{16}),
                    sexp(al_sym("*"), al_sym("sw_t"), int64_t{-6553599})
                  )
                ),
                sexp(
                  al_sym("sw_d"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("sw_w"), int64_t{103}), int64_t{10}),
                    int64_t{4222189076152335LL}
                  )
                ),
                sexp(
                  al_sym("dw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("shl"), al_sym("sw_w"), int64_t{8}),
                      sexp(al_sym("*"), al_sym("sw_d"), int64_t{-2559})
                    ),
                    int64_t{3472328296227680304LL}
                  )
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("re"), int64_t{-8}, al_sym("dw")),
              sexp(al_sym("set!"), al_sym("rx"), al_sym("q")),
              sexp(al_sym("set!"), al_sym("re"), sexp(al_sym("ptr+"), al_sym("re"), int64_t{-8})),
              sexp(al_sym("set!"), al_sym("rk"), sexp(al_sym("-"), al_sym("rk"), int64_t{8}))
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i16"),
          al_sym("p"),
          int64_t{0},
          sexp(
            al_sym("trunc"),
            al_sym("i16"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{1})
              ),
              int64_t{11776}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("p"),
          sexp(al_sym("+"), al_sym("kk"), int64_t{1}),
          al_sym("ew")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("sign"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("buf"),
            int64_t{0},
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("+"),
            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("sign"), al_sym("kk")), int64_t{1}),
            al_sym("el")
          )
        )
      )
    )
  );
}

/// Loop-free, zero-divq, zero-readback positional Ryu formatters for 9..16 digit (rt_w1n_ryu_emit_long) and 17-digit
/// (rt_w1n_ryu_emit_d17) values as one static quoted bundle (>= 128 cells, eliminating store-to-load forwarding stalls).
[[nodiscard]] AlVal xa_air_rt_w1n_ryu_emit_long_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1n_ryu_emit_long",
      sexp(
        sexp(al_sym("vr"), al_sym("i64")),
        sexp(al_sym("e10_tot"), al_sym("i64")),
        sexp(al_sym("sign"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("hi"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("umulh"), al_sym("vr"), int64_t{-6067343680855748867LL}),
              int64_t{26}
            )
          ),
          sexp(
            al_sym("lo"),
            al_sym("i64"),
            sexp(al_sym("-"), al_sym("vr"), sexp(al_sym("*"), al_sym("hi"), int64_t{100000000}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), al_sym("hi"), int64_t{100000000}),
          sexp(
            al_sym("tailcall"),
            "rt_w1n_ryu_emit_d17",
            al_sym("vr"),
            al_sym("hi"),
            al_sym("lo"),
            al_sym("e10_tot"),
            al_sym("sign"),
            al_sym("buf")
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("hi_len"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("hi"), int64_t{10000}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), al_sym("hi"), int64_t{100}),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("hi"), int64_t{10}),
                    int64_t{1},
                    int64_t{2}
                  ),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("hi"), int64_t{1000}),
                    int64_t{3},
                    int64_t{4}
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), al_sym("hi"), int64_t{1000000}),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("hi"), int64_t{100000}),
                    int64_t{5},
                    int64_t{6}
                  ),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("hi"), int64_t{10000000}),
                    int64_t{7},
                    int64_t{8}
                  )
                )
              )
            ),
            sexp(al_sym("olen"), al_sym("i64"), sexp(al_sym("+"), al_sym("hi_len"), int64_t{8})),
            sexp(
              al_sym("exp"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("+"), al_sym("e10_tot"), al_sym("olen")), int64_t{1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), sexp(al_sym("+"), al_sym("exp"), int64_t{4}), int64_t{19}),
            sexp(
              al_sym("tailcall"),
              "rt_w1n_ryu_emit_sci",
              al_sym("vr"),
              al_sym("olen"),
              al_sym("exp"),
              al_sym("sign"),
              al_sym("buf")
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("buf"), al_sym("sign"))),
              sexp(
                al_sym("h1"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("hi"), int64_t{109951163}), int64_t{40})
              ),
              sexp(
                al_sym("hv"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  al_sym("h1"),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("-"), al_sym("hi"), sexp(al_sym("*"), al_sym("h1"), int64_t{10000})),
                    int64_t{32}
                  )
                )
              ),
              sexp(
                al_sym("ht"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("hv"), int64_t{10486}), int64_t{20}),
                  int64_t{545460846719LL}
                )
              ),
              sexp(
                al_sym("hw"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("shl"), al_sym("hv"), int64_t{16}),
                  sexp(al_sym("*"), al_sym("ht"), int64_t{-6553599})
                )
              ),
              sexp(
                al_sym("hd"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("hw"), int64_t{103}), int64_t{10}),
                  int64_t{4222189076152335LL}
                )
              ),
              sexp(
                al_sym("sw_hi"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("shl"), al_sym("hw"), int64_t{8}),
                    sexp(al_sym("*"), al_sym("hd"), int64_t{-2559})
                  ),
                  int64_t{3472328296227680304LL}
                )
              ),
              sexp(
                al_sym("d_hi"),
                al_sym("i64"),
                sexp(
                  al_sym("shr"),
                  al_sym("sw_hi"),
                  sexp(al_sym("shl"), sexp(al_sym("-"), int64_t{8}, al_sym("hi_len")), int64_t{3})
                )
              ),
              sexp(
                al_sym("l1"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("lo"), int64_t{109951163}), int64_t{40})
              ),
              sexp(
                al_sym("lv"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  al_sym("l1"),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("-"), al_sym("lo"), sexp(al_sym("*"), al_sym("l1"), int64_t{10000})),
                    int64_t{32}
                  )
                )
              ),
              sexp(
                al_sym("lt"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("lv"), int64_t{10486}), int64_t{20}),
                  int64_t{545460846719LL}
                )
              ),
              sexp(
                al_sym("lw"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("shl"), al_sym("lv"), int64_t{16}),
                  sexp(al_sym("*"), al_sym("lt"), int64_t{-6553599})
                )
              ),
              sexp(
                al_sym("ld"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("lw"), int64_t{103}), int64_t{10}),
                  int64_t{4222189076152335LL}
                )
              ),
              sexp(
                al_sym("sw_lo"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("shl"), al_sym("lw"), int64_t{8}),
                    sexp(al_sym("*"), al_sym("ld"), int64_t{-2559})
                  ),
                  int64_t{3472328296227680304LL}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("exp"), int64_t{15}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("int_d"), al_sym("i64"), sexp(al_sym("+"), al_sym("exp"), int64_t{1}))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<="), al_sym("olen"), al_sym("int_d")),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, al_sym("d_hi")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("p"), al_sym("hi_len"), al_sym("sw_lo")),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("p"),
                      al_sym("olen"),
                      int64_t{3472328296227680304LL}
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i16"),
                      al_sym("p"),
                      al_sym("int_d"),
                      sexp(al_sym("trunc"), al_sym("i16"), int64_t{12334})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("sign"), int64_t{0}),
                      sexp(
                        al_sym("store"),
                        al_sym("i8"),
                        al_sym("buf"),
                        int64_t{0},
                        sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("sign"), al_sym("int_d")), int64_t{2})
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, al_sym("d_hi")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<="), al_sym("int_d"), al_sym("hi_len")),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("u<"), al_sym("int_d"), al_sym("hi_len")),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            al_sym("p"),
                            sexp(al_sym("+"), al_sym("int_d"), int64_t{1}),
                            sexp(al_sym("shr"), al_sym("d_hi"), sexp(al_sym("shl"), al_sym("int_d"), int64_t{3}))
                          )
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("p"),
                          sexp(al_sym("+"), al_sym("hi_len"), int64_t{1}),
                          al_sym("sw_lo")
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), al_sym("hi_len"), al_sym("sw_lo")),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("p"),
                          sexp(al_sym("+"), al_sym("int_d"), int64_t{1}),
                          sexp(
                            al_sym("shr"),
                            al_sym("sw_lo"),
                            sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("int_d"), al_sym("hi_len")), int64_t{3})
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      al_sym("p"),
                      al_sym("int_d"),
                      sexp(al_sym("trunc"), al_sym("i8"), int64_t{46})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("sign"), int64_t{0}),
                      sexp(
                        al_sym("store"),
                        al_sym("i8"),
                        al_sym("buf"),
                        int64_t{0},
                        sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("sign"), al_sym("olen")), int64_t{1})
                    )
                  )
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("p"),
                  int64_t{0},
                  int64_t{3472328296227680304LL}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("p"),
                  sexp(al_sym("-"), int64_t{1}, al_sym("exp")),
                  al_sym("d_hi")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("p"),
                  sexp(al_sym("+"), sexp(al_sym("-"), int64_t{1}, al_sym("exp")), al_sym("hi_len")),
                  al_sym("sw_lo")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i16"),
                  al_sym("p"),
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i16"), int64_t{11824})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("sign"), int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("buf"),
                    int64_t{0},
                    sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("sign"), al_sym("olen")), int64_t{1}),
                    al_sym("exp")
                  )
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_ryu_emit_d17",
      sexp(
        sexp(al_sym("vr"), al_sym("i64")),
        sexp(al_sym("q1"), al_sym("i64")),
        sexp(al_sym("r0"), al_sym("i64")),
        sexp(al_sym("e10_tot"), al_sym("i64")),
        sexp(al_sym("sign"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("exp"), al_sym("i64"), sexp(al_sym("+"), al_sym("e10_tot"), int64_t{16}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), sexp(al_sym("+"), al_sym("exp"), int64_t{4}), int64_t{19}),
          sexp(
            al_sym("tailcall"),
            "rt_w1n_ryu_emit_sci",
            al_sym("vr"),
            int64_t{17},
            al_sym("exp"),
            al_sym("sign"),
            al_sym("buf")
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("buf"), al_sym("sign"))),
            sexp(
              al_sym("d0"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("umulh"), al_sym("q1"), int64_t{-6067343680855748867LL}),
                int64_t{26}
              )
            ),
            sexp(
              al_sym("r1"),
              al_sym("i64"),
              sexp(al_sym("-"), al_sym("q1"), sexp(al_sym("*"), al_sym("d0"), int64_t{100000000}))
            ),
            sexp(
              al_sym("m1"),
              al_sym("i64"),
              sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("r1"), int64_t{109951163}), int64_t{40})
            ),
            sexp(
              al_sym("mv"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                al_sym("m1"),
                sexp(
                  al_sym("shl"),
                  sexp(al_sym("-"), al_sym("r1"), sexp(al_sym("*"), al_sym("m1"), int64_t{10000})),
                  int64_t{32}
                )
              )
            ),
            sexp(
              al_sym("mt"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("mv"), int64_t{10486}), int64_t{20}),
                int64_t{545460846719LL}
              )
            ),
            sexp(
              al_sym("mw"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("shl"), al_sym("mv"), int64_t{16}),
                sexp(al_sym("*"), al_sym("mt"), int64_t{-6553599})
              )
            ),
            sexp(
              al_sym("md"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("mw"), int64_t{103}), int64_t{10}),
                int64_t{4222189076152335LL}
              )
            ),
            sexp(
              al_sym("sw_mid"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("shl"), al_sym("mw"), int64_t{8}),
                  sexp(al_sym("*"), al_sym("md"), int64_t{-2559})
                ),
                int64_t{3472328296227680304LL}
              )
            ),
            sexp(
              al_sym("l1"),
              al_sym("i64"),
              sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("r0"), int64_t{109951163}), int64_t{40})
            ),
            sexp(
              al_sym("lv"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                al_sym("l1"),
                sexp(
                  al_sym("shl"),
                  sexp(al_sym("-"), al_sym("r0"), sexp(al_sym("*"), al_sym("l1"), int64_t{10000})),
                  int64_t{32}
                )
              )
            ),
            sexp(
              al_sym("lt"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("lv"), int64_t{10486}), int64_t{20}),
                int64_t{545460846719LL}
              )
            ),
            sexp(
              al_sym("lw"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("shl"), al_sym("lv"), int64_t{16}),
                sexp(al_sym("*"), al_sym("lt"), int64_t{-6553599})
              )
            ),
            sexp(
              al_sym("ld"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("lw"), int64_t{103}), int64_t{10}),
                int64_t{4222189076152335LL}
              )
            ),
            sexp(
              al_sym("sw_lo"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("shl"), al_sym("lw"), int64_t{8}),
                  sexp(al_sym("*"), al_sym("ld"), int64_t{-2559})
                ),
                int64_t{3472328296227680304LL}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("exp"), int64_t{15}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("int_d"), al_sym("i64"), sexp(al_sym("+"), al_sym("exp"), int64_t{1}))),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("p"),
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("+"), al_sym("d0"), int64_t{48}))
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{1}, al_sym("sw_mid")),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<="), al_sym("int_d"), int64_t{9}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("mid_k"), al_sym("i64"), sexp(al_sym("-"), al_sym("int_d"), int64_t{1}))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("mid_k"), int64_t{8}),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("p"),
                      sexp(al_sym("+"), al_sym("int_d"), int64_t{1}),
                      sexp(al_sym("shr"), al_sym("sw_mid"), sexp(al_sym("shl"), al_sym("mid_k"), int64_t{3}))
                    )
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{10}, al_sym("sw_lo"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{9}, al_sym("sw_lo")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("p"),
                    sexp(al_sym("+"), al_sym("int_d"), int64_t{1}),
                    sexp(
                      al_sym("shr"),
                      al_sym("sw_lo"),
                      sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("int_d"), int64_t{9}), int64_t{3})
                    )
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("p"),
                al_sym("int_d"),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{46})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("sign"), int64_t{0}),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("buf"),
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                )
              ),
              sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("sign"), int64_t{18}))
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("p"),
                int64_t{0},
                int64_t{3472328296227680304LL}
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("p"),
                sexp(al_sym("-"), int64_t{1}, al_sym("exp")),
                sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("+"), al_sym("d0"), int64_t{48}))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("p"),
                sexp(al_sym("-"), int64_t{2}, al_sym("exp")),
                al_sym("sw_mid")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("p"),
                sexp(al_sym("-"), int64_t{10}, al_sym("exp")),
                al_sym("sw_lo")
              ),
              sexp(
                al_sym("store"),
                al_sym("i16"),
                al_sym("p"),
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i16"), int64_t{11824})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("sign"), int64_t{0}),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("buf"),
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("-"), sexp(al_sym("+"), al_sym("sign"), int64_t{18}), al_sym("exp"))
              )
            )
          )
        )
      )
    )
  );
}

/// Emit one binary f64 operation. The common fixnum/boxed-f64 pair needs no calls
/// to the coercer; cold cases still perform the original left-to-right coercions.
[[nodiscard]] AlVal xa_air_rt_w1n_f64_binop(auto name, auto slow_name, auto op, auto pred) {
  const auto apply_op = [&]() -> AlVal {
    if (al_truthy(pred)) {
      return al_list(
        al_sym("ret"),
        al_list(
          al_sym("if"),
          al_list(op, al_sym("fa"), al_sym("fb")),
          sexp(al_sym("true")),
          sexp(nullptr)
        )
      );
    } else {
      return al_list(al_sym("tailcall"), "rt_f64_box", al_list(op, al_sym("fa"), al_sym("fb")));
    }
  }();
  return al_list(
    al_list(
      al_sym("routine"),
      name,
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      al_list(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        al_list(
          al_sym("let"),
          sexp(
            sexp(al_sym("fa"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
            sexp(al_sym("fb"), al_sym("f64"), sexp(al_sym("f"), 0.0))
          ),
          al_list(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("fa"),
              sexp(al_sym("i64->f64"), sexp(al_sym("sar"), al_sym("wa"), int64_t{3}))
            ),
            al_list(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{5}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{5})),
                      int64_t{0}
                    ),
                    int64_t{248}
                  ),
                  int64_t{216}
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("fa"),
                sexp(
                  al_sym("load"),
                  al_sym("f64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{5})),
                  int64_t{8}
                )
              ),
              al_list(al_sym("tailcall"), slow_name, al_sym("a"), al_sym("b"))
            )
          ),
          al_list(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("fb"),
              sexp(al_sym("i64->f64"), sexp(al_sym("sar"), al_sym("wb"), int64_t{3}))
            ),
            al_list(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{5}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                      int64_t{0}
                    ),
                    int64_t{248}
                  ),
                  int64_t{216}
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("fb"),
                sexp(
                  al_sym("load"),
                  al_sym("f64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                  int64_t{8}
                )
              ),
              al_list(al_sym("tailcall"), slow_name, al_sym("a"), al_sym("b"))
            )
          ),
          apply_op
        )
      )
    ),
    al_list(
      al_sym("routine"),
      slow_name,
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      al_list(
        al_sym("let"),
        sexp(
          sexp(al_sym("fa"), al_sym("f64"), sexp(al_sym("call"), "rt_f64_unbox", al_sym("a"))),
          sexp(al_sym("fb"), al_sym("f64"), sexp(al_sym("call"), "rt_f64_unbox", al_sym("b")))
        ),
        apply_op
      )
    )
  );
}

/// Keep the arithmetic and ordered predicates on the same dispatch path.
[[nodiscard]] AlVal xa_air_rt_w1n_f64_binops() {
  return al_append(xa_air_rt_w1n_f64_binop("rt_b_f64_add", "rt_w1n_f64_add_slow", al_sym("fadd"), nullptr), al_append(xa_air_rt_w1n_f64_binop("rt_b_f64_sub", "rt_w1n_f64_sub_slow", al_sym("fsub"), nullptr), al_append(xa_air_rt_w1n_f64_binop("rt_b_f64_mul", "rt_w1n_f64_mul_slow", al_sym("fmul"), nullptr), al_append(xa_air_rt_w1n_f64_binop("rt_b_f64_div", "rt_w1n_f64_div_slow", al_sym("fdiv"), nullptr), al_append(xa_air_rt_w1n_f64_binop("rt_b_f64_lt", "rt_w1n_f64_lt_slow", al_sym("f<"), true), al_append(xa_air_rt_w1n_f64_binop("rt_b_f64_gt", "rt_w1n_f64_gt_slow", al_sym("f>"), true), xa_air_rt_w1n_f64_binop("rt_b_f64_eq", "rt_w1n_f64_eq_slow", al_sym("f=="), true)))))));
}

/// Alien-S statement writing the 8 decimal digits of r (< 10^8) directly to `dst` in one 8-byte SWAR8 store
/// (zero table loads, zero 16-bit load-masking, zero umulh, zero spills).
[[nodiscard]] AlVal xa_air_rt_w1n_store_d8_stmt(auto r, [[maybe_unused]] auto tbl_i, auto dst, auto off) {
  return al_list(
    al_sym("let*"),
    xa_air_rt_w1n_swar8_binds(r, al_sym("d8_w")),
    al_list(al_sym("store"), al_sym("i64"), dst, off, al_sym("d8_w"))
  );
}

/// Alien-S statement writing the 1..4 decimal digits of x (1 <= x < 10000) directly to `dst` via i8/i16 table stores.
[[nodiscard]] AlVal xa_air_rt_w1n_store_d4_stmt(auto x, auto tbl_i, auto dst) {
  return al_list(
    al_sym("if"),
    al_list(al_sym("u<"), x, int64_t{100}),
    al_list(
      al_sym("if"),
      al_list(al_sym("u<"), x, int64_t{10}),
      al_list(
        al_sym("store"),
        al_sym("i8"),
        dst,
        int64_t{0},
        al_list(al_sym("trunc"), al_sym("i8"), al_list(al_sym("+"), x, int64_t{48}))
      ),
      al_list(
        al_sym("store"),
        al_sym("i16"),
        dst,
        int64_t{0},
        al_list(
          al_sym("load"),
          al_sym("i16"),
          al_list(
            al_sym("i64->ptr"),
            al_list(al_sym("+"), tbl_i, al_list(al_sym("shl"), x, int64_t{1}))
          ),
          int64_t{0}
        )
      )
    ),
    al_list(
      al_sym("let*"),
      al_list(
        al_list(
          al_sym("d4_h"),
          al_sym("i64"),
          al_list(al_sym("shr"), al_list(al_sym("*"), x, int64_t{5243}), int64_t{19})
        ),
        al_list(
          al_sym("d4_l"),
          al_sym("i64"),
          al_list(al_sym("-"), x, sexp(al_sym("*"), al_sym("d4_h"), int64_t{100}))
        )
      ),
      al_list(
        al_sym("if"),
        sexp(al_sym("u<"), al_sym("d4_h"), int64_t{10}),
        al_list(
          al_sym("progn"),
          al_list(
            al_sym("store"),
            al_sym("i8"),
            dst,
            int64_t{0},
            sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("+"), al_sym("d4_h"), int64_t{48}))
          ),
          al_list(
            al_sym("store"),
            al_sym("i16"),
            dst,
            int64_t{1},
            al_list(
              al_sym("load"),
              al_sym("i16"),
              al_list(
                al_sym("i64->ptr"),
                al_list(al_sym("+"), tbl_i, sexp(al_sym("shl"), al_sym("d4_l"), int64_t{1}))
              ),
              int64_t{0}
            )
          )
        ),
        al_list(
          al_sym("progn"),
          al_list(
            al_sym("store"),
            al_sym("i16"),
            dst,
            int64_t{0},
            al_list(
              al_sym("load"),
              al_sym("i16"),
              al_list(
                al_sym("i64->ptr"),
                al_list(al_sym("+"), tbl_i, sexp(al_sym("shl"), al_sym("d4_h"), int64_t{1}))
              ),
              int64_t{0}
            )
          ),
          al_list(
            al_sym("store"),
            al_sym("i16"),
            dst,
            int64_t{2},
            al_list(
              al_sym("load"),
              al_sym("i16"),
              al_list(
                al_sym("i64->ptr"),
                al_list(al_sym("+"), tbl_i, sexp(al_sym("shl"), al_sym("d4_l"), int64_t{1}))
              ),
              int64_t{0}
            )
          )
        )
      )
    )
  );
}

/// Frameless 5..8 digit integer formatter (positive and negative) straight into the nursery: uses the two-digit lookup
/// table for 5..6 digits (u < 1,000,000, guaranteed slen <= 7) and branchless SWAR8 for 7..8 digits (static quoted >= 128 cells).
[[nodiscard]] AlVal xa_air_rt_w1n_fmt_u64_d8_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1n_fmt_u64_d8",
    sexp(sexp(al_sym("u"), al_sym("i64")), sexp(al_sym("neg"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("u<"), al_sym("u"), int64_t{1000000}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("tbl_i"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_digits100")),
              int64_t{14}
            )
          ),
          sexp(
            al_sym("q"),
            al_sym("i64"),
            sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("u"), int64_t{109951163}), int64_t{40})
          ),
          sexp(
            al_sym("r"),
            al_sym("i64"),
            sexp(al_sym("-"), al_sym("u"), sexp(al_sym("*"), al_sym("q"), int64_t{10000}))
          ),
          sexp(
            al_sym("rhi"),
            al_sym("i64"),
            sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("r"), int64_t{5243}), int64_t{19})
          ),
          sexp(
            al_sym("rlo"),
            al_sym("i64"),
            sexp(al_sym("-"), al_sym("r"), sexp(al_sym("*"), al_sym("rhi"), int64_t{100}))
          ),
          sexp(
            al_sym("lo4"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i16"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("tbl_i"), sexp(al_sym("shl"), al_sym("rhi"), int64_t{1}))
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i16"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("tbl_i"), sexp(al_sym("shl"), al_sym("rlo"), int64_t{1}))
                    ),
                    int64_t{0}
                  )
                ),
                int64_t{16}
              )
            )
          ),
          sexp(al_sym("out_d"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("slen"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("q"), int64_t{10}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("out_d"),
              sexp(
                al_sym("or"),
                sexp(al_sym("+"), al_sym("q"), int64_t{48}),
                sexp(al_sym("shl"), al_sym("lo4"), int64_t{8})
              )
            ),
            sexp(al_sym("set!"), al_sym("slen"), int64_t{5})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("out_d"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i16"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("tbl_i"), sexp(al_sym("shl"), al_sym("q"), int64_t{1}))
                    ),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("shl"), al_sym("lo4"), int64_t{16})
              )
            ),
            sexp(al_sym("set!"), al_sym("slen"), int64_t{6})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("out_d"),
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("out_d"), int64_t{8}), int64_t{45})
            ),
            sexp(al_sym("set!"), al_sym("slen"), sexp(al_sym("+"), al_sym("slen"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp"), int64_t{24}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u<"), al_sym("end"), al_sym("hp")),
              sexp(al_sym("u>"), al_sym("end"), sexp(al_sym("hl-get")))
            ),
            sexp(al_sym("tailcall"), "rt_w1n_fmt_short_slow", al_sym("out_d"), al_sym("slen"))
          ),
          sexp(al_sym("hp-set"), al_sym("end")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp")))),
            sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, int64_t{6160}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{8}, al_sym("slen")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{16}, al_sym("out_d")),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp"), int64_t{2}))
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sw_h"),
            al_sym("i64"),
            sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("u"), int64_t{109951163}), int64_t{40})
          ),
          sexp(
            al_sym("sw_v"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              al_sym("sw_h"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("-"), al_sym("u"), sexp(al_sym("*"), al_sym("sw_h"), int64_t{10000})),
                int64_t{32}
              )
            )
          ),
          sexp(
            al_sym("sw_t"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("sw_v"), int64_t{10486}), int64_t{20}),
              int64_t{545460846719LL}
            )
          ),
          sexp(
            al_sym("sw_w"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("shl"), al_sym("sw_v"), int64_t{16}),
              sexp(al_sym("*"), al_sym("sw_t"), int64_t{-6553599})
            )
          ),
          sexp(
            al_sym("sw_d"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("sw_w"), int64_t{103}), int64_t{10}),
              int64_t{4222189076152335LL}
            )
          ),
          sexp(
            al_sym("sw_o"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("+"),
                sexp(al_sym("shl"), al_sym("sw_w"), int64_t{8}),
                sexp(al_sym("*"), al_sym("sw_d"), int64_t{-2559})
              ),
              int64_t{3472328296227680304LL}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("u"), int64_t{10000000}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("digits"), al_sym("i64"), sexp(al_sym("shr"), al_sym("sw_o"), int64_t{8})),
              sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("hp-get")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("neg"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp"), int64_t{24}))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u<"), al_sym("end"), al_sym("hp")),
                    sexp(al_sym("u>"), al_sym("end"), sexp(al_sym("hl-get")))
                  ),
                  sexp(al_sym("tailcall"), "rt_w1n_fmt_short_slow", al_sym("digits"), int64_t{7})
                ),
                sexp(al_sym("hp-set"), al_sym("end")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp")))),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, int64_t{6160}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{8}, int64_t{7}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{16}, al_sym("digits")),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp"), int64_t{2}))
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("out_d"),
                    al_sym("i64"),
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("digits"), int64_t{8}), int64_t{45})
                  ),
                  sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp"), int64_t{32}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u<"), al_sym("end"), al_sym("hp")),
                    sexp(al_sym("u>"), al_sym("end"), sexp(al_sym("hl-get")))
                  ),
                  sexp(al_sym("tailcall"), "rt_w1n_fmt_short_slow", al_sym("out_d"), int64_t{8})
                ),
                sexp(al_sym("hp-set"), al_sym("end")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp")))),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, int64_t{8208}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{8}, int64_t{8}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{16}, al_sym("out_d")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{24}, int64_t{0}),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp"), int64_t{2}))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp"), int64_t{32}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("neg"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u<"), al_sym("end"), al_sym("hp")),
                    sexp(al_sym("u>"), al_sym("end"), sexp(al_sym("hl-get")))
                  ),
                  sexp(al_sym("tailcall"), "rt_w1n_fmt_short_slow", al_sym("sw_o"), int64_t{8})
                ),
                sexp(al_sym("hp-set"), al_sym("end")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp")))),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, int64_t{8208}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{8}, int64_t{8}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{16}, al_sym("sw_o")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{24}, int64_t{0}),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp"), int64_t{2}))
                  )
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u<"), al_sym("end"), al_sym("hp")),
                    sexp(al_sym("u>"), al_sym("end"), sexp(al_sym("hl-get")))
                  ),
                  sexp(al_sym("tailcall"), "rt_w1n_fmt_neg8_slow", al_sym("sw_o"))
                ),
                sexp(al_sym("hp-set"), al_sym("end")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp")))),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, int64_t{8208}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{8}, int64_t{9}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{24}, int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("p"),
                    int64_t{16},
                    sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{17}, al_sym("sw_o")),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp"), int64_t{2}))
                  )
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Frameless 9..12 digit integer formatter (u in 10^8..10^12-1): tot_len is always 9..13 so totb is always 32 B
/// (header 8208). Writes q1 (1..4 digits) and r0 (8 digits) directly into the nursery with zero frame and zero spills;
/// values >= 10^12 tail-call rt_w1n_fmt_u64_d16 (13..16 digits) or rt_w1n_fmt_u64_d20 (17..20 digits).
[[nodiscard]] AlVal xa_air_rt_w1n_fmt_u64_long_routine() {
  return al_list(
    al_sym("routine"),
    "rt_w1n_fmt_u64_long",
    sexp(sexp(al_sym("u"), al_sym("i64")), sexp(al_sym("neg"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("q1"),
          al_sym("i64"),
          sexp(
            al_sym("shr"),
            sexp(al_sym("umulh"), al_sym("u"), int64_t{-6067343680855748867LL}),
            int64_t{26}
          )
        ),
        sexp(
          al_sym("r0"),
          al_sym("i64"),
          sexp(al_sym("-"), al_sym("u"), sexp(al_sym("*"), al_sym("q1"), int64_t{100000000}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("q1"), int64_t{10000}),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("q1"), int64_t{100000000}),
          sexp(
            al_sym("tailcall"),
            "rt_w1n_fmt_u64_d16",
            al_sym("q1"),
            al_sym("r0"),
            al_sym("neg")
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1n_fmt_u64_d20",
            al_sym("q1"),
            al_sym("r0"),
            al_sym("neg")
          )
        )
      ),
      al_list(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("hi_len"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("q1"), int64_t{100}),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("q1"), int64_t{10}),
                int64_t{1},
                int64_t{2}
              ),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("q1"), int64_t{1000}),
                int64_t{3},
                int64_t{4}
              )
            )
          ),
          sexp(
            al_sym("tot_len"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("hi_len"), int64_t{8}), al_sym("neg"))
          ),
          sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp"), int64_t{32}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u<"), al_sym("end"), al_sym("hp")),
            sexp(al_sym("u>"), al_sym("end"), sexp(al_sym("hl-get")))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1n_fmt_d16_slow",
            al_sym("q1"),
            al_sym("r0"),
            al_sym("hi_len"),
            al_sym("neg")
          )
        ),
        sexp(al_sym("hp-set"), al_sym("end")),
        al_list(
          al_sym("let*"),
          sexp(
            sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp"))),
            sexp(
              al_sym("p0"),
              al_sym("ptr"),
              sexp(al_sym("ptr+"), al_sym("p"), sexp(al_sym("+"), int64_t{16}, al_sym("neg")))
            ),
            sexp(al_sym("dst"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("p0"), al_sym("hi_len"))),
            sexp(
              al_sym("tbl_i"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_digits100")),
                int64_t{14}
              )
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, int64_t{8208}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{8}, al_sym("tot_len")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{24}, int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{16},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
            )
          ),
          xa_air_rt_w1n_store_d4_stmt(al_sym("q1"), al_sym("tbl_i"), al_sym("p0")),
          xa_air_rt_w1n_store_d8_stmt(al_sym("r0"), al_sym("tbl_i"), al_sym("dst"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp"), int64_t{2}))
          )
        )
      )
    )
  );
}

/// Frameless 13..16 digit integer formatter (q1 in 10^4..10^8-1, r0 = u mod 10^8): splits q1 via 32-bit imul
/// (109951163 >> 40) and writes qa (1..4 digits), qb (4 digits), and r0 (8 digits) straight into the nursery (0 spills).
[[nodiscard]] AlVal xa_air_rt_w1n_fmt_u64_d16_routine() {
  return al_list(
    al_sym("routine"),
    "rt_w1n_fmt_u64_d16",
    sexp(
      sexp(al_sym("q1"), al_sym("i64")),
      sexp(al_sym("r0"), al_sym("i64")),
      sexp(al_sym("neg"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("qa"),
          al_sym("i64"),
          sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("q1"), int64_t{109951163}), int64_t{40})
        ),
        sexp(
          al_sym("qb"),
          al_sym("i64"),
          sexp(al_sym("-"), al_sym("q1"), sexp(al_sym("*"), al_sym("qa"), int64_t{10000}))
        ),
        sexp(
          al_sym("qal"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("qa"), int64_t{100}),
            sexp(
              al_sym("select"),
              sexp(al_sym("u<"), al_sym("qa"), int64_t{10}),
              int64_t{1},
              int64_t{2}
            ),
            sexp(
              al_sym("select"),
              sexp(al_sym("u<"), al_sym("qa"), int64_t{1000}),
              int64_t{3},
              int64_t{4}
            )
          )
        ),
        sexp(
          al_sym("tot_len"),
          al_sym("i64"),
          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("qal"), int64_t{12}), al_sym("neg"))
        ),
        sexp(
          al_sym("totb"),
          al_sym("i64"),
          sexp(
            al_sym("select"),
            sexp(al_sym("u<="), al_sym("tot_len"), int64_t{15}),
            int64_t{32},
            int64_t{40}
          )
        ),
        sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
        sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp"), al_sym("totb")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("u<"), al_sym("end"), al_sym("hp")),
          sexp(al_sym("u>"), al_sym("end"), sexp(al_sym("hl-get")))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1n_fmt_d16_slow",
          al_sym("q1"),
          al_sym("r0"),
          sexp(al_sym("+"), al_sym("qal"), int64_t{4}),
          al_sym("neg")
        )
      ),
      sexp(al_sym("hp-set"), al_sym("end")),
      al_list(
        al_sym("let*"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp"))),
          sexp(
            al_sym("p0"),
            al_sym("ptr"),
            sexp(al_sym("ptr+"), al_sym("p"), sexp(al_sym("+"), int64_t{16}, al_sym("neg")))
          ),
          sexp(al_sym("pb"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("p0"), al_sym("qal"))),
          sexp(
            al_sym("tbl_i"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_digits100")),
              int64_t{14}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("p"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{16})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{8}, al_sym("tot_len")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("p"),
          sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("p"),
            int64_t{16},
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
          )
        ),
        xa_air_rt_w1n_store_d4_stmt(al_sym("qa"), al_sym("tbl_i"), al_sym("p0")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("qbh"),
              al_sym("i64"),
              sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("qb"), int64_t{5243}), int64_t{19})
            ),
            sexp(
              al_sym("qbl"),
              al_sym("i64"),
              sexp(al_sym("-"), al_sym("qb"), sexp(al_sym("*"), al_sym("qbh"), int64_t{100}))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i16"),
            al_sym("pb"),
            int64_t{0},
            sexp(
              al_sym("load"),
              al_sym("i16"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("tbl_i"), sexp(al_sym("shl"), al_sym("qbh"), int64_t{1}))
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i16"),
            al_sym("pb"),
            int64_t{2},
            sexp(
              al_sym("load"),
              al_sym("i16"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("tbl_i"), sexp(al_sym("shl"), al_sym("qbl"), int64_t{1}))
              ),
              int64_t{0}
            )
          )
        ),
        xa_air_rt_w1n_store_d8_stmt(al_sym("r0"), al_sym("tbl_i"), al_sym("pb"), int64_t{4}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp"), int64_t{2}))
        )
      )
    )
  );
}

/// Frameless 17..20 digit integer formatter (q1 = u / 10^8 >= 10^8, r0 = u mod 10^8): computes tlen from q2 early,
/// bumps 40-byte nursery string (header 10256), and writes top, r1, r0 directly via i8/i16 table copies (0 spills).
[[nodiscard]] AlVal xa_air_rt_w1n_fmt_u64_d20_routine() {
  return al_list(
    al_sym("routine"),
    "rt_w1n_fmt_u64_d20",
    sexp(
      sexp(al_sym("q1"), al_sym("i64")),
      sexp(al_sym("r0"), al_sym("i64")),
      sexp(al_sym("neg"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("q2"),
          al_sym("i64"),
          sexp(
            al_sym("shr"),
            sexp(al_sym("umulh"), al_sym("q1"), int64_t{-6067343680855748867LL}),
            int64_t{26}
          )
        ),
        sexp(
          al_sym("r1"),
          al_sym("i64"),
          sexp(al_sym("-"), al_sym("q1"), sexp(al_sym("*"), al_sym("q2"), int64_t{100000000}))
        ),
        sexp(
          al_sym("tlen"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("q2"), int64_t{100}),
            sexp(
              al_sym("select"),
              sexp(al_sym("u<"), al_sym("q2"), int64_t{10}),
              int64_t{1},
              int64_t{2}
            ),
            sexp(
              al_sym("select"),
              sexp(al_sym("u<"), al_sym("q2"), int64_t{1000}),
              int64_t{3},
              int64_t{4}
            )
          )
        ),
        sexp(
          al_sym("tot_len"),
          al_sym("i64"),
          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("tlen"), int64_t{16}), al_sym("neg"))
        ),
        sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
        sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp"), int64_t{40}))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("u<"), al_sym("end"), al_sym("hp")),
          sexp(al_sym("u>"), al_sym("end"), sexp(al_sym("hl-get")))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1n_fmt_d20_slow",
          al_sym("q2"),
          al_sym("r1"),
          al_sym("r0"),
          al_sym("tlen"),
          al_sym("neg")
        )
      ),
      sexp(al_sym("hp-set"), al_sym("end")),
      al_list(
        al_sym("let*"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp"))),
          sexp(
            al_sym("p0"),
            al_sym("ptr"),
            sexp(al_sym("ptr+"), al_sym("p"), sexp(al_sym("+"), int64_t{16}, al_sym("neg")))
          ),
          sexp(al_sym("dst"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("p0"), al_sym("tlen")))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, int64_t{10256}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{8}, al_sym("tot_len")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{32}, int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("p"),
            int64_t{16},
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
          )
        ),
        al_list(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tbl_i"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_digits100")),
                int64_t{14}
              )
            )
          ),
          xa_air_rt_w1n_store_d4_stmt(al_sym("q2"), al_sym("tbl_i"), al_sym("p0")),
          xa_air_rt_w1n_store_d8_stmt(al_sym("r1"), al_sym("tbl_i"), al_sym("dst"), int64_t{0}),
          xa_air_rt_w1n_store_d8_stmt(al_sym("r0"), al_sym("tbl_i"), al_sym("dst"), int64_t{8})
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp"), int64_t{2}))
        )
      )
    )
  );
}

/// Nursery-full fallback for 9..16 digit integers: allocates via rt_str_alloc then writes q1 and r0 via table copies.
[[nodiscard]] AlVal xa_air_rt_w1n_fmt_d16_slow_routine() {
  return al_list(
    al_sym("routine"),
    "rt_w1n_fmt_d16_slow",
    sexp(
      sexp(al_sym("q1"), al_sym("i64")),
      sexp(al_sym("r0"), al_sym("i64")),
      sexp(al_sym("hi_len"), al_sym("i64")),
      sexp(al_sym("neg"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    al_list(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("tot_len"),
          al_sym("i64"),
          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("hi_len"), int64_t{8}), al_sym("neg"))
        ),
        sexp(
          al_sym("s"),
          al_sym("val"),
          sexp(al_sym("call"), "rt_str_alloc", al_sym("tot_len"))
        ),
        sexp(
          al_sym("p"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
          )
        ),
        sexp(
          al_sym("p0"),
          al_sym("ptr"),
          sexp(al_sym("ptr+"), al_sym("p"), sexp(al_sym("+"), int64_t{16}, al_sym("neg")))
        ),
        sexp(
          al_sym("tbl_i"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_digits100")),
            int64_t{14}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{16},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
        )
      ),
      al_list(
        al_sym("if"),
        sexp(al_sym("u<"), al_sym("q1"), int64_t{10000}),
        xa_air_rt_w1n_store_d4_stmt(al_sym("q1"), al_sym("tbl_i"), al_sym("p0")),
        al_list(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("qa"),
              al_sym("i64"),
              sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("q1"), int64_t{109951163}), int64_t{40})
            ),
            sexp(
              al_sym("qb"),
              al_sym("i64"),
              sexp(al_sym("-"), al_sym("q1"), sexp(al_sym("*"), al_sym("qa"), int64_t{10000}))
            ),
            sexp(
              al_sym("qbh"),
              al_sym("i64"),
              sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("qb"), int64_t{5243}), int64_t{19})
            ),
            sexp(
              al_sym("qbl"),
              al_sym("i64"),
              sexp(al_sym("-"), al_sym("qb"), sexp(al_sym("*"), al_sym("qbh"), int64_t{100}))
            ),
            sexp(
              al_sym("pb"),
              al_sym("ptr"),
              sexp(al_sym("ptr+"), al_sym("p0"), sexp(al_sym("-"), al_sym("hi_len"), int64_t{4}))
            )
          ),
          xa_air_rt_w1n_store_d4_stmt(al_sym("qa"), al_sym("tbl_i"), al_sym("p0")),
          sexp(
            al_sym("store"),
            al_sym("i16"),
            al_sym("pb"),
            int64_t{0},
            sexp(
              al_sym("load"),
              al_sym("i16"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("tbl_i"), sexp(al_sym("shl"), al_sym("qbh"), int64_t{1}))
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i16"),
            al_sym("pb"),
            int64_t{2},
            sexp(
              al_sym("load"),
              al_sym("i16"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("tbl_i"), sexp(al_sym("shl"), al_sym("qbl"), int64_t{1}))
              ),
              int64_t{0}
            )
          )
        )
      ),
      xa_air_rt_w1n_store_d8_stmt(
        al_sym("r0"),
        al_sym("tbl_i"),
        sexp(al_sym("ptr+"), al_sym("p0"), al_sym("hi_len")),
        int64_t{0}
      ),
      sexp(al_sym("ret"), al_sym("s"))
    )
  );
}

/// Nursery-full fallback for 17..20 digit integers: allocates via rt_str_alloc then writes q2, r1, r0 via table copies.
[[nodiscard]] AlVal xa_air_rt_w1n_fmt_d20_slow_routine() {
  return al_list(
    al_sym("routine"),
    "rt_w1n_fmt_d20_slow",
    sexp(
      sexp(al_sym("q2"), al_sym("i64")),
      sexp(al_sym("r1"), al_sym("i64")),
      sexp(al_sym("r0"), al_sym("i64")),
      sexp(al_sym("tlen"), al_sym("i64")),
      sexp(al_sym("neg"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    al_list(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("tot_len"),
          al_sym("i64"),
          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("tlen"), int64_t{16}), al_sym("neg"))
        ),
        sexp(
          al_sym("s"),
          al_sym("val"),
          sexp(al_sym("call"), "rt_str_alloc", al_sym("tot_len"))
        ),
        sexp(
          al_sym("p"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
          )
        ),
        sexp(
          al_sym("p0"),
          al_sym("ptr"),
          sexp(al_sym("ptr+"), al_sym("p"), sexp(al_sym("+"), int64_t{16}, al_sym("neg")))
        ),
        sexp(al_sym("dst"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("p0"), al_sym("tlen"))),
        sexp(
          al_sym("tbl_i"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_digits100")),
            int64_t{14}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{16},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
        )
      ),
      xa_air_rt_w1n_store_d4_stmt(al_sym("q2"), al_sym("tbl_i"), al_sym("p0")),
      xa_air_rt_w1n_store_d8_stmt(al_sym("r1"), al_sym("tbl_i"), al_sym("dst"), int64_t{0}),
      xa_air_rt_w1n_store_d8_stmt(al_sym("r0"), al_sym("tbl_i"), al_sym("dst"), int64_t{8}),
      sexp(al_sym("ret"), al_sym("s"))
    )
  );
}

/// Wave 1 numeric routines rt_f64_unbox through rt_f64_pow10 (part 1 of 10 of xa-air-rt-w1n-flt-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_flt_part_1() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_f64_unbox",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->f64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{216}
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("load"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                int64_t{8}
              )
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1n_f64_unbox_slow", al_sym("x"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_f64_unbox_slow",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{6}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(al_sym("bits->f64"), int64_t{0}))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{6})),
            sexp(
              al_sym("sign"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
            ),
            sexp(
              al_sym("nl"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("obj")),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("lp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("obj"), int64_t{24}))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("nl"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    al_sym("lp"),
                    sexp(al_sym("*"), sexp(al_sym("-"), al_sym("nl"), int64_t{1}), int64_t{4})
                  )
                ),
                int64_t{0}
              ),
              sexp(al_sym("break")),
              sexp(al_sym("set!"), al_sym("nl"), sexp(al_sym("-"), al_sym("nl"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("nl"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("zbits"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("sign"), int64_t{0}),
                    int64_t{-9223372036854775807LL-1},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("ret"), sexp(al_sym("bits->f64"), al_sym("zbits")))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("top_idx"), al_sym("i64"), sexp(al_sym("-"), al_sym("nl"), int64_t{1})),
              sexp(
                al_sym("l0"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    al_sym("lp"),
                    sexp(al_sym("*"), al_sym("top_idx"), int64_t{4})
                  )
                )
              ),
              sexp(al_sym("hi64"), al_sym("i64"), sexp(al_sym("shl"), al_sym("l0"), int64_t{32})),
              sexp(al_sym("lo32"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("sticky"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("top_idx"), int64_t{1}),
              sexp(
                al_sym("set!"),
                al_sym("hi64"),
                sexp(
                  al_sym("or"),
                  al_sym("hi64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      al_sym("lp"),
                      sexp(al_sym("*"), sexp(al_sym("-"), al_sym("top_idx"), int64_t{1}), int64_t{4})
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("top_idx"), int64_t{2}),
              sexp(
                al_sym("set!"),
                al_sym("lo32"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    al_sym("lp"),
                    sexp(al_sym("*"), sexp(al_sym("-"), al_sym("top_idx"), int64_t{2}), int64_t{4})
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("si"), al_sym("i64"), sexp(al_sym("-"), al_sym("top_idx"), int64_t{2}))),
              sexp(
                al_sym("while"),
                sexp(al_sym(">"), al_sym("si"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("-"), al_sym("si"), int64_t{1})),
                sexp(
                  al_sym("set!"),
                  al_sym("sticky"),
                  sexp(
                    al_sym("or"),
                    al_sym("sticky"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        al_sym("lp"),
                        sexp(al_sym("*"), al_sym("si"), int64_t{4})
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("lz"), al_sym("i64"), sexp(al_sym("clz"), al_sym("hi64"))),
                sexp(
                  al_sym("norm64"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("lz"), int64_t{0}),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("shl"), al_sym("hi64"), al_sym("lz")),
                      sexp(al_sym("shr"), al_sym("lo32"), sexp(al_sym("-"), int64_t{32}, al_sym("lz")))
                    ),
                    al_sym("hi64")
                  )
                ),
                sexp(
                  al_sym("rem_lo32"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("lz"), int64_t{0}),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("shl"), al_sym("lo32"), al_sym("lz")),
                      int64_t{4294967295LL}
                    ),
                    al_sym("lo32")
                  )
                ),
                sexp(
                  al_sym("exp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("top_idx"), int64_t{5}), int64_t{31}),
                    al_sym("lz")
                  )
                ),
                sexp(al_sym("mant"), al_sym("i64"), sexp(al_sym("shr"), al_sym("norm64"), int64_t{11})),
                sexp(
                  al_sym("rem11"),
                  al_sym("i64"),
                  sexp(al_sym("and"), al_sym("norm64"), int64_t{2047})
                ),
                sexp(al_sym("rnd"), al_sym("i64"), sexp(al_sym("shr"), al_sym("rem11"), int64_t{10})),
                sexp(
                  al_sym("stk"),
                  al_sym("i64"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("and"), al_sym("rem11"), int64_t{1023}),
                    sexp(al_sym("or"), al_sym("rem_lo32"), al_sym("sticky"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("rnd"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("!="), al_sym("stk"), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mant"), int64_t{1}), int64_t{0})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("mant"), sexp(al_sym("+"), al_sym("mant"), int64_t{1})),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("mant"), int64_t{53}), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("mant"), sexp(al_sym("shr"), al_sym("mant"), int64_t{1})),
                        sexp(al_sym("set!"), al_sym("exp"), sexp(al_sym("+"), al_sym("exp"), int64_t{1}))
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("bexp"), al_sym("i64"), sexp(al_sym("+"), al_sym("exp"), int64_t{1023})),
                  sexp(
                    al_sym("fbits"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("bexp"), int64_t{2047}),
                      int64_t{9218868437227405312LL},
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("shl"), al_sym("bexp"), int64_t{52}),
                        sexp(al_sym("and"), al_sym("mant"), int64_t{4503599627370495LL})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("sign"), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("fbits"),
                    sexp(al_sym("xor"), al_sym("fbits"), int64_t{-9223372036854775807LL-1})
                  )
                ),
                sexp(al_sym("ret"), sexp(al_sym("bits->f64"), al_sym("fbits")))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64p",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                int64_t{0}
              ),
              int64_t{248}
            ),
            int64_t{216}
          ),
          sexp(al_sym("ret"), sexp(al_sym("true"))),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_sqrt",
      sexp(sexp(al_sym("a"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("fa"), al_sym("f64"), sexp(al_sym("call"), "rt_f64_unbox", al_sym("a")))),
        sexp(al_sym("tailcall"), "rt_f64_box", sexp(al_sym("fsqrt"), al_sym("fa")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_floor",
      sexp(sexp(al_sym("a"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("fa"), al_sym("f64"), sexp(al_sym("call"), "rt_f64_unbox", al_sym("a")))),
        sexp(al_sym("tailcall"), "rt_f64_box", sexp(al_sym("ffloor"), al_sym("fa")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_ceil",
      sexp(sexp(al_sym("a"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("fa"), al_sym("f64"), sexp(al_sym("call"), "rt_f64_unbox", al_sym("a")))),
        sexp(al_sym("tailcall"), "rt_f64_box", sexp(al_sym("fceil"), al_sym("fa")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_trunc",
      sexp(sexp(al_sym("a"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("fa"), al_sym("f64"), sexp(al_sym("call"), "rt_f64_unbox", al_sym("a")))),
        sexp(al_sym("tailcall"), "rt_f64_box", sexp(al_sym("ftrunc"), al_sym("fa")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_to_int",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("f"), al_sym("f64"), sexp(al_sym("call"), "rt_f64_unbox", al_sym("x"))),
          sexp(al_sym("bits"), al_sym("i64"), sexp(al_sym("f64->bits"), al_sym("f"))),
          sexp(
            al_sym("abs_bits"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("bits"), int64_t{9223372036854775807LL})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), al_sym("abs_bits"), int64_t{4890909195324358656LL}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("bits"), int64_t{-4332462841530417152LL}),
              sexp(al_sym("tailcall"), "rt_i64_to_val", int64_t{-9223372036854775807LL-1})
            ),
            sexp(al_sym("call-void"), "rt_err_f64_int"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("tailcall"), "rt_i64_to_val", sexp(al_sym("f64->i64"), al_sym("f")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_f64_pow10",
      sexp(sexp(al_sym("e"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<="), al_sym("e"), int64_t{22}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("loadx"),
            al_sym("f64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_f64_pow10"))
            ),
            al_sym("e"),
            int64_t{8},
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("res"),
            al_sym("f64"),
            sexp(al_sym("bits->f64"), int64_t{4607182418800017408LL})
          ),
          sexp(
            al_sym("cur"),
            al_sym("f64"),
            sexp(al_sym("bits->f64"), int64_t{4621819117588971520LL})
          ),
          sexp(al_sym("n"), al_sym("i64"), al_sym("e"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("n"), int64_t{1}), int64_t{0}),
            sexp(al_sym("set!"), al_sym("res"), sexp(al_sym("fmul"), al_sym("res"), al_sym("cur")))
          ),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("shr"), al_sym("n"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("fmul"), al_sym("cur"), al_sym("cur")))
          )
        ),
        sexp(al_sym("ret"), al_sym("res"))
      )
    )
  );
}

/// Wave 1 numeric routines rt_b_f64 through rt_w1n_ryu_shorten (part 2 of 10 of xa-air-rt-w1n-flt-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_flt_part_2() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_f64",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(
            al_sym("tailcall"),
            "rt_f64_box",
            sexp(al_sym("i64->f64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                    int64_t{0}
                  ),
                  int64_t{248}
                ),
                int64_t{216}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_err_not_num"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(al_sym("ret"), al_sym("x"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("f"), al_sym("f64"), sexp(al_sym("call"), "rt_w1d_big_to_f64", al_sym("x")))),
            sexp(al_sym("tailcall"), "rt_f64_box", al_sym("f"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_f64_parse_str", al_sym("x"))
        ),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_f64_from_i64_u",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->f64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
          sexp(al_sym("tailcall"), "rt_w1d_big_to_f64", al_sym("x"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{216}
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("load"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                int64_t{8}
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(al_sym("bits->f64"), int64_t{0}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_i64",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(
            al_sym("tailcall"),
            "rt_f64_box",
            sexp(al_sym("i64->f64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("f"), al_sym("f64"), sexp(al_sym("call"), "rt_w1d_big_to_f64", al_sym("x")))),
            sexp(al_sym("tailcall"), "rt_f64_box", al_sym("f"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                    int64_t{0}
                  ),
                  int64_t{248}
                ),
                int64_t{216}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_err_not_num"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(al_sym("ret"), al_sym("x"))
          )
        ),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ryu_ent_mv",
      sexp(sexp(al_sym("q"), al_sym("i64")), sexp(al_sym("is_inv"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<"), al_sym("q"), int64_t{64}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("base"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("is_inv"), int64_t{0}),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1n_ryu_hot_pos")),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1n_ryu_hot_inv"))
              )
            ),
            sexp(
              al_sym("p"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shl"), al_sym("q"), int64_t{4}))
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0}),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{8})
          )
        )
      ),
      sexp(al_sym("tailcall"), "rt_w1n_ryu_ent_cold", al_sym("q"), al_sym("is_inv"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_ryu_ent_cold",
      sexp(sexp(al_sym("q"), al_sym("i64")), sexp(al_sym("is_inv"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("rem"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("blo"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("bhi"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("delta"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("corr"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("is_inv"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("bsp_a"),
                al_sym("i64"),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_ryu_bsp"))
              ),
              sexp(al_sym("bsp_p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("bsp_a"))),
              sexp(
                al_sym("bi"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("q"), int64_t{2521}), int64_t{16})
              ),
              sexp(al_sym("bq"), al_sym("i64"), sexp(al_sym("*"), al_sym("bi"), int64_t{26}))
            ),
            sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("q"), al_sym("bq"))),
            sexp(
              al_sym("set!"),
              al_sym("blo"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                al_sym("bsp_p"),
                sexp(al_sym("*"), al_sym("bi"), int64_t{16})
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("bhi"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                al_sym("bsp_p"),
                sexp(al_sym("+"), sexp(al_sym("*"), al_sym("bi"), int64_t{16}), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rem"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("blo"), al_sym("bhi"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("delta"),
              sexp(
                al_sym("-"),
                sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("q"), int64_t{1217359}), int64_t{19}),
                sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("bq"), int64_t{1217359}), int64_t{19})
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("csp_a"),
                  al_sym("i64"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_ryu_csp"))
                ),
                sexp(
                  al_sym("cw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("csp_a")),
                    sexp(al_sym("*"), sexp(al_sym("shr"), al_sym("q"), int64_t{5}), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("sh"),
                  al_sym("i64"),
                  sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("q"), int64_t{31}), int64_t{1})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("corr"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("cw"), al_sym("sh")), int64_t{3})
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("binv_a"),
                al_sym("i64"),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_ryu_binv"))
              ),
              sexp(al_sym("binv_p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("binv_a"))),
              sexp(
                al_sym("bi"),
                al_sym("i64"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("*"), sexp(al_sym("+"), al_sym("q"), int64_t{25}), int64_t{2521}),
                  int64_t{16}
                )
              ),
              sexp(al_sym("bq"), al_sym("i64"), sexp(al_sym("*"), al_sym("bi"), int64_t{26}))
            ),
            sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("bq"), al_sym("q"))),
            sexp(
              al_sym("set!"),
              al_sym("blo"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                al_sym("binv_p"),
                sexp(al_sym("*"), al_sym("bi"), int64_t{16})
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("bhi"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                al_sym("binv_p"),
                sexp(al_sym("+"), sexp(al_sym("*"), al_sym("bi"), int64_t{16}), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rem"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("blo"), al_sym("bhi"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("delta"),
              sexp(
                al_sym("-"),
                sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("bq"), int64_t{1217359}), int64_t{19}),
                sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("q"), int64_t{1217359}), int64_t{19})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("blo"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("bhi"), sexp(al_sym("-"), al_sym("bhi"), int64_t{1}))
            ),
            sexp(al_sym("set!"), al_sym("blo"), sexp(al_sym("-"), al_sym("blo"), int64_t{1})),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("cinv_a"),
                  al_sym("i64"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_ryu_cinv"))
                ),
                sexp(
                  al_sym("cw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cinv_a")),
                    sexp(al_sym("*"), sexp(al_sym("shr"), al_sym("q"), int64_t{5}), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("sh"),
                  al_sym("i64"),
                  sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("q"), int64_t{31}), int64_t{1})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("corr"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("cw"), al_sym("sh")), int64_t{3}),
                  int64_t{1}
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("p5_p"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_ryu_p5")))
            ),
            sexp(
              al_sym("p5"),
              al_sym("i64"),
              sexp(
                al_sym("loadx"),
                al_sym("i64"),
                al_sym("p5_p"),
                al_sym("rem"),
                int64_t{8},
                int64_t{0}
              )
            ),
            sexp(al_sym("p0_lo"), al_sym("i64"), sexp(al_sym("*"), al_sym("blo"), al_sym("p5"))),
            sexp(al_sym("p0_hi"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("blo"), al_sym("p5"))),
            sexp(al_sym("p1_lo"), al_sym("i64"), sexp(al_sym("*"), al_sym("bhi"), al_sym("p5"))),
            sexp(al_sym("p1_hi"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("bhi"), al_sym("p5"))),
            sexp(al_sym("mid"), al_sym("i64"), sexp(al_sym("+"), al_sym("p0_hi"), al_sym("p1_lo"))),
            sexp(
              al_sym("carry"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("mid"), al_sym("p0_hi")),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(al_sym("top"), al_sym("i64"), sexp(al_sym("+"), al_sym("p1_hi"), al_sym("carry"))),
            sexp(al_sym("sh_inv"), al_sym("i64"), sexp(al_sym("-"), int64_t{64}, al_sym("delta"))),
            sexp(
              al_sym("r_lo"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                sexp(al_sym("shr"), al_sym("p0_lo"), al_sym("delta")),
                sexp(al_sym("shl"), al_sym("mid"), al_sym("sh_inv"))
              )
            ),
            sexp(
              al_sym("r_hi"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                sexp(al_sym("shr"), al_sym("mid"), al_sym("delta")),
                sexp(al_sym("shl"), al_sym("top"), al_sym("sh_inv"))
              )
            ),
            sexp(al_sym("f_lo"), al_sym("i64"), sexp(al_sym("+"), al_sym("r_lo"), al_sym("corr"))),
            sexp(
              al_sym("f_hi"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                al_sym("r_hi"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), al_sym("f_lo"), al_sym("r_lo")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("f_lo"), al_sym("f_hi"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_ryu_shorten",
      sexp(
        sexp(al_sym("vr"), al_sym("i64")),
        sexp(al_sym("vp"), al_sym("i64")),
        sexp(al_sym("vm"), al_sym("i64")),
        sexp(al_sym("jf"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("jf"), int64_t{3072}), int64_t{0}),
        sexp(
          al_sym("tailcall"),
          "rt_ryu_shorten_slow",
          al_sym("vr"),
          al_sym("vp"),
          al_sym("vm"),
          al_sym("jf"),
          al_sym("buf")
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("qvp0"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("umulh"), al_sym("vp"), int64_t{-3689348814741910323LL}),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("qvm0"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("umulh"), al_sym("vm"), int64_t{-3689348814741910323LL}),
              int64_t{3}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("qvp0"), al_sym("qvm0")),
          sexp(
            al_sym("tailcall"),
            "rt_ryu_emit_digits",
            sexp(
              al_sym("+"),
              al_sym("vr"),
              sexp(
                al_sym("select"),
                sexp(al_sym("=="), al_sym("vr"), al_sym("vm")),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(al_sym("sar"), al_sym("jf"), int64_t{16}),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("jf"), int64_t{8}), int64_t{1}),
            al_sym("buf")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("qvp1"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("umulh"), al_sym("qvp0"), int64_t{-3689348814741910323LL}),
                int64_t{3}
              )
            ),
            sexp(
              al_sym("qvm1"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("umulh"), al_sym("qvm0"), int64_t{-3689348814741910323LL}),
                int64_t{3}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("qvp1"), al_sym("qvm1")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("qvr0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("umulh"), al_sym("vr"), int64_t{-3689348814741910323LL}),
                    int64_t{3}
                  )
                ),
                sexp(
                  al_sym("ru0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("select"),
                    sexp(
                      al_sym("u>="),
                      sexp(al_sym("-"), al_sym("vr"), sexp(al_sym("*"), al_sym("qvr0"), int64_t{10})),
                      int64_t{5}
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_ryu_emit_digits",
                sexp(
                  al_sym("+"),
                  al_sym("qvr0"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("=="), al_sym("qvr0"), al_sym("qvm0")),
                    int64_t{1},
                    al_sym("ru0")
                  )
                ),
                sexp(al_sym("+"), sexp(al_sym("sar"), al_sym("jf"), int64_t{16}), int64_t{1}),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("jf"), int64_t{8}), int64_t{1}),
                al_sym("buf")
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("qvp2"),
                al_sym("i64"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("umulh"), al_sym("qvp1"), int64_t{-3689348814741910323LL}),
                  int64_t{3}
                )
              ),
              sexp(
                al_sym("qvm2"),
                al_sym("i64"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("umulh"), al_sym("qvm1"), int64_t{-3689348814741910323LL}),
                  int64_t{3}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<="), al_sym("qvp2"), al_sym("qvm2")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("qvr1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("shr"),
                      sexp(
                        al_sym("umulh"),
                        sexp(al_sym("shr"), al_sym("vr"), int64_t{2}),
                        int64_t{2951479051793528259LL}
                      ),
                      int64_t{2}
                    )
                  ),
                  sexp(
                    al_sym("ru1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("select"),
                      sexp(
                        al_sym("u>="),
                        sexp(al_sym("-"), al_sym("vr"), sexp(al_sym("*"), al_sym("qvr1"), int64_t{100})),
                        int64_t{50}
                      ),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_ryu_emit_digits",
                  sexp(
                    al_sym("+"),
                    al_sym("qvr1"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("=="), al_sym("qvr1"), al_sym("qvm1")),
                      int64_t{1},
                      al_sym("ru1")
                    )
                  ),
                  sexp(al_sym("+"), sexp(al_sym("sar"), al_sym("jf"), int64_t{16}), int64_t{2}),
                  sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("jf"), int64_t{8}), int64_t{1}),
                  al_sym("buf")
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1n_ryu_shorten_long",
              al_sym("vr"),
              al_sym("qvp2"),
              al_sym("qvm2"),
              sexp(al_sym("+"), sexp(al_sym("and"), al_sym("jf"), int64_t{-16}), int64_t{196608}),
              al_sym("buf")
            )
          )
        )
      )
    )
  );
}

/// Wave 1 numeric routines rt_w1n_ryu_shorten_long through rt_ryu_shorten_slow (part 3 of 10 of xa-air-rt-w1n-flt-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_flt_part_3() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1n_ryu_shorten_long",
      sexp(
        sexp(al_sym("vr_in"), al_sym("i64")),
        sexp(al_sym("vp_in"), al_sym("i64")),
        sexp(al_sym("vm_in"), al_sym("i64")),
        sexp(al_sym("jf_in"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("vp"), al_sym("i64"), al_sym("vp_in")),
          sexp(al_sym("vm"), al_sym("i64"), al_sym("vm_in")),
          sexp(al_sym("jf"), al_sym("i64"), al_sym("jf_in"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("qvp"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("umulh"), al_sym("vp"), int64_t{-6067343680855748867LL}),
                int64_t{26}
              )
            ),
            sexp(
              al_sym("qvm"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("umulh"), al_sym("vm"), int64_t{-6067343680855748867LL}),
                int64_t{26}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("qvp"), al_sym("qvm")),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("vp"), al_sym("qvp")),
              sexp(al_sym("set!"), al_sym("vm"), al_sym("qvm")),
              sexp(al_sym("set!"), al_sym("jf"), sexp(al_sym("+"), al_sym("jf"), int64_t{524296}))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("qvp"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("umulh"), al_sym("vp"), int64_t{3777893186295716171LL}),
                int64_t{11}
              )
            ),
            sexp(
              al_sym("qvm"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("umulh"), al_sym("vm"), int64_t{3777893186295716171LL}),
                int64_t{11}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("qvp"), al_sym("qvm")),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("vp"), al_sym("qvp")),
              sexp(al_sym("set!"), al_sym("vm"), al_sym("qvm")),
              sexp(al_sym("set!"), al_sym("jf"), sexp(al_sym("+"), al_sym("jf"), int64_t{262148}))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("qvp"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("umulh"),
                  sexp(al_sym("shr"), al_sym("vp"), int64_t{2}),
                  int64_t{2951479051793528259LL}
                ),
                int64_t{2}
              )
            ),
            sexp(
              al_sym("qvm"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("umulh"),
                  sexp(al_sym("shr"), al_sym("vm"), int64_t{2}),
                  int64_t{2951479051793528259LL}
                ),
                int64_t{2}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("qvp"), al_sym("qvm")),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("vp"), al_sym("qvp")),
              sexp(al_sym("set!"), al_sym("vm"), al_sym("qvm")),
              sexp(al_sym("set!"), al_sym("jf"), sexp(al_sym("+"), al_sym("jf"), int64_t{131074}))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("qvp"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("umulh"), al_sym("vp"), int64_t{-3689348814741910323LL}),
                int64_t{3}
              )
            ),
            sexp(
              al_sym("qvm"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("umulh"), al_sym("vm"), int64_t{-3689348814741910323LL}),
                int64_t{3}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("qvp"), al_sym("qvm")),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("vp"), al_sym("qvp")),
              sexp(al_sym("set!"), al_sym("vm"), al_sym("qvm")),
              sexp(al_sym("set!"), al_sym("jf"), sexp(al_sym("+"), al_sym("jf"), int64_t{65537}))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("vr"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("umulh"),
                  sexp(al_sym("shr"), al_sym("vr_in"), int64_t{3}),
                  int64_t{2361183241434822607LL}
                ),
                int64_t{4}
              )
            ),
            sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("and"), al_sym("jf"), int64_t{15}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rem"), int64_t{8}), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("vr"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("umulh"), al_sym("vr"), int64_t{-6067343680855748867LL}),
                int64_t{26}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rem"), int64_t{4}), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("vr"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("umulh"), al_sym("vr"), int64_t{3777893186295716171LL}),
                int64_t{11}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rem"), int64_t{2}), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("vr"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("umulh"),
                  sexp(al_sym("shr"), al_sym("vr"), int64_t{2}),
                  int64_t{2951479051793528259LL}
                ),
                int64_t{2}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rem"), int64_t{1}), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("vr"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("umulh"), al_sym("vr"), int64_t{-3689348814741910323LL}),
                int64_t{3}
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("p10"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_ryu_pow10_u64"))
                  ),
                  sexp(al_sym("+"), al_sym("rem"), int64_t{3}),
                  int64_t{8},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("ru"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(
                    al_sym("u>="),
                    sexp(al_sym("-"), al_sym("vr_in"), sexp(al_sym("*"), al_sym("vr"), al_sym("p10"))),
                    sexp(al_sym("shr"), al_sym("p10"), int64_t{1})
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_ryu_emit_digits",
              sexp(
                al_sym("+"),
                al_sym("vr"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("=="), al_sym("vr"), al_sym("vm")),
                  int64_t{1},
                  al_sym("ru")
                )
              ),
              sexp(al_sym("sar"), al_sym("jf"), int64_t{16}),
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("jf"), int64_t{8}), int64_t{1}),
              al_sym("buf")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ryu_shorten_slow",
      sexp(
        sexp(al_sym("vr_in"), al_sym("i64")),
        sexp(al_sym("vp_in"), al_sym("i64")),
        sexp(al_sym("vm_in"), al_sym("i64")),
        sexp(al_sym("jf"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("vr"), al_sym("i64"), al_sym("vr_in")),
          sexp(al_sym("vp"), al_sym("i64"), al_sym("vp_in")),
          sexp(al_sym("vm"), al_sym("i64"), al_sym("vm_in")),
          sexp(
            al_sym("even"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("jf"), int64_t{9}), int64_t{1})
          ),
          sexp(
            al_sym("vr_tz"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("jf"), int64_t{10}), int64_t{1})
          ),
          sexp(
            al_sym("vm_tz"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("jf"), int64_t{11}), int64_t{1})
          ),
          sexp(al_sym("removed"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("last_rem"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("m10"), al_sym("i64"), int64_t{-3689348814741910323LL})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("qvp"),
                al_sym("i64"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("umulh"), al_sym("vp"), int64_t{-6067343680855748867LL}),
                  int64_t{26}
                )
              ),
              sexp(
                al_sym("qvm"),
                al_sym("i64"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("umulh"), al_sym("vm"), int64_t{-6067343680855748867LL}),
                  int64_t{26}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<="), al_sym("qvp"), al_sym("qvm")),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("qvr"),
                  al_sym("i64"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("umulh"), al_sym("vr"), int64_t{-6067343680855748867LL}),
                    int64_t{26}
                  )
                ),
                sexp(
                  al_sym("rvr"),
                  al_sym("i64"),
                  sexp(al_sym("-"), al_sym("vr"), sexp(al_sym("*"), al_sym("qvr"), int64_t{100000000}))
                ),
                sexp(
                  al_sym("top"),
                  al_sym("i64"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("rvr"), int64_t{112589991}), int64_t{50})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("vm_tz"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("=="), al_sym("vm"), sexp(al_sym("*"), al_sym("qvm"), int64_t{100000000})),
                  al_sym("vm_tz"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("vr_tz"),
                sexp(
                  al_sym("select"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("last_rem"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("rvr"), sexp(al_sym("*"), al_sym("top"), int64_t{10000000}))
                  ),
                  al_sym("vr_tz"),
                  int64_t{0}
                )
              ),
              sexp(al_sym("set!"), al_sym("last_rem"), al_sym("top")),
              sexp(al_sym("set!"), al_sym("vr"), al_sym("qvr")),
              sexp(al_sym("set!"), al_sym("vp"), al_sym("qvp")),
              sexp(al_sym("set!"), al_sym("vm"), al_sym("qvm")),
              sexp(
                al_sym("set!"),
                al_sym("removed"),
                sexp(al_sym("+"), al_sym("removed"), int64_t{8})
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("qvp4"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("umulh"), al_sym("vp"), int64_t{3777893186295716171LL}),
                int64_t{11}
              )
            ),
            sexp(
              al_sym("qvm4"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("umulh"), al_sym("vm"), int64_t{3777893186295716171LL}),
                int64_t{11}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("qvp4"), al_sym("qvm4")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("qvr4"),
                  al_sym("i64"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("umulh"), al_sym("vr"), int64_t{3777893186295716171LL}),
                    int64_t{11}
                  )
                ),
                sexp(
                  al_sym("rvr4"),
                  al_sym("i64"),
                  sexp(al_sym("-"), al_sym("vr"), sexp(al_sym("*"), al_sym("qvr4"), int64_t{10000}))
                ),
                sexp(
                  al_sym("top4"),
                  al_sym("i64"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("rvr4"), int64_t{67109}), int64_t{26})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("vm_tz"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("=="), al_sym("vm"), sexp(al_sym("*"), al_sym("qvm4"), int64_t{10000})),
                  al_sym("vm_tz"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("vr_tz"),
                sexp(
                  al_sym("select"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("last_rem"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("rvr4"), sexp(al_sym("*"), al_sym("top4"), int64_t{1000}))
                  ),
                  al_sym("vr_tz"),
                  int64_t{0}
                )
              ),
              sexp(al_sym("set!"), al_sym("last_rem"), al_sym("top4")),
              sexp(al_sym("set!"), al_sym("vr"), al_sym("qvr4")),
              sexp(al_sym("set!"), al_sym("vp"), al_sym("qvp4")),
              sexp(al_sym("set!"), al_sym("vm"), al_sym("qvm4")),
              sexp(
                al_sym("set!"),
                al_sym("removed"),
                sexp(al_sym("+"), al_sym("removed"), int64_t{4})
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("qvp"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("umulh"), al_sym("vp"), al_sym("m10")), int64_t{3})
              ),
              sexp(
                al_sym("qvm"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("umulh"), al_sym("vm"), al_sym("m10")), int64_t{3})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<="), al_sym("qvp"), al_sym("qvm")),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("vm_rem"),
                  al_sym("i64"),
                  sexp(al_sym("-"), al_sym("vm"), sexp(al_sym("*"), al_sym("qvm"), int64_t{10}))
                ),
                sexp(
                  al_sym("qvr"),
                  al_sym("i64"),
                  sexp(al_sym("shr"), sexp(al_sym("umulh"), al_sym("vr"), al_sym("m10")), int64_t{3})
                ),
                sexp(
                  al_sym("vr_rem"),
                  al_sym("i64"),
                  sexp(al_sym("-"), al_sym("vr"), sexp(al_sym("*"), al_sym("qvr"), int64_t{10}))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("vm_tz"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("=="), al_sym("vm_rem"), int64_t{0}),
                  al_sym("vm_tz"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("vr_tz"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("=="), al_sym("last_rem"), int64_t{0}),
                  al_sym("vr_tz"),
                  int64_t{0}
                )
              ),
              sexp(al_sym("set!"), al_sym("last_rem"), al_sym("vr_rem")),
              sexp(al_sym("set!"), al_sym("vr"), al_sym("qvr")),
              sexp(al_sym("set!"), al_sym("vp"), al_sym("qvp")),
              sexp(al_sym("set!"), al_sym("vm"), al_sym("qvm")),
              sexp(
                al_sym("set!"),
                al_sym("removed"),
                sexp(al_sym("+"), al_sym("removed"), int64_t{1})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("vm_tz"), int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), int64_t{1}, int64_t{1}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("qvm"),
                  al_sym("i64"),
                  sexp(al_sym("shr"), sexp(al_sym("umulh"), al_sym("vm"), al_sym("m10")), int64_t{3})
                ),
                sexp(
                  al_sym("vm_rem"),
                  al_sym("i64"),
                  sexp(al_sym("-"), al_sym("vm"), sexp(al_sym("*"), al_sym("qvm"), int64_t{10}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("vm_rem"), int64_t{0}),
                sexp(al_sym("break"))
              ),
              sexp(
                al_sym("set!"),
                al_sym("vr_tz"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("=="), al_sym("last_rem"), int64_t{0}),
                  al_sym("vr_tz"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("qvr"),
                    al_sym("i64"),
                    sexp(al_sym("shr"), sexp(al_sym("umulh"), al_sym("vr"), al_sym("m10")), int64_t{3})
                  ),
                  sexp(
                    al_sym("vr_rem"),
                    al_sym("i64"),
                    sexp(al_sym("-"), al_sym("vr"), sexp(al_sym("*"), al_sym("qvr"), int64_t{10}))
                  ),
                  sexp(
                    al_sym("qvp"),
                    al_sym("i64"),
                    sexp(al_sym("shr"), sexp(al_sym("umulh"), al_sym("vp"), al_sym("m10")), int64_t{3})
                  )
                ),
                sexp(al_sym("set!"), al_sym("last_rem"), al_sym("vr_rem")),
                sexp(al_sym("set!"), al_sym("vr"), al_sym("qvr")),
                sexp(al_sym("set!"), al_sym("vp"), al_sym("qvp")),
                sexp(al_sym("set!"), al_sym("vm"), al_sym("qvm")),
                sexp(
                  al_sym("set!"),
                  al_sym("removed"),
                  sexp(al_sym("+"), al_sym("removed"), int64_t{1})
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("vr_tz"), int64_t{0}),
            sexp(al_sym("=="), al_sym("last_rem"), int64_t{5}),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("vr"), int64_t{1}), int64_t{0})
          ),
          sexp(al_sym("set!"), al_sym("last_rem"), int64_t{4})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("vr"), al_sym("vm")),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("even"), int64_t{0}),
                sexp(al_sym("=="), al_sym("vm_tz"), int64_t{0})
              )
            ),
            sexp(al_sym("u>="), al_sym("last_rem"), int64_t{5})
          ),
          sexp(al_sym("set!"), al_sym("vr"), sexp(al_sym("+"), al_sym("vr"), int64_t{1}))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_ryu_emit_digits",
          al_sym("vr"),
          sexp(al_sym("+"), sexp(al_sym("sar"), al_sym("jf"), int64_t{16}), al_sym("removed")),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("jf"), int64_t{8}), int64_t{1}),
          al_sym("buf")
        )
      )
    )
  );
}

/// Wave 1 numeric routines rt_f64_to_str_raw through rt_el_core (part 4 of 10 of xa-air-rt-w1n-flt-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_flt_part_4() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_f64_to_str_raw",
      sexp(sexp(al_sym("f"), al_sym("f64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("bits"), al_sym("i64"), sexp(al_sym("f64->bits"), al_sym("f"))),
          sexp(al_sym("sign"), al_sym("i64"), sexp(al_sym("shr"), al_sym("bits"), int64_t{63})),
          sexp(
            al_sym("abs_bits"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("bits"), int64_t{9223372036854775807LL})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("u>="),
            sexp(al_sym("-"), al_sym("abs_bits"), int64_t{1}),
            int64_t{9218868437227405311LL}
          ),
          sexp(al_sym("tailcall"), "rt_w1n_f64_str_special", al_sym("abs_bits"), al_sym("sign"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("chk"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{48}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u>="), al_sym("chk"), al_sym("cur")),
              sexp(al_sym("u<="), al_sym("chk"), sexp(al_sym("hl-get")))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("len"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_ryu_format",
                    al_sym("abs_bits"),
                    al_sym("sign"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
                  )
                ),
                sexp(
                  al_sym("totb"),
                  al_sym("i64"),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("len"), int64_t{24}), int64_t{-8})
                ),
                sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))
              ),
              sexp(al_sym("hp-set"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb"))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("pp"),
                int64_t{0},
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{16})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("len")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("pp"),
                sexp(al_sym("+"), int64_t{16}, al_sym("len")),
                int64_t{0}
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
              )
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1n_f64_str_slow", al_sym("abs_bits"), al_sym("sign"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_f64_str_special",
      sexp(sexp(al_sym("abs_bits"), al_sym("i64")), sexp(al_sym("sign"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("abs_bits"), int64_t{9218868437227405312LL}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_nan"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("abs_bits"), int64_t{9218868437227405312LL}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("sign"), int64_t{0}),
            sexp(al_sym("data"), "rt_d_neg_inf"),
            sexp(al_sym("data"), "rt_d_inf")
          )
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("sign"), int64_t{0}),
          sexp(al_sym("data"), "rt_d_neg_zero"),
          sexp(al_sym("data"), "rt_d_pos_zero")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_f64_str_slow",
      sexp(sexp(al_sym("abs_bits"), al_sym("i64")), sexp(al_sym("sign"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("buf"),
            al_sym("ptr"),
            sexp(al_sym("ptr+"), sexp(al_sym("alloca"), int64_t{48}), int64_t{8})
          ),
          sexp(al_sym("buf_i"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("buf"))),
          sexp(
            al_sym("len"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ryu_format", al_sym("abs_bits"), al_sym("sign"), al_sym("buf"))
          ),
          sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("len"))),
          sexp(al_sym("src"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("buf_i")))
        ),
        sexp(
          al_sym("memcpy"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{14})
          ),
          al_sym("src"),
          al_sym("len")
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_to_str",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("p"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0}),
                  int64_t{248}
                ),
                int64_t{216}
              ),
              sexp(
                al_sym("tailcall"),
                "rt_f64_to_str_raw",
                sexp(al_sym("load"), al_sym("f64"), al_sym("p"), int64_t{8})
              )
            ),
            sexp(al_sym("tailcall"), "rt_w1n_fmt_bad")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(
            al_sym("tailcall"),
            "rt_f64_to_str_raw",
            sexp(al_sym("i64->f64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
          sexp(al_sym("tailcall"), "rt_w1n_f64_str_big", al_sym("x"))
        ),
        sexp(al_sym("tailcall"), "rt_w1n_fmt_bad")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_f64_str_big",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("tailcall"),
        "rt_f64_to_str_raw",
        sexp(al_sym("call"), "rt_f64_unbox", al_sym("x"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_el_core",
      sexp(sexp(al_sym("w0"), al_sym("i64")), sexp(al_sym("q"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), sexp(al_sym("+"), al_sym("q"), int64_t{63}), int64_t{127}),
        sexp(al_sym("tailcall"), "rt_w1n_el_core_cold", al_sym("w0"), al_sym("q"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("lz"), al_sym("i64"), sexp(al_sym("clz"), al_sym("w0"))),
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("shl"), al_sym("w0"), al_sym("lz"))),
          sexp(al_sym("exp2_base"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("elo"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("ehi"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("q"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("k"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("q"), int64_t{1217359}), int64_t{19}),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("ep"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1n_ryu_hot_pos")),
                    sexp(al_sym("shl"), al_sym("q"), int64_t{4})
                  )
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("exp2_base"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("+"), al_sym("k"), al_sym("q")), al_sym("lz")),
                int64_t{10}
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("elo"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
            ),
            sexp(
              al_sym("set!"),
              al_sym("ehi"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ae"), al_sym("i64"), sexp(al_sym("-"), int64_t{0}, al_sym("q"))),
              sexp(
                al_sym("k"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("ae"), int64_t{1217359}), int64_t{19}),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("ep"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1n_ryu_hot_inv")),
                    sexp(al_sym("shl"), al_sym("ae"), int64_t{4})
                  )
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("exp2_base"),
              sexp(
                al_sym("-"),
                sexp(al_sym("-"), sexp(al_sym("-"), int64_t{11}, al_sym("lz")), al_sym("ae")),
                al_sym("k")
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("elo"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
            ),
            sexp(
              al_sym("set!"),
              al_sym("ehi"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("hi_w"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                sexp(al_sym("shl"), al_sym("ehi"), int64_t{3}),
                sexp(al_sym("shr"), al_sym("elo"), int64_t{61})
              )
            ),
            sexp(al_sym("lo_w"), al_sym("i64"), sexp(al_sym("shl"), al_sym("elo"), int64_t{3})),
            sexp(al_sym("p0_hi"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("w"), al_sym("lo_w"))),
            sexp(al_sym("p1_lo"), al_sym("i64"), sexp(al_sym("*"), al_sym("w"), al_sym("hi_w"))),
            sexp(al_sym("p1_hi"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("w"), al_sym("hi_w"))),
            sexp(
              al_sym("mid_sum"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("p1_lo"), al_sym("p0_hi"))
            ),
            sexp(
              al_sym("carry"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("mid_sum"), al_sym("p1_lo")),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("upper"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("p1_hi"), al_sym("carry"))
            ),
            sexp(
              al_sym("u_low9"),
              al_sym("i64"),
              sexp(al_sym("and"), al_sym("upper"), int64_t{511})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("u_low9"), int64_t{511}),
              sexp(al_sym("u>="), al_sym("mid_sum"), int64_t{-16})
            ),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("u_low9"), int64_t{0}),
              sexp(al_sym("u<"), al_sym("mid_sum"), int64_t{16})
            ),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("msb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("upper"), int64_t{63})),
              sexp(
                al_sym("bexp"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("exp2_base"), al_sym("msb")), int64_t{1075})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("bexp"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("mant"),
                  al_sym("i64"),
                  sexp(al_sym("shr"), al_sym("upper"), sexp(al_sym("+"), int64_t{9}, al_sym("msb")))
                ),
                sexp(al_sym("half_bit"), al_sym("i64"), sexp(al_sym("and"), al_sym("mant"), int64_t{1}))
              ),
              sexp(
                al_sym("set!"),
                al_sym("mant"),
                sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("mant"), al_sym("half_bit")), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("mant"), int64_t{53}), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("mant"), sexp(al_sym("shr"), al_sym("mant"), int64_t{1})),
                  sexp(al_sym("set!"), al_sym("bexp"), sexp(al_sym("+"), al_sym("bexp"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("bexp"), int64_t{2047}),
                sexp(al_sym("ret"), int64_t{9218868437227405312LL})
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shl"), al_sym("bexp"), int64_t{52}),
                  sexp(al_sym("and"), al_sym("mant"), int64_t{4503599627370495LL})
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Wave 1 numeric routines rt_el_scan through rt_big_pow (part 5 of 10 of xa-air-rt-w1n-flt-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_flt_part_5() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_el_scan",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("os"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os")), int64_t{8})
          ),
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os"), int64_t{16}))
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("neg"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("i"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("c"), int64_t{32}),
                sexp(al_sym("=="), al_sym("c"), int64_t{10}),
                sexp(al_sym("=="), al_sym("c"), int64_t{9}),
                sexp(al_sym("=="), al_sym("c"), int64_t{13})
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
              sexp(al_sym("break"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("i"), al_sym("slen")),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("c0"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("i"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("c0"), int64_t{45}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("neg"), int64_t{1}),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("c0"), int64_t{43}),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("w"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("nd"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("exp_adj"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("trunc_f"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("d"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("i"))
                    ),
                    int64_t{48}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("d"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("d"), int64_t{9})
                ),
                sexp(al_sym("break"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("nd"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("d"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("nd"), int64_t{19}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("w"),
                      sexp(al_sym("+"), sexp(al_sym("*"), al_sym("w"), int64_t{10}), al_sym("d"))
                    ),
                    sexp(al_sym("set!"), al_sym("nd"), sexp(al_sym("+"), al_sym("nd"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("exp_adj"),
                      sexp(al_sym("+"), al_sym("exp_adj"), int64_t{1})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("d"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("trunc_f"), int64_t{1})
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("i"))
                ),
                int64_t{46}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("d"),
                      al_sym("i64"),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("i"))
                        ),
                        int64_t{48}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("<"), al_sym("d"), int64_t{0}),
                      sexp(al_sym(">"), al_sym("d"), int64_t{9})
                    ),
                    sexp(al_sym("break"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("!="), al_sym("nd"), int64_t{0}),
                      sexp(al_sym("!="), al_sym("d"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("nd"), int64_t{19}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("set!"),
                          al_sym("w"),
                          sexp(al_sym("+"), sexp(al_sym("*"), al_sym("w"), int64_t{10}), al_sym("d"))
                        ),
                        sexp(al_sym("set!"), al_sym("nd"), sexp(al_sym("+"), al_sym("nd"), int64_t{1})),
                        sexp(
                          al_sym("set!"),
                          al_sym("exp_adj"),
                          sexp(al_sym("-"), al_sym("exp_adj"), int64_t{1})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("d"), int64_t{0}),
                        sexp(al_sym("set!"), al_sym("trunc_f"), int64_t{1})
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("exp_adj"),
                      sexp(al_sym("-"), al_sym("exp_adj"), int64_t{1})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("e_val"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1n_scan_dec_exp",
                  sexp(al_sym("+"), al_sym("os"), int64_t{16}),
                  al_sym("slen"),
                  al_sym("i")
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("q"), al_sym("i64"), sexp(al_sym("+"), al_sym("exp_adj"), al_sym("e_val")))),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("w"), int64_t{0}),
                sexp(al_sym("ret"), int64_t{-1})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("q"), int64_t{308}),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                    sexp(al_sym("xor"), int64_t{9218868437227405312LL}, int64_t{-9223372036854775807LL-1}),
                    int64_t{9218868437227405312LL}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("q"), int64_t{-342}),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                    int64_t{-9223372036854775807LL-1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("res"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_el_core", al_sym("w"), al_sym("q"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("res"), int64_t{-1}),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("trunc_f"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("res2"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_el_core",
                          sexp(al_sym("+"), al_sym("w"), int64_t{1}),
                          al_sym("q")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("res"), al_sym("res2")),
                      sexp(al_sym("ret"), int64_t{-1})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("res"),
                    sexp(al_sym("xor"), al_sym("res"), int64_t{-9223372036854775807LL-1})
                  )
                ),
                sexp(al_sym("ret"), al_sym("res"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_big_bitlen",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("v"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(al_sym("ret"), sexp(al_sym("-"), int64_t{64}, sexp(al_sym("clz"), al_sym("v"))))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{6})),
            sexp(
              al_sym("nl"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("obj")),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("lp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("obj"), int64_t{24}))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("nl"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("top"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      al_sym("lp"),
                      sexp(al_sym("*"), sexp(al_sym("-"), al_sym("nl"), int64_t{1}), int64_t{4})
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("top"), int64_t{0}),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("nl"), int64_t{1}), int64_t{5}),
                    sexp(al_sym("-"), int64_t{64}, sexp(al_sym("clz"), al_sym("top")))
                  )
                ),
                sexp(al_sym("set!"), al_sym("nl"), sexp(al_sym("-"), al_sym("nl"), int64_t{1}))
              )
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_big_shl",
      sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("shift"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<="), al_sym("shift"), int64_t{0}),
          sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("x")), int64_t{0})
        ),
        sexp(al_sym("ret"), al_sym("x"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("bx"), al_sym("val"), sexp(al_sym("call"), "rt_to_big", al_sym("x"))),
          sexp(
            al_sym("ob0"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bx")), int64_t{6})
          ),
          sexp(
            al_sym("nx"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ob0")),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("sx"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ob0")), int64_t{8})
          ),
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("shr"), al_sym("shift"), int64_t{5})),
          sexp(al_sym("bs"), al_sym("i64"), sexp(al_sym("and"), al_sym("shift"), int64_t{31})),
          sexp(
            al_sym("out_n"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("nx"), sexp(al_sym("+"), al_sym("ws"), int64_t{1}))
          ),
          sexp(
            al_sym("out"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_alloc_big", al_sym("out_n"), al_sym("sx"))
          ),
          sexp(
            al_sym("lx"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bx")), int64_t{6}),
                int64_t{24}
              )
            )
          ),
          sexp(
            al_sym("lo"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{6}),
                int64_t{24}
              )
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("carry"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("bs"), int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<"), al_sym("i"), al_sym("nx")),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("lo"),
              sexp(al_sym("*"), sexp(al_sym("+"), al_sym("i"), al_sym("ws")), int64_t{4}),
              sexp(
                al_sym("load"),
                al_sym("i32"),
                al_sym("lx"),
                sexp(al_sym("*"), al_sym("i"), int64_t{4})
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("while"),
              sexp(al_sym("u<"), al_sym("i"), al_sym("nx")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("v"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        al_sym("lx"),
                        sexp(al_sym("*"), al_sym("i"), int64_t{4})
                      )
                    )
                  ),
                  sexp(
                    al_sym("nv"),
                    al_sym("i64"),
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("v"), al_sym("bs")), al_sym("carry"))
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  al_sym("lo"),
                  sexp(al_sym("*"), sexp(al_sym("+"), al_sym("i"), al_sym("ws")), int64_t{4}),
                  sexp(al_sym("trunc"), al_sym("i32"), al_sym("nv"))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("carry"),
                  sexp(al_sym("shr"), al_sym("v"), sexp(al_sym("-"), int64_t{32}, al_sym("bs")))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("lo"),
              sexp(al_sym("*"), sexp(al_sym("+"), al_sym("nx"), al_sym("ws")), int64_t{4}),
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("carry"))
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_big_norm", al_sym("out"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_big_pow",
      sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("exp"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("acc"), al_sym("val"), sexp(al_sym("i64->val"), int64_t{8})),
          sexp(
            al_sym("b"),
            al_sym("val"),
            sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("base"), int64_t{3}))
          ),
          sexp(al_sym("n"), al_sym("i64"), al_sym("exp"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("n"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_w1n_sb_charge", int64_t{1}),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("n"), int64_t{1}), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(al_sym("call"), "rt_mul2", al_sym("acc"), al_sym("b"))
            )
          ),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("shr"), al_sym("n"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("b"),
              sexp(al_sym("call"), "rt_mul2", al_sym("b"), al_sym("b"))
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("acc"))
      )
    )
  );
}

/// Wave 1 numeric routines rt_f64_ldexp and rt_w1n_el_core_cold (part 6 of 10 of xa-air-rt-w1n-flt-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_flt_part_6() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1n_el_core_cold",
      sexp(sexp(al_sym("w0"), al_sym("i64")), sexp(al_sym("q"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("lz"), al_sym("i64"), sexp(al_sym("clz"), al_sym("w0"))),
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("shl"), al_sym("w0"), al_sym("lz"))),
          sexp(al_sym("exp2_base"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("elo"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("ehi"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("q"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("k"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("q"), int64_t{1217359}), int64_t{19}),
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("exp2_base"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("+"), al_sym("k"), al_sym("q")), al_sym("lz")),
                int64_t{10}
              )
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("rlo"), al_sym("i64")), sexp(al_sym("rhi"), al_sym("i64"))),
              sexp(al_sym("call"), "rt_w1n_ryu_ent_cold", al_sym("q"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("elo"), al_sym("rlo")),
              sexp(al_sym("set!"), al_sym("ehi"), al_sym("rhi"))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ae"), al_sym("i64"), sexp(al_sym("-"), int64_t{0}, al_sym("q"))),
              sexp(
                al_sym("k"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("ae"), int64_t{1217359}), int64_t{19}),
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("exp2_base"),
              sexp(
                al_sym("-"),
                sexp(al_sym("-"), sexp(al_sym("-"), int64_t{11}, al_sym("lz")), al_sym("ae")),
                al_sym("k")
              )
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("rlo"), al_sym("i64")), sexp(al_sym("rhi"), al_sym("i64"))),
              sexp(al_sym("call"), "rt_w1n_ryu_ent_cold", al_sym("ae"), int64_t{1}),
              sexp(al_sym("set!"), al_sym("elo"), al_sym("rlo")),
              sexp(al_sym("set!"), al_sym("ehi"), al_sym("rhi"))
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("hi_w"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                sexp(al_sym("shl"), al_sym("ehi"), int64_t{3}),
                sexp(al_sym("shr"), al_sym("elo"), int64_t{61})
              )
            ),
            sexp(al_sym("lo_w"), al_sym("i64"), sexp(al_sym("shl"), al_sym("elo"), int64_t{3})),
            sexp(al_sym("p0_hi"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("w"), al_sym("lo_w"))),
            sexp(al_sym("p1_lo"), al_sym("i64"), sexp(al_sym("*"), al_sym("w"), al_sym("hi_w"))),
            sexp(al_sym("p1_hi"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("w"), al_sym("hi_w"))),
            sexp(
              al_sym("mid_sum"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("p1_lo"), al_sym("p0_hi"))
            ),
            sexp(
              al_sym("carry"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("mid_sum"), al_sym("p1_lo")),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("upper"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("p1_hi"), al_sym("carry"))
            ),
            sexp(
              al_sym("u_low9"),
              al_sym("i64"),
              sexp(al_sym("and"), al_sym("upper"), int64_t{511})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("u_low9"), int64_t{511}),
              sexp(al_sym("u>="), al_sym("mid_sum"), int64_t{-16})
            ),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("u_low9"), int64_t{0}),
              sexp(al_sym("u<"), al_sym("mid_sum"), int64_t{16})
            ),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("msb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("upper"), int64_t{63})),
              sexp(
                al_sym("bexp"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("exp2_base"), al_sym("msb")), int64_t{1075})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("bexp"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("mant"),
                  al_sym("i64"),
                  sexp(al_sym("shr"), al_sym("upper"), sexp(al_sym("+"), int64_t{9}, al_sym("msb")))
                ),
                sexp(al_sym("half_bit"), al_sym("i64"), sexp(al_sym("and"), al_sym("mant"), int64_t{1}))
              ),
              sexp(
                al_sym("set!"),
                al_sym("mant"),
                sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("mant"), al_sym("half_bit")), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("mant"), int64_t{53}), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("mant"), sexp(al_sym("shr"), al_sym("mant"), int64_t{1})),
                  sexp(al_sym("set!"), al_sym("bexp"), sexp(al_sym("+"), al_sym("bexp"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("bexp"), int64_t{2047}),
                sexp(al_sym("ret"), int64_t{9218868437227405312LL})
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shl"), al_sym("bexp"), int64_t{52}),
                  sexp(al_sym("and"), al_sym("mant"), int64_t{4503599627370495LL})
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_f64_ldexp",
      sexp(sexp(al_sym("x_in"), al_sym("f64")), sexp(al_sym("k_in"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("x"), al_sym("f64"), al_sym("x_in")),
          sexp(al_sym("k"), al_sym("i64"), al_sym("k_in")),
          sexp(
            al_sym("two64"),
            al_sym("f64"),
            sexp(al_sym("bits->f64"), int64_t{4895412794951729152LL})
          ),
          sexp(
            al_sym("two"),
            al_sym("f64"),
            sexp(al_sym("bits->f64"), int64_t{4611686018427387904LL})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">="), al_sym("k"), int64_t{64}),
          sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("fdiv"), al_sym("x"), al_sym("two64"))),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{64}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">="), al_sym("k"), int64_t{1}),
          sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("fdiv"), al_sym("x"), al_sym("two"))),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), al_sym("k"), int64_t{-64}),
          sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("fmul"), al_sym("x"), al_sym("two64"))),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{64}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), al_sym("k"), int64_t{-1}),
          sexp(al_sym("set!"), al_sym("x"), sexp(al_sym("fmul"), al_sym("x"), al_sym("two"))),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("x"))
      )
    )
  );
}

/// Wave 1 numeric routines rt_f64_parse_exact (part 7 of 10 of xa-air-rt-w1n-flt-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_flt_part_7() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_f64_parse_exact",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("os0"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os0")), int64_t{8})
          ),
          sexp(
            al_sym("sp0"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os0"), int64_t{16}))
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("neg"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp0"), al_sym("i"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("c"), int64_t{32}),
                sexp(al_sym("=="), al_sym("c"), int64_t{10}),
                sexp(al_sym("=="), al_sym("c"), int64_t{9}),
                sexp(al_sym("=="), al_sym("c"), int64_t{13})
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
              sexp(al_sym("break"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c0"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp0"), al_sym("i"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("c0"), int64_t{45}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("neg"), int64_t{1}),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("c0"), int64_t{43}),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("sig"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("frac_len"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("saw_nz"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("saw_digit"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("sticky_800"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("j"), al_sym("i64"), al_sym("i"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("j"), al_sym("slen")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("d"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("sp0"), al_sym("j"))
                    ),
                    int64_t{48}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("d"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("d"), int64_t{9})
                ),
                sexp(al_sym("break"))
              ),
              sexp(al_sym("set!"), al_sym("saw_digit"), int64_t{1}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("saw_nz"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("d"), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("saw_nz"), int64_t{1}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("sig"), int64_t{800}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("d"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("sticky_800"), int64_t{1})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("sig"), sexp(al_sym("+"), al_sym("sig"), int64_t{1}))
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("<"), al_sym("j"), al_sym("slen")),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp0"), al_sym("j"))
                ),
                int64_t{46}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("j"), al_sym("slen")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("d"),
                      al_sym("i64"),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("sp0"), al_sym("j"))
                        ),
                        int64_t{48}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("<"), al_sym("d"), int64_t{0}),
                      sexp(al_sym(">"), al_sym("d"), int64_t{9})
                    ),
                    sexp(al_sym("break"))
                  ),
                  sexp(al_sym("set!"), al_sym("saw_digit"), int64_t{1}),
                  sexp(
                    al_sym("set!"),
                    al_sym("frac_len"),
                    sexp(al_sym("+"), al_sym("frac_len"), int64_t{1})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("!="), al_sym("saw_nz"), int64_t{0}),
                      sexp(al_sym("!="), al_sym("d"), int64_t{0})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("saw_nz"), int64_t{1}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">="), al_sym("sig"), int64_t{800}),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("d"), int64_t{0}),
                          sexp(al_sym("set!"), al_sym("sticky_800"), int64_t{1})
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("sig"), sexp(al_sym("+"), al_sym("sig"), int64_t{1}))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("e_val"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1n_scan_dec_exp",
                  sexp(al_sym("+"), al_sym("os0"), int64_t{16}),
                  al_sym("slen"),
                  al_sym("j")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("saw_nz"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("z_neg"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                        sexp(al_sym("!="), al_sym("saw_digit"), int64_t{0})
                      ),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_f64_box",
                  sexp(
                    al_sym("bits->f64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("z_neg"), int64_t{0}),
                      int64_t{-9223372036854775807LL-1},
                      int64_t{0}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("keep_sig"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("sig"), int64_t{800}),
                    int64_t{801},
                    al_sym("sig")
                  )
                ),
                sexp(al_sym("e"), al_sym("i64"), sexp(al_sym("-"), al_sym("e_val"), al_sym("frac_len"))),
                sexp(
                  al_sym("e_adj"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("sig"), int64_t{800}),
                    sexp(al_sym("+"), al_sym("e"), sexp(al_sym("-"), al_sym("sig"), int64_t{801})),
                    al_sym("e")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym(">="),
                  sexp(al_sym("+"), sexp(al_sym("-"), al_sym("keep_sig"), int64_t{1}), al_sym("e_adj")),
                  int64_t{309}
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_f64_box",
                  sexp(
                    al_sym("bits->f64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                      sexp(al_sym("xor"), int64_t{9218868437227405312LL}, int64_t{-9223372036854775807LL-1}),
                      int64_t{9218868437227405312LL}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("<="),
                  sexp(al_sym("+"), al_sym("keep_sig"), al_sym("e_adj")),
                  int64_t{-326}
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_f64_box",
                  sexp(
                    al_sym("bits->f64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                      int64_t{-9223372036854775807LL-1},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("digbuf"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_str_alloc", al_sym("keep_sig"))
                  ),
                  sexp(
                    al_sym("sp"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
                        int64_t{16}
                      )
                    )
                  ),
                  sexp(
                    al_sym("dp"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("digbuf")), int64_t{2}),
                        int64_t{16}
                      )
                    )
                  ),
                  sexp(al_sym("k"), al_sym("i64"), al_sym("i")),
                  sexp(al_sym("wp"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("nz2"), al_sym("i64"), int64_t{0}),
                  sexp(
                    al_sym("max_fill"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("sig"), int64_t{800}),
                      int64_t{800},
                      al_sym("sig")
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("<"), al_sym("k"), al_sym("slen")),
                    sexp(al_sym("<"), al_sym("wp"), al_sym("max_fill"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("d"),
                        al_sym("i64"),
                        sexp(
                          al_sym("-"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("k"))
                          ),
                          int64_t{48}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("<"), al_sym("d"), int64_t{0}),
                        sexp(al_sym(">"), al_sym("d"), int64_t{9})
                      ),
                      sexp(al_sym("break"))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("!="), al_sym("nz2"), int64_t{0}),
                        sexp(al_sym("!="), al_sym("d"), int64_t{0})
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("nz2"), int64_t{1}),
                        sexp(
                          al_sym("store"),
                          al_sym("i8"),
                          al_sym("dp"),
                          al_sym("wp"),
                          sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("+"), al_sym("d"), int64_t{48}))
                        ),
                        sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("+"), al_sym("wp"), int64_t{1}))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("<"), al_sym("k"), al_sym("slen")),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("k"))
                      ),
                      int64_t{46}
                    ),
                    sexp(al_sym("<"), al_sym("wp"), al_sym("max_fill"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1})),
                    sexp(
                      al_sym("while"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("<"), al_sym("k"), al_sym("slen")),
                        sexp(al_sym("<"), al_sym("wp"), al_sym("max_fill"))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("d"),
                            al_sym("i64"),
                            sexp(
                              al_sym("-"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("k"))
                              ),
                              int64_t{48}
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("<"), al_sym("d"), int64_t{0}),
                            sexp(al_sym(">"), al_sym("d"), int64_t{9})
                          ),
                          sexp(al_sym("break"))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("!="), al_sym("nz2"), int64_t{0}),
                            sexp(al_sym("!="), al_sym("d"), int64_t{0})
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("set!"), al_sym("nz2"), int64_t{1}),
                            sexp(
                              al_sym("store"),
                              al_sym("i8"),
                              al_sym("dp"),
                              al_sym("wp"),
                              sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("+"), al_sym("d"), int64_t{48}))
                            ),
                            sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("+"), al_sym("wp"), int64_t{1}))
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("sig"), int64_t{800}),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("dp"),
                    int64_t{800},
                    sexp(
                      al_sym("trunc"),
                      al_sym("i8"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("sticky_800"), int64_t{0}),
                        int64_t{49},
                        int64_t{48}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("dval"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_b_string_to_number", al_sym("digbuf"))
                    ),
                    sexp(al_sym("num"), al_sym("val"), al_sym("dval")),
                    sexp(al_sym("den"), al_sym("val"), sexp(al_sym("i64->val"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("e_adj"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("p10"),
                          al_sym("val"),
                          sexp(al_sym("call"), "rt_big_pow", int64_t{10}, al_sym("e_adj"))
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("num"),
                        sexp(al_sym("call"), "rt_mul2", al_sym("dval"), al_sym("p10"))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("den"),
                      sexp(
                        al_sym("call"),
                        "rt_big_pow",
                        int64_t{10},
                        sexp(al_sym("-"), int64_t{0}, al_sym("e_adj"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("bl_n"),
                        al_sym("i64"),
                        sexp(al_sym("call"), "rt_big_bitlen", al_sym("num"))
                      ),
                      sexp(
                        al_sym("bl_d"),
                        al_sym("i64"),
                        sexp(al_sym("call"), "rt_big_bitlen", al_sym("den"))
                      ),
                      sexp(
                        al_sym("k0"),
                        al_sym("i64"),
                        sexp(al_sym("-"), int64_t{52}, sexp(al_sym("-"), al_sym("bl_n"), al_sym("bl_d")))
                      ),
                      sexp(al_sym("nn"), al_sym("val"), al_sym("num")),
                      sexp(al_sym("dd"), al_sym("val"), al_sym("den"))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("k0"), int64_t{0}),
                      sexp(
                        al_sym("set!"),
                        al_sym("nn"),
                        sexp(al_sym("call"), "rt_big_shl", al_sym("num"), al_sym("k0"))
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("dd"),
                        sexp(
                          al_sym("call"),
                          "rt_big_shl",
                          al_sym("den"),
                          sexp(al_sym("-"), int64_t{0}, al_sym("k0"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("q0"),
                          al_sym("val"),
                          sexp(al_sym("call"), "rt_div2", al_sym("nn"), al_sym("dd"))
                        ),
                        sexp(
                          al_sym("k1"),
                          al_sym("i64"),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("<"),
                              sexp(
                                al_sym("call"),
                                "rt_cmp",
                                al_sym("q0"),
                                sexp(al_sym("i64->val"), sexp(al_sym("shl"), int64_t{4503599627370496LL}, int64_t{3}))
                              ),
                              int64_t{0}
                            ),
                            sexp(al_sym("+"), al_sym("k0"), int64_t{1}),
                            al_sym("k0")
                          )
                        ),
                        sexp(
                          al_sym("kf"),
                          al_sym("i64"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym(">"), al_sym("k1"), int64_t{1074}),
                            int64_t{1074},
                            al_sym("k1")
                          )
                        ),
                        sexp(al_sym("nn2"), al_sym("val"), al_sym("num")),
                        sexp(al_sym("dd2"), al_sym("val"), al_sym("den"))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">="), al_sym("kf"), int64_t{0}),
                        sexp(
                          al_sym("set!"),
                          al_sym("nn2"),
                          sexp(al_sym("call"), "rt_big_shl", al_sym("num"), al_sym("kf"))
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("dd2"),
                          sexp(
                            al_sym("call"),
                            "rt_big_shl",
                            al_sym("den"),
                            sexp(al_sym("-"), int64_t{0}, al_sym("kf"))
                          )
                        )
                      ),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("q"),
                            al_sym("val"),
                            sexp(al_sym("call"), "rt_div2", al_sym("nn2"), al_sym("dd2"))
                          ),
                          sexp(
                            al_sym("rem"),
                            al_sym("val"),
                            sexp(al_sym("call"), "rt_mod2", al_sym("nn2"), al_sym("dd2"))
                          ),
                          sexp(
                            al_sym("r2"),
                            al_sym("val"),
                            sexp(al_sym("call"), "rt_mul2", al_sym("rem"), sexp(al_sym("i64->val"), int64_t{16}))
                          ),
                          sexp(
                            al_sym("c"),
                            al_sym("i64"),
                            sexp(al_sym("call"), "rt_cmp", al_sym("r2"), al_sym("dd2"))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym(">"), al_sym("c"), int64_t{0}),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("=="), al_sym("c"), int64_t{0}),
                              sexp(
                                al_sym("!="),
                                sexp(al_sym("and"), sexp(al_sym("call"), "rt_val_to_i64", al_sym("q")), int64_t{1}),
                                int64_t{0}
                              )
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("q"),
                            sexp(al_sym("call"), "rt_add2", al_sym("q"), sexp(al_sym("i64->val"), int64_t{8}))
                          )
                        ),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(al_sym("qi"), al_sym("i64"), sexp(al_sym("call"), "rt_val_to_i64", al_sym("q"))),
                            sexp(
                              al_sym("bl_q"),
                              al_sym("i64"),
                              sexp(al_sym("-"), int64_t{64}, sexp(al_sym("clz"), al_sym("qi")))
                            ),
                            sexp(
                              al_sym("res"),
                              al_sym("f64"),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym(">"), sexp(al_sym("-"), al_sym("bl_q"), al_sym("kf")), int64_t{1024}),
                                sexp(al_sym("bits->f64"), int64_t{9218868437227405312LL}),
                                sexp(
                                  al_sym("call"),
                                  "rt_f64_ldexp",
                                  sexp(al_sym("i64->f64"), al_sym("qi")),
                                  al_sym("kf")
                                )
                              )
                            ),
                            sexp(al_sym("rbits"), al_sym("i64"), sexp(al_sym("f64->bits"), al_sym("res")))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                            sexp(
                              al_sym("set!"),
                              al_sym("rbits"),
                              sexp(al_sym("xor"), al_sym("rbits"), int64_t{-9223372036854775807LL-1})
                            )
                          ),
                          sexp(al_sym("tailcall"), "rt_f64_box", sexp(al_sym("bits->f64"), al_sym("rbits")))
                        )
                      )
                    )
                  )
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Returns the optional e/E exponent step of rt_f64_parse_fast_raw, spliced into it: at most four exponent digits, else tailcall general.
// local
[[nodiscard]] AlVal xa_air_rt_w1n_parse_fast_exp_step() {
  return sexp(
    al_sym("if"),
    sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i8"), al_sym("p"), al_sym("i"))
          ),
          int64_t{32}
        ),
        int64_t{101}
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("e_neg"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("e_val"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("e_dig"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ce1"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("p"), al_sym("i"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ce1"), int64_t{45}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("e_neg"), int64_t{1}),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ce1"), int64_t{43}),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("d"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("p"), al_sym("i"))
                  ),
                  int64_t{48}
                )
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("u>="), al_sym("d"), int64_t{10}), sexp(al_sym("break"))),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("e_dig"), int64_t{4}),
              sexp(al_sym("tailcall"), "rt_w1n_f64_parse_general", al_sym("s"), al_sym("slen"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("e_val"),
              sexp(al_sym("+"), sexp(al_sym("*"), al_sym("e_val"), int64_t{10}), al_sym("d"))
            ),
            sexp(al_sym("set!"), al_sym("e_dig"), sexp(al_sym("+"), al_sym("e_dig"), int64_t{1})),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("e_dig"), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_w1n_f64_parse_general", al_sym("s"), al_sym("slen")),
          sexp(
            al_sym("set!"),
            al_sym("exp"),
            sexp(
              al_sym("+"),
              al_sym("exp"),
              sexp(
                al_sym("select"),
                sexp(al_sym("!="), al_sym("e_neg"), int64_t{0}),
                sexp(al_sym("-"), int64_t{0}, al_sym("e_val")),
                al_sym("e_val")
              )
            )
          )
        )
      )
    )
  );
}

/// Wave 1 numeric routines rt_f64_parse_fast_raw (part 8 of 10 of xa-air-rt-w1n-flt-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_flt_part_8() {
  return al_quasiquote(sexp(
    sexp(
      al_sym("routine"),
      "rt_f64_parse_fast_raw",
      sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("slen"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<="), al_sym("slen"), int64_t{0}),
          sexp(al_sym(">"), al_sym("slen"), int64_t{32})
        ),
        sexp(al_sym("tailcall"), "rt_w1n_f64_parse_general", al_sym("s"), al_sym("slen"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{14})
            )
          ),
          sexp(
            al_sym("first"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{0})
            )
          ),
          sexp(
            al_sym("is_d0"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("first"), int64_t{48}), int64_t{10}),
              int64_t{1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("is_d0"), int64_t{0}),
            sexp(al_sym("=="), al_sym("first"), int64_t{45}),
            sexp(al_sym("=="), al_sym("first"), int64_t{43})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("i"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("!="), al_sym("is_d0"), int64_t{0}),
                  int64_t{0},
                  int64_t{1}
                )
              ),
              sexp(al_sym("w"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("sig"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("saw_digit"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("exp"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("in_frac"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("d0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("p"), al_sym("i"))
                        ),
                        int64_t{48}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("u<"), al_sym("d0"), int64_t{10}),
                      sexp(al_sym("<"), sexp(al_sym("+"), al_sym("i"), int64_t{1}), al_sym("slen")),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            al_sym("p"),
                            sexp(al_sym("+"), al_sym("i"), int64_t{1})
                          )
                        ),
                        int64_t{46}
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("saw_digit"), int64_t{1}),
                      sexp(al_sym("set!"), al_sym("w"), al_sym("d0")),
                      sexp(
                        al_sym("set!"),
                        al_sym("sig"),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("!="), al_sym("d0"), int64_t{0}),
                          int64_t{1},
                          int64_t{0}
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{2})),
                      sexp(al_sym("set!"), al_sym("in_frac"), int64_t{1})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("while"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), al_sym("i"))
                            ),
                            int64_t{48}
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("saw_digit"), int64_t{1}),
                        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("slen")),
                          sexp(al_sym("<="), al_sym("sig"), int64_t{11})
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("v0"),
                              al_sym("i64"),
                              sexp(
                                al_sym("xor"),
                                sexp(al_sym("load"), al_sym("i64"), al_sym("p"), al_sym("i")),
                                int64_t{3472328296227680304LL}
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("!="),
                              sexp(
                                al_sym("and"),
                                sexp(
                                  al_sym("or"),
                                  al_sym("v0"),
                                  sexp(al_sym("+"), al_sym("v0"), int64_t{434041037028460038LL})
                                ),
                                int64_t{-1085102592571150096LL}
                              ),
                              int64_t{0}
                            ),
                            sexp(al_sym("break"))
                          ),
                          sexp(
                            al_sym("let*"),
                            sexp(
                              sexp(
                                al_sym("v1"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("and"),
                                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v0"), int64_t{2561}), int64_t{8}),
                                  int64_t{71777214294589695LL}
                                )
                              ),
                              sexp(
                                al_sym("v2"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("and"),
                                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v1"), int64_t{6553601}), int64_t{16}),
                                  int64_t{281470681808895LL}
                                )
                              ),
                              sexp(
                                al_sym("d8"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("shr"),
                                  sexp(al_sym("*"), al_sym("v2"), int64_t{42949672960001LL}),
                                  int64_t{32}
                                )
                              )
                            ),
                            sexp(al_sym("set!"), al_sym("saw_digit"), int64_t{1}),
                            sexp(
                              al_sym("set!"),
                              al_sym("w"),
                              sexp(al_sym("+"), sexp(al_sym("*"), al_sym("w"), int64_t{100000000}), al_sym("d8"))
                            ),
                            sexp(al_sym("set!"), al_sym("sig"), sexp(al_sym("+"), al_sym("sig"), int64_t{8})),
                            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
                          )
                        )
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("d"),
                              al_sym("i64"),
                              sexp(
                                al_sym("-"),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i8"), al_sym("p"), al_sym("i"))
                                ),
                                int64_t{48}
                              )
                            )
                          ),
                          sexp(al_sym("if"), sexp(al_sym("u>="), al_sym("d"), int64_t{10}), sexp(al_sym("break"))),
                          sexp(al_sym("set!"), al_sym("saw_digit"), int64_t{1}),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym(">="), al_sym("sig"), int64_t{19}),
                            sexp(al_sym("tailcall"), "rt_w1n_f64_parse_general", al_sym("s"), al_sym("slen"))
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("w"),
                            sexp(al_sym("+"), sexp(al_sym("*"), al_sym("w"), int64_t{10}), al_sym("d"))
                          ),
                          sexp(al_sym("set!"), al_sym("sig"), sexp(al_sym("+"), al_sym("sig"), int64_t{1})),
                          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), al_sym("i"))
                            ),
                            int64_t{46}
                          )
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                          sexp(al_sym("set!"), al_sym("in_frac"), int64_t{1})
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("in_frac"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("frac_start"), al_sym("i64"), al_sym("i"))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("sig"), int64_t{0}),
                      sexp(
                        al_sym("while"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), al_sym("i"))
                            ),
                            int64_t{48}
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("saw_digit"), int64_t{1}),
                        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("sig_rem"), al_sym("i64"), sexp(al_sym("-"), int64_t{19}, al_sym("sig")))),
                      sexp(
                        al_sym("while"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("slen")),
                          sexp(al_sym(">="), al_sym("sig_rem"), int64_t{8})
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("v0"),
                              al_sym("i64"),
                              sexp(
                                al_sym("xor"),
                                sexp(al_sym("load"), al_sym("i64"), al_sym("p"), al_sym("i")),
                                int64_t{3472328296227680304LL}
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("!="),
                              sexp(
                                al_sym("and"),
                                sexp(
                                  al_sym("or"),
                                  al_sym("v0"),
                                  sexp(al_sym("+"), al_sym("v0"), int64_t{434041037028460038LL})
                                ),
                                int64_t{-1085102592571150096LL}
                              ),
                              int64_t{0}
                            ),
                            sexp(al_sym("break"))
                          ),
                          sexp(
                            al_sym("let*"),
                            sexp(
                              sexp(
                                al_sym("v1"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("and"),
                                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v0"), int64_t{2561}), int64_t{8}),
                                  int64_t{71777214294589695LL}
                                )
                              ),
                              sexp(
                                al_sym("v2"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("and"),
                                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v1"), int64_t{6553601}), int64_t{16}),
                                  int64_t{281470681808895LL}
                                )
                              ),
                              sexp(
                                al_sym("d8"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("shr"),
                                  sexp(al_sym("*"), al_sym("v2"), int64_t{42949672960001LL}),
                                  int64_t{32}
                                )
                              )
                            ),
                            sexp(al_sym("set!"), al_sym("saw_digit"), int64_t{1}),
                            sexp(
                              al_sym("set!"),
                              al_sym("w"),
                              sexp(al_sym("+"), sexp(al_sym("*"), al_sym("w"), int64_t{100000000}), al_sym("d8"))
                            ),
                            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8})),
                            sexp(
                              al_sym("set!"),
                              al_sym("sig_rem"),
                              sexp(al_sym("-"), al_sym("sig_rem"), int64_t{8})
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{4}), al_sym("slen")),
                          sexp(al_sym(">="), al_sym("sig_rem"), int64_t{4})
                        ),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(
                              al_sym("ch4"),
                              al_sym("i64"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i32"), al_sym("p"), al_sym("i"))
                              )
                            ),
                            sexp(al_sym("mask4"), al_sym("i64"), int64_t{4042322160LL}),
                            sexp(al_sym("ascii4"), al_sym("i64"), int64_t{808464432})
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("=="),
                              sexp(
                                al_sym("or"),
                                sexp(
                                  al_sym("xor"),
                                  sexp(al_sym("and"), al_sym("ch4"), al_sym("mask4")),
                                  al_sym("ascii4")
                                ),
                                sexp(
                                  al_sym("xor"),
                                  sexp(
                                    al_sym("and"),
                                    sexp(al_sym("+"), al_sym("ch4"), int64_t{101058054}),
                                    al_sym("mask4")
                                  ),
                                  al_sym("ascii4")
                                )
                              ),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("let*"),
                              sexp(
                                sexp(
                                  al_sym("v0"),
                                  al_sym("i64"),
                                  sexp(al_sym("and"), al_sym("ch4"), int64_t{252645135})
                                ),
                                sexp(
                                  al_sym("v1"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("+"),
                                    sexp(al_sym("*"), sexp(al_sym("and"), al_sym("v0"), int64_t{16711935}), int64_t{10}),
                                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("v0"), int64_t{8}), int64_t{16711935})
                                  )
                                ),
                                sexp(
                                  al_sym("d4"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("+"),
                                    sexp(al_sym("*"), sexp(al_sym("and"), al_sym("v1"), int64_t{65535}), int64_t{100}),
                                    sexp(al_sym("shr"), al_sym("v1"), int64_t{16})
                                  )
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("saw_digit"), int64_t{1}),
                              sexp(
                                al_sym("set!"),
                                al_sym("w"),
                                sexp(al_sym("+"), sexp(al_sym("*"), al_sym("w"), int64_t{10000}), al_sym("d4"))
                              ),
                              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{4})),
                              sexp(
                                al_sym("set!"),
                                al_sym("sig_rem"),
                                sexp(al_sym("-"), al_sym("sig_rem"), int64_t{4})
                              )
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("d"),
                              al_sym("i64"),
                              sexp(
                                al_sym("-"),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i8"), al_sym("p"), al_sym("i"))
                                ),
                                int64_t{48}
                              )
                            )
                          ),
                          sexp(al_sym("if"), sexp(al_sym("u>="), al_sym("d"), int64_t{10}), sexp(al_sym("break"))),
                          sexp(al_sym("set!"), al_sym("saw_digit"), int64_t{1}),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("<="), al_sym("sig_rem"), int64_t{0}),
                            sexp(al_sym("tailcall"), "rt_w1n_f64_parse_general", al_sym("s"), al_sym("slen"))
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("w"),
                            sexp(al_sym("+"), sexp(al_sym("*"), al_sym("w"), int64_t{10}), al_sym("d"))
                          ),
                          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                          sexp(
                            al_sym("set!"),
                            al_sym("sig_rem"),
                            sexp(al_sym("-"), al_sym("sig_rem"), int64_t{1})
                          )
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("exp"),
                        sexp(al_sym("-"), al_sym("frac_start"), al_sym("i"))
                      )
                    )
                  )
                ),
                al_unquote(xa_air_rt_w1n_parse_fast_exp_step()),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("i"), al_sym("slen")),
                    sexp(al_sym("!="), al_sym("saw_digit"), int64_t{0})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("neg"),
                        al_sym("i64"),
                        sexp(
                          al_sym("select"),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{0})
                            ),
                            int64_t{45}
                          ),
                          int64_t{-9223372036854775807LL-1},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("w"), int64_t{0}),
                      sexp(al_sym("tailcall"), "rt_f64_box", sexp(al_sym("bits->f64"), al_sym("neg")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u<="), al_sym("w"), int64_t{9007199254740992LL}),
                        sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("exp"), int64_t{22}), int64_t{44})
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("f"), al_sym("f64"), sexp(al_sym("i64->f64"), al_sym("w")))),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">"), al_sym("exp"), int64_t{0}),
                          sexp(
                            al_sym("set!"),
                            al_sym("f"),
                            sexp(
                              al_sym("fmul"),
                              al_sym("f"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("f64"),
                                sexp(
                                  al_sym("i64->ptr"),
                                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_f64_pow10"))
                                ),
                                al_sym("exp"),
                                int64_t{8},
                                int64_t{0}
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("<"), al_sym("exp"), int64_t{0}),
                            sexp(
                              al_sym("set!"),
                              al_sym("f"),
                              sexp(
                                al_sym("fdiv"),
                                al_sym("f"),
                                sexp(
                                  al_sym("loadx"),
                                  al_sym("f64"),
                                  sexp(
                                    al_sym("i64->ptr"),
                                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_f64_pow10"))
                                  ),
                                  sexp(al_sym("-"), int64_t{0}, al_sym("exp")),
                                  int64_t{8},
                                  int64_t{0}
                                )
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("tailcall"),
                          "rt_f64_box",
                          sexp(
                            al_sym("bits->f64"),
                            sexp(al_sym("or"), sexp(al_sym("f64->bits"), al_sym("f")), al_sym("neg"))
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym(">="), al_sym("exp"), int64_t{-342}),
                        sexp(al_sym("<="), al_sym("exp"), int64_t{308})
                      ),
                      sexp(
                        al_sym("tailcall"),
                        "rt_w1n_f64_parse_el",
                        al_sym("s"),
                        al_sym("w"),
                        al_sym("exp"),
                        al_sym("neg")
                      )
                    )
                  )
                )
              )
            )
          )
        )
      ),
      sexp(al_sym("tailcall"), "rt_w1n_f64_parse_general", al_sym("s"), al_sym("slen"))
    )
  ));
}

/// Wave 1 numeric routines rt_w1n_f64_parse_general (part 9 of 10 of xa-air-rt-w1n-flt-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_flt_part_9() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1n_f64_parse_general",
      sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("slen"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{14})
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("neg"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("saw_digit"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("i"))
                )
              )
            ),
            sexp(al_sym("if"), sexp(al_sym(">"), al_sym("c"), int64_t{32}), sexp(al_sym("break"))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("c"), int64_t{32}),
                sexp(al_sym("=="), al_sym("c"), int64_t{10}),
                sexp(al_sym("=="), al_sym("c"), int64_t{9}),
                sexp(al_sym("=="), al_sym("c"), int64_t{13})
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
              sexp(al_sym("break"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("i"), al_sym("slen")),
          sexp(al_sym("tailcall"), "rt_f64_box", sexp(al_sym("bits->f64"), int64_t{0}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("c0"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("i"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("c0"), int64_t{45}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("neg"), int64_t{1}),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("c0"), int64_t{43}),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), sexp(al_sym("-"), al_sym("slen"), al_sym("i")), int64_t{3}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c0n"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("i"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("c0n"), int64_t{48}), int64_t{10}),
                sexp(al_sym("!="), al_sym("c0n"), int64_t{46})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("c1"), al_sym("i64"), sexp(al_sym("or"), al_sym("c0n"), int64_t{32})),
                  sexp(
                    al_sym("c2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          al_sym("sp"),
                          sexp(al_sym("+"), al_sym("i"), int64_t{1})
                        )
                      ),
                      int64_t{32}
                    )
                  ),
                  sexp(
                    al_sym("c3"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          al_sym("sp"),
                          sexp(al_sym("+"), al_sym("i"), int64_t{2})
                        )
                      ),
                      int64_t{32}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("c1"), int64_t{110}),
                    sexp(al_sym("=="), al_sym("c2"), int64_t{97}),
                    sexp(al_sym("=="), al_sym("c3"), int64_t{110})
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_f64_box",
                    sexp(al_sym("bits->f64"), int64_t{9221120237041090560LL})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("c1"), int64_t{105}),
                    sexp(al_sym("=="), al_sym("c2"), int64_t{110}),
                    sexp(al_sym("=="), al_sym("c3"), int64_t{102})
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_f64_box",
                    sexp(
                      al_sym("bits->f64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                        sexp(al_sym("xor"), int64_t{9218868437227405312LL}, int64_t{-9223372036854775807LL-1}),
                        int64_t{9218868437227405312LL}
                      )
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("mant"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("sig_cnt"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("dec_exp"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("trunc_f"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("sig_cnt"), int64_t{0}),
                sexp(al_sym("<="), al_sym("sig_cnt"), int64_t{11}),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("slen"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("v0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("i")),
                      int64_t{3472328296227680304LL}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("or"),
                        al_sym("v0"),
                        sexp(al_sym("+"), al_sym("v0"), int64_t{434041037028460038LL})
                      ),
                      int64_t{-1085102592571150096LL}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("v1"),
                        al_sym("i64"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v0"), int64_t{2561}), int64_t{8}),
                          int64_t{71777214294589695LL}
                        )
                      ),
                      sexp(
                        al_sym("v2"),
                        al_sym("i64"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v1"), int64_t{6553601}), int64_t{16}),
                          int64_t{281470681808895LL}
                        )
                      ),
                      sexp(
                        al_sym("d8"),
                        al_sym("i64"),
                        sexp(
                          al_sym("shr"),
                          sexp(al_sym("*"), al_sym("v2"), int64_t{42949672960001LL}),
                          int64_t{32}
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("mant"),
                      sexp(al_sym("+"), sexp(al_sym("*"), al_sym("mant"), int64_t{100000000}), al_sym("d8"))
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("sig_cnt"),
                      sexp(al_sym("+"), al_sym("sig_cnt"), int64_t{8})
                    ),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8})),
                    sexp(al_sym("continue"))
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("d"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("i"))
                    ),
                    int64_t{48}
                  )
                )
              ),
              sexp(al_sym("if"), sexp(al_sym("u>="), al_sym("d"), int64_t{10}), sexp(al_sym("break"))),
              sexp(al_sym("set!"), al_sym("saw_digit"), int64_t{1}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("sig_cnt"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("d"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("sig_cnt"), int64_t{19}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("mant"),
                      sexp(al_sym("+"), sexp(al_sym("*"), al_sym("mant"), int64_t{10}), al_sym("d"))
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("sig_cnt"),
                      sexp(al_sym("+"), al_sym("sig_cnt"), int64_t{1})
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("dec_exp"),
                      sexp(al_sym("+"), al_sym("dec_exp"), int64_t{1})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("d"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("trunc_f"), int64_t{1})
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("i"))
                ),
                int64_t{46}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">"), al_sym("sig_cnt"), int64_t{0}),
                    sexp(al_sym("<="), al_sym("sig_cnt"), int64_t{11}),
                    sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("slen"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("v0"),
                        al_sym("i64"),
                        sexp(
                          al_sym("xor"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("i")),
                          int64_t{3472328296227680304LL}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("or"),
                            al_sym("v0"),
                            sexp(al_sym("+"), al_sym("v0"), int64_t{434041037028460038LL})
                          ),
                          int64_t{-1085102592571150096LL}
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("v1"),
                            al_sym("i64"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v0"), int64_t{2561}), int64_t{8}),
                              int64_t{71777214294589695LL}
                            )
                          ),
                          sexp(
                            al_sym("v2"),
                            al_sym("i64"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("v1"), int64_t{6553601}), int64_t{16}),
                              int64_t{281470681808895LL}
                            )
                          ),
                          sexp(
                            al_sym("d8"),
                            al_sym("i64"),
                            sexp(
                              al_sym("shr"),
                              sexp(al_sym("*"), al_sym("v2"), int64_t{42949672960001LL}),
                              int64_t{32}
                            )
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("saw_digit"), int64_t{1}),
                        sexp(
                          al_sym("set!"),
                          al_sym("mant"),
                          sexp(al_sym("+"), sexp(al_sym("*"), al_sym("mant"), int64_t{100000000}), al_sym("d8"))
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("sig_cnt"),
                          sexp(al_sym("+"), al_sym("sig_cnt"), int64_t{8})
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("dec_exp"),
                          sexp(al_sym("-"), al_sym("dec_exp"), int64_t{8})
                        ),
                        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8})),
                        sexp(al_sym("continue"))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("d"),
                      al_sym("i64"),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("i"))
                        ),
                        int64_t{48}
                      )
                    )
                  ),
                  sexp(al_sym("if"), sexp(al_sym("u>="), al_sym("d"), int64_t{10}), sexp(al_sym("break"))),
                  sexp(al_sym("set!"), al_sym("saw_digit"), int64_t{1}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("!="), al_sym("sig_cnt"), int64_t{0}),
                      sexp(al_sym("!="), al_sym("d"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("sig_cnt"), int64_t{19}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("set!"),
                          al_sym("mant"),
                          sexp(al_sym("+"), sexp(al_sym("*"), al_sym("mant"), int64_t{10}), al_sym("d"))
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("sig_cnt"),
                          sexp(al_sym("+"), al_sym("sig_cnt"), int64_t{1})
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("dec_exp"),
                          sexp(al_sym("-"), al_sym("dec_exp"), int64_t{1})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("d"), int64_t{0}),
                        sexp(al_sym("set!"), al_sym("trunc_f"), int64_t{1})
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("dec_exp"),
                      sexp(al_sym("-"), al_sym("dec_exp"), int64_t{1})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ce"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("i"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("ce"), int64_t{101}),
                  sexp(al_sym("=="), al_sym("ce"), int64_t{69})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("e_neg"), al_sym("i64"), int64_t{0}),
                    sexp(al_sym("e_val"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("ce1"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("i"))
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("ce1"), int64_t{45}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("e_neg"), int64_t{1}),
                          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("ce1"), int64_t{43}),
                          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("d"),
                          al_sym("i64"),
                          sexp(
                            al_sym("-"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("i"))
                            ),
                            int64_t{48}
                          )
                        )
                      ),
                      sexp(al_sym("if"), sexp(al_sym("u>="), al_sym("d"), int64_t{10}), sexp(al_sym("break"))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<="), al_sym("e_val"), int64_t{100000000000000LL}),
                        sexp(
                          al_sym("set!"),
                          al_sym("e_val"),
                          sexp(al_sym("+"), sexp(al_sym("*"), al_sym("e_val"), int64_t{10}), al_sym("d"))
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("e_neg"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("e_val"), sexp(al_sym("-"), int64_t{0}, al_sym("e_val")))
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("dec_exp"),
                    sexp(al_sym("+"), al_sym("dec_exp"), al_sym("e_val"))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("mant"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("z_neg"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                      sexp(al_sym("!="), al_sym("saw_digit"), int64_t{0})
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_f64_box",
                sexp(
                  al_sym("bits->f64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("z_neg"), int64_t{0}),
                    int64_t{-9223372036854775807LL-1},
                    int64_t{0}
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("<="), al_sym("sig_cnt"), int64_t{15}),
              sexp(al_sym("<="), al_sym("dec_exp"), int64_t{22}),
              sexp(al_sym(">="), al_sym("dec_exp"), int64_t{-22})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("f"), al_sym("f64"), sexp(al_sym("i64->f64"), al_sym("mant")))),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("dec_exp"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("p"),
                      al_sym("f64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("f64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_f64_pow10"))
                        ),
                        al_sym("dec_exp"),
                        int64_t{8},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("f"), sexp(al_sym("fmul"), al_sym("f"), al_sym("p")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("dec_exp"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("p"),
                        al_sym("f64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("f64"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_f64_pow10"))
                          ),
                          sexp(al_sym("-"), int64_t{0}, al_sym("dec_exp")),
                          int64_t{8},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("f"), sexp(al_sym("fdiv"), al_sym("f"), al_sym("p")))
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("fb"), al_sym("i64"), sexp(al_sym("f64->bits"), al_sym("f")))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("fb"),
                    sexp(al_sym("xor"), al_sym("fb"), int64_t{-9223372036854775807LL-1})
                  )
                ),
                sexp(al_sym("tailcall"), "rt_f64_box", sexp(al_sym("bits->f64"), al_sym("fb")))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("dec_exp"), int64_t{308}),
            sexp(
              al_sym("tailcall"),
              "rt_f64_box",
              sexp(
                al_sym("bits->f64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                  sexp(al_sym("xor"), int64_t{9218868437227405312LL}, int64_t{-9223372036854775807LL-1}),
                  int64_t{9218868437227405312LL}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("dec_exp"), int64_t{-342}),
            sexp(
              al_sym("tailcall"),
              "rt_f64_box",
              sexp(
                al_sym("bits->f64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                  int64_t{-9223372036854775807LL-1},
                  int64_t{0}
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("res"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_el_core", al_sym("mant"), al_sym("dec_exp"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("res"), int64_t{-1}),
              sexp(al_sym("tailcall"), "rt_f64_parse_exact", al_sym("s"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("trunc_f"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("res2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_el_core",
                      sexp(al_sym("+"), al_sym("mant"), int64_t{1}),
                      al_sym("dec_exp")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("res"), al_sym("res2")),
                  sexp(al_sym("tailcall"), "rt_f64_parse_exact", al_sym("s"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("res"),
                sexp(al_sym("xor"), al_sym("res"), int64_t{-9223372036854775807LL-1})
              )
            ),
            sexp(al_sym("tailcall"), "rt_f64_box", sexp(al_sym("bits->f64"), al_sym("res")))
          )
        )
      )
    )
  );
}

/// Wave 1 numeric routines rt_w1n_f64_parse_sb through rt_vref_i64s (part 10 of 10 of xa-air-rt-w1n-flt-routines).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_flt_part_10() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1n_f64_parse_el",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("exp"), al_sym("i64")),
        sexp(al_sym("neg"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("res"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_el_core", al_sym("w"), al_sym("exp"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("res"), int64_t{-1}),
          sexp(al_sym("tailcall"), "rt_f64_parse_exact", al_sym("s"))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_f64_box",
          sexp(al_sym("bits->f64"), sexp(al_sym("or"), al_sym("res"), al_sym("neg")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_f64_parse_sb",
      sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("slen"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("call-void"),
        "rt_w1n_sb_charge",
        sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("slen"), int64_t{4}), int64_t{1})
      ),
      sexp(al_sym("tailcall"), "rt_f64_parse_fast_raw", al_sym("s"), al_sym("slen"))
    ),
    sexp(
      al_sym("routine"),
      "rt_f64_parse_str",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("s"))),
              int64_t{6}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_w1n_f64_parse_sb", al_sym("s"), al_sym("slen"))
        ),
        sexp(al_sym("tailcall"), "rt_f64_parse_fast_raw", al_sym("s"), al_sym("slen"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_vref_f64s",
      sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("idx"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_type"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("hdr"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{120}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_type"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{8}),
                  int64_t{3}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("i"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                sexp(al_sym(">="), al_sym("i"), al_sym("n"))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("i"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("f"),
                  al_sym("f64"),
                  sexp(
                    al_sym("load"),
                    al_sym("f64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5})),
                    sexp(al_sym("+"), int64_t{8}, sexp(al_sym("*"), al_sym("i"), int64_t{8}))
                  )
                )
              ),
              sexp(al_sym("tailcall"), "rt_f64_box", al_sym("f"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_vref_i64s",
      sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("idx"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_type"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("hdr"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{152}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_type"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{8}),
                  int64_t{3}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("i"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                sexp(al_sym(">="), al_sym("i"), al_sym("n"))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("i"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("v"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5})),
                    sexp(al_sym("+"), int64_t{8}, sexp(al_sym("*"), al_sym("i"), int64_t{8}))
                  )
                )
              ),
              sexp(al_sym("tailcall"), "rt_i64_to_val", al_sym("v"))
            )
          )
        )
      )
    )
  );
}

/// Wave 1 IEEE-754 bit casts, both pure: `f64->bits` returns the unsigned 64-bit pattern of an f64 exactly (a fixnum
/// below 2^60, else a two-limb BigInt) and `bits->f64` takes any exact integer in [0, 2^64 - 1] back to the f64 with that
/// pattern, so every pattern (signed zeros, subnormals, infinities, NaN payloads) round-trips bit for bit.
// local
[[nodiscard]] AlVal xa_air_rt_w1n_bits_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_f64_to_bits",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f64", al_sym("w")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                int64_t{0}
              ),
              int64_t{248}
            ),
            int64_t{216}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f64", al_sym("w")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("u"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("shr"), al_sym("u"), int64_t{60}), int64_t{0}),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("u"), int64_t{3}))
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_alloc_big2", int64_t{1}, al_sym("u"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bits_to_f64",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("w"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_w1n_err_bits_f64")
            ),
            sexp(
              al_sym("tailcall"),
              "rt_f64_box",
              sexp(al_sym("bits->f64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
          sexp(al_sym("tailcall"), "rt_w1n_bits_f64_big", al_sym("x"))
        ),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_bits_f64_big",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("obj"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{6})
          ),
          sexp(
            al_sym("sign"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
          ),
          sexp(
            al_sym("nl"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("obj")),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("lp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("obj"), int64_t{24}))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("nl"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  al_sym("lp"),
                  sexp(al_sym("*"), sexp(al_sym("-"), al_sym("nl"), int64_t{1}), int64_t{4})
                )
              ),
              int64_t{0}
            ),
            sexp(al_sym("break")),
            sexp(al_sym("set!"), al_sym("nl"), sexp(al_sym("-"), al_sym("nl"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("nl"), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_w1n_err_bits_f64")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("sign"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("nl"), int64_t{0}),
            sexp(al_sym("tailcall"), "rt_w1n_err_bits_f64")
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("lo"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("nl"), int64_t{1}),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("lp"), int64_t{0})
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("hi"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("nl"), int64_t{2}),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("lp"), int64_t{4})
                ),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_f64_box",
            sexp(
              al_sym("bits->f64"),
              sexp(al_sym("or"), al_sym("lo"), sexp(al_sym("shl"), al_sym("hi"), int64_t{32}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_err_bits_f64",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_bits_f64")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  );
}

/// Build the integer accumulator helpers for a single round-to-nearest-even FMA.
// local
[[nodiscard]] AlVal xa_air_rt_w1n_fmx_acc_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_fmx_src_word",
      sexp(
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("hi"), al_sym("i64")),
        sexp(al_sym("i"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("i"), int64_t{0}),
          al_sym("lo"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("i"), int64_t{1}),
            al_sym("hi"),
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fmx_align",
      sexp(
        sexp(al_sym("dst"), al_sym("ptr")),
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("hi"), al_sym("i64")),
        sexp(al_sym("shift"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("words"), al_sym("i64"), sexp(al_sym("sar"), al_sym("shift"), int64_t{6})),
          sexp(al_sym("bits"), al_sym("i64"), sexp(al_sym("and"), al_sym("shift"), int64_t{63})),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{3}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("-"), al_sym("i"), al_sym("words"))),
              sexp(
                al_sym("here"),
                al_sym("i64"),
                sexp(
                  al_sym("shl"),
                  sexp(al_sym("call"), "rt_fmx_src_word", al_sym("lo"), al_sym("hi"), al_sym("k")),
                  al_sym("bits")
                )
              ),
              sexp(
                al_sym("prev"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("bits"), int64_t{0}),
                  int64_t{0},
                  sexp(
                    al_sym("shr"),
                    sexp(
                      al_sym("call"),
                      "rt_fmx_src_word",
                      al_sym("lo"),
                      al_sym("hi"),
                      sexp(al_sym("-"), al_sym("k"), int64_t{1})
                    ),
                    sexp(al_sym("-"), int64_t{64}, al_sym("bits"))
                  )
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dst"),
              sexp(al_sym("shl"), al_sym("i"), int64_t{3}),
              sexp(al_sym("or"), al_sym("here"), al_sym("prev"))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("shift"), int64_t{0}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("d"), al_sym("i64"), sexp(al_sym("-"), int64_t{0}, al_sym("shift"))),
            sexp(
              al_sym("lost"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("d"), int64_t{128}),
                sexp(al_sym("or"), al_sym("lo"), al_sym("hi")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("d"), int64_t{64}),
                  sexp(
                    al_sym("or"),
                    al_sym("lo"),
                    sexp(al_sym("shl"), al_sym("hi"), sexp(al_sym("-"), int64_t{128}, al_sym("d")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("d"), int64_t{64}),
                    al_sym("lo"),
                    sexp(al_sym("shl"), al_sym("lo"), sexp(al_sym("-"), int64_t{64}, al_sym("d")))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("lost"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dst"),
              int64_t{0},
              sexp(
                al_sym("or"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("dst"), int64_t{0}),
                int64_t{1}
              )
            )
          )
        )
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_fmx_combine",
      sexp(
        sexp(al_sym("x"), al_sym("ptr")),
        sexp(al_sym("y"), al_sym("ptr")),
        sexp(al_sym("sub"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("carry"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{24}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("a"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("x"), al_sym("i"))
              ),
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("y"), al_sym("i"))
              ),
              sexp(
                al_sym("mid"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{0}),
                  sexp(al_sym("+"), al_sym("a"), al_sym("b")),
                  sexp(al_sym("-"), al_sym("a"), al_sym("b"))
                )
              ),
              sexp(
                al_sym("out"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{0}),
                  sexp(al_sym("+"), al_sym("mid"), al_sym("carry")),
                  sexp(al_sym("-"), al_sym("mid"), al_sym("carry"))
                )
              ),
              sexp(
                al_sym("wrap"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{0}),
                  sexp(
                    al_sym("select"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("u<"), al_sym("mid"), al_sym("a")),
                      sexp(al_sym("u<"), al_sym("out"), al_sym("mid"))
                    ),
                    int64_t{1},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("select"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("u<"), al_sym("a"), al_sym("b")),
                      sexp(al_sym("u<"), al_sym("mid"), al_sym("carry"))
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("x"), al_sym("i"), al_sym("out")),
            sexp(al_sym("set!"), al_sym("carry"), al_sym("wrap")),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
          )
        )
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_fmx_round",
      sexp(
        sexp(al_sym("x"), al_sym("ptr")),
        sexp(al_sym("top_exp"), al_sym("i64")),
        sexp(al_sym("frac"), al_sym("i64")),
        sexp(al_sym("bias"), al_sym("i64")),
        sexp(al_sym("sign"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("lo"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{0})
          ),
          sexp(
            al_sym("mid"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{8})
          ),
          sexp(
            al_sym("hi"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{16})
          ),
          sexp(
            al_sym("lead"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("hi"), int64_t{0}),
              sexp(al_sym("-"), int64_t{191}, sexp(al_sym("clz"), al_sym("hi"))),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("mid"), int64_t{0}),
                sexp(al_sym("-"), int64_t{127}, sexp(al_sym("clz"), al_sym("mid"))),
                sexp(al_sym("-"), int64_t{63}, sexp(al_sym("clz"), al_sym("lo")))
              )
            )
          ),
          sexp(
            al_sym("exp"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("top_exp"), sexp(al_sym("-"), al_sym("lead"), int64_t{190}))
          ),
          sexp(al_sym("emin"), al_sym("i64"), sexp(al_sym("-"), int64_t{1}, al_sym("bias"))),
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("exp"), al_sym("emin")),
              al_sym("emin"),
              al_sym("exp")
            )
          ),
          sexp(
            al_sym("shift"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(al_sym("+"), int64_t{190}, sexp(al_sym("-"), al_sym("e"), al_sym("top_exp"))),
              al_sym("frac")
            )
          ),
          sexp(al_sym("hidden"), al_sym("i64"), sexp(al_sym("shl"), int64_t{1}, al_sym("frac")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("exp"), al_sym("bias")),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("or"),
              al_sym("sign"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("+"), sexp(al_sym("*"), al_sym("bias"), int64_t{2}), int64_t{1}),
                al_sym("frac")
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("shift"), int64_t{192}),
          sexp(al_sym("ret"), al_sym("sign"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("gidx"), al_sym("i64"), sexp(al_sym("-"), al_sym("shift"), int64_t{1})),
            sexp(al_sym("word"), al_sym("i64"), sexp(al_sym("sar"), al_sym("gidx"), int64_t{6})),
            sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("and"), al_sym("gidx"), int64_t{63})),
            sexp(
              al_sym("cur"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                al_sym("x"),
                sexp(al_sym("shl"), al_sym("word"), int64_t{3})
              )
            ),
            sexp(
              al_sym("above"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("word"), int64_t{2}),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("x"),
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("word"), int64_t{1}), int64_t{3})
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("q"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("k"), int64_t{63}),
                al_sym("above"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shr"), al_sym("cur"), sexp(al_sym("+"), al_sym("k"), int64_t{1})),
                  sexp(al_sym("shl"), al_sym("above"), sexp(al_sym("-"), int64_t{63}, al_sym("k")))
                )
              )
            ),
            sexp(
              al_sym("guard"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("cur"), al_sym("k")), int64_t{1})
            ),
            sexp(
              al_sym("sticky"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("and"),
                  al_sym("cur"),
                  sexp(al_sym("-"), sexp(al_sym("shl"), int64_t{1}, al_sym("k")), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("word"), int64_t{2}),
                  sexp(al_sym("or"), al_sym("lo"), al_sym("mid")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("word"), int64_t{1}),
                    al_sym("lo"),
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("r"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                al_sym("q"),
                sexp(
                  al_sym("and"),
                  al_sym("guard"),
                  sexp(
                    al_sym("select"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("!="), al_sym("sticky"), int64_t{0}),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("q"), int64_t{1}), int64_t{0})
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("r"), sexp(al_sym("shl"), al_sym("hidden"), int64_t{1})),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("shr"), al_sym("r"), int64_t{1})),
              sexp(al_sym("set!"), al_sym("e"), sexp(al_sym("+"), al_sym("e"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("e"), al_sym("bias")),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("or"),
                al_sym("sign"),
                sexp(
                  al_sym("shl"),
                  sexp(al_sym("+"), sexp(al_sym("*"), al_sym("bias"), int64_t{2}), int64_t{1}),
                  al_sym("frac")
                )
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("or"),
              al_sym("sign"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("r"), al_sym("hidden")),
                al_sym("r"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("e"), al_sym("bias")), al_sym("frac")),
                  sexp(al_sym("and"), al_sym("r"), sexp(al_sym("-"), al_sym("hidden"), int64_t{1}))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Build the binary32/binary64 core, handling special values before changing a product sign.
// local
[[nodiscard]] AlVal xa_air_rt_w1n_fmx_core_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_fmx_nan",
      sexp(
        sexp(al_sym("a"), al_sym("i64")),
        sexp(al_sym("b"), al_sym("i64")),
        sexp(al_sym("c"), al_sym("i64")),
        sexp(al_sym("inf"), al_sym("i64")),
        sexp(al_sym("quiet"), al_sym("i64")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("mode"), int64_t{2}),
        sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("inf"), al_sym("quiet")))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sign"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("inf"), sexp(al_sym("shl"), al_sym("quiet"), int64_t{1}))
          ),
          sexp(al_sym("abs"), al_sym("i64"), sexp(al_sym("-"), al_sym("sign"), int64_t{1})),
          sexp(al_sym("aa"), al_sym("i64"), sexp(al_sym("and"), al_sym("a"), al_sym("abs"))),
          sexp(al_sym("bb"), al_sym("i64"), sexp(al_sym("and"), al_sym("b"), al_sym("abs"))),
          sexp(al_sym("cc"), al_sym("i64"), sexp(al_sym("and"), al_sym("c"), al_sym("abs")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("aa"), al_sym("inf")),
              sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("a"), al_sym("quiet")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("bb"), al_sym("inf")),
              sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("b"), al_sym("quiet")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("cc"), al_sym("inf")),
              sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("c"), al_sym("quiet")))
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("or"), al_sym("sign"), sexp(al_sym("or"), al_sym("inf"), al_sym("quiet")))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u>"), al_sym("cc"), al_sym("inf")),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("c"), al_sym("quiet")), int64_t{0})
          ),
          sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("c"), al_sym("quiet")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u>"), al_sym("aa"), al_sym("inf")),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("a"), al_sym("quiet")), int64_t{0})
          ),
          sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("a"), al_sym("quiet")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u>"), al_sym("bb"), al_sym("inf")),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("b"), al_sym("quiet")), int64_t{0})
          ),
          sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("b"), al_sym("quiet")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("aa"), al_sym("inf")),
              sexp(al_sym("=="), al_sym("bb"), int64_t{0})
            ),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("aa"), int64_t{0}),
              sexp(al_sym("=="), al_sym("bb"), al_sym("inf"))
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("inf"), al_sym("quiet")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("cc"), al_sym("inf")),
          sexp(al_sym("ret"), al_sym("c"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("aa"), al_sym("inf")),
          sexp(al_sym("ret"), al_sym("a"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("bb"), al_sym("inf")),
          sexp(al_sym("ret"), al_sym("b"))
        ),
        sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("inf"), al_sym("quiet")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fmx_soft_core",
      sexp(
        sexp(al_sym("a"), al_sym("i64")),
        sexp(al_sym("b"), al_sym("i64")),
        sexp(al_sym("c"), al_sym("i64")),
        sexp(al_sym("frac"), al_sym("i64")),
        sexp(al_sym("neg"), al_sym("i64")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("bias"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("frac"), int64_t{52}),
              int64_t{1023},
              int64_t{127}
            )
          ),
          sexp(
            al_sym("expmask"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("*"), al_sym("bias"), int64_t{2}), int64_t{1})
          ),
          sexp(al_sym("one"), al_sym("i64"), sexp(al_sym("shl"), int64_t{1}, al_sym("frac"))),
          sexp(al_sym("fm"), al_sym("i64"), sexp(al_sym("-"), al_sym("one"), int64_t{1})),
          sexp(
            al_sym("inf"),
            al_sym("i64"),
            sexp(al_sym("shl"), al_sym("expmask"), al_sym("frac"))
          ),
          sexp(al_sym("signbit"), al_sym("i64"), sexp(al_sym("+"), al_sym("inf"), al_sym("one"))),
          sexp(
            al_sym("aa"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("a"), sexp(al_sym("-"), al_sym("signbit"), int64_t{1}))
          ),
          sexp(
            al_sym("bb"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("b"), sexp(al_sym("-"), al_sym("signbit"), int64_t{1}))
          ),
          sexp(
            al_sym("cc"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("c"), sexp(al_sym("-"), al_sym("signbit"), int64_t{1}))
          ),
          sexp(
            al_sym("ps"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("and"), sexp(al_sym("xor"), al_sym("a"), al_sym("b")), al_sym("signbit")),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("neg"), int64_t{0}),
                int64_t{0},
                al_sym("signbit")
              )
            )
          ),
          sexp(al_sym("cs"), al_sym("i64"), sexp(al_sym("and"), al_sym("c"), al_sym("signbit")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u>"), al_sym("aa"), al_sym("inf")),
            sexp(al_sym("u>"), al_sym("bb"), al_sym("inf")),
            sexp(al_sym("u>"), al_sym("cc"), al_sym("inf"))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_fmx_nan",
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("mode"), int64_t{1}),
                sexp(al_sym("!="), al_sym("neg"), int64_t{0})
              ),
              sexp(al_sym("xor"), al_sym("a"), al_sym("signbit")),
              al_sym("a")
            ),
            al_sym("b"),
            al_sym("c"),
            al_sym("inf"),
            sexp(al_sym("shr"), al_sym("one"), int64_t{1}),
            al_sym("mode")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("aa"), al_sym("inf")),
            sexp(al_sym("=="), al_sym("bb"), al_sym("inf"))
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("aa"), int64_t{0}),
                sexp(al_sym("=="), al_sym("bb"), int64_t{0}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("cc"), al_sym("inf")),
                  sexp(al_sym("!="), al_sym("ps"), al_sym("cs"))
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_fmx_nan",
                al_sym("a"),
                al_sym("b"),
                al_sym("c"),
                al_sym("inf"),
                sexp(al_sym("shr"), al_sym("one"), int64_t{1}),
                al_sym("mode")
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("ps"), al_sym("inf")))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cc"), al_sym("inf")),
          sexp(al_sym("ret"), al_sym("c"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("aa"), int64_t{0}),
            sexp(al_sym("=="), al_sym("bb"), int64_t{0})
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("cc"), int64_t{0}),
              sexp(al_sym("and"), al_sym("ps"), al_sym("cs")),
              al_sym("c")
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ae"), al_sym("i64"), sexp(al_sym("shr"), al_sym("aa"), al_sym("frac"))),
            sexp(al_sym("be"), al_sym("i64"), sexp(al_sym("shr"), al_sym("bb"), al_sym("frac"))),
            sexp(al_sym("ce"), al_sym("i64"), sexp(al_sym("shr"), al_sym("cc"), al_sym("frac"))),
            sexp(
              al_sym("as"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ae"), int64_t{0}),
                al_sym("aa"),
                sexp(al_sym("or"), al_sym("one"), sexp(al_sym("and"), al_sym("aa"), al_sym("fm")))
              )
            ),
            sexp(
              al_sym("bs"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("be"), int64_t{0}),
                al_sym("bb"),
                sexp(al_sym("or"), al_sym("one"), sexp(al_sym("and"), al_sym("bb"), al_sym("fm")))
              )
            ),
            sexp(
              al_sym("cm"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ce"), int64_t{0}),
                al_sym("cc"),
                sexp(al_sym("or"), al_sym("one"), sexp(al_sym("and"), al_sym("cc"), al_sym("fm")))
              )
            ),
            sexp(al_sym("plo"), al_sym("i64"), sexp(al_sym("*"), al_sym("as"), al_sym("bs"))),
            sexp(
              al_sym("phi"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("frac"), int64_t{52}),
                sexp(al_sym("umulh"), al_sym("as"), al_sym("bs")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("pbit"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("phi"), int64_t{0}),
                sexp(al_sym("-"), int64_t{63}, sexp(al_sym("clz"), al_sym("plo"))),
                sexp(al_sym("-"), int64_t{127}, sexp(al_sym("clz"), al_sym("phi")))
              )
            ),
            sexp(
              al_sym("cbit"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("cm"), int64_t{0}),
                int64_t{0},
                sexp(al_sym("-"), int64_t{63}, sexp(al_sym("clz"), al_sym("cm")))
              )
            ),
            sexp(
              al_sym("pe"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("ae"), int64_t{0}),
                    int64_t{1},
                    al_sym("ae")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("be"), int64_t{0}),
                    int64_t{1},
                    al_sym("be")
                  )
                ),
                sexp(al_sym("*"), int64_t{2}, sexp(al_sym("+"), al_sym("bias"), al_sym("frac")))
              )
            ),
            sexp(
              al_sym("qe"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("ce"), int64_t{0}),
                  int64_t{1},
                  al_sym("ce")
                ),
                sexp(al_sym("+"), al_sym("bias"), al_sym("frac"))
              )
            ),
            sexp(al_sym("pt"), al_sym("i64"), sexp(al_sym("+"), al_sym("pe"), al_sym("pbit"))),
            sexp(al_sym("ct"), al_sym("i64"), sexp(al_sym("+"), al_sym("qe"), al_sym("cbit"))),
            sexp(
              al_sym("top_exp"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("cm"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("pt"), al_sym("ct"))
                ),
                al_sym("pt"),
                al_sym("ct")
              )
            ),
            sexp(al_sym("x"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{24})),
            sexp(al_sym("y"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{24}))
          ),
          sexp(
            al_sym("call-void"),
            "rt_fmx_align",
            al_sym("x"),
            al_sym("plo"),
            al_sym("phi"),
            sexp(al_sym("+"), int64_t{190}, sexp(al_sym("-"), al_sym("pe"), al_sym("top_exp")))
          ),
          sexp(
            al_sym("call-void"),
            "rt_fmx_align",
            al_sym("y"),
            al_sym("cm"),
            int64_t{0},
            sexp(al_sym("+"), int64_t{190}, sexp(al_sym("-"), al_sym("qe"), al_sym("top_exp")))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("xh"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{16})
              ),
              sexp(
                al_sym("yh"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("y"), int64_t{16})
              ),
              sexp(
                al_sym("xm"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{8})
              ),
              sexp(
                al_sym("ym"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("y"), int64_t{8})
              ),
              sexp(
                al_sym("xl"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{0})
              ),
              sexp(
                al_sym("yl"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("y"), int64_t{0})
              ),
              sexp(
                al_sym("other"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("!="), al_sym("ps"), al_sym("cs")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("other"), int64_t{0}),
                sexp(al_sym("=="), al_sym("xh"), al_sym("yh")),
                sexp(al_sym("=="), al_sym("xm"), al_sym("ym")),
                sexp(al_sym("=="), al_sym("xl"), al_sym("yl"))
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("other"), int64_t{0}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u<"), al_sym("xh"), al_sym("yh")),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("xh"), al_sym("yh")),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("u<"), al_sym("xm"), al_sym("ym")),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("xm"), al_sym("ym")),
                        sexp(al_sym("u<"), al_sym("xl"), al_sym("yl"))
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fmx_combine", al_sym("y"), al_sym("x"), int64_t{1}),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("call"),
                    "rt_fmx_round",
                    al_sym("y"),
                    al_sym("top_exp"),
                    al_sym("frac"),
                    al_sym("bias"),
                    al_sym("cs")
                  )
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_fmx_combine", al_sym("x"), al_sym("y"), al_sym("other")),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("call"),
                "rt_fmx_round",
                al_sym("x"),
                al_sym("top_exp"),
                al_sym("frac"),
                al_sym("bias"),
                al_sym("ps")
              )
            )
          )
        )
      )
    )
  );
}

/// Build an ABI adapter that only bitcasts FP operands before entering the integer core.
// local
[[nodiscard]] AlVal xa_air_rt_w1n_fmx_scalar(auto name, auto ty, auto frac, auto neg, auto from_bits, auto to_bits) {
  const auto a = al_list(to_bits, al_sym("a"));
  const auto b = al_list(to_bits, al_sym("b"));
  const auto c = al_list(to_bits, al_sym("c"));
  const auto aa = al_if(al_eq(ty, al_sym("f32")), [&]() { return al_list(al_sym("zext"), al_sym("i64"), a); }, [&]() { return a; });
  const auto bb = al_if(al_eq(ty, al_sym("f32")), [&]() { return al_list(al_sym("zext"), al_sym("i64"), b); }, [&]() { return b; });
  const auto cc = al_if(al_eq(ty, al_sym("f32")), [&]() { return al_list(al_sym("zext"), al_sym("i64"), c); }, [&]() { return c; });
  return al_list(
    al_sym("routine"),
    name,
    al_list(al_list(al_sym("a"), ty), al_list(al_sym("b"), ty), al_list(al_sym("c"), ty)),
    al_sym("->"),
    al_list(ty),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("impl"),
      al_list(
        al_sym("x86-64"),
        xa_air_rt_w1n_fmx_ret(ty, from_bits, aa, bb, cc, frac, neg, int64_t{0})
      ),
      al_list(
        al_sym("wasm32"),
        xa_air_rt_w1n_fmx_ret(ty, from_bits, aa, bb, cc, frac, neg, int64_t{2})
      ),
      al_list(
        al_sym("portable"),
        xa_air_rt_w1n_fmx_ret(ty, from_bits, aa, bb, cc, frac, neg, int64_t{1})
      )
    )
  );
}

/// Build the bitcast and call for the target-specific NaN policy of an ABI adapter.
// local
[[nodiscard]] AlVal xa_air_rt_w1n_fmx_ret(auto ty, auto from_bits, auto a, auto b, auto c, auto frac, auto neg, auto mode) {
  const auto bits = al_list(al_sym("call"), "rt_fmx_soft_core", a, b, c, frac, neg, mode);
  return al_list(
    al_sym("ret"),
    al_list(
      from_bits,
      al_if(al_eq(ty, al_sym("f32")), [&]() { return al_list(al_sym("trunc"), al_sym("i32"), bits); }, [&]() { return bits; })
    )
  );
}

/// Build vector fallback adapters over three 16-byte input chunks, replacing the first chunk in place and returning
/// `buf`, which the x86-64 caller reloads the result through (it keeps no frame address live across the call).
// local
[[nodiscard]] AlVal xa_air_rt_w1n_fmx_vector(auto name, auto helper, auto ty, auto lanes, auto width) {
  return al_list(
    al_sym("routine"),
    name,
    sexp(sexp(al_sym("buf"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let"),
      sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
      al_list(
        al_sym("while"),
        al_list(al_sym("<"), al_sym("i"), lanes),
        al_list(
          al_sym("let"),
          al_list(al_list(al_sym("off"), al_sym("i64"), al_list(al_sym("*"), al_sym("i"), width))),
          al_list(
            al_sym("store"),
            ty,
            sexp(al_sym("i64->ptr"), al_sym("buf")),
            al_sym("off"),
            al_list(
              al_sym("call"),
              helper,
              al_list(al_sym("load"), ty, sexp(al_sym("i64->ptr"), al_sym("buf")), al_sym("off")),
              al_list(
                al_sym("load"),
                ty,
                sexp(al_sym("i64->ptr"), al_sym("buf")),
                sexp(al_sym("+"), al_sym("off"), int64_t{16})
              ),
              al_list(
                al_sym("load"),
                ty,
                sexp(al_sym("i64->ptr"), al_sym("buf")),
                sexp(al_sym("+"), al_sym("off"), int64_t{32})
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      )
    ),
    sexp(al_sym("ret"), al_sym("buf"))
  );
}

/// Collect the scalar and vector ABI adapters and the shared integer FMA routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1n_fmx_routines() {
  return xa_append_fast(
    xa_air_rt_w1n_fmx_acc_routines(),
    xa_append_fast(
      xa_air_rt_w1n_fmx_core_routines(),
      al_list(
        xa_air_rt_w1n_fmx_scalar(
          "rt_fma_soft_f64",
          al_sym("f64"),
          int64_t{52},
          int64_t{0},
          al_sym("bits->f64"),
          al_sym("f64->bits")
        ),
        xa_air_rt_w1n_fmx_scalar(
          "rt_fma_soft_f32",
          al_sym("f32"),
          int64_t{23},
          int64_t{0},
          al_sym("bits->f32"),
          al_sym("f32->bits")
        ),
        xa_air_rt_w1n_fmx_scalar(
          "rt_fmsub_soft_f64",
          al_sym("f64"),
          int64_t{52},
          int64_t{1},
          al_sym("bits->f64"),
          al_sym("f64->bits")
        ),
        xa_air_rt_w1n_fmx_scalar(
          "rt_fmsub_soft_f32",
          al_sym("f32"),
          int64_t{23},
          int64_t{1},
          al_sym("bits->f32"),
          al_sym("f32->bits")
        ),
        xa_air_rt_w1n_fmx_vector(
          "rt_fma_soft_v2f64",
          "rt_fma_soft_f64",
          al_sym("f64"),
          int64_t{2},
          int64_t{8}
        ),
        xa_air_rt_w1n_fmx_vector(
          "rt_fma_soft_v4f32",
          "rt_fma_soft_f32",
          al_sym("f32"),
          int64_t{4},
          int64_t{4}
        )
      )
    )
  );
}

/// Build scalar bit conversions and in-place vector adapters without FP arithmetic or heap allocation.
// local
[[nodiscard]] AlVal xa_air_rt_w1n_f16_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_f16_widen_bits",
      sexp(sexp(al_sym("bits"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sign"),
            al_sym("i64"),
            sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("bits"), int64_t{32768}), int64_t{16})
          ),
          sexp(
            al_sym("exp"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("bits"), int64_t{10}), int64_t{31})
          ),
          sexp(al_sym("frac"), al_sym("i64"), sexp(al_sym("and"), al_sym("bits"), int64_t{1023}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("exp"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("frac"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("sign"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("shift"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("clz"), al_sym("frac")), int64_t{53})
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("or"),
                  al_sym("sign"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), sexp(al_sym("-"), int64_t{113}, al_sym("shift")), int64_t{23}),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("and"), sexp(al_sym("shl"), al_sym("frac"), al_sym("shift")), int64_t{1023}),
                      int64_t{13}
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("exp"), int64_t{31}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("or"),
              al_sym("sign"),
              sexp(
                al_sym("or"),
                int64_t{2139095040},
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("frac"), int64_t{0}),
                  int64_t{0},
                  sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("frac"), int64_t{13}), int64_t{4194304})
                )
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("or"),
            al_sym("sign"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("exp"), int64_t{112}), int64_t{23}),
              sexp(al_sym("shl"), al_sym("frac"), int64_t{13})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_f16_narrow_bits",
      sexp(sexp(al_sym("bits"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sign"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("bits"), int64_t{16}), int64_t{32768})
          ),
          sexp(
            al_sym("exp"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("bits"), int64_t{23}), int64_t{255})
          ),
          sexp(
            al_sym("frac"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("bits"), int64_t{8388607})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("exp"), int64_t{255}),
            sexp(al_sym("!="), al_sym("frac"), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{32256})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("exp"), int64_t{143}),
          sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("sign"), int64_t{31744}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("exp"), int64_t{102}),
          sexp(al_sym("ret"), al_sym("sign"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("he"), al_sym("i64"), sexp(al_sym("-"), al_sym("exp"), int64_t{112})),
            sexp(
              al_sym("shift"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("he"), int64_t{0}),
                int64_t{13},
                sexp(al_sym("-"), int64_t{14}, al_sym("he"))
              )
            ),
            sexp(al_sym("sig"), al_sym("i64"), sexp(al_sym("or"), al_sym("frac"), int64_t{8388608})),
            sexp(al_sym("q"), al_sym("i64"), sexp(al_sym("shr"), al_sym("sig"), al_sym("shift"))),
            sexp(
              al_sym("half"),
              al_sym("i64"),
              sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("-"), al_sym("shift"), int64_t{1}))
            ),
            sexp(
              al_sym("rem"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                al_sym("sig"),
                sexp(al_sym("-"), sexp(al_sym("shl"), al_sym("half"), int64_t{1}), int64_t{1})
              )
            ),
            sexp(
              al_sym("inc"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym(">"), al_sym("rem"), al_sym("half")),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("rem"), al_sym("half")),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("q"), int64_t{1}), int64_t{0})
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("base"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("he"), int64_t{0}),
                sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("he"), int64_t{1}), int64_t{10}),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("or"),
              al_sym("sign"),
              sexp(al_sym("+"), al_sym("base"), sexp(al_sym("+"), al_sym("q"), al_sym("inc")))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_f16_to_f32",
      sexp(sexp(al_sym("bits"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("f32")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("bits->f32"),
          sexp(
            al_sym("trunc"),
            al_sym("i32"),
            sexp(al_sym("call"), "rt_f16_widen_bits", al_sym("bits"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_f32_to_f16",
      sexp(sexp(al_sym("x"), al_sym("f32"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_f16_narrow_bits",
        sexp(al_sym("zext"), al_sym("i64"), sexp(al_sym("f32->bits"), al_sym("x")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_f16_widen_v",
      sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("half"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("n"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("n"), int64_t{4}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("i"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("half"), int64_t{0}),
                  sexp(al_sym("-"), int64_t{3}, al_sym("n")),
                  al_sym("n")
                )
              ),
              sexp(
                al_sym("src"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("shl"), al_sym("half"), int64_t{3}),
                  sexp(al_sym("shl"), al_sym("i"), int64_t{1})
                )
              ),
              sexp(
                al_sym("h"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i16"),
                    sexp(al_sym("i64->ptr"), al_sym("buf")),
                    al_sym("src")
                  )
                )
              ),
              sexp(al_sym("f"), al_sym("i64"), sexp(al_sym("call"), "rt_f16_widen_bits", al_sym("h")))
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("buf")),
              sexp(al_sym("shl"), al_sym("i"), int64_t{2}),
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("f"))
            ),
            sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
          )
        )
      ),
      sexp(al_sym("ret"), al_sym("buf"))
    ),
    sexp(
      al_sym("routine"),
      "rt_f16_narrow_v",
      sexp(sexp(al_sym("buf"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{8}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("f"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("buf")),
                    sexp(al_sym("shl"), al_sym("i"), int64_t{2})
                  )
                )
              ),
              sexp(
                al_sym("h"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_f16_narrow_bits", al_sym("f"))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i16"),
              sexp(al_sym("i64->ptr"), al_sym("buf")),
              sexp(al_sym("shl"), al_sym("i"), int64_t{1}),
              sexp(al_sym("trunc"), al_sym("i16"), al_sym("h"))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        )
      ),
      sexp(al_sym("ret"), al_sym("buf"))
    )
  );
}

/// Provide boxed entry points for callers that cannot inline the raw numeric operations.
// local
[[nodiscard]] AlVal xa_air_rt_w1n_fpx_builtins() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_f64_fma",
      sexp(
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("c"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("x"), al_sym("f64"), sexp(al_sym("call"), "rt_f64_unbox", al_sym("a"))),
          sexp(al_sym("y"), al_sym("f64"), sexp(al_sym("call"), "rt_f64_unbox", al_sym("b"))),
          sexp(al_sym("z"), al_sym("f64"), sexp(al_sym("call"), "rt_f64_unbox", al_sym("c")))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_f64_box",
          sexp(al_sym("fma"), al_sym("x"), al_sym("y"), al_sym("z"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f32_fma",
      sexp(
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("c"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("x"),
            al_sym("f32"),
            sexp(al_sym("f64->f32"), sexp(al_sym("call"), "rt_f64_unbox", al_sym("a")))
          ),
          sexp(
            al_sym("y"),
            al_sym("f32"),
            sexp(al_sym("f64->f32"), sexp(al_sym("call"), "rt_f64_unbox", al_sym("b")))
          ),
          sexp(
            al_sym("z"),
            al_sym("f32"),
            sexp(al_sym("f64->f32"), sexp(al_sym("call"), "rt_f64_unbox", al_sym("c")))
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_f64_box",
          sexp(al_sym("f32->f64"), sexp(al_sym("f32-fma"), al_sym("x"), al_sym("y"), al_sym("z")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f16_bits_to_f32",
      sexp(sexp(al_sym("h"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("bits"), al_sym("i64"), sexp(al_sym("call"), "rt_val_to_i64", al_sym("h")))),
        sexp(
          al_sym("tailcall"),
          "rt_f64_box",
          sexp(al_sym("f32->f64"), sexp(al_sym("call"), "rt_f16_to_f32", al_sym("bits")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_soft_f64_round",
      sexp(sexp(al_sym("x"), al_sym("f64")), sexp(al_sym("mode"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("bx"), al_sym("i64"), sexp(al_sym("f64->bits"), al_sym("x"))),
          sexp(
            al_sym("exp"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("bx"), int64_t{52}), int64_t{2047})
          ),
          sexp(
            al_sym("frac"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("bx"), int64_t{4503599627370495LL})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("exp"), int64_t{2047}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("frac"), int64_t{0}),
              sexp(al_sym("bits->f64"), sexp(al_sym("or"), al_sym("bx"), int64_t{2251799813685248LL})),
              al_sym("x")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym(">="), al_sym("exp"), int64_t{1075}),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("exp"), int64_t{0}),
              sexp(al_sym("=="), al_sym("frac"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), al_sym("x"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("sgn"),
              al_sym("i64"),
              sexp(al_sym("and"), al_sym("bx"), sexp(al_sym("shl"), int64_t{1}, int64_t{63}))
            ),
            sexp(
              al_sym("m"),
              al_sym("f64"),
              sexp(
                al_sym("bits->f64"),
                sexp(al_sym("or"), al_sym("sgn"), sexp(al_sym("shl"), int64_t{1075}, int64_t{52}))
              )
            ),
            sexp(
              al_sym("r"),
              al_sym("f64"),
              sexp(al_sym("fsub"), sexp(al_sym("fadd"), al_sym("x"), al_sym("m")), al_sym("m"))
            ),
            sexp(
              al_sym("down"),
              al_sym("b1"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("mode"), int64_t{2}),
                  sexp(al_sym("=="), al_sym("sgn"), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("res"),
              al_sym("f64"),
              sexp(
                al_sym("if"),
                al_sym("down"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("f>"), al_sym("r"), al_sym("x")),
                  sexp(al_sym("fsub"), al_sym("r"), sexp(al_sym("f"), 1.0)),
                  al_sym("r")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("f<"), al_sym("r"), al_sym("x")),
                  sexp(al_sym("fadd"), al_sym("r"), sexp(al_sym("f"), 1.0)),
                  al_sym("r")
                )
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("bits->f64"),
              sexp(al_sym("or"), sexp(al_sym("f64->bits"), al_sym("res")), al_sym("sgn"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_soft_f64_floor",
      sexp(sexp(al_sym("x"), al_sym("f64"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_soft_f64_round", al_sym("x"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_soft_f64_ceil",
      sexp(sexp(al_sym("x"), al_sym("f64"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_soft_f64_round", al_sym("x"), int64_t{1})
    ),
    sexp(
      al_sym("routine"),
      "rt_soft_f64_trunc",
      sexp(sexp(al_sym("x"), al_sym("f64"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_soft_f64_round", al_sym("x"), int64_t{2})
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f32_to_f16_bits",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("f"),
            al_sym("f32"),
            sexp(al_sym("f64->f32"), sexp(al_sym("call"), "rt_f64_unbox", al_sym("x")))
          ),
          sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("call"), "rt_f32_to_f16", al_sym("f")))
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("h"), int64_t{3}))
        )
      )
    )
  );
}

/// Returns the f64 half of xa-air-rt-w1n-routines: f64 box/unbox and comparisons, the shared power-of-5 table,
/// the Eisel-Lemire and exact decimal parsers, raw struct field accessors and the IEEE-754 bit casts, in their
/// canonical runtime order.
// local
[[nodiscard]] AlVal xa_air_rt_w1n_flt_routines() {
  [[maybe_unused]] const auto _x_th_1 = xa_append_fast(xa_air_rt_w1n_fmx_routines(), xa_air_rt_w1n_fpx_builtins());
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(xa_air_rt_w1n_f16_routines(), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_append_fast(xa_air_rt_w1n_bits_routines(), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_append_fast(xa_air_rt_w1n_flt_part_10(), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_append_fast(xa_air_rt_w1n_flt_part_9(), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_append_fast(xa_air_rt_w1n_flt_part_8(), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_append_fast(xa_air_rt_w1n_flt_part_7(), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_append_fast(xa_air_rt_w1n_flt_part_6(), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_append_fast(xa_air_rt_w1n_flt_part_5(), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_append_fast(xa_air_rt_w1n_flt_part_4(), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_append_fast(xa_air_rt_w1n_flt_part_3(), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_append_fast(xa_air_rt_w1n_flt_part_2(), _x_th_11);
  return xa_append_fast(xa_air_rt_w1n_flt_part_1(), _x_th_12);
}

/// Raw-f64 reductions of `f64-vec-sum` and `f64-vec-dot` (the boxed rt_b_f64_vec_sum / rt_b_f64_vec_dot box these
/// results), returned in an f64 register. The entries do the exact kind and length checks, then tail-call the chunk
/// kernel for a vector below 16384 lanes outside sandbox mode 2, so they need no frame; a larger or sandboxed vector
/// takes the `_big` routine (sandbox charge, then the same kernel or the fixed 4-chunk AVX2/FMA reduction). H2L calls
/// the entries directly, and both backends treat them as non-collecting call sites (only their raising paths allocate),
/// so a result that feeds unboxed f64 arithmetic is never boxed and the caller needs no GC frame for the call.
[[nodiscard]] AlVal xa_air_rt_w1n_f64v_red_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_sum_u",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1n_err_not_f64v_f64", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym(">="), al_sym("n"), int64_t{16384}),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
            ),
            sexp(al_sym("tailcall"), "rt_w1n_f64_sum_u_big", al_sym("v"), al_sym("n"))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_f64_sum_chunk",
            al_sym("v"),
            int64_t{0},
            al_sym("n"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
              int64_t{0}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_f64_sum_u_big",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("+"), al_sym("n"), int64_t{1})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("has_avx"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("n"), int64_t{16384}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_f64_sum_chunk",
            al_sym("v"),
            int64_t{0},
            al_sym("n"),
            al_sym("has_avx")
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("ch"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("n"), int64_t{2}), int64_t{-8})
            ),
            sexp(
              al_sym("c0"),
              al_sym("f64"),
              sexp(
                al_sym("call"),
                "rt_w1d_f64_sum_chunk",
                al_sym("v"),
                int64_t{0},
                al_sym("ch"),
                al_sym("has_avx")
              )
            ),
            sexp(
              al_sym("c1"),
              al_sym("f64"),
              sexp(
                al_sym("call"),
                "rt_w1d_f64_sum_chunk",
                al_sym("v"),
                al_sym("ch"),
                al_sym("ch"),
                al_sym("has_avx")
              )
            ),
            sexp(
              al_sym("c2"),
              al_sym("f64"),
              sexp(
                al_sym("call"),
                "rt_w1d_f64_sum_chunk",
                al_sym("v"),
                sexp(al_sym("*"), al_sym("ch"), int64_t{2}),
                al_sym("ch"),
                al_sym("has_avx")
              )
            ),
            sexp(al_sym("s3"), al_sym("i64"), sexp(al_sym("*"), al_sym("ch"), int64_t{3})),
            sexp(
              al_sym("c3"),
              al_sym("f64"),
              sexp(
                al_sym("call"),
                "rt_w1d_f64_sum_chunk",
                al_sym("v"),
                al_sym("s3"),
                sexp(al_sym("-"), al_sym("n"), al_sym("s3")),
                al_sym("has_avx")
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fadd"),
              sexp(al_sym("fadd"), al_sym("c0"), al_sym("c1")),
              sexp(al_sym("fadd"), al_sym("c2"), al_sym("c3"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_dot_u",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1n_err_not_f64v_f64", al_sym("wa"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1n_err_not_f64v_f64", al_sym("wb"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("na"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{5})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              al_sym("na"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                int64_t{8}
              )
            ),
            sexp(al_sym("tailcall"), "rt_w1n_prim_oob_f64")
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym(">="), al_sym("na"), int64_t{16384}),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
            ),
            sexp(al_sym("tailcall"), "rt_w1n_f64_dot_u_big", al_sym("a"), al_sym("b"), al_sym("na"))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_f64_dot_chunk",
            al_sym("a"),
            al_sym("b"),
            int64_t{0},
            al_sym("na"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
              int64_t{0}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_f64_dot_u_big",
      sexp(
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("na"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("+"), al_sym("na"), int64_t{1})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("has_avx"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("na"), int64_t{16384}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_f64_dot_chunk",
            al_sym("a"),
            al_sym("b"),
            int64_t{0},
            al_sym("na"),
            al_sym("has_avx")
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("ch"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("na"), int64_t{2}), int64_t{-8})
            ),
            sexp(
              al_sym("c0"),
              al_sym("f64"),
              sexp(
                al_sym("call"),
                "rt_w1d_f64_dot_chunk",
                al_sym("a"),
                al_sym("b"),
                int64_t{0},
                al_sym("ch"),
                al_sym("has_avx")
              )
            ),
            sexp(
              al_sym("c1"),
              al_sym("f64"),
              sexp(
                al_sym("call"),
                "rt_w1d_f64_dot_chunk",
                al_sym("a"),
                al_sym("b"),
                al_sym("ch"),
                al_sym("ch"),
                al_sym("has_avx")
              )
            ),
            sexp(
              al_sym("c2"),
              al_sym("f64"),
              sexp(
                al_sym("call"),
                "rt_w1d_f64_dot_chunk",
                al_sym("a"),
                al_sym("b"),
                sexp(al_sym("*"), al_sym("ch"), int64_t{2}),
                al_sym("ch"),
                al_sym("has_avx")
              )
            ),
            sexp(al_sym("s3"), al_sym("i64"), sexp(al_sym("*"), al_sym("ch"), int64_t{3})),
            sexp(
              al_sym("c3"),
              al_sym("f64"),
              sexp(
                al_sym("call"),
                "rt_w1d_f64_dot_chunk",
                al_sym("a"),
                al_sym("b"),
                al_sym("s3"),
                sexp(al_sym("-"), al_sym("na"), al_sym("s3")),
                al_sym("has_avx")
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fadd"),
              sexp(al_sym("fadd"), al_sym("c0"), al_sym("c1")),
              sexp(al_sym("fadd"), al_sym("c2"), al_sym("c3"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_err_not_f64v_f64",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_not_f64v", al_sym("w")),
      sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_prim_oob_f64",
      nullptr,
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_prim_oob"),
      sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_err_not_f64_val",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_not_f64", al_sym("w")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  );
}

/// Unboxed-scalar `f64-vec-axpy` and `f64-vec-scale` entries. H2L calls them when the scalar operand is a proven or
/// unboxed f64, so the boxed routines' scalar check could not fail and the caller never boxes it; the boxed routines
/// check their scalar in their own order, then tail-call these. The lane kernels hand back the result vector, so the
/// in-place axpy needs no frame on its in-place path.
[[nodiscard]] AlVal xa_air_rt_w1n_f64v_blas_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_axpy_u",
      sexp(
        sexp(al_sym("sc"), al_sym("f64")),
        sexp(al_sym("x"), al_sym("val")),
        sexp(al_sym("y"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wx"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("wy"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("y")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wx"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wx"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("wx"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wy"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wy"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("wy"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nx"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wx"), int64_t{5})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              al_sym("nx"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wy"), int64_t{5})),
                int64_t{8}
              )
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("tailcall"),
              "rt_w1n_f64_vec_axpy_u_slow",
              al_sym("sc"),
              al_sym("x"),
              al_sym("y"),
              al_sym("nx")
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("totb"),
                al_sym("i64"),
                sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("nx"), int64_t{3}))
              ),
              sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u<"), al_sym("nxt"), al_sym("cur")),
                sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get")))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1n_f64_vec_axpy_u_slow",
                al_sym("sc"),
                al_sym("x"),
                al_sym("y"),
                al_sym("nx")
              )
            ),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{8},
              al_sym("nx")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("has_avx"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_f64_axpy_lanes",
                sexp(al_sym("+"), al_sym("cur"), int64_t{16}),
                sexp(al_sym("+"), al_sym("wx"), int64_t{11}),
                sexp(al_sym("+"), al_sym("wy"), int64_t{11}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("has_avx"), int64_t{0}),
                  sexp(al_sym("shr"), al_sym("nx"), int64_t{2}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("has_avx"), int64_t{0}),
                  sexp(al_sym("and"), al_sym("nx"), int64_t{3}),
                  al_sym("nx")
                ),
                al_sym("sc"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_f64_vec_axpy_u_slow",
      sexp(
        sexp(al_sym("sc"), al_sym("f64")),
        sexp(al_sym("x"), al_sym("val")),
        sexp(al_sym("y"), al_sym("val")),
        sexp(al_sym("nx"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("+"), al_sym("nx"), int64_t{1})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("nx"), int64_t{8}))
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
          sexp(
            al_sym("has_avx"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("nx")),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_f64_axpy_lanes",
          sexp(al_sym("+"), al_sym("p"), int64_t{16}),
          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{11}),
          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("y")), int64_t{11}),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("has_avx"), int64_t{0}),
            sexp(al_sym("shr"), al_sym("nx"), int64_t{2}),
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("has_avx"), int64_t{0}),
            sexp(al_sym("and"), al_sym("nx"), int64_t{3}),
            al_sym("nx")
          ),
          al_sym("sc"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_f64_vec_axpy_u",
      sexp(
        sexp(al_sym("sc"), al_sym("f64")),
        sexp(al_sym("x"), al_sym("val")),
        sexp(al_sym("y"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_b_f64_vec_axpy_u", al_sym("sc"), al_sym("x"), al_sym("y"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wx"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("wy"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("y")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wx"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wx"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("wx"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wy"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wy"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("wy"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("oy"), al_sym("i64"), sexp(al_sym("-"), al_sym("wy"), int64_t{5})),
            sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
            sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
            sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
            sexp(
              al_sym("lo"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("ns"), al_sym("ab")),
                al_sym("ab"),
                al_sym("ns")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u<"), al_sym("oy"), al_sym("lo")),
                sexp(al_sym("u>="), al_sym("oy"), al_sym("ne"))
              ),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), al_sym("ab"), int64_t{0}),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{3})
                ),
                sexp(al_sym("u<"), al_sym("oy"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                sexp(al_sym("u>="), al_sym("oy"), sexp(al_sym("tc-load"), al_sym("old-bump")))
              )
            ),
            sexp(al_sym("tailcall"), "rt_b_f64_vec_axpy_u", al_sym("sc"), al_sym("x"), al_sym("y"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nx"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wx"), int64_t{5})),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("has_avx"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                al_sym("nx"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("oy")), int64_t{8})
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_f64_axpy_lanes",
              sexp(al_sym("+"), al_sym("wy"), int64_t{11}),
              sexp(al_sym("+"), al_sym("wx"), int64_t{11}),
              sexp(al_sym("+"), al_sym("wy"), int64_t{11}),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("has_avx"), int64_t{0}),
                sexp(al_sym("shr"), al_sym("nx"), int64_t{2}),
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("has_avx"), int64_t{0}),
                sexp(al_sym("and"), al_sym("nx"), int64_t{3}),
                al_sym("nx")
              ),
              al_sym("sc"),
              al_sym("y")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f64_vec_scale_u",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("sc"), al_sym("f64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("wv"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("tailcall"),
              "rt_w1n_f64_vec_scale_u_slow",
              al_sym("v"),
              al_sym("sc"),
              al_sym("n")
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u<"), al_sym("nxt"), al_sym("cur")),
                sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get")))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1n_f64_vec_scale_u_slow",
                al_sym("v"),
                al_sym("sc"),
                al_sym("n")
              )
            ),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{8},
              al_sym("n")
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_f64_scale_lanes",
              sexp(al_sym("+"), al_sym("cur"), int64_t{16}),
              sexp(al_sym("+"), al_sym("wv"), int64_t{11}),
              al_sym("n"),
              al_sym("sc")
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1n_f64_vec_scale_u_slow",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("sc"), al_sym("f64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("+"), al_sym("n"), int64_t{1})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("n"), int64_t{8}))
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
        sexp(
          al_sym("call-void"),
          "rt_w1d_f64_scale_lanes",
          sexp(al_sym("+"), al_sym("p"), int64_t{16}),
          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{11}),
          al_sym("n"),
          al_sym("sc")
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    )
  );
}

/// The f64 binary-op routines followed by the raw-f64 f64-vec reductions and unboxed-scalar BLAS-1 entries.
[[nodiscard]] AlVal xa_air_rt_w1n_f64_ops() {
  return al_append(xa_air_rt_w1n_f64_binops(), al_append(xa_air_rt_w1n_f64v_red_routines(), xa_air_rt_w1n_f64v_blas_routines()));
}

/// Public export returning Wave 1 Numerics Alien-S v2 routines: arbitrary-precision BigInt ops,
/// fixnum/f64 arithmetic, Ryu shortest-decimal f64->str, and Eisel-Lemire/exact str->f64 parsing.
[[nodiscard]] AlVal xa_air_rt_w1n_routines() {
  return al_append(xa_air_rt_w1n_f64_ops(), al_cons(xa_air_rt_w1n_fmt_u64_d8_routine(), al_cons(xa_air_rt_w1n_fmt_u64_long_routine(), al_cons(xa_air_rt_w1n_fmt_u64_d16_routine(), al_cons(xa_air_rt_w1n_fmt_u64_d20_routine(), al_cons(xa_air_rt_w1n_fmt_d16_slow_routine(), al_cons(xa_air_rt_w1n_fmt_d20_slow_routine(), al_cons(xa_air_rt_w1n_parse_fixnum_fast_routine(), al_cons(xa_air_rt_w1n_scan_dec_exp_routine(), al_append(xa_air_rt_w1n_ryu_format_routines(), al_append(xa_air_rt_w1n_ryu_emit_fast_routines(), al_append(xa_air_rt_w1n_ryu_emit_long_routines(), al_append(xa_air_rt_w1n_big_routines(), xa_air_rt_w1n_flt_routines())))))))))))));
}

