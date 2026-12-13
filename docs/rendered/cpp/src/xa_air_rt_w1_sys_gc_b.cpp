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
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
}
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }

[[nodiscard]] AlVal xa_air_rt_w1s_rt_gc_run_preamble_stmts(auto acr_pool_p);
[[nodiscard]] AlVal xa_air_rt_w1s_rt_gc_run_path_a_form();
[[nodiscard]] AlVal xa_air_rt_w1s_rt_gc_run_path_b_form(auto acr_pool_p);
[[nodiscard]] AlVal xa_air_rt_w1s_acr_grow_young(auto surv_expr);
[[nodiscard]] AlVal xa_air_rt_w1s_rt_gc_run_path_c_form(auto acr_pool_p);
[[nodiscard]] AlVal xa_air_rt_w1s_rt_gc_run_path_c_inner(auto acr_pool_p);
[[nodiscard]] AlVal xa_air_rt_w1s_rt_w1s_parse_lisp_core_main_form();
[[nodiscard]] AlVal xa_air_rt_w1s_rt_w1s_parse_lisp_core_scan_body();
[[nodiscard]] AlVal xa_air_rt_w1s_rt_w1s_parse_lisp_core_close_paren_body();
[[nodiscard]] AlVal xa_air_rt_w1s_rt_w1s_parse_lisp_core_string_body();
[[nodiscard]] AlVal xa_air_rt_w1s_rt_w1s_parse_lisp_core_atom_body();

/// Single-slot nursery copy helper for `rt_w1s_gc_scan_minor_loop` (zero spills).
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_minor_slot_local(auto ov_expr, auto dst_base, auto dst_off) {
  return al_list(
    al_sym("let"),
    al_list(al_list(al_sym("ov"), al_sym("i64"), ov_expr)),
    al_list(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("ov"), al_sym("ns")), al_sym("tagged_span")),
        sexp(
          al_sym("u<"),
          sexp(al_sym("-"), sexp(al_sym("and"), al_sym("ov"), int64_t{7}), int64_t{1}),
          int64_t{6}
        )
      ),
      al_list(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("ov"), int64_t{7})),
          sexp(
            al_sym("op"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("and"), al_sym("ov"), int64_t{-8}))
          ),
          sexp(
            al_sym("chdr"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0})
          )
        ),
        xa_air_rt_w1s_gc_copy_slot(
          al_sym("op"),
          al_sym("chdr"),
          al_sym("tg"),
          dst_base,
          dst_off,
          nullptr
        )
      )
    )
  );
}

/// Pair (hdr == 6152) branch of `rt_w1s_gc_scan_minor_loop`: zero-spill 2x-MLP across car/cdr (3 copy-slot bodies).
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_w1s_gc_scan_minor_loop_pair_scan() {
  return al_list(
    al_sym("let"),
    sexp(
      sexp(al_sym("ps"), al_sym("i64"), al_sym("scan")),
      sexp(
        al_sym("ov0"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("scan")),
          int64_t{8}
        )
      ),
      sexp(
        al_sym("ov1"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("scan")),
          int64_t{16}
        )
      )
    ),
    sexp(al_sym("set!"), al_sym("scan"), sexp(al_sym("+"), al_sym("scan"), int64_t{24})),
    al_list(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(
          al_sym("u<"),
          sexp(al_sym("-"), al_sym("ov0"), al_sym("ns")),
          al_sym("tagged_span")
        ),
        sexp(
          al_sym("u<"),
          sexp(al_sym("-"), sexp(al_sym("and"), al_sym("ov0"), int64_t{7}), int64_t{1}),
          int64_t{6}
        )
      ),
      al_list(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tg0"), al_sym("i64"), sexp(al_sym("and"), al_sym("ov0"), int64_t{7})),
          sexp(
            al_sym("op0"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("and"), al_sym("ov0"), int64_t{-8}))
          ),
          sexp(
            al_sym("chdr0"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("op0"), int64_t{0})
          ),
          sexp(al_sym("chdr1"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("u<"),
              sexp(al_sym("-"), al_sym("ov1"), al_sym("ns")),
              al_sym("tagged_span")
            ),
            sexp(
              al_sym("u<"),
              sexp(al_sym("-"), sexp(al_sym("and"), al_sym("ov1"), int64_t{7}), int64_t{1}),
              int64_t{6}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("chdr1"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("and"), al_sym("ov1"), int64_t{-8})),
              int64_t{0}
            )
          )
        ),
        xa_air_rt_w1s_gc_copy_slot(
          al_sym("op0"),
          al_sym("chdr0"),
          al_sym("tg0"),
          al_sym("ps"),
          int64_t{8},
          nullptr
        ),
        al_list(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("chdr1"), int64_t{0}),
          al_list(
            al_sym("let"),
            sexp(
              sexp(al_sym("tg1"), al_sym("i64"), sexp(al_sym("and"), al_sym("ov1"), int64_t{7})),
              sexp(
                al_sym("op1"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("and"), al_sym("ov1"), int64_t{-8}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("ptr->i64"), al_sym("op1")),
                sexp(al_sym("ptr->i64"), al_sym("op0"))
              ),
              sexp(
                al_sym("set!"),
                al_sym("chdr1"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op1"), int64_t{0})
              )
            ),
            xa_air_rt_w1s_gc_copy_slot(
              al_sym("op1"),
              al_sym("chdr1"),
              al_sym("tg1"),
              al_sym("ps"),
              int64_t{16},
              nullptr
            )
          )
        )
      ),
      xa_air_rt_w1s_gc_minor_slot_local(al_sym("ov1"), al_sym("ps"), int64_t{16})
    )
  );
}

/// Generic (hdr != 6152) branch of `rt_w1s_gc_scan_minor_loop`: zero-spill 1-slot loop with fast paths for strings (16),
/// HAMT nodes (232), maps (168, root at +16), vectors (104), and closures (32).
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_w1s_gc_scan_minor_loop_generic_scan() {
  return al_list(
    al_sym("let"),
    sexp(
      sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248})),
      sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8})),
      sexp(al_sym("sb"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("se"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{16}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("set!"), al_sym("scan"), sexp(al_sym("+"), al_sym("scan"), al_sym("totb"))),
        sexp(al_sym("continue"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{232}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{16})),
        sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("scan"), al_sym("totb")))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{16})),
          sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("scan"), int64_t{24}))
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(al_sym("shr"), int64_t{577282360}, sexp(al_sym("shr"), al_sym("sub"), int64_t{3})),
                int64_t{1}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("scan"), sexp(al_sym("+"), al_sym("scan"), al_sym("totb"))),
              sexp(al_sym("continue"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("scan")),
                    int64_t{8}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{16})),
              sexp(
                al_sym("set!"),
                al_sym("se"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), al_sym("scan"), int64_t{16}),
                  sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{32}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{32})),
                sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("scan"), al_sym("totb")))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{8})),
                sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("scan"), int64_t{16}))
              )
            )
          )
        )
      )
    ),
    sexp(al_sym("set!"), al_sym("scan"), sexp(al_sym("+"), al_sym("scan"), al_sym("totb"))),
    al_list(
      al_sym("while"),
      sexp(al_sym("u<"), al_sym("sb"), al_sym("se")),
      xa_air_rt_w1s_gc_minor_slot_local(
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{0}),
        al_sym("sb"),
        int64_t{0}
      ),
      sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("sb"), int64_t{8}))
    )
  );
}

/// Builds compact single-body minor-GC remset scanner `rt_w1s_gc_scan_remset_minor`, pausing on bit-0 entries.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_scan_remset_minor_form() {
  return al_list(
    al_sym("routine"),
    "rt_w1s_gc_scan_remset_minor",
    sexp(
      sexp(al_sym("rbuf"), al_sym("i64")),
      sexp(al_sym("ri_in"), al_sym("i64")),
      sexp(al_sym("rcnt"), al_sym("i64")),
      sexp(al_sym("ns"), al_sym("i64")),
      sexp(al_sym("nsz"), al_sym("i64")),
      sexp(al_sym("to_slot"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let"),
      sexp(
        sexp(al_sym("ri"), al_sym("i64"), al_sym("ri_in")),
        sexp(
          al_sym("tagged_span"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("+"), al_sym("nsz"), int64_t{7}), int64_t{-8})
        ),
        sexp(
          al_sym("to_p"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("to_slot")),
              int64_t{0}
            )
          )
        )
      ),
      al_list(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("ri"), al_sym("rcnt")),
        al_list(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("slot_addr"),
              al_sym("i64"),
              sexp(
                al_sym("loadx"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("rbuf")),
                al_sym("ri"),
                int64_t{8},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("slot_addr"), int64_t{1}), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("to_slot")),
                int64_t{0},
                sexp(al_sym("ptr->i64"), al_sym("to_p"))
              ),
              sexp(al_sym("ret"), al_sym("ri"))
            )
          ),
          xa_air_rt_w1s_gc_minor_slot_local(
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("slot_addr")),
              int64_t{0}
            ),
            al_sym("slot_addr"),
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("ri"), sexp(al_sym("+"), al_sym("ri"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("to_slot")),
        int64_t{0},
        sexp(al_sym("ptr->i64"), al_sym("to_p"))
      ),
      sexp(al_sym("ret"), al_sym("ri"))
    )
  );
}

/// Rebuilds the call-free leaf `rt_w1s_gc_scan_minor_loop` routine from zero-spill pair and generic branches.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_w1s_gc_scan_minor_loop_form() {
  return al_list(
    al_sym("routine"),
    "rt_w1s_gc_scan_minor_loop",
    sexp(
      sexp(al_sym("scan_s"), al_sym("i64")),
      sexp(al_sym("to_p_in"), al_sym("i64")),
      sexp(al_sym("ns"), al_sym("i64")),
      sexp(al_sym("nsz"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let"),
      sexp(
        sexp(al_sym("scan"), al_sym("i64"), al_sym("scan_s")),
        sexp(al_sym("to_p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("to_p_in"))),
        sexp(
          al_sym("tagged_span"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("+"), al_sym("nsz"), int64_t{7}), int64_t{-8})
        )
      ),
      al_list(
        al_sym("while"),
        sexp(al_sym("u<"), al_sym("scan"), sexp(al_sym("ptr->i64"), al_sym("to_p"))),
        al_list(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("hdr"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("scan")),
                int64_t{0}
              )
            )
          ),
          al_list(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("hdr"), int64_t{6152}),
            xa_air_rt_w1s_rt_w1s_gc_scan_minor_loop_generic_scan(),
            xa_air_rt_w1s_rt_w1s_gc_scan_minor_loop_pair_scan()
          )
        )
      ),
      sexp(al_sym("ret"), sexp(al_sym("ptr->i64"), al_sym("to_p")))
    )
  );
}

/// Piece 1 of the oversized `rt_gc_run` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-gc-run-form.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_gc_run_piece_1() {
  return sexp(sexp(al_sym("attrs"), al_sym("noguard")));
}

/// Piece 2 of the oversized `rt_gc_run` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-gc-run-form-for; constructs the top-level `(let* ...)` with same-shard sub-helpers for the Path A/B/C bodies so each `def-` stays <= 140 LOC.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_gc_run_piece_2(auto acr_pool_p) {
  return al_list(
    al_cons(al_sym("let*"), al_cons(al_append(sexp(
      sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
      sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
      sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
      sexp(al_sym("sz0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size"))),
      sexp(
        al_sym("nsz"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sz0"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("ne"), al_sym("ns")),
            sexp(al_sym("-"), al_sym("ne"), al_sym("ns")),
            int64_t{65536}
          ),
          al_sym("sz0")
        )
      ),
      sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
      sexp(
        al_sym("used_n"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
            sexp(al_sym("u>="), al_sym("cur_hp"), al_sym("ns"))
          ),
          sexp(al_sym("-"), al_sym("cur_hp"), al_sym("ns")),
          int64_t{0}
        )
      ),
      sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
      sexp(al_sym("oe"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end"))),
      sexp(al_sym("ob"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-bump"))),
      sexp(al_sym("alt_s"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-start"))),
      sexp(al_sym("alt_e"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-end"))),
      sexp(al_sym("maj_req"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("is-major")))
    ), [&]() -> AlVal {
      if (al_truthy(acr_pool_p)) {
        return sexp(
          sexp(
            al_sym("want_sz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{123000})),
                int64_t{0}
              ),
              int64_t{0}
            )
          )
        );
      } else {
        return nullptr;
      }
    }()), al_append(xa_air_rt_w1s_rt_gc_run_preamble_stmts(acr_pool_p), al_list(
      xa_air_rt_w1s_rt_gc_run_path_a_form(),
      xa_air_rt_w1s_rt_gc_run_path_b_form(acr_pool_p),
      xa_air_rt_w1s_rt_gc_run_path_c_form(acr_pool_p)
    ))))
  );
}

/// Initial old-gen lazy creation statement for `rt_gc_run`; when acr-pool-p is truthy, draws from rt_acr_old_alloc and clears TC+184.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_gc_run_init_old_stmt(auto acr_pool_p) {
  if (al_truthy(acr_pool_p)) {
    return sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), al_sym("os"), int64_t{0}),
        sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
        sexp(al_sym("=="), al_sym("maj_req"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("init0"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(al_sym("u>="), al_sym("nsz"), int64_t{1048576})
              ),
              sexp(al_sym("shl"), al_sym("nsz"), int64_t{1}),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("nsz"), int64_t{65536}),
                int64_t{65536},
                al_sym("nsz")
              )
            )
          ),
          sexp(al_sym("mcap"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_max_heap_cap")),
          sexp(
            al_sym("init_osz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("init0"), al_sym("mcap"))
              ),
              al_sym("mcap"),
              al_sym("init0")
            )
          ),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_old_alloc", al_sym("init_osz"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("m"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_gc_oom"),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("tc-store"), al_sym("old-start"), al_sym("m")),
        sexp(al_sym("tc-store"), al_sym("old-bump"), al_sym("m")),
        sexp(
          al_sym("tc-store"),
          al_sym("old-end"),
          sexp(al_sym("+"), al_sym("m"), al_sym("init_osz"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{184})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("semi-size")), int64_t{0}),
          sexp(al_sym("tc-store"), al_sym("semi-size"), al_sym("init_osz"))
        ),
        sexp(al_sym("set!"), al_sym("os"), al_sym("m")),
        sexp(al_sym("set!"), al_sym("ob"), al_sym("m")),
        sexp(al_sym("set!"), al_sym("oe"), sexp(al_sym("+"), al_sym("m"), al_sym("init_osz")))
      )
    );
  } else {
    return sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), al_sym("os"), int64_t{0}),
        sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
        sexp(al_sym("=="), al_sym("maj_req"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("init0"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(al_sym("u>="), al_sym("nsz"), int64_t{1048576})
              ),
              sexp(al_sym("shl"), al_sym("nsz"), int64_t{1}),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("nsz"), int64_t{65536}),
                int64_t{65536},
                al_sym("nsz")
              )
            )
          ),
          sexp(al_sym("mcap"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_max_heap_cap")),
          sexp(
            al_sym("init_osz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("init0"), al_sym("mcap"))
              ),
              al_sym("mcap"),
              al_sym("init0")
            )
          ),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              al_sym("init_osz"),
              int64_t{3},
              int64_t{34},
              int64_t{-1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("m"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_gc_oom"),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("tc-store"), al_sym("old-start"), al_sym("m")),
        sexp(al_sym("tc-store"), al_sym("old-bump"), al_sym("m")),
        sexp(
          al_sym("tc-store"),
          al_sym("old-end"),
          sexp(al_sym("+"), al_sym("m"), al_sym("init_osz"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("semi-size")), int64_t{0}),
          sexp(al_sym("tc-store"), al_sym("semi-size"), al_sym("init_osz"))
        ),
        sexp(al_sym("set!"), al_sym("os"), al_sym("m")),
        sexp(al_sym("set!"), al_sym("ob"), al_sym("m")),
        sexp(al_sym("set!"), al_sym("oe"), sexp(al_sym("+"), al_sym("m"), al_sym("init_osz")))
      )
    );
  }
}

/// Pooled transient arena-nursery borrow expression for `rt_acr_gc_run`: when `rt_acr_nursery_grow` cannot grow
/// inside `with-arena` because `acr_nur_budget` is full, borrow a warm power-of-2 slab (64 KiB..256 KiB) from
/// `rt_acr_old_alloc`, track it in `acr_nur_grown`, and mark `TC+122992` bit 62 so `rt_arena_exit` returns it.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_acr_borrow_arena_form(auto req_expr) {
  return al_quasiquote(sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym(">"), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
      sexp(al_sym("!="), al_unquote(req_expr), int64_t{0}),
      sexp(al_sym("u<="), al_unquote(req_expr), int64_t{131072}),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122904})),
          int64_t{0}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_enabled")),
          int64_t{0}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{3})
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("pol"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nursery_max")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("cap"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("pol"), int64_t{0}),
            sexp(al_sym("-"), int64_t{0}, al_sym("pol")),
            al_sym("pol")
          )
        ),
        sexp(
          al_sym("act"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("stk"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("act"), int64_t{0}),
            int64_t{0},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{40}
            )
          )
        ),
        sexp(
          al_sym("target"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_unquote(req_expr), int64_t{49152}),
            int64_t{65536},
            sexp(
              al_sym("if"),
              sexp(al_sym("u<="), al_unquote(req_expr), int64_t{98304}),
              int64_t{131072},
              int64_t{262144}
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("stk"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("target"), al_sym("nsz")),
          sexp(al_sym("u<="), al_sym("target"), al_sym("cap"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("mem"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_old_alloc", al_sym("target"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), al_sym("mem"), int64_t{0}),
              sexp(al_sym("u<="), al_sym("mem"), int64_t{-4096})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("cns"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      al_sym("stk"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("act")),
                        int64_t{48}
                      )
                    ),
                    int64_t{3456}
                  )
                ),
                sexp(
                  al_sym("held"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("ns"), al_sym("cns")),
                    int64_t{0},
                    al_sym("nsz")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("held"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u>="), al_sym("nsz"), int64_t{65536}),
                    sexp(al_sym("u<="), al_sym("nsz"), int64_t{2097152}),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("and"), al_sym("nsz"), sexp(al_sym("-"), al_sym("nsz"), int64_t{1})),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_acr_old_free", al_sym("ns"), al_sym("nsz"), al_sym("nsz")),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ns"), al_sym("nsz"))
                )
              ),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_grown")),
                int64_t{0},
                sexp(al_sym("-"), al_sym("target"), al_sym("held"))
              ),
              sexp(al_sym("tc-store"), al_sym("nursery-start"), al_sym("mem")),
              sexp(
                al_sym("tc-store"),
                al_sym("nursery-end"),
                sexp(al_sym("+"), al_sym("mem"), al_sym("target"))
              ),
              sexp(al_sym("tc-store"), al_sym("nursery-size"), al_sym("target")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122992})),
                int64_t{0},
                sexp(al_sym("or"), al_sym("cap"), int64_t{4611686018427387904LL})
              ),
              sexp(al_sym("set!"), al_sym("ns"), al_sym("mem")),
              sexp(al_sym("set!"), al_sym("ne"), sexp(al_sym("+"), al_sym("mem"), al_sym("target")))
            )
          )
        )
      )
    )
  ));
}

/// Pooled transient arena-nursery return expression for `rt_acr_gc_run`: restores the in-slot slab nursery `cns`,
/// decrements `acr_nur_grown`, resets `TC+122992`, and returns the emptied slab to `rt_acr_old_free`.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_acr_return_arena_form() {
  return sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym("=="), al_sym("want_sz"), int64_t{-1}),
      sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
      sexp(al_sym("=="), al_sym("alt_s"), int64_t{0}),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122904})),
          int64_t{0}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_enabled")),
          int64_t{0}
        ),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("act"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("stk"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("act"), int64_t{0}),
            int64_t{0},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{40}
            )
          )
        ),
        sexp(
          al_sym("base_nsz"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nursery_bytes")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("stk"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("nsz"), al_sym("base_nsz"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cns"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  al_sym("stk"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{48}
                  )
                ),
                int64_t{3456}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("ns"), al_sym("cns")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("old_ns"), al_sym("i64"), al_sym("ns")),
                sexp(al_sym("old_nsz"), al_sym("i64"), al_sym("nsz")),
                sexp(
                  al_sym("pol"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nursery_max")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_grown")),
                int64_t{0},
                sexp(al_sym("-"), int64_t{0}, al_sym("old_nsz"))
              ),
              sexp(al_sym("tc-store"), al_sym("nursery-start"), al_sym("cns")),
              sexp(
                al_sym("tc-store"),
                al_sym("nursery-end"),
                sexp(al_sym("+"), al_sym("cns"), al_sym("base_nsz"))
              ),
              sexp(al_sym("tc-store"), al_sym("nursery-size"), al_sym("base_nsz")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122992})),
                int64_t{0},
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("pol"), int64_t{0}),
                  sexp(al_sym("-"), int64_t{0}, al_sym("pol")),
                  al_sym("pol")
                )
              ),
              sexp(al_sym("set!"), al_sym("ns"), al_sym("cns")),
              sexp(al_sym("set!"), al_sym("ne"), sexp(al_sym("+"), al_sym("cns"), al_sym("base_nsz"))),
              sexp(al_sym("set!"), al_sym("nsz"), al_sym("base_nsz")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u>="), al_sym("old_nsz"), int64_t{65536}),
                  sexp(al_sym("u<="), al_sym("old_nsz"), int64_t{2097152}),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("and"), al_sym("old_nsz"), sexp(al_sym("-"), al_sym("old_nsz"), int64_t{1})),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_old_free",
                  al_sym("old_ns"),
                  al_sym("old_nsz"),
                  al_sym("old_nsz")
                ),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("old_ns"), al_sym("old_nsz"))
              )
            )
          )
        )
      )
    )
  );
}

/// Preamble statements of `rt_gc_run` body: consume the pending major-GC request, clear any ACR medium-alloc hint
/// (growing an empty nursery in O(1) without allocating old-gen, or borrowing/returning a pooled transient arena
/// nursery under budget pressure), drop a stale ring spare, re-check escalation triggers, bump gc-bytes-alloc, and
/// lazily initialize the 2-gen old-gen on the first GC.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_gc_run_preamble_stmts(auto acr_pool_p) {
  return al_append(al_append([&]() -> AlVal {
    if (al_truthy(acr_pool_p)) {
      return al_quasiquote(sexp(
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("want_sz"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{123000})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("want_sz"), int64_t{-1}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122992})),
                  int64_t{0},
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122992})),
                      int64_t{0}
                    ),
                    int64_t{1048575}
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("maj_req"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("used_n"), int64_t{0}),
                    sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("remset-count")), int64_t{0})
                  ),
                  sexp(
                    al_sym("progn"),
                    al_unquote(xa_air_rt_w1s_acr_return_arena_form()),
                    sexp(al_sym("hp-set"), al_sym("ns")),
                    sexp(al_sym("hl-set"), al_sym("ne")),
                    sexp(al_sym("call-void"), "rt_w1s_sync_arenas", al_sym("tc"), al_sym("ns")),
                    sexp(al_sym("ret"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("want_sz"), int64_t{0}),
                sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                sexp(al_sym("=="), al_sym("maj_req"), int64_t{0}),
                sexp(al_sym("=="), al_sym("used_n"), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("remset-count")), int64_t{0}),
                sexp(al_sym("=="), al_sym("alt_s"), int64_t{0}),
                sexp(al_sym("u>="), al_sym("nsz"), int64_t{16384}),
                sexp(al_sym("u>="), al_sym("want_sz"), sexp(al_sym("shr"), al_sym("nsz"), int64_t{1})),
                sexp(al_sym("u<="), al_sym("want_sz"), int64_t{131072})
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("gw"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym(">"), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                        sexp(al_sym("u>="), al_sym("want_sz"), int64_t{16384})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u<="), al_sym("want_sz"), int64_t{49152}),
                        int64_t{24576},
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("u<="), al_sym("want_sz"), int64_t{98304}),
                          int64_t{49152},
                          al_sym("want_sz")
                        )
                      ),
                      al_sym("want_sz")
                    )
                  ),
                  sexp(
                    al_sym("tgt"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<="), al_sym("want_sz"), int64_t{49152}),
                      int64_t{65536},
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u<="), al_sym("want_sz"), int64_t{98304}),
                        int64_t{131072},
                        int64_t{262144}
                      )
                    )
                  ),
                  sexp(
                    al_sym("storm"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym(">"), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                        sexp(
                          al_sym(">"),
                          sexp(
                            al_sym("*"),
                            sexp(
                              al_sym("load-acq"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors")),
                              int64_t{0}
                            ),
                            al_sym("tgt")
                          ),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_budget")),
                            int64_t{0}
                          )
                        )
                      ),
                      int64_t{1},
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("next"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("storm"), int64_t{0}),
                      int64_t{0},
                      sexp(
                        al_sym("call"),
                        "rt_acr_nursery_grow",
                        al_sym("ns"),
                        al_sym("nsz"),
                        al_sym("gw"),
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("next"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("nne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end")))),
                    sexp(
                      al_sym("tc-store"),
                      al_sym("gc-minor-cnt"),
                      sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")), int64_t{1})
                    ),
                    sexp(al_sym("hp-set"), al_sym("next")),
                    sexp(al_sym("hl-set"), al_sym("nne")),
                    sexp(al_sym("call-void"), "rt_w1s_sync_arenas", al_sym("tc"), al_sym("next")),
                    sexp(al_sym("ret"))
                  ),
                  sexp(
                    al_sym("progn"),
                    al_unquote(xa_air_rt_w1s_acr_borrow_arena_form(al_sym("want_sz"))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("ns"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122992})),
                        int64_t{0},
                        al_sym("nsz")
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u>"), sexp(al_sym("tc-load"), al_sym("nursery-size")), al_sym("nsz")),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("tc-store"),
                            al_sym("gc-minor-cnt"),
                            sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")), int64_t{1})
                          ),
                          sexp(al_sym("hp-set"), al_sym("ns")),
                          sexp(al_sym("hl-set"), al_sym("ne")),
                          sexp(al_sym("call-void"), "rt_w1s_sync_arenas", al_sym("tc"), al_sym("ns"))
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122992})),
                          int64_t{0},
                          al_sym("nsz")
                        )
                      )
                    ),
                    sexp(al_sym("ret"))
                  )
                )
              )
            )
          )
        )
      ));
    } else {
      return nullptr;
    }
  }(), sexp(
    sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{0}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("alt_s"), int64_t{1}), int64_t{0}),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("os"), int64_t{0}),
          sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1s_ring_ok", al_sym("ns")), int64_t{0})
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_w1s_ring_leave", al_sym("os"), al_sym("oe")),
        sexp(al_sym("set!"), al_sym("alt_s"), int64_t{0}),
        sexp(al_sym("set!"), al_sym("alt_e"), int64_t{0})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("maj_req"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648})),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sb_bytes"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69704})),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("sb_cnt"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69712})),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("old_live"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("ob"), al_sym("os"))
                  ),
                  sexp(al_sym("-"), al_sym("ob"), al_sym("os")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("half_old"),
                al_sym("i64"),
                sexp(al_sym("shr"), al_sym("old_live"), int64_t{1})
              ),
              sexp(
                al_sym("t0"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("nsz"), int64_t{16777216}),
                  al_sym("nsz"),
                  int64_t{16777216}
                )
              ),
              sexp(
                al_sym("sb_thresh"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("half_old"), al_sym("t0")),
                  al_sym("half_old"),
                  al_sym("t0")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>="), al_sym("sb_bytes"), al_sym("sb_thresh")),
                sexp(al_sym("u>="), al_sym("sb_cnt"), int64_t{128})
              ),
              sexp(al_sym("set!"), al_sym("maj_req"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ftab"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("maj_req"), int64_t{0}),
              sexp(al_sym("!="), al_sym("ftab"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("flen"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ftab")),
                    int64_t{8}
                  )
                ),
                sexp(
                  al_sym("fhd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ftab")),
                    int64_t{24}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("flen"), int64_t{64}),
                    sexp(
                      al_sym(">="),
                      al_sym("flen"),
                      sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("fhd"), int64_t{32}), int64_t{1})
                    )
                  ),
                  sexp(
                    al_sym(">="),
                    sexp(al_sym("and"), al_sym("fhd"), int64_t{4294967295LL}),
                    int64_t{64}
                  )
                ),
                sexp(al_sym("set!"), al_sym("maj_req"), int64_t{1})
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("tc-store"),
      al_sym("gc-bytes-alloc"),
      sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("gc-bytes-alloc")), al_sym("used_n"))
    )
  )), al_list(xa_air_rt_w1s_rt_gc_run_init_old_stmt(acr_pool_p)));
}

/// Path A of `rt_gc_run`: empty-nursery fallback when both `os == 0` and `ns == 0`; maps a fresh nursery (recycling an eligible `alt` region) and publishes it as the new to-space.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_gc_run_path_a_form() {
  return sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym("=="), al_sym("os"), int64_t{0}),
      sexp(al_sym("=="), al_sym("ns"), int64_t{0})
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("to_s"), al_sym("i64"), al_sym("alt_s")),
        sexp(al_sym("to_e"), al_sym("i64"), al_sym("alt_e"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("to_s"), int64_t{0}),
          sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("to_e"), al_sym("to_s")), al_sym("nsz"))
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("tc-store"), al_sym("old-alt-start"), int64_t{0}),
          sexp(al_sym("tc-store"), al_sym("old-alt-end"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("to_s"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("to_e"), al_sym("to_s"))
            ),
            sexp(
              al_sym("sys-void"),
              al_sym("munmap"),
              al_sym("to_s"),
              sexp(al_sym("-"), al_sym("to_e"), al_sym("to_s"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("mmap"),
                  int64_t{0},
                  al_sym("nsz"),
                  int64_t{3},
                  int64_t{34},
                  int64_t{-1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_gc_oom"),
                sexp(al_sym("ret"))
              )
            ),
            sexp(al_sym("set!"), al_sym("to_s"), al_sym("m")),
            sexp(al_sym("set!"), al_sym("to_e"), sexp(al_sym("+"), al_sym("m"), al_sym("nsz")))
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("to_slot"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{56}))),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("to_slot")),
          int64_t{0},
          al_sym("to_s")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("new_hp"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("to_slot")),
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("tc-store"), al_sym("nursery-start"), al_sym("to_s")),
          sexp(al_sym("tc-store"), al_sym("nursery-end"), al_sym("to_e")),
          sexp(
            al_sym("tc-store"),
            al_sym("nursery-size"),
            sexp(al_sym("-"), al_sym("to_e"), al_sym("to_s"))
          ),
          sexp(al_sym("tc-store"), al_sym("old-alt-start"), al_sym("ns")),
          sexp(al_sym("tc-store"), al_sym("old-alt-end"), al_sym("ne")),
          sexp(al_sym("tc-store"), al_sym("old-bump"), int64_t{0}),
          sexp(al_sym("tc-store"), al_sym("remset-count"), int64_t{0}),
          sexp(
            al_sym("tc-store"),
            al_sym("gc-minor-cnt"),
            sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")), int64_t{1})
          ),
          sexp(
            al_sym("tc-store"),
            al_sym("gc-bytes-live"),
            sexp(al_sym("-"), al_sym("new_hp"), al_sym("to_s"))
          ),
          sexp(al_sym("hp-set"), al_sym("new_hp")),
          sexp(al_sym("hl-set"), al_sym("to_e")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{368})),
                int64_t{0},
                al_sym("to_e")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                int64_t{0},
                al_sym("new_hp")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{416})),
                int64_t{0},
                al_sym("new_hp")
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_w1s_sync_arenas", al_sym("tc"), al_sym("new_hp")),
          sexp(al_sym("ret"))
        )
      )
    )
  );
}

/// Path B of `rt_gc_run`: 2-Gen minor GC (when no major request and nursery survivors fit in old-gen); promotes nursery live set into old-gen then publishes the new bump.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_gc_run_path_b_form(auto acr_pool_p) {
  return al_quasiquote(sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym("=="), al_sym("maj_req"), int64_t{0}),
      sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
      sexp(al_sym("!="), al_sym("os"), int64_t{0})
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("b_oe"),
          al_sym("i64"),
          al_unquote([&]() -> AlVal {
            if (al_truthy(acr_pool_p)) {
              return sexp(
                al_sym("call"),
                "rt_acr_old_soft_end",
                al_sym("tc"),
                al_sym("os"),
                al_sym("oe"),
                al_sym("nsz")
              );
            } else {
              return al_sym("oe");
            }
          }())
        ),
        sexp(al_sym("mcap"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_max_heap_cap")),
        sexp(
          al_sym("lim_oe"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
              sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("b_oe"), al_sym("os")), al_sym("mcap"))
            ),
            sexp(al_sym("+"), al_sym("os"), al_sym("mcap")),
            al_sym("b_oe")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("ob"), al_sym("used_n")), al_sym("lim_oe")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("to_slot"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{56})),
            sexp(al_sym("scan_s"), al_sym("i64"), al_sym("ob")),
            sexp(
              al_sym("nsz_cur"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("ne"), al_sym("ns")),
                sexp(al_sym("-"), al_sym("ne"), al_sym("ns")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ob"), al_sym("os")),
            sexp(
              al_sym("call-void"),
              "rt_w1s_thp_hint_heap",
              al_sym("os"),
              sexp(al_sym("-"), al_sym("oe"), al_sym("os"))
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1s_gc_scan_all_roots_minor",
            al_sym("tc"),
            al_sym("ns"),
            al_sym("nsz_cur"),
            al_sym("to_slot")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("new_ob"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1s_gc_scan_minor_loop",
                  al_sym("scan_s"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("to_slot")),
                    int64_t{0}
                  ),
                  al_sym("ns"),
                  al_sym("nsz_cur")
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("to_slot")),
              int64_t{0},
              al_sym("new_ob")
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1s_gc_sweep_syms_2gen",
              al_sym("tc"),
              al_sym("ns"),
              al_sym("ne"),
              int64_t{0},
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1s_fut_weak_sweep",
              al_sym("tc"),
              al_sym("ns"),
              al_sym("ne"),
              al_sym("os"),
              al_sym("oe"),
              int64_t{0}
            ),
            sexp(al_sym("tc-store"), al_sym("remset-count"), int64_t{0}),
            sexp(
              al_sym("tc-store"),
              al_sym("gc-minor-cnt"),
              sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")), int64_t{1})
            ),
            sexp(
              al_sym("tc-store"),
              al_sym("gc-bytes-live"),
              sexp(al_sym("-"), al_sym("new_ob"), al_sym("os"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("alt_s"), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("alt_s"), int64_t{1}), int64_t{0}),
                sexp(al_sym("!="), al_sym("alt_s"), al_sym("os")),
                sexp(al_sym("u>"), al_sym("alt_e"), al_sym("alt_s"))
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s")), al_sym("nsz")),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_w1s_nursery_unmap", al_sym("ns"), al_sym("ne")),
                    sexp(al_sym("set!"), al_sym("ns"), al_sym("alt_s")),
                    sexp(al_sym("set!"), al_sym("ne"), al_sym("alt_e")),
                    sexp(al_sym("tc-store"), al_sym("nursery-start"), al_sym("alt_s")),
                    sexp(al_sym("tc-store"), al_sym("nursery-end"), al_sym("alt_e")),
                    sexp(
                      al_sym("tc-store"),
                      al_sym("nursery-size"),
                      sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s"))
                    )
                  ),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("munmap"),
                    al_sym("alt_s"),
                    sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s"))
                  )
                ),
                sexp(al_sym("tc-store"), al_sym("old-alt-start"), int64_t{0}),
                sexp(al_sym("tc-store"), al_sym("old-alt-end"), int64_t{0})
              )
            ),
            al_unquote_splice(al_if(al_truthy(acr_pool_p), [&]() { return al_list(xa_air_rt_w1s_acr_grow_young(sexp(al_sym("-"), al_sym("new_ob"), al_sym("scan_s")))); }, [&]() { return nullptr; })),
            sexp(
              al_sym("set!"),
              al_sym("ne"),
              sexp(
                al_sym("call"),
                "rt_w1s_nursery_next_end",
                al_sym("ns"),
                al_sym("ne"),
                sexp(al_sym("-"), al_sym("new_ob"), al_sym("scan_s"))
              )
            ),
            sexp(al_sym("tc-store"), al_sym("nursery-end"), al_sym("ne")),
            sexp(al_sym("hp-set"), al_sym("ns")),
            sexp(al_sym("hl-set"), al_sym("ne")),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{368})),
                  int64_t{0},
                  al_sym("ne")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                  int64_t{0},
                  al_sym("ns")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{416})),
                  int64_t{0},
                  al_sym("ns")
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_w1s_sync_arenas", al_sym("tc"), al_sym("ns")),
            sexp(al_sym("ret"))
          )
        )
      )
    )
  ));
}

/// Move an emptied ACR nursery only after all roots and weak objects have been processed; surv-expr names the bytes
/// the collection promoted (a minor one's, 0 after a major one), rt_acr_nursery_grow's evidence of surviving data.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_acr_grow_young(auto surv_expr) {
  return al_quasiquote(sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("want_sz"), int64_t{-1}),
    al_unquote(xa_air_rt_w1s_acr_return_arena_form()),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("req_w"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("want_sz"), int64_t{0}),
            al_sym("want_sz"),
            al_sym("maj_req")
          )
        ),
        sexp(
          al_sym("want"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u>="), al_sym("req_w"), sexp(al_sym("shr"), al_sym("nsz"), int64_t{1})),
              sexp(al_sym("u<="), al_sym("req_w"), int64_t{131072})
            ),
            al_sym("req_w"),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("gw"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
              sexp(al_sym("u>="), al_sym("want"), int64_t{16384})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<="), al_sym("want"), int64_t{49152}),
              int64_t{24576},
              sexp(
                al_sym("if"),
                sexp(al_sym("u<="), al_sym("want"), int64_t{98304}),
                int64_t{49152},
                al_sym("want")
              )
            ),
            al_sym("want")
          )
        ),
        sexp(
          al_sym("tgt"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("want"), int64_t{49152}),
            int64_t{65536},
            sexp(
              al_sym("if"),
              sexp(al_sym("u<="), al_sym("want"), int64_t{98304}),
              int64_t{131072},
              int64_t{262144}
            )
          )
        ),
        sexp(
          al_sym("storm"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
              sexp(al_sym("!="), al_sym("want"), int64_t{0}),
              sexp(
                al_sym(">"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors")),
                    int64_t{0}
                  ),
                  al_sym("tgt")
                ),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_budget")),
                  int64_t{0}
                )
              )
            ),
            int64_t{1},
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("alt_s"), int64_t{0}),
          sexp(al_sym("u>="), al_sym("nsz"), int64_t{16384}),
          sexp(
            al_sym("or"),
            sexp(al_sym("u>="), al_sym("used_n"), sexp(al_sym("shr"), al_sym("nsz"), int64_t{1})),
            sexp(al_sym("!="), al_sym("want"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("next"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("storm"), int64_t{0}),
                int64_t{0},
                sexp(
                  al_sym("call"),
                  "rt_acr_nursery_grow",
                  al_sym("ns"),
                  al_sym("nsz"),
                  al_sym("gw"),
                  al_unquote(surv_expr)
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("next"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("ns"), al_sym("next")),
              sexp(al_sym("set!"), al_sym("ne"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("want_sz"), int64_t{0}),
              sexp(
                al_sym("progn"),
                al_unquote(xa_air_rt_w1s_acr_borrow_arena_form(al_sym("want_sz"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("nursery-size")), al_sym("nsz")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122992})),
                    int64_t{0},
                    al_sym("nsz")
                  )
                )
              )
            )
          )
        )
      )
    )
  ));
}

/// Path C to-space allocation statement: stock calls sys mmap verbatim; ACR rounds <= 2 MiB to a power-of-2 bucket (also clamping any non-power-of-2 doubling overshoot when need <= 2 MiB) and draws from rt_acr_old_alloc.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_gc_run_path_c_alloc(auto acr_pool_p) {
  if (al_truthy(acr_pool_p)) {
    return sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("new_old"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u<="), al_sym("need"), int64_t{2097152}),
            sexp(al_sym("u>"), al_sym("new_sz"), int64_t{2097152})
          ),
          sexp(al_sym("set!"), al_sym("new_sz"), int64_t{2097152})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("new_sz"), int64_t{65536}),
          sexp(al_sym("set!"), al_sym("new_sz"), int64_t{65536}),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("new_sz"), int64_t{131072}),
            sexp(al_sym("set!"), al_sym("new_sz"), int64_t{131072}),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<="), al_sym("new_sz"), int64_t{262144}),
              sexp(al_sym("set!"), al_sym("new_sz"), int64_t{262144}),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<="), al_sym("new_sz"), int64_t{524288}),
                sexp(al_sym("set!"), al_sym("new_sz"), int64_t{524288}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<="), al_sym("new_sz"), int64_t{1048576}),
                  sexp(al_sym("set!"), al_sym("new_sz"), int64_t{1048576}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<="), al_sym("new_sz"), int64_t{2097152}),
                    sexp(al_sym("set!"), al_sym("new_sz"), int64_t{2097152})
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("new_old"),
          sexp(al_sym("call"), "rt_acr_old_alloc", al_sym("new_sz"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("new_old"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("new_old"), int64_t{-4096})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("min_sz"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("need0"), int64_t{16383}), int64_t{-16384}),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("need0"), int64_t{4095}), int64_t{-4096})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("min_sz"), al_sym("new_sz")),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("new_sz"), al_sym("min_sz")),
                sexp(
                  al_sym("set!"),
                  al_sym("new_old"),
                  sexp(
                    al_sym("sys"),
                    al_sym("mmap"),
                    int64_t{0},
                    al_sym("new_sz"),
                    int64_t{3},
                    int64_t{34},
                    int64_t{-1},
                    int64_t{0}
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("new_old"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("new_old"), int64_t{-4096})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_gc_oom"),
            sexp(al_sym("ret"))
          )
        )
      )
    );
  } else {
    return sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("new_old"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("set!"),
          al_sym("new_old"),
          sexp(
            al_sym("sys"),
            al_sym("mmap"),
            int64_t{0},
            al_sym("new_sz"),
            int64_t{3},
            int64_t{34},
            int64_t{-1},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("new_old"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("new_old"), int64_t{-4096})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("min_sz"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("need0"), int64_t{16383}), int64_t{-16384}),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("need0"), int64_t{4095}), int64_t{-4096})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("min_sz"), al_sym("new_sz")),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("new_sz"), al_sym("min_sz")),
                sexp(
                  al_sym("set!"),
                  al_sym("new_old"),
                  sexp(
                    al_sym("sys"),
                    al_sym("mmap"),
                    int64_t{0},
                    al_sym("new_sz"),
                    int64_t{3},
                    int64_t{34},
                    int64_t{-1},
                    int64_t{0}
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("new_old"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("new_old"), int64_t{-4096})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_gc_oom"),
            sexp(al_sym("ret"))
          )
        )
      )
    );
  }
}

/// Path C of `rt_gc_run`: 2-gen major GC head (sizing, ring-region bookkeeping, to-space allocation); delegates the actual root-scan/copy/finalize sequence to `xa-air-rt-w1s-rt-gc-run-path-c-inner`.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_gc_run_path_c_form(auto acr_pool_p) {
  return al_cons(al_sym("let*"), al_cons(sexp(
    sexp(
      al_sym("old_used"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("ob"), al_sym("os")),
        sexp(al_sym("-"), al_sym("ob"), al_sym("os")),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("extra_need"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("maj_req"), int64_t{1}),
        al_sym("maj_req"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("need0"),
      al_sym("i64"),
      sexp(
        al_sym("+"),
        sexp(
          al_sym("+"),
          sexp(al_sym("+"), al_sym("old_used"), al_sym("used_n")),
          al_sym("extra_need")
        ),
        int64_t{4096}
      )
    ),
    sexp(
      al_sym("room"),
      al_sym("i64"),
      sexp(al_sym("call"), "rt_w1s_req_room", al_sym("extra_need"))
    ),
    sexp(
      al_sym("need"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("room"), al_sym("need0")),
        al_sym("room"),
        al_sym("need0")
      )
    ),
    sexp(al_sym("semi0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("semi-size"))),
    sexp(
      al_sym("new_sz0"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<"), sexp(al_sym("+"), al_sym("semi0"), al_sym("nsz")), int64_t{65536}),
        int64_t{65536},
        sexp(al_sym("+"), al_sym("semi0"), al_sym("nsz"))
      )
    ),
    sexp(
      al_sym("new_sz"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("new_sz0"), int64_t{4294967296LL}),
        int64_t{4294967296LL},
        al_sym("new_sz0")
      )
    ),
    sexp(
      al_sym("ring_keep"),
      al_sym("i64"),
      sexp(al_sym("and"), al_sym("alt_s"), int64_t{1})
    ),
    sexp(al_sym("ring_use"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("ring_sz"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("new_old"), al_sym("i64"), int64_t{0})
  ), al_append([&]() -> AlVal {
    if (al_truthy(acr_pool_p)) {
      return sexp(
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("new_sz"), int64_t{65536}),
          sexp(al_sym("set!"), al_sym("new_sz"), int64_t{65536}),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("new_sz"), int64_t{131072}),
            sexp(al_sym("set!"), al_sym("new_sz"), int64_t{131072}),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<="), al_sym("new_sz"), int64_t{262144}),
              sexp(al_sym("set!"), al_sym("new_sz"), int64_t{262144}),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<="), al_sym("new_sz"), int64_t{524288}),
                sexp(al_sym("set!"), al_sym("new_sz"), int64_t{524288}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<="), al_sym("new_sz"), int64_t{1048576}),
                  sexp(al_sym("set!"), al_sym("new_sz"), int64_t{1048576}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<="), al_sym("new_sz"), int64_t{2097152}),
                    sexp(al_sym("set!"), al_sym("new_sz"), int64_t{2097152})
                  )
                )
              )
            )
          )
        )
      );
    } else {
      return nullptr;
    }
  }(), al_list(
    sexp(
      al_sym("while"),
      sexp(al_sym("u<"), al_sym("new_sz"), al_sym("need")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("new_sz"), int64_t{4294967296LL}),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("need"), int64_t{8589934592LL}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_gc_oom"),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ns_need"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("need"), int64_t{16383}), int64_t{-16384}),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("need"), int64_t{4095}), int64_t{-4096})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("new_sz"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("ns_need"), int64_t{8589934592LL}),
                int64_t{8589934592LL},
                al_sym("ns_need")
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("dbl"), al_sym("i64"), sexp(al_sym("shl"), al_sym("new_sz"), int64_t{1}))),
          sexp(
            al_sym("set!"),
            al_sym("new_sz"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("dbl"), int64_t{4294967296LL}),
              int64_t{4294967296LL},
              al_sym("dbl")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("ring_keep"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cur_rsz"),
            al_sym("i64"),
            sexp(al_sym("-"), al_sym("alt_e"), sexp(al_sym("and"), al_sym("alt_s"), int64_t{-2}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("new_sz"), al_sym("cur_rsz")),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("new_old"),
              sexp(al_sym("and"), al_sym("alt_s"), int64_t{-2})
            ),
            sexp(al_sym("set!"), al_sym("ring_use"), int64_t{1}),
            sexp(al_sym("set!"), al_sym("ring_sz"), al_sym("cur_rsz"))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_ring_leave", al_sym("os"), al_sym("oe")),
            sexp(al_sym("set!"), al_sym("ring_keep"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("alt_s"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("alt_e"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), al_sym("new_old"), int64_t{0}),
        sexp(al_sym("=="), al_sym("alt_s"), int64_t{0}),
        sexp(al_sym("!="), sexp(al_sym("call"), "rt_w1s_ring_ok", al_sym("ns")), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rcap"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_ring_cap"))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("rcap"), int64_t{0}),
            sexp(al_sym("u<="), al_sym("new_sz"), al_sym("rcap"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rm"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("mmap"),
                  int64_t{0},
                  al_sym("rcap"),
                  int64_t{3},
                  int64_t{16418},
                  int64_t{-1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("rm"), int64_t{0}),
                sexp(al_sym("u<="), al_sym("rm"), int64_t{-4096})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("new_old"), al_sym("rm")),
                sexp(al_sym("set!"), al_sym("ring_use"), int64_t{1}),
                sexp(al_sym("set!"), al_sym("ring_sz"), al_sym("rcap"))
              )
            )
          )
        )
      )
    ),
    xa_air_rt_w1s_rt_gc_run_path_c_alloc(acr_pool_p),
    sexp(al_sym("call-void"), "rt_w1s_thp_hint_heap", al_sym("new_old"), al_sym("new_sz")),
    al_list(al_sym("progn"), xa_air_rt_w1s_rt_gc_run_path_c_inner(acr_pool_p))
  ))));
}

/// Path C old-space release statement: stock unmaps os directly; ACR checks the VMA-split flag at TC+184 and recycles unsplit slabs via rt_acr_old_free.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_gc_run_path_c_free_os(auto acr_pool_p) {
  if (al_truthy(acr_pool_p)) {
    return sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ring_keep"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("os_split"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{184})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("os_split"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{184})),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("os"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("os_split"), int64_t{0}),
            sexp(
              al_sym("sys-void"),
              al_sym("munmap"),
              al_sym("os"),
              sexp(al_sym("-"), al_sym("oe"), al_sym("os"))
            ),
            sexp(
              al_sym("call-void"),
              "rt_acr_old_free",
              al_sym("os"),
              sexp(al_sym("-"), al_sym("oe"), al_sym("os")),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("ob"), al_sym("os")),
                sexp(al_sym("-"), al_sym("ob"), al_sym("os")),
                sexp(al_sym("-"), al_sym("oe"), al_sym("os"))
              )
            )
          )
        )
      )
    );
  } else {
    return sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("os"), int64_t{0}),
        sexp(al_sym("u>"), al_sym("oe"), al_sym("os")),
        sexp(al_sym("=="), al_sym("ring_keep"), int64_t{0})
      ),
      sexp(
        al_sym("sys-void"),
        al_sym("munmap"),
        al_sym("os"),
        sexp(al_sym("-"), al_sym("oe"), al_sym("os"))
      )
    );
  }
}

/// Path C plain to-space trim statement: stock trims all plain old-gens; ACR leaves pooled <= 2 MiB power-of-2 slabs untrimmed so they recycle intact (rt_acr_old_soft_end then bounds what minor collections promote into one).
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_gc_run_path_c_trim(auto acr_pool_p) {
  if (al_truthy(acr_pool_p)) {
    return sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("u>"), al_sym("new_sz"), int64_t{2097152}),
        sexp(al_sym("u<"), al_sym("new_sz"), int64_t{65536}),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), al_sym("new_sz"), sexp(al_sym("-"), al_sym("new_sz"), int64_t{1})),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1s_old_trim",
        al_sym("new_old"),
        al_sym("new_sz"),
        sexp(al_sym("-"), al_sym("final_to"), al_sym("new_old")),
        al_sym("extra_need"),
        al_sym("ysz")
      )
    );
  } else {
    return sexp(
      al_sym("call-void"),
      "rt_w1s_old_trim",
      al_sym("new_old"),
      al_sym("new_sz"),
      sexp(al_sym("-"), al_sym("final_to"), al_sym("new_old")),
      al_sym("extra_need"),
      al_sym("ysz")
    );
  }
}

/// Path C inner body of `rt_gc_run`: scans roots, drives the major copy loop, sweeps syms/weaks/sbin, retunes old-gen, and either plain-trims or ring-rolls the to-space.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_gc_run_path_c_inner(auto acr_pool_p) {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("tmp_slot"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
      sexp(al_sym("to_slot"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("tmp_slot"))),
      sexp(
        al_sym("nsz_cur"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("ne"), al_sym("ns"))
          ),
          sexp(al_sym("-"), al_sym("ne"), al_sym("ns")),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("osz_cur"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("os"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
          ),
          sexp(al_sym("-"), al_sym("oe"), al_sym("os")),
          int64_t{0}
        )
      )
    ),
    sexp(al_sym("store"), al_sym("i64"), al_sym("tmp_slot"), int64_t{0}, al_sym("new_old")),
    sexp(
      al_sym("call-void"),
      "rt_w1s_gc_scan_all_roots",
      al_sym("tc"),
      al_sym("ns"),
      al_sym("ne"),
      al_sym("os"),
      al_sym("oe"),
      al_sym("to_slot"),
      int64_t{1},
      int64_t{0}
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("to_p0"),
          al_sym("i64"),
          al_unquote([&]() -> AlVal {
            if (al_truthy(acr_pool_p)) {
              return sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("to_slot")),
                int64_t{0}
              );
            } else {
              return sexp(al_sym("load"), al_sym("i64"), al_sym("tmp_slot"), int64_t{0});
            }
          }())
        ),
        sexp(
          al_sym("final_to"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648})),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("call"),
              "rt_w1s_gc_scan_major_loop",
              al_sym("new_old"),
              al_sym("to_p0"),
              al_sym("ns"),
              al_sym("nsz_cur"),
              al_sym("os"),
              al_sym("osz_cur")
            ),
            sexp(
              al_sym("call"),
              "rt_w1s_gc_scan_major_loop_sbin",
              al_sym("new_old"),
              al_sym("to_p0"),
              al_sym("ns"),
              al_sym("nsz_cur"),
              al_sym("os"),
              al_sym("osz_cur")
            )
          )
        )
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1s_gc_sweep_syms_2gen",
        al_sym("tc"),
        al_sym("ns"),
        al_sym("ne"),
        al_sym("os"),
        al_sym("oe"),
        int64_t{1}
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1s_fut_weak_sweep",
        al_sym("tc"),
        al_sym("ns"),
        al_sym("ne"),
        al_sym("os"),
        al_sym("oe"),
        int64_t{1}
      ),
      sexp(al_sym("call-void"), "rt_w1s_sbin_sweep", al_sym("tc")),
      al_unquote(xa_air_rt_w1s_rt_gc_run_path_c_free_os(acr_pool_p)),
      sexp(al_sym("tc-store"), al_sym("old-start"), al_sym("new_old")),
      sexp(
        al_sym("tc-store"),
        al_sym("old-end"),
        sexp(al_sym("+"), al_sym("new_old"), al_sym("new_sz"))
      ),
      sexp(al_sym("tc-store"), al_sym("old-bump"), al_sym("final_to")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("live_o"),
            al_sym("i64"),
            sexp(al_sym("-"), al_sym("final_to"), al_sym("new_old"))
          ),
          sexp(al_sym("s_need"), al_sym("i64"), sexp(al_sym("shl"), al_sym("live_o"), int64_t{1})),
          sexp(
            al_sym("s_cur0"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("nsz"), int64_t{65536}),
              int64_t{65536},
              al_sym("nsz")
            )
          ),
          sexp(
            al_sym("s_cur"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("s_cur0"), int64_t{2147483648LL}),
              int64_t{2147483648LL},
              al_sym("s_cur0")
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u<="), al_sym("s_cur"), al_sym("s_need")),
            sexp(al_sym("u<"), al_sym("s_cur"), int64_t{2147483648LL})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("sd"), al_sym("i64"), sexp(al_sym("shl"), al_sym("s_cur"), int64_t{1}))),
            sexp(
              al_sym("set!"),
              al_sym("s_cur"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("sd"), int64_t{2147483648LL}),
                int64_t{2147483648LL},
                al_sym("sd")
              )
            )
          )
        ),
        sexp(al_sym("tc-store"), al_sym("semi-size"), al_sym("s_cur")),
        sexp(al_sym("tc-store"), al_sym("gc-bytes-live"), al_sym("live_o"))
      ),
      sexp(al_sym("tc-store"), al_sym("remset-count"), int64_t{0}),
      sexp(
        al_sym("tc-store"),
        al_sym("gc-major-cnt"),
        sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("gc-major-cnt")), int64_t{1})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("alt_s"), int64_t{0}),
          sexp(al_sym("=="), al_sym("ring_keep"), int64_t{0}),
          sexp(al_sym("!="), al_sym("alt_s"), al_sym("os")),
          sexp(al_sym("u>"), al_sym("alt_e"), al_sym("alt_s"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
            sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s")), al_sym("nsz"))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_nursery_unmap", al_sym("ns"), al_sym("ne")),
            sexp(al_sym("set!"), al_sym("ns"), al_sym("alt_s")),
            sexp(al_sym("set!"), al_sym("ne"), al_sym("alt_e")),
            sexp(al_sym("tc-store"), al_sym("nursery-start"), al_sym("alt_s")),
            sexp(al_sym("tc-store"), al_sym("nursery-end"), al_sym("alt_e")),
            sexp(
              al_sym("tc-store"),
              al_sym("nursery-size"),
              sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s"))
            )
          ),
          sexp(
            al_sym("sys-void"),
            al_sym("munmap"),
            al_sym("alt_s"),
            sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s"))
          )
        )
      ),
      sexp(al_sym("tc-store"), al_sym("old-alt-start"), int64_t{0}),
      sexp(al_sym("tc-store"), al_sym("old-alt-end"), int64_t{0}),
      al_unquote_splice([&]() -> AlVal {
        if (al_truthy(acr_pool_p)) {
          return al_list(
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("pol"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nursery_max")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("bfl"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122992})),
                        int64_t{0}
                      ),
                      int64_t{4611686018427387904LL}
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122992})),
                  int64_t{0},
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("pol"), int64_t{0}),
                      sexp(al_sym("-"), int64_t{0}, al_sym("pol")),
                      al_sym("pol")
                    ),
                    al_sym("bfl")
                  )
                )
              )
            ),
            xa_air_rt_w1s_acr_grow_young(int64_t{0})
          );
        } else {
          return nullptr;
        }
      }()),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("set!"),
            al_sym("ne"),
            sexp(al_sym("call"), "rt_w1s_nursery_soft_end", al_sym("ns"), al_sym("ne"))
          ),
          sexp(al_sym("tc-store"), al_sym("nursery-end"), al_sym("ne")),
          sexp(al_sym("hp-set"), al_sym("ns")),
          sexp(al_sym("hl-set"), al_sym("ne")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{368})),
                int64_t{0},
                al_sym("ne")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                int64_t{0},
                al_sym("ns")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{416})),
                int64_t{0},
                al_sym("ns")
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_w1s_sync_arenas", al_sym("tc"), al_sym("ns"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ysz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
              sexp(al_sym("-"), al_sym("ne"), al_sym("ns")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ring_use"), int64_t{0}),
          al_unquote(xa_air_rt_w1s_rt_gc_run_path_c_trim(acr_pool_p)),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("tc-store"),
              al_sym("old-end"),
              sexp(
                al_sym("+"),
                al_sym("new_old"),
                sexp(
                  al_sym("call"),
                  "rt_w1s_old_keep",
                  al_sym("new_sz"),
                  sexp(al_sym("-"), al_sym("final_to"), al_sym("new_old")),
                  al_sym("extra_need"),
                  al_sym("ysz")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("ring_keep"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("tc-store"),
                  al_sym("old-alt-start"),
                  sexp(al_sym("or"), al_sym("os"), int64_t{1})
                ),
                sexp(
                  al_sym("tc-store"),
                  al_sym("old-alt-end"),
                  sexp(al_sym("+"), al_sym("os"), al_sym("ring_sz"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rm2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sys"),
                      al_sym("mmap"),
                      int64_t{0},
                      al_sym("ring_sz"),
                      int64_t{3},
                      int64_t{16418},
                      int64_t{-1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">"), al_sym("rm2"), int64_t{0}),
                    sexp(al_sym("u<="), al_sym("rm2"), int64_t{-4096})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("tc-store"),
                      al_sym("old-alt-start"),
                      sexp(al_sym("or"), al_sym("rm2"), int64_t{1})
                    ),
                    sexp(
                      al_sym("tc-store"),
                      al_sym("old-alt-end"),
                      sexp(al_sym("+"), al_sym("rm2"), al_sym("ring_sz"))
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("oe0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end"))),
                      sexp(
                        al_sym("te"),
                        al_sym("i64"),
                        sexp(
                          al_sym("+"),
                          al_sym("new_old"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("+"), sexp(al_sym("-"), al_sym("oe0"), al_sym("new_old")), int64_t{16383}),
                              int64_t{-16384}
                            ),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("+"), sexp(al_sym("-"), al_sym("oe0"), al_sym("new_old")), int64_t{4095}),
                              int64_t{-4096}
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("u<"),
                        al_sym("te"),
                        sexp(al_sym("+"), al_sym("new_old"), al_sym("ring_sz"))
                      ),
                      sexp(
                        al_sym("sys-void"),
                        al_sym("munmap"),
                        al_sym("te"),
                        sexp(al_sym("-"), sexp(al_sym("+"), al_sym("new_old"), al_sym("ring_sz")), al_sym("te"))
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
          sexp(sexp(al_sym("mcap"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_max_heap_cap"))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
              sexp(
                al_sym("u>"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), al_sym("final_to"), al_sym("new_old")),
                  al_sym("extra_need")
                ),
                al_sym("mcap")
              )
            ),
            sexp(al_sym("call-void"), "rt_gc_oom")
          )
        )
      )
    )
  ));
}

/// Build either stock `rt_gc_run` (acr-pool-p = nil, exact original form) or ACR's pooled `rt_acr_gc_run` (acr-pool-p = t).
[[nodiscard]] AlVal xa_air_rt_w1s_rt_gc_run_form_for(auto acr_pool_p) {
  return al_append(al_append(al_list(
    al_sym("routine"),
    (al_truthy(acr_pool_p) ? "rt_acr_gc_run" : "rt_gc_run"),
    nullptr,
    al_sym("->"),
    nullptr
  ), xa_air_rt_w1s_rt_gc_run_piece_1()), xa_air_rt_w1s_rt_gc_run_piece_2(acr_pool_p));
}

/// Rebuilds the oversized stock `rt_gc_run` routine form from its inline head and 2 same-shard body pieces; the result is `equal` to the original.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_gc_run_form() {
  return xa_air_rt_w1s_rt_gc_run_form_for(nullptr);
}

/// Piece 1 of the oversized `rt_w1s_parse_lisp_core` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-w1s-parse-lisp-core-form.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_w1s_parse_lisp_core_piece_1() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{7}),
        int64_t{2}
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_str"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    )
  );
}

/// Piece 2 of the oversized `rt_w1s_parse_lisp_core` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-w1s-parse-lisp-core-form; constructs the top-level `(let ...)` with same-shard sub-helpers for the dispatch/while/close/atom branches so each `def-` stays <= 140 LOC.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_w1s_parse_lisp_core_piece_2() {
  return al_list(
    al_list(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("slen"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{2})
            ),
            int64_t{8}
          )
        ),
        sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
        sexp(
          al_sym("is_sb"),
          al_sym("b1"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
        )
      ),
      sexp(
        al_sym("if"),
        al_sym("is_sb"),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("slim"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{504})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("slim"), int64_t{0}),
              sexp(al_sym("u<="), sexp(al_sym("fp-get")), al_sym("slim"))
            ),
            sexp(al_sym("call-void"), "rt_sb_stack_err")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("f"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
                    int64_t{0}
                  ),
                  sexp(al_sym("+"), al_sym("slen"), int64_t{1})
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
              int64_t{0},
              al_sym("f")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("f"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_sandbox_fuel_err")
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69752})),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_w1s_pl_cache_syms", al_sym("tc"))
      ),
      xa_air_rt_w1s_rt_w1s_parse_lisp_core_main_form()
    )
  );
}

/// Inner `(let* ...)` body of `rt_w1s_parse_lisp_core`: binds every scanner state variable, skips a shebang on line 0, drives the main scanner `while`, and tail-returns the reversed accumulator.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_w1s_parse_lisp_core_main_form() {
  return al_list(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("has_cache"),
        al_sym("b1"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69752})),
            int64_t{0}
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("sym_q"),
        al_sym("val"),
        sexp(
          al_sym("if"),
          al_sym("has_cache"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69752})),
            int64_t{0}
          ),
          sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_quote"))
        )
      ),
      sexp(
        al_sym("sym_qq"),
        al_sym("val"),
        sexp(
          al_sym("if"),
          al_sym("has_cache"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69760})),
            int64_t{0}
          ),
          sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_qq"))
        )
      ),
      sexp(
        al_sym("sym_unq"),
        al_sym("val"),
        sexp(
          al_sym("if"),
          al_sym("has_cache"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69768})),
            int64_t{0}
          ),
          sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_unq"))
        )
      ),
      sexp(
        al_sym("sym_unqs"),
        al_sym("val"),
        sexp(
          al_sym("if"),
          al_sym("has_cache"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69776})),
            int64_t{0}
          ),
          sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_unqs"))
        )
      ),
      sexp(
        al_sym("sym_dot"),
        al_sym("val"),
        sexp(
          al_sym("if"),
          al_sym("has_cache"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69784})),
            int64_t{0}
          ),
          sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_dot"))
        )
      ),
      sexp(
        al_sym("sym_veclit"),
        al_sym("val"),
        sexp(
          al_sym("if"),
          al_sym("has_cache"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69792})),
            int64_t{0}
          ),
          sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_veclit"))
        )
      ),
      sexp(
        al_sym("delim_p"),
        al_sym("i64"),
        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1s_pl_delim"))
      ),
      sexp(
        al_sym("kbuf_i"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{4096}))
      ),
      sexp(al_sym("kstk_ovf"), al_sym("val"), sexp(nullptr)),
      sexp(al_sym("depth"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("cur_k"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("stk"), al_sym("val"), sexp(nullptr)),
      sexp(al_sym("cur_items"), al_sym("val"), sexp(nullptr)),
      sexp(al_sym("qstk"), al_sym("val"), sexp(nullptr)),
      sexp(al_sym("cur_q"), al_sym("val"), sexp(nullptr)),
      sexp(al_sym("idx"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym(">="), al_sym("slen"), int64_t{2}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sb_p"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{2}),
              int64_t{16}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("sb_p")), int64_t{0})
              ),
              int64_t{35}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("sb_p")), int64_t{1})
              ),
              int64_t{33}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("idx"), int64_t{2}),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("idx"), al_sym("slen")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ch"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("sb_p")),
                        al_sym("idx")
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("idx"), int64_t{1})),
                sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ch"), int64_t{10}), sexp(al_sym("break")))
              )
            )
          )
        )
      )
    ),
    al_list(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("idx"), al_sym("slen")),
      sexp(al_sym("if"), al_sym("is_sb"), sexp(al_sym("call-void"), "rt_w1s_sb_tick")),
      xa_air_rt_w1s_rt_w1s_parse_lisp_core_scan_body()
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("!="), al_sym("depth"), int64_t{0}),
        sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("cur_q")), int64_t{7})
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_w1s_pl_err", sexp(al_sym("data"), "rt_d_w1s_pl_uncl")),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(al_sym("tailcall"), "rt_fbip_reverse", al_sym("cur_items"))
  );
}

/// One scan iteration of `rt_w1s_parse_lisp_core`: skips whitespace, dispatches line comment, prefix quote, open list/vec, then delegates the close-paren / string / atom parse/attach-item work to further same-shard sub-helpers.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_w1s_parse_lisp_core_scan_body() {
  return al_list(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("base_p"),
        al_sym("i64"),
        sexp(
          al_sym("+"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{2}),
          int64_t{16}
        )
      )
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("idx"), al_sym("slen")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("wc"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("base_p")),
                al_sym("idx")
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("delim_p")),
                al_sym("wc")
              )
            ),
            int64_t{2}
          ),
          sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("idx"), int64_t{1})),
          sexp(al_sym("break"))
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym(">="), al_sym("idx"), al_sym("slen")),
      sexp(al_sym("break"))
    ),
    al_list(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("c"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("base_p")),
              al_sym("idx")
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("c"), int64_t{59}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nl"),
              al_sym("i64"),
              sexp(
                al_sym("sar"),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_find_byte_short",
                    sexp(al_sym("i64->ptr"), al_sym("base_p")),
                    sexp(al_sym("+"), al_sym("idx"), int64_t{1}),
                    al_sym("slen"),
                    int64_t{10}
                  )
                ),
                int64_t{3}
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("idx"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("nl"), int64_t{0}),
              al_sym("slen"),
              sexp(al_sym("+"), al_sym("nl"), int64_t{1})
            )
          ),
          sexp(al_sym("continue"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("c"), int64_t{39}),
          sexp(al_sym("=="), al_sym("c"), int64_t{96}),
          sexp(al_sym("=="), al_sym("c"), int64_t{44})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("qsym"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("c"), int64_t{39}),
                al_sym("sym_q"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("c"), int64_t{96}),
                  al_sym("sym_qq"),
                  al_sym("sym_unq")
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("idx"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("c"), int64_t{44}),
              sexp(al_sym("<"), al_sym("idx"), al_sym("slen")),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("base_p")),
                    al_sym("idx")
                  )
                ),
                int64_t{64}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("qsym"), al_sym("sym_unqs")),
              sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("cur_q"),
            sexp(al_sym("call"), "rt_b_cons", al_sym("qsym"), al_sym("cur_q"))
          ),
          sexp(al_sym("continue"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("is_vec_open"),
            al_sym("b1"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("c"), int64_t{35}),
              sexp(al_sym("<"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}), al_sym("slen")),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("base_p")),
                    sexp(al_sym("+"), al_sym("idx"), int64_t{1})
                  )
                ),
                int64_t{40}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("or"), sexp(al_sym("=="), al_sym("c"), int64_t{40}), al_sym("is_vec_open")),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("idx"),
              sexp(
                al_sym("+"),
                al_sym("idx"),
                sexp(al_sym("if"), al_sym("is_vec_open"), int64_t{2}, int64_t{1})
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("stk"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("cur_items"), al_sym("stk"))
            ),
            sexp(al_sym("set!"), al_sym("cur_items"), sexp(nullptr)),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("depth"), int64_t{512}),
              sexp(
                al_sym("storex"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("kbuf_i")),
                al_sym("depth"),
                int64_t{8},
                int64_t{0},
                al_sym("cur_k")
              ),
              sexp(
                al_sym("set!"),
                al_sym("kstk_ovf"),
                sexp(
                  al_sym("call"),
                  "rt_b_cons",
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("cur_k"), int64_t{3})),
                  al_sym("kstk_ovf")
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("depth"), sexp(al_sym("+"), al_sym("depth"), int64_t{1})),
            sexp(
              al_sym("set!"),
              al_sym("cur_k"),
              sexp(al_sym("if"), al_sym("is_vec_open"), int64_t{2}, int64_t{1})
            ),
            sexp(
              al_sym("set!"),
              al_sym("qstk"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("cur_q"), al_sym("qstk"))
            ),
            sexp(al_sym("set!"), al_sym("cur_q"), sexp(nullptr)),
            sexp(al_sym("continue"))
          )
        )
      ),
      al_list(
        al_sym("let"),
        sexp(
          sexp(al_sym("item"), al_sym("val"), sexp(nullptr)),
          sexp(al_sym("is_dot"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("have_item"), al_sym("i64"), int64_t{0})
        ),
        al_list(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("c"), int64_t{41}),
          xa_air_rt_w1s_rt_w1s_parse_lisp_core_close_paren_body()
        ),
        al_list(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("have_item"), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("c"), int64_t{34}),
              sexp(al_sym("=="), al_sym("c"), int64_t{124})
            )
          ),
          xa_air_rt_w1s_rt_w1s_parse_lisp_core_string_body()
        ),
        al_list(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("have_item"), int64_t{0}),
          xa_air_rt_w1s_rt_w1s_parse_lisp_core_atom_body()
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("cur_q")), int64_t{7}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("qc"), al_sym("val"), al_sym("cur_q"))),
            sexp(al_sym("set!"), al_sym("is_dot"), int64_t{0}),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("=="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("qc")), int64_t{7}),
                int64_t{1}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("qhead"), al_sym("val"), sexp(al_sym("call"), "rt_b_car", al_sym("qc"))),
                  sexp(
                    al_sym("wrap"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_b_cons", al_sym("item"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("item"),
                  sexp(al_sym("call"), "rt_b_cons", al_sym("qhead"), al_sym("wrap"))
                ),
                sexp(al_sym("set!"), al_sym("qc"), sexp(al_sym("call"), "rt_b_cdr", al_sym("qc")))
              )
            ),
            sexp(al_sym("set!"), al_sym("cur_q"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("b8"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("cur_k"), int64_t{4}), int64_t{0}),
                int64_t{8},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("b4"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("is_dot"), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("cur_k"), int64_t{64}), int64_t{0})
                ),
                int64_t{4},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("cur_k"),
            sexp(
              al_sym("or"),
              sexp(al_sym("and"), al_sym("cur_k"), int64_t{67}),
              al_sym("b8"),
              al_sym("b4"),
              int64_t{64}
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("cur_items"),
          sexp(al_sym("call"), "rt_b_cons", al_sym("item"), al_sym("cur_items"))
        )
      )
    )
  );
}

/// Close-paren (`)`) handler body of the parse-lisp scanner: pops one list frame, validates dangling quote state, reverses the accumulated items, and materialises vectors / dotted / proper lists before marking have_item.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_w1s_parse_lisp_core_close_paren_body() {
  return sexp(
    al_sym("progn"),
    sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("idx"), int64_t{1})),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("depth"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("call-void"),
          "rt_w1s_pl_err_suffix",
          al_sym("src"),
          al_sym("idx"),
          al_sym("slen"),
          sexp(al_sym("data"), "rt_d_w1s_pl_unexp")
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("cur_q")), int64_t{7}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("call-void"),
          "rt_w1s_pl_err_suffix",
          al_sym("src"),
          al_sym("idx"),
          al_sym("slen"),
          sexp(al_sym("data"), "rt_d_w1s_pl_dang")
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("fl"), al_sym("i64"), al_sym("cur_k")),
        sexp(al_sym("fkind"), al_sym("i64"), sexp(al_sym("and"), al_sym("fl"), int64_t{3})),
        sexp(
          al_sym("dot_penult"),
          al_sym("b1"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{8}), int64_t{0})
        ),
        sexp(al_sym("ritems"), al_sym("val"), al_sym("cur_items"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("stk_p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("stk")), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("cur_items"),
          sexp(al_sym("load"), al_sym("val"), al_sym("stk_p"), int64_t{8})
        ),
        sexp(
          al_sym("set!"),
          al_sym("stk"),
          sexp(al_sym("load"), al_sym("val"), al_sym("stk_p"), int64_t{16})
        )
      ),
      sexp(al_sym("set!"), al_sym("depth"), sexp(al_sym("-"), al_sym("depth"), int64_t{1})),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("depth"), int64_t{512}),
        sexp(
          al_sym("set!"),
          al_sym("cur_k"),
          sexp(
            al_sym("loadx"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("kbuf_i")),
            al_sym("depth"),
            int64_t{8},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("kp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("kstk_ovf")), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("cur_k"),
            sexp(
              al_sym("sar"),
              sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("kp"), int64_t{8})),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("kstk_ovf"),
            sexp(al_sym("load"), al_sym("val"), al_sym("kp"), int64_t{16})
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("qstk_p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("qstk")), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("cur_q"),
          sexp(al_sym("load"), al_sym("val"), al_sym("qstk_p"), int64_t{8})
        ),
        sexp(
          al_sym("set!"),
          al_sym("qstk"),
          sexp(al_sym("load"), al_sym("val"), al_sym("qstk_p"), int64_t{16})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("fkind"), int64_t{2}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            al_sym("dot_penult"),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_w1s_pl_err_suffix",
                al_sym("src"),
                al_sym("idx"),
                al_sym("slen"),
                sexp(al_sym("data"), "rt_d_w1s_pl_vdot")
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("as_val"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rev"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_fbip_reverse", al_sym("ritems"))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("item"),
                sexp(al_sym("call"), "rt_b_cons", al_sym("sym_veclit"), al_sym("rev"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("vcnt"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("vc"), al_sym("val"), al_sym("ritems"))
              ),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("vc")), int64_t{7}),
                  int64_t{1}
                ),
                sexp(al_sym("set!"), al_sym("vcnt"), sexp(al_sym("+"), al_sym("vcnt"), int64_t{1})),
                sexp(
                  al_sym("set!"),
                  al_sym("vc"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("vc")), int64_t{1})
                    ),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("totb"),
                    al_sym("i64"),
                    sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("vcnt"), int64_t{8}))
                  ),
                  sexp(al_sym("vp"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
                  sexp(al_sym("vi"), al_sym("i64"), sexp(al_sym("-"), al_sym("vcnt"), int64_t{1})),
                  sexp(al_sym("vr"), al_sym("val"), al_sym("ritems"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("vp")),
                  int64_t{0},
                  sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{104})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("vp")),
                  int64_t{8},
                  al_sym("vcnt")
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym(">="), al_sym("vi"), int64_t{0}),
                  sexp(
                    al_sym("storex"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("vp"), int64_t{16})),
                    al_sym("vi"),
                    int64_t{8},
                    int64_t{0},
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("vr")), int64_t{1})
                      ),
                      int64_t{8}
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("vr"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("vr")), int64_t{1})
                      ),
                      int64_t{16}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("vi"), sexp(al_sym("-"), al_sym("vi"), int64_t{1}))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("item"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("vp"), int64_t{5}))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            al_sym("dot_penult"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("ritems")), int64_t{7}),
              int64_t{1}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(al_sym("val->i64"), sexp(al_sym("call"), "rt_b_cdr", al_sym("ritems"))),
                int64_t{7}
              ),
              int64_t{1}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(al_sym("val->i64"), sexp(al_sym("call"), "rt_b_cddr", al_sym("ritems"))),
                int64_t{7}
              ),
              int64_t{1}
            ),
            sexp(
              al_sym("=="),
              sexp(al_sym("val->i64"), sexp(al_sym("call"), "rt_b_cadr", al_sym("ritems"))),
              sexp(al_sym("val->i64"), al_sym("sym_dot"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("acc"), al_sym("val"), sexp(al_sym("call"), "rt_b_car", al_sym("ritems"))),
              sexp(al_sym("rc"), al_sym("val"), sexp(al_sym("call"), "rt_b_cddr", al_sym("ritems")))
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("=="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("rc")), int64_t{7}),
                int64_t{1}
              ),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("call"),
                  "rt_b_cons",
                  sexp(al_sym("call"), "rt_b_car", al_sym("rc")),
                  al_sym("acc")
                )
              ),
              sexp(al_sym("set!"), al_sym("rc"), sexp(al_sym("call"), "rt_b_cdr", al_sym("rc")))
            ),
            sexp(al_sym("set!"), al_sym("item"), al_sym("acc"))
          ),
          sexp(
            al_sym("set!"),
            al_sym("item"),
            sexp(al_sym("call"), "rt_fbip_reverse", al_sym("ritems"))
          )
        )
      ),
      sexp(al_sym("set!"), al_sym("have_item"), int64_t{1})
    )
  );
}

/// String / `|symbol|` handler body of the parse-lisp scanner: scans the terminator (escape aware), interns the token (zero-alloc short-bar fast path) or decodes a copy / unescape, and marks have_item.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_w1s_parse_lisp_core_string_body() {
  return sexp(
    al_sym("let"),
    sexp(
      sexp(al_sym("term"), al_sym("i64"), al_sym("c")),
      sexp(al_sym("has_esc"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("beg"), al_sym("i64"), sexp(al_sym("+"), al_sym("idx"), int64_t{1})),
      sexp(al_sym("j"), al_sym("i64"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}))
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("j"), al_sym("slen")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ch"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("base_p")),
                al_sym("j")
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ch"), al_sym("term")),
          sexp(al_sym("break"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ch"), int64_t{92}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("has_esc"), int64_t{1}),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{2}))
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym(">="), al_sym("j"), al_sym("slen")),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("term"), int64_t{34}),
          sexp(al_sym("call-void"), "rt_w1s_pl_err", sexp(al_sym("data"), "rt_d_w1s_pl_ustr")),
          sexp(al_sym("call-void"), "rt_w1s_pl_err", sexp(al_sym("data"), "rt_d_w1s_pl_ubar"))
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("j"), int64_t{1})),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), al_sym("term"), int64_t{124}),
        sexp(al_sym("=="), al_sym("has_esc"), int64_t{0}),
        sexp(al_sym("<="), sexp(al_sym("-"), al_sym("j"), al_sym("beg")), int64_t{512})
      ),
      sexp(
        al_sym("set!"),
        al_sym("item"),
        sexp(
          al_sym("call"),
          "rt_intern_buf_ptr",
          sexp(al_sym("+"), al_sym("base_p"), al_sym("beg")),
          sexp(al_sym("-"), al_sym("j"), al_sym("beg"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sv"),
            al_sym("val"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("has_esc"), int64_t{0}),
              sexp(
                al_sym("call"),
                "rt_b_substring",
                al_sym("src"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("beg"), int64_t{3})),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("j"), int64_t{3}))
              ),
              sexp(al_sym("call"), "rt_w1s_pl_unesc", al_sym("src"), al_sym("beg"), al_sym("j"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("term"), int64_t{34}),
          sexp(al_sym("set!"), al_sym("item"), al_sym("sv")),
          sexp(
            al_sym("set!"),
            al_sym("item"),
            sexp(al_sym("call"), "rt_b_string_to_symbol", al_sym("sv"))
          )
        )
      )
    ),
    sexp(al_sym("set!"), al_sym("have_item"), int64_t{1})
  );
}

/// Atom handler body of the parse-lisp scanner: scans the token to the next delimiter and classifies it as `t` / `nil` / `.` / integer / BigInt / f64 / symbol before marking have_item.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_w1s_parse_lisp_core_atom_body() {
  return sexp(
    al_sym("let"),
    sexp(
      sexp(al_sym("beg"), al_sym("i64"), al_sym("idx")),
      sexp(al_sym("j"), al_sym("i64"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}))
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("j"), al_sym("slen")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ch"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("base_p")),
                al_sym("j")
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("delim_p")),
                al_sym("ch")
              )
            ),
            int64_t{0}
          ),
          sexp(al_sym("break"))
        ),
        sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
      )
    ),
    sexp(al_sym("set!"), al_sym("idx"), al_sym("j")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("alen"), al_sym("i64"), sexp(al_sym("-"), al_sym("j"), al_sym("beg"))),
        sexp(al_sym("ap"), al_sym("i64"), sexp(al_sym("+"), al_sym("base_p"), al_sym("beg"))),
        sexp(al_sym("c0"), al_sym("i64"), al_sym("c"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("alen"), int64_t{1}),
          sexp(al_sym("=="), sexp(al_sym("or"), al_sym("c0"), int64_t{32}), int64_t{116})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("item"), sexp(al_sym("true"))),
          sexp(al_sym("set!"), al_sym("have_item"), int64_t{1})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("have_item"), int64_t{0}),
          sexp(al_sym("=="), al_sym("alen"), int64_t{3}),
          sexp(al_sym("=="), sexp(al_sym("or"), al_sym("c0"), int64_t{32}), int64_t{110}),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("ap")), int64_t{1})
              ),
              int64_t{32}
            ),
            int64_t{105}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("ap")), int64_t{2})
              ),
              int64_t{32}
            ),
            int64_t{108}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("item"), sexp(nullptr)),
          sexp(al_sym("set!"), al_sym("have_item"), int64_t{1})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("have_item"), int64_t{0}),
          sexp(al_sym("=="), al_sym("alen"), int64_t{1}),
          sexp(al_sym("=="), al_sym("c0"), int64_t{46})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("item"), al_sym("sym_dot")),
          sexp(al_sym("set!"), al_sym("is_dot"), int64_t{1}),
          sexp(al_sym("set!"), al_sym("have_item"), int64_t{1})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("have_item"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("ni"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("neg"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("is_int"), al_sym("i64"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("c0"), int64_t{45}),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("alen"), int64_t{1}),
              sexp(al_sym("set!"), al_sym("is_int"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("neg"), int64_t{1}),
                sexp(al_sym("set!"), al_sym("ni"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("is_int"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("acc"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("ni"), al_sym("alen")),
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
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("ap")), al_sym("ni"))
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
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("is_int"), int64_t{0}),
                      sexp(al_sym("break"))
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(al_sym("+"), sexp(al_sym("*"), al_sym("acc"), int64_t{10}), al_sym("d"))
                  ),
                  sexp(al_sym("set!"), al_sym("ni"), sexp(al_sym("+"), al_sym("ni"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("is_int"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), al_sym("alen"), int64_t{18}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("acc"), sexp(al_sym("-"), int64_t{0}, al_sym("acc")))
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("item"),
                      sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("acc"), int64_t{3}))
                    ),
                    sexp(al_sym("set!"), al_sym("have_item"), int64_t{1})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("sub"),
                        al_sym("val"),
                        sexp(
                          al_sym("call"),
                          "rt_b_substring",
                          al_sym("src"),
                          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("beg"), int64_t{3})),
                          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("j"), int64_t{3}))
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("item"),
                      sexp(al_sym("call"), "rt_b_string_to_number", al_sym("sub"))
                    ),
                    sexp(al_sym("set!"), al_sym("have_item"), int64_t{1})
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("have_item"), int64_t{0}),
              sexp(
                al_sym("or"),
                sexp(al_sym("u<="), sexp(al_sym("-"), al_sym("c0"), int64_t{48}), int64_t{9}),
                sexp(al_sym("=="), al_sym("c0"), int64_t{45}),
                sexp(al_sym("=="), al_sym("c0"), int64_t{43}),
                sexp(al_sym("=="), al_sym("c0"), int64_t{46})
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_w1s_pl_is_fl", al_sym("ap"), al_sym("alen")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sub"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_b_substring",
                    al_sym("src"),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("beg"), int64_t{3})),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("j"), int64_t{3}))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("item"), sexp(al_sym("call-rt"), "rt_b_f64", al_sym("sub"))),
              sexp(al_sym("set!"), al_sym("have_item"), int64_t{1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("have_item"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("alen"), int64_t{512}),
                sexp(
                  al_sym("set!"),
                  al_sym("item"),
                  sexp(al_sym("call"), "rt_intern_buf_ptr", al_sym("ap"), al_sym("alen"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("sub"),
                      al_sym("val"),
                      sexp(
                        al_sym("call"),
                        "rt_b_substring",
                        al_sym("src"),
                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("beg"), int64_t{3})),
                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("j"), int64_t{3}))
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("item"),
                    sexp(al_sym("call"), "rt_b_string_to_symbol", al_sym("sub"))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("have_item"), int64_t{1})
            )
          )
        )
      )
    )
  );
}

/// Rebuilds the oversized `rt_w1s_parse_lisp_core` routine form from its inline head and 2 same-shard body pieces; the result is `equal` to the original.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_w1s_parse_lisp_core_form() {
  return al_append(al_append(sexp(
    al_sym("routine"),
    "rt_w1s_parse_lisp_core",
    sexp(sexp(al_sym("src"), al_sym("val")), sexp(al_sym("as_val"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("val"))
  ), xa_air_rt_w1s_rt_w1s_parse_lisp_core_piece_1()), xa_air_rt_w1s_rt_w1s_parse_lisp_core_piece_2());
}

/// Part 1 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: call-free sbin major scanner + static-quoted driver and rt_w1s_gc_scan_obj_2gen.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_01() {
  return al_cons(xa_air_rt_w1s_gc_wrap_major_fast(
    "rt_w1s_gc_scan_major_sbin_fast",
    xa_air_rt_w1s_gc_major_sbin_generic(),
    xa_air_rt_w1s_gc_major_sbin_pair()
  ), sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_scan_major_loop_sbin",
      sexp(
        sexp(al_sym("scan_s"), al_sym("i64")),
        sexp(al_sym("to_p_in"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("osz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("scan"), al_sym("i64"), al_sym("scan_s")),
          sexp(al_sym("to_p"), al_sym("i64"), al_sym("to_p_in")),
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(al_sym("scan_i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("tmp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("tab"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tab"), int64_t{0}),
              sexp(
                al_sym("tailcall"),
                "rt_w1s_gc_scan_major_loop",
                al_sym("scan"),
                al_sym("to_p"),
                al_sym("ns"),
                al_sym("nsz"),
                al_sym("os"),
                al_sym("osz")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("len"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{8})
                ),
                sexp(
                  al_sym("ep"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tab"), int64_t{16}))
                )
              ),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("<"), al_sym("scan_i"), al_sym("len")),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i64"),
                        al_sym("ep"),
                        al_sym("scan_i"),
                        int64_t{8},
                        int64_t{0}
                      ),
                      int64_t{1}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("set!"), al_sym("scan_i"), sexp(al_sym("+"), al_sym("scan_i"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("scan_i"), al_sym("len")),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1s_gc_scan_major_loop",
                  al_sym("scan"),
                  al_sym("to_p"),
                  al_sym("ns"),
                  al_sym("nsz"),
                  al_sym("os"),
                  al_sym("osz")
                )
              )
            )
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("tp"), al_sym("i64")), sexp(al_sym("pause"), al_sym("i64"))),
            sexp(
              al_sym("call"),
              "rt_w1s_gc_scan_major_sbin_fast",
              al_sym("scan"),
              al_sym("to_p"),
              al_sym("ns"),
              al_sym("nsz"),
              al_sym("os"),
              al_sym("osz")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("pause"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("tp"))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tmp"), int64_t{0}, al_sym("tp")),
            sexp(
              al_sym("set!"),
              al_sym("scan"),
              sexp(
                al_sym("call"),
                "rt_w1s_gc_scan_obj_2gen",
                al_sym("pause"),
                al_sym("ns"),
                sexp(al_sym("+"), al_sym("ns"), al_sym("nsz")),
                al_sym("os"),
                sexp(al_sym("+"), al_sym("os"), al_sym("osz")),
                sexp(al_sym("ptr->i64"), al_sym("tmp")),
                int64_t{1}
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("to_p"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("tmp"), int64_t{0})
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("to_p"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_scan_obj_2gen",
      sexp(
        sexp(al_sym("p"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("ne"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("oe"), al_sym("i64")),
        sexp(al_sym("to_slot"), al_sym("i64")),
        sexp(al_sym("is_maj"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("hdr"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
          ),
          sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248})),
          sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{8}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_w1s_gc_scan_range_2gen",
              sexp(al_sym("+"), al_sym("p"), int64_t{8}),
              sexp(al_sym("+"), al_sym("p"), int64_t{24}),
              al_sym("ns"),
              al_sym("ne"),
              al_sym("os"),
              al_sym("oe"),
              al_sym("to_slot"),
              al_sym("is_maj")
            ),
            sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("p"), int64_t{24}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{24}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{40}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{64}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{152}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{176}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{200})
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1s_gc_scan_range_2gen",
              sexp(al_sym("+"), al_sym("p"), int64_t{8}),
              sexp(al_sym("+"), al_sym("p"), int64_t{16}),
              al_sym("ns"),
              al_sym("ne"),
              al_sym("os"),
              al_sym("oe"),
              al_sym("to_slot"),
              al_sym("is_maj")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{32}),
              sexp(
                al_sym("call-void"),
                "rt_w1s_gc_scan_range_2gen",
                sexp(al_sym("+"), al_sym("p"), int64_t{32}),
                sexp(al_sym("+"), al_sym("p"), al_sym("totb")),
                al_sym("ns"),
                al_sym("ne"),
                al_sym("os"),
                al_sym("oe"),
                al_sym("to_slot"),
                al_sym("is_maj")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("n"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{8})),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1s_gc_scan_range_2gen",
                    sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                    sexp(
                      al_sym("+"),
                      al_sym("p"),
                      sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("n"), int64_t{8}))
                    ),
                    al_sym("ns"),
                    al_sym("ne"),
                    al_sym("os"),
                    al_sym("oe"),
                    al_sym("to_slot"),
                    al_sym("is_maj")
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1s_gc_scan_range_2gen",
                    sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                    sexp(al_sym("+"), al_sym("p"), int64_t{24}),
                    al_sym("ns"),
                    al_sym("ne"),
                    al_sym("os"),
                    al_sym("oe"),
                    al_sym("to_slot"),
                    al_sym("is_maj")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sub"), int64_t{232}),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1s_gc_scan_range_2gen",
                      sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                      sexp(al_sym("+"), al_sym("p"), al_sym("totb")),
                      al_sym("ns"),
                      al_sym("ne"),
                      al_sym("os"),
                      al_sym("oe"),
                      al_sym("to_slot"),
                      al_sym("is_maj")
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("p"), al_sym("totb")))
      )
    )
  ));
}

/// Part 2a of the xa-air-rt-w1s-gc-arena-routines-b bundle: static-quoted rt_w1s_gc_copy_nursery and rt_w1s_gc_scan_range_minor (>= 128 cells).
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_02a() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_copy_nursery",
      sexp(
        sexp(al_sym("obj"), al_sym("i64")),
        sexp(al_sym("tg"), al_sym("i64")),
        sexp(al_sym("to_slot"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("obj"))),
          sexp(
            al_sym("hdr"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{1}), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("or"), sexp(al_sym("-"), al_sym("hdr"), int64_t{1}), al_sym("tg"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8})),
            sexp(
              al_sym("dst"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("to_slot")),
                int64_t{0}
              )
            ),
            sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dst")))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("to_slot")),
            int64_t{0},
            sexp(al_sym("+"), al_sym("dst"), al_sym("totb"))
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("hdr")),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("totb"), int64_t{56}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("-"), al_sym("totb"), int64_t{32}))),
              sexp(
                al_sym("while"),
                sexp(al_sym(">"), al_sym("off"), int64_t{8}),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("dp"),
                  al_sym("off"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("op"),
                    al_sym("off")
                  )
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("dp"),
                  sexp(al_sym("+"), al_sym("off"), int64_t{16}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("op"),
                    sexp(al_sym("+"), al_sym("off"), int64_t{16})
                  )
                ),
                sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("-"), al_sym("off"), int64_t{32}))
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("dp"),
                int64_t{8},
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("op"),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("dp"),
                int64_t{24},
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("op"),
                  int64_t{24}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("totb"), int64_t{24}),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("dp"),
                int64_t{8},
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("op"),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("totb"), int64_t{32}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("dp"),
                    int64_t{8},
                    sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dp"),
                    int64_t{16},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("op"),
                      int64_t{16}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("totb"), int64_t{40}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      int64_t{8},
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("op"),
                        int64_t{8}
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      int64_t{24},
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("op"),
                        int64_t{24}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("totb"), int64_t{48}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("dp"),
                        int64_t{8},
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("op"),
                          int64_t{8}
                        )
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("dp"),
                        int64_t{24},
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("op"),
                          int64_t{24}
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("dp"),
                        int64_t{40},
                        sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{40})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("totb"), int64_t{16}),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("dp"),
                        int64_t{8},
                        sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("op"),
            int64_t{0},
            sexp(al_sym("or"), al_sym("dst"), int64_t{1})
          ),
          sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("dst"), al_sym("tg")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_scan_range_minor",
      sexp(
        sexp(al_sym("s_i"), al_sym("i64")),
        sexp(al_sym("e_i"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64")),
        sexp(al_sym("to_slot"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("i64"), al_sym("s_i")),
          sexp(
            al_sym("tagged_span"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("nsz"), int64_t{7}), int64_t{-8})
          ),
          sexp(
            al_sym("to_p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("to_slot")),
                int64_t{0}
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("cur"), al_sym("e_i")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ov"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("ov"), al_sym("ns")), al_sym("tagged_span")),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("ov"), int64_t{7}))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("tg"), int64_t{1}), int64_t{6}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("op"),
                        al_sym("ptr"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("and"), al_sym("ov"), int64_t{-8}))
                      ),
                      sexp(
                        al_sym("chdr"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("chdr"), int64_t{6152}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("chdr"), int64_t{1}), int64_t{0}),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{0},
                          sexp(al_sym("or"), sexp(al_sym("-"), al_sym("chdr"), int64_t{1}), al_sym("tg"))
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("store"), al_sym("i64"), al_sym("to_p"), int64_t{0}, al_sym("chdr")),
                          sexp(
                            al_sym("let"),
                            sexp(sexp(al_sym("ctot"), al_sym("i64"), sexp(al_sym("shr"), al_sym("chdr"), int64_t{8}))),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("u>="), al_sym("ctot"), int64_t{56}),
                              sexp(
                                al_sym("let"),
                                sexp(sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("-"), al_sym("ctot"), int64_t{32}))),
                                sexp(
                                  al_sym("while"),
                                  sexp(al_sym(">"), al_sym("off"), int64_t{8}),
                                  sexp(
                                    al_sym("vstore"),
                                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                    al_sym("to_p"),
                                    al_sym("off"),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("op"),
                                      al_sym("off")
                                    )
                                  ),
                                  sexp(
                                    al_sym("vstore"),
                                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                    al_sym("to_p"),
                                    sexp(al_sym("+"), al_sym("off"), int64_t{16}),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("op"),
                                      sexp(al_sym("+"), al_sym("off"), int64_t{16})
                                    )
                                  ),
                                  sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("-"), al_sym("off"), int64_t{32}))
                                ),
                                sexp(
                                  al_sym("vstore"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("to_p"),
                                  int64_t{8},
                                  sexp(
                                    al_sym("vload"),
                                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                    al_sym("op"),
                                    int64_t{8}
                                  )
                                ),
                                sexp(
                                  al_sym("vstore"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("to_p"),
                                  int64_t{24},
                                  sexp(
                                    al_sym("vload"),
                                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                    al_sym("op"),
                                    int64_t{24}
                                  )
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("=="), al_sym("ctot"), int64_t{24}),
                                sexp(
                                  al_sym("vstore"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("to_p"),
                                  int64_t{8},
                                  sexp(
                                    al_sym("vload"),
                                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                    al_sym("op"),
                                    int64_t{8}
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("=="), al_sym("ctot"), int64_t{32}),
                                  sexp(
                                    al_sym("progn"),
                                    sexp(
                                      al_sym("store"),
                                      al_sym("i64"),
                                      al_sym("to_p"),
                                      int64_t{8},
                                      sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                                    ),
                                    sexp(
                                      al_sym("vstore"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("to_p"),
                                      int64_t{16},
                                      sexp(
                                        al_sym("vload"),
                                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                        al_sym("op"),
                                        int64_t{16}
                                      )
                                    )
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("=="), al_sym("ctot"), int64_t{40}),
                                    sexp(
                                      al_sym("progn"),
                                      sexp(
                                        al_sym("vstore"),
                                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                        al_sym("to_p"),
                                        int64_t{8},
                                        sexp(
                                          al_sym("vload"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                          al_sym("op"),
                                          int64_t{8}
                                        )
                                      ),
                                      sexp(
                                        al_sym("vstore"),
                                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                        al_sym("to_p"),
                                        int64_t{24},
                                        sexp(
                                          al_sym("vload"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                          al_sym("op"),
                                          int64_t{24}
                                        )
                                      )
                                    ),
                                    sexp(
                                      al_sym("if"),
                                      sexp(al_sym("=="), al_sym("ctot"), int64_t{48}),
                                      sexp(
                                        al_sym("progn"),
                                        sexp(
                                          al_sym("vstore"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                          al_sym("to_p"),
                                          int64_t{8},
                                          sexp(
                                            al_sym("vload"),
                                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                            al_sym("op"),
                                            int64_t{8}
                                          )
                                        ),
                                        sexp(
                                          al_sym("vstore"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                          al_sym("to_p"),
                                          int64_t{24},
                                          sexp(
                                            al_sym("vload"),
                                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                            al_sym("op"),
                                            int64_t{24}
                                          )
                                        ),
                                        sexp(
                                          al_sym("store"),
                                          al_sym("i64"),
                                          al_sym("to_p"),
                                          int64_t{40},
                                          sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{40})
                                        )
                                      ),
                                      sexp(
                                        al_sym("if"),
                                        sexp(al_sym("=="), al_sym("ctot"), int64_t{16}),
                                        sexp(
                                          al_sym("store"),
                                          al_sym("i64"),
                                          al_sym("to_p"),
                                          int64_t{8},
                                          sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              al_sym("op"),
                              int64_t{0},
                              sexp(al_sym("or"), sexp(al_sym("ptr->i64"), al_sym("to_p")), int64_t{1})
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("cur")),
                              int64_t{0},
                              sexp(al_sym("or"), sexp(al_sym("ptr->i64"), al_sym("to_p")), al_sym("tg"))
                            ),
                            sexp(
                              al_sym("set!"),
                              al_sym("to_p"),
                              sexp(al_sym("ptr+"), al_sym("to_p"), al_sym("ctot"))
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("np"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("to_p")))),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("to_p"), int64_t{0}, int64_t{6152}),
                        sexp(
                          al_sym("vstore"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("to_p"),
                          int64_t{8},
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("op"),
                            int64_t{8}
                          )
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("op"),
                          int64_t{0},
                          sexp(al_sym("or"), al_sym("np"), int64_t{1})
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{0},
                          sexp(al_sym("or"), al_sym("np"), al_sym("tg"))
                        ),
                        sexp(al_sym("set!"), al_sym("to_p"), sexp(al_sym("ptr+"), al_sym("to_p"), int64_t{24}))
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{8}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("to_slot")),
          int64_t{0},
          sexp(al_sym("ptr->i64"), al_sym("to_p"))
        )
      )
    )
  );
}

/// Part 2b of the xa-air-rt-w1s-gc-arena-routines-b bundle: static-quoted leaf frame-chain and remset minor scanners (>= 128 cells).
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_02b() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_scan_frames_minor",
      sexp(
        sexp(al_sym("start_fp"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64")),
        sexp(al_sym("to_slot"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur_fp"), al_sym("i64"), al_sym("start_fp")),
          sexp(
            al_sym("tagged_span"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("nsz"), int64_t{7}), int64_t{-8})
          ),
          sexp(
            al_sym("to_p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("to_slot")),
                int64_t{0}
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("cur_fp"), int64_t{0}),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur_fp"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nslots"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur_fp"), int64_t{8})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("nslots"), int64_t{0}),
                sexp(al_sym("<"), al_sym("nslots"), int64_t{65536})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("cur"),
                    al_sym("i64"),
                    sexp(
                      al_sym("-"),
                      al_sym("cur_fp"),
                      sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("nslots"), int64_t{1}), int64_t{3})
                    )
                  ),
                  sexp(al_sym("e_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("cur_fp"), int64_t{8}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("u<"), al_sym("cur"), al_sym("e_i")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("ov"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("ov"), al_sym("ns")), al_sym("tagged_span")),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("ov"), int64_t{7}))),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("tg"), int64_t{1}), int64_t{6}),
                          sexp(
                            al_sym("let*"),
                            sexp(
                              sexp(
                                al_sym("op"),
                                al_sym("ptr"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("and"), al_sym("ov"), int64_t{-8}))
                              ),
                              sexp(
                                al_sym("chdr"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0})
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), al_sym("chdr"), int64_t{6152}),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("chdr"), int64_t{1}), int64_t{0}),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                                  int64_t{0},
                                  sexp(al_sym("or"), sexp(al_sym("-"), al_sym("chdr"), int64_t{1}), al_sym("tg"))
                                ),
                                sexp(
                                  al_sym("progn"),
                                  sexp(al_sym("store"), al_sym("i64"), al_sym("to_p"), int64_t{0}, al_sym("chdr")),
                                  sexp(
                                    al_sym("let"),
                                    sexp(sexp(al_sym("ctot"), al_sym("i64"), sexp(al_sym("shr"), al_sym("chdr"), int64_t{8}))),
                                    sexp(
                                      al_sym("if"),
                                      sexp(al_sym("u>="), al_sym("ctot"), int64_t{56}),
                                      sexp(
                                        al_sym("let"),
                                        sexp(sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("-"), al_sym("ctot"), int64_t{32}))),
                                        sexp(
                                          al_sym("while"),
                                          sexp(al_sym(">"), al_sym("off"), int64_t{8}),
                                          sexp(
                                            al_sym("vstore"),
                                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                            al_sym("to_p"),
                                            al_sym("off"),
                                            sexp(
                                              al_sym("vload"),
                                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                              al_sym("op"),
                                              al_sym("off")
                                            )
                                          ),
                                          sexp(
                                            al_sym("vstore"),
                                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                            al_sym("to_p"),
                                            sexp(al_sym("+"), al_sym("off"), int64_t{16}),
                                            sexp(
                                              al_sym("vload"),
                                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                              al_sym("op"),
                                              sexp(al_sym("+"), al_sym("off"), int64_t{16})
                                            )
                                          ),
                                          sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("-"), al_sym("off"), int64_t{32}))
                                        ),
                                        sexp(
                                          al_sym("vstore"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                          al_sym("to_p"),
                                          int64_t{8},
                                          sexp(
                                            al_sym("vload"),
                                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                            al_sym("op"),
                                            int64_t{8}
                                          )
                                        ),
                                        sexp(
                                          al_sym("vstore"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                          al_sym("to_p"),
                                          int64_t{24},
                                          sexp(
                                            al_sym("vload"),
                                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                            al_sym("op"),
                                            int64_t{24}
                                          )
                                        )
                                      ),
                                      sexp(
                                        al_sym("if"),
                                        sexp(al_sym("=="), al_sym("ctot"), int64_t{24}),
                                        sexp(
                                          al_sym("vstore"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                          al_sym("to_p"),
                                          int64_t{8},
                                          sexp(
                                            al_sym("vload"),
                                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                            al_sym("op"),
                                            int64_t{8}
                                          )
                                        ),
                                        sexp(
                                          al_sym("if"),
                                          sexp(al_sym("=="), al_sym("ctot"), int64_t{32}),
                                          sexp(
                                            al_sym("progn"),
                                            sexp(
                                              al_sym("store"),
                                              al_sym("i64"),
                                              al_sym("to_p"),
                                              int64_t{8},
                                              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                                            ),
                                            sexp(
                                              al_sym("vstore"),
                                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                              al_sym("to_p"),
                                              int64_t{16},
                                              sexp(
                                                al_sym("vload"),
                                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                                al_sym("op"),
                                                int64_t{16}
                                              )
                                            )
                                          ),
                                          sexp(
                                            al_sym("if"),
                                            sexp(al_sym("=="), al_sym("ctot"), int64_t{40}),
                                            sexp(
                                              al_sym("progn"),
                                              sexp(
                                                al_sym("vstore"),
                                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                                al_sym("to_p"),
                                                int64_t{8},
                                                sexp(
                                                  al_sym("vload"),
                                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                                  al_sym("op"),
                                                  int64_t{8}
                                                )
                                              ),
                                              sexp(
                                                al_sym("vstore"),
                                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                                al_sym("to_p"),
                                                int64_t{24},
                                                sexp(
                                                  al_sym("vload"),
                                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                                  al_sym("op"),
                                                  int64_t{24}
                                                )
                                              )
                                            ),
                                            sexp(
                                              al_sym("if"),
                                              sexp(al_sym("=="), al_sym("ctot"), int64_t{48}),
                                              sexp(
                                                al_sym("progn"),
                                                sexp(
                                                  al_sym("vstore"),
                                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                                  al_sym("to_p"),
                                                  int64_t{8},
                                                  sexp(
                                                    al_sym("vload"),
                                                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                                    al_sym("op"),
                                                    int64_t{8}
                                                  )
                                                ),
                                                sexp(
                                                  al_sym("vstore"),
                                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                                  al_sym("to_p"),
                                                  int64_t{24},
                                                  sexp(
                                                    al_sym("vload"),
                                                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                                    al_sym("op"),
                                                    int64_t{24}
                                                  )
                                                ),
                                                sexp(
                                                  al_sym("store"),
                                                  al_sym("i64"),
                                                  al_sym("to_p"),
                                                  int64_t{40},
                                                  sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{40})
                                                )
                                              ),
                                              sexp(
                                                al_sym("if"),
                                                sexp(al_sym("=="), al_sym("ctot"), int64_t{16}),
                                                sexp(
                                                  al_sym("store"),
                                                  al_sym("i64"),
                                                  al_sym("to_p"),
                                                  int64_t{8},
                                                  sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                                                )
                                              )
                                            )
                                          )
                                        )
                                      )
                                    ),
                                    sexp(
                                      al_sym("store"),
                                      al_sym("i64"),
                                      al_sym("op"),
                                      int64_t{0},
                                      sexp(al_sym("or"), sexp(al_sym("ptr->i64"), al_sym("to_p")), int64_t{1})
                                    ),
                                    sexp(
                                      al_sym("store"),
                                      al_sym("i64"),
                                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                                      int64_t{0},
                                      sexp(al_sym("or"), sexp(al_sym("ptr->i64"), al_sym("to_p")), al_sym("tg"))
                                    ),
                                    sexp(
                                      al_sym("set!"),
                                      al_sym("to_p"),
                                      sexp(al_sym("ptr+"), al_sym("to_p"), al_sym("ctot"))
                                    )
                                  )
                                )
                              ),
                              sexp(
                                al_sym("let"),
                                sexp(sexp(al_sym("np"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("to_p")))),
                                sexp(al_sym("store"), al_sym("i64"), al_sym("to_p"), int64_t{0}, int64_t{6152}),
                                sexp(
                                  al_sym("vstore"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("to_p"),
                                  int64_t{8},
                                  sexp(
                                    al_sym("vload"),
                                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                    al_sym("op"),
                                    int64_t{8}
                                  )
                                ),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  al_sym("op"),
                                  int64_t{0},
                                  sexp(al_sym("or"), al_sym("np"), int64_t{1})
                                ),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                                  int64_t{0},
                                  sexp(al_sym("or"), al_sym("np"), al_sym("tg"))
                                ),
                                sexp(al_sym("set!"), al_sym("to_p"), sexp(al_sym("ptr+"), al_sym("to_p"), int64_t{24}))
                              )
                            )
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{8}))
                )
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("cur_fp"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur_fp")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("to_slot")),
          int64_t{0},
          sexp(al_sym("ptr->i64"), al_sym("to_p"))
        )
      )
    )
  );
}

/// Part 2 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 4 leaf minor-GC root/remset/copy scanners.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_02() {
  return al_append(xa_air_rt_w1s_gc_arena_routines_b_part_02a(), al_append(xa_air_rt_w1s_gc_arena_routines_b_part_02b(), al_list(xa_air_rt_w1s_gc_scan_remset_minor_form())));
}

/// Part 3 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: oversized `rt_w1s_gc_scan_minor_loop` factored via xa-air-rt-w1s-rt-w1s-gc-scan-minor-loop-form.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_03() {
  return al_list(xa_air_rt_w1s_rt_w1s_gc_scan_minor_loop_form());
}

/// Part 4 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_04() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_scan_obj_minor",
      sexp(
        sexp(al_sym("p"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64")),
        sexp(al_sym("to_slot"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
          sexp(
            al_sym("hdr"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("pp"), int64_t{0})
          ),
          sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248})),
          sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{8}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ov0"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pp"), int64_t{8})
              ),
              sexp(al_sym("tg0"), al_sym("i64"), sexp(al_sym("and"), al_sym("ov0"), int64_t{7}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("tg0"), int64_t{0}),
                sexp(al_sym("!="), al_sym("ov0"), int64_t{7})
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("obj0"), al_sym("i64"), sexp(al_sym("-"), al_sym("ov0"), al_sym("tg0")))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj0"), al_sym("ns")), al_sym("nsz")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("pp"),
                    int64_t{8},
                    sexp(
                      al_sym("call"),
                      "rt_w1s_gc_copy_nursery",
                      al_sym("obj0"),
                      al_sym("tg0"),
                      al_sym("to_slot")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("ov1"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("pp"), int64_t{16})
                ),
                sexp(al_sym("tg1"), al_sym("i64"), sexp(al_sym("and"), al_sym("ov1"), int64_t{7}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("tg1"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("ov1"), int64_t{7})
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("obj1"), al_sym("i64"), sexp(al_sym("-"), al_sym("ov1"), al_sym("tg1")))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj1"), al_sym("ns")), al_sym("nsz")),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("pp"),
                      int64_t{16},
                      sexp(
                        al_sym("call"),
                        "rt_w1s_gc_copy_nursery",
                        al_sym("obj1"),
                        al_sym("tg1"),
                        al_sym("to_slot")
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("p"), int64_t{24}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{24}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{40}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{64}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{152}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{176}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{200})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("ov"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("pp"), int64_t{8})
                ),
                sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("ov"), int64_t{7}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("tg"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("ov"), int64_t{7})
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("ov"), al_sym("tg")))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj"), al_sym("ns")), al_sym("nsz")),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("pp"),
                      int64_t{8},
                      sexp(
                        al_sym("call"),
                        "rt_w1s_gc_copy_nursery",
                        al_sym("obj"),
                        al_sym("tg"),
                        al_sym("to_slot")
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{32}),
              sexp(
                al_sym("call-void"),
                "rt_w1s_gc_scan_range_minor",
                sexp(al_sym("+"), al_sym("p"), int64_t{32}),
                sexp(al_sym("+"), al_sym("p"), al_sym("totb")),
                al_sym("ns"),
                al_sym("nsz"),
                al_sym("to_slot")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("n"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("pp"), int64_t{8})
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1s_gc_scan_range_minor",
                    sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                    sexp(
                      al_sym("+"),
                      al_sym("p"),
                      sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("n"), int64_t{8}))
                    ),
                    al_sym("ns"),
                    al_sym("nsz"),
                    al_sym("to_slot")
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("ov"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("pp"), int64_t{16})
                      ),
                      sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("ov"), int64_t{7}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("tg"), int64_t{0}),
                        sexp(al_sym("!="), al_sym("ov"), int64_t{7})
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("ov"), al_sym("tg")))),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj"), al_sym("ns")), al_sym("nsz")),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            al_sym("pp"),
                            int64_t{16},
                            sexp(
                              al_sym("call"),
                              "rt_w1s_gc_copy_nursery",
                              al_sym("obj"),
                              al_sym("tg"),
                              al_sym("to_slot")
                            )
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sub"), int64_t{232}),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1s_gc_scan_range_minor",
                      sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                      sexp(al_sym("+"), al_sym("p"), al_sym("totb")),
                      al_sym("ns"),
                      al_sym("nsz"),
                      al_sym("to_slot")
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("p"), al_sym("totb")))
      )
    )
  );
}

/// Part 5 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_05() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_scan_all_roots_minor",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64")),
        sexp(al_sym("to_slot"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("call-void"),
        "rt_w1s_gc_scan_frames_minor",
        sexp(al_sym("fp-get")),
        al_sym("ns"),
        al_sym("nsz"),
        al_sym("to_slot")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("seg"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("ffi-saved-fp")))),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("seg"), int64_t{0}),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("seg"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1s_gc_scan_frames_minor",
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("seg")), int64_t{8}),
            al_sym("ns"),
            al_sym("nsz"),
            al_sym("to_slot")
          ),
          sexp(
            al_sym("set!"),
            al_sym("seg"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("seg")), int64_t{0})
          )
        )
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1s_gc_scan_range_minor",
        sexp(al_sym("+"), al_sym("tc"), int64_t{232}),
        sexp(al_sym("+"), al_sym("tc"), int64_t{264}),
        al_sym("ns"),
        al_sym("nsz"),
        al_sym("to_slot")
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1s_gc_scan_range_minor",
        sexp(al_sym("+"), al_sym("tc"), int64_t{65480}),
        sexp(al_sym("+"), al_sym("tc"), int64_t{65488}),
        al_sym("ns"),
        al_sym("nsz"),
        al_sym("to_slot")
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1s_gc_scan_range_minor",
        sexp(al_sym("+"), al_sym("tc"), int64_t{69744}),
        sexp(al_sym("+"), al_sym("tc"), int64_t{69800}),
        al_sym("ns"),
        al_sym("nsz"),
        al_sym("to_slot")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("jrs"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{280})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("jre"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{288})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("jrs2"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{480})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("jre2"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{488})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("jrs"), int64_t{0}),
            sexp(al_sym("u<"), al_sym("jrs"), al_sym("jre"))
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1s_gc_scan_range_minor",
            al_sym("jrs"),
            al_sym("jre"),
            al_sym("ns"),
            al_sym("nsz"),
            al_sym("to_slot")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("jrs2"), int64_t{0}),
            sexp(al_sym("u<"), al_sym("jrs2"), al_sym("jre2"))
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1s_gc_scan_range_minor",
            al_sym("jrs2"),
            al_sym("jre2"),
            al_sym("ns"),
            al_sym("nsz"),
            al_sym("to_slot")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("jnode"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("jnode"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cs"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jnode"), int64_t{33554408})),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("ce"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jnode"), int64_t{33554416})),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u<"), al_sym("cs"), al_sym("ce")),
                  sexp(al_sym("!="), al_sym("cs"), al_sym("jrs")),
                  sexp(al_sym("!="), al_sym("cs"), al_sym("jrs2"))
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1s_gc_scan_range_minor",
                  al_sym("cs"),
                  al_sym("ce"),
                  al_sym("ns"),
                  al_sym("nsz"),
                  al_sym("to_slot")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("jnode"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jnode"), int64_t{33554424})),
                int64_t{0}
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("eargc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("extra-argc")))),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("eargc"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_w1s_gc_scan_range_minor",
            sexp(al_sym("+"), al_sym("tc"), int64_t{512}),
            sexp(
              al_sym("+"),
              al_sym("tc"),
              sexp(al_sym("+"), int64_t{512}, sexp(al_sym("*"), al_sym("eargc"), int64_t{8}))
            ),
            al_sym("ns"),
            al_sym("nsz"),
            al_sym("to_slot")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("sr_s"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_static_roots_start")),
              sexp(al_sym("sr_e"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_static_roots_end")),
              sexp(al_sym("mg_s"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_mut_globals_start")),
              sexp(al_sym("mg_e"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_mut_globals_end"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("sr_s"), al_sym("sr_e")),
              sexp(
                al_sym("call-void"),
                "rt_w1s_gc_scan_range_minor",
                al_sym("sr_s"),
                al_sym("sr_e"),
                al_sym("ns"),
                al_sym("nsz"),
                al_sym("to_slot")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("mg_s"), al_sym("mg_e")),
              sexp(
                al_sym("call-void"),
                "rt_w1s_gc_scan_range_minor",
                al_sym("mg_s"),
                al_sym("mg_e"),
                al_sym("ns"),
                al_sym("nsz"),
                al_sym("to_slot")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_const_frozen")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("cg_s"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_const_globals_start")),
                sexp(al_sym("cg_e"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_const_globals_end"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("cg_s"), al_sym("cg_e")),
                sexp(
                  al_sym("call-void"),
                  "rt_w1s_gc_scan_range_minor",
                  al_sym("cg_s"),
                  al_sym("cg_e"),
                  al_sym("ns"),
                  al_sym("nsz"),
                  al_sym("to_slot")
                )
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("hmask"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73696})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("hmask"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("hi"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("hi"), int64_t{62}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("hmask"), al_sym("hi")), int64_t{1}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("hslot"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("+"), al_sym("tc"), int64_t{72704}),
                        sexp(al_sym("shl"), al_sym("hi"), int64_t{4})
                      )
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1s_gc_scan_range_minor",
                    al_sym("hslot"),
                    sexp(al_sym("+"), al_sym("hslot"), int64_t{8}),
                    al_sym("ns"),
                    al_sym("nsz"),
                    al_sym("to_slot")
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("hi"), sexp(al_sym("+"), al_sym("hi"), int64_t{1}))
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("rcnt"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-count"))),
          sexp(al_sym("rbuf"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-buf"))),
          sexp(al_sym("ri"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("rbuf"), int64_t{0}),
            sexp(al_sym(">"), al_sym("rcnt"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("ri"), al_sym("rcnt")),
            sexp(
              al_sym("set!"),
              al_sym("ri"),
              sexp(
                al_sym("call"),
                "rt_w1s_gc_scan_remset_minor",
                al_sym("rbuf"),
                al_sym("ri"),
                al_sym("rcnt"),
                al_sym("ns"),
                al_sym("nsz"),
                al_sym("to_slot")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("ri"), al_sym("rcnt")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("wob"),
                    al_sym("i64"),
                    sexp(
                      al_sym("-"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("rbuf")),
                        al_sym("ri"),
                        int64_t{8},
                        int64_t{0}
                      ),
                      int64_t{1}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wob")), int64_t{0}),
                      int64_t{1}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("_wnx"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_w1s_gc_scan_obj_minor",
                          al_sym("wob"),
                          al_sym("ns"),
                          al_sym("nsz"),
                          al_sym("to_slot")
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("_wnx"), int64_t{0})
                  )
                ),
                sexp(al_sym("set!"), al_sym("ri"), sexp(al_sym("+"), al_sym("ri"), int64_t{1}))
              )
            )
          )
        )
      )
    )
  );
}

/// Part 6 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 2 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_06() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_sweep_syms_2gen",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("ne"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("oe"), al_sym("i64")),
        sexp(al_sym("is_maj"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("weak-sym-head")), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(al_sym("tc-load"), al_sym("weak-sym-dirty")),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                  int64_t{3},
                  int64_t{1}
                )
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1s_gc_sweep_syms_slow",
        al_sym("tc"),
        al_sym("ns"),
        al_sym("ne"),
        al_sym("os"),
        al_sym("oe"),
        al_sym("is_maj")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_sweep_syms_slow",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("ne"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("oe"), al_sym("i64")),
        sexp(al_sym("is_maj"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("prev_addr"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{104})),
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("weak-sym-head"))),
          sexp(
            al_sym("nsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("ne"), al_sym("ns"))
              ),
              sexp(al_sym("-"), al_sym("ne"), al_sym("ns")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("osz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
              ),
              sexp(al_sym("-"), al_sym("oe"), al_sym("os")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nxt"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{24})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("cur"), al_sym("ns")), al_sym("nsz")),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("cur"), al_sym("os")), al_sym("osz"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("hdr"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{1}), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("moved"), al_sym("i64"), sexp(al_sym("-"), al_sym("hdr"), int64_t{1}))),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("prev_addr")),
                      int64_t{0},
                      al_sym("moved")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("moved"), int64_t{24})),
                      int64_t{0},
                      al_sym("nxt")
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("prev_addr"),
                      sexp(al_sym("+"), al_sym("moved"), int64_t{24})
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("prev_addr")),
                      int64_t{0},
                      al_sym("nxt")
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("wsp"),
                          al_sym("ptr"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_weak_swept"))
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("wsp"),
                        int64_t{0},
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("wsp"), int64_t{0}),
                          int64_t{1}
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("prev_addr"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
            ),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("dirty"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("weak-sym-dirty")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dirty"), int64_t{1}), int64_t{0}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dirty"), int64_t{2}), int64_t{0})
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("bkts"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("bend"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                      sexp(al_sym("+"), al_sym("bkts"), int64_t{131072}),
                      al_sym("bkts")
                    )
                  ),
                  sexp(al_sym("bp"), al_sym("i64"), al_sym("bkts")),
                  sexp(
                    al_sym("any_surv"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_w2p_sym_sweep_table",
                      al_sym("ns"),
                      al_sym("nsz"),
                      al_sym("os"),
                      al_sym("osz"),
                      al_sym("is_maj")
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("u<"), al_sym("bp"), al_sym("bend")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("scur"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("scur"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("pa"), al_sym("i64"), al_sym("bp"))),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("!="), al_sym("scur"), int64_t{0}),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("snxt"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("scur"), int64_t{24})),
                                  int64_t{0}
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("scur"), al_sym("ns")), al_sym("nsz")),
                                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("scur"), al_sym("os")), al_sym("osz"))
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
                                      sexp(al_sym("i64->ptr"), al_sym("scur")),
                                      int64_t{0}
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{1}), int64_t{0}),
                                  sexp(
                                    al_sym("let"),
                                    sexp(sexp(al_sym("moved"), al_sym("i64"), sexp(al_sym("-"), al_sym("hdr"), int64_t{1}))),
                                    sexp(
                                      al_sym("store"),
                                      al_sym("i64"),
                                      sexp(al_sym("i64->ptr"), al_sym("pa")),
                                      int64_t{0},
                                      al_sym("moved")
                                    ),
                                    sexp(
                                      al_sym("store"),
                                      al_sym("i64"),
                                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("moved"), int64_t{24})),
                                      int64_t{0},
                                      al_sym("snxt")
                                    ),
                                    sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("+"), al_sym("moved"), int64_t{24})),
                                    sexp(al_sym("set!"), al_sym("any_surv"), int64_t{1})
                                  ),
                                  sexp(
                                    al_sym("progn"),
                                    sexp(
                                      al_sym("store"),
                                      al_sym("i64"),
                                      sexp(al_sym("i64->ptr"), al_sym("pa")),
                                      int64_t{0},
                                      al_sym("snxt")
                                    ),
                                    sexp(
                                      al_sym("let"),
                                      sexp(
                                        sexp(
                                          al_sym("wsp"),
                                          al_sym("ptr"),
                                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_weak_swept"))
                                        )
                                      ),
                                      sexp(
                                        al_sym("store"),
                                        al_sym("i64"),
                                        al_sym("wsp"),
                                        int64_t{0},
                                        sexp(
                                          al_sym("+"),
                                          sexp(al_sym("load"), al_sym("i64"), al_sym("wsp"), int64_t{0}),
                                          int64_t{1}
                                        )
                                      )
                                    )
                                  )
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("+"), al_sym("scur"), int64_t{24}))
                            ),
                            sexp(al_sym("set!"), al_sym("scur"), al_sym("snxt"))
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("bp"), sexp(al_sym("+"), al_sym("bp"), int64_t{8}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                  sexp(
                    al_sym("tc-store"),
                    al_sym("weak-sym-dirty"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("any_surv"), int64_t{0}),
                      int64_t{2},
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("old-start")), int64_t{0}),
                    sexp(
                      al_sym("tc-store"),
                      al_sym("weak-sym-dirty"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("any_surv"), int64_t{0}),
                        int64_t{1},
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("tc-store"),
                      al_sym("weak-sym-dirty"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("!="), al_sym("any_surv"), int64_t{0}),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dirty"), int64_t{2}), int64_t{0})
                        ),
                        int64_t{2},
                        int64_t{0}
                      )
                    )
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
      "rt_gc_scan_obj",
      sexp(
        sexp(al_sym("p"), al_sym("i64")),
        sexp(al_sym("from_s"), al_sym("i64")),
        sexp(al_sym("from_e"), al_sym("i64")),
        sexp(al_sym("to_ptr_slot"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1s_gc_scan_obj_2gen",
        al_sym("p"),
        al_sym("from_s"),
        al_sym("from_e"),
        int64_t{0},
        int64_t{0},
        al_sym("to_ptr_slot"),
        int64_t{0}
      )
    )
  );
}

/// Part 7 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_07() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_scan_all_roots",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("ne"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("oe"), al_sym("i64")),
        sexp(al_sym("to_slot"), al_sym("i64")),
        sexp(al_sym("is_maj"), al_sym("i64")),
        sexp(al_sym("scan_rem"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cur_fp"), al_sym("i64"), sexp(al_sym("fp-get")))),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("cur_fp"), int64_t{0}),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur_fp"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nslots"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur_fp"), int64_t{8})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("nslots"), int64_t{0}),
                sexp(al_sym("<"), al_sym("nslots"), int64_t{65536})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("s_beg"),
                    al_sym("i64"),
                    sexp(
                      al_sym("-"),
                      al_sym("cur_fp"),
                      sexp(al_sym("*"), sexp(al_sym("+"), al_sym("nslots"), int64_t{1}), int64_t{8})
                    )
                  ),
                  sexp(al_sym("s_end"), al_sym("i64"), sexp(al_sym("-"), al_sym("cur_fp"), int64_t{8}))
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1s_gc_scan_range_2gen",
                  al_sym("s_beg"),
                  al_sym("s_end"),
                  al_sym("ns"),
                  al_sym("ne"),
                  al_sym("os"),
                  al_sym("oe"),
                  al_sym("to_slot"),
                  al_sym("is_maj")
                )
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("cur_fp"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur_fp")),
              int64_t{0}
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("seg"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("ffi-saved-fp")))),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("seg"), int64_t{0}),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("seg"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sfp"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("seg")), int64_t{8})
              )
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("sfp"), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("sfp"), int64_t{7}), int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nslots"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("sfp"), int64_t{8})),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">"), al_sym("nslots"), int64_t{0}),
                    sexp(al_sym("<"), al_sym("nslots"), int64_t{65536})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("s_beg"),
                        al_sym("i64"),
                        sexp(
                          al_sym("-"),
                          al_sym("sfp"),
                          sexp(al_sym("*"), sexp(al_sym("+"), al_sym("nslots"), int64_t{1}), int64_t{8})
                        )
                      ),
                      sexp(al_sym("s_end"), al_sym("i64"), sexp(al_sym("-"), al_sym("sfp"), int64_t{8}))
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1s_gc_scan_range_2gen",
                      al_sym("s_beg"),
                      al_sym("s_end"),
                      al_sym("ns"),
                      al_sym("ne"),
                      al_sym("os"),
                      al_sym("oe"),
                      al_sym("to_slot"),
                      al_sym("is_maj")
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("sfp"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sfp")), int64_t{0})
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("seg"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("seg")), int64_t{0})
          )
        )
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1s_gc_scan_range_2gen",
        sexp(al_sym("+"), al_sym("tc"), int64_t{232}),
        sexp(al_sym("+"), al_sym("tc"), int64_t{264}),
        al_sym("ns"),
        al_sym("ne"),
        al_sym("os"),
        al_sym("oe"),
        al_sym("to_slot"),
        al_sym("is_maj")
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1s_gc_scan_range_2gen",
        sexp(al_sym("+"), al_sym("tc"), int64_t{65480}),
        sexp(al_sym("+"), al_sym("tc"), int64_t{65488}),
        al_sym("ns"),
        al_sym("ne"),
        al_sym("os"),
        al_sym("oe"),
        al_sym("to_slot"),
        al_sym("is_maj")
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1s_gc_scan_range_2gen",
        sexp(al_sym("+"), al_sym("tc"), int64_t{69744}),
        sexp(al_sym("+"), al_sym("tc"), int64_t{69800}),
        al_sym("ns"),
        al_sym("ne"),
        al_sym("os"),
        al_sym("oe"),
        al_sym("to_slot"),
        al_sym("is_maj")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("jrs"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{280})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("jre"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{288})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("jrs2"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{480})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("jre2"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{488})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("jrs"), int64_t{0}),
            sexp(al_sym("u<"), al_sym("jrs"), al_sym("jre"))
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1s_gc_scan_range_2gen",
            al_sym("jrs"),
            al_sym("jre"),
            al_sym("ns"),
            al_sym("ne"),
            al_sym("os"),
            al_sym("oe"),
            al_sym("to_slot"),
            al_sym("is_maj")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("jrs2"), int64_t{0}),
            sexp(al_sym("u<"), al_sym("jrs2"), al_sym("jre2"))
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1s_gc_scan_range_2gen",
            al_sym("jrs2"),
            al_sym("jre2"),
            al_sym("ns"),
            al_sym("ne"),
            al_sym("os"),
            al_sym("oe"),
            al_sym("to_slot"),
            al_sym("is_maj")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("jnode"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("jnode"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cs"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jnode"), int64_t{33554408})),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("ce"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jnode"), int64_t{33554416})),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u<"), al_sym("cs"), al_sym("ce")),
                  sexp(al_sym("!="), al_sym("cs"), al_sym("jrs")),
                  sexp(al_sym("!="), al_sym("cs"), al_sym("jrs2"))
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1s_gc_scan_range_2gen",
                  al_sym("cs"),
                  al_sym("ce"),
                  al_sym("ns"),
                  al_sym("ne"),
                  al_sym("os"),
                  al_sym("oe"),
                  al_sym("to_slot"),
                  al_sym("is_maj")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("jnode"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jnode"), int64_t{33554424})),
                int64_t{0}
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("eargc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("extra-argc")))),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("eargc"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_w1s_gc_scan_range_2gen",
            sexp(al_sym("+"), al_sym("tc"), int64_t{512}),
            sexp(
              al_sym("+"),
              al_sym("tc"),
              sexp(al_sym("+"), int64_t{512}, sexp(al_sym("*"), al_sym("eargc"), int64_t{8}))
            ),
            al_sym("ns"),
            al_sym("ne"),
            al_sym("os"),
            al_sym("oe"),
            al_sym("to_slot"),
            al_sym("is_maj")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("sr_s"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_static_roots_start")),
              sexp(al_sym("sr_e"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_static_roots_end")),
              sexp(al_sym("mg_s"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_mut_globals_start")),
              sexp(al_sym("mg_e"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_mut_globals_end"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("sr_s"), al_sym("sr_e")),
              sexp(
                al_sym("call-void"),
                "rt_w1s_gc_scan_range_2gen",
                al_sym("sr_s"),
                al_sym("sr_e"),
                al_sym("ns"),
                al_sym("ne"),
                al_sym("os"),
                al_sym("oe"),
                al_sym("to_slot"),
                al_sym("is_maj")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("mg_s"), al_sym("mg_e")),
              sexp(
                al_sym("call-void"),
                "rt_w1s_gc_scan_range_2gen",
                al_sym("mg_s"),
                al_sym("mg_e"),
                al_sym("ns"),
                al_sym("ne"),
                al_sym("os"),
                al_sym("oe"),
                al_sym("to_slot"),
                al_sym("is_maj")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_const_frozen")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("cg_s"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_const_globals_start")),
                sexp(al_sym("cg_e"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_const_globals_end"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("cg_s"), al_sym("cg_e")),
                sexp(
                  al_sym("call-void"),
                  "rt_w1s_gc_scan_range_2gen",
                  al_sym("cg_s"),
                  al_sym("cg_e"),
                  al_sym("ns"),
                  al_sym("ne"),
                  al_sym("os"),
                  al_sym("oe"),
                  al_sym("to_slot"),
                  al_sym("is_maj")
                )
              )
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("scan_rem"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("rcnt"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-count"))),
            sexp(al_sym("rbuf"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-buf"))),
            sexp(al_sym("ri"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("rbuf"), int64_t{0}),
              sexp(al_sym(">"), al_sym("rcnt"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("ri"), al_sym("rcnt")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("slot_addr"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("rbuf")),
                      al_sym("ri"),
                      int64_t{8},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("slot_addr"), int64_t{1}), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("wob"), al_sym("i64"), sexp(al_sym("-"), al_sym("slot_addr"), int64_t{1}))),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("is_maj"), int64_t{0}),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wob")), int64_t{0}),
                            int64_t{1}
                          ),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("_wnx"),
                            al_sym("i64"),
                            sexp(
                              al_sym("call"),
                              "rt_w1s_gc_scan_obj_2gen",
                              al_sym("wob"),
                              al_sym("ns"),
                              al_sym("ne"),
                              al_sym("os"),
                              al_sym("oe"),
                              al_sym("to_slot"),
                              al_sym("is_maj")
                            )
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("_wnx"), int64_t{0})
                      )
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("ov"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("slot_addr")),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ov"), int64_t{7}), int64_t{0}),
                        sexp(al_sym("!="), al_sym("ov"), int64_t{7})
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("nv"),
                            al_sym("i64"),
                            sexp(
                              al_sym("call"),
                              "rt_w1s_gc_copy_2gen",
                              al_sym("ov"),
                              al_sym("ns"),
                              al_sym("ne"),
                              al_sym("os"),
                              al_sym("oe"),
                              al_sym("to_slot"),
                              al_sym("is_maj")
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("nv"), al_sym("ov")),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("slot_addr")),
                            int64_t{0},
                            al_sym("nv")
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("ri"), sexp(al_sym("+"), al_sym("ri"), int64_t{1}))
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("hmask"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73696})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("hmask"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("hi"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("hi"), int64_t{62}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("hmask"), al_sym("hi")), int64_t{1}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("hslot"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("+"), al_sym("tc"), int64_t{72704}),
                        sexp(al_sym("shl"), al_sym("hi"), int64_t{4})
                      )
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1s_gc_scan_range_2gen",
                    al_sym("hslot"),
                    sexp(al_sym("+"), al_sym("hslot"), int64_t{8}),
                    al_sym("ns"),
                    al_sym("ne"),
                    al_sym("os"),
                    al_sym("oe"),
                    al_sym("to_slot"),
                    al_sym("is_maj")
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("hi"), sexp(al_sym("+"), al_sym("hi"), int64_t{1}))
            )
          )
        )
      )
    )
  );
}

/// Part 8 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: oversized `rt_gc_run` factored via xa-air-rt-w1s-rt-gc-run-form.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_08() {
  return al_list(xa_air_rt_w1s_rt_gc_run_form());
}

/// Part 9 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 6 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_09() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_req_room",
      sexp(sexp(al_sym("req"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("req"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("r4"), al_sym("i64"), sexp(al_sym("shl"), al_sym("req"), int64_t{2}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{320})
              ),
              int64_t{0}
            ),
            int64_t{2}
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cap"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("req"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{336})
                    ),
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("cap"), al_sym("r4")),
                al_sym("cap"),
                al_sym("r4")
              )
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("r4"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_old_keep",
      sexp(
        sexp(al_sym("new_sz"), al_sym("i64")),
        sexp(al_sym("live_o"), al_sym("i64")),
        sexp(al_sym("req"), al_sym("i64")),
        sexp(al_sym("young"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("mcap"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_max_heap_cap")),
          sexp(
            al_sym("req_eff"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
                sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("live_o"), al_sym("req")), al_sym("mcap"))
              ),
              int64_t{0},
              al_sym("req")
            )
          ),
          sexp(al_sym("nsz"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size"))),
          sexp(
            al_sym("yz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("young"), al_sym("nsz")),
              al_sym("young"),
              al_sym("nsz")
            )
          ),
          sexp(
            al_sym("live_k"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              al_sym("live_o"),
              sexp(al_sym("shl"), al_sym("live_o"), int64_t{1})
            )
          ),
          sexp(
            al_sym("k0"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("+"),
                al_sym("live_k"),
                sexp(al_sym("call"), "rt_w1s_req_room", al_sym("req_eff"))
              ),
              int64_t{4096}
            )
          ),
          sexp(al_sym("semi"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("semi-size"))),
          sexp(
            al_sym("k1"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("semi"), al_sym("k0")),
                al_sym("semi"),
                al_sym("k0")
              ),
              al_sym("yz")
            )
          ),
          sexp(
            al_sym("keep0"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("k1"), int64_t{16383}), int64_t{-16384}),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("k1"), int64_t{4095}), int64_t{-4096})
            )
          ),
          sexp(
            al_sym("min_raw"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("live_o"), al_sym("req_eff"))
          ),
          sexp(
            al_sym("min_k"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              sexp(
                al_sym("and"),
                sexp(al_sym("+"), al_sym("min_raw"), int64_t{16383}),
                int64_t{-16384}
              ),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("min_raw"), int64_t{4095}), int64_t{-4096})
            )
          ),
          sexp(
            al_sym("cap_raw"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("u>"),
                int64_t{4294967296LL},
                sexp(al_sym("+"), al_sym("yz"), int64_t{16384})
              ),
              sexp(
                al_sym("-"),
                int64_t{4294967296LL},
                sexp(al_sym("+"), al_sym("yz"), int64_t{16384})
              ),
              int64_t{4294967296LL}
            )
          ),
          sexp(
            al_sym("cap0"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              sexp(al_sym("and"), al_sym("cap_raw"), int64_t{-16384}),
              sexp(al_sym("and"), al_sym("cap_raw"), int64_t{-4096})
            )
          ),
          sexp(
            al_sym("cap1"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
                sexp(al_sym("u<"), al_sym("mcap"), al_sym("cap0"))
              ),
              al_sym("mcap"),
              al_sym("cap0")
            )
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("min_k"), al_sym("cap1")),
              al_sym("min_k"),
              al_sym("cap1")
            )
          ),
          sexp(
            al_sym("keep1"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("keep0"), al_sym("cap")),
              al_sym("keep0"),
              al_sym("cap")
            )
          ),
          sexp(
            al_sym("keep"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("keep1"), al_sym("min_k")),
              al_sym("min_k"),
              al_sym("keep1")
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("keep"), al_sym("new_sz")),
            al_sym("keep"),
            al_sym("new_sz")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_old_trim",
      sexp(
        sexp(al_sym("new_old"), al_sym("i64")),
        sexp(al_sym("new_sz"), al_sym("i64")),
        sexp(al_sym("live_o"), al_sym("i64")),
        sexp(al_sym("req"), al_sym("i64")),
        sexp(al_sym("young"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("keep"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1s_old_keep",
              al_sym("new_sz"),
              al_sym("live_o"),
              al_sym("req"),
              al_sym("young")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("keep"), al_sym("new_sz")),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("sys-void"),
              al_sym("munmap"),
              sexp(al_sym("+"), al_sym("new_old"), al_sym("keep")),
              sexp(al_sym("-"), al_sym("new_sz"), al_sym("keep"))
            ),
            sexp(
              al_sym("tc-store"),
              al_sym("old-end"),
              sexp(al_sym("+"), al_sym("new_old"), al_sym("keep"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_ring_ok",
      sexp(sexp(al_sym("ns"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("ns"), int64_t{0}),
          sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{0})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rb"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_nur_rsv_base")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("rb"), int64_t{0}),
              sexp(al_sym("=="), al_sym("rb"), al_sym("ns"))
            ),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_pfree_large_alloc",
      sexp(sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("nsz"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u<"), al_sym("sz"), int64_t{65536}),
            sexp(al_sym("u<"), al_sym("nsz"), int64_t{4194304}),
            sexp(al_sym("u>"), al_sym("sz"), sexp(al_sym("shl"), al_sym("nsz"), int64_t{1})),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("gc-major-cnt")), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("old-alt-start")), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_w1s_ring_ok", sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              int64_t{0}
            )
          ),
          sexp(al_sym("tailcall"), "rt_alloc", al_sym("sz"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("old-start")), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("isz"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<="), al_sym("nsz"), int64_t{12582912}),
                  sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("nsz"), int64_t{2}), al_sym("nsz")),
                  int64_t{67108864}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("call"), "rt_w1s_old_try_init", al_sym("isz")),
                int64_t{0}
              ),
              sexp(al_sym("tailcall"), "rt_alloc", al_sym("sz"))
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ob"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-bump"))),
            sexp(al_sym("next"), al_sym("i64"), sexp(al_sym("+"), al_sym("ob"), al_sym("sz"))),
            sexp(
              al_sym("budget"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<="), al_sym("nsz"), int64_t{12582912}),
                sexp(al_sym("shl"), al_sym("nsz"), int64_t{2}),
                int64_t{50331648}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("u>"),
                sexp(al_sym("-"), al_sym("next"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                al_sym("budget")
              ),
              sexp(al_sym("u>"), al_sym("next"), sexp(al_sym("tc-load"), al_sym("old-end")))
            ),
            sexp(al_sym("tailcall"), "rt_alloc", al_sym("sz"))
          ),
          sexp(al_sym("tc-store"), al_sym("old-bump"), al_sym("next")),
          sexp(
            al_sym("tc-store"),
            al_sym("gc-bytes-alloc"),
            sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("gc-bytes-alloc")), al_sym("sz"))
          ),
          sexp(al_sym("ret"), al_sym("ob"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_ring_leave",
      sexp(sexp(al_sym("os"), al_sym("i64")), sexp(al_sym("oe"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("rs"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-start"))),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("and"), al_sym("rs"), int64_t{-2})),
          sexp(
            al_sym("rr"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("tc-load"), al_sym("old-alt-end")), al_sym("sb"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("rs"), int64_t{1}), int64_t{0}),
          sexp(al_sym("ret"))
        ),
        sexp(al_sym("tc-store"), al_sym("old-alt-start"), int64_t{0}),
        sexp(al_sym("tc-store"), al_sym("old-alt-end"), int64_t{0}),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("sb"), al_sym("rr")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("os"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("te"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("os"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("+"), sexp(al_sym("-"), al_sym("oe"), al_sym("os")), int64_t{16383}),
                      int64_t{-16384}
                    ),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("+"), sexp(al_sym("-"), al_sym("oe"), al_sym("os")), int64_t{4095}),
                      int64_t{-4096}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("te"), sexp(al_sym("+"), al_sym("os"), al_sym("rr"))),
              sexp(
                al_sym("sys-void"),
                al_sym("munmap"),
                al_sym("te"),
                sexp(al_sym("-"), sexp(al_sym("+"), al_sym("os"), al_sym("rr")), al_sym("te"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_gc_grow_for",
      sexp(sexp(al_sym("nbytes"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cur_s"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("cur_e"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
          sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(
            al_sym("live"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("cur_s"), int64_t{0}),
                sexp(al_sym("u>="), al_sym("cur_hp"), al_sym("cur_s"))
              ),
              sexp(al_sym("-"), al_sym("cur_hp"), al_sym("cur_s")),
              int64_t{0}
            )
          ),
          sexp(al_sym("need"), al_sym("i64"), sexp(al_sym("+"), al_sym("live"), al_sym("nbytes"))),
          sexp(
            al_sym("cur_sz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("cur_s"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("cur_e"), al_sym("cur_s"))
              ),
              sexp(al_sym("-"), al_sym("cur_e"), al_sym("cur_s")),
              int64_t{65536}
            )
          ),
          sexp(al_sym("mcap"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_max_heap_cap")),
          sexp(
            al_sym("new_sz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("cur_sz"), int64_t{65536}),
              int64_t{65536},
              al_sym("cur_sz")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("need"), al_sym("mcap"))
          ),
          sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_gc_oom"), sexp(al_sym("ret")))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("new_sz"), al_sym("need")),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("new_sz"), int64_t{2147483648LL}),
            sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_gc_oom"), sexp(al_sym("ret")))
          ),
          sexp(
            al_sym("set!"),
            al_sym("new_sz"),
            sexp(al_sym("shl"), al_sym("new_sz"), int64_t{1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("new_sz"), al_sym("mcap"))
          ),
          sexp(al_sym("set!"), al_sym("new_sz"), al_sym("mcap"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("old-alt-start")), int64_t{1}),
            int64_t{0}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1s_ring_leave",
            sexp(al_sym("tc-load"), al_sym("old-start")),
            sexp(al_sym("tc-load"), al_sym("old-end"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("alt_s"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-start"))),
            sexp(al_sym("alt_e"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-end"))),
            sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("alt_s"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("alt_e"), al_sym("alt_s")),
              sexp(al_sym("!="), al_sym("alt_s"), al_sym("os"))
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("sys-void"),
                al_sym("munmap"),
                al_sym("alt_s"),
                sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s"))
              ),
              sexp(al_sym("tc-store"), al_sym("old-alt-start"), int64_t{0}),
              sexp(al_sym("tc-store"), al_sym("old-alt-end"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("m"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("mmap"),
                int64_t{0},
                al_sym("new_sz"),
                int64_t{3},
                int64_t{34},
                int64_t{-1},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<="), al_sym("m"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
            ),
            sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_gc_oom"), sexp(al_sym("ret")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("cur_s"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("tc-store"), al_sym("nursery-start"), al_sym("m")),
              sexp(
                al_sym("tc-store"),
                al_sym("nursery-end"),
                sexp(al_sym("+"), al_sym("m"), al_sym("new_sz"))
              ),
              sexp(al_sym("tc-store"), al_sym("nursery-size"), al_sym("new_sz")),
              sexp(al_sym("hp-set"), al_sym("m")),
              sexp(al_sym("hl-set"), sexp(al_sym("+"), al_sym("m"), al_sym("new_sz"))),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{368})),
                    int64_t{0},
                    sexp(al_sym("+"), al_sym("m"), al_sym("new_sz"))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                    int64_t{0},
                    al_sym("m")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{416})),
                    int64_t{0},
                    al_sym("m")
                  )
                )
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("tc-store"), al_sym("old-alt-start"), al_sym("m")),
              sexp(
                al_sym("tc-store"),
                al_sym("old-alt-end"),
                sexp(al_sym("+"), al_sym("m"), al_sym("new_sz"))
              ),
              sexp(al_sym("call-void"), "rt_gc_entry")
            )
          )
        )
      )
    )
  );
}

/// Part 10 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 3 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_10() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_perm_alloc",
      sexp(sexp(al_sym("nbytes"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("nbytes"), int64_t{536870912}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_prim_oob"),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("nbytes"), int64_t{0}),
              int64_t{8},
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("nbytes"), int64_t{7}), int64_t{-8})
            )
          ),
          sexp(
            al_sym("lp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_lock"))
          ),
          sexp(
            al_sym("lkp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{432})
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
            sexp(al_sym("cas"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{0}, int64_t{1}),
            sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("break")))
          ),
          sexp(al_sym("spin-hint"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("lkp"),
          int64_t{0},
          sexp(
            al_sym("or"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("lkp"), int64_t{0}),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("pp_addr"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_ptr"))
            ),
            sexp(
              al_sym("pe_addr"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_end"))
            ),
            sexp(
              al_sym("p"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("pp_addr"), int64_t{0})
            ),
            sexp(
              al_sym("pend"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("pe_addr"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("p"), al_sym("sz")), al_sym("pend")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("need"), al_sym("i64"), sexp(al_sym("+"), al_sym("sz"), int64_t{16})),
                sexp(
                  al_sym("chunk"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("need"), int64_t{8388608}),
                    int64_t{8388608},
                    sexp(al_sym("and"), sexp(al_sym("+"), al_sym("need"), int64_t{4095}), int64_t{-4096})
                  )
                ),
                sexp(
                  al_sym("m"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("mmap"),
                    int64_t{0},
                    al_sym("chunk"),
                    int64_t{3},
                    int64_t{34},
                    int64_t{-1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("lkp"),
                    int64_t{0},
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("lkp"), int64_t{0}),
                      int64_t{-2}
                    )
                  ),
                  sexp(al_sym("store-rel"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{0}),
                  sexp(al_sym("call-void"), "rt_gc_oom"),
                  sexp(al_sym("ret"), int64_t{0})
                )
              ),
              sexp(
                al_sym("impl"),
                sexp(
                  al_sym("static"),
                  sexp(al_sym("set!"), al_sym("p"), al_sym("m")),
                  sexp(al_sym("set!"), al_sym("pend"), sexp(al_sym("+"), al_sym("m"), al_sym("chunk"))),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pe_addr"), int64_t{0}, al_sym("pend"))
                ),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("hp_addr"),
                        al_sym("ptr"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_chunk_head"))
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("m")),
                      int64_t{0},
                      sexp(al_sym("load"), al_sym("i64"), al_sym("hp_addr"), int64_t{0})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("m")),
                      int64_t{8},
                      al_sym("chunk")
                    ),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("hp_addr"), int64_t{0}, al_sym("m"))
                  ),
                  sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("m"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("pend"), sexp(al_sym("+"), al_sym("m"), al_sym("chunk"))),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pe_addr"), int64_t{0}, al_sym("pend"))
                )
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("pp_addr"),
            int64_t{0},
            sexp(al_sym("+"), al_sym("p"), al_sym("sz"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("lkp"),
            int64_t{0},
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("lkp"), int64_t{0}),
              int64_t{-2}
            )
          ),
          sexp(al_sym("store-rel"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"), al_sym("p"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_perm_alloc_grow_try_nolock",
      sexp(sexp(al_sym("nbytes"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("nbytes"), int64_t{536870912}),
        sexp(al_sym("ret"), int64_t{0}, int64_t{1})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("nbytes"), int64_t{0}),
              int64_t{8},
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("nbytes"), int64_t{7}), int64_t{-8})
            )
          ),
          sexp(al_sym("need"), al_sym("i64"), sexp(al_sym("+"), al_sym("sz"), int64_t{16})),
          sexp(
            al_sym("chunk"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("need"), int64_t{8388608}),
              int64_t{8388608},
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("need"), int64_t{4095}), int64_t{-4096})
            )
          ),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              al_sym("chunk"),
              int64_t{3},
              int64_t{34},
              int64_t{-1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("m"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
          ),
          sexp(al_sym("ret"), int64_t{0}, int64_t{2})
        ),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("static"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_end")),
              int64_t{0},
              sexp(al_sym("+"), al_sym("m"), al_sym("chunk"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_ptr")),
              int64_t{0},
              sexp(al_sym("+"), al_sym("m"), al_sym("sz"))
            ),
            sexp(al_sym("ret"), al_sym("m"), int64_t{0})
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("hp_addr"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_chunk_head"))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("m")),
                int64_t{0},
                sexp(al_sym("load"), al_sym("i64"), al_sym("hp_addr"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("m")),
                int64_t{8},
                al_sym("chunk")
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("hp_addr"), int64_t{0}, al_sym("m"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_end")),
              int64_t{0},
              sexp(al_sym("+"), al_sym("m"), al_sym("chunk"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_ptr")),
              int64_t{0},
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{16}), al_sym("sz"))
            ),
            sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("m"), int64_t{16}), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_perm_alloc_grow_nolock",
      sexp(sexp(al_sym("nbytes"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("err"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_w1s_perm_alloc_grow_try_nolock", al_sym("nbytes")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("err"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("p"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("lkp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{432})
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("lkp"),
            int64_t{0},
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("lkp"), int64_t{0}),
              int64_t{-2}
            )
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_lock")),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("err"), int64_t{1}),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("call-void"), "rt_gc_oom")
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    )
  );
}

/// Part 11 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 2 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_11() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_freeze_xf_leaf",
      sexp(
        sexp(al_sym("v"), al_sym("i64")),
        sexp(al_sym("obj"), al_sym("i64")),
        sexp(al_sym("hdr"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("sz"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8})),
          sexp(al_sym("saved"), al_sym("i64"), sexp(al_sym("+"), al_sym("obj"), al_sym("sz"))),
          sexp(
            al_sym("existing"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("saved")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("existing"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("existing"), int64_t{0})
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("dst"), al_sym("i64")), sexp(al_sym("err"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_w1s_perm_alloc_grow_try_nolock", al_sym("sz")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("err"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("v"), al_sym("err"))
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("dst")),
            sexp(al_sym("i64->ptr"), al_sym("obj")),
            al_sym("sz")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("dst")),
            int64_t{0},
            sexp(al_sym("and"), al_sym("hdr"), int64_t{-5})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("out"),
                al_sym("i64"),
                sexp(al_sym("or"), al_sym("dst"), sexp(al_sym("and"), al_sym("v"), int64_t{7}))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("saved")),
              int64_t{0},
              al_sym("out")
            ),
            sexp(al_sym("ret"), al_sym("out"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_freeze_copy_nolock",
      sexp(
        sexp(al_sym("v"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("osz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("v"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("tg"), int64_t{1}), int64_t{6}),
          sexp(al_sym("ret"), al_sym("v"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("v"), al_sym("tg")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("not"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj"), al_sym("ns")), al_sym("nsz")),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj"), al_sym("os")), al_sym("osz"))
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
                  sexp(al_sym("=="), al_sym("tg"), int64_t{5})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("hdr"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{4}), int64_t{0}),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1s_freeze_xf_leaf",
                      al_sym("v"),
                      al_sym("obj"),
                      al_sym("hdr")
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{144}),
                    sexp(
                      al_sym("xadd"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("obj"), int64_t{16})),
                      int64_t{8},
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("v"), int64_t{0})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{1}), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(al_sym("or"), sexp(al_sym("-"), al_sym("hdr"), int64_t{1}), al_sym("tg")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248})),
                sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8})),
                sexp(
                  al_sym("sz"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<="), al_sym("totb"), int64_t{0}),
                    int64_t{8},
                    sexp(al_sym("and"), sexp(al_sym("+"), al_sym("totb"), int64_t{7}), int64_t{-8})
                  )
                ),
                sexp(al_sym("pp_i"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_perm_ptr")),
                sexp(al_sym("pe_i"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_perm_end")),
                sexp(
                  al_sym("p0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pp_i")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("pend"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pe_i")),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("dst"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{96}),
                sexp(al_sym("ret"), al_sym("v"), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<="), al_sym("sz"), sexp(al_sym("-"), al_sym("pend"), al_sym("p0"))),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pp_i")),
                    int64_t{0},
                    sexp(al_sym("+"), al_sym("p0"), al_sym("sz"))
                  ),
                  sexp(al_sym("set!"), al_sym("dst"), al_sym("p0"))
                ),
                sexp(
                  al_sym("let-mv"),
                  sexp(sexp(al_sym("gdst"), al_sym("i64")), sexp(al_sym("gerr"), al_sym("i64"))),
                  sexp(al_sym("call"), "rt_w1s_perm_alloc_grow_try_nolock", al_sym("sz")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("gerr"), int64_t{0}),
                    sexp(al_sym("ret"), al_sym("v"), al_sym("gerr"))
                  ),
                  sexp(al_sym("set!"), al_sym("dst"), al_sym("gdst"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dst"))),
                  sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("obj")))
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("hdr")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("totb"), int64_t{24}),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dp"),
                    int64_t{8},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("op"),
                      int64_t{8}
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("totb"), int64_t{16}),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("dp"),
                      int64_t{8},
                      sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("totb"), int64_t{32}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("dp"),
                          int64_t{8},
                          sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                        ),
                        sexp(
                          al_sym("vstore"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("dp"),
                          int64_t{16},
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("op"),
                            int64_t{16}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("totb"), int64_t{40}),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("vstore"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("dp"),
                            int64_t{8},
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("op"),
                              int64_t{8}
                            )
                          ),
                          sexp(
                            al_sym("vstore"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("dp"),
                            int64_t{24},
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("op"),
                              int64_t{24}
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("totb"), int64_t{48}),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("vstore"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("dp"),
                              int64_t{8},
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                al_sym("op"),
                                int64_t{8}
                              )
                            ),
                            sexp(
                              al_sym("vstore"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("dp"),
                              int64_t{24},
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                al_sym("op"),
                                int64_t{24}
                              )
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              al_sym("dp"),
                              int64_t{40},
                              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{40})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("u>="), al_sym("totb"), int64_t{56}),
                            sexp(
                              al_sym("let"),
                              sexp(sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("-"), al_sym("totb"), int64_t{16}))),
                              sexp(
                                al_sym("while"),
                                sexp(al_sym(">="), al_sym("off"), int64_t{8}),
                                sexp(
                                  al_sym("vstore"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("dp"),
                                  al_sym("off"),
                                  sexp(
                                    al_sym("vload"),
                                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                    al_sym("op"),
                                    al_sym("off")
                                  )
                                ),
                                sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("-"), al_sym("off"), int64_t{16}))
                              ),
                              sexp(
                                al_sym("vstore"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                al_sym("dp"),
                                int64_t{8},
                                sexp(
                                  al_sym("vload"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("op"),
                                  int64_t{8}
                                )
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
                  al_sym("i64"),
                  al_sym("op"),
                  int64_t{0},
                  sexp(al_sym("or"), al_sym("dst"), int64_t{1})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("shr"), int64_t{577282362}, sexp(al_sym("shr"), al_sym("sub"), int64_t{3})),
                    int64_t{1}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("dst"), al_sym("tg")), al_sym("dst"))
              ),
              sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("dst"), al_sym("tg")), int64_t{0})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_freeze_wl_grow",
      sexp(
        sexp(al_sym("wl_ptr"), al_sym("i64")),
        sexp(al_sym("wl_cap"), al_sym("i64")),
        sexp(al_sym("wl_len"), al_sym("i64")),
        sexp(al_sym("wl_is_mmap"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("wl_cap"), int64_t{67108864}),
        sexp(al_sym("ret"), int64_t{0}, int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ncap"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("wl_is_mmap"), int64_t{0}),
              int64_t{1024},
              sexp(al_sym("shl"), al_sym("wl_cap"), int64_t{1})
            )
          ),
          sexp(al_sym("nbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("ncap"), int64_t{3})),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              al_sym("nbytes"),
              int64_t{3},
              int64_t{34},
              int64_t{-1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("m"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
          ),
          sexp(al_sym("ret"), int64_t{0}, int64_t{0})
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("m")),
          sexp(al_sym("i64->ptr"), al_sym("wl_ptr")),
          sexp(al_sym("shl"), al_sym("wl_len"), int64_t{3})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("wl_is_mmap"), int64_t{0}),
          sexp(
            al_sym("sys-void"),
            al_sym("munmap"),
            al_sym("wl_ptr"),
            sexp(al_sym("shl"), al_sym("wl_cap"), int64_t{3})
          )
        ),
        sexp(al_sym("ret"), al_sym("m"), al_sym("ncap"))
      )
    )
  );
}

/// Part 12 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_12() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_freeze_val_nolock",
      sexp(
        sexp(al_sym("v"), al_sym("i64")),
        sexp(al_sym("depth"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("osz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("root_v"), al_sym("i64")), sexp(al_sym("root_st"), al_sym("i64"))),
        sexp(
          al_sym("call"),
          "rt_w1s_freeze_copy_nolock",
          al_sym("v"),
          al_sym("ns"),
          al_sym("nsz"),
          al_sym("os"),
          al_sym("osz")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("root_st"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("root_v"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("root_st"), int64_t{2}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("lkp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{432})
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("lkp"),
              int64_t{0},
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("lkp"), int64_t{0}),
                int64_t{-2}
              )
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_lock")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("root_st"), int64_t{1}),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("call-void"), "rt_gc_oom")
            ),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("wl_ptr"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{1024}))
            ),
            sexp(al_sym("wl_cap"), al_sym("i64"), int64_t{128}),
            sexp(al_sym("wl_len"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("wl_mmap"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("cur"), al_sym("i64"), al_sym("root_st")),
            sexp(al_sym("err"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), int64_t{1}, int64_t{1}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("hdr"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                ),
                sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248})),
                sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8})),
                sexp(al_sym("sb"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("se"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{8}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("cur"), int64_t{8})),
                  sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{232}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("cur"), int64_t{16})),
                    sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("n"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("cur"), int64_t{16})),
                      sexp(
                        al_sym("set!"),
                        al_sym("se"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("+"), al_sym("cur"), int64_t{16}),
                          sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{32}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("cur"), int64_t{32})),
                        sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("cur"), int64_t{16})),
                          sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("shr"), int64_t{38306088}, sexp(al_sym("shr"), al_sym("sub"), int64_t{3})),
                              int64_t{1}
                            ),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("cur"), int64_t{8})),
                            sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("next_cur"), al_sym("i64"), int64_t{0})),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("u<"), al_sym("sb"), al_sym("se")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("ev"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{0})
                      ),
                      sexp(al_sym("etg"), al_sym("i64"), sexp(al_sym("and"), al_sym("ev"), int64_t{7}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("etg"), int64_t{1}), int64_t{6}),
                      sexp(
                        al_sym("let-mv"),
                        sexp(sexp(al_sym("fev"), al_sym("i64")), sexp(al_sym("est"), al_sym("i64"))),
                        sexp(
                          al_sym("call"),
                          "rt_w1s_freeze_copy_nolock",
                          al_sym("ev"),
                          al_sym("ns"),
                          al_sym("nsz"),
                          al_sym("os"),
                          al_sym("osz")
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("!="), al_sym("est"), int64_t{0}),
                            sexp(al_sym("u<="), al_sym("est"), int64_t{2})
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("set!"), al_sym("err"), al_sym("est")),
                            sexp(al_sym("break"))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("fev"), al_sym("ev")),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("sb")),
                            int64_t{0},
                            al_sym("fev")
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("est"), int64_t{0}),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("next_cur"), int64_t{0}),
                            sexp(al_sym("set!"), al_sym("next_cur"), al_sym("est")),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym(">="), al_sym("wl_len"), al_sym("wl_cap")),
                                sexp(
                                  al_sym("let-mv"),
                                  sexp(sexp(al_sym("np"), al_sym("i64")), sexp(al_sym("nc"), al_sym("i64"))),
                                  sexp(
                                    al_sym("call"),
                                    "rt_w1s_freeze_wl_grow",
                                    al_sym("wl_ptr"),
                                    al_sym("wl_cap"),
                                    al_sym("wl_len"),
                                    al_sym("wl_mmap")
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("=="), al_sym("np"), int64_t{0}),
                                    sexp(
                                      al_sym("progn"),
                                      sexp(al_sym("set!"), al_sym("err"), int64_t{2}),
                                      sexp(al_sym("break"))
                                    )
                                  ),
                                  sexp(al_sym("set!"), al_sym("wl_ptr"), al_sym("np")),
                                  sexp(al_sym("set!"), al_sym("wl_cap"), al_sym("nc")),
                                  sexp(al_sym("set!"), al_sym("wl_mmap"), int64_t{1})
                                )
                              ),
                              sexp(
                                al_sym("storex"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("wl_ptr")),
                                al_sym("wl_len"),
                                int64_t{8},
                                int64_t{0},
                                al_sym("est")
                              ),
                              sexp(al_sym("set!"), al_sym("wl_len"), sexp(al_sym("+"), al_sym("wl_len"), int64_t{1}))
                            )
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("sb"), int64_t{8}))
                ),
                sexp(al_sym("if"), sexp(al_sym("!="), al_sym("err"), int64_t{0}), sexp(al_sym("break"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("next_cur"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("cur"), al_sym("next_cur")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("wl_len"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("wl_len"), sexp(al_sym("-"), al_sym("wl_len"), int64_t{1})),
                      sexp(
                        al_sym("set!"),
                        al_sym("cur"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("wl_ptr")),
                          al_sym("wl_len"),
                          int64_t{8},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(al_sym("break"))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("wl_mmap"), int64_t{0}),
            sexp(
              al_sym("sys-void"),
              al_sym("munmap"),
              al_sym("wl_ptr"),
              sexp(al_sym("shl"), al_sym("wl_cap"), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("err"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("lkp"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{432})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("lkp"),
                int64_t{0},
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("lkp"), int64_t{0}),
                  int64_t{-2}
                )
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_lock")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("err"), int64_t{1}),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("call-void"), "rt_gc_oom")
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("root_v"))
        )
      )
    )
  );
}

/// Part 13 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 3 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_13() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_freeze_val",
      sexp(sexp(al_sym("v"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("v"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
            sexp(al_sym("=="), al_sym("v"), int64_t{7})
          ),
          sexp(al_sym("ret"), al_sym("v"))
        ),
        sexp(
          al_sym("impl"),
          sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
          sexp(
            al_sym("portable"),
            sexp(al_sym("call-void"), "rt_ext_bytes_prescan_no_host", al_sym("v"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("v"), al_sym("tg"))),
            sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
            sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
            sexp(
              al_sym("nsz"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("ne"), al_sym("ns"))
                ),
                sexp(al_sym("-"), al_sym("ne"), al_sym("ns")),
                int64_t{0}
              )
            ),
            sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
            sexp(al_sym("oe"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end"))),
            sexp(
              al_sym("osz"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
                ),
                sexp(al_sym("-"), al_sym("oe"), al_sym("os")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("not"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj"), al_sym("ns")), al_sym("nsz")),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj"), al_sym("os")), al_sym("osz"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("hdr"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("not"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
                      sexp(al_sym("=="), al_sym("tg"), int64_t{5})
                    ),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{4}), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{144})
                    ),
                    sexp(
                      al_sym("xadd"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("obj"), int64_t{16})),
                      int64_t{8},
                      int64_t{1}
                    )
                  ),
                  sexp(al_sym("ret"), al_sym("v"))
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{1}), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(al_sym("or"), sexp(al_sym("-"), al_sym("hdr"), int64_t{1}), al_sym("tg"))
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("lp_i"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_perm_lock")),
              sexp(
                al_sym("lkp_i"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{432})
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), int64_t{1}, int64_t{1}),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                sexp(
                  al_sym("cas"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("lp_i")),
                  int64_t{0},
                  int64_t{0},
                  int64_t{1}
                ),
                sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("break")))
              ),
              sexp(al_sym("spin-hint"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("lkp_i")),
              int64_t{0},
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("lkp_i")),
                  int64_t{0}
                ),
                int64_t{1}
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("res"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1s_freeze_val_nolock",
                    al_sym("v"),
                    int64_t{0},
                    al_sym("ns"),
                    al_sym("nsz"),
                    al_sym("os"),
                    al_sym("osz")
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("lkp_i")),
                int64_t{0},
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("lkp_i")),
                    int64_t{0}
                  ),
                  int64_t{-2}
                )
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("lp_i")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(al_sym("ret"), al_sym("res"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_fwd_range",
      sexp(sexp(al_sym("s"), al_sym("i64")), sexp(al_sym("e"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
          sexp(
            al_sym("nsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("ne"), al_sym("ns"))
              ),
              sexp(al_sym("-"), al_sym("ne"), al_sym("ns")),
              int64_t{0}
            )
          ),
          sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
          sexp(al_sym("oe"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end"))),
          sexp(
            al_sym("osz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
              ),
              sexp(al_sym("-"), al_sym("oe"), al_sym("os")),
              int64_t{0}
            )
          ),
          sexp(al_sym("cur"), al_sym("i64"), al_sym("s"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("cur"), al_sym("e")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("v"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              ),
              sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("v"), int64_t{7}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("tg"), int64_t{0}),
                sexp(al_sym("!="), al_sym("v"), int64_t{7})
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("v"), al_sym("tg")))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj"), al_sym("ns")), al_sym("nsz")),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj"), al_sym("os")), al_sym("osz"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("hdr"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{1}), int64_t{0}),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{0},
                        sexp(al_sym("or"), sexp(al_sym("-"), al_sym("hdr"), int64_t{1}), al_sym("tg"))
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{8}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_fwd_all_roots",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(al_sym("cur_fp"), al_sym("i64"), sexp(al_sym("fp-get")))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("cur_fp"), int64_t{0}),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur_fp"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nslots"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur_fp"), int64_t{8})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("nslots"), int64_t{0}),
                sexp(al_sym("<"), al_sym("nslots"), int64_t{65536})
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1s_fwd_range",
                sexp(
                  al_sym("-"),
                  al_sym("cur_fp"),
                  sexp(al_sym("*"), sexp(al_sym("+"), al_sym("nslots"), int64_t{1}), int64_t{8})
                ),
                sexp(al_sym("-"), al_sym("cur_fp"), int64_t{8})
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("cur_fp"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur_fp")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("seg"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("ffi-saved-fp")))),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("seg"), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("seg"), int64_t{7}), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sfp"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("seg")), int64_t{8})
                )
              ),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("sfp"), int64_t{0}),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("sfp"), int64_t{7}), int64_t{0})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("nslots"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("sfp"), int64_t{8})),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">"), al_sym("nslots"), int64_t{0}),
                      sexp(al_sym("<"), al_sym("nslots"), int64_t{65536})
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1s_fwd_range",
                      sexp(
                        al_sym("-"),
                        al_sym("sfp"),
                        sexp(al_sym("*"), sexp(al_sym("+"), al_sym("nslots"), int64_t{1}), int64_t{8})
                      ),
                      sexp(al_sym("-"), al_sym("sfp"), int64_t{8})
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("sfp"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sfp")), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("seg"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("seg")), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1s_fwd_range",
          sexp(al_sym("+"), al_sym("tc"), int64_t{232}),
          sexp(al_sym("+"), al_sym("tc"), int64_t{264})
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1s_fwd_range",
          sexp(al_sym("+"), al_sym("tc"), int64_t{65480}),
          sexp(al_sym("+"), al_sym("tc"), int64_t{65488})
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1s_fwd_range",
          sexp(al_sym("+"), al_sym("tc"), int64_t{69744}),
          sexp(al_sym("+"), al_sym("tc"), int64_t{69800})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("jrs"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{280})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("jre"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{288})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("jrs2"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{480})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("jre2"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{488})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("jrs"), int64_t{0}),
              sexp(al_sym("u<"), al_sym("jrs"), al_sym("jre"))
            ),
            sexp(al_sym("call-void"), "rt_w1s_fwd_range", al_sym("jrs"), al_sym("jre"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("jrs2"), int64_t{0}),
              sexp(al_sym("u<"), al_sym("jrs2"), al_sym("jre2"))
            ),
            sexp(al_sym("call-void"), "rt_w1s_fwd_range", al_sym("jrs2"), al_sym("jre2"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("jnode"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("!="), al_sym("jnode"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("cs"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jnode"), int64_t{33554408})),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("ce"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jnode"), int64_t{33554416})),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u<"), al_sym("cs"), al_sym("ce")),
                    sexp(al_sym("!="), al_sym("cs"), al_sym("jrs")),
                    sexp(al_sym("!="), al_sym("cs"), al_sym("jrs2"))
                  ),
                  sexp(al_sym("call-void"), "rt_w1s_fwd_range", al_sym("cs"), al_sym("ce"))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("jnode"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jnode"), int64_t{33554424})),
                  int64_t{0}
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("eargc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("extra-argc")))),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("eargc"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_w1s_fwd_range",
              sexp(al_sym("+"), al_sym("tc"), int64_t{512}),
              sexp(
                al_sym("+"),
                al_sym("tc"),
                sexp(al_sym("+"), int64_t{512}, sexp(al_sym("*"), al_sym("eargc"), int64_t{8}))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("sr_s"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_static_roots_start")),
              sexp(al_sym("sr_e"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_static_roots_end")),
              sexp(al_sym("mg_s"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_mut_globals_start")),
              sexp(al_sym("mg_e"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_mut_globals_end"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("sr_s"), al_sym("sr_e")),
              sexp(al_sym("call-void"), "rt_w1s_fwd_range", al_sym("sr_s"), al_sym("sr_e"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("mg_s"), al_sym("mg_e")),
              sexp(al_sym("call-void"), "rt_w1s_fwd_range", al_sym("mg_s"), al_sym("mg_e"))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("hmask"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73696})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("hmask"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("hi"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("hi"), int64_t{62}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("hmask"), al_sym("hi")), int64_t{1}),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("hslot"),
                        al_sym("i64"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("+"), al_sym("tc"), int64_t{72704}),
                          sexp(al_sym("shl"), al_sym("hi"), int64_t{4})
                        )
                      )
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1s_fwd_range",
                      al_sym("hslot"),
                      sexp(al_sym("+"), al_sym("hslot"), int64_t{8})
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("hi"), sexp(al_sym("+"), al_sym("hi"), int64_t{1}))
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("rcnt"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-count"))),
            sexp(al_sym("rbuf"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-buf"))),
            sexp(al_sym("ri"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("rbuf"), int64_t{0}),
              sexp(al_sym(">"), al_sym("rcnt"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("ri"), al_sym("rcnt")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("slot_addr"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("rbuf")),
                      al_sym("ri"),
                      int64_t{8},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("slot_addr"), int64_t{1}), int64_t{0}),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1s_fwd_obj",
                    sexp(al_sym("-"), al_sym("slot_addr"), int64_t{1})
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1s_fwd_range",
                    al_sym("slot_addr"),
                    sexp(al_sym("+"), al_sym("slot_addr"), int64_t{8})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("ri"), sexp(al_sym("+"), al_sym("ri"), int64_t{1}))
            )
          )
        )
      )
    )
  );
}

/// Part 14 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 2 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_14() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_fwd_obj",
      sexp(sexp(al_sym("p"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("hdr"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
          ),
          sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248})),
          sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{1}), int64_t{0}),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{8}),
          sexp(
            al_sym("call-void"),
            "rt_w1s_fwd_range",
            sexp(al_sym("+"), al_sym("p"), int64_t{8}),
            sexp(al_sym("+"), al_sym("p"), int64_t{24})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("shr"), int64_t{38306088}, sexp(al_sym("shr"), al_sym("sub"), int64_t{3})),
                int64_t{1}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1s_fwd_range",
              sexp(al_sym("+"), al_sym("p"), int64_t{8}),
              sexp(al_sym("+"), al_sym("p"), int64_t{16})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{32}),
              sexp(
                al_sym("call-void"),
                "rt_w1s_fwd_range",
                sexp(al_sym("+"), al_sym("p"), int64_t{32}),
                sexp(al_sym("+"), al_sym("p"), al_sym("totb"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1s_fwd_range",
                  sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                  sexp(
                    al_sym("+"),
                    al_sym("p"),
                    sexp(
                      al_sym("+"),
                      int64_t{16},
                      sexp(
                        al_sym("shl"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{8}),
                        int64_t{3}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1s_fwd_range",
                    sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                    sexp(al_sym("+"), al_sym("p"), int64_t{24})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sub"), int64_t{232}),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1s_fwd_range",
                      sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                      sexp(al_sym("+"), al_sym("p"), al_sym("totb"))
                    )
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
      "rt_w1s_promote_init_prefix",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("nsz"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size"))),
          sexp(
            al_sym("rb"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_nur_rsv_base")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("re"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_nur_rsv_end")),
              int64_t{0}
            )
          ),
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(
            al_sym("nb"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("ns"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("cur"), al_sym("ns")),
                int64_t{0},
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("+"), sexp(al_sym("-"), al_sym("cur"), al_sym("ns")), int64_t{16383}),
                    int64_t{-16384}
                  ),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("+"), sexp(al_sym("-"), al_sym("cur"), al_sym("ns")), int64_t{4095}),
                    int64_t{-4096}
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("rb"), int64_t{0}),
            sexp(al_sym("!="), al_sym("ns"), al_sym("rb")),
            sexp(al_sym("<"), al_sym("nsz"), int64_t{65536}),
            sexp(
              al_sym("!="),
              sexp(al_sym("tc-load"), al_sym("nursery-end")),
              sexp(al_sym("+"), al_sym("ns"), al_sym("nsz"))
            ),
            sexp(
              al_sym("!="),
              sexp(al_sym("hl-get")),
              sexp(al_sym("+"), al_sym("ns"), al_sym("nsz"))
            ),
            sexp(al_sym("u<"), al_sym("cur"), al_sym("ns")),
            sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("nb"), al_sym("nsz")), al_sym("re")),
            sexp(al_sym("u<"), sexp(al_sym("+"), al_sym("nb"), al_sym("nsz")), al_sym("nb"))
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("old-start")), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("remset-count")), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("gc-major-cnt")), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("gc-bytes-alloc"),
          sexp(
            al_sym("+"),
            sexp(al_sym("tc-load"), al_sym("gc-bytes-alloc")),
            sexp(al_sym("-"), al_sym("cur"), al_sym("ns"))
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_nur_rsv_base")),
          int64_t{0},
          al_sym("nb")
        ),
        sexp(al_sym("tc-store"), al_sym("nursery-start"), al_sym("nb")),
        sexp(
          al_sym("tc-store"),
          al_sym("nursery-end"),
          sexp(
            al_sym("call"),
            "rt_w2s_nursery_soft_init",
            al_sym("ns"),
            al_sym("nb"),
            al_sym("nsz")
          )
        ),
        sexp(al_sym("hp-set"), al_sym("nb")),
        sexp(al_sym("hl-set"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
        sexp(al_sym("call-void"), "rt_w2p_sym_young_clear"),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_freeze_soft_init",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_const_frozen")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("call"), "rt_w1s_promote_init_prefix"), int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_const_frozen")),
          int64_t{0},
          int64_t{1}
        )
      ),
      sexp(al_sym("ret"))
    )
  );
}

/// Part 15 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_15() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_freeze_const_globals",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_const_frozen")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("call"), "rt_w1s_promote_init_prefix"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_const_frozen")),
            int64_t{0},
            int64_t{1}
          ),
          sexp(al_sym("call-void"), "rt_w1s_prefault_nursery"),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
          sexp(
            al_sym("nsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("ne"), al_sym("ns"))
              ),
              sexp(al_sym("-"), al_sym("ne"), al_sym("ns")),
              int64_t{0}
            )
          ),
          sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
          sexp(al_sym("oe"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end"))),
          sexp(
            al_sym("osz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
              ),
              sexp(al_sym("-"), al_sym("oe"), al_sym("os")),
              int64_t{0}
            )
          ),
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_const_globals_start")),
          sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_const_globals_end")),
          sexp(al_sym("sr_cur"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_static_roots_start")),
          sexp(al_sym("sr_end"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_static_roots_end")),
          sexp(al_sym("tv_addr"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_val_t")),
          sexp(
            al_sym("tv"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tv_addr")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("has_tv"),
            al_sym("b1"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("tv"), int64_t{0}),
              sexp(al_sym("!="), al_sym("tv"), int64_t{7})
            )
          ),
          sexp(
            al_sym("bkts0"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u<"), al_sym("cur"), al_sym("end")),
            sexp(al_sym("u<"), al_sym("sr_cur"), al_sym("sr_end")),
            al_sym("has_tv"),
            sexp(al_sym("!="), al_sym("bkts0"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("lp_i"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_perm_lock")),
              sexp(al_sym("lkp_i"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{432}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), int64_t{1}, int64_t{1}),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                sexp(
                  al_sym("cas"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("lp_i")),
                  int64_t{0},
                  int64_t{0},
                  int64_t{1}
                ),
                sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("break")))
              ),
              sexp(al_sym("spin-hint"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("lkp_i")),
              int64_t{0},
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("lkp_i")),
                  int64_t{0}
                ),
                int64_t{1}
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("u<"), al_sym("cur"), al_sym("end")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("v"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                  ),
                  sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("v"), int64_t{7}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("tg"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("v"), int64_t{7})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("fv"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_w1s_freeze_val_nolock",
                          al_sym("v"),
                          int64_t{0},
                          al_sym("ns"),
                          al_sym("nsz"),
                          al_sym("os"),
                          al_sym("osz")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("fv"), al_sym("v")),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{0},
                        al_sym("fv")
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{8}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("u<"), al_sym("sr_cur"), al_sym("sr_end")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("sv"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("sr_cur")),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("stg"), al_sym("i64"), sexp(al_sym("and"), al_sym("sv"), int64_t{7}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("stg"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("sv"), int64_t{7})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("fsv"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_w1s_freeze_val_nolock",
                          al_sym("sv"),
                          int64_t{0},
                          al_sym("ns"),
                          al_sym("nsz"),
                          al_sym("os"),
                          al_sym("osz")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("fsv"), al_sym("sv")),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("sr_cur")),
                        int64_t{0},
                        al_sym("fsv")
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("sr_cur"), sexp(al_sym("+"), al_sym("sr_cur"), int64_t{8}))
            ),
            sexp(
              al_sym("if"),
              al_sym("has_tv"),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ftv"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_w1s_freeze_val_nolock",
                      al_sym("tv"),
                      int64_t{0},
                      al_sym("ns"),
                      al_sym("nsz"),
                      al_sym("os"),
                      al_sym("osz")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("ftv"), al_sym("tv")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tv_addr")),
                    int64_t{0},
                    al_sym("ftv")
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("bkts0"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("bend0"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("bkts0"), int64_t{131072})
                  ),
                  sexp(al_sym("bp0"), al_sym("i64"), al_sym("bkts0"))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("u<"), al_sym("bp0"), al_sym("bend0")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("sc0"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bp0")), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("sc0"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("pa0"), al_sym("i64"), al_sym("bp0"))),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("!="), al_sym("sc0"), int64_t{0}),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("snxt0"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sc0"), int64_t{24})),
                                  int64_t{0}
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("sc0"), al_sym("ns")), al_sym("nsz")),
                                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("sc0"), al_sym("os")), al_sym("osz"))
                              ),
                              sexp(
                                al_sym("let*"),
                                sexp(
                                  sexp(
                                    al_sym("fv0"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("call"),
                                      "rt_w1s_freeze_val_nolock",
                                      sexp(al_sym("or"), al_sym("sc0"), int64_t{5}),
                                      int64_t{0},
                                      al_sym("ns"),
                                      al_sym("nsz"),
                                      al_sym("os"),
                                      al_sym("osz")
                                    )
                                  ),
                                  sexp(al_sym("mv0"), al_sym("i64"), sexp(al_sym("and"), al_sym("fv0"), int64_t{-8}))
                                ),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("pa0")),
                                  int64_t{0},
                                  al_sym("mv0")
                                ),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("mv0"), int64_t{24})),
                                  int64_t{0},
                                  al_sym("snxt0")
                                ),
                                sexp(al_sym("set!"), al_sym("pa0"), sexp(al_sym("+"), al_sym("mv0"), int64_t{24}))
                              ),
                              sexp(al_sym("set!"), al_sym("pa0"), sexp(al_sym("+"), al_sym("sc0"), int64_t{24}))
                            ),
                            sexp(al_sym("set!"), al_sym("sc0"), al_sym("snxt0"))
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("bp0"), sexp(al_sym("+"), al_sym("bp0"), int64_t{8}))
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("lkp_i")),
              int64_t{0},
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("lkp_i")),
                  int64_t{0}
                ),
                int64_t{-2}
              )
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("lp_i")),
              int64_t{0},
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w1s_fwd_all_roots"),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("has_heap_sym"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("prev_addr"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{104})),
            sexp(al_sym("sym_cur"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("weak-sym-head")))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("sym_cur"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nxt"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sym_cur"), int64_t{24})),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("sym_cur"), al_sym("ns")), al_sym("nsz")),
                  sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("sym_cur"), al_sym("os")), al_sym("osz"))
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
                        sexp(al_sym("i64->ptr"), al_sym("sym_cur")),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{1}), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("moved"), al_sym("i64"), sexp(al_sym("-"), al_sym("hdr"), int64_t{1}))),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("prev_addr")),
                        int64_t{0},
                        al_sym("moved")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("moved"), int64_t{24})),
                        int64_t{0},
                        al_sym("nxt")
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("prev_addr"),
                        sexp(al_sym("+"), al_sym("moved"), int64_t{24})
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("has_heap_sym"), int64_t{1}),
                      sexp(
                        al_sym("set!"),
                        al_sym("prev_addr"),
                        sexp(al_sym("+"), al_sym("sym_cur"), int64_t{24})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("prev_addr"),
                  sexp(al_sym("+"), al_sym("sym_cur"), int64_t{24})
                )
              ),
              sexp(al_sym("set!"), al_sym("sym_cur"), al_sym("nxt"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("bkts"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("bend"), al_sym("i64"), sexp(al_sym("+"), al_sym("bkts"), int64_t{131072})),
                sexp(al_sym("bp"), al_sym("i64"), al_sym("bkts"))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("u<"), al_sym("bp"), al_sym("bend")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("sc"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("sc"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("pa"), al_sym("i64"), al_sym("bp"))),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("!="), al_sym("sc"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("snxt"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sc"), int64_t{24})),
                                int64_t{0}
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("sc"), al_sym("ns")), al_sym("nsz")),
                              sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("sc"), al_sym("os")), al_sym("osz"))
                            ),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("hdr"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sc")), int64_t{0})
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{1}), int64_t{0}),
                                sexp(
                                  al_sym("let"),
                                  sexp(sexp(al_sym("moved"), al_sym("i64"), sexp(al_sym("-"), al_sym("hdr"), int64_t{1}))),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("pa")),
                                    int64_t{0},
                                    al_sym("moved")
                                  ),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("moved"), int64_t{24})),
                                    int64_t{0},
                                    al_sym("snxt")
                                  ),
                                  sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("+"), al_sym("moved"), int64_t{24}))
                                ),
                                sexp(
                                  al_sym("progn"),
                                  sexp(al_sym("set!"), al_sym("has_heap_sym"), int64_t{1}),
                                  sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("+"), al_sym("sc"), int64_t{24}))
                                )
                              )
                            ),
                            sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("+"), al_sym("sc"), int64_t{24}))
                          ),
                          sexp(al_sym("set!"), al_sym("sc"), al_sym("snxt"))
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("bp"), sexp(al_sym("+"), al_sym("bp"), int64_t{8}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("has_heap_sym"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_w2p_sym_young_clear")
              )
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_const_frozen")),
          int64_t{0},
          int64_t{1}
        )
      )
    )
  );
}

/// Part 16 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 6 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_16() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_sigaction_ign_pipe",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sa"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32}))),
        sexp(al_sym("memset"), al_sym("sa"), int64_t{0}, int64_t{32}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("sa"), int64_t{0}, int64_t{1}),
        sexp(
          al_sym("sys-void"),
          al_sym("rt_sigaction"),
          int64_t{13},
          sexp(al_sym("ptr->i64"), al_sym("sa")),
          int64_t{0},
          int64_t{8}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_sig_dfl_child",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("apple"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("sa"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32}))),
            sexp(al_sym("memset"), al_sym("sa"), int64_t{0}, int64_t{32}),
            sexp(
              al_sym("sys-void"),
              al_sym("rt_sigaction"),
              int64_t{13},
              sexp(al_sym("ptr->i64"), al_sym("sa")),
              int64_t{0},
              int64_t{8}
            ),
            sexp(
              al_sym("sys-void"),
              al_sym("rt_sigaction"),
              int64_t{25},
              sexp(al_sym("ptr->i64"), al_sym("sa")),
              int64_t{0},
              int64_t{8}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_init_main_stk",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("call"), "rt_pal_stack_limit"))),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_main_stk_limit")),
              int64_t{0},
              al_sym("lim")
            ),
            sexp(al_sym("tc-store"), al_sym("stack-limit"), al_sym("lim")),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("rlim"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("getrlimit"),
                  int64_t{3},
                  sexp(al_sym("ptr->i64"), al_sym("rlim"))
                )
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("!="), al_sym("rc"), int64_t{0}), sexp(al_sym("ret"))),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("slim0"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("rlim"), int64_t{0})
                ),
                sexp(
                  al_sym("slim"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("slim0"), int64_t{1073741824}),
                    int64_t{1073741824},
                    al_sym("slim0")
                  )
                ),
                sexp(
                  al_sym("envp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_envp")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("envp")),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("set!"), al_sym("envp"), sexp(al_sym("+"), al_sym("envp"), int64_t{8}))
              ),
              sexp(al_sym("set!"), al_sym("envp"), sexp(al_sym("+"), al_sym("envp"), int64_t{8})),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("execfn"), al_sym("i64"), int64_t{0})),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("atype"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("envp")),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("aval"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("envp")),
                          int64_t{8}
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("envp"), sexp(al_sym("+"), al_sym("envp"), int64_t{16})),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("atype"), int64_t{31}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("execfn"), al_sym("aval")),
                        sexp(al_sym("break"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("atype"), int64_t{0}),
                      sexp(al_sym("break"))
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("top"), al_sym("i64"), int64_t{0})),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("execfn"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("p"), al_sym("i64"), al_sym("execfn"))),
                        sexp(
                          al_sym("while"),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
                            ),
                            int64_t{0}
                          ),
                          sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
                        ),
                        sexp(al_sym("set!"), al_sym("top"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("top"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_argv")),
                          int64_t{0}
                        ),
                        sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("slim"), int64_t{2}), int64_t{16384})
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("top"),
                    sexp(al_sym("and"), sexp(al_sym("+"), al_sym("top"), int64_t{4103}), int64_t{-4096})
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("bot"), al_sym("i64"), sexp(al_sym("-"), al_sym("top"), al_sym("slim"))),
                      sexp(
                        al_sym("rsv"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("u<"), al_sym("slim"), int64_t{1048576}),
                          sexp(al_sym("shr"), al_sym("slim"), int64_t{2}),
                          int64_t{262144}
                        )
                      ),
                      sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("+"), al_sym("bot"), al_sym("rsv"))),
                      sexp(
                        al_sym("argv0"),
                        al_sym("i64"),
                        sexp(
                          al_sym("-"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_argv")),
                            int64_t{0}
                          ),
                          int64_t{8}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("lim"), al_sym("argv0")),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_main_stk_limit")),
                          int64_t{0},
                          al_sym("lim")
                        ),
                        sexp(al_sym("tc-store"), al_sym("stack-limit"), al_sym("lim"))
                      )
                    )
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
      "rt_b_cli_args",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{1}),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("load"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_user_cli_list")),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sys_argv",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{1}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("argc"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_argc")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("argv_base"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_argv")),
              int64_t{0}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("-"), al_sym("argc"), int64_t{1})),
          sexp(al_sym("acc"), al_sym("val"), sexp(nullptr))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">="), al_sym("i"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("cstr"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("argv_base")),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("s"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_w1s_str_from_cstr", al_sym("cstr"))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("s"), al_sym("acc"))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), al_sym("acc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sys_time_ns",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{1}),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("tot"), al_sym("i64"), sexp(al_sym("call"), "rt_pal_clock_ns"))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("tot"), int64_t{0}),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("tot"), int64_t{3}), int64_t{3}),
                  al_sym("tot")
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("tot"), int64_t{3}))
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("call-rt"), "rt_u64_to_val", al_sym("tot")))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("clock_gettime"),
                  int64_t{1},
                  sexp(al_sym("ptr->i64"), al_sym("ts"))
                )
              ),
              sexp(
                al_sym("sec"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ts"), int64_t{0})
              ),
              sexp(
                al_sym("nsec"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ts"), int64_t{8})
              ),
              sexp(
                al_sym("tot"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("*"), al_sym("sec"), int64_t{1000000000}), al_sym("nsec"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("tot"), int64_t{0}),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("tot"), int64_t{3}), int64_t{3}),
                  al_sym("tot")
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("tot"), int64_t{3}))
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("call-rt"), "rt_u64_to_val", al_sym("tot")))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sys_wall_seconds",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{1}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{0}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{8}, int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("clock_gettime"),
                int64_t{0},
                sexp(al_sym("ptr->i64"), al_sym("ts"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sec"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ts"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("sec"), int64_t{0}),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("sec"), int64_t{3}), int64_t{3}),
                  al_sym("sec")
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("sec"), int64_t{3}))
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
          )
        )
      )
    )
  );
}

/// Part 17 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: bounded old-gen VA ring cap helpers.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b_part_17() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_env_old_va_cap",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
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
          sexp(al_sym("idx"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("envp"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ent"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("envp")),
                  al_sym("idx"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ent"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ent")))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{0})
                    ),
                    int64_t{65}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{1})
                    ),
                    int64_t{76}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{2})
                    ),
                    int64_t{73}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{3})
                    ),
                    int64_t{69}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{4})
                    ),
                    int64_t{78}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{5})
                    ),
                    int64_t{95}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{6})
                    ),
                    int64_t{79}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{7})
                    ),
                    int64_t{76}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{8})
                    ),
                    int64_t{68}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{9})
                    ),
                    int64_t{95}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{10})
                    ),
                    int64_t{86}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{11})
                    ),
                    int64_t{65}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{12})
                    ),
                    int64_t{95}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{13})
                    ),
                    int64_t{67}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{14})
                    ),
                    int64_t{65}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{15})
                    ),
                    int64_t{80}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{16})
                    ),
                    int64_t{61}
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("k"), al_sym("i64"), int64_t{17}),
                    sexp(al_sym("v"), al_sym("i64"), int64_t{0}),
                    sexp(al_sym("ndig"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("ch"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), al_sym("k"))
                          )
                        )
                      ),
                      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ch"), int64_t{0}), sexp(al_sym("break"))),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("<"), al_sym("ch"), int64_t{48}),
                          sexp(al_sym(">"), al_sym("ch"), int64_t{57})
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("ndig"), int64_t{0}),
                          sexp(al_sym("break"))
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("ndig"), sexp(al_sym("+"), al_sym("ndig"), int64_t{1})),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u<"), al_sym("v"), int64_t{1073741824}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("nv"),
                              al_sym("i64"),
                              sexp(
                                al_sym("+"),
                                sexp(
                                  al_sym("+"),
                                  sexp(al_sym("shl"), al_sym("v"), int64_t{3}),
                                  sexp(al_sym("shl"), al_sym("v"), int64_t{1})
                                ),
                                sexp(al_sym("-"), al_sym("ch"), int64_t{48})
                              )
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("v"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("u>"), al_sym("nv"), int64_t{1073741824}),
                              int64_t{1073741824},
                              al_sym("nv")
                            )
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("ndig"), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("v"), int64_t{0}),
                      sexp(al_sym("ret"), int64_t{0}),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("v0"),
                            al_sym("i64"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("u<"), al_sym("v"), int64_t{65536}),
                              int64_t{65536},
                              al_sym("v")
                            )
                          ),
                          sexp(
                            al_sym("v1"),
                            al_sym("i64"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("v0"), int64_t{16383}), int64_t{-16384}),
                              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("v0"), int64_t{4095}), int64_t{-4096})
                            )
                          )
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("u>"), al_sym("v1"), int64_t{1073741824}),
                            int64_t{1073741824},
                            al_sym("v1")
                          )
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), int64_t{-1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_ring_cap",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), sexp(al_sym("call"), "rt_w1s_max_heap_cap"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("rl"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(
            al_sym("as_inf"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("sys"),
                  al_sym("prlimit64"),
                  int64_t{0},
                  int64_t{9},
                  int64_t{0},
                  sexp(al_sym("ptr->i64"), al_sym("rl"))
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("rl"), int64_t{0}),
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("da_inf"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("as_inf"), int64_t{0}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("sys"),
                    al_sym("prlimit64"),
                    int64_t{0},
                    int64_t{2},
                    int64_t{0},
                    sexp(al_sym("ptr->i64"), al_sym("rl"))
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("rl"), int64_t{0}),
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0}
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("da_inf"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ev"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_env_old_va_cap"))),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("ev"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("ev"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("semi"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_semi_size")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("semi"), int64_t{0}),
            sexp(al_sym("u>="), al_sym("semi"), int64_t{33554432})
          ),
          sexp(al_sym("ret"), int64_t{1073741824})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("scaled"), al_sym("i64"), sexp(al_sym("shl"), al_sym("semi"), int64_t{4})),
            sexp(
              al_sym("c0"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("scaled"), int64_t{4194304}),
                int64_t{4194304},
                al_sym("scaled")
              )
            ),
            sexp(
              al_sym("c1"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("c0"), int64_t{16383}), int64_t{-16384}),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("c0"), int64_t{4095}), int64_t{-4096})
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("c1"), int64_t{1073741824}),
              int64_t{1073741824},
              al_sym("c1")
            )
          )
        )
      )
    )
  );
}

/// Assembles the gc-arena-routines-b Alien-S v2 routine bundle by appending its 17 decomposed parts.
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_b() {
  return al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(xa_air_rt_w1s_gc_arena_routines_b_part_01(), xa_air_rt_w1s_gc_arena_routines_b_part_02()), xa_air_rt_w1s_gc_arena_routines_b_part_03()), xa_air_rt_w1s_gc_arena_routines_b_part_04()), xa_air_rt_w1s_gc_arena_routines_b_part_05()), xa_air_rt_w1s_gc_arena_routines_b_part_06()), xa_air_rt_w1s_gc_arena_routines_b_part_07()), xa_air_rt_w1s_gc_arena_routines_b_part_08()), xa_air_rt_w1s_gc_arena_routines_b_part_09()), xa_air_rt_w1s_gc_arena_routines_b_part_10()), xa_air_rt_w1s_gc_arena_routines_b_part_11()), xa_air_rt_w1s_gc_arena_routines_b_part_12()), xa_air_rt_w1s_gc_arena_routines_b_part_13()), xa_air_rt_w1s_gc_arena_routines_b_part_14()), xa_air_rt_w1s_gc_arena_routines_b_part_15()), xa_air_rt_w1s_gc_arena_routines_b_part_16()), xa_air_rt_w1s_gc_arena_routines_b_part_17());
}

/// Part 1 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 5 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_lisp_io_routines_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_str_join_rev",
      sexp(sexp(al_sym("rchunks"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("rchunks")), int64_t{7}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("tot"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("cnt"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("cur"), al_sym("val"), al_sym("rchunks"))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
            int64_t{1}
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("s"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
                  ),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("tot"),
              sexp(
                al_sym("+"),
                al_sym("tot"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
                  ),
                  int64_t{8}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
                ),
                int64_t{16}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cnt"), int64_t{1}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("rchunks")), int64_t{1})
              ),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("tot"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("tot"))),
            sexp(al_sym("wp"), al_sym("i64"), al_sym("tot")),
            sexp(al_sym("c2"), al_sym("val"), al_sym("rchunks"))
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("c2")), int64_t{7}),
              int64_t{1}
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("s"),
                  al_sym("val"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("c2")), int64_t{1})
                    ),
                    int64_t{8}
                  )
                ),
                sexp(
                  al_sym("so"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
                ),
                sexp(
                  al_sym("slen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("so")), int64_t{8})
                )
              ),
              sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("-"), al_sym("wp"), al_sym("slen"))),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("slen"), int64_t{0}),
                sexp(
                  al_sym("memcpy"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                      int64_t{16},
                      al_sym("wp")
                    )
                  ),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("so"), int64_t{16})),
                  al_sym("slen")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("c2"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("c2")), int64_t{1})
                  ),
                  int64_t{16}
                )
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_pl_unesc",
      sexp(
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("beg"), al_sym("i64")),
        sexp(al_sym("end_i"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("raw_len"),
            al_sym("i64"),
            sexp(al_sym("-"), al_sym("end_i"), al_sym("beg"))
          ),
          sexp(
            al_sym("out"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_str_alloc", al_sym("raw_len"))
          ),
          sexp(
            al_sym("si"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{2}),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("di"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
              int64_t{16}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), al_sym("beg")),
          sexp(al_sym("wp"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("end_i")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("si")), al_sym("i"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("c"), int64_t{92}),
                sexp(al_sym("<"), al_sym("i"), al_sym("end_i"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ec"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("si")), al_sym("i"))
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("ec"), int64_t{110}),
                  sexp(al_sym("set!"), al_sym("c"), int64_t{10}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("ec"), int64_t{116}),
                    sexp(al_sym("set!"), al_sym("c"), int64_t{9}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("ec"), int64_t{114}),
                      sexp(al_sym("set!"), al_sym("c"), int64_t{13}),
                      sexp(al_sym("set!"), al_sym("c"), al_sym("ec"))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("di")),
              al_sym("wp"),
              sexp(al_sym("trunc"), al_sym("i8"), al_sym("c"))
            ),
            sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("+"), al_sym("wp"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("oo"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("oo")),
            int64_t{8},
            al_sym("wp")
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
            al_sym("wp"),
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
          )
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_pl_is_fl",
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
        al_sym("let"),
        sexp(
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(
            al_sym("c0"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("buf")), int64_t{0})
            )
          ),
          sexp(al_sym("has_dot_exp"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("c0"), int64_t{45}),
            sexp(al_sym("=="), al_sym("c0"), int64_t{43})
          ),
          sexp(al_sym("set!"), al_sym("i"), int64_t{1})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("d0"), al_sym("i64"), al_sym("i"))),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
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
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("buf")), al_sym("i"))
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
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("i"), al_sym("d0")),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("<"), al_sym("i"), al_sym("n")),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("buf")), al_sym("i"))
                ),
                int64_t{46}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("d1"), al_sym("i64"), al_sym("i"))),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("n")),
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
                            sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("buf")), al_sym("i"))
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
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("i"), al_sym("d1")),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(al_sym("set!"), al_sym("has_dot_exp"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("<"), al_sym("i"), al_sym("n")),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("buf")), al_sym("i"))
                  ),
                  int64_t{32}
                ),
                int64_t{101}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("i"), al_sym("n")),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ec"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("buf")), al_sym("i"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("ec"), int64_t{45}),
                    sexp(al_sym("=="), al_sym("ec"), int64_t{43})
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("d2"), al_sym("i64"), al_sym("i"))),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("n")),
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
                            sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("buf")), al_sym("i"))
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
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("i"), al_sym("d2")),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(al_sym("set!"), al_sym("has_dot_exp"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("i"), al_sym("n")),
              sexp(al_sym("!="), al_sym("has_dot_exp"), int64_t{0})
            ),
            sexp(al_sym("ret"), int64_t{1}),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_pl_cache_syms",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("s0"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_quote"))
          ),
          sexp(
            al_sym("s1"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_qq"))
          ),
          sexp(
            al_sym("s2"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_unq"))
          ),
          sexp(
            al_sym("s3"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_unqs"))
          ),
          sexp(
            al_sym("s4"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_dot"))
          ),
          sexp(
            al_sym("s5"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_veclit"))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69752})),
          int64_t{0},
          al_sym("s0")
        ),
        sexp(
          al_sym("store"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69760})),
          int64_t{0},
          al_sym("s1")
        ),
        sexp(
          al_sym("store"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69768})),
          int64_t{0},
          al_sym("s2")
        ),
        sexp(
          al_sym("store"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69776})),
          int64_t{0},
          al_sym("s3")
        ),
        sexp(
          al_sym("store"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69784})),
          int64_t{0},
          al_sym("s4")
        ),
        sexp(
          al_sym("store"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69792})),
          int64_t{0},
          al_sym("s5")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_pl_err",
      sexp(sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("av"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
        sexp(al_sym("store"), al_sym("val"), al_sym("av"), int64_t{0}, al_sym("msg")),
        sexp(al_sym("call-void"), "rt_b_error", int64_t{1}, al_sym("av")),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Part 2 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 1 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_lisp_io_routines_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_pl_err_suffix",
      sexp(
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("idx_in"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64")),
        sexp(al_sym("msg"), al_sym("val"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("idx"), al_sym("i64"), al_sym("idx_in")),
          sexp(
            al_sym("delim_p"),
            al_sym("i64"),
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1s_pl_delim"))
          ),
          sexp(
            al_sym("is_sb"),
            al_sym("b1"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("idx"), al_sym("slen")),
          sexp(al_sym("if"), al_sym("is_sb"), sexp(al_sym("call-void"), "rt_w1s_sb_tick")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("base_p"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{2}),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("base_p")),
                    al_sym("idx")
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("c"), int64_t{59}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nl"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sar"),
                      sexp(
                        al_sym("val->i64"),
                        sexp(
                          al_sym("call"),
                          "rt_w1d_find_byte_short",
                          sexp(al_sym("i64->ptr"), al_sym("base_p")),
                          sexp(al_sym("+"), al_sym("idx"), int64_t{1}),
                          al_sym("slen"),
                          int64_t{10}
                        )
                      ),
                      int64_t{3}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("idx"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("nl"), int64_t{0}),
                    al_sym("slen"),
                    sexp(al_sym("+"), al_sym("nl"), int64_t{1})
                  )
                ),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("c"), int64_t{34}),
                sexp(al_sym("=="), al_sym("c"), int64_t{124})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("term"), al_sym("i64"), al_sym("c")),
                  sexp(al_sym("j"), al_sym("i64"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), al_sym("slen")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("ch"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("base_p")),
                            al_sym("j")
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("ch"), al_sym("term")),
                      sexp(al_sym("break"))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("ch"), int64_t{92}),
                      sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{2})),
                      sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("j"), al_sym("slen")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("term"), int64_t{34}),
                      sexp(al_sym("call-void"), "rt_w1s_pl_err", sexp(al_sym("data"), "rt_d_w1s_pl_ustr")),
                      sexp(al_sym("call-void"), "rt_w1s_pl_err", sexp(al_sym("data"), "rt_d_w1s_pl_ubar"))
                    ),
                    sexp(al_sym("ret"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("j"), int64_t{1})),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("c"), int64_t{44}),
                sexp(al_sym("<"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}), al_sym("slen")),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("base_p")),
                      sexp(al_sym("+"), al_sym("idx"), int64_t{1})
                    )
                  ),
                  int64_t{64}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("idx"), int64_t{2})),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("delim_p")),
                    al_sym("c")
                  )
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("idx"), int64_t{1})),
                sexp(al_sym("continue"))
              )
            ),
            sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("idx"), int64_t{1})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("idx"), al_sym("slen")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ch"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("base_p")),
                        al_sym("idx")
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("delim_p")),
                        al_sym("ch")
                      )
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("break"))
                ),
                sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}))
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w1s_pl_err", al_sym("msg")),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Part 3 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: oversized `rt_w1s_parse_lisp_core` factored via xa-air-rt-w1s-rt-w1s-parse-lisp-core-form.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_lisp_io_routines_part_03() {
  return al_list(xa_air_rt_w1s_rt_w1s_parse_lisp_core_form());
}

/// Part 4 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 8 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_lisp_io_routines_part_04() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_parse_lisp",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), sexp(al_sym("entry"), "rt_parse_lisp_val")),
      sexp(al_sym("tailcall"), "rt_w1s_parse_lisp_core", al_sym("s"), int64_t{1})
    ),
    sexp(
      al_sym("routine"),
      "rt_parse_lisp",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("tailcall"), "rt_w1s_parse_lisp_core", al_sym("s"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_spaces",
      sexp(sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("n"), int64_t{0}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("s"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("n")))),
        sexp(
          al_sym("memset"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
              int64_t{16}
            )
          ),
          int64_t{32},
          al_sym("n")
        ),
        sexp(al_sym("ret"), al_sym("s"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_list_len",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1})),
          sexp(
            al_sym("set!"),
            al_sym("cur"),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
                int64_t{16}
              )
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("n"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_proper_list_p",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
          sexp(
            al_sym("set!"),
            al_sym("cur"),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
                int64_t{16}
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("cur"), int64_t{7}),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_args_list",
      sexp(sexp(al_sym("forms"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("forms")), int64_t{7}),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("args"), al_sym("val"), sexp(al_sym("call"), "rt_b_car", al_sym("forms"))),
          sexp(al_sym("rest"), al_sym("val"), sexp(al_sym("call"), "rt_b_cdr", al_sym("forms")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("rest")), int64_t{7}),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_w1s_proper_list_p", al_sym("args")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_cli_args")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("ret"), al_sym("args"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_fmt_prog_push_rev",
      sexp(
        sexp(al_sym("items"), al_sym("val")),
        sexp(al_sym("ind"), al_sym("i64")),
        sexp(al_sym("sep"), al_sym("val")),
        sexp(al_sym("stk"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("r"), al_sym("val"), sexp(al_sym("call"), "rt_b_reverse", al_sym("items"))),
          sexp(al_sym("acc"), al_sym("val"), al_sym("stk"))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("r")), int64_t{7}),
            int64_t{1}
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("itm"), al_sym("val"), sexp(al_sym("call"), "rt_b_car", al_sym("r"))),
              sexp(
                al_sym("job_val"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_b_cons",
                  al_sym("itm"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("ind"), int64_t{3}))
                )
              ),
              sexp(
                al_sym("job"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_b_cons",
                  sexp(al_sym("i64->val"), int64_t{8}),
                  al_sym("job_val")
                )
              ),
              sexp(
                al_sym("sep_val"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_b_cons", al_sym("sep"), sexp(al_sym("i64->val"), int64_t{0}))
              ),
              sexp(
                al_sym("sep_job"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_b_cons",
                  sexp(al_sym("i64->val"), int64_t{0}),
                  al_sym("sep_val")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(
                al_sym("call"),
                "rt_b_cons",
                al_sym("sep_job"),
                sexp(al_sym("call"), "rt_b_cons", al_sym("job"), al_sym("acc"))
              )
            ),
            sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("call"), "rt_b_cdr", al_sym("r")))
          )
        ),
        sexp(al_sym("ret"), al_sym("acc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_fmt_flat_list",
      sexp(sexp(al_sym("xs"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("acc"), al_sym("val"), sexp(nullptr)),
          sexp(al_sym("cur"), al_sym("val"), al_sym("xs"))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
            int64_t{1}
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("el"), al_sym("val"), sexp(al_sym("call"), "rt_b_car", al_sym("cur"))),
              sexp(
                al_sym("s"),
                al_sym("val"),
                sexp(al_sym("call-rt"), "rt_b_format_sexp", al_sym("el"))
              ),
              sexp(al_sym("nxt"), al_sym("val"), sexp(al_sym("call"), "rt_b_cdr", al_sym("cur")))
            ),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("s"), al_sym("acc"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("nxt")), int64_t{7}),
                int64_t{1}
              ),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(al_sym("call"), "rt_b_cons", sexp(al_sym("data"), "rt_d_sp"), al_sym("acc"))
              )
            ),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1s_str_join_rev", al_sym("acc"))
      )
    )
  );
}

/// Part 5 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 1 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_lisp_io_routines_part_05() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_fmt_one_form",
      sexp(sexp(al_sym("form"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("k_defun"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_defun_k"))
          ),
          sexp(
            al_sym("k_let"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_let_k"))
          ),
          sexp(
            al_sym("k_if"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_if_k"))
          ),
          sexp(
            al_sym("k_list"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_list_k"))
          ),
          sexp(
            al_sym("k_catch"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_catch_k"))
          ),
          sexp(
            al_sym("k_while"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_while_k"))
          ),
          sexp(
            al_sym("k_progn"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_progn_k"))
          ),
          sexp(
            al_sym("k_and"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_and_k"))
          ),
          sexp(
            al_sym("k_or"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w1s_or_k"))
          ),
          sexp(
            al_sym("init_pair"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_cons", al_sym("form"), sexp(al_sym("i64->val"), int64_t{0}))
          ),
          sexp(
            al_sym("init_job"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_b_cons",
              sexp(al_sym("i64->val"), int64_t{8}),
              al_sym("init_pair")
            )
          ),
          sexp(
            al_sym("stk"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_cons", al_sym("init_job"), sexp(nullptr))
          ),
          sexp(al_sym("out"), al_sym("val"), sexp(nullptr))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("stk")), int64_t{7}),
            int64_t{1}
          ),
          sexp(al_sym("call-void"), "rt_w1s_sb_tick"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("top"), al_sym("val"), sexp(al_sym("call"), "rt_b_car", al_sym("stk"))),
              sexp(al_sym("rem"), al_sym("val"), sexp(al_sym("call"), "rt_b_cdr", al_sym("stk"))),
              sexp(
                al_sym("tag"),
                al_sym("i64"),
                sexp(
                  al_sym("sar"),
                  sexp(al_sym("val->i64"), sexp(al_sym("call"), "rt_b_car", al_sym("top"))),
                  int64_t{3}
                )
              ),
              sexp(al_sym("payload"), al_sym("val"), sexp(al_sym("call"), "rt_b_cdr", al_sym("top"))),
              sexp(al_sym("v"), al_sym("val"), sexp(al_sym("call"), "rt_b_car", al_sym("payload"))),
              sexp(
                al_sym("ind"),
                al_sym("i64"),
                sexp(
                  al_sym("sar"),
                  sexp(al_sym("val->i64"), sexp(al_sym("call"), "rt_b_cdr", al_sym("payload"))),
                  int64_t{3}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("stk"), al_sym("rem")),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tag"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("out"),
                sexp(al_sym("call"), "rt_b_cons", al_sym("v"), al_sym("out"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{7}),
                    int64_t{1}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_w1s_proper_list_p", al_sym("v")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("out"),
                  sexp(
                    al_sym("call"),
                    "rt_b_cons",
                    sexp(al_sym("call-rt"), "rt_b_format_sexp", al_sym("v")),
                    al_sym("out")
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("hd"), al_sym("val"), sexp(al_sym("call"), "rt_b_car", al_sym("v"))),
                    sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_list_len", al_sym("v"))),
                    sexp(al_sym("handled"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("val->i64"), al_sym("hd")),
                        sexp(al_sym("val->i64"), al_sym("k_defun"))
                      ),
                      sexp(al_sym(">="), al_sym("n"), int64_t{4})
                    ),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("nm"),
                          al_sym("val"),
                          sexp(
                            al_sym("call-rt"),
                            "rt_b_format_sexp",
                            sexp(al_sym("call"), "rt_b_cadr", al_sym("v"))
                          )
                        ),
                        sexp(
                          al_sym("ps"),
                          al_sym("val"),
                          sexp(al_sym("call"), "rt_b_cadr", sexp(al_sym("call"), "rt_b_cdr", al_sym("v")))
                        ),
                        sexp(
                          al_sym("body"),
                          al_sym("val"),
                          sexp(al_sym("call"), "rt_b_cddr", sexp(al_sym("call"), "rt_b_cdr", al_sym("v")))
                        ),
                        sexp(
                          al_sym("pstr"),
                          al_sym("val"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("ps")), int64_t{7}),
                            sexp(al_sym("data"), "rt_d_w1s_fp_empty_p"),
                            sexp(al_sym("call-rt"), "rt_b_format_sexp", al_sym("ps"))
                          )
                        ),
                        sexp(
                          al_sym("hdr"),
                          al_sym("val"),
                          sexp(
                            al_sym("call"),
                            "rt_str_append2",
                            sexp(
                              al_sym("call"),
                              "rt_str_append2",
                              sexp(al_sym("data"), "rt_d_lparen"),
                              sexp(al_sym("data"), "rt_d_w1s_fp_defun_p")
                            ),
                            sexp(
                              al_sym("call"),
                              "rt_str_append2",
                              al_sym("nm"),
                              sexp(al_sym("call"), "rt_str_append2", sexp(al_sym("data"), "rt_d_sp"), al_sym("pstr"))
                            )
                          )
                        ),
                        sexp(
                          al_sym("bflat"),
                          al_sym("val"),
                          sexp(al_sym("call"), "rt_w1s_fmt_flat_list", al_sym("body"))
                        ),
                        sexp(
                          al_sym("flat"),
                          al_sym("val"),
                          sexp(
                            al_sym("call"),
                            "rt_str_append2",
                            al_sym("hdr"),
                            sexp(
                              al_sym("call"),
                              "rt_str_append2",
                              sexp(al_sym("data"), "rt_d_sp"),
                              sexp(
                                al_sym("call"),
                                "rt_str_append2",
                                al_sym("bflat"),
                                sexp(al_sym("data"), "rt_d_rparen")
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("flen"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("flat")), int64_t{2})
                            ),
                            int64_t{8}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<="), sexp(al_sym("+"), al_sym("flen"), al_sym("ind")), int64_t{88}),
                        sexp(
                          al_sym("set!"),
                          al_sym("out"),
                          sexp(al_sym("call"), "rt_b_cons", al_sym("flat"), al_sym("out"))
                        ),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(al_sym("nind"), al_sym("i64"), sexp(al_sym("+"), al_sym("ind"), int64_t{2})),
                            sexp(
                              al_sym("pad"),
                              al_sym("val"),
                              sexp(
                                al_sym("call"),
                                "rt_str_append2",
                                sexp(al_sym("data"), "rt_d_nl"),
                                sexp(al_sym("call"), "rt_w1s_spaces", al_sym("nind"))
                              )
                            ),
                            sexp(
                              al_sym("rp_job"),
                              al_sym("val"),
                              sexp(
                                al_sym("call"),
                                "rt_b_cons",
                                sexp(al_sym("i64->val"), int64_t{0}),
                                sexp(
                                  al_sym("call"),
                                  "rt_b_cons",
                                  sexp(al_sym("data"), "rt_d_rparen"),
                                  sexp(al_sym("i64->val"), int64_t{0})
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("stk"),
                            sexp(
                              al_sym("call"),
                              "rt_w1s_fmt_prog_push_rev",
                              al_sym("body"),
                              al_sym("nind"),
                              al_sym("pad"),
                              sexp(al_sym("call"), "rt_b_cons", al_sym("rp_job"), al_sym("stk"))
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("out"),
                            sexp(al_sym("call"), "rt_b_cons", al_sym("hdr"), al_sym("out"))
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("handled"), int64_t{1})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("handled"), int64_t{0}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("flat"),
                          al_sym("val"),
                          sexp(al_sym("call-rt"), "rt_b_format_sexp", al_sym("v"))
                        ),
                        sexp(
                          al_sym("flen"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("flat")), int64_t{2})
                            ),
                            int64_t{8}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<="), sexp(al_sym("+"), al_sym("flen"), al_sym("ind")), int64_t{88}),
                        sexp(
                          al_sym("set!"),
                          al_sym("out"),
                          sexp(al_sym("call"), "rt_b_cons", al_sym("flat"), al_sym("out"))
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("rp_job"),
                              al_sym("val"),
                              sexp(
                                al_sym("call"),
                                "rt_b_cons",
                                sexp(al_sym("i64->val"), int64_t{0}),
                                sexp(
                                  al_sym("call"),
                                  "rt_b_cons",
                                  sexp(al_sym("data"), "rt_d_rparen"),
                                  sexp(al_sym("i64->val"), int64_t{0})
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(
                                al_sym("=="),
                                sexp(al_sym("val->i64"), al_sym("hd")),
                                sexp(al_sym("val->i64"), al_sym("k_let"))
                              ),
                              sexp(al_sym(">="), al_sym("n"), int64_t{3}),
                              sexp(
                                al_sym("=="),
                                sexp(
                                  al_sym("and"),
                                  sexp(al_sym("val->i64"), sexp(al_sym("call"), "rt_b_cadr", al_sym("v"))),
                                  int64_t{7}
                                ),
                                int64_t{1}
                              )
                            ),
                            sexp(
                              al_sym("let*"),
                              sexp(
                                sexp(al_sym("bnds"), al_sym("val"), sexp(al_sym("call"), "rt_b_cadr", al_sym("v"))),
                                sexp(al_sym("body"), al_sym("val"), sexp(al_sym("call"), "rt_b_cddr", al_sym("v"))),
                                sexp(al_sym("bindind"), al_sym("i64"), sexp(al_sym("+"), al_sym("ind"), int64_t{6})),
                                sexp(al_sym("bodyind"), al_sym("i64"), sexp(al_sym("+"), al_sym("ind"), int64_t{2})),
                                sexp(
                                  al_sym("bpad"),
                                  al_sym("val"),
                                  sexp(
                                    al_sym("call"),
                                    "rt_str_append2",
                                    sexp(al_sym("data"), "rt_d_nl"),
                                    sexp(al_sym("call"), "rt_w1s_spaces", al_sym("bindind"))
                                  )
                                ),
                                sexp(
                                  al_sym("pad"),
                                  al_sym("val"),
                                  sexp(
                                    al_sym("call"),
                                    "rt_str_append2",
                                    sexp(al_sym("data"), "rt_d_nl"),
                                    sexp(al_sym("call"), "rt_w1s_spaces", al_sym("bodyind"))
                                  )
                                ),
                                sexp(
                                  al_sym("s1"),
                                  al_sym("val"),
                                  sexp(al_sym("call"), "rt_b_cons", al_sym("rp_job"), al_sym("stk"))
                                ),
                                sexp(
                                  al_sym("s2"),
                                  al_sym("val"),
                                  sexp(
                                    al_sym("call"),
                                    "rt_w1s_fmt_prog_push_rev",
                                    al_sym("body"),
                                    al_sym("bodyind"),
                                    al_sym("pad"),
                                    al_sym("s1")
                                  )
                                ),
                                sexp(
                                  al_sym("s3"),
                                  al_sym("val"),
                                  sexp(al_sym("call"), "rt_b_cons", al_sym("rp_job"), al_sym("s2"))
                                ),
                                sexp(
                                  al_sym("s4"),
                                  al_sym("val"),
                                  sexp(
                                    al_sym("call"),
                                    "rt_w1s_fmt_prog_push_rev",
                                    sexp(al_sym("call"), "rt_b_cdr", al_sym("bnds")),
                                    al_sym("bindind"),
                                    al_sym("bpad"),
                                    al_sym("s3")
                                  )
                                ),
                                sexp(
                                  al_sym("b0"),
                                  al_sym("val"),
                                  sexp(
                                    al_sym("call"),
                                    "rt_b_cons",
                                    sexp(al_sym("call"), "rt_b_car", al_sym("bnds")),
                                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("bindind"), int64_t{3}))
                                  )
                                ),
                                sexp(
                                  al_sym("b0_job"),
                                  al_sym("val"),
                                  sexp(al_sym("call"), "rt_b_cons", sexp(al_sym("i64->val"), int64_t{8}), al_sym("b0"))
                                )
                              ),
                              sexp(
                                al_sym("set!"),
                                al_sym("stk"),
                                sexp(al_sym("call"), "rt_b_cons", al_sym("b0_job"), al_sym("s4"))
                              ),
                              sexp(
                                al_sym("set!"),
                                al_sym("out"),
                                sexp(
                                  al_sym("call"),
                                  "rt_b_cons",
                                  sexp(
                                    al_sym("call"),
                                    "rt_str_append2",
                                    sexp(al_sym("data"), "rt_d_lparen"),
                                    sexp(al_sym("data"), "rt_d_w1s_fp_let_p")
                                  ),
                                  al_sym("out")
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("handled"), int64_t{1})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("=="), al_sym("handled"), int64_t{0}),
                              sexp(
                                al_sym("=="),
                                sexp(al_sym("val->i64"), al_sym("hd")),
                                sexp(al_sym("val->i64"), al_sym("k_if"))
                              ),
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("=="), al_sym("n"), int64_t{3}),
                                sexp(al_sym("=="), al_sym("n"), int64_t{4})
                              )
                            ),
                            sexp(
                              al_sym("let*"),
                              sexp(
                                sexp(al_sym("tst"), al_sym("val"), sexp(al_sym("call"), "rt_b_cadr", al_sym("v"))),
                                sexp(
                                  al_sym("thn"),
                                  al_sym("val"),
                                  sexp(al_sym("call"), "rt_b_cadr", sexp(al_sym("call"), "rt_b_cdr", al_sym("v")))
                                ),
                                sexp(
                                  al_sym("r3"),
                                  al_sym("val"),
                                  sexp(al_sym("call"), "rt_b_cddr", sexp(al_sym("call"), "rt_b_cdr", al_sym("v")))
                                ),
                                sexp(
                                  al_sym("pad"),
                                  al_sym("val"),
                                  sexp(
                                    al_sym("call"),
                                    "rt_str_append2",
                                    sexp(al_sym("data"), "rt_d_nl"),
                                    sexp(al_sym("call"), "rt_w1s_spaces", sexp(al_sym("+"), al_sym("ind"), int64_t{2}))
                                  )
                                ),
                                sexp(
                                  al_sym("s1"),
                                  al_sym("val"),
                                  sexp(al_sym("call"), "rt_b_cons", al_sym("rp_job"), al_sym("stk"))
                                ),
                                sexp(al_sym("s2"), al_sym("val"), al_sym("s1"))
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("=="),
                                  sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("r3")), int64_t{7}),
                                  int64_t{1}
                                ),
                                sexp(
                                  al_sym("let*"),
                                  sexp(
                                    sexp(
                                      al_sym("alt_job"),
                                      al_sym("val"),
                                      sexp(
                                        al_sym("call"),
                                        "rt_b_cons",
                                        sexp(al_sym("i64->val"), int64_t{8}),
                                        sexp(
                                          al_sym("call"),
                                          "rt_b_cons",
                                          sexp(al_sym("call"), "rt_b_car", al_sym("r3")),
                                          sexp(
                                            al_sym("fix-word"),
                                            sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("ind"), int64_t{2}), int64_t{3})
                                          )
                                        )
                                      )
                                    ),
                                    sexp(
                                      al_sym("pad_job"),
                                      al_sym("val"),
                                      sexp(
                                        al_sym("call"),
                                        "rt_b_cons",
                                        sexp(al_sym("i64->val"), int64_t{0}),
                                        sexp(al_sym("call"), "rt_b_cons", al_sym("pad"), sexp(al_sym("i64->val"), int64_t{0}))
                                      )
                                    )
                                  ),
                                  sexp(
                                    al_sym("set!"),
                                    al_sym("s2"),
                                    sexp(
                                      al_sym("call"),
                                      "rt_b_cons",
                                      al_sym("pad_job"),
                                      sexp(al_sym("call"), "rt_b_cons", al_sym("alt_job"), al_sym("s1"))
                                    )
                                  )
                                )
                              ),
                              sexp(
                                al_sym("let*"),
                                sexp(
                                  sexp(
                                    al_sym("thn_job"),
                                    al_sym("val"),
                                    sexp(
                                      al_sym("call"),
                                      "rt_b_cons",
                                      sexp(al_sym("i64->val"), int64_t{8}),
                                      sexp(
                                        al_sym("call"),
                                        "rt_b_cons",
                                        al_sym("thn"),
                                        sexp(
                                          al_sym("fix-word"),
                                          sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("ind"), int64_t{2}), int64_t{3})
                                        )
                                      )
                                    )
                                  ),
                                  sexp(
                                    al_sym("pad_job"),
                                    al_sym("val"),
                                    sexp(
                                      al_sym("call"),
                                      "rt_b_cons",
                                      sexp(al_sym("i64->val"), int64_t{0}),
                                      sexp(al_sym("call"), "rt_b_cons", al_sym("pad"), sexp(al_sym("i64->val"), int64_t{0}))
                                    )
                                  ),
                                  sexp(
                                    al_sym("tst_job"),
                                    al_sym("val"),
                                    sexp(
                                      al_sym("call"),
                                      "rt_b_cons",
                                      sexp(al_sym("i64->val"), int64_t{8}),
                                      sexp(
                                        al_sym("call"),
                                        "rt_b_cons",
                                        al_sym("tst"),
                                        sexp(
                                          al_sym("fix-word"),
                                          sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("ind"), int64_t{4}), int64_t{3})
                                        )
                                      )
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("set!"),
                                  al_sym("stk"),
                                  sexp(
                                    al_sym("call"),
                                    "rt_b_cons",
                                    al_sym("tst_job"),
                                    sexp(
                                      al_sym("call"),
                                      "rt_b_cons",
                                      al_sym("pad_job"),
                                      sexp(al_sym("call"), "rt_b_cons", al_sym("thn_job"), al_sym("s2"))
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("set!"),
                                  al_sym("out"),
                                  sexp(
                                    al_sym("call"),
                                    "rt_b_cons",
                                    sexp(
                                      al_sym("call"),
                                      "rt_str_append2",
                                      sexp(al_sym("data"), "rt_d_lparen"),
                                      sexp(al_sym("data"), "rt_d_w1s_fp_if_p")
                                    ),
                                    al_sym("out")
                                  )
                                ),
                                sexp(al_sym("set!"), al_sym("handled"), int64_t{1})
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("=="), al_sym("handled"), int64_t{0}),
                              sexp(
                                al_sym("=="),
                                sexp(al_sym("val->i64"), al_sym("hd")),
                                sexp(al_sym("val->i64"), al_sym("k_while"))
                              ),
                              sexp(al_sym(">="), al_sym("n"), int64_t{3})
                            ),
                            sexp(
                              al_sym("let*"),
                              sexp(
                                sexp(al_sym("wcond"), al_sym("val"), sexp(al_sym("call"), "rt_b_cadr", al_sym("v"))),
                                sexp(al_sym("body"), al_sym("val"), sexp(al_sym("call"), "rt_b_cddr", al_sym("v"))),
                                sexp(al_sym("nind"), al_sym("i64"), sexp(al_sym("+"), al_sym("ind"), int64_t{2})),
                                sexp(
                                  al_sym("pad"),
                                  al_sym("val"),
                                  sexp(
                                    al_sym("call"),
                                    "rt_str_append2",
                                    sexp(al_sym("data"), "rt_d_nl"),
                                    sexp(al_sym("call"), "rt_w1s_spaces", al_sym("nind"))
                                  )
                                ),
                                sexp(
                                  al_sym("s1"),
                                  al_sym("val"),
                                  sexp(al_sym("call"), "rt_b_cons", al_sym("rp_job"), al_sym("stk"))
                                ),
                                sexp(
                                  al_sym("s2"),
                                  al_sym("val"),
                                  sexp(
                                    al_sym("call"),
                                    "rt_w1s_fmt_prog_push_rev",
                                    al_sym("body"),
                                    al_sym("nind"),
                                    al_sym("pad"),
                                    al_sym("s1")
                                  )
                                ),
                                sexp(
                                  al_sym("cjob"),
                                  al_sym("val"),
                                  sexp(
                                    al_sym("call"),
                                    "rt_b_cons",
                                    sexp(al_sym("i64->val"), int64_t{8}),
                                    sexp(
                                      al_sym("call"),
                                      "rt_b_cons",
                                      al_sym("wcond"),
                                      sexp(
                                        al_sym("fix-word"),
                                        sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("ind"), int64_t{7}), int64_t{3})
                                      )
                                    )
                                  )
                                )
                              ),
                              sexp(
                                al_sym("set!"),
                                al_sym("stk"),
                                sexp(al_sym("call"), "rt_b_cons", al_sym("cjob"), al_sym("s2"))
                              ),
                              sexp(
                                al_sym("set!"),
                                al_sym("out"),
                                sexp(
                                  al_sym("call"),
                                  "rt_b_cons",
                                  sexp(
                                    al_sym("call"),
                                    "rt_str_append2",
                                    sexp(al_sym("data"), "rt_d_lparen"),
                                    sexp(al_sym("data"), "rt_d_w1s_fp_while_p")
                                  ),
                                  al_sym("out")
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("handled"), int64_t{1})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("handled"), int64_t{0}),
                            sexp(
                              al_sym("let"),
                              sexp(sexp(al_sym("is_blk"), al_sym("i64"), int64_t{0})),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("or"),
                                  sexp(
                                    al_sym("and"),
                                    sexp(
                                      al_sym("=="),
                                      sexp(al_sym("val->i64"), al_sym("hd")),
                                      sexp(al_sym("val->i64"), al_sym("k_list"))
                                    ),
                                    sexp(al_sym(">="), al_sym("n"), int64_t{4})
                                  ),
                                  sexp(
                                    al_sym("and"),
                                    sexp(
                                      al_sym("=="),
                                      sexp(al_sym("val->i64"), al_sym("hd")),
                                      sexp(al_sym("val->i64"), al_sym("k_catch"))
                                    ),
                                    sexp(al_sym(">="), al_sym("n"), int64_t{2})
                                  ),
                                  sexp(
                                    al_sym("and"),
                                    sexp(
                                      al_sym("=="),
                                      sexp(al_sym("val->i64"), al_sym("hd")),
                                      sexp(al_sym("val->i64"), al_sym("k_progn"))
                                    ),
                                    sexp(al_sym(">="), al_sym("n"), int64_t{2})
                                  ),
                                  sexp(
                                    al_sym("and"),
                                    sexp(
                                      al_sym("=="),
                                      sexp(al_sym("val->i64"), al_sym("hd")),
                                      sexp(al_sym("val->i64"), al_sym("k_and"))
                                    ),
                                    sexp(al_sym(">="), al_sym("n"), int64_t{3})
                                  ),
                                  sexp(
                                    al_sym("and"),
                                    sexp(
                                      al_sym("=="),
                                      sexp(al_sym("val->i64"), al_sym("hd")),
                                      sexp(al_sym("val->i64"), al_sym("k_or"))
                                    ),
                                    sexp(al_sym(">="), al_sym("n"), int64_t{3})
                                  )
                                ),
                                sexp(al_sym("set!"), al_sym("is_blk"), int64_t{1})
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("!="), al_sym("is_blk"), int64_t{0}),
                                sexp(
                                  al_sym("let*"),
                                  sexp(
                                    sexp(al_sym("nind"), al_sym("i64"), sexp(al_sym("+"), al_sym("ind"), int64_t{2})),
                                    sexp(
                                      al_sym("pad"),
                                      al_sym("val"),
                                      sexp(
                                        al_sym("call"),
                                        "rt_str_append2",
                                        sexp(al_sym("data"), "rt_d_nl"),
                                        sexp(al_sym("call"), "rt_w1s_spaces", al_sym("nind"))
                                      )
                                    ),
                                    sexp(
                                      al_sym("s1"),
                                      al_sym("val"),
                                      sexp(al_sym("call"), "rt_b_cons", al_sym("rp_job"), al_sym("stk"))
                                    ),
                                    sexp(
                                      al_sym("bname"),
                                      al_sym("val"),
                                      sexp(al_sym("call"), "rt_b_symbol_to_string", al_sym("hd"))
                                    )
                                  ),
                                  sexp(
                                    al_sym("set!"),
                                    al_sym("stk"),
                                    sexp(
                                      al_sym("call"),
                                      "rt_w1s_fmt_prog_push_rev",
                                      sexp(al_sym("call"), "rt_b_cdr", al_sym("v")),
                                      al_sym("nind"),
                                      al_sym("pad"),
                                      al_sym("s1")
                                    )
                                  ),
                                  sexp(
                                    al_sym("set!"),
                                    al_sym("out"),
                                    sexp(
                                      al_sym("call"),
                                      "rt_b_cons",
                                      sexp(
                                        al_sym("call"),
                                        "rt_str_append2",
                                        sexp(al_sym("data"), "rt_d_lparen"),
                                        al_sym("bname")
                                      ),
                                      al_sym("out")
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("set!"),
                                  al_sym("out"),
                                  sexp(al_sym("call"), "rt_b_cons", al_sym("flat"), al_sym("out"))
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
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1s_str_join_rev", al_sym("out"))
      )
    )
  );
}

/// Part 6 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 1 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_lisp_io_routines_part_06() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_format_program",
      sexp(sexp(al_sym("forms"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("slim"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("stack-limit")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("slim"), int64_t{0}),
              sexp(al_sym("u<="), sexp(al_sym("fp-get")), al_sym("slim"))
            ),
            sexp(al_sym("call-void"), "rt_sb_stack_err")
          )
        )
      ),
      sexp(al_sym("call-void"), "rt_w1s_sb_tick"),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("forms")), int64_t{7}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("val"), al_sym("forms")),
          sexp(al_sym("acc"), al_sym("val"), sexp(nullptr))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
            int64_t{1}
          ),
          sexp(al_sym("call-void"), "rt_w1s_sb_tick"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("f"), al_sym("val"), sexp(al_sym("call"), "rt_b_car", al_sym("cur"))),
              sexp(al_sym("nxt"), al_sym("val"), sexp(al_sym("call"), "rt_b_cdr", al_sym("cur"))),
              sexp(
                al_sym("fstr"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_w1s_fmt_one_form", al_sym("f"))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("fstr"), al_sym("acc"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("nxt")), int64_t{7}),
                int64_t{1}
              ),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("call"),
                  "rt_b_cons",
                  sexp(al_sym("data"), "rt_d_w1s_fp_nl2"),
                  al_sym("acc")
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_pair"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("acc"),
          sexp(al_sym("call"), "rt_b_cons", sexp(al_sym("data"), "rt_d_w1s_fp_nl"), al_sym("acc"))
        ),
        sexp(al_sym("tailcall"), "rt_w1s_str_join_rev", al_sym("acc"))
      )
    )
  );
}

/// Assembles the lisp-io-routines Alien-S v2 routine bundle by appending its 6 decomposed parts.
[[nodiscard]] AlVal xa_air_rt_w1s_lisp_io_routines() {
  return al_append(al_append(al_append(al_append(al_append(xa_air_rt_w1s_lisp_io_routines_part_01(), xa_air_rt_w1s_lisp_io_routines_part_02()), xa_air_rt_w1s_lisp_io_routines_part_03()), xa_air_rt_w1s_lisp_io_routines_part_04()), xa_air_rt_w1s_lisp_io_routines_part_05()), xa_air_rt_w1s_lisp_io_routines_part_06());
}

