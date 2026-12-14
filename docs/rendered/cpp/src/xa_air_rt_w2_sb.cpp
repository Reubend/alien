// [Alien pure view (cpp) | 33 fns, 0 structs | 0 effectful]

#include <any>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

/// Tail-recursively flattens reversed routine-group lists while preserving routine order.
[[nodiscard]] AlVal xa_air_rt_w2s_concat_rev(auto rev_lists, auto acc) {
  if (al_is_null(rev_lists)) {
    return acc;
  } else {
    return xa_air_rt_w2s_concat_rev(
      al_tail(rev_lists),
      xa_obj_wasm_bs(al_reverse(al_head(rev_lists)), acc)
    );
  }
}

/// Concatenates a list of routine-form lists in order; each shard-local part aggregator uses it to splice
/// per-part `def-` helpers back into one bundle `equal` to the original single quoted list.
[[nodiscard]] AlVal xa_air_rt_w2s_concat(auto parts) {
  return xa_air_rt_w2s_concat_rev(al_reverse(parts), nullptr);
}

/// Public export returning Wave 2 Sandbox static (data ...) forms: fuel/mem/stack/capability traps,
/// isolated-sandbox diagnostics, worker exec flags, and ok/err result tags.
[[nodiscard]] AlVal xa_air_rt_w2s_data() {
  return sexp(
    sexp(
      al_sym("data"),
      "rt_vdso_clock_clo",
      "raw",
      sexp(
        int64_t{32},
        int64_t{32},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{2},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      )
    ),
    sexp(al_sym("data"), "rt_d_vdso_clock_x64", "raw", "__vdso_clock_gettime"),
    sexp(al_sym("data"), "rt_d_vdso_clock_a64", "raw", "__kernel_clock_gettime"),
    sexp(al_sym("data"), "rt_d_w2s_ok", "string", "ok"),
    sexp(al_sym("data"), "rt_d_w2s_err", "string", "err"),
    sexp(al_sym("data"), "rt_d_w2s_jit_comp", "string", "xa-jit-compile"),
    sexp(al_sym("data"), "rt_d_w2s_jit_dem", "string", "xa-jit-compile-demand"),
    sexp(al_sym("data"), "rt_d_w2s_jit_sb", "string", "xa-jit-compile-sandbox"),
    sexp(al_sym("data"), "rt_d_w2s_msg_sb_fuel", "string", "Sandbox fuel limit exceeded"),
    sexp(al_sym("data"), "rt_d_w2s_msg_sb_mem", "string", "Sandbox memory limit exceeded"),
    sexp(al_sym("data"), "rt_d_w2s_msg_sb_stack", "string", "Sandbox stack limit exceeded"),
    sexp(al_sym("data"), "rt_d_w2s_msg_sb_cap", "string", "Capability violation"),
    sexp(al_sym("data"), "rt_d_w2s_msg_sb_lim", "string", "Sandbox invalid limits"),
    sexp(
      al_sym("data"),
      "rt_d_w2s_msg_sb_arity",
      "string",
      "xa-jit-sandbox expects 6 arguments"
    ),
    sexp(al_sym("data"), "rt_d_w2s_msg_sb_err", "string", "Sandbox runtime error"),
    sexp(
      al_sym("data"),
      "rt_d_w2s_msg_sb_jitcall",
      "string",
      "xa-jit-call is not allowed inside a sandbox"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2s_msg_sb_nested",
      "string",
      "xa-jit-sandbox cannot be nested inside a sandbox or xa-try"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2s_msg_sb_try",
      "string",
      "xa-try is not available inside a sandbox"
    ),
    sexp(al_sym("data"), "rt_d_w2s_msg_jit_oom", "string", "JIT compilation or mmap failed"),
    sexp(al_sym("data"), "rt_d_w2s_msg_notfound", "string", "Function not found"),
    sexp(
      al_sym("data"),
      "rt_d_w2s_msg_nojit",
      "string",
      "JIT compiler is not available in this binary (JIT needs the embedded compiler)"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2s_msg_clo_jit",
      "string",
      "JIT function cannot return closure"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2s_msg_depth",
      "string",
      "Maximum recursion depth exceeded\n"
    ),
    sexp(al_sym("data"), "rt_d_w2s_iso_self_exe", "string", "/proc/self/exe"),
    sexp(al_sym("data"), "rt_d_w2s_iso_worker_flag", "string", "--sandbox-worker"),
    sexp(al_sym("data"), "rt_d_w2s_iso_notc_flag", "string", "--no-typecheck"),
    sexp(al_sym("data"), "rt_d_w2s_iso_strict_flag", "string", "--strict-types"),
    sexp(al_sym("data"), "rt_d_w2s_iso_dashdash", "string", "--"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_call", "string", "--call"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_args", "string", "--args"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_arg", "string", "--arg"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_intarg", "string", "--int-arg"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_farg", "string", "--file-arg"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_farg2", "string", "--file-arg2"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_larg", "string", "--aln-file-arg"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_lman", "string", "--aln-manifest"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_out", "string", "--out"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_oelf", "string", "--out-elf"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_ohex", "string", "--out-elf-hex"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_jit", "string", "--jit-aln"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_gcsz", "string", "--gc-size"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_gcth", "string", "--gc-thresh"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_bench", "string", "--bench"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_rinit", "string", "--repl-init"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_rstep", "string", "--repl-step"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_rrep", "string", "--repl-reply"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_tsep", "string", "--turn-sep"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_sfile", "string", "--script-file"),
    sexp(al_sym("data"), "rt_d_w2s_iso_f_s", "string", "-s"),
    sexp(al_sym("data"), "rt_d_w2s_iso_none", "string", "none"),
    sexp(
      al_sym("data"),
      "rt_d_w2s_iso_arity",
      "string",
      "xa-jit-sandbox-isolated expects 6 or 7 arguments"
    ),
    sexp(al_sym("data"), "rt_d_w2s_iso_fn", "string", "Isolated sandbox invalid fn-name"),
    sexp(al_sym("data"), "rt_d_w2s_iso_args", "string", "Isolated sandbox invalid args"),
    sexp(
      al_sym("data"),
      "rt_d_w2s_iso_caps",
      "string",
      "Isolated sandbox requires caps=none"
    ),
    sexp(al_sym("data"), "rt_d_w2s_iso_limits", "string", "Isolated sandbox invalid limits"),
    sexp(
      al_sym("data"),
      "rt_d_w2s_iso_enc",
      "string",
      "Isolated sandbox request encode failed"
    ),
    sexp(al_sym("data"), "rt_d_w2s_iso_pipe", "string", "Isolated sandbox pipe failed"),
    sexp(al_sym("data"), "rt_d_w2s_iso_fork", "string", "Isolated sandbox fork failed"),
    sexp(al_sym("data"), "rt_d_w2s_iso_timeout", "string", "Isolated sandbox timeout"),
    sexp(
      al_sym("data"),
      "rt_d_w2s_iso_seccomp",
      "string",
      "Isolated sandbox seccomp violation"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2s_iso_xcpu",
      "string",
      "Isolated sandbox CPU limit exceeded"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2s_iso_segv",
      "string",
      "Isolated sandbox memory/stack fault"
    ),
    sexp(al_sym("data"), "rt_d_w2s_iso_term", "string", "Isolated sandbox terminated"),
    sexp(al_sym("data"), "rt_d_w2s_iso_inv_rep", "string", "Isolated sandbox invalid reply"),
    sexp(
      al_sym("data"),
      "rt_d_w2s_iso_mal_rep",
      "string",
      "Isolated sandbox malformed reply"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2s_iso_rep_big",
      "string",
      "Isolated sandbox reply too large"
    ),
    sexp(al_sym("data"), "rt_d_w2s_iso_forms", "string", "Isolated sandbox invalid forms"),
    sexp(
      al_sym("data"),
      "rt_d_w2s_jit_cache",
      "bytes",
      sexp(
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      )
    )
  );
}

/// Part 01 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_enc_u8/u32/i64/bytes, count_hnode, enc_hnode.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_iso_codec_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_enc_u8",
      sexp(sexp(al_sym("cur_ptr"), al_sym("i64")), sexp(al_sym("b"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_ptr"))),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0})
          ),
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), al_sym("p"), al_sym("e")),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i8"), al_sym("b"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("cp"),
          int64_t{0},
          sexp(al_sym("+"), al_sym("p"), int64_t{1})
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_enc_u32",
      sexp(sexp(al_sym("cur_ptr"), al_sym("i64")), sexp(al_sym("v"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_ptr"))),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0})
          ),
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("p"), int64_t{4}), al_sym("e")),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("v"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("cp"),
          int64_t{0},
          sexp(al_sym("+"), al_sym("p"), int64_t{4})
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_enc_i64",
      sexp(sexp(al_sym("cur_ptr"), al_sym("i64")), sexp(al_sym("v"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_ptr"))),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0})
          ),
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("p"), int64_t{8}), al_sym("e")),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          int64_t{0},
          al_sym("v")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("cp"),
          int64_t{0},
          sexp(al_sym("+"), al_sym("p"), int64_t{8})
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_enc_bytes",
      sexp(
        sexp(al_sym("cur_ptr"), al_sym("i64")),
        sexp(al_sym("src"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("n"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_ptr"))),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0})
          ),
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("n"), sexp(al_sym("-"), al_sym("e"), al_sym("p"))),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            sexp(al_sym("i64->ptr"), al_sym("src")),
            al_sym("n")
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("cp"),
          int64_t{0},
          sexp(al_sym("+"), al_sym("p"), al_sym("n"))
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_count_hnode",
      sexp(sexp(al_sym("hn"), al_sym("val")), sexp(al_sym("d"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("d"), int64_t{64}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("op"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
            )
          ),
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0}),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("nslots"),
            al_sym("i64"),
            sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("totb"), int64_t{16}), int64_t{3})
          ),
          sexp(al_sym("cnt"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("nslots")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("el"),
                al_sym("val"),
                sexp(al_sym("loadx"), al_sym("val"), al_sym("op"), al_sym("i"), int64_t{8}, int64_t{16})
              ),
              sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{7}), int64_t{1}),
              sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{7}), int64_t{5}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("sub"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_w2s_iso_count_hnode",
                        al_sym("el"),
                        sexp(al_sym("+"), al_sym("d"), int64_t{1})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("sub"), int64_t{0}),
                    sexp(al_sym("ret"), int64_t{-1})
                  ),
                  sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), al_sym("sub")))
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("cnt"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_enc_hnode",
      sexp(
        sexp(al_sym("cur_ptr"), al_sym("i64")),
        sexp(al_sym("hn"), al_sym("val")),
        sexp(al_sym("d"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("d"), int64_t{64}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("op"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
            )
          ),
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0}),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("nslots"),
            al_sym("i64"),
            sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("totb"), int64_t{16}), int64_t{3})
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("nslots")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("el"),
                al_sym("val"),
                sexp(al_sym("loadx"), al_sym("val"), al_sym("op"), al_sym("i"), int64_t{8}, int64_t{16})
              ),
              sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{7}), int64_t{1}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("pp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ew"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("k"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{8})
                  ),
                  sexp(
                    al_sym("v"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{16})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(
                      al_sym("call"),
                      "rt_w2s_iso_enc_val",
                      al_sym("cur_ptr"),
                      al_sym("k"),
                      sexp(al_sym("+"), al_sym("d"), int64_t{1})
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(
                      al_sym("call"),
                      "rt_w2s_iso_enc_val",
                      al_sym("cur_ptr"),
                      al_sym("v"),
                      sexp(al_sym("+"), al_sym("d"), int64_t{1})
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{7}), int64_t{5}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(
                      al_sym("call"),
                      "rt_w2s_iso_enc_hnode",
                      al_sym("cur_ptr"),
                      al_sym("el"),
                      sexp(al_sym("+"), al_sym("d"), int64_t{1})
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  );
}

/// Part 02 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_enc_val, iso_encode_into.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_iso_codec_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_enc_val",
      sexp(
        sexp(al_sym("cur_ptr"), al_sym("i64")),
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("d"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("d"), int64_t{256}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("w"), int64_t{7}),
          sexp(al_sym("tailcall"), "rt_w2s_iso_enc_u8", al_sym("cur_ptr"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(al_sym("call"), "rt_w2s_iso_enc_u8", al_sym("cur_ptr"), int64_t{1}),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w2s_iso_enc_i64",
              al_sym("cur_ptr"),
              sexp(al_sym("sar"), al_sym("w"), int64_t{3})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("so"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{2})),
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("so")), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("slen"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("slen"), int64_t{4194304})
              ),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(al_sym("call"), "rt_w2s_iso_enc_u8", al_sym("cur_ptr"), int64_t{3}),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(al_sym("call"), "rt_w2s_iso_enc_u32", al_sym("cur_ptr"), al_sym("slen")),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w2s_iso_enc_bytes",
              al_sym("cur_ptr"),
              sexp(al_sym("+"), al_sym("so"), int64_t{16}),
              al_sym("slen")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sv"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{3})),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("so"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("sv")), int64_t{2})
              ),
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("so")), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("slen"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("slen"), int64_t{4096})
              ),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(al_sym("call"), "rt_w2s_iso_enc_u8", al_sym("cur_ptr"), int64_t{4}),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(al_sym("call"), "rt_w2s_iso_enc_u32", al_sym("cur_ptr"), al_sym("slen")),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w2s_iso_enc_bytes",
              al_sym("cur_ptr"),
              sexp(al_sym("+"), al_sym("so"), int64_t{16}),
              al_sym("slen")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("bo"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{6})),
              sexp(
                al_sym("sign"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bo")), int64_t{8})
              ),
              sexp(
                al_sym("nl"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bo")), int64_t{16})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("nl"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("nl"), int64_t{65536})
              ),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(al_sym("call"), "rt_w2s_iso_enc_u8", al_sym("cur_ptr"), int64_t{2}),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(al_sym("call"), "rt_w2s_iso_enc_i64", al_sym("cur_ptr"), al_sym("sign")),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(al_sym("call"), "rt_w2s_iso_enc_u32", al_sym("cur_ptr"), al_sym("nl")),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w2s_iso_enc_bytes",
              al_sym("cur_ptr"),
              sexp(al_sym("+"), al_sym("bo"), int64_t{24}),
              sexp(al_sym("shl"), al_sym("nl"), int64_t{2})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("cur"), al_sym("val"), al_sym("v")),
              sexp(al_sym("n_el"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("=="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
                int64_t{1}
              ),
              sexp(al_sym("set!"), al_sym("n_el"), sexp(al_sym("+"), al_sym("n_el"), int64_t{1})),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("n_el"), int64_t{65536}),
                sexp(al_sym("ret"), int64_t{-1})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("<"),
                  sexp(al_sym("call"), "rt_w2s_iso_enc_u8", al_sym("cur_ptr"), int64_t{5}),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), int64_t{-1})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("hd"),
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
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(
                      al_sym("call"),
                      "rt_w2s_iso_enc_val",
                      al_sym("cur_ptr"),
                      al_sym("hd"),
                      sexp(al_sym("+"), al_sym("d"), int64_t{1})
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                )
              ),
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
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w2s_iso_enc_val",
              al_sym("cur_ptr"),
              al_sym("cur"),
              sexp(al_sym("+"), al_sym("d"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
              ),
              sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{216}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(al_sym("call"), "rt_w2s_iso_enc_u8", al_sym("cur_ptr"), int64_t{11}),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w2s_iso_enc_i64",
                  al_sym("cur_ptr"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{152})
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8})),
                  sexp(
                    al_sym("nf"),
                    al_sym("i64"),
                    sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("totb"), int64_t{16}), int64_t{3})
                  ),
                  sexp(
                    al_sym("tcode"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                      int64_t{13},
                      int64_t{14}
                    )
                  ),
                  sexp(
                    al_sym("tval"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("nf"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("nf"), int64_t{65536})
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(al_sym("call"), "rt_w2s_iso_enc_u8", al_sym("cur_ptr"), al_sym("tcode")),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(al_sym("call"), "rt_w2s_iso_enc_u32", al_sym("cur_ptr"), al_sym("nf")),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(
                      al_sym("call"),
                      "rt_w2s_iso_enc_val",
                      al_sym("cur_ptr"),
                      al_sym("tval"),
                      sexp(al_sym("+"), al_sym("d"), int64_t{1})
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w2s_iso_enc_bytes",
                  al_sym("cur_ptr"),
                  sexp(al_sym("+"), al_sym("obj"), int64_t{16}),
                  sexp(al_sym("shl"), al_sym("nf"), int64_t{3})
                )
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
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
                  ),
                  sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("n"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("n"), int64_t{65536})
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(al_sym("call"), "rt_w2s_iso_enc_u8", al_sym("cur_ptr"), int64_t{6}),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(al_sym("call"), "rt_w2s_iso_enc_u32", al_sym("cur_ptr"), al_sym("n")),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("n")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("el"),
                        al_sym("val"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("obj")),
                          al_sym("i"),
                          int64_t{8},
                          int64_t{16}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("<"),
                        sexp(
                          al_sym("call"),
                          "rt_w2s_iso_enc_val",
                          al_sym("cur_ptr"),
                          al_sym("el"),
                          sexp(al_sym("+"), al_sym("d"), int64_t{1})
                        ),
                        int64_t{0}
                      ),
                      sexp(al_sym("ret"), int64_t{-1})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("root"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("obj")),
                      int64_t{16}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(al_sym("call"), "rt_w2s_iso_enc_u8", al_sym("cur_ptr"), int64_t{7}),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("root")), int64_t{7}),
                  sexp(al_sym("tailcall"), "rt_w2s_iso_enc_u32", al_sym("cur_ptr"), int64_t{0})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("cnt"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_w2s_iso_count_hnode", al_sym("root"), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
                    sexp(al_sym("ret"), int64_t{-1})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("<"),
                      sexp(al_sym("call"), "rt_w2s_iso_enc_u32", al_sym("cur_ptr"), al_sym("cnt")),
                      int64_t{0}
                    ),
                    sexp(al_sym("ret"), int64_t{-1})
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w2s_iso_enc_hnode",
                    al_sym("cur_ptr"),
                    al_sym("root"),
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{56})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
                  ),
                  sexp(
                    al_sym("tcode"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
                      int64_t{12},
                      int64_t{21}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("n"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("n"), int64_t{524288})
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(al_sym("call"), "rt_w2s_iso_enc_u8", al_sym("cur_ptr"), al_sym("tcode")),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(al_sym("call"), "rt_w2s_iso_enc_u32", al_sym("cur_ptr"), al_sym("n")),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w2s_iso_enc_bytes",
                  al_sym("cur_ptr"),
                  sexp(al_sym("+"), al_sym("obj"), int64_t{16}),
                  sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{184})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
                  ),
                  sexp(
                    al_sym("tcode"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
                      int64_t{16},
                      int64_t{17}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("n"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("n"), int64_t{1048576})
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(al_sym("call"), "rt_w2s_iso_enc_u8", al_sym("cur_ptr"), al_sym("tcode")),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(al_sym("call"), "rt_w2s_iso_enc_u32", al_sym("cur_ptr"), al_sym("n")),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w2s_iso_enc_bytes",
                  al_sym("cur_ptr"),
                  sexp(al_sym("+"), al_sym("obj"), int64_t{16}),
                  sexp(al_sym("shl"), al_sym("n"), int64_t{2})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{248}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("n"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("n"), int64_t{4194304})
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(al_sym("call"), "rt_w2s_iso_enc_u8", al_sym("cur_ptr"), int64_t{18}),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(al_sym("call"), "rt_w2s_iso_enc_u32", al_sym("cur_ptr"), al_sym("n")),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w2s_iso_enc_bytes",
                  al_sym("cur_ptr"),
                  sexp(al_sym("+"), al_sym("obj"), int64_t{16}),
                  al_sym("n")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{64}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("bk"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("bk"), int64_t{7}),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("off"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("obj")),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("slen"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("obj")),
                        int64_t{24}
                      )
                    ),
                    sexp(al_sym("bko"), al_sym("i64"), sexp(al_sym("-"), al_sym("bk"), int64_t{2}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("<"), al_sym("slen"), int64_t{0}),
                      sexp(al_sym("u>"), al_sym("slen"), int64_t{4194304})
                    ),
                    sexp(al_sym("ret"), int64_t{-1})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("<"),
                      sexp(al_sym("call"), "rt_w2s_iso_enc_u8", al_sym("cur_ptr"), int64_t{22}),
                      int64_t{0}
                    ),
                    sexp(al_sym("ret"), int64_t{-1})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("<"),
                      sexp(al_sym("call"), "rt_w2s_iso_enc_u32", al_sym("cur_ptr"), al_sym("slen")),
                      int64_t{0}
                    ),
                    sexp(al_sym("ret"), int64_t{-1})
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w2s_iso_enc_bytes",
                    al_sym("cur_ptr"),
                    sexp(al_sym("+"), al_sym("bko"), int64_t{16}, al_sym("off")),
                    al_sym("slen")
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{200}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("bk"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
                  ),
                  sexp(
                    al_sym("off"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("obj")),
                      int64_t{16}
                    )
                  ),
                  sexp(
                    al_sym("slen"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("obj")),
                      int64_t{24}
                    )
                  ),
                  sexp(
                    al_sym("bko"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bk")), int64_t{2})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("slen"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("slen"), int64_t{4194304})
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(al_sym("call"), "rt_w2s_iso_enc_u8", al_sym("cur_ptr"), int64_t{3}),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(al_sym("call"), "rt_w2s_iso_enc_u32", al_sym("cur_ptr"), al_sym("slen")),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w2s_iso_enc_bytes",
                  al_sym("cur_ptr"),
                  sexp(al_sym("+"), al_sym("bko"), int64_t{16}, al_sym("off")),
                  al_sym("slen")
                )
              )
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{-1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_encode_into",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("max_len"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))),
        sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{0}, al_sym("buf")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("cp"),
          int64_t{8},
          sexp(al_sym("+"), al_sym("buf"), al_sym("max_len"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("<"),
            sexp(
              al_sym("call"),
              "rt_w2s_iso_enc_val",
              sexp(al_sym("ptr->i64"), al_sym("cp")),
              al_sym("v"),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("-"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0}),
            al_sym("buf")
          )
        )
      )
    )
  );
}

/// Part 03 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_dec_u8/u32/i64.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_iso_codec_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_dec_u8",
      sexp(sexp(al_sym("cur_ptr"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_ptr"))),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0})
          ),
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), al_sym("p"), al_sym("e")),
          sexp(
            al_sym("progn"),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{16}, int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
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
            al_sym("store"),
            al_sym("i64"),
            al_sym("cp"),
            int64_t{0},
            sexp(al_sym("+"), al_sym("p"), int64_t{1})
          ),
          sexp(al_sym("ret"), al_sym("b"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_dec_u32",
      sexp(sexp(al_sym("cur_ptr"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_ptr"))),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0})
          ),
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("p"), int64_t{4}), al_sym("e")),
          sexp(
            al_sym("progn"),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{16}, int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("v"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("cp"),
            int64_t{0},
            sexp(al_sym("+"), al_sym("p"), int64_t{4})
          ),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_dec_i64",
      sexp(sexp(al_sym("cur_ptr"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_ptr"))),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0})
          ),
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("p"), int64_t{8}), al_sym("e")),
          sexp(
            al_sym("progn"),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{16}, int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("v"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("cp"),
            int64_t{0},
            sexp(al_sym("+"), al_sym("p"), int64_t{8})
          ),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    )
  );
}

/// First half of iso_dec_val's inner tag-dispatch body (tags 0, 1, 11, 13/14, 3, 4, 2);
/// returned as a quoted list of body expressions spliced via append so part-04 stays composable.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_iso_dec_val_tags_a() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("cur_ptr")),
          int64_t{16}
        ),
        int64_t{0}
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tag"), int64_t{0}),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tag"), int64_t{1}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("x"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w2s_iso_dec_i64", al_sym("cur_ptr"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur_ptr")),
              int64_t{16}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("x"), int64_t{3}), int64_t{3}),
            al_sym("x")
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur_ptr")),
              int64_t{16},
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("x"), int64_t{3}))
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tag"), int64_t{11}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("bits"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w2s_iso_dec_i64", al_sym("cur_ptr"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur_ptr")),
              int64_t{16}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{16})),
            sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{4312}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("bits")),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("tag"), int64_t{13}),
        sexp(al_sym("=="), al_sym("tag"), int64_t{14})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("nf"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w2s_iso_dec_u32", al_sym("cur_ptr"))
          ),
          sexp(
            al_sym("sub"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tag"), int64_t{13}),
              int64_t{120},
              int64_t{152}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur_ptr")),
                int64_t{16}
              ),
              int64_t{0}
            ),
            sexp(al_sym("u>"), al_sym("nf"), int64_t{65536})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur_ptr")),
              int64_t{16},
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tval"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_w2s_iso_dec_val",
                al_sym("cur_ptr"),
                sexp(al_sym("+"), al_sym("d"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur_ptr")),
                  int64_t{16}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("tval")), int64_t{7}),
                int64_t{3}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur_ptr")),
                int64_t{16},
                int64_t{0}
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_ptr"))),
              sexp(
                al_sym("p"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0})
              ),
              sexp(
                al_sym("e"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
              ),
              sexp(al_sym("dbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nf"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("dbytes"), sexp(al_sym("-"), al_sym("e"), al_sym("p"))),
                sexp(al_sym("u>"), al_sym("dbytes"), int64_t{4194304})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{16}, int64_t{0}),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("cp"),
              int64_t{0},
              sexp(al_sym("+"), al_sym("p"), al_sym("dbytes"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("+"), int64_t{16}, al_sym("dbytes"))),
                sexp(al_sym("vp"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb")))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("vp")),
                int64_t{0},
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), al_sym("sub"))
              ),
              sexp(
                al_sym("store"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("vp")),
                int64_t{8},
                al_sym("tval")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("dbytes"), int64_t{0}),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("vp"), int64_t{16})),
                  sexp(al_sym("i64->ptr"), al_sym("p")),
                  al_sym("dbytes")
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("vp"), int64_t{5}))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tag"), int64_t{22}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w2s_iso_dec_u32", al_sym("cur_ptr"))
          ),
          sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_ptr"))),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0})
          ),
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{16}),
              int64_t{0}
            ),
            sexp(al_sym("u>"), al_sym("slen"), sexp(al_sym("-"), al_sym("e"), al_sym("p"))),
            sexp(al_sym("u>"), al_sym("slen"), int64_t{4194304})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{16}, int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("cp"),
          int64_t{0},
          sexp(al_sym("+"), al_sym("p"), al_sym("slen"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sv"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_w2s_str_from_buf", al_sym("p"), al_sym("slen"))
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_ext_bytes_from_str", al_sym("sv")))
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tag"), int64_t{3}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w2s_iso_dec_u32", al_sym("cur_ptr"))
          ),
          sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_ptr"))),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0})
          ),
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{16}),
              int64_t{0}
            ),
            sexp(al_sym("u>"), al_sym("slen"), sexp(al_sym("-"), al_sym("e"), al_sym("p"))),
            sexp(al_sym("u>"), al_sym("slen"), int64_t{4194304})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{16}, int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("cp"),
          int64_t{0},
          sexp(al_sym("+"), al_sym("p"), al_sym("slen"))
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("call"), "rt_w2s_str_from_buf", al_sym("p"), al_sym("slen"))
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tag"), int64_t{4}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w2s_iso_dec_u32", al_sym("cur_ptr"))
          ),
          sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_ptr"))),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0})
          ),
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{16}),
              int64_t{0}
            ),
            sexp(al_sym("u>"), al_sym("slen"), sexp(al_sym("-"), al_sym("e"), al_sym("p"))),
            sexp(al_sym("u>"), al_sym("slen"), int64_t{4096})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{16}, int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("slen")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), al_sym("k"))
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{16}, int64_t{0}),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("cp"),
          int64_t{0},
          sexp(al_sym("+"), al_sym("p"), al_sym("slen"))
        ),
        sexp(al_sym("ret"), sexp(al_sym("call"), "rt_intern_buf", al_sym("p"), al_sym("slen")))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tag"), int64_t{2}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sign"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w2s_iso_dec_i64", al_sym("cur_ptr"))
          ),
          sexp(
            al_sym("nl"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w2s_iso_dec_u32", al_sym("cur_ptr"))
          ),
          sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_ptr"))),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0})
          ),
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
          ),
          sexp(al_sym("nbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nl"), int64_t{2}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{16}),
              int64_t{0}
            ),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("sign"), int64_t{1}),
              sexp(al_sym("!="), al_sym("sign"), int64_t{-1})
            ),
            sexp(al_sym("<="), al_sym("nl"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("nl"), int64_t{65536}),
            sexp(al_sym("u>"), al_sym("nbytes"), sexp(al_sym("-"), al_sym("e"), al_sym("p")))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{16}, int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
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
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                sexp(al_sym("*"), sexp(al_sym("-"), al_sym("nl"), int64_t{1}), int64_t{4})
              )
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{16}, int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("cp"),
          int64_t{0},
          sexp(al_sym("+"), al_sym("p"), al_sym("nbytes"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("+"), int64_t{24}, al_sym("nbytes"), int64_t{7}),
                int64_t{-8}
              )
            ),
            sexp(al_sym("bp"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
            sexp(al_sym("bpp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("bp")))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("bpp"),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{48})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("bpp"), int64_t{8}, al_sym("sign")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("bpp"), int64_t{16}, al_sym("nl")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("bpp"),
            sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
            int64_t{0}
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bp"), int64_t{24})),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            al_sym("nbytes")
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("call"),
              "rt_big_norm",
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("bp"), int64_t{6}))
            )
          )
        )
      )
    )
  );
}

/// Second half of iso_dec_val's inner tag-dispatch body (tags 5, 6, 7, 12/21/16/17/18 plus
/// the terminal fallthrough that marks the cursor invalid and returns nil).
// local
[[nodiscard]] AlVal xa_air_rt_w2s_iso_dec_val_tags_b() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tag"), int64_t{5}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("rev"), al_sym("val"), sexp(nullptr)),
          sexp(al_sym("cnt"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("cnt"), int64_t{65536}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur_ptr")),
                int64_t{16},
                int64_t{0}
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hd"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_w2s_iso_dec_val",
                  al_sym("cur_ptr"),
                  sexp(al_sym("+"), al_sym("d"), int64_t{1})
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
                  sexp(al_sym("i64->ptr"), al_sym("cur_ptr")),
                  int64_t{16}
                ),
                int64_t{0}
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("set!"),
              al_sym("rev"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("hd"), al_sym("rev"))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_ptr"))),
              sexp(
                al_sym("p"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0})
              ),
              sexp(
                al_sym("e"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("p"), al_sym("e")),
              sexp(
                al_sym("progn"),
                sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{16}, int64_t{0}),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
                ),
                int64_t{5}
              ),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("cp"),
              int64_t{0},
              sexp(al_sym("+"), al_sym("p"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("acc"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_w2s_iso_dec_val",
                al_sym("cur_ptr"),
                sexp(al_sym("+"), al_sym("d"), int64_t{1})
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
                sexp(al_sym("i64->ptr"), al_sym("cur_ptr")),
                int64_t{16}
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("rev")), int64_t{7}),
              int64_t{1}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("hd"),
                  al_sym("val"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("rev")), int64_t{1})
                    ),
                    int64_t{8}
                  )
                ),
                sexp(
                  al_sym("tl"),
                  al_sym("val"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("rev")), int64_t{1})
                    ),
                    int64_t{16}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("rev"), al_sym("tl")),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(al_sym("call"), "rt_b_cons", al_sym("hd"), al_sym("acc"))
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("acc"))
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tag"), int64_t{6}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w2s_iso_dec_u32", al_sym("cur_ptr"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur_ptr")),
                int64_t{16}
              ),
              int64_t{0}
            ),
            sexp(al_sym("u>"), al_sym("n"), int64_t{65536})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur_ptr")),
              int64_t{16},
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("rev"), al_sym("val"), sexp(nullptr)),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("el"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_iso_dec_val",
                    al_sym("cur_ptr"),
                    sexp(al_sym("+"), al_sym("d"), int64_t{1})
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
                    sexp(al_sym("i64->ptr"), al_sym("cur_ptr")),
                    int64_t{16}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              ),
              sexp(
                al_sym("set!"),
                al_sym("rev"),
                sexp(al_sym("call"), "rt_b_cons", al_sym("el"), al_sym("rev"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("totb"),
                al_sym("i64"),
                sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("n"), int64_t{8}))
              ),
              sexp(al_sym("vp"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
              sexp(al_sym("vpp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("vp"))),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), int64_t{1}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("vpp"),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{104})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("vpp"), int64_t{8}, al_sym("n")),
            sexp(
              al_sym("while"),
              sexp(al_sym(">="), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("hd"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("rev")), int64_t{1})
                      ),
                      int64_t{8}
                    )
                  ),
                  sexp(
                    al_sym("tl"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("rev")), int64_t{1})
                      ),
                      int64_t{16}
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("rev"), al_sym("tl")),
                sexp(
                  al_sym("storex"),
                  al_sym("val"),
                  al_sym("vpp"),
                  al_sym("k"),
                  int64_t{8},
                  int64_t{16},
                  al_sym("hd")
                )
              ),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("vp"), int64_t{5}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tag"), int64_t{7}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w2s_iso_dec_u32", al_sym("cur_ptr"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur_ptr")),
                int64_t{16}
              ),
              int64_t{0}
            ),
            sexp(al_sym("u>"), al_sym("cnt"), int64_t{65536})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur_ptr")),
              int64_t{16},
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("m"), al_sym("val"), sexp(al_sym("call-rt"), "rt_b_make_map")),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("k"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_iso_dec_val",
                    al_sym("cur_ptr"),
                    sexp(al_sym("+"), al_sym("d"), int64_t{1})
                  )
                ),
                sexp(
                  al_sym("v"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_iso_dec_val",
                    al_sym("cur_ptr"),
                    sexp(al_sym("+"), al_sym("d"), int64_t{1})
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
                    sexp(al_sym("i64->ptr"), al_sym("cur_ptr")),
                    int64_t{16}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              ),
              sexp(
                al_sym("set!"),
                al_sym("m"),
                sexp(al_sym("call-rt"), "rt_b_map_put", al_sym("m"), al_sym("k"), al_sym("v"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("m"))
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("tag"), int64_t{12}),
        sexp(al_sym("=="), al_sym("tag"), int64_t{21}),
        sexp(al_sym("=="), al_sym("tag"), int64_t{16}),
        sexp(al_sym("=="), al_sym("tag"), int64_t{17}),
        sexp(al_sym("=="), al_sym("tag"), int64_t{18})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w2s_iso_dec_u32", al_sym("cur_ptr"))
          ),
          sexp(
            al_sym("shift"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("tag"), int64_t{12}),
                sexp(al_sym("=="), al_sym("tag"), int64_t{21})
              ),
              int64_t{3},
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("tag"), int64_t{16}),
                  sexp(al_sym("=="), al_sym("tag"), int64_t{17})
                ),
                int64_t{2},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("sub"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tag"), int64_t{12}),
              int64_t{136},
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tag"), int64_t{21}),
                int64_t{56},
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("tag"), int64_t{16}),
                  int64_t{88},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("tag"), int64_t{17}),
                    int64_t{184},
                    int64_t{248}
                  )
                )
              )
            )
          ),
          sexp(al_sym("nbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("n"), al_sym("shift"))),
          sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_ptr"))),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0})
          ),
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{16}),
              int64_t{0}
            ),
            sexp(al_sym("u>"), al_sym("nbytes"), sexp(al_sym("-"), al_sym("e"), al_sym("p"))),
            sexp(al_sym("u>"), al_sym("nbytes"), int64_t{4194304})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{16}, int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("cp"),
          int64_t{0},
          sexp(al_sym("+"), al_sym("p"), al_sym("nbytes"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("+"), int64_t{16}, al_sym("nbytes"), int64_t{7}),
                int64_t{-8}
              )
            ),
            sexp(al_sym("vp"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
            sexp(al_sym("vpp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("vp")))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("vpp"),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), al_sym("sub"))
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("vpp"), int64_t{8}, al_sym("n")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("totb"), int64_t{16}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("vpp"),
              sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("nbytes"), int64_t{0}),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("vp"), int64_t{16})),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              al_sym("nbytes")
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("vp"), int64_t{5}))
          )
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("cur_ptr")),
      int64_t{16},
      int64_t{0}
    ),
    sexp(al_sym("ret"), sexp(nullptr))
  );
}

/// Part 04 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_dec_val.
/// Assembled via list/append so the inner tag-dispatch body splits across two helpers while the
/// emitted (routine ...) s-expression stays byte-identical to the pre-split form.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_iso_codec_part_04() {
  return al_list(
    al_list(
      al_sym("routine"),
      "rt_w2s_iso_dec_val",
      sexp(sexp(al_sym("cur_ptr"), al_sym("i64")), sexp(al_sym("d"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      al_list(
        al_sym("let"),
        sexp(sexp(al_sym("cp0"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_ptr")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp0"), int64_t{16}),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("d"), int64_t{256}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp0"), int64_t{16}, int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        al_append(al_append(al_list(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tag"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w2s_iso_dec_u8", al_sym("cur_ptr"))
            )
          )
        ), xa_air_rt_w2s_iso_dec_val_tags_a()), xa_air_rt_w2s_iso_dec_val_tags_b())
      )
    )
  );
}

/// Part 05 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_decode_from.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_iso_codec_part_05() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_decode_from",
      sexp(
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("nbytes"), al_sym("i64")),
        sexp(al_sym("ok_out"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{24})),
          sexp(al_sym("cp_i"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("cp")))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{0}, al_sym("buf")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("cp"),
          int64_t{8},
          sexp(al_sym("+"), al_sym("buf"), al_sym("nbytes"))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{16}, int64_t{1}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("v"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_w2s_iso_dec_val", al_sym("cp_i"), int64_t{0})
            ),
            sexp(
              al_sym("ok"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cp_i")),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("endp"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cp_i")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
              sexp(al_sym("!="), al_sym("endp"), sexp(al_sym("+"), al_sym("buf"), al_sym("nbytes")))
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ok_out")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("ok_out")),
            int64_t{0},
            int64_t{1}
          ),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    )
  );
}

/// Returns Wave 2 Sandbox self-contained bounded wire codec: encoders and decoders for
/// the isolated-sandbox IPC request/reply protocol.
[[nodiscard]] AlVal xa_air_rt_w2s_iso_codec_routines() {
  return xa_air_rt_w2s_concat(
    al_list(
      xa_air_rt_w2s_iso_codec_part_01(),
      xa_air_rt_w2s_iso_codec_part_02(),
      xa_air_rt_w2s_iso_codec_part_03(),
      xa_air_rt_w2s_iso_codec_part_04(),
      xa_air_rt_w2s_iso_codec_part_05()
    )
  );
}

/// Part 01 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: emit_bpf_ins, build_seccomp_bpf.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_iso_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2s_emit_bpf_ins",
      sexp(
        sexp(al_sym("buf_i64"), al_sym("i64")),
        sexp(al_sym("idx"), al_sym("i64")),
        sexp(al_sym("code"), al_sym("i64")),
        sexp(al_sym("jt"), al_sym("i64")),
        sexp(al_sym("jf"), al_sym("i64")),
        sexp(al_sym("k"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("buf_i64"), sexp(al_sym("*"), al_sym("idx"), int64_t{8}))
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i16"),
          al_sym("p"),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i16"), al_sym("code"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{2},
          sexp(al_sym("trunc"), al_sym("i8"), al_sym("jt"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{3},
          sexp(al_sym("trunc"), al_sym("i8"), al_sym("jf"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("p"),
          int64_t{4},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("k"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_build_seccomp_bpf",
      sexp(sexp(al_sym("buf"), al_sym("ptr")), sexp(al_sym("is_a64"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("bi"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("buf"))),
          sexp(al_sym("a64"), al_sym("b1"), sexp(al_sym("!="), al_sym("is_a64"), int64_t{0})),
          sexp(
            al_sym("arch_c"),
            al_sym("i64"),
            sexp(al_sym("if"), al_sym("a64"), int64_t{3221225655LL}, int64_t{3221225534LL})
          ),
          sexp(
            al_sym("nr_rd"),
            al_sym("i64"),
            sexp(al_sym("if"), al_sym("a64"), int64_t{63}, int64_t{0})
          ),
          sexp(
            al_sym("nr_wr"),
            al_sym("i64"),
            sexp(al_sym("if"), al_sym("a64"), int64_t{64}, int64_t{1})
          ),
          sexp(
            al_sym("nr_mp"),
            al_sym("i64"),
            sexp(al_sym("if"), al_sym("a64"), int64_t{222}, int64_t{9})
          ),
          sexp(
            al_sym("nr_pr"),
            al_sym("i64"),
            sexp(al_sym("if"), al_sym("a64"), int64_t{226}, int64_t{10})
          ),
          sexp(
            al_sym("nr_mu"),
            al_sym("i64"),
            sexp(al_sym("if"), al_sym("a64"), int64_t{215}, int64_t{11})
          ),
          sexp(
            al_sym("nr_ex"),
            al_sym("i64"),
            sexp(al_sym("if"), al_sym("a64"), int64_t{93}, int64_t{60})
          ),
          sexp(
            al_sym("nr_eg"),
            al_sym("i64"),
            sexp(al_sym("if"), al_sym("a64"), int64_t{94}, int64_t{231})
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{0},
          int64_t{32},
          int64_t{0},
          int64_t{0},
          int64_t{4}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{1},
          int64_t{21},
          int64_t{0},
          int64_t{32},
          al_sym("arch_c")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{2},
          int64_t{32},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{3},
          int64_t{21},
          int64_t{6},
          int64_t{0},
          al_sym("nr_rd")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{4},
          int64_t{21},
          int64_t{9},
          int64_t{0},
          al_sym("nr_wr")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{5},
          int64_t{21},
          int64_t{12},
          int64_t{0},
          al_sym("nr_mp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{6},
          int64_t{21},
          int64_t{21},
          int64_t{0},
          al_sym("nr_pr")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{7},
          int64_t{21},
          int64_t{25},
          int64_t{0},
          al_sym("nr_mu")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{8},
          int64_t{21},
          int64_t{24},
          int64_t{0},
          al_sym("nr_ex")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{9},
          int64_t{21},
          int64_t{23},
          int64_t{24},
          al_sym("nr_eg")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{10},
          int64_t{32},
          int64_t{0},
          int64_t{0},
          int64_t{20}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{11},
          int64_t{21},
          int64_t{0},
          int64_t{22},
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{12},
          int64_t{32},
          int64_t{0},
          int64_t{0},
          int64_t{16}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{13},
          int64_t{21},
          int64_t{19},
          int64_t{20},
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{14},
          int64_t{32},
          int64_t{0},
          int64_t{0},
          int64_t{20}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{15},
          int64_t{21},
          int64_t{0},
          int64_t{18},
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{16},
          int64_t{32},
          int64_t{0},
          int64_t{0},
          int64_t{16}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{17},
          int64_t{21},
          int64_t{15},
          int64_t{16},
          int64_t{1}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{18},
          int64_t{32},
          int64_t{0},
          int64_t{0},
          int64_t{36}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{19},
          int64_t{21},
          int64_t{0},
          int64_t{14},
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{20},
          int64_t{32},
          int64_t{0},
          int64_t{0},
          int64_t{32}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{21},
          int64_t{69},
          int64_t{12},
          int64_t{0},
          int64_t{4}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{22},
          int64_t{32},
          int64_t{0},
          int64_t{0},
          int64_t{40}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{23},
          int64_t{69},
          int64_t{0},
          int64_t{10},
          int64_t{32}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{24},
          int64_t{32},
          int64_t{0},
          int64_t{0},
          int64_t{52}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{25},
          int64_t{21},
          int64_t{0},
          int64_t{8},
          int64_t{4294967295LL}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{26},
          int64_t{32},
          int64_t{0},
          int64_t{0},
          int64_t{48}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{27},
          int64_t{21},
          int64_t{5},
          int64_t{6},
          int64_t{4294967295LL}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{28},
          int64_t{32},
          int64_t{0},
          int64_t{0},
          int64_t{36}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{29},
          int64_t{21},
          int64_t{0},
          int64_t{4},
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{30},
          int64_t{32},
          int64_t{0},
          int64_t{0},
          int64_t{32}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{31},
          int64_t{69},
          int64_t{0},
          int64_t{1},
          int64_t{2}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{32},
          int64_t{69},
          int64_t{1},
          int64_t{0},
          int64_t{4}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{33},
          int64_t{6},
          int64_t{0},
          int64_t{0},
          int64_t{2147418112}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_emit_bpf_ins",
          al_sym("bi"),
          int64_t{34},
          int64_t{6},
          int64_t{0},
          int64_t{0},
          int64_t{2147483648LL}
        ),
        sexp(al_sym("ret"), int64_t{35})
      )
    )
  );
}

/// Part 02 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: iso_mk_pair/mk_err/now_ms, iso_write_timed, iso_read_timed.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_iso_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_mk_pair",
      sexp(sexp(al_sym("tag"), al_sym("val")), sexp(al_sym("payload"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{32})),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{8296}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, int64_t{2}),
        sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("tag")),
        sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{24}, al_sym("payload")),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_mk_err",
      sexp(sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("esym"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_intern_buf",
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_err")),
                  int64_t{2}
                ),
                int64_t{16}
              ),
              int64_t{3}
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_w2s_iso_mk_pair", al_sym("esym"), al_sym("msg"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_now_ms",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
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
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("+"),
            sexp(
              al_sym("*"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ts"), int64_t{0}),
              int64_t{1000}
            ),
            sexp(
              al_sym("sdiv"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ts"), int64_t{8}),
              int64_t{1000000}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_write_timed",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf_in"), al_sym("i64")),
        sexp(al_sym("n_in"), al_sym("i64")),
        sexp(al_sym("deadline_ms"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("buf"), al_sym("i64"), al_sym("buf_in")),
          sexp(al_sym("rem"), al_sym("i64"), al_sym("n_in")),
          sexp(
            al_sym("pfd"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          ),
          sexp(
            al_sym("ts"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("left_ms"),
                al_sym("i64"),
                sexp(al_sym("-"), al_sym("deadline_ms"), sexp(al_sym("call"), "rt_w2s_iso_now_ms"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("left_ms"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-2})
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("pfd")),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("fd"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i16"),
              sexp(al_sym("i64->ptr"), al_sym("pfd")),
              int64_t{4},
              sexp(al_sym("trunc"), al_sym("i16"), int64_t{4})
            ),
            sexp(
              al_sym("store"),
              al_sym("i16"),
              sexp(al_sym("i64->ptr"), al_sym("pfd")),
              int64_t{6},
              sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ts")),
              int64_t{0},
              sexp(al_sym("sdiv"), al_sym("left_ms"), int64_t{1000})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ts")),
              int64_t{8},
              sexp(
                al_sym("*"),
                sexp(al_sym("srem"), al_sym("left_ms"), int64_t{1000}),
                int64_t{1000000}
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("prc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("ppoll"),
                    al_sym("pfd"),
                    int64_t{1},
                    al_sym("ts"),
                    int64_t{0},
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("prc"), int64_t{-4}),
                sexp(al_sym("continue"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("prc"), int64_t{0}),
                sexp(al_sym("ret"), int64_t{-2})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("prc"), int64_t{0}),
                sexp(al_sym("ret"), int64_t{-1})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rev"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i16"), sexp(al_sym("i64->ptr"), al_sym("pfd")), int64_t{6})
                      ),
                      int64_t{65535}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rev"), int64_t{56}), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("rev"), int64_t{4}), int64_t{0}),
                  sexp(al_sym("continue"))
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("chunk"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("rem"), int64_t{4096}),
                      int64_t{4096},
                      al_sym("rem")
                    )
                  ),
                  sexp(
                    al_sym("wrc"),
                    al_sym("i64"),
                    sexp(al_sym("sys"), al_sym("write"), al_sym("fd"), al_sym("buf"), al_sym("chunk"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("wrc"), int64_t{-4}),
                    sexp(al_sym("=="), al_sym("wrc"), int64_t{-11})
                  ),
                  sexp(al_sym("continue"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), al_sym("wrc"), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(al_sym("set!"), al_sym("buf"), sexp(al_sym("+"), al_sym("buf"), al_sym("wrc"))),
                sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), al_sym("wrc")))
              )
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_read_timed",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf_in"), al_sym("i64")),
        sexp(al_sym("n_in"), al_sym("i64")),
        sexp(al_sym("deadline_ms"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("buf"), al_sym("i64"), al_sym("buf_in")),
          sexp(al_sym("rem"), al_sym("i64"), al_sym("n_in")),
          sexp(
            al_sym("pfd"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          ),
          sexp(
            al_sym("ts"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("left_ms"),
                al_sym("i64"),
                sexp(al_sym("-"), al_sym("deadline_ms"), sexp(al_sym("call"), "rt_w2s_iso_now_ms"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("left_ms"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-2})
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("pfd")),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("fd"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i16"),
              sexp(al_sym("i64->ptr"), al_sym("pfd")),
              int64_t{4},
              sexp(al_sym("trunc"), al_sym("i16"), int64_t{1})
            ),
            sexp(
              al_sym("store"),
              al_sym("i16"),
              sexp(al_sym("i64->ptr"), al_sym("pfd")),
              int64_t{6},
              sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ts")),
              int64_t{0},
              sexp(al_sym("sdiv"), al_sym("left_ms"), int64_t{1000})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ts")),
              int64_t{8},
              sexp(
                al_sym("*"),
                sexp(al_sym("srem"), al_sym("left_ms"), int64_t{1000}),
                int64_t{1000000}
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("prc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("ppoll"),
                    al_sym("pfd"),
                    int64_t{1},
                    al_sym("ts"),
                    int64_t{0},
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("prc"), int64_t{-4}),
                sexp(al_sym("continue"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("prc"), int64_t{0}),
                sexp(al_sym("ret"), int64_t{-2})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("prc"), int64_t{0}),
                sexp(al_sym("ret"), int64_t{-1})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rev"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i16"), sexp(al_sym("i64->ptr"), al_sym("pfd")), int64_t{6})
                      ),
                      int64_t{65535}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("rev"), int64_t{1}), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{-1})
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rrc"),
                    al_sym("i64"),
                    sexp(al_sym("sys"), al_sym("read"), al_sym("fd"), al_sym("buf"), al_sym("rem"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("rrc"), int64_t{-4}),
                    sexp(al_sym("=="), al_sym("rrc"), int64_t{-11})
                  ),
                  sexp(al_sym("continue"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), al_sym("rrc"), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(al_sym("set!"), al_sym("buf"), sexp(al_sym("+"), al_sym("buf"), al_sym("rrc"))),
                sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), al_sym("rrc")))
              )
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  );
}

/// Part 03 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: iso_read_exact .. iso_dup3_retry.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_iso_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_read_exact",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf_in"), al_sym("i64")),
        sexp(al_sym("n_in"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("buf"), al_sym("i64"), al_sym("buf_in")),
          sexp(al_sym("rem"), al_sym("i64"), al_sym("n_in"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(al_sym("sys"), al_sym("read"), al_sym("fd"), al_sym("buf"), al_sym("rem"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
              sexp(al_sym("continue"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("buf"), sexp(al_sym("+"), al_sym("buf"), al_sym("rc"))),
            sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), al_sym("rc")))
          )
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_write_all_chk",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf_in"), al_sym("i64")),
        sexp(al_sym("n_in"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("buf"), al_sym("i64"), al_sym("buf_in")),
          sexp(al_sym("rem"), al_sym("i64"), al_sym("n_in"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(al_sym("sys"), al_sym("write"), al_sym("fd"), al_sym("buf"), al_sym("rem"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
              sexp(al_sym("continue"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(al_sym("set!"), al_sym("buf"), sexp(al_sym("+"), al_sym("buf"), al_sym("rc"))),
            sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), al_sym("rc")))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_wait_reap",
      sexp(sexp(al_sym("pid"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("wst"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("wst")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("sys"),
              al_sym("wait4"),
              al_sym("pid"),
              al_sym("wst"),
              int64_t{0},
              int64_t{0}
            ),
            int64_t{-4}
          ),
          sexp(al_sym("set!"), al_sym("pid"), al_sym("pid"))
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("wst")), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_reap_err",
      sexp(sexp(al_sym("pid"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("wst"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          ),
          sexp(
            al_sym("ts"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
          ),
          sexp(al_sym("tries"), al_sym("i64"), int64_t{10}),
          sexp(al_sym("status"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("got"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("tries"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("wst")),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("wrc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("wait4"),
                  al_sym("pid"),
                  al_sym("wst"),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("wrc"), int64_t{-4}),
              sexp(al_sym("continue"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("wrc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("status"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("wst")), int64_t{0})
                  )
                ),
                sexp(al_sym("set!"), al_sym("got"), int64_t{1}),
                sexp(al_sym("break"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("wrc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("got"), int64_t{1}),
                sexp(al_sym("break"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("tries"), sexp(al_sym("-"), al_sym("tries"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("tries"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ts")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ts")),
                int64_t{8},
                int64_t{5000000}
              ),
              sexp(al_sym("sys-void"), al_sym("nanosleep"), al_sym("ts"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("got"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("sys-void"), al_sym("kill"), al_sym("pid"), int64_t{9}),
            sexp(
              al_sym("set!"),
              al_sym("status"),
              sexp(al_sym("call"), "rt_w2s_iso_wait_reap", al_sym("pid"))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("sig"), al_sym("i64"), sexp(al_sym("and"), al_sym("status"), int64_t{127}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sig"), int64_t{31}),
            sexp(
              al_sym("tailcall"),
              "rt_w2s_iso_mk_err",
              sexp(al_sym("data"), "rt_d_w2s_iso_seccomp")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sig"), int64_t{24}),
            sexp(al_sym("tailcall"), "rt_w2s_iso_mk_err", sexp(al_sym("data"), "rt_d_w2s_iso_xcpu"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sig"), int64_t{11}),
            sexp(al_sym("tailcall"), "rt_w2s_iso_mk_err", sexp(al_sym("data"), "rt_d_w2s_iso_segv"))
          ),
          sexp(al_sym("tailcall"), "rt_w2s_iso_mk_err", sexp(al_sym("data"), "rt_d_w2s_iso_term"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_move_fd_ge2",
      sexp(sexp(al_sym("fd_in"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("fd_in"), int64_t{2}),
        sexp(al_sym("ret"), al_sym("fd_in"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("nfd"),
            al_sym("i64"),
            sexp(al_sym("sys"), al_sym("fcntl"), al_sym("fd_in"), int64_t{0}, int64_t{3})
          )
        ),
        sexp(al_sym("ret"), al_sym("nfd"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_dup3_retry",
      sexp(sexp(al_sym("oldfd"), al_sym("i64")), sexp(al_sym("newfd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("oldfd"), al_sym("newfd")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), int64_t{1}, int64_t{1}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(al_sym("sys"), al_sym("dup3"), al_sym("oldfd"), al_sym("newfd"), int64_t{0})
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
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(al_sym("ret"), int64_t{-1})
    )
  );
}

/// Dead indexer anchor so sync-doc-links can resolve the `xa-jit-sandbox-isolated` builtin
/// (`rt_b_xa_jit_sandbox_isolated`) back to this split routine assembled by xa-air-rt-w2s-iso-part-04 below.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_iso_jit_sb_anchor() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_xa_jit_sandbox_isolated",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val"))
    )
  );
}

/// Child-process branch of rt_b_xa_jit_sandbox_isolated as a single quoted (if (== pid 0) ...)
/// sexp spliced into part-04. Keeps the exec argv/env setup logic in one place.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_iso_jit_sb_child() {
  return sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("pid"), int64_t{0}),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("fd_in"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_w2s_iso_move_fd_ge2", al_sym("p0_rd"))
        ),
        sexp(
          al_sym("fd_out"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_w2s_iso_move_fd_ge2", al_sym("p1_wr"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("fd_in"), int64_t{0}),
          sexp(al_sym("<"), al_sym("fd_out"), int64_t{0}),
          sexp(
            al_sym("<"),
            sexp(al_sym("call"), "rt_w2s_iso_dup3_retry", al_sym("fd_in"), int64_t{0}),
            int64_t{0}
          ),
          sexp(
            al_sym("<"),
            sexp(al_sym("call"), "rt_w2s_iso_dup3_retry", al_sym("fd_out"), int64_t{1}),
            int64_t{0}
          )
        ),
        sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{127})
      ),
      sexp(al_sym("sys-void"), al_sym("close"), int64_t{2}),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("fd_in"), int64_t{2}),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd_in"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("fd_out"), int64_t{2}),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd_out"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("<"),
          sexp(
            al_sym("sys"),
            al_sym("close_range"),
            int64_t{3},
            int64_t{4294967295LL},
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("cfd"), al_sym("i64"), int64_t{3})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<="), al_sym("cfd"), int64_t{1024}),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("cfd")),
            sexp(al_sym("set!"), al_sym("cfd"), sexp(al_sym("+"), al_sym("cfd"), int64_t{1}))
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("av_exec"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{40})),
          sexp(al_sym("ev_exec"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
          sexp(al_sym("notc"), al_sym("i64"), int64_t{0}),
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
          sexp(al_sym("ai"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("ai"), al_sym("argc")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ap"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("argv_base"), sexp(al_sym("shl"), al_sym("ai"), int64_t{3}))
                  ),
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ap"), int64_t{0}), sexp(al_sym("break"))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_w2s_cstr_eq",
                  al_sym("ap"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_dashdash")),
                      int64_t{2}
                    ),
                    int64_t{16}
                  )
                ),
                int64_t{0}
              ),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_w2s_cstr_eq",
                  al_sym("ap"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_notc_flag")),
                      int64_t{2}
                    ),
                    int64_t{16}
                  )
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("notc"), sexp(al_sym("or"), al_sym("notc"), int64_t{1})),
                sexp(al_sym("set!"), al_sym("ai"), sexp(al_sym("+"), al_sym("ai"), int64_t{1})),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_w2s_cstr_eq",
                  al_sym("ap"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_strict_flag")),
                      int64_t{2}
                    ),
                    int64_t{16}
                  )
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("notc"), sexp(al_sym("or"), al_sym("notc"), int64_t{2})),
                sexp(al_sym("set!"), al_sym("ai"), sexp(al_sym("+"), al_sym("ai"), int64_t{1})),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_call")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_args")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_arg")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_intarg")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_farg")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_farg2")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_larg")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_lman")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_out")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_oelf")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_ohex")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_jit")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_gcsz")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_gcth")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_bench")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_rinit")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_rstep")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_rrep")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_tsep")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_sfile")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_cstr_eq",
                    al_sym("ap"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_f_s")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                )
              ),
              sexp(al_sym("set!"), al_sym("ai"), sexp(al_sym("+"), al_sym("ai"), int64_t{2})),
              sexp(al_sym("set!"), al_sym("ai"), sexp(al_sym("+"), al_sym("ai"), int64_t{1}))
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("av_exec"),
          int64_t{0},
          sexp(
            al_sym("+"),
            sexp(
              al_sym("-"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_self_exe")),
              int64_t{2}
            ),
            int64_t{16}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("av_exec"),
          int64_t{8},
          sexp(
            al_sym("+"),
            sexp(
              al_sym("-"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_worker_flag")),
              int64_t{2}
            ),
            int64_t{16}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("notc"), int64_t{3}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("av_exec"),
              int64_t{16},
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_notc_flag")),
                  int64_t{2}
                ),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("av_exec"),
              int64_t{24},
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_strict_flag")),
                  int64_t{2}
                ),
                int64_t{16}
              )
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("av_exec"), int64_t{32}, int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("notc"), int64_t{1}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("av_exec"),
                int64_t{16},
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_notc_flag")),
                    int64_t{2}
                  ),
                  int64_t{16}
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("av_exec"), int64_t{24}, int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("notc"), int64_t{2}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("av_exec"),
                  int64_t{16},
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_iso_strict_flag")),
                      int64_t{2}
                    ),
                    int64_t{16}
                  )
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("av_exec"), int64_t{24}, int64_t{0})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("av_exec"), int64_t{16}, int64_t{0})
            )
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ev_exec"), int64_t{0}, int64_t{0}),
        sexp(
          al_sym("sys-void"),
          al_sym("execve"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("av_exec"), int64_t{0}),
          sexp(al_sym("ptr->i64"), al_sym("av_exec")),
          sexp(al_sym("ptr->i64"), al_sym("ev_exec"))
        ),
        sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{127})
      )
    )
  );
}

/// First three body expressions of the parent coordinator's (let ((deadline ...)) ...) block:
/// write encoded request length + payload, then read the 4-byte reply length prefix.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_iso_jit_sb_parent_io() {
  return sexp(
    sexp(
      al_sym("store"),
      al_sym("i32"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ipc_buf"), int64_t{20})),
      int64_t{0},
      sexp(al_sym("trunc"), al_sym("i32"), al_sym("enc_len"))
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("wrc"),
          al_sym("i64"),
          sexp(
            al_sym("call"),
            "rt_w2s_iso_write_timed",
            al_sym("p0_wr"),
            sexp(al_sym("+"), al_sym("ipc_buf"), int64_t{20}),
            sexp(al_sym("+"), al_sym("enc_len"), int64_t{4}),
            al_sym("deadline")
          )
        )
      ),
      sexp(al_sym("sys-void"), al_sym("close"), al_sym("p0_wr")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("wrc"), int64_t{-2}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("p1_rd")),
          sexp(al_sym("sys-void"), al_sym("kill"), al_sym("pid"), int64_t{9}),
          sexp(al_sym("call-void"), "rt_w2s_iso_wait_reap", al_sym("pid")),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ipc_buf"), int64_t{4198400}),
          sexp(
            al_sym("tailcall"),
            "rt_w2s_iso_mk_err",
            sexp(al_sym("data"), "rt_d_w2s_iso_timeout")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("wrc"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("p1_rd")),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ipc_buf"), int64_t{4198400}),
          sexp(al_sym("tailcall"), "rt_w2s_iso_reap_err", al_sym("pid"))
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("rrc"),
          al_sym("i64"),
          sexp(
            al_sym("call"),
            "rt_w2s_iso_read_timed",
            al_sym("p1_rd"),
            sexp(al_sym("+"), al_sym("ipc_buf"), int64_t{20}),
            int64_t{4},
            al_sym("deadline")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("rrc"), int64_t{-2}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("p1_rd")),
          sexp(al_sym("sys-void"), al_sym("kill"), al_sym("pid"), int64_t{9}),
          sexp(al_sym("call-void"), "rt_w2s_iso_wait_reap", al_sym("pid")),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ipc_buf"), int64_t{4198400}),
          sexp(
            al_sym("tailcall"),
            "rt_w2s_iso_mk_err",
            sexp(al_sym("data"), "rt_d_w2s_iso_timeout")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("rrc"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("p1_rd")),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ipc_buf"), int64_t{4198400}),
          sexp(al_sym("tailcall"), "rt_w2s_iso_reap_err", al_sym("pid"))
        )
      )
    )
  );
}

/// Fourth (final) body expression of the parent coordinator's (let ((deadline ...)) ...) block:
/// read reply payload, validate the wire packet, decode, and classify ok/err tag.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_iso_jit_sb_parent_decode() {
  return sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("rep_len"),
        al_sym("i64"),
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ipc_buf"), int64_t{20})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("rep_cap"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("mb"), int64_t{4096}),
          int64_t{4096},
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("mb"), int64_t{4194304}),
            int64_t{4194304},
            al_sym("mb")
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("<"), al_sym("rep_len"), int64_t{1}),
        sexp(al_sym("u>"), al_sym("rep_len"), al_sym("rep_cap"))
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("p1_rd")),
        sexp(al_sym("sys-void"), al_sym("kill"), al_sym("pid"), int64_t{9}),
        sexp(al_sym("call-void"), "rt_w2s_iso_wait_reap", al_sym("pid")),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ipc_buf"), int64_t{4198400}),
        sexp(
          al_sym("tailcall"),
          "rt_w2s_iso_mk_err",
          sexp(al_sym("data"), "rt_d_w2s_iso_inv_rep")
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("rrc2"),
          al_sym("i64"),
          sexp(
            al_sym("call"),
            "rt_w2s_iso_read_timed",
            al_sym("p1_rd"),
            sexp(al_sym("+"), al_sym("ipc_buf"), int64_t{24}),
            al_sym("rep_len"),
            al_sym("deadline")
          )
        )
      ),
      sexp(al_sym("sys-void"), al_sym("close"), al_sym("p1_rd")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("rrc2"), int64_t{-2}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("sys-void"), al_sym("kill"), al_sym("pid"), int64_t{9}),
          sexp(al_sym("call-void"), "rt_w2s_iso_wait_reap", al_sym("pid")),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ipc_buf"), int64_t{4198400}),
          sexp(
            al_sym("tailcall"),
            "rt_w2s_iso_mk_err",
            sexp(al_sym("data"), "rt_d_w2s_iso_timeout")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("rrc2"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ipc_buf"), int64_t{4198400}),
          sexp(al_sym("tailcall"), "rt_w2s_iso_reap_err", al_sym("pid"))
        )
      )
    ),
    sexp(al_sym("sys-void"), al_sym("kill"), al_sym("pid"), int64_t{9}),
    sexp(al_sym("call-void"), "rt_w2s_iso_wait_reap", al_sym("pid")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("bgt"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{24})),
        sexp(al_sym("nb0"), al_sym("i64"), sexp(al_sym("shr"), al_sym("mb"), int64_t{3})),
        sexp(
          al_sym("nb1"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("nb0"), int64_t{512}),
            int64_t{512},
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("nb0"), int64_t{262144}),
              int64_t{262144},
              al_sym("nb0")
            )
          )
        ),
        sexp(al_sym("mb0"), al_sym("i64"), sexp(al_sym("shr"), al_sym("mb"), int64_t{8})),
        sexp(
          al_sym("mb1"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("mb0"), int64_t{64}),
            int64_t{64},
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("mb0"), int64_t{65536}),
              int64_t{65536},
              al_sym("mb0")
            )
          )
        ),
        sexp(al_sym("rbuf"), al_sym("i64"), sexp(al_sym("+"), al_sym("ipc_buf"), int64_t{24})),
        sexp(
          al_sym("rend"),
          al_sym("i64"),
          sexp(al_sym("+"), al_sym("rbuf"), al_sym("rep_len"))
        )
      ),
      sexp(al_sym("store"), al_sym("i64"), al_sym("bgt"), int64_t{0}, int64_t{1024}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("bgt"), int64_t{8}, al_sym("nb1")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("bgt"), int64_t{16}, al_sym("mb1")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("call"),
            "rt_w2p_validate_wire",
            al_sym("rbuf"),
            al_sym("rend"),
            int64_t{0},
            sexp(al_sym("ptr->i64"), al_sym("bgt"))
          ),
          al_sym("rend")
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ipc_buf"), int64_t{4198400}),
          sexp(
            al_sym("tailcall"),
            "rt_w2s_iso_mk_err",
            sexp(al_sym("data"), "rt_d_w2s_iso_inv_rep")
          )
        )
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
        sexp(
          al_sym("ok_i"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
        int64_t{0},
        al_sym("ipc_buf")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
        int64_t{0},
        int64_t{4198400}
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rep"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_w2s_iso_decode_from",
              sexp(al_sym("+"), al_sym("ipc_buf"), int64_t{24}),
              al_sym("rep_len"),
              al_sym("ok_i")
            )
          ),
          sexp(
            al_sym("ok"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ok_i")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ipc_buf"), int64_t{4198400}),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
          sexp(
            al_sym("tailcall"),
            "rt_w2s_iso_mk_err",
            sexp(al_sym("data"), "rt_d_w2s_iso_inv_rep")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("rep")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rw"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("tailcall"),
              "rt_w2s_iso_mk_err",
              sexp(al_sym("data"), "rt_d_w2s_iso_mal_rep")
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("rw"), int64_t{5}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{0}),
                    int64_t{248}
                  ),
                  int64_t{104}
                ),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{8}),
                  int64_t{2}
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w2s_iso_mk_err",
                sexp(al_sym("data"), "rt_d_w2s_iso_mal_rep")
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("tag_v"),
                  al_sym("val"),
                  sexp(al_sym("load"), al_sym("val"), al_sym("rp"), int64_t{16})
                ),
                sexp(
                  al_sym("ok_sym"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_intern_buf",
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_ok")),
                        int64_t{2}
                      ),
                      int64_t{16}
                    ),
                    int64_t{2}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("val->i64"), al_sym("tag_v")),
                  sexp(al_sym("val->i64"), al_sym("ok_sym"))
                ),
                sexp(al_sym("ret"), al_sym("rep"))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("rp2"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("rep")), int64_t{5})
                    )
                  ),
                  sexp(
                    al_sym("tag2"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), al_sym("rp2"), int64_t{16})
                  ),
                  sexp(
                    al_sym("err_sym"),
                    al_sym("val"),
                    sexp(
                      al_sym("call"),
                      "rt_intern_buf",
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("-"),
                          sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_err")),
                          int64_t{2}
                        ),
                        int64_t{16}
                      ),
                      int64_t{3}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("val->i64"), al_sym("tag2")),
                    sexp(al_sym("val->i64"), al_sym("err_sym"))
                  ),
                  sexp(al_sym("ret"), al_sym("rep"))
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w2s_iso_mk_err",
                sexp(al_sym("data"), "rt_d_w2s_iso_mal_rep")
              )
            )
          )
        )
      )
    )
  );
}

/// Parent coordinator block (let ((deadline ...)) ...) assembled from the I/O prelude and
/// the reply decode tail. Byte-identical to the pre-split single-let form.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_iso_jit_sb_parent() {
  return al_append(al_append(al_list(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("deadline"),
        al_sym("i64"),
        sexp(al_sym("+"), sexp(al_sym("call"), "rt_w2s_iso_now_ms"), al_sym("tmo_ms"))
      )
    )
  ), xa_air_rt_w2s_iso_jit_sb_parent_io()), al_list(xa_air_rt_w2s_iso_jit_sb_parent_decode()));
}

/// Part 04 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: rt_b_xa_jit_sandbox_isolated.
/// Assembled via list/cons/append over 4 same-shard helpers (child branch, parent I/O prelude, parent
/// decode tail, and the parent (let ((deadline ...)) ...) wrapper); the emitted (routine ...) s-expression
/// is byte-identical to the pre-split form so wire/seccomp semantics and syscall numbers are preserved.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_iso_part_04() {
  return al_list(
    al_list(
      al_sym("routine"),
      "rt_b_xa_jit_sandbox_isolated",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
            sexp(al_sym("=="), al_sym("sb"), int64_t{1})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_sb_cap_err"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("argc"), int64_t{6}),
          sexp(al_sym("!="), al_sym("argc"), int64_t{7})
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w2s_iso_mk_err",
          sexp(al_sym("data"), "rt_d_w2s_iso_arity")
        )
      ),
      al_list(
        al_sym("let*"),
        sexp(
          sexp(al_sym("av"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("argv"))),
          sexp(
            al_sym("forms"),
            al_sym("val"),
            sexp(
              al_sym("loadx"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("av")),
              int64_t{0},
              int64_t{8},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("fn_name"),
            al_sym("val"),
            sexp(
              al_sym("loadx"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("av")),
              int64_t{1},
              int64_t{8},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("fn_args"),
            al_sym("val"),
            sexp(
              al_sym("loadx"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("av")),
              int64_t{2},
              int64_t{8},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("caps"),
            al_sym("val"),
            sexp(
              al_sym("loadx"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("av")),
              int64_t{3},
              int64_t{8},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("mem_v"),
            al_sym("val"),
            sexp(
              al_sym("loadx"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("av")),
              int64_t{4},
              int64_t{8},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("steps_v"),
            al_sym("val"),
            sexp(
              al_sym("loadx"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("av")),
              int64_t{5},
              int64_t{8},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("fw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("forms"))),
            sexp(al_sym("ftg"), al_sym("i64"), sexp(al_sym("and"), al_sym("fw"), int64_t{7}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("fw"), int64_t{7}),
              sexp(al_sym("!="), al_sym("ftg"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), al_sym("ftg"), int64_t{2}),
                sexp(
                  al_sym("u>"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("fw"), int64_t{2})),
                    int64_t{8}
                  ),
                  int64_t{1048576}
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w2s_iso_mk_err",
                sexp(al_sym("data"), "rt_d_w2s_iso_forms")
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("fnw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("fn_name")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fnw"), int64_t{7}), int64_t{2}),
            sexp(al_sym("tailcall"), "rt_w2s_iso_mk_err", sexp(al_sym("data"), "rt_d_w2s_iso_fn"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("fno"), al_sym("i64"), sexp(al_sym("-"), al_sym("fnw"), int64_t{2})),
              sexp(
                al_sym("fnlen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fno")), int64_t{8})
              ),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("fnlen"), int64_t{1}),
                sexp(al_sym(">"), al_sym("fnlen"), int64_t{255})
              ),
              sexp(al_sym("tailcall"), "rt_w2s_iso_mk_err", sexp(al_sym("data"), "rt_d_w2s_iso_fn"))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("fnlen")),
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
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("fno"), int64_t{16})),
                      al_sym("i")
                    )
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("tailcall"), "rt_w2s_iso_mk_err", sexp(al_sym("data"), "rt_d_w2s_iso_fn"))
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("aw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("fn_args")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("aw"), int64_t{7}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("aw"), int64_t{7}), int64_t{1})
            ),
            sexp(al_sym("tailcall"), "rt_w2s_iso_mk_err", sexp(al_sym("data"), "rt_d_w2s_iso_args"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("cw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("caps")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("cw"), int64_t{7}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("cw"), int64_t{7}), int64_t{2}),
                sexp(al_sym("tailcall"), "rt_w2s_iso_mk_err", sexp(al_sym("data"), "rt_d_w2s_iso_caps"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("co"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cw"), int64_t{2}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("co"), int64_t{8}),
                      int64_t{4}
                    ),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i32"), al_sym("co"), int64_t{16})
                      ),
                      int64_t{1701736302}
                    )
                  ),
                  sexp(al_sym("tailcall"), "rt_w2s_iso_mk_err", sexp(al_sym("data"), "rt_d_w2s_iso_caps"))
                )
              )
            )
          )
        ),
        al_list(
          al_sym("let"),
          sexp(
            sexp(al_sym("mw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("mem_v"))),
            sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("steps_v")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mw"), int64_t{7}), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{0})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w2s_iso_mk_err",
              sexp(al_sym("data"), "rt_d_w2s_iso_limits")
            )
          ),
          al_list(
            al_sym("let"),
            sexp(
              sexp(al_sym("mb"), al_sym("i64"), sexp(al_sym("sar"), al_sym("mw"), int64_t{3})),
              sexp(al_sym("ms"), al_sym("i64"), sexp(al_sym("sar"), al_sym("sw"), int64_t{3})),
              sexp(al_sym("tmo_ms"), al_sym("i64"), int64_t{5000})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("mb"), int64_t{1}),
                sexp(al_sym(">"), al_sym("mb"), int64_t{67108864}),
                sexp(al_sym("<"), al_sym("ms"), int64_t{1}),
                sexp(al_sym(">"), al_sym("ms"), int64_t{1000000000})
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w2s_iso_mk_err",
                sexp(al_sym("data"), "rt_d_w2s_iso_limits")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("argc"), int64_t{7}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("tw"),
                    al_sym("i64"),
                    sexp(
                      al_sym("val->i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("av")),
                        int64_t{6},
                        int64_t{8},
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("tw"), int64_t{7}), int64_t{0}),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w2s_iso_mk_err",
                    sexp(al_sym("data"), "rt_d_w2s_iso_limits")
                  )
                ),
                sexp(al_sym("set!"), al_sym("tmo_ms"), sexp(al_sym("sar"), al_sym("tw"), int64_t{3})),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("tmo_ms"), int64_t{1}),
                    sexp(al_sym(">"), al_sym("tmo_ms"), int64_t{60000})
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w2s_iso_mk_err",
                    sexp(al_sym("data"), "rt_d_w2s_iso_limits")
                  )
                )
              )
            ),
            al_list(
              al_sym("let*"),
              sexp(
                sexp(al_sym("req_p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{56})),
                sexp(al_sym("req_pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("req_p")))
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("req_pp"), int64_t{0}, int64_t{14440}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("req_pp"), int64_t{8}, int64_t{5}),
              sexp(
                al_sym("storex"),
                al_sym("val"),
                al_sym("req_pp"),
                int64_t{0},
                int64_t{8},
                int64_t{16},
                al_sym("forms")
              ),
              sexp(
                al_sym("storex"),
                al_sym("val"),
                al_sym("req_pp"),
                int64_t{1},
                int64_t{8},
                int64_t{16},
                al_sym("fn_name")
              ),
              sexp(
                al_sym("storex"),
                al_sym("val"),
                al_sym("req_pp"),
                int64_t{2},
                int64_t{8},
                int64_t{16},
                al_sym("fn_args")
              ),
              sexp(
                al_sym("storex"),
                al_sym("val"),
                al_sym("req_pp"),
                int64_t{3},
                int64_t{8},
                int64_t{16},
                al_sym("mem_v")
              ),
              sexp(
                al_sym("storex"),
                al_sym("val"),
                al_sym("req_pp"),
                int64_t{4},
                int64_t{8},
                int64_t{16},
                al_sym("steps_v")
              ),
              sexp(
                al_sym("call-void"),
                "rt_ext_bytes_prescan_no_host",
                sexp(al_sym("val->i64"), al_sym("fn_args"))
              ),
              al_list(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("req"),
                    al_sym("val"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("req_p"), int64_t{5}))
                  ),
                  sexp(
                    al_sym("ipc_buf"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sys"),
                      al_sym("mmap"),
                      int64_t{0},
                      int64_t{4198400},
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
                    sexp(al_sym("<="), al_sym("ipc_buf"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("ipc_buf"), int64_t{-4096})
                  ),
                  sexp(al_sym("tailcall"), "rt_w2s_iso_mk_err", sexp(al_sym("data"), "rt_d_w2s_iso_enc"))
                ),
                al_list(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("enc_len"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_w2s_iso_encode_into",
                        al_sym("req"),
                        sexp(al_sym("+"), al_sym("ipc_buf"), int64_t{24}),
                        int64_t{4194304}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("<="), al_sym("enc_len"), int64_t{0}),
                      sexp(al_sym("u>"), al_sym("enc_len"), int64_t{4194304})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ipc_buf"), int64_t{4198400}),
                      sexp(al_sym("tailcall"), "rt_w2s_iso_mk_err", sexp(al_sym("data"), "rt_d_w2s_iso_enc"))
                    )
                  ),
                  al_list(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("p0"),
                        al_sym("i64"),
                        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
                      ),
                      sexp(
                        al_sym("p1"),
                        al_sym("i64"),
                        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("<"),
                        sexp(al_sym("sys"), al_sym("pipe2"), al_sym("p0"), int64_t{524288}),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ipc_buf"), int64_t{4198400}),
                        sexp(al_sym("tailcall"), "rt_w2s_iso_mk_err", sexp(al_sym("data"), "rt_d_w2s_iso_pipe"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("<"),
                        sexp(al_sym("sys"), al_sym("pipe2"), al_sym("p1"), int64_t{524288}),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("sys-void"),
                          al_sym("close"),
                          sexp(
                            al_sym("sext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p0")), int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("sys-void"),
                          al_sym("close"),
                          sexp(
                            al_sym("sext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p0")), int64_t{4})
                          )
                        ),
                        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ipc_buf"), int64_t{4198400}),
                        sexp(al_sym("tailcall"), "rt_w2s_iso_mk_err", sexp(al_sym("data"), "rt_d_w2s_iso_pipe"))
                      )
                    ),
                    al_list(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("p0_rd"),
                          al_sym("i64"),
                          sexp(
                            al_sym("sext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p0")), int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("p0_wr"),
                          al_sym("i64"),
                          sexp(
                            al_sym("sext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p0")), int64_t{4})
                          )
                        ),
                        sexp(
                          al_sym("p1_rd"),
                          al_sym("i64"),
                          sexp(
                            al_sym("sext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p1")), int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("p1_wr"),
                          al_sym("i64"),
                          sexp(
                            al_sym("sext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p1")), int64_t{4})
                          )
                        ),
                        sexp(
                          al_sym("pid"),
                          al_sym("i64"),
                          sexp(
                            al_sym("sys"),
                            al_sym("clone"),
                            int64_t{17},
                            int64_t{0},
                            int64_t{0},
                            int64_t{0},
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("pid"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("sys-void"), al_sym("close"), al_sym("p0_rd")),
                          sexp(al_sym("sys-void"), al_sym("close"), al_sym("p0_wr")),
                          sexp(al_sym("sys-void"), al_sym("close"), al_sym("p1_rd")),
                          sexp(al_sym("sys-void"), al_sym("close"), al_sym("p1_wr")),
                          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ipc_buf"), int64_t{4198400}),
                          sexp(al_sym("tailcall"), "rt_w2s_iso_mk_err", sexp(al_sym("data"), "rt_d_w2s_iso_fork"))
                        )
                      ),
                      xa_air_rt_w2s_iso_jit_sb_child(),
                      sexp(al_sym("sys-void"), al_sym("close"), al_sym("p0_rd")),
                      sexp(al_sym("sys-void"), al_sym("close"), al_sym("p1_wr")),
                      xa_air_rt_w2s_iso_jit_sb_parent()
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

/// Part 05 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: iso_set_rlimit, iso_prctl.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_iso_part_05() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_set_rlimit",
      sexp(sexp(al_sym("res"), al_sym("i64")), sexp(al_sym("lim_in"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("rl"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("rl_i"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("rl"))),
          sexp(al_sym("lim"), al_sym("i64"), al_sym("lim_in"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("sys"),
              al_sym("prlimit64"),
              int64_t{0},
              al_sym("res"),
              int64_t{0},
              al_sym("rl_i")
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hmax"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("rl"), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("hmax"), al_sym("lim")),
              sexp(al_sym("set!"), al_sym("lim"), al_sym("hmax"))
            )
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("rl"), int64_t{0}, al_sym("lim")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("rl"), int64_t{8}, al_sym("lim")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("<"),
            sexp(
              al_sym("sys"),
              al_sym("prlimit64"),
              int64_t{0},
              al_sym("res"),
              al_sym("rl_i"),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{125})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_iso_prctl",
      sexp(sexp(al_sym("opt"), al_sym("i64")), sexp(al_sym("a2"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("<"),
          sexp(
            al_sym("sys"),
            al_sym("prctl"),
            al_sym("opt"),
            al_sym("a2"),
            int64_t{0},
            int64_t{0},
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{124})
      )
    )
  );
}

/// Part 06 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: rt_sandbox_worker_main.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_iso_part_06() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_sandbox_worker_main",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_w2s_iso_set_rlimit", int64_t{4}, int64_t{0}),
      sexp(al_sym("call-void"), "rt_w2s_iso_set_rlimit", int64_t{1}, int64_t{0}),
      sexp(al_sym("call-void"), "rt_w2s_iso_set_rlimit", int64_t{6}, int64_t{0}),
      sexp(al_sym("call-void"), "rt_w2s_iso_set_rlimit", int64_t{7}, int64_t{4}),
      sexp(al_sym("call-void"), "rt_w2s_iso_set_rlimit", int64_t{0}, int64_t{60}),
      sexp(al_sym("call-void"), "rt_w2s_iso_set_rlimit", int64_t{9}, int64_t{536870912}),
      sexp(al_sym("call-void"), "rt_w2s_iso_prctl", int64_t{1}, int64_t{9}),
      sexp(al_sym("call-void"), "rt_w2s_iso_prctl", int64_t{4}, int64_t{0}),
      sexp(al_sym("call-void"), "rt_w2s_iso_prctl", int64_t{38}, int64_t{1}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("bpf_buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{512})),
          sexp(
            al_sym("n_insns"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_build_seccomp_bpf", al_sym("bpf_buf"), sexp(al_sym("arch-id")))
          ),
          sexp(al_sym("prog"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i16"),
          al_sym("prog"),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i16"), al_sym("n_insns"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("prog"),
          int64_t{8},
          sexp(al_sym("ptr->i64"), al_sym("bpf_buf"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("sys"),
              al_sym("seccomp"),
              int64_t{1},
              int64_t{0},
              sexp(al_sym("ptr->i64"), al_sym("prog"))
            ),
            int64_t{0}
          ),
          sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{123})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ipc_buf"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              int64_t{4198400},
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
            sexp(al_sym("<="), al_sym("ipc_buf"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("ipc_buf"), int64_t{-4096})
          ),
          sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_w2s_iso_read_exact",
              int64_t{0},
              sexp(al_sym("+"), al_sym("ipc_buf"), int64_t{20}),
              int64_t{4}
            ),
            int64_t{0}
          ),
          sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("req_len"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ipc_buf"), int64_t{20})),
                  int64_t{0}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("req_len"), int64_t{1}),
              sexp(al_sym("u>"), al_sym("req_len"), int64_t{4194304})
            ),
            sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("call"),
                "rt_w2s_iso_read_exact",
                int64_t{0},
                sexp(al_sym("+"), al_sym("ipc_buf"), int64_t{24}),
                al_sym("req_len")
              ),
              int64_t{0}
            ),
            sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ok_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
              ),
              sexp(
                al_sym("req"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_w2s_iso_decode_from",
                  sexp(al_sym("+"), al_sym("ipc_buf"), int64_t{24}),
                  al_sym("req_len"),
                  al_sym("ok_i")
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
                  sexp(al_sym("i64->ptr"), al_sym("ok_i")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("req")))),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rw"), int64_t{7}), int64_t{5}),
                sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("rw"), int64_t{5}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{0}),
                        int64_t{248}
                      ),
                      int64_t{104}
                    ),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{8}),
                      int64_t{5}
                    )
                  ),
                  sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1})
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("forms"),
                      al_sym("val"),
                      sexp(al_sym("load"), al_sym("val"), al_sym("rp"), int64_t{16})
                    ),
                    sexp(
                      al_sym("fn_name"),
                      al_sym("val"),
                      sexp(al_sym("load"), al_sym("val"), al_sym("rp"), int64_t{24})
                    ),
                    sexp(
                      al_sym("fn_args"),
                      al_sym("val"),
                      sexp(al_sym("load"), al_sym("val"), al_sym("rp"), int64_t{32})
                    ),
                    sexp(
                      al_sym("mem_v"),
                      al_sym("val"),
                      sexp(al_sym("load"), al_sym("val"), al_sym("rp"), int64_t{40})
                    ),
                    sexp(al_sym("mem_v_orig"), al_sym("val"), al_sym("mem_v")),
                    sexp(
                      al_sym("steps_v"),
                      al_sym("val"),
                      sexp(al_sym("load"), al_sym("val"), al_sym("rp"), int64_t{48})
                    ),
                    sexp(al_sym("rep"), al_sym("val"), sexp(nullptr)),
                    sexp(al_sym("parse_err"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("forms")), int64_t{7}),
                      int64_t{2}
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("fo"),
                          al_sym("ptr"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("forms")), int64_t{2})
                          )
                        ),
                        sexp(al_sym("mw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("mem_v"))),
                        sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("steps_v")))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("u>"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("fo"), int64_t{8}),
                            int64_t{1048576}
                          ),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mw"), int64_t{7}), int64_t{0}),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{0})
                        ),
                        sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1})
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(al_sym("mb"), al_sym("i64"), sexp(al_sym("sar"), al_sym("mw"), int64_t{3})),
                          sexp(al_sym("ms"), al_sym("i64"), sexp(al_sym("sar"), al_sym("sw"), int64_t{3}))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("<"), al_sym("mb"), int64_t{1}),
                            sexp(al_sym(">"), al_sym("mb"), int64_t{67108864}),
                            sexp(al_sym("<"), al_sym("ms"), int64_t{1}),
                            sexp(al_sym(">"), al_sym("ms"), int64_t{1000000000})
                          ),
                          sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1})
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(al_sym("pav"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
                            sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
                            sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
                            sexp(al_sym("cur_hl"), al_sym("i64"), sexp(al_sym("hl-get")))
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                            int64_t{0},
                            al_sym("cur_hp")
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{368})),
                            int64_t{0},
                            al_sym("cur_hl")
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{416})),
                            int64_t{0},
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{424})),
                            int64_t{0},
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(sexp(al_sym("end_mb"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur_hp"), al_sym("mb")))),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("and"),
                                sexp(al_sym("u>="), al_sym("end_mb"), al_sym("cur_hp")),
                                sexp(al_sym("u<"), al_sym("end_mb"), al_sym("cur_hl"))
                              ),
                              sexp(al_sym("hl-set"), al_sym("end_mb"))
                            )
                          ),
                          sexp(al_sym("store"), al_sym("val"), al_sym("pav"), int64_t{0}, al_sym("forms")),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("pres"),
                                al_sym("val"),
                                sexp(
                                  al_sym("call-rt"),
                                  "rt_jit_invoke_tramp",
                                  sexp(al_sym("sym-addr"), "rt_parse_lisp"),
                                  int64_t{1},
                                  sexp(al_sym("ptr->i64"), al_sym("pav")),
                                  int64_t{2},
                                  al_sym("ms"),
                                  al_sym("mb"),
                                  int64_t{0}
                                )
                              ),
                              sexp(
                                al_sym("orig_hl"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{368})),
                                  int64_t{0}
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), al_sym("orig_hl"), int64_t{0}),
                              sexp(al_sym("hl-set"), al_sym("orig_hl"))
                            ),
                            sexp(
                              al_sym("let*"),
                              sexp(
                                sexp(
                                  al_sym("prp"),
                                  al_sym("ptr"),
                                  sexp(
                                    al_sym("i64->ptr"),
                                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pres")), int64_t{5})
                                  )
                                ),
                                sexp(
                                  al_sym("ptag"),
                                  al_sym("val"),
                                  sexp(al_sym("load"), al_sym("val"), al_sym("prp"), int64_t{16})
                                ),
                                sexp(
                                  al_sym("pval"),
                                  al_sym("val"),
                                  sexp(al_sym("load"), al_sym("val"), al_sym("prp"), int64_t{24})
                                ),
                                sexp(
                                  al_sym("ok_sym"),
                                  al_sym("val"),
                                  sexp(
                                    al_sym("call"),
                                    "rt_intern_buf",
                                    sexp(
                                      al_sym("+"),
                                      sexp(
                                        al_sym("-"),
                                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_ok")),
                                        int64_t{2}
                                      ),
                                      int64_t{16}
                                    ),
                                    int64_t{2}
                                  )
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("=="),
                                  sexp(al_sym("val->i64"), al_sym("ptag")),
                                  sexp(al_sym("val->i64"), al_sym("ok_sym"))
                                ),
                                sexp(
                                  al_sym("let*"),
                                  sexp(
                                    sexp(
                                      al_sym("rem_ms"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("load"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
                                        int64_t{0}
                                      )
                                    ),
                                    sexp(
                                      al_sym("rem_m"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("load"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                                        int64_t{0}
                                      )
                                    ),
                                    sexp(
                                      al_sym("sbhp"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("load"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                                        int64_t{0}
                                      )
                                    ),
                                    sexp(
                                      al_sym("oom_f"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("load"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{424})),
                                        int64_t{0}
                                      )
                                    ),
                                    sexp(al_sym("cur_hp2"), al_sym("i64"), sexp(al_sym("hp-get"))),
                                    sexp(
                                      al_sym("cur_used"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("if"),
                                        sexp(al_sym("u>"), al_sym("cur_hp2"), al_sym("sbhp")),
                                        sexp(al_sym("-"), al_sym("cur_hp2"), al_sym("sbhp")),
                                        int64_t{0}
                                      )
                                    ),
                                    sexp(
                                      al_sym("rem_mb"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("if"),
                                        sexp(al_sym("!="), al_sym("oom_f"), int64_t{0}),
                                        int64_t{0},
                                        sexp(al_sym("-"), al_sym("rem_m"), al_sym("cur_used"))
                                      )
                                    )
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("<="), al_sym("rem_mb"), int64_t{0}),
                                    sexp(
                                      al_sym("progn"),
                                      sexp(
                                        al_sym("set!"),
                                        al_sym("rep"),
                                        sexp(al_sym("call"), "rt_w2s_iso_mk_err", sexp(al_sym("data"), "rt_d_w2s_msg_sb_mem"))
                                      ),
                                      sexp(al_sym("set!"), al_sym("parse_err"), int64_t{1})
                                    ),
                                    sexp(
                                      al_sym("if"),
                                      sexp(al_sym("<="), al_sym("rem_ms"), int64_t{0}),
                                      sexp(
                                        al_sym("progn"),
                                        sexp(
                                          al_sym("set!"),
                                          al_sym("rep"),
                                          sexp(al_sym("call"), "rt_w2s_iso_mk_err", sexp(al_sym("data"), "rt_d_w2s_msg_sb_fuel"))
                                        ),
                                        sexp(al_sym("set!"), al_sym("parse_err"), int64_t{1})
                                      ),
                                      sexp(
                                        al_sym("progn"),
                                        sexp(
                                          al_sym("set!"),
                                          al_sym("mem_v"),
                                          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rem_mb"), int64_t{3}))
                                        ),
                                        sexp(
                                          al_sym("set!"),
                                          al_sym("steps_v"),
                                          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rem_ms"), int64_t{3}))
                                        ),
                                        sexp(al_sym("set!"), al_sym("forms"), al_sym("pval"))
                                      )
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("progn"),
                                  sexp(al_sym("set!"), al_sym("rep"), al_sym("pres")),
                                  sexp(al_sym("set!"), al_sym("parse_err"), int64_t{1})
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
                    sexp(al_sym("=="), al_sym("parse_err"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("sba"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48}))),
                      sexp(
                        al_sym("storex"),
                        al_sym("val"),
                        al_sym("sba"),
                        int64_t{0},
                        int64_t{8},
                        int64_t{0},
                        al_sym("forms")
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("val"),
                        al_sym("sba"),
                        int64_t{1},
                        int64_t{8},
                        int64_t{0},
                        al_sym("fn_name")
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("val"),
                        al_sym("sba"),
                        int64_t{2},
                        int64_t{8},
                        int64_t{0},
                        al_sym("fn_args")
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("val"),
                        al_sym("sba"),
                        int64_t{3},
                        int64_t{8},
                        int64_t{0},
                        sexp(al_sym("data"), "rt_d_w2s_iso_none")
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("val"),
                        al_sym("sba"),
                        int64_t{4},
                        int64_t{8},
                        int64_t{0},
                        al_sym("mem_v")
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("val"),
                        al_sym("sba"),
                        int64_t{5},
                        int64_t{8},
                        int64_t{0},
                        al_sym("steps_v")
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("rep"),
                        sexp(al_sym("call"), "rt_w2s_sb_common", int64_t{6}, al_sym("sba"), int64_t{0})
                      )
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("mw_o"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("mem_v_orig"))),
                      sexp(
                        al_sym("mb_o"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("mw_o"), int64_t{7}), int64_t{0}),
                          sexp(al_sym("sar"), al_sym("mw_o"), int64_t{3}),
                          int64_t{4194304}
                        )
                      ),
                      sexp(
                        al_sym("rep_cap"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("<"), al_sym("mb_o"), int64_t{4096}),
                          int64_t{4096},
                          sexp(
                            al_sym("if"),
                            sexp(al_sym(">"), al_sym("mb_o"), int64_t{4194304}),
                            int64_t{4194304},
                            al_sym("mb_o")
                          )
                        )
                      ),
                      sexp(
                        al_sym("rep_len"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_w2s_iso_encode_into",
                          al_sym("rep"),
                          sexp(al_sym("+"), al_sym("ipc_buf"), int64_t{24}),
                          al_sym("rep_cap")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("<="), al_sym("rep_len"), int64_t{0}),
                        sexp(al_sym("u>"), al_sym("rep_len"), al_sym("rep_cap"))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("er"),
                            al_sym("val"),
                            sexp(al_sym("call"), "rt_w2s_iso_mk_err", sexp(al_sym("data"), "rt_d_w2s_iso_rep_big"))
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("rep_len"),
                          sexp(
                            al_sym("call"),
                            "rt_w2s_iso_encode_into",
                            al_sym("er"),
                            sexp(al_sym("+"), al_sym("ipc_buf"), int64_t{24}),
                            int64_t{4096}
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("<="), al_sym("rep_len"), int64_t{0}),
                            sexp(al_sym("u>"), al_sym("rep_len"), int64_t{4096})
                          ),
                          sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1})
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ipc_buf"), int64_t{20})),
                      int64_t{0},
                      sexp(al_sym("trunc"), al_sym("i32"), al_sym("rep_len"))
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_w2s_iso_write_all_chk",
                      int64_t{1},
                      sexp(al_sym("+"), al_sym("ipc_buf"), int64_t{20}),
                      sexp(al_sym("+"), al_sym("rep_len"), int64_t{4})
                    ),
                    sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{0}),
                    sexp(al_sym("ret"))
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

/// Returns Wave 2 Sandbox arch-aware seccomp-BPF filter builder, timed pipe IPC,
/// fork/exec xa-jit-sandbox-isolated, rlimit/prctl lockdown, and the worker main.
[[nodiscard]] AlVal xa_air_rt_w2s_iso_routines() {
  return xa_air_rt_w2s_concat(
    al_list(
      xa_air_rt_w2s_iso_part_01(),
      xa_air_rt_w2s_iso_part_02(),
      xa_air_rt_w2s_iso_part_03(),
      xa_air_rt_w2s_iso_part_04(),
      xa_air_rt_w2s_iso_part_05(),
      xa_air_rt_w2s_iso_part_06()
    )
  );
}

/// Part 01 of the jit-helpers routine bundle assembled by xa-air-rt-w2s-jit-helpers: rt_w2s_cstr_len .. rt_jit_lookup_sym.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_jit_helpers_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2s_cstr_len",
      sexp(sexp(al_sym("p"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("n"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), al_sym("n"))
            ),
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("n"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_cstr_eq",
      sexp(sexp(al_sym("a"), al_sym("i64")), sexp(al_sym("b"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ca"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("a")), al_sym("i"))
                )
              ),
              sexp(
                al_sym("cb"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("b")), al_sym("i"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("ca"), al_sym("cb")),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ca"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_str_has_nul",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("obj"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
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
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("obj"), int64_t{16})),
                  al_sym("i")
                )
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_check_no_nul",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{2}),
          sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_err_not_str"), sexp(al_sym("ret")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("call"), "rt_w2s_str_has_nul", al_sym("s")), int64_t{0}),
          sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_w1s_io_err"), sexp(al_sym("ret")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_str_from_buf",
      sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("n"), int64_t{0}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("n")))),
        sexp(
          al_sym("memcpy"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
              int64_t{16}
            )
          ),
          sexp(al_sym("i64->ptr"), al_sym("buf")),
          al_sym("n")
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_str_from_cstr",
      sexp(sexp(al_sym("p"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("call"), "rt_w2s_cstr_len", al_sym("p")))),
        sexp(al_sym("tailcall"), "rt_w2s_str_from_buf", al_sym("p"), al_sym("n"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_find_export",
      sexp(sexp(al_sym("tbl"), al_sym("i64")), sexp(al_sym("name_cstr"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tbl"))),
          sexp(al_sym("name_p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("name_cstr")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tbl"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cur"), int64_t{0}),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("first"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("name_p"), int64_t{0})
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
                  al_sym("nm"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cur"), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("nm"), int64_t{0}),
                sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("nm_p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("nm")))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    al_sym("first"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("nm_p"), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{1})),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("first"), int64_t{0}),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("i64->val"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("cur"), int64_t{8}),
                            int64_t{4}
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
                            al_sym("ch"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), al_sym("nm_p"), al_sym("i"))
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            al_sym("ch"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), al_sym("name_p"), al_sym("i"))
                            )
                          ),
                          sexp(al_sym("break"))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("ch"), int64_t{0}),
                          sexp(
                            al_sym("ret"),
                            sexp(
                              al_sym("i64->val"),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("load"), al_sym("i64"), al_sym("cur"), int64_t{8}),
                                int64_t{4}
                              )
                            )
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("cur"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("cur")), int64_t{24})
                )
              )
            )
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_jit_cache_cells",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("+"),
          sexp(
            al_sym("-"),
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_jit_cache")),
            int64_t{2}
          ),
          int64_t{16}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_host_export_cached",
      sexp(sexp(al_sym("cell"), al_sym("i64")), sexp(al_sym("name_cstr"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("slot"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("call"), "rt_w2s_jit_cache_cells"), al_sym("cell"))
          ),
          sexp(
            al_sym("c"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("slot")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("c"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("c")))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("clo"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_find_export",
                sexp(al_sym("sym-addr"), "xa_exports_table"),
                al_sym("name_cstr")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("clo")), int64_t{0}),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("slot")),
              int64_t{0},
              sexp(al_sym("val->i64"), al_sym("clo"))
            )
          ),
          sexp(al_sym("ret"), al_sym("clo"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_jit_lookup_sym",
      sexp(sexp(al_sym("symtab"), al_sym("i64")), sexp(al_sym("name_cstr"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cur"), al_sym("i64"), al_sym("symtab"))),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nm"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("nm"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_w2s_cstr_eq", al_sym("nm"), al_sym("name_cstr")),
                int64_t{0}
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
              )
            ),
            sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  );
}

/// Part 02 of the jit-helpers routine bundle assembled by xa-air-rt-w2s-jit-helpers: rt_build_jit_symalist .. rt_w2s_unpack_chunks.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_jit_helpers_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_build_jit_symalist",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("static"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("slot"), al_sym("i64"), sexp(al_sym("call"), "rt_w2s_jit_cache_cells")),
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("slot")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("c"), int64_t{0}),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("c")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(al_sym("tailcall"), "rt_w2s_symalist_heap")
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_w2s_symalist_perm"))),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("p"), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_w2s_symalist_heap")
              ),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                sexp(
                  al_sym("cas"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("slot")),
                  int64_t{0},
                  int64_t{0},
                  al_sym("p")
                ),
                sexp(
                  al_sym("if"),
                  al_sym("ok"),
                  sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("p")))
                ),
                sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("old")))
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("tailcall"), "rt_w2s_symalist_heap"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_symalist_perm",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_jit_symtab")),
          sexp(al_sym("total"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0}),
            int64_t{0}
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w2s_cstr_len",
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("n"), int64_t{1}), int64_t{67108863}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("set!"),
              al_sym("total"),
              sexp(
                al_sym("+"),
                al_sym("total"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("n"), int64_t{24}), int64_t{-8}),
                  int64_t{48}
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("total"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{7})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("p"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_perm_alloc_try", al_sym("total"))
            ),
            sexp(al_sym("acc"), al_sym("i64"), int64_t{7})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("p"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("sym-addr"), "rt_jit_symtab")),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("!="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0}),
              int64_t{0}
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("nm"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                ),
                sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("call"), "rt_w2s_cstr_len", al_sym("nm"))),
                sexp(
                  al_sym("sbytes"),
                  al_sym("i64"),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("n"), int64_t{24}), int64_t{-8})
                ),
                sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
                sexp(al_sym("pair"), al_sym("i64"), sexp(al_sym("+"), al_sym("p"), al_sym("sbytes"))),
                sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pair")))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("sp"),
                int64_t{0},
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("sbytes"), int64_t{8}), int64_t{16})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{8}, al_sym("n")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("sp"),
                sexp(al_sym("-"), al_sym("sbytes"), int64_t{8}),
                int64_t{0}
              ),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
                sexp(al_sym("i64->ptr"), al_sym("nm")),
                al_sym("n")
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("pp"),
                int64_t{8},
                sexp(al_sym("or"), al_sym("p"), int64_t{2})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("pp"),
                int64_t{16},
                sexp(
                  al_sym("shl"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8}),
                  int64_t{3}
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, int64_t{6152}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("pp"),
                int64_t{32},
                sexp(al_sym("or"), al_sym("pair"), int64_t{1})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{40}, al_sym("acc")),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(al_sym("or"), sexp(al_sym("+"), al_sym("pair"), int64_t{24}), int64_t{1})
              ),
              sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("pair"), int64_t{48}))
            ),
            sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
          ),
          sexp(al_sym("ret"), al_sym("acc"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_symalist_heap",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("acc"), al_sym("val"), sexp(nullptr)),
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_jit_symtab"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nm"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("nm"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("acc"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("addr"),
                  al_sym("val"),
                  sexp(
                    al_sym("fix-word"),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8}),
                      int64_t{3}
                    )
                  )
                ),
                sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("call"), "rt_w2s_cstr_len", al_sym("nm"))),
                sexp(
                  al_sym("sbytes"),
                  al_sym("i64"),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("n"), int64_t{24}), int64_t{-8})
                ),
                sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
                sexp(
                  al_sym("next"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("hp"), al_sym("sbytes")), int64_t{48})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u<="), sexp(al_sym("-"), al_sym("n"), int64_t{1}), int64_t{67108863}),
                  sexp(al_sym("u<="), al_sym("next"), sexp(al_sym("hl-get")))
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp"))),
                    sexp(al_sym("pair"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp"), al_sym("sbytes"))),
                    sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pair")))
                  ),
                  sexp(al_sym("hp-set"), al_sym("next")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("sp"),
                    int64_t{0},
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("sbytes"), int64_t{8}), int64_t{16})
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{8}, al_sym("n")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("sp"),
                    sexp(al_sym("-"), al_sym("sbytes"), int64_t{8}),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("memcpy"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("hp"), int64_t{16})),
                    sexp(al_sym("i64->ptr"), al_sym("nm")),
                    al_sym("n")
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    al_sym("pp"),
                    int64_t{8},
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp"), int64_t{2}))
                  ),
                  sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("addr")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, int64_t{6152}),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    al_sym("pp"),
                    int64_t{32},
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("pair"), int64_t{1}))
                  ),
                  sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{40}, al_sym("acc")),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(
                      al_sym("i64->val"),
                      sexp(al_sym("or"), sexp(al_sym("+"), al_sym("pair"), int64_t{24}), int64_t{1})
                    )
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("s"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_w2s_str_from_buf", al_sym("nm"), al_sym("n"))
                    ),
                    sexp(
                      al_sym("entry"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_b_cons", al_sym("s"), al_sym("addr"))
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(al_sym("call"), "rt_b_cons", al_sym("entry"), al_sym("acc"))
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
          )
        ),
        sexp(al_sym("ret"), al_sym("acc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_apply_list",
      sexp(sexp(al_sym("clo"), al_sym("val")), sexp(al_sym("args"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("clo")), int64_t{7}),
          int64_t{4}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_notfn"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1s_apply",
        al_sym("clo"),
        al_sym("args"),
        int64_t{0},
        int64_t{0},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_unpack_chunks",
      sexp(
        sexp(al_sym("dst_start"), al_sym("i64")),
        sexp(al_sym("chunks"), al_sym("val")),
        sexp(al_sym("dst_end"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("p"), al_sym("i64"), al_sym("dst_start")),
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("chunks")))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("el"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("el"), int64_t{7}), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("sar"), al_sym("el"), int64_t{3}))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("v"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("zc"), al_sym("i64"), sexp(al_sym("-"), int64_t{0}, al_sym("v")))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>"), al_sym("zc"), sexp(al_sym("-"), al_sym("dst_end"), al_sym("p"))),
                      sexp(al_sym("ret"), int64_t{-1})
                    ),
                    sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), al_sym("zc")))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("shr"), al_sym("v"), int64_t{56}))),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("u>"), al_sym("cnt"), int64_t{7}),
                        sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("dst_end"), al_sym("p")))
                      ),
                      sexp(al_sym("ret"), int64_t{-1})
                    ),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(al_sym("wide"), al_sym("i64"), sexp(al_sym("and"), al_sym("cnt"), int64_t{4})),
                        sexp(al_sym("mid"), al_sym("i64"), sexp(al_sym("and"), al_sym("cnt"), int64_t{2})),
                        sexp(al_sym("tail"), al_sym("i64"), sexp(al_sym("+"), al_sym("wide"), al_sym("mid")))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("wide"), int64_t{0}),
                        sexp(
                          al_sym("store"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("p")),
                          int64_t{0},
                          sexp(al_sym("trunc"), al_sym("i32"), al_sym("v"))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("mid"), int64_t{0}),
                        sexp(
                          al_sym("store"),
                          al_sym("i16"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("wide"))),
                          int64_t{0},
                          sexp(
                            al_sym("trunc"),
                            al_sym("i16"),
                            sexp(al_sym("shr"), al_sym("v"), sexp(al_sym("shl"), al_sym("wide"), int64_t{3}))
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("cnt"), int64_t{1}), int64_t{0}),
                        sexp(
                          al_sym("store"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("tail"))),
                          int64_t{0},
                          sexp(
                            al_sym("trunc"),
                            al_sym("i8"),
                            sexp(al_sym("shr"), al_sym("v"), sexp(al_sym("shl"), al_sym("tail"), int64_t{3}))
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), al_sym("cnt")))
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("el"), int64_t{7}), int64_t{2}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("sobj"), al_sym("i64"), sexp(al_sym("-"), al_sym("el"), int64_t{2})),
                    sexp(
                      al_sym("slen"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("sobj")),
                        int64_t{8}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("slen"), sexp(al_sym("-"), al_sym("dst_end"), al_sym("p"))),
                    sexp(al_sym("ret"), int64_t{-1})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("slen"), int64_t{0}),
                    sexp(
                      al_sym("memcpy"),
                      sexp(al_sym("i64->ptr"), al_sym("p")),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sobj"), int64_t{16})),
                      al_sym("slen")
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), al_sym("slen")))
                ),
                sexp(al_sym("ret"), int64_t{-1})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{7}),
            sexp(al_sym("!="), al_sym("p"), al_sym("dst_end"))
          ),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  );
}

/// Part 03 of the jit-helpers routine bundle assembled by xa-air-rt-w2s-jit-helpers: rt_w2s_install_jit, rt_w2s_jit_mmap, rt_w2s_now_ns.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_jit_helpers_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2s_install_jit",
      sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("pkg"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64"), al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pkg"))),
          sexp(al_sym("fields"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{6}),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
            sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("cell"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}))
              ),
              sexp(
                al_sym("w"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("cell"), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0})
            ),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              al_sym("fields"),
              al_sym("i"),
              int64_t{8},
              int64_t{0},
              sexp(al_sym("sar"), al_sym("w"), int64_t{3})
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("cell"), int64_t{16})
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
                int64_t{16}
              ),
              int64_t{7}
            )
          ),
          sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("total"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("fields"), int64_t{0})
            ),
            sexp(
              al_sym("code"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("fields"), int64_t{8})
            ),
            sexp(
              al_sym("entry"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("fields"), int64_t{16})
            ),
            sexp(
              al_sym("exports"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("fields"), int64_t{24})
            ),
            sexp(
              al_sym("roots_lo"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("fields"), int64_t{32})
            ),
            sexp(
              al_sym("roots_hi"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("fields"), int64_t{40})
            ),
            sexp(
              al_sym("align_mask"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                int64_t{65535},
                int64_t{4095}
              )
            ),
            sexp(
              al_sym("data_lo"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("base"), al_sym("code"))
            ),
            sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("base"), al_sym("total")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<="), al_sym("code"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("code"), int64_t{33488896}),
              sexp(al_sym("u>"), al_sym("total"), int64_t{33554344}),
              sexp(al_sym("u>"), al_sym("code"), al_sym("total")),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), al_sym("code"), al_sym("align_mask")),
                int64_t{0}
              ),
              sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("entry"), al_sym("base")), al_sym("code")),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("entry"), int64_t{3}), int64_t{0})
              ),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("exports"), int64_t{0}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u<"), al_sym("exports"), al_sym("data_lo")),
                  sexp(al_sym("u>"), al_sym("exports"), al_sym("end")),
                  sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("end"), al_sym("exports")), int64_t{24}),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("exports"), int64_t{7}), int64_t{0})
                )
              ),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("roots_lo"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("roots_hi"), int64_t{0})
                ),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u<"), al_sym("roots_lo"), al_sym("data_lo")),
                  sexp(al_sym("u>"), al_sym("roots_lo"), al_sym("roots_hi")),
                  sexp(al_sym("u>"), al_sym("roots_hi"), al_sym("end")),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("or"), al_sym("roots_lo"), al_sym("roots_hi")),
                      int64_t{7}
                    ),
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0})
          ),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("darwin"),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("mj"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("base")),
                      int64_t{33554344}
                    )
                  ),
                  sexp(
                    al_sym("chunks"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
                      int64_t{8}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("mj"), int64_t{0}),
                    sexp(al_sym("u<"), al_sym("code"), int64_t{33488896})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("sys"),
                        al_sym("mmap"),
                        sexp(al_sym("+"), al_sym("base"), al_sym("code")),
                        sexp(al_sym("-"), int64_t{33488896}, al_sym("code")),
                        int64_t{3},
                        int64_t{50},
                        int64_t{-1},
                        int64_t{0}
                      ),
                      sexp(al_sym("+"), al_sym("base"), al_sym("code"))
                    ),
                    sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0})
                  )
                ),
                sexp(al_sym("call-void"), "rt_pal_jit_write_protect", int64_t{1}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("urc"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_w2s_unpack_chunks",
                        al_sym("base"),
                        al_sym("chunks"),
                        al_sym("end")
                      )
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_pal_jit_write_protect", int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("urc"), int64_t{0}),
                    sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0})
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_pal_jit_icache_invalidate",
                  al_sym("base"),
                  al_sym("code")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("mj"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("<"),
                      sexp(al_sym("sys"), al_sym("mprotect"), al_sym("base"), al_sym("code"), int64_t{5}),
                      int64_t{0}
                    ),
                    sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0})
                  )
                )
              )
            ),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("base")),
                int64_t{33554344},
                al_sym("total")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("chunks"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
                      int64_t{8}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("call"),
                      "rt_w2s_unpack_chunks",
                      al_sym("base"),
                      al_sym("chunks"),
                      al_sym("end")
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0})
                )
              ),
              sexp(al_sym("icache-flush"), al_sym("base"), al_sym("code")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("<"),
                  sexp(al_sym("sys"), al_sym("mprotect"), al_sym("base"), al_sym("code"), int64_t{5}),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0})
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("base")),
            int64_t{33554408},
            al_sym("roots_lo")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("base")),
            int64_t{33554416},
            al_sym("roots_hi")
          ),
          sexp(
            al_sym("ret"),
            al_sym("entry"),
            al_sym("exports"),
            al_sym("roots_lo"),
            al_sym("roots_hi")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_jit_mmap",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("darwin"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("mj"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_pal_jit_alloc", int64_t{33554432})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("mj"), int64_t{0}),
                sexp(al_sym("u<="), al_sym("mj"), int64_t{-4096})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("sys"),
                      al_sym("mmap"),
                      sexp(al_sym("+"), al_sym("mj"), int64_t{33488896}),
                      int64_t{65536},
                      int64_t{3},
                      int64_t{50},
                      int64_t{-1},
                      int64_t{0}
                    ),
                    sexp(al_sym("+"), al_sym("mj"), int64_t{33488896})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("mj")),
                      int64_t{33554344},
                      int64_t{1}
                    ),
                    sexp(al_sym("ret"), al_sym("mj"))
                  )
                ),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("mj"), int64_t{33554432})
              )
            )
          )
        ),
        sexp(al_sym("portable"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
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
                int64_t{33554432},
                int64_t{3},
                int64_t{98},
                int64_t{-1},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), al_sym("m"), int64_t{0}),
              sexp(al_sym("u<="), al_sym("m"), int64_t{-4096})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<="), al_sym("m"), int64_t{1515870975}),
                sexp(
                  al_sym("u>"),
                  sexp(al_sym("+"), al_sym("m"), int64_t{33554432}),
                  int64_t{1515870720}
                )
              ),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("m"), int64_t{33554432}),
              sexp(al_sym("ret"), al_sym("m"))
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("m2"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              int64_t{33554432},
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
            sexp(al_sym("<="), al_sym("m2"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("m2"), int64_t{-4096})
          ),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(al_sym("ret"), al_sym("m2"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_now_ns",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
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
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sec"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ts"), int64_t{0})
            ),
            sexp(
              al_sym("nsec"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ts"), int64_t{8})
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("+"), sexp(al_sym("*"), al_sym("sec"), int64_t{1000000000}), al_sym("nsec"))
          )
        )
      )
    )
  );
}

/// Returns Wave 2 Sandbox JIT export/symbol-table lookup, NUL-safe string builders,
/// code-chunk unpacking, W^X mmap helpers, and monotonic timestamp utilities.
[[nodiscard]] AlVal xa_air_rt_w2s_jit_helpers() {
  return xa_air_rt_w2s_concat(
    al_list(
      xa_air_rt_w2s_jit_helpers_part_01(),
      xa_air_rt_w2s_jit_helpers_part_02(),
      xa_air_rt_w2s_jit_helpers_part_03()
    )
  );
}

/// Part 01 of the pool routine bundle assembled by xa-air-rt-w2s-pool-routines: jit_acquire, jit_release, freeze_chain_roots/gc, cli_freeze.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_pool_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2s_jit_acquire",
      nullptr,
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
              sexp(al_sym("cells"), al_sym("i64"), sexp(al_sym("call"), "rt_w2s_jit_cache_cells")),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), int64_t{2}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("sp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      al_sym("cells"),
                      sexp(al_sym("+"), int64_t{24}, sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
                    )
                  ),
                  sexp(
                    al_sym("r"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("sp")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("r"), int64_t{0}),
                  sexp(
                    al_sym("let-mv"),
                    sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                    sexp(
                      al_sym("cas"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("sp")),
                      int64_t{0},
                      al_sym("r"),
                      int64_t{0}
                    ),
                    sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("ret"), al_sym("r")))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("tailcall"), "rt_w2s_jit_mmap")
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("tailcall"), "rt_w2s_jit_mmap"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_jit_release",
      sexp(sexp(al_sym("base"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("static"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("base")),
                  int64_t{33554344}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("ext"), int64_t{1048576}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("ext"), int64_t{0}),
                  sexp(
                    al_sym("<"),
                    sexp(al_sym("sys"), al_sym("mprotect"), al_sym("base"), al_sym("ext"), int64_t{3}),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("base"), int64_t{33554432}),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("ext"), int64_t{0}),
              sexp(
                al_sym("memset"),
                sexp(al_sym("i64->ptr"), al_sym("base")),
                int64_t{0},
                al_sym("ext")
              )
            ),
            sexp(
              al_sym("memset"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), int64_t{33554344})),
              int64_t{0},
              int64_t{88}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("cells"), al_sym("i64"), sexp(al_sym("call"), "rt_w2s_jit_cache_cells")),
                sexp(al_sym("i"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), int64_t{2}),
                sexp(
                  al_sym("let-mv"),
                  sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                  sexp(
                    al_sym("cas"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        al_sym("cells"),
                        sexp(al_sym("+"), int64_t{24}, sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
                      )
                    ),
                    int64_t{0},
                    int64_t{0},
                    al_sym("base")
                  ),
                  sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("ret")))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            ),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("base"), int64_t{33554432})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("base"), int64_t{33554432})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_freeze_chain_roots",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("node"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{400})
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("changed"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("node"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554408})),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("hi"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554416})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
              sexp(
                al_sym("while"),
                sexp(al_sym("u<"), al_sym("cur"), al_sym("hi")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("v"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                    ),
                    sexp(
                      al_sym("fv"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_w1s_freeze_val", al_sym("v"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("fv"), al_sym("v")),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{0},
                        al_sym("fv")
                      ),
                      sexp(al_sym("set!"), al_sym("changed"), int64_t{1})
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{8}))
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("node"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554424})),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("changed"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_freeze_chain_gc",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("call"), "rt_w2s_freeze_enter")),
          sexp(al_sym("gc"), al_sym("i64"), sexp(al_sym("call"), "rt_w2s_freeze_chain_roots"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("gc"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{1}),
            sexp(al_sym("call-void"), "rt_gc_entry")
          )
        ),
        sexp(al_sym("call-void"), "rt_w2s_freeze_leave", al_sym("sb"), al_sym("gc")),
        sexp(al_sym("ret"), al_sym("gc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_cli_freeze",
      sexp(sexp(al_sym("late"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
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
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("node"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{400})
              ),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("node"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554352})),
              int64_t{0}
            ),
            int64_t{2}
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("call"), "rt_w2s_freeze_enter")),
            sexp(al_sym("moved"), al_sym("i64"), sexp(al_sym("call"), "rt_w2s_freeze_chain_roots"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("moved"), int64_t{0}),
              sexp(al_sym("!="), al_sym("late"), int64_t{0})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{1}),
              sexp(al_sym("call-void"), "rt_gc_entry")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("moved"), int64_t{0}),
              sexp(al_sym("=="), al_sym("late"), int64_t{0})
            ),
            sexp(al_sym("call-void"), "rt_w1s_fwd_all_roots")
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w2s_freeze_leave",
            al_sym("sb"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("late"), int64_t{0}),
              int64_t{0},
              al_sym("moved")
            )
          )
        )
      )
    )
  );
}

/// Part 02 of the pool routine bundle assembled by xa-air-rt-w2s-pool-routines: jit_init_freeze, freeze_enter, freeze_leave.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_pool_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2s_jit_init_freeze",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_w2s_cli_freeze", int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_freeze_enter",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("slim"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("stack-limit")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("slim"), int64_t{0}),
              sexp(
                al_sym("u<="),
                sexp(al_sym("-"), sexp(al_sym("fp-get")), int64_t{16384}),
                al_sym("slim")
              )
            ),
            sexp(al_sym("call-void"), "rt_sb_stack_err")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("tc_p"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("tc-load"), al_sym("base")))
              ),
              sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(
                al_sym("sbhp"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tc_p"), int64_t{408})
              ),
              sexp(
                al_sym("used"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("cur_hp"), al_sym("sbhp")),
                  sexp(al_sym("-"), al_sym("cur_hp"), al_sym("sbhp")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("mlft"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tc_p"), int64_t{336})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("tc_p"),
              int64_t{336},
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("used"), al_sym("mlft")),
                int64_t{0},
                sexp(al_sym("-"), al_sym("mlft"), al_sym("used"))
              )
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tc_p"), int64_t{408}, al_sym("cur_hp")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tc_p"), int64_t{416}, al_sym("cur_hp"))
          )
        ),
        sexp(al_sym("tc-store"), al_sym("sandbox"), int64_t{0}),
        sexp(al_sym("ret"), al_sym("sb"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_freeze_leave",
      sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("gc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("sb"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(al_sym("!="), al_sym("gc"), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("tc_p"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("tc-load"), al_sym("base")))
            ),
            sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("cur_hl"), al_sym("i64"), sexp(al_sym("hl-get"))),
            sexp(
              al_sym("mlft"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("tc_p"), int64_t{336})
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("tc_p"), int64_t{368}, al_sym("cur_hl")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("tc_p"), int64_t{408}, al_sym("cur_hp")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("tc_p"), int64_t{416}, al_sym("cur_hp")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("u<"),
              al_sym("mlft"),
              sexp(al_sym("-"), al_sym("cur_hl"), al_sym("cur_hp"))
            ),
            sexp(al_sym("hl-set"), sexp(al_sym("+"), al_sym("cur_hp"), al_sym("mlft")))
          )
        )
      ),
      sexp(al_sym("tc-store"), al_sym("sandbox"), al_sym("sb"))
    )
  );
}

/// Returns the Wave 2 Sandbox region cache (rt_w2s_jit_acquire / rt_w2s_jit_release) and the
/// JIT-unit constant freeze hooks (rt_w2s_freeze_chain_roots, rt_w2s_freeze_chain_gc, rt_w2s_cli_freeze, rt_w2s_jit_init_freeze).
[[nodiscard]] AlVal xa_air_rt_w2s_pool_routines() {
  return xa_air_rt_w2s_concat(al_list(xa_air_rt_w2s_pool_part_01(), xa_air_rt_w2s_pool_part_02()));
}

/// Returns the soft main-nursery huge-page routines: the soft young space of a program that stays small keeps 4 KiB
/// pages instead of faulting a partly used 2 MiB page past the hinted boundary of the main nursery reservation.
[[nodiscard]] AlVal xa_air_rt_w2s_nursery_thp_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2s_nursery_soft_init",
      sexp(
        sexp(al_sym("base"), al_sym("i64")),
        sexp(al_sym("nb"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("nb"),
              sexp(al_sym("call"), "rt_w1s_nursery_soft0", al_sym("nsz"))
            )
          ),
          sexp(
            al_sym("thp"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("+"), al_sym("base"), int64_t{4194303}),
              int64_t{-2097152}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u<="), al_sym("e"), al_sym("thp")),
            sexp(al_sym("u>="), al_sym("e"), sexp(al_sym("+"), al_sym("nb"), al_sym("nsz")))
          ),
          sexp(al_sym("ret"), al_sym("e"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), al_sym("thp"), sexp(al_sym("+"), al_sym("nb"), int64_t{65536})),
          sexp(al_sym("ret"), al_sym("thp"))
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2s_thp_advise",
          sexp(
            al_sym("and"),
            sexp(al_sym("+"), al_sym("nb"), int64_t{2097151}),
            int64_t{-2097152}
          ),
          sexp(al_sym("and"), sexp(al_sym("+"), al_sym("e"), int64_t{2097151}), int64_t{-2097152}),
          int64_t{15}
        ),
        sexp(al_sym("ret"), al_sym("e"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_thp_advise",
      sexp(
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("hi"), al_sym("i64")),
        sexp(al_sym("advice"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("linux-kernel"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("tcb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<"), al_sym("lo"), al_sym("hi")),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcb"), int64_t{122888})),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcb"), int64_t{123000})),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_opt_sbworker")),
                    int64_t{0}
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("sys-void"),
                al_sym("madvise"),
                al_sym("lo"),
                sexp(al_sym("-"), al_sym("hi"), al_sym("lo")),
                al_sym("advice")
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    )
  );
}

/// Returns the static quote image prefault routines that a program's `xa-qs-prefault-ir` / `xa_qs_chk` stubs call.
[[nodiscard]] AlVal xa_air_rt_w2s_qs_prefault_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2s_qs_prefault",
      sexp(
        sexp(al_sym("pf"), al_sym("i64")),
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("hi"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_opt_sbworker")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("call"),
              "rt_w1s_env_flag1",
              sexp(al_sym("data"), "rt_d_w1s_env_noprefault"),
              int64_t{18}
            ),
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(
          al_sym("i64->ptr"),
          sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{176})
        ),
        int64_t{0},
        int64_t{1}
      ),
      sexp(
        al_sym("let*"),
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
          sexp(al_sym("start"), al_sym("i64"), sexp(al_sym("+"), al_sym("rb"), int64_t{524288})),
          sexp(
            al_sym("e0"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("+"),
                al_sym("rb"),
                sexp(
                  al_sym("call"),
                  "rt_w1s_nursery_soft0",
                  sexp(al_sym("tc-load"), al_sym("nursery-size"))
                )
              ),
              int64_t{1048576}
            )
          ),
          sexp(
            al_sym("e1"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("e0"), al_sym("re")),
              al_sym("e0"),
              al_sym("re")
            )
          ),
          sexp(
            al_sym("end"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), sexp(al_sym("+"), al_sym("start"), int64_t{67108864}), al_sym("e1")),
              sexp(al_sym("+"), al_sym("start"), int64_t{67108864}),
              al_sym("e1")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("rb"), int64_t{0}),
            sexp(al_sym("u<"), al_sym("start"), al_sym("end")),
            sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1s_init_code_span"), int64_t{0})
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1s_helper_spawn",
            int64_t{1},
            al_sym("start"),
            al_sym("end")
          )
        )
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("pf")),
        int64_t{0},
        int64_t{1}
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("call"), "rt_w1s_compile_run_p"), int64_t{0}),
        sexp(al_sym("call-void"), "rt_w2s_qs_pf_kick", al_sym("pf"), al_sym("lo"), al_sym("hi"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_qs_pf_kick",
      sexp(
        sexp(al_sym("pf"), al_sym("i64")),
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("hi"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("pf")),
              int64_t{0}
            ),
            int64_t{1}
          ),
          sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
          sexp(
            al_sym("cas"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("pf")),
            int64_t{0},
            int64_t{1},
            int64_t{2}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("old"), int64_t{1}),
            sexp(al_sym("call-void"), "rt_w1s_helper_spawn", int64_t{1}, al_sym("lo"), al_sym("hi"))
          )
        )
      ),
      sexp(al_sym("ret"))
    )
  );
}

/// Public export concatenating all Wave 2 Sandbox Alien-S v2 routine groups for AIR runtime assembly.
/// Groups guard, jev, and sb live in xa_air_rt_w2_sb_iso.aln; the rest live here.
[[nodiscard]] AlVal xa_air_rt_w2s_routines() {
  return xa_air_rt_w2s_concat_rev(
    al_reverse(al_list(
      xa_air_rt_w2s_guard_routines(),
      xa_air_rt_w2s_jit_helpers(),
      xa_air_rt_w2s_jev_routines(),
      xa_air_rt_w2s_sb_routines(),
      xa_air_rt_w2s_iso_codec_routines(),
      xa_air_rt_w2s_iso_routines(),
      xa_air_rt_w2s_pool_routines(),
      xa_air_rt_w2s_nursery_thp_routines(),
      xa_air_rt_w2s_qs_prefault_routines()
    )),
    nullptr
  );
}

