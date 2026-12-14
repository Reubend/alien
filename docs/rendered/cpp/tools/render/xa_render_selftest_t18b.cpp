// [Alien pure view (cpp) | 14 fns, 0 structs | 8 effectful]
// effects: sys-exec=3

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
template <typename... Args> inline std::string al_cat(const Args&... args) {
  std::string out;
  (out.append(al_str(args)), ...);
  return out;
}
inline AlVal al_print(const AlVal&) { return nullptr; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }

/// Check that no internal T18B markers or leaked `BangE` effect-parameter tokens appear in rendered code.
// local
[[nodiscard]] bool xar_t18b_test_clean_p(std::string out) {
  return ((al_len(out) > int64_t{0}) &&
    al_truthy(xar_st_m_has_none(
      out,
      "__xar_t18b_dyn_pack",
      "__xar_t18b_dyn_call",
      ":alien-eff-params",
      ":alien-t18b-dyn",
      "BangE",
      "bang_e"
    )));
}

/// Compile and run a rendered Rust view with a custom `main` tail via `rustc` (`[SKIP]` when absent).
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t18b_test_run_rust(auto td, std::string stem, std::string rs, std::string tail, std::string want) {
  const auto rc = xar_which_cached("rustc", td);
  if (al_equal(rc, "")) {
    (void)(xar_skip("rustc", al_cat(stem, " rust run"), al_cat(td, "/x")));
    return true;
  } else {
    const auto src = xar_path_join(td, al_cat(stem, ".rs"));
    const auto exe = xar_path_join(td, al_cat(stem, "_bin"));
    [[maybe_unused]] const auto _w = al_write_file(src, al_cat(rs, "\n", tail, "\n"));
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
        (void)(al_print(al_cat("  ", stem, " rust run: got=", xar_trim(al_head(al_tail(rr))), " want=", want)));
        return false;
      }
    }
  }
}

/// Run optional `tsc --noEmit --strict` on rendered TypeScript, emitting `[SKIP]` when `tsc` is absent.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t18b_test_check_tsc(auto td, std::string stem, std::string ts) {
  const auto tsc = xar_which_cached("tsc", td);
  if (al_equal(tsc, "")) {
    (void)(xar_skip("tsc", al_cat(stem, " tsc --noEmit --strict"), al_cat(td, "/x")));
    return true;
  } else {
    const auto tp = xar_path_join(td, al_cat(stem, "_strict.ts"));
    [[maybe_unused]] const auto _w = al_write_file(tp, ts);
    const auto r = al_sys_exec(al_list(tsc, "--noEmit", "--strict", "--target", "ES2022", "--module", "ES2022", tp), "");
    (void)(xar_safe_unlink(tp));
    return (al_head(r) == int64_t{0});
  }
}

/// Verify Swift and Kotlin balance, determinism, clean markers, needles, and optional compiler checks (`[SKIP]` if absent).
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t18b_test_check_sk(auto td, std::string stem, std::string src, std::string sw, std::string kt) {
  const auto sw2 = xar_t15_test_render(src, "swift");
  const auto kt2 = xar_t15_test_render(src, "kotlin");
  const auto sw_ok = al_and(
    al_equal(sw, sw2),
    [&]() -> AlVal {
      return al_and(
        xar_st_sk_balanced_p(sw),
        [&]() -> AlVal {
          return xar_t15_test_swift_tool(td, stem, sw);
        }
      );
    }
  );
  const auto kt_ok = al_and(
    al_equal(kt, kt2),
    [&]() -> AlVal {
      return al_and(
        xar_st_sk_balanced_p(kt),
        [&]() -> AlVal {
          return xar_t15_test_kotlin_tool(td, stem, kt);
        }
      );
    }
  );
  return (al_truthy(sw_ok) && al_truthy(kt_ok));
}

/// Verify compact-src and compact-ast both preserve all expected syntax substrings and re-parse cleanly.
// local
[[nodiscard]] bool xar_t18b_test_check_compact(std::string src, auto src_needles, auto ast_needles) {
  const auto csrc = xar_t15_test_render(src, "compact-src");
  const auto cast = xar_t15_test_render(src, "compact-ast");
  const auto p1 = xar_parse_lisp(csrc);
  const auto p2 = xar_parse_lisp(cast);
  return ((!al_is_null(al_head(p1))) &&
    (!al_is_null(al_head(p2))) &&
    al_truthy(xar_t15_test_has_list(csrc, src_needles)) &&
    al_truthy(xar_t15_test_has_list(cast, ast_needles)));
}

/// Executable effect-polymorphic trait fixture covering pure, `!io`, `(!io !fs)`, parameterized `:where`, and default methods.
// local
[[nodiscard]] std::string xar_t18b_test_eff_src() {
  return al_cat("(struct Fixed (val i64))\n", "(struct Adder (bias i64))\n", "(struct Mult (fac i64))\n", "(struct (Wrap s) (inner s))\n", "(trait (Store s !e)\n", "  (store-get ((x s) (k i64)) -> i64 !e)\n", "  (def store-twice ((x s) (k i64)) -> i64 !e (+ (store-get x k) (store-get x k))))\n", "(impl (Store Fixed)\n", "  (def store-get ((x Fixed) (k i64)) -> i64 (Fixed-val x)))\n", "(impl (Store Adder !io)\n", "  (def store-get ((x Adder) (k i64)) -> i64 !io (+ (Adder-bias x) k)))\n", "(impl (Store Mult (!io !fs))\n", "  (def store-get ((x Mult) (k i64)) -> i64 (!io !fs) (* (Mult-fac x) k)))\n", "(impl (s !e :where (Store s !e)) (Store (Wrap s) !e)\n", "  (def store-get ((x (Wrap s)) (k i64)) -> i64 !e (+ (store-get (Wrap-inner x) k) 2)))\n", "(def (lookup a !e :where (Store a !e)) ((st a) (k i64)) -> i64 !e (store-get st k))\n", "(def run-concrete ((k i64)) -> i64 (!io !fs)\n", "  (+ (lookup (make-Fixed 7) k)\n", "     (lookup (make-Adder 10) k)\n", "     (lookup (make-Mult 4) k)\n", "     (store-twice (make-Fixed 5) k)))\n", "(def run-eff () -> i64 (!io !fs)\n", "  (+ (run-concrete 3)\n", "     (lookup (make-Wrap (make-Adder 10)) 3)))\n");
}

/// Check rendered text across all 9 code views for effect-polymorphic traits.
// local
[[nodiscard]] bool xar_t18b_test_eff_text_ok(std::string py, std::string js, std::string ts, std::string rs, std::string go, std::string erl, std::string cpp, std::string sw, std::string kt) {
  return (xar_t18b_test_clean_p(py) &&
    xar_t18b_test_clean_p(js) &&
    xar_t18b_test_clean_p(ts) &&
    xar_t18b_test_clean_p(rs) &&
    xar_t18b_test_clean_p(go) &&
    xar_t18b_test_clean_p(erl) &&
    xar_t18b_test_clean_p(cpp) &&
    xar_t18b_test_clean_p(sw) &&
    xar_t18b_test_clean_p(kt) &&
    al_truthy(xar_has_all(
      py,
      "# Effects: !e",
      "class Store[S](Protocol):",
      "def lookup[A: Store](st: A, k: int) -> int:"
    )) &&
    al_truthy(xar_has_all(js, "Object.freeze({", "function lookup(st, k)")) &&
    al_truthy(xar_has_all(
      ts,
      "export interface Store<S = unknown>",
      "export function lookup<A extends Store>(st: A, k: bigint): bigint"
    )) &&
    al_truthy(xar_has_all(
      rs,
      "pub trait Store {",
      "impl Store for Fixed",
      "impl<S: Store + Clone> Store for Wrap<S>",
      "pub fn lookup<A: Store + Clone>"
    )) &&
    al_truthy(xar_has_all(
      go,
      "type Store[S any] interface {",
      "func lookup[A any](st A, k int64) int64"
    )) &&
    al_truthy(xar_has_all(erl, "% Effects: !e", "% -callback store_get(", "lookup(St, K) ->")) &&
    al_truthy(xar_has_all(
      cpp,
      "concept Store =",
      "template <Store A>",
      "int64_t lookup(A st, int64_t k)"
    )) &&
    al_truthy(xar_has_all(
      sw,
      "// Effects: !e",
      "protocol Store {",
      "func lookup<A>(_ st: A, _ k: Int64) -> Int64"
    )) &&
    al_truthy(xar_has_all(
      kt,
      "// Effects: !e",
      "interface Store<S> {",
      "fun <A> lookup(st: A, k: Long): Long"
    )));
}

/// Self-test: effect-polymorphic traits across all 10 targets with live py/js/ts/erl/go/cpp/rust execution.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t18b_test_eff_run(auto td) {
  const auto src = xar_t18b_test_eff_src();
  const auto py = xar_t15_test_render(src, "py");
  const auto js = xar_t15_test_render(src, "js");
  const auto ts = xar_t15_test_render(src, "ts");
  const auto rs = xar_t15_test_render(src, "rust");
  const auto go = xar_t15_test_render(src, "go");
  const auto erl = xar_t15_test_render(src, "erl");
  const auto cpp = xar_t15_test_render(src, "cpp");
  const auto sw = xar_t15_test_render(src, "swift");
  const auto kt = xar_t15_test_render(src, "kotlin");
  const auto want = "57";
  const auto py_shim = al_cat("make_fixed = Fixed; fixed_val = lambda x: x.val\n", "make_adder = Adder; adder_bias = lambda x: x.bias\n", "make_mult = Mult; mult_fac = lambda x: x.fac\n", "make_wrap = Wrap; wrap_inner = lambda x: x.inner\n", "print(run_eff())");
  const auto js_shim = al_cat("const makeFixed=(val)=>new Fixed(val), fixedVal=x=>x.val;\n", "const makeAdder=(bias)=>new Adder(bias), adderBias=x=>x.bias;\n", "const makeMult=(fac)=>new Mult(fac), multFac=x=>x.fac;\n", "const makeWrap=(inner)=>new Wrap(inner), wrapInner=x=>x.inner;\n", "console.log(String(runEff()));");
  const auto ts_shim = al_cat("const makeFixed=(val:bigint):Fixed=>({val}), fixedVal=(x:Fixed)=>x.val;\n", "const makeAdder=(bias:bigint):Adder=>({bias}), adderBias=(x:Adder)=>x.bias;\n", "const makeMult=(fac:bigint):Mult=>({fac}), multFac=(x:Mult)=>x.fac;\n", "const makeWrap=<S>(inner:S):Wrap<S>=>({inner}), wrapInner=<S>(x:Wrap<S>)=>x.inner;\n", "console.log(String(runEff()));");
  const auto rs_tail = al_cat("impl Clone for Fixed { fn clone(&self) -> Self { Fixed { val: self.val } } }\n", "impl Clone for Adder { fn clone(&self) -> Self { Adder { bias: self.bias } } }\n", "impl Clone for Mult { fn clone(&self) -> Self { Mult { fac: self.fac } } }\n", "impl<S: Clone> Clone for Wrap<S> { fn clone(&self) -> Self { Wrap { inner: self.inner.clone() } } }\n", "fn fixed_val(x: Fixed) -> i64 { x.val }\n", "fn adder_bias(x: Adder) -> i64 { x.bias }\n", "fn mult_fac(x: Mult) -> i64 { x.fac }\n", "fn wrap_inner<S>(x: Wrap<S>) -> S { x.inner }\n", "fn main() { println!(\"{}\", run_eff()); }\n");
  const auto go_with_acc = al_cat(go, "\nfunc fixedVal(x Fixed) int64 { return x.Val }\n", "func adderBias(x Adder) int64 { return x.Bias }\n", "func multFac(x Mult) int64 { return x.Fac }\n", "func wrapInner[S any](x Wrap[S]) S { return x.Inner }\n");
  const auto cpp_tail = "#include <iostream>\nint main() { std::cout << run_eff() << \"\\n\"; return 0; }\n";
  const auto ok_py = xar_st_run_py(td, "t18b-eff-py", py, py_shim, want);
  const auto ok_js = xar_st_run_js(td, "t18b-eff-js", js, js_shim, want);
  const auto ok_ts = xar_st_run_ts(td, "t18b-eff-ts", ts, ts_shim, want);
  const auto ok_erl = xar_st_run_erl(td, "t18b-eff-erl", erl, "alien_mod:run_eff()", want);
  const auto ok_rs = xar_t18b_test_run_rust(td, "t18b_eff_rs", rs, rs_tail, want);
  const auto ok_go = xar_t15_test_run_go(td, "t18beff", go_with_acc, "fmt.Println(runEff())", want);
  const auto ok_cpp = xar_st_run_cpp_one(td, "t18b_eff_cpp", cpp, cpp_tail, want);
  const auto ok_tsc = xar_t18b_test_check_tsc(td, "t18b_eff", ts);
  const auto ok_sk = xar_t18b_test_check_sk(td, "t18b_eff", src, sw, kt);
  const auto txt = xar_t18b_test_eff_text_ok(py, js, ts, rs, go, erl, cpp, sw, kt);
  const auto cmp = xar_t18b_test_check_compact(
    src,
    al_list(
      "(trait (Store s !e)",
      "(impl (Store Adder !io)",
      "(impl (Store Mult (!io !fs))",
      "(impl (s !e :where (Store s !e)) (Store (Wrap s) !e)",
      "(def (lookup a !e :where (Store a !e))"
    ),
    al_list(
      "(trait (store s !e)",
      "(impl (store adder !io)",
      "(impl (store mult (!io !fs))",
      "(impl (s !e :where (store s !e)) (store (wrap s) !e)",
      "(def (lookup a !e :where (store a !e))"
    )
  );
  const auto ok = al_and(
    ok_py,
    [&]() -> AlVal {
      return al_and(
        ok_js,
        [&]() -> AlVal {
          return al_and(
            ok_ts,
            [&]() -> AlVal {
              return al_and(
                ok_erl,
                [&]() -> AlVal {
                  return al_and(
                    ok_rs,
                    [&]() -> AlVal {
                      return al_and(
                        ok_go,
                        [&]() -> AlVal {
                          return al_and(
                            ok_cpp,
                            [&]() -> AlVal {
                              return al_and(
                                ok_tsc,
                                [&]() -> AlVal {
                                  return al_and(ok_sk, [&]() -> AlVal { return al_and(txt, [&]() -> AlVal { return cmp; }); });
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
  return al_truthy(xar_st_report(
    "t18b-eff-traits",
    ok,
    [&]() -> AlVal {
      if (al_truthy(ok)) {
        return "effect-polymorphic traits (pure/!io/(!io !fs)/param :where/defaults) across all 10 targets + live py/js/ts/erl/rs/go/cpp ok";
      } else {
        return xar_st_m_flags(
          "py"(ok_py),
          "js"(ok_js),
          "ts"(ok_ts),
          "erl"(ok_erl),
          "rs"(ok_rs),
          "go"(ok_go),
          "cpp"(ok_cpp),
          "tsc"(ok_tsc),
          "sk"(ok_sk),
          "txt"(txt),
          "cmp"(cmp)
        );
      }
    }()
  ));
}

/// Executable `dyn` fixture covering unary effect-polymorphic `dyn`, supertraits, defaults, and assoc types.
// local
[[nodiscard]] std::string xar_t18b_test_dyn_src() {
  return al_cat("(struct Fixed (val i64))\n", "(struct Bias (bias i64))\n", "(struct Boxed (n i64))\n", "(trait (Tagged s)\n", "  (tag-id ((x s)) -> i64))\n", "(trait (Source s !e) :super (Tagged s)\n", "  (read-val ((x s) (k i64)) -> i64 !e)\n", "  (def read-plus1 ((x s) (k i64)) -> i64 !e (+ (read-val x k) 1)))\n", "(impl (Tagged Fixed) (def tag-id ((x Fixed)) -> i64 100))\n", "(impl (Tagged Bias) (def tag-id ((x Bias)) -> i64 200))\n", "(impl (Source Fixed) (def read-val ((x Fixed) (k i64)) -> i64 (Fixed-val x)))\n", "(impl (Source Bias !fs) (def read-val ((x Bias) (k i64)) -> i64 !fs (+ (Bias-bias x) k)))\n", "(def call-one ((d (dyn (Source !fs))) (k i64)) -> i64 !fs\n", "  (+ (tag-id d) (read-val d k) (read-plus1 d k)))\n", "(def sum-two ((a (dyn (Source !fs))) (b (dyn (Source !fs))) (k i64)) -> i64 !fs\n", "  (+ (call-one a k) (call-one b k)))\n", "(def sum-vec ((xs (vec (dyn (Source !fs)))) (k i64)) -> i64 !fs\n", "  (+ (read-val (vec-ref xs 0) k) (read-val (vec-ref xs 1) k)))\n", "(def run-vec () -> i64 !fs\n", "  (sum-vec (vec (pack-dyn (Source !fs) (make-Fixed 10))\n", "                (pack-dyn (Source !fs) (make-Bias 5))) 3))\n", "(trait (Seq s !e)\n", "  (:type Elem)\n", "  (seq-head ((x s)) -> (Elem s) !e))\n", "(impl (Seq Boxed !io)\n", "  (:type Elem i64)\n", "  (def seq-head ((x Boxed)) -> i64 !io (Boxed-n x)))\n", "(def get-head ((d (dyn (Seq !io (= (Elem) i64))))) -> i64 !io (seq-head d))\n", "(def run-dyn () -> i64 (!io !fs)\n", "  (+ (sum-two (pack-dyn (Source !fs) (make-Fixed 10))\n", "              (pack-dyn (Source !fs) (make-Bias 5)) 3)\n", "     (get-head (pack-dyn (Seq !io (= (Elem) i64)) (make-Boxed 42)))))\n");
}

/// Check Section 10.2 spellings across all 9 non-compact views for `dyn` and `pack-dyn`.
// local
[[nodiscard]] bool xar_t18b_test_dyn_text_ok(std::string py, std::string js, std::string ts, std::string rs, std::string go, std::string erl, std::string cpp, std::string sw, std::string kt) {
  return (xar_t18b_test_clean_p(py) &&
    xar_t18b_test_clean_p(js) &&
    xar_t18b_test_clean_p(ts) &&
    xar_t18b_test_clean_p(rs) &&
    xar_t18b_test_clean_p(go) &&
    xar_t18b_test_clean_p(erl) &&
    xar_t18b_test_clean_p(cpp) &&
    xar_t18b_test_clean_p(sw) &&
    xar_t18b_test_clean_p(kt) &&
    al_truthy(xar_has_all(py, "d: Source", "class Source[S](Tagged[S], Protocol):", "make_fixed(10)")) &&
    al_truthy(xar_has_all(js, "Source_fixed.readVal(__d, k)", "d.readVal(k)", "d.tagId()")) &&
    al_truthy(xar_has_all(
      ts,
      "export interface SourceDyn",
      "export interface SeqDyn<Elem = unknown>",
      "d: SourceDyn",
      "d: SeqDyn<bigint>"
    )) &&
    al_truthy(xar_has_all(
      rs,
      "Box<dyn Source>",
      "Box::new(make_fixed(10)) as Box<dyn Source>",
      "Box<dyn Seq<Elem = i64>>",
      "fn read_val(&self, k: i64) -> i64"
    )) &&
    al_truthy(xar_has_all(
      go,
      "type Source interface {",
      "type SeqDyn[Elem any] interface {",
      "Source(makeFixed(10))",
      "d.readVal(k)"
    )) &&
    al_truthy(xar_has_all(
      erl,
      "{dyn, atom(), any()}",
      "{dyn, source_fixed,",
      "{dyn, source_bias,",
      "al_dyn_source_read_val("
    )) &&
    al_truthy(xar_has_all(
      cpp,
      "struct SourceDyn {",
      "std::shared_ptr<SourceDyn>",
      "make_source_dyn(",
      "d->read_val(k)",
      "std::shared_ptr<SeqDyn<int64_t>>"
    )) &&
    al_truthy(xar_has_all(
      sw,
      "protocol Source: Tagged {",
      "any Source",
      "as any Source",
      "any Seq<Int64>",
      "d.readVal(k)"
    )) &&
    al_truthy(xar_has_all(
      kt,
      "interface Source : Tagged {",
      "d: Source",
      "as Source",
      "d: Seq<Long>",
      "d.readVal(k)"
    )));
}

/// Self-test: `dyn` existentials (unary, supertraits, defaults, assoc types) across all 10 targets + live execution.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t18b_test_dyn_run(auto td) {
  const auto src = xar_t18b_test_dyn_src();
  const auto py = xar_t15_test_render(src, "py");
  const auto js = xar_t15_test_render(src, "js");
  const auto ts = xar_t15_test_render(src, "ts");
  const auto rs = xar_t15_test_render(src, "rust");
  const auto go = xar_t15_test_render(src, "go");
  const auto erl = xar_t15_test_render(src, "erl");
  const auto cpp = xar_t15_test_render(src, "cpp");
  const auto sw = xar_t15_test_render(src, "swift");
  const auto kt = xar_t15_test_render(src, "kotlin");
  const auto want_all = "380|18";
  const auto py_shim = al_cat("make_fixed = Fixed; fixed_val = lambda x: x.val\n", "make_bias = Bias; bias_bias = lambda x: x.bias\n", "make_boxed = Boxed; boxed_n = lambda x: x.n\n", "print(f\"{run_dyn()}|{run_vec()}\")");
  const auto js_shim = al_cat("const makeFixed=(val)=>new Fixed(val), fixedVal=x=>x.val;\n", "const makeBias=(bias)=>new Bias(bias), biasBias=x=>x.bias;\n", "const makeBoxed=(n)=>new Boxed(n), boxedN=x=>x.n;\n", "console.log(String(runDyn()) + '|' + String(runVec()));");
  const auto ts_shim = al_cat("const makeFixed=(val:bigint):Fixed=>({val}), fixedVal=(x:Fixed)=>x.val;\n", "const makeBias=(bias:bigint):Bias=>({bias}), biasBias=(x:Bias)=>x.bias;\n", "const makeBoxed=(n:bigint):Boxed=>({n}), boxedN=(x:Boxed)=>x.n;\n", "console.log(String(runDyn()) + '|' + String(runVec()));");
  const auto rs_tail = al_cat("fn fixed_val(x: Fixed) -> i64 { x.val }\n", "fn bias_bias(x: Bias) -> i64 { x.bias }\n", "fn boxed_n(x: Boxed) -> i64 { x.n }\n", "fn main() { println!(\"{}|{}\", run_dyn(), run_vec()); }\n");
  const auto go_with_acc = al_cat(go, "\nfunc fixedVal(x Fixed) int64 { return x.Val }\n", "func biasBias(x Bias) int64 { return x.Bias }\n", "func boxedN(x Boxed) int64 { return x.N }\n");
  const auto cpp_tail = "#include <iostream>\nint main() { std::cout << run_dyn() << \"|\" << run_vec() << \"\\n\"; return 0; }\n";
  const auto ok_py = xar_st_run_py(td, "t18b-dyn-py", py, py_shim, want_all);
  const auto ok_js = xar_st_run_js(td, "t18b-dyn-js", js, js_shim, want_all);
  const auto ok_ts = xar_st_run_ts(td, "t18b-dyn-ts", ts, ts_shim, want_all);
  const auto ok_erl = xar_st_run_erl(
    td,
    "t18b-dyn-erl",
    erl,
    "{alien_mod:run_dyn(), alien_mod:run_vec()}",
    "{380,18}"
  );
  const auto ok_rs = xar_t18b_test_run_rust(td, "t18b_dyn_rs", rs, rs_tail, want_all);
  const auto ok_go = xar_t15_test_run_go(
    td,
    "t18bdyn",
    go_with_acc,
    "fmt.Printf(\"%d|%d\\n\", runDyn(), runVec())",
    want_all
  );
  const auto ok_cpp = xar_st_run_cpp_one(td, "t18b_dyn_cpp", cpp, cpp_tail, want_all);
  const auto ok_tsc = xar_t18b_test_check_tsc(td, "t18b_dyn", ts);
  const auto ok_sk = xar_t18b_test_check_sk(td, "t18b_dyn", src, sw, kt);
  const auto txt = xar_t18b_test_dyn_text_ok(py, js, ts, rs, go, erl, cpp, sw, kt);
  const auto cmp = xar_t18b_test_check_compact(
    src,
    al_list(
      "(dyn (Source !fs))",
      "(pack-dyn (Source !fs)",
      "(dyn (Seq !io (= (Elem) i64)))",
      "(pack-dyn (Seq !io (= (Elem) i64))"
    ),
    al_list(
      "(dyn (source !fs))",
      "(pack-dyn (source !fs)",
      "(dyn (seq !io (= (elem) i64)))",
      "(pack-dyn (seq !io (= (elem) i64))"
    )
  );
  const auto ok = al_and(
    ok_py,
    [&]() -> AlVal {
      return al_and(
        ok_js,
        [&]() -> AlVal {
          return al_and(
            ok_ts,
            [&]() -> AlVal {
              return al_and(
                ok_erl,
                [&]() -> AlVal {
                  return al_and(
                    ok_rs,
                    [&]() -> AlVal {
                      return al_and(
                        ok_go,
                        [&]() -> AlVal {
                          return al_and(
                            ok_cpp,
                            [&]() -> AlVal {
                              return al_and(
                                ok_tsc,
                                [&]() -> AlVal {
                                  return al_and(ok_sk, [&]() -> AlVal { return al_and(txt, [&]() -> AlVal { return cmp; }); });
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
  return al_truthy(xar_st_report(
    "t18b-dyn-existentials",
    ok,
    [&]() -> AlVal {
      if (al_truthy(ok)) {
        return "dyn existentials (unary/supertraits/defaults/assoc types) across all 10 targets + live py/js/ts/erl/rs/go/cpp ok";
      } else {
        return xar_st_m_flags(
          "py"(ok_py),
          "js"(ok_js),
          "ts"(ok_ts),
          "erl"(ok_erl),
          "rs"(ok_rs),
          "go"(ok_go),
          "cpp"(ok_cpp),
          "tsc"(ok_tsc),
          "sk"(ok_sk),
          "txt"(txt),
          "cmp"(cmp)
        );
      }
    }()
  ));
}

/// Assert that rendering `src` fails closed with an error containing `needle` for every language in `langs`.
// local
// effects: !try
[[nodiscard]] bool xar_t18b_test_raises_all(std::string src, auto langs, std::string needle) {
  if (al_is_null(langs)) {
    return true;
  } else {
    const auto [ok, msg] = xar_t15_test_try_render(src, al_head(langs));
    if ((!al_truthy(ok)) && al_truthy(xar_str_contains_p(msg, needle))) {
      return xar_t18b_test_raises_all(src, al_tail(langs), needle);
    } else {
      return false;
    }
  }
}

/// Self-test: fail-closed diagnostics for non-object-safe traits, unbound assoc types, `!dyn`, and unlowerable `pack-dyn`.
// local
// effects: (!io !try)
[[nodiscard]] bool xar_t18b_test_diag_run() {
  const auto all9 = al_list("py", "js", "ts", "rust", "go", "erl", "cpp", "swift", "kotlin");
  const auto o1_src = "(trait (Conv a b) (conv ((x a)) -> b))\n(def f ((d (dyn Conv))) -> i64 0)\n";
  const auto o2_src = "(trait (BadRecv s) (m ((k i64) (x s)) -> i64))\n(def f ((d (dyn BadRecv))) -> i64 0)\n";
  const auto o3_src = "(trait (Store s !e) (put-s ((x s) (k str)) -> s !e))\n(def f ((d (dyn (Store !io)))) -> i64 0)\n";
  const auto assoc_src = "(trait (Seq s) (:type Elem) (hd ((x s)) -> (Elem s)))\n(def f ((d (dyn Seq))) -> i64 0)\n";
  const auto bdyn_src = "(trait (Src s !e) (rd ((x s)) -> i64 !e))\n(def f ((d (dyn (Src !dyn)))) -> i64 0)\n";
  const auto unk_pack_src = "(trait (Seq s) (:type Elem) (hd ((x s)) -> (Elem s)))\n(def f (x) -> (dyn (Seq (= (Elem) i64))) (pack-dyn (Seq (= (Elem) i64)) x))\n";
  const auto pimpl_src = "(trait (Conv a b !e) (conv ((x a)) -> b !e))\n(impl (a b !e :where (Conv a b !e)) (Conv (list a) (list b) !e) (def conv ((x (list a))) -> (list b) !e x))\n";
  const auto go_dep_src = "(struct (Wrap s) (inner s))\n(trait (Put s !e) (put-v ((x s) (k i64)) -> s !e))\n(impl (s !e :where (Put s !e)) (Put (Wrap s) !e) (def put-v ((x (Wrap s)) (k i64)) -> (Wrap s) !e x))\n";
  const auto go_pattern_src = "(struct (Wrap s) (inner s))\n(trait (Read s !e) (rd ((x s)) -> i64 !e))\n(impl (s !e :where (Read s !e)) (Read (Wrap (list s)) !e) (def rd ((x (Wrap (list s)))) -> i64 !e 0))\n";
  const auto ok_o1 = xar_t18b_test_raises_all(o1_src, all9, "not object safe");
  const auto ok_o2 = xar_t18b_test_raises_all(o2_src, all9, "not object safe");
  const auto ok_o3 = xar_t18b_test_raises_all(o3_src, all9, "not object safe");
  const auto ok_o3_cmp = [&]() -> AlVal {
    const auto [ok, _o] = xar_t15_test_try_render(o3_src, "compact");
    return ok;
  }();
  const auto ok_assoc = xar_t18b_test_raises_all(assoc_src, all9, "must bind associated type");
  const auto ok_bdyn = xar_t18b_test_raises_all(bdyn_src, all9, "!dyn is not a valid effect argument");
  const auto ok_unk = xar_t18b_test_raises_all(
    unk_pack_src,
    al_list("py", "js", "ts", "go", "erl"),
    "requires a statically known receiver type"
  );
  const auto ok_pimpl = xar_t18b_test_raises_all(pimpl_src, all9, "non-unary :where constraint");
  const auto ok_godep = (xar_t18b_test_raises_all(go_dep_src, al_list("go"), "parameterized generic struct impl") &&
    xar_t18b_test_raises_all(
      go_pattern_src,
      al_list("go"),
      "parameterized generic struct impl"
    ));
  const auto ok = al_and(
    ok_o1,
    [&]() -> AlVal {
      return al_and(
        ok_o2,
        [&]() -> AlVal {
          return al_and(
            ok_o3,
            [&]() -> AlVal {
              return al_and(
                ok_o3_cmp,
                [&]() -> AlVal {
                  return al_and(
                    ok_assoc,
                    [&]() -> AlVal {
                      return al_and(
                        ok_bdyn,
                        [&]() -> AlVal {
                          return al_and(
                            ok_unk,
                            [&]() -> AlVal {
                              return al_and(ok_pimpl, [&]() -> AlVal { return ok_godep; });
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
  return al_truthy(xar_st_report(
    "t18b-diagnostics",
    ok,
    [&]() -> AlVal {
      if (al_truthy(ok)) {
        return "object safety (O1/O2/O3, compact kept), unbound assoc, !dyn, untyped assoc pack-dyn, non-unary impl :where, and Go generic-struct Self-returning impl fail closed";
      } else {
        return xar_st_m_flags(
          "o1"(ok_o1),
          "o2"(ok_o2),
          "o3"(ok_o3),
          "o3-cmp"(ok_o3_cmp),
          "assoc"(ok_assoc),
          "bdyn"(ok_bdyn),
          "unk"(ok_unk),
          "pimpl"(ok_pimpl),
          "godep"(ok_godep)
        );
      }
    }()
  ));
}

/// Run all Wave-T18B renderer self-tests.
// effects: (!io !fs !exec !try)
[[nodiscard]] bool xar_t18b_test_run(auto td) {
  const auto ok1 = xar_t18b_test_eff_run(td);
  const auto ok2 = xar_t18b_test_dyn_run(td);
  const auto ok3 = xar_t18b_test_diag_run();
  return (al_truthy(ok1) && al_truthy(ok2) && al_truthy(ok3));
}

