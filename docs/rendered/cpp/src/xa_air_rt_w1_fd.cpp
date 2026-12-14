// [Alien pure view (cpp) | 97 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
}
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
}
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] AlVal xa_air_rt_w1f_crc_table_bytes();
[[nodiscard]] AlVal xa_air_rt_w1f_crc_ieee_t0_bytes();
[[nodiscard]] AlVal xa_air_rt_w1f_crc_ieee_s8_bytes();

/// Returns static data forms: fd/adler error messages, 4 KiB CRC32C table, 1 KiB wasm32 IEEE CRC-32 table,
/// and 8 KiB native slicing-by-8 IEEE CRC-32 table.
[[nodiscard]] AlVal xa_air_rt_w1f_data() {
  return al_list(
    sexp(al_sym("data"), "rt_d_w1f_bad_u8v", "string", "fd-*: expected u8-vec"),
    sexp(
      al_sym("data"),
      "rt_d_w1f_bad_adler_state",
      "string",
      "adler32-*: non-canonical state (expected a, b in 0..65520)"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w1f_bad_adler_len",
      "string",
      "adler32-combine: len2 must be non-negative"
    ),
    sexp(al_sym("data"), "rt_d_w1f_no_hw_media", "string", "ALIEN_NO_HW_MEDIA"),
    sexp(al_sym("data"), "rt_d_w1f_a64_crc32", "string", "ALIEN_A64_CRC32"),
    al_list(al_sym("data"), "rt_d_w1f_crc32c_tab", "raw", xa_air_rt_w1f_crc_table_bytes()),
    al_list(
      al_sym("data"),
      "rt_d_w1f_crc32_ieee_t0",
      "raw",
      xa_air_rt_w1f_crc_ieee_t0_bytes()
    ),
    al_list(
      al_sym("data"),
      "rt_d_w1f_crc32_ieee_s8",
      "raw",
      xa_air_rt_w1f_crc_ieee_s8_bytes()
    ),
    al_list(al_sym("data"), "rt_d_w1r5_qrecip", "raw", xa_air_rt_w1r5_qrecip_bytes())
  );
}

/// Translate portable Alien open-flags bitmask to Linux kernel flags, always OR-ing O_CLOEXEC.
/// Portable: 0=RDONLY 1=WRONLY 2=RDWR 4=CREAT 8=EXCL 16=TRUNC 32=APPEND 64=NOFOLLOW 128=NONBLOCK 256=REGONLY.
/// When NONBLOCK or REGONLY is set, also OR O_NOCTTY (256) so opening a tty device never acquires a controlling terminal.
[[nodiscard]] AlVal xa_air_rt_w1f_open_flags_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_flags",
    sexp(sexp(al_sym("af"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("mode"), al_sym("i64"), sexp(al_sym("and"), al_sym("af"), int64_t{3})),
        sexp(al_sym("kf"), al_sym("i64"), al_sym("mode"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("af"), int64_t{4}), int64_t{0}),
        sexp(al_sym("set!"), al_sym("kf"), sexp(al_sym("or"), al_sym("kf"), int64_t{64}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("af"), int64_t{8}), int64_t{0}),
        sexp(al_sym("set!"), al_sym("kf"), sexp(al_sym("or"), al_sym("kf"), int64_t{128}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("af"), int64_t{16}), int64_t{0}),
        sexp(al_sym("set!"), al_sym("kf"), sexp(al_sym("or"), al_sym("kf"), int64_t{512}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("af"), int64_t{32}), int64_t{0}),
        sexp(al_sym("set!"), al_sym("kf"), sexp(al_sym("or"), al_sym("kf"), int64_t{1024}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("af"), int64_t{64}), int64_t{0}),
        sexp(
          al_sym("set!"),
          al_sym("kf"),
          sexp(
            al_sym("or"),
            al_sym("kf"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
              int64_t{131072},
              int64_t{32768}
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("af"), int64_t{128}), int64_t{0}),
        sexp(al_sym("set!"), al_sym("kf"), sexp(al_sym("or"), al_sym("kf"), int64_t{2048}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("af"), int64_t{384}), int64_t{0}),
        sexp(al_sym("set!"), al_sym("kf"), sexp(al_sym("or"), al_sym("kf"), int64_t{256}))
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("or"),
          al_sym("kf"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
            int64_t{524288},
            int64_t{524288}
          )
        )
      )
    )
  );
}

/// Returns the fd-open builtin routine: opens a file by path with portable flags, returns fd or -errno.
/// When portable flag 256 (REGONLY) is set, verifies S_IFREG on the open fd via kernel rt_w1s_stat_fd (zero /proc dep).
[[nodiscard]] AlVal xa_air_rt_w1f_fd_open_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_open",
    sexp(
      sexp(al_sym("path"), al_sym("val")),
      sexp(al_sym("flags"), al_sym("val")),
      sexp(al_sym("mode"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{4}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{7}),
        int64_t{2}
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_str"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("flags")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("mode")), int64_t{7}),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("path")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("af"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("flags")), int64_t{3})
        ),
        sexp(
          al_sym("am"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("mode")), int64_t{3})
        ),
        sexp(al_sym("kf"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_flags", al_sym("af"))),
        sexp(
          al_sym("cpath"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{2}),
            int64_t{16}
          )
        ),
        sexp(al_sym("rc"), al_sym("i64"), int64_t{-4})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
        sexp(
          al_sym("set!"),
          al_sym("rc"),
          sexp(
            al_sym("sys"),
            al_sym("openat"),
            int64_t{-100},
            al_sym("cpath"),
            al_sym("kf"),
            al_sym("am")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym(">="), al_sym("rc"), int64_t{0}),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("af"), int64_t{256}), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
            sexp(
              al_sym("src"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1s_stat_fd", al_sym("rc"), al_sym("st"))
            ),
            sexp(
              al_sym("fmode"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                int64_t{0},
                sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("src"), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fmode"), int64_t{61440}), int64_t{32768})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("rc")),
              sexp(al_sym("set!"), al_sym("rc"), int64_t{-22})
            )
          )
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rc"), int64_t{3}))
      )
    )
  );
}

/// Returns fd-close routine: closes an open fd, returns 0 or -errno.
[[nodiscard]] AlVal xa_air_rt_w1f_fd_close_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_close",
    sexp(sexp(al_sym("fd_v"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{4}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{7}),
        int64_t{0}
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("fd"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{3})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("fd"), int64_t{2147483647}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-9}, int64_t{3}))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rc"), al_sym("i64"), sexp(al_sym("sys"), al_sym("close"), al_sym("fd")))),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rc"), int64_t{3}))
        )
      )
    )
  );
}

/// Returns fd-size routine: fstat on open fd to get st_size, returns size or -errno.
[[nodiscard]] AlVal xa_air_rt_w1f_fd_size_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_size",
    sexp(sexp(al_sym("fd_v"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{7}),
        int64_t{0}
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("fd"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{3})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("fd"), int64_t{2147483647}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-9}, int64_t{3}))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1s_stat_fd", al_sym("fd"), al_sym("st"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rc"), int64_t{3}))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("fsize"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{8})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">="), al_sym("fsize"), int64_t{-1152921504606846976LL}),
              sexp(al_sym("<="), al_sym("fsize"), int64_t{1152921504606846975LL})
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("fsize"), int64_t{3}))
            ),
            sexp(al_sym("tailcall"), "rt_i64_to_val", al_sym("fsize"))
          )
        )
      )
    )
  );
}

/// Returns fd-pread routine: positional read of up to len bytes, returns string.
[[nodiscard]] AlVal xa_air_rt_w1f_fd_pread_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_pread",
    sexp(
      sexp(al_sym("fd_v"), al_sym("val")),
      sexp(al_sym("len_v"), al_sym("val")),
      sexp(al_sym("off_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("len_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{7}),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("fd"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{3})
        ),
        sexp(
          al_sym("rlen"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("len_v")), int64_t{3})
        ),
        sexp(
          al_sym("off"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("off"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("fd"), int64_t{2147483647})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_w1s_io_err"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("rlen"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_w1s_io_err"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("rlen"), int64_t{0}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("rlen"), int64_t{67108864}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_w1s_io_err"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("rlen"))),
          sexp(
            al_sym("buf"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
              int64_t{16}
            )
          ),
          sexp(al_sym("done"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("done"), al_sym("rlen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("pread64"),
                  al_sym("fd"),
                  sexp(al_sym("+"), al_sym("buf"), al_sym("done")),
                  sexp(al_sym("-"), al_sym("rlen"), al_sym("done")),
                  sexp(al_sym("+"), al_sym("off"), al_sym("done"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
              sexp(al_sym("continue"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1s_io_err"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rc"), int64_t{0}), sexp(al_sym("break"))),
            sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("+"), al_sym("done"), al_sym("rc")))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("done"), al_sym("rlen")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("done"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("shrunk"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_str_alloc", al_sym("done"))
                )
              ),
              sexp(
                al_sym("memcpy"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("shrunk")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                al_sym("done")
              ),
              sexp(al_sym("ret"), al_sym("shrunk"))
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    )
  );
}

/// Returns fd-pwrite routine: positional write of string data, returns bytes written or -errno.
[[nodiscard]] AlVal xa_air_rt_w1f_fd_pwrite_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_pwrite",
    sexp(
      sexp(al_sym("fd_v"), al_sym("val")),
      sexp(al_sym("data_v"), al_sym("val")),
      sexp(al_sym("off_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{4}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("data_v")), int64_t{7}),
        int64_t{2}
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_str"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{7}),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("fd"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{3})
        ),
        sexp(
          al_sym("off"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3})
        ),
        sexp(
          al_sym("co"),
          al_sym("i64"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("data_v")), int64_t{2})
        ),
        sexp(
          al_sym("slen"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("co")), int64_t{8})
        ),
        sexp(al_sym("buf"), al_sym("i64"), sexp(al_sym("+"), al_sym("co"), int64_t{16})),
        sexp(al_sym("done"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("fd"), int64_t{2147483647}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-9}, int64_t{3}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("off"), int64_t{0}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-22}, int64_t{3}))
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("done"), al_sym("slen")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("pwrite64"),
                al_sym("fd"),
                sexp(al_sym("+"), al_sym("buf"), al_sym("done")),
                sexp(al_sym("-"), al_sym("slen"), al_sym("done")),
                sexp(al_sym("+"), al_sym("off"), al_sym("done"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
            sexp(al_sym("continue"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rc"), int64_t{3}))
            )
          ),
          sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rc"), int64_t{0}), sexp(al_sym("break"))),
          sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("+"), al_sym("done"), al_sym("rc")))
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("done"), int64_t{3}))
      )
    )
  );
}

/// Returns fd-write-append routine: appends data via write(2) on O_APPEND fd, returns bytes or -errno.
[[nodiscard]] AlVal xa_air_rt_w1f_fd_write_append_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_write_append",
    sexp(sexp(al_sym("fd_v"), al_sym("val")), sexp(al_sym("data_v"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{4}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("data_v")), int64_t{7}),
        int64_t{2}
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_str"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{7}),
        int64_t{0}
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("fd"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{3})
        ),
        sexp(
          al_sym("co"),
          al_sym("i64"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("data_v")), int64_t{2})
        ),
        sexp(
          al_sym("slen"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("co")), int64_t{8})
        ),
        sexp(al_sym("buf"), al_sym("i64"), sexp(al_sym("+"), al_sym("co"), int64_t{16})),
        sexp(al_sym("done"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("fd"), int64_t{2147483647}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-9}, int64_t{3}))
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("done"), al_sym("slen")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("write"),
                al_sym("fd"),
                sexp(al_sym("+"), al_sym("buf"), al_sym("done")),
                sexp(al_sym("-"), al_sym("slen"), al_sym("done"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
            sexp(al_sym("continue"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rc"), int64_t{3}))
            )
          ),
          sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rc"), int64_t{0}), sexp(al_sym("break"))),
          sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("+"), al_sym("done"), al_sym("rc")))
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("done"), int64_t{3}))
      )
    )
  );
}

/// Returns fd-pread-u8 routine: positional read into a fresh u8-vec.
[[nodiscard]] AlVal xa_air_rt_w1f_fd_pread_u8_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_pread_u8",
    sexp(
      sexp(al_sym("fd_v"), al_sym("val")),
      sexp(al_sym("len_v"), al_sym("val")),
      sexp(al_sym("off_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("len_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{7}),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("fd"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{3})
        ),
        sexp(
          al_sym("rlen"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("len_v")), int64_t{3})
        ),
        sexp(
          al_sym("off"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("off"), int64_t{0}),
          sexp(al_sym("<"), al_sym("rlen"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("fd"), int64_t{2147483647})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_w1s_io_err"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("rlen"), int64_t{0}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("call"),
            "rt_b_u8_vec_make",
            sexp(al_sym("fix-word"), int64_t{0}),
            sexp(al_sym("fix-word"), int64_t{0})
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("rlen"), int64_t{67108864}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_w1s_io_err"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("u8v"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_b_u8_vec_make",
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rlen"), int64_t{3})),
              sexp(al_sym("fix-word"), int64_t{0})
            )
          ),
          sexp(
            al_sym("base"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("u8v")), int64_t{5}),
              int64_t{16}
            )
          ),
          sexp(al_sym("done"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("done"), al_sym("rlen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("pread64"),
                  al_sym("fd"),
                  sexp(al_sym("+"), al_sym("base"), al_sym("done")),
                  sexp(al_sym("-"), al_sym("rlen"), al_sym("done")),
                  sexp(al_sym("+"), al_sym("off"), al_sym("done"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
              sexp(al_sym("continue"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1s_io_err"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rc"), int64_t{0}), sexp(al_sym("break"))),
            sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("+"), al_sym("done"), al_sym("rc")))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("obj0"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("u8v")), int64_t{5})
            ),
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("done")), int64_t{7}),
                int64_t{-8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              al_sym("totb"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("obj0")),
                  int64_t{0}
                ),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
                sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("pp"),
                int64_t{0},
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{248})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("done")),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("done"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("pp"),
                    sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("memcpy"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("u8v")), int64_t{5}),
                        int64_t{16}
                      )
                    ),
                    al_sym("done")
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("obj0")),
            int64_t{8},
            al_sym("done")
          ),
          sexp(al_sym("ret"), al_sym("u8v"))
        )
      )
    )
  );
}

/// Returns fd-pwrite-u8 routine: writes len bytes from u8-vec at buf-off to file at file-off.
[[nodiscard]] AlVal xa_air_rt_w1f_fd_pwrite_u8_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_pwrite_u8",
    sexp(
      sexp(al_sym("fd_v"), al_sym("val")),
      sexp(al_sym("buf_v"), al_sym("val")),
      sexp(al_sym("boff_v"), al_sym("val")),
      sexp(al_sym("blen_v"), al_sym("val")),
      sexp(al_sym("foff_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{4}),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("bw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("buf_v")))),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("bw"), int64_t{7}), int64_t{5}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1f_bad_u8v")),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("boff_v")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("blen_v")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("foff_v")), int64_t{7}),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_num"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("vp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("bw"), int64_t{5}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{0}),
              int64_t{248}
            ),
            int64_t{248}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1f_bad_u8v")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("vlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{8})
            ),
            sexp(
              al_sym("fd"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{3})
            ),
            sexp(
              al_sym("boff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("boff_v")), int64_t{3})
            ),
            sexp(
              al_sym("blen"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("blen_v")), int64_t{3})
            ),
            sexp(
              al_sym("foff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("foff_v")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("boff"), int64_t{0}),
              sexp(al_sym("<"), al_sym("blen"), int64_t{0}),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("boff"), al_sym("blen")), al_sym("vlen"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("fd"), int64_t{2147483647}),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-9}, int64_t{3}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("foff"), int64_t{0}),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-22}, int64_t{3}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("base"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), al_sym("bw"), int64_t{5}),
                  int64_t{16},
                  al_sym("boff")
                )
              ),
              sexp(al_sym("done"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("done"), al_sym("blen")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sys"),
                      al_sym("pwrite64"),
                      al_sym("fd"),
                      sexp(al_sym("+"), al_sym("base"), al_sym("done")),
                      sexp(al_sym("-"), al_sym("blen"), al_sym("done")),
                      sexp(al_sym("+"), al_sym("foff"), al_sym("done"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
                  sexp(al_sym("continue"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rc"), int64_t{3}))
                  )
                ),
                sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rc"), int64_t{0}), sexp(al_sym("break"))),
                sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("+"), al_sym("done"), al_sym("rc")))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("done"), int64_t{3}))
            )
          )
        )
      )
    )
  );
}

/// Returns fd-fdatasync routine: fdatasync syscall with EINTR retry, returns 0 or -errno.
[[nodiscard]] AlVal xa_air_rt_w1f_fd_fdatasync_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_fdatasync",
    sexp(sexp(al_sym("fd_v"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{4}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{7}),
        int64_t{0}
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("fd"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{3})
        ),
        sexp(al_sym("rc"), al_sym("i64"), int64_t{-4})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("fd"), int64_t{2147483647}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-9}, int64_t{3}))
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
        sexp(
          al_sym("set!"),
          al_sym("rc"),
          sexp(al_sym("sys"), al_sym("fdatasync"), al_sym("fd"))
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rc"), int64_t{3}))
      )
    )
  );
}

/// Returns fd-ftruncate routine: ftruncate syscall, returns 0 or -errno.
[[nodiscard]] AlVal xa_air_rt_w1f_fd_ftruncate_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_ftruncate",
    sexp(sexp(al_sym("fd_v"), al_sym("val")), sexp(al_sym("sz_v"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{4}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("sz_v")), int64_t{7}),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("fd"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{3})
        ),
        sexp(
          al_sym("sz"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("sz_v")), int64_t{3})
        ),
        sexp(al_sym("rc"), al_sym("i64"), int64_t{-4})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("fd"), int64_t{2147483647}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-9}, int64_t{3}))
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
        sexp(
          al_sym("set!"),
          al_sym("rc"),
          sexp(al_sym("sys"), al_sym("ftruncate"), al_sym("fd"), al_sym("sz"))
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rc"), int64_t{3}))
      )
    )
  );
}

/// Shared fd-fallocate body: Linux fallocate(fd, mode, off, len) with EINTR retry, returning 0 or -errno (-EBADF for
/// an fd outside 0..2^31-1, -EINVAL for off < 0 or len <= 0, -ENOSYS on the Apple/Windows PAL).
[[nodiscard]] AlVal xa_air_rt_w1f_fallocate_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_fallocate",
    sexp(
      sexp(al_sym("fd_v"), al_sym("val")),
      sexp(al_sym("off_v"), al_sym("val")),
      sexp(al_sym("len_v"), al_sym("val")),
      sexp(al_sym("mode"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{4}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("len_v")), int64_t{7}),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("fd"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{3})
        ),
        sexp(
          al_sym("off"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3})
        ),
        sexp(
          al_sym("n"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("len_v")), int64_t{3})
        ),
        sexp(al_sym("rc"), al_sym("i64"), int64_t{-4})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("fd"), int64_t{2147483647}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-9}, int64_t{3}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("off"), int64_t{0}),
          sexp(al_sym("<="), al_sym("n"), int64_t{0})
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-22}, int64_t{3}))
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
        sexp(
          al_sym("set!"),
          al_sym("rc"),
          sexp(
            al_sym("sys"),
            al_sym("fallocate"),
            al_sym("fd"),
            al_sym("mode"),
            al_sym("off"),
            al_sym("n")
          )
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rc"), int64_t{3}))
      )
    )
  );
}

/// Returns fd-fallocate routine: mode 0 reserves the range and zero-extends the file size past it.
[[nodiscard]] AlVal xa_air_rt_w1f_fd_fallocate_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_fallocate",
    sexp(
      sexp(al_sym("fd_v"), al_sym("val")),
      sexp(al_sym("off_v"), al_sym("val")),
      sexp(al_sym("len_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("tailcall"),
      "rt_w1f_fallocate",
      al_sym("fd_v"),
      al_sym("off_v"),
      al_sym("len_v"),
      int64_t{0}
    )
  );
}

/// Returns fd-fallocate-keep-size routine: FALLOC_FL_KEEP_SIZE (1) reserves blocks without moving EOF.
[[nodiscard]] AlVal xa_air_rt_w1f_fd_fallocate_keep_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_fallocate_keep_size",
    sexp(
      sexp(al_sym("fd_v"), al_sym("val")),
      sexp(al_sym("off_v"), al_sym("val")),
      sexp(al_sym("len_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("tailcall"),
      "rt_w1f_fallocate",
      al_sym("fd_v"),
      al_sym("off_v"),
      al_sym("len_v"),
      int64_t{1}
    )
  );
}

/// Returns fd-fsync-dir routine: opens dir O_RDONLY|O_DIRECTORY|O_CLOEXEC, fsync, close.
[[nodiscard]] AlVal xa_air_rt_w1f_fd_fsync_dir_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_fsync_dir",
    sexp(sexp(al_sym("path"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{4}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{7}),
        int64_t{2}
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_str"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("path")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("cpath"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{2}),
            int64_t{16}
          )
        ),
        sexp(
          al_sym("oflags"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
            int64_t{589824},
            int64_t{540672}
          )
        ),
        sexp(al_sym("fd"), al_sym("i64"), int64_t{-4})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), al_sym("fd"), int64_t{-4}),
        sexp(
          al_sym("set!"),
          al_sym("fd"),
          sexp(
            al_sym("sys"),
            al_sym("openat"),
            int64_t{-100},
            al_sym("cpath"),
            al_sym("oflags"),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("fd"), int64_t{3}))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rc"), al_sym("i64"), int64_t{-4})),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
          sexp(al_sym("set!"), al_sym("rc"), sexp(al_sym("sys"), al_sym("fsync"), al_sym("fd")))
        ),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rc"), int64_t{3}))
        )
      )
    )
  );
}

/// Returns fd-flock routine: flock syscall with portable op mapping, EINTR retry, returns 0 or -errno.
/// Portable ops: 1=LOCK_SH 2=LOCK_EX 4=LOCK_NB 8=LOCK_UN.
[[nodiscard]] AlVal xa_air_rt_w1f_fd_flock_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_flock",
    sexp(sexp(al_sym("fd_v"), al_sym("val")), sexp(al_sym("op_v"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{4}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("op_v")), int64_t{7}),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("fd"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{3})
        ),
        sexp(
          al_sym("op"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("op_v")), int64_t{3})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("fd"), int64_t{2147483647}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-9}, int64_t{3}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("op"), int64_t{0}),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("op"), int64_t{-16}), int64_t{0})
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-22}, int64_t{3}))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(sexp(al_sym("kop"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("op"), int64_t{1}), int64_t{0}),
          sexp(al_sym("set!"), al_sym("kop"), sexp(al_sym("or"), al_sym("kop"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("op"), int64_t{2}), int64_t{0}),
          sexp(al_sym("set!"), al_sym("kop"), sexp(al_sym("or"), al_sym("kop"), int64_t{2}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("op"), int64_t{4}), int64_t{0}),
          sexp(al_sym("set!"), al_sym("kop"), sexp(al_sym("or"), al_sym("kop"), int64_t{4}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("op"), int64_t{8}), int64_t{0}),
          sexp(al_sym("set!"), al_sym("kop"), sexp(al_sym("or"), al_sym("kop"), int64_t{8}))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("rc"), al_sym("i64"), int64_t{-4})),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
            sexp(
              al_sym("set!"),
              al_sym("rc"),
              sexp(al_sym("sys"), al_sym("flock"), al_sym("fd"), al_sym("kop"))
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rc"), int64_t{3}))
          )
        )
      )
    )
  );
}

/// Fold 8 reflected CRC32C (polynomial 0x82F63B78) shift steps into c, for the build-time slicing table.
[[nodiscard]] AlVal xa_air_rt_w1f_crc_steps(auto c, auto k) {
  if (k >= int64_t{8}) {
    return c;
  } else {
    return xa_air_rt_w1f_crc_steps(
      al_if(((c & int64_t{1}) == int64_t{1}), [&]() { return (al_shr(c, int64_t{1}) ^ int64_t{2197175160LL}); }, [&]() { return al_shr(c, int64_t{1}); }),
      al_fx_add(k, int64_t{1})
    );
  }
}

/// Build the 256-entry base CRC32C table T0 (byte -> CRC) as a list, accumulating in reverse.
[[nodiscard]] AlVal xa_air_rt_w1f_crc_t0(auto i, auto acc) {
  if (i >= int64_t{256}) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_w1f_crc_t0(
      al_fx_add(i, int64_t{1}),
      al_cons(xa_air_rt_w1f_crc_steps(i, int64_t{0}), acc)
    );
  }
}

/// Derive the next slicing table Tk[i] = (Tk-1[i] >> 8) ^ T0[Tk-1[i] & 255] from the previous table list.
[[nodiscard]] AlVal xa_air_rt_w1f_crc_next(auto prev, auto t0v, auto acc) {
  if (al_is_null(prev)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(prev);
    return xa_air_rt_w1f_crc_next(
      al_tail(prev),
      t0v,
      al_cons((al_shr(x, int64_t{8}) ^ al_at(t0v, (x & int64_t{255}))), acc)
    );
  }
}

/// Append the little-endian bytes of each u32 in ws onto acc (reversed), for the raw slicing-table data.
[[nodiscard]] AlVal xa_air_rt_w1f_crc_le_bytes(auto ws, auto acc) {
  if (al_is_null(ws)) {
    return acc;
  } else {
    const auto w = al_head(ws);
    return xa_air_rt_w1f_crc_le_bytes(
      al_tail(ws),
      al_cons((al_shr(w, int64_t{24}) & int64_t{255}), al_cons((al_shr(w, int64_t{16}) & int64_t{255}), al_cons((al_shr(w, int64_t{8}) & int64_t{255}), al_cons((w & int64_t{255}), acc))))
    );
  }
}

/// Return the 4 KiB slicing-by-4 CRC32C table (T0..T3, 256 LE u32 each) as a raw byte list for the portable loop.
[[nodiscard]] AlVal xa_air_rt_w1f_crc_table_bytes() {
  const auto t0 = xa_air_rt_w1f_crc_t0(int64_t{0}, nullptr);
  const auto t0v = al_vec_from_list(t0);
  const auto t1 = xa_air_rt_w1f_crc_next(t0, t0v, nullptr);
  const auto t2 = xa_air_rt_w1f_crc_next(t1, t0v, nullptr);
  const auto t3 = xa_air_rt_w1f_crc_next(t2, t0v, nullptr);
  return al_reverse(xa_air_rt_w1f_crc_le_bytes(
    t3,
    xa_air_rt_w1f_crc_le_bytes(
      t2,
      xa_air_rt_w1f_crc_le_bytes(t1, xa_air_rt_w1f_crc_le_bytes(t0, nullptr))
    )
  ));
}

/// Portable CRC32C over raw bytes, chaining a finished CRC like dbt/crc32c-update: slicing-by-4 over the
/// `rt_d_w1f_crc32c_tab` table, then a byte loop. The fallback on AArch64 and on x86-64 without SSE4.2.
[[nodiscard]] AlVal xa_air_rt_w1f_crc32c_sw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_crc32c_sw",
    sexp(
      sexp(al_sym("seed"), al_sym("i64")),
      sexp(al_sym("base"), al_sym("i64")),
      sexp(al_sym("len"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("crc"),
          al_sym("i64"),
          sexp(
            al_sym("xor"),
            sexp(al_sym("and"), al_sym("seed"), int64_t{4294967295LL}),
            int64_t{4294967295LL}
          )
        ),
        sexp(
          al_sym("tab"),
          al_sym("i64"),
          sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1f_crc32c_tab"))
        ),
        sexp(al_sym("pos"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{4}), al_sym("len")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("x"),
              al_sym("i64"),
              sexp(
                al_sym("xor"),
                al_sym("crc"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("pos"))),
                    int64_t{0}
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("crc"),
            sexp(
              al_sym("xor"),
              sexp(
                al_sym("xor"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tab"), int64_t{3072})),
                    sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("x"), int64_t{255}), int64_t{2})
                  )
                ),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tab"), int64_t{2048})),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("x"), int64_t{8}), int64_t{255}),
                      int64_t{2}
                    )
                  )
                )
              ),
              sexp(
                al_sym("xor"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tab"), int64_t{1024})),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("x"), int64_t{16}), int64_t{255}),
                      int64_t{2}
                    )
                  )
                ),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("tab")),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("x"), int64_t{24}), int64_t{255}),
                      int64_t{2}
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{4}))
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("pos"), al_sym("len")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("b"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("pos"))),
                  int64_t{0}
                )
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("crc"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("shr"), al_sym("crc"), int64_t{8}),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("tab")),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("and"), sexp(al_sym("xor"), al_sym("crc"), al_sym("b")), int64_t{255}),
                    int64_t{2}
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("xor"),
          sexp(al_sym("and"), al_sym("crc"), int64_t{4294967295LL}),
          int64_t{4294967295LL}
        )
      )
    )
  );
}

/// CRC32C dispatcher over raw bytes: the SSE4.2 `rt_crc32c_hw` leaf when `rt_has_sse42` is 1, else the portable
/// `rt_crc32c_sw` loop (bit-identical, neither allocates). A flag still 0 (no static-ELF startup probe) is settled
/// first by the leaf's probe mode; the AArch64 stub returns its first argument, 0, so it keeps the portable loop.
[[nodiscard]] AlVal xa_air_rt_w1f_crc32c_raw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_crc32c_raw",
    sexp(
      sexp(al_sym("seed"), al_sym("i64")),
      sexp(al_sym("base"), al_sym("i64")),
      sexp(al_sym("len"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("impl"),
      sexp(
        al_sym("static"),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("f"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sse42")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("f"), int64_t{3}), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("f"),
              sexp(al_sym("call"), "rt_crc32c_hw", int64_t{0}, int64_t{0}, int64_t{-1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("f"), int64_t{1}), int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_crc32c_hw",
              sexp(al_sym("and"), al_sym("seed"), int64_t{4294967295LL}),
              al_sym("base"),
              al_sym("len")
            )
          ),
          sexp(al_sym("tailcall"), "rt_crc32c_sw", al_sym("seed"), al_sym("base"), al_sym("len"))
        )
      ),
      sexp(
        al_sym("apple"),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("f"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sse42")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("f"), int64_t{3}), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("f"),
              sexp(al_sym("call"), "rt_crc32c_hw", int64_t{0}, int64_t{0}, int64_t{-1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("f"), int64_t{1}), int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_crc32c_hw",
              sexp(al_sym("and"), al_sym("seed"), int64_t{4294967295LL}),
              al_sym("base"),
              al_sym("len")
            )
          ),
          sexp(al_sym("tailcall"), "rt_crc32c_sw", al_sym("seed"), al_sym("base"), al_sym("len"))
        )
      ),
      sexp(
        al_sym("aarch64"),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("p"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sse42"))
            ),
            sexp(
              al_sym("f"),
              al_sym("i64"),
              sexp(al_sym("load-acq"), al_sym("i64"), al_sym("p"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("f"), int64_t{3}), int64_t{0}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("p_ov"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "getenv",
                    int64_t{0},
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1f_a64_crc32")),
                      int64_t{14}
                    )
                  )
                ),
                sexp(
                  al_sym("dis"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("p_ov"), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p_ov")), int64_t{0})
                        ),
                        int64_t{48}
                      ),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p_ov")), int64_t{1})
                        ),
                        int64_t{0}
                      )
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("hw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("dis"), int64_t{0}),
                    sexp(al_sym("call-ext-raw"), "getauxval", int64_t{0}, int64_t{16}),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("f"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("dis"), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{128}), int64_t{0})
                  ),
                  int64_t{1},
                  int64_t{2}
                )
              ),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("p"), int64_t{0}, al_sym("f"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("f"), int64_t{1}), int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_crc32c_hw",
              sexp(al_sym("and"), al_sym("seed"), int64_t{4294967295LL}),
              al_sym("base"),
              al_sym("len")
            )
          ),
          sexp(al_sym("tailcall"), "rt_crc32c_sw", al_sym("seed"), al_sym("base"), al_sym("len"))
        )
      ),
      sexp(
        al_sym("portable"),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("f"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sse42")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("f"), int64_t{3}), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("f"),
              sexp(al_sym("call"), "rt_crc32c_hw", int64_t{0}, int64_t{0}, int64_t{-1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("f"), int64_t{1}), int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_crc32c_hw",
              sexp(al_sym("and"), al_sym("seed"), int64_t{4294967295LL}),
              al_sym("base"),
              al_sym("len")
            )
          ),
          sexp(al_sym("tailcall"), "rt_crc32c_sw", al_sym("seed"), al_sym("base"), al_sym("len"))
        )
      )
    )
  );
}

/// Pure CRC32C builtin for u8-vec: (crc32c-u8-vec seed buf off len) -> i64.
[[nodiscard]] AlVal xa_air_rt_w1f_crc32c_u8_vec_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_crc32c_u8_vec",
    sexp(
      sexp(al_sym("seed_v"), al_sym("val")),
      sexp(al_sym("buf_v"), al_sym("val")),
      sexp(al_sym("off_v"), al_sym("val")),
      sexp(al_sym("len_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("bw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("buf_v")))),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("bw"), int64_t{7}), int64_t{5}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1f_bad_u8v")),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("seed_v")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("len_v")), int64_t{7}),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_num"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("vp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("bw"), int64_t{5}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{0}),
              int64_t{248}
            ),
            int64_t{248}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1f_bad_u8v")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("vlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{8})
            ),
            sexp(
              al_sym("seed"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("seed_v")), int64_t{3})
            ),
            sexp(
              al_sym("off"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3})
            ),
            sexp(
              al_sym("blen"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("len_v")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("off"), int64_t{0}),
              sexp(al_sym("<"), al_sym("blen"), int64_t{0}),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("off"), al_sym("blen")), al_sym("vlen"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("base"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), al_sym("bw"), int64_t{5}),
                  int64_t{16},
                  al_sym("off")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("blen"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("fix-word"),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("and"), al_sym("seed"), int64_t{4294967295LL}),
                    int64_t{3}
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("crc"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_crc32c_raw", al_sym("seed"), al_sym("base"), al_sym("blen"))
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("crc"), int64_t{3}))
              )
            )
          )
        )
      )
    )
  );
}

/// Pure CRC32C builtin for str: (crc32c-str seed s off len) -> i64.
[[nodiscard]] AlVal xa_air_rt_w1f_crc32c_str_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_crc32c_str",
    sexp(
      sexp(al_sym("seed_v"), al_sym("val")),
      sexp(al_sym("s_v"), al_sym("val")),
      sexp(al_sym("off_v"), al_sym("val")),
      sexp(al_sym("len_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s_v")))),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{2}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_str"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("seed_v")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("len_v")), int64_t{7}),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_num"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("sw"), int64_t{2}))
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
          ),
          sexp(
            al_sym("seed"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("seed_v")), int64_t{3})
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3})
          ),
          sexp(
            al_sym("blen"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("len_v")), int64_t{3})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("off"), int64_t{0}),
            sexp(al_sym("<"), al_sym("blen"), int64_t{0}),
            sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("off"), al_sym("blen")), al_sym("slen"))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("base"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), al_sym("sw"), int64_t{2}),
                int64_t{16},
                al_sym("off")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("blen"), int64_t{0}),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("fix-word"),
                sexp(
                  al_sym("shl"),
                  sexp(al_sym("and"), al_sym("seed"), int64_t{4294967295LL}),
                  int64_t{3}
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("crc"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_crc32c_raw", al_sym("seed"), al_sym("base"), al_sym("blen"))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("crc"), int64_t{3}))
            )
          )
        )
      )
    )
  );
}

/// Fold 8 reflected IEEE 802.3 CRC-32 (polynomial 0xEDB88320) shift steps into c, for build-time tables.
[[nodiscard]] AlVal xa_air_rt_w1f_crc_ieee_steps(auto c, auto k) {
  if (k >= int64_t{8}) {
    return c;
  } else {
    return xa_air_rt_w1f_crc_ieee_steps(
      al_if(((c & int64_t{1}) == int64_t{1}), [&]() { return (al_shr(c, int64_t{1}) ^ int64_t{3988292384LL}); }, [&]() { return al_shr(c, int64_t{1}); }),
      al_fx_add(k, int64_t{1})
    );
  }
}

/// Build the 256-entry base IEEE CRC-32 table T0 (byte -> CRC) as a list, accumulating in reverse.
[[nodiscard]] AlVal xa_air_rt_w1f_crc_ieee_t0(auto i, auto acc) {
  if (i >= int64_t{256}) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_w1f_crc_ieee_t0(
      al_fx_add(i, int64_t{1}),
      al_cons(xa_air_rt_w1f_crc_ieee_steps(i, int64_t{0}), acc)
    );
  }
}

/// Return the compact 1 KiB IEEE CRC-32 table T0 (256 LE u32s) for wasm32 so web/WASI bundles stay lean.
[[nodiscard]] AlVal xa_air_rt_w1f_crc_ieee_t0_bytes() {
  return al_reverse(xa_air_rt_w1f_crc_le_bytes(xa_air_rt_w1f_crc_ieee_t0(int64_t{0}, nullptr), nullptr));
}

/// Return the 8 KiB slicing-by-8 IEEE CRC-32 table (T0..T7, 256 LE u32 each) for the native portable fallback.
[[nodiscard]] AlVal xa_air_rt_w1f_crc_ieee_s8_bytes() {
  const auto t0 = xa_air_rt_w1f_crc_ieee_t0(int64_t{0}, nullptr);
  const auto t0v = al_vec_from_list(t0);
  const auto t1 = xa_air_rt_w1f_crc_next(t0, t0v, nullptr);
  const auto t2 = xa_air_rt_w1f_crc_next(t1, t0v, nullptr);
  const auto t3 = xa_air_rt_w1f_crc_next(t2, t0v, nullptr);
  const auto t4 = xa_air_rt_w1f_crc_next(t3, t0v, nullptr);
  const auto t5 = xa_air_rt_w1f_crc_next(t4, t0v, nullptr);
  const auto t6 = xa_air_rt_w1f_crc_next(t5, t0v, nullptr);
  const auto t7 = xa_air_rt_w1f_crc_next(t6, t0v, nullptr);
  [[maybe_unused]] const auto _x_th_1 = nullptr;
  [[maybe_unused]] const auto _x_th_2 = xa_air_rt_w1f_crc_le_bytes(t0, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_air_rt_w1f_crc_le_bytes(t1, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_air_rt_w1f_crc_le_bytes(t2, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_air_rt_w1f_crc_le_bytes(t3, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_air_rt_w1f_crc_le_bytes(t4, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_air_rt_w1f_crc_le_bytes(t5, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_air_rt_w1f_crc_le_bytes(t6, _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_air_rt_w1f_crc_le_bytes(t7, _x_th_8);
  return al_reverse(_x_th_9);
}

/// Hardware leaf stubs for IEEE CRC-32 and Adler-32: replaced by hand-assembled PCLMULQDQ / AVX2 / SSSE3 leaves on
/// x86-64 SysV (`x64-hw-leaf`) and PMULL / NEON leaves on AArch64 (`a64-media-hw`); portable stubs elsewhere.
[[nodiscard]] AlVal xa_air_rt_w1f_media_hw_probe_routine() {
  return sexp(
    al_sym("routine"),
    "rt_media_hw_probe",
    sexp(sexp(al_sym("envp"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(
      al_sym("attrs"),
      al_sym("noguard"),
      al_sym("noinline"),
      al_sym("x64-hw-leaf"),
      al_sym("a64-media-hw")
    ),
    sexp(al_sym("ret"), int64_t{1})
  );
}

/// Hardware IEEE CRC-32 leaf stub (len >= 16): PCLMULQDQ / VPCLMULQDQ on x86-64 SysV, PMULL on AArch64.
[[nodiscard]] AlVal xa_air_rt_w1f_crc32_ieee_hw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_crc32_ieee_hw",
    sexp(
      sexp(al_sym("seed"), al_sym("i64")),
      sexp(al_sym("base"), al_sym("i64")),
      sexp(al_sym("len"), al_sym("i64")),
      sexp(al_sym("mode"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(
      al_sym("attrs"),
      al_sym("noguard"),
      al_sym("noinline"),
      al_sym("x64-hw-leaf"),
      al_sym("a64-media-hw")
    ),
    sexp(al_sym("ret"), int64_t{0})
  );
}

/// Hardware Adler-32 leaf stub (len % 32 == 0 for AVX2 mode 2; len % 16 == 0 for SSSE3/NEON mode 1).
[[nodiscard]] AlVal xa_air_rt_w1f_adler32_hw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_adler32_hw",
    sexp(
      sexp(al_sym("state"), al_sym("i64")),
      sexp(al_sym("base"), al_sym("i64")),
      sexp(al_sym("len"), al_sym("i64")),
      sexp(al_sym("mode"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(
      al_sym("attrs"),
      al_sym("noguard"),
      al_sym("noinline"),
      al_sym("x64-hw-leaf"),
      al_sym("a64-media-hw")
    ),
    sexp(al_sym("ret"), int64_t{0})
  );
}

/// Lazy cached media hardware feature flags: on native targets bit 0 = probed, bit 1 = PCLMULQDQ/PMULL CRC-32,
/// bit 2 = AVX2/NEON Adler-32/R4, bit 3 = SSSE3 Adler-32/R4/CRC-32 tail, bit 4 = VPCLMULQDQ+AVX2 CRC-32
/// (honors ALIEN_NO_HW_MEDIA=1/2/3; uses acquire/release for thread-safe --lib init). On wasm32 returns
/// rt_media_hw_probe(0): 1 when SIMD128 R4 leaves are enabled (default), 0 under --wasm-no-simd.
[[nodiscard]] AlVal xa_air_rt_w1f_media_hw_flags_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_media_hw_flags",
    nullptr,
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("impl"),
      sexp(
        al_sym("wasm32"),
        sexp(al_sym("ret"), sexp(al_sym("call"), "rt_media_hw_probe", int64_t{0}))
      ),
      sexp(al_sym("windows"), sexp(al_sym("ret"), int64_t{1})),
      sexp(al_sym("freestanding"), sexp(al_sym("ret"), int64_t{1})),
      sexp(
        al_sym("apple"),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("p"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_media_hw_flags"))
            ),
            sexp(
              al_sym("f"),
              al_sym("i64"),
              sexp(al_sym("load-acq"), al_sym("i64"), al_sym("p"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("f"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("f"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("p_no"),
                al_sym("i64"),
                sexp(
                  al_sym("call-ext-raw"),
                  "getenv",
                  int64_t{0},
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1f_no_hw_media")),
                    int64_t{14}
                  )
                )
              ),
              sexp(
                al_sym("dis"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("p_no"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p_no")), int64_t{0})
                      ),
                      int64_t{49}
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p_no")), int64_t{1})
                      ),
                      int64_t{0}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("v"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("dis"), int64_t{1}),
                  int64_t{1},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                    int64_t{7},
                    int64_t{1}
                  )
                )
              )
            ),
            sexp(al_sym("store-rel"), al_sym("i64"), al_sym("p"), int64_t{0}, al_sym("v")),
            sexp(al_sym("ret"), al_sym("v"))
          )
        )
      ),
      sexp(
        al_sym("static"),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("p"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_media_hw_flags"))
            ),
            sexp(
              al_sym("f"),
              al_sym("i64"),
              sexp(al_sym("load-acq"), al_sym("i64"), al_sym("p"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("f"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("f"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("v"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_media_hw_probe",
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_envp")),
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(al_sym("store-rel"), al_sym("i64"), al_sym("p"), int64_t{0}, al_sym("v")),
            sexp(al_sym("ret"), al_sym("v"))
          )
        )
      ),
      sexp(
        al_sym("aarch64"),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("p"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_media_hw_flags"))
            ),
            sexp(
              al_sym("f"),
              al_sym("i64"),
              sexp(al_sym("load-acq"), al_sym("i64"), al_sym("p"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("f"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("f"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("envp"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_envp")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("v"), al_sym("i64"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("envp"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("v"),
                sexp(al_sym("call"), "rt_media_hw_probe", al_sym("envp"))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("p_no"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "getenv",
                      int64_t{0},
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1f_no_hw_media")),
                        int64_t{14}
                      )
                    )
                  ),
                  sexp(
                    al_sym("dis"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("p_no"), int64_t{0}),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p_no")), int64_t{0})
                          ),
                          int64_t{49}
                        ),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p_no")), int64_t{1})
                          ),
                          int64_t{0}
                        )
                      ),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("dis"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("hw"),
                        al_sym("i64"),
                        sexp(al_sym("call-ext-raw"), "getauxval", int64_t{0}, int64_t{16})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("=="), al_sym("hw"), int64_t{0}),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{2}), int64_t{0})
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("v"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{16}), int64_t{0}),
                          int64_t{7},
                          int64_t{5}
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("store-rel"), al_sym("i64"), al_sym("p"), int64_t{0}, al_sym("v")),
            sexp(al_sym("ret"), al_sym("v"))
          )
        )
      ),
      sexp(
        al_sym("portable"),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("p"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_media_hw_flags"))
            ),
            sexp(
              al_sym("f"),
              al_sym("i64"),
              sexp(al_sym("load-acq"), al_sym("i64"), al_sym("p"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("f"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("f"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("envp"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_envp")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("v"), al_sym("i64"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("envp"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("v"),
                sexp(al_sym("call"), "rt_media_hw_probe", al_sym("envp"))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("p_no"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "getenv",
                      int64_t{0},
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1f_no_hw_media")),
                        int64_t{14}
                      )
                    )
                  ),
                  sexp(
                    al_sym("c0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("p_no"), int64_t{0}),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p_no")), int64_t{0})
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("c1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym(">="), al_sym("c0"), int64_t{49}),
                        sexp(al_sym("<="), al_sym("c0"), int64_t{51})
                      ),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p_no")), int64_t{1})
                      ),
                      int64_t{1}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("c0"), int64_t{49}),
                    sexp(al_sym("=="), al_sym("c1"), int64_t{0})
                  ),
                  sexp(al_sym("set!"), al_sym("v"), int64_t{1}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("call"), "rt_media_hw_probe", int64_t{0}))),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("c0"), int64_t{50}),
                        sexp(al_sym("=="), al_sym("c1"), int64_t{0})
                      ),
                      sexp(al_sym("set!"), al_sym("v"), sexp(al_sym("and"), al_sym("hw"), int64_t{-21})),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("=="), al_sym("c0"), int64_t{51}),
                          sexp(al_sym("=="), al_sym("c1"), int64_t{0})
                        ),
                        sexp(al_sym("set!"), al_sym("v"), sexp(al_sym("and"), al_sym("hw"), int64_t{-17})),
                        sexp(al_sym("set!"), al_sym("v"), al_sym("hw"))
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("store-rel"), al_sym("i64"), al_sym("p"), int64_t{0}, al_sym("v")),
            sexp(al_sym("ret"), al_sym("v"))
          )
        )
      )
    )
  );
}

/// Portable IEEE 802.3 CRC-32 over raw bytes: compact 1 KiB T0 table on wasm32 (4-byte unrolled Sarwate loop),
/// 8 KiB slicing-by-8 table on native targets, followed by a byte tail loop.
[[nodiscard]] AlVal xa_air_rt_w1f_crc32_ieee_sw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_crc32_ieee_sw",
    sexp(
      sexp(al_sym("seed"), al_sym("i64")),
      sexp(al_sym("base"), al_sym("i64")),
      sexp(al_sym("len"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("impl"),
      sexp(
        al_sym("wasm32"),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("crc"),
              al_sym("i64"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("and"), al_sym("seed"), int64_t{4294967295LL}),
                int64_t{4294967295LL}
              )
            ),
            sexp(
              al_sym("tab"),
              al_sym("i64"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1f_crc32_ieee_t0"))
            ),
            sexp(al_sym("p"), al_sym("i64"), al_sym("base")),
            sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("base"), al_sym("len"))),
            sexp(al_sym("lim4"), al_sym("i64"), sexp(al_sym("-"), al_sym("end"), int64_t{3}))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("p"), al_sym("lim4")),
            sexp(
              al_sym("set!"),
              al_sym("crc"),
              sexp(
                al_sym("xor"),
                al_sym("crc"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("crc"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("shr"), al_sym("crc"), int64_t{8}),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("tab")),
                    sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("crc"), int64_t{255}), int64_t{2})
                  )
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("crc"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("shr"), al_sym("crc"), int64_t{8}),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("tab")),
                    sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("crc"), int64_t{255}), int64_t{2})
                  )
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("crc"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("shr"), al_sym("crc"), int64_t{8}),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("tab")),
                    sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("crc"), int64_t{255}), int64_t{2})
                  )
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("crc"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("shr"), al_sym("crc"), int64_t{8}),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("tab")),
                    sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("crc"), int64_t{255}), int64_t{2})
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{4}))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("p"), al_sym("end")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("b"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("crc"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("shr"), al_sym("crc"), int64_t{8}),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("tab")),
                      sexp(
                        al_sym("shl"),
                        sexp(al_sym("and"), sexp(al_sym("xor"), al_sym("crc"), al_sym("b")), int64_t{255}),
                        int64_t{2}
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("and"), al_sym("crc"), int64_t{4294967295LL}),
              int64_t{4294967295LL}
            )
          )
        )
      ),
      sexp(
        al_sym("portable"),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("crc"),
              al_sym("i64"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("and"), al_sym("seed"), int64_t{4294967295LL}),
                int64_t{4294967295LL}
              )
            ),
            sexp(
              al_sym("tbase"),
              al_sym("i64"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1f_crc32_ieee_s8"))
            ),
            sexp(al_sym("p"), al_sym("i64"), al_sym("base")),
            sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("base"), al_sym("len"))),
            sexp(al_sym("lim8"), al_sym("i64"), sexp(al_sym("-"), al_sym("end"), int64_t{7}))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("p"), al_sym("lim8")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("w"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
                ),
                sexp(
                  al_sym("lo"),
                  al_sym("i64"),
                  sexp(
                    al_sym("xor"),
                    al_sym("crc"),
                    sexp(al_sym("and"), al_sym("w"), int64_t{4294967295LL})
                  )
                ),
                sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("shr"), al_sym("w"), int64_t{32})),
                sexp(
                  al_sym("c7"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(
                          al_sym("+"),
                          al_sym("tbase"),
                          sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("lo"), int64_t{255}), int64_t{2})
                        )
                      ),
                      int64_t{7168}
                    )
                  )
                ),
                sexp(
                  al_sym("c6"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(
                          al_sym("+"),
                          al_sym("tbase"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("lo"), int64_t{8}), int64_t{255}),
                            int64_t{2}
                          )
                        )
                      ),
                      int64_t{6144}
                    )
                  )
                ),
                sexp(
                  al_sym("c5"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(
                          al_sym("+"),
                          al_sym("tbase"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("lo"), int64_t{16}), int64_t{255}),
                            int64_t{2}
                          )
                        )
                      ),
                      int64_t{5120}
                    )
                  )
                ),
                sexp(
                  al_sym("c4"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(
                          al_sym("+"),
                          al_sym("tbase"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("lo"), int64_t{24}), int64_t{255}),
                            int64_t{2}
                          )
                        )
                      ),
                      int64_t{4096}
                    )
                  )
                ),
                sexp(
                  al_sym("c3"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(
                          al_sym("+"),
                          al_sym("tbase"),
                          sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("hi"), int64_t{255}), int64_t{2})
                        )
                      ),
                      int64_t{3072}
                    )
                  )
                ),
                sexp(
                  al_sym("c2"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(
                          al_sym("+"),
                          al_sym("tbase"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("hi"), int64_t{8}), int64_t{255}),
                            int64_t{2}
                          )
                        )
                      ),
                      int64_t{2048}
                    )
                  )
                ),
                sexp(
                  al_sym("c1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(
                          al_sym("+"),
                          al_sym("tbase"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("hi"), int64_t{16}), int64_t{255}),
                            int64_t{2}
                          )
                        )
                      ),
                      int64_t{1024}
                    )
                  )
                ),
                sexp(
                  al_sym("c0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(
                          al_sym("+"),
                          al_sym("tbase"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("hi"), int64_t{24}), int64_t{255}),
                            int64_t{2}
                          )
                        )
                      ),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("crc"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("xor"), al_sym("c7"), al_sym("c6")),
                    sexp(al_sym("xor"), al_sym("c5"), al_sym("c4"))
                  ),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("xor"), al_sym("c3"), al_sym("c2")),
                    sexp(al_sym("xor"), al_sym("c1"), al_sym("c0"))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{8}))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("p"), al_sym("end")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("b"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("crc"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("shr"), al_sym("crc"), int64_t{8}),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(
                          al_sym("+"),
                          al_sym("tbase"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("and"), sexp(al_sym("xor"), al_sym("crc"), al_sym("b")), int64_t{255}),
                            int64_t{2}
                          )
                        )
                      ),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("and"), al_sym("crc"), int64_t{4294967295LL}),
              int64_t{4294967295LL}
            )
          )
        )
      )
    )
  );
}

/// Cold slow-path dispatcher for IEEE CRC-32: initializes shared `rt_media_hw_flags` on first call,
/// handles AArch64 PMULL / PCLMULQDQ-without-SSSE3 (`n16` + SW remainder), or falls back to SW.
[[nodiscard]] AlVal xa_air_rt_w1f_crc32_ieee_raw_slow_routine() {
  return sexp(
    al_sym("routine"),
    "rt_crc32_ieee_raw_slow",
    sexp(
      sexp(al_sym("seed"), al_sym("i64")),
      sexp(al_sym("base"), al_sym("i64")),
      sexp(al_sym("len"), al_sym("i64")),
      sexp(al_sym("f"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("f"), int64_t{0}),
      sexp(al_sym("set!"), al_sym("f"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("f"), int64_t{10}), int64_t{10}),
      sexp(
        al_sym("tailcall"),
        "rt_crc32_ieee_hw",
        sexp(al_sym("and"), al_sym("seed"), int64_t{4294967295LL}),
        al_sym("base"),
        al_sym("len"),
        al_sym("f")
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("f"), int64_t{2}), int64_t{0}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("n16"), al_sym("i64"), sexp(al_sym("and"), al_sym("len"), int64_t{-16})),
          sexp(
            al_sym("crc"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_crc32_ieee_hw",
              sexp(al_sym("and"), al_sym("seed"), int64_t{4294967295LL}),
              al_sym("base"),
              al_sym("n16"),
              al_sym("f")
            )
          ),
          sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("len"), al_sym("n16")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("rem"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("crc"))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_crc32_ieee_sw",
          al_sym("crc"),
          sexp(al_sym("+"), al_sym("base"), al_sym("n16")),
          al_sym("rem")
        )
      )
    ),
    sexp(
      al_sym("tailcall"),
      "rt_crc32_ieee_sw",
      al_sym("seed"),
      al_sym("base"),
      al_sym("len")
    )
  );
}

/// IEEE CRC-32 dispatcher over raw bytes: hardware PCLMULQDQ/VPCLMULQDQ or PMULL leaf for >= 16 B spans.
/// Pure tailcall-only hot path reads shared `rt_media_hw_flags` directly with zero frame or spills when
/// PCLMULQDQ+SSSE3 are cached; cold init, AArch64 PMULL, and SW fallback tailcall `rt_crc32_ieee_raw_slow`.
[[nodiscard]] AlVal xa_air_rt_w1f_crc32_ieee_raw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_crc32_ieee_raw",
    sexp(
      sexp(al_sym("seed"), al_sym("i64")),
      sexp(al_sym("base"), al_sym("i64")),
      sexp(al_sym("len"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("impl"),
      sexp(
        al_sym("wasm32"),
        sexp(
          al_sym("tailcall"),
          "rt_crc32_ieee_sw",
          al_sym("seed"),
          al_sym("base"),
          al_sym("len")
        )
      ),
      sexp(
        al_sym("windows"),
        sexp(
          al_sym("tailcall"),
          "rt_crc32_ieee_sw",
          al_sym("seed"),
          al_sym("base"),
          al_sym("len")
        )
      ),
      sexp(
        al_sym("portable"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("len"), int64_t{16}),
          sexp(
            al_sym("tailcall"),
            "rt_crc32_ieee_sw",
            al_sym("seed"),
            al_sym("base"),
            al_sym("len")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("f"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_media_hw_flags")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("f"), int64_t{10}), int64_t{10}),
            sexp(
              al_sym("tailcall"),
              "rt_crc32_ieee_hw",
              sexp(al_sym("and"), al_sym("seed"), int64_t{4294967295LL}),
              al_sym("base"),
              al_sym("len"),
              al_sym("f")
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_crc32_ieee_raw_slow",
            al_sym("seed"),
            al_sym("base"),
            al_sym("len"),
            al_sym("f")
          )
        )
      )
    )
  );
}

/// Cold sandbox-budget helper for IEEE CRC-32 builtins (keeps the normal hot path frameless / zero-spill).
[[nodiscard]] AlVal xa_air_rt_w1f_crc32_ieee_sb_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_crc32_ieee_sb",
    sexp(
      sexp(al_sym("seed"), al_sym("i64")),
      sexp(al_sym("base"), al_sym("i64")),
      sexp(al_sym("blen"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline")),
    sexp(
      al_sym("call-void"),
      "rt_w1d_sb_charge",
      sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("blen"), int64_t{6}))
    ),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("fix-word"),
        sexp(
          al_sym("shl"),
          sexp(
            al_sym("call"),
            "rt_crc32_ieee_raw",
            al_sym("seed"),
            al_sym("base"),
            al_sym("blen")
          ),
          int64_t{3}
        )
      )
    )
  );
}

/// Pure IEEE 802.3 CRC-32 builtin for u8-vec: (crc32-ieee-u8-vec seed buf off len) -> i64.
[[nodiscard]] AlVal xa_air_rt_w1f_crc32_ieee_u8_vec_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_crc32_ieee_u8_vec",
    sexp(
      sexp(al_sym("seed_v"), al_sym("val")),
      sexp(al_sym("buf_v"), al_sym("val")),
      sexp(al_sym("off_v"), al_sym("val")),
      sexp(al_sym("len_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("bw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("buf_v")))),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("bw"), int64_t{7}), int64_t{5}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1f_bad_u8v")),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("vp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("bw"), int64_t{5}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{0}),
              int64_t{248}
            ),
            int64_t{248}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1f_bad_u8v")),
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
                al_sym("or"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("seed_v")),
                  sexp(al_sym("val->i64"), al_sym("off_v"))
                ),
                sexp(al_sym("val->i64"), al_sym("len_v"))
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("vlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{8})
            ),
            sexp(
              al_sym("seed"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("seed_v")), int64_t{3})
            ),
            sexp(
              al_sym("off"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3})
            ),
            sexp(
              al_sym("blen"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("len_v")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), sexp(al_sym("or"), al_sym("off"), al_sym("blen")), int64_t{0}),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("off"), al_sym("blen")), al_sym("vlen"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("blen"), int64_t{0}),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("fix-word"),
                sexp(
                  al_sym("shl"),
                  sexp(al_sym("and"), al_sym("seed"), int64_t{4294967295LL}),
                  int64_t{3}
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("base"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), al_sym("bw"), int64_t{5}),
                  int64_t{16},
                  al_sym("off")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("tailcall"),
                "rt_w1f_crc32_ieee_sb",
                al_sym("seed"),
                al_sym("base"),
                al_sym("blen")
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("fix-word"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("call"),
                    "rt_crc32_ieee_raw",
                    al_sym("seed"),
                    al_sym("base"),
                    al_sym("blen")
                  ),
                  int64_t{3}
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Pure IEEE 802.3 CRC-32 builtin for str: (crc32-ieee-str seed s off len) -> i64.
[[nodiscard]] AlVal xa_air_rt_w1f_crc32_ieee_str_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_crc32_ieee_str",
    sexp(
      sexp(al_sym("seed_v"), al_sym("val")),
      sexp(al_sym("s_v"), al_sym("val")),
      sexp(al_sym("off_v"), al_sym("val")),
      sexp(al_sym("len_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s_v")))),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{2}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_str"),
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
              al_sym("or"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("seed_v")),
                sexp(al_sym("val->i64"), al_sym("off_v"))
              ),
              sexp(al_sym("val->i64"), al_sym("len_v"))
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_num"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("sw"), int64_t{2}))
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
          ),
          sexp(
            al_sym("seed"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("seed_v")), int64_t{3})
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3})
          ),
          sexp(
            al_sym("blen"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("len_v")), int64_t{3})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), sexp(al_sym("or"), al_sym("off"), al_sym("blen")), int64_t{0}),
            sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("off"), al_sym("blen")), al_sym("slen"))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("blen"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("and"), al_sym("seed"), int64_t{4294967295LL}),
                int64_t{3}
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("base"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), al_sym("sw"), int64_t{2}),
                int64_t{16},
                al_sym("off")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("tailcall"),
              "rt_w1f_crc32_ieee_sb",
              al_sym("seed"),
              al_sym("base"),
              al_sym("blen")
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("call"),
                  "rt_crc32_ieee_raw",
                  al_sym("seed"),
                  al_sym("base"),
                  al_sym("blen")
                ),
                int64_t{3}
              )
            )
          )
        )
      )
    )
  );
}

/// Portable RFC 1950 Adler-32 over raw bytes with NMAX=5552 deferred modulo and 16-byte unrolled inner loop.
[[nodiscard]] AlVal xa_air_rt_w1f_adler32_sw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_adler32_sw",
    sexp(
      sexp(al_sym("state"), al_sym("i64")),
      sexp(al_sym("base"), al_sym("i64")),
      sexp(al_sym("len"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("and"), al_sym("state"), int64_t{65535})),
        sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("shr"), al_sym("state"), int64_t{16})),
        sexp(al_sym("p"), al_sym("i64"), al_sym("base")),
        sexp(al_sym("rem"), al_sym("i64"), al_sym("len"))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("k"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("rem"), int64_t{5552}),
                al_sym("rem"),
                int64_t{5552}
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), al_sym("k"))),
          sexp(
            al_sym("while"),
            sexp(al_sym(">="), al_sym("k"), int64_t{16}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("q"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))),
              sexp(
                al_sym("set!"),
                al_sym("a"),
                sexp(
                  al_sym("+"),
                  al_sym("a"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("q"), int64_t{0})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), al_sym("a"))),
              sexp(
                al_sym("set!"),
                al_sym("a"),
                sexp(
                  al_sym("+"),
                  al_sym("a"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("q"), int64_t{1})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), al_sym("a"))),
              sexp(
                al_sym("set!"),
                al_sym("a"),
                sexp(
                  al_sym("+"),
                  al_sym("a"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("q"), int64_t{2})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), al_sym("a"))),
              sexp(
                al_sym("set!"),
                al_sym("a"),
                sexp(
                  al_sym("+"),
                  al_sym("a"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("q"), int64_t{3})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), al_sym("a"))),
              sexp(
                al_sym("set!"),
                al_sym("a"),
                sexp(
                  al_sym("+"),
                  al_sym("a"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("q"), int64_t{4})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), al_sym("a"))),
              sexp(
                al_sym("set!"),
                al_sym("a"),
                sexp(
                  al_sym("+"),
                  al_sym("a"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("q"), int64_t{5})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), al_sym("a"))),
              sexp(
                al_sym("set!"),
                al_sym("a"),
                sexp(
                  al_sym("+"),
                  al_sym("a"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("q"), int64_t{6})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), al_sym("a"))),
              sexp(
                al_sym("set!"),
                al_sym("a"),
                sexp(
                  al_sym("+"),
                  al_sym("a"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("q"), int64_t{7})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), al_sym("a"))),
              sexp(
                al_sym("set!"),
                al_sym("a"),
                sexp(
                  al_sym("+"),
                  al_sym("a"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("q"), int64_t{8})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), al_sym("a"))),
              sexp(
                al_sym("set!"),
                al_sym("a"),
                sexp(
                  al_sym("+"),
                  al_sym("a"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("q"), int64_t{9})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), al_sym("a"))),
              sexp(
                al_sym("set!"),
                al_sym("a"),
                sexp(
                  al_sym("+"),
                  al_sym("a"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("q"), int64_t{10})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), al_sym("a"))),
              sexp(
                al_sym("set!"),
                al_sym("a"),
                sexp(
                  al_sym("+"),
                  al_sym("a"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("q"), int64_t{11})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), al_sym("a"))),
              sexp(
                al_sym("set!"),
                al_sym("a"),
                sexp(
                  al_sym("+"),
                  al_sym("a"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("q"), int64_t{12})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), al_sym("a"))),
              sexp(
                al_sym("set!"),
                al_sym("a"),
                sexp(
                  al_sym("+"),
                  al_sym("a"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("q"), int64_t{13})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), al_sym("a"))),
              sexp(
                al_sym("set!"),
                al_sym("a"),
                sexp(
                  al_sym("+"),
                  al_sym("a"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("q"), int64_t{14})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), al_sym("a"))),
              sexp(
                al_sym("set!"),
                al_sym("a"),
                sexp(
                  al_sym("+"),
                  al_sym("a"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("q"), int64_t{15})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), al_sym("a")))
            ),
            sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{16}))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("k"), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("a"),
              sexp(
                al_sym("+"),
                al_sym("a"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), al_sym("a"))),
            sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1})),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
          ),
          sexp(al_sym("set!"), al_sym("a"), sexp(al_sym("urem"), al_sym("a"), int64_t{65521})),
          sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("urem"), al_sym("b"), int64_t{65521}))
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("b"), int64_t{16}), al_sym("a"))
      )
    )
  );
}

/// Adler-32 dispatcher over raw bytes: AVX2 32B/iter or SSSE3 16B/iter on x86-64 SysV, NEON 16B/iter on AArch64,
/// and portable 16-unrolled NMAX=5552 loop for tails and other targets.
[[nodiscard]] AlVal xa_air_rt_w1f_adler32_raw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_adler32_raw",
    sexp(
      sexp(al_sym("state"), al_sym("i64")),
      sexp(al_sym("base"), al_sym("i64")),
      sexp(al_sym("len"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("impl"),
      sexp(
        al_sym("wasm32"),
        sexp(
          al_sym("tailcall"),
          "rt_adler32_sw",
          al_sym("state"),
          al_sym("base"),
          al_sym("len")
        )
      ),
      sexp(
        al_sym("windows"),
        sexp(
          al_sym("tailcall"),
          "rt_adler32_sw",
          al_sym("state"),
          al_sym("base"),
          al_sym("len")
        )
      ),
      sexp(
        al_sym("aarch64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("len"), int64_t{16}),
          sexp(
            al_sym("tailcall"),
            "rt_adler32_sw",
            al_sym("state"),
            al_sym("base"),
            al_sym("len")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("f"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("f"), int64_t{4}), int64_t{0}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("n16"), al_sym("i64"), sexp(al_sym("and"), al_sym("len"), int64_t{-16})),
                sexp(
                  al_sym("st"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_adler32_hw",
                    al_sym("state"),
                    al_sym("base"),
                    al_sym("n16"),
                    int64_t{1}
                  )
                ),
                sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("len"), al_sym("n16")))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rem"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("st"))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_adler32_sw",
                al_sym("st"),
                sexp(al_sym("+"), al_sym("base"), al_sym("n16")),
                al_sym("rem")
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_adler32_sw",
            al_sym("state"),
            al_sym("base"),
            al_sym("len")
          )
        )
      ),
      sexp(
        al_sym("portable"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("len"), int64_t{16}),
          sexp(
            al_sym("tailcall"),
            "rt_adler32_sw",
            al_sym("state"),
            al_sym("base"),
            al_sym("len")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("f"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("f"), int64_t{4}), int64_t{0}),
              sexp(al_sym(">="), al_sym("len"), int64_t{32})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("n32"), al_sym("i64"), sexp(al_sym("and"), al_sym("len"), int64_t{-32})),
                sexp(
                  al_sym("st"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_adler32_hw",
                    al_sym("state"),
                    al_sym("base"),
                    al_sym("n32"),
                    int64_t{2}
                  )
                ),
                sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("len"), al_sym("n32")))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rem"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("st"))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_adler32_sw",
                al_sym("st"),
                sexp(al_sym("+"), al_sym("base"), al_sym("n32")),
                al_sym("rem")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("f"), int64_t{8}), int64_t{0}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("n16"), al_sym("i64"), sexp(al_sym("and"), al_sym("len"), int64_t{-16})),
                sexp(
                  al_sym("st"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_adler32_hw",
                    al_sym("state"),
                    al_sym("base"),
                    al_sym("n16"),
                    int64_t{1}
                  )
                ),
                sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("len"), al_sym("n16")))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rem"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("st"))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_adler32_sw",
                al_sym("st"),
                sexp(al_sym("+"), al_sym("base"), al_sym("n16")),
                al_sym("rem")
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_adler32_sw",
            al_sym("state"),
            al_sym("base"),
            al_sym("len")
          )
        )
      )
    )
  );
}

/// Pure RFC 1950 Adler-32 update builtin for str and u8-vec slices: (adler32-update adler s off len) -> i64.
/// Validates canonical state (a, b in 0..65520, no stray high bits) and bounds even when len == 0.
[[nodiscard]] AlVal xa_air_rt_w1f_adler32_update_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_adler32_update",
    sexp(
      sexp(al_sym("adler_v"), al_sym("val")),
      sexp(al_sym("s_v"), al_sym("val")),
      sexp(al_sym("off_v"), al_sym("val")),
      sexp(al_sym("len_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s_v"))),
        sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("sw"), int64_t{7})),
        sexp(al_sym("slen"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("poff"), al_sym("i64"), int64_t{14})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
        sexp(
          al_sym("set!"),
          al_sym("slen"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("sw"), int64_t{2})),
            int64_t{8}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("sw"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{248}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("slen"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("sw"), int64_t{5})),
                int64_t{8}
              )
            ),
            sexp(al_sym("set!"), al_sym("poff"), int64_t{11})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_type"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("adler_v")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("len_v")), int64_t{7}),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_num"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("state"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("adler_v")), int64_t{3})
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3})
          ),
          sexp(
            al_sym("blen"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("len_v")), int64_t{3})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u>"), al_sym("state"), int64_t{4294967295LL}),
            sexp(al_sym(">="), sexp(al_sym("and"), al_sym("state"), int64_t{65535}), int64_t{65521}),
            sexp(al_sym(">="), sexp(al_sym("shr"), al_sym("state"), int64_t{16}), int64_t{65521})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "rt_d_w1f_bad_adler_state")
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("off"), int64_t{0}),
            sexp(al_sym("<"), al_sym("blen"), int64_t{0}),
            sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("off"), al_sym("blen")), al_sym("slen"))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("blen"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("adler_v"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("blen"), int64_t{6}))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("base"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s_v")), al_sym("poff")),
                al_sym("off")
              )
            ),
            sexp(
              al_sym("res"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_adler32_raw", al_sym("state"), al_sym("base"), al_sym("blen"))
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("res"), int64_t{3}))
          )
        )
      )
    )
  );
}

/// Pure RFC 1950 Adler-32 combine builtin: (adler32-combine adler1 adler2 len2) -> i64.
/// Requires canonical adler1/adler2 (a, b in 0..65520) and non-negative fixnum len2 (no 0xffffffff sentinel).
[[nodiscard]] AlVal xa_air_rt_w1f_adler32_combine_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_adler32_combine",
    sexp(
      sexp(al_sym("a1_v"), al_sym("val")),
      sexp(al_sym("a2_v"), al_sym("val")),
      sexp(al_sym("len2_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("a1_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("a2_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("len2_v")), int64_t{7}),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("s1"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("a1_v")), int64_t{3})
        ),
        sexp(
          al_sym("s2"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("a2_v")), int64_t{3})
        ),
        sexp(
          al_sym("len2"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("len2_v")), int64_t{3})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("u>"), al_sym("s1"), int64_t{4294967295LL}),
          sexp(al_sym(">="), sexp(al_sym("and"), al_sym("s1"), int64_t{65535}), int64_t{65521}),
          sexp(al_sym(">="), sexp(al_sym("shr"), al_sym("s1"), int64_t{16}), int64_t{65521}),
          sexp(al_sym("u>"), al_sym("s2"), int64_t{4294967295LL}),
          sexp(al_sym(">="), sexp(al_sym("and"), al_sym("s2"), int64_t{65535}), int64_t{65521}),
          sexp(al_sym(">="), sexp(al_sym("shr"), al_sym("s2"), int64_t{16}), int64_t{65521})
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_fatal_str",
            sexp(al_sym("data"), "rt_d_w1f_bad_adler_state")
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("len2"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_fatal_str",
            sexp(al_sym("data"), "rt_d_w1f_bad_adler_len")
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("urem"), al_sym("len2"), int64_t{65521})),
          sexp(al_sym("a1"), al_sym("i64"), sexp(al_sym("and"), al_sym("s1"), int64_t{65535})),
          sexp(
            al_sym("sum2"),
            al_sym("i64"),
            sexp(al_sym("urem"), sexp(al_sym("*"), al_sym("rem"), al_sym("a1")), int64_t{65521})
          ),
          sexp(
            al_sym("sum1"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), al_sym("a1"), sexp(al_sym("and"), al_sym("s2"), int64_t{65535})),
              int64_t{65520}
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("sum2"),
          sexp(
            al_sym("-"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("sum2"), sexp(al_sym("shr"), al_sym("s1"), int64_t{16})),
                sexp(al_sym("shr"), al_sym("s2"), int64_t{16})
              ),
              int64_t{65521}
            ),
            al_sym("rem")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("sum1"), int64_t{131042}),
          sexp(al_sym("set!"), al_sym("sum1"), sexp(al_sym("-"), al_sym("sum1"), int64_t{131042}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("sum1"), int64_t{65521}),
          sexp(al_sym("set!"), al_sym("sum1"), sexp(al_sym("-"), al_sym("sum1"), int64_t{65521}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("sum2"), int64_t{131042}),
          sexp(al_sym("set!"), al_sym("sum2"), sexp(al_sym("-"), al_sym("sum2"), int64_t{131042}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("sum2"), int64_t{65521}),
          sexp(al_sym("set!"), al_sym("sum2"), sexp(al_sym("-"), al_sym("sum2"), int64_t{65521}))
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("fix-word"),
            sexp(
              al_sym("shl"),
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("sum2"), int64_t{16}), al_sym("sum1")),
              int64_t{3}
            )
          )
        )
      )
    )
  );
}

/// Pure little-endian unsigned 16-bit load from a u8-vec: (u8-vec-u16-at v off) -> i64.
[[nodiscard]] AlVal xa_air_rt_w1f_u8_vec_u16_at_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_u8_vec_u16_at",
    sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("off"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5}),
            int64_t{248}
          ),
          int64_t{248}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wo"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("o"), al_sym("n")),
              sexp(al_sym("u>"), int64_t{2}, sexp(al_sym("-"), al_sym("n"), al_sym("o")))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i16"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("o"))),
                    int64_t{11}
                  )
                ),
                int64_t{3}
              )
            )
          )
        )
      )
    )
  );
}

/// Pure little-endian unsigned 32-bit load from a u8-vec: (u8-vec-u32-at v off) -> i64.
[[nodiscard]] AlVal xa_air_rt_w1f_u8_vec_u32_at_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_u8_vec_u32_at",
    sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("off"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5}),
            int64_t{248}
          ),
          int64_t{248}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wo"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("o"), al_sym("n")),
              sexp(al_sym("u>"), int64_t{4}, sexp(al_sym("-"), al_sym("n"), al_sym("o")))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("o"))),
                    int64_t{11}
                  )
                ),
                int64_t{3}
              )
            )
          )
        )
      )
    )
  );
}

/// Pure little-endian unsigned 56-bit load from a u8-vec: exact 4+2+1 composition so byte off+7 is never read.
[[nodiscard]] AlVal xa_air_rt_w1f_u8_vec_u56_at_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_u8_vec_u56_at",
    sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("off"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5}),
            int64_t{248}
          ),
          int64_t{248}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wo"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("o"), al_sym("n")),
              sexp(al_sym("u>"), int64_t{7}, sexp(al_sym("-"), al_sym("n"), al_sym("o")))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("p"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("o")))
              ),
              sexp(
                al_sym("lo"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{11})
                )
              ),
              sexp(
                al_sym("mid"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i16"), al_sym("p"), int64_t{15})
                )
              ),
              sexp(
                al_sym("hi"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{17})
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("fix-word"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("or"), al_sym("lo"), sexp(al_sym("shl"), al_sym("mid"), int64_t{32})),
                    sexp(al_sym("shl"), al_sym("hi"), int64_t{48})
                  ),
                  int64_t{3}
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Checked little-endian word store (width 2, 4, or 7) into a u8-vec; validates receiver, bounds, and fixnum val
/// before any copy or write. Width 7 uses exact 4+2+1 stores so byte off+7 is never touched.
[[nodiscard]] AlVal xa_air_rt_w1f_u8_set_word_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_set_word",
    sexp(
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("off"), al_sym("val")),
      sexp(al_sym("val_v"), al_sym("val")),
      sexp(al_sym("width"), al_sym("i64")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5}),
            int64_t{248}
          ),
          int64_t{248}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wo"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("o"), al_sym("n")),
              sexp(al_sym("u>"), al_sym("width"), sexp(al_sym("-"), al_sym("n"), al_sym("o")))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("val_v")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("raw"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wv"), int64_t{3})),
                sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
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
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                    ),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("obj"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("total"),
                      al_sym("i64"),
                      sexp(al_sym("and"), sexp(al_sym("+"), al_sym("n"), int64_t{23}), int64_t{-8})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1d_sb_charge",
                      sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("total"), int64_t{6}))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("obj"), sexp(al_sym("call"), "rt_alloc", al_sym("total"))),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("src"),
                        al_sym("i64"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                      )
                    ),
                    sexp(
                      al_sym("memcpy"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("obj"), int64_t{8})),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("src"), int64_t{8})),
                      sexp(al_sym("-"), al_sym("total"), int64_t{8})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("obj")),
                      int64_t{0},
                      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("total"), int64_t{8}), int64_t{248})
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("dp"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("obj"), int64_t{16}), al_sym("o"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("width"), int64_t{2}),
                  sexp(
                    al_sym("store"),
                    al_sym("i16"),
                    al_sym("dp"),
                    int64_t{0},
                    sexp(al_sym("trunc"), al_sym("i16"), al_sym("raw"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("width"), int64_t{4}),
                    sexp(
                      al_sym("store"),
                      al_sym("i32"),
                      al_sym("dp"),
                      int64_t{0},
                      sexp(al_sym("trunc"), al_sym("i32"), al_sym("raw"))
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i32"),
                        al_sym("dp"),
                        int64_t{0},
                        sexp(al_sym("trunc"), al_sym("i32"), al_sym("raw"))
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i16"),
                        al_sym("dp"),
                        int64_t{4},
                        sexp(al_sym("trunc"), al_sym("i16"), sexp(al_sym("shr"), al_sym("raw"), int64_t{32}))
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i8"),
                        al_sym("dp"),
                        int64_t{6},
                        sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("shr"), al_sym("raw"), int64_t{48}))
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("obj"), int64_t{5}))
              )
            )
          )
        )
      )
    )
  );
}

/// Shared copy-first entry for (u8-vec-set-u16 v off val).
[[nodiscard]] AlVal xa_air_rt_w1f_u8_vec_set_u16_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_u8_vec_set_u16",
    sexp(
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("off"), al_sym("val")),
      sexp(al_sym("x"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("tailcall"),
      "rt_w1f_u8_set_word",
      al_sym("v"),
      al_sym("off"),
      al_sym("x"),
      int64_t{2},
      int64_t{0}
    )
  );
}

/// Affine in-place FBIP entry for (u8-vec-set-u16 v off val).
[[nodiscard]] AlVal xa_air_rt_w1f_fbip_u8_vec_set_u16_routine() {
  return sexp(
    al_sym("routine"),
    "rt_fbip_u8_vec_set_u16",
    sexp(
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("off"), al_sym("val")),
      sexp(al_sym("x"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("tailcall"),
      "rt_w1f_u8_set_word",
      al_sym("v"),
      al_sym("off"),
      al_sym("x"),
      int64_t{2},
      int64_t{1}
    )
  );
}

/// Shared copy-first entry for (u8-vec-set-u32 v off val).
[[nodiscard]] AlVal xa_air_rt_w1f_u8_vec_set_u32_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_u8_vec_set_u32",
    sexp(
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("off"), al_sym("val")),
      sexp(al_sym("x"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("tailcall"),
      "rt_w1f_u8_set_word",
      al_sym("v"),
      al_sym("off"),
      al_sym("x"),
      int64_t{4},
      int64_t{0}
    )
  );
}

/// Affine in-place FBIP entry for (u8-vec-set-u32 v off val).
[[nodiscard]] AlVal xa_air_rt_w1f_fbip_u8_vec_set_u32_routine() {
  return sexp(
    al_sym("routine"),
    "rt_fbip_u8_vec_set_u32",
    sexp(
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("off"), al_sym("val")),
      sexp(al_sym("x"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("tailcall"),
      "rt_w1f_u8_set_word",
      al_sym("v"),
      al_sym("off"),
      al_sym("x"),
      int64_t{4},
      int64_t{1}
    )
  );
}

/// Shared copy-first entry for (u8-vec-set-u56 v off val).
[[nodiscard]] AlVal xa_air_rt_w1f_u8_vec_set_u56_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_u8_vec_set_u56",
    sexp(
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("off"), al_sym("val")),
      sexp(al_sym("x"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("tailcall"),
      "rt_w1f_u8_set_word",
      al_sym("v"),
      al_sym("off"),
      al_sym("x"),
      int64_t{7},
      int64_t{0}
    )
  );
}

/// Affine in-place FBIP entry for (u8-vec-set-u56 v off val).
[[nodiscard]] AlVal xa_air_rt_w1f_fbip_u8_vec_set_u56_routine() {
  return sexp(
    al_sym("routine"),
    "rt_fbip_u8_vec_set_u56",
    sexp(
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("off"), al_sym("val")),
      sexp(al_sym("x"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("tailcall"),
      "rt_w1f_u8_set_word",
      al_sym("v"),
      al_sym("off"),
      al_sym("x"),
      int64_t{7},
      int64_t{1}
    )
  );
}

/// SIMD non-overlapping byte copy for `u8-vec-copy` (`n >= 32`): AVX2 256B/iter on x86-64 (fallback memcpy if no AVX2)
/// and 64B-unrolled NEON `(vec i32 4)` on AArch64 (`Apple Silicon`, Linux/Android ARM64).
[[nodiscard]] AlVal xa_air_rt_w1f_u8_copy_avx_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_copy_avx",
    sexp(
      sexp(al_sym("d"), al_sym("i64")),
      sexp(al_sym("s"), al_sym("i64")),
      sexp(al_sym("n"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline")),
    sexp(
      al_sym("impl"),
      sexp(
        al_sym("x86-64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("d")),
            sexp(al_sym("i64->ptr"), al_sym("s")),
            al_sym("n")
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("dp_end"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("d"), sexp(al_sym("-"), al_sym("n"), int64_t{32}))
                  )
                ),
                sexp(
                  al_sym("sp_end"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("s"), sexp(al_sym("-"), al_sym("n"), int64_t{32}))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("n"), int64_t{128}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("d"))),
                    sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("s"))),
                    sexp(al_sym("rem"), al_sym("i64"), al_sym("n"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("rem"), int64_t{64}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("v0"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                            al_sym("sp"),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("v1"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                            al_sym("sp"),
                            int64_t{32}
                          )
                        )
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        al_sym("dp"),
                        int64_t{0},
                        al_sym("v0")
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        al_sym("dp"),
                        int64_t{32},
                        al_sym("v1")
                      ),
                      sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{64})),
                      sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{64})),
                      sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{64}))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("rem"), int64_t{32}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        al_sym("dp"),
                        int64_t{0},
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          al_sym("sp"),
                          int64_t{0}
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{32}))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("dp_end"),
                      int64_t{0},
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        al_sym("sp_end"),
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("adv"),
                      al_sym("i64"),
                      sexp(al_sym("-"), int64_t{32}, sexp(al_sym("and"), al_sym("d"), int64_t{31}))
                    ),
                    sexp(
                      al_sym("dp"),
                      al_sym("ptr"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("d"), al_sym("adv")))
                    ),
                    sexp(
                      al_sym("sp"),
                      al_sym("ptr"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("s"), al_sym("adv")))
                    ),
                    sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), al_sym("adv")))
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                    sexp(al_sym("i64->ptr"), al_sym("d")),
                    int64_t{0},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      sexp(al_sym("i64->ptr"), al_sym("s")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("u>="), al_sym("rem"), int64_t{256}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("v0"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                            al_sym("sp"),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("v1"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                            al_sym("sp"),
                            int64_t{32}
                          )
                        ),
                        sexp(
                          al_sym("v2"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                            al_sym("sp"),
                            int64_t{64}
                          )
                        ),
                        sexp(
                          al_sym("v3"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                            al_sym("sp"),
                            int64_t{96}
                          )
                        )
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        al_sym("dp"),
                        int64_t{0},
                        al_sym("v0")
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        al_sym("dp"),
                        int64_t{32},
                        al_sym("v1")
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        al_sym("dp"),
                        int64_t{64},
                        al_sym("v2")
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        al_sym("dp"),
                        int64_t{96},
                        al_sym("v3")
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("v4"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                            al_sym("sp"),
                            int64_t{128}
                          )
                        ),
                        sexp(
                          al_sym("v5"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                            al_sym("sp"),
                            int64_t{160}
                          )
                        ),
                        sexp(
                          al_sym("v6"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                            al_sym("sp"),
                            int64_t{192}
                          )
                        ),
                        sexp(
                          al_sym("v7"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                            al_sym("sp"),
                            int64_t{224}
                          )
                        )
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        al_sym("dp"),
                        int64_t{128},
                        al_sym("v4")
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        al_sym("dp"),
                        int64_t{160},
                        al_sym("v5")
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        al_sym("dp"),
                        int64_t{192},
                        al_sym("v6")
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        al_sym("dp"),
                        int64_t{224},
                        al_sym("v7")
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{256})),
                    sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{256})),
                    sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{256}))
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("u>="), al_sym("rem"), int64_t{32}),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("dp"),
                      int64_t{0},
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        al_sym("sp"),
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{32})),
                    sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{32})),
                    sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{32}))
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                    al_sym("dp_end"),
                    int64_t{0},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("sp_end"),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(al_sym("vzeroupper"))
            )
          )
        )
      ),
      sexp(
        al_sym("aarch64"),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("d"))),
            sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("s"))),
            sexp(al_sym("rem"), al_sym("i64"), al_sym("n")),
            sexp(
              al_sym("dp_end"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("d"), sexp(al_sym("-"), al_sym("n"), int64_t{16}))
              )
            ),
            sexp(
              al_sym("sp_end"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("s"), sexp(al_sym("-"), al_sym("n"), int64_t{16}))
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u>="), al_sym("rem"), int64_t{64}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("v0"),
                  sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                    al_sym("sp"),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("v1"),
                  sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                    al_sym("sp"),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("v2"),
                  sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                    al_sym("sp"),
                    int64_t{32}
                  )
                ),
                sexp(
                  al_sym("v3"),
                  sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                    al_sym("sp"),
                    int64_t{48}
                  )
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                al_sym("dp"),
                int64_t{0},
                al_sym("v0")
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                al_sym("dp"),
                int64_t{16},
                al_sym("v1")
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                al_sym("dp"),
                int64_t{32},
                al_sym("v2")
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                al_sym("dp"),
                int64_t{48},
                al_sym("v3")
              )
            ),
            sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{64})),
            sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{64})),
            sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{64}))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u>="), al_sym("rem"), int64_t{16}),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              al_sym("dp"),
              int64_t{0},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                al_sym("sp"),
                int64_t{0}
              )
            ),
            sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{16})),
            sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{16})),
            sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{16}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              al_sym("dp_end"),
              int64_t{0},
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                al_sym("sp_end"),
                int64_t{0}
              )
            )
          )
        )
      ),
      sexp(
        al_sym("portable"),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("d")),
          sexp(al_sym("i64->ptr"), al_sym("s")),
          al_sym("n")
        )
      )
    )
  );
}

/// Tail-call wrapper around `rt_w1f_u8_copy_avx` returning `dst` so `rt_fbip_u8_vec_copy` stays a frameless leaf.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_u8_copy_avx_ret_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_copy_avx_ret",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("d"), al_sym("i64")),
      sexp(al_sym("s"), al_sym("i64")),
      sexp(al_sym("n"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline")),
    sexp(al_sym("call-void"), "rt_w1f_u8_copy_avx", al_sym("d"), al_sym("s"), al_sym("n")),
    sexp(al_sym("ret"), al_sym("dst"))
  );
}

/// Frameless x86-64 1..64-byte copy returning `dst` (the x86-64 in-place `u8-vec-copy-str` tail): overlapping 16, 8,
/// 4, 2 and 1-byte copies, so every load stays in [s, s + n) and every store in [d, d + n); each size class loads all
/// its words before its first store, and the ranges must not overlap.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_u8_copy_short_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_copy_short",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("d"), al_sym("i64")),
      sexp(al_sym("s"), al_sym("i64")),
      sexp(al_sym("n"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("d"))),
        sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("s")))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("n"), int64_t{16}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("v0"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("sp"),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("v1"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("sp"),
                sexp(al_sym("-"), al_sym("n"), int64_t{16})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("n"), int64_t{32}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("v2"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("sp"),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("v3"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("sp"),
                    sexp(al_sym("-"), al_sym("n"), int64_t{32})
                  )
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("dp"),
                int64_t{16},
                al_sym("v2")
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("dp"),
                sexp(al_sym("-"), al_sym("n"), int64_t{32}),
                al_sym("v3")
              )
            )
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("dp"),
            int64_t{0},
            al_sym("v0")
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("dp"),
            sexp(al_sym("-"), al_sym("n"), int64_t{16}),
            al_sym("v1")
          ),
          sexp(al_sym("ret"), al_sym("dst"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("n"), int64_t{8}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("w0"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0})
            ),
            sexp(
              al_sym("w1"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                al_sym("sp"),
                sexp(al_sym("-"), al_sym("n"), int64_t{8})
              )
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("w0")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("dp"),
            sexp(al_sym("-"), al_sym("n"), int64_t{8}),
            al_sym("w1")
          ),
          sexp(al_sym("ret"), al_sym("dst"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("n"), int64_t{4}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("w0"),
              al_sym("i32"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("sp"), int64_t{0})
            ),
            sexp(
              al_sym("w1"),
              al_sym("i32"),
              sexp(
                al_sym("load"),
                al_sym("i32"),
                al_sym("sp"),
                sexp(al_sym("-"), al_sym("n"), int64_t{4})
              )
            )
          ),
          sexp(al_sym("store"), al_sym("i32"), al_sym("dp"), int64_t{0}, al_sym("w0")),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("dp"),
            sexp(al_sym("-"), al_sym("n"), int64_t{4}),
            al_sym("w1")
          ),
          sexp(al_sym("ret"), al_sym("dst"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("n"), int64_t{2}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("w0"),
              al_sym("i16"),
              sexp(al_sym("load"), al_sym("i16"), al_sym("sp"), int64_t{0})
            ),
            sexp(
              al_sym("w1"),
              al_sym("i16"),
              sexp(
                al_sym("load"),
                al_sym("i16"),
                al_sym("sp"),
                sexp(al_sym("-"), al_sym("n"), int64_t{2})
              )
            )
          ),
          sexp(al_sym("store"), al_sym("i16"), al_sym("dp"), int64_t{0}, al_sym("w0")),
          sexp(
            al_sym("store"),
            al_sym("i16"),
            al_sym("dp"),
            sexp(al_sym("-"), al_sym("n"), int64_t{2}),
            al_sym("w1")
          ),
          sexp(al_sym("ret"), al_sym("dst"))
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i8"),
        al_sym("dp"),
        int64_t{0},
        sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), int64_t{0})
      ),
      sexp(al_sym("ret"), al_sym("dst"))
    )
  );
}

/// AVX2 32B-destination-aligned 256B/iter 2D row blit for `rt_w1d_blit2d_rows` (`dst != 0`, `min(dst, w) >= 32`,
/// `rows >= 1`): amortizes `vzeroupper` and call overhead across all rows; portable arm uses rowwise `memcpy`.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_blit2d_rows_avx_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_blit2d_rows_avx",
    sexp(
      sexp(al_sym("dp"), al_sym("i64")),
      sexp(al_sym("dst"), al_sym("i64")),
      sexp(al_sym("sp"), al_sym("i64")),
      sexp(al_sym("sst"), al_sym("i64")),
      sexp(al_sym("w"), al_sym("i64")),
      sexp(al_sym("rows"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline")),
    sexp(
      al_sym("impl"),
      sexp(
        al_sym("x86-64"),
        sexp(al_sym("if"), sexp(al_sym("<="), al_sym("rows"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("k"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("dst"), al_sym("w")),
                al_sym("dst"),
                al_sym("w")
              )
            ),
            sexp(
              al_sym("nmain"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("k"), al_sym("w")),
                al_sym("rows"),
                sexp(al_sym("-"), al_sym("rows"), int64_t{1})
              )
            ),
            sexp(al_sym("r"), al_sym("i64"), al_sym("nmain")),
            sexp(al_sym("d"), al_sym("i64"), al_sym("dp")),
            sexp(al_sym("s"), al_sym("i64"), al_sym("sp"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("k"), int64_t{128}),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("r"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("dp0"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("d"))),
                  sexp(al_sym("sp0"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("s"))),
                  sexp(al_sym("rem"), al_sym("i64"), al_sym("k"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("rem"), int64_t{64}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("v0"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          al_sym("sp0"),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("v1"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          al_sym("sp0"),
                          int64_t{32}
                        )
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("dp0"),
                      int64_t{0},
                      al_sym("v0")
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("dp0"),
                      int64_t{32},
                      al_sym("v1")
                    ),
                    sexp(al_sym("set!"), al_sym("dp0"), sexp(al_sym("ptr+"), al_sym("dp0"), int64_t{64})),
                    sexp(al_sym("set!"), al_sym("sp0"), sexp(al_sym("ptr+"), al_sym("sp0"), int64_t{64})),
                    sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{64}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("rem"), int64_t{32}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("dp0"),
                      int64_t{0},
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        al_sym("sp0"),
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{32}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("d"), sexp(al_sym("-"), al_sym("k"), int64_t{32}))
                    ),
                    int64_t{0},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("s"), sexp(al_sym("-"), al_sym("k"), int64_t{32}))
                      ),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("+"), al_sym("d"), al_sym("dst"))),
              sexp(al_sym("set!"), al_sym("s"), sexp(al_sym("+"), al_sym("s"), al_sym("sst"))),
              sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("-"), al_sym("r"), int64_t{1}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("r"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("adv"),
                    al_sym("i64"),
                    sexp(al_sym("-"), int64_t{32}, sexp(al_sym("and"), al_sym("d"), int64_t{31}))
                  ),
                  sexp(
                    al_sym("dp0"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("d"), al_sym("adv")))
                  ),
                  sexp(
                    al_sym("sp0"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("s"), al_sym("adv")))
                  ),
                  sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("k"), al_sym("adv")))
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                  sexp(al_sym("i64->ptr"), al_sym("d")),
                  int64_t{0},
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                    sexp(al_sym("i64->ptr"), al_sym("s")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("u>="), al_sym("rem"), int64_t{256}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("v0"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          al_sym("sp0"),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("v1"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          al_sym("sp0"),
                          int64_t{32}
                        )
                      ),
                      sexp(
                        al_sym("v2"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          al_sym("sp0"),
                          int64_t{64}
                        )
                      ),
                      sexp(
                        al_sym("v3"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          al_sym("sp0"),
                          int64_t{96}
                        )
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("dp0"),
                      int64_t{0},
                      al_sym("v0")
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("dp0"),
                      int64_t{32},
                      al_sym("v1")
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("dp0"),
                      int64_t{64},
                      al_sym("v2")
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("dp0"),
                      int64_t{96},
                      al_sym("v3")
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("v4"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          al_sym("sp0"),
                          int64_t{128}
                        )
                      ),
                      sexp(
                        al_sym("v5"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          al_sym("sp0"),
                          int64_t{160}
                        )
                      ),
                      sexp(
                        al_sym("v6"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          al_sym("sp0"),
                          int64_t{192}
                        )
                      ),
                      sexp(
                        al_sym("v7"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          al_sym("sp0"),
                          int64_t{224}
                        )
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("dp0"),
                      int64_t{128},
                      al_sym("v4")
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("dp0"),
                      int64_t{160},
                      al_sym("v5")
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("dp0"),
                      int64_t{192},
                      al_sym("v6")
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("dp0"),
                      int64_t{224},
                      al_sym("v7")
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("dp0"), sexp(al_sym("ptr+"), al_sym("dp0"), int64_t{256})),
                  sexp(al_sym("set!"), al_sym("sp0"), sexp(al_sym("ptr+"), al_sym("sp0"), int64_t{256})),
                  sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{256}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("u>="), al_sym("rem"), int64_t{32}),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                    al_sym("dp0"),
                    int64_t{0},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      al_sym("sp0"),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("dp0"), sexp(al_sym("ptr+"), al_sym("dp0"), int64_t{32})),
                  sexp(al_sym("set!"), al_sym("sp0"), sexp(al_sym("ptr+"), al_sym("sp0"), int64_t{32})),
                  sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{32}))
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("d"), sexp(al_sym("-"), al_sym("k"), int64_t{32}))
                  ),
                  int64_t{0},
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("s"), sexp(al_sym("-"), al_sym("k"), int64_t{32}))
                    ),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("+"), al_sym("d"), al_sym("dst"))),
              sexp(al_sym("set!"), al_sym("s"), sexp(al_sym("+"), al_sym("s"), al_sym("sst"))),
              sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("-"), al_sym("r"), int64_t{1}))
            )
          ),
          sexp(al_sym("vzeroupper")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("k"), al_sym("w")),
            sexp(al_sym("tailcall"), "rt_w1f_u8_copy_avx", al_sym("d"), al_sym("s"), al_sym("w"))
          )
        )
      ),
      sexp(
        al_sym("portable"),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("k"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("dst"), al_sym("w")),
                al_sym("dst"),
                al_sym("w")
              )
            ),
            sexp(al_sym("r"), al_sym("i64"), al_sym("rows")),
            sexp(al_sym("d"), al_sym("i64"), al_sym("dp")),
            sexp(al_sym("s"), al_sym("i64"), al_sym("sp"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("r"), int64_t{1}),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), al_sym("d")),
              sexp(al_sym("i64->ptr"), al_sym("s")),
              al_sym("k")
            ),
            sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("+"), al_sym("d"), al_sym("dst"))),
            sexp(al_sym("set!"), al_sym("s"), sexp(al_sym("+"), al_sym("s"), al_sym("sst"))),
            sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("-"), al_sym("r"), int64_t{1}))
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("d")),
            sexp(al_sym("i64->ptr"), al_sym("s")),
            al_sym("w")
          )
        )
      )
    )
  );
}

/// SIMD byte fill for `u8-vec-fill` (`n >= 128`): AVX2 256B/iter on x86-64 (fallback memset if no AVX2)
/// and 64B-unrolled NEON `(vec i64 2)` on AArch64.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_u8_fill_avx_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_fill_avx",
    sexp(
      sexp(al_sym("d"), al_sym("i64")),
      sexp(al_sym("bv"), al_sym("i64")),
      sexp(al_sym("n"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline")),
    sexp(
      al_sym("impl"),
      sexp(
        al_sym("x86-64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("memset"),
            sexp(al_sym("i64->ptr"), al_sym("d")),
            sexp(al_sym("trunc"), al_sym("i8"), al_sym("bv")),
            al_sym("n")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("w64"),
                al_sym("i64"),
                sexp(
                  al_sym("*"),
                  sexp(al_sym("and"), al_sym("bv"), int64_t{255}),
                  int64_t{72340172838076673LL}
                )
              ),
              sexp(
                al_sym("v"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i64"), int64_t{4}), al_sym("w64"))
              ),
              sexp(
                al_sym("dp_end"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("d"), sexp(al_sym("-"), al_sym("n"), int64_t{32}))
                )
              ),
              sexp(
                al_sym("adv"),
                al_sym("i64"),
                sexp(al_sym("-"), int64_t{32}, sexp(al_sym("and"), al_sym("d"), int64_t{31}))
              ),
              sexp(
                al_sym("dp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("d"), al_sym("adv")))
              ),
              sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), al_sym("adv")))
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
              sexp(al_sym("i64->ptr"), al_sym("d")),
              int64_t{0},
              al_sym("v")
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("u>="), al_sym("rem"), int64_t{256}),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                al_sym("dp"),
                int64_t{0},
                al_sym("v")
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                al_sym("dp"),
                int64_t{32},
                al_sym("v")
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                al_sym("dp"),
                int64_t{64},
                al_sym("v")
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                al_sym("dp"),
                int64_t{96},
                al_sym("v")
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                al_sym("dp"),
                int64_t{128},
                al_sym("v")
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                al_sym("dp"),
                int64_t{160},
                al_sym("v")
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                al_sym("dp"),
                int64_t{192},
                al_sym("v")
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                al_sym("dp"),
                int64_t{224},
                al_sym("v")
              ),
              sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{256})),
              sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{256}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("u>="), al_sym("rem"), int64_t{32}),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                al_sym("dp"),
                int64_t{0},
                al_sym("v")
              ),
              sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{32}))
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
              al_sym("dp_end"),
              int64_t{0},
              al_sym("v")
            ),
            sexp(al_sym("vzeroupper"))
          )
        )
      ),
      sexp(
        al_sym("aarch64"),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("w64"),
              al_sym("i64"),
              sexp(
                al_sym("*"),
                sexp(al_sym("and"), al_sym("bv"), int64_t{255}),
                int64_t{72340172838076673LL}
              )
            ),
            sexp(
              al_sym("v"),
              sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
              sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i64"), int64_t{2}), al_sym("w64"))
            ),
            sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("d"))),
            sexp(al_sym("rem"), al_sym("i64"), al_sym("n")),
            sexp(
              al_sym("dp_end"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("d"), sexp(al_sym("-"), al_sym("n"), int64_t{16}))
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u>="), al_sym("rem"), int64_t{64}),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
              al_sym("dp"),
              int64_t{0},
              al_sym("v")
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
              al_sym("dp"),
              int64_t{16},
              al_sym("v")
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
              al_sym("dp"),
              int64_t{32},
              al_sym("v")
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
              al_sym("dp"),
              int64_t{48},
              al_sym("v")
            ),
            sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{64})),
            sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{64}))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u>="), al_sym("rem"), int64_t{16}),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
              al_sym("dp"),
              int64_t{0},
              al_sym("v")
            ),
            sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{16})),
            sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{16}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
              al_sym("dp_end"),
              int64_t{0},
              al_sym("v")
            )
          )
        )
      ),
      sexp(
        al_sym("portable"),
        sexp(
          al_sym("memset"),
          sexp(al_sym("i64->ptr"), al_sym("d")),
          sexp(al_sym("trunc"), al_sym("i8"), al_sym("bv")),
          al_sym("n")
        )
      )
    )
  );
}

/// Cold overlap helper for `rt_w1f_u8_copy`: dispatches forward-safe gaps (`dp < sp && sp - dp >= 128 && cnt >= 32`)
/// to 256B/iter AVX2 / 64B/iter NEON copy, falling back to `rt_w1d_u8_move` for tight or backward overlaps.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_u8_copy_overlap_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_copy_overlap",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("dp"), al_sym("i64")),
      sexp(al_sym("sp"), al_sym("i64")),
      sexp(al_sym("cnt"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline")),
    sexp(
      al_sym("impl"),
      sexp(
        al_sym("x86-64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u<"), al_sym("dp"), al_sym("sp")),
            sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("sp"), al_sym("dp")), int64_t{128}),
            sexp(al_sym("u>="), al_sym("cnt"), int64_t{32}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1f_u8_copy_avx_ret",
            al_sym("dst"),
            al_sym("dp"),
            al_sym("sp"),
            al_sym("cnt")
          )
        )
      ),
      sexp(
        al_sym("aarch64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u<"), al_sym("dp"), al_sym("sp")),
            sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("sp"), al_sym("dp")), int64_t{128}),
            sexp(al_sym("u>="), al_sym("cnt"), int64_t{32})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1f_u8_copy_avx_ret",
            al_sym("dst"),
            al_sym("dp"),
            al_sym("sp"),
            al_sym("cnt")
          )
        )
      ),
      sexp(al_sym("portable"), sexp(al_sym("progn")))
    ),
    sexp(al_sym("call-void"), "rt_w1d_u8_move", al_sym("dp"), al_sym("sp"), al_sym("cnt")),
    sexp(al_sym("ret"), al_sym("dst"))
  );
}

/// Cold non-nursery / CoW slow path for `rt_w1f_u8_copy`: checks `rt_w1d_vec_writable` for writable old-gen buffers
/// before allocating a fresh copy (preserving GC rooting of `dst` and `src` across `rt_alloc`).
// local
[[nodiscard]] AlVal xa_air_rt_w1f_u8_copy_slow_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_copy",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff"), al_sym("i64")),
      sexp(al_sym("src"), al_sym("val")),
      sexp(al_sym("soff"), al_sym("i64")),
      sexp(al_sym("cnt"), al_sym("i64")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))),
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
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("dp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("dst")), int64_t{11}),
                al_sym("doff")
              )
            ),
            sexp(
              al_sym("sp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{11}),
                al_sym("soff")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("=="),
                sexp(al_sym("val->i64"), al_sym("dst")),
                sexp(al_sym("val->i64"), al_sym("src"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("doff"), al_sym("soff")),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("soff"), al_sym("doff")), al_sym("cnt")),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("soff")), al_sym("cnt"))
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1f_u8_copy_overlap",
              al_sym("dst"),
              al_sym("dp"),
              al_sym("sp"),
              al_sym("cnt")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("cnt"), int64_t{32}),
            sexp(
              al_sym("tailcall"),
              "rt_w1f_u8_copy_avx_ret",
              al_sym("dst"),
              al_sym("dp"),
              al_sym("sp"),
              al_sym("cnt")
            )
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("dp")),
            sexp(al_sym("i64->ptr"), al_sym("sp")),
            al_sym("cnt")
          ),
          sexp(al_sym("ret"), al_sym("dst"))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("dst"))),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("total"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("dlen"), int64_t{23}), int64_t{-8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(
              al_sym("+"),
              int64_t{1},
              sexp(
                al_sym("+"),
                sexp(al_sym("shr"), al_sym("total"), int64_t{6}),
                sexp(al_sym("shr"), al_sym("cnt"), int64_t{6})
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("total"))),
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
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("total"), int64_t{8}), int64_t{248})
          ),
          sexp(
            al_sym("memcpy"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("obj"), int64_t{16}), al_sym("doff"))
            ),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{11}),
                al_sym("soff")
              )
            ),
            al_sym("cnt")
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("obj"), int64_t{5}))
          )
        )
      )
    )
  );
}

/// Baseline 16-byte SIMD (SSE2 on x86-64, NEON on AArch64) inline copy for 16 <= cnt <= 192 bytes.
/// Zero CPUID checks, zero vzeroupper, and zero nested call overhead.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_u8_copy_v16_body() {
  return sexp(
    al_sym("if"),
    sexp(al_sym("u>="), al_sym("cnt"), int64_t{128}),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("de"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("dp"), sexp(al_sym("-"), al_sym("cnt"), int64_t{64}))
          )
        ),
        sexp(
          al_sym("se"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("sp"), sexp(al_sym("-"), al_sym("cnt"), int64_t{64}))
          )
        ),
        sexp(
          al_sym("v0"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          sexp(
            al_sym("vload"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            al_sym("sptr"),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("v1"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          sexp(
            al_sym("vload"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            al_sym("sptr"),
            int64_t{16}
          )
        ),
        sexp(
          al_sym("v2"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          sexp(
            al_sym("vload"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            al_sym("sptr"),
            int64_t{32}
          )
        ),
        sexp(
          al_sym("v3"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          sexp(
            al_sym("vload"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            al_sym("sptr"),
            int64_t{48}
          )
        ),
        sexp(
          al_sym("v4"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          sexp(
            al_sym("vload"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            al_sym("sptr"),
            int64_t{64}
          )
        ),
        sexp(
          al_sym("v5"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          sexp(
            al_sym("vload"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            al_sym("sptr"),
            int64_t{80}
          )
        ),
        sexp(
          al_sym("v6"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          sexp(
            al_sym("vload"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            al_sym("sptr"),
            int64_t{96}
          )
        ),
        sexp(
          al_sym("v7"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          sexp(
            al_sym("vload"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            al_sym("sptr"),
            int64_t{112}
          )
        )
      ),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
        al_sym("dptr"),
        int64_t{0},
        al_sym("v0")
      ),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
        al_sym("dptr"),
        int64_t{16},
        al_sym("v1")
      ),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
        al_sym("dptr"),
        int64_t{32},
        al_sym("v2")
      ),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
        al_sym("dptr"),
        int64_t{48},
        al_sym("v3")
      ),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
        al_sym("dptr"),
        int64_t{64},
        al_sym("v4")
      ),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
        al_sym("dptr"),
        int64_t{80},
        al_sym("v5")
      ),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
        al_sym("dptr"),
        int64_t{96},
        al_sym("v6")
      ),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
        al_sym("dptr"),
        int64_t{112},
        al_sym("v7")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("t0"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              al_sym("se"),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("t1"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              al_sym("se"),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("t2"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              al_sym("se"),
              int64_t{32}
            )
          ),
          sexp(
            al_sym("t3"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              al_sym("se"),
              int64_t{48}
            )
          )
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          al_sym("de"),
          int64_t{0},
          al_sym("t0")
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          al_sym("de"),
          int64_t{16},
          al_sym("t1")
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          al_sym("de"),
          int64_t{32},
          al_sym("t2")
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          al_sym("de"),
          int64_t{48},
          al_sym("t3")
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("u>="), al_sym("cnt"), int64_t{64}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("de"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("dp"), sexp(al_sym("-"), al_sym("cnt"), int64_t{64}))
            )
          ),
          sexp(
            al_sym("se"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("sp"), sexp(al_sym("-"), al_sym("cnt"), int64_t{64}))
            )
          ),
          sexp(
            al_sym("v0"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              al_sym("sptr"),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("v1"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              al_sym("sptr"),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("v2"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              al_sym("sptr"),
              int64_t{32}
            )
          ),
          sexp(
            al_sym("v3"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              al_sym("sptr"),
              int64_t{48}
            )
          ),
          sexp(
            al_sym("v4"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              al_sym("se"),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("v5"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              al_sym("se"),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("v6"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              al_sym("se"),
              int64_t{32}
            )
          ),
          sexp(
            al_sym("v7"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              al_sym("se"),
              int64_t{48}
            )
          )
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          al_sym("dptr"),
          int64_t{0},
          al_sym("v0")
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          al_sym("dptr"),
          int64_t{16},
          al_sym("v1")
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          al_sym("dptr"),
          int64_t{32},
          al_sym("v2")
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          al_sym("dptr"),
          int64_t{48},
          al_sym("v3")
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          al_sym("de"),
          int64_t{0},
          al_sym("v4")
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          al_sym("de"),
          int64_t{16},
          al_sym("v5")
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          al_sym("de"),
          int64_t{32},
          al_sym("v6")
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
          al_sym("de"),
          int64_t{48},
          al_sym("v7")
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("cnt"), int64_t{32}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("de"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("dp"), sexp(al_sym("-"), al_sym("cnt"), int64_t{32}))
              )
            ),
            sexp(
              al_sym("se"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("sp"), sexp(al_sym("-"), al_sym("cnt"), int64_t{32}))
              )
            ),
            sexp(
              al_sym("v0"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                al_sym("sptr"),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("v1"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                al_sym("sptr"),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("v2"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                al_sym("se"),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("v3"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                al_sym("se"),
                int64_t{16}
              )
            )
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            al_sym("dptr"),
            int64_t{0},
            al_sym("v0")
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            al_sym("dptr"),
            int64_t{16},
            al_sym("v1")
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            al_sym("de"),
            int64_t{0},
            al_sym("v2")
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            al_sym("de"),
            int64_t{16},
            al_sym("v3")
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("de"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("dp"), sexp(al_sym("-"), al_sym("cnt"), int64_t{16}))
              )
            ),
            sexp(
              al_sym("se"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("sp"), sexp(al_sym("-"), al_sym("cnt"), int64_t{16}))
              )
            ),
            sexp(
              al_sym("v0"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                al_sym("sptr"),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("v1"),
              sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                al_sym("se"),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            al_sym("dptr"),
            int64_t{0},
            al_sym("v0")
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
            al_sym("de"),
            int64_t{0},
            al_sym("v1")
          )
        )
      )
    )
  );
}

/// Affine in-place FBIP entry for (u8-vec-copy dst dst-off src src-off count) -> u8-vec.
/// True frameless zero-spill leaf on the nursery fast path (uses only dw/sw so zero callee-saved regs are needed).
[[nodiscard]] AlVal xa_air_rt_w1f_fbip_u8_vec_copy_routine() {
  const auto v16 = xa_air_rt_w1f_u8_copy_v16_body();
  return al_list(
    al_sym("routine"),
    "rt_fbip_u8_vec_copy",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("src"), al_sym("val")),
      sexp(al_sym("soff_v"), al_sym("val")),
      sexp(al_sym("cnt_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("src")))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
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
          int64_t{248}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{5}),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("sw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{-5}),
            int64_t{248}
          ),
          int64_t{248}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("sw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("doff_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("soff_v")),
                sexp(al_sym("val->i64"), al_sym("cnt_v"))
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      al_list(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("doff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
          ),
          sexp(
            al_sym("soff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("soff_v")), int64_t{3})
          ),
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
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
              sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
              sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("soff"), al_sym("slen")),
              sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("slen"), al_sym("soff")))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("dw"), al_sym("sw")),
              sexp(al_sym("=="), al_sym("doff"), al_sym("soff"))
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("dw")))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("obj0"), al_sym("i64"), sexp(al_sym("-"), al_sym("dw"), int64_t{5}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(al_sym("u<"), al_sym("obj0"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("u<"), al_sym("obj0"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
              sexp(al_sym("u>="), al_sym("obj0"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1f_u8_copy",
              sexp(al_sym("i64->val"), al_sym("dw")),
              al_sym("doff"),
              sexp(al_sym("i64->val"), al_sym("sw")),
              al_sym("soff"),
              al_sym("cnt"),
              int64_t{1}
            )
          )
        ),
        al_list(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("dp"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("dw"), int64_t{11}), al_sym("doff"))
            ),
            sexp(
              al_sym("sp"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("sw"), int64_t{11}), al_sym("soff"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("dw"), al_sym("sw")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("doff"), al_sym("soff")),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("soff"), al_sym("doff")), al_sym("cnt")),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("soff")), al_sym("cnt"))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1f_u8_copy_overlap",
                sexp(al_sym("i64->val"), al_sym("dw")),
                al_sym("dp"),
                al_sym("sp"),
                al_sym("cnt")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("cnt"), int64_t{192}),
            sexp(
              al_sym("tailcall"),
              "rt_w1f_u8_copy_avx_ret",
              sexp(al_sym("i64->val"), al_sym("dw")),
              al_sym("dp"),
              al_sym("sp"),
              al_sym("cnt")
            )
          ),
          al_list(
            al_sym("let"),
            sexp(
              sexp(al_sym("dptr"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
              sexp(al_sym("sptr"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sp")))
            ),
            al_list(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("cnt"), int64_t{16}),
              al_list(
                al_sym("impl"),
                al_list(al_sym("x86-64"), v16),
                al_list(al_sym("aarch64"), v16),
                sexp(
                  al_sym("portable"),
                  sexp(al_sym("memcpy"), al_sym("dptr"), al_sym("sptr"), al_sym("cnt"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("cnt"), int64_t{8}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("t1"), al_sym("i64"), sexp(al_sym("-"), al_sym("cnt"), int64_t{8}))),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("dptr"),
                    int64_t{0},
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sptr"), int64_t{0})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("dptr"),
                    al_sym("t1"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sptr"), al_sym("t1"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("cnt"), int64_t{4}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("t1"), al_sym("i64"), sexp(al_sym("-"), al_sym("cnt"), int64_t{4}))),
                    sexp(
                      al_sym("store"),
                      al_sym("i32"),
                      al_sym("dptr"),
                      int64_t{0},
                      sexp(al_sym("load"), al_sym("i32"), al_sym("sptr"), int64_t{0})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i32"),
                      al_sym("dptr"),
                      al_sym("t1"),
                      sexp(al_sym("load"), al_sym("i32"), al_sym("sptr"), al_sym("t1"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("cnt"), int64_t{2}),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("t1"), al_sym("i64"), sexp(al_sym("-"), al_sym("cnt"), int64_t{2}))),
                      sexp(
                        al_sym("store"),
                        al_sym("i16"),
                        al_sym("dptr"),
                        int64_t{0},
                        sexp(al_sym("load"), al_sym("i16"), al_sym("sptr"), int64_t{0})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i16"),
                        al_sym("dptr"),
                        al_sym("t1"),
                        sexp(al_sym("load"), al_sym("i16"), al_sym("sptr"), al_sym("t1"))
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      al_sym("dptr"),
                      int64_t{0},
                      sexp(al_sym("load"), al_sym("i8"), al_sym("sptr"), int64_t{0})
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("dw")))
        )
      )
    )
  );
}

/// Shared copy-first entry for (u8-vec-copy dst dst-off src src-off count) -> u8-vec.
/// Validates arguments, returns dst on empty/self-identity spans, otherwise tail-calls `rt_w1f_u8_copy`.
[[nodiscard]] AlVal xa_air_rt_w1f_u8_vec_copy_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_u8_vec_copy",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("src"), al_sym("val")),
      sexp(al_sym("soff_v"), al_sym("val")),
      sexp(al_sym("cnt_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("src")))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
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
          int64_t{248}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{5}),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("sw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{-5}),
            int64_t{248}
          ),
          int64_t{248}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("sw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("doff_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("soff_v")),
                sexp(al_sym("val->i64"), al_sym("cnt_v"))
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("doff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
          ),
          sexp(
            al_sym("soff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("soff_v")), int64_t{3})
          ),
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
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
              sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
              sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("soff"), al_sym("slen")),
              sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("slen"), al_sym("soff")))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("dst"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("dw"), al_sym("sw")),
            sexp(al_sym("=="), al_sym("doff"), al_sym("soff"))
          ),
          sexp(al_sym("ret"), al_sym("dst"))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1f_u8_copy",
          al_sym("dst"),
          al_sym("doff"),
          al_sym("src"),
          al_sym("soff"),
          al_sym("cnt"),
          int64_t{0}
        )
      )
    )
  );
}

/// Checked byte-span fill on a u8-vec: (u8-vec-fill dst off count byte) -> u8-vec.
/// Validates receiver, bounds, and fixnum byte before empty-span return, copy, or memset.
[[nodiscard]] AlVal xa_air_rt_w1f_u8_fill_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_fill",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("off_v"), al_sym("val")),
      sexp(al_sym("cnt_v"), al_sym("val")),
      sexp(al_sym("byte_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst")))),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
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
          int64_t{248}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("off_v")),
              sexp(al_sym("val->i64"), al_sym("cnt_v"))
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3})
          ),
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3})
          ),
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
            sexp(al_sym("u>"), al_sym("off"), al_sym("dlen")),
            sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("dlen"), al_sym("off")))
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("byte_v")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("dst"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("bv"),
              al_sym("i8"),
              sexp(
                al_sym("trunc"),
                al_sym("i8"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("byte_v")), int64_t{3})
              )
            ),
            sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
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
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("dlen"), int64_t{23}), int64_t{-8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sb_charge",
                  sexp(
                    al_sym("+"),
                    int64_t{1},
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("shr"), al_sym("total"), int64_t{6}),
                      sexp(al_sym("shr"), al_sym("cnt"), int64_t{6})
                    )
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
                  sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("total"), int64_t{8}), int64_t{248})
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dp"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("obj"), int64_t{16}), al_sym("off"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("cnt"), int64_t{128}),
              sexp(
                al_sym("call-void"),
                "rt_w1f_u8_fill_avx",
                al_sym("dp"),
                sexp(al_sym("zext"), al_sym("i64"), al_sym("bv")),
                al_sym("cnt")
              ),
              sexp(
                al_sym("memset"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                al_sym("bv"),
                al_sym("cnt")
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("obj"), int64_t{5}))
          )
        )
      )
    )
  );
}

/// Shared copy-first entry for (u8-vec-fill dst off count byte).
[[nodiscard]] AlVal xa_air_rt_w1f_u8_vec_fill_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_u8_vec_fill",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("off"), al_sym("val")),
      sexp(al_sym("cnt"), al_sym("val")),
      sexp(al_sym("b"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("tailcall"),
      "rt_w1f_u8_fill",
      al_sym("dst"),
      al_sym("off"),
      al_sym("cnt"),
      al_sym("b"),
      int64_t{0}
    )
  );
}

/// Affine in-place FBIP entry for (u8-vec-fill dst off count byte).
[[nodiscard]] AlVal xa_air_rt_w1f_fbip_u8_vec_fill_routine() {
  return sexp(
    al_sym("routine"),
    "rt_fbip_u8_vec_fill",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("off"), al_sym("val")),
      sexp(al_sym("cnt"), al_sym("val")),
      sexp(al_sym("b"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("tailcall"),
      "rt_w1f_u8_fill",
      al_sym("dst"),
      al_sym("off"),
      al_sym("cnt"),
      al_sym("b"),
      int64_t{1}
    )
  );
}

/// Cold Tier-1 sandbox fuel-charging path for `rt_b_u8_vec_eq_range` so the hot path stays a zero-spill leaf.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_u8_eq_range_sb_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_eq_range_sb",
    sexp(
      sexp(al_sym("a"), al_sym("val")),
      sexp(al_sym("aoff"), al_sym("i64")),
      sexp(al_sym("b"), al_sym("val")),
      sexp(al_sym("boff"), al_sym("i64")),
      sexp(al_sym("cnt"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("call-void"),
      "rt_w1d_sb_charge",
      sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("cnt"), int64_t{6}))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
      sexp(al_sym("ret"), sexp(al_sym("true")))
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("aw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
        sexp(al_sym("bw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("aw"), al_sym("bw")),
          sexp(al_sym("=="), al_sym("aoff"), al_sym("boff"))
        ),
        sexp(al_sym("ret"), sexp(al_sym("true")))
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_eq_bytes_val",
        sexp(al_sym("+"), sexp(al_sym("+"), al_sym("aw"), int64_t{11}), al_sym("aoff")),
        al_sym("cnt"),
        sexp(al_sym("+"), sexp(al_sym("+"), al_sym("bw"), int64_t{11}), al_sym("boff")),
        al_sym("cnt")
      )
    )
  );
}

/// Checked byte-range equality between two u8-vecs: (u8-vec-eq-range a a-off b b-off count) -> bool.
/// Validates both u8-vec receivers and unsigned bounds, delegates Tier-1 sandbox fuel to the cold tail helper, and
/// tailcalls AVX2 (`rt_w1x_eq_bytes_avx_val`) directly for >= 64B on AVX2 x86-64 hosts with zero prologue/spills.
[[nodiscard]] AlVal xa_air_rt_w1f_u8_vec_eq_range_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_u8_vec_eq_range",
    sexp(
      sexp(al_sym("a"), al_sym("val")),
      sexp(al_sym("aoff_v"), al_sym("val")),
      sexp(al_sym("b"), al_sym("val")),
      sexp(al_sym("boff_v"), al_sym("val")),
      sexp(al_sym("cnt_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("aw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
        sexp(al_sym("bw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("or"),
            sexp(al_sym("and"), al_sym("aw"), int64_t{7}),
            sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("bw"), int64_t{7}), int64_t{3})
          ),
          int64_t{45}
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("aw"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("aw")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{248}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("aw")),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("bw"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("aw")), int64_t{-5}),
              int64_t{248}
            ),
            sexp(
              al_sym("shl"),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bw")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{8}
            )
          ),
          int64_t{63736}
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_err_not_u8v_val",
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("aw")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{248}
            ),
            al_sym("aw"),
            al_sym("bw")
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
              sexp(al_sym("val->i64"), al_sym("aoff_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("boff_v")),
                sexp(al_sym("val->i64"), al_sym("cnt_v"))
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("aoff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("aoff_v")), int64_t{3})
          ),
          sexp(
            al_sym("boff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("boff_v")), int64_t{3})
          ),
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3})
          ),
          sexp(
            al_sym("alen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("aw")), int64_t{3})
          ),
          sexp(
            al_sym("blen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bw")), int64_t{3})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u>"), al_sym("aoff"), al_sym("alen")),
            sexp(al_sym("u>"), al_sym("boff"), al_sym("blen")),
            sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("alen"), al_sym("aoff"))),
            sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("blen"), al_sym("boff")))
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("tailcall"),
            "rt_w1f_u8_eq_range_sb",
            al_sym("a"),
            al_sym("aoff"),
            al_sym("b"),
            al_sym("boff"),
            al_sym("cnt")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("true")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("aw"), al_sym("bw")),
            sexp(al_sym("=="), al_sym("aoff"), al_sym("boff"))
          ),
          sexp(al_sym("ret"), sexp(al_sym("true")))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("pa"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("aw"), int64_t{11}), al_sym("aoff"))
            ),
            sexp(
              al_sym("pb"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("bw"), int64_t{11}), al_sym("boff"))
            )
          ),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("x86-64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("cnt"), int64_t{64}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                      int64_t{0}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1x_eq_bytes_avx_val",
                  sexp(al_sym("i64->ptr"), al_sym("pa")),
                  sexp(al_sym("i64->ptr"), al_sym("pb")),
                  al_sym("cnt")
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_eq_bytes_val",
                al_sym("pa"),
                al_sym("cnt"),
                al_sym("pb"),
                al_sym("cnt")
              )
            ),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_eq_bytes_val",
                al_sym("pa"),
                al_sym("cnt"),
                al_sym("pb"),
                al_sym("cnt")
              )
            )
          )
        )
      )
    )
  );
}

/// Clone a u8-vec (charging sandbox copy fuel when sb == 2) and return the fresh val.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_clone_u8v_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_clone_u8v",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("dlen"), al_sym("i64")),
      sexp(al_sym("sb"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("total"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("+"), al_sym("dlen"), int64_t{23}), int64_t{-8})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("shr"), al_sym("total"), int64_t{6})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("total"))),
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
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("total"), int64_t{8}), int64_t{248})
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("obj"), int64_t{5}))
        )
      )
    )
  );
}

/// Clone an i32-vec (charging sandbox copy fuel when sb == 2) and return the fresh val.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_clone_i32v_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_clone_i32v",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("dlen"), al_sym("i64")),
      sexp(al_sym("sb"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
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
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("shr"), al_sym("total"), int64_t{6})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("total"))),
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
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("total"), int64_t{8}), int64_t{184})
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("obj"), int64_t{5}))
        )
      )
    )
  );
}

/// Hardware leaf stubs for R4 byte-lane builtins (replaced by hand-assembled AVX2/SSSE3 or NEON leaves).
// local
[[nodiscard]] AlVal xa_air_rt_w1f_r4_hw_stubs() {
  return al_list(
    sexp(
      al_sym("routine"),
      "rt_r4_byte_op_hw",
      sexp(
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("dst"), al_sym("i64")),
        sexp(al_sym("a"), al_sym("i64")),
        sexp(al_sym("b"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("attrs"),
        al_sym("noguard"),
        al_sym("noinline"),
        al_sym("x64-hw-leaf"),
        al_sym("a64-media-hw")
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_r4_swizzle4_hw",
      sexp(
        sexp(al_sym("dst"), al_sym("i64")),
        sexp(al_sym("src"), al_sym("i64")),
        sexp(al_sym("perm"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("attrs"),
        al_sym("noguard"),
        al_sym("noinline"),
        al_sym("x64-hw-leaf"),
        al_sym("a64-media-hw")
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_r4_deinterleave_hw",
      sexp(
        sexp(al_sym("dst"), al_sym("i64")),
        sexp(al_sym("dstr"), al_sym("i64")),
        sexp(al_sym("src"), al_sym("i64")),
        sexp(al_sym("ch"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("attrs"),
        al_sym("noguard"),
        al_sym("noinline"),
        al_sym("x64-hw-leaf"),
        al_sym("a64-media-hw")
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_r4_interleave_hw",
      sexp(
        sexp(al_sym("dst"), al_sym("i64")),
        sexp(al_sym("src"), al_sym("i64")),
        sexp(al_sym("sstr"), al_sym("i64")),
        sexp(al_sym("ch"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("attrs"),
        al_sym("noguard"),
        al_sym("noinline"),
        al_sym("x64-hw-leaf"),
        al_sym("a64-media-hw")
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_r4_macc_u8_hw",
      sexp(
        sexp(al_sym("dst"), al_sym("i64")),
        sexp(al_sym("ptrs"), al_sym("i64")),
        sexp(al_sym("spec"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("attrs"),
        al_sym("noguard"),
        al_sym("noinline"),
        al_sym("x64-hw-leaf"),
        al_sym("a64-media-hw")
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_r4_resample_h_hw",
      sexp(
        sexp(al_sym("dst16"), al_sym("i64")),
        sexp(al_sym("src"), al_sym("i64")),
        sexp(al_sym("tidx"), al_sym("i64")),
        sexp(al_sym("tw"), al_sym("i64")),
        sexp(al_sym("toff"), al_sym("i64")),
        sexp(al_sym("params"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("attrs"),
        al_sym("noguard"),
        al_sym("noinline"),
        al_sym("x64-hw-leaf"),
        al_sym("a64-media-hw")
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_r4_resample_v16_hw",
      sexp(
        sexp(al_sym("dst"), al_sym("i64")),
        sexp(al_sym("hbuf"), al_sym("i64")),
        sexp(al_sym("hstr"), al_sym("i64")),
        sexp(al_sym("tidx"), al_sym("i64")),
        sexp(al_sym("tw"), al_sym("i64")),
        sexp(al_sym("desc"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("attrs"),
        al_sym("noguard"),
        al_sym("noinline"),
        al_sym("x64-hw-leaf"),
        al_sym("a64-media-hw")
      ),
      sexp(al_sym("ret"), int64_t{0})
    )
  );
}

/// Portable scalar loop for u8-vec-byte-op (ops 0..5, forward when bwd == 0 else backward).
// local
[[nodiscard]] AlVal xa_air_rt_w1f_u8_byte_op_sw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_byte_op_sw",
    sexp(
      sexp(al_sym("op"), al_sym("i64")),
      sexp(al_sym("dp"), al_sym("i64")),
      sexp(al_sym("ap"), al_sym("i64")),
      sexp(al_sym("bp"), al_sym("i64")),
      sexp(al_sym("cnt"), al_sym("i64")),
      sexp(al_sym("bwd"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("i"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("bwd"), int64_t{0}),
            sexp(al_sym("-"), al_sym("cnt"), int64_t{1}),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("step"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("bwd"), int64_t{0}),
            int64_t{-1},
            int64_t{1}
          )
        ),
        sexp(al_sym("rem"), al_sym("i64"), al_sym("cnt"))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("x"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("ap")), al_sym("i"))
              )
            ),
            sexp(
              al_sym("y"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("bp")), al_sym("i"))
              )
            ),
            sexp(
              al_sym("r"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("op"), int64_t{0}),
                sexp(al_sym("+"), al_sym("x"), al_sym("y")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{1}),
                  sexp(al_sym("-"), al_sym("x"), al_sym("y")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("op"), int64_t{2}),
                    sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("x"), al_sym("y")), int64_t{1}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("op"), int64_t{3}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">="), al_sym("x"), al_sym("y")),
                        sexp(al_sym("-"), al_sym("x"), al_sym("y")),
                        sexp(al_sym("-"), al_sym("y"), al_sym("x"))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("op"), int64_t{4}),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("<"), al_sym("x"), al_sym("y")),
                          al_sym("x"),
                          al_sym("y")
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">"), al_sym("x"), al_sym("y")),
                          al_sym("x"),
                          al_sym("y")
                        )
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), al_sym("dp")),
            al_sym("i"),
            sexp(al_sym("trunc"), al_sym("i8"), al_sym("r"))
          )
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("step"))),
        sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{1}))
      )
    )
  );
}

/// Checked byte-lane binary op: (u8-vec-byte-op op dst doff a aoff b boff count) -> u8-vec.
/// Validates tags/bounds/op, handles two-source aliasing snapshots, charges sandbox fuel, and dispatches to SIMD.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_u8_byte_op_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_byte_op",
    sexp(
      sexp(al_sym("op_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("a"), al_sym("val")),
      sexp(al_sym("aoff_v"), al_sym("val")),
      sexp(al_sym("b"), al_sym("val")),
      sexp(al_sym("boff_v"), al_sym("val")),
      sexp(al_sym("cnt_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("aw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
        sexp(al_sym("bw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("atg"), al_sym("i64"), sexp(al_sym("and"), al_sym("aw"), int64_t{7})),
          sexp(al_sym("btg"), al_sym("i64"), sexp(al_sym("and"), al_sym("bw"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("atg"), int64_t{2}),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), al_sym("atg"), int64_t{5}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("aw")), int64_t{-5}),
                  int64_t{248}
                ),
                int64_t{248}
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_err_type_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("btg"), int64_t{2}),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), al_sym("btg"), int64_t{5}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bw")), int64_t{-5}),
                  int64_t{248}
                ),
                int64_t{248}
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_err_type_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("op_v")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("doff_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("aoff_v")),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("val->i64"), al_sym("boff_v")),
                    sexp(al_sym("val->i64"), al_sym("cnt_v"))
                  )
                )
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("op"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("op_v")), int64_t{3})
            ),
            sexp(
              al_sym("doff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
            ),
            sexp(
              al_sym("aoff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("aoff_v")), int64_t{3})
            ),
            sexp(
              al_sym("boff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("boff_v")), int64_t{3})
            ),
            sexp(
              al_sym("cnt"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3})
            ),
            sexp(
              al_sym("dlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
            ),
            sexp(
              al_sym("alen"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("atg"), int64_t{2}),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("aw")), int64_t{6}),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("aw")), int64_t{3})
              )
            ),
            sexp(
              al_sym("blen"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("btg"), int64_t{2}),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bw")), int64_t{6}),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bw")), int64_t{3})
              )
            ),
            sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("op"), int64_t{5}),
              sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
              sexp(al_sym("u>"), al_sym("aoff"), al_sym("alen")),
              sexp(al_sym("u>"), al_sym("boff"), al_sym("blen")),
              sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))),
              sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("alen"), al_sym("aoff"))),
              sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("blen"), al_sym("boff")))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("dst"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("cnt"), int64_t{6}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("bwd_a"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("dw"), al_sym("aw")),
                    sexp(al_sym("u<"), al_sym("aoff"), al_sym("doff")),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("aoff")), al_sym("cnt"))
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("fwd_a"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("dw"), al_sym("aw")),
                    sexp(al_sym("u<"), al_sym("doff"), al_sym("aoff")),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("aoff"), al_sym("doff")), al_sym("cnt"))
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("bwd_b"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("dw"), al_sym("bw")),
                    sexp(al_sym("u<"), al_sym("boff"), al_sym("doff")),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("boff")), al_sym("cnt"))
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("fwd_b"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("dw"), al_sym("bw")),
                    sexp(al_sym("u<"), al_sym("doff"), al_sym("boff")),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("boff"), al_sym("doff")), al_sym("cnt"))
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("any_bwd"),
                al_sym("i64"),
                sexp(al_sym("or"), al_sym("bwd_a"), al_sym("bwd_b"))
              ),
              sexp(
                al_sym("any_fwd"),
                al_sym("i64"),
                sexp(al_sym("or"), al_sym("fwd_a"), al_sym("fwd_b"))
              ),
              sexp(
                al_sym("conflict"),
                al_sym("i64"),
                sexp(al_sym("and"), al_sym("any_bwd"), al_sym("any_fwd"))
              ),
              sexp(
                al_sym("in_p"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                    sexp(al_sym("=="), al_sym("conflict"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                      int64_t{1}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                  al_sym("dst"),
                  sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                )
              ),
              sexp(
                al_sym("dp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                  al_sym("doff")
                )
              ),
              sexp(
                al_sym("ap"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("val->i64"), al_sym("a")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("atg"), int64_t{2}),
                      int64_t{14},
                      int64_t{11}
                    )
                  ),
                  al_sym("aoff")
                )
              ),
              sexp(
                al_sym("bp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("val->i64"), al_sym("b")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("btg"), int64_t{2}),
                      int64_t{14},
                      int64_t{11}
                    )
                  ),
                  al_sym("boff")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                sexp(al_sym("!="), al_sym("any_bwd"), int64_t{0})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1f_u8_byte_op_sw",
                  al_sym("op"),
                  al_sym("dp"),
                  al_sym("ap"),
                  al_sym("bp"),
                  al_sym("cnt"),
                  int64_t{1}
                ),
                sexp(al_sym("ret"), al_sym("out"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("done"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("impl"),
                sexp(
                  al_sym("wasm32"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">="), al_sym("cnt"), int64_t{16}),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{1}),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-16})),
                      sexp(
                        al_sym("call"),
                        "rt_r4_byte_op_hw",
                        al_sym("op"),
                        al_sym("dp"),
                        al_sym("ap"),
                        al_sym("bp"),
                        al_sym("done"),
                        int64_t{1}
                      )
                    )
                  )
                ),
                sexp(al_sym("windows"), sexp(al_sym("progn"))),
                sexp(
                  al_sym("aarch64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">="), al_sym("cnt"), int64_t{16}),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-16})),
                      sexp(
                        al_sym("call"),
                        "rt_r4_byte_op_hw",
                        al_sym("op"),
                        al_sym("dp"),
                        al_sym("ap"),
                        al_sym("bp"),
                        al_sym("done"),
                        int64_t{1}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("cnt"), int64_t{16}),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
                          sexp(al_sym(">="), al_sym("cnt"), int64_t{32})
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-32})),
                          sexp(
                            al_sym("call"),
                            "rt_r4_byte_op_hw",
                            al_sym("op"),
                            al_sym("dp"),
                            al_sym("ap"),
                            al_sym("bp"),
                            al_sym("done"),
                            int64_t{2}
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{8}), int64_t{0}),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-16})),
                            sexp(
                              al_sym("call"),
                              "rt_r4_byte_op_hw",
                              al_sym("op"),
                              al_sym("dp"),
                              al_sym("ap"),
                              al_sym("bp"),
                              al_sym("done"),
                              int64_t{1}
                            )
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("done"), al_sym("cnt")),
                sexp(
                  al_sym("call-void"),
                  "rt_w1f_u8_byte_op_sw",
                  al_sym("op"),
                  sexp(al_sym("+"), al_sym("dp"), al_sym("done")),
                  sexp(al_sym("+"), al_sym("ap"), al_sym("done")),
                  sexp(al_sym("+"), al_sym("bp"), al_sym("done")),
                  sexp(al_sym("-"), al_sym("cnt"), al_sym("done")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("ret"), al_sym("out"))
            )
          )
        )
      )
    )
  );
}

/// Checked 256-entry byte LUT lookup: (u8-vec-lut256 dst doff src soff lut count) -> u8-vec.
/// Uses an 8x-unrolled byte lookup loop after validating tags, bounds, overlap, and sandbox fuel.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_u8_lut256_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_lut256",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("src"), al_sym("val")),
      sexp(al_sym("soff_v"), al_sym("val")),
      sexp(al_sym("lut"), al_sym("val")),
      sexp(al_sym("cnt_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("src"))),
        sexp(al_sym("lw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lut")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("sw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("lw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("lw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("doff_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("soff_v")),
                sexp(al_sym("val->i64"), al_sym("cnt_v"))
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("doff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
          ),
          sexp(
            al_sym("soff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("soff_v")), int64_t{3})
          ),
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3})
          ),
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{3})
          ),
          sexp(
            al_sym("llen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("lw")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u<"), al_sym("llen"), int64_t{256}),
            sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
            sexp(al_sym("u>"), al_sym("soff"), al_sym("slen")),
            sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))),
            sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("slen"), al_sym("soff")))
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("dst"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("cnt"), int64_t{6}))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("ov_lut"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("dw"), al_sym("lw")),
                  sexp(al_sym("u<"), al_sym("doff"), int64_t{256})
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("ov_src"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("dw"), al_sym("sw")),
                  sexp(al_sym("u<"), al_sym("soff"), al_sym("doff")),
                  sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("soff")), al_sym("cnt"))
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("in_p"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                  sexp(al_sym("=="), al_sym("ov_lut"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("ov_src"), int64_t{0}),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                    int64_t{1}
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                al_sym("dst"),
                sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
              )
            ),
            sexp(
              al_sym("dp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                al_sym("doff")
              )
            ),
            sexp(
              al_sym("sp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{11}),
                al_sym("soff")
              )
            ),
            sexp(
              al_sym("lp"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("lut")), int64_t{11})
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("lim8"), al_sym("i64"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-8}))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("lim8")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sptr"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sp"), al_sym("i")))
                ),
                sexp(
                  al_sym("dptr"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dp"), al_sym("i")))
                ),
                sexp(al_sym("lptr"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("lp")))
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("dptr"),
                int64_t{0},
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("lptr"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sptr"), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("dptr"),
                int64_t{1},
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("lptr"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sptr"), int64_t{1})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("dptr"),
                int64_t{2},
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("lptr"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sptr"), int64_t{2})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("dptr"),
                int64_t{3},
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("lptr"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sptr"), int64_t{3})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("dptr"),
                int64_t{4},
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("lptr"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sptr"), int64_t{4})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("dptr"),
                int64_t{5},
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("lptr"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sptr"), int64_t{5})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("dptr"),
                int64_t{6},
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("lptr"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sptr"), int64_t{6})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("dptr"),
                int64_t{7},
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("lptr"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sptr"), int64_t{7})
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("dp")),
              al_sym("i"),
              sexp(
                al_sym("load"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("lp")),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("sp")), al_sym("i"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  );
}

/// Portable scalar loop for u8-vec-swizzle4 (4-byte pixel lane permutation with 0x00 / 0xff constants).
// local
[[nodiscard]] AlVal xa_air_rt_w1f_u8_swizzle4_sw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_swizzle4_sw",
    sexp(
      sexp(al_sym("dp"), al_sym("i64")),
      sexp(al_sym("sp"), al_sym("i64")),
      sexp(al_sym("perm"), al_sym("i64")),
      sexp(al_sym("cnt"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("s0"), al_sym("i64"), sexp(al_sym("and"), al_sym("perm"), int64_t{7})),
        sexp(
          al_sym("s1"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("perm"), int64_t{3}), int64_t{7})
        ),
        sexp(
          al_sym("s2"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("perm"), int64_t{6}), int64_t{7})
        ),
        sexp(
          al_sym("s3"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("perm"), int64_t{9}), int64_t{7})
        ),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("shl"), al_sym("i"), int64_t{2})),
            sexp(
              al_sym("sptr"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sp"), al_sym("off")))
            ),
            sexp(
              al_sym("dptr"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dp"), al_sym("off")))
            ),
            sexp(
              al_sym("b0"),
              al_sym("i8"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("s0"), int64_t{4}),
                sexp(al_sym("load"), al_sym("i8"), al_sym("sptr"), al_sym("s0")),
                sexp(
                  al_sym("trunc"),
                  al_sym("i8"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("s0"), int64_t{4}),
                    int64_t{0},
                    int64_t{255}
                  )
                )
              )
            ),
            sexp(
              al_sym("b1"),
              al_sym("i8"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("s1"), int64_t{4}),
                sexp(al_sym("load"), al_sym("i8"), al_sym("sptr"), al_sym("s1")),
                sexp(
                  al_sym("trunc"),
                  al_sym("i8"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("s1"), int64_t{4}),
                    int64_t{0},
                    int64_t{255}
                  )
                )
              )
            ),
            sexp(
              al_sym("b2"),
              al_sym("i8"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("s2"), int64_t{4}),
                sexp(al_sym("load"), al_sym("i8"), al_sym("sptr"), al_sym("s2")),
                sexp(
                  al_sym("trunc"),
                  al_sym("i8"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("s2"), int64_t{4}),
                    int64_t{0},
                    int64_t{255}
                  )
                )
              )
            ),
            sexp(
              al_sym("b3"),
              al_sym("i8"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("s3"), int64_t{4}),
                sexp(al_sym("load"), al_sym("i8"), al_sym("sptr"), al_sym("s3")),
                sexp(
                  al_sym("trunc"),
                  al_sym("i8"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("s3"), int64_t{4}),
                    int64_t{0},
                    int64_t{255}
                  )
                )
              )
            )
          ),
          sexp(al_sym("store"), al_sym("i8"), al_sym("dptr"), int64_t{0}, al_sym("b0")),
          sexp(al_sym("store"), al_sym("i8"), al_sym("dptr"), int64_t{1}, al_sym("b1")),
          sexp(al_sym("store"), al_sym("i8"), al_sym("dptr"), int64_t{2}, al_sym("b2")),
          sexp(al_sym("store"), al_sym("i8"), al_sym("dptr"), int64_t{3}, al_sym("b3"))
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      )
    )
  );
}

/// Checked 4-byte pixel swizzle: (u8-vec-swizzle4 dst doff src soff perm count-px) -> u8-vec.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_u8_swizzle4_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_swizzle4",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("src"), al_sym("val")),
      sexp(al_sym("soff_v"), al_sym("val")),
      sexp(al_sym("perm_v"), al_sym("val")),
      sexp(al_sym("cnt_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("src")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("sw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("perm_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("doff_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("soff_v")),
                sexp(al_sym("val->i64"), al_sym("cnt_v"))
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("doff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
          ),
          sexp(
            al_sym("soff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("soff_v")), int64_t{3})
          ),
          sexp(
            al_sym("perm"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("perm_v")), int64_t{3})
          ),
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3})
          ),
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("perm"), int64_t{12}), int64_t{0}),
            sexp(al_sym("u>"), sexp(al_sym("and"), al_sym("perm"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("u>"),
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("perm"), int64_t{3}), int64_t{7}),
              int64_t{5}
            ),
            sexp(
              al_sym("u>"),
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("perm"), int64_t{6}), int64_t{7}),
              int64_t{5}
            ),
            sexp(
              al_sym("u>"),
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("perm"), int64_t{9}), int64_t{7}),
              int64_t{5}
            ),
            sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
            sexp(al_sym("u>"), al_sym("soff"), al_sym("slen")),
            sexp(
              al_sym("u>"),
              al_sym("cnt"),
              sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), int64_t{2})
            ),
            sexp(
              al_sym("u>"),
              al_sym("cnt"),
              sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("slen"), al_sym("soff")), int64_t{2})
            )
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("dst"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(
              al_sym("+"),
              int64_t{1},
              sexp(al_sym("shr"), sexp(al_sym("shl"), al_sym("cnt"), int64_t{2}), int64_t{6})
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("nb"), al_sym("i64"), sexp(al_sym("shl"), al_sym("cnt"), int64_t{2})),
            sexp(
              al_sym("ov"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("dw"), al_sym("sw")),
                  sexp(al_sym("!="), al_sym("doff"), al_sym("soff")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("doff"), al_sym("soff")),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("soff"), al_sym("doff")), al_sym("nb")),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("soff")), al_sym("nb"))
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("in_p"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                  sexp(al_sym("=="), al_sym("ov"), int64_t{0}),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                    int64_t{1}
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                al_sym("dst"),
                sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
              )
            ),
            sexp(
              al_sym("dp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                al_sym("doff")
              )
            ),
            sexp(
              al_sym("sp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{11}),
                al_sym("soff")
              )
            ),
            sexp(al_sym("done"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("wasm32"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("cnt"), int64_t{4}),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{1}),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-4})),
                  sexp(
                    al_sym("call"),
                    "rt_r4_swizzle4_hw",
                    al_sym("dp"),
                    al_sym("sp"),
                    al_sym("perm"),
                    al_sym("done"),
                    int64_t{1}
                  )
                )
              )
            ),
            sexp(al_sym("windows"), sexp(al_sym("progn"))),
            sexp(
              al_sym("aarch64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("cnt"), int64_t{4}),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-4})),
                  sexp(
                    al_sym("call"),
                    "rt_r4_swizzle4_hw",
                    al_sym("dp"),
                    al_sym("sp"),
                    al_sym("perm"),
                    al_sym("done"),
                    int64_t{1}
                  )
                )
              )
            ),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("cnt"), int64_t{4}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
                      sexp(al_sym(">="), al_sym("cnt"), int64_t{8})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-8})),
                      sexp(
                        al_sym("call"),
                        "rt_r4_swizzle4_hw",
                        al_sym("dp"),
                        al_sym("sp"),
                        al_sym("perm"),
                        al_sym("done"),
                        int64_t{2}
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{8}), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-4})),
                        sexp(
                          al_sym("call"),
                          "rt_r4_swizzle4_hw",
                          al_sym("dp"),
                          al_sym("sp"),
                          al_sym("perm"),
                          al_sym("done"),
                          int64_t{1}
                        )
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("done"), al_sym("cnt")),
            sexp(
              al_sym("call-void"),
              "rt_w1f_u8_swizzle4_sw",
              sexp(al_sym("+"), al_sym("dp"), sexp(al_sym("shl"), al_sym("done"), int64_t{2})),
              sexp(al_sym("+"), al_sym("sp"), sexp(al_sym("shl"), al_sym("done"), int64_t{2})),
              al_sym("perm"),
              sexp(al_sym("-"), al_sym("cnt"), al_sym("done"))
            )
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  );
}

/// Portable scalar deinterleave/interleave loops for ch in {2, 3, 4}.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_u8_interleave_sw_routines() {
  return al_list(
    sexp(
      al_sym("routine"),
      "rt_w1f_u8_deinterleave_sw",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("dstr"), al_sym("i64")),
        sexp(al_sym("sp"), al_sym("i64")),
        sexp(al_sym("ch"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
              sexp(
                al_sym("sb"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("sp"), sexp(al_sym("*"), al_sym("i"), al_sym("ch")))
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("c"), al_sym("ch")),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("dp"), sexp(al_sym("*"), al_sym("c"), al_sym("dstr")))
                ),
                al_sym("i"),
                sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("sb")), al_sym("c"))
              ),
              sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1}))
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1f_u8_interleave_sw",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("sp"), al_sym("i64")),
        sexp(al_sym("sstr"), al_sym("i64")),
        sexp(al_sym("ch"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
              sexp(
                al_sym("db"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("dp"), sexp(al_sym("*"), al_sym("i"), al_sym("ch")))
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("c"), al_sym("ch")),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("db")),
                al_sym("c"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("sp"), sexp(al_sym("*"), al_sym("c"), al_sym("sstr")))
                  ),
                  al_sym("i")
                )
              ),
              sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1}))
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      )
    )
  );
}

/// Checked deinterleave: (u8-vec-deinterleave dst doff dstride src soff ch count-px) -> u8-vec.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_u8_deinterleave_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_deinterleave",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("dstr_v"), al_sym("val")),
      sexp(al_sym("src"), al_sym("val")),
      sexp(al_sym("soff_v"), al_sym("val")),
      sexp(al_sym("ch_v"), al_sym("val")),
      sexp(al_sym("cnt_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("src")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("sw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("ch_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("doff_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("dstr_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("soff_v")),
                  sexp(al_sym("val->i64"), al_sym("cnt_v"))
                )
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("doff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
          ),
          sexp(
            al_sym("dstr"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("dstr_v")), int64_t{3})
          ),
          sexp(
            al_sym("soff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("soff_v")), int64_t{3})
          ),
          sexp(
            al_sym("ch"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("ch_v")), int64_t{3})
          ),
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3})
          ),
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("ch"), int64_t{2}),
            sexp(al_sym(">"), al_sym("ch"), int64_t{4}),
            sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
            sexp(al_sym("<"), al_sym("dstr"), al_sym("cnt")),
            sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
            sexp(al_sym("u>"), al_sym("soff"), al_sym("slen")),
            sexp(
              al_sym("u>"),
              al_sym("cnt"),
              sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("slen"), al_sym("soff")), al_sym("ch"))
            )
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("cnt"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))),
              sexp(
                al_sym("u>"),
                sexp(al_sym("-"), al_sym("ch"), int64_t{1}),
                sexp(
                  al_sym("udiv"),
                  sexp(al_sym("-"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), al_sym("cnt")),
                  al_sym("dstr")
                )
              )
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("dst"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(
              al_sym("+"),
              int64_t{1},
              sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("ch"), al_sym("cnt")), int64_t{6})
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("dspan"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("*"), sexp(al_sym("-"), al_sym("ch"), int64_t{1}), al_sym("dstr")),
                al_sym("cnt")
              )
            ),
            sexp(al_sym("sspan"), al_sym("i64"), sexp(al_sym("*"), al_sym("ch"), al_sym("cnt"))),
            sexp(
              al_sym("ov"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("dw"), al_sym("sw")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("doff"), al_sym("soff")),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("soff"), al_sym("doff")), al_sym("dspan")),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("soff")), al_sym("sspan"))
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("in_p"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                  sexp(al_sym("=="), al_sym("ov"), int64_t{0}),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                    int64_t{1}
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                al_sym("dst"),
                sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
              )
            ),
            sexp(
              al_sym("dp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                al_sym("doff")
              )
            ),
            sexp(
              al_sym("sp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{11}),
                al_sym("soff")
              )
            ),
            sexp(al_sym("done"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("wasm32"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("cnt"), int64_t{16}),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{1}),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-16})),
                  sexp(
                    al_sym("call"),
                    "rt_r4_deinterleave_hw",
                    al_sym("dp"),
                    al_sym("dstr"),
                    al_sym("sp"),
                    al_sym("ch"),
                    al_sym("done"),
                    int64_t{1}
                  )
                )
              )
            ),
            sexp(al_sym("windows"), sexp(al_sym("progn"))),
            sexp(
              al_sym("aarch64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("cnt"), int64_t{16}),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-16})),
                  sexp(
                    al_sym("call"),
                    "rt_r4_deinterleave_hw",
                    al_sym("dp"),
                    al_sym("dstr"),
                    al_sym("sp"),
                    al_sym("ch"),
                    al_sym("done"),
                    int64_t{1}
                  )
                )
              )
            ),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("cnt"), int64_t{16}),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{12}),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-16})),
                  sexp(
                    al_sym("call"),
                    "rt_r4_deinterleave_hw",
                    al_sym("dp"),
                    al_sym("dstr"),
                    al_sym("sp"),
                    al_sym("ch"),
                    al_sym("done"),
                    int64_t{1}
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("done"), al_sym("cnt")),
            sexp(
              al_sym("call-void"),
              "rt_w1f_u8_deinterleave_sw",
              sexp(al_sym("+"), al_sym("dp"), al_sym("done")),
              al_sym("dstr"),
              sexp(al_sym("+"), al_sym("sp"), sexp(al_sym("*"), al_sym("done"), al_sym("ch"))),
              al_sym("ch"),
              sexp(al_sym("-"), al_sym("cnt"), al_sym("done"))
            )
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  );
}

/// Checked interleave: (u8-vec-interleave dst doff src soff sstride ch count-px) -> u8-vec.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_u8_interleave_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_interleave",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("src"), al_sym("val")),
      sexp(al_sym("soff_v"), al_sym("val")),
      sexp(al_sym("sstr_v"), al_sym("val")),
      sexp(al_sym("ch_v"), al_sym("val")),
      sexp(al_sym("cnt_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("src")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("sw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("ch_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("doff_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("soff_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("sstr_v")),
                  sexp(al_sym("val->i64"), al_sym("cnt_v"))
                )
              )
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("doff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
          ),
          sexp(
            al_sym("soff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("soff_v")), int64_t{3})
          ),
          sexp(
            al_sym("sstr"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("sstr_v")), int64_t{3})
          ),
          sexp(
            al_sym("ch"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("ch_v")), int64_t{3})
          ),
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3})
          ),
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("ch"), int64_t{2}),
            sexp(al_sym(">"), al_sym("ch"), int64_t{4}),
            sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
            sexp(al_sym("<"), al_sym("sstr"), al_sym("cnt")),
            sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
            sexp(al_sym("u>"), al_sym("soff"), al_sym("slen")),
            sexp(
              al_sym("u>"),
              al_sym("cnt"),
              sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), al_sym("ch"))
            )
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("cnt"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("slen"), al_sym("soff"))),
              sexp(
                al_sym("u>"),
                sexp(al_sym("-"), al_sym("ch"), int64_t{1}),
                sexp(
                  al_sym("udiv"),
                  sexp(al_sym("-"), sexp(al_sym("-"), al_sym("slen"), al_sym("soff")), al_sym("cnt")),
                  al_sym("sstr")
                )
              )
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("dst"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(
              al_sym("+"),
              int64_t{1},
              sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("ch"), al_sym("cnt")), int64_t{6})
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("dspan"), al_sym("i64"), sexp(al_sym("*"), al_sym("ch"), al_sym("cnt"))),
            sexp(
              al_sym("sspan"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("*"), sexp(al_sym("-"), al_sym("ch"), int64_t{1}), al_sym("sstr")),
                al_sym("cnt")
              )
            ),
            sexp(
              al_sym("ov"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("dw"), al_sym("sw")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("doff"), al_sym("soff")),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("soff"), al_sym("doff")), al_sym("dspan")),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("soff")), al_sym("sspan"))
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("in_p"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                  sexp(al_sym("=="), al_sym("ov"), int64_t{0}),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                    int64_t{1}
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                al_sym("dst"),
                sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
              )
            ),
            sexp(
              al_sym("dp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                al_sym("doff")
              )
            ),
            sexp(
              al_sym("sp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{11}),
                al_sym("soff")
              )
            ),
            sexp(al_sym("done"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("wasm32"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("cnt"), int64_t{16}),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{1}),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-16})),
                  sexp(
                    al_sym("call"),
                    "rt_r4_interleave_hw",
                    al_sym("dp"),
                    al_sym("sp"),
                    al_sym("sstr"),
                    al_sym("ch"),
                    al_sym("done"),
                    int64_t{1}
                  )
                )
              )
            ),
            sexp(al_sym("windows"), sexp(al_sym("progn"))),
            sexp(
              al_sym("aarch64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("cnt"), int64_t{16}),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-16})),
                  sexp(
                    al_sym("call"),
                    "rt_r4_interleave_hw",
                    al_sym("dp"),
                    al_sym("sp"),
                    al_sym("sstr"),
                    al_sym("ch"),
                    al_sym("done"),
                    int64_t{1}
                  )
                )
              )
            ),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("cnt"), int64_t{16}),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{12}),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-16})),
                  sexp(
                    al_sym("call"),
                    "rt_r4_interleave_hw",
                    al_sym("dp"),
                    al_sym("sp"),
                    al_sym("sstr"),
                    al_sym("ch"),
                    al_sym("done"),
                    int64_t{1}
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("done"), al_sym("cnt")),
            sexp(
              al_sym("call-void"),
              "rt_w1f_u8_interleave_sw",
              sexp(al_sym("+"), al_sym("dp"), sexp(al_sym("*"), al_sym("done"), al_sym("ch"))),
              sexp(al_sym("+"), al_sym("sp"), al_sym("done")),
              al_sym("sstr"),
              al_sym("ch"),
              sexp(al_sym("-"), al_sym("cnt"), al_sym("done"))
            )
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  );
}

/// Portable scalar loop for u8-vec-macc-u8: exact signed 32-bit multiply-accumulate over 1..4 u8 lanes.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_u8_macc_sw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_macc_sw",
    sexp(
      sexp(al_sym("dp"), al_sym("i64")),
      sexp(al_sym("ptrs"), al_sym("i64")),
      sexp(al_sym("spec"), al_sym("i64")),
      sexp(al_sym("start"), al_sym("i64")),
      sexp(al_sym("cnt"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("nl"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("spec")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("bias"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("spec")),
            int64_t{80}
          )
        ),
        sexp(
          al_sym("sh"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("spec")),
            int64_t{88}
          )
        ),
        sexp(al_sym("i"), al_sym("i64"), al_sym("start")),
        sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("start"), al_sym("cnt")))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("end")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("acc"), al_sym("i64"), al_sym("bias")),
            sexp(al_sym("k"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("nl")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("sp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ptrs")),
                    sexp(al_sym("shl"), al_sym("k"), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("ck"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("spec")),
                    sexp(al_sym("shl"), sexp(al_sym("+"), int64_t{2}, al_sym("k")), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("stk"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("spec")),
                    sexp(al_sym("shl"), sexp(al_sym("+"), int64_t{6}, al_sym("k")), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("idx"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("stk"), int64_t{0}),
                    int64_t{0},
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("stk"), int64_t{0}),
                      sexp(al_sym("*"), al_sym("stk"), al_sym("i")),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("stk"), int64_t{-2}),
                        sexp(al_sym("shr"), al_sym("i"), int64_t{1}),
                        sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("i"), int64_t{1}), int64_t{1})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("bv"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("sp")),
                      al_sym("idx")
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(al_sym("+"), al_sym("acc"), sexp(al_sym("*"), al_sym("ck"), al_sym("bv")))
              )
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("sar"), al_sym("acc"), al_sym("sh"))),
              sexp(
                al_sym("cl"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("v"), int64_t{0}),
                  int64_t{0},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("v"), int64_t{255}),
                    int64_t{255},
                    al_sym("v")
                  )
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("dp")),
              al_sym("i"),
              sexp(al_sym("trunc"), al_sym("i8"), al_sym("cl"))
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      )
    )
  );
}

/// Validate one lane of u8-vec-macc-u8; returns required source span (>= 0) or -1 on error.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_u8_macc_lane_chk_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_macc_lane_chk",
    sexp(
      sexp(al_sym("ck"), al_sym("i64")),
      sexp(al_sym("stk"), al_sym("i64")),
      sexp(al_sym("ok"), al_sym("i64")),
      sexp(al_sym("slen"), al_sym("i64")),
      sexp(al_sym("cnt"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("<"), al_sym("ck"), int64_t{-65535}),
        sexp(al_sym(">"), al_sym("ck"), int64_t{65535}),
        sexp(al_sym("u>"), al_sym("ok"), al_sym("slen"))
      ),
      sexp(al_sym("ret"), int64_t{-1})
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("stk"), int64_t{0}),
        sexp(al_sym("!="), al_sym("stk"), int64_t{1}),
        sexp(al_sym("!="), al_sym("stk"), int64_t{2}),
        sexp(al_sym("!="), al_sym("stk"), int64_t{3}),
        sexp(al_sym("!="), al_sym("stk"), int64_t{4}),
        sexp(al_sym("!="), al_sym("stk"), int64_t{-2}),
        sexp(al_sym("!="), al_sym("stk"), int64_t{-4})
      ),
      sexp(al_sym("ret"), int64_t{-1})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), al_sym("ok")))),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("stk"), int64_t{0}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("rem"), int64_t{1}),
            int64_t{1},
            int64_t{-1}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("stk"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("rem"), int64_t{0}),
            sexp(
              al_sym("u>"),
              sexp(al_sym("-"), al_sym("cnt"), int64_t{1}),
              sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("rem"), int64_t{1}), al_sym("stk"))
            )
          ),
          sexp(al_sym("ret"), int64_t{-1}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("+"),
              sexp(al_sym("*"), sexp(al_sym("-"), al_sym("cnt"), int64_t{1}), al_sym("stk")),
              int64_t{1}
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("req"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("stk"), int64_t{-2}),
              sexp(
                al_sym("+"),
                sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("cnt"), int64_t{1}), int64_t{1}),
                int64_t{1}
              ),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("shl"),
                  sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("cnt"), int64_t{1}), int64_t{1}),
                  int64_t{1}
                ),
                int64_t{1}
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("req"), al_sym("rem")),
            al_sym("req"),
            int64_t{-1}
          )
        )
      )
    )
  );
}

/// Checked 1..4 lane u8 multiply-accumulate: (u8-vec-macc-u8 dst doff s0 s1 s2 s3 offs spec) -> u8-vec.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_u8_macc_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_u8_macc",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("s0"), al_sym("val")),
      sexp(al_sym("s1"), al_sym("val")),
      sexp(al_sym("s2"), al_sym("val")),
      sexp(al_sym("s3"), al_sym("val")),
      sexp(al_sym("offs"), al_sym("val")),
      sexp(al_sym("spec"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("w0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s0"))),
        sexp(al_sym("w1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s1"))),
        sexp(al_sym("w2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s2"))),
        sexp(al_sym("w3"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s3"))),
        sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offs"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("spec")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w0"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w0")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w0"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w1"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w1")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w1"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w2"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w2")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w2"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w3"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w3")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("w3"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ow")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{136}
          )
        ),
        sexp(al_sym("tailcall"), "rt_err_type_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{136}
          )
        ),
        sexp(al_sym("tailcall"), "rt_err_type_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ow")), int64_t{3}),
            int64_t{4}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3}),
            int64_t{12}
          )
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("doff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
          ),
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(al_sym("sp_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("pw"), int64_t{11})),
          sexp(al_sym("op_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("ow"), int64_t{11})),
          sexp(
            al_sym("nl"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sp_p")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sp_p")),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("bias"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sp_p")),
              int64_t{80}
            )
          ),
          sexp(
            al_sym("sh"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sp_p")),
              int64_t{88}
            )
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("nl"), int64_t{1}),
            sexp(al_sym(">"), al_sym("nl"), int64_t{4}),
            sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
            sexp(al_sym("<"), al_sym("bias"), int64_t{-536870912}),
            sexp(al_sym(">"), al_sym("bias"), int64_t{536870912}),
            sexp(al_sym("<"), al_sym("sh"), int64_t{0}),
            sexp(al_sym(">"), al_sym("sh"), int64_t{31}),
            sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
            sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")))
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("ov"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("wide"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("hw_done"), al_sym("i64"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-16})),
            sexp(al_sym("k"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("nl")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("skw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("k"), int64_t{0}),
                    al_sym("w0"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("k"), int64_t{1}),
                      al_sym("w1"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("k"), int64_t{2}),
                        al_sym("w2"),
                        al_sym("w3")
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("ck"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("sp_p")),
                    sexp(al_sym("shl"), sexp(al_sym("+"), int64_t{2}, al_sym("k")), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("stk"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("sp_p")),
                    sexp(al_sym("shl"), sexp(al_sym("+"), int64_t{6}, al_sym("k")), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("ok"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("op_p")),
                    sexp(al_sym("shl"), al_sym("k"), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("slen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("skw")), int64_t{3})
                ),
                sexp(
                  al_sym("req"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1f_u8_macc_lane_chk",
                    al_sym("ck"),
                    al_sym("stk"),
                    al_sym("ok"),
                    al_sym("slen"),
                    al_sym("cnt")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("req"), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("ck"), int64_t{-32767}),
                  sexp(al_sym(">"), al_sym("ck"), int64_t{32767})
                ),
                sexp(al_sym("set!"), al_sym("wide"), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">"), al_sym("hw_done"), int64_t{0}),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("stk"), int64_t{-4}),
                    sexp(al_sym(">="), al_sym("stk"), int64_t{2})
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("need"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("stk"), int64_t{-4}),
                        al_sym("hw_done"),
                        sexp(al_sym("*"), al_sym("hw_done"), al_sym("stk"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("slen"), al_sym("ok")), al_sym("need")),
                    sexp(
                      al_sym("set!"),
                      al_sym("hw_done"),
                      sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cnt"), int64_t{1}), int64_t{-16})
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("dw"), al_sym("skw")),
                  sexp(al_sym(">"), al_sym("cnt"), int64_t{0}),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("!="), al_sym("stk"), int64_t{1}),
                    sexp(al_sym("!="), al_sym("doff"), al_sym("ok"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("doff"), al_sym("ok")),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("ok"), al_sym("doff")), al_sym("cnt")),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("ok")), al_sym("req"))
                  ),
                  sexp(al_sym("set!"), al_sym("ov"), int64_t{1})
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("dst"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(
                al_sym("+"),
                int64_t{1},
                sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("nl"), al_sym("cnt")), int64_t{6})
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("in_p"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                    sexp(al_sym("=="), al_sym("ov"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                      int64_t{1}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                  al_sym("dst"),
                  sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                )
              ),
              sexp(
                al_sym("dp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                  al_sym("doff")
                )
              ),
              sexp(
                al_sym("o2"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("offs")), int64_t{11})
              ),
              sexp(
                al_sym("p2"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("spec")), int64_t{11})
              ),
              sexp(
                al_sym("ptrs"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{32}))
              ),
              sexp(al_sym("done"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ptrs")),
              int64_t{0},
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s0")), int64_t{11}),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("o2")), int64_t{0})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ptrs")),
              int64_t{8},
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s1")), int64_t{11}),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("o2")), int64_t{8})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ptrs")),
              int64_t{16},
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s2")), int64_t{11}),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("o2")), int64_t{16})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ptrs")),
              int64_t{24},
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s3")), int64_t{11}),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("o2")), int64_t{24})
              )
            ),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("wasm32"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("hw_done"), int64_t{16}),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{1}),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("done"), al_sym("hw_done")),
                    sexp(
                      al_sym("call"),
                      "rt_r4_macc_u8_hw",
                      al_sym("dp"),
                      al_sym("ptrs"),
                      al_sym("p2"),
                      al_sym("done"),
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(al_sym("windows"), sexp(al_sym("progn"))),
              sexp(
                al_sym("aarch64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("hw_done"), int64_t{16}),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("done"), al_sym("hw_done")),
                    sexp(
                      al_sym("call"),
                      "rt_r4_macc_u8_hw",
                      al_sym("dp"),
                      al_sym("ptrs"),
                      al_sym("p2"),
                      al_sym("done"),
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("hw_done"), int64_t{16}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("done"), al_sym("hw_done")),
                        sexp(
                          al_sym("call"),
                          "rt_r4_macc_u8_hw",
                          al_sym("dp"),
                          al_sym("ptrs"),
                          al_sym("p2"),
                          al_sym("done"),
                          int64_t{2}
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{8}), int64_t{0}),
                          sexp(al_sym("=="), al_sym("wide"), int64_t{0})
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("done"), al_sym("hw_done")),
                          sexp(
                            al_sym("call"),
                            "rt_r4_macc_u8_hw",
                            al_sym("dp"),
                            al_sym("ptrs"),
                            al_sym("p2"),
                            al_sym("done"),
                            int64_t{1}
                          )
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("done"), al_sym("cnt")),
              sexp(
                al_sym("call-void"),
                "rt_w1f_u8_macc_sw",
                al_sym("dp"),
                al_sym("ptrs"),
                al_sym("p2"),
                al_sym("done"),
                sexp(al_sym("-"), al_sym("cnt"), al_sym("done"))
              )
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// Portable scalar horizontal resampler (64-bit exact accumulators, deterministic clamp_i32 store).
// local
[[nodiscard]] AlVal xa_air_rt_w1f_resample_h_sw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_resample_h_sw",
    sexp(
      sexp(al_sym("dp"), al_sym("i64")),
      sexp(al_sym("sp"), al_sym("i64")),
      sexp(al_sym("tidx"), al_sym("i64")),
      sexp(al_sym("tw"), al_sym("i64")),
      sexp(al_sym("toff"), al_sym("i64")),
      sexp(al_sym("pp"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("ocnt"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{0})
        ),
        sexp(
          al_sym("ch"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{8})
        ),
        sexp(
          al_sym("mode"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{16})
        ),
        sexp(
          al_sym("rbias"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{24})
        ),
        sexp(
          al_sym("sdiv"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{32})
        ),
        sexp(al_sym("d"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("d"), al_sym("ocnt")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("t0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("toff")),
                sexp(al_sym("shl"), al_sym("d"), int64_t{3})
              )
            ),
            sexp(
              al_sym("t1"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("toff")),
                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("d"), int64_t{1}), int64_t{3})
              )
            ),
            sexp(al_sym("c"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("c"), al_sym("ch")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("sum"), al_sym("i64"), int64_t{0}),
                sexp(true, al_sym("i64"), al_sym("t0"))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), true, al_sym("t1")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("ti"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("tidx")),
                        sexp(al_sym("shl"), true, int64_t{3})
                      )
                    ),
                    sexp(
                      al_sym("w"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("tw")),
                        sexp(al_sym("shl"), true, int64_t{3})
                      )
                    ),
                    sexp(
                      al_sym("px"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("sp")),
                          sexp(al_sym("+"), sexp(al_sym("*"), al_sym("ti"), al_sym("ch")), al_sym("c"))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("sum"),
                    sexp(al_sym("+"), al_sym("sum"), sexp(al_sym("*"), al_sym("w"), al_sym("px")))
                  )
                ),
                sexp(al_sym("set!"), true, sexp(al_sym("+"), true, int64_t{1}))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("res"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                      sexp(al_sym("sar"), sexp(al_sym("+"), al_sym("sum"), al_sym("rbias")), al_sym("sdiv")),
                      sexp(
                        al_sym("udiv"),
                        sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("sum"), int64_t{8}), al_sym("rbias")),
                        al_sym("sdiv")
                      )
                    )
                  ),
                  sexp(
                    al_sym("cl"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("res"), int64_t{-2147483648}),
                      int64_t{-2147483648},
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("res"), int64_t{2147483647}),
                        int64_t{2147483647},
                        al_sym("res")
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("dp")),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("+"), sexp(al_sym("*"), al_sym("d"), al_sym("ch")), al_sym("c")),
                    int64_t{2}
                  ),
                  sexp(al_sym("trunc"), al_sym("i32"), al_sym("cl"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1}))
          )
        ),
        sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("+"), al_sym("d"), int64_t{1}))
      )
    )
  );
}

/// Metered tap-table validator for u8-vec-resample-h; returns saturated total_taps (>= 0) or -1 on error.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_resample_h_chk_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_resample_h_chk",
    sexp(
      sexp(al_sym("ocnt"), al_sym("i64")),
      sexp(al_sym("mode"), al_sym("i64")),
      sexp(al_sym("max_px"), al_sym("i64")),
      sexp(al_sym("tidx"), al_sym("i64")),
      sexp(al_sym("tw"), al_sym("i64")),
      sexp(al_sym("toff"), al_sym("i64")),
      sexp(al_sym("min_t"), al_sym("i64")),
      sexp(al_sym("sb"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
      sexp(
        al_sym("call-void"),
        "rt_w1d_sb_charge",
        sexp(
          al_sym("+"),
          int64_t{1},
          sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("ocnt"), int64_t{1}), int64_t{6})
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("prev"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("toff")),
            int64_t{0}
          )
        ),
        sexp(al_sym("tot"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("d"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("prev"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("prev"), al_sym("min_t"))
        ),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("d"), al_sym("ocnt")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nxt"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("toff")),
                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("d"), int64_t{1}), int64_t{3})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("nxt"), al_sym("prev")),
              sexp(al_sym("u>"), al_sym("nxt"), al_sym("min_t")),
              sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("nxt"), al_sym("prev")), int64_t{65536})
            ),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("nt"), al_sym("i64"), sexp(al_sym("-"), al_sym("nxt"), al_sym("prev")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("u>"),
                sexp(al_sym("-"), int64_t{4611686018427387903LL}, al_sym("tot")),
                al_sym("nt")
              ),
              sexp(al_sym("set!"), al_sym("tot"), sexp(al_sym("+"), al_sym("tot"), al_sym("nt"))),
              sexp(al_sym("set!"), al_sym("tot"), int64_t{4611686018427387903LL})
            )
          ),
          sexp(al_sym("set!"), al_sym("prev"), al_sym("nxt"))
        ),
        sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("+"), al_sym("d"), int64_t{1}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("tot"), int64_t{6}))
        )
      ),
      sexp(al_sym("set!"), al_sym("d"), int64_t{0}),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("d"), al_sym("ocnt")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              true,
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("toff")),
                sexp(al_sym("shl"), al_sym("d"), int64_t{3})
              )
            ),
            sexp(
              al_sym("t1"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("toff")),
                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("d"), int64_t{1}), int64_t{3})
              )
            ),
            sexp(al_sym("saw"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), true, al_sym("t1")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("ti"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tidx")),
                    sexp(al_sym("shl"), true, int64_t{3})
                  )
                ),
                sexp(
                  al_sym("w"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tw")),
                    sexp(al_sym("shl"), true, int64_t{3})
                  )
                ),
                sexp(
                  al_sym("aw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("w"), int64_t{0}),
                    sexp(al_sym("-"), int64_t{0}, al_sym("w")),
                    al_sym("w")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("ti"), int64_t{0}),
                  sexp(al_sym("u>="), al_sym("ti"), al_sym("max_px")),
                  sexp(al_sym("u>"), al_sym("aw"), int64_t{1048576}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("mode"), int64_t{1}),
                    sexp(al_sym("<"), al_sym("w"), int64_t{0})
                  )
                ),
                sexp(al_sym("ret"), int64_t{-1})
              ),
              sexp(al_sym("set!"), al_sym("saw"), sexp(al_sym("+"), al_sym("saw"), al_sym("aw"))),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("saw"), int64_t{1073741824}),
                sexp(al_sym("ret"), int64_t{-1})
              )
            ),
            sexp(al_sym("set!"), true, sexp(al_sym("+"), true, int64_t{1}))
          )
        ),
        sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("+"), al_sym("d"), int64_t{1}))
      ),
      sexp(al_sym("ret"), al_sym("tot"))
    )
  );
}

/// Checked horizontal resampler: (u8-vec-resample-h dst16 doff16 src soff taps-idx taps-w taps-off params) -> i32-vec.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_resample_h_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_resample_h",
    sexp(
      sexp(al_sym("dst16"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("src"), al_sym("val")),
      sexp(al_sym("soff_v"), al_sym("val")),
      sexp(al_sym("tidx"), al_sym("val")),
      sexp(al_sym("tw"), al_sym("val")),
      sexp(al_sym("toff"), al_sym("val")),
      sexp(al_sym("params"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst16"))),
        sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("src"))),
        sexp(al_sym("iw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("tidx"))),
        sexp(al_sym("ww"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("tw"))),
        sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("toff"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("params")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{184}
          )
        ),
        sexp(al_sym("tailcall"), "rt_err_type_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("sw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("iw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("iw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{136}
          ),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ww"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ww")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{136}
          ),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ow")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{136}
          ),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{136}
          )
        ),
        sexp(al_sym("tailcall"), "rt_err_type_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("doff_v")),
              sexp(al_sym("val->i64"), al_sym("soff_v"))
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3}),
          int64_t{5}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("doff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
          ),
          sexp(
            al_sym("soff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("soff_v")), int64_t{3})
          ),
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{3})
          ),
          sexp(al_sym("pp"), al_sym("i64"), sexp(al_sym("+"), al_sym("pw"), int64_t{11})),
          sexp(
            al_sym("ocnt"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{0})
          ),
          sexp(
            al_sym("ch"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{8})
          ),
          sexp(
            al_sym("mode"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{16})
          ),
          sexp(
            al_sym("rbias"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{24})
          ),
          sexp(
            al_sym("sdiv"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{32})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("ch"), int64_t{1}),
            sexp(al_sym(">"), al_sym("ch"), int64_t{4}),
            sexp(al_sym("<"), al_sym("ocnt"), int64_t{0}),
            sexp(al_sym("<"), al_sym("mode"), int64_t{0}),
            sexp(al_sym(">"), al_sym("mode"), int64_t{1}),
            sexp(al_sym("u>"), al_sym("soff"), al_sym("slen")),
            sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
            sexp(
              al_sym("u>"),
              al_sym("ocnt"),
              sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), al_sym("ch"))
            ),
            sexp(al_sym("<"), al_sym("rbias"), int64_t{-536870912}),
            sexp(al_sym(">"), al_sym("rbias"), int64_t{536870912}),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("sdiv"), int64_t{0}),
                sexp(al_sym(">"), al_sym("sdiv"), int64_t{30})
              ),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("sdiv"), int64_t{1}),
                sexp(al_sym("<"), al_sym("rbias"), int64_t{0})
              )
            ),
            sexp(
              al_sym("u>="),
              al_sym("ocnt"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ow")), int64_t{3})
            )
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("il"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("iw")), int64_t{3})
            ),
            sexp(
              al_sym("wl"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ww")), int64_t{3})
            ),
            sexp(
              al_sym("min_t"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("il"), al_sym("wl")),
                al_sym("il"),
                al_sym("wl")
              )
            ),
            sexp(
              al_sym("tot"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1f_resample_h_chk",
                al_sym("ocnt"),
                al_sym("mode"),
                sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("slen"), al_sym("soff")), al_sym("ch")),
                sexp(al_sym("+"), al_sym("iw"), int64_t{11}),
                sexp(al_sym("+"), al_sym("ww"), int64_t{11}),
                sexp(al_sym("+"), al_sym("ow"), int64_t{11}),
                al_sym("min_t"),
                al_sym("sb")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("tot"), int64_t{0}),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ocnt"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("dst16"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("m"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("tot"), al_sym("ocnt")),
                    al_sym("tot"),
                    al_sym("ocnt")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("u>"),
                  al_sym("m"),
                  sexp(al_sym("udiv"), int64_t{72057594037927935LL}, al_sym("ch"))
                ),
                sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{72057594037927935LL}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sb_charge",
                  sexp(
                    al_sym("+"),
                    int64_t{1},
                    sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("ch"), al_sym("m")), int64_t{6})
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("in_p"),
                al_sym("i64"),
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
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("dst16")), int64_t{5})
                      ),
                      int64_t{1}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                  al_sym("dst16"),
                  sexp(al_sym("call"), "rt_w1f_clone_i32v", al_sym("dst16"), al_sym("dlen"), al_sym("sb"))
                )
              ),
              sexp(
                al_sym("dp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                  sexp(al_sym("shl"), al_sym("doff"), int64_t{2})
                )
              ),
              sexp(
                al_sym("sp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{11}),
                  al_sym("soff")
                )
              ),
              sexp(
                al_sym("ip2"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("tidx")), int64_t{11})
              ),
              sexp(
                al_sym("wp2"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("tw")), int64_t{11})
              ),
              sexp(
                al_sym("op2"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("toff")), int64_t{11})
              ),
              sexp(
                al_sym("pp2"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("params")), int64_t{11})
              ),
              sexp(al_sym("ran_hw"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("wasm32"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("ch"), int64_t{4}),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{1}),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("call"),
                      "rt_r4_resample_h_hw",
                      al_sym("dp"),
                      al_sym("sp"),
                      al_sym("ip2"),
                      al_sym("wp2"),
                      al_sym("op2"),
                      al_sym("pp2")
                    ),
                    sexp(al_sym("set!"), al_sym("ran_hw"), int64_t{1})
                  )
                )
              ),
              sexp(al_sym("windows"), sexp(al_sym("progn"))),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("ch"), int64_t{4}),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("call"),
                      "rt_r4_resample_h_hw",
                      al_sym("dp"),
                      al_sym("sp"),
                      al_sym("ip2"),
                      al_sym("wp2"),
                      al_sym("op2"),
                      al_sym("pp2")
                    ),
                    sexp(al_sym("set!"), al_sym("ran_hw"), int64_t{1})
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ran_hw"), int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_w1f_resample_h_sw",
                al_sym("dp"),
                al_sym("sp"),
                al_sym("ip2"),
                al_sym("wp2"),
                al_sym("op2"),
                al_sym("pp2")
              )
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// Portable scalar vertical resampler row loop (exact signed 64-bit accumulators for all i32 hbuf values).
// local
[[nodiscard]] AlVal xa_air_rt_w1f_resample_v16_sw_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_resample_v16_sw",
    sexp(
      sexp(al_sym("dp"), al_sym("i64")),
      sexp(al_sym("hp"), al_sym("i64")),
      sexp(al_sym("hstr"), al_sym("i64")),
      sexp(al_sym("tidx"), al_sym("i64")),
      sexp(al_sym("tw"), al_sym("i64")),
      sexp(al_sym("desc"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("k0"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("desc")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("re"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("desc")),
            int64_t{8}
          )
        ),
        sexp(
          al_sym("t0"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("desc")),
            int64_t{16}
          )
        ),
        sexp(
          al_sym("t1"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("desc")),
            int64_t{24}
          )
        ),
        sexp(
          al_sym("sy0"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("desc")),
            int64_t{32}
          )
        ),
        sexp(
          al_sym("mode"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("desc")),
            int64_t{40}
          )
        ),
        sexp(
          al_sym("rbias"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("desc")),
            int64_t{48}
          )
        ),
        sexp(
          al_sym("sdiv"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("desc")),
            int64_t{56}
          )
        ),
        sexp(al_sym("k"), al_sym("i64"), al_sym("k0"))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("k"), al_sym("re")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("sum"), al_sym("i64"), int64_t{0}),
            sexp(true, al_sym("i64"), al_sym("t0"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), true, al_sym("t1")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("ty"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("tidx")),
                      sexp(al_sym("shl"), true, int64_t{3})
                    ),
                    al_sym("sy0")
                  )
                ),
                sexp(
                  al_sym("w"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tw")),
                    sexp(al_sym("shl"), true, int64_t{3})
                  )
                ),
                sexp(
                  al_sym("hv"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("hp")),
                      sexp(
                        al_sym("shl"),
                        sexp(al_sym("+"), sexp(al_sym("*"), al_sym("ty"), al_sym("hstr")), al_sym("k")),
                        int64_t{2}
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("sum"),
                sexp(al_sym("+"), al_sym("sum"), sexp(al_sym("*"), al_sym("w"), al_sym("hv")))
              )
            ),
            sexp(al_sym("set!"), true, sexp(al_sym("+"), true, int64_t{1}))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("num"), al_sym("i64"), sexp(al_sym("+"), al_sym("sum"), al_sym("rbias"))),
              sexp(
                al_sym("v"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                  sexp(al_sym("sar"), al_sym("num"), al_sym("sdiv")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<="), al_sym("num"), int64_t{0}),
                    int64_t{0},
                    sexp(al_sym("udiv"), al_sym("num"), al_sym("sdiv"))
                  )
                )
              ),
              sexp(
                al_sym("cl"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("v"), int64_t{0}),
                  int64_t{0},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("v"), int64_t{255}),
                    int64_t{255},
                    al_sym("v")
                  )
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("dp")),
              al_sym("k"),
              sexp(al_sym("trunc"), al_sym("i8"), al_sym("cl"))
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
      )
    )
  );
}

/// Metered tap-table validator for u8-vec-resample-v16; returns saturated total_taps (>= 0) or -1 on error.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_resample_v16_chk_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_resample_v16_chk",
    sexp(
      sexp(al_sym("dh"), al_sym("i64")),
      sexp(al_sym("dw_pos"), al_sym("i64")),
      sexp(al_sym("sy0"), al_sym("i64")),
      sexp(al_sym("y0"), al_sym("i64")),
      sexp(al_sym("h_rows"), al_sym("i64")),
      sexp(al_sym("tidx"), al_sym("i64")),
      sexp(al_sym("tw"), al_sym("i64")),
      sexp(al_sym("toff"), al_sym("i64")),
      sexp(al_sym("min_t"), al_sym("i64")),
      sexp(al_sym("sb"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
      sexp(
        al_sym("call-void"),
        "rt_w1d_sb_charge",
        sexp(
          al_sym("+"),
          int64_t{1},
          sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("dh"), int64_t{1}), int64_t{6})
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("prev"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("toff")),
            sexp(al_sym("shl"), al_sym("y0"), int64_t{3})
          )
        ),
        sexp(al_sym("tot"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("r"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("prev"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("prev"), al_sym("min_t"))
        ),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("r"), al_sym("dh")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nxt"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("toff")),
                sexp(
                  al_sym("shl"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("y0"), al_sym("r")), int64_t{1}),
                  int64_t{3}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("nxt"), al_sym("prev")),
              sexp(al_sym("u>"), al_sym("nxt"), al_sym("min_t")),
              sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("nxt"), al_sym("prev")), int64_t{65536})
            ),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("nt"), al_sym("i64"), sexp(al_sym("-"), al_sym("nxt"), al_sym("prev")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("u>"),
                sexp(al_sym("-"), int64_t{4611686018427387903LL}, al_sym("tot")),
                al_sym("nt")
              ),
              sexp(al_sym("set!"), al_sym("tot"), sexp(al_sym("+"), al_sym("tot"), al_sym("nt"))),
              sexp(al_sym("set!"), al_sym("tot"), int64_t{4611686018427387903LL})
            )
          ),
          sexp(al_sym("set!"), al_sym("prev"), al_sym("nxt"))
        ),
        sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("tot"), int64_t{6}))
        )
      ),
      sexp(al_sym("set!"), al_sym("r"), int64_t{0}),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("r"), al_sym("dh")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              true,
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("toff")),
                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("y0"), al_sym("r")), int64_t{3})
              )
            ),
            sexp(
              al_sym("t1"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("toff")),
                sexp(
                  al_sym("shl"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("y0"), al_sym("r")), int64_t{1}),
                  int64_t{3}
                )
              )
            ),
            sexp(al_sym("saw"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), true, al_sym("t1")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("ti"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tidx")),
                    sexp(al_sym("shl"), true, int64_t{3})
                  )
                ),
                sexp(
                  al_sym("w"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tw")),
                    sexp(al_sym("shl"), true, int64_t{3})
                  )
                ),
                sexp(
                  al_sym("aw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("w"), int64_t{0}),
                    sexp(al_sym("-"), int64_t{0}, al_sym("w")),
                    al_sym("w")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("dw_pos"), int64_t{0}),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("ti"), al_sym("sy0")),
                    sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("ti"), al_sym("sy0")), al_sym("h_rows"))
                  )
                ),
                sexp(al_sym("ret"), int64_t{-1})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("aw"), int64_t{1048576}),
                sexp(al_sym("ret"), int64_t{-1})
              ),
              sexp(al_sym("set!"), al_sym("saw"), sexp(al_sym("+"), al_sym("saw"), al_sym("aw"))),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("saw"), int64_t{1073741824}),
                sexp(al_sym("ret"), int64_t{-1})
              )
            ),
            sexp(al_sym("set!"), true, sexp(al_sym("+"), true, int64_t{1}))
          )
        ),
        sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
      ),
      sexp(al_sym("ret"), al_sym("tot"))
    )
  );
}

/// Checked vertical resampler: (u8-vec-resample-v16 dst doff hbuf hstride taps-idx taps-w taps-off params) -> u8-vec.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_resample_v16_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1f_resample_v16",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("hbuf"), al_sym("val")),
      sexp(al_sym("hstr_v"), al_sym("val")),
      sexp(al_sym("tidx"), al_sym("val")),
      sexp(al_sym("tw"), al_sym("val")),
      sexp(al_sym("toff"), al_sym("val")),
      sexp(al_sym("params"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hbuf"))),
        sexp(al_sym("iw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("tidx"))),
        sexp(al_sym("ww"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("tw"))),
        sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("toff"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("params")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{184}
          )
        ),
        sexp(al_sym("tailcall"), "rt_err_type_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("iw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("iw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{136}
          ),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ww"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ww")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{136}
          ),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ow")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{136}
          ),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{136}
          )
        ),
        sexp(al_sym("tailcall"), "rt_err_type_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("doff_v")),
              sexp(al_sym("val->i64"), al_sym("hstr_v"))
            ),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3}),
          int64_t{9}
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("doff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
          ),
          sexp(
            al_sym("hstr"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("hstr_v")), int64_t{3})
          ),
          sexp(
            al_sym("dlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
          ),
          sexp(
            al_sym("hlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hw")), int64_t{3})
          ),
          sexp(
            al_sym("olen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ow")), int64_t{3})
          ),
          sexp(al_sym("pp"), al_sym("i64"), sexp(al_sym("+"), al_sym("pw"), int64_t{11})),
          sexp(
            al_sym("dst_w"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{0})
          ),
          sexp(
            al_sym("dst_h"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{8})
          ),
          sexp(
            al_sym("ch"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{16})
          ),
          sexp(
            al_sym("sy0"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{24})
          ),
          sexp(
            al_sym("y0"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{32})
          ),
          sexp(
            al_sym("dstr"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{40})
          ),
          sexp(
            al_sym("mode"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{48})
          ),
          sexp(
            al_sym("rbias"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{56})
          ),
          sexp(
            al_sym("sdiv"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{64})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("ch"), int64_t{1}),
            sexp(al_sym(">"), al_sym("ch"), int64_t{4}),
            sexp(al_sym("<"), al_sym("dst_w"), int64_t{0}),
            sexp(al_sym("<"), al_sym("dst_h"), int64_t{0}),
            sexp(al_sym("<"), al_sym("sy0"), int64_t{0}),
            sexp(al_sym("<"), al_sym("y0"), int64_t{0}),
            sexp(al_sym("<"), al_sym("mode"), int64_t{0}),
            sexp(al_sym(">"), al_sym("mode"), int64_t{1}),
            sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
            sexp(al_sym("<"), al_sym("rbias"), int64_t{-536870912}),
            sexp(al_sym(">"), al_sym("rbias"), int64_t{536870912}),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("sdiv"), int64_t{0}),
                sexp(al_sym(">"), al_sym("sdiv"), int64_t{30})
              ),
              sexp(al_sym("<"), al_sym("sdiv"), int64_t{1})
            ),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), al_sym("dst_w"), int64_t{0}),
              sexp(
                al_sym("u>"),
                al_sym("dst_w"),
                sexp(al_sym("udiv"), int64_t{268435456}, al_sym("ch"))
              )
            ),
            sexp(al_sym("u>="), al_sym("y0"), al_sym("olen")),
            sexp(
              al_sym("u>"),
              al_sym("dst_h"),
              sexp(al_sym("-"), sexp(al_sym("-"), al_sym("olen"), int64_t{1}), al_sym("y0"))
            )
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("re"), al_sym("i64"), sexp(al_sym("*"), al_sym("dst_w"), al_sym("ch")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("hstr"), al_sym("re")),
              sexp(al_sym("<"), al_sym("dstr"), al_sym("re"))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), al_sym("dst_h"), int64_t{0}),
              sexp(al_sym(">"), al_sym("dst_w"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("re"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))),
                sexp(
                  al_sym("u>"),
                  sexp(al_sym("-"), al_sym("dst_h"), int64_t{1}),
                  sexp(
                    al_sym("udiv"),
                    sexp(al_sym("-"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), al_sym("re")),
                    al_sym("dstr")
                  )
                )
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("h_rows"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("dst_w"), int64_t{0}),
                    sexp(al_sym("u<"), al_sym("hlen"), al_sym("re"))
                  ),
                  int64_t{0},
                  sexp(
                    al_sym("+"),
                    int64_t{1},
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("hstr"), int64_t{0}),
                      int64_t{0},
                      sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("hlen"), al_sym("re")), al_sym("hstr"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("il"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("iw")), int64_t{3})
              ),
              sexp(
                al_sym("wl"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ww")), int64_t{3})
              ),
              sexp(
                al_sym("min_t"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("il"), al_sym("wl")),
                  al_sym("il"),
                  al_sym("wl")
                )
              ),
              sexp(
                al_sym("tot"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1f_resample_v16_chk",
                  al_sym("dst_h"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("dst_w"), int64_t{0}),
                    int64_t{1},
                    int64_t{0}
                  ),
                  al_sym("sy0"),
                  al_sym("y0"),
                  al_sym("h_rows"),
                  sexp(al_sym("+"), al_sym("iw"), int64_t{11}),
                  sexp(al_sym("+"), al_sym("ww"), int64_t{11}),
                  sexp(al_sym("+"), al_sym("ow"), int64_t{11}),
                  al_sym("min_t"),
                  al_sym("sb")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("tot"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("dst_h"), int64_t{0}),
                sexp(al_sym("=="), al_sym("dst_w"), int64_t{0})
              ),
              sexp(al_sym("ret"), al_sym("dst"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>"), al_sym("tot"), al_sym("dst_h")),
                      al_sym("tot"),
                      al_sym("dst_h")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("u>"),
                    al_sym("m"),
                    sexp(al_sym("udiv"), int64_t{72057594037927935LL}, al_sym("re"))
                  ),
                  sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{72057594037927935LL}),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_sb_charge",
                    sexp(
                      al_sym("+"),
                      int64_t{1},
                      sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("re"), al_sym("m")), int64_t{6})
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("in_p"),
                  al_sym("i64"),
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
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("out"),
                  al_sym("val"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                    al_sym("dst"),
                    sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                  )
                ),
                sexp(
                  al_sym("dp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                    al_sym("doff")
                  )
                ),
                sexp(
                  al_sym("hp"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("hbuf")), int64_t{11})
                ),
                sexp(
                  al_sym("ip2"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("tidx")), int64_t{11})
                ),
                sexp(
                  al_sym("wp2"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("tw")), int64_t{11})
                ),
                sexp(
                  al_sym("op2"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("toff")), int64_t{11})
                ),
                sexp(
                  al_sym("desc"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{64}))
                ),
                sexp(al_sym("use_hw"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("r"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("impl"),
                sexp(
                  al_sym("wasm32"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">="), al_sym("re"), int64_t{4}),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{1}),
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("use_hw"), int64_t{1})
                  )
                ),
                sexp(al_sym("windows"), sexp(al_sym("progn"))),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">="), al_sym("re"), int64_t{4}),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("use_hw"), int64_t{1})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("desc")),
                int64_t{32},
                al_sym("sy0")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("desc")),
                int64_t{40},
                al_sym("mode")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("desc")),
                int64_t{48},
                al_sym("rbias")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("desc")),
                int64_t{56},
                al_sym("sdiv")
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("r"), al_sym("dst_h")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("t0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("op2")),
                        sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("y0"), al_sym("r")), int64_t{3})
                      )
                    ),
                    sexp(
                      al_sym("t1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("op2")),
                        sexp(
                          al_sym("shl"),
                          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("y0"), al_sym("r")), int64_t{1}),
                          int64_t{3}
                        )
                      )
                    ),
                    sexp(
                      al_sym("rdp"),
                      al_sym("i64"),
                      sexp(al_sym("+"), al_sym("dp"), sexp(al_sym("*"), al_sym("r"), al_sym("dstr")))
                    ),
                    sexp(al_sym("done"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("desc")),
                    int64_t{16},
                    al_sym("t0")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("desc")),
                    int64_t{24},
                    al_sym("t1")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("use_hw"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("re"), int64_t{-4})),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("desc")),
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("desc")),
                        int64_t{8},
                        al_sym("done")
                      ),
                      sexp(
                        al_sym("call"),
                        "rt_r4_resample_v16_hw",
                        al_sym("rdp"),
                        al_sym("hp"),
                        al_sym("hstr"),
                        al_sym("ip2"),
                        al_sym("wp2"),
                        al_sym("desc")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("done"), al_sym("re")),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("desc")),
                        int64_t{0},
                        al_sym("done")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("desc")),
                        int64_t{8},
                        al_sym("re")
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_w1f_resample_v16_sw",
                        al_sym("rdp"),
                        al_sym("hp"),
                        al_sym("hstr"),
                        al_sym("ip2"),
                        al_sym("wp2"),
                        al_sym("desc")
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
              ),
              sexp(al_sym("ret"), al_sym("out"))
            )
          )
        )
      )
    )
  );
}

/// Shared and affine FBIP entrypoints for all 8 R4 byte-lane builtins.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_r4_entries() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_u8_vec_byte_op",
      sexp(
        sexp(al_sym("op"), al_sym("val")),
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("aoff"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("boff"), al_sym("val")),
        sexp(al_sym("cnt"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1f_u8_byte_op",
        al_sym("op"),
        al_sym("dst"),
        al_sym("doff"),
        al_sym("a"),
        al_sym("aoff"),
        al_sym("b"),
        al_sym("boff"),
        al_sym("cnt"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_u8_vec_byte_op",
      sexp(
        sexp(al_sym("op"), al_sym("val")),
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("aoff"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("boff"), al_sym("val")),
        sexp(al_sym("cnt"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1f_u8_byte_op",
        al_sym("op"),
        al_sym("dst"),
        al_sym("doff"),
        al_sym("a"),
        al_sym("aoff"),
        al_sym("b"),
        al_sym("boff"),
        al_sym("cnt"),
        int64_t{1}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u8_vec_lut256",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("soff"), al_sym("val")),
        sexp(al_sym("lut"), al_sym("val")),
        sexp(al_sym("cnt"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1f_u8_lut256",
        al_sym("dst"),
        al_sym("doff"),
        al_sym("src"),
        al_sym("soff"),
        al_sym("lut"),
        al_sym("cnt"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_u8_vec_lut256",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("soff"), al_sym("val")),
        sexp(al_sym("lut"), al_sym("val")),
        sexp(al_sym("cnt"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1f_u8_lut256",
        al_sym("dst"),
        al_sym("doff"),
        al_sym("src"),
        al_sym("soff"),
        al_sym("lut"),
        al_sym("cnt"),
        int64_t{1}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u8_vec_swizzle4",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("soff"), al_sym("val")),
        sexp(al_sym("perm"), al_sym("val")),
        sexp(al_sym("cnt"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1f_u8_swizzle4",
        al_sym("dst"),
        al_sym("doff"),
        al_sym("src"),
        al_sym("soff"),
        al_sym("perm"),
        al_sym("cnt"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_u8_vec_swizzle4",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("soff"), al_sym("val")),
        sexp(al_sym("perm"), al_sym("val")),
        sexp(al_sym("cnt"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1f_u8_swizzle4",
        al_sym("dst"),
        al_sym("doff"),
        al_sym("src"),
        al_sym("soff"),
        al_sym("perm"),
        al_sym("cnt"),
        int64_t{1}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u8_vec_deinterleave",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("dstr"), al_sym("val")),
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("soff"), al_sym("val")),
        sexp(al_sym("ch"), al_sym("val")),
        sexp(al_sym("cnt"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1f_u8_deinterleave",
        al_sym("dst"),
        al_sym("doff"),
        al_sym("dstr"),
        al_sym("src"),
        al_sym("soff"),
        al_sym("ch"),
        al_sym("cnt"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_u8_vec_deinterleave",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("dstr"), al_sym("val")),
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("soff"), al_sym("val")),
        sexp(al_sym("ch"), al_sym("val")),
        sexp(al_sym("cnt"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1f_u8_deinterleave",
        al_sym("dst"),
        al_sym("doff"),
        al_sym("dstr"),
        al_sym("src"),
        al_sym("soff"),
        al_sym("ch"),
        al_sym("cnt"),
        int64_t{1}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u8_vec_interleave",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("soff"), al_sym("val")),
        sexp(al_sym("sstr"), al_sym("val")),
        sexp(al_sym("ch"), al_sym("val")),
        sexp(al_sym("cnt"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1f_u8_interleave",
        al_sym("dst"),
        al_sym("doff"),
        al_sym("src"),
        al_sym("soff"),
        al_sym("sstr"),
        al_sym("ch"),
        al_sym("cnt"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_u8_vec_interleave",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("soff"), al_sym("val")),
        sexp(al_sym("sstr"), al_sym("val")),
        sexp(al_sym("ch"), al_sym("val")),
        sexp(al_sym("cnt"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1f_u8_interleave",
        al_sym("dst"),
        al_sym("doff"),
        al_sym("src"),
        al_sym("soff"),
        al_sym("sstr"),
        al_sym("ch"),
        al_sym("cnt"),
        int64_t{1}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u8_vec_macc_u8",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("s0"), al_sym("val")),
        sexp(al_sym("s1"), al_sym("val")),
        sexp(al_sym("s2"), al_sym("val")),
        sexp(al_sym("s3"), al_sym("val")),
        sexp(al_sym("offs"), al_sym("val")),
        sexp(al_sym("spec"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1f_u8_macc",
        al_sym("dst"),
        al_sym("doff"),
        al_sym("s0"),
        al_sym("s1"),
        al_sym("s2"),
        al_sym("s3"),
        al_sym("offs"),
        al_sym("spec"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_u8_vec_macc_u8",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("s0"), al_sym("val")),
        sexp(al_sym("s1"), al_sym("val")),
        sexp(al_sym("s2"), al_sym("val")),
        sexp(al_sym("s3"), al_sym("val")),
        sexp(al_sym("offs"), al_sym("val")),
        sexp(al_sym("spec"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1f_u8_macc",
        al_sym("dst"),
        al_sym("doff"),
        al_sym("s0"),
        al_sym("s1"),
        al_sym("s2"),
        al_sym("s3"),
        al_sym("offs"),
        al_sym("spec"),
        int64_t{1}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u8_vec_resample_h",
      sexp(
        sexp(al_sym("dst16"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("soff"), al_sym("val")),
        sexp(al_sym("tidx"), al_sym("val")),
        sexp(al_sym("tw"), al_sym("val")),
        sexp(al_sym("toff"), al_sym("val")),
        sexp(al_sym("params"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1f_resample_h",
        al_sym("dst16"),
        al_sym("doff"),
        al_sym("src"),
        al_sym("soff"),
        al_sym("tidx"),
        al_sym("tw"),
        al_sym("toff"),
        al_sym("params"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_u8_vec_resample_h",
      sexp(
        sexp(al_sym("dst16"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("soff"), al_sym("val")),
        sexp(al_sym("tidx"), al_sym("val")),
        sexp(al_sym("tw"), al_sym("val")),
        sexp(al_sym("toff"), al_sym("val")),
        sexp(al_sym("params"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1f_resample_h",
        al_sym("dst16"),
        al_sym("doff"),
        al_sym("src"),
        al_sym("soff"),
        al_sym("tidx"),
        al_sym("tw"),
        al_sym("toff"),
        al_sym("params"),
        int64_t{1}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_u8_vec_resample_v16",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("hbuf"), al_sym("val")),
        sexp(al_sym("hstr"), al_sym("val")),
        sexp(al_sym("tidx"), al_sym("val")),
        sexp(al_sym("tw"), al_sym("val")),
        sexp(al_sym("toff"), al_sym("val")),
        sexp(al_sym("params"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1f_resample_v16",
        al_sym("dst"),
        al_sym("doff"),
        al_sym("hbuf"),
        al_sym("hstr"),
        al_sym("tidx"),
        al_sym("tw"),
        al_sym("toff"),
        al_sym("params"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_u8_vec_resample_v16",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("hbuf"), al_sym("val")),
        sexp(al_sym("hstr"), al_sym("val")),
        sexp(al_sym("tidx"), al_sym("val")),
        sexp(al_sym("tw"), al_sym("val")),
        sexp(al_sym("toff"), al_sym("val")),
        sexp(al_sym("params"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1f_resample_v16",
        al_sym("dst"),
        al_sym("doff"),
        al_sym("hbuf"),
        al_sym("hstr"),
        al_sym("tidx"),
        al_sym("tw"),
        al_sym("toff"),
        al_sym("params"),
        int64_t{1}
      )
    )
  );
}

/// Zero-copy SIMD pixel/codec output directly into borrowed `mut-bytes` (caller-owned C output slice).
/// Reuses the exact R4/R5 AVX2/SSSE3/NEON/SIMD128 + SW engines on raw `(dp, rp, pp)` with wrap-free bounds & overlap checks.
// local
[[nodiscard]] AlVal xa_air_rt_w1f_mb_swizzle4_routine() {
  return sexp(
    al_sym("routine"),
    "rt_mut_bytes_swizzle4",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("src"), al_sym("val")),
      sexp(al_sym("soff_v"), al_sym("val")),
      sexp(al_sym("perm_v"), al_sym("val")),
      sexp(al_sym("cnt_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("perm_v")), int64_t{7}),
        int64_t{0}
      ),
      sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("or"),
            sexp(al_sym("val->i64"), al_sym("doff_v")),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("soff_v")),
              sexp(al_sym("val->i64"), al_sym("cnt_v"))
            )
          ),
          int64_t{7}
        ),
        int64_t{0}
      ),
      sexp(al_sym("tailcall"), "rt_prim_oob_val")
    ),
    sexp(
      al_sym("let-mv"),
      sexp(sexp(al_sym("dbase"), al_sym("i64")), sexp(al_sym("dlen"), al_sym("i64"))),
      sexp(al_sym("call"), "rt_mut_bytes_resolve", al_sym("dst")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("sbase"), al_sym("i64")), sexp(al_sym("slen"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_mut_bytes_src_resolve", al_sym("src")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("doff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
            ),
            sexp(
              al_sym("soff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("soff_v")), int64_t{3})
            ),
            sexp(
              al_sym("perm"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("perm_v")), int64_t{3})
            ),
            sexp(
              al_sym("cnt"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3})
            ),
            sexp(al_sym("nb"), al_sym("i64"), sexp(al_sym("shl"), al_sym("cnt"), int64_t{2})),
            sexp(al_sym("dp"), al_sym("i64"), sexp(al_sym("+"), al_sym("dbase"), al_sym("doff"))),
            sexp(al_sym("sp"), al_sym("i64"), sexp(al_sym("+"), al_sym("sbase"), al_sym("soff")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("perm"), int64_t{12}), int64_t{0}),
              sexp(al_sym("u>"), sexp(al_sym("and"), al_sym("perm"), int64_t{7}), int64_t{5}),
              sexp(
                al_sym("u>"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("perm"), int64_t{3}), int64_t{7}),
                int64_t{5}
              ),
              sexp(
                al_sym("u>"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("perm"), int64_t{6}), int64_t{7}),
                int64_t{5}
              ),
              sexp(
                al_sym("u>"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("perm"), int64_t{9}), int64_t{7}),
                int64_t{5}
              ),
              sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
              sexp(al_sym("u>"), al_sym("soff"), al_sym("slen")),
              sexp(
                al_sym("u>"),
                al_sym("cnt"),
                sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), int64_t{2})
              ),
              sexp(
                al_sym("u>"),
                al_sym("cnt"),
                sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("slen"), al_sym("soff")), int64_t{2})
              ),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("dp"), al_sym("sp")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), al_sym("dp"), al_sym("sp")),
                  sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("sp"), al_sym("dp")), al_sym("nb")),
                  sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("dp"), al_sym("sp")), al_sym("nb"))
                )
              )
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("dst"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("done"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("wasm32"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("cnt"), int64_t{4}),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{1}),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-4})),
                    sexp(
                      al_sym("call"),
                      "rt_r4_swizzle4_hw",
                      al_sym("dp"),
                      al_sym("sp"),
                      al_sym("perm"),
                      al_sym("done"),
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(al_sym("windows"), sexp(al_sym("progn"))),
              sexp(
                al_sym("aarch64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("cnt"), int64_t{4}),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-4})),
                    sexp(
                      al_sym("call"),
                      "rt_r4_swizzle4_hw",
                      al_sym("dp"),
                      al_sym("sp"),
                      al_sym("perm"),
                      al_sym("done"),
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">="), al_sym("cnt"), int64_t{8}),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-8})),
                      sexp(
                        al_sym("call"),
                        "rt_r4_swizzle4_hw",
                        al_sym("dp"),
                        al_sym("sp"),
                        al_sym("perm"),
                        al_sym("done"),
                        int64_t{2}
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym(">="), al_sym("cnt"), int64_t{4}),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{8}), int64_t{0})
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("and"), al_sym("cnt"), int64_t{-4})),
                        sexp(
                          al_sym("call"),
                          "rt_r4_swizzle4_hw",
                          al_sym("dp"),
                          al_sym("sp"),
                          al_sym("perm"),
                          al_sym("done"),
                          int64_t{1}
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("done"), al_sym("cnt")),
              sexp(
                al_sym("call-void"),
                "rt_w1f_u8_swizzle4_sw",
                sexp(al_sym("+"), al_sym("dp"), sexp(al_sym("shl"), al_sym("done"), int64_t{2})),
                sexp(al_sym("+"), al_sym("sp"), sexp(al_sym("shl"), al_sym("done"), int64_t{2})),
                al_sym("perm"),
                sexp(al_sym("-"), al_sym("cnt"), al_sym("done"))
              )
            ),
            sexp(al_sym("ret"), al_sym("dst"))
          )
        )
      )
    )
  );
}

/// Zero-copy 16-row VP8 fancy/nearest YUV420->RGBA8 strip into `mut-bytes` (`flt=10, bpp=15`, bit 18 = no_fancy).
// local
[[nodiscard]] AlVal xa_air_rt_w1f_mb_vp8_fancy_routine() {
  return sexp(
    al_sym("routine"),
    "rt_mut_bytes_vp8_fancy_strip",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("dbase"), al_sym("i64")),
      sexp(al_sym("dlen"), al_sym("i64")),
      sexp(al_sym("doff"), al_sym("i64")),
      sexp(al_sym("rbase"), al_sym("i64")),
      sexp(al_sym("rlen"), al_sym("i64")),
      sexp(al_sym("roff"), al_sym("i64")),
      sexp(al_sym("pbase"), al_sym("i64")),
      sexp(al_sym("plen"), al_sym("i64")),
      sexp(al_sym("poff"), al_sym("i64")),
      sexp(al_sym("rb"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("slot"), al_sym("i64"), sexp(al_sym("and"), al_sym("roff"), int64_t{255})),
        sexp(
          al_sym("rend"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("roff"), int64_t{8}), int64_t{255})
        ),
        sexp(
          al_sym("hnext"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("roff"), int64_t{16}), int64_t{1})
        ),
        sexp(
          al_sym("htop"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("roff"), int64_t{17}), int64_t{1})
        ),
        sexp(
          al_sym("nf"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("roff"), int64_t{18}), int64_t{1})
        ),
        sexp(al_sym("yst"), al_sym("i64"), sexp(al_sym("shr"), al_sym("roff"), int64_t{24})),
        sexp(al_sym("uvst"), al_sym("i64"), al_sym("poff"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("roff"), int64_t{0}),
          sexp(al_sym("<"), al_sym("rb"), int64_t{1}),
          sexp(al_sym(">"), al_sym("rb"), int64_t{16384}),
          sexp(al_sym("<"), al_sym("yst"), al_sym("rb")),
          sexp(al_sym(">"), al_sym("yst"), int64_t{32768}),
          sexp(
            al_sym("<"),
            al_sym("uvst"),
            sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("rb"), int64_t{1}), int64_t{1})
          ),
          sexp(al_sym(">"), al_sym("uvst"), int64_t{16384}),
          sexp(al_sym("<"), al_sym("slot"), int64_t{0}),
          sexp(al_sym(">"), al_sym("slot"), int64_t{1}),
          sexp(al_sym("<"), al_sym("rend"), int64_t{1}),
          sexp(al_sym(">"), al_sym("rend"), int64_t{16}),
          sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen"))
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("dreq"),
            al_sym("i64"),
            sexp(al_sym("*"), al_sym("rend"), sexp(al_sym("shl"), al_sym("rb"), int64_t{2}))
          ),
          sexp(
            al_sym("rreq"),
            al_sym("i64"),
            sexp(
              al_sym("*"),
              sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("slot"), int64_t{4}), al_sym("rend")),
              al_sym("yst")
            )
          ),
          sexp(al_sym("preq"), al_sym("i64"), sexp(al_sym("*"), int64_t{20}, al_sym("uvst"))),
          sexp(al_sym("dp_b"), al_sym("i64"), sexp(al_sym("+"), al_sym("dbase"), al_sym("doff"))),
          sexp(
            al_sym("yp_b"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("rbase"),
              sexp(al_sym("*"), sexp(al_sym("shl"), al_sym("slot"), int64_t{4}), al_sym("yst"))
            )
          ),
          sexp(al_sym("uv_b"), al_sym("i64"), al_sym("pbase"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u>"), al_sym("dreq"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))),
            sexp(al_sym("u>"), al_sym("rreq"), al_sym("rlen")),
            sexp(al_sym("u>"), al_sym("preq"), al_sym("plen")),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("dp_b"), al_sym("rbase")),
              sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("rbase"), al_sym("dp_b")), al_sym("dreq")),
              sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("dp_b"), al_sym("rbase")), al_sym("rreq"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("dp_b"), al_sym("uv_b")),
              sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("uv_b"), al_sym("dp_b")), al_sym("dreq")),
              sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("dp_b"), al_sym("uv_b")), al_sym("preq"))
            )
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("v_off"), al_sym("i64"), sexp(al_sym("*"), int64_t{10}, al_sym("uvst"))),
            sexp(al_sym("use_avx"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("r"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("impl"),
            sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
            sexp(al_sym("windows"), sexp(al_sym("progn"))),
            sexp(
              al_sym("aarch64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                  int64_t{0}
                ),
                sexp(al_sym("set!"), al_sym("use_avx"), int64_t{1})
              )
            ),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                  int64_t{0}
                ),
                sexp(al_sym("set!"), al_sym("use_avx"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("r"), al_sym("rend")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("dp_r"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    al_sym("dp_b"),
                    sexp(al_sym("*"), al_sym("r"), sexp(al_sym("shl"), al_sym("rb"), int64_t{2}))
                  )
                ),
                sexp(
                  al_sym("yp_r"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("yp_b"), sexp(al_sym("*"), al_sym("r"), al_sym("yst")))
                ),
                sexp(
                  al_sym("u0p"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    al_sym("uv_b"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("r"), int64_t{1})),
                      al_sym("uvst")
                    )
                  )
                ),
                sexp(
                  al_sym("dmode"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("nf"), int64_t{0}),
                    int64_t{3},
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("r"), int64_t{1}), int64_t{0}),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym(">"), al_sym("r"), int64_t{0}),
                          sexp(al_sym("!="), al_sym("htop"), int64_t{0})
                        ),
                        int64_t{2},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("<"), sexp(al_sym("+"), al_sym("r"), int64_t{1}), al_sym("rend")),
                          sexp(al_sym("!="), al_sym("hnext"), int64_t{0})
                        ),
                        int64_t{1},
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("u1p"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("dmode"), int64_t{1}),
                    sexp(al_sym("+"), al_sym("u0p"), al_sym("uvst")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("dmode"), int64_t{2}),
                      sexp(al_sym("-"), al_sym("u0p"), al_sym("uvst")),
                      al_sym("u0p")
                    )
                  )
                ),
                sexp(al_sym("v0p"), al_sym("i64"), sexp(al_sym("+"), al_sym("u0p"), al_sym("v_off"))),
                sexp(al_sym("v1p"), al_sym("i64"), sexp(al_sym("+"), al_sym("u1p"), al_sym("v_off"))),
                sexp(al_sym("done"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("use_avx"), int64_t{1}),
                sexp(
                  al_sym("impl"),
                  sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                  sexp(al_sym("windows"), sexp(al_sym("progn"))),
                  sexp(
                    al_sym("aarch64"),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("fbm"),
                          al_sym("i64"),
                          sexp(
                            al_sym("or"),
                            int64_t{10},
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("shl"), int64_t{15}, int64_t{4}),
                              sexp(
                                al_sym("or"),
                                int64_t{512},
                                sexp(
                                  al_sym("or"),
                                  sexp(al_sym("shl"), al_sym("dmode"), int64_t{12}),
                                  sexp(al_sym("shl"), al_sym("uvst"), int64_t{16})
                                )
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("hd"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_r5_color_hw",
                            al_sym("fbm"),
                            al_sym("dp_r"),
                            al_sym("yp_r"),
                            al_sym("u0p"),
                            al_sym("rb")
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                        sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("portable"),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("fbm"),
                          al_sym("i64"),
                          sexp(
                            al_sym("or"),
                            int64_t{10},
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("shl"), int64_t{15}, int64_t{4}),
                              sexp(
                                al_sym("or"),
                                int64_t{512},
                                sexp(
                                  al_sym("or"),
                                  sexp(al_sym("shl"), al_sym("dmode"), int64_t{12}),
                                  sexp(al_sym("shl"), al_sym("uvst"), int64_t{16})
                                )
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("hd"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_r5_png_unfilter_hw",
                            al_sym("fbm"),
                            al_sym("dp_r"),
                            al_sym("yp_r"),
                            al_sym("u0p"),
                            al_sym("rb")
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                        sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("done"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("d2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), sexp(al_sym("+"), al_sym("done"), int64_t{2}), al_sym("rb")),
                        sexp(al_sym("-"), al_sym("rb"), int64_t{2}),
                        al_sym("done")
                      )
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1r5_vp8_fancy_dir_sw",
                    al_sym("dp_r"),
                    al_sym("yp_r"),
                    al_sym("u0p"),
                    al_sym("u1p"),
                    al_sym("v0p"),
                    al_sym("v1p"),
                    al_sym("rb"),
                    int64_t{0},
                    int64_t{2},
                    al_sym("nf")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), sexp(al_sym("+"), al_sym("d2"), int64_t{2}), al_sym("rb")),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1r5_vp8_fancy_dir_sw",
                      al_sym("dp_r"),
                      al_sym("yp_r"),
                      al_sym("u0p"),
                      al_sym("u1p"),
                      al_sym("v0p"),
                      al_sym("v1p"),
                      al_sym("rb"),
                      sexp(al_sym("+"), al_sym("d2"), int64_t{2}),
                      al_sym("rb"),
                      al_sym("nf")
                    )
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1r5_vp8_fancy_dir_sw",
                  al_sym("dp_r"),
                  al_sym("yp_r"),
                  al_sym("u0p"),
                  al_sym("u1p"),
                  al_sym("v0p"),
                  al_sym("v1p"),
                  al_sym("rb"),
                  int64_t{0},
                  al_sym("rb"),
                  al_sym("nf")
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("dst"))
        )
      )
    )
  );
}

/// Zero-copy 16-row JPEG 4:2:0 YCbCr->RGB24 strip into `mut-bytes` (`flt=10, bpp=11`).
// local
[[nodiscard]] AlVal xa_air_rt_w1f_mb_strip420_routine() {
  return sexp(
    al_sym("routine"),
    "rt_mut_bytes_color_strip420",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("dbase"), al_sym("i64")),
      sexp(al_sym("dlen"), al_sym("i64")),
      sexp(al_sym("doff"), al_sym("i64")),
      sexp(al_sym("rbase"), al_sym("i64")),
      sexp(al_sym("rlen"), al_sym("i64")),
      sexp(al_sym("roff"), al_sym("i64")),
      sexp(al_sym("pbase"), al_sym("i64")),
      sexp(al_sym("plen"), al_sym("i64")),
      sexp(al_sym("poff"), al_sym("i64")),
      sexp(al_sym("rb"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("r0"), al_sym("i64"), sexp(al_sym("and"), al_sym("roff"), int64_t{255})),
        sexp(
          al_sym("r1"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("roff"), int64_t{8}), int64_t{255})
        ),
        sexp(
          al_sym("hprev"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("roff"), int64_t{16}), int64_t{1})
        ),
        sexp(al_sym("pw_s"), al_sym("i64"), sexp(al_sym("shr"), al_sym("roff"), int64_t{24})),
        sexp(al_sym("cw_s"), al_sym("i64"), al_sym("poff")),
        sexp(al_sym("nr"), al_sym("i64"), sexp(al_sym("-"), al_sym("r1"), al_sym("r0")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("roff"), int64_t{0}),
          sexp(al_sym("<"), al_sym("rb"), int64_t{1}),
          sexp(al_sym(">"), al_sym("rb"), int64_t{65536}),
          sexp(al_sym("<"), al_sym("pw_s"), al_sym("rb")),
          sexp(al_sym(">"), al_sym("pw_s"), int64_t{65536}),
          sexp(
            al_sym("<"),
            al_sym("cw_s"),
            sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("rb"), int64_t{1}), int64_t{1})
          ),
          sexp(al_sym(">"), al_sym("cw_s"), int64_t{32768}),
          sexp(al_sym("<"), al_sym("r0"), int64_t{0}),
          sexp(al_sym(">"), al_sym("r1"), int64_t{16}),
          sexp(al_sym("<"), al_sym("nr"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen"))
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("dreq"),
            al_sym("i64"),
            sexp(al_sym("*"), al_sym("nr"), sexp(al_sym("*"), al_sym("rb"), int64_t{3}))
          ),
          sexp(
            al_sym("rreq"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("shl"), al_sym("pw_s"), int64_t{4}),
              sexp(al_sym("shl"), al_sym("cw_s"), int64_t{4})
            )
          ),
          sexp(
            al_sym("preq"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("pw_s"), sexp(al_sym("shl"), al_sym("cw_s"), int64_t{1}))
          ),
          sexp(al_sym("dp_b"), al_sym("i64"), sexp(al_sym("+"), al_sym("dbase"), al_sym("doff")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u>"), al_sym("dreq"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))),
            sexp(al_sym("u>"), al_sym("rreq"), al_sym("rlen")),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("hprev"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("preq"), al_sym("plen"))
            ),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), al_sym("nr"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("dp_b"), al_sym("rbase")),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("rbase"), al_sym("dp_b")), al_sym("dreq")),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("dp_b"), al_sym("rbase")), al_sym("rreq"))
              )
            ),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), al_sym("nr"), int64_t{0}),
              sexp(al_sym("!="), al_sym("hprev"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("dp_b"), al_sym("pbase")),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("pbase"), al_sym("dp_b")), al_sym("dreq")),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("dp_b"), al_sym("pbase")), al_sym("preq"))
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("nr"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("dst"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cb_b"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("rbase"), sexp(al_sym("shl"), al_sym("pw_s"), int64_t{4}))
            ),
            sexp(
              al_sym("cr_b"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("rbase"), sexp(al_sym("shl"), al_sym("pw_s"), int64_t{4})),
                sexp(al_sym("shl"), al_sym("cw_s"), int64_t{3})
              )
            ),
            sexp(al_sym("use_avx"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("r"), al_sym("i64"), al_sym("r0"))
          ),
          sexp(
            al_sym("impl"),
            sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
            sexp(al_sym("windows"), sexp(al_sym("progn"))),
            sexp(
              al_sym("aarch64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                  int64_t{0}
                ),
                sexp(al_sym("set!"), al_sym("use_avx"), int64_t{1})
              )
            ),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                  int64_t{0}
                ),
                sexp(al_sym("set!"), al_sym("use_avx"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("r"), al_sym("r1")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("dp_r"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    al_sym("dp_b"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("-"), al_sym("r"), al_sym("r0")),
                      sexp(al_sym("*"), al_sym("rb"), int64_t{3})
                    )
                  )
                ),
                sexp(
                  al_sym("yp_r"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("rbase"), sexp(al_sym("*"), al_sym("r"), al_sym("pw_s")))
                ),
                sexp(
                  al_sym("cb0p"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    al_sym("cb_b"),
                    sexp(al_sym("*"), sexp(al_sym("shr"), al_sym("r"), int64_t{1}), al_sym("cw_s"))
                  )
                ),
                sexp(
                  al_sym("cr0p"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    al_sym("cr_b"),
                    sexp(al_sym("*"), sexp(al_sym("shr"), al_sym("r"), int64_t{1}), al_sym("cw_s"))
                  )
                ),
                sexp(
                  al_sym("is_r0p"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), al_sym("r"), int64_t{0}),
                      sexp(al_sym("!="), al_sym("hprev"), int64_t{0})
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("dmode"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("is_r0p"), int64_t{0}),
                    int64_t{3},
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("r"), int64_t{1}), int64_t{0}),
                      sexp(al_sym("if"), sexp(al_sym(">"), al_sym("r"), int64_t{0}), int64_t{2}, int64_t{0}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), sexp(al_sym("+"), al_sym("r"), int64_t{1}), al_sym("r1")),
                        int64_t{1},
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("cb1p"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("is_r0p"), int64_t{1}),
                    sexp(al_sym("+"), al_sym("pbase"), al_sym("pw_s")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("dmode"), int64_t{1}),
                      sexp(al_sym("+"), al_sym("cb0p"), al_sym("cw_s")),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("dmode"), int64_t{2}),
                        sexp(al_sym("-"), al_sym("cb0p"), al_sym("cw_s")),
                        al_sym("cb0p")
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("cr1p"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("is_r0p"), int64_t{1}),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("pbase"), al_sym("pw_s")), al_sym("cw_s")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("dmode"), int64_t{1}),
                      sexp(al_sym("+"), al_sym("cr0p"), al_sym("cw_s")),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("dmode"), int64_t{2}),
                        sexp(al_sym("-"), al_sym("cr0p"), al_sym("cw_s")),
                        al_sym("cr0p")
                      )
                    )
                  )
                ),
                sexp(al_sym("done"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("use_avx"), int64_t{1}),
                  sexp(al_sym("<"), al_sym("dmode"), int64_t{3})
                ),
                sexp(
                  al_sym("impl"),
                  sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                  sexp(al_sym("windows"), sexp(al_sym("progn"))),
                  sexp(
                    al_sym("aarch64"),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("fbm"),
                          al_sym("i64"),
                          sexp(
                            al_sym("or"),
                            int64_t{10},
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("shl"), int64_t{11}, int64_t{4}),
                              sexp(
                                al_sym("or"),
                                int64_t{512},
                                sexp(
                                  al_sym("or"),
                                  sexp(al_sym("shl"), al_sym("dmode"), int64_t{12}),
                                  sexp(al_sym("shl"), al_sym("cw_s"), int64_t{16})
                                )
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("hd"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_r5_color_hw",
                            al_sym("fbm"),
                            al_sym("dp_r"),
                            al_sym("yp_r"),
                            al_sym("cb0p"),
                            al_sym("rb")
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                        sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("portable"),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("fbm"),
                          al_sym("i64"),
                          sexp(
                            al_sym("or"),
                            int64_t{10},
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("shl"), int64_t{11}, int64_t{4}),
                              sexp(
                                al_sym("or"),
                                int64_t{512},
                                sexp(
                                  al_sym("or"),
                                  sexp(al_sym("shl"), al_sym("dmode"), int64_t{12}),
                                  sexp(al_sym("shl"), al_sym("cw_s"), int64_t{16})
                                )
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("hd"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_r5_png_unfilter_hw",
                            al_sym("fbm"),
                            al_sym("dp_r"),
                            al_sym("yp_r"),
                            al_sym("cb0p"),
                            al_sym("rb")
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                        sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("done"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("d2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), sexp(al_sym("+"), al_sym("done"), int64_t{2}), al_sym("rb")),
                        sexp(al_sym("-"), al_sym("rb"), int64_t{2}),
                        al_sym("done")
                      )
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1r5_color420_dir_sw",
                    al_sym("dp_r"),
                    al_sym("yp_r"),
                    al_sym("cb0p"),
                    al_sym("cb1p"),
                    al_sym("cr0p"),
                    al_sym("cr1p"),
                    al_sym("rb"),
                    int64_t{0},
                    int64_t{2}
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), sexp(al_sym("+"), al_sym("d2"), int64_t{2}), al_sym("rb")),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1r5_color420_dir_sw",
                      al_sym("dp_r"),
                      al_sym("yp_r"),
                      al_sym("cb0p"),
                      al_sym("cb1p"),
                      al_sym("cr0p"),
                      al_sym("cr1p"),
                      al_sym("rb"),
                      sexp(al_sym("+"), al_sym("d2"), int64_t{2}),
                      al_sym("rb")
                    )
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1r5_color420_dir_sw",
                  al_sym("dp_r"),
                  al_sym("yp_r"),
                  al_sym("cb0p"),
                  al_sym("cb1p"),
                  al_sym("cr0p"),
                  al_sym("cr1p"),
                  al_sym("rb"),
                  int64_t{0},
                  al_sym("rb")
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("dst"))
        )
      )
    )
  );
}

/// Zero-copy color conversion directly into `mut-bytes` (`flt` 9/10/11 row modes + strip420 + vp8_fancy_strip).
// local
[[nodiscard]] AlVal xa_air_rt_w1f_mb_color_conv_routine() {
  return sexp(
    al_sym("routine"),
    "rt_mut_bytes_color_conv",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("or"),
            sexp(al_sym("val->i64"), al_sym("flt_v")),
            sexp(al_sym("val->i64"), al_sym("bpp_v"))
          ),
          int64_t{7}
        ),
        int64_t{0}
      ),
      sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("or"),
            sexp(al_sym("val->i64"), al_sym("doff_v")),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("roff_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("poff_v")),
                sexp(al_sym("val->i64"), al_sym("rb_v"))
              )
            )
          ),
          int64_t{7}
        ),
        int64_t{0}
      ),
      sexp(al_sym("tailcall"), "rt_prim_oob_val")
    ),
    sexp(
      al_sym("let-mv"),
      sexp(sexp(al_sym("dbase"), al_sym("i64")), sexp(al_sym("dlen"), al_sym("i64"))),
      sexp(al_sym("call"), "rt_mut_bytes_resolve", al_sym("dst")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("rbase"), al_sym("i64")), sexp(al_sym("rlen"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_mut_bytes_src_resolve", al_sym("raw")),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("pbase"), al_sym("i64")), sexp(al_sym("plen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_mut_bytes_src_resolve", al_sym("prev")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("flt"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{3})
              ),
              sexp(
                al_sym("bpp"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{3})
              ),
              sexp(
                al_sym("doff"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
              ),
              sexp(
                al_sym("roff"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("roff_v")), int64_t{3})
              ),
              sexp(
                al_sym("poff"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("poff_v")), int64_t{3})
              ),
              sexp(
                al_sym("rb"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rb_v")), int64_t{3})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("flt"), int64_t{10}),
                sexp(al_sym("=="), al_sym("bpp"), int64_t{11})
              ),
              sexp(
                al_sym("tailcall"),
                "rt_mut_bytes_color_strip420",
                al_sym("dst"),
                al_sym("dbase"),
                al_sym("dlen"),
                al_sym("doff"),
                al_sym("rbase"),
                al_sym("rlen"),
                al_sym("roff"),
                al_sym("pbase"),
                al_sym("plen"),
                al_sym("poff"),
                al_sym("rb")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("flt"), int64_t{10}),
                sexp(al_sym("=="), al_sym("bpp"), int64_t{15})
              ),
              sexp(
                al_sym("tailcall"),
                "rt_mut_bytes_vp8_fancy_strip",
                al_sym("dst"),
                al_sym("dbase"),
                al_sym("dlen"),
                al_sym("doff"),
                al_sym("rbase"),
                al_sym("rlen"),
                al_sym("roff"),
                al_sym("pbase"),
                al_sym("plen"),
                al_sym("poff"),
                al_sym("rb")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("rb"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
                sexp(al_sym("u>"), al_sym("roff"), al_sym("rlen")),
                sexp(al_sym("u>"), al_sym("poff"), al_sym("plen"))
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("dreq"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("rreq"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("preq"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("flt"), int64_t{9}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("bpp"), int64_t{3}),
                      sexp(al_sym("!="), al_sym("bpp"), int64_t{4}),
                      sexp(al_sym("!="), al_sym("bpp"), int64_t{5})
                    ),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("db"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("bpp"), int64_t{3}),
                          int64_t{3},
                          int64_t{4}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("u>"),
                          al_sym("rb"),
                          sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), al_sym("db"))
                        ),
                        sexp(al_sym("u>"), al_sym("rb"), sexp(al_sym("-"), al_sym("rlen"), al_sym("roff"))),
                        sexp(
                          al_sym("u>"),
                          al_sym("rb"),
                          sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("plen"), al_sym("poff")), int64_t{1})
                        )
                      ),
                      sexp(al_sym("tailcall"), "rt_prim_oob_val")
                    ),
                    sexp(al_sym("set!"), al_sym("dreq"), sexp(al_sym("*"), al_sym("rb"), al_sym("db"))),
                    sexp(al_sym("set!"), al_sym("rreq"), al_sym("rb")),
                    sexp(al_sym("set!"), al_sym("preq"), sexp(al_sym("shl"), al_sym("rb"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("flt"), int64_t{10}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("bpp"), int64_t{3}),
                        sexp(al_sym("!="), al_sym("bpp"), int64_t{4}),
                        sexp(al_sym("!="), al_sym("bpp"), int64_t{5})
                      ),
                      sexp(al_sym("tailcall"), "rt_prim_oob_val")
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("cw"),
                          al_sym("i64"),
                          sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("rb"), int64_t{1}), int64_t{1})
                        ),
                        sexp(
                          al_sym("db"),
                          al_sym("i64"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("bpp"), int64_t{3}),
                            int64_t{3},
                            int64_t{4}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("u>"),
                            al_sym("rb"),
                            sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), al_sym("db"))
                          ),
                          sexp(al_sym("u>"), al_sym("rb"), sexp(al_sym("-"), al_sym("rlen"), al_sym("roff"))),
                          sexp(
                            al_sym("u>"),
                            al_sym("cw"),
                            sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("plen"), al_sym("poff")), int64_t{2})
                          )
                        ),
                        sexp(al_sym("tailcall"), "rt_prim_oob_val")
                      ),
                      sexp(al_sym("set!"), al_sym("dreq"), sexp(al_sym("*"), al_sym("rb"), al_sym("db"))),
                      sexp(al_sym("set!"), al_sym("rreq"), al_sym("rb")),
                      sexp(al_sym("set!"), al_sym("preq"), sexp(al_sym("shl"), al_sym("cw"), int64_t{2}))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("flt"), int64_t{11}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("bpp"), int64_t{3}),
                        sexp(al_sym("tailcall"), "rt_prim_oob_val")
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("w2"), al_sym("i64"), sexp(al_sym("shr"), al_sym("rb"), int64_t{1}))),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(
                              al_sym("u>"),
                              al_sym("rb"),
                              sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("rlen"), al_sym("roff")), int64_t{3})
                            ),
                            sexp(
                              al_sym("u>"),
                              al_sym("rb"),
                              sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("plen"), al_sym("poff")), int64_t{3})
                            ),
                            sexp(
                              al_sym("u>"),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("shl"), al_sym("rb"), int64_t{1}),
                                sexp(al_sym("shl"), al_sym("w2"), int64_t{1})
                              ),
                              sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))
                            )
                          ),
                          sexp(al_sym("tailcall"), "rt_prim_oob_val")
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("dreq"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("shl"), al_sym("rb"), int64_t{1}),
                            sexp(al_sym("shl"), al_sym("w2"), int64_t{1})
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("rreq"), sexp(al_sym("*"), al_sym("rb"), int64_t{3})),
                        sexp(al_sym("set!"), al_sym("preq"), sexp(al_sym("*"), al_sym("rb"), int64_t{3}))
                      )
                    ),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rb"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("dst"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("dp"), al_sym("i64"), sexp(al_sym("+"), al_sym("dbase"), al_sym("doff"))),
                  sexp(al_sym("rp"), al_sym("i64"), sexp(al_sym("+"), al_sym("rbase"), al_sym("roff"))),
                  sexp(al_sym("pp"), al_sym("i64"), sexp(al_sym("+"), al_sym("pbase"), al_sym("poff"))),
                  sexp(al_sym("done"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("dp"), al_sym("rp")),
                      sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("rp"), al_sym("dp")), al_sym("dreq")),
                      sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("dp"), al_sym("rp")), al_sym("rreq"))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("dp"), al_sym("pp")),
                      sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("pp"), al_sym("dp")), al_sym("dreq")),
                      sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("dp"), al_sym("pp")), al_sym("preq"))
                    )
                  ),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                ),
                sexp(
                  al_sym("impl"),
                  sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                  sexp(al_sym("windows"), sexp(al_sym("progn"))),
                  sexp(al_sym("aarch64"), sexp(al_sym("progn"))),
                  sexp(
                    al_sym("portable"),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(
                              al_sym("fbm"),
                              al_sym("i64"),
                              sexp(
                                al_sym("or"),
                                al_sym("flt"),
                                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("bpp"), int64_t{4}), int64_t{512})
                              )
                            ),
                            sexp(
                              al_sym("hd"),
                              al_sym("i64"),
                              sexp(
                                al_sym("call"),
                                "rt_r5_png_unfilter_hw",
                                al_sym("fbm"),
                                al_sym("dp"),
                                al_sym("rp"),
                                al_sym("pp"),
                                al_sym("rb")
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                            sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("flt"), int64_t{10}),
                    sexp(al_sym(">"), al_sym("done"), int64_t{0})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("d2"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">"), sexp(al_sym("+"), al_sym("done"), int64_t{2}), al_sym("rb")),
                          sexp(al_sym("-"), al_sym("rb"), int64_t{2}),
                          al_sym("done")
                        )
                      )
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1r5_color_sw",
                      al_sym("flt"),
                      al_sym("bpp"),
                      al_sym("dp"),
                      al_sym("rp"),
                      al_sym("pp"),
                      al_sym("rb"),
                      int64_t{0},
                      int64_t{2}
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), sexp(al_sym("+"), al_sym("d2"), int64_t{2}), al_sym("rb")),
                      sexp(
                        al_sym("call-void"),
                        "rt_w1r5_color_sw",
                        al_sym("flt"),
                        al_sym("bpp"),
                        al_sym("dp"),
                        al_sym("rp"),
                        al_sym("pp"),
                        al_sym("rb"),
                        sexp(al_sym("+"), al_sym("d2"), int64_t{2}),
                        al_sym("rb")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("done"), al_sym("rb")),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1r5_color_sw",
                      al_sym("flt"),
                      al_sym("bpp"),
                      al_sym("dp"),
                      al_sym("rp"),
                      al_sym("pp"),
                      al_sym("rb"),
                      al_sym("done"),
                      al_sym("rb")
                    )
                  )
                ),
                sexp(al_sym("ret"), al_sym("dst"))
              )
            )
          )
        )
      )
    )
  );
}

/// Zero-copy PNG row unfilter (`flt` 0..6) directly into `mut-bytes` (`prev` may alias non-overlapping row of `dst`).
// local
[[nodiscard]] AlVal xa_air_rt_w1f_mb_png_unfilter_routine() {
  return sexp(
    al_sym("routine"),
    "rt_mut_bytes_png_unfilter",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("or"),
            sexp(al_sym("val->i64"), al_sym("flt_v")),
            sexp(al_sym("val->i64"), al_sym("bpp_v"))
          ),
          int64_t{7}
        ),
        int64_t{0}
      ),
      sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("or"),
            sexp(al_sym("val->i64"), al_sym("doff_v")),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("roff_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("poff_v")),
                sexp(al_sym("val->i64"), al_sym("rb_v"))
              )
            )
          ),
          int64_t{7}
        ),
        int64_t{0}
      ),
      sexp(al_sym("tailcall"), "rt_prim_oob_val")
    ),
    sexp(
      al_sym("let-mv"),
      sexp(sexp(al_sym("dbase"), al_sym("i64")), sexp(al_sym("dlen"), al_sym("i64"))),
      sexp(al_sym("call"), "rt_mut_bytes_resolve", al_sym("dst")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("rbase"), al_sym("i64")), sexp(al_sym("rlen"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_mut_bytes_src_resolve", al_sym("raw")),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("pbase"), al_sym("i64")), sexp(al_sym("plen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_mut_bytes_src_resolve", al_sym("prev")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("flt"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{3})
              ),
              sexp(
                al_sym("bpp"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{3})
              ),
              sexp(
                al_sym("doff"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
              ),
              sexp(
                al_sym("roff"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("roff_v")), int64_t{3})
              ),
              sexp(
                al_sym("poff"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("poff_v")), int64_t{3})
              ),
              sexp(
                al_sym("rb"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rb_v")), int64_t{3})
              ),
              sexp(
                al_sym("bpp_ok"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("bpp"), int64_t{1}),
                    sexp(al_sym("=="), al_sym("bpp"), int64_t{2}),
                    sexp(al_sym("=="), al_sym("bpp"), int64_t{3}),
                    sexp(al_sym("=="), al_sym("bpp"), int64_t{4}),
                    sexp(al_sym("=="), al_sym("bpp"), int64_t{6}),
                    sexp(al_sym("=="), al_sym("bpp"), int64_t{8})
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("uprev"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("flt"), int64_t{2}),
                    sexp(al_sym("<="), al_sym("flt"), int64_t{4})
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("flt"), int64_t{6}),
                sexp(al_sym("=="), al_sym("bpp_ok"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
                sexp(al_sym("u>"), al_sym("rb"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))),
                sexp(al_sym("u>"), al_sym("roff"), al_sym("rlen")),
                sexp(al_sym("u>"), al_sym("rb"), sexp(al_sym("-"), al_sym("rlen"), al_sym("roff"))),
                sexp(al_sym("u>"), al_sym("poff"), al_sym("plen")),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("uprev"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("rb"), sexp(al_sym("-"), al_sym("plen"), al_sym("poff")))
                )
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rb"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("dst"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("dp"), al_sym("i64"), sexp(al_sym("+"), al_sym("dbase"), al_sym("doff"))),
                sexp(al_sym("rp"), al_sym("i64"), sexp(al_sym("+"), al_sym("rbase"), al_sym("roff"))),
                sexp(al_sym("pp"), al_sym("i64"), sexp(al_sym("+"), al_sym("pbase"), al_sym("poff"))),
                sexp(al_sym("done"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("uprev"), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("dp"), al_sym("pp")),
                      sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("pp"), al_sym("dp")), al_sym("rb")),
                      sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("dp"), al_sym("pp")), al_sym("rb"))
                    )
                  ),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("dp"), al_sym("rp")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("dp"), al_sym("rp")),
                      sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("rp"), al_sym("dp")), al_sym("rb")),
                      sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("dp"), al_sym("rp")), al_sym("rb"))
                    )
                  )
                ),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("flt"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("dp"), al_sym("rp")),
                  sexp(al_sym("set!"), al_sym("done"), al_sym("rb")),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("dp"), al_sym("rb")), al_sym("rp")),
                      sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("rp"), al_sym("rb")), al_sym("dp"))
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("memcpy"),
                        sexp(al_sym("i64->ptr"), al_sym("dp")),
                        sexp(al_sym("i64->ptr"), al_sym("rp")),
                        al_sym("rb")
                      ),
                      sexp(al_sym("set!"), al_sym("done"), al_sym("rb"))
                    )
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("disj"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("dp"), al_sym("rb")), al_sym("rp")),
                          sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("rp"), al_sym("rb")), al_sym("dp"))
                        ),
                        int64_t{4096},
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("fb"),
                      al_sym("i64"),
                      sexp(
                        al_sym("or"),
                        al_sym("flt"),
                        sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("bpp"), int64_t{4}), al_sym("disj"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("impl"),
                    sexp(
                      al_sym("wasm32"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{1}),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("hd"),
                              al_sym("i64"),
                              sexp(
                                al_sym("call"),
                                "rt_r5_png_unfilter_hw",
                                sexp(al_sym("or"), al_sym("fb"), int64_t{256}),
                                al_sym("dp"),
                                al_sym("rp"),
                                al_sym("pp"),
                                al_sym("rb")
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                            sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                          )
                        )
                      )
                    ),
                    sexp(al_sym("windows"), sexp(al_sym("progn"))),
                    sexp(
                      al_sym("aarch64"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("hd"),
                              al_sym("i64"),
                              sexp(
                                al_sym("call"),
                                "rt_r5_png_unfilter_hw",
                                sexp(al_sym("or"), al_sym("fb"), int64_t{256}),
                                al_sym("dp"),
                                al_sym("rp"),
                                al_sym("pp"),
                                al_sym("rb")
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                            sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("portable"),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"))),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{12}), int64_t{0}),
                          sexp(
                            al_sym("let*"),
                            sexp(
                              sexp(
                                al_sym("hm"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
                                  int64_t{2},
                                  int64_t{1}
                                )
                              ),
                              sexp(
                                al_sym("hd"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("call"),
                                  "rt_r5_png_unfilter_hw",
                                  sexp(al_sym("or"), al_sym("fb"), sexp(al_sym("shl"), al_sym("hm"), int64_t{8})),
                                  al_sym("dp"),
                                  al_sym("rp"),
                                  al_sym("pp"),
                                  al_sym("rb")
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                              sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                            )
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("done"), al_sym("rb")),
                sexp(
                  al_sym("call-void"),
                  "rt_w1r5_png_unfilter_sw",
                  al_sym("flt"),
                  al_sym("bpp"),
                  al_sym("dp"),
                  al_sym("rp"),
                  al_sym("pp"),
                  al_sym("rb"),
                  al_sym("done")
                )
              ),
              sexp(al_sym("ret"), al_sym("dst"))
            )
          )
        )
      )
    )
  );
}

/// Whole-frame zero-copy strided planar I420 -> RGBA32 (mode 0, VP8 fancy) or RGB24 (mode 1, JPEG fancy) into `mut-bytes`.
/// yost = y_off | (y_stride << 30), uost = u_off | (uv_stride << 30), vods = v_off | (dst_stride << 30),
/// whm = w | (h << 16) | (mode << 32). Zero sub/pack copies, zero GC alloc, full NEON st4/st3 + AVX2 + SW parity!
// local
[[nodiscard]] AlVal xa_air_rt_w1f_mb_yuv420_routine() {
  return sexp(
    al_sym("routine"),
    "rt_mut_bytes_yuv420_to_rgba",
    sexp(
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("y_v"), al_sym("val")),
      sexp(al_sym("u_v"), al_sym("val")),
      sexp(al_sym("v_v"), al_sym("val")),
      sexp(al_sym("yost_v"), al_sym("val")),
      sexp(al_sym("uost_v"), al_sym("val")),
      sexp(al_sym("vods_v"), al_sym("val")),
      sexp(al_sym("whm_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("or"),
            sexp(al_sym("val->i64"), al_sym("doff_v")),
            sexp(
              al_sym("or"),
              sexp(al_sym("val->i64"), al_sym("yost_v")),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("uost_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("vods_v")),
                  sexp(al_sym("val->i64"), al_sym("whm_v"))
                )
              )
            )
          ),
          int64_t{7}
        ),
        int64_t{0}
      ),
      sexp(al_sym("tailcall"), "rt_prim_oob_val")
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("doff"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
        ),
        sexp(
          al_sym("yost"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("yost_v")), int64_t{3})
        ),
        sexp(
          al_sym("uost"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("uost_v")), int64_t{3})
        ),
        sexp(
          al_sym("vods"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("vods_v")), int64_t{3})
        ),
        sexp(
          al_sym("whm"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("whm_v")), int64_t{3})
        ),
        sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("and"), al_sym("whm"), int64_t{65535})),
        sexp(
          al_sym("h"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("whm"), int64_t{16}), int64_t{65535})
        ),
        sexp(al_sym("mode"), al_sym("i64"), sexp(al_sym("shr"), al_sym("whm"), int64_t{32})),
        sexp(
          al_sym("yoff"),
          al_sym("i64"),
          sexp(al_sym("and"), al_sym("yost"), int64_t{1073741823})
        ),
        sexp(al_sym("yst0"), al_sym("i64"), sexp(al_sym("shr"), al_sym("yost"), int64_t{30})),
        sexp(
          al_sym("uoff"),
          al_sym("i64"),
          sexp(al_sym("and"), al_sym("uost"), int64_t{1073741823})
        ),
        sexp(al_sym("uvst0"), al_sym("i64"), sexp(al_sym("shr"), al_sym("uost"), int64_t{30})),
        sexp(
          al_sym("voff"),
          al_sym("i64"),
          sexp(al_sym("and"), al_sym("vods"), int64_t{1073741823})
        ),
        sexp(al_sym("dst_st0"), al_sym("i64"), sexp(al_sym("shr"), al_sym("vods"), int64_t{30}))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("doff"), int64_t{0}),
          sexp(al_sym("<"), al_sym("yost"), int64_t{0}),
          sexp(al_sym("<"), al_sym("uost"), int64_t{0}),
          sexp(al_sym("<"), al_sym("vods"), int64_t{0}),
          sexp(al_sym("<"), al_sym("whm"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("mode"), int64_t{1}),
          sexp(al_sym("<"), al_sym("w"), int64_t{1}),
          sexp(al_sym(">"), al_sym("w"), int64_t{16384}),
          sexp(al_sym("<"), al_sym("h"), int64_t{1}),
          sexp(al_sym(">"), al_sym("h"), int64_t{16384})
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("dbpp"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
              int64_t{4},
              int64_t{3}
            )
          ),
          sexp(
            al_sym("cw"),
            al_sym("i64"),
            sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("w"), int64_t{1}), int64_t{1})
          ),
          sexp(
            al_sym("ch"),
            al_sym("i64"),
            sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("h"), int64_t{1}), int64_t{1})
          ),
          sexp(
            al_sym("yst"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("yst0"), int64_t{0}),
              al_sym("w"),
              al_sym("yst0")
            )
          ),
          sexp(
            al_sym("uvst"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("uvst0"), int64_t{0}),
              al_sym("cw"),
              al_sym("uvst0")
            )
          ),
          sexp(
            al_sym("dst_st"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("dst_st0"), int64_t{0}),
              sexp(al_sym("*"), al_sym("w"), al_sym("dbpp")),
              al_sym("dst_st0")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("yst"), al_sym("w")),
            sexp(al_sym(">"), al_sym("yst"), int64_t{65536}),
            sexp(al_sym("<"), al_sym("uvst"), al_sym("cw")),
            sexp(al_sym(">"), al_sym("uvst"), int64_t{32768}),
            sexp(al_sym("<"), al_sym("dst_st"), sexp(al_sym("*"), al_sym("w"), al_sym("dbpp"))),
            sexp(al_sym(">"), al_sym("dst_st"), int64_t{262144})
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("dbase"), al_sym("i64")), sexp(al_sym("dlen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_mut_bytes_resolve", al_sym("dst")),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("ybase"), al_sym("i64")), sexp(al_sym("ylen"), al_sym("i64"))),
            sexp(al_sym("call"), "rt_mut_bytes_src_resolve", al_sym("y_v")),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("ubase"), al_sym("i64")), sexp(al_sym("ulen"), al_sym("i64"))),
              sexp(al_sym("call"), "rt_mut_bytes_src_resolve", al_sym("u_v")),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("vbase"), al_sym("i64")), sexp(al_sym("vlen"), al_sym("i64"))),
                sexp(al_sym("call"), "rt_mut_bytes_src_resolve", al_sym("v_v")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("dreq"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("*"), sexp(al_sym("-"), al_sym("h"), int64_t{1}), al_sym("dst_st")),
                        sexp(al_sym("*"), al_sym("w"), al_sym("dbpp"))
                      )
                    ),
                    sexp(
                      al_sym("yreq"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("*"), sexp(al_sym("-"), al_sym("h"), int64_t{1}), al_sym("yst")),
                        al_sym("w")
                      )
                    ),
                    sexp(
                      al_sym("uvreq"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("*"), sexp(al_sym("-"), al_sym("ch"), int64_t{1}), al_sym("uvst")),
                        al_sym("cw")
                      )
                    ),
                    sexp(al_sym("dp"), al_sym("i64"), sexp(al_sym("+"), al_sym("dbase"), al_sym("doff"))),
                    sexp(al_sym("yp"), al_sym("i64"), sexp(al_sym("+"), al_sym("ybase"), al_sym("yoff"))),
                    sexp(al_sym("up"), al_sym("i64"), sexp(al_sym("+"), al_sym("ubase"), al_sym("uoff"))),
                    sexp(al_sym("vp"), al_sym("i64"), sexp(al_sym("+"), al_sym("vbase"), al_sym("voff")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
                      sexp(al_sym("u>"), al_sym("dreq"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))),
                      sexp(al_sym("u>"), al_sym("yoff"), al_sym("ylen")),
                      sexp(al_sym("u>"), al_sym("yreq"), sexp(al_sym("-"), al_sym("ylen"), al_sym("yoff"))),
                      sexp(al_sym("u>"), al_sym("uoff"), al_sym("ulen")),
                      sexp(al_sym("u>"), al_sym("uvreq"), sexp(al_sym("-"), al_sym("ulen"), al_sym("uoff"))),
                      sexp(al_sym("u>"), al_sym("voff"), al_sym("vlen")),
                      sexp(al_sym("u>"), al_sym("uvreq"), sexp(al_sym("-"), al_sym("vlen"), al_sym("voff"))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u<"), al_sym("dp"), al_sym("yp")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("yp"), al_sym("dp")), al_sym("dreq")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("dp"), al_sym("yp")), al_sym("yreq"))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u<"), al_sym("dp"), al_sym("up")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("up"), al_sym("dp")), al_sym("dreq")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("dp"), al_sym("up")), al_sym("uvreq"))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u<"), al_sym("dp"), al_sym("vp")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("vp"), al_sym("dp")), al_sym("dreq")),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("dp"), al_sym("vp")), al_sym("uvreq"))
                      )
                    ),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("ptrs"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32})),
                      sexp(al_sym("use_hw"), al_sym("i64"), int64_t{0}),
                      sexp(
                        al_sym("fbm"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                          sexp(
                            al_sym("or"),
                            int64_t{10},
                            sexp(al_sym("or"), sexp(al_sym("shl"), int64_t{14}, int64_t{4}), int64_t{512})
                          ),
                          sexp(
                            al_sym("or"),
                            int64_t{10},
                            sexp(al_sym("or"), sexp(al_sym("shl"), int64_t{12}, int64_t{4}), int64_t{512})
                          )
                        )
                      ),
                      sexp(al_sym("r"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("impl"),
                      sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                      sexp(al_sym("windows"), sexp(al_sym("progn"))),
                      sexp(
                        al_sym("aarch64"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                            int64_t{0}
                          ),
                          sexp(al_sym("set!"), al_sym("use_hw"), int64_t{1})
                        )
                      ),
                      sexp(
                        al_sym("portable"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{4}),
                            int64_t{0}
                          ),
                          sexp(al_sym("set!"), al_sym("use_hw"), int64_t{1})
                        )
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("r"), al_sym("h")),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(al_sym("cy"), al_sym("i64"), sexp(al_sym("shr"), al_sym("r"), int64_t{1})),
                          sexp(
                            al_sym("cy1"),
                            al_sym("i64"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("r"), int64_t{1}), int64_t{0}),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym(">"), al_sym("cy"), int64_t{0}),
                                sexp(al_sym("-"), al_sym("cy"), int64_t{1}),
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("<"), sexp(al_sym("+"), al_sym("cy"), int64_t{1}), al_sym("ch")),
                                sexp(al_sym("+"), al_sym("cy"), int64_t{1}),
                                al_sym("cy")
                              )
                            )
                          ),
                          sexp(
                            al_sym("dp_r"),
                            al_sym("i64"),
                            sexp(al_sym("+"), al_sym("dp"), sexp(al_sym("*"), al_sym("r"), al_sym("dst_st")))
                          ),
                          sexp(
                            al_sym("yp_r"),
                            al_sym("i64"),
                            sexp(al_sym("+"), al_sym("yp"), sexp(al_sym("*"), al_sym("r"), al_sym("yst")))
                          ),
                          sexp(
                            al_sym("u0p"),
                            al_sym("i64"),
                            sexp(al_sym("+"), al_sym("up"), sexp(al_sym("*"), al_sym("cy"), al_sym("uvst")))
                          ),
                          sexp(
                            al_sym("u1p"),
                            al_sym("i64"),
                            sexp(al_sym("+"), al_sym("up"), sexp(al_sym("*"), al_sym("cy1"), al_sym("uvst")))
                          ),
                          sexp(
                            al_sym("v0p"),
                            al_sym("i64"),
                            sexp(al_sym("+"), al_sym("vp"), sexp(al_sym("*"), al_sym("cy"), al_sym("uvst")))
                          ),
                          sexp(
                            al_sym("v1p"),
                            al_sym("i64"),
                            sexp(al_sym("+"), al_sym("vp"), sexp(al_sym("*"), al_sym("cy1"), al_sym("uvst")))
                          ),
                          sexp(al_sym("done"), al_sym("i64"), int64_t{0})
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("use_hw"), int64_t{1}),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("store"), al_sym("i64"), al_sym("ptrs"), int64_t{0}, al_sym("u0p")),
                            sexp(al_sym("store"), al_sym("i64"), al_sym("ptrs"), int64_t{8}, al_sym("u1p")),
                            sexp(al_sym("store"), al_sym("i64"), al_sym("ptrs"), int64_t{16}, al_sym("v0p")),
                            sexp(al_sym("store"), al_sym("i64"), al_sym("ptrs"), int64_t{24}, al_sym("v1p")),
                            sexp(
                              al_sym("impl"),
                              sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                              sexp(al_sym("windows"), sexp(al_sym("progn"))),
                              sexp(
                                al_sym("aarch64"),
                                sexp(
                                  al_sym("let"),
                                  sexp(
                                    sexp(
                                      al_sym("hd"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("call"),
                                        "rt_r5_color_hw",
                                        al_sym("fbm"),
                                        al_sym("dp_r"),
                                        al_sym("yp_r"),
                                        sexp(al_sym("ptr->i64"), al_sym("ptrs")),
                                        al_sym("w")
                                      )
                                    )
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                                    sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                                  )
                                )
                              ),
                              sexp(
                                al_sym("portable"),
                                sexp(
                                  al_sym("let"),
                                  sexp(
                                    sexp(
                                      al_sym("hd"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("call"),
                                        "rt_r5_png_unfilter_hw",
                                        al_sym("fbm"),
                                        al_sym("dp_r"),
                                        al_sym("yp_r"),
                                        sexp(al_sym("ptr->i64"), al_sym("ptrs")),
                                        al_sym("w")
                                      )
                                    )
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                                    sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                                  )
                                )
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">"), al_sym("done"), int64_t{0}),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("d2"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym(">"), sexp(al_sym("+"), al_sym("done"), int64_t{2}), al_sym("w")),
                                  sexp(al_sym("-"), al_sym("w"), int64_t{2}),
                                  al_sym("done")
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                              sexp(
                                al_sym("progn"),
                                sexp(
                                  al_sym("call-void"),
                                  "rt_w1r5_vp8_fancy_dir_sw",
                                  al_sym("dp_r"),
                                  al_sym("yp_r"),
                                  al_sym("u0p"),
                                  al_sym("u1p"),
                                  al_sym("v0p"),
                                  al_sym("v1p"),
                                  al_sym("w"),
                                  int64_t{0},
                                  int64_t{2},
                                  int64_t{0}
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("<"), sexp(al_sym("+"), al_sym("d2"), int64_t{2}), al_sym("w")),
                                  sexp(
                                    al_sym("call-void"),
                                    "rt_w1r5_vp8_fancy_dir_sw",
                                    al_sym("dp_r"),
                                    al_sym("yp_r"),
                                    al_sym("u0p"),
                                    al_sym("u1p"),
                                    al_sym("v0p"),
                                    al_sym("v1p"),
                                    al_sym("w"),
                                    sexp(al_sym("+"), al_sym("d2"), int64_t{2}),
                                    al_sym("w"),
                                    int64_t{0}
                                  )
                                )
                              ),
                              sexp(
                                al_sym("progn"),
                                sexp(
                                  al_sym("call-void"),
                                  "rt_w1r5_color420_dir_sw",
                                  al_sym("dp_r"),
                                  al_sym("yp_r"),
                                  al_sym("u0p"),
                                  al_sym("u1p"),
                                  al_sym("v0p"),
                                  al_sym("v1p"),
                                  al_sym("w"),
                                  int64_t{0},
                                  int64_t{2}
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("<"), sexp(al_sym("+"), al_sym("d2"), int64_t{2}), al_sym("w")),
                                  sexp(
                                    al_sym("call-void"),
                                    "rt_w1r5_color420_dir_sw",
                                    al_sym("dp_r"),
                                    al_sym("yp_r"),
                                    al_sym("u0p"),
                                    al_sym("u1p"),
                                    al_sym("v0p"),
                                    al_sym("v1p"),
                                    al_sym("w"),
                                    sexp(al_sym("+"), al_sym("d2"), int64_t{2}),
                                    al_sym("w")
                                  )
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                            sexp(
                              al_sym("call-void"),
                              "rt_w1r5_vp8_fancy_dir_sw",
                              al_sym("dp_r"),
                              al_sym("yp_r"),
                              al_sym("u0p"),
                              al_sym("u1p"),
                              al_sym("v0p"),
                              al_sym("v1p"),
                              al_sym("w"),
                              int64_t{0},
                              al_sym("w"),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("call-void"),
                              "rt_w1r5_color420_dir_sw",
                              al_sym("dp_r"),
                              al_sym("yp_r"),
                              al_sym("u0p"),
                              al_sym("u1p"),
                              al_sym("v0p"),
                              al_sym("v1p"),
                              al_sym("w"),
                              int64_t{0},
                              al_sym("w")
                            )
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
                    ),
                    sexp(al_sym("ret"), al_sym("dst"))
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

/// Assembles all fd I/O, CRC32C, IEEE CRC-32, Adler-32, u8-vec word/copy/fill, and R4 byte-lane routines into one flat list.
[[nodiscard]] AlVal xa_air_rt_w1f_routines() {
  return al_append(al_list(
    xa_air_rt_w1f_open_flags_routine(),
    xa_air_rt_w1f_fd_open_routine(),
    xa_air_rt_w1f_fd_close_routine(),
    xa_air_rt_w1f_fd_size_routine(),
    xa_air_rt_w1f_fd_pread_routine(),
    xa_air_rt_w1f_fd_pwrite_routine(),
    xa_air_rt_w1f_fd_write_append_routine(),
    xa_air_rt_w1f_fd_pread_u8_routine(),
    xa_air_rt_w1f_fd_pwrite_u8_routine(),
    xa_air_rt_w1f_fd_fdatasync_routine(),
    xa_air_rt_w1f_fd_ftruncate_routine(),
    xa_air_rt_w1f_fd_fsync_dir_routine(),
    xa_air_rt_w1f_fd_flock_routine(),
    xa_air_rt_w1f_fallocate_routine(),
    xa_air_rt_w1f_fd_fallocate_routine(),
    xa_air_rt_w1f_fd_fallocate_keep_routine(),
    xa_air_rt_w1f_crc32c_sw_routine(),
    xa_air_rt_w1f_crc32c_raw_routine(),
    xa_air_rt_w1f_crc32c_u8_vec_routine(),
    xa_air_rt_w1f_crc32c_str_routine(),
    xa_air_rt_w1f_media_hw_probe_routine(),
    xa_air_rt_w1f_crc32_ieee_hw_routine(),
    xa_air_rt_w1f_adler32_hw_routine(),
    xa_air_rt_w1f_media_hw_flags_routine(),
    xa_air_rt_w1f_crc32_ieee_sw_routine(),
    xa_air_rt_w1f_crc32_ieee_raw_slow_routine(),
    xa_air_rt_w1f_crc32_ieee_raw_routine(),
    xa_air_rt_w1f_crc32_ieee_sb_routine(),
    xa_air_rt_w1f_crc32_ieee_u8_vec_routine(),
    xa_air_rt_w1f_crc32_ieee_str_routine(),
    xa_air_rt_w1f_adler32_sw_routine(),
    xa_air_rt_w1f_adler32_raw_routine(),
    xa_air_rt_w1f_adler32_update_routine(),
    xa_air_rt_w1f_adler32_combine_routine(),
    xa_air_rt_w1f_u8_vec_u16_at_routine(),
    xa_air_rt_w1f_u8_vec_u32_at_routine(),
    xa_air_rt_w1f_u8_vec_u56_at_routine(),
    xa_air_rt_w1f_u8_set_word_routine(),
    xa_air_rt_w1f_u8_vec_set_u16_routine(),
    xa_air_rt_w1f_fbip_u8_vec_set_u16_routine(),
    xa_air_rt_w1f_u8_vec_set_u32_routine(),
    xa_air_rt_w1f_fbip_u8_vec_set_u32_routine(),
    xa_air_rt_w1f_u8_vec_set_u56_routine(),
    xa_air_rt_w1f_fbip_u8_vec_set_u56_routine(),
    xa_air_rt_w1f_u8_copy_avx_routine(),
    xa_air_rt_w1f_u8_copy_avx_ret_routine(),
    xa_air_rt_w1f_u8_copy_short_routine(),
    xa_air_rt_w1f_blit2d_rows_avx_routine(),
    xa_air_rt_w1f_u8_fill_avx_routine(),
    xa_air_rt_w1f_u8_copy_overlap_routine(),
    xa_air_rt_w1f_u8_copy_slow_routine(),
    xa_air_rt_w1f_u8_vec_copy_routine(),
    xa_air_rt_w1f_fbip_u8_vec_copy_routine(),
    xa_air_rt_w1f_u8_fill_routine(),
    xa_air_rt_w1f_u8_vec_fill_routine(),
    xa_air_rt_w1f_fbip_u8_vec_fill_routine(),
    xa_air_rt_w1f_u8_eq_range_sb_routine(),
    xa_air_rt_w1f_u8_vec_eq_range_routine(),
    xa_air_rt_w1f_clone_u8v_routine(),
    xa_air_rt_w1f_clone_i32v_routine(),
    xa_air_rt_w1f_u8_byte_op_sw_routine(),
    xa_air_rt_w1f_u8_byte_op_routine(),
    xa_air_rt_w1f_u8_lut256_routine(),
    xa_air_rt_w1f_u8_swizzle4_sw_routine(),
    xa_air_rt_w1f_u8_swizzle4_routine(),
    xa_air_rt_w1f_mb_swizzle4_routine(),
    xa_air_rt_w1f_mb_vp8_fancy_routine(),
    xa_air_rt_w1f_mb_strip420_routine(),
    xa_air_rt_w1f_mb_color_conv_routine(),
    xa_air_rt_w1f_mb_png_unfilter_routine(),
    xa_air_rt_w1f_mb_yuv420_routine(),
    xa_air_rt_w1f_u8_deinterleave_routine(),
    xa_air_rt_w1f_u8_interleave_routine(),
    xa_air_rt_w1f_u8_macc_sw_routine(),
    xa_air_rt_w1f_u8_macc_lane_chk_routine(),
    xa_air_rt_w1f_u8_macc_routine(),
    xa_air_rt_w1f_resample_h_sw_routine(),
    xa_air_rt_w1f_resample_h_chk_routine(),
    xa_air_rt_w1f_resample_h_routine(),
    xa_air_rt_w1f_resample_v16_sw_routine(),
    xa_air_rt_w1f_resample_v16_chk_routine(),
    xa_air_rt_w1f_resample_v16_routine()
  ), al_append(xa_air_rt_w1f_r4_hw_stubs(), al_append(xa_air_rt_w1f_u8_interleave_sw_routines(), al_append(xa_air_rt_w1f_r4_entries(), xa_air_rt_w1r5_routines()))));
}

